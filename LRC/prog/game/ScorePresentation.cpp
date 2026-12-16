#include "ScorePresentation.h"
#include <cstring>

namespace {
std::int32_t resultInteger(lua_State* state) {
    const float value = static_cast<float>(lua_tonumber(state, -1));
    std::int32_t result;
    // Both native callers store a float then use the current x87 rounding
    // mode for FISTP. A C++ int cast would force truncation instead.
    __asm {
        fld value
        fistp result
    }
    return result;
}
}

namespace lrc::game {
std::int32_t ScoreScriptBridge::ResolveHudTrickId(const char* name) {
    if (!state_) return 0;
    lua_pushlstring(state_, "getHudTrickId", 13);
    lua_gettable(state_, LUA_GLOBALSINDEX);
    // 00613184 is lua_type: the original tests only for nil, and does not
    // precheck LUA_TFUNCTION or replace lua_call with a protected call.
    if (lua_type(state_, -1) == LUA_TNIL) {
        lua_settop(state_, -2);
        return 0;
    }
    lua_pushstring(state_, name);
    lua_call(state_, 1, 1);
    const auto id = resultInteger(state_);
    lua_settop(state_, -2);
    return id;
}

std::int32_t ScoreScriptBridge::AddHudBonus(std::int32_t id, float score, std::int32_t count) {
    if (!state_) return -1;
    lua_pushlstring(state_, "addHudBonus", 11);
    lua_gettable(state_, LUA_GLOBALSINDEX);
    if (lua_type(state_, -1) == LUA_TNIL) {
        lua_settop(state_, -2);
        return -1;
    }
    lua_pushnumber(state_, static_cast<double>(id));
    lua_pushnumber(state_, static_cast<double>(score));
    lua_pushnumber(state_, static_cast<double>(count));
    lua_call(state_, 3, 1);
    const auto handle = resultInteger(state_);
    lua_settop(state_, -2);
    return handle;
}

void ScoreScriptBridge::AddPopup(std::int32_t kind, std::int32_t count, const char* const* texts) {
    if (!state_) return;
    lua_pushlstring(state_, "addPopup", 8);
    lua_gettable(state_, LUA_GLOBALSINDEX);
    if (lua_type(state_, -1) == LUA_TNIL) {
        lua_settop(state_, -2);
        return;
    }
    lua_pushnumber(state_, static_cast<double>(kind));
    lua_newtable(state_);
    const auto table = lua_gettop(state_);
    for (std::int32_t index = 0; index < count; ++index) {
        lua_pushnumber(state_, static_cast<double>(index + 1));
        lua_pushstring(state_, texts[index]);
        lua_rawset(state_, table);
    }
    lua_call(state_, 2, 0);
}
}

void ScoreHudTable::initialize(NativeScoreAllocator* allocator) noexcept {
    records.initialize(allocator);
    elapsed = 0.0f;
}

void ScoreHudTable::append(lrc::game::ScoreScriptBridge& scripts, std::int32_t id,
    float score, std::int32_t count, ScoreHudCallback callback, void* context) {
    std::int32_t at = records.count;
    if (at + 1 <= records.capacity) {
        ++records.count;
    } else {
        const auto desired = at + 1 > records.capacity + 8 ? at + 1 : records.capacity + 8;
        auto* allocator = records.allocator;
        auto* original = records.entries;
        const auto capacityResult = allocator->methods->hasCapacity(allocator, original,
            static_cast<std::uint32_t>(desired) * sizeof(ScoreHudRecord));
        const auto bytes = allocator->methods->blockSize(allocator, original);
        // Native 004d0306 explicitly masks the +1c result to a byte and puts
        // it into entries. With a consistent native capacity this branch is
        // unreachable on growth; retain it instead of inventing realloc.
        if (capacityResult) {
            records.capacity = static_cast<std::int32_t>(bytes / sizeof(ScoreHudRecord));
            records.entries = reinterpret_cast<ScoreHudRecord*>(static_cast<std::uintptr_t>(capacityResult));
            ++records.count;
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&records.entries),
                &records.capacity, &records.count, allocator, at, 1,
                sizeof(ScoreHudRecord), nullptr, 8);
        }
    }
    auto& record = records.entries[at];
    record.callback = callback;
    record.context = context;
    record.score = score;
    record.count = count;
    record.luaHandle = scripts.AddHudBonus(id, score, count);
}

void ScoreHudTable::remove(std::int32_t handle) {
    for (auto index = records.count - 1; index >= 0; --index) {
        auto& record = records.entries[index];
        if (record.luaHandle != handle) continue;
        if (record.callback) record.callback(0, &record);
        const auto following = records.count - index - 1;
        if (following > 0)
            std::memmove(records.entries + index, records.entries + index + 1,
                         static_cast<std::size_t>(following) * sizeof(ScoreHudRecord));
        --records.count;
    }
}

void ScoreHudTable::update(float dt) {
    constexpr float interval = 0.10000000149011612f; // 008fba50
    float* elapsedPointer = &elapsed;
    unsigned char due;
    __asm {
        fld dt
        mov edx, elapsedPointer
        fadd dword ptr [edx]
        fst dword ptr [edx]
        fcomp interval
        fnstsw ax
        sahf
        setae due
    }
    if (!due) return;
    for (auto index = records.count - 1; index >= 0; --index) {
        auto& record = records.entries[index];
        if (record.callback) record.callback(1, &record);
    }
    elapsed = 0.0f;
}

void ScoreHudTable::release() {
    records.release();
    elapsed = 0.0f;
}
