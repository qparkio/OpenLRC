//Complete original00487ed4; recovery\native\output\garage_physical_runtime_tails\function_00487ed4.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00487ed4:
    PUSH EBP
physicalRuntime_00487ed5:
    MOV EBP,ESP
physicalRuntime_00487ed7:
    PUSH -0x1
physicalRuntime_00487ed9:
    PUSH offset lrcPhysicalRuntimeHandler00487ed4
physicalRuntime_00487ede:
    MOV EAX,FS:[0x0]
physicalRuntime_00487ee4:
    PUSH EAX
physicalRuntime_00487ee5:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_00487eec:
    SUB ESP,0x68
physicalRuntime_00487eef:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_00487ef2:
    MOV dword ptr [EBP + -0x30],EBX
physicalRuntime_00487ef5:
    MOV dword ptr [EBP + -0x38],EDI
physicalRuntime_00487ef8:
    MOV dword ptr [EBP + -0x34],ESI
physicalRuntime_00487efb:
    MOV dword ptr [EBP + -0x14],ECX
physicalRuntime_00487efe:
    MOV EBX,dword ptr [EBP + 0x8]
physicalRuntime_00487f01:
    MOV ECX,EBX
physicalRuntime_00487f03:
    PUSH offset physicalRuntimeText009c7fd0
physicalRuntime_00487f08:
    CALL physicalRuntimeDependency007990a8
physicalRuntime_00487f0d:
    TEST EAX,EAX
physicalRuntime_00487f0f:
    JNZ physicalRuntime_00487f24
physicalRuntime_00487f11:
    MOV EBX,dword ptr [EBP + -0x30]
physicalRuntime_00487f14:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_00487f17:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_00487f1e:
    MOV ESP,EBP
physicalRuntime_00487f20:
    POP EBP
physicalRuntime_00487f21:
    RET 0x4
physicalRuntime_00487f24:
    MOV EAX,dword ptr [EBX + 0x10]
physicalRuntime_00487f27:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_00487f2a:
    ADD EDX,EDX
physicalRuntime_00487f2c:
    SUB EDX,EAX
physicalRuntime_00487f2e:
    ADD EDX,EDX
physicalRuntime_00487f30:
    ADD EDX,EDX
physicalRuntime_00487f32:
    SUB EDX,EAX
physicalRuntime_00487f34:
    ADD EDX,EDX
physicalRuntime_00487f36:
    ADD EDX,EDX
physicalRuntime_00487f38:
    ADD EDX,dword ptr [EBX + 0x8]
physicalRuntime_00487f3b:
    LEA ECX,[EBP + -0x68]
physicalRuntime_00487f3e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b6a34]
    MOV ESI,dword ptr [EDX]
    POP EDX
physicalRuntime_00487f44:
    MOV dword ptr [EBP + -0x2c],EDX
physicalRuntime_00487f47:
    MOV EBX,0x0
physicalRuntime_00487f4c:
    MOV dword ptr [EBP + -0x74],ECX
physicalRuntime_00487f4f:
    MOV dword ptr [EBP + -0x70],ESI
physicalRuntime_00487f52:
    MOV dword ptr [EBP + -0x60],EBX
physicalRuntime_00487f55:
    MOV dword ptr [EBP + -0x64],EBX
physicalRuntime_00487f58:
    MOV dword ptr [EBP + -0x68],EBX
physicalRuntime_00487f5b:
    MOV dword ptr [EBP + -0x5c],ESI
physicalRuntime_00487f5e:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_00487f65:
    CMP dword ptr [EBP + -0x70],0x0
physicalRuntime_00487f69:
    JZ physicalRuntime_004880e5
physicalRuntime_00487f6f:
    MOV dword ptr [EBP + -0x4],0x1
physicalRuntime_00487f76:
    XOR EAX,EAX
physicalRuntime_00487f78:
    MOV dword ptr [EBP + -0x28],EAX
physicalRuntime_00487f7b:
    MOV EAX,dword ptr [EBP + -0x28]
physicalRuntime_00487f7e:
    INC EAX
physicalRuntime_00487f7f:
    LEA EDX,[EBP + -0x68]
physicalRuntime_00487f82:
    MOV dword ptr [EBP + -0x28],EAX
physicalRuntime_00487f85:
    PUSH EAX
physicalRuntime_00487f86:
    PUSH offset physicalRuntimeText009bfa68
physicalRuntime_00487f8b:
    PUSH 0x5
physicalRuntime_00487f8d:
    PUSH EDX
physicalRuntime_00487f8e:
    CALL physicalRuntimeDependency00795b3c
physicalRuntime_00487f93:
    ADD ESP,0x10
physicalRuntime_00487f96:
    MOV EAX,dword ptr [EBP + -0x60]
physicalRuntime_00487f99:
    TEST EAX,EAX
physicalRuntime_00487f9b:
    JZ physicalRuntime_004880db
physicalRuntime_00487fa1:
    CMP dword ptr [EBP + -0x64],0x0
physicalRuntime_00487fa5:
    JLE physicalRuntime_004880db
physicalRuntime_00487fab:
    PUSH 0x0
