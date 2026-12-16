#include <cstdio>
#include "GameApplicationScene.h"
#include "GameApplicationSceneCalls.h"
#include "GameRadioProfiles.h"
#include "GameOggVideo.h"
#include "game/GamePlayerCar.h"
#include "game/GameVehiclePhysicsWorld.h"
#include "game/GameVehiclePhysicalMethods.h"
#include "game/GameVehicleWheelEffects.h"
#include "game/LadaGameMode.h"
#include "game/ScoreReplayServices.h"
#include "gui/GameMenuTimers.h"
#include "gui/GameNewGamePreview.h"
#include "net/GameNetworkGameThread.h"
#include "include/native_dx9_adapter.h"
#include <cstring>
#include <intrin.h>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace dx9 = dagor_native::dx9;
GameApplicationSceneServices* activeSceneServices;
const float nativeStep = 0.01f; //008f9b1c
const float nativeMillion = 1000000.0f; //008f9b20/2c
const float nativeWaitFraction = 0.8f; //008f9b24
const float nativeThousand = 1000.0f; //008f9b28
constexpr const char* sceneSource = "../..\\LRC/prog\\main.cpp"; //009c1284

std::int32_t currentMode() {
    auto* mode = GameModeServices::Required().state.mode;
    return mode->methods->current(mode);
}
float frameDelta(float scale) {
    float result;
    __asm {
        fld dword ptr [nativeStep]
        fmul dword ptr [scale]
        fstp dword ptr [result]
    }
    return result;
}
std::int32_t ambientWait(float deltaTime) {
    std::int32_t result;
    std::uint16_t previousControl, truncatingControl;
    __asm {
        fld dword ptr [nativeMillion]
        fmul dword ptr [deltaTime]
        fmul dword ptr [nativeWaitFraction]
        fnstcw word ptr [previousControl]
        mov ax, word ptr [previousControl]
        or ax, 0c00h
        mov word ptr [truncatingControl], ax
        fldcw word ptr [truncatingControl]
        fistp dword ptr [result]
        fldcw word ptr [previousControl]
    }
    return result;
}
std::int32_t shaderTime(std::int32_t milliseconds, float& deltaTime) {
    float scaled;
    std::int32_t result;
    float* storedDelta = &deltaTime;
    //The first store is FST, retaining the extended quotient for the multiply.
    //FISTP uses the caller's control word, unlike the ambient wait conversion.
    __asm {
        mov eax, dword ptr [storedDelta]
        fild dword ptr [milliseconds]
        fdiv dword ptr [nativeThousand]
        fst dword ptr [eax]
        fld dword ptr [nativeMillion]
        fmulp st(1), st(0)
        fstp dword ptr [scaled]
        fld dword ptr [scaled]
        fistp dword ptr [result]
    }
    return result;
}
NativeScoreVector listenerVelocity(const NativeScoreVector& position,
    const NativeScoreVector& previous, float deltaTime) {
    NativeScoreVector result;
    const auto* positionValues = &position;
    const auto* previousValues = &previous;
    auto* output = &result;
    //0042eca6..0042ed36 keeps three subtractions in x87 registers until all
    //three divisions. The operand order is confirmed by the instruction bytes.
    __asm {
        mov eax, dword ptr [positionValues]
        mov edx, dword ptr [previousValues]
        mov ecx, dword ptr [output]
        fld dword ptr [eax]
        fld dword ptr [eax + 4]
        fld dword ptr [eax + 8]
        fxch st(2)
        fsub dword ptr [edx]
        fxch st(1)
        fsub dword ptr [edx + 4]
        fxch st(2)
        fsub dword ptr [edx + 8]
        fld dword ptr [deltaTime]
        fdiv st(2), st(0)
        fdiv st(3), st(0)
        fdivp st(1), st(0)
        fxch st(1)
        fstp dword ptr [ecx]
        fxch st(1)
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
    return result;
}
//The native base tables use these verified RET4 and RET0 entries. They do not
//stand in for any unresolved frame, draw or startup function.
void __fastcall unusedWord004010c4(NativeGameRenderModule*, void*, std::uint32_t) {}
void __fastcall unused00453994(NativeGameRenderModule*, void*) {}
void __fastcall beforeScene(NativeGameRenderModule* module, void*, std::int32_t milliseconds) {
    GameApplicationSceneServices::Required().BeforeRender(
        *reinterpret_cast<NativeAdrenalinSceneElement*>(module), milliseconds);
}
void __fastcall opaqueScene(NativeGameRenderModule*, void*) { GameApplicationSceneServices::Required().RenderOpaque(); }
void __fastcall transparentScene(NativeGameRenderModule*, void*) { GameApplicationSceneServices::Required().RenderTransparent(); }
void __fastcall actScene(NativeGameRenderModule*, void*) { GameApplicationSceneServices::Required().Act(); }
const char* __fastcall sceneName(NativeGameRenderModule*, void*) { return "adrenalin_scene"; } //0042e948
void __fastcall opaqueBackground(NativeGameRenderModule*, void*) { GameApplicationSceneServices::Required().RenderBackground(); }
const char* __fastcall backgroundName(NativeGameRenderModule*, void*) { return "environment"; } //0042e63c
const NativeAdrenalinSceneMethods sceneMethods{ //009c1134
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::beforeRender)>(&beforeScene),
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::unusedWord)>(&unusedWord004010c4),
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::renderOpaque)>(&opaqueScene),
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::renderTransparent)>(&transparentScene),
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::unused)>(&unused00453994),
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::act)>(&actScene),
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::name)>(&sceneName)};
const NativeAdrenalinSceneMethods backgroundMethods{ //009c1118
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::beforeRender)>(&unusedWord004010c4),
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::unusedWord)>(&unusedWord004010c4),
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::renderOpaque)>(&opaqueBackground),
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::renderTransparent)>(&unused00453994),
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::unused)>(&unused00453994),
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::act)>(&unused00453994),
    reinterpret_cast<decltype(NativeAdrenalinSceneMethods::name)>(&backgroundName)};
