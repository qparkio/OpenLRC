#include "GameSceneDiagnostics.h"
#include "GameApplicationWorld.h"
#include "GameDebugDrawing.h"
#include "GameProcessStreamingEnvironment.h"
#include "GameState.h"
#include "game/GameCarPlayerPaths.h"
#include "game/GameCubemap.h"
#include <cmath>

namespace lrc::game {
namespace {
namespace dx = dagor_native::dx9;
struct Line { NativeDebugColoredVertex start, end; };
struct LineBuffer {
    Line lines[5000];
    int count;
    NativeScoreTransform transform;
};
static_assert(offsetof(LineBuffer, count) == 0x27100);
static_assert(offsetof(LineBuffer, transform) == 0x27104);

LineBuffer& lineBuffer() {
    auto& buffer = raceCamera.get<LineBuffer, 0x5a0>();
    // Traffic can submit lines before the first diagnostics pass.
    static const bool initialized = [](LineBuffer& batch) {
        batch.transform = {{1,0,0, 0,1,0, 0,0,1, 0,0,0}};
        return true;
    }(buffer);
    return buffer;
}

void flushLines() {
    auto& batch = lineBuffer();
    if (batch.count > 0) {
        auto* driver = GameCubemapServices::Required().state.driver;
        dx::Methods(*driver).DrawUP(driver, 2, batch.count, batch.lines, sizeof(NativeDebugColoredVertex));
        batch.count = 0;
    }
}

NativeScoreVector transformedPoint(const NativeScoreTransform& basis, const NativeScoreVector& point) {
    const auto& m = basis.columns;
    return {m[0]*point.x + m[3]*point.y + m[6]*point.z + m[9],
            m[1]*point.x + m[4]*point.y + m[7]*point.z + m[10],
            m[2]*point.x + m[5]*point.y + m[8]*point.z + m[11]};
}

struct GroundOverlay {
    bool enabled = false, depth = true;
    float radius = 50, lift = 0.01f;
};
GroundOverlay ground;

void debugLine(const NativeScoreVector& p, const NativeScoreVector& q, std::uint32_t color) {
    EngineDrawDebugLine0067f8e8(p.x, p.y, p.z, q.x, q.y, q.z, color);
}

// 0067fe2c. The first segment starts on axis U and the last closes the ring.
void circle(const NativeScoreVector& center, const NativeScoreVector& u,
            const NativeScoreVector& v, float radius, std::uint32_t color, int count) {
    if (!(radius >= 0)) return;
    count = count < 3 ? 3 : (count > 64 ? 64 : count);
    const auto at = [&](int n) {
        const double angle = 6.283185307179586 * n / count;
        const float a = static_cast<float>(radius * std::cos(angle));
        const float b = static_cast<float>(radius * std::sin(angle));
        return NativeScoreVector{center.x + a*u.x + b*v.x,
            center.y + a*u.y + b*v.y, center.z + a*u.z + b*v.z};
    };
    const auto first = at(0);
    auto previous = first;
    for (int step = 1; step <= count; ++step) {
        const auto point = step == count ? first : at(step);
        AddSceneLine(&previous, &point, color);
        previous = point;
    }
}
}

void __fastcall SetSceneLineTransform(const NativeScoreTransform* basis) { // 0067fd78
    lineBuffer().transform = *basis;
}

void BeginSceneLines(bool depth, bool writeDepth) { // 0067fc98
    lineBuffer().transform = {{1,0,0, 0,1,0, 0,0,1, 0,0,0}};
    auto& state = GameCubemapServices::Required().state;
    auto* driver = state.driver;
    const auto& api = dx::Methods(*driver);
    api.SetFixedVertexFormat(driver, 0x42);
    api.EnableDepth(driver, depth);
    api.EnableDepthWrite(driver, writeDepth);
    api.SetTextureColorOperation(driver, 0, 2);
    api.SetTextureColorArgument1(driver, 0, 0);
    api.SetTextureAlphaOperation(driver, 0, 2);
    api.SetTextureAlphaArgument1(driver, 0, 0);
    api.SetTextureColorOperation(driver, 1, 1);
    api.EnableAlphaBlend(driver, 0);
    api.EnableAlphaTest(driver, 0);
    api.EnableLighting(driver, 0);
    api.SetMatrixTransform(driver, 0x100, &state.worldMatrix);
}

void EndSceneLines() { // 0067fddc
    flushLines();
    auto* driver = GameCubemapServices::Required().state.driver;
    dx::Methods(*driver).EnableDepth(driver, 1);
    dx::Methods(*driver).EnableDepthWrite(driver, 1);
}

void __fastcall AddSceneLine(const NativeScoreVector* a, const NativeScoreVector* b,
                             std::uint32_t color) { // 006800f4
    auto& batch = lineBuffer();
    batch.lines[batch.count++] = {{transformedPoint(batch.transform, *a), color},
                                  {transformedPoint(batch.transform, *b), color}};
    if (batch.count == 5000) flushLines();
}

void __stdcall AddTrafficLine(const NativeScoreVector* a, const NativeScoreVector* b,
                              std::uint32_t color) { // 00402fa8
    AddSceneLine(a, b, color);
}

void DrawStreamingRegions(NativeStreamingEnvironmentData& environment) { // 006a58d4
    auto* provider = const_cast<NativeProcessSceneController*>(environment.provider);
    if (!provider || !provider->methods) return;
    BeginSceneLines(true, true);
    for (int n = environment.regions.count; n > 0; --n) {
        const auto& region = environment.regions.entries[n-1];
        std::uint32_t color = 0xff00a0a0u;
        if (provider->methods->requested(provider, region.resourceHandle))
            color = provider->methods->ready(provider, region.resourceHandle) ? 0xffffa0a0u : 0xffc8c8c8u;
        circle({region.center.x, region.center.y, region.center.z}, {0,0,1}, {1,0,0},
               region.radius, color, 24);
    }
    EndSceneLines();
}

void DrawGameStreamingRegions() { // 0043953c
    auto* world = GameProcessStreamingEnvironment::ActiveOwner();
    if (world && world->Active()) DrawStreamingRegions(world->Native());
}

void DrawGameRoadDiagnostics() { // 0043c6ac, ai_show_new_road
    if (!raceVinyls.get<std::uint8_t, 0x118>()) return;
    auto* paths = CurrentGameCarPlayerPaths();
    if (!paths || !paths->table38.count) return;
    auto& state = GameCubemapServices::Required().state;
    dx::Methods(*state.driver).SetMatrixTransform(state.driver, 0x100, &state.worldMatrix);
    for (int n = 0; n < paths->table38.count; ++n) {
        auto* road = paths->table38.entries[n];
        if (!road) continue;
        const auto& segments = road->path.segments;
        for (int piece = 0; piece < segments.count; ++piece) {
            auto* segment = segments.entries[piece];
            if (segment) reinterpret_cast<const NativeCarPathSegmentMethods*>(segment->methods)->draw(segment);
        }
    }
    for (int n = 0; n < lrc_score_players::getActivePlayerCount(); ++n) {
        auto* player = lrc_score_players::getActivePlayer(n);
        if (!player || player->finished || !player->liveCar) continue;
        auto* car = GameCarPlayerStorage(player->liveCar);
        if (!car->vehicle || !car->path || car->path->segments.count == 0) continue;
        NativeScoreVector position{};
        WriteGameCarPathPosition(car->path, nullptr, &position, car->roadSegment, car->pathParameter);
        debugLine(position, car->vehicle->position, 0xff0000c8u);
    }
    for (int n = 0; n < paths->paths.count; ++n) {
        auto* segment = paths->paths.entries[n];
        if (!segment) continue;
        const auto* methods = reinterpret_cast<const NativeCarPathSegmentMethods*>(segment->methods);
        NativeScoreVector from{}, to{};
        methods->position(segment, &from, 0);
        methods->position(segment, &to, methods->length(segment));
        debugLine(from, to, 0xffffc800u);
    }
    for (int n = 0; n < paths->waypoints.count; ++n)
        EngineDrawDebugSphere0067f3fc(&paths->waypoints.entries[n].position, nullptr, 0.5f, 0xff00ffffu);
    for (int n = 0; n < paths->checkpoints.count; ++n) {
        const auto& checkpoint = paths->checkpoints.entries[n];
        debugLine(checkpoint.start, checkpoint.end, 0xff00ff00u);
        EngineDrawDebugSphere0067f3fc(&checkpoint.start, nullptr, checkpoint.radius, 0xff00ff00u);
        EngineDrawDebugSphere0067f3fc(&checkpoint.end, nullptr, checkpoint.radius, 0xff00ff00u);
    }
}

void ConfigureGroundOverlay(bool enabled, bool depth, float radius, float lift) {
    ground = {enabled, depth, radius, lift};
}

void DrawGamePhysicalDebugGeometry() { // 0049ce60
    if (!ground.enabled || !(ground.radius > 0)) return;
    auto& registry = GameApplicationWorldServices::Required().state.groundMeshes;
    const auto& eye = GameCubemapServices::Required().state.camera.position;
    if (registry.count <= 0) return;
    BeginSceneLines(ground.depth, false);
    for (int i = 0; i < registry.count; ++i) {
        const auto* mesh = registry.entries[i].mesh;
        if (!mesh || !mesh->vertices || !mesh->triangles || !mesh->triangleBounds) continue;
        for (int n = 0; n < mesh->triangleCount; ++n) {
            const auto& bound = mesh->triangleBounds[n];
            const float x = eye.x - bound.center.x, y = eye.y - bound.center.y, z = eye.z - bound.center.z;
            const float distance = x*x + y*y + z*z;
            if (distance > 2 * (ground.radius * ground.radius + bound.radiusSquared)) continue;
            const float range = ground.radius + std::sqrt(bound.radiusSquared);
            if (distance > range * range) continue;
            const auto& face = mesh->triangles[n];
            NativeScoreVector points[3];
            for (unsigned k = 0; k < 3; ++k) {
                points[k] = mesh->vertices[face.vertices[k]];
                points[k].y += ground.lift;
            }
            for (unsigned k = 0; k < 3; ++k)
                AddSceneLine(&points[k], &points[(k+1)%3], 0xff00cc80u);
        }
    }
    EndSceneLines();
}
}
