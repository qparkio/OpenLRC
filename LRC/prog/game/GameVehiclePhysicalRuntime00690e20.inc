//Complete original00690e20; recovery\native\output\garage_physical_runtime_remaining_owners\function_00690e20.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00690e20:
    PUSH EBP
physicalRuntime_00690e21:
    PUSH EBX
physicalRuntime_00690e22:
    MOV EBX,ECX
physicalRuntime_00690e24:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_00690e28:
    FCOMP dword ptr [physicalRuntimeConstant009042d4]
physicalRuntime_00690e2e:
    FNSTSW AX
physicalRuntime_00690e30:
    SAHF
physicalRuntime_00690e31:
    JC physicalRuntime_00690f82
physicalRuntime_00690e37:
    MOV ECX,EBX
physicalRuntime_00690e39:
    CALL Native006918a0
physicalRuntime_00690e3e:
    MOVZX EAX,AL
physicalRuntime_00690e41:
    TEST EAX,EAX
physicalRuntime_00690e43:
    JNZ physicalRuntime_00690edc
physicalRuntime_00690e49:
    MOV ECX,EBX
physicalRuntime_00690e4b:
    CALL Native006918a0
physicalRuntime_00690e50:
    MOVZX EAX,AL
physicalRuntime_00690e53:
    TEST EAX,EAX
physicalRuntime_00690e55:
    JNZ physicalRuntime_00690eb1
physicalRuntime_00690e57:
    LEA EAX,[EBX + 0x4]
physicalRuntime_00690e5a:
    PUSH EAX
physicalRuntime_00690e5b:
    PUSH 0x1
physicalRuntime_00690e5d:
    PUSH dword ptr [EBX + 0x14]
physicalRuntime_00690e60:
    PUSH -0x1
physicalRuntime_00690e62:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00930b5c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_00690e68:
    CALL physicalRuntimeDependency0059c86c
physicalRuntime_00690e6d:
    MOV EBP,EAX
physicalRuntime_00690e6f:
    TEST EBP,EBP
physicalRuntime_00690e71:
    JNZ physicalRuntime_00690f59
physicalRuntime_00690e77:
    PUSH EBX
physicalRuntime_00690e78:
    PUSH dword ptr [EBX + 0x4]
physicalRuntime_00690e7b:
    CALL physicalRuntimeDependency008006f0
physicalRuntime_00690e80:
    MOV EBP,EAX
physicalRuntime_00690e82:
    TEST EBP,EBP
physicalRuntime_00690e84:
    JNZ physicalRuntime_00690f30
physicalRuntime_00690e8a:
    XOR EAX,EAX
physicalRuntime_00690e8c:
    PUSH EAX
physicalRuntime_00690e8d:
    PUSH offset Native006926dc
physicalRuntime_00690e92:
    PUSH EAX
physicalRuntime_00690e93:
    PUSH dword ptr [EBX + 0x4]
physicalRuntime_00690e96:
    CALL physicalRuntimeDependency0059c8c6
physicalRuntime_00690e9b:
    MOV EBP,EAX
physicalRuntime_00690e9d:
    TEST EBP,EBP
physicalRuntime_00690e9f:
    JNZ physicalRuntime_00690f07
physicalRuntime_00690ea1:
    PUSH 0x1
physicalRuntime_00690ea3:
    PUSH dword ptr [EBX + 0x4]
physicalRuntime_00690ea6:
    CALL physicalRuntimeDependency0059c890
physicalRuntime_00690eab:
    MOV EBP,EAX
physicalRuntime_00690ead:
    TEST EBP,EBP
physicalRuntime_00690eaf:
    JNZ physicalRuntime_00690ee1
physicalRuntime_00690eb1:
    PUSH dword ptr [ESP + 0x10]
physicalRuntime_00690eb5:
    MOV ECX,EBX
physicalRuntime_00690eb7:
    CALL Native00690f90
physicalRuntime_00690ebc:
    PUSH dword ptr [ESP + 0x14]
physicalRuntime_00690ec0:
    MOV ECX,EBX
physicalRuntime_00690ec2:
    CALL Native00690fd4
physicalRuntime_00690ec7:
    PUSH dword ptr [ESP + 0xc]
physicalRuntime_00690ecb:
    MOV ECX,EBX
physicalRuntime_00690ecd:
    CALL Native00691018
physicalRuntime_00690ed2:
    PUSH 0x0
physicalRuntime_00690ed4:
    PUSH dword ptr [EBX + 0x4]
physicalRuntime_00690ed7:
    CALL physicalRuntimeDependency0059c890
physicalRuntime_00690edc:
    POP EBX
physicalRuntime_00690edd:
    POP EBP
physicalRuntime_00690ede:
    RET 0xc
physicalRuntime_00690ee1:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_00690ee6:
    MOV EDX,0x26
physicalRuntime_00690eeb:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00690ef0:
    MOV ECX,EBP
physicalRuntime_00690ef2:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00690ef7:
    PUSH EAX
physicalRuntime_00690ef8:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00690efd:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00690f02:
    ADD ESP,0x8
physicalRuntime_00690f05:
    JMP physicalRuntime_00690eb1
physicalRuntime_00690f07:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_00690f0c:
    MOV EDX,0x26
physicalRuntime_00690f11:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00690f16:
    MOV ECX,EBP
physicalRuntime_00690f18:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00690f1d:
    PUSH EAX
physicalRuntime_00690f1e:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00690f23:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00690f28:
    ADD ESP,0x8
physicalRuntime_00690f2b:
    JMP physicalRuntime_00690ea1
physicalRuntime_00690f30:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_00690f35:
    MOV EDX,0x26
physicalRuntime_00690f3a:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00690f3f:
    MOV ECX,EBP
physicalRuntime_00690f41:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00690f46:
    PUSH EAX
physicalRuntime_00690f47:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00690f4c:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00690f51:
    ADD ESP,0x8
physicalRuntime_00690f54:
    JMP physicalRuntime_00690e8a
physicalRuntime_00690f59:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_00690f5e:
    MOV EDX,0x26
physicalRuntime_00690f63:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00690f68:
    MOV ECX,EBP
physicalRuntime_00690f6a:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00690f6f:
    PUSH EAX
physicalRuntime_00690f70:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00690f75:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00690f7a:
    ADD ESP,0x8
physicalRuntime_00690f7d:
    JMP physicalRuntime_00690e77
physicalRuntime_00690f82:
    MOV ECX,EBX
physicalRuntime_00690f84:
    CALL Native00692698
physicalRuntime_00690f89:
    POP EBX
physicalRuntime_00690f8a:
    POP EBP
physicalRuntime_00690f8b:
    RET 0xc
