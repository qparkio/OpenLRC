#include "GameShopLua.h"
#include "GameLuaDataBlock.h"
#include "GameLuaStrings.h"
#include "GameFoundationBridge.h"
#include "game/GamePlayerCar.h"
#include "game/GameVehiclePhysicalStorage.h"
#include <cstring>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lua.h"
}

namespace lrc::game::GameShopLua {
namespace {
struct GarageGearboxSnapshot {
    std::uint8_t unknown00[0x0c];
    NativeGarageGear gears[32];
    std::int32_t count;
    std::uint8_t unknown190[0x14];
};
static_assert(sizeof(GarageGearboxSnapshot) == 0x1a4);
float gearCountAsFloat(std::int32_t count) {
    float result;
    __asm {
        fild count
        fstp result
    }
    return result;
}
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
    if (!car->haveCustomGearBox || forceDefault) { lua_pushnil(state); return 1; }
    GarageGearboxSnapshot snapshot;
    std::memcpy(&snapshot, car, sizeof(snapshot));
    foundation::DataBlock block;
    block.SetReal("numGears", gearCountAsFloat(snapshot.count));
    for (std::int32_t index = 0; index < snapshot.count;
         index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u)) {
        const auto number = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u);
        auto* gear = reinterpret_cast<const NativeGarageGear*>(
            reinterpret_cast<const unsigned char*>(&snapshot) + 0x0c +
            static_cast<std::uint32_t>(index) * 12u);
        writeGearField(block, "minRpm%d", number, gear->minimumRpm);
        writeGearField(block, "maxRpm%d", number, gear->maximumRpm);
        writeGearField(block, "k%d", number, gear->ratio);
    }
    PushDataBlockTable(state, block);
    return 1;
}
int shop_setCustomGearBox(lua_State* state) { //00528650
    foundation::DataBlock block;
    auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar();
    if (lua_type(state, 1) == LUA_TNIL) car->haveCustomGearBox = 0;
    else if (ReadDataBlockTable(block, state, 1)) {
        block.SetBool("haveCustomGearBox", true);
        LoadGarageCustomGearbox(car, block);
    }
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext("../..\\LRC/prog/gui\\shop.cpp", 0xd49);
    diagnostics.FatalWithShutdown("to do");
    return 0;
}
}
