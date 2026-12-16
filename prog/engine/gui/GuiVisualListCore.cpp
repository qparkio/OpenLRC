#include "GuiVisualListCore.h"
#include "GuiVisualLua.h"
#include <algorithm>
#include <cstring>
#include <initializer_list>
#include <stdexcept>

namespace lrc::gui {
namespace {
void RequireList(const GuiVisualListRecord& record) {
    if (record.node.virtualTable != 0x009eb5c0)
        throw std::invalid_argument("GuiVisualList core requires its live full record");
}
void ReleaseCache(WidgetGeometryExpression& expression, WidgetDestructionContext& context) {
    void* previous;
    static_assert(sizeof(previous) == 4);
    std::memcpy(&previous, expression.opaque20.data(), sizeof(previous));
    std::fill_n(expression.opaque20.begin(), 4, std::uint8_t{0});
    if (previous) context.releaseResource(context.context, previous);
}
void InitializeDistance(WidgetGeometryExpression& expression, float pixels) {
    expression.opaque00 = 0x009e7ac0;
    expression.constant = pixels;
    expression.metric2 = expression.metric3 = 0;
    expression.metric0Percent = expression.metric1Percent = 0;
    expression.parentWidthPercent = expression.parentHeightPercent = 0;
    std::fill_n(expression.opaque20.begin(), 4, std::uint8_t{0});
    // The native temporary's +24 byte is uninitialized. Preserve the owner's
    // unconstrained trailing word rather than introducing a deterministic flag.
}
void DeleteItems(GuiVisualListRecord& record, WidgetDestructionContext& context) {
    auto count = record.items.storage.count;
    auto* data = record.items.storage.data;
    for (std::int32_t index = 0; index < count; ++index) {
        auto* visual = reinterpret_cast<GuiVisual**>(data)[index];
        if (visual) {
            context.deletePolymorphic(context.context, visual, 1);
            count = record.items.storage.count;
            data = record.items.storage.data;
        }
    }
    if (data) record.items.allocator->release(record.items.allocator->context, data);
    record.items.storage = {};
}
void FreeArrayBuffer(GuiVisualListArray& array) {
    if (array.storage.data)
        array.allocator->release(array.allocator->context, array.storage.data);
}
void AppendArrayRecord(GuiVisualListArray& array, const void* value, std::uint32_t stride) {
    auto& storage = array.storage;
    if (storage.count + 1 <= storage.capacity) {
        std::memcpy(storage.data + storage.count * stride, value, stride);
        ++storage.count;
        return;
    }
    auto& allocator = *array.allocator;
    const auto capacity = ((storage.count + 8) / 8) * 8;
    auto* next = static_cast<unsigned char*>(allocator.reallocate(allocator.context,
        storage.data, static_cast<std::uint32_t>(capacity) * stride));
    const auto size = allocator.getSize(allocator.context, next);
    if (next) {
        storage.capacity = static_cast<std::int32_t>(size / stride);
        storage.data = next;
        std::memcpy(storage.data + storage.count * stride, value, stride);
        ++storage.count;
    } else {
        foundation::InsertRecords(storage, allocator, storage.count, 1, stride, value, 8);
    }
}
void RemoveArrayRecord(GuiVisualListArray& array, std::int32_t index, std::uint32_t stride) {
    auto& storage = array.storage;
    const auto tail = storage.count - index - 1;
    if (tail > 0) std::memmove(storage.data + index * stride,
        storage.data + (index + 1) * stride, tail * stride);
    --storage.count;
}
}

void ConstructGuiVisualListRecord(GuiVisualListRecord& record,
        GuiVisualListLifecycleContext& context) {
    if (!context.arrays) throw std::invalid_argument("GuiVisualList array allocator is absent");
    ConstructDefaultBaseWidget(record.node, context.hubs);
    record.node.virtualTable = 0x009eb5c0;
    for (auto* array : {&record.items, &record.activation, &record.selection,
            &record.selectionGeometry}) {
        array->storage = {};
        array->allocator = context.arrays; // current provider read for each header
    }
    InitializeDistance(record.itemSpacing, 4);
    InitializeDistance(record.fixedItemHeight, 10);
    InitializeDistance(record.borderSize, 2);
    ConstructWidgetGeometry(record.scratchGeometry, 0, 0, 5); // 005F2314
    record.firstVisible = record.lastVisible = 0;
    record.multiselect = record.enableDragOrdering = record.keepSelection = 0;
    record.vertical = 1;
    record.centerSelection = record.disableSelection = 0;
    record.activationOnTime = record.activationOffTime = 0;
    record.slowSelectThreshold = 0.5f;
    record.scrollSpeed = record.scrollSpeedRangeFactor = 0;
    record.index218 = record.selectionAnchor = record.mouseIndex = record.index35C = -1;
    record.currentScroll = record.targetScroll = 0;
    record.ownedAuxiliary1AC = nullptr;
    record.state360 = record.state36C = 0;
    record.state364 = record.state374 = record.state378 = 0;
    record.delayTime = 0.3f;
    // stepScroll, state37C, marker words and all padding are not initialized.
}

void DestroyGuiVisualListRecord(GuiVisualListRecord& record,
        GuiVisualListLifecycleContext& context) {
    record.node.virtualTable = 0x009eb5c0;
    if (record.ownedAuxiliary1AC) {
        context.destruction.deletePolymorphic(context.destruction.context,
            record.ownedAuxiliary1AC, 1);
        record.ownedAuxiliary1AC = nullptr;
    }
    DeleteItems(record, context.destruction);
    for (auto* expression : {&record.scratchGeometry.height, &record.scratchGeometry.width,
            &record.scratchGeometry.y, &record.scratchGeometry.x,
            &record.borderSize, &record.fixedItemHeight, &record.itemSpacing})
        ReleaseCache(*expression, context.destruction);
    // Native Tab teardown frees these buffers, not their borrowed pointers or
    // per-element geometry caches. Do not invent element destructor dispatch.
    FreeArrayBuffer(record.selectionGeometry);
    FreeArrayBuffer(record.selection);
    FreeArrayBuffer(record.activation);
    FreeArrayBuffer(record.items); // first phase already cleared this header
    DestroyBaseWidget(record.node, context.destruction);
}

void SetGuiVisualListLuaWrapperFlag(GuiVisualListRecord& record, bool owned) {
    *reinterpret_cast<unsigned char*>(&record.untouchedScriptWord) = owned ? 1u : 0u;
}

GuiVisualListPropertyFields GuiVisualListFields(GuiVisualListRecord& record) {
    return {record.fixedItemHeight, record.itemSpacing, record.borderSize,
        record.keepSelection, record.multiselect, record.enableDragOrdering,
        record.vertical, record.centerSelection, record.disableSelection,
        record.delayTime, record.stepScroll, record.scrollSpeed,
        record.scrollSpeedRangeFactor, record.activationOnTime,
        record.activationOffTime, record.slowSelectThreshold};
}

GuiVisualListCore::GuiVisualListCore(GuiVisualListRecord& record,
        GuiVisualListCoreContext& context) : record_(record), context_(context) {
    RequireList(record_);
    if (!context_.eventNames || !context_.dispatch)
        throw std::invalid_argument("GuiVisualList event dispatch service is not bound");
}

void GuiVisualListCore::NotifyItemsChanged() {
    events::PassUpEventRecord event; // full native extent; padding/markers unconstrained
    event.virtualTable = 0x009e7a20;
    event.handler = &record_.node;
    event.propagation = 1;
    event.eventClass = context_.itemsChanged;
    context_.eventNames->AddRef(event.eventClass);
    const auto cleanup = [&]() {
        event.virtualTable = 0x009d6218;
        if (event.eventClass != -1) context_.eventNames->Release(event.eventClass);
    };
    try { context_.dispatch(context_.services, record_, event); }
    catch (...) { cleanup(); throw; }
    cleanup();
}

void GuiVisualListCore::InsertItem(GuiVisual* visual, std::int32_t index) {
    RequireList(record_);
    if (!visual) return;
    SetMouseIndex(-1);
    auto& storage = record_.items.storage;
    auto& allocator = *record_.items.allocator;
    if (index >= storage.count) {
        if (storage.count + 1 <= storage.capacity) {
            reinterpret_cast<GuiVisual**>(storage.data)[storage.count++] = visual;
        } else {
            const auto capacity = ((storage.count + 8) / 8) * 8;
            auto* next = static_cast<unsigned char*>(allocator.reallocate(allocator.context,
                storage.data, static_cast<std::uint32_t>(capacity) * sizeof(visual)));
            const auto size = allocator.getSize(allocator.context, next);
            if (next) {
                storage.capacity = static_cast<std::int32_t>(size / sizeof(visual));
                storage.data = next;
                reinterpret_cast<GuiVisual**>(storage.data)[storage.count++] = visual;
            } else {
                // Native retries through actual InsertRecords allocation. If
                // both fail it still notifies, without adopting the argument.
                foundation::InsertRecords(storage, allocator, storage.count, 1,
                    sizeof(visual), &visual, 8);
            }
        }
    } else {
        foundation::InsertRecords(storage, allocator, std::max(index, 0), 1,
            sizeof(visual), &visual, 8);
    }
    NotifyItemsChanged();
}

bool GuiVisualListCore::RemoveItem(std::int32_t index) {
    RequireList(record_);
    if (index < 0 || index >= record_.items.storage.count) return false;
    SetMouseIndex(-1);
    UnselectIndex(index);
    auto* visual = reinterpret_cast<GuiVisual**>(record_.items.storage.data)[index];
    if (visual) context_.lifecycle.destruction.deletePolymorphic(
        context_.lifecycle.destruction.context, visual, 1);
    auto& storage = record_.items.storage;
    const auto tail = storage.count - index - 1;
    if (tail > 0) std::memmove(storage.data + index * sizeof(visual),
        storage.data + (index + 1) * sizeof(visual), tail * sizeof(visual));
    --storage.count;
    NotifyItemsChanged();
    return true;
}

bool GuiVisualListCore::RemoveItem(GuiVisual* visual) {
    RequireList(record_);
    return visual ? RemoveItem(ItemIndex(visual)) : false;
}

void GuiVisualListCore::ClearItems() {
    RequireList(record_);
    SetMouseIndex(-1);
    UnselectAll();
    record_.state374 = record_.state378 = 0;
    record_.currentScroll = record_.targetScroll = 0;
    record_.index218 = -1;
    DeleteItems(record_, context_.lifecycle.destruction);
    record_.state37C = 1;
    NotifyItemsChanged();
}

GuiVisual* GuiVisualListCore::Item(std::int32_t index) const {
    RequireList(record_);
    return index >= 0 && index < record_.items.storage.count
        ? reinterpret_cast<GuiVisual**>(record_.items.storage.data)[index] : nullptr;
}

std::int32_t GuiVisualListCore::ItemIndex(GuiVisual* visual) const {
    RequireList(record_);
    auto** items = reinterpret_cast<GuiVisual**>(record_.items.storage.data);
    for (std::int32_t index = 0; index < record_.items.storage.count; ++index)
        if (items[index] == visual) return index;
    return -1;
}

std::int32_t GuiVisualListCore::SelectedIndex() const {
    RequireList(record_);
    if (!record_.selection.storage.count) return -1;
    return ItemIndex(*reinterpret_cast<GuiVisual**>(record_.selection.storage.data));
}

bool GuiVisualListCore::EmitItemEvent(std::int32_t eventClass, GuiVisual* visual,
        std::int32_t index) {
    // Native temporary class reference is distinct from the event reference.
    context_.eventNames->AddRef(eventClass);
    GuiVisualListItemEventRecord event;
    event.virtualTable = 0x009eb590;
    event.handler = &record_.node;
    event.propagation = event.canSelect = 1;
    event.eventClass = eventClass;
    event.item = visual;
    event.index = index;
    context_.eventNames->AddRef(event.eventClass);
    if (eventClass != -1) context_.eventNames->Release(eventClass);
    const auto cleanup = [&]() {
        event.virtualTable = 0x009d6218;
        if (event.eventClass != -1) context_.eventNames->Release(event.eventClass);
    };
    try { context_.dispatch(context_.services, record_, event); }
    catch (...) { cleanup(); throw; }
    const bool permitted = event.canSelect != 0;
    cleanup();
    return permitted;
}

void GuiVisualListCore::SetMouseIndex(std::int32_t index) {
    RequireList(record_);
    if (index < 0 || index >= record_.items.storage.count) index = -1;
    if (index == record_.mouseIndex) return;
    const auto old = record_.mouseIndex;
    if (old >= 0 && old < record_.items.storage.count) {
        Item(old)->layout().properties.flags &= ~std::uint32_t{4};
        // Read the current mouse/index/pointer again after the flag operation.
        EmitItemEvent(context_.mouseOff, Item(record_.mouseIndex), record_.mouseIndex);
    }
    record_.mouseIndex = index;
    if (index >= 0 && index < record_.items.storage.count) {
        Item(index)->layout().properties.flags |= 4;
        EmitItemEvent(context_.mouseOn, Item(record_.mouseIndex), record_.mouseIndex);
    }
}

bool GuiVisualListCore::IsSelected(std::int32_t index) const {
    RequireList(record_);
    if (index < 0 || index >= record_.items.storage.count) return false;
    auto* visual = Item(index);
    auto** selected = reinterpret_cast<GuiVisual**>(record_.selection.storage.data);
    for (std::int32_t at = 0; at < record_.selection.storage.count; ++at)
        if (selected[at] == visual) return true;
    return false;
}

void GuiVisualListCore::ScrollItem(std::int32_t index) {
    if (!context_.scrollItem)
        throw std::runtime_error("GuiVisualList +C8 scroll-item operation is not bound");
    context_.scrollItem(context_.services, record_, index);
}

void GuiVisualListCore::refreshActivationState() {
    RequireList(record_);
    // Two float operands summed before comparison, no intervening float store.
    if (!(double(record_.activationOnTime) + double(record_.activationOffTime) > 0)) return;
    auto& array = record_.activation;
    auto& storage = array.storage;
    const auto count = record_.items.storage.count;
    if (count == storage.count) return;
    if (count <= storage.capacity) storage.count = count;
    else {
        auto& allocator = *array.allocator;
        auto* next = static_cast<unsigned char*>(allocator.reallocate(allocator.context,
            storage.data, static_cast<std::uint32_t>(count) * sizeof(float)));
        const auto size = allocator.getSize(allocator.context, next);
        if (next) {
            storage.data = next;
            storage.count = count;
            storage.capacity = static_cast<std::int32_t>(size / sizeof(float));
        }
    }
    if (storage.count) std::memset(storage.data, 0, storage.count * sizeof(float));
    const auto selected = SelectedIndex();
    if (selected >= 0 && selected < storage.count)
        reinterpret_cast<float*>(storage.data)[selected] = 1;
}

void GuiVisualListCore::SelectIndex(std::int32_t index, bool scroll) {
    RequireList(record_);
    if (IsSelected(index)) { ScrollItem(index); return; } // even when scroll=false
    if (!record_.multiselect) UnselectAll(); // occurs before signed bounds check
    if (index < 0 || index >= record_.items.storage.count) return;
    auto* visual = Item(index);
    if (double(record_.activationOnTime) + double(record_.activationOffTime) > 0)
        refreshActivationState(); // active branch defers the selected notification
    else if (!EmitItemEvent(context_.itemSelected, visual, index)) return;
    AppendArrayRecord(record_.selection, &visual, sizeof(visual));
    GuiVisualListSelectionGeometry selectedGeometry;
    selectedGeometry.itemIndex = index;
    // visible/padding are native-uninitialized until actual +C4 updates them.
    ConstructWidgetGeometry(selectedGeometry.geometry, 0, 0, 5);
    AppendArrayRecord(record_.selectionGeometry, &selectedGeometry, sizeof(selectedGeometry));
    if (scroll) ScrollItem(index);
}

void GuiVisualListCore::UnselectIndex(std::int32_t index) {
    RequireList(record_);
    if (index < 0 || index >= record_.items.storage.count) return;
    auto* visual = Item(index);
    auto** selected = reinterpret_cast<GuiVisual**>(record_.selection.storage.data);
    std::int32_t position = 0;
    for (; position < record_.selection.storage.count; ++position)
        if (selected[position] == visual) break;
    if (position == record_.selection.storage.count) return;
    EmitItemEvent(context_.itemUnselected, visual, index); // ignores canSelect veto
    RemoveArrayRecord(record_.selection, position, sizeof(visual));
    RemoveArrayRecord(record_.selectionGeometry, position, sizeof(GuiVisualListSelectionGeometry));
}

void GuiVisualListCore::UnselectAll() {
    RequireList(record_);
    if (record_.selection.storage.count != 0) {
        if (record_.multiselect) {
            for (std::int32_t index = 0; index < record_.selection.storage.count; ++index)
                EmitItemEvent(context_.itemUnselected,
                    reinterpret_cast<GuiVisual**>(record_.selection.storage.data)[index], -1);
        } else {
            EmitItemEvent(context_.itemUnselected,
                *reinterpret_cast<GuiVisual**>(record_.selection.storage.data), -1);
        }
    }
    FreeArrayBuffer(record_.selection);
    record_.selection.storage = {};
    FreeArrayBuffer(record_.selectionGeometry);
    record_.selectionGeometry.storage = {};
}
}
