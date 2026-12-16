//Complete original0048511c; recovery\native\output\garage_physical_lifecycle_tables\function_0048511c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0048511c:
    PUSH EBP
physicalRuntime_0048511d:
    MOV EBP,ECX
physicalRuntime_0048511f:
    MOV EAX,dword ptr [EBP]
physicalRuntime_00485122:
    MOV ECX,EBP
physicalRuntime_00485124:
    CALL dword ptr [EAX + 0x80]
physicalRuntime_0048512a:
    MOVZX EAX,AL
physicalRuntime_0048512d:
    TEST EAX,EAX
physicalRuntime_0048512f:
    JZ physicalRuntime_0048514b
physicalRuntime_00485131:
    MOV ECX,dword ptr [EBP + 0x230]
physicalRuntime_00485137:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00485139:
    CALL dword ptr [EAX + 0x38]
physicalRuntime_0048513c:
    MOV ECX,dword ptr [EBP + 0x230]
physicalRuntime_00485142:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00485144:
    PUSH dword ptr [ESP + 0x8]
physicalRuntime_00485148:
    CALL dword ptr [EAX + 0x3c]
physicalRuntime_0048514b:
    POP EBP
physicalRuntime_0048514c:
    RET 0x4
