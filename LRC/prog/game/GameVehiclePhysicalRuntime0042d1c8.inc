//Complete original0042d1c8; recovery\native\output\garage_physical_runtime_shadow_and_startup\function_0042d1c8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0042d1c8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042d1ce:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042d1d0:
    PUSH 0x1
physicalRuntime_0042d1d2:
    CALL dword ptr [EAX + 0x1dc]
physicalRuntime_0042d1d8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042d1de:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042d1e0:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00979a2c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0042d1e6:
    CALL dword ptr [EAX + 0x198]
physicalRuntime_0042d1ec:
    RET
