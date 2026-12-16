#include "ConsoleHistory.h"
#include <cstring>

namespace lrc::console {
namespace {
std::int32_t Add(std::int32_t value,std::int32_t delta){return std::int32_t(std::uint32_t(value)+std::uint32_t(delta));}
ConsoleStoredString& At(ConsoleStringArray& values,std::int32_t index){return reinterpret_cast<ConsoleStoredString*>(values.strings.data)[index];}
const char* Text(const ConsoleStoredString& value){return value.bytes.data && value.bytes.count>0?reinterpret_cast<const char*>(value.bytes.data):"";}
void ConstructEmpty(ConsoleStoredString& destination,foundation::ContainerAllocator* allocator){
    destination.bytes={};destination.allocator=allocator;
    foundation::AssignStringStorage(destination.bytes,*allocator,nullptr);
}
void CopyString(ConsoleStoredString& destination,ConsoleStoredString& source){
    auto* allocator=source.allocator;
    destination.allocator=allocator;destination.bytes.count=0;destination.bytes.capacity=0;
    unsigned char* bytes=nullptr;std::uint32_t capacity=0;
    if(source.bytes.count){
        bytes=static_cast<unsigned char*>(allocator->allocate(allocator->context,std::uint32_t(source.bytes.count)));
        capacity=allocator->getSize(allocator->context,bytes);
        destination.bytes.data=bytes;
        if(!bytes)return;
    }else destination.bytes.data=nullptr;
    const auto count=source.bytes.count;
    destination.bytes.count=count;destination.bytes.capacity=std::int32_t(capacity);
    if(count)std::memmove(bytes,source.bytes.data,std::uint32_t(count));
}
void ReleaseString(ConsoleStoredString& value){
    if(value.bytes.data)value.allocator->release(value.allocator->context,value.bytes.data);
}
void RemoveOne(ConsoleStringArray& values,std::int32_t index){
    ReleaseString(At(values,index));
    const auto count=values.strings.count;
    if(count-index-1>0){
        auto* base=values.strings.data;
        std::memmove(base+std::uint32_t(index)*16,base+std::uint32_t(index+1)*16,std::uint32_t(count-index-1)*16);
    }
    values.strings.count=Add(values.strings.count,-1);
}
}
ConsoleStoredString* NextConsoleHistory(ConsoleHistoryContext& context,ConsoleStoredString& result){
    const auto next=Add(context.cursor,1);
    if(next>=context.commands.strings.count){
        context.cursor=-1;ConstructEmpty(result,context.currentStrings);
    }else{
        context.cursor=next;CopyString(result,At(context.commands,next));
    }
    return &result;
}
ConsoleStoredString* PreviousConsoleHistory(ConsoleHistoryContext& context,ConsoleStoredString& result){
    auto previous=Add(context.cursor,-1);
    if(previous < -1)previous=Add(context.commands.strings.count,-1);
    context.cursor=previous;
    if(previous<0)ConstructEmpty(result,context.currentStrings);
    else CopyString(result,At(context.commands,previous));
    return &result;
}
void RememberConsoleCommand(ConsoleHistoryContext& context,const char* text){
    if(!text || !*text)return;
    auto& values=context.commands;
    for(auto index=Add(values.strings.count,-1);index>=0;--index)
        if(!std::strcmp(Text(At(values,index)),text))RemoveOne(values,index);
    context.cursor=-1;
    const auto inserted=foundation::InsertRecords(values.strings,*values.allocator,0,1,16,nullptr,8);
    if(inserted>=0){
        auto& value=At(values,inserted);
        auto* allocator=context.currentStrings;
        value.bytes={};value.allocator=allocator;
        if(!allocator){
            auto& next=context.defaultStrings(context.allocatorContext);
            if(&next!=value.allocator){
                // The manager callback may populate the just-constructed record.
                if(value.bytes.data){
                    auto* copy=static_cast<unsigned char*>(next.allocate(next.context,std::uint32_t(value.bytes.count)));
                    const auto capacity=next.getSize(next.context,copy);
                    if(copy){
                        if(value.bytes.count)std::memmove(copy,value.bytes.data,std::uint32_t(value.bytes.count));
                        ReleaseString(value);
                        value.allocator=&next;value.bytes.data=copy;value.bytes.capacity=std::int32_t(capacity);
                    }
                }else value.allocator=&next;
            }
        }
    }
    // Native still assigns element zero when insertion failed. A nonempty
    // retained array is therefore required for that allocation-failure path.
    auto& first=At(values,0);
    foundation::AssignStringStorage(first.bytes,*first.allocator,text);
    while(values.strings.count>32)RemoveOne(values,values.strings.count-1);
}
}
