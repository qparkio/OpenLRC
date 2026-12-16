//Exact native ownership action funclets; EBP is restored by MSVC FH3.
__declspec(naked) void __cdecl lrcFrameCaptureAction008d45a4() {
    __asm {
    lrcFrameCaptureLocal008d45a4:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d45ab:
        mov ECX, dword ptr [EBP - 034h]
    lrcFrameCaptureLocal008d45ae:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d45b3() {
    __asm {
    lrcFrameCaptureLocal008d45b3:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d45ba:
        cmp dword ptr [EBP - 02ch], 0
    lrcFrameCaptureLocal008d45be:
        JNE lrcFrameCaptureLocal008d45c1
    lrcFrameCaptureLocal008d45c0:
        ret 
    lrcFrameCaptureLocal008d45c1:
        mov ECX, dword ptr [EBP - 04ch]
    lrcFrameCaptureLocal008d45c4:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d45c9() {
    __asm {
    lrcFrameCaptureLocal008d45c9:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d45d0:
        cmp dword ptr [EBP - 09ch], 0
    lrcFrameCaptureLocal008d45d7:
        JNE lrcFrameCaptureLocal008d45da
    lrcFrameCaptureLocal008d45d9:
        ret 
    lrcFrameCaptureLocal008d45da:
        mov ECX, dword ptr [EBP - 0bch]
    lrcFrameCaptureLocal008d45e0:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d45e5() {
    __asm {
    lrcFrameCaptureLocal008d45e5:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d45ec:
        lea ECX, [EBP - 0dch]
    lrcFrameCaptureLocal008d45f2:
        JMP captureDestroyString
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d45f7() {
    __asm {
    lrcFrameCaptureLocal008d45f7:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d45fe:
        cmp dword ptr [EBP - 0a0h], 0
    lrcFrameCaptureLocal008d4605:
        JNE lrcFrameCaptureLocal008d4608
    lrcFrameCaptureLocal008d4607:
        ret 
    lrcFrameCaptureLocal008d4608:
        mov ECX, dword ptr [EBP - 0cch]
    lrcFrameCaptureLocal008d460e:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d4613() {
    __asm {
    lrcFrameCaptureLocal008d4613:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d461a:
        lea ECX, [EBP - 0ech]
    lrcFrameCaptureLocal008d4620:
        JMP captureDestroyString
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d4625() {
    __asm {
    lrcFrameCaptureLocal008d4625:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d462c:
        mov ECX, dword ptr [EBP - 0a4h]
    lrcFrameCaptureLocal008d4632:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d4637() {
    __asm {
    lrcFrameCaptureLocal008d4637:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d463e:
        mov ECX, dword ptr [EBP - 0ach]
    lrcFrameCaptureLocal008d4644:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d4649() {
    __asm {
    lrcFrameCaptureLocal008d4649:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d4650:
        lea ECX, [EBP - 05ch]
    lrcFrameCaptureLocal008d4653:
        JMP captureDestroyString
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d4658() {
    __asm {
    lrcFrameCaptureLocal008d4658:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d465f:
        cmp dword ptr [EBP - 03ch], 0
    lrcFrameCaptureLocal008d4663:
        JE lrcFrameCaptureLocal008d466e
    lrcFrameCaptureLocal008d4665:
        mov EAX, dword ptr [EBP - 030h]
    lrcFrameCaptureLocal008d4668:
        cmp EAX, 1
    lrcFrameCaptureLocal008d466b:
        JE lrcFrameCaptureLocal008d466f
    lrcFrameCaptureLocal008d466d:
        ret 
    lrcFrameCaptureLocal008d466e:
        ret 
    lrcFrameCaptureLocal008d466f:
        lea ECX, [EBP - 088h]
    lrcFrameCaptureLocal008d4675:
        JMP captureDestroyString
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d467a() {
    __asm {
    lrcFrameCaptureLocal008d467a:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d4681:
        cmp dword ptr [EBP - 060h], 0
    lrcFrameCaptureLocal008d4685:
        JNE lrcFrameCaptureLocal008d4688
    lrcFrameCaptureLocal008d4687:
        ret 
    lrcFrameCaptureLocal008d4688:
        mov ECX, dword ptr [EBP - 074h]
    lrcFrameCaptureLocal008d468b:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d4690() {
    __asm {
    lrcFrameCaptureLocal008d4690:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d4697:
        mov ECX, dword ptr [EBP - 064h]
    lrcFrameCaptureLocal008d469a:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d46ac() {
    __asm {
    lrcFrameCaptureLocal008d46ac:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d46b3:
        lea ECX, [EBP - 015ch]
    lrcFrameCaptureLocal008d46b9:
        JMP captureDestroyString
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d46be() {
    __asm {
    lrcFrameCaptureLocal008d46be:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d46c5:
        cmp dword ptr [EBP - 0198h], 0
    lrcFrameCaptureLocal008d46cc:
        JNE lrcFrameCaptureLocal008d46cf
    lrcFrameCaptureLocal008d46ce:
        ret 
    lrcFrameCaptureLocal008d46cf:
        mov ECX, dword ptr [EBP - 01b8h]
    lrcFrameCaptureLocal008d46d5:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d46da() {
    __asm {
    lrcFrameCaptureLocal008d46da:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d46e1:
        mov ECX, dword ptr [EBP - 0e8h]
    lrcFrameCaptureLocal008d46e7:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d46ec() {
    __asm {
    lrcFrameCaptureLocal008d46ec:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d46f3:
        lea ECX, [EBP - 0208h]
    lrcFrameCaptureLocal008d46f9:
        JMP DestroyPhysicalIni
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d46fe() {
    __asm {
    lrcFrameCaptureLocal008d46fe:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d4705:
        cmp dword ptr [EBP - 0e4h], 0
    lrcFrameCaptureLocal008d470c:
        JNE lrcFrameCaptureLocal008d470f
    lrcFrameCaptureLocal008d470e:
        ret 
    lrcFrameCaptureLocal008d470f:
        mov ECX, dword ptr [EBP - 0108h]
    lrcFrameCaptureLocal008d4715:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d471a() {
    __asm {
    lrcFrameCaptureLocal008d471a:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d4721:
        lea ECX, [EBP - 0b0h]
    lrcFrameCaptureLocal008d4727:
        JMP captureDestroyString
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d472c() {
    __asm {
    lrcFrameCaptureLocal008d472c:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d4733:
        mov ECX, dword ptr [EBP - 088h]
    lrcFrameCaptureLocal008d4739:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d473e() {
    __asm {
    lrcFrameCaptureLocal008d473e:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d4745:
        cmp dword ptr [EBP - 084h], 0
    lrcFrameCaptureLocal008d474c:
        JNE lrcFrameCaptureLocal008d474f
    lrcFrameCaptureLocal008d474e:
        ret 
    lrcFrameCaptureLocal008d474f:
        mov ECX, dword ptr [EBP - 0a0h]
    lrcFrameCaptureLocal008d4755:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d475a() {
    __asm {
    lrcFrameCaptureLocal008d475a:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d4761:
        lea ECX, [EBP - 014ch]
    lrcFrameCaptureLocal008d4767:
        JMP captureDestroyString
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d476c() {
    __asm {
    lrcFrameCaptureLocal008d476c:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d4773:
        cmp dword ptr [EBP - 019ch], 0
    lrcFrameCaptureLocal008d477a:
        JNE lrcFrameCaptureLocal008d477d
    lrcFrameCaptureLocal008d477c:
        ret 
    lrcFrameCaptureLocal008d477d:
        mov ECX, dword ptr [EBP - 01d0h]
    lrcFrameCaptureLocal008d4783:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d4788() {
    __asm {
    lrcFrameCaptureLocal008d4788:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d478f:
        lea ECX, [EBP - 01e0h]
    lrcFrameCaptureLocal008d4795:
        JMP captureDestroyString
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d479a() {
    __asm {
    lrcFrameCaptureLocal008d479a:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d47a1:
        mov ECX, dword ptr [EBP - 01a0h]
    lrcFrameCaptureLocal008d47a7:
        JMP captureDestroyTab
    }
}
__declspec(naked) void __cdecl lrcFrameCaptureAction008d47ac() {
    __asm {
    lrcFrameCaptureLocal008d47ac:
        mov dword ptr [EBP - 4], 0ffffffffh
    lrcFrameCaptureLocal008d47b3:
        mov ECX, dword ptr [EBP - 01a8h]
    lrcFrameCaptureLocal008d47b9:
        JMP captureDestroyTab
    }
}
