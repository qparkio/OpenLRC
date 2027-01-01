#include "GameUserPreferencesLua.h"
#include "game/GameCareer.h"
#include "game/GameSavedProfiles.h"
#include "game/GameTrackStorage.h"
#include "game/ReplayExport.h"
#include "recovery/resource_paths.h"
#include "lifted/RaceResultEncoding.h"
#include <cstdio>
#include "GamePreferenceMethods.h"
#include "GameLuaStrings.h"
#include "GameState.h"
#include "GameDeferredActions.h"
#include "game/GamePlayerActors.h"
#include "ScriptSys/ScriptRuntime.h"
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

#include "GameRaceGuiDialog.h"
#include "GameReplaySceneTable.h"
#include "OrdinaryReplaySlice.h"
#include "LrcLog.h"
#include "GameAudioScene.h"
#include "game/GameModeRoutines.h"
#include "game/GameCarPlayer.h"
#include "game/LadaGameMode.h"
#include "game/ScoreGameplayNative.h"
#include "game/ScoreReplayServices.h"
#include "game/PlayerTab.h"
#include "game/scoremods.h"
#include "GameFoundationBridge.h"

namespace lrc::game {
bool CanShowSmartReplay() {
    const auto* recording = raceReplay.get<NativeReplayStorage*, 0x94>();
    return recording && recording->frameCount > 100 && CanPlayRecordedRace(*recording);
}

void AddRecordedRaceActions(lua_State* vm) {
    // The distributed menu retains both handlers but some versions omit
    // their list items. Use its own font, localisation and item constructor.
    auto* recording = raceReplay.get<NativeReplayStorage*, 0x94>();
    if (!recording || SavedProfileNetworkActive() || raceShop.get<std::uint8_t, 0x138>()) return;
    if (!CanPlayRecordedRace(*recording) || recording->frameCount < 2) {
        LrcLog("[REPLAY] Results have no complete recording (%d frames, %d players, %d samples)\n",
            recording->frameCount, recording->playerCount, recording->vehicleSampleCount);
        return;
    }
    constexpr char addItems[] = R"lua(
        local smart = endrace.canShowSmartReplay()
        if not root or not menuItem or not items or not handleItem then return end
        local list = root:findNode("gameMenuList")
        if not list then return end
        local initial = list:itemCount()
        local function add(name, key)
            for i = 1, list:itemCount() do
                local item = list:getItem(i)
                if item and item.name == name then return end
            end
            list:addItemLast(menuItem(name, dagor.getLocText(key)))
        end
        add("replay", "endrace_replay")
        if smart then add("smartreplay", "endrace_smartreplay") end
        local extra = list:itemCount() - initial
        if extra > 0 and itemH and listH and listH > 0 then
            local unit = list.rect.height / listH
            list.rect.ySize.pixels = list.rect.ySize.pixels + unit * itemH * extra
            if initial < 4 and list:itemCount() >= 4 then
                list.rect.yOffset.pixels = list.rect.yOffset.pixels - unit * 60
            end
            list:recalcRect()
        end
    )lua";
    const auto top = lua_gettop(vm);
    if (luaL_loadbuffer(vm, addItems, sizeof(addItems)-1, "OpenLRC replay menu") == 0 &&
        lua_pcall(vm, 0, 0, 0) == 0) {
        LrcLog("[REPLAY] Results: %d frames, %d events\n", recording->frameCount, recording->eventCount);
    } else LrcLog("[REPLAY] Menu extension: %s\n", lua_tostring(vm, -1));
    lua_settop(vm, top);
}
}

