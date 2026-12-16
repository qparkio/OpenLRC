#include "RecoveredAcceleratorRegistry.h"
#include "../recovery/foundation.h"
#include <cstring>

namespace lrc::input {
namespace {
AcceleratorGroupRecord*& GroupAt(AcceleratorRuntime& runtime, std::int32_t index) {
    return reinterpret_cast<AcceleratorGroupRecord**>(runtime.groups.storage.data)[index];
}
AcceleratorBinding* Bindings(const AcceleratorRuntime& runtime) {
    return reinterpret_cast<AcceleratorBinding*>(runtime.bindings.data);
}
int CompareNames(const char* a, const char* b) {
    const auto lower = [](unsigned char c) {return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c;};
    for (;;) {
        const auto x = lower(static_cast<unsigned char>(*a++)), y = lower(static_cast<unsigned char>(*b++));
        if (x != y || !x) return x - y;
    }
}
struct LocalEvents {
    EventIdList list;
    explicit LocalEvents(foundation::ContainerAllocator* allocator) : list{{}, allocator} {}
    ~LocalEvents() {ReleaseEventIdList(list);}
};
}
void RegisterAcceleratorGroup(AcceleratorRuntime& runtime, AcceleratorConfiguration& configuration,
        AcceleratorGroupRecord* group) {
    if (!group) return;
    for (std::int32_t i = 0; i < runtime.groups.storage.count; ++i) if (GroupAt(runtime, i) == group) return;
    const auto base = runtime.group.baseId(runtime.group.context, *group);
    for (std::int32_t i = 0; i < runtime.groups.storage.count; ++i) {
        auto* other = GroupAt(runtime, i);
        if (!other || (runtime.group.baseId(runtime.group.context, *other) >> 16) != (base >> 16)) continue;
        const auto* oldName = runtime.group.name(runtime.group.context, *GroupAt(runtime, i));
        const auto* newName = runtime.group.name(runtime.group.context, *group);
        if (CompareNames(oldName, newName)) {
            // Native diagnostic is resumable; it does not reject registration.
            oldName = runtime.group.name(runtime.group.context, *GroupAt(runtime, i));
            newName = runtime.group.name(runtime.group.context, *group);
            runtime.diagnostic(runtime.diagnosticContext, AcceleratorDiagnostic::DuplicateGroup, base >> 16, oldName, newName);
        }
    }
    std::int32_t slot = 0;
    while (slot < runtime.groups.storage.count && GroupAt(runtime, slot)) ++slot;
    if (slot < runtime.groups.storage.count) GroupAt(runtime, slot) = group;
    else {
        static_assert(sizeof(group) == sizeof(AcceleratorEventId), "Original group registry is x86");
        // The pointer Tab and EventIDList use the same original four-byte
        // append operation, including realloc/allocate-copy fallback.
        AppendEventId(runtime.groups, static_cast<AcceleratorEventId>(reinterpret_cast<std::uintptr_t>(group)));
    }
    // The original also loads after a terminal registry allocation failure.
    LoadAcceleratorGroup(runtime, configuration, *group);
}
void LoadAcceleratorGroup(AcceleratorRuntime& runtime, AcceleratorConfiguration& configuration,
        AcceleratorGroupRecord& group) {
    foundation::IniReader ini;
    const auto* name = runtime.group.name(runtime.group.context, group);
    if (!ini.LoadFileAndSelect("hotkey.cfg", name, configuration.reader)) return;
    LocalEvents events(configuration.temporaryAllocator);
    const auto base = runtime.group.baseId(runtime.group.context, group);
    runtime.group.enumerate(runtime.group.context, group, events.list, base);
    for (std::int32_t i = 0; i < events.list.storage.count; ++i) {
        const auto id = reinterpret_cast<const AcceleratorEventId*>(events.list.storage.data)[i];
        const auto* key = runtime.group.eventName(runtime.group.context, group, static_cast<std::uint16_t>(id));
        if (!key) continue;
        const auto* value = ini.GetString(key);
        if (!value) continue;
        while (*value) {
            std::uint8_t keys[3]{};
            int count = 0;
            for (; count < 3; ++count) {
                const int high = HexadecimalDigit(static_cast<unsigned char>(value[0]));
                if (high < 0) break;
                const int low = HexadecimalDigit(static_cast<unsigned char>(value[1]));
                if (low < 0) break;
                keys[count] = static_cast<std::uint8_t>((high << 4) | low);
                value += 2;
            }
            if (!count) ++value;
            else AddAccelerator(runtime, keys, id);
        }
    }
    group.dirty = 0;
}
void UnregisterAcceleratorGroup(AcceleratorRuntime& runtime, AcceleratorConfiguration& configuration,
        AcceleratorGroupRecord* group, bool save) {
    if (!group) return;
    std::int32_t index = 0;
    while (index < runtime.groups.storage.count && GroupAt(runtime, index) != group) ++index;
    if (index == runtime.groups.storage.count) return;
    if (save) SaveAcceleratorGroup(runtime, configuration, *group);
    GroupAt(runtime, index) = nullptr;
    auto count = runtime.groups.storage.count;
    while (count > 0 && !GroupAt(runtime, count - 1)) --count;
    if (count < runtime.groups.storage.count) {
        runtime.groups.storage.count = count;
        auto& allocator = *runtime.groups.allocator;
        configuration.resizeInPlace(allocator.context, runtime.groups.storage.data, std::uint32_t(count) * 4);
        runtime.groups.storage.capacity = static_cast<std::int32_t>(allocator.getSize(allocator.context, runtime.groups.storage.data) / 4);
    }
    LocalEvents events(configuration.temporaryAllocator);
    const auto base = runtime.group.baseId(runtime.group.context, *group);
    runtime.group.enumerate(runtime.group.context, *group, events.list, base);
    for (std::int32_t i = 0; i < runtime.bindings.count;) {
        if (!ContainsEventId(events.list, Bindings(runtime)[i].event)) {++i;continue;}
        const auto following = runtime.bindings.count - i - 1;
        if (following > 0) std::memmove(Bindings(runtime) + i, Bindings(runtime) + i + 1,
            std::size_t(following) * sizeof(AcceleratorBinding));
        --runtime.bindings.count;
    }
}
void UnregisterAcceleratorGroups(AcceleratorRuntime& runtime, AcceleratorConfiguration& configuration,
        AcceleratorEventId id, bool save) {
    for (std::int32_t i = 0; i < runtime.groups.storage.count; ++i) {
        auto* group = GroupAt(runtime, i);
        if (group && (runtime.group.baseId(runtime.group.context, *group) >> 16) == (id >> 16))
            UnregisterAcceleratorGroup(runtime, configuration, GroupAt(runtime, i), save);
    }
}
void SaveDirtyAcceleratorGroups(AcceleratorRuntime& runtime, AcceleratorConfiguration& configuration) {
    for (std::int32_t i = 0; i < runtime.groups.storage.count; ++i) {
        auto* group = GroupAt(runtime, i);
        if (group && group->dirty) SaveAcceleratorGroup(runtime, configuration, *group);
    }
}
void SaveAcceleratorGroup(AcceleratorRuntime& runtime, AcceleratorConfiguration& configuration,
        AcceleratorGroupRecord& group) {
    if (configuration.savesDisabled) return;
    foundation::IniWriter ini(configuration.writer);
    if (!ini.Open("hotkey.cfg")) return;
    if (!ini.SelectSection(runtime.group.name(runtime.group.context, group)))
        runtime.diagnostic(runtime.diagnosticContext, AcceleratorDiagnostic::ConfigSectionFailed, 39, "save_acc", "c.setdiv(g.group_name())");
    LocalEvents events(configuration.temporaryAllocator);
    const auto base = runtime.group.baseId(runtime.group.context, group);
    runtime.group.enumerate(runtime.group.context, group, events.list, base);
    constexpr char hexadecimal[] = "0123456789ABCDEF";
    for (std::int32_t i = 0; i < events.list.storage.count; ++i) {
        const auto id = reinterpret_cast<const AcceleratorEventId*>(events.list.storage.data)[i];
        std::string value;
        for (std::int32_t j = 0; j < runtime.bindings.count; ++j) {
            const auto& binding = Bindings(runtime)[j];
            if (binding.event != id) continue;
            if (!value.empty()) value += ',';
            for (std::uint8_t k = 0; k < binding.count; ++k) {
                if (k >= 3) throw foundation::StreamError("invalid native accelerator key count");
                value += hexadecimal[binding.keys[k] >> 4];
                value += hexadecimal[binding.keys[k] & 15];
            }
        }
        const auto* key = runtime.group.eventName(runtime.group.context, group, static_cast<std::uint16_t>(id));
        if (key) ini.SetString(key, value.c_str(), -1);
    }
    ini.Close(true); // original intentionally ignores write/open failure here
    group.dirty = 0;
}
}
