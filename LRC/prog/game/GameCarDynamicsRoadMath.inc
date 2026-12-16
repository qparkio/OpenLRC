alignas(8) static const unsigned char dynamicsConstant_8fb96c[] = {0x00, 0x00, 0x00, 0x00};
alignas(8) static const unsigned char dynamicsConstant_8fb974[] = {0x00, 0x00, 0x00, 0x00};
alignas(8) static const unsigned char dynamicsConstant_8fb958[] = {0x00, 0x00, 0x00, 0x60, 0xfb, 0x21, 0xf9, 0x3f};
alignas(8) static const unsigned char dynamicsConstant_8fb97c[] = {0x00, 0x00, 0x80, 0x3f};
alignas(8) static const unsigned char dynamicsConstant_8fb978[] = {0x00, 0x00, 0x80, 0xbf};
alignas(8) static const unsigned char dynamicsConstant_8fb984[] = {0x56, 0x55, 0x85, 0x41};
alignas(8) static const unsigned char dynamicsConstant_8fb988[] = {0xdb, 0x0f, 0xc9, 0x3f};
alignas(8) static const unsigned char dynamicsConstant_8fb98c[] = {0x00, 0x00, 0x00, 0x00};
alignas(8) static const unsigned char dynamicsConstant_8fb990[] = {0x35, 0xfa, 0x8e, 0x3c};
alignas(8) static const unsigned char dynamicsConstant_8fb99c[] = {0x00, 0x00, 0x20, 0xc1};
alignas(8) static const unsigned char dynamicsConstant_8fb9ac[] = {0xe4, 0x38, 0xde, 0x41};
alignas(8) static const unsigned char dynamicsConstant_8fb9a8[] = {0x0a, 0xd7, 0x23, 0x3c};
alignas(8) static const unsigned char dynamicsConstant_8fb9b0[] = {0x00, 0x00, 0x20, 0xc1};
alignas(8) static const unsigned char dynamicsConstant_8fb9b4[] = {0x00, 0x00, 0x00, 0x00};
alignas(8) static const unsigned char dynamicsConstant_8fb9c8[] = {0x00, 0x00, 0x00, 0x00};
alignas(8) static const unsigned char dynamicsConstant_8fb9b8[] = {0x00, 0x00, 0x00, 0x00};
__declspec(naked) void prepareDynamicsRoadMath() {
    __asm {
        fld dword ptr [dynamicsConstant_8fb9b8]
        //004ce5dd
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 07ch]
        pop eax
        //004ce5e3
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fsub dword ptr [eax + 070h]
        pop eax
        //004ce5e9
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 080h]
        pop eax
        //004ce5ef
        fld st(1)
        //004ce5f1
        fmul st(0), st(0)
        //004ce5f3
        fxch st(1)
        //004ce5f5
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fsub dword ptr [eax + 074h]
        pop eax
        //004ce5fb
        fld st(0)
        //004ce5fd
        fmul st(0), st(0)
        //004ce5ff
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fld dword ptr [eax + 084h]
        pop eax
        //004ce605
        fxch st(1)
        //004ce607
        faddp st(3), st(0)
        //004ce609
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fsub dword ptr [eax + 078h]
        pop eax
        //004ce60f
        fld st(0)
        //004ce611
        fmul st(0), st(0)
        //004ce613
        faddp st(3), st(0)
        //004ce615
        fxch st(2)
        //004ce617
        fsqrt
        //004ce619
        fcom st(4)
        //004ce61b
        fnstsw ax
        //004ce61d
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fst dword ptr [eax + 048h]
        pop eax
        //004ce623
        sahf
        //004ce624
        je dynamics_4ce6ba
        //004ce62a
        fdiv st(3), st(0)
        //004ce62c
        fdiv st(1), st(0)
        //004ce62e
        fdivp st(2), st(0)
        //004ce630
        fxch st(2)
        //004ce632
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fst dword ptr [eax + 034h]
        pop eax
        //004ce638
        fxch st(2)
        //004ce63a
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fstp dword ptr [eax + 038h]
        pop eax
        //004ce640
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fst dword ptr [eax + 03ch]
        pop eax
        dynamics_4ce646:
        //004ce646
        fld st(1)
        //004ce648
        fmul st(0), st(0)
        //004ce64a
        fld st(1)
        //004ce64c
        fmul st(0), st(0)
        //004ce64e
        faddp st(1), st(0)
        //004ce650
        fsqrt
        //004ce652
        fcom st(3)
        //004ce654
        fnstsw ax
        //004ce656
        sahf
        //004ce657
        je dynamics_4ce6a6
        //004ce659
        fdiv st(2), st(0)
        //004ce65b
        fdivp st(1), st(0)
        //004ce65d
        fxch st(1)
        //004ce65f
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fstp dword ptr [eax + 040h]
        pop eax
        //004ce665
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fstp dword ptr [eax + 044h]
        pop eax
        dynamics_4ce66b:
        //004ce66b
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fstp dword ptr [eax + 08h]
        pop eax
        ret
        dynamics_4ce6a6:
        //004ce6a6
        fstp st(1)
        //004ce6a8
        fstp st(1)
        //004ce6aa
        fstp st(0)
        //004ce6ac
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fst dword ptr [eax + 044h]
        pop eax
        //004ce6b2
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fst dword ptr [eax + 040h]
        pop eax
        //004ce6b8
        jmp dynamics_4ce66b
        dynamics_4ce6ba:
        //004ce6ba
        fstp st(2)
        //004ce6bc
        fstp st(2)
        //004ce6be
        fstp st(1)
        //004ce6c0
        fstp st(0)
        //004ce6c2
        fld st(0)
        //004ce6c4
        fld st(1)
        //004ce6c6
        fxch st(2)
        //004ce6c8
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fst dword ptr [eax + 03ch]
        pop eax
        //004ce6ce
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fst dword ptr [eax + 038h]
        pop eax
        //004ce6d4
        push eax
        mov eax, dword ptr [dynamicsStorage]
        fst dword ptr [eax + 034h]
        pop eax
        //004ce6da
        fxch st(2)
        //004ce6dc
        fxch st(1)
        //004ce6de
        jmp dynamics_4ce646
    }
}
