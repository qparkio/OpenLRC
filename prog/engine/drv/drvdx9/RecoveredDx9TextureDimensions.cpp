#include "../../include/native_dx9_texture_dimensions.h"

namespace dagor_native::dx9 {
namespace {
DimensionTextureRecord& Root(TextureSamplerRecord& sampler) {
    return *reinterpret_cast<DimensionTextureRecord*>(reinterpret_cast<std::uint8_t*>(&sampler)-4);
}
bool Error(DimensionTextureDiagnostics d,DimensionTextureFailure failure,Result result=0) {
    if(d.report)d.report(d.context,failure,result);return false;
}
}
std::uint32_t CubeTextureResourceType() {return 1;}
std::uint32_t VolumeTextureResourceType() {return 2;}
void ReleaseDimensionTexture(DimensionTextureRecord& t,TextureObjectRuntime& r) {
    if(t.texture)t.texture->methods->Release(t.texture);
    if(t.sampler.registryIndex>=0)r.textures.entries[t.sampler.registryIndex]=nullptr;
    auto* identity=t.sampler.methods->Resource(&t.sampler);
    if(identity==r.renderTarget)r.resetRenderTarget(r.driverContext);
    for(unsigned stage=0;stage<16;++stage) {
        auto& cached=r.shared->blocks->caches->boundTextures[stage];
        if(cached==identity) {
            auto* device=r.shared->blocks->state->render->device;
            if(device)device->methods->SetTexture(device,stage,nullptr);
            cached=nullptr;
        }
    }
    t.sampler.methods->Delete(&t.sampler,1);
}
void ReleaseDimensionTextureFromSampler(TextureSamplerRecord& t,TextureObjectRuntime& r) {ReleaseDimensionTexture(Root(t),r);}
void DropDimensionTextureForReset(TextureSamplerRecord& s) {
    auto& t=Root(s);
    if(t.texture) {t.texture->methods->Release(t.texture);t.texture=nullptr;s.resource=nullptr;}
}
bool RestoreCubeTextureAfterReset(TextureSamplerRecord& s,Device9* device,DimensionTextureDiagnostics d) {
    auto& t=static_cast<CubeTextureRecord&>(Root(s));
    const auto result=device->methods->CreateCubeTexture(device,t.edge,s.mipCount,1,s.format,0,reinterpret_cast<CubeTexture9**>(&t.texture),nullptr);
    if(result!=0)return Error(d,DimensionTextureFailure::RestoreCube,result);
    s.resource=reinterpret_cast<BaseTexture9*>(t.texture);return true;
}
bool RestoreVolumeTextureAfterReset(TextureSamplerRecord& s,Device9* device,DimensionTextureDiagnostics d) {
    auto& t=static_cast<VolumeTextureRecord&>(Root(s));
    const auto result=device->methods->CreateVolumeTexture(device,t.width,t.height,t.depth,s.mipCount,1,s.format,0,reinterpret_cast<VolumeTexture9**>(&t.texture),nullptr);
    if(result!=0)return Error(d,DimensionTextureFailure::RestoreVolume,result);
    s.resource=reinterpret_cast<BaseTexture9*>(t.texture);return true;
}
bool SetVolumeTextureAddress(VolumeTextureRecord& t,std::uint32_t value) {t.addressW=t.sampler.addressV=t.sampler.addressU=static_cast<std::uint8_t>(value);return true;}
bool SetVolumeTextureAddressW(VolumeTextureRecord& t,std::uint32_t value) {t.addressW=static_cast<std::uint8_t>(value);return true;}
bool GetCubeTextureLevelInfo(CubeTextureRecord& t,CubeTextureLevelInfo& out,std::uint32_t level,DimensionTextureDiagnostics d) {
    out.flags=t.sampler.flags;SurfaceDescription9 description;auto* texture=reinterpret_cast<CubeTexture9*>(t.texture);
    const auto result=texture->methods->GetLevelDescription(texture,level,&description);
    if(result!=0)return Error(d,DimensionTextureFailure::CubeLevelInfo,result);
    out.edge=description.width;return true;
}
bool GetVolumeTextureLevelInfo(VolumeTextureRecord& t,VolumeTextureLevelInfo& out,std::uint32_t level,DimensionTextureDiagnostics d) {
    out.flags=t.sampler.flags;VolumeDescription9 description;auto* texture=reinterpret_cast<VolumeTexture9*>(t.texture);
    const auto result=texture->methods->GetLevelDescription(texture,level,&description);
    if(result!=0)return Error(d,DimensionTextureFailure::VolumeLevelInfo,result);
    out.width=description.width;out.height=description.height;out.depth=description.depth;return true;
}
bool UploadVolumeLuminance(VolumeTextureRecord&,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t,DimensionTextureDiagnostics d) {return Error(d,DimensionTextureFailure::UnsupportedVolumeUpload);}
bool UploadVolumePair(VolumeTextureRecord&,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t,DimensionTextureDiagnostics d) {return Error(d,DimensionTextureFailure::UnsupportedVolumeUpload);}
bool UploadVolumeRaw(VolumeTextureRecord&,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t,DimensionTextureDiagnostics d) {return Error(d,DimensionTextureFailure::UnsupportedVolumeUpload);}
} // namespace dagor_native::dx9
