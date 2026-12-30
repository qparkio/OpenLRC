#include "GameGarageRasterizer.h"
#include "GamePhysicalCapsuleMath.h"
#include "integration/GameFoundationBridge.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <float.h>
#include <limits>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace dx9 = dagor_native::dx9;
using vehicle_math::Vector;
using Mask = NativeGarageBitMask;
using Box = NativeGarageBox;
using Transform = NativeScoreTransform;
using Vec = NativeScoreVector;
using Texture = NativeGarageTexture;

// Both bindings refer to the active process-lifetime visual service.
std::uint32_t* initializedMask = nullptr;
Mask* decalMask = nullptr;

void releaseDecalMask() {
    if (decalMask && decalMask->words) {
        auto* memory = decalMask->allocator;
        memory->methods->release(memory, decalMask->words);
        decalMask->words = nullptr;
        decalMask->bitCount = decalMask->wordCapacity = 0;
    }
}

// Clear the half-open bit interval without disturbing neighbouring pixels.
void clearRange(Mask& mask, unsigned first, unsigned end) {
    if (first >= end) return;
    if (first & 31) {
        const unsigned n = (std::min)(end - first, 32 - (first & 31));
        mask.words[first >> 5] &= ~(((1u << n) - 1) << (first & 31));
        first += n;
    }
    const auto full = (end - first) >> 5;
    if (full) {
        std::fill_n(mask.words + (first >> 5), full, 0u);
        first += 32 * full;
    }
    if (first < end) mask.words[first >> 5] &= ~((1u << (end - first)) - 1);
}
} // namespace

NativeGarageBitMask* ConstructNativeGarageBitMask(Mask* mask, NativeScoreAllocator* allocator) {
    *mask = {0, 0, nullptr, allocator ? allocator : GameFoundationBridge::Required().DefaultAllocator()};
    return mask;
}

bool ResizeNativeGarageBitMask(Mask* mask, int count) {
    if (count < 0) return false;
    const auto required = (unsigned(count) + 31) / 32;
    const unsigned previous = mask->bitCount;
    if (required > unsigned(mask->wordCapacity)) {
        auto* memory = mask->allocator;
        auto* data = static_cast<std::uint32_t*>(memory->methods->reallocate(
            memory, mask->words, required * sizeof(std::uint32_t)));
        if (!data) return false;
        mask->words = data;
        mask->wordCapacity = memory->methods->blockSize(memory, data) / sizeof(std::uint32_t);
        clearRange(*mask, previous, unsigned(mask->wordCapacity) * 32u);
    } else {
        clearRange(*mask, (std::min)(previous, unsigned(count)), (std::max)(previous, unsigned(count)));
    }
    mask->bitCount = count;
    return true;
}

void ClearNativeGarageBitMask(Mask* mask) {
    if (mask->bitCount > 0) std::fill_n(mask->words, (unsigned(mask->bitCount) + 31) / 32, 0u);
}

void BindGarageRasterizerState(std::uint32_t& initialized, Mask& mask) {
    if (decalMask && (decalMask != &mask || initializedMask != &initialized))
        throw std::logic_error("garage decal mask must use the single process-lifetime native owner");
    initializedMask = &initialized;
    decalMask = &mask;
}

namespace {
bool prepareMask(int pixels, bool allowOverlap) {
    if (!decalMask || !initializedMask) return false;
    if (!(*initializedMask & 1u)) {
        ConstructNativeGarageBitMask(decalMask, lrc_score_host::defaultAllocator);
        if (std::atexit(releaseDecalMask) != 0) return false;
        *initializedMask |= 1;
    }
    if (!allowOverlap && pixels > decalMask->bitCount) {
        if (!ResizeNativeGarageBitMask(decalMask, pixels)) return false;
        ClearNativeGarageBitMask(decalMask);
    }
    return true;
}

struct Channel {
    int offset = -1;
    unsigned type = 0;
    int scale = 0;

    bool valid(unsigned standard, unsigned packed) const {
        return (type == standard || type == packed) && (!scale || (scale >= 3 && scale <= 7));
    }

