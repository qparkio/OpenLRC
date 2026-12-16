#include "ScorePlayerRanking.h"

namespace lrc_score_players {
namespace {
const std::uint32_t rankLiteral_008fbde8 = 0x00000000u;
const std::uint32_t rankLiteral_008fbdec = 0x00000000u;
const std::uint32_t rankLiteral_008fbdf0 = 0x00000000u;
const std::uint32_t rankLiteral_008fbdf4 = 0x00000000u;
const std::uint32_t rankLiteral_008fbdf8 = 0x00000000u;
const std::uint32_t rankLiteral_008fbdfc = 0x00000000u;
}

// 004dc884
__declspec(naked) std::int32_t __fastcall CompareTotalRank(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        mov eax, dword ptr [ecx]
        mov edx, dword ptr [edx]
        mov eax, dword ptr [eax + 0x1c]
        sub eax, dword ptr [edx + 0x1c]
        ret
    }
}

// 004dc890
__declspec(naked) std::int32_t __fastcall ComparePendingRank(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        mov eax, dword ptr [ecx]
        mov edx, dword ptr [edx]
        mov eax, dword ptr [eax + 0xc]
        sub eax, dword ptr [edx + 0xc]
        ret
    }
}

// 004dc89c
__declspec(naked) std::int32_t __fastcall CompareProgressRank(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        mov eax, dword ptr [ecx]
        mov edx, dword ptr [edx]
        mov eax, dword ptr [eax + 4]
        sub eax, dword ptr [edx + 4]
        ret
    }
}

// 004dc8a8
__declspec(naked) std::int32_t __fastcall CompareCounterRank(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        mov eax, dword ptr [ecx]
        mov edx, dword ptr [edx]
        mov eax, dword ptr [eax + 0x20]
        sub eax, dword ptr [edx + 0x20]
        ret
    }
}

// 004dc8b4
__declspec(naked) std::int32_t __fastcall CompareRaceRank(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        mov eax, dword ptr [ecx]
        mov edx, dword ptr [edx]
        mov eax, dword ptr [eax + 8]
        sub eax, dword ptr [edx + 8]
        ret
    }
}

// 004dc8c0
__declspec(naked) std::int32_t __fastcall CompareSportRank(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        mov eax, dword ptr [ecx]
        mov edx, dword ptr [edx]
        mov eax, dword ptr [eax + 0x10]
        sub eax, dword ptr [edx + 0x10]
        ret
    }
}

// 004dc8cc
__declspec(naked) std::int32_t __fastcall CompareAggressiveRank(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        mov eax, dword ptr [ecx]
        mov edx, dword ptr [edx]
        mov eax, dword ptr [eax + 0x14]
        sub eax, dword ptr [edx + 0x14]
        ret
    }
}

// 004dc8d8
__declspec(naked) std::int32_t __fastcall CompareExtremeRank(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        mov eax, dword ptr [ecx]
        mov edx, dword ptr [edx]
        mov eax, dword ptr [eax + 0x18]
        sub eax, dword ptr [edx + 0x18]
        ret
    }
}

// 004dc8e4
__declspec(naked) std::int32_t __fastcall CompareAllScores(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        mov eax, dword ptr [ecx]
        mov eax, dword ptr [eax + 0x90]
        fld dword ptr [eax + 0xc]
        fadd dword ptr [eax + 0x10]
        fadd dword ptr [eax + 0x14]
        fld dword ptr [eax]
        fadd dword ptr [eax + 4]
        fadd dword ptr [eax + 8]
        mov eax, dword ptr [edx]
        mov eax, dword ptr [eax + 0x90]
        faddp st(1), st(0)
        fld dword ptr [eax + 0xc]
        fadd dword ptr [eax + 0x10]
        fadd dword ptr [eax + 0x14]
        fld dword ptr [eax]
        fadd dword ptr [eax + 4]
        fadd dword ptr [eax + 8]
        faddp st(1), st(0)
        fsubp st(1), st(0)
        fld dword ptr [rankLiteral_008fbde8]
        fcom st(1)
        fnstsw ax
        sahf
        ja rank_004dc939
        fcompp
        fnstsw ax
        sahf
        jae rank_004dc936
        mov eax, 0xffffffff
        ret
    rank_004dc936:
        xor eax, eax
        ret
    rank_004dc939:
        fstp st(0)
        fstp st(0)
        mov eax, 1
        ret
    }
}

