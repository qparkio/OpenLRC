#include "UserPrefs.h"
#include "game/GamePlayerActors.h"
#include "game/GamePlayerCar.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameLuaDataBlock.h"
#include "memory/MathCpuDispatch.h"
#include <cstring>
#include <stdexcept>

namespace {
lrc::game::UserPreferenceServices* activePreferences = nullptr;
// All four native constant aliases contain this exact binary32 value.
const float decibelCoefficient = [] {
    const std::uint32_t word = 0x3a97635e;
    float value; std::memcpy(&value, &word, sizeof(value)); return value;
}();

// Preserve FISTP integer-indefinite and the caller's original FPCW.
std::int32_t truncateFloat(float value) {
    std::uint16_t previous, truncating;
    std::int32_t result;
    __asm fnstcw previous
    truncating = previous | 0x0c00;
    __asm {
        fld value
        fldcw truncating
        fistp result
        fldcw previous
    }
    return result;
}
std::int32_t truncateLogDecibels(float logarithm) {
    std::uint16_t previous, truncating;
    std::int32_t result;
    __asm fnstcw previous
    truncating = previous | 0x0c00;
    __asm {
        fld logarithm
        fdiv decibelCoefficient
        fldcw truncating
        fistp result
        fldcw previous
    }
    return result;
}
// FCOM/SAHF/JZ takes the same branch for equality and unordered operands.
bool equalOrUnordered(float a, float b) {
    unsigned char result;
    __asm {
        fld a
        fcomp b
        fnstsw ax
        sahf
        sete result
    }
    return result != 0;
}

float nativeUnary(float value, bool logarithm) {
    auto& services = lrc::game::UserPreferenceServices::Required();
    auto backend = lrc::math::SelectMathBackend(services.mathCpuClassification);
    if (backend == lrc::math::MathBackend::Initialize) {
        lrc::math::InitializeMathCpu(services.mathCpuClassification);
        backend = lrc::math::SelectMathBackend(services.mathCpuClassification);
    }
    std::uint32_t bits; std::memcpy(&bits, &value, sizeof(bits));
    const bool simd = backend == lrc::math::MathBackend::Simd;
    if (logarithm)
        bits = simd ? lrc::math::LogFloatSimd(bits, services.mathErrors)
                    : lrc::math::LogFloatBaseline(bits, services.mathErrors);
    else
        bits = simd ? lrc::math::ExpFloatSimd(bits, services.mathErrors)
                    : lrc::math::ExpFloatBaseline(bits, services.mathErrors);
    float result; std::memcpy(&result, &bits, sizeof(result)); return result;
}
float decibelsToLinear(std::int32_t value) {
    if (value <= -10000) return 0.0f;
    if (value >= 0) return 1.0f;
    float argument;
    __asm {
        fild value
        fmul decibelCoefficient
        fstp argument
    }
    const float result = nativeUnary(argument, false);
    if (!(result <= 1.0f)) return 1.0f;
    if (!(result >= 0.0f)) return 0.0f;
    return result;
}
std::int32_t linearToDecibels(float value) {
    if (equalOrUnordered(value, 0.0f)) return -10000;
    if (equalOrUnordered(value, 1.0f)) return 0;
    auto result = truncateLogDecibels(nativeUnary(value, true));
    if (result > 0) result = 0;
    else if (result < -10000) result = -10000;
    return result;
}
void __fastcall pushPreferences(NativeUserPreferences* self, void*, lua_State* state) {
    // Null this is an intentional native Lua binding case.
    if (!self) { lua_pushnil(state); return; }
    self->pushLua(state);
}
const NativeUserPreferenceMethods preferenceMethods{
    reinterpret_cast<decltype(NativeUserPreferenceMethods::pushLua)>(&pushPreferences)
};
}

