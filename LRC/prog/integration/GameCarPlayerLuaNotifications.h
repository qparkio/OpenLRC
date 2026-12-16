#pragma once
#include <cstdint>
struct lua_State;

namespace lrc::game {
lua_State* GetMenuLua(); //005307f0, canonical controller009323c0.lua+1c
void __fastcall InvokeGameMenuFunction(const char*); //00530a98, gated by root009323f0
void __fastcall ShowGameMenuMessage(std::int32_t, const char*); //0051fe50, ECXkind/EDXtext
void __fastcall ShowGameMenuPopup(std::int32_t kind, std::int32_t count,
    const char* const* lines); //0051fd68, RET4
}
