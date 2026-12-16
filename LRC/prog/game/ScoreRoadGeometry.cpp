#include "ScoreRoadGeometry.h"
#include <cstring>

// Literal words are decoded from the original PE, never decimal approximations.
// Kernels retain native x87 operand direction, scratch stores and live returns.
namespace {
const std::uint32_t roadLiteral_008f9ca8 = 0x00000000u;
const std::uint32_t roadLiteral_008fa330 = 0x3f800000u;
const std::uint32_t roadLiteral_008fa334 = 0x40400000u;
const std::uint32_t roadLiteral_008fa338 = 0x40000000u;
const std::uint32_t roadLiteral_008fbbc8 = 0x00000000u;
const std::uint32_t roadLiteral_008fbbcc = 0xb8d1b717u;
const std::uint32_t roadLiteral_008fbbd0 = 0x3f800000u;
const std::uint32_t roadLiteral_008fbbd4 = 0x40c00000u;
const std::uint32_t roadLiteral_008fbbd8 = 0x40000000u;
const std::uint32_t roadLiteral_008fbbdc = 0x40400000u;
const std::uint32_t roadLiteral_008fbbe4 = 0x00000000u;
const std::uint32_t roadLiteral_008fbbe8 = 0xb8d1b717u;
const std::uint32_t roadLiteral_008fbbec = 0x3f800000u;
const std::uint32_t roadLiteral_008fbbf0 = 0x40c00000u;
const std::uint32_t roadLiteral_008fbbf4 = 0x40000000u;
const std::uint32_t roadLiteral_008fbbf8 = 0x40400000u;
}

void NativeScoreRoadRegistry::initialize(NativeScoreAllocator* allocator) {
    resetAreas.initialize(allocator);
    roads.initialize(allocator);
    field24.initialize(allocator);
    defaultLeftWidth = defaultRightWidth = 3.5f;
    startParameter = 0.0f;
    // Original 00458e14 leaves +20 as its existing global/object state.
}

NativeScoreRoad* NativeScoreRoadRegistry::getRoad(std::int32_t roadId) const {
    if (roadId < 1) return defaultRoad;
    return roadId < roads.count ? roads.entries[roadId] : nullptr;
}

NativeScoreSpline* NativeScoreRoadRegistry::findSpline(std::int32_t roadId) const {
    const auto* road = getRoad(roadId);
    return road && road->splines.count != 0 ? road->splines.entries[0] : nullptr;
}

float NativeScoreRoadRegistry::TrackLength(std::int32_t roadId) const {
    const auto* spline = findSpline(roadId);
    if (spline) return spline->length;
    float fallback;
    const std::uint32_t bits = 0x00000000u;
    std::memcpy(&fallback, &bits, sizeof(fallback));
    return fallback;
}

