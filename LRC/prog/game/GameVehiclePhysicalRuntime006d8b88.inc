//Complete original006d8b88; recovery\native\output\garage_physical_runtime_dependencies\function_006d8b88.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006d8b88:
    PUSH ESI
physicalRuntime_006d8b89:
    MOV ESI,ECX
physicalRuntime_006d8b8b:
    MOV ECX,dword ptr [ESI + 0x7c]
physicalRuntime_006d8b8e:
    TEST ECX,ECX
physicalRuntime_006d8b90:
    JZ physicalRuntime_006d8b9a
physicalRuntime_006d8b92:
    JZ physicalRuntime_006d8b9a
physicalRuntime_006d8b94:
    MOV EAX,dword ptr [ECX]
physicalRuntime_006d8b96:
    PUSH 0x1
physicalRuntime_006d8b98:
    CALL dword ptr [EAX]
physicalRuntime_006d8b9a:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_006d8b9e:
    MOV dword ptr [ESI + 0x7c],EAX
physicalRuntime_006d8ba1:
    POP ESI
physicalRuntime_006d8ba2:
    RET 0x4
