#pragma once
#include "WidgetConstruction.h"
#include "WidgetDestruction.h"
#include "GuiVisualListPropertyFields.h"
#include <cstddef>

namespace lrc::gui {
class GuiVisual;

// Host pointers and explicit allocator endpoints, not callable native vtables.
// The accepted Win32 record has the same header offsets as the native Tab.
struct GuiVisualListArray {
    foundation::RawStorage storage;
    foundation::ContainerAllocator* allocator;
};
static_assert(sizeof(GuiVisualListArray) == 0x10);

struct GuiVisualListSelectionGeometry {
    std::int32_t itemIndex;
    std::uint8_t visible;
    std::uint8_t padding05[3];
    WidgetGeometryRecord geometry;
};
static_assert(offsetof(GuiVisualListSelectionGeometry, geometry) == 8);
static_assert(sizeof(GuiVisualListSelectionGeometry) == 0xbc);

// Complete Node-derived allocation. Items own raw GuiVisual pointers;
// selection contains borrowed aliases. Descriptor caches alone are DObjects.
// Unresolved fields/padding are preserved, not assigned fabricated defaults.
struct GuiVisualListRecord {
    WidgetEventFallbackRecord node;                 // 000..1AB
    void* ownedAuxiliary1AC;                        // deleting +00; identity pending
    std::uint32_t untouchedScriptWord;              // 1B0, low-byte Lua marker
    GuiVisualListArray items;                       // 1B4, owned GuiVisual*
    GuiVisualListArray activation;                  // 1C4, float
    std::uint8_t multiselect, enableDragOrdering, keepSelection, vertical;
    std::uint8_t centerSelection, padding1D9[3];
    float activationOnTime, activationOffTime, slowSelectThreshold;
    float scrollSpeed, scrollSpeedRangeFactor;
    GuiVisualListArray selection;                   // 1F0, borrowed GuiVisual*
    std::int32_t selectionAnchor;                   // 200
    std::uint8_t disableSelection, padding205[3];
    GuiVisualListArray selectionGeometry;           // 208, records above
    std::int32_t index218;
    float currentScroll, targetScroll;              // 21C,220
    WidgetGeometryExpression itemSpacing;           // 224
    WidgetGeometryExpression fixedItemHeight;       // 24C
    WidgetGeometryExpression borderSize;            // 274
    WidgetGeometryRecord scratchGeometry;           // 29C..34F
    std::int32_t firstVisible, lastVisible, mouseIndex, index35C;
    std::uint8_t state360, padding361[3];
    std::uint32_t state364;
    float delayTime;
    std::uint8_t state36C, padding36D[3];
    float stepScroll;                              // 370: constructor leaves untouched
    std::uint32_t state374, state378;
    std::uint8_t state37C, padding37D[3];
};
static_assert(offsetof(GuiVisualListRecord, ownedAuxiliary1AC) == 0x1ac);
static_assert(offsetof(GuiVisualListRecord, untouchedScriptWord) == 0x1b0);
static_assert(offsetof(GuiVisualListRecord, items) == 0x1b4);
static_assert(offsetof(GuiVisualListRecord, activation) == 0x1c4);
static_assert(offsetof(GuiVisualListRecord, multiselect) == 0x1d4);
static_assert(offsetof(GuiVisualListRecord, selection) == 0x1f0);
static_assert(offsetof(GuiVisualListRecord, selectionGeometry) == 0x208);
static_assert(offsetof(GuiVisualListRecord, itemSpacing) == 0x224);
static_assert(offsetof(GuiVisualListRecord, fixedItemHeight) == 0x24c);
static_assert(offsetof(GuiVisualListRecord, borderSize) == 0x274);
static_assert(offsetof(GuiVisualListRecord, scratchGeometry) == 0x29c);
static_assert(offsetof(GuiVisualListRecord, firstVisible) == 0x350);
static_assert(offsetof(GuiVisualListRecord, delayTime) == 0x368);
static_assert(offsetof(GuiVisualListRecord, stepScroll) == 0x370);
static_assert(sizeof(GuiVisualListRecord) == 0x380);

struct GuiVisualListLifecycleContext {
    events::EventHubRuntime& hubs;
    foundation::ContainerAllocator*& arrays; // current 009B6A30, captured per array
    WidgetDestructionContext& destruction;
};
void ConstructGuiVisualListRecord(GuiVisualListRecord&, GuiVisualListLifecycleContext&); // 005F21C4
void DestroyGuiVisualListRecord(GuiVisualListRecord&, GuiVisualListLifecycleContext&); // 005EB738
void SetGuiVisualListLuaWrapperFlag(GuiVisualListRecord&, bool); // 1B0 low byte only
GuiVisualListPropertyFields GuiVisualListFields(GuiVisualListRecord&);

// Complete native GuiVisualListEvent extent (main's 009EB590 audit). Event
// adapters can use this shared producer type; item is borrowed from its owner.
struct GuiVisualListItemEventRecord : events::EventRecord {
    std::uint8_t canSelect, padding15[3];
    GuiVisual* item;
    std::int32_t index;
    std::uint32_t untouchedScriptWord;
};
static_assert(sizeof(GuiVisualListItemEventRecord) == 0x24);

// Required genuine control/event boundaries, not optional successful stubs.
// The bounded owner core does not claim +C4 layout or the four input handlers.
struct GuiVisualListCoreContext {
    GuiVisualListLifecycleContext& lifecycle;
    foundation::GlobalNameMap*& eventNames; // live 009A1E24, reread after dispatch
    std::int32_t& itemsChanged;             // 00933BE4
    std::int32_t& itemSelected;             // 00933BC4
    std::int32_t& itemUnselected;           // 00933BC8
    std::int32_t& mouseOn;                  // 00933BD8
    std::int32_t& mouseOff;                 // 00933BDC
    void* services;
    std::int32_t (*dispatch)(void*, GuiVisualListRecord&, events::EventRecord&);
    // +C8/005EFCB4 remains a required real scrolling operation whenever used.
    // Null is explicitly rejected at that branch; no success/no-op fallback.
    void (*scrollItem)(void*, GuiVisualListRecord&, std::int32_t) = nullptr;
};
class GuiVisualListCore : public GuiVisualListPropertyOperations {
public:
    GuiVisualListCore(GuiVisualListRecord&, GuiVisualListCoreContext&);
    // Does not own/destroy the containing record. Owner destroys its graph
    // while this callback endpoint is alive, before Lua shutdown.
    void InsertItem(GuiVisual*, std::int32_t);       // +78,005ED7D4
    bool RemoveItem(std::int32_t);                 // +80,005ED9D4
    bool RemoveItem(GuiVisual*);                   // +7C,005EDB4C
    void ClearItems();                            // +74,005ED664
    GuiVisual* Item(std::int32_t) const;           // +B8,005EEEC8
    std::int32_t ItemIndex(GuiVisual*) const;      // +B4,005EEE98
    std::int32_t SelectedIndex() const;            // 005F1A14
    bool IsSelected(std::int32_t) const;           // +B0,005EEDF8
    void SelectIndex(std::int32_t, bool scroll);   // +98,005EDD24
    void UnselectIndex(std::int32_t);              // +A4,005EE5C4
    void UnselectAll();                           // +A8,005EEAC8
    void SetMouseIndex(std::int32_t);              // 005F16C8, real flags/events
    std::int32_t selectedIndex() const override { return SelectedIndex(); }
    void resetSelectionAnchor() override { record_.selectionAnchor = -1; }
    void unselectAll() override { UnselectAll(); }
    void selectIndex(std::int32_t index, bool scroll) override { SelectIndex(index, scroll); }
    void refreshActivationState() override;
    GuiVisualListRecord& record() noexcept { return record_; }
private:
    GuiVisualListRecord& record_;
    GuiVisualListCoreContext& context_;
    void NotifyItemsChanged(); // full canonical PassUpEventRecord (24 bytes)
    bool EmitItemEvent(std::int32_t, GuiVisual*, std::int32_t);
    void ScrollItem(std::int32_t);
};
}
