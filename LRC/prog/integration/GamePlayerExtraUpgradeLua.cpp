#include "GamePlayerLua.h"
#include "GameLuaNumbers.h"
#include "GameShopLua.h"
#include "game/GamePlayerCar.h"
#include "game/PlayerTab.h"

namespace lrc::game {
namespace {
std::int32_t truncateUpgradeId(lua_State* state) {
    std::uint16_t saved, truncate;
    std::int32_t value;
    __asm {
        push 1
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
std::int32_t resourceIndex(std::int32_t value) noexcept { return value >> 16; }
std::int32_t upgradeIndex(std::int32_t value) noexcept { return static_cast<std::uint16_t>(value); }
}
std::int32_t __fastcall GamePlayerLuaCurrentUpgrade(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) {
    (void)lua_gettop(state);
    const auto id = truncateUpgradeId(state);
    auto* car = self->player->getSelectedCar();
    const auto level = CurrentUpgradeLevel(car->upgrades, resourceIndex(id), upgradeIndex(id));
    lua_pushnumber(state, static_cast<double>(lua_numbers::OneBased(level)));
    return 1;
}
std::int32_t __fastcall GamePlayerLuaIsUpgradeOwned(NativeGamePlayerLuaWrapper* self, void*, lua_State* state) {
    (void)lua_gettop(state);
    const auto id = truncateUpgradeId(state);
    const auto level = lua_numbers::TruncateOneBased(state, 2);
    auto* car = self->player->getSelectedCar();
    const auto result = IsUpgradeLevelOwned(car->upgrades, resourceIndex(id), upgradeIndex(id), level);
    lua_pushboolean(state, static_cast<std::uint8_t>(result));
    return 1;
}
std::int32_t __fastcall GamePlayerLuaApplyUpgrades(NativeGamePlayerLuaWrapper* self, void*, lua_State*) {
    auto* car = self->player->getSelectedCar();
    auto* resource = car->resource.vehicle ? &car->resource : &car->equipment->resource;
    ApplyGarageUpgrades(car->upgrades, resource->vehicle);
    return 0;
}
namespace GameShopLua {
int shop_getCurrentUpgrade(lua_State* state) {
    NativeGamePlayerLuaWrapper wrapper;
    InitializeGamePlayerLuaWrapper(&wrapper, lrc_score_players::getLocalPlayer());
    return GamePlayerLuaCurrentUpgrade(&wrapper, nullptr, state);
}
int shop_isUpgradeOwned(lua_State* state) {
    NativeGamePlayerLuaWrapper wrapper;
    InitializeGamePlayerLuaWrapper(&wrapper, lrc_score_players::getLocalPlayer());
    return GamePlayerLuaIsUpgradeOwned(&wrapper, nullptr, state);
}
int shop_applyUpgradesToCar(lua_State* state) {
    NativeGamePlayerLuaWrapper wrapper;
    InitializeGamePlayerLuaWrapper(&wrapper, lrc_score_players::getLocalPlayer());
    return GamePlayerLuaApplyUpgrades(&wrapper, nullptr, state);
}
}
}
