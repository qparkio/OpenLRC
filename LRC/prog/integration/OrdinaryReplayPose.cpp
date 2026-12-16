#include "OrdinaryReplayPose.h"

#include "game/GameVehiclePhysicsWorld.h"
#include "game/GameVehicleSceneServices.h"
#include "integration/GameReplayLua.h"

#include <stdexcept>

extern "C" {
void __cdecl lrcExp_00467b3c();
void __cdecl lrcExp_0046f868();
void __cdecl lrcExp_00470264();
void __cdecl lrcExp_00470458();
void __cdecl lrcExp_00482c4c();
}

namespace lrc::game::physical_native {
void __cdecl physicalRuntimeDependency00509860();
void __cdecl physicalRuntimeDependency006b7c8c();
}

namespace lrc::game {
namespace {
using physical_native::physicalRuntimeDependency00509860;
using physical_native::physicalRuntimeDependency006b7c8c;

const std::int32_t* replayPoseVehicleCount;
NativeScoreVehicle** const* replayPoseVehicles;
const std::int32_t* replayPoseFrame;
const float* replayPoseBlend;
NativeReplayStorage* const* replayPoseStorage;
const std::uint8_t* replayPosePaused;

#include "OrdinaryReplayPoseConstants.inc"

std::uint8_t __fastcall replayPoseSamplePresent(const NativeReplayStorage* storage, void*,
                                              std::int32_t frame, std::int32_t key) {
    //00509834: direct index and byte mask. Key validity belongs to the caller
    //and the recording. The native leaf does not use SampleFromStorage.
    const auto row = static_cast<std::uint32_t>(storage->vehicleSampleCount) *
                     static_cast<std::uint32_t>(frame) + static_cast<std::uint32_t>(key);
    const auto offset = row * static_cast<std::uint32_t>(sizeof(NativeReplaySample)) +
                        static_cast<std::uint32_t>(offsetof(NativeReplaySample, flags));
    const auto address = reinterpret_cast<std::uintptr_t>(storage->vehicleWriter->data) + offset;
    return *reinterpret_cast<const std::uint8_t*>(address) & 1u;
}

__declspec(naked) void __cdecl ordinaryReplayPoseNative005066d4() {
    __asm {
#include "OrdinaryReplayPoseBody.inc"
    }
}
}

void ApplyOrdinaryReplayPose(NativeReplaySceneActivation& scene, float dt) {
    const auto& replay=ScoreReplayServices::Required().NativeState();
    const auto& lua=GameReplayLuaServices::Required().state;
    const auto& vehicles=GameVehiclePhysicsWorld::Required().state.vehicles93130c;
    const auto* base=reinterpret_cast<const std::uint8_t*>(&scene);
    if (&vehicles!=&replay.vehicles ||
        reinterpret_cast<const std::uint8_t*>(&replay.currentFrame)!=base+0x28 ||
        reinterpret_cast<const std::uint8_t*>(&replay.interpolation)!=base+0x34) {
        throw std::logic_error("Replay pose requires canonical scene and vehicle owners");
    }
    const auto* storage=replay.storage;
    if (!storage || !storage->vehicleWriter || !storage->vehicleWriter->data ||
        storage->vehicleWriter->length < 0 || storage->vehicleSampleCount <= 0 ||
        storage->vehicleSampleCount!=storage->keys.count ||
        replay.currentFrame < 0 || replay.currentFrame >= storage->frameCount) {
        throw std::logic_error("Replay pose requires an indexed recorded frame");
    }
    const auto frameBytes=static_cast<std::uint64_t>(storage->vehicleSampleCount)*sizeof(NativeReplaySample);
    if (static_cast<std::uint64_t>(storage->frameCount) >
        static_cast<std::uint64_t>(storage->vehicleWriter->length)/frameBytes) {
        throw std::logic_error("Replay pose recording has incomplete vehicle samples");
    }
    replayPoseVehicleCount=&vehicles.count;
    replayPoseVehicles=&vehicles.entries;
    replayPoseFrame=&replay.currentFrame;
    replayPoseBlend=&replay.interpolation;
    replayPoseStorage=&replay.storage;
    replayPosePaused=&lua.paused;
    using NativeApply = void (__thiscall*)(NativeReplaySceneActivation*, float);
    reinterpret_cast<NativeApply>(&ordinaryReplayPoseNative005066d4)(&scene,dt);
}
}
