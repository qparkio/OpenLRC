//Complete original007dab58; recovery\native\output\garage_ground_gather_and_parameter_classes\function_007dab58.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_007dab58:
    PUSH ESI
physicalRuntime_007dab59:
    MOV EAX,ECX
physicalRuntime_007dab5b:
    MOV ECX,dword ptr [EAX + 0x10]
physicalRuntime_007dab5e:
    TEST ECX,ECX
physicalRuntime_007dab60:
    JZ physicalRuntime_007dab7f
physicalRuntime_007dab62:
    MOV dword ptr [ESP],EBX
physicalRuntime_007dab65:
    MOV EBX,EAX
physicalRuntime_007dab67:
    JMP physicalRuntime_007dab6c
physicalRuntime_007dab69:
    MOV ECX,dword ptr [EBX + 0x10]
physicalRuntime_007dab6c:
    CALL physicalRuntime_007dab58
physicalRuntime_007dab71:
    MOV EBX,dword ptr [EBX + 0x14]
physicalRuntime_007dab74:
    CMP dword ptr [EBX + 0x10],0x0
physicalRuntime_007dab78:
    JNZ physicalRuntime_007dab69
physicalRuntime_007dab7a:
    MOV EAX,EBX
physicalRuntime_007dab7c:
    MOV EBX,dword ptr [ESP]
physicalRuntime_007dab7f:
    MOV ECX,EAX
physicalRuntime_007dab81:
    CALL Native007da870
physicalRuntime_007dab86:
    POP ECX
physicalRuntime_007dab87:
    RET
