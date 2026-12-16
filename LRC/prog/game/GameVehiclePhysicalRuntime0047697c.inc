//Complete original0047697c; recovery\native\output\garage_physical_runtime_tails\function_0047697c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0047697c:
    PUSH EBP
physicalRuntime_0047697d:
    MOV EBP,ESP
physicalRuntime_0047697f:
    AND ESP,0xfffffff8
physicalRuntime_00476982:
    SUB ESP,0x8
physicalRuntime_00476985:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009317ec]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
physicalRuntime_0047698c:
    TEST EAX,EAX
physicalRuntime_0047698e:
    JZ physicalRuntime_00476994
physicalRuntime_00476990:
    MOV ESP,EBP
physicalRuntime_00476992:
    POP EBP
physicalRuntime_00476993:
    RET
physicalRuntime_00476994:
    CALL physicalRuntimeDependency0064d138
physicalRuntime_00476999:
    XOR EDX,EDX
physicalRuntime_0047699b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931294]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004769a0:
    TEST EAX,EAX
physicalRuntime_004769a2:
    JLE physicalRuntime_004769fb
physicalRuntime_004769a4:
    MOV dword ptr [ESP + 0x4],ESI
physicalRuntime_004769a8:
    MOV ESI,EDX
physicalRuntime_004769aa:
    MOV dword ptr [ESP],EDI
physicalRuntime_004769ad:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931298]
    MOV EDI,dword ptr [EDX]
    POP EDX
physicalRuntime_004769b3:
    MOV ECX,dword ptr [EDI + ESI*0x8]
physicalRuntime_004769b6:
    TEST ECX,ECX
physicalRuntime_004769b8:
    JZ physicalRuntime_004769ef
physicalRuntime_004769ba:
    FLD dword ptr [EDI + ESI*0x8 + 0x4]
physicalRuntime_004769be:
    MOV EDI,dword ptr [EDI + ESI*0x8 + 0x4]
physicalRuntime_004769c2:
    FCOM qword ptr [physicalRuntimeConstant008fa9b8]
physicalRuntime_004769c8:
    FNSTSW AX
physicalRuntime_004769ca:
    SAHF
physicalRuntime_004769cb:
    JZ physicalRuntime_004769e1
physicalRuntime_004769cd:
    FSTP ST(0)
physicalRuntime_004769cf:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004769d1:
    PUSH EDI
physicalRuntime_004769d2:
    CALL dword ptr [EAX + 0x5c]
physicalRuntime_004769d5:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931298]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004769da:
    MOV ECX,dword ptr [EAX + ESI*0x8]
physicalRuntime_004769dd:
    FLD dword ptr [EAX + ESI*0x8 + 0x4]
physicalRuntime_004769e1:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004769e3:
    PUSH EDI
physicalRuntime_004769e4:
    FSTP dword ptr [ESP]
physicalRuntime_004769e7:
    CALL dword ptr [EAX + 0x60]
physicalRuntime_004769ea:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931294]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004769ef:
    INC ESI
physicalRuntime_004769f0:
    CMP ESI,EAX
physicalRuntime_004769f2:
    JL physicalRuntime_004769ad
physicalRuntime_004769f4:
    MOV ESI,dword ptr [ESP + 0x4]
physicalRuntime_004769f8:
    MOV EDI,dword ptr [ESP]
physicalRuntime_004769fb:
    CALL physicalRuntimeDependency0064d7ec
physicalRuntime_00476a00:
    MOV ESP,EBP
physicalRuntime_00476a02:
    POP EBP
physicalRuntime_00476a03:
    RET
