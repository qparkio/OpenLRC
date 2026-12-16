#include "GameMenuTimers.h"
#include "integration/GameGuiLua.h"
#include "game/GameTrackStorage.h"
#include "ScriptSys/ScriptRuntime.h"
#include <cstring>

namespace lrc::game {
NativeMenuRequest* AllocateGameMenuTimer() { //0052a5bc
    auto& table = GameMenuServices::Required().state.requests;
    for (std::int32_t i = 0; i < table.count; ++i)
        if (!table.entries[i].enabled) return &table.entries[i];
    auto at = table.count;
    const auto required = at + 1;
    if (required <= table.capacity) table.count = required;
    else {
        const auto requested = required > table.capacity + 8 ? required : table.capacity + 8;
        auto* previous = table.entries;
        auto* memory = table.allocator;
        const auto fits = memory->methods->hasCapacity(memory, previous, requested * 0x1c);
        const auto bytes = memory->methods->blockSize(memory, previous);
        if (fits) {
            at = table.count;
            table.capacity = bytes / 0x1c;
            // A capacity check keeps the existing allocation; it returns a
            // boolean, not the data address for this native request table.
            table.entries = previous;
            ++table.count;
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, memory, table.count, 1, 0x1c, nullptr, 8);
        }
    }
    if (at >= 0) {
        auto* entry = table.entries + at;
        if (entry) {
            track_storage::Initialize(entry->script, true);
            entry->enabled = 0;
            entry->interval = 2.0f;
            entry->elapsed = 0.0f;
        }
    }
    return table.entries + at; //native also forms this result after a negative insertion result
}
void SetGameMenuTimer(std::uint8_t enabled, std::int32_t milliseconds, const char* script) { //0052a368
    auto& table = GameMenuServices::Required().state.requests;
    NativeMenuRequest* found = nullptr;
    for (std::int32_t i = 0; i < table.count; ++i) {
        auto& entry = table.entries[i];
        if (entry.enabled && std::strcmp(script, track_storage::Text(entry.script)) == 0) {
            found = &entry;
            break;
        }
    }
    if (!enabled) {
        if (found) found->enabled = 0;
        return;
    }
    if (!found) found = AllocateGameMenuTimer();
    found->enabled = 1;
    const double thousand = 1000.0; //008fc4b8
    float interval;
    __asm {
        fild milliseconds
        fdiv thousand
        fstp interval
    }
    found->interval = interval;
    found->elapsed = 0.0f;
    lrc_score_host::assignString(&found->script, script);
}
void __stdcall TickGameMenuTimers(float deltaTime) { //00530afc
    auto& menu = GameMenuServices::Required();
    auto& table = menu.state.requests;
    auto limit = table.count;
    for (std::int32_t i = 0; i < limit; ++i) {
        auto* timer = table.entries + i; //reread the actual array on each iteration
        if (!timer->enabled) continue;
        std::uint8_t elapsed;
        __asm {
            mov ecx, timer
            fld dword ptr [ecx + 18h]
            fadd deltaTime
            fcom dword ptr [ecx + 14h]
            fnstsw ax
            sahf
            jae timerExpired
            fstp dword ptr [ecx + 18h]
            mov elapsed, 0
            jmp timerCompared
        timerExpired:
            fstp st(0)
            mov dword ptr [ecx + 18h], 0
            mov elapsed, 1
        timerCompared:
        }
        if (!elapsed) continue;
        const auto* script = track_storage::Text(timer->script);
        auto& controller = menu.state.controller;
        if (!controller.root || !controller.lua) continue;
        lua_pushstring(controller.lua, script);
        lua_gettable(controller.lua, LUA_GLOBALSINDEX);
        //00613184 is lua_type: every value other than nil reaches lua_call,
        // including booleans/numbers/tables and their native Lua errors.
        if (lua_type(controller.lua, -1) != LUA_TNIL)
            lua_call(controller.lua, 0, 0);
        else
            lua_pop(controller.lua, 1);
        limit = table.count; //callbacks can add/remove timers or reload the menu
    }
}
namespace GameGuiLua {
int setGuiTimer(lua_State* state) { //0052a2f8
    const auto enabled = lua_toboolean(state, 1);
    const double value = lua_tonumber(state, 2); //native FSTP qword before string conversion
    const auto* script = lua_tostring(state, 3);
    std::uint16_t previous, truncate;
    std::int32_t milliseconds;
    __asm {
        fld value
        fnstcw previous
        mov ax, previous
        or ax, 0c00h
        mov truncate, ax
        fldcw truncate
        fistp milliseconds
        fldcw previous
    }
    SetGameMenuTimer(enabled != 0, milliseconds, script);
    return 0;
}
}
}
