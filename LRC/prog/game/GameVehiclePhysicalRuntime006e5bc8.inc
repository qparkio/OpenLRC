//Complete original006e5bc8; recovery\native\output\garage_physical_material_read_prefixes\function_006e5bc8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006e5bc8:
    PUSH EDI
physicalRuntime_006e5bc9:
    PUSH ESI
physicalRuntime_006e5bca:
    PUSH EBP
physicalRuntime_006e5bcb:
    MOV ESI,ECX
physicalRuntime_006e5bcd:
    XOR EBP,EBP
physicalRuntime_006e5bcf:
    MOV ECX,dword ptr [ESI + 0x4]
physicalRuntime_006e5bd2:
    TEST ECX,ECX
physicalRuntime_006e5bd4:
    JLE physicalRuntime_006e5bf2
physicalRuntime_006e5bd6:
    MOV EDX,dword ptr [ESI + 0x8]
physicalRuntime_006e5bd9:
    LEA EAX,[EBP + EBP*0x4]
physicalRuntime_006e5bdd:
    ADD EAX,EAX
physicalRuntime_006e5bdf:
    ADD EAX,EAX
physicalRuntime_006e5be1:
    MOV EDI,dword ptr [EAX + EDX*0x1]
physicalRuntime_006e5be4:
    CMP EDI,dword ptr [ESP + 0x10]
physicalRuntime_006e5be8:
    JZ physicalRuntime_006e5bf7
physicalRuntime_006e5bea:
    ADD EAX,0x14
physicalRuntime_006e5bed:
    INC EBP
physicalRuntime_006e5bee:
    CMP EBP,ECX
physicalRuntime_006e5bf0:
    JL physicalRuntime_006e5be1
physicalRuntime_006e5bf2:
    MOV EBP,0xffffffff
physicalRuntime_006e5bf7:
    TEST EBP,EBP
physicalRuntime_006e5bf9:
    JL physicalRuntime_006e5c0c
physicalRuntime_006e5bfb:
    LEA EAX,[EBP + EBP*0x4]
physicalRuntime_006e5bff:
    MOV EDX,dword ptr [ESI + 0x8]
physicalRuntime_006e5c02:
    MOV EAX,dword ptr [EDX + EAX*0x4 + 0x8]
physicalRuntime_006e5c06:
    POP EBP
physicalRuntime_006e5c07:
    POP ESI
physicalRuntime_006e5c08:
    POP EDI
physicalRuntime_006e5c09:
    RET 0x8
physicalRuntime_006e5c0c:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_006e5c10:
    POP EBP
physicalRuntime_006e5c11:
    POP ESI
physicalRuntime_006e5c12:
    POP EDI
physicalRuntime_006e5c13:
    RET 0x8
