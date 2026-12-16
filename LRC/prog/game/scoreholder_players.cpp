#include "scoreholder_native.h"
#include "integration/GameState.h"

NativeScoreCar* NativeScorePlayer::getSelectedCar() const {
    if (selectedCarIndex < 0 || selectedCarIndex >= carCount)
        return nullptr;
    return cars[selectedCarIndex];
}

namespace lrc_score_players {
NativeScorePlayerTable& allPlayers = racePlayers.get<NativeScorePlayerTable, 0xc>();
NativeScorePlayerTable& activePlayers = racePlayers.get<NativeScorePlayerTable, 0x1c>();
NativeScorePlayer*& localPlayer = racePlayers.get<NativeScorePlayer*, 0x2c>();
std::int32_t& localActiveIndex = raceLocalActiveIndex; //PE -1
const char*& scoreTablePath = raceScoreTablePath; 

namespace {
void appendActivePlayer(NativeScorePlayer* player) {
    if (activePlayers.count + 1 <= activePlayers.capacity) {
        activePlayers.entries[activePlayers.count++] = player;
        return;
    }

    const auto requestedCapacity = ((activePlayers.count + 8) / 8) * 8;
    auto* allocator = activePlayers.allocator;
    auto** storage = static_cast<NativeScorePlayer**>(allocator->methods->reallocate(
        allocator, activePlayers.entries,
        static_cast<std::uint32_t>(requestedCapacity) * 4));
    const auto bytes = allocator->methods->blockSize(allocator, storage);
    if (storage) {
        activePlayers.capacity = static_cast<std::int32_t>(bytes >> 2);
        activePlayers.entries = storage;
        activePlayers.entries[activePlayers.count++] = player;
    } else {
        lrc_score_host::insertArray(reinterpret_cast<void**>(&activePlayers.entries),
            &activePlayers.capacity, &activePlayers.count, allocator,
            activePlayers.count, 1, 4, &player, 8);
    }
}
}

void rebuildActivePlayers() {
    activePlayers.count = 0;
    localActiveIndex = -1;
    for (std::int32_t index = allPlayers.count - 1; index >= 0; --index) {
        auto* player = allPlayers.entries[index];
        if (player && player->getSelectedCar() && player->liveCar != nullptr) {
            if (player == localPlayer)
                localActiveIndex = activePlayers.count;
            appendActivePlayer(player);
        }
    }
}

NativeScorePlayer* __fastcall getActivePlayer(std::int32_t index) {
    return activePlayers.entries[index];
}

std::int32_t getLocalActiveIndex() {
    return localActiveIndex;
}

std::int32_t getActivePlayerCount() {
    return activePlayers.count;
}

NativeScorePlayer* getLocalPlayer() {
    return localPlayer;
}
}
