#pragma once
#include "GameDebugDrawing.h"
#include "GameLensFlareData.h"
#include "game/GameCubemap.h"
#include <algorithm>
#include "GameState.h"
#include "car/VehicleScoreDamage.h"
#include "recovery/physical_materials.h"
#include "include/native_dx9_driver_dispatch.h"
#include "include/native_dx9_buffer_dispatch.h"
#include <cmath>
#include <cstring>
#include <stdexcept>

namespace lrc::game::lens {
namespace dx = dagor_native::dx9;
using Vector = NativeScoreVector;
using Vertex = NativeDebugBillboardVertex;
using Color = std::uint32_t;
using Driver = dx::InitializingDriver;

struct Sprite {
    dx::TextureResourceRecord* texture;
    int reserved;
    Vertex quad[4];
    Color color;
    float distance, radius;
};
struct Light {
    const Definition* definition;
    float visibility;
    Vector position;
    Sprite sprite;
    int pointCapacity, sampleArea;
    Vector* points;
    int reserved;
    int rings, segments;
    float gain;
    float* samples;
    int capacity, cursor;
    float total, radius, strength;
};
struct Flare {
    std::uint8_t reserved[0x14];
    void* query;
    int pending;
    Light* light;
    int capacity, count;
    Sprite* sprites;
    void* allocator;
};
static_assert(sizeof(Sprite) == 0x74 && sizeof(Flare) == 0x30);
static_assert(offsetof(Light, sprite) == 0x14 && offsetof(Light, total) == 0xb0);
struct Batch {
    int count, capacity;
    dx::IndexBufferRecord* indices;
    dx::VertexBufferRecord* vertices;
    int used, limit;
    unsigned format;
    int declaration;
    void* mapped;
    bool needFormat;
    dx::TextureResourceRecord* texture;

