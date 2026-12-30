#pragma once
#include "game/ScoreReplayServices.h"

namespace lrc::game {
//Returned query interface is inside the native controller object. Only the
//flags word360 bytes before that interface is observed by multi_switchCam.
struct NativeCameraControllerProbePrefix {
    std::uint32_t flags;
    std::uint8_t unobserved04[0x35c];
};
static_assert(sizeof(NativeCameraControllerProbePrefix) == 0x360);

class GameCameraSelectionServices {
public:
    explicit GameCameraSelectionServices(NativeReplaySceneGate&) noexcept;
    ~GameCameraSelectionServices();
    void Activate();
    void Deactivate() noexcept;
    static GameCameraSelectionServices& Required();
    NativeReplaySceneGate& gate; //borrowed canonical00931420, also AI/replay
};
NativeReplaySceneGate* NativeGameCameraGate(); //0049d194, required canonical cell
NativeReplayCameraController* __fastcall QueryGameCameraController(NativeReplaySceneGroup*); //006dfd80
NativeReplaySceneStage* __fastcall CurrentGameCameraStage(NativeReplaySceneGate*); //006e0bc4
void __fastcall SelectGameCamera(NativeReplaySceneGate*, void* unusedEDX,
    std::int32_t groupIndex, std::uint32_t stageMask); //006e053c,RET08
NativeReplaySceneStage* __fastcall GameCameraStageAt(NativeReplaySceneGroup* group, void*, int index);
NativeReplaySceneGroup* __fastcall SelectedCameraGroup(NativeReplaySceneGate* gate);
NativeReplayCameraController* __fastcall CurrentCameraController(NativeReplaySceneGate* gate);
std::uint32_t __fastcall ActivateCameraStage(NativeReplaySceneGroup*, void*, NativeReplaySceneStage*);
void EnsureCameraStageMask(NativeReplaySceneGate*, unsigned mask);
void __fastcall SelectFirstCameraStage(NativeReplaySceneGroup* group, void*, unsigned mask);
NativeReplaySceneStage* __fastcall NextCameraStage(NativeReplaySceneGate* gate, void*, unsigned mask);
NativeReplaySceneStage* __fastcall PreviousCameraStage(NativeReplaySceneGate* gate, void*, unsigned mask);
NativeReplaySceneStage* __fastcall SelectCameraStage(NativeReplaySceneGate* gate, void*, int index);
NativeReplaySceneStage* __fastcall LookupCameraStage(NativeReplaySceneGate* gate, void*, int index);
NativeReplaySceneGroup* __fastcall FindCameraGroup(NativeReplaySceneGate* gate, void*,
    NativeReplayCameraController* controller);
NativeReplaySceneStage* __fastcall FindNamedCameraStage(NativeReplaySceneGroup* group, void*,
    const char* name);
void __fastcall ClearCameraGroup(NativeReplaySceneGroup* group);
NativeReplaySceneGroup* __fastcall NextCameraGroup(NativeReplaySceneGate* gate, void*,
    std::uint32_t mask);
void __fastcall RemoveEmptyCameraGroups(NativeReplaySceneGate* gate, void*, std::uint32_t mask);
}
