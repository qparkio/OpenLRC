#pragma once
struct lua_State;
namespace lrc::game {
// Game-owned registrar units in the actual0052d3ec startup sequence. These
// declarations require their complete bodies before final composition/build.
void RegisterGameGuiLua(lua_State*); //0052e16c, game
void RegisterMultiplayerLua(lua_State*); //0052e6ac, multi
void RegisterHudLua(lua_State*); //0052017c, hud
void RegisterShopLua(lua_State*); //0052e940, shop/newgame
void RegisterJoystickLua(lua_State*); //0040a050, JoystickParams/joystick
void RegisterGuiVideoPlayerLua(lua_State*); //0052f3c0
void RegisterMinimapVisualLua(lua_State*); //tail of0052d3ec
}
