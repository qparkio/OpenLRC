#pragma once
#include "game/GameCarNetwork.h"
#include "game/GameCarPlayerClasses.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
//Actual CarPlayer class Tab/local CRT prototype and CarNetwork0x34/metadata
//storage. Calls the existing genuine native constructor/CRT/static destructor,
//with one captured process-exit registry. No scene/World/vehicle is activated.
class GameProcessCarNetwork final {
public:
    explicit GameProcessCarNetwork(GameProcessFoundation&);
    ~GameProcessCarNetwork();
    GameProcessCarNetwork(const GameProcessCarNetwork&)=delete;
    GameProcessCarNetwork& operator=(const GameProcessCarNetwork&)=delete;
    void Activate();
    void Shutdown(); //after race controllers/players, before foundation exits
    bool Active() const noexcept;
    NativeGameCarNetwork& Network();
    NativeGameCarNetworkMetadata& Metadata();
    GameCarPlayerClassServices& Classes();
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
