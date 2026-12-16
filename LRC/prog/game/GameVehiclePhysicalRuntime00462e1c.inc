//Complete original00462e1c; recovery\native\output\garage_effect_configuration_dependencies\function_00462e1c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00462e1c:
    PUSH EBP
physicalRuntime_00462e1d:
    MOV EBP,ESP
physicalRuntime_00462e1f:
    PUSH -0x1
physicalRuntime_00462e21:
    PUSH offset lrcPhysicalRuntimeHandler00462e1c
physicalRuntime_00462e26:
    MOV EAX,FS:[0x0]
physicalRuntime_00462e2c:
    PUSH EAX
physicalRuntime_00462e2d:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_00462e34:
    SUB ESP,0x24
physicalRuntime_00462e37:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_00462e3a:
    MOV dword ptr [EBP + -0x24],EDI
physicalRuntime_00462e3d:
    MOV dword ptr [EBP + -0x20],ESI
physicalRuntime_00462e40:
    MOV dword ptr [EBP + -0x1c],EBX
physicalRuntime_00462e43:
    LEA ESI,[ECX + 0x10]
physicalRuntime_00462e46:
    MOV dword ptr [EBP + -0x14],ECX
physicalRuntime_00462e49:
    MOV EAX,dword ptr [ECX + 0x14]
physicalRuntime_00462e4c:
    LEA EBX,[EAX + 0x1]
physicalRuntime_00462e4f:
    MOV dword ptr [EBP + -0x18],EAX
physicalRuntime_00462e52:
    MOV EAX,dword ptr [ECX + 0x10]
physicalRuntime_00462e55:
    CMP EBX,EAX
physicalRuntime_00462e57:
    JG physicalRuntime_00462e60
physicalRuntime_00462e59:
    MOV EAX,ECX
physicalRuntime_00462e5b:
    MOV dword ptr [EAX + 0x14],EBX
physicalRuntime_00462e5e:
    JMP physicalRuntime_00462ebd
physicalRuntime_00462e60:
    JLE physicalRuntime_00462e7d
physicalRuntime_00462e62:
    ADD EBX,0x7
physicalRuntime_00462e65:
    MOV EAX,0x80000001
physicalRuntime_00462e6a:
    IMUL EBX
physicalRuntime_00462e6c:
    ADD EDX,EBX
physicalRuntime_00462e6e:
    SAR EDX,0x2
physicalRuntime_00462e71:
    SAR EBX,0x1f
physicalRuntime_00462e74:
    SUB EDX,EBX
physicalRuntime_00462e76:
    ADD EDX,EDX
physicalRuntime_00462e78:
    ADD EDX,EDX
physicalRuntime_00462e7a:
    LEA EBX,[EDX + EDX*0x1]
physicalRuntime_00462e7d:
    MOV EAX,ECX
physicalRuntime_00462e7f:
    MOV ECX,dword ptr [EAX + 0x1c]
physicalRuntime_00462e82:
    ADD EBX,EBX
physicalRuntime_00462e84:
    MOV dword ptr [EBP + -0x18],ECX
physicalRuntime_00462e87:
    ADD EBX,EBX
physicalRuntime_00462e89:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00462e8b:
    PUSH EBX
physicalRuntime_00462e8c:
    PUSH dword ptr [EAX + 0x18]
physicalRuntime_00462e8f:
    CALL dword ptr [EDX + 0x20]
physicalRuntime_00462e92:
    MOV EBX,EAX
physicalRuntime_00462e94:
    MOV ECX,dword ptr [EBP + -0x18]
physicalRuntime_00462e97:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00462e99:
    PUSH EBX
physicalRuntime_00462e9a:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_00462e9d:
    TEST EBX,EBX
physicalRuntime_00462e9f:
    JZ physicalRuntime_00462fa2
physicalRuntime_00462ea5:
    SHR EAX,0x2
physicalRuntime_00462ea8:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00462eab:
    MOV dword ptr [EDX + 0x10],EAX
physicalRuntime_00462eae:
    MOV EAX,dword ptr [EDX + 0x14]
physicalRuntime_00462eb1:
    MOV dword ptr [EDX + 0x18],EBX
physicalRuntime_00462eb4:
    LEA EBX,[EAX + 0x1]
physicalRuntime_00462eb7:
    MOV dword ptr [EBP + -0x18],EAX
physicalRuntime_00462eba:
    MOV dword ptr [EDX + 0x14],EBX
physicalRuntime_00462ebd:
    MOV EAX,dword ptr [EBP + -0x18]
physicalRuntime_00462ec0:
    TEST EAX,EAX
physicalRuntime_00462ec2:
    JL physicalRuntime_00462f6d
physicalRuntime_00462ec8:
    MOV dword ptr [EBP + -0x28],0x0
physicalRuntime_00462ecf:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b6a38]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_00462ed5:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00462ed7:
    PUSH 0x70
