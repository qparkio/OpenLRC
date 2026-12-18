#pragma once
#include "game/ScoreAffineTransform.h"
#include "integration/GameTrackCameraSelection.h"
#include "integration/GameRaceRenderState.h"
#include "recovery/foundation_datablock.h"

namespace lrc::game {
NativeReplaySceneGate* aiSceneGate();
}
namespace {
namespace camera_state {
using Transform = NativeScoreTransform;
using Vector = NativeScoreVector;
struct State {
    void** methods;
    int usage, identifier;
    Byte enabled, visible, padding[2];
    Word mode, mask;
    NativeScoreString name;
    NativeScoreVehicleController* target;
    Transform transform, inverse;
    Byte inverseValid, pad[3];
    float scale;
};
static_assert(sizeof(State) == 0x94 && offsetof(State, inverse) == 0x5c);
struct Animation {
    State state;
    lrc::game::NativeTrackCameraCatalog* catalog;
    lrc::game::NativeNewGamePreviewPosition* position;
    Byte available, bound;
};
static_assert(offsetof(Animation, bound) == 0x9d);
void initialize(State& camera, void** methods) {
    camera.methods = methods;
    camera.usage = 0;
    camera.identifier = -1;
    camera.enabled = camera.visible = 1;
    camera.mode = camera.mask = 0xffff;
    camera.name = {0, 0, nullptr, raceEditor.get<NativeScoreAllocator*, 0x4434>()};
    camera.target = nullptr;
    camera.transform = {{1,0,0, 0,1,0, 0,0,1, 0,0,0}};
    camera.inverseValid = 0;
    camera.scale = 1.7f;
}
Animation* __fastcall initAnimatedCamera(Animation* camera) {
    initialize(camera->state, lrcVt_009cb60c);
    camera->catalog = nullptr;
    camera->position = nullptr;
    camera->available = camera->bound = 0;
    return camera;
}
struct Follow {
    State state;
    lrc::game::NativeReplaySceneStage* alternate;
    Vector targetOffset, cameraOffset;
    Vector velocity;
    Byte clip, boundToCar, pad[2];
    float collisionRadius;
    Vector friction, spring;
    float linearSpring, timeDivisor;
    ScoreNativeTable<lrc::foundation::Vector4> shakes;
    float* samples;
    int size, cursor;
    float total;
    float rotation, rotationThreshold, wheelAngle;
};
static_assert(offsetof(Follow, samples) == 0xf4 && sizeof(Follow) == 0x110);
void initFollow(Follow& camera, void** methods) {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4430>();
    initialize(camera.state, methods);
    camera.shakes.initialize(heap);
    camera.alternate = nullptr;
    camera.samples = nullptr;
    camera.samples = static_cast<float*>(heap->methods->allocate(heap, 5 * sizeof(float)));
    if (!camera.samples) throw std::bad_alloc();
    std::fill_n(camera.samples, 5, 0.f);
    camera.size = 5;
    camera.cursor = 0;
    camera.total = 0;
    camera.boundToCar = 0;
}
void initAnimatedFollow(Follow& camera, void** methods) {
    initFollow(camera, methods);
    writeMember(&camera, 0x114, Vector{});
    writeMember(&camera, 0x120, Byte{1});
}
Follow* __fastcall initChaseCamera(Follow* camera) {
    initAnimatedFollow(*camera, lrcVt_009cb59c);
    writeMember(camera, 0x130, Vector{});
    writeMember(camera, 0x12c, 1.f);
    return camera;
}
Follow* __fastcall initChaseCameraVariant(Follow* camera) {
    initAnimatedFollow(*camera, lrcVt_009cb5d4);
    writeMember(camera, 0x13c, Vector{});
    writeMember(camera, 0x138, Byte{0});
    return camera;
}
void __fastcall deleteFollow(Follow* camera, void*, unsigned flags) {
    if (camera->samples) lrc_score_host::releaseAnyMemory(camera->samples);
    camera->samples = nullptr;
    camera->shakes.release();
    destroyRaceCamera(reinterpret_cast<CameraRecord*>(camera), nullptr, flags);
}
void __fastcall deleteWithBuffers(Byte* camera, void*, unsigned flags) {
    for (unsigned offset : {0x164u, 0x154u, 0xe0u}) {
        auto* buffer = readMember<void*>(camera, offset);
        if (buffer) lrc_score_host::releaseAnyMemory(buffer);
        writeMember(camera, offset, Word{0});
    }
    reinterpret_cast<ScoreNativeTable<lrc::foundation::Vector4>*>(camera + 0xd0)->release();
    destroyRaceCamera(reinterpret_cast<CameraRecord*>(camera), nullptr, flags);
}

using lrc::game::inverseAxes;
Transform inverseOf(const Transform& matrix) {
    const auto* m = matrix.columns;
    const auto inverse = inverseAxes(matrix);
    Transform result;
    for (int j = 0; j < 9; ++j) result.columns[j] = float(inverse[j]);
    for (int row = 0; row < 3; ++row) {
        const double x = result.columns[row];
        const double y = row == 0 ? result.columns[3] : inverse[row+3];
        result.columns[9+row] = float(-(x*m[9] + y*m[10] + inverse[row+6]*m[11]));
    }
    return result;
}
template<bool InverseFirst>
void __fastcall matrices(State* camera, void*, Transform* inverse, Transform* world) {
    if (!camera->inverseValid) {
        camera->inverse = inverseOf(camera->transform);
        camera->inverseValid = 1;
    }
    if (InverseFirst) *inverse = camera->inverse;
    *world = camera->transform;
    if (!InverseFirst) *inverse = camera->inverse;
}
void __fastcall liveMatrices(State* camera, void*, Transform* inverse, Transform* world) {
    *world = camera->transform;
    *inverse = inverseOf(camera->transform);
}
void __fastcall storedMatrices(State* camera, void*, Transform* inverse, Transform* world) {
    *inverse = camera->inverse;
    *world = camera->transform;
}
void __fastcall mounted(State* camera, void*, float) {
    auto* target = camera->target;
    if (!target) return;
    Transform basis;
    target->methods->writeTransform(target, &basis);
    const auto mount = readMember<Transform>(camera, 0x94);
    const auto* m = basis.columns;
    for (int column = 0; column < 12; column += 3) {
        const auto* v = mount.columns + column;
        for (int row = 0; row < 3; ++row) {
            double value = double(m[row])*v[0] + double(m[row+3])*v[1] + double(m[row+6])*v[2];
            if (column == 9) value += m[row+9];
            camera->transform.columns[column+row] = float(value);
        }
    }
}
void __fastcall animate(Animation* camera, void*, float time) {
    auto& state = camera->state;
    if (!camera->bound && camera->catalog) {
        lrc::game::bindRaceCameraGate(camera->catalog, nullptr, lrc::game::aiSceneGate());
        lrc::game::track_catalog::bindTrackCameraPlayer(camera->catalog, nullptr, state.target);
        camera->bound = 1;
    }
    if (!state.target) return;
    Transform basis;
    state.target->methods->writeTransform(state.target, &basis);
    if (!camera->catalog || !camera->position) return;
    Vector point{basis.columns[9], basis.columns[10], basis.columns[11]};
    if (lrc::game::track_catalog::sampleTrackCamera(camera->catalog, nullptr, camera->position,
            time, &point, &state.transform, &state.scale)) {
        state.inverseValid = 0;
        racePerspectiveScale = state.scale;
        raceProjection.get<float, 4>() = std::atan(1.f / state.scale);
    }
}
void __fastcall setStageTarget(State* camera, void*, NativeScoreVehicleController* target) {
    camera->target = target;
    auto* stage = lrc::game::CurrentGameCameraStage(lrc::game::aiSceneGate());
    if (stage) {
        auto* animation = reinterpret_cast<lrc::game::NativeTrackCameraAnimation*>(stage);
        Transform t;
        alignas(4) Byte scratch[0x30];
        animation->methods->transform(animation, scratch, &t);
        Vector point{t.columns[9], t.columns[10], t.columns[11]};
        guiMethod<void (__thiscall*)(State*, Vector*)>(camera, 0x28)(camera, &point);
    }
    guiMethod<void (__thiscall*)(State*)>(camera, 0x10)(camera);
}
} // namespace camera_state
} // namespace
