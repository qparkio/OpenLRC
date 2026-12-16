#include "GameProcessPhysicalSceneCallbacks.h"
#include "GameProcessFoundation.h"
#include "GameInputShortcuts.h"
#include "GameTrackCamera.h"
#include "gui/GameNewGamePreview.h"
#include "game/ScoreReplayServices.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameProcessPhysicalSceneCallbacks* activePhysicalSceneCallbacks;
NativeGameEditorEnvironment** physicalSceneEnvironmentCell;
NativeScoreVector* physicalSceneDefaultPosition;
input::GuiShortcutRegistry* physicalSceneShortcutRegistry;
//Exact original float data words; retaining x87 instructions below preserves
//the native angle evaluation and full matrix-inverse evaluation order.
const std::uint32_t physicalSceneFloatZero=0x00000000u; //008fadb8
const std::uint32_t physicalSceneFloatOne=0x3f800000u; //008fadbc
const std::uint32_t physicalSceneAngleOffset=0xbfc90fdbu; //008fadc0

void __fastcall physicalSceneDisableShortcuts(input::GuiShortcutSet* set,void*) {
    input::DisableGuiShortcutSet(set,*physicalSceneShortcutRegistry); //006db9e0,existing sole registry
}
void __fastcall physicalSceneDeletePosition(NativeNewGamePreviewPosition* position,void*) {
    if(position) DeleteNewGamePreviewPosition(position,1); //006f15cc->006e7398,actual allocator/lifetime
}
#include "GamePhysicalSceneCallbacksNative.inc"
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
    for(const auto* raw:scene.inputObjects) if(raw) {
        const auto* object=static_cast<const NativePhysicalSceneInputObject*>(raw);
        if(!object->methods || !object->methods->destroy)
            throw std::logic_error("PhysicalScene deactivation requires five actual input+00 destroy interfaces");
    }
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
    physicalSceneDeactivateNative(scene,nullptr); //original no FH/unwind frame
}
void __stdcall SetPhysicalSceneEnvironmentAngles006F48C4(float horizontal,float vertical) {
    GameProcessPhysicalSceneCallbacks::Required().CheckBindings();
    physicalSceneSetAnglesNative(horizontal,vertical);
}
void __stdcall SetPhysicalSceneEnvironmentPosition006F48E0(float x,float y,float z) {
    GameProcessPhysicalSceneCallbacks::Required().CheckBindings();
    physicalSceneSetPositionNative(x,y,z);
}
}
