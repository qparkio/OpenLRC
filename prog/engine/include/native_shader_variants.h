#pragma once
#include "native_shader_global_load.h"

namespace dagor_native::shaders {
template<class T>struct ShaderPointerTable {
    lrc::foundation::RawStorage storage;
    lrc::foundation::ContainerAllocator* allocator=nullptr;
    T*& operator[](std::int32_t index){return reinterpret_cast<T**>(storage.data)[index];}
    T* const& operator[](std::int32_t index)const{return reinterpret_cast<T* const*>(storage.data)[index];}
};
struct ShaderVariantRange {ShaderGlobalText name;std::uint32_t beginWord,endWord;}; //0x18
struct ShaderVariantInterval {ShaderGlobalText name;std::int32_t parameter;ShaderPointerTable<ShaderVariantRange> ranges;}; //0x24
using ShaderVariantTable=ShaderPointerTable<ShaderVariantInterval>;
struct ShaderVariantRuntime {
    lrc::foundation::ContainerAllocator* strings=nullptr; //009B6A34
    lrc::foundation::ContainerAllocator* rangeArrays=nullptr; //009B6A30
    lrc::foundation::ContainerAllocator* temporary=nullptr; //009B6A28
    lrc::foundation::ContainerAllocator* objects=nullptr; //009B6A38
    void* deleteContext=nullptr;
    void (*deleteObject)(void*,void*)=nullptr; //007A792C
    void* fallbackContext=nullptr;
    lrc::foundation::ContainerAllocator* (*fallbackStrings)(void*)=nullptr; //007A7E50
    std::int32_t* serializedInteger=nullptr; // shared009BA3E8
    std::uint32_t serializedRealWord=0; //009BA3E0
};
class ShaderVariantAllocationFailure final:public std::runtime_error {
public:ShaderVariantAllocationFailure():std::runtime_error("native variant load would access a failed allocation or invalid hole index"){}
};
void DeleteShaderVariantRange(ShaderVariantRuntime&,ShaderVariantRange&,std::uint32_t flags); //00674538
void DeleteShaderVariantInterval(ShaderVariantRuntime&,ShaderVariantInterval&,std::uint32_t flags); //006745BC
void DestroyShaderVariantInterval(ShaderVariantRuntime&,ShaderVariantInterval&); //006745DC
void ClearShaderVariantRanges(ShaderVariantRuntime&,ShaderVariantInterval&); //00674670
void LoadShaderVariantRange(ShaderVariantRuntime&,ShaderVariantRange&,lrc::foundation::ByteInput&,ShaderSerializedNames&); //006746C4
std::int32_t FindShaderVariantRange(const ShaderVariantInterval&,float value); //006747CC
void LoadShaderVariantInterval(ShaderVariantRuntime&,ShaderVariantInterval&,lrc::foundation::ByteInput&,ShaderSerializedNames&); //0067489C
void DestroyShaderVariants(ShaderVariantRuntime&,ShaderVariantTable&); //00674CB8
void ClearShaderVariants(ShaderVariantRuntime&,ShaderVariantTable&); //00674D1C
void LoadShaderVariants(ShaderVariantRuntime&,ShaderVariantTable&,lrc::foundation::ByteInput&,ShaderSerializedNames&); //00674D70

// Composition of the real variant loader with the global parameter producer.
// Both readers share their serialized integer scratch through the runtime.
class RecoveredGlobalShaderVariants final:public ShaderGlobalVariants {
public:
    RecoveredGlobalShaderVariants(ShaderVariantRuntime& runtime,ShaderVariantTable& table):runtime_(runtime),table_(table){}
    void Clear()override{ClearShaderVariants(runtime_,table_);}
    void Load(lrc::foundation::ByteInput& input,ShaderSerializedNames& names)override{LoadShaderVariants(runtime_,table_,input,names);}
private:ShaderVariantRuntime& runtime_;ShaderVariantTable& table_;
};
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(ShaderVariantRange)==24 && sizeof(ShaderVariantInterval)==36 && sizeof(ShaderVariantTable)==16);
static_assert(offsetof(ShaderVariantInterval,ranges)==20);
#endif
} // namespace dagor_native::shaders
