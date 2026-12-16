#include "GuiFontMeasurement.h"
#include <algorithm>
#include <cfloat>
namespace lrc::fonts {
namespace {
std::int32_t Add(std::int32_t a,std::int32_t b){return std::int32_t(std::uint32_t(a)+std::uint32_t(b));}
std::int32_t Negate(std::int32_t a){return std::int32_t(0u-std::uint32_t(a));}
float PixelFloat(std::int32_t integer){
#if defined(_MSC_VER)&&defined(_M_IX86)
    float result;
    __asm{fild integer}
    __asm{fstp result}
    return result;
#else
    return float(integer);
#endif
}
float LogicalPixel(std::int32_t pixels,float inverse){
#if defined(_MSC_VER)&&defined(_M_IX86)
    float result;
    __asm{fild pixels}
    __asm{fmul inverse}
    __asm{fstp result}
    return result;
#else
    return float(double(pixels)*inverse);
#endif
}
float ScaleBound(float value,float inverse){
#if defined(_MSC_VER)&&defined(_M_IX86)
    float result;
    __asm{fld inverse}
    __asm{fld value}
    __asm{fmul st(0),st(1)}
    __asm{fstp result}
    __asm{fstp st(0)}
    return result;
#else
    return value*inverse;
#endif
}
const Glyph& Character(const GuiFontEntry& entry,std::uint32_t character){
    // Native callers supply a byte-addressable glyph table; glyph count is
    // not checked. This preserves the original low-byte character selection.
    return reinterpret_cast<const Glyph*>(entry.font.glyphs.data)[character&255];
}
void Include(FontBounds& box,const FontBounds& glyph){
    if(glyph.right<glyph.left||glyph.top>glyph.bottom)return;
    // The original JA/JB comparisons keep an unordered existing minimum but
    // replace an unordered maximum. Final scaling also quiets stored NaNs.
    if(box.left>glyph.left)box.left=glyph.left;
    if(!(box.right>=glyph.right))box.right=glyph.right;
    if(box.top>glyph.top)box.top=glyph.top;
    if(!(box.bottom>=glyph.bottom))box.bottom=glyph.bottom;
}
void ConvertBounds(const GuiFontState& state,FontBounds& box){
    box.left=ScaleBound(box.left,state.inverseX);box.right=ScaleBound(box.right,state.inverseX);
    box.top=ScaleBound(box.top,state.inverseY);box.bottom=ScaleBound(box.bottom,state.inverseY);
}
void AccumulateCharacter(const GuiFontState& state,const GuiFontEntry* entry,unsigned char character,
        std::int32_t& x,std::int32_t& y,FontBounds& box){
    if(character==10||character==13){x=state.secondarySpacing;if(character==10)y=Add(y,state.lineHeight);return;}
    const auto& glyph=Character(*entry,character);const bool hasTexture=glyph.atlas<entry->font.textures.count;
    const auto left=hasTexture?Add(x,glyph.x0):x;
    const auto top=Add(y,hasTexture?std::min<std::int32_t>(glyph.y0,0):Negate(std::int32_t(entry->font.metrics[2])));
    const auto right=Add(x,hasTexture?glyph.x1:glyph.advance);
    FontBounds rectangle{PixelFloat(left),PixelFloat(top),PixelFloat(right),PixelFloat(y)};
    x=Add(Add(x,state.spacing),glyph.advance);Include(box,rectangle);
}
}
void MeasureGuiGlyph(const GuiFontState& state,std::uint32_t character,FontBounds& out){
    const auto& entry=*state.selected;const auto& glyph=Character(entry,character);
    if(glyph.atlas<entry.font.textures.count){
        out.left=LogicalPixel(glyph.x0,state.inverseX);
        out.top=LogicalPixel(std::min<std::int32_t>(glyph.y0,0),state.inverseY);
        out.right=LogicalPixel(glyph.x1,state.inverseX);
    }else{
        out.left=0;out.top=LogicalPixel(Negate(std::int32_t(entry.font.metrics[2])),state.inverseY);
        out.right=LogicalPixel(glyph.advance,state.inverseX);
    }
    out.bottom=0;
}
void AccumulateGuiTextBounds(const GuiFontState& state,const char* text,FontBounds& out){
    const auto* entry=state.selected;
    if(!entry){out={FLT_MAX,FLT_MAX,-FLT_MAX,-FLT_MAX};return;}
    auto x=state.cursorX,y=state.cursorY;
    for(auto* p=reinterpret_cast<const unsigned char*>(text);*p;++p)AccumulateCharacter(state,entry,*p,x,y,out);
    ConvertBounds(state,out);
}
void AccumulateGuiTextBounds(const GuiFontState& state,const char* text,std::int32_t count,FontBounds& out){
    auto x=state.cursorX,y=state.cursorY;
    for(auto* p=reinterpret_cast<const unsigned char*>(text);count>0&&*p;--count,++p)
        AccumulateCharacter(state,state.selected,*p,x,y,out);
    ConvertBounds(state,out);
}
}
