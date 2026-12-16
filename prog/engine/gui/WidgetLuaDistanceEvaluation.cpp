#include "WidgetLuaDistanceEvaluation.h"
#include "WidgetLuaDistanceArithmetic.h"
#include "../ScriptSys/LuaUserdata.h"

#include <stdexcept>

extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::gui {
namespace {

void* FindDistanceStorage(lua_State* state, WidgetLuaDistanceContext& context) {
    if (lua_isnil(state, 1)) {
        return nullptr;
    }

    void* storage = nullptr;
    {
        // Native materializes and frees the expected type name even on a
        // direct match. Its captured allocator stays with this String.
        foundation::StringBuffer expected(*context.strings);
        expected.Assign("GuiDistance");
        storage = luaL_checkudata(state, 1, expected.CStr());
    }
    if (storage) {
        return storage;
    }

    if (lua_getmetatable(state, 1)) {
        lua_pushliteral(state, "__name");
        lua_gettable(state, -2);
        foundation::StringBuffer actualName(*context.strings);
        actualName.Assign("");
        if (lua_type(state, -1) != LUA_TNIL) {
            actualName.Assign(lua_tostring(state, -1));
        }
        lua_pop(state, 2);
        if (actualName.Length() != 0) {
            // This generated traversal is also native 005D5EA8. Reuse the
            // recovered allocator-aware LuaUserdata algorithm, preserving
            // recursive __parent reads and stack restoration.
            storage = dagor::script::findUserdata(state, 1,
                actualName.CStr(), context.strings);
        }
    }
    if (storage) {
        return storage;
    }

    foundation::StringBuffer expected(*context.strings);
    expected.Assign("GuiDistance");
    luaL_typerror(state, 1, expected.CStr());
    // Native continues with null after an unexpectedly returning error API.
    // The real Lua API longjmps; returning is outside the successful contract.
    throw std::runtime_error("Lua type error unexpectedly returned");
}

const WidgetGeometryExpression& RequireExpression(void* storage) {
    if (!storage) {
        throw std::invalid_argument("native nil GuiDistance dereference boundary");
    }
    auto* expression = *static_cast<WidgetGeometryExpression**>(storage);
    if (!expression) {
        throw std::invalid_argument("native null GuiDistance object boundary");
    }
    return *expression;
}

} // namespace

int EvaluateWidgetLuaHorizontal(WidgetEventFallbackRecord& widget,
    lua_State* state, WidgetLuaDistanceContext& context) {
    const auto& expression = RequireExpression(FindDistanceStorage(state, context));
    const auto* parent = widget.parent ? &widget.parent->geometry.rectangle : nullptr;
    lua_pushnumber(state, distance_arithmetic::Evaluate(expression, widget.metrics, parent));
    return 1;
}

int EvaluateWidgetLuaVertical(WidgetEventFallbackRecord& widget,
    lua_State* state, WidgetLuaDistanceContext& context) {
    const auto& expression = RequireExpression(FindDistanceStorage(state, context));
    const auto* parent = widget.parent ? &widget.parent->geometry.rectangle : nullptr;
    lua_pushnumber(state, distance_arithmetic::Evaluate(expression, widget.metrics, parent));
    return 1;
}

} // namespace lrc::gui
