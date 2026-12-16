#include "GameLuaDataBlock.h"
#include "ScriptSys/LuaMathValues.h"
#include "ScriptSys/LuaUserdata.h"
#include <cstring>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::game {
bool ReadDataBlockTable(foundation::DataBlock& block, lua_State* state, std::int32_t table) {
    if (table < 0) table += lua_gettop(state) + 1;
    if (lua_type(state, table) != LUA_TTABLE) return false;
    luaL_checkstack(state, 2, "create_datablock_from_lua_table");
    bool complete = true;
    lua_pushnil(state);
    while (lua_next(state, table)) {
        const auto keyType = lua_type(state, -2);
        if (keyType == LUA_TSTRING || keyType == LUA_TNUMBER) {
            // lua_tostring may change a numeric key on the actual Lua stack.
            // Preserve that effect before the next lua_next invocation.
            const auto* name = lua_tostring(state, -2);
            bool validName = true;
            for (const auto* byte = reinterpret_cast<const unsigned char*>(name); *byte; ++byte) {
                const auto c = *byte;
                if (c != '_' && !(c >= 'a' && c <= 'z') && !(c >= 'A' && c <= 'Z') &&
                    !(c >= '0' && c <= '9')) { validName = false; break; }
            }
            if (!validName) complete = false;
            else if (dagor::script::findUserdata(state, -1, "Color")) {
                const auto word = dagor::script::readColor(state, -1);
                foundation::Color32 color;
                std::memcpy(&color, &word, sizeof(color));
                block.SetColor(name, color);
            } else if (dagor::script::findUserdata(state, -1, "Vector3")) {
                const auto value = dagor::script::readVector3(state, -1);
                block.SetPoint3(name, {value.x, value.y, value.z});
            } else {
                const auto type = lua_type(state, -1);
                switch (type) {
                case LUA_TNUMBER: block.SetReal(name, static_cast<float>(lua_tonumber(state, -1))); break;
                case LUA_TSTRING: block.SetStr(name, lua_tostring(state, -1)); break;
                case LUA_TNIL:
                case LUA_TBOOLEAN: block.SetBool(name, lua_toboolean(state, -1) != 0); break;
                case LUA_TTABLE: {
                    auto& child = block.GetOrAddBlock(name);
                    const bool childComplete = ReadDataBlockTable(child, state, -1);
                    complete = childComplete && complete;
                    break;
                }
                default: complete = false; break;
                }
            }
        }
        lua_pop(state, 1);
    }
    return complete;
}

bool PushDataBlockTable(lua_State* state, const foundation::DataBlock& block) {
    luaL_checkstack(state, 3, "lua_push_datablock_table"); // 00613d60
    lua_newtable(state);
    bool complete = true;
    const auto parameters = block.ParamCount();
    for (std::int32_t index = 0; index < parameters; ++index) {
        lua_pushstring(state, block.ParamName(index));
        bool supported = true;
        switch (block.GetParamType(index)) {
        case foundation::ParamType::String:
            lua_pushstring(state, block.GetStr(index));
            break;
        case foundation::ParamType::Bool:
            lua_pushboolean(state, block.GetBool(index));
            break;
        case foundation::ParamType::Int:
            lua_pushnumber(state, static_cast<double>(block.GetInt(index)));
            break;
        case foundation::ParamType::Real:
            lua_pushnumber(state, static_cast<double>(block.GetReal(index)));
            break;
        case foundation::ParamType::Point3: {
            const auto value = block.GetPoint3(index);
            dagor::script::pushVector3(state, {value.x, value.y, value.z});
            break;
        }
        case foundation::ParamType::Color: {
            const auto value = block.GetColor(index);
            std::uint32_t word;
            std::memcpy(&word, &value, sizeof(word));
            dagor::script::pushColor(state, word);
            break;
        }
        default:
            supported = false;
            complete = false;
            break;
        }
        if (supported) lua_settable(state, -3);
        else lua_settop(state, -2); // discard only the unsupported key
    }
    const auto children = block.BlockCount();
    for (std::int32_t index = 0; index < children; ++index) {
        const auto* child = block.GetBlock(index);
        if (!child) continue;
        lua_pushstring(state, child->BlockName());
        const bool childComplete = PushDataBlockTable(state, *child);
        complete = childComplete && complete;
        lua_settable(state, -3);
    }
    return complete;
}
}
