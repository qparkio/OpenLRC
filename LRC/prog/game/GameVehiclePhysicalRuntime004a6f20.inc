//Complete original004a6f20; recovery\native\output\garage_physical_runtime_tails\function_004a6f20.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a6f20:
    PUSH EDI
physicalRuntime_004a6f21:
    PUSH ESI
physicalRuntime_004a6f22:
    PUSH EBP
physicalRuntime_004a6f23:
    PUSH EBX
physicalRuntime_004a6f24:
    SUB ESP,0x1c
physicalRuntime_004a6f27:
    MOV EDI,ECX
physicalRuntime_004a6f29:
    CMP dword ptr [EDI + 0x9d8],0x0
physicalRuntime_004a6f30:
    JZ physicalRuntime_004a728b
physicalRuntime_004a6f36:
    PUSH dword ptr [ESP + 0x34]
physicalRuntime_004a6f3a:
    MOV ECX,EDI
physicalRuntime_004a6f3c:
    CALL Native004a7298
physicalRuntime_004a6f41:
    MOV ESI,0xffffffff
physicalRuntime_004a6f46:
    MOV ECX,dword ptr [EDI + 0x9d8]
physicalRuntime_004a6f4c:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004a6f4e:
    CALL dword ptr [EDX + 0x54]
physicalRuntime_004a6f51:
    MOV EBP,EAX
physicalRuntime_004a6f53:
    MOV EAX,dword ptr [EDI + 0x794]
physicalRuntime_004a6f59:
    TEST EAX,EAX
physicalRuntime_004a6f5b:
    JZ physicalRuntime_004a7031
physicalRuntime_004a6f61:
    FLD dword ptr [EAX + 0x20]
physicalRuntime_004a6f64:
    MOV EDX,dword ptr [EAX + 0x20]
physicalRuntime_004a6f67:
    FLD ST(0)
physicalRuntime_004a6f69:
    MOV dword ptr [ESP + 0x8],EDX
physicalRuntime_004a6f6d:
    MOV EBX,dword ptr [EAX + 0x24]
physicalRuntime_004a6f70:
    FMUL st(0), ST(0)
physicalRuntime_004a6f72:
    FLD dword ptr [EAX + 0x24]
physicalRuntime_004a6f75:
    FLD ST(0)
physicalRuntime_004a6f77:
    FMUL st(0), ST(0)
physicalRuntime_004a6f79:
    MOV dword ptr [ESP + 0xc],EBX
physicalRuntime_004a6f7d:
    MOV EDX,dword ptr [EAX + 0x28]
physicalRuntime_004a6f80:
    FADDP ST(2), ST(0)
physicalRuntime_004a6f82:
    FLD dword ptr [EAX + 0x28]
physicalRuntime_004a6f85:
    FLD ST(0)
physicalRuntime_004a6f87:
    FMUL st(0), ST(0)
physicalRuntime_004a6f89:
    MOV dword ptr [ESP + 0x10],EDX
physicalRuntime_004a6f8d:
    FADDP ST(3), ST(0)
physicalRuntime_004a6f8f:
    FXCH ST(2)
physicalRuntime_004a6f91:
    FSQRT
physicalRuntime_004a6f93:
    FCOM dword ptr [physicalRuntimeConstant008fb0d0]
physicalRuntime_004a6f99:
    FNSTSW AX
physicalRuntime_004a6f9b:
    SAHF
physicalRuntime_004a6f9c:
    JA physicalRuntime_004a6fab
physicalRuntime_004a6f9e:
    FSTP ST(3)
physicalRuntime_004a6fa0:
    FSTP ST(2)
physicalRuntime_004a6fa2:
    FSTP ST(1)
physicalRuntime_004a6fa4:
    FSTP ST(0)
physicalRuntime_004a6fa6:
    JMP physicalRuntime_004a7031
physicalRuntime_004a6fab:
    FLD dword ptr [physicalRuntimeConstant008fb0d4]
physicalRuntime_004a6fb1:
    FCOM ST(1)
physicalRuntime_004a6fb3:
    FNSTSW AX
physicalRuntime_004a6fb5:
    SAHF
physicalRuntime_004a6fb6:
    JZ physicalRuntime_004a7254
physicalRuntime_004a6fbc:
    FSTP ST(0)
