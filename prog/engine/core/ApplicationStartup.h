#pragma once
#include "RecoveredApplicationWindow.h"
#include "RecoveredWindowModules.h"

namespace lrc::core {
struct MainModuleCallbacks {
    void* context;
    void (*initialize)(void*); // 006D024C, console/autoexec startup
    void (*shutdown)(void*);   // 006D0364, command processor shutdown
};
const char* MainModuleName(); // 006D0244
void ResetApplicationModulePointers(input::VideoModuleRecord*& video, foundation::ModuleRecord*& renderer,
    void*& commandProcessor, foundation::ModuleRecord*& mainModule); // 006D07A4
class ApplicationStartup {
public:
    ApplicationStartup(input::ApplicationWindowState&, input::ApplicationWindowPlatform&,
        foundation::ModuleRecord*& mainModule, foundation::ContainerAllocator*&,
        foundation::ModuleRegistry&, foundation::EngineClock&, foundation::EngineTimeState&,
        foundation::LifecycleCallbacks&, MainModuleCallbacks);
    void Initialize(); // 006D070C
    foundation::InitializationModule* Binding(foundation::ModuleRecord*);
private:
    input::ApplicationWindowState& window_;
    input::ApplicationWindowPlatform& platform_;
    foundation::ModuleRecord*& main_;
    foundation::ContainerAllocator*& allocator_;
    foundation::ModuleRegistry& modules_;
    foundation::EngineClock& clock_;
    foundation::EngineTimeState& time_;
    foundation::LifecycleCallbacks& lifecycle_;
    MainModuleCallbacks callbacks_;
    std::vector<std::unique_ptr<foundation::InitializationModule>> bindings_;
};
} // namespace lrc::core
