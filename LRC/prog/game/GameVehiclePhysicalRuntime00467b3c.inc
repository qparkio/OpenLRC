//Complete original00467b3c; recovery\native\output\garage_physical_runtime_tails\function_00467b3c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00467b3c:
    PUSH EDX
physicalRuntime_00467b3d:
    PUSH ECX
physicalRuntime_00467b3e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009309e0]
    MOV ECX,EDX
    POP EDX
physicalRuntime_00467b43:
    CALL Native006d43ec
physicalRuntime_00467b48:
    RET
