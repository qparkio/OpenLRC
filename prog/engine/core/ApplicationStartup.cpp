#include "ApplicationStartup.h"

namespace lrc::core {
const char* MainModuleName() {return "main";}
void ResetApplicationModulePointers(input::VideoModuleRecord*& video, foundation::ModuleRecord*& renderer,
        void*& commandProcessor, foundation::ModuleRecord*& mainModule) {
    video = nullptr;
    renderer = nullptr;
    commandProcessor = nullptr;
    mainModule = nullptr;
}
ApplicationStartup::ApplicationStartup(input::ApplicationWindowState& window, input::ApplicationWindowPlatform& platform,
        foundation::ModuleRecord*& mainModule, foundation::ContainerAllocator*& allocator, foundation::ModuleRegistry& modules,
        foundation::EngineClock& clock, foundation::EngineTimeState& time, foundation::LifecycleCallbacks& lifecycle,
        MainModuleCallbacks callbacks)
    : window_(window), platform_(platform), main_(mainModule), allocator_(allocator), modules_(modules),
      clock_(clock), time_(time), lifecycle_(lifecycle), callbacks_(callbacks) {}
foundation::InitializationModule* ApplicationStartup::Binding(foundation::ModuleRecord* record) {
    if (!record) return nullptr;
    for (auto& binding : bindings_) if (&binding->record == record) return binding.get();
    auto binding = std::make_unique<foundation::InitializationModule>(foundation::InitializationModule{
        *record, this,
        [](foundation::InitializationModule&) {return MainModuleName();},
        [](foundation::InitializationModule& m) {auto& s=*static_cast<ApplicationStartup*>(m.context);s.callbacks_.initialize(s.callbacks_.context);},
        [](foundation::InitializationModule& m) {auto& s=*static_cast<ApplicationStartup*>(m.context);s.callbacks_.shutdown(s.callbacks_.context);}});
    auto* result=binding.get();bindings_.push_back(std::move(binding));return result;
}
void ApplicationStartup::Initialize() {
    auto* process = platform_.CurrentProcess();
    platform_.SetPriority(process, window_.highPriority ? 0x80u : 0x20u);
    window_.initializing = 1;
    modules_.Initialize(0x7fffffffu, clock_, time_, lifecycle_);
    // Preserve the original return-only clearing. A thrown module callback
    // never reaches this write; adding an RAII reset would change behavior.
    window_.initializing = 0;
    auto* record = main_;
    if (!record) {
        auto& allocator = *allocator_;
        record = static_cast<foundation::ModuleRecord*>(allocator.allocate(allocator.context,sizeof(foundation::ModuleRecord)));
        if (record) {foundation::ConstructMaskedModule(*record,0x40000000u,10);record->virtualTable=0x009fe9f4;}
        main_ = record;
    }
    modules_.Register(Binding(record));
}
} // namespace lrc::core
