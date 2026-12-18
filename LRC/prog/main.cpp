#include "net/GameNetworkSocket.h"
#include "main.h"
#include "game/GamePlayerCar.h"
#include "game/GamePlayer.h"
#include "game/GamePlayerInput.h"
#include "game/ScoreReplayServices.h"
#include "game/GameGarageVisualServices.h"
#include "integration/GameInputShortcuts.h"
#include "integration/GameGuiLua.h"
#include "gui/GameMenuGuiServices.h"
#include "ScriptSys/ScriptRuntime.h"
#include "integration/GameApplicationStartup.h"
#include "integration/GameProcessFoundation.h"
#include "integration/GameNativeNoise.h"
#include "integration/GameProcessPhysicalSceneActivation.h"
#include "integration/GameLiftedResources.h"
#include "integration/GameLiftedTraffic.h"
#include "integration/GameProcessInput.h"
#include "integration/GameProcessHardwareInput.h"
#include "integration/GameProcessVideo.h"
#include "integration/GameApplicationFrame.h"
#include "integration/GameSplashPainter.h"
#include "integration/GameProcessMovies.h"
#include "integration/GameProcessGui.h"
#include "integration/GameGuiConsole.h"
#include "integration/GameConsoleBuiltins.h"
#include "integration/GameApplicationConsoleHost.h"
#include "integration/GameProcessMenuGame.h"
#include "integration/GameProcessStartupProgress.h"
#include "integration/GameProcessResourceFiles.h"
#include "integration/GameProcessScenePreparation.h"
#include "integration/GameProcessPaletteResources.h"
#include "integration/GameProcessTunerResources.h"
#include "integration/GameProcessCarDataResources.h"
#include "integration/GameProcessCarComponentResources.h"
#include "integration/GameProcessVehicleFactory.h"
#include "integration/GameProcessCarPlayers.h"
#include "integration/GameProcessCarNetwork.h"
#include "integration/GameProcessPhysics.h"
#include "integration/GameProcessPhysicsSceneContinuation.h"
#include "integration/GameProcessPortalVisibility.h"
#include "integration/GameProcessShaderLibrary.h"
#include "integration/GameProcessActorEngine.h"
#include "integration/GameProcessPhysicalObjects.h"
#include "integration/GameProcessPhysicalControls.h"
#include "integration/GameProcessCameraGate.h"
#include "integration/GameProcessEditorEnvironment.h"
#include "integration/GameEditorEnvironmentRuntime.h"
#include "integration/GameAmbientVideoMaterials.h"
#include "integration/GameDynamicActors.h"
#include "game/GameDemoPlayback.h"
#include "net/GameNetworkDiscovery.h"
#include "net/GameNetworkGameThread.h"
#include "net/GameNetworkProcessor.h"
#include "integration/GameEditorEnvironmentCameraBodies.h"
#include "integration/GameProcessPhysicalSceneCallbacks.h"
#include "integration/GameProcessPhysicalSceneInput.h"
#include "integration/GameSceneTiming.h"
#include "integration/GameAudioScene.h"
#include "integration/GameProcessPhysicalSceneEnvironmentReads.h"
#include "integration/GameProcessPhysicalConsole.h"
#include "integration/GameProcessShaderMaterials.h"
#include "integration/GameProcessCarModelResources.h"
#include "integration/GameProcessCarModelVisual.h"
#include "integration/GameProcessTextureResources.h"
#include "integration/GameProcessLegacyMaterialTextures.h"
#include "integration/GameNativeShaderBuffer.h"
#include "integration/GameProcessPaintResources.h"
#include "integration/GameProcessDynModelResources.h"
#include "integration/GameProcessSimplePhysicalResources.h"
#include "integration/GameProcessCarPhysicalResources.h"
#include "integration/GameProcessCarModelBackend.h"
#include "integration/GameProcessModelSceneRenderer.h"
#include "integration/GameProcessVehicleDamageMaterials.h"
#include "integration/GameProcessVehicleLighting.h"
#include "integration/GameProcessCarPhysicalPreparation.h"
#include "integration/GameProcessWheelEffects.h"
#include "integration/GameProcessWheelEffectsGpu.h"
#include "integration/GameProcessCitySceneData.h"
#include "integration/GameProcessAsyncFiles.h"
#include "integration/GameProcessCityTextures.h"
#include "integration/GameProcessRoadGeometry.h"
#include "integration/GameProcessReplayLua.h"
#include "integration/GameProcessFactoryCarPreparation.h"
#include "integration/GameProcessFactoryCarHelpers.h"
#include "integration/GameProcessFactoryCarAttachedHelpers.h"
#include "integration/GameProcessFactoryCarVisual.h"
#include "integration/GameProcessFactoryCarEvents.h"
#include "integration/GameProcessFactoryCarGeometry.h"
#include "integration/GameProcessFactoryCarPostGeometry.h"
#include "integration/GameProcessScreenLog.h"
#include "integration/GameProcessCubemap.h"
#include "integration/GameProcessCityShaderScene.h"
#include "integration/GameProcessCityDecals.h"
#include "integration/GameProcessCitySceneConstruction.h"
#include "integration/GameProcessCitySceneRendering.h"
#include "integration/GameProcessCityScenePasses.h"
#include "integration/GameProcessCityScenes.h"
#include "integration/GameProcessApplicationWorldEngine.h"
#include "integration/GameProcessApplicationSceneEngine.h"
#include "integration/GameProcessSceneLoadingEngine.h"
#include "integration/GameProcessHostMath.h"
#include "postfx.h"
#include "game/GameGaussianServices.h"
#include "game/GameHdrWaterServices.h"
#include "gui/GameCarViewer.h"
#include "SparkTrails.h"
#include "reftex.h"
#include "projector.h"
#include "game/GameParticles.h"
#include "game/GameCarDynamics.h"
#include "integration/GameState.h"
#include "integration/GameStartupProgress.h"
#include "integration/GameApplicationModules.h"
#include "game/GameModeRoutines.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "game/GameVehicleWheelEffects.h"
#include "integration/GameFlyScene.h"
#include "integration/GameHudState.h"
#include "core/ConsoleControls.h"
#include "game/ScoreContactEvents.h"
#include "game/GamePlayerActors.h"
#include "game/GameAIStrategy.h"
#include "game/GameAIRoadMarkup.h"
#include "game/GameAIPlayer.h"
#include "core/CommandDispatcher.h"
#include "game/ScoreGameplayContext.h"
#include "game/ScoreVehicleResetServices.h"
#include "game/ScoreParameters.h"
#include "game/TrackInfo.h"
#include "gui/GameMenuController.h"
#include "gui/GameNewGamePreview.h"
#include "integration/GameSceneFlareServices.h"
#include "integration/GameProcessSceneMaterialCache.h"
#include "integration/GameProcessCityVertexFactory.h"
#include "integration/GameProcessSceneController.h"
#include "integration/GameProcessStreamingEnvironmentData.h"
#include "integration/GameProcessStreamingEnvironment.h"
#include "integration/GameProcessCitySceneLoader.h"
#include "integration/GameProcessBinaryDumpData.h"
#include "integration/GameProcessBinaryDumpResources.h"
#include "integration/GameProcessCityLightmapBinding.h"
#include "integration/GameProcessCityShadowRenderer.h"
#include "integration/GameSceneShadowServices.h"
#include "integration/GameProcessEnvironmentSceneData.h"
#include "integration/GameProcessCityShadowTree.h"
#include "integration/GameProcessVehicleEffectPrototypes.h"
#include "integration/GameProcessVehicleEffectClasses.h"
#include "integration/GameProcessVehicleEffectCurves.h"
#include "integration/GameProcessVehicleEffectProperties.h"
#include "integration/GameProcessVehicleEffectPBlocks.h"
#include "integration/GameProcessVehicleEffectParticleMaterial.h"
#include "integration/GameProcessVehicleEffectParticleRenderer.h"
#include "integration/GameProcessVehicleEffectParticles.h"
#include "integration/GameProcessVehicleEffectComposition.h"
#include "game/GameVehicleEngineSounds.h"
#include "integration/GameModeEnterGame.h"
#include "integration/GameRaceComposition.h"
#include "integration/GameReplaySceneTable.h"
#include "integration/GameShopLua.h"
#include "integration/GameLazyConfiguration.h"
#include "game/GameVehicleEffectServices.h"
#include "lifted/Lifted_race.h"
#include "integration/GameRaceRenderState.h"
#include "integration/GameJoystickProfiles.h"
#include "integration/GameJoystickSetup.h"
#include "integration/GameRadioProfiles.h"
#include "game/PlayerTab.h"
#include "game/GameCareer.h"
#include "integration/GameDataBlockFiles.h"
#include "integration/GameCarPlayerLuaNotifications.h"
#include "game/GameTrackStorage.h"
#include "UserPrefs.h"
#include "integration/GameApplicationProcess.h"
#include "integration/GameDebugDrawing.h"
#include "integration/GameRenderCache.h"
#include "integration/GameRenderBatch.h"
#include "Shaders/ShaderMeshDeclarations.h"
#include "memory/MemoryManagers.h"
#include "integration/LrcLog.h"
#include <cstdio>
#include <cstdlib>
#include <cfloat>
#include <cstring>
#include <exception>
#include <stdexcept>
#include <string>
#include <d3d9.h>

namespace lrc::game {
namespace {
GameProcessStartupProgress* startupProgress = nullptr;
GameProcessFoundation* processFoundationOwner = nullptr;
resources::GameResources* processResources = nullptr;
bool processExitInProgress = false;
GameProcessScenePreparation* scenePreparation = nullptr;
GameSceneEffectResources* sceneEffects = nullptr;
GameProcessPaletteResources* paletteResources = nullptr;
GameProcessTunerResources* tunerResources = nullptr;
GameProcessCarDataResources* carDataResources = nullptr;
GameProcessCarComponentResources* carComponentResources = nullptr;
GameProcessVehicleFactory* vehicleFactory = nullptr;
GameProcessCarPlayers* carPlayers = nullptr;
GameProcessCarNetwork* carNetwork = nullptr;
GameProcessPhysics* physicsProcess = nullptr;
GameProcessPortalVisibility* portalVisibility = nullptr;
GameProcessShaderLibrary* shaderLibrary = nullptr;
GameProcessActorEngine* actorEngine = nullptr;
GameProcessPhysicalObjects* physicalObjects = nullptr;
GameProcessPhysicalControls* physicalControls = nullptr;
GameProcessCameraGate* cameraGate = nullptr;
GameProcessEditorEnvironment* editorEnvironment = nullptr;
GameFlySceneServices* flyScene = nullptr;
GameProcessPhysicalSceneCallbacks* physicalSceneCallbacks = nullptr;
GameProcessPhysicalSceneInput* physicalSceneInput = nullptr;
GameProcessHardwareInput* hardwareInput = nullptr;
GameProcessPhysicalSceneEnvironmentReads* physicalSceneEnvironmentReads = nullptr;
GameProcessPhysicalConsole* physicalConsole = nullptr;
GameProcessShaderMaterials* shaderMaterials = nullptr;
GameProcessCarModelResources* carModelResources = nullptr;
GameProcessCarModelVisual* carModelVisual = nullptr;
GameProcessTextureResources* textureResources = nullptr;
GameProcessLegacyMaterialTextures* legacyMaterialTextures = nullptr;
GameNativeShaderBufferServices* nativeShaderBufferServices = nullptr;
GameProcessPaintResources* paintResources = nullptr;
GameProcessModelSceneRenderer* modelSceneRenderer = nullptr;
GameProcessCarModelBackend* carModelBackend = nullptr;
GameProcessDynModelResources* dynModelResources = nullptr;
GameProcessSimplePhysicalResources* simplePhysicalResources = nullptr;
GameProcessCarPhysicalResources* carPhysicalResources = nullptr;
GameProcessVehicleDamageMaterials* vehicleDamageMaterials = nullptr;
GameProcessVehicleLighting* vehicleLighting = nullptr;
GameProcessCarPhysicalPreparation* carPhysicalPreparation = nullptr;
GameProcessWheelEffects* wheelEffects = nullptr;
GameProcessWheelEffectsGpu* wheelEffectsGpu = nullptr;
GameProcessCitySceneData* citySceneData = nullptr;
GameProcessAsyncFiles* asyncFiles = nullptr;
GameProcessCityTextures* cityTextures = nullptr;
GameProcessRoadGeometry* roadGeometry = nullptr;
GameProcessReplayLua* replayLua = nullptr;
GameProcessFactoryCarPreparation* factoryCarPreparation = nullptr;
GameProcessFactoryCarHelpers* factoryCarHelpers = nullptr;
GameProcessFactoryCarAttachedHelpers* factoryCarAttachedHelpers = nullptr;
GameProcessFactoryCarVisual* factoryCarVisual = nullptr;
GameProcessFactoryCarEvents* factoryCarEvents = nullptr;
GameProcessFactoryCarGeometry* factoryCarGeometry = nullptr;
GameProcessFactoryCarPostGeometry* factoryCarPostGeometry = nullptr;
GameVehicleFlareServices* vehicleFlareServices = nullptr;
GameProcessScreenLog* screenLog = nullptr;
GameProcessCubemap* cubemap = nullptr;
GameProcessCityShaderScene* cityShaderScene = nullptr;
GameProcessCityDecals* cityDecals = nullptr;
GameProcessCitySceneConstruction* citySceneConstruction = nullptr;
GameProcessCitySceneRendering* citySceneRendering = nullptr;
GameProcessCityScenePasses* cityScenePasses = nullptr;
GameProcessCityScenes* cityScenes = nullptr;
GameProcessApplicationWorldEngine* applicationWorldEngine = nullptr;
GameApplicationWorldServices* applicationWorldServices = nullptr;
GameProcessApplicationSceneEngine* applicationSceneEngine = nullptr;
GameProcessSceneMaterialCache* sceneMaterialCache = nullptr;
GameProcessCityVertexFactory* cityFilenameVertexFactory = nullptr;
GameProcessCityVertexFactory* cityBinaryVertexFactory = nullptr;
GameProcessSceneController* sceneController = nullptr;
GameProcessStreamingEnvironmentData* streamingEnvironmentData = nullptr;
GameProcessStreamingEnvironment* streamingEnvironment = nullptr;
GameProcessCitySceneLoader* citySceneLoader = nullptr;
GameProcessCityShadowRenderer* cityShadowRenderer = nullptr;
GameSceneShadowServices* sceneShadows = nullptr;
GameVehiclePhysicalRuntime* vehiclePhysical = nullptr;
GameProcessCityShadowTree* cityShadowTree = nullptr;
GameProcessEnvironmentSceneData* environmentSceneData = nullptr;
GameProcessVehicleEffectPrototypes* vehicleEffectPrototypes = nullptr;
GameProcessVehicleEffectClasses* vehicleEffectClasses = nullptr;
GameProcessVehicleEffectCurves* vehicleEffectCurves = nullptr;
GameProcessVehicleEffectProperties* vehicleEffectProperties = nullptr;
GameProcessVehicleEffectPBlocks* vehicleEffectPBlocks = nullptr;
GameProcessVehicleEffectParticleMaterial* vehicleEffectParticleMaterial = nullptr;
GameProcessVehicleEffectParticleRenderer* vehicleEffectParticleRenderer = nullptr;
GameProcessVehicleEffectParticles* vehicleEffectParticles = nullptr;
GameProcessVehicleEffectComposition* vehicleEffectComposition = nullptr;
GameProcessBinaryDumpData* binaryDumpData = nullptr;
GameProcessBinaryDumpResources* binaryDumpResources = nullptr;
GameVehicleEngineSounds* vehicleEngineSounds = nullptr;
GameRenderBatchServices* renderBatch = nullptr;
dagor_native::shaders::ShaderMeshDeclarationRuntime* meshDeclarations = nullptr;
GameProcessResourceFiles* resourceFiles = nullptr;
namespace dx = dagor_native::dx9;
void __fastcall BeforePresentationReset(dx::DeviceResetClient*, void*) {
    // Original reset client 009C1110 / BeforeReset 0042E620. In particular,
    // 00659584 releases water's D3D query before the device is reset.
    lrc::game::resetRaceResources();
    ReloadGameParticlesConfiguration();
    if (auto* water = GamePostFXServices::Required().state.water) EndGameWater(water);
    GameProcessGui::Required().BeforeReset();
    GameProcessMovies::Required().BeforeReset();
    StartupSplashPainter().BeforeReset();
}
void __fastcall AfterPresentationReset(dx::DeviceResetClient*, void*) {
    // Original AfterReset 00437678 rebuilds PostFX and its water owner,
    // including the pending-query state, then restores native GUI textures.
    ResetGamePostFX();
    lrc::game::RefreshGamePauseFrame();
    StartupSplashPainter().AfterReset();
    GameProcessMovies::Required().AfterReset();
    GameProcessGui::Required().AfterReset();
}
const dx::DeviceResetClientMethods presentationResetMethods{
    reinterpret_cast<decltype(dx::DeviceResetClientMethods::BeforeReset)>(&BeforePresentationReset),
    reinterpret_cast<decltype(dx::DeviceResetClientMethods::AfterReset)>(&AfterPresentationReset)};

void RegisterMenuStartup(GameApplicationStartupServices& service) {
    // The real 00435f88 registration sequence (audio, once, particles, scene, create_cars, fly scene/editor
    // painter, latest, console, minimap, resource factories, globals). The earlier menu-only subset left the
    // frame without its 3D painter and render modules.
    service.RegisterModules();
    LrcLog("[STARTUP] Registered the full original module set\n");
}

const char* describe(const LuaException& exception) {
    const char* message = nullptr;
    if (exception.status == LUA_ERRRUN || exception.status == LUA_ERRSYNTAX)
        message = lua_tostring(exception.state, -1);
    return dagor::script::errorDescription(exception.status, message); //0061bbf0
}
}

[[noreturn]] void FinishReturnedLrcApplication(std::int32_t code) {
    processExitInProgress = true;
    // Native exit registrations borrow the process owners. Drain them while
    // those owners are alive, before a returned WinMain would destroy its
    // function-local statics in the opposite order.
    if (processFoundationOwner) {
        LrcLog("[SHUTDOWN] Begin native module cleanup\n");
        try { processFoundationOwner->ShutdownCore(); }
        catch (const std::exception& error) {
            LrcLog("[SHUTDOWN] Module cleanup failed: %s\n", error.what());
            if (code==0) code=-1;
        } catch (...) { LrcLog("[SHUTDOWN] Module cleanup failed with an unknown exception\n"); if (code==0) code=-1; }
        LrcLog("[SHUTDOWN] Begin native process exits\n");
        try { processFoundationOwner->RunProcessExits(); }
        catch (const std::exception& error) {
            LrcLog("[SHUTDOWN] Native exit cleanup failed: %s\n", error.what());
            if (code==0) code=-1;
        } catch (...) { LrcLog("[SHUTDOWN] Native exit cleanup failed with an unknown exception\n"); if (code==0) code=-1; }
    }
    LrcLog("[SHUTDOWN] Process exit code=%d\n",code);
    // Exit registrations can release global allocators. Their former C++
    // owners must not run destructors after this native process teardown.
    ::ExitProcess(static_cast<UINT>(code));
}

void __fastcall RunNativeLrcApplication(void* instance, void* previousInstance,
    const char* commandLine, std::int32_t showCommand, std::uint8_t inputMode) { //004380f8
    LrcLog("[APP] Entering RunNativeLrcApplication\n");
    auto& service = GameApplicationStartupServices::Required();
    auto& state = service.state;
    // Input workers allocate on the shared engine heap while StartupWindow
    // initializes video. Keep the existing locks until the workers exit.
    GameFoundationBridge::Required().RequireMemorySynchronization();
    const auto started = foundation::ReadEngineMilliseconds(service.clock);
    const char* hotkeys = "hotkey.blk"; //009c37d0
    for (std::int32_t index = 1; index < state.argumentCount; ++index) {
        const char* argument = state.arguments[index];
        if (*argument == '-' || *argument == '/') ++argument;
        if (_stricmp(argument, "newgui") == 0) state.newGui = 1;
        else if (_stricmp(argument, "oldgui") == 0) state.newGui = 0;
        // The native parser accepts the six-character prefix, then consumes
        // the next argv entry. It does not require an exact "hotkey" token.
        if (_strnicmp(argument, "hotkey", 6) == 0 && index < state.argumentCount - 1)
            hotkeys = state.arguments[++index];
    }
    service.engine.BeginSplash("resources/tex/splash/main");
    LrcLog("[APP] Calling StartupWindow...\n");
    service.StartupWindow(instance, previousInstance, showCommand, inputMode);
    LrcLog("[APP] StartupWindow completed successfully!\n");
    //The World (controller storage, registry, ground; original 004360bc) is built before any
    //module runs. It validates the loaded shader library, so it follows StartupWindow.
    if (applicationWorldEngine && applicationWorldServices) {
        applicationWorldEngine->InitializeWorld(*applicationWorldServices);
        LrcLog("[WORLD] Application World storage initialized\n");
    }

    // WM_ACTIVATE during ShowWindow is intentionally ignored by the native
    // application while modules initialize. Publish the actual foreground
    // state after that guard has cleared, before loading and intro playback.
    // Waiting until EnterMainMenu returns leaves DirectInput asleep until the
    // next activation message (for example, minimize and restore).
    auto& frame = GameApplicationFrameServices::Required();
    service.window.active = frame.input.WindowInputAllowed() ? 1 : 0;
    GameProcessVideo::Required().Window().flag92D184 = service.window.active;
    frame.input.PumpAcquisitions(service.window.active != 0);
    LrcLog("[INPUT_STARTUP] foreground=%u initializing=%u HWND=%p\n",
        static_cast<unsigned>(service.window.active),
        static_cast<unsigned>(service.window.initializing),
        input::CurrentGuiInputWindow(frame.input.Windows()));

    auto& progress = *startupProgress;
    progress.Begin("resources/game/menu_startup", state.newGui ? 5 : 3);
    progress.Point("window and DirectX device");

    if (state.newGui) {
        LrcLog("[APP] Initializing fonts and hotkeys...\n");
        service.gui.InitializeFonts("resources/gui/fonts/fonts.blk");
        progress.Point("original fonts and GUI classes");
        foundation::DataBlock configuration;
        LoadGameDataBlockFile(configuration, hotkeys); //00682000/00685d6c, same VFS/parser owner
        LoadGameInputShortcuts(configuration);
        service.gui.InitializeGuiHotkeys(hotkeys);
        progress.Point("keyboard, mouse and original hotkeys");
    }
    LrcLog("[APP] Initializing process globals...\n");
    service.engine.InitializeProcessGameGlobals();
    progress.Point("game and menu service storage");
    LrcLog("[APP] Calling RegisterModules...\n");
    RegisterMenuStartup(service);
    progress.Point("original GRP resource catalog and garage paint palettes");
    //The host phases end here: the scene module (InitializeScene 0042f328) starts the original
    //200-point loading progress itself, and create_cars (00431548) finishes it after the mode
    //initializes. Materials, sounds and ground belong to the once module / process initializer.
    progress.Finish();
    scenePreparation->Initialize();
    LrcLog("[APP] Initializing registered modules...\n");
    service.modules.Initialize(0x7fffffff, service.clock, service.time, service.lifecycle);
    GameInitializationServices::Required().Get().RunPending();
    //00438240..57: install the original console after all startup modules.
    if(state.newGui)service.gui.InstallConsole(service.gui.ConsoleOwner(),"GUI/console.gui");
    // create_cars (00431548) initialized the mode and finished the progress; latest_restart (00431568) opened
    // the menu or entered the replay/startup vehicle scene, exactly as the original module sequence does.
    LrcLog("[APP] Native module startup completed\n");
    if(hardwareInput)LrcLog("[JOYSTICK] Native registry=%p devices=%d\n",
        hardwareInput->RegistryCell(),hardwareInput->DeviceCount());
    // The intervening00453994 is an actual RET body.
    const auto elapsed = foundation::ReadEngineMilliseconds(service.clock) - started;
    console::PrintConsole(service.console, service.consoleFormatting,
        "\nTotal startup time: %d ms", elapsed);
    GameConsoleBuiltins::Required().Initialize(); //00438314→0067e0a4, genuine builtins/history
    foundation::ResetEngineTime(service.time, service.clock);
    service.window.active = GameApplicationFrameServices::Required().input.WindowInputAllowed() ? 1 : 0;
    GameProcessVideo::Required().Window().flag92D184 = service.window.active;
    LrcLog("[APP] Entering main game loop (window.active=%u)!\n", (unsigned)service.window.active);
    for (;;) {
        try {
            service.engine.WorkCycle();
            // A missing race owner is a reconstruction boundary, rather than
            // a script fault. Report it after Lua has returned normally so
            // the original error screen does not destroy the working menu.
            char raceFailure[512] = {};
            if (ConsumeNativeRaceEntryFailure(raceFailure, sizeof(raceFailure))) {
                LrcLog("[RACE_ENTRY_UNAVAILABLE] %s\n", raceFailure);
                ::MessageBoxW(static_cast<HWND>(input::CurrentGuiInputWindow(service.inputSources)),
                    L"Запуск гонки ещё восстанавливается.\nМеню осталось открытым.",
                    L"LRC", MB_ICONINFORMATION | MB_OK);
                foundation::ResetEngineTime(service.time, service.clock);
            }
            if (!service.window.active) {
                ::MsgWaitForMultipleObjectsEx(0, nullptr, 10, QS_ALLINPUT, MWMO_ALERTABLE);
                foundation::ResetEngineTime(service.time, service.clock);
            }
        } catch (const LuaException& exception) { //4382a0..4382bc, loop-only FH3 catch
            const char* desc = describe(exception);
            LrcLog("[LUA EXCEPTION in game loop] %s\n", desc ? desc : "unknown");
            try {
                ReportGameMenuScriptError(&exception);
            } catch (const std::exception& e) {
                LrcLog("[GUI ShowScriptError failed] %s\n", e.what());
            }
        }
    }
}

class MonolithEngineServices final : public GameApplicationEngineServices {
public:
    std::int32_t BootstrapProcess(void* instance, void* previousInstance,
        char* commandLine, std::int32_t showCommand, NativeLrcApplicationEntry entry) override {
        LrcLog("[BOOTSTRAP] BootstrapProcess invoked. Entering application...\n");
        if (entry) {
            entry(instance, previousInstance, commandLine, showCommand, 0);
        }
        return 0;
    }

