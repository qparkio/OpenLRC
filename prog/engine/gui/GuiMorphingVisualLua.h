#pragma once
#include "GuiVisualLua.h"
namespace lrc::gui {
// Native vtable 00A21108 (Lua class "GuiMorphingVisual", constructor 0088E5FC, registrar 0087524C). Two owned
// slots (+E4 vis0, +E8 vis1) are cross-faded by one activity value (+EC, 0..1). The slots are drawn BEFORE the ordinary
// children and are searched like GuiHLSwitchVisual's (the original shares 005E7600/005E7698).
//BOUNDARY: the script property "activity" (descriptor index 5, 0088F438/0088F458) is not exposed; no shipped script
//uses it (only vis0/vis1 are assigned, through setVisual0/setVisual1).
class GuiMorphingVisual final : public GuiVisual {
public:
    explicit GuiMorphingVisual(GuiVisualLuaContext&);
    ~GuiMorphingVisual() noexcept(false) override;
    const char* ClassName() const override;
    void setVisual0(GuiVisual*); // Lua setVisual0 (0088E6xx): replaces and deletes a different previous slot
    void setVisual1(GuiVisual*); // Lua setVisual1 (0088EExx)
    GuiVisual* visual0() const noexcept { return vis0_; }
    GuiVisual* visual1() const noexcept { return vis1_; }
    void setColorMultiplier(float value) override { activity_ = value; } // 0088DFB0
    float activity() const noexcept { return activity_; }
    void update(const WidgetGeometryMetrics*, const WidgetGeometryRectangle*) override; // 0088E2AC
    void draw(void*) override; // 0088E2F0
    WidgetLayoutNode* find(std::int32_t&) override; // 005E7600
    WidgetLayoutNode* require(std::int32_t&) override; // 005E7698
private:
    WidgetLayoutNode* findSlot(std::int32_t&) const;
    void drawSlot(GuiVisual*, float multiplier, void* drawingContext);
    GuiVisual* vis0_ = nullptr;
    GuiVisual* vis1_ = nullptr;
    float activity_ = 0.0f;
};
GuiMorphingVisual* readGuiMorphingVisualLua(lua_State*, int);
int registerGuiMorphingVisualLuaBindings(lua_State*); // 0087524C
}
