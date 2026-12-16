#pragma once
#include "game/GameCarPlayer.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;

//Canonical process cells00930ca0/00931cc8/00931ccc/00931e14/0092a748.
//Path/controller algorithms borrow these same cells; no world is allocated.
class GameProcessCarPlayers final {
public:
    explicit GameProcessCarPlayers(GameProcessFoundation&);
    ~GameProcessCarPlayers();
    GameProcessCarPlayers(const GameProcessCarPlayers&) = delete;
    GameProcessCarPlayers& operator=(const GameProcessCarPlayers&) = delete;
    void Activate();
    void Shutdown(); //after physical controllers release their path references
    GameCarPlayerServices& Services() noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
