#pragma once
#include "RaceSceneModels.h"
#include "game/ScoreAffineTransform.h"
#include "integration/GameShaderMaterialBridge.h"
#include <cmath>

namespace {
namespace race_models {
struct Ray {
    const NativeScoreVector& start;
    const NativeScoreVector& direction;
    float& limit;
    NativeScoreVector& normal;

    bool intersect(const NativeScoreTransform& pose, const NativeScoreVector& first,
                   const NativeScoreVector& second, const NativeScoreVector& third) const {
        using lrc::game::TransformLocalPoint;
        const auto a = TransformLocalPoint(pose, first);
        const auto b = TransformLocalPoint(pose, second);
        const auto c = TransformLocalPoint(pose, third);
        const auto* m = pose.columns;
        const double cx = double(m[0])*third.x + m[9] + double(m[3])*third.y + double(m[6])*third.z;
        const double ex = double(b.x)-a.x;
        const float ey = b.y-a.y, ez = b.z-a.z;
        const double fx = cx-a.x, fy = double(c.y)-a.y, fz = double(c.z)-a.z;

        // One-sided Moller-Trumbore test. The sign bit also rejects -0
        // on a shared edge. Preserve the float stores before each comparison.
        const auto& d = direction;
        const float px = float(d.y*fz - d.z*fy);
        const double py = d.z*fx - d.x*fz, pz = d.x*fy - d.y*fx;
        const double determinant = ex*px + ey*py + ez*pz;
        if (!(determinant >= 1e-6f)) return false;
        const double sx = double(start.x)-a.x, sy = double(start.y)-a.y, sz = double(start.z)-a.z;
        const float det = float(determinant);
        const float u = float(sx*px + sy*py + sz*pz);
        if (std::signbit(u) || u > det) return false;
        const double qx = double(float(sy))*ez - double(ey)*float(sz);
        const double qy = double(float(sz))*float(ex) - double(ez)*float(sx);
        const double qz = double(ey)*float(sx) - double(float(sy))*float(ex);
        const float v = float(qx*d.x + qy*d.y + qz*d.z);
        if (std::signbit(v) || double(u) + v > det) return false;
        const double distance = (double(float(fx))*float(qx) + double(float(fy))*float(qy)
                               + double(float(fz))*float(qz)) / det;
        if (distance <= 0 || !(float(distance) < limit)) return false;
        limit = float(distance);
        return true;
    }
};

struct VertexLayout {
    int normal = -1;
    int type = 0;
    int stride = 0;
};

VertexLayout normalLayout(const lrc::game::NativeGameShaderElement& element) {
    using Channel = dagor_native::shaders::MaterialMeshChannel;
    ScoreNativeTable<Channel> channels;
    static_assert(offsetof(dagor_native::shaders::MaterialElementCode, unattributed4c) == 0x4c);
    std::memcpy(&channels, element.code->unattributed4c, sizeof(channels));
    VertexLayout layout;
    constexpr int sizes[] = {4, 8, 12, 16, 4, 4, 4, 8};
    for (int i = 0; i < channels.count; ++i) {
        const auto* channel = channels.entries[i].words;
        const auto type = unsigned(channel[2]);
        if (channel[0] == 1 && channel[1] == 0) {
            if (type != 0x20000 && type != 0x40000)
                throw std::runtime_error("Invalid normal channel type");
            layout.normal = layout.stride;
            layout.type = type;
        }
        if ((type & 0xffff) || (type >> 16) >= 8) throw std::runtime_error("Unknown channel type");
        layout.stride += sizes[type >> 16];
    }
    return layout;
}

bool traceGeometry(const lrc::game::NativeGameShaderGeometry& geometry,
                   const NativeScoreTransform& pose, const Ray& ray) {
    if (!geometry.vertexData || !geometry.faceCount || !geometry.vertexCount) return false;
    const auto layout = normalLayout(*geometry.element);
    if (layout.normal < 0) return false;
    auto* indices = geometry.vertexData->indices;
    auto* vertices = geometry.vertexData->vertices;
    using Lock = int (__thiscall*)(void*, int, int, void**, int);
    using Unlock = int (__thiscall*)(void*);
    void* indexData = nullptr;
    void* vertexData = nullptr;
    if (!guiMethod<Lock>(indices, 0x14)(indices, geometry.firstFace*2, geometry.faceCount*6, &indexData, 2))
        return false;
    if (!guiMethod<Lock>(vertices, 0x14)(vertices, geometry.firstVertex*layout.stride,
                                        geometry.vertexCount*layout.stride, &vertexData, 2)) {
        guiMethod<Unlock>(indices, 0x1c)(indices);
        return false;
    }
    bool hit = false;
    const auto* corner = static_cast<const std::uint16_t*>(indexData);
    for (int i = 0; i < geometry.faceCount; ++i, corner += 3) {
        const auto point = [&](int j) {
            return static_cast<const Byte*>(vertexData) + (corner[j] - geometry.firstVertex)*layout.stride;
        };
        NativeScoreVector a, b, c;
        std::memcpy(&a, point(0), sizeof a);
        std::memcpy(&b, point(1), sizeof b);
        std::memcpy(&c, point(2), sizeof c);
        if (!ray.intersect(pose, a, b, c)) continue;
        hit = true;
        const auto* normal = point(0) + layout.normal;
        NativeScoreVector n;
        if (layout.type == 0x20000) std::memcpy(&n, normal, sizeof n);
        else n = {float(normal[2]/255.0), float(normal[1]/255.0), float(normal[0]/255.0)};
        const auto* m = pose.columns;
        auto rotate = [&](int j) {
            return float(double(m[j])*n.x + double(m[j+3])*n.y + double(m[j+6])*n.z);
        };
        ray.normal = {rotate(0), rotate(1), rotate(2)};
    }
    guiMethod<Unlock>(indices, 0x1c)(indices);
    guiMethod<Unlock>(vertices, 0x18)(vertices);
    return hit;
}

int __fastcall traceScene(Scene* scene, void*, NativeGarageSceneResource* instance,
        const NativeScoreVector* start, const NativeScoreVector* direction, float* limit, NativeScoreVector* normal) {
    Ray ray{*start, *direction, *limit, *normal};
    bool hit = false;
    for (int i = 0; i < scene->groups.count; ++i) {
        const auto& group = scene->groups.entries[i];
        for (int j = 0; j < group.nodes.count; ++j) {
            const auto& entry = group.nodes.entries[j];
            if (entry.excluded || !entry.node) continue;
            const auto* pose = instance->methods->nodeTransform(instance, group.transformIndex);
            auto* geometry = reinterpret_cast<lrc::game::NativeGameShaderMesh*>(entry.node->mesh);
            for (const auto* pass : {&geometry->first, &geometry->second})
                for (int k = 0; k < pass->count; ++k)
                    hit |= traceGeometry(pass->entries[k], *pose, ray);
        }
    }
    return hit;
}
} // namespace race_models
}
