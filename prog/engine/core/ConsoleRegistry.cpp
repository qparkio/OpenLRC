#include "ConsoleRegistry.h"
#include <cstring>

namespace lrc::console {

void ConstructProcessor(ProcessorRecord& record, std::int32_t priority) {
    record.virtualTable = 0x009f8060;
    record.priority = priority;
}

void DestroyProcessorBase(ProcessorRecord& record) {
    record.virtualTable = 0x009f8060;
}

void DeleteProcessorBase(ProcessorRecord* record, std::uint32_t flags,
                         foundation::ContainerAllocator& heap) {
    DestroyProcessorBase(*record);
    if (flags & 1) heap.release(heap.context, record);
}

ProcessorRegistry::ProcessorRegistry(foundation::ContainerAllocator& allocator) noexcept
    : allocator_(&allocator) {
    static_assert(sizeof(Processor*) == 4, "The original registry has x86 pointers");
}

ProcessorRegistry::~ProcessorRegistry() {
    if (storage_.data) allocator_->release(allocator_->context, storage_.data);
}

Processor* ProcessorRegistry::At(std::int32_t index) const noexcept {
    return reinterpret_cast<Processor**>(storage_.data)[index];
}

bool ProcessorRegistry::Remove(Processor* processor) {
    if (!processor) return false;
    for (std::int32_t index = 0; index < storage_.count; ++index) {
        if (At(index) != processor) continue;
        const auto tail = storage_.count - index - 1;
        if (tail > 0) {
            std::memmove(storage_.data + index * 4, storage_.data + (index + 1) * 4,
                         static_cast<std::uint32_t>(tail) * 4);
        }
        --storage_.count;
        return true;
    }
    return false;
}

bool ProcessorRegistry::RemoveAndNotify(Processor* processor) {
    if (!Remove(processor)) return false;
    processor->removed(*processor);
    return true;
}

void ProcessorRegistry::Append(Processor* processor) {
    if (storage_.count + 1 > storage_.capacity) {
        const auto requested = static_cast<std::uint32_t>((storage_.count + 8) / 8 * 8) * 4;
        // Both allocator calls use the captured native allocator, even if a
        // callback changes the process-global allocator pointer meanwhile.
        auto& allocator = *allocator_;
        auto* next = static_cast<unsigned char*>(
            allocator.reallocate(allocator.context, storage_.data, requested));
        const auto actual = allocator.getSize(allocator.context, next);
        if (!next) {
            foundation::InsertRecords(storage_, *allocator_, storage_.count, 1, 4, &processor, 8);
            return;
        }
        storage_.capacity = static_cast<std::int32_t>(actual >> 2);
        storage_.data = next;
    }
    reinterpret_cast<Processor**>(storage_.data)[storage_.count++] = processor;
}

void ProcessorRegistry::Register(Processor* processor) {
    if (!processor) return;
    Remove(processor);
    const auto priority = processor->record.priority;
    for (std::int32_t index = 0; index < storage_.count; ++index) {
        if (priority > At(index)->record.priority) {
            foundation::InsertRecords(storage_, *allocator_, index, 1, 4, &processor, 8);
            return;
        }
    }
    Append(processor);
}

} // namespace lrc::console
