#include "GamePlayerLua.h"
#include "GameShopLua.h"
#include "GameLuaStrings.h"
#include "GameLuaDataBlock.h"
#include "game/GamePlayerCar.h"
#include "game/PlayerTab.h"

namespace lrc::game {
namespace {
foundation::DataBlock& appendCarRow(foundation::DataBlock& result, std::int32_t number) {
    GameLuaString key("");
    if (key.value.characters) lrc_score_host::formatString(&key.value, 8, "%d", &number); // Garage.gui indexes the list with tostring(i)
    return result.AddBlock(key.CStr());
}
}
void __fastcall PushGarageCarsForStage(std::int32_t stage, NativeScorePlayer* player, lua_State* lua) {
    auto* registry = GamePlayerCarServices::Required().ModelRegistry();
    foundation::DataBlock result;
    std::int32_t number = 1;
    for (std::int32_t index = 0; index < registry->classes.entries[stage].civilianModels.count; ++index) {
        auto& row = appendCarRow(result, number++);
        WriteGarageModelLuaFields(registry->classes.entries[stage].civilianModels.entries[index], player, row);
    }
    if (registry->classes.entries[stage].raceModel) {
        auto& row = appendCarRow(result, number);
        WriteGarageModelLuaFields(registry->classes.entries[stage].raceModel, player, row);
    }
    result.SetInt("num", result.BlockCount());
    PushDataBlockTable(lua, result);
}
namespace GameShopLua {
int shop_getCarListForStage(lua_State* state) { //00525e38
    double stored;
    __asm {
        push 1
        push state
        call lua_tonumber
        add esp, 8
        fstp stored
    }
    auto* player = lrc_score_players::getLocalPlayer();
    const double minusOne = -1.0;
    std::uint16_t saved, truncate;
    std::int32_t stage;
    __asm {
        fld stored
        fadd minusOne
        fnstcw saved
        mov ax, saved
        or ax, 0c00h
        mov truncate, ax
        fldcw truncate
        fistp stage
        fldcw saved
    }
    PushGarageCarsForStage(stage, player, state);
    return 1;
}
}
}