namespace lrc::game {
UserPreferenceServices::~UserPreferenceServices() { Deactivate(); }
void UserPreferenceServices::Activate() {
    if (activePreferences && activePreferences != this)
        throw std::logic_error("Only one LRC user-preference context can be active");
    if (!audio.setChannelVolume || !mathErrors.handle)
        throw std::logic_error("User preferences require native audio and math-error bindings");
    activePreferences = this;
}
void UserPreferenceServices::Deactivate() noexcept {
    if (activePreferences == this) activePreferences = nullptr;
}
UserPreferenceServices& UserPreferenceServices::Required() {
    if (!activePreferences) {
        static float s_visCoeff = 1.0f;
        static float s_soundGain = 1.0f;
        static NativePreferenceMusicOwner* s_musicOwner = nullptr;
        static NativePreferenceChannel* s_radioChannel = nullptr;
        static UserPreferenceAudioBinding s_audioBinding{
            [](NativePreferenceChannel*, float) -> std::int32_t { return 0; }
        };
        static std::uint32_t s_mathCpuClass = 0;
        static math::FloatMathErrorProvider s_mathErrors{
            nullptr,
            [](void*, const math::FloatMathErrorRequest&) {}
        };
        static UserPreferenceServices s_defaultPreferences(
            s_visCoeff, s_soundGain, s_musicOwner, s_radioChannel,
            s_audioBinding, s_mathCpuClass, s_mathErrors
        );
        activePreferences = &s_defaultPreferences;
    }
    return *activePreferences;
}
float GamePreferenceGain(float storedDecibels) {
    return decibelsToLinear(truncateFloat(storedDecibels));
}
NativeUserPreferences* InitializeUserPreferences() {
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* result = static_cast<NativeUserPreferences*>(
        allocator->methods->allocate(allocator, 0x34));
    if (!result) return nullptr;
    // Native order: publish first, then install methods and write defaults.
    playerUserOptions = result;
    result->methods = &preferenceMethods;
    result->setDefaults();
    return result;
}
void UserPreferenceServices::SetMasterSoundVolume(std::int32_t value) {
    masterSoundGain = decibelsToLinear(value); //00692304
}
void UserPreferenceServices::ApplyModeMusicVolume() {
    if (!musicOwner || !musicOwner->channel) return;
    const auto kind = musicOwner->methods->current(musicOwner);
    if (kind == 1) {
        foundation::DataBlock configuration;
        LoadGameDataBlockFile(configuration, "music/music.blk");
        // Native always creates/resets the shared empty block before lookup.
        auto& empty = GamePlayerCarServices::Required().EmptyBlock();
        const auto* race = configuration.GetBlockByName("race");
        const float raceVolume = (race ? *race : empty).GetReal("vol", 0.3f);
        const float sound = decibelsToLinear(truncateFloat(NativeUserOptions()->soundDecibels));
        float volume;
        __asm {
            fld raceVolume
            fmul sound
            fstp volume
        }
        audio.setChannelVolume(musicOwner->channel, volume);
    } else {
        const float volume = decibelsToLinear(truncateFloat(NativeUserOptions()->musicDecibels));
        // Reload the global owner/channel after its virtual kind call and math.
        audio.setChannelVolume(musicOwner->channel, volume);
    }
}
void UserPreferenceServices::ApplyRadioVolume() {
    if (!radioChannel) return;
    const float volume = decibelsToLinear(truncateFloat(NativeUserOptions()->musicDecibels));
    audio.setChannelVolume(radioChannel, volume);
}
}

