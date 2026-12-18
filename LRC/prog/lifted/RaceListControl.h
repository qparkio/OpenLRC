#pragma once
#include "RaceWidgetEvents.h"
#include <algorithm>
#include <cmath>

namespace {
namespace widget_list {
// Same field offsets as GuiVisualListRecord, with the game's own Tab allocator.
struct Highlight {
    int index;
    Byte visible, padding[3];
    Geometry geometry;
};
struct List {
    Byte widget[0x1b4];
    WidgetArray items;
    ScoreNativeTable<float> activation;
    Byte multiple, reorder, keep, vertical, center, padding[3];
    float onTime, offTime, threshold, speed, speedFactor;
    WidgetArray selection;
    int anchor;
    Byte disabled, padding204[3];
    ScoreNativeTable<Highlight> highlights;
    int endMarker;
    float current, target;
    Measure spacing, itemHeight, border;
    Geometry scratch;
    int first, last, hover, dragged;
    Byte held, padding360[3];
    float elapsed, delay;
    Byte repeating, padding36c[3];
    float period;
    Word key, modifiers;
    Byte cleared, padding37c[3];

    bool valid(int i) const { return i >= 0 && i < items.count; }
    void* item(int i) const { return valid(i) ? items.entries[i] : nullptr; }
    int index() const { return selectedListIndex(this); }
    bool animated() const { return double(onTime) + offTime > 0; }
    bool frozen() const { return (readMember<Word>(this, 0xf8) & 1) != 0; }
    Rectangle bounds() const { return readMember<Rectangle>(this, 0x44); }
    double pixels(const Measure& term) { return evaluate(widget, &term); }
    bool isSelected(int i) {
        return guiMethod<Byte (__thiscall*)(void*, int)>(this, 0xb0)(this, i) != 0;
    }
    void unselect(int i) { guiMethod<void (__thiscall*)(void*, int)>(this, 0xa4)(this, i); }
    void scrollToItem(int i) { guiMethod<void (__thiscall*)(void*, int)>(this, 0xc8)(this, i); }
    void range(int a, int b) {
        guiMethod<void (__thiscall*)(void*, int, int)>(this, 0x9c)(this, a, b);
    }
    void scroll(bool back, float amount) {
        guiMethod<void (__thiscall*)(void*, float)>(this, back ? 0x60 : 0x64)(this, amount);
    }
    void changed() { dispatchWidgetEvent(this, raceDialogs.get<int, 0xae4>(), true); }

    template<unsigned Offset>
    bool emit(void* visual, int at) {
        ItemEvent event{};
        event.event.virtualTable = reinterpret_cast<Word>(lrcVt_009eb590);
        event.event.handler = this;
        event.event.propagation = 1;
        event.event.eventClass = raceDialogs.get<int, Offset>();
        event.canSelect = 1;
        event.item = visual;
        event.index = at;
        lrcGlobalNameAddRef(guiEventNames(), nullptr, event.event.eventClass);
        struct Release {
            WidgetEvent& value;
            ~Release() { releaseEventName(&value.eventClass); }
        } release{event.event};
        guiMethod<SendToWidget>(this, 4)(this, &event.event, nullptr);
        return event.canSelect != 0;
    }

    void pointAt(int next) {
        if (!valid(next)) next = -1;
        if (next == hover) return;
        if (auto* previous = item(hover)) {
            writeMember(previous, 0xb8, readMember<Word>(previous, 0xb8) & ~4u);
            emit<0xadc>(previous, hover);
        }
        hover = next;
        if (auto* currentItem = item(hover)) {
            writeMember(currentItem, 0xb8, readMember<Word>(currentItem, 0xb8) | 4u);
            emit<0xad8>(currentItem, hover);
        }
    }

    void prepareActivation() { refreshListActivation(widget); }

