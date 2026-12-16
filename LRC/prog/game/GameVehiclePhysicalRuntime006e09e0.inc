//Complete original006e09e0; recovery\native\output\garage_physical_runtime_shadow_and_startup\function_006e09e0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006e09e0:
    PUSH EDI
physicalRuntime_006e09e1:
    PUSH ESI
physicalRuntime_006e09e2:
    MOV ESI,ECX
physicalRuntime_006e09e4:
    MOV EAX,dword ptr [ESI + 0x2c]
physicalRuntime_006e09e7:
    TEST EAX,EAX
physicalRuntime_006e09e9:
    JZ physicalRuntime_006e0a15
physicalRuntime_006e09eb:
    MOV EDI,dword ptr [ESI + 0x38]
physicalRuntime_006e09ee:
    CMP EDI,-0x1
physicalRuntime_006e09f1:
    JZ physicalRuntime_006e0a23
physicalRuntime_006e09f3:
    INC EDI
physicalRuntime_006e09f4:
    CMP EDI,EAX
physicalRuntime_006e09f6:
    JL physicalRuntime_006e09fe
physicalRuntime_006e09f8:
    TEST EDI,EDI
physicalRuntime_006e09fa:
    JZ physicalRuntime_006e0a27
physicalRuntime_006e09fc:
    XOR EDI,EDI
physicalRuntime_006e09fe:
    PUSH dword ptr [ESP + 0xc]
physicalRuntime_006e0a02:
    MOV ECX,ESI
physicalRuntime_006e0a04:
    PUSH EDI
physicalRuntime_006e0a05:
    CALL physicalRuntimeDependency006e053c
physicalRuntime_006e0a0a:
    MOV EDX,dword ptr [ESI + 0x30]
physicalRuntime_006e0a0d:
    MOV EAX,dword ptr [EDX + EDI*0x4]
physicalRuntime_006e0a10:
    POP ESI
physicalRuntime_006e0a11:
    POP EDI
physicalRuntime_006e0a12:
    RET 0x4
physicalRuntime_006e0a15:
    MOV dword ptr [ESI + 0x3c],0x0
physicalRuntime_006e0a1c:
    XOR EAX,EAX
physicalRuntime_006e0a1e:
    POP ESI
physicalRuntime_006e0a1f:
    POP EDI
physicalRuntime_006e0a20:
    RET 0x4
physicalRuntime_006e0a23:
    XOR EDI,EDI
physicalRuntime_006e0a25:
    JMP physicalRuntime_006e09f4
physicalRuntime_006e0a27:
    MOV dword ptr [ESI + 0x3c],0x0
physicalRuntime_006e0a2e:
    XOR EAX,EAX
physicalRuntime_006e0a30:
    POP ESI
physicalRuntime_006e0a31:
    POP EDI
physicalRuntime_006e0a32:
    RET 0x4
