//Complete original00690fd4; recovery\native\output\garage_physical_runtime_remaining_owners\function_00690fd4.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00690fd4:
    PUSH ESI
physicalRuntime_00690fd5:
    PUSH dword ptr [ESP + 0x8]
physicalRuntime_00690fd9:
    PUSH 0x0
physicalRuntime_00690fdb:
    PUSH dword ptr [ECX + 0x4]
physicalRuntime_00690fde:
    CALL physicalRuntimeDependency008006f6
physicalRuntime_00690fe3:
    MOV ESI,EAX
physicalRuntime_00690fe5:
    TEST ESI,ESI
physicalRuntime_00690fe7:
    JNZ physicalRuntime_00690fed
physicalRuntime_00690fe9:
    POP ESI
physicalRuntime_00690fea:
    RET 0x4
physicalRuntime_00690fed:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_00690ff2:
    MOV EDX,0x26
physicalRuntime_00690ff7:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00690ffc:
    MOV ECX,ESI
physicalRuntime_00690ffe:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00691003:
    PUSH EAX
physicalRuntime_00691004:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00691009:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0069100e:
    ADD ESP,0x8
physicalRuntime_00691011:
    POP ESI
physicalRuntime_00691012:
    RET 0x4
