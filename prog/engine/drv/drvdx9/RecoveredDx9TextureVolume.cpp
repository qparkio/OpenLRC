#include "../../include/native_dx9_texture_volume.h"
#include "RecoveredDx9TextureInternal.h"
#include <algorithm>
#include <cstring>

namespace dagor_native::dx9 {
namespace {
VolumeTexture9* Texture(VolumeTextureRecord& t) {return reinterpret_cast<VolumeTexture9*>(t.texture);}
bool Error(VolumeTextureDiagnostics d,VolumeTextureFailure kind,Result result=0) {if(d.report)d.report(d.context,kind,result);return false;}
bool Error(TexturePixelDiagnostics d,TexturePixelFailure kind,std::uint32_t value=0) {if(d.report)d.report(d.context,kind,value);return false;}
VolumeTextureRecord* Delete(VolumeTextureRecord& t) {t.methods->Delete(reinterpret_cast<TextureResourceRecord*>(&t),1);return nullptr;}
bool UploadLevel(VolumeTextureRecord& t,const void* source,std::int32_t rowPitch,std::int32_t slicePitch,
    std::uint32_t level,std::int32_t width,std::int32_t height,std::int32_t depth,TexturePixelDiagnostics d) {
    auto* texture=Texture(t);LockedBox9 locked;const auto result=texture->methods->LockBox(texture,level,&locked,nullptr,0);
    if(result!=0)return Error(d,TexturePixelFailure::LockRectangle,result);
    auto* input=static_cast<const std::uint8_t*>(source);auto* output=static_cast<std::uint8_t*>(locked.bits);bool converted=true;
    for(std::int32_t z=0;z<depth;++z,input+=slicePitch,output+=locked.slicePitch) {
        if(!ConvertTexturePixels(t.sampler.format,input,rowPitch,output,locked.rowPitch,width,height,0,d)) {converted=false;break;}
    }
    texture=Texture(t);texture->methods->UnlockBox(texture,level);return converted;
}
}
VolumeTextureRecord* CreateVolumeTexture(VolumeTextureFactoryRuntime& runtime,const TextureFormatTables& formats,
    void* owner,std::int32_t width,std::int32_t height,std::int32_t depth,std::uint32_t flags,std::int32_t levels) {
    auto& r=*runtime.objects;const auto d=runtime.diagnostics;
    auto* t=static_cast<VolumeTextureRecord*>(r.objectAllocator.allocate(r.objectAllocator.context,sizeof(VolumeTextureRecord)));
    if(!t) {Error(d,VolumeTextureFailure::ObjectAllocation);return nullptr;}
    t->methods=runtime.methods;t->sampler.methods=runtime.samplerMethods;auto& s=t->sampler;
    // Native constructor stores kind1 even though the volume Type() returns2.
    // Padding, dimensions and mipCount remain uninitialized until COM succeeds.
    s.textureKind=1;s.flags=flags;s.resource=nullptr;s.registryIndex=-1;s.format=0;s.borderColor=0;
    s.filterMode=s.mipFilterMode=0;std::memcpy(&s.mipLodBias,&r.defaultMipLodBiasBits,4);s.maxMipLevel=0;
    s.maxAnisotropy=1;s.addressU=s.addressV=t->addressW=1;t->owner=owner;t->texture=nullptr;
    const bool target=(flags&15)==6;
    if(target&&r.clampRenderTargets) {width=std::min(width,runtime.renderTargetLimitWidth);height=std::min(height,runtime.renderTargetLimitHeight);}
    FitTextureDimensions3D(*r.shared,width,height,depth);
    if(target&&r.clampRenderTargets) {
        while(width>runtime.renderTargetLimitWidth)width>>=1;
        while(height>runtime.renderTargetLimitHeight)height>>=1;
    }
    s.format=VolumeTextureFormat(flags,formats);
    if(!s.format) {Error(d,VolumeTextureFailure::UnsupportedFormat);return Delete(*t);}
    auto* device=r.shared->blocks->state->render->device;
    const auto result=device->methods->CreateVolumeTexture(device,width,height,depth,levels,target ? 1 : 0,s.format,target ? 0 : 1,
        reinterpret_cast<VolumeTexture9**>(&t->texture),nullptr);
    if(result!=0) {Error(d,VolumeTextureFailure::CreateTexture,result);return Delete(*t);}
    s.resource=reinterpret_cast<BaseTexture9*>(t->texture);auto* texture=Texture(*t);
    s.mipCount=static_cast<std::uint16_t>(texture->methods->GetLevelCount(texture));
    t->width=width;t->height=height;t->depth=depth;
    const auto index=texture_detail::RegisterTexture(r,&s);
    if(index<0) {Error(d,VolumeTextureFailure::RegistryAllocation);return Delete(*t);}
    s.registryIndex=index;return t;
}
void ReduceVolumeTextureMip(const void* source,std::int32_t rowPitch,std::int32_t slicePitch,void*& scratch,
    std::int32_t& width,std::int32_t& height,std::int32_t& depth,const BufferAllocator& allocator) {
    auto w=width>>1,h=height>>1,d=depth>>1;if(!w)w=1;if(!h)h=1;if(!d)d=1;
    if(w==width&&h==height&&d==depth)return;
    if(!scratch)scratch=allocator.allocate(allocator.context,static_cast<std::uint32_t>(w)*4*static_cast<std::uint32_t>(h)*static_cast<std::uint32_t>(d));
    if(!scratch)return;
    const bool slices=d!=depth,horizontal=w!=width;
    const bool vertical=slices&&!horizontal ? true : h!=height;
    const auto xStep=!slices&&!horizontal ? 4 : 8;
    const auto rowStep=(!slices&&!vertical ? 1 : 2)*static_cast<std::ptrdiff_t>(rowPitch);
    const auto* input=static_cast<const std::uint8_t*>(source);auto* output=static_cast<std::uint8_t*>(scratch);
    for(std::int32_t z=0;z<(slices ? d : 1);++z)for(std::int32_t y=0;y<h;++y)for(std::int32_t x=0;x<w;++x) {
        const auto* p=input+static_cast<std::ptrdiff_t>(z)*2*slicePitch+y*rowStep+static_cast<std::ptrdiff_t>(x)*xStep;
        for(std::ptrdiff_t channel=0;channel<4;++channel) {
            unsigned sum=p[channel];if(horizontal)sum+=p[channel+4];
            if(vertical) {sum+=p[rowPitch+channel];if(horizontal)sum+=p[rowPitch+channel+4];}
            if(slices) {
                sum+=p[slicePitch+channel];if(horizontal)sum+=p[slicePitch+channel+4];
                if(vertical) {sum+=p[slicePitch+rowPitch+channel];if(horizontal)sum+=p[slicePitch+rowPitch+channel+4];}
            }
            *output++=static_cast<std::uint8_t>(sum>>(static_cast<unsigned>(horizontal)+static_cast<unsigned>(vertical)+static_cast<unsigned>(slices)));
        }
    }
    width=w;height=h;depth=d;
}
bool UploadVolumeTexturePixels(VolumeTextureRecord& t,const void* source,std::int32_t rowPitch,std::int32_t slicePitch,
    std::int32_t level,std::uint32_t flags,TexturePixelRuntime& r) {
    auto* texture=Texture(t);VolumeDescription9 description;const auto result=texture->methods->GetLevelDescription(texture,level,&description);
    if(result!=0)return Error(r.diagnostics,TexturePixelFailure::GetLevelDescription,result);
    auto width=static_cast<std::int32_t>(description.width),height=static_cast<std::int32_t>(description.height),depth=static_cast<std::int32_t>(description.depth);
    if(!UploadLevel(t,source,rowPitch,slicePitch,level,width,height,depth,r.diagnostics))return false;
    if(!(flags&1))return true;
    texture=Texture(t);const auto count=static_cast<std::int32_t>(texture->methods->GetLevelCount(texture));
    if(level+1>=count)return true;
    void* scratch=nullptr;ReduceVolumeTextureMip(source,rowPitch,slicePitch,scratch,width,height,depth,r.temporaryAllocator);
    if(!scratch)return Error(r.diagnostics,TexturePixelFailure::TemporaryAllocation);
    for(auto mip=level+1;mip<count;++mip) {
        if(mip!=level+1)ReduceVolumeTextureMip(scratch,width*4,width*4*height,scratch,width,height,depth,r.temporaryAllocator);
        if(!UploadLevel(t,scratch,width*4,width*4*height,mip,width,height,depth,r.diagnostics))return false;
    }
    r.temporaryAllocator.release(r.temporaryAllocator.context,scratch);return true;
}
} // namespace dagor_native::dx9
