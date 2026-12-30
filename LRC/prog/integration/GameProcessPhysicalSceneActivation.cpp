#include "GameProcessPhysicalSceneActivation.h"
#include "GameProcessFoundation.h"
#include "GameProcessInput.h"
#include "GameProcessPhysics.h"
#include "GameProcessCameraGate.h"
#include "GameProcessPhysicalSceneEnvironmentReads.h"
#include "GameInputShortcuts.h"
#include "game/GamePhysicalIniBindings.h"
#include "game/GamePlayer.h"
#include "game/GameSavedProfiles.h"
#include "game/ScoreParameters.h"
#include "game/ScoreReplayServices.h"
#include "game/ScoreAffineTransform.h"
#include "gui/GameNewGamePreview.h"
#include <cstring>
#include <limits>
#include <stdexcept>

namespace lrc::game {
namespace {
GameProcessPhysicalSceneActivation* activeActivation = nullptr;
struct ResetIni final {
    std::uint32_t reservation[10]; //actual0x28 stack identity,never an IniReader overlay
    ResetIni() {ConstructPhysicalIniFile(reservation,nullptr,"resources/game/game_params.cfg","reset");}
    ~ResetIni() {DestroyPhysicalIni(reservation);}
    ResetIni(const ResetIni&)=delete;
    ResetIni& operator=(const ResetIni&)=delete;
};
struct RetainedInputClasses final {
    foundation::GlobalNameMap& names;
    std::int32_t values[7];
    std::size_t acquired=0;
    RetainedInputClasses(foundation::GlobalNameMap& map,const NativePhysicalSceneStorage& scene):names(map) {
        //004908AC..004909B5: original order,then the -1 array sentinel.
        const std::size_t order[]={2,3,0,1,5,4,11};
        try {
            for(auto index:order) {
                values[acquired]=scene.vehicleClasses[index];
                names.AddRef(values[acquired]);
                ++acquired;
            }
        } catch(...) {Release();throw;}
    }
    void Release() {
        //Native array destruction007BE388 unwinds in reverse order.
        while(acquired) {const auto id=values[--acquired];if(id!=-1) names.Release(id);}
    }
    ~RetainedInputClasses() {Release();}
};
struct PlayerDeviceHandle final {
    foundation::GlobalNameMap& names;
    std::int32_t value;
    PlayerDeviceHandle(foundation::GlobalNameMap& map,const char* name):names(map),value(map.Acquire(name)) {}
    ~PlayerDeviceHandle() {if(value!=-1) names.Release(value);}
};
constexpr const char* adrenalineNames[]={nullptr,"two_wheel","two_wheel","braked_overturn",
    "fly_rotate","turbo","force_field","air_auto_adjust","attack1","attack2","shock_wave","regeneration"};
NativeScorePlayer* currentPlayer(NativeScoreVehicle* vehicle) noexcept {
    return vehicle&&vehicle->gameOwner?vehicle->gameOwner->player:nullptr;
}
void checkPlayerDeviceTable(const NativeScorePlayer& player) {
    if(player.handleCount<0||player.handleCount>player.handleCapacity||
        (player.handleCount&&!player.handles))
        throw std::logic_error("PhysicalScene ADR query requires the player's genuine device ClassId table");
}
void checkAdrTable(const NativePhysicalSceneOwnedTab& table) {
    if(table.count<0||table.capacity<table.count||table.capacity>std::numeric_limits<std::int32_t>::max()/4||
       (table.count&&!table.entries)||!table.allocator||!table.allocator->methods||
       !table.allocator->methods->reallocate||!table.allocator->methods->blockSize||!table.allocator->methods->release)
        throw std::logic_error("PhysicalScene ADR Tab requires its canonical captured Score allocator");
}
void appendAdrIndex(NativePhysicalSceneOwnedTab& target,std::int32_t value) {
    checkAdrTable(target);
    if(target.count>std::numeric_limits<std::int32_t>::max()/4-8)
        throw std::overflow_error("PhysicalScene ADR Tab growth overflow");
    //Both are exact native0x10 POD headers. No owning semantic container is
    //cast over target. Copy back also on a native allocation/insert failure.
    ScoreNativeTable<std::int32_t> typed{};
    std::memcpy(&typed,&target,sizeof(typed));
    try {
        const auto before=typed.count;
        const auto at=typed.append(value);
        if(at!=before||typed.count!=before+1||!typed.entries)
            throw std::bad_alloc();
    } catch(...) {std::memcpy(&target,&typed,sizeof(target));throw;}
    std::memcpy(&target,&typed,sizeof(target));
}
bool commandDevmode(GameProcessFoundation& foundation) {
    const auto count=foundation.SavedArgumentCount();
    const auto* arguments=foundation.SavedArguments();
    if(count<0||(count&&!arguments))
        throw std::logic_error("PhysicalScene devmode query requires the canonical saved process arguments");
    for(std::int32_t i=0;i<count;++i) {
        const auto* text=arguments[i];
        if(!text) throw std::logic_error("PhysicalScene saved argument is null");
        if(*text=='/'||*text=='-') ++text;
        if(!std::strcmp(text,"devmode")) return true;
    }
    return false;
}
void checkVehicleScratch(NativeScoreVehicle& vehicle) {
    const auto selected=static_cast<std::int32_t>(vehicle.replayParameter);
    if(selected<0||selected>=vehicle.segmentCount||!vehicle.segments||vehicle.bodyCount<=0||!vehicle.bodies)
        throw std::logic_error("PhysicalScene camera scratch requires real selected segment and physical bodies");
    const auto& segment=vehicle.segments[selected];
    if(segment.bodyIndexCount<3||!segment.basisIndices)
        throw std::logic_error("PhysicalScene selected segment has no native three-body basis");
    const auto& indices=*segment.basisIndices;
    for(const auto index:{indices.first,indices.second,indices.third})
        if(index<0||index>=vehicle.bodyCount)
            throw std::out_of_range("PhysicalScene selected segment basis index exceeds real body storage");
}
}
GameProcessPhysicalSceneActivation::GameProcessPhysicalSceneActivation(GameProcessFoundation& foundation,
    GameProcessPhysicalControls& controls,GameProcessPhysics& physics,GameProcessInput& input,
    GameProcessPhysicalSceneInput& physicalInput,GameProcessPhysicalSceneEnvironmentReads& environment,
    GameProcessCameraGate& gate,std::uint32_t& resetForDark,ScoreParameters& score) noexcept
    :foundation_(foundation),controls_(controls),physics_(physics),input_(input),physicalInput_(physicalInput),
     environment_(environment),gate_(gate),resetForDark_(resetForDark),score_(score) {}
GameProcessPhysicalSceneActivation::~GameProcessPhysicalSceneActivation() { DeactivateBindings(); }
void GameProcessPhysicalSceneActivation::ActivateBindings() {
    if (activeActivation && activeActivation != this)
        throw std::logic_error("Another PhysicalScene activation owner is already bound");
    activeActivation = this;
}
void GameProcessPhysicalSceneActivation::DeactivateBindings() noexcept {
    if (activeActivation == this) activeActivation = nullptr;
}
GameProcessPhysicalSceneActivation& GameProcessPhysicalSceneActivation::Required() {
    if (!activeActivation) throw std::logic_error("PhysicalScene activation owner has not been bound");
    return *activeActivation;
}
void GameProcessPhysicalSceneActivation::CheckOwners()const {
    if(&GameFoundationBridge::Required()!=&foundation_.Bridge()||
       &GameProcessPhysicalControls::Required()!=&controls_||&GameProcessPhysics::Required()!=&physics_)
        throw std::logic_error("PhysicalScene activation must borrow the sole Foundation/Controls/Physics owners");
    if(!controls_.SceneStorageAlive())
        throw std::logic_error("PhysicalScene activation backing has already been destroyed");
}
void GameProcessPhysicalSceneActivation::CheckCameraBeforeMutation()const {
    CheckOwners();
    if(&GameProcessCameraGate::Required()!=&gate_||
       &GameProcessPhysicalSceneEnvironmentReads::Required()!=&environment_)
        throw std::logic_error("PhysicalScene activation requires the canonical camera gate and Environment getters");
    gate_.Validate();
    const auto& scene=controls_.SceneStorage();
    if(scene.cameraPosition)
        throw std::logic_error("PhysicalScene activation requires previous preview teardown00490F4C");
    if(scene.field174) {
        const auto* value=static_cast<const NativeReplaySceneStage*>(scene.field174);
        if(!value->methods||!value->methods->release)
            throw std::logic_error("PhysicalScene owned stage requires its actual release+0C method");
    }
    if(auto* player=currentPlayer(controls_.CurrentVehicle())) {
        auto* group=SelectedCameraGroup(&gate_.Native());
        if(!group||group->count<=0||player->currentCamera<0)
            throw std::logic_error("PhysicalScene player camera selection requires a real nonempty selected gate group and nonnegative camera index");
    }
    if(auto* vehicle=controls_.CurrentVehicle();vehicle&&!scene.flag315cc) checkVehicleScratch(*vehicle);
    //Validate the actual HardwareInput registry and setup/profile owners before
    //allocating the preview. Connected devices are supported by that same owner.
    physicalInput_.ValidateJoystickBinding();
    (void)GameNewGamePreviewServices::Required(); //existing004B5878 catalog owner
}
PhysicalSceneInputPrefixResult GameProcessPhysicalSceneActivation::PrepareCameraAndPreview() {
    CheckCameraBeforeMutation();
    auto& scene=controls_.SceneStorage();
    scene.cameraCatalog=GamePhysicalCameraCatalog();
    if(scene.cameraCatalog) {
        scene.cameraPosition=CreateNewGamePreviewPosition();
        if(!scene.cameraPosition) throw std::bad_alloc();
    }
    std::memset(&scene.cameraTransform,0,sizeof(scene.cameraTransform));
    scene.cameraTransform.columns[0]=scene.cameraTransform.columns[4]=scene.cameraTransform.columns[8]=1.0f;
    scene.joystick=nullptr;
    const auto input=physicalInput_.PrepareInputs();
    if(scene.field174) {
        auto* stage=static_cast<NativeReplaySceneStage*>(scene.field174);
        stage->methods->release(stage);
        scene.field174=nullptr;
    }
    if(auto* player=currentPlayer(controls_.CurrentVehicle())) {
        auto* group=SelectedCameraGroup(&gate_.Native());
        auto* stage=GameCameraStageAt(group,nullptr,player->currentCamera);
        scene.sceneContext=stage;
        if(!ActivateCameraStage(SelectedCameraGroup(&gate_.Native()),nullptr,stage))
            throw std::runtime_error("PhysicalScene native camera group selection failed (original line0x10E8)");
    } else EnsureCameraStageMask(&gate_.Native(),1);
    auto& gate=gate_.Backing();
    scene.sceneContext=&gate;
    gate.methods->start(&gate);
    gate.methods->forward18(&gate,0);
    if(auto* vehicle=controls_.CurrentVehicle();vehicle&&!scene.flag315cc) {
        float horizontal=0,vertical=0;NativeScoreVector unusedPosition{};
        environment_.ReadAngles(horizontal,vertical);
        environment_.ReadPosition(unusedPosition); //original result remains unused
        NativeScoreTransform scratch;
        ComputeVehicleCameraScratch(*vehicle,horizontal,vertical,scratch);
    }
    scene.field15c=0;scene.flag315c0=0;
    scene.fields164[0]=scene.fields164[1]=0;scene.flag315cc=0;
    return input;
}
PhysicalSceneActivationConfiguration GameProcessPhysicalSceneActivation::ReadConfiguration(void* ini) {
    const auto next=static_cast<float>(PhysicalIniReal(ini,nullptr,"time_next_reset",0));
    const auto dark=static_cast<float>(PhysicalIniReal(ini,nullptr,"time_reset_for_dark",2.0f));
    std::memcpy(&controls_.SceneStorage().fieldsA0[0],&next,4);
    std::memcpy(&resetForDark_,&dark,4); //borrowed canonical0092A780; native field type is rawword
    const auto devices=controls_.LoadDeviceConfiguration();
    const auto damage=physics_.LoadDamageConfiguration(); //actual canonicalEmpty/reset/effect owners
    foundation_.Bridge().LoadScoreParameters(score_);
    return {devices,damage};
}
PhysicalSceneActivationConfiguration GameProcessPhysicalSceneActivation::LoadActivationConfiguration() {
    CheckOwners();ResetIni ini;return ReadConfiguration(ini.reservation);
}
void GameProcessPhysicalSceneActivation::CheckTailBeforeMutation()const {
    CheckOwners();
    auto& runtime=GameInputShortcutServices::Required().runtime;
    if(runtime.names!=input_.NameCell()||!runtime.names||!controls_.SceneStorage().vehicleShortcuts)
        throw std::logic_error("PhysicalScene activation tail requires the sole input-name/vehicle-shortcut owners");
    if(!controls_.CurrentVehicle())
        throw std::logic_error("PhysicalScene activation tail requires the actual canonical current vehicle00931818");
    if(auto* player=currentPlayer(controls_.CurrentVehicle())) {
        checkPlayerDeviceTable(*player);
        if(!GamePlayerServices::Required().names)
            throw std::logic_error("PhysicalScene ADR query requires the player's canonical global-name owner009322E4");
    }
    checkAdrTable(controls_.SceneStorage().firstOwnedTable);
    (void)commandDevmode(foundation_); //validate argv before any mutation
}
PhysicalSceneActivationTail GameProcessPhysicalSceneActivation::ApplyTail(const foundation::DataBlock* devices,bool loaded) {
    CheckTailBeforeMutation();
    auto& scene=controls_.SceneStorage();
    RetainedInputClasses temporary(input_.Names(),scene);
    const std::uint8_t network=SavedProfileNetworkActive()?1:0;
    std::memcpy(reinterpret_cast<unsigned char*>(&scene.fieldsA0[1]),&network,1); //upper3bytes untouched
    input::EnableGuiShortcutSet(scene.vehicleShortcuts,GameInputShortcutServices::Required().runtime);
    scene.flag315ce=0;scene.fieldsA0[2]=0xFFFFFFFFu;
    std::int32_t appended=0;
    if(auto* player=currentPlayer(controls_.CurrentVehicle());player&&devices) {
        auto& names=*GamePlayerServices::Required().names;
        for(std::int32_t i=0;i<devices->BlockCount();++i) {
            const auto* child=devices->GetBlock(i);
            const auto* name=child?child->BlockName():nullptr;
            if(!name) throw std::logic_error("PhysicalScene ADR configuration child has no original block name");
            bool equipped;
            {PlayerDeviceHandle handle(names,name);equipped=player->hasDevice(&handle.value);}
            if(!equipped) continue;
            for(std::int32_t index=1;index<12;++index) {
                if(std::strcmp(name,adrenalineNames[index])) continue;
                bool skip=false;
                if(index==8) { //native00490C88:attack1 is suppressed by equipped attack2
                    PlayerDeviceHandle attack2(names,adrenalineNames[9]);
                    skip=player->hasDevice(&attack2.value);
                }
                if(!skip) {appendAdrIndex(scene.firstOwnedTable,index);++appended;}
                break; //duplicate two_wheel name means index2 is never emitted
            }
        }
    }
    scene.flag315cf=commandDevmode(foundation_)?1:0;
    return {loaded,appended};
}
PhysicalSceneActivationTail GameProcessPhysicalSceneActivation::ApplyControlTail() {
    CheckTailBeforeMutation();
    if(!currentPlayer(controls_.CurrentVehicle())) return ApplyTail(nullptr,false);
    foundation::DataBlock devices;
    const auto loaded=LoadGameDataBlockFile(devices,"resources/cars/adrdevices.blk");
    return ApplyTail(&devices,loaded);
}
PhysicalSceneActivationTail GameProcessPhysicalSceneActivation::ApplyControlTail(const foundation::DataBlock& devices) {
    return ApplyTail(&devices,true);
}
void GameProcessPhysicalSceneActivation::ActivateSceneBody() {
    CheckTailBeforeMutation();CheckCameraBeforeMutation();
    (void)PrepareCameraAndPreview();
    ResetIni ini; //the original local parser survives through the input-ID/ADR tail
    (void)ReadConfiguration(ini.reservation);
    (void)ApplyControlTail();
}
NativeScoreTransform& GameProcessPhysicalSceneActivation::ComputeVehicleCameraScratch(NativeScoreVehicle& vehicle,
    float, float, NativeScoreTransform& output) {
    checkVehicleScratch(vehicle);
    // Activation takes the vehicle pose before applying the view angles.
    auto* segment = VehicleSelectedSegment(&vehicle);
    NativeScoreTransform parent;
    VehicleBodyTransform(segment, nullptr, &parent, vehicle.bodies);
    output = ComposeLocalTransform(parent, segment->captureTransform);
    return output;
}
}