namespace {
// getEndRaceExportResults returns exactly two Lua strings.
int exportResults(lua_State* state) {
    using namespace lrc::game;
    const auto* career = racePlayers.get<NativeGameCareer*, 0x1e4>();
    const auto* race = career ? career->currentRace : nullptr;
    const auto* profile = NativeSavedProfileOwner().selected;
    const auto* player = lrc_score_players::getLocalPlayer();
    const auto stem = lrc::foundation::paths::FileStem(race ? track_storage::Text(race->layout) : "");
    char time[64];
    std::snprintf(time, sizeof(time), "%.3f", player ? player->finishTime : 0.0f);
    const auto text = "#" + stem + "#" + time + "###" +
        (profile ? track_storage::Text(profile->name) : "Unnamed") + "#";
    GameLuaString encoded;
    encodeRaceResult(&encoded.value, text.c_str());
    const auto path = SaveNextReplay();
    lua_pushstring(state, encoded.CStr());
    lua_pushstring(state, path.c_str());
    return 2;
}
int endRaceNext(lua_State*) {raceReplay.get<std::uint8_t, 0x1bd>()=1;return 0;} //00512550
int endRacePrevious(lua_State*) {raceReplay.get<std::uint8_t, 0x1be>()=1;return 0;} //0051255c
int endRacePlaceBonus(lua_State*) {return 0;} //007ef7e8 is XOR EAX,EAX;RET in the original
int endRacePlayerMods(lua_State* vm) {
    lrc_score_players::getLocalPlayer()->liveCar->modifiers->pushStatistics(vm);
    return 1;
}
int endRaceCancelled(lua_State* vm) {
    lua_pushboolean(vm, lrc_score_players::getLocalPlayer()->cancelledRace);
    return 1;
}
int endRaceRenderProgress(lua_State* vm) {
    const int total = raceReplay.get<int, 0x1b4>();
    const int rendered = raceReplay.get<int, 0x1b8>();
    lua_pushnumber(vm, rendered < total ? rendered * 100.0 / total : -1.0);
    return 1;
}
int endRaceSmartReplayAvailable(lua_State* vm) {
    lua_pushboolean(vm, lrc::game::CanShowSmartReplay());
    return 1;
}
void openResults() {
    raceReplay.get<std::uint8_t, 0x1bf>() = 0;
    raceReplay.get<int, 0x1c0>() = 1;
    lrc::game::LoadGameMenu("resources/gui/scripts/race/RaceResults.gui");
}
template<bool Smart>
void playRecordedRace() {
    using namespace lrc::game;
    auto* storage = raceReplay.get<NativeReplayStorage*, 0x94>();
    auto* local = lrc_score_players::getLocalPlayer();
    auto& scene = OrdinaryReplayScene();
    if (GameCurrentScene() != &raceReplay.get<NativeReplaySceneActivation, 0x1a0>() ||
        !IsOrdinaryReplayScene(&scene) || !storage || !CanPlayRecordedRace(*storage) ||
        (Smart && storage->frameCount <= 100) || !local || !PhysicalPlayerVehicle(local)) return;
    StopGameAudio(0);
    raceSmartMode = Smart;
    SetGameSceneActivation(&scene);
}
int queueReplay(lua_State* vm) {
    return lua_toboolean(vm, 1)
        ? lrc::game::QueueLuaAction<playRecordedRace<true>>(vm)
        : lrc::game::QueueLuaAction<playRecordedRace<false>>(vm);
}
void finishRace() {
    using namespace lrc::game;
    StopGameAudio(1);
    ClearGameMenu();
    auto*& mode = racePlayers.get<NativeLadaGameMode*, 0x1c0>();
    const bool restart = mode->methods->startup(mode) == 1;
    if (!lrc_score_players::getActivePlayerCount()) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\LRC/prog/game\\EndRace.cpp", 0x86);
        diagnostics.FatalWithShutdown("No race players at end of race");
    }
    for (int i = 0; i < lrc_score_players::getActivePlayerCount(); ++i)
        lrc_score_players::getActivePlayer(i)->liveCar->modifiers->clear();
    SetGameSceneActivation(nullptr);
    const int next = restart ? 1 : (raceShop.get<std::uint8_t, 0x13c>() ? 0 : 3);
    mode->methods->transition(mode, next);
}
void registerEndRace(lua_State* state) {
    using namespace dagor::script;
    ensureGlobalTable(state,"endrace",false);
    const struct {const char* name;lua_CFunction callback;} entries[]{
        {"switchToRaceStats",lrc::game::QueueLuaAction<openResults>},
        {"onNextScreen",endRaceNext},{"onPrevScreen",endRacePrevious},
        {"getCurPlayerScoreMods",endRacePlayerMods},
        {"getBonusForTakenPlace",endRacePlaceBonus},
        {"didPlayerCancelRace",endRaceCancelled},
        {"getRenderProgress",endRaceRenderProgress},
        {"showReplay",queueReplay},
        {"canShowSmartReplay",endRaceSmartReplayAvailable},
        {"getEndRaceExportResults",exportResults},
        {"replayRace",lrc::game::RestartRaceFromLua},{"endRace",lrc::game::QueueLuaAction<finishRace>}};
    for(const auto& entry:entries)registerTableFunction(state,"endrace",entry.name,entry.callback);
}
void pushName(lua_State* state, const char* text) {
    lrc::game::GameLuaString name(text);
    lua_pushstring(state, name.CStr());
}
//00516774. The generated wrappers follow actual metatable __parent names.
// No visited-set or cycle guard is present in the original recursion.
void* findNamedUserdata(lua_State* state, std::int32_t index, const char* name) {
    if (!name || !*name) return nullptr;
    if (auto* result = luaL_checkudata(state, index, name)) return result;
    const auto previous = lua_gettop(state);
    lua_pushstring(state, name);
    lua_gettable(state, LUA_REGISTRYINDEX);
    if (lua_gettop(state) == previous) return nullptr;
    lua_pushliteral(state, "__parent");
    lua_gettable(state, -2);
    lrc::game::GameLuaString parent("");
    if (!lua_isnil(state, -1)) parent.Assign(lua_tostring(state, -1));
    lua_pop(state, 2);
    return parent.Empty() ? nullptr : findNamedUserdata(state, index, parent.CStr());
}
int equalPreferences(lua_State* state) { //00615abc
    const auto* first = static_cast<NativeUserPreferences**>(lua_touserdata(state, 1));
    const auto* second = static_cast<NativeUserPreferences**>(lua_touserdata(state, 2));
    lua_pushboolean(state, first == second || (first && second && *first == *second));
    return 1;
}
int writePreferenceField(lua_State* state) { //005147cc, no direct writable properties
    lrc::game::UserPreferencesLuaArgument(state, 1);
    lua_remove(state, 1);
    lrc::game::GameLuaString field(lua_tostring(state, 1));
    lrc::game::GameLuaString type("UserPreferences");
    luaL_error(state, "can't set '%s' in class '%s'!", field.CStr(), type.CStr());
    return 1;
}
int readPreferenceField(lua_State* state) { //00515128
    lrc::game::UserPreferencesLuaArgument(state, 1);
    lua_remove(state, 1);
    lrc::game::GameLuaString field(lua_tostring(state, 1));
    pushName(state, "UserPreferences");
    lua_gettable(state, LUA_GLOBALSINDEX);
    lua_pushstring(state, field.CStr());
    lua_gettable(state, -2);
    if (lua_isnil(state, -1)) {
        lrc::game::GameLuaString type("UserPreferences");
        luaL_error(state, "field or method '%s' in class '%s' does not exist!",
                   field.CStr(), type.CStr());
    }
    return 1;
}
int preferencesToString(lua_State* state) { //00515c08
    const auto* value = static_cast<NativeUserPreferences**>(lua_touserdata(state, 1));
    auto* object = value ? *value : nullptr;
    lrc::game::GameLuaString formatted;
    {
        lrc::game::GameLuaString type("UserPreferences");
        const std::int32_t arguments[] = {
            reinterpret_cast<std::int32_t>(type.CStr()),
            reinterpret_cast<std::int32_t>(object)};
        lrc_score_host::formatString(&formatted.value, object ? 512 : 256,
            object ? "<%s (%X)>" : "<%s (NULL)>", arguments);
    }
    lua_pushstring(state, formatted.CStr());
    return 1;
}
std::int32_t __fastcall resetPreferences(NativeUserPreferences* self, void*, lua_State* state) {
    return self->resetDefaultsLua(state);
}
std::int32_t __fastcall getPreferences(NativeUserPreferences* self, void*, lua_State* state) {
    return self->saveLua(state);
}
std::int32_t __fastcall setPreferences(NativeUserPreferences* self, void*, lua_State* state) {
    return self->loadLua(state);
}
std::int32_t __fastcall applyPreferences(NativeUserPreferences* self, void*, lua_State* state) {
    return self->applyVolumes(state);
}
} // namespace