    void deselect(void* visual, int slot, int eventIndex) {
        if (slot < 0) return;
        emit<0xac8>(visual, eventIndex);
        // Dispatch can clear or replace the selection.
        if (slot >= selection.count || selection.entries[slot] != visual) return;
        selection.erase(slot);
        if (slot < highlights.count) highlights.erase(slot);
    }
};
static_assert(sizeof(Highlight) == 0xbc && sizeof(List) == 0x380);
static_assert(offsetof(List, selection) == 0x1f0 && offsetof(List, hover) == 0x358);
static_assert(offsetof(List, key) == 0x374 && offsetof(List, itemHeight) == 0x24c);

void __fastcall clearItems(List* list) {
    list->pointAt(-1);
    clear(list);
    list->key = list->modifiers = 0;
    list->current = list->target = 0;
    list->endMarker = -1;
    for (int i = 0; i < list->items.count; ++i)
        if (auto* visual = list->item(i)) guiMethod<void (__thiscall*)(void*, unsigned)>(visual, 0)(visual, 1);
    list->items.release();
    list->cleared = 1;
    list->changed();
}
void __fastcall insert(List* list, void*, void* visual, int index) {
    if (!visual) return;
    list->pointAt(-1);
    auto& items = list->items;
    if (index >= items.count) items.append(visual);
    else lrc_score_host::insertArray(reinterpret_cast<void**>(&items.entries), &items.capacity,
        &items.count, items.allocator, (std::max)(index, 0), 1, sizeof(visual), &visual, 8);
    list->changed();
}
int __fastcall erase(List* list, void*, int index) {
    if (!list->valid(index)) return 0;
    list->pointAt(-1);
    list->unselect(index);
    if (!list->valid(index)) return 0;
    if (auto* visual = list->item(index))
        guiMethod<void (__thiscall*)(void*, unsigned)>(visual, 0)(visual, 1);
    list->items.erase(index);
    list->changed();
    return 1;
}
void __fastcall unselectIndex(List* list, void*, int index) {
    if (auto* item = list->item(index)) list->deselect(item, indexIn(list->selection, item), index);
}
void __fastcall unselectItem(List* list, void*, void* item) {
    const int slot = indexIn(list->selection, item);
    list->deselect(item, slot, slot);
}
void __fastcall unselectAll(List* list) {
    for (int i = 0; i < list->selection.count; ++i) {
        list->emit<0xac8>(list->selection.entries[i], -1);
        if (!list->multiple) break;
    }
    list->selection.release();
    list->highlights.release();
}
void __fastcall selectIndex(List* list, void*, int index, Byte scroll) {
    if (list->isSelected(index)) return list->scrollToItem(index);
    if (!list->multiple) clear(list);
    auto* visual = list->item(index);
    if (!visual) return;
    if (list->animated()) list->prepareActivation();
    else if (!list->emit<0xac4>(visual, index) || list->item(index) != visual) return;
    Highlight record{};
    record.index = index;
    constructGeometry(&record.geometry, nullptr, 0, 0, 5);
    if (list->selection.append(visual) < 0) return;
    if (list->highlights.append(record) < 0) {
        --list->selection.count;
        return;
    }
    if (scroll) list->scrollToItem(index);
}
struct Measures {
    float item, border, spacing, available;
    double stride() const { return double(item) + spacing; }
};
Measures measure(List& list) {
    const auto rect = list.bounds();
    const float border = float(list.pixels(list.border));
    return {float(list.pixels(list.itemHeight)), border, float(list.pixels(list.spacing)),
        float((list.vertical ? rect.height : rect.width) - 2.0 * border)};
}
double extent(List& list, const Measures& m) {
    // The content helper uses the vertical spacing expression on both axes.
    const auto spacing = evaluateVertical(&list.spacing, nullptr,
        readMember<Metrics*>(&list, 0x1a4), reinterpret_cast<Rectangle*>(list.widget + 0x44));
    return (std::max)(0., (m.item + spacing) * list.items.count - spacing);
}
void updateTarget(List& list, const Measures& m) {
    if (list.frozen()) return;
    if (list.center) {
        const int index = list.index();
        list.target = float((double(m.item) - m.available) * .5 + m.stride() * (std::max)(index, 0));
        if (index < 0) list.current = list.target;
    } else {
        const double limit = (std::max)(0., extent(list, m) - m.available);
        list.target = float((std::min)(limit, (std::max)(0., double(list.target))));
    }
    if (!list.speed) list.current = list.target;
}
void visibleRange(List& list, const Measures& m) {
    updateTarget(list, m);
    const double stride = m.stride();
    if (!(stride > 0)) { list.first = 0; list.last = -1; return; }
    list.first = (std::max)(0, int(std::floor(list.current / stride - .5)));
    const int last = int(std::floor((double(list.current) + m.available) / stride + .5));
    list.last = (std::min)((std::max)(last, 0), list.items.count - 1);
}
void __fastcall scrollItem(List* list, void*, int index) {
    if (!readMember<Metrics*>(list, 0x1a4)) return;
    if (index >= list->items.count) list->endMarker = list->items.count - 1;
    if (index < 0) return;
    const auto m = measure(*list);
    if (!list->center) {
        const double start = (std::max)(0., m.stride() * index);
        if (list->target > start) list->target = float(start);
        else if (double(list->target) + m.available < start + m.item)
            list->target = float(start + m.item - m.available);
    }
    visibleRange(*list, m);
    dispatchWidgetEvent(list, raceDialogs.get<int, 0xae0>(), true);
}

void copyConstant(Measure& dest, const Measure& source) {
    auto* cached = readMember<void*>(&dest, 0x20);
    // Temporary row coordinates have no expression cache. Keep the receiver's
    // vtable and trailing padding, replace the coefficients and marker.
    std::memcpy(&dest.constant, &source.constant, 0x21);
    if (cached) releaseObject(cached);
}
void __fastcall layout(List* list) {
    if (!list->items.count) return;
    const auto m = measure(*list);
    visibleRange(*list, m);
    Geometry row{};
    constructGeometry(&row, nullptr, 0, 0, 5);
    const auto rect = list->bounds();
    const auto* metrics = readMember<Metrics*>(list, 0x1a4);
    row.anchorFlags = 0;
    row.width.constant = list->vertical ? rect.width - 2 * m.border : m.item;
    row.height.constant = list->vertical ? m.item : rect.height - 2 * m.border;
    row.x.constant = list->vertical ? m.border : m.border - list->current;
    row.y.constant = list->vertical ? m.border - list->current : m.border;
    computeGeometry(&row, nullptr, metrics, &rect);
    auto& offset = list->vertical ? row.rectangle.y : row.rectangle.x;
    const float origin = offset, stride = float(m.stride());
    offset = float(origin + double(list->first) * stride);
    using Update = void (__thiscall*)(void*, const Metrics*, const Rectangle*);
    for (int i = list->first; i <= list->last; ++i) {
        if (auto* item = list->item(i)) guiMethod<Update>(item, 0x10)(item, metrics, &row.rectangle);
        offset += stride;
    }
    for (int i = 0; i < (std::min)(list->selection.count, list->highlights.count); ++i) {
        auto& h = list->highlights.entries[i];
        h.visible = h.index >= (std::min)(list->first, list->last)
            && h.index <= (std::max)(list->first, list->last);
        if (!h.visible) continue;
        auto& geom = h.geometry;
        geom.rectangle = row.rectangle;
        geom.anchorFlags = row.anchorFlags;
        copyConstant(geom.x, row.x);
        copyConstant(geom.y, row.y);
        copyConstant(geom.width, row.width);
        copyConstant(geom.height, row.height);
        (list->vertical ? geom.rectangle.y : geom.rectangle.x) = float(origin + double(h.index) * stride);
    }
}

struct Input {
    WidgetEvent event;
    void* mouse;
    void* keyboard;
    Word unused, button;
    int action;
    Byte ownsStates;
    template<unsigned Offset>
    bool is() const {
        auto* names = guiEventNames();
        return lrcGlobalNameText(names, nullptr, action) ==
            lrcGlobalNameText(names, nullptr, raceVehicleEffects.get<int, Offset>());
    }
    Word modifiers() const {
        return keyboard ? guiMethod<Word (__thiscall*)(void*)>(keyboard, 8)(keyboard) : 0;
    }
    void position(float* xy) const {
        guiMethod<void (__thiscall*)(void*, float*)>(mouse, 0x14)(mouse, xy);
    }
    bool hit(void* list) const {
        float xy[2];
        position(xy);
        auto* tester = readMember<void*>(list, 0x40);
        using Test = int (__thiscall*)(void*, void*, float*, int);
        return tester && guiMethod<Test>(tester, 0x1c)(tester, list, xy, 1);
    }
};
static_assert(offsetof(Input, action) == 0x24);

enum Key : Word { Home = 0xc7, Up, PageUp, Left = 0xcb, Right = 0xcd, End = 0xcf, Down, PageDown };
void executeKey(List& list) {
    const int old = list.index();
    const int end = list.items.count - 1;
    auto replace = [&](int index) {
        if (list.multiple && (list.modifiers & 3)) list.range(old, index);
        else selectOne(&list, nullptr, index);
    };
    switch (list.key) {
    case Home: replace(0); break;
    case End: replace(end); break;
    case PageUp:
    case PageDown: {
        const int page = list.last - list.first - 1;
        int next;
        if (list.key == PageDown) {
            next = list.last >= end ? end : list.last - 1;
            if (list.isSelected(next) && next < end) next += page;
        } else {
            next = list.first ? list.first + 1 : 0;
            if (list.isSelected(next)) next -= page;
        }
        replace((std::min)(end, (std::max)(next, 0)));
        break;
    }
    case Left: case Right: case Up: case Down: {
        const bool back = list.key == (list.vertical ? Up : Left);
        const int step = back ? -1 : 1;
        if (list.modifiers & 12) {
            list.scroll(back, float(list.pixels(list.itemHeight)));
        } else if (!list.multiple || !list.selection.count) {
            choose(&list, list.valid(old + step) ? old + step : old, 1);
        } else {
            const int next = indexIn(list.items, list.selection.entries[list.selection.count - 1]) + step;
            if (list.valid(next)) replace(next);
            else if (!(list.modifiers & 3)) replace(back ? 0 : end);
        }
        break;
    }
    }
    const int current = list.index();
    if (old != current && list.valid(current)) list.emit<0xacc>(list.item(current), -1);
}
int __fastcall onKeyboard(List* list, void*, Input* event, void*) {
    list->modifiers = event->modifiers();
    const auto key = list->key = event->button;
    switch (key) {
    case Home: case End: case Up: case Down: case Left: case Right: case PageUp: case PageDown: break;
    default: return 0;
    }
    const bool down = event->is<0x134>();
    if (!down && !event->is<0x130>()) return 0;
    if (list->disabled) return 1;
    if (down) list->elapsed = 0;
    if (list->vertical ? (key == Left || key == Right) : (key == Up || key == Down)) return 0;
    list->held = down;
    if (!down) {
        list->repeating = 0;
        executeKey(*list);
    }
    return 1;
}

int __fastcall onMouse(List* list, void*, Input* event, void*) {
    if (list->disabled || !event->mouse) return 0;
    list->cleared = 0;
    const bool down = event->is<0x114>(), up = !down && event->is<0x110>();
    if (down || up) {
        if (!list->center) list->scroll(up, float(list->pixels(list->itemHeight) * .5));
        else {
            const int index = list->index() + (up ? -1 : 1);
            if (list->valid(index)) choose(list, index, 1);
        }
    }
    if (!event->is<0xf4>() && event->hit(list)) focusWidget(list);
    float xy[2];
    event->position(xy);
    const auto rect = list->bounds();
    float coordinate = list->vertical ? xy[1] - rect.y : xy[0] - rect.x;
    coordinate = float(coordinate - list->pixels(list->border));
    if (!list->frozen()) updateTarget(*list, measure(*list));
    coordinate += list->current;
    const double stride = float(list->pixels(list->itemHeight)) + list->pixels(list->spacing);
    int index = stride > 0 ? int(coordinate / stride) : -1;
    if (list->valid(list->dragged) && list->dragged != index) {
        const int to = (std::min)(list->items.count - 1, (std::max)(index, 0));
        std::swap(list->items.entries[list->dragged], list->items.entries[to]);
        list->dragged = to;
    }
    if (list->center && !list->valid(index)) index = list->index();
    const bool released = event->is<0x104>();
    if (list->multiple && list->anchor >= 0 && released) {
        list->range(list->anchor, index);
        captureWidget(nullptr);
        list->anchor = -1;
        return 1;
    }
    if (released) list->dragged = -1;
    if (list->multiple && list->anchor >= 0) {
        if (guiMethod<Byte (__thiscall*)(void*, int)>(event->mouse, 0xc)(event->mouse, 0))
            list->range(list->anchor, index);
        else list->anchor = -1;
    }
    if (!event->hit(list)) {
        list->pointAt(-1);
        if (list->anchor < 0) captureWidget(nullptr);
        return 0;
    }
    list->pointAt(index);
    if (list->anchor < 0) captureWidget(list);
    if (down || up) return 1;
    if (event->is<0xf8>()) {
        if (list->multiple && !(event->modifiers() & 15)) {
            if (list->anchor < 0) {
                list->anchor = index;
                captureWidget(list);
            }
        } else list->anchor = -1;
        if (list->reorder && list->dragged < 0) list->dragged = index;
        return 0;
    }
    const bool doubleClick = event->is<0x124>();
    if (!released && !doubleClick) return 0;
    const int old = list->index();
    if (index >= 0) {
        auto* visual = guiMethod<void* (__thiscall*)(void*, int)>(list, 0xb8)(list, index);
        if (doubleClick) list->emit<0xad4>(visual, index);
        else list->emit<0xad0>(visual, index);
    }
    if (list->cleared) return 0;
    if (!list->multiple) {
        if (old != index && (!list->keep || list->valid(index))) selectOne(list, nullptr, index);
        list->anchor = -1;
    } else if (event->modifiers() & 12) {
        if (list->isSelected(index)) list->unselect(index);
        else choose(list, index, 1);
    } else if (event->modifiers() & 3) list->range(old, index);
    else if (!list->keep || list->valid(index)) selectOne(list, nullptr, index);
    const int current = list->index();
    if (current != old) list->emit<0xacc>(list->item(current), -1);
    return 0;
}

int __fastcall onTime(List* list, void*, WidgetEvent* event, void*) {
    const double dt = readMember<float>(event, 0x14);
    int crossed = -1;
    if (list->animated()) {
        list->prepareActivation();
        const int current = list->index();
        for (int i = 0; i < list->items.count && i < list->activation.count; ++i) {
            auto& value = list->activation.entries[i];
            if (i == current && list->onTime > 0) {
                const float old = value;
                value = float(value + dt / list->onTime);
                if (old < list->threshold && value >= list->threshold) crossed = i;
                if (value > 1) value = 1;
            } else if (i != current && list->offTime > 0) {
                value = float((std::max)(0., value - dt / list->offTime));
            } else value = i == current ? 1.f : 0.f;
            if (auto* item = list->item(i))
                guiMethod<void (__thiscall*)(void*, float)>(item, 0x20)(item, value);
        }
    }
    if (!list->frozen()) {
        updateTarget(*list, measure(*list));
        if (list->speed && dt) {
            const double distance = double(list->target) - list->current;
            const double step = (std::abs(distance) * list->speedFactor + list->speed) * dt;
            if (distance < -step) list->current = float(list->current - step);
            else if (distance > step) list->current = float(list->current + step);
            else list->current = list->target;
        }
    }
    auto* names = guiEventNames();
    if (list->held && lrcGlobalNameText(names, nullptr, event->eventClass) ==
        lrcGlobalNameText(names, nullptr, raceFrame.get<int, 8>())) {
        const double elapsed = list->elapsed + dt;
        list->elapsed = float(elapsed);
        if (elapsed > list->delay || list->repeating) {
            list->repeating = 1;
            if (elapsed > list->period) {
                list->elapsed = 0;
                executeKey(*list);
            }
        }
    }
    if (crossed >= 0) list->emit<0xac4>(list->item(crossed), crossed);
    return 0;
}
int __fastcall cancel(void* self, void*, WidgetEvent*, void*) {
    static_cast<List*>(self)->pointAt(-1);
    captureWidget(nullptr);
    return 0;
}
} // namespace widget_list
} // namespace