// 0043d314, thiscall(path, hint, distance), RET8, result remains live in ST0.
__declspec(naked) float __thiscall NativeScorePath::curvature(std::int32_t, float) {
    __asm {
        push edi
        push esi
        push ebp
        push ebx
        push esi
        mov esi, ecx
        mov ebx, dword ptr [esp + 0x18]
        test ebx, ebx
        jl road_0043d360
        lea ebp, [esi + 0x10]
        mov edx, dword ptr [ebp + 8]
        lea ecx, [ebx + ebx]
        lea edi, [ecx + ecx]
        add edi, edx
        fld dword ptr [esp + 0x1c]
        fcomp dword ptr [edi]
        fnstsw ax
        sahf
        jb road_0043d366
        mov eax, dword ptr [esi + 8]
        mov ecx, dword ptr [eax + ecx*2]
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 4]
        fld dword ptr [edi]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x1c]
        fcompp
        fnstsw ax
        sahf
        jbe road_0043d35b
        mov edx, dword ptr [ebp + 8]
        jmp road_0043d366
    road_0043d35b:
        mov edx, dword ptr [ebp + 8]
        jmp road_0043d3d9
    road_0043d360:
        lea ebp, [esi + 0x10]
        mov edx, dword ptr [ebp + 8]
    road_0043d366:
        fld dword ptr [esp + 0x1c]
        fcomp dword ptr [roadLiteral_008f9ca8]
        fnstsw ax
        sahf
        jb road_0043d3d7
        fld dword ptr [esp + 0x1c]
        fcomp dword ptr [esi + 0x20]
        fnstsw ax
        sahf
        jae road_0043d3d1
        xor ebx, ebx
        mov ecx, dword ptr [esi + 4]
        test ecx, ecx
        jle road_0043d3cd
        lea edi, [ebx + ebx]
        add edi, edi
        mov dword ptr [esp], ebp
    road_0043d392:
        lea ebp, [edx + edi]
        fld dword ptr [esp + 0x1c]
        fcomp dword ptr [edx + ebx*4]
        fnstsw ax
        sahf
        jb road_0043d3c5
        mov eax, dword ptr [esi + 8]
        mov ecx, dword ptr [eax + edi]
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 4]
        fld dword ptr [ebp]
        faddp st(1), st(0)
        fld dword ptr [esp + 0x1c]
        fcompp
        fnstsw ax
        sahf
        jbe road_0043d3f7
        mov ecx, dword ptr [esi + 4]
        mov eax, dword ptr [esp]
        mov edx, dword ptr [eax + 8]
    road_0043d3c5:
        add edi, 4
        inc ebx
        cmp ebx, ecx
        jl road_0043d392
    road_0043d3cd:
        xor ebx, ebx
        jmp road_0043d3d9
    road_0043d3d1:
        mov ebx, dword ptr [esi + 4]
        dec ebx
        jmp road_0043d3d9
    road_0043d3d7:
        xor ebx, ebx
    road_0043d3d9:
        mov eax, dword ptr [esi + 8]
        mov ecx, dword ptr [eax + ebx*4]
        mov ebp, dword ptr [ecx]
        push edi
        fld dword ptr [edx + ebx*4]
        fsubr dword ptr [esp + 0x20]
        fstp dword ptr [esp]
        call dword ptr [ebp + 0x1c]
        pop ecx
        pop ebx
        pop ebp
        pop esi
        pop edi
        ret 8
    road_0043d3f7:
        mov ebp, dword ptr [esp]
        mov edx, dword ptr [ebp + 8]
        jmp road_0043d3d9
        nop
    }
}

