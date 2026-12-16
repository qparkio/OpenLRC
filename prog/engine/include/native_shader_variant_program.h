#pragma once
#include "native_shader_variants.h"
#include "../recovery/foundation_diagnostics.h"

namespace dagor_native::shaders {
enum class ShaderVariantParameterSource:std::uint8_t {
    Builtin=1, LocalInterval=2, GlobalInterval=3, SecondaryLocalInterval=4
};
struct ShaderVariantParameter {
    ShaderVariantParameterSource source;
    std::int8_t index;
    std::int8_t minimum,maximum;
    ShaderVariantInterval* interval;
}; // eight serialized bytes; the pointer word is discarded after reading
template<class T>struct ShaderValueTable {
    lrc::foundation::RawStorage storage;
    lrc::foundation::ContainerAllocator* allocator=nullptr;
    T& operator[](std::int32_t index){return reinterpret_cast<T*>(storage.data)[index];}
    const T& operator[](std::int32_t index)const{return reinterpret_cast<const T*>(storage.data)[index];}
};
struct ShaderVariantCode {
    std::int32_t codeId;
    lrc::foundation::RawStorage bytes;
    lrc::foundation::ContainerAllocator* allocator;
}; // 20 bytes, including the allocator captured for this byte array
struct ShaderVariantProgram {
    ShaderValueTable<ShaderVariantParameter> parameters;
    ShaderVariantTable* intervals; // borrowed table used by parameter binding
    ShaderVariantTable ownedIntervals;
    ShaderValueTable<ShaderVariantCode> codes;
    std::int32_t cachedCodeIndex;
}; // 56 bytes

// Diagnostics are typed host adapters to the recovered 0079455C/0079429C.
// They may return, as the original fatal decision callback can allow this.
struct ShaderVariantDiagnostics {
    void* context=nullptr;
    void (*setContext)(void*,const char*,std::int32_t)=nullptr;
    void (*fatalText)(void*,const char*)=nullptr;
    void (*fatalInteger)(void*,const char*,std::int32_t)=nullptr;
};
struct ShaderVariantProgramRuntime {
    ShaderVariantRuntime& variants;
    lrc::foundation::ContainerAllocator* arrays; // 009B6A30
    ShaderVariantTable* globalIntervals; // fixed object 00934940 in the image
    ShaderVariantDiagnostics diagnostics{};
    const char* source="../..\\prog/engine/Shaders\\ShaderVariant.cpp";
};
class ShaderVariantProgramAllocationFailure final:public std::runtime_error {
public:ShaderVariantProgramAllocationFailure():std::runtime_error("native shader variant program would use an invalid array after allocation failure"){}
};
void ConnectShaderVariantDiagnostics(ShaderVariantProgramRuntime&,lrc::foundation::EngineDiagnostics&);
ShaderVariantTable& GetGlobalShaderVariants(ShaderVariantProgramRuntime&); //00653AF0
void ConstructShaderVariantProgram(ShaderVariantProgramRuntime&,ShaderVariantProgram&); //00673BC4
void DestroyShaderVariantProgram(ShaderVariantProgramRuntime&,ShaderVariantProgram&); //00673D48
void LoadShaderVariantCode(ShaderVariantCode&,lrc::foundation::ByteInput&); //00673B48
ShaderVariantCode* FindShaderVariantCode(ShaderVariantProgram&,const lrc::foundation::RawStorage& stateBytes); //00673F7C
void BindShaderVariantParameters(ShaderVariantProgramRuntime&,ShaderVariantProgram&,ShaderVariantTable*); //00674358
void LoadShaderVariantProgram(ShaderVariantProgramRuntime&,ShaderVariantProgram&,lrc::foundation::ByteInput&,ShaderSerializedNames&); //00674074
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(ShaderVariantParameter)==8 && sizeof(ShaderVariantCode)==20 && sizeof(ShaderVariantProgram)==56);
static_assert(offsetof(ShaderVariantProgram,intervals)==0x10 && offsetof(ShaderVariantProgram,ownedIntervals)==0x14);
static_assert(offsetof(ShaderVariantProgram,codes)==0x24 && offsetof(ShaderVariantProgram,cachedCodeIndex)==0x34);
#endif
} // namespace dagor_native::shaders
