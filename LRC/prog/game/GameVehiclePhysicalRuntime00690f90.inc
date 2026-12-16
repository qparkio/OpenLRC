//Complete original00690f90; recovery\native\output\garage_physical_runtime_remaining_owners\function_00690f90.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00690f90:
    PUSH ESI
physicalRuntime_00690f91:
    PUSH 0x0
physicalRuntime_00690f93:
    PUSH dword ptr [ESP + 0xc]
physicalRuntime_00690f97:
    PUSH dword ptr [ECX + 0x4]
physicalRuntime_00690f9a:
    CALL physicalRuntimeDependency008006f6
physicalRuntime_00690f9f:
    MOV ESI,EAX
physicalRuntime_00690fa1:
    TEST ESI,ESI
physicalRuntime_00690fa3:
    JNZ physicalRuntime_00690fa9
physicalRuntime_00690fa5:
    POP ESI
physicalRuntime_00690fa6:
    RET 0x4
physicalRuntime_00690fa9:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_00690fae:
    MOV EDX,0x26
physicalRuntime_00690fb3:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00690fb8:
    MOV ECX,ESI
physicalRuntime_00690fba:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00690fbf:
    PUSH EAX
physicalRuntime_00690fc0:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00690fc5:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00690fca:
    ADD ESP,0x8
physicalRuntime_00690fcd:
    POP ESI
physicalRuntime_00690fce:
    RET 0x4
