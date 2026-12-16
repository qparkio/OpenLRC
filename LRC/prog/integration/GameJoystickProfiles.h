#pragma once
#include "game/ScoreNativeStorage.h"
#include "recovery/foundation_datablock.h"
struct lua_State;

namespace lrc::game {
struct NativeJoystickDevice;
struct NativeJoystickState;
struct NativeJoystickListener;
struct NativeJoystickDeviceMethods {
    const char* (__thiscall* name)(NativeJoystickDevice*); //+00,00409c88
    const NativeJoystickState* (__thiscall* state)(NativeJoystickDevice*); //+04,00592d54
    void (__thiscall* attachClient)(NativeJoystickDevice*,NativeJoystickListener*); //+08,00594268 RET04
    NativeJoystickListener* (__thiscall* client)(NativeJoystickDevice*); //+0c,00401db0
    void (__thiscall* detachClient)(NativeJoystickDevice*); //+10,00594298 RET0
    const char* (__thiscall* buttonName)(NativeJoystickDevice*,std::int32_t); //+14,0059429c RET04
    std::int32_t (__thiscall* axisCount)(NativeJoystickDevice*); //+18,00408338
    const char* (__thiscall* axisName)(NativeJoystickDevice*, std::int32_t); //+1c,00408368
    std::int32_t (__thiscall* hatCount)(NativeJoystickDevice*); //+20,00666108
    const char* (__thiscall* hatName)(NativeJoystickDevice*,std::int32_t); //+24,00594318 RET04
    std::int32_t (__thiscall* buttonId)(NativeJoystickDevice*,const char*); //+28,00594354 RET04
    std::int32_t (__thiscall* axisId)(NativeJoystickDevice*, const char*); //+2c
    std::int32_t (__thiscall* hatId)(NativeJoystickDevice*,const char*); //+30,00594474 RET04
    void (__thiscall* setAxisRange)(NativeJoystickDevice*, std::int32_t, float, float); //+34,00408454 RET0c
    std::uint8_t (__thiscall* button)(NativeJoystickDevice*,std::int32_t); //+38,00594554 RET04
    float (__thiscall* axisPosition)(NativeJoystickDevice*, std::int32_t); //+3c,004083fc liveST0
    std::int32_t (__thiscall* hatPosition)(NativeJoystickDevice*,std::int32_t); //+40,005945b0 RET04
    // Four distinct force-effect allocation slots. Their complete native bodies
    // and return cleanup are retained by GameHardwareInput's source table.
    std::uintptr_t forceEffect44[4]; //+44..50
};
struct NativeJoystickDevice { const NativeJoystickDeviceMethods* methods; };

struct NativeJoystickParameters {
    std::int32_t steerId, brakeId, throttleId; //+00/+04/+08
    float steerDeadzone, brakeDeadzone, throttleDeadzone; //+0c/+10/+14
    float btCenter, btDeadzone;               //+18/+1c
    std::uint8_t singleBrakeThrottle;         //+20
    std::uint8_t unknown21[3];
    float steerMin, steerMax;                //+24/+28
    float btMin, btMax;                      //+2c/+30
    float throttleMin, throttleMax;          //+34/+38
    float brakeMin, brakeMax;                //+3c/+40
    std::uint8_t digitalGasBrake, digitalSteering; //+44/+45
    std::uint8_t unknown46[2];
    void Load(const foundation::DataBlock&, NativeJoystickDevice*); //00408fcc
};
struct NativeJoystickConfig;
struct NativeJoystickConfigMethods {
    void (__thiscall* pushLua)(NativeJoystickConfig*, lua_State*); //009bd238,00407e98
};
struct NativeJoystickConfig {
    const NativeJoystickConfigMethods* methods; //+00
    NativeJoystickParameters parameters;       //+04
    NativeScoreString name;                    //+4c
    std::uint8_t luaWrapperFlag;               //+5c, untouched by construction
    std::uint8_t unknown5d[3];
    void Initialize();
    void PushLua(lua_State*);                  //00407e98
};

class GameJoystickProfileServices {
public:
    GameJoystickProfileServices(ScoreNativeTable<NativeJoystickConfig>& configs,
        NativeScoreString& current) noexcept : configs(configs), current(current) {}
    ~GameJoystickProfileServices();
    void Activate();
    void Deactivate() noexcept;
    static GameJoystickProfileServices& Required();
    ScoreNativeTable<NativeJoystickConfig>& configs; //009301e8
    NativeScoreString& current;                    //009301f8
};
void LoadSavedJoystick(const foundation::DataBlock&); //0040947c
void SaveSavedJoystick(foundation::DataBlock&);       //00409af8
}
static_assert(sizeof(lrc::game::NativeJoystickParameters) == 0x48);
static_assert(offsetof(lrc::game::NativeJoystickParameters, singleBrakeThrottle) == 0x20);
static_assert(sizeof(lrc::game::NativeJoystickConfig) == 0x60);
static_assert(offsetof(lrc::game::NativeJoystickConfig, name) == 0x4c);
static_assert(offsetof(lrc::game::NativeJoystickConfig, luaWrapperFlag) == 0x5c);
static_assert(offsetof(lrc::game::NativeJoystickDeviceMethods, axisId) == 0x2c);
static_assert(offsetof(lrc::game::NativeJoystickDeviceMethods, axisCount) == 0x18);
static_assert(offsetof(lrc::game::NativeJoystickDeviceMethods, axisName) == 0x1c);
static_assert(offsetof(lrc::game::NativeJoystickDeviceMethods, axisPosition) == 0x3c);
static_assert(offsetof(lrc::game::NativeJoystickDeviceMethods, setAxisRange) == 0x34);
static_assert(offsetof(lrc::game::NativeJoystickDeviceMethods, forceEffect44) == 0x44);
static_assert(sizeof(lrc::game::NativeJoystickDeviceMethods) == 0x54);
