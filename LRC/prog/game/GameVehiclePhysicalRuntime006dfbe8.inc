//Complete original006dfbe8; recovery\native\output\garage_physical_runtime_shadow_and_startup\function_006dfbe8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006dfbe8:
    PUSH EBX
physicalRuntime_006dfbe9:
    MOV EBX,ECX
physicalRuntime_006dfbeb:
    MOV ECX,EBX
physicalRuntime_006dfbed:
    CALL Native006dfc08
physicalRuntime_006dfbf2:
    TEST byte ptr [ESP + 0x8],0x1
physicalRuntime_006dfbf7:
    JNZ physicalRuntime_006dfbfd
physicalRuntime_006dfbf9:
    POP EBX
physicalRuntime_006dfbfa:
    RET 0x4
physicalRuntime_006dfbfd:
    MOV ECX,EBX
physicalRuntime_006dfbff:
    CALL physicalRuntimeDependency007a792c
physicalRuntime_006dfc04:
    POP EBX
physicalRuntime_006dfc05:
    RET 0x4
