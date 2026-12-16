#include "GuiFonts.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>

namespace lrc::fonts {
namespace {
const dagor_native::dx9::DriverMethods& Driver(GuiFontContext& c) {
    return *reinterpret_cast<const dagor_native::dx9::DriverMethods*>(c.textures.driver->methods);
}
// These small x87 kernels preserve the original extended intermediates,
// explicit single-precision stores, and current rounding-control bits.
std::int32_t RoundedPixel(float coordinate,float scale) {
#if defined(_MSC_VER) && defined(_M_IX86)
    float single;std::int32_t result;
    __asm {fld coordinate}
    __asm {fmul scale}
    __asm {fstp single}
    __asm {fld single}
    __asm {fistp result}
    return result;
#else
    const auto v=std::nearbyint(static_cast<float>(coordinate*scale));
    return std::isfinite(v)&&v>=-2147483648.0&&v<=2147483647.0?std::int32_t(v):INT32_MIN;
#endif
}
std::int32_t TruncatedSpacing(float coordinate,float scale) {
#if defined(_MSC_VER) && defined(_M_IX86)
    unsigned short saved,truncate;std::int32_t result;
    __asm {fld coordinate}
    __asm {fmul scale}
    __asm {fnstcw saved}
    truncate=saved|0x0c00;
    __asm {fldcw truncate}
    __asm {fistp result}
    __asm {fldcw saved}
    return result;
#else
    const auto v=std::trunc(static_cast<double>(coordinate)*scale);
    return std::isfinite(v)&&v>=-2147483648.0&&v<=2147483647.0?std::int32_t(v):INT32_MIN;
#endif
}
std::int32_t ScaledLineHeight(std::int32_t metric,float extra) {
#if defined(_MSC_VER) && defined(_M_IX86)
    float single;std::int32_t result;
    __asm {fild metric}
    __asm {fld1}
    __asm {fadd extra}
    __asm {fmulp st(1),st(0)}
    __asm {fstp single}
    __asm {fld single}
    __asm {fistp result}
    return result;
#else
    return RoundedPixel(static_cast<float>(metric),1.0f+extra);
#endif
}
void ViewportScale(GuiFontState& s,std::int32_t width,std::int32_t height) {
#if defined(_MSC_VER) && defined(_M_IX86)
    const float baseWidth=640,baseHeight=480;
    float x,y,ix,iy;
    __asm {fild width}
    __asm {fdiv baseWidth}
    __asm {fst x}
    __asm {fld1}
    __asm {fdivr st(1),st(0)}
    __asm {fxch st(1)}
    __asm {fstp ix}
    __asm {fild height}
    __asm {fdiv baseHeight}
    __asm {fst y}
    __asm {fdivp st(1),st(0)}
    __asm {fstp iy}
    s.scaleX=x;s.scaleY=y;s.inverseX=ix;s.inverseY=iy;
#else
    s.scaleX=float(double(width)/640);s.scaleY=float(double(height)/480);
    s.inverseX=float(640.0/width);s.inverseY=float(480.0/height);
#endif
}
float LogicalCursor(std::int32_t pixels,float inverse) {
#if defined(_MSC_VER) && defined(_M_IX86)
    float result;
    __asm {fild pixels}
    __asm {fmul inverse}
    __asm {fstp result}
    return result;
#else
    return static_cast<float>(static_cast<double>(pixels)*inverse);
#endif
}
ContainerAllocator& Strings(GuiFontContext& c) {
    if(!c.textures.allocators.currentStrings)
        throw BinaryFontUnsafeInput("native GUI font key has null String allocator");
    return *c.textures.allocators.currentStrings;
}
void FormatKey(foundation::StringBuffer& text,GuiFontContext& c,const char* format,std::int32_t index) {
    text.Assign(nullptr);
    if(text.Storage().count)foundation::StringPrintf(text,c.textures.format,100,format,index);
}
void AppendFont(GuiFontState& s,GuiFontContext& c) {
    auto& a=*s.fontAllocator;const auto old=s.fonts.count;
    if(old+1>s.fonts.capacity){
        const auto requested=std::uint32_t(std::max(old+1,s.fonts.capacity+8))*88;
        const auto fits=c.textures.allocationHasCapacity(c.textures.capacityContext,a,s.fonts.data,requested);
        a.getSize(a.context,s.fonts.data);
        if(fits)throw BinaryFontUnsafeInput("native GUI font append stores bool1 as data pointer");
        if(foundation::InsertRecords(s.fonts,a,old,1,88,nullptr,8)<0)
            throw BinaryFontUnsafeInput("native GUI font allocation failure reaches name write");
    }else ++s.fonts.count;
    ConstructTexturedFont(reinterpret_cast<GuiFontEntry*>(s.fonts.data)[old].font,c.textures.allocators);
}
bool SameName(const char* left,const char* right) {
    auto lower=[](unsigned char ch){return ch>='A'&&ch<='Z'?unsigned(ch+32):unsigned(ch);};
    for(;;++left,++right){const auto a=lower(static_cast<unsigned char>(*left));
        const auto b=lower(static_cast<unsigned char>(*right));if(a!=b)return false;if(!a)return true;}
}
}
void SetFontSpacing(GuiFontState& s,float value){s.spacing=TruncatedSpacing(value,s.scaleX);}
void SetFontSecondarySpacing(GuiFontState& s,float value){s.secondarySpacing=TruncatedSpacing(value,s.scaleX);}
void SetFontCursor(GuiFontState& s,float x,float y){s.cursorX=RoundedPixel(x,s.scaleX);s.cursorY=RoundedPixel(y,s.scaleY);}
float FontCursorX(const GuiFontState& s){return LogicalCursor(s.cursorX,s.inverseX);}
float FontCursorY(const GuiFontState& s){return LogicalCursor(s.cursorY,s.inverseY);}
void UpdateFontPixelClip(GuiFontState& s){
    s.pixelLeft=RoundedPixel(s.clipLeft,s.scaleX);s.pixelRight=RoundedPixel(s.clipRight,s.scaleX);
    s.pixelTop=RoundedPixel(s.clipTop,s.scaleY);s.pixelBottom=RoundedPixel(s.clipBottom,s.scaleY);
}
void SelectGuiFont(GuiFontState& s,std::int32_t index){
    if(index<0||index>=s.fonts.count)index=0;s.selectedIndex=index;
    s.selected=s.fonts.data?reinterpret_cast<GuiFontEntry*>(s.fonts.data)+index:nullptr;
    SetFontExtraScale(s,s.extraScale);
}
void SetFontExtraScale(GuiFontState& s,float value){
    s.extraScale=value;
    if(s.selected)s.lineHeight=ScaledLineHeight(std::int32_t(s.selected->font.metrics[4]),value);
}
std::int32_t FindGuiFont(const GuiFontState& s,const char* name){
    for(std::int32_t i=0;i<s.fonts.count;++i)
        if(SameName(reinterpret_cast<const GuiFontEntry*>(s.fonts.data)[i].name,name))return i;
    return -1;
}
void SetFontClip(GuiFontState& s,float left,float top,float right,float bottom){
    s.clipLeft=left;s.clipTop=top;s.clipRight=right;s.clipBottom=bottom;UpdateFontPixelClip(s);
}
void IntersectFontClip(GuiFontState& s,float left,float top,float right,float bottom){
    // Native JAE selects the new left/top on unordered comparison; JBE keeps
    // the previous right/bottom on unordered comparison. Preserve that bias.
    if(!(s.clipLeft>=left))s.clipLeft=left;
    if(!(s.clipTop>=top))s.clipTop=top;
    if(s.clipRight>right)s.clipRight=right;
    if(s.clipBottom>bottom)s.clipBottom=bottom;
    UpdateFontPixelClip(s);
}
void GetFontClip(const GuiFontState& s,float* left,float* top,float* right,float* bottom){
    *left=s.clipLeft;*top=s.clipTop;*right=s.clipRight;*bottom=s.clipBottom;
}
void ReleaseFontVertexBuffer(GuiFontState& s){
    if(s.vertexBuffer)static_cast<const dagor_native::dx9::BufferResourceMethods*>(s.vertexBuffer->vtableIdentity)->Release(s.vertexBuffer);
    s.vertexBuffer=nullptr;
}
void ShutdownGuiFonts(GuiFontState& s){
    for(std::int32_t i=0;i<s.fonts.count;++i)DestroyTexturedFont(reinterpret_cast<GuiFontEntry*>(s.fonts.data)[i].font);
    if(s.fonts.data)s.fontAllocator->release(s.fontAllocator->context,s.fonts.data);
    s.fonts={};s.selected=nullptr;ReleaseFontVertexBuffer(s);
}
void ResetFontClip(GuiFontState& s){SetFontClip(s,0,0,640,480);}
void CreateFontVertexBuffer(GuiFontState& s,GuiFontContext& c){
    s.vertexBuffer=Driver(c).CreateVertexBuffer(c.textures.driver,0x144,0x38000,0x60);
    if(!s.vertexBuffer){
        c.diagnostics.sourceContext(c.diagnostics.context,128);
        const auto* error=Driver(c).GetDriverDiagnostic(c.textures.driver);
        c.diagnostics.fatal(c.diagnostics.context,error);
    }
    s.vertexCursor=0;
}
void InitializeGuiFonts(GuiFontState& s,GuiFontContext& c,const foundation::IniReader& ini,const char*){
    CreateFontVertexBuffer(s,c);
    std::uint32_t width,height=480;
    Driver(c).RestoreBackbuffer(c.textures.driver);
    Driver(c).GetRenderTargetSize(c.textures.driver,&width,&height);
    for(std::int32_t slot=0;slot<20;++slot){
        const char* enabled;
        if(!slot){enabled=ini.GetString("font");if(enabled)ini.GetReal("fontsize",15);}
        else{
            {foundation::StringBuffer key(Strings(c));FormatKey(key,c,"font%d",slot);enabled=ini.GetString(key.CStr());}
            if(enabled){foundation::StringBuffer key(Strings(c));FormatKey(key,c,"font%dsize",slot);ini.GetReal(key.CStr(),15);}
        }
        if(!enabled)continue;
        const auto index=s.fonts.count;AppendFont(s,c);
        auto& entry=reinterpret_cast<GuiFontEntry*>(s.fonts.data)[index];std::memset(entry.name,0,sizeof entry.name);
        {
            foundation::StringBuffer key(Strings(c));FormatKey(key,c,"font%dname",slot);
            foundation::StringBuffer fallback(Strings(c));FormatKey(fallback,c,"%d",slot);
            const auto* name=ini.GetString(key.CStr(),fallback.CStr());
            for(std::size_t i=0;i<31&&name[i];++i)entry.name[i]=name[i];
        }
        entry.id=index;
        LoadFontTextures(entry.font,c.textures,"gui/system",std::int32_t(width),std::int32_t(height));
    }
    ViewportScale(s,std::int32_t(width),std::int32_t(height));
    s.extraScale=0;s.secondarySpacing=0;s.selectedIndex=0;s.selected=reinterpret_cast<GuiFontEntry*>(s.fonts.data);
    SetFontExtraScale(s,0);SetFontSpacing(s,0);ResetFontClip(s);
}
}
