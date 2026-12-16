static const std::uint32_t noiseData00903e68=0x40400000u;
static const std::uint32_t noiseData00903e6c=0xbf800000u;
__declspec(naked) void __cdecl noiseNative006795f8() {
    __asm {
        //006795f8 83ec18
        sub esp, 018h
        //006795fb d944241c
        fld dword ptr [esp + 01ch]
        //006795ff d93c24
        fnstcw word ptr [esp]
        //00679602 0fb70424
        movzx eax, word ptr [esp]
        //00679606 25fff3ffff
        and eax, 0fffff3ffh
        //0067960b 0d00040000
        or eax, 0400h
        //00679610 89442408
        mov dword ptr [esp + 8], eax
        //00679614 d96c2408
        fldcw word ptr [esp + 8]
        //00679618 d9fc
        frndint
        //0067961a d92c24
        fldcw word ptr [esp]
        //0067961d d944241c
        fld dword ptr [esp + 01ch]
        //00679621 d8e1
        fsub st(0),st(1)
        //00679623 d9c0
        fld st(0)
        //00679625 d9ca
        fxch st(2)
        //00679627 db5c2410
        fistp dword ptr [esp + 010h]
        //0067962b 8b542410
        mov edx, dword ptr [esp + 010h]
        //0067962f 81e2ff010000
        and edx, 01ffh
        //00679635 d9c9
        fxch st(1)
        //00679637 d8c0
        fadd st(0),st(0)
        //00679639 8b0495e0639300
        push ecx
        mov ecx,dword ptr [noisePermutationBase]
        mov eax, dword ptr [edx*4 + ecx + 00h]
        pop ecx
        //00679640 8b0c95e4639300
        push eax
        mov eax,dword ptr [noisePermutationBase]
        mov ecx, dword ptr [edx*4 + eax + 04h]
        pop eax
        //00679647 d82d683e9000
        fsubr dword ptr [noiseData00903e68]
        //0067964d d8c9
        fmul st(0),st(1)
        //0067964f d8c9
        fmul st(0),st(1)
        //00679651 d904c5e0749300
        push edx
        mov edx,dword ptr [noiseGradientBase]
        fld dword ptr [eax*8 + edx + 00h]
        pop edx
        //00679658 d8ca
        fmul st(0),st(2)
        //0067965a d9056c3e9000
        fld dword ptr [noiseData00903e6c]
        //00679660 dec3
        faddp st(3),st(0)
        //00679662 d9ca
        fxch st(2)
        //00679664 d80ccde0749300
        push eax
        mov eax,dword ptr [noiseGradientBase]
        fmul dword ptr [ecx*8 + eax + 00h]
        pop eax
        //0067966b d8e2
        fsub st(0),st(2)
        //0067966d dec9
        fmulp st(1),st(0)
        //0067966f dec1
        faddp st(1),st(0)
        //00679671 83c418
        add esp, 018h
        //00679674 c20400
        ret 4
    }
}
