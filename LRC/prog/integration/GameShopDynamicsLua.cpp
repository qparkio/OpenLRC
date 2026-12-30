#include "GameShopLua.h"
#include "GameLuaDataBlock.h"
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
namespace {
// A model selected before the player owns a car needs its default upgrades.
// The temporary garage entry belongs to this query, including on early exits.
struct ShopCar {
    NativeScoreVehicle* physical = nullptr;
    NativeScoreCar* garage = nullptr;
    NativeScoreCar* temporary = nullptr;

    ShopCar() = default;
    ShopCar(const ShopCar&) = delete;
    ShopCar& operator=(const ShopCar&) = delete;
    ~ShopCar() noexcept(false) {
        if (temporary) DestroyGarageCar(temporary, 1);
    }

    void resolve() {
        const auto& shop = GameShopLuaServices::Required().state;
        auto* player = lrc_score_players::getLocalPlayer();
        auto* selected = player ? player->getSelectedCar() : nullptr;
        auto* model = shop.previewModel;
        if (model) {
            physical = model->resource.vehicle;
            if (selected && selected->equipment == model) garage = selected;
        }
        if (!physical && selected) {
            garage = selected;
            physical = selected->resource.vehicle;
            if (!physical && selected->equipment) physical = selected->equipment->resource.vehicle;
        }
        if (!physical && shop.newGameCurrentCar >= 0) {
            const auto* registry = GamePlayerCarServices::Required().ModelRegistry();
            if (registry && shop.newGameCurrentCar < registry->newGameOrder.count) {
                model = ModelAt(registry->newGameOrder.entries[shop.newGameCurrentCar]);
                if (model) {
                    physical = model->resource.vehicle;
                    garage = player ? player->findGarageCar(model) : nullptr;
                }
            }
        }
        if (garage || !model || !physical) return;
        auto* memory = lrc_score_host::temporaryAllocator;
        auto* car = static_cast<NativeScoreCar*>(memory->methods->allocate(memory, sizeof(NativeScoreCar)));
        if (!car) {
            physical = nullptr;
            return;
        }
        try { InitializeGarageCar(car, model); }
        catch (...) { GameFoundationBridge::Required().ReleaseAnyMemory(car); throw; }
        temporary = garage = car;
        if (garage->upgrades) ApplyGarageUpgrades(garage->upgrades, physical);
    }
};
}
namespace GameShopLua {
int shop_calcCarPhysParams(lua_State* state) { //00527d84
    // The retail preview request (0049627c) always reports unavailable.
    // Only an explicit false asks for a real test of the current physical car.
    if (!lua_gettop(state) || lua_toboolean(state, 1)) {
        lua_pushnil(state);
        return 1;
    }
    NativeGarageDynamicData values{};
    {
        ShopCar car;
        car.resolve();
        if (!car.physical || !MeasureCarDynamics(car.physical, &values, 1)) {
            lua_pushnil(state);
            return 1;
        }
    }
    lua_pushnumber(state, values.velocity);
    lua_pushnumber(state, values.acceleration);
    lua_pushnumber(state, values.control);
    lua_pushnumber(state, values.mass);
    return 4;
}

int shop_getCurDynamicsValues(lua_State* state) { //00533780
    ShopCar car;
    car.resolve();
    if (!car.garage || !car.garage->haveDynamicData) return 0;
    foundation::DataBlock block;
    WriteGarageDynamics(car.garage->dynamicData, block);
    PushDataBlockTable(state, block);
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
