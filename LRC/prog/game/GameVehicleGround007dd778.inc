// Complete native007dd778 from output/garage_physical_owner_lifecycle.
// Local compiled source; no original executable addresses or callbacks.
    native_007dd778:
        PUSH EBX
    native_007dd779:
        SUB ESP,0x14
    native_007dd77c:
        MOV EDX,dword ptr [ESP + 0x20]
    native_007dd780:
        MOV EBX,dword ptr [ESP + 0x24]
    native_007dd784:
        FLD dword ptr [EDX]
    native_007dd786:
        FLD dword ptr [EDX + 0x4]
    native_007dd789:
        FLD ST(1)
    native_007dd78b:
        FMUL st(0), ST(0)
    native_007dd78d:
        FLD dword ptr [EDX + 0x8]
    native_007dd790:
        FLD ST(2)
    native_007dd792:
        FMUL st(0), ST(0)
    native_007dd794:
        FADDP ST(2), ST(0)
    native_007dd796:
        FLD ST(0)
    native_007dd798:
        FMUL st(0), ST(0)
    native_007dd79a:
        FADDP ST(2), ST(0)
    native_007dd79c:
        FXCH ST(1)
    native_007dd79e:
        FSQRT
    native_007dd7a0:
        FST dword ptr [ESP + 0x10]
    native_007dd7a4:
        FCOMP dword ptr [groundFloat00925dc4]
    native_007dd7aa:
        FNSTSW AX
    native_007dd7ac:
        SAHF
    native_007dd7ad:
        JZ native_007dd7fa
    native_007dd7af:
        FLD dword ptr [ESP + 0x10]
    native_007dd7b3:
        FDIV ST(3), ST(0)
    native_007dd7b5:
        FDIV ST(2), ST(0)
    native_007dd7b7:
        FXCH ST(3)
    native_007dd7b9:
        FSTP dword ptr [ESP + 0x4]
    native_007dd7bd:
        FDIV st(0), ST(2)
    native_007dd7bf:
        LEA EDX,[ESP + 0x4]
    native_007dd7c3:
        FXCH ST(1)
    native_007dd7c5:
        FSTP dword ptr [ESP + 0x8]
    native_007dd7c9:
        LEA EAX,[ESP]
    native_007dd7cc:
        FSTP dword ptr [ESP + 0xc]
    native_007dd7d0:
        FLD dword ptr [EBX]
    native_007dd7d2:
        FMULP ST(1), ST(0)
    native_007dd7d4:
        FSTP dword ptr [ESP]
    native_007dd7d7:
        PUSH dword ptr [ESP + 0x28]
    native_007dd7db:
        PUSH EAX
    native_007dd7dc:
        PUSH EDX
    native_007dd7dd:
        PUSH dword ptr [ESP + 0x28]
    native_007dd7e1:
        CALL groundMeshTrace
    native_007dd7e6:
        TEST EAX,EAX
    native_007dd7e8:
        JL native_007dd7f3
    native_007dd7ea:
        FLD dword ptr [ESP]
    native_007dd7ed:
        FDIV dword ptr [ESP + 0x10]
    native_007dd7f1:
        FSTP dword ptr [EBX]
    native_007dd7f3:
        ADD ESP,0x14
    native_007dd7f6:
        POP EBX
    native_007dd7f7:
        RET 0x10
    native_007dd7fa:
        FSTP ST(2)
    native_007dd7fc:
        FSTP ST(0)
    native_007dd7fe:
        FSTP ST(0)
    native_007dd800:
        MOV EAX,0xffffffff
    native_007dd805:
        ADD ESP,0x14
    native_007dd808:
        POP EBX
    native_007dd809:
        RET 0x10
