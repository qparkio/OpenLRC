#include "ScoreRoadGeometry.h"

namespace {
const std::uint32_t parameterLiteral_008fa3e8 = 0x7f7fffffu;
const std::uint32_t parameterLiteral_008fa3ec = 0x00000000u;
const std::uint32_t parameterStepFactor = 0x38d1b717u; //008fa31c
const float parameterMinimumStep = 1.0f; //008fa320
const float parameterAbsentRoad = -1.0f; //008fa328
}

namespace lrc::game {
//00458eb8, ECX=point, EDX=spline, RET10. Direct Capstone transcription:
//register destination and every x87 store/branch are preserved.
__declspec(naked) float __fastcall RoadClosestParameter(const NativeScoreVector*,
    const NativeScoreSpline*, float, float, float, NativeScoreVector*) {
    __asm {
        push edi
        push esi
        push ebp
        sub esp, 0x50
        fld dword ptr [esp + 0x60]
        mov esi, dword ptr [esp + 0x6c]
        mov ebp, 0xffffffff
        fld dword ptr [esp + 0x64]
        mov edi, dword ptr [edx + 8]
        fld dword ptr [parameterLiteral_008fa3e8]
        fstp dword ptr [esp + 0x20]
        fld dword ptr [parameterLiteral_008fa3ec]
        fcom st(2)
        fnstsw ax
        sahf 
        fld dword ptr [parameterLiteral_008fa3ec]
        fld dword ptr [parameterLiteral_008fa3ec]
        fstp dword ptr [esp + 0x28]
        fld dword ptr [parameterLiteral_008fa3ec]
        fstp dword ptr [esp + 0x24]
        fxch st(1)
        jbe parameter_00458f07
        fst st(3)
    parameter_00458f07:
        fld dword ptr [edx]
        fcom st(3)
        fnstsw ax
        sahf 
        mov eax, 0
        fxch st(3)
        jb parameter_00458f19
        fst st(3)
    parameter_00458f19:
        fstp st(0)
        test edi, edi
        fld dword ptr [parameterLiteral_008fa3ec]
        jle parameter_00459110
        fld dword ptr [ecx]
        fld dword ptr [ecx + 4]
        fld dword ptr [ecx + 8]
        lea ecx, [eax + eax]
        add ecx, ecx
        add ecx, ecx
        sub ecx, eax
        add ecx, ecx
        add ecx, ecx
        add ecx, ecx
        add ecx, dword ptr [edx + 0xc]
        mov edx, eax
        fstp dword ptr [esp + 0x34]
        fstp dword ptr [esp + 0x38]
        fstp dword ptr [esp + 0x3c]
        fxch st(2)
        fstp dword ptr [esp + 0x4c]
    parameter_00458f57:
        fld dword ptr [ecx]
        fld st(2)
        fadd st(0), st(1)
        fcom st(5)
        fnstsw ax
        sahf 
        jae parameter_00458f6f
        fstp st(3)
        fstp st(0)
        fxch st(1)
        jmp parameter_004590a5
    parameter_00458f6f:
        fld dword ptr [parameterLiteral_008fa3ec]
        fxch st(3)
        fcom st(2)
        fnstsw ax
        sahf 
        ja parameter_0045911a
        fxch st(1)
        fstp dword ptr [esp + 0x30]
        fxch st(1)
        fstp dword ptr [esp + 0x44]
        fxch st(2)
        fstp dword ptr [esp + 0x40]
        fxch st(2)
        fstp dword ptr [esp + 0x48]
        fxch st(2)
        fstp dword ptr [esp + 0x2c]
        fstp st(1)
    parameter_00458fa2:
        fld dword ptr [esp + 0x40]
        fadd st(0), st(1)
        fld dword ptr [esp + 0x48]
        fcomp st(1)
        fnstsw ax
        sahf 
        jb parameter_004590f4
        fld st(1)
        fdiv dword ptr [esp + 0x44]
        fld dword ptr [ecx + 0x2c]
        fmul st(0), st(1)
        fld dword ptr [ecx + 0x30]
        fmul st(0), st(2)
        fld dword ptr [ecx + 0x34]
        fmul st(0), st(3)
        fxch st(2)
        fadd dword ptr [ecx + 0x20]
        fmul st(0), st(3)
        fxch st(1)
        fadd dword ptr [ecx + 0x24]
        fmul st(0), st(3)
        fxch st(2)
        fadd dword ptr [ecx + 0x28]
        fmul st(0), st(3)
        fxch st(1)
        fadd dword ptr [ecx + 0x14]
        fmul st(0), st(3)
        fxch st(2)
        fadd dword ptr [ecx + 0x18]
        fmul st(0), st(3)
        fxch st(1)
        fadd dword ptr [ecx + 0x1c]
        fmulp st(3), st(0)
        fxch st(1)
        fadd dword ptr [ecx + 8]
        fxch st(1)
        fadd dword ptr [ecx + 0xc]
        fxch st(2)
        fadd dword ptr [ecx + 0x10]
        fld dword ptr [esp + 0x3c]
        fsubr st(0), st(2)
        fmul st(0), st(0)
        fld dword ptr [esp + 0x38]
        fsubr st(0), st(4)
        fmul st(0), st(0)
        fld dword ptr [esp + 0x34]
        fsubr st(0), st(3)
        fxch st(1)
        faddp st(2), st(0)
        fmul st(0), st(0)
        faddp st(1), st(0)
        fcom dword ptr [esp + 0x20]
        fnstsw ax
        sahf 
        jae parameter_0045906b
        fst dword ptr [esp + 0x20]
        fxch st(2)
        fst dword ptr [esp + 0x4c]
        fxch st(3)
        fst dword ptr [esp + 0x28]
        fxch st(1)
        fst dword ptr [esp + 0x24]
        fxch st(4)
        fnstcw word ptr [esp]
        movzx eax, word ptr [esp]
        or eax, 0xc00
        mov dword ptr [esp + 8], eax
        fldcw word ptr [esp + 8]
        fist dword ptr [esp + 0x10]
        fldcw word ptr [esp]
        mov ebp, dword ptr [esp + 0x10]
        fxch st(4)
        fxch st(1)
        fxch st(3)
        fxch st(2)
    parameter_0045906b:
        fstp st(0)
        fstp st(1)
        fstp st(1)
        fstp st(0)
        fstp st(0)
        fadd dword ptr [esp + 0x68]
        fcom dword ptr [esp + 0x44]
        fnstsw ax
        sahf 
        jbe parameter_00458fa2
        fstp st(0)
        fld dword ptr [esp + 0x30]
        fld dword ptr [esp + 0x48]
        fld dword ptr [esp + 0x2c]
        fld dword ptr [parameterLiteral_008fa3ec]
        fxch st(1)
        fxch st(3)
    parameter_0045909e:
        fcom st(2)
        fnstsw ax
        sahf 
        ja parameter_004590e6
    parameter_004590a5:
        add ecx, 0x38
        inc edx
        cmp edx, edi
        fxch st(1)
        jl parameter_00458f57
        fstp st(1)
        fstp st(1)
        fstp st(1)
        fstp st(0)
        fld dword ptr [esp + 0x4c]
    parameter_004590bf:
        test esi, esi
        je parameter_004590d3
        fstp dword ptr [esi]
        fld dword ptr [esp + 0x28]
        fstp dword ptr [esi + 4]
        fld dword ptr [esp + 0x24]
        fst dword ptr [esi + 8]
    parameter_004590d3:
        fstp st(0)
        mov dword ptr [esp + 0x18], ebp
        fild dword ptr [esp + 0x18]
        add esp, 0x50
        pop ebp
        pop esi
        pop edi
        ret 0x10
    parameter_004590e6:
        fstp st(2)
        fstp st(2)
        fstp st(1)
        fstp st(0)
        fld dword ptr [esp + 0x4c]
        jmp parameter_004590bf
    parameter_004590f4:
        fstp st(0)
        fstp st(0)
        fld dword ptr [esp + 0x30]
        fld dword ptr [esp + 0x48]
        fld dword ptr [esp + 0x2c]
        fld dword ptr [parameterLiteral_008fa3ec]
        fxch st(1)
        fxch st(3)
        jmp parameter_0045909e
    parameter_00459110:
        fstp st(0)
        fstp st(2)
        fstp st(2)
        fstp st(0)
        jmp parameter_004590bf
    parameter_0045911a:
        fstp st(4)
        fstp st(2)
        fstp st(0)
        jmp parameter_0045909e
    }
}
}

//004566d4. Step max(length*1e-4,1) is stored once before the search.
float __thiscall NativeScoreRoadRegistry::PositionParameter(
    const NativeScoreVector& point, std::int32_t roadId) const {
    const auto* spline = findSpline(roadId);
    if (!spline) return parameterAbsentRoad;
    float step;
    __asm {
        mov eax, spline
        fld dword ptr [eax]
        fmul dword ptr [parameterStepFactor]
        fld parameterMinimumStep
        fcom st(1)
        fnstsw ax
        sahf
        jbe step_ready
        fst st(1)
    step_ready:
        fstp st(0)
        fstp step
    }
    return lrc::game::RoadClosestParameter(&point, spline, 0.0f, spline->length, step, nullptr);
}
