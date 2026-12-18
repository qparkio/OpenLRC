#pragma once
#include "RacePropertyViews.h"
#include "integration/GameFoundationBridge.h"
#include "gui/WidgetConstruction.h"
#include "gui/WidgetLayoutNode.h"
#include "core/RecoveredEvents.h"

namespace {
using Layout = lrc::gui::WidgetLayoutNode;
using Geometry = lrc::gui::WidgetGeometryRecord;
using Metrics = lrc::gui::WidgetGeometryMetrics;
using Rectangle = lrc::gui::WidgetGeometryRectangle;
using Measure = lrc::gui::WidgetGeometryExpression;

double __fastcall evaluateHorizontal(const Measure* value, void*, const Metrics* metrics, const Rectangle* parent) {
    return lrc::gui::EvaluateWidgetHorizontal(*value, metrics, parent);
}
double __fastcall evaluateVertical(const Measure* value, void*, const Metrics* metrics, const Rectangle* parent) {
    return lrc::gui::EvaluateWidgetVertical(*value, metrics, parent);
}
Geometry* __fastcall constructGeometry(Geometry* geometry, void*, float width, float height, Word anchor) {
    lrc::gui::ConstructWidgetGeometry(*geometry, width, height, anchor);
    // Engine construction records the original type ID. Objects used by
    // Win32 virtual calls need the address of this build's method table.
    for (auto* term : {&geometry->x, &geometry->y, &geometry->width, &geometry->height})
        term->opaque00 = reinterpret_cast<Word>(lrcVt_009e7ac0);
    return geometry;
}
void __fastcall computeGeometry(Geometry* geometry, void*, const Metrics* metrics, const Rectangle* parent) {
    lrc::gui::ComputeWidgetGeometry(*geometry, metrics, parent);
}
Layout* __fastcall constructVisual(Layout* visual) {
    visual->properties.virtualTable = reinterpret_cast<Word>(lrcVt_009e7ac4);
    constructGeometry(&visual->properties.geometry, nullptr, 0, 0, 5);
    visual->properties.flags = 0;
    visual->properties.nameId = -1;
    visual->parent = nullptr;
    visual->children = {};
    // The native table uses the game's allocator ABI, not ContainerAllocator.
    writeMember(visual, 0xd0, raceEditor.get<NativeScoreAllocator*, 0x4428>());
    visual->opaqueD4 = 0;
    visual->scopedScale = 0;
    visual->drawingScale = {};
    return visual;
}
void __fastcall updateVisual(Layout* visual, void*, const Metrics* metrics, const Rectangle* parent) {
    auto& geometry = visual->properties.geometry;
    lrc::gui::ComputeWidgetGeometry(geometry, metrics, parent);
    using Update = void (__thiscall*)(Layout*, const Metrics*, const Rectangle*);
    for (int i = 0; i < visual->children.count; ++i) {
        auto* child = reinterpret_cast<Layout**>(visual->children.data)[i];
        if (child) guiMethod<Update>(child, 0x10)(child, metrics, &geometry.rectangle);
    }
}
void __fastcall detachVisual(Layout* visual) {
    lrc::gui::DetachWidgetLayoutNode(*visual);
}
void appendGuiChild(ScoreNativeTable<void*>& children, void* child) {
    if (children.count >= children.capacity) {
        constexpr int growth = 20;
        const int capacity = (children.count / growth + 1) * growth;
        auto* memory = children.allocator;
        auto** next = static_cast<void**>(memory->methods->reallocate(
            memory, children.entries, capacity * sizeof(void*)));
        const auto bytes = memory->methods->blockSize(memory, next);
        if (!next) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&children.entries),
                &children.capacity, &children.count, children.allocator, children.count,
                1, sizeof(void*), &child, growth);
            return;
        }
        children.capacity = bytes / sizeof(void*);
        children.entries = next;
    }
    children.entries[children.count++] = child;
}
void __fastcall attachVisual(Byte* parent, void*, void* child) {
    if (!child) return;
    guiMethod<void (__thiscall*)(void*)>(child, 4)(child);
    appendGuiChild(*reinterpret_cast<ScoreNativeTable<void*>*>(parent + 0xc4), child);
    writeMember(child, 0xc0, parent);
}
template<unsigned Parent, unsigned Slot>
void __fastcall reattachGuiChild(void* child) {
    if (auto* parent = readMember<void*>(child, Parent))
        guiMethod<void (__thiscall*)(void*, void*)>(parent, Slot)(parent, child);
}
void sendWidgetEvent(void* receiver, void* source, int id, bool propagate, void* sender) {
    using Event = lrc::events::PassUpEventRecord;
    Event event{};
    event.virtualTable = reinterpret_cast<Word>(propagate ? lrcVt_009e7a20 : lrcVt_009d6218);
    event.handler = source;
    event.propagation = propagate;
    event.eventClass = id;
    lrcGlobalNameAddRef(guiEventNames(), nullptr, id);
    struct Release {
        Event& event;
        ~Release() {
            if (event.eventClass != -1) lrcGlobalNameRelease(guiEventNames(), nullptr, event.eventClass);
        }
    } release{event};
    using Dispatch = int (__thiscall*)(void*, Event*, void*);
    guiMethod<Dispatch>(receiver, 4)(receiver, &event, sender);
}
void dispatchWidgetEvent(void* widget, int id, bool propagate) {
    sendWidgetEvent(widget, widget, id, propagate, propagate ? nullptr : widget);
}
void __fastcall attachWidget(Byte* parent, void*, void* child) {
    if (!child) return;
    guiMethod<void (__thiscall*)(void*)>(child, 0x24)(child);
    appendGuiChild(*reinterpret_cast<ScoreNativeTable<void*>*>(parent + 0x100), child);
    writeMember(child, 0xfc, parent);
    guiMethod<void (__thiscall*)(void*, Word)>(child, 0x30)(child, readMember<Word>(parent, 0x1a4));
    dispatchWidgetEvent(child, raceDecals.get<int, 0x6c>(), false);
}
void __fastcall removeWidgetChild(Byte* parent, void*, void* child) {
    auto& children = *reinterpret_cast<ScoreNativeTable<void*>*>(parent + 0x100);
    for (int i = children.count - 1; i >= 0; --i) {
        if (children.entries[i] != child) continue;
        --children.count;
        std::memmove(children.entries + i, children.entries + i + 1,
                     (children.count - i) * sizeof(void*));
    }
}
void __fastcall propagateWidgetValue(void* widget, void*, Word value) {
    if (readMember<Byte>(widget, 0x1a8)) return;
    writeMember(widget, 0x1a4, value);
    for (int i = 0; i < readMember<int>(widget, 0x104); ++i) {
        auto* child = readMember<void**>(widget, 0x108)[i];
        if (child) guiMethod<void (__thiscall*)(void*, Word)>(child, 0x30)(child, value);
    }
}
void __fastcall highlightWidget(void* widget, void*, Byte highlight, Byte notify) {
    const Word flags = readMember<Word>(widget, 0xf8);
    writeMember(widget, 0xf8, highlight ? flags | 4u : flags & ~4u);
    if (notify && highlight != ((flags >> 2) & 1))
        dispatchWidgetEvent(widget, highlight ? raceDecals.get<int, 0xa0>() : raceDecals.get<int, 0xa4>(), true);
}
void __fastcall grayWidget(void* widget, void*, Byte gray) {
    const Word flags = readMember<Word>(widget, 0xf8);
    writeMember(widget, 0xf8, gray ? flags | 8u : flags & ~8u);
}

