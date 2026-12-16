#include "GameDemoPlayback.h"
#include "GameAIPlayer.h"
#include "LadaGameMode.h"
#include "PlayerTab.h"
#include "TrackInfo.h"
#include "ScoreGameplayContext.h"
#include <stdexcept>

namespace {
lrc::game::GameDemoPlaybackServices* activeDemo = nullptr;
const float demoZero = 0.0f; //008fc330

__declspec(naked) std::uint32_t __fastcall demoRaceStarted(const float*) {
    __asm {
        FLD dword ptr [ecx]
        FCOMP dword ptr [demoZero]
        FNSTSW ax
        SAHF
        SETA al
        MOVZX eax, al
        RET
    }
}
//00516d3e..00516d6e: compare the extended sum BEFORE its float32 store.
__declspec(naked) std::uint32_t __fastcall advanceGameDemoTimer(
    std::uint32_t*, const float*, float) {
    __asm {
        FLD dword ptr [ecx]
        FLD dword ptr [esp + 4]
        FADDP st(1), st(0)
        FCOM dword ptr [edx]
        FNSTSW ax
        SAHF
        JA trigger
        FSTP dword ptr [ecx]
        XOR eax, eax
        RET 4
    trigger:
        FSTP st(0)
        MOV dword ptr [ecx], 0
        MOV eax, 1
        RET 4
    }
}
//00516e72..00516e8c: store float32, then compare the STILL extended sum.
__declspec(naked) std::uint32_t __fastcall advanceMenuDemoTimer(
    std::uint32_t*, const float*, float) {
    __asm {
        FLD dword ptr [ecx]
        FLD dword ptr [esp + 4]
        FADDP st(1), st(0)
        FST dword ptr [ecx]
        FCOMP dword ptr [edx]
        FNSTSW ax
        SAHF
        SETA al
        MOVZX eax, al
        RET 4
    }
}
std::int32_t demoRandom(std::uint32_t& seed, std::int32_t divisor) {
    seed = seed * 0x41c64e6du + 0x3039u; //same0092d8f4 used by actors/radio
    return static_cast<std::int32_t>((seed >> 16) & 0x7fffu) % divisor;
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
        if (!demoRaceStarted(&GameCarPlayerServices::Required().state.raceElapsed)) return;
        if (input.suspended) return;
        if (!advanceGameDemoTimer(&input.pendingWord, &demo.gameDelay, delta)) return;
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
    if (!advanceMenuDemoTimer(&input.pendingWord, &demo.menuDelay, delta)) return;
    auto& catalog = NativeTrackCatalog(); //00500504
    auto count = catalog.groups.count;
    auto* current = catalog.getGroup(catalog.selectedGroupIndex); //005002a4
    const auto previous = NativeTrackIndex(catalog, current); //005001bc
    if (previous < 0) --count;
    if (count <= 0) return;
    auto next = demoRandom(modeState.random, count);
    if (previous >= 0 && next >= previous) ++next;
    catalog.selectedGroupIndex = next; //005a7b38 literal field+18 store
    DemoRaceCandidates candidates;
    current = catalog.getGroup(catalog.selectedGroupIndex);
    for (std::int32_t index = 0; index < current->races.count; ++index) {
        auto* race = current->getRace(index); //004ff5cc
        if (race->mode == 4 || race->mode == 3) continue;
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
