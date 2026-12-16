#include "../../include/native_dx9_vertex.h"
#include <cstring>

namespace dagor_native::dx9 {
namespace {
bool Report(VertexRuntime& runtime,VertexFailure failure,Result result=0) {
    if(runtime.report) runtime.report(runtime.diagnosticContext,failure,result);
    return false;
}
template<class List> std::int32_t AppendEmpty(List& list,std::uint32_t growth) {
    constexpr auto elementSize=sizeof(*list.entries);
    if(list.count+1>list.capacity) {
        const auto requested=(static_cast<std::uint32_t>(list.count)+growth)/growth*growth*elementSize;
        const auto allocator=list.allocator;
        auto replacement=static_cast<decltype(list.entries)>(
            allocator.reallocate(allocator.context,list.entries,requested));
        auto actual=allocator.getSize(allocator.context,replacement);
        if(!replacement) {
            const auto fallback=list.allocator;
            replacement=static_cast<decltype(list.entries)>(
                fallback.allocate(fallback.context,requested));
            actual=fallback.getSize(fallback.context,replacement);
            if(!replacement) return -1;
            if(list.count) std::memcpy(replacement,list.entries,list.count*elementSize);
            if(list.entries) fallback.release(fallback.context,list.entries);
        }
        list.entries=replacement;
        list.capacity=static_cast<std::int32_t>(actual/elementSize);
    }
    return list.count++;
}
template<class Resource> std::int32_t ReserveHandle(BufferRegistry<Resource>& list,
    std::uint32_t growth) {
    std::int32_t index=0;
    while(index<list.count && list.entries[index]) ++index;
    if(index>=list.count) {
        index=AppendEmpty(list,growth);
        if(index>=0) list.entries[index]=nullptr;
    }
    return index;
}
template<class Resource> void ReleaseHandle(BufferRegistry<Resource>& list,std::int32_t index) {
    if(index<0 || index>=list.count) return;
    auto* resource=list.entries[index];
    if(!resource) return;
    resource->methods->Release(resource);
    // Release may relocate the global pointer table. Reload it for the clear.
    list.entries[index]=nullptr;
}
template<class Resource> void ClearRegistry(BufferRegistry<Resource>& list) {
    for(std::int32_t i=0;i<list.count;++i)
        if(auto* resource=list.entries[i]) resource->methods->Release(resource);
    if(list.entries) list.allocator.release(list.allocator.context,list.entries);
    list.entries=nullptr; list.count=0; list.capacity=0;
}
struct ElementCleanup {
    VertexElementBuffer& elements;
    ~ElementCleanup() {
        if(elements.entries)
            elements.allocator.release(elements.allocator.context,elements.entries);
    }
};
void WriteElement(VertexElementBuffer& output,std::int32_t index,
    std::uint16_t stream,std::uint16_t offset,std::uint8_t type,
    std::uint8_t usage,std::uint8_t usageIndex) {
    output.entries[index].stream=stream;
    output.entries[index].offset=offset;
    output.entries[index].type=type;
    output.entries[index].method=0;
    output.entries[index].usage=usage;
    output.entries[index].usageIndex=usageIndex;
}
}

void ConvertVertexDeclaration(const std::uint32_t* vsd,VertexElementBuffer& output) {
    std::uint32_t stream=0,offset=0;
    for(auto token=*vsd;token!=0xffffffff;token=*++vsd) {
        const auto kind=token&0xe0000000;
        if(kind==0x20000000) { stream=token&15; offset=0; continue; }
        if(kind!=0x40000000) continue;
        if(token&0x10000000) { offset+=((token>>16)&15)*4; continue; }
        const auto reg=token&31;
        std::uint8_t usage=5,usageIndex=static_cast<std::uint8_t>(reg-9);
        if(reg<=4) { usage=static_cast<std::uint8_t>(reg); usageIndex=0; }
        else if(reg<=6) { usage=10; usageIndex=static_cast<std::uint8_t>(reg-5); }
        else if(reg<=14) { usage=5; usageIndex=static_cast<std::uint8_t>(reg-7); }
        else if(reg==15) { usage=0; usageIndex=1; }
        else if(reg==16) { usage=3; usageIndex=1; }
        const auto inputType=(token>>16)&15;
        constexpr std::uint8_t sizes[]={4,8,12,16,4,4,4,8};
        const auto type=static_cast<std::uint8_t>(inputType<8 ? inputType : 17);
        const auto bytes=inputType<8 ? sizes[inputType] : 0;
        const auto index=AppendEmpty(output,32);
        // The stock converter does not check a failed append. Callers must
        // provide allocator backing for the native element write, including
        // its failure behavior; this reconstruction does not invent rollback.
        WriteElement(output,index,static_cast<std::uint16_t>(stream),
            static_cast<std::uint8_t>(offset),type,usage,usageIndex);
        offset+=bytes;
    }
}
std::int32_t CreateVertexDeclaration(VertexRuntime& runtime,const std::uint32_t* vsd) {
    if(!vsd) { Report(runtime,VertexFailure::NullDeclaration); return -1; }
    const auto handle=ReserveHandle(runtime.declarations,512);
    if(handle<0) { Report(runtime,VertexFailure::DeclarationOutOfMemory); return -1; }
    VertexElementBuffer elements;
    elements.allocator=runtime.temporaryAllocator;
    ElementCleanup cleanup{elements};
    ConvertVertexDeclaration(vsd,elements);
    const auto end=AppendEmpty(elements,32);
    WriteElement(elements,end,255,0,17,0,0);
    auto* device=runtime.device;
    const auto result=device->methods->CreateVertexDeclaration(device,elements.entries,
        runtime.declarations.entries+handle);
    if(result!=0) { Report(runtime,VertexFailure::CreateDeclaration,result); return -1; }
    return handle;
}
void ReleaseVertexDeclaration(VertexRuntime& runtime,std::int32_t handle) {
    ReleaseHandle(runtime.declarations,handle);
}
bool BindVertexDeclaration(VertexRuntime& runtime,std::int32_t handle) {
    if(handle<0 || handle>=runtime.declarations.count)
        return Report(runtime,VertexFailure::InvalidDeclaration);
    auto* declaration=runtime.declarations.entries[handle];
    if(!declaration) return Report(runtime,VertexFailure::MissingDeclaration);
    auto* device=runtime.device;
    const auto result=device->methods->SetVertexDeclaration(device,declaration);
    return result==0 ? true : Report(runtime,VertexFailure::BindDeclaration,result);
}
bool SetFixedVertexFormat(VertexRuntime& runtime,std::uint32_t fvf) {
    auto* device=runtime.device;
    const auto result=device->methods->SetFVF(device,fvf);
    if(result!=0) return Report(runtime,VertexFailure::SetFixedFormat,result);
    if(runtime.vertexProcessingMode==1) runtime.pointSizeFallback=0;
    if((fvf&0x20) && !(runtime.capabilityFlags&8)) runtime.pointSizeFallback=1;
    return true;
}
std::int32_t CreateVertexProgram(VertexRuntime& runtime,const std::uint32_t* tokens,
    std::int32_t count) {
    if(!tokens || count==0) { Report(runtime,VertexFailure::NullProgram); return -1; }
    const auto handle=ReserveHandle(runtime.programs,8);
    if(handle<0) { Report(runtime,VertexFailure::ProgramOutOfMemory); return -1; }
    std::int32_t outputCount;
    const auto* bytecode=TranslateVertexProgram(*runtime.translator,tokens,count,&outputCount);
    if(!bytecode) return -1;
    auto* device=runtime.device;
    const auto result=device->methods->CreateVertexShader(device,bytecode,
        runtime.programs.entries+handle);
    if(result!=0) { Report(runtime,VertexFailure::CreateProgram,result); return -1; }
    return handle;
}
bool SetVertexProgramConstants(VertexRuntime& runtime,std::uint32_t first,
    const float* values,std::uint32_t count) {
    auto* device=runtime.device;
    const auto result=device->methods->SetVertexShaderConstantF(device,first,values,count);
    return result==0 ? true : Report(runtime,VertexFailure::SetConstants,result);
}
void ReleaseVertexProgram(VertexRuntime& runtime,std::int32_t handle) {
    ReleaseHandle(runtime.programs,handle);
}
bool BindVertexProgram(VertexRuntime& runtime,std::int32_t handle) {
    VertexShader9* program=nullptr;
    if(handle!=-1) {
        if(handle<0 || handle>=runtime.programs.count)
            return Report(runtime,VertexFailure::InvalidProgram);
        program=runtime.programs.entries[handle];
        if(!program) return Report(runtime,VertexFailure::MissingProgram);
    }
    auto* device=runtime.device;
    const auto result=device->methods->SetVertexShader(device,program);
    return result==0 ? true : Report(runtime,VertexFailure::BindProgram,result);
}
void ClearVertexRegistries(VertexRuntime& runtime) {
    ClearRegistry(runtime.programs);
    ClearRegistry(runtime.declarations);
}
void InitializeVertexRegistries(VertexRuntime& runtime,const VertexInitialization& host) {
    auto allocator=host.getAllocator(host.context);
    runtime.declarations.entries=nullptr; runtime.declarations.count=0; runtime.declarations.capacity=0;
    runtime.declarations.allocator=allocator;
    host.registerFinalizer(host.context,&runtime,VertexFinalizer::Declarations);
    allocator=host.getAllocator(host.context);
    runtime.programs.entries=nullptr; runtime.programs.count=0; runtime.programs.capacity=0;
    runtime.programs.allocator=allocator;
    host.registerFinalizer(host.context,&runtime,VertexFinalizer::Programs);
}
void FinalizeVertexDeclarations(VertexRuntime& runtime) {
    auto& list=runtime.declarations;
    if(list.entries) list.allocator.release(list.allocator.context,list.entries);
}
void FinalizeVertexPrograms(VertexRuntime& runtime) {
    auto& list=runtime.programs;
    if(list.entries) list.allocator.release(list.allocator.context,list.entries);
}
} // namespace dagor_native::dx9
