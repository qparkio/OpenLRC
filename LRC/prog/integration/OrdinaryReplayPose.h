#pragma once

#include "game/ScoreReplayServices.h"

namespace lrc::game {

// Invoke the original native pose/collision stage with the canonical recorded scene.
void ApplyOrdinaryReplayPose(NativeReplaySceneActivation&, float dt);

extern "C" void __fastcall ReplayOrdinaryBeginFrame(NativeReplaySceneActivation*, void*, std::uint32_t, std::uint32_t);

}
