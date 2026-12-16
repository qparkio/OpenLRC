#pragma once
#include "native_shader_variant_program.h"
#if defined(_MSC_VER) && defined(_M_IX86)
#define LRC_SHADER_STATE_THISCALL __thiscall
#elif defined(__GNUC__) && defined(__i386__)
#define LRC_SHADER_STATE_THISCALL __attribute__((thiscall))
#else
#define LRC_SHADER_STATE_THISCALL
#endif

namespace dagor_native::shaders {
struct ShaderVariantState;
struct ShaderVariantStateMethods {
    void (LRC_SHADER_STATE_THISCALL* Delete)(ShaderVariantState*,std::uint32_t flags); //00650568, slot+00
}; // original single-entry table 009F33D8; 009F33E0 starts another class
struct ShaderVariantState {
    const ShaderVariantStateMethods* methods;
    lrc::foundation::RawStorage bytes;
    lrc::foundation::ContainerAllocator* allocator;
    ShaderVariantProgram* owner;
}; // original 24-byte object; owner is borrowed

const ShaderVariantStateMethods& RecoveredShaderVariantStateMethods();
// Relocated module-global allocation/delete view, used only by the native
// deleting-destructor slot. No hidden fields are appended to the object.
ShaderVariantProgramRuntime* ActivateShaderVariantStateDispatch(ShaderVariantProgramRuntime*);
ShaderVariantState* CreateShaderVariantState(ShaderVariantProgramRuntime&,ShaderVariantProgram&,std::uint8_t initialize,lrc::foundation::ContainerAllocator*); //00673E44
void DestroyShaderVariantState(ShaderVariantState&); //00650D74
void DeleteShaderVariantState(ShaderVariantProgramRuntime&,ShaderVariantState&,std::uint32_t flags); //00650568
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(ShaderVariantStateMethods)==4 && sizeof(ShaderVariantState)==24);
static_assert(offsetof(ShaderVariantState,bytes)==4 && offsetof(ShaderVariantState,owner)==20);
#endif
} // namespace dagor_native::shaders
