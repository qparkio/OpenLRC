#include "GameVehiclePhysicalRuntime.h"
#include "GameVehiclePhysicsWorld.h"
#include "GameVehicleSceneServices.h"
#include "GameVehicleWheelEffects.h"
#include "GameCubemap.h"
#include "GameRendererRoutines.h"
#include "integration/GameNativeShaderBuffer.h"
#include "integration/GameRenderBatch.h"
#include "GamePhysicalVector.h"
#include <cstring>
#include <new>

namespace lrc::game {
namespace {
using vehicle_math::Vector;
using RenderList = ScoreNativeTable<NativePhysicalRenderRecord>;

void enqueue(RenderList& list, NativeScoreVehicle* vehicle) {
    // The render list grows by 256 records, unlike the small simulation lists.
    if (list.count >= list.capacity) {
        auto* memory = list.allocator;
        const int requested = (list.count + 256) & ~255;
        auto* entries = static_cast<NativePhysicalRenderRecord*>(
            memory->methods->reallocate(memory, list.entries, requested * sizeof(*list.entries)));
        const auto bytes = memory->methods->blockSize(memory, entries);
        if (!entries) {
            const int at = lrc_score_host::insertArray(reinterpret_cast<void**>(&list.entries),
                &list.capacity, &list.count, memory, list.count, 1, sizeof(*list.entries), nullptr, 256);
            if (at < 0) throw std::bad_alloc();
            list.entries[at] = {vehicle, 1};
            return;
        }
        list.entries = entries;
        list.capacity = bytes / sizeof(*entries);
    }
    list.entries[list.count++] = {vehicle, 1};
}

void prepareVehicles(GameVehiclePhysicalRuntime& runtime) {
    auto& world = runtime.world.state;
    auto& list = world.vehicles931290;
    list.count = 0;
    for (int i = 0; i < world.vehicles93130c.count; ++i) {
        auto* v = world.vehicles93130c.entries[i];
        if (!v) continue;
        auto& body = *reinterpret_cast<NativePhysicalObjectStorage*>(v);
        NativeScoreVector position = body.position;
        if (ScoreReplayServices::Required().PlaybackEnabled())
            ReplayVehicleRoadPosition(&position, v, v->replayParameter);
        const auto& view = runtime.cubemap.state.camera.view;
        const Vector p = vehicle_math::axis(view, 0) * position.x + vehicle_math::axis(view, 3)
            + vehicle_math::axis(view, 1) * position.y + vehicle_math::axis(view, 2) * position.z;
        if (p.squared() > body.visibleDistanceSquared) {
            body.reflectionRenderState = 0;
        } else if (p.z <= -body.objectRadius) {
            body.reflectionRenderState = 1;
        } else {
            body.reflectionRenderState = 2;
            v->methods->updateScene(v);
            enqueue(list, v);
        }
    }
}

using DrawVehicle = void (__thiscall*)(NativeScoreVehicle*, float);
void drawOpaque(NativeScoreVehicle* v, float opacity) {
    reinterpret_cast<DrawVehicle>(v->methods->unknown58[1])(v, opacity);
}

// Only the six reject planes matter here. A partially clipped mark still
// needs to reach the shader, so no distinction is needed for fully inside.
bool visibleWheelMark(const NativeWheelEffectStorage& mark, const float* m, const float* extents,
                      Vector camera, float renderDistance) {
    const Vector center = mark.center;
    const double r = mark.radius;
    if (!((center - camera).length() - r < renderDistance)) return false;
    const double z = center.x * m[2] + m[14] + center.y * m[6] + center.z * m[10];
    const double dz = r * extents[2];
    if (!(z + dz > 0)) return false;
    auto project = [&](int row) {
        return center.x * m[row] + center.y * m[row + 4] + center.z * m[row + 8] + m[row + 12];
    };
    const double w = project(3), dw = r * extents[3];
    if (w - dw < z - dz) return false;
    const double spread = double(float(w)) + float(dw);
    const double x = project(0), dx = r * extents[0];
    if (!(x + dx > -spread) || double(float(x)) - float(dx) > spread) return false;
    const double y = project(1), dy = r * extents[1];
    return y + dy > -float(spread) && y - dy <= float(spread);
}
} // namespace

void PrepareGamePhysicalVehicles(std::int32_t) {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    if (!runtime.state.renderSuppressed) prepareVehicles(runtime);
}

void DrawGamePhysicalVehiclesOpaque() {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    if (runtime.state.renderSuppressed) return;
    EngineBeginRenderCall0064d138();
    const auto& list = runtime.world.state.vehicles931290;
    for (int i = 0; i < list.count; ++i) {
        const auto& item = list.entries[i];
        if (item.vehicle && item.renderValue == 1) drawOpaque(item.vehicle, 1);
    }
    EngineEndRenderCall0064d7ec();
    DrawGameRoadCubemapMarkers();
}

void DrawGamePhysicalVehiclesTransparent() {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    if (runtime.state.renderSuppressed) return;
    EngineBeginRenderCall0064d138();
    const auto& list = runtime.world.state.vehicles931290;
    for (int i = 0; i < list.count; ++i) {
        const auto item = list.entries[i];
        if (!item.vehicle) continue;
        if (item.renderValue != 1) drawOpaque(item.vehicle, item.renderValue);
        // The opaque callback can update both the list and the opacity.
        const auto next = list.entries[i];
        if (next.vehicle)
            reinterpret_cast<DrawVehicle>(next.vehicle->methods->unknown58[2])(next.vehicle, next.renderValue);
    }
    EngineEndRenderCall0064d7ec();
}

void PrepareGamePhysicalWheelEffects() {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    auto& matrices = GameRenderBatchServices::Required().matrices;
    dagor_native::shaders::ResetShaderMatrixState(matrices);
    dagor_native::shaders::ShaderAffineMatrix identity;
    std::memcpy(identity.value, runtime.scene.state.identity.columns, sizeof(identity.value));
    SetGameShaderWorldTransform(&identity);
    const auto* matrix = dagor_native::shaders::GetCachedShaderWorldViewProjection(matrices);
    const auto* extents = dagor_native::shaders::GetCachedShaderProjectionAxisExtents(matrices);
    const auto& list = runtime.wheelEffects.state.allStorage;
    for (int i = 0; i < list.count; ++i) {
        auto& mark = *list.entries[i];
        if (mark.active && !mark.updating)
            mark.visible = visibleWheelMark(mark, matrix->value, extents,
                runtime.cubemap.state.camera.position, runtime.state.wheelRenderDistance);
    }
}

void DrawGamePhysicalWheelEffects() {
    auto& runtime = GameVehiclePhysicalRuntime::Required();
    const auto& list = runtime.wheelEffects.state.allStorage;
    auto* buffer = reinterpret_cast<NativeGameShaderBuffer*>(runtime.state.wheelRenderer);
    if (!buffer || !list.count) return;
    EngineBeginRenderCall0064d138();
    for (int i = 0; i < list.count; ++i) {
        const auto& mark = *list.entries[i];
        if (mark.active && mark.visible && mark.vertices.count >= 4) {
            AppendNativeShaderBufferGeometry(buffer, mark.vertices.entries, mark.vertices.count,
                mark.indices.entries, mark.indexCount / 3);
            buffer = reinterpret_cast<NativeGameShaderBuffer*>(runtime.state.wheelRenderer);
        }
    }
    FlushNativeShaderBuffer(buffer);
    EngineEndRenderCall0064d7ec();
}
} // namespace lrc::game
