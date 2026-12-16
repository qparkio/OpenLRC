#include "GameSavedProfilesLua.h"
#include "game/GameSavedProfiles.h"
#include "game/GameTrackStorage.h"
#include "ScriptSys/ScriptRuntime.h"

namespace lrc::game {
namespace {
//0052c064/0052c0fc subtract one from the live lua_tonumber ST0 result. Both
// original qword constants008fc4d8/008fc4e0 are -1.0. There is no binary32
// store before FISTP; only these two callbacks temporarily select truncation.
std::int32_t selectedArgument(lua_State* state) {
    const double minusOne = -1.0;
    std::uint16_t saved, truncating;
    std::int32_t result;
    __asm {
        push 1
        push state
        call lua_tonumber
        add esp, 8
        fadd minusOne
        fnstcw saved
    }
    truncating = saved | 0x0c00;
    __asm {
        fldcw truncating
        fistp result
        fldcw saved
    }
    return result;
}
//0052bfb4 instead stores binary32 and converts with the caller's existing
// x87 rounding mode. Preserve its DEC after conversion, including wrapping.
std::int32_t nameArgument(lua_State* state) {
    float value;
    std::int32_t index;
    __asm {
        push 1
        push state
        call lua_tonumber
        add esp, 8
        fstp value
        fld value
        fistp index
    }
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(index) - 1u);
}
std::int32_t oneBased(std::int32_t index) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u);
}
int getCount(lua_State* state) { //0052bf94
    const auto count = NativeSavedProfileOwner().records.count;
    lua_pushnumber(state, static_cast<double>(count));
    return 1;
}
int getName(lua_State* state) { //0052bfb4
    const auto index = lua_gettop(state) > 0
        ? nameArgument(state) : NativeSavedProfileOwner().SelectedIndex();
    const auto* profile = NativeSavedProfileOwner().At(index);
    lua_pushstring(state, profile ? track_storage::Text(profile->name) : "");
    return 1;
}
int getCurrent(lua_State* state) { //0052c030
    lua_pushnumber(state, static_cast<double>(oneBased(NativeSavedProfileOwner().SelectedIndex())));
    return 1;
}
int setCurrent(lua_State* state) { //0052c064
    auto& owner = NativeSavedProfileOwner();
    owner.Select(selectedArgument(state));
    return 0;
}
int createProfile(lua_State* state) { //0052c0b8
    auto& owner = NativeSavedProfileOwner();
    auto* profile = owner.Create(lua_tostring(state, 1), 1);
    if (profile && profile->IsNew()) profile->Save();
    return 0;
}
int deleteProfile(lua_State* state) { //0052c0fc
    auto& owner = NativeSavedProfileOwner();
    owner.Remove(selectedArgument(state));
    return 0;
}
int saveProfile(lua_State*) { //0052c150
    NativeSavedProfileOwner().SetEnabled(1);
    NativeSavedProfileOwner().Save(0);
    return 0;
}
int isNew(lua_State* state) { //0052c170: current record is required by native
    lua_pushboolean(state, NativeSavedProfileOwner().Current()->IsNew());
    return 1;
}
int getIndex(lua_State* state) { //0052c19c: reads the last Lua argument
    auto& owner = NativeSavedProfileOwner();
    const auto index = owner.Find(lua_tostring(state, -1));
    lua_pushnumber(state, static_cast<double>(oneBased(index)));
    return 1;
}
int invalidate(lua_State*) { //00534888
    NativeSavedProfileOwner().SetEnabled(1);
    return 0;
}
}

void RegisterSavedProfilesLua(lua_State* state) {
    using namespace dagor::script;
    ensureGlobalTable(state, "profile", false);
    struct Entry { const char* name; lua_CFunction callback; };
    const Entry entries[] = {
        {"getCount", &getCount}, {"getName", &getName},
        {"getCurrent", &getCurrent}, {"setCurrent", &setCurrent},
        {"create", &createProfile}, {"delete", &deleteProfile},
        {"save", &saveProfile}, {"isNew", &isNew},
        {"getIndex", &getIndex}, {"invalidate", &invalidate},
    };
    for (const auto& entry : entries)
        registerTableFunction(state, "profile", entry.name, entry.callback);
}
}
