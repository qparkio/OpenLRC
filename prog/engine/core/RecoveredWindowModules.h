#pragma once
#include "GuiInputEvents.h"
#include "../drv/input/RecoveredDirectInputRuntime.h"
#include "../include/native_dx9_window.h"
#include "../recovery/foundation_lifecycle.h"
#include <memory>
#include <vector>

namespace lrc::input {
struct VideoModuleRecord {
    foundation::ModuleRecord module;
    const char* configFilename; // +10
    const char* className;      // +14
    const char* title;          // +18
    std::int32_t showCommand;   // +1C
    void* icon;                // +20, HICON
    std::int32_t windowedOverride; // +24; negative preserves configured choice
    const dagor_native::dx9::WindowRectangle* rectangle; // +28, borrowed
};
static_assert(sizeof(VideoModuleRecord) == 44 && offsetof(VideoModuleRecord, rectangle) == 40);

// Callbacks bind the separately recovered video and renderer lifecycle bodies.
// Their state and this registry adapter must outlive registered modules.
struct WindowModuleCallbacks {
    void* context;
    const char* (*videoName)(void*);
    void (*initializeVideo)(void*, VideoModuleRecord&);
    void (*shutdownVideo)(void*, VideoModuleRecord&);
    const char* (*rendererName)(void*);
    void (*initializeRenderer)(void*, foundation::ModuleRecord&);
    void (*shutdownRenderer)(void*, foundation::ModuleRecord&);
};
class WindowModuleRegistry {
public:
    WindowModuleRegistry(VideoModuleRecord*& videoGlobal, foundation::ModuleRecord*& rendererGlobal,
        foundation::ContainerAllocator*& currentAllocator, foundation::ModuleRegistry&, WindowModuleCallbacks);
    void RegisterVideo(const char* configuration, const char* className, std::int32_t showCommand,
        void* icon, const char* title, std::int32_t windowedOverride, const dagor_native::dx9::WindowRectangle*); // 006D0804
    void RegisterRenderer(); // 006D07BC
    foundation::InitializationModule* VideoBinding(VideoModuleRecord*);
    foundation::InitializationModule* RendererBinding(foundation::ModuleRecord*);
private:
    VideoModuleRecord*& video_;
    foundation::ModuleRecord*& renderer_;
    foundation::ContainerAllocator*& allocator_;
    foundation::ModuleRegistry& registry_;
    WindowModuleCallbacks callbacks_;
    std::vector<std::unique_ptr<foundation::InitializationModule>> videoBindings_, rendererBindings_;
};
class WindowTextPlatform {
public:
    virtual ~WindowTextPlatform() = default;
    virtual std::int32_t SetText(GuiWindowHandle, const char*) = 0;
};
class Win32WindowTextPlatform final : public WindowTextPlatform {
public:
    std::int32_t SetText(GuiWindowHandle, const char*) override;
};
std::int32_t SetCurrentWindowText(const GuiInputSources&, const char*, WindowTextPlatform&); // 006D06E4
void PublishApplicationWindows(GuiInputSources&, DirectInputRuntimeState&, void*& deviceWindow,
    GuiWindowHandle mainWindow, void* device, std::uintptr_t instance); // 006D06F4
} // namespace lrc::input
