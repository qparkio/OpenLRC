#include "LrcLog.h"
#include "GameApplicationStartup.h"
#include "GameIniFiles.h"
#include "GameSceneSelection.h"
#include "GameStartupSettings.h"
#include "GameProcessMenuGame.h"
#include "UserPrefs.h"
#include "game/GameCareer.h"
#include "game/GameGarageVisualServices.h"
#include "game/GameSavedProfiles.h"
#include "game/GameTrackStorage.h"
#include "game/LadaGameMode.h"
#include "game/ScoreReplayServices.h"
#include "game/TrackInfo.h"
#include "recovery/foundation_filenames.h"
#include <stdexcept>

extern "C" int __cdecl _purecall(void);

namespace lrc::game {
namespace {
GameApplicationStartupServices* activeStartup = nullptr;

void __fastcall deleteUid(NativeGameInitialization* uid, void*, std::uint32_t flags);
void __fastcall initializeMainMenuUid(NativeGameInitialization*, void*) {
    GameApplicationStartupServices::Required().InitializeMainMenuUid();
}
void __fastcall initializeGameUid(NativeGameInitialization*, void*) {
    GameApplicationStartupServices::Required().InitializeGameUid();
}
void __fastcall pureInitialize(NativeGameInitialization*, void*) { _purecall(); } //native base table+04=007be2be
const NativeGameInitializationMethods baseUidMethods{ //009c1108
    reinterpret_cast<decltype(NativeGameInitializationMethods::destroy)>(&deleteUid),
    reinterpret_cast<decltype(NativeGameInitializationMethods::initialize)>(&pureInitialize)};
const NativeGameInitializationMethods mainMenuUidMethods{ //009c1150
    reinterpret_cast<decltype(NativeGameInitializationMethods::destroy)>(&deleteUid),
    reinterpret_cast<decltype(NativeGameInitializationMethods::initialize)>(&initializeMainMenuUid)};
const NativeGameInitializationMethods gameUidMethods{ //009c1158
    reinterpret_cast<decltype(NativeGameInitializationMethods::destroy)>(&deleteUid),
    reinterpret_cast<decltype(NativeGameInitializationMethods::initialize)>(&initializeGameUid)};

void releaseUid(void* object) {
    auto& uid = *static_cast<NativeGameInitialization*>(object);
    //00436aa8/00436b38 and00437684 write the base table before releasing String storage.
    uid.methods = &baseUidMethods;
    track_storage::Release(uid.name);
}
void __fastcall deleteUid(NativeGameInitialization* uid, void*, std::uint32_t flags) {
    releaseUid(uid); //0043772c/004377c0/00437854
    if (flags & 1) GameApplicationStartupServices::Required().foundation.ReleaseAnyMemory(uid);
}
void constructUid(NativeGameInitialization& uid, const char* name,
    const NativeGameInitializationMethods& methods) {
    uid.methods = &baseUidMethods;
    uid.initialized = 0;
    track_storage::Initialize(uid.name, false); //captured009b6a34; padding is untouched
    try { lrc_score_host::assignString(&uid.name, name); }
    catch (...) { track_storage::Release(uid.name); throw; }
    uid.methods = &methods;
}
void releaseModule(void* record) {
    foundation::DestroyModuleBase(*static_cast<foundation::ModuleRecord*>(record));
}
void constructModule(foundation::InitializationModule& module, std::uint32_t mask,
    std::int32_t priority, std::uint32_t nativeTable, foundation::LifecycleExitRegistration exits) {
    foundation::ConstructMaskedModule(module.record, mask, priority);
    module.record.virtualTable = nativeTable; //identity only; callbacks are the existing typed sidecar
    exits.add(exits.context, &releaseModule, &module.record);
}
}

GameApplicationStartupServices::GameApplicationStartupServices(NativeGameApplicationStartupState state,
    GameApplicationModuleBindings bindings, GameApplicationEngineServices& engine,
    GameApplicationGuiServices& gui, GameFoundationBridge& foundation, GameIniFiles& files,
    resources::GameResources& resources,
    GameLocalizationBridge& localization, foundation::ModuleRegistry& modules, foundation::EngineClock& clock,
    foundation::EngineTimeState& time, foundation::LifecycleCallbacks& lifecycle,
    foundation::LifecycleExitRegistration exits, input::InputModuleRegistration& inputModules,
    core::ApplicationStartup& application, input::GuiInputSources& inputSources,
    input::DirectInputRuntimeState& directInput, void*& deviceWindow,
    input::ApplicationWindowState& window, input::WindowTextPlatform& windowText,
    console::ConsoleDisplayState& console, console::ConsoleFormatApi consoleFormatting) noexcept
    : state(state), bindings(bindings), engine(engine), gui(gui), foundation(foundation), files(files), resources(resources),
      localization(localization), modules(modules), clock(clock), time(time), lifecycle(lifecycle), exits(exits),
      inputModules(inputModules), application(application), inputSources(inputSources), directInput(directInput),
      deviceWindow(deviceWindow), window(window), windowText(windowText), console(console),
      consoleFormatting(consoleFormatting) {}
GameApplicationStartupServices::~GameApplicationStartupServices() { Deactivate(); }
void GameApplicationStartupServices::Activate() {
    if (activeStartup && activeStartup != this) throw std::logic_error("Game application startup already composed");
    if (!exits.add) throw std::logic_error("Game application lifecycle exit registry is not composed");
    activeStartup = this;
}
void GameApplicationStartupServices::Deactivate() noexcept {
    if (activeStartup == this) activeStartup = nullptr;
}
GameApplicationStartupServices& GameApplicationStartupServices::Required() {
    if (!activeStartup) throw std::logic_error("Game application startup is not composed");
    return *activeStartup;
}
void GameApplicationStartupServices::InitializeModuleRecords() { //004360bc module slices
    constructModule(bindings.once, 0x21, 100, 0x009c1160, exits);
    foundation::ConstructMaskedModule(bindings.scene.record, 0x1021, 100);
    bindings.scene.record.virtualTable = 0x009c117c;
    state.sceneRestartWord = 0;
    exits.add(exits.context, &releaseModule, &bindings.scene.record);
    constructModule(bindings.particles, 0x21, 100, 0x009c11c4, exits);
    constructModule(bindings.createCars, 0x1020, 100, 0x009c11e0, exits);
    constructModule(bindings.latest, 0x1020, 9, 0x009c11fc, exits);
    //The intervening game console processor is composed by its console owner.
    constructModule(bindings.racers, 0x21, 100, 0x009c122c, exits);
    constructModule(bindings.audio, 2, 100, 0x009c1248, exits);
}
void GameApplicationStartupServices::InitializeUids() { //004360bc two UID slices
    constructUid(state.mainMenuInitialization, "MainMenuInitUID", mainMenuUidMethods);
    exits.add(exits.context, &releaseUid, &state.mainMenuInitialization);
    constructUid(state.gameInitialization, "GameInitUID", gameUidMethods);
    exits.add(exits.context, &releaseUid, &state.gameInitialization);
}

void GameApplicationStartupServices::StartupWindow(void* instance, void*,
    std::int32_t showCommand, std::uint8_t inputMode) { //004382d8
    LrcLog("[STARTUP_WINDOW] 1. PublishApplicationWindows\n");
    input::PublishApplicationWindows(inputSources, directInput, deviceWindow,
        nullptr, nullptr, reinterpret_cast<std::uintptr_t>(instance));
    LrcLog("[STARTUP_WINDOW] 2. inputModules.Register\n");
    inputModules.Register(state.windowConfiguration, "GameIcon", "DagorWClass", "Loading...", showCommand, inputMode);
    LrcLog("[STARTUP_WINDOW] 3. RegisterLanguageModule\n");
    engine.RegisterLanguageModule();
    LrcLog("[STARTUP_WINDOW] 4. RegisterFontModule\n");
    engine.RegisterFontModule();
    LrcLog("[STARTUP_WINDOW] 5. RegisterDebugRenderer\n");
    engine.RegisterDebugRenderer();
    LrcLog("[STARTUP_WINDOW] 6. LoadShaderLibrary\n");
    engine.LoadShaderLibrary("shaders/shaders.sh", 0, 0xff, 0);
    LrcLog("[STARTUP_WINDOW] 7. modules.Register(racers)\n");
    modules.Register(&bindings.racers); //00435f5c
    LrcLog("[STARTUP_WINDOW] 8. application.Initialize()\n");
    try {
        application.Initialize();
        LrcLog("[STARTUP_WINDOW] 9. Done StartupWindow\n");
    } catch (const std::exception& e) {
        LrcLog("[STARTUP_WINDOW FATAL] application.Initialize() caught std::exception: %s\n", e.what());
        throw;
    } catch (...) {
        LrcLog("[STARTUP_WINDOW FATAL] application.Initialize() caught non-std::exception\n");
        throw;
    }
}
void GameApplicationStartupServices::RegisterModules() { //00435f88
    {
        foundation::IniReader reader;
        reader.LoadFileAndSelect("resources/localization.cfg", "localization", files);
        localization.Load(reader, foundation);
    }
    input::SetCurrentWindowText(inputSources, localization.Lookup("window_title"), windowText);
    modules.Register(&bindings.audio);
    engine.InitializeLuaLibrary();
    engine.RegisterSceneActivation();
    engine.RegisterSceneTiming();
    engine.RegisterVisibilityOwner();
    engine.RegisterParticleSystem();
    modules.Register(&bindings.once);
    modules.Register(&bindings.particles);
    modules.Register(&bindings.scene);
    modules.Register(&bindings.createCars);
    if (state.newGui) { engine.RegisterFlyScene(); gui.InitializeMenuOwner(); }
    modules.Register(&bindings.latest);
    auto& registry = GameInitializationServices::Required().Get();
    registry.Register(&state.mainMenuInitialization, 0);
    registry.Register(&state.gameInitialization, 0);
    engine.RegisterGameConsole();
    gui.InitializeMinimap();
    engine.PublishGuiCallback(state.guiCallback);
    //004111a0 preferences, 004cf330 palette, vinyl registry and career run in the original order around the
    //resource factories; MenuGame keeps the shared guard so a later InitializeGlobals() cannot repeat them.
    engine.RegisterGameResourceFactories(); //00436f50, mandatory existing factory owners
    GameProcessMenuGame::Required().InitializeGlobals(); //004111a0 prefs, 004cf330 palette, vinyls, career
}
void GameApplicationStartupServices::InitializeMainMenuUid() { //00437450
    foundation::IniReader settings;
    LoadSettingsSection(settings, files, "general");
    lrc_score_host::assignString(&state.sceneName, ReadSceneName(settings));
    ResolveNativeSceneConfiguration(track_storage::Text(state.sceneName), &state.sceneConfiguration, 0);
    foundation::IniReader scene;
    scene.LoadFileAndSelect(track_storage::Text(state.sceneConfiguration), nullptr, files);
    InitializeGameMode();
    ReloadNativeTrackCatalog(NativeTrackCatalog());
    auto* mode = GameModeServices::Required().state.mode;
    if (mode->methods->startup(mode) != 1) NativeSavedProfileOwner().Reload("resources/Saves/");
    settings.SelectSection("game"); //0043759f: literal009bc6f4="game"
    const auto enabled = static_cast<std::uint8_t>(settings.GetBool("demo_mode", false));
    SetGameInputEnabled(enabled);
}
void __fastcall SetGameInputEnabled(std::uint8_t enabled) { //00516b00,literal byte comparison/store
    auto& state = GameApplicationStartupServices::Required().state;
    if (state.inputEnabled != enabled) state.inputEnabled = enabled;
}
std::int32_t NativeSavedProfiles::FindFilename(const char* filename) const { //00502224
    if (!filename || !*filename) return -1;
    auto& allocator = GameSavedProfileServices::Required().foundation.StringBackend();
    for (std::int32_t index = 0; index < records.count; ++index)
        if (foundation::EqualNormalizedFileNames(track_storage::Text(records.entries[index]->filename),
            filename, allocator, {nullptr, &foundation::CompareNamesInCLocale})) return index;
    return -1;
}
void GameApplicationStartupServices::InitializeGameUid() { //004373f0
    NativeSavedProfileOwner().SetEnabled(0);
    auto* mode = GameModeServices::Required().state.mode;
    if (mode->methods->startup(mode) == 1 || PlaybackSceneActive()) return;
    auto& profiles = NativeSavedProfileOwner();
    profiles.Select(profiles.FindFilename(track_storage::Text(NativeSavedSession().last)));
}
}