using GuiLookup = void* (__thiscall*)(void*, int*);
template<unsigned Offset, unsigned Slot, bool LiveCount>
void* findInChildren(void* root, int* id) {
    int count = readMember<int>(root, Offset + 4);
    for (int i = 0; i < count; ++i) {
        auto* child = readMember<void**>(root, Offset + 8)[i];
        if (!child) continue;
        if (auto* found = guiMethod<GuiLookup>(child, Slot)(child, id)) return found;
        if constexpr (LiveCount) count = readMember<int>(root, Offset + 4);
    }
    return nullptr;
}
const char* guiNameForId(int id) { return lrcGlobalNameText(guiObjectNames(), nullptr, id); }
void* __fastcall findVisual(void* self, void*, int* id) {
    if (guiNameForId(readMember<int>(self, 0xbc)) == guiNameForId(*id)) return self;
    return findInChildren<0xc4, 0x18, false>(self, id);
}
void* __fastcall findWidget(void* self, void*, int* id) {
    if (guiNameForId(readMember<int>(self, 0x190)) == guiNameForId(*id)) return self;
    return findInChildren<0x100, 0x48, true>(self, id);
}
void* __fastcall findWidgetVisual(void* self, void*, int* id) {
    for (unsigned offset : {0x194, 0x198}) {
        auto* visual = readMember<void*>(self, offset);
        if (visual)
            if (auto* found = guiMethod<GuiLookup>(visual, 0x18)(visual, id)) return found;
    }
    return findInChildren<0x100, 0x34, false>(self, id);
}
template<unsigned Slot, unsigned Name, int Line>
void* requireGuiItem(void* self, int* id) {
    auto* result = guiMethod<GuiLookup>(self, Slot)(self, id);
    if (!result) {
        auto& diagnostics = lrc::game::GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(raceText_prog_engine_gui_gui_cpp, Line);
        const auto* key = guiNameForId(*id);
        diagnostics.FatalWithShutdown(Slot == 0x48 ? raceText_Can_t_find_GuiNode_s_in_sub_tree_of_s
                                                   : raceText_Can_t_find_GuiVisual_s_in_sub_tree_of_s,
                                      key, guiNameForId(readMember<int>(self, Name)));
    }
    return result;
}
void* __fastcall requireVisual(void* self, void*, int* id) {
    return requireGuiItem<0x18, 0xbc, 0x42b>(self, id);
}
void* __fastcall requireWidgetVisual(void* self, void*, int* id) {
    return requireGuiItem<0x34, 0x190, 0x1bd>(self, id);
}
void* __fastcall requireWidget(void* self, void*, int* id) {
    return requireGuiItem<0x48, 0x190, 0x1a8>(self, id);
}
} // namespace
