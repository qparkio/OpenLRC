#include "GameGuiTextureQuad.h"
#include "integration/GameFoundationBridge.h"
#include <cstdarg>
#include <stdexcept>

namespace lrc::game {
namespace {
GameGuiTextureQuadServices* activeTextureQuads;
float *guiVideoScaleX,*guiVideoScaleY,*guiVideoClipLeft,*guiVideoClipRight,
    *guiVideoClipTop,*guiVideoClipBottom;
dagor_native::dx9::VertexBufferRecord** guiVideoVertexBuffer;
std::uint32_t *guiVideoVertexCursor,*guiVideoVertexColor;
std::uint8_t* guiVideoProfileStopped;
fonts::GuiFontCycleCounter *guiVideoDrawCounter,*guiVideoLockCounter;
dagor_native::dx9::InitializingDriver** guiVideoDriver;
const char guiVideoFontSource[]="../..\\prog/engine/core\\font.cpp";
const char guiVideoDriverError[]="Driver3d error:\n%s";
std::uint64_t __stdcall guiVideoSignedDivide(std::int64_t numerator,std::int64_t denominator) {
    //CRT007c2fd0 divides unsigned magnitudes and reapplies the sign. Preserve
    //the wrapped INT64_MIN/-1 quotient; denominator zero still faults.
    auto n=static_cast<std::uint64_t>(numerator);
    auto d=static_cast<std::uint64_t>(denominator);
    const bool negative=(numerator<0)!=(denominator<0);
    if(numerator<0)n=0u-n;
    if(denominator<0)d=0u-d;
    const auto quotient=n/d;
    return negative?0u-quotient:quotient;
}
void guiVideoUnlock() {
    auto& s=GameGuiTextureQuadServices::Required();
    fonts::UnlockGuiFontVertices(s.fonts,s.glyphs);
}
void __fastcall guiVideoBindTexture(dagor_native::dx9::TextureResourceRecord* texture) {
    auto& s=GameGuiTextureQuadServices::Required();
    fonts::BindGuiFontTexture(s.fontDraw,s.glyphs.drawing,texture);
}
void __fastcall guiVideoDiagnosticContext(const char* source,std::int32_t line) {
    GameGuiTextureQuadServices::Required().foundation.Diagnostics().SetContext(source,line);
}
void __cdecl guiVideoFatal(const char* format,...) {
    va_list arguments; va_start(arguments,format);
    GameGuiTextureQuadServices::Required().foundation.Diagnostics().VFatal(
        1,format,reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
#include "GameGuiTextureQuadKernels.inc"
}
GameGuiTextureQuadServices::GameGuiTextureQuadServices(GameFoundationBridge& f,
    fonts::GuiFontState& fonts,fonts::GuiFontDrawState& draw,fonts::GuiFontGlyphContext& glyphs)
    :foundation(f),fonts(fonts),fontDraw(draw),glyphs(glyphs) {}
GameGuiTextureQuadServices::~GameGuiTextureQuadServices(){Deactivate();}
void GameGuiTextureQuadServices::Activate() {
    if(activeTextureQuads&&activeTextureQuads!=this)
        throw std::logic_error("Font texture-quad adapter already composed");
    activeTextureQuads=this;
    guiVideoScaleX=&fonts.scaleX;guiVideoScaleY=&fonts.scaleY;
    guiVideoClipLeft=&fonts.clipLeft;guiVideoClipRight=&fonts.clipRight;
    guiVideoClipTop=&fonts.clipTop;guiVideoClipBottom=&fonts.clipBottom;
    guiVideoVertexBuffer=&fonts.vertexBuffer;guiVideoVertexCursor=&fonts.vertexCursor;
    guiVideoVertexColor=&fontDraw.vertexColor;guiVideoProfileStopped=&glyphs.profilingStopped;
    guiVideoDrawCounter=&glyphs.drawCounter;guiVideoLockCounter=&glyphs.lockCounter;
    guiVideoDriver=&glyphs.drawing.driver;
}
void GameGuiTextureQuadServices::Deactivate() noexcept {
    if(activeTextureQuads==this){
        activeTextureQuads=nullptr;
        guiVideoScaleX=guiVideoScaleY=guiVideoClipLeft=guiVideoClipRight=nullptr;
        guiVideoClipTop=guiVideoClipBottom=nullptr;
        guiVideoVertexBuffer=nullptr;guiVideoVertexCursor=guiVideoVertexColor=nullptr;
        guiVideoProfileStopped=nullptr;guiVideoDrawCounter=guiVideoLockCounter=nullptr;
        guiVideoDriver=nullptr;
    }
}
GameGuiTextureQuadServices& GameGuiTextureQuadServices::Required() {
    if(!activeTextureQuads)throw std::logic_error("Font texture-quad adapter must be composed");
    return *activeTextureQuads;
}
__declspec(naked) void __fastcall DrawGameFontTextureQuad(
    dagor_native::dx9::Texture2DRecord*,void*,float,float,float,float,float,float,float,float,float,float) {
    __asm JMP guiVideoTextureKernel
}
}
