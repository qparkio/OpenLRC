#include "GuiTextureTextVisualLua.h"
#include "GuiDistanceLua.h"
#include "StdGuiPictureVisualLua.h"
#include <cmath>
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
using dagor::script::PropertyAccess;
using dagor::script::PropertyType;
class SpacingProperties final : public foundation::DObject, public PropertyAccess {
public:
    SpacingProperties(GuiTextureTextVisual& owner) : DObject(owner.context().visual.objects), value_(owner.spacing) {}
    const char* ClassName() const override { return "PropertiesAccess"; }
    int count() const override { return 7; }
    PropertyType type(int i) const override { return i >= 0 && i < 7 ? PropertyType::Real : PropertyType::Missing; }
    const char* name(int i) const override { return i >= 0 && i < 7 ? GuiDistanceFields[i].name : nullptr; }
    float getReal(int i) const override {
        if (i < 0 || i >= 7) throw std::out_of_range("spacing property");
        return value_.*GuiDistanceFields[i].member;
    }
    bool setReal(int i, float v) override {
        if (i < 0 || i >= 7) return false;
        value_.*GuiDistanceFields[i].member = v; return true;
    }
private:
    WidgetGeometryExpression& value_;
};
class TextureTextProperties final : public foundation::DObject, public PropertyAccess {
public:
    TextureTextProperties(GuiTextureTextVisual& owner, PropertyAccess& base)
        : DObject(owner.context().visual.objects), owner_(owner), base_(base) {}
    const char* ClassName() const override { return "PropertiesAccess"; }
    int count() const override { return 11; }
    PropertyType type(int i) const override {
        if (i < 5) return base_.type(i);
        switch (i) {
        case 5: return PropertyType::Color;
        case 6: return PropertyType::Object;
        case 7: case 8: return PropertyType::String;
        case 9: case 10: return PropertyType::Real;
        default: return PropertyType::Missing;
        }
    }
    const char* name(int i) const override {
        static constexpr const char* names[]{"textColor", "spacing", "text", "font", "alignX", "alignY"};
        return i < 5 ? base_.name(i) : i < 11 ? names[i - 5] : nullptr;
    }
    bool getBoolean(int i) const override { return base_.getBoolean(i); }
    bool setBoolean(int i, bool v) override { return base_.setBoolean(i, v); }
    const char* getString(int i) const override {
        if (i == 7) return owner_.text.c_str();
        if (i == 8) return owner_.fontName().c_str();
        return base_.getString(i);
    }
    bool setString(int i, const char* v) override {
        if (i == 7) { owner_.text = v ? v : ""; return true; }
        if (i == 8) { owner_.setFontName(v ? v : ""); return true; }
        return base_.setString(i, v);
    }
    std::uint32_t getColor(int i) const override { return i == 5 ? owner_.textColor : base_.getColor(i); }
    bool setColor(int i, std::uint32_t v) override {
        if (i != 5) return base_.setColor(i, v);
        owner_.textColor = v; return true;
    }
    float getReal(int i) const override {
        if (i == 9) return owner_.alignX;
        if (i == 10) return owner_.alignY;
        return base_.getReal(i);
    }
    bool setReal(int i, float v) override {
        if (i == 9) owner_.alignX = v;
        else if (i == 10) owner_.alignY = v;
        else return base_.setReal(i, v);
        return true;
    }
    PropertyAccess* getObject(int i) const override {
        if (i != 6) return base_.getObject(i);
        if (!spacing_.get()) { auto* d = new SpacingProperties(owner_); spacing_.reset(d, d); }
        return spacing_.get();
    }
private:
    GuiTextureTextVisual& owner_;
    PropertyAccess& base_;
    mutable dagor::script::PropertyCache spacing_;
};
int New(lua_State* s) {
    lua_remove(s, 1);
    auto& pictures = guiPictureLuaContext(s);
    pushOwnedGuiVisualLua(s, new GuiTextureTextVisual(guiVisualLuaContext(s), pictures.resources, pictures.drawing));
    return 1;
}
}
GuiTextureTextVisual::GuiTextureTextVisual(GuiVisualLuaContext& context, GuiPictureResources& resources, GuiPictureDrawing& drawing)
    : GuiVisual(context), resources_(resources), drawing_(drawing) {
    layout_.properties.virtualTable = 0x00a20d0cu;
    spacing.opaque00 = 0x009e7ac0;
}
GuiTextureTextVisual::~GuiTextureTextVisual() noexcept(false) = default;
const char* GuiTextureTextVisual::ClassName() const { return "GuiTextureTextVisual"; }
PropertyAccess& GuiTextureTextVisual::properties() {
    if (!alive()) throw std::logic_error("deleted GuiTextureTextVisual properties");
    if (!textProperties_.get()) {
        auto* d = new TextureTextProperties(*this, GuiVisual::properties());
        textProperties_.reset(d, d);
    }
    return *textProperties_.get();
}
void GuiTextureTextVisual::setFontName(const char* name) {
    fontName_ = name;
    font_ = findGuiBitmapFont(name);
    if (!font_) font_ = findGuiBitmapFont("default");
}
void GuiTextureTextVisual::update(const WidgetGeometryMetrics* metrics, const WidgetGeometryRectangle* parent) {
    GuiVisual::update(metrics, parent);
    glyphs_.clear();
    if (text.empty() || !font_) return;
    const auto& rect = layout_.properties.geometry.rectangle;
    const float defW = static_cast<float>(EvaluateWidgetHorizontal(font_->defWidth, metrics, &rect));
    const float defH = static_cast<float>(EvaluateWidgetVertical(font_->defHeight, metrics, &rect));
    const float gap = static_cast<float>(EvaluateWidgetHorizontal(font_->spacing, metrics, &rect)) +
                      static_cast<float>(EvaluateWidgetHorizontal(spacing, metrics, &rect));
    const float advance = defW + gap;
    textWidth_ = static_cast<float>(text.size()) * advance;
    textHeight_ = defH;
    float x = std::floor(rect.x + (alignX + 1.0f) * 0.5f * (rect.width - textWidth_) + 0.5f);
    const float y = std::floor(rect.y + (alignY + 1.0f) * 0.5f * (rect.height - defH) + 0.5f);
    glyphs_.reserve(text.size());
    for (unsigned char ch : text) { // TL, BL, BR, TR
        glyphs_.push_back({{{x, y}, {x, y + defH}, {x + defW, y + defH}, {x + defW, y}}, ch});
        x += advance;
    }
}
void GuiTextureTextVisual::draw(void* drawingContext) {
    if (!alive()) throw std::logic_error("cannot draw deleted GuiTextureTextVisual");
    if (layout_.properties.flags & 1u) return;
    if (font_) {
        for (auto it = glyphs_.rbegin(); it != glyphs_.rend(); ++it) { // native walks the glyph table backwards
            const auto* resource = font_->resolve(it->ch, resources_);
            if (!resource) continue;
            GuiPictureQuad quad{};
            for (int i = 0; i < 4; ++i) { quad.position[i] = it->position[i]; quad.uv[i] = resource->uv[i]; }
            quad.texture = resource->texture;
            quad.color = textColor;
            drawing_.submit(quad);
        }
    }
    GuiVisual::draw(drawingContext);
}
int registerGuiTextureTextVisualLuaBindings(lua_State* s) {
    (void)guiPictureLuaContext(s);
    registerGuiVisualLuaClass(s, "GuiTextureTextVisual", "GuiVisual", New);
    return 0;
}
}
