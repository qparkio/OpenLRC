#include "GuiHLSwitchVisualLua.h"
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
int New(lua_State* s) {
    lua_remove(s, 1);
    pushOwnedGuiVisualLua(s, new GuiHLSwitchVisual(guiVisualLuaContext(s)));
    return 1;
}
int Normal(lua_State* s) {
    auto* owner = readGuiHLSwitchVisualLua(s, 1);
    if (!owner) return luaL_error(s, "null GuiHLSwitchVisual");
    lua_remove(s, 1);
    owner->setNormalVisual(readGuiVisualLua(s, 1)); return 0;
}
int Hilighted(lua_State* s) {
    auto* owner = readGuiHLSwitchVisualLua(s, 1);
    if (!owner) return luaL_error(s, "null GuiHLSwitchVisual");
    lua_remove(s, 1);
    owner->setHilightedVisual(readGuiVisualLua(s, 1)); return 0;
}
void Replace(GuiVisual*& slot, GuiVisual* incoming) {
    if (slot == incoming) return;
    if (slot) delete slot;
    slot = incoming;
}
}
GuiHLSwitchVisual::GuiHLSwitchVisual(GuiVisualLuaContext& context) : GuiVisual(context) {
    // Native extended base 005D995C shares this geometry/tree initialization.
    layout_.properties.virtualTable = 0x009e9120;
}
GuiHLSwitchVisual::~GuiHLSwitchVisual() noexcept(false) {
    if (normal_) { delete normal_; normal_ = nullptr; }
    if (hilighted_) { delete hilighted_; hilighted_ = nullptr; }
}
const char* GuiHLSwitchVisual::ClassName() const { return "GuiHLSwitchVisual"; }
void GuiHLSwitchVisual::setNormalVisual(GuiVisual* value) { Replace(normal_, value); }
void GuiHLSwitchVisual::setHilightedVisual(GuiVisual* value) { Replace(hilighted_, value); }
GuiVisual* GuiHLSwitchVisual::selected() const noexcept {
    auto* preferred = layout_.properties.flags & 4u ? hilighted_ : normal_;
    return preferred ? preferred : (layout_.properties.flags & 4u ? normal_ : hilighted_);
}
void GuiHLSwitchVisual::update(const WidgetGeometryMetrics* metrics, const WidgetGeometryRectangle* parent) {
    GuiVisual::update(metrics, parent); // ordinary children before selected slot
    if (auto* value = selected()) value->update(metrics, &layout_.properties.geometry.rectangle);
}
void GuiHLSwitchVisual::draw(void* drawingContext) {
    if (!alive()) throw std::logic_error("cannot draw deleted GuiHLSwitchVisual");
    if (auto* value = selected()) value->draw(drawingContext);
    GuiVisual::draw(drawingContext); // selected slot precedes ordinary children
}
WidgetLayoutNode* GuiHLSwitchVisual::findSlot(std::int32_t& id) const {
    auto* names = context_.visual.names;
    const auto* requested = names->Name(id);
    if (normal_ && requested == names->Name(normal_->layout().properties.nameId)) return &normal_->layout();
    if (hilighted_ && requested == names->Name(hilighted_->layout().properties.nameId)) return &hilighted_->layout();
    return nullptr;
}
WidgetLayoutNode* GuiHLSwitchVisual::find(std::int32_t& id) {
    if (!alive()) throw std::logic_error("cannot find in deleted GuiHLSwitchVisual");
    if (auto* slot = findSlot(id)) return slot;
    return GuiVisual::find(id);
}
WidgetLayoutNode* GuiHLSwitchVisual::require(std::int32_t& id) {
    if (!alive()) throw std::logic_error("cannot require in deleted GuiHLSwitchVisual");
    if (auto* slot = findSlot(id)) return slot;
    return GuiVisual::require(id); // original 005E7698 falls through to 005D9770
}
GuiHLSwitchVisual* readGuiHLSwitchVisualLua(lua_State* s, int index) {
    auto* visual = readGuiVisualLua(s, index);
    if (!visual) return nullptr;
    auto* result = dynamic_cast<GuiHLSwitchVisual*>(visual);
    if (!result) luaL_typerror(s, index, "GuiHLSwitchVisual");
    return result;
}
int registerGuiHLSwitchVisualLuaBindings(lua_State* s) {
    registerGuiVisualLuaClass(s, "GuiHLSwitchVisual", "GuiVisual", New);
    lua_getglobal(s, "GuiHLSwitchVisual");
    lua_pushliteral(s, "setNormalVisual"); lua_pushcfunction(s, Normal); lua_settable(s, -3);
    lua_pushliteral(s, "setHilightedVisual"); lua_pushcfunction(s, Hilighted); lua_settable(s, -3);
    lua_pop(s, 1); return 0;
}
int registerGuiHLSwitchVisualLuaBindings(lua_State* s, GuiVisualLuaContext& context) {
    bindGuiVisualLuaContext(s, context); return registerGuiHLSwitchVisualLuaBindings(s);
}
}
