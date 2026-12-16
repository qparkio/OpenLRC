#pragma once
#include "WidgetLuaHookConfiguration.h"

namespace lrc::gui {
class GuiVisual;
class GuiRendererLuaRegistry;

// Semantic renderer/delegate DObject, never a native vtable overlay.
// Its stable token is borrowed by the ONE canonical renderer registry array.
class GuiRendererFactory : public foundation::DObject {
public:
    explicit GuiRendererFactory(foundation::DObjectRegistry&,
        std::uint32_t nativeTable = 0x9e7b60);
    ~GuiRendererFactory() noexcept(false) override;
    const char* ClassName() const override;
    virtual GuiRendererFactory* Create(WidgetEventFallbackRecord&); // 005DE238 borrowed self
    virtual void Draw(WidgetEventFallbackRecord&, events::EventRecord&,
        WidgetEventFallbackContext&); // base 005DE190, typed services required
    GuiVisual* BackVisual() const noexcept { return back_; }
    GuiVisual* FrontVisual() const noexcept { return front_; }
    void SetBackVisual(GuiVisual*);
    void SetFrontVisual(GuiVisual*);
private:
    friend class GuiRendererLuaRegistry;
    struct Token { WidgetHookFactoryRecord record; GuiRendererFactory* owner; };
    Token token_;
    GuiVisual *back_ = nullptr, *front_ = nullptr;
};

// A host drawDelegate callback forwards its live services here; it need not
// replace services.context (which belongs to its other visual/child callbacks).
// Reject a foreign semantic DObject before dispatch.
void DrawGuiRendererDelegate(WidgetEventFallbackContext&, void* delegate,
    WidgetEventFallbackRecord&, events::EventRecord&);
} // namespace lrc::gui
