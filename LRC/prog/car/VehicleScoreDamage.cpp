#include "VehicleScoreDamage.h"
#include "game/ScoreContactEvents.h"
#include "game/ScoreGameplayContext.h"
#include "game/ScoreReplayServices.h"
#include "game/scoremods.h"
#include "recovery/physical_materials.h"
#include <cstdio>
#include <cstring>
#include <stdexcept>

namespace {

// Bit patterns from the PE, loaded by x87 as float/double memory operands.
const std::uint32_t native008fa6f4 = 0x3f800000;
const std::uint32_t native008fa6f8 = 0x38000000;
const std::uint32_t native008fa6fc = 0x40c90fdb;
const std::uint32_t native008fa700 = 0;
const std::uint32_t native008fa704 = 0x3f000000;
const std::uint64_t native008fa9e0 = 0x3f1a36e2eb1c432dULL;
const std::uint64_t native008fb868 = 0x3f847ae147ae147bULL;
const std::uint32_t nativeZero = 0;
std::uint32_t* damageRandomSeed = nullptr; // required owner's real0092d8f4
lrc::car::VehicleScoreDamageServices* activeDamageServices = nullptr;

NativeVehicleDamageProperties* properties(NativeScoreVehicle* vehicle) noexcept {
    return reinterpret_cast<NativeVehicleDamageProperties*>(vehicle);
}
std::uint32_t floatWord(const float* value) noexcept {
    std::uint32_t word;
    std::memcpy(&word, value, 4);
    return word;
}
void storeWord(float* value, std::uint32_t word) noexcept { std::memcpy(value, &word, 4); }
float negate32(float value) {
    float result;
    __asm {
        fld value
        fchs
        fstp result
    }
    return result;
}
float sum32(float first, float second) {
    float result;
    __asm {
        fld first
        fadd second
        fstp result
    }
    return result;
}
double promote32(float value) {
    double result;
    __asm {
        fld value
        fstp result
    }
    return result;
}
double product64(const float* first, float second) {
    double result;
    __asm {
        mov eax, first
        fld dword ptr [eax]
        fmul second
        fstp result
    }
    return result;
}
bool equalOrUnordered(float first, float second) {
    unsigned char result;
    __asm {
        fld first
        fcomp second
        fnstsw ax
        sahf
        sete result
    }
    return result != 0;
}
float vectorSquare32(const NativeScoreVector* value) {
    float result;
    __asm {
        mov edx, value
        fld dword ptr [edx]
        fmul st(0), st(0)
        fld dword ptr [edx + 4]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fld dword ptr [edx + 8]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fstp result
    }
    return result;
}

// BEGIN NATIVE TRASH BODY00463bb4
void __declspec(naked) __fastcall emitNativeTrash(NativeTrashParameters*, void*,
    NativeTrashSource*, float, const NativeScoreVector*, const NativeScoreVector*,
    const NativeScoreVector*, const NativeScoreVector*) {
    __asm {
        push edi // 00463bb4
        push esi // 00463bb5
        push ebp // 00463bb6
        push ebx // 00463bb7
        sub esp, 0x64 // 00463bb8
        mov esi, ecx // 00463bbb
        mov edi, dword ptr [esp + 0x78] // 00463bbd
        test edi, edi // 00463bc1
        je trash_004643da // 00463bc3
        fld dword ptr [esi + 0x48] // 00463bc9
        fmul dword ptr [esp + 0x7c] // 00463bcc
        fadd dword ptr [esi + 0x64] // 00463bd0
        fcom dword ptr [native008fa6f4] // 00463bd3
        fnstsw ax // 00463bd9
        sahf  // 00463bdb
        jae trash_00463beb // 00463bdc
        fstp dword ptr [esi + 0x64] // 00463bde
        add esp, 0x64 // 00463be1
        pop ebx // 00463be4
        pop ebp // 00463be5
        pop esi // 00463be6
        pop edi // 00463be7
        ret 0x18 // 00463be8
    trash_00463beb:
        fnstcw word ptr [esp + 0x38] // 00463beb
        movzx eax, word ptr [esp + 0x38] // 00463bef
        and eax, 0xfffff3ff // 00463bf4
        or eax, 0x400 // 00463bf9
        mov dword ptr [esp + 0x40], eax // 00463bfe
        fldcw word ptr [esp + 0x40] // 00463c02
        fist dword ptr [esp + 0x48] // 00463c06
        fldcw word ptr [esp + 0x38] // 00463c0a
        mov ebx, dword ptr [esp + 0x48] // 00463c0e
        mov ecx, edi // 00463c12
        fild dword ptr [esp + 0x48] // 00463c14
        fsubp st(1), st(0) // 00463c18
        fstp dword ptr [esi + 0x64] // 00463c1a
        mov eax, dword ptr [edi] // 00463c1d
        push 0 // 00463c1f
        call dword ptr [eax + 0x50] // 00463c21
        mov ebp, eax // 00463c24
        test ebp, ebp // 00463c26
        je trash_004643da // 00463c28
        mov edx, dword ptr [esp + 0x8c] // 00463c2e
        fld dword ptr [edx] // 00463c35
        fmul dword ptr [esi + 0x58] // 00463c37
        fld dword ptr [edx + 4] // 00463c3a
        fmul dword ptr [esi + 0x5c] // 00463c3d
        fld dword ptr [edx + 8] // 00463c40
        fmul dword ptr [esi + 0x60] // 00463c43
        fld dword ptr [native008fa6f4] // 00463c46
        fadd st(3), st(0) // 00463c4c
        fxch st(3) // 00463c4e
        fstp dword ptr [esp + 8] // 00463c50
        mov eax, dword ptr [esp + 8] // 00463c54
        cmp eax, 0x40000000 // 00463c58
        jb trash_00463c66 // 00463c5d
        mov eax, 0xff // 00463c5f
        jmp trash_00463c77 // 00463c64
    trash_00463c66:
        cmp eax, 0x3f800000 // 00463c66
        ja trash_00463c71 // 00463c6b
        xor eax, eax // 00463c6d
        jmp trash_00463c77 // 00463c6f
    trash_00463c71:
        shr eax, 0xf // 00463c71
        movzx eax, al // 00463c74
    trash_00463c77:
        fxch st(1) // 00463c77
        fadd st(0), st(2) // 00463c79
        fstp dword ptr [esp + 4] // 00463c7b
        mov edx, dword ptr [esp + 4] // 00463c7f
        cmp edx, 0x40000000 // 00463c83
        jb trash_00463c92 // 00463c89
        mov edx, 0xff // 00463c8b
        jmp trash_00463ca4 // 00463c90
    trash_00463c92:
        cmp edx, 0x3f800000 // 00463c92
        ja trash_00463c9e // 00463c98
        xor edx, edx // 00463c9a
        jmp trash_00463ca4 // 00463c9c
    trash_00463c9e:
        shr edx, 0xf // 00463c9e
        movzx edx, dl // 00463ca1
    trash_00463ca4:
        faddp st(1), st(0) // 00463ca4
        fstp dword ptr [esp] // 00463ca6
        mov ecx, dword ptr [esp] // 00463ca9
        cmp ecx, 0x40000000 // 00463cac
        jb trash_00463cbb // 00463cb2
        mov ecx, 0xff // 00463cb4
        jmp trash_00463ccd // 00463cb9
    trash_00463cbb:
        cmp ecx, 0x3f800000 // 00463cbb
        ja trash_00463cc7 // 00463cc1
        xor ecx, ecx // 00463cc3
        jmp trash_00463ccd // 00463cc5
    trash_00463cc7:
        shr ecx, 0xf // 00463cc7
        movzx ecx, cl // 00463cca
    trash_00463ccd:
        shl eax, 0x10 // 00463ccd
        or eax, 0xff000000 // 00463cd0
        shl edx, 8 // 00463cd5
        or eax, edx // 00463cd8
        or eax, ecx // 00463cda
        test ebx, ebx // 00463cdc
        je trash_004643da // 00463cde
        mov dword ptr [esp + 0x34], eax // 00463ce4
    trash_00463ce8:
        push edx
        mov edx, damageRandomSeed
        imul eax, dword ptr [edx], 0x41c64e6d
        pop edx // 00463ce8
        add eax, 0x3039 // 00463cf2
        mov edx, eax // 00463cf7
        shr edx, 0x10 // 00463cf9
        and edx, 0x7fff // 00463cfc
        lea edi, [edx + edx - 0x8000] // 00463d02
        fld dword ptr [native008fa6f8] // 00463d09
        dec ebx // 00463d0f
        mov dword ptr [esp + 0x50], edi // 00463d10
        imul edi, eax, 0x41c64e6d // 00463d14
        add edi, 0x3039 // 00463d1a
        fild dword ptr [esp + 0x50] // 00463d20
        fmul st(0), st(1) // 00463d24
        mov edx, edi // 00463d26
        shr edx, 0x10 // 00463d28
        and edx, 0x7fff // 00463d2b
        lea edx, [edx + edx - 0x8000] // 00463d31
        mov dword ptr [esp + 0x50], edx // 00463d38
        imul edi, edi, 0x41c64e6d // 00463d3c
        add edi, 0x3039 // 00463d42
        fild dword ptr [esp + 0x50] // 00463d48
        fmul st(0), st(2) // 00463d4c
        mov edx, edi // 00463d4e
        shr edx, 0x10 // 00463d50
        and edx, 0x7fff // 00463d53
        lea edx, [edx + edx - 0x8000] // 00463d59
        mov dword ptr [esp + 0x50], edx // 00463d60
        imul edi, edi, 0x41c64e6d // 00463d64
        add edi, 0x3039 // 00463d6a
        fild dword ptr [esp + 0x50] // 00463d70
        fmul st(0), st(3) // 00463d74
        mov edx, edi // 00463d76
        shr edx, 0x10 // 00463d78
        and edx, 0x7fff // 00463d7b
        fld st(2) // 00463d81
        mov dword ptr [esp + 0x50], edx // 00463d83
        fmul st(0), st(0) // 00463d87
        fld st(2) // 00463d89
        fild dword ptr [esp + 0x50] // 00463d8b
        fmul st(0), st(6) // 00463d8f
        fxch st(1) // 00463d91
        fmul st(0), st(0) // 00463d93
        fxch st(1) // 00463d95
        fmul dword ptr [native008fa6fc] // 00463d97
        fxch st(1) // 00463d9d
        faddp st(2), st(0) // 00463d9f
        fld st(2) // 00463da1
        fmul st(0), st(0) // 00463da3
        faddp st(2), st(0) // 00463da5
        fxch st(1) // 00463da7
        fsqrt  // 00463da9
        fld dword ptr [native008fa700] // 00463dab
        fcom st(1) // 00463db1
        fnstsw ax // 00463db3
        sahf  // 00463db5
        fstp dword ptr [esp + 0x58] // 00463db6
        je trash_00464437 // 00463dba
        fdiv st(4), st(0) // 00463dc0
        fdiv st(3), st(0) // 00463dc2
        fdivp st(2), st(0) // 00463dc4
    trash_00463dc6:
        fmul dword ptr [native008fa704] // 00463dc6
        imul eax, edi, 0x41c64e6d // 00463dcc
        add eax, 0x3039 // 00463dd2
        fsincos  // 00463dd7
        fxch st(1) // 00463dd9
        fmul st(4), st(0) // 00463ddb
        fmul st(3), st(0) // 00463ddd
        fmulp st(2), st(0) // 00463ddf
        mov edx, eax // 00463de1
        shr edx, 0x10 // 00463de3
        fxch st(3) // 00463de6
        fstp dword ptr [esp + 0xc] // 00463de8
        and edx, 0x7fff // 00463dec
        lea edi, [edx + edx - 0x8000] // 00463df2
        fxch st(1) // 00463df9
        fstp dword ptr [esp + 0x10] // 00463dfb
        fstp dword ptr [esp + 0x14] // 00463dff
        fstp dword ptr [esp + 0x18] // 00463e03
        mov dword ptr [esp + 0x50], edi // 00463e07
        fild dword ptr [esp + 0x50] // 00463e0b
        fmul st(0), st(1) // 00463e0f
        imul edi, eax, 0x41c64e6d // 00463e11
        add edi, 0x3039 // 00463e17
        mov edx, edi // 00463e1d
        shr edx, 0x10 // 00463e1f
        and edx, 0x7fff // 00463e22
        lea edx, [edx + edx - 0x8000] // 00463e28
        mov dword ptr [esp + 0x50], edx // 00463e2f
        imul edx, edi, 0x41c64e6d // 00463e33
        add edx, 0x3039 // 00463e39
        fild dword ptr [esp + 0x50] // 00463e3f
        fmul st(0), st(2) // 00463e43
        push eax
        mov eax, damageRandomSeed
        mov dword ptr [eax], edx
        pop eax // 00463e45
        shr edx, 0x10 // 00463e4b
        and edx, 0x7fff // 00463e4e
        lea edx, [edx + edx - 0x8000] // 00463e54
        mov dword ptr [esp + 0x50], edx // 00463e5b
        fild dword ptr [esp + 0x50] // 00463e5f
        fmulp st(3), st(0) // 00463e63
        mov edx, dword ptr [esp + 0x84] // 00463e65
        fld dword ptr [edx] // 00463e6c
        fld st(0) // 00463e6e
        fmul st(0), st(3) // 00463e70
        fld dword ptr [edx + 4] // 00463e72
        fld st(0) // 00463e75
        fmul st(0), st(4) // 00463e77
        fld dword ptr [edx + 8] // 00463e79
        fxch st(1) // 00463e7c
        faddp st(3), st(0) // 00463e7e
        fld st(0) // 00463e80
        fmul st(0), st(7) // 00463e82
        faddp st(3), st(0) // 00463e84
        fxch st(2) // 00463e86
        fmul st(3), st(0) // 00463e88
        fmul st(1), st(0) // 00463e8a
        fmulp st(2), st(0) // 00463e8c
        fxch st(2) // 00463e8e
        fsubp st(4), st(0) // 00463e90
        fxch st(1) // 00463e92
        fsubp st(2), st(0) // 00463e94
        fsubp st(3), st(0) // 00463e96
        fld st(1) // 00463e98
        fxch st(1) // 00463e9a
        fst dword ptr [esp + 0x5c] // 00463e9c
        fxch st(1) // 00463ea0
        fmul st(0), st(0) // 00463ea2
        fxch st(3) // 00463ea4
        fst dword ptr [esp + 0x60] // 00463ea6
        fxch st(1) // 00463eaa
        fmul st(0), st(0) // 00463eac
        faddp st(3), st(0) // 00463eae
        fmul st(0), st(0) // 00463eb0
        faddp st(2), st(0) // 00463eb2
        fxch st(1) // 00463eb4
        fsqrt  // 00463eb6
        fcom dword ptr [esp + 0x58] // 00463eb8
        fnstsw ax // 00463ebc
        sahf  // 00463ebe
        je trash_0046441a // 00463ebf
        fdiv st(1), st(0) // 00463ec5
        fxch st(1) // 00463ec7
        fstp dword ptr [esp + 0x58] // 00463ec9
        fld dword ptr [esp + 0x5c] // 00463ecd
        fdiv st(0), st(1) // 00463ed1
        fstp dword ptr [esp + 0x5c] // 00463ed3
        fld dword ptr [esp + 0x60] // 00463ed7
        fdivrp st(1), st(0) // 00463edb
        fstp dword ptr [esp + 0x60] // 00463edd
    trash_00463ee1:
        mov edx, dword ptr [ebp] // 00463ee1
        mov ecx, ebp // 00463ee4
        push 1 // 00463ee6
        push 0x6e777073 // 00463ee8
        call dword ptr [edx + 0x44] // 00463eed
        mov edx, dword ptr [ebp] // 00463ef0
        mov ecx, ebp // 00463ef3
        push dword ptr [esp + 0x80] // 00463ef5
        push 0x20736f70 // 00463efc
        call dword ptr [edx + 0x50] // 00463f01
        mov edi, dword ptr [ebp] // 00463f04
        lea edx, [esp + 0xc] // 00463f07
        mov ecx, ebp // 00463f0b
        push edx // 00463f0d
        push 0x20746f72 // 00463f0e
        call dword ptr [edi + 0x54] // 00463f13
        push edx
        mov edx, damageRandomSeed
        imul eax, dword ptr [edx], 0x41c64e6d
        pop edx // 00463f16
        add eax, 0x3039 // 00463f20
        mov edx, eax // 00463f25
        push edx
        mov edx, damageRandomSeed
        mov dword ptr [edx], eax
        pop edx // 00463f27
        shr edx, 0x10 // 00463f2c
        and edx, 0x7fff // 00463f2f
        fld dword ptr [native008fa6f8] // 00463f35
        mov edi, dword ptr [esp + 0x84] // 00463f3b
        mov dword ptr [esp + 0x50], edx // 00463f42
        fild dword ptr [esp + 0x50] // 00463f46
        fmul st(0), st(1) // 00463f4a
        fadd st(0), st(0) // 00463f4c
        fld dword ptr [native008fa6f4] // 00463f4e
        fsubr st(1), st(0) // 00463f54
        fxch st(1) // 00463f56
        fmul dword ptr [esi + 0x14] // 00463f58
        fadd dword ptr [esi + 0x10] // 00463f5b
        fld dword ptr [edi] // 00463f5e
        fmul st(0), st(1) // 00463f60
        fld dword ptr [edi + 4] // 00463f62
        fmul st(0), st(2) // 00463f65
        fld dword ptr [edi + 8] // 00463f67
        fmulp st(3), st(0) // 00463f6a
        imul edi, eax, 0x41c64e6d // 00463f6c
        add edi, 0x3039 // 00463f72
        mov edx, edi // 00463f78
        shr edx, 0x10 // 00463f7a
        push edx
        mov edx, damageRandomSeed
        mov dword ptr [edx], edi
        pop edx // 00463f7d
        and edx, 0x7fff // 00463f83
        imul edi, edi, 0x41c64e6d // 00463f89
        mov dword ptr [esp + 0x50], edx // 00463f8f
        add edi, 0x3039 // 00463f93
        mov edx, edi // 00463f99
        fild dword ptr [esp + 0x50] // 00463f9b
        fmul st(0), st(5) // 00463f9f
        fadd st(0), st(0) // 00463fa1
        fsubp st(4), st(0) // 00463fa3
        shr edx, 0x10 // 00463fa5
        and edx, 0x7fff // 00463fa8
        fxch st(3) // 00463fae
        fmul dword ptr [esi + 0xc] // 00463fb0
        lea edx, [edx + edx - 0x8000] // 00463fb3
        imul edi, edi, 0x41c64e6d // 00463fba
        fadd dword ptr [esi + 8] // 00463fc0
        add edi, 0x3039 // 00463fc3
        fld dword ptr [esp + 0x58] // 00463fc9
        fmul st(0), st(1) // 00463fcd
        faddp st(2), st(0) // 00463fcf
        fld dword ptr [esp + 0x5c] // 00463fd1
        fmul st(0), st(1) // 00463fd5
        faddp st(4), st(0) // 00463fd7
        fld dword ptr [esp + 0x60] // 00463fd9
        fmulp st(1), st(0) // 00463fdd
        faddp st(2), st(0) // 00463fdf
        mov dword ptr [esp + 0x50], edx // 00463fe1
        mov edx, edi // 00463fe5
        shr edx, 0x10 // 00463fe7
        fild dword ptr [esp + 0x50] // 00463fea
        fmul st(0), st(4) // 00463fee
        and edx, 0x7fff // 00463ff0
        lea edx, [edx + edx - 0x8000] // 00463ff6
        imul edi, edi, 0x41c64e6d // 00463ffd
        add edi, 0x3039 // 00464003
        mov dword ptr [esp + 0x50], edx // 00464009
        mov edx, edi // 0046400d
        shr edx, 0x10 // 0046400f
        fild dword ptr [esp + 0x50] // 00464012
        fmul st(0), st(5) // 00464016
        and edx, 0x7fff // 00464018
        lea edx, [edx + edx - 0x8000] // 0046401e
        fld st(0) // 00464025
        fmul st(0), st(0) // 00464027
        mov dword ptr [esp + 0x50], edx // 00464029
        fild dword ptr [esp + 0x50] // 0046402d
        fmulp st(7), st(0) // 00464031
        fld st(2) // 00464033
        fmul st(0), st(0) // 00464035
        faddp st(1), st(0) // 00464037
        fld st(6) // 00464039
        fmul st(0), st(0) // 0046403b
        faddp st(1), st(0) // 0046403d
        fsqrt  // 0046403f
        fld dword ptr [native008fa700] // 00464041
        fcom st(1) // 00464047
        fnstsw ax // 00464049
        sahf  // 0046404b
        je trash_004643fd // 0046404c
        fstp st(0) // 00464052
        fdiv st(2), st(0) // 00464054
        fdiv st(1), st(0) // 00464056
        fdivp st(6), st(0) // 00464058
    trash_0046405a:
        imul edx, edi, 0x41c64e6d // 0046405a
        add edx, 0x3039 // 00464060
        mov edi, dword ptr [esp + 0x88] // 00464066
        push eax
        mov eax, damageRandomSeed
        mov dword ptr [eax], edx
        pop eax // 0046406d
        shr edx, 0x10 // 00464073
        and edx, 0x7fff // 00464076
        mov dword ptr [esp + 0x50], edx // 0046407c
        lea edx, [esp + 0x28] // 00464080
        mov ecx, ebp // 00464084
        fild dword ptr [esp + 0x50] // 00464086
        fmul dword ptr [native008fa6f8] // 0046408a
        fadd st(0), st(0) // 00464090
        fsubr dword ptr [native008fa6f4] // 00464092
        fmul dword ptr [esi + 4] // 00464098
        fadd dword ptr [esi] // 0046409b
        fmul st(2), st(0) // 0046409d
        fmul st(1), st(0) // 0046409f
        fmulp st(6), st(0) // 004640a1
        fxch st(1) // 004640a3
        faddp st(2), st(0) // 004640a5
        faddp st(3), st(0) // 004640a7
        fxch st(3) // 004640a9
        faddp st(1), st(0) // 004640ab
        fld dword ptr [edi] // 004640ad
        fmul dword ptr [esi + 0x4c] // 004640af
        fld dword ptr [edi + 4] // 004640b2
        fxch st(1) // 004640b5
        faddp st(4), st(0) // 004640b7
        fmul dword ptr [esi + 0x4c] // 004640b9
        faddp st(2), st(0) // 004640bc
        fld dword ptr [edi + 8] // 004640be
        fmul dword ptr [esi + 0x4c] // 004640c1
        faddp st(1), st(0) // 004640c4
        fxch st(2) // 004640c6
        fstp dword ptr [esp + 0x28] // 004640c8
        fstp dword ptr [esp + 0x2c] // 004640cc
        fstp dword ptr [esp + 0x30] // 004640d0
        mov edi, dword ptr [ebp] // 004640d4
        push edx // 004640d7
        push 0x206c6576 // 004640d8
        call dword ptr [edi + 0x50] // 004640dd
        push edx
        mov edx, damageRandomSeed
        imul eax, dword ptr [edx], 0x41c64e6d
        pop edx // 004640e0
        add eax, 0x3039 // 004640ea
        mov edx, eax // 004640ef
        shr edx, 0x10 // 004640f1
        and edx, 0x7fff // 004640f4
        lea edi, [edx + edx - 0x8000] // 004640fa
        fld dword ptr [native008fa6f8] // 00464101
        mov dword ptr [esp + 0x50], edi // 00464107
        fild dword ptr [esp + 0x50] // 0046410b
        fmul st(0), st(1) // 0046410f
        imul edi, eax, 0x41c64e6d // 00464111
        add edi, 0x3039 // 00464117
        mov edx, edi // 0046411d
        shr edx, 0x10 // 0046411f
        and edx, 0x7fff // 00464122
        lea edx, [edx + edx - 0x8000] // 00464128
        imul edi, edi, 0x41c64e6d // 0046412f
        mov dword ptr [esp + 0x50], edx // 00464135
        add edi, 0x3039 // 00464139
        mov edx, edi // 0046413f
        fild dword ptr [esp + 0x50] // 00464141
        fmul st(0), st(2) // 00464145
        shr edx, 0x10 // 00464147
        and edx, 0x7fff // 0046414a
        lea edx, [edx + edx - 0x8000] // 00464150
        fld st(1) // 00464157
        mov dword ptr [esp + 0x50], edx // 00464159
        fmul st(0), st(0) // 0046415d
        fld st(1) // 0046415f
        fild dword ptr [esp + 0x50] // 00464161
        fmul st(0), st(5) // 00464165
        fxch st(1) // 00464167
        fmul st(0), st(0) // 00464169
        faddp st(2), st(0) // 0046416b
        fld st(0) // 0046416d
        fmul st(0), st(0) // 0046416f
        faddp st(2), st(0) // 00464171
        fxch st(1) // 00464173
        fsqrt  // 00464175
        fld dword ptr [native008fa700] // 00464177
        fcom st(1) // 0046417d
        fnstsw ax // 0046417f
        sahf  // 00464181
        je trash_004643e4 // 00464182
        fstp st(0) // 00464188
        fdiv st(3), st(0) // 0046418a
        fdiv st(2), st(0) // 0046418c
        fdivp st(1), st(0) // 0046418e
    trash_00464190:
        imul edx, edi, 0x41c64e6d // 00464190
        add edx, 0x3039 // 00464196
        lea edi, [esp + 0x1c] // 0046419c
        push eax
        mov eax, damageRandomSeed
        mov dword ptr [eax], edx
        pop eax // 004641a0
        shr edx, 0x10 // 004641a6
        and edx, 0x7fff // 004641a9
        mov dword ptr [esp + 0x50], edx // 004641af
        mov ecx, ebp // 004641b3
        fild dword ptr [esp + 0x50] // 004641b5
        fmulp st(4), st(0) // 004641b9
        fxch st(3) // 004641bb
        fadd st(0), st(0) // 004641bd
        fsubr dword ptr [native008fa6f4] // 004641bf
        fmul dword ptr [esi + 0x1c] // 004641c5
        fadd dword ptr [esi + 0x18] // 004641c8
        fmul st(2), st(0) // 004641cb
        fmul st(1), st(0) // 004641cd
        fmulp st(3), st(0) // 004641cf
        fxch st(1) // 004641d1
        fstp dword ptr [esp + 0x1c] // 004641d3
        fstp dword ptr [esp + 0x20] // 004641d7
        fstp dword ptr [esp + 0x24] // 004641db
        mov edx, dword ptr [ebp] // 004641df
        push edi // 004641e2
        push 0x6c657677 // 004641e3
        call dword ptr [edx + 0x50] // 004641e8
        push eax
        mov eax, damageRandomSeed
        imul edx, dword ptr [eax], 0x41c64e6d
        pop eax // 004641eb
        add edx, 0x3039 // 004641f5
        mov ecx, ebp // 004641fb
        push eax
        mov eax, damageRandomSeed
        mov dword ptr [eax], edx
        pop eax // 004641fd
        shr edx, 0x10 // 00464203
        and edx, 0x7fff // 00464206
        mov dword ptr [esp + 0x50], edx // 0046420c
        mov edi, dword ptr [ebp] // 00464210
        fild dword ptr [esp + 0x50] // 00464213
        add esp, -8 // 00464217
        fmul dword ptr [native008fa6f8] // 0046421a
        fadd st(0), st(0) // 00464220
        fsubr dword ptr [native008fa6f4] // 00464222
        fmul dword ptr [esi + 0x24] // 00464228
        fadd dword ptr [esi + 0x20] // 0046422b
        mov dword ptr [esp], 0x6566696c // 0046422e
        fstp dword ptr [esp + 4] // 00464235
        call dword ptr [edi + 0x48] // 00464239
        push eax
        mov eax, damageRandomSeed
        imul edx, dword ptr [eax], 0x41c64e6d
        pop eax // 0046423c
        add edx, 0x3039 // 00464246
        mov ecx, ebp // 0046424c
        push eax
        mov eax, damageRandomSeed
        mov dword ptr [eax], edx
        pop eax // 0046424e
        shr edx, 0x10 // 00464254
        and edx, 0x7fff // 00464257
        mov dword ptr [esp + 0x50], edx // 0046425d
        mov edi, dword ptr [ebp] // 00464261
        fild dword ptr [esp + 0x50] // 00464264
        add esp, -8 // 00464268
        fmul dword ptr [native008fa6f8] // 0046426b
        fadd st(0), st(0) // 00464271
        fsubr dword ptr [native008fa6f4] // 00464273
        fmul dword ptr [esi + 0x2c] // 00464279
        fadd dword ptr [esi + 0x28] // 0046427c
        mov dword ptr [esp], 0x657a6973 // 0046427f
        fstp dword ptr [esp + 4] // 00464286
        call dword ptr [edi + 0x48] // 0046428a
        push eax
        mov eax, damageRandomSeed
        imul edx, dword ptr [eax], 0x41c64e6d
        pop eax // 0046428d
        add edx, 0x3039 // 00464297
        mov ecx, ebp // 0046429d
        push eax
        mov eax, damageRandomSeed
        mov dword ptr [eax], edx
        pop eax // 0046429f
        shr edx, 0x10 // 004642a5
        and edx, 0x7fff // 004642a8
        mov dword ptr [esp + 0x50], edx // 004642ae
        mov edi, dword ptr [ebp] // 004642b2
        fild dword ptr [esp + 0x50] // 004642b5
        add esp, -8 // 004642b9
        fmul dword ptr [native008fa6f8] // 004642bc
        fadd st(0), st(0) // 004642c2
        fsubr dword ptr [native008fa6f4] // 004642c4
        fmul dword ptr [esi + 0x34] // 004642ca
        fadd dword ptr [esi + 0x30] // 004642cd
        mov dword ptr [esp], 0x76617267 // 004642d0
        fstp dword ptr [esp + 4] // 004642d7
        call dword ptr [edi + 0x48] // 004642db
        push eax
        mov eax, damageRandomSeed
        imul edx, dword ptr [eax], 0x41c64e6d
        pop eax // 004642de
        add edx, 0x3039 // 004642e8
        mov ecx, ebp // 004642ee
        push eax
        mov eax, damageRandomSeed
        mov dword ptr [eax], edx
        pop eax // 004642f0
        shr edx, 0x10 // 004642f6
        and edx, 0x7fff // 004642f9
        mov dword ptr [esp + 0x50], edx // 004642ff
        mov edi, dword ptr [ebp] // 00464303
        fild dword ptr [esp + 0x50] // 00464306
        add esp, -8 // 0046430a
        fmul dword ptr [native008fa6f8] // 0046430d
        fadd st(0), st(0) // 00464313
        fsubr dword ptr [native008fa6f4] // 00464315
        fmul dword ptr [esi + 0x3c] // 0046431b
        fadd dword ptr [esi + 0x38] // 0046431e
        mov dword ptr [esp], 0x63736976 // 00464321
        fstp dword ptr [esp + 4] // 00464328
        call dword ptr [edi + 0x48] // 0046432c
        push eax
        mov eax, damageRandomSeed
        imul edx, dword ptr [eax], 0x41c64e6d
        pop eax // 0046432f
        add edx, 0x3039 // 00464339
        mov ecx, ebp // 0046433f
        push eax
        mov eax, damageRandomSeed
        mov dword ptr [eax], edx
        pop eax // 00464341
        shr edx, 0x10 // 00464347
        and edx, 0x7fff // 0046434a
        mov dword ptr [esp + 0x50], edx // 00464350
        mov edi, dword ptr [ebp] // 00464354
        fild dword ptr [esp + 0x50] // 00464357
        add esp, -8 // 0046435b
        fmul dword ptr [native008fa6f8] // 0046435e
        fadd st(0), st(0) // 00464364
        fsubr dword ptr [native008fa6f4] // 00464366
        fmul dword ptr [esi + 0x44] // 0046436c
        fadd dword ptr [esi + 0x40] // 0046436f
        mov dword ptr [esp], 0x73697677 // 00464372
        fstp dword ptr [esp + 4] // 00464379
        call dword ptr [edi + 0x48] // 0046437d
        mov edx, dword ptr [ebp] // 00464380
        mov ecx, ebp // 00464383
        push dword ptr [esp + 0x34] // 00464385
        push 0x206c6f63 // 00464389
        call dword ptr [edx + 0x60] // 0046438e
        push edx
        mov edx, damageRandomSeed
        imul eax, dword ptr [edx], 0x41c64e6d
        pop edx // 00464391
        add eax, 0x3039 // 0046439b
        xor edx, edx // 004643a0
        push edx
        mov edx, damageRandomSeed
        mov dword ptr [edx], eax
        pop edx // 004643a2
        shr eax, 0x10 // 004643a7
        and eax, 0x7fff // 004643aa
        mov edi, dword ptr [ebp] // 004643af
        mov ecx, dword ptr [esi + 0x54] // 004643b2
        sub ecx, dword ptr [esi + 0x50] // 004643b5
        idiv ecx // 004643b8
        mov ecx, ebp // 004643ba
        add edx, dword ptr [esi + 0x50] // 004643bc
        push edx // 004643bf
        push 0x206d7266 // 004643c0
        call dword ptr [edi + 0x44] // 004643c5
        mov ecx, dword ptr [esp + 0x78] // 004643c8
        mov edx, dword ptr [ecx] // 004643cc
        push ebp // 004643ce
        call dword ptr [edx + 0x54] // 004643cf
        test ebx, ebx // 004643d2
        jne trash_00463ce8 // 004643d4
    trash_004643da:
        add esp, 0x64 // 004643da
        pop ebx // 004643dd
        pop ebp // 004643de
        pop esi // 004643df
        pop edi // 004643e0
        ret 0x18 // 004643e1
    trash_004643e4:
        fstp st(3) // 004643e4
        fstp st(1) // 004643e6
        fstp st(2) // 004643e8
        fstp st(1) // 004643ea
        fld dword ptr [native008fa700] // 004643ec
        fld dword ptr [native008fa700] // 004643f2
        jmp trash_00464190 // 004643f8
    trash_004643fd:
        fstp st(3) // 004643fd
        fstp st(1) // 004643ff
        fstp st(5) // 00464401
        fstp st(4) // 00464403
        fld dword ptr [native008fa700] // 00464405
        fld dword ptr [native008fa700] // 0046440b
        fxch st(5) // 00464411
        fxch st(1) // 00464413
        jmp trash_0046405a // 00464415
    trash_0046441a:
        fstp st(0) // 0046441a
        fstp st(0) // 0046441c
        fld dword ptr [native008fa700] // 0046441e
        fstp dword ptr [esp + 0x60] // 00464424
        fld dword ptr [native008fa700] // 00464428
        fstp dword ptr [esp + 0x5c] // 0046442e
        jmp trash_00463ee1 // 00464432
    trash_00464437:
        fstp st(2) // 00464437
        fstp st(2) // 00464439
        fstp st(2) // 0046443b
        fstp st(1) // 0046443d
        fld dword ptr [native008fa700] // 0046443f
        fld dword ptr [native008fa700] // 00464445
        fld dword ptr [native008fa700] // 0046444b
        fxch st(1) // 00464451
        fxch st(2) // 00464453
        fxch st(3) // 00464455
        jmp trash_00463dc6 // 00464457
    }
}
// END NATIVE TRASH BODY00463bb4

struct NativeDamageString {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    bool initialized = false;
    NativeDamageString() {
        auto* allocator = value.allocator;
        auto* storage = static_cast<char*>(allocator->methods->reallocate(allocator, nullptr, 1));
        const auto size = allocator->methods->blockSize(allocator, storage); // also when null
        if (storage) {
            value.count = 1;
            value.capacity = static_cast<std::int32_t>(size);
            value.characters = storage;
            *storage = 0;
            initialized = true;
        }
    }
    ~NativeDamageString() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    const char* text() const { return value.characters && value.count > 0 ? value.characters : ""; }
};

void debugDamage(VehicleScoreDamage* producer, NativeScoreVehicle* other, float mass,
                 float scaledImpulse, float projection, float raw, std::uint32_t staticWorld) {
    auto& services = lrc::car::VehicleScoreDamageServices::Required();
    auto* local = lrc_score_players::getLocalPlayer();
    auto* localCar = local->liveCar;
    auto* localVehicle = localCar ? localCar->vehicle : nullptr; // 004f5584
    if (other == localVehicle) {
        // Native varargs order is mass=clamped opponent, oppm=own vehicle here.
        const double arguments[5]{
            product64(&services.state.impulseCoefficient, scaledImpulse),
            product64(&services.state.collisionCoefficient, projection),
            promote32(raw), promote32(mass), promote32(producer->owner->vehicle->mass)};
        NativeDamageString text;
        if (text.initialized)
            lrc_score_host::formatString(&text.value, 0x80,
                "applied damage: c=%.03f, i=%.03f, T=%.03f, m=%.f, opp m=%.f",
                reinterpret_cast<const std::int32_t*>(arguments));
        auto& context = lrc::game::ScoreGameplayContext::Required();
        context.AddDebugText(text.text(), nullptr, nullptr, 0xffff0000u);
        services.LogText(text.text());
    }
    local = lrc_score_players::getLocalPlayer(); // reloaded after applied callbacks
    if (producer->owner == local->liveCar) {
        struct Received {
            double impulse, collision, raw, ownMass, opponentMass;
            std::uint32_t staticWorld;
        };
        const Received arguments{product64(&services.state.impulseCoefficient, scaledImpulse),
            product64(&services.state.collisionCoefficient, projection), promote32(raw),
            promote32(producer->owner->vehicle->mass), promote32(mass), staticWorld & 0xffu};
        NativeDamageString text;
        if (text.initialized)
            lrc_score_host::formatString(&text.value, 0x80,
                "received damage: c=%.03f, i=%.03f, T=%.03f, m=%.f, opp m=%.f, staticWorld = %d",
                reinterpret_cast<const std::int32_t*>(&arguments));
        auto& context = lrc::game::ScoreGameplayContext::Required();
        context.AddDebugText(text.text(), nullptr, nullptr, 0xff0000ffu);
        services.LogText(text.text());
    }
}

} // namespace

