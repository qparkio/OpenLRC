//Complete original006b7890; recovery\native\output\garage_physical_contacts_car_network_and_visibility\function_006b7890.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006b7890:
    PUSH ESI
physicalRuntime_006b7891:
    PUSH EBP
physicalRuntime_006b7892:
    PUSH EBX
physicalRuntime_006b7893:
    MOV ESI,EDX
physicalRuntime_006b7895:
    MOV EBP,ECX
physicalRuntime_006b7897:
    MOV EBX,dword ptr [ESP + 0x10]
physicalRuntime_006b789b:
    TEST EBX,EBX
physicalRuntime_006b789d:
    JL physicalRuntime_006b78b3
physicalRuntime_006b789f:
    CALL physicalRuntimeDependency006b78e4
physicalRuntime_006b78a4:
    CMP EBX,EAX
physicalRuntime_006b78a6:
    JGE physicalRuntime_006b78af
physicalRuntime_006b78a8:
    MOV EAX,0x1
physicalRuntime_006b78ad:
    JMP physicalRuntime_006b78b5
physicalRuntime_006b78af:
    XOR EAX,EAX
physicalRuntime_006b78b1:
    JMP physicalRuntime_006b78b5
physicalRuntime_006b78b3:
    XOR EAX,EAX
physicalRuntime_006b78b5:
    TEST EAX,EAX
physicalRuntime_006b78b7:
    JZ physicalRuntime_006b78bf
physicalRuntime_006b78b9:
    POP EBX
physicalRuntime_006b78ba:
    POP EBP
physicalRuntime_006b78bb:
    POP ESI
physicalRuntime_006b78bc:
    RET 0x4
physicalRuntime_006b78bf:
    MOV ECX,EBP
physicalRuntime_006b78c1:
    MOV EDX,ESI
physicalRuntime_006b78c3:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_006b78c8:
    CALL physicalRuntimeDependency006b78e4
physicalRuntime_006b78cd:
    PUSH EAX
physicalRuntime_006b78ce:
    PUSH EBX
physicalRuntime_006b78cf:
    PUSH offset physicalRuntimeText009fc128
physicalRuntime_006b78d4:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_006b78d9:
    ADD ESP,0xc
physicalRuntime_006b78dc:
    POP EBX
physicalRuntime_006b78dd:
    POP EBP
physicalRuntime_006b78de:
    POP ESI
physicalRuntime_006b78df:
    RET 0x4
