#pragma once
#include "gui/GameNewGamePreview.h"
#include "core/CameraPoseMath.h"

namespace lrc::game {
//Exact stream prefix used by006a03f4 and the camera/flare loaders. Host
//ByteInput adapters extend this prefix explicitly, never overlay a stream.
struct NativeCameraInput;
struct NativeCameraInputMethods {
    std::uintptr_t reserved00;
    void (__thiscall* read)(NativeCameraInput*,void*,std::int32_t); //+04
    std::uintptr_t reserved08[3];
    void (__thiscall* seekRelative)(NativeCameraInput*,std::int32_t); //+14
};
struct NativeCameraInput {const NativeCameraInputMethods* methods;};
NativeScoreString* __fastcall ReadGameCameraString(NativeCameraInput*,void* unusedEDX,
    NativeScoreString*); //006a03f4,RET04
static_assert(offsetof(NativeCameraInputMethods,read)==0x04);
static_assert(offsetof(NativeCameraInputMethods,seekRelative)==0x14);
struct NativeGameSectorNode;
struct NativeGameSectorGeometry;
NativeGameSectorGeometry* __fastcall GameSectorNodeGeometry(NativeGameSectorNode*); //006e84b0,RET0
//Actual 0x3c controller allocated by the camera-file loader. The evaluator
//borrows the already recovered Engine CameraPoseKey/math owner.
struct NativeTrackCameraPoseController : NativePreviewCameraController {
    char* name; //+04,owns unless borrowedBuffers15 is set
    core::CameraPoseKey* keys; //+08,stride0x34
    std::uint32_t count; //+0c
    std::uint32_t flags; //+10
    std::uint8_t nearestSegment; //+14
    std::uint8_t borrowedBuffers; //+15
    std::uint8_t untouched16[2];
    std::uint32_t resetValue; //+18
    std::uint32_t untouched1c;
    ScoreNativeTable<std::uint32_t> auxiliary; //+20
    std::uint8_t field30;
    std::uint8_t untouched31[3];
    std::int32_t identifier; //+34,622f18
    std::int32_t priority; //+38,6e7408
};
struct NativeTrackCameraFile {
    char* names; //+00,one shared name buffer
    core::CameraPoseKey* keys; //+04,one shared key buffer
    NativeTrackCameraPoseController* controllers; //+08,array cookie at-04
    std::uint32_t count; //+0c
};
struct NativeTrackCameraAnimation;
struct NativeTrackCameraAnimationMethods {
    std::uintptr_t unknown00[4];
    void (__thiscall* reset)(NativeTrackCameraAnimation*); //+10
    std::uintptr_t unknown14;
    void (__thiscall* advance)(NativeTrackCameraAnimation*,float); //+18,RET04
    void (__thiscall* transform)(NativeTrackCameraAnimation*, NativeScoreTransform* inverse,
                                 NativeScoreTransform* world); //+1c
};
struct NativeTrackCameraAnimation {
    const NativeTrackCameraAnimationMethods* methods;

    void readWorld(NativeScoreTransform& world) {
        // Every stage writes two full 3x4 matrices, even when the caller
        // only consumes the world pose (e.g. on entering the pause menu).
        NativeScoreTransform inverse{};
        methods->transform(this, &inverse, &world);
    }
};
static_assert(offsetof(NativeTrackCameraAnimationMethods, transform) == 0x1c);
struct NativeTrackCameraPoolController : NativePreviewCameraController {
    std::int32_t identifier; //+04
    std::int32_t priority; //+08
    float lens; //+0c
    void* object; //+10,availability gate; borrowed animation resource
    NativeTrackCameraAnimation* selected; //+14,distinct eight-slot playback ABI
    NativeScoreString name; //+18
};
//The first Tab is the same catalog seen by GamePhysicalCameraCatalog and
//NewGamePreview. This full suffix belongs to its sole 0x48 allocation.
struct NativeTrackCameraCatalog : NativeNewGamePreviewObject {
    ScoreNativeTable<NativeTrackCameraFile*> files; //+10
    ScoreNativeTable<NativeTrackCameraPoseController*> poses; //+20
    ScoreNativeTable<NativeTrackCameraPoolController*> pools; //+30
    std::uint32_t word40,word44; //constructor writes0; no guessed camera state
};
NativePreviewCameraControllerMethods& GameTrackCameraPoseMethods(); //00a01790,full5slots
NativePreviewCameraControllerMethods& GameTrackCameraPoolMethods(); //00a017ac,full5slots
void InitializeGameTrackCameraPose(NativeTrackCameraPoseController&); //006f04a4
void __fastcall DestroyGameTrackCameraPose(NativeTrackCameraPoseController*,void* unusedEDX); //006e71b8
void __fastcall DestroyGameTrackCameraFile(NativeTrackCameraFile*,void* unusedEDX,
    std::uint32_t flags); //006e713c→006e715c
void __fastcall DestroyGameTrackCameraPool(NativeTrackCameraPoolController*,void* unusedEDX,
    std::uint32_t flags); //006e7318
void InitializeGameTrackCameraCatalog(NativeTrackCameraCatalog&); //006eb6a4
void ClearGameTrackCameraCatalog(NativeTrackCameraCatalog&); //006eda7c,retains Tab storage
void __fastcall DestroyGameTrackCameraRecord(NativePreviewCameraRecord*,void* unusedEDX); //006ed9f0
std::uint8_t LoadGameTrackCameraDescription(NativeTrackCameraCatalog&,const foundation::DataBlock&); //006eb838
std::uint8_t LoadGameTrackCameraBinary(NativeTrackCameraCatalog&,foundation::ByteInput&); //006edd6c
void __fastcall DestroyGameTrackCameraCatalog(NativeNewGamePreviewObject*,void* unusedEDX,
    std::uint32_t flags); //004aebf8→006edbf0,RET04
void __fastcall LoadTrackCamera004c4f40(const char*);
std::uint32_t __fastcall LoadTrackCameraBlock004c4eb8(foundation::ByteInput&);
static_assert(sizeof(NativeTrackCameraPoseController)==0x3c);
static_assert(offsetof(NativeTrackCameraPoseController,keys)==0x08);
static_assert(offsetof(NativeTrackCameraPoseController,auxiliary)==0x20);
static_assert(offsetof(NativeTrackCameraPoseController,identifier)==0x34);
static_assert(sizeof(NativeTrackCameraFile)==0x10);
static_assert(sizeof(NativeTrackCameraPoolController)==0x28);
static_assert(offsetof(NativeTrackCameraPoolController,name)==0x18);
static_assert(sizeof(NativeTrackCameraAnimationMethods)==0x20);
static_assert(offsetof(NativeTrackCameraAnimationMethods,advance)==0x18);
static_assert(sizeof(NativeTrackCameraCatalog)==0x48);
static_assert(offsetof(NativeTrackCameraCatalog,files)==0x10);
static_assert(offsetof(NativeTrackCameraCatalog,poses)==0x20);
static_assert(offsetof(NativeTrackCameraCatalog,pools)==0x30);
}
