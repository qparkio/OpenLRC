#include "GameGuiLua.h"
#include "GameLuaNumbers.h"
#include "GameGarageTextureCapture.h"
#include "game/GamePlayerCar.h"
#include "game/GameSavedProfiles.h"

namespace lrc::game {
namespace GameGuiLua {
int setCurrentPlayerCar(lua_State* state) { //005299b8
    const auto index = lua_numbers::TruncateOneBased(state, 1);
    auto* player = lrc_score_players::localPlayer;
    auto* previous = player->getSelectedCar();
    if (index == player->selectedCarIndex) return 0;
    if (previous) {
        SetGarageCarEnabled(previous, false, true);
        auto* model = previous->equipment;
        if (model) {
            GamePlayerCarServices::Required().ReleaseResource(model->resource); //004f88a0
            model->placementVehicle = nullptr;
        }
    }
    SelectGarageCar(player, index, false);
    BeginGarageTextureCapture();
    if (auto* car = player->getSelectedCar()) {
        auto& flag = GameGuiLuaServices::Required().textureUpdateInProgress;
        flag = 1;
        SetGarageCarEnabled(car, true, true);
        flag = 0;
    }
    EndGarageTextureCapture();
    NativeSavedProfileOwner().SetEnabled(1);
    return 0;
}
}
}
