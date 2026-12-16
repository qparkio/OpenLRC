#pragma once
#include "GameApplicationStartup.h"
#include "GameProcessFoundation.h"
#include "GameAudioRuntime.h"
#include "game/ScoreReplayServices.h"
#include "recovery/physical_materials.h"

namespace lrc::game {
// Particle-system module lifecycle. Missing engine entries are explicitly
// disabled in GameApplicationParticleStubs.cpp. Input events drained at
// restart belong to GameModeServices::input.
void InitializeEngineParticles(); //006c9364
void ReleaseEngineParticles(); //006c79f8

struct GameApplicationModuleState {
    void*& diagnosticEnvironment; //00930b80,same SceneServices reference
    NativeReplaySceneState replayScene; //same activation/gate/localReplay owner
    NativeScoreVehicle*& currentVehicle; //00931818,same PhysicalControls/runtime cell
    NativeReplaySceneActivation& physicalActivation; //00931460,genuine complete14-slot scene
};

// Sole storage for the seven inline game module records and their existing
// Engine callback sidecars. Startup's native constructors set masks/identity;
// the callback objects neither register nor initialize additional registries.
class GameApplicationModules final {
public:
    GameApplicationModules(GameApplicationModuleState,GameProcessFoundation&,
        physics::PhysicalMaterials&,physics::PhysicalMaterialServices&,
        GameAudioRuntime&,ScoreReplayWorldServices&) noexcept;
    ~GameApplicationModules();
    void Activate();
    void Deactivate() noexcept;
    static GameApplicationModules& Required();
    GameApplicationModuleBindings Bindings() noexcept;
    std::uint32_t& SceneRestartWord() noexcept { return sceneRestartWord_; } //00930adc

    void InitializeOnce(); //0042f2f4
    void ShutdownOnce(); //0042f30c
    void InitializeCreateCars(); //00431548
    void InitializeLatest(); //00431568
    void ActivateCurrentVehicleScene(); //0049d12c→006d237c;null vehicle is the native no-op
    void ShutdownLatest(); //004315d0
    void ShutdownRacers(); //004350c8
    void StartCommandLineReplay(); //00509e10,existingReplay storage+load owner
    void SaveSession(const NativeScoreString&); //00437e0c

    GameApplicationModuleState state;
    GameProcessFoundation& foundation;
    physics::PhysicalMaterials& materials;
    physics::PhysicalMaterialServices& materialServices;
    GameAudioRuntime& audio;
    ScoreReplayWorldServices& replayWorld;
private:
    foundation::ModuleRecord racersRecord_{},audioRecord_{},onceRecord_{},particlesRecord_{};
    foundation::ModuleRecord sceneRecord_{};
    std::uint32_t sceneRestartWord_=0;
    foundation::ModuleRecord createCarsRecord_{},latestRecord_{};
    foundation::InitializationModule racers_,audio_,once_,particles_,scene_,createCars_,latest_;
};
}