    const dx::VertexBufferMethods& buffers() const {
        return *static_cast<const dx::VertexBufferMethods*>(vertices->vtableIdentity);
    }
    void bind(Driver* d) {
        const auto& api = dx::Methods(*d);
        needFormat = false;
        const auto ok = declaration == -1 ? api.SetFixedVertexFormat(d, format)
                                          : api.BindVertexDeclaration(d, declaration);
        if (!ok) throw std::runtime_error("Cannot set lens flare vertex format");
        api.SetIndices(d, indices, 0);
    }
    void flush(Driver* d) {
        if (!count) return;
        const auto& api = dx::Methods(*d);
        if (needFormat) bind(d);
        if (vertices) {
            if (mapped && !buffers().Unlock(vertices))
                throw std::runtime_error("Cannot unlock lens flare vertices");
            mapped = nullptr;
            if (!api.SetVertexSource(d, 0, vertices, sizeof(Vertex)))
                throw std::runtime_error("Cannot bind lens flare vertices");
            used = 0;
        }
        api.SetIndices(d, indices, 0);
        if (!api.DrawIndexed(d, 4, 0, 4*count, 0, 2*count))
            throw std::runtime_error("Cannot draw lens flare quads");
        if (vertices) buffers().Swap(vertices);
        count = 0;
    }
    void setTexture(Driver* d, dx::TextureResourceRecord* value) {
        if (value == texture) return;
        flush(d);
        texture = value;
        dx::Methods(*d).BindTexture(d, 0, value);
    }
    void submit(Driver* d, const Sprite& sprite) {
        setTexture(d, sprite.texture);
        if (count >= capacity) flush(d);
        if (!vertices || used < 0 || limit - 4 < used)
            throw std::runtime_error("Insufficient lens flare vertex storage");
        if (!mapped && (!buffers().Lock(vertices, 0, 0, &mapped, 0x14) || !mapped))
            throw std::runtime_error("Cannot lock lens flare vertices");
        std::memcpy(static_cast<Vertex*>(mapped) + used, sprite.quad, sizeof(sprite.quad));
        used += 4;
        ++count;
    }
};
static_assert(offsetof(Batch, texture) == 0x28);

inline void prepare(Driver* d) {
    const auto& api = dx::Methods(*d);
    api.BindPixelProgram(d, -1);
    api.BindVertexProgram(d, -1);
    api.EnableLighting(d, 0);
    api.SetCullMode(d, 1);
    api.EnableDepthWrite(d, 0);
    api.SetTextureTransformFlags(d, 0, 0);
    api.SetTextureCoordinateIndex(d, 0, 0);
    api.EnableDepthWrite(d, 0);
    api.SetTextureColorOperation(d, 1, 1);
    api.SetTextureAlphaOperation(d, 1, 1);
    api.SetFogPipeline(d, 0);
}
inline void prepareQueries(Driver* d) {
    const auto& api = dx::Methods(*d);
    api.SetAlphaBlend(d, 1, 2);
    api.SetTextureColorOperation(d, 0, 2);
    api.SetTextureColorArgument1(d, 0, 3);
    api.SetTextureFactor(d, 0xffffffffu);
    api.SetTextureAlphaOperation(d, 0, 1);
}
inline void prepareSprites(Driver* d) {
    const auto& api = dx::Methods(*d);
    api.EnableDepth(d, 0);
    api.SetAlphaBlend(d, 5, 2);
    api.SetTextureColorOperation(d, 0, 4);
    api.SetTextureColorArgument1(d, 0, 2);
    api.SetTextureColorArgument2(d, 0, 0);
    api.SetTextureAlphaOperation(d, 0, 4);
    api.SetTextureAlphaArgument1(d, 0, 2);
    api.SetTextureAlphaArgument2(d, 0, 0);
    api.SetAlphaTest(d, 7, 1);
}
inline void restoreDepth(Driver* d) {
    const auto& api = dx::Methods(*d);
    api.EnableDepth(d, 1);
    api.EnableDepthWrite(d, 1);
}
inline void __stdcall drawRaceLine(float x,float y,float z,float x2,float y2,float z2,Color color) {
    const Vector points[]{{x,y,z},{x2,y2,z2}};
    auto* d = raceEditor.get<Driver*, 0x300c>();
    const auto& api = dx::Methods(*d);
    api.SetFixedVertexFormat(d, 2);
    api.SetTextureFactor(d, color);
    api.SetTextureColorOperation(d, 0, 2);
    api.SetTextureColorArgument1(d, 0, 3);
    api.SetTextureAlphaOperation(d, 0, 2);
    api.SetTextureAlphaArgument1(d, 0, 3);
    api.SetTextureColorOperation(d, 1, 1);
    api.EnableAlphaBlend(d, 0);
    api.EnableAlphaTest(d, 0);
    api.DrawUP(d, 3, 1, points, sizeof(Vector));
}
inline Color tint(Color color, float intensity) {
    Color result = 0;
    for (unsigned shift = 0; shift < 32; shift += 8) {
        const auto channel = static_cast<std::int64_t>(double(std::clamp(intensity, 0.0f, 1.0f)) * ((color >> shift) & 255));
        result |= (Color(channel) & 255) << shift;
    }
    return result;
}
struct Basis { Vector right, up; };
inline void update(Sprite& sprite, Vector origin, Vector delta, float radius, float intensity,
                   const Basis& basis, bool debug) {
    const double extent = double(sprite.radius) * radius;
    Vector corners[5];
    auto axis = [&](float Vector::*member) {
        const double center = origin.*member + double(delta.*member)*sprite.distance;
        const double right = basis.right.*member * extent;
        const double up = basis.up.*member * extent;
        // Match the intermediate float stores on the right side of the quad.
        const bool z = member == &Vector::z;
        const double rise = z ? up : float(up);
        const double left = center - right;
        const double edge = double(float(center)) + float(right);
        corners[0].*member = float(left + rise);
        corners[1].*member = float((z ? float(left) : left) - rise);
        corners[2].*member = float(edge - rise);
        corners[3].*member = float((z ? float(edge) : edge) + rise);
    };
    axis(&Vector::x);
    axis(&Vector::y);
    axis(&Vector::z);
    if (debug) {
        corners[4] = corners[0];
        EngineDrawDebugPolyline0067f820(corners, 5, 0xff000000);
    } else {
        const auto color = tint(sprite.color, intensity);
        for (int i = 0; i < 4; ++i) {
            sprite.quad[i].position = corners[i];
            sprite.quad[i].color = color;
        }
    }
}
inline float lightRadius(const Light& light) { return light.radius; }
inline Vector difference(Vector a, Vector b) { return {a.x-b.x,a.y-b.y,a.z-b.z}; }
inline void updateSprites(Flare& flare, const Basis& basis, bool debug) {
    auto* light = flare.light;
    if (!light) return;
    const auto& spec = *light->definition;
    const auto& camera = raceCamera.get<NativeGameCamera, 0>();
    const auto& origin = camera.position;
    if (spec.sun) {
        light->position = {origin.x + spec.distance * spec.direction.x,
                           origin.y + spec.distance * spec.direction.y,
                           origin.z + spec.distance * spec.direction.z};
    }
    const auto& p = light->position;
    const auto* view = camera.view.columns;
    const float z = p.x*view[2] + p.y*view[5] + p.z*view[8] + view[11];
    const auto* inverse = camera.inverse.columns;
    const Vector end{inverse[9] + z*inverse[6], inverse[10] + z*inverse[7], inverse[11] + z*inverse[8]};
    const auto delta = difference(end, p);
    float sourceRadius;
    if (spec.sun) {
        sourceRadius = light->radius = std::abs(std::tan(spec.angle) * z);
        light->strength = 1;
    } else {
        const auto v = difference(p, origin);
        const float distance = std::sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
        const auto span = spec.dimRange - spec.brightRange;
        const float fade = span > 0 ? (distance - spec.brightRange) / span : 0;
        light->strength = distance > spec.range ? 0 : std::clamp(1.0f - fade, 0.0f, 1.0f);
        const float k = std::clamp(distance / spec.range, 0.0f, 1.0f);
        sourceRadius = spec.nearRadius + k * (spec.farRadius - spec.nearRadius);
    }
    if (!(z > 0)) light->strength = 0;
    const auto intensity = light->strength * light->visibility;
    if (debug) {
        drawRaceLine(0,0,0,p.x,p.y,p.z,0xffffffff);
        drawRaceLine(end.x,end.y,end.z,p.x,p.y,p.z,light->sprite.color);
    }
    update(light->sprite, p, {}, sourceRadius, intensity, basis, debug);
    for (int i = 0; i < flare.count; ++i)
        update(flare.sprites[i], p, delta, light->radius, intensity, basis, debug);
}
inline void measure(Driver* d, Light& light, const Basis& basis, bool debug) {
    const auto radius = lightRadius(light);
    if (light.rings > 0 && light.segments > 0) {
        const double step = double(radius) / light.rings;
        const float turn = 6.2831855f / light.segments;
        double distance = 0;
        auto* point = light.points;
        for (int ring = 0; ring < light.rings; ++ring, distance += step) {
            double angle = 0;
            for (int i = 0; i < light.segments; ++i, angle += turn) {
                const double x = std::cos(angle)*distance;
                const double y = -std::sin(angle)*distance;
                auto axis = [&](float Vector::*member) {
                    return float(light.position.*member + x*(basis.right.*member) + y*(basis.up.*member));
                };
                *point++ = {axis(&Vector::x),axis(&Vector::y),axis(&Vector::z)};
            }
        }
    }
    if (!light.sampleArea) return;
    if (debug) {
        EngineDrawDebugPolyline0067f820(light.points, light.sampleArea, light.sprite.color);
    } else {
        const auto& api = dx::Methods(*d);
        api.SetFixedVertexFormat(d, 2);
        api.DrawUP(d, 1, light.sampleArea, light.points, sizeof(Vector));
    }
}
inline void accumulate(Light& light, int visible) {
    if (!light.samples || light.capacity <= 0 || !light.sampleArea) return;
    const auto value = double(visible) / light.sampleArea * light.gain;
    const double sample = value <= 1 ? value : 1;
    auto& previous = light.samples[light.cursor];
    light.total = float(double(light.total) - previous + sample);
    previous = float(sample);
    if (++light.cursor >= light.capacity) light.cursor = 0;
    light.visibility = light.total / light.capacity;
}
inline void traceVisibility(Light& light) {
    auto* world = raceEditor.get<void***, 0x40>();
    if (!world) return;
    auto& camera = raceCamera.get<Vector, 0>();
    Vector direction = difference(light.position, camera), normal;
    float distance = 20;
    int material = -1;
    using Trace = unsigned char (__thiscall*)(void*, Vector*, Vector*, float*, Vector*, int*);
    const bool hit = reinterpret_cast<Trace>((*world)[8])(world, &camera, &direction, &distance, &normal, &material);
    const bool blocked = hit && !car::VehicleScoreDamageServices::Required().materials.Material(material).invisibleClipping;
    accumulate(light, blocked ? 0 : light.sampleArea);
}
inline void query(Driver* d, Flare& flare, const Basis& basis) {
    if (!flare.light || !flare.light->sampleArea || !(flare.light->strength > 0)) return;
    const auto& api = dx::Methods(*d);
    if (!flare.pending) {
        api.ExecuteDriverCommand(d, 3, &flare.query, nullptr, nullptr);
        if (flare.query) measure(d, *flare.light, basis, false);
        api.ExecuteDriverCommand(d, 4, flare.query, nullptr, nullptr);
    }
    if (!flare.query) {
        traceVisibility(*flare.light);
        return;
    }
    void* wait = ++flare.pending > 3 ? reinterpret_cast<void*>(1) : nullptr;
    auto visible = static_cast<int>(api.ExecuteDriverCommand(d, 5, flare.query, wait, nullptr));
    if (visible >= 0) {
        flare.pending = 0;
        accumulate(*flare.light, visible);
    }
}
inline void submitLight(Driver* driver, Batch& batch, const Flare& flare) {
    if (!flare.light || !(flare.light->visibility > 0) || !(flare.light->strength > 0)) return;
    batch.submit(driver, flare.light->sprite);
    for (int i = 0; i < flare.count; ++i) batch.submit(driver, flare.sprites[i]);
}
inline void draw(int count, void* renderer) {
    if (!count || !renderer) return;
    auto* entries = raceRenderModules.get<Flare*, 0xf0>();
    auto* driver = raceEditor.get<Driver*, 0x300c>();
    if (!driver || !entries) throw std::logic_error("Missing scene lens flare data or DX9 driver");
    auto& batch = *static_cast<Batch*>(renderer);
    const auto& basis = raceCamera.get<Basis, 0x3c>();
    const bool debug = raceRenderModules.get<unsigned char, 0x104>() != 0;
    for (int i = 0; i < count; ++i) updateSprites(entries[i], basis, debug);
    batch.needFormat = true;
    batch.texture = nullptr;
    prepare(driver);
    prepareQueries(driver);
    dx::Methods(*driver).BindTexture(driver, 0, nullptr);
    try {
        for (int i = 0; i < count; ++i) query(driver, entries[i], basis);
        prepareSprites(driver);
        batch.bind(driver);
        for (int i = 0; i < count; ++i) submitLight(driver, batch, entries[i]);
        batch.flush(driver);
    } catch (...) {
        if (batch.mapped) batch.buffers().Unlock(batch.vertices);
        batch.mapped = nullptr;
        batch.count = batch.used = 0;
        restoreDepth(driver);
        throw;
    }
    restoreDepth(driver);
    if (debug)
        for (int i = 0; i < count; ++i)
            if (entries[i].light) measure(driver, *entries[i].light, basis, true);
}
} // namespace lrc::game::lens
