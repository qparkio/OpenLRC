#pragma once
#include "game/GameAIStateCallbacks.h"
#include "game/GameGarageVisualServices.h"
#include "game/GameVehicleCarStorage.h"
#include "game/GameVehicleFactory.h"
#include "game/GameAISourceBindings.h"
#include "game/GameLocalCarPlayer.h"
#include <cmath>

namespace {
using lrc::game::ai_strategy::strategySelectChild;
using lrc::game::ai_strategy::strategyTrackingPoint;
using lrc::game::ai_strategy::strategyTrackingRoad;
using lrc::game::ai_strategy::strategyTrackingTurn;
using lrc::game::aiSelectOptionalRoad;
using lrc::game::CompareAIPlayerRoadPositions;

void __fastcall advanceRaceAIPlayer(NativeAIPlayer* player, void*, float dt) {
    using namespace lrc::game;
    AdvanceAIPlayerFrame(player, dt, raceAnimationActive, reinterpret_cast<BaseCarAdvance>(aiBaseAdvance),
        reinterpret_cast<PlannerAdvance>(AdvanceAIPathPlanner));
}

void __fastcall activateRaceTwoWheel(NativeAIStateStack* state, void*) {
    lrc::game::ai_strategy::chooseTwoWheelSide(state, raceAnimationRandom);
}
void __fastcall advanceRaceEvade(NativeAIStateStack* state, void*, float dt) {
    lrc::game::ai_strategy::advanceEvasion(state, dt, [] {
        lrc::game::aiAddDebugText(
            raceText_evasion_jumping, nullptr, nullptr, 0xffff0000u);
    });
}

void __fastcall releaseRaceObject(void* object) {
    if (!object) return;
    using Destroy = void (__thiscall*)(void*, std::uint32_t);
    auto* methods = readMember<const void*>(object, 0);
    readMember<Destroy>(methods, 0)(object, 1);
}

void __fastcall destroyRaceAIState(NativeAIStateStack* state, void*, std::uint32_t flags) {
    // All derived destructors switch to the abstract table before releasing children.
    state->methods = reinterpret_cast<const NativeAIStateStackMethods*>(lrcVt_009c4640);
    lrc::game::ai_strategy::destroyChildren(state, flags);
}

// The low bit is the MSVC scalar deleting destructor's storage flag.
// Some classes still supply their own native cleanup routine.
template<void (*Cleanup)()>
void __fastcall destroyRaceInstance(void* object, void*, std::uint32_t flags) {
    reinterpret_cast<void (__thiscall*)(void*)>(Cleanup)(object);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(object);
}

template<void** Base>
void __fastcall destroyRaceBase(void* object, void*, std::uint32_t flags) {
    *static_cast<void***>(object) = Base;
    if (flags & 1u) lrc_score_host::releaseAnyMemory(object);
}

struct CameraRecord {
    void** methods;
    std::uint32_t reserved[3];
    std::uint32_t mode;
    std::uint32_t reserved14;
    NativeScoreString name;
    NativeScoreVehicleController* controller;
    std::uint8_t fields[0x90 - 0x2c];
    float projectionScale;
};
static_assert(offsetof(CameraRecord, name) == 0x18);
static_assert(offsetof(CameraRecord, controller) == 0x28);
static_assert(offsetof(CameraRecord, projectionScale) == 0x90);

void __fastcall destroyRaceCamera(CameraRecord* camera, void*, std::uint32_t flags) {
    camera->methods = lrcVt_009c93a4;
    auto& name = camera->name;
    if (name.characters) name.allocator->methods->release(name.allocator, name.characters);
    if (flags & 1u) lrc_score_host::releaseAnyMemory(camera);
}

void __fastcall applyVehicleParameterMode(NativeScoreVehicle* vehicle, void*, std::uint8_t enabled) {
    lrc::game::SetPhysicalVehicleParameterMode(vehicle, enabled);
}
void updateCameraVehicle(const CameraRecord* camera, bool entering) {
    if (!camera->controller) return;
    auto* car = reinterpret_cast<NativePhysicalCarStorage*>(
        reinterpret_cast<std::uint8_t*>(camera->controller) - offsetof(NativePhysicalCarStorage, controller));
    auto* setup = reinterpret_cast<NativeGarageVisualSetup*>(car->base.base.setup);
    if (!setup->resource || !setup->resource->controller) return;
    const bool defaultMode = camera->mode == 0 || camera->mode == 0x8000;
    lrc::game::SetPhysicalVehicleParameterMode(reinterpret_cast<NativeScoreVehicle*>(car), defaultMode == entering);
}
NativeScoreVehicleController* __fastcall raceCameraController(const CameraRecord* camera) {
    return camera->controller;
}
void __fastcall enterRaceCamera(const CameraRecord* camera) { updateCameraVehicle(camera, true); }
void __fastcall leaveRaceCamera(const CameraRecord* camera) { updateCameraVehicle(camera, false); }
void __fastcall setRaceCameraProjection(const CameraRecord* camera) {
    enterRaceCamera(camera);
    racePerspectiveScale = camera->projectionScale;
    raceProjection.get<float, 4>() = std::atan(1.0f / camera->projectionScale);
}
} // namespace
