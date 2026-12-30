#pragma once

#include "GameInitialization.h"
#include "GameLocalizationBridge.h"
#include "GameFoundationBridge.h"
#include "core/ApplicationStartup.h"
#include "core/InputModuleRegistration.h"
#include "core/ConsoleDisplay.h"
#include "ScriptSys/LuaExceptionTransport.h"
#include "recovery/game_resources.h"

namespace lrc::game {
class GameIniFiles;
void __fastcall deleteUid(NativeGameInitialization*, void*, std::uint32_t flags);
void __fastcall initializeMainMenuUid(NativeGameInitialization*, void*);

// The original 004380f8 entry receives WinMain's four values through the
// Engine bootstrap, plus its input-mode byte. ECX/EDX are the first two values;
// the three remaining values are stack arguments. No new game loop is used.
using NativeLrcApplicationEntry = std::int32_t (__fastcall*)(void*, void*, const char*,
    std::int32_t, std::uint8_t);

// Mandatory boundaries of existing Engine/application owners. Their concrete
// composition is separate from the LRC entry bodies below. There are no
// success/default implementations here, and these methods are not a native
// vtable declaration or new recovery claims for the Engine functions.
struct GameApplicationEngineServices {
    virtual ~GameApplicationEngineServices() = default;
    virtual std::int32_t BootstrapProcess(void* instance, void* previousInstance,
        char* commandLine, std::int32_t showCommand, NativeLrcApplicationEntry) = 0; //005452a8
    virtual void BeginSplash(const char*) = 0; //0068e800
    virtual void RegisterLanguageModule() = 0; //006de42c
    virtual void RegisterFontModule() = 0; //006de474
    virtual void RegisterDebugRenderer() = 0; //0067e0a4
    virtual void LoadShaderLibrary(const char*, std::uint8_t model,
        std::uint32_t maximumModel, std::uint32_t flags) = 0; //00664d30
    virtual void InitializeProcessGameGlobals() = 0; //005450cc, Engine startup owner
    virtual void InitializeLuaLibrary() = 0; //006156d0
    virtual void RegisterSceneActivation() = 0; //006d1040
    virtual void RegisterSceneTiming() = 0; //006d12a4
    virtual void RegisterVisibilityOwner() = 0; //006b5cd0
    virtual void RegisterParticleSystem() = 0; //006c8e54
    virtual void RegisterFlyScene() = 0; //006d2444
    virtual void PublishGuiCallback(void*) = 0; //00690b74
    virtual void RegisterGameConsole() = 0; //0067df00, one existing ProcessorRegistry
    virtual void RegisterGameResourceFactories() = 0; //00436f50 calls00546ef4/0055d928/006bf36c/006d522c/006c1d6c
    virtual void WorkCycle() = 0; //0068ebe8
};

// Game GUI owners supplied by the corresponding game source families. This
// boundary deliberately remains mandatory until those owners are composed.
struct GameApplicationGuiServices {
    virtual ~GameApplicationGuiServices() = default;
    virtual void InitializeFonts(const char*) = 0; //005cb2d4
    virtual void InitializeGuiHotkeys(const char*) = 0; //005c8e10
    virtual void InitializeMenuOwner() = 0; //005308f8
    virtual void InitializeMinimap() = 0; //00535a38
    virtual void* ConsoleOwner() = 0; //005cc6dc
    virtual void InstallConsole(void*, const char*) = 0; //0067cf4c, command registration
};

struct GameApplicationModuleBindings {
    foundation::InitializationModule& racers; //00930a8c, mask21/priority100
    foundation::InitializationModule& audio; //00930a9c, mask2/priority100
    foundation::InitializationModule& once; //00930aac, mask21/priority100
    foundation::InitializationModule& particles; //00930abc, mask21/priority100
    foundation::InitializationModule& scene; //00930acc, mask1021/priority100
    foundation::InitializationModule& createCars; //00930ae0, mask1020/priority100
    foundation::InitializationModule& latest; //00930af0, mask1020/priority9
};
struct NativeGameApplicationStartupState {
    std::int32_t& argumentCount; //009b6f84, same ApplicationConsoleState
    const char* const*& arguments; //009b6f88
    std::uint8_t& newGui; //0092a674, shared with the GUI startup owner
    const char* windowConfiguration; //address0092a668, inline literal "game.cfg"
    std::uint8_t& inputEnabled; //0092abd0, byte written by00516b00
    NativeScoreString& sceneName; //00930a50
    NativeScoreString& sceneConfiguration; //00930a60
    NativeGameInitialization& mainMenuInitialization; //00930b00
    NativeGameInitialization& gameInitialization; //00930b18
    void* guiCallback; //address of inline object00930b38, not a pointer cell
    std::uint32_t& sceneRestartWord; //00930adc, explicitly zeroed in004360bc
};

class GameApplicationStartupServices {
public:
    GameApplicationStartupServices(NativeGameApplicationStartupState,
        GameApplicationModuleBindings, GameApplicationEngineServices&,
        GameApplicationGuiServices&, GameFoundationBridge&, GameIniFiles&, resources::GameResources&,
        GameLocalizationBridge&, foundation::ModuleRegistry&, foundation::EngineClock&,
        foundation::EngineTimeState&, foundation::LifecycleCallbacks&,
        foundation::LifecycleExitRegistration, input::InputModuleRegistration&,
        core::ApplicationStartup&, input::GuiInputSources&, input::DirectInputRuntimeState&,
        void*& deviceWindow, input::ApplicationWindowState&,
        input::WindowTextPlatform&, console::ConsoleDisplayState&, console::ConsoleFormatApi) noexcept;
    ~GameApplicationStartupServices();
    void Activate();
    void Deactivate() noexcept;
    static GameApplicationStartupServices& Required();
    void InitializeModuleRecords(); //004360bc module slice; does not initialize unrelated world storage
    void InitializeUids(); //004360bc two native String/derived table slices
    void RegisterModules(); //00435f88
    void InitializeMainMenuUid(); //00437450
    void InitializeGameUid(); //004373f0
    void StartupWindow(void* instance, void* previousInstance,
        std::int32_t showCommand, std::uint8_t inputMode); //004382d8

    NativeGameApplicationStartupState state;
    GameApplicationModuleBindings bindings;
    GameApplicationEngineServices& engine;
    GameApplicationGuiServices& gui;
    GameFoundationBridge& foundation;
    GameIniFiles& files;
    resources::GameResources& resources; //same catalog used by garage/resource factories
    GameLocalizationBridge& localization;
    foundation::ModuleRegistry& modules;
    foundation::EngineClock& clock;
    foundation::EngineTimeState& time;
    foundation::LifecycleCallbacks& lifecycle;
    foundation::LifecycleExitRegistration exits;
    input::InputModuleRegistration& inputModules;
    core::ApplicationStartup& application;
    input::GuiInputSources& inputSources;
    input::DirectInputRuntimeState& directInput;
    void*& deviceWindow;
    input::ApplicationWindowState& window;
    input::WindowTextPlatform& windowText;
    console::ConsoleDisplayState& console;
    console::ConsoleFormatApi consoleFormatting;
};

std::int32_t __fastcall RunNativeLrcApplication(void* instance, void* previousInstance,
    const char* commandLine, std::int32_t showCommand, std::uint8_t inputMode); //004380f8
void InitializeNativeGaragePalette(); //004cf330, canonical palette00931bc0
void __fastcall SetGameInputEnabled(std::uint8_t); //00516b00,same canonical0092abd0 byte
}
