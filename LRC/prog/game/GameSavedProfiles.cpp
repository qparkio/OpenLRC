#include "GameSavedProfiles.h"
#include "integration/GameGarageTransactions.h"
#include "GameTrackStorage.h"
#include "GamePlayerCar.h"
#include "PlayerTab.h"
#include "GamePlayer.h"
#include "GamePlayerActors.h"
#include "UserPrefs.h"
#include "integration/GameDataBlockFiles.h"
#include "integration/GameIniFiles.h"
#include "integration/GameLuaStrings.h"
#include "integration/GameInputShortcuts.h"
#include "recovery/foundation_filenames.h"
#include <cstdio>
#include <cstring>
#include <direct.h>
#include <stdexcept>

namespace lrc::game {
namespace {
GameSavedProfileServices* activeServices = nullptr;
struct LocalCopy {
    NativeScoreString value;
    explicit LocalCopy(const NativeScoreString& source) { track_storage::CopyConstruct(value, source); }
    LocalCopy(const NativeScoreString& left, const NativeScoreString& right) {
        track_storage::ConcatConstruct(value, left, right);
    }
    ~LocalCopy() noexcept(false) { track_storage::Release(value); }
    const char* Text() const noexcept { return track_storage::Text(value); }
};
void ownerExit(void* context) {
    static_cast<GameSavedProfileServices*>(context)->Get().Destroy();
}
void sessionExit(void* context) {
    track_storage::Release(static_cast<GameSavedProfileServices*>(context)->Session().last);
}
bool equalPaths(const NativeScoreString& first, const NativeScoreString& second) {
    return foundation::EqualNormalizedFileNames(track_storage::Text(first), track_storage::Text(second),
        GameFoundationBridge::Required().StringBackend(), {nullptr, foundation::CompareNamesInCLocale});
}
void discardedGarageProfileCall(foundation::DataBlock&) {} //00453994: RET
}

GameSavedProfileServices::GameSavedProfileServices(GameFoundationBridge& memory,
    NativeSavedProfiles& owner, std::uint32_t& ownerGuard, NativeSavedProfileSession& session,
    std::uint32_t& sessionGuard, std::int32_t& argc, const char**& argv,
    foundation::LifecycleExitRegistration exits) noexcept
    : foundation(memory), argumentCount(argc), arguments(argv), owner_(owner), ownerGuard_(ownerGuard),
      session_(session), sessionGuard_(sessionGuard), exits_(exits) {}
GameSavedProfileServices::~GameSavedProfileServices() { Deactivate(); }
void GameSavedProfileServices::Activate() {
    if (activeServices && activeServices != this) throw std::logic_error("Saved profile services already active");
    if (!exits_.add) throw std::logic_error("Saved profile exit registration is required");
    activeServices = this;
}
void GameSavedProfileServices::Deactivate() noexcept { if (activeServices == this) activeServices = nullptr; }
GameSavedProfileServices& GameSavedProfileServices::Required() {
    if (!activeServices) throw std::logic_error("Saved profile owner is not composed");
    return *activeServices;
}
NativeSavedProfiles& GameSavedProfileServices::Get() {
    if (!(ownerGuard_ & 1u)) {
        ownerGuard_ |= 1u;
        owner_.Initialize();
        exits_.add(exits_.context, ownerExit, this);
    }
    return owner_;
}
NativeSavedProfileSession& GameSavedProfileServices::Session() {
    if (!(sessionGuard_ & 1u)) {
        sessionGuard_ |= 1u;
        track_storage::Initialize(session_.last, true);
        try {
            GameIniFiles files(foundation.Files());
            foundation::IniReader reader;
            reader.LoadFile("resources/game.ini", files);
            reader.SelectSection("profile");
            lrc_score_host::assignString(&session_.last, reader.GetString("last", ""));
            reader.SelectSection("debug");
            session_.logConnect = reader.GetBool("logConnect", false);
        } catch (...) { track_storage::Release(session_.last); throw; }
        exits_.add(exits_.context, sessionExit, this);
    }
    return session_;
}
NativeSavedProfiles& NativeSavedProfileOwner() { return GameSavedProfileServices::Required().Get(); }
NativeSavedProfileSession& NativeSavedSession() { return GameSavedProfileServices::Required().Session(); }

void NativeSavedProfileRecord::Initialize(const char* path) {
    block = nullptr;
    unsigned strings = 0;
    try {
        track_storage::Initialize(filename, false); strings = 1;
        if (path) lrc_score_host::assignString(&filename, path);
        track_storage::Initialize(name, false); strings = 2;
        lrc_score_host::assignString(&name, "");
        isNew = 0;
        block = CreateProfileBlock(lrc_score_host::scoreAllocator);
        loaded = 0;
    } catch (...) {
        if (strings >= 2) track_storage::Release(name);
        if (strings >= 1) track_storage::Release(filename);
        throw;
    }
}
void NativeSavedProfileRecord::Destroy(std::uint32_t flags) {
    if (block) { DestroyProfileBlock(block); block = nullptr; }
    track_storage::Release(name);
    track_storage::Release(filename);
    if (flags & 1u) GameFoundationBridge::Required().ReleaseAnyMemory(this);
}
bool NativeSavedProfileRecord::Load() {
    if (!GameFileExtension(track_storage::Text(filename))) return false;
    if (!LoadGameDataBlockFile(ProfileObject(*block), track_storage::Text(filename))) return false;
    if (const auto* settings = ProfileObject(*block).GetBlockByName("Settings")) {
        lrc_score_host::assignString(&name, settings->GetStr("name", track_storage::Text(name)));
        isNew = settings->GetBool("isNew", isNew);
        settings->GetInt("version", 0); //native deliberately discards it.
    }
    loaded = 1;
    return true;
}
bool NativeSavedProfileRecord::Save() {
    if (GarageProfileWritePause::Active()) return false;
    auto& settings = ProfileObject(*block).GetOrAddBlock("Settings");
    settings.SetStr("name", track_storage::Text(name));
    settings.SetBool("isNew", isNew);
    settings.SetInt("version", 2);
    const auto* extension = GameFileExtension(track_storage::Text(filename));
    if (!extension) return false;
    if (!_stricmp(extension, ".bin"))
        return SaveGameDataBlockBinary(ProfileObject(*block), track_storage::Text(filename));
    return SaveGameDataBlockText(ProfileObject(*block), track_storage::Text(filename));
}
void NativeSavedProfileRecord::Reset() {
    if (!loaded) return;
    if (block) { DestroyProfileBlock(block); block = nullptr; }
    block = CreateProfileBlock(lrc_score_host::scoreAllocator);
    loaded = 0;
}
bool NativeSavedProfileRecord::LoadPlayer() {
    if (!lrc_score_players::LoadPlayerTableProfile(block ? &ProfileObject(*block) : nullptr)) return false;
    auto& root = ProfileObject(*block);
    const auto* career = root.GetBlockByName("LadaGame");
    if (!career || isNew) {
        foundation::DataBlock defaults;
        LoadGameDataBlockFile(defaults, "resources/game/ladagame.blk");
        LoadSavedCareer(defaults);
    } else LoadSavedCareer(*career);
    if (const auto* shortcuts = root.GetBlockByName("hotkeys")) LoadGameInputShortcuts(*shortcuts);
    discardedGarageProfileCall(root);
    if (const auto* radio = root.GetBlockByName("radio")) LoadSavedRadio(*radio);
    auto* options = NativeUserOptions();
    auto& emptyPreferences = GamePlayerCarServices::Required().EmptyBlock();
    const auto* preferences = root.GetBlockByName("prefs");
    options->readProfile(preferences ? *preferences : emptyPreferences);
    auto& emptyJoystick = GamePlayerCarServices::Required().EmptyBlock();
    const auto* joystick = root.GetBlockByName("JoystickSettings");
    LoadSavedJoystick(joystick ? *joystick : emptyJoystick);
    return true;
}
bool NativeSavedProfileRecord::SavePlayer() {
    if (GarageProfileWritePause::Active()) return false;
    ClearProfileContents(*block);
    auto& root = ProfileObject(*block);
    if (!lrc_score_players::SavePlayerTableProfile(&root)) return false;
    if (!isNew) SaveSavedCareer(root.GetOrAddBlock("LadaGame"));
    discardedGarageProfileCall(root);
    SaveGameInputShortcuts(root.GetOrAddBlock("hotkeys"));
    foundation::DataBlock radio;
    SaveSavedRadio(radio);
    root.RemoveBlocks("radio");
    AddGameDataBlockCopy(root, radio, "radio");
    auto* options = NativeUserOptions();
    options->writeProfile(root.AddBlock("prefs"));
    SaveSavedJoystick(root.AddBlock("JoystickSettings"));
    return true;
}
void NativeSavedProfileRecord::SetName(const char* text) { lrc_score_host::assignString(&name, text); }
std::uint8_t NativeSavedProfileRecord::IsNew() const noexcept { return isNew; }
void NativeSavedProfileRecord::SetNew(std::uint8_t flag) noexcept { isNew = flag; }

void NativeSavedProfiles::Initialize() {
    records.initialize(GameSavedProfileServices::Required().foundation.RequiredScoreAllocator());
    selected = nullptr;
    track_storage::Initialize(directory, false);
    try { lrc_score_host::assignString(&directory, "resources/saves/"); enabled = 0; }
    catch (...) {
        track_storage::Release(directory);
        if (records.entries) records.allocator->methods->release(records.allocator, records.entries);
        throw;
    }
}
void NativeSavedProfiles::Clear() {
    for (std::int32_t index = 0; index < records.count; ++index)
        if (records.entries[index]) records.entries[index]->Destroy(1);
    records.release();
    selected = nullptr;
}
void NativeSavedProfiles::Destroy() {
    Clear();
    track_storage::Release(directory);
    if (records.entries) records.allocator->methods->release(records.allocator, records.entries);
}
bool NativeSavedProfiles::Reload(const char* path) {
    Clear();
    if (!path || !*path) return false;
    lrc_score_host::assignString(&directory, path);
    const auto length = directory.count > 0 ? directory.count - 1 : 0;
    const auto last = directory.characters[length - 1]; //native uses unchecked storage after failed assignment.
    if (last != '/' && last != '\\') {
        GameLuaString slash("/");
        LocalCopy joined(directory, slash.value);
        lrc_score_host::assignString(&directory, joined.Text());
    }
    LoadExtension(".pfl");
    LoadExtension(".pfl.bin");
    return true;
}
void NativeSavedProfiles::LoadExtension(const char* extension) {
    auto& files = GameSavedProfileServices::Required().foundation.Files();
    foundation::FileSearch search;
    bool found;
    {
        GameLuaString wildcard("*");
        LocalCopy stem(directory, wildcard.value);
        GameLuaString ending(extension);
        LocalCopy pattern(stem.value, ending.value);
        found = files.FindFirst(pattern.Text(), 0, &search);
    }
    if (found) {
        do {
            auto* allocator = lrc_score_host::temporaryAllocator;
            auto* record = static_cast<NativeSavedProfileRecord*>(allocator->methods->allocate(allocator, 0x28));
            if (record) {
                //00501d51 uses [ebp-260] for FileSearch;00501eb6 reads
                //[ebp-16c], i.e. +f4, the name after backendData's size word.
                const auto* filename = reinterpret_cast<const char*>(search.backendData.data() + 4);
                GameLuaString name(filename);
                LocalCopy path(directory, name.value);
                try { record->Initialize(path.Text()); }
                catch (...) { GameFoundationBridge::Required().ReleaseAnyMemory(record); throw; }
            }
            if (!record->Load()) { if (record) record->Destroy(1); }
            else { record->Reset(); records.append(record); }
        } while (files.FindNext(search));
        files.FindClose(search);
    } else {
        LocalCopy copy(directory);
        const auto length = copy.value.count > 0 ? copy.value.count - 1 : 0;
        copy.value.characters[length - 1] = 0;
        //0050214a calls mkdir with the ORIGINAL String, not the truncated copy.
        _mkdir(track_storage::Text(directory));
    }
}
std::int32_t NativeSavedProfiles::Find(const char* text) const {
    if (!text || !*text) return -1;
    for (std::int32_t index = 0; index < records.count; ++index)
        if (!_stricmp(track_storage::Text(records.entries[index]->name), text)) return index;
    return -1;
}
NativeSavedProfileRecord* NativeSavedProfiles::Current() const noexcept { return selected; }
NativeSavedProfileRecord* NativeSavedProfiles::At(std::int32_t index) const noexcept {
    return index >= 0 && index < records.count ? records.entries[index] : nullptr;
}
NativeSavedProfileRecord* NativeSavedProfiles::Create(const char* text, std::uint8_t select) {
    if (auto* existing = At(Find(text))) return existing;
    auto& services = GameSavedProfileServices::Required();
    bool developer = false;
    for (std::int32_t index = 0; index < services.argumentCount; ++index) {
        const auto* argument = services.arguments[index];
        if (*argument == '/' || *argument == '-') ++argument;
        if (!_stricmp(argument, "devmode")) { developer = true; break; }
    }
    NativeScoreString filename;
    track_storage::Initialize(filename, true);
    struct Release { NativeScoreString& value; ~Release() noexcept(false) { track_storage::Release(value); } } release{filename};
    std::int32_t counter = 1;
    for (;;) {
        const std::int32_t arguments[] = {
            static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(track_storage::Text(directory))),
            counter, static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(developer ? "" : ".bin"))};
        lrc_score_host::formatString(&filename, 0x104, "%sp%04d.pfl%s", arguments);
        auto* collision = std::fopen(track_storage::Text(filename), "rb");
        if (!collision) break;
        std::fclose(collision);
        counter = static_cast<std::int32_t>(static_cast<std::uint32_t>(counter) + 1u);
    }
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* record = static_cast<NativeSavedProfileRecord*>(allocator->methods->allocate(allocator, 0x28));
    if (record) {
        try { record->Initialize(track_storage::Text(filename)); }
        catch (...) { GameFoundationBridge::Required().ReleaseAnyMemory(record); throw; }
    }
    record->SetName(text);
    record->SetNew(1);
    const auto index = records.append(record);
    if (select) Select(index);
    return record;
}
bool NativeSavedProfiles::Select(std::int32_t index) {
    auto* candidate = At(index);
    if (candidate && candidate == selected) return true;
    lrc_score_host::assignString(&NativeSavedSession().last, "");
    if (selected) selected->Reset();
    selected = candidate;
    if (candidate && (candidate->IsNew() || candidate->Load())) {
        lrc_score_host::assignString(&NativeSavedSession().last, track_storage::Text(selected->filename));
        return true;
    }
    //0050286e destroys a failed selection but leaves its table entry intact.
    if (selected) { selected->Destroy(1); selected = nullptr; }
    return false;
}
bool NativeSavedProfiles::Save(std::uint8_t networkOnly) {
    if (GarageProfileWritePause::Active()) return false;
    if (!SavedProfileNetworkActive()) {
        if (!selected || !selected->SavePlayer()) return false;
        return selected->Save();
    }
    if (!networkOnly) SaveNetworkProfilePlayer(lrc_score_players::getLocalPlayer());
    SaveMultiplayerGarageCars();
    foundation::DataBlock preferences;
    SaveGameInputShortcuts(preferences.GetOrAddBlock("shorcuts")); //native spelling.
    NativeUserOptions()->writeProfile(preferences.GetOrAddBlock("prefs"));
    SaveGameDataBlockBinary(preferences, "resources/Saves/mp_prefs.blk.bin");
    return true;
}
bool NativeSavedProfiles::Remove(std::int32_t index) {
    auto* record = At(index);
    if (!record) return false;
    if (record == selected) selected = nullptr;
    if (equalPaths(record->filename, NativeSavedSession().last))
        lrc_score_host::assignString(&NativeSavedSession().last, "");
    GameSavedProfileServices::Required().foundation.Files().RemoveFile(track_storage::Text(record->filename), 0x10);
    std::int32_t at = -1;
    for (std::int32_t item = 0; item < records.count; ++item)
        if (records.entries[item] == record) { at = item; break; }
    if (at >= 0 && at < records.count) {
        if (records.entries[at]) records.entries[at]->Destroy(1);
        //The native memcpy boundary is invoked only for a nonempty tail.
        const auto tail = records.count - at - 1;
        if (tail > 0) std::memcpy(records.entries + at, records.entries + at + 1, tail * 4);
        --records.count;
    }
    return true;
}
void NativeSavedProfiles::SetEnabled(std::uint8_t flag) noexcept {
    enabled = flag;
    if (flag && selected) selected->isNew = 0;
}
std::int32_t NativeSavedProfiles::SelectedIndex() const noexcept {
    if (!selected) return -1;
    for (std::int32_t index = 0; index < records.count; ++index)
        if (selected == records.entries[index]) return index;
    return -1;
}
void SaveMultiplayerGarageCars() {
    auto* player = lrc_score_players::getLocalPlayer();
    if (!player) return;
    foundation::DataBlock root;
    LoadGameDataBlockFile(root, "resources/saves/multiplayer.blk.bin");
    const auto* name = track_storage::Text(player->name);
    foundation::DataBlock* presets = nullptr;
    for (std::int32_t index = 0; index < root.BlockCount(); ++index) {
        auto* child = root.GetBlock(index);
        const auto* saved = child->GetStr("player", nullptr);
        if (saved && !_stricmp(saved, name)) { presets = child; break; }
    }
    if (!presets) presets = &root.AddBlock("playerCarPresets");
    ClearProfileContents(*ProfileHandle(*presets));
    presets->SetStr("player", name);
    for (std::int32_t index = 0; index < player->carCount; ++index)
        SaveCarConfiguration(player->cars[index], &presets->AddBlock("Car"));
    SaveGameDataBlockBinary(root, "resources/saves/multiplayer.blk.bin");
}
}
