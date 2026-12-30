#pragma once
#include "RaceWidgetEvents.h"

namespace {
namespace widget_control { void destroyBase(void* self); }
namespace widget_rows {
struct Row {
    void** methods;
    Word attributes;
    ScoreNativeTable<char> label;
    ScoreNativeTable<char> command;
};
struct Branch {
    Row row;
    Word attributes;
    ScoreNativeTable<Row*> children;
};
struct Pair {
    void** methods;
    void* list;
    Row* first;
    Row* second;
    ScoreNativeTable<char> name;
};
struct List {
    void** methods;
    Byte prefix[0x380];
    void* listener;
    Byte suffix[0x24];
    void* visual;
    Word flags;
    ScoreNativeTable<Row*> rows;
};
static_assert(sizeof(Row) == 0x28 && offsetof(Branch, children) == 0x2c);
static_assert(offsetof(List, visual) == 0x3ac && offsetof(List, listener) == 0x384);
static_assert(offsetof(List, rows) == 0x3b4 && offsetof(Pair, name) == 0x10);

const char* text(const ScoreNativeTable<char>& string) {
    return string.count > 0 && string.entries ? string.entries : raceText_empty;
}
Row* __fastcall firstRow(const Pair* pair) { return pair->first; }
int __fastcall childCount(const Branch* branch) { return branch->children.count; }
const char* __fastcall secondLabel(Pair* pair) {
    return pair->second ? text(pair->second->label) : raceText_empty;
}
Row* __fastcall child(Branch* branch, void*, int index) {
    auto& rows = branch->children;
    return index >= 0 && index < rows.count ? rows.entries[index] : nullptr;
}

void releaseRow(Row& row) {
    row.command.release();
    row.label.release();
}
void releaseChild(Row* row) {
    if (row) guiMethod<void (__thiscall*)(Row*, unsigned)>(row, 8)(row, 1);
}
// A folder selection borrows the current row from the root tree. Plain
// pairs can instead own two independent rows.
bool containsRow(const Row* tree, const Row* target) {
    if (tree == target) return true;
    if (!tree || tree->methods != lrcVt_00a21a48) return false;
    const auto& children = reinterpret_cast<const Branch*>(tree)->children;
    for (int i = 0; i < children.count; ++i)
        if (containsRow(children.entries[i], target)) return true;
    return false;
}
void __fastcall destroyPair(Pair* pair, void*, unsigned flags) {
    pair->methods = lrcVt_00a21a34;
    if (pair->first && containsRow(pair->second, pair->first)) pair->first = nullptr;
    releaseChild(pair->second);
    releaseChild(pair->first);
    pair->second = pair->first = nullptr;
    pair->name.release();
    pair->methods = lrcVt_00a21a20;
    if (flags & 1) lrc_score_host::releaseAnyMemory(pair);
}
void __fastcall destroyBranch(Branch* branch, void*, unsigned flags) {
    branch->row.methods = lrcVt_00a21a48;
    auto& children = branch->children;
    for (int i = 0; i < children.count; ++i) releaseChild(children.entries[i]);
    children.release();
    releaseRow(branch->row);
    if (flags & 1) lrc_score_host::releaseAnyMemory(branch);
}

int __fastcall selected(List* self, void*, WidgetEvent* event, void*) {
    auto* names = guiEventNames();
    auto id = readMember<int>(event, 0x24);
    if (lrcGlobalNameText(names, nullptr, id) !=
            lrcGlobalNameText(names, nullptr, raceDialogs.get<int, 0xacc>())) return 0;
    auto* listener = self->listener;
    int index = selectedListIndex(self);
    if (!listener || index < 0 || index >= self->rows.count || !self->rows.entries[index]) return 0;
    using Notify = void (__thiscall*)(void*, const char*);
    guiMethod<Notify>(listener, 0xc)(listener, text(self->rows.entries[index]->command));
    return 1;
}
void __fastcall append(List* list, void*, Row* row, void* item) {
    if (list->rows.append(row) < 0) return;
    using AddItem = void (__thiscall*)(void*, void*, int);
    guiMethod<AddItem>(list, 0x78)(list, item, readMember<int>(list, 0x1b8));
}

void __fastcall destroyList(void* self, void*, unsigned flags) {
    writeMember(self, 0, lrcVt_009eb5c0);
    using Delete = void (__thiscall*)(void*, unsigned);
    if (auto* header = readMember<void*>(self, 0x1ac)) {
        guiMethod<Delete>(header, 0)(header, 1);
        writeMember(self, 0x1ac, Word{0});
    }
    auto table = [self](int offset) -> WidgetArray& {
        return *reinterpret_cast<WidgetArray*>(static_cast<Byte*>(self) + offset);
    };
    auto& items = table(0x1b4);
    for (int i = 0; i < items.count; ++i) {
        if (auto* item = items.entries[i]) guiMethod<Delete>(item, 0)(item, 1);
    }
    items.release();
    for (int offset : {0x348, 0x320, 0x2f8, 0x2d0, 0x294, 0x26c, 0x244}) {
        auto* visual = readMember<void*>(self, offset);
        writeMember(self, offset, Word{0});
        if (visual) releaseObject(visual);
    }
    table(0x208).release();
    table(0x1f0).release();
    table(0x1c4).release();
    widget_control::destroyBase(self);
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}
void __fastcall destroyRows(List* list, void*, unsigned flags) {
    list->methods = lrcVt_00a213c0;
    for (int i = 0; i < list->rows.count; ++i) {
        if (auto* row = list->rows.entries[i]) {
            releaseRow(*row);
            lrc_score_host::releaseAnyMemory(row);
        }
    }
    list->rows.release();
    auto* visual = list->visual;
    list->visual = nullptr;
    if (visual) releaseObject(visual);
    destroyList(list, nullptr, flags);
}
} // namespace widget_rows
} // namespace
