#pragma once
#include "MaterialElement.h"
#include "../include/native_shader_variant_values.h"
#include "ShaderMeshVertexData.h"

namespace dagor_native::shaders {
struct MaterialVariantOverride {
    ShaderVariantParameterSource source;
    std::int8_t index;
    std::uint8_t padding[2];
    float value;
};
struct MaterialMeshChannel { std::int32_t words[6]; };
class MaterialMeshChannelConsumer {
public:
    virtual ~MaterialMeshChannelConsumer()=default;
    virtual void Add(std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::int32_t)=0;
};
std::int32_t FindMaterialVariantParameter(const ShaderVariantProgram&,std::uint8_t,std::int8_t); //00672114
ShaderVariantCode* SelectMaterialVariant(ShaderVariantValueRuntime&,const ShaderNameRegistry&,ShaderMaterial&,const ShaderValueTable<MaterialVariantOverride>*); //00652630
bool EnumerateMaterialMeshChannels(ShaderVariantValueRuntime&,const ShaderNameRegistry&,ShaderMaterial&,MaterialMeshChannelConsumer&,const ShaderValueTable<MaterialVariantOverride>*,std::uint32_t&); //00652544
bool MatchMaterialMeshChannels(ShaderVariantValueRuntime&,const ShaderNameRegistry&,ShaderMaterial&,const ShaderValueTable<MaterialVariantOverride>*,const ShaderVertexChannel*,std::int32_t); //006529D4
static_assert(sizeof(MaterialVariantOverride)==8 && sizeof(MaterialMeshChannel)==24);
}
