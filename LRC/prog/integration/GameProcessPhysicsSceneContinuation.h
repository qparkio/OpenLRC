#pragma once
#include "GameProcessPhysics.h"

namespace lrc::game {
class GameProcessPhysicalObjects;
class GameProcessPhysicalConsole;
class GameProcessPhysicalControls;

//Borrows the sole process owners. It supplies the four original004aa5ac
//calls, without creating a scene, controls, registry or successful fallback.
class GameProcessPhysicsSceneContinuation final : public GamePhysicsSceneContinuation {
public:
    GameProcessPhysicsSceneContinuation(GameProcessPhysicalObjects&,
        GameProcessPhysicalConsole&,GameProcessPhysicalControls&) noexcept;
    bool Ready() const noexcept override;
    void RegisterPhysicalObjectFactory() override;
    void RegisterPhysicalConsoleProcessor() override;
    void AddPhysicalObjectClasses(foundation::IniReader&) override;
    void InitializePhysicalControls(std::uint8_t enabled) override;
private:
    GameProcessPhysicalObjects& objects_;
    GameProcessPhysicalConsole& console_;
    GameProcessPhysicalControls& controls_;
};
}
