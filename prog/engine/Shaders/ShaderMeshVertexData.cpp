#include "ShaderMeshVertexData.h"
#include "../include/native_shader_functions.h"
#include <cstring>

namespace dagor_native::shaders {
namespace {
template<class T>void InitializeVertexArray(ShaderValueTable<T>& table,lrc::foundation::ContainerAllocator* allocator){
    table.storage={};table.allocator=allocator;
}
template<class T>void ReleaseVertexArray(ShaderValueTable<T>& table){
    if(table.storage.data)table.allocator->release(table.allocator->context,table.storage.data);
}
template<class T>void LoadVertexArray(ShaderValueTable<T>& table,lrc::foundation::ByteInput& input){
    std::int32_t count;input.Read(&count,4);
    auto& storage=table.storage;
    const auto requested=std::uint32_t(count)*std::uint32_t(sizeof(T));
    if(count<=storage.capacity)storage.count=count;
    else{
        auto& allocator=*table.allocator;
        auto* replacement=static_cast<unsigned char*>(allocator.reallocate(allocator.context,storage.data,requested));
        const auto bytes=allocator.getSize(allocator.context,replacement);
        if(replacement){
            storage.count=count;storage.capacity=static_cast<std::int32_t>(bytes/sizeof(T));storage.data=replacement;
        }
    }
    // The original still requests a read after a failed resize. The supplied
    // stream/allocator boundary determines whether that access can complete.
    if(count)input.Read(storage.data,static_cast<std::int32_t>(requested));
}
}
GlobalVertexDataSrc::GlobalVertexDataSrc(ShaderVertexDataRuntime& runtime):DObject(runtime.objects){
    InitializeVertexArray(vertices,runtime.temporaryArrays);
    InitializeVertexArray(indices16,runtime.temporaryArrays);
    InitializeVertexArray(indices32,runtime.temporaryArrays);
    vertexCount=0;property40=0;property44=0;
    InitializeVertexArray(channels,runtime.temporaryArrays);property58=0;
}
GlobalVertexDataSrc::GlobalVertexDataSrc(ShaderVertexDataRuntime& runtime,const ShaderVertexChannel* source,std::int32_t count)
    :GlobalVertexDataSrc(runtime){
    auto& allocator=*channels.allocator;
    const auto requested=std::uint32_t(count)*std::uint32_t(sizeof(ShaderVertexChannel));
    auto* data=static_cast<unsigned char*>(allocator.allocate(allocator.context,requested));
    const auto bytes=allocator.getSize(allocator.context,data);
    if(data){
        if(channels.storage.data)allocator.release(allocator.context,channels.storage.data);
        channels.storage={static_cast<std::int32_t>(bytes/sizeof(ShaderVertexChannel)),count,data};
        if(requested)std::memcpy(data,source,requested);
    }
    for(std::int32_t i=0;i<channels.storage.count;++i)
        property58=static_cast<std::int32_t>(std::uint32_t(property58)+ShaderParameterStorageSize(channels[i].words[0]));
}
GlobalVertexDataSrc::~GlobalVertexDataSrc() noexcept(false){
    ReleaseVertexArray(channels);ReleaseVertexArray(indices32);
    ReleaseVertexArray(indices16);ReleaseVertexArray(vertices);
}
const char* GlobalVertexDataSrc::ClassName()const{return "GlobalVertexDataSrc";}
void GlobalVertexDataSrc::BindHostDeletion(void* context, void (*destroy)(void*, GlobalVertexDataSrc&)) noexcept {
    hostDeleteContext_ = context;
    hostDelete_ = destroy;
}
void GlobalVertexDataSrc::DeleteThis() {
    if (hostDelete_)
        hostDelete_(hostDeleteContext_, *this);
    else
        lrc::foundation::DObject::DeleteThis();
}
void GlobalVertexDataSrc::Load(lrc::foundation::ByteInput& input){
    LoadVertexArray(vertices,input);LoadVertexArray(indices16,input);
    input.Read(&vertexCount,4);input.Read(&property40,4);
    input.Read(&property58,4);input.Read(&property44,4);
    LoadVertexArray(channels,input);
    if(indices16.storage.count==0&&vertexCount>=0xffff)LoadVertexArray(indices32,input);
}
}
