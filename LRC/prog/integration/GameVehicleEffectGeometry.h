#pragma once

#include "GameProcessVehicleEffectParticleRenderer.h"
#include "GameProcessVehicleEffectParticles.h"
#include "game/GamePhysicalVector.h"
#include "include/native_dx9_driver_dispatch.h"
#include "include/NumericConversion.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace lrc::game::particle_renderer {
namespace dx9 = dagor_native::dx9;
using vehicle_math::Vector;
using Point = NativeScoreVector;
using Renderer = NativeVehicleEffectParticleRenderer;
using Driver = dx9::InitializingDriver;
using Byte = std::uint8_t;
using Word = std::uint32_t;

enum Attribute : Word {
    Size = 0x01, Aspect = 0x02, Color = 0x04, Life = 0x08, Rotation = 0x10,
    Frame = 0x20, Status = 0x40, RealFrame = 0x80, Axes = 0x100, TexCoord = 0x200
};

template<class T> T load(const Byte* src) {
    T value;
    std::memcpy(&value, src, sizeof(value));
    return value;
}

struct TextureOrigin { float u, v; };
struct Basis { Point horizontal, vertical; };

// Attribute offsets use the bound stride and mask. The caller may choose
// to draw only a subset without changing the layout of the source records.
struct Layout {
    Word flags;
    int size = 0, aspect = 0, color = 0, life = 0, rotation = 0, texture = 0, status = 0;
    int framesAcross;
    float du, dv;
    Word format;
    int vertexBytes;

    Layout(const Renderer& r, Word requested, int width, int height) {
        framesAcross = (std::max)(width, 1);
        height = (std::max)(height, 1);
        du = float(1. / framesAcross);
        dv = float(1. / height);
        flags = requested & r.mask;
        if (framesAcross == 1 && height == 1) flags &= ~(Frame | RealFrame);
        if (flags & Rotation) flags &= ~Axes;
        format = world() ? 0x102 : 0x104; // XYZ or XYZRHW with one texture coordinate set
        vertexBytes = world() ? 20 : 24;
        if (flags & Color) {
            format |= 0x40;
            vertexBytes += 4;
        }

        int offset = sizeof(Point);
        const auto take = [&](int bytes) {
            const int start = offset;
            offset += bytes;
            return start;
        };
        if (r.mask & Size) size = take(4);
        if (r.mask & Aspect) aspect = take(4);
        if (r.mask & Color) color = take(4);
        if (r.mask & Life) life = take(4);
        if (r.mask & Rotation) rotation = take(16);
        else if (r.mask & Axes) rotation = take(24);
        if (r.mask & (Frame | RealFrame)) texture = take(4);
        if (r.mask & TexCoord) texture = take(8);
        if (r.mask & Status) status = take(4);
        if (r.stride < offset) throw std::invalid_argument("Particle stride is shorter than its attribute layout");
    }

    bool world() const { return (flags & (Rotation | Axes)) != 0; }

    bool enabled(const Renderer& renderer, const Byte* record) const {
        if (flags & Life) {
            const auto time = load<float>(record + life);
            if (!(time >= renderer.lifeStart && time < renderer.lifeEnd)) return false;
        }
        return !(flags & Status) || !(load<Word>(record + status) & 0x10000);
    }

    Word diffuse(const Byte* record, bool swapRedBlue) const {
        const auto c = load<Word>(record + color);
        if (!swapRedBlue) return c;
        return (c & 0xff00ff00u) | ((c & 255) << 16) | ((c >> 16) & 255);
    }

    void textureCoordinates(const Byte* record, double& u, double& v) const {
        if (flags & (Frame | RealFrame)) {
            const auto frame = flags & Frame ? load<int>(record + texture)
                                            : TruncateToInt(load<float>(record + texture));
            u = double(frame % framesAcross) * du;
            v = double(frame / framesAcross) * dv;
        } else if (flags & TexCoord) {
            const auto uv = load<TextureOrigin>(record + texture);
            u = uv.u;
            v = uv.v;
        }
    }
};

struct Visible {
    const Byte* source;
    float depth;
    float x, y, dx, dy;
};

struct Projection {
    dx9::AffineTransform view;
    float nearPlane{}, farPlane{}, scaleX{}, scaleY{};
    float left{}, top{}, right{}, bottom{}, centerX{}, centerY{}, depthScale{}, depthOffset{};

    Projection(Driver* driver, bool world) {
        const auto& api = dx9::Methods(*driver);
        api.GetWorldView(driver, &view);
        api.GetPerspective(driver, &scaleX, &scaleY, &nearPlane, &farPlane);
        if (world) return;
        Word x = 0, y = 0, width = 1, height = 1;
        float z0, z1;
        api.GetViewport(driver, &x, &y, &width, &height, &z0, &z1);
        left = float(x); top = float(y);
        right = float(x + width); bottom = float(y + height);
        centerX = float(double(x) + width * .5);
        centerY = float(double(y) + height * .5);
        scaleX = float(width * .5 * scaleX);
        scaleY = float(height * -.5 * scaleY);
        const double depth = farPlane / (double(farPlane) - nearPlane);
        depthScale = float(depth);
        depthOffset = float(nearPlane * depth);
    }

    double transform(int row, Vector point) const {
        const auto* v = view.value + row;
        return v[0] * point.x + v[9] + v[3] * point.y + v[6] * point.z;
    }