namespace lrc::car {

VehicleScoreDamageServices::VehicleScoreDamageServices(VehicleScoreDamageState state,
    physics::PhysicalMaterials& materials, game::ScoreReplayServices& replay) noexcept
    : state(state), materials(materials), replay(replay) {}
VehicleScoreDamageServices::~VehicleScoreDamageServices() { Deactivate(); }
void VehicleScoreDamageServices::Activate() {
    if (activeDamageServices && activeDamageServices != this)
        throw std::logic_error("LRC vehicle damage services already active");
    activeDamageServices = this;
    damageRandomSeed = &state.random;
}
void VehicleScoreDamageServices::Deactivate() noexcept {
    if (activeDamageServices == this) {
        activeDamageServices = nullptr;
        damageRandomSeed = nullptr;
    }
}
VehicleScoreDamageServices& VehicleScoreDamageServices::Required() {
    if (!activeDamageServices)
        throw std::logic_error("LRC native vehicle damage owners have not been connected");
    return *activeDamageServices;
}
void VehicleScoreDamageServices::EmitTrash(NativeTrashParameters* parameters, NativeTrashSource* source,
    float amount, const NativeScoreVector* point, const NativeScoreVector* normal,
    const NativeScoreVector* velocity, const NativeScoreVector* angularVelocity) {
    // Actual source/particle vtables are used by the full x86 routine. Its
    // temporary floor rounding mode is restored before the first engine call.
    emitNativeTrash(parameters, nullptr, source, amount, point, normal, velocity, angularVelocity);
}
void VehicleScoreDamageServices::ApplyNodeImpact(NativeVehicleImpactEffects* effects, float amount,
    std::int32_t node, const NativeScoreVector* point, const NativeScoreVector* normal,
    std::int32_t firstMaterial, std::int32_t secondMaterial) {
    (void)node; // native RET18 accepts but never reads this stack word
    const auto& interaction = materials.Interaction(firstMaterial, secondMaterial); // 006b7cd8
    for (std::size_t index = 0; index < interaction.effects.size(); ++index) {
        const auto& effect = materials.Effects()[interaction.effects[index]];
        if (effect.type != physics::CollisionEffectType::Trash) continue;
        effects->data->trash.firstFrame = effect.parameters.GetInt(0x6d726673u, 0); // 'sfrm'
        effects->data->trash.lastFrame = effect.parameters.GetInt(0x6d726665u, 0); // 'efrm'
        auto* physical = properties(effects->vehicle);
        EmitTrash(&effects->data->trash, effects->source, amount, point, normal,
                  &physical->velocity, &physical->angularVelocity);
    }
}
void VehicleScoreDamageServices::LogText(const char* text) {
    // 0067c9cc sets the final byte before _vsnprintf(...,4095,"\n%s",text).
    state.debugBuffer[4095] = 0;
    _snprintf(state.debugBuffer, 4095, "\n%s", text);
    if (state.debugSink) state.debugSink->methods->text(state.debugSink, state.debugBuffer);
}

void VehicleScoreDamageServices::DispatchWorldContact(NativeScoreVehicle* first,
    NativeScoreVehicle* second, const NativeScoreVector* impulse) {
    auto* registry = state.collisionRegistry;
    if (!registry || registry->observers.count == 0) return;
    NativePhysicalCollisionActor* firstActor = nullptr;
    NativePhysicalCollisionActor* secondActor = nullptr;
    // Each native search captures that table's count/storage; callbacks begin
    // only after all searches and can mutate the live observer table/count.
    auto searchA = [&](ScoreNativeTable<NativePhysicalCollisionActorA*>& table) {
        const auto count = table.count;
        auto** entries = table.entries;
        for (std::int32_t at = 0; at < count; ++at) {
            auto* entry = entries[at];
            if (entry->physical == first) firstActor = &entry->actor;
            entry = entries[at];
            if (entry->physical == second) secondActor = &entry->actor;
            if (firstActor && secondActor) break;
        }
    };
    searchA(registry->first);
    if (!firstActor || !secondActor) {
        const auto count = registry->second.count;
        auto** entries = registry->second.entries;
        for (std::int32_t at = 0; at < count; ++at) {
            auto* entry = entries[at];
            if (entry->physical == first) firstActor = &entry->actor;
            entry = entries[at];
            if (entry->physical == second) secondActor = &entry->actor;
            if (firstActor && secondActor) break;
        }
    }
    if (!firstActor || !secondActor) {
        searchA(registry->third);
        if (!firstActor && !secondActor) return;
    }
    for (std::int32_t at = 0; at < registry->observers.count; ++at) {
        // Keep the square root live for FCOMP threshold, rather than storing a
        // norm32 before this callback gate.
        auto* record = registry->observers.entries + at;
        unsigned char accepted;
        const float* threshold = &record->threshold;
        __asm {
            mov ecx, impulse
            fld dword ptr [ecx]
            fmul st(0), st(0)
            fld dword ptr [ecx + 4]
            fmul st(0), st(0)
            faddp st(1), st(0)
            fld dword ptr [ecx + 8]
            fmul st(0), st(0)
            faddp st(1), st(0)
            fsqrt
            mov edx, threshold
            fcomp dword ptr [edx]
            fnstsw ax
            sahf
            seta accepted
        }
        if (accepted) record->observer->methods->onContact(record->observer, firstActor, secondActor, impulse);
    }
}

} // namespace lrc::car

