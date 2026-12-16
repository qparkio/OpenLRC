//Complete original00465ef4; recovery\native\output\garage_effect_configuration_dependencies\function_00465ef4.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00465ef4:
    PUSH ESI
physicalRuntime_00465ef5:
    PUSH EBP
physicalRuntime_00465ef6:
    PUSH EBX
physicalRuntime_00465ef7:
    MOV EBX,ECX
physicalRuntime_00465ef9:
    MOV EBP,dword ptr [ESP + 0x10]
physicalRuntime_00465efd:
    MOV ECX,EBX
physicalRuntime_00465eff:
    CALL physicalRuntimeDependency0046119c
physicalRuntime_00465f04:
    PUSH offset physicalRuntimeText009c701c
physicalRuntime_00465f09:
    MOV ECX,EBP
physicalRuntime_00465f0b:
    CALL physicalRuntimeDependency007990a8
physicalRuntime_00465f10:
    PUSH offset physicalRuntimeText009c7024
physicalRuntime_00465f15:
    MOV ECX,EBP
physicalRuntime_00465f17:
    PUSH offset physicalRuntimeText009c6d6c
physicalRuntime_00465f1c:
    CALL physicalRuntimeDependency007991b4
physicalRuntime_00465f21:
    MOV ESI,EAX
physicalRuntime_00465f23:
    PUSH offset physicalRuntimeText009c703c
physicalRuntime_00465f28:
    MOV ECX,EBP
physicalRuntime_00465f2a:
    PUSH offset physicalRuntimeText009c6d8c
physicalRuntime_00465f2f:
    CALL physicalRuntimeDependency007991b4
physicalRuntime_00465f34:
    PUSH 0x1
physicalRuntime_00465f36:
    MOV ECX,ESI
physicalRuntime_00465f38:
    MOV EDX,EAX
physicalRuntime_00465f3a:
    PUSH offset physicalRuntimeText009c704c
physicalRuntime_00465f3f:
    CALL physicalRuntimeDependency006e5fe0
physicalRuntime_00465f44:
    MOV dword ptr [EBX + 0x60],EAX
physicalRuntime_00465f47:
    MOV ECX,EBP
physicalRuntime_00465f49:
    PUSH offset physicalRuntimeText009c7058
physicalRuntime_00465f4e:
    CALL physicalRuntimeDependency007990a8
physicalRuntime_00465f53:
    PUSH offset physicalRuntimeText009c7024
physicalRuntime_00465f58:
    MOV ECX,EBP
physicalRuntime_00465f5a:
    PUSH offset physicalRuntimeText009c6d6c
physicalRuntime_00465f5f:
    CALL physicalRuntimeDependency007991b4
physicalRuntime_00465f64:
    MOV ESI,EAX
physicalRuntime_00465f66:
    PUSH 0x0
physicalRuntime_00465f68:
    MOV ECX,EBP
physicalRuntime_00465f6a:
    PUSH offset physicalRuntimeText009c6d8c
physicalRuntime_00465f6f:
    CALL physicalRuntimeDependency007991b4
physicalRuntime_00465f74:
    PUSH 0x1
physicalRuntime_00465f76:
    MOV ECX,ESI
physicalRuntime_00465f78:
    MOV EDX,EAX
physicalRuntime_00465f7a:
    PUSH offset physicalRuntimeText009c7060
physicalRuntime_00465f7f:
    CALL physicalRuntimeDependency006e5fe0
physicalRuntime_00465f84:
    MOV dword ptr [EBX + 0x68],EAX
physicalRuntime_00465f87:
    MOV ECX,EBP
physicalRuntime_00465f89:
    PUSH offset physicalRuntimeText009c6d64
physicalRuntime_00465f8e:
    CALL physicalRuntimeDependency007990a8
physicalRuntime_00465f93:
    XOR EBP,EBP
physicalRuntime_00465f95:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_00465f98:
    ADD EDX,0x4b4
physicalRuntime_00465f9e:
    CMP dword ptr [EDX + 0x4],0x0
physicalRuntime_00465fa2:
    JLE physicalRuntime_00465fd5
physicalRuntime_00465fa4:
    LEA EAX,[EBP + 0x1]
physicalRuntime_00465fa7:
    LEA EBP,[EBP + EBP*0x4]
physicalRuntime_00465fab:
    ADD EBP,EBP
physicalRuntime_00465fad:
    ADD EBP,EBP
physicalRuntime_00465faf:
    LEA ESI,[EBP + EBP*0x1]
physicalRuntime_00465fb3:
    ADD ESI,ESI
physicalRuntime_00465fb5:
    ADD ESI,ESI
physicalRuntime_00465fb7:
    ADD ESI,ESI
physicalRuntime_00465fb9:
    SUB ESI,EBP
physicalRuntime_00465fbb:
    MOV EDX,dword ptr [EDX + 0x8]
physicalRuntime_00465fbe:
    MOV EBP,EAX
physicalRuntime_00465fc0:
    MOV dword ptr [ESI + EDX*0x1 + 0x118],EAX
physicalRuntime_00465fc7:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_00465fca:
    ADD EDX,0x4b4
physicalRuntime_00465fd0:
    CMP EAX,dword ptr [EDX + 0x4]
physicalRuntime_00465fd3:
    JL physicalRuntime_00465fa4
physicalRuntime_00465fd5:
    POP EBX
physicalRuntime_00465fd6:
    POP EBP
physicalRuntime_00465fd7:
    POP ESI
physicalRuntime_00465fd8:
    RET 0x4
