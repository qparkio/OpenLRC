#pragma once
#include "game/ScoreReplayServices.h"
#include "core/RecoveredEvents.h"

namespace lrc::game {
// The shared activation identity already supplies the+08/+0c lifecycle slots.
// New-GUI consumers use this common13-slot prefix of the original scene
// tables. MenuScene also supplies every prefix slot in its full14-slot table;
// its final+34 leaf remains declared in NativeMenuSceneMethods.
struct NativeGameExtendedSceneMethods {
    void (__thiscall* destroy)(NativeReplaySceneActivation*,std::uint32_t);
    const char* (__thiscall* name)(NativeReplaySceneActivation*);
    void (__thiscall* activate)(NativeReplaySceneActivation*);
    void (__thiscall* deactivate)(NativeReplaySceneActivation*);
    std::uint8_t (__thiscall* mouse)(NativeReplaySceneActivation*,float x,float y,
        std::uint32_t buttons,std::uint32_t previousButtons,events::EventRecord*); //+10,RET14
    std::uint8_t (__thiscall* key)(NativeReplaySceneActivation*,std::int32_t keyCode,
        std::uint32_t keyUp,events::EventRecord*); //+14,RET0c
    std::uint8_t (__thiscall* shortcut)(NativeReplaySceneActivation*,const std::int32_t* classId); //+18,RET4
    void (__thiscall* beginFrame)(NativeReplaySceneActivation*,std::uint32_t,std::uint32_t); //+1c,RET8
    void (__thiscall* update)(NativeReplaySceneActivation*); //+20,RET0;704058 supplies no stack arguments
    void (__thiscall* render)(NativeReplaySceneActivation*); //+24
    std::uint32_t (__thiscall* getCamera)(NativeReplaySceneActivation*,NativeScoreTransform*); //+28,RET4
    void (__thiscall* setCamera)(NativeReplaySceneActivation*,const NativeScoreTransform*); //+2c,RET4
    std::uint8_t (__thiscall* showCursor)(NativeReplaySceneActivation*); //+30,AL
};
NativeReplaySceneActivation* GameCurrentScene(); //006d22d8,same GameMode/Replay009a1a68
std::uint8_t DispatchGameSceneShortcut(NativeReplaySceneActivation*,const std::int32_t* classId);
void DispatchGameSceneBeginFrame(NativeReplaySceneActivation*,std::uint32_t first,std::uint32_t second);
const NativeGameExtendedSceneMethods& GameExtendedSceneDispatch(const NativeReplaySceneActivation&) noexcept;
}

static_assert(sizeof(lrc::game::NativeGameExtendedSceneMethods)==0x34);
static_assert(offsetof(lrc::game::NativeGameExtendedSceneMethods,mouse)==0x10);
static_assert(offsetof(lrc::game::NativeGameExtendedSceneMethods,beginFrame)==0x1c);
static_assert(offsetof(lrc::game::NativeGameExtendedSceneMethods,update)==0x20);
static_assert(offsetof(lrc::game::NativeGameExtendedSceneMethods,showCursor)==0x30);
