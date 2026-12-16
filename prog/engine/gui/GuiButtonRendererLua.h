#pragma once
#include "GuiSliderRendererLua.h"
#include "GuiButtonControl.h"

namespace lrc::gui {
struct GuiVisualLuaContext;

// Herschel supplies genuine virtual +0C class testing and a live typed tail
// lookup. isClass consumes the ONE ID reference acquired by Draw, matching
// native 00602E9E..00602EB6 through handler names 009A1E28 / class 00933B50.
// No widget tag comparison or unchecked prefix-to-tail recast is performed here.
struct GuiButtonRendererButtonBridge {
    foundation::GlobalNameMap*& handlerNames;
    std::int32_t& buttonClass;
    void* context;
    bool (*isClass)(void*, WidgetEventFallbackRecord&, std::int32_t consumedClass);
    GuiButtonControlRecord* (*record)(void*, WidgetEventFallbackRecord&);
};
struct GuiButtonRendererLuaContext {
    foundation::DObjectRegistry& objects;
    GuiRendererVisualBridge visuals;
    GuiButtonRendererButtonBridge button;
};

class StdGuiButtonRenderer final : public GuiRendererFactory {
public:
    explicit StdGuiButtonRenderer(GuiButtonRendererLuaContext&); // 00603068
    ~StdGuiButtonRenderer() noexcept(false) override; // 006000E4, then base
    const char* ClassName() const override;
    GuiVisual* UpVisual() const noexcept { return up_; }
    GuiVisual* DownVisual() const noexcept { return down_; }
    GuiVisual* HiliteVisual() const noexcept { return hilite_; }
    GuiVisual* GrayedVisual() const noexcept { return grayed_; }
    void SetUpVisual(GuiVisual*);
    void SetDownVisual(GuiVisual*);
    void SetHiliteVisual(GuiVisual*);
    void SetGrayedVisual(GuiVisual*);
    void Draw(WidgetEventFallbackRecord&, events::EventRecord&,
        WidgetEventFallbackContext&) override; // full 00602E8C..00603064
private:
    GuiButtonRendererLuaContext& context_;
    GuiVisual *up_ = nullptr, *down_ = nullptr, *hilite_ = nullptr, *grayed_ = nullptr;
};

void bindGuiButtonRendererLuaContext(lua_State*, GuiButtonRendererLuaContext&);
int registerGuiButtonRendererLuaBindings(lua_State*); // authentic 008663BC
int registerGuiButtonRendererLuaBindings(lua_State*, GuiButtonRendererLuaContext&);
StdGuiButtonRenderer* readGuiButtonRendererLua(lua_State*, int);
// Native bootstrap default StdButton: three genuine StdGuiBoxVisual objects,
// grayed/back/front null. Registers in the EXISTING shared registry; returned
// renderer is borrowed from its one registry owner, no extra hidden reference.
StdGuiButtonRenderer* registerDefaultGuiButtonRenderer(GuiButtonRendererLuaContext&,
    GuiRendererLuaRegistry&, GuiVisualLuaContext&);
} // namespace lrc::gui
