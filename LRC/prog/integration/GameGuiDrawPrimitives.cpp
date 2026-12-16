#include "GameGuiDrawPrimitives.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameGuiDrawPrimitivesServices* activeGuiPrimitives = nullptr;
gui::GuiTextVertex* primitiveQuad;
std::uint32_t* primitiveColor;
std::int32_t* primitiveTexture;
std::uint8_t* primitiveBlendFlag;
gui::GuiTextRectangle* primitiveClip;
std::uint8_t* primitiveBoundsFlag;
gui::GuiTextRectangle* primitiveBounds;
gui::GuiTextPoint* primitiveTranslation;
gui::GuiTextPoint* primitiveReference;
gui::GuiTextPoint* primitiveUnit;
std::uint32_t* primitiveSwap;
void prepareGuiPrimitives() {
    auto& service = GameGuiDrawPrimitivesServices::Required();
    primitiveQuad = service.state.quad.data();
    primitiveColor = &service.state.draw.color;
    primitiveTexture = &service.state.draw.textureIndex;
    primitiveBlendFlag = &service.state.draw.textureNeedsBlending;
    primitiveClip = &service.state.clip;
    primitiveBoundsFlag = &service.state.boundsFlags;
    primitiveBounds = &service.state.bounds;
    primitiveTranslation = &service.translation;
    primitiveReference = &service.state.reference;
    primitiveUnit = &service.unitTextureCoordinate;
    primitiveSwap = &service.state.swapScratch;
}
void primitiveUpdateBlend() { //005cd3e0
    gui::UpdateGuiBlendMode(GameGuiDrawPrimitivesServices::Required().state.draw);
}
void __stdcall primitiveRectangle(float left, float top, float right, float bottom) {
    auto& service = GameGuiDrawPrimitivesServices::Required();
    gui::DrawGuiRectangle(service.state, service.drawing, left, top, right, bottom);
}
std::uint8_t __fastcall primitiveOverlap(const gui::GuiTextRectangle* clip, void*,
    const gui::GuiTextPoint* first, const gui::GuiTextPoint* second,
    const gui::GuiTextPoint* third, const gui::GuiTextPoint* fourth) { //005ced94,RET10
    return gui::GuiQuadBoundsOverlap(*clip, *first, *second, *third, *fourth);
}
//006122e8 is fastcall-like (ECX=draw state, EDX=bounds, four stack words) and ends in RET 0x10: the callee pops the
//stack words. The relocated kernels (quad/textured rectangle) depend on that, so this must be __stdcall, not __cdecl.
void __stdcall primitiveSubmit(gui::GuiTextVertex* vertices, std::int32_t count,
    std::int32_t* indices, std::int32_t triangles) { //006122e8,RET10
    auto& service = GameGuiDrawPrimitivesServices::Required();
    service.drawing.submit(service.drawing.context, service.state.draw,
        service.state.bounds, vertices, count, indices, triangles);
}
// BEGIN GAME GUI DRAW SOURCE KERNELS
const std::uint32_t primitiveLiteral_00901908 = 0x7f7fffffu;
const std::uint32_t primitiveLiteral_0090190c = 0xff7fffffu;
const std::uint32_t primitiveLiteral_00901910 = 0xbf800000u;
const std::uint32_t primitiveLiteral_00901914 = 0xbf000000u;
const std::uint32_t primitiveLiteral_00901918 = 0x40000000u;
const std::uint32_t primitiveLiteral_0090191c = 0x3f800000u;
const std::uint32_t primitiveLiteral_00901920 = 0xc0000000u;
const std::uint32_t primitiveLiteral_00901924 = 0x00000000u;
const std::uint32_t primitiveLiteral_00901928 = 0x3f000000u;
const std::uint32_t primitiveLiteral_00901930 = 0x7f7fffffu;
const std::uint32_t primitiveLiteral_00901934 = 0xff7fffffu;
const std::uint32_t primitiveLiteral_00901938 = 0xbf800000u;
const std::uint32_t primitiveLiteral_0090193c = 0xbf000000u;
const std::uint32_t primitiveLiteral_00901940 = 0x40000000u;
const std::uint32_t primitiveLiteral_00901944 = 0x3f800000u;
const std::uint32_t primitiveLiteral_00901948 = 0xc0000000u;
const std::uint32_t primitiveIndices[6] = {0x00000000u,0x00000002u,0x00000001u,0x00000002u,0x00000000u,0x00000003u};
void __fastcall primitiveTexturedRectangleKernel(const gui::GuiTextPoint*,const gui::GuiTextPoint*,float,float,float,float);
void __stdcall primitiveThickLineKernel(float,float,float,float,float);
void __fastcall primitiveQuadKernel(const gui::GuiTextPoint*,const gui::GuiTextPoint*,const gui::GuiTextPoint*,const gui::GuiTextPoint*,const gui::GuiTextPoint*,const gui::GuiTextPoint*,const gui::GuiTextPoint*,const gui::GuiTextPoint*);
__declspec(naked) void __fastcall primitiveTexturedRectangleKernel(const gui::GuiTextPoint*,const gui::GuiTextPoint*,float,float,float,float) { //005ce0cc
    __asm {
    primitiveTexturedRectangleKernel_005ce0cc:
        PUSH esi
    primitiveTexturedRectangleKernel_005ce0cd:
        SUB esp, 0x2c
    primitiveTexturedRectangleKernel_005ce0d0:
        MOV eax, edx
    primitiveTexturedRectangleKernel_005ce0d2:
        PUSH eax
        MOV eax, dword ptr [primitiveTexture]
        MOV esi, dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce0d8:
        CMP esi, -1
    primitiveTexturedRectangleKernel_005ce0db:
        JE primitiveTexturedRectangleKernel_005ce66e
    primitiveTexturedRectangleKernel_005ce0e1:
        PUSH eax
        MOV eax, dword ptr [primitiveTranslation]
        FLD dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce0e7:
        MOV edx, dword ptr [ecx]
    primitiveTexturedRectangleKernel_005ce0e9:
        FLD dword ptr [esp + 0x34]
    primitiveTexturedRectangleKernel_005ce0ed:
        FADD st(0), st(1)
    primitiveTexturedRectangleKernel_005ce0ef:
        PUSH eax
        MOV eax, dword ptr [primitiveTranslation]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce0f5:
        FLD dword ptr [esp + 0x38]
    primitiveTexturedRectangleKernel_005ce0f9:
        FADD st(0), st(1)
    primitiveTexturedRectangleKernel_005ce0fb:
        FLD st(0)
    primitiveTexturedRectangleKernel_005ce0fd:
        FXCH st(3)
    primitiveTexturedRectangleKernel_005ce0ff:
        FST dword ptr [esp + 8]
    primitiveTexturedRectangleKernel_005ce103:
        FXCH st(4)
    primitiveTexturedRectangleKernel_005ce105:
        FADD dword ptr [esp + 0x3c]
    primitiveTexturedRectangleKernel_005ce109:
        FXCH st(2)
    primitiveTexturedRectangleKernel_005ce10b:
        FADD dword ptr [esp + 0x40]
    primitiveTexturedRectangleKernel_005ce10f:
        FLD dword ptr [ecx]
    primitiveTexturedRectangleKernel_005ce111:
        FLD dword ptr [ecx + 4]
    primitiveTexturedRectangleKernel_005ce114:
        MOV ecx, dword ptr [ecx + 4]
    primitiveTexturedRectangleKernel_005ce117:
        FST dword ptr [esp]
    primitiveTexturedRectangleKernel_005ce11a:
        FSTP dword ptr [esp + 4]
    primitiveTexturedRectangleKernel_005ce11e:
        FLD dword ptr [eax]
    primitiveTexturedRectangleKernel_005ce120:
        FLD dword ptr [eax + 4]
    primitiveTexturedRectangleKernel_005ce123:
        FXCH st(7)
    primitiveTexturedRectangleKernel_005ce125:
        FCOM st(5)
    primitiveTexturedRectangleKernel_005ce127:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce129:
        SAHF
    primitiveTexturedRectangleKernel_005ce12a:
        JBE primitiveTexturedRectangleKernel_005ce13e
    primitiveTexturedRectangleKernel_005ce12c:
        FXCH st(5)
    primitiveTexturedRectangleKernel_005ce12e:
        FSTP dword ptr [esp + 8]
    primitiveTexturedRectangleKernel_005ce132:
        PUSH eax
        MOV eax, dword ptr [primitiveSwap]
        MOV dword ptr [eax], edx
        POP eax
    primitiveTexturedRectangleKernel_005ce138:
        FLD st(1)
    primitiveTexturedRectangleKernel_005ce13a:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce13c:
        FXCH st(2)
    primitiveTexturedRectangleKernel_005ce13e:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce140:
        FXCH st(3)
    primitiveTexturedRectangleKernel_005ce142:
        FCOM st(2)
    primitiveTexturedRectangleKernel_005ce144:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce146:
        SAHF
    primitiveTexturedRectangleKernel_005ce147:
        JBE primitiveTexturedRectangleKernel_005ce162
    primitiveTexturedRectangleKernel_005ce149:
        FSTP st(5)
    primitiveTexturedRectangleKernel_005ce14b:
        FLD st(4)
    primitiveTexturedRectangleKernel_005ce14d:
        PUSH eax
        MOV eax, dword ptr [primitiveSwap]
        MOV dword ptr [eax], ecx
        POP eax
    primitiveTexturedRectangleKernel_005ce153:
        FXCH st(6)
    primitiveTexturedRectangleKernel_005ce155:
        FSTP dword ptr [esp + 4]
    primitiveTexturedRectangleKernel_005ce159:
        FLD dword ptr [esp]
    primitiveTexturedRectangleKernel_005ce15c:
        FXCH st(6)
    primitiveTexturedRectangleKernel_005ce15e:
        FXCH st(2)
    primitiveTexturedRectangleKernel_005ce160:
        FXCH st(5)
    primitiveTexturedRectangleKernel_005ce162:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce164:
        FXCH st(3)
    primitiveTexturedRectangleKernel_005ce166:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FCOM dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce16c:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce16e:
        SAHF
    primitiveTexturedRectangleKernel_005ce16f:
        JB primitiveTexturedRectangleKernel_005ce1a5
    primitiveTexturedRectangleKernel_005ce171:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce173:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FCOM dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce179:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce17b:
        SAHF
    primitiveTexturedRectangleKernel_005ce17c:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce17e:
        JB primitiveTexturedRectangleKernel_005ce1a5
    primitiveTexturedRectangleKernel_005ce180:
        FLD dword ptr [esp + 8]
    primitiveTexturedRectangleKernel_005ce184:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FCOMP dword ptr [eax + 0x8]
        POP eax
    primitiveTexturedRectangleKernel_005ce18a:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce18c:
        SAHF
    primitiveTexturedRectangleKernel_005ce18d:
        JA primitiveTexturedRectangleKernel_005ce1a5
    primitiveTexturedRectangleKernel_005ce18f:
        FXCH st(4)
    primitiveTexturedRectangleKernel_005ce191:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FCOM dword ptr [eax + 0xc]
        POP eax
    primitiveTexturedRectangleKernel_005ce197:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce199:
        SAHF
    primitiveTexturedRectangleKernel_005ce19a:
        FXCH st(4)
    primitiveTexturedRectangleKernel_005ce19c:
        JA primitiveTexturedRectangleKernel_005ce1a5
    primitiveTexturedRectangleKernel_005ce19e:
        MOV eax, 1
    primitiveTexturedRectangleKernel_005ce1a3:
        JMP primitiveTexturedRectangleKernel_005ce1a7
    primitiveTexturedRectangleKernel_005ce1a5:
        XOR eax, eax
    primitiveTexturedRectangleKernel_005ce1a7:
        TEST eax, eax
    primitiveTexturedRectangleKernel_005ce1a9:
        JNE primitiveTexturedRectangleKernel_005ce1be
    primitiveTexturedRectangleKernel_005ce1ab:
        FSTP st(5)
    primitiveTexturedRectangleKernel_005ce1ad:
        FSTP st(1)
    primitiveTexturedRectangleKernel_005ce1af:
        FSTP st(1)
    primitiveTexturedRectangleKernel_005ce1b1:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce1b3:
        FSTP st(1)
    primitiveTexturedRectangleKernel_005ce1b5:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce1b7:
        ADD esp, 0x2c
    primitiveTexturedRectangleKernel_005ce1ba:
        POP esi
    primitiveTexturedRectangleKernel_005ce1bb:
        RET 0x10
    primitiveTexturedRectangleKernel_005ce1be:
        PUSH eax
        MOV eax, dword ptr [primitiveColor]
        MOV edx, dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce1c4:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        MOV dword ptr [eax + 0x44], edx
        POP eax
    primitiveTexturedRectangleKernel_005ce1ca:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        MOV dword ptr [eax + 0x30], edx
        POP eax
    primitiveTexturedRectangleKernel_005ce1d0:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        MOV dword ptr [eax + 0x1c], edx
        POP eax
    primitiveTexturedRectangleKernel_005ce1d6:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        MOV dword ptr [eax + 0x8], edx
        POP eax
    primitiveTexturedRectangleKernel_005ce1dc:
        FLD dword ptr [esp + 8]
    primitiveTexturedRectangleKernel_005ce1e0:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FST dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce1e6:
        FXCH st(5)
    primitiveTexturedRectangleKernel_005ce1e8:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FST dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce1ee:
        FXCH st(4)
    primitiveTexturedRectangleKernel_005ce1f0:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FST dword ptr [eax + 0xc]
        POP eax
    primitiveTexturedRectangleKernel_005ce1f6:
        FLD dword ptr [esp + 4]
    primitiveTexturedRectangleKernel_005ce1fa:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FST dword ptr [eax + 0x10]
        POP eax
    primitiveTexturedRectangleKernel_005ce200:
        FXCH st(6)
    primitiveTexturedRectangleKernel_005ce202:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x14]
        POP eax
    primitiveTexturedRectangleKernel_005ce208:
        FXCH st(2)
    primitiveTexturedRectangleKernel_005ce20a:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FST dword ptr [eax + 0x18]
        POP eax
    primitiveTexturedRectangleKernel_005ce210:
        FXCH st(2)
    primitiveTexturedRectangleKernel_005ce212:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x20]
        POP eax
    primitiveTexturedRectangleKernel_005ce218:
        FXCH st(5)
    primitiveTexturedRectangleKernel_005ce21a:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FST dword ptr [eax + 0x24]
        POP eax
    primitiveTexturedRectangleKernel_005ce220:
        FXCH st(5)
    primitiveTexturedRectangleKernel_005ce222:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FST dword ptr [eax + 0x28]
        POP eax
    primitiveTexturedRectangleKernel_005ce228:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce22a:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x2c]
        POP eax
    primitiveTexturedRectangleKernel_005ce230:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce232:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FST dword ptr [eax + 0x34]
        POP eax
    primitiveTexturedRectangleKernel_005ce238:
        FXCH st(4)
    primitiveTexturedRectangleKernel_005ce23a:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x38]
        POP eax
    primitiveTexturedRectangleKernel_005ce240:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x3c]
        POP eax
    primitiveTexturedRectangleKernel_005ce246:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x40]
        POP eax
    primitiveTexturedRectangleKernel_005ce24c:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce24e:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x48]
        POP eax
    primitiveTexturedRectangleKernel_005ce254:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x4c]
        POP eax
    primitiveTexturedRectangleKernel_005ce25a:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x8]
        POP eax
    primitiveTexturedRectangleKernel_005ce260:
        PUSH eax
        MOV eax, dword ptr [primitiveReference]
        FCOM dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce266:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce268:
        SAHF
    primitiveTexturedRectangleKernel_005ce269:
        JE primitiveTexturedRectangleKernel_005ce64f
    primitiveTexturedRectangleKernel_005ce26f:
        XOR eax, eax
    primitiveTexturedRectangleKernel_005ce271:
        TEST eax, eax
    primitiveTexturedRectangleKernel_005ce273:
        JNE primitiveTexturedRectangleKernel_005ce27b
    primitiveTexturedRectangleKernel_005ce275:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce277:
        XOR eax, eax
    primitiveTexturedRectangleKernel_005ce279:
        JMP primitiveTexturedRectangleKernel_005ce299
    primitiveTexturedRectangleKernel_005ce27b:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FCOMP dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce281:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce283:
        SAHF
    primitiveTexturedRectangleKernel_005ce284:
        JE primitiveTexturedRectangleKernel_005ce630
    primitiveTexturedRectangleKernel_005ce28a:
        XOR eax, eax
    primitiveTexturedRectangleKernel_005ce28c:
        TEST eax, eax
    primitiveTexturedRectangleKernel_005ce28e:
        JE primitiveTexturedRectangleKernel_005ce297
    primitiveTexturedRectangleKernel_005ce290:
        MOV eax, 1
    primitiveTexturedRectangleKernel_005ce295:
        JMP primitiveTexturedRectangleKernel_005ce299
    primitiveTexturedRectangleKernel_005ce297:
        XOR eax, eax
    primitiveTexturedRectangleKernel_005ce299:
        TEST eax, eax
    primitiveTexturedRectangleKernel_005ce29b:
        JNE primitiveTexturedRectangleKernel_005ce629
    primitiveTexturedRectangleKernel_005ce2a1:
        PUSH ecx
        MOV ecx, dword ptr [primitiveBoundsFlag]
        MOVZX eax, byte ptr [ecx]
        POP ecx
    primitiveTexturedRectangleKernel_005ce2a8:
        TEST al, 1
    primitiveTexturedRectangleKernel_005ce2aa:
        JE primitiveTexturedRectangleKernel_005ce2bf
    primitiveTexturedRectangleKernel_005ce2ac:
        FLD dword ptr [primitiveLiteral_00901908]
    primitiveTexturedRectangleKernel_005ce2b2:
        MOV eax, dword ptr [primitiveBounds]
        LEA eax, [eax + 0x8]
    primitiveTexturedRectangleKernel_005ce2b7:
        FLD dword ptr [primitiveLiteral_0090190c]
    primitiveTexturedRectangleKernel_005ce2bd:
        JMP primitiveTexturedRectangleKernel_005ce315
    primitiveTexturedRectangleKernel_005ce2bf:
        OR eax, 0xffffff01
    primitiveTexturedRectangleKernel_005ce2c4:
        MOV edx, 0xff7fffff
    primitiveTexturedRectangleKernel_005ce2c9:
        PUSH eax
        MOV eax, dword ptr [primitiveBoundsFlag]
        MOV byte ptr [eax], al
        POP eax
    primitiveTexturedRectangleKernel_005ce2ce:
        MOV eax, 0x7f7fffff
    primitiveTexturedRectangleKernel_005ce2d3:
        FLD dword ptr [primitiveLiteral_00901908]
    primitiveTexturedRectangleKernel_005ce2d9:
        MOV dword ptr [esp + 0x14], eax
    primitiveTexturedRectangleKernel_005ce2dd:
        MOV dword ptr [esp + 0x18], eax
    primitiveTexturedRectangleKernel_005ce2e1:
        MOV eax, dword ptr [primitiveBounds]
        LEA eax, [eax + 0x8]
    primitiveTexturedRectangleKernel_005ce2e6:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        MOV dword ptr [eax], 0x7f7fffff
        POP eax
    primitiveTexturedRectangleKernel_005ce2f0:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        MOV dword ptr [eax + 0x4], 0x7f7fffff
        POP eax
    primitiveTexturedRectangleKernel_005ce2fa:
        FLD dword ptr [primitiveLiteral_0090190c]
    primitiveTexturedRectangleKernel_005ce300:
        MOV dword ptr [esp + 0xc], edx
    primitiveTexturedRectangleKernel_005ce304:
        MOV dword ptr [esp + 0x10], edx
    primitiveTexturedRectangleKernel_005ce308:
        MOV dword ptr [eax], 0xff7fffff
    primitiveTexturedRectangleKernel_005ce30e:
        MOV dword ptr [eax + 4], 0xff7fffff
    primitiveTexturedRectangleKernel_005ce315:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce317:
        FST dword ptr [esp + 0x24]
    primitiveTexturedRectangleKernel_005ce31b:
        MOV edx, dword ptr [esp + 0x24]
    primitiveTexturedRectangleKernel_005ce31f:
        FST dword ptr [esp + 0x28]
    primitiveTexturedRectangleKernel_005ce323:
        MOV ecx, dword ptr [esp + 0x28]
    primitiveTexturedRectangleKernel_005ce327:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        MOV dword ptr [eax], edx
        POP eax
    primitiveTexturedRectangleKernel_005ce32d:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        MOV dword ptr [eax + 0x4], ecx
        POP eax
    primitiveTexturedRectangleKernel_005ce333:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce335:
        FST dword ptr [esp + 0x1c]
    primitiveTexturedRectangleKernel_005ce339:
        MOV esi, dword ptr [esp + 0x1c]
    primitiveTexturedRectangleKernel_005ce33d:
        FSTP dword ptr [esp + 0x20]
    primitiveTexturedRectangleKernel_005ce341:
        MOV edx, dword ptr [esp + 0x20]
    primitiveTexturedRectangleKernel_005ce345:
        MOV dword ptr [eax], esi
    primitiveTexturedRectangleKernel_005ce347:
        MOV dword ptr [eax + 4], edx
    primitiveTexturedRectangleKernel_005ce34a:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce350:
        FCOM st(1)
    primitiveTexturedRectangleKernel_005ce352:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce354:
        SAHF
    primitiveTexturedRectangleKernel_005ce355:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce357:
        JB primitiveTexturedRectangleKernel_005ce35b
    primitiveTexturedRectangleKernel_005ce359:
        FST st(1)
    primitiveTexturedRectangleKernel_005ce35b:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce361:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        FLD dword ptr [eax + 0x8]
        POP eax
    primitiveTexturedRectangleKernel_005ce367:
        FCOM st(1)
    primitiveTexturedRectangleKernel_005ce369:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce36b:
        SAHF
    primitiveTexturedRectangleKernel_005ce36c:
        JB primitiveTexturedRectangleKernel_005ce370
    primitiveTexturedRectangleKernel_005ce36e:
        FST st(1)
    primitiveTexturedRectangleKernel_005ce370:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce372:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce378:
        FCOM st(2)
    primitiveTexturedRectangleKernel_005ce37a:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce37c:
        SAHF
    primitiveTexturedRectangleKernel_005ce37d:
        FXCH st(2)
    primitiveTexturedRectangleKernel_005ce37f:
        JB primitiveTexturedRectangleKernel_005ce383
    primitiveTexturedRectangleKernel_005ce381:
        FST st(2)
    primitiveTexturedRectangleKernel_005ce383:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce385:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce38b:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        FLD dword ptr [eax + 0xc]
        POP eax
    primitiveTexturedRectangleKernel_005ce391:
        FCOM st(1)
    primitiveTexturedRectangleKernel_005ce393:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce395:
        SAHF
    primitiveTexturedRectangleKernel_005ce396:
        JB primitiveTexturedRectangleKernel_005ce39a
    primitiveTexturedRectangleKernel_005ce398:
        FST st(1)
    primitiveTexturedRectangleKernel_005ce39a:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce39c:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce3a2:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x8]
        POP eax
    primitiveTexturedRectangleKernel_005ce3a8:
        FSUB st(0), st(1)
    primitiveTexturedRectangleKernel_005ce3aa:
        FLD dword ptr [primitiveLiteral_00901914]
    primitiveTexturedRectangleKernel_005ce3b0:
        FSUBR st(2), st(0)
    primitiveTexturedRectangleKernel_005ce3b2:
        FXCH st(2)
    primitiveTexturedRectangleKernel_005ce3b4:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce3ba:
        FDIVRP st(1), st(0)
    primitiveTexturedRectangleKernel_005ce3bc:
        FMUL dword ptr [primitiveLiteral_00901918]
    primitiveTexturedRectangleKernel_005ce3c2:
        FADD dword ptr [primitiveLiteral_00901910]
    primitiveTexturedRectangleKernel_005ce3c8:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce3ce:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce3d4:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0xc]
        POP eax
    primitiveTexturedRectangleKernel_005ce3da:
        FSUB st(0), st(1)
    primitiveTexturedRectangleKernel_005ce3dc:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce3de:
        FSUBR st(0), st(2)
    primitiveTexturedRectangleKernel_005ce3e0:
        FLD dword ptr [primitiveLiteral_0090191c]
    primitiveTexturedRectangleKernel_005ce3e6:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce3e8:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce3ee:
        FDIVRP st(2), st(0)
    primitiveTexturedRectangleKernel_005ce3f0:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce3f2:
        FMUL dword ptr [primitiveLiteral_00901920]
    primitiveTexturedRectangleKernel_005ce3f8:
        FADD st(0), st(1)
    primitiveTexturedRectangleKernel_005ce3fa:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce400:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x14]
        POP eax
    primitiveTexturedRectangleKernel_005ce406:
        FCOM st(6)
    primitiveTexturedRectangleKernel_005ce408:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce40a:
        SAHF
    primitiveTexturedRectangleKernel_005ce40b:
        FXCH st(6)
    primitiveTexturedRectangleKernel_005ce40d:
        JB primitiveTexturedRectangleKernel_005ce411
    primitiveTexturedRectangleKernel_005ce40f:
        FST st(6)
    primitiveTexturedRectangleKernel_005ce411:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce413:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x14]
        POP eax
    primitiveTexturedRectangleKernel_005ce419:
        FCOM st(4)
    primitiveTexturedRectangleKernel_005ce41b:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce41d:
        SAHF
    primitiveTexturedRectangleKernel_005ce41e:
        FXCH st(4)
    primitiveTexturedRectangleKernel_005ce420:
        JA primitiveTexturedRectangleKernel_005ce424
    primitiveTexturedRectangleKernel_005ce422:
        FST st(4)
    primitiveTexturedRectangleKernel_005ce424:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce426:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x18]
        POP eax
    primitiveTexturedRectangleKernel_005ce42c:
        FCOM st(5)
    primitiveTexturedRectangleKernel_005ce42e:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce430:
        SAHF
    primitiveTexturedRectangleKernel_005ce431:
        FXCH st(5)
    primitiveTexturedRectangleKernel_005ce433:
        JB primitiveTexturedRectangleKernel_005ce437
    primitiveTexturedRectangleKernel_005ce435:
        FST st(5)
    primitiveTexturedRectangleKernel_005ce437:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce439:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x18]
        POP eax
    primitiveTexturedRectangleKernel_005ce43f:
        FCOM st(3)
    primitiveTexturedRectangleKernel_005ce441:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce443:
        SAHF
    primitiveTexturedRectangleKernel_005ce444:
        FXCH st(3)
    primitiveTexturedRectangleKernel_005ce446:
        JA primitiveTexturedRectangleKernel_005ce44a
    primitiveTexturedRectangleKernel_005ce448:
        FST st(3)
    primitiveTexturedRectangleKernel_005ce44a:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce44c:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce452:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x8]
        POP eax
    primitiveTexturedRectangleKernel_005ce458:
        FSUB st(0), st(1)
    primitiveTexturedRectangleKernel_005ce45a:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce45c:
        FSUBR st(0), st(3)
    primitiveTexturedRectangleKernel_005ce45e:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x14]
        POP eax
    primitiveTexturedRectangleKernel_005ce464:
        FDIVRP st(1), st(0)
    primitiveTexturedRectangleKernel_005ce466:
        FMUL dword ptr [primitiveLiteral_00901918]
    primitiveTexturedRectangleKernel_005ce46c:
        FADD dword ptr [primitiveLiteral_00901910]
    primitiveTexturedRectangleKernel_005ce472:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x14]
        POP eax
    primitiveTexturedRectangleKernel_005ce478:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0xc]
        POP eax
    primitiveTexturedRectangleKernel_005ce47e:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce484:
        FSUB st(1), st(0)
    primitiveTexturedRectangleKernel_005ce486:
        FSUBR st(0), st(3)
    primitiveTexturedRectangleKernel_005ce488:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x18]
        POP eax
    primitiveTexturedRectangleKernel_005ce48e:
        FDIVRP st(1), st(0)
    primitiveTexturedRectangleKernel_005ce490:
        FLD dword ptr [primitiveLiteral_00901920]
    primitiveTexturedRectangleKernel_005ce496:
        FMUL st(1), st(0)
    primitiveTexturedRectangleKernel_005ce498:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce49a:
        FADD st(0), st(2)
    primitiveTexturedRectangleKernel_005ce49c:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x18]
        POP eax
    primitiveTexturedRectangleKernel_005ce4a2:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x28]
        POP eax
    primitiveTexturedRectangleKernel_005ce4a8:
        FCOM st(7)
    primitiveTexturedRectangleKernel_005ce4aa:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce4ac:
        SAHF
    primitiveTexturedRectangleKernel_005ce4ad:
        FXCH st(7)
    primitiveTexturedRectangleKernel_005ce4af:
        JB primitiveTexturedRectangleKernel_005ce4b3
    primitiveTexturedRectangleKernel_005ce4b1:
        FST st(7)
    primitiveTexturedRectangleKernel_005ce4b3:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce4b5:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x28]
        POP eax
    primitiveTexturedRectangleKernel_005ce4bb:
        FCOM st(5)
    primitiveTexturedRectangleKernel_005ce4bd:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce4bf:
        SAHF
    primitiveTexturedRectangleKernel_005ce4c0:
        FXCH st(5)
    primitiveTexturedRectangleKernel_005ce4c2:
        JA primitiveTexturedRectangleKernel_005ce4c6
    primitiveTexturedRectangleKernel_005ce4c4:
        FST st(5)
    primitiveTexturedRectangleKernel_005ce4c6:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce4c8:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x2c]
        POP eax
    primitiveTexturedRectangleKernel_005ce4ce:
        FCOM st(6)
    primitiveTexturedRectangleKernel_005ce4d0:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce4d2:
        SAHF
    primitiveTexturedRectangleKernel_005ce4d3:
        FXCH st(6)
    primitiveTexturedRectangleKernel_005ce4d5:
        JB primitiveTexturedRectangleKernel_005ce4d9
    primitiveTexturedRectangleKernel_005ce4d7:
        FST st(6)
    primitiveTexturedRectangleKernel_005ce4d9:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce4db:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x2c]
        POP eax
    primitiveTexturedRectangleKernel_005ce4e1:
        FCOM st(4)
    primitiveTexturedRectangleKernel_005ce4e3:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce4e5:
        SAHF
    primitiveTexturedRectangleKernel_005ce4e6:
        FXCH st(4)
    primitiveTexturedRectangleKernel_005ce4e8:
        JA primitiveTexturedRectangleKernel_005ce4ec
    primitiveTexturedRectangleKernel_005ce4ea:
        FST st(4)
    primitiveTexturedRectangleKernel_005ce4ec:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce4ee:
        FXCH st(3)
    primitiveTexturedRectangleKernel_005ce4f0:
        FSTP dword ptr [esp + 8]
    primitiveTexturedRectangleKernel_005ce4f4:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x8]
        POP eax
    primitiveTexturedRectangleKernel_005ce4fa:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce500:
        FSUB st(1), st(0)
    primitiveTexturedRectangleKernel_005ce502:
        FSUBR st(0), st(3)
    primitiveTexturedRectangleKernel_005ce504:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x28]
        POP eax
    primitiveTexturedRectangleKernel_005ce50a:
        FDIVRP st(1), st(0)
    primitiveTexturedRectangleKernel_005ce50c:
        FMUL dword ptr [primitiveLiteral_00901918]
    primitiveTexturedRectangleKernel_005ce512:
        FADD dword ptr [primitiveLiteral_00901910]
    primitiveTexturedRectangleKernel_005ce518:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x28]
        POP eax
    primitiveTexturedRectangleKernel_005ce51e:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce524:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0xc]
        POP eax
    primitiveTexturedRectangleKernel_005ce52a:
        FSUB st(0), st(1)
    primitiveTexturedRectangleKernel_005ce52c:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce52e:
        FSUBR st(0), st(3)
    primitiveTexturedRectangleKernel_005ce530:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x2c]
        POP eax
    primitiveTexturedRectangleKernel_005ce536:
        FDIVRP st(1), st(0)
    primitiveTexturedRectangleKernel_005ce538:
        FMULP st(3), st(0)
    primitiveTexturedRectangleKernel_005ce53a:
        FADD st(2), st(0)
    primitiveTexturedRectangleKernel_005ce53c:
        FXCH st(2)
    primitiveTexturedRectangleKernel_005ce53e:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x2c]
        POP eax
    primitiveTexturedRectangleKernel_005ce544:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x3c]
        POP eax
    primitiveTexturedRectangleKernel_005ce54a:
        FLD dword ptr [esp + 8]
    primitiveTexturedRectangleKernel_005ce54e:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce550:
        FCOM st(6)
    primitiveTexturedRectangleKernel_005ce552:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce554:
        SAHF
    primitiveTexturedRectangleKernel_005ce555:
        MOV ecx, dword ptr [primitiveTexture]
    primitiveTexturedRectangleKernel_005ce55a:
        FXCH st(6)
    primitiveTexturedRectangleKernel_005ce55c:
        JB primitiveTexturedRectangleKernel_005ce560
    primitiveTexturedRectangleKernel_005ce55e:
        FST st(6)
    primitiveTexturedRectangleKernel_005ce560:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce562:
        MOV edx, dword ptr [primitiveBounds]
    primitiveTexturedRectangleKernel_005ce567:
        FXCH st(5)
    primitiveTexturedRectangleKernel_005ce569:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        FSTP dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce56f:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x3c]
        POP eax
    primitiveTexturedRectangleKernel_005ce575:
        FCOM st(3)
    primitiveTexturedRectangleKernel_005ce577:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce579:
        SAHF
    primitiveTexturedRectangleKernel_005ce57a:
        FXCH st(3)
    primitiveTexturedRectangleKernel_005ce57c:
        JA primitiveTexturedRectangleKernel_005ce580
    primitiveTexturedRectangleKernel_005ce57e:
        FST st(3)
    primitiveTexturedRectangleKernel_005ce580:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce582:
        FXCH st(2)
    primitiveTexturedRectangleKernel_005ce584:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        FSTP dword ptr [eax + 0x8]
        POP eax
    primitiveTexturedRectangleKernel_005ce58a:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x40]
        POP eax
    primitiveTexturedRectangleKernel_005ce590:
        FCOM st(3)
    primitiveTexturedRectangleKernel_005ce592:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce594:
        SAHF
    primitiveTexturedRectangleKernel_005ce595:
        FXCH st(3)
    primitiveTexturedRectangleKernel_005ce597:
        JB primitiveTexturedRectangleKernel_005ce59b
    primitiveTexturedRectangleKernel_005ce599:
        FST st(3)
    primitiveTexturedRectangleKernel_005ce59b:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce59d:
        FXCH st(2)
    primitiveTexturedRectangleKernel_005ce59f:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        FSTP dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce5a5:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x40]
        POP eax
    primitiveTexturedRectangleKernel_005ce5ab:
        FCOM st(3)
    primitiveTexturedRectangleKernel_005ce5ad:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce5af:
        SAHF
    primitiveTexturedRectangleKernel_005ce5b0:
        FXCH st(3)
    primitiveTexturedRectangleKernel_005ce5b2:
        JA primitiveTexturedRectangleKernel_005ce5b6
    primitiveTexturedRectangleKernel_005ce5b4:
        FST st(3)
    primitiveTexturedRectangleKernel_005ce5b6:
        FSTP st(0)
    primitiveTexturedRectangleKernel_005ce5b8:
        FXCH st(2)
    primitiveTexturedRectangleKernel_005ce5ba:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        FSTP dword ptr [eax + 0xc]
        POP eax
    primitiveTexturedRectangleKernel_005ce5c0:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax]
        POP eax
    primitiveTexturedRectangleKernel_005ce5c6:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x8]
        POP eax
    primitiveTexturedRectangleKernel_005ce5cc:
        FSUB st(0), st(1)
    primitiveTexturedRectangleKernel_005ce5ce:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce5d0:
        FSUBR st(0), st(3)
    primitiveTexturedRectangleKernel_005ce5d2:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x3c]
        POP eax
    primitiveTexturedRectangleKernel_005ce5d8:
        FDIVRP st(1), st(0)
    primitiveTexturedRectangleKernel_005ce5da:
        FMUL dword ptr [primitiveLiteral_00901918]
    primitiveTexturedRectangleKernel_005ce5e0:
        FADD dword ptr [primitiveLiteral_00901910]
    primitiveTexturedRectangleKernel_005ce5e6:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x3c]
        POP eax
    primitiveTexturedRectangleKernel_005ce5ec:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce5f2:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0xc]
        POP eax
    primitiveTexturedRectangleKernel_005ce5f8:
        FSUB st(0), st(1)
    primitiveTexturedRectangleKernel_005ce5fa:
        FXCH st(3)
    primitiveTexturedRectangleKernel_005ce5fc:
        FSUBRP st(1), st(0)
    primitiveTexturedRectangleKernel_005ce5fe:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x40]
        POP eax
    primitiveTexturedRectangleKernel_005ce604:
        FDIVRP st(2), st(0)
    primitiveTexturedRectangleKernel_005ce606:
        FXCH st(1)
    primitiveTexturedRectangleKernel_005ce608:
        FMUL dword ptr [primitiveLiteral_00901920]
    primitiveTexturedRectangleKernel_005ce60e:
        FADDP st(1), st(0)
    primitiveTexturedRectangleKernel_005ce610:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x40]
        POP eax
    primitiveTexturedRectangleKernel_005ce616:
        PUSH 2
    primitiveTexturedRectangleKernel_005ce618:
        PUSH offset primitiveIndices
    primitiveTexturedRectangleKernel_005ce61d:
        PUSH 4
    primitiveTexturedRectangleKernel_005ce61f:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        XCHG eax, dword ptr [esp]
    primitiveTexturedRectangleKernel_005ce624:
        CALL primitiveSubmit
    primitiveTexturedRectangleKernel_005ce629:
        ADD esp, 0x2c
    primitiveTexturedRectangleKernel_005ce62c:
        POP esi
    primitiveTexturedRectangleKernel_005ce62d:
        RET 0x10
    primitiveTexturedRectangleKernel_005ce630:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce636:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FCOMP dword ptr [eax + 0xc]
        POP eax
    primitiveTexturedRectangleKernel_005ce63c:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce63e:
        SAHF
    primitiveTexturedRectangleKernel_005ce63f:
        JNE primitiveTexturedRectangleKernel_005ce28a
    primitiveTexturedRectangleKernel_005ce645:
        MOV eax, 1
    primitiveTexturedRectangleKernel_005ce64a:
        JMP primitiveTexturedRectangleKernel_005ce28c
    primitiveTexturedRectangleKernel_005ce64f:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0xc]
        POP eax
    primitiveTexturedRectangleKernel_005ce655:
        PUSH eax
        MOV eax, dword ptr [primitiveReference]
        FCOMP dword ptr [eax + 0x4]
        POP eax
    primitiveTexturedRectangleKernel_005ce65b:
        FNSTSW ax
    primitiveTexturedRectangleKernel_005ce65d:
        SAHF
    primitiveTexturedRectangleKernel_005ce65e:
        JNE primitiveTexturedRectangleKernel_005ce26f
    primitiveTexturedRectangleKernel_005ce664:
        MOV eax, 1
    primitiveTexturedRectangleKernel_005ce669:
        JMP primitiveTexturedRectangleKernel_005ce271
    primitiveTexturedRectangleKernel_005ce66e:
        PUSH dword ptr [esp + 0x40]
    primitiveTexturedRectangleKernel_005ce672:
        PUSH dword ptr [esp + 0x40]
    primitiveTexturedRectangleKernel_005ce676:
        PUSH dword ptr [esp + 0x40]
    primitiveTexturedRectangleKernel_005ce67a:
        PUSH dword ptr [esp + 0x40]
    primitiveTexturedRectangleKernel_005ce67e:
        CALL primitiveRectangle
    primitiveTexturedRectangleKernel_005ce683:
        ADD esp, 0x2c
    primitiveTexturedRectangleKernel_005ce686:
        POP esi
    primitiveTexturedRectangleKernel_005ce687:
        RET 0x10
    }
}
__declspec(naked) void __stdcall primitiveThickLineKernel(float,float,float,float,float) { //005ce68c
    __asm {
    primitiveThickLineKernel_005ce68c:
        SUB esp, 0x34
    primitiveThickLineKernel_005ce68f:
        FLD dword ptr [esp + 0x48]
    primitiveThickLineKernel_005ce693:
        FLD dword ptr [primitiveLiteral_00901924]
    primitiveThickLineKernel_005ce699:
        FCOM st(1)
    primitiveThickLineKernel_005ce69b:
        FNSTSW ax
    primitiveThickLineKernel_005ce69d:
        SAHF
    primitiveThickLineKernel_005ce69e:
        JE primitiveThickLineKernel_005ce84c
    primitiveThickLineKernel_005ce6a4:
        FXCH st(1)
    primitiveThickLineKernel_005ce6a6:
        FMUL dword ptr [primitiveLiteral_00901928]
    primitiveThickLineKernel_005ce6ac:
        FSTP dword ptr [esp]
    primitiveThickLineKernel_005ce6af:
        FLD dword ptr [esp + 0x38]
    primitiveThickLineKernel_005ce6b3:
        FCOMP dword ptr [esp + 0x40]
    primitiveThickLineKernel_005ce6b7:
        FNSTSW ax
    primitiveThickLineKernel_005ce6b9:
        SAHF
    primitiveThickLineKernel_005ce6ba:
        JE primitiveThickLineKernel_005ce817
    primitiveThickLineKernel_005ce6c0:
        FLD dword ptr [esp + 0x3c]
    primitiveThickLineKernel_005ce6c4:
        FCOMP dword ptr [esp + 0x44]
    primitiveThickLineKernel_005ce6c8:
        FNSTSW ax
    primitiveThickLineKernel_005ce6ca:
        SAHF
    primitiveThickLineKernel_005ce6cb:
        JE primitiveThickLineKernel_005ce7e2
    primitiveThickLineKernel_005ce6d1:
        PUSH ecx
        MOV ecx, dword ptr [primitiveTexture]
        MOV eax, dword ptr [ecx]
        POP ecx
    primitiveThickLineKernel_005ce6d6:
        CMP eax, -1
    primitiveThickLineKernel_005ce6d9:
        JE primitiveThickLineKernel_005ce6fb
    primitiveThickLineKernel_005ce6db:
        JE primitiveThickLineKernel_005ce6fb
    primitiveThickLineKernel_005ce6dd:
        FSTP st(0)
    primitiveThickLineKernel_005ce6df:
        PUSH eax
        MOV eax, dword ptr [primitiveBlendFlag]
        MOV byte ptr [eax], 0
        POP eax
    primitiveThickLineKernel_005ce6e6:
        PUSH eax
        MOV eax, dword ptr [primitiveTexture]
        MOV dword ptr [eax], 0xffffffff
        POP eax
    primitiveThickLineKernel_005ce6f0:
        CALL primitiveUpdateBlend
    primitiveThickLineKernel_005ce6f5:
        FLD dword ptr [primitiveLiteral_00901924]
    primitiveThickLineKernel_005ce6fb:
        FLD dword ptr [esp + 0x44]
    primitiveThickLineKernel_005ce6ff:
        FSUB dword ptr [esp + 0x3c]
    primitiveThickLineKernel_005ce703:
        FCHS
    primitiveThickLineKernel_005ce705:
        FLD st(0)
    primitiveThickLineKernel_005ce707:
        FMUL st(0), st(0)
    primitiveThickLineKernel_005ce709:
        FLD dword ptr [esp + 0x40]
    primitiveThickLineKernel_005ce70d:
        FSUB dword ptr [esp + 0x38]
    primitiveThickLineKernel_005ce711:
        FLD st(0)
    primitiveThickLineKernel_005ce713:
        FMUL st(0), st(0)
    primitiveThickLineKernel_005ce715:
        FADDP st(2), st(0)
    primitiveThickLineKernel_005ce717:
        FXCH st(1)
    primitiveThickLineKernel_005ce719:
        FSQRT
    primitiveThickLineKernel_005ce71b:
        FCOM st(3)
    primitiveThickLineKernel_005ce71d:
        FNSTSW ax
    primitiveThickLineKernel_005ce71f:
        SAHF
    primitiveThickLineKernel_005ce720:
        JE primitiveThickLineKernel_005ce7d1
    primitiveThickLineKernel_005ce726:
        FDIV st(2), st(0)
    primitiveThickLineKernel_005ce728:
        FDIVP st(1), st(0)
    primitiveThickLineKernel_005ce72a:
        FLD dword ptr [esp]
    primitiveThickLineKernel_005ce72d:
        FMUL st(2), st(0)
    primitiveThickLineKernel_005ce72f:
        FMULP st(1), st(0)
    primitiveThickLineKernel_005ce731:
        FLD dword ptr [esp + 0x38]
    primitiveThickLineKernel_005ce735:
        FLD st(0)
    primitiveThickLineKernel_005ce737:
        FSUB st(0), st(3)
    primitiveThickLineKernel_005ce739:
        FLD dword ptr [esp + 0x3c]
    primitiveThickLineKernel_005ce73d:
        FLD st(0)
    primitiveThickLineKernel_005ce73f:
        FSUB st(0), st(4)
    primitiveThickLineKernel_005ce741:
        FXCH st(2)
    primitiveThickLineKernel_005ce743:
        FSTP dword ptr [esp + 0x2c]
    primitiveThickLineKernel_005ce747:
        MOV eax, 0x3f800000
    primitiveThickLineKernel_005ce74c:
        LEA edx, [esp + 0xc]
    primitiveThickLineKernel_005ce750:
        FXCH st(1)
    primitiveThickLineKernel_005ce752:
        FSTP dword ptr [esp + 0x30]
    primitiveThickLineKernel_005ce756:
        LEA ecx, [esp + 4]
    primitiveThickLineKernel_005ce75a:
        FLD dword ptr [esp + 0x40]
    primitiveThickLineKernel_005ce75e:
        FSUB st(0), st(4)
    primitiveThickLineKernel_005ce760:
        FLD dword ptr [esp + 0x44]
    primitiveThickLineKernel_005ce764:
        FSUB st(0), st(4)
    primitiveThickLineKernel_005ce766:
        FXCH st(1)
    primitiveThickLineKernel_005ce768:
        FSTP dword ptr [esp + 0x24]
    primitiveThickLineKernel_005ce76c:
        FSTP dword ptr [esp + 0x28]
    primitiveThickLineKernel_005ce770:
        FLD dword ptr [esp + 0x40]
    primitiveThickLineKernel_005ce774:
        FADD st(0), st(4)
    primitiveThickLineKernel_005ce776:
        FXCH st(2)
    primitiveThickLineKernel_005ce778:
        FADDP st(4), st(0)
    primitiveThickLineKernel_005ce77a:
        FLD dword ptr [esp + 0x44]
    primitiveThickLineKernel_005ce77e:
        FADD st(0), st(3)
    primitiveThickLineKernel_005ce780:
        FXCH st(1)
    primitiveThickLineKernel_005ce782:
        FADDP st(3), st(0)
    primitiveThickLineKernel_005ce784:
        FXCH st(1)
    primitiveThickLineKernel_005ce786:
        FSTP dword ptr [esp + 0x1c]
    primitiveThickLineKernel_005ce78a:
        FSTP dword ptr [esp + 0x20]
    primitiveThickLineKernel_005ce78e:
        FXCH st(1)
    primitiveThickLineKernel_005ce790:
        FSTP dword ptr [esp + 0x14]
    primitiveThickLineKernel_005ce794:
        FSTP dword ptr [esp + 0x18]
    primitiveThickLineKernel_005ce798:
        FST dword ptr [esp + 0xc]
    primitiveThickLineKernel_005ce79c:
        MOV dword ptr [esp + 0x10], eax
    primitiveThickLineKernel_005ce7a0:
        MOV dword ptr [esp + 4], eax
    primitiveThickLineKernel_005ce7a4:
        LEA eax, [esp + 0x14]
    primitiveThickLineKernel_005ce7a8:
        FSTP dword ptr [esp + 8]
    primitiveThickLineKernel_005ce7ac:
        PUSH ecx
    primitiveThickLineKernel_005ce7ad:
        PUSH eax
        MOV eax, dword ptr [primitiveUnit]
        XCHG eax, dword ptr [esp]
    primitiveThickLineKernel_005ce7b2:
        PUSH edx
    primitiveThickLineKernel_005ce7b3:
        PUSH eax
        MOV eax, dword ptr [primitiveReference]
        XCHG eax, dword ptr [esp]
    primitiveThickLineKernel_005ce7b8:
        PUSH eax
    primitiveThickLineKernel_005ce7b9:
        LEA eax, [esp + 0x30]
    primitiveThickLineKernel_005ce7bd:
        PUSH eax
    primitiveThickLineKernel_005ce7be:
        LEA ecx, [esp + 0x44]
    primitiveThickLineKernel_005ce7c2:
        LEA edx, [esp + 0x3c]
    primitiveThickLineKernel_005ce7c6:
        CALL primitiveQuadKernel
    primitiveThickLineKernel_005ce7cb:
        ADD esp, 0x34
    primitiveThickLineKernel_005ce7ce:
        RET 0x14
    primitiveThickLineKernel_005ce7d1:
        FSTP st(0)
    primitiveThickLineKernel_005ce7d3:
        FSTP st(1)
    primitiveThickLineKernel_005ce7d5:
        FSTP st(0)
    primitiveThickLineKernel_005ce7d7:
        FLD st(0)
    primitiveThickLineKernel_005ce7d9:
        FLD st(1)
    primitiveThickLineKernel_005ce7db:
        FXCH st(1)
    primitiveThickLineKernel_005ce7dd:
        JMP primitiveThickLineKernel_005ce72a
    primitiveThickLineKernel_005ce7e2:
        FSTP st(0)
    primitiveThickLineKernel_005ce7e4:
        ADD esp, -0x10
    primitiveThickLineKernel_005ce7e7:
        MOV eax, dword ptr [esp + 0x48]
    primitiveThickLineKernel_005ce7eb:
        MOV edx, dword ptr [esp + 0x50]
    primitiveThickLineKernel_005ce7ef:
        MOV dword ptr [esp], eax
    primitiveThickLineKernel_005ce7f2:
        FLD dword ptr [esp + 0x4c]
    primitiveThickLineKernel_005ce7f6:
        FLD st(0)
    primitiveThickLineKernel_005ce7f8:
        FLD dword ptr [esp + 0x10]
    primitiveThickLineKernel_005ce7fc:
        FSUB st(1), st(0)
    primitiveThickLineKernel_005ce7fe:
        FADDP st(2), st(0)
    primitiveThickLineKernel_005ce800:
        FSTP dword ptr [esp + 4]
    primitiveThickLineKernel_005ce804:
        MOV dword ptr [esp + 8], edx
    primitiveThickLineKernel_005ce808:
        FSTP dword ptr [esp + 0xc]
    primitiveThickLineKernel_005ce80c:
        CALL primitiveRectangle
    primitiveThickLineKernel_005ce811:
        ADD esp, 0x34
    primitiveThickLineKernel_005ce814:
        RET 0x14
    primitiveThickLineKernel_005ce817:
        FSTP st(0)
    primitiveThickLineKernel_005ce819:
        ADD esp, -0x10
    primitiveThickLineKernel_005ce81c:
        MOV eax, dword ptr [esp + 0x4c]
    primitiveThickLineKernel_005ce820:
        MOV edx, dword ptr [esp + 0x54]
    primitiveThickLineKernel_005ce824:
        FLD dword ptr [esp + 0x48]
    primitiveThickLineKernel_005ce828:
        FLD st(0)
    primitiveThickLineKernel_005ce82a:
        FLD dword ptr [esp + 0x10]
    primitiveThickLineKernel_005ce82e:
        FSUB st(1), st(0)
    primitiveThickLineKernel_005ce830:
        FADDP st(2), st(0)
    primitiveThickLineKernel_005ce832:
        FSTP dword ptr [esp]
    primitiveThickLineKernel_005ce835:
        MOV dword ptr [esp + 4], eax
    primitiveThickLineKernel_005ce839:
        FSTP dword ptr [esp + 8]
    primitiveThickLineKernel_005ce83d:
        MOV dword ptr [esp + 0xc], edx
    primitiveThickLineKernel_005ce841:
        CALL primitiveRectangle
    primitiveThickLineKernel_005ce846:
        ADD esp, 0x34
    primitiveThickLineKernel_005ce849:
        RET 0x14
    primitiveThickLineKernel_005ce84c:
        FSTP st(1)
    primitiveThickLineKernel_005ce84e:
        FSTP st(0)
    primitiveThickLineKernel_005ce850:
        ADD esp, 0x34
    primitiveThickLineKernel_005ce853:
        RET 0x14
    }
}
__declspec(naked) void __fastcall primitiveQuadKernel(const gui::GuiTextPoint*,const gui::GuiTextPoint*,const gui::GuiTextPoint*,const gui::GuiTextPoint*,const gui::GuiTextPoint*,const gui::GuiTextPoint*,const gui::GuiTextPoint*,const gui::GuiTextPoint*) { //005ce858
    __asm {
    primitiveQuadKernel_005ce858:
        PUSH edi
    primitiveQuadKernel_005ce859:
        PUSH esi
    primitiveQuadKernel_005ce85a:
        PUSH ebp
    primitiveQuadKernel_005ce85b:
        PUSH ebx
    primitiveQuadKernel_005ce85c:
        SUB esp, 0x24
    primitiveQuadKernel_005ce85f:
        MOV edi, edx
    primitiveQuadKernel_005ce861:
        MOV esi, ecx
    primitiveQuadKernel_005ce863:
        MOV ebp, dword ptr [esp + 0x38]
    primitiveQuadKernel_005ce867:
        MOV ebx, dword ptr [esp + 0x3c]
    primitiveQuadKernel_005ce86b:
        PUSH ebx
    primitiveQuadKernel_005ce86c:
        MOV ecx, dword ptr [primitiveClip]
    primitiveQuadKernel_005ce871:
        PUSH ebp
    primitiveQuadKernel_005ce872:
        PUSH edi
    primitiveQuadKernel_005ce873:
        PUSH esi
    primitiveQuadKernel_005ce874:
        CALL primitiveOverlap
    primitiveQuadKernel_005ce879:
        MOVZX eax, al
    primitiveQuadKernel_005ce87c:
        TEST eax, eax
    primitiveQuadKernel_005ce87e:
        JNE primitiveQuadKernel_005ce88a
    primitiveQuadKernel_005ce880:
        ADD esp, 0x24
    primitiveQuadKernel_005ce883:
        POP ebx
    primitiveQuadKernel_005ce884:
        POP ebp
    primitiveQuadKernel_005ce885:
        POP esi
    primitiveQuadKernel_005ce886:
        POP edi
    primitiveQuadKernel_005ce887:
        RET 0x18
    primitiveQuadKernel_005ce88a:
        PUSH ecx
        MOV ecx, dword ptr [primitiveColor]
        MOV eax, dword ptr [ecx]
        POP ecx
    primitiveQuadKernel_005ce88f:
        MOV ecx, dword ptr [esp + 0x40]
    primitiveQuadKernel_005ce893:
        MOV edx, dword ptr [esp + 0x44]
    primitiveQuadKernel_005ce897:
        PUSH ecx
        MOV ecx, dword ptr [primitiveQuad]
        MOV dword ptr [ecx + 0x44], eax
        POP ecx
    primitiveQuadKernel_005ce89c:
        PUSH ecx
        MOV ecx, dword ptr [primitiveQuad]
        MOV dword ptr [ecx + 0x30], eax
        POP ecx
    primitiveQuadKernel_005ce8a1:
        PUSH ecx
        MOV ecx, dword ptr [primitiveQuad]
        MOV dword ptr [ecx + 0x1c], eax
        POP ecx
    primitiveQuadKernel_005ce8a6:
        PUSH ecx
        MOV ecx, dword ptr [primitiveQuad]
        MOV dword ptr [ecx + 0x8], eax
        POP ecx
    primitiveQuadKernel_005ce8ab:
        PUSH eax
        MOV eax, dword ptr [primitiveTranslation]
        FLD dword ptr [eax]
        POP eax
    primitiveQuadKernel_005ce8b1:
        MOV eax, dword ptr [esp + 0x40]
    primitiveQuadKernel_005ce8b5:
        FADD dword ptr [esi]
    primitiveQuadKernel_005ce8b7:
        PUSH eax
        MOV eax, dword ptr [primitiveTranslation]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005ce8bd:
        FADD dword ptr [esi + 4]
    primitiveQuadKernel_005ce8c0:
        FXCH st(1)
    primitiveQuadKernel_005ce8c2:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax]
        POP eax
    primitiveQuadKernel_005ce8c8:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005ce8ce:
        MOV esi, dword ptr [ecx]
    primitiveQuadKernel_005ce8d0:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        MOV dword ptr [eax + 0xc], esi
        POP eax
    primitiveQuadKernel_005ce8d6:
        MOV eax, dword ptr [eax + 4]
    primitiveQuadKernel_005ce8d9:
        PUSH ecx
        MOV ecx, dword ptr [primitiveQuad]
        MOV dword ptr [ecx + 0x10], eax
        POP ecx
    primitiveQuadKernel_005ce8de:
        MOV eax, dword ptr [esp + 0x44]
    primitiveQuadKernel_005ce8e2:
        PUSH eax
        MOV eax, dword ptr [primitiveTranslation]
        FLD dword ptr [eax]
        POP eax
    primitiveQuadKernel_005ce8e8:
        FADD dword ptr [edi]
    primitiveQuadKernel_005ce8ea:
        PUSH eax
        MOV eax, dword ptr [primitiveTranslation]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005ce8f0:
        FADD dword ptr [edi + 4]
    primitiveQuadKernel_005ce8f3:
        FXCH st(1)
    primitiveQuadKernel_005ce8f5:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x14]
        POP eax
    primitiveQuadKernel_005ce8fb:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x18]
        POP eax
    primitiveQuadKernel_005ce901:
        MOV edi, dword ptr [edx]
    primitiveQuadKernel_005ce903:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        MOV dword ptr [eax + 0x20], edi
        POP eax
    primitiveQuadKernel_005ce909:
        MOV eax, dword ptr [eax + 4]
    primitiveQuadKernel_005ce90c:
        PUSH ecx
        MOV ecx, dword ptr [primitiveQuad]
        MOV dword ptr [ecx + 0x24], eax
        POP ecx
    primitiveQuadKernel_005ce911:
        PUSH eax
        MOV eax, dword ptr [primitiveTranslation]
        FLD dword ptr [eax]
        POP eax
    primitiveQuadKernel_005ce917:
        FADD dword ptr [ebp]
    primitiveQuadKernel_005ce91a:
        PUSH eax
        MOV eax, dword ptr [primitiveTranslation]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005ce920:
        FADD dword ptr [ebp + 4]
    primitiveQuadKernel_005ce923:
        FXCH st(1)
    primitiveQuadKernel_005ce925:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x28]
        POP eax
    primitiveQuadKernel_005ce92b:
        MOV ebp, dword ptr [esp + 0x48]
    primitiveQuadKernel_005ce92f:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x2c]
        POP eax
    primitiveQuadKernel_005ce935:
        MOV eax, dword ptr [ebp]
    primitiveQuadKernel_005ce938:
        PUSH ecx
        MOV ecx, dword ptr [primitiveQuad]
        MOV dword ptr [ecx + 0x34], eax
        POP ecx
    primitiveQuadKernel_005ce93d:
        MOV eax, dword ptr [esp + 0x48]
    primitiveQuadKernel_005ce941:
        MOV eax, dword ptr [eax + 4]
    primitiveQuadKernel_005ce944:
        PUSH ecx
        MOV ecx, dword ptr [primitiveQuad]
        MOV dword ptr [ecx + 0x38], eax
        POP ecx
    primitiveQuadKernel_005ce949:
        PUSH eax
        MOV eax, dword ptr [primitiveTranslation]
        FLD dword ptr [eax]
        POP eax
    primitiveQuadKernel_005ce94f:
        FADD dword ptr [ebx]
    primitiveQuadKernel_005ce951:
        PUSH eax
        MOV eax, dword ptr [primitiveTranslation]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005ce957:
        FADD dword ptr [ebx + 4]
    primitiveQuadKernel_005ce95a:
        MOV ebx, dword ptr [esp + 0x4c]
    primitiveQuadKernel_005ce95e:
        FXCH st(1)
    primitiveQuadKernel_005ce960:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x3c]
        POP eax
    primitiveQuadKernel_005ce966:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x40]
        POP eax
    primitiveQuadKernel_005ce96c:
        MOV eax, dword ptr [ebx]
    primitiveQuadKernel_005ce96e:
        PUSH ecx
        MOV ecx, dword ptr [primitiveQuad]
        MOV dword ptr [ecx + 0x48], eax
        POP ecx
    primitiveQuadKernel_005ce973:
        MOV eax, dword ptr [esp + 0x4c]
    primitiveQuadKernel_005ce977:
        MOV eax, dword ptr [eax + 4]
    primitiveQuadKernel_005ce97a:
        PUSH ecx
        MOV ecx, dword ptr [primitiveQuad]
        MOV dword ptr [ecx + 0x4c], eax
        POP ecx
    primitiveQuadKernel_005ce97f:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x8]
        POP eax
    primitiveQuadKernel_005ce985:
        PUSH eax
        MOV eax, dword ptr [primitiveReference]
        FCOM dword ptr [eax]
        POP eax
    primitiveQuadKernel_005ce98b:
        FNSTSW ax
    primitiveQuadKernel_005ce98d:
        SAHF
    primitiveQuadKernel_005ce98e:
        JE primitiveQuadKernel_005ced73
    primitiveQuadKernel_005ce994:
        XOR eax, eax
    primitiveQuadKernel_005ce996:
        TEST eax, eax
    primitiveQuadKernel_005ce998:
        JNE primitiveQuadKernel_005ce9a0
    primitiveQuadKernel_005ce99a:
        FSTP st(0)
    primitiveQuadKernel_005ce99c:
        XOR eax, eax
    primitiveQuadKernel_005ce99e:
        JMP primitiveQuadKernel_005ce9be
    primitiveQuadKernel_005ce9a0:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FCOMP dword ptr [eax]
        POP eax
    primitiveQuadKernel_005ce9a6:
        FNSTSW ax
    primitiveQuadKernel_005ce9a8:
        SAHF
    primitiveQuadKernel_005ce9a9:
        JE primitiveQuadKernel_005ced54
    primitiveQuadKernel_005ce9af:
        XOR eax, eax
    primitiveQuadKernel_005ce9b1:
        TEST eax, eax
    primitiveQuadKernel_005ce9b3:
        JE primitiveQuadKernel_005ce9bc
    primitiveQuadKernel_005ce9b5:
        MOV eax, 1
    primitiveQuadKernel_005ce9ba:
        JMP primitiveQuadKernel_005ce9be
    primitiveQuadKernel_005ce9bc:
        XOR eax, eax
    primitiveQuadKernel_005ce9be:
        TEST eax, eax
    primitiveQuadKernel_005ce9c0:
        JNE primitiveQuadKernel_005ced4a
    primitiveQuadKernel_005ce9c6:
        PUSH ecx
        MOV ecx, dword ptr [primitiveBoundsFlag]
        MOVZX eax, byte ptr [ecx]
        POP ecx
    primitiveQuadKernel_005ce9cd:
        TEST al, 1
    primitiveQuadKernel_005ce9cf:
        JE primitiveQuadKernel_005ce9e4
    primitiveQuadKernel_005ce9d1:
        FLD dword ptr [primitiveLiteral_00901930]
    primitiveQuadKernel_005ce9d7:
        MOV eax, dword ptr [primitiveBounds]
        LEA eax, [eax + 0x8]
    primitiveQuadKernel_005ce9dc:
        FLD dword ptr [primitiveLiteral_00901934]
    primitiveQuadKernel_005ce9e2:
        JMP primitiveQuadKernel_005cea3a
    primitiveQuadKernel_005ce9e4:
        OR eax, 0xffffff01
    primitiveQuadKernel_005ce9e9:
        MOV edx, 0xff7fffff
    primitiveQuadKernel_005ce9ee:
        PUSH eax
        MOV eax, dword ptr [primitiveBoundsFlag]
        MOV byte ptr [eax], al
        POP eax
    primitiveQuadKernel_005ce9f3:
        MOV eax, 0x7f7fffff
    primitiveQuadKernel_005ce9f8:
        FLD dword ptr [primitiveLiteral_00901930]
    primitiveQuadKernel_005ce9fe:
        MOV dword ptr [esp + 0xc], eax
    primitiveQuadKernel_005cea02:
        MOV dword ptr [esp + 0x10], eax
    primitiveQuadKernel_005cea06:
        MOV eax, dword ptr [primitiveBounds]
        LEA eax, [eax + 0x8]
    primitiveQuadKernel_005cea0b:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        MOV dword ptr [eax], 0x7f7fffff
        POP eax
    primitiveQuadKernel_005cea15:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        MOV dword ptr [eax + 0x4], 0x7f7fffff
        POP eax
    primitiveQuadKernel_005cea1f:
        FLD dword ptr [primitiveLiteral_00901934]
    primitiveQuadKernel_005cea25:
        MOV dword ptr [esp + 4], edx
    primitiveQuadKernel_005cea29:
        MOV dword ptr [esp + 8], edx
    primitiveQuadKernel_005cea2d:
        MOV dword ptr [eax], 0xff7fffff
    primitiveQuadKernel_005cea33:
        MOV dword ptr [eax + 4], 0xff7fffff
    primitiveQuadKernel_005cea3a:
        FXCH st(1)
    primitiveQuadKernel_005cea3c:
        FST dword ptr [esp + 0x1c]
    primitiveQuadKernel_005cea40:
        MOV edx, dword ptr [esp + 0x1c]
    primitiveQuadKernel_005cea44:
        FST dword ptr [esp + 0x20]
    primitiveQuadKernel_005cea48:
        MOV ecx, dword ptr [esp + 0x20]
    primitiveQuadKernel_005cea4c:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        MOV dword ptr [eax], edx
        POP eax
    primitiveQuadKernel_005cea52:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        MOV dword ptr [eax + 0x4], ecx
        POP eax
    primitiveQuadKernel_005cea58:
        FXCH st(1)
    primitiveQuadKernel_005cea5a:
        FST dword ptr [esp + 0x14]
    primitiveQuadKernel_005cea5e:
        MOV ebx, dword ptr [esp + 0x14]
    primitiveQuadKernel_005cea62:
        FSTP dword ptr [esp + 0x18]
    primitiveQuadKernel_005cea66:
        MOV ebp, dword ptr [esp + 0x18]
    primitiveQuadKernel_005cea6a:
        MOV dword ptr [eax], ebx
    primitiveQuadKernel_005cea6c:
        MOV dword ptr [eax + 4], ebp
    primitiveQuadKernel_005cea6f:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax]
        POP eax
    primitiveQuadKernel_005cea75:
        FCOM st(1)
    primitiveQuadKernel_005cea77:
        FNSTSW ax
    primitiveQuadKernel_005cea79:
        SAHF
    primitiveQuadKernel_005cea7a:
        FXCH st(1)
    primitiveQuadKernel_005cea7c:
        JB primitiveQuadKernel_005cea80
    primitiveQuadKernel_005cea7e:
        FST st(1)
    primitiveQuadKernel_005cea80:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax]
        POP eax
    primitiveQuadKernel_005cea86:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        FLD dword ptr [eax + 0x8]
        POP eax
    primitiveQuadKernel_005cea8c:
        FCOM st(1)
    primitiveQuadKernel_005cea8e:
        FNSTSW ax
    primitiveQuadKernel_005cea90:
        SAHF
    primitiveQuadKernel_005cea91:
        JB primitiveQuadKernel_005cea95
    primitiveQuadKernel_005cea93:
        FST st(1)
    primitiveQuadKernel_005cea95:
        FSTP st(0)
    primitiveQuadKernel_005cea97:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005cea9d:
        FCOM st(2)
    primitiveQuadKernel_005cea9f:
        FNSTSW ax
    primitiveQuadKernel_005ceaa1:
        SAHF
    primitiveQuadKernel_005ceaa2:
        FXCH st(2)
    primitiveQuadKernel_005ceaa4:
        JB primitiveQuadKernel_005ceaa8
    primitiveQuadKernel_005ceaa6:
        FST st(2)
    primitiveQuadKernel_005ceaa8:
        FSTP st(0)
    primitiveQuadKernel_005ceaaa:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005ceab0:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        FLD dword ptr [eax + 0xc]
        POP eax
    primitiveQuadKernel_005ceab6:
        FCOM st(1)
    primitiveQuadKernel_005ceab8:
        FNSTSW ax
    primitiveQuadKernel_005ceaba:
        SAHF
    primitiveQuadKernel_005ceabb:
        JB primitiveQuadKernel_005ceabf
    primitiveQuadKernel_005ceabd:
        FST st(1)
    primitiveQuadKernel_005ceabf:
        FSTP st(0)
    primitiveQuadKernel_005ceac1:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax]
        POP eax
    primitiveQuadKernel_005ceac7:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x8]
        POP eax
    primitiveQuadKernel_005ceacd:
        FSUB st(0), st(1)
    primitiveQuadKernel_005ceacf:
        FLD dword ptr [primitiveLiteral_0090193c]
    primitiveQuadKernel_005cead5:
        FSUBR st(2), st(0)
    primitiveQuadKernel_005cead7:
        FLD dword ptr [primitiveLiteral_00901940]
    primitiveQuadKernel_005ceadd:
        FXCH st(3)
    primitiveQuadKernel_005ceadf:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax]
        POP eax
    primitiveQuadKernel_005ceae5:
        FDIVRP st(2), st(0)
    primitiveQuadKernel_005ceae7:
        FXCH st(1)
    primitiveQuadKernel_005ceae9:
        FMUL st(0), st(2)
    primitiveQuadKernel_005ceaeb:
        FADD dword ptr [primitiveLiteral_00901938]
    primitiveQuadKernel_005ceaf1:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax]
        POP eax
    primitiveQuadKernel_005ceaf7:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005ceafd:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0xc]
        POP eax
    primitiveQuadKernel_005ceb03:
        FSUB st(0), st(1)
    primitiveQuadKernel_005ceb05:
        FXCH st(1)
    primitiveQuadKernel_005ceb07:
        FSUBR st(0), st(2)
    primitiveQuadKernel_005ceb09:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005ceb0f:
        FDIVRP st(1), st(0)
    primitiveQuadKernel_005ceb11:
        FMUL dword ptr [primitiveLiteral_00901948]
    primitiveQuadKernel_005ceb17:
        FADD dword ptr [primitiveLiteral_00901944]
    primitiveQuadKernel_005ceb1d:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005ceb23:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x14]
        POP eax
    primitiveQuadKernel_005ceb29:
        FCOM st(6)
    primitiveQuadKernel_005ceb2b:
        FNSTSW ax
    primitiveQuadKernel_005ceb2d:
        SAHF
    primitiveQuadKernel_005ceb2e:
        FXCH st(6)
    primitiveQuadKernel_005ceb30:
        JB primitiveQuadKernel_005ceb34
    primitiveQuadKernel_005ceb32:
        FST st(6)
    primitiveQuadKernel_005ceb34:
        FSTP st(0)
    primitiveQuadKernel_005ceb36:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x14]
        POP eax
    primitiveQuadKernel_005ceb3c:
        FCOM st(4)
    primitiveQuadKernel_005ceb3e:
        FNSTSW ax
    primitiveQuadKernel_005ceb40:
        SAHF
    primitiveQuadKernel_005ceb41:
        FXCH st(4)
    primitiveQuadKernel_005ceb43:
        JA primitiveQuadKernel_005ceb47
    primitiveQuadKernel_005ceb45:
        FST st(4)
    primitiveQuadKernel_005ceb47:
        FSTP st(0)
    primitiveQuadKernel_005ceb49:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x18]
        POP eax
    primitiveQuadKernel_005ceb4f:
        FCOM st(5)
    primitiveQuadKernel_005ceb51:
        FNSTSW ax
    primitiveQuadKernel_005ceb53:
        SAHF
    primitiveQuadKernel_005ceb54:
        FXCH st(5)
    primitiveQuadKernel_005ceb56:
        JB primitiveQuadKernel_005ceb5a
    primitiveQuadKernel_005ceb58:
        FST st(5)
    primitiveQuadKernel_005ceb5a:
        FSTP st(0)
    primitiveQuadKernel_005ceb5c:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x18]
        POP eax
    primitiveQuadKernel_005ceb62:
        FCOM st(3)
    primitiveQuadKernel_005ceb64:
        FNSTSW ax
    primitiveQuadKernel_005ceb66:
        SAHF
    primitiveQuadKernel_005ceb67:
        FXCH st(3)
    primitiveQuadKernel_005ceb69:
        JA primitiveQuadKernel_005ceb6d
    primitiveQuadKernel_005ceb6b:
        FST st(3)
    primitiveQuadKernel_005ceb6d:
        FSTP st(0)
    primitiveQuadKernel_005ceb6f:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax]
        POP eax
    primitiveQuadKernel_005ceb75:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x8]
        POP eax
    primitiveQuadKernel_005ceb7b:
        FSUB st(0), st(1)
    primitiveQuadKernel_005ceb7d:
        FXCH st(1)
    primitiveQuadKernel_005ceb7f:
        FSUBR st(0), st(2)
    primitiveQuadKernel_005ceb81:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x14]
        POP eax
    primitiveQuadKernel_005ceb87:
        FDIVRP st(1), st(0)
    primitiveQuadKernel_005ceb89:
        FMUL st(0), st(2)
    primitiveQuadKernel_005ceb8b:
        FADD dword ptr [primitiveLiteral_00901938]
    primitiveQuadKernel_005ceb91:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x14]
        POP eax
    primitiveQuadKernel_005ceb97:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0xc]
        POP eax
    primitiveQuadKernel_005ceb9d:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005ceba3:
        FSUB st(1), st(0)
    primitiveQuadKernel_005ceba5:
        FSUBR st(0), st(2)
    primitiveQuadKernel_005ceba7:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x18]
        POP eax
    primitiveQuadKernel_005cebad:
        FDIVRP st(1), st(0)
    primitiveQuadKernel_005cebaf:
        FMUL dword ptr [primitiveLiteral_00901948]
    primitiveQuadKernel_005cebb5:
        FLD dword ptr [primitiveLiteral_00901944]
    primitiveQuadKernel_005cebbb:
        FADD st(1), st(0)
    primitiveQuadKernel_005cebbd:
        FXCH st(1)
    primitiveQuadKernel_005cebbf:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x18]
        POP eax
    primitiveQuadKernel_005cebc5:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x28]
        POP eax
    primitiveQuadKernel_005cebcb:
        FCOM st(7)
    primitiveQuadKernel_005cebcd:
        FNSTSW ax
    primitiveQuadKernel_005cebcf:
        SAHF
    primitiveQuadKernel_005cebd0:
        FXCH st(7)
    primitiveQuadKernel_005cebd2:
        JB primitiveQuadKernel_005cebd6
    primitiveQuadKernel_005cebd4:
        FST st(7)
    primitiveQuadKernel_005cebd6:
        FSTP st(0)
    primitiveQuadKernel_005cebd8:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x28]
        POP eax
    primitiveQuadKernel_005cebde:
        FCOM st(5)
    primitiveQuadKernel_005cebe0:
        FNSTSW ax
    primitiveQuadKernel_005cebe2:
        SAHF
    primitiveQuadKernel_005cebe3:
        FXCH st(5)
    primitiveQuadKernel_005cebe5:
        JA primitiveQuadKernel_005cebe9
    primitiveQuadKernel_005cebe7:
        FST st(5)
    primitiveQuadKernel_005cebe9:
        FSTP st(0)
    primitiveQuadKernel_005cebeb:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x2c]
        POP eax
    primitiveQuadKernel_005cebf1:
        FCOM st(6)
    primitiveQuadKernel_005cebf3:
        FNSTSW ax
    primitiveQuadKernel_005cebf5:
        SAHF
    primitiveQuadKernel_005cebf6:
        FXCH st(6)
    primitiveQuadKernel_005cebf8:
        JB primitiveQuadKernel_005cebfc
    primitiveQuadKernel_005cebfa:
        FST st(6)
    primitiveQuadKernel_005cebfc:
        FSTP st(0)
    primitiveQuadKernel_005cebfe:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x2c]
        POP eax
    primitiveQuadKernel_005cec04:
        FCOM st(4)
    primitiveQuadKernel_005cec06:
        FNSTSW ax
    primitiveQuadKernel_005cec08:
        SAHF
    primitiveQuadKernel_005cec09:
        FXCH st(4)
    primitiveQuadKernel_005cec0b:
        JA primitiveQuadKernel_005cec0f
    primitiveQuadKernel_005cec0d:
        FST st(4)
    primitiveQuadKernel_005cec0f:
        FSTP st(0)
    primitiveQuadKernel_005cec11:
        FXCH st(3)
    primitiveQuadKernel_005cec13:
        FSTP dword ptr [esp]
    primitiveQuadKernel_005cec16:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x8]
        POP eax
    primitiveQuadKernel_005cec1c:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax]
        POP eax
    primitiveQuadKernel_005cec22:
        FSUB st(1), st(0)
    primitiveQuadKernel_005cec24:
        FSUBR st(0), st(2)
    primitiveQuadKernel_005cec26:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x28]
        POP eax
    primitiveQuadKernel_005cec2c:
        FDIVRP st(1), st(0)
    primitiveQuadKernel_005cec2e:
        FMUL st(0), st(2)
    primitiveQuadKernel_005cec30:
        FADD dword ptr [primitiveLiteral_00901938]
    primitiveQuadKernel_005cec36:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x28]
        POP eax
    primitiveQuadKernel_005cec3c:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005cec42:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0xc]
        POP eax
    primitiveQuadKernel_005cec48:
        FSUB st(0), st(1)
    primitiveQuadKernel_005cec4a:
        FXCH st(1)
    primitiveQuadKernel_005cec4c:
        FSUBR st(0), st(2)
    primitiveQuadKernel_005cec4e:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x2c]
        POP eax
    primitiveQuadKernel_005cec54:
        FDIVRP st(1), st(0)
    primitiveQuadKernel_005cec56:
        FMUL dword ptr [primitiveLiteral_00901948]
    primitiveQuadKernel_005cec5c:
        FADDP st(3), st(0)
    primitiveQuadKernel_005cec5e:
        FXCH st(2)
    primitiveQuadKernel_005cec60:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x2c]
        POP eax
    primitiveQuadKernel_005cec66:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x3c]
        POP eax
    primitiveQuadKernel_005cec6c:
        FLD dword ptr [esp]
    primitiveQuadKernel_005cec6f:
        FXCH st(1)
    primitiveQuadKernel_005cec71:
        FCOM st(6)
    primitiveQuadKernel_005cec73:
        FNSTSW ax
    primitiveQuadKernel_005cec75:
        SAHF
    primitiveQuadKernel_005cec76:
        MOV ecx, dword ptr [primitiveTexture]
    primitiveQuadKernel_005cec7b:
        FXCH st(6)
    primitiveQuadKernel_005cec7d:
        JB primitiveQuadKernel_005cec81
    primitiveQuadKernel_005cec7f:
        FST st(6)
    primitiveQuadKernel_005cec81:
        FSTP st(0)
    primitiveQuadKernel_005cec83:
        MOV edx, dword ptr [primitiveBounds]
    primitiveQuadKernel_005cec88:
        FXCH st(5)
    primitiveQuadKernel_005cec8a:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        FSTP dword ptr [eax]
        POP eax
    primitiveQuadKernel_005cec90:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x3c]
        POP eax
    primitiveQuadKernel_005cec96:
        FCOM st(3)
    primitiveQuadKernel_005cec98:
        FNSTSW ax
    primitiveQuadKernel_005cec9a:
        SAHF
    primitiveQuadKernel_005cec9b:
        FXCH st(3)
    primitiveQuadKernel_005cec9d:
        JA primitiveQuadKernel_005ceca1
    primitiveQuadKernel_005cec9f:
        FST st(3)
    primitiveQuadKernel_005ceca1:
        FSTP st(0)
    primitiveQuadKernel_005ceca3:
        FXCH st(2)
    primitiveQuadKernel_005ceca5:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        FSTP dword ptr [eax + 0x8]
        POP eax
    primitiveQuadKernel_005cecab:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x40]
        POP eax
    primitiveQuadKernel_005cecb1:
        FCOM st(3)
    primitiveQuadKernel_005cecb3:
        FNSTSW ax
    primitiveQuadKernel_005cecb5:
        SAHF
    primitiveQuadKernel_005cecb6:
        FXCH st(3)
    primitiveQuadKernel_005cecb8:
        JB primitiveQuadKernel_005cecbc
    primitiveQuadKernel_005cecba:
        FST st(3)
    primitiveQuadKernel_005cecbc:
        FSTP st(0)
    primitiveQuadKernel_005cecbe:
        FXCH st(2)
    primitiveQuadKernel_005cecc0:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        FSTP dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005cecc6:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FLD dword ptr [eax + 0x40]
        POP eax
    primitiveQuadKernel_005ceccc:
        FCOM st(3)
    primitiveQuadKernel_005cecce:
        FNSTSW ax
    primitiveQuadKernel_005cecd0:
        SAHF
    primitiveQuadKernel_005cecd1:
        FXCH st(3)
    primitiveQuadKernel_005cecd3:
        JA primitiveQuadKernel_005cecd7
    primitiveQuadKernel_005cecd5:
        FST st(3)
    primitiveQuadKernel_005cecd7:
        FSTP st(0)
    primitiveQuadKernel_005cecd9:
        FXCH st(2)
    primitiveQuadKernel_005cecdb:
        PUSH eax
        MOV eax, dword ptr [primitiveBounds]
        FSTP dword ptr [eax + 0xc]
        POP eax
    primitiveQuadKernel_005cece1:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax]
        POP eax
    primitiveQuadKernel_005cece7:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x8]
        POP eax
    primitiveQuadKernel_005ceced:
        FSUB st(0), st(1)
    primitiveQuadKernel_005cecef:
        FXCH st(1)
    primitiveQuadKernel_005cecf1:
        FSUBR st(0), st(2)
    primitiveQuadKernel_005cecf3:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x3c]
        POP eax
    primitiveQuadKernel_005cecf9:
        FDIVRP st(1), st(0)
    primitiveQuadKernel_005cecfb:
        FMULP st(2), st(0)
    primitiveQuadKernel_005cecfd:
        FXCH st(1)
    primitiveQuadKernel_005cecff:
        FADD dword ptr [primitiveLiteral_00901938]
    primitiveQuadKernel_005ced05:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x3c]
        POP eax
    primitiveQuadKernel_005ced0b:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005ced11:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0xc]
        POP eax
    primitiveQuadKernel_005ced17:
        FSUB st(0), st(1)
    primitiveQuadKernel_005ced19:
        FXCH st(2)
    primitiveQuadKernel_005ced1b:
        FSUBRP st(1), st(0)
    primitiveQuadKernel_005ced1d:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FADD dword ptr [eax + 0x40]
        POP eax
    primitiveQuadKernel_005ced23:
        FDIVRP st(1), st(0)
    primitiveQuadKernel_005ced25:
        FMUL dword ptr [primitiveLiteral_00901948]
    primitiveQuadKernel_005ced2b:
        FADD dword ptr [primitiveLiteral_00901944]
    primitiveQuadKernel_005ced31:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        FSTP dword ptr [eax + 0x40]
        POP eax
    primitiveQuadKernel_005ced37:
        PUSH 2
    primitiveQuadKernel_005ced39:
        PUSH offset primitiveIndices
    primitiveQuadKernel_005ced3e:
        PUSH 4
    primitiveQuadKernel_005ced40:
        PUSH eax
        MOV eax, dword ptr [primitiveQuad]
        XCHG eax, dword ptr [esp]
    primitiveQuadKernel_005ced45:
        CALL primitiveSubmit
    primitiveQuadKernel_005ced4a:
        ADD esp, 0x24
    primitiveQuadKernel_005ced4d:
        POP ebx
    primitiveQuadKernel_005ced4e:
        POP ebp
    primitiveQuadKernel_005ced4f:
        POP esi
    primitiveQuadKernel_005ced50:
        POP edi
    primitiveQuadKernel_005ced51:
        RET 0x18
    primitiveQuadKernel_005ced54:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005ced5a:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FCOMP dword ptr [eax + 0xc]
        POP eax
    primitiveQuadKernel_005ced60:
        FNSTSW ax
    primitiveQuadKernel_005ced62:
        SAHF
    primitiveQuadKernel_005ced63:
        JNE primitiveQuadKernel_005ce9af
    primitiveQuadKernel_005ced69:
        MOV eax, 1
    primitiveQuadKernel_005ced6e:
        JMP primitiveQuadKernel_005ce9b1
    primitiveQuadKernel_005ced73:
        PUSH eax
        MOV eax, dword ptr [primitiveClip]
        FLD dword ptr [eax + 0xc]
        POP eax
    primitiveQuadKernel_005ced79:
        PUSH eax
        MOV eax, dword ptr [primitiveReference]
        FCOMP dword ptr [eax + 0x4]
        POP eax
    primitiveQuadKernel_005ced7f:
        FNSTSW ax
    primitiveQuadKernel_005ced81:
        SAHF
    primitiveQuadKernel_005ced82:
        JNE primitiveQuadKernel_005ce994
    primitiveQuadKernel_005ced88:
        MOV eax, 1
    primitiveQuadKernel_005ced8d:
        JMP primitiveQuadKernel_005ce996
    }
}
// END GAME GUI DRAW SOURCE KERNELS
}
GameGuiDrawPrimitivesServices::GameGuiDrawPrimitivesServices(gui::GuiQuadPrimitiveState state,
    const gui::GuiTextDrawingBindings& drawing, gui::GuiTextPoint& translation,
    gui::GuiTextPoint& unitTextureCoordinate)
    : state(state), drawing(drawing), translation(translation),
      unitTextureCoordinate(unitTextureCoordinate) {
    if (!drawing.submit) throw std::invalid_argument("GUI primitives require the actual renderer submission");
}
GameGuiDrawPrimitivesServices::~GameGuiDrawPrimitivesServices() { Deactivate(); }
void GameGuiDrawPrimitivesServices::Activate() {
    if (activeGuiPrimitives && activeGuiPrimitives != this)
        throw std::logic_error("GUI primitives already composed");
    activeGuiPrimitives = this;
    prepareGuiPrimitives();
}
void GameGuiDrawPrimitivesServices::Deactivate() noexcept {
    if (activeGuiPrimitives == this) activeGuiPrimitives = nullptr;
}
GameGuiDrawPrimitivesServices& GameGuiDrawPrimitivesServices::Required() {
    if (!activeGuiPrimitives) throw std::logic_error("GUI primitives are not composed");
    return *activeGuiPrimitives;
}
void __fastcall DrawGameGuiTexturedRectangle(const gui::GuiTextPoint* firstUV,
    const gui::GuiTextPoint* lastUV, float left, float top, float right, float bottom) {
    prepareGuiPrimitives();
    primitiveTexturedRectangleKernel(firstUV, lastUV, left, top, right, bottom);
}
void __stdcall DrawGameGuiThickLine(float firstX, float firstY, float lastX,
    float lastY, float thickness) {
    prepareGuiPrimitives();
    primitiveThickLineKernel(firstX, firstY, lastX, lastY, thickness);
}
void __fastcall DrawGameGuiQuad(const gui::GuiTextPoint* first, const gui::GuiTextPoint* second,
    const gui::GuiTextPoint* third, const gui::GuiTextPoint* fourth,
    const gui::GuiTextPoint* firstUV, const gui::GuiTextPoint* secondUV,
    const gui::GuiTextPoint* thirdUV, const gui::GuiTextPoint* fourthUV) {
    prepareGuiPrimitives();
    primitiveQuadKernel(first, second, third, fourth, firstUV, secondUV, thirdUV, fourthUV);
}
}