namespace {

bool impulseGate(VehicleScoreDamage* producer, float opponentMass, float square,
                 float* selectedMass, float* impulse) {
    unsigned char accepted;
    __asm {
        mov edx, producer
        fld dword ptr [edx + 0x84]
        fcom opponentMass
        fnstsw ax
        sahf
        fld opponentMass
        jc selected
        fst st(1)
    selected:
        fstp st(0)
        mov eax, selectedMass
        fst dword ptr [eax]
        fld square
        fmulp st(1), st(0)
        mov eax, impulse
        fst dword ptr [eax]
        fcomp dword ptr [edx + 0x70]
        fnstsw ax
        sahf
        setae accepted // native JNC, unordered fails
    }
    return accepted != 0;
}
float scaledImpulse32(float impulse, const float* scale, const float* materialScale) {
    float result;
    __asm {
        fld impulse
        mov edx, scale
        fmul dword ptr [edx]
        mov edx, materialScale
        fmul dword ptr [edx]
        fstp result
    }
    return result;
}

// 004c7841..004c78e1 keeps the norm and normalized Y/Z live. Only X is
// stored before the dot product. The norm==zero branch includes unordered.
float otherProjection32(NativeScoreVehicle* other, const NativeScoreVector* oriented,
                        const NativeScoreVector* impulse) {
    float result = 0.0f;
    float normalizedX;
    __asm {
        mov ecx, oriented
        fld dword ptr [ecx]
        fmul st(0), st(0)
        fld dword ptr [ecx + 4]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fld dword ptr [ecx + 8]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fsqrt
        fcomp qword ptr [native008fb868]
        fnstsw ax
        sahf
        jbe finished
        mov edx, other
        test edx, edx
        jz finished
        fld dword ptr [edx + 0x168]
        fst normalizedX
        fld dword ptr [edx + 0x16c]
        fxch st(1)
        fmul st(0), st(0)
        fld dword ptr [edx + 0x170]
        fld st(2)
        fmul st(0), st(0)
        faddp st(2), st(0)
        fld st(0)
        fmul st(0), st(0)
        faddp st(2), st(0)
        fxch st(1)
        fsqrt
        fcom dword ptr [nativeZero]
        fnstsw ax
        sahf
        jz zeroLength
        fld normalizedX
        fdiv st(0), st(1)
        fxch st(1)
        fdiv st(3), st(0)
        fxch st(1)
        fstp normalizedX
        fdivp st(1), st(0)
        jmp dotProduct
    zeroLength:
        fstp st(0)
        fstp st(1)
        fstp st(0)
        fld dword ptr [nativeZero]
        fstp normalizedX
        fld dword ptr [nativeZero]
        fld dword ptr [nativeZero]
    dotProduct:
        mov ecx, impulse
        fld normalizedX
        fmul dword ptr [ecx]
        fxch st(2)
        fmul dword ptr [ecx + 4]
        faddp st(2), st(0)
        fmul dword ptr [ecx + 8]
        faddp st(1), st(0)
        fld dword ptr [nativeZero]
        fcom st(1)
        fnstsw ax
        sahf
        jbe keepProjection
        fst st(1)
    keepProjection:
        fstp st(0)
        fstp result
    finished:
    }
    return result;
}
float combinedDamage32(const float* impulseCoefficient, float impulse,
                       const float* collisionCoefficient, float projection) {
    float result;
    __asm {
        mov edx, impulseCoefficient
        fld dword ptr [edx]
        fmul impulse
        fld projection
        mov edx, collisionCoefficient
        fmul dword ptr [edx]
        faddp st(1), st(0)
        fstp result
    }
    return result;
}
float nodeContribution32(NativeVehicleDamageMesh* mesh, NativeVehicleDamageNode* node,
                         VehicleScoreDamage* producer, std::uint8_t* readOnly, float raw) {
    float result;
    __asm {
        mov edx, node
        push dword ptr [edx]
        mov ecx, mesh
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0x60] // genuine Engine return remains liveST0
        mov edx, node
        fld dword ptr [edx + 4]
        mov ecx, producer
        movzx edi, byte ptr [ecx + 0x88]
        mov edx, readOnly
        mov eax, edi
        mov byte ptr [edx], al
        fmul raw
        fmulp st(1), st(0)
        fstp result
    }
    return result;
}
void accumulateNodeDamage(VehicleScoreDamage* producer, std::int32_t index, float damage) {
    __asm {
        mov eax, producer
        mov ecx, dword ptr [eax + 0x1c]
        mov edi, index
        fld dword ptr [ecx + edi*4]
        fld damage
        fadd st(1), st(0)
        fxch st(1)
        fstp dword ptr [ecx + edi*4]
        fld dword ptr [eax + 0x24]
        faddp st(1), st(0)
        fstp dword ptr [eax + 0x24]
    }
}
bool storeRemainingEnergy(VehicleScoreDamage* producer, float damage, NativeScoreModifierOwner* owner) {
    unsigned char saved;
    __asm {
        mov ebx, producer
        mov edx, owner
        fld dword ptr [ebx + 0x80]
        fmul damage
        fsubr dword ptr [edx + 0x1c]
        fcom dword ptr [nativeZero]
        fnstsw ax
        sahf
        seta saved
        jbe exhausted
        fstp dword ptr [edx + 0x1c]
        jmp finished
    exhausted:
        fstp st(0)
    finished:
    }
    return saved != 0;
}
bool largeEnergy(VehicleScoreDamage* producer, float damage) {
    unsigned char result;
    __asm {
        mov edx, producer
        fld damage
        fmul dword ptr [edx + 0x80]
        fcomp dword ptr [native008fa6f4]
        fnstsw ax
        sahf
        seta result
    }
    return result != 0;
}

} // namespace

