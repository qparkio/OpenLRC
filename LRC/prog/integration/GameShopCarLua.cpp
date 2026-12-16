#include "GameShopLua.h"
#include "GameLuaNumbers.h"
#include "GameGarageTransactions.h"
#include "GameGarageTextureCapture.h"
#include "GameGuiLua.h"
#include "game/GamePlayerCar.h"
#include "game/GameGarageVisualServices.h"
#include "game/GameVehicleFactoryVisual.h"
#include "game/GameVehiclePhysicalStorage.h"
#include "game/GameSavedProfiles.h"
#include "game/PlayerTab.h"
#include "recovery/game_resources.h"
#include <cstring>

namespace lrc::game::GameShopLua {
namespace {
struct TemporaryCar {
    NativeScoreCar value{};
    explicit TemporaryCar(NativeScoreEquipment* model) { InitializeGarageCar(&value, model); }
    ~TemporaryCar() noexcept(false) { DestroyGarageCar(&value, 0); }
};
const char* modelName(const NativeScoreEquipment& model) {
    return model.modelName.count > 0 && model.modelName.characters ? model.modelName.characters : "";
}
void prepareShopPreview(NativeScorePlayer& player, NativeScoreEquipment& model) {
    const auto index = GarageCarIndex(player, &model);
    const auto apply = [&](NativeScoreCar& car) {
        SetGarageModelEnabled(&model, 1, 1);
        ApplyGarageUpgrades(car.upgrades, model.resource.vehicle);
        ApplyGarageCarAppearance(&car, true);
    };
    if (index >= 0) apply(*player.cars[index]);
    else {
        TemporaryCar temporary(&model);
        apply(temporary.value);
    }
}
void prepareDefaultModel(NativeScoreEquipment& model) {
    TemporaryCar temporary(&model);
    SetGarageModelEnabled(&model, 1, 1);
    ApplyGarageUpgrades(temporary.value.upgrades, model.resource.vehicle);
}

}
int shop_enterCarShopNew(lua_State*) { //005252e0
    auto* model = lrc_score_players::getLocalPlayer()->getSelectedCar()->equipment;
    auto& state = GameShopLuaServices::Required().state;
    state.initialModel = model;
    state.previewModel = model;
    state.selectedModel = nullptr;
    return 0;
}
int shop_leaveCarShopNew(lua_State*) { //0052530c
    auto& owner = GameShopLuaServices::Required();
    auto& state = owner.state;
    // The GUI can destroy the same garage child again after Escape. Native
    // 0052530c treats a fully closed session as an idempotent no-op.
    if (!state.initialModel && !state.previewModel && !state.selectedModel) return 0;
    auto* player = lrc_score_players::getLocalPlayer();
    auto* target = state.selectedModel ? state.selectedModel : state.initialModel;
    const auto index = player ? GarageCarIndex(*player, target) : -1;
    if (!target || index < 0) throw std::logic_error("Shop exit requires a complete owned garage car");
    GarageProfileWritePause profile;
    auto* originalVehicle = target->resource.vehicle;
    BeginGarageTextureCapture();
    try {
        {
            ScopedGarageFlag flag(GameGuiLuaServices::Required().textureUpdateInProgress);
            SetGarageCarEnabled(player->cars[index], true, true);
        }
    } catch (...) {
        EndGarageTextureCapture();
        if (target != state.previewModel || !originalVehicle)
            DiscardPreparedGarageModel(*target, originalVehicle);
        profile.Complete();
        throw;
    }
    EndGarageTextureCapture();
    if (player->selectedCarIndex != index) SelectGarageCar(player, index, false);
    // A selected preview already has its completed placement. Retain it rather
    // than freeing it three times and immediately rebuilding the same model.
    if (state.previewModel && state.previewModel != target) ReleaseGarageModel(state.previewModel);
    if (state.initialModel && state.initialModel != target
        && state.initialModel != state.previewModel) ReleaseGarageModel(state.initialModel);
    state.initialModel = nullptr;
    state.previewModel = nullptr;
    state.selectedModel = nullptr;
    profile.Complete();
    owner.resources.FreeUnused();
    return 0;
}
int shop_showPreviewCar(lua_State* lua) { //005253e8
    auto* player = lrc_score_players::getLocalPlayer();
    auto& owner = GameShopLuaServices::Required();
    owner.resources.FreeUnused();
    const auto* requested = lua_tostring(lua, 1);
    auto& state = owner.state;
    auto* previous = state.previewModel;
    if (!player || !requested || !state.initialModel || !previous)
        throw std::logic_error("Car preview requires an active shop and model name");
    auto* target = _stricmp(requested, modelName(*state.initialModel)) == 0
        ? state.initialModel : ModelIndex(requested);
    if (!target) throw std::invalid_argument("Car preview model was not found");
    if (target == previous) return 0;
    GarageProfileWritePause profile;
    auto* originalVehicle = target->resource.vehicle;
    try {
        ScopedGarageFlag flag(state.constructingPreview);
        prepareShopPreview(*player, *target);
    } catch (...) {
        DiscardPreparedGarageModel(*target, originalVehicle);
        profile.Complete();
        throw;
    }
    // Publish only after the replacement, appearance and temporary members
    // have all completed; a failed build leaves the previous preview alive.
    SetGarageModelEnabled(previous, 0, 0);
    if (previous != state.initialModel) ReleaseGarageModel(previous);
    state.previewModel = target;
    profile.Complete();
    owner.resources.FreeUnused();
    return 0;
}
int shop_setCarVisible(lua_State* state) { //00525564
    const auto enabled = static_cast<std::uint8_t>(lua_toboolean(state, 1) != 0);
    if (auto* car = lrc_score_players::getLocalPlayer()->getSelectedCar()) {
        auto* resource = car->resource.vehicle ? &car->resource : &car->equipment->resource;
        SetGarageResourceEnabled(resource, enabled);
    }
    return 0;
}
int shop_buyCarNew(lua_State* state) { //005255ac
    auto* player = lrc_score_players::getLocalPlayer();
    auto* model = ModelIndex(lua_tostring(state, 1));
    if (!player || !model) throw std::invalid_argument("Purchased garage model was not found");
    GarageProfileWritePause profile;
    GarageCarListCheckpoint cars(*player);
    try { AddGarageCar(player, model, true); }
    catch (...) { cars.Rollback(); profile.Complete(); throw; }
    RemoveGarageModelFromShop(model);
    profile.Complete();
    NativeSavedProfileOwner().SetEnabled(1);
    return 0;
}
int shop_selectCar(lua_State* lua) { //005255f4
    auto* player = lrc_score_players::getLocalPlayer();
    auto& state = GameShopLuaServices::Required().state;
    auto* model = ModelIndex(lua_tostring(lua, 1));
    if (!player || !model) throw std::invalid_argument("Selected garage model was not found");
    GarageProfileWritePause profile;
    GarageCarListCheckpoint cars(*player);
    try { AddGarageCar(player, model, true); }
    catch (...) { cars.Rollback(); profile.Complete(); throw; }
    RemoveGarageModelFromShop(model);
    state.selectedModel = model;
    profile.Complete();
    return 0;
}
int shop_setCurrentCar(lua_State* lua) { //005256d0
    const auto index = lua_numbers::RoundedFloatOneBased(lua, 1);
    auto* model = ModelAt(index);
    if (!model) throw std::out_of_range("Shop car index is outside the model list");
    auto& owner = GameShopLuaServices::Required();
    auto& state = owner.state;
    auto* previous = ModelAt(state.currentCar);
    if (previous == model) return 0;
    GarageProfileWritePause profile;
    auto* originalVehicle = model->resource.vehicle;
    try {
        ScopedGarageFlag flag(state.constructingPreview);
        prepareDefaultModel(*model);
    } catch (...) {
        DiscardPreparedGarageModel(*model, originalVehicle);
        profile.Complete();
        throw;
    }
    if (previous) {
        SetGarageModelEnabled(previous, 0, 0);
        ReleaseGarageModel(previous);
    }
    state.currentCar = index;
    profile.Complete();
    owner.resources.FreeUnused();
    return 0;
}
int newgame_setCurrentCar(lua_State* lua) { //00525854
    auto* registry = GamePlayerCarServices::Required().ModelRegistry();
    const auto index = lua_numbers::RoundedFloatOneBased(lua, 1);
    if (index < 0 || index >= registry->newGameOrder.count)
        throw std::out_of_range("New-game car index is outside the model list");
    auto* model = ModelAt(registry->newGameOrder.entries[index]);
    auto* player = lrc_score_players::getLocalPlayer();
    if (!model || !player) throw std::logic_error("New-game preview requires a player and resolved model");
    auto& owner = GameShopLuaServices::Required();
    auto& state = owner.state;
    auto* previous = state.newGameCurrentCar >= 0 && state.newGameCurrentCar < registry->newGameOrder.count
        ? ModelAt(registry->newGameOrder.entries[state.newGameCurrentCar]) : nullptr;
    if (previous == model) return 0;
    GarageProfileWritePause profile;
    auto* originalVehicle = model->resource.vehicle;
    try {
        const auto owned = GarageCarIndex(*player, model);
        if (owned < 0) {
            ScopedGarageFlag flag(state.constructingPreview);
            prepareDefaultModel(*model);
            auto* physical = reinterpret_cast<NativePhysicalObjectStorage*>(model->resource.vehicle);
            if (!physical || !physical->setup)
                throw std::logic_error("New-game preview has no completed visual setup");
            if (auto* result = QueryFactoryVisualResource(
                reinterpret_cast<NativeActorSceneInstance*>(physical->setup))) {
                auto* visual = reinterpret_cast<NativeGarageVisualResource*>(result);
                ResetGaragePaintableTexture(visual->paint);
            }
        } else {
            ScopedGarageFlag flag(GameGuiLuaServices::Required().textureUpdateInProgress);
            SetGarageCarEnabled(player->cars[owned], true, true);
        }
    } catch (...) {
        DiscardPreparedGarageModel(*model, originalVehicle);
        profile.Complete();
        throw;
    }
    if (previous) {
        SetGarageModelEnabled(previous, 0, 0);
        const auto owned = GarageCarIndex(*player, previous);
        if (owned >= 0) SetGarageCarEnabled(player->cars[owned], false, false);
        ReleaseGarageModel(previous);
    }
    state.newGameCurrentCar = index;
    profile.Complete();
    owner.resources.FreeUnused();
    return 0;
}
}
