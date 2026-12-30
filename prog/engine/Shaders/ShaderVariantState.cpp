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
ShaderVariantState* CreateShaderVariantState(ShaderVariantProgramRuntime& runtime, ShaderVariantProgram& program,
                                             std::uint8_t initialize, lrc::foundation::ContainerAllocator* allocator) {
    const auto count = program.parameters.storage.count;
    if (count < 0 || (count && !allocator)) throw ShaderVariantProgramAllocationFailure();
    auto& objects = *runtime.variants.objects;
    auto* state = static_cast<ShaderVariantState*>(objects.allocate(objects.context, sizeof(ShaderVariantState)));
    if (!state) return nullptr;

    state->methods = &RecoveredShaderVariantStateMethods();
    state->bytes = {};
    state->allocator = allocator;
    state->owner = &program;
    try {
        if (count) {
            state->bytes.data = static_cast<unsigned char*>(allocator->reallocate(allocator->context, nullptr, count));
            if (!state->bytes.data) throw ShaderVariantProgramAllocationFailure();
            state->bytes.capacity = static_cast<std::int32_t>(allocator->getSize(allocator->context, state->bytes.data));
            if (state->bytes.capacity < count) throw ShaderVariantProgramAllocationFailure();
            state->bytes.count = count;
        }
        if (initialize) {
            for (std::int32_t i = 0; i < count; ++i)
                state->bytes.data[i] = static_cast<std::uint8_t>(program.parameters[i].minimum);
        }
        return state;
    } catch (...) {
        DeleteShaderVariantState(runtime, *state, 1);
        throw;
    }
}
void DestroyShaderVariantState(ShaderVariantState& state){
    state.methods=&RecoveredShaderVariantStateMethods();
    if(state.bytes.data)state.allocator->release(state.allocator->context,state.bytes.data);
    // All remaining words, including the released pointer and owner, survive.
}
void DeleteShaderVariantState(ShaderVariantProgramRuntime& runtime, ShaderVariantState& state, std::uint32_t flags) {
    void* allocation = &state;
    if (flags & 2) {
        allocation = reinterpret_cast<unsigned char*>(&state) - sizeof(std::int32_t);
        std::int32_t count;
        std::memcpy(&count, allocation, sizeof(count));
        if (count < 0 || static_cast<std::uint32_t>(count) > 0x7fffffffu / sizeof(ShaderVariantState))
            throw ShaderVariantProgramAllocationFailure();
        for (auto i = count; i > 0; --i) DestroyShaderVariantState((&state)[i - 1]);
    } else {
        DestroyShaderVariantState(state);
    }
    if (flags & 1) {
        auto& variants = runtime.variants;
        if (variants.deleteObject) variants.deleteObject(variants.deleteContext, allocation);
        else variants.objects->release(variants.objects->context, allocation);
    }
}
} // namespace dagor_native::shaders
