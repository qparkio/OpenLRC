#pragma once
#include "RaceWidgetRows.h"
#include "RaceListControl.h"

namespace {
namespace widget_control {
int __fastcall onButton(void*, void*, widget_list::Input*, void*);
int __fastcall onWheel(void*, void*, widget_list::Input*, void*);
}
namespace widget_hub {
struct Binding {
    void** methods;
    void* target;
    SendToWidget callback;
};
using Handlers = ScoreNativeTable<Binding>;
struct Group {
    int id;
    Handlers handlers;
};
struct Hub {
    void** methods;
    Word reserved;
    Handlers before;
    Handlers after;
    ScoreNativeTable<Group> groups;
};
static_assert(sizeof(Binding) == 12 && sizeof(Group) == 20);
static_assert(offsetof(Hub, groups) == 0x28 && sizeof(Hub) == 0x38);

void __fastcall destroy(Hub* self, void*, unsigned flags) {
    for (int i = 0; i < self->groups.count; ++i) {
        auto& group = self->groups.entries[i];
        group.handlers.release();
        releaseEventName(&group.id);
    }
    self->groups.release();
    self->after.release();
    self->before.release();
    self->methods = lrcVt_009d6228;
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}

int findGroup(const Hub& hub, int id) {
    // Event names are interned. Distinct handles can refer to the same text.
    auto* names = guiEventNames();
    const auto* key = lrcGlobalNameText(names, nullptr, id);
    for (int i = 0; i < hub.groups.count; ++i)
        if (lrcGlobalNameText(names, nullptr, hub.groups.entries[i].id) == key) return i;
    return -1;
}

template<class Callback>
void subscribe(Hub* hub, int id, Callback callback) {
    int index = findGroup(*hub, id);
    if (index < 0) {
        Group group{id};
        group.handlers.initialize(raceEditor.get<NativeScoreAllocator*, 0x4428>());
        index = hub->groups.append(group);
        if (index < 0) return;
        lrcGlobalNameAddRef(guiEventNames(), nullptr, id);
    }
    hub->groups.entries[index].handlers.append(
        {lrcVt_00a02dd8, hub, reinterpret_cast<SendToWidget>(callback)});
}

void __fastcall registerList(Hub* hub) {
    subscribe(hub, raceFrame.get<int, 8>(), widget_list::onTime);
    subscribe(hub, raceDecals.get<int, 0x90>(), widget_list::onKeyboard);
    subscribe(hub, raceDecals.get<int, 0x80>(), widget_list::onMouse);
    subscribe(hub, raceDecals.get<int, 0x74>(), widget_list::cancel);
}
void __fastcall registerButton(Hub* hub) {
    subscribe(hub, raceDecals.get<int, 0x80>(), widget_control::onButton);
    subscribe(hub, raceDecals.get<int, 0x74>(), widget_list::resetButton<true>);
    subscribe(hub, raceDecals.get<int, 0x88>(), widget_list::resetButton<false>);
}
void __fastcall registerRows(Hub* hub) {
    subscribe(hub, raceDecals.get<int, 0x90>(), lrcTarget_0049627c);
    subscribe(hub, raceDecals.get<int, 0x80>(), widget_rows::selected);
    subscribe(hub, raceFrame.get<int, 8>(), lrcTarget_0049627c);
    subscribe(hub, raceDecals.get<int, 0x74>(), lrcTarget_0049627c);
}
void __fastcall registerControls(Hub* hub) {
    subscribe(hub, raceDecals.get<int, 0x80>(), widget_control::onWheel);
}

template<class Fetch>
int dispatchList(Hub* hub, WidgetEvent* event, Fetch handlers) {
    // Registration during a callback may reallocate both the group and its entries.
    for (int i = handlers().count - 1; i >= 0; --i) {
        const auto& current = handlers();
        if (i >= current.count) continue;
        auto* binding = &current.entries[i];
        const int result = guiMethod<SendToWidget>(binding, 0)(binding, event, hub);
        if (result) return result;
    }
    return 0;
}

int __fastcall dispatch(Hub* hub, void*, WidgetEvent* event, void*) {
    // Handler result 2 stops this hub but allows propagation to the parent.
    if (int result = dispatchList(hub, event, [&]() -> const Handlers& { return hub->before; })) return result == 2 ? 0 : result;
    struct HeldClass {
        int id;
        ~HeldClass() { releaseEventName(&id); }
    } saved{event->eventClass};
    lrcGlobalNameAddRef(guiEventNames(), nullptr, saved.id);
    const int index = findGroup(*hub, saved.id);
    if (index >= 0) {
        const int result = dispatchList(hub, event, [&]() -> const Handlers& { return hub->groups.entries[index].handlers; });
        if (result) return result == 2 ? 0 : result;
    }
    if (int result = dispatchList(hub, event, [&]() -> const Handlers& { return hub->after; })) return result == 2 ? 0 : result;
    using Fallback = int (__thiscall*)(Hub*, WidgetEvent*);
    return guiMethod<Fallback>(hub, 0x1c)(hub, event);
}
} // namespace widget_hub

widget_hub::Hub* __fastcall initEventHub(widget_hub::Hub* hub) {
    hub->methods = lrcVt_00a02ddc;
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4428>();
    hub->before.initialize(heap);
    hub->after.initialize(heap);
    hub->groups.initialize(heap);
    return hub;
}
} // namespace
