#include "GuiFontGlyphs.h"
#include <cstring>
#include <utility>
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
float ClipCoordinate(float base, float other, double numerator, double denominator) {
    return float((double(other) - base) * numerator / denominator + base);
}
struct ClippedAxis {
    float first, last;
    float start = 0, end = 1;

    bool clip(float low, float high) {
        if (first > last) {
            std::swap(first, last);
            std::swap(start, end);
        }
        if (!(high >= low && last >= low) || first > high) return false;
        if (first < low) {
            start = ClipCoordinate(start, end, double(low) - first, double(last) - first);
            first = low;
        }
        if (last > high) {
            end = ClipCoordinate(end, start, double(last) - high, double(last) - first);
            last = high;
        }
        return true;
    }
};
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
constexpr float reciprocal = 1.0e30f;
GuiFontVertex* LockQuad(GuiFontState& s, GuiFontGlyphContext& c, std::uint32_t& firstVertex) {
    if(!c.profilingStopped)StartCounter(c.lockCounter,c.clock);
    void* destination=nullptr;
    auto cursor=s.vertexCursor;
    if (cursor > 0x2000 - 4) {
        Buffer(s).Swap(s.vertexBuffer);cursor=0;s.vertexCursor=0;
    }
    const auto flags=(cursor?0x20u:0x10u)|0x0c;
    if(!Buffer(s).Lock(s.vertexBuffer,cursor*28,112,&destination,flags))DriverFailure(c,173);
    firstVertex = s.vertexCursor;
    s.vertexCursor=firstVertex+4;
    StopCounter(c.lockCounter,c.clock);
    if(!destination)throw GuiFontGlyphUnsafeInput("native null font vertex lock destination");

    return static_cast<GuiFontVertex*>(destination);
}
void DrawQuad(GuiFontGlyphContext& c, std::uint32_t firstVertex) {
    if(!c.profilingStopped)StartCounter(c.drawCounter,c.clock);
    Driver(c).Draw(c.drawing.driver,5,firstVertex,2);
    StopCounter(c.drawCounter,c.clock);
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
void DrawGuiFontTextureQuad(GuiFontState& s, GuiFontDrawState& draw, GuiFontGlyphContext& c,
    dagor_native::dx9::TextureResourceRecord* texture, float left, float top, float right, float bottom,
    float baseU, float baseV, float axisXU, float axisXV, float axisYU, float axisYV) {
    ClippedAxis x{left, right}, y{top, bottom};
    if (!x.clip(s.clipLeft, s.clipRight) || !y.clip(s.clipTop, s.clipBottom)) return;
    const float x0 = x.first * s.scaleX, x1 = x.last * s.scaleX;
    const float y0 = y.first * s.scaleY, y1 = y.last * s.scaleY;
    std::uint32_t firstVertex;
    auto* vertices = LockQuad(s, c, firstVertex);
    const auto vertex = [&](float px, float py, double u, double v) {
        return GuiFontVertex{px, py, 0, reciprocal, draw.vertexColor,
            float((baseU + u * axisXU) + v * axisYU),
            float((baseV + u * axisXV) + v * axisYV)};
    };
    vertices[0] = vertex(x0, y1, x.start, y.end);
    vertices[1] = vertex(x0, y0, x.start, y.start);
    vertices[2] = vertex(x1, y1, x.end, y.end);
    vertices[3] = vertex(x1, y0, x.end, y.start);
    UnlockGuiFontVertices(s, c);
    BindGuiFontTexture(draw, c.drawing, texture);
    DrawQuad(c, firstVertex);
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
    float u0=glyph.u0,u1=glyph.u1;
    float v0=glyph.v0,v1=glyph.v1;
    s.cursorX=Add(Add(s.cursorX,s.spacing),glyph.advance);
    if(left>s.pixelRight||right<s.pixelLeft||top>s.pixelBottom||bottom<s.pixelTop)return;
    if(left<s.pixelLeft){u0=ClipCoordinate(u0,u1,Sub(s.pixelLeft,left),Sub(right,left));left=s.pixelLeft;}
    if(right>s.pixelRight){u1=ClipCoordinate(u1,u0,Sub(right,s.pixelRight),Sub(right,left));right=s.pixelRight;}
    if(top<s.pixelTop){v0=ClipCoordinate(v0,v1,Sub(s.pixelTop,top),Sub(bottom,top));top=s.pixelTop;}
    if(bottom>s.pixelBottom){v1=ClipCoordinate(v1,v0,Sub(bottom,s.pixelBottom),Sub(bottom,top));bottom=s.pixelBottom;}

    std::uint32_t firstVertex;
    auto* vertices = LockQuad(s, c, firstVertex);
    const float x0 = float(left), x1 = float(right), y0 = float(top), y1 = float(bottom);
    vertices[0]={x0,y1,0,reciprocal,draw.vertexColor,u0,v1};
    vertices[1]={x0,y0,0,reciprocal,draw.vertexColor,u0,v0};
    vertices[2]={x1,y1,0,reciprocal,draw.vertexColor,u1,v1};
    vertices[3]={x1,y0,0,reciprocal,draw.vertexColor,u1,v0};
    UnlockGuiFontVertices(s,c);
    if(!s.selected||!s.selected->font.textures.data)
        throw GuiFontGlyphUnsafeInput("native null selected font texture array after unlock");
    auto* textures=reinterpret_cast<dagor_native::dx9::TextureResourceRecord**>(s.selected->font.textures.data);
    BindGuiFontTexture(draw,c.drawing,textures[glyph.atlas]);
    DrawQuad(c, firstVertex);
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