    void decode(float* values, const unsigned char* vertex, int count) const {
        const bool packed = type == 0x60000 || type == 0x70000;
        const float factor = scale ? 1.f / float(1u << (scale + 7)) : 1.f;
        const auto* data = vertex + offset;
        for (int i = 0; i < count; ++i) {
            if (packed) {
                std::int16_t value;
                std::memcpy(&value, data, sizeof(value));
                values[i] = float(value);
                data += sizeof(value);
            } else {
                std::memcpy(values + i, data, sizeof(float));
                data += sizeof(float);
            }
            if (scale) values[i] *= factor;
        }
    }
};

struct VertexLayout {
    Channel position, uv;
    int stride = 0;

    bool read(const NativeGarageShaderDefinition& shader, int usage, int index) {
        constexpr int width[] = {4, 8, 12, 16, 4, 4, 4, 8};
        for (int i = 0; i < shader.channelCount; ++i) {
            const auto& channel = shader.channels[i];
            const unsigned type = channel.componentType;
            if ((type & 0xffff) || type > 0x70000) return false;
            if (channel.usage == 0) {
                position = {stride, type, channel.scale};
                if (!position.valid(0x20000, 0x70000)) return false;
            }
            if (channel.usage == usage && channel.index == index) {
                uv = {stride, type, channel.scale};
                if (!uv.valid(0x10000, 0x60000)) return false;
            }
            stride += width[type >> 16];
        }
        return position.offset >= 0 && uv.offset >= 0;
    }
};

// Intersect the projector segment with the triangle plane. The caller needs
// the full plane's UV extent, so the two weights need not be inside [0,1].
bool rayTriangle(Vector a, Vector b, Vector c, Vector start, Vector end, float& u, float& v) {
    const auto ab = b - a;
    const auto ac = c - a;
    const auto normal = ab.cross(ac);
    const Vector direction = (start - end).store();
    const double denominator = normal.dot(direction);
    if (std::abs(float(denominator)) < 1.e-5f) return false;
    const auto delta = start - a;
    const double inv = 1 / denominator;
    const auto t = Vector{normal.x, float(normal.y), float(normal.z)}.dot(delta) * inv;
    if (!(t > 0 && t < 1)) return false;
    const auto offset = Vector{float(delta.x), delta.y, delta.z}.cross(direction);
    u = float(-offset.dot({ac.x, float(ac.y), float(ac.z)}) * float(inv));
    v = float(offset.dot(ab.store()) * float(inv));
    return true;
}

struct Vertex {
    Vec position;
    float u, v;
};
struct Rect {
    int left = INT_MAX, top = INT_MAX, right = INT_MIN, bottom = INT_MIN;
};

struct ProjectionRays {
    Vec nearPoint[4], farPoint[4];

    explicit ProjectionRays(const Transform& matrix) {
        const auto inverse = inverseAxes(matrix);
        const auto* t = matrix.columns + 9;
        // Corner rays run beyond both ends of the unit projection volume.
        // Preserve the unrounded translation for the very first corner.
        for (int i = 0; i < 4; ++i) {
            double nearValues[3], farValues[3];
            const int x = i == 1 || i == 2, y = i >= 2;
            for (int row = 0; row < 3; ++row) {
                const double a = float(inverse[row]);
                const double b = row == 1 ? inverse[4] : float(inverse[row + 3]);
                const double c = inverse[row + 6];
                const double shift = -t[2]*c - t[1]*b - t[0]*a;
                const auto transform = [&](double offset, double z) {
                    return a*x + offset + double(float(b))*y + float(c)*z;
                };
                nearValues[row] = transform(i == 0 ? shift : float(shift), -1);
                farValues[row] = transform(i == 0 && row == 2 ? shift : float(shift), 2);
            }
            nearPoint[i] = Vector{nearValues[0], nearValues[1], nearValues[2]}.store();
            farPoint[i] = Vector{farValues[0], farValues[1], farValues[2]}.store();
        }
    }

