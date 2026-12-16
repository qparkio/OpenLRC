#include "GameProcessPhysicalSceneEnvironmentReads.h"
#include "GameProcessEditorEnvironment.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameProcessPhysicalSceneEnvironmentReads* activeEnvironmentReads=nullptr;
NativeGameEditorEnvironment** environmentReadControllerCell=nullptr;

//Only the absolute cell operand is relocated. The load/store order also
//preserves the original behavior when output pointers alias controller words.
__declspec(naked) void __fastcall readAnglesNative(float*,float*) {
    __asm {
        PUSH ebp
        MOV ebp,environmentReadControllerCell
        MOV ebp,dword ptr [ebp]
        TEST ebp,ebp
        JE noController
        MOV eax,dword ptr [ebp+06ch]
        MOV dword ptr [ecx],eax
        MOV ecx,dword ptr [ebp+070h]
        MOV dword ptr [edx],ecx
        POP ebp
        RET
    noController:
        XOR eax,eax
        MOV dword ptr [edx],eax
        MOV dword ptr [ecx],eax
        POP ebp
        RET
    }
}
__declspec(naked) NativeScoreVector* __fastcall readPositionNative(NativeScoreVector*) {
    __asm {
        MOV edx,ecx
        MOV eax,environmentReadControllerCell
        MOV eax,dword ptr [eax]
        TEST eax,eax
        JE noController
        MOV ecx,dword ptr [eax+0b0h]
        MOV dword ptr [edx],ecx
        MOV ecx,dword ptr [eax+0b4h]
        MOV dword ptr [edx+4],ecx
        MOV eax,dword ptr [eax+0b8h]
        MOV dword ptr [edx+8],eax
        MOV eax,edx
        RET
    noController:
        XOR eax,eax
        MOV dword ptr [edx],eax
        MOV dword ptr [edx+4],eax
        MOV dword ptr [edx+8],eax
        MOV eax,edx
        RET
    }
}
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
    readAnglesNative(horizontal,vertical);
}
NativeScoreVector* __fastcall ReadPhysicalSceneEnvironmentPosition006F4748(NativeScoreVector* output) {
    GameProcessPhysicalSceneEnvironmentReads::Required().CheckBinding();
    if(!output)throw std::invalid_argument("Environment position getter requires a valid output pointer");
    return readPositionNative(output);
}
}
