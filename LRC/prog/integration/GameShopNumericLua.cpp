#include "GameShopLua.h"
#include "GameLuaNumbers.h"
#include "GamePlayerLua.h"
#include "GameFoundationBridge.h"
#include "GameLuaDataBlock.h"
#include "game/GamePlayerCar.h"
#include "game/PlayerTab.h"
#include "gui/GameMenuController.h"
#include "gui/GameMenuScene.h"
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::game::GameShopLua {
namespace {
std::int32_t truncateNumber(lua_State* state, std::int32_t argument) {
    std::uint16_t saved, truncate;
    std::int32_t value;
    __asm {
        push argument
        push state
        call lua_tonumber
        add esp, 8
        fnstcw saved
        mov ax, saved
        or ax, 0c00h
        mov truncate, ax
        fldcw truncate
        fistp value
        fldcw saved
    }
    return value;
}
std::int32_t roundNumber(lua_State* state, std::int32_t argument) {
    float stored;
    std::int32_t value;
    __asm {
        push argument
        push state
        call lua_tonumber
        add esp, 8
        fstp stored
        fld stored
        fistp value
    }
    return value;
}
std::int32_t styleArgument(lua_State* state, const char* error) {
    const auto style = roundNumber(state, 1);
    if (style < 1 || style > 3) luaL_error(state, error, lua_tonumber(state, 1));
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(style) - 1u);
}
int pushInteger(lua_State* state, std::int32_t value) {
    //All signed32 values are exactly representable by the native FILD/FSTP double.
    lua_pushnumber(state, static_cast<double>(value));
    return 1;
}
}
int shop_numCars(lua_State* state) { //00525648
    return pushInteger(state, GamePlayerCarServices::Required().ModelRegistry()->modelOrder.count);
}
int shop_getCurrentCar(lua_State* state) { //005256a8
    return pushInteger(state, lua_numbers::OneBased(GameShopLuaServices::Required().state.currentCar));
}
int newgame_numCars(lua_State* state) { //005257bc
    return pushInteger(state, GamePlayerCarServices::Required().ModelRegistry()->newGameOrder.count);
}
int newgame_getCurrentCar(lua_State* state) { //0052582c
    return pushInteger(state, lua_numbers::OneBased(GameShopLuaServices::Required().state.newGameCurrentCar));
}
int newgame_getCarIndex(lua_State* state) { //005257dc, float-store/current-CW FISTP
    const auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(roundNumber(state, 1)) - 1u);
    const auto mapped = GamePlayerCarServices::Required().ModelRegistry()->newGameOrder.entries[index];
    return pushInteger(state, lua_numbers::OneBased(mapped));
}
int shop_getCarCost(lua_State* state) { //00525dc0, native reads LAST Lua argument
    const auto index = lua_numbers::TruncateOneBased(state, -1);
    auto* model = GamePlayerCarServices::Required().ModelRegistry()->modelOrder.entries[index];
    return pushInteger(state, model->price);
}
int shop_getCarList(lua_State* state) { //00525e20
    PushGamePlayerCars(lrc_score_players::getLocalPlayer(), state);
    return 1;
}
int shop_getPlayerCarModel(lua_State* state) { //00525e90
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    if (!car) { lua_pushnil(state); return 1; }
    foundation::DataBlock result;
    auto* model = car->equipment;
    WriteGarageModelLuaFields(model, lrc_score_players::getLocalPlayer(), result);
    PushDataBlockTable(state, result);
    return 1;
}
int shop_getPlayerMoney(lua_State* state) { //00526004
    return pushInteger(state, lrc_score_players::getLocalPlayer()->money);
}
int shop_addPlayerMoney(lua_State* state) { //00526024
    auto* player = lrc_score_players::getLocalPlayer();
    const auto amount = truncateNumber(state, 1);
    player->money = static_cast<std::int32_t>(static_cast<std::uint32_t>(player->money)
        + static_cast<std::uint32_t>(amount));
    return 0;
}
int shop_subPlayerMoney(lua_State* state) { //005260a4
    auto* player = lrc_score_players::getLocalPlayer();
    const auto amount = truncateNumber(state, 1);
    player->money = static_cast<std::int32_t>(static_cast<std::uint32_t>(player->money)
        - static_cast<std::uint32_t>(amount));
    return 0;
}
int shop_setPlayerMoney(lua_State* state) { //00526068
    auto* player = lrc_score_players::getLocalPlayer();
    player->money = truncateNumber(state, 1);
    return 0;
}
int shop_getPlayerLevel(lua_State* state) { //00525f30
    const auto channel = styleArgument(state, "invalid style index for player level: %g");
    auto* score = lrc_score_players::getLocalPlayer()->score;
    pushInteger(state, score->getLevel(channel, ScoreLevelType::Base));
    pushInteger(state, score->getLevel(channel, ScoreLevelType::Equipment));
    return 2;
}
int shop_getPlayerRating(lua_State* state) { //00534cfc
    const auto style = roundNumber(state, 1);
    if (style == 0) {
        auto* score = lrc_score_players::getLocalPlayer()->score;
        double total;
        __asm {
            mov eax, score
            fld dword ptr [eax+0ch]
            fadd dword ptr [eax+10h]
            fadd dword ptr [eax+14h]
            fstp total
        }
        lua_pushnumber(state, total);
        return 1;
    }
    if (style < 1 || style > 3)
        luaL_error(state, "invalid style index for player rating: %g", lua_tonumber(state, 1));
    auto* score = lrc_score_players::getLocalPlayer()->score;
    lua_pushnumber(state, score->getSavedScore(static_cast<std::int32_t>(static_cast<std::uint32_t>(style) - 1u)));
    return 1;
}
int shop_updatePlayerExtraExpLevel(lua_State*) { //00525ff0
    auto* player = lrc_score_players::getLocalPlayer();
    player->score->importEquipmentLevels(player);
    return 0;
}
int shop_precalcCarDynamics(lua_State*) { //00525688
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    if (car) (void)car->equipment; //007ef7e8 called with model inECX returns0 without reading it
    return 0;
}
int newgame_numGirls(lua_State* state) { //005260e8
    return pushInteger(state, PilotDefinitionCount());
}
int newgame_getCurrentGirl(lua_State* state) { //005261b4
    return pushInteger(state, lua_numbers::OneBased(lrc_score_players::SelectedCharacter()));
}
int newgame_selectGirl(lua_State*) { //005261e0
    lrc_score_players::SelectedCharacter(); //result ignored in original
    return 0;
}
int shop_isScriptReloadAllowed(lua_State* state) { //005275ac, samecontroller+24 word
    lua_pushboolean(state, GameMenuServices::Required().state.controller.pollEnabled);
    return 1;
}
int shop_allowScriptReload(lua_State* state) { //005275c0
    GameMenuServices::Required().state.controller.pollEnabled = lua_toboolean(state, 1) != 0;
    return 0;
}
int shop_isLazyMeasurementsActive(lua_State* state) { //00533860, sameMenuScenePending009325b8
    lua_pushboolean(state, GameMenuSceneServices::Required().state.pending);
    return 1;
}
int shop_isDemoBuild(lua_State* state) { //005297a8
    lua_pushboolean(state, 0);
    return 1;
}
int shop_getUpgrades(lua_State* state) { //005275e0→005178ec
    NativeGamePlayerLuaWrapper wrapper;
    InitializeGamePlayerLuaWrapper(&wrapper, lrc_score_players::getLocalPlayer());
    return nativeGamePlayerLuaMethods[20].method(&wrapper, state);
}
int shop_setActiveUpgrade(lua_State* state) { //00527604→00517c5c
    NativeGamePlayerLuaWrapper wrapper;
    InitializeGamePlayerLuaWrapper(&wrapper, lrc_score_players::getLocalPlayer());
    return nativeGamePlayerLuaMethods[21].method(&wrapper, state);
}
int shop_setCurrentUpgrade(lua_State* state) { //00527628→00517cf8
    NativeGamePlayerLuaWrapper wrapper;
    InitializeGamePlayerLuaWrapper(&wrapper, lrc_score_players::getLocalPlayer());
    return nativeGamePlayerLuaMethods[22].method(&wrapper, state);
}
}
