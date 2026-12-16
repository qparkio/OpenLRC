#include "GameReplayLua.h"
#include "GameLuaStrings.h"
#include "GameLuaDataBlock.h"
#include "GameFoundationBridge.h"
#include "game/GameTrackStorage.h"
#include "recovery/foundation_sort.h"
#include "ScriptSys/ScriptRuntime.h"
#include <stdexcept>
#include <cstring>

namespace lrc::game {
namespace {
GameReplayLuaServices* active;
const float zero = 0.0f, one = 1.0f, hundred = 100.0f;
const float sixThousand = 6000.0f, minusSixThousand = -6000.0f, minusHundred = -100.0f;
struct ReplayPlayerInformation {
    std::int32_t index, lap, progress;
};
static_assert(sizeof(ReplayPlayerInformation) == 0x0c);
std::int32_t truncateLiveFloat(float value) {
    std::uint16_t saved, truncating;
    std::int32_t result;
    __asm fnstcw saved
    truncating = saved | 0x0c00;
    __asm {
        fld value
        fldcw truncating
        fistp result
        fldcw saved
    }
    return result;
}
//0050e801..826, return in ST0; no added float32 store at the clamp frontier.
__declspec(naked) float __stdcall progressKernel(float, std::int32_t) {
    __asm {
        fld hundred
        fld dword ptr [esp+4]
        fmul st(0), st(1)
        fild dword ptr [esp+8]
        fdivp st(1), st(0)
        fcom st(1)
        fnstsw ax
        sahf
        fxch st(1)
        jbe clamp_done
        fst st(1)
    clamp_done:
        fstp st(0)
        ret 8
    }
}
double replayProgress(GameReplayLuaServices& services) {
    const auto& replay = services.replay.NativeState();
    double result = 0.0;
    if (!replay.playback || !replay.storage || replay.storage->frameCount == 0) return result;
    const auto duration = services.state.smartMode
        ? truncateLiveFloat(services.state.smartSequence.entries[
            services.state.smartSequence.count - 1].timestamp)
        : truncateLiveFloat(replay.storage->frameIndex.entries[
            replay.storage->frameCount - 1].time);
    const auto* current = &services.state.currentTime;
    __asm {
        push duration
        mov eax, current
        push dword ptr [eax]
        call progressKernel
        fstp result
    }
    return result;
}
void interpolate(NativeScoreVector& position, const NativeScoreVector& next, const float& t) {
    auto* output = &position;
    auto* source = &next;
    auto* amount = &t;
    //00505326/352..396; exact Capstone operand destinations, live1-t.
    __asm {
        mov ecx, output
        mov eax, source
        mov edx, amount
        fld dword ptr [edx]
        fld one
        fsub st(0), st(1)
        fld dword ptr [ecx]
        fmul st(0), st(1)
        fld dword ptr [ecx+4]
        fmul st(0), st(2)
        fld dword ptr [ecx+8]
        fmulp st(3), st(0)
        fld dword ptr [eax]
        fmul st(0), st(4)
        faddp st(2), st(0)
        fld dword ptr [eax+4]
        fmul st(0), st(4)
        faddp st(1), st(0)
        fld dword ptr [eax+8]
        fmulp st(4), st(0)
        fxch st(3)
        faddp st(2), st(0)
        fstp dword ptr [ecx]
        fxch st(1)
        fstp dword ptr [ecx+4]
        fstp dword ptr [ecx+8]
    }
}
std::int32_t distanceProgress(ScoreRoadGeometry& roads, const NativeScoreVector& position) {
    //004566d4 stores to float;00456c1c remains live across the lower clamp.
    const auto distance = roads.PositionParameter(position, 0);
    const auto* spline = roads.FindSpline(0);
    float stored;
    std::uint16_t saved, truncating;
    std::int32_t result;
    __asm fnstcw saved
    truncating = saved | 0x0c00;
    __asm {
        mov eax, spline
        test eax, eax
        jz empty_road
        fld dword ptr [eax]
        jmp have_length
    empty_road:
        fld zero
    have_length:
        fld hundred
        fld distance
        fmul st(0), st(1)
        fdivrp st(2), st(0)
        fxch st(1)
        fst stored
        fld zero
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        sahf
        jae above_lower
        fstp st(1)
        jmp clamp_end
    above_lower:
        fstp st(0)
        fld stored
        fcom st(1)
        fnstsw ax
        sahf
        ja above_upper
        fst st(1)
    above_upper:
        fstp st(0)
    clamp_end:
        fldcw truncating
        fistp result
        fldcw saved
    }
    return result;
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
        if (count > 0) Reserve(count);
        if (count <= records.capacity) records.count = count;
        else if (Reserve(count)) records.count = count;
    }
    bool Reserve(std::int32_t count) {
        auto* memory = records.allocator;
        auto* replacement = static_cast<ReplayPlayerInformation*>(memory->methods->reallocate(
            memory, records.entries, static_cast<std::uint32_t>(count) * 12u));
        const auto bytes = memory->methods->blockSize(memory, replacement);
        if (!replacement) return false;
        records.entries = replacement;
        records.capacity = bytes / 12u;
        return true;
    }
    ~InformationStorage() noexcept(false) { records.release(); }
};
int stop(lua_State*) { GameReplayLuaServices::Required().state.stopRequested = 1; return 0; }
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
    const auto count = lrc_score_players::getActivePlayerCount();
    InformationStorage information(count);
    for (std::int32_t i = 0; i < count; ++i) {
        lrc_score_players::getActivePlayer(i);
        auto* vehicle = replay.storage->registeredVehicles.entries[i];
        const auto parameter = vehicle->replayParameter;
        auto position = services.replay.Sample(replay.currentFrame, vehicle, parameter)->position;
        const auto reset = services.replay.ResetTransition(vehicle);
        if (replay.currentFrame < replay.storage->frameCount - 1 && reset != -1) {
            const auto& next = services.replay.Sample(replay.currentFrame + 1, vehicle, parameter)->position;
            if (reset == 1) position = next;
            else interpolate(position, next, replay.interpolation);
        }
        auto& record = information.records.entries[i];
        record.index = i;
        record.progress = distanceProgress(services.roads, position);
        record.lap = replay.storage->playerFlags74.entries[i];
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
    std::uint16_t saved, truncating;
    std::int32_t scratch, minutes, seconds, hundredths;
    bool negative;
    __asm {
        fld time
        fcomp zero
        fnstsw ax
        sahf
        setb negative
        fnstcw saved
    }
    if (negative) lrc_score_host::assignString(&output, "-");
    truncating = saved | 0x0c00;
    // Exact register destinations from DC C9 / DC F1, not shortened Ghidra text.
    __asm {
        fld time
        fabs
        fld hundred
        fmul st(1), st(0)
        fxch st(1)
        fldcw truncating
        fistp scratch
        fldcw saved
        fild scratch
        fld sixThousand
        fdivr st(0), st(1)
        fldcw truncating
        fistp minutes
        fldcw saved
        fild minutes
        fmul minusSixThousand
        faddp st(1), st(0)
        fldcw truncating
        fistp scratch
        fldcw saved
        fild scratch
        fdivr st(1), st(0)
        fxch st(1)
        fldcw truncating
        fistp seconds
        fldcw saved
        fild seconds
        fmul minusHundred
        faddp st(1), st(0)
        fldcw truncating
        fistp hundredths
        fldcw saved
    }
    const std::int32_t arguments[]{minutes, seconds, hundredths};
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
