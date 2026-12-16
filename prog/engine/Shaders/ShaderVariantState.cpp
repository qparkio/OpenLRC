#include "../include/native_shader_variant_state.h"
#include <cassert>
#include <cstring>

namespace dagor_native::shaders {
namespace {
ShaderVariantProgramRuntime* active=nullptr;
#if defined(_MSC_VER) && defined(_M_IX86)
void __fastcall DeleteState(ShaderVariantState* state,void*,std::uint32_t flags){assert(active);DeleteShaderVariantState(*active,*state,flags);}
#else
void LRC_SHADER_STATE_THISCALL DeleteState(ShaderVariantState* state,std::uint32_t flags){assert(active);DeleteShaderVariantState(*active,*state,flags);}
#endif
ShaderVariantStateMethods MakeMethods(){ShaderVariantStateMethods methods{};const auto pointer=&DeleteState;static_assert(sizeof(pointer)==sizeof(methods.Delete));std::memcpy(&methods.Delete,&pointer,sizeof(pointer));return methods;}
}
const ShaderVariantStateMethods& RecoveredShaderVariantStateMethods(){static const auto methods=MakeMethods();return methods;}
ShaderVariantProgramRuntime* ActivateShaderVariantStateDispatch(ShaderVariantProgramRuntime* runtime){auto* previous=active;active=runtime;return previous;}
ShaderVariantState* CreateShaderVariantState(ShaderVariantProgramRuntime& runtime,ShaderVariantProgram& program,std::uint8_t initialize,lrc::foundation::ContainerAllocator* allocator){
    auto& objects=*runtime.variants.objects;
    auto* state=static_cast<ShaderVariantState*>(objects.allocate(objects.context,24));
    if(!state)return nullptr;
    state->methods=&RecoveredShaderVariantStateMethods();state->bytes={};state->allocator=allocator;state->owner=&program;
    const auto requested=program.parameters.storage.count;
    if(requested<0)throw ShaderVariantProgramAllocationFailure();
    if(requested<=state->bytes.capacity)state->bytes.count=requested;
    else{
        auto& captured=*state->allocator;
        auto* next=static_cast<unsigned char*>(captured.reallocate(captured.context,state->bytes.data,static_cast<std::uint32_t>(requested)));
        const auto actual=captured.getSize(captured.context,next);
        if(next){state->bytes.count=requested;state->bytes.capacity=static_cast<std::int32_t>(actual);state->bytes.data=next;}
    }
    if(initialize)for(std::int32_t i=0;i<state->owner->parameters.storage.count;++i){
        // The original writes through NULL after a failed byte allocation.
        // Preserve its safe prefix and leave this invalid edge explicit.
        if(!state->bytes.data || i>=state->bytes.capacity)throw ShaderVariantProgramAllocationFailure();
        state->bytes.data[i]=static_cast<std::uint8_t>(state->owner->parameters[i].minimum);
    }
    return state;
}
void DestroyShaderVariantState(ShaderVariantState& state){
    state.methods=&RecoveredShaderVariantStateMethods();
    if(state.bytes.data)state.allocator->release(state.allocator->context,state.bytes.data);
    // All remaining words, including the released pointer and owner, survive.
}
void DeleteShaderVariantState(ShaderVariantProgramRuntime& runtime,ShaderVariantState& state,std::uint32_t flags){
    if(flags&2){
        auto* allocation=reinterpret_cast<unsigned char*>(&state)-4;
        std::int32_t count;std::memcpy(&count,allocation,4);
        if(count<0 || static_cast<std::uint32_t>(count)>0x7fffffffu/24u)throw ShaderVariantProgramAllocationFailure();
        // The original CRT vector-destructor iterator walks in reverse order.
        for(auto i=count;i>0;--i)DestroyShaderVariantState((&state)[i-1]);
        if(flags&1)runtime.variants.deleteObject(runtime.variants.deleteContext,allocation);
    }else{
        DestroyShaderVariantState(state);
        if(flags&1)runtime.variants.deleteObject(runtime.variants.deleteContext,&state);
    }
}
} // namespace dagor_native::shaders