    bool bounds(const Vertex* vertices, NativeGarageUvRect& bounds) const {
        const auto& a = vertices[0];
        const auto& b = vertices[1];
        const auto& c = vertices[2];
        bounds = {FLT_MAX, FLT_MAX, -FLT_MAX, -FLT_MAX};
        for (int i = 0; i < 4; ++i) {
            float u, v;
            if (!rayTriangle(a.position, b.position, c.position, nearPoint[i], farPoint[i], u, v)) continue;
            const float x = float((double(b.u) - a.u)*u + a.u + (double(c.u) - a.u)*v);
            const float y = float((double(b.v) - a.v)*u + a.v + (double(c.v) - a.v)*v);
            bounds.minimumU = (std::min)(bounds.minimumU, x);
            bounds.maximumU = (std::max)(bounds.maximumU, x);
            bounds.minimumV = (std::min)(bounds.minimumV, y);
            bounds.maximumV = (std::max)(bounds.maximumV, y);
        }
        if (bounds.minimumU > bounds.maximumU || bounds.minimumV > bounds.maximumV) return false;
        const double du = double(bounds.maximumU) - bounds.minimumU;
        const double dv = double(bounds.maximumV) - bounds.minimumV;
        return float(std::sqrt(du*du + dv*dv)) >= 1.e-5f;
    }
};

// A single draw owns its locks. Release in engine order even if a later
// allocation or lock fails. A caller-owned pixel buffer stays locked.
struct DrawLocks {
    Texture* source = nullptr;
    Texture* destination = nullptr;
    dx9::IndexBufferRecord* indices = nullptr;
    dx9::VertexBufferRecord* vertices = nullptr;
    const dx9::IndexBufferMethods* indexMethods = nullptr;
    const dx9::VertexBufferMethods* vertexMethods = nullptr;
    const unsigned char* indexBytes = nullptr;
    const unsigned char* vertexBytes = nullptr;
    unsigned indexSize = 0;

    ~DrawLocks() {
        if (indices) indexMethods->Unlock(indices);
        if (vertices) vertexMethods->Unlock(vertices);
        if (source) source->methods->unlockWritable(source);
        if (destination) destination->methods->unlockWritable(destination);
    }

    bool lockMesh(const NativeGarageMeshPart& part, unsigned stride) {
        auto* ib = part.vertices->indices;
        auto* vb = part.vertices->vertices;
        if (!ib || !vb) return false;
        indexMethods = static_cast<const dx9::IndexBufferMethods*>(ib->vtableIdentity);
        vertexMethods = static_cast<const dx9::VertexBufferMethods*>(vb->vtableIdentity);
        const bool large = (indexMethods->Flags(ib) & 0x200) != 0;
        indexSize = large ? 4 : 2;
        const auto fit = [](int offset, int count, unsigned step) {
            return offset >= 0 && count >= 0 && unsigned(offset) + unsigned(count) <= UINT_MAX / step;
        };
        if (!fit(part.firstFace, part.faceCount, indexSize * 3) ||
            !fit(part.firstVertex, part.vertexCount, stride)) return false;
        const auto indexEnd = std::uint64_t(part.firstFace) + std::uint64_t(part.faceCount) * 3;
        const auto vertexEnd = unsigned(part.firstVertex) + unsigned(part.vertexCount);
        if ((ib->sizeBytes && indexEnd * indexSize > ib->sizeBytes) ||
            (vb->sizeBytes && vertexEnd * stride > vb->sizeBytes)) return false;
        void* data = nullptr;
        const auto lock = large ? indexMethods->Lock32 : indexMethods->Lock16;
        // The native firstFace field is an offset in the index stream.
        lock(ib, part.firstFace * indexSize, part.faceCount * 3u * indexSize, &data, 2);
        if (!data) return false;
        indices = ib;
        indexBytes = static_cast<const unsigned char*>(data);
        data = nullptr;
        vertexMethods->Lock(vb, part.firstVertex * stride, part.vertexCount * stride, &data, 2);
        if (!data) return false;
        vertices = vb;
        vertexBytes = static_cast<const unsigned char*>(data);
        return true;
    }

