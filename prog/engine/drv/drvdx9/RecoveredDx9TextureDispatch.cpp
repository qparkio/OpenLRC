#include "../../include/native_dx9_texture_dispatch.h"
#include "../../include/native_shader_state.h"
#include <cassert>
#include <cstdlib>
#include <cstring>

namespace dagor_native::dx9 {
void ReleaseTextureSamplerBase(TextureSamplerRecord& sampler,TextureObjectRuntime& runtime) {
    if(sampler.registryIndex>=0)runtime.textures.entries[sampler.registryIndex]=nullptr;
    auto* resource=sampler.methods->Resource(&sampler);
    if(resource==runtime.renderTarget)runtime.resetRenderTarget(runtime.driverContext);
    for(unsigned stage=0;stage<16;++stage) {
        auto& cached=runtime.shared->blocks->caches->boundTextures[stage];
        if(cached==resource) {
            auto* device=runtime.shared->blocks->state->render->device;
            if(device)device->methods->SetTexture(device,stage,nullptr);
            cached=nullptr;
        }
    }
    sampler.methods->Delete(&sampler,1);
}
namespace {
TextureDispatchRuntime* active=nullptr;
TextureDispatchRuntime& Active(){assert(active);return *active;}
TextureObjectRuntime& Objects(){assert(Active().objects);return *Active().objects;}
Device9* Device(){return Objects().shared->blocks->state->render->device;}
Texture2DRecord& TwoD(TextureResourceRecord* p){return *reinterpret_cast<Texture2DRecord*>(p);}
DimensionTextureRecord& Dimension(TextureResourceRecord* p){return *reinterpret_cast<DimensionTextureRecord*>(p);}
[[noreturn]] void PureVirtual(){auto& r=Active();if(r.pureVirtual)r.pureVirtual(r.pureVirtualContext);std::abort();}
#if defined(_MSC_VER) && defined(_M_IX86)
#define TEXTURE_THUNK __fastcall
#define TEXTURE_EDX ,void*
#else
#define TEXTURE_THUNK LRC_DX9_THISCALL
#define TEXTURE_EDX
#endif
void TEXTURE_THUNK DeleteBase(TextureResourceRecord* p TEXTURE_EDX,std::uint32_t flags){DeleteTextureResourceBase(*p,flags,Objects());}
void TEXTURE_THUNK Delete(TextureResourceRecord* p TEXTURE_EDX,std::uint32_t flags){DeleteTexture2D(TwoD(p),flags,Objects());}
void TEXTURE_THUNK Release2D(TextureResourceRecord* p TEXTURE_EDX){ReleaseTexture2D(TwoD(p),Objects());}
void TEXTURE_THUNK ReleaseDimension(TextureResourceRecord* p TEXTURE_EDX){ReleaseDimensionTexture(Dimension(p),Objects());}
std::uint32_t TEXTURE_THUNK Zero(TextureResourceRecord* TEXTURE_EDX){return Texture2DResourceType();}
std::uint32_t TEXTURE_THUNK One(TextureResourceRecord* TEXTURE_EDX){return CubeTextureResourceType();}
std::uint32_t TEXTURE_THUNK Two(TextureResourceRecord* TEXTURE_EDX){return VolumeTextureResourceType();}
void TEXTURE_THUNK Preload(TextureResourceRecord* p TEXTURE_EDX){PreLoadTexture2D(TwoD(p));}
std::uint32_t TEXTURE_THUNK Size(TextureResourceRecord* p TEXTURE_EDX){return Texture2DSizeBytes(TwoD(p));}
std::uint32_t TEXTURE_THUNK Mips(TextureResourceRecord* p TEXTURE_EDX){return TextureMipCount(*p);}
std::uint32_t TEXTURE_THUNK Address(TextureResourceRecord* p TEXTURE_EDX,std::uint32_t v){return SetTextureAddress(*p,v);}
std::uint32_t TEXTURE_THUNK VolumeAddress(TextureResourceRecord* p TEXTURE_EDX,std::uint32_t v){return SetVolumeTextureAddress(*reinterpret_cast<VolumeTextureRecord*>(p),v);}
#define SETTER(name,body,type) std::uint32_t TEXTURE_THUNK name(TextureResourceRecord* p TEXTURE_EDX,type v){return body(*p,v);}
SETTER(AddressU,SetTextureAddressU,std::uint32_t)
SETTER(AddressV,SetTextureAddressV,std::uint32_t)
SETTER(Border,SetTextureBorderColor,std::uint32_t)
SETTER(Filter,SetTextureFilter,std::uint32_t)
SETTER(MipFilter,SetTextureMipFilter,std::uint32_t)
SETTER(LodBias,SetTextureLodBiasBits,std::uint32_t)
SETTER(MaxMip,SetTextureMaximumMipLevel,std::uint32_t)
#undef SETTER
std::uint32_t TEXTURE_THUNK Anisotropy(TextureResourceRecord* p TEXTURE_EDX,std::int32_t v){assert(Active().maximumAnisotropy);return SetTextureAnisotropy(*p,v,static_cast<std::int32_t>(*Active().maximumAnisotropy));}
std::uint32_t TEXTURE_THUNK Pair(TextureResourceRecord* p TEXTURE_EDX,const void* source,std::int32_t pitch,std::int32_t level,std::uint32_t flags){return UploadTexturePair(TwoD(p),source,pitch,level,flags,*Active().channels);}
std::uint32_t TEXTURE_THUNK Luminance(TextureResourceRecord* p TEXTURE_EDX,const void* source,std::int32_t pitch,std::int32_t level,std::uint32_t flags){return UploadTextureLuminance(TwoD(p),source,pitch,level,flags,*Active().channels);}
std::uint32_t TEXTURE_THUNK Pixels(TextureResourceRecord* p TEXTURE_EDX,const void* source,std::int32_t pitch,std::int32_t level,std::uint32_t flags){return UploadTexturePixels(TwoD(p),source,pitch,level,flags,*Active().pixels);}
std::uint32_t TEXTURE_THUNK Region(TextureResourceRecord* p TEXTURE_EDX,const void* source,std::int32_t pitch,std::int32_t x,std::int32_t y,std::int32_t width,std::int32_t height,std::uint32_t level){return UpdateTextureRegion(TwoD(p),source,pitch,x,y,width,height,level,Active().pixels->diagnostics);}
std::uint32_t TEXTURE_THUNK Raw(TextureResourceRecord* p TEXTURE_EDX,const void* source,std::int32_t pitch,std::uint32_t level,std::uint32_t flags){return UploadTextureRawBytes(TwoD(p),source,pitch,level,flags,Active().channels->diagnostics);}
std::uint32_t TEXTURE_THUNK Dds(TextureResourceRecord* p TEXTURE_EDX,const void* source,std::uint32_t bytes,std::int32_t levels,std::int32_t skip){return UploadTextureDds(TwoD(p),source,bytes,levels,skip,Objects().diagnostics);}
std::uint32_t TEXTURE_THUNK Read(TextureResourceRecord* p TEXTURE_EDX,void* dest,std::int32_t pitch,std::int32_t x,std::int32_t y,std::int32_t width,std::int32_t height,std::uint32_t level){return ReadRenderTargetPixels(TwoD(p),dest,pitch,x,y,width,height,level,*Active().access);}
std::uint32_t TEXTURE_THUNK Lock(TextureResourceRecord* p TEXTURE_EDX,void** output,std::int32_t* pitch,std::uint32_t level){return LockTexturePixels(TwoD(p),output,pitch,level,*Active().access);}
std::int32_t TEXTURE_THUNK Unlock(TextureResourceRecord* p TEXTURE_EDX){return UnlockTexturePixels(TwoD(p),Active().access->diagnostics);}
std::uint32_t TEXTURE_THUNK LockRgba(TextureResourceRecord* p TEXTURE_EDX,void** output,std::int32_t* pitch,std::uint32_t level,std::int32_t reserved,std::uint32_t flags){return LockWritableTextureRgba(TwoD(p),output,pitch,level,reserved,flags,*Active().access);}
std::uint32_t TEXTURE_THUNK UnlockRgba(TextureResourceRecord* p TEXTURE_EDX){return UnlockTexturePixelsVirtual(*p);}
std::uint32_t TEXTURE_THUNK Dirty(TextureResourceRecord* p TEXTURE_EDX,const void* rectangle){return AddTextureDirtyRectangle(TwoD(p),rectangle,Objects().diagnostics);}
std::uint32_t TEXTURE_THUNK Info(TextureResourceRecord* p TEXTURE_EDX,TextureLevelInfo* output,std::uint32_t level){return GetTextureLevelInfo(TwoD(p),*output,level,Objects().diagnostics);}
std::uint32_t TEXTURE_THUNK CubePair(CubeTextureRecord* p TEXTURE_EDX,const void* source,std::int32_t pitch,std::uint32_t face,std::int32_t level,std::uint32_t flags){return UploadCubeTexturePair(*p,source,pitch,face,level,flags,*Active().channels);}
std::uint32_t TEXTURE_THUNK CubeLuminance(CubeTextureRecord* p TEXTURE_EDX,const void* source,std::int32_t pitch,std::uint32_t face,std::int32_t level,std::uint32_t flags){return UploadCubeTextureLuminance(*p,source,pitch,face,level,flags,*Active().channels);}
std::uint32_t TEXTURE_THUNK CubePixels(CubeTextureRecord* p TEXTURE_EDX,const void* source,std::int32_t pitch,std::uint32_t face,std::int32_t level,std::uint32_t flags){return UploadCubeTexturePixels(*p,source,pitch,face,level,flags,*Active().pixels);}
std::uint32_t TEXTURE_THUNK CubeRaw(CubeTextureRecord* p TEXTURE_EDX,const void* source,std::int32_t pitch,std::uint32_t face,std::uint32_t level,std::uint32_t flags){return UploadCubeTextureRaw(*p,source,pitch,face,level,flags,Active().channels->diagnostics);}
std::uint32_t TEXTURE_THUNK CubeInfo(CubeTextureRecord* p TEXTURE_EDX,CubeTextureLevelInfo* output,std::uint32_t level){return GetCubeTextureLevelInfo(*p,*output,level,Active().dimensionDiagnostics);}
std::uint32_t TEXTURE_THUNK AddressW(VolumeTextureRecord* p TEXTURE_EDX,std::uint32_t v){return SetVolumeTextureAddressW(*p,v);}
std::uint32_t TEXTURE_THUNK VolumePair(VolumeTextureRecord* p TEXTURE_EDX,const void* source,std::int32_t row,std::int32_t slice,std::int32_t level,std::uint32_t flags){return UploadVolumePair(*p,source,row,slice,level,flags,Active().dimensionDiagnostics);}
std::uint32_t TEXTURE_THUNK VolumeLuminance(VolumeTextureRecord* p TEXTURE_EDX,const void* source,std::int32_t row,std::int32_t slice,std::int32_t level,std::uint32_t flags){return UploadVolumeLuminance(*p,source,row,slice,level,flags,Active().dimensionDiagnostics);}
std::uint32_t TEXTURE_THUNK VolumePixels(VolumeTextureRecord* p TEXTURE_EDX,const void* source,std::int32_t row,std::int32_t slice,std::int32_t level,std::uint32_t flags){return UploadVolumeTexturePixels(*p,source,row,slice,level,flags,*Active().pixels);}
std::uint32_t TEXTURE_THUNK VolumeRaw(VolumeTextureRecord* p TEXTURE_EDX,const void* source,std::int32_t row,std::int32_t slice,std::int32_t level,std::uint32_t flags){return UploadVolumeRaw(*p,source,row,slice,level,flags,Active().dimensionDiagnostics);}
std::uint32_t TEXTURE_THUNK VolumeInfo(VolumeTextureRecord* p TEXTURE_EDX,VolumeTextureLevelInfo* output,std::uint32_t level){return GetVolumeTextureLevelInfo(*p,*output,level,Active().dimensionDiagnostics);}
void TEXTURE_THUNK SamplerDelete(TextureSamplerRecord* p TEXTURE_EDX,std::uint32_t flags){DeleteTexture2DFromSampler(*p,flags,Objects());}
void TEXTURE_THUNK SamplerBaseDelete(TextureSamplerRecord* p TEXTURE_EDX,std::uint32_t flags){DeleteTextureSampler(*p,flags,Objects());}
TextureResourceRecord* TEXTURE_THUNK SamplerResource(TextureSamplerRecord* p TEXTURE_EDX){return TextureFromSampler(p);}
TextureResourceRecord* TEXTURE_THUNK SamplerNull(TextureSamplerRecord* TEXTURE_EDX){return nullptr;}
void TEXTURE_THUNK Drop2D(TextureSamplerRecord* p TEXTURE_EDX){DropTexture2DForReset(*p);}
void TEXTURE_THUNK DropDimension(TextureSamplerRecord* p TEXTURE_EDX){DropDimensionTextureForReset(*p);}
bool TEXTURE_THUNK Restore2D(TextureSamplerRecord* p TEXTURE_EDX){return RestoreTexture2DAfterReset(*p,Objects());}
bool TEXTURE_THUNK RestoreCube(TextureSamplerRecord* p TEXTURE_EDX){return RestoreCubeTextureAfterReset(*p,Device(),Active().dimensionDiagnostics);}
bool TEXTURE_THUNK RestoreVolume(TextureSamplerRecord* p TEXTURE_EDX){return RestoreVolumeTextureAfterReset(*p,Device(),Active().dimensionDiagnostics);}
void TEXTURE_THUNK SamplerRelease2D(TextureSamplerRecord* p TEXTURE_EDX){ReleaseTexture2DFromSampler(*p,Objects());}
void TEXTURE_THUNK SamplerReleaseDimension(TextureSamplerRecord* p TEXTURE_EDX){ReleaseDimensionTextureFromSampler(*p,Objects());}
void TEXTURE_THUNK SamplerReleaseBase(TextureSamplerRecord* p TEXTURE_EDX){ReleaseTextureSamplerBase(*p,Objects());}
void TEXTURE_THUNK PureVoid(TextureResourceRecord* TEXTURE_EDX){PureVirtual();}
std::uint32_t TEXTURE_THUNK PureWord(TextureResourceRecord* TEXTURE_EDX){PureVirtual();}
TextureResourceRecord* TEXTURE_THUNK PureResource(TextureSamplerRecord* TEXTURE_EDX){PureVirtual();}
void TEXTURE_THUNK PureSampler(TextureSamplerRecord* TEXTURE_EDX){PureVirtual();}
bool TEXTURE_THUNK PureRestore(TextureSamplerRecord* TEXTURE_EDX){PureVirtual();}
template<class A,class B>void Connect(A& to,B from){static_assert(sizeof(to)==sizeof(from));std::memcpy(&to,&from,sizeof(to));}
void Common(TextureCommonMethods& m,unsigned kind) {
    Connect(m.Delete,Delete);Connect(m.Release,kind ? ReleaseDimension : Release2D);
    Connect(m.ResourceType,kind==0 ? Zero : kind==1 ? One : Two);Connect(m.PreLoad,Preload);
    Connect(m.SizeBytes,kind==2 ? Zero : Size);Connect(m.MipCount,Mips);
    Connect(m.SetAddress,kind==2 ? VolumeAddress : Address);Connect(m.SetAddressU,AddressU);Connect(m.SetAddressV,AddressV);
    Connect(m.SetBorderColor,Border);Connect(m.SetFilter,Filter);Connect(m.SetMipFilter,MipFilter);
    Connect(m.SetLodBiasBits,LodBias);Connect(m.SetMaximumMipLevel,MaxMip);Connect(m.SetAnisotropy,Anisotropy);
}
CompleteTexture2DMethods Make2D(){CompleteTexture2DMethods m{};Common(m,0);
    Connect(m.UploadPair,Pair);Connect(m.UploadLuminance,Luminance);Connect(m.UploadPixels,Pixels);Connect(m.UpdateRegion,Region);
    Connect(m.UploadRaw,Raw);Connect(m.UploadDds,Dds);Connect(m.ReadPixels,Read);Connect(m.Lock,Lock);Connect(m.Unlock,Unlock);
    Connect(m.LockWritableRgba,LockRgba);Connect(m.UnlockWritableRgba,UnlockRgba);Connect(m.MarkDirty,Dirty);Connect(m.GetLevelInfo,Info);return m;}
CompleteCubeTextureMethods MakeCube(){CompleteCubeTextureMethods m{};Common(m,1);
    Connect(m.UploadPair,CubePair);Connect(m.UploadLuminance,CubeLuminance);Connect(m.UploadPixels,CubePixels);Connect(m.UploadRaw,CubeRaw);Connect(m.GetLevelInfo,CubeInfo);return m;}
CompleteVolumeTextureMethods MakeVolume(){CompleteVolumeTextureMethods m{};Common(m,2);Connect(m.SetAddressW,AddressW);
    Connect(m.UploadPair,VolumePair);Connect(m.UploadLuminance,VolumeLuminance);Connect(m.UploadPixels,VolumePixels);Connect(m.UploadRaw,VolumeRaw);Connect(m.GetLevelInfo,VolumeInfo);return m;}
TextureSamplerMethods MakeSampler(unsigned kind){TextureSamplerMethods m{};
    Connect(m.Delete,SamplerDelete);Connect(m.Resource,SamplerResource);Connect(m.AsTexture2D,kind==0 ? SamplerResource : SamplerNull);
    Connect(m.AsCubeTexture,kind==1 ? SamplerResource : SamplerNull);Connect(m.VolumeInfo,kind==2 ? SamplerResource : SamplerNull);
    Connect(m.ReleaseForReset,kind==0 ? Drop2D : DropDimension);Connect(m.RestoreAfterReset,kind==0 ? Restore2D : kind==1 ? RestoreCube : RestoreVolume);
    Connect(m.Release,kind==0 ? SamplerRelease2D : SamplerReleaseDimension);return m;}
TextureBaseMethods MakeBase(){TextureBaseMethods m{};Connect(m.Delete,DeleteBase);Connect(m.Release,PureVoid);
    Connect(m.ResourceType,PureWord);Connect(m.PreLoad,PureVoid);Connect(m.SizeBytes,PureWord);return m;}
TextureSamplerMethods MakeSamplerBase(){TextureSamplerMethods m{};Connect(m.Delete,SamplerBaseDelete);Connect(m.Resource,PureResource);
    Connect(m.AsTexture2D,PureResource);Connect(m.AsCubeTexture,PureResource);Connect(m.VolumeInfo,PureResource);
    Connect(m.ReleaseForReset,PureSampler);Connect(m.RestoreAfterReset,PureRestore);Connect(m.Release,SamplerReleaseBase);return m;}
} // namespace
const CompleteTexture2DMethods& RecoveredTexture2DMethods(){static const auto m=Make2D();return m;}
const CompleteCubeTextureMethods& RecoveredCubeTextureMethods(){static const auto m=MakeCube();return m;}
const CompleteVolumeTextureMethods& RecoveredVolumeTextureMethods(){static const auto m=MakeVolume();return m;}
const TextureSamplerMethods& RecoveredTexture2DSamplerMethods(){static const auto m=MakeSampler(0);return m;}
const TextureSamplerMethods& RecoveredCubeSamplerMethods(){static const auto m=MakeSampler(1);return m;}
const TextureSamplerMethods& RecoveredVolumeSamplerMethods(){static const auto m=MakeSampler(2);return m;}
const TextureBaseMethods& RecoveredTextureBaseMethods(){static const auto m=MakeBase();return m;}
const TextureSamplerMethods& RecoveredSamplerBaseMethods(){static const auto m=MakeSamplerBase();return m;}
TextureDispatchRuntime* ActivateTextureDispatch(TextureDispatchRuntime* runtime) {
    auto* previous=active;active=runtime;
    if(runtime) {
        auto& r=*runtime;auto& objects=*r.objects;
        objects.texture2DMethods=&RecoveredTexture2DMethods();objects.texture2DSamplerMethods=&RecoveredTexture2DSamplerMethods();
        objects.deletedResourceMethods=&RecoveredTextureBaseMethods();objects.deletedSamplerMethods=&RecoveredSamplerBaseMethods();
        if(r.cube){r.cube->objects=&objects;r.cube->methods=&RecoveredCubeTextureMethods();r.cube->samplerMethods=&RecoveredCubeSamplerMethods();}
        if(r.volume){r.volume->objects=&objects;r.volume->methods=&RecoveredVolumeTextureMethods();r.volume->samplerMethods=&RecoveredVolumeSamplerMethods();}
        if(r.access){r.access->render=objects.shared->blocks->state->render;if(r.shaderStates)shaders::ConnectTextureShaderInvalidation(*r.access,*r.shaderStates);}
    }
    return previous;
}
} // namespace dagor_native::dx9
