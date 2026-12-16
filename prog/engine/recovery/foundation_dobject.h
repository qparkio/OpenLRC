#pragma once
#include <cstddef>
#include <cstdint>
#include <stdexcept>

namespace lrc::foundation {
struct DObject32 { std::uint32_t vtable; std::int32_t references; std::uint32_t flags; };
struct DObjectRegistry32 { std::int32_t capacity, count; std::uint32_t objects, allocator; };
static_assert(sizeof(DObject32) == 12);
static_assert(sizeof(DObjectRegistry32) == 16);

// Explicit host allocator adapter. These callbacks correspond to native
// +10 alloc, +08 size, +20 realloc and +24 free; this is not their vtable ABI.
struct ObjectRegistryAllocator {
    void* context;
    void* (*allocate)(void*, std::size_t);
    std::size_t (*size)(void*, void*);
    void* (*reallocate)(void*, void*, std::size_t);
    void (*release)(void*, void*);
};
class DObject;
class DObjectError : public std::runtime_error { public: using std::runtime_error::runtime_error; };

class DObjectRegistry {
public:
    explicit DObjectRegistry(ObjectRegistryAllocator& allocator); // 00688228 registry initialization
    ~DObjectRegistry(); // 00688268 array teardown, does not delete registered objects
    DObjectRegistry(const DObjectRegistry&) = delete;
    DObjectRegistry& operator=(const DObjectRegistry&) = delete;
    void UseAllocator(ObjectRegistryAllocator& allocator) noexcept { requestedAllocator_ = &allocator; }
    std::size_t SlotCount() const noexcept { return count_; }
    std::size_t Capacity() const noexcept { return capacity_; }
    const DObject* At(std::size_t slot) const noexcept { return slot < count_ ? objects_[slot] : nullptr; }
    const ObjectRegistryAllocator& CurrentAllocator() const noexcept { return *allocator_; }
private:
    friend class DObject;
    void Register(DObject* object); // registry part of 00687ED4
    void Unregister(DObject* object); // registry part of 00688090
    DObject** objects_ = nullptr;
    std::size_t count_ = 0, capacity_ = 0;
    ObjectRegistryAllocator *allocator_, *requestedAllocator_;
};

// The semantic base class is deliberately not presented as a native vtable.
// Registry lifetime must exceed object lifetime. Reference count starts at 0;
// Release deletes through a virtual hook when its new signed value is <= 0.
class DObject {
public:
    explicit DObject(DObjectRegistry& registry); // 00687ED4
    virtual ~DObject() noexcept(false); // 00688090
    DObject(const DObject&) = delete;
    DObject& operator=(const DObject&) = delete;
    void AddRef(); // 006880EC, not atomic
    void Release(); // 00688104
    void EnableReferenceTrace(); // 006881E0
    void DisableReferenceTrace(); // 00688280
    std::int32_t ReferenceCount() const noexcept { return references_; }
    std::uint32_t Flags() const noexcept { return flags_; }
    virtual bool IsClass(std::uint32_t id) const noexcept; // 006881FC: base ID 1
    virtual const char* ClassName() const; // 00688220: "DObject"
protected:
    // Native Release invokes deleting destructor slot +00 with flags=1.
    // The default host action is delete this; subclasses may instrument it.
    virtual void DeleteThis(); // 0041AA5C + allocator free boundary
private:
    DObjectRegistry& registry_;
    std::int32_t references_ = 0;
    std::uint32_t flags_ = 0;
};
}
