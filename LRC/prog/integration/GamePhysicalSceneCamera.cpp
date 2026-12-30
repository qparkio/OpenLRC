#include "GamePhysicalSceneCamera.h"
#include "GameProcessPhysicalSceneCallbacks.h"
#include "GameCameraSelection.h"
#include "GameCurrentScene.h"
#include "GameState.h"
#include "GameTrackCamera.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "lifted/Lifted_race.h"
#include "game/GameReplayOrientation.h"
#include "game/GameReplayPose.h"
#include <stdexcept>


namespace lrc::game {
namespace {
void CheckTransformWriter(const void* object) {
    if(!object)return;
    //Borrowed+1c writer ABI, shared by the genuine animation/driver stage.
    //No animation object or method table is created by this adapter.
    const auto* animation=static_cast<const NativeTrackCameraAnimation*>(object);
    if(!animation->methods || !animation->methods->transform)
        throw std::logic_error("PhysicalScene camera requires the actual native transform writer+1c");
}

using Transform = NativeScoreTransform;

Transform blendedCamera(const Transform& from, const Transform& to, float t, OrientationSource first) {
    NativeReplaySample start{}, end{};
    EncodeReplayPose(start, from, first);
    EncodeReplayPose(end, to, OrientationSource::CameraTarget);
    ReplayPose pose(start);
    pose.blend(end, t, ReplayPose::Basis::Camera);
    return pose.matrix();
}

void readTransform(void* writer, Transform& output) {
    auto* camera = static_cast<NativeTrackCameraAnimation*>(writer);
    CheckTransformWriter(camera);
    Transform inverse{};
    camera->methods->transform(camera, &inverse, &output);
}

NativeReplaySceneStage* startingCamera(NativeReplaySceneGate& gate, NativeScoreVehicle& vehicle) {
    if (gate.groupCount > 0 && !gate.groups) throw std::logic_error("Missing camera groups");
    for (int i = 0; i < gate.groupCount; ++i) {
        auto* group = gate.groups[i];
        if (!group || !group->count) continue;
        if (!group->entries) throw std::logic_error("Missing camera stages");
        auto* first = group->entries[0];
        if (first && (!first->methods || !first->methods->queryController))
            throw std::logic_error("Missing camera controller query");
    }
    auto* controller = reinterpret_cast<NativeReplayCameraController*>(&vehicle.controller);
    auto* group = FindCameraGroup(&gate, nullptr, controller);
    return group ? FindNamedCameraStage(group, nullptr, "start") : nullptr;
}

void sceneCamera(NativePhysicalSceneStorage& scene, Transform& output, NativeScoreVehicle*& current,
                 NativeReplaySceneGate& gate, const NativeGameCarNetwork& network) {
    auto* catalog = static_cast<NativeTrackCameraCatalog*>(scene.cameraCatalog);
    if (catalog && catalog->poses.count && current && current->resetting) {
        output = scene.cameraTransform;
        return;
    }
    if (current && network.countdown > 1) {
        if (auto* start = startingCamera(gate, *current)) {
            readTransform(start, output);
            if (network.countdown < 3 && scene.sceneContext) {
                Transform chase = output;
                readTransform(scene.sceneContext, chase);
                const float weight = float((double(network.countdown) - 1) * .5);
                output = blendedCamera(chase, output, weight, OrientationSource::Countdown);
            }
            return;
        }
    }

    if (current && current->driverControlState && current->gestureStage) {
        readTransform(current->driverControlState, output);
        // The driver can change the active view from its transform callback.
        if (current && scene.sceneContext && (current->gestureStage == 1 || current->gestureStage == 3)) {
            const double duration = current->gestureDelay;
            const double progress = duration > 0 ? current->gestureElapsed / duration : 1;
            float weight = progress > 1 ? 1.f : float(progress);
            if (current->gestureStage == 3) weight = 1.f - weight;
            Transform chase = output;
            readTransform(scene.sceneContext, chase);
            output = blendedCamera(chase, output, weight, OrientationSource::Recorded);
        }
        return;
    }
    if (scene.sceneContext) {
        readTransform(scene.sceneContext, output);
        const auto* p = output.columns + 9;
        SetPhysicalSceneEnvironmentPosition006F48E0(p[0], p[1], p[2]);
    }
}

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
    if (vehicle->gestureStage) return;

    // Releasing rear view restores the group entry. Resolve it before drawing
    // because the gate can still cache the previous stage pointer.
    auto* animation=reinterpret_cast<NativeTrackCameraAnimation*>(CurrentGameCameraStage(&gate));
    if(!animation || !animation->methods)return;
    const auto advance=reinterpret_cast<std::uintptr_t>(animation->methods->advance);
    // Chase2 and Fixed evaluate on activation. Chase3 already tracks its reset.
    // Publish the fresh pose before drawing, including the native countdown blend.
    if(advance==reinterpret_cast<std::uintptr_t>(lrcVt_009cb564[6]) ||
       advance==reinterpret_cast<std::uintptr_t>(&UpdateFixedRaceCamera) ||
       (advance==reinterpret_cast<std::uintptr_t>(lrcVt_009cb644[6]) && HasPendingChase3Reset(*animation)))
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
    *out = blendedCamera(*first, *second, fraction, OrientationSource::Recorded);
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
    auto* vehicle = controls.CurrentVehicle();
    const auto mode = vehicle ? vehicle->gestureStage : 0;
    bool carCamera=false;
    if(vehicle && mode==0 && !vehicle->resetting &&
       runtime.state.carNetwork.countdown<=1.f &&
       scene->sceneContext==&selection.gate && !ScoreReplayServices::Required().PlaybackEnabled()) {
        auto* animation=reinterpret_cast<NativeTrackCameraAnimation*>(CurrentGameCameraStage(&selection.gate));
        carCamera=animation && animation->methods &&
            reinterpret_cast<std::uintptr_t>(animation->methods->advance)==reinterpret_cast<std::uintptr_t>(lrcVt_009cb644[6]);
        // Input can switch stages after the previous camera advances. Apply the
        // new stage's pending reset at zero elapsed time before the renderer
        // reads its pose. The advance identity proves this exact native layout.
        // The native advance clears the pending flag after producing the pose.
        if(carCamera && HasPendingChase3Reset(*animation)) {
            animation->methods->advance(animation,0.f);
        }
    }
    sceneCamera(*scene, *out, controls.CurrentVehicle(), selection.gate, runtime.state.carNetwork);
    return 1;
}
}
