#pragma once
#include "GameProcessPhysicalControls.h"
#include "GameJoystickSetup.h"

namespace lrc::game {
class GameProcessFoundation;
class GameProcessInput;

//The actual descriptor consumed by device+44/+4C. The activation writes only
//one axis/direction: the unused second/third entries have no native meaning
//while axisCount==1. Zeroing those unused words is a host definedness guard.
struct NativePhysicalForceEffectDescription {
    std::uint32_t directionMode; //+00,3=the original Cartesian branch
    std::int32_t axisCount; //+04
    std::int32_t axes[3]; //+08
    float directions[3]; //+14
    float period; //+20
};
struct NativePhysicalForceEffect;
//Original spring009DFF88 and periodic009E001C both have15slots. Only the
//activation's consumed slots are named here; other original slots are retained
//as addresses, never manufactured callbacks or a newly published effect table.
struct NativePhysicalForceEffectMethods {
    void (__thiscall* destroy)(NativePhysicalForceEffect*); //+00,00595D94 RET0
    void (__thiscall* download)(NativePhysicalForceEffect*); //+04,00595984 RET0
    void (__thiscall* start)(NativePhysicalForceEffect*,std::uint32_t,std::uint8_t); //+08,00595DAC RET8
    std::uintptr_t unused0C[2];
    void (__thiscall* update)(NativePhysicalForceEffect*); //+14,00596028/00596740 RET0
    std::uintptr_t unused18[5];
    void (__thiscall* setMagnitude)(NativePhysicalForceEffect*,float); //+2C,RET4
    void (__thiscall* setCoefficient)(NativePhysicalForceEffect*,std::uint8_t,float); //+30,RET8
    void (__thiscall* setOffset)(NativePhysicalForceEffect*,float); //+34,RET4
    void (__thiscall* setDeadzone)(NativePhysicalForceEffect*,float); //+38,RET4
};
struct NativePhysicalForceEffect {const NativePhysicalForceEffectMethods* methods;};
using NativePhysicalForceEffectFactory=NativePhysicalForceEffect* (__thiscall*)(
    NativeJoystickDevice*,std::int32_t,const NativePhysicalForceEffectDescription*); //RET8

struct PhysicalSceneInputPrefixResult {
    std::uint32_t attachedControllers;
    bool savedProfileFound;
    NativeJoystickDevice* selected; //borrowed; the canonical registry retains it
};

//Finite input/effect operations within0048FEF5..004902A3, not complete
//0048FE68 activation. Preview/cameraTransform initialization is not performed.
//There is no new device, input registry, profile storage, PhysicalScene table
//or Ready flag. Scene-owned effects are released by the real scene teardown.
//Until HardwareInput is genuinely composed, a real attached game controller
//rejects BEFORE scene mutation. A confirmed real zero-device enumeration may
//take the original null-registry branch; no force-disable switch is supplied.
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
static_assert(sizeof(lrc::game::NativePhysicalForceEffectDescription)==0x24);
static_assert(offsetof(lrc::game::NativePhysicalForceEffectDescription,directions)==0x14);
static_assert(offsetof(lrc::game::NativePhysicalForceEffectDescription,period)==0x20);
static_assert(sizeof(lrc::game::NativePhysicalForceEffectMethods)==0x3C);
static_assert(offsetof(lrc::game::NativePhysicalForceEffectMethods,update)==0x14);
static_assert(offsetof(lrc::game::NativePhysicalForceEffectMethods,setMagnitude)==0x2C);
static_assert(offsetof(lrc::game::NativePhysicalForceEffectMethods,setCoefficient)==0x30);
static_assert(offsetof(lrc::game::NativePhysicalForceEffectMethods,setOffset)==0x34);
static_assert(offsetof(lrc::game::NativePhysicalForceEffectMethods,setDeadzone)==0x38);
