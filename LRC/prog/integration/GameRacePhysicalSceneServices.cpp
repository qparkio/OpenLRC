#include "GameRacePhysicalSceneServices.h"

#include "GameProcessFoundation.h"
#include "GameProcessPhysics.h"
#include "GameProcessPhysicalObjects.h"
#include "GameProcessPhysicalConsole.h"
#include "GameProcessPhysicalSceneInput.h"
#include "GameRacePlayerVehicleBindings.h"
#include "GameSceneFileServices.h"
#include "game/GameCarNetwork.h"
#include "game/GameCarPlayer.h"
#include "game/GameGarageVisualServices.h"
#include "GameHudState.h"
#include "game/GamePhysicsConfiguration.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "game/LadaGameMode.h"
#include "game/TrackInfo.h"
#include "gui/GameNewGamePreview.h"
#include "recovery/foundation_lifecycle.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameRacePhysicalSceneServices* activePhysicalRace;

//The six existing native selection bodies are reused as private leaf code.
//They contain no global storage or lifecycle registration. Their required
//group/gate arguments always come from the same GameProcessCameraGate owner.
#include "GameRacePhysicalSceneNative.inc"

NativeReplaySceneStage* GroupCurrent(NativeReplaySceneGroup& group) noexcept {
    const auto selected=group.selected;
    return selected>=0&&selected<group.count?group.entries[selected]:nullptr; //006E0264
}
void StartContext(void* context) {
    using Start=void (__thiscall*)(void*);
    using Forward=void (__thiscall*)(void*,std::uint32_t);
    auto* table=*static_cast<const std::uintptr_t* const*>(context);
    reinterpret_cast<Start>(table[4])(context); //native+10
    //0049D3A3 reloads the canonical context cell after the first callback.
    context=GameRacePhysicalSceneServices::Required().SceneStorage().sceneContext;
    table=*static_cast<const std::uintptr_t* const*>(context);
    reinterpret_cast<Forward>(table[6])(context,0); //native+18,RET4
}
void ResetVisual(NativeGarageVisualResource* visual) { //0041E784
    if(visual->paint) ResetGaragePaintableTexture(visual->paint); //0041EBA4
}
struct RestartCommand final {
    NativeScoreString text{0,0,nullptr,lrc_score_host::stringAllocator};
    RestartCommand() {
        //0049D6BC..0049D721 performs the captured String allocation itself.
        //The20-byte literal includes its NUL. The OOM branch still dispatches
        //the unmodified empty header, as the original does.
        auto* allocator=text.allocator;
        auto* bytes=static_cast<char*>(allocator->methods->reallocate(allocator,nullptr,20));
        const auto usable=allocator->methods->blockSize(allocator,bytes);
        if(bytes) {
            text={static_cast<std::int32_t>(usable),20,bytes,allocator};
            std::memcpy(bytes,"echo'Restart Scene'",20);
        }
    }
    ~RestartCommand() {
        if(text.characters) text.allocator->methods->release(text.allocator,text.characters);
    }
};
void NotifyRestart(NativeScoreModifierOwner* owner) {
    RestartCommand command;
    using Operation=void (__thiscall*)(NativeScoreModifierOwner*,const NativeScoreString*);
    reinterpret_cast<Operation>(owner->methods->unknown10[0])(owner,&command.text); //+10,RET4
}
void DeleteSpatialLeaf(ScoreNativeTable<NativeScoreVehicle*>* leaf) { //00471FE4,flags1
    leaf->release();
    lrc_score_host::releaseAnyMemory(leaf);
}
void DeleteSpatialBranch(NativePhysicalSpatialBranch* branch,std::int32_t span) { //00472328
    const auto half=span>>1;
    for(auto& link:branch->children) if(link.branch) {
        if(half==1) DeleteSpatialLeaf(link.leaf);
        else DeleteSpatialBranch(link.branch,half);
    }
    lrc_score_host::releaseAnyMemory(branch);
}
void ReleasePlacementMembers(NativeRacePhysicalPlacementRecord& row) {
    //004AE089 then004AE0B3: reverse-order captured String destruction.
    if(row.second.characters) row.second.allocator->methods->release(row.second.allocator,row.second.characters);
    if(row.first.characters) row.first.allocator->methods->release(row.first.allocator,row.first.characters);
}
} //namespace

