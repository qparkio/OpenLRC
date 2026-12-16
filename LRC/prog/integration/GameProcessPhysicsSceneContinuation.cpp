#include "GameProcessPhysicsSceneContinuation.h"
#include "GameProcessPhysicalObjects.h"
#include "GameProcessPhysicalConsole.h"
#include "GameProcessPhysicalControls.h"

namespace lrc::game {
GameProcessPhysicsSceneContinuation::GameProcessPhysicsSceneContinuation(
    GameProcessPhysicalObjects& objects,GameProcessPhysicalConsole& console,
    GameProcessPhysicalControls& controls) noexcept
    : objects_(objects),console_(console),controls_(controls) {}
bool GameProcessPhysicsSceneContinuation::Ready() const noexcept {
    return controls_.SceneInitializationAvailable();
}
void GameProcessPhysicsSceneContinuation::RegisterPhysicalObjectFactory() {
    objects_.RegisterPhysicalFactory(); //004aa5d9->004adf34->00699ba0
}
void GameProcessPhysicsSceneContinuation::RegisterPhysicalConsoleProcessor() {
    console_.Register(); //004aa622->0067df00
}
void GameProcessPhysicsSceneContinuation::AddPhysicalObjectClasses(foundation::IniReader& reader) {
    objects_.AddClasses(reader); //004aa64b->00699c58
}
void GameProcessPhysicsSceneContinuation::InitializePhysicalControls(std::uint8_t enabled) {
    controls_.Initialize(enabled); //004aa7ba->004aa820,mandatory genuine scene/HUD binding
}
}
