//Complete original006dfc6c; recovery\native\output\garage_physical_runtime_ini_and_small_helpers\function_006dfc6c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006dfc6c:
    PUSH EBX
physicalRuntime_006dfc6d:
    PUSH ESI
physicalRuntime_006dfc6e:
    MOV EBX,ECX
physicalRuntime_006dfc70:
    XOR ECX,ECX
physicalRuntime_006dfc72:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_006dfc75:
    TEST EDX,EDX
physicalRuntime_006dfc77:
    JLE physicalRuntime_006dfcbc
physicalRuntime_006dfc79:
    MOV EAX,dword ptr [EBX + 0x8]
physicalRuntime_006dfc7c:
    MOV dword ptr [ESP],ESI
physicalRuntime_006dfc7f:
    MOV ESI,ECX
physicalRuntime_006dfc81:
    MOV ECX,dword ptr [EAX + ESI*0x4]
physicalRuntime_006dfc84:
    TEST ECX,ECX
physicalRuntime_006dfc86:
    JZ physicalRuntime_006dfc93
physicalRuntime_006dfc88:
    CALL Native006dfd78
physicalRuntime_006dfc8d:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_006dfc90:
    MOV EAX,dword ptr [EBX + 0x8]
physicalRuntime_006dfc93:
    INC ESI
physicalRuntime_006dfc94:
    CMP ESI,EDX
physicalRuntime_006dfc96:
    JL physicalRuntime_006dfc81
physicalRuntime_006dfc98:
    MOV ESI,dword ptr [ESP]
physicalRuntime_006dfc9b:
    TEST EAX,EAX
physicalRuntime_006dfc9d:
    JZ physicalRuntime_006dfca8
physicalRuntime_006dfc9f:
    MOV ECX,dword ptr [EBX + 0xc]
physicalRuntime_006dfca2:
    MOV EDX,dword ptr [ECX]
physicalRuntime_006dfca4:
    PUSH EAX
physicalRuntime_006dfca5:
    CALL dword ptr [EDX + 0x24]
physicalRuntime_006dfca8:
    XOR EAX,EAX
physicalRuntime_006dfcaa:
    MOV dword ptr [EBX + 0x8],EAX
physicalRuntime_006dfcad:
    MOV dword ptr [EBX + 0x4],EAX
physicalRuntime_006dfcb0:
    MOV dword ptr [EBX],EAX
physicalRuntime_006dfcb2:
    MOV dword ptr [EBX + 0x10],0xffffffff
physicalRuntime_006dfcb9:
    POP ECX
physicalRuntime_006dfcba:
    POP EBX
physicalRuntime_006dfcbb:
    RET
physicalRuntime_006dfcbc:
    MOV EAX,dword ptr [EBX + 0x8]
physicalRuntime_006dfcbf:
    JMP physicalRuntime_006dfc9b
