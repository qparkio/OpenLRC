#pragma once
#include "ScoreReplayServices.h"
#include <cstdint>

namespace lrc::game {
// The activation prefix belongs to the static EndRace scene at00932240.
// Its complete scene lifecycle is composed by that owner, not this callback
// adapter. These two bytes are borrowed from the same native scene storage.
struct GameRaceFinishState {
    NativeReplaySceneActivation& scene; //00932240
    std::uint8_t& pending; //00932298, accumulated nonzero request
    std::uint8_t& requested; //0093229c, preserves the original CL byte
};
class GameRaceFinishServices {
public:
    explicit GameRaceFinishServices(GameRaceFinishState state) noexcept : state(state) {}
    ~GameRaceFinishServices();
    void Activate();
    void Deactivate() noexcept;
    static GameRaceFinishServices& Required();
    GameRaceFinishState state;
};
void FinalizeGameRaceScores(); //0051239c
void __fastcall FinishGameRace(std::uint8_t requested); //005124b8, ECX byte
}