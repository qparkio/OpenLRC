#include "GameVehicleSceneServices.h"
#include "ScoreContactEvents.h"
#include "car/VehicleDriver.h"
#include "include/native_shader_globals.h"
#include <stdexcept>

namespace {

lrc::game::GameVehicleSceneServices* activeSceneServices = nullptr;

// These bindings point at the existing world/replay owners. In particular the
// lightmap may be null:00422220 has its own complete native fallback branch.
NativeVehicleProjectorState* sceneProjectorState = nullptr;
const NativeScoreTransform* sceneIdentity = nullptr;
std::int32_t* sceneProjectorShaderIds = nullptr;
NativeVehicleSceneLightmap** sceneLightmap = nullptr;
std::uint8_t* sceneInterpolateLighting = nullptr;
std::int32_t* sceneReplayFrame = nullptr;
lrc::game::NativeReplayStorage** sceneReplayStorage = nullptr;
float* sceneReplayInterpolation = nullptr;

#include "GameVehicleSceneConstants.inc"

using lrc::car::UpdateVehicleDriverTransform;
using lrc::game::VehicleSelectedSegment;
using lrc::game::VehicleTransferValue;
using lrc::game::VehicleBodyTransform;
using lrc::game::NativeReplaySegment;
using lrc::game::NativeReplayStorage;
using lrc::game::NativeReplaySample;

extern "C" {

static void __fastcall sceneVehicleTransforms(NativeScoreVehicle*);
static void __fastcall scenePhysicalTransforms(NativeScoreVehicle*);
static void __fastcall sceneDriverPresentation(NativeScoreVehicle*, void*,
    const NativeActorPresentationData*);
static void __fastcall sceneAttachedProjector(NativeVehicleImpactEffects*);
static void __fastcall sceneParameterOwner(NativeVehicleParameterOwner*, void*,
    std::int32_t, float);
static void __fastcall sceneParameterRecord(NativeVehicleParameterRecord*, void*, float);
static void __fastcall sceneComposeSegment(NativeReplaySegment*, void*, std::uint32_t);
static void __fastcall sceneReplayTransform(NativeScoreVehicle*, std::uint32_t,
    NativeScoreTransform*);
static std::uint32_t __fastcall sceneQueryLighting(const NativeScoreVector*,
    NativeVehicleSceneLightOutput*);
static NativeVehicleSceneLightTreeNode* __fastcall sceneLightingLeaf(
    NativeVehicleSceneLightTreeNode*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
static void __fastcall sceneSetProjector(const NativeScoreTransform*, void*,
    float, float, float, float, float);
static void __fastcall sceneProjectorPerspective(float*, void*, float, float, float, float);

static std::int32_t __cdecl sceneCurrentMode() {
    return lrc::game::ScoreContactServices::Required().CurrentState();
}
static std::uint8_t __cdecl scenePlaybackEnabled() {
    return lrc::game::GameVehicleSceneServices::Required().replay.PlaybackEnabled();
}
static NativeReplaySample* __fastcall sceneReplaySample(NativeReplayStorage* storage,
    void*, std::int32_t frame, NativeScoreVehicle* vehicle, std::uint32_t parameter) {
    return lrc::game::GameVehicleSceneServices::Required().replay.SampleFromStorage(
        storage, frame, vehicle, parameter);
}
static std::int32_t __fastcall sceneResetTransition(NativeScoreVehicle* vehicle) {
    return lrc::game::GameVehicleSceneServices::Required().replay.ResetTransition(vehicle);
}
static bool __fastcall sceneShaderVector(std::int32_t name, const std::uint32_t* value) {
    return lrc::game::GameVehicleSceneServices::Required().SetShaderVector(name, value);
}
__declspec(naked) static std::uint8_t __fastcall sceneSelectedProjectorVehicle(
    NativeScoreVehicle*) {
    __asm { //00420af8, preserves the comparison flags through MOV/SETZ/RET.
        PUSH EDX
        MOV EDX,sceneProjectorState
        CMP ECX,dword ptr [EDX + 0x64]
        MOV EAX,0
        SETZ AL
        POP EDX
        RET
    }
}
__declspec(naked) static std::uint8_t __cdecl sceneProjectorEnabled() {
    __asm { //00420ae8 writes only AL.
        PUSH EDX
        MOV EDX,sceneProjectorState
        MOV AL,byte ptr [EDX + 0x40]
        POP EDX
        RET
    }
}
__declspec(naked) static void __fastcall sceneInvalidateSegment(NativeReplaySegment*) {
    __asm { //00471aa0 changes only the segment's independent-transform flag.
        MOV byte ptr [ECX + 0x74],0
        RET
    }
}

// The exported assembly supplies all prologues, native stack cleanup, x87
// comparisons and float/double stores. Calls below resolve to compiled source
// or the already recovered Engine shader-global implementation.
__declspec(naked) static void __fastcall sceneVehicleTransforms(NativeScoreVehicle*) {
    __asm {
#include "GameVehicleScene004a7868.inc"
    }
}
__declspec(naked) static void __fastcall scenePhysicalTransforms(NativeScoreVehicle*) {
    __asm {
#include "GameVehicleScene004844fc.inc"
    }
}
__declspec(naked) static void __fastcall sceneDriverPresentation(NativeScoreVehicle*,
    void*, const NativeActorPresentationData*) {
    __asm {
#include "GameVehicleScene004a81a4.inc"
    }
}
__declspec(naked) static void __fastcall sceneAttachedProjector(NativeVehicleImpactEffects*) {
    __asm {
#include "GameVehicleScene00462598.inc"
    }
}
__declspec(naked) static void __fastcall sceneParameterOwner(NativeVehicleParameterOwner*,
    void*, std::int32_t, float) {
    __asm {
#include "GameVehicleScene0041bde0.inc"
    }
}
__declspec(naked) static void __fastcall sceneParameterRecord(NativeVehicleParameterRecord*,
    void*, float) {
    __asm {
#include "GameVehicleScene0041be38.inc"
    }
}
__declspec(naked) static void __fastcall sceneComposeSegment(NativeReplaySegment*,
    void*, std::uint32_t) {
    __asm {
#include "GameVehicleScene0046f6b0.inc"
    }
}
__declspec(naked) static void __fastcall sceneReplayTransform(NativeScoreVehicle*,
    std::uint32_t, NativeScoreTransform*) {
    __asm {
#include "GameVehicleScene00509208.inc"
    }
}
__declspec(naked) static std::uint32_t __fastcall sceneQueryLighting(const NativeScoreVector*,
    NativeVehicleSceneLightOutput*) {
    __asm {
#include "GameVehicleScene00422220.inc"
    }
}
__declspec(naked) static NativeVehicleSceneLightTreeNode* __fastcall sceneLightingLeaf(
    NativeVehicleSceneLightTreeNode*, void*, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
#include "GameVehicleScene0042318c.inc"
    }
}
__declspec(naked) static void __fastcall sceneSetProjector(const NativeScoreTransform*,
    void*, float, float, float, float, float) {
    __asm {
#include "GameVehicleScene00420cec.inc"
    }
}
__declspec(naked) static void __fastcall sceneProjectorPerspective(float*, void*,
    float, float, float, float) {
    __asm {
#include "GameVehicleScene00420b9c.inc"
    }
}

}
}