// 0045672c, thiscall(registry, output, parameter, roadId), RET0c.
__declspec(naked) void __thiscall NativeScoreRoadRegistry::WriteTangent(
    NativeScoreVector*, float, std::int32_t) const {
    __asm {
        push edi
        push ebp
        sub esp, 8
        push dword ptr [esp + 0x1c]
        call NativeScoreRoadRegistry::findSpline
        test eax, eax
        je road_004568da
        xor edi, edi
        mov edx, dword ptr [eax + 8]
        mov ebp, edx
        dec ebp
        jne road_00456751
        mov ecx, dword ptr [eax + 0xc]
        jmp road_00456760
    road_00456751:
        mov ecx, dword ptr [eax + 0xc]
        fld dword ptr [esp + 0x18]
        fcomp dword ptr [ecx + 4]
        fnstsw ax
        sahf
        ja road_0045676d
    road_00456760:
        fld dword ptr [ecx]
        xor ebp, ebp
        fdivr dword ptr [esp + 0x18]
        jmp road_00456826
    road_0045676d:
        lea eax, [edx + edx - 2]
        add eax, eax
        add eax, eax
        sub eax, ebp
        fld dword ptr [ecx + eax*8 - 0x34]
        fcom dword ptr [esp + 0x18]
        fnstsw ax
        sahf
        jbe road_00456815
        fstp st(0)
        test ebp, ebp
        jl road_004567f8
        mov dword ptr [esp], ebx
        mov dword ptr [esp + 4], esi
        fld dword ptr [esp + 0x18]
    road_00456799:
        lea ebx, [ebp + edi]
        mov eax, ebx
        shr eax, 0x1f
        add ebx, eax
        sar ebx, 1
        lea edx, [ebx + ebx]
        add edx, edx
        add edx, edx
        sub edx, ebx
        add edx, edx
        add edx, edx
        add edx, edx
        add edx, ecx
        cmp ebx, edi
        fld dword ptr [edx + 4]
        je road_004568be
        fcom st(1)
        fnstsw ax
        sahf
        jae road_004567cf
        fstp st(0)
        mov edi, ebx
        jmp road_004567eb
    road_004567cf:
        lea esi, [ebx + ebx]
        add esi, esi
        add esi, esi
        sub esi, ebx
        fxch st(1)
        fcom dword ptr [ecx + esi*8 - 0x34]
        fnstsw ax
        sahf
        jae road_004568a2
        fstp st(1)
        mov ebp, ebx
    road_004567eb:
        cmp edi, ebp
        jle road_00456799
        fstp st(0)
        mov ebx, dword ptr [esp]
        mov esi, dword ptr [esp + 4]
    road_004567f8:
        lea eax, [ebp + ebp]
        add eax, eax
        add eax, eax
        sub eax, ebp
        fld dword ptr [ecx + eax*8 + 4]
        fsubr dword ptr [esp + 0x18]
        fdiv dword ptr [ecx + eax*8]
        fadd dword ptr [roadLiteral_008fa330]
        jmp road_00456826
    road_00456815:
        lea eax, [edx + edx - 2]
        add eax, eax
        add eax, eax
        sub eax, ebp
        fsubr dword ptr [esp + 0x18]
        fdiv dword ptr [ecx + eax*8]
    road_00456826:
        lea edx, [ebp + ebp]
        add edx, edx
        add edx, edx
        sub edx, ebp
        mov eax, dword ptr [esp + 0x14]
        fld dword ptr [roadLiteral_008fa334]
        fld dword ptr [ecx + edx*8 + 0x2c]
        fmul st(0), st(1)
        fmul st(0), st(2)
        fld dword ptr [ecx + edx*8 + 0x30]
        fmul st(0), st(2)
        fmul st(0), st(3)
        fld dword ptr [ecx + edx*8 + 0x34]
        fmulp st(3), st(0)
        fxch st(2)
        fmul st(0), st(3)
        fld dword ptr [roadLiteral_008fa338]
        fld dword ptr [ecx + edx*8 + 0x20]
        fmul st(0), st(1)
        faddp st(3), st(0)
        fxch st(2)
        fmul st(0), st(4)
        fld dword ptr [ecx + edx*8 + 0x24]
        fmul st(0), st(3)
        faddp st(4), st(0)
        fld dword ptr [ecx + edx*8 + 0x28]
        fmulp st(3), st(0)
        fxch st(2)
        faddp st(1), st(0)
        fxch st(2)
        fmul st(0), st(3)
        fxch st(3)
        fmulp st(2), st(0)
        fadd dword ptr [ecx + edx*8 + 0x14]
        fxch st(2)
        fadd dword ptr [ecx + edx*8 + 0x18]
        fxch st(1)
        fadd dword ptr [ecx + edx*8 + 0x1c]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]
        add esp, 8
        pop ebp
        pop edi
        ret 0xc
    road_004568a2:
        fstp st(0)
        mov ebp, ebx
        mov ebx, dword ptr [esp]
        mov esi, dword ptr [esp + 4]
        fsubr dword ptr [esp + 0x18]
        fdiv dword ptr [edx]
        fadd dword ptr [roadLiteral_008fa330]
        jmp road_00456826
    road_004568be:
        fstp st(1)
        mov ebx, dword ptr [esp]
        mov esi, dword ptr [esp + 4]
        fsubr dword ptr [esp + 0x18]
        mov ebp, edi
        fdiv dword ptr [edx]
        fadd dword ptr [roadLiteral_008fa330]
        jmp road_00456826
    road_004568da:
        mov eax, dword ptr [esp + 0x14]
        xor edx, edx
        mov dword ptr [eax], 0x3f800000
        mov dword ptr [eax + 4], edx
        mov dword ptr [eax + 8], edx
        add esp, 8
        pop ebp
        pop edi
        ret 0xc
    }
}

