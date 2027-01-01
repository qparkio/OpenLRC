#include "GameSceneDiagnostics.h"
#include "GameApplicationWorld.h"
#include "GameDebugDrawing.h"
#include "GameProcessStreamingEnvironment.h"
#include "GameState.h"
#include "game/GameCarPlayerPaths.h"
#include "game/GameCubemap.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "game/GameVehicleFactoryLoaders.h"
#include "GameApplicationStartup.h"
#include "core/ConsoleValues.h"
#include <algorithm>
#include <cstring>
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
    bool wire = false, info = false;
};
GroundOverlay ground;
bool wheelOverlay = false;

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
    if (!paths || !paths->resources.count) return;
    auto& state = GameCubemapServices::Required().state;
    dx::Methods(*state.driver).SetMatrixTransform(state.driver, 0x100, &state.worldMatrix);
    for (int n = 0; n < paths->resources.count; ++n) {
        auto* road = paths->resources.entries[n];
        if (!road) continue;
        const auto& segments = road->path.segments;
        for (int piece = 0; piece < segments.count; ++piece) {
            auto* segment = segments.entries[piece];
            if (segment) segment->draw();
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
        NativeScoreVector from{}, to{};
        segment->position(&from, 0);
        segment->position(&to, segment->length());
        debugLine(from, to, 0xffffc800u);
    }
    for (int n = 0; n < paths->waypoints.count; ++n)
        EngineDrawDebugSphere0067f3fc(&paths->waypoints.entries[n].position, nullptr, 0.5f, 0xff00ffffu);
    for (int n = 0; n < paths->checkpoints.count; ++n) {
        const auto& checkpoint = paths->checkpoints.entries[n];
        debugLine(checkpoint.firstCopy, checkpoint.secondCopy, 0xff00ff00u);
        EngineDrawDebugSphere0067f3fc(&checkpoint.firstCopy, nullptr, checkpoint.radius, 0xff00ff00u);
        EngineDrawDebugSphere0067f3fc(&checkpoint.secondCopy, nullptr, checkpoint.radius, 0xff00ff00u);
    }
}

void SetWheelOverlay(bool enabled) { wheelOverlay = enabled; }

void ConfigureGroundOverlay(bool enabled, bool depth, float radius, float lift, bool wire) {
    ground = {enabled, depth, radius, lift, wire};
}

void GroundOverlayCommand(char* const* args, int count) {
    auto& host = GameApplicationStartupServices::Required();
    const auto print = [&](const char* format, auto... values) {
        console::PrintConsole(host.console, host.consoleFormatting, format, values...);
    };
    const auto is = [&](const char* op) { return count > 1 && !_stricmp(args[1], op); };
    if (count == 1) ground.enabled = !ground.enabled;
    else if (is("wire") || is("trans")) ground.wire = is("wire");
    else if (is("ztest")) ground.depth = count < 3 ? !ground.depth : console::ParseBoolean(args[2]);
    else if (is("info")) {
        ground.info = !ground.info;
        if (ground.info) {
            auto& views = GameVehiclePhysicalRuntime::Required().materialViews;
            for (int i = 0; i < views.MaterialCount(); ++i) {
                if (auto* mat = views.Material(i))
                    print("\n%3d #%02X%02X%02X %s (physics %d, camera %d)", i,
                        mat->color.r, mat->color.g, mat->color.b, mat->name.characters ? mat->name.characters : "",
                        mat->physicsCollision, mat->cameraCollision);
            }
        }
    } else if (count >= 3 && (is("rad") || is("gnd"))) {
        const float value = float(console::ParseReal(args[2]));
        if (!std::isfinite(value) || (is("rad") && value < 0)) {
            print("\nInvalid clip mesh value\n");
            return;
        }
        (is("rad") ? ground.radius : ground.lift) = value;
    } else if (is("1") || is("0") || is("on") || is("off")) ground.enabled = console::ParseBoolean(args[1]);
    else {
        print("\nvisclipmesh [1|0|wire|trans|ztest [1|0]|gnd offset|rad radius|info]\n");
        return;
    }
    print("\nvisclipmesh %s %s ztest=%d rad=%.2f gnd=%.3f info=%d\n",
          ground.enabled ? "ON" : "OFF", ground.wire ? "wire" : "trans",
          int(ground.depth), ground.radius, ground.lift, int(ground.info));
}

