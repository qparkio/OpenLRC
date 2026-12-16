//Complete original004a6db4; recovery\native\output\garage_physical_runtime_tails\function_004a6db4.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a6db4:
    PUSH ESI
physicalRuntime_004a6db5:
    SUB ESP,0xc
physicalRuntime_004a6db8:
    MOV ESI,ECX
physicalRuntime_004a6dba:
    MOVZX EAX,byte ptr [ESI + 0x5ac]
physicalRuntime_004a6dc1:
    TEST EAX,EAX
physicalRuntime_004a6dc3:
    JZ physicalRuntime_004a6e31
physicalRuntime_004a6dc5:
    TEST byte ptr [ESI + 0x250],0x1
physicalRuntime_004a6dcc:
    JNZ physicalRuntime_004a6e31
physicalRuntime_004a6dce:
    FLD dword ptr [ESI + 0xa10]
physicalRuntime_004a6dd4:
    FSUB dword ptr [ESP + 0x14]
physicalRuntime_004a6dd8:
    FST dword ptr [ESI + 0xa10]
physicalRuntime_004a6dde:
    FCOMP dword ptr [physicalRuntimeConstant008fb0c0]
physicalRuntime_004a6de4:
    FNSTSW AX
physicalRuntime_004a6de6:
    SAHF
physicalRuntime_004a6de7:
    JNC physicalRuntime_004a6e3d
physicalRuntime_004a6de9:
    XOR EAX,EAX
physicalRuntime_004a6deb:
    LEA ECX,[ESI + 0x180]
physicalRuntime_004a6df1:
    MOV dword ptr [ESP],EAX
physicalRuntime_004a6df4:
    XOR EAX,EAX
physicalRuntime_004a6df6:
    MOV dword ptr [ESP + 0x4],0xbf800000
physicalRuntime_004a6dfe:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_004a6e02:
    PUSH 0x43fa0000
physicalRuntime_004a6e07:
    LEA EDX,[ESP + 0x4]
physicalRuntime_004a6e0b:
    CALL physicalRuntimeDependency00467bc4
physicalRuntime_004a6e10:
    MOVZX EAX,AL
physicalRuntime_004a6e13:
    TEST EAX,EAX
physicalRuntime_004a6e15:
    JNZ physicalRuntime_004a6e1e
physicalRuntime_004a6e17:
    MOV byte ptr [ESI + 0x390],0x1
physicalRuntime_004a6e1e:
    MOV EAX,dword ptr [ESI + 0xa14]
physicalRuntime_004a6e24:
    MOV dword ptr [ESI + 0xa10],EAX
physicalRuntime_004a6e2a:
    ADD ESP,0xc
physicalRuntime_004a6e2d:
    POP ESI
physicalRuntime_004a6e2e:
    RET 0x4
physicalRuntime_004a6e31:
    MOV EAX,dword ptr [ESI + 0xa14]
physicalRuntime_004a6e37:
    MOV dword ptr [ESI + 0xa10],EAX
physicalRuntime_004a6e3d:
    ADD ESP,0xc
physicalRuntime_004a6e40:
    POP ESI
physicalRuntime_004a6e41:
    RET 0x4