void initializeRenderModule(NativeGameRenderModule& module, std::int32_t priority,
    const NativeAdrenalinSceneMethods& methods) {
    std::memcpy(module.unknown04, &priority, 4);
    module.mask = 3;
    const std::uint32_t flags = 0x0b;
    std::memcpy(&module.flags, &flags, 4); //constructor writes the full word+10
    module.methods = reinterpret_cast<const NativeGameRenderModuleMethods*>(&methods);
}
void beforeVehicleAudio(NativeScoreVehicle* vehicle) {
    using Entry = void (__thiscall*)(NativeScoreVehicle*);
    //The shared Vehicle prefix has not yet named+14. This reads the original
    //table slot, without manufacturing a second physical methods table.
    const auto* entries = reinterpret_cast<const std::uintptr_t*>(vehicle->methods);
    reinterpret_cast<Entry>(entries[0x14 / 4])(vehicle);
}
void advanceVehicleController(NativeScoreVehicle* vehicle, float deltaTime) {
    const auto* methods = reinterpret_cast<const NativePhysicalCompleteCarMethods*>(vehicle->methods);
    methods->updateAdrenalin(vehicle, deltaTime);
}
}

GameApplicationSceneServices::~GameApplicationSceneServices() { Deactivate(); }
void GameApplicationSceneServices::Activate() {
    if (activeSceneServices && activeSceneServices != this)
        throw std::logic_error("Application scene owner is already active");
    activeSceneServices = this;
}
void GameApplicationSceneServices::Deactivate() noexcept {
    if (activeSceneServices == this) activeSceneServices = nullptr;
}
GameApplicationSceneServices& GameApplicationSceneServices::Required() {
    if (!activeSceneServices) throw std::logic_error("Application scene owner is required");
    return *activeSceneServices;
}
void GameApplicationSceneServices::InitializeRenderRecords() { //004360bc render-record slices
    initializeRenderModule(state.background, 101, backgroundMethods);
    initializeRenderModule(state.scene.module, 300, sceneMethods);
}
void GameApplicationSceneServices::RegisterRenderRecords() { //0042f371..0042f38a
    RegisterGameRenderModule(state.renderModules, &state.background);
    RegisterGameRenderModule(state.renderModules, &state.scene.module);
}
void GameApplicationSceneServices::RemoveRenderRecords() { //0043137c registration-removal slice
    RemoveGameRenderModule(state.renderModules, &state.scene.module);
    RemoveGameRenderModule(state.renderModules, &state.background);
}

