#pragma once
#include "WidgetEventFallback.h"
#include "../recovery/foundation_dobject.h"

namespace lrc::gui {

// Semantic DObject, NOT a native 0x0C record or WidgetHookFactoryRecord overlay.
// Native bootstrap installs 009E55D0 after DObject construction 00687ED4.
// There is no documented Lua class registrar for this factory.
class GuiSolidBoxHittester : public foundation::DObject {
public:
    explicit GuiSolidBoxHittester(foundation::DObjectRegistry&);
    ~GuiSolidBoxHittester() noexcept(false) override = default;
    const char* ClassName() const override; // 005CA230: "GuiHittester"
    // 005DE238: ignores widget, returns this WITHOUT AddRef or allocation.
    GuiSolidBoxHittester* Create(WidgetEventFallbackRecord&) noexcept;
    // 005DF048: ignores recursive, never touches children/input state.
    // Requires valid float rectangle/point storage and available x87 stack.
    bool Test(const WidgetEventFallbackRecord&, const std::array<float, 2>&,
        std::int32_t recursive) const noexcept;
};

} // namespace lrc::gui
