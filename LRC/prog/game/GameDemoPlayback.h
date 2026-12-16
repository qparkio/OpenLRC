#pragma once
#include "GamePlayerInput.h"

namespace lrc::game {
struct NativeGameDemoPlaybackState {
    std::uint8_t& inputEnabled; //0092abd0, same GameApplicationStartup byte
    float& gameDelay; //0092abd4
    float& menuDelay; //0092abd8
};
// Owns no timer, player registry or random generator. Those are borrowed from
// GamePlayerInput, GameCarPlayer and GameMode's canonical native storage.
class GameDemoPlaybackServices {
public:
    explicit GameDemoPlaybackServices(NativeGameDemoPlaybackState) noexcept;
    ~GameDemoPlaybackServices();
    void Activate();
    void Deactivate() noexcept;
    static GameDemoPlaybackServices& Required();
    NativeGameDemoPlaybackState state;
};
void __fastcall AdvanceGameDemoPlayback(float); //00516cc4, ECX unused/stack float RET4
}
