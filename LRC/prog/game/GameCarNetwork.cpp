#include "GameCarNetwork.h"
#include "GameCarPlayer.h"
#include "GameCarPlayerClasses.h"
#include "GameAISourceBindings.h"
#include "GameSavedProfiles.h"
#include "GameVehiclePhysicalNativeEntries.h"
#include "GameVehiclePhysicsControls.h"
#include "GameVehiclePhysicalRuntime.h"
#include "ScorePlayerRanking.h"
#include "TrackInfo.h"
#include "EndRace.h"
#include "LadaGameMode.h"
#include "integration/GameFoundationBridge.h"
#include "net/GameNetworkGameThread.h"

extern "C" int __cdecl _purecall();

namespace lrc::game {
namespace {
using Network = NativeGameCarNetwork;
using Methods = NativeGameCarNetworkMethods;
NativeGameCarPlayer* carOf(NativeScorePlayer* player) {
    return player ? reinterpret_cast<NativeGameCarPlayer*>(player->liveCar) : nullptr;
}

void __fastcall destroyBase(Network* network, void*, std::uint32_t flags) {
    network->methods = &GameCarNetworkBaseMethods();
    if (flags & 1u) lrc_score_host::releaseAnyMemory(network);
}
std::int32_t __fastcall playerCount(Network*) { return aiActivePlayerCount(); }

void __fastcall collectPlayers(Network*, void*, ScoreNativeTable<NativeGameCarPlayer*>* output) {
    const auto count = aiActivePlayerCount();
    if (count > 0 && output->count + count > output->capacity) {
        auto* allocator = output->allocator;
        const auto size = (output->count + count) * sizeof(NativeGameCarPlayer*);
        auto* entries = static_cast<NativeGameCarPlayer**>(
            allocator->methods->reallocate(allocator, output->entries, size));
        const auto bytes = allocator->methods->blockSize(allocator, entries);
        if (entries) {
            output->capacity = bytes / sizeof(*entries);
            output->entries = entries;
        }
    }
    for (int i = 0; i < aiActivePlayerCount(); ++i) {
        if (auto* car = carOf(aiActivePlayer(i))) {
            if (output->append(car) < 0) {
                auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
                diagnostics.SetContext(__FILE__, __LINE__);
                diagnostics.FatalWithShutdown("Could not append an active car to the race");
            }
        }
    }
}

float elapsed() { return GameCarPlayerServices::Required().state.raceElapsed; }

void startRace(Network& network) {
    network.started = 1;
    network.finished = network.finishNotified = 0;
    auto& seed = GameModeServices::Required().state.random;
    seed = seed * 0x41c64e6du + 12345u;
    if (((seed >> 16) & 3u) == 0) aiLocalPlayer();

    for (int i = 0; i < aiActivePlayerCount(); ++i) {
        if (auto* car = carOf(aiActivePlayer(i))) {
            car->methods->deactivate(reinterpret_cast<NativeScoreModifierOwner*>(car));
            car->vehicle->methods->activate(car->vehicle);
        }
    }
}

void notifyFinish(Network& network) {
    network.finished = 1;
    if (network.finishNotified) return;
    network.finishNotified = 1;
    if (SavedProfileNetworkActive()) {
        FinishGameNetworkRace();
        GameNetworkLeaveRace();
    }
    aiLocalPlayer();
    FinalizeGameRaceScores();
    FinishGameRace(1);
}

void checkKnockouts(int limit) {
    if (limit <= 0) return;
    for (int i = 0; i < aiActivePlayerCount(); ++i) {
        auto* car = carOf(aiActivePlayer(i));
        if (!car || car->knockoutCount < limit) continue;

        for (int j = 0; j < aiActivePlayerCount(); ++j) {
            auto* player = aiActivePlayer(j);
            auto* other = carOf(player);
            if (!other) continue;
            if (other->player) other->player->finishTime = elapsed();
            other->resetRequested = other->scorePaused = 1;
            player->raceStatus = 1;
            if (other->knockoutCount < limit) player->finished = 1;
        }
        break;
    }
}

void eliminateLast(ScoreNativeTable<NativeScorePlayer*>& players) {
    // The sorted list is consumed from the back. Only the unique
    // last car is eliminated. An active car that has not crossed the first lap ends the scan.
    for (int i = players.count - 1; i >= 0; --i) {
        auto* car = carOf(players.entries[i]);
        if (!car || car->scorePaused) continue;
        for (int j = 0; j < players.count; ++j) {
            if (i == j) continue;
            auto* other = carOf(players.entries[j]);
            if (other && !other->scorePaused && car->lapCounter >= other->lapCounter) return;
        }
        if (car->lapCounter <= 0) return;
        if (car->player) car->player->finishTime = elapsed();
        car->methods->finish(reinterpret_cast<NativeScoreModifierOwner*>(car));
        players.entries[i] = nullptr;
    }
}

struct FinishConditions {
    bool lap = false, distance = false, checkpoints = false, timedMode = false;

    FinishConditions(const Network& network, const NativeScoreRace* race, const NativeGameCarPlayer& car) {
        switch (race ? race->mode : 0) {
        case 0:
        case 2:
        case 5:
            timedMode = true;
            lap = network.lapLimit > 0 && network.lapLimit < car.lapCounter;
            distance = race && race->sprintLength > 0 && race->sprintLength < car.progressc4;
            break;
        case 7:
            checkpoints = car.rankingCounter == car.visitedCheckpoints.count;
            break;
        case 8:
            timedMode = true;
            distance = car.pathParameter > double(car.path->length) - 2.0;
            break;
        }
    }

    bool reached() const { return lap || distance || checkpoints; }

