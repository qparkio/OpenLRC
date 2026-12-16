//Complete original00483e1c; recovery\native\output\garage_physical_owner_lifecycle\function_00483e1c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00483e1c:
    PUSH EDI
physicalRuntime_00483e1d:
    PUSH ESI
physicalRuntime_00483e1e:
    PUSH EBX
physicalRuntime_00483e1f:
    SUB ESP,0xb8
physicalRuntime_00483e25:
    MOV EBX,ECX
physicalRuntime_00483e27:
    XOR EDX,EDX
physicalRuntime_00483e29:
    CMP dword ptr [EBX + 0x1c0],0x0
physicalRuntime_00483e30:
    JLE physicalRuntime_00483f17
physicalRuntime_00483e36:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_00483e39:
    ADD EAX,EAX
physicalRuntime_00483e3b:
    ADD EAX,EAX
physicalRuntime_00483e3d:
    ADD EAX,EAX
physicalRuntime_00483e3f:
    ADD EAX,EAX
physicalRuntime_00483e41:
    ADD EAX,EAX
physicalRuntime_00483e43:
    MOV dword ptr [ESP + 0xb4],EBP
physicalRuntime_00483e4a:
    MOV EDI,dword ptr [ESP + 0xc8]
physicalRuntime_00483e51:
    MOV ECX,dword ptr [EBX + 0x1c4]
physicalRuntime_00483e57:
    INC EDX
physicalRuntime_00483e58:
    FLD dword ptr [EDI]
physicalRuntime_00483e5a:
    FMUL dword ptr [EAX + ECX*0x1 + 0x20]
physicalRuntime_00483e5e:
    FADD dword ptr [EDI + 0x24]
physicalRuntime_00483e61:
    FLD dword ptr [EDI + 0xc]
physicalRuntime_00483e64:
    FMUL dword ptr [EAX + ECX*0x1 + 0x24]
physicalRuntime_00483e68:
    FADDP ST(1), ST(0)
physicalRuntime_00483e6a:
    FLD dword ptr [EDI + 0x18]
physicalRuntime_00483e6d:
    FMUL dword ptr [EAX + ECX*0x1 + 0x28]
physicalRuntime_00483e71:
    FADDP ST(1), ST(0)
physicalRuntime_00483e73:
    FSTP dword ptr [ESP + 0xa8]
physicalRuntime_00483e7a:
    FLD dword ptr [EDI + 0x4]
physicalRuntime_00483e7d:
    FMUL dword ptr [EAX + ECX*0x1 + 0x20]
physicalRuntime_00483e81:
    FADD dword ptr [EDI + 0x28]
physicalRuntime_00483e84:
    FLD dword ptr [EDI + 0x10]
physicalRuntime_00483e87:
    FMUL dword ptr [EAX + ECX*0x1 + 0x24]
physicalRuntime_00483e8b:
    FADDP ST(1), ST(0)
physicalRuntime_00483e8d:
    FLD dword ptr [EDI + 0x1c]
physicalRuntime_00483e90:
    FMUL dword ptr [EAX + ECX*0x1 + 0x28]
physicalRuntime_00483e94:
    FADDP ST(1), ST(0)
physicalRuntime_00483e96:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_00483e9d:
    FLD dword ptr [EDI + 0x8]
physicalRuntime_00483ea0:
    FMUL dword ptr [EAX + ECX*0x1 + 0x20]
physicalRuntime_00483ea4:
    FADD dword ptr [EDI + 0x2c]
physicalRuntime_00483ea7:
    FLD dword ptr [EDI + 0x14]
physicalRuntime_00483eaa:
    FMUL dword ptr [EAX + ECX*0x1 + 0x24]
physicalRuntime_00483eae:
    FADDP ST(1), ST(0)
physicalRuntime_00483eb0:
    FLD dword ptr [EDI + 0x20]
physicalRuntime_00483eb3:
    FMUL dword ptr [EAX + ECX*0x1 + 0x28]
physicalRuntime_00483eb7:
    FADDP ST(1), ST(0)
physicalRuntime_00483eb9:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_00483ec0:
    MOV EBP,dword ptr [EBX + 0x1c4]
physicalRuntime_00483ec6:
    MOV ESI,dword ptr [ESP + 0xa8]
physicalRuntime_00483ecd:
    MOV dword ptr [EAX + EBP*0x1 + 0x20],ESI
physicalRuntime_00483ed1:
    MOV ECX,dword ptr [ESP + 0xac]
physicalRuntime_00483ed8:
    MOV dword ptr [EAX + EBP*0x1 + 0x24],ECX
physicalRuntime_00483edc:
    MOV ECX,dword ptr [ESP + 0xb0]
physicalRuntime_00483ee3:
    MOV dword ptr [EAX + EBP*0x1 + 0x28],ECX
