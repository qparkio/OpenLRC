#include "../../include/native_dx9_texture_channels.h"
#include <cstring>

namespace dagor_native::dx9 {
namespace {
bool Error(TextureChannelDiagnostics sink,TextureChannelFailure kind,std::uint32_t detail=0) {
    if(sink.report)sink.report(sink.context,kind,detail);return false;
}
std::uint32_t OutputBytes(std::uint32_t format,bool pair) {
    switch(format) {
    case 20:return 3;
    case 21:case 22:case 62:return 4;
    case 23:case 24:case 25:case 26:case 29:case 30:case 51:case 60:return 2;
    case 27:case 50:case 52:return 1;
    case 63:return pair ? 0 : 4;
    default:return 0;
    }
}
template<unsigned Channels,bool Signed> void ReduceChannels(const void* source,std::int32_t sourcePitch,
    void*& scratch,std::int32_t& width,std::int32_t& height,const BufferAllocator& allocator) {
    auto reducedWidth=width>>1,reducedHeight=height>>1;
    if(!reducedWidth)reducedWidth=1;if(!reducedHeight)reducedHeight=1;
    if(reducedWidth==width && reducedHeight==height)return;
    if(!scratch)scratch=allocator.allocate(allocator.context,static_cast<std::uint32_t>(reducedWidth)*
        static_cast<std::uint32_t>(reducedHeight)*Channels);
    if(!scratch)return;
    const bool horizontal=reducedWidth!=width,vertical=reducedHeight!=height;
    const unsigned shift=static_cast<unsigned>(horizontal)+static_cast<unsigned>(vertical);
    const auto* input=static_cast<const std::uint8_t*>(source);auto* output=static_cast<std::uint8_t*>(scratch);
    const auto component=[](std::uint8_t b)->int {return Signed ? static_cast<std::int8_t>(b) : b;};
    for(std::int32_t y=0;y<reducedHeight;++y) {
        const auto* row=input+static_cast<std::ptrdiff_t>(y)*(vertical ? 2 : 1)*sourcePitch;
        for(std::int32_t x=0;x<reducedWidth;++x) {
            const auto* pixel=row+static_cast<std::ptrdiff_t>(x)*(horizontal ? 2 : 1)*Channels;
            for(unsigned channel=0;channel<Channels;++channel) {
                int sum=component(pixel[channel]);if(horizontal)sum+=component(pixel[channel+Channels]);
                if(vertical) {sum+=component(pixel[static_cast<std::ptrdiff_t>(sourcePitch)+channel]);
                    if(horizontal)sum+=component(pixel[static_cast<std::ptrdiff_t>(sourcePitch)+channel+Channels]);}
                const auto average=sum>=0 ? sum>>shift : -((-sum+static_cast<int>((1u<<shift)-1))>>shift);
                *output++=static_cast<std::uint8_t>(average);
            }
        }
    }
    width=reducedWidth;height=reducedHeight;
}
}
bool ConvertTextureLuminance(std::uint32_t format,const void* source,std::int32_t sourcePitch,
    void* destination,std::int32_t destinationPitch,std::int32_t width,std::int32_t height,
    TextureChannelDiagnostics diagnostics) {
    const auto bytes=OutputBytes(format,false);
    if(!bytes)return Error(diagnostics,TextureChannelFailure::UnsupportedLuminanceFormat,format);
    const auto* input=static_cast<const std::uint8_t*>(source);auto* output=static_cast<std::uint8_t*>(destination);
    for(std::int32_t y=0;y<height;++y,input+=sourcePitch,output+=destinationPitch) {
        if(format==50) {std::memmove(output,input,static_cast<std::size_t>(width));continue;}
        for(std::int32_t x=0;x<width;++x) {
            const std::uint32_t value=input[x];auto* target=output+static_cast<std::ptrdiff_t>(x)*bytes;
            switch(format) {
            case 20:target[2]=target[1]=target[0]=static_cast<std::uint8_t>(value);continue;
            case 21:case 22:target[2]=target[1]=target[0]=static_cast<std::uint8_t>(value);target[3]=255;continue;
            case 51:target[0]=static_cast<std::uint8_t>(value);target[1]=255;continue;
            case 60:target[1]=target[0]=static_cast<std::uint8_t>(value);continue;
            case 62:case 63:target[2]=target[1]=target[0]=target[3]=static_cast<std::uint8_t>(value);continue;
            }
            std::uint32_t converted=0;
            switch(format) {
            case 23:converted=((value&0xf8)<<8)|((value&0xfc)<<3)|(value>>3);break;
            case 24:case 25:converted=0x8000|((value&0xf8)<<7)|((value&0xf8)<<2)|(value>>3);break;
            case 26:case 30:converted=0xf000|((value&0xf0)<<4)|(value&0xf0)|(value>>4);break;
            case 27:converted=(value&0xe0)|((value>>3)&0x1c)|(value>>6);break;
            case 29:converted=0xff00|(value&0xe0)|((value>>3)&0x1c)|(value>>6);break;
            case 52:converted=0xf0|(value>>4);break;
            }
            std::memcpy(target,&converted,bytes);
        }
    }
    return true;
}
bool ConvertTextureLuminanceAlpha(std::uint32_t format,const void* source,std::int32_t sourcePitch,
    void* destination,std::int32_t destinationPitch,std::int32_t width,std::int32_t height,
    TextureChannelDiagnostics diagnostics) {
    const auto bytes=OutputBytes(format,true);
    if(!bytes)return Error(diagnostics,TextureChannelFailure::UnsupportedPairFormat,format);
    const auto* input=static_cast<const std::uint8_t*>(source);auto* output=static_cast<std::uint8_t*>(destination);
    for(std::int32_t y=0;y<height;++y,input+=sourcePitch,output+=destinationPitch) {
        if(format==51 || format==60) {std::memmove(output,input,static_cast<std::size_t>(width)*2);continue;}
        for(std::int32_t x=0;x<width;++x) {
            const auto* pixel=input+static_cast<std::ptrdiff_t>(x)*2;auto* target=output+static_cast<std::ptrdiff_t>(x)*bytes;
            // Native byte-oriented branches read alpha after writing color.
            // Keeping that ordering matters for overlapping caller buffers.
            if(format==20 || format==21 || format==22) {
                const auto l=pixel[0];target[2]=target[1]=target[0]=l;
                if(format!=20)target[3]=pixel[1];continue;
            }
            if(format==62) {target[0]=pixel[0];target[1]=pixel[1];target[2]=target[3]=255;continue;}
            if(format==50) {target[0]=pixel[0];continue;}
            std::uint16_t value;std::memcpy(&value,pixel,2);std::uint32_t converted=0;
            switch(format) {
            case 23:converted=((value&0xf8)<<8)|((value&0xfc)<<3)|((value>>3)&31);break;
            case 24:case 25:converted=(value&0x8000)|((value&0xf8)<<7)|((value&0xf8)<<2)|((value>>3)&31);break;
            case 26:case 30:converted=(value&0xf000)|((value&0xf0)<<4)|(value&0xf0)|((value>>4)&15);break;
            case 27:converted=(value&0xe0)|((value>>3)&0x1c)|((value>>6)&3);break;
            case 29:converted=(value&0xffe0)|((value>>3)&0x1c)|((value>>6)&3);break;
            case 52:converted=((value>>8)&0xf0)|((value>>4)&15);break;
            }
            std::memcpy(target,&converted,bytes);
        }
    }
    return true;
}
bool IsSignedTextureVectorFormat(std::int32_t format) {return format>=60 && format<=64;}
void ReduceSignedTexturePairMip(const void* source,std::int32_t sourcePitch,void*& scratch,
    std::int32_t& width,std::int32_t& height,const BufferAllocator& a) {ReduceChannels<2,true>(source,sourcePitch,scratch,width,height,a);}
void ReduceUnsignedTexturePairMip(const void* source,std::int32_t sourcePitch,void*& scratch,
    std::int32_t& width,std::int32_t& height,const BufferAllocator& a) {ReduceChannels<2,false>(source,sourcePitch,scratch,width,height,a);}
namespace {
bool UploadLevel(Texture2DRecord& t,const void* source,std::int32_t sourcePitch,std::uint32_t level,
    std::int32_t width,std::int32_t height,bool pair,TextureChannelDiagnostics diagnostics) {
    LockedRectangle9 locked;const auto result=t.texture->methods->LockRect(t.texture,level,&locked,nullptr,0);
    if(result!=0)return Error(diagnostics,TextureChannelFailure::LockRectangle,result);
    const auto converted=pair ? ConvertTextureLuminanceAlpha(t.sampler.format,source,sourcePitch,locked.bits,locked.pitch,width,height,diagnostics) :
        ConvertTextureLuminance(t.sampler.format,source,sourcePitch,locked.bits,locked.pitch,width,height,diagnostics);
    t.texture->methods->UnlockRect(t.texture,level);return converted;
}
bool UploadMipChain(Texture2DRecord& t,const void* source,std::int32_t sourcePitch,std::int32_t level,
    std::uint32_t flags,bool pair,TextureChannelRuntime& r) {
    SurfaceDescription9 description;const auto result=t.texture->methods->GetLevelDescription(t.texture,level,&description);
    if(result!=0)return Error(r.diagnostics,TextureChannelFailure::GetLevelDescription,result);
    auto width=static_cast<std::int32_t>(description.width),height=static_cast<std::int32_t>(description.height);
    if(!UploadLevel(t,source,sourcePitch,level,width,height,pair,r.diagnostics))return false;
    if(!(flags&1))return true;
    const auto levels=static_cast<std::int32_t>(t.texture->methods->GetLevelCount(t.texture));
    if(level+1>=levels)return true;
    const int channels=pair ? 2 : 1;const bool signedValues=pair && IsSignedTextureVectorFormat(t.sampler.format);
    void* scratch=nullptr;
    for(auto mip=level+1;mip<levels;++mip) {
        const auto* input=mip==level+1 ? source : scratch;const auto stride=mip==level+1 ? sourcePitch : width*channels;
        if(!pair)ReduceChannels<1,false>(input,stride,scratch,width,height,r.temporaryAllocator);
        else if(signedValues)ReduceSignedTexturePairMip(input,stride,scratch,width,height,r.temporaryAllocator);
        else ReduceUnsignedTexturePairMip(input,stride,scratch,width,height,r.temporaryAllocator);
        if(!scratch)return Error(r.diagnostics,TextureChannelFailure::TemporaryAllocation);
        if(!UploadLevel(t,scratch,width*channels,mip,width,height,pair,r.diagnostics))return false;
    }
    r.temporaryAllocator.release(r.temporaryAllocator.context,scratch);return true;
}
}
bool UploadTextureLuminanceLevel(Texture2DRecord& t,const void* source,std::int32_t pitch,
    std::uint32_t level,std::int32_t width,std::int32_t height,TextureChannelDiagnostics d) {return UploadLevel(t,source,pitch,level,width,height,false,d);}
bool UploadTexturePairLevel(Texture2DRecord& t,const void* source,std::int32_t pitch,
    std::uint32_t level,std::int32_t width,std::int32_t height,TextureChannelDiagnostics d) {return UploadLevel(t,source,pitch,level,width,height,true,d);}
bool UploadTextureLuminance(Texture2DRecord& t,const void* source,std::int32_t pitch,
    std::int32_t level,std::uint32_t flags,TextureChannelRuntime& r) {return UploadMipChain(t,source,pitch,level,flags,false,r);}
bool UploadTexturePair(Texture2DRecord& t,const void* source,std::int32_t pitch,
    std::int32_t level,std::uint32_t flags,TextureChannelRuntime& r) {return UploadMipChain(t,source,pitch,level,flags,true,r);}
bool UploadTextureRawBytes(Texture2DRecord& t,const void* source,std::int32_t sourcePitch,
    std::uint32_t level,std::uint32_t flags,TextureChannelDiagnostics diagnostics) {
    SurfaceDescription9 description;auto result=t.texture->methods->GetLevelDescription(t.texture,level,&description);
    if(result!=0)return Error(diagnostics,TextureChannelFailure::GetLevelDescription,result);
    LockedRectangle9 locked;result=t.texture->methods->LockRect(t.texture,level,&locked,nullptr,0);
    if(result!=0)return Error(diagnostics,TextureChannelFailure::LockRectangle,result);
    const auto* input=static_cast<const std::uint8_t*>(source);auto* output=static_cast<std::uint8_t*>(locked.bits);
    for(std::uint32_t y=0;y<description.height;++y,input+=sourcePitch,output+=locked.pitch)std::memmove(output,input,description.width);
    t.texture->methods->UnlockRect(t.texture,level);
    return !(flags&1) || Error(diagnostics,TextureChannelFailure::RawMipGeneration);
}
} // namespace dagor_native::dx9
