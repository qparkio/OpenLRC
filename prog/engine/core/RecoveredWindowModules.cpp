#include "RecoveredWindowModules.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace lrc::input {
WindowModuleRegistry::WindowModuleRegistry(VideoModuleRecord*& video, foundation::ModuleRecord*& renderer,
        foundation::ContainerAllocator*& allocator, foundation::ModuleRegistry& registry, WindowModuleCallbacks callbacks)
    : video_(video), renderer_(renderer), allocator_(allocator), registry_(registry), callbacks_(callbacks) {}
foundation::InitializationModule* WindowModuleRegistry::VideoBinding(VideoModuleRecord* record) {
    if (!record) return nullptr;
    for (auto& binding : videoBindings_) if (&binding->record == &record->module) return binding.get();
    auto binding = std::make_unique<foundation::InitializationModule>(foundation::InitializationModule{
        record->module, this,
        [](foundation::InitializationModule& m) {auto& s = *static_cast<WindowModuleRegistry*>(m.context); return s.callbacks_.videoName(s.callbacks_.context);},
        [](foundation::InitializationModule& m) {auto& s = *static_cast<WindowModuleRegistry*>(m.context); s.callbacks_.initializeVideo(s.callbacks_.context, *reinterpret_cast<VideoModuleRecord*>(&m.record));},
        [](foundation::InitializationModule& m) {auto& s = *static_cast<WindowModuleRegistry*>(m.context); s.callbacks_.shutdownVideo(s.callbacks_.context, *reinterpret_cast<VideoModuleRecord*>(&m.record));}});
    auto* result = binding.get(); videoBindings_.push_back(std::move(binding)); return result;
}
foundation::InitializationModule* WindowModuleRegistry::RendererBinding(foundation::ModuleRecord* record) {
    if (!record) return nullptr;
    for (auto& binding : rendererBindings_) if (&binding->record == record) return binding.get();
    auto binding = std::make_unique<foundation::InitializationModule>(foundation::InitializationModule{
        *record, this,
        [](foundation::InitializationModule& m) {auto& s = *static_cast<WindowModuleRegistry*>(m.context); return s.callbacks_.rendererName(s.callbacks_.context);},
        [](foundation::InitializationModule& m) {auto& s = *static_cast<WindowModuleRegistry*>(m.context); s.callbacks_.initializeRenderer(s.callbacks_.context, m.record);},
        [](foundation::InitializationModule& m) {auto& s = *static_cast<WindowModuleRegistry*>(m.context); s.callbacks_.shutdownRenderer(s.callbacks_.context, m.record);}});
    auto* result = binding.get(); rendererBindings_.push_back(std::move(binding)); return result;
}
void WindowModuleRegistry::RegisterVideo(const char* configuration, const char* className, std::int32_t showCommand,
        void* icon, const char* title, std::int32_t windowed, const dagor_native::dx9::WindowRectangle* rectangle) {
    auto* record = video_;
    if (!record) {
        auto& allocator = *allocator_;
        record = static_cast<VideoModuleRecord*>(allocator.allocate(allocator.context, sizeof(VideoModuleRecord)));
        if (record) {
            foundation::ConstructMaskedModule(record->module, 1, 100);
            record->module.virtualTable = 0x009fe9a8;
        }
        video_ = record;
    }
    if (!record) throw foundation::StreamError("native video registration writes through null after allocation failure");
    record->configFilename = configuration;
    record->className = className;
    record->showCommand = showCommand;
    record->icon = icon;
    record->title = title;
    record->windowedOverride = windowed;
    record->rectangle = rectangle;
    registry_.Register(VideoBinding(record));
}
void WindowModuleRegistry::RegisterRenderer() {
    auto* record = renderer_;
    if (!record) {
        auto& allocator = *allocator_;
        record = static_cast<foundation::ModuleRecord*>(allocator.allocate(allocator.context, sizeof(foundation::ModuleRecord)));
        if (record) {
            foundation::ConstructMaskedModule(*record, 1, 100);
            record->virtualTable = 0x009fe9c4;
        }
        renderer_ = record;
    }
    registry_.Register(RendererBinding(record));
}
std::int32_t Win32WindowTextPlatform::SetText(GuiWindowHandle window, const char* text) {
    return ::SetWindowTextA(static_cast<HWND>(window), text);
}
std::int32_t SetCurrentWindowText(const GuiInputSources& sources, const char* text, WindowTextPlatform& platform) {
    return platform.SetText(sources.currentWindow, text);
}
void PublishApplicationWindows(GuiInputSources& sources, DirectInputRuntimeState& runtime, void*& deviceWindow,
        GuiWindowHandle mainWindow, void* device, std::uintptr_t instance) {
    runtime.applicationInstance = instance;
    sources.currentWindow = mainWindow;
    deviceWindow = device;
}
} // namespace lrc::input
