//Complete original004863a8; recovery\native\output\garage_physical_lifecycle_tables\function_004863a8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004863a8:
    PUSH ESI
physicalRuntime_004863a9:
    PUSH EBP
physicalRuntime_004863aa:
    MOV EBP,dword ptr [ESP + 0x10]
physicalRuntime_004863ae:
    TEST dword ptr [ECX + 0x250],0x1000
physicalRuntime_004863b8:
    JZ physicalRuntime_004863fa
physicalRuntime_004863ba:
    TEST EBP,EBP
physicalRuntime_004863bc:
    JL physicalRuntime_0048642e
physicalRuntime_004863be:
    CMP EBP,dword ptr [ECX + 0x1f0]
physicalRuntime_004863c4:
    JGE physicalRuntime_00486416
physicalRuntime_004863c6:
    MOV EAX,dword ptr [ECX + 0x22c]
physicalRuntime_004863cc:
    CMP EBP,EAX
physicalRuntime_004863ce:
    JZ physicalRuntime_0048641c
physicalRuntime_004863d0:
    MOV EDX,dword ptr [ECX + 0x1f4]
physicalRuntime_004863d6:
    LEA ESI,[EBP + EBP*0x1]
physicalRuntime_004863da:
    ADD ESI,ESI
physicalRuntime_004863dc:
    SUB ESI,EBP
physicalRuntime_004863de:
    LEA EAX,[EBP + ESI*0x4]
physicalRuntime_004863e2:
    LEA ESI,[EBP + EAX*0x4]
physicalRuntime_004863e6:
    FLD dword ptr [EDX + ESI*0x8 + 0x19c]
physicalRuntime_004863ed:
    FCOM dword ptr [physicalRuntimeConstant008fab30]
physicalRuntime_004863f3:
    FNSTSW AX
physicalRuntime_004863f5:
    SAHF
physicalRuntime_004863f6:
    JA physicalRuntime_00486401
physicalRuntime_004863f8:
    FSTP ST(0)
physicalRuntime_004863fa:
    XOR EAX,EAX
physicalRuntime_004863fc:
    POP EBP
physicalRuntime_004863fd:
    POP ESI
physicalRuntime_004863fe:
    RET 0x8
physicalRuntime_00486401:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_00486405:
    FSUBP ST(1), ST(0)
physicalRuntime_00486407:
    FSTP dword ptr [EDX + ESI*0x8 + 0x19c]
physicalRuntime_0048640e:
    MOV EAX,dword ptr [ECX + 0x22c]
physicalRuntime_00486414:
    JMP physicalRuntime_0048641c
physicalRuntime_00486416:
    MOV EAX,dword ptr [ECX + 0x22c]
physicalRuntime_0048641c:
    CMP EBP,EAX
physicalRuntime_0048641e:
    JNZ physicalRuntime_004863fa
physicalRuntime_00486420:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00486422:
    PUSH dword ptr [ESP + 0xc]
physicalRuntime_00486426:
    CALL dword ptr [EAX + 0x68]
physicalRuntime_00486429:
    POP EBP
physicalRuntime_0048642a:
    POP ESI
physicalRuntime_0048642b:
    RET 0x8
physicalRuntime_0048642e:
    MOV EAX,dword ptr [ECX + 0x22c]
physicalRuntime_00486434:
    JMP physicalRuntime_0048641c