namespace lrc::game {
__declspec(naked) float __fastcall RoadSplineCurvature(NativeScoreSpline*, NativeScoreModifierOwner*) {
    __asm {
        push edi
        push esi
        push ebp
        push ebx
        sub esp, 4ch
        mov ebx, ecx
        mov ecx, edx
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 34h]
        movzx edx, byte ptr [ebx + 0x14]
        test edx, edx
        je road_004d83f9
        fld dword ptr [ebx]
        fcom st(1)
        fnstsw ax
        sahf
        jae road_004d83d3
    road_004d83ca:
        fsub st(1), st(0)
        fcom st(1)
        fnstsw ax
        sahf
        jb road_004d83ca
    road_004d83d3:
        fld dword ptr [roadLiteral_008fbbc8]
        fcom st(2)
        fnstsw ax
        sahf
        jbe road_004d86b1
    road_004d83e4:
        fxch st(1)
        fadd st(2), st(0)
        fxch st(2)
        fcom st(1)
        fnstsw ax
        sahf
        fxch st(2)
        fxch st(1)
        jb road_004d83e4
        fstp st(1)
        jmp road_004d8421
    road_004d83f9:
        fld dword ptr [ebx]
        fcom st(1)
        fnstsw ax
        sahf
        fld dword ptr [roadLiteral_008fbbc8]
        jae road_004d8416
        fstp st(2)
        fld dword ptr [roadLiteral_008fbbcc]
        faddp st(1), st(0)
        fxch st(1)
        jmp road_004d8421
    road_004d8416:
        fstp st(1)
        fcom st(1)
        fnstsw ax
        sahf
        jbe road_004d8421
        fst st(1)
    road_004d8421:
        xor edx, edx
        mov ecx, dword ptr [ebx + 8]
        mov dword ptr [esp + 0x10], edx
        mov dword ptr [esp + 0x14], ecx
        dec ecx
        jne road_004d8436
        mov edx, dword ptr [ebx + 0xc]
        jmp road_004d8445
    road_004d8436:
        mov edx, dword ptr [ebx + 0xc]
        fxch st(1)
        fcom dword ptr [edx + 4]
        fnstsw ax
        sahf
        fxch st(1)
        ja road_004d8454
    road_004d8445:
        fxch st(1)
        fdiv dword ptr [edx]
        xor ecx, ecx
        fstp dword ptr [esp + 0x30]
        jmp road_004d851d
    road_004d8454:
        mov eax, dword ptr [esp + 0x14]
        lea eax, [eax + eax - 2]
        add eax, eax
        add eax, eax
        sub eax, ecx
        fld dword ptr [edx + eax*8 - 0x34]
        fcom st(2)
        fnstsw ax
        sahf
        jbe road_004d8504
        fstp st(0)
        test ecx, ecx
        jl road_004d84e6
        mov dword ptr [esp], ebp
        mov dword ptr [esp + 4], esi
        mov dword ptr [esp + 8], edi
        mov edi, dword ptr [esp + 0x10]
    road_004d8486:
        lea esi, [ecx + edi]
        mov ebp, esi
        shr ebp, 0x1f
        add esi, ebp
        sar esi, 1
        lea ebp, [esi + esi]
        add ebp, ebp
        add ebp, ebp
        sub ebp, esi
        add ebp, ebp
        add ebp, ebp
        add ebp, ebp
        add ebp, edx
        cmp esi, edi
        fld dword ptr [ebp + 4]
        je road_004d8680
        fcom st(2)
        fnstsw ax
        sahf
        jae road_004d84bb
        fstp st(0)
        mov edi, esi
        jmp road_004d84d7
    road_004d84bb:
        lea ecx, [esi + esi]
        add ecx, ecx
        add ecx, ecx
        sub ecx, esi
        fxch st(2)
        fcom dword ptr [edx + ecx*8 - 0x34]
        fnstsw ax
        sahf
        jae road_004d865c
        fstp st(2)
        mov ecx, esi
    road_004d84d7:
        cmp edi, ecx
        jle road_004d8486
        mov ebp, dword ptr [esp]
        mov esi, dword ptr [esp + 4]
        mov edi, dword ptr [esp + 8]
    road_004d84e6:
        lea eax, [ecx + ecx]
        add eax, eax
        add eax, eax
        sub eax, ecx
        fxch st(1)
        fsub dword ptr [edx + eax*8 + 4]
        fdiv dword ptr [edx + eax*8]
        fadd dword ptr [roadLiteral_008fbbd0]
        fstp dword ptr [esp + 0x30]
        jmp road_004d851d
    road_004d8504:
        mov eax, dword ptr [esp + 0x14]
        lea eax, [eax + eax - 2]
        add eax, eax
        add eax, eax
        sub eax, ecx
        fsubp st(2), st(0)
        fxch st(1)
        fdiv dword ptr [edx + eax*8]
        fstp dword ptr [esp + 0x30]
    road_004d851d:
        lea edx, [ecx + ecx]
        add edx, edx
        add edx, edx
        sub edx, ecx
        mov ebx, dword ptr [ebx + 0xc]
        fld dword ptr [ebx + edx*8 + 0x2c]
        fmul dword ptr [roadLiteral_008fbbd4]
        fld dword ptr [ebx + edx*8 + 0x30]
        fmul dword ptr [roadLiteral_008fbbd4]
        fld dword ptr [ebx + edx*8 + 0x34]
        fmul dword ptr [roadLiteral_008fbbd4]
        fxch st(2)
        fmul dword ptr [esp + 0x30]
        fxch st(1)
        fmul dword ptr [esp + 0x30]
        fxch st(2)
        fmul dword ptr [esp + 0x30]
        fld dword ptr [ebx + edx*8 + 0x20]
        fmul dword ptr [roadLiteral_008fbbd8]
        faddp st(2), st(0)
        fld dword ptr [ebx + edx*8 + 0x24]
        fmul dword ptr [roadLiteral_008fbbd8]
        fld dword ptr [ebx + edx*8 + 0x28]
        fxch st(1)
        faddp st(4), st(0)
        fld st(4)
        fxch st(1)
        fmul dword ptr [roadLiteral_008fbbd8]
        faddp st(2), st(0)
        fxch st(2)
        fstp dword ptr [esp + 0x24]
        fxch st(2)
        fstp dword ptr [esp + 0x28]
        fxch st(1)
        fstp dword ptr [esp + 0x2c]
        fld dword ptr [ebx + edx*8 + 0x2c]
        fmul dword ptr [roadLiteral_008fbbdc]
        fld dword ptr [ebx + edx*8 + 0x34]
        fmul dword ptr [roadLiteral_008fbbdc]
        fxch st(1)
        fmul dword ptr [esp + 0x30]
        fxch st(1)
        fmul dword ptr [esp + 0x30]
        fld dword ptr [ebx + edx*8 + 0x20]
        fmul dword ptr [roadLiteral_008fbbd8]
        faddp st(2), st(0)
        fld st(3)
        fld dword ptr [ebx + edx*8 + 0x28]
        fxch st(1)
        fmul st(0), st(0)
        fxch st(1)
        fmul dword ptr [roadLiteral_008fbbd8]
        faddp st(2), st(0)
        fxch st(2)
        fmul dword ptr [esp + 0x30]
        fxch st(1)
        fmul dword ptr [esp + 0x30]
        fxch st(1)
        fadd dword ptr [ebx + edx*8 + 0x14]
        fxch st(1)
        fadd dword ptr [ebx + edx*8 + 0x1c]
        fxch st(1)
        fstp dword ptr [esp + 0x34]
        fstp dword ptr [esp + 0x3c]
        fxch st(2)
        fst dword ptr [esp + 0x38]
        fst dword ptr [esp + 0x28]
        fld dword ptr [esp + 0x34]
        fld st(0)
        fmul st(0), st(0)
        fld dword ptr [esp + 0x3c]
        fxch st(5)
        faddp st(1), st(0)
        fld st(4)
        fmul st(0), st(0)
        faddp st(1), st(0)
        fld st(2)
        fld dword ptr [esp + 0x2c]
        fmul st(1), st(0)
        fxch st(5)
        fmul st(0), st(6)
        fsubp st(1), st(0)
        fxch st(2)
        fmul st(4), st(0)
        fmul st(0), st(3)
        fld dword ptr [esp + 0x24]
        fmul st(6), st(0)
        fxch st(5)
        fsubp st(6), st(0)
        fxch st(4)
        fmulp st(3), st(0)
        fxch st(2)
        fsubp st(3), st(0)
        fmul st(0), st(0)
        fxch st(3)
        fmul st(0), st(0)
        faddp st(3), st(0)
        fxch st(1)
        fmul st(0), st(0)
        faddp st(2), st(0)
        fxch st(1)
        fsqrt
        fld st(1)
        fsqrt
        fmulp st(2), st(0)
        fdivrp st(1), st(0)
        jmp curvatureDone
    road_004d865c:
        mov eax, ebp
        mov ecx, esi
        mov ebp, dword ptr [esp]
        mov esi, dword ptr [esp + 4]
        mov edi, dword ptr [esp + 8]
        fsubrp st(2), st(0)
        fxch st(1)
        fdiv dword ptr [eax]
        fadd dword ptr [roadLiteral_008fbbd0]
        fstp dword ptr [esp + 0x30]
        jmp road_004d851d
    road_004d8680:
        mov dword ptr [esp + 0x10], edi
        mov eax, ebp
        mov ebp, dword ptr [esp]
        mov esi, dword ptr [esp + 4]
        mov edi, dword ptr [esp + 8]
        fsubp st(2), st(0)
        fxch st(1)
        fdiv dword ptr [eax]
        mov ecx, dword ptr [esp + 0x10]
        fadd dword ptr [roadLiteral_008fbbd0]
        fstp dword ptr [esp + 0x30]
        jmp road_004d851d
    road_004d86b1:
        fstp st(1)
        jmp road_004d8421
    curvatureDone:
        add esp, 4ch
        pop ebx
        pop ebp
        pop esi
        pop edi
        ret
    }
}

