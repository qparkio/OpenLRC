#include "GameGuiLua.h"
#include "game/LadaGameMode.h"
#include "game/ScorePlayerRanking.h"
#include "game/GameTrackStorage.h"
#include "ScriptSys/ScriptRuntime.h"
#include <stdexcept>

namespace lrc::game {
namespace { GameGuiLuaServices* activeGui = nullptr; }
GameGuiLuaServices::~GameGuiLuaServices() { Deactivate(); }
void GameGuiLuaServices::Activate() {
    if (activeGui && activeGui != this) throw std::logic_error("Game GUI Lua already composed");
    activeGui = this;
}
void GameGuiLuaServices::Deactivate() noexcept { if (activeGui == this) activeGui = nullptr; }
GameGuiLuaServices& GameGuiLuaServices::Required() {
    if (!activeGui) throw std::logic_error("Game GUI Lua is not composed");
    return *activeGui;
}
void PublishFinalRaceInformation(lua_State* state) { //0052b780
    lua_pushlstring(state, "game", 4);
    lua_gettable(state, LUA_GLOBALSINDEX);
    lua_pushlstring(state, "wasInFinalRace", 14);
    lua_pushboolean(state, 1);
    lua_settable(state, -3);
    ScoreNativeTable<NativeScorePlayer*> sorted;
    sorted.initialize(lrc_score_host::defaultAllocator);
    try {
        lrc_score_players::SortRegisteredPlayers(0, &sorted);
        auto* knockedOut = sorted.entries[sorted.count - 1]; //native requires a nonempty ranking
        lua_pushlstring(state, "knockedOutPlayerName", 20);
        lua_pushstring(state, track_storage::Text(knockedOut->name));
        lua_settable(state, -3);
        lua_pushlstring(state, "isGameOver", 10);
        lua_pushboolean(state, knockedOut == lrc_score_players::localPlayer);
        lua_settable(state, -3);
        //0052b908 (called for a different player) contains only an empty SEH
        // frame and RET. It has no observable player/update operation.
        lua_pushlstring(state, "isGameWon", 9);
        lua_pushboolean(state, lrc_score_players::localPlayer->haveWonTheGame);
        lua_settable(state, -3);
        lua_pop(state, 1);
    } catch (...) { if (sorted.entries) sorted.allocator->methods->release(sorted.allocator, sorted.entries); throw; }
    if (sorted.entries) sorted.allocator->methods->release(sorted.allocator, sorted.entries);
}
void RegisterGameGuiLua(lua_State* state) { //0052e16c
    using namespace dagor::script;
    ensureGlobalTable(state, "game", false);
    auto& service = GameGuiLuaServices::Required();
    if (service.initialRaceInformationPending) {
        auto* mode = GameModeServices::Required().state.mode;
        if (mode->methods->current(mode) == 3) {
            PublishFinalRaceInformation(state);
            service.initialRaceInformationPending = 0;
        }
    }
    struct Entry { const char* name; lua_CFunction function; };
    const Entry entries[] = {
#define LRC_GAME_GUI_LUA(name, address) {#name, &GameGuiLua::name},
#include "GameGuiLuaCallbacks.inc"
#undef LRC_GAME_GUI_LUA
    };
    for (const auto& entry : entries)
        registerTableFunction(state, "game", entry.name, entry.function);
}
}