    bool triangle(Vertex* triangle, const NativeGarageMeshPart& part, const VertexLayout& layout,
                  int face, const Box& box) const {
        Vec lo{FLT_MAX, FLT_MAX, FLT_MAX}, hi{-FLT_MAX, -FLT_MAX, -FLT_MAX};
        for (unsigned i = 0; i < 3; ++i) {
            unsigned index = 0;
            std::memcpy(&index, indexBytes + (3u * face + i) * indexSize, indexSize);
            index -= part.firstVertex;
            if (index >= unsigned(part.vertexCount)) return false;
            const auto* vertex = vertexBytes + index * layout.stride;
            float xyz[3], uv[2];
            layout.position.decode(xyz, vertex, 3);
            layout.uv.decode(uv, vertex, 2);
            triangle[i] = {{xyz[0], xyz[1], xyz[2]}, uv[0], uv[1]};
            const auto& p = triangle[i].position;
            lo = {(std::min)(lo.x, p.x), (std::min)(lo.y, p.y), (std::min)(lo.z, p.z)};
            hi = {(std::max)(hi.x, p.x), (std::max)(hi.y, p.y), (std::max)(hi.z, p.z)};
        }
        return vehicle_math::intersects(lo, hi, box.minimum, box.maximum);
    }
};

struct Image {
    int width, height, pitch;
    void* pixels;

    bool describe(Texture* texture) {
        NativeGarageTextureInfo info{};
        texture->methods->info(texture, &info, 0);
        width = info.width;
        height = info.height;
        return width > 0 && height > 0 && width <= SHRT_MAX && height <= SHRT_MAX &&
            (info.flags & 0xff0000cfu) == 0xc0;
    }

    unsigned char* pixel(int x, int y) const {
        return static_cast<unsigned char*>(pixels) + std::size_t(y)*pitch + 4*x;
    }

    bool valid() const {
        return pixels && width > 0 && height > 0 && pitch >= 4 * width &&
            std::uint64_t(pitch)*height <= UINT_MAX;
    }
};

struct Color {
    int r = 0, g = 0, b = 0, a = 0;

    void accumulate(const unsigned char* bgra, float weight = 1) {
        b += int(bgra[0] * weight);
        g += int(bgra[1] * weight);
        r += int(bgra[2] * weight);
        a += int(bgra[3] * weight);
    }
};

unsigned char channel(double x) {
    // The paint shader packs eight fractional bits after rounding to float.
    const float biased = float(x + 1);
    if (biased >= 2) return 255;
    if (biased <= 1) return 0;
    return static_cast<unsigned char>((biased - 1) * 256);
}

struct Paint {
    bool modulate, solid, multiplyTint, blendAlpha;
    const NativeGarageRgb* tint;

    void blend(unsigned char* pixel, Color sample) const {
        const double alpha = float(sample.a / 255.);
        const double background = 1 - alpha;
        const double dstAlpha = float(pixel[3] / 255.);
        const double srcAlpha = modulate ? float(alpha * dstAlpha) : alpha;
        const double targetAlpha = blendAlpha ? float(1 - srcAlpha) : dstAlpha;
        const auto mix = [&](int slot, int value, float factor) {
            double color = solid ? factor : value / 255.;
            if (multiplyTint) color *= factor;
            const double previous = pixel[slot] / 255.;
            if (modulate) color *= previous;
            pixel[slot] = channel(previous*background + color*alpha);
        };
        mix(2, sample.r, tint ? tint->red : 1);
        mix(1, sample.g, tint ? tint->green : 1);
        mix(0, sample.b, tint ? tint->blue : 1);
        pixel[3] = channel(alpha * targetAlpha + float(background * dstAlpha));
    }
};

struct UvTriangle {
    Vec origin, second, third;
    double u, v, du1, dv1, du2, dv2;
    float determinant;
    double reverse;
    float pu, pv, qu, qv;