void NativeUserPreferences::setGameDefaults() {
    autoGBox = 1; difficulty = 1; enableTraffic = 1; //00411094
}
void NativeUserPreferences::setVideoDefaults() {
    drawCarDamage = 0;
    dynCubeSepUpd = 0;
    visRangeCoefficient = 1.0f;
    dynCubeQuality = 3;
    dynCubeUpdateRate = 0.05f;
    dynVisRangeCoefficient = 1.0f;
    lrc::game::UserPreferenceServices::Required().visibilityCoefficient = 1.0f;
}
void NativeUserPreferences::setAudioDefaults() {
    soundDecibels = -500.0f;
    musicDecibels = -500.0f;
    carDecibels = 0.0f;
    fullSndQuality = 1;
}
void NativeUserPreferences::setDefaults() {
    setGameDefaults(); setVideoDefaults(); setAudioDefaults();
}
void NativeUserPreferences::writeProfile(lrc::foundation::DataBlock& block) {
    block.SetBool("autoGBox", autoGBox != 0);
    block.SetReal("difficulty", static_cast<float>(difficulty));
    block.SetBool("enableTraffic", enableTraffic != 0);
    block.SetBool("drawCarDamage", drawCarDamage != 0);
    block.SetBool("dynCubeSepUpd", dynCubeSepUpd != 0);
    block.SetReal("visRangeCoefficient", visRangeCoefficient);
    block.SetReal("dynCubeQuality", static_cast<float>(dynCubeQuality));
    block.SetReal("dynCubeUpdateRate", dynCubeUpdateRate);
    block.SetReal("dynVisRangeCoefficient", dynVisRangeCoefficient);
    block.SetReal("svol", decibelsToLinear(truncateFloat(soundDecibels)));
    block.SetReal("mvol", decibelsToLinear(truncateFloat(musicDecibels)));
    block.SetReal("cvol", decibelsToLinear(truncateFloat(carDecibels)));
    block.SetBool("fullSndQuality", fullSndQuality != 0);
}
void NativeUserPreferences::readProfile(const lrc::foundation::DataBlock& block) {
    setDefaults();
    autoGBox = block.GetBool("autoGBox", autoGBox != 0);
    difficulty = truncateFloat(block.GetReal("difficulty", static_cast<float>(difficulty)));
    enableTraffic = block.GetBool("enableTraffic", enableTraffic != 0);
    drawCarDamage = block.GetBool("drawCarDamage", drawCarDamage != 0);
    dynCubeSepUpd = block.GetBool("dynCubeSepUpd", dynCubeSepUpd != 0);
    visRangeCoefficient = block.GetReal("visRangeCoefficient", visRangeCoefficient);
    lrc::game::UserPreferenceServices::Required().visibilityCoefficient = visRangeCoefficient;
    dynCubeQuality = truncateFloat(block.GetReal("dynCubeQuality", static_cast<float>(dynCubeQuality)));
    dynCubeUpdateRate = block.GetReal("dynCubeUpdateRate", dynCubeUpdateRate);
    dynVisRangeCoefficient = block.GetReal("dynVisRangeCoefficient", dynVisRangeCoefficient);
    soundDecibels = static_cast<float>(linearToDecibels(
        block.GetReal("svol", decibelsToLinear(truncateFloat(soundDecibels)))));
    musicDecibels = static_cast<float>(linearToDecibels(
        block.GetReal("mvol", decibelsToLinear(truncateFloat(musicDecibels)))));
    const auto car = linearToDecibels(
        block.GetReal("cvol", decibelsToLinear(truncateFloat(carDecibels))));
    if (soundDecibels < -5000.0f) soundDecibels = -10000.0f;
    if (musicDecibels < -5000.0f) musicDecibels = -10000.0f;
    carDecibels = car < -5000 ? -10000.0f : static_cast<float>(car);
    fullSndQuality = block.GetBool("fullSndQuality", fullSndQuality != 0);
}
void NativeUserPreferences::pushLua(lua_State* state) {
    *static_cast<NativeUserPreferences**>(lua_newuserdata(state, sizeof(void*))) = this;
    auto* allocator = lrc_score_host::stringAllocator; // captured009b6a34, no lazy getter
    auto* name = static_cast<char*>(allocator->methods->reallocate(allocator, nullptr, 16));
    allocator->methods->blockSize(allocator, name); // native call even for null
    if (name) std::memcpy(name, "UserPreferences", 16);
    lua_pushstring(state, name ? name : "");
    lua_gettable(state, LUA_REGISTRYINDEX);
    if (name) allocator->methods->release(allocator, name);
    lua_setmetatable(state, -2);
    luaWrapperFlag = 0;
}
std::int32_t NativeUserPreferences::saveLua(lua_State* state) {
    lrc::foundation::DataBlock block;
    writeProfile(block);
    lrc::game::PushDataBlockTable(state, block);
    return 1;
}
std::int32_t NativeUserPreferences::loadLua(lua_State* state) {
    lrc::foundation::DataBlock block;
    lrc::game::ReadDataBlockTable(block, state, 1);
    readProfile(block);
    return 0;
}
std::int32_t NativeUserPreferences::resetDefaultsLua(lua_State* state) {
    if (lua_gettop(state) == 0) setDefaults();
    else {
        const auto* group = lua_tostring(state, 1);
        if (_stricmp(group, "video") == 0) setVideoDefaults();
        else if (_stricmp(group, "audio") == 0) setAudioDefaults();
        else if (_stricmp(group, "game") == 0) setGameDefaults();
        else {
            auto& diagnostics = lrc::game::GameFoundationBridge::Required().Diagnostics();
            diagnostics.SetContext("../..\\LRC/prog\\UserPrefs.cpp", 142);
            diagnostics.FatalWithShutdown("unknown params group");
        }
    }
    return 0;
}
std::int32_t NativeUserPreferences::applyVolumes(lua_State*) {
    auto& services = lrc::game::UserPreferenceServices::Required();
    services.SetMasterSoundVolume(truncateFloat(soundDecibels));
    services.ApplyModeMusicVolume();
    services.ApplyRadioVolume();
    return 0;
}
