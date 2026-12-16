#pragma once
#include "GuiTextEditControl.h"
#include "GuiTextMeasurement.h"

namespace lrc::gui {
struct GuiTextEditPropertiesContext {
    GuiTextMeasurementState measurement;
    GuiTextFontNameCache& fontNameCache;
    foundation::ContainerAllocator*& strings;
    GuiTextNameComparison comparison;
};
// Verified descriptor property subset. Text replacement/max-count truncation
// remain absent until 00606674 is fully composed; no successful setter stubs.
class GuiTextEditProperties {
public:
    GuiTextEditProperties(GuiTextEditRecord&,GuiTextEditPropertiesContext&);
    float delayTime() const;
    float stepScroll() const;
    void setDelayTime(float); // descriptor index13 006065B4
    void setStepScroll(float); // index14, direct float bits, no clamp
    std::uint8_t centerAligned() const;
    std::uint8_t handleEnterKey() const;
    void setCenterAligned(std::uint8_t); // native low-byte assignment
    void setHandleEnterKey(std::uint8_t);
    std::int32_t maxCharCount() const; // index16 read; setter NOT direct store
    std::uint32_t textColor() const;
    void setTextColor(std::uint32_t);
    const char* text() const; // borrowed native String storage or empty literal
    const char* font(); // actual GUI catalog/static invalid-name lifetime
    void setFont(const char*); // index10 lookup, negative->0, changed-only measure
    void Measure(); // actual 00605818 font/select/GUI bounds/metrics composition
private:
    GuiTextEditRecord& record_;
    GuiTextEditPropertiesContext& context_;
    void RequireTextEdit() const;
};
}
