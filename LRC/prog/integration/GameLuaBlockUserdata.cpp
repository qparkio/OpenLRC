#include "GameLuaBlockUserdata.h"
#include "GameFoundationBridge.h"
#include "GameLuaDataBlock.h"
#include "GameLuaNumbers.h"
#include "ScriptSys/LuaMathValues.h"
#include "ScriptSys/LuaUserdata.h"
#include <cstring>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::game {
namespace {
constexpr char blockType[] = "DataBlock"; //009ee7a4

bool validName(const char* name) noexcept {
    for (const auto* byte = reinterpret_cast<const unsigned char*>(name); *byte; ++byte) {
        const auto c = *byte;
        if (c != '_' && !(c >= 'a' && c <= 'z') && !(c >= 'A' && c <= 'Z') &&
            !(c >= '0' && c <= '9')) return false;
    }
    return true; //native also accepts the empty name
}
foundation::DataBlock* pointedBlock(lua_State* state, std::int32_t argument) {
    //006133a4 returns the userdata storage. Native callbacks dereference it
    // directly and do not first validate a metatable or a non-null storage.
    return *static_cast<foundation::DataBlock**>(lua_touserdata(state, argument));
}
int equalBlocks(lua_State* state) { //00615abc, shared pointer-userdata equality
    const auto* first = static_cast<void**>(lua_touserdata(state, 1));
    const auto* second = static_cast<void**>(lua_touserdata(state, 2));
    lua_pushboolean(state, first == second || (first && second && *first == *second));
    return 1;
}
int readBlock(lua_State* state) { //00614d20
    auto* block = pointedBlock(state, 1);
    if (!block) return 0;
    if (lua_type(state, 2) == LUA_TNUMBER) {
        //ST0 -> float32 -> FISTP using the current CW -> DEC, not truncation.
        PushBorrowedDataBlock(state, block->GetBlock(lua_numbers::RoundedFloatOneBased(state, 2)));
        return 1;
    }
    const auto nameId = block->FindName(lua_tostring(state, 2));
    const auto parameter = block->FindNextParam(nameId, -1);
    if (parameter >= 0) {
        switch (block->GetParamType(parameter)) {
        case foundation::ParamType::String: lua_pushstring(state, block->GetStr(parameter)); break;
        case foundation::ParamType::Int: lua_pushnumber(state, static_cast<double>(block->GetInt(parameter))); break;
        case foundation::ParamType::Real: lua_pushnumber(state, static_cast<double>(block->GetReal(parameter))); break;
        case foundation::ParamType::Bool: lua_pushboolean(state, block->GetBool(parameter)); break;
        case foundation::ParamType::Point3: {
            const auto value = block->GetPoint3(parameter);
            dagor::script::pushVector3(state, {value.x, value.y, value.z});
            break;
        }
        case foundation::ParamType::Color: {
            const auto color = block->GetColor(parameter);
            std::uint32_t word;
            std::memcpy(&word, &color, 4);
            dagor::script::pushColor(state, word);
            break;
        }
        default: lua_pushnil(state); break;
        }
        return 1;
    }
    //Native performs the Lua key conversion and name lookup a second time.
    const auto childName = block->FindName(lua_tostring(state, 2));
    PushBorrowedDataBlock(state,
        const_cast<foundation::DataBlock*>(block->FindNextBlock(childName, -1)));
    return 1;
}
int writeBlock(lua_State* state) { //00614f84
    auto* block = pointedBlock(state, 1);
    if (!block) {
        luaL_error(state, "NULL DataBlock in userdata");
        return 0;
    }
    const auto* name = lua_tostring(state, 2);
    if (!name) {
        luaL_error(state, "invalid DataBlock index (on set) of type %s",
                   lua_typename(state, lua_type(state, 2)));
        return 0;
    }
    if (!validName(name)) {
        luaL_error(state, "invalid DataBlock name '%s'", name);
        return 0;
    }
    const auto type = lua_type(state, 3);
    auto* source = static_cast<foundation::DataBlock**>(luaL_checkudata(state, 3, blockType));
    if (type == LUA_TTABLE) {
        //Remove all child matches before constructing a replacement. Existing
        //parameters of the same name survive this table assignment.
        block->RemoveBlocks(name);
        auto& child = block->GetOrAddBlock(name);
        if (lua_type(state, 3) == LUA_TTABLE) ReadDataBlockTable(child, state, 3);
        return 0;
    }
    if (source && *source) {
        block->RemoveBlocks(name);
        AddGameDataBlockCopy(*block, **source, name); //0068097c
        return 0;
    }
    switch (type) {
    case LUA_TNIL:
        block->RemoveBlocks(name);
        block->RemoveParams(name);
        break;
    case LUA_TNUMBER:
        block->RemoveParams(name);
        block->SetReal(name, static_cast<float>(lua_tonumber(state, 3)));
        break;
    case LUA_TSTRING:
        block->RemoveParams(name);
        block->SetStr(name, lua_tostring(state, 3));
        break;
    case LUA_TBOOLEAN:
        block->RemoveParams(name);
        block->SetBool(name, lua_toboolean(state, 3) != 0);
        break;
    default:
        //The scalar branch tries Vector3 first, Color second. The table codec
        //has the inverse order and keeps its own observed conversion rules.
        if (dagor::script::findUserdata(state, 3, "Vector3")) {
            block->RemoveParams(name);
            const auto value = dagor::script::readVector3(state, 3);
            block->SetPoint3(name, {value.x, value.y, value.z});
        } else if (dagor::script::findUserdata(state, 3, "Color")) {
            block->RemoveParams(name);
            const auto word = dagor::script::readColor(state, 3);
            foundation::Color32 color;
            std::memcpy(&color, &word, 4);
            block->SetColor(name, color);
        } else luaL_error(state, "unknown value set to DataBlock %s.%s", block->BlockName(), name);
        break;
    }
    return 0;
}
void setFunction(lua_State* state, const char* name, std::size_t bytes, lua_CFunction function) {
    lua_pushlstring(state, name, bytes);
    lua_pushcfunction(state, function);
    lua_settable(state, -3);
}
}

void PushBorrowedDataBlock(lua_State* state, foundation::DataBlock* block) { //00614ec4
    if (!block) { lua_pushnil(state); return; }
    *static_cast<foundation::DataBlock**>(lua_newuserdata(state, 4)) = block;
    if (luaL_newmetatable(state, blockType)) {
        setFunction(state, "__eq", 4, equalBlocks);
        setFunction(state, "__index", 7, readBlock);
        setFunction(state, "__newindex", 10, writeBlock);
    }
    lua_setmetatable(state, -2);
}
}
