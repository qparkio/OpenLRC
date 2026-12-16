#pragma once

struct lua_State;

namespace lrc::game {
//0052e5bc: the ten generated callbacks use the same native profile owner as
// player, career, radio and joystick persistence. Lua uses one-based indices.
void RegisterSavedProfilesLua(lua_State*);
}
