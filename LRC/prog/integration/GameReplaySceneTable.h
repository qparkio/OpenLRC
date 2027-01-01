#pragma once

#include "GameCurrentScene.h"

namespace lrc::game {
struct NativeExtendedReplaySceneMethods {
    NativeGameExtendedSceneMethods prefix;
    std::uint32_t (__thiscall* flag34)(NativeReplaySceneActivation*);
};
static_assert(sizeof(NativeExtendedReplaySceneMethods) == 0x38);
static_assert(offsetof(NativeExtendedReplaySceneMethods, flag34) == 0x34);

struct OrdinaryReplaySceneCallbacks {
    decltype(NativeGameExtendedSceneMethods::activate) activate;
    decltype(NativeGameExtendedSceneMethods::deactivate) deactivate;
    decltype(NativeGameExtendedSceneMethods::key) key;
    decltype(NativeGameExtendedSceneMethods::beginFrame) beginFrame;
};

// Publishes the existing original-image object with the original table identity.
// Lifecycle owners establish and retire the state behind the callbacks.
NativeReplaySceneActivation& PublishOrdinaryReplayScene(const OrdinaryReplaySceneCallbacks&);
NativeReplaySceneActivation& OrdinaryReplayScene() noexcept;
bool IsOrdinaryReplayScene(const NativeReplaySceneActivation*) noexcept;
NativeReplaySceneActivation* ReplayCameraDelegate(const NativeReplaySceneActivation&);
void RetireOrdinaryReplayScene();
NativeReplaySceneActivation* __fastcall DestroyOrdinaryReplayScene00504A1C(
    NativeReplaySceneActivation*, void* unusedEDX, std::uint32_t flags);
}
