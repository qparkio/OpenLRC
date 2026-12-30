#include "GameDemoPlayback.h"
#include "GameAIPlayer.h"
#include "LadaGameMode.h"
#include "PlayerTab.h"
#include "TrackInfo.h"
#include "ScoreGameplayContext.h"
#include <stdexcept>

namespace {
lrc::game::GameDemoPlaybackServices* activeDemo = nullptr;

// Test before storing the rounded clock. Only the in-race timer resets on trigger.
bool advanceDemoTimer(float& elapsed, float limit, float delta, bool restart) {
    const double next = double(elapsed) + delta;
    const bool due = next > limit;
    elapsed = due && restart ? 0.0f : float(next);
    return due;
}

std::int32_t demoRandom(std::uint32_t& seed, std::int32_t divisor) {
    seed = seed * 0x41c64e6du + 0x3039u; //same0092d8f4 used by actors/radio
    return static_cast<std::int32_t>((seed >> 16) & 0x7fffu) % divisor;
}
int chooseDemoGroup(std::uint32_t& seed, int count, int previous) {
    // When the previous group is skipped, reserve one fewer random index.
    const bool skip = previous >= 0 && previous < count;
    if (count <= int(skip)) return -1;
    const int next = demoRandom(seed, count - int(skip));
    return next + (skip && next >= previous);
}

struct DemoRaceCandidates {
    ScoreNativeTable<std::int32_t> values;
    DemoRaceCandidates() { values.initialize(lrc_score_host::defaultAllocator); }
    ~DemoRaceCandidates() {
        //00517060..70, and native FH3 unwind: captured allocator, no getter.
        if (values.entries) values.allocator->methods->release(values.allocator, values.entries);
    }
};
}

namespace lrc::game {
GameDemoPlaybackServices::GameDemoPlaybackServices(NativeGameDemoPlaybackState value) noexcept : state(value) {}
GameDemoPlaybackServices::~GameDemoPlaybackServices() { Deactivate(); }
void GameDemoPlaybackServices::Activate() {
    if (activeDemo && activeDemo != this) throw std::logic_error("Game demo owner already active");
    activeDemo = this;
}
void GameDemoPlaybackServices::Deactivate() noexcept { if (activeDemo == this) activeDemo = nullptr; }
GameDemoPlaybackServices& GameDemoPlaybackServices::Required() {
    if (!activeDemo) throw std::logic_error("Game demo owner is not active");
    return *activeDemo;
}

void __fastcall AdvanceGameDemoPlayback(float delta) { //00516cc4
    auto& demo = GameDemoPlaybackServices::Required().state;
    if (!demo.inputEnabled) return;
    auto& input = GamePlayerInputServices::Required().state;
    auto& modeState = GameModeServices::Required().state;
    auto* mode = modeState.mode;
    if (mode->methods->current(mode) == 1) {
        if (!(GameCarPlayerServices::Required().state.raceElapsed > 0)) return;
        if (input.suspended) return;
        if (!advanceDemoTimer(input.idleTime, demo.gameDelay, delta, true)) return;
        auto* player = lrc_score_players::getLocalPlayer();
        mode = modeState.mode; //native re-reads00931ec0 after local-player getter
        if (mode->methods->current(mode) == 1) {
            if (player) {
                auto* vehicle = PhysicalPlayerVehicle(player); //004f5584
                auto* saved = player->liveCar;
                input.savedController = saved;
                saved->player = nullptr; //+80; this keeps the native null dereference contract
                auto* ai = CreateAIPlayer(vehicle, player, "resources/game/ai_player.cfg");
                auto* temporary = ScoreCarOwner(ai ? &ai->base : nullptr);
                player->setLiveCar(temporary); //004f5504, same UserPreferences.autoGBox owner
                CarPlayerMethods(temporary).initialize(temporary); //+18
                CarPlayerMethods(temporary).initializeScore(temporary); //+20
                temporary->resetRequested = 0;
                CopyGameCarPlayerProgress(temporary, input.savedController); //0046850c
                vehicle->collisionOwner = temporary;
                vehicle->gameOwner = temporary;
                if (PhysicalVehicleDirectionNegative(vehicle, nullptr) & 0xffu)
                    ReversePhysicalVehicleDirection(vehicle, nullptr);
            } else input.savedController = nullptr;
            ScoreGameplayContext::Required().hud.release(); //004d04b4, even with no local player
        }
        input.suspended = 1; //also when the second mode read no longer returns1
        return;
    }
    mode = modeState.mode;
    if (mode->methods->current(mode) != 3 || input.suspended) return;
    if (!advanceDemoTimer(input.idleTime, demo.menuDelay, delta, false)) return;
    auto& catalog = NativeTrackCatalog(); //00500504
    auto* previous = catalog.getGroup(catalog.selectedGroupIndex);
    const int next = chooseDemoGroup(modeState.random, catalog.groups.count, NativeTrackIndex(catalog, previous));
    auto* current = catalog.getGroup(next);
    if (!current) return;
    catalog.selectedGroupIndex = next;
    DemoRaceCandidates candidates;
    for (std::int32_t index = 0; index < current->races.count; ++index) {
        auto* race = current->getRace(index); //004ff5cc
        if (!race || race->mode == 4 || race->mode == 3) continue;
        if (race == current->getRace(current->selectedRaceIndex)) continue;
        candidates.values.append(index); //native realloc+blockSize, failure InsertRecords(growth8)
    }
    if (candidates.values.count)
        current->selectedRaceIndex = candidates.values.entries[demoRandom(modeState.random, candidates.values.count)];
    mode = modeState.mode;
    input.suspended = 1;
    mode->methods->transition(mode, 1);
}

//Existing main scene declaration; the typed public owner above records the
//actual demo/autoplay purpose of this native address.
void AdvanceGameInputEvents(float delta) { AdvanceGameDemoPlayback(delta); }
}
