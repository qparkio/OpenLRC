//Complete original006926dc; recovery\native\output\garage_physical_runtime_sound_and_ground_closure\function_006926dc.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006926dc:
    PUSH EBP
physicalRuntime_006926dd:
    PUSH ESI
physicalRuntime_006926de:
    MOV EBP,dword ptr [ESP + 0xc]
physicalRuntime_006926e2:
    LEA EAX,[ESP]
physicalRuntime_006926e5:
    PUSH EAX
physicalRuntime_006926e6:
    PUSH EBP
physicalRuntime_006926e7:
    CALL physicalRuntimeDependency00800708
physicalRuntime_006926ec:
    TEST EAX,EAX
physicalRuntime_006926ee:
    JNZ physicalRuntime_00692701
physicalRuntime_006926f0:
    PUSH EBP
physicalRuntime_006926f1:
    MOV ECX,dword ptr [ESP + 0x4]
physicalRuntime_006926f5:
    CALL physicalRuntimeDependency00692684
physicalRuntime_006926fa:
    XOR EAX,EAX
physicalRuntime_006926fc:
    POP ECX
physicalRuntime_006926fd:
    POP EBP
physicalRuntime_006926fe:
    RET 0x14
physicalRuntime_00692701:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_00692706:
    MOV EDX,0x1c
physicalRuntime_0069270b:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00692710:
    PUSH offset physicalRuntimeText009f9d80
physicalRuntime_00692715:
    PUSH offset physicalRuntimeText009f9d70
physicalRuntime_0069271a:
    PUSH 0x1c
physicalRuntime_0069271c:
    PUSH offset physicalRuntimeText009f9d44
physicalRuntime_00692721:
    PUSH offset physicalRuntimeText009bdd44
physicalRuntime_00692726:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0069272b:
    ADD ESP,0x14
physicalRuntime_0069272e:
    JMP physicalRuntime_006926f0
