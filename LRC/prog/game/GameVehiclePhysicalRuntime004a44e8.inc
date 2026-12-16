//Complete original004a44e8; recovery\native\output\garage_physical_runtime_tails\function_004a44e8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a44e8:
    MOV EAX,ECX
physicalRuntime_004a44ea:
    MOV ECX,dword ptr [EAX + 0x9d8]
physicalRuntime_004a44f0:
    TEST ECX,ECX
physicalRuntime_004a44f2:
    JZ physicalRuntime_004a4506
physicalRuntime_004a44f4:
    MOV EAX,dword ptr [EAX + 0x164]
physicalRuntime_004a44fa:
    CMP EAX,0x2
physicalRuntime_004a44fd:
    JZ physicalRuntime_004a4507
physicalRuntime_004a44ff:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a4501:
    PUSH 0x0
physicalRuntime_004a4503:
    CALL dword ptr [EAX + 0x38]
physicalRuntime_004a4506:
    RET
physicalRuntime_004a4507:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a4509:
    PUSH 0x1
physicalRuntime_004a450b:
    CALL dword ptr [EAX + 0x38]
physicalRuntime_004a450e:
    RET
