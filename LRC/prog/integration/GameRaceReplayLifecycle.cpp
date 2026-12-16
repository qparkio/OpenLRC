#include "GameRaceReplayLifecycle.h"

#include "game/GamePlayerCar.h"
#include "game/GameCarPlayer.h"
#include "game/scoreholder_native.h"
#include "recovery/foundation_datablock.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameRaceReplayLifecycleServices* activeReplayLifecycle;

std::int32_t SignedBits(std::uint32_t value) noexcept {
    std::int32_t result;
    std::memcpy(&result, &value, sizeof result);
    return result;
}
std::int32_t Add32(std::int32_t a, std::int32_t b) noexcept {
    return SignedBits(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}

std::int32_t TruncatedInteger(float value) {
    std::uint16_t oldControl, truncateControl;
    std::int32_t result;
    __asm {
        fld value
        fnstcw oldControl
        mov ax, oldControl
        or ax, 0c00h
        mov truncateControl, ax
        fldcw truncateControl
        fistp result
        fldcw oldControl
    }
    return result;
}

std::uint8_t NativeNonzeroFloat(float value) {
    std::uint8_t result;
    //00511147..00511162 usesJNZ afterFCOMP0; unordered is alsofalse.
    __asm {
        fld value
        fldz
        fxch st(1)
        fcompp
        fnstsw ax
        sahf
        setne result
    }
    return result;
}

void AssignPrefix(NativeScoreString& target, const char* text) {
    //Exact005111A6..0051133C: reallocate tostrlen+1 (or1 fornull), query
    //blockSize even on allocation failure, and preserve old storage onOOM.
    const auto length = text ? static_cast<std::int32_t>(std::strlen(text)) : 0;
    const auto required = Add32(length, 1);
    char* destination;
    if (required <= target.capacity) {
        target.count = required;
        destination = target.characters;
    } else {
        auto* allocator = target.allocator;
        destination = static_cast<char*>(allocator->methods->reallocate(
            allocator, target.characters, static_cast<std::uint32_t>(required)));
        const auto size = allocator->methods->blockSize(allocator, destination);
        if (!destination) return;
        target.count = required;
        target.capacity = SignedBits(size);
        target.characters = destination;
    }
    if (text) std::memcpy(destination, text, static_cast<std::uint32_t>(required));
    else *destination = '\0';
}

void RemoveMatching(ScoreNativeTable<NativeRaceReplayHandlerRecord>& table,
    std::uint32_t tag, NativeRaceReplayHandler handler) {
    //0050DC74 replacement and0050DDE4 removal match BOTHtag andfunction.
    //Delete every match, compacting with the native forward copy order.
    for (std::int32_t i = 0; i < table.count; ++i) {
        if (table.entries[i].tag != tag || table.entries[i].handler != handler) continue;
        for (std::int32_t j = i; j + 1 < table.count; ++j)
            table.entries[j] = table.entries[j + 1];
        --table.count;
        --i;
    }
}

void __fastcall IgnoreSoundEvent(const void*, void*, std::uint32_t) {
    //004010C4 is literallyRET4. Native snds/sndw/snd registrations all use it.
}
void __fastcall ReadTimeEvent(const void* payload, void*, std::uint32_t) { //0050D37C
    //NativeMOV, not float arithmetic: preserve every payloadbit includingNaN.
    std::memcpy(&GameRaceReplayLifecycleServices::Required().lua.state.otherTime, payload, 4);
}
void __fastcall ReadLapEvent(const void* payload, void*, std::uint32_t) { //00505174
    const auto* bytes = static_cast<const std::uint8_t*>(payload);
    auto* storage = GameRaceReplayLifecycleServices::Required().replay.NativeState().storage;
    storage->playerFlags74.entries[bytes[0]] = bytes[1];
}

NativeRaceReplayHandler SoundHandler() noexcept {
    return reinterpret_cast<NativeRaceReplayHandler>(&IgnoreSoundEvent);
}
NativeRaceReplayHandler TimeHandler() noexcept {
    return reinterpret_cast<NativeRaceReplayHandler>(&ReadTimeEvent);
}
NativeRaceReplayHandler LapHandler() noexcept {
    return reinterpret_cast<NativeRaceReplayHandler>(&ReadLapEvent);
}

struct DefaultHandlerRow { std::uint32_t tag; NativeRaceReplayHandler handler;
    std::uint32_t auxiliary; std::uint8_t smart; };
void DefaultRows(const NativeDefaultRaceReplayHandlers& h, DefaultHandlerRow (&r)[18]) {
    const DefaultHandlerRow rows[18] = {
        {0x20676d64u,h.damage,0,0}, {0x646e6977u,h.window,0,0},
        {0x73797370u,h.particles,0,0}, {0x72616c66u,h.flare,0,0},
        {0x20747372u,h.reset,0,0}, {0x73646e73u,SoundHandler(),0,0},
        {0x77646e73u,SoundHandler(),0,0}, {0x20646e73u,SoundHandler(),0,0},
        {0x656d6974u,TimeHandler(),0,0}, {0x676d6430u,h.zeroDamage,0,0},
        {0x72767264u,h.driver,0,0}, {0x68737274u,h.trash,0,0},
        {0x6c707865u,h.explosion,0,0}, {0x2070616cu,LapHandler(),0,0},
        {0x6b697274u,h.trick,0,0}, {0x64726461u,h.adrenalin,0,0},
        {0x6b697274u,h.trick,1,1}, {0x64726461u,h.adrenalin,1,1}
    };
    std::memcpy(r, rows, sizeof rows);
}
} //namespace

