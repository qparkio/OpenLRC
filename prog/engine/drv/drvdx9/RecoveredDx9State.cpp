#include "../../include/native_dx9_state.h"
#include <cstring>

namespace dagor_native::dx9 {
namespace {
// D3DRS numeric values from the original call sites, named as in the SDK.
enum class State : std::uint32_t {
    PointSpriteEnable=156,
    PointScaleEnable=157,
    PointScaleA=158,
    PointScaleB=159,
    PointScaleC=160,
    PointSize=154,
    PointSizeMin=155,
    PointSizeMax=166,
    MultisampleAntialias=161,
    FogColor=34,
    FogVertexMode=140,
    FogTableMode=35,
    FogStart=36,
    FogEnd=37,
    FogDensity=38,
    RangeFogEnable=48,
    AlphaBlendEnable=27,
    SourceBlend=19,
    DestinationBlend=20,
    SeparateAlphaBlendEnable=206,
    SourceBlendAlpha=207,
    DestinationBlendAlpha=208,
    AlphaTestEnable=15,
    AlphaFunction=25,
    AlphaReference=24,
    CullMode=22,
    DepthEnable=7,
    DepthWriteEnable=14,
    DepthFunction=23,
    DepthBias=195,
    SlopeScaleDepthBias=175,
    StencilEnable=52,
    StencilFunction=56,
    StencilReference=57,
    StencilMask=58,
    StencilWriteMask=59,
    StencilFail=53,
    StencilDepthFail=54,
    StencilPass=55,
    SpecularEnable=29,
    LightingEnable=137,
    ClippingEnable=136,
    Ambient=139,
    ClipPlaneEnable=152,
    NormalizeNormals=143,
    FillMode=8,
    ColorWriteEnable=168,
    FogEnable=28,
    ColorVertex=141,
    AmbientMaterialSource=147,
    DiffuseMaterialSource=145,
    EmissiveMaterialSource=148,
    SpecularMaterialSource=146,
};
bool ResultOf(RenderStateContext& state,RenderFailure failure,Result result) {
    if(result==0) return true;
    auto& diagnostics=state.render->diagnostics;
    if(diagnostics.report) diagnostics.report(diagnostics.context,failure,result);
    return false;
}
bool MissingOutput(RenderStateContext& state,RenderFailure failure) {
    auto& diagnostics=state.render->diagnostics;
    if(diagnostics.report) diagnostics.report(diagnostics.context,failure,0);
    return false;
}
bool Set(RenderStateContext& state,State name,std::uint32_t value,
    RenderFailure failure=RenderFailure::SetRenderState) {
    RenderContext& context=*state.render;
    const Result result=context.device->methods->SetRenderState(context.device,static_cast<std::uint32_t>(name),value);
    if(result==0) return true;
    if(context.diagnostics.report)
        context.diagnostics.report(context.diagnostics.context,failure,result);
    return false;
}
}
bool SetPointSprites(RenderStateContext& s,std::uint32_t value) {return Set(s,State::PointSpriteEnable,value);}
bool SetPointScale(RenderStateContext& s,std::uint32_t a,std::uint32_t b,std::uint32_t c) {
    if(!Set(s,State::PointScaleEnable,1)) return false;
    s.pointScaleA=a;if(!Set(s,State::PointScaleA,a)) return false;
    s.pointScaleB=b;if(!Set(s,State::PointScaleB,b)) return false;
    s.pointScaleC=c;return Set(s,State::PointScaleC,c);
}
bool EnablePointScale(RenderStateContext& s,std::uint32_t value) {return Set(s,State::PointScaleEnable,value);}
bool SetPointSize(RenderStateContext& s,std::uint32_t bits) {s.pointSize=bits;return Set(s,State::PointSize,bits);}
bool SetPointSizeMin(RenderStateContext& s,std::uint32_t bits) {s.pointSizeMin=bits;return Set(s,State::PointSizeMin,bits);}
bool SetPointSizeMax(RenderStateContext& s,std::uint32_t bits) {s.pointSizeMax=bits;return Set(s,State::PointSizeMax,bits);}
bool SetMultisampleAntialias(RenderStateContext& s,std::uint32_t value) {return !s.multisampleType || Set(s,State::MultisampleAntialias,value);}
std::uint32_t GetMultisampleAntialias(RenderStateContext& s) {
    std::uint32_t value;
    const Result result=s.render->device->methods->GetRenderState(s.render->device,static_cast<std::uint32_t>(State::MultisampleAntialias),&value);
    return result==0 ? value : 0;
}
bool SetFogColor(RenderStateContext& s,std::uint32_t value) {return Set(s,State::FogColor,value);}
bool SetFogMode(RenderStateContext& s,std::uint32_t value) {
    if(s.fogPipeline==1 && !Set(s,State::FogVertexMode,value)) return false;
    if(s.fogPipeline==2 && !Set(s,State::FogTableMode,value)) return false;
    s.fogMode=static_cast<std::uint8_t>(value);return true;
}
bool SetFogRange(RenderStateContext& s,std::uint32_t start,std::uint32_t end) {return Set(s,State::FogStart,start) && Set(s,State::FogEnd,end);}
bool SetFogDensity(RenderStateContext& s,std::uint32_t value) {return Set(s,State::FogDensity,value);}
bool EnableRangeFog(RenderStateContext& s,std::uint32_t value) {return Set(s,State::RangeFogEnable,value);}
bool EnableAlphaBlend(RenderStateContext& s,std::uint32_t value) {return Set(s,State::AlphaBlendEnable,value);}
bool SetAlphaBlend(RenderStateContext& s,std::uint32_t source,std::uint32_t destination) {return Set(s,State::AlphaBlendEnable,1) && Set(s,State::SourceBlend,source) && Set(s,State::DestinationBlend,destination);}
bool EnableSeparateAlphaBlend(RenderStateContext& s,std::uint8_t value) {return Set(s,State::SeparateAlphaBlendEnable,value);}
bool SetSeparateAlphaBlend(RenderStateContext& s,std::uint32_t source,std::uint32_t destination) {return Set(s,State::SeparateAlphaBlendEnable,1) && Set(s,State::SourceBlendAlpha,source) && Set(s,State::DestinationBlendAlpha,destination);}
bool EnableAlphaTest(RenderStateContext& s,std::uint32_t value) {return Set(s,State::AlphaTestEnable,value);}
bool SetAlphaTest(RenderStateContext& s,std::uint32_t function,std::uint32_t reference) {return Set(s,State::AlphaTestEnable,1) && Set(s,State::AlphaFunction,function) && Set(s,State::AlphaReference,reference);}
bool SetAlphaFunction(RenderStateContext& s,std::uint32_t value) {return Set(s,State::AlphaFunction,value);}
bool SetCullMode(RenderStateContext& s,std::uint32_t mode) {
    std::uint32_t effective=mode;
    if(s.flipCull) {if(mode==3)effective=2;else if(mode==2)effective=3;}
    if(!Set(s,State::CullMode,effective))return false;
    s.cullMode=mode;return true;
}
bool SetCullFlipped(RenderStateContext& s,std::uint32_t value) {
    const std::uint8_t enabled=value!=0;
    if(enabled==s.flipCull)return true;
    s.flipCull=enabled;
    // The original driver virtual slot+1C8 points to SetCullMode above.
    return s.cullMode==1 || SetCullMode(s,s.cullMode);
}
bool ToggleCullFlipped(RenderStateContext& s) {
    s.flipCull=s.flipCull==0;
    return s.cullMode==1 || SetCullMode(s,s.cullMode);
}
std::uint8_t GetCullFlipped(const RenderStateContext& s) {return s.flipCull;}
bool EnableDepth(RenderStateContext& s,std::uint32_t enabled) {return Set(s,State::DepthEnable,enabled ? ((s.caps75dc&1u) ? 2u : 1u) : 0u);}
bool EnableDepthWrite(RenderStateContext& s,std::uint32_t value) {return Set(s,State::DepthWriteEnable,value);}
bool SetDepthFunction(RenderStateContext& s,std::uint32_t value) {return Set(s,State::DepthFunction,value);}
bool SetDepthBias(RenderStateContext& s,std::uint32_t bits) {return Set(s,State::DepthBias,bits);}
bool SetSlopeDepthBias(RenderStateContext& s,std::uint32_t bits) {return (s.caps7564&0x200u) && Set(s,State::SlopeScaleDepthBias,bits);}
bool EnableStencil(RenderStateContext& s,std::uint32_t value) {return Set(s,State::StencilEnable,value);}
bool SetStencilTestMask(RenderStateContext& s,std::uint32_t function,std::uint32_t reference,std::uint32_t mask) {return Set(s,State::StencilEnable,1) && Set(s,State::StencilFunction,function) && Set(s,State::StencilReference,reference) && Set(s,State::StencilMask,mask);}
bool SetStencilTest(RenderStateContext& s,std::uint32_t function,std::uint32_t reference) {return Set(s,State::StencilEnable,1) && Set(s,State::StencilFunction,function) && Set(s,State::StencilReference,reference);}
bool SetStencilWriteMask(RenderStateContext& s,std::uint32_t value) {return Set(s,State::StencilWriteMask,value);}
bool SetStencilOperations(RenderStateContext& s,std::uint32_t fail,std::uint32_t zfail,std::uint32_t pass) {return Set(s,State::StencilFail,fail) && Set(s,State::StencilDepthFail,zfail) && Set(s,State::StencilPass,pass);}
bool EnableSpecular(RenderStateContext& s,std::uint32_t value) {return Set(s,State::SpecularEnable,value);}
bool EnableLighting(RenderStateContext& s,std::uint32_t value) {
    if(!Set(s,State::LightingEnable,value!=0))return false;
    s.lighting=value!=0;return true;
}
bool EnableClipping(RenderStateContext& s,std::uint32_t value) {
    if(!Set(s,State::ClippingEnable,value!=0))return false;
    s.clipping=value!=0;return true;
}
bool SetAmbientLight(RenderStateContext& s,std::uint32_t value) {return Set(s,State::Ambient,value);}
bool SetClipPlaneMask(RenderStateContext& s,std::uint32_t value) {s.clipPlaneMask=value;return Set(s,State::ClipPlaneEnable,value);}
bool EnableNormalizeNormals(RenderStateContext& s,std::uint32_t value) {
    if(!Set(s,State::NormalizeNormals,value!=0))return false;
    s.normalizeNormals=value!=0;return true;
}
bool SetWireframe(RenderStateContext& s,std::uint32_t enabled) {return Set(s,State::FillMode,enabled ? 2u : 3u);}
bool SetColorWriteMask(RenderStateContext& s,std::uint32_t mask) {return Set(s,State::ColorWriteEnable,mask,RenderFailure::SetColorWrite);}
bool SetLight(RenderStateContext& s,std::uint32_t index,const Light9* light) {
    return ResultOf(s,RenderFailure::SetLight,s.render->device->methods->SetLight(s.render->device,index,light));
}
bool GetLight(RenderStateContext& s,std::uint32_t index,Light9* light) {
    if(!light)return MissingOutput(s,RenderFailure::NullLightOutput);
    return ResultOf(s,RenderFailure::GetLight,s.render->device->methods->GetLight(s.render->device,index,light));
}
bool EnableLight(RenderStateContext& s,std::uint32_t index,std::int32_t enabled) {
    if(!ResultOf(s,RenderFailure::LightEnable,s.render->device->methods->LightEnable(s.render->device,index,enabled)))return false;
    for(std::int32_t i=0;i<s.lightCount;++i) if(s.enabledLights[i]==index) {
        if(i<s.lightCount-1) std::memmove(s.enabledLights+i,s.enabledLights+i+1,(s.lightCount-i-1)*sizeof(std::uint32_t));
        --s.lightCount;break;
    }
    if(!enabled)return true;
    if(s.lightCount+1>s.lightCapacity) {
        auto& allocator=s.lightAllocator;
        const std::uint32_t bytes=((s.lightCount+8)/8)*8*sizeof(std::uint32_t);
        auto* replacement=static_cast<std::uint32_t*>(allocator.reallocate(allocator.context,s.enabledLights,bytes));
        std::uint32_t actual=allocator.getSize(allocator.context,replacement);
        if(!replacement) {
            replacement=static_cast<std::uint32_t*>(allocator.allocate(allocator.context,bytes));
            actual=allocator.getSize(allocator.context,replacement);
            // Original ignores Tab's -1 and still reports successful LightEnable.
            if(!replacement)return true;
            if(s.lightCount)std::memcpy(replacement,s.enabledLights,s.lightCount*sizeof(std::uint32_t));
            replacement[s.lightCount]=index;
            if(s.enabledLights)allocator.release(allocator.context,s.enabledLights);
            s.enabledLights=replacement;s.lightCapacity=actual/sizeof(std::uint32_t);
            ++s.lightCount;return true;
        }
        s.enabledLights=replacement;s.lightCapacity=actual/sizeof(std::uint32_t);
    }
    s.enabledLights[s.lightCount++]=index;return true;
}
bool GetLightEnabled(RenderStateContext& s,std::uint32_t index,std::int32_t* enabled) {
    return ResultOf(s,RenderFailure::GetLightEnable,s.render->device->methods->GetLightEnable(s.render->device,index,enabled));
}
std::int32_t CopyEnabledLights(const RenderStateContext& s,std::uint32_t* output,std::int32_t capacity) {
    std::int32_t copied=0;
    while(copied<s.lightCount && copied<capacity) {output[copied]=s.enabledLights[copied];++copied;}
    return copied;
}
bool SetMaterial(RenderStateContext& s,const Material9* material) {
    return ResultOf(s,RenderFailure::SetMaterial,s.render->device->methods->SetMaterial(s.render->device,material));
}
bool SetClipPlane(RenderStateContext& s,std::uint32_t index,const ClipPlane9* plane) {
    s.clipPlanes[index]=*plane;
    return ResultOf(s,RenderFailure::SetClipPlane,s.render->device->methods->SetClipPlane(s.render->device,index,plane));
}
bool GetClipPlane(RenderStateContext& s,std::uint32_t index,ClipPlane9* plane) {
    if(!plane)return MissingOutput(s,RenderFailure::NullClipPlaneOutput);
    *plane=s.clipPlanes[index];return true;
}
bool GetGammaRamp(RenderStateContext& s,std::uint16_t* red,std::uint16_t* green,std::uint16_t* blue) {
    GammaRamp9 ramp;s.render->device->methods->GetGammaRamp(s.render->device,0,&ramp);
    std::memcpy(red,ramp.red,512);std::memcpy(green,ramp.green,512);std::memcpy(blue,ramp.blue,512);
    return true;
}
bool SetGammaRamp(RenderStateContext& s,const std::uint16_t* red,const std::uint16_t* green,const std::uint16_t* blue) {
    GammaRamp9 ramp;std::memcpy(ramp.red,red,512);std::memcpy(ramp.green,green,512);std::memcpy(ramp.blue,blue,512);
    s.render->device->methods->SetGammaRamp(s.render->device,0,0,&ramp);return true;
}
bool SetFogPipeline(RenderStateContext& s,std::uint32_t pipeline) {
    if(pipeline==0) {
        if(!Set(s,State::FogEnable,0))return false;
        if(s.fogPipeline!=0 && s.fogPipeline!=2 && !Set(s,State::FogVertexMode,0))return false;
        if(s.fogPipeline!=0 && s.fogPipeline!=1 && !Set(s,State::FogTableMode,0))return false;
    } else if(pipeline==1 || pipeline==2) {
        const bool vertex=pipeline==1;
        if(!(s.caps7560&(vertex ? 0x00800000u : 0x01000000u)))
            return MissingOutput(s,vertex ? RenderFailure::VertexFogUnavailable : RenderFailure::TableFogUnavailable);
        // Changing between two enabled pipelines does not toggle FOGENABLE.
        const State other=vertex ? State::FogTableMode : State::FogVertexMode;
        if(s.fogPipeline!=0 && s.fogPipeline!=pipeline && !Set(s,other,0))return false;
        if(s.fogPipeline!=1 && s.fogPipeline!=2 && !Set(s,State::FogEnable,1))return false;
        if(!Set(s,vertex ? State::FogVertexMode : State::FogTableMode,s.fogMode))return false;
    } else return true; // Original silently accepts unsupported selector values.
    s.fogPipeline=static_cast<std::uint8_t>(pipeline);return true;
}
bool SetVertexColorMaterialSource(RenderStateContext& s,std::uint32_t mode) {
    if(mode>5)return ResultOf(s,RenderFailure::InvalidMaterialSource,static_cast<Result>(mode));
    if(!Set(s,State::ColorVertex,mode!=0))return false;
    if(mode==0)return true;
    // Native order is ambient, diffuse, emissive, specular. 0=MATERIAL,1=COLOR1.
    const std::uint32_t sources[5][4]={{1,0,0,0},{0,1,0,0},{1,1,0,0},{0,0,1,0},{0,0,0,1}};
    const auto& source=sources[mode-1];
    return Set(s,State::AmbientMaterialSource,source[0]) &&
        Set(s,State::DiffuseMaterialSource,source[1]) &&
        Set(s,State::EmissiveMaterialSource,source[2]) &&
        Set(s,State::SpecularMaterialSource,source[3]);
}
void InitializeStateCapabilities(RenderStateContext& s) {
    s.capability7f74=(s.caps7560&0x40000000u)!=0;
    s.capability7f78=!(s.caps7560&0x20) ? 1 : !(s.caps7564&1) ? 2 : 3;
    s.capability7f7c=(s.caps75dc&0x10)!=0;
    s.capability7f80=!(s.caps7564&4) ? 1 : !(s.caps75dc&0x20) ? 2 : 3;
    s.capability7f84=(s.caps75dc&0x80)!=0;
    s.capability7f88=!(s.caps7564&0x80) ? 1 : !(s.caps75dc&0x100) ? 2 : 3;
    s.fogPipeline=0;s.fogMode=0;s.pointSizeMax=s.caps75e4;
}
} // namespace dagor_native::dx9
