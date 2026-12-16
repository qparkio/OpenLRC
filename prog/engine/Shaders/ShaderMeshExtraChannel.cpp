#include "ShaderMeshExtraChannel.h"
namespace dagor_native::shaders {
bool ResizeShaderMeshExtraChannelValues(ShaderMeshExtraChannel& channel,std::int32_t elements,std::int32_t type){
    channel.type=static_cast<std::uint8_t>(type);
    std::uint8_t stride=0;
    switch(type){case 1:case 5:stride=4;break;case 2:stride=8;break;case 3:stride=12;break;case 4:stride=16;break;default:break;}
    channel.stride=stride;if(!stride)return false;
    const auto requested=std::uint32_t(elements)*stride;
    auto& storage=channel.values.storage;
    if(static_cast<std::int32_t>(requested)<=storage.capacity){storage.count=static_cast<std::int32_t>(requested);return true;}
    auto& allocator=*channel.values.allocator;
    auto* next=static_cast<unsigned char*>(allocator.reallocate(allocator.context,storage.data,requested));
    const auto capacity=allocator.getSize(allocator.context,next);
    if(!next)return false;
    storage.count=static_cast<std::int32_t>(requested);storage.capacity=static_cast<std::int32_t>(capacity);storage.data=next;return true;
}
}
