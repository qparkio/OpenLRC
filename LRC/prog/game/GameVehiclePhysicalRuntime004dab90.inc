//Complete original004dab90; recovery\native\output\scoremods_full\function_004dab90.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004dab90:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931cc8]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_004dab96:
    FADD dword ptr [ESP + 0x4]
physicalRuntime_004dab9a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931cc8]
    FSTP dword ptr [EDX]
    POP EDX
physicalRuntime_004daba0:
    RET 0x4
