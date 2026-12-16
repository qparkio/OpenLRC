#pragma once
#include "GuiVisualLua.h"
#include "GuiTextDrawing.h"
#include "GuiTextMeasurement.h"
namespace lrc::gui {
// All state/providers outlive the visual, Lua close and descriptor caches.
// Measurement and drawing share the actual selected GUI font globals.
struct GuiSimpleTextLuaContext {
    GuiTextMeasurementState measurement;
    GuiTextFontNameCache& fontNames;
    GuiTextNameComparison lookup;
    GuiTextDrawingState& drawing;
    GuiTextDrawingBindings& drawingBindings;
};
class StdGuiSimpleTextVisual final : public GuiVisual {
public:
    StdGuiSimpleTextVisual(GuiVisualLuaContext&, GuiSimpleTextLuaContext&); // 005E6788
    ~StdGuiSimpleTextVisual() noexcept(false) override;
    const char* ClassName() const override;
    dagor::script::PropertyAccess& properties() override;
    void draw(void*) override; // 005E63EC, explicit host draw; no D3D claim
    void setColorMultiplier(float value) override { colorMultiplier = value; } // 005E3A00
    void setText(const char*); // 005E62EC, duplicates then measures
    void setFont(std::int32_t); // 005E63D8, selects then measures
    void measure(); // 005E6338
    const char* text() const noexcept { return text_; }
    std::uint32_t textColor = 0xff000000u;
    float colorMultiplier = 1.0f;
    std::int32_t fontKern = 0, fontIndex = 0;
    float measuredWidth = 0, measuredHeight = 0, alignX = 0, alignY = 0;
    GuiSimpleTextLuaContext& textContext() noexcept { return textContext_; }
private:
    GuiSimpleTextLuaContext& textContext_;
    char* text_ = nullptr;
    dagor::script::PropertyCache textProperties_;
};
void bindGuiSimpleTextLuaContext(lua_State*, GuiSimpleTextLuaContext&);
int registerStdGuiSimpleTextVisualLuaBindings(lua_State*); // 00871E1C
StdGuiSimpleTextVisual* readStdGuiSimpleTextVisualLua(lua_State*, int);
}

