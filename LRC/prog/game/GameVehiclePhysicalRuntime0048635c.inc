//Complete original0048635c; recovery\native\output\garage_physical_lifecycle_tables\function_0048635c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0048635c:
    PUSH EBX
physicalRuntime_0048635d:
    MOV EBX,ECX
physicalRuntime_0048635f:
    TEST dword ptr [EBX + 0x250],0x1000
physicalRuntime_00486369:
    JZ physicalRuntime_0048639e
physicalRuntime_0048636b:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0048636f:
    FCOMP qword ptr [physicalRuntimeConstant008fa9d8]
physicalRuntime_00486375:
    FNSTSW AX
physicalRuntime_00486377:
    SAHF
physicalRuntime_00486378:
    JBE physicalRuntime_00486381
physicalRuntime_0048637a:
    MOV EAX,dword ptr [EBX]
physicalRuntime_0048637c:
    MOV ECX,EBX
physicalRuntime_0048637e:
    CALL dword ptr [EAX + 0x7c]
physicalRuntime_00486381:
    FLD dword ptr [EBX + 0x110]
physicalRuntime_00486387:
    FCOM dword ptr [physicalRuntimeConstant008fab2c]
physicalRuntime_0048638d:
    FNSTSW AX
physicalRuntime_0048638f:
    SAHF
physicalRuntime_00486390:
    JBE physicalRuntime_004863a4
physicalRuntime_00486392:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_00486396:
    FSUBP ST(1), ST(0)
physicalRuntime_00486398:
    FSTP dword ptr [EBX + 0x110]
physicalRuntime_0048639e:
    XOR EAX,EAX
physicalRuntime_004863a0:
    POP EBX
physicalRuntime_004863a1:
    RET 0x4
physicalRuntime_004863a4:
    FSTP ST(0)
physicalRuntime_004863a6:
    JMP physicalRuntime_0048639e
