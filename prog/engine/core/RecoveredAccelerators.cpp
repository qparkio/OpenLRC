#include "RecoveredAccelerators.h"
#include "../recovery/foundation.h"
#include "../recovery/foundation_sort.h"
#include <cstring>

namespace lrc::input {
namespace {
std::uint8_t KeyCount(const std::uint8_t* keys) {
    if (!keys[0]) return 0;
    if (!keys[1]) return 1;
    return keys[2] ? 3 : 2;
}
std::int32_t Append(foundation::RawStorage& storage, foundation::ContainerAllocator& allocator,
        std::uint32_t stride, const void* value) {
    if (storage.count + 1 > storage.capacity) {
        const auto bytes = std::uint32_t(((storage.count + 8) / 8) * 8) * stride;
        auto* memory = static_cast<unsigned char*>(allocator.reallocate(allocator.context, storage.data, bytes));
        const auto size = allocator.getSize(allocator.context, memory);
        if (!memory) return foundation::InsertRecords(storage, allocator, storage.count, 1, stride, value, 8);
        storage.capacity = static_cast<std::int32_t>(size / stride);
        storage.data = memory;
    }
    const auto index = storage.count++;
    if (value) std::memcpy(storage.data + std::uint32_t(index) * stride, value, stride);
    return index;
}
void Erase(foundation::RawStorage& storage, std::int32_t index, std::uint32_t stride) {
    const auto following = storage.count - index - 1;
    if (following > 0) std::memmove(storage.data + index * stride,
        storage.data + (index + 1) * stride, std::uint32_t(following) * stride);
    --storage.count;
}
AcceleratorBinding* Bindings(const AcceleratorRuntime& runtime) {
    return reinterpret_cast<AcceleratorBinding*>(runtime.bindings.data);
}
AcceleratorGroupRecord* GroupAt(const AcceleratorRuntime& runtime, std::int32_t index) {
    return reinterpret_cast<AcceleratorGroupRecord* const*>(runtime.groups.storage.data)[index];
}
void MarkGroups(AcceleratorRuntime& runtime, AcceleratorEventId event) {
    for (std::int32_t index = 0; index < runtime.groups.storage.count; ++index) {
        auto* group = GroupAt(runtime, index);
        if (group && (runtime.group.baseId(runtime.group.context, *group) >> 16) == (event >> 16))
            GroupAt(runtime, index)->dirty = 1;
    }
}
int CompareKeys(void*, const void* left, const void* right) {return CompareAcceleratorKeys(left, right);}
}

const char* FormatAcceleratorKeys(std::array<char, 80>& sharedBuffer, GuiInputClassDriver* keyboard,
        const std::uint8_t* keys, std::int32_t count) {
    if (!keyboard) return "-no-kbd-drv-";
    auto* device = keyboard->Device(0);
    if (!device) return "-no-kbd-drv-";
    sharedBuffer[0] = 0;
    const auto append = [&](const char* value) {
        const auto length = std::strlen(sharedBuffer.data()), extra = std::strlen(value);
        if (length + extra >= sharedBuffer.size())
            throw foundation::StreamError("native accelerator key display overflows its 80-byte shared buffer");
        std::memcpy(sharedBuffer.data() + length, value, extra + 1);
    };
    for (std::int32_t index = 0; index < count; ++index) {
        if (!keys[index]) break;
        const auto* name = device->ButtonName(keys[index]);
        append(name ? name : "??");
        // Native separator decision uses the physical three-key limit, not
        // the caller's count. A count1 request can therefore end in " + ".
        if (index + 1 < 3 && keys[index + 1]) append(" + ");
    }
    return sharedBuffer.data();
}
int HexadecimalDigit(std::uint32_t value) {
    value &= 255;
    if (value >= '0' && value <= '9') return int(value - '0');
    if (value >= 'A' && value <= 'F') return int(value - 'A' + 10);
    if (value >= 'a' && value <= 'f') return int(value - 'a' + 10);
    return -1;
}
int CompareAcceleratorKeys(const void* left, const void* right) {
    return int(*static_cast<const std::uint8_t*>(left)) - int(*static_cast<const std::uint8_t*>(right));
}
void RemoveAccelerator(AcceleratorRuntime& runtime, std::uint8_t* keys, AcceleratorEventId event) {
    if (!keys) {
        for (std::int32_t index = 0; index < runtime.bindings.count;) {
            if (Bindings(runtime)[index].event != event) {++index;continue;}
            MarkGroups(runtime, Bindings(runtime)[index].event);
            Erase(runtime.bindings, index, sizeof(AcceleratorBinding));
        }
        return;
    }
    const auto count = KeyCount(keys);
    if (!count) return;
    foundation::SortRecords(keys, count, 1, CompareKeys);
    for (auto index = count; index < 3; ++index) keys[index] = 0;
    for (std::int32_t index = 0; index < runtime.bindings.count; ++index) {
        if (std::memcmp(Bindings(runtime)[index].keys.data(), keys, 3)) continue;
        MarkGroups(runtime, Bindings(runtime)[index].event);
        Erase(runtime.bindings, index, sizeof(AcceleratorBinding));
        return; // non-null path removes only the first matching combination
    }
}
void AddAccelerator(AcceleratorRuntime& runtime, std::uint8_t* keys, AcceleratorEventId event) {
    const auto count = KeyCount(keys);
    if (!count) return;
    RemoveAccelerator(runtime, keys, event);
    const auto index = Append(runtime.bindings, *runtime.bindingAllocator, sizeof(AcceleratorBinding), nullptr);
    if (index < 0) throw foundation::StreamError("native AddAccelerator writes before its buffer after terminal allocation failure");
    auto& binding = Bindings(runtime)[index];
    std::memcpy(binding.keys.data(), keys, 3);
    binding.count = count;
    binding.event = event;
    MarkGroups(runtime, event);
}
AcceleratorEventId FindAccelerator(const AcceleratorRuntime& runtime, std::int32_t incomingKey) {
    for (int count = 3; count > 0; --count) {
        for (std::int32_t index = 0; index < runtime.bindings.count; ++index) {
            const auto& binding = Bindings(runtime)[index];
            if (binding.count != count) continue;
            bool includesIncoming = false;
            int key = 0;
            for (; key < count; ++key) {
                if (binding.keys[key] == incomingKey) includesIncoming = true;
                else if (!runtime.pressedKeys[binding.keys[key]]) break;
            }
            if (key == count && includesIncoming) return binding.event;
        }
    }
    return 0xffffffff;
}
void CollectActiveAccelerators(AcceleratorRuntime& runtime, EventIdList& output) {
    ReleaseEventIdList(output);
    std::array<std::uint8_t, 256> consumed{};
    for (int count = 3; count > 0; --count) {
        for (std::int32_t index = 0; index < runtime.bindings.count; ++index) {
            if (Bindings(runtime)[index].count != count) continue;
            int key = 0;
            for (; key < count; ++key) {
                const auto code = Bindings(runtime)[index].keys[key];
                if (consumed[code] || !runtime.pressedKeys[code]) break;
            }
            if (key != count) continue;
            const auto event = Bindings(runtime)[index].event;
            if (!ContainsEventId(output, event) && AppendEventId(output, event) < 0)
                runtime.diagnostic(runtime.diagnosticContext, AcceleratorDiagnostic::EventListAllocationFailed, 276, nullptr, nullptr);
            // Even a duplicate EventId consumes this combination's keys.
            for (std::uint8_t part = 0; part < Bindings(runtime)[index].count; ++part)
                consumed[Bindings(runtime)[index].keys[part]] = 1;
        }
    }
}
void DispatchAccelerator(AcceleratorRuntime& runtime, AcceleratorEventId event) {
    for (std::int32_t index = 0; index < runtime.groups.storage.count; ++index) {
        auto* group = GroupAt(runtime, index);
        if (group && (runtime.group.baseId(runtime.group.context, *group) >> 16) == (event >> 16))
            runtime.group.dispatch(runtime.group.context, *GroupAt(runtime, index), static_cast<std::uint16_t>(event));
    }
}
bool ContainsEventId(const EventIdList& list, AcceleratorEventId event) {
    const auto* ids = reinterpret_cast<const AcceleratorEventId*>(list.storage.data);
    for (std::int32_t index = 0; index < list.storage.count; ++index) if (ids[index] == event) return true;
    return false;
}
void ReleaseEventIdList(EventIdList& list) {
    if (list.storage.data) list.allocator->release(list.allocator->context, list.storage.data);
    list.storage.data = nullptr;
    list.storage.count = list.storage.capacity = 0;
}
std::int32_t AppendEventId(EventIdList& list, AcceleratorEventId event) {
    return Append(list.storage, *list.allocator, sizeof(event), &event);
}
} // namespace lrc::input