physicalRuntime_004a6fbe:
    FDIV ST(3), ST(0)
physicalRuntime_004a6fc0:
    FDIV ST(1), ST(0)
physicalRuntime_004a6fc2:
    FDIVP ST(2), ST(0)
physicalRuntime_004a6fc4:
    MOV EDX,dword ptr [ESP + 0x30]
physicalRuntime_004a6fc8:
    MOV EBX,dword ptr [ESP + 0x30]
physicalRuntime_004a6fcc:
    FXCH ST(2)
physicalRuntime_004a6fce:
    FMUL dword ptr [EDX + 0x18]
physicalRuntime_004a6fd1:
    MOV EDX,dword ptr [ESP + 0x30]
physicalRuntime_004a6fd5:
    FXCH ST(2)
physicalRuntime_004a6fd7:
    FMUL dword ptr [EBX + 0x1c]
physicalRuntime_004a6fda:
    FADDP ST(2), ST(0)
physicalRuntime_004a6fdc:
    FMUL dword ptr [EDX + 0x20]
physicalRuntime_004a6fdf:
    FADDP ST(1), ST(0)
physicalRuntime_004a6fe1:
    FCOMP dword ptr [physicalRuntimeConstant008fb0d8]
physicalRuntime_004a6fe7:
    FNSTSW AX
physicalRuntime_004a6fe9:
    SAHF
physicalRuntime_004a6fea:
    JNC physicalRuntime_004a7031
physicalRuntime_004a6fec:
    MOV EDX,dword ptr [EBP]
physicalRuntime_004a6fef:
    MOV ECX,EBP
physicalRuntime_004a6ff1:
    PUSH dword ptr [EDI + 0x970]
physicalRuntime_004a6ff7:
    CALL dword ptr [EDX + 0x2c]
physicalRuntime_004a6ffa:
    CALL physicalRuntimeDependency0050c9a0
physicalRuntime_004a6fff:
    MOVZX EAX,AL
physicalRuntime_004a7002:
    TEST EAX,EAX
physicalRuntime_004a7004:
    JZ physicalRuntime_004a7031
physicalRuntime_004a7006:
    MOV ECX,EDI
physicalRuntime_004a7008:
    CALL physicalRuntimeDependency0050c9c8
physicalRuntime_004a700d:
    MOV ESI,EAX
physicalRuntime_004a700f:
    MOV dword ptr [ESP],ESI
physicalRuntime_004a7012:
    MOV EBX,dword ptr [EDI + 0x970]
physicalRuntime_004a7018:
    MOV ECX,0x72767264
physicalRuntime_004a701d:
    MOV byte ptr [ESP + 0x4],BL
physicalRuntime_004a7021:
    MOV byte ptr [ESP + 0x5],0x1
physicalRuntime_004a7026:
    PUSH 0x8
physicalRuntime_004a7028:
    LEA EDX,[ESP + 0x4]
physicalRuntime_004a702c:
    CALL physicalRuntimeDependency0050c9f4
physicalRuntime_004a7031:
    FLD dword ptr [EDI + 0x168]
physicalRuntime_004a7037:
    FLD ST(0)
physicalRuntime_004a7039:
    FMUL st(0), ST(0)
physicalRuntime_004a703b:
    FLD dword ptr [EDI + 0x16c]
physicalRuntime_004a7041:
    FLD ST(0)
physicalRuntime_004a7043:
    FMUL st(0), ST(0)
physicalRuntime_004a7045:
    FLD dword ptr [EDI + 0x170]
physicalRuntime_004a704b:
    FXCH ST(1)
physicalRuntime_004a704d:
    FADDP ST(3), ST(0)
physicalRuntime_004a704f:
    FLD ST(0)
physicalRuntime_004a7051:
    FMUL st(0), ST(0)
physicalRuntime_004a7053:
    FADDP ST(3), ST(0)
physicalRuntime_004a7055:
    FXCH ST(2)
physicalRuntime_004a7057:
    FSQRT
physicalRuntime_004a7059:
    FLD dword ptr [EDI + 0x980]
physicalRuntime_004a705f:
    FSUB st(0), ST(4)
physicalRuntime_004a7061:
    FMUL st(0), ST(0)
physicalRuntime_004a7063:
    FLD dword ptr [EDI + 0x984]
physicalRuntime_004a7069:
    FSUB st(0), ST(3)