float VehicleScoreDamage::process(NativeScoreVehicle* other, std::int32_t contactNode,
    float opponentMass, float projectedVelocitySquared, std::int32_t firstMaterial,
    std::int32_t secondMaterial, const NativeScoreVector* orientedOtherProjection,
    const NativeScoreVector* contactImpulse, std::uint32_t staticWorldWord,
    std::uint8_t* destroyed, const NativeScoreVector* point, const NativeScoreVector* normal) {
    if (!owner || !owner->vehicle) return 0.0f;
    auto* vehicle = owner->vehicle;
    if (!(vehicle->methods->command(vehicle, 0x10000001u) & 0xffu)) return 0.0f;
    vehicle = owner->vehicle; // original re-reads owner/vehicle after virtual command
    if (!vehicle || owner->damageDisabled) return 0.0f;
    *destroyed = 0; // native only writes this byte after the owner gate
    auto& services = lrc::car::VehicleScoreDamageServices::Required();
    services.replay.PlaybackEnabled(); // 0050c980 return is intentionally unused
    if (vehicle->resetting || contactNode < 0) return 0.0f;
    if (!services.materials.Material(secondMaterial).makesDamage) return 0.0f;
    float selectedMass, impulse;
    if (!impulseGate(this, opponentMass, projectedVelocitySquared, &selectedMass, &impulse)) return 0.0f;
    const auto& material = services.materials.Material(secondMaterial); // separate native lookup
    impulse = scaledImpulse32(impulse, &impulseScale, &material.damageScale);
    const float projection = otherProjection32(other, orientedOtherProjection, contactImpulse);
    const bool debug = services.state.debug != 0; // captured before the x87 coefficient sum
    const float raw = combinedDamage32(&services.state.impulseCoefficient, impulse,
                                       &services.state.collisionCoefficient, projection);
    if (debug) debugDamage(this, other, selectedMass, impulse, projection, raw, staticWorldWord);

    float result = 0.0f;
    auto* list = contacts;
    auto count = list[contactNode].count;
    for (std::int32_t at = 0; at < count; ++at) {
        auto* records = list[contactNode].entries;
        auto* entry = records + at;
        if (entry->node == -1) continue; // keeps the previous native count in EDX
        std::uint8_t capturedReadOnly;
        const float contribution = nodeContribution32(mesh, entry, this, &capturedReadOnly, raw);
        if (!capturedReadOnly) accumulateNodeDamage(this, entry->node, contribution);
        result = sum32(result, contribution);
        auto* effects = vehicle->methods->impactEffects(vehicle); // +74, no substitute effects object
        services.ApplyNodeImpact(effects, contribution, entry->node, point, normal,
                                 firstMaterial, secondMaterial);
        if (deformEnabled && !readOnlyDamage) {
            mesh->methods->beginUpdate(mesh);
            const auto node = entry->node; // re-read after the Engine callback
            const float current = nodeDamage[node];
            mesh->methods->setNodeDamage(mesh, node, current);
            struct Event { std::int32_t vehicle, node; float damage; };
            Event event;
            event.vehicle = services.replay.VehicleIndex(vehicle);
            event.node = entry->node;
            event.damage = current;
            services.replay.Emit(0x20676d64u, &event, 12); // 'dmg ', 0050c9f4
            updateField68 = 0;
        }
        list = contacts;
        count = list[contactNode].count;
    }
    processEnergy(other, result, destroyed);
    if (largeEnergy(this, result)) lrc_score_players::getLocalPlayer();
    if (owner) {
        DispatchScoreDamage(*owner->modifiers, result,
                           static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(other)));
        lrc::car::ApplyVehicleDamageProperties(owner->vehicle);
    }
    return result;
}

