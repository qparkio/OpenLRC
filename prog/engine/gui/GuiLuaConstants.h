#pragma once
#include <cstddef>
#include <cstdint>
struct lua_State;

namespace lrc::gui {
// Ordered numeric subset of rscene.h::sub_0085dcb4 (0x0085DCB4).
// value is meaningful ONLY when dynamicSourceAddress == 0. Otherwise the
// original registrar converts the current signed int32 at that address to Lua
// number; the host must supply that current value, never an on-disk BSS value.
struct GuiLuaConstant {
    const char* name;
    double value;
    std::uint32_t dynamicSourceAddress;
};
struct GuiLuaDynamicValue {
    std::uint32_t sourceAddress;
    std::int32_t value;
};
struct GuiLuaDynamicReader {
    void* context;
    std::int32_t (*read)(void*, std::uint32_t);
};
// Includes repeated writes in numeric-subset order. Storage has static lifetime.
// Function/class registrations interleaved in the full registrar are omitted;
// this API does not reproduce their side effects or full registrar ordering.
const GuiLuaConstant* EnumerateGuiLuaConstants(std::size_t& count) noexcept;
// Snapshot-table host API: caller supplies copies of runtime values. Each value
// is fetched immediately before its write, so __newindex can update a later
// table value through a host alias. This is not a live read of native globals.
// Keep table storage, count and source addresses stable throughout the call;
// only value fields may change. Host table may be in any order.
// Every dynamic source must occur exactly once;
// extra, unknown addresses are ignored. Validate before any Lua writes. Missing
// or duplicate required sources raise a Lua error (no guessed fallback).
// Null state is the original no-op returning 0. Success leaves the stack
// unchanged and returns 0, as the original registrar does. Lua errors propagate.
// __newindex may itself change globals or raise an error during registration.
// Excludes all function/class registration and the final scale.setDest call.
int RegisterGuiLuaConstants(lua_State* state, const GuiLuaDynamicValue* values,
                            std::size_t valueCount);
// Authentic FILD read timing for the numeric subset: calls read(context,address)
// immediately before each dynamic write, after earlier __newindex side effects.
// Host is responsible for supplying valid current signed int32 values for all
// source addresses. Nonnull state with null read raises a Lua error before any
// writes. Null state returns 0 without calling read. Context may be null if the
// reader supports it. Reader must not alter the Lua stack.
int RegisterGuiLuaConstants(lua_State* state, GuiLuaDynamicReader reader);
}