physicalRuntime_004a706b:
    FMUL st(0), ST(0)
physicalRuntime_004a706d:
    FLD dword ptr [EDI + 0x988]
physicalRuntime_004a7073:
    FSUB st(0), ST(5)
physicalRuntime_004a7075:
    FXCH ST(1)
physicalRuntime_004a7077:
    FADDP ST(2), ST(0)
physicalRuntime_004a7079:
    FMUL st(0), ST(0)
physicalRuntime_004a707b:
    FADDP ST(1), ST(0)
physicalRuntime_004a707d:
    FSQRT
physicalRuntime_004a707f:
    FDIV dword ptr [ESP + 0x34]
physicalRuntime_004a7083:
    FCOMP dword ptr [physicalRuntimeConstant008fb0dc]
physicalRuntime_004a7089:
    FNSTSW AX
physicalRuntime_004a708b:
    SAHF
physicalRuntime_004a708c:
    JA physicalRuntime_004a7098
physicalRuntime_004a708e:
    FSTP ST(2)
physicalRuntime_004a7090:
    FSTP ST(0)
physicalRuntime_004a7092:
    FSTP ST(1)
physicalRuntime_004a7094:
    XOR EDX,EDX
physicalRuntime_004a7096:
    JMP physicalRuntime_004a70d1
physicalRuntime_004a7098:
    MOV EDX,dword ptr [ESP + 0x30]
physicalRuntime_004a709c:
    MOV EBX,dword ptr [ESP + 0x30]
physicalRuntime_004a70a0:
    FLD dword ptr [EDX + 0x18]
physicalRuntime_004a70a3:
    MOV EDX,dword ptr [ESP + 0x30]
physicalRuntime_004a70a7:
    FMULP ST(4), ST(0)
physicalRuntime_004a70a9:
    FLD dword ptr [EBX + 0x1c]
physicalRuntime_004a70ac:
    FMULP ST(2), ST(0)
physicalRuntime_004a70ae:
    FXCH ST(1)
physicalRuntime_004a70b0:
    FADDP ST(3), ST(0)
physicalRuntime_004a70b2:
    FLD dword ptr [EDX + 0x20]
physicalRuntime_004a70b5:
    FMULP ST(2), ST(0)
physicalRuntime_004a70b7:
    FXCH ST(1)
physicalRuntime_004a70b9:
    FADDP ST(2), ST(0)
physicalRuntime_004a70bb:
    FXCH ST(1)
physicalRuntime_004a70bd:
    FCOMP dword ptr [physicalRuntimeConstant008fb0e0]
physicalRuntime_004a70c3:
    FNSTSW AX
physicalRuntime_004a70c5:
    SAHF
physicalRuntime_004a70c6:
    JBE physicalRuntime_004a70cf
physicalRuntime_004a70c8:
    MOV EDX,0x1
physicalRuntime_004a70cd:
    JMP physicalRuntime_004a70d1
physicalRuntime_004a70cf:
    XOR EDX,EDX
physicalRuntime_004a70d1:
    TEST EDX,EDX
physicalRuntime_004a70d3:
    JNZ physicalRuntime_004a70ea
physicalRuntime_004a70d5:
    FCOM dword ptr [physicalRuntimeConstant008fb0e4]
physicalRuntime_004a70db:
    FNSTSW AX
physicalRuntime_004a70dd:
    SAHF
physicalRuntime_004a70de:
    JA physicalRuntime_004a70ea
physicalRuntime_004a70e0:
    FSTP ST(0)
physicalRuntime_004a70e2:
    XOR EDX,EDX
physicalRuntime_004a70e4:
    MOV dword ptr [ESP + 0x18],EDX
physicalRuntime_004a70e8:
    JMP physicalRuntime_004a70f5
physicalRuntime_004a70ea:
    FSTP ST(0)
physicalRuntime_004a70ec:
    MOV EDX,0x1
physicalRuntime_004a70f1:
    MOV dword ptr [ESP + 0x18],EDX
physicalRuntime_004a70f5:
    CALL physicalRuntimeDependency0050c9a0
physicalRuntime_004a70fa:
    MOVZX EAX,AL
physicalRuntime_004a70fd:
    TEST EAX,EAX
physicalRuntime_004a70ff:
    JZ physicalRuntime_004a713d
