#include "ShaderMeshGpuData.h"
#include <cstring>

namespace dagor_native::shaders {
namespace {
constexpr const char* meshSource="../..\\prog/engine/Shaders\\ShaderMesh.cpp";
const dx9::DriverMethods& DriverMethods(const ShaderMeshDeclarationRuntime& runtime){return *reinterpret_cast<const dx9::DriverMethods*>(runtime.driver->methods);}
const dx9::VertexBufferMethods& VertexMethods(const dx9::VertexBufferRecord* object){if(!object)throw ShaderDeclarationStorageFailure();return *static_cast<const dx9::VertexBufferMethods*>(object->vtableIdentity);}
const dx9::IndexBufferMethods& IndexMethods(const dx9::IndexBufferRecord* object){if(!object)throw ShaderDeclarationStorageFailure();return *static_cast<const dx9::IndexBufferMethods*>(object->vtableIdentity);}
void CopyUpload(void* target,const void* source,std::uint32_t bytes){if(bytes&&!target)throw ShaderDeclarationStorageFailure();if(bytes)std::memcpy(target,source,bytes);}
}
GlobalVertexData::GlobalVertexData(ShaderMeshGpuRuntime& runtime):DObject(runtime.objects),vertices(nullptr),indices(nullptr),declarationIndex(-1),runtime_(runtime){}
GlobalVertexData::~GlobalVertexData() noexcept(false){
    if(vertices)VertexMethods(vertices).Release(vertices);vertices=nullptr;
    if(indices)IndexMethods(indices).Release(indices);indices=nullptr;
}
const char* GlobalVertexData::ClassName()const{return "GlobalVertexData";}
void GlobalVertexData::Upload(GlobalVertexDataSrc& source,ShaderMeshProgress* progress){
    auto& declarationRuntime=runtime_.declarations;
    auto step=[&](std::int32_t line){if(progress)progress->Step(meshSource,line);};
    auto error=[&](std::int32_t line){declarationRuntime.diagnostics.SetContext(meshSource,line);declarationRuntime.diagnostics.FatalWithShutdown("Driver3d error:\n%s",DriverMethods(declarationRuntime).GetDriverDiagnostic(declarationRuntime.driver));};
    declarationIndex=FindOrCreateShaderMeshDeclaration(declarationRuntime,
        reinterpret_cast<const ShaderVertexChannel*>(source.channels.storage.data),source.channels.storage.count,source.property58);
    step(0x483);step(0x489);
    vertices=DriverMethods(declarationRuntime).CreateVertexBuffer(declarationRuntime.driver,0,std::uint32_t(source.vertices.storage.count),0);
    if(!vertices)error(0x48b);
    step(0x48d);
    void* vertexTarget=nullptr;
    if(!VertexMethods(vertices).Lock(vertices,0,0,&vertexTarget,4))error(0x48f);
    step(0x490);
    CopyUpload(vertexTarget,source.vertices.storage.data,std::uint32_t(source.vertices.storage.count));
    step(0x492);
    if(!VertexMethods(vertices).Unlock(vertices))error(0x493);
    step(0x494);
    if(source.property40==0)return;
    if(source.vertexCount<0xffff){
        step(0x49b);
        indices=DriverMethods(declarationRuntime).CreateIndexBuffer(declarationRuntime.driver,std::uint32_t(source.indices16.storage.count)*2,0);
        if(!indices)error(0x49d);
        step(0x49f);
        void* indexTarget=nullptr;
        if(!IndexMethods(indices).Lock16(indices,0,0,&indexTarget,4))error(0x4a1);
        step(0x4a2);
        CopyUpload(indexTarget,source.indices16.storage.data,std::uint32_t(source.indices16.storage.count)*2);
        step(0x4a4);
        if(!IndexMethods(indices).Unlock(indices))error(0x4a5);
        step(0x4a6);return;
    }
    if(source.indices32.storage.count==0){
        auto& s=source.indices32.storage;auto& allocator=*source.indices32.allocator;
        const auto count=source.indices16.storage.count;
        if(count==0){declarationRuntime.diagnostics.SetContext(meshSource,0x4ae);declarationRuntime.diagnostics.FatalWithShutdown("iData32 is empty");return;}
        if(count<=s.capacity)s.count=count;
        else{
            auto* replacement=static_cast<unsigned char*>(allocator.reallocate(allocator.context,s.data,std::uint32_t(count)*4));
            const auto bytes=allocator.getSize(allocator.context,replacement);
            if(replacement){s.data=replacement;s.count=count;s.capacity=static_cast<std::int32_t>(bytes/4);}
        }
        for(std::int32_t i=s.count-1;i>=0;--i){const auto index=source.indices16[i];const std::uint32_t extended=index;std::memcpy(s.data+std::size_t(i)*4,&extended,4);}
        auto& old=source.indices16.storage;
        if(old.data)source.indices16.allocator->release(source.indices16.allocator->context,old.data);
        old={};
    }
    step(0x4b7);
    indices=DriverMethods(declarationRuntime).CreateIndexBuffer(declarationRuntime.driver,std::uint32_t(source.indices32.storage.count)*4,0x200);
    if(!indices)error(0x4b9);
    if(!indices)return;
    step(0x4bc);
    void* indexTarget=nullptr;
    if(!IndexMethods(indices).Lock32(indices,0,0,&indexTarget,4))error(0x4be);
    step(0x4bf);
    CopyUpload(indexTarget,source.indices32.storage.data,std::uint32_t(source.indices32.storage.count)*4);
    step(0x4c1);
    if(!IndexMethods(indices).Unlock(indices))error(0x4c2);
    step(0x4c3);
}
}
