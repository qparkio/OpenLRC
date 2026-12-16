#include "RecoveredBinaryFont.h"
#include <cstring>
#include <limits>

namespace lrc::fonts {
namespace {
void ReleaseStorage(RawStorage& s,ContainerAllocator& a) {
    if(s.data)a.release(a.context,s.data);
    s={};
}
void Resize(RawStorage& s,ContainerAllocator& a,std::int32_t count,std::uint32_t stride) {
    if(count<=s.capacity){s.count=count;return;}
    const auto bytes=std::uint64_t(std::uint32_t(count))*stride;
    if(bytes>std::numeric_limits<std::uint32_t>::max())
        throw BinaryFontUnsafeInput("native font Tab byte-size overflow");
    auto* next=static_cast<unsigned char*>(a.reallocate(a.context,s.data,std::uint32_t(bytes)));
    const auto usable=a.getSize(a.context,next); // includes allocation failure
    if(next){s.data=next;s.count=count;s.capacity=std::int32_t(usable/stride);}
}
std::uint32_t ReadWord(foundation::FileInput& input) {
    std::uint32_t word;input.Read(&word,4);return word;
}
std::uint16_t ReadHalf(foundation::FileInput& input) {
    std::uint16_t half;input.Read(&half,2);return half;
}
struct TemporaryName {
    RawStorage storage{};ContainerAllocator& allocator;
    ~TemporaryName(){if(storage.data)allocator.release(allocator.context,storage.data);}
};
void ReadContents(BinaryFont& f,BinaryFontAllocators& a,foundation::FileInput& input) {
    {
        auto* strings=a.currentStrings;
        if(!strings)strings=&a.defaultStrings(a.context);
        TemporaryName temporary{{},*strings};
        const auto length=std::int32_t(ReadWord(input));
        if(length<0||length==std::numeric_limits<std::int32_t>::max())
            throw BinaryFontUnsafeInput("native font name length causes invalid storage/write");
        Resize(temporary.storage,*strings,length+1,1);
        if(!temporary.storage.data)
            throw BinaryFontUnsafeInput("native font name allocation reaches null write");
        input.Read(temporary.storage.data,length);
        if(length&3)input.SeekRelative(4-(length&3));
        temporary.storage.data[length]=0;
        foundation::AssignStringStorage(f.name,*f.nameAllocator,
            temporary.storage.count>0?reinterpret_cast<const char*>(temporary.storage.data):"");
    }
    for(auto& word:f.metrics)word=ReadWord(input);
    const auto glyphCount=std::int32_t(ReadWord(input));
    Resize(f.glyphs,*f.glyphArrayAllocator,glyphCount,sizeof(Glyph));
    // Failed realloc leaves the old (normally zero) count. The file position
    // consequently also remains before the omitted glyphs, as in the binary.
    for(std::int32_t i=0;i<f.glyphs.count;++i){
        auto& glyph=reinterpret_cast<Glyph*>(f.glyphs.data)[i];
        auto* uv=reinterpret_cast<unsigned char*>(&glyph);
        for(int j=0;j<4;++j){auto word=ReadWord(input);std::memcpy(uv+j*4,&word,4);}
        glyph.x0=std::int16_t(ReadHalf(input));glyph.y0=std::int16_t(ReadHalf(input));
        glyph.x1=std::int16_t(ReadHalf(input));glyph.y1=std::int16_t(ReadHalf(input));
        glyph.advance=std::int16_t(ReadHalf(input));glyph.atlas=std::uint16_t(ReadWord(input));
    }
    const auto atlasCount=std::int32_t(ReadWord(input));
    Resize(f.pixels,*f.pixelArrayAllocator,atlasCount,4);
    Resize(f.widths,*f.widthArrayAllocator,atlasCount,4);
    Resize(f.heights,*f.heightArrayAllocator,atlasCount,4);
    if(atlasCount>0&&(!f.pixels.data||!f.widths.data||!f.heights.data))
        throw BinaryFontUnsafeInput("native font atlas array allocation reaches null write");
    for(std::int32_t i=0;i<atlasCount;++i){
        auto* widths=reinterpret_cast<std::int32_t*>(f.widths.data);
        auto* heights=reinterpret_cast<std::int32_t*>(f.heights.data);
        heights[i]=std::int32_t(ReadWord(input));widths[i]=std::int32_t(ReadWord(input));
        const auto product=std::int64_t(widths[i])*heights[i];
        if(product<0||product>std::numeric_limits<std::int32_t>::max()/2)
            throw BinaryFontUnsafeInput("native font atlas dimension product is unsafe");
        auto& pixels=*a.currentPixels;
        auto* data=static_cast<unsigned char*>(pixels.allocate(pixels.context,std::uint32_t(product*2)));
        reinterpret_cast<unsigned char**>(f.pixels.data)[i]=data;
        if(product&&!data)throw BinaryFontUnsafeInput("native font pixels allocation reaches null write");
        for(std::int64_t j=0;j<product;++j){
            std::uint8_t byte;input.Read(&byte,1);data[j*2]=byte;
            input.Read(&byte,1);data[j*2+1]=byte;
        }
    }
}
}
void ConstructBinaryFont(BinaryFont& f,BinaryFontAllocators& a) {
    auto* allocator=&a.defaultAllocator(a.context);f.pixels={};f.pixelArrayAllocator=allocator;
    allocator=&a.defaultAllocator(a.context);f.widths={};f.widthArrayAllocator=allocator;
    allocator=&a.defaultAllocator(a.context);f.heights={};f.heightArrayAllocator=allocator;
    allocator=&a.defaultAllocator(a.context);f.glyphs={};f.glyphArrayAllocator=allocator;
    f.name={};f.nameAllocator=a.currentStrings;
    if(!f.nameAllocator)f.nameAllocator=&a.defaultStrings(a.context);
}
void ClearBinaryFont(BinaryFont& f,BinaryFontAllocators& a) {
    for(std::int32_t i=0;i<f.pixels.count;++i){
        auto& current=*a.currentPixels;
        current.release(current.context,reinterpret_cast<void**>(f.pixels.data)[i]);
    }
    ReleaseStorage(f.pixels,*f.pixelArrayAllocator);
    ReleaseStorage(f.widths,*f.widthArrayAllocator);
    ReleaseStorage(f.heights,*f.heightArrayAllocator);
    ReleaseStorage(f.glyphs,*f.glyphArrayAllocator);
}
void DestroyBinaryFont(BinaryFont& f,BinaryFontAllocators& a) {
    ClearBinaryFont(f,a);
    // Native String destruction frees the data, leaving the stored words.
    if(f.name.data)f.nameAllocator->release(f.nameAllocator->context,f.name.data);
}
bool LoadBinaryFont(BinaryFont& f,BinaryFontAllocators& a,BinaryFontFiles files,const char* filename) {
    ClearBinaryFont(f,a);
    if(!filename||!*filename)return false;
    auto* file=files.open(files.context,filename,1);
    if(!file)return false;
    if(files.size(files.context,*file)<0){files.close(files.context,file);return false;}
    try {
        foundation::FileInput input(file);
        ReadContents(f,a,input);
        return true;
    } catch(const foundation::FileReadError&) {
        // 00762E2F is the original read-exception landing. Partial font state
        // remains and the borrowed VFS handle stays open.
        return false;
    }
}
}