// 004dc944
__declspec(naked) std::int32_t __fastcall CompareCounter(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        push ebp
        mov eax, dword ptr [edx]
        mov ebp, dword ptr [eax + 0x94]
        mov eax, dword ptr [ecx]
        mov eax, dword ptr [eax + 0x94]
        mov ebp, dword ptr [ebp + 0x68]
        sub ebp, dword ptr [eax + 0x68]
        je rank_004dc961
        mov eax, ebp
        pop ebp
        ret
    rank_004dc961:
        call CompareProgress
        pop ebp
        ret
    }
}

// 004dc968
__declspec(naked) std::int32_t __fastcall CompareProgress(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        push ebp
        mov ebp, edx
        mov edx, dword ptr [ecx]
        movzx eax, byte ptr [edx + 0x7c]
        mov ecx, dword ptr [ebp]
        movzx ebp, byte ptr [ecx + 0x7c]
        cmp eax, ebp
        jg rank_004dc99e
        jl rank_004dca05
        fld dword ptr [edx + 0x24]
        test eax, eax
        fld dword ptr [ecx + 0x24]
        je rank_004dc9a9
        test ebp, ebp
        je rank_004dc9a9
        fcom st(1)
        fnstsw ax
        sahf
        jb rank_004dca0c
        fcompp
        fnstsw ax
        sahf
        jbe rank_004dc9a5
    rank_004dc99e:
        mov eax, 1
        pop ebp
        ret
    rank_004dc9a5:
        xor eax, eax
        pop ebp
        ret
    rank_004dc9a9:
        fld dword ptr [rankLiteral_008fbdec]
        fcom st(2)
        fnstsw ax
        sahf
        jae rank_004dc9c5
        fcom st(1)
        fnstsw ax
        sahf
        jae rank_004dca12
        fxch st(1)
        fsubp st(2), st(0)
        fxch st(1)
        jmp rank_004dc9f7
    rank_004dc9c5:
        fstp st(2)
        fcomp st(1)
        fnstsw ax
        sahf
        jbe rank_004dc9d7
        fstp st(0)
        mov eax, 1
        pop ebp
        ret
    rank_004dc9d7:
        mov edx, dword ptr [edx + 0x94]
        test edx, edx
        je rank_004dca1a
        mov eax, dword ptr [ecx + 0x94]
        test eax, eax
        je rank_004dca1e
        fld dword ptr [eax + 0xc4]
        fsub dword ptr [edx + 0xc4]
    rank_004dc9f7:
        fcom st(1)
        fnstsw ax
        sahf
        ja rank_004dca22
        fcompp
        fnstsw ax
        sahf
        jae rank_004dc9a5
    rank_004dca05:
        mov eax, 0xffffffff
        pop ebp
        ret
    rank_004dca0c:
        fstp st(0)
        fstp st(0)
        jmp rank_004dca05
    rank_004dca12:
        fstp st(1)
        fstp st(0)
        fstp st(0)
        jmp rank_004dca05
    rank_004dca1a:
        fstp st(0)
        jmp rank_004dc9a5
    rank_004dca1e:
        fstp st(0)
        jmp rank_004dc9a5
    rank_004dca22:
        fstp st(1)
        fstp st(0)
        jmp rank_004dc99e
    }
}

// 004dca2c
__declspec(naked) std::int32_t __fastcall CompareRaceModeScore(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        sub esp, 0x18
        mov eax, dword ptr [ecx]
        mov eax, dword ptr [eax + 0x94]
        test eax, eax
        je rank_004dca70
        mov edx, dword ptr [edx]
        mov edx, dword ptr [edx + 0x94]
        test edx, edx
        je rank_004dca70
        fld dword ptr [edx + 0x20]
        fsub dword ptr [eax + 0x20]
        fnstcw word ptr [esp]
        movzx eax, word ptr [esp]
        or eax, 0xc00
        mov dword ptr [esp + 8], eax
        fldcw word ptr [esp + 8]
        fistp dword ptr [esp + 0x10]
        fldcw word ptr [esp]
        mov eax, dword ptr [esp + 0x10]
        add esp, 0x18
        ret
    rank_004dca70:
        xor eax, eax
        add esp, 0x18
        ret
    }
}

// 004dca78
__declspec(naked) std::int32_t __fastcall CompareKnockouts(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        push ebp
        mov eax, dword ptr [ecx]
        mov eax, dword ptr [eax + 0x94]
        test eax, eax
        je rank_004dcaa4
        mov ebp, dword ptr [edx]
        mov ebp, dword ptr [ebp + 0x94]
        test ebp, ebp
        je rank_004dcaa4
        mov ebp, dword ptr [ebp + 0x18]
        sub ebp, dword ptr [eax + 0x18]
        jne rank_004dcaa0
        call ComparePendingScores
        pop ebp
        ret
    rank_004dcaa0:
        mov eax, ebp
        pop ebp
        ret
    rank_004dcaa4:
        xor eax, eax
        pop ebp
        ret
    }
}

