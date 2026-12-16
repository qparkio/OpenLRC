#include "../../include/native_dx9_texture_cube_pixels.h"
#include <cstring>
namespace dagor_native::dx9 {
namespace {
CubeTexture9* Texture(CubeTextureRecord& t) {return reinterpret_cast<CubeTexture9*>(t.texture);}
bool Error(TexturePixelDiagnostics d,TexturePixelFailure k,std::uint32_t value=0) {if(d.report)d.report(d.context,k,value);return false;}
bool Error(TextureChannelDiagnostics d,TextureChannelFailure k,std::uint32_t value=0) {if(d.report)d.report(d.context,k,value);return false;}
void ReduceLuminance(const void* source,std::int32_t pitch,void*& scratch,std::int32_t& width,std::int32_t& height,const BufferAllocator& a) {
    auto w=width>>1,h=height>>1;if(!w)w=1;if(!h)h=1;
    if(w==width && h==height)return;
    if(!scratch)scratch=a.allocate(a.context,static_cast<std::uint32_t>(w)*static_cast<std::uint32_t>(h));
    if(!scratch)return;
    const bool horizontal=w!=width,vertical=h!=height;const unsigned shift=static_cast<unsigned>(horizontal)+static_cast<unsigned>(vertical);
    const auto* input=static_cast<const std::uint8_t*>(source);auto* output=static_cast<std::uint8_t*>(scratch);
    for(std::int32_t y=0;y<h;++y)for(std::int32_t x=0;x<w;++x) {
        const auto* p=input+static_cast<std::ptrdiff_t>(y)*(vertical ? 2 : 1)*pitch+static_cast<std::ptrdiff_t>(x)*(horizontal ? 2 : 1);
        unsigned value=p[0];if(horizontal)value+=p[1];if(vertical) {value+=p[pitch];if(horizontal)value+=p[pitch+1];}
        *output++=static_cast<std::uint8_t>(value>>shift);
    }
    width=w;height=h;
}
bool UploadChannelLevel(CubeTextureRecord& t,const void* source,std::int32_t pitch,std::uint32_t face,std::uint32_t level,
    std::int32_t width,std::int32_t height,bool pair,TextureChannelDiagnostics d) {
    auto* texture=Texture(t);LockedRectangle9 locked;const auto result=texture->methods->LockRect(texture,face,level,&locked,nullptr,0);
    if(result!=0)return Error(d,TextureChannelFailure::LockRectangle,result);
    const auto converted=pair ? ConvertTextureLuminanceAlpha(t.sampler.format,source,pitch,locked.bits,locked.pitch,width,height,d) :
        ConvertTextureLuminance(t.sampler.format,source,pitch,locked.bits,locked.pitch,width,height,d);
    texture=Texture(t);texture->methods->UnlockRect(texture,face,level);return converted;
}
bool UploadChannels(CubeTextureRecord& t,const void* source,std::int32_t pitch,std::uint32_t face,std::int32_t level,std::uint32_t flags,bool pair,TextureChannelRuntime& r) {
    auto* texture=Texture(t);SurfaceDescription9 description;const auto result=texture->methods->GetLevelDescription(texture,level,&description);
    if(result!=0)return Error(r.diagnostics,TextureChannelFailure::GetLevelDescription,result);
    auto width=static_cast<std::int32_t>(description.width),height=static_cast<std::int32_t>(description.height);
    if(!UploadChannelLevel(t,source,pitch,face,level,width,height,pair,r.diagnostics))return false;
    if(!(flags&1))return true;
    texture=Texture(t);const auto levels=static_cast<std::int32_t>(texture->methods->GetLevelCount(texture));
    if(level+1>=levels)return true;
    const auto channels=pair ? 2 : 1;const bool signedValues=pair && IsSignedTextureVectorFormat(t.sampler.format);void* scratch=nullptr;
    for(auto mip=level+1;mip<levels;++mip) {
        const auto* input=mip==level+1 ? source : scratch;const auto stride=mip==level+1 ? pitch : width*channels;
        if(!pair)ReduceLuminance(input,stride,scratch,width,height,r.temporaryAllocator);
        else if(signedValues)ReduceSignedTexturePairMip(input,stride,scratch,width,height,r.temporaryAllocator);
        else ReduceUnsignedTexturePairMip(input,stride,scratch,width,height,r.temporaryAllocator);
        if(!scratch)return Error(r.diagnostics,TextureChannelFailure::TemporaryAllocation);
        if(!UploadChannelLevel(t,scratch,width*channels,face,mip,width,height,pair,r.diagnostics))return false;
    }
    r.temporaryAllocator.release(r.temporaryAllocator.context,scratch);return true;
}
}
bool UploadCubeTextureLevel(CubeTextureRecord& t,const void* source,std::int32_t pitch,std::uint32_t face,std::uint32_t level,
    std::int32_t width,std::int32_t height,TexturePixelDiagnostics d) {
    auto* texture=Texture(t);LockedRectangle9 locked;const auto result=texture->methods->LockRect(texture,face,level,&locked,nullptr,0);
    if(result!=0)return Error(d,TexturePixelFailure::LockRectangle,result);
    const auto converted=ConvertTexturePixels(t.sampler.format,source,pitch,locked.bits,locked.pitch,width,height,0,d);
    texture=Texture(t);texture->methods->UnlockRect(texture,face,level);return converted;
}
bool UploadCubeLuminanceLevel(CubeTextureRecord& t,const void* source,std::int32_t pitch,std::uint32_t face,std::uint32_t level,
    std::int32_t width,std::int32_t height,TextureChannelDiagnostics d) {return UploadChannelLevel(t,source,pitch,face,level,width,height,false,d);}
bool UploadCubePairLevel(CubeTextureRecord& t,const void* source,std::int32_t pitch,std::uint32_t face,std::uint32_t level,
    std::int32_t width,std::int32_t height,TextureChannelDiagnostics d) {return UploadChannelLevel(t,source,pitch,face,level,width,height,true,d);}
bool UploadCubeTexturePixels(CubeTextureRecord& t,const void* source,std::int32_t pitch,std::uint32_t face,std::int32_t level,std::uint32_t flags,TexturePixelRuntime& r) {
    auto* texture=Texture(t);SurfaceDescription9 description;const auto result=texture->methods->GetLevelDescription(texture,level,&description);
    if(result!=0)return Error(r.diagnostics,TexturePixelFailure::GetLevelDescription,result);
    auto width=static_cast<std::int32_t>(description.width),height=static_cast<std::int32_t>(description.height);
    if(!UploadCubeTextureLevel(t,source,pitch,face,level,width,height,r.diagnostics))return false;
    if(!(flags&1))return true;
    texture=Texture(t);const auto levels=static_cast<std::int32_t>(texture->methods->GetLevelCount(texture));
    if(level+1>=levels)return true;
    void* scratch=nullptr;ReduceTextureMip(source,pitch,scratch,width,height,r.temporaryAllocator);
    if(!scratch)return Error(r.diagnostics,TexturePixelFailure::TemporaryAllocation);
    for(auto mip=level+1;mip<levels;++mip) {
        if(mip!=level+1)ReduceTextureMip(scratch,width*4,scratch,width,height,r.temporaryAllocator);
        if(!UploadCubeTextureLevel(t,scratch,width*4,face,mip,width,height,r.diagnostics))return false;
    }
    r.temporaryAllocator.release(r.temporaryAllocator.context,scratch);return true;
}
bool UploadCubeTextureLuminance(CubeTextureRecord& t,const void* source,std::int32_t pitch,std::uint32_t face,std::int32_t level,std::uint32_t flags,TextureChannelRuntime& r) {return UploadChannels(t,source,pitch,face,level,flags,false,r);}
bool UploadCubeTexturePair(CubeTextureRecord& t,const void* source,std::int32_t pitch,std::uint32_t face,std::int32_t level,std::uint32_t flags,TextureChannelRuntime& r) {return UploadChannels(t,source,pitch,face,level,flags,true,r);}
bool UploadCubeTextureRaw(CubeTextureRecord& t,const void* source,std::int32_t pitch,std::uint32_t face,std::uint32_t level,std::uint32_t flags,TextureChannelDiagnostics d) {
    auto* texture=Texture(t);SurfaceDescription9 description;auto result=texture->methods->GetLevelDescription(texture,level,&description);
    if(result!=0)return Error(d,TextureChannelFailure::GetLevelDescription,result);
    texture=Texture(t);LockedRectangle9 locked;result=texture->methods->LockRect(texture,face,level,&locked,nullptr,0);
    if(result!=0)return Error(d,TextureChannelFailure::LockRectangle,result);
    const auto* input=static_cast<const std::uint8_t*>(source);auto* output=static_cast<std::uint8_t*>(locked.bits);
    for(std::uint32_t y=0;y<description.height;++y,input+=pitch,output+=locked.pitch)std::memmove(output,input,description.width);
    texture=Texture(t);texture->methods->UnlockRect(texture,face,level);
    return !(flags&1) || Error(d,TextureChannelFailure::RawMipGeneration);
}
} // namespace dagor_native::dx9