physicalRuntime_00483ee7:
    MOV ECX,dword ptr [EBX + 0x1c4]
physicalRuntime_00483eed:
    MOV dword ptr [EAX + ECX*0x1 + 0x2c],ESI
physicalRuntime_00483ef1:
    MOV ESI,dword ptr [EAX + EBP*0x1 + 0x24]
physicalRuntime_00483ef5:
    MOV dword ptr [EAX + ECX*0x1 + 0x30],ESI
physicalRuntime_00483ef9:
    MOV EBP,dword ptr [EAX + EBP*0x1 + 0x28]
physicalRuntime_00483efd:
    MOV dword ptr [EAX + ECX*0x1 + 0x34],EBP
physicalRuntime_00483f01:
    ADD EAX,0x40
physicalRuntime_00483f04:
    CMP EDX,dword ptr [EBX + 0x1c0]
physicalRuntime_00483f0a:
    JL physicalRuntime_00483e51
physicalRuntime_00483f10:
    MOV EBP,dword ptr [ESP + 0xb4]
physicalRuntime_00483f17:
    XOR ESI,ESI
physicalRuntime_00483f19:
    CMP dword ptr [EBX + 0x1d0],0x0
physicalRuntime_00483f20:
    JLE physicalRuntime_00483fdb
physicalRuntime_00483f26:
    LEA ECX,[ESI + ESI*0x1]
physicalRuntime_00483f29:
    ADD ECX,ECX
physicalRuntime_00483f2b:
    ADD ECX,ECX
physicalRuntime_00483f2d:
    ADD ECX,ECX
physicalRuntime_00483f2f:
    MOV EDX,dword ptr [ESP + 0xc8]
physicalRuntime_00483f36:
    MOV EDI,dword ptr [EBX + 0x1d4]
physicalRuntime_00483f3c:
    INC ESI
physicalRuntime_00483f3d:
    FLD dword ptr [EDX]
physicalRuntime_00483f3f:
    FMUL dword ptr [ECX + EDI*0x1 + 0x4]
physicalRuntime_00483f43:
    FADD dword ptr [EDX + 0x24]
physicalRuntime_00483f46:
    FLD dword ptr [EDX + 0xc]
physicalRuntime_00483f49:
    FMUL dword ptr [ECX + EDI*0x1 + 0x8]
physicalRuntime_00483f4d:
    FADDP ST(1), ST(0)
physicalRuntime_00483f4f:
    FLD dword ptr [EDX + 0x18]
physicalRuntime_00483f52:
    FMUL dword ptr [ECX + EDI*0x1 + 0xc]
physicalRuntime_00483f56:
    FADDP ST(1), ST(0)
physicalRuntime_00483f58:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_00483f5f:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_00483f62:
    FMUL dword ptr [ECX + EDI*0x1 + 0x4]
physicalRuntime_00483f66:
    FADD dword ptr [EDX + 0x28]
physicalRuntime_00483f69:
    FLD dword ptr [EDX + 0x10]
physicalRuntime_00483f6c:
    FMUL dword ptr [ECX + EDI*0x1 + 0x8]
physicalRuntime_00483f70:
    FADDP ST(1), ST(0)
physicalRuntime_00483f72:
    FLD dword ptr [EDX + 0x1c]
physicalRuntime_00483f75:
    FMUL dword ptr [ECX + EDI*0x1 + 0xc]
physicalRuntime_00483f79:
    FADDP ST(1), ST(0)
physicalRuntime_00483f7b:
    FSTP dword ptr [ESP + 0xa0]
physicalRuntime_00483f82:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_00483f85:
    FMUL dword ptr [ECX + EDI*0x1 + 0x4]
physicalRuntime_00483f89:
    FADD dword ptr [EDX + 0x2c]
physicalRuntime_00483f8c:
    FLD dword ptr [EDX + 0x14]
physicalRuntime_00483f8f:
    FMUL dword ptr [ECX + EDI*0x1 + 0x8]
physicalRuntime_00483f93:
    FADDP ST(1), ST(0)
physicalRuntime_00483f95:
    FLD dword ptr [EDX + 0x20]
physicalRuntime_00483f98:
    FMUL dword ptr [ECX + EDI*0x1 + 0xc]
physicalRuntime_00483f9c:
    FADDP ST(1), ST(0)
physicalRuntime_00483f9e:
    FSTP dword ptr [ESP + 0xa4]
physicalRuntime_00483fa5:
    MOV EAX,dword ptr [EBX + 0x1d4]
physicalRuntime_00483fab:
    MOV EDI,dword ptr [ESP + 0x9c]
physicalRuntime_00483fb2:
    MOV dword ptr [ECX + EAX*0x1 + 0x4],EDI
physicalRuntime_00483fb6:
    MOV EDI,dword ptr [ESP + 0xa0]
