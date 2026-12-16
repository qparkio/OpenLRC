#pragma once
#include "native_shader_names.h"
#include "../recovery/foundation.h"

namespace dagor_native::shaders {
class ShaderSerializedNames {
public:
    virtual ~ShaderSerializedNames()=default;
    virtual const char* Lookup(std::int32_t index,std::int32_t flags)=0; // original slot +08
};
// The variant table is a separate original type at 00934940. Keeping these two
// calls explicit makes the load/clear ownership boundary visible until the
// complete ShaderVariant group is connected.
class ShaderGlobalVariants {
public:
    virtual ~ShaderGlobalVariants()=default;
    virtual void Clear()=0; //00674D1C
    virtual void Load(lrc::foundation::ByteInput&,ShaderSerializedNames&)=0; //00674D70
};
struct ShaderGlobalLoadRuntime {
    ShaderGlobalRuntime& globals;
    ShaderNameRegistry& names;
    ShaderGlobalText groupName; // relocated String 00934954..60
    lrc::foundation::ContainerAllocator* strings=nullptr; // 009B6A30
    void* fallbackContext=nullptr;
    lrc::foundation::ContainerAllocator* (*fallbackStrings)(void*)=nullptr; //007A7E50
    ShaderGlobalVariants* variants=nullptr;
    std::int32_t serializedInteger=0; // shared native read scratch 009BA3E8
};
class ShaderGlobalArrayAllocationFailure final:public std::runtime_error {
public:ShaderGlobalArrayAllocationFailure():std::runtime_error("native global load would write beyond its failed array allocation"){}
};
void LoadShaderGlobal(ShaderGlobalLoadRuntime&,ShaderGlobalVariable&,lrc::foundation::ByteInput&,ShaderSerializedNames&); //006539D8
void LoadShaderGlobals(ShaderGlobalLoadRuntime&,lrc::foundation::ByteInput&,ShaderSerializedNames&); //00653F40
void ClearShaderGlobals(ShaderGlobalLoadRuntime&); //00653D08
} // namespace dagor_native::shaders
