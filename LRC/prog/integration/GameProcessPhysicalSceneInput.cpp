#include "GameProcessPhysicalSceneInput.h"
#include "GameProcessFoundation.h"
#include "GameProcessInput.h"
#include "game/LadaGameMode.h"
#include "game/GameTrackStorage.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace lrc::game {
namespace {
struct Enumeration {std::uint32_t count=0;bool overflow=false;};
BOOL CALLBACK countController(const DIDEVICEINSTANCEA*,void* context) {
    auto& value=*static_cast<Enumeration*>(context);
    if(value.count==std::numeric_limits<std::uint32_t>::max()) {
        value.overflow=true;return DIENUM_STOP;
    }
    ++value.count;return DIENUM_CONTINUE;
}
void checkDevice(NativeJoystickDevice* device) {
    if (!device || !device->name()) throw std::logic_error("Native joystick device name is unavailable");
}
}
GameProcessPhysicalSceneInput::GameProcessPhysicalSceneInput(GameProcessFoundation& foundation,
    GameProcessPhysicalControls& controls,GameProcessInput& input) noexcept
    :foundation_(foundation),controls_(controls),input_(input) {}
void GameProcessPhysicalSceneInput::CheckOwners()const {
    if(&GameFoundationBridge::Required()!=&foundation_.Bridge()||
       &GameProcessPhysicalControls::Required()!=&controls_)
        throw std::logic_error("PhysicalScene input requires the sole Foundation and PhysicalControls owners");
    if(!controls_.SceneStorageAlive())
        throw std::logic_error("PhysicalScene input backing has already been destroyed");
}
void GameProcessPhysicalSceneInput::BindJoystickServices(GameJoystickSetupServices& value) {
    CheckOwners();
    if(&GameJoystickSetupServices::Required()!=&value||
       &GameJoystickProfileServices::Required()!=&value.profiles)
        throw std::logic_error("PhysicalScene input must borrow the canonical joystick setup and profiles");
    if(joystick_&&joystick_!=&value)
        throw std::logic_error("PhysicalScene input already borrows another joystick owner");
    joystick_=&value;
}
void GameProcessPhysicalSceneInput::UnbindJoystickServices()noexcept {joystick_=nullptr;}
void GameProcessPhysicalSceneInput::ValidateJoystickBinding()const {
    (void)CheckJoystickBinding(ProbeAttachedControllers());
}
std::uint32_t GameProcessPhysicalSceneInput::ProbeAttachedControllers()const {
    CheckOwners();
    auto* direct=static_cast<IDirectInput8A*>(input_.DirectInput().directInput);
    if(!direct) throw std::logic_error("PhysicalScene input enumeration requires the initialized sole DirectInput8 owner");
    Enumeration value;
    const auto hr=direct->EnumDevices(DI8DEVCLASS_GAMECTRL,&countController,&value,DIEDFL_ATTACHEDONLY);
    if(FAILED(hr)) throw std::runtime_error("DirectInput8 attached-controller enumeration failed");
    if(value.overflow) throw std::overflow_error("DirectInput8 attached-controller count overflow");
    return value.count;
}
NativeJoystickDeviceRegistry* GameProcessPhysicalSceneInput::CheckJoystickBinding(std::uint32_t attached)const {
    if(!joystick_) {
        if(attached) throw std::logic_error("An attached game controller requires the genuine HardwareInput registry and force-effect owner before PhysicalScene activation");
        return nullptr;
    }
    if(&GameJoystickSetupServices::Required()!=joystick_||
       &GameJoystickProfileServices::Required()!=&joystick_->profiles)
        throw std::logic_error("PhysicalScene joystick services no longer match the canonical owners");
    auto* registry=joystick_->devices;
    if(!registry) {
        if(attached) throw std::logic_error("An attached game controller has no genuine native joystick registry");
        return nullptr;
    }
    const auto count=registry->deviceCount();
    if(count<0) throw std::logic_error("Native joystick registry count is negative");
    for(std::int32_t i=count-1;i>=0;--i) checkDevice(registry->device(i));
    auto& table=joystick_->profiles.configs;
    if(table.count<0||table.count>table.capacity||(table.count&&!table.entries)||!table.allocator)
        throw std::logic_error("Native joystick profile Tab is invalid");
    return registry;
}
void GameProcessPhysicalSceneInput::CheckOldEffects()const {
    const auto& scene=controls_.SceneStorage();
    for(std::size_t i=0;i<5;++i) if(scene.inputObjects[i]) {
        auto* value=scene.inputObjects[i];
        for(std::size_t j=0;j<i;++j) if(scene.inputObjects[j]==value)
            throw std::logic_error("PhysicalScene cannot own the same force effect in two slots");
    }
}
void GameProcessPhysicalSceneInput::ClearInputs() {
    CheckOwners();CheckOldEffects();
    auto& scene=controls_.SceneStorage();
    for(auto* effect : scene.inputObjects) if(effect) effect->destroy();
    //The original performs every destruction before zeroing the five words.
    std::memset(scene.inputObjects,0,sizeof(scene.inputObjects));
}
PhysicalSceneInputPrefixResult GameProcessPhysicalSceneInput::PrepareInputs() {
    CheckOwners();
    const auto attached=ProbeAttachedControllers();
    auto* registry=CheckJoystickBinding(attached); //mandatory dependencies BEFORE mutation
    CheckOldEffects();
    auto& scene=controls_.SceneStorage();
    scene.joystick=nullptr;ClearInputs();
    PhysicalSceneInputPrefixResult result{attached,false,nullptr};
    if(!registry) return result; //0048FF5A=>0049002E,actual null-registry branch

    //00409240 refreshes actual configurations, scans forward by the current
    //case-sensitive name, and copies exactly18 POD words. The semantic BLK
    //used by its existing typed408FCC loader is never passed to raw BLK32 code.
    RefreshGameJoystickConfigs();
    NativeScoreString selectedName{};track_storage::Initialize(selectedName,true);
    struct StringScope {NativeScoreString& value;~StringScope(){track_storage::Release(value);}} stringScope{selectedName};
    auto& profiles=joystick_->profiles;
    for(std::int32_t i=0;i<profiles.configs.count;++i) {
        const auto& config=profiles.configs.entries[i];
        if(std::strcmp(track_storage::Text(profiles.current),track_storage::Text(config.name))) continue;
        lrc_score_host::assignString(&selectedName,track_storage::Text(profiles.current));
        scene.joystickParameters=config.parameters;
        result.savedProfileFound=true;break;
    }
    if(result.savedProfileFound) {
        for(auto i=registry->deviceCount()-1;i>=0;--i) {
            auto* currentRegistry=joystick_->devices; //native reloads canonical009329A4
            if(currentRegistry!=registry)
                throw std::logic_error("Joystick registry changed during PhysicalScene activation");
            auto* device=currentRegistry->device(i);
            if(!std::strcmp(track_storage::Text(selectedName),device->name())) {
                result.selected=device;scene.joystick=device;break;
            }
        }
    } else {
        auto* mode=GameModeServices::Required().state.mode;
        if(!mode||!mode->methods||!mode->methods->startup)
            throw std::logic_error("PhysicalScene profile-miss branch requires the actual game-mode startup+08 method");
        //00490BED..00490C08 calls count only for startup1. It does not select
        //the first device; interpreting that call as a default changed native behavior.
        if(mode->methods->startup(mode)==1) registry->deviceCount();
    }
    if(!result.selected) return result;
    auto* device=result.selected;checkDevice(device);
    scene.joystickParameters.apply(*device);
    ClearInputs(); //the native selected-device branch repeats all five destructions
    NativePhysicalForceEffectDescription description{};
    description.directionMode=NativePhysicalForceEffectDescription::Cartesian;description.axisCount=1;
    description.axes[0]=device->axisId("X Axis");
    description.directions[0]=description.duration=1.0f;
    try {
        auto* spring=device->createCondition(JoystickCondition::Spring, &description);
        scene.inputObjects[0]=spring; //native publishes+88 before configuring it
        if(spring) {
            spring->setCenter(0.0f);
            spring->setDeadzone(0.005f);
            spring->setCoefficient(false,0.2f);
            spring->setCoefficient(true,0.2f);
            spring->download();spring->update();
            spring->start(0,false);
        }
        const float durations[3]={0.15f,0.3f,0.6f};
        const int types[]={JoystickPeriodic::Sine,JoystickPeriodic::Square,JoystickPeriodic::SawUp};
        const float magnitudes[3]={0.5f,0.6f,0.6f};
        const float periods[3]={0.05f,0.1f,0.2f};
        for(std::size_t i=0;i<3;++i) {
            description.duration=durations[i];
            auto* periodic=device->createPeriodic(types[i], &description);
            try {
                if(periodic) {
                    periodic->setMagnitude(magnitudes[i]);
                    periodic->setPeriod(periods[i]);
                    periodic->download();periodic->update();
                    scene.inputObjects[i+2]=periodic; //+90/+94/+98 after original setters
                }
            } catch(...) {if(periodic) periodic->destroy();throw;}
        }
    } catch(...) {
        //Host exception safety for typed callback failure, outside native COM
        //HRESULT flow. No abandoned effect or artificial successful activation.
        ClearInputs();scene.joystick=nullptr;throw;
    }
    return result; //+8C remains null: no factory writes it in0048FE68
}
}