physicalRuntime_00483fbd:
    MOV dword ptr [ECX + EAX*0x1 + 0x8],EDI
physicalRuntime_00483fc1:
    MOV EDI,dword ptr [ESP + 0xa4]
physicalRuntime_00483fc8:
    MOV dword ptr [ECX + EAX*0x1 + 0xc],EDI
physicalRuntime_00483fcc:
    ADD ECX,0x10
physicalRuntime_00483fcf:
    CMP ESI,dword ptr [EBX + 0x1d0]
physicalRuntime_00483fd5:
    JL physicalRuntime_00483f36
physicalRuntime_00483fdb:
    XOR ESI,ESI
physicalRuntime_00483fdd:
    CMP dword ptr [EBX + 0x1f0],0x0
physicalRuntime_00483fe4:
    JLE physicalRuntime_0048421c
physicalRuntime_00483fea:
    LEA EAX,[ESI + ESI*0x1]
physicalRuntime_00483fed:
    ADD EAX,EAX
physicalRuntime_00483fef:
    SUB EAX,ESI
physicalRuntime_00483ff1:
    LEA EDX,[ESI + EAX*0x4]
physicalRuntime_00483ff4:
    LEA ECX,[ESI + EDX*0x4]
physicalRuntime_00483ff7:
    ADD ECX,ECX
physicalRuntime_00483ff9:
    ADD ECX,ECX
physicalRuntime_00483ffb:
    ADD ECX,ECX
physicalRuntime_00483ffd:
    MOV EDX,dword ptr [ESP + 0xc8]
physicalRuntime_00484004:
    MOV EAX,dword ptr [EBX + 0x1f4]
physicalRuntime_0048400a:
    INC ESI
physicalRuntime_0048400b:
    FLD dword ptr [EDX]
physicalRuntime_0048400d:
    FLD ST(0)
physicalRuntime_0048400f:
    FLD dword ptr [ECX + EAX*0x1 + 0x40]
physicalRuntime_00484013:
    FMUL ST(1), ST(0)
physicalRuntime_00484015:
    FLD dword ptr [EDX + 0xc]
physicalRuntime_00484018:
    FLD ST(0)
physicalRuntime_0048401a:
    FLD dword ptr [ECX + EAX*0x1 + 0x44]
physicalRuntime_0048401e:
    FMUL ST(1), ST(0)
physicalRuntime_00484020:
    FXCH ST(1)
physicalRuntime_00484022:
    FADDP ST(4), ST(0)
physicalRuntime_00484024:
    FLD dword ptr [EDX + 0x18]
physicalRuntime_00484027:
    FLD ST(0)
physicalRuntime_00484029:
    FLD ST(1)
physicalRuntime_0048402b:
    FXCH ST(1)
physicalRuntime_0048402d:
    FMUL dword ptr [ECX + EAX*0x1 + 0x48]
physicalRuntime_00484031:
    FADDP ST(6), ST(0)
physicalRuntime_00484033:
    FLD ST(3)
physicalRuntime_00484035:
    FXCH ST(6)
physicalRuntime_00484037:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_0048403b:
    FLD ST(6)
physicalRuntime_0048403d:
    MOV EDI,dword ptr [ESP + 0x6c]
physicalRuntime_00484041:
    FMUL dword ptr [ECX + EAX*0x1 + 0x4c]
physicalRuntime_00484045:
    FXCH ST(6)
physicalRuntime_00484047:
    FMUL dword ptr [ECX + EAX*0x1 + 0x50]
physicalRuntime_0048404b:
    FADDP ST(6), ST(0)
physicalRuntime_0048404d:
    FLD ST(1)
physicalRuntime_0048404f:
    FMUL dword ptr [ECX + EAX*0x1 + 0x54]
physicalRuntime_00484053:
    FADDP ST(6), ST(0)
physicalRuntime_00484055:
    FLD ST(6)
physicalRuntime_00484057:
    FXCH ST(6)
physicalRuntime_00484059:
    FSTP dword ptr [ESP + 0x78]
physicalRuntime_0048405d:
    FLD ST(3)
physicalRuntime_0048405f:
    FXCH ST(6)
physicalRuntime_00484061:
    FMUL dword ptr [ECX + EAX*0x1 + 0x58]
physicalRuntime_00484065:
    FXCH ST(6)
physicalRuntime_00484067:
    FMUL dword ptr [ECX + EAX*0x1 + 0x5c]
physicalRuntime_0048406b:
    FADDP ST(6), ST(0)
physicalRuntime_0048406d:
    FLD dword ptr [ECX + EAX*0x1 + 0x60]
physicalRuntime_00484071:
    FMUL ST(1), ST(0)
physicalRuntime_00484073:
    FXCH ST(1)
physicalRuntime_00484075:
    FADDP ST(6), ST(0)
