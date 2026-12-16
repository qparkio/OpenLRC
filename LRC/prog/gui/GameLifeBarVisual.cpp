#include "GameLifeBarVisual.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameHudState.h"
#include <cstring>
#include <new>
#include <stdexcept>
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::game {
namespace {
GameLifeBarServices* activeLifeBar = nullptr;
thread_local GameLifeBarVisual* drawingLifeBar = nullptr;
struct alignas(std::max_align_t) HostLifeBarOwner { void* reservation; };
struct LifeBarDrawFrame {
    GameLifeBarVisual* previous;
    explicit LifeBarDrawFrame(GameLifeBarVisual& visual) noexcept
        : previous(drawingLifeBar) {
        visual.NativeView().layout = visual.layout();
        drawingLifeBar = &visual;
    }
    ~LifeBarDrawFrame() noexcept { drawingLifeBar = previous; }
};
double __fastcall lifeLuaNumber(lua_State* state, std::int32_t index) { return lua_tonumber(state, index); }
const char* __fastcall lifeLuaString(lua_State* state, std::int32_t index) { return lua_tostring(state, index); }
std::int32_t __fastcall lifeLuaTop(lua_State* state) { return lua_gettop(state); }
void __fastcall lifeResolvePicture(const char* name, std::int32_t* output) { //006fd450
    const auto picture = GameLifeBarServices::Required().pictures.acquire(name);
    //The original overwrites the slot without first releasing its old ID.
    output[0] = picture.id;
    output[1] = picture.texture;
    std::memcpy(output + 2, picture.uv.data(), 0x20);
}
std::uint8_t __fastcall lifePictureDimensions(std::int32_t id, gui::GuiPicturePoint* texturePixels,
    gui::GuiPicturePoint* uvExtent) { //006fa954,RET4
    return GameLifeBarServices::Required().pictures.dimensions(id, *texturePixels, *uvExtent);
}
void __fastcall lifeSelectTexture(std::int32_t id) { //005cd388
    auto& services = GameLifeBarServices::Required();
    gui::SelectGuiRendererTexture(services.quads.draw, services.textures, id);
}
void __fastcall lifeSetColor(const std::uint32_t* color) { //005cefc0
    gui::SetGuiDrawColor(GameLifeBarServices::Required().quads.draw, *color);
}
void __fastcall lifeSubmit(gui::GuiTextVertex* vertices, std::int32_t vertexCount,
    std::int32_t* indices, std::int32_t triangleCount) { //005cde78,RET8
    auto& services = GameLifeBarServices::Required();
    gui::TransformAndSubmitGuiVertices(services.quads, services.drawing,
        vertices, vertexCount, indices, triangleCount);
}
void __fastcall lifeDrawChildren(NativeLifeBarRecord*, void*, void* context) { //005d9594,RET4
    drawingLifeBar->gui::GuiVisual::draw(context);
}
// BEGIN GAME LIFE BAR SOURCE KERNELS
const std::uint32_t lifeLiteral_008fc358[2]={0xa0000000u,0x3f91df46u};
const std::uint32_t lifeLiteral_008fc368=0x3c23d70au;
const std::uint32_t lifeLiteral_008fc36c=0x00000000u;
const std::uint32_t lifeLiteral_008fc370=0xbf800000u;
const std::uint32_t lifeLiteral_008fc374=0x3f800000u;
const std::uint32_t lifeLiteral_008fc378=0x3f060a92u;
const std::uint32_t lifeLiteral_008fc37c=0xbf060a92u;
const std::uint32_t lifeLiteral_008fc380=0x3c8efa35u;
const std::uint32_t lifeLiteral_008fc384=0x3f000000u;
const std::uint32_t lifeLiteral_008fc388=0x3f800000u;
__declspec(naked) void __fastcall lifeDrawKernel(NativeLifeBarRecord*,void*,void*) { //00519288
    __asm {
    lifeDrawKernel_00519288:
        PUSH edi
    lifeDrawKernel_00519289:
        PUSH esi
    lifeDrawKernel_0051928a:
        PUSH ebp
    lifeDrawKernel_0051928b:
        PUSH ebx
    lifeDrawKernel_0051928c:
        SUB esp, 0x44
    lifeDrawKernel_0051928f:
        MOV esi, ecx
    lifeDrawKernel_00519291:
        MOV eax, dword ptr [esi + 0xb8]
    lifeDrawKernel_00519297:
        AND eax, 1
    lifeDrawKernel_0051929a:
        CMP eax, 1
    lifeDrawKernel_0051929d:
        JE lifeDrawKernel_005196a2
    lifeDrawKernel_005192a3:
        MOV eax, dword ptr [esi + 0x108]
    lifeDrawKernel_005192a9:
        CMP eax, -1
    lifeDrawKernel_005192ac:
        JE lifeDrawKernel_005196a2
    lifeDrawKernel_005192b2:
        CALL SelectedGameHudVehicle
    lifeDrawKernel_005192b7:
        TEST eax, eax
    lifeDrawKernel_005192b9:
        JE lifeDrawKernel_005196a2
    lifeDrawKernel_005192bf:
        MOV eax, dword ptr [eax + 0x78c]
    lifeDrawKernel_005192c5:
        TEST eax, eax
    lifeDrawKernel_005192c7:
        JE lifeDrawKernel_005196a2
    lifeDrawKernel_005192cd:
        FLD dword ptr [eax + 0x1c]
    lifeDrawKernel_005192d0:
        FMUL dword ptr [lifeLiteral_008fc368]
    lifeDrawKernel_005192d6:
        FLD dword ptr [lifeLiteral_008fc36c]
    lifeDrawKernel_005192dc:
        FADD st(1), st(0)
    lifeDrawKernel_005192de:
        FXCH st(1)
    lifeDrawKernel_005192e0:
        FSTP dword ptr [esp + 4]
    lifeDrawKernel_005192e4:
        MOV ebx, dword ptr [esp + 4]
    lifeDrawKernel_005192e8:
        MOV edx, ebx
    lifeDrawKernel_005192ea:
        NOT edx
    lifeDrawKernel_005192ec:
        SAR edx, 0x1f
    lifeDrawKernel_005192ef:
        AND ebx, edx
    lifeDrawKernel_005192f1:
        MOV dword ptr [esp + 4], ebx
    lifeDrawKernel_005192f5:
        FLD dword ptr [lifeLiteral_008fc370]
    lifeDrawKernel_005192fb:
        FADD dword ptr [esp + 4]
    lifeDrawKernel_005192ff:
        FSTP dword ptr [esp + 4]
    lifeDrawKernel_00519303:
        MOV edi, dword ptr [esp + 4]
    lifeDrawKernel_00519307:
        MOV ebp, edi
    lifeDrawKernel_00519309:
        SAR ebp, 0x1f
    lifeDrawKernel_0051930c:
        AND edi, ebp
    lifeDrawKernel_0051930e:
        MOV dword ptr [esp + 4], edi
    lifeDrawKernel_00519312:
        FLD dword ptr [lifeLiteral_008fc374]
    lifeDrawKernel_00519318:
        FADD dword ptr [esp + 4]
    lifeDrawKernel_0051931c:
        FMUL dword ptr [esi + 0x148]
    lifeDrawKernel_00519322:
        FST dword ptr [esp + 0x40]
    lifeDrawKernel_00519326:
        FABS
    lifeDrawKernel_00519328:
        FLD dword ptr [lifeLiteral_008fc378]
    lifeDrawKernel_0051932e:
        FLD st(0)
    lifeDrawKernel_00519330:
        FDIVR st(0), st(2)
    lifeDrawKernel_00519332:
        FNSTCW word ptr [esp + 8]
    lifeDrawKernel_00519336:
        MOVZX eax, word ptr [esp + 8]
    lifeDrawKernel_0051933b:
        OR eax, 0xc00
    lifeDrawKernel_00519340:
        MOV dword ptr [esp + 0x10], eax
    lifeDrawKernel_00519344:
        FLDCW word ptr [esp + 0x10]
    lifeDrawKernel_00519348:
        FISTP dword ptr [esp + 0x18]
    lifeDrawKernel_0051934c:
        FLDCW word ptr [esp + 8]
    lifeDrawKernel_00519350:
        MOV edi, dword ptr [esp + 0x18]
    lifeDrawKernel_00519354:
        FILD dword ptr [esp + 0x18]
    lifeDrawKernel_00519358:
        FMUL dword ptr [lifeLiteral_008fc37c]
    lifeDrawKernel_0051935e:
        FADDP st(2), st(0)
    lifeDrawKernel_00519360:
        FXCH st(1)
    lifeDrawKernel_00519362:
        FCOMP dword ptr [lifeLiteral_008fc380]
    lifeDrawKernel_00519368:
        FNSTSW ax
    lifeDrawKernel_0051936a:
        SAHF
    lifeDrawKernel_0051936b:
        JBE lifeDrawKernel_0051936e
    lifeDrawKernel_0051936d:
        INC edi
    lifeDrawKernel_0051936e:
        LEA ebx, [edi + 2]
    lifeDrawKernel_00519371:
        CMP ebx, dword ptr [esi + 0xec]
    lifeDrawKernel_00519377:
        JNE lifeDrawKernel_00519384
    lifeDrawKernel_00519379:
        LEA ebp, [esi + 0xf8]
    lifeDrawKernel_0051937f:
        JMP lifeDrawKernel_005194b5
    lifeDrawKernel_00519384:
        FSTP st(1)
    lifeDrawKernel_00519386:
        FSTP st(0)
    lifeDrawKernel_00519388:
        CMP ebx, dword ptr [esi + 0xe8]
    lifeDrawKernel_0051938e:
        JG lifeDrawKernel_00519398
    lifeDrawKernel_00519390:
        MOV dword ptr [esi + 0xec], ebx
    lifeDrawKernel_00519396:
        JMP lifeDrawKernel_005193e3
    lifeDrawKernel_00519398:
        MOV ecx, dword ptr [esi + 0xf4]
    lifeDrawKernel_0051939e:
        LEA eax, [ebx + ebx*4]
    lifeDrawKernel_005193a1:
        ADD eax, eax
    lifeDrawKernel_005193a3:
        MOV dword ptr [esp + 0x34], ecx
    lifeDrawKernel_005193a7:
        ADD eax, eax
    lifeDrawKernel_005193a9:
        MOV edx, dword ptr [ecx]
    lifeDrawKernel_005193ab:
        PUSH eax
    lifeDrawKernel_005193ac:
        PUSH dword ptr [esi + 0xf0]
    lifeDrawKernel_005193b2:
        CALL dword ptr [edx + 0x20]
    lifeDrawKernel_005193b5:
        MOV ebp, eax
    lifeDrawKernel_005193b7:
        MOV ecx, dword ptr [esp + 0x34]
    lifeDrawKernel_005193bb:
        MOV edx, dword ptr [ecx]
    lifeDrawKernel_005193bd:
        PUSH ebp
    lifeDrawKernel_005193be:
        CALL dword ptr [edx + 8]
    lifeDrawKernel_005193c1:
        MOV edx, eax
    lifeDrawKernel_005193c3:
        TEST ebp, ebp
    lifeDrawKernel_005193c5:
        JE lifeDrawKernel_005193e3
    lifeDrawKernel_005193c7:
        MOV dword ptr [esi + 0xec], ebx
    lifeDrawKernel_005193cd:
        MOV eax, 0xcccccccd
    lifeDrawKernel_005193d2:
        MUL edx
    lifeDrawKernel_005193d4:
        SHR edx, 4
    lifeDrawKernel_005193d7:
        MOV dword ptr [esi + 0xe8], edx
    lifeDrawKernel_005193dd:
        MOV dword ptr [esi + 0xf0], ebp
    lifeDrawKernel_005193e3:
        LEA ebp, [esi + 0xf8]
    lifeDrawKernel_005193e9:
        LEA eax, [edi + edi]
    lifeDrawKernel_005193ec:
        ADD eax, edi
    lifeDrawKernel_005193ee:
        MOV dword ptr [esp + 0x3c], eax
    lifeDrawKernel_005193f2:
        CMP eax, dword ptr [ebp]
    lifeDrawKernel_005193f5:
        JG lifeDrawKernel_005193fc
    lifeDrawKernel_005193f7:
        MOV dword ptr [ebp + 4], eax
    lifeDrawKernel_005193fa:
        JMP lifeDrawKernel_00519444
    lifeDrawKernel_005193fc:
        MOV ecx, dword ptr [ebp + 0xc]
    lifeDrawKernel_005193ff:
        LEA eax, [edi + edi]
    lifeDrawKernel_00519402:
        ADD eax, eax
    lifeDrawKernel_00519404:
        MOV dword ptr [esp + 0x34], ecx
    lifeDrawKernel_00519408:
        LEA edx, [eax + eax]
    lifeDrawKernel_0051940b:
        ADD edx, eax
    lifeDrawKernel_0051940d:
        MOV eax, dword ptr [ecx]
    lifeDrawKernel_0051940f:
        PUSH edx
    lifeDrawKernel_00519410:
        PUSH dword ptr [ebp + 8]
    lifeDrawKernel_00519413:
        CALL dword ptr [eax + 0x20]
    lifeDrawKernel_00519416:
        MOV dword ptr [esp + 0x38], eax
    lifeDrawKernel_0051941a:
        MOV ecx, dword ptr [esp + 0x34]
    lifeDrawKernel_0051941e:
        MOV eax, dword ptr [ecx]
    lifeDrawKernel_00519420:
        MOV edx, dword ptr [esp + 0x38]
    lifeDrawKernel_00519424:
        PUSH edx
    lifeDrawKernel_00519425:
        CALL dword ptr [eax + 8]
    lifeDrawKernel_00519428:
        MOV edx, dword ptr [esp + 0x38]
    lifeDrawKernel_0051942c:
        TEST edx, edx
    lifeDrawKernel_0051942e:
        JE lifeDrawKernel_00519444
    lifeDrawKernel_00519430:
        MOV edx, dword ptr [esp + 0x3c]
    lifeDrawKernel_00519434:
        SHR eax, 2
    lifeDrawKernel_00519437:
        MOV dword ptr [ebp + 4], edx
    lifeDrawKernel_0051943a:
        MOV dword ptr [ebp], eax
    lifeDrawKernel_0051943d:
        MOV eax, dword ptr [esp + 0x38]
    lifeDrawKernel_00519441:
        MOV dword ptr [ebp + 8], eax
    lifeDrawKernel_00519444:
        XOR edx, edx
    lifeDrawKernel_00519446:
        TEST ebx, ebx
    lifeDrawKernel_00519448:
        JLE lifeDrawKernel_00519476
    lifeDrawKernel_0051944a:
        LEA eax, [edx + edx*4]
    lifeDrawKernel_0051944d:
        ADD eax, eax
    lifeDrawKernel_0051944f:
        ADD eax, eax
    lifeDrawKernel_00519451:
        MOV dword ptr [esp + 0x20], edi
    lifeDrawKernel_00519455:
        MOV ecx, 0xffff
    lifeDrawKernel_0051945a:
        OR ecx, 0xffff0000
    lifeDrawKernel_00519460:
        MOV edi, dword ptr [esi + 0xf0]
    lifeDrawKernel_00519466:
        MOV dword ptr [eax + edi + 8], ecx
    lifeDrawKernel_0051946a:
        ADD eax, 0x14
    lifeDrawKernel_0051946d:
        INC edx
    lifeDrawKernel_0051946e:
        CMP edx, ebx
    lifeDrawKernel_00519470:
        JL lifeDrawKernel_00519455
    lifeDrawKernel_00519472:
        MOV edi, dword ptr [esp + 0x20]
    lifeDrawKernel_00519476:
        XOR edx, edx
    lifeDrawKernel_00519478:
        TEST edi, edi
    lifeDrawKernel_0051947a:
        JLE lifeDrawKernel_005196ac
    lifeDrawKernel_00519480:
        LEA ecx, [edx + edx]
    lifeDrawKernel_00519483:
        ADD ecx, edx
    lifeDrawKernel_00519485:
        MOV ebx, dword ptr [ebp + 8]
    lifeDrawKernel_00519488:
        MOV dword ptr [ebx + ecx*4], 0
    lifeDrawKernel_0051948f:
        LEA eax, [edx + 1]
    lifeDrawKernel_00519492:
        MOV ebx, dword ptr [ebp + 8]
    lifeDrawKernel_00519495:
        MOV dword ptr [ebx + ecx*4 + 4], eax
    lifeDrawKernel_00519499:
        ADD edx, 2
    lifeDrawKernel_0051949c:
        MOV ebx, dword ptr [ebp + 8]
    lifeDrawKernel_0051949f:
        MOV dword ptr [ebx + ecx*4 + 8], edx
    lifeDrawKernel_005194a3:
        MOV edx, eax
    lifeDrawKernel_005194a5:
        CMP eax, edi
    lifeDrawKernel_005194a7:
        JL lifeDrawKernel_00519480
    lifeDrawKernel_005194a9:
        FLD dword ptr [lifeLiteral_008fc36c]
    lifeDrawKernel_005194af:
        FLD dword ptr [lifeLiteral_008fc378]
    lifeDrawKernel_005194b5:
        FLD dword ptr [esi + 0xc]
    lifeDrawKernel_005194b8:
        MOV edx, dword ptr [esi + 0xf0]
    lifeDrawKernel_005194be:
        FMUL dword ptr [lifeLiteral_008fc384]
    lifeDrawKernel_005194c4:
        FLD dword ptr [esi + 4]
    lifeDrawKernel_005194c7:
        FADD st(0), st(1)
    lifeDrawKernel_005194c9:
        FLD dword ptr [esi + 0x10]
    lifeDrawKernel_005194cc:
        FMUL dword ptr [lifeLiteral_008fc384]
    lifeDrawKernel_005194d2:
        FLD dword ptr [esi + 8]
    lifeDrawKernel_005194d5:
        FADD st(0), st(1)
    lifeDrawKernel_005194d7:
        FXCH st(2)
    lifeDrawKernel_005194d9:
        FST dword ptr [edx]
    lifeDrawKernel_005194db:
        FXCH st(2)
    lifeDrawKernel_005194dd:
        FST dword ptr [edx + 4]
    lifeDrawKernel_005194e0:
        MOV edx, dword ptr [esi + 0xf0]
    lifeDrawKernel_005194e6:
        MOV ebx, dword ptr [esi + 0x13c]
    lifeDrawKernel_005194ec:
        MOV dword ptr [edx + 0xc], ebx
    lifeDrawKernel_005194ef:
        MOV eax, dword ptr [esi + 0x140]
    lifeDrawKernel_005194f5:
        MOV dword ptr [edx + 0x10], eax
    lifeDrawKernel_005194f8:
        MOV eax, dword ptr [esi + 0xf0]
    lifeDrawKernel_005194fe:
        FLD dword ptr [esi + 0x144]
    lifeDrawKernel_00519504:
        FSINCOS
    lifeDrawKernel_00519506:
        FMUL st(0), st(5)
    lifeDrawKernel_00519508:
        FXCH st(1)
    lifeDrawKernel_0051950a:
        FMUL st(0), st(3)
    lifeDrawKernel_0051950c:
        FXCH st(1)
    lifeDrawKernel_0051950e:
        FADD st(0), st(4)
    lifeDrawKernel_00519510:
        FXCH st(1)
    lifeDrawKernel_00519512:
        FADD st(0), st(2)
    lifeDrawKernel_00519514:
        FXCH st(1)
    lifeDrawKernel_00519516:
        FSTP dword ptr [eax + 0x14]
    lifeDrawKernel_00519519:
        FSTP dword ptr [eax + 0x18]
    lifeDrawKernel_0051951c:
        MOV eax, dword ptr [esi + 0xf0]
    lifeDrawKernel_00519522:
        FLD dword ptr [esi + 0x144]
    lifeDrawKernel_00519528:
        FSINCOS
    lifeDrawKernel_0051952a:
        FMUL dword ptr [esi + 0x14c]
    lifeDrawKernel_00519530:
        FXCH st(1)
    lifeDrawKernel_00519532:
        FMUL dword ptr [esi + 0x150]
    lifeDrawKernel_00519538:
        FXCH st(1)
    lifeDrawKernel_0051953a:
        FADD dword ptr [esi + 0x13c]
    lifeDrawKernel_00519540:
        FXCH st(1)
    lifeDrawKernel_00519542:
        FADD dword ptr [esi + 0x140]
    lifeDrawKernel_00519548:
        FXCH st(1)
    lifeDrawKernel_0051954a:
        FSTP dword ptr [eax + 0x20]
    lifeDrawKernel_0051954d:
        FSTP dword ptr [eax + 0x24]
    lifeDrawKernel_00519550:
        FLD st(4)
    lifeDrawKernel_00519552:
        FLD dword ptr [esi + 0x148]
    lifeDrawKernel_00519558:
        FCOM st(7)
    lifeDrawKernel_0051955a:
        FNSTSW ax
    lifeDrawKernel_0051955c:
        SAHF
    lifeDrawKernel_0051955d:
        JAE lifeDrawKernel_00519569
    lifeDrawKernel_0051955f:
        FSTP st(1)
    lifeDrawKernel_00519561:
        FLD dword ptr [lifeLiteral_008fc37c]
    lifeDrawKernel_00519567:
        FXCH st(1)
    lifeDrawKernel_00519569:
        XOR edx, edx
    lifeDrawKernel_0051956b:
        TEST edi, edi
    lifeDrawKernel_0051956d:
        JLE lifeDrawKernel_005196bd
    lifeDrawKernel_00519573:
        FXCH st(2)
    lifeDrawKernel_00519575:
        FSTP dword ptr [esp + 0x28]
    lifeDrawKernel_00519579:
        FXCH st(2)
    lifeDrawKernel_0051957b:
        FSTP dword ptr [esp + 0x30]
    lifeDrawKernel_0051957f:
        FXCH st(3)
    lifeDrawKernel_00519581:
        FSTP dword ptr [esp + 0x2c]
    lifeDrawKernel_00519585:
        FXCH st(3)
    lifeDrawKernel_00519587:
        FSTP dword ptr [esp + 0x24]
    lifeDrawKernel_0051958b:
        FLD dword ptr [esp + 0x40]
    lifeDrawKernel_0051958f:
        JMP lifeDrawKernel_0051959b
    lifeDrawKernel_00519591:
        FLD dword ptr [esi + 0x148]
    lifeDrawKernel_00519597:
        FXCH st(2)
    lifeDrawKernel_00519599:
        FXCH st(1)
    lifeDrawKernel_0051959b:
        FXCH st(2)
    lifeDrawKernel_0051959d:
        FCOM st(4)
    lifeDrawKernel_0051959f:
        FNSTSW ax
    lifeDrawKernel_005195a1:
        SAHF
    lifeDrawKernel_005195a2:
        JBE lifeDrawKernel_005195b1
    lifeDrawKernel_005195a4:
        FCOM st(3)
    lifeDrawKernel_005195a6:
        FNSTSW ax
    lifeDrawKernel_005195a8:
        SAHF
    lifeDrawKernel_005195a9:
        JAE lifeDrawKernel_005195b1
    lifeDrawKernel_005195ab:
        FSTP st(3)
    lifeDrawKernel_005195ad:
        FLD st(2)
    lifeDrawKernel_005195af:
        JMP lifeDrawKernel_005195c5
    lifeDrawKernel_005195b1:
        FCOM st(4)
    lifeDrawKernel_005195b3:
        FNSTSW ax
    lifeDrawKernel_005195b5:
        SAHF
    lifeDrawKernel_005195b6:
        FXCH st(3)
    lifeDrawKernel_005195b8:
        JAE lifeDrawKernel_005195c5
    lifeDrawKernel_005195ba:
        FCOM st(3)
    lifeDrawKernel_005195bc:
        FNSTSW ax
    lifeDrawKernel_005195be:
        SAHF
    lifeDrawKernel_005195bf:
        JAE lifeDrawKernel_005195c5
    lifeDrawKernel_005195c1:
        FSTP st(0)
    lifeDrawKernel_005195c3:
        FLD st(2)
    lifeDrawKernel_005195c5:
        FSTP st(3)
    lifeDrawKernel_005195c7:
        FLD st(2)
    lifeDrawKernel_005195c9:
        LEA eax, [edx + edx*4]
    lifeDrawKernel_005195cc:
        MOV ecx, dword ptr [esi + 0xf0]
    lifeDrawKernel_005195d2:
        FADD dword ptr [esi + 0x144]
    lifeDrawKernel_005195d8:
        FSINCOS
    lifeDrawKernel_005195da:
        FLD dword ptr [esp + 0x2c]
    lifeDrawKernel_005195de:
        FMUL st(0), st(1)
    lifeDrawKernel_005195e0:
        FADD st(0), st(3)
    lifeDrawKernel_005195e2:
        FLD dword ptr [esp + 0x30]
    lifeDrawKernel_005195e6:
        FMUL st(0), st(3)
    lifeDrawKernel_005195e8:
        FADD dword ptr [esp + 0x28]
    lifeDrawKernel_005195ec:
        FXCH st(1)
    lifeDrawKernel_005195ee:
        FSTP dword ptr [ecx + eax*4 + 0x28]
    lifeDrawKernel_005195f2:
        FSTP dword ptr [ecx + eax*4 + 0x2c]
    lifeDrawKernel_005195f6:
        MOV ebx, dword ptr [esi + 0xf0]
    lifeDrawKernel_005195fc:
        FLD dword ptr [esi + 0x14c]
    lifeDrawKernel_00519602:
        FMULP st(1), st(0)
    lifeDrawKernel_00519604:
        FLD dword ptr [esi + 0x150]
    lifeDrawKernel_0051960a:
        FMULP st(2), st(0)
    lifeDrawKernel_0051960c:
        FADD dword ptr [esi + 0x13c]
    lifeDrawKernel_00519612:
        FXCH st(1)
    lifeDrawKernel_00519614:
        FADD dword ptr [esi + 0x140]
    lifeDrawKernel_0051961a:
        FXCH st(1)
    lifeDrawKernel_0051961c:
        FSTP dword ptr [ebx + eax*4 + 0x34]
    lifeDrawKernel_00519620:
        FSTP dword ptr [ebx + eax*4 + 0x38]
    lifeDrawKernel_00519624:
        FXCH st(1)
    lifeDrawKernel_00519626:
        FCOM st(3)
    lifeDrawKernel_00519628:
        FNSTSW ax
    lifeDrawKernel_0051962a:
        SAHF
    lifeDrawKernel_0051962b:
        JBE lifeDrawKernel_00519633
    lifeDrawKernel_0051962d:
        FLD dword ptr [esp + 0x24]
    lifeDrawKernel_00519631:
        JMP lifeDrawKernel_00519639
    lifeDrawKernel_00519633:
        FLD dword ptr [lifeLiteral_008fc37c]
    lifeDrawKernel_00519639:
        FADDP st(3), st(0)
    lifeDrawKernel_0051963b:
        INC edx
    lifeDrawKernel_0051963c:
        CMP edx, edi
    lifeDrawKernel_0051963e:
        JL lifeDrawKernel_00519591
    lifeDrawKernel_00519644:
        FSTP st(2)
    lifeDrawKernel_00519646:
        FSTP st(0)
    lifeDrawKernel_00519648:
        FSTP st(1)
    lifeDrawKernel_0051964a:
        FSTP st(0)
    lifeDrawKernel_0051964c:
        MOV ecx, dword ptr [esi + 0x10c]
    lifeDrawKernel_00519652:
        CALL lifeSelectTexture
    lifeDrawKernel_00519657:
        MOV eax, 0xff
    lifeDrawKernel_0051965c:
        LEA ecx, [esp]
    lifeDrawKernel_0051965f:
        MOV byte ptr [esp], al
    lifeDrawKernel_00519662:
        MOV byte ptr [esp + 1], al
    lifeDrawKernel_00519666:
        MOV byte ptr [esp + 2], al
    lifeDrawKernel_0051966a:
        MOV byte ptr [esp + 3], al
    lifeDrawKernel_0051966e:
        CALL lifeSetColor
    lifeDrawKernel_00519673:
        MOV ebx, dword ptr [ebp + 4]
    lifeDrawKernel_00519676:
        MOV eax, 0x55555556
    lifeDrawKernel_0051967b:
        MOV ecx, dword ptr [esi + 0xf0]
    lifeDrawKernel_00519681:
        IMUL ebx
    lifeDrawKernel_00519683:
        SAR ebx, 0x1f
    lifeDrawKernel_00519686:
        SUB edx, ebx
    lifeDrawKernel_00519688:
        PUSH edx
    lifeDrawKernel_00519689:
        PUSH dword ptr [ebp + 8]
    lifeDrawKernel_0051968c:
        MOV edx, dword ptr [esi + 0xec]
    lifeDrawKernel_00519692:
        CALL lifeSubmit
    lifeDrawKernel_00519697:
        PUSH dword ptr [esp + 0x58]
    lifeDrawKernel_0051969b:
        MOV ecx, esi
    lifeDrawKernel_0051969d:
        CALL lifeDrawChildren
    lifeDrawKernel_005196a2:
        ADD esp, 0x44
    lifeDrawKernel_005196a5:
        POP ebx
    lifeDrawKernel_005196a6:
        POP ebp
    lifeDrawKernel_005196a7:
        POP esi
    lifeDrawKernel_005196a8:
        POP edi
    lifeDrawKernel_005196a9:
        RET 4
    lifeDrawKernel_005196ac:
        FLD dword ptr [lifeLiteral_008fc36c]
    lifeDrawKernel_005196b2:
        FLD dword ptr [lifeLiteral_008fc378]
    lifeDrawKernel_005196b8:
        JMP lifeDrawKernel_005194b5
    lifeDrawKernel_005196bd:
        FSTP st(0)
    lifeDrawKernel_005196bf:
        FSTP st(0)
    lifeDrawKernel_005196c1:
        FSTP st(2)
    lifeDrawKernel_005196c3:
        FSTP st(4)
    lifeDrawKernel_005196c5:
        FSTP st(2)
    lifeDrawKernel_005196c7:
        FSTP st(1)
    lifeDrawKernel_005196c9:
        FSTP st(1)
    lifeDrawKernel_005196cb:
        FSTP st(0)
    lifeDrawKernel_005196cd:
        JMP lifeDrawKernel_0051964c
    }
}
__declspec(naked) std::int32_t __fastcall lifeParametersKernel(NativeLifeBarRecord*,void*,lua_State*) { //005196d4
    __asm {
    lifeParametersKernel_005196d4:
        PUSH esi
    lifeParametersKernel_005196d5:
        PUSH ebx
    lifeParametersKernel_005196d6:
        SUB esp, 0x28
    lifeParametersKernel_005196d9:
        MOV esi, ecx
    lifeParametersKernel_005196db:
        MOV ebx, dword ptr [esp + 0x34]
    lifeParametersKernel_005196df:
        MOV ecx, ebx
    lifeParametersKernel_005196e1:
        CALL lifeLuaTop
    lifeParametersKernel_005196e6:
        MOV ecx, ebx
    lifeParametersKernel_005196e8:
        MOV edx, 1
    lifeParametersKernel_005196ed:
        CALL lifeLuaString
    lifeParametersKernel_005196f2:
        LEA edx, [esi + 0x108]
    lifeParametersKernel_005196f8:
        MOV ecx, eax
    lifeParametersKernel_005196fa:
        CALL lifeResolvePicture
    lifeParametersKernel_005196ff:
        MOV ecx, ebx
    lifeParametersKernel_00519701:
        MOV edx, 2
    lifeParametersKernel_00519706:
        CALL lifeLuaNumber
    lifeParametersKernel_0051970b:
        FSTP qword ptr [esp + 0x10]
    lifeParametersKernel_0051970f:
        MOV ecx, ebx
    lifeParametersKernel_00519711:
        MOV edx, 3
    lifeParametersKernel_00519716:
        CALL lifeLuaNumber
    lifeParametersKernel_0051971b:
        FSTP qword ptr [esp + 8]
    lifeParametersKernel_0051971f:
        MOV ecx, ebx
    lifeParametersKernel_00519721:
        MOV edx, 4
    lifeParametersKernel_00519726:
        CALL lifeLuaNumber
    lifeParametersKernel_0051972b:
        FSTP qword ptr [esp]
    lifeParametersKernel_0051972e:
        LEA eax, [esp + 0x18]
    lifeParametersKernel_00519732:
        MOV ecx, dword ptr [esi + 0x108]
    lifeParametersKernel_00519738:
        PUSH eax
    lifeParametersKernel_00519739:
        LEA edx, [esp + 0x24]
    lifeParametersKernel_0051973d:
        CALL lifePictureDimensions
    lifeParametersKernel_00519742:
        MOVZX eax, al
    lifeParametersKernel_00519745:
        TEST eax, eax
    lifeParametersKernel_00519747:
        JE lifeParametersKernel_0051979e
    lifeParametersKernel_00519749:
        FLD dword ptr [lifeLiteral_008fc388]
    lifeParametersKernel_0051974f:
        FLD dword ptr [esp + 0x20]
    lifeParametersKernel_00519753:
        FDIVR st(0), st(1)
    lifeParametersKernel_00519755:
        FLD qword ptr [esp + 0x10]
    lifeParametersKernel_00519759:
        FMULP st(1), st(0)
    lifeParametersKernel_0051975b:
        FLD dword ptr [esp + 0x24]
    lifeParametersKernel_0051975f:
        FDIVP st(2), st(0)
    lifeParametersKernel_00519761:
        FLD qword ptr [esp + 8]
    lifeParametersKernel_00519765:
        FMULP st(2), st(0)
    lifeParametersKernel_00519767:
        FADD dword ptr [esi + 0x110]
    lifeParametersKernel_0051976d:
        FXCH st(1)
    lifeParametersKernel_0051976f:
        FADD dword ptr [esi + 0x114]
    lifeParametersKernel_00519775:
        FXCH st(1)
    lifeParametersKernel_00519777:
        FSTP dword ptr [esi + 0x13c]
    lifeParametersKernel_0051977d:
        FSTP dword ptr [esi + 0x140]
    lifeParametersKernel_00519783:
        FLD dword ptr [esp + 0x20]
    lifeParametersKernel_00519787:
        FLD qword ptr [esp]
    lifeParametersKernel_0051978a:
        FDIVR st(1), st(0)
    lifeParametersKernel_0051978c:
        FXCH st(1)
    lifeParametersKernel_0051978e:
        FSTP dword ptr [esi + 0x14c]
    lifeParametersKernel_00519794:
        FDIV dword ptr [esp + 0x24]
    lifeParametersKernel_00519798:
        FSTP dword ptr [esi + 0x150]
    lifeParametersKernel_0051979e:
        MOV ecx, ebx
    lifeParametersKernel_005197a0:
        MOV edx, 5
    lifeParametersKernel_005197a5:
        CALL lifeLuaNumber
    lifeParametersKernel_005197aa:
        FLD qword ptr [lifeLiteral_008fc358]
    lifeParametersKernel_005197b0:
        FMULP st(1), st(0)
    lifeParametersKernel_005197b2:
        MOV ecx, ebx
    lifeParametersKernel_005197b4:
        FSTP dword ptr [esi + 0x144]
    lifeParametersKernel_005197ba:
        MOV edx, 6
    lifeParametersKernel_005197bf:
        CALL lifeLuaNumber
    lifeParametersKernel_005197c4:
        FMUL qword ptr [lifeLiteral_008fc358]
    lifeParametersKernel_005197ca:
        XOR eax, eax
    lifeParametersKernel_005197cc:
        FSTP dword ptr [esi + 0x148]
    lifeParametersKernel_005197d2:
        ADD esp, 0x28
    lifeParametersKernel_005197d5:
        POP ebx
    lifeParametersKernel_005197d6:
        POP esi
    lifeParametersKernel_005197d7:
        RET 4
    }
}
// END GAME LIFE BAR SOURCE KERNELS
struct TableCleanup {
    void* storage;
    NativeScoreAllocator* allocator;
    bool active = true;
    ~TableCleanup() noexcept(false) { if (active) Release(); }
    void Release() { active = false; if (storage) allocator->methods->release(allocator, storage); }
};
GameLifeBarVisual* self(lua_State* state) {
    auto* value = dynamic_cast<GameLifeBarVisual*>(gui::readGuiVisualLua(state, 1));
    if (!value) { luaL_typerror(state, 1, "LifeBarVisual"); throw std::logic_error("Lua type error returned"); }
    lua_remove(state, 1);
    return value;
}
int setParameters(lua_State* state) { //0051bd70 invokes descriptor0092acf8
    return self(state)->SetParameters(state);
}
int construct(lua_State* state) { //0051c6f8
    lua_remove(state, 1);
    auto& services = GameLifeBarServices::Required();
    auto* allocator = services.foundation.DefaultAllocator();
    void* reservation = allocator->methods->allocate(allocator, 0x158);
    if (!reservation) { lua_pushnil(state); return 1; }
    GameLifeBarVisual* visual;
    try { visual = new(reservation) GameLifeBarVisual(services); }
    catch (...) { services.foundation.ReleaseAnyMemory(reservation); throw; }
    visual->NativeView().luaOwned = 1;
    gui::pushOwnedGuiVisualLua(state, visual);
    return 1;
}
}
GameLifeBarServices::GameLifeBarServices(GameFoundationBridge& foundation,
    gui::GuiVisualLuaContext& visuals, gui::GuiPictureResources& pictures,
    gui::GuiQuadPrimitiveState quads, const gui::GuiTextDrawingBindings& drawing,
    const gui::GuiTextureSelectionBindings& textures)
    : foundation(foundation), visuals(visuals), pictures(pictures), quads(quads),
      drawing(drawing), textures(textures) {
    if (!drawing.submit || !textures.acquire || !textures.release)
        throw std::invalid_argument("LifeBar requires actual GUI renderer and texture services");
}
GameLifeBarServices::~GameLifeBarServices() { Deactivate(); }
void GameLifeBarServices::Activate() {
    if (activeLifeBar && activeLifeBar != this) throw std::logic_error("LifeBar already composed");
    activeLifeBar = this;
}
void GameLifeBarServices::Deactivate() noexcept { if (activeLifeBar == this) activeLifeBar = nullptr; }
GameLifeBarServices& GameLifeBarServices::Required() {
    if (!activeLifeBar) throw std::logic_error("LifeBar services are not composed");
    return *activeLifeBar;
}
void* GameLifeBarVisual::operator new(std::size_t size, void* reservation) {
    auto* owner = static_cast<HostLifeBarOwner*>(::operator new(sizeof(HostLifeBarOwner) + size));
    owner->reservation = reservation;
    return owner + 1;
}
void GameLifeBarVisual::operator delete(void* value) {
    auto* owner = static_cast<HostLifeBarOwner*>(value) - 1;
    auto* reservation = owner->reservation;
    ::operator delete(owner);
    GameLifeBarServices::Required().foundation.ReleaseAnyMemory(reservation); //007a792c after base destruction
}
void GameLifeBarVisual::operator delete(void* value, void*) {
    ::operator delete(static_cast<HostLifeBarOwner*>(value) - 1); //caller releases unfinished reservation
}
GameLifeBarVisual::GameLifeBarVisual(GameLifeBarServices& services)
    : GuiVisual(services.visuals), services_(services) { //005191b8
    layout_.properties.virtualTable = 0x9d3b98; //identity token, never called as a PE address
    native_.layout = layout_;
    native_.vertices.initialize(services.foundation.ScoreAllocator());
    native_.indices.initialize(services.foundation.ScoreAllocator());
    native_.pictureId = native_.textureId = -1;
    for (auto& point : native_.textureCoordinates) point = {0.0f, 0.0f};
    native_.color = 0xffffffff;
    native_.field134 = native_.field138 = 0;
    native_.radiusU = native_.radiusV = native_.field154 = 0.0f;
    //No writes to+13c/+140/+144/+148, padding, or ownership until Lua wrapping.
}
GameLifeBarVisual::~GameLifeBarVisual() noexcept(false) { //00518ea4
    layout_.properties.virtualTable = 0x9d3b98;
    TableCleanup vertices{native_.vertices.entries, native_.vertices.allocator};
    TableCleanup indices{native_.indices.entries, native_.indices.allocator};
    services_.pictures.release(native_.pictureId); //006fa744 before both arrays
    indices.Release();
    vertices.Release();
    //Existing GuiVisual destructor then executes the full WidgetVisual owner.
}
const char* GameLifeBarVisual::ClassName() const { return "LifeBarVisual"; } //Lua family identity; native+30 returnsGuiVisual
void GameLifeBarVisual::draw(void* context) {
    LifeBarDrawFrame frame(*this);
    lifeDrawKernel(&native_, nullptr, context);
}
std::int32_t GameLifeBarVisual::SetParameters(lua_State* state) {
    return lifeParametersKernel(&native_, nullptr, state);
}
void RegisterLifeBarVisualLua(lua_State* state) { //LifeBar class portion of0052017c
    auto& services = GameLifeBarServices::Required();
    gui::bindGuiVisualLuaContext(state, services.visuals);
    gui::registerGuiVisualLuaClass(state, "LifeBarVisual", "GuiVisual", &construct);
    lua_getglobal(state, "LifeBarVisual");
    lua_pushliteral(state, "setParams"); lua_pushcfunction(state, &setParameters); lua_settable(state, -3);
    lua_pop(state, 1);
}
}