void __fastcall SelectRaceCameraGroup(NativeCameraGateBacking* gate,void*,
    std::int32_t index,std::uint8_t force) { //006E0470
    if(index==gate->selected&&!force) return;
    gate->selected=index;
    auto* group=gate->groupRecords.entries[index];
    const auto selected=group->selected;
    if(GroupCurrent(*group)) {
        //The original reloads the entry for the actual stop virtual call.
        auto* stage=GroupCurrent(*group);
        stage->methods->stop(stage);
    }
    group->selected=selected; //captured before stop,even if callback mutated it
    if(selected!=-1&&GroupCurrent(*group)) {
        auto* stage=group->entries[selected];
        stage->methods->start(stage);
    }
    gate->current=GroupCurrent(*gate->groupRecords.entries[index]);
}
NativeReplaySceneGroup* __fastcall BindRaceCameraController(NativeCameraGateBacking* gate,
    void*,const void* desired,std::uint8_t force) { //006E040C
    for(std::int32_t i=0;i<gate->groupRecords.count;++i) {
        if(static_cast<const void*>(QueryGameCameraController(gate->groupRecords.entries[i]))!=desired) continue;
        SelectRaceCameraGroup(gate,nullptr,i,force);
        return gate->groupRecords.entries[i]; //original reloads after callbacks
    }
    return nullptr;
}
void __fastcall SetGameRaceNetworkCountdown(NativeGameCarNetwork* network,void*,
    float delay,std::int32_t laps) { //0046AC2C
    network->started=0;
    network->finished=0;
    network->finishNotified=0;
    network->lapLimit=laps;
    std::memcpy(&network->countdown,&delay,4); //native MOV,not float arithmetic
    network->rankingElapsed=0.0f;
    for(std::int32_t i=0;i<lrc_score_players::getActivePlayerCount();++i) {
        auto* player=lrc_score_players::getActivePlayer(i);
        if(player&&player->liveCar) player->liveCar->resetRequested=1; //actual byte+10
    }
}

GameRacePhysicalSceneServices::GameRacePhysicalSceneServices(GameProcessFoundation& process,
    GameModeServices& mode,GameProcessPhysics& physics,GameProcessPhysicalControls& controls,
    GameProcessCameraGate& gate,GameProcessPhysicalObjects& objects,GameProcessPhysicalConsole& console,
    GameProcessPhysicalSceneInput& input,GameVehiclePhysicalRuntime& physical,
    ScoreReplayServices& replay,GameTrackCatalogServices& tracks,
    ScoreNativeTable<NativeRacePhysicalPlacementRecord>& placements,std::int32_t& laps) noexcept
    :process_(process),mode_(mode),physics_(physics),controls_(controls),gate_(gate),objects_(objects),
     console_(console),input_(input),physical_(physical),replay_(replay),tracks_(tracks),
     placements_(placements),lapLimit_(laps) {}
GameRacePhysicalSceneServices::~GameRacePhysicalSceneServices() {DeactivateBindings();}
void GameRacePhysicalSceneServices::ActivateBindings() {
    if(activePhysicalRace&&activePhysicalRace!=this)
        throw std::logic_error("Original race physical lifecycle already has a process binding");
    if(&GameModeServices::Required()!=&mode_||&GameProcessPhysics::Required()!=&physics_||
       &GameProcessPhysicalControls::Required()!=&controls_||&GameProcessCameraGate::Required()!=&gate_||
       &GameProcessPhysicalObjects::Required()!=&objects_||&GameProcessPhysicalConsole::Required()!=&console_||
       &GameVehiclePhysicalRuntime::Required()!=&physical_||ScoreReplayServices::Bound()!=&replay_||
       &GameTrackCatalogServices::Required()!=&tracks_||&physical_.world!=&physics_.World()||
       &physical_.state.replayGate!=&gate_.Native()||&physical_.state.selectedVehicle!=&controls_.CurrentVehicle()||
       &physical_.state.sceneContext!=&controls_.SceneStorage().sceneContext||
       &replay_.NativeState().vehicles!=&physics_.World().state.vehicles93130c)
        throw std::logic_error("Race physical lifecycle requires the sole canonical scene/gate/vehicle owners");
    if(!placements_.allocator)
        throw std::logic_error("Native00931880 Tab must retain its004AE160 captured Manager2 allocator");
    activePhysicalRace=this;
}
void GameRacePhysicalSceneServices::DeactivateBindings() noexcept {
    if(activePhysicalRace==this) activePhysicalRace=nullptr;
}
GameRacePhysicalSceneServices& GameRacePhysicalSceneServices::Required() {
    if(!activePhysicalRace) throw std::logic_error("Original race physical lifecycle is not bound");
    return *activePhysicalRace;
}
NativePhysicalSceneStorage& GameRacePhysicalSceneServices::SceneStorage() noexcept {return controls_.SceneStorage();}
NativeScoreVehicle*& GameRacePhysicalSceneServices::CurrentVehicle() noexcept {return controls_.CurrentVehicle();}