    bool project(Visible& item, const Layout& layout, float defaultSize) const {
        const auto* record = item.source;
        const Vector point = load<Point>(record);
        item.depth = float(transform(2, point));
        const double size = layout.flags & Size ? load<float>(record + layout.size) : defaultSize;
        const double aspect = layout.flags & Aspect ? load<float>(record + layout.aspect) : 1;
        if (layout.world()) {
            const double radius = size * (std::max)(1., aspect);
            return item.depth >= nearPlane - radius && !(item.depth > farPlane + radius);
        }
        if (!(item.depth >= nearPlane && item.depth <= farPlane)) return false;
        const double sx = double(scaleX) / item.depth, sy = double(scaleY) / item.depth;
        const double x = transform(0, point) * sx + centerX;
        const double y = transform(1, point) * sy + centerY;
        const double dx = size * sx, dy = size * aspect * sy;
        if (!(left <= x + dx && right >= x - dx && top <= y - dy && bottom >= y + dy))
            return false;
        item.x = float(x); item.y = float(y);
        item.dx = float(dx); item.dy = float(dy);
        return true;
    }
};

// The middle pivot and the handling of equal depths affect the blend order.
// Recurse on the smaller side so that flat particle clouds cannot exhaust the stack.
inline void sortBackToFront(int* order, int count, const Visible* items) {
    while (count > 1) {
        std::swap(order[0], order[count / 2]);
        const float pivot = items[order[0]].depth;
        int left = 1, right = count;
        while (left < right) {
            if (!(pivot > items[order[left]].depth)) {
                ++left;
            } else {
                do { --right; } while (left < right && pivot >= items[order[right]].depth);
                std::swap(order[left], order[right]);
            }
        }
        std::swap(order[0], order[left - 1]);
        if (left - 1 < count - right) {
            sortBackToFront(order, left - 1, items);
            order += right;
            count -= right;
        } else {
            sortBackToFront(order + right, count - right, items);
            count = left - 1;
        }
    }
}

struct Quad {
    Point corners[4];
    float rhw = 1;

    void screenSpace(const Visible& item, const Projection& projection) {
        const double x = item.x, y = item.y;
        const auto z = float(projection.depthScale - double(projection.depthOffset) / item.depth);
        rhw = float(1. / item.depth);
        for (int i = 0; i < 4; ++i) {
            corners[i] = {float(i & 2 ? x + item.dx : x - item.dx),
                          float(i & 1 ? y + item.dy : y - item.dy), z};
        }
    }

    void oriented(Vector center, double size, double aspect, const Basis& axes) {
        const auto x = Vector(axes.horizontal) * size;
        const Vector y = (Vector(axes.vertical) * (size * aspect)).store();
        const auto left = center - x, right = center + x.store();
        corners[0] = (left - y).store();
        corners[1] = (left + y).store();
        corners[2] = (right - y).store();
        corners[3] = (right + y).store();
    }

    void rotated(Vector center, double size, double aspect,
                 const vehicle_particles::Orientation& q, bool stretch) {
        // Only the local X and Z axes are used. Preserve intermediate float
        // stores at the same boundaries as the game's packed vertex format.
        const double x = q.x, y = q.y, z = q.z, w = q.w;
        const double ww = 2 * (w*w);
        const Vector horizontal{float(2*(x*x) - 1 + ww), float(2*(y*x) + 2*(z*w)), 2*(x*z) - 2*(y*w)};
        const Vector vertical{float(2*(y*w) + 2*(x*z)), 2*(y*z) - 2*(w*x), float(2*(z*z) - 1 + float(ww))};
        const auto v = vertical * aspect;
        const Vector vx = stretch ? vertical.store() : vertical;
        const auto right = Vector(horizontal.store());
        const auto up = Vector(vertical.store());
        corners[0] = (center - (horizontal + v) * size).store();
        corners[1] = (center + (vx * aspect - right) * size).store();
        corners[2] = (center + (right - (stretch ? Vector(v.store()) : up)) * size).store();
        corners[3] = (center + (right + (stretch ? Vector((up * aspect).store()) : up)) * size).store();
    }
};

inline void writeQuad(Byte* out, const Layout& layout, const Projection& projection,
                      const Visible& item, float defaultSize, bool swapRedBlue) {
    const auto* src = item.source;
    Quad quad;
    if (layout.world()) {
        const Vector center = load<Point>(src);
        const double size = layout.flags & Size ? load<float>(src + layout.size) : defaultSize;
        const double aspect = layout.flags & Aspect ? load<float>(src + layout.aspect) : 1;
        if (layout.flags & Rotation)
            quad.rotated(center, size, aspect, load<vehicle_particles::Orientation>(src + layout.rotation),
                         (layout.flags & Aspect) != 0);
        else
            quad.oriented(center, size, aspect, load<Basis>(src + layout.rotation));
    } else {
        quad.screenSpace(item, projection);
    }
    const auto color = layout.flags & Color ? layout.diffuse(src, swapRedBlue) : 0;
    double u = 0, v = 0;
    layout.textureCoordinates(src, u, v);
    const auto put = [&](const auto& value) {
        std::memcpy(out, &value, sizeof(value));
        out += sizeof(value);
    };
    for (int i = 0; i < 4; ++i) {
        put(quad.corners[i]);
        if (!layout.world()) put(quad.rhw);
        if (layout.flags & Color) put(color);
        put(float(i & 2 ? u + layout.du : u));
        put(float(i & 1 ? v + layout.dv : v));
    }
}
} // namespace lrc::game::particle_renderer