GameRaceReplayLifecycleServices::GameRaceReplayLifecycleServices(
    NativeRaceReplayLifecycleState value, ScoreReplayServices& owner,
    GameReplayLuaServices& script) noexcept : state(value), replay(owner), lua(script) {}
GameRaceReplayLifecycleServices::~GameRaceReplayLifecycleServices() { DeactivateBindings(); }
void GameRaceReplayLifecycleServices::ActivateBindings() {
    if (activeReplayLifecycle && activeReplayLifecycle != this)
        throw std::logic_error("The original replay lifecycle already has a process binding");
    if (ScoreReplayServices::Bound() != &replay || &lua.replay != &replay ||
        &GameReplayLuaServices::Required() != &lua)
        throw std::logic_error("Replay lifecycle must borrow the sole ScoreReplay and ReplayLua owners");
    if (!state.ordinaryHandlers.allocator || !state.smartHandlers.allocator ||
        !state.configuration.preStartCameraPrefix.allocator ||
        !replay.NativeState().tagStatistics.allocator)
        throw std::logic_error("Replay lifecycle requires the original captured Tab/String allocators");
    activeReplayLifecycle = this;
}
void GameRaceReplayLifecycleServices::DeactivateBindings() noexcept {
    if (activeReplayLifecycle == this) activeReplayLifecycle = nullptr;
}
GameRaceReplayLifecycleServices& GameRaceReplayLifecycleServices::Required() {
    if (!activeReplayLifecycle) throw std::logic_error("The original replay lifecycle is not bound");
    return *activeReplayLifecycle;
}

void GameRaceReplayLifecycleServices::InitializeTagStatistics() {
    auto& table = replay.NativeState().tagStatistics;
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
    table.entries = nullptr;
    table.capacity = table.count = 0;
    auto* allocator = table.allocator;
    auto* replacement = static_cast<NativeReplayTagStatistic*>(allocator->methods->reallocate(
        allocator, nullptr, 0x40));
    const auto bytes = allocator->methods->blockSize(allocator, replacement);
    std::int32_t at;
    if (replacement) {
        table.capacity = static_cast<std::int32_t>(bytes >> 3);
        table.entries = replacement;
        at = table.count;
        table.count = Add32(table.count, 8);
    } else {
        //Original0051134B executes the genuine insertArray fallback, not a
        //successful empty allocation or a host vector substitute.
        at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
            &table.capacity, &table.count, table.allocator, table.count,
            8, sizeof(NativeReplayTagStatistic), nullptr, 8);
    }
    const std::uint32_t tags[8] = {0x20676d64u,0x73797370u,0x20747372u,0x73646e73u,
        0x77646e73u,0x20646e73u,0x72616c66u,0x6b727073u};
    for (std::int32_t i = 0; i < 8; ++i) table.entries[at + i].tag = tags[i];
    //00510FE4..00511039 writes ONLYtag words. bytes remain uninitialized
    //until0050AFE0 zeros them after the real BeginRecording body returns.
}