physicalRuntime_00462ed9:
    CALL dword ptr [EAX + 0x10]
physicalRuntime_00462edc:
    MOV EDX,EAX
physicalRuntime_00462ede:
    MOV dword ptr [EBP + -0x30],EDX
physicalRuntime_00462ee1:
    MOV dword ptr [EBP + -0x2c],0x0
physicalRuntime_00462ee8:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_00462eef:
    TEST EDX,EDX
physicalRuntime_00462ef1:
    JZ physicalRuntime_00462f27
physicalRuntime_00462ef3:
    MOV dword ptr [EBP + -0x2c],0x1
physicalRuntime_00462efa:
    XOR EBX,EBX
physicalRuntime_00462efc:
    MOV ECX,0xffff
physicalRuntime_00462f01:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeTable009c6b98]
    MOV dword ptr [EDX],EAX
    POP EAX
physicalRuntime_00462f07:
    MOV dword ptr [EDX + 0x4],EBX
physicalRuntime_00462f0a:
    MOV dword ptr [EDX + 0x38],0x3f800000
physicalRuntime_00462f11:
    MOV dword ptr [EDX + 0x3c],EBX
physicalRuntime_00462f14:
    MOV dword ptr [EDX + 0x64],EBX
physicalRuntime_00462f17:
    MOV word ptr [EDX + 0x68],CX
physicalRuntime_00462f1b:
    MOV dword ptr [EDX + 0x6c],0xffffffff
physicalRuntime_00462f22:
    MOV dword ptr [EBP + -0x28],EBX
physicalRuntime_00462f25:
    JMP physicalRuntime_00462f29
physicalRuntime_00462f27:
    XOR EDX,EDX
physicalRuntime_00462f29:
    MOV ESI,dword ptr [EBP + -0x18]
physicalRuntime_00462f2c:
    LEA EAX,[ESI + ESI*0x1]
physicalRuntime_00462f2f:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_00462f32:
    MOV EBX,dword ptr [ECX + 0x18]
physicalRuntime_00462f35:
    MOV dword ptr [EBX + ESI*0x4],EDX
physicalRuntime_00462f38:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_00462f3f:
    MOV EDX,ECX
physicalRuntime_00462f41:
    MOV EBX,dword ptr [EDX + 0x18]
physicalRuntime_00462f44:
    MOV ECX,dword ptr [EBX + EAX*0x2]
physicalRuntime_00462f47:
    PUSH dword ptr [EBP + 0x10]
physicalRuntime_00462f4a:
    PUSH dword ptr [EBP + 0xc]
physicalRuntime_00462f4d:
    PUSH dword ptr [EBP + 0x8]
physicalRuntime_00462f50:
    CALL Native00465a04
physicalRuntime_00462f55:
    MOV EAX,ESI
physicalRuntime_00462f57:
    MOV ESI,dword ptr [EBP + -0x20]
physicalRuntime_00462f5a:
    MOV EBX,dword ptr [EBP + -0x1c]
physicalRuntime_00462f5d:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_00462f60:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_00462f67:
    MOV ESP,EBP
physicalRuntime_00462f69:
    POP EBP
physicalRuntime_00462f6a:
    RET 0xc
physicalRuntime_00462f6d:
    MOV ECX,offset physicalRuntimeText009c6c34
physicalRuntime_00462f72:
    MOV EDX,0x4b0
physicalRuntime_00462f77:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00462f7c:
    PUSH offset physicalRuntimeText009c6d40
physicalRuntime_00462f81:
    PUSH offset physicalRuntimeText009c6d24
physicalRuntime_00462f86:
    PUSH 0x4b0
physicalRuntime_00462f8b:
    PUSH offset physicalRuntimeText009c6c34
physicalRuntime_00462f90:
    PUSH offset physicalRuntimeText009bdd44
physicalRuntime_00462f95:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00462f9a:
    ADD ESP,0x14
physicalRuntime_00462f9d:
    JMP physicalRuntime_00462ec8
physicalRuntime_00462fa2:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00462fa5:
    LEA ECX,[EAX + 0x18]
physicalRuntime_00462fa8:
    LEA EBX,[EAX + 0x14]
physicalRuntime_00462fab:
    PUSH 0x8
physicalRuntime_00462fad:
    MOV EDX,ESI
physicalRuntime_00462faf:
    PUSH 0x0
physicalRuntime_00462fb1:
    PUSH 0x4
physicalRuntime_00462fb3:
    PUSH 0x1
physicalRuntime_00462fb5:
    PUSH dword ptr [EAX + 0x14]
physicalRuntime_00462fb8:
    PUSH dword ptr [EAX + 0x1c]
physicalRuntime_00462fbb:
    PUSH EBX
physicalRuntime_00462fbc:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_00462fc1:
    MOV dword ptr [EBP + -0x18],EAX
physicalRuntime_00462fc4:
    JMP physicalRuntime_00462ebd
