#include "ShaderMeshExtraChannelCreate.h"
#include <cstring>
namespace dagor_native::shaders {
std::int32_t CreateShaderMeshExtraChannel(ShaderMeshExtraChannelRuntime& runtime,ShaderMeshExtraChannelInput& input,std::int32_t type,std::int32_t usage,std::int32_t index){
    auto& table=input.extraChannels;auto& storage=table.storage;
    for(std::int32_t i=0;i<storage.count;++i)if(table[i].usage==usage&&table[i].index==index)return -1;
    std::int32_t position=storage.count;
    if(storage.count+1<=storage.capacity)++storage.count;
    else{
        auto& allocator=*table.allocator;const auto capacity=storage.capacity+8;
        const auto resized=runtime.resizeInPlace(runtime.resizeContext,allocator,storage.data,std::uint32_t(capacity)*36);
        const auto bytes=allocator.getSize(allocator.context,storage.data);
        if(resized){storage.capacity=static_cast<std::int32_t>(bytes/36);storage.data=reinterpret_cast<unsigned char*>(std::uintptr_t(resized));++storage.count;throw ShaderMeshExtraChannelStorageBoundary();}
        position=lrc::foundation::InsertRecords(storage,allocator,storage.count,1,36,nullptr,8);
        if(position<0)return position;
    }
    auto& channel=table[position];channel={};channel.corners.allocator=runtime.temporaryArrays;channel.values.allocator=runtime.temporaryArrays;
    channel.type=static_cast<std::uint8_t>(type);
    switch(type){case 1:case 5:channel.stride=4;break;case 2:channel.stride=8;break;case 3:channel.stride=12;break;case 4:channel.stride=16;break;default:channel.stride=0;break;}
    channel.usage=static_cast<std::uint8_t>(usage);channel.index=static_cast<std::uint8_t>(index);
    auto& corners=channel.corners.storage;const auto count=input.faces.storage.count;
    if(count<=corners.capacity){corners.count=count;return position;}
    auto& allocator=*channel.corners.allocator;
    auto* next=static_cast<unsigned char*>(allocator.reallocate(allocator.context,corners.data,std::uint32_t(count)*12));
    const auto bytes=allocator.getSize(allocator.context,next);
    if(next){corners.count=count;corners.capacity=static_cast<std::int32_t>(bytes/12);corners.data=next;return position;}
    // Original destroys both newly constructed tables before removing the record.
    if(channel.values.storage.data)channel.values.allocator->release(channel.values.allocator->context,channel.values.storage.data);
    if(corners.data)allocator.release(allocator.context,corners.data);
    const auto remaining=storage.count-position-1;
    if(remaining>0)std::memmove(&table[position],&table[position+1],std::size_t(remaining)*36);
    --storage.count;return -1;
}
}