void GameApplicationSceneServices::Act() { //0042e950, complete native frame sequence
    if (currentMode() == 0) {
        WaitVideoMicroseconds(8000);
        TickGameMenuTimers(nativeStep);
        return;
    }
    ProcessGameNetworkMessages();
    const auto deltaTime = frameDelta(state.renderModules.timeScale);
    AdvanceGameSparkTrails(deltaTime);
    auto& replay = ScoreReplayServices::Required();
    if (replay.PlaybackEnabled()) {
        for (std::int32_t index = 0; index < lrc_score_players::getActivePlayerCount(); ++index) {
            auto* car = lrc_score_players::getActivePlayer(index)->getSelectedCar();
            auto* resource = &car->resource;
            if (!resource->vehicle) resource = &car->equipment->resource;
            if (auto* vehicle = resource->vehicle) {
                NativeScoreVector velocity;
                ReplayVehicleVelocity(&velocity, vehicle);
                std::memcpy(&vehicle->velocity, &velocity, sizeof(velocity));
                auto* impacts = vehicle->methods->impactEffects(vehicle);
                AdvanceGamePhysicalImpactEffects(impacts, deltaTime);
                ApplyGameReplayVehicleState(vehicle);
            }
        }
    } else if (currentMode() == 1) {
        StepPhysicalWorld(deltaTime);
        auto& vehicles = GameVehiclePhysicsWorld::Required().state.vehicles93130c;
        for (std::int32_t index = 0; index < vehicles.count; ++index) {
            auto* vehicle = vehicles.entries[index];
            if (vehicle && !(vehicle->flags250 & 0x02000000u)) {
                AdvanceGamePhysicalVehicle(vehicle, deltaTime);
                if (static_cast<std::uint8_t>(vehicle->methods->command(vehicle, 0x10000001u)))
                    advanceVehicleController(vehicle, deltaTime);
            }
        }
    }
    if (currentMode() != 1) {
        AdvanceGameAmbientVideoMaterials(deltaTime);
        WaitVideoMicroseconds(ambientWait(deltaTime));
    }
    if (currentMode() == 1) {
        UpdatePhysicalWheelEffects(deltaTime);
        replay.CaptureFrame(deltaTime);
    }
    AdvanceGameExplosions(deltaTime);
    AdvanceGameDynamicScene(deltaTime);
    TickGameMenuTimers(deltaTime);
    AdvanceNewGamePreview(deltaTime);
    UpdateGameRadio();
    AdvanceGameParticles(deltaTime);
    AdvanceGameDemoPlayback(deltaTime);
    if (state.environment) engine.UpdateEnvironment(state.environment, GameCubemapServices::Required().state.camera);
    engine.UpdateSceneController(state.sceneController);
    if (!replay.PlaybackEnabled()) AdvanceGameSceneResources(deltaTime);
    if (state.diagnosticEnvironment) engine.AdvanceDiagnosticEnvironment(state.diagnosticEnvironment, deltaTime);
}

