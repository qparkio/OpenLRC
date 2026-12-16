#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "RecoveredAcceleratorDisplay.h"
#include "../recovery/foundation.h"
#include <cstring>

namespace lrc::input {
namespace {
void CopyTranslation(AcceleratorLocalization& localization, const char* name, foundation::StringBuffer& output) {
    const auto token = localization.acquire(localization.context, name, true);
    const auto* translated = localization.text(localization.context, token);
    output.Assign(translated);
    localization.release(localization.context, token);
}
AcceleratorGroupRecord* GroupAt(const AcceleratorRuntime& runtime, std::int32_t i) {
    return reinterpret_cast<AcceleratorGroupRecord* const*>(runtime.groups.storage.data)[i];
}
}
void SelectAcceleratorLocalizationScope(AcceleratorRuntime& runtime, AcceleratorGroupRecord& group,
        AcceleratorLocalization& localization) {
    localization.selectScope(localization.context, "/accgrp", true);
    const auto* name = runtime.group.name(runtime.group.context, group);
    localization.selectScope(localization.context, name, true);
}
void CopyAcceleratorGroupTitle(AcceleratorLocalization& localization, foundation::StringBuffer& output) {
    CopyTranslation(localization, "_group", output);
}
bool CopyAcceleratorCommandTitle(AcceleratorRuntime& runtime, AcceleratorGroupRecord& group,
        std::uint32_t command, AcceleratorLocalization& localization, foundation::StringBuffer& output) {
    const auto* name = runtime.group.eventName(runtime.group.context, group, static_cast<std::uint16_t>(command));
    if (!name) return false;
    CopyTranslation(localization, name, output);
    return true; // also true for missing translation and failed String allocation
}
bool CopyAcceleratorCommandShortTitle(AcceleratorRuntime& runtime, AcceleratorGroupRecord& group,
        std::uint32_t command, AcceleratorLocalization& localization, foundation::StringBuffer& output) {
    const auto* name = runtime.group.eventName(runtime.group.context, group, static_cast<std::uint16_t>(command));
    if (!name) return false;
    char path[256] = "_short/";
    if (std::strlen(name) + 8 > sizeof(path))
        throw foundation::StreamError("native accelerator short title overflows its 256-byte path buffer");
    std::strcat(path, name);
    CopyTranslation(localization, path, output);
    return true;
}
AcceleratorHintRecord* ConstructAcceleratorHint(AcceleratorHintRecord& hint, AcceleratorEventId id) {
    hint.virtualTable = 0x00a072f0;
    hint.event = id;
    return &hint;
}
bool IsAcceleratorHintType(std::uint32_t type) {return type == 0x93512c4f;}
void DrawAcceleratorHint(const AcceleratorHintRecord& hint, AcceleratorRuntime& runtime,
        foundation::ContainerAllocator& strings, AcceleratorHintDisplay& display, float x, float y) {
    foundation::StringBuffer title(strings);
    bool found = false;
    for (std::int32_t i = 0; i < runtime.groups.storage.count; ++i) {
        auto* group = GroupAt(runtime, i);
        if (!group || (runtime.group.baseId(runtime.group.context, *group) >> 16) != (hint.event >> 16)) continue;
        display.selectGroupScope(display.context, *GroupAt(runtime, i));
        const auto command = static_cast<std::int32_t>(static_cast<std::int16_t>(hint.event & 0xffff));
        if (display.copyShortTitle(display.context, *GroupAt(runtime, i), command, title) & 255) {found = true;break;}
    }
    if (!found) return;
    // Original 00905EF8 is exactly float 2.0, not a guessed one-pixel offset.
    volatile float shadowX = x + 2.0f, shadowY = y + 2.0f;
    display.setPosition(display.context, shadowX, shadowY);
    volatile float shadowLineStart = x + 2.0f; // recomputed after the position callback in the original
    display.setLineStart(display.context, shadowLineStart);
    display.setColor(display.context, 0xc0000000);
    display.drawText(display.context, title.CStr());
    display.setPosition(display.context, x, y);
    display.setLineStart(display.context, x);
    display.setColor(display.context, 0xffffffff);
    display.drawText(display.context, title.CStr());
}
void InitializeAccelerators(AcceleratorRuntime& runtime, AcceleratorStartupState& state,
        AcceleratorStartupBindings& bindings) {
    state.commandValues[0] = 0; state.commandValues[1] = 1;
    for (std::uint32_t i = 0; i < 25; ++i) state.commandValues[i + 2] = 100 + i;
    state.commandValues[27] = 0x11802db8; state.commandValues[28] = 0xf992b59b;
    runtime.groups.allocator = &bindings.defaultAllocator(bindings.context);
    runtime.groups.storage = {};
    bindings.registerExit(bindings.context, AcceleratorExitOperation::ReleaseGroups);
    runtime.bindingAllocator = &bindings.defaultAllocator(bindings.context);
    runtime.bindings = {};
    bindings.registerExit(bindings.context, AcceleratorExitOperation::ReleaseBindings);
    state.state = 0;
}
void ReleaseAcceleratorGroupsAtExit(AcceleratorRuntime& runtime) {
    if (runtime.groups.storage.data)
        runtime.groups.allocator->release(runtime.groups.allocator->context, runtime.groups.storage.data);
}
void ReleaseAcceleratorBindingsAtExit(AcceleratorRuntime& runtime) {
    if (runtime.bindings.data)
        runtime.bindingAllocator->release(runtime.bindingAllocator->context, runtime.bindings.data);
}
}