    void BeginSplash(const char* name) override {
        StartupSplashPainter().Begin(name);
    }

    void RegisterLanguageModule() override {
        LrcLog("[ENGINE] RegisterLanguageModule\n");
    }

    void RegisterFontModule() override {
        LrcLog("[ENGINE] RegisterFontModule\n");
    }

    void RegisterDebugRenderer() override {
        LrcLog("[ENGINE] RegisterDebugRenderer\n");
    }

    void LoadShaderLibrary(const char* name, std::uint8_t model,
        std::uint32_t maxModel, std::uint32_t flags) override {
        if(!shaderLibrary) throw std::logic_error("Original shader library owner is not composed");
        shaderLibrary->Configure(name,model,maxModel,flags,GameProcessVideo::Required().Driver().current);
    }

    void InitializeProcessGameGlobals() override {
        GameProcessMenuGame::Required().InitializeStorage();
    }

    void InitializeLuaLibrary() override {
        LrcLog("[ENGINE] InitializeLuaLibrary\n");
        //RegisterModules has just registered audio, and has not registered
        //the scene yet. Equal priorities retain registration order; shutdown
        //runs backwards. Thus scene -> host owners -> audio -> video/window.
        //The host callback owns much more than the original priority10 main.
        auto& modules=GameApplicationStartupServices::Required().modules;
        for (std::int32_t i=0;i<modules.Storage().count;++i) {
            auto* module=modules.At(i);
            if (std::strcmp(module->name(*module),"main")!=0) continue;
            module->record.priority=100;
            modules.Register(module);
            LrcLog("[SHUTDOWN_ORDER] Scene -> host main -> audio -> video/window\n");
            break;
        }
    }

    void RegisterSceneActivation() override {
        LrcLog("[ENGINE] RegisterSceneActivation\n");
    }

    void RegisterSceneTiming() override {
        LrcLog("[ENGINE] RegisterSceneTiming\n");
        if (!processFoundationOwner) throw std::logic_error("Scene timing requires the process module registry");
        RegisterGameSceneTiming(*processFoundationOwner);
    }

    void RegisterVisibilityOwner() override {
        LrcLog("[ENGINE] RegisterVisibilityOwner\n");
    }

    void RegisterParticleSystem() override {
        LrcLog("[ENGINE] RegisterParticleSystem\n");
        GameProcessVehicleEffectComposition::Required().RegisterTypes();
    }

    void RegisterFlyScene() override {
        LrcLog("[ENGINE] RegisterFlyScene\n");
        if (!flyScene) throw std::logic_error("FlyScene services are not composed");
        flyScene->RegisterModule(); //006d2444
    }

    void PublishGuiCallback(void* ptr) override {
        LrcLog("[ENGINE] PublishGuiCallback: %p\n", ptr);
    }

    void RegisterGameConsole() override {
        LrcLog("[ENGINE] RegisterGameConsole\n");
    }

    void RegisterGameResourceFactories() override {
        if (!paletteResources || !tunerResources || !carDataResources || !carComponentResources || !resourceFiles ||
            !textureResources || !paintResources || !modelSceneRenderer || !carModelBackend ||
            !carModelResources || !dynModelResources || !simplePhysicalResources || !carPhysicalResources)
            throw std::logic_error("The native resource file, palette, tuner and car data owners are not composed");
        paletteResources->Register();
        tunerResources->Register();
        carDataResources->Register();
        carComponentResources->Register();
        paintResources->Register();
        textureResources->Register();
        if(!legacyMaterialTextures)
            throw std::logic_error("The original managed file texture factory is not composed");
        GameProcessMovies::Required().SetTextureFactories(
            &legacyMaterialTextures->ManagedFileFactory(),&textureResources->PlaceholderFactory());
        modelSceneRenderer->Activate();
        carModelBackend->Activate();
        actorEngine->RegisterSceneResourceFactories(*carModelVisual,*textureResources);
        carModelResources->Register();
        dynModelResources->Register();
        simplePhysicalResources->BindVisualOwner(dynModelResources->VisualBindings());
        simplePhysicalResources->Register();
        carPhysicalResources->BindVisualOwner(carModelBackend->PhysicalVisualBindings());
        carPhysicalResources->Register();
        auto& resources = GameApplicationStartupServices::Required().resources;
        // Shared textures/component aliases live outside the selected car's
        // own GRP. This descriptor scan does not load a model or imply that
        // an unbound graphics/scene factory is ready to create resources.
        static bool catalogScanned = false;
        if (!catalogScanned) {
            resources.ScanDirectory(*resourceFiles,"resources/ResGroups",true);
            catalogScanned = true;
        }
        LrcLog("[RESOURCES] Original GRP catalog: packs=%u resources=%u; native Car/Wheel/DynModel, Car/Shassi/SimplePhys, texture/paint/tuner and component factories registered\n",
            static_cast<unsigned>(resources.Packs().size()),
            static_cast<unsigned>(resources.Records().size()));
    }

    void WorkCycle() override {
        GameApplicationFrameServices::Required().WorkCycle();
        GameProcessMenuGame::Required().UpdateAudio();
    }
};

class MonolithGuiServices final : public GameApplicationGuiServices {
public:
    void InitializeFonts(const char* path) override {
        GameProcessGui::Required().InitializeFonts(path);
    }

    void InitializeGuiHotkeys(const char* path) override {
        GameProcessGui::Required().InitializeHotkeys(path);
    }

    void InitializeMenuOwner() override {
        LrcLog("[GUI] InitializeMenuOwner\n");
    }

    // 00535a38 (named InitializeMinimap in the startup interface): registers the "shop_camera" module that owns the
    // garage CarViewer orbit camera (mask 0x15, priority 100); its initializer is CreateCarViewer (00534eec).
    void InitializeMinimap() override {
        auto& viewer = GameCarViewerServices::Required();
        static std::unique_ptr<foundation::InitializationModule> binding;
        auto*& record = reinterpret_cast<foundation::ModuleRecord*&>(viewer.state.staticWord); //cell 009325e4
        if (!record) {
            auto* memory = viewer.foundation.Manager2Allocator();
            record = static_cast<foundation::ModuleRecord*>(memory->methods->allocate(memory, 0x10));
            if (record) {
                foundation::ConstructMaskedModule(*record, 0x15, 100);
                record->virtualTable = 0x009d73b8u;
            }
        }
        if (record && !binding)
            binding = std::make_unique<foundation::InitializationModule>(foundation::InitializationModule{*record, nullptr,
                [](foundation::InitializationModule&) -> const char* { return "shop_camera"; }, //00534ee4
                [](foundation::InitializationModule&) { CreateCarViewer(); },                    //00534eec
                [](foundation::InitializationModule&) { DestroyCarViewer(); }});                 //005358f8
        if (!processFoundationOwner) throw std::logic_error("Module registry is not composed");
        processFoundationOwner->Modules().Register(binding.get());
    }

    void* ConsoleOwner() override {
        return GameGuiConsoleOwner();
    }

    void InstallConsole(void* owner, const char* path) override {
        InstallGameGuiConsole(reinterpret_cast<NativeGameConsoleDisplay*>(owner), path);
    }
};
}

