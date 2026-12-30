#include "GameLuaNumbers.h"
#include <cstring>
#include "GameGaragePaletteLua.h"
#include "game/GameGarageVisualServices.h"
#include "game/GameTrackStorage.h"
#include "ScriptSys/ScriptRuntime.h"
#include "ScriptSys/LuaMathValues.h"

namespace lrc::game {
namespace {
// All native palette getters index directly. No bounds or null checks are
// inserted into these Lua callbacks.008fb9d0/d8/e0 are the same qword -1.0.
std::int32_t paletteIndex(lua_State* state, std::int32_t argument) {
    return lua_numbers::TruncateOneBased(state, argument);
}
NativeGaragePaletteGroup& group(std::int32_t index) { //004ceff8
    return *GameGarageVisualServices::Required().state.palette->groups.entries[index];
}
int getGroupCount(lua_State* state) { //004ceea8 ->004ceed4
    lua_pushnumber(state, static_cast<double>(
        GameGarageVisualServices::Required().state.palette->groups.count));
    return 1;
}
int getGroupName(lua_State* state) { //004ceee0: source allocator, copy then release
    const auto& name = group(paletteIndex(state, -1)).name;
    NativeScoreString copy;
    track_storage::CopyConstruct(copy, name);
    try { lua_pushstring(state, track_storage::Text(copy)); }
    catch (...) { track_storage::Release(copy); throw; }
    track_storage::Release(copy);
    return 1;
}
int getColorCount(lua_State* state) { //004cf008 ->004cf068
    lua_pushnumber(state, static_cast<double>(group(paletteIndex(state, -1)).colors->count));
    return 1;
}
std::uint32_t colorComponent(std::uint32_t storedSum) {
    // Native clamp works on unsigned IEEE754 bits of (component+1), including
    // negative and unordered inputs; it is not a float clamp or FISTP.
    if (storedSum >= 0x40000000u) return 255;
    if (storedSum <= 0x3f800000u) return 0;
    return (storedSum >> 15) & 255;
}
int getResultColor(lua_State* state) { //004cf07c
    const auto groupIndex = paletteIndex(state, -2);
    const auto colorIndex = paletteIndex(state, -1);
    const auto& preset = group(groupIndex).colors->entries[colorIndex]; //004cee84,stride34
    const auto& color = preset.specularColor;
    const auto biasedBits = [](float channel) {
        const float biased = channel + 1.0f;
        std::uint32_t bits;
        std::memcpy(&bits, &biased, sizeof bits);
        return bits;
    };
    const auto alphaBits = biasedBits(color.w);
    const auto redBits = biasedBits(color.x);
    const auto greenBits = biasedBits(color.y);
    const auto blueBits = biasedBits(color.z);
    const auto base = preset.packedColor;
    const auto sum = [](std::uint32_t first, std::uint32_t second) {
        const auto value = first + second;
        return value < 255 ? value : 255u;
    };
    const auto blue = sum(base & 255, colorComponent(blueBits));
    const auto green = sum((base >> 8) & 255, colorComponent(greenBits));
    const auto red = sum((base >> 16) & 255, colorComponent(redBits));
    const auto alpha = sum(base >> 24, colorComponent(alphaBits));
    dagor::script::pushColor(state, blue | (green << 8) | (red << 16) | (alpha << 24));
    return 1;
}
}
void RegisterGaragePaletteLua(lua_State* state) {
    using namespace dagor::script;
    ensureGlobalTable(state, "colorGroups", false);
    registerTableFunction(state, "colorGroups", "getGroupCount", &getGroupCount);
    registerTableFunction(state, "colorGroups", "getGroupName", &getGroupName);
    registerTableFunction(state, "colorGroups", "getColorCount", &getColorCount);
    registerTableFunction(state, "colorGroups", "getResultColor", &getResultColor);
}
}
