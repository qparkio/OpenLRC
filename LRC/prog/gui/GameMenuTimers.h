#pragma once
#include "GameMenuController.h"
namespace lrc::game {
NativeMenuRequest* AllocateGameMenuTimer(); //0052a5bc
void SetGameMenuTimer(std::uint8_t enabled, std::int32_t milliseconds,
    const char* script); //0052a368,fastcall,RET4
void __stdcall TickGameMenuTimers(float deltaTime); //00530afc,RET4
}
