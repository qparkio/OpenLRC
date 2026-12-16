#pragma once
#include "GuiVisualLua.h"
namespace lrc::gui {
// Semantic native 005E7730 family; owning raw slots, not DObject references.
class GuiHLSwitchVisual final : public GuiVisual {
public:
    explicit GuiHLSwitchVisual(GuiVisualLuaContext&);
    ~GuiHLSwitchVisual() noexcept(false) override;
    const char* ClassName() const override;
    void setNormalVisual(GuiVisual*); // 005E7758; does not clear incoming D8
    void setHilightedVisual(GuiVisual*); // 005E7E44; original spelling
    GuiVisual* normalVisual() const noexcept { return normal_; }
    GuiVisual* hilightedVisual() const noexcept { return hilighted_; }
    void update(const WidgetGeometryMetrics*, const WidgetGeometryRectangle*) override;
    void draw(void*) override;
    WidgetLayoutNode* find(std::int32_t&) override;
    WidgetLayoutNode* require(std::int32_t&) override;
private:
    GuiVisual* selected() const noexcept;
    WidgetLayoutNode* findSlot(std::int32_t&) const;
    GuiVisual* normal_ = nullptr;
    GuiVisual* hilighted_ = nullptr;
};
GuiHLSwitchVisual* readGuiHLSwitchVisualLua(lua_State*, int);
int registerGuiHLSwitchVisualLuaBindings(lua_State*); // 008732D4
int registerGuiHLSwitchVisualLuaBindings(lua_State*, GuiVisualLuaContext&);
}
