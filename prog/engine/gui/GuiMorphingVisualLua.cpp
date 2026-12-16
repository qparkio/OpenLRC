#include "GuiMorphingVisualLua.h"
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
int New(lua_State* s) {
    lua_remove(s, 1);
    pushOwnedGuiVisualLua(s, new GuiMorphingVisual(guiVisualLuaContext(s)));
    return 1;
}
int SetVisual0(lua_State* s) {
    auto* owner = readGuiMorphingVisualLua(s, 1);
    if (!owner) return luaL_error(s, "null GuiMorphingVisual");
    lua_remove(s, 1);
    owner->setVisual0(readGuiVisualLua(s, 1)); return 0;
}
int SetVisual1(lua_State* s) {
    auto* owner = readGuiMorphingVisualLua(s, 1);
    if (!owner) return luaL_error(s, "null GuiMorphingVisual");
    lua_remove(s, 1);
    owner->setVisual1(readGuiVisualLua(s, 1)); return 0;
}
void Replace(GuiVisual*& slot, GuiVisual* incoming) { // 0088E760: skip when equal, else delete the old one then store
    if (slot == incoming) return;
    if (slot) delete slot;
    slot = incoming;
}
// 0088E478: set the multiplier on the node, then on every descendant (children are stored as WidgetLayoutNode*).
void ApplyMultiplier(GuiVisual& visual, float value) {
    visual.setColorMultiplier(value);
    auto& node = visual.layout();
    auto* callback = visual.context().visualForLayout;
    if (!callback) throw std::logic_error("GuiMorphingVisual needs the visualForLayout host service");
    auto** children = reinterpret_cast<WidgetLayoutNode**>(node.children.data);
    for (std::int32_t at = node.children.count - 1; at >= 0; --at) { // native walks the child table backwards
        if (!children[at]) continue;
        auto* child = callback(visual.context().services, children[at]);
        if (!child) throw std::logic_error("host did not map a GuiMorphingVisual child");
        ApplyMultiplier(*child, value);
    }
}
}
GuiMorphingVisual::GuiMorphingVisual(GuiVisualLuaContext& context) : GuiVisual(context) {
    layout_.properties.virtualTable = 0x00a21108u;
}
GuiMorphingVisual::~GuiMorphingVisual() noexcept(false) {
    // 0088DE9C resets the vtable and destroys the widget part only: vis0/vis1 are never deleted here.
}
const char* GuiMorphingVisual::ClassName() const { return "GuiMorphingVisual"; }
void GuiMorphingVisual::setVisual0(GuiVisual* value) { Replace(vis0_, value); }
void GuiMorphingVisual::setVisual1(GuiVisual* value) { Replace(vis1_, value); }
void GuiMorphingVisual::update(const WidgetGeometryMetrics* metrics, const WidgetGeometryRectangle* parent) {
    GuiVisual::update(metrics, parent); // 005D9328 first
    if (vis0_) vis0_->update(metrics, &layout_.properties.geometry.rectangle); // native passes this+4
    if (vis1_) vis1_->update(metrics, &layout_.properties.geometry.rectangle);
}
void GuiMorphingVisual::drawSlot(GuiVisual* slot, float multiplier, void* drawingContext) {
    if (!slot) return;
    ApplyMultiplier(*slot, multiplier);
    slot->draw(drawingContext);
}
void GuiMorphingVisual::draw(void* drawingContext) {
    if (!alive()) throw std::logic_error("cannot draw deleted GuiMorphingVisual");
    const float t = activity_;
    // Native compares the float against the doubles 0.001 (009274A8) and 0.999 (009274B0); NaN takes the first branch.
    if (!(static_cast<double>(t) > 0.001)) drawSlot(vis0_, 1.0f, drawingContext);
    else if (!(static_cast<double>(t) < 0.999)) drawSlot(vis1_, 1.0f, drawingContext);
    else {
        drawSlot(vis0_, 1.0f - t, drawingContext);
        drawSlot(vis1_, t, drawingContext);
    }
    GuiVisual::draw(drawingContext); // 005D9594: ordinary children after the slots
}
WidgetLayoutNode* GuiMorphingVisual::findSlot(std::int32_t& id) const {
    auto* names = context_.visual.names;
    const auto* requested = names->Name(id);
    if (vis0_ && requested == names->Name(vis0_->layout().properties.nameId)) return &vis0_->layout();
    if (vis1_ && requested == names->Name(vis1_->layout().properties.nameId)) return &vis1_->layout();
    return nullptr;
}
WidgetLayoutNode* GuiMorphingVisual::find(std::int32_t& id) {
    if (!alive()) throw std::logic_error("cannot find in deleted GuiMorphingVisual");
    if (auto* slot = findSlot(id)) return slot;
    return GuiVisual::find(id); // 005D9700
}
WidgetLayoutNode* GuiMorphingVisual::require(std::int32_t& id) {
    if (!alive()) throw std::logic_error("cannot require in deleted GuiMorphingVisual");
    if (auto* slot = findSlot(id)) return slot;
    return GuiVisual::require(id); // 005D9770
}
GuiMorphingVisual* readGuiMorphingVisualLua(lua_State* s, int index) {
    auto* visual = readGuiVisualLua(s, index);
    if (!visual) return nullptr;
    auto* result = dynamic_cast<GuiMorphingVisual*>(visual);
    if (!result) luaL_typerror(s, index, "GuiMorphingVisual");
    return result;
}
int registerGuiMorphingVisualLuaBindings(lua_State* s) {
    registerGuiVisualLuaClass(s, "GuiMorphingVisual", "GuiVisual", New);
    lua_getglobal(s, "GuiMorphingVisual");
    lua_pushliteral(s, "setVisual0"); lua_pushcfunction(s, SetVisual0); lua_settable(s, -3);
    lua_pushliteral(s, "setVisual1"); lua_pushcfunction(s, SetVisual1); lua_settable(s, -3);
    lua_pop(s, 1); return 0;
}
}
