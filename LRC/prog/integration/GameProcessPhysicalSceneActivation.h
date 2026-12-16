#pragma once
#include "GameProcessPhysicalSceneInput.h"

namespace lrc::game {
class GameProcessFoundation;
class GameProcessInput;
class GameProcessPhysics;
class GameProcessCameraGate;
class GameProcessPhysicalSceneEnvironmentReads;
class ScoreParameters;

struct PhysicalSceneActivationConfiguration {
    bool devicesLoaded;
    bool damageLoaded;
};
struct PhysicalSceneActivationTail {
    bool adrenalineDevicesLoaded;
    std::int32_t appendedDeviceIndices;
};

//The real0048FE68 body, composed with the existing sole process owners.
//No PhysicalScene14-slot table, scene registration, HUD, controller, or Ready
//flag is supplied here. Connected-device activation still requires the actual
//HardwareInput composition; the supported no-device path is an actual DI
//enumeration, never a forced-disable preference. Scene teardown remains the
//existing00490F4C callback, including preview/effect/ADR Tab lifetimes.
class GameProcessPhysicalSceneActivation final {
public:
    GameProcessPhysicalSceneActivation(GameProcessFoundation&,GameProcessPhysicalControls&,
        GameProcessPhysics&,GameProcessInput&,GameProcessPhysicalSceneInput&,
        GameProcessPhysicalSceneEnvironmentReads&,GameProcessCameraGate&,
        std::uint32_t& resetForDark0092A780,ScoreParameters&) noexcept;
    ~GameProcessPhysicalSceneActivation();
    void ActivateBindings();
    void DeactivateBindings() noexcept;
    static GameProcessPhysicalSceneActivation& Required();

    //Preview ctor006F1594, identity matrix, input prefix, native camera-group
    //selection, gate start/forward18 and reset words. This needs the real
    //current vehicle when a player-selected camera is requested.
    PhysicalSceneInputPrefixResult PrepareCameraAndPreview();
    PhysicalSceneActivationConfiguration LoadActivationConfiguration();
    PhysicalSceneActivationTail ApplyControlTail();
    //Explicit typed-BLK endpoint; no DataBlock32/semantic object overlay.
    PhysicalSceneActivationTail ApplyControlTail(const foundation::DataBlock&);
    void ActivateSceneBody();

    //The original x87 scratch calculation00490334..004906DD. It does not
    //publish this result into PhysicalScene.cameraTransform: the original
    //writes only its LOCAL scratch, leaving the scene identity matrix intact.
    static NativeScoreTransform& ComputeVehicleCameraScratch(NativeScoreVehicle&,
        float horizontal,float vertical,NativeScoreTransform& output);
private:
    void CheckOwners() const;
    void CheckCameraBeforeMutation() const;
    void CheckTailBeforeMutation() const;
    PhysicalSceneActivationConfiguration ReadConfiguration(void* nativeIniAddress);
    PhysicalSceneActivationTail ApplyTail(const foundation::DataBlock*,bool loaded);
    GameProcessFoundation& foundation_;
    GameProcessPhysicalControls& controls_;
    GameProcessPhysics& physics_;
    GameProcessInput& input_;
    GameProcessPhysicalSceneInput& physicalInput_;
    GameProcessPhysicalSceneEnvironmentReads& environment_;
    GameProcessCameraGate& gate_;
    std::uint32_t& resetForDark_;
    ScoreParameters& score_;
};
}
