#pragma once
#include "foundation_ale_archive.h"

namespace lrc::foundation {
// Native search allocation is 192 bytes. Directory candidates retain the
// complete 164-byte shared scratch record, including bytes after its C string.
struct AleSearchState {
    char pattern[164];
    RawStorage directories;
    ContainerAllocator* directoryAllocator;
    std::uint8_t flags, directoryPhase, unused[2];
    std::int32_t index, patternDepth;
};
static_assert(sizeof(AleSearchState)==0xc0,"ALE search layout needs x86");
struct AleSearchWorkspace {
    std::array<std::uint8_t,164> directory{}; // original shared009B6140
};

// Non-owning view of the archive's current directory array. This host context
// is not claimed as an extra native constructor or ABI-compatible object.
class AleSearch {
public:
    AleSearch(const AleEntry* entries,std::int32_t count,FileNameCaseTables& tables,
              ContainerAllocator& directories,FileDescriptorHeap searches,
              AleSearchWorkspace& workspace) noexcept
        : entries_(entries),count_(count),tables_(tables),directories_(directories),
          searches_(searches),workspace_(workspace) {}
    bool Begin(const char* pattern,std::uint32_t flags,FileSearch*); // 007A0C4C / 007A0C6C
    bool Next(FileSearch&); // 007A17A4 / 007A0DE8
    bool End(FileSearch*); // 007A17B8 / 007A17C4
    void DeleteState(AleSearchState*,std::uint32_t flags); // 007A01FC
private:
    bool Advance(FileSearch&); // 007A0DE8
    bool Matches(const char* left,const char* right) const; // original inlined comparator
    bool AddDirectory(AleSearchState&);
    void SetResult(FileSearch&,const char* path,std::int32_t bytes,std::uint8_t flags);
    const AleEntry* entries_;
    std::int32_t count_;
    FileNameCaseTables& tables_;
    ContainerAllocator& directories_;
    FileDescriptorHeap searches_;
    AleSearchWorkspace& workspace_;
};
}