physicalRuntime_004a7101:
    MOVZX EBX,byte ptr [EDI + 0x97a]
physicalRuntime_004a7108:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_004a710c:
    CMP EDX,EBX
physicalRuntime_004a710e:
    JZ physicalRuntime_004a713d
physicalRuntime_004a7110:
    TEST ESI,ESI
physicalRuntime_004a7112:
    JL physicalRuntime_004a726f
physicalRuntime_004a7118:
    MOV dword ptr [ESP],ESI
physicalRuntime_004a711b:
    MOV EBX,dword ptr [EDI + 0x974]
physicalRuntime_004a7121:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_004a7125:
    MOV byte ptr [ESP + 0x4],BL
physicalRuntime_004a7129:
    MOV ECX,0x72767264
physicalRuntime_004a712e:
    MOV byte ptr [ESP + 0x5],DL
physicalRuntime_004a7132:
    PUSH 0x8
physicalRuntime_004a7134:
    LEA EDX,[ESP + 0x4]
physicalRuntime_004a7138:
    CALL physicalRuntimeDependency0050c9f4
physicalRuntime_004a713d:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_004a7141:
    TEST EDX,EDX
physicalRuntime_004a7143:
    JZ physicalRuntime_004a7155
physicalRuntime_004a7145:
    MOV EDX,dword ptr [EBP]
physicalRuntime_004a7148:
    MOV ECX,EBP
physicalRuntime_004a714a:
    PUSH dword ptr [EDI + 0x974]
physicalRuntime_004a7150:
    CALL dword ptr [EDX + 0x2c]
physicalRuntime_004a7153:
    JMP physicalRuntime_004a7163
physicalRuntime_004a7155:
    MOV EDX,dword ptr [EBP]
physicalRuntime_004a7158:
    MOV ECX,EBP
physicalRuntime_004a715a:
    PUSH dword ptr [EDI + 0x974]
physicalRuntime_004a7160:
    CALL dword ptr [EDX + 0x30]
physicalRuntime_004a7163:
    MOV ECX,EDI
physicalRuntime_004a7165:
    CALL Native004a73b8
physicalRuntime_004a716a:
    MOV EBX,EAX
physicalRuntime_004a716c:
    CALL physicalRuntimeDependency0050c9a0
physicalRuntime_004a7171:
    MOVZX EAX,AL
physicalRuntime_004a7174:
    TEST EAX,EAX
physicalRuntime_004a7176:
    JZ physicalRuntime_004a71b5
physicalRuntime_004a7178:
    MOVZX EDX,BL
physicalRuntime_004a717b:
    MOVZX EAX,byte ptr [EDI + 0x978]
physicalRuntime_004a7182:
    CMP EDX,EAX
physicalRuntime_004a7184:
    MOV dword ptr [ESP + 0x14],EDX
physicalRuntime_004a7188:
    JZ physicalRuntime_004a71bc
physicalRuntime_004a718a:
    TEST ESI,ESI
physicalRuntime_004a718c:
    JL physicalRuntime_004a727d
physicalRuntime_004a7192:
    MOV dword ptr [ESP],ESI
physicalRuntime_004a7195:
    MOV EDX,dword ptr [EDI + 0x96c]
physicalRuntime_004a719b:
    MOV ECX,0x72767264
physicalRuntime_004a71a0:
    MOV byte ptr [ESP + 0x4],DL
physicalRuntime_004a71a4:
    MOV byte ptr [ESP + 0x5],BL
physicalRuntime_004a71a8:
    PUSH 0x8
physicalRuntime_004a71aa:
    LEA EDX,[ESP + 0x4]
physicalRuntime_004a71ae:
    CALL physicalRuntimeDependency0050c9f4
physicalRuntime_004a71b3:
    JMP physicalRuntime_004a71bc
physicalRuntime_004a71b5:
    MOVZX EDX,BL
physicalRuntime_004a71b8:
    MOV dword ptr [ESP + 0x14],EDX
physicalRuntime_004a71bc:
    MOV EDX,dword ptr [ESP + 0x14]
physicalRuntime_004a71c0:
    TEST EDX,EDX
physicalRuntime_004a71c2:
    JZ physicalRuntime_004a71d4
physicalRuntime_004a71c4:
    MOV EDX,dword ptr [EBP]
physicalRuntime_004a71c7:
    MOV ECX,EBP
