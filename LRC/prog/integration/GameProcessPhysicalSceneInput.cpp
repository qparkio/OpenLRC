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
    if(!device||!device->methods||!device->methods->name||
       !device->methods->axisId||!device->methods->setAxisRange||
       !device->methods->forceEffect44[0]||!device->methods->forceEffect44[2])
        throw std::logic_error("PhysicalScene input requires a genuine joystick device with axis and force-effect+44/+4C methods");
    if(!device->methods->name(device))
        throw std::logic_error("Native joystick device name is unavailable");
}
void checkEffect(NativePhysicalForceEffect* value,bool spring) {
    if(!value) return; //native CreateEffect failure is a supported null branch
    const auto* methods=value->methods;
    if(!methods||!methods->destroy||!methods->download||!methods->update||
       !methods->setMagnitude||(!spring&&!methods->setOffset)||
       (spring&&(!methods->setCoefficient||!methods->setDeadzone||!methods->start)))
        throw std::logic_error("PhysicalScene input requires the original15-slot force-effect interface");
}
NativePhysicalForceEffect* createEffect(NativeJoystickDevice* device,std::size_t slot,
    std::int32_t type,const NativePhysicalForceEffectDescription& description) {
    const auto create=reinterpret_cast<NativePhysicalForceEffectFactory>(device->methods->forceEffect44[slot]);
    return create(device,type,&description);
}
void destroyUnpublished(NativePhysicalForceEffect* value) {
    if(value&&value->methods&&value->methods->destroy) value->methods->destroy(value);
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
    if(!registry->methods||!registry->methods->deviceCount||!registry->methods->device)
        throw std::logic_error("PhysicalScene input requires the original joystick registry+14/+1C interface");
    const auto count=registry->methods->deviceCount(registry);
    if(count<0) throw std::logic_error("Native joystick registry count is negative");
    for(std::int32_t i=count-1;i>=0;--i) checkDevice(registry->methods->device(registry,i));
    auto& table=joystick_->profiles.configs;
    if(table.count<0||table.count>table.capacity||(table.count&&!table.entries)||!table.allocator)
        throw std::logic_error("Native joystick profile Tab is invalid");
    return registry;
}
void GameProcessPhysicalSceneInput::CheckOldEffects()const {
    const auto& scene=controls_.SceneStorage();
    for(std::size_t i=0;i<5;++i) if(scene.inputObjects[i]) {
        auto* value=static_cast<NativePhysicalForceEffect*>(scene.inputObjects[i]);
        if(!value->methods||!value->methods->destroy)
            throw std::logic_error("PhysicalScene effect cleanup requires its native+00 RET0 destructor");
        for(std::size_t j=0;j<i;++j) if(scene.inputObjects[j]==value)
            throw std::logic_error("PhysicalScene cannot own the same force effect in two slots");
    }
}
void GameProcessPhysicalSceneInput::ClearInputs() {
    CheckOwners();CheckOldEffects();
    auto& scene=controls_.SceneStorage();
    for(auto* raw:scene.inputObjects) if(raw) {
        auto* value=static_cast<NativePhysicalForceEffect*>(raw);
        value->methods->destroy(value);
    }
    //The original performs every destruction before zeroing the five words.
    std::memset(scene.inputObjects,0,sizeof(scene.inputObjects));
}
PhysicalSceneInputPrefixResult GameProcessPhysicalSceneInput::PrepareInputs() {
    CheckOwners();
    const auto attached=ProbeAttachedControllers();
    auto* registry=CheckJoystickBinding(attached); //mandatory dependencies BEFORE mutation
    CheckOldEffects();
    auto& scene=controls_.SceneStorage();
    scene.cameraController=nullptr;ClearInputs();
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
        std::memcpy(scene.fields40,&config.parameters,sizeof(config.parameters));
        result.savedProfileFound=true;break;
    }
    if(result.savedProfileFound) {
        for(auto i=registry->methods->deviceCount(registry)-1;i>=0;--i) {
            auto* currentRegistry=joystick_->devices; //native reloads canonical009329A4
            if(currentRegistry!=registry)
                throw std::logic_error("Joystick registry changed during PhysicalScene activation");
            auto* device=currentRegistry->methods->device(currentRegistry,i);
            if(!std::strcmp(track_storage::Text(selectedName),device->methods->name(device))) {
                result.selected=device;scene.cameraController=device;break;
            }
        }
    } else {
        auto* mode=GameModeServices::Required().state.mode;
        if(!mode||!mode->methods||!mode->methods->startup)
            throw std::logic_error("PhysicalScene profile-miss branch requires the actual game-mode startup+08 method");
        //00490BED..00490C08 calls count only for startup1. It does not select
        //the first device; interpreting that call as a default changed native behavior.
        if(mode->methods->startup(mode)==1) registry->methods->deviceCount(registry);
    }
    if(!result.selected) return result;
    auto* device=result.selected;checkDevice(device);
    NativeJoystickParameters parameters;
    std::memcpy(&parameters,scene.fields40,sizeof(parameters));
    device->methods->setAxisRange(device,parameters.steerId,parameters.steerMin,parameters.steerMax);
    if(parameters.singleBrakeThrottle)
        device->methods->setAxisRange(device,parameters.brakeId,parameters.btMin,parameters.btMax);
    else {
        device->methods->setAxisRange(device,parameters.brakeId,parameters.brakeMin,parameters.brakeMax);
        device->methods->setAxisRange(device,parameters.throttleId,parameters.throttleMin,parameters.throttleMax);
    }
    ClearInputs(); //the native selected-device branch repeats all five destructions
    NativePhysicalForceEffectDescription description{};
    description.directionMode=3;description.axisCount=1;
    description.axes[0]=device->methods->axisId(device,"X Axis");
    description.directions[0]=description.period=1.0f;
    try {
        auto* spring=createEffect(device,0,4,description);
        scene.inputObjects[0]=spring; //native publishes+88 before configuring it
        checkEffect(spring,true);
        if(spring) {
            spring->methods->setMagnitude(spring,0.0f);
            spring->methods->setDeadzone(spring,0.005f);
            spring->methods->setCoefficient(spring,0,0.2f);
            spring->methods->setCoefficient(spring,1,0.2f);
            spring->methods->download(spring);spring->methods->update(spring);
            spring->methods->start(spring,0,0);
        }
        const float periods[3]={0.15f,0.3f,0.6f};
        const std::int32_t types[3]={2,1,4};
        const float magnitudes[3]={0.5f,0.6f,0.6f};
        const float offsets[3]={0.05f,0.1f,0.2f};
        for(std::size_t i=0;i<3;++i) {
            description.period=periods[i];
            auto* periodic=createEffect(device,2,types[i],description);
            try {
                checkEffect(periodic,false);
                if(periodic) {
                    periodic->methods->setMagnitude(periodic,magnitudes[i]);
                    periodic->methods->setOffset(periodic,offsets[i]);
                    periodic->methods->download(periodic);periodic->methods->update(periodic);
                    scene.inputObjects[i+2]=periodic; //+90/+94/+98 after original setters
                }
            } catch(...) {destroyUnpublished(periodic);throw;}
        }
    } catch(...) {
        //Host exception safety for typed callback failure, outside native COM
        //HRESULT flow. No abandoned effect or artificial successful activation.
        ClearInputs();scene.cameraController=nullptr;throw;
    }
    return result; //+8C remains null: no factory writes it in0048FE68
}
}
