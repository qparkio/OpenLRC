//Complete original006e5b78; recovery\native\output\garage_physical_material_read_prefixes\function_006e5b78.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006e5b78:
    PUSH EDI
physicalRuntime_006e5b79:
    PUSH ESI
physicalRuntime_006e5b7a:
    PUSH EBP
physicalRuntime_006e5b7b:
    MOV ESI,ECX
physicalRuntime_006e5b7d:
    XOR EBP,EBP
physicalRuntime_006e5b7f:
    MOV ECX,dword ptr [ESI + 0x4]
physicalRuntime_006e5b82:
    TEST ECX,ECX
physicalRuntime_006e5b84:
    JLE physicalRuntime_006e5ba2
physicalRuntime_006e5b86:
    MOV EDX,dword ptr [ESI + 0x8]
physicalRuntime_006e5b89:
    LEA EAX,[EBP + EBP*0x4]
physicalRuntime_006e5b8d:
    ADD EAX,EAX
physicalRuntime_006e5b8f:
    ADD EAX,EAX
physicalRuntime_006e5b91:
    MOV EDI,dword ptr [EAX + EDX*0x1]
physicalRuntime_006e5b94:
    CMP EDI,dword ptr [ESP + 0x10]
physicalRuntime_006e5b98:
    JZ physicalRuntime_006e5ba7
physicalRuntime_006e5b9a:
    ADD EAX,0x14
physicalRuntime_006e5b9d:
    INC EBP
physicalRuntime_006e5b9e:
    CMP EBP,ECX
physicalRuntime_006e5ba0:
    JL physicalRuntime_006e5b91
physicalRuntime_006e5ba2:
    MOV EBP,0xffffffff
physicalRuntime_006e5ba7:
    TEST EBP,EBP
physicalRuntime_006e5ba9:
    JL physicalRuntime_006e5bbc
physicalRuntime_006e5bab:
    LEA EDX,[EBP + EBP*0x4]
physicalRuntime_006e5baf:
    MOV EAX,dword ptr [ESI + 0x8]
physicalRuntime_006e5bb2:
    FLD dword ptr [EAX + EDX*0x4 + 0x8]
physicalRuntime_006e5bb6:
    POP EBP
physicalRuntime_006e5bb7:
    POP ESI
physicalRuntime_006e5bb8:
    POP EDI
physicalRuntime_006e5bb9:
    RET 0x8
physicalRuntime_006e5bbc:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_006e5bc0:
    POP EBP
physicalRuntime_006e5bc1:
    POP ESI
physicalRuntime_006e5bc2:
    POP EDI
physicalRuntime_006e5bc3:
    RET 0x8