__declspec(naked) float __fastcall RoadSplineDebugCurvature(NativeScoreSpline*, NativeScoreModifierOwner*) {
    __asm {
        push edi
        push esi
        push ebp
        push ebx
        sub esp, 4ch
        mov ebx, ecx
        mov ecx, edx
        mov edi, dword ptr [ecx]
        call dword ptr [edi + 34h]
        movzx ecx, byte ptr [ebx + 0x14]
        test ecx, ecx
        je road_004d8737
        fld dword ptr [ebx]
        fcom st(1)
        fnstsw ax
        sahf
        jae road_004d8711
    road_004d8708:
        fsub st(1), st(0)
        fcom st(1)
        fnstsw ax
        sahf
        jb road_004d8708
    road_004d8711:
        fld dword ptr [roadLiteral_008fbbe4]
        fcom st(2)
        fnstsw ax
        sahf
        jbe road_004d89f8
    road_004d8722:
        fxch st(1)
        fadd st(2), st(0)
        fxch st(2)
        fcom st(1)
        fnstsw ax
        sahf
        fxch st(2)
        fxch st(1)
        jb road_004d8722
        fstp st(1)
        jmp road_004d875f
    road_004d8737:
        fld dword ptr [ebx]
        fcom st(1)
        fnstsw ax
        sahf
        fld dword ptr [roadLiteral_008fbbe4]
        jae road_004d8754
        fstp st(2)
        fld dword ptr [roadLiteral_008fbbe8]
        faddp st(1), st(0)
        fxch st(1)
        jmp road_004d875f
    road_004d8754:
        fstp st(1)
        fcom st(1)
        fnstsw ax
        sahf
        jbe road_004d875f
        fst st(1)
    road_004d875f:
        xor ecx, ecx
        mov edx, dword ptr [ebx + 8]
        mov edi, edx
        mov dword ptr [esp + 0x48], ecx
        dec edi
        jne road_004d8772
        mov ecx, dword ptr [ebx + 0xc]
        jmp road_004d8781
    road_004d8772:
        mov ecx, dword ptr [ebx + 0xc]
        fxch st(1)
        fcom dword ptr [ecx + 4]
        fnstsw ax
        sahf
        fxch st(1)
        ja road_004d8790
    road_004d8781:
        fxch st(1)
        fdiv dword ptr [ecx]
        xor edi, edi
        fstp dword ptr [esp + 0x30]
        jmp road_004d884d
    road_004d8790:
        lea eax, [edx + edx - 2]
        add eax, eax
        add eax, eax
        sub eax, edi
        fld dword ptr [ecx + eax*8 - 0x34]
        fcom st(2)
        fnstsw ax
        sahf
        jbe road_004d8838
        fstp st(0)
        test edi, edi
        jl road_004d881a
        mov dword ptr [esp + 0x40], ebp
        mov dword ptr [esp + 0x44], esi
        mov esi, dword ptr [esp + 0x48]
    road_004d87bb:
        lea ebp, [edi + esi]
        mov edx, ebp
        shr edx, 0x1f
        add ebp, edx
        sar ebp, 1
        lea edx, [ebp + ebp]
        add edx, edx
        add edx, edx
        sub edx, ebp
        add edx, edx
        add edx, edx
        add edx, edx
        add edx, ecx
        cmp ebp, esi
        fld dword ptr [edx + 4]
        je road_004d89d3
        fcom st(2)
        fnstsw ax
        sahf
        jae road_004d87f1
        fstp st(0)
        mov esi, ebp
        jmp road_004d880e
    road_004d87f1:
        lea edi, [ebp + ebp]
        add edi, edi
        add edi, edi
        sub edi, ebp
        fxch st(2)
        fcom dword ptr [ecx + edi*8 - 0x34]
        fnstsw ax
        sahf
        jae road_004d89b4
        fstp st(2)
        mov edi, ebp
    road_004d880e:
        cmp esi, edi
        jle road_004d87bb
        mov ebp, dword ptr [esp + 0x40]
        mov esi, dword ptr [esp + 0x44]
    road_004d881a:
        lea eax, [edi + edi]
        add eax, eax
        add eax, eax
        sub eax, edi
        fxch st(1)
        fsub dword ptr [ecx + eax*8 + 4]
        fdiv dword ptr [ecx + eax*8]
        fadd dword ptr [roadLiteral_008fbbec]
        fstp dword ptr [esp + 0x30]
        jmp road_004d884d
    road_004d8838:
        lea eax, [edx + edx - 2]
        add eax, eax
        add eax, eax
        sub eax, edi
        fsubp st(2), st(0)
        fxch st(1)
        fdiv dword ptr [ecx + eax*8]
        fstp dword ptr [esp + 0x30]
    road_004d884d:
        lea ecx, [edi + edi]
        add ecx, ecx
        add ecx, ecx
        sub ecx, edi
        mov ebx, dword ptr [ebx + 0xc]
        fld dword ptr [ebx + ecx*8 + 0x2c]
        fmul dword ptr [roadLiteral_008fbbf0]
        fld dword ptr [ebx + ecx*8 + 0x30]
        fmul dword ptr [roadLiteral_008fbbf0]
        fld dword ptr [ebx + ecx*8 + 0x34]
        fmul dword ptr [roadLiteral_008fbbf0]
        fxch st(2)
        fmul dword ptr [esp + 0x30]
        fxch st(1)
        fmul dword ptr [esp + 0x30]
        fxch st(2)
        fmul dword ptr [esp + 0x30]
        fld dword ptr [ebx + ecx*8 + 0x20]
        fmul dword ptr [roadLiteral_008fbbf4]
        faddp st(2), st(0)
        fld st(3)
        fld dword ptr [ebx + ecx*8 + 0x24]
        fmul dword ptr [roadLiteral_008fbbf4]
        fld dword ptr [ebx + ecx*8 + 0x28]
        fxch st(1)
        faddp st(5), st(0)
        fmul dword ptr [roadLiteral_008fbbf4]
        faddp st(2), st(0)
        fxch st(2)
        fstp dword ptr [esp + 0x24]
        fxch st(2)
        fstp dword ptr [esp + 0x28]
        fxch st(1)
        fstp dword ptr [esp + 0x2c]
        fld dword ptr [ebx + ecx*8 + 0x2c]
        fmul dword ptr [roadLiteral_008fbbf8]
        fld dword ptr [ebx + ecx*8 + 0x34]
        fmul dword ptr [roadLiteral_008fbbf8]
        fxch st(1)
        fmul dword ptr [esp + 0x30]
        fxch st(1)
        fmul dword ptr [esp + 0x30]
        fld dword ptr [ebx + ecx*8 + 0x20]
        fmul dword ptr [roadLiteral_008fbbf4]
        faddp st(2), st(0)
        fld st(3)
        fld dword ptr [ebx + ecx*8 + 0x28]
        fxch st(1)
        fmul st(0), st(0)
        fxch st(1)
        fmul dword ptr [roadLiteral_008fbbf4]
        faddp st(2), st(0)
        fxch st(2)
        fmul dword ptr [esp + 0x30]
        fxch st(1)
        fmul dword ptr [esp + 0x30]
        fxch st(1)
        fadd dword ptr [ebx + ecx*8 + 0x14]
        fxch st(1)
        fadd dword ptr [ebx + ecx*8 + 0x1c]
        fxch st(1)
        fstp dword ptr [esp + 0x34]
        fstp dword ptr [esp + 0x3c]
        fxch st(2)
        fst dword ptr [esp + 0x38]
        fst dword ptr [esp + 0x28]
        fld dword ptr [esp + 0x34]
        fld st(0)
        fmul st(0), st(0)
        fld dword ptr [esp + 0x3c]
        fxch st(5)
        faddp st(1), st(0)
        fld st(4)
        fmul st(0), st(0)
        faddp st(1), st(0)
        fld st(2)
        fld dword ptr [esp + 0x2c]
        fmul st(1), st(0)
        fxch st(5)
        fmul st(0), st(6)
        fsubp st(1), st(0)
        fxch st(2)
        fmul st(4), st(0)
        fmul st(0), st(3)
        fld dword ptr [esp + 0x24]
        fmul st(6), st(0)
        fxch st(5)
        fsubp st(6), st(0)
        fxch st(4)
        fmulp st(3), st(0)
        fxch st(2)
        fsubp st(3), st(0)
        fmul st(0), st(0)
        fxch st(3)
        fmul st(0), st(0)
        faddp st(3), st(0)
        fxch st(1)
        fmul st(0), st(0)
        faddp st(2), st(0)
        fxch st(1)
        fsqrt
        fld st(1)
        fsqrt
        fmulp st(2), st(0)
        fdivrp st(1), st(0)
        jmp debugCurvatureDone
    road_004d89b4:
        mov edi, ebp
        mov ebp, dword ptr [esp + 0x40]
        mov esi, dword ptr [esp + 0x44]
        fsubrp st(2), st(0)
        fxch st(1)
        fdiv dword ptr [edx]
        fadd dword ptr [roadLiteral_008fbbec]
        fstp dword ptr [esp + 0x30]
        jmp road_004d884d
    road_004d89d3:
        mov dword ptr [esp + 0x48], esi
        mov ebp, dword ptr [esp + 0x40]
        mov esi, dword ptr [esp + 0x44]
        fsubp st(2), st(0)
        mov edi, dword ptr [esp + 0x48]
        fxch st(1)
        fdiv dword ptr [edx]
        fadd dword ptr [roadLiteral_008fbbec]
        fstp dword ptr [esp + 0x30]
        jmp road_004d884d
    road_004d89f8:
        fstp st(1)
        // The original main path flows into formatting; helper returns ST0.
    debugCurvatureDone:
        add esp, 4ch
        pop ebx
        pop ebp
        pop esi
        pop edi
        ret
    }
}
}