// 004dcaa8
__declspec(naked) std::int32_t __fastcall ComparePendingScores(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        mov eax, dword ptr [ecx]
        mov eax, dword ptr [eax + 0x90]
        fld dword ptr [eax]
        fadd dword ptr [eax + 4]
        fadd dword ptr [eax + 8]
        mov eax, dword ptr [edx]
        mov eax, dword ptr [eax + 0x90]
        fld dword ptr [eax]
        fadd dword ptr [eax + 4]
        fadd dword ptr [eax + 8]
        fsubp st(1), st(0)
        fld dword ptr [rankLiteral_008fbdf0]
        fcom st(1)
        fnstsw ax
        sahf
        ja rank_004dcae7
        fcompp
        fnstsw ax
        sahf
        jae rank_004dcae4
        mov eax, 0xffffffff
        ret
    rank_004dcae4:
        xor eax, eax
        ret
    rank_004dcae7:
        fstp st(0)
        fstp st(0)
        mov eax, 1
        ret
    }
}

// 004dcaf4
__declspec(naked) std::int32_t __fastcall CompareSportScore(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        push ebp
        push esi
        mov ebp, edx
        mov eax, dword ptr [ecx]
        mov ecx, dword ptr [eax + 0x90]
        push 0
        call ScoreHolder::getPendingScore
        fstp dword ptr [esp]
        mov eax, dword ptr [ebp]
        mov ecx, dword ptr [eax + 0x90]
        push 0
        call ScoreHolder::getPendingScore
        fld dword ptr [esp]
        fsubrp st(1), st(0)
        fst dword ptr [esp]
        fld dword ptr [rankLiteral_008fbdf4]
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        sahf
        jb rank_004dcb48
        fld dword ptr [esp]
        fcompp
        fnstsw ax
        sahf
        jbe rank_004dcb43
        mov eax, 0xffffffff
        pop ecx
        pop ebp
        ret
    rank_004dcb43:
        xor eax, eax
        pop ecx
        pop ebp
        ret
    rank_004dcb48:
        fstp st(0)
        mov eax, 1
        pop ecx
        pop ebp
        ret
    }
}

// 004dcb54
__declspec(naked) std::int32_t __fastcall CompareAggressiveScore(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        push ebp
        push esi
        mov ebp, edx
        mov eax, dword ptr [ecx]
        mov ecx, dword ptr [eax + 0x90]
        push 1
        call ScoreHolder::getPendingScore
        fstp dword ptr [esp]
        mov eax, dword ptr [ebp]
        mov ecx, dword ptr [eax + 0x90]
        push 1
        call ScoreHolder::getPendingScore
        fld dword ptr [esp]
        fsubrp st(1), st(0)
        fst dword ptr [esp]
        fld dword ptr [rankLiteral_008fbdf8]
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        sahf
        jb rank_004dcba8
        fld dword ptr [esp]
        fcompp
        fnstsw ax
        sahf
        jbe rank_004dcba3
        mov eax, 0xffffffff
        pop ecx
        pop ebp
        ret
    rank_004dcba3:
        xor eax, eax
        pop ecx
        pop ebp
        ret
    rank_004dcba8:
        fstp st(0)
        mov eax, 1
        pop ecx
        pop ebp
        ret
    }
}

// 004dcbb4
__declspec(naked) std::int32_t __fastcall CompareExtremeScore(NativeScorePlayer* const*, NativeScorePlayer* const*) {
    __asm {
        push ebp
        push esi
        mov ebp, edx
        mov eax, dword ptr [ecx]
        mov ecx, dword ptr [eax + 0x90]
        push 2
        call ScoreHolder::getPendingScore
        fstp dword ptr [esp]
        mov eax, dword ptr [ebp]
        mov ecx, dword ptr [eax + 0x90]
        push 2
        call ScoreHolder::getPendingScore
        fld dword ptr [esp]
        fsubrp st(1), st(0)
        fst dword ptr [esp]
        fld dword ptr [rankLiteral_008fbdfc]
        fxch st(1)
        fcomp st(1)
        fnstsw ax
        sahf
        jb rank_004dcc08
        fld dword ptr [esp]
        fcompp
        fnstsw ax
        sahf
        jbe rank_004dcc03
        mov eax, 0xffffffff
        pop ecx
        pop ebp
        ret
    rank_004dcc03:
        xor eax, eax
        pop ecx
        pop ebp
        ret
    rank_004dcc08:
        fstp st(0)
        mov eax, 1
        pop ecx
        pop ebp
        ret
    }
}
}
