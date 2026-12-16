//Complete original00462fcc; recovery\native\output\garage_effect_configuration_dependencies\function_00462fcc.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00462fcc:
    PUSH EDI
physicalRuntime_00462fcd:
    MOV EDI,ECX
physicalRuntime_00462fcf:
    PUSH 0x7
physicalRuntime_00462fd1:
    PUSH offset physicalRuntimeText009c6d64
physicalRuntime_00462fd6:
    PUSH dword ptr [ESP + 0x14]
physicalRuntime_00462fda:
    CALL physicalRuntimeDependency007bee4d
physicalRuntime_00462fdf:
    ADD ESP,0xc
physicalRuntime_00462fe2:
    TEST EAX,EAX
physicalRuntime_00462fe4:
    JNZ physicalRuntime_00462ffa
physicalRuntime_00462fe6:
    PUSH dword ptr [ESP + 0x8]
physicalRuntime_00462fea:
    MOV ECX,EDI
physicalRuntime_00462fec:
    CALL physicalRuntimeDependency00463000
physicalRuntime_00462ff1:
    MOV EAX,0x1
physicalRuntime_00462ff6:
    POP EDI
physicalRuntime_00462ff7:
    RET 0x8
physicalRuntime_00462ffa:
    XOR EAX,EAX
physicalRuntime_00462ffc:
    POP EDI
physicalRuntime_00462ffd:
    RET 0x8
