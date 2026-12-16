//Complete original004a828c; recovery\native\output\garage_physical_lifecycle_tables\function_004a828c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a828c:
    MOV ECX,dword ptr [ECX + 0x794]
physicalRuntime_004a8292:
    TEST ECX,ECX
physicalRuntime_004a8294:
    JZ physicalRuntime_004a82a7
physicalRuntime_004a8296:
    PUSH dword ptr [ESP + 0xc]
physicalRuntime_004a829a:
    PUSH dword ptr [ESP + 0xc]
physicalRuntime_004a829e:
    PUSH dword ptr [ESP + 0xc]
physicalRuntime_004a82a2:
    CALL physicalRuntimeDependency004d00fc
physicalRuntime_004a82a7:
    RET 0xc
