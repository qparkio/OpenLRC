#pragma once
#include "GuiRendererFactory.h"
#include "GuiTextEditControl.h"
#include "GuiTextMeasurement.h"
#include "GuiClippingTransforms.h"

namespace lrc::gui {
// Owner supplies validated read-only record access and actual scroll commits.
// These callbacks do not grant this renderer mutable widget storage.
struct GuiTextEditRendererServices {
    void* context;
    const GuiTextEditRecord& (*read)(void*,const WidgetEventFallbackRecord&);
    void (*setFirstVisible)(void*,const GuiTextEditRecord&,std::int32_t);
    void (*dispatchCoordinate)(void*,const GuiTextEditRecord&); // actual 009A1DDC event; may update geometry/children
    const WidgetEventFallbackRecord* (*focused)(void*); // 005EAB24
    GuiTextDrawingState drawing;
    GuiTextDrawingBindings text;
    GuiTextMeasurementState measurement;
    GuiClipStackState clip;
    GuiClipStackBindings clipping;
};
class StdGuiTextEditRenderer final : public GuiRendererFactory {
public:
    // Native constructor does not initialize +18 cursor byte; caller must set it.
    StdGuiTextEditRenderer(foundation::DObjectRegistry&,GuiTextEditRendererServices&,
                          std::uint8_t cursorCharacter);
    const char* ClassName() const override;
    // Native +20 is 005DE238: borrowed self, no new per-widget renderer.
    GuiRendererFactory* Create(WidgetEventFallbackRecord&) override;
    void Draw(WidgetEventFallbackRecord&,events::EventRecord&,
              WidgetEventFallbackContext&) override;
    std::uint8_t CursorCharacter() const noexcept {return cursor_;}
    void SetCursorCharacter(std::uint8_t value) noexcept {cursor_=value;}
private:
    GuiTextEditRendererServices& services_;
    std::uint8_t cursor_;
};
}
