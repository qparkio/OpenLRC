#include "GamePhysicalSceneCamera.h"
#include "GameProcessPhysicalSceneCallbacks.h"
#include "GameCameraSelection.h"
#include "GameCurrentScene.h"
#include "GameState.h"
#include "GameTrackCamera.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "lifted/Lifted_race.h"
#include <cstring>
#include <stdexcept>

extern "C" void lrcFn_004c27d0();
extern "C" void lrcFn_004b73b8();

//These existing recovered bodies retain ECX/RET04 despite the generated
//declaration spelling. Reuse their real gate/name lookup, not another registry.
namespace lrc::game::physical_native {
void __cdecl Native006e0890();
void __cdecl Native006dfdb8();
}

namespace lrc::game {
namespace {
NativeScoreVehicle** physicalCameraVehicleCell;
NativeReplaySceneGate* physicalCameraGate;

void CheckTransformWriter(const void* object) {
    if(!object)return;
    //Borrowed+1c writer ABI, shared by the genuine animation/driver stage.
    //No animation object or method table is created by this adapter.
    const auto* animation=static_cast<const NativeTrackCameraAnimation*>(object);
    if(!animation->methods || !animation->methods->transform)
        throw std::logic_error("PhysicalScene camera requires the actual native transform writer+1c");
}

NativeReplaySceneGroup* __fastcall physicalCameraFindController(NativeReplaySceneGate* gate,
    void*,NativeReplayCameraController* controller) {
    if(gate!=physicalCameraGate)
        throw std::logic_error("PhysicalScene camera lookup requires the canonical replay gate00931420");
    if(gate->groupCount>0 && !gate->groups)
        throw std::logic_error("PhysicalScene camera gate has no actual group storage");
    //The native lookup invokes only the first stage's queryController+08.
    //Check that required interface without evaluating it a second time.
    if(controller)for(std::int32_t i=0;i<gate->groupCount;++i) {
        const auto* group=gate->groups[i];
        if(!group || group->count<=0)continue;
        if(!group->entries)
            throw std::logic_error("PhysicalScene camera group has no actual stage storage");
        const auto* first=group->entries[0];
        if(first && (!first->methods || !first->methods->queryController))
            throw std::logic_error("PhysicalScene camera stage has no native controller query+08");
    }
    return reinterpret_cast<NativeReplaySceneGroup*(__thiscall*)(NativeReplaySceneGate*,
        NativeReplayCameraController*)>(&physical_native::Native006e0890)(gate,controller);
}
NativeReplaySceneStage* __fastcall physicalCameraFindStart(NativeReplaySceneGroup* group,
    void*,const char* name) {
    //00494097 dereferences the matched group unconditionally. Make an absent
    //genuine controller group an explicit boundary before writing the camera.
    if(!group)
        throw std::logic_error("PhysicalScene camera has no genuine current-vehicle controller group");
    if(group->count>0 && !group->entries)
        throw std::logic_error("PhysicalScene camera start lookup has no actual stage storage");
    for(std::int32_t i=0;i<group->count;++i)if(!group->entries[i])
        throw std::logic_error("PhysicalScene camera start lookup contains an absent stage");
    auto* stage=reinterpret_cast<NativeReplaySceneStage*(__thiscall*)(NativeReplaySceneGroup*,
        const char*)>(&physical_native::Native006dfdb8)(group,name);
    CheckTransformWriter(stage);
    return stage;
}

#include "GamePhysicalSceneCameraNative.inc"

//Pointer bindings only, not copied native state. A nested call or exception
//restores the caller's binding; this stage allocates no owned resource.
struct PhysicalCameraBindingLease {
    NativeScoreVehicle** previousVehicle=physicalCameraVehicleCell;
    NativeReplaySceneGate* previousGate=physicalCameraGate;
    PhysicalCameraBindingLease(NativeScoreVehicle*& vehicle,NativeReplaySceneGate& gate) noexcept {
        physicalCameraVehicleCell=&vehicle;physicalCameraGate=&gate;
    }
    ~PhysicalCameraBindingLease() {
        physicalCameraVehicleCell=previousVehicle;physicalCameraGate=previousGate;
    }
};
bool HasPendingChase3Reset(const NativeTrackCameraAnimation& animation) noexcept {
    return reinterpret_cast<const std::uint8_t*>(&animation)[0xf9]!=0;
}

void EvaluateNewlySelectedCarView(NativePhysicalSceneStorage& scene,NativeReplaySceneGate& gate) {
    if(!scene.initialized || scene.sceneContext!=&gate ||
       static_cast<const void*>(GameCurrentScene())!=static_cast<const void*>(&scene))
        return;

    auto& controls=GameProcessPhysicalControls::Required();
    auto& runtime=GameVehiclePhysicalRuntime::Required();
    auto* vehicle=controls.CurrentVehicle();
    if(&controls.SceneStorage()!=&scene || !controls.SceneStorageAlive() ||
       &runtime.state.replayGate!=&gate || !vehicle || vehicle->resetting ||
       ScoreReplayServices::Required().PlaybackEnabled())
        return;
    std::int32_t mode=0;
    std::memcpy(&mode,vehicle->unknown994,sizeof(mode));
    if(mode!=0)return;

    // Releasing rear view restores the group entry. Resolve it before drawing
    // because the gate can still cache the previous stage pointer.
    auto* animation=reinterpret_cast<NativeTrackCameraAnimation*>(CurrentGameCameraStage(&gate));
    if(!animation || !animation->methods)return;
    const auto advance=reinterpret_cast<std::uintptr_t>(animation->methods->advance);
    // Chase2 and Fixed evaluate on activation. Chase3 already tracks its reset.
    // Publish the fresh pose before drawing, including the native countdown blend.
    if(advance==reinterpret_cast<std::uintptr_t>(&lrcFn_004b73b8) ||
       advance==reinterpret_cast<std::uintptr_t>(&UpdateFixedRaceCamera) ||
       (advance==reinterpret_cast<std::uintptr_t>(&lrcFn_004c27d0) && HasPendingChase3Reset(*animation)))
        animation->methods->advance(animation,0.f);
}
}

std::uint8_t DispatchGameSceneShortcut(NativeReplaySceneActivation* activation,const std::int32_t* classId) {
    const auto& methods=GameExtendedSceneDispatch(*activation);
    auto* scene=&raceVehiclePhysics.get<NativePhysicalSceneStorage, 0x160>();
    constexpr std::size_t nextView=24, previousView=25;
    if(static_cast<void*>(activation)!=static_cast<void*>(scene) ||
       (*classId!=scene->vehicleClasses[nextView] && *classId!=scene->vehicleClasses[previousView]))
        return methods.shortcut(activation,classId);

    auto& gate=raceVehiclePhysics.get<NativeReplaySceneGate, 0x120>();
    auto* former=gate.current;
    const auto handled=methods.shortcut(activation,classId);
    if(handled && gate.current!=former)
        EvaluateNewlySelectedCarView(*scene,gate);
    return handled;
}

void DispatchGameSceneBeginFrame(NativeReplaySceneActivation* activation,std::uint32_t first,std::uint32_t second) {
    const auto& methods=GameExtendedSceneDispatch(*activation);
    auto* scene=&raceVehiclePhysics.get<NativePhysicalSceneStorage, 0x160>();
    if(static_cast<void*>(activation)!=static_cast<void*>(scene)) {
        methods.beginFrame(activation,first,second);
        return;
    }

    const bool hadRearView=scene->field15c!=0;
    methods.beginFrame(activation,first,second);
    if(hadRearView!=(scene->field15c!=0))
        EvaluateNewlySelectedCarView(*scene,raceVehiclePhysics.get<NativeReplaySceneGate, 0x120>());
}

void __stdcall BlendPhysicalSceneCamera00495220(NativeScoreTransform* out,
    const NativeScoreTransform* first,const NativeScoreTransform* second,float fraction) {
    if(!out || !first || !second)
        throw std::invalid_argument("Native physical camera blend requires three actual transform buffers");
    physicalCameraBlendNative(out,first,second,fraction);
}

std::uint32_t __fastcall GetPhysicalSceneCamera00493FAC(NativePhysicalSceneStorage* scene,
    void*,NativeScoreTransform* out) {
    if(!scene || !out)
        throw std::invalid_argument("Native PhysicalScene camera requires scene backing and output storage");
    //Full runtime remains mandatory even when its CarNetwork subset has been
    //constructed early. Reject BEFORE reading a vehicle or mutating output.
    auto& runtime=GameVehiclePhysicalRuntime::Required();
    auto& controls=GameProcessPhysicalControls::Required();
    auto& callbacks=GameProcessPhysicalSceneCallbacks::Required();
    auto& selection=GameCameraSelectionServices::Required();
    if(scene!=&controls.SceneStorage() || scene!=&callbacks.SceneStorage() ||
       !controls.SceneStorageAlive() ||
       &runtime.state.selectedVehicle!=&controls.CurrentVehicle() ||
       &runtime.state.sceneContext!=&scene->sceneContext ||
       &runtime.state.replayGate!=&selection.gate ||
       CurrentGameCarNetwork()!=&runtime.state.carNetwork)
        throw std::logic_error("PhysicalScene camera requires the same canonical scene, vehicle, gate and CarNetwork cells");
    CheckTransformWriter(scene->sceneContext);
    auto* vehicle=controls.CurrentVehicle();
    std::int32_t mode=0;
    if(vehicle) {
        std::memcpy(&mode,vehicle->unknown994,sizeof(mode)); //00495112,+994 mode
        if(mode!=0)CheckTransformWriter(vehicle->driverControlState);
    }
    PhysicalCameraBindingLease binding(controls.CurrentVehicle(),selection.gate);
    bool carCamera=false;
    if(vehicle && mode==0 && !vehicle->resetting &&
       runtime.state.carNetwork.countdown<=1.f &&
       scene->sceneContext==&selection.gate && !ScoreReplayServices::Required().PlaybackEnabled()) {
        auto* animation=reinterpret_cast<NativeTrackCameraAnimation*>(CurrentGameCameraStage(&selection.gate));
        carCamera=animation && animation->methods &&
            reinterpret_cast<std::uintptr_t>(animation->methods->advance)==reinterpret_cast<std::uintptr_t>(&lrcFn_004c27d0);
        // Input can switch stages after the previous camera advances. Apply the
        // new stage's pending reset at zero elapsed time before the renderer
        // reads its pose. The advance identity proves this exact native layout.
        // The native advance clears the pending flag after producing the pose.
        if(carCamera && HasPendingChase3Reset(*animation)) {
            animation->methods->advance(animation,0.f);
        }
    }
    const auto result=physicalCameraNative(scene,nullptr,out); //complete native no-FH body
    return result;
}
}
