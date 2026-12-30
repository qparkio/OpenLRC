#include "GameProcessPhysicalSceneEnvironmentReads.h"
#include "GameProcessEditorEnvironment.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameProcessPhysicalSceneEnvironmentReads* activeEnvironmentReads=nullptr;
NativeGameEditorEnvironment** environmentReadControllerCell=nullptr;


}
GameProcessPhysicalSceneEnvironmentReads::GameProcessPhysicalSceneEnvironmentReads(
    GameProcessEditorEnvironment& owner) noexcept:owner_(owner) {}
GameProcessPhysicalSceneEnvironmentReads::~GameProcessPhysicalSceneEnvironmentReads() {DeactivateBindings();}
void GameProcessPhysicalSceneEnvironmentReads::ActivateBindings() {
    if(activeEnvironmentReads&&activeEnvironmentReads!=this)
        throw std::logic_error("The sole PhysicalScene environment getter binding is already active");
    auto state=owner_.CameraState(); //checks the genuine existing cell owner
    controllerCell_=&state.controller;
    environmentReadControllerCell=controllerCell_;
    activeEnvironmentReads=this;
}
void GameProcessPhysicalSceneEnvironmentReads::DeactivateBindings() noexcept {
    if(activeEnvironmentReads!=this)return;
    activeEnvironmentReads=nullptr;environmentReadControllerCell=nullptr;controllerCell_=nullptr;
}
GameProcessPhysicalSceneEnvironmentReads& GameProcessPhysicalSceneEnvironmentReads::Required() {
    if(!activeEnvironmentReads)
        throw std::logic_error("PhysicalScene environment getter leaves are not bound");
    return *activeEnvironmentReads;
}
void GameProcessPhysicalSceneEnvironmentReads::CheckBinding() const {
    auto state=owner_.CameraState();
    if(activeEnvironmentReads!=this||!controllerCell_||controllerCell_!=&state.controller||
       environmentReadControllerCell!=controllerCell_)
        throw std::logic_error("PhysicalScene getter leaves require the canonical EditorEnvironment009A1ED4 cell");
}
void GameProcessPhysicalSceneEnvironmentReads::ReadAngles(float& horizontal,float& vertical) {
    if(&Required()!=this)throw std::logic_error("Foreign PhysicalScene environment getter owner");
    ReadPhysicalSceneEnvironmentAngles006F7C48(&horizontal,&vertical);
}
NativeScoreVector& GameProcessPhysicalSceneEnvironmentReads::ReadPosition(NativeScoreVector& output) {
    if(&Required()!=this)throw std::logic_error("Foreign PhysicalScene environment getter owner");
    return *ReadPhysicalSceneEnvironmentPosition006F4748(&output);
}
void __fastcall ReadPhysicalSceneEnvironmentAngles006F7C48(float* horizontal,float* vertical) {
    GameProcessPhysicalSceneEnvironmentReads::Required().CheckBinding();
    if(!horizontal||!vertical)throw std::invalid_argument("Environment angle getters require two valid output pointers");
    if (const auto* controller = *environmentReadControllerCell) {
        *horizontal = controller->horizontalAngle;
        *vertical = controller->verticalAngle;
    } else {
        *vertical = *horizontal = 0;
    }
}
NativeScoreVector* __fastcall ReadPhysicalSceneEnvironmentPosition006F4748(NativeScoreVector* output) {
    GameProcessPhysicalSceneEnvironmentReads::Required().CheckBinding();
    if(!output)throw std::invalid_argument("Environment position getter requires a valid output pointer");
    if (const auto* controller = *environmentReadControllerCell) {
        output->x = controller->position.x;
        output->y = controller->position.y;
        output->z = controller->position.z;
    } else *output = {};
    return output;
}
}