void GameRaceReplayLifecycleServices::ReadConfiguration() {
    foundation::DataBlock file;
    LoadGameDataBlockFile(file, "resources/game/replay.blk"); //009D2AE8
    const auto* settings = file.GetBlockByName("settings"); //009C4460
    if (!settings) return;
    auto& c = state.configuration;
    auto& history = replay.NativeState().historyCapacity; //ONE0092AB20
    history = TruncatedInteger(settings->GetReal("perf_score_filter_order", static_cast<float>(history)));
    c.minimumCameraInterval = settings->GetReal("min_cam_intv_time", c.minimumCameraInterval);
    c.maximumSmartReplayDuration = settings->GetReal("max_smart_replay_duration", c.maximumSmartReplayDuration);
    c.maximumIntervalsPerPlayer = settings->GetInt("max_interval_per_player", c.maximumIntervalsPerPlayer);
    c.maximumIntervalOverlap = settings->GetReal("max_interval_overlap", c.maximumIntervalOverlap);
    c.eventLookupTime = settings->GetReal("event_lookup_time", c.eventLookupTime);
    c.zoomToSize = settings->GetReal("zoom_to_size", c.zoomToSize);
    c.debugLog = static_cast<float>(settings->GetBool("debug_log", NativeNonzeroFloat(c.debugLog)));
    auto& prefix = c.preStartCameraPrefix;
    const char* oldPrefix = prefix.characters && prefix.count > 0 ? prefix.characters : "";
    AssignPrefix(prefix, settings->GetStr("pre_start_cam_name_prefix", oldPrefix));
    c.preStartShowAllPlayers = settings->GetBool("pre_start_show_all_players", c.preStartShowAllPlayers);
    c.capsuleRadiusAdd = settings->GetReal("capsule_rad_add", c.capsuleRadiusAdd);
    c.capsuleRaiseHeight = settings->GetReal("capsule_raise_height", c.capsuleRaiseHeight);
    c.showPlayerNames = settings->GetBool("show_player_names", c.showPlayerNames);
    c.showEventInformation = settings->GetBool("show_event_info", c.showEventInformation);
    c.animatedDriverRenderDistance = settings->GetReal("anim_driver_rend_dist", c.animatedDriverRenderDistance);
}

void GameRaceReplayLifecycleServices::Initialize() { //00510E04
    //The native body publishes the constructor result even ifnull, then
    //continues statistics/configuration. It does not destroy an old storage.
    replay.NativeState().storage = replay.CreateStorage();
    InitializeTagStatistics();
    ReadConfiguration();
}
void GameRaceReplayLifecycleServices::PreparePlayback(const NativeDefaultRaceReplayHandlers& handlers) {
    ReadConfiguration();
    RegisterDefaultHandlers(handlers);
}
void GameRaceReplayLifecycleServices::StartRecording() { //0050AFE0
    const auto& s = replay.NativeState();
    if (s.recording || !s.storage) return;
    if (!PhysicalPlayerVehicle(lrc_score_players::getLocalPlayer())) {
        s.recording = 0;
        return;
    }
    s.recording = 1;
    s.recordingTime = 0.0f;
    replay.BeginRecording(*s.storage);
    for (std::int32_t i = 0; i < s.tagStatistics.count; ++i)
        s.tagStatistics.entries[i].bytes = 0;
}

void __fastcall FinalizeGameRaceReplayWriters(NativeReplayStorage* storage) { //00511FF0
    const auto playerBytes = static_cast<std::uint32_t>(storage->frameCount) * 8u *
        static_cast<std::uint32_t>(storage->playerCount);
    if (static_cast<std::uint32_t>(storage->playerWriter->methods->tell(storage->playerWriter)) != playerBytes)
        storage->playerWriter->methods->tell(storage->playerWriter);
    const auto vehicleBytes = static_cast<std::uint32_t>(storage->frameCount) * 0x30u *
        static_cast<std::uint32_t>(storage->vehicleSampleCount);
    if (static_cast<std::uint32_t>(storage->vehicleWriter->methods->tell(storage->vehicleWriter)) != vehicleBytes)
        storage->vehicleWriter->methods->tell(storage->vehicleWriter);
    //The original only repeats Tell on mismatch. No assert/save is present.
}
void GameRaceReplayLifecycleServices::StopRecording() { //00510D50
    const auto& s = replay.NativeState();
    if (!s.storage) return; //does NOT clear recording on this branch
    if (s.recording) {
        if (s.storage->eventWriter) s.storage->eventWriter->methods->tell(s.storage->eventWriter);
        if (s.tagStatistics.count > 0) {
            auto* item = s.tagStatistics.entries;
            auto* const end = item + s.tagStatistics.count;
            do {
                volatile char tagText[5] = {0,0,0,0,0};
                const auto* bytes = reinterpret_cast<const std::uint8_t*>(&item->tag);
                tagText[0] = static_cast<char>(bytes[0]);
                tagText[1] = static_cast<char>(bytes[1]);
                tagText[2] = static_cast<char>(bytes[2]);
                tagText[3] = static_cast<char>(bytes[3]);
                ++item; //native copies/discards the four tag bytes
            } while (item < end);
        }
        FinalizeGameRaceReplayWriters(s.storage);
    }
    s.recording = 0;
}
void GameRaceReplayLifecycleServices::ClearStorage() { //0050AF98
    auto& storage = replay.NativeState().storage;
    if (storage) {
        storage->destroy(1);
        storage = nullptr;
    }
    auto& table = state.ordinaryHandlers;
    if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
    table.entries = nullptr;
    table.count = table.capacity = 0;
    //00932154 is intentionally untouched.0050DDE4 removes its two defaults;
    //the captured smartTab itself belongs to the process lifetime owner.
}