physicalRuntime_00487fad:
    MOV ECX,dword ptr [EBP + -0x2c]
physicalRuntime_00487fb0:
    PUSH EAX
physicalRuntime_00487fb1:
    CALL physicalRuntimeDependency00799358
physicalRuntime_00487fb6:
    MOV ESI,EAX
physicalRuntime_00487fb8:
    TEST ESI,ESI
physicalRuntime_00487fba:
    JZ physicalRuntime_00488092
physicalRuntime_00487fc0:
    PUSH 0x2c
physicalRuntime_00487fc2:
    PUSH ESI
physicalRuntime_00487fc3:
    CALL physicalRuntimeDependency007be910
physicalRuntime_00487fc8:
    MOV EBX,EAX
physicalRuntime_00487fca:
    ADD ESP,0x8
physicalRuntime_00487fcd:
    TEST EBX,EBX
physicalRuntime_00487fcf:
    JZ physicalRuntime_00488092
physicalRuntime_00487fd5:
    LEA ECX,[EBP + -0x58]
physicalRuntime_00487fd8:
    MOV EDX,EBX
physicalRuntime_00487fda:
    SUB EDX,ESI
physicalRuntime_00487fdc:
    PUSH EDX
physicalRuntime_00487fdd:
    PUSH ESI
physicalRuntime_00487fde:
    PUSH ECX
physicalRuntime_00487fdf:
    CALL physicalRuntimeDependency007be9d0
physicalRuntime_00487fe4:
    NEG ESI
physicalRuntime_00487fe6:
    ADD ESI,EBX
physicalRuntime_00487fe8:
    XOR EDX,EDX
physicalRuntime_00487fea:
    MOV byte ptr [EBP + ESI*0x1 + -0x58],DL
physicalRuntime_00487fee:
    INC EBX
physicalRuntime_00487fef:
    PUSH EDX
physicalRuntime_00487ff0:
    PUSH EBX
physicalRuntime_00487ff1:
    CALL physicalRuntimeDependency007beaf4
physicalRuntime_00487ff6:
    FSTP qword ptr [EBP + -0x20]
physicalRuntime_00487ff9:
    ADD ESP,0x14
physicalRuntime_00487ffc:
    FLD dword ptr [physicalRuntimeConstant008fab6c]
physicalRuntime_00488002:
    FST dword ptr [EBP + -0x18]
physicalRuntime_00488005:
    FLD qword ptr [EBP + -0x20]
physicalRuntime_00488008:
    FCOMPP
physicalRuntime_0048800a:
    FNSTSW AX
physicalRuntime_0048800c:
    SAHF
physicalRuntime_0048800d:
    JZ physicalRuntime_0048801b
physicalRuntime_0048800f:
    FLD dword ptr [physicalRuntimeConstant008fab70]
physicalRuntime_00488015:
    FDIV qword ptr [EBP + -0x20]
physicalRuntime_00488018:
    FSTP dword ptr [EBP + -0x18]
physicalRuntime_0048801b:
    LEA EDI,[EBP + -0x58]
physicalRuntime_0048801e:
    XOR EAX,EAX
physicalRuntime_00488020:
    MOV DH,byte ptr [EDI]
physicalRuntime_00488022:
    MOV ECX,EDI
physicalRuntime_00488024:
    TEST DH,DH
physicalRuntime_00488026:
    JZ physicalRuntime_00488030
physicalRuntime_00488028:
    INC ECX
physicalRuntime_00488029:
    INC EAX
physicalRuntime_0048802a:
    MOV DL,byte ptr [ECX]
physicalRuntime_0048802c:
    TEST DL,DL
physicalRuntime_0048802e:
    JNZ physicalRuntime_00488028
physicalRuntime_00488030:
    MOV EDI,EAX
physicalRuntime_00488032:
    XOR ESI,ESI
physicalRuntime_00488034:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00488037:
    CMP dword ptr [EDX + 0x1c0],0x0
physicalRuntime_0048803e:
    JLE physicalRuntime_00488092
physicalRuntime_00488040:
    LEA EBX,[ESI + ESI*0x1]
physicalRuntime_00488043:
    ADD EBX,EBX
physicalRuntime_00488045:
    ADD EBX,EBX
physicalRuntime_00488047:
    LEA EAX,[EBX + EBX*0x1]
physicalRuntime_0048804a:
    ADD EAX,EAX
physicalRuntime_0048804c:
    ADD EAX,EAX
physicalRuntime_0048804e:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00488051:
    LEA ECX,[EBP + -0x58]
physicalRuntime_00488054:
    ADD EAX,dword ptr [EDX + 0x1c4]
physicalRuntime_0048805a:
    PUSH EDI
physicalRuntime_0048805b:
    PUSH ECX
physicalRuntime_0048805c:
    PUSH EAX
physicalRuntime_0048805d:
    CALL physicalRuntimeDependency007bee4d
physicalRuntime_00488062:
    ADD ESP,0xc
physicalRuntime_00488065:
    TEST EAX,EAX
physicalRuntime_00488067:
    JNZ physicalRuntime_00488086
physicalRuntime_00488069:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_0048806c:
    MOV EDX,dword ptr [ECX + 0x1c4]
