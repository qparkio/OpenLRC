//Complete original006e5c18; recovery\native\output\garage_physical_material_read_prefixes\function_006e5c18.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006e5c18:
    PUSH EDI
physicalRuntime_006e5c19:
    PUSH ESI
physicalRuntime_006e5c1a:
    PUSH EBP
physicalRuntime_006e5c1b:
    PUSH EBX
physicalRuntime_006e5c1c:
    MOV EBP,ECX
physicalRuntime_006e5c1e:
    MOV EDI,dword ptr [ESP + 0x14]
physicalRuntime_006e5c22:
    XOR EBX,EBX
physicalRuntime_006e5c24:
    MOV ECX,dword ptr [EBP + 0x4]
physicalRuntime_006e5c27:
    TEST ECX,ECX
physicalRuntime_006e5c29:
    JLE physicalRuntime_006e5c46
physicalRuntime_006e5c2b:
    MOV EDX,dword ptr [EBP + 0x8]
physicalRuntime_006e5c2e:
    LEA EAX,[EBX + EBX*0x4]
physicalRuntime_006e5c31:
    ADD EAX,EAX
physicalRuntime_006e5c33:
    ADD EAX,EAX
physicalRuntime_006e5c35:
    MOV ESI,dword ptr [EAX + EDX*0x1]
physicalRuntime_006e5c38:
    CMP ESI,dword ptr [ESP + 0x18]
physicalRuntime_006e5c3c:
    JZ physicalRuntime_006e5c4b
physicalRuntime_006e5c3e:
    ADD EAX,0x14
physicalRuntime_006e5c41:
    INC EBX
physicalRuntime_006e5c42:
    CMP EBX,ECX
physicalRuntime_006e5c44:
    JL physicalRuntime_006e5c35
physicalRuntime_006e5c46:
    MOV EBX,0xffffffff
physicalRuntime_006e5c4b:
    TEST EBX,EBX
physicalRuntime_006e5c4d:
    JL physicalRuntime_006e5c64
physicalRuntime_006e5c4f:
    LEA EAX,[EBX + EBX*0x4]
physicalRuntime_006e5c52:
    MOV EDX,dword ptr [EBP + 0x8]
physicalRuntime_006e5c55:
    MOV ECX,dword ptr [EDX + EAX*0x4 + 0x8]
physicalRuntime_006e5c59:
    MOV dword ptr [EDI],ECX
physicalRuntime_006e5c5b:
    MOV EAX,EDI
physicalRuntime_006e5c5d:
    POP EBX
physicalRuntime_006e5c5e:
    POP EBP
physicalRuntime_006e5c5f:
    POP ESI
physicalRuntime_006e5c60:
    POP EDI
physicalRuntime_006e5c61:
    RET 0xc
physicalRuntime_006e5c64:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_006e5c68:
    MOV EAX,EDI
physicalRuntime_006e5c6a:
    MOV dword ptr [EDI],EDX
physicalRuntime_006e5c6c:
    POP EBX
physicalRuntime_006e5c6d:
    POP EBP
physicalRuntime_006e5c6e:
    POP ESI
physicalRuntime_006e5c6f:
    POP EDI
physicalRuntime_006e5c70:
    RET 0xc
