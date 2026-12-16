#include "radiostation.h"
#include "integration/GameCarPlayerLuaNotifications.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameStartupSettings.h"
#include "game/GamePlayerActors.h"
#include "game/GamePlayerCar.h"
#include "game/GameTrackStorage.h"
#include "game/ScoreNativeString.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdlib>
#include <cstring>

namespace lrc::game {
namespace {
constexpr char radioSource[] = "../..\\LRC/prog\\radiostation.cpp"; //009bdd24
constexpr char verifyFormat[] = "verify failed in %s:%i,%s() :\n\"%s\"\n";
void verifyRadio(std::int32_t result, std::int32_t line, const char* operation, const char* expression) {
    if (!result) return;
    auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
    diagnostics.SetContext(radioSource, line);
    // The native diagnostic may resume: subsequent FMOD calls still execute.
    diagnostics.FatalWithShutdown(verifyFormat, radioSource, line, operation, expression);
}
std::int32_t radioRandom15(GameRadioState& state) {
    state.randomSeed = state.randomSeed * 0x41c64e6du + 0x3039u;
    return static_cast<std::int32_t>((state.randomSeed >> 16) & 0x7fff);
}
const float radioUnsignedLengthAdjustment[]{0.0f, 4294967296.0f}; //008f95d8/dc
const float radioRandomUnit = 1.0f / 32768.0f; //008f95ec,38000000
const float radioRandomFraction = 0.8f; //008f95f0,3f4ccccd
std::uint32_t randomRadioPosition(std::uint32_t radioLength, std::int32_t random) {
    std::uint16_t previousControl, truncatedControl;
    std::int64_t position;
    __asm {
        mov edx, radioLength
        shr edx, 31
        fild random
        fmul dword ptr [radioRandomUnit]
        fild radioLength
        fadd dword ptr [radioUnsignedLengthAdjustment + edx * 4]
        fmul dword ptr [radioRandomFraction]
        fmulp st(1), st(0)
        fnstcw previousControl
        movzx eax, previousControl
        or eax, 0c00h
        mov truncatedControl, ax
        fldcw truncatedControl
        fistp qword ptr [position]
        fldcw previousControl
    }
    return static_cast<std::uint32_t>(position);
}
void initializeStation(NativeRadioStation& station) {
    track_storage::Initialize(station.name, true);
    try { station.tracks.initialize(GameFoundationBridge::Required().RequiredScoreAllocator()); }
    catch (...) { track_storage::Release(station.name); throw; }
    station.ordered = 0;
    //showPopups and the two padding bytes are left untouched by the constructor.
}
void releaseStation(NativeRadioStation& station) {
    try {
        for (std::int32_t i = 0; i < station.tracks.count; ++i)
            track_storage::Release(station.tracks.entries[i]);
        if (station.tracks.entries)
            station.tracks.allocator->methods->release(station.tracks.allocator, station.tracks.entries);
    } catch (...) { track_storage::Release(station.name); throw; }
    track_storage::Release(station.name);
}
void resizeStations(ScoreNativeTable<NativeRadioStation>& stations, std::int32_t desired) {
    if (stations.capacity < desired) {
        auto* allocator = stations.allocator;
        const auto bytes = static_cast<std::uint32_t>(desired) * 0x24u;
        auto* replacement = static_cast<NativeRadioStation*>(
            allocator->methods->reallocate(allocator, stations.entries, bytes));
        const auto capacity = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) return;
        stations.capacity = capacity / 0x24;
        stations.entries = replacement;
    }
    if (stations.count < desired) {
        for (auto i = stations.count; i < desired; ++i) {
            auto* station = stations.entries + i;
            if (station) initializeStation(*station);
        }
    } else {
        for (auto i = desired; i < stations.count; ++i) releaseStation(stations.entries[i]);
    }
    stations.count = desired;
}
struct LocalRadioFiles {
    NativeRadioFileList value;
    explicit LocalRadioFiles(NativeScoreAllocator* nodes) { InitializeGameRadioFileList(value, nodes); }
    ~LocalRadioFiles() noexcept(false) { ReleaseGameRadioFileList(value); }
    NativeRadioFileNode* Next() noexcept {
        if (value.current == value.last) {
            value.current = value.Sentinel();
            return nullptr;
        }
        value.current = value.current->next;
        return value.current;
    }
};
struct LocalRadioAnsi {
    NativeScoreString value;
    explicit LocalRadioAnsi(const char* input) { ConvertGameRadioTagToAnsi(&value, input); }
    ~LocalRadioAnsi() noexcept(false) { track_storage::Release(value); }
};
}
void InitializeGameRadio() {
    auto& state = GameRadioProfileServices::Required().state;
    state.word270 = 0;
    state.word274 = 1;
    auto* allocator = GameFoundationBridge::Required().RequiredScoreAllocator();
    state.stations.initialize(allocator);
    std::atexit(ReleaseGameRadioStationTableAtExit);
}
void __fastcall ReleaseGameRadioStationTable(ScoreNativeTable<NativeRadioStation>& stations) {
    for (std::int32_t i = 0; i < stations.count; ++i) releaseStation(stations.entries[i]);
    if (stations.entries) stations.allocator->methods->release(stations.allocator, stations.entries);
    //00412fc0/004130f0 leave the table words, playback and selected indices unchanged.
}
void ReleaseGameRadioStationTableAtExit() {
    ReleaseGameRadioStationTable(GameRadioProfileServices::Required().state.stations);
}
void __fastcall PlayCurrentGameRadioSong(std::uint8_t randomPosition) {
    StopRadioPlayback();
    auto& owner = GameRadioProfileServices::Required();
    auto& state = owner.state;
    auto* station = state.stations.entries + state.favoriteStation;
    const auto* path = track_storage::Text(station->tracks.entries[state.currentSong]);
    if (owner.audio.createSound(state.audioSystem, path, state.soundCreationMode | 0x88,
        nullptr, &state.sound) != 0) state.sound = nullptr;
    if (!state.sound) return;
    constexpr char operation[] = "radio::play_cur_song";
    NativePreferenceChannel* channel;
    verifyRadio(owner.audio.playSound(state.audioSystem, -1, state.sound, true, &channel), 0xc6, operation,
        "fmod_sys->playSound(FMOD_CHANNEL_FREE, playing_song, true, &chn) == FMOD_OK");
    verifyRadio(owner.audio.setChannelPriority(channel, 10), 0xcb, operation,
        "chn->setPriority(10) == FMOD_OK");
    verifyRadio(owner.audio.setChannelLoopCount(channel, 0), 0xcc, operation,
        "chn->setLoopCount(0) == FMOD_OK");
    const auto volume = GamePreferenceGain(NativeUserOptions()->musicDecibels);
    verifyRadio(owner.audio.preferences.setChannelVolume(channel, volume), 0xcd, operation,
        "chn->setVolume(SoundBuffer::dbToLinear(get_user_prefs()->musicVol)) == FMOD_OK");
    if (randomPosition) {
        std::uint32_t length;
        verifyRadio(owner.audio.getSoundLength(state.sound, &length, 2), 0xd1, operation,
            "playing_song->getLength(&len, FMOD_TIMEUNIT_PCM) == FMOD_OK");
        const auto random = radioRandom15(state);
        verifyRadio(owner.audio.setChannelPosition(channel, randomRadioPosition(length, random), 2),
            0xd2, operation, "chn->setPosition(float(len)*0.8f*gfrnd(), FMOD_TIMEUNIT_PCM) == FMOD_OK");
    }
    verifyRadio(owner.audio.setChannelPaused(channel, false), 0xd6, operation,
        "chn->setPaused(false) == FMOD_OK");
    state.channel = channel;
    if (station->showPopups)
        ShowGameRadioSongPopup(state.sound, track_storage::Text(station->tracks.entries[state.currentSong]));
}
void UpdateGameRadio() {
    auto& owner = GameRadioProfileServices::Required();
    auto& state = owner.state;
    if (!state.initialized || !state.stations.count || !state.audioSystem) return;
    if (state.sound) {
        bool playing;
        if (owner.audio.isChannelPlaying(state.channel, &playing) == 0 && playing) return;
    }
    if (!state.enabled) return;
    auto& station = state.stations.entries[state.favoriteStation];
    if (station.ordered) {
        const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(state.currentSong) + 1u);
        state.currentSong = next >= station.tracks.count ? 0 : next;
    } else if (station.tracks.count == 1) state.currentSong = 0;
    else {
        const auto count = static_cast<std::int32_t>(static_cast<std::uint32_t>(station.tracks.count) - 1u);
        auto next = radioRandom15(state) % count;
        if (next >= state.currentSong) ++next;
        state.currentSong = next;
    }
    PlayCurrentGameRadioSong(0);
}
void StartRandomGameRadioSong() {
    auto& state = GameRadioProfileServices::Required().state;
    if (!state.stations.count) return;
    const auto count = state.stations.entries[state.favoriteStation].tracks.count;
    state.currentSong = radioRandom15(state) % count;
    PlayCurrentGameRadioSong(1);
}
void __fastcall GameRadioAction(std::int32_t action) {
    auto& state = GameRadioProfileServices::Required().state;
    const auto count = state.stations.count;
    if (!count) return;
    if (action == 3) StopRadioPlayback();
    else if (action == 2) { StopRadioPlayback(); StartRandomGameRadioSong(); }
    else if (action == 0 && count > 1) {
        state.favoriteStation = static_cast<std::int32_t>(static_cast<std::uint32_t>(state.favoriteStation) + 1u);
        if (state.favoriteStation >= state.stations.count) state.favoriteStation = 0;
        if (state.sound) GameRadioAction(2);
    } else if (action == 1 && count > 1) {
        state.favoriteStation = static_cast<std::int32_t>(static_cast<std::uint32_t>(state.favoriteStation) - 1u);
        if (state.favoriteStation < 0) state.favoriteStation = state.stations.count - 1;
        if (state.sound) GameRadioAction(2);
    }
    if (count > 1 && (action == 0 || action == 1)) {
        constexpr char label[] = "\xd0\xe0\xe4\xe8\xee\xf1\xf2\xe0\xed\xf6\xe8\xff"; //CP1251,009be060
        const char* lines[]{label, track_storage::Text(state.stations.entries[state.favoriteStation].name)};
        ShowGameMenuPopup(2, 2, lines); //native ECX=2,EDX=2
    }
}
NativeScoreString* __fastcall ConvertGameRadioTagToAnsi(NativeScoreString* output, const char* input) {
    //00412c58 has adjacent256-wide/256-byte arrays. Its first API call passes
    //0x200 characters despite the256-wide destination; retain this native limit.
    struct ConversionStorage { wchar_t wide[256]; char ansi[256]; } text;
    ::MultiByteToWideChar(65001, 0, input, -1, text.wide, 0x200);
    ::WideCharToMultiByte(0, 0, text.wide, -1, text.ansi, 0x100, nullptr, nullptr);
    track_storage::Initialize(*output, false); //direct009b6a34, no required getter
    try { lrc_score_host::assignString(output, text.ansi); }
    catch (...) { track_storage::Release(*output); throw; }
    return output;
}
void __fastcall ShowGameRadioSongPopup(NativeAudioSound* sound, const char* path) {
    if (!sound) return;
    ScoreLocalString title;
    ScoreLocalString artist;
    auto& audio = GameRadioProfileServices::Required().audio;
    std::int32_t count, updated;
    constexpr char operation[] = "radio::show_popup";
    verifyRadio(audio.getSoundTagCount(sound, &count, &updated), 0x9b, operation,
        "song->getNumTags(&numTags, &numTagsUpdated) == FMOD_OK");
    for (std::int32_t i = 0; i < count; ++i) {
        NativeAudioTag tag;
        verifyRadio(audio.getSoundTag(sound, nullptr, i, &tag), 0x9f, operation,
            "song->getTag(NULL, i, &tag) == FMOD_OK");
        if (_stricmp(tag.name, "title") == 0) title.assign(static_cast<const char*>(tag.data));
        else if (_stricmp(tag.name, "artist") == 0) artist.assign(static_cast<const char*>(tag.data));
    }
    { LocalRadioAnsi converted(title.text()); title.assign(track_storage::Text(converted.value)); }
    { LocalRadioAnsi converted(artist.text()); artist.assign(track_storage::Text(converted.value)); }
    if (title.value.count <= 1 && artist.value.count <= 1) {
        const char* lines[]{"Untitled", path};
        ShowGameMenuPopup(2, 2, lines);
    } else {
        const char* lines[]{artist.text(), title.text()};
        ShowGameMenuPopup(2, 2, lines);
    }
}
void __fastcall StartGameRadio(std::uint8_t suppress) {
    auto& state = GameRadioProfileServices::Required().state;
    if (suppress || !state.musicEnabled) return;
    if (!state.initialized) {
        foundation::IniReader settings;
        GameIniFiles files(GameFoundationBridge::Required().Files());
        LoadSettingsSection(settings, files, "sound");
        state.musicEnabled = settings.GetInt("music_enable", 1) != 0;
        if (!state.musicEnabled) return;
        state.initialized = 1;
        foundation::DataBlock block;
        LoadGameDataBlockFile(block, "music/music.blk");
        auto& empty = GamePlayerCarServices::Required().EmptyBlock(); //same009a10e8, reset before lookup
        const auto* definitions = block.GetBlockByName("radiostations");
        if (!definitions) definitions = &empty;
        resizeStations(state.stations, definitions->BlockCount());
        for (std::int32_t i = 0; i < definitions->BlockCount(); ++i) {
            const auto* definition = definitions->GetBlock(i);
            auto& station = state.stations.entries[i];
            lrc_score_host::assignString(&station.name, definition->GetStr("name", "<unknown>"));
            station.ordered = definition->GetBool("ordered", 1);
            station.showPopups = definition->GetBool("show_popups", 0);
            LocalRadioFiles tracks(GameFoundationBridge::Required().RequiredScoreAllocator());
            ScanGameRadioFolder(definition->GetStr("folder_name", "."), ".ogg", 1, &tracks.value);
            for (auto* node = tracks.Next(); node; node = tracks.Next())
                track_storage::AppendCopy(station.tracks, node->value);
        }
        for (auto i = state.stations.count - 1; i >= 0; --i) {
            if (state.stations.entries[i].tracks.count) continue;
            releaseStation(state.stations.entries[i]);
            const auto tail = state.stations.count - i - 1;
            if (tail > 0) std::memcpy(state.stations.entries + i, state.stations.entries + i + 1, tail * 0x24);
            --state.stations.count;
        }
    } //native BLK and INI owners release before the first random song starts
    StartRandomGameRadioSong();
    state.enabled = 1;
}
}