physicalRuntime_00484077:
    FXCH ST(5)
physicalRuntime_00484079:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_00484080:
    FLD dword ptr [ECX + EAX*0x1 + 0x64]
physicalRuntime_00484084:
    FMUL ST(6), ST(0)
physicalRuntime_00484086:
    FXCH ST(6)
physicalRuntime_00484088:
    FADD dword ptr [EDX + 0x24]
physicalRuntime_0048408b:
    FXCH ST(3)
physicalRuntime_0048408d:
    FMUL dword ptr [ECX + EAX*0x1 + 0x68]
physicalRuntime_00484091:
    FADDP ST(3), ST(0)
physicalRuntime_00484093:
    FMUL dword ptr [ECX + EAX*0x1 + 0x6c]
physicalRuntime_00484097:
    FADDP ST(2), ST(0)
physicalRuntime_00484099:
    FXCH ST(1)
physicalRuntime_0048409b:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_004840a2:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_004840a5:
    FLD ST(0)
physicalRuntime_004840a7:
    FMULP ST(3), ST(0)
physicalRuntime_004840a9:
    FLD dword ptr [EDX + 0x10]
physicalRuntime_004840ac:
    FLD ST(0)
physicalRuntime_004840ae:
    FMULP ST(3), ST(0)
physicalRuntime_004840b0:
    FXCH ST(2)
physicalRuntime_004840b2:
    FADDP ST(3), ST(0)
physicalRuntime_004840b4:
    FLD ST(1)
physicalRuntime_004840b6:
    FLD dword ptr [EDX + 0x1c]
physicalRuntime_004840b9:
    FLD ST(0)
physicalRuntime_004840bb:
    FMUL dword ptr [ECX + EAX*0x1 + 0x48]
physicalRuntime_004840bf:
    FADDP ST(5), ST(0)
physicalRuntime_004840c1:
    FLD ST(3)
physicalRuntime_004840c3:
    FXCH ST(5)
physicalRuntime_004840c5:
    FSTP dword ptr [ESP + 0x70]
physicalRuntime_004840c9:
    FLD ST(2)
physicalRuntime_004840cb:
    FMUL dword ptr [ECX + EAX*0x1 + 0x4c]
physicalRuntime_004840cf:
    FXCH ST(5)
physicalRuntime_004840d1:
    FMUL dword ptr [ECX + EAX*0x1 + 0x50]
physicalRuntime_004840d5:
    FADDP ST(5), ST(0)
physicalRuntime_004840d7:
    FLD ST(0)
physicalRuntime_004840d9:
    FMUL dword ptr [ECX + EAX*0x1 + 0x54]
physicalRuntime_004840dd:
    FADDP ST(5), ST(0)
physicalRuntime_004840df:
    FLD ST(2)
physicalRuntime_004840e1:
    FXCH ST(5)
physicalRuntime_004840e3:
    FSTP dword ptr [ESP + 0x7c]
physicalRuntime_004840e7:
    FXCH ST(2)
physicalRuntime_004840e9:
    FMUL st(0), ST(6)
physicalRuntime_004840eb:
    FXCH ST(4)
physicalRuntime_004840ed:
    FMUL dword ptr [ECX + EAX*0x1 + 0x58]
physicalRuntime_004840f1:
    FLD dword ptr [ECX + EAX*0x1 + 0x5c]
physicalRuntime_004840f5:
    FMUL ST(2), ST(0)
physicalRuntime_004840f7:
    FXCH ST(2)
physicalRuntime_004840f9:
    FADDP ST(1), ST(0)
physicalRuntime_004840fb:
    FLD ST(2)
physicalRuntime_004840fd:
    FMUL st(0), ST(6)
physicalRuntime_004840ff:
    FADDP ST(1), ST(0)
physicalRuntime_00484101:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_00484108:
    FXCH ST(3)
physicalRuntime_0048410a:
    FADD dword ptr [EDX + 0x28]
physicalRuntime_0048410d:
    FXCH ST(2)
physicalRuntime_0048410f:
    FMUL dword ptr [ECX + EAX*0x1 + 0x68]
physicalRuntime_00484113:
    FADDP ST(2), ST(0)
physicalRuntime_00484115:
    FMUL dword ptr [ECX + EAX*0x1 + 0x6c]
physicalRuntime_00484119:
    FADDP ST(1), ST(0)
physicalRuntime_0048411b:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_00484122:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_00484125:
    FLD dword ptr [EDX + 0x14]
physicalRuntime_00484128:
    FMUL ST(2), ST(0)
physicalRuntime_0048412a:
    FLD dword ptr [ECX + EAX*0x1 + 0x40]
physicalRuntime_0048412e:
    FMUL st(0), ST(2)
physicalRuntime_00484130:
    FLD dword ptr [ECX + EAX*0x1 + 0x44]