void GameApplicationSceneServices::BeforeRender(NativeAdrenalinSceneElement& element,
    std::int32_t milliseconds) { //0042ec00
    float deltaTime;
    engine.SetShaderTimeMicroseconds(shaderTime(milliseconds, deltaTime));
    auto& cube = GameCubemapServices::Required();
    if (state.audioEvents && milliseconds) {
        const auto playback = ScoreReplayServices::Required().PlaybackEnabled();
        auto& vehicles = GameVehiclePhysicsWorld::Required().state.vehicles93130c;
        for (std::int32_t index = 0; index < vehicles.count; ++index) {
            auto* vehicle = vehicles.entries[index];
            if (playback || !(static_cast<std::uint8_t>(vehicle->flags250) & 0x11u))
                beforeVehicleAudio(vehicle);
        }
        NativeScoreVector position, forward, up;
        std::memcpy(&position, cube.state.camera.inverse.columns + 9, sizeof(position));
        std::memcpy(&forward, cube.state.camera.inverse.columns + 6, sizeof(forward));
        std::memcpy(&up, cube.state.camera.inverse.columns + 3, sizeof(up));
        NativeScoreVector velocity{0.0f, 0.0f, 0.0f};
        if (element.previousListenerValid)
            velocity = listenerVelocity(position, element.previousListener, deltaTime);
        auto* events = state.audioEvents;
        if (events->methods->set3DListenerAttributes(events, 0, &position, &velocity, &forward, &up)) {
            auto& diagnostics = foundation.Diagnostics();
            diagnostics.SetContext(sceneSource, 0x22b);
            diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n", sceneSource, 0x22b,
                "AdrenalinSceneElem::before_render",
                "fmod_eventsys->set3DListenerAttributes(0, (FMOD_VECTOR*)&pos, (FMOD_VECTOR*)&vel, (FMOD_VECTOR*)&fwd, (FMOD_VECTOR*)&up) == FMOD_OK");
        }
        events = state.audioEvents;
        events->methods->update(events);
        element.previousListenerValid = 1;
        std::memcpy(&element.previousListener, &position, sizeof(position));
    }
    if (currentMode() != 0) {
        PrepareGamePhysicalVehicles(milliseconds);
        PrepareGameDynamicScene(milliseconds);
        PrepareGamePhysicalWheelEffects();
        PrepareGameExplosions(milliseconds);
        auto* driver = cube.state.driver;
        const auto* capabilities = dx9::Methods(*driver).GetDriverCapabilities(driver);
        if (capabilities->pixelShaderLevels) { //native capability word+74
            if (auto* hdr = cube.state.hdr; hdr && hdr->floatingPoint) {
                engine.EnableHdrShader(hdr->shader, 1);
                cube.state.hdr->fieldc5 = 1;
            }
            UpdateGameSceneTextures();
            AdvanceGameSceneTextures(deltaTime);
            SelectGameRoadCubemap(NativeGameCubemapOwner());
            BindGameCubemapShaders(NativeGameCubemapOwner());
            UpdateGameCubemap(NativeGameCubemapOwner(), deltaTime, 0);
            if (auto* hdr = cube.state.hdr; hdr && hdr->floatingPoint) {
                engine.EnableHdrShader(hdr->shader, 0);
                cube.state.hdr->fieldc5 = 0;
            }
        }
        if (milliseconds) PrepareGameSparkTrails(deltaTime);
    }
    if (state.diagnosticEnvironment) engine.DrawDiagnosticEnvironment(state.diagnosticEnvironment, 0);
    PrepareGameSceneResources(milliseconds);
}

void GameApplicationSceneServices::ApplyFog() {
    auto& cube = GameCubemapServices::Required();
    if (!state.fogEnabled) {
        state.appliedFogPipeline = 0;
        auto* driver = cube.state.driver;
        dx9::Methods(*driver).SetFogPipeline(driver, 0);
        return;
    }
    state.appliedFogPipeline = 2;
    auto* driver = cube.state.driver;
    dx9::Methods(*driver).SetFogPipeline(driver, 2);
    state.appliedFogColor = state.fogColor;
    driver = cube.state.driver;
    dx9::Methods(*driver).SetFogColor(driver, state.appliedFogColor);
    state.appliedFogMode = state.exponentialFog ? 2 : 1;
    driver = cube.state.driver;
    dx9::Methods(*driver).SetFogMode(driver, state.appliedFogMode);
    std::memcpy(&state.appliedFogDensity, &state.fogDensity, 4);
    driver = cube.state.driver;
    dx9::Methods(*driver).SetFogDensity(driver, state.appliedFogDensity);
    driver = cube.state.driver;
    dx9::Methods(*driver).EnableRangeFog(driver, state.rangeFog);
}

