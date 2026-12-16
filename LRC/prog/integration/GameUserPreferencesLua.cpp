#include "GameUserPreferencesLua.h"
#include "GamePreferenceMethods.h"
#include "GameLuaStrings.h"
#include "GameState.h"
#include "GameDeferredActions.h"
#include "../lifted/Lifted_race.h"
#include "game/GamePlayerActors.h"
#include "ScriptSys/ScriptRuntime.h"
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace {
//The tail of00513548 publishes endrace in addition to UserPreferences.
//These game callbacks retain the original ECX Lua ABI behind cdecl facades.
#define LRC_ENDRACE_ENTRY(address) \
    __declspec(naked) int __cdecl EndRaceEntry##address(lua_State*) { \
        __asm { mov ecx,dword ptr [esp+4] } __asm { jmp lrcFn_##address } }
LRC_ENDRACE_ENTRY(00512600)
LRC_ENDRACE_ENTRY(00512568)
LRC_ENDRACE_ENTRY(005125e4)
LRC_ENDRACE_ENTRY(0051258c)
LRC_ENDRACE_ENTRY(00512680)
LRC_ENDRACE_ENTRY(0051272c)
LRC_ENDRACE_ENTRY(00512748)
LRC_ENDRACE_ENTRY(00537d14)
#undef LRC_ENDRACE_ENTRY
int endRaceNext(lua_State*) {raceReplay.get<std::uint8_t, 0x1bd>()=1;return 0;} //00512550
int endRacePrevious(lua_State*) {raceReplay.get<std::uint8_t, 0x1be>()=1;return 0;} //0051255c
int endRacePlaceBonus(lua_State*) {return 0;} //007ef7e8 is XOR EAX,EAX;RET in the original
void __fastcall executeEndRace(lrc::game::NativeDeferredAction* action,void*) {
    __asm mov ecx,action
    __asm call lrcFn_005122d8
}
int endRaceDone(lua_State*) { //005134c0, four-byte deferred action009d3340
    using namespace lrc::game;
    static const NativeDeferredActionMethods methods{
        GameDeferredActionBaseMethods().destroy,
        reinterpret_cast<decltype(NativeDeferredActionMethods::execute)>(&executeEndRace)};
    GameDeferredActionServices::Required().Enqueue(CreateSimpleDeferredAction(methods));
    return 0;
}
void registerEndRace(lua_State* state) {
    using namespace dagor::script;
    ensureGlobalTable(state,"endrace",false);
    const struct {const char* name;lua_CFunction callback;} entries[]{
        {"switchToRaceStats",EndRaceEntry00512600},
        {"onNextScreen",endRaceNext},{"onPrevScreen",endRacePrevious},
        {"getCurPlayerScoreMods",EndRaceEntry00512568},
        {"getBonusForTakenPlace",endRacePlaceBonus},
        {"didPlayerCancelRace",EndRaceEntry005125e4},
        {"getRenderProgress",EndRaceEntry0051258c},
        {"showReplay",EndRaceEntry00512680},
        {"canShowSmartReplay",EndRaceEntry0051272c},
        {"getEndRaceExportResults",EndRaceEntry00512748},
        {"replayRace",EndRaceEntry00537d14},{"endRace",endRaceDone}};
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
void RegisterUserPreferencesLua(lua_State* state) {
    RegisterUserPreferencesLuaClass(state);
    lua_pushliteral(state, "user_prefs");
    auto* preferences = NativeUserOptions();
    preferences->methods->pushLua(preferences, state);
    lua_settable(state, LUA_GLOBALSINDEX);
    registerEndRace(state); //00513d3b..00513e59, original twelve-entry tail
}
}
static_assert(sizeof(PreferenceLuaRecord) == 8);

//Original00516088 receives Lua in ECX and returns its result count in EAX.
extern "C" int __fastcall lrcHost_00516088(lua_State* state) {
    return callPreferenceMethod(state);
}
