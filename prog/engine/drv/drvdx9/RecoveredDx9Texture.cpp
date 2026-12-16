#include "../../include/native_dx9_texture.h"
#include <cmath>
#include <cstring>
#include <initializer_list>

namespace dagor_native::dx9 {
namespace {
enum class StageState : std::uint32_t {ColorOperation=1,ColorArgument1=2,ColorArgument2=3,
    AlphaOperation=4,AlphaArgument1=5,AlphaArgument2=6,BumpMatrix00=7,BumpMatrix01=8,
    BumpMatrix10=9,BumpMatrix11=10,CoordinateIndex=11,BumpLuminanceScale=22,
    BumpLuminanceOffset=23,TransformFlags=24,ColorArgument0=26,AlphaArgument0=27,ResultArgument=28};
enum class SamplerState : std::uint32_t {AddressU=1,AddressV=2,AddressW=3,BorderColor=4,
    MagFilter=5,MinFilter=6,MipFilter=7,MipLodBias=8,MaxMipLevel=9,MaxAnisotropy=10};
RenderContext& Render(TextureRuntime& r) {return *r.blocks->state->render;}
bool Error(TextureRuntime& r,RenderFailure failure,Result result=0) {
    const auto& sink=Render(r).diagnostics;if(sink.report)sink.report(sink.context,failure,result);return false;
}
bool Checked(TextureRuntime& r,RenderFailure failure,Result result) {return result==0 || Error(r,failure,result);}
bool Stage(TextureRuntime& r,std::uint32_t index,StageState state,std::uint32_t value) {
    auto* device=Render(r).device;return Checked(r,RenderFailure::SetTextureStageState,
        device->methods->SetTextureStageState(device,index,static_cast<std::uint32_t>(state),value));
}
bool Sampler(TextureRuntime& r,std::uint32_t index,SamplerState state,std::uint32_t value) {
    auto* device=Render(r).device;return Checked(r,RenderFailure::SetTextureStageState,
        device->methods->SetSamplerState(device,index,static_cast<std::uint32_t>(state),value));
}
TextureSamplerRecord* Adjust(TextureResourceRecord* p) {
    return p && p->methods->ResourceType(p)<=2 ? &p->sampler : nullptr;
}
std::uint32_t FloatBits(float value) {std::uint32_t bits;std::memcpy(&bits,&value,4);return bits;}
float FromBits(std::uint32_t bits) {float value;std::memcpy(&value,&bits,4);return value;}
std::uint32_t ExplicitFilter(const RenderStateContext& s,const TextureSamplerRecord& t) {
    switch(static_cast<TextureFilterMode>(t.filterMode)) {
    case TextureFilterMode::Default:return 1u+DefaultMinMagFilter(s,t);
    case TextureFilterMode::None:return 0;
    case TextureFilterMode::Point:return 1;
    case TextureFilterMode::Linear:return 2;
    default:return s.caps7560&0x80000000u ? 3 : 2;
    }
}
std::int32_t AppendPaletteSlot(TextureRuntime& r) {
    auto& p=r.palettes;
    if(p.count+1>p.capacity) {
        const auto requested=static_cast<std::uint32_t>((p.count+8)/8*8);
        auto& a=p.allocator;auto* replacement=static_cast<std::uint8_t*>(a.reallocate(a.context,p.entries,requested));
        auto size=a.getSize(a.context,replacement);
        if(!replacement) {
            replacement=static_cast<std::uint8_t*>(a.allocate(a.context,requested));size=a.getSize(a.context,replacement);
            if(!replacement)return -1;
            if(p.count)std::memcpy(replacement,p.entries,p.count);
            if(p.entries)a.release(a.context,p.entries);
        }
        p.entries=replacement;p.capacity=size;
    }
    return p.count++;
}
}
std::uint8_t DefaultMinMagFilter(const RenderStateContext& s,const TextureSamplerRecord& t) {
    if(t.maxAnisotropy>1)return 2;
    return t.textureKind==0 ? s.capability7f74 : t.textureKind==1 ? s.capability7f7c : s.capability7f84;
}
std::uint8_t DefaultMipFilter(const RenderStateContext& s,const TextureSamplerRecord& t) {
    return t.textureKind==0 ? s.capability7f78 : t.textureKind==1 ? s.capability7f80 : s.capability7f88;
}
bool BindTexture(TextureRuntime& r,std::uint32_t stage,TextureResourceRecord* texture) {
    auto& b=*r.blocks;auto& s=*b.state;auto& c=*b.caches;auto* sampler=Adjust(texture);
    if(b.debugTexturesEnabled && texture && texture->methods->ResourceType(texture)==0 &&
        (!b.debugSource || b.debugSource==texture)) {
        std::uint32_t size=texture->width>texture->height ? texture->width : texture->height;
        std::int32_t level=-1;while(size) {size>>=1;++level;}
        // Native indexes this array without bounds checks. The debug mode
        // assumes a nonzero dimension with floor(log2(maxDimension)) <= 11.
        sampler=Adjust(b.debugTextures[level]);
    }
    auto* device=Render(r).device;
    if(!Checked(r,RenderFailure::SetTexture,device->methods->SetTexture(device,stage,sampler ? sampler->resource : nullptr)))return false;
    c.boundTextures[stage]=texture;
    if(!sampler)return true;
    const std::uint32_t index=s.caps7564&0x20 ? 0 : stage;
    const float cachedBias=FromBits(c.mipLodBiasBits[index]);
    // x87 FCOMP+SAHF+JE considers unordered (NaN) equal here, unlike C++ !=.
    if(b.recording || (!std::isnan(sampler->mipLodBias) && !std::isnan(cachedBias) && sampler->mipLodBias!=cachedBias)) {
        if(!Sampler(r,stage,SamplerState::MipLodBias,FloatBits(sampler->mipLodBias)))return false;
        c.mipLodBiasBits[index]=FloatBits(sampler->mipLodBias);
    }
    if(b.recording || sampler->maxAnisotropy!=c.maxAnisotropy[index]) {
        if(!Sampler(r,stage,SamplerState::MaxAnisotropy,sampler->maxAnisotropy))return false;
        c.maxAnisotropy[index]=sampler->maxAnisotropy;
    }
    if(b.recording || sampler->maxMipLevel!=c.maxMipLevel[index]) {
        if(!Sampler(r,stage,SamplerState::MaxMipLevel,sampler->maxMipLevel))return false;
        c.maxMipLevel[index]=sampler->maxMipLevel;
    }
    if(b.recording || sampler->addressU!=static_cast<std::int8_t>(c.addressU[index])) {
        if(sampler->addressU && !Sampler(r,stage,SamplerState::AddressU,sampler->addressU))return false;
        c.addressU[index]=sampler->addressU;
    }
    if(b.recording || sampler->addressV!=static_cast<std::int8_t>(c.addressV[index])) {
        if(sampler->addressV && !Sampler(r,stage,SamplerState::AddressV,sampler->addressV))return false;
        c.addressV[index]=sampler->addressV;
    }
    if(auto* volume=sampler->methods->VolumeInfo(sampler)) {
        if(b.recording || volume->addressW!=static_cast<std::int8_t>(c.addressW[index])) {
            if(!Sampler(r,stage,SamplerState::AddressW,volume->addressW))return false;
            c.addressW[index]=volume->addressW;
        }
    }
    if((b.recording || sampler->borderColor!=c.borderColor[index]) && (c.addressU[index]==4 || c.addressV[index]==4)) {
        if(!Sampler(r,stage,SamplerState::BorderColor,sampler->borderColor))return false;
        c.borderColor[index]=sampler->borderColor;
    }
    auto value=ExplicitFilter(s,*sampler);
    if(b.recording || static_cast<std::int32_t>(value)!=static_cast<std::int8_t>(c.magFilter[stage])) {
        if(!Sampler(r,stage,SamplerState::MagFilter,value))return false;c.magFilter[stage]=static_cast<std::uint8_t>(value);
    }
    // Original resolves this a second time after MAGFILTER's COM callback.
    value=ExplicitFilter(s,*sampler);
    if(b.recording || static_cast<std::int32_t>(value)!=static_cast<std::int8_t>(c.minFilter[stage])) {
        if(!Sampler(r,stage,SamplerState::MinFilter,value))return false;c.minFilter[stage]=static_cast<std::uint8_t>(value);
    }
    const auto mode=sampler->mipFilterMode ? sampler->mipFilterMode : DefaultMipFilter(s,*sampler);
    const std::uint32_t mipModes[4]={3,0,1,2}; // native overlapping table 00925F74
    value=mipModes[mode]; // Native requires mip mode in [0,3].
    if(b.recording || static_cast<std::int32_t>(value)!=static_cast<std::int8_t>(c.mipFilter[stage])) {
        if(!Sampler(r,stage,SamplerState::MipFilter,value))return false;c.mipFilter[stage]=static_cast<std::uint8_t>(value);
    }
    return true;
}
bool CopyTextureSurface(TextureRuntime& r,TextureResourceRecord* source,TextureResourceRecord* destination) {
    if(source && source->methods->ResourceType(source)!=0)return false;
    if(destination && destination->methods->ResourceType(destination)!=0)return false;
    auto* from=Adjust(source);auto* to=Adjust(destination);
    if((source && !from) || (destination && !to))return false;
    Surface9* sourceSurface;Surface9* destinationSurface;
    if(source) {
        auto* texture=reinterpret_cast<Texture9*>(from->resource);
        texture->methods->GetSurfaceLevel(texture,0,&sourceSurface);
    } else sourceSurface=r.backbuffer;
    if(destination) {
        auto* texture=reinterpret_cast<Texture9*>(to->resource);
        texture->methods->GetSurfaceLevel(texture,0,&destinationSurface);
    } else destinationSurface=r.backbuffer;
    auto* device=Render(r).device;
    const auto result=device->methods->StretchRect(device,sourceSurface,nullptr,destinationSurface,nullptr,0);
    // Native also releases borrowed backbuffer surfaces on the null-input path.
    sourceSurface->methods->Release(sourceSurface);destinationSurface->methods->Release(destinationSurface);
    return result>=0;
}
void FitTextureDimensions3D(const TextureRuntime& r,std::int32_t& x,std::int32_t& y,std::int32_t& z) {
    for(auto* value:{&x,&y,&z}) {
        *value=*value<r.minimumVolumeSize ? r.minimumVolumeSize : *value;
        const auto clamped=*value>r.maximumVolumeSize ? r.maximumVolumeSize : *value;
        std::uint32_t lower=1;for(auto n=clamped;n>1;n>>=1)lower*=2;
        const auto upper=lower*2;
        const auto upperDistance=static_cast<std::int32_t>(upper-static_cast<std::uint32_t>(clamped));
        const auto lowerDistance=static_cast<std::int32_t>(static_cast<std::uint32_t>(clamped)-lower);
        *value=static_cast<std::int32_t>(upperDistance<lowerDistance ? upper : lower);
    }
}
bool SetTextureCoordinateIndex(TextureRuntime& r,std::uint32_t stage,std::uint32_t value) {
    if(!Stage(r,stage,StageState::CoordinateIndex,value))return false;r.blocks->caches->textureCoordinateIndex[stage]=value;return true;
}
bool SetTextureTransformFlags(TextureRuntime& r,std::uint32_t stage,std::uint32_t value) {
    if(!Stage(r,stage,StageState::TransformFlags,value))return false;r.blocks->caches->textureTransformFlags[stage]=value;return true;
}
bool SetBumpEnvironmentRow0(TextureRuntime& r,std::uint32_t stage,std::uint32_t x,std::uint32_t y) {return Stage(r,stage,StageState::BumpMatrix00,x)&&Stage(r,stage,StageState::BumpMatrix01,y);}
bool SetBumpEnvironmentRow1(TextureRuntime& r,std::uint32_t stage,std::uint32_t x,std::uint32_t y) {return Stage(r,stage,StageState::BumpMatrix10,x)&&Stage(r,stage,StageState::BumpMatrix11,y);}
bool SetBumpLuminanceScale(TextureRuntime& r,std::uint32_t stage,std::uint32_t value) {return Stage(r,stage,StageState::BumpLuminanceScale,value);}
bool SetBumpLuminanceOffset(TextureRuntime& r,std::uint32_t stage,std::uint32_t value) {return Stage(r,stage,StageState::BumpLuminanceOffset,value);}
bool SetTextureColorOperation(TextureRuntime& r,std::uint32_t stage,std::uint32_t value) {
    if(!Stage(r,stage,StageState::ColorOperation,value))return false;r.blocks->caches->stageColorEnabled[stage]=value!=1;return true;
}
bool SetTextureColorArgument1(TextureRuntime& r,std::uint32_t stage,std::uint32_t value) {return Stage(r,stage,StageState::ColorArgument1,value);}
bool SetTextureColorArgument2(TextureRuntime& r,std::uint32_t stage,std::uint32_t value) {return Stage(r,stage,StageState::ColorArgument2,value);}
bool SetTextureColorArgument0(TextureRuntime& r,std::uint32_t stage,std::uint32_t value) {return Stage(r,stage,StageState::ColorArgument0,value);}
bool SetTextureAlphaOperation(TextureRuntime& r,std::uint32_t stage,std::uint32_t value) {return Stage(r,stage,StageState::AlphaOperation,value);}
bool SetTextureAlphaArgument1(TextureRuntime& r,std::uint32_t stage,std::uint32_t value) {return Stage(r,stage,StageState::AlphaArgument1,value);}
bool SetTextureAlphaArgument2(TextureRuntime& r,std::uint32_t stage,std::uint32_t value) {return Stage(r,stage,StageState::AlphaArgument2,value);}
bool SetTextureAlphaArgument0(TextureRuntime& r,std::uint32_t stage,std::uint32_t value) {return Stage(r,stage,StageState::AlphaArgument0,value);}
bool SetTextureResultArgument(TextureRuntime& r,std::uint32_t stage,std::uint32_t value) {return Stage(r,stage,StageState::ResultArgument,value);}
bool SetTextureFactor(TextureRuntime& r,std::uint32_t value) {auto* d=Render(r).device;return Checked(r,RenderFailure::SetRenderState,d->methods->SetRenderState(d,60,value));}
bool ValidateTextureStages(TextureRuntime& r) {std::uint32_t passes;auto* d=Render(r).device;return d->methods->ValidateDevice(d,&passes)==0;}
std::int32_t AllocatePalette(TextureRuntime& r,const std::uint32_t* entries) {
    auto& p=r.palettes;std::int32_t index=0;while(index<p.count && p.entries[index])++index;
    if(index>=p.count) {
        index=AppendPaletteSlot(r);if(index<0) {Error(r,RenderFailure::PaletteOutOfMemory);return -1;}
        p.entries[index]=0;
    }
    std::uint32_t* temporary=nullptr;
    if(!entries) {
        auto& a=r.temporaryAllocator;temporary=static_cast<std::uint32_t*>(a.allocate(a.context,1024));
        if(!temporary) {Error(r,RenderFailure::PaletteOutOfMemory);return -1;}
        std::memset(temporary,0xff,1024);entries=temporary;
    }
    auto* d=Render(r).device;const auto result=d->methods->SetPaletteEntries(d,index,entries);
    if(temporary)r.temporaryAllocator.release(r.temporaryAllocator.context,temporary);
    if(!Checked(r,RenderFailure::SetPaletteEntries,result))return -1;
    p.entries[index]=1;return index;
}
bool SetPalette(TextureRuntime& r,std::int32_t index,const std::uint32_t* entries) {
    if(index<0 || index>=r.palettes.count || !r.palettes.entries[index])return Error(r,RenderFailure::InvalidPalette);
    auto* d=Render(r).device;return Checked(r,RenderFailure::SetPaletteEntries,d->methods->SetPaletteEntries(d,index,entries));
}
void ReleasePalette(TextureRuntime& r,std::int32_t index) {if(index>=0 && index<r.palettes.count)r.palettes.entries[index]=0;}
bool SetCurrentTexturePalette(TextureRuntime& r,std::int32_t index) {
    if(index<0)return Error(r,RenderFailure::InvalidPalette);
    auto* d=Render(r).device;return Checked(r,RenderFailure::SetCurrentTexturePalette,d->methods->SetCurrentTexturePalette(d,index));
}
void EvictManagedTextures(TextureRuntime& r,std::uint32_t) {auto* d=Render(r).device;if(d)d->methods->EvictManagedResources(d);}
void QuantizeBackbufferColor(const TextureRuntime& r,std::uint32_t& output,std::uint32_t input) {
    switch(r.backbufferFormat) {
    case 23:output=input&0xfff8fcf8;break;
    case 24:case 25:output=input&0xfff8f8f8;break;
    case 26:case 30:case 52:output=input&0xfff0f0f0;break;
    case 27:case 29:output=input&0xffe0e0c0;break;
    default:output=input;break;
    }
}
void ReleaseDebugTextures(StateBlockRuntime& r) {
    for(auto& texture:r.debugTextures)if(texture) {texture->methods->Release(texture);texture=nullptr;}
}
} // namespace dagor_native::dx9