void GameApplicationSceneServices::RenderOpaque() { //0042eee4
    if (currentMode() == 0) return;
    if (!state.profileStarted) {
        state.profileStart = __rdtsc();
        state.profileStarted = 1;
    }
    state.profileActive = 1;
    state.profileElapsed = 0;
    state.profileDrawCount = 0;
    auto& cube = GameCubemapServices::Required();
    float scaleX, scaleY, nearPlane, farPlane;
    auto* driver = cube.state.driver;
    dx9::Methods(*driver).GetPerspective(driver, &scaleX, &scaleY, &nearPlane, &farPlane);
    engine.SetCameraFrustum(cube.state.camera, scaleX, scaleY, nearPlane, 0);
    ApplyFog();
    state.activeSceneContext = ActiveGameSceneContext();
    if (state.drawWorld) {
        std::uint32_t previousScale, previousRange;
        std::memcpy(&previousScale, &cube.state.visibleScale, 4);
        std::memcpy(&previousRange, &cube.state.visibleRange, 4);
        std::memcpy(&cube.state.visibleScale, &state.worldVisibleScale, 4);
        std::memcpy(&cube.state.visibleRange, &state.worldVisibleRange, 4);
        state.worldScenes.Render();
        std::memcpy(&cube.state.visibleScale, &previousScale, 4);
        std::memcpy(&cube.state.visibleRange, &previousRange, 4);
        DrawGameDynamicSceneOpaque();
    }
    DrawGamePhysicalDebugGeometry();
    if (!state.renderGate || !state.renderGate->suppressed) {
        if (state.drawVehicles) {
            DrawGamePhysicalWheelEffects();
            DrawGamePhysicalEnvironment(0);
            DrawGamePhysicalVehiclesOpaque();
        }
        if (state.drawExplosions) DrawGameExplosionsOpaque();
    }
    state.activeSceneContext = nullptr;
    if (!state.renderGate || !state.renderGate->suppressed) {
        if (state.diagnosticEnvironment) engine.DrawDiagnosticEnvironment(state.diagnosticEnvironment, 1);
        DrawGameSceneResourcesOpaque();
    }
}

void GameApplicationSceneServices::RenderTransparent() { //0042f114
    if (currentMode() == 0) return;
    auto& cube = GameCubemapServices::Required();
    ApplyFog();
    state.activeSceneContext = ActiveGameSceneContext();
    DrawGameSparkTrails();
    if (state.drawWorld) {
        state.worldScenes.RenderAdditionalPass();
        if (state.drawSunFlares) DrawGameSunFlares();
        DrawGameDynamicSceneTransparent();
    }
    if (state.drawRoads) {
        auto* driver = cube.state.driver;
        dx9::Methods(*driver).SetMatrixTransform(driver, 0x100, &cube.state.worldMatrix);
        if (!cube.state.hdr || !cube.state.hdr->fieldc5) DrawGameRoadGeometry();
        if (!cube.state.hdr || !cube.state.hdr->fieldc5) EngineRenderCall0069fcd0();
    }
    if (state.drawExplosions) DrawGameExplosionsTransparent();
    DrawGameLighting2D();
    if (state.drawVehicles) DrawGamePhysicalVehiclesTransparent();
    DrawGameParticles();
    state.activeSceneContext = nullptr;
    RenderNewGamePreview();
    if (state.drawRoads && (!cube.state.hdr || !cube.state.hdr->fieldc5)) engine.DrawSceneAdditionalGeometry();
    DrawGameSceneProjectors();
    if (state.diagnosticEnvironment) engine.DrawDiagnosticEnvironment(state.diagnosticEnvironment, 2);
    DrawGameSceneResourcesTransparent();
}

void GameApplicationSceneServices::RenderBackground() { //0042e644
    auto& cube = GameCubemapServices::Required();
    if (cube.state.hdr && cube.state.hdr->fieldc6) return;
    const auto mode = currentMode();
    if (mode == 1 && state.drawBackground) {
        DrawGameBackground();
        return;
    }
    auto* driver = cube.state.driver;
    dx9::Methods(*driver).ClearViewport(driver, 7, mode == 1 ? 0x00ffffffu : 0xff000000u, 1.0f, 0);
}
}
static_assert(offsetof(dagor_native::dx9::DriverCapabilities, pixelShaderLevels) == 0x74);
