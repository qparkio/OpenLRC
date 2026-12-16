//Complete original004a73b8; recovery\native\output\garage_physical_runtime_helper_owners\function_004a73b8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a73b8:
    MOVZX EAX,byte ptr [ECX + 0xa1d]
physicalRuntime_004a73bf:
    TEST EAX,EAX
physicalRuntime_004a73c1:
    JZ physicalRuntime_004a73eb
physicalRuntime_004a73c3:
    MOVZX EAX,byte ptr [ECX + 0x5ac]
physicalRuntime_004a73ca:
    TEST EAX,EAX
physicalRuntime_004a73cc:
    JNZ physicalRuntime_004a73eb
physicalRuntime_004a73ce:
    MOV ECX,dword ptr [ECX + 0x78c]
physicalRuntime_004a73d4:
    TEST ECX,ECX
physicalRuntime_004a73d6:
    JZ physicalRuntime_004a73eb
physicalRuntime_004a73d8:
    CALL physicalRuntimeDependency004d1fcc
physicalRuntime_004a73dd:
    MOVZX EAX,AL
physicalRuntime_004a73e0:
    TEST EAX,EAX
physicalRuntime_004a73e2:
    MOV EAX,0x0
physicalRuntime_004a73e7:
    SETZ AL
physicalRuntime_004a73ea:
    RET
physicalRuntime_004a73eb:
    XOR EAX,EAX
physicalRuntime_004a73ed:
    RET