// Both the x86 registration loop and Lua closures borrow these same records.
extern "C" const PreferenceLuaRecord racePreferenceMethods[] = {
    {"setDefaults", reinterpret_cast<PreferenceLuaMethod>(&resetPreferences)},
    {"get", reinterpret_cast<PreferenceLuaMethod>(&getPreferences)},
    {"set", reinterpret_cast<PreferenceLuaMethod>(&setPreferences)},
    {"applyVolumes", reinterpret_cast<PreferenceLuaMethod>(&applyPreferences)},
    {nullptr, nullptr}
};

namespace {
int callPreferenceMethod(lua_State* state) { //00516088
    auto* object = lrc::game::UserPreferencesLuaArgument(state, 1);
    lua_remove(state, 1);
    const auto* method = static_cast<PreferenceLuaRecord*>(lua_touserdata(state, lua_upvalueindex(1)));
    return method->method(object, state);
}
void setFunction(lua_State* state, std::int32_t table, const char* name, lua_CFunction function) {
    lua_pushstring(state, name);
    lua_pushcfunction(state, function);
    lua_settable(state, table);
}
}

namespace lrc::game {
NativeUserPreferences* UserPreferencesLuaArgument(lua_State* state, std::int32_t index) {
    if (lua_isnil(state, index)) return nullptr;
    void* userdata;
    {
        GameLuaString type("UserPreferences");
        userdata = luaL_checkudata(state, index, type.CStr());
    }
    if (!userdata && lua_getmetatable(state, index)) {
        lua_pushliteral(state, "__name");
        lua_gettable(state, -2);
        GameLuaString type("");
        if (!lua_isnil(state, -1)) type.Assign(lua_tostring(state, -1));
        lua_pop(state, 2);
        if (!type.Empty()) userdata = findNamedUserdata(state, index, type.CStr());
    }
    if (!userdata) {
        GameLuaString type("UserPreferences");
        luaL_typerror(state, index, type.CStr());
    }
    return *static_cast<NativeUserPreferences**>(userdata);
}
void RegisterUserPreferencesLuaClass(lua_State* state) {
    lua_newtable(state);
    const auto methods = lua_gettop(state);
    pushName(state, "UserPreferences");
    lua_pushvalue(state, methods);
    lua_settable(state, LUA_GLOBALSINDEX);
    {
        GameLuaString type("UserPreferences");
        luaL_newmetatable(state, type.CStr());
    }
    const auto metatable = lua_gettop(state);
    // Empty parent in this descriptor: native inheritance-copy branches skip.
    // Existing metatable entries outside these keys remain present on reload.
    { GameLuaString parent(""); }
    lua_pushliteral(state, "__metatable");
    lua_pushvalue(state, methods);
    lua_settable(state, metatable);
    setFunction(state, metatable, "__eq", &equalPreferences);
    setFunction(state, metatable, "__index", &readPreferenceField);
    setFunction(state, metatable, "__newindex", &writePreferenceField);
    setFunction(state, metatable, "__tostring", &preferencesToString);
    lua_pushliteral(state, "__name");
    pushName(state, "UserPreferences");
    lua_settable(state, metatable);
    lua_pushliteral(state, "__parent");
    pushName(state, "");
    lua_settable(state, metatable);
    for (const auto& entry : racePreferenceMethods) {
        if (!entry.name) break;
        lua_pushstring(state, entry.name);
        lua_pushlightuserdata(state, const_cast<PreferenceLuaRecord*>(&entry));
        lua_pushcclosure(state, &callPreferenceMethod, 1);
        lua_settable(state, methods);
    }
    lua_pop(state, 2);
}
void RegisterUserPreferencesObject(lua_State* state, const char* globalName) {
    RegisterUserPreferencesLuaClass(state);
    lua_pushstring(state, globalName);
    auto* preferences = NativeUserOptions();
    preferences->methods->pushLua(preferences, state);
    lua_settable(state, LUA_GLOBALSINDEX);
}
void RegisterUserPreferencesLua(lua_State* state) {
    RegisterUserPreferencesObject(state, "user_prefs");
    registerEndRace(state); //00513d3b..00513e59, original twelve-entry tail
}
}
static_assert(sizeof(PreferenceLuaRecord) == 8);
