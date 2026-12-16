//Complete original006dfc08; recovery\native\output\garage_physical_runtime_remaining_owners\function_006dfc08.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006dfc08:
    PUSH EBP
physicalRuntime_006dfc09:
    MOV EBP,ESP
physicalRuntime_006dfc0b:
    PUSH -0x1
physicalRuntime_006dfc0d:
    PUSH offset lrcPhysicalRuntimeHandler006dfc08
physicalRuntime_006dfc12:
    MOV EAX,FS:[0x0]
physicalRuntime_006dfc18:
    PUSH EAX
physicalRuntime_006dfc19:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_006dfc20:
    SUB ESP,0x14
physicalRuntime_006dfc23:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_006dfc26:
    MOV dword ptr [EBP + -0x1c],EDI
physicalRuntime_006dfc29:
    MOV dword ptr [EBP + -0x18],ESI
physicalRuntime_006dfc2c:
    MOV dword ptr [EBP + -0x14],EBX
physicalRuntime_006dfc2f:
    MOV dword ptr [EBP + -0x20],ECX
physicalRuntime_006dfc32:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_006dfc39:
    MOV ECX,dword ptr [EBP + -0x20]
physicalRuntime_006dfc3c:
    CALL Native006dfc6c
physicalRuntime_006dfc41:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_006dfc48:
    MOV EAX,dword ptr [EBP + -0x20]
physicalRuntime_006dfc4b:
    MOV EDX,dword ptr [EAX + 0x8]
physicalRuntime_006dfc4e:
    TEST EDX,EDX
physicalRuntime_006dfc50:
    JZ physicalRuntime_006dfc5b
physicalRuntime_006dfc52:
    MOV ECX,dword ptr [EAX + 0xc]
physicalRuntime_006dfc55:
    MOV EAX,dword ptr [ECX]
physicalRuntime_006dfc57:
    PUSH EDX
physicalRuntime_006dfc58:
    CALL dword ptr [EAX + 0x24]
physicalRuntime_006dfc5b:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_006dfc5e:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_006dfc65:
    MOV ESP,EBP
physicalRuntime_006dfc67:
    POP EBP
physicalRuntime_006dfc68:
    RET