    explicit UvTriangle(const Vertex* vertices)
        : origin(vertices[0].position), second(vertices[1].position), third(vertices[2].position), u(vertices[0].u), v(vertices[0].v),
          du1(vertices[1].u - u), dv1(vertices[1].v - v), du2(vertices[2].u - u),
          dv2(vertices[2].v - v), determinant(float(du1*dv2 - dv1*du2)),
          reverse(du2*dv1 - dv2*du1) {
        const double second = du2*float(dv1) - dv2*du1;
        const double firstScale = std::abs(determinant) < 1.e-10f ? 0 : determinant;
        const double secondScale = std::abs(float(second)) < 1.e-10f ? 0 : second;
        pu = firstScale ? float(-dv2/firstScale) : 0;
        pv = firstScale ? float(du2/firstScale) : 0;
        qu = secondScale ? float(-float(dv1)/secondScale) : 0;
        qv = secondScale ? float(du1/secondScale) : 0;
    }

    Vec centerPoint(int x, int y, const Image& output) const {
        const double dx = u - float(double(x) / output.width);
        const double dy = v - float(double(y) / output.height);
        const double p = std::abs(determinant) < 1.e-10f ? 0 : (-dv2*dx + dy*du2)/determinant;
        const double q = std::abs(float(reverse)) < 1.e-10f ? 0 : (-dv1*dx + dy*du1)/reverse;
        return ((Vector(second) - origin)*p + origin + (Vector(third) - origin)*q).store();
    }

    Vector subPoint(double x, double y, const Image& output) const {
        const double dx = u - x / output.width;
        const double dy = v - y / output.height;
        return (Vector(second) - origin)*(pu*dx + pv*dy) + origin
             + (Vector(third) - origin)*(qu*dx + qv*dy);
    }
};

struct Sampler {
    const Image& source;
    const Image& output;
    const NativeGarageUvRect& uv;
    const Transform& projector;
    int x0, y0, x1, y1;
    bool nearest;

    bool contains(int x, int y) const {
        return x >= x0 && x < x1 && y >= y0 && y < y1;
    }

    double textureX(float u) const {
        return (uv.minimumU + (double(uv.maximumU) - uv.minimumU)*u)*source.width;
    }
    double textureY(float v) const {
        return (uv.minimumV + (double(uv.maximumV) - uv.minimumV)*v)*source.height;
    }

    bool single(const UvTriangle& triangle, int x, int y, Color& result) const {
        const auto p = TransformLocalPoint(projector, triangle.centerPoint(x, y, output));
        if (!(p.z >= 0 && p.z <= 1)) return false;
        const int col = int(std::floor(textureX(p.x)));
        const int row = int(std::floor(textureY(p.y)));
        if (!contains(col, row)) return false;
        result.accumulate(source.pixel(col, row));
        return true;
    }

    void filter(Color& total, float x, float y) const {
        const int col = int(std::floor(x)), row = int(std::floor(y));
        if (nearest) {
            if (contains(col, row)) total.accumulate(source.pixel(col, row));
            return;
        }
        const float u = x - col, v = y - row;
        const float weights[] = {float((1. - u)*(1. - v)), float((1. - v)*u), float((1. - u)*v), u*v};
        for (int i = 0; i < 4; ++i) {
            const int a = col + (i & 1), b = row + (i >> 1);
            if (contains(a, b)) total.accumulate(source.pixel(a, b), weights[i]);
        }
    }

