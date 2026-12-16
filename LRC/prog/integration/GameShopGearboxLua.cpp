#include <iterator>
#include "GameShopLua.h"
#include "GameLuaDataBlock.h"
#include "GameLuaStrings.h"
#include "game/GameCarDynamics.h"
#include <cmath>
#include <cstdio>
#include "game/GamePlayerCar.h"
#include "game/GameVehiclePhysicalStorage.h"
#include <cstring>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lua.h"
}

namespace lrc::game::GameShopLua {
namespace {
void writeGearField(foundation::DataBlock& block, const char* format,
                    std::int32_t number, float value) {
    GameLuaString key("");
    if (key.value.characters && key.value.count > 0)
        lrc_score_host::formatString(&key.value, 16, format, &number);
    block.SetReal(key.CStr(), value);
}
double engineRpmForLua(float angularSpeed) {
    const float sixty = 60.0f; //008fc58c
    const std::uint32_t twoPiBits = 0x40c90fdbu; //008fc590
    double result;
    __asm {
        fld angularSpeed
        fmul sixty
        fdiv dword ptr [twoPiBits]
        fstp result
    }
    return result;
}
}
int shop_getCurEngineMaxRpm(lua_State* state) { //00528120
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    auto* resource = car->resource.vehicle ? &car->resource : &car->equipment->resource;
    auto* physical = reinterpret_cast<NativePhysicalVehicleStorage*>(resource->vehicle);
    lua_pushnumber(state, engineRpmForLua(physical->engineMaximumRpm));
    return 1;
}
int shop_getCustomGearBox(lua_State* state) { //00528170
    auto* player = lrc_score_players::getLocalPlayer();
    if (!player || !player->getSelectedCar()) { lua_pushnil(state); return 1; }
    const bool forceDefault = lua_gettop(state) && !lua_toboolean(state, 1);
    auto* car = player->getSelectedCar();
    if (!car->haveCustomGearBox || forceDefault || car->gearCount <= 0 ||
        static_cast<unsigned>(car->gearCount) > std::size(car->gears)) {
        lua_pushnil(state);
        return 1;
    }
    foundation::DataBlock block;
    block.SetReal("numGears", static_cast<float>(car->gearCount));
    for (int index = 0; index < car->gearCount; ++index) {
        const auto number = index + 1;
        const auto* gear = &car->gears[index];
        writeGearField(block, "minRpm%d", number, gear->minimumRpm);
        writeGearField(block, "maxRpm%d", number, gear->maximumRpm);
        writeGearField(block, "k%d", number, gear->ratio);
    }
    PushDataBlockTable(state, block);
    return 1;
}
int shop_setCustomGearBox(lua_State* state) { // 00528650
    auto* player = lrc_score_players::getLocalPlayer();
    auto* car = player ? player->getSelectedCar() : nullptr;
    if (!car) return 0;
    if (lua_isnil(state, 1)) {
        car->haveCustomGearBox = 0;
        return 0;
    }
    foundation::DataBlock block;
    if (!ReadDataBlockTable(block, state, 1)) return 0;
    const float count = block.GetReal("numGears", 0);
    if (!(count >= 1 && count <= 32) || std::trunc(count) != count) return 0;
    block.SetBool("haveCustomGearBox", true);
    LoadGarageCustomGearbox(car, block);
    return 0;
}

namespace {
struct GraphSession {
    GraphSession() { AllocateDynamicsGraphs(); }
    ~GraphSession() { ReleaseDynamicsGraphs(); }
};

// Lua graph tables keep a copy. The native sample storage belongs to the
// measurement and is released before the results are returned to the menu.
void copySamples(lua_State* lua, int index, const ScoreNativeTable<float>& samples) {
    if (!lua_istable(lua, index)) return;
    lua_pushstring(lua, "samples");
    lua_newtable(lua);
    for (int n = 0; n < samples.count; ++n) {
        lua_pushnumber(lua, samples.entries[n]);
        lua_rawseti(lua, -2, n + 1);
    }
    lua_rawset(lua, index);
}
}

int shop_testGearBox(lua_State* lua) { // 0052871c
    if (lua_gettop(lua) < 3 || IsCarDynamicsActive()) return 0;
    auto* player = lrc_score_players::getLocalPlayer();
    auto* car = player ? player->getSelectedCar() : nullptr;
    if (!car) return 0;
    auto* vehicle = car->resource.vehicle;
    if (!vehicle && car->equipment) vehicle = car->equipment->resource.vehicle;
    if (!vehicle) return 0;
    NativeGarageDynamicData result{};
    foundation::DataBlock shifts;
    {
        GraphSession capture;
        if (!MeasureCarDynamics(vehicle, &result, 0)) return 0;
        auto** graphs = GetDynamicsGraphs();
        for (int index = 0; index < 3; ++index)
            if (graphs[index]) copySamples(lua, index + 1, *graphs[index]);
        const auto* changes = GetDynamicsGearChanges();
        const int count = changes ? changes->count : 0;
        for (int index = 0; index < count; ++index) {
            const auto& shift = changes->entries[index];
            char key[24], value[96];
            std::snprintf(key, sizeof(key), "_%d", index + 1);
            std::snprintf(value, sizeof(value), "%d@%d@%f", shift.from + 1,
                shift.to + 1, shift.sample / 100.0);
            shifts.SetStr(key, value);
        }
        shifts.SetReal("num", static_cast<float>(count));
    }
    lua_pushnumber(lua, result.velocity);
    lua_pushnumber(lua, result.acceleration);
    PushDataBlockTable(lua, shifts);
    return 3;
}
}
