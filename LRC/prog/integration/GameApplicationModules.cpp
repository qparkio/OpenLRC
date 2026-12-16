#include "GameApplicationModules.h"
#include "GameApplicationSceneLoading.h"
#include "GameStartupProgress.h"
#include "GameIniFiles.h"
#include "GameGuiConsole.h"
#include "GameFlyScene.h"
#include "GameProcessPhysicalControls.h"
#include "game/GameModeRoutines.h"
#include "game/GameSavedProfiles.h"
#include "game/GamePlayerCar.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "game/GameVehiclePhysicsWorld.h"
#include "game/GameVehicleObjectSounds.h"
#include "game/LadaGameMode.h"
#include "game/PlayerTab.h"
#include "game/GameTrackStorage.h"
#include "gui/GameMenuScene.h"
#include "gui/GameMenuController.h"
#include "net/GameNetworkNative.h"
#include <cstring>
#include <new>
#include <stdexcept>
#include <utility>

namespace lrc::game {
extern "C" int __cdecl _purecall();
namespace {
GameApplicationModules* activeModules;
GameApplicationModules& owner(foundation::InitializationModule& module) {
    return *static_cast<GameApplicationModules*>(module.context);
}
const char* racersName(foundation::InitializationModule&) { return "racers"; } //004350b4
const char* audioName(foundation::InitializationModule&) { return "fmod_sound"; } //00435258
const char* onceName(foundation::InitializationModule&) { return "adrenalin_mod_once"; } //0042f2ec
const char* particlesName(foundation::InitializationModule&) { return "particles@adrenalin_mod"; } //00431538
const char* sceneName(foundation::InitializationModule&) { return "adrenalin_mod"; } //0042f320
const char* carsName(foundation::InitializationModule&) { return "create_cars"; } //00431540
const char* latestName(foundation::InitializationModule&) { return "latest_restart"; } //00431560
void racersInitialize(foundation::InitializationModule&) {
    //004350bc calls007ef7e8(ECX=1), whose complete body is XOR EAX,EAX;RET.
}
void racersShutdown(foundation::InitializationModule& module) { owner(module).ShutdownRacers(); }
void audioInitialize(foundation::InitializationModule& module) { owner(module).audio.Startup(); }
void audioShutdown(foundation::InitializationModule& module) { owner(module).audio.Shutdown(); }
void onceInitialize(foundation::InitializationModule& module) { owner(module).InitializeOnce(); }
void onceShutdown(foundation::InitializationModule& module) { owner(module).ShutdownOnce(); }
void particlesInitialize(foundation::InitializationModule&) { InitializeEngineParticles(); } //006c79e8
void particlesShutdown(foundation::InitializationModule&) { ReleaseEngineParticles(); } //006c79f0
void sceneInitialize(foundation::InitializationModule&) { GameApplicationSceneLoadingServices::Required().InitializeScene(); }
void sceneShutdown(foundation::InitializationModule&) { GameApplicationSceneLoadingServices::Required().ShutdownScene(); }
void carsInitialize(foundation::InitializationModule& module) { owner(module).InitializeCreateCars(); }
void carsShutdown(foundation::InitializationModule&) {} //actual00453994 RET
void latestInitialize(foundation::InitializationModule& module) { owner(module).InitializeLatest(); }
void latestShutdown(foundation::InitializationModule& module) { owner(module).ShutdownLatest(); }

struct DiagnosticEnvironmentIdentity;
struct DiagnosticEnvironmentMethods {
    void (__thiscall* destroy)(DiagnosticEnvironmentIdentity*,std::uint32_t);
};
struct DiagnosticEnvironmentIdentity { const DiagnosticEnvironmentMethods* methods; };

void drainInputEvents() {
    auto& input=GameModeServices::Required().input;
    while(auto* event=lrc::input::ReadNextInputEvent(input)) {
        // ReadNextInputEvent constructs only the native PC/joystick classes.
        if(event->virtualTable==0x9e5500u) lrc::input::DeletePcInputEvent(event,1,input);
        else lrc::input::DeleteJoystickInputEvent(event,1,input);
    }
}
// A direct Continue startup can request the shop camera before flymode's
// initialization temporarily takes the scene selector. The final latest_restart
// reactivation must retain that still-unapplied request; ordinary scene switches
// continue to use ActivateScene's native reset contract.
class PendingInitialGarageMenuAction final {
public:
    explicit PendingInitialGarageMenuAction(NativeLadaGameMode& mode) {
        if (mode.methods->startup(&mode) != 3 || mode.methods->current(&mode) != 3 ||
            SavedProfileNetworkActive()) return;
        auto* fly = GameFlySceneServices::Required().state.fly;
        if (!fly || GameModeServices::Required().state.currentScene != fly) return;
        auto& scene = GameMenuSceneServices::Required().state.scene;
        if (*track_storage::Text(scene.displayedMenu) ||
            !*track_storage::Text(scene.requestedMenu) ||
            !(scene.fadeOut > 0.0f) || scene.fadeIn != 0.0f) return;
        // Transfer the existing string allocation, with its captured allocator.
        // ActivateScene receives an empty valid string and may reset normally.
        // No copy allocation or camera/resource owner is created here.
        requested_ = {0, 0, nullptr, scene.requestedMenu.allocator};
        fadeOut_ = scene.fadeOut;
        flash_ = scene.flash;
        flashEnabled_ = scene.flashEnabled;
        std::swap(requested_, scene.requestedMenu);
        scene_ = &scene;
    }
    ~PendingInitialGarageMenuAction() {
        if (!scene_) return;
        std::swap(scene_->requestedMenu, requested_);
        scene_->fadeOut = fadeOut_;
        scene_->flash = flash_;
        scene_->flashEnabled = flashEnabled_;
        track_storage::Release(requested_);
    }
    PendingInitialGarageMenuAction(const PendingInitialGarageMenuAction&) = delete;
    PendingInitialGarageMenuAction& operator=(const PendingInitialGarageMenuAction&) = delete;
private:
    NativeMenuScene* scene_ = nullptr;
    NativeScoreString requested_{};
    float fadeOut_ = 0.0f, flash_ = 0.0f;
    std::uint8_t flashEnabled_ = 0;
};
}

GameApplicationModules::GameApplicationModules(GameApplicationModuleState nativeState,
    GameProcessFoundation& foundation,physics::PhysicalMaterials& materials,
    physics::PhysicalMaterialServices& materialServices,GameAudioRuntime& audio,
    ScoreReplayWorldServices& replayWorld) noexcept
    : state(nativeState),foundation(foundation),materials(materials),materialServices(materialServices),
      audio(audio),replayWorld(replayWorld),
      racers_{racersRecord_,this,&racersName,&racersInitialize,&racersShutdown},
      audio_{audioRecord_,this,&audioName,&audioInitialize,&audioShutdown},
      once_{onceRecord_,this,&onceName,&onceInitialize,&onceShutdown},
      particles_{particlesRecord_,this,&particlesName,&particlesInitialize,&particlesShutdown},
      scene_{sceneRecord_,this,&sceneName,&sceneInitialize,&sceneShutdown},
      createCars_{createCarsRecord_,this,&carsName,&carsInitialize,&carsShutdown},
      latest_{latestRecord_,this,&latestName,&latestInitialize,&latestShutdown} {}
GameApplicationModules::~GameApplicationModules() { Deactivate(); }
void GameApplicationModules::Activate() {
    if (activeModules&&activeModules!=this) throw std::logic_error("Game module callbacks are already active");
    activeModules=this;
}
void GameApplicationModules::Deactivate() noexcept { if(activeModules==this) activeModules=nullptr; }
GameApplicationModules& GameApplicationModules::Required() {
    if(!activeModules) throw std::logic_error("Game module callbacks are required");
    return *activeModules;
}
GameApplicationModuleBindings GameApplicationModules::Bindings() noexcept {
    return {racers_,audio_,once_,particles_,scene_,createCars_,latest_};
}
void GameApplicationModules::InitializeOnce() { //0042f2f4→006b8c68/00691a08
    GameVehiclePhysicalRuntime::Required().materialViews.Invalidate();
    foundation::DataBlock description;
    const bool loaded=LoadGameDataBlockFile(description,"resources/physmat.blk");
    materials.Initialize(loaded?&description:nullptr);
    GameVehicleObjectSounds::Required().LoadDefinitions("resources/ph_sounds.blk");
}
void GameApplicationModules::ShutdownOnce() { //0042f30c→006b7910
    GameVehiclePhysicalRuntime::Required().materialViews.Invalidate();
    //006b7910 clears all four material/effect arrays without installing a
    // default material. Reconstruct the one semantic owner at its stable
    // address so every borrowed service reference continues to name it.
    materials.~PhysicalMaterials();
    ::new(&materials) physics::PhysicalMaterials(materialServices);
    GameVehicleObjectSounds::Required().ClearDefinitions();
    SaveSession(NativeSavedSession().last);
}
void GameApplicationModules::SaveSession(const NativeScoreString& last) { //00437e0c
    foundation::IniWriter writer(foundation.IniFiles());
    writer.Open("resources/game.ini");
    writer.SelectSection("profile");
    writer.SetString("last",track_storage::Text(last),-1);
    //00799d58 saves and destroys the actual writer on scope exit.
}
void GameApplicationModules::InitializeCreateCars() { //00431548
    auto* mode=GameModeServices::Required().state.mode;
    mode->methods->initialize(mode);
    FinishGameStartupProgress(); //00438730
    EndTransitionProgress(); //00410674
}
void GameApplicationModules::StartCommandLineReplay() { //00509e10
    auto& replay=ScoreReplayServices::Required();
    auto& native=replay.NativeState();
    if(!native.storage) native.storage=replay.CreateStorage();
    const char* path=nullptr;
    for(std::int32_t index=1;index<native.argumentCount-1;++index) {
        const char* argument=native.arguments[index];
        if(*argument=='-'||*argument=='/') ++argument;
        if(!::_stricmp(argument,"replay")) { path=native.arguments[index+1]; break; }
    }
    replay.LoadFile(*native.storage,path,replayWorld,state.replayScene);
}
void GameApplicationModules::InitializeLatest() { //00431568
    SetGamePlayerInputSuspended(0);
    if(PlaybackSceneActive()) { StartCommandLineReplay(); return; }
    auto* mode=GameModeServices::Required().state.mode;
    if(mode->methods->startup(mode)==1) {
        ActivateCurrentVehicleScene(); //0043158b→0049d12c,not a timeScale write
    } else {
        PendingInitialGarageMenuAction pending(*mode);
        OpenGameMenu(); //005307e4, native deactivate/publish/activate still runs
    }
    auto* cubemap=NativeGameCubemapOwner(); //004c57c8 call remains observable
    UpdateGameCubemap(cubemap,0.0f,1);
    drainInputEvents();
}
void GameApplicationModules::ActivateCurrentVehicleScene() { //0049d12c
    if(!state.currentVehicle) return;
    auto& controls=GameProcessPhysicalControls::Required();
    if(&state.currentVehicle!=&controls.CurrentVehicle() ||
        static_cast<const void*>(&state.physicalActivation)!=static_cast<const void*>(&controls.SceneStorage()))
        throw std::logic_error("Physical scene activation requires the canonical00931818 vehicle and00931460 scene backing");
    auto& mode=GameModeServices::Required();
    if(&mode.state.currentScene!=&state.replayScene.currentActivation)
        throw std::logic_error("Physical activation and replay must borrow the same009A1A68 selector cell");
    const auto* table=state.physicalActivation.methods;
    const auto token=reinterpret_cast<std::uintptr_t>(table);
    if(!table || token==0x009c97e0u || token==0x009c93d8u)
        throw std::logic_error("Physical scene activation requires the genuine complete14-slot methods; an original address token is not callable");
    //The mandatory borrowed physicalActivation contract is a full14-slot
    //native table, not the old menu's shorter prefix. Check every entry before
    //006D237C can deactivate/publish/activate either identity.
    const auto* entries=reinterpret_cast<const std::uintptr_t*>(table);
    for(std::size_t i=0;i<14;++i)
        if(!entries[i] || entries[i]==reinterpret_cast<std::uintptr_t>(&::_purecall))
            throw std::logic_error("Physical scene activation requires all14 real native methods before selector mutation");
    SetGameSceneActivation(&state.physicalActivation); //sole genuine006d237c implementation
}
void GameApplicationModules::ShutdownLatest() { drainInputEvents(); } //004315d0
void GameApplicationModules::ShutdownRacers() { //004350c8
    auto* environment=static_cast<DiagnosticEnvironmentIdentity*>(state.diagnosticEnvironment);
    if(environment) { environment->methods->destroy(environment,1); state.diagnosticEnvironment=nullptr; }
    if(NativeSavedProfileOwner().enabled) {
        NativeSavedProfileOwner().Save(0);
        NativeSavedProfileOwner().SetEnabled(0);
    }
    lrc_score_players::ClearPlayers();
    GamePlayerCarServices::Required().ClearModels();
    if(SavedProfileNetworkActive()) CloseGameNetwork(); //00542c5c
    InstallGameGuiConsole(nullptr,"null"); //009c1c54, literal is "null"
    auto* strings=foundation.Bridge().StringAllocator();
    if(!strings) strings=foundation.Bridge().RequiredStringAllocator();
    auto& allocator=foundation.Bridge().CapturedAllocator(strings);
    foundation::StringBuffer statistics(allocator);
    memory::FormatMemoryStatistics(foundation.MemoryState(),foundation.MoreCoreState(),
        statistics,foundation.Bridge().FormatWorkspace());
    //007ef7e8(1) between these calls returns0 without changing storage.
    memory::FormatMemoryStatistics(foundation.MemoryState(),foundation.MoreCoreState(),
        statistics,foundation.Bridge().FormatWorkspace());
}
}
