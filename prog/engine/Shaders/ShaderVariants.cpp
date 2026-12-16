#include "../include/native_shader_variants.h"
#include <cstring>

namespace dagor_native::shaders {
namespace {
void DestroyText(ShaderGlobalText& text){if(text.storage.data)text.allocator->release(text.allocator->context,text.storage.data);}
void ConstructText(ShaderVariantRuntime& runtime,ShaderGlobalText& text){text.storage={};text.allocator=runtime.strings;if(!text.allocator)text.allocator=runtime.fallbackStrings(runtime.fallbackContext);}
std::int32_t ReadInteger(ShaderVariantRuntime& runtime,lrc::foundation::ByteInput& input){input.Read(runtime.serializedInteger,4);return *runtime.serializedInteger;}
void ReadText(ShaderVariantRuntime& runtime,ShaderGlobalText& text,lrc::foundation::ByteInput& input,ShaderSerializedNames& names){const auto id=ReadInteger(runtime,input);lrc::foundation::AssignStringStorage(text.storage,*text.allocator,names.Lookup(id,1));}
template<class T>void ResizePointers(ShaderPointerTable<T>& table,std::int32_t count){
    if(count<0 || static_cast<std::uint32_t>(count)>0x3fffffffu)throw ShaderVariantAllocationFailure();
    if(count>table.storage.capacity){auto& allocator=*table.allocator;
        auto* next=static_cast<unsigned char*>(allocator.reallocate(allocator.context,table.storage.data,static_cast<std::uint32_t>(count)*4u));
        const auto actual=allocator.getSize(allocator.context,next);if(!next)throw ShaderVariantAllocationFailure();
        table.storage.data=next;table.storage.capacity=static_cast<std::int32_t>(actual/4u);
    }
    table.storage.count=count;
}
struct HoleMask {
    lrc::foundation::ContainerAllocator& allocator;unsigned char* data=nullptr;
    HoleMask(ShaderVariantRuntime& runtime,std::int32_t count):allocator(*runtime.temporary){
        if(count){data=static_cast<unsigned char*>(allocator.reallocate(allocator.context,nullptr,static_cast<std::uint32_t>(count)));allocator.getSize(allocator.context,data);if(!data)throw ShaderVariantAllocationFailure();std::memset(data,0,count);}
    }
    void Read(ShaderVariantRuntime& runtime,lrc::foundation::ByteInput& input,std::int32_t count){
        for(auto index=ReadInteger(runtime,input);index!=-1;index=ReadInteger(runtime,input)){
            if(index<0 || index>=count)throw ShaderVariantAllocationFailure();data[index]=1;
        }
    }
    ~HoleMask(){if(data)allocator.release(allocator.context,data);}
};
}
void DeleteShaderVariantRange(ShaderVariantRuntime& runtime,ShaderVariantRange& range,std::uint32_t flags){DestroyText(range.name);if(flags&1)runtime.deleteObject(runtime.deleteContext,&range);}
void ClearShaderVariantRanges(ShaderVariantRuntime& runtime,ShaderVariantInterval& interval){
    auto& table=interval.ranges;for(std::int32_t i=0;i<table.storage.count;++i)if(table[i])DeleteShaderVariantRange(runtime,*table[i],1);
    if(table.storage.data)table.allocator->release(table.allocator->context,table.storage.data);table.storage={};
}
void DestroyShaderVariantInterval(ShaderVariantRuntime& runtime,ShaderVariantInterval& interval){
    ClearShaderVariantRanges(runtime,interval);
    if(interval.ranges.storage.data)interval.ranges.allocator->release(interval.ranges.allocator->context,interval.ranges.storage.data);
    DestroyText(interval.name);
}
void DeleteShaderVariantInterval(ShaderVariantRuntime& runtime,ShaderVariantInterval& interval,std::uint32_t flags){DestroyShaderVariantInterval(runtime,interval);if(flags&1)runtime.deleteObject(runtime.deleteContext,&interval);}
void LoadShaderVariantRange(ShaderVariantRuntime& runtime,ShaderVariantRange& range,lrc::foundation::ByteInput& input,ShaderSerializedNames& names){
    ReadText(runtime,range.name,input,names);input.Read(&runtime.serializedRealWord,4);const auto begin=runtime.serializedRealWord;
    input.Read(&runtime.serializedRealWord,4);range.beginWord=begin;range.endWord=runtime.serializedRealWord;
}
std::int32_t FindShaderVariantRange(const ShaderVariantInterval& interval,float value){
    for(std::int32_t i=0;i<interval.ranges.storage.count;++i){const auto& range=*interval.ranges[i];float begin,end;std::memcpy(&begin,&range.beginWord,4);std::memcpy(&end,&range.endWord,4);
        const auto minimum=end>begin?begin:end;if(!(value>=minimum))continue;
        const auto maximum=begin>end?begin:end;if(value>maximum)continue;
        if(value<end)return i;
    }
    return -1;
}
void LoadShaderVariantInterval(ShaderVariantRuntime& runtime,ShaderVariantInterval& interval,lrc::foundation::ByteInput& input,ShaderSerializedNames& names){
    ReadText(runtime,interval.name,input,names);interval.parameter=ReadInteger(runtime,input);ClearShaderVariantRanges(runtime,interval);
    const auto count=ReadInteger(runtime,input);ResizePointers(interval.ranges,count);HoleMask holes(runtime,count);holes.Read(runtime,input,count);
    for(std::int32_t i=0;i<count;++i){
        if(holes.data[i]){interval.ranges[i]=nullptr;continue;}
        auto* range=static_cast<ShaderVariantRange*>(runtime.objects->allocate(runtime.objects->context,24));
        if(range){ConstructText(runtime,range->name);range->beginWord=0xff7fffff;range->endWord=0x7f7fffff;}
        interval.ranges[i]=range;if(!range)throw ShaderVariantAllocationFailure();
        LoadShaderVariantRange(runtime,*interval.ranges[i],input,names);
    }
}
void ClearShaderVariants(ShaderVariantRuntime& runtime,ShaderVariantTable& table){
    for(std::int32_t i=0;i<table.storage.count;++i)if(table[i])DeleteShaderVariantInterval(runtime,*table[i],1);
    if(table.storage.data)table.allocator->release(table.allocator->context,table.storage.data);table.storage={};
}
void DestroyShaderVariants(ShaderVariantRuntime& runtime,ShaderVariantTable& table){ClearShaderVariants(runtime,table);if(table.storage.data)table.allocator->release(table.allocator->context,table.storage.data);}
void LoadShaderVariants(ShaderVariantRuntime& runtime,ShaderVariantTable& table,lrc::foundation::ByteInput& input,ShaderSerializedNames& names){
    ClearShaderVariants(runtime,table);const auto count=ReadInteger(runtime,input);ResizePointers(table,count);HoleMask holes(runtime,count);holes.Read(runtime,input,count);
    for(std::int32_t i=0;i<count;++i){
        if(holes.data[i]){table[i]=nullptr;continue;}
        auto* interval=static_cast<ShaderVariantInterval*>(runtime.objects->allocate(runtime.objects->context,36));
        if(interval){ConstructText(runtime,interval->name);interval->ranges.storage={};interval->ranges.allocator=runtime.rangeArrays;}
        table[i]=interval;if(!interval)throw ShaderVariantAllocationFailure();
        LoadShaderVariantInterval(runtime,*table[i],input,names);
    }
}
} // namespace dagor_native::shaders
