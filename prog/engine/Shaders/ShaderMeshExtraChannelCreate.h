#pragma once
#include "ShaderMeshExtraChannel.h"
#include <stdexcept>
namespace dagor_native::shaders {
struct ShaderMeshExtraChannelInput {
    std::uint8_t unattributed00[0x10];
    ShaderValueTable<ShaderMeshInputFace> faces;
    std::uint8_t unattributed20[0x1c0];
    ShaderValueTable<ShaderMeshExtraChannel> extraChannels;
};
struct ShaderMeshExtraChannelRuntime {
    lrc::foundation::ContainerAllocator*& temporaryArrays;
    void* resizeContext;
    std::uint8_t (*resizeInPlace)(void*,lrc::foundation::ContainerAllocator&,void*,std::uint32_t);
};
struct ShaderMeshExtraChannelStorageBoundary:std::runtime_error {
    ShaderMeshExtraChannelStorageBoundary():std::runtime_error("original extra-channel boolean-to-pointer storage boundary"){}
};
std::int32_t CreateShaderMeshExtraChannel(ShaderMeshExtraChannelRuntime&,ShaderMeshExtraChannelInput&,std::int32_t type,std::int32_t usage,std::int32_t index); //0069E288
#if UINTPTR_MAX==0xffffffffu
static_assert(offsetof(ShaderMeshExtraChannelInput,extraChannels)==0x1e0);
#endif
}
