#include "GameShopLua.h"
#include "GameMultiplayerLua.h"
#include "GameDeferredActions.h"
#include "GameLuaNumbers.h"
#include "GameFoundationBridge.h"
#include "game/GamePlayerCar.h"
#include "game/GameSavedProfiles.h"
#include "game/LadaGameMode.h"
#include "game/PlayerTab.h"

namespace lrc::game {
namespace {
struct CharacterPool {
    ScoreNativeTable<std::int32_t> values;
    CharacterPool() { values.initialize(GameFoundationBridge::Required().RequiredDefaultAllocator()); }
    ~CharacterPool() noexcept(false) { if (values.entries) values.allocator->methods->release(values.allocator, values.entries); }
};
std::uint32_t nextRandom() {
    auto& word = GameModeServices::Required().state.random;
    word = word * 0x41c64e6du + 0x3039u;
    return (word >> 16) & 0x7fffu;
}
}
void AssignNewGameOpponentCars() { //00525b48, same player/LCG/model owners
    CharacterPool pool;
    auto* aiRegistry = GamePlayerCarServices::Required().ModelRegistry();
    auto* modelRegistry = GamePlayerCarServices::Required().ModelRegistry();
    const auto aiCount = aiRegistry->newGameAiOrder.count;
    (void)lrc_score_players::SelectedCharacter();
    for (std::int32_t index = 0; index < PilotDefinitionCount(); ++index)
        if (index != lrc_score_players::SelectedCharacter()) pool.values.append(index);
    for (std::int32_t index = lrc_score_players::PlayerCount() - 1;
        index >= 0 && pool.values.count > 0; --index) {
        auto* player = lrc_score_players::PlayerAt(index);
        if (!player || player == lrc_score_players::getLocalPlayer()) continue;
        const auto picked = static_cast<std::int32_t>(static_cast<std::int64_t>(nextRandom())
            % static_cast<std::int64_t>(pool.values.count));
        const auto character = pool.values.entries[picked];
        pool.values.erase(picked);
        player->setCharacter(character);
        player->releaseActors();
        const auto carIndex = static_cast<std::int32_t>(static_cast<std::int64_t>(nextRandom())
            % static_cast<std::int64_t>(aiCount));
        auto* model = modelRegistry->modelOrder.entries[aiRegistry->newGameAiOrder.entries[carIndex]];
        player->money = static_cast<std::int32_t>(static_cast<std::uint32_t>(player->money)
            - static_cast<std::uint32_t>(model->price));
        AddGarageCar(player, model, true);
    }
}
namespace GameShopLua {
int newgame_selectCar(lua_State* lua) { //00525a24
    auto* registry = GamePlayerCarServices::Required().ModelRegistry();
    const auto index = lua_numbers::RoundedFloatOneBased(lua, 1);
    auto* model = ModelAt(registry->newGameOrder.entries[index]);
    if (SavedProfileNetworkActive()) {
        AddGarageCar(lrc_score_players::getLocalPlayer(), model, true);
        SaveNetworkProfilePlayer(lrc_score_players::getLocalPlayer());
        SaveNetworkGarageCars(0, 0);
        NativeSavedProfileOwner().SetEnabled(0);
    } else {
        AddGarageCar(lrc_score_players::getLocalPlayer(), model, true);
        AssignNewGameOpponentCars();
        NativeSavedProfileOwner().SetEnabled(1);
    }
    auto* action = CreateModeDeferredAction(0);
    GameDeferredActionServices::Required().Enqueue(action);
    return 0;
}
}
}