    Color multisample(const UvTriangle& triangle, int x, int y) const {
        // Legacy filter rounds down throughout the four subpixel samples.
        // Restore the caller's rounding mode before mixing the channels.
        const auto rounding = _controlfp(0, 0) & _MCW_RC;
        _controlfp(_RC_DOWN, _MCW_RC);
        Color total;
        const auto* m = projector.columns;
        for (double dx : {-.5, .5}) {
            for (double dy : {-.5, .5}) {
                const auto p = triangle.subPoint(x + dx, y + dy, output);
                const auto local = p.store();
                const auto projected = TransformLocalPoint(projector, local);
                const double depth = double(m[2])*local.x + m[11] + double(m[5])*local.y + double(m[8])*local.z;
                if (!(depth >= 0 && depth <= 1)) continue;
                const float u = float(m[0]*p.x + m[9] + m[3]*p.y + m[6]*p.z);
                filter(total, float(textureX(u) - .5), float(textureY(projected.y) - .5));
            }
        }
        _controlfp(rounding, _MCW_RC);
        return {total.r / 4, total.g / 4, total.b / 4, total.a / 4};
    }
};

int wrap(int value, int bound) {
    const int remainder = value % bound;
    return remainder < 0 ? remainder + bound : remainder;
}

struct ScanConverter {
    const Sampler& sampler;
    const Paint& paint;
    const Mask* allowed;
    bool fullTriangle, overlap, singleSample;
    Rect dirty{};

    bool claim(int index) const {
        if (overlap) return true;
        const auto bit = 1u << (index & 31);
        auto& word = decalMask->words[index >> 5];
        if (word & bit) return false;
        if (allowed && (!allowed->words || index >= allowed->bitCount ||
                        !(allowed->words[index >> 5] & bit))) return false;
        word |= bit;
        return true;
    }

    void row(const UvTriangle& triangle, int y, int first, int end) {
        const auto& output = sampler.output;
        dirty.left = (std::min)(dirty.left, first);
        dirty.right = (std::max)(dirty.right, end + 1);
        const int line = wrap(y, output.height);
        for (int x = first; x < end; ++x) {
            const int col = wrap(x, output.width);
            if (!claim(line * output.width + col)) continue;
            Color color;
            if (singleSample) {
                if (!sampler.single(triangle, x, y, color)) continue;
            } else {
                color = sampler.multisample(triangle, x, y);
            }
            paint.blend(output.pixel(col, line), color);
        }
    }

    void draw(Vertex* vertices, const NativeGarageUvRect& clip) {
        if (vertices[0].v > vertices[1].v) std::swap(vertices[0], vertices[1]);
        if (vertices[0].v > vertices[2].v) std::swap(vertices[0], vertices[2]);
        if (vertices[1].v > vertices[2].v) std::swap(vertices[1], vertices[2]);
        const UvTriangle triangle(vertices);
        const auto& output = sampler.output;
        const int pad = overlap ? 0 : 1;
        int x[3], y[3];
        for (int i = 0; i < 3; ++i) {
            const double u = double(vertices[i].u)*output.width;
            const double v = double(vertices[i].v)*output.height;
            if (!(std::abs(u) < INT_MAX/4 && std::abs(v) < INT_MAX/4)) return;
            x[i] = int(u);
            y[i] = int(v);
        }
        int first = y[0], end = y[2];
        if (!fullTriangle) {
            first = (std::max)(first, int(double(clip.minimumV) * output.height));
            end = (std::min)(end, int(double(clip.maximumV) * output.height));
        }
        first -= pad;
        end += 1 + pad;
        dirty.top = (std::min)(dirty.top, first);
        dirty.bottom = (std::max)(dirty.bottom, end + 1);
        for (int line = first; line < end; ++line) {
            const int a = line < y[1] ? 0 : 1;
            const auto edge = [&](int i, int j) {
                const double f = double(line - y[i]) / (y[j] - y[i]);
                return int(x[i] + f*(x[j] - x[i]));
            };
            int left, right;
            if (y[a] == y[a+1]) {
                left = x[a];
                right = x[a+1];
            } else {
                left = edge(a, a+1);
                right = edge(0, 2);
            }
            if (left > right) std::swap(left, right);
            left -= pad;
            right += 1 + pad;
            if (!fullTriangle) {
                left = (std::max)(left, int(double(clip.minimumU)*output.width));
                right = (std::min)(right, int(double(clip.maximumU)*output.width));
            }
            row(triangle, line, left, right);
        }
    }

