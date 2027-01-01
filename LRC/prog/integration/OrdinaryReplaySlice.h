#pragma once

#include "integration/GameRaceReplayLifecycle.h"

namespace lrc::game {

struct NativeReplaySmartStep;

// Inspect the live recording without seeking or changing any of its cursors.
bool CanPlayRecordedRace(const NativeReplayStorage&) noexcept;

struct OrdinaryReplayPosition {
    std::int32_t& frame;               // 009320E8, ReplayScene+28
    std::int32_t& eventCursor;         // 009320EC, ReplayScene+2c
    std::int32_t& lookaheadCursor;     // 009320F0, ReplayScene+30
    float& interpolation;             // 009320F4, ReplayScene+34
    float& elapsedTime;               // 0093213C, GameReplayLua::currentTime
    float& replayTime;                // 00932140, GameReplayLua::otherTime
};

enum class OrdinaryReplayAdvance { Advanced, RewindRequired, InvalidRecording };

// Normal clock/index block of 00505A44. The caller owns wrap/reset and stop.
OrdinaryReplayAdvance AdvanceOrdinaryReplayClock(const NativeReplayStorage&, OrdinaryReplayPosition);

// Rebuilds lap flags from the negative-time prefix without consuming events.
bool RewindOrdinaryReplayPosition(NativeReplayStorage&, OrdinaryReplayPosition);

// Normal path of 00506474. False means an invalid index or event record.
bool DispatchOrdinaryReplayEvents(NativeReplayStorage* const&, OrdinaryReplayPosition,
                                  const NativeRaceReplayLifecycleState&);

enum class SmartReplayAdvance { NoSteps, Advanced, StepChanged, RewindRequired, InvalidRecording };

// 005060FC. The caller owns vehicle/camera transitions and the native reset.
SmartReplayAdvance AdvanceSmartReplayClock(NativeReplayStorage&, const ScoreNativeTable<NativeReplaySmartStep>&,
                                          std::int32_t& stepIndex, OrdinaryReplayPosition);

bool DispatchSmartReplayEvents(NativeReplayStorage* const&, OrdinaryReplayPosition,
                               const NativeRaceReplayLifecycleState&, const NativeReplaySmartStep&);

// 00506684, after event callbacks which can change the sample clock.
bool UpdateOrdinaryReplayInterpolation(const NativeReplayStorage&, OrdinaryReplayPosition);

}
