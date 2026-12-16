#include "../../include/native_dx9_texture_objects.h"
#include "RecoveredDx9TextureInternal.h"
#include <algorithm>
#include <cstring>

namespace dagor_native::dx9 {
namespace {
bool Error(TextureObjectDiagnostics sink,TextureObjectFailure failure,Result result=0) {
    if(sink.report)sink.report(sink.context,failure,result);return false;
}
Device9* Device(TextureObjectRuntime& r) {return r.shared->blocks->state->render->device;}
Texture2DRecord& Texture2D(TextureSamplerRecord& p) {return *static_cast<Texture2DRecord*>(TextureFromSampler(&p));}
bool Supports(const TextureSupportContext& c,std::uint32_t flags,std::uint32_t format,std::uint32_t type) {
    return format && c.api->methods->CheckDeviceFormat(c.api,c.adapter,c.deviceType,c.adapterFormat,
        (flags&15)==6 ? 1 : 0,type,format)==0;
}
std::int32_t NearestPowerOfTwo(std::int32_t value) {
    std::uint32_t lower=1;for(auto shifted=value;shifted>1;shifted>>=1)lower+=lower;
    const auto upper=lower+lower;
    // The original subtracts in 32 bits before its signed comparison.
    return static_cast<std::int32_t>(upper-static_cast<std::uint32_t>(value)) <
        static_cast<std::int32_t>(static_cast<std::uint32_t>(value)-lower) ?
        static_cast<std::int32_t>(upper) : static_cast<std::int32_t>(lower);
}
std::int32_t Clamp(std::int32_t value,std::int32_t minimum,std::int32_t maximum) {
    return std::min(maximum,std::max(minimum,value));
}
std::uint32_t LevelBytes(const SurfaceDescription9& d) {
    if(d.format>=0x31545844 && d.format<=0x35545844 && (d.format&0x00ffffff)==0x00545844) {
        const auto width=static_cast<std::int32_t>(d.width+3)/4;
        const auto height=static_cast<std::int32_t>(d.height+3)/4;
        return static_cast<std::uint32_t>(width)*static_cast<std::uint32_t>(height)*(d.format==0x31545844 ? 8 : 16);
    }
    std::uint32_t bytes;
    switch(d.format) {
    case 20:bytes=3;break;
    case 21:case 22:case 31:case 32:case 33:case 34:case 35:case 62:case 63:case 64:
    case 67:case 71:case 75:case 77:case 79:case 82:case 83:case 112:case 114:bytes=4;break;
    case 23:case 24:case 25:case 26:case 29:case 30:case 40:case 51:case 60:case 61:
    case 70:case 73:case 80:case 81:case 111:case 117:bytes=2;break;
    case 27:case 28:case 41:case 50:case 52:bytes=1;break;
    case 36:case 110:case 113:case 115:bytes=8;break;
    case 116:bytes=16;break;
    default:return 0;
    }
    return d.width*d.height*bytes;
}
// Original immutable DDS mask table at 0092F640. Order is significant: the
// duplicate ARGB masks first select D3DFMT_A8R8G8B8, never its later alias.
constexpr std::uint32_t DdsFormats[14][6]={
    {24,0,0xff0000,0xff00,0xff,20},{32,0xff000000,0xff0000,0xff00,0xff,21},
    {32,0,0xff0000,0xff00,0xff,22},{16,0,0xf800,0x7e0,0x1f,23},
    {16,0x8000,0x7c00,0x3e0,0x1f,25},{16,0,0x7c00,0x3e0,0x1f,24},
    {16,0xf000,0xf00,0xf0,0xf,26},{8,0,0xe0,0x1c,3,27},{8,0xff,0,0,0,28},
    {16,0xff00,0xe0,0x1c,3,29},{16,0,0xf00,0xf0,0xf,30},
    {32,0xff000000,0xff0000,0xff00,0xff,32},{32,0,0xff0000,0xff00,0xff,33},
    {16,0,0xff,0xff00,0,60}
};
const std::uint32_t* MatchDdsFormat(const std::uint32_t* header) {
    for(const auto& row:DdsFormats)
        if(header[22]==row[0] && header[26]==row[1] && header[23]==row[2] &&
            header[24]==row[3] && header[25]==row[4])return row;
    return nullptr;
}
std::uint32_t BlockDimension(std::int32_t value) {
    // Native uses SAR then JAE (unsigned compare), including corrupt negatives.
    return std::max(static_cast<std::uint32_t>(value>>2),1u);
}
}
namespace texture_detail {
void InitializeTexture2D(Texture2DRecord& t,TextureObjectRuntime& r,void* owner,std::uint32_t flags) {
    t.methods=r.texture2DMethods;t.sampler.methods=r.texture2DSamplerMethods;
    auto& s=t.sampler;s.textureKind=0;s.flags=flags;s.resource=nullptr;s.registryIndex=-1;s.format=0;s.borderColor=0;
    s.addressU=s.addressV=1;s.filterMode=s.mipFilterMode=0;std::memcpy(&s.mipLodBias,&r.defaultMipLodBiasBits,4);
    s.maxMipLevel=0;s.maxAnisotropy=1;t.owner=owner;t.texture=nullptr;t.lockedSurface=nullptr;t.lockState=0;t.storageClass=1;
    if(flags&0x2000) {s.addressU=s.addressV=3;s.filterMode=2;s.mipFilterMode=1;}
}
std::int32_t RegisterTexture(TextureObjectRuntime& r,TextureSamplerRecord* sampler) {
    auto& table=r.textures;
    for(std::int32_t i=0;i<table.count;++i)if(!table.entries[i]) {table.entries[i]=sampler;return i;}
    if(table.count+1>table.capacity) {
        const auto bytes=static_cast<std::uint32_t>((table.count+8)/8*8)*sizeof(void*);auto& allocator=table.allocator;
        auto* entries=static_cast<TextureSamplerRecord**>(allocator.reallocate(allocator.context,table.entries,bytes));
        auto allocated=allocator.getSize(allocator.context,entries);
        if(!entries) {
            entries=static_cast<TextureSamplerRecord**>(allocator.allocate(allocator.context,bytes));allocated=allocator.getSize(allocator.context,entries);
            if(!entries)return -1;
            if(table.count)std::memmove(entries,table.entries,table.count*sizeof(void*));
            if(table.entries)allocator.release(allocator.context,table.entries);
        }
        table.entries=entries;table.capacity=allocated/sizeof(void*);
    }
    const auto index=table.count;table.entries[index]=sampler;++table.count;return index;
}
}
std::uint32_t CubeTextureFormat(std::uint32_t flags,const TextureFormatTables& t) {return TextureFormat(flags,t);}
std::uint32_t VolumeTextureFormat(std::uint32_t flags,const TextureFormatTables& t) {return TextureFormat(flags&0x00ffffffu,t);}
bool SupportsTexture2D(const TextureSupportContext& c,std::uint32_t flags) {return Supports(c,flags,TextureFormat(flags,c.texture2D),3);}
bool SupportsCubeTexture(const TextureSupportContext& c,std::uint32_t flags) {return Supports(c,flags,CubeTextureFormat(flags,c.cube),5);}
bool SupportsVolumeTexture(const TextureSupportContext& c,std::uint32_t flags) {return Supports(c,flags,VolumeTextureFormat(flags,c.volume),4);}
bool SameTexture2DFormat(const TextureSupportContext& c,std::uint32_t a,std::uint32_t b) {return TextureFormat(a,c.texture2D)==TextureFormat(b,c.texture2D);}
bool SameCubeTextureFormat(const TextureSupportContext& c,std::uint32_t a,std::uint32_t b) {return CubeTextureFormat(a,c.cube)==CubeTextureFormat(b,c.cube);}
bool SameVolumeTextureFormat(const TextureSupportContext& c,std::uint32_t a,std::uint32_t b) {return VolumeTextureFormat(a,c.volume)==VolumeTextureFormat(b,c.volume);}
void FitTextureDimensions2D(const TextureDimensionLimits& c,std::int32_t& width,std::int32_t& height) {
    width=NearestPowerOfTwo(Clamp(width,c.minimumWidth,c.maximumWidth));
    height=NearestPowerOfTwo(Clamp(height,c.minimumHeight,c.maximumHeight));
    if(c.maximumAspectRatio) {
        if(width>=height) {
            if(width/height>c.maximumAspectRatio)height=NearestPowerOfTwo(width/c.maximumAspectRatio);
        } else if(height/width>c.maximumAspectRatio)width=NearestPowerOfTwo(height/c.maximumAspectRatio);
    }
}
void FitCubeTextureSize(const TextureDimensionLimits& c,std::int32_t& size) {size=NearestPowerOfTwo(Clamp(size,c.minimumCubeSize,c.maximumCubeSize));}
TextureResourceRecord* TextureFromSampler(TextureSamplerRecord* sampler) {
    // 00761AA0 subtracts even from null, unlike a nullable C++ base cast.
    return reinterpret_cast<TextureResourceRecord*>(reinterpret_cast<std::uintptr_t>(sampler)-sizeof(void*));
}
std::uint32_t Texture2DResourceType() {return 0;}
void DestroyTextureSampler(TextureSamplerRecord& t,const TextureSamplerMethods* methods) {t.methods=methods;}
void DeleteTextureResourceBase(TextureResourceRecord& t,std::uint32_t flags,TextureObjectRuntime& r) {
    t.methods=r.deletedResourceMethods;if(flags&1)r.deleteObject(r.deleteContext,&t);
}
void DeleteTexture2D(Texture2DRecord& t,std::uint32_t flags,TextureObjectRuntime& r) {
    DestroyTextureSampler(t.sampler,r.deletedSamplerMethods);DeleteTextureResourceBase(t,flags,r);
}
void DeleteTextureSampler(TextureSamplerRecord& t,std::uint32_t flags,TextureObjectRuntime& r) {
    DestroyTextureSampler(t,r.deletedSamplerMethods);if(flags&1)r.deleteObject(r.deleteContext,&t);
}
void DeleteTexture2DFromSampler(TextureSamplerRecord& t,std::uint32_t flags,TextureObjectRuntime& r) {DeleteTexture2D(Texture2D(t),flags,r);}
void ReleaseTexture2D(Texture2DRecord& t,TextureObjectRuntime& r) {
    if(t.lockedSurface) {t.lockedSurface->methods->UnlockRect(t.lockedSurface);t.lockedSurface->methods->Release(t.lockedSurface);t.lockedSurface=nullptr;}
    if(t.texture)t.texture->methods->Release(t.texture);
    if(t.sampler.registryIndex>=0)r.textures.entries[t.sampler.registryIndex]=nullptr;
    auto* identity=t.sampler.methods->Resource(&t.sampler);
    if(identity==r.renderTarget)r.resetRenderTarget(r.driverContext);
    for(unsigned stage=0;stage<16;++stage) {
        auto& cached=r.shared->blocks->caches->boundTextures[stage];
        if(cached==identity) {auto* device=Device(r);if(device)device->methods->SetTexture(device,stage,nullptr);cached=nullptr;}
    }
    t.sampler.methods->Delete(&t.sampler,1);
}
void ReleaseTexture2DFromSampler(TextureSamplerRecord& t,TextureObjectRuntime& r) {ReleaseTexture2D(Texture2D(t),r);}
void DropTexture2DForReset(TextureSamplerRecord& sampler) {
    auto& t=Texture2D(sampler);
    if(t.lockedSurface) {t.lockedSurface->methods->UnlockRect(t.lockedSurface);t.lockedSurface->methods->Release(t.lockedSurface);t.lockedSurface=nullptr;}
    if(t.texture) {t.texture->methods->Release(t.texture);t.texture=nullptr;t.sampler.resource=nullptr;}
}
bool RestoreTexture2DAfterReset(TextureSamplerRecord& sampler,TextureObjectRuntime& r) {
    auto& t=Texture2D(sampler);auto* device=Device(r);
    const auto result=device->methods->CreateTexture(device,t.width,t.height,t.sampler.mipCount,1,t.sampler.format,0,&t.texture,nullptr);
    if(result!=0)return Error(r.diagnostics,TextureObjectFailure::RestoreTexture,result);
    t.sampler.resource=reinterpret_cast<BaseTexture9*>(t.texture);return true;
}
void ReleaseTexturesForReset(TextureObjectRuntime& r) {
    for(std::int32_t i=0;i<r.textures.count;++i) {auto* p=r.textures.entries[i];if(p && (p->flags&15)==6)p->methods->ReleaseForReset(p);}
}
bool RestoreTexturesAfterReset(TextureObjectRuntime& r) {
    for(std::int32_t i=0;i<r.textures.count;++i) {auto* p=r.textures.entries[i];if(p && (p->flags&15)==6 && !p->methods->RestoreAfterReset(p))return false;}
    return true;
}
void ClearTextureRegistries(TextureObjectRuntime& r) {
    if(r.driverPresent && Device(r) && r.textureStateBlock!=-1) {r.releaseStateBlock(r.driverContext,r.textureStateBlock);r.textureStateBlock=-1;}
    if(Device(r))for(unsigned i=0;i<8;++i) {auto* device=Device(r);device->methods->SetTexture(device,i,nullptr);}
    for(std::int32_t i=0;i<r.textures.count;++i) {auto* p=r.textures.entries[i];if(p)p->methods->Delete(p,1);}
    auto& textures=r.textures;if(textures.entries)textures.allocator.release(textures.allocator.context,textures.entries);
    textures.entries=nullptr;textures.count=textures.capacity=0;
    auto& palettes=r.shared->palettes;if(palettes.entries)palettes.allocator.release(palettes.allocator.context,palettes.entries);
    palettes.entries=nullptr;palettes.count=palettes.capacity=0;
}
void PreLoadTexture2D(Texture2DRecord& t) {if(t.texture)t.texture->methods->PreLoad(t.texture);}
std::uint16_t TextureMipCount(const TextureResourceRecord& t) {return t.sampler.mipCount;}
bool SetTextureAddress(TextureResourceRecord& t,std::uint32_t value) {t.sampler.addressU=t.sampler.addressV=static_cast<std::uint8_t>(value);return true;}
bool SetTextureAddressU(TextureResourceRecord& t,std::uint32_t value) {t.sampler.addressU=static_cast<std::uint8_t>(value);return true;}
bool SetTextureAddressV(TextureResourceRecord& t,std::uint32_t value) {t.sampler.addressV=static_cast<std::uint8_t>(value);return true;}
bool SetTextureBorderColor(TextureResourceRecord& t,std::uint32_t value) {t.sampler.borderColor=value;return true;}
bool SetTextureFilter(TextureResourceRecord& t,std::uint32_t value) {t.sampler.filterMode=static_cast<std::uint8_t>(value);return true;}
bool SetTextureMipFilter(TextureResourceRecord& t,std::uint32_t value) {t.sampler.mipFilterMode=static_cast<std::uint8_t>(value);return true;}
bool SetTextureLodBiasBits(TextureResourceRecord& t,std::uint32_t value) {std::memcpy(&t.sampler.mipLodBias,&value,4);return true;}
bool SetTextureMaximumMipLevel(TextureResourceRecord& t,std::uint32_t value) {t.sampler.maxMipLevel=static_cast<std::uint16_t>(value);return true;}
bool SetTextureAnisotropy(TextureResourceRecord& t,std::int32_t value,std::int32_t capability) {t.sampler.maxAnisotropy=static_cast<std::uint8_t>(std::max(1,std::min(value,capability)));return true;}
std::uint32_t Texture2DSizeBytes(const Texture2DRecord& t) {
    if(!t.texture)return 0;
    std::uint32_t total=0;
    for(unsigned level=0;level<t.sampler.mipCount;++level) {SurfaceDescription9 desc;
        if(t.texture->methods->GetLevelDescription(t.texture,level,&desc)==0)total+=LevelBytes(desc);}
    return total;
}
bool AddTextureDirtyRectangle(Texture2DRecord& t,const void* rect,TextureObjectDiagnostics diagnostics) {
    const auto result=t.texture->methods->AddDirtyRect(t.texture,rect);return result==0 || Error(diagnostics,TextureObjectFailure::DirtyRectangle,result);
}
bool GetTextureLevelInfo(Texture2DRecord& t,TextureLevelInfo& output,std::uint32_t level,TextureObjectDiagnostics diagnostics) {
    output.flags=t.sampler.flags;SurfaceDescription9 desc;const auto result=t.texture->methods->GetLevelDescription(t.texture,level,&desc);
    if(result!=0)return Error(diagnostics,TextureObjectFailure::GetLevelDescription,result);
    output.width=static_cast<std::uint16_t>(desc.width);output.height=static_cast<std::uint16_t>(desc.height);return true;
}
bool UploadTextureDds(Texture2DRecord& t,const void* data,std::uint32_t bytes,std::int32_t levels,std::int32_t skipLevels,TextureObjectDiagnostics diagnostics) {
    if(!data)return Error(diagnostics,TextureObjectFailure::NullDds);
    if(bytes<128)return Error(diagnostics,TextureObjectFailure::InvalidDds);
    auto* header=static_cast<const std::uint32_t*>(data);
    if(header[0]!=0x20534444)return Error(diagnostics,TextureObjectFailure::InvalidDds);
    auto width=static_cast<std::int32_t>(header[4]),height=static_cast<std::int32_t>(header[3]);
    const auto fourCC=header[21];const auto format=t.sampler.format;
    if(fourCC!=format) {
        const auto* row=MatchDdsFormat(header);
        if(!row)return Error(diagnostics,TextureObjectFailure::UnsupportedDdsFormat);
        if(row[5]!=format)return Error(diagnostics,TextureObjectFailure::DdsShapeOrFormatMismatch);
    }
    auto* source=reinterpret_cast<const std::uint8_t*>(data)+128;
    const auto remaining=bytes-128;
    for(std::int32_t i=0;i<skipLevels;++i) {
        auto size=(BlockDimension(width)*BlockDimension(height))<<(t.storageClass&31);
        if(fourCC!=format)size*=t.storageClass;
        source+=size;width=std::max(width>>1,1);height=std::max(height>>1,1);
    }
    if(width!=t.width || height!=t.height)return Error(diagnostics,TextureObjectFailure::DdsShapeOrFormatMismatch);
    if(static_cast<std::int32_t>(remaining)<=0)return Error(diagnostics,TextureObjectFailure::InsufficientDdsBytes);
    for(std::int32_t level=0;level<levels;++level) {
        std::uint32_t size;
        if(header[21]==116)size=((static_cast<std::uint32_t>(width)*16+3)&~3u)*static_cast<std::uint32_t>(height);
        else if(header[21]==t.sampler.format)size=(BlockDimension(width)*BlockDimension(height))<<(t.storageClass&31);
        else size=(((header[22]>>3)*static_cast<std::uint32_t>(width)+3)&~3u)*static_cast<std::uint32_t>(height);
        if(remaining<size)return Error(diagnostics,TextureObjectFailure::InsufficientDdsBytes);
        LockedRectangle9 locked;const auto result=t.texture->methods->LockRect(t.texture,level,&locked,nullptr,0);
        if(result!=0)return Error(diagnostics,TextureObjectFailure::LockRectangle,result);
        std::memmove(locked.bits,source,size);t.texture->methods->UnlockRect(t.texture,level);
        source+=size;width=std::max(width>>1,1);height=std::max(height>>1,1);
    }
    return true;
}
TextureResourceRecord* CreateTextureDds(TextureObjectRuntime& r,void* owner,const void* data,
    std::uint32_t bytes,std::uint32_t flags,std::int32_t levels,std::int32_t skipLevels) {
    if(!data) {Error(r.diagnostics,TextureObjectFailure::NullDds);return nullptr;}
    if(bytes<128) {Error(r.diagnostics,TextureObjectFailure::InvalidDds);return nullptr;}
    const auto* header=static_cast<const std::uint32_t*>(data);
    if(header[0]!=0x20534444) {Error(r.diagnostics,TextureObjectFailure::InvalidDds);return nullptr;}
    if(header[28]&0x200)return r.createCubeDds(r.driverContext,data,bytes,flags,levels,skipLevels);
    auto width=static_cast<std::int32_t>(header[4]),height=static_cast<std::int32_t>(header[3]);
    auto fileLevels=1;
    if(header[2]&0x20000) {
        fileLevels=static_cast<std::int32_t>(header[7]);
        if(fileLevels<=0) {Error(r.diagnostics,TextureObjectFailure::InvalidDdsMipCount);return nullptr;}
    }
    if(skipLevels>=fileLevels)skipLevels=fileLevels-1;
    for(auto remaining=skipLevels;remaining>0;--remaining) {
        if((header[20]&4) && (header[21]&0xffffff)==0x545844 && (width==4 || height==4)) {skipLevels-=remaining;break;}
        width=std::max(width>>1,1);height=std::max(height>>1,1);
    }
    auto* t=static_cast<Texture2DRecord*>(r.objectAllocator.allocate(r.objectAllocator.context,sizeof(Texture2DRecord)));
    if(!t) {Error(r.diagnostics,TextureObjectFailure::TextureOutOfMemory);return nullptr;}
    texture_detail::InitializeTexture2D(*t,r,owner,flags);
    const auto failed=[&]() -> TextureResourceRecord* {DeleteTexture2D(*t,1,r);return nullptr;};
    const bool renderTarget=(flags&15)==6;
    const bool clamp=renderTarget && r.clampRenderTargets && (flags&0x1000);
    if(clamp) {width=std::min(width,r.backbufferWidth);height=std::min(height,r.backbufferHeight);}
    if(flags&0x2000) {
        if(!(r.shared->blocks->state->caps7564&0x40)) {Error(r.diagnostics,TextureObjectFailure::NonPowerOfTwoUnsupported);return failed();}
        levels=1;width=Clamp(width,r.limits.minimumWidth,r.limits.maximumWidth);height=Clamp(height,r.limits.minimumHeight,r.limits.maximumHeight);
    }
    if(clamp) {while(width>r.backbufferWidth)width>>=1;while(height>r.backbufferHeight)height>>=1;}
    if(!levels)levels=fileLevels;
    levels=std::min(static_cast<std::int32_t>(static_cast<std::uint32_t>(fileLevels)-static_cast<std::uint32_t>(skipLevels)),levels);
    if(header[20]&4) {
        t->sampler.format=header[21];
        if(header[21]!=116)t->storageClass=header[21]==0x31545844 ? 3 : 4;
    } else {
        const auto* row=MatchDdsFormat(header);
        if(!row) {Error(r.diagnostics,TextureObjectFailure::UnsupportedDdsFormat);return failed();}
        t->sampler.format=row[5];t->storageClass=static_cast<std::uint16_t>(row[0]>>3);
    }
    auto* device=Device(r);const auto result=device->methods->CreateTexture(device,width,height,levels,
        renderTarget ? 1 : 0,t->sampler.format,renderTarget ? 0 : 1,&t->texture,nullptr);
    // Unlike reset and blank-texture creation, 007E887B uses JL, not JNE.
    if(result<0) {Error(r.diagnostics,TextureObjectFailure::CreateDdsTexture,result);return failed();}
    t->sampler.resource=reinterpret_cast<BaseTexture9*>(t->texture);
    t->sampler.mipCount=static_cast<std::uint16_t>(t->texture->methods->GetLevelCount(t->texture));
    t->width=static_cast<std::uint16_t>(width);t->height=static_cast<std::uint16_t>(height);
    const auto index=texture_detail::RegisterTexture(r,&t->sampler);
    if(index<0) {Error(r.diagnostics,TextureObjectFailure::RegistryOutOfMemory);return failed();}
    t->sampler.registryIndex=index;
    if(!UploadTextureDds(*t,data,bytes,levels,skipLevels,r.diagnostics))return failed();
    return t;
}
} // namespace dagor_native::dx9
