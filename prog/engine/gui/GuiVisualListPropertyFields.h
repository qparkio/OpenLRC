#pragma once
#include "WidgetGeometry.h"
#include <cstdint>

namespace lrc::gui {
// Borrowed semantic view of a genuine List owner's tail. No constructed List,
// native overlay, default values, visual ownership or input/render services.
// The references must bind to the owner's live record/state, not copies.
struct GuiVisualListPropertyFields {
    WidgetGeometryExpression& fixedItemHeight; // +24C
    WidgetGeometryExpression& itemSpacing;     // +224
    WidgetGeometryExpression& borderSize;      // +274
    std::uint8_t& keepSelection;               // +1D6
    std::uint8_t& multiselect;                 // +1D4
    std::uint8_t& enableDragOrdering;           // +1D5
    std::uint8_t& vertical;                    // +1D7
    std::uint8_t& centerSelection;             // +1D8
    std::uint8_t& disableSelection;            // +204
    float& delayTime;                          // +368
    float& stepScroll;                         // +370; no invented reset default
    float& scrollSpeed;                        // +1E8
    float& scrollSpeedRangeFactor;             // +1EC
    float& activationOnTime;                   // +1DC
    float& activationOffTime;                  // +1E0
    float& slowSelectThreshold;                // +1E4
};

// Implemented by the actual control/lifecycle owner. These are required real
// state operations, never optional success/no-op callbacks. The field adapter
// enforces native assignment order; core operations may dispatch real events.
class GuiVisualListPropertyOperations {
public:
    virtual ~GuiVisualListPropertyOperations() noexcept(false) = default;
    virtual std::int32_t selectedIndex() const = 0; // 005F1A14: signed, zero based, -1 absent
    virtual void resetSelectionAnchor() = 0;       // record +200 = -1
    virtual void unselectAll() = 0;                // +A8 / 005EEAC8
    virtual void selectIndex(std::int32_t, bool scroll) = 0; // +98 / 005EDD24
    // After activation time is stored: native sum threshold/count test,
    // captured allocator resize, zero float buffer and seed selected index.
    virtual void refreshActivationState() = 0; // 005FDBA8 activation branches
};

std::int32_t GuiVisualListPropertyCount(); // 005FD3FC, 27
std::int32_t GuiVisualListPropertyType(std::int32_t); // 005FD404, inherited 0..7
const char* GuiVisualListPropertyName(std::int32_t); // 005FD444
std::uint32_t ReadGuiVisualListBooleanProperty(const GuiVisualListPropertyFields&,
    std::int32_t); // raw byte or zero for non-tail Boolean index
bool WriteGuiVisualListBooleanProperty(GuiVisualListPropertyFields&, std::int32_t,
    std::uint32_t, GuiVisualListPropertyOperations&); // low byte, native side-effect order
std::int32_t ReadGuiVisualListIntegerProperty(std::int32_t,
    const GuiVisualListPropertyOperations&); // selectedItem = selectedIndex + 1
bool WriteGuiVisualListIntegerProperty(std::int32_t, std::int32_t,
    GuiVisualListPropertyOperations&); // unselect first, then select(value - 1, true)
float ReadGuiVisualListRealProperty(const GuiVisualListPropertyFields&, std::int32_t);
bool WriteGuiVisualListRealProperty(GuiVisualListPropertyFields&, std::int32_t,
    float, GuiVisualListPropertyOperations&);
WidgetGeometryExpression* GuiVisualListDistanceProperty(
    const GuiVisualListPropertyFields&, std::int32_t); // borrowed embedded value, 8..10
}