physicalRuntime_004a71c9:
    PUSH dword ptr [EDI + 0x96c]
physicalRuntime_004a71cf:
    CALL dword ptr [EDX + 0x2c]
physicalRuntime_004a71d2:
    JMP physicalRuntime_004a71e2
physicalRuntime_004a71d4:
    MOV EDX,dword ptr [EBP]
physicalRuntime_004a71d7:
    MOV ECX,EBP
physicalRuntime_004a71d9:
    PUSH dword ptr [EDI + 0x96c]
physicalRuntime_004a71df:
    CALL dword ptr [EDX + 0x30]
physicalRuntime_004a71e2:
    MOV ECX,dword ptr [EDI + 0x9d8]
physicalRuntime_004a71e8:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004a71ea:
    CALL dword ptr [EDX + 0x50]
physicalRuntime_004a71ed:
    MOV EBP,dword ptr [EAX]
physicalRuntime_004a71ef:
    ADD ESP,-0x8
physicalRuntime_004a71f2:
    MOV EDX,dword ptr [EDI + 0x97c]
physicalRuntime_004a71f8:
    MOV dword ptr [ESP],EDX
physicalRuntime_004a71fb:
    MOV ECX,EAX
physicalRuntime_004a71fd:
    FLD dword ptr [EDI + 0x2a8]
physicalRuntime_004a7203:
    FMUL dword ptr [physicalRuntimeConstant008fb0e8]
physicalRuntime_004a7209:
    FDIV dword ptr [physicalRuntimeConstant008fb0ec]
physicalRuntime_004a720f:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004a7213:
    CALL dword ptr [EBP + 0xc]
physicalRuntime_004a7216:
    MOV byte ptr [EDI + 0x978],BL
physicalRuntime_004a721c:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_004a7220:
    MOV EDX,dword ptr [EDI + 0x168]
physicalRuntime_004a7226:
    MOV byte ptr [EDI + 0x97a],AL
physicalRuntime_004a722c:
    MOV EBX,dword ptr [EDI + 0x16c]
physicalRuntime_004a7232:
    MOV EBP,dword ptr [EDI + 0x170]
physicalRuntime_004a7238:
    MOV dword ptr [EDI + 0x980],EDX
physicalRuntime_004a723e:
    MOV dword ptr [EDI + 0x984],EBX
physicalRuntime_004a7244:
    MOV dword ptr [EDI + 0x988],EBP
physicalRuntime_004a724a:
    ADD ESP,0x1c
physicalRuntime_004a724d:
    POP EBX
physicalRuntime_004a724e:
    POP EBP
physicalRuntime_004a724f:
    POP ESI
physicalRuntime_004a7250:
    POP EDI
physicalRuntime_004a7251:
    RET 0x8
physicalRuntime_004a7254:
    FSTP ST(4)
physicalRuntime_004a7256:
    FSTP ST(0)
physicalRuntime_004a7258:
    FSTP ST(0)
physicalRuntime_004a725a:
    FSTP ST(0)
physicalRuntime_004a725c:
    FLD dword ptr [physicalRuntimeConstant008fb0d4]
physicalRuntime_004a7262:
    FLD dword ptr [physicalRuntimeConstant008fb0d4]
physicalRuntime_004a7268:
    FXCH ST(1)
physicalRuntime_004a726a:
    JMP physicalRuntime_004a6fc4
physicalRuntime_004a726f:
    MOV ECX,EDI
physicalRuntime_004a7271:
    CALL physicalRuntimeDependency0050c9c8
physicalRuntime_004a7276:
    MOV ESI,EAX
physicalRuntime_004a7278:
    JMP physicalRuntime_004a7118
physicalRuntime_004a727d:
    MOV ECX,EDI
physicalRuntime_004a727f:
    CALL physicalRuntimeDependency0050c9c8
physicalRuntime_004a7284:
    MOV ESI,EAX
physicalRuntime_004a7286:
    JMP physicalRuntime_004a7192
physicalRuntime_004a728b:
    ADD ESP,0x1c
physicalRuntime_004a728e:
    POP EBX
physicalRuntime_004a728f:
    POP EBP
physicalRuntime_004a7290:
    POP ESI
physicalRuntime_004a7291:
    POP EDI
physicalRuntime_004a7292:
    RET 0x8
