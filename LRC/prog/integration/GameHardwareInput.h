#pragma once
#include "GameProcessInput.h"
#include "GameNativeModules.h"
#include "GameJoystickSetup.h"
#include <memory>

namespace lrc::game {
struct NativeJoystickState {
    std::int32_t axes[8];
    std::uint32_t buttons,previousButtons;
    std::int32_t hats[4],previousHats[4];
};
struct NativeJoystickListenerMethods {
    void (__thiscall* attach)(NativeJoystickListener*,NativeJoystickDevice*);
    void (__thiscall* detach)(NativeJoystickListener*,NativeJoystickDevice*);
    void (__thiscall* changed)(NativeJoystickListener*,NativeJoystickDevice*,std::int32_t);
};
struct NativeJoystickListener {const NativeJoystickListenerMethods* methods;};
struct NativeJoystickEffect;
struct NativeJoystickAxis {
    std::int32_t stateIndex,objectType;
    float bias,scale;
    std::int32_t* current;
    NativeScoreString name;
};
//These are original allocated records, never overlays of semantic Engine devices.
struct NativeJoystickHardwareDevice:NativeJoystickDevice {
    void* directInputDevice;
    NativeJoystickListener* listener;
    NativeJoystickState current;
    ScoreNativeTable<NativeJoystickEffect*> effects;
    void* notificationEvent;
    std::int32_t deviceIndex;
    std::uint8_t forceFeedback;
    std::uint8_t untouched6d[3];
    ScoreNativeTable<NativeScoreString> buttonNames;
    ScoreNativeTable<NativeJoystickAxis> axes;
    ScoreNativeTable<NativeScoreString> hatNames;
    NativeScoreString name;
};
struct NativeJoystickHardwareRegistry:NativeJoystickDeviceRegistry {
    ScoreNativeTable<NativeJoystickHardwareDevice*> devices;
    ScoreNativeTable<void*> waitHandles;
    NativeJoystickListener* listener;
    std::uint8_t enabled;
    std::uint8_t untouched29[3];
    void* controlEvent;
    std::uint32_t workerCommand;
    void* workerThread;
};
struct NativeJoystickDriver;
struct NativeJoystickButtonState;
struct NativeJoystickSnapshot;
struct NativeJoystickButtonStateMethods {
    void (__thiscall* destroy)(NativeJoystickButtonState*,std::uint32_t);
    NativeJoystickDriver* (__thiscall* driver)(NativeJoystickButtonState*);
    std::uint32_t (__thiscall* buttons)(NativeJoystickButtonState*);
    std::uint32_t (__thiscall* button)(NativeJoystickButtonState*,std::int32_t);
    std::uint32_t (__thiscall* unusedWord)(NativeJoystickButtonState*,std::uint32_t);
};
struct NativeJoystickButtonState {const NativeJoystickButtonStateMethods* methods;};
struct NativeJoystickDriverMethods {
    void (__thiscall* destroy)(NativeJoystickDriver*,std::uint32_t);
    std::int32_t (__thiscall* deviceId)(NativeJoystickDriver*);
    std::int32_t (__thiscall* type)(NativeJoystickDriver*);
    std::uint8_t (__thiscall* enable)(NativeJoystickDriver*,std::int32_t);
    NativeJoystickButtonState* (__thiscall* state)(NativeJoystickDriver*);
    void (__thiscall* writeState)(NativeJoystickDriver*,void*);
    NativeJoystickSnapshot* (__thiscall* readState)(NativeJoystickDriver*,void*);
    const char* (__thiscall* buttonName)(NativeJoystickDriver*,std::int32_t);
    void (__thiscall* selectDevice)(NativeJoystickDriver*,std::int32_t);
};
struct NativeJoystickDriver {
    const NativeJoystickDriverMethods* methods;
    NativeJoystickButtonState buttonState;
    std::int32_t deviceIndex;
    NativeScoreString name;
};
struct NativeJoystickSnapshot:NativeJoystickButtonState {
    NativeJoystickState saved;
    NativeJoystickDriver* source;
};
using NativeJoystickDriverGetter=NativeJoystickDriver* (__cdecl*)();
struct GameHardwareInputState {
    NativeJoystickDriver*& driver; //00932994
    NativeGameModule*& module; //00932998
    NativeJoystickListener*& listener; //00932990
    NativeJoystickDeviceRegistry*& devices; //009329a4
    NativeJoystickDriverGetter& provider; //009a19c8
    std::uint8_t& joystickPresent; //00932cc8
    std::uint8_t& joystickEnabled; //00932cc9
};
//Owns only semantic driver/snapshot adapters. COM devices, raw Tabs and module
//state follow their original native lifetimes using the sole process allocator.
class GameHardwareInputServices final {
public:
    GameHardwareInputServices(GameHardwareInputState,GameProcessFoundation&,GameProcessInput&);
    ~GameHardwareInputServices();
    void Activate();
    void Deactivate() noexcept;
    static GameHardwareInputServices& Required();
    input::InputDeviceDriver* Driver();
    GameHardwareInputState state;
    GameProcessFoundation& foundation;
    GameProcessInput& input;
private:
    struct State;
    std::unique_ptr<State> adapters_;
};
void InitializeProcessGameGlobals(); //005450cc
NativeJoystickDeviceRegistry* CreateGameJoystickRegistry(); //005925a4
void InitializeGameJoystickModule(); //00545058
void ShutdownGameJoystickModule(); //005450a8
NativeJoystickDriver* GameJoystickNativeDriver(); //005450c4
}
static_assert(sizeof(lrc::game::NativeJoystickState)==0x48);
static_assert(sizeof(lrc::game::NativeJoystickAxis)==0x24);
static_assert(sizeof(lrc::game::NativeJoystickHardwareDevice)==0xb0);
static_assert(offsetof(lrc::game::NativeJoystickHardwareDevice,current)==0x0c);
static_assert(offsetof(lrc::game::NativeJoystickHardwareDevice,effects)==0x54);
static_assert(offsetof(lrc::game::NativeJoystickHardwareDevice,notificationEvent)==0x64);
static_assert(offsetof(lrc::game::NativeJoystickHardwareDevice,axes)==0x80);
static_assert(offsetof(lrc::game::NativeJoystickHardwareDevice,name)==0xa0);
static_assert(sizeof(lrc::game::NativeJoystickHardwareRegistry)==0x38);
static_assert(offsetof(lrc::game::NativeJoystickHardwareRegistry,enabled)==0x28);
static_assert(offsetof(lrc::game::NativeJoystickHardwareRegistry,workerCommand)==0x30);
static_assert(sizeof(lrc::game::NativeJoystickDriverMethods)==0x24);
static_assert(sizeof(lrc::game::NativeJoystickDriver)==0x1c);
static_assert(sizeof(lrc::game::NativeJoystickSnapshot)==0x50);
