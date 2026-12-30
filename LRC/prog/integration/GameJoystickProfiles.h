#pragma once
#include "game/ScoreNativeStorage.h"
#include "GameJoystickEffects.h"
#include "recovery/foundation_datablock.h"
struct lua_State;

namespace lrc::game {
struct NativeJoystickState;
struct NativeJoystickListener;
struct NativeJoystickDevice {
    virtual const char* name() const = 0;
    virtual const NativeJoystickState* state() const = 0;
    virtual void attachClient(NativeJoystickListener*) = 0;
    virtual NativeJoystickListener* client() const = 0;
    virtual int buttonCount() const = 0;
    virtual const char* buttonName(int index) const = 0;
    virtual int axisCount() const = 0;
    virtual const char* axisName(int index) const = 0;
    virtual int hatCount() const = 0;
    virtual const char* hatName(int index) const = 0;
    virtual int buttonId(const char* label) const = 0;
    virtual int axisId(const char* label) const = 0;
    virtual int hatId(const char* label) const = 0;
    virtual void setAxisRange(int index, float minimum, float maximum) = 0;
    virtual bool button(int index) const = 0;
    virtual double axisPosition(int index) const = 0;
    virtual int hatPosition(int index) const = 0;
    virtual JoystickCondition* createCondition(int type, const NativePhysicalForceEffectDescription*) = 0;
    virtual JoystickConstant* createConstant(const NativePhysicalForceEffectDescription*, float magnitude) = 0;
    virtual JoystickPeriodic* createPeriodic(int type, const NativePhysicalForceEffectDescription*) = 0;
    virtual JoystickRamp* createRamp(const NativePhysicalForceEffectDescription*, float start, float end) = 0;
protected:
    ~NativeJoystickDevice() = default;
};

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
    void apply(NativeJoystickDevice&) const;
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