namespace {
// This class has the native single-inheritance x86 member-call representation.
// A memory JMP reads its code word without creating another C++ call/return.
const auto nativeVehicleDamageProcessBody = &VehicleScoreDamage::process;
static_assert(sizeof(nativeVehicleDamageProcessBody) == 4);
}
__declspec(naked) float __fastcall ProcessNativeVehicleScoreDamage(VehicleScoreDamage*, void*,
    NativeScoreVehicle*, std::int32_t, float, float, std::int32_t, std::int32_t,
    const NativeScoreVector*, const NativeScoreVector*, std::uint32_t, std::uint8_t*,
    const NativeScoreVector*, const NativeScoreVector*) {
    __asm { jmp dword ptr [nativeVehicleDamageProcessBody] }
}
__declspec(naked) void __fastcall EmitNativeVehicleTrash(NativeTrashParameters*, void*,
    NativeTrashSource*, float, const NativeScoreVector*, const NativeScoreVector*,
    const NativeScoreVector*, const NativeScoreVector*) {
    __asm { jmp emitNativeTrash }
}

void VehicleScoreDamage::processEnergy(NativeScoreVehicle* other, float damage, std::uint8_t* destroyed) {
    // 004c7f28 dereferences owner before its TEST/JZ. The view is required even
    // though the original has a later null check; do not add an early fallback.
    auto* vehicle = owner->vehicle;
    if (!owner || readOnlyDamage) return;
    if (storeRemainingEnergy(this, damage, owner)) return;
    if (!resetOnDestroyed) {
        owner->resetElapsed = 0.0f;
        owner->scorePaused = 1;
        owner->resetRequested = 1;
        owner->player->raceStatus = 5; // carDestroyed in the seven native status names
        return;
    }
    auto& collisions = lrc::game::ScoreGameplayContext::Required().collisions;
    if (collisions.NetworkActive()) {
        auto attacker = -1;
        if (other && other->gameOwner) attacker = other->gameOwner->player->networkId;
        auto* player = owner->player;
        if (player != lrc_score_players::getLocalPlayer()) return;
        collisions.NetworkReset(owner->player->networkId, attacker);
        return;
    }
    collisions.ResetVehicle(vehicle, other);
    // Includes the native zero-count memset(NULL,0,0) path. Negative counts and
    // the current CRT's invalid-pointer behavior remain an ABI boundary.
    std::memset(nodeDamageCount > 0 ? nodeDamage : nullptr, 0,
                static_cast<std::uint32_t>(nodeDamageCount) * 4u);
    *destroyed = 1;
}

