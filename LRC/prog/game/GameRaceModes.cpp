#include "TrackInfo.h"
#include "GameTrackStorage.h"
#include "integration/GameLuaStrings.h"
#include <cstring>

namespace lrc::game {
namespace {
std::int32_t wrapAdd(std::int32_t value, std::uint32_t added) noexcept {
    const auto bits = static_cast<std::uint32_t>(value) + added;
    std::int32_t result;
    std::memcpy(&result, &bits, sizeof(result));
    return result;
}
float integerFloat(std::int32_t value) noexcept {
    float result;
    __asm {
        fild value
        fstp result
    }
    return result;
}
std::int32_t truncateReal(float value) noexcept {
    std::uint16_t previous, temporary;
    std::int32_t result;
    __asm {
        fnstcw previous
        mov ax, previous
        or ax, 0c00h
        mov temporary, ax
        fld value
        fldcw temporary
        fistp result
        fldcw previous
    }
    return result;
}
std::int32_t truncateStyle(float value) noexcept {
    constexpr float minusOne = -1.0f;
    std::uint16_t previous, temporary;
    std::int32_t result;
    __asm {
        fld value
        fadd minusOne
        fnstcw previous
        mov ax, previous
        or ax, 0c00h
        mov temporary, ax
        fldcw temporary
        fistp result
        fldcw previous
    }
    return result;
}
bool positiveDeviceCount(float value) noexcept {
    constexpr float zero = 0.0f;
    unsigned char result;
    __asm {
        fld value
        fcomp zero
        fnstsw ax
        sahf
        seta result
    }
    return result != 0;
}
bool moreDevices(std::int32_t index, float count) noexcept {
    unsigned char result;
    __asm {
        fld count
        fild index
        fcompp
        fnstsw ax
        sahf
        setb result
    }
    //004feeb1 tests CF alone: a later unordered count also repeats the loop.
    return result != 0;
}
std::int32_t integerSetting(const foundation::DataBlock& block, const char* name) {
    const auto integer = block.GetInt(name, -1);
    return integer > 0 ? integer : truncateReal(block.GetReal(name, -1.0f));
}
float realSetting(const foundation::DataBlock& block, const char* name) {
    const auto integer = block.GetInt(name, -1);
    return integer > 0 ? integerFloat(integer) : block.GetReal(name, -1.0f);
}
const char* const deviceNames[12] = {
    nullptr, "two_wheel", "two_wheel", "braked_overturn", "fly_rotate",
    "turbo", "force_field", "air_auto_adjust", "attack1", "attack2",
    "shock_wave", "regeneration"
};
}

NativeScoreRace* InitializeNativeRace(NativeScoreRace& race, NativeScoreRaceGroup* track,
    const foundation::DataBlock& definition) {
    NativeScoreString* strings[] = {
        &race.modifierName, &race.uiCodeName, &race.title, &race.description, &race.condition
    };
    std::int32_t initializedStrings = 0;
    bool devicesInitialized = false;
    race.adrenalineScoreMultiplier = -1.0f;
    race.adrenalineTimeGrowth = -1.0f;
    race.manualGearbox = 0;
    race.sprintLength = -1;
    try {
        for (std::int32_t i = 0; i < 4; ++i) {
            ++initializedStrings; // header exists before the lazy allocator call
            track_storage::Initialize(*strings[i], true);
        }
        race.opened = 0;
        race.finalRace = 0;
        race.unknown5c = 0;
        race.laps = 2;
        race.timeLimit = -1.0f;
        race.speedLimit = -1.0f;
        race.speedLimitDelta = 20.0f;
        race.fallSpeedTime = 5.0f;
        race.speedLimitTries = 3;
        race.speedLimitIncreaseTime = 0.0f;
        race.fragLimit = 0;
        ++initializedStrings;
        track_storage::Initialize(race.condition, false);
        lrc_score_host::assignString(&race.condition, "");
        race.track = track;
        race.allowedDevices.initialize(lrc_score_host::scoreAllocator);
        devicesInitialized = true;
        race.mode = DecodeNativeRaceMode(definition.GetStr("type", nullptr));
        if (race.mode == -1) {
            auto& diagnostics = GameTrackCatalogServices::Required().foundation.Diagnostics();
            diagnostics.SetContext("../..\\LRC/prog/game\\TrackInfo.cpp", 87);
            diagnostics.FatalWithShutdown("invalid racemode type: '%s'",
                definition.GetStr("type", nullptr));
        }
        race.firstPlaceBonusStyle = 0;
        race.firstPlaceBonusPercent = 0.0f;
        race.secondPlaceBonusStyle = 0;
        race.secondPlaceBonusPercent = 0.0f;
        race.directionBypass = 0;
        race.unknown30 = 0;
        LoadNativeRaceSettings(race, definition);
    } catch (...) {
        if (devicesInitialized && race.allowedDevices.entries)
            race.allowedDevices.allocator->methods->release(
                race.allowedDevices.allocator, race.allowedDevices.entries);
        while (initializedStrings > 0) track_storage::Release(*strings[--initializedStrings]);
        throw;
    }
    return &race;
}

void LoadNativeRaceSettings(NativeScoreRace& race, const foundation::DataBlock& definition) {
    race.laps = integerSetting(definition, "laps");
    race.sprintLength = integerSetting(definition, "sprintLength");
    race.timeLimit = realSetting(definition, "timelimit");
    race.speedLimit = realSetting(definition, "speedlimit");
    race.speedLimitDelta = realSetting(definition, "speedlimitdelta");
    race.speedLimitIncreaseTime = realSetting(definition, "speedlimit_inc_time");
    race.speedLimitTries = integerSetting(definition, "speedlimit_num_tries");
    race.fallSpeedTime = realSetting(definition, "fallspeedtime");
    race.fragLimit = integerSetting(definition, "fraglimit");

    auto style = definition.GetInt("firstPlaceBonusStyle", 1);
    race.firstPlaceBonusStyle = wrapAdd(style, 0xffffffffu);
    race.firstPlaceBonusStyle = truncateStyle(
        definition.GetReal("firstPlaceBonusStyle", integerFloat(style)));
    race.firstPlaceBonusPercent = definition.GetReal("firstPlaceBonusPercent", 0.0f);
    style = definition.GetInt("secondPlaceBonusStyle", wrapAdd(race.firstPlaceBonusStyle, 1));
    race.secondPlaceBonusStyle = wrapAdd(style, 0xffffffffu);
    race.secondPlaceBonusStyle = truncateStyle(
        definition.GetReal("secondPlaceBonusStyle", integerFloat(style)));
    race.secondPlaceBonusPercent = definition.GetReal("secondPlaceBonusPercent", 0.0f);
    race.adrenalineScoreMultiplier = definition.GetReal("adrScoreMul", race.adrenalineScoreMultiplier);
    race.adrenalineTimeGrowth = definition.GetReal("adrTimeGrowK", race.adrenalineTimeGrowth);
    race.manualGearbox = definition.GetBool("forcedManualGearBox", race.manualGearbox);
    race.finalRace = definition.GetBool("final", false);

    race.allowedDevices.release();
    const auto* allowed = definition.GetBlockByName("allowedAdrDevices");
    if (allowed) {
        auto& table = race.allowedDevices;
        if (table.capacity >= 12) table.count = 12;
        else {
            auto* replacement = static_cast<std::uint8_t*>(table.allocator->methods->reallocate(
                table.allocator, table.entries, 12));
            const auto bytes = table.allocator->methods->blockSize(table.allocator, replacement);
            if (replacement) {
                table.count = 12;
                table.capacity = bytes;
                table.entries = replacement;
            }
        }
        // A failed resize follows the same writes through the preceding data word.
        for (std::int32_t i = 0; i < 12; ++i) table.entries[i] = 0;
        std::int32_t deviceIndex = 0;
        if (positiveDeviceCount(allowed->GetReal("num", 0.0f))) do {
            deviceIndex = wrapAdd(deviceIndex, 1);
            const char* name;
            {
                GameLuaString key("");
                if (key.value.characters && key.value.count > 0)
                    lrc_score_host::formatString(&key.value, 8, "_%d", &deviceIndex);
                name = allowed->GetStr(key.CStr(), nullptr);
            } // native releases the key before the comparisons
            bool found = false;
            for (std::int32_t i = 1; i < 12; ++i) {
                if (_stricmp(deviceNames[i], name) == 0) {
                    table.entries[i] = 1;
                    found = true;
                }
            }
            if (!found) {
                auto& diagnostics = GameTrackCatalogServices::Required().foundation.Diagnostics();
                diagnostics.SetContext("../..\\LRC/prog/game\\TrackInfo.cpp", 172);
                diagnostics.FatalWithShutdown("Unknown race mode adrenalin device '%s'", name);
            }
        } while (moreDevices(deviceIndex, allowed->GetReal("num", 0.0f)));
    }
    lrc_score_host::assignString(&race.modifierName,
        definition.GetStr("trickName", track_storage::Text(race.modifierName)));
    race.directionBypass = definition.GetBool("noWrongWay", race.directionBypass);
    lrc_score_host::assignString(&race.uiCodeName,
        definition.GetStr("uiCodeName", track_storage::Text(race.uiCodeName)));
}

void SaveNativeRaceSettings(const NativeScoreRace& race, foundation::DataBlock& block) {
    block.SetReal("laps", integerFloat(race.laps));
    block.SetReal("timelimit", race.timeLimit);
    block.SetReal("fraglimit", integerFloat(race.fragLimit));
    if (race.mode != 2) return;
    block.SetReal("speedlimit", race.speedLimit);
    block.SetReal("speedlimitdelta", race.speedLimitDelta);
    block.SetReal("speedlimit_inc_time", race.speedLimitIncreaseTime);
    block.SetReal("speedlimit_num_tries", integerFloat(race.speedLimitTries));
    block.SetReal("fallspeedtime", race.fallSpeedTime);
}
}
