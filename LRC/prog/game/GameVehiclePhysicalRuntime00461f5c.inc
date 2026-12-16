//Complete original00461f5c; recovery\native\output\garage_physical_runtime_remaining_owners\function_00461f5c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00461f5c:
    SUB ESP,0x8
physicalRuntime_00461f5f:
    MOV dword ptr [ESP],EDX
physicalRuntime_00461f62:
    MOVZX EAX,byte ptr [ECX + 0xa]
physicalRuntime_00461f66:
    MOV byte ptr [ESP + 0x4],AL
physicalRuntime_00461f6a:
    MOVZX EAX,byte ptr [ECX + 0xd]
physicalRuntime_00461f6e:
    MOV byte ptr [ESP + 0x5],AL
physicalRuntime_00461f72:
    MOVZX EAX,byte ptr [ECX + 0xc]
physicalRuntime_00461f76:
    MOV byte ptr [ESP + 0x6],AL
physicalRuntime_00461f7a:
    MOVZX EAX,byte ptr [ECX + 0xb]
physicalRuntime_00461f7e:
    MOV ECX,0x72616c66
physicalRuntime_00461f83:
    MOV byte ptr [ESP + 0x7],AL
physicalRuntime_00461f87:
    PUSH 0x8
physicalRuntime_00461f89:
    LEA EDX,[ESP + 0x4]
physicalRuntime_00461f8d:
    CALL physicalRuntimeDependency0050c9f4
physicalRuntime_00461f92:
    ADD ESP,0x8
physicalRuntime_00461f95:
    RET
