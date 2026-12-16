#include "foundation_ale_search.h"
#include <cstring>
#include <new>

namespace lrc::foundation {
namespace {
bool Separator(unsigned char c) {return c=='/' || c=='\\';}
bool Boundary(unsigned char c) {return Separator(c) || c=='.';}
bool Wildcard(unsigned char c) {return c=='*' || c=='?';}
AleSearchState* State(const FileSearch& result) {
    return reinterpret_cast<AleSearchState*>(static_cast<std::uintptr_t>(result.backendHandle));
}
}
bool AleSearch::Begin(const char* pattern,std::uint32_t flags,FileSearch* result) {
    if (!result) return false;
    // Native overwrites an existing handle without releasing it. The caller
    // must close a previous search before beginning another in this record.
    result->backendHandle=0;
    const auto savedFlags=static_cast<std::uint8_t>(flags);
    if ((savedFlags&0x90)==0x90) return false;
    auto* memory=searches_.allocate(searches_.context,sizeof(AleSearchState));
    if (!memory) return false;
    auto* state=new(memory) AleSearchState;
    state->directoryAllocator=&directories_;
    if (!pattern || std::strlen(pattern)>=sizeof state->pattern)
        throw StreamError("native ALE search pattern exceeds its fixed storage");
    std::strcpy(state->pattern,pattern);state->flags=savedFlags;
    state->directoryPhase=(savedFlags&0x10)?1:0;state->index=0;
    result->backendHandle=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(state));
    if (Advance(*result)) return true;
    DeleteState(state,1);result->backendHandle=0;return false;
}
bool AleSearch::Matches(const char* left,const char* right) const {
    auto* a=reinterpret_cast<const unsigned char*>(left);
    auto* b=reinterpret_cast<const unsigned char*>(right);
    while (*a && *b) {
        // Period and either separator terminate a wildcard run in the other
        // operand. The original applies this symmetrically, without backtrack.
        if (Boundary(*a)) while (Wildcard(*b)) ++b;
        else if (Boundary(*b)) while (Wildcard(*a)) ++a;
        if (!Wildcard(*a) && !Wildcard(*b) && tables_.upper[*a]!=tables_.upper[*b]) return false;
        if (*a=='*' && *b=='*')
            throw StreamError("native ALE comparison stalls on two simultaneous stars");
        if (*a && *a!='*') ++a;
        if (*b && *b!='*') ++b;
    }
    return Wildcard(*a) || Wildcard(*b) || tables_.upper[*a]==tables_.upper[*b];
}
bool AleSearch::AddDirectory(AleSearchState& state) {
    auto& list=state.directories;
    const auto* name=reinterpret_cast<const char*>(workspace_.directory.data());
    for (std::int32_t i=0;i<list.count;++i)
        if (std::strcmp(reinterpret_cast<const char*>(list.data+i*sizeof(AleEntry)),name)==0) return true;
    const auto index=list.count;
    if (index+1>list.capacity) {
        const auto bytes=static_cast<std::uint32_t>((index+8)/8*8)*sizeof(AleEntry);
        auto& allocator=*state.directoryAllocator;
        auto* data=static_cast<std::uint8_t*>(allocator.reallocate(allocator.context,list.data,bytes));
        const auto actual=allocator.getSize(allocator.context,data);
        if (!data) return InsertRecords(list,allocator,index,1,sizeof(AleEntry),workspace_.directory.data(),8)!=-1;
        list.data=data;list.capacity=static_cast<std::int32_t>(actual/sizeof(AleEntry));
    }
    std::memcpy(list.data+std::size_t(index)*sizeof(AleEntry),workspace_.directory.data(),sizeof(AleEntry));
    ++list.count;return true;
}
void AleSearch::SetResult(FileSearch& result,const char* path,std::int32_t bytes,std::uint8_t flags) {
    const char* basename=path;
    for (const char* p=path;*p;++p) if (Separator(static_cast<unsigned char>(*p))) basename=p+1;
    if (std::strlen(basename)>=88) throw StreamError("native ALE result filename exceeds its 88-byte member");
    std::memcpy(result.backendData.data(),&bytes,4);
    std::strcpy(reinterpret_cast<char*>(result.backendData.data()+4),basename);
    result.backendData[92]=flags;
}
bool AleSearch::Advance(FileSearch& result) {
    auto* state=State(result);
    if (!state) throw StreamError("native ALE FindNext requires an open search");
    if (state->directoryPhase) {
        if (state->index==0) {
            state->patternDepth=0;
            for (const char* p=state->pattern;*p;++p)
                if (Separator(static_cast<unsigned char>(*p))) ++state->patternDepth;
            for (std::int32_t i=0;i<count_;++i) {
                if (entries_[i].removed) continue;
                std::int32_t depth=0;std::size_t copied=0;
                for (auto* name=entries_[i].name;*name;++name) {
                    workspace_.directory[copied]=static_cast<std::uint8_t>(*name);
                    if (Separator(static_cast<unsigned char>(*name)) && ++depth>state->patternDepth) break;
                    ++copied;
                }
                workspace_.directory[copied]=0;
                if (depth<=state->patternDepth) continue;
                if (Matches(reinterpret_cast<const char*>(workspace_.directory.data()),state->pattern) &&
                    !AddDirectory(*state)) return false;
            }
        }
        if (state->index<state->directories.count) {
            const auto* name=reinterpret_cast<const char*>(state->directories.data+std::size_t(state->index)*sizeof(AleEntry));
            SetResult(result,name,0,0x10);++state->index;return true;
        }
        state->directoryPhase=0;state->index=0;
    }
    const bool removed=(state->flags&0x80)!=0;
    for (auto i=state->index;i<count_;++i) {
        const auto& entry=entries_[i];
        if (bool(entry.removed)!=removed || !Matches(entry.name,state->pattern)) continue;
        SetResult(result,entry.name,entry.size,entry.removed?0x80:0);state->index=i+1;return true;
    }
    state->index=count_;return false;
}
bool AleSearch::Next(FileSearch& result) {return Advance(result);}
void AleSearch::DeleteState(AleSearchState* state,std::uint32_t flags) {
    if (state->directories.data)
        state->directoryAllocator->release(state->directoryAllocator->context,state->directories.data);
    if (flags&1) searches_.release(searches_.context,state);
}
bool AleSearch::End(FileSearch* result) {
    if (!result) return false;
    if (auto* state=State(*result)) {DeleteState(state,1);result->backendHandle=0;}
    return true;
}
}
