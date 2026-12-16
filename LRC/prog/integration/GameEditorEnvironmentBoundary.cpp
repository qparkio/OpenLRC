#include "GameEditorEnvironment.h"
#include "GameEditorEnvironmentBoundary.h"
#include "GameProcessEditorEnvironment.h"
#include "GameEditorEnvironmentRuntime.h"
#include <atomic>

namespace lrc::game {
namespace {
std::atomic<std::uint32_t> unavailableCalls{0};
}
void InitializeGameEditorEnvironment() {
    GameProcessEditorEnvironment::Required().Runtime().Initialize();
}
void ReleaseGameEditorEnvironment() {
    GameProcessEditorEnvironment::Required().Runtime().Release();
}
void SetGameEditorCameraAngles(float horizontal,float vertical) {
    GameProcessEditorEnvironment::Required().Runtime().SetAngles(horizontal,vertical);
}
void SetGameEditorCameraPosition(float x,float y,float z) {
    GameProcessEditorEnvironment::Required().Runtime().SetPosition(x,y,z);
}
std::uint32_t GameEditorEnvironmentUnavailableCallCount() noexcept {
    return unavailableCalls.load(std::memory_order_relaxed);
}
}
