#pragma once
#include "GameJoystickProfiles.h"

namespace lrc::game {
// The single native input-module owner referenced through009329a4. Its concrete
// hardware implementation is recovered in GameHardwareInput, separate from profiles.
struct NativeJoystickDeviceRegistry;
struct NativeJoystickListener;
struct NativeJoystickDeviceRegistryMethods {
    void (__thiscall* enable)(NativeJoystickDeviceRegistry*,std::uint8_t); //+00,00592964 RET04
    void (__thiscall* acquire)(NativeJoystickDeviceRegistry*); //+04,00592974
    void (__thiscall* unacquire)(NativeJoystickDeviceRegistry*); //+08,005929a8
    void (__thiscall* shutdown)(NativeJoystickDeviceRegistry*); //+0c,005450a8/00703094
    void (__thiscall* refresh)(NativeJoystickDeviceRegistry*); //+10,005956e4
    std::int32_t (__thiscall* deviceCount)(NativeJoystickDeviceRegistry*); //+14
    void (__thiscall* poll)(NativeJoystickDeviceRegistry*); //+18,00592a90
    NativeJoystickDevice* (__thiscall* device)(NativeJoystickDeviceRegistry*, std::int32_t); //+1c
    void (__thiscall* attachClient)(NativeJoystickDeviceRegistry*, NativeJoystickListener*); //+20,00545058
};
struct NativeJoystickDeviceRegistry { const NativeJoystickDeviceRegistryMethods* methods; };
struct NativeJoystickDeviceWrapper;
struct NativeJoystickDeviceWrapperMethods {
    void (__thiscall* pushLua)(NativeJoystickDeviceWrapper*, lua_State*); //009bd23c,00407ff4
};
struct NativeJoystickDeviceWrapper {
    const NativeJoystickDeviceWrapperMethods* methods; //+00
    std::uint8_t luaOwned;                            //+04, allocation leaves it untouched
    std::uint8_t unknown05[3];
    NativeJoystickDevice* device;                    //+08
};

// Required references preserve both native Tabs and the single hardware owner.
// Registration does not initialize these globals or silently supply devices.
class GameJoystickSetupServices {
public:
    GameJoystickSetupServices(GameJoystickProfileServices& profiles,
        NativeJoystickDeviceRegistry*& devices,
        ScoreNativeTable<NativeJoystickDeviceWrapper*>& wrappers) noexcept
        : profiles(profiles), devices(devices), wrappers(wrappers) {}
    ~GameJoystickSetupServices();
    void Activate();
    void Deactivate() noexcept;
    static GameJoystickSetupServices& Required();
    GameJoystickProfileServices& profiles;           //configs009301e8,current009301f8
    NativeJoystickDeviceRegistry*& devices;          //009329a4
    ScoreNativeTable<NativeJoystickDeviceWrapper*>& wrappers; //00930208..217
};
void RefreshGameJoystickConfigs(); //00408b98, reverse hardware order, forward name lookup
void EnterGameJoystickSetup();     //00409c88, allocate wrappers through009b6a38
void LeaveGameJoystickSetup();     //00409e00, ReleaseAnyMemory and free wrapper Tab
void PushJoystickDeviceWrapper(NativeJoystickDeviceWrapper*, lua_State*); //00407ff4
void WriteGameJoystickParameters(const NativeJoystickParameters&, foundation::DataBlock&); //004081ec
}
static_assert(offsetof(lrc::game::NativeJoystickDeviceRegistryMethods, deviceCount) == 0x14);
static_assert(offsetof(lrc::game::NativeJoystickDeviceRegistryMethods, device) == 0x1c);
static_assert(offsetof(lrc::game::NativeJoystickDeviceRegistryMethods, shutdown) == 0x0c);
static_assert(offsetof(lrc::game::NativeJoystickDeviceRegistryMethods, attachClient) == 0x20);
static_assert(sizeof(lrc::game::NativeJoystickDeviceRegistryMethods) == 0x24);
static_assert(sizeof(lrc::game::NativeJoystickDeviceWrapper) == 0x0c);
static_assert(offsetof(lrc::game::NativeJoystickDeviceWrapper, luaOwned) == 0x04);
static_assert(offsetof(lrc::game::NativeJoystickDeviceWrapper, device) == 0x08);
