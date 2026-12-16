#pragma once

#include "game/ScoreReplayServices.h"

namespace lrc::events { struct EventRecord; }

namespace lrc::game {
const char* __fastcall ReplaySceneName00504AD8(NativeReplaySceneActivation*);
std::uint8_t __fastcall ReplaySceneMouse00504AE0(NativeReplaySceneActivation*, void* unusedEDX,
    float x, float y, std::uint32_t buttons, std::uint32_t previousButtons, events::EventRecord*);
void __fastcall UpdateReplayScene00509D94(NativeReplaySceneActivation*);
void __fastcall RenderReplaySceneOverlay00509C74(NativeReplaySceneActivation*);
// This original table entry handles both ordinary and smart replay.
std::uint32_t __fastcall ReadOrdinaryReplaySceneCamera00509994(
    NativeReplaySceneActivation*, void* unusedEDX, NativeScoreTransform*);
std::uint8_t __fastcall ReplaySceneShowCursor00504B08(NativeReplaySceneActivation*);
std::uint32_t __fastcall ReplaySceneFlag00504B1C(NativeReplaySceneActivation*);
}
