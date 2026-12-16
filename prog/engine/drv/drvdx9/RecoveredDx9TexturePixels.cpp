#include "../../include/native_dx9_texture_pixels.h"
#include "RecoveredDx9TextureInternal.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>

namespace dagor_native::dx9 {
namespace {
bool Error(TexturePixelDiagnostics sink,TexturePixelFailure kind,std::uint32_t detail=0) {
    if(sink.report)sink.report(sink.context,kind,detail);return false;
}
void AxisWeights(std::int32_t first,std::int32_t last,std::int32_t& firstWeight,
    std::int32_t& fullCount,std::int32_t& lastWeight) {
    if((first>>8)==(last>>8)) {firstWeight=fullCount=0;lastWeight=last-first;}
    else {firstWeight=256-(first&255);fullCount=(last>>8)-(first>>8)-1;lastWeight=last&255;}
}
std::int32_t FixedCoordinate(std::int32_t coordinate,std::int32_t sourceSize,std::int32_t destinationSize) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(coordinate)*
        (static_cast<std::uint32_t>(sourceSize)<<8))/destinationSize;
}
}
std::uint32_t TextureUploadBitsPerPixel(std::uint32_t format) {
    switch(format) {
    case 27:case 50:case 52:return 8;
    case 23:case 24:case 25:case 26:case 29:case 30:case 51:case 60:case 61:return 16;
    case 20:return 24;
    case 21:case 22:case 62:case 63:case 64:return 32;
    default:return 0;
    }
}
bool ConvertTexturePixels(std::uint32_t format,const void* source,std::int32_t sourcePitch,
    void* destination,std::int32_t destinationPitch,std::int32_t width,std::int32_t height,
    std::int32_t startX,TexturePixelDiagnostics diagnostics) {
    const auto bits=TextureUploadBitsPerPixel(format);
    // The converter has a smaller accepted-format switch than the size helper.
    if(!bits || format>52)return Error(diagnostics,TexturePixelFailure::UnsupportedFormat,format);
    const auto bytes=bits/8;
    auto* input=static_cast<const std::uint8_t*>(source)+static_cast<std::ptrdiff_t>(startX)*4;
    auto* output=static_cast<std::uint8_t*>(destination)+static_cast<std::ptrdiff_t>(startX)*bytes;
    for(std::int32_t y=0;y<height;++y,input+=sourcePitch,output+=destinationPitch) {
        if(format==21 || format==22) {std::memmove(output,input,static_cast<std::size_t>(width)*4);continue;}
        for(std::int32_t x=0;x<width;++x) {
            if(format==20) {
                // The native RGB24 path interleaves byte loads and stores.
                // Reading a whole source pixel first changes overlapping copies.
                for(unsigned c=0;c<3;++c)output[static_cast<std::ptrdiff_t>(x)*3+c]=input[static_cast<std::ptrdiff_t>(x)*4+c];
                continue;
            }
            if(format==51) {
                const auto* pixel=input+static_cast<std::ptrdiff_t>(x)*4;auto* target=output+static_cast<std::ptrdiff_t>(x)*2;
                target[0]=static_cast<std::uint8_t>((static_cast<unsigned>(pixel[0])+pixel[1]+pixel[2])/3);
                target[1]=pixel[3];continue; // alpha is read after the luminance store
            }
            std::uint32_t p;std::memcpy(&p,input+static_cast<std::ptrdiff_t>(x)*4,4);
            std::uint32_t converted=0;
            switch(format) {
            case 23:converted=((p>>8)&0xf800)|((p>>5)&0x07e0)|((p>>3)&0x1f);break;
            case 24:case 25:converted=((p>>16)&0x8000)|((p>>9)&0x7c00)|((p>>6)&0x03e0)|((p>>3)&0x1f);break;
            case 26:case 30:converted=((p>>16)&0xf000)|((p>>12)&0x0f00)|((p>>8)&0x00f0)|((p>>4)&0xf);break;
            case 27:converted=((p>>16)&0xe0)|((p>>11)&0x1c)|((p>>6)&3);break;
            case 29:converted=((p>>16)&0xffe0)|((p>>11)&0x1c)|((p>>6)&3);break;
            case 50:converted=((p&255)+((p>>8)&255)+((p>>16)&255))/3;break;
            case 52:converted=((p&255)+((p>>8)&255)+((p>>16)&255))/48|((p>>24)&0xf0);break;
            }
            std::memcpy(output+static_cast<std::ptrdiff_t>(x)*bytes,&converted,bytes);
        }
    }
    return true;
}
void ReduceTextureMip(const void* source,std::int32_t sourcePitch,void*& scratch,
    std::int32_t& width,std::int32_t& height,const BufferAllocator& allocator) {
    auto reducedWidth=width>>1,reducedHeight=height>>1;
    if(!reducedWidth)reducedWidth=1;if(!reducedHeight)reducedHeight=1;
    if(reducedWidth==width && reducedHeight==height)return;
    if(!scratch)scratch=allocator.allocate(allocator.context,static_cast<std::uint32_t>(reducedWidth)*
        static_cast<std::uint32_t>(reducedHeight)*4);
    if(!scratch)return;
    const bool horizontal=reducedWidth!=width,vertical=reducedHeight!=height;
    const auto* input=static_cast<const std::uint8_t*>(source);auto* output=static_cast<std::uint8_t*>(scratch);
    for(std::int32_t y=0;y<reducedHeight;++y) {
        const auto* row=input+static_cast<std::ptrdiff_t>(y)*(vertical ? 2 : 1)*sourcePitch;
        for(std::int32_t x=0;x<reducedWidth;++x) {
            const auto* p=row+static_cast<std::ptrdiff_t>(x)*(horizontal ? 8 : 4);
            for(unsigned channel=0;channel<4;++channel) {
                unsigned sum=p[channel];if(horizontal)sum+=p[channel+4];
                if(vertical) {sum+=p[static_cast<std::ptrdiff_t>(sourcePitch)+channel];if(horizontal)sum+=p[static_cast<std::ptrdiff_t>(sourcePitch)+channel+4];}
                *output++=static_cast<std::uint8_t>(sum>>(static_cast<unsigned>(horizontal)+static_cast<unsigned>(vertical)));
            }
        }
    }
    width=reducedWidth;height=reducedHeight;
}
void ResampleImage32(const void* source,std::int32_t sourceWidth,std::int32_t sourceHeight,
    void* destination,std::int32_t width,std::int32_t height,ImageResampleState& s,TexturePixelDiagnostics diagnostics) {
    auto* output=static_cast<std::uint8_t*>(destination);const auto* input=static_cast<const std::uint8_t*>(source);
    for(std::int32_t y=0;y<height;++y) {
        s.top=FixedCoordinate(y,sourceHeight,height);s.bottom=FixedCoordinate(y+1,sourceHeight,height);
        AxisWeights(s.top,s.bottom,s.firstRowWeight,s.fullRows,s.lastRowWeight);
        for(std::int32_t x=0;x<width;++x) {
            s.left=FixedCoordinate(x,sourceWidth,width);s.right=FixedCoordinate(x+1,sourceWidth,width);
            AxisWeights(s.left,s.right,s.firstColumnWeight,s.fullColumns,s.lastColumnWeight);
            std::uint32_t sums[4]{};
            const auto accumulateRow=[&](std::int32_t row,std::uint32_t rowWeight) {
                const auto accumulatePixel=[&](std::int32_t column,std::uint32_t columnWeight) {
                    const auto* pixel=input+(static_cast<std::ptrdiff_t>(row)*sourceWidth+column)*4;
                    const auto weight=rowWeight*columnWeight;
                    for(unsigned channel=0;channel<4;++channel)sums[channel]+=pixel[channel]*weight;
                };
                if(s.firstColumnWeight)accumulatePixel(s.left>>8,s.firstColumnWeight);
                for(std::int32_t i=0;i<s.fullColumns;++i)accumulatePixel((s.left>>8)+1+i,256);
                if(s.lastColumnWeight)accumulatePixel(s.right>>8,s.lastColumnWeight);
            };
            if(s.firstRowWeight)accumulateRow(s.top>>8,s.firstRowWeight);
            for(std::int32_t i=0;i<s.fullRows;++i)accumulateRow((s.top>>8)+1+i,256);
            if(s.lastRowWeight)accumulateRow(s.bottom>>8,s.lastRowWeight);
            s.blue=sums[0];s.green=sums[1];s.red=sums[2];s.alpha=sums[3];
            const auto area=static_cast<std::uint32_t>(s.right-s.left)*static_cast<std::uint32_t>(s.bottom-s.top);
            if(!area) {Error(diagnostics,TexturePixelFailure::ZeroResampleArea);std::abort();}
            for(unsigned channel=0;channel<4;++channel)*output++=static_cast<std::uint8_t>(sums[channel]/area);
        }
    }
}
bool ResizeImage32(Image32Header*& image,std::int32_t width,std::int32_t height,
    const BufferAllocator& allocator,ImageResampleState& state,TexturePixelDiagnostics diagnostics) {
    if(image->width==width && image->height==height)return true;
    auto* resized=static_cast<Image32Header*>(allocator.allocate(allocator.context,
        static_cast<std::uint32_t>(width)*static_cast<std::uint32_t>(height)*4+4));
    if(!resized)return false;
    resized->width=static_cast<std::int16_t>(width);resized->height=static_cast<std::int16_t>(height);
    ResampleImage32(image+1,image->width,image->height,resized+1,width,height,state,diagnostics);
    image=resized;return true;
}
bool UploadTextureLevel(Texture2DRecord& t,const void* source,std::int32_t sourcePitch,
    std::uint32_t level,std::int32_t width,std::int32_t height,TexturePixelDiagnostics diagnostics) {
    LockedRectangle9 locked;const auto result=t.texture->methods->LockRect(t.texture,level,&locked,nullptr,0);
    if(result!=0)return Error(diagnostics,TexturePixelFailure::LockRectangle,static_cast<std::uint32_t>(result));
    const auto converted=ConvertTexturePixels(t.sampler.format,source,sourcePitch,locked.bits,locked.pitch,width,height,0,diagnostics);
    t.texture->methods->UnlockRect(t.texture,level);return converted;
}
bool UpdateTextureRegion(Texture2DRecord& t,const void* source,std::int32_t sourcePitch,
    std::int32_t x,std::int32_t y,std::int32_t width,std::int32_t height,
    std::uint32_t level,TexturePixelDiagnostics diagnostics) {
    LockedRectangle9 locked;const auto result=t.texture->methods->LockRect(t.texture,level,&locked,nullptr,0);
    if(result!=0)return Error(diagnostics,TexturePixelFailure::LockRectangle,static_cast<std::uint32_t>(result));
    const auto* input=static_cast<const std::uint8_t*>(source)+static_cast<std::ptrdiff_t>(y)*sourcePitch;
    auto* output=static_cast<std::uint8_t*>(locked.bits)+static_cast<std::ptrdiff_t>(y)*locked.pitch;
    const auto converted=ConvertTexturePixels(t.sampler.format,input,sourcePitch,output,locked.pitch,width,height,x,diagnostics);
    t.texture->methods->UnlockRect(t.texture,level);return converted;
}
bool UploadTexturePixels(Texture2DRecord& t,const void* source,std::int32_t sourcePitch,
    std::int32_t level,std::uint32_t flags,TexturePixelRuntime& r) {
    SurfaceDescription9 description;const auto result=t.texture->methods->GetLevelDescription(t.texture,level,&description);
    if(result!=0)return Error(r.diagnostics,TexturePixelFailure::GetLevelDescription,static_cast<std::uint32_t>(result));
    auto width=static_cast<std::int32_t>(description.width),height=static_cast<std::int32_t>(description.height);
    if(!UploadTextureLevel(t,source,sourcePitch,level,width,height,r.diagnostics))return false;
    if(!(flags&1))return true;
    const auto levels=static_cast<std::int32_t>(t.texture->methods->GetLevelCount(t.texture));
    if(level+1>=levels)return true;
    void* scratch=nullptr;ReduceTextureMip(source,sourcePitch,scratch,width,height,r.temporaryAllocator);
    if(!scratch)return Error(r.diagnostics,TexturePixelFailure::TemporaryAllocation);
    for(auto mip=level+1;mip<levels;++mip) {
        if(mip!=level+1)ReduceTextureMip(scratch,width*4,scratch,width,height,r.temporaryAllocator);
        if(!UploadTextureLevel(t,scratch,width*4,mip,width,height,r.diagnostics))return false;
    }
    r.temporaryAllocator.release(r.temporaryAllocator.context,scratch);return true;
}
Texture2DRecord* CreateTextureImage(TextureObjectRuntime& r,TexturePixelRuntime& pixels,
    const TextureFormatTables& formats,void* owner,Image32Header* image,std::int32_t width,
    std::int32_t height,std::uint32_t flags,std::int32_t levels) {
    const auto report=[&](TextureObjectFailure kind,Result result=0) {
        if(r.diagnostics.report)r.diagnostics.report(r.diagnostics.context,kind,result);
    };
    auto* t=static_cast<Texture2DRecord*>(r.objectAllocator.allocate(r.objectAllocator.context,sizeof(Texture2DRecord)));
    if(!t) {report(TextureObjectFailure::TextureOutOfMemory);return nullptr;}
    texture_detail::InitializeTexture2D(*t,r,owner,flags);
    const auto failed=[&]() -> Texture2DRecord* {
        // Scalar deletion deliberately differs from Release: the original can
        // leave COM resources, an inserted registry entry and resized data alive.
        t->methods->Delete(t,1);return nullptr;
    };
    if(image) {if(!width)width=image->width;if(!height)height=image->height;}
    else if(!width || !height) {report(TextureObjectFailure::InvalidImageDimensions);return failed();}
    const bool renderTarget=(flags&15)==6;
    // 007F1C72/7F1D0B use OR, whereas the DDS entry 007E8498 uses AND.
    const bool clamp=renderTarget && ((flags&0x1000) || r.clampRenderTargets);
    if(clamp) {width=std::min(width,r.backbufferWidth);height=std::min(height,r.backbufferHeight);}
    if(flags&0x2000) {
        if(!(r.shared->blocks->state->caps7564&0x40)) {report(TextureObjectFailure::NonPowerOfTwoUnsupported);return failed();}
        levels=1;width=std::min(r.limits.maximumWidth,std::max(r.limits.minimumWidth,width));
        height=std::min(r.limits.maximumHeight,std::max(r.limits.minimumHeight,height));
    } else FitTextureDimensions2D(r.limits,width,height);
    if(clamp) {while(width>r.backbufferWidth)width>>=1;while(height>r.backbufferHeight)height>>=1;}
    const auto format=TextureFormat(flags,formats);
    if(!format) {report(TextureObjectFailure::UnsupportedImageFormat);return failed();}
    t->sampler.format=format;auto* device=r.shared->blocks->state->render->device;
    const auto usage=(renderTarget ? 1u : 0u)|((flags&0x4000) ? 0x400u : 0u);
    const auto result=device->methods->CreateTexture(device,width,height,levels,usage,format,
        renderTarget ? 0 : 1,&t->texture,nullptr);
    if(result!=0) {report(TextureObjectFailure::CreateImageTexture,result);return failed();}
    t->sampler.resource=reinterpret_cast<BaseTexture9*>(t->texture);
    t->sampler.mipCount=static_cast<std::uint16_t>(t->texture->methods->GetLevelCount(t->texture));
    t->width=static_cast<std::uint16_t>(width);t->height=static_cast<std::uint16_t>(height);
    const auto index=texture_detail::RegisterTexture(r,&t->sampler);
    if(index<0) {report(TextureObjectFailure::RegistryOutOfMemory);return failed();}
    t->sampler.registryIndex=index;
    if(image) {
        auto* resized=image;
        if(!ResizeImage32(resized,width,height,r.shared->temporaryAllocator,pixels.resampleState,pixels.diagnostics))return failed();
        const auto* methods=static_cast<const Texture2DResourceMethods*>(t->methods);
        if(!methods->UploadPixels(t,resized+1,width*4,0,1))return failed();
        if(resized!=image)r.shared->temporaryAllocator.release(r.shared->temporaryAllocator.context,resized);
    }
    return t;
}
} // namespace dagor_native::dx9