physicalRuntime_00484134:
    FMUL st(0), ST(2)
physicalRuntime_00484136:
    FADDP ST(1), ST(0)
physicalRuntime_00484138:
    FLD dword ptr [EDX + 0x20]
physicalRuntime_0048413b:
    FMUL ST(5), ST(0)
physicalRuntime_0048413d:
    FLD dword ptr [ECX + EAX*0x1 + 0x48]
physicalRuntime_00484141:
    FMUL st(0), ST(1)
physicalRuntime_00484143:
    FADDP ST(2), ST(0)
physicalRuntime_00484145:
    FXCH ST(1)
physicalRuntime_00484147:
    FSTP dword ptr [ESP + 0x74]
physicalRuntime_0048414b:
    FLD dword ptr [ECX + EAX*0x1 + 0x4c]
physicalRuntime_0048414f:
    FMUL st(0), ST(3)
physicalRuntime_00484151:
    FLD dword ptr [ECX + EAX*0x1 + 0x50]
physicalRuntime_00484155:
    FMUL st(0), ST(3)
physicalRuntime_00484157:
    FADDP ST(1), ST(0)
physicalRuntime_00484159:
    FLD dword ptr [ECX + EAX*0x1 + 0x54]
physicalRuntime_0048415d:
    FMUL st(0), ST(2)
physicalRuntime_0048415f:
    FADDP ST(1), ST(0)
physicalRuntime_00484161:
    FSTP dword ptr [ESP + 0x80]
physicalRuntime_00484168:
    FLD dword ptr [ECX + EAX*0x1 + 0x58]
physicalRuntime_0048416c:
    FMUL st(0), ST(3)
physicalRuntime_0048416e:
    FADDP ST(4), ST(0)
physicalRuntime_00484170:
    FXCH ST(4)
physicalRuntime_00484172:
    FADDP ST(3), ST(0)
physicalRuntime_00484174:
    FXCH ST(2)
physicalRuntime_00484176:
    FSTP dword ptr [ESP + 0x8c]
physicalRuntime_0048417d:
    FMULP ST(3), ST(0)
physicalRuntime_0048417f:
    FXCH ST(2)
physicalRuntime_00484181:
    FADD dword ptr [EDX + 0x2c]
physicalRuntime_00484184:
    FXCH ST(2)
physicalRuntime_00484186:
    FMUL dword ptr [ECX + EAX*0x1 + 0x68]
physicalRuntime_0048418a:
    FADDP ST(2), ST(0)
physicalRuntime_0048418c:
    FMUL dword ptr [ECX + EAX*0x1 + 0x6c]
physicalRuntime_00484190:
    FADDP ST(1), ST(0)
physicalRuntime_00484192:
    FSTP dword ptr [ESP + 0x98]
physicalRuntime_00484199:
    MOV dword ptr [ECX + EAX*0x1 + 0x40],EDI
physicalRuntime_0048419d:
    MOV EDI,dword ptr [ESP + 0x70]
physicalRuntime_004841a1:
    MOV dword ptr [ECX + EAX*0x1 + 0x44],EDI
physicalRuntime_004841a5:
    MOV EDI,dword ptr [ESP + 0x74]
physicalRuntime_004841a9:
    MOV dword ptr [ECX + EAX*0x1 + 0x48],EDI
physicalRuntime_004841ad:
    MOV EDI,dword ptr [ESP + 0x78]
physicalRuntime_004841b1:
    MOV dword ptr [ECX + EAX*0x1 + 0x4c],EDI
physicalRuntime_004841b5:
    MOV EDI,dword ptr [ESP + 0x7c]
physicalRuntime_004841b9:
    MOV dword ptr [ECX + EAX*0x1 + 0x50],EDI
physicalRuntime_004841bd:
    MOV EDI,dword ptr [ESP + 0x80]
physicalRuntime_004841c4:
    MOV dword ptr [ECX + EAX*0x1 + 0x54],EDI
physicalRuntime_004841c8:
    MOV EDI,dword ptr [ESP + 0x84]
physicalRuntime_004841cf:
    MOV dword ptr [ECX + EAX*0x1 + 0x58],EDI
physicalRuntime_004841d3:
    MOV EDI,dword ptr [ESP + 0x88]
physicalRuntime_004841da:
    MOV dword ptr [ECX + EAX*0x1 + 0x5c],EDI
physicalRuntime_004841de:
    MOV EDI,dword ptr [ESP + 0x8c]
physicalRuntime_004841e5:
    MOV dword ptr [ECX + EAX*0x1 + 0x60],EDI
physicalRuntime_004841e9:
    MOV EDI,dword ptr [ESP + 0x90]
physicalRuntime_004841f0:
    MOV dword ptr [ECX + EAX*0x1 + 0x64],EDI
