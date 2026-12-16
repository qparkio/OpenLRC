#include "GuiFontGlyphs.h"
#include <cstring>
#if defined(_MSC_VER)
#include <intrin.h>
#elif defined(__i386__) || defined(__x86_64__)
#include <x86intrin.h>
#endif

namespace lrc::fonts {
namespace {
const dagor_native::dx9::DriverMethods& Driver(GuiFontGlyphContext& c){
    return *reinterpret_cast<const dagor_native::dx9::DriverMethods*>(c.drawing.driver->methods);
}
const dagor_native::dx9::VertexBufferMethods& Buffer(GuiFontState& s){
    return *static_cast<const dagor_native::dx9::VertexBufferMethods*>(s.vertexBuffer->vtableIdentity);
}
std::int32_t Signed(std::uint32_t word){std::int32_t result;std::memcpy(&result,&word,4);return result;}
std::int32_t Add(std::int32_t a,std::int32_t b){return Signed(std::uint32_t(a)+std::uint32_t(b));}
std::int32_t Sub(std::int32_t a,std::int32_t b){return Signed(std::uint32_t(a)-std::uint32_t(b));}
float FloatStore(float value){
#if defined(_MSC_VER) && defined(_M_IX86)
    float result;
    __asm {fld value}
    __asm {fstp result}
    return result;
#else
    volatile float result=value;return result;
#endif
}
float IntegerFloat(std::int32_t value){
#if defined(_MSC_VER) && defined(_M_IX86)
    float result;
    __asm {fild value}
    __asm {fstp result}
    return result;
#else
    return float(value);
#endif
}
float ClipCoordinate(float base,float other,std::int32_t numerator,std::int32_t denominator){
    // Retain both loaded endpoints through the original extended-precision
    // subtract/multiply/divide/add chain; only the final result is a float.
#if defined(_MSC_VER) && defined(_M_IX86)
    float result;
    __asm {fld other}
    __asm {fld base}
    __asm {fsub st(1),st(0)}
    __asm {fild numerator}
    __asm {fmulp st(2),st(0)}
    __asm {fild denominator}
    __asm {fdivp st(2),st(0)}
    __asm {faddp st(1),st(0)}
    __asm {fstp result}
    return result;
#else
    return float((static_cast<long double>(other)-base)*numerator/denominator+base);
#endif
}
bool EmptyClip(const GuiFontState& s){
    // Unordered comparisons do not reject the native logical rectangle.
    return s.clipLeft>s.clipRight||s.clipTop>s.clipBottom;
}
void StartCounter(GuiFontCycleCounter& counter,GuiFontTimestampSource clock){
    auto stamp=clock.read(clock.context);
    auto reset=counter.reset;
    counter.start=stamp;
    if(reset){counter.accumulated=0;counter.reset=0;}
    counter.stopped=0;
}
void StopCounter(GuiFontCycleCounter& counter,GuiFontTimestampSource clock){
    if(counter.stopped)return;
    const auto stamp=clock.read(clock.context);
    counter.end=stamp;
    const auto delta=stamp-counter.start;
    const auto divisor=counter.divisor;
    if(!divisor)throw GuiFontGlyphUnsafeInput("native timing division by zero");
    // 007C2FD0 takes signed 64-bit operands but calculates unsigned magnitudes.
    // This also preserves its INT64_MIN/-1 wrapped result without C++ UB.
    const bool negativeDelta=(delta>>63)!=0;
    const std::uint64_t denominator=divisor<0?0u-std::uint32_t(divisor):std::uint32_t(divisor);
    std::uint64_t result=(negativeDelta?0-delta:delta)/denominator;
    if(negativeDelta!=(divisor<0))result=0-result;
    counter.accumulated+=result;
    counter.stopped=1;
}
void DriverFailure(GuiFontGlyphContext& c,std::int32_t line){
    c.diagnostics.sourceContext(c.diagnostics.context,line);
    const char* error=Driver(c).GetDriverDiagnostic(c.drawing.driver);
    c.diagnostics.fatal(c.diagnostics.context,error);
}
}

std::uint64_t ReadGuiFontTimestamp(void*){
#if defined(_M_IX86) || defined(_M_X64) || defined(__i386__) || defined(__x86_64__)
    return __rdtsc();
#else
    throw GuiFontGlyphUnsafeInput("RDTSC requires an x86 timestamp adapter");
#endif
}
void UnlockGuiFontVertices(GuiFontState& s,GuiFontGlyphContext& c){
    if(!c.profilingStopped)StartCounter(c.unlockCounter,c.clock);
    if(!Buffer(s).Unlock(s.vertexBuffer))DriverFailure(c,182);
    StopCounter(c.unlockCounter,c.clock);
}
void DrawGuiGlyph(GuiFontState& s,GuiFontDrawState& draw,GuiFontGlyphContext& c,std::uint32_t character){
    if(EmptyClip(s))return;
    character&=255;
    if(character==10||character==13){
        s.cursorX=s.secondarySpacing;
        if(character==10)s.cursorY=Add(s.cursorY,s.lineHeight);
        return;
    }
    if(!s.selected||!s.selected->font.glyphs.data)
        throw GuiFontGlyphUnsafeInput("native null selected font or glyph table");
    // This pointer deliberately survives driver callbacks. The selected font
    // itself is reloaded after Unlock, while the atlas still comes from here.
    auto& glyph=reinterpret_cast<Glyph*>(s.selected->font.glyphs.data)[character];
    if(glyph.atlas>=s.selected->font.textures.count){
        s.cursorX=Add(Add(s.cursorX,s.spacing),glyph.advance);return;
    }
    auto left=Add(s.cursorX,glyph.x0),right=Add(s.cursorX,glyph.x1);
    auto top=Add(s.cursorY,glyph.y0),bottom=Add(s.cursorY,glyph.y1);
    float u0=FloatStore(glyph.u0),u1=FloatStore(glyph.u1);
    float v0=FloatStore(glyph.v0),v1=FloatStore(glyph.v1);
    s.cursorX=Add(Add(s.cursorX,s.spacing),glyph.advance);
    if(left>s.pixelRight||right<s.pixelLeft||top>s.pixelBottom||bottom<s.pixelTop)return;
    if(left<s.pixelLeft){u0=ClipCoordinate(u0,u1,Sub(s.pixelLeft,left),Sub(right,left));left=s.pixelLeft;}
    if(right>s.pixelRight){u1=ClipCoordinate(u1,u0,Sub(right,s.pixelRight),Sub(right,left));right=s.pixelRight;}
    if(top<s.pixelTop){v0=ClipCoordinate(v0,v1,Sub(s.pixelTop,top),Sub(bottom,top));top=s.pixelTop;}
    if(bottom>s.pixelBottom){v1=ClipCoordinate(v1,v0,Sub(bottom,s.pixelBottom),Sub(bottom,top));bottom=s.pixelBottom;}

    if(!c.profilingStopped)StartCounter(c.lockCounter,c.clock);
    void* destination=nullptr;
    auto cursor=s.vertexCursor;
    if(Signed(cursor+4)>0x2000){
        Buffer(s).Swap(s.vertexBuffer);cursor=0;s.vertexCursor=0;
    }
    const auto flags=(cursor?0x20u:0x10u)|0x0c;
    if(!Buffer(s).Lock(s.vertexBuffer,cursor*28,112,&destination,flags))DriverFailure(c,173);
    const auto firstVertex=s.vertexCursor;
    s.vertexCursor=firstVertex+4;
    StopCounter(c.lockCounter,c.clock);
    if(!destination)throw GuiFontGlyphUnsafeInput("native null font vertex lock destination");

    auto* vertices=static_cast<GuiFontVertex*>(destination);
    constexpr std::uint32_t reciprocalBits=0x7149f2ca;
    float reciprocal;std::memcpy(&reciprocal,&reciprocalBits,4);
    const float x0=IntegerFloat(left),x1=IntegerFloat(right),y0=IntegerFloat(top),y1=IntegerFloat(bottom);
    vertices[0]={x0,y1,0,reciprocal,draw.vertexColor,u0,v1};
    vertices[1]={x0,y0,0,reciprocal,draw.vertexColor,u0,v0};
    vertices[2]={x1,y1,0,reciprocal,draw.vertexColor,u1,v1};
    vertices[3]={x1,y0,0,reciprocal,draw.vertexColor,u1,v0};
    UnlockGuiFontVertices(s,c);
    if(!s.selected||!s.selected->font.textures.data)
        throw GuiFontGlyphUnsafeInput("native null selected font texture array after unlock");
    auto* textures=reinterpret_cast<dagor_native::dx9::TextureResourceRecord**>(s.selected->font.textures.data);
    BindGuiFontTexture(draw,c.drawing,textures[glyph.atlas]);
    if(!c.profilingStopped)StartCounter(c.drawCounter,c.clock);
    Driver(c).Draw(c.drawing.driver,5,firstVertex,2);
    StopCounter(c.drawCounter,c.clock);
}
void DrawGuiText(GuiFontState& s,GuiFontDrawState& draw,GuiFontGlyphContext& c,const char* text){
    if(EmptyClip(s))return;
    for(auto* p=reinterpret_cast<const unsigned char*>(text);*p;++p)DrawGuiGlyph(s,draw,c,*p);
}
void DrawGuiText(GuiFontState& s,GuiFontDrawState& draw,GuiFontGlyphContext& c,const char* text,std::int32_t count){
    if(EmptyClip(s))return;
    auto* p=reinterpret_cast<const unsigned char*>(text);
    while(count>0&&*p){DrawGuiGlyph(s,draw,c,*p++);--count;}
}
}
