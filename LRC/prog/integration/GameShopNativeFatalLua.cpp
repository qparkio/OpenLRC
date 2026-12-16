#include "GameShopLua.h"
#include "GameFoundationBridge.h"

namespace lrc::game::GameShopLua {
int shop_numCarUpgrades(lua_State*) { //005273b0, complete eight-instruction native body
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0x52c);
    diagnostics.FatalWithShutdown("not supported");
    return 0;
}
int shop_getUpgrade(lua_State*) { //00527430, complete eight-instruction native body
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0x5b7);
    diagnostics.FatalWithShutdown("not supported");
    return 0;
}
int shop_upgradeIsOpened(lua_State*) { //00527410, complete eight-instruction native body
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0x599);
    diagnostics.FatalWithShutdown("To do yet");
    return 0;
}
int shop_showUpgrade(lua_State*) { //00527450, complete eight-instruction native body
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0x5bf);
    diagnostics.FatalWithShutdown("not supported");
    return 0;
}
int shop_makeUpgrade(lua_State*) { //00527470, complete eight-instruction native body
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0x5ce);
    diagnostics.FatalWithShutdown("not supported");
    return 0;
}
int shop_getUpgradeVisibleCondition(lua_State*) { //005273d0, complete eight-instruction native body
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0x57f);
    diagnostics.FatalWithShutdown("Not supported");
    return 0;
}
int shop_getUpgradeEnabledCondition(lua_State*) { //005273f0, complete eight-instruction native body
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0x585);
    diagnostics.FatalWithShutdown("Not supported");
    return 0;
}
int shop_reloadUpgradeParams(lua_State*) { //00525668, complete eight-instruction native body
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0x23d);
    diagnostics.FatalWithShutdown("Not supported");
    return 0;
}
int shop_startDriveTest(lua_State*) { //00533894, complete eight-instruction native body
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0xe63);
    diagnostics.FatalWithShutdown("to do");
    return 0;
}
int shop_saveCurDynamicsValues(lua_State*) { //00533760, complete eight-instruction native body
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0xe0a);
    diagnostics.FatalWithShutdown("to do");
    return 0;
}
int shop_precalcAllCarsDynamics(lua_State*) { //00533874, complete eight-instruction native body
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0xe40);
    diagnostics.FatalWithShutdown("to do");
    return 0;
}
}
