#include "StdGuiBoxVisualLua.h"
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
using dagor::script::PropertyAccess;
using dagor::script::PropertyType;
class BoxProperties final : public foundation::DObject, public PropertyAccess {
public:
    BoxProperties(StdGuiBoxVisual& owner, PropertyAccess& base) : DObject(owner.context().visual.objects), owner_(owner), base_(base) {}
    const char* ClassName() const override { return "PropertiesAccess"; }
    int count() const override { return 8; }
    PropertyType type(int i) const override { return i == 5 || i == 6 ? PropertyType::Color : i == 7 ? PropertyType::Real : base_.type(i); }
    const char* name(int i) const override { return i == 5 ? "backColor" : i == 6 ? "borderColor" : i == 7 ? "borderThickness" : base_.name(i); }
    bool getBoolean(int i) const override { return base_.getBoolean(i); }
    bool setBoolean(int i, bool v) override { return base_.setBoolean(i, v); }
    const char* getString(int i) const override { return base_.getString(i); }
    bool setString(int i, const char* v) override { return base_.setString(i, v); }
    PropertyAccess* getObject(int i) const override { return base_.getObject(i); }
    float getReal(int i) const override {
        if (i != 7) throw std::out_of_range("box real property");
        return owner_.borderThickness;
    }
    bool setReal(int i, float v) override { if (i != 7) return false; owner_.borderThickness = v; return true; }
    std::uint32_t getColor(int i) const override {
        if (i == 5) return owner_.backColor;
        if (i == 6) return owner_.borderColor;
        throw std::out_of_range("box color property");
    }
    bool setColor(int i, std::uint32_t v) override {
        if (i == 5) owner_.backColor = v;
        else if (i == 6) owner_.borderColor = v;
        else return false;
        return true;
    }
private:
    StdGuiBoxVisual& owner_;
    PropertyAccess& base_;
};
int New(lua_State* s) {
    lua_remove(s, 1);
    auto* value = new StdGuiBoxVisual(guiVisualLuaContext(s));
    pushOwnedGuiVisualLua(s, value); return 1;
}
}
StdGuiBoxVisual::StdGuiBoxVisual(GuiVisualLuaContext& context) : GuiVisual(context) { layout_.properties.virtualTable = 0x9e9060; }
StdGuiBoxVisual::~StdGuiBoxVisual() noexcept(false) = default;
const char* StdGuiBoxVisual::ClassName() const { return "StdGuiBoxVisual"; }
PropertyAccess& StdGuiBoxVisual::properties() {
    if (!alive()) throw std::logic_error("deleted StdGuiBoxVisual properties");
    if (!boxProperties_.get()) { auto* descriptor = new BoxProperties(*this, GuiVisual::properties()); boxProperties_.reset(descriptor, descriptor); }
    return *boxProperties_.get();
}
void StdGuiBoxVisual::draw(void* drawingContext) {
    if (!alive()) throw std::logic_error("cannot draw deleted StdGuiBoxVisual");
    if (layout_.properties.flags & 1u) return;
    if (!context_.drawBox) throw std::logic_error("StdGuiBoxVisual box renderer is not bound");
    context_.drawBox(context_.services, layout_.properties.geometry.rectangle, backColor, borderColor, borderThickness);
    GuiVisual::draw(drawingContext);
}
StdGuiBoxVisual* readStdGuiBoxVisualLua(lua_State* s, int i) {
    auto* value = readGuiVisualLua(s, i);
    if (!value) return nullptr;
    auto* box = dynamic_cast<StdGuiBoxVisual*>(value);
    if (!box) luaL_typerror(s, i, "StdGuiBoxVisual");
    return box;
}
int registerStdGuiBoxVisualLuaBindings(lua_State* s) { registerGuiVisualLuaClass(s, "StdGuiBoxVisual", "GuiVisual", New); return 0; }
int registerStdGuiBoxVisualLuaBindings(lua_State* s, GuiVisualLuaContext& c) { bindGuiVisualLuaContext(s, c); return registerStdGuiBoxVisualLuaBindings(s); }
}