physicalRuntime_004841f4:
    MOV EDI,dword ptr [ESP + 0x94]
physicalRuntime_004841fb:
    MOV dword ptr [ECX + EAX*0x1 + 0x68],EDI
physicalRuntime_004841ff:
    MOV EDI,dword ptr [ESP + 0x98]
physicalRuntime_00484206:
    MOV dword ptr [ECX + EAX*0x1 + 0x6c],EDI
physicalRuntime_0048420a:
    ADD ECX,0x1a8
physicalRuntime_00484210:
    CMP ESI,dword ptr [EBX + 0x1f0]
physicalRuntime_00484216:
    JL physicalRuntime_00484004
physicalRuntime_0048421c:
    MOV ECX,EBX
physicalRuntime_0048421e:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_00484223:
    MOV ESI,EAX
physicalRuntime_00484225:
    LEA EDX,[ESP + 0x3c]
physicalRuntime_00484229:
    MOV ECX,ESI
physicalRuntime_0048422b:
    PUSH dword ptr [EBX + 0x1c4]
physicalRuntime_00484231:
    PUSH EDX
physicalRuntime_00484232:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_00484237:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_0048423b:
    FLD ST(0)
physicalRuntime_0048423d:
    FLD dword ptr [ESI + 0xa8]
physicalRuntime_00484243:
    FMUL ST(1), ST(0)
physicalRuntime_00484245:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_00484249:
    FLD ST(0)
physicalRuntime_0048424b:
    FLD dword ptr [ESI + 0xac]
physicalRuntime_00484251:
    FMUL ST(1), ST(0)
physicalRuntime_00484253:
    FXCH ST(1)
physicalRuntime_00484255:
    FADDP ST(4), ST(0)
physicalRuntime_00484257:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_0048425b:
    FLD ST(0)
physicalRuntime_0048425d:
    FLD ST(1)
physicalRuntime_0048425f:
    FXCH ST(1)
physicalRuntime_00484261:
    FMUL dword ptr [ESI + 0xb0]
physicalRuntime_00484267:
    FADDP ST(6), ST(0)
physicalRuntime_00484269:
    FLD ST(3)
physicalRuntime_0048426b:
    FXCH ST(6)
physicalRuntime_0048426d:
    FSTP dword ptr [ESP]
physicalRuntime_00484270:
    FLD ST(6)
physicalRuntime_00484272:
    FMUL dword ptr [ESI + 0xb4]
physicalRuntime_00484278:
    FXCH ST(6)
physicalRuntime_0048427a:
    FMUL dword ptr [ESI + 0xb8]
physicalRuntime_00484280:
    FADDP ST(6), ST(0)
physicalRuntime_00484282:
    FLD ST(1)
physicalRuntime_00484284:
    FMUL dword ptr [ESI + 0xbc]
physicalRuntime_0048428a:
    FADDP ST(6), ST(0)
physicalRuntime_0048428c:
    FLD ST(6)
physicalRuntime_0048428e:
    FXCH ST(6)
physicalRuntime_00484290:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_00484294:
    FLD ST(3)
physicalRuntime_00484296:
    FXCH ST(6)
physicalRuntime_00484298:
    FMUL dword ptr [ESI + 0xc0]
physicalRuntime_0048429e:
    FXCH ST(6)
physicalRuntime_004842a0:
    FMUL dword ptr [ESI + 0xc4]
physicalRuntime_004842a6:
    FADDP ST(6), ST(0)
physicalRuntime_004842a8:
    FLD dword ptr [ESI + 0xc8]
physicalRuntime_004842ae:
    FMUL ST(1), ST(0)
physicalRuntime_004842b0:
    FXCH ST(1)
physicalRuntime_004842b2:
    FADDP ST(6), ST(0)
physicalRuntime_004842b4:
    FXCH ST(5)
physicalRuntime_004842b6:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004842ba:
    FLD dword ptr [ESI + 0xcc]
physicalRuntime_004842c0:
    FMUL ST(6), ST(0)
physicalRuntime_004842c2:
    FXCH ST(6)
physicalRuntime_004842c4:
    FADD dword ptr [ESP + 0x60]
physicalRuntime_004842c8:
    FXCH ST(3)
physicalRuntime_004842ca:
    FMUL dword ptr [ESI + 0xd0]
physicalRuntime_004842d0:
    FADDP ST(3), ST(0)
physicalRuntime_004842d2:
    FMUL dword ptr [ESI + 0xd4]
physicalRuntime_004842d8:
    FADDP ST(2), ST(0)
physicalRuntime_004842da:
    FXCH ST(1)
physicalRuntime_004842dc:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_004842e0:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_004842e4:
    FLD ST(0)
physicalRuntime_004842e6:
    FMULP ST(3), ST(0)
physicalRuntime_004842e8:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_004842ec:
    FLD ST(0)
