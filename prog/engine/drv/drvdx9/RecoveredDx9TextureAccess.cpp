#include "../../include/native_dx9_texture_access.h"
#include <cstring>

namespace dagor_native::dx9 {
namespace {
Device9* Device(TextureAccessRuntime& runtime) {return runtime.render ? runtime.render->device : runtime.device;}
bool Error(TextureAccessDiagnostics sink,TextureAccessFailure kind,std::uint32_t detail=0) {
    if(sink.report)sink.report(sink.context,kind,detail);return false;
}
void DecodeDxtBlocks(std::uint32_t format,const void* source,void* destination,
    std::int32_t pitch,std::uint32_t width,std::uint32_t height) {
    auto* output=static_cast<std::uint8_t*>(destination);const auto* block=static_cast<const std::uint8_t*>(source);
    const bool dxt5=format==0x35545844;
    for(std::uint32_t y=0;y<height;y+=4)for(std::uint32_t x=0;x<width;x+=4) {
        const auto* colorData=block+(dxt5 ? 8 : 0);
        std::uint16_t endpoints[2];std::uint32_t indices;
        std::memcpy(endpoints,colorData,4);std::memcpy(&indices,colorData+4,4);
        std::uint8_t colors[4][4];
        for(unsigned i=0;i<2;++i) {
            colors[i][0]=static_cast<std::uint8_t>((endpoints[i]&31)<<3);
            colors[i][1]=static_cast<std::uint8_t>(((endpoints[i]>>5)&63)<<2);
            colors[i][2]=static_cast<std::uint8_t>(((endpoints[i]>>11)&31)<<3);
            colors[i][3]=255;
        }
        const bool fourColors=dxt5 || endpoints[0]>endpoints[1];
        for(unsigned channel=0;channel<3;++channel) {
            const unsigned a=colors[0][channel],b=colors[1][channel];
            colors[2][channel]=static_cast<std::uint8_t>(fourColors ? (a*2+b+1)/3 : (a+b)/2);
            // Native DXT1 transparent index3 retains interpolated RGB instead
            // of clearing it; its alpha is the only zero component.
            colors[3][channel]=static_cast<std::uint8_t>((a+b*2+1)/3);
        }
        colors[2][3]=255;colors[3][3]=fourColors ? 255 : 0;
        std::uint8_t alphas[8]{};std::uint64_t alphaIndices=0;
        if(dxt5) {
            alphas[0]=block[0];alphas[1]=block[1];std::memcpy(&alphaIndices,block+2,6);
            if(alphas[0]>alphas[1]) {
                for(unsigned i=2;i<8;++i)alphas[i]=static_cast<std::uint8_t>(((8-i)*alphas[0]+(i-1)*alphas[1]+3)/7);
            } else {
                for(unsigned i=2;i<6;++i)alphas[i]=static_cast<std::uint8_t>(((6-i)*alphas[0]+(i-1)*alphas[1]+2)/5);
                alphas[6]=0;alphas[7]=255;
            }
        }
        for(unsigned row=0;row<4;++row)for(unsigned column=0;column<4;++column) {
            const auto i=row*4+column;
            if(x+column>=width || y+row>=height)continue;
            auto* pixel=output+static_cast<std::ptrdiff_t>(y+row)*pitch+static_cast<std::ptrdiff_t>(x+column)*4;
            std::memcpy(pixel,colors[(indices>>(i*2))&3],4);
            if(dxt5)pixel[3]=alphas[(alphaIndices>>(i*3))&7];
        }
        block+=dxt5 ? 16 : 8; // native ignores the compressed source pitch
    }
}
bool ConvertReadback(std::uint32_t format,const LockedRectangle9& locked,void* destination,
    std::int32_t destinationPitch,std::int32_t width,std::int32_t height,TextureAccessDiagnostics diagnostics) {
    if(format<21 || format>25)return Error(diagnostics,TextureAccessFailure::UnsupportedReadbackFormat,format);
    const auto* source=static_cast<const std::uint8_t*>(locked.bits);auto* output=static_cast<std::uint8_t*>(destination);
    for (std::int32_t y = 0; y < height; ++y) {
        // A subrectangle can begin midway across a destination scanline.
        // Do not advance it past the end of the image after the last row.
        if (y != 0) { source += locked.pitch; output += destinationPitch; }
        if(format==21 || format==22) {std::memmove(output,source,static_cast<std::size_t>(width)*4);continue;}
        for(std::int32_t x=0;x<width;++x) {
            std::uint16_t pixel;std::memcpy(&pixel,source+static_cast<std::ptrdiff_t>(x)*2,2);
            const auto converted=format==23 ?
                ((pixel&0xf800u)<<8)|((pixel&0x07e0u)<<5)|((pixel&0x001fu)<<3)|0xff000000u :
                ((pixel&0x7c00u)<<9)|((pixel&0x03e0u)<<6)|((pixel&0x001fu)<<3)|((pixel&0x8000u)<<16);
            std::memcpy(output+static_cast<std::ptrdiff_t>(x)*4,&converted,4);
        }
    }
    return true;
}
}
bool ReadRenderTargetPixels(Texture2DRecord& t,void* destination,std::int32_t destinationPitch,
    std::int32_t x,std::int32_t y,std::int32_t width,std::int32_t height,
    std::uint32_t level,TextureAccessRuntime& r) {
    if((t.sampler.flags&15)!=6)return Error(r.diagnostics,TextureAccessFailure::NotRenderTarget);
    const Rectangle9 rectangle{x,y,static_cast<std::int32_t>(static_cast<std::uint32_t>(x)+width),
        static_cast<std::int32_t>(static_cast<std::uint32_t>(y)+height)};
    Surface9* surface;auto result=t.texture->methods->GetSurfaceLevel(t.texture,level,&surface);
    if(result!=0)return Error(r.diagnostics,TextureAccessFailure::GetSurfaceLevel,result);
    SurfaceDescription9 description;result=surface->methods->GetDescription(surface,&description);
    if(result!=0) {surface->methods->Release(surface);return Error(r.diagnostics,TextureAccessFailure::GetSurfaceDescription,result);}
    auto* device=Device(r);Surface9* staging;result=device->methods->CreateOffscreenPlainSurface(device,description.width,
        description.height,t.sampler.format,2,&staging,nullptr);
    if(result!=0) {surface->methods->Release(surface);return Error(r.diagnostics,TextureAccessFailure::CreateStagingSurface,result);}
    device=Device(r);result=device->methods->GetRenderTargetData(device,surface,staging);surface->methods->Release(surface);
    if(result!=0) {staging->methods->Release(staging);return Error(r.diagnostics,TextureAccessFailure::ReadRenderTarget,result);}
    LockedRectangle9 locked;result=staging->methods->LockRect(staging,&locked,&rectangle,0x10);
    if(result!=0) {staging->methods->Release(staging);return Error(r.diagnostics,TextureAccessFailure::LockRectangle,result);}
    const auto converted=ConvertReadback(t.sampler.format,locked,destination,destinationPitch,width,height,r.diagnostics);
    result=staging->methods->UnlockRect(staging);staging->methods->Release(staging);
    if(result!=0)return Error(r.diagnostics,TextureAccessFailure::UnlockRectangle,result);
    return converted;
}
bool LockTexturePixels(Texture2DRecord& t,void** output,std::int32_t* pitch,
    std::uint32_t level,TextureAccessRuntime& r) {
    if(!output)return Error(r.diagnostics,TextureAccessFailure::NullOutputPointer);
    if((t.sampler.flags&15)!=6) {
        LockedRectangle9 locked;const auto result=t.texture->methods->LockRect(t.texture,level,&locked,nullptr,0);
        if(result!=0)return Error(r.diagnostics,TextureAccessFailure::LockRectangle,result);
        t.lockState=static_cast<std::uint16_t>(level);*output=locked.bits;*pitch=locked.pitch;return true;
    }
    Surface9* source;auto result=t.texture->methods->GetSurfaceLevel(t.texture,level,&source);
    if(result!=0)return Error(r.diagnostics,TextureAccessFailure::GetSurfaceLevel,result);
    SurfaceDescription9 description;result=source->methods->GetDescription(source,&description);
    if(result!=0) {source->methods->Release(source);return Error(r.diagnostics,TextureAccessFailure::GetSurfaceDescription,result);}
    bool reuse=false;
    if(t.lockedSurface) {
        SurfaceDescription9 cached;
        reuse=t.lockedSurface->methods->GetDescription(t.lockedSurface,&cached)==0 &&
            cached.width==description.width && cached.height==description.height;
    }
    if(!reuse) {
        if(t.lockedSurface)t.lockedSurface->methods->Release(t.lockedSurface);
        // Native deliberately passes the member itself as the COM output. A
        // failed call can leave a nonnull output after the old object was freed.
        auto* device=Device(r);result=device->methods->CreateOffscreenPlainSurface(device,description.width,
            description.height,t.sampler.format,2,&t.lockedSurface,nullptr);
        if(result!=0) {source->methods->Release(source);return Error(r.diagnostics,TextureAccessFailure::CreateStagingSurface,result);}
    }
    auto* device=Device(r);result=device->methods->GetRenderTargetData(device,source,t.lockedSurface);source->methods->Release(source);
    if(result!=0) {
        t.lockedSurface->methods->Release(t.lockedSurface);t.lockedSurface=nullptr;
        return Error(r.diagnostics,TextureAccessFailure::ReadRenderTarget,result);
    }
    LockedRectangle9 locked;result=t.lockedSurface->methods->LockRect(t.lockedSurface,&locked,nullptr,0x10);
    if(result!=0) {
        t.lockedSurface->methods->Release(t.lockedSurface);t.lockedSurface=nullptr;
        return Error(r.diagnostics,TextureAccessFailure::LockRectangle,result);
    }
    *output=locked.bits;*pitch=locked.pitch;return true;
}
bool UnlockTexturePixels(Texture2DRecord& t,TextureAccessDiagnostics diagnostics) {
    Result result;
    if((t.sampler.flags&15)==6) {
        if(!t.lockedSurface)return Error(diagnostics,TextureAccessFailure::NoLockedSurface);
        result=t.lockedSurface->methods->UnlockRect(t.lockedSurface);
    } else result=t.texture->methods->UnlockRect(t.texture,t.lockState);
    return result==0 || Error(diagnostics,TextureAccessFailure::UnlockRectangle,result);
}
bool UnlockTexturePixelsVirtual(TextureResourceRecord& t) {
    return static_cast<const Texture2DAccessMethods*>(t.methods)->Unlock(&t)==1;
}
bool LockWritableTextureRgba(Texture2DRecord& t,void** output,std::int32_t* pitch,
    std::uint32_t level,std::int32_t reserved,std::uint32_t lockFlags,TextureAccessRuntime& r) {
    if(!output)return Error(r.diagnostics,TextureAccessFailure::NullWritableOutput);
    if((t.sampler.flags&15)==6)return Error(r.diagnostics,TextureAccessFailure::WritableRenderTarget);
    *output=nullptr;*pitch=0;
    if(reserved)Error(r.diagnostics,TextureAccessFailure::ReservedLockArgument);
    // 007EE5DB compares (flags & FF000000) against 6, an impossible match.
    if(t.sampler.format==0x31545844 || t.sampler.format==0x35545844) {
        auto* source=reinterpret_cast<Texture9*>(t.sampler.resource);
        SurfaceDescription9 description;
        if(source->methods->GetLevelDescription(source,0,&description)<0)return false;
        LockedRectangle9 encoded;
        if(source->methods->LockRect(source,0,&encoded,nullptr,0x10)<0)return false;
        Texture9* decoded;
        auto* device=Device(r);if(device->methods->CreateTexture(device,description.width,description.height,0,0x400,21,1,&decoded,nullptr)<0)return false;
        LockedRectangle9 pixels;
        if(decoded->methods->LockRect(decoded,0,&pixels,nullptr,0)<0)return false;
        DecodeDxtBlocks(t.sampler.format,encoded.bits,pixels.bits,pixels.pitch,description.width,description.height);
        source->methods->UnlockRect(source,0);decoded->methods->UnlockRect(decoded,0);
        auto* old=reinterpret_cast<Texture9*>(t.sampler.resource);old->methods->Release(old);
        t.sampler.resource=reinterpret_cast<BaseTexture9*>(decoded);t.texture=decoded;t.sampler.format=21;
        r.invalidateTextureStateBlocks(r.invalidationContext);
        // Native does not set flags4000/mipCount here. The following ARGB path
        // can consequently replace the just-created texture a second time.
    }
    if(t.sampler.format!=21)return false;
    if(!(t.sampler.flags&0x4000) && t.sampler.mipCount>1) {
        auto* source=reinterpret_cast<Texture9*>(t.sampler.resource);
        SurfaceDescription9 description;
        if(source->methods->GetLevelDescription(source,0,&description)<0)return false;
        Texture9* replacement;
        auto* device=Device(r);if(device->methods->CreateTexture(device,description.width,description.height,0,0x400,21,1,&replacement,nullptr)<0)return false;
        LockedRectangle9 original,pixels;
        if(source->methods->LockRect(source,0,&original,nullptr,0x10)<0)return false;
        if(replacement->methods->LockRect(replacement,0,&pixels,nullptr,0)<0)return false;
        // 007EE6A6 copies source pitch*height as one block; the destination
        // pitch is deliberately ignored, including its row-padding differences.
        std::memmove(pixels.bits,original.bits,static_cast<std::uint32_t>(original.pitch)*description.height);
        source->methods->UnlockRect(source,0);replacement->methods->UnlockRect(replacement,0);
        auto* old=reinterpret_cast<Texture9*>(t.sampler.resource);old->methods->Release(old);
        t.sampler.resource=reinterpret_cast<BaseTexture9*>(replacement);t.texture=replacement;
        t.sampler.flags|=0x4000;t.sampler.mipCount=1;
        r.invalidateTextureStateBlocks(r.invalidationContext);
    }
    LockedRectangle9 locked;const auto result=t.texture->methods->LockRect(t.texture,level,&locked,nullptr,lockFlags);
    if(result!=0)return Error(r.diagnostics,TextureAccessFailure::LockRectangle,result);
    t.lockState=static_cast<std::uint16_t>(level);*output=locked.bits;*pitch=locked.pitch;return true;
}
} // namespace dagor_native::dx9
