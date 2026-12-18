#pragma once
#include "RaceGuiProperties.h"
#include <algorithm>
#include <initializer_list>

namespace {
// Lua property IDs are zero-based. Derived properties follow all the
// properties of the base class in the same index space.
struct GuiField { const char* name; int type; };
constexpr GuiField measureFields[] = {
    {"pixels",3}, {"screenWidth",3}, {"screenHeight",3}, {"parentWidth",3},
    {"parentHeight",3}, {"fontWidth",3}, {"fontHeight",3}
};
constexpr GuiField rectFields[] = {
    {"xOffset",7}, {"yOffset",7}, {"xSize",7}, {"ySize",7}, {"alignX",2},
    {"alignY",2}, {"left",3}, {"top",3}, {"width",3}, {"height",3}
};
constexpr GuiField widgetFields[] = {
    {"name",6}, {"rect",7}, {"parent",7}, {"child",7},
    {"hidden",1}, {"pressed",1}, {"hilited",1}, {"grayed",1}
};
constexpr GuiField nodeFields[] = {
    {"name",6}, {"rect",7}, {"parent",7}, {"child",7}, {"hidden",1}
};
constexpr GuiField buttonFields[] = {
    {"pressEventName",6}, {"rclickEventName",6}, {"dblclickEventName",6}, {"checked",1}
};
constexpr GuiField listFields[] = {
    {"fixedItemHeight",7}, {"itemSpacing",7}, {"borderSize",7}, {"selectedItem",2},
    {"delayTime",3}, {"stepScroll",3}, {"keepSelection",1}, {"multiselect",1},
    {"enableDragOrdering",1}, {"selection",7}, {"items",7}, {"vertical",1},
    {"centerSelection",1}, {"scrollSpeed",3}, {"scrollSpeedRangeFactor",3},
    {"activationOnTime",3}, {"activationOffTime",3}, {"slowSelectThreshold",3},
    {"disableSelection",1}
};
constexpr GuiField gridFields[] = {{"itemSpacing",7}, {"borderSize",7}};
constexpr GuiField imageFields[] = {{"picture",6}, {"angle",2}, {"color",5}};
constexpr GuiField labelFields[] = {
    {"textColor",5}, {"spacing",7}, {"text",6}, {"font",6}, {"alignX",3}, {"alignY",3}
};
constexpr GuiField activityFields[] = {{"activity",3}};

struct GuiFieldRange {
    const GuiField* data;
    unsigned size;
    template<std::size_t N>
    constexpr GuiFieldRange(const GuiField (&fields)[N]) : data(fields), size(N) {}
};
template<auto& Base, auto&... Extensions>
GuiField guiField(unsigned id) {
    for (auto fields : {GuiFieldRange(Base), GuiFieldRange(Extensions)...}) {
        if (id < fields.size) return fields.data[id];
        id -= fields.size;
    }
    return {};
}
template<auto& Base, auto&... Extensions>
int __fastcall guiFieldType(void*, void*, unsigned id) {
    return guiField<Base, Extensions...>(id).type;
}
template<auto& Base, auto&... Extensions>
const char* __fastcall guiFieldName(void*, void*, unsigned id) {
    return guiField<Base, Extensions...>(id).name;
}

Byte* guiOwner(const void* view) { return readMember<Byte*>(view, 0x10); }
Byte* guiDerivedOwner(const void* view) { return readMember<Byte*>(view, 0x1c); }
constexpr unsigned measureOffsets[] = {4, 0x10, 0x14, 0x18, 0x1c, 8, 0xc};
float __fastcall measureValue(void* view, void*, unsigned id) {
    return id < 7 ? readMember<float>(guiOwner(view), measureOffsets[id]) : 0.f;
}
int __fastcall setMeasureValue(void* view, void*, unsigned id, float value) {
    if (id >= 7) return 0;
    writeMember(guiOwner(view), measureOffsets[id], value);
    return 1;
}
float __fastcall rectValue(void* view, void*, unsigned id) {
    return id >= 6 && id <= 9 ? readMember<float>(guiOwner(view), (id - 6) * 4) : 0.f;
}
int __fastcall rectAlignment(void* view, void*, unsigned id) {
    if (id != 4 && id != 5) return 0;
    const auto bits = (readMember<unsigned>(guiOwner(view), 0x10) >> (2 * (id - 4))) & 3;
    return bits == 0 ? -1 : bits == 2 ? 1 : 0;
}
int __fastcall setRectAlignment(void* view, void*, unsigned id, int value) {
    if (id != 4 && id != 5) return 0;
    const auto shift = 2 * (id - 4);
    const unsigned bits = value < 0 ? 0 : value > 0 ? 2 : 1;
    auto* owner = guiOwner(view);
    const auto flags = readMember<unsigned>(owner, 0x10);
    writeMember(owner, 0x10, (flags & ~(3u << shift)) | (bits << shift));
    return 1;
}

template<unsigned Offset, unsigned Last>
int __fastcall guiFlag(void* view, void*, unsigned id) {
    if (id < 4 || id > Last) return 0;
    return (readMember<unsigned>(guiOwner(view), Offset) >> (id - 4)) & 1;
}
template<unsigned Offset, unsigned Last>
int __fastcall setGuiFlag(void* view, void*, unsigned id, Byte value) {
    if (id < 4 || id > Last) return 0;
    auto* owner = guiOwner(view);
    const auto flags = readMember<unsigned>(owner, Offset);
    const unsigned mask = 1u << (id - 4);
    writeMember(owner, Offset, value ? flags | mask : flags & ~mask);
    return 1;
}
int __fastcall buttonFlag(void* view, void*, unsigned id) {
    if (id == 11) return readMember<Byte>(guiDerivedOwner(view), 0x1c8);
    return guiFlag<0xf8,7>(view, nullptr, id);
}
int __fastcall setButtonFlag(void* view, void*, unsigned id, Byte value) {
    if (id != 11) return setGuiFlag<0xf8,7>(view, nullptr, id, value);
    writeMember(guiDerivedOwner(view), 0x1c8, value);
    return 1;
}
auto* guiObjectNames() { return raceFrame.get<lrc::foundation::GlobalNameStorage*, 0x1c>(); }
auto* guiEventNames() { return raceFrame.get<lrc::foundation::GlobalNameStorage*, 0x14>(); }
void replaceGuiName(lrc::foundation::GlobalNameStorage* table, void* owner, unsigned offset,
                    const char* text) {
    const int previous = readMember<int>(owner, offset);
    writeMember(owner, offset, lrcGlobalNameAcquire(table, nullptr, text));
    if (previous != -1) lrcGlobalNameRelease(table, nullptr, previous);
}
template<unsigned Offset>
const char* __fastcall guiObjectName(void* view, void*, unsigned id) {
    if (id != 0) return nullptr;
    return lrcGlobalNameText(guiObjectNames(), nullptr, readMember<int>(guiOwner(view), Offset));
}
template<unsigned Offset>
int __fastcall setGuiObjectName(void* view, void*, unsigned id, const char* text) {
    if (id != 0) return 0;
    replaceGuiName(guiObjectNames(), guiOwner(view), Offset, text);
    return 1;
}
const char* __fastcall buttonEventName(void* view, void*, unsigned id) {
    if (id < 8 || id > 10) return guiObjectName<0x190>(view, nullptr, id);
    const int event = readMember<int>(guiDerivedOwner(view), 0x1bc + 4 * (id - 8));
    return lrcGlobalNameText(guiEventNames(), nullptr, event);
}
int __fastcall setButtonEventName(void* view, void*, unsigned id, const char* text) {
    if (id < 8 || id > 10) return setGuiObjectName<0x190>(view, nullptr, id, text);
    replaceGuiName(guiEventNames(), guiDerivedOwner(view), 0x1bc + 4 * (id - 8), text);
    return 1;
}

template<class Method>
Method guiMethod(const void* owner, unsigned offset) {
    return readMember<Method>(readMember<const void*>(owner, 0), offset);
}
int __fastcall selectedListIndex(const void* owner) {
    const auto selection = readMember<ScoreNativeTable<void*>>(owner, 0x1f0);
    if (!selection.count) return -1;
    const auto items = readMember<ScoreNativeTable<void*>>(owner, 0x1b4);
    for (int i = 0; i < items.count; ++i)
        if (items.entries[i] == selection.entries[0]) return i;
    return -1;
}
int __fastcall listSelectedItem(void* view, void*, unsigned id) {
    return id == 11 ? selectedListIndex(guiDerivedOwner(view)) + 1 : 0;
}
int __fastcall setListSelectedItem(void* view, void*, unsigned id, unsigned index) {
    if (id != 11) return 0;
    auto* owner = guiDerivedOwner(view);
    guiMethod<void (__thiscall*)(void*, unsigned)>(owner, 0x90)(owner, index - 1);
    return 1;
}
unsigned listFlagOffset(unsigned id) {
    switch (id) {
    case 14: return 0x1d6;
    case 15: return 0x1d4;
    case 16: return 0x1d5;
    case 19: return 0x1d7;
    case 20: return 0x1d8;
    case 26: return 0x204;
    default: return 0;
    }
}
int __fastcall listFlag(void* view, void*, unsigned id) {
    if (auto offset = listFlagOffset(id)) return readMember<Byte>(guiDerivedOwner(view), offset);
    return guiFlag<0xf8,7>(view, nullptr, id);
}
int __fastcall setListFlag(void* view, void*, unsigned id, Byte value) {
    const auto offset = listFlagOffset(id);
    if (!offset) return setGuiFlag<0xf8,7>(view, nullptr, id, value);
    auto* owner = guiDerivedOwner(view);
    if (id == 14 || id == 15) {
        using Set = void (__thiscall*)(void*, Byte);
        guiMethod<Set>(owner, id == 14 ? 0xc0 : 0xbc)(owner, value);
    } else {
        writeMember(owner, offset, value);
    }
    return 1;
}
unsigned listNumberOffset(unsigned id) {
    switch (id) {
    case 12: return 0x368;
    case 13: return 0x370;
    case 21: return 0x1e8;
    case 22: return 0x1ec;
    case 23: return 0x1dc;
    case 24: return 0x1e0;
    case 25: return 0x1e4;
    default: return 0;
    }
}
float __fastcall listNumber(void* view, void*, unsigned id) {
    const auto offset = listNumberOffset(id);
    return offset ? readMember<float>(guiDerivedOwner(view), offset) : 0.f;
}
void refreshListActivation(Byte* owner) {
    const double on = readMember<float>(owner, 0x1dc);
    if (!(on + readMember<float>(owner, 0x1e0) > 0)) return;
    const int count = readMember<int>(owner, 0x1b8);
    auto table = readMember<ScoreNativeTable<float>>(owner, 0x1c4);
    if (count == table.count) return;
    if (count <= table.capacity) {
        table.count = count;
    } else {
        auto* memory = table.allocator;
        auto* data = static_cast<float*>(memory->methods->reallocate(
            memory, table.entries, count * sizeof(float)));
        const auto bytes = memory->methods->blockSize(memory, data);
        // The original resets the old activation array even if growth fails.
        if (data) {
            table.entries = data;
            table.capacity = bytes / sizeof(float);
            table.count = count;
        }
    }
    writeMember(owner, 0x1c4, table);
    if (table.count > 0) std::fill_n(table.entries, table.count, 0.f);
    const int selected = selectedListIndex(owner);
    if (selected >= 0 && selected < table.count) table.entries[selected] = 1.f;
}
int __fastcall setListNumber(void* view, void*, unsigned id, float value) {
    const auto offset = listNumberOffset(id);
    if (!offset) return 0;
    auto* owner = guiDerivedOwner(view);
    writeMember(owner, offset, value);
    if (id == 23 || id == 24) refreshListActivation(owner);
    return 1;
}

const char* guiText(const void* owner, unsigned offset) {
    const auto text = readMember<ScoreNativeTable<char>>(owner, offset);
    return text.entries && text.count > 0 ? text.entries : "";
}
const char* __fastcall imageText(void* view, void*, unsigned id) {
    return id == 5 ? guiText(guiDerivedOwner(view), 0xe4) : guiObjectName<0xbc>(view, nullptr, id);
}
const char* __fastcall labelText(void* view, void*, unsigned id) {
    if (id == 7) return guiText(guiDerivedOwner(view), 0x110);
    if (id == 8) {
        const auto* font = readMember<const void*>(guiDerivedOwner(view), 0x130);
        return font ? guiText(font, 0x7c) : nullptr;
    }
    return guiObjectName<0xbc>(view, nullptr, id);
}
template<unsigned Id, unsigned Offset>
Word* __fastcall guiColor(void* view, void*, Word* result, unsigned id) {
    *result = id == Id ? readMember<Word>(guiDerivedOwner(view), Offset) : 0;
    return result;
}
Word* __fastcall defaultGuiColor(void*, void*, Word* result, unsigned) {
    *result = 0;
    return result;
}
int __fastcall setLabelColor(void* view, void*, unsigned id, Word color) {
    if (id != 5) return 0;
    writeMember(guiDerivedOwner(view), 0xe4, color);
    return 1;
}
int __fastcall imageAngle(void* view, void*, unsigned id) {
    return id == 6 ? static_cast<int>(readMember<float>(guiDerivedOwner(view), 0x124)) : 0;
}
float __fastcall labelAlignment(void* view, void*, unsigned id) {
    if (id != 9 && id != 10) return 0.f;
    return readMember<float>(guiDerivedOwner(view), id == 9 ? 0x128 : 0x12c);
}
int __fastcall setLabelAlignment(void* view, void*, unsigned id, float value) {
    if (id != 9 && id != 10) return 0;
    writeMember(guiDerivedOwner(view), id == 9 ? 0x128 : 0x12c, value);
    return 1;
}
float __fastcall guiActivity(void* view, void*, unsigned id) {
    return id == 5 ? readMember<float>(guiDerivedOwner(view), 0xec) : 0.f;
}
int __fastcall setGuiActivity(void* view, void*, unsigned id, float value) {
    if (id != 5) return 0;
    // An unordered comparison follows the same branch as a negative value.
    writeMember(guiDerivedOwner(view), 0xec, value >= 0 ? (value > 1 ? 1.f : value) : 0.f);
    return 1;
}

int __fastcall setNodeName(void* view, void*, unsigned id, const char* value) {
    return setGuiObjectName<0xbc>(view, nullptr, id, value);
}
template<unsigned Slot>
void* propertiesOf(void* owner) {
    if (!owner) return nullptr;
    return guiMethod<void* (__thiscall*)(void*)>(owner, Slot)(owner);
}
template<unsigned Slot>
void* __fastcall guiChildAt(void* view, void*, unsigned index) {
    const auto children = readMember<ScoreNativeTable<void*>>(guiOwner(view), 0);
    if (children.count <= 0 || index >= static_cast<unsigned>(children.count)) return nullptr;
    return propertiesOf<Slot>(children.entries[index]);
}

// Each nested view is owned and cached by its parent view. The actual
// measurement or collection lives in the widget, independently of that cache.
template<auto Init, unsigned Size = 0x14, unsigned Allocator = 0x4438>
void* nestedView(void* view, unsigned slot, Byte* owner, unsigned offset) {
    return cachedGuiView<Size, Allocator>(view, slot, [=](void* object) {
        Init(object, nullptr, owner + offset);
    });
}
void* __fastcall rectMeasurement(void* view, void*, unsigned id) {
    if (id >= 4) return nullptr;
    return nestedView<initGuiOwner>(view, 0x14 + 4 * id, guiOwner(view), 0x14 + 0x28 * id);
}
void* __fastcall widgetPropertyView(void* view, void*, unsigned id) {
    switch (id) {
    case 1: return nestedView<initGuiGroup, 0x24>(view, 0x14, guiOwner(view), 0x44);
    case 2: return propertiesOf<0x54>(readMember<void*>(guiOwner(view), 0xfc));
    case 3: return nestedView<initGuiAction>(view, 0x18, guiOwner(view), 0x100);
    default: return nullptr;
    }
}
void* __fastcall nodePropertyView(void* view, void*, unsigned id) {
    switch (id) {
    case 1: return nestedView<initGuiGroup, 0x24>(view, 0x14, guiOwner(view), 4);
    case 2: return propertiesOf<0x24>(readMember<void*>(guiOwner(view), 0xc0));
    case 3: return nestedView<initGuiBinding>(view, 0x18, guiOwner(view), 0xc4);
    default: return nullptr;
    }
}
void* __fastcall listPropertyView(void* view, void*, unsigned id) {
    switch (id) {
    case 8: return nestedView<initGuiOwner>(view, 0x28, guiDerivedOwner(view), 0x24c);
    case 9: return nestedView<initGuiOwner>(view, 0x2c, guiDerivedOwner(view), 0x224);
    case 10: return nestedView<initGuiOwner>(view, 0x30, guiDerivedOwner(view), 0x274);
    case 17: return nestedView<initGuiValue>(view, 0x24, guiDerivedOwner(view), 0x1f0);
    case 18: return nestedView<initGuiValue>(view, 0x20, guiDerivedOwner(view), 0x1b4);
    default: return widgetPropertyView(view, nullptr, id);
    }
}
void* __fastcall gridPropertyView(void* view, void*, unsigned id) {
    if (id == 8) return nestedView<initGuiOwner>(view, 0x20, guiDerivedOwner(view), 0x1d4);
    if (id == 9) return nestedView<initGuiOwner>(view, 0x24, guiDerivedOwner(view), 0x1fc);
    return widgetPropertyView(view, nullptr, id);
}
void* __fastcall labelPropertyView(void* view, void*, unsigned id) {
    if (id == 6) return nestedView<initGuiOwner, 0x14, 0x4430>(view, 0x20, guiDerivedOwner(view), 0xe8);
    return nodePropertyView(view, nullptr, id);
}
void* __fastcall imagePropertyView(void* view, void*, unsigned id) {
    if (id == 1) writeMember(guiDerivedOwner(view), 0x12c, Byte{1});
    return nodePropertyView(view, nullptr, id);
}
} // namespace
