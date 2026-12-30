#include "../include/native_hdr_texture.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>

namespace dagor_native::textures {
namespace {
// Explicit float stores reproduce the original FST32 boundaries. Wider
// intermediates preserve its arithmetic ordering; MSVC double is53-bit rather
// than x87's64-bit significand. The native oracle bounds this portability limit.
float StoreFloat(double value) {volatile float stored=static_cast<float>(value);return stored;}
std::int32_t Truncate32(double value) {
    if(!(value>=-2147483648.0&&value<2147483648.0))return std::numeric_limits<std::int32_t>::min();
    return static_cast<std::int32_t>(value);
}
std::int64_t Truncate64(double value) {
    if(!(value>=-9223372036854775808.0&&value<9223372036854775808.0))return std::numeric_limits<std::int64_t>::min();
    return static_cast<std::int64_t>(value);
}
std::uint8_t ClampedByte(double value) {return static_cast<std::uint8_t>(std::min(Truncate32(value),255));}
void Convert(const float* rgb,const float* exposure,std::uint8_t* out,HdrEncoding mode,float toneScale,float whitePoint,float denominator) {
    const double r=static_cast<double>(rgb[0])/exposure[0],g=static_cast<double>(rgb[1])/exposure[0],b=static_cast<double>(rgb[2])/exposure[0];
    double maximum=r>=g ? r : g;if(b>maximum)maximum=b;
    const float red=StoreFloat(r),green=StoreFloat(g),blue=StoreFloat(b),storedMaximum=StoreFloat(maximum);
    if(!(maximum>=static_cast<double>(1.000000023742228e-32f))) {std::memset(out,0,4);return;}
    switch(mode) {
    case HdrEncoding::Rgbe: {
        // Original7ABED0/7B3EF8 returns exponent0 for infinity/NaN; the
        // current Windows CRT frexp returns-1. Preserve the original rule.
        int exponent=0;const double fraction=std::isfinite(storedMaximum) ? std::frexp(storedMaximum,&exponent) : storedMaximum;
        const double scale=fraction*255.0/storedMaximum;
        exponent=std::max(-128,std::min(exponent,127));
        out[2]=static_cast<std::uint8_t>(Truncate64(red*scale));out[1]=static_cast<std::uint8_t>(Truncate64(green*scale));
        out[0]=static_cast<std::uint8_t>(Truncate64(blue*scale));out[3]=static_cast<std::uint8_t>(exponent+128);break;
    }
    case HdrEncoding::SquareRoot: {
        const double tenth=static_cast<double>(0.1f),scale=std::sqrt(storedMaximum*tenth);
        out[2]=ClampedByte(red*tenth/scale*256.0);out[1]=ClampedByte(green*tenth/scale*256.0);
        out[0]=ClampedByte(blue*tenth/scale*256.0);out[3]=ClampedByte(scale*256.0);break;
    }
    case HdrEncoding::ClampedRgb:
        out[2]=ClampedByte(static_cast<double>(red)*256.0);out[1]=ClampedByte(static_cast<double>(green)*256.0);
        out[0]=ClampedByte(static_cast<double>(blue)*256.0);out[3]=255;break;
    case HdrEncoding::ToneMappedDxt: {
        const double reciprocalWhite=1.0/(static_cast<double>(whitePoint)*whitePoint);
        const auto map=[&](float value) {const double scaled=static_cast<double>(value)*toneScale,adjusted=(scaled*reciprocalWhite+1.0)*scaled;return ClampedByte(adjusted/(denominator+adjusted)*256.0);};
        out[2]=map(red);out[1]=map(green);out[0]=map(blue);out[3]=255;break;
    }
    default:break; // Native unknown encoding leaves allocated pixel bytes untouched.
    }
}
void Report(HdrTextureRuntime& r,HdrTextureFailure kind,const char* name,std::int32_t aw=0,std::int32_t ah=0,std::int32_t sw=0,std::int32_t sh=0) {
    const char* error=nullptr;
    if(kind!=HdrTextureFailure::ReadImage)error=r.driver->methods->LastError(r.driver);
    if(r.diagnostics.report)r.diagnostics.report(r.diagnostics.context,kind,name,error,aw,ah,sw,sh);
}
const HdrTextureMethods* Methods(dx9::Texture2DRecord* t) {return static_cast<const HdrTextureMethods*>(t->methods);}
}
void ClearHdrPixelBuffer(HdrPixelBuffer& buffer,const dx9::BufferAllocator& allocator) {
    if(buffer.pixels)allocator.release(allocator.context,buffer.pixels);buffer.pixels=nullptr;buffer.count=0;
}
dx9::Texture2DRecord* CreateHdrTexture(HdrTextureRuntime& r,HdrImageHeader* image,const float* exposureGamma,
    const char* name,std::uint32_t flags,bool fatalOnError,HdrEncoding encoding,float toneScale,float whitePoint,float toneDenominator) {
    if (!image) return nullptr;
    HdrPixelBuffer pixels{nullptr, static_cast<std::int32_t>(image->width) * image->height};
    struct ImageOwner {
        const dx9::BufferAllocator& allocator;
        HdrImageHeader* image;
        HdrPixelBuffer& pixels;
        ~ImageOwner() {
            allocator.release(allocator.context, image);
            ClearHdrPixelBuffer(pixels, allocator);
        }
    } owner{r.temporaryAllocator, image, pixels};
    if (image->width <= 0 || image->height <= 0) return nullptr;
    pixels.pixels = r.temporaryAllocator.allocate(r.temporaryAllocator.context,
                                                  static_cast<std::uint32_t>(pixels.count)*4);
    if (!pixels.pixels) {
        if (fatalOnError) Report(r, HdrTextureFailure::CreateTexture, name);
        return nullptr;
    }
    const auto* rgb=reinterpret_cast<const float*>(image+1);auto* output=static_cast<std::uint8_t*>(pixels.pixels);
    for(auto count=pixels.count;count!=0;--count,rgb+=3,output+=4)Convert(rgb,exposureGamma,output,encoding,toneScale,whitePoint,toneDenominator);
    dx9::Texture2DRecord* texture;
    if(encoding==HdrEncoding::ToneMappedDxt) {
        std::uint32_t bytes;const auto* dds=r.compressDxt(r.codecContext,0,pixels.pixels,image->width*4,image->width,image->height,1,&bytes,0);
        if (!dds || bytes < 32) {
            if (fatalOnError) Report(r, HdrTextureFailure::CreateTexture, name);
            return nullptr;
        }
        // The native driver returns the common resource type. This encoder
        // emits only two-dimensional DDS images, so this path has a 2D result.
        texture=static_cast<dx9::Texture2DRecord*>(r.driver->methods->CreateDds(r.driver,dds,bytes,0xf0,static_cast<std::int32_t>(dds[7]),0));
    } else texture=r.driver->methods->CreateImage(r.driver,nullptr,image->width,image->height,(flags&0xffffff00u)|0x2f0u,1);
    if (!texture) {
        if (fatalOnError) Report(r, HdrTextureFailure::CreateTexture, name);
        return nullptr;
    }
    struct TextureOwner {
        dx9::Texture2DRecord* texture;
        ~TextureOwner() { if (texture) texture->methods->Release(texture); }
    } resource{texture};
    if (encoding != HdrEncoding::ToneMappedDxt) {
        dx9::TextureLevelInfo info{};
        if (!Methods(texture)->GetLevelInfo(texture, &info, 0)) {
            if (fatalOnError) Report(r, HdrTextureFailure::GetLevelInfo, name);
            return nullptr;
        }
        if (image->width != info.width || image->height != info.height) {
            if (fatalOnError) Report(r, HdrTextureFailure::DimensionsChanged, name,
                info.width, info.height, image->width, image->height);
            return nullptr;
        }
        if (!Methods(texture)->UploadPixels(texture, pixels.pixels, image->width * 4, 0, 1)) {
            if (fatalOnError) Report(r, HdrTextureFailure::UploadPixels, name);
            return nullptr;
        }
    }
    resource.texture = nullptr;
    return texture;
}
dx9::Texture2DRecord* LoadHdrTexture(HdrTextureRuntime& r,void* input,std::int32_t bytes,std::uint32_t flags,
    bool fatalOnError,HdrEncoding encoding,float toneScale,float whitePoint,float toneDenominator) {
    float exposureGamma[2];auto* image=r.readImage(r.codecContext,input,bytes,r.temporaryAllocator,exposureGamma);
    if(!image) {if(fatalOnError)Report(r,HdrTextureFailure::ReadImage,nullptr);return nullptr;}
    return CreateHdrTexture(r,image,exposureGamma,"from bin",flags,fatalOnError,encoding,toneScale,whitePoint,toneDenominator);
}
} // namespace dagor_native::textures
