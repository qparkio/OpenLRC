#include "GameProcessCarPlayers.h"
#include "GameProcessFoundation.h"
#include "game/GameCarPlayerPaths.h"

namespace lrc::game {
struct GameProcessCarPlayers::State {
    GameProcessFoundation& foundation;
    const foundation::MathTables* math = nullptr;
    NativeCarPlayerPathRegistry* paths = nullptr; //00930ca0, PE BSS
    float raceElapsed = 0.0f; //00931cc8, PE BSS
    float bestLap = 0.0f; //00931ccc, PE BSS
    float maximumPlayerScore = 0.0f; //00931e14, PE BSS
    float roadPositionInterval = 2.0f; //0092a748, actual PE40000000
    GameCarPlayerServices services;
    bool active = false;
    explicit State(GameProcessFoundation& owner) : foundation(owner),
        services({paths, raceElapsed, bestLap, maximumPlayerScore, roadPositionInterval}) {}
};
GameProcessCarPlayers::GameProcessCarPlayers(GameProcessFoundation& foundation)
    : state_(std::make_unique<State>(foundation)) {}
GameProcessCarPlayers::~GameProcessCarPlayers() {
    if (state_->math) UnbindGameCarPlayerPathMath(*state_->math);
}
void GameProcessCarPlayers::Activate() {
    if (state_->active) return;
    (void)state_->foundation.Bridge().RequiredScoreAllocator();
    auto& math = state_->foundation.MathTables();
    BindGameCarPlayerPathMath(math);
    try { state_->services.Activate(); }
    catch (...) { UnbindGameCarPlayerPathMath(math); throw; }
    state_->math = &math;
    state_->active = true;
}
void GameProcessCarPlayers::Shutdown() {
    if (!state_->active) return;
    ClearGameCarPlayerPaths(); //0043cff8 clears canonical cell after destruction
    //Keep the service available for original process-exit callbacks; its
    //native paths cell is now null and repeated shutdown is harmless.
}
GameCarPlayerServices& GameProcessCarPlayers::Services() noexcept { return state_->services; }
}
