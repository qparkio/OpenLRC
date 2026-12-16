#include "GameCarPlayerLuaNotifications.h"
#include "gui/GameMenuController.h"
#include <cstring>

namespace lrc::game {
lua_State* GetMenuLua() { return GameMenuServices::Required().state.controller.lua; }

void __fastcall InvokeGameMenuFunction(const char* name) { //00530a98
    auto& controller = GameMenuServices::Required().state.controller;
    if (!controller.root || !controller.lua) return;
    lua_pushstring(controller.lua, name);
    lua_gettable(controller.lua, LUA_GLOBALSINDEX);
    if (!lua_type(controller.lua, -1)) lua_settop(controller.lua, -2);
    else lua_call(controller.lua, 0, 0); //00613844, propagates native VM exception
}

void __fastcall ShowGameMenuPopup(std::int32_t kind, std::int32_t count,
    const char* const* lines) {
    if (auto* vm = GetMenuLua()) {
        lua_pushlstring(vm, "addPopup", 8);
        lua_gettable(vm, LUA_GLOBALSINDEX);
        if (!lua_type(vm, -1)) { lua_settop(vm, -2); return; }
        lua_pushnumber(vm, static_cast<double>(kind));
        lua_newtable(vm);
        const auto table = lua_gettop(vm);
        for (std::int32_t index = 0; index < count; ++index) {
            lua_pushnumber(vm, static_cast<double>(index + 1));
            lua_pushstring(vm, lines[index]);
            lua_settable(vm, table);
        }
        lua_call(vm, 2, 0);
    }
}

void __fastcall ShowGameMenuMessage(std::int32_t kind, const char* text) { //0051fe50
    //The native EH cleanup owns only Tab storage. Its temporary char* items
    //are explicitly freed after the Lua call on the normal path.
    struct LineTable {
        ScoreNativeTable<char*> value;
        LineTable() { value.initialize(lrc_score_host::defaultAllocator); }
        ~LineTable() noexcept(false) {
            if (value.entries) value.allocator->methods->release(value.allocator, value.entries);
        }
    } lines;
    const char* start = text;
    const char* cursor = text;
    for (;;) {
        ++cursor; //native scans from text+1; it does not repair an empty input
        const auto ch = *cursor;
        if (ch != '\r' && ch != '\n' && ch) continue;
        const auto length = static_cast<std::int32_t>(cursor - start);
        if (length) {
            auto* memory = lrc_score_host::temporaryAllocator;
            auto* line = static_cast<char*>(memory->methods->allocate(memory, length + 1));
            std::memcpy(line, start, length);
            line[length] = 0;
            lines.value.append(line);
        }
        if (!ch) break;
        start = ++cursor; //skip one separator, then resume the original preincrement
    }
    const auto count = lines.value.count; //native captures count/items before Lua lookup
    auto* items = lines.value.entries;
    if (auto* vm = GetMenuLua()) {
        lua_pushlstring(vm, "addPopup", 8); //009d46b0, exact8byte string
        lua_gettable(vm, LUA_GLOBALSINDEX);
        if (!lua_type(vm, -1)) lua_settop(vm, -2);
        else {
            lua_pushnumber(vm, static_cast<double>(kind));
            lua_newtable(vm);
            const auto table = lua_gettop(vm);
            for (std::int32_t i = 0; i < count; ++i) {
                lua_pushnumber(vm, static_cast<double>(i + 1));
                lua_pushstring(vm, items[i]);
                lua_settable(vm, table); //00613728
            }
            lua_call(vm, 2, 0);
        }
    }
    for (std::int32_t i = 0; i < lines.value.count; ++i)
        lrc_score_host::releaseAnyMemory(lines.value.entries[i]);
}
}
