#include "TrackInfo.h"
#include "GameTrackStorage.h"
#include "GamePlayerCar.h"
#include "integration/GameLuaStrings.h"
#include "recovery/foundation_filenames.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameTrackCatalogServices* activeServices = nullptr;

void clearTracks(NativeScoreRaceRegistry& registry) {
    for (std::int32_t i = 0; i < registry.groups.count; ++i) {
        auto* track = registry.groups.entries[i];
        if (track) DestroyNativeTrack(*track, 1);
    }
    registry.groups.release();
}
void appendNormalMode(NativeScoreRaceRegistry& registry) {
    GameLuaString normal(NativeRaceModeName(0));
    track_storage::AppendCopy(registry.field04, normal.value);
}
std::int32_t increment(std::int32_t value) noexcept {
    const auto bits = static_cast<std::uint32_t>(value) + 1u;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}
class StoredTrackName {
public:
    explicit StoredTrackName(const NativeScoreRaceGroup* track) {
        if (track) track_storage::CopyConstruct(value, track->name);
        else {
            GameLuaString empty("");
            track_storage::CopyConstruct(value, empty.value);
        }
    }
    ~StoredTrackName() noexcept(false) { track_storage::Release(value); }
    NativeScoreString value;
};
bool equalConfig(const NativeScoreString& first, const NativeScoreString& second) {
    auto& memory = GameTrackCatalogServices::Required().foundation.StringBackend();
    return foundation::EqualNormalizedFileNames(track_storage::Text(first),
        track_storage::Text(second), memory, {nullptr, foundation::CompareNamesInCLocale});
}
void catalogExit(void* context) {
    auto& services = *static_cast<GameTrackCatalogServices*>(context);
    DestroyNativeTrackCatalog(services.Get());
}
}

GameTrackCatalogServices::GameTrackCatalogServices(GameFoundationBridge& memory,
    GameLocalizationBridge& texts, NativeScoreRaceRegistry& registry,
    std::uint32_t& initializationWord, foundation::LifecycleExitRegistration exits)
    : foundation(memory), localization(texts), registry_(registry),
      initializationWord_(initializationWord), exits_(exits) {}
GameTrackCatalogServices::~GameTrackCatalogServices() { Deactivate(); }
void GameTrackCatalogServices::Activate() {
    if (activeServices && activeServices != this)
        throw std::logic_error("Track catalog services already active");
    if (!exits_.add) throw std::logic_error("Track catalog exit registration is required");
    activeServices = this;
}
void GameTrackCatalogServices::Deactivate() noexcept {
    if (activeServices == this) activeServices = nullptr;
}
GameTrackCatalogServices& GameTrackCatalogServices::Required() {
    if (!activeServices) throw std::logic_error("Track catalog owner is not composed");
    return *activeServices;
}
NativeScoreRaceRegistry& GameTrackCatalogServices::Get() {
    if (!(initializationWord_ & 1u)) {
        //00500504 publishes the low-byte guard before construction and does not
        // undo it if a constructor or exit registration throws.
        initializationWord_ |= 1u;
        registry_.field04.initialize(foundation.RequiredScoreAllocator());
        try {
            registry_.field14 = 0;
            registry_.selectedGroupIndex = -1;
            registry_.field1c = 0;
            registry_.groups.initialize(foundation.RequiredScoreAllocator());
            registry_.field00 = -1;
        } catch (...) {
            if (registry_.field04.entries)
                registry_.field04.allocator->methods->release(
                    registry_.field04.allocator, registry_.field04.entries);
            throw;
        }
        exits_.add(exits_.context, catalogExit, this);
    }
    return registry_;
}
NativeScoreRaceRegistry& NativeTrackCatalog() { return GameTrackCatalogServices::Required().Get(); }

