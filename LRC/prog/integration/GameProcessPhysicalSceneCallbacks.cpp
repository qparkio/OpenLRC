#include "GameProcessPhysicalSceneCallbacks.h"
#include "GameProcessFoundation.h"
#include "GameInputShortcuts.h"
#include "GameTrackCamera.h"
#include "gui/GameNewGamePreview.h"
#include "game/ScoreReplayServices.h"
#include <cmath>
#include <stdexcept>

namespace lrc::game {
namespace {
GameProcessPhysicalSceneCallbacks* activePhysicalSceneCallbacks;
NativeGameEditorEnvironment** physicalSceneEnvironmentCell;
NativeScoreVector* physicalSceneDefaultPosition;
input::GuiShortcutRegistry* physicalSceneShortcutRegistry;
void setEnvironmentAngles(float horizontal, float vertical) {
    if (auto* controller = *physicalSceneEnvironmentCell) {
        controller->horizontalAngle = horizontal;
        controller->verticalAngle = vertical;
    }
}

void setEnvironmentPosition(float x, float y, float z) {
    NativePhysicalSceneEnvironmentState environment{*physicalSceneEnvironmentCell, *physicalSceneDefaultPosition};
    environment.SetPositionAndInverse({x, y, z});
}

void deactivateScene(NativePhysicalSceneStorage& scene) {
    NativeScoreTransform pose{{1,0,0, 0,1,0, 0,0,1, 0,0,0}};
    if (auto* animation = static_cast<NativeTrackCameraAnimation*>(scene.sceneContext)) {
        alignas(4) std::uint8_t result[0x28];
        animation->methods->transform(animation, result, &pose);
    }
    const double x = pose.columns[6], y = pose.columns[7], z = pose.columns[8];
    const auto horizontal = float(std::atan2(z, x) - 1.57079637f);
    const auto vertical = float(std::atan2(y, std::sqrt(x * x + z * z)));
    setEnvironmentPosition(pose.columns[9], pose.columns[10], pose.columns[11]);
    setEnvironmentAngles(horizontal, vertical);
    input::DisableGuiShortcutSet(scene.vehicleShortcuts, *physicalSceneShortcutRegistry);
    if (scene.cameraPosition && scene.cameraCatalog)
        DeleteNewGamePreviewPosition(scene.cameraPosition, 1);
    scene.cameraCatalog = nullptr;
    scene.cameraPosition = nullptr;
    scene.sceneContext = nullptr;
    if (auto* stage = static_cast<NativeReplaySceneStage*>(scene.field174)) {
        stage->methods->release(stage);
        scene.field174 = nullptr;
    }
    for (auto* effect : scene.inputObjects) if (effect) effect->destroy();
    for (auto& raw : scene.inputObjects) raw = nullptr;
    scene.joystick = nullptr;
    auto& table = scene.firstOwnedTable;
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
    table.entries = nullptr;
    table.count = table.capacity = 0;
}
}
GameProcessPhysicalSceneCallbacks::GameProcessPhysicalSceneCallbacks(GameProcessFoundation& foundation,
    GameProcessPhysicalControls& controls,input::GuiShortcutRuntime& shortcuts,
    NativePhysicalSceneEnvironmentState environment) noexcept
    :foundation_(foundation),controls_(controls),shortcuts_(shortcuts),environment_(environment) {}
GameProcessPhysicalSceneCallbacks::~GameProcessPhysicalSceneCallbacks() {DeactivateBindings();}
void GameProcessPhysicalSceneCallbacks::CheckBindings() const {
    if(activePhysicalSceneCallbacks!=this || physicalSceneEnvironmentCell!=&environment_.controller ||
       physicalSceneDefaultPosition!=&environment_.defaultPosition ||
       physicalSceneShortcutRegistry!=&shortcuts_.registry)
        throw std::logic_error("PhysicalScene callbacks require the canonical environment009a1ed4/defaultPosition009a1ec8 cell binding");
    if(&GameFoundationBridge::Required()!=&foundation_.Bridge() ||
       &GameProcessPhysicalControls::Required()!=&controls_ ||
       &GameInputShortcutServices::Required().runtime!=&shortcuts_)
        throw std::logic_error("PhysicalScene callbacks require the existing canonical foundation, control backing and shortcut registry");
}
void GameProcessPhysicalSceneCallbacks::ActivateBindings() {
    if(activePhysicalSceneCallbacks && activePhysicalSceneCallbacks!=this)
        throw std::logic_error("The sole PhysicalScene callback adapter is already bound");
    if(&GameFoundationBridge::Required()!=&foundation_.Bridge() ||
       &GameProcessPhysicalControls::Required()!=&controls_ ||
       &GameInputShortcutServices::Required().runtime!=&shortcuts_)
        throw std::logic_error("PhysicalScene callback binding requires canonical foundation, control backing and shortcut owners");
    activePhysicalSceneCallbacks=this;
    physicalSceneEnvironmentCell=&environment_.controller;
    physicalSceneDefaultPosition=&environment_.defaultPosition;
    physicalSceneShortcutRegistry=&shortcuts_.registry;
}
void GameProcessPhysicalSceneCallbacks::DeactivateBindings() noexcept {
    if(activePhysicalSceneCallbacks!=this) return;
    activePhysicalSceneCallbacks=nullptr;physicalSceneEnvironmentCell=nullptr;
    physicalSceneDefaultPosition=nullptr;physicalSceneShortcutRegistry=nullptr;
}
GameProcessPhysicalSceneCallbacks& GameProcessPhysicalSceneCallbacks::Required() {
    if(!activePhysicalSceneCallbacks)
        throw std::logic_error("Native PhysicalScene callbacks are not bound: genuine environment009a1ed4 owner is absent");
    return *activePhysicalSceneCallbacks;
}
NativePhysicalSceneStorage& GameProcessPhysicalSceneCallbacks::SceneStorage() noexcept {
    return controls_.SceneStorage();
}
void GameProcessPhysicalSceneCallbacks::CheckDeactivation() const {
    CheckBindings();
    const auto& scene=controls_.SceneStorage();
    if(!controls_.SceneStorageAlive())
        throw std::logic_error("PhysicalScene native backing has already been destroyed");
    //Check missing interfaces BEFORE the native body mutates the camera or
    //removes an input object. No replacement callback or rollback is supplied.
    if(scene.sceneContext) {
        const auto* animation=static_cast<NativeTrackCameraAnimation*>(scene.sceneContext);
        if(!animation->methods || !animation->methods->transform)
            throw std::logic_error("PhysicalScene deactivation requires actual animation+1c transform writer");
    }
    if(scene.field174) {
        const auto* stage=static_cast<NativeReplaySceneStage*>(scene.field174);
        if(!stage->methods || !stage->methods->release)
            throw std::logic_error("PhysicalScene deactivation requires actual stage+0c release");
    }
    for (int i = 0; i < 5; ++i)
        for (int j = 0; j < i; ++j)
            if (scene.inputObjects[i] && scene.inputObjects[i] == scene.inputObjects[j])
                throw std::logic_error("Duplicate joystick effect during scene shutdown");
    if(scene.firstOwnedTable.entries && (!scene.firstOwnedTable.allocator ||
       !scene.firstOwnedTable.allocator->methods || !scene.firstOwnedTable.allocator->methods->release))
        throw std::logic_error("PhysicalScene deactivation requires the first Tab captured allocator+24");
    if(scene.cameraCatalog && scene.cameraPosition &&
       &GameNewGamePreviewServices::Required().foundation!=&foundation_.Bridge())
        throw std::logic_error("PhysicalScene position deletion requires the canonical Preview foundation owner");
}
void GameProcessPhysicalSceneCallbacks::DeactivateScene() {
    DeactivatePhysicalScene00490F4C(&controls_.SceneStorage(),nullptr);
}
void __fastcall DeactivatePhysicalScene00490F4C(NativePhysicalSceneStorage* scene,void*) {
    auto& callbacks=GameProcessPhysicalSceneCallbacks::Required();
    if(scene!=&callbacks.SceneStorage())
        throw std::logic_error("PhysicalScene deactivation cannot consume a copied or foreign scene backing");
    callbacks.CheckDeactivation();
    deactivateScene(*scene);
}
void __stdcall SetPhysicalSceneEnvironmentAngles006F48C4(float horizontal,float vertical) {
    GameProcessPhysicalSceneCallbacks::Required().CheckBindings();
    setEnvironmentAngles(horizontal, vertical);
}
void __stdcall SetPhysicalSceneEnvironmentPosition006F48E0(float x,float y,float z) {
    GameProcessPhysicalSceneCallbacks::Required().CheckBindings();
    setEnvironmentPosition(x, y, z);
}
}
