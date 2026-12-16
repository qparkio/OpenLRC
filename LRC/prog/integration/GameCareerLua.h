#pragma once
#include "game/GameCareer.h"

namespace lrc::game {
NativeCareerRace* CareerRaceLuaArgument(lua_State*, std::int32_t);
NativeCareerStage* CareerStageLuaArgument(lua_State*, std::int32_t);
NativeGameCareer* CareerLuaArgument(lua_State*, std::int32_t);
void RegisterRaceLuaClass(lua_State*);      //004ece34
void RegisterGameStageLuaClass(lua_State*); //004ed7bc
void RegisterLadaGameLuaClass(lua_State*);  //004ec460, publishes lada_game
}
