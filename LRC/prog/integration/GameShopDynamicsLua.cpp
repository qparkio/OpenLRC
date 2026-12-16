#include "GameShopLua.h"
#include "GameLuaDataBlock.h"
#include "GameLuaNumbers.h"
#include "GameLuaStrings.h"
#include "GameFoundationBridge.h"
#include "GameAudioScene.h"
#include "game/GameCarDynamics.h"
#include "game/TrackInfo.h"
#include "gui/GameMenuScene.h"
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lua.h"
}

namespace lrc::game {
NativeScoreVehicle* FindShopPhysicalCar(NativeScoreEquipment** model,
    NativeScoreCar** garage, NativeScoreCar** temporary) { //00527f18
    *model = nullptr; *garage = nullptr; *temporary = nullptr;
    NativeScoreVehicle* physical = nullptr;
    auto& shop = GameShopLuaServices::Required().state;
    if (shop.previewModel) {
        *model = shop.previewModel;
        physical = shop.previewModel->resource.vehicle;
        auto* player = lrc_score_players::getLocalPlayer();
        if (player && shop.previewModel == player->getSelectedCar()->equipment) {
            *model = nullptr;
            *garage = player->getSelectedCar();
        }
    }
    if (!physical) {
        auto* player = lrc_score_players::getLocalPlayer();
        if (player && player->getSelectedCar()) {
            auto* selected = player->getSelectedCar();
            auto* resource = selected->resource.vehicle ? &selected->resource : &selected->equipment->resource;
            physical = resource->vehicle;
            *garage = player->getSelectedCar();
        }
        if (!physical && shop.newGameCurrentCar >= 0) {
            auto* registry = GamePlayerCarServices::Required().ModelRegistry();
            auto* selected = ModelAt(registry->newGameOrder.entries[shop.newGameCurrentCar]);
            if (selected) {
                physical = selected->resource.vehicle;
                *model = selected;
                auto* player = lrc_score_players::getLocalPlayer();
                if (player->hasGarageModel(*model)) *garage = player->findGarageCar(*model);
            }
        }
    }
    if (!*garage && *model) {
        auto* memory = lrc_score_host::temporaryAllocator;
        auto* created = static_cast<NativeScoreCar*>(memory->methods->allocate(memory, 0x224));
        if (created) {
            try { InitializeGarageCar(created, *model); }
            catch (...) { GameFoundationBridge::Required().ReleaseAnyMemory(created); throw; }
        }
        *temporary = created;
        *garage = created;
        ApplyGarageUpgrades(created->upgrades, physical);
    }
    return physical;
}
namespace {
__declspec(naked) std::uint8_t __fastcall calculateGarageProperties(
    NativeScoreCar*, NativeGarageDynamicData*, const char*, std::int32_t) { //0049627c
    __asm {
        xor eax, eax
        ret 8
    }
}
struct TemporaryGarageGuard {
    NativeScoreCar*& car;
    ~TemporaryGarageGuard() noexcept(false) { if (car) DestroyGarageCar(car, 1); }
};
}
namespace GameShopLua {
int shop_calcCarPhysParams(lua_State* state) { //00527d84
    bool calculate = true;
    const char* kind = nullptr;
    std::int32_t id = -1;
    if (lua_gettop(state)) calculate = lua_toboolean(state, 1) != 0;
    if (lua_gettop(state) > 2) {
        kind = lua_tostring(state, 2);
        id = lua_numbers::Truncate(state, 3);
    }
    NativeScoreEquipment* model;
    NativeScoreCar* garage;
    NativeScoreCar* temporary;
    auto* physical = FindShopPhysicalCar(&model, &garage, &temporary);
    if (!physical) { lua_pushnil(state); return 1; }
    NativeGarageDynamicData values;
    const auto success = calculate ? calculateGarageProperties(garage, &values, kind, id)
                                   : MeasureCarDynamics(physical, &values, 1);
    if (!success) {
        lua_pushnil(state);
        if (temporary) DestroyGarageCar(temporary, 1);
        return 1;
    }
    if (temporary) DestroyGarageCar(temporary, 1);
    lua_pushnumber(state, static_cast<double>(values.velocity));
    lua_pushnumber(state, static_cast<double>(values.acceleration));
    lua_pushnumber(state, static_cast<double>(values.control));
    lua_pushnumber(state, static_cast<double>(values.mass));
    return 4;
}
int shop_getCurDynamicsValues(lua_State* state) { //00533780
    NativeScoreEquipment* model;
    NativeScoreCar* garage;
    NativeScoreCar* temporary;
    FindShopPhysicalCar(&model, &garage, &temporary);
    if (!garage || !garage->haveDynamicData) {
        if (temporary) DestroyGarageCar(temporary, 1);
        return 0;
    }
    foundation::DataBlock block;
    TemporaryGarageGuard guard{temporary}; //armed only after the native DataBlock ctor
    WriteGarageDynamics(garage->dynamicData, block);
    PushDataBlockTable(state, block);
    if (temporary) { DestroyGarageCar(temporary, 1); temporary = nullptr; }
    return 1;
}
int shop_retrieveLastDriveTestUpgrade(lua_State* state) { //005338b4
    auto& shop = GameShopLuaServices::Required().state;
    const auto pending = shop.lastDriveTestUpgrade;
    shop.lastDriveTestUpgrade = 0;
    lua_pushboolean(state, pending);
    NativeScoreRaceGroup* track;
    NativeScoreRace* race;
    if (pending && FindNativeDrivingTest(track, race) && race->unknown30) {
        const char* title = race->title.characters && race->title.count > 0 ? race->title.characters : "";
        const std::uint32_t arguments[2] = {
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(title)), race->unknown44
        };
        {
            GameLuaString formatted("");
            if (formatted.value.characters && formatted.value.count > 0)
                lrc_score_host::formatString(&formatted.value, 0x40, "%s@%d",
                    reinterpret_cast<const std::int32_t*>(arguments));
            lua_pushstring(state, formatted.CStr());
        }
        race->unknown30 = 0;
        return 2;
    }
    return 1;
}
int shop_stopLazyMeasurements(lua_State*) { //00534580
    auto& pending = GameMenuSceneServices::Required().state.pending;
    if (pending) {
        NativeGarageDynamicData values;
        FinishCarDynamics(&values);
        pending = 0;
        auto& shop = GameShopLuaServices::Required().state;
        if (shop.measurementTemporaryCar) {
            DestroyGarageCar(shop.measurementTemporaryCar, 1);
            shop.measurementTemporaryCar = nullptr;
        }
        shop.measurementWordBC = 0;
        shop.measurementWordC4 = 0;
        StopGameAudio(1);
        shop.measurementFlagD8 = 0;
    }
    return 0;
}
}
}