    void finish(Texture* destination) {
        if (dirty.left >= dirty.right || dirty.top >= dirty.bottom) return;
        const auto& output = sampler.output;
        dirty.left = (std::max)(0, dirty.left);
        dirty.top = (std::max)(0, dirty.top);
        dirty.right = (std::min)(output.width - 1, dirty.right);
        dirty.bottom = (std::min)(output.height - 1, dirty.bottom);
        // A projected UV island can lie entirely outside the texture.
        // Never feed an inverted rectangle to the driver or the bit mask.
        if (dirty.right < dirty.left || dirty.bottom < dirty.top) return;
        if (destination) destination->methods->markDirty(destination, &dirty);
        if (overlap) return;
        for (int y = dirty.top; y < dirty.bottom; ++y) {
            const int offset = y * output.width;
            clearRange(*decalMask, offset + dirty.left, offset + dirty.right + 1);
        }
    }
};
} // namespace

bool __fastcall NativeGarageRasterize(const Box* box, const Transform* projector,
        const NativeGarageUvRect* uv, Texture* source, Texture* destination, NativeGarageMeshPart* part,
        int channelUsage, int channelIndex, std::uint8_t modulate, std::uint8_t solid,
        std::uint8_t multiplyTint, const NativeGarageRgb* tint, std::uint8_t blendAlpha,
        std::uint8_t singleSample, std::uint8_t fullTriangle, std::uint8_t allowOverlap,
        std::uint8_t nearest, void* initialPixels, int initialPitch, int faceMode,
        NativeGarageImage16* image, Mask* allowed) {
    if (!box || !projector || !uv || !source || (!destination && !image) ||
        !part || !part->element || !part->element->definition || !part->vertices ||
        !part->element->definition->channels ||
        ((multiplyTint || solid) && !tint)) return false;
    Image input{}, output{};
    if (!input.describe(source)) return false;
    if (destination) {
        if (!output.describe(destination)) return false;
        output.pixels = initialPixels;
        output.pitch = initialPitch;
    } else {
        output = {image->width, image->height, 4*image->width, image + 1};
    }
    VertexLayout layout;
    if (!layout.read(*part->element->definition, channelUsage, channelIndex)) return false;

    DrawLocks locks;
    if (!source->methods->lockWritable(source, &input.pixels, &input.pitch, 0, 0, 0x10)) return false;
    locks.source = source;
    if (!output.pixels) {
        if (!destination->methods->lockWritable(destination, &output.pixels, &output.pitch, 0, 0, 0x8000))
            return false;
        locks.destination = destination;
    }
    if (!input.valid() || !output.valid() || !locks.lockMesh(*part, layout.stride)) return false;
    if (!prepareMask(output.width * output.height, allowOverlap != 0)) return false;

    const Paint paint{modulate != 0, solid != 0, multiplyTint != 0, blendAlpha != 0, tint};
    const Sampler sampler{input, output, *uv, *projector,
        (std::max)(0, int(double(uv->minimumU)*input.width)),
        (std::max)(0, int(double(uv->minimumV)*input.height)),
        (std::min)(input.width, int(double(uv->maximumU)*input.width)),
        (std::min)(input.height, int(double(uv->maximumV)*input.height)), nearest != 0};
    ScanConverter scan{sampler, paint, allowed, fullTriangle != 0, allowOverlap != 0, singleSample != 0};
    const ProjectionRays rays(*projector);
    for (int face = 0; face < part->faceCount; ++face) {
        Vertex vertices[3];
        if (!locks.triangle(vertices, *part, layout, face, *box)) continue;
        if (faceMode == 2 || faceMode == 3) {
            const Vector a = vertices[0].position;
            const auto normal = (Vector(vertices[1].position) - a).cross(Vector(vertices[2].position) - a);
            const double z = vehicle_math::rotate(*projector, normal.store()).z;
            if ((faceMode == 2 && z > 0) || (faceMode == 3 && z < 0)) continue;
        }
        NativeGarageUvRect clip{};
        if (!fullTriangle && !rays.bounds(vertices, clip)) continue;
        scan.draw(vertices, clip);
    }
    scan.finish(destination);
    return true;
}
} // namespace lrc::game
