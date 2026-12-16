#include "GameJoystickLua.h"
#include "GameJoystickSetup.h"
#include "GameLuaDataBlock.h"
#include "GameLuaNumbers.h"
#include "GameLuaStrings.h"
#include "game/GameTrackStorage.h"
#include "ScriptSys/ScriptRuntime.h"
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::game {
namespace {
void pushName(lua_State* state, const char* text) {
    GameLuaString name(text);
    lua_pushstring(state, name.CStr());
}
//0040f960 (JoystickParams) /0040d6b8 (JoyDevWrapper): generated wrappers
//follow the actual registry's __parent strings without a cycle guard.
void* findNamedUserdata(lua_State* state, std::int32_t index, const char* name) {
    if (!name || !*name) return nullptr;
    if (auto* result = luaL_checkudata(state, index, name)) return result;
    const auto previous = lua_gettop(state);
    luaL_getmetatable(state, name);
    if (lua_gettop(state) == previous) return nullptr;
    lua_pushliteral(state, "__parent");
    lua_gettable(state, -2);
    GameLuaString parent("");
    if (lua_type(state, -1) != LUA_TNIL) parent.Assign(lua_tostring(state, -1));
    lua_pop(state, 2);
    return parent.Empty() ? nullptr : findNamedUserdata(state, index, parent.CStr());
}
template<class T> T* argument(lua_State* state, std::int32_t index, const char* name) {
    if (lua_type(state, index) == LUA_TNIL) return nullptr;
    void* userdata;
    {
        GameLuaString type(name);
        userdata = luaL_checkudata(state, index, type.CStr());
    }
    if (!userdata && lua_getmetatable(state, index)) {
        lua_pushliteral(state, "__name");
        lua_gettable(state, -2);
        GameLuaString type("");
        if (lua_type(state, -1) != LUA_TNIL) type.Assign(lua_tostring(state, -1));
        lua_pop(state, 2);
        if (!type.Empty()) userdata = findNamedUserdata(state, index, type.CStr());
    }
    if (!userdata) {
        GameLuaString type(name);
        luaL_typerror(state, index, type.CStr()); //00614a4c, native Lua longjmp
    }
    return *static_cast<T**>(userdata);
}

std::int32_t __fastcall configName(NativeJoystickConfig* self, void*, lua_State* state) { //0040814c
    lua_pushstring(state, track_storage::Text(self->name));
    return 1;
}
std::int32_t __fastcall configGet(NativeJoystickConfig* self, void*, lua_State* state) { //00408174
    foundation::DataBlock block;
    WriteGameJoystickParameters(self->parameters, block);
    PushDataBlockTable(state, block);
    return 1;
}
std::int32_t __fastcall configSet(NativeJoystickConfig* self, void*, lua_State* state) { //004082b8
    foundation::DataBlock block;
    if (ReadDataBlockTable(block, state, 1)) self->parameters.Load(block, nullptr);
    return 0;
}
std::int32_t __fastcall deviceAxisCount(NativeJoystickDeviceWrapper* self, void*, lua_State* state) { //00408338
    auto* device = self->device;
    lua_pushnumber(state, static_cast<double>(device->methods->axisCount(device)));
    return 1;
}
std::int32_t __fastcall deviceAxisName(NativeJoystickDeviceWrapper* self, void*, lua_State* state) { //00408368
    const auto index = lua_numbers::Truncate(state, 1);
    auto* device = self->device;
    lua_pushstring(state, device->methods->axisName(device, index));
    return 1;
}
std::int32_t __fastcall deviceAxisId(NativeJoystickDeviceWrapper* self, void*, lua_State* state) { //004083bc
    const auto* name = lua_tostring(state, 1);
    auto* device = self->device;
    lua_pushnumber(state, static_cast<double>(device->methods->axisId(device, name)));
    return 1;
}
std::int32_t __fastcall deviceAxisPosition(NativeJoystickDeviceWrapper* self, void*, lua_State* state) { //004083fc
    const auto index = lua_numbers::Truncate(state, 1);
    auto* device = self->device;
    double position;
    //The native +3c result is live ST0; do not add a float32 store before the
    //original FSTP double used by lua_pushnumber.
    __asm {
        mov ecx, device
        mov eax, [ecx]
        push index
        call dword ptr [eax + 3ch]
        fstp position
    }
    lua_pushnumber(state, position);
    return 1;
}
void applyAxisRange(NativeJoystickDevice* device, std::int32_t axis, const float* range) {
    //004085a0..ef pushes raw float words. Preserve signalling-NaN payloads and
    //avoid an unobserved x87 load/store while forwarding the hardware range.
    __asm {
        mov eax, range
        push dword ptr [eax + 4]
        push dword ptr [eax]
        push axis
        mov ecx, device
        mov edx, [ecx]
        call dword ptr [edx + 34h]
    }
}
std::int32_t __fastcall deviceApplyParameters(NativeJoystickDeviceWrapper* self, void*, lua_State* state) { //00408454
    auto* config = argument<NativeJoystickConfig>(state, 1, "JoystickParams");
    if (config) {
        auto& params = config->parameters;
        applyAxisRange(self->device, params.steerId, &params.steerMin);
        if (params.singleBrakeThrottle) {
            applyAxisRange(self->device, params.brakeId, &params.btMin);
        } else {
            applyAxisRange(self->device, params.brakeId, &params.brakeMin);
            applyAxisRange(self->device, params.throttleId, &params.throttleMin);
        }
    }
    return 0;
}
template<class T> using LuaMethod = std::int32_t (__thiscall*)(T*, lua_State*);
template<class T> struct LuaRecord { const char* name; LuaMethod<T> method; };
const LuaRecord<NativeJoystickConfig> configRecords[] = { //0092a4e0, stride08
    {"getName", reinterpret_cast<LuaMethod<NativeJoystickConfig>>(&configName)},
    {"get", reinterpret_cast<LuaMethod<NativeJoystickConfig>>(&configGet)},
    {"set", reinterpret_cast<LuaMethod<NativeJoystickConfig>>(&configSet)},
};
const LuaRecord<NativeJoystickDeviceWrapper> deviceRecords[] = { //0092a500, stride08
    {"getAxisCount", reinterpret_cast<LuaMethod<NativeJoystickDeviceWrapper>>(&deviceAxisCount)},
    {"getAxisName", reinterpret_cast<LuaMethod<NativeJoystickDeviceWrapper>>(&deviceAxisName)},
    {"getAxisId", reinterpret_cast<LuaMethod<NativeJoystickDeviceWrapper>>(&deviceAxisId)},
    {"getAxisPos", reinterpret_cast<LuaMethod<NativeJoystickDeviceWrapper>>(&deviceAxisPosition)},
    {"applyParams", reinterpret_cast<LuaMethod<NativeJoystickDeviceWrapper>>(&deviceApplyParameters)},
};

int equalObjects(lua_State* state) { //00615abc
    const auto* first = static_cast<void**>(lua_touserdata(state, 1));
    const auto* second = static_cast<void**>(lua_touserdata(state, 2));
    lua_pushboolean(state, first == second || (first && second && *first == *second));
    return 1;
}
template<class T> int readField(lua_State* state, const char* name) {
    argument<T>(state, 1, name);
    lua_remove(state, 1);
    GameLuaString field(lua_tostring(state, 1));
    pushName(state, name);
    lua_gettable(state, LUA_GLOBALSINDEX);
    const auto methods = lua_gettop(state);
    lua_pushstring(state, field.CStr());
    lua_gettable(state, methods);
    if (lua_type(state, -1) == LUA_TNIL) {
        GameLuaString type(name);
        luaL_error(state, "field or method '%s' in class '%s' does not exist!", field.CStr(), type.CStr());
    }
    return 1;
}
template<class T> int writeField(lua_State* state, const char* name) {
    argument<T>(state, 1, name);
    lua_remove(state, 1);
    GameLuaString field(lua_tostring(state, 1));
    GameLuaString type(name);
    luaL_error(state, "can't set '%s' in class '%s'!", field.CStr(), type.CStr());
    return 1;
}
int objectToString(lua_State* state, const char* name) {
    const auto* userdata = static_cast<void**>(lua_touserdata(state, 1));
    void* object = userdata ? *userdata : nullptr;
    struct Result {
        NativeScoreString value; //constructed only after the class-name String
        bool initialized = false;
        ~Result() noexcept(false) {
            if (initialized && value.characters) value.allocator->methods->release(value.allocator, value.characters);
        }
    } result;
    {
        GameLuaString type(name);
        result.value = {0, 0, nullptr, lrc_score_host::stringAllocator};
        result.initialized = true;
        lrc_score_host::assignString(&result.value, nullptr); //native formatted String starts with an empty allocation
        if (result.value.characters) {
            const std::int32_t arguments[] = {
                reinterpret_cast<std::int32_t>(type.CStr()), reinterpret_cast<std::int32_t>(object)};
            lrc_score_host::formatString(&result.value, object ? 512 : 256,
                object ? "<%s (%X)>" : "<%s (NULL)>", arguments);
        }
    } //native releases the class-name allocation before pushing the formatted result
    lua_pushstring(state, track_storage::Text(result.value));
    return 1;
}
template<class T> int callMethod(lua_State* state, const char* name) {
    auto* object = argument<T>(state, 1, name);
    lua_remove(state, 1);
    const auto* record = static_cast<LuaRecord<T>*>(lua_touserdata(state, lua_upvalueindex(1)));
    return record->method(object, state); //nil is forwarded literally; the native methods decide its effect
}
int configIndex(lua_State* s) { return readField<NativeJoystickConfig>(s, "JoystickParams"); } //0040e2c8
int configNewIndex(lua_State* s) { return writeField<NativeJoystickConfig>(s, "JoystickParams"); } //0040d950
int configToString(lua_State* s) { return objectToString(s, "JoystickParams"); } //0040edcc
int configDispatch(lua_State* s) { return callMethod<NativeJoystickConfig>(s, "JoystickParams"); } //0040f260
int deviceIndex(lua_State* s) { return readField<NativeJoystickDeviceWrapper>(s, "JoyDevWrapper"); } //0040c05c
int deviceNewIndex(lua_State* s) { return writeField<NativeJoystickDeviceWrapper>(s, "JoyDevWrapper"); } //0040b6f8
int deviceToString(lua_State* s) { return objectToString(s, "JoyDevWrapper"); } //0040cb44
int deviceDispatch(lua_State* s) { return callMethod<NativeJoystickDeviceWrapper>(s, "JoyDevWrapper"); } //0040cfc8
void setFunction(lua_State* s, std::int32_t table, const char* name, lua_CFunction function) {
    lua_pushstring(s, name);
    lua_pushcfunction(s, function);
    lua_settable(s, table);
}
template<class T, std::size_t N> void registerClass(lua_State* state, const char* name,
    const LuaRecord<T> (&records)[N], lua_CFunction index, lua_CFunction newIndex,
    lua_CFunction toString, lua_CFunction dispatch) {
    lua_newtable(state);
    const auto methods = lua_gettop(state);
    pushName(state, name);
    lua_pushvalue(state, methods);
    lua_settable(state, LUA_GLOBALSINDEX);
    { GameLuaString type(name); luaL_newmetatable(state, type.CStr()); }
    const auto metatable = lua_gettop(state);
    { GameLuaString parent(""); } //both actual descriptors have an empty parent; inheritance-copy branches skip
    lua_pushliteral(state, "__metatable");
    lua_pushvalue(state, methods);
    lua_settable(state, metatable);
    setFunction(state, metatable, "__eq", &equalObjects);
    setFunction(state, metatable, "__index", index);
    setFunction(state, metatable, "__newindex", newIndex);
    setFunction(state, metatable, "__tostring", toString);
    lua_pushliteral(state, "__name"); pushName(state, name); lua_settable(state, metatable);
    lua_pushliteral(state, "__parent"); pushName(state, ""); lua_settable(state, metatable);
    for (const auto& entry : records) {
        lua_pushstring(state, entry.name);
        lua_pushlightuserdata(state, const_cast<LuaRecord<T>*>(&entry));
        lua_pushcclosure(state, dispatch, 1);
        lua_settable(state, methods);
    }
    lua_pop(state, 2);
}
}

void PushJoystickDeviceWrapper(NativeJoystickDeviceWrapper* wrapper, lua_State* state) { //00407ff4,RET4
    if (!wrapper) { lua_pushnil(state); return; }
    *static_cast<NativeJoystickDeviceWrapper**>(lua_newuserdata(state, 4)) = wrapper;
    {
        GameLuaString type("JoyDevWrapper");
        luaL_getmetatable(state, type.CStr());
    }
    lua_setmetatable(state, -2);
    wrapper->luaOwned = 0;
}
namespace GameJoystickLua {
int joystick_enterSetup(lua_State*) { EnterGameJoystickSetup(); return 0; } //00409c88
int joystick_leaveSetup(lua_State*) { LeaveGameJoystickSetup(); return 0; } //00409e00
int joystick_getNumJoysticks(lua_State* state) { //00409e68
    lua_pushnumber(state, static_cast<double>(GameJoystickSetupServices::Required().profiles.configs.count));
    return 1;
}
int joystick_getParams(lua_State* state) { //00409e80
    const auto at = lua_numbers::TruncateOneBased(state, 1);
    auto* config = reinterpret_cast<NativeJoystickConfig*>(
        reinterpret_cast<std::uintptr_t>(GameJoystickSetupServices::Required().profiles.configs.entries)
        + static_cast<std::uint32_t>(at) * 0x60u);
    config->methods->pushLua(config, state); //no bounds/null guard in the native callback
    return 1;
}
int joystick_getDevice(lua_State* state) { //00409ee0
    const auto at = lua_numbers::TruncateOneBased(state, 1);
    auto* storage = reinterpret_cast<NativeJoystickDeviceWrapper**>(
        reinterpret_cast<std::uintptr_t>(GameJoystickSetupServices::Required().wrappers.entries)
        + static_cast<std::uint32_t>(at) * 4u);
    auto* wrapper = *storage;
    if (wrapper) wrapper->methods->pushLua(wrapper, state);
    else lua_pushnil(state);
    return 1;
}
int joystick_getCurrentJoystick(lua_State* state) { //00409f40
    lua_pushstring(state, track_storage::Text(GameJoystickSetupServices::Required().profiles.current));
    return 1;
}
int joystick_setCurrentJoystick(lua_State* state) { //00409f68
    const auto* text = lua_tostring(state, 1);
    lrc_score_host::assignString(&GameJoystickSetupServices::Required().profiles.current, text);
    return 0;
}
}
void RegisterJoystickLua(lua_State* state) { //0040a050, literal registrar order
    registerClass(state, "JoyDevWrapper", deviceRecords, &deviceIndex, &deviceNewIndex, &deviceToString, &deviceDispatch); //0040aacc
    registerClass(state, "JoystickParams", configRecords, &configIndex, &configNewIndex, &configToString, &configDispatch);
    dagor::script::ensureGlobalTable(state, "joystick", false); //00619684
#define LRC_GAME_JOYSTICK_LUA(table, name, symbol, address) \
    dagor::script::registerTableFunction(state, #table, #name, &GameJoystickLua::symbol);
#include "GameJoystickLuaCallbacks.inc"
#undef LRC_GAME_JOYSTICK_LUA
}
}
static_assert(sizeof(lrc::game::LuaRecord<lrc::game::NativeJoystickConfig>) == 8);
static_assert(sizeof(lrc::game::LuaRecord<lrc::game::NativeJoystickDeviceWrapper>) == 8);