void GameRacePhysicalSceneServices::Initialize() { //0049D328
    CurrentVehicle()=lrc_score_players::getLocalPlayer()
        ?PhysicalPlayerVehicle(lrc_score_players::getLocalPlayer()):nullptr; //0049D346,FIRST publication
    auto* network=CurrentGameCarNetwork();
    SelectRaceSceneTiming(reinterpret_cast<NativeHudSceneTiming*>(network)); //006D127C
    auto& gate=gate_.Backing();
    BindRaceCameraController(&gate,nullptr,CurrentVehicle()?&CurrentVehicle()->controller:nullptr,1);
    raceCameraValidateStage(&gate,nullptr,1); //006E074C
    auto& scene=SceneStorage();
    if(scene.field174) scene.sceneContext=scene.field174;
    else {
        if(CurrentVehicle()&&CurrentVehicle()->gameOwner&&CurrentVehicle()->gameOwner->player) {
            auto* group=raceCameraSelectedGroup(&gate); //006E085C
            const auto camera=CurrentVehicle()->gameOwner->player->currentCamera;
            scene.sceneContext=raceCameraGroupStage(group,nullptr,camera); //006DFD98
            group=raceCameraSelectedGroup(&gate);
            if(!raceCameraSelectStage(group,nullptr,static_cast<NativeReplaySceneStage*>(scene.sceneContext))) {
                const char* source="../..\\LRC/prog/car\\vehicle.cpp";
                process_.Diagnostics().SetContext(source,0x10e8);
                process_.Diagnostics().FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n",
                    source,0x10e8,"CMcarctrl::init_camera","tdCamPool.GetCur()->Activate(camera)");
            }
        } else raceCameraValidateStage(&gate,nullptr,1);
        scene.sceneContext=&gate; //0049D526 unconditionally replaces the selected stage
    }
    if(scene.sceneContext) StartContext(scene.sceneContext);
    for(std::int32_t i=0;i<lrc_score_players::getActivePlayerCount();++i) {
        auto* player=lrc_score_players::getActivePlayer(i);
        if(!player||!PhysicalPlayerVehicle(player)) continue;
        auto* vehicle=PhysicalPlayerVehicle(player); //original second getter call
        auto* visual=reinterpret_cast<NativeGarageVehicleVisual*>(vehicle); //verified+230/+654 native view
        if(visual->setup->resource) ResetVisual(visual->setup->resource);
        if(visual->additionalResource) ResetVisual(visual->additionalResource);
        if(player==lrc_score_players::getLocalPlayer()) vehicle->flags250|=0x10000000u;
    }
    if(auto* race=tracks_.Get().getCurrentRace()) {
        NativeRaceModeName(race->mode); //004FD020,original discarded call
        if(race->mode==5) {
            const auto last=lrc_score_players::getActivePlayerCount()-1;
            race->laps=last<1?1:last;
        } else if(race->mode==8) race->laps=1;
        lapLimit_=race->laps;
    }
    //00453994 is the actual RET-only leaf.
    SetGameRaceNetworkCountdown(network,nullptr,physics_.SceneSettings().delay,lapLimit_);
    foundation::ResetEngineTime(process_.Time(),process_.Clock()); //00793D44
}

