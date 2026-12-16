//Complete original004a244c; recovery\native\output\garage_physical_lifecycle_tables\function_004a244c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a244c:
    PUSH EBX
physicalRuntime_004a244d:
    PUSH ESI
physicalRuntime_004a244e:
    MOV EDX,0x1
physicalRuntime_004a2453:
    FLD dword ptr [physicalRuntimeConstant008fafc4]
physicalRuntime_004a2459:
    MOV EAX,dword ptr [ECX + 0x4b8]
physicalRuntime_004a245f:
    CMP EAX,0x1
physicalRuntime_004a2462:
    FLD dword ptr [ECX + 0x510]
physicalRuntime_004a2468:
    FMUL st(0), ST(1)
physicalRuntime_004a246a:
    FSTP dword ptr [ECX + 0x510]
physicalRuntime_004a2470:
    FLD dword ptr [ECX + 0x514]
physicalRuntime_004a2476:
    FMUL st(0), ST(1)
physicalRuntime_004a2478:
    FSTP dword ptr [ECX + 0x514]
physicalRuntime_004a247e:
    FLD dword ptr [ECX + 0x53c]
physicalRuntime_004a2484:
    FMUL st(0), ST(1)
physicalRuntime_004a2486:
    FSTP dword ptr [ECX + 0x53c]
physicalRuntime_004a248c:
    FLD dword ptr [ECX + 0x538]
physicalRuntime_004a2492:
    FMULP ST(1), ST(0)
physicalRuntime_004a2494:
    FSTP dword ptr [ECX + 0x538]
physicalRuntime_004a249a:
    JLE physicalRuntime_004a24d5
physicalRuntime_004a249c:
    LEA EBX,[EDX + EDX*0x4]
physicalRuntime_004a249f:
    ADD EBX,EBX
physicalRuntime_004a24a1:
    ADD EBX,EBX
physicalRuntime_004a24a3:
    LEA EAX,[EBX + EBX*0x1]
physicalRuntime_004a24a6:
    ADD EAX,EAX
physicalRuntime_004a24a8:
    ADD EAX,EAX
physicalRuntime_004a24aa:
    ADD EAX,EAX
physicalRuntime_004a24ac:
    SUB EAX,EBX
physicalRuntime_004a24ae:
    MOV dword ptr [ESP],ESI
physicalRuntime_004a24b1:
    MOV ESI,dword ptr [ECX + 0x4bc]
physicalRuntime_004a24b7:
    MOV EBX,dword ptr [ESI + 0xc0]
physicalRuntime_004a24bd:
    INC EDX
physicalRuntime_004a24be:
    MOV dword ptr [EAX + ESI*0x1 + 0xc0],EBX
physicalRuntime_004a24c5:
    ADD EAX,0x12c
physicalRuntime_004a24ca:
    CMP EDX,dword ptr [ECX + 0x4b8]
physicalRuntime_004a24d0:
    JL physicalRuntime_004a24b1
physicalRuntime_004a24d2:
    MOV ESI,dword ptr [ESP]
physicalRuntime_004a24d5:
    CALL physicalRuntimeDependency004a9a70
physicalRuntime_004a24da:
    POP ECX
physicalRuntime_004a24db:
    POP EBX
physicalRuntime_004a24dc:
    RET
