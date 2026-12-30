#pragma once
#include "GameProcessPhysicalControls.h"
#include "GameJoystickSetup.h"

namespace lrc::game {
class GameProcessFoundation;
class GameProcessInput;

struct PhysicalSceneInputPrefixResult {
    std::uint32_t attachedControllers;
    bool savedProfileFound;
    NativeJoystickDevice* selected; //borrowed; the canonical registry retains it
};

// PhysicalScene owns the effects. The registry owns the selected controller.
class GameProcessPhysicalSceneInput final {
public:
    GameProcessPhysicalSceneInput(GameProcessFoundation&,GameProcessPhysicalControls&,
        GameProcessInput&) noexcept;
    void BindJoystickServices(GameJoystickSetupServices&); //borrow the canonical owners
    void UnbindJoystickServices() noexcept;
    std::uint32_t ProbeAttachedControllers()const; //sole actual IDirectInput8A,ATTACHEDONLY
    void ValidateJoystickBinding()const; //read-only preflight before camera/scene mutation
    PhysicalSceneInputPrefixResult PrepareInputs();
    void ClearInputs(); //original+88/+8C/+90/+94/+98 destruction order and zeroing
private:
    void CheckOwners()const;
    void CheckOldEffects()const;
    NativeJoystickDeviceRegistry* CheckJoystickBinding(std::uint32_t)const;
    GameProcessFoundation& foundation_;
    GameProcessPhysicalControls& controls_;
    GameProcessInput& input_;
    GameJoystickSetupServices* joystick_=nullptr; //borrowed,not a second009329A4 cell
};
}