void AppendNativeTrack(NativeScoreRaceRegistry& registry, const foundation::DataBlock* root,
    std::int32_t gamePart, const NativeScoreString& name,
    const ScoreNativeTable<const foundation::DataBlock*>& modes) {
    if (!root) return;
    const auto* defaults = root->GetBlockByName("DefRaceMode");
    const auto trackId = root->FindName("Track");
    for (std::int32_t i = 0; i < root->BlockCount(); ++i) {
        const auto* definition = root->GetBlock(i);
        if (root->FindName(definition->BlockName()) != trackId) continue;
        GameLuaString candidate(definition->GetStr("name", ""));
        if (_stricmp(candidate.CStr(), track_storage::Text(name)) != 0) continue;
        if (!definition->GetBool("isDefRaceMode", false)) defaults = nullptr;
        auto* memory = lrc_score_host::temporaryAllocator;
        auto* track = static_cast<NativeScoreRaceGroup*>(memory->methods->allocate(memory, 0x90));
        if (track) {
            try { InitializeNativeTrack(*track, &registry, *definition, defaults, modes, gamePart); }
            catch (...) { lrc_score_host::releaseAnyMemory(track); throw; }
        }
        registry.groups.append(track); // native also appends a null allocation
        return;
    }
}
void LoadNativeTrackCatalog(NativeScoreRaceRegistry& registry, const foundation::DataBlock& root) {
    registry.field1c = -1;
    registry.field00 = -1;
    ScoreNativeTable<const foundation::DataBlock*> modes;
    modes.initialize(lrc_score_host::defaultAllocator);
    try {
        const auto modeId = root.FindName("RaceMode");
        for (std::int32_t i = 0; i < root.BlockCount(); ++i) {
            const auto* block = root.GetBlock(i);
            if (root.FindName(block->BlockName()) == modeId) modes.append(block);
        }
        const auto partId = root.FindName("GamePart");
        const auto trackId = root.FindName("track");
        for (std::int32_t i = 0; i < root.BlockCount(); ++i) {
            const auto* part = root.GetBlock(i);
            if (root.FindName(part->BlockName()) != partId) continue;
            for (std::int32_t parameter = 0; parameter < part->ParamCount(); ++parameter) {
                if (root.FindName(part->ParamName(parameter)) != trackId) continue;
                GameLuaString name(part->GetStr(parameter));
                if (name.value.count > 1) AppendNativeTrack(registry, &root, registry.field1c, name.value, modes);
                if (_stricmp(name.CStr(), "contract") == 0)
                    registry.field00 = registry.groups.count - 1;
            }
            // The first GamePart is passed as -1; the increment follows its parameters.
            registry.field1c = increment(registry.field1c);
        }
    } catch (...) { modes.release(); throw; }
    modes.release();
}
void ReplaceNativeTrackCatalog(NativeScoreRaceRegistry& registry, const foundation::DataBlock& root,
    std::int32_t selectedTrack, std::int32_t selectedRace) {
    track_storage::ClearStrings(registry.field04);
    appendNormalMode(registry);
    clearTracks(registry);
    LoadNativeTrackCatalog(registry, root);
    registry.selectedGroupIndex = selectedTrack >= 0 && selectedTrack < registry.groups.count
        ? selectedTrack : -1;
    auto* track = registry.getGroup(registry.selectedGroupIndex);
    if (track) track->selectedRaceIndex = selectedRace;
}
std::uint32_t ReloadNativeTrackCatalog(NativeScoreRaceRegistry& registry) {
    StoredTrackName previous(registry.getGroup(registry.selectedGroupIndex));
    clearTracks(registry);
    {
        foundation::DataBlock definitions;
        GamePlayerCarServices::Required().LoadBlock(definitions, "resources/game/tracks.blk");
        LoadNativeTrackCatalog(registry, definitions);
        if (previous.value.count > 1) {
            registry.selectedGroupIndex = -1;
            const auto count = registry.groups.count;
            auto** tracks = registry.groups.entries;
            for (std::int32_t i = 0; i < count; ++i) {
                if (std::strcmp(track_storage::Text(tracks[i]->name),
                                track_storage::Text(previous.value)) == 0) {
                    registry.selectedGroupIndex = i;
                    break;
                }
            }
        }
        // An empty preceding name leaves the selected index unchanged.
        track_storage::ClearStrings(registry.field04);
        appendNormalMode(registry);
    }
    return 1;
}
void DestroyNativeTrackCatalog(NativeScoreRaceRegistry& registry) {
    clearTracks(registry);
    if (registry.groups.entries)
        registry.groups.allocator->methods->release(registry.groups.allocator, registry.groups.entries);
    for (std::int32_t i = 0; i < registry.field04.count; ++i)
        track_storage::Release(registry.field04.entries[i]);
    if (registry.field04.entries)
        registry.field04.allocator->methods->release(registry.field04.allocator, registry.field04.entries);
    //004ff678 leaves the String-Tab header intact after its base destructor.
}
std::int32_t NativeTrackIndex(const NativeScoreRaceRegistry& registry,
    const NativeScoreRaceGroup* track) noexcept {
    if (!track) return -1;
    const auto count = registry.groups.count;
    auto** entries = registry.groups.entries;
    for (std::int32_t i = 0; i < count; ++i) if (entries[i] == track) return i;
    return -1;
}
void SelectNativeTrackByConfig(NativeScoreRaceRegistry& registry, const NativeScoreString& path) {
    const auto selected = registry.selectedGroupIndex;
    if (registry.getGroup(selected) && equalConfig(registry.getGroup(selected)->configPath, path)) return;
    registry.selectedGroupIndex = -1;
    for (std::int32_t i = 0; i < registry.groups.count; ++i) {
        if (equalConfig(registry.groups.entries[i]->configPath, path)) {
            registry.selectedGroupIndex = i;
            return;
        }
    }
}
void SelectNativeTrackByName(NativeScoreRaceRegistry& registry, const char* name) {
    const auto selected = registry.selectedGroupIndex;
    if (registry.getGroup(selected) &&
        _stricmp(track_storage::Text(registry.getGroup(selected)->name), name) == 0) return;
    registry.selectedGroupIndex = -1;
    for (std::int32_t i = 0; i < registry.groups.count; ++i) {
        //0050033f is JNZ: this search chooses the first unequal name.
        if (_stricmp(track_storage::Text(registry.groups.entries[i]->name), name) != 0) {
            registry.selectedGroupIndex = i;
            return;
        }
    }
}
NativeScoreRaceGroup* LastOpenedNativeTrack(const NativeScoreRaceRegistry& registry) noexcept {
    for (std::int32_t i = registry.groups.count - 1; i >= 0; --i)
        if (registry.groups.entries[i]->opened) return registry.groups.entries[i];
    return nullptr;
}
bool FindNativeDrivingTest(NativeScoreRaceGroup*& track, NativeScoreRace*& race) {
    for (std::int32_t i = 0; i < NativeTrackCatalog().groups.count; ++i) {
        auto* candidate = NativeTrackCatalog().getGroup(i);
        if (candidate->races.count != 0) {
            auto* mode = candidate->getRace(0);
            if (mode && mode->mode == 9) { track = candidate; race = mode; return true; }
        }
    }
    return false;
}
void SelectNativePreviewTrack(NativeScoreRaceRegistry& registry, NativeScoreRaceGroup* track) noexcept {
    registry.field14 = NativeTrackIndex(registry, track);
}
}