namespace {

void calculateProjection(NativeScoreVehicle* first, NativeScoreVehicle* second,
    const NativeScoreVector* axis, NativeScoreVector* raw,
    NativeScoreVector* firstFiltered, NativeScoreVector* secondFiltered) {
    // 00482cf3..00482def. Explicit x87 destinations preserve D8/DC forms;
    // first dot uses live components, second dot uses the stored negatives.
    __asm {
        mov esi, first
        mov edx, second
        mov ebx, axis
        fld dword ptr [esi + 0x168]
        fsub dword ptr [edx + 0x168]
        fld dword ptr [esi + 0x16c]
        fsub dword ptr [edx + 0x16c]
        fld dword ptr [esi + 0x170]
        fsub dword ptr [edx + 0x170]
        fld dword ptr [ebx]
        fmul st(3), st(0)
        fld dword ptr [ebx + 4]
        fmul st(3), st(0)
        fxch st(3)
        faddp st(4), st(0)
        fld dword ptr [ebx + 8]
        fmul st(2), st(0)
        fxch st(2)
        faddp st(4), st(0)
        fmul st(0), st(3)
        fxch st(2)
        fmul st(0), st(3)
        fxch st(3)
        fmulp st(1), st(0)
        fxch st(1)
        mov edi, raw
        fst dword ptr [edi]
        fxch st(2)
        fst dword ptr [edi + 4]
        fxch st(1)
        fst dword ptr [edi + 8]
        fxch st(2)
        mov ecx, firstFiltered
        fst dword ptr [ecx]
        fxch st(1)
        fst dword ptr [ecx + 4]
        fxch st(2)
        fst dword ptr [ecx + 8]
        fxch st(1)
        fmul dword ptr [esi + 0x168]
        fxch st(2)
        fmul dword ptr [esi + 0x16c]
        faddp st(2), st(0)
        fmul dword ptr [esi + 0x170]
        faddp st(1), st(0)
        fld dword ptr [nativeZero]
        fcompp
        fnstsw ax
        sahf
        jbe firstAccepted
        mov dword ptr [ecx], 0
        mov dword ptr [ecx + 4], 0
        mov dword ptr [ecx + 8], 0
    firstAccepted:
        fld dword ptr [edi]
        fchs
        fld dword ptr [edi + 4]
        fchs
        fld dword ptr [edi + 8]
        fchs
        fxch st(2)
        mov ecx, secondFiltered
        fst dword ptr [ecx]
        fxch st(1)
        fst dword ptr [ecx + 4]
        fxch st(2)
        fst dword ptr [ecx + 8]
        fxch st(1)
        fmul dword ptr [edx + 0x168]
        fxch st(2)
        fmul dword ptr [edx + 0x16c]
        faddp st(2), st(0)
        fmul dword ptr [edx + 0x170]
        faddp st(1), st(0)
        fcomp dword ptr [nativeZero]
        fnstsw ax
        sahf
        jnc secondAccepted
        mov dword ptr [ecx], 0
        mov dword ptr [ecx + 4], 0
        mov dword ptr [ecx + 8], 0
    secondAccepted:
    }
}

bool applyOverride(NativeVehicleDamageParameter* parameter, const NativeVehicleDamageOverride* value) {
    if (parameter->assigned) return false;
    // 0049cc64..0049cc87 preserves live multiplier and original. FCMP/JZ
    // treats an unordered multiplier like zero, copying raw value bits.
    __asm {
        mov ecx, parameter
        mov edx, value
        fld dword ptr [nativeZero]
        fld dword ptr [edx]
        fcom st(1)
        fnstsw ax
        sahf
        jz directAssignment
        mov eax, dword ptr [ecx + 4]
        fld dword ptr [ecx]
        fmul st(1), st(0)
        fld dword ptr [edx + 4]
        fadd dword ptr [eax]
        faddp st(2), st(0)
        fsubp st(1), st(0)
        fstp dword ptr [eax]
        fstp st(0)
        jmp finished
    directAssignment:
        fstp st(0)
        mov byte ptr [ecx + 8], 1
        mov eax, dword ptr [ecx + 4]
        mov edx, dword ptr [edx + 4]
        mov dword ptr [eax], edx
        fstp st(0)
    finished:
    }
    return true;
}
float selfDivision32(float value) {
    float result;
    __asm {
        fld value
        fdiv st(0), st(0)
        fstp result
    }
    return result;
}
float stored32(const float* value) {
    float result;
    __asm {
        mov ecx, value
        fld dword ptr [ecx]
        fstp result
    }
    return result;
}
void scaleProduct(float* value, float factor) {
    __asm {
        fld factor
        mov edx, value
        fld dword ptr [edx]
        fmul st(0), st(1)
        fstp dword ptr [edx]
        fstp st(0)
    }
}
void scaleDivision(float* value, float factor) {
    __asm {
        fld factor
        mov edx, value
        fld dword ptr [edx]
        fdiv st(0), st(1)
        fstp dword ptr [edx]
        fstp st(0)
    }
}

} // namespace

