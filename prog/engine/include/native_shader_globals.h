#pragma once
#include "native_shader_script.h"
#include "../recovery/foundation_containers.h"

namespace lrc::resources {class ManagedTextureManager;}
namespace dagor_native::shaders {
enum class ShaderGlobalType:std::int32_t {Integer=0,Real=1,Vector=2,Texture=3};
struct ShaderGlobalText {
    lrc::foundation::RawStorage storage;
    // Host allocator adapter for the original captured IMemAlloc pointer.
    lrc::foundation::ContainerAllocator* allocator;
};
struct ShaderGlobalVariable {
    std::int32_t nameId; //+00: shader-name registry ID, not table index
    ShaderGlobalType type; //+04
    // Scalars use word0; vectors use all four. Textures store managed ID in
    // word0 and the acquired native texture pointer in word1.
    std::uint32_t value[4]; //+08
    ShaderGlobalText name; //+18, String capacity/count/data/allocator
};
struct ShaderGlobalTextureBindings {
    void* context=nullptr;
    void (*release)(void*,std::int32_t,std::int32_t variant)=nullptr; //0068E150
    std::uintptr_t (*acquire)(void*,std::int32_t,std::int32_t variant)=nullptr; //0068E138
};
struct ShaderGlobalRuntime {
    dx9::StateRegistry<ShaderGlobalVariable> variables; //00934930..3C
    ShaderGlobalTextureBindings textures;
};
std::int32_t FindShaderGlobal(const ShaderGlobalRuntime&,std::int32_t nameId); //00653F00
bool SetShaderGlobalInteger(ShaderGlobalRuntime&,std::int32_t nameId,std::int32_t value); //00653B4C
bool SetShaderGlobalReal(ShaderGlobalRuntime&,std::int32_t nameId,float value); //00653BA8
bool SetShaderGlobalVector(ShaderGlobalRuntime&,std::int32_t nameId,const std::uint32_t value[4]); //00653C0C
bool SetShaderGlobalTexture(ShaderGlobalRuntime&,std::int32_t nameId,std::int32_t managedId); //00653C80
// The native parser takes a TABLE INDEX, unlike all four name-ID setters.
// It keeps partial assignments when conversion fails. Three vector components
// count as success; a missing fourth component retains its old word.
bool ParseShaderGlobal(ShaderGlobalRuntime&,std::int32_t tableIndex,const char*); //00653908
// Composition adapters, not additional native function claims.
void ConnectShaderGlobalTextures(ShaderGlobalRuntime&,lrc::resources::ManagedTextureManager&);
void ConnectShaderGlobalValues(ShaderGlobalRuntime&,ShaderScriptRuntime&);
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(ShaderGlobalText)==16 && sizeof(ShaderGlobalVariable)==40);
static_assert(offsetof(ShaderGlobalVariable,value)==8 && offsetof(ShaderGlobalVariable,name)==24);
static_assert(sizeof(ShaderGlobalVariable)==sizeof(ShaderGlobalRecord));
#endif
} // namespace dagor_native::shaders