void GameRacePhysicalSceneServices::ResetPhysicalClasses() { //00476A04
    auto& classes=physics_.World().classes;
    for(std::int32_t i=0;i<classes.count;++i) if(classes.entries[i].name) {
        auto* allocator=lrc_score_host::manager2Allocator; //current009B6A2C for EACH name
        allocator->methods->release(allocator,const_cast<char*>(classes.entries[i].name));
    }
    classes.release(); //captured outer009312CC,not the current manager
}
void GameRacePhysicalSceneServices::ClearPlacementRecords() { //004ADFBC
    for(std::int32_t i=placements_.count-1;i>=0;--i) {
        auto& row=placements_.entries[i];
        if(row.sector) {
            auto* sector=row.sector; //004ADF9C retains its ECX across the body
            DestroyGameSectorNode(sector); //004ADF9C body006D6E80
            lrc_score_host::releaseAnyMemory(sector); //deleting flags1
            row.sector=nullptr;
        }
        row.field20=0;
        ReleasePlacementMembers(placements_.entries[i]); //004AE05B reloads the canonical Tab
        placements_.erase(i); //actual forward tail memmove,outer capacity retained
    }
}
void GameRacePhysicalSceneServices::ClearPhysicalVehicles() { //004720E0
    CurrentVehicle()=nullptr; //0049D56C
    auto& world=physics_.World();
    auto& vehicles=world.state.vehicles93130c;
    for(std::int32_t i=0;i<vehicles.count;++i) if(auto* vehicle=vehicles.entries[i]) {
        using Deactivate=void (__thiscall*)(NativeScoreVehicle*);
        reinterpret_cast<Deactivate>(vehicle->methods->unknown80[1])(vehicle); //native+84
        vehicle=vehicles.entries[i]; //callback may clear/replace the registry entry
        if(vehicle) vehicle->methods->destroy(vehicle,1); //native+10,RET4
    }
    vehicles.release();
    world.spatial.activeVehicles.release();
    world.state.stepVehicles.count=0; //0047218C retains00931250 allocation/capacity
    world.state.vehicles931260.release();
    for(std::int32_t i=0;i<world.spatial.cells.count;++i) if(auto* root=world.spatial.cells.entries[i]) {
        const auto half=world.spatial.span>>1;
        for(auto& child:root->branch.children) if(child.branch) {
            if(half==1) DeleteSpatialLeaf(child.leaf);
            else DeleteSpatialBranch(child.branch,half);
        }
        lrc_score_host::releaseAnyMemory(root);
    }
    world.spatial.cells.release();
    if(!world.state.boundsPending) {
        world.state.boundsPending=1;
        for(auto& value:world.state.spatialBounds.minimum) value=0;
        for(auto& value:world.state.spatialBounds.maximum) value=-1;
    }
    world.state.vehicles931290.count=0; //retains the captured render-row allocation
    if(world.spatial.queuedVehicles.count) {
        auto& queued=world.spatial.queuedVehicles;
        for(std::int32_t i=0;i<queued.count;++i) if(queued.entries[i]) {
            const NativeScoreVector distant{1000.0f,100000.0f,1000.0f}; //raw447A/47C35000/447A
            PlacePhysicalVehicle(queued.entries[i],nullptr,&distant); //00472388
            queued.entries[i]=nullptr;
        }
        queued.count=0;
    }
    ClearPlacementRecords(); //004722EB deliberately repeats the earlier clear
}
void GameRacePhysicalSceneServices::Release() { //0049D574
    objects_.ClearClasses(); //00699BF8
    auto& scene=SceneStorage();
    scene.sceneContext=nullptr;
    SetGameSceneActivation(nullptr); //006D237C,actual old-scene deactivation
    if(scene.cameraPosition&&scene.cameraCatalog) DeleteNewGamePreviewPosition(scene.cameraPosition,1);
    scene.cameraCatalog=nullptr;
    scene.cameraPosition=nullptr;
    scene.sceneContext=nullptr;
    if(scene.field174) {
        auto* stage=static_cast<NativeReplaySceneStage*>(scene.field174);
        stage->methods->release(stage); //native+0C,RET0
        scene.field174=nullptr;
    }
    input_.ClearInputs(); //same+88,+8C,+90,+94,+98,all destroy then zero
    scene.field9c=0;
    ResetPhysicalClasses(); //00476A04
    RemoveAndNotifyGameNativeConsoleProcessor(&console_.Processor()); //0067CDE8
    auto& vehicles=physics_.World().state.vehicles93130c;
    for(std::int32_t i=0;i<vehicles.count;++i)
        if(vehicles.entries[i]&&vehicles.entries[i]->collisionOwner) NotifyRestart(vehicles.entries[i]->collisionOwner);
    ClearPlacementRecords(); //004ADFBC
    SelectRaceSceneTiming(nullptr); //006D127C
    scene.sceneContext=nullptr;
    gate_.Clear(); //006E0064,genuine owned groups/stages
    CurrentVehicle()=nullptr; //0049D798
    ClearPhysicalVehicles(); //004720E0
    SelectGameHudVehicle(nullptr); //0051FBB8
}

void InitializeGameRacePhysicalScene() {GameRacePhysicalSceneServices::Required().Initialize();}
void ReleaseGameRacePhysicalScene() {GameRacePhysicalSceneServices::Required().Release();}
void ClearGameRacePhysicalPlacementRecords() {GameRacePhysicalSceneServices::Required().ClearPlacementRecords();}
void ClearGameRacePhysicalVehicles() {GameRacePhysicalSceneServices::Required().ClearPhysicalVehicles();}
}
