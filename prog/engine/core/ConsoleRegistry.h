#pragma once
#include "../recovery/foundation_containers.h"
#include <cstdint>

namespace lrc::console {

// The original base object contains a vtable word and a signed dispatch
// priority. Host callbacks live separately; their layout is not a native ABI.
struct ProcessorRecord {
    std::uint32_t virtualTable;
    std::int32_t priority;
};
static_assert(sizeof(ProcessorRecord) == 8);

void ConstructProcessor(ProcessorRecord&, std::int32_t priority); // 0067CE70
void DestroyProcessorBase(ProcessorRecord&);                     // 0067B220
void DeleteProcessorBase(ProcessorRecord*, std::uint32_t flags,
                        foundation::ContainerAllocator& heap);  // 0067B228

struct Processor {
    ProcessorRecord& record;
    void* context;
    void (*removed)(Processor&); // original virtual slot +04
    std::uint32_t (*command)(Processor&, char* const* arguments,
                             std::int32_t count); // slot +10; low byte consumes
};

class ProcessorRegistry {
public:
    explicit ProcessorRegistry(foundation::ContainerAllocator&) noexcept;
    ~ProcessorRegistry();
    ProcessorRegistry(const ProcessorRegistry&) = delete;
    ProcessorRegistry& operator=(const ProcessorRegistry&) = delete;

    void Register(Processor*);          // 0067DF00, descending signed priority
    bool Remove(Processor*);            // 0067CD78, remove first occurrence only
    bool RemoveAndNotify(Processor*);   // 0067CDE8, notify after removing
    Processor* At(std::int32_t) const noexcept;
    std::int32_t Count() const noexcept { return storage_.count; }

    // These accessors expose the shared native registry to host composition
    // and reentrant callbacks. They introduce no additional native claims.
    foundation::RawStorage& Storage() noexcept { return storage_; }
    foundation::ContainerAllocator*& Allocator() noexcept { return allocator_; }

private:
    void Append(Processor*);
    foundation::RawStorage storage_;
    foundation::ContainerAllocator* allocator_;
};

} // namespace lrc::console