    void stop(NativeScorePlayer& player, NativeGameCarPlayer& car, bool timeout) const {
        if (!car.scorePaused) {
            if (car.player) car.player->finishTime = elapsed();
            if (reached() || !timedMode) player.raceStatus = 1;
            if (car.visitedCheckpoints.count && timeout) player.raceStatus = 4;
            car.scorePaused = 1;
        }
        car.resetRequested = 1;
        SetPhysicalVehicleResetValue(car.vehicle, nullptr, 0);
        SetPhysicalVehicleResetRates(car.vehicle, nullptr, 1);
    }
};
} // namespace

const NativeGameCarNetworkMethods& GameCarNetworkBaseMethods() {
    static const Methods methods {
        reinterpret_cast<decltype(Methods::destroy)>(&destroyBase),
        reinterpret_cast<decltype(Methods::advance)>(&_purecall),
        reinterpret_cast<decltype(Methods::reset)>(&_purecall),
        reinterpret_cast<decltype(Methods::unused0c)>(&_purecall),
        reinterpret_cast<decltype(Methods::unusedWord)>(&_purecall),
        reinterpret_cast<decltype(Methods::playerCount)>(&_purecall),
        reinterpret_cast<decltype(Methods::collectPlayers)>(&_purecall)
    };
    return methods;
}
const NativeGameCarNetworkMethods& GameCarNetworkMethods() {
    static const Methods methods {
        reinterpret_cast<decltype(Methods::destroy)>(&DestroyGameCarNetwork),
        reinterpret_cast<decltype(Methods::advance)>(&AdvanceGameCarNetwork),
        reinterpret_cast<decltype(Methods::reset)>(&ResetGameCarNetwork),
        reinterpret_cast<decltype(Methods::unused0c)>(&physical_native::lrcPhysicalIgnoreEvent),
        reinterpret_cast<decltype(Methods::unusedWord)>(&physical_native::lrcPhysicalRejectOne),
        reinterpret_cast<decltype(Methods::playerCount)>(&playerCount),
        reinterpret_cast<decltype(Methods::collectPlayers)>(&collectPlayers)
    };
    return methods;
}

void __fastcall ConstructGameCarNetwork(Network* network) {
    network->methods = &GameCarNetworkMethods();
    network->finishNotified = 0;
    try {
        network->players.initialize(lrc_score_host::requiredScoreAllocator());
    } catch (...) {
        network->methods = &GameCarNetworkBaseMethods();
        throw;
    }
    for (auto& value : network->words28) value = 0;
    network->started = network->finished = 0;
    network->countdown = 1;
    network->lapLimit = 1;
    network->rankingElapsed = 0;
    network->rankingInterval = 0.5f;
}
void __fastcall DestroyGameCarNetwork(Network* network, void*, std::uint32_t flags) {
    auto& players = network->players;
    try {
        if (players.entries) players.allocator->methods->release(players.allocator, players.entries);
    } catch (...) {
        network->methods = &GameCarNetworkBaseMethods();
        throw;
    }
    destroyBase(network, nullptr, flags);
}
void __cdecl DestroyStaticGameCarNetwork() {
    DestroyGameCarNetwork(CurrentGameCarNetwork(), nullptr, 0);
}
void __fastcall ResetGameCarNetwork(Network* network) {
    network->started = network->finished = network->finishNotified = 0;
    network->lapLimit = 1;
    network->countdown = 5;
    network->rankingElapsed = 0;
    for (int i = 0; i < aiActivePlayerCount(); ++i)
        if (auto* car = carOf(aiActivePlayer(i))) car->resetRequested = 1;
}
void __stdcall AddGameRaceElapsed(float delta) {
    GameCarPlayerServices::Required().state.raceElapsed += delta;
}

void __fastcall AdvanceGameCarNetwork(Network* network, void*, float delta) {
    GameVehiclePhysicalRuntime::Required();
    if (!aiActivePlayerCount() || (SavedProfileNetworkActive() && !GameNetworkRaceFinished())) return;

    const double countdown = double(network->countdown) - delta;
    network->countdown = float(countdown);
    if (!network->started) {
        if (countdown >= 0) return;
        startRace(*network);
    }
    AddGameRaceElapsed(delta);
    network->rankingElapsed -= delta;
    auto* mode = GameModeServices::Required().state.mode;
    if (mode->methods->current(mode) == 1 && !(network->rankingElapsed > 0)) {
        network->rankingElapsed = network->rankingInterval;
        lrc_score_players::RefreshRanking(2);
        lrc_score_players::RefreshRanking(4);
    }

    auto& players = network->players;
    lrc_score_players::SortRegisteredPlayers(12, &players);
    auto* race = NativeTrackCatalog().getCurrentRace();
    const int kind = race ? race->mode : 0;
    const bool timeout = race && race->timeLimit >= 0 && elapsed() >= race->timeLimit;
    bool localPresent = false, localRacing = false, allStopped = true;
    for (int i = 0; i < players.count; ++i) {
        auto* player = players.entries[i];
        auto* car = carOf(player);
        if (!car) continue;
        if (player == aiLocalPlayer()) localPresent = true;
        const FinishConditions finish(*network, race, *car);
        if (timeout || finish.reached()) {
            finish.stop(*player, *car, timeout);
        } else if (!car->scorePaused) {
            allStopped = false;
            if (car->player == aiLocalPlayer()) localRacing = true;
        }
    }
    if (!network->finished) {
        if (allStopped || (localPresent && !localRacing)) notifyFinish(*network);
        else if (kind == 5) eliminateLast(players);
        else if (kind == 1) checkKnockouts(race->fragLimit);
    }
    players.count = 0;
}
} // namespace lrc::game
