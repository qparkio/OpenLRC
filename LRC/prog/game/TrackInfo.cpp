#include "TrackInfo.h"
#include "GameTrackStorage.h"
#include "ScoreNativeString.h"
#include "integration/GameLuaStrings.h"
#include <cstring>

namespace lrc::game {
namespace {
const char* const raceModeNames[] = {
    "normal", "deathmatch", "maxspeed", "maxtricks", "maxrating",
    "survival", "single_trick", "checkpoints", "drag", "drive_test", "free_ride"
};
void assign(NativeScoreString& target, const char* value) {
    lrc_score_host::assignString(&target, value);
}
}
const char* NativeRaceModeName(std::int32_t index) noexcept {
    return index >= 0 && index < 11 ? raceModeNames[index] : "";
}
std::int32_t DecodeNativeRaceMode(const char* name) noexcept {
    if (!name || !*name) return -1;
    for (std::int32_t i = 0; i < 11; ++i)
        if (_stricmp(name, raceModeNames[i]) == 0) return i;
    return -1;
}
NativeScoreRaceGroup* InitializeNativeTrack(NativeScoreRaceGroup& track,
    NativeScoreRaceRegistry* registry, const foundation::DataBlock& definition,
    const foundation::DataBlock* defaults,
    const ScoreNativeTable<const foundation::DataBlock*>& modeDefinitions,
    std::int32_t part) {
    track.races.initialize(lrc_score_host::scoreAllocator);
    NativeScoreString* strings[] = {
        &track.name, &track.title, &track.description, &track.configPath,
        &track.bigIcon, &track.smallIcon
    };
    std::int32_t initializedStrings = 0;
    try {
    ++initializedStrings;
    track_storage::Initialize(track.name, true);
    track.opened = 0;
    track.registry = registry;
    ++initializedStrings;
    track_storage::Initialize(track.title, true);
    ++initializedStrings;
    track_storage::Initialize(track.description, true);
    ++initializedStrings;
    track_storage::Initialize(track.configPath, true);
    ++initializedStrings;
    track_storage::Initialize(track.bigIcon, true);
    ++initializedStrings;
    track_storage::Initialize(track.smallIcon, true);
    track.length = 0;
    track.openCost = 0;
    track.gamePart = part;
    track.enemies = 0;
    track.selectedRaceIndex = -1;
    assign(track.name, definition.GetStr("name", ""));
    assign(track.configPath, definition.GetStr("cfg", ""));
    assign(track.smallIcon, definition.GetStr("small_icon", ""));
    assign(track.bigIcon, definition.GetStr("big_icon", ""));
    track.length = definition.GetReal("length", 0);
    track.openCost = definition.GetInt("openCost", 0);
    track.opened = definition.GetBool("isOpened", track.opened);
    track.enemies = definition.GetInt("enemies", track.enemies);
    track.directionBypass = definition.GetBool("noWrongWay", false);
    track.needHeadlights = definition.GetBool("needHeadlights", false);
    if (track.configPath.count <= 1) {
        auto& diagnostics = GameTrackCatalogServices::Required().foundation.Diagnostics();
        diagnostics.SetContext("../..\\LRC/prog/game\\TrackInfo.cpp", 305);
        diagnostics.FatalWithShutdown("'cfgFilename.length() == 0' - incorrect 'tracks.track_blk'?");
    }
    {
        ScoreLocalString key;
        const std::int32_t argument[] = {
            static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(track_storage::Text(track.name)))
        };
        key.format(32, "/adrenalin/tracks/%s/name", argument);
        assign(track.title, GameTrackCatalogServices::Required().localization.Lookup(key.text()));
        key.format(32, "/adrenalin/tracks/%s/desc", argument);
        assign(track.description, GameTrackCatalogServices::Required().localization.Lookup(key.text()));
        auto* defaultMemory = GameTrackCatalogServices::Required().foundation.RequiredDefaultAllocator();
        ScoreNativeTable<NativeScoreString> used;
        used.initialize(defaultMemory);
        try {
            if (defaults) LoadNativeTrackModes(track, *defaults, used, modeDefinitions);
            LoadNativeTrackModes(track, definition, used, modeDefinitions);
        } catch (...) {
            track_storage::ClearStrings(used);
            throw;
        }
        track_storage::ClearStrings(used);
    }
    } catch (...) {
        while (initializedStrings > 0) track_storage::Release(*strings[--initializedStrings]);
        // Constructor unwinding destroys the pointer Tab itself, not its pointed
        // RaceMode objects: the TrackInfo destructor has not been entered.
        if (track.races.entries)
            track.races.allocator->methods->release(track.races.allocator, track.races.entries);
        throw;
    }
    return &track;
}
void DestroyNativeRace(NativeScoreRace& race, std::uint32_t flags) {
    //004fce48 releases without resetting member headers.
    if (race.allowedDevices.entries)
        race.allowedDevices.allocator->methods->release(
            race.allowedDevices.allocator, race.allowedDevices.entries);
    track_storage::Release(race.condition);
    track_storage::Release(race.description);
    track_storage::Release(race.title);
    track_storage::Release(race.uiCodeName);
    track_storage::Release(race.modifierName);
    if (flags & 1) lrc_score_host::releaseAnyMemory(&race);
}
void DestroyNativeTrack(NativeScoreRaceGroup& track, std::uint32_t flags) {
    for (std::int32_t i = 0; i < track.races.count; ++i)
        if (track.races.entries[i]) DestroyNativeRace(*track.races.entries[i], 1);
    track.races.release();
    track_storage::Release(track.smallIcon);
    track_storage::Release(track.bigIcon);
    track_storage::Release(track.configPath);
    track_storage::Release(track.description);
    track_storage::Release(track.title);
    track_storage::Release(track.name);
    //004ff254's base Tab destructor re-reads the now-cleared data word.
    if (track.races.entries)
        track.races.allocator->methods->release(track.races.allocator, track.races.entries);
    if (flags & 1) lrc_score_host::releaseAnyMemory(&track);
}
bool AllNativeTrackRacesOpened(const NativeScoreRaceGroup& track) noexcept {
    const auto count = track.races.count;
    auto** entries = track.races.entries;
    for (std::int32_t i = 0; i < count; ++i)
        if (!entries[i]->opened) return false;
    return true;
}
void LoadNativeTrackModes(NativeScoreRaceGroup& track, const foundation::DataBlock& source,
    ScoreNativeTable<NativeScoreString>& used,
    const ScoreNativeTable<const foundation::DataBlock*>& definitions) {
    const auto nameId = source.FindName("RaceMode");
    for (std::int32_t i = 0; i < source.BlockCount(); ++i) {
        const auto* mode = source.GetBlock(i);
        if (source.FindName(mode->BlockName()) != nameId) continue;
        const auto* reference = mode->GetStr("ref", nullptr);
        std::int32_t alreadyUsed = 0;
        const auto usedCount = used.count;
        for (; alreadyUsed < usedCount; ++alreadyUsed)
            if (std::strcmp(track_storage::Text(used.entries[alreadyUsed]), reference) == 0) break;
        if (alreadyUsed != usedCount) continue;
        {
            GameLuaString copy(reference); // native local: capture current strings, no fallback
            track_storage::AppendCopy(used, copy.value);
        }
        std::int32_t descriptor = 0;
        for (; descriptor < definitions.count; ++descriptor) {
            const auto* name = definitions.entries[descriptor]->GetStr("name", nullptr);
            if (_stricmp(name, reference) == 0) break;
        }
        if (descriptor == definitions.count) {
            auto& diagnostics = GameTrackCatalogServices::Required().foundation.Diagnostics();
            diagnostics.SetContext("../..\\LRC/prog/game\\TrackInfo.cpp", 410);
            diagnostics.FatalWithShutdown("cannot find race mode description #%d '%s' in track '%s'",
                track.races.count, reference, track_storage::Text(track.title));
            // Native returns through the end of this loop after a returning diagnostic.
            continue;
        }
        auto* memory = lrc_score_host::temporaryAllocator;
        auto* race = static_cast<NativeScoreRace*>(memory->methods->allocate(memory, 0xb8));
        if (race) {
            try { InitializeNativeRace(*race, &track, *definitions.entries[descriptor]); }
            catch (...) { lrc_score_host::releaseAnyMemory(race); throw; }
        }
        // The original does not tolerate a null allocation here.
        assign(race->condition, mode->GetStr("condition", nullptr));
        track.races.append(race);
    }
}
}
