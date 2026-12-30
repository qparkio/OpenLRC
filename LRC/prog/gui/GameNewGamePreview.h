#pragma once
#include "game/ScoreGameplayNative.h"
#include "game/ScoreNativeStorage.h"
#include "integration/GameFoundationBridge.h"

namespace lrc::game {
struct NativePreviewCameraController;
struct NativePreviewCameraControllerMethods {
    void (__thiscall* reset)(NativePreviewCameraController*); //+00
    void (__thiscall* evaluate)(NativePreviewCameraController*, float,
        const NativeScoreVector*, NativeScoreVector*, float*, float*); //+04,RET14
    std::uintptr_t unknown08;
    std::int32_t (__thiscall* priority)(NativePreviewCameraController*); //+0c
    std::uint8_t (__thiscall* available)(NativePreviewCameraController*); //+10
};
struct NativePreviewCameraController {
    NativePreviewCameraControllerMethods* methods;
};
struct NativeCameraBox {
    NativeScoreTransform inverse;
    float radius[3];
};
struct NativeCameraSphere {
    NativeScoreVector center;
    float radius, squaredRadius;
};
struct NativePreviewCameraRecord {
    NativeScoreString name; //+00
    union {
        NativeCameraBox box;
        NativeCameraSphere sphere;
    };
    std::int32_t type; //+4c, camera dispatch selects3
    ScoreNativeTable<NativePreviewCameraController*> controllers; //+50
};
struct NativeNewGamePreviewObject : ScoreNativeTable<NativePreviewCameraRecord> {};
// Native position holder reached by006f15d8. This prefix is borrowed from its
// actual producer; it is not an overlay on a semantic C++ Engine object.
struct NativeNewGamePreviewPosition {
    ScoreNativeTable<NativePreviewCameraController*> controllers; //+00
    NativePreviewCameraController* selected; //+10
    NativeScoreVector value; //+14
};
struct NativeCarViewerOrbit {
    NativeScoreVector angles; //+00, actual current orbit
    NativeScoreTransform basis; //+0c, INI pos/rot
    NativeScoreVector targetAngles; //+3c
    NativeScoreVector velocity; //+48
    NativeScoreVector defaultVelocity; //+54
    NativeScoreVector originAngles; //+60, INI origin
    float tetaLimits[2]; //+6c
    float psiLimits[2]; //+74
    float fovLimits[2]; //+7c
    NativeScoreVector offset; //+84
    NativeScoreVector destinationOffset; //+90
    NativeScoreVector offsetVelocity; //+9c
    float destinationPsiLimits[2]; //+a8
    float destinationTetaLimits[2]; //+b0
    float destinationFovLimits[2]; //+b8
    NativeScoreVector lookTo; //+c0
    NativeScoreVector destinationLookTo; //+cc
    float radius; //+d8
    float destinationRadius; //+dc
    float radiusVelocity; //+e0
    NativeScoreVector lookVelocity; //+e4
    float psiLimitVelocity[2]; //+f0
    float tetaLimitVelocity[2]; //+f8
    float fovLimitVelocity[2]; //+100
};
struct NativeNewGamePreviewState {
    NativeNewGamePreviewObject*& object; //00932660
    NativeNewGamePreviewPosition*& position; //00932664
    std::uint8_t& carSelect; //00932668
    NativeScoreVector& current; //0093266c
    NativeScoreVector& destination; //00932678
    NativeScoreString& menu; //00932684
    NativeCarViewerOrbit*& carViewer; //009325e0
    float& movementSpeed; //0092ad48
    float& cameraScale; //00932694
    NativeScoreTransform& cameraTransform; //00932698
    std::uint8_t& cameraAvailable; //009326c8
    std::uint32_t (&initializationWords)[27]; //009326cc..00932734
    NativeNewGamePreviewPosition*& cameraScratchPosition; //009a1e40
    NativeNewGamePreviewObject*& worldObject; //00931890,004b5878 physical camera catalog
};
class GameNewGamePreviewServices {
public:
    GameNewGamePreviewServices(NativeNewGamePreviewState, GameFoundationBridge&) noexcept;
    ~GameNewGamePreviewServices();
    void Activate();
    void Deactivate() noexcept;
    static GameNewGamePreviewServices& Required();
    NativeNewGamePreviewState state;
    GameFoundationBridge& foundation;
};
void SetNewGamePreviewMenu(const char*); //00537390
void __fastcall SetNewGamePreviewPosition(const NativeScoreVector*, std::uint8_t); //00537068
void __fastcall SetNewGamePreviewDestination(const NativeScoreVector*); //005370cc
void JumpCarViewerToDestination(); //00535d0c
void InitializeNewGamePreviewStatics(); //005370fc
void InitializeNewGamePreview(); //00537580,borrow physical camera catalog then position ctor
NativeNewGamePreviewObject* GamePhysicalCameraCatalog(); //004b5878,one borrowed pointer cell
NativeNewGamePreviewPosition* CreateNewGamePreviewPosition(); //006f1594,allocation0x20
void ReleaseNewGamePreviewStaticMenu(); //00537330
void ShutdownNewGamePreview(); //00536e38
void RenderNewGamePreview(); //00536e60: CMP object,0; JNZ next; RET
void AdvanceNewGamePreview(float); //00536e6c,RET04
std::uint32_t __fastcall GetNewGamePreviewTransform(NativeScoreTransform*); //00536fb0
std::uint32_t __fastcall EvaluateNewGamePreviewCamera(NativeNewGamePreviewObject*, void*,
    NativeNewGamePreviewPosition*, float, const char*, NativeScoreTransform*, float*); //006f1244,RET14
void DeleteNewGamePreviewPosition(NativeNewGamePreviewPosition*, std::uint8_t); //006e7398
static_assert(offsetof(NativeNewGamePreviewPosition, value) == 0x14);
static_assert(offsetof(NativeCarViewerOrbit, targetAngles) == 0x3c);
static_assert(offsetof(NativeCarViewerOrbit, originAngles) == 0x60);
static_assert(offsetof(NativeCarViewerOrbit, basis) == 0x0c);
static_assert(offsetof(NativeCarViewerOrbit, offset) == 0x84);
static_assert(offsetof(NativeCarViewerOrbit, radius) == 0xd8);
static_assert(sizeof(NativeCarViewerOrbit) == 0x108);
static_assert(sizeof(NativeCameraBox) == 0x3c);
static_assert(offsetof(NativePreviewCameraRecord, sphere) == 0x10);
static_assert(offsetof(NativePreviewCameraRecord, box) == 0x10);
static_assert(sizeof(NativePreviewCameraRecord) == 0x60);
static_assert(sizeof(NativeNewGamePreviewObject) == 0x10);
static_assert(sizeof(NativeNewGamePreviewPosition) == 0x20);
static_assert(offsetof(NativePreviewCameraRecord, type) == 0x4c);
static_assert(offsetof(NativePreviewCameraRecord, controllers) == 0x50);
}
