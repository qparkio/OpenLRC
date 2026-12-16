#pragma once
#include "foundation_containers.h"
#include <stdexcept>

namespace lrc::foundation {
struct GlobalNameEntry {
    RawStorage text;
    ContainerAllocator* allocator;
    std::int32_t references;
    const char* StoredName() const noexcept;
};
struct GlobalNameStorage {
    const char* label;
    RawStorage entries;
    ContainerAllocator* entryAllocator;
    RawStorage freeIds;
    ContainerAllocator* freeIdAllocator;
};
static_assert(sizeof(GlobalNameEntry)==20);
static_assert(sizeof(GlobalNameStorage)==36);
struct GlobalNameCallbacks {
    void* context;
    bool (*allocationHasCapacity)(void*,void*,std::uint32_t); // allocator slot +1C
    void (*setDiagnosticContext)(void*,const char* source,std::int32_t line); // 0079455C
    void (*invalidRelease)(void*,std::int32_t count,const char* name,std::int32_t id,const char* map); // 0079429C
};
class InvalidGlobalNameCapacity final:public std::logic_error {
public:InvalidGlobalNameCapacity():std::logic_error("native global-name growth stores bool 1 as data pointer"){}
};
void ConstructGlobalNameStorage(GlobalNameStorage&,const char* label,ContainerAllocator&); // 006DF4A4
void DestroyGlobalNameEntry(GlobalNameEntry&); // 006DF9AC, releases only text buffer

// Host owner of the entries and both arrays. Storage can be embedded or borrowed
// from an already constructed 36-byte native record. The destructor never frees
// a borrowed record itself. It is a host lifetime adapter, not a newly attributed
// native map-destructor address. Raw() exists for native state inspection.
class GlobalNameMap {
public:
    GlobalNameMap(const char* label,ContainerAllocator& records,ContainerAllocator& strings,GlobalNameCallbacks);
    GlobalNameMap(GlobalNameStorage& constructedStorage,ContainerAllocator& strings,GlobalNameCallbacks);
    ~GlobalNameMap();
    GlobalNameMap(const GlobalNameMap&)=delete;
    GlobalNameMap& operator=(const GlobalNameMap&)=delete;
    std::int32_t Acquire(const char*); // 006DF4D0; existing names gain TWO references
    void AddRef(std::int32_t); // 006DFA14; only positive references increment
    void Release(std::int32_t); // 006DFA3C; zero goes onto LIFO free-ID array
    const char* Name(std::int32_t) const noexcept; // 006DFB6C; inactive/invalid -> ""
    std::int32_t ReferenceCount(std::int32_t) const noexcept; // 006DFBB0
    GlobalNameStorage& Raw() noexcept{return storage_;}
    const GlobalNameStorage& Raw() const noexcept{return storage_;}
    GlobalNameEntry& Entry(std::int32_t) const noexcept;
    void SetStringAllocator(ContainerAllocator& value) noexcept{strings_=&value;} // explicit global-provider adapter
private:
    GlobalNameStorage owned_{};
    GlobalNameStorage& storage_;
    ContainerAllocator* strings_;
    GlobalNameCallbacks callbacks_;
    bool Valid(std::int32_t) const noexcept;
    static void Assign(GlobalNameEntry&,const char*);
    void AppendFreeId(std::int32_t);
};
}
