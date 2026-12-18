#pragma once

#include <cstdint>

struct NativeScoreVehicle;
namespace lrc::events { struct EventRecord; }

namespace lrc::game {
struct NativeReplaySceneActivation;
struct NativeReplaySceneGate;
struct NativeReplaySceneStage;

void SelectOrdinaryReplayRacerCamera(NativeReplaySceneGate&, std::int32_t groupIndex);
bool SelectSmartReplayRecordedCamera(NativeReplaySceneGate&, NativeScoreVehicle*, NativeReplaySceneStage*);
bool AdvanceSmartReplayPlayerCamera(NativeReplaySceneGate&, NativeScoreVehicle*);
extern "C" void __fastcall ReplayOrdinaryActivate(NativeReplaySceneActivation*);
extern "C" void __fastcall ReplayOrdinaryDeactivate(NativeReplaySceneActivation*);
extern "C" std::uint8_t __fastcall ReplayOrdinaryKeyboard(NativeReplaySceneActivation*, void*,
    std::int32_t key, std::uint32_t down, events::EventRecord*);
void ResetReplayScene(NativeReplaySceneActivation&);
void __fastcall StopGameReplayPlayback(std::uint8_t resume);
}
