//Complete original0046f5f8; recovery\native\output\garage_physical_runtime_tails\function_0046f5f8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046f5f8:
    PUSH EDI
physicalRuntime_0046f5f9:
    PUSH ESI
physicalRuntime_0046f5fa:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_0046f5fe:
    MOV ESI,dword ptr [EAX + 0x88]
physicalRuntime_0046f604:
    MOV EDI,dword ptr [ECX + 0x8]
physicalRuntime_0046f607:
    TEST EDI,EDI
physicalRuntime_0046f609:
    JZ physicalRuntime_0046f645
physicalRuntime_0046f60b:
    CMP dword ptr [ECX + 0x4],0x0
physicalRuntime_0046f60f:
    JLE physicalRuntime_0046f645
physicalRuntime_0046f611:
    MOV DL,byte ptr [EDI]
physicalRuntime_0046f613:
    CMP DL,byte ptr [ESI]
physicalRuntime_0046f615:
    JNZ physicalRuntime_0046f631
physicalRuntime_0046f617:
    OR DL,DL
physicalRuntime_0046f619:
    JZ physicalRuntime_0046f62d
physicalRuntime_0046f61b:
    MOV DL,byte ptr [EDI + 0x1]
physicalRuntime_0046f61e:
    CMP DL,byte ptr [ESI + 0x1]
physicalRuntime_0046f621:
    JNZ physicalRuntime_0046f631
physicalRuntime_0046f623:
    ADD EDI,0x2
physicalRuntime_0046f626:
    ADD ESI,0x2
physicalRuntime_0046f629:
    OR DL,DL
physicalRuntime_0046f62b:
    JNZ physicalRuntime_0046f611
physicalRuntime_0046f62d:
    XOR EAX,EAX
physicalRuntime_0046f62f:
    JMP physicalRuntime_0046f636
physicalRuntime_0046f631:
    SBB EAX,EAX
physicalRuntime_0046f633:
    OR EAX,0x1
physicalRuntime_0046f636:
    TEST EAX,EAX
physicalRuntime_0046f638:
    MOV EAX,0x0
physicalRuntime_0046f63d:
    SETZ AL
physicalRuntime_0046f640:
    POP ESI
physicalRuntime_0046f641:
    POP EDI
physicalRuntime_0046f642:
    RET 0x4
physicalRuntime_0046f645:
    MOV EDI,offset physicalRuntimeText009bc520
physicalRuntime_0046f64a:
    JMP physicalRuntime_0046f611
