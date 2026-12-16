#pragma once
#include "UserInputEvents.h"
#include "../ScriptSys/ScriptRuntime.h"

namespace lrc::input {
// Borrow the current allocator slot rather than capturing it before Lua can
// allocate/collect. Both native push methods read this slot after newuserdata.
using InputLuaContext = events::EventLuaContext;
void PushPcInputEvent(lua_State*, InputEvent*, InputLuaContext&); // 005C9F78
void PushJoystickInputEvent(lua_State*, InputEvent*, InputLuaContext&); // 005CA0CC
int ReadPcKeyboardButtonLua(lua_State*, const InputEvent&); // 006CA434
int ReadJoystickButtonLua(lua_State*, const InputEvent&); // 006CA788
int IndexPcInputEventLua(lua_State*, const InputEvent&, foundation::GlobalNameMap&,
    events::EventHandlerLuaBinding); // 006CA480
int IndexJoystickInputEventLua(lua_State*, const InputEvent&, foundation::GlobalNameMap&,
    events::EventHandlerLuaBinding); // 006CA7D4
int AssignInputEventLua(lua_State*, InputEvent&); // 006CA934
void ConstructPcInputEventFromLua(InputEvent&, lua_State*, foundation::GlobalNameMap&,
    InputLuaContext&); // 006CA318
} // namespace lrc::input
