#include "UserInputLua.h"
#include <cmath>
#include <cstring>
#include <limits>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::input {
namespace {
std::int32_t ButtonArgument(lua_State* state) {
    // The original stores Lua_Number to float before FISTP in the current
    // floating-point rounding mode; invalid conversion produces INT_MIN.
    const float single = static_cast<float>(lua_tonumber(state, 1));
    const double rounded = std::nearbyint(static_cast<double>(single));
    if (!std::isfinite(rounded) || rounded < -2147483648.0 || rounded > 2147483647.0)
        return std::numeric_limits<std::int32_t>::min();
    return static_cast<std::int32_t>(rounded);
}
int ReadButton(lua_State* state, ButtonState* const& buttons) {
    const auto code = ButtonArgument(state);
    const auto value = buttons ? buttons->Button(code) : 0;
    lua_pushboolean(state, static_cast<std::uint8_t>(value));
    return 1;
}
void PushEvent(lua_State* state, InputEvent* event, InputLuaContext& context, const char* type) {
    if (!event) {
        lua_pushnil(state);
        return;
    }
    *static_cast<InputEvent**>(lua_newuserdata(state, sizeof(InputEvent*))) = event;
    {
        foundation::StringBuffer typeName(*context.strings);
        typeName.Assign(type);
        // A failed engine String allocation looks up the empty registry key.
        // The temporary is destroyed before the metatable is installed.
        luaL_getmetatable(state, typeName.CStr());
    }
    lua_setmetatable(state, -2);
    event->scriptLifetimeFlag = 0;
}
}
void PushPcInputEvent(lua_State* state, InputEvent* event, InputLuaContext& context) {
    PushEvent(state, event, context, "StdPcInputEvent");
}
void PushJoystickInputEvent(lua_State* state, InputEvent* event, InputLuaContext& context) {
    PushEvent(state, event, context, "JoystickInputEvent");
}
int ReadPcKeyboardButtonLua(lua_State* state, const InputEvent& event) {
    return ReadButton(state, event.data.pc.keyboard);
}
int ReadJoystickButtonLua(lua_State* state, const InputEvent& event) {
    return ReadButton(state, event.data.joystick.state);
}
int IndexPcInputEventLua(lua_State* state, const InputEvent& event, foundation::GlobalNameMap& names,
        events::EventHandlerLuaBinding handler) {
    const char* key = lua_tostring(state, 1);
    if (!key) return 0;
    if (!std::strcmp(key, "inputEventId")) lua_pushnumber(state, event.action);
    else if (!std::strcmp(key, "inputEventName")) lua_pushstring(state, names.Name(event.action));
    else if (!std::strcmp(key, "x") || !std::strcmp(key, "y")) {
        if (!event.data.pc.mouse) throw foundation::StreamError("native PC coordinate lookup dereferences a null mouse snapshot");
        const bool xAxis = *key == 'x';
        float x, y; event.data.pc.mouse->Position(x, y);
        lua_pushnumber(state, xAxis ? x : y);
    } else if (!std::strcmp(key, "leftMB") || !std::strcmp(key, "rightMB") || !std::strcmp(key, "middleMB")) {
        if (!event.data.pc.mouse) throw foundation::StreamError("native PC button lookup dereferences a null mouse snapshot");
        const int button = *key == 'l' ? 0 : *key == 'r' ? 1 : 2;
        lua_pushboolean(state, static_cast<std::uint8_t>(event.data.pc.mouse->Button(button)));
    } else if (!std::strcmp(key, "buttonId")) lua_pushnumber(state, event.data.pc.button);
    else return events::IndexEventLua(state, event, names, handler);
    return 1;
}
int IndexJoystickInputEventLua(lua_State* state, const InputEvent& event, foundation::GlobalNameMap& names,
        events::EventHandlerLuaBinding handler) {
    const char* key = lua_tostring(state, 1);
    if (!key) return 0;
    if (!std::strcmp(key, "inputEventId")) lua_pushnumber(state, event.action);
    else if (!std::strcmp(key, "inputEventName")) lua_pushstring(state, names.Name(event.action));
    else if (!std::strcmp(key, "firstB")) return 1; // native recognizes the key but pushes nothing
    else if (!std::strcmp(key, "buttonId")) lua_pushnumber(state, event.data.joystick.button);
    else return events::IndexEventLua(state, event, names, handler);
    return 1;
}
int AssignInputEventLua(lua_State*, InputEvent&) {return 0;} // native base assignment is a no-op
void ConstructPcInputEventFromLua(InputEvent& event, lua_State* state,
        foundation::GlobalNameMap& names, InputLuaContext& context) {
    events::ConstructEventFromLua(event, state, names, context);
    event.virtualTable = 0x009e5500;
    event.action = -1;
    if (lua_gettop(state) <= 1) return;
    // This constructor reads the penultimate argument as a double, truncates
    // it, and replaces the BASE class. It does not assign the action field.
    const auto truncated = std::trunc(lua_tonumber(state, -2));
    auto eventClass = std::isfinite(truncated) && truncated >= -2147483648.0 && truncated <= 2147483647.0
        ? static_cast<std::int32_t>(truncated) : std::numeric_limits<std::int32_t>::min();
    if (names.ReferenceCount(eventClass) <= 0) eventClass = -1;
    else names.AddRef(eventClass);
    const auto previous = event.eventClass;
    event.eventClass = eventClass;
    names.AddRef(eventClass);
    if (previous != -1) names.Release(previous);
    if (eventClass != -1) names.Release(eventClass);
}
} // namespace lrc::input
