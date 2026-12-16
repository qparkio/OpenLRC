#include "RecoveredFontTextures.h"
#include <algorithm>
#include <cstring>
namespace lrc::fonts {
namespace {
using dagor_native::dx9::TextureResourceRecord;
const dagor_native::dx9::DriverMethods& DriverMethods(FontTextureContext& c) {
    return *reinterpret_cast<const dagor_native::dx9::DriverMethods*>(c.driver->methods);
}
struct TemporaryTable {
    RawStorage storage{};ContainerAllocator& allocator;
    void Clear(){if(storage.data)allocator.release(allocator.context,storage.data);storage={};}
    ~TemporaryTable(){if(storage.data)allocator.release(allocator.context,storage.data);}
};
struct BinaryLifetime {
    BinaryFont font;BinaryFontAllocators& allocators;
    explicit BinaryLifetime(BinaryFontAllocators& a):allocators(a){ConstructBinaryFont(font,a);}
    ~BinaryLifetime(){DestroyBinaryFont(font,allocators);}
};
std::int32_t AppendTemporary(TemporaryTable& table,const void* source,FontTextureContext& c) {
    auto& s=table.storage;auto& a=table.allocator;auto index=s.count;
    if(index+1>s.capacity){
        const auto requested=std::uint32_t(std::max(index+1,s.capacity+8))*4;
        const auto fits=c.allocationHasCapacity(c.capacityContext,a,s.data,requested);
        a.getSize(a.context,s.data);
        if(fits)throw BinaryFontUnsafeInput("native font append stores allocator bool as data pointer 1");
        index=foundation::InsertRecords(s,a,index,1,4,source,8);
        if(index<0)return index;
    }else ++s.count;
    if(source)std::memcpy(s.data+index*4,source,4);
    return index;
}
void ResizeGlyphs(TexturedFont& f,std::int32_t count) {
    auto& s=f.glyphs;auto& a=*f.glyphAllocator;
    if(count<=s.capacity){s.count=count;return;}
    if(std::uint64_t(std::uint32_t(count))*28>0xffffffffu)
        throw BinaryFontUnsafeInput("native textured-font glyph size overflow");
    auto* p=static_cast<unsigned char*>(a.reallocate(a.context,s.data,std::uint32_t(count)*28));
    auto size=a.getSize(a.context,p);
    if(p){s.data=p;s.capacity=std::int32_t(size/28);s.count=count;}
}
void AppendTexture(TexturedFont& f) {
    auto& s=f.textures;auto& a=*f.textureArrayAllocator;
    if(s.count+1<=s.capacity){++s.count;return;}
    const auto bytes=std::uint32_t((s.count+8)/8)*32;
    auto* next=static_cast<unsigned char*>(a.reallocate(a.context,s.data,bytes));
    const auto size=a.getSize(a.context,next);
    if(next){s.data=next;s.capacity=std::int32_t(size/4);++s.count;}
    else if(foundation::InsertRecords(s,a,s.count,1,4,nullptr,8)<0)
        throw BinaryFontUnsafeInput("native font texture array allocation reaches invalid write");
}
}
void ConstructTexturedFont(TexturedFont& f,BinaryFontAllocators& a) {
    auto* allocator=&a.defaultAllocator(a.context);f.textures={};f.textureArrayAllocator=allocator;
    allocator=&a.defaultAllocator(a.context);f.glyphs={};f.glyphAllocator=allocator;
}
void DestroyTexturedFont(TexturedFont& f) {
    for(std::int32_t i=0;i<f.textures.count;++i){
        auto* texture=reinterpret_cast<TextureResourceRecord**>(f.textures.data)[i];
        if(texture)texture->methods->Release(texture);
    }
    if(f.textures.data)f.textureArrayAllocator->release(f.textureArrayAllocator->context,f.textures.data);
    f.textures={};
    if(f.glyphs.data)f.glyphAllocator->release(f.glyphAllocator->context,f.glyphs.data);
    f.glyphs={};
}
void LoadFontTextures(TexturedFont& f,FontTextureContext& c,const char* baseName,
        std::int32_t width,std::int32_t height,foundation::StringBuffer* loadedName) {
    DestroyTexturedFont(f);
    BinaryLifetime binary(c.allocators);
    if(!c.allocators.currentStrings)throw BinaryFontUnsafeInput("native formatted font path has null allocator");
    foundation::StringBuffer primary(*c.allocators.currentStrings);
    primary.Assign(nullptr);
    if(primary.Storage().count)foundation::StringPrintf(primary,c.format,260,"%s.%i.%i.bin",baseName,width,height);
    foundation::StringBuffer fallback(*c.allocators.currentStrings);
    fallback.Assign(nullptr);
    if(fallback.Storage().count)foundation::StringPrintf(fallback,c.format,260,"%s.bin",baseName);
    if(!LoadBinaryFont(binary.font,c.allocators,c.files,primary.CStr())){
        ClearBinaryFont(binary.font,c.allocators);
        if(!LoadBinaryFont(binary.font,c.allocators,c.files,fallback.CStr())){
            c.diagnostics.sourceContext(c.diagnostics.context,93);
            c.diagnostics.fatal(c.diagnostics.context,FontTextureDiagnostic::FilesNotFound,primary.CStr(),fallback.CStr());
            return;
        }
    }
    f.metrics=binary.font.metrics;
    if(loadedName)loadedName->Assign(binary.font.name.data&&binary.font.name.count>0?
        reinterpret_cast<const char*>(binary.font.name.data):"");
    ResizeGlyphs(f,binary.font.glyphs.count);
    // The original's scalar copies preserve raw UV bits, including NaNs.
    for(std::int32_t i=0;i<f.glyphs.count;++i)
        std::memcpy(f.glyphs.data+i*28,binary.font.glyphs.data+i*28,28);
    TemporaryTable pixels{{},*c.allocators.currentPixels};
    TemporaryTable widths{{},*c.allocators.currentPixels};
    TemporaryTable heights{{},*c.allocators.currentPixels};
    for(std::int32_t i=0;i<binary.font.pixels.count;++i){
        AppendTemporary(pixels,binary.font.pixels.data+i*4,c);
        AppendTemporary(widths,binary.font.widths.data+i*4,c);
        AppendTemporary(heights,binary.font.heights.data+i*4,c);
    }
    for(std::int32_t i=0;i<pixels.storage.count;++i){
        if(i>=widths.storage.count||i>=heights.storage.count)
            throw BinaryFontUnsafeInput("native font temporary tables have mismatched lengths after OOM");
        AppendTexture(f);
        reinterpret_cast<TextureResourceRecord**>(f.textures.data)[i]=nullptr;
        DriverMethods(c).GetDriverCapabilities(c.driver); // original unused query
        const auto w=reinterpret_cast<std::int32_t*>(widths.storage.data)[i];
        const auto h=reinterpret_cast<std::int32_t*>(heights.storage.data)[i];
        TextureResourceRecord* texture=DriverMethods(c).CreateTextureImage(c.driver,nullptr,w,h,0x481,1);
        reinterpret_cast<TextureResourceRecord**>(f.textures.data)[i]=texture;
        if(!texture){
            c.diagnostics.sourceContext(c.diagnostics.context,137);
            const auto* error=DriverMethods(c).GetDriverDiagnostic(c.driver);
            c.diagnostics.fatal(c.diagnostics.context,FontTextureDiagnostic::CreateTexture,error,nullptr);
            texture=reinterpret_cast<TextureResourceRecord**>(f.textures.data)[i];
            if(!texture)throw BinaryFontUnsafeInput("native font failed texture reaches null virtual call");
        }
        auto* methods=static_cast<const dagor_native::dx9::Texture2DResourceMethods*>(texture->methods);
        methods->UploadPair(texture,reinterpret_cast<void**>(pixels.storage.data)[i],w*2,0,1);
    }
    // These explicit clears precede the compiler's reverse-order destructors.
    widths.Clear();heights.Clear();pixels.Clear();
}
}
