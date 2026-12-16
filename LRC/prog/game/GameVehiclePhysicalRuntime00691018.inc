//Complete original00691018; recovery\native\output\garage_physical_runtime_remaining_owners\function_00691018.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00691018:
    PUSH EBP
physicalRuntime_00691019:
    MOV EDX,dword ptr [ECX + 0x4]
physicalRuntime_0069101c:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_00691020:
    ADD ESP,-0x8
physicalRuntime_00691023:
    FLD dword ptr [physicalRuntimeConstant009042d8]
physicalRuntime_00691029:
    FCOM ST(1)
physicalRuntime_0069102b:
    FNSTSW AX
physicalRuntime_0069102d:
    SAHF
physicalRuntime_0069102e:
    FXCH ST(1)
physicalRuntime_00691030:
    JC physicalRuntime_00691034
physicalRuntime_00691032:
    FST ST(1)
physicalRuntime_00691034:
    FSTP ST(0)
physicalRuntime_00691036:
    MOV dword ptr [ESP],EDX
physicalRuntime_00691039:
    FMUL dword ptr [ECX + 0xc]
physicalRuntime_0069103c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092d240]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_00691042:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_00691046:
    CALL physicalRuntimeDependency0059c87e
physicalRuntime_0069104b:
    MOV EBP,EAX
physicalRuntime_0069104d:
    TEST EBP,EBP
physicalRuntime_0069104f:
    JNZ physicalRuntime_00691055
physicalRuntime_00691051:
    POP EBP
physicalRuntime_00691052:
    RET 0x4
physicalRuntime_00691055:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_0069105a:
    MOV EDX,0x26
physicalRuntime_0069105f:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00691064:
    MOV ECX,EBP
physicalRuntime_00691066:
    CALL physicalRuntimeDependency00692730
physicalRuntime_0069106b:
    PUSH EAX
physicalRuntime_0069106c:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00691071:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00691076:
    ADD ESP,0x8
physicalRuntime_00691079:
    POP EBP
physicalRuntime_0069107a:
    RET 0x4