void __fastcall ProcessVehicleScoreCollision(NativeScoreVehicle* first,
    const NativeVehicleCollisionPart* firstPart, const NativeScoreVector* firstImpulse,
    NativeScoreVehicle* second, const NativeVehicleCollisionPart* secondPart,
    const NativeScoreVector* secondImpulse, const NativeScoreVector* projectionAxis,
    NativeScoreVector* firstOutput, NativeScoreVector* secondOutput,
    const NativeScoreVector* point, const NativeScoreVector* normal) {
    auto& services = lrc::car::VehicleScoreDamageServices::Required();
    services.DispatchWorldContact(first, second, firstImpulse);
    NativeScoreVector raw, firstProjection, secondProjection;
    calculateProjection(first, second, projectionAxis, &raw, &firstProjection, &secondProjection);
    float firstDamage = 0.0f, secondDamage = 0.0f;
    auto* scoredFirst = first->methods->command(first, 0x10000001u) & 0xffu ? first : nullptr;
    auto* scoredSecond = second->methods->command(second, 0x10000001u) & 0xffu ? second : nullptr;
    firstOutput->x = 0.0f;
    firstOutput->y = 0.0f;
    firstOutput->z = 0.0f;
    secondOutput->x = 0.0f;
    secondOutput->y = 0.0f;
    secondOutput->z = 0.0f;
    // Native caller stack bytes may stay unassigned on early exits. Both
    // Damage modifier third words are unused; initialized source scratch avoids
    // reading indeterminate C++ storage without inventing a destruction result.
    std::uint8_t firstDestroyed = 0, secondDestroyed = 0;
    if (scoredFirst && scoredFirst->scoreDamage) {
        const auto node = firstPart->contactNode;
        const float mass = second->mass;
        const float square = vectorSquare32(&raw);
        firstDamage = scoredFirst->scoreDamage->process(scoredSecond, node, mass, square,
            firstPart->material, secondPart->material, &secondProjection, firstImpulse, 0,
            &firstDestroyed, point, normal);
    }
    if (scoredSecond && scoredSecond->scoreDamage) {
        const float square = vectorSquare32(&raw);
        const NativeScoreVector oppositeNormal{negate32(normal->x), negate32(normal->y), negate32(normal->z)};
        secondDamage = scoredSecond->scoreDamage->process(scoredFirst, secondPart->contactNode,
            first->mass, square, secondPart->material, firstPart->material, &firstProjection,
            secondImpulse, 0, &secondDestroyed, point, &oppositeNormal);
    }
    // The original first modifier receives damage taken by the second vehicle,
    // and vice versa. The helper preserves both damage hooks and both impact
    // hooks (Blocking then Overtake), with freshly read manager entries.
    DispatchVehicleScoreCollision(scoredFirst, scoredSecond, firstDamage, secondDamage,
                                  secondDestroyed, firstDestroyed, firstImpulse, secondImpulse);
}

