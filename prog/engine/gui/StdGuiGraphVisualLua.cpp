#include "StdGuiGraphVisualLua.h"
#include "../ScriptSys/LuaMathValues.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::gui {
namespace {
int New(lua_State* s) {
    lua_remove(s, 1);
    pushOwnedGuiVisualLua(s, new StdGuiGraphVisual(guiVisualLuaContext(s)));
    return 1;
}
GuiGraph& graphForMethod(lua_State* s) {
    return readStdGuiGraphVisualLua(s, 1)->graph;
}
int setLineThickness(lua_State* s) {
    const auto value = static_cast<float>(luaL_checknumber(s, 2));
    graphForMethod(s).thickness = value >= 0 && std::isfinite(value) ? value : 1.0f;
    return 0;
}
int setLineColor(lua_State* s) {
    graphForMethod(s).color = dagor::script::readColor(s, 2);
    return 0;
}
int setTopValue(lua_State* s) {
    graphForMethod(s).topValue = static_cast<float>(luaL_checknumber(s, 2));
    return 0;
}
}

// 005E29B8. Average each horizontal bucket, including the final partial
// bucket. With no explicit range the peak occupies 95% of the graph.
void GuiGraph::normalizedColumns(int width, std::vector<float>& values) const {
    values.clear();
    if (width <= 0 || samples.empty()) return;
    float peak = topValue;
    if (!(peak > 0) || !std::isfinite(peak)) {
        peak = 0;
        for (auto v : samples) if (std::isfinite(v)) peak = std::max(peak, v);
        peak /= 0.95f;
    }
    const auto count = samples.size();
    values.reserve(width);
    for (int x = 0; x < width; ++x) {
        const auto first = std::uint64_t(x) * count / width;
        const auto last = std::max(first + 1, std::uint64_t(x + 1) * count / width);
        double total = 0;
        for (auto i = first; i < last; ++i) {
            const auto v = samples[static_cast<std::size_t>(i)];
            if (std::isfinite(v)) total += v;
        }
        const double value = peak > 0 ? total / (last - first) / peak : 0;
        values.push_back(static_cast<float>(std::clamp(value, 0.0, 1.0)));
    }
}

StdGuiGraphVisual::StdGuiGraphVisual(GuiVisualLuaContext& context) : GuiVisual(context) {
    layout_.properties.virtualTable = 0x9e8640;
}
const char* StdGuiGraphVisual::ClassName() const { return "StdGuiGraphVisual"; }
void StdGuiGraphVisual::draw(void* drawingContext) {
    if (!alive()) throw std::logic_error("cannot draw deleted StdGuiGraphVisual");
    if (layout_.properties.flags & 1u) return;
    if (!graph.samples.empty()) {
        if (!context_.drawGraph) throw std::logic_error("StdGuiGraphVisual renderer is not bound");
        context_.drawGraph(context_.services, layout_.properties.geometry.rectangle, graph);
    }
    GuiVisual::draw(drawingContext);
}
StdGuiGraphVisual* readStdGuiGraphVisualLua(lua_State* s, int i) {
    auto* visual = dynamic_cast<StdGuiGraphVisual*>(readGuiVisualLua(s, i));
    if (!visual || !visual->alive()) luaL_typerror(s, i, "StdGuiGraphVisual");
    return visual;
}
int registerStdGuiGraphVisualLuaBindings(lua_State* s) {
    registerGuiVisualLuaClass(s, "StdGuiGraphVisual", "GuiVisual", New);
    lua_getglobal(s, "StdGuiGraphVisual");
    const auto add = [s](const char* name, lua_CFunction method) {
        lua_pushstring(s, name);
        lua_pushcfunction(s, method);
        lua_settable(s, -3);
    };
    add("setLineThickness", setLineThickness);
    add("setLineColor", setLineColor);
    add("setTopValue", setTopValue);
    lua_pop(s, 1);
    return 0;
}
}