int lrc_main(HINSTANCE instance, HINSTANCE previousInstance, LPSTR commandLine, int showCommand) {
    using namespace lrc;
    using namespace lrc::game;
    using namespace lrc::input;
    using namespace lrc::foundation;
    using namespace lrc::core;
    using namespace lrc::resources;
    using namespace lrc::console;

    LrcLog("========================================\n");
    LrcLog("[STARTUP] lrc_main entered. Instance: %p, CmdLine: %s\n", instance, commandLine ? commandLine : "");

    // 1. Process Foundation
    LrcLog("[LRC_MAIN 1] Creating processFoundation...\n");
    static GameProcessFoundation processFoundation;
    processFoundationOwner = &processFoundation;
    LrcLog("[LRC_MAIN 2] Calling processFoundation.Activate()...\n");
    processFoundation.Activate();
    LrcLog("[LRC_MAIN 3] Calling processFoundation.InitializeMemory()...\n");
    processFoundation.InitializeMemory();
    LrcLog("[LRC_MAIN 3b] Calling processFoundation.InitializeRuntimeTables()...\n");
    processFoundation.InitializeRuntimeTables();
    static GameNativeNoiseServices nativeNoise(processFoundation);
    nativeNoise.Activate();
    LrcLog("[LRC_MAIN 4] Creating engine and gui services...\n");

    // 2. Concrete Engine and GUI Services
    static MonolithEngineServices engineServices;
    static MonolithGuiServices guiServices;

    // 3. State storage
    // Publish the CRT arguments here because the monolithic engine bootstrap
    // invokes RunNativeLrcApplication directly.
    processFoundation.SavedArgumentCount() = processFoundation.ArgumentCount();
    processFoundation.SavedArguments() = const_cast<const char**>(processFoundation.Arguments());
    static std::uint8_t s_newGui = 1;
    static auto& s_inputEnabled = raceInputEnabled;
    s_inputEnabled=1;
    static NativeScoreString s_sceneName{};
    static NativeScoreString s_sceneConfig{};
    static NativeGameInitialization s_mainMenuInit{};
    static NativeGameInitialization s_gameInit{};
    static char s_guiCallback[64]{};
    static std::uint32_t s_sceneRestart = 0;

    NativeGameApplicationStartupState state{
        processFoundation.ArgumentCount(),
        processFoundation.Arguments(),
        s_newGui,
        "game.cfg",
        s_inputEnabled,
        s_sceneName,
        s_sceneConfig,
        s_mainMenuInit,
        s_gameInit,
        s_guiCallback,
        s_sceneRestart
    };

    // 4. Module records and bindings
    static foundation::ModuleRecord recRacers{}, recAudio{}, recOnce{}, recParticles{}, recScene{}, recCreateCars{}, recLatest{};

    auto pendingWorldModule = [](foundation::ModuleRecord& rec, const char* nameStr) {
        return foundation::InitializationModule{
            rec,
            (void*)nameStr,
            [](foundation::InitializationModule& m) -> const char* {
                return static_cast<const char*>(m.context);
            },
            [](foundation::InitializationModule& m) {
                throw std::logic_error(std::string("World module is not composed: ") + static_cast<const char*>(m.context));
            },
            [](foundation::InitializationModule& m) {
                throw std::logic_error(std::string("World module shutdown is not composed: ") + static_cast<const char*>(m.context));
            }
        };
    };

    static foundation::InitializationModule modRacers{
        recRacers, nullptr,
        [](foundation::InitializationModule&) { return "racers"; },
        [](foundation::InitializationModule&) { /* Original004350bc calls a literal RET. */ },
        [](foundation::InitializationModule&) {
            lrc_score_players::ClearPlayers();
            GamePlayerCarServices::Required().ClearModels();
        }};
    static foundation::InitializationModule modAudio{
        recAudio, nullptr,
        [](foundation::InitializationModule&) { return "fmod_sound"; },
        [](foundation::InitializationModule&) { GameProcessMenuGame::Required().InitializeAudio(); },
        [](foundation::InitializationModule&) { GameProcessMenuGame::Required().ShutdownAudio(); }};
    //Module callbacks below resolve the canonical GameApplicationModules owner (composed later in this function).
    static foundation::InitializationModule modOnce{
        recOnce, nullptr,
        [](foundation::InitializationModule&) { return "adrenalin_mod_once"; }, //0042f2ec
        [](foundation::InitializationModule&) { GameApplicationModules::Required().InitializeOnce(); }, //0042f2f4
        [](foundation::InitializationModule&) { GameApplicationModules::Required().ShutdownOnce(); }}; //0042f30c
    static foundation::InitializationModule modParticles{
        recParticles, nullptr,
        [](foundation::InitializationModule&) { return "particles@adrenalin_mod"; }, //00431538
        [](foundation::InitializationModule&) { InitializeEngineParticles(); }, //006c79e8
        [](foundation::InitializationModule&) { ReleaseEngineParticles(); }}; //006c79f0
    //Original module 0042f320/0042f328/0043137c. The services are composed later in
    //this function; the callbacks only resolve the canonical active owner.
    static foundation::InitializationModule modScene{
        recScene, nullptr,
        [](foundation::InitializationModule&) { return "adrenalin_mod"; },
        [](foundation::InitializationModule&) { GameApplicationSceneLoadingServices::Required().InitializeScene(); },
        [](foundation::InitializationModule&) { GameApplicationSceneLoadingServices::Required().ShutdownScene(); }};
    static foundation::InitializationModule modCreateCars{
        recCreateCars, nullptr,
        [](foundation::InitializationModule&) { return "create_cars"; }, //00431540
        [](foundation::InitializationModule&) { GameApplicationModules::Required().InitializeCreateCars(); }, //00431548
        [](foundation::InitializationModule&) {}}; //00453994 RET
    static foundation::InitializationModule modLatest{
        recLatest, nullptr,
        [](foundation::InitializationModule&) { return "latest_restart"; }, //00431560
        [](foundation::InitializationModule&) { GameApplicationModules::Required().InitializeLatest(); }, //00431568
        [](foundation::InitializationModule&) { GameApplicationModules::Required().ShutdownLatest(); }}; //004315d0

    GameApplicationModuleBindings bindings{
        modRacers, modAudio, modOnce, modParticles, modScene, modCreateCars, modLatest
    };

    // 5. GameResources
    LrcLog("[LRC_MAIN 5] Creating s_resources & s_localization...\n");
    static GameProcessResourceFiles s_resourceFiles(processFoundation.Files());
    static resources::GameResources s_resources(s_resourceFiles);
    processResources=&s_resources;
    resourceFiles = &s_resourceFiles;
    static GameProcessPaletteResources s_paletteResources(processFoundation, s_resources);
    paletteResources = &s_paletteResources;
    static GameProcessTunerResources s_tunerResources(processFoundation, s_resources);
    tunerResources = &s_tunerResources;
    static GameProcessCarDataResources s_carDataResources(processFoundation, s_resources);
    carDataResources = &s_carDataResources;
    static GameProcessCarComponentResources s_carComponentResources(processFoundation, s_resources, s_tunerResources);
    carComponentResources = &s_carComponentResources;

    // 6. Localization
    static NativeGameLocalizationTable* s_locTable = nullptr;
    static GameLocalizationBridge s_localization(s_locTable);

    // 7. Input
    LrcLog("[LRC_MAIN 6] Creating s_input...\n");
    static GameProcessInput s_input(processFoundation, GameProcessVideoWindowCallbacks());

    // 7b. Video runtime
    LrcLog("[LRC_MAIN 7] Creating s_video...\n");
    static dagor_native::shaders::ShaderStateRuntime s_shaderState{};
    static GameProcessVideo s_video(processFoundation, s_input, s_shaderState);
    LrcLog("[LRC_MAIN 8] Calling s_video.Activate()...\n");
    s_video.Activate();
    LrcLog("[LRC_MAIN 9] Calling s_video.InitializeClassStorage()...\n");
    s_video.InitializeClassStorage();

    static GameProcessMovies s_movies(processFoundation, s_input, s_video);
    s_movies.Activate();
    static GameProcessShaderLibrary s_shaderLibrary(processFoundation,s_movies.Textures(),s_shaderState);
    shaderLibrary=&s_shaderLibrary;
    static GameProcessGui s_gui(processFoundation, s_input, s_video, s_movies);
    s_gui.Activate();
    // Garage paint must use the shader library's live name IDs, just like race materials.
    // The library outlives the menu; the menu only borrows this registry.
    static GameProcessMenuGame s_menuGame(processFoundation, s_input, s_resources, s_localization,
        s_movies, s_shaderLibrary.Names());
    s_menuGame.Activate(s_gui.Lua());
    //Borrow the menu owner's already loaded FMOD module and canonical event
    //system00930b60. No second audio runtime or DLL lifetime is introduced.
    auto* vehicleSoundModule=::GetModuleHandleW(L"fmod_event.dll");
    if (!vehicleSoundModule) throw std::runtime_error("Original FMOD event module is not loaded");
    static GameVehicleEngineSoundImports s_vehicleSoundImports=
        GameVehicleEngineSoundImports::FromLoadedModule(vehicleSoundModule);
    static GameVehicleEngineSounds s_vehicleEngineSounds(
        NativeVehicleEngineSoundState{s_menuGame.AudioState().events},s_vehicleSoundImports);
    s_vehicleEngineSounds.Activate();vehicleEngineSounds=&s_vehicleEngineSounds;
    s_movies.SetAudio(s_menuGame.AudioState(), s_menuGame.AudioImports());
    static GameProcessScenePreparation s_scenePreparation(processFoundation,
        s_menuGame.AudioState(), s_menuGame.AudioImports());
    s_scenePreparation.Activate();
    scenePreparation = &s_scenePreparation;

    // 7c. Debug drawing services
    LrcLog("[LRC_MAIN 9b] Creating & activating s_debugDrawingServices...\n");
    static std::uint8_t s_debugSwapRedBlue = 0;
    static std::uint8_t s_debugBillboardInitialized = 0;
    static std::uint8_t s_debugWireSphereInitialized = 0;
    static NativeDebugBillboardVertex s_debugBillboard[4]{};
    static NativeScoreVector s_debugWirePoints[25]{};
    static std::uint8_t s_debugBoxInitialized = 0;
    static NativeDebugColoredVertex s_debugBoxVertices[8]{};
    static std::uint16_t s_debugBoxIndices[24] = {
        0, 1, 1, 2, 2, 3, 3, 0,
        4, 5, 5, 6, 6, 7, 7, 4,
        0, 4, 1, 5, 2, 6, 3, 7
    };
    static ScoreNativeTable<NativeDebugQueuedLine> s_debugLines{};
    s_debugLines.initialize(processFoundation.Bridge().ScoreAllocator());
    static std::uint32_t s_debugLineFrame = 0;

    static NativeGameDebugDrawingState s_debugState{
        s_debugSwapRedBlue,
        s_debugBillboardInitialized,
        s_debugWireSphereInitialized,
        s_debugBillboard,
        s_debugWirePoints,
        s_debugBoxInitialized,
        s_debugBoxVertices,
        s_debugBoxIndices,
        s_debugLines,
        s_debugLineFrame
    };
    static GameDebugDrawingServices s_debugDrawingServices(s_debugState, s_video.DebugResources());
    s_debugDrawingServices.Activate();

    // 7d. Render cache runtime
    LrcLog("[LRC_MAIN 9c] Creating & activating s_renderCacheServices...\n");
    static std::int32_t s_dynamicTexture = -1;
    static dagor_native::shaders::RenderElementCache s_scalar(s_dynamicTexture);
    static ScoreNativeTable<NativeGameRenderCacheItem> s_cacheItems{};
    static ScoreNativeTable<std::int32_t> s_cacheSorted{};
    s_cacheItems.initialize(processFoundation.Bridge().ScoreAllocator());
    s_cacheSorted.initialize(processFoundation.Bridge().ScoreAllocator());
    static NativeGameGlobalVertexData* s_boundVertices = nullptr;
    static std::uint32_t s_words934918[3] = {0, 0, 0};

    static NativeGameRenderCacheState s_renderCacheState{
        s_scalar,
        s_cacheItems,
        s_cacheSorted,
        s_boundVertices,
        s_words934918
    };

    static dagor_native::shaders::ShaderValueTable<dagor_native::shaders::ShaderMeshDeclaration> s_meshDecls{};
    s_meshDecls.allocator=processFoundation.ScoreBackendCell();
    static lrc::foundation::ContainerAllocator* s_tempArrays = &processFoundation.TemporaryBackend();

    static dagor_native::shaders::ShaderMeshDeclarationRuntime s_meshDeclRuntime{
        s_meshDecls,
        s_tempArrays,
        processFoundation.ScoreBackendCell(),
        s_video.Driver().current,
        processFoundation.Diagnostics(),
        nullptr,
        [](void*,foundation::ContainerAllocator&,void* allocation,std::uint32_t bytes) -> std::uint8_t {
            return memory::AllocationHasCapacity(allocation,bytes); //007a8814, native boolean
        }
    };
    meshDeclarations=&s_meshDeclRuntime;

    static dagor_native::shaders::ShaderMatrixRuntime s_shaderMatrices{};
    //0067AE9C's immutable affine identity is also read directly by lifted
    //pause capture004146D4. Populate its canonical storage from the same
    //Foundation table used by the typed render/actor owners.
    std::memcpy(&raceWorldTransform.get<NativeScoreTransform, 0xe8>(),
        &processFoundation.MathTables().IdentityAffine(),sizeof(NativeScoreTransform));
    static dagor_native::shaders::ShaderScriptRuntime s_shaderScript{};
    s_shaderScript.colorWriteMask = 0x0F; //0092B7D4: PE initial value; a zero mask disables every shader color write

    static GameRenderCacheServices s_renderCacheServices(
        s_renderCacheState,
        processFoundation.Bridge(),
        s_meshDeclRuntime,
        s_shaderMatrices,
        s_shaderScript,
        processFoundation.Exits()
    );
    s_renderCacheServices.Activate();
    //Relocated original batch cells borrow the same driver and three shader
    //runtimes as Materials/RenderCache. No separate GPU or matrix owner.
    static std::uint32_t s_clipMask = 0; //00979a44
    static dx::ClipPlane9 s_clipPlanes[32]{}; //00934580
    static std::uint32_t s_fogPipeline = 0; //00979a30
    static std::uint32_t s_fogColor = 0; //00979a2c
    static dagor_native::shaders::ShaderAffineMatrix s_cachedWorld{}; //009348b0
    static std::uint32_t s_worldKey = 0; //009348e0
    static std::uint32_t s_worldGeneration = 0; //009348e4
    static NativeGameRenderBatchState s_renderBatchState{
        s_video.Driver().current,s_clipMask,s_clipPlanes,s_fogPipeline,s_fogColor,
        s_cachedWorld,s_worldKey,s_worldGeneration};
    static GameRenderBatchServices s_renderBatchServices(s_renderBatchState,
        s_shaderScript,s_shaderMatrices,s_scalar);
    s_renderBatchServices.Activate();renderBatch=&s_renderBatchServices;

    // 8. Application Startup
    LrcLog("[LRC_MAIN 10] Creating s_appStartup...\n");
    static input::ApplicationWindowState s_windowState{};
    static input::Win32ApplicationWindowPlatform s_windowPlatform;
    static foundation::ModuleRecord* s_mainModule = nullptr;
    static GameApplicationConsoleHost* s_applicationConsole = nullptr;
    static core::MainModuleCallbacks s_mainCallbacks{ nullptr, [](void*) {
        if (!s_applicationConsole)
            throw std::logic_error("Application console must be composed before main module initialization");
        s_applicationConsole->Initialize();
    }, [](void*) {
        if (s_applicationConsole) s_applicationConsole->Shutdown();
        auto& replayScene = raceReplay.get<NativeReplaySceneActivation, 0x20>();
        if (replayScene.methods && GameCurrentScene() == &replayScene) SetGameSceneActivation(nullptr);
        RetireOrdinaryReplayScene();
        if (applicationSceneEngine) applicationSceneEngine->Shutdown();
        if (applicationWorldEngine) applicationWorldEngine->Shutdown();
        //Scene jobs borrow the loaded scene/DBLD members; stop them first.
        //Detach actual Environment callbacks/context before its controller.
        //The menu keeps it cold; genuine scene composition activates it later.
        if (streamingEnvironment) streamingEnvironment->Shutdown();
        else if (streamingEnvironmentData) streamingEnvironmentData->ClearData();
        if (sceneController) sceneController->Shutdown();
        if (binaryDumpResources) binaryDumpResources->Shutdown();
        if (cityScenes) cityScenes->Clear();
        if (cityScenePasses) cityScenePasses->Deactivate();
        if (citySceneRendering) citySceneRendering->Deactivate();
        if (cityShadowTree) cityShadowTree->Clear();
        if (environmentSceneData) environmentSceneData->ClearData();
        if (citySceneLoader) citySceneLoader->ClearMembers();
        if (binaryDumpData) binaryDumpData->ClearData();
        if (citySceneConstruction) citySceneConstruction->ClearColdMembers();
        if (cityShaderScene) cityShaderScene->Clear();
        if (sceneShadows) sceneShadows->Deactivate(); //full shadows borrow the renderer leaf: detach first
        if (cityShadowRenderer) cityShadowRenderer->Shutdown();
        if (cityFilenameVertexFactory) cityFilenameVertexFactory->Clear();
        if (cityBinaryVertexFactory) cityBinaryVertexFactory->Clear();
        if (cityDecals) cityDecals->Clear();
        //Factory storage and BaseCar borrow the real input/garage/damage owners.
        //Stop its lifetime before menu shutdown releases those borrowers.
        if (factoryCarPreparation) factoryCarPreparation->Clear();
        if (carPhysicalPreparation) carPhysicalPreparation->Clear();
        GameProcessMenuGame::Required().Shutdown();
        //0045f99c leaves projection acquisitions until native process exit.
        //Retire those exact leases while the canonical texture manager/factory
        //is still callable, after menu players and their vinyl registry are gone.
        GameGarageVisualServices::Required().ReleaseProjectedVinylTextures();
        //Release cached zero-reference parents while all concrete factories
        //and their shader/texture/physics dependencies remain callable.
        if (processResources) processResources->FreeUnused();
        if (vehicleFlareServices) vehicleFlareServices->Deactivate();
        if (vehicleEngineSounds) vehicleEngineSounds->Deactivate();
        if (vehiclePhysical) vehiclePhysical->Deactivate(); //must precede the CarNetwork storage unbind
        if (carNetwork) carNetwork->Shutdown();
        if (carPlayers) carPlayers->Shutdown();
        if (physicalConsole) physicalConsole->Shutdown();
        if (physicalSceneInput) {physicalSceneInput->ClearInputs();physicalSceneInput->UnbindJoystickServices();}
        if (physicalSceneEnvironmentReads) physicalSceneEnvironmentReads->DeactivateBindings();
        if (physicalSceneCallbacks) physicalSceneCallbacks->DeactivateBindings();
        if (cameraGate) cameraGate->Shutdown();
        if (physicalControls) physicalControls->Shutdown();
        if (editorEnvironment) editorEnvironment->Shutdown();
        if (physicalObjects) physicalObjects->Shutdown();
        if (wheelEffects) wheelEffects->Shutdown();
        if (nativeShaderBufferServices) nativeShaderBufferServices->Deactivate();
        if (physicsProcess) physicsProcess->Shutdown();
        if (portalVisibility) portalVisibility->Shutdown();
        if (hardwareInput) hardwareInput->Shutdown(); //join native producers before GUI/DirectInput owners
        GameProcessGui::Required().Shutdown();
        if (cubemap) cubemap->Shutdown();
        if (replayLua) replayLua->Shutdown();
        if (roadGeometry) roadGeometry->Shutdown();
        if (screenLog) screenLog->Shutdown();
        if (vehicleFactory) vehicleFactory->Shutdown();
        if (vehicleEffectComposition) vehicleEffectComposition->ReleaseWorld();
        if (vehicleEffectParticles) vehicleEffectParticles->Shutdown();
        if (vehicleEffectParticleRenderer) vehicleEffectParticleRenderer->Shutdown();
        if (vehicleEffectComposition) vehicleEffectComposition->Shutdown();
        if (vehicleEffectClasses) vehicleEffectClasses->Shutdown();
        if (vehicleEffectParticleMaterial) vehicleEffectParticleMaterial->Shutdown();
        if (vehicleEffectPBlocks) vehicleEffectPBlocks->Shutdown();
        if (vehicleEffectProperties) vehicleEffectProperties->Shutdown();
        if (vehicleEffectCurves) vehicleEffectCurves->Shutdown();
        if (vehicleEffectPrototypes) vehicleEffectPrototypes->Shutdown();
        if (citySceneData) citySceneData->Clear();
        if (sceneMaterialCache) sceneMaterialCache->Shutdown();
        if (vehicleLighting) vehicleLighting->Shutdown();
        if (vehicleDamageMaterials) vehicleDamageMaterials->Shutdown();
        if (scenePreparation) scenePreparation->Shutdown();
        //Physical/component borrowers are gone before their definitions and
        //DObject tuner references; allocator captures stay alive until exits.
        if (carPhysicalResources) carPhysicalResources->Shutdown();
        if (simplePhysicalResources) simplePhysicalResources->Shutdown();
        if (carModelResources) carModelResources->Shutdown();
        if (dynModelResources) dynModelResources->Shutdown();
        if (modelSceneRenderer) modelSceneRenderer->Shutdown();
        if (carModelVisual) carModelVisual->Shutdown();
        if (carComponentResources) carComponentResources->Shutdown();
        if (carDataResources) carDataResources->Shutdown();
        if (tunerResources) tunerResources->Shutdown();
        if (paintResources) paintResources->Shutdown();
        if (sceneEffects) sceneEffects->CollisionEffects().Shutdown();
        if (shaderMaterials) shaderMaterials->Shutdown();
        if (cityTextures) cityTextures->Shutdown();
        if (asyncFiles) asyncFiles->Shutdown();
        if (textureResources) textureResources->Shutdown();
        if (renderBatch) renderBatch->Deactivate();
        if (meshDeclarations && meshDeclarations->declarations.storage.data) {
            dagor_native::shaders::DestroyShaderMeshDeclarations(*meshDeclarations); //0066589c
            //Native cleanup leaves PE words; retire the semantic host header
            //so repeated module cleanup cannot release the same allocation.
            meshDeclarations->declarations.storage={};
        }
        if (actorEngine) actorEngine->Shutdown();
        if (shaderLibrary) shaderLibrary->Shutdown();
        //Managed model/material/library textures borrow the same movie/GUI
        //texture manager. Release those borrowers before destroying it.
        GameProcessMovies::Required().Shutdown();
        //All material/movie consumers and their managed records must retire
        //before the borrowed file factory/name/cache owner is deactivated.
        if (legacyMaterialTextures) legacyMaterialTextures->Shutdown();
        if (paletteResources) paletteResources->Shutdown();
        LrcLog("[SHUTDOWN] Menu, GUI and movie resources released\n");
    }};
    static core::ApplicationStartup s_appStartup(
        s_windowState, s_windowPlatform, s_mainModule,
        processFoundation.StringBackendCell(),
        processFoundation.Modules(),
        processFoundation.Clock(),
        processFoundation.Time(),
        processFoundation.Lifecycle(),
        s_mainCallbacks
    );

    // 9. Console
    static console::ConsoleDisplayState s_consoleState{};
    static console::ConsoleFormatApi s_consoleFormat = console::CrtConsoleFormatting();
    //0067dddf..0067de02: sole processor registry00979964 captures manager3.
    static console::ProcessorRegistry s_consoleProcessors(*processFoundation.ScoreBackendCell());
    static GameNativeConsoleProcessorBindings s_consoleBindings(processFoundation,s_consoleProcessors);
    s_consoleBindings.Activate();
    const auto consoleExits=processFoundation.Exits();
    consoleExits.add(consoleExits.context,[](void* context) {
        auto& registry=*static_cast<console::ProcessorRegistry*>(context);
        if(registry.Storage().data)
            registry.Allocator()->release(registry.Allocator()->context,registry.Storage().data); //0067de40
        registry.Storage()={}; //retire the semantic host destructor's header
    },&s_consoleProcessors);

    // 10. Window and Device
    static void* s_deviceWindow = nullptr;
    static input::Win32WindowTextPlatform s_windowText;

    // 11. GameInitializationServices
    LrcLog("[LRC_MAIN 11] Creating & activating s_gameInitServices...\n");
    static NativeGameInitializationRegistry s_gameInitRegistry{};
    static std::uint8_t s_initGuard = 0;
    static GameInitializationServices s_gameInitServices(
        processFoundation.Bridge(), s_gameInitRegistry, s_initGuard, processFoundation.Exits()
    );
    s_gameInitServices.Activate();

    // 11a. Shortcut, Replay and Garage Services
    LrcLog("[LRC_MAIN 11a] Creating & activating shortcut services...\n");
    static input::GuiShortcutRegistry s_shortcutRegistry{};
    s_shortcutRegistry.definitionAllocator = &processFoundation.Bridge().CapturedAllocator(processFoundation.Bridge().ScoreAllocator());
    s_shortcutRegistry.setAllocator = s_shortcutRegistry.definitionAllocator;
    s_shortcutRegistry.enabledAllocator = s_shortcutRegistry.definitionAllocator;

    static input::GuiShortcutRuntime s_shortcutRuntime{
        s_shortcutRegistry,
        s_input.NameCell(),
        processFoundation.ScoreBackendCell(),
        s_input.EventTypes(),
        s_input.Providers(),
        &processFoundation,
        &DeleteGamePhysicsShortcutSet
    };
    static input::GuiShortcutCreationContext s_shortcutCreation{
        s_shortcutRuntime,processFoundation.ScoreBackendCell(),GamePhysicsShortcutCreationBindings(processFoundation)};
    static GameInputShortcutServices s_shortcutServices(s_shortcutRuntime);
    s_shortcutServices.Activate();

    // Original input state 009322E8/EC/F0 is shared by the menu scene and
    // replay/controller suspension. Bind its single owner before any GUI
    // mouse/keyboard callback can resume player input (00516B18).
    static auto& s_playerInputSuspended = raceInput.get<std::uint8_t, 0x8>();
    static auto& s_playerInputPending = raceInput.get<std::uint32_t, 0xc>();
    static auto& s_playerInputSavedController = raceInput.get<NativeScoreModifierOwner*, 0x10>();
    static GamePlayerInputServices s_playerInputServices({
        s_playerInputSuspended, s_playerInputPending, s_playerInputSavedController});
    s_playerInputServices.Activate();

    LrcLog("[LRC_MAIN 11b] Creating & activating replay services...\n");
    // Lifted playback and native recording share the original replay cells.
    static auto& s_replayRecording = raceReplayRecording;
    static auto& s_replayPlayback = raceReplayPlayback;
    static auto& s_replayPlaybackMode = raceReplay.get<std::int32_t, 0x44>();
    static auto& s_replayCurrentFrame = raceReplay.get<std::int32_t, 0x48>();
    static auto& s_replayEventCursor = raceReplay.get<std::int32_t, 0x4c>();
    static auto& s_replayInterpolation = raceReplay.get<float, 0x54>();
    static auto& s_replayStorage = raceReplay.get<NativeReplayStorage*, 0x94>();
    static auto& s_replayRecordingTime = raceReplay.get<float, 0xc4>();
    static auto& s_replayTagStatistics = raceReplay.get<ScoreNativeTable<NativeReplayTagStatistic>, 0xc8>();
    static ScoreNativeTable<NativeScoreVehicle*>& s_registeredVehicles = raceVehiclePhysics.get<ScoreNativeTable<NativeScoreVehicle*>, 0xc>();
    static auto& s_replayHistoryCapacity = raceHistoryCapacity;
    static auto& s_replayFallbackSample = (*reinterpret_cast<NativeReplaySample*>(raceReplaySample));
    s_replayFallbackSample.flags = 2;
    static auto& s_replayCaptureCounter = raceReplay.get<std::int32_t, 0x8>();
    static auto& s_replayCmdInitialized = raceReplay.get<std::uint8_t>();
    static auto& s_replayCmdEnabled = raceReplay.get<std::uint8_t, 0x4>();

    s_replayTagStatistics.initialize(processFoundation.Bridge().ScoreAllocator());
    s_registeredVehicles.initialize(processFoundation.Bridge().ScoreAllocator());

    NativeReplayState replayState{
        s_replayRecording,
        s_replayPlayback,
        s_replayPlaybackMode,
        s_replayCurrentFrame,
        s_replayEventCursor,
        s_replayInterpolation,
        s_replayStorage,
        s_replayRecordingTime,
        s_replayTagStatistics,
        s_registeredVehicles,
        s_replayHistoryCapacity,
        s_replayFallbackSample,
        s_replayCaptureCounter,
        s_replayCmdInitialized,
        s_replayCmdEnabled,
        processFoundation.SavedArgumentCount(),
        processFoundation.SavedArguments()
    };

    static NativeResetNetworkSession* s_netSession = nullptr;
    static NativeResetNetworkSender* s_netSender = nullptr;
    static std::uint32_t s_netConnectionState = 0;
    static float s_netResetTimer = 0.0f;
    static float s_netResetTimerLimit = 0.0f;

    NativeVehicleResetState vehicleResetState{
        s_netSession,
        s_netSender,
        s_netConnectionState,
        s_netResetTimer,
        s_netResetTimerLimit
    };

    static ScoreReplayServices s_replayServices(
        replayState,
        vehicleResetState,
        processFoundation.HeapPlatform(),
        *processFoundation.Bridge().DefaultAllocator(),
        processFoundation.Diagnostics()
    );
    s_replayServices.Activate();

    //The original nullable damage logger00979960 is borrowed by its native
    //damage owner. Materials and the damage LCG use the existing process
    //ScenePreparation/Foundation and Replay, rather than separate runtimes.
    static NativeVehicleDamageDebugSink* s_damageDebugSink = nullptr;
    static GameProcessVehicleDamageMaterials s_vehicleDamageMaterials(
        processFoundation, s_scenePreparation, s_replayServices, s_damageDebugSink);
    s_vehicleDamageMaterials.Activate();
    vehicleDamageMaterials = &s_vehicleDamageMaterials;

    LrcLog("[LRC_MAIN 11c] Creating & activating garage services...\n");
    static NativeGarageModelRegistry*& s_garageModels = racePlayers.get<NativeGarageModelRegistry*, 0x208>();
    static std::int32_t& s_garageRegistryInstances = racePlayers.get<std::int32_t, 0x22c>();
    static NativeScoreProfileBlock*& s_garageEmptyBlock = raceScene.get<NativeScoreProfileBlock*, 0x8>();
    static ScoreNativeTable<NativeGarageSpatialRoot*>& s_spatialRoots = raceSpatial.get<ScoreNativeTable<NativeGarageSpatialRoot*>, 0x8>();
    static std::int32_t& s_spatialDepth = raceSpatial.get<std::int32_t, 0x18>();
    static std::int32_t& s_spatialSpan = raceSpatial.get<std::int32_t, 0x1c>();
    static ScoreNativeTable<NativeScoreVehicle*>& s_activeVehicles = raceSpatial.get<ScoreNativeTable<NativeScoreVehicle*>, 0x20>();
    static ScoreNativeTable<NativeScoreVehicle*>& s_sparseVehicles = raceSpatial.get<ScoreNativeTable<NativeScoreVehicle*>, 0x30>();
    static ScoreNativeTable<NativeScoreVehicle*>& s_allVehicles = raceSpatial.get<ScoreNativeTable<NativeScoreVehicle*>, 0x40>();
    static ScoreNativeTable<NativeGarageVehicleRecord>& s_vehicleRecords = raceSpatial.get<ScoreNativeTable<NativeGarageVehicleRecord>, 0x70>();

    s_spatialRoots.initialize(processFoundation.Bridge().ScoreAllocator());
    s_activeVehicles.initialize(processFoundation.Bridge().ScoreAllocator());
    s_sparseVehicles.initialize(processFoundation.Bridge().ScoreAllocator());
    s_allVehicles.initialize(processFoundation.Bridge().ScoreAllocator());
    s_vehicleRecords.initialize(processFoundation.Bridge().ScoreAllocator());

    NativeGarageState garageState{
        s_garageModels,
        s_garageRegistryInstances,
        s_garageEmptyBlock,
        s_spatialRoots,
        s_spatialDepth,
        s_spatialSpan,
        s_activeVehicles,
        s_sparseVehicles,
        s_allVehicles,
        s_vehicleRecords,
        s_registeredVehicles
    };

    static GamePlayerCarServices s_garageServices(
        garageState,
        processFoundation.Bridge(),
        s_replayServices,
        s_resources
    );
    s_garageServices.Activate();

    // The recovered factory borrows the canonical garage, ground registry and
    // process random generator; constructing the owner creates no car/world.
    static GameProcessVehicleFactory s_vehicleFactory(processFoundation,
        s_resources, s_garageServices, s_scenePreparation);
    s_vehicleFactory.Activate();
    vehicleFactory = &s_vehicleFactory;
    static GameProcessCarPlayers s_carPlayers(processFoundation);
    s_carPlayers.Activate();
    carPlayers = &s_carPlayers;
    static GameProcessCarNetwork s_carNetwork(processFoundation);
    s_carNetwork.Activate();carNetwork=&s_carNetwork;
    static GameProcessCarPhysicalPreparation s_carPhysicalPreparation(processFoundation,
        s_vehicleFactory.Factory(),s_vehicleDamageMaterials,GamePlayerServices::Required(),
        s_garageServices);
    carPhysicalPreparation=&s_carPhysicalPreparation;
    //These are the original wheel-effect CPU pools/configuration cells.
    //The separate scene renderer tail is not invoked during menu startup.
    static GameProcessWheelEffects s_wheelEffects(processFoundation);
    s_wheelEffects.Activate();wheelEffects=&s_wheelEffects;

    // 11b. Frame Services & State
    LrcLog("[LRC_MAIN 12] Creating frameState & recovery...\n");
    static auto& s_deferred = raceScene.get<ScoreNativeTable<NativeGameDeferredAction*>, 0x1c4>();
    s_deferred.initialize(processFoundation.Bridge().ScoreAllocator());
    static GameDeferredActionServices s_actions(s_deferred, processFoundation.Bridge());
    s_actions.Activate();
    static NativeGameGuiSimpleFontInput* s_receiver = nullptr;
    static NativeGameLegacyVideo* s_legacyVideo = nullptr;
    static std::uint8_t s_legacyVideoActive = 0;
    static NativeGameFrameOverlay* s_overlay = nullptr;
    static auto& s_renderModules = raceRenderModules.get<NativeGameRenderModules, 0x8>();
    InitializeGameRenderModules(s_renderModules, processFoundation.Bridge().RequiredScoreAllocator()); //00696f4c
    static GameAudioSceneServices s_audioScene(
        NativeGameAudioSceneState{raceGameAudio.get<std::uint32_t>(),
            raceGameAudio.get<NativePauseOverlay, 0x4>(),
            raceGameAudio.get<ScoreNativeTable<NativeGameRenderModule*>, 0x24>(),
            raceGameAudio.get<ScoreNativeTable<NativeGameRenderModule*>, 0x34>(),
            s_menuGame.AudioState().events},
        GameModeServices::Required(),processFoundation.Bridge(),s_renderModules,s_menuGame.AudioImports());
    s_audioScene.Activate();
    //The road registry and replay Lua table borrow the same Score allocator,
    //recording owner and frame time scale used by the eventual physical scene.
    static GameProcessRoadGeometry s_roadGeometry(processFoundation);
    s_roadGeometry.Activate();roadGeometry=&s_roadGeometry;
    static GameProcessReplayLua s_replayLua(processFoundation,s_renderModules.timeScale,
        s_replayServices,s_roadGeometry.Geometry());
    s_replayLua.Activate();replayLua=&s_replayLua;
    static NativeGameHdrTextureOwner* s_hdr = nullptr;
    static std::uint32_t s_lastTick = 0;
    static std::int32_t s_fpsMilliseconds = 0;
    static std::int32_t s_fpsFrames = 0;
    static float s_averageFps = 0.0f;
    static float s_minimumFps = 0.0f;
    static float s_maximumFps = 0.0f;
    static std::uint32_t s_lastRenderTick = 0xffffffff;
    static std::uint64_t s_updateCycles = 0;
    static std::uint64_t s_frameCount = 0;
    static std::uint64_t s_totalFrameMilliseconds = 0;
    static std::uint32_t s_gameMilliseconds = 0;
    static std::uint32_t s_presented = 1;
    static std::uint8_t s_wire = 0;
    static std::uint8_t s_statistics = 0;
    static std::uint8_t s_screenshot = 0;
    static std::uint8_t s_cubeScreenshot = 0;
    static std::uint8_t s_resetClock = 0;
    static std::uint32_t s_screenshotCounter = 0;
    static std::uint32_t s_cubeScreenshotCounter = 0;
    static std::int32_t s_screenshotJpegQuality = 80;
    //The pause snapshot and other lifted scene users read009799C0 directly.
    //Keep one live camera for them and the typed renderer; a separate static
    //left the original view/inverse matrices zero during snapshot rendering.
    static auto& s_camera=raceCamera.get<NativeGameCamera>();
    s_camera={};
    static_assert(sizeof(NativeGameCamera)==0x6c);
    static_assert(sizeof(foundation::Matrix4x4)==sizeof(dx::MatrixTransform));
    static GameProcessActorEngine s_actorEngine(processFoundation,s_movies.Textures(),s_scalar,
        s_camera.position,s_video.Driver().current,
        reinterpret_cast<const dx::MatrixTransform&>(processFoundation.MathTables().Identity4()));
    s_actorEngine.Activate();actorEngine=&s_actorEngine;
    s_tunerResources.BindObjectClass(s_actorEngine.ObjectClass());
    static lrc::resources::ResourceLoadingRuntime s_loadingRuntime{
        nullptr, nullptr, nullptr, nullptr,
        [](void*, std::uint32_t ms, bool alertable) -> std::uint32_t {
            return ::SleepEx(ms, alertable ? TRUE : FALSE);
        }
    };
    static GameProcessTextureResources s_textureResources(processFoundation,s_resources,
        s_video,s_movies.Textures(),s_menuGame.DxtEncoder(),s_loadingRuntime);
    textureResources=&s_textureResources;
    BindLiftedManagedTextures(s_movies.Textures(), s_textureResources.PlaceholderFactory());
    static GameProcessAsyncFiles s_asyncFiles(processFoundation);
    s_asyncFiles.Activate();asyncFiles=&s_asyncFiles;
    static GameProcessCityTextures s_cityTextures(processFoundation,s_video,
        s_movies.Textures(),s_textureResources,s_asyncFiles,s_loadingRuntime);
    cityTextures=&s_cityTextures;
    static GameProcessLegacyMaterialTextures s_legacyMaterialTextures(processFoundation,
        s_video,s_movies,s_textureResources);
    s_legacyMaterialTextures.Activate();legacyMaterialTextures=&s_legacyMaterialTextures;
    static GameProcessPaintResources s_paintResources(processFoundation,s_resources,
        s_actorEngine,s_video,s_movies.Textures(),s_menuGame.DxtEncoder(),
        GameGarageVisualServices::Required().state);
    paintResources=&s_paintResources;
    //Single relocated shader profiling cells, shared with the future native
    //Scene owner. Materials do not create a second profiling runtime.
    static std::uint64_t s_shaderBeginTicks = 0; //00934fe0/e4
    static std::uint64_t s_shaderEndTicks = 0; //00934fe8/ec
    static std::uint64_t s_shaderElapsedTicks = 0; //00934ff0/f4
    static std::int32_t s_shaderTickDivisor = 0; //00934ff8
    static std::uint8_t s_shaderProfileReset = 0; //00934ffc
    static std::uint8_t s_shaderProfileStarted = 0; //00934ffd
    static std::uint32_t s_shaderProfileCount = 0; //00935010
    static std::uint32_t s_shaderProfileMode = 0; //00935014
    static std::uint32_t s_shaderProfileSelections = 0; //00935018
    static NativeGameShaderElementProfiling s_shaderProfiling{
        s_shaderBeginTicks,s_shaderEndTicks,s_shaderElapsedTicks,s_shaderTickDivisor,
        s_shaderProfileReset,s_shaderProfileStarted,s_shaderProfileCount,
        s_shaderProfileMode,s_shaderProfileSelections};
    static GameProcessShaderMaterials s_shaderMaterials(processFoundation,s_shaderLibrary,
        s_movies.Textures(),s_shaderState,s_shaderScript,s_shaderMatrices,s_scalar,
        s_video.Driver().current,s_shaderProfiling);
    s_shaderMaterials.Activate();shaderMaterials=&s_shaderMaterials;
    static GameProcessSceneMaterialCache s_sceneMaterialCache(processFoundation,
        s_shaderMaterials,s_shaderLibrary,s_actorEngine);
    s_sceneMaterialCache.Activate();sceneMaterialCache=&s_sceneMaterialCache;
    //A semantic allocator view forwards every operation to the original
    //mutable009b6a38 slot. It does not own a second native allocator cell.
    static foundation::ContainerAllocator s_nativeBufferWrappers{
        &processFoundation.Bridge(),
        [](void* context,std::uint32_t bytes)->void*{
            auto* a=static_cast<GameFoundationBridge*>(context)->TemporaryAllocator();
            return a->methods->allocate(a,static_cast<std::int32_t>(bytes));
        },
        [](void* context,void* block)->std::uint32_t{
            auto* a=static_cast<GameFoundationBridge*>(context)->TemporaryAllocator();
            return a->methods->blockSize(a,block);
        },
        [](void* context,void* block,std::uint32_t bytes)->void*{
            auto* a=static_cast<GameFoundationBridge*>(context)->TemporaryAllocator();
            return a->methods->reallocate(a,block,static_cast<std::int32_t>(bytes));
        },
        [](void* context,void* block){
            auto* a=static_cast<GameFoundationBridge*>(context)->TemporaryAllocator();
            a->methods->release(a,block);
        }};
    static foundation::ContainerAllocator* s_nativeBufferWrapperView=&s_nativeBufferWrappers;
    static dagor_native::shaders::DynamicShaderBufferRuntime s_nativeBufferRuntime{
        s_meshDeclRuntime,s_nativeBufferWrapperView,s_video.Driver().current,&processFoundation.Bridge(),
        [](void* context,void* block){static_cast<GameFoundationBridge*>(context)->ReleaseAnyMemory(block);},
        [](void*,dagor_native::shaders::ShaderElement&,std::int32_t,std::int32_t,std::int32_t,std::int32_t){
            throw std::logic_error("Native shader buffers require actual NativeGameShaderElement dispatch");
        },
        [](void*,std::int32_t line){
            throw std::runtime_error("Original dynamic shader buffer driver failure at line "+std::to_string(line));
        },
        [](void*,std::int32_t line,std::int32_t vertices,std::int32_t faces,
            std::int32_t maxVertices,std::int32_t maxFaces){
            throw std::runtime_error("Original dynamic shader buffer capacity failure at line "+
                std::to_string(line)+": "+std::to_string(vertices)+"/"+std::to_string(maxVertices)+
                " vertices, "+std::to_string(faces)+"/"+std::to_string(maxFaces)+" faces");
        }};
    static GameNativeShaderBufferServices s_nativeShaderBufferServices(s_nativeBufferRuntime);
    s_nativeShaderBufferServices.Activate();nativeShaderBufferServices=&s_nativeShaderBufferServices;
    //The sole0093503C shadow renderer remains unallocated in the menu. Its
    //first real per-scene borrower will execute the original DX9 constructor.
    static GameProcessCityShadowRenderer s_cityShadowRenderer(processFoundation,
        s_shaderMaterials,s_renderCacheServices,s_nativeShaderBufferServices);
    s_cityShadowRenderer.Activate();cityShadowRenderer=&s_cityShadowRenderer;
    static GameProcessCityDecals s_cityDecals(processFoundation,s_shaderLibrary,
        s_shaderMaterials,s_nativeShaderBufferServices);
    cityDecals=&s_cityDecals;
    //The sole relocated0092b7b0 cell starts at its original PE value. The
    //eventual application loader must borrow this same word when clearing
    //bit1; the cold ctor never changes it to skip genuine decal creation.
    static std::uint32_t s_rendererFlags = 1;
    static GameProcessCitySceneConstruction s_citySceneConstruction(processFoundation,
        s_shaderLibrary,s_cityDecals,s_rendererFlags,s_loadingRuntime);
    s_citySceneConstruction.InitializeProgressStorage();
    citySceneConstruction=&s_citySceneConstruction;
    static GameProcessWheelEffectsGpu s_wheelEffectsGpu(processFoundation,s_wheelEffects,
        s_nativeShaderBufferServices,s_legacyMaterialTextures.Services(),s_shaderMaterials);
    wheelEffectsGpu=&s_wheelEffectsGpu;
    static GameProcessCarModelVisual s_carModelVisual(processFoundation,s_actorEngine,
        s_shaderLibrary,s_shaderMaterials,s_meshDeclRuntime);
    s_carModelVisual.Activate();carModelVisual=&s_carModelVisual;
    static GameProcessCitySceneData s_citySceneData(processFoundation,s_shaderLibrary,
        s_shaderMaterials,s_carModelVisual.VertexServices(),s_carModelVisual.MeshServices());
    citySceneData=&s_citySceneData;
    //Native LoadCB suffixes borrow the same vertex/driver and default progress.
    //They remain empty until an actual scene loader supplies retained sources.
    static GameProcessCityVertexFactory s_cityFilenameVertexFactory(processFoundation,
        s_carModelVisual.VertexServices(),*s_citySceneConstruction.MaterialDefaultProgress(),
        NativeCityVertexFactoryKind::FilenameScene);
    cityFilenameVertexFactory=&s_cityFilenameVertexFactory;
    static GameProcessCityVertexFactory s_cityBinaryVertexFactory(processFoundation,
        s_carModelVisual.VertexServices(),*s_citySceneConstruction.MaterialDefaultProgress(),
        NativeCityVertexFactoryKind::BinaryScene);
    cityBinaryVertexFactory=&s_cityBinaryVertexFactory;
    //Each DBLD payload has its own native member/source/mesh storage while
    //borrowing the canonical RSCN cache, texture, driver and progress owners.
    //Menu startup keeps this reusable loader empty.
    static GameProcessCitySceneLoader s_citySceneLoader(processFoundation,s_shaderLibrary,
        s_shaderMaterials,s_sceneMaterialCache,s_carModelVisual.VertexServices(),
        s_carModelVisual.MeshServices(),s_loadingRuntime,
        *s_citySceneConstruction.MaterialDefaultProgress(),s_citySceneData.Workspace());
    citySceneLoader=&s_citySceneLoader;
    //Sky ENVI keeps the original DUAL/zero-lightmap header and borrows the
    //same material cache, DX9 resources, loading clock and zlib workspace.
    static GameProcessEnvironmentSceneData s_environmentSceneData(processFoundation,
        s_shaderLibrary,s_shaderMaterials,s_sceneMaterialCache,
        s_carModelVisual.VertexServices(),s_carModelVisual.MeshServices(),
        s_loadingRuntime,*s_citySceneConstruction.MaterialDefaultProgress(),
        s_citySceneData.Workspace());
    environmentSceneData=&s_environmentSceneData;
    //Receivers borrow built Loader GVDs and the sole renderer. Menu startup
    //keeps the tree cold; shutdown clears it before either borrowed owner.
    static GameProcessCityShadowTree s_cityShadowTree(s_cityShadowRenderer);
    cityShadowTree=&s_cityShadowTree;
    //The original prototype-group CRT storage has one captured allocator.
    //Actual effect prototypes/emitters are registered by their later owners.
    static GameProcessVehicleEffectPrototypes s_vehicleEffectPrototypes(processFoundation);
    s_vehicleEffectPrototypes.Activate();vehicleEffectPrototypes=&s_vehicleEffectPrototypes;
    static GameProcessVehicleEffectClasses s_vehicleEffectClasses(processFoundation,s_vehicleEffectPrototypes);
    s_vehicleEffectClasses.Activate();vehicleEffectClasses=&s_vehicleEffectClasses;
    //Real FunctionTemplate values share Foundation's allocators/math runtime.
    //The later FX/PBlock owner borrows these; no emitter module is published.
    static GameProcessVehicleEffectCurves s_vehicleEffectCurves(processFoundation);
    s_vehicleEffectCurves.Activate();vehicleEffectCurves=&s_vehicleEffectCurves;
    static GameProcessVehicleEffectProperties s_vehicleEffectProperties(processFoundation);
    s_vehicleEffectProperties.Activate();vehicleEffectProperties=&s_vehicleEffectProperties;
    static GameProcessVehicleEffectPBlocks s_vehicleEffectPBlocks(processFoundation,
        s_vehicleEffectProperties,s_vehicleEffectCurves,s_vehicleEffectPrototypes);
    s_vehicleEffectPBlocks.Activate();vehicleEffectPBlocks=&s_vehicleEffectPBlocks;
    //Original prototype00932AB8 borrows the SAME property/prototype/cache and
    //applied fog word. Binding its CRT identity does not register an FX module.
    static GameProcessVehicleEffectParticleMaterial s_vehicleEffectParticleMaterial(
        processFoundation,s_vehicleEffectPBlocks,s_vehicleEffectPrototypes,
        s_legacyMaterialTextures.Services(),s_fogColor);
    s_vehicleEffectParticleMaterial.Activate();
    vehicleEffectParticleMaterial=&s_vehicleEffectParticleMaterial;
    static GameProcessVehicleEffectParticleRenderer s_vehicleEffectParticleRenderer(
        processFoundation,s_vehicleEffectPBlocks,s_vehicleEffectClasses,s_vehicleEffectPrototypes,s_video,s_fogPipeline);
    s_vehicleEffectParticleRenderer.Activate();vehicleEffectParticleRenderer=&s_vehicleEffectParticleRenderer;
    static GameProcessVehicleEffectParticles s_vehicleEffectParticles(processFoundation,s_vehicleEffectPBlocks,s_vehicleEffectPrototypes);
    s_vehicleEffectParticles.Activate();vehicleEffectParticles=&s_vehicleEffectParticles;
    static GameProcessVehicleEffectComposition s_vehicleEffectComposition(processFoundation,s_video,
        s_vehicleEffectClasses,s_vehicleEffectPrototypes,s_vehicleEffectParticles,s_vehicleEffectParticleRenderer,
        s_vehicleEffectParticleMaterial,s_fogPipeline,s_fogColor);
    s_vehicleEffectComposition.Activate();vehicleEffectComposition=&s_vehicleEffectComposition;
    //Own only the genuine DBLD envelope and local managed-ID mapping. The
    //same city texture aliases stay with CityTextures; no World is published.
    static GameProcessBinaryDumpData s_binaryDumpData(processFoundation,s_movies.Textures());
    binaryDumpData=&s_binaryDumpData;
    static GameProcessBinaryDumpResources s_binaryDumpResources(processFoundation,
        s_movies.Textures(),s_cityTextures,s_loadingRuntime);
    binaryDumpResources=&s_binaryDumpResources;
    //Borrow the movie owner's already active canonical TSC clock. No job,
    //World provider or native full table is exposed during menu startup.
    static GameProcessSceneController s_sceneController(processFoundation,
        GameVideoClockServices::Required(),s_loadingRuntime);
    s_sceneController.PrepareColdStorage();sceneController=&s_sceneController;
    static GameProcessStreamingEnvironmentData s_streamingEnvironmentData(
        processFoundation,s_sceneController,s_garageServices);
    streamingEnvironmentData=&s_streamingEnvironmentData;
    static GameProcessStreamingEnvironment s_streamingEnvironment(
        processFoundation,s_streamingEnvironmentData,s_sceneController);
    streamingEnvironment=&s_streamingEnvironment;
    //Borrow one genuine ScreenLog, PhysicsIni, camera, math identity, road
    //registry, HDR and shader/texture owners. CubTex remains cold during menu.
    static GameProcessScreenLog s_screenLog(processFoundation);
    s_screenLog.Activate();screenLog=&s_screenLog;
    auto& canonicalWorldIdentity=const_cast<dx::MatrixTransform&>(
        reinterpret_cast<const dx::MatrixTransform&>(processFoundation.MathTables().Identity4()));
    static GameProcessCubemap s_cubemap(processFoundation,
        s_vehicleFactory.Factory().PhysicsConfigurationView(),s_video.Driver().current,
        s_camera,canonicalWorldIdentity,UserPreferenceServices::Required().visibilityCoefficient,
        s_hdr,s_movies.Textures(),s_shaderLibrary.Globals(),s_shaderLibrary.Names(),
        s_roadGeometry.Registry(),s_screenLog.Log());
    s_cubemap.Activate();cubemap=&s_cubemap;
    //Original0092A6E0 DATA; the flare renderer borrows the SAME applied fog
    //color00979A2C used by RenderBatch. No duplicate driver/camera/fog owner.
    static NativePhysicalFlareVertex s_vehicleFlareVertices[4]{
        {0,0,1,0,1},{0,0,1,0,0},{0,0,1,1,1},{0,0,1,1,0}};
    static GameVehicleFlareServices s_vehicleFlareServices({s_vehicleFlareVertices,s_fogColor});
    s_vehicleFlareServices.Activate();vehicleFlareServices=&s_vehicleFlareServices;
    static GameProcessCityShaderScene s_cityShaderScene(processFoundation,s_shaderLibrary,
        s_shaderMaterials,s_citySceneData,s_carModelVisual.VertexServices(),
        s_carModelVisual.MeshServices(),s_loadingRuntime,s_citySceneConstruction.MaterialDefaultProgress());
    cityShaderScene=&s_cityShaderScene;
    static GameProcessVehicleLighting s_vehicleLighting(processFoundation,
        s_replayServices,s_camera,s_shaderLibrary,s_movies.Textures(),
        s_carModelVisual.ParameterResourceClass());
    s_vehicleLighting.Activate();vehicleLighting=&s_vehicleLighting;
    //Traffic creation004035d8 toggles this shared byte from graphics.cardetail.
    //The model loader must observe that same cell while loading traffic assets.
    auto& s_halfModelLods = raceDevices.get<std::uint8_t, 0xc0>();
    static GameProcessCarModelResources s_carModelResources(processFoundation,s_resources,
        s_vehicleFactory.Factory().state.constructing,s_halfModelLods);
    carModelResources=&s_carModelResources;
    static GameProcessModelSceneRenderer s_modelSceneRenderer(s_carModelVisual,
        s_shaderLibrary,s_renderBatchServices,s_renderCacheServices);
    modelSceneRenderer=&s_modelSceneRenderer;
    static GameProcessCarModelBackend s_carModelBackend(s_carModelResources,s_carModelVisual,
        s_modelSceneRenderer,s_resources,s_textureResources,s_paintResources,s_tunerResources,
        s_movies.Textures());
    carModelBackend=&s_carModelBackend;
    static GameProcessDynModelResources s_dynModelResources(processFoundation,s_resources,
        s_carModelVisual,s_textureResources,s_movies.Textures());
    dynModelResources=&s_dynModelResources;
    static GameProcessSimplePhysicalResources s_simplePhysicalResources(processFoundation,s_resources);
    simplePhysicalResources=&s_simplePhysicalResources;
    static GameProcessCarPhysicalResources s_carPhysicalResources(processFoundation,s_resources,
        s_carDataResources,s_carComponentResources);
    carPhysicalResources=&s_carPhysicalResources;
    static GameProcessFactoryCarPreparation s_factoryCarPreparation(processFoundation,
        s_vehicleFactory.Factory(),s_vehicleDamageMaterials,GamePlayerServices::Required(),
        s_garageServices,s_carPhysicalResources);
    factoryCarPreparation=&s_factoryCarPreparation;
    static GameProcessFactoryCarHelpers s_factoryCarHelpers(processFoundation,s_vehicleFactory.Factory());
    factoryCarHelpers=&s_factoryCarHelpers;
    static GameProcessFactoryCarAttachedHelpers s_factoryCarAttachedHelpers(processFoundation,
        s_vehicleFactory.Factory());
    factoryCarAttachedHelpers=&s_factoryCarAttachedHelpers;
    static GameProcessFactoryCarVisual s_factoryCarVisual(processFoundation,
        s_vehicleFactory.Factory(),s_vehicleLighting,s_carModelVisual);
    factoryCarVisual=&s_factoryCarVisual;
    static GameProcessFactoryCarEvents s_factoryCarEvents(processFoundation,s_vehicleFactory.Factory());
    factoryCarEvents=&s_factoryCarEvents;
    static GameProcessFactoryCarGeometry s_factoryCarGeometry(processFoundation,s_vehicleFactory.Factory());
    factoryCarGeometry=&s_factoryCarGeometry;
    //Only original0056E688 wheel/effect/history preparation. Its scoped
    //lease borrows the same mode/audio cells and ends before Geometry.
    static GameProcessFactoryCarPostGeometry s_factoryCarPostGeometry(
        processFoundation,s_vehicleFactory.Factory(),s_wheelEffects,
        s_vehicleDamageMaterials,s_scenePreparation,s_menuGame.Mode(),
        s_menuGame.AudioState().events,&s_vehicleEngineSounds);
    factoryCarPostGeometry=&s_factoryCarPostGeometry;
    static GameProcessPhysics s_physicsProcess(processFoundation,
        s_vehicleFactory.Factory(), s_scenePreparation, garageState,
        vehicleResetState, s_camera.position);
    s_physicsProcess.Activate();
    physicsProcess = &s_physicsProcess;
    static GameProcessPhysicalObjects s_physicalObjects(processFoundation,s_physicsProcess);
    s_physicalObjects.Activate();physicalObjects=&s_physicalObjects;
    static GameProcessPhysicalControls s_physicalControls(processFoundation,s_physicsProcess,
        s_shortcutCreation,&s_input.NameCell());
    s_physicalControls.Activate();physicalControls=&s_physicalControls;
    static GameProcessEditorEnvironment s_editorEnvironment(processFoundation);
    s_editorEnvironment.ActivateBindings();editorEnvironment=&s_editorEnvironment;
    static GameProcessPhysicalSceneEnvironmentReads s_physicalSceneEnvironmentReads(s_editorEnvironment);
    s_physicalSceneEnvironmentReads.ActivateBindings();physicalSceneEnvironmentReads=&s_physicalSceneEnvironmentReads;
    static GameProcessPhysicalSceneInput s_physicalSceneInput(processFoundation,s_physicalControls,s_input);
    physicalSceneInput=&s_physicalSceneInput;
    static GameProcessPhysicalSceneCallbacks s_physicalSceneCallbacks(processFoundation,
        s_physicalControls,s_shortcutRuntime,s_editorEnvironment.CameraState());
    s_physicalSceneCallbacks.ActivateBindings();physicalSceneCallbacks=&s_physicalSceneCallbacks;
    static GameProcessPhysicalConsole s_physicalConsole(processFoundation,s_physicsProcess,
        s_physicalControls,s_consoleBindings);
    s_physicalConsole.Activate();physicalConsole=&s_physicalConsole;
    static GameProcessPhysicsSceneContinuation s_physicsSceneContinuation(
        s_physicalObjects,s_physicalConsole,s_physicalControls);
    s_physicsProcess.BindSceneContinuation(s_physicsSceneContinuation);
    //Both views borrow the renderer's canonical48-byte identity009787c8.
    static_assert(sizeof(s_shaderMatrices.identity) == 48);
    static GameProcessPortalVisibility s_portalVisibility(processFoundation,
        s_scenePreparation.MaterialViews(),
        s_shaderMatrices.identity,
        s_camera, s_renderModules, s_video.Driver().current, s_consoleState, s_consoleFormat);
    s_portalVisibility.Activate();
    portalVisibility = &s_portalVisibility;

    //Original scene scalar cells are shared with future SceneLoading. The
    //warmup-distance cell00934858 is the SECOND word of farClipRange, not a
    //separate copied setting. Projection-extents0092B784 initially points to
    //four BSS floats00934F58; the real DX9 getter writes them before use.
    static float s_transparentBigRadius=1.0e10f,s_opaqueBigRadius=1.0e10f;
    static float s_transparentBigVisibility=1.0e10f,s_opaqueBigVisibility=1.0e10f;
    static float s_transparentSmallVisibility=1.0e10f,s_opaqueSmallVisibility=1.0e10f;
    static float s_transparentSmallRadius=0,s_opaqueSmallRadius=0;
    static foundation::Vector2 s_farClipRange{};
    static float s_currentViewDistance=0;
    static dx::MatrixTransform s_sceneWorldViewProjection{}; //00934EC0, distinct shader matrices
    static float s_projectionAxisValues[4]{}; //00934F58..64
    static float* s_projectionAxisExtents=s_projectionAxisValues; //0092B784
    static NativeGameOpaqueRenderGate* s_sceneRenderGate=nullptr; //00934E4C,actual WaterRenderer later
    static NativeCitySceneRenderState s_cityRenderCells{
        GameModeServices::Required().state.gameActive,s_camera,
        s_cubemap.State().visibleScale,s_cubemap.State().visibleRange,
        s_transparentBigRadius,s_opaqueBigRadius,
        s_transparentBigVisibility,s_opaqueBigVisibility,
        s_transparentSmallVisibility,s_opaqueSmallVisibility,
        UserPreferenceServices::Required().visibilityCoefficient,
        s_transparentSmallRadius,s_opaqueSmallRadius,s_farClipRange.y,s_currentViewDistance,
        s_sceneWorldViewProjection,s_projectionAxisExtents,s_sceneRenderGate,
        s_citySceneConstruction.GlobalTransparencyName()};
    static GameProcessCitySceneRendering s_citySceneRendering(processFoundation,s_shaderLibrary,
        s_shaderMaterials,s_cityDecals,s_renderCacheServices,s_portalVisibility.Services(),s_cityRenderCells);
    s_citySceneRendering.Activate();citySceneRendering=&s_citySceneRendering;
    //Additional native pass cells retain their original BSS/PE defaults and
    //borrow the same far-clip word, camera, Batch and renderer policy.
    static dx::MatrixTransform s_sceneExtraMatrix{}; //00934E60
    static std::uint8_t s_sceneExtraMatrixValid=0; //00934EA0
    static std::uint8_t s_sceneOrderedSecondPolicy=1; //0092B5BC
    static ScoreNativeTable<NativeCitySceneObjectData>* s_sceneSortObjects=nullptr; //00934F50
    static std::int32_t s_sceneClipClock=-1; //0092B788
    static float s_sceneClipPlanes[20]{}; //00934F00
    static NativeCityScenePassState s_cityPassCells{s_farClipRange.x,s_sceneExtraMatrix,
        s_sceneExtraMatrixValid,s_sceneOrderedSecondPolicy,s_sceneSortObjects,
        s_sceneClipClock,s_sceneClipPlanes,s_rendererFlags};
    static GameProcessCityScenePasses s_cityScenePasses(s_citySceneRendering,
        s_renderBatchServices,s_cityDecals,s_cityPassCells);
    s_cityScenePasses.Activate();cityScenePasses=&s_cityScenePasses;
    static GameProcessCityScenes s_cityScenes(processFoundation,s_shaderLibrary,s_shaderMaterials,
        s_sceneMaterialCache,s_carModelVisual.VertexServices(),s_carModelVisual.MeshServices(),
        s_citySceneConstruction,s_cityDecals,s_citySceneRendering,s_cityScenePasses,
        s_cityShadowRenderer,s_loadingRuntime,s_citySceneData.Workspace());
    cityScenes=&s_cityScenes;
    //Cold concrete World storage borrows the sole scene provider, native
    //controller, ground registry and streaming owners. Its genuine14-slot
    //world table is published only by InitializeWorld after live validation.
    static GameProcessApplicationWorldEngine s_applicationWorldEngine(processFoundation,
        s_movies.Textures(),s_loadingRuntime,s_sceneController,s_streamingEnvironmentData,
        s_streamingEnvironment,s_binaryDumpResources,s_scenePreparation,s_portalVisibility,
        s_cityScenes,s_cityScenes);
    applicationWorldEngine=&s_applicationWorldEngine;
    static NativeGameApplicationWorldIdentity s_worldIdentity{};
    static void* s_worldSky=nullptr;
    static NativeScoreVector s_worldSkyPosition{};
    static void* s_worldController=nullptr;
    static void* s_worldEnvironment=nullptr;
    static void* s_worldBinaryDump=nullptr;
    static NativeScoreProfileBlock* s_worldStreamConfiguration=nullptr;
    static const char* s_worldStreamName=nullptr;
    static void* s_worldVisibility=nullptr;
    auto& worldGround=s_scenePreparation.GroundRegistry();
    static NativeGameApplicationWorldState s_worldState{s_worldIdentity,
        s_applicationWorldEngine.Registry(),s_worldSky,s_worldSkyPosition,s_worldController,
        s_worldEnvironment,s_worldBinaryDump,s_worldStreamConfiguration,s_worldStreamName,
        worldGround.meshes,worldGround.resourceIds,worldGround.revision,s_worldVisibility};
    static GameApplicationWorldServices s_applicationWorldServices(s_worldState,
        processFoundation.Bridge(),s_applicationWorldEngine,s_applicationWorldEngine.WorldExitRegistration());
    applicationWorldServices=&s_applicationWorldServices;
    //One frame bridge shares World's exact environment/controller/sky cells,
    //Portal's camera/render registry and Batch's applied fog state. Initial
    //DATA defaults are pinned PE words (draw switches=1, remaining BSS=0).
    //No scene records are registered before the real loading module runs.
    static NativeAdrenalinSceneElement s_adrenalinScene{};
    static NativeGameRenderModule s_sceneBackground{};
    static void* s_diagnosticEnvironment=nullptr; //00930B80
    static void* s_activeSceneContext=nullptr; //00930B64
    static std::uint8_t s_drawBackground=1,s_drawWorld=1,s_drawVehicles=1;
    static std::uint8_t s_drawActors=1,s_drawRoads=1,s_drawStreamingRegions=0;
    static float s_worldVisibleScale=1.0f; //0092A65C, distinct Cubemap0092B598
    static float s_worldVisibleRange=FLT_MAX; //0092A660, distinct Cubemap0092B59C
    static std::uint8_t s_sceneFogEnabled=1; //0092D17C
    static std::uint32_t s_sceneFogColor=0; //00930A08
    static std::uint8_t s_sceneExponentialFog=0; //00930A0C
    static float s_sceneFogDensity=0; //00930A10
    static std::uint32_t s_appliedFogMode=0; //00979A34
    static float s_appliedFogDensity=0; //00979A40
    static auto& s_lensFlareCount = raceRenderModules.get<std::int32_t, 0xec>(); //009A156C
    static auto& s_lensFlareRenderer = raceRenderModules.get<void*, 0xf8>(); //009A1578
    static NativeGameApplicationSceneState s_applicationSceneCells{
        s_adrenalinScene,s_sceneBackground,s_renderModules,s_menuGame.AudioState().events,
        s_worldEnvironment,s_worldController,s_diagnosticEnvironment,s_activeSceneContext,
        s_sceneRenderGate,s_applicationWorldEngine.Registry(),
        s_drawBackground,s_drawWorld,s_drawVehicles,s_drawActors,s_drawRoads,s_drawStreamingRegions,
        s_worldVisibleScale,s_worldVisibleRange,
        s_sceneFogEnabled,s_sceneFogColor,s_sceneExponentialFog,s_sceneFogDensity,
        s_video.Globals().capability02000000,s_fogColor,s_fogPipeline,
        s_appliedFogMode,s_appliedFogDensity,
        s_shaderEndTicks,s_shaderElapsedTicks,s_shaderProfileReset,
        s_shaderProfileStarted,s_shaderProfileSelections};
    static GameProcessApplicationSceneEngine s_applicationSceneEngine(processFoundation,
        s_shaderMaterials,s_cityScenes,s_applicationWorldEngine,s_portalVisibility,
        s_sceneController,s_streamingEnvironment,s_cubemap.Services(),s_replayServices,
        s_vehicleLighting,s_renderBatchServices,s_applicationSceneCells,s_worldSkyPosition,
        NativeGameSceneAdditionalGeometryState{s_lensFlareCount,s_lensFlareRenderer});
    s_applicationSceneEngine.Activate();
    applicationSceneEngine=&s_applicationSceneEngine;
    s_applicationSceneEngine.InitializeRenderRecords(); //process static initializer 004360bc: background/scene records
    //Sole static00931420 gate; actual camera stages belong to later scene
    //activation. CameraSelection/physical/replay consumers share this prefix.
    static GameProcessCameraGate s_cameraGate(processFoundation);
    s_cameraGate.Activate();cameraGate=&s_cameraGate;
    //PostFX owner: original statics 00930724..00930874 and shared cells. HDR owner,
    //water gate and mode are borrowed (the SAME cells Scene/Frame use). The libm
    //provider is the host-backed dispatch described in GameProcessHostMath.h.
    static NativeGamePostFXRenderer* s_postfxOwner = nullptr;              //00930724
    static std::uint8_t s_postfxInitialized = 0;                           //00930728
    static NativeScoreString s_postfxFilename{};                           //0093072c
    static NativePostFXRenderModule s_postfxModule{};                      //0093073c
    static NativePostFXGaussian s_postfxGaussian[3]{};                     //0093075c/778/794
    static ScoreNativeTable<NativePostFXPoint2> s_postfxHorizontalOffsets{}; //009307b0
    static ScoreNativeTable<NativePostFXColor> s_postfxHorizontalWeights{};  //009307c0
    static ScoreNativeTable<NativePostFXPoint2> s_postfxVerticalOffsets{};   //009307d0
    static ScoreNativeTable<NativePostFXColor> s_postfxVerticalWeights{};    //009307e0
    static std::uint32_t s_postfxTags[33]{};                               //009307f0..00930870
    static std::uint32_t s_postfxInstances = 0;                            //00930874
    static std::uint8_t s_reloadHdr = 0;                                   //009a1254
    //009a14a8 is the render-modules container's +0x20 pipeline word (container 009a1488): PostFX stores its
    //renderer there and 00696e24 dispatches the whole frame through it, so the cell must alias that field.
    static_assert(offsetof(NativeGameRenderModules, pipeline) == 0x20);
    NativeGamePostFXRenderer*& s_activePostFxRenderer = reinterpret_cast<NativeGamePostFXRenderer*&>(s_renderModules.pipeline);
    auto& hostMath = ComposeHostMathProvider(processFoundation.MathCpuClassification());
    static GamePostFXServices s_postFx(
        NativeGamePostFXState{s_postfxOwner, s_postfxInitialized, s_postfxFilename, s_postfxModule,
            s_postfxGaussian, s_postfxHorizontalOffsets, s_postfxHorizontalWeights,
            s_postfxVerticalOffsets, s_postfxVerticalWeights, s_postfxTags, s_postfxInstances,
            s_camera, s_hdr, reinterpret_cast<NativeGameWaterRenderer*&>(s_sceneRenderGate),
            GameModeServices::Required().state.mode, s_wire, s_reloadHdr, s_activePostFxRenderer,
            s_renderModules, s_video.Driver().current,
            s_carModelVisual.MeshServices().defaultColorTransform},
        processFoundation.Bridge(), processFoundation.IniFiles(), s_movies.Textures(),
        s_shaderLibrary.Names(), hostMath, processFoundation.Exits());
    s_postFx.Activate();
    //The three PostFX gaussian kernels use this owner and the shared quad buffer cells.
    static dagor_native::dx9::VertexBufferRecord* s_gaussianVertices = nullptr; //00934e50
    static std::int32_t s_gaussianReferences = 0;                              //00934e54
    static std::int32_t s_gaussianVertexProgram = -1;                          //0092b770, PE -1
    static GameGaussianServices s_gaussian(
        NativeGameGaussianState{s_postfxGaussian, s_gaussianVertices, s_gaussianReferences,
            s_gaussianVertexProgram},
        processFoundation.Bridge(), s_video.Driver().current);
    s_gaussian.Activate();
    //HDR owner scalar cells, borrowed by the HDR constructor 00654914 that PostFX
    //initialization runs (the owner object itself is allocated there into s_hdr).
    static float s_hdrMaxEmission = 1.0e10f;                         //0092b5ec
    static float s_hdrAdaptation[4] = {1.0f, 1.0f, 1.0f, 1.0f};      //0092b658..64
    static float s_hdrMeasured[4] = {1.0f, 1.0f, 1.0f, 1.0f};        //0092b668..74
    static char s_hdrDiagnosticText[0x400]{};                        //00934980 process scratch
    static GameHdrWaterServices s_hdrWater(
        NativeGameHdrWaterState{s_hdrMaxEmission, s_hdrAdaptation, s_hdrMeasured, s_hdrDiagnosticText},
        processFoundation, s_textureResources.DecodingRuntime());
    s_hdrWater.Activate();
    InitializeGamePostFXStatics(); //0042883c, process static initializer

    static GameApplicationFrameState frameState{
        s_deferred,
        s_receiver,
        s_legacyVideo,
        s_legacyVideoActive,
        s_overlay,
        s_renderModules,
        s_hdr,
        s_lastTick,
        s_fpsMilliseconds,
        s_fpsFrames,
        s_averageFps,
        s_minimumFps,
        s_maximumFps,
        s_lastRenderTick,
        s_updateCycles,
        s_frameCount,
        s_totalFrameMilliseconds,
        s_gameMilliseconds,
        s_presented,
        s_wire,
        s_statistics,
        s_screenshot,
        s_cubeScreenshot,
        s_resetClock,
        s_screenshotCounter,
        s_cubeScreenshotCounter,
        s_screenshotJpegQuality,
        s_camera
    };

    static dagor_native::dx9::DeviceResetClient s_presentationReset{&presentationResetMethods};
    static dagor_native::dx9::DeviceResetClient* s_resetClient = &s_presentationReset;
    static dagor_native::dx9::VideoDeviceRecovery s_deviceRecovery{
        s_video.Driver().current,
        s_shaderState,
        s_resetClient
    };

    static std::uint8_t s_pumpEnabled = 1;
    static std::uint8_t s_sleepWhenInactive = 0;
    static dagor_native::dx9::VideoWindowMessage s_windowMessage{};
    static dagor_native::dx9::Win32VideoMessagePlatform s_msgPlatform;
    static dagor_native::dx9::VideoMessagePump s_messagePump{
        s_pumpEnabled,
        s_sleepWhenInactive,
        s_windowState.active,
        s_windowMessage,
        s_msgPlatform,
        processFoundation.Diagnostics(),
        s_loadingRuntime
    };

    static void* s_additionalClass = nullptr;
    static input::WindowInputAcquisition s_inputAcquisition{
        s_input.Classes(),
        s_additionalClass,
        nullptr
    };

    static input::WindowMessageHooks s_messageHooks{};
    static input::WindowCloseClient* s_closeClient = nullptr;
    static input::ApplicationWindowRuntime s_windowRuntime{
        s_windowState,
        s_input.Windows(),
        s_messageHooks,
        s_inputAcquisition,
        s_video.Driver().current,
        s_closeClient,
        processFoundation.Clock(),
        processFoundation.Time(),
        s_windowPlatform,
        &processFoundation.Diagnostics(),
        [](void* ctx, std::int32_t code) {
            // A window close must drain the same native exits as WinMain;
            // EngineDiagnostics::Exit's platform ExitProcess bypasses them.
            (void)ctx;
            //The video/window module can emitWM_DESTROY during this same
            //shutdown. It must not recursively enter the module registry.
            if (!processExitInProgress) FinishReturnedLrcApplication(code);
        }
    };

    LrcLog("[LRC_MAIN 13] Creating & activating s_frameServices...\n");
    static GameApplicationFrameServices s_frameServices(
        frameState,
        processFoundation,
        s_input,
        s_video,
        s_deviceRecovery,
        s_messagePump,
        s_windowRuntime,
        s_consoleState
    );
    s_frameServices.Activate();
    s_gui.BindFrameReceiver(s_receiver);
    static GameProcessStartupProgress s_progress(s_frameServices);
    s_progress.Initialize();
    startupProgress = &s_progress;

    LrcLog("[LRC_MAIN 14] Connecting video frame services...\n");
    static dagor_native::dx9::VideoFrameServices s_videoFrameServices{
        s_deviceRecovery,
        s_messagePump,
        nullptr,
        nullptr
    };
    dagor_native::dx9::ConnectVideoFrameServices(s_video.VideoModule(), s_videoFrameServices);

    // 12. GameApplicationStartupServices
    LrcLog("[LRC_MAIN 15] Creating startupServices...\n");
    static GameApplicationStartupServices startupServices(
        state,
        bindings,
        engineServices,
        guiServices,
        processFoundation.Bridge(),
        processFoundation.IniFiles(),
        s_resources,
        s_localization,
        processFoundation.Modules(),
        processFoundation.Clock(),
        processFoundation.Time(),
        processFoundation.Lifecycle(),
        processFoundation.Exits(),
        s_input.Registration(),
        s_appStartup,
        s_input.Windows(),
        s_input.DirectInput(),
        s_deviceWindow,
        s_windowState,
        s_windowText,
        s_consoleState,
        s_consoleFormat
    );
    LrcLog("[LRC_MAIN 16] Activating startupServices...\n");
    startupServices.Activate();
    startupServices.InitializeModuleRecords();
    startupServices.InitializeUids();
    track_storage::Initialize(s_sceneName, true);
    track_storage::Initialize(s_sceneConfig, true);

    //Scene loading owner: original InitializeScene 0042f328 and its Engine boundary.
    //The engine implements only what the original executes for Moscow (see
    //tools/trace/FINDINGS_20261011.md); each cell is the single relocated original cell
    //and takes its initial value from the pinned PE image.
    static float s_nearPlane = 0.02f;                 //0092cffc, PE 3ca3d70a
    static float s_farPlane = 1600.0f;                //0092cfec, PE 44c80000
    static std::uint8_t s_sceneShadowPolicy = 0;      //00934848, shared with the physical runtime
    static std::uint8_t s_configuredFog = 0;          //00930a70
    static std::uint8_t s_effectPluginsPending = 1;   //0092a664, PE 1
    static NativeScoreString s_sunFlareFilename{};    //00930a74, InitializeStorage binds the allocator
    static std::uint8_t s_scenePhysicsEnabled = 0;    //00930a84
    static std::uint8_t s_sceneSideLights = 1;        //0092a77c, PE 1
    static void* s_sceneSectors = nullptr;            //00930a88
    static foundation::IniSection s_emptyIniSection;  //009b5638
    static NativeScoreString s_cameraDiagnostic{};    //009a1e30
    static NativeGameSceneFlares* s_flarePrimary = nullptr;   //009a1534
    static NativeGameSceneFlares* s_flareSecondary = nullptr; //009a1538
    static GameSceneFlareServices s_sceneFlares(
        NativeGameSceneFlareState{s_flarePrimary, s_flareSecondary, s_camera, canonicalWorldIdentity,
            s_video.Driver().current, s_fogPipeline, s_debugSwapRedBlue},
        processFoundation, s_movies.Textures(), s_portalVisibility.Services());
    s_sceneFlares.Activate();
    static GameSceneEffectResources s_effectOwners(s_resources, s_textureResources,
        s_actorEngine, s_carModelVisual, s_shaderLibrary);
    sceneEffects = &s_effectOwners;
    static GameProcessSceneLoadingEngine s_sceneLoadingEngine(s_binaryDumpResources, s_streamingEnvironmentData,
        s_streamingEnvironment, s_physicalObjects, s_effectOwners, s_farPlane, s_lensFlareCount, s_lensFlareRenderer);
    static GameApplicationSceneLoadingServices s_sceneLoading(
        GameApplicationSceneLoadingState{
            s_sceneShadowPolicy, s_configuredFog, s_effectPluginsPending, s_rendererFlags, s_nearPlane,
            s_transparentBigRadius, s_opaqueBigRadius,               //0092b5a0/a4
            s_transparentBigVisibility, s_opaqueBigVisibility,       //0092b5a8/ac
            s_transparentSmallRadius, s_opaqueSmallRadius,           //0093484c/50
            s_transparentSmallVisibility, s_opaqueSmallVisibility,   //0092b5b0/b4
            s_farClipRange, s_sceneOrderedSecondPolicy, s_sunFlareFilename, s_scenePhysicsEnabled,
            s_sceneSideLights, s_sceneSectors,
            reinterpret_cast<NativeScoreTransform&>(s_shaderMatrices.identity),
            s_emptyIniSection, s_cameraDiagnostic},
        startupServices, s_applicationSceneEngine.Scene(), s_applicationWorldServices,
        s_sceneLoadingEngine, s_shaderMaterials.Functions(), s_effectOwners.Factories(),
        s_effectOwners.CollisionEffects(), s_screenLog.Log());
    s_sceneLoading.Activate();
    s_sceneLoading.InitializeStorage();

    //Car viewer orbit and new-game preview camera share the orbit pointer 009325e0 and the
    //perspective/FOV cells; both statics are process static initializers (00536d1c/005370fc).
    //Contact events (impulse scale 009316a4, impact sounds 009314f0..f8) and actors. The mode
    //object 00931ec0 is the contact-state dispatcher; the actor Tab 009306a8 is the SAME cell
    //Particles uses for scene explosions (identical native table layout). They precede the
    //other static initializers because particle/spark/preview releases resolve the actors.
    static ScoreNativeTable<NativeGameParticleSceneEntity*> s_sceneExplosions{};
    static float s_contactImpulseScale = 0;
    static NativeScoreImpactSound* s_impactSounds[3]{};
    static ScoreContactServices s_contacts(
        reinterpret_cast<NativeScoreContactState*&>(GameModeServices::Required().state.mode),
        s_contactImpulseScale, s_physicalControls.CurrentVehicle(), s_impactSounds);
    s_contacts.Activate();
    static std::uint32_t s_actorLeafClassId = 0; //009306b8
    static GamePlayerActorServices s_playerActors(s_contacts,
        reinterpret_cast<ScoreNativeTable<NativeGamePlayerActor*>&>(s_sceneExplosions),
        GameModeServices::Required().state.random, s_actorLeafClassId);
    s_playerActors.Activate();

    static NativeCarViewerOrbit* s_carViewerOrbit = nullptr; //009325e0
    static float s_psiMinimumSentinel = 0, s_psiMaximumSentinel = 0; //009325e8/ec
    static float& s_perspectiveScale = racePerspectiveScale; //92d358, PE 3fa66666
    static float& s_projectionHalfFov = raceProjection.get<float, 0x4>(); //9a1f84
    static std::uint32_t s_carViewerStaticWord = 0;  //009325e4
    static std::uint8_t s_carViewerDebug = 0;        //009325f0
    static std::uint32_t s_carViewerWords[27]{};     //009325f4..0093265c
    static GameCarViewerServices s_carViewerServices(
        NativeCarViewerState{s_carViewerOrbit, s_psiMinimumSentinel, s_psiMaximumSentinel,
            s_perspectiveScale, s_projectionHalfFov, s_carViewerStaticWord, s_carViewerDebug,
            s_carViewerWords},
        processFoundation.Bridge(), processFoundation.IniFiles(), hostMath, s_screenLog.Log());
    s_carViewerServices.Activate();
    InitializeCarViewerStatics();
    static NativeNewGamePreviewObject* s_previewObject = nullptr;          //00932660
    static NativeNewGamePreviewPosition* s_previewPosition = nullptr;      //00932664
    static std::uint8_t s_previewCarSelect = 0;                            //00932668
    static NativeScoreVector s_previewCurrent{}, s_previewDestination{};   //0093266c/00932678
    static NativeScoreString s_previewMenu{};                              //00932684
    static float s_previewMovementSpeed = 3.0f;                            //0092ad48, PE 40400000
    static float s_previewCameraScale = 0;                                 //00932694
    static NativeScoreTransform s_previewCameraTransform{};                //00932698
    static std::uint8_t s_previewCameraAvailable = 0;                      //009326c8
    static std::uint32_t s_previewWords[27]{};                             //009326cc..00932734
    static NativeNewGamePreviewPosition*& s_previewScratchPosition = raceFrame.get<NativeNewGamePreviewPosition*, 0x30>(); //9a1e40
    static NativeNewGamePreviewObject* s_previewWorldObject = nullptr;     //00931890
    static GameNewGamePreviewServices s_newGamePreview(
        NativeNewGamePreviewState{s_previewObject, s_previewPosition, s_previewCarSelect, s_previewCurrent,
            s_previewDestination, s_previewMenu, s_carViewerOrbit, s_previewMovementSpeed,
            s_previewCameraScale, s_previewCameraTransform, s_previewCameraAvailable, s_previewWords,
            s_previewScratchPosition, s_previewWorldObject},
        processFoundation.Bridge());
    s_newGamePreview.Activate();
    InitializeNewGamePreviewStatics();

    //Spark trails: storage 00930428..0093056b, vertex channels 0092a5d8 and texture id 0092a5fc
    //(PE values), shared random word 0092d8f4. InitializeGameSparkTrailsCRT is 00419de0.
    static NativeGameSparkStorage s_sparkStorage{};
    static dagor_native::shaders::ShaderVertexChannel s_sparkChannels[3]{
        {{0x20000, 0, 0}}, {{0x40000, 2, 0}}, {{0x10000, 3, 0}}};
    static std::int32_t s_sparkTextureId = -1;
    static GameSparkTrailsServices s_sparkTrails(
        NativeGameSparkState{s_sparkStorage, GameModeServices::Required().state.random, s_camera,
            s_sparkChannels, s_sparkTextureId},
        processFoundation.Bridge(), s_renderBatchServices, s_movies.Textures(),
        s_shaderLibrary.Names(), processFoundation.Exits());
    s_sparkTrails.Activate();
    InitializeGameSparkTrailsCRT();

    //Continuous particles: storage 009302e4..00930427, texture ids 0092a57c/80 and vertex
    //channels 0092a584 (PE values), scene explosion Tab 009306a8; shared LCG 0092d8f4.
    static NativeGameParticleStorage s_particleStorage{};
    static dagor_native::shaders::ShaderVertexChannel s_particleChannels[3]{
        {{0x20000, 0, 0}}, {{0x40000, 2, 0}}, {{0x10000, 3, 0}}};
    static std::int32_t s_flameTexture = -1, s_smokeTexture = -1;
    static GameParticleServices s_particleServices(
        NativeGameParticleState{s_particleStorage, GameModeServices::Required().state.random, s_camera,
            reinterpret_cast<NativeScoreTransform&>(s_shaderMatrices.identity), s_particleChannels,
            s_flameTexture, s_smokeTexture, s_sceneExplosions},
        processFoundation.Bridge(), s_movies.Textures(), s_shaderLibrary.Names());
    s_particleServices.Activate();
    InitializeGameParticlesCRT();

    //Car dynamics measurement storage 00931a80..00931b5b; physical mode 0092a768 is the
    //physics owner's cell (PE 4).
    //Score gameplay context 00931bc4..00931e1c: parameters, player parameters (lazy guard
    //00931e18), hud table 00931c58 and the gameplay services. Race registry is the sole
    //track catalog; telemetry is the replay owner, collisions the vehicle-reset owner,
    //Lua the menu VM global 009323dc, roads the sole road registry.
    static ScoreParameters s_scoreParameters(*processFoundation.Bridge().RequiredScoreAllocator());
    static GamePlayerParameters s_gamePlayerParameters{};
    static std::uint8_t s_playerParametersInitialized = 0;
    static ScoreScriptBridge s_scoreScripts(GameMenuServices::Required().state.controller.lua);
    static auto& s_scoreHud = raceScoreHud.get<ScoreHudTable, 0x8>();
    s_scoreHud.initialize(processFoundation.Bridge().RequiredScoreAllocator());
    static ScoreVehicleResetServices s_vehicleResets(vehicleResetState, s_replayServices);
    static ScoreAwardScratch s_scoreAwardScratch{};
    static ScoreGameplayContext s_scoreContext(s_scoreParameters, s_gamePlayerParameters,
        s_playerParametersInitialized, NativeTrackCatalog(), s_scoreScripts, s_scoreHud,
        s_replayServices, s_vehicleResets, s_roadGeometry.Geometry(), s_screenLog.Log(),
        s_localization, s_scoreAwardScratch);
    s_scoreContext.Activate();
    static GameProcessPhysicalSceneActivation s_physicalSceneActivation(processFoundation,
        s_physicalControls, s_physicsProcess, s_input, s_physicalSceneInput,
        s_physicalSceneEnvironmentReads, s_cameraGate,
        raceDarkResetBits, s_scoreParameters);
    s_physicalSceneActivation.ActivateBindings();

    //Scene reflection textures (reftex): cells 0092a624..30 (PE 1.0f,-1,-1,1), scratch 00930878..8f.
    static float s_reflectionSmoothing = 1.0f;
    static std::int32_t s_reflectionShaderVariable = -1, s_reflectionTextureId = -1;
    static std::uint8_t s_reflectionForcePlane = 1, s_reflectionScratchInitialized = 0;
    static dagor_native::dx9::Texture2DRecord* s_reflectionTexture = nullptr;
    static ScoreNativeTable<NativeScoreVector> s_reflectionPlanePoints{};
    static GameReflectionServices s_reflectionServices(
        NativeGameReflectionState{s_reflectionSmoothing, s_reflectionShaderVariable, s_reflectionTextureId,
            s_reflectionForcePlane, s_reflectionScratchInitialized, s_reflectionTexture,
            s_reflectionPlanePoints, s_registeredVehicles, GameModeServices::Required().state.mode,
            s_camera, s_renderModules, s_video.Driver().current},
        processFoundation.Bridge(), s_movies.Textures(), s_shaderLibrary.Names(), s_shaderLibrary.Globals(),
        s_sceneFlares, processFoundation.Exits());
    s_reflectionServices.Activate();

    //Minimap traffic records come from the real native GameTraffic host.
    static GameNativeMinimapTraffic s_minimapTraffic;
    static auto& s_minimapWidth = raceMinimap.get<float>();
    static auto& s_minimapHeight = raceMinimap.get<float, 0x4>();
    static auto& s_minimapOriginX = raceMinimap.get<float, 0x8>();
    static auto& s_minimapOriginZ = raceMinimap.get<float, 0xc>();
    static auto& s_minimapName = raceMinimap.get<NativeScoreString, 0x10>();
    track_storage::Initialize(s_minimapName, true); //captured string allocator like the scene names
    static auto& s_minimapDefaultMinimumScale = raceMinimap.get<float, 0x20>();
    static auto& s_minimapDefaultMaximumScale = raceMinimap.get<float, 0x24>();
    static auto& s_minimapCurrent = raceMinimap.get<NativeMinimapRecord*, 0x48>();
    s_gui.ComposeLifeBar();
    s_gui.ComposeMinimap(NativeMinimapState{s_minimapWidth, s_minimapHeight, s_minimapOriginX,
        s_minimapOriginZ, s_minimapName, s_minimapDefaultMinimumScale, s_minimapDefaultMaximumScale,
        s_minimapCurrent}, s_minimapTraffic, processFoundation.MathCpuClassification());

    //AI strategy cells (road/jump markup caches 00930f20..), brake constants 00930dec/f0,
    //0092a6c0 (PE 80 km/h as float) and the state-name literals at 008fc300..24 (PE pointers).
    static std::uint32_t s_aiRoadMarkupControl = 0, s_aiRoadMarkupDisplay = 1;
    static NativeAIRoadMarkupCache s_aiRoadMarkup{};
    static NativeAIJumpMarkupCache s_aiJumpMarkup{};
    static float s_aiBrakeLookupStart = 0, s_aiBrakeLookupEnd = 0;
    static float s_aiBrakeMaximumSpeed = 22.222223f;
    static float& s_aiCell9315e0 = raceControls.get<float>(); //canonical nitro_cost shared with physical controls
    static float& s_aiCell93166c = raceControls.get<float, 0x8c>();
    static float s_aiCell9315e4 = 0, s_aiCell931600 = 0,
        s_aiCell9316bc = 0, s_aiCell9316c8 = 0;
    static const char* s_aiTwoWheel = "two_wheel"; static const char* s_aiBrakedOverturn = "braked_overturn";
    static const char* s_aiFlyRotate = "fly_rotate"; static const char* s_aiTurbo = "turbo";
    static const char* s_aiAirAutoAdjust = "air_auto_adjust"; static const char* s_aiAttack1 = "attack1";
    static const char* s_aiAttack2 = "attack2"; static const char* s_aiShockWave = "shock_wave";
    static GameAIStrategyServices s_aiStrategy(NativeAIStrategyState{
        s_aiRoadMarkupControl, s_aiRoadMarkupDisplay, s_aiRoadMarkup, s_aiJumpMarkup,
        s_aiBrakeLookupStart, s_aiBrakeLookupEnd, s_aiBrakeMaximumSpeed, s_aiCell9315e0, s_aiCell9315e4,
        s_aiCell931600, s_aiCell93166c, s_aiCell9316bc, s_aiCell9316c8, s_aiTwoWheel, s_aiBrakedOverturn,
        s_aiFlyRotate, s_aiTurbo, s_aiAirAutoAdjust, s_aiAttack1, s_aiAttack2, s_aiShockWave});
    s_aiStrategy.Activate();
    InitializeAIBehaviorRoadCaches(); //0045c824/0045c908 process static initializer

    //AI player owner: console command dispatcher 0067d8c8 over the sole processor registry, the
    //scene gate 00931420 and the native GameTraffic proximity query00405b30.
    static console::CommandDispatcher s_consoleCommands(s_consoleProcessors, s_tempArrays,
        console::Output{nullptr,
            [](void*, const char* text) { console::PrintConsole(s_consoleState, s_consoleFormat, "%s", text); },
            [](void*, const char* format, const char* argument) {
                console::PrintConsole(s_consoleState, s_consoleFormat, format, argument); }});
    static GameNativeAITraffic s_aiTraffic;
    static std::uint8_t s_aiEnabled = 1;                   //0092a6c4, PE 1
    static std::int32_t s_aiSharedReferences = 0;          //00930e74
    static NativeAISharedState* s_aiSharedState = nullptr; //00930e78
    static std::uint8_t s_aiChoiceFlags = 0;               //00930e84
    static float s_aiChoiceMinimum = 0, s_aiChoiceMaximum = 0, s_aiChoiceSearchLimit = 0; //00930e88/8c/b0
    static GameAIPlayerServices s_aiPlayerServices(NativeGameAIPlayerState{s_aiEnabled, s_aiSharedReferences,
        s_aiSharedState, s_cameraGate.Native(), s_aiChoiceFlags, s_aiChoiceMinimum, s_aiChoiceMaximum,
        s_aiChoiceSearchLimit}, s_consoleCommands, s_aiTraffic);
    s_aiPlayerServices.Activate();

    //Console controls for the fly scene (history 0067d074.., slide speed 0092cfe0 PE 1400). The
    //renderer visibility callbacks belong to the console renderer, which is not composed.
    static auto& s_consoleHistoryCommands = raceConsole.get<console::ConsoleStringArray, 0x4>();
    s_consoleHistoryCommands.strings = {};
    s_consoleHistoryCommands.allocator = &processFoundation.ScoreBackend();
    static auto& s_consoleHistoryCursor = raceConsoleHistoryCursor;
    static auto& s_consoleSlideSpeed = raceConsoleSlideSpeed;
    static console::ConsoleHistoryContext s_consoleHistory{s_consoleHistoryCommands, s_consoleHistoryCursor,
        processFoundation.StringBackendCell(), &processFoundation,
        [](void* p) -> foundation::ContainerAllocator& {return static_cast<GameProcessFoundation*>(p)->StringBackend();}};
    static console::ConsoleControlsContext s_consoleControls{s_consoleState, s_consoleHistory, s_consoleSlideSpeed,
        processFoundation.IniFiles(), processFoundation.Bridge().FormatWorkspace(),
        console::ConsoleVisibilityApi{nullptr,
            [](void*, console::ConsoleDisplayTarget*) -> std::uint32_t {
                throw std::logic_error("Console renderer visibility (006f..) is not composed"); },
            [](void*, console::ConsoleDisplayTarget*) -> std::uint32_t {
                throw std::logic_error("Console renderer visibility is not composed"); },
            [](void*, console::ConsoleDisplayTarget*) -> std::uint32_t {
                throw std::logic_error("Console renderer visibility is not composed"); }}};
    s_gui.ComposeConsole(s_consoleState,s_consoleHistory,s_consoleControls,s_consoleCommands);
    static GameConsoleBuiltins s_consoleBuiltins(processFoundation,s_consoleBindings,
        s_consoleControls,s_consoleFormat,s_tempArrays);
    static GameApplicationConsoleHost s_applicationConsoleHost(processFoundation, s_video,
        s_frameServices, s_movies, s_sceneShadowPolicy, s_consoleProcessors, s_consoleCommands,
        s_tempArrays, s_consoleFormat, FinishReturnedLrcApplication);
    s_applicationConsole = &s_applicationConsoleHost;
    //Fly scene registry 009a1a54..70 (movement parameters PE 0092d2e8..0c); also the scene registry
    //that RegisterPhysicalScene (006d21d4) appends to.
    static NativeGameFlyScene* s_flyScene = nullptr;                          //009a1a54
    static ScoreNativeTable<NativeReplaySceneActivation*> s_sceneRegistry{};   //009a1a58
    static NativeReplaySceneActivation* s_previousScene = nullptr;            //009a1a6c
    static foundation::ModuleRecord* s_flyModule = nullptr;                   //009a1a70
    static float s_flyMovement[10] = {0.01f, 0.01f, 0.5f, 0.15f, 0.5f, 0.15f, 0.04f, 0.5f, 0.95f, 0.1f};
    s_sceneRegistry.initialize(processFoundation.Bridge().ScoreAllocator());
    static GameFlySceneServices s_flyServices(
        GameFlySceneState{s_flyScene, s_sceneRegistry, s_previousScene, s_flyModule, s_flyMovement},
        processFoundation.Bridge(), processFoundation.Modules(), s_shortcutCreation, s_consoleControls, s_camera);
    s_flyServices.Activate();
    flyScene = &s_flyServices;

    //HUD owner (0093237c..009323b3, timing 009a1a40); InitializeGameHudState is 00521a5c.
    static auto& s_hudSelectedVehicle = raceHud.get<NativeScoreVehicle*, 0xc>();
    static auto& s_hudSortedPlayers = raceHud.get<ScoreNativeTable<NativeScorePlayer*>, 0x10>();
    static auto& s_hudPreviousSpeedLimitTries = raceHud.get<std::int32_t, 0x20>();
    static auto& s_hudClassKeys = raceHud.get<std::uint32_t[8], 0x24>();
    static auto& s_hudScriptReloadAllowed = raceHud.get<std::uint8_t, 0x74>();
    static auto& s_hudTiming = raceSceneTiming.get<NativeHudSceneTiming*, 0x20>();
    static GameHudServices s_hudServices(NativeGameHudState{s_hudSelectedVehicle, s_hudSortedPlayers,
        s_hudPreviousSpeedLimitTries, s_hudClassKeys, s_hudScriptReloadAllowed, s_hudTiming},
        processFoundation.Exits());
    s_hudServices.Activate();
    InitializeGameHudState();

    //Physical scene registration and HUD hooks used by InitializePhysicalControls (004aa820).
    struct PhysicalControlScene final:GamePhysicalControlSceneServices {
        NativePhysicalSceneStorage& scene; std::uint8_t& newGui;
        PhysicalControlScene(NativePhysicalSceneStorage& s, std::uint8_t& n):scene(s),newGui(n) {}
        void RegisterPhysicalScene() override { //006d21d4 over the canonical scene 00931460
            RegisterGameScene(reinterpret_cast<NativeReplaySceneActivation*>(&scene)); }
        std::uint8_t HudEnabled() const override { return newGui; } //0092a674
        std::int32_t GameMode() const override {
            auto* mode = GameModeServices::Required().state.mode; return mode->methods->current(mode); }
        void SelectHudVehicle(NativeScoreVehicle* vehicle) override { SelectGameHudVehicle(vehicle); }
        void LoadHudMenu() override { LoadGameHudMenu(); }
    };
    static PhysicalControlScene s_physicalControlScene(s_physicalControls.SceneStorage(), s_newGui);
    s_physicalControls.BindSceneServices(s_physicalControlScene);

    //Vehicle physical dispatch runtime: its discontiguous cells (PE values copied) plus the
    //canonical owners it must share (ground registry, car network, physics settings, score
    //parameters, AI cell 009315e0, camera scene gate, current vehicle, scene shadow policy).
    static NativeVehicleGroundMeshClone* s_groundGatherClone = nullptr;           //009b7514
    static const NativeScoreBoundingBox* s_groundGatherBounds = nullptr;          //009b7518
    static NativeGroundTriangleBounds* s_groundGatherTriangleBounds = nullptr;    //009b751c
    static float s_field0092a730 = 1.0f;
    static std::int32_t s_collisionIterationLimit = 1;                            //0092a754
    static std::uint32_t s_collisionRandom = 0x4fc1c302u;                         //0092a758
    static float s_shadowHeightOffset = 0.1f;                                     //0092a634
    static std::int32_t s_shadowTextureIds[3] = {-1, -1, -1};                     //0092a638/3c/40
    static std::uint8_t s_shadowClipFlags = 0, s_shadowEnabled = 0;               //009308c0/00930940
    static NativePhysicalShadowVertex s_shadowTriangle[3]{};                      //009308e0
    static dagor_native::dx9::TextureResourceRecord* s_shadowTextures[3]{};       //00930944/48/4c
    static dagor_native::dx9::VertexBufferRecord* s_shadowVertexBuffer = nullptr; //00930950
    static ScoreNativeTable<NativePhysicalShadowVertex> s_shadowDeferred{};       //00930954
    static float s_field0092a774 = 0; { const std::uint32_t bits = 0x2edbe6feu; std::memcpy(&s_field0092a774, &bits, 4); }
    static std::uint32_t& s_resetForDark = raceDarkResetBits; //92a780, PE 2.0f bits
    static float& s_adrenalinMaximum = raceNitro[0]; //0092a784, PE 1.0f
    static float& s_adrenalinDrain = raceNitro[3];  //0092a790, PE 0.01f
    static float& s_field0092a794 = raceNitro[4];   //0092a794, PE 1.0f
    static float s_wheelRenderDistance = 100.0f;                                  //0092a7d0
    static NativeGarageSceneNode* s_nitroNode = nullptr;                          //00930fcc
    static float s_nitroScaleRanges[4]{};                                         //00930fd0..dc
    static auto& s_effectCounter = raceFactories.get<std::int32_t, 0x70>(); //canonical shared effect counters
    static std::uint8_t s_physicalDebugGeometry = 0;                              //00931304
    static NativePhysicalContactScratch s_firstContact{}, s_secondContact{};      //00931320/00931380
    static std::int32_t (&s_physicalInputCodes)[2] = raceVehiclePhysics.get<std::int32_t[2], 0x230>(); //931530/34
    static std::uint8_t s_renderSuppressed = 0;                                   //009317ec
    static auto& s_field009317f0 = raceEffects.get<std::uint32_t, 0xd0>();
    auto physicsScene = s_physicsProcess.SceneSettings();
    static GameVehiclePhysicalRuntime s_vehiclePhysical(
        NativePhysicalRuntimeState{s_scenePreparation.GroundRegistry(), s_groundGatherClone,
            s_groundGatherBounds, s_groundGatherTriangleBounds, s_field0092a730, s_collisionIterationLimit,
            s_collisionRandom, s_perspectiveScale, s_projectionHalfFov,
            NativePhysicalShadowState{s_shadowHeightOffset, s_shadowTextureIds[0], s_shadowTextureIds[1],
                s_shadowTextureIds[2], s_shadowClipFlags, s_shadowTriangle, s_shadowEnabled,
                s_shadowTextures[0], s_shadowTextures[1], s_shadowTextures[2], s_shadowVertexBuffer,
                s_shadowDeferred, s_fogColor},
            s_carNetwork.Network(), s_carNetwork.Metadata(), s_field0092a774, s_resetForDark,
            s_adrenalinMaximum, s_adrenalinDrain, s_field0092a794, s_wheelRenderDistance,
            s_scoreParameters.skid.skid_threshold, s_nitroNode, s_nitroScaleRanges, s_effectCounter,
            s_physicsProcess.Gravity(), s_physicalDebugGeometry, s_firstContact, s_secondContact,
            s_cameraGate.Native(), s_physicalInputCodes, s_physicalControls.SceneStorage().sceneContext,
            s_aiCell9315e0, physicsScene.explosionValues, physicsScene.explosionOffset,
            physicsScene.explosionMassScale, s_renderSuppressed, s_field009317f0,
            s_physicalControls.CurrentVehicle(), s_wheelEffects.Renderer(), s_sceneShadowPolicy},
        s_physicsProcess.World(), s_physicsProcess.Controls(), s_vehicleFactory.Factory(),
        s_vehicleLighting.Scene(), s_wheelEffects.Effects(), s_cubemap.Services(),
        s_applicationSceneEngine.Scene(), s_scenePreparation.Materials());
    s_vehiclePhysical.Activate();vehiclePhysical=&s_vehiclePhysical;

    //Full scene shadow owner (0066af2c/0066b664/0066d6c8): borrowed by every streamed city scene. It shares the
    //0xa8 renderer cell and the foundation/material/cache owners of the already active renderer leaf.
    static std::uint8_t& s_shadowScratchInitialized = raceSceneShadows.get<std::uint8_t>();
    static ScoreNativeTable<NativeGameSceneShadowSourceGeometry*>& s_shadowScratch =
        raceSceneShadows.get<ScoreNativeTable<NativeGameSceneShadowSourceGeometry*>, 0x4>();
    static GameSceneShadowServices s_sceneShadows(
        NativeGameSceneShadowState{s_shadowScratchInitialized, s_shadowScratch, s_cityShadowRenderer.RendererCell()},
        processFoundation, s_applicationWorldServices, s_vehiclePhysical,
        s_cityShadowRenderer.RenderCache(), s_cityShadowRenderer.Materials());
    s_sceneShadows.Activate();sceneShadows=&s_sceneShadows;
    LrcLog("[STARTUP] Scene shadow owner active\n");

    //Module bodies (once/create_cars/latest/racers, 0042f2f4..004350c8). The bindings stay the
    //menu-boot registrations above; this owner supplies the Required() callbacks EnterGame and
    //scene restart use. Ordinary replay uses the original scene storage at 009320c0.
    static NativeReplaySceneActivation& s_replaySceneStorage = raceReplay.get<NativeReplaySceneActivation, 0x20>(); //9320c0
    static std::uint8_t& s_localReplayFlag = raceSmartMode; //92ab64
    static GameApplicationModules s_applicationModules(
        GameApplicationModuleState{s_diagnosticEnvironment,
            NativeReplaySceneState{GameModeServices::Required().state.currentScene, s_replaySceneStorage,
                s_cameraGate.Native(), s_localReplayFlag},
            s_physicalControls.CurrentVehicle(),
            reinterpret_cast<NativeReplaySceneActivation&>(s_physicalControls.SceneStorage())},
        processFoundation, s_scenePreparation.Materials(), s_scenePreparation.MaterialServices(),
        s_menuGame.Audio(), GameCommandLineReplayWorld());
    s_applicationModules.Activate();

    //Vehicle effect owner (prototypes 009a1a00, world records 009a1880, manager 009a1890); the menu scenes already use it.
    //Its manager dispatch table 009fdc80 is the lifted original table.
    static auto& s_effectWorld = raceVehicleEffects.get<ScoreNativeTable<NativeVehicleEffectWorldRecord>>();
    if (!s_effectWorld.allocator) s_effectWorld.initialize(processFoundation.Bridge().Manager2Allocator());
    static GameVehicleEffectServices s_vehicleEffects(NativeVehicleEffectState{s_vehicleEffectPrototypes.Groups(), s_effectWorld,
        raceVehicleEffects.get<NativeVehicleEffectManager*, 0x10>(),
        *reinterpret_cast<const NativeVehicleEffectManagerMethods*>(lrcVt_009fdc80)}, GameFoundationBridge::Required());
    s_vehicleEffects.Activate();

    //Game shop Lua owner: the garage scripts (shop.*) read it. All cells live at their original addresses.
    static auto& s_vinylFilename = raceVinyls.get<const char*, 0xc>();
    if (!s_vinylFilename) s_vinylFilename = "resources/Vinyls/Vinyls.blk"; //same string as PTR0092a6bc (009c3d34)
    static foundation::DataBlock s_shopVinylBlock;
    static GameLazyConfiguration s_shopVinyls{s_vinylFilename, raceVinyls.get<std::uint8_t, 0x10>(), s_shopVinylBlock};
    static auto& s_shopVinylChanges = raceShop.get<ScoreNativeTable<NativeShopVinylChange>, 0x30>();
    if (!s_shopVinylChanges.allocator) s_shopVinylChanges.initialize(processFoundation.Bridge().ScoreAllocator());
    static auto& s_shopVinylPreview = raceShop.get<NativeShopVinylChange>();
    // Original static constructor 00533CE3..00533D67 captures the string
    // allocator in both preview buffers before shop_previewVinyl writes them.
    if (!s_shopVinylPreview.name.allocator) track_storage::Initialize(s_shopVinylPreview.name, true);
    if (!s_shopVinylPreview.previousName.allocator) track_storage::Initialize(s_shopVinylPreview.previousName, true);
    static GameShopLuaServices s_shopLua(NativeShopLuaState{
        raceShopIndices[1], raceShopIndices[2], raceShop.get<std::uint8_t, 0x150>(),
        raceShop.get<NativeScoreEquipment*, 0x40>(), raceShop.get<NativeScoreEquipment*, 0x44>(),
        raceShop.get<NativeScoreEquipment*, 0x48>(), raceVideo.get<std::uint8_t, 0x20>(),
        raceShop.get<std::int32_t[5], 0x6c>(), raceShop.get<std::int32_t[5], 0x58>(), raceShop.get<std::uint8_t, 0x80>(),
        s_shopVinylPreview, s_shopVinylChanges, s_shopVinyls,
        raceShopIndices[0], raceShop.get<std::uint8_t, 0xb0>(), raceShop.get<std::uintptr_t, 0x15c>(),
        raceShop.get<NativeScoreCar*, 0x160>(), raceShop.get<std::uintptr_t, 0x164>(), raceShop.get<std::uint8_t, 0x178>()},
        s_resources);
    s_shopLua.Activate();

    //Joystick profile owner (configs 009301e8, current profile name 009301f8); the menu reads it while idle.
    static auto& s_joystickConfigs = raceJoystick.get<ScoreNativeTable<NativeJoystickConfig>, 0x8>();
    static auto& s_joystickCurrent = raceJoystick.get<NativeScoreString, 0x18>();
    if (!s_joystickConfigs.allocator) s_joystickConfigs.initialize(processFoundation.Bridge().ScoreAllocator());
    if (!s_joystickCurrent.allocator) s_joystickCurrent = NativeScoreString{0, 0, nullptr, processFoundation.Bridge().StringAllocator()};
    static GameJoystickProfileServices s_joystickProfiles(s_joystickConfigs, s_joystickCurrent);
    s_joystickProfiles.Activate();

    //Radio owner (cells 00930250..0093027c): EnterGame starts the race radio through it.
    static GameRadioProfileServices radio(GameRadioState{raceRadio.get<std::int32_t>(),
        raceRadio.get<ScoreNativeTable<NativeRadioStation>, 0x4>(), raceRadio.get<std::uint8_t, 0x14>(),
        raceRadio.get<NativeAudioSound*, 0x28>(), raceRadio.get<NativePreferenceChannel*, 0x2c>(),
        raceRadioEnabled, raceRadio.get<std::uint8_t, 0x18>(), raceRadio.get<std::int32_t, 0x1c>(),
        raceRadio.get<std::uint32_t, 0x20>(), raceRadio.get<std::uint32_t, 0x24>(),
        GameModeServices::Required().state.random, raceAudioSystem.get<NativeAudioSystem*, 0xc>(),
        raceSoundCreationMode}, GameModeServices::Required().audio);
    radio.Activate();
    InitializeGameRadio(); //00412f80: CRT initializer of the station table

    //005450CC registers the original DirectInput joystick module even with
    //zero attached controllers. The devices page requires its live registry,
    //not a null pointer standing in for "keyboard only".
    static GameNativeModuleBindings s_nativeModuleBindings(processFoundation);
    s_nativeModuleBindings.Activate();
    static GameProcessHardwareInput s_hardwareInput(processFoundation,s_input,s_nativeModuleBindings);
    s_hardwareInput.Activate();
    s_hardwareInput.RegisterModule();
    hardwareInput=&s_hardwareInput;

    static auto& s_joystickDevices = raceDevices.get<NativeJoystickDeviceRegistry*, 0x4>();
    static auto& s_joystickWrappers = raceJoystick.get<ScoreNativeTable<NativeJoystickDeviceWrapper*>, 0x28>();
    if (!s_joystickWrappers.allocator) s_joystickWrappers.initialize(processFoundation.Bridge().TemporaryAllocator());
    static GameJoystickSetupServices s_joystickSetup(s_joystickProfiles, s_joystickDevices, s_joystickWrappers);
    s_joystickSetup.Activate();
    s_physicalSceneInput.BindJoystickServices(s_joystickSetup);

    // Original 006d1d98 (fly scene module Initialize) runs 006f8958, which publishes the EditorEnvironment
    // controller as the video frame painter and registers its render module. Without this runtime the frame has
    // no 3D painter at all (garage/car scene stays black).
    static auto& s_editorCurrentViewport = raceEditor.get<NativeEditorViewportCameraContext*, 0x704>();
    static auto& s_editorViewportScaleX = raceViewportScaleX;
    static auto& s_editorViewportScaleY = raceViewportScaleY;
    static NativeEditorPreparationOverride s_editorPreparationOverride = &DefaultGameEditorPreparationOverride; //0092d348
    static GameEditorEnvironmentCameraServices s_editorCameraServices(NativeEditorEnvironmentCameraState{
        s_video.Driver().current, s_camera, s_renderModules, GameModeServices::Required().state.currentScene,
        s_editorCurrentViewport, s_perspectiveScale, s_editorViewportScaleX, s_editorViewportScaleY,
        s_nearPlane, s_farPlane, s_editorPreparationOverride, nullptr});
    s_editorCameraServices.Activate();
    s_editorEnvironment.ComposeRuntime(NativeEditorEnvironmentRuntimeBindings{
        s_video, s_input, s_editorCameraServices, s_consoleBindings, s_consoleState, s_consoleFormat,
        s_inputEnabled, s_sceneFogEnabled, s_fogColor, s_fogPipeline, s_appliedFogMode, s_appliedFogDensity,
        s_projectionHalfFov, nullptr});

    // Frame render-module pass + menu draw (0041e550/00530904/00696ca4/00696d20) and the debug-font drawing
    // used by the progress bar. The core debug font cells (009a1410..) are their own storage, separate from
    // the GUI font catalog.
    static fonts::GuiFontState s_coreFont{};                                                //009a1410
    static fonts::GuiFontDrawState s_coreFontDraw{};                                        //009a1434..
    static fonts::GuiFontDrawContext s_coreFontContext{s_video.Driver().current, s_video.Globals().capabilityFlags2Bit3};
    static GameGarageTextureCaptureServices s_garageCapture(
        NativeGarageTextureCaptureState{
            raceVideo.get<dagor_native::dx9::Texture2DRecord*, 0xc>(),
            raceVideo.get<std::int32_t, 0x10>(), raceVideo.get<std::int32_t, 0x14>(),
            raceVideo.get<std::int32_t, 0x18>(), raceVideo.get<std::uint8_t, 0x1c>(),
            s_renderModules, raceScene.get<std::uint8_t, 0x15c>(), s_gui.DrawEventClass()},
        processFoundation.Bridge(), s_video.Driver().current, s_coreFont, s_coreFontDraw, s_coreFontContext,
        s_gui.ScreenDrawing(), processFoundation.Time(), processFoundation.Clock());
    s_garageCapture.Activate();

    static auto& s_dynamicActors = raceDynamicActors.get<ScoreNativeTable<NativeGameDynamicActorEntry>, 0x4>();
    if (!s_dynamicActors.allocator) s_dynamicActors.initialize(processFoundation.Bridge().ScoreAllocator());
    static GameDynamicActorServices s_dynamicActorServices(GameDynamicActorState{
        s_dynamicActors, raceDynamicActors.get<NativeGameDynamicActorEntry*, 0x14>(), raceDynamicActors.get<float, 0x18>()});
    s_dynamicActorServices.Activate();
    static GameDemoPlaybackServices s_demoPlayback(NativeGameDemoPlaybackState{
        s_inputEnabled, raceInputMin, raceInputMax});
    s_demoPlayback.Activate();

    // Ambient video materials (screenvideo.blk billboards): playback state 0092a530, material table 00930220.
    static auto& s_ambientMaterials = raceAmbientMaterials.get<ScoreNativeTable<NativeGarageShaderMaterial*>>();
    if (!s_ambientMaterials.allocator) s_ambientMaterials.initialize(processFoundation.Bridge().ScoreAllocator());
    static GameAmbientVideoMaterialServices s_ambientVideoMaterials(
        GameAmbientVideoMaterialState{(*reinterpret_cast<NativeGameAmbientVideoMaterialState*>(raceAmbientVideo)), s_ambientMaterials},
        s_movies.Textures(), s_shaderLibrary.Names());
    s_ambientVideoMaterials.Activate();

    // Network layer (discovery sockets, session, processor, game-thread consumer). The frame's scene Act calls
    // ProcessGameNetworkMessages every frame, which takes the session message lock created by the original
    // static initializer 00542240 (never run before).
    static foundation::Win32CriticalSectionPlatform s_networkLocks;
    static GameNetworkDiscoveryServices s_networkDiscovery(processFoundation.Bridge(), s_networkLocks,
        raceDialogs.get<std::int32_t>(), reinterpret_cast<char (&)[1024]>(raceNetworkText.get<char>()),
        raceNetwork.get<std::uint32_t, 0x8>(), raceNetwork.get<void**, 0xc>(),
        raceNetwork.get<ScoreNativeTable<NativeFoundNetworkServer>, 0x10>(), raceNetwork.get<void*, 0x34>());
    s_networkDiscovery.Activate();
    //Socket creation/address resolution use a separate owner from discovery
    //and the game packet processor. Bind it before the first menu connect.
    static auto& s_networkAddressImports=raceAddressImports.get<NativeGameNetworkAddressImports, 0x4>();
    static auto& s_networkAddressFunctions=raceAddressMethods.get<GameNetworkAddressFunctionTable>();
    s_networkAddressFunctions=InitialGameNetworkAddressFunctions();
    static auto& s_networkResolutionError=raceNetworkError.get<char[1024]>();
    static GameNetworkSocketServices s_networkSockets(processFoundation.ThreadContexts(),
        s_networkAddressImports,s_networkAddressFunctions,s_networkResolutionError,processFoundation.CrtHeap());
    s_networkSockets.Activate();
    LrcLog("[NETWORK_SOCKET] Native client, address resolver, thread registry and CRT heap bound\n");
    //GameNetworkServices is owned and activated by GameProcessMenuGame over the same original cells.
    static GameNetworkProcessorServices s_networkProcessor(
        raceNetwork.get<NativeGameNetworkPacketRing, 0x5c>(), raceNetwork.get<NativeGameNetworkPacketRing, 0x78>(),
        raceNetwork.get<NativeGameNetworkCipherState, 0x38>(),
        raceNetwork.get<ScoreNativeTable<NativeGameNetworkReplicaRecord>, 0x98>(),
        raceNetwork.get<std::uint64_t>(), raceNetworkSequence,
        s_vehicleResets, processFoundation.Exits());
    s_networkProcessor.Activate();
    static GameNetworkGameThreadServices s_networkGameThread(
        raceNetwork.get<std::uint8_t, 0xb0>(), raceNetwork.get<std::uint32_t, 0xe0>(),
        raceNetwork.get<std::uint32_t, 0x94>(), raceNetwork.get<NativeGameRenderModule, 0xb8>(),
        raceNetwork.get<NativeGameRenderModule, 0xec>(), s_renderModules);
    s_networkGameThread.Activate();
    InitializeGameNetworkGlobals(); //00542240
    InitializeGameNetworkFrameModules(); //00544244, both native frame modules

    //The application world owner appears later in startup, so the race graph is composed on first EnterGame.
    SetRaceCompositionProvider([&]() {
        GameRaceCompositionInputs raceInputs{processFoundation, GameApplicationWorldServices::Required(), s_streamingEnvironment,
            s_physicalControls, s_cameraGate, s_vehiclePhysical, s_replayServices, s_replayLua.Services(), s_screenLog,
            s_physicsProcess, s_physicalObjects, s_physicalConsole, s_physicalSceneInput, s_menuGame.Tracks(), s_vehicleEffectPrototypes};
        ComposeRaceSession(raceInputs);
    });

    static NativeCarDynamicsStorage s_carDynamicsStorage{};
    static GameCarDynamicsServices s_carDynamics(s_carDynamicsStorage, s_physicsProcess.PhysicalMode());
    s_carDynamics.Activate();

    LrcLog("[STARTUP] Services activated successfully. Starting BootstrapProcess...\n");

    return startupServices.engine.BootstrapProcess(
        instance, previousInstance, commandLine, showCommand, &RunNativeLrcApplication);
}