namespace lrc::car {

std::uint32_t ApplyVehicleDamageProperties(NativeScoreVehicle* vehicle) {
    auto* view = properties(vehicle);
    const float oldMass = stored32(&view->mass);
    std::uint32_t restorationWord = floatWord(&view->mass);
    view->methods->prepare(vehicle);
    // The original reuses EDI as its destination pointer, and saves/restores it
    // each iteration. For more than one record its final saved word is the
    // previous destination pointer. Keep that native scratch behavior.
    std::uint32_t scratch = restorationWord;
    std::uint32_t savedScratch = restorationWord;
    bool visitedRecord = false;
    for (std::int32_t at = 0; at < view->parameters.count; ++at) {
        visitedRecord = true;
        savedScratch = scratch;
        auto& parameter = view->parameters.entries[at];
        scratch = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(parameter.destination));
        storeWord(parameter.destination, floatWord(&parameter.original));
        parameter.assigned = 0;
    }
    if (visitedRecord) restorationWord = savedScratch;
    std::uint32_t accepted = 1;
    auto* source = view->setup->resource->source;
    if (source && !(source->methods->apply(source, &view->parameters) & 0xffu)) accepted = 0;
    source = view->additionalResource->source;
    if (source && !(source->methods->apply(source, &view->parameters) & 0xffu)) accepted = 0;
    source = view->parameterSource;
    if (source && !(source->methods->apply(source, &view->parameters) & 0xffu)) accepted = 0;
    for (std::int32_t at = 0; at < view->overrideNames.count; ++at) {
        auto count = view->parameters.count;
        for (std::int32_t parameter = 0; parameter < count; ++parameter) {
            auto& name = view->overrideNames.entries[at];
            auto* record = view->parameters.entries + parameter;
            const char* text = name.characters && name.count > 0 ? name.characters : "";
            if (std::strcmp(text, record->name) != 0) continue;
            if (applyOverride(record, view->overrideValues.entries + at)) break;
            accepted = 0;
            count = view->parameters.count;
        }
    }
    view->methods->commit(vehicle);
    view->field500 = 0;
    view->field4f8 = 0;
    storeWord(&view->replayMultiplier, floatWord(&view->defaultReplayMultiplier));
    if (!equalOrUnordered(oldMass, view->mass)) {
        storeWord(&view->mass, restorationWord);
        // 0049cd21 is FDIV ST0,ST0, not oldMass/newMass. Keep its NaN and
        // infinity behavior even though finite input normally produces1.
        ReweightVehicle(vehicle, selfDivision32(oldMass));
        storeWord(&view->massScale, 0x3f800000u);
    }
    auto count = view->sourceValues.count;
    if (count == 0) return accepted;
    NativeScoreVector* destination;
    if (count <= view->working.capacity) {
        view->working.count = count;
        destination = view->working.entries;
    } else {
        auto* allocator = view->working.allocator;
        auto* old = view->working.entries;
        const bool inPlace = allocator->methods->hasCapacity(allocator, old,
            static_cast<std::uint32_t>(count) * 12u);
        auto bytes = allocator->methods->blockSize(allocator, old); // called even on false
        if (inPlace) {
            destination = view->working.entries;
        } else {
            allocator = view->working.allocator;
            destination = static_cast<NativeScoreVector*>(allocator->methods->allocate(allocator,
                static_cast<std::uint32_t>(view->sourceValues.count) * 12u));
            bytes = allocator->methods->blockSize(allocator, destination);
            if (!destination) return accepted;
            auto* releaseAllocator = view->working.allocator;
            releaseAllocator->methods->release(releaseAllocator, view->working.entries);
            view->working.entries = destination;
        }
        view->working.capacity = static_cast<std::int32_t>(bytes / 12u);
        count = view->sourceValues.count;
        view->working.count = count;
    }
    std::memcpy(destination, view->sourceValues.entries, static_cast<std::uint32_t>(count) * 12u);
    return accepted;
}

std::uint32_t ReweightVehicle(NativeScoreVehicle* vehicle, float factor) {
    unsigned char rejected;
    __asm {
        fld factor
        fcom qword ptr [native008fa9e0]
        fnstsw ax
        sahf
        setb rejected
        jc finished
        fcom dword ptr [native008fa6f4]
        fnstsw ax
        sahf
        sete rejected
    finished:
        fstp st(0)
    }
    if (rejected) return 0;
    scaleProduct(&properties(vehicle)->massScale, factor);
    scaleProduct(&vehicle->mass, factor);
    scaleDivision(&vehicle->inverseTotalWeight, factor);
    for (std::int32_t at = 0; at < vehicle->bodyCount; ++at) {
        scaleProduct(&vehicle->bodies[at].weight, factor);
        scaleDivision(&vehicle->bodies[at].inverseWeight, factor);
    }
    for (std::int32_t at = 0; at < vehicle->segmentCount; ++at) {
        scaleProduct(&vehicle->segments[at].weight, factor);
        scaleDivision(&vehicle->segments[at].inverseWeight, factor);
    }
    return 1;
}

} // namespace lrc::car
