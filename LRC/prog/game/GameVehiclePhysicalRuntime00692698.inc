//Complete original00692698; recovery\native\output\garage_physical_runtime_sound_and_ground_closure\function_00692698.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00692698:
    PUSH ESI
physicalRuntime_00692699:
    PUSH EBX
physicalRuntime_0069269a:
    MOV EBX,ECX
physicalRuntime_0069269c:
    PUSH dword ptr [EBX + 0x4]
physicalRuntime_0069269f:
    CALL physicalRuntimeDependency0059c8a2
physicalRuntime_006926a4:
    MOV ESI,EAX
physicalRuntime_006926a6:
    TEST ESI,ESI
physicalRuntime_006926a8:
    JNZ physicalRuntime_006926b4
physicalRuntime_006926aa:
    MOV dword ptr [EBX + 0x4],0x0
physicalRuntime_006926b1:
    POP EBX
physicalRuntime_006926b2:
    POP ESI
physicalRuntime_006926b3:
    RET
physicalRuntime_006926b4:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_006926b9:
    MOV EDX,0x26
physicalRuntime_006926be:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_006926c3:
    MOV ECX,ESI
physicalRuntime_006926c5:
    CALL physicalRuntimeDependency00692730
physicalRuntime_006926ca:
    PUSH EAX
physicalRuntime_006926cb:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_006926d0:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_006926d5:
    ADD ESP,0x8
physicalRuntime_006926d8:
    JMP physicalRuntime_006926aa
