#pragma once

#include "game/scoreholder_native.h"
#include "game/LadaGameMode.h"
#include "memory/MathExponentialLogarithm.h"
#include <cstddef>
#include <cstdint>

struct NativeUserPreferences;
struct NativePreferenceChannel;
struct NativeUserPreferenceMethods {
    void (__thiscall* pushLua)(NativeUserPreferences*, lua_State*); // +00,004106d0
};

// Allocation0x34 in004111a0. Volumes are stored as floating-point decibels,
// while Lua profile svol/mvol/cvol contain linear volume values.
struct NativeUserPreferences {
    const NativeUserPreferenceMethods* methods; // +00,009bd6d8
    std::uint8_t autoGBox;                     // +04
    std::uint8_t unknown05[3];
    std::int32_t difficulty;                   // +08, profile Real
    std::uint8_t enableTraffic;                // +0c
    std::uint8_t drawCarDamage;                // +0d
    std::uint8_t unknown0e[2];
    float visRangeCoefficient;                // +10
    std::int32_t dynCubeQuality;               // +14, profile Real
    float dynCubeUpdateRate;                   // +18
    std::uint8_t dynCubeSepUpd;                // +1c
    std::uint8_t unknown1d[3];
    float dynVisRangeCoefficient;              // +20
    float soundDecibels;                       // +24
    float musicDecibels;                       // +28
    float carDecibels;                         // +2c
    std::uint8_t fullSndQuality;               // +30
    std::uint8_t luaWrapperFlag;               // +31, pushLua clears it
    std::uint8_t unknown32[2];

    void setGameDefaults();                    //00411094
    void setVideoDefaults();                   //004110a4
    void setAudioDefaults();                   //004110cc
    void setDefaults();                        //00411184, preserves reserved bytes
    void writeProfile(lrc::foundation::DataBlock&); //004108a0
    void readProfile(const lrc::foundation::DataBlock&); //00410b8c
    void pushLua(lua_State*);                   //004106d0
    std::int32_t saveLua(lua_State*);            //0041082c, returns1
    std::int32_t loadLua(lua_State*);            //00410b18, returns0
    std::int32_t resetDefaultsLua(lua_State*);   //004110e4
    std::int32_t applyVolumes(lua_State*);      //00411040
};

using NativePreferenceMusicOwner = NativeLadaGameMode;

namespace lrc::game {

// Real FMOD channel boundary0059c87e. Its owning audio runtime supplies the
// imported method, and outlives all channels and this service context.
struct UserPreferenceAudioBinding {
    std::int32_t (__stdcall* setChannelVolume)(NativePreferenceChannel*, float);
};
class UserPreferenceServices {
public:
    UserPreferenceServices(float& visibilityCoefficient, float& masterSoundGain,
        NativePreferenceMusicOwner*& musicOwner, NativePreferenceChannel*& radioChannel,
        UserPreferenceAudioBinding audio, std::uint32_t& mathCpuClassification,
        math::FloatMathErrorProvider& mathErrors) noexcept
        : visibilityCoefficient(visibilityCoefficient), masterSoundGain(masterSoundGain),
          musicOwner(musicOwner), radioChannel(radioChannel), audio(audio),
          mathCpuClassification(mathCpuClassification), mathErrors(mathErrors) {}
    ~UserPreferenceServices();
    void Activate();
    void Deactivate() noexcept;
    static UserPreferenceServices& Required();
    void SetMasterSoundVolume(std::int32_t); //00692304
    void ApplyModeMusicVolume();             //004e05a8
    void ApplyRadioVolume();                 //00412ed4

    float& visibilityCoefficient;           //0092b5b8
    float& masterSoundGain;                 //0092d240
    NativePreferenceMusicOwner*& musicOwner; //00931ec0
    NativePreferenceChannel*& radioChannel; //0093027c
    UserPreferenceAudioBinding audio;
    std::uint32_t& mathCpuClassification;   //009b7508, existing Engine dispatch state
    math::FloatMathErrorProvider& mathErrors; // actual CRT math-error owner
};

// Publishes the same00930244 object read by NativeUserOptions/PeekUserOptions.
// Failed allocation returns null without changing the current global pointer.
NativeUserPreferences* InitializeUserPreferences(); //004111a0, allocator009b6a38
// Shared x87/FISTP/Engine-exp path used by004dfefc and preference consumers.
float GamePreferenceGain(float storedDecibels);

}

static_assert(sizeof(NativeUserPreferences) == 0x34);
static_assert(offsetof(NativeUserPreferences, autoGBox) == 0x04);
static_assert(offsetof(NativeUserPreferences, dynCubeUpdateRate) == 0x18);
static_assert(offsetof(NativeUserPreferences, soundDecibels) == 0x24);
static_assert(offsetof(NativeUserPreferences, fullSndQuality) == 0x30);
static_assert(offsetof(NativeUserPreferences, luaWrapperFlag) == 0x31);
static_assert(offsetof(NativePreferenceMusicOwner, channel) == 0x30);
