#include "ShaderMeshDeclarations.h"
#include "../include/native_shader_functions.h"
#include <cstring>

namespace dagor_native::shaders {
namespace {
constexpr const char* declarationSource="../..\\prog/engine/Shaders\\shaders.cpp";
const dx9::DriverMethods& DriverMethods(const ShaderMeshDeclarationRuntime& runtime){
    return *reinterpret_cast<const dx9::DriverMethods*>(runtime.driver->methods);
}
void AppendDeclarationToken(ShaderValueTable<std::uint32_t>& table,std::uint32_t token,std::int32_t quantum){
    auto& s=table.storage;auto& allocator=*table.allocator;
    if(s.count+1>s.capacity){
        const auto bytes=std::uint32_t(((s.count+quantum)/quantum)*quantum)*4;
        auto* next=static_cast<unsigned char*>(allocator.reallocate(allocator.context,s.data,bytes));
        const auto actual=allocator.getSize(allocator.context,next);
        if(!next){
            if(lrc::foundation::InsertRecords(s,allocator,s.count,1,4,&token,quantum)<0)throw ShaderDeclarationStorageFailure();
            return;
        }
        s.data=next;s.capacity=static_cast<std::int32_t>(actual/4);
    }
    std::memcpy(s.data+std::size_t(s.count)*4,&token,4);++s.count;
}
std::int32_t ChannelRegister(ShaderMeshDeclarationRuntime& runtime,const ShaderVertexChannel& channel){
    const auto usage=static_cast<std::int32_t>(channel.words[1]);
    const auto index=static_cast<std::int32_t>(channel.words[2]);
    std::int32_t result=-1;
    if(usage==0)result=index==0?0:15;
    else if(usage==1)result=index==0?3:16;
    else if(usage==2)result=index==0?5:6;
    else if(usage==3&&index>=0&&index<8)result=index+7;
    if(result<0){runtime.diagnostics.SetContext(declarationSource,0xb3);runtime.diagnostics.FatalWithShutdown("unknown shader channel %d,%d",usage,index);}
    return result;
}
}
std::int32_t ShaderMeshChannelStride(const ShaderVertexChannel* channels,std::int32_t count){
    if(!channels)return -1;
    std::uint32_t total=0;
    for(std::int32_t i=0;i<count;++i)total+=ShaderParameterStorageSize(channels[i].words[0]);
    return static_cast<std::int32_t>(total);
}
std::int32_t FindOrCreateShaderMeshDeclaration(ShaderMeshDeclarationRuntime& runtime,const ShaderVertexChannel* channels,std::int32_t count,std::int32_t stride){
    ShaderValueTable<std::uint32_t> tokens{};tokens.allocator=runtime.temporaryArrays;
    struct Cleanup {ShaderValueTable<std::uint32_t>& tokens;~Cleanup(){if(tokens.storage.data)tokens.allocator->release(tokens.allocator->context,tokens.storage.data);}} cleanup{tokens};
    AppendDeclarationToken(tokens,0x20000000,128);
    for(std::int32_t i=0;i<count;++i){
        const auto shaderRegister=ChannelRegister(runtime,channels[i]);
        auto type=channels[i].words[0];
        if(type>0x70000||type%0x10000){
            runtime.diagnostics.SetContext(declarationSource,0xbe);
            runtime.diagnostics.FatalWithShutdown("unknown shader channel type %d",static_cast<std::int32_t>(type));type=0xffffffffu;
        }
        AppendDeclarationToken(tokens,type|0x40000000u|std::uint32_t(shaderRegister),8);
    }
    AppendDeclarationToken(tokens,0xffffffffu,8);
    auto& table=runtime.declarations;auto& storage=table.storage;
    for(std::int32_t i=0;i<storage.count;++i){
        const auto& declaration=table[i];
        if(declaration.tokenCount==tokens.storage.count&&std::memcmp(declaration.tokens,tokens.storage.data,std::size_t(tokens.storage.count)*4)==0)return i;
    }
    std::int32_t index=storage.count;
    if(storage.count+1<=storage.capacity)++storage.count;
    else{
        auto& allocator=*table.allocator;
        const auto requested=std::uint32_t(storage.capacity+8)*16;
        const auto resized=runtime.resizeInPlace(runtime.resizeContext,allocator,storage.data,requested);
        const auto bytes=allocator.getSize(allocator.context,storage.data);
        if(resized){
            // The original stores the zero-extended low return byte as its
            // pointer at 0066560D. Preserve that mutation before reporting the
            // invalid host dereference boundary instead of correcting it.
            storage.capacity=static_cast<std::int32_t>(bytes/16);storage.data=reinterpret_cast<unsigned char*>(std::uintptr_t(resized));++storage.count;
            throw ShaderDeclarationStorageFailure();
        }
        index=lrc::foundation::InsertRecords(storage,allocator,storage.count,1,16,nullptr,8);
        if(index<0)throw ShaderDeclarationStorageFailure();
    }
    table[index]={nullptr,0,-1,0};
    auto* permanent=static_cast<std::uint32_t*>(runtime.arrays->allocate(runtime.arrays->context,std::uint32_t(tokens.storage.count)*4));
    table[index].tokens=permanent;table[index].tokenCount=tokens.storage.count;
    if(!permanent)throw ShaderDeclarationStorageFailure();
    std::memcpy(permanent,tokens.storage.data,std::size_t(tokens.storage.count)*4);
    table[index].stride=stride;
    table[index].driverHandle=DriverMethods(runtime).CreateVertexDeclaration(runtime.driver,reinterpret_cast<const std::uint32_t*>(tokens.storage.data));
    if(table[index].driverHandle==-1){runtime.diagnostics.SetContext(declarationSource,0xcd);runtime.diagnostics.FatalWithShutdown("Driver3d error:\n%s",DriverMethods(runtime).GetDriverDiagnostic(runtime.driver));}
    return index;
}
void DestroyShaderMeshDeclarations(ShaderMeshDeclarationRuntime& runtime){
    auto& table=runtime.declarations;
    for(std::int32_t i=0;i<table.storage.count;++i){
        DriverMethods(runtime).ReleaseVertexDeclaration(runtime.driver,table[i].driverHandle);
        if(table[i].tokens)runtime.arrays->release(runtime.arrays->context,table[i].tokens);
    }
    if(table.storage.data)table.allocator->release(table.allocator->context,table.storage.data);
}
}