namespace {
void drawSuspension() {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    auto* car = runtime.state.selectedVehicle;
    if (!car || !car->bodies || !car->wheels || car->methods->isPhysicalObject(car)) return;
    BeginSceneLines(false, false);
    const auto* wheels = reinterpret_cast<const NativePhysicalFactoryWheel*>(car->wheels);
    for (int i = 0; i < car->wheelCount; ++i) {
        const auto& w = wheels[i];
        const auto link = [&](int from, int to, std::uint32_t color) {
            const int a = w.bodyIndices[from], b = w.bodyIndices[to];
            if (unsigned(a) >= unsigned(car->bodyCount) || unsigned(b) >= unsigned(car->bodyCount)) return;
            AddSceneLine(&car->bodies[a].position, &car->bodies[b].position, color);
        };
        link(0, 1, 0xff40c0ffu);
        link(2, 3, 0xffffff40u);
        link(0, 2, 0xfff0f0f0u);
        link(1, 3, 0xfff0f0f0u);
        const auto contact = w.contact >= 0.f ? 0xff40ff40u : 0xffff4040u;
        link(2, 4, contact);
        link(3, 4, contact);
    }
    EndSceneLines();
}

bool intersectsSphere(const NativeScoreVector& p, float radius, const NativeScoreVector (&v)[3],
                      const NativeScoreVector& normal) {
    auto difference = [](const auto& a, const auto& b) -> NativeScoreVector {
        return {a.x-b.x, a.y-b.y, a.z-b.z};
    };
    auto dot = [](const auto& a, const auto& b) { return a.x*b.x + a.y*b.y + a.z*b.z; };
    const float r2 = radius * radius;
    const auto plane = dot(normal, difference(p, v[0]));
    if (plane*plane > r2 * dot(normal, normal)) return false;
    bool positive = false, negative = false;
    for (int i = 0; i < 3; ++i) {
        const auto edge = difference(v[(i+1)%3], v[i]), offset = difference(p, v[i]);
        const float len = dot(edge, edge);
        const auto k = len > 0 ? std::clamp(dot(offset, edge)/len, 0.f, 1.f) : 0.f;
        const NativeScoreVector delta{offset.x-k*edge.x, offset.y-k*edge.y, offset.z-k*edge.z};
        if (dot(delta, delta) <= r2) return true;
        const NativeScoreVector cross{edge.y*offset.z-edge.z*offset.y, edge.z*offset.x-edge.x*offset.z,
                                      edge.x*offset.y-edge.y*offset.x};
        const auto side = dot(normal, cross);
        positive |= side > 0;
        negative |= side < 0;
    }
    return positive != negative;
}
}

void DrawGamePhysicalDebugGeometry() {
    if (wheelOverlay) drawSuspension();
    if (!ground.enabled || !(ground.radius > 0)) return;
    auto& registry = GameApplicationWorldServices::Required().state.groundMeshes;
    if (!registry.entries || registry.count <= 0) return;
    auto& scene = GameCubemapServices::Required().state;
    const auto& eye = scene.camera.position;
    auto& views = GameVehiclePhysicalRuntime::Required().materialViews;
    const int count = views.MaterialCount();
    std::vector<std::uint32_t> colors(count, 0);
    auto* driver = scene.driver;
    auto& api = dx::Methods(*driver);
    BeginSceneLines(ground.depth, false);
    // Keep batches small even on dense streaming sectors. DrawUP consumes
    // the vertices immediately and no mesh pointer survives the frame.
    NativeDebugColoredVertex vertices[3 * 256];
    int used = 0;
    auto flush = [&] {
        if (used) api.DrawUP(driver, 4, used / 3, vertices, sizeof(NativeDebugColoredVertex));
        used = 0;
    };
    if (!ground.wire) {
        api.SetCullMode(driver, 1);
        api.EnableAlphaBlend(driver, 1);
        api.SetAlphaBlend(driver, 5, 6);
    }
    for (int i = 0; i < registry.count; ++i) {
        const auto& entry = registry.entries[i];
        const auto* mesh = entry.mesh;
        if (!mesh || !mesh->vertices || !mesh->triangles || !mesh->triangleBounds || mesh->vertexCount <= 0) continue;
        const auto outside = [&](float p, float lo, float hi) {
            return p + ground.radius < lo || p - ground.radius > hi;
        };
        if (outside(eye.x, mesh->minimum.x, mesh->maximum.x) ||
            outside(eye.y, mesh->minimum.y, mesh->maximum.y) ||
            outside(eye.z, mesh->minimum.z, mesh->maximum.z)) continue;
        for (int n = 0; n < mesh->triangleCount; ++n) {
            const auto& bound = mesh->triangleBounds[n];
            const float x = eye.x - bound.center.x, y = eye.y - bound.center.y, z = eye.z - bound.center.z;
            if (x*x + y*y + z*z > 2 * (ground.radius * ground.radius + bound.radiusSquared)) continue;
            const auto& indices = mesh->triangles[n].vertices;
            const auto total = unsigned(mesh->vertexCount);
            if (unsigned(indices[0]) >= total || unsigned(indices[1]) >= total || unsigned(indices[2]) >= total) continue;
            NativeScoreVector points[]{mesh->vertices[indices[0]], mesh->vertices[indices[1]], mesh->vertices[indices[2]]};
            if (!intersectsSphere(eye, ground.radius, points, bound.normal)) continue;
            const int id = entry.triangleMaterials ? entry.triangleMaterials[n] : -1;
            std::uint32_t color = 0x8000cc80u;
            if (id >= 0 && id < count) {
                if (!colors[id]) {
                    if (const auto* material = views.Material(id)) {
                        const auto c = material->color;
                        colors[id] = ((c.a ? unsigned(c.a) : 128u) << 24) | (c.r << 16) | (c.g << 8) | c.b;
                    }
                }
                if (colors[id]) color = colors[id];
            }
            for (auto& point : points) point.y += ground.lift;
            if (ground.wire) {
                for (int k = 0; k < 3; ++k)
                    AddSceneLine(&points[k], &points[(k+1)%3], color | 0xff000000u);
            } else {
                for (auto point : points) vertices[used++] = {point, color};
                if (used == 3*256) flush();
            }
        }
    }
    flush();
    if (!ground.wire) {
        api.SetCullMode(driver, 3);
        api.EnableAlphaBlend(driver, 0);
    }
    EndSceneLines();
}
}
