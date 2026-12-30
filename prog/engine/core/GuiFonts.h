#pragma once
#include "RecoveredFontTextures.h"
#include "../recovery/foundation_ini.h"

namespace lrc::fonts {
struct GuiFontEntry {
    TexturedFont font;
    std::int32_t id;
    char name[32];
};
// Relocated 009A1410..009A1487. The cursor is integral screen pixels, while
// clipping bounds are logical coordinates followed by cached pixel bounds.
struct GuiFontState {
    std::int32_t spacing,secondarySpacing;
    float scaleX,scaleY,inverseX,inverseY;
    std::int32_t cursorX,cursorY;
    dagor_native::dx9::VertexBufferRecord* vertexBuffer;
    std::uint32_t vertexCursor;
    float clipLeft,clipTop,clipRight,clipBottom;
    std::int32_t pixelLeft,pixelTop,pixelRight,pixelBottom;
    GuiFontEntry* selected;
    std::int32_t lineHeight;
    RawStorage fonts;
    ContainerAllocator* fontAllocator;
    std::int32_t selectedIndex;
    float extraScale;
};
struct GuiFontDiagnostics {
    void* context;
    void (*sourceContext)(void*,std::int32_t line);
    void (*fatal)(void*,const char* driverError);
};
struct GuiFontContext {
    FontTextureContext& textures;
    GuiFontDiagnostics diagnostics;
};
#if INTPTR_MAX==INT32_MAX
static_assert(sizeof(GuiFontEntry)==88);
#endif

void SetGuiFontScale(GuiFontState&, std::int32_t width, std::int32_t height);
void SetFontSpacing(GuiFontState&,float); // 00693500; both spacings use scaleX
void SetFontSecondarySpacing(GuiFontState&,float); // 00693530
void SetFontCursor(GuiFontState&,float x,float y); // 00693560
float FontCursorX(const GuiFontState&); // 006935A8, float-consuming interface
float FontCursorY(const GuiFontState&); // 006935B8, float-consuming interface
void UpdateFontPixelClip(GuiFontState&); // 00693784
void SelectGuiFont(GuiFontState&,std::int32_t); // 00695DC8
void SetFontExtraScale(GuiFontState&,float); // 00695E08
std::int32_t FindGuiFont(const GuiFontState&,const char*); // 00695E48, initial C locale
void SetFontClip(GuiFontState&,float left,float top,float right,float bottom); // 00695EA4
void IntersectFontClip(GuiFontState&,float left,float top,float right,float bottom); // 00695ED4
void GetFontClip(const GuiFontState&,float* left,float* top,float* right,float* bottom); // 00695F54
void ShutdownGuiFonts(GuiFontState&); // 00695F7C
void ReleaseFontVertexBuffer(GuiFontState&); // 0069603C
void ResetFontClip(GuiFontState&); // 006961D8
void InitializeGuiFonts(GuiFontState&,GuiFontContext&,const foundation::IniReader& selectedSection,
    const char* codepage); // 00696200; codepage argument is unused in the native body
void CreateFontVertexBuffer(GuiFontState&,GuiFontContext&); // 006969B0
}