void GameRaceReplayLifecycleServices::RegisterHandler(std::uint32_t tag,
    NativeRaceReplayHandler handler, std::uint32_t auxiliary, std::uint8_t smart) { //0050DC74
    auto& table = smart ? state.smartHandlers : state.ordinaryHandlers;
    RemoveMatching(table, tag, handler);
    auto at = table.count;
    const auto required = Add32(at, 1);
    if (required <= table.capacity) table.count = required;
    else {
        const auto rounded = SignedBits(static_cast<std::uint32_t>(Add32(required, 7) / 8) * 8u);
        auto* allocator = table.allocator;
        auto* replacement = static_cast<NativeRaceReplayHandlerRecord*>(allocator->methods->reallocate(
            allocator, table.entries, static_cast<std::uint32_t>(rounded) * 0x0cu));
        const auto size = allocator->methods->blockSize(allocator, replacement);
        if (replacement) {
            table.capacity = static_cast<std::int32_t>(size / 0x0cu);
            at = table.count;
            table.entries = replacement;
            table.count = Add32(at, 1);
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, table.allocator, table.count,
                1, sizeof(NativeRaceReplayHandlerRecord), nullptr, 8);
        }
    }
    table.entries[at] = {handler, tag, auxiliary};
}
void GameRaceReplayLifecycleServices::ValidateDefaultHandlers(const NativeDefaultRaceReplayHandlers& h) {
    if (!h.damage || !h.window || !h.particles || !h.flare || !h.reset ||
        !h.zeroDamage || !h.driver || !h.trash || !h.explosion || !h.trick || !h.adrenalin)
        throw std::logic_error("Default replay registration requires all eleven genuine event bodies");
}
void GameRaceReplayLifecycleServices::RegisterDefaultHandlers(const NativeDefaultRaceReplayHandlers& h) {
    ValidateDefaultHandlers(h);
    DefaultHandlerRow rows[18];
    DefaultRows(h, rows);
    for (const auto& row : rows) RegisterHandler(row.tag, row.handler, row.auxiliary, row.smart);
}
void GameRaceReplayLifecycleServices::UnregisterDefaultHandlers(const NativeDefaultRaceReplayHandlers& h) {
    ValidateDefaultHandlers(h);
    DefaultHandlerRow rows[18];
    DefaultRows(h, rows);
    for (const auto& row : rows)
        RemoveMatching(row.smart ? state.smartHandlers : state.ordinaryHandlers, row.tag, row.handler);
}

void InitializeGameRaceReplay() { GameRaceReplayLifecycleServices::Required().Initialize(); }
void StartGameRaceReplayRecording() { GameRaceReplayLifecycleServices::Required().StartRecording(); }
void StopGameRaceReplayRecording() {
    if (activeReplayLifecycle) activeReplayLifecycle->StopRecording();
}
void ClearGameRaceReplayStorage() { GameRaceReplayLifecycleServices::Required().ClearStorage(); }
void __fastcall RegisterGameRaceReplayHandler(std::uint32_t tag,
    NativeRaceReplayHandler handler, std::uint32_t auxiliary, std::uint8_t smart) {
    GameRaceReplayLifecycleServices::Required().RegisterHandler(tag, handler, auxiliary, smart);
}

} //namespace lrc::game
