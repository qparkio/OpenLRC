//Complete original007a25e0; source-only native general memory writer.
generalSave_007a25e0:
    PUSH EDI
generalSave_007a25e1:
    PUSH ESI
generalSave_007a25e2:
    PUSH EBP
generalSave_007a25e3:
    MOV EBP,ECX
generalSave_007a25e5:
    MOV EAX,dword ptr [ESP + 0x10]
generalSave_007a25e9:
    MOV ECX,dword ptr [EBP + 0x20]
generalSave_007a25ec:
    LEA EAX,[EAX + ECX*0x1 - 0x1]
generalSave_007a25f0:
    CDQ
generalSave_007a25f1:
    IDIV ECX
generalSave_007a25f3:
    MOV ESI,EAX
generalSave_007a25f5:
    IMUL ESI,ECX
generalSave_007a25f8:
    TEST ESI,ESI
generalSave_007a25fa:
    JNZ generalSave_007a2620
generalSave_007a25fc:
    MOV ECX,dword ptr [EBP + 0x14]
generalSave_007a25ff:
    TEST ECX,ECX
generalSave_007a2601:
    JZ generalSave_007a260f
generalSave_007a2603:
    CALL generalSaveReleaseMemory
generalSave_007a2608:
    MOV dword ptr [EBP + 0x14],0x0
generalSave_007a260f:
    XOR EAX,EAX
generalSave_007a2611:
    MOV dword ptr [EBP + 0x24],EAX
generalSave_007a2614:
    MOV dword ptr [EBP + 0x18],EAX
generalSave_007a2617:
    MOV dword ptr [EBP + 0x1c],EAX
generalSave_007a261a:
    POP EBP
generalSave_007a261b:
    POP ESI
generalSave_007a261c:
    POP EDI
generalSave_007a261d:
    RET 0x4
generalSave_007a2620:
    MOV ECX,dword ptr [EBP + 0x28]
generalSave_007a2623:
    MOV EDX,dword ptr [ECX]
generalSave_007a2625:
    PUSH ESI
generalSave_007a2626:
    CALL dword ptr [EDX + 0x10]
generalSave_007a2629:
    MOV EDI,EAX
generalSave_007a262b:
    MOV EAX,dword ptr [EBP + 0x14]
generalSave_007a262e:
    TEST EAX,EAX
generalSave_007a2630:
    JZ generalSave_007a2665
generalSave_007a2632:
    MOV EDX,dword ptr [EBP + 0x18]
generalSave_007a2635:
    CMP EDX,ESI
generalSave_007a2637:
    JGE generalSave_007a2646
generalSave_007a2639:
    PUSH EDX
generalSave_007a263a:
    PUSH EAX
generalSave_007a263b:
    PUSH EDI
generalSave_007a263c:
    CALL generalSaveCopyBytes
generalSave_007a2641:
    ADD ESP,0xc
generalSave_007a2644:
    JMP generalSave_007a265d
generalSave_007a2646:
    PUSH ESI
generalSave_007a2647:
    PUSH EAX
generalSave_007a2648:
    PUSH EDI
generalSave_007a2649:
    CALL generalSaveCopyBytes
generalSave_007a264e:
    ADD ESP,0xc
generalSave_007a2651:
    MOV EDX,dword ptr [EBP + 0x24]
generalSave_007a2654:
    CMP ESI,EDX
generalSave_007a2656:
    JGE generalSave_007a265a
generalSave_007a2658:
    MOV EDX,ESI
generalSave_007a265a:
    MOV dword ptr [EBP + 0x24],EDX
generalSave_007a265d:
    MOV ECX,dword ptr [EBP + 0x14]
generalSave_007a2660:
    CALL generalSaveReleaseMemory
generalSave_007a2665:
    MOV dword ptr [EBP + 0x14],EDI
generalSave_007a2668:
    MOV dword ptr [EBP + 0x1c],ESI
generalSave_007a266b:
    POP EBP
generalSave_007a266c:
    POP ESI
generalSave_007a266d:
    POP EDI
generalSave_007a266e:
    RET 0x4
