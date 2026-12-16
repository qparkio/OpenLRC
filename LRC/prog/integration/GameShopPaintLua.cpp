#include "GameShopLua.h"
#include "GameLuaNumbers.h"
#include "game/GamePlayerCar.h"
#include "game/GameSavedProfiles.h"
#include "game/PlayerTab.h"

namespace lrc::game::GameShopLua {
namespace {
void pushOneBased(lua_State* state, std::int32_t value) {
    lua_pushnumber(state, static_cast<double>(lua_numbers::OneBased(value)));
}
}
int shop_enterCarPaint(lua_State*) { //00526f64
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    auto& globals = GameShopLuaServices::Required().state;
    for (std::int32_t part = 0; part < 5; ++part) {
        GetGarageCarStoredColor(car, part, &globals.paintGroups[part], &globals.paintColors[part]);
        globals.paintPreviewChanged = 1;
    }
    return 0;
}
int shop_leaveCarPaint(lua_State*) { //00526fac
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    auto& globals = GameShopLuaServices::Required().state;
    for (std::int32_t part = 0; part < 5; ++part)
        SetGarageCarColor(car, part, globals.paintGroups[part], globals.paintColors[part], true);
    globals.paintPreviewChanged = 0;
    return 0;
}
int shop_applyCarPaint(lua_State*) { //00526fec
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    auto& globals = GameShopLuaServices::Required().state;
    for (std::int32_t part = 0; part < 5; ++part)
        GetGarageCarStoredColor(car, part, &globals.paintGroups[part], &globals.paintColors[part]);
    NativeSavedProfileOwner().SetEnabled(1);
    return 0;
}
int shop_calcCarPaintCost(lua_State* state) { //0052703c
    //The native getter is observable even though both branches push the same zero.
    (void)SavedProfileNetworkActive();
    lua_pushnumber(state, 0.0); //008fc450
    return 1;
}
int shop_getInitialCarColor(lua_State* state) { //00534c7c
    const auto part = lua_numbers::TruncateOneBased(state, -1);
    auto& globals = GameShopLuaServices::Required().state;
    pushOneBased(state, globals.paintGroups[part]);
    pushOneBased(state, globals.paintColors[part]);
    return 2;
}
int shop_getPartColor(lua_State* state) { //00527080
    const auto part = lua_numbers::TruncateOneBased(state, -1);
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    std::int32_t group, color;
    GetGarageCarStoredColor(car, part, &group, &color);
    pushOneBased(state, group);
    pushOneBased(state, color);
    return 2;
}
int shop_setPartColor(lua_State* state) { //0052711c
    const auto part = lua_numbers::TruncateOneBased(state, 1);
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    const auto group = lua_numbers::TruncateOneBased(state, 2);
    const auto color = lua_numbers::TruncateOneBased(state, 3);
    SetGarageCarColor(car, part, group, color, true);
    NativeSavedProfileOwner().SetEnabled(1);
    return 0;
}
}
