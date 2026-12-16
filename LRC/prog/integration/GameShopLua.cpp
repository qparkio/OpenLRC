#include "GameShopLua.h"
#include "ScriptSys/ScriptRuntime.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace { GameShopLuaServices* activeShop = nullptr; }
GameShopLuaServices::GameShopLuaServices(NativeShopLuaState state,
    resources::GameResources& resources) noexcept : state(state), resources(resources) {}
GameShopLuaServices::~GameShopLuaServices() { Deactivate(); }
void GameShopLuaServices::Activate() { activeShop = this; }
void GameShopLuaServices::Deactivate() noexcept { if (activeShop == this) activeShop = nullptr; }
GameShopLuaServices& GameShopLuaServices::Required() {
    if (!activeShop) throw std::logic_error("Game shop Lua services are not active");
    return *activeShop;
}
void RegisterShopLua(lua_State* state) {
    //00453994 is a literal RET with no arguments or observable effects.
    RegisterLadaGameLuaClass(state);
    const char* previous = nullptr;
#define LRC_GAME_SHOP_LUA(table, name, symbol, address) \
    if (!previous || std::strcmp(previous, #table)) { \
        dagor::script::ensureGlobalTable(state, #table, false); previous = #table; } \
    dagor::script::registerTableFunction(state, #table, #name, &GameShopLua::symbol);
#include "GameShopLuaCallbacks.inc"
#undef LRC_GAME_SHOP_LUA
}
namespace GameShopLua {
int shop_getPaintProperties(lua_State*) { return 0; } //007ef7e8,XOR EAX,EAX;RET
int shop_setPaintProperties(lua_State*) { return 0; } //007ef7e8
int shop_savePaints(lua_State*) { return 0; } //007ef7e8
int shop_startLazyMeasurements(lua_State*) { return 0; } //007ef7e8
}
}
