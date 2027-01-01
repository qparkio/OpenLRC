#include "GameReplayLua.h"
#include "GameLuaStrings.h"
#include "GameLuaDataBlock.h"
#include "GameFoundationBridge.h"
#include "game/GameTrackStorage.h"
#include "recovery/foundation_sort.h"
#include "ScriptSys/ScriptRuntime.h"
#include <stdexcept>
#include <cmath>
#include <climits>
#include <new>

namespace lrc::game {
namespace {
GameReplayLuaServices* active;
struct ReplayPlayerInformation {
    std::int32_t index, lap, progress;
};
static_assert(sizeof(ReplayPlayerInformation) == 0x0c);
double replayPercentage(float time, float lastTimestamp) {
    if (!(lastTimestamp >= 1 && lastTimestamp < 2147483648.0) || !std::isfinite(time)) return 0;
    const int duration = static_cast<int>(lastTimestamp);
    const double value = 100.0 * time / duration;
    return value > 100 ? 100 : value;
}

double replayProgress(GameReplayLuaServices& services) {
    const auto& replay = services.replay.NativeState();
    const auto* storage = replay.storage;
    if (!replay.playback || !storage || storage->frameCount <= 0) return 0;
    if (services.state.smartMode) {
        const auto& steps = services.state.smartSequence;
        if (!steps.entries || steps.count <= 0) return 0;
        return replayPercentage(services.state.currentTime, steps.entries[steps.count - 1].timestamp);
    }
    const auto& index = storage->frameIndex;
    if (!index.entries || storage->frameCount > index.count) return 0;
    return replayPercentage(services.state.currentTime, index.entries[storage->frameCount - 1].time);
}

int roadPercentage(float distance, float length) {
    if (!(length > 0) || !(distance > 0)) return 0;
    const float percent = float(100.0 * distance / length);
    return percent >= 100 ? 100 : int(percent);
}
int distanceProgress(ScoreRoadGeometry& roads, const NativeScoreVector& position) {
    const float distance = roads.PositionParameter(position, 0);
    const auto* road = roads.FindSpline(0);
    return road ? roadPercentage(distance, road->length) : 0;
}
int compareInformation(void*, const void* left, const void* right) {
    auto& a = *static_cast<const ReplayPlayerInformation*>(left);
    auto& b = *static_cast<const ReplayPlayerInformation*>(right);
    auto result = static_cast<std::int32_t>(static_cast<std::uint32_t>(b.lap) - a.lap);
    return result ? result : static_cast<std::int32_t>(
        static_cast<std::uint32_t>(b.progress) - a.progress);
}
struct InformationStorage {
    ScoreNativeTable<ReplayPlayerInformation> records;
    explicit InformationStorage(std::int32_t count) {
        records.initialize(lrc_score_host::defaultAllocator);
        if (count > 0 && records.appendUninitialized(count) < 0) throw std::bad_alloc();
    }
    ~InformationStorage() noexcept(false) { records.release(); }
};
int stop(lua_State*) {
    auto& state = GameReplayLuaServices::Required().state;
    state.stopRequested = 1;
    // Resume the frame clock so the deferred stop can also run while paused.
    if (state.paused) { state.paused = 0; state.timeScale = 1.f; }
    return 0;
}
int getProgress(lua_State* state) {
    auto& services = GameReplayLuaServices::Required();
    const auto& replay = services.replay.NativeState();
    const auto value = replay.playback && !services.state.progressSuppressed
        ? replayProgress(services) : 0.0;
    lua_pushnumber(state, value);
    return 1;
}
int isSmartMode(lua_State* state) {
    lua_pushboolean(state, GameReplayLuaServices::Required().state.smartMode);
    return 1;
}
int getReplayTimes(lua_State* state) {
    auto& owner = GameReplayLuaServices::Required();
    GameLuaString current, other;
    current.value.allocator = GameFoundationBridge::Required().RequiredStringAllocator();
    FormatRaceTime(current.value, owner.state.currentTime);
    other.value.allocator = GameFoundationBridge::Required().RequiredStringAllocator();
    FormatRaceTime(other.value, owner.state.otherTime);
    lua_pushstring(state, current.CStr());
    lua_pushstring(state, other.CStr());
    return 2;
}
int pause(lua_State*) {
    auto& owner = GameReplayLuaServices::Required();
    owner.state.paused = owner.state.paused == 0;
    owner.state.timeScale = owner.state.paused ? 0.0f : 1.0f;
    return 0;
}
int getPlayersInfo(lua_State* state) {
    auto& services = GameReplayLuaServices::Required();
    const auto& replay = services.replay.NativeState();
    foundation::DataBlock output;
    const auto* storage = replay.storage;
    int count = 0;
    if (storage && storage->registeredVehicles.entries && storage->playerFlags74.entries) {
        const int activeCount = lrc_score_players::getActivePlayerCount();
        while (count < activeCount && count < storage->registeredVehicles.count &&
               count < storage->playerFlags74.count && storage->registeredVehicles.entries[count] &&
               lrc_score_players::getActivePlayer(count)) ++count;
    }
    InformationStorage information(count);
    for (int i = 0; i < count; ++i) {
        auto* vehicle = storage->registeredVehicles.entries[i];
        const auto position = services.replay.RecordedPosition(vehicle);
        auto& record = information.records.entries[i];
        record.index = i;
        record.progress = distanceProgress(services.roads, position);
        record.lap = storage->playerFlags74.entries[i];
    }
    foundation::SortRecords(information.records.entries, information.records.count,
        sizeof(ReplayPlayerInformation), compareInformation);
    for (std::int32_t i = 0; i < count; ++i) {
        const auto& record = information.records.entries[i];
        const std::int32_t arguments[]{i + 1};
        {
            GameLuaString key;
            lrc_score_host::formatString(&key.value, 16, "name%d", arguments);
            auto* player = lrc_score_players::getActivePlayer(record.index);
            output.SetStr(key.CStr(), track_storage::Text(player->name));
        }
        {
            GameLuaString key;
            lrc_score_host::formatString(&key.value, 16, "lap%d", arguments);
            output.SetInt(key.CStr(), record.lap);
        }
        {
            GameLuaString key;
            lrc_score_host::formatString(&key.value, 16, "progress%d", arguments);
            output.SetInt(key.CStr(), record.progress);
        }
    }
    output.SetInt("num", count);
    PushDataBlockTable(state, output);
    return 1;
}
}
GameReplayLuaServices::~GameReplayLuaServices() { Deactivate(); }
void GameReplayLuaServices::Activate() {
    if (active && active != this) throw std::logic_error("Replay Lua owner is already active");
    active = this;
}
void GameReplayLuaServices::Deactivate() noexcept { if (active == this) active = nullptr; }
GameReplayLuaServices& GameReplayLuaServices::Required() {
    if (!active) throw std::logic_error("Replay Lua owner is required");
    return *active;
}
void FormatRaceTime(NativeScoreString& output, float time) {
    if (time < 0) lrc_score_host::assignString(&output, "-");
    const double ticks = std::abs(double(time)) * 100;
    const int total = ticks <= INT_MAX ? int(ticks) : 0;
    const std::int32_t arguments[]{total / 6000, total / 100 % 60, total % 100};
    lrc_score_host::formatString(&output, 32, "%02d:%02d:%02d", arguments);
}
void RegisterReplayLua(lua_State* state) {
    dagor::script::ensureGlobalTable(state, "replay", false);
    struct Entry { const char* name; lua_CFunction callback; };
    const Entry entries[]{{"stop", stop}, {"getProgress", getProgress},
        {"isSmartMode", isSmartMode}, {"getReplayTimes", getReplayTimes},
        {"pause", pause}, {"getPlayersInfo", getPlayersInfo}};
    for (const auto& entry : entries)
        dagor::script::registerTableFunction(state, "replay", entry.name, entry.callback);
}
}
