#include "foundation_global_names.h"
#include <algorithm>
#include <cstring>

namespace lrc::foundation {
namespace {
std::int32_t Increment(std::int32_t value,std::uint32_t amount=1) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(value)+amount);
}
}
const char* GlobalNameEntry::StoredName() const noexcept {
    return text.data&&text.count>0?reinterpret_cast<const char*>(text.data):"";
}
void ConstructGlobalNameStorage(GlobalNameStorage& storage,const char* label,ContainerAllocator& allocator){
    storage.label=label;storage.entries={};storage.entryAllocator=&allocator;
    storage.freeIds={};storage.freeIdAllocator=&allocator;
}
void DestroyGlobalNameEntry(GlobalNameEntry& entry){
    if(entry.text.data)entry.allocator->release(entry.allocator->context,entry.text.data);
}
GlobalNameMap::GlobalNameMap(const char* label,ContainerAllocator& records,ContainerAllocator& strings,GlobalNameCallbacks callbacks)
    :storage_(owned_),strings_(&strings),callbacks_(callbacks){ConstructGlobalNameStorage(storage_,label,records);}
GlobalNameMap::GlobalNameMap(GlobalNameStorage& constructedStorage,ContainerAllocator& strings,GlobalNameCallbacks callbacks)
    :storage_(constructedStorage),strings_(&strings),callbacks_(callbacks){}
GlobalNameMap::~GlobalNameMap(){
    for(std::int32_t i=0;i<storage_.entries.count;++i)DestroyGlobalNameEntry(Entry(i));
    if(storage_.entries.data)storage_.entryAllocator->release(storage_.entryAllocator->context,storage_.entries.data);
    if(storage_.freeIds.data)storage_.freeIdAllocator->release(storage_.freeIdAllocator->context,storage_.freeIds.data);
}
GlobalNameEntry& GlobalNameMap::Entry(std::int32_t id) const noexcept {
    return reinterpret_cast<GlobalNameEntry*>(storage_.entries.data)[id];
}
bool GlobalNameMap::Valid(std::int32_t id) const noexcept{return id>=0&&id<storage_.entries.count;}
void GlobalNameMap::Assign(GlobalNameEntry& entry,const char* value){
    const auto bytes=static_cast<std::int32_t>(value?std::strlen(value)+1:1);
    auto& allocator=*entry.allocator;
    if(bytes>entry.text.capacity){
        auto* replacement=static_cast<unsigned char*>(allocator.reallocate(allocator.context,entry.text.data,static_cast<std::uint32_t>(bytes)));
        const auto actual=allocator.getSize(allocator.context,replacement);
        if(!replacement)return;
        entry.text.capacity=static_cast<std::int32_t>(actual);entry.text.data=replacement;
    }
    entry.text.count=bytes;
    if(value)std::memmove(entry.text.data,value,static_cast<std::uint32_t>(bytes));else entry.text.data[0]=0;
}
std::int32_t GlobalNameMap::Acquire(const char* name){
    if(!name||!*name)return -1;
    for(std::int32_t id=0;id<storage_.entries.count;++id){
        auto& entry=Entry(id);
        if(entry.references!=0&&!std::strcmp(entry.StoredName(),name)){
            // The original inlined lookup increments once at 006DF5EA and the
            // caller increments again at 006DF5C0. Preserve that observed +2.
            entry.references=Increment(entry.references,2);return id;
        }
    }
    if(storage_.freeIds.count){
        const auto id=reinterpret_cast<std::int32_t*>(storage_.freeIds.data)[--storage_.freeIds.count];
        auto& entry=Entry(id);Assign(entry,name);entry.references=Increment(entry.references);return id;
    }
    StringBuffer temporary(*strings_);temporary.Assign(name);
    GlobalNameEntry source{temporary.Storage(),strings_,1};
    auto& entries=storage_.entries;auto& allocator=*storage_.entryAllocator;
    auto id=entries.count;
    if(entries.count+1>entries.capacity){
        const auto requested=static_cast<std::uint32_t>(std::max(entries.count+1,entries.capacity+8))*20;
        const bool fits=callbacks_.allocationHasCapacity(callbacks_.context,entries.data,requested);
        const auto actual=allocator.getSize(allocator.context,entries.data);
        if(fits){
            // 006DF802 has the same invalid bool-as-pointer branch as the core
            // path array. Consistent capacity=floor(usable/20) cannot reach it.
            // Unlike the explicit raw core-startup state, this host owner has
            // a destructor. Keep it destructible by stopping before the native
            // corrupt store. Invalid input is outside native-equivalence scope.
            (void)actual;throw InvalidGlobalNameCapacity();
        }
        id=InsertRecords(entries,allocator,entries.count,1,20,&source,8);
        if(id<0)return id;
    }else ++entries.count;
    auto& entry=Entry(id);entry.allocator=source.allocator;entry.text.capacity=0;entry.text.count=0;
    if(!source.text.count)entry.text.data=nullptr;
    else{
        entry.text.data=static_cast<unsigned char*>(strings_->allocate(strings_->context,static_cast<std::uint32_t>(source.text.count)));
        const auto actual=strings_->getSize(strings_->context,entry.text.data);
        if(entry.text.data){entry.text.capacity=static_cast<std::int32_t>(actual);entry.text.count=source.text.count;
            std::memcpy(entry.text.data,source.text.data,static_cast<std::uint32_t>(source.text.count));}
    }
    entry.references=source.references;return id;
}
void GlobalNameMap::AddRef(std::int32_t id){
    if(Valid(id)&&Entry(id).references>0)Entry(id).references=Increment(Entry(id).references);
}
void GlobalNameMap::AppendFreeId(std::int32_t id){
    auto& free=storage_.freeIds;auto& allocator=*storage_.freeIdAllocator;
    if(free.count+1>free.capacity){
        const auto requested=static_cast<std::uint32_t>((free.count+8)/8*8)*4;
        auto* replacement=static_cast<unsigned char*>(allocator.reallocate(allocator.context,free.data,requested));
        const auto actual=allocator.getSize(allocator.context,replacement);
        if(!replacement){InsertRecords(free,allocator,free.count,1,4,&id,8);return;}
        free.capacity=static_cast<std::int32_t>(actual>>2);free.data=replacement;
    }
    reinterpret_cast<std::int32_t*>(free.data)[free.count++]=id;
}
void GlobalNameMap::Release(std::int32_t id){
    if(!Valid(id))return;
    auto& entry=Entry(id);
    if(entry.references<=0){
        callbacks_.setDiagnosticContext(callbacks_.context,"../..\\prog/engine/core\\GlobNameMap.cpp",108);
        callbacks_.invalidRelease(callbacks_.context,entry.references,entry.StoredName(),id,storage_.label);return;
    }
    --entry.references;if(!entry.references)AppendFreeId(id);
}
const char* GlobalNameMap::Name(std::int32_t id) const noexcept{return Valid(id)&&Entry(id).references>0?Entry(id).StoredName():"";}
std::int32_t GlobalNameMap::ReferenceCount(std::int32_t id) const noexcept{return Valid(id)?Entry(id).references:0;}
}
