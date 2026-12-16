#include "GameEditorEnvironmentCameraBodies.h"
#include <stdexcept>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error The recovered editor camera bodies require the original MSVC x86 ABI
#endif

namespace lrc::game {
namespace {
GameEditorEnvironmentCameraServices* activeCameraServices=nullptr;
//Pointers to borrowed cells, not copies of their payloads. Each relocated
//absolute access still reloads the actual mutable cell at its original point.
dagor_native::dx9::InitializingDriver** editorDriverCell=nullptr;
NativeGameCamera* editorCamera=nullptr;
NativeGameRenderModules* editorRenderModules=nullptr;
NativeReplaySceneActivation** editorSceneCell=nullptr;
NativeEditorViewportCameraContext** editorViewportCell=nullptr;
float* editorPerspective=nullptr;
float* editorViewportScaleX=nullptr;
float* editorViewportScaleY=nullptr;
float* editorNearPlane=nullptr;
float* editorFarPlane=nullptr;
NativeEditorPreparationOverride* editorPreparationOverride=nullptr;

//The pure getters preserve ECX/EDX, like the original MOV/TEST/RET leaves.
__declspec(naked) NativeEditorCameraSource* __cdecl NativePrimaryCameraSource() {
    __asm {
        mov eax,dword ptr [editorViewportCell]
        mov eax,dword ptr [eax]
        test eax,eax
        je absent
        mov eax,dword ptr [eax+06ch]
        ret
    absent:
        xor eax,eax
        ret
    }
}
__declspec(naked) NativeEditorCameraSource* __cdecl NativeOverrideCameraSource() {
    __asm {
        mov eax,dword ptr [editorViewportCell]
        mov eax,dword ptr [eax]
        test eax,eax
        je absent
        mov eax,dword ptr [eax+070h]
        ret
    absent:
        xor eax,eax
        ret
    }
}
__declspec(naked) NativeReplaySceneActivation* __cdecl NativeCurrentCameraScene() {
    __asm {
        mov eax,dword ptr [editorSceneCell]
        mov eax,dword ptr [eax]
        ret
    }
}
__declspec(naked) void __cdecl NativeEmptyCameraLeaf() {__asm ret} //00453994
std::uint32_t __fastcall CheckedSceneCamera(NativeReplaySceneActivation* scene,void*,NativeScoreTransform* output) {
    GameEditorEnvironmentCameraServices::Required();
    if(!scene||!scene->methods)
        throw std::logic_error("Native editor scene camera requires a genuine extended scene");
    const auto& methods=GameExtendedSceneDispatch(*scene);
    if(!methods.getCamera)throw std::logic_error("Native extended scene camera method+28 is absent");
    return methods.getCamera(scene,output);
}
void __fastcall NativePrepareCameraModules(NativeGameRenderModules* modules,void*,std::int32_t milliseconds) {
    PrepareGameRenderModules(*modules,milliseconds); //actual00696b84,not an empty renderer
}
//Generated from the hash-pinned original. The generated file retains the
//complete x87 order/branch graph and relocates only globals/call endpoints.
#include "GameEditorEnvironmentCameraNative.inc"

void RequireInvocation(NativeGameEditorEnvironment* self) {
    auto& state=GameEditorEnvironmentCameraServices::Required().state;
    if(!self)throw std::invalid_argument("Native editor camera requires its0xe8 controller record");
    if(!state.driver||!state.driver->methods)
        throw std::logic_error("Native editor camera requires the genuine active Driver3d");
    if(!state.overridePreparation)
        throw std::logic_error("Native editor preparation callback0092d348 is null");
}
}
GameEditorEnvironmentCameraServices::GameEditorEnvironmentCameraServices(
    NativeEditorEnvironmentCameraState cells) noexcept :state(cells) {}
GameEditorEnvironmentCameraServices::~GameEditorEnvironmentCameraServices(){Deactivate();}
void GameEditorEnvironmentCameraServices::Activate() {
    if(activeCameraServices&&activeCameraServices!=this)
        throw std::logic_error("Native editor camera cells already have an active owner");
    if(active_)return;
    editorDriverCell=&state.driver;editorCamera=&state.camera;
    editorRenderModules=&state.renderModules;editorSceneCell=&state.currentScene;
    editorViewportCell=&state.currentViewport;editorPerspective=&state.perspective;
    editorViewportScaleX=&state.viewportScaleX;editorViewportScaleY=&state.viewportScaleY;
    editorNearPlane=&state.nearPlane;editorFarPlane=&state.farPlane;
    editorPreparationOverride=&state.overridePreparation;
    activeCameraServices=this;active_=true;
}
void GameEditorEnvironmentCameraServices::Deactivate() noexcept {
    if(activeCameraServices!=this)return;
    activeCameraServices=nullptr;active_=false;
    editorDriverCell=nullptr;editorCamera=nullptr;editorRenderModules=nullptr;
    editorSceneCell=nullptr;editorViewportCell=nullptr;editorPerspective=nullptr;
    editorViewportScaleX=nullptr;editorViewportScaleY=nullptr;
    editorNearPlane=nullptr;editorFarPlane=nullptr;editorPreparationOverride=nullptr;
}
GameEditorEnvironmentCameraServices& GameEditorEnvironmentCameraServices::Required() {
    if(!activeCameraServices)throw std::logic_error("Native editor camera bindings are not active");
    return *activeCameraServices;
}
NativeEditorCameraSource* PrimaryGameEditorCameraSource() {
    GameEditorEnvironmentCameraServices::Required();return NativePrimaryCameraSource();
}
NativeEditorCameraSource* OverrideGameEditorCameraSource() {
    GameEditorEnvironmentCameraServices::Required();return NativeOverrideCameraSource();
}
__declspec(naked) std::uint32_t __cdecl DefaultGameEditorPreparationOverride() {
    __asm {
        xor eax,eax
        ret
    }
}
void __fastcall BindGameEditorEnvironmentCamera(NativeGameEditorEnvironment* self,void*) {
    RequireInvocation(self);
    NativeBindCamera(self,nullptr);
}
void __fastcall PrepareGameEditorEnvironmentCamera(NativeGameEditorEnvironment* self,void*,std::int32_t milliseconds) {
    RequireInvocation(self);
    NativePrepareCamera(self,nullptr,milliseconds);
}
}
