#include "GameReplayOrdinaryScene.h"
#include "OrdinaryReplaySlice.h"
#include "OrdinaryReplayPose.h"

#include "game/GameVehiclePhysicalStorage.h"
#include "gui/GameMenuController.h"
#include "integration/GameCameraSelection.h"
#include "integration/GameCarPlayerLuaNotifications.h"
#include "integration/GameCurrentScene.h"
#include "integration/GameState.h"
#include "integration/GameProcessCameraGate.h"
#include "integration/GameRacePhysicalSceneServices.h"
#include "integration/GameReplayLua.h"

#include <cstring>
#include <stdexcept>

extern "C" {
void __cdecl lrcFn_00505ec0();
void __cdecl lrcFn_00510b34();
void __cdecl lrcFn_006e0a38();
}

namespace lrc::game {
namespace {
constexpr float replayStep = 0.01f;
constexpr std::uint32_t invisibleReplayVehicle = 0x10000u;

void StopReplay(ScoreReplayServices& replay) {
    const auto fromCommandLine = static_cast<std::uint8_t>(replay.PlaybackSceneActive());
    __asm {
        mov cl, fromCommandLine
        call lrcFn_00510b34
    }
}

void ResetRecordedRace(NativeReplaySceneActivation& scene) {
    raceReplay.get<float, 0x58>() = -1.0f;
    raceReplay.get<float, 0x5c>() = -1.0f;
    using Reset=void (__thiscall*)(NativeReplaySceneActivation*);
    reinterpret_cast<Reset>(&lrcFn_00505ec0)(&scene);
}

void RewindRecordedRace(NativeReplaySceneActivation& scene, NativeReplayStorage& storage,
                        OrdinaryReplayPosition position) {
    if (!RewindOrdinaryReplayPosition(storage, position))
        throw std::logic_error("Ordinary replay could not restore its pre-start lap history");
    ResetRecordedRace(scene);
}

void ApplySmartReplayStep(NativeReplayStorage& storage, const NativeReplaySmartStep& step) {
    const auto& players = storage.registeredVehicles;
    if (storage.playerCount < 0 || storage.playerCount > players.count ||
        (storage.playerCount && !players.entries) || step.playerIndex >= storage.playerCount)
        throw std::logic_error("Smart replay vehicle bindings are incomplete");
    for (std::int32_t index=0;index<storage.playerCount;++index) {
        auto* vehicle = players.entries[index];
        if (!vehicle) continue;
        auto* bytes = reinterpret_cast<std::uint8_t*>(vehicle);
        vehicle->resetting = 0;
        bytes[0x300] = 0;
        std::memset(bytes+0x5ec,0,3*sizeof(float));
    }
    if (raceReplay.get<void*, 0x8c>()) return; // ReplayScene +6c owns camera placement.
    auto* vehicle = step.playerIndex < 0 ? storage.negativeVehicle : players.entries[step.playerIndex];
    auto& gate = GameProcessCameraGate::Required().Backing();
    BindRaceCameraController(&gate,nullptr,vehicle ? &vehicle->controller : nullptr,0);
    using SelectNextStage=void (__thiscall*)(NativeCameraGateBacking*,std::uint32_t);
    reinterpret_cast<SelectNextStage>(&lrcFn_006e0a38)(&gate,4);
    gate.methods->start(&gate);
}

bool AdvanceSmartReplayFrame(NativeReplaySceneActivation& scene, const NativeReplayState& native,
                             const GameReplayLuaState& lua, OrdinaryReplayPosition position) {
    auto& stepIndex = raceReplay.get<std::int32_t, 0x80>();
    const auto previous = stepIndex;
    const auto& sequence = lua.smartSequence;
    const auto result = AdvanceSmartReplayClock(*native.storage,sequence,stepIndex,position);
    switch (result) {
    case SmartReplayAdvance::InvalidRecording:
        throw std::logic_error("Smart replay frame or sequence index is incomplete");
    case SmartReplayAdvance::NoSteps:
        return false;
    case SmartReplayAdvance::RewindRequired:
        ResetRecordedRace(scene);
        break;
    case SmartReplayAdvance::StepChanged:
        ApplySmartReplayStep(*native.storage,sequence.entries[stepIndex]);
        break;
    case SmartReplayAdvance::Advanced:
        break;
    }
    if (!DispatchSmartReplayEvents(native.storage,position,GameRaceReplayLifecycleServices::Required().state,
                                   sequence.entries[stepIndex]) ||
        !native.storage || !UpdateOrdinaryReplayInterpolation(*native.storage,position))
        throw std::logic_error("Smart replay could not dispatch its recorded events");
    return previous > stepIndex;
}

bool AdvanceOrdinaryReplayFrame(NativeReplaySceneActivation& scene, const NativeReplayState& native,
                                OrdinaryReplayPosition position) {
    const auto previous=position.frame;
    const auto advance=AdvanceOrdinaryReplayClock(*native.storage,position);
    if (advance==OrdinaryReplayAdvance::InvalidRecording)
        throw std::logic_error("Ordinary replay frame index is incomplete");
    if (advance==OrdinaryReplayAdvance::RewindRequired)
        RewindRecordedRace(scene,*native.storage,position);
    if (!DispatchOrdinaryReplayEvents(native.storage,position,GameRaceReplayLifecycleServices::Required().state) ||
        !native.storage || !UpdateOrdinaryReplayInterpolation(*native.storage,position))
        throw std::logic_error("Ordinary replay could not dispatch its recorded events");
    return previous > position.frame;
}

void SelectVisibleGroup(NativeReplaySceneGate& gate, bool smartMode) {
    const auto groups=gate.groupCount;
    const auto current=gate.selected;
    if (groups <= 1 || current < 0 || current >= groups) return;
    auto next=(current+1)%groups;
    while (next!=current) {
        if (const auto* controller=QueryGameCameraController(gate.groups[next])) {
            const auto* storage=reinterpret_cast<const NativeCameraControllerProbePrefix*>(
                reinterpret_cast<const std::uint8_t*>(controller)-0x360);
            if (!(storage->flags&invisibleReplayVehicle)) {
                if (smartMode) SelectGameCamera(&gate,nullptr,next,~0u);
                else SelectOrdinaryReplayRacerCamera(gate,next);
                return;
            }
        }
        next=(next+1)%groups;
    }
}

void PublishVehiclePresence(NativeReplayStorage& storage, std::int32_t frame, bool smartMode) {
    if (storage.vehicleSampleCount <= 0 || storage.vehicleSampleCount!=storage.keys.count ||
        !storage.keys.entries || !storage.vehicleWriter || !storage.vehicleWriter->data ||
        storage.vehicleWriter->length < 0) {
        throw std::logic_error("Ordinary replay vehicle samples are not indexed");
    }
    const auto frameBytes=static_cast<std::uint64_t>(storage.vehicleSampleCount)*sizeof(NativeReplaySample);
    if (frame < 0 || frame >= storage.frameCount || static_cast<std::uint64_t>(frame)+1 >
        static_cast<std::uint64_t>(storage.vehicleWriter->length)/frameBytes) {
        throw std::logic_error("Ordinary replay vehicle presence frame is incomplete");
    }
    const auto* first=storage.vehicleWriter->data+static_cast<std::size_t>(frameBytes*frame);
    for (std::int32_t index=0;index<storage.vehicleSampleCount;++index) {
        auto* vehicle=storage.keys.entries[index].vehicle;
        if (!vehicle) throw std::logic_error("Ordinary replay recorded a missing vehicle");
        const auto sample=first+index*sizeof(NativeReplaySample);
        const bool invisible=(sample[offsetof(NativeReplaySample,flags)]&2u)!=0;
        const bool newlyInvisible=invisible && !(vehicle->flags250&invisibleReplayVehicle);
        if (invisible) vehicle->flags250|=invisibleReplayVehicle;
        else vehicle->flags250&=~invisibleReplayVehicle;
        if (newlyInvisible) SelectVisibleGroup(*NativeGameCameraGate(),smartMode);
    }
}

void ResetExpiredTrickLabel(float& timer, bool deviceLabel) {
    if (!(timer>=0.0f)) return;
    const auto next=static_cast<double>(timer)+replayStep;
    if (next<=2.0f) {
        timer=static_cast<float>(next);
        return;
    }
    timer=-1.0f;
    if (auto* vm=GetMenuLua()) {
        lua_pushlstring(vm,"setCurTrickLabel",16);
        lua_gettable(vm,LUA_GLOBALSINDEX);
        if (!lua_type(vm,-1)) {
            lua_settop(vm,-2);
            return;
        }
        lua_pushboolean(vm,deviceLabel);
        lua_pushnumber(vm,-1.0);
        lua_pushboolean(vm,0);
        lua_call(vm,3,0);
    }
}
}

extern "C" void __fastcall ReplayOrdinaryBeginFrame(NativeReplaySceneActivation* scene, void*,
                                                   std::uint32_t first, std::uint32_t second) {
    if (scene!=&raceReplay.get<NativeReplaySceneActivation, 0x20>())
        throw std::logic_error("Unexpected ordinary replay scene identity");
    if (auto* wrapped=raceReplay.get<NativeReplaySceneActivation*, 0x44>())
        DispatchGameSceneBeginFrame(wrapped,first,second);
    auto& replay=ScoreReplayServices::Required();
    const auto& native=replay.NativeState();
    const auto& lua=GameReplayLuaServices::Required().state;
    if (lua.paused && !lua.progressSuppressed) return;
    if (lua.stopRequested) {
        lua.stopRequested=0;
        StopReplay(replay);
        return;
    }
    if (!native.storage) throw std::logic_error("Ordinary replay has no recorded storage");
    OrdinaryReplayPosition position{native.currentFrame,native.eventCursor,
        raceReplay.get<std::int32_t, 0x50>(),native.interpolation,lua.currentTime,lua.otherTime};
    const bool smartMode=lua.smartMode != 0;
    const auto wrapped=smartMode ? AdvanceSmartReplayFrame(*scene,native,lua,position)
                                 : AdvanceOrdinaryReplayFrame(*scene,native,position);
    PublishVehiclePresence(*native.storage,position.frame,smartMode);
    if (!lua.progressSuppressed) {
        auto& duration=raceReplay.get<float, 0x6c>();
        const auto next=static_cast<double>(duration)+replayStep;
        if (next>0.03f) {
            duration=0.0f;
            InvokeGameMenuFunction("updateProgress");
        } else duration=static_cast<float>(next);
    }
    if (!raceReplayFinished && wrapped) {
        if (!lua.progressSuppressed) StopReplay(replay);
        return;
    }
    ApplyOrdinaryReplayPose(*scene,replayStep);
    auto* gate=NativeGameCameraGate();
    using AdvanceGate=void (__thiscall*)(NativeReplaySceneGate*,float);
    const auto* methods=*reinterpret_cast<const std::uintptr_t* const*>(gate);
    reinterpret_cast<AdvanceGate>(methods[6])(gate,replayStep);
    ResetExpiredTrickLabel(raceReplay.get<float, 0x5c>(),false);
    ResetExpiredTrickLabel(raceReplay.get<float, 0x58>(),true);
}
}