static LONG WINAPI LrcCrashHandler(EXCEPTION_POINTERS* pException) {
    DWORD code = pException->ExceptionRecord->ExceptionCode;
    bool resourceFailure = false;
    const bool floatingPointFailure = code >= EXCEPTION_FLT_DENORMAL_OPERAND &&
        code <= EXCEPTION_FLT_UNDERFLOW;
    if (floatingPointFailure) {
        // Logging compiled with /fp:strict may execute FWAIT. Clear the live
        // handler's pending flags; keep the faulting CONTEXT completely intact
        // and continue exception dispatch, rather than resuming bad physics.
        __asm { fnclex }
    }
    if (code == 0x406d1388 || code == 0x40010006 || code == 0x4001000A) {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    LrcLog("[VEH / SEH] Code: 0x%08X at %p (Thread: %lu)\n",
        code,
        pException->ExceptionRecord->ExceptionAddress,
        ::GetCurrentThreadId());

    if (code == 0xE06D7363 && pException->ExceptionRecord->NumberParameters >= 3) {
        void* pObj = reinterpret_cast<void*>(pException->ExceptionRecord->ExceptionInformation[1]);
        void* pThrowInfo = reinterpret_cast<void*>(pException->ExceptionRecord->ExceptionInformation[2]);
        LrcLog("[VEH C++ EXCEPTION] Object: %p, ThrowInfo: %p\n", pObj, pThrowInfo);

        struct MsvcTypeDescriptor {
            const void* pVFTable;
            void* spare;
            char name[1];
        };
        struct MsvcCatchableType {
            unsigned int properties;
            MsvcTypeDescriptor* pType;
            int thisDisplacement[3];
            int sizeOrOffset;
            void* copyFunction;
        };
        struct MsvcCatchableTypeArray {
            int count;
            MsvcCatchableType* arrayOfCatchableTypes[1];
        };
        struct MsvcThrowInfo {
            unsigned int attributes;
            void* pmfnUnwind;
            void* pForwardCompat;
            MsvcCatchableTypeArray* pCatchableTypeArray;
        };

        __try {
            auto* ti = static_cast<MsvcThrowInfo*>(pThrowInfo);
            if (ti && ti->pCatchableTypeArray && ti->pCatchableTypeArray->count > 0) {
                auto* ct = ti->pCatchableTypeArray->arrayOfCatchableTypes[0];
                if (ct && ct->pType) {
                    LrcLog("[VEH C++ EXCEPTION] Type: %s\n", ct->pType->name);
                    resourceFailure = strstr(ct->pType->name, "ResourceError@resources@lrc@@") != nullptr;
                    //Every std::exception family member (logic_error, runtime_error, bad_*) has a what().
                    if (strstr(ct->pType->name, "exception") != nullptr ||
                        strstr(ct->pType->name, "_error@std@@") != nullptr ||
                        strstr(ct->pType->name, "bad_") != nullptr || resourceFailure) {
                        char* actualObj = reinterpret_cast<char*>(pObj) + ct->thisDisplacement[0];
                        const std::exception* e = reinterpret_cast<const std::exception*>(actualObj);
                        LrcLog("[VEH C++ EXCEPTION] what(): %s\n", e->what());
                    }
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            LrcLog("[VEH C++ EXCEPTION] Exception inspecting throw info\n");
        }
    }
    if (pException->ContextRecord) {
        if (floatingPointFailure) {
            const auto& fp = pException->ContextRecord->FloatSave;
            LrcLog("[CRASH_FP] control=%08X status=%08X tag=%08X instruction=%08X data=%08X\n",
                fp.ControlWord, fp.StatusWord, fp.TagWord, fp.ErrorOffset, fp.DataOffset);
            const auto* words = reinterpret_cast<const unsigned char*>(fp.RegisterArea);
            for (unsigned i = 0; i < 8; ++i) {
                const auto* reg = words + i * 10;
                LrcLog("[CRASH_FP_REGISTER] slot=%u value=%02X%02X%02X%02X%02X%02X%02X%02X%02X%02X\n",
                    i, reg[9], reg[8], reg[7], reg[6], reg[5], reg[4], reg[3], reg[2], reg[1], reg[0]);
            }
        }
        LrcLog("[CRASH] EAX: 0x%08X, EBX: 0x%08X, ECX: 0x%08X, EDX: 0x%08X\n",
            pException->ContextRecord->Eax,
            pException->ContextRecord->Ebx,
            pException->ContextRecord->Ecx,
            pException->ContextRecord->Edx);
        LrcLog("[CRASH] ESI: 0x%08X, EDI: 0x%08X, ESP: 0x%08X, EBP: 0x%08X, EIP: 0x%08X\n",
            pException->ContextRecord->Esi,
            pException->ContextRecord->Edi,
            pException->ContextRecord->Esp,
            pException->ContextRecord->Ebp,
            pException->ContextRecord->Eip);
        if (code == 0xC0000005 || floatingPointFailure || resourceFailure) { //log image return addresses without floating-point work
            const auto base = reinterpret_cast<std::uintptr_t>(::GetModuleHandleW(nullptr));
            const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
            const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(base + dos->e_lfanew);
            const auto size = nt->OptionalHeader.SizeOfImage;
            LrcLog("[CRASH_EIP] base=%08X EIP VA=%08X (inside image: %d)\n", static_cast<unsigned>(base),
                static_cast<unsigned>(pException->ContextRecord->Eip - base + 0x400000u),
                static_cast<int>(pException->ContextRecord->Eip >= base && pException->ContextRecord->Eip < base + size));
            const auto* words = reinterpret_cast<const std::uintptr_t*>(pException->ContextRecord->Esp);
            int printed = 0;
            __try {
                for (int i = 0; i < 400 && printed < 24; ++i)
                    if (words[i] >= base + 0x1000 && words[i] < base + size) {
                        LrcLog("[CRASH_STACK] esp+%03X  VA %08X\n", i * 4,
                            static_cast<unsigned>(words[i] - base + 0x400000));
                        ++printed;
                    }
            } __except (EXCEPTION_EXECUTE_HANDLER) {}
        }
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previousInstance, LPSTR commandLine, int showCommand) {
    ::SetUnhandledExceptionFilter(LrcCrashHandler);
    ::AddVectoredExceptionHandler(1, LrcCrashHandler);
    if (!lrc::game::BindRaceAudio()) {
        LrcLog("[FMOD] Cannot resolve required channel functions in fmodex.dll\n");
        ::MessageBoxA(nullptr, "Required FMOD functions are unavailable in fmodex.dll.",
                      "LRC Startup Dependency", MB_ICONERROR | MB_OK);
        return -4;
    }

    try {
        int res = lrc_main(instance, previousInstance, commandLine, showCommand);
        LrcLog("[MAIN] lrc_main returned %d\n", res);
        lrc::game::FinishReturnedLrcApplication(res);
    } catch (const LuaException& e) {
        const char* message = lrc::game::describe(e);
        LrcLog("[FATAL LUA EXCEPTION in WinMain] status=%d: %s\n", e.status,
            message ? message : "unknown Lua error");
        ::MessageBoxA(nullptr, message ? message : "Unknown Lua startup error.", "LRC Fatal Startup Exception", MB_ICONERROR | MB_OK);
        lrc::game::FinishReturnedLrcApplication(-3);
    } catch (const std::exception& e) {
        LrcLog("[FATAL EXCEPTION in WinMain] %s\n", e.what());
        ::MessageBoxA(nullptr, e.what(), "LRC Fatal Startup Exception", MB_ICONERROR | MB_OK);
        lrc::game::FinishReturnedLrcApplication(-1);
    } catch (...) {
        LrcLog("[FATAL UNKNOWN EXCEPTION in WinMain]\n");
        ::MessageBoxA(nullptr, "Unknown non-standard exception during LRC startup.", "LRC Fatal Startup Exception", MB_ICONERROR | MB_OK);
        lrc::game::FinishReturnedLrcApplication(-2);
    }
}

