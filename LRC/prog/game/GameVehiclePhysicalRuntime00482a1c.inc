//Complete original00482a1c; recovery\native\output\contact_dispatch_and_score_owner\function_00482a1c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00482a1c:
    PUSH ESI
physicalRuntime_00482a1d:
    PUSH EBP
physicalRuntime_00482a1e:
    PUSH EBX
physicalRuntime_00482a1f:
    MOV EBX,ECX
physicalRuntime_00482a21:
    MOV EBP,dword ptr [ESP + 0x10]
physicalRuntime_00482a25:
    MOV ECX,dword ptr [EBX + 0x4]
physicalRuntime_00482a28:
    MOV EAX,ECX
physicalRuntime_00482a2a:
    SUB EAX,EBP
physicalRuntime_00482a2c:
    DEC EAX
physicalRuntime_00482a2d:
    TEST EAX,EAX
physicalRuntime_00482a2f:
    JLE physicalRuntime_00482a5d
physicalRuntime_00482a31:
    LEA ESI,[EBP + EBP*0x1]
physicalRuntime_00482a35:
    ADD ESI,ESI
physicalRuntime_00482a37:
    MOV EAX,dword ptr [EBX + 0x8]
physicalRuntime_00482a3a:
    LEA EDX,[ESI + EAX*0x1]
physicalRuntime_00482a3d:
    LEA EAX,[ESI + EAX*0x1 + 0x4]
physicalRuntime_00482a41:
    NEG EBP
physicalRuntime_00482a43:
    ADD EBP,EBP
physicalRuntime_00482a45:
    ADD EBP,EBP
physicalRuntime_00482a47:
    ADD ECX,ECX
physicalRuntime_00482a49:
    ADD ECX,ECX
physicalRuntime_00482a4b:
    LEA EBP,[EBP + ECX*0x1 + -0x4]
physicalRuntime_00482a4f:
    PUSH EBP
physicalRuntime_00482a50:
    PUSH EAX
physicalRuntime_00482a51:
    PUSH EDX
physicalRuntime_00482a52:
    CALL physicalRuntimeDependency007bde60
physicalRuntime_00482a57:
    ADD ESP,0xc
physicalRuntime_00482a5a:
    MOV ECX,dword ptr [EBX + 0x4]
physicalRuntime_00482a5d:
    DEC ECX
physicalRuntime_00482a5e:
    MOV dword ptr [EBX + 0x4],ECX
physicalRuntime_00482a61:
    POP EBX
physicalRuntime_00482a62:
    POP EBP
physicalRuntime_00482a63:
    POP ESI
physicalRuntime_00482a64:
    RET 0x4