physicalRuntime_004842ee:
    FMULP ST(3), ST(0)
physicalRuntime_004842f0:
    FXCH ST(2)
physicalRuntime_004842f2:
    FADDP ST(3), ST(0)
physicalRuntime_004842f4:
    FLD ST(1)
physicalRuntime_004842f6:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004842fa:
    FLD ST(0)
physicalRuntime_004842fc:
    FMUL dword ptr [ESI + 0xb0]
physicalRuntime_00484302:
    FADDP ST(5), ST(0)
physicalRuntime_00484304:
    FLD ST(3)
physicalRuntime_00484306:
    FXCH ST(5)
physicalRuntime_00484308:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0048430c:
    FLD ST(2)
physicalRuntime_0048430e:
    FMUL dword ptr [ESI + 0xb4]
physicalRuntime_00484314:
    FXCH ST(5)
physicalRuntime_00484316:
    FMUL dword ptr [ESI + 0xb8]
physicalRuntime_0048431c:
    FADDP ST(5), ST(0)
physicalRuntime_0048431e:
    FLD ST(0)
physicalRuntime_00484320:
    FMUL dword ptr [ESI + 0xbc]
physicalRuntime_00484326:
    FADDP ST(5), ST(0)
physicalRuntime_00484328:
    FLD ST(2)
physicalRuntime_0048432a:
    FXCH ST(5)
physicalRuntime_0048432c:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_00484330:
    FXCH ST(2)
physicalRuntime_00484332:
    FMUL st(0), ST(6)
physicalRuntime_00484334:
    FXCH ST(4)
physicalRuntime_00484336:
    FMUL dword ptr [ESI + 0xc0]
physicalRuntime_0048433c:
    FLD dword ptr [ESI + 0xc4]
physicalRuntime_00484342:
    FMUL ST(2), ST(0)
physicalRuntime_00484344:
    FXCH ST(2)
physicalRuntime_00484346:
    FADDP ST(1), ST(0)
physicalRuntime_00484348:
    FLD ST(2)
physicalRuntime_0048434a:
    FMUL st(0), ST(6)
physicalRuntime_0048434c:
    FADDP ST(1), ST(0)
physicalRuntime_0048434e:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_00484352:
    FXCH ST(3)
physicalRuntime_00484354:
    FADD dword ptr [ESP + 0x64]
physicalRuntime_00484358:
    FXCH ST(2)
physicalRuntime_0048435a:
    FMUL dword ptr [ESI + 0xd0]
physicalRuntime_00484360:
    FADDP ST(2), ST(0)
physicalRuntime_00484362:
    FMUL dword ptr [ESI + 0xd4]
physicalRuntime_00484368:
    FADDP ST(1), ST(0)
physicalRuntime_0048436a:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0048436e:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_00484372:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_00484376:
    FMUL ST(2), ST(0)
physicalRuntime_00484378:
    FLD dword ptr [ESI + 0xa8]
physicalRuntime_0048437e:
    FMUL st(0), ST(2)
physicalRuntime_00484380:
    FLD dword ptr [ESI + 0xac]
physicalRuntime_00484386:
    FMUL st(0), ST(2)
physicalRuntime_00484388:
    FADDP ST(1), ST(0)
physicalRuntime_0048438a:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_0048438e:
    FMUL ST(5), ST(0)
physicalRuntime_00484390:
    FLD dword ptr [ESI + 0xb0]
physicalRuntime_00484396:
    FMUL st(0), ST(1)
physicalRuntime_00484398:
    FADDP ST(2), ST(0)
physicalRuntime_0048439a:
    FXCH ST(1)
physicalRuntime_0048439c:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_004843a0:
    FLD dword ptr [ESI + 0xb4]
physicalRuntime_004843a6:
    FMUL st(0), ST(3)
physicalRuntime_004843a8:
    FLD dword ptr [ESI + 0xb8]
physicalRuntime_004843ae:
    FMUL st(0), ST(3)
physicalRuntime_004843b0:
    FADDP ST(1), ST(0)
physicalRuntime_004843b2:
    FLD dword ptr [ESI + 0xbc]
physicalRuntime_004843b8:
    FMUL st(0), ST(2)
physicalRuntime_004843ba:
    FADDP ST(1), ST(0)
physicalRuntime_004843bc:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004843c0:
    FLD dword ptr [ESI + 0xc0]
physicalRuntime_004843c6:
    FMUL st(0), ST(3)
physicalRuntime_004843c8:
    FADDP ST(4), ST(0)
physicalRuntime_004843ca:
    FXCH ST(4)
physicalRuntime_004843cc:
    FADDP ST(3), ST(0)
physicalRuntime_004843ce:
    FXCH ST(2)
physicalRuntime_004843d0:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004843d4:
    FMULP ST(3), ST(0)
