//Complete original0046a44c; recovery\native\output\garage_physical_contacts_car_network_and_visibility\function_0046a44c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046a44c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeTable009c74b8]
    MOV dword ptr [ECX],EDX
    POP EDX
physicalRuntime_0046a452:
    TEST byte ptr [ESP + 0x4],0x1
physicalRuntime_0046a457:
    JNZ physicalRuntime_0046a45c
physicalRuntime_0046a459:
    RET 0x4
physicalRuntime_0046a45c:
    CALL physicalRuntimeDependency007a792c
physicalRuntime_0046a461:
    RET 0x4
