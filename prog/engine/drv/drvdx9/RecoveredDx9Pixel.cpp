#include "../../include/native_dx9_pixel.h"
#include <cstring>

namespace dagor_native::dx9 {
namespace {
bool Report(PixelRuntime& runtime,PixelFailure failure,Result result=0) {
    if(runtime.report) runtime.report(runtime.diagnosticContext,failure,result);
    return false;
}
template<class List,class Value> std::int32_t Append(List& list,Value value) {
    constexpr auto elementSize=sizeof(*list.entries);
    if(list.count+1>list.capacity) {
        const auto requested=(static_cast<std::uint32_t>(list.count)+512)/512*512*elementSize;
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
            replacement[list.count]=value;
            if(list.entries) fallback.release(fallback.context,list.entries);
            list.entries=replacement;
            list.capacity=static_cast<std::int32_t>(actual/elementSize);
            return list.count++;
        }
        list.entries=replacement;
        list.capacity=static_cast<std::int32_t>(actual/elementSize);
    }
    const auto index=list.count;
    list.entries[index]=value;
    ++list.count;
    return index;
}
}

std::int32_t CreatePixelProgram(PixelRuntime& runtime,const std::uint32_t* tokens,
    std::int32_t count) {
    if(!TranslatePixelProgram(*runtime.translator,tokens,count)) return -1;
    PixelShader9* program=nullptr;
    const auto result=runtime.device->methods->CreatePixelShader(runtime.device,
        runtime.translator->output.words,&program);
    if(result!=0) {Report(runtime,PixelFailure::CreateProgram,result);return -1;}
    std::int32_t handle;
    if(runtime.freeHandles.count) {
        const auto index=runtime.freeHandles.count-1;
        handle=runtime.freeHandles.entries[index];
        runtime.freeHandles.count=index;
    } else handle=Append(runtime.programs,program);
    // Original always writes again, including index -1 after both allocation
    // attempts fail. This routine deliberately does not invent a rollback.
    runtime.programs.entries[handle]=program;
    return handle;
}
void ReleasePixelProgram(PixelRuntime& runtime,std::int32_t handle) {
    auto& list=runtime.programs;
    if(handle<0||handle>=list.count) return;
    auto* program=list.entries[handle];
    if(!program) return;
    program->methods->Release(program);
    list.entries[handle]=nullptr; // Reload after a possibly mutating COM call.
    Append(runtime.freeHandles,handle); // Failed free-handle insertion is ignored.
}
bool BindPixelProgram(PixelRuntime& runtime,std::int32_t handle) {
    if(!runtime.pixelShaderCapability) return false;
    PixelShader9* program=nullptr;
    if(handle!=-1) {
        if(handle<0||handle>=runtime.programs.count)
            return Report(runtime,PixelFailure::InvalidProgram);
        program=runtime.programs.entries[handle]; // Null entries are valid here.
    }
    const auto result=runtime.device->methods->SetPixelShader(runtime.device,program);
    return result==0 ? true : Report(runtime,PixelFailure::BindProgram,result);
}
bool SetPixelProgramConstants(PixelRuntime& runtime,std::uint32_t first,
    const float* values,std::uint32_t count) {
    if(!runtime.pixelShaderCapability) return false;
    const auto result=runtime.device->methods->SetPixelShaderConstantF(
        runtime.device,first,values,count);
    return result==0 ? true : Report(runtime,PixelFailure::SetConstants,result);
}
std::uint32_t SetPixelProgramConstant(PixelConstantDriver* driver,std::uint32_t first,
    float r,float g,float b,float a) {
    const float values[]={r,g,b,a};
    return driver->methods->SetConstants(driver,first,values,1);
}
void ClearPixelRegistries(PixelRuntime& runtime) {
    auto& programs=runtime.programs;
    for(std::int32_t i=0;i<programs.count;++i)
        if(auto* program=programs.entries[i]) program->methods->Release(program);
    if(programs.entries) programs.allocator.release(programs.allocator.context,programs.entries);
    programs.entries=nullptr;programs.count=0;programs.capacity=0;
    auto& free=runtime.freeHandles;
    if(free.entries) free.allocator.release(free.allocator.context,free.entries);
    free.entries=nullptr;free.count=0;free.capacity=0;
}
void InitializePixelRegistries(PixelRuntime& runtime,const PixelInitialization& init) {
    auto& output=runtime.translator->output;
    const auto outputAllocator=init.getTranslatorAllocator(init.context);
    output.words=nullptr;output.count=0;output.capacity=0;output.allocator=outputAllocator;
    init.registerFinalizer(init.context,&runtime,PixelFinalizer::Translator);
    const auto programAllocator=init.getRegistryAllocator(init.context);
    auto& programs=runtime.programs;
    programs.entries=nullptr;programs.count=0;programs.capacity=0;programs.allocator=programAllocator;
    init.registerFinalizer(init.context,&runtime,PixelFinalizer::Programs);
    const auto freeAllocator=init.getRegistryAllocator(init.context);
    auto& free=runtime.freeHandles;
    free.entries=nullptr;free.count=0;free.capacity=0;free.allocator=freeAllocator;
    init.registerFinalizer(init.context,&runtime,PixelFinalizer::FreeHandles);
}
void FinalizePixelTranslator(PixelRuntime& runtime) {
    auto& output=runtime.translator->output;
    if(output.words) output.allocator.release(output.allocator.context,output.words);
}
void FinalizePixelPrograms(PixelRuntime& runtime) {
    auto& list=runtime.programs;
    if(list.entries) list.allocator.release(list.allocator.context,list.entries);
}
void FinalizePixelFreeHandles(PixelRuntime& runtime) {
    auto& list=runtime.freeHandles;
    if(list.entries) list.allocator.release(list.allocator.context,list.entries);
}
} // namespace dagor_native::dx9