physicalRuntime_00488072:
    FLD qword ptr [EBP + -0x20]
physicalRuntime_00488075:
    FSTP dword ptr [EDX + EBX*0x8 + 0x38]
physicalRuntime_00488079:
    MOV EDX,dword ptr [ECX + 0x1c4]
physicalRuntime_0048807f:
    FLD dword ptr [EBP + -0x18]
physicalRuntime_00488082:
    FSTP dword ptr [EDX + EBX*0x8 + 0x3c]
physicalRuntime_00488086:
    INC ESI
physicalRuntime_00488087:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0048808a:
    CMP ESI,dword ptr [EDX + 0x1c0]
physicalRuntime_00488090:
    JL physicalRuntime_00488040
physicalRuntime_00488092:
    MOV EAX,dword ptr [EBP + -0x28]
physicalRuntime_00488095:
    CMP EAX,0x64
physicalRuntime_00488098:
    JL physicalRuntime_00487f7b
physicalRuntime_0048809e:
    LEA EAX,[EBP + -0x68]
physicalRuntime_004880a1:
    MOV dword ptr [EBP + -0x6c],EAX
physicalRuntime_004880a4:
    MOV dword ptr [EBP + -0x4],0x2
physicalRuntime_004880ab:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_004880b2:
    MOV EAX,dword ptr [EBP + -0x60]
physicalRuntime_004880b5:
    TEST EAX,EAX
physicalRuntime_004880b7:
    JZ physicalRuntime_004880c2
physicalRuntime_004880b9:
    MOV ECX,dword ptr [EBP + -0x5c]
physicalRuntime_004880bc:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004880be:
    PUSH EAX
physicalRuntime_004880bf:
    CALL dword ptr [EDX + 0x24]
physicalRuntime_004880c2:
    MOV EDI,dword ptr [EBP + -0x38]
physicalRuntime_004880c5:
    MOV ESI,dword ptr [EBP + -0x34]
physicalRuntime_004880c8:
    MOV EBX,dword ptr [EBP + -0x30]
physicalRuntime_004880cb:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_004880ce:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_004880d5:
    MOV ESP,EBP
physicalRuntime_004880d7:
    POP EBP
physicalRuntime_004880d8:
    RET 0x4
physicalRuntime_004880db:
    MOV EAX,offset physicalRuntimeText009bc520
physicalRuntime_004880e0:
    JMP physicalRuntime_00487fab
physicalRuntime_004880e5:
    CALL physicalRuntimeDependency007a7e50
physicalRuntime_004880ea:
    MOV EDI,EAX
physicalRuntime_004880ec:
    CMP EDI,dword ptr [EBP + -0x5c]
physicalRuntime_004880ef:
    JZ physicalRuntime_00487f6f
physicalRuntime_004880f5:
    CMP dword ptr [EBP + -0x60],0x0
physicalRuntime_004880f9:
    JZ physicalRuntime_00488146
physicalRuntime_004880fb:
    MOV EDX,dword ptr [EDI]
physicalRuntime_004880fd:
    MOV ECX,EDI
physicalRuntime_004880ff:
    PUSH dword ptr [EBP + -0x64]
physicalRuntime_00488102:
    CALL dword ptr [EDX + 0x10]
physicalRuntime_00488105:
    MOV ESI,EAX
physicalRuntime_00488107:
    MOV EDX,dword ptr [EDI]
physicalRuntime_00488109:
    MOV ECX,EDI
physicalRuntime_0048810b:
    PUSH ESI
physicalRuntime_0048810c:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_0048810f:
    MOV EBX,EAX
physicalRuntime_00488111:
    TEST ESI,ESI
physicalRuntime_00488113:
    JZ physicalRuntime_00487f6f
physicalRuntime_00488119:
    PUSH dword ptr [EBP + -0x64]
physicalRuntime_0048811c:
    PUSH dword ptr [EBP + -0x60]
physicalRuntime_0048811f:
    PUSH ESI
physicalRuntime_00488120:
    CALL physicalRuntimeDependency007bde60
physicalRuntime_00488125:
    ADD ESP,0xc
physicalRuntime_00488128:
    MOV EAX,dword ptr [EBP + -0x60]
physicalRuntime_0048812b:
    TEST EAX,EAX
physicalRuntime_0048812d:
    JZ physicalRuntime_00488138
physicalRuntime_0048812f:
    MOV ECX,dword ptr [EBP + -0x5c]
physicalRuntime_00488132:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00488134:
    PUSH EAX
physicalRuntime_00488135:
    CALL dword ptr [EDX + 0x24]
physicalRuntime_00488138:
    MOV dword ptr [EBP + -0x5c],EDI
physicalRuntime_0048813b:
    MOV dword ptr [EBP + -0x60],ESI
physicalRuntime_0048813e:
    MOV dword ptr [EBP + -0x68],EBX
physicalRuntime_00488141:
    JMP physicalRuntime_00487f6f
physicalRuntime_00488146:
    MOV dword ptr [EBP + -0x5c],EDI
physicalRuntime_00488149:
    JMP physicalRuntime_00487f6f
