#pragma once
#include "RaceWidgetLayout.h"
#include "RaceLua.h"
#include <cstring>

namespace {
using WidgetEvent = lrc::events::EventRecord;
using WidgetArray = ScoreNativeTable<void*>;

void __fastcall removeWidgetParent(void* widget) {
    if (auto* parent = readMember<void*>(widget, 0xfc)) {
        guiMethod<void (__thiscall*)(void*, void*)>(parent, 0x5c)(parent, widget);
        writeMember(widget, 0xfc, Word{0});
    }
}
using SendToWidget = int (__thiscall*)(void*, WidgetEvent*, void*);
int __fastcall routeToChildren(void* self, void*, WidgetEvent* event) {
    auto children = [&] { return readMember<WidgetArray>(readMember<void*>(self, 0x3c), 0x100); };
    for (int i = children().count; i > 0; --i) {
        const auto items = children();
        if (i > items.count) continue;
        if (auto* child = items.entries[i - 1]) {
            const int result = guiMethod<SendToWidget>(child, 4)(child, event, self);
            if (result) return result;
        }
    }
    return 0;
}
int __fastcall routeToParent(void* self, void*, WidgetEvent* event) {
    auto* parent = readMember<void*>(readMember<void*>(self, 0x3c), 0xfc);
    return parent ? guiMethod<SendToWidget>(parent, 4)(parent, event, self) : 0;
}

namespace widget_route {
inline void* dialogFor(void* widget) {
    if (!widget) return nullptr;
    while (auto* parent = readMember<void*>(widget, 0xfc)) widget = parent;
    const auto& dialogs = raceDialogs.get<WidgetArray, 0xaa8>();
    for (int i = 0; i < dialogs.count; ++i) {
        auto* dialog = dialogs.entries[i];
        if (dialog && readMember<void*>(dialog, 0x4c) == widget) return dialog;
    }
    return nullptr;
}
template<unsigned Offset, unsigned Lost, unsigned Gained>
void change(void* widget) {
    auto& dialog = raceDialogs.get<void*, Offset>();
    if (dialog) sendWidgetEvent(dialog, widget, raceDecals.get<int, Lost>(), false, nullptr);
    dialog = dialogFor(widget);
    if (dialog) sendWidgetEvent(dialog, widget, raceDecals.get<int, Gained>(), false, nullptr);
}
void __fastcall destroyEvent(WidgetEvent* event, void*, unsigned flags) {
    event->virtualTable = reinterpret_cast<Word>(lrcVt_009d6218);
    if (event->eventClass != -1) lrcGlobalNameRelease(guiEventNames(), nullptr, event->eventClass);
    if (flags & 1) lrc_score_host::releaseAnyMemory(event);
}
int __fastcall invoke(void* binding, void*, WidgetEvent* event, void* sender) {
    auto* target = readMember<void*>(binding, 4);
    const auto callback = readMember<SendToWidget>(binding, 8);
    return target && callback ? callback(target, event, sender) : 0;
}
} // namespace widget_route
void __fastcall captureWidget(void* widget) { widget_route::change<0xab8, 0x88, 0x84>(widget); }
void __fastcall focusWidget(void* widget) { widget_route::change<0xa98, 0x9c, 0x98>(widget); }
void* __cdecl capturedWidget() {
    auto* dialog = raceDialogs.get<void*, 0xab8>();
    return dialog ? readMember<void*>(dialog, 0x50) : nullptr;
}
void* __cdecl focusedWidget() {
    auto* dialog = raceDialogs.get<void*, 0xa98>();
    return dialog ? readMember<void*>(dialog, 0x54) : nullptr;
}
void __fastcall releaseEventName(int* name) {
    if (*name != -1) lrcGlobalNameRelease(guiEventNames(), nullptr, *name);
}
int __fastcall widgetEventField(WidgetEvent* event, void*, lua_State* state) {
    const auto* key = luaStringAt(state, 1);
    if (!key) return 0;
    if (!std::strcmp(key, raceText_classId)) lua_pushnumber(state, event->eventClass);
    else if (!std::strcmp(key, raceText_className)) lua_pushstring(state, lrcGlobalNameText(guiEventNames(), nullptr, event->eventClass));
    else if (!std::strcmp(key, raceText_from)) {
        auto* origin = event->handler;
        if (origin) guiMethod<void (__thiscall*)(void*, lua_State*)>(origin, 0x18)(origin, state);
        else lua_pushnil(state);
    } else return 0;
    return 1;
}

namespace widget_list {
struct ItemEvent {
    WidgetEvent event;
    Byte canSelect;
    Byte padding[3];
    void* item;
    int index;
    Word scriptLifetime;
};
static_assert(sizeof(ItemEvent) == 0x24 && offsetof(ItemEvent, item) == 0x18);
ItemEvent* __fastcall cloneEvent(const ItemEvent* source) {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4428>();
    auto* storage = heap->methods->allocate(heap, sizeof(ItemEvent));
    if (!storage) return nullptr;
    auto* copy = new (storage) ItemEvent{};
    copy->event.virtualTable = reinterpret_cast<Word>(lrcVt_009eb590);
    copy->event.handler = source->event.handler;
    copy->event.propagation = 1;
    copy->event.eventClass = source->event.eventClass;
    lrcGlobalNameAddRef(guiEventNames(), nullptr, copy->event.eventClass);
    copy->canSelect = 1;
    copy->item = source->item;
    copy->index = source->index;
    return copy;
}
int __fastcall readEvent(ItemEvent* self, void*, lua_State* state) {
    const char* key = luaStringAt(state, 1);
    if (key && !std::strcmp(key, raceText_item)) {
        if (self->item) guiMethod<void (__thiscall*)(void*, lua_State*)>(self->item, 0x34)(self->item, state);
        else lua_pushnil(state);
    } else if (key && !std::strcmp(key, raceText_itemIndex)) lua_pushnumber(state, double(self->index) + 1);
    else if (key && !std::strcmp(key, raceText_canSelect)) lua_pushboolean(state, self->canSelect);
    else return widgetEventField(&self->event, nullptr, state);
    return 1;
}
int __fastcall writeEvent(ItemEvent* self, void*, lua_State* state) {
    const auto* key = luaStringAt(state, 1);
    if (!key || std::strcmp(key, raceText_canSelect))
        return reinterpret_cast<int (__thiscall*)(void*, lua_State*)>(lrcTarget_0048fda8)(self, state);
    self->canSelect = lua_toboolean(state, 2) != 0;
    return 1;
}

inline int indexIn(const WidgetArray& items, const void* item) {
    for (int i = 0; i < items.count; ++i) if (items.entries[i] == item) return i;
    return -1;
}
int __fastcall indexOf(void* self, void*, const void* item) {
    return indexIn(readMember<WidgetArray>(self, 0x1b4), item);
}
void* __fastcall itemAt(void* self, void*, int index) {
    const auto items = readMember<WidgetArray>(self, 0x1b4);
    return index >= 0 && index < items.count ? items.entries[index] : nullptr;
}
int __fastcall containsSelection(void* self, void*, const void* item) {
    return indexIn(readMember<WidgetArray>(self, 0x1f0), item) >= 0;
}
int __fastcall selected(void* self, void*, int index) {
    auto items = readMember<WidgetArray>(self, 0x1b4);
    return index >= 0 && index < items.count && containsSelection(self, nullptr, items.entries[index]);
}
int __fastcall removeItem(void* self, void*, const void* item) {
    if (!item) return 0;
    return guiMethod<int (__thiscall*)(void*, int)>(self, 0x80)(self, indexOf(self, nullptr, item));
}
void* __fastcall find(void* self, void*, int* name) {
    if (auto* result = findWidgetVisual(self, nullptr, name)) return result;
    for (int i = 0; ; ++i) {
        const auto items = readMember<WidgetArray>(self, 0x1b4);
        if (i >= items.count) return nullptr;
        if (auto* item = items.entries[i]) {
            using Find = void* (__thiscall*)(void*, int*);
            if (auto* result = guiMethod<Find>(item, 0x18)(item, name)) return result;
        }
    }
}
inline void clear(void* self) { guiMethod<void (__thiscall*)(void*)>(self, 0xa8)(self); }
inline void choose(void* self, int index, Byte enabled) {
    guiMethod<void (__thiscall*)(void*, int, Byte)>(self, 0x98)(self, index, enabled);
}
void __fastcall selectOne(void* self, void*, int index) {
    clear(self);
    choose(self, index, 1);
}
void __fastcall selectItem(void* self, void*, void* item, Byte enabled) {
    const int index = guiMethod<int (__thiscall*)(void*, void*)>(self, 0xb4)(self, item);
    choose(self, index, enabled);
}
void __fastcall selectRange(void* self, void*, int first, int last) {
    clear(self);
    const int step = first <= last ? 1 : -1;
    for (int i = first; ; i += step) {
        choose(self, i, 1);
        if (i == last) break;
    }
    if (first == last) guiMethod<void (__thiscall*)(void*, int)>(self, 0xc8)(self, first);
}
void __fastcall setMultiple(void* self, void*, Byte enabled) {
    writeMember(self, 0x200, -1);
    clear(self);
    writeMember(self, 0x1d4, enabled);
}
void __fastcall forceSelection(void* self, void*, int index, Byte) { choose(self, index, 1); }
void __fastcall releaseRows(Byte* self) { reinterpret_cast<WidgetArray*>(self + 0x3b4)->release(); }
void __fastcall setRow(void* self, void*, int index) {
    guiMethod<void (__thiscall*)(void*, int, int)>(self, 0xcc)(self, index, 0);
}

void __fastcall setScroll(void* self, void*, float value, Byte notify) {
    writeMember(self, 0x220, value);
    if (notify) dispatchWidgetEvent(self, raceDialogs.get<int, 0xae0>(), true);
}
template<bool forward>
void __fastcall scrollBy(void* self, void*, float delta) {
    const float old = readMember<float>(self, 0x220);
    setScroll(self, nullptr, forward ? old + delta : old - delta, 1);
}
template<bool end>
void __fastcall scrollTo(void* self) {
    setScroll(self, nullptr, end ? 0x1.fffffep+126f : 0.f, 1);
}
inline double evaluate(Byte* self, const Measure* distance) {
    const auto* metrics = readMember<Metrics*>(self, 0x1a4);
    const auto* parent = reinterpret_cast<Rectangle*>(self + 0x44);
    return readMember<Byte>(self, 0x1d7) ? evaluateVertical(distance, nullptr, metrics, parent)
                                        : evaluateHorizontal(distance, nullptr, metrics, parent);
}
inline void scrollMeasured(Byte* self, const Measure* distance, int slot) {
    const float delta = static_cast<float>(evaluate(self, distance));
    guiMethod<void (__thiscall*)(void*, float)>(self, slot)(self, delta);
}
template<bool release>
int __fastcall resetButton(void* self, void*, WidgetEvent*, void*) {
    if (release || capturedWidget() == self) {
        using Set = void (__thiscall*)(void*, int, int);
        guiMethod<Set>(self, 0x3c)(self, 0, 1);
        guiMethod<Set>(self, 0x60)(self, 0, 1);
        if (release) captureWidget(nullptr);
    }
    return 0;
}
} // namespace widget_list

void __fastcall scrollForward(Byte* self, void*, const Measure* distance) {
    widget_list::scrollMeasured(self, distance, 0x64);
}
void __fastcall scrollBackward(Byte* self, void*, const Measure* distance) {
    widget_list::scrollMeasured(self, distance, 0x60);
}
} // namespace
