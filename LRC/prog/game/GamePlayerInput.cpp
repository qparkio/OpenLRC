#include "GamePlayerInput.h"
#include "GameAIPlayer.h"
#include "LadaGameMode.h"
#include "PlayerTab.h"
#include "ScoreGameplayContext.h"
#include <stdexcept>

namespace {
lrc::game::GamePlayerInputServices* activePlayerInput = nullptr;

// The physical vehicle keeps these same words. These source thunks retain
// native x87 comparison/order without inventing a second physics state.
const float inputDirectionZero = 0.0f; //008fafac/008fae28
}
namespace lrc::game {
__declspec(naked) std::uint32_t __fastcall PhysicalVehicleDirectionNegative(NativeScoreVehicle*, void*) { //004a20ec
    __asm {
        FLD dword ptr [ecx + 0x528]
        XOR edx, edx
        FCOMP dword ptr [inputDirectionZero]
        FNSTSW ax
        SAHF
        MOV eax, 1
        JC negativeDone
        MOV eax, edx
    negativeDone:
        MOVZX eax, al
        RET
    }
}
__declspec(naked) void __fastcall ReversePhysicalVehicleDirection(NativeScoreVehicle*, void*) { //00492c00
    __asm {
        FLD dword ptr [ecx + 0x528]
        FCHS
        FST dword ptr [ecx + 0x528]
        FCOMP dword ptr [inputDirectionZero]
        FNSTSW ax
        SAHF
        JNC directionDone
        MOV dword ptr [ecx + 0x4f8], 0
    directionDone:
        RET
    }
}
}

namespace lrc::game {
GamePlayerInputServices::GamePlayerInputServices(NativeGamePlayerInputState state) noexcept : state(state) {}
GamePlayerInputServices::~GamePlayerInputServices() { Deactivate(); }
void GamePlayerInputServices::Activate() {
    if (activePlayerInput && activePlayerInput != this)
        throw std::logic_error("Game player input owner already active");
    activePlayerInput = this;
}
void GamePlayerInputServices::Deactivate() noexcept {
    if (activePlayerInput == this) activePlayerInput = nullptr;
}
GamePlayerInputServices& GamePlayerInputServices::Required() {
    if (!activePlayerInput) throw std::logic_error("Game player input owner is not active");
    return *activePlayerInput;
}

void SetGamePlayerInputSuspended(std::uint8_t value) { //00516b18
    auto& state = GamePlayerInputServices::Required().state;
    state.pendingWord = 0;
    if (state.suspended == value) return;
    auto* player = lrc_score_players::getLocalPlayer();
    if (value) {
        auto* mode = GameModeServices::Required().state.mode;
        if (mode->methods->current(mode) == 1) {
            if (player) {
                auto* vehicle = PhysicalPlayerVehicle(player); //native keeps this pointer in EDI
                auto* saved = player->liveCar;
                state.savedController = saved;
                saved->player = nullptr;
                auto* allocated = CreateAIPlayer(vehicle, player, "resources/game/ai_player.cfg"); //009c353c
                auto* temporary = ScoreCarOwner(allocated ? &allocated->base : nullptr);
                player->setLiveCar(temporary);
                CarPlayerMethods(temporary).initialize(temporary);
                CarPlayerMethods(temporary).initializeScore(temporary);
                temporary->resetRequested = 0;
                CopyGameCarPlayerProgress(temporary, state.savedController);
                vehicle->collisionOwner = temporary;
                vehicle->gameOwner = temporary;
                if (PhysicalVehicleDirectionNegative(vehicle, nullptr) & 0xffu) ReversePhysicalVehicleDirection(vehicle, nullptr);
            } else state.savedController = nullptr;
            ScoreGameplayContext::Required().hud.release(); //004d04b4,also runs for a missing local player
        }
    } else {
        auto* mode = GameModeServices::Required().state.mode;
        if (mode->methods->current(mode) == 1 && state.savedController) {
            if (player) {
                auto* temporary = player->liveCar;
                auto* vehicle = PhysicalPlayerVehicle(player);
                if (temporary) {
                    CopyGameCarPlayerProgress(state.savedController, temporary);
                    temporary->player = nullptr;
                    CarPlayerMethods(temporary).query(temporary, 0x24f815d4u);
                    CarPlayerMethods(temporary).release(temporary);
                }
                player->setLiveCar(state.savedController);
                state.savedController->vehicle = vehicle;
                lrc_score_players::rebuildActivePlayers();
                auto* saved = state.savedController; //native reload after rebuilding the active registry
                saved->player = player;
                vehicle->collisionOwner = saved;
                vehicle->gameOwner = saved;
                ScoreGameplayContext::Required().hud.release();
            }
            state.savedController = nullptr;
        }
    }
    state.suspended = value;
}
}