physicalRuntime_004843d6:
    FXCH ST(2)
physicalRuntime_004843d8:
    FADD dword ptr [ESP + 0x68]
physicalRuntime_004843dc:
    FXCH ST(2)
physicalRuntime_004843de:
    FMUL dword ptr [ESI + 0xd0]
physicalRuntime_004843e4:
    FADDP ST(2), ST(0)
physicalRuntime_004843e6:
    FMUL dword ptr [ESI + 0xd4]
physicalRuntime_004843ec:
    FADDP ST(1), ST(0)
physicalRuntime_004843ee:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_004843f2:
    MOV EAX,dword ptr [ESP]
physicalRuntime_004843f5:
    MOV EDX,dword ptr [ESP + 0x4]
physicalRuntime_004843f9:
    MOV ESI,dword ptr [ESP + 0x8]
physicalRuntime_004843fd:
    MOV dword ptr [ESP + 0x3c],EAX
physicalRuntime_00484401:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_00484405:
    MOV dword ptr [ESP + 0x40],EDX
physicalRuntime_00484409:
    MOV dword ptr [ESP + 0x44],ESI
physicalRuntime_0048440d:
    MOV dword ptr [ESP + 0x48],EAX
physicalRuntime_00484411:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_00484415:
    MOV dword ptr [ESP + 0x4c],EAX
physicalRuntime_00484419:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_0048441d:
    MOV dword ptr [ESP + 0x50],EAX
physicalRuntime_00484421:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_00484425:
    MOV dword ptr [ESP + 0x54],EAX
physicalRuntime_00484429:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_0048442d:
    MOV dword ptr [ESP + 0x58],EAX
physicalRuntime_00484431:
    MOV EAX,dword ptr [ESP + 0x20]
physicalRuntime_00484435:
    MOV dword ptr [ESP + 0x5c],EAX
physicalRuntime_00484439:
    MOV EAX,dword ptr [ESP + 0x24]
physicalRuntime_0048443d:
    MOV dword ptr [ESP + 0x60],EAX
physicalRuntime_00484441:
    MOV EAX,dword ptr [ESP + 0x28]
physicalRuntime_00484445:
    MOV dword ptr [ESP + 0x64],EAX
physicalRuntime_00484449:
    MOV EAX,dword ptr [ESP + 0x2c]
physicalRuntime_0048444d:
    MOV dword ptr [ESP + 0x68],EAX
physicalRuntime_00484451:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_00484455:
    FMUL dword ptr [EBX + 0x198]
physicalRuntime_0048445b:
    FADD dword ptr [ESP + 0x60]
physicalRuntime_0048445f:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_00484463:
    FMUL dword ptr [EBX + 0x19c]
physicalRuntime_00484469:
    FADDP ST(1), ST(0)
physicalRuntime_0048446b:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_0048446f:
    FMUL dword ptr [EBX + 0x1a0]
physicalRuntime_00484475:
    FADDP ST(1), ST(0)
physicalRuntime_00484477:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_0048447b:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_0048447f:
    FMUL dword ptr [EBX + 0x198]
physicalRuntime_00484485:
    FADD dword ptr [ESP + 0x64]
physicalRuntime_00484489:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_0048448d:
    FMUL dword ptr [EBX + 0x19c]
physicalRuntime_00484493:
    FADDP ST(1), ST(0)
physicalRuntime_00484495:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_00484499:
    FMUL dword ptr [EBX + 0x1a0]
physicalRuntime_0048449f:
    FADDP ST(1), ST(0)
physicalRuntime_004844a1:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_004844a5:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_004844a9:
    FMUL dword ptr [EBX + 0x198]
physicalRuntime_004844af:
    FADD dword ptr [ESP + 0x68]
physicalRuntime_004844b3:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_004844b7:
    FMUL dword ptr [EBX + 0x19c]
physicalRuntime_004844bd:
    FADDP ST(1), ST(0)
physicalRuntime_004844bf:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_004844c3:
    FMUL dword ptr [EBX + 0x1a0]
physicalRuntime_004844c9:
    FADDP ST(1), ST(0)
physicalRuntime_004844cb:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_004844cf:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_004844d3:
    MOV dword ptr [EBX + 0x180],EAX
physicalRuntime_004844d9:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_004844dd:
    MOV dword ptr [EBX + 0x184],EDX
physicalRuntime_004844e3:
    MOV ESI,dword ptr [ESP + 0x38]
physicalRuntime_004844e7:
    MOV dword ptr [EBX + 0x188],ESI
physicalRuntime_004844ed:
    ADD ESP,0xb8
physicalRuntime_004844f3:
    POP EBX
physicalRuntime_004844f4:
    POP ESI
physicalRuntime_004844f5:
    POP EDI
physicalRuntime_004844f6:
    RET 0x4
