#include "../include/native_shader_names.h"
#include <algorithm>
#include <cstring>

namespace dagor_native::shaders {
namespace {
const char* Text(const ShaderGlobalText& value){return value.storage.data && value.storage.count>0?reinterpret_cast<const char*>(value.storage.data):"";}
ShaderGlobalText& Entry(ShaderNameRegistry& registry,std::int32_t index){return reinterpret_cast<ShaderGlobalText*>(registry.storage.data)[index];}
}
std::int32_t InternShaderName(ShaderNameRegistry& registry,const char* name){
    for(std::int32_t i=0;i<registry.storage.count;++i)if(!std::strcmp(Text(Entry(registry,i)),name))return i;
    // Original's local String captures the current provider before any call.
    auto* strings=registry.strings;lrc::foundation::StringBuffer temporary(*strings);
    // A null name creates an unassigned String only on the empty-table path;
    // comparing null against an existing entry is outside native valid input.
    if(name)temporary.Assign(name);
    ShaderGlobalText source{temporary.Storage(),strings};
    auto& storage=registry.storage;auto index=storage.count;
    if(storage.count+1>storage.capacity){
        auto& allocator=*registry.records;
        const auto bytes=static_cast<std::uint32_t>(std::max(storage.count+1,storage.capacity+8))*16u;
        const auto fits=registry.hasCapacity(registry.capacityContext,storage.data,bytes);
        const auto actual=allocator.getSize(allocator.context,storage.data);
        if(fits){
            // 00646D50 zero-extends BL and 00646D6C stores it as the array
            // pointer. Preserve this demonstrated invalid native-state edge
            // as a typed boundary rather than dereferencing address 1.
            (void)actual;throw InvalidShaderNameCapacity();
        }
        index=lrc::foundation::InsertRecords(storage,allocator,storage.count,1,16,&source,8);
        if(index<0)return index;
    }else ++storage.count;
    auto& target=Entry(registry,index);target.allocator=source.allocator;target.storage.capacity=0;target.storage.count=0;
    if(!source.storage.count)target.storage.data=nullptr;
    else{
        auto* next=static_cast<unsigned char*>(strings->allocate(strings->context,static_cast<std::uint32_t>(source.storage.count)));
        const auto actual=strings->getSize(strings->context,next);target.storage.data=next;
        if(!next)return index;
        target.storage.count=source.storage.count;target.storage.capacity=static_cast<std::int32_t>(actual);
        std::memmove(next,source.storage.data,static_cast<std::uint32_t>(source.storage.count));
    }
    return index;
}
void ClearShaderNames(ShaderNameRegistry& registry){
    for(std::int32_t i=0;i<registry.storage.count;++i){
        auto& entry=Entry(registry,i);
        if(entry.storage.data)entry.allocator->release(entry.allocator->context,entry.storage.data);
    }
    if(registry.storage.data)registry.records->release(registry.records->context,registry.storage.data);
    registry.storage.data=nullptr;registry.storage.count=0;registry.storage.capacity=0;
}
} // namespace dagor_native::shaders