namespace lrc::game {

GameVehicleSceneServices::GameVehicleSceneServices(NativeVehicleSceneState state,
    dagor_native::shaders::ShaderGlobalRuntime& shaders, ScoreReplayServices& replay) noexcept
    : state(state), replay(replay), shaders_(shaders) {}
GameVehicleSceneServices::~GameVehicleSceneServices() { Deactivate(); }
void GameVehicleSceneServices::Activate() {
    if (activeSceneServices && activeSceneServices != this)
        throw std::logic_error("Another native vehicle scene owner is active");
    activeSceneServices = this;
    sceneProjectorState = &state.projector;
    sceneIdentity = &state.identity;
    sceneProjectorShaderIds = state.projectorShaderIds;
    sceneLightmap = &state.lightmap;
    sceneInterpolateLighting = &state.interpolateLighting;
    const auto& nativeReplay = replay.NativeState();
    sceneReplayFrame = &nativeReplay.currentFrame;
    sceneReplayStorage = &nativeReplay.storage;
    sceneReplayInterpolation = &nativeReplay.interpolation;
}
void GameVehicleSceneServices::Deactivate() noexcept {
    if (activeSceneServices != this) return;
    activeSceneServices = nullptr;
    sceneProjectorState = nullptr;
    sceneIdentity = nullptr;
    sceneProjectorShaderIds = nullptr;
    sceneLightmap = nullptr;
    sceneInterpolateLighting = nullptr;
    sceneReplayFrame = nullptr;
    sceneReplayStorage = nullptr;
    sceneReplayInterpolation = nullptr;
}
GameVehicleSceneServices& GameVehicleSceneServices::Required() {
    if (!activeSceneServices) throw std::logic_error("Native vehicle scene owner is not active");
    return *activeSceneServices;
}
bool GameVehicleSceneServices::SetShaderVector(std::int32_t name, const std::uint32_t* value) {
    return dagor_native::shaders::SetShaderGlobalVector(shaders_, name, value);
}
bool GameVehicleSceneServices::SetShaderInteger(std::int32_t name, std::int32_t value) {
    return dagor_native::shaders::SetShaderGlobalInteger(shaders_, name, value);
}

__declspec(naked) void __fastcall UpdatePhysicalVehicleScene(NativeScoreVehicle*) {
    __asm {
#include "GameVehicleScene004a73f0.inc"
    }
}
__declspec(naked) void __fastcall UpdatePhysicalVehicleTransforms(NativeScoreVehicle*) {
    __asm { JMP sceneVehicleTransforms }
}
__declspec(naked) void __fastcall UpdatePhysicalObjectTransforms(NativeScoreVehicle*) {
    __asm { JMP scenePhysicalTransforms }
}
__declspec(naked) void __fastcall UpdateVehicleSceneParameter(NativeVehicleParameterOwner*,
    void*, std::int32_t, float) {
    __asm { JMP sceneParameterOwner }
}
__declspec(naked) std::uint32_t __fastcall QueryVehicleSceneLighting(const NativeScoreVector*,
    NativeVehicleSceneLightOutput*) {
    __asm { JMP sceneQueryLighting }
}
__declspec(naked) void __fastcall UpdateVehicleAttachedProjector(NativeVehicleImpactEffects*) {
    __asm { JMP sceneAttachedProjector }
}
__declspec(naked) void __fastcall SetupGameVehicleProjector(const NativeScoreTransform*, void*,
    float, float, float, float, float) {
    __asm { JMP sceneSetProjector }
}
__declspec(naked) void __fastcall ComposePhysicalSegmentTransform(NativeReplaySegment*,void*,std::uint32_t) {
    __asm JMP sceneComposeSegment
}
__declspec(naked) void __fastcall InvalidatePhysicalSegmentTransform(NativeReplaySegment*) {
    __asm JMP sceneInvalidateSegment
}
__declspec(naked) void __fastcall ReplayPhysicalVehicleTransform(NativeScoreVehicle*,std::uint32_t,NativeScoreTransform*) {
    __asm JMP sceneReplayTransform
}

}
