//Complete original004a0efc; recovery\native\output\garage_physical_lifecycle_tables\function_004a0efc.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a0efc:
    PUSH EDI
physicalRuntime_004a0efd:
    PUSH ESI
physicalRuntime_004a0efe:
    PUSH EBP
physicalRuntime_004a0eff:
    PUSH EBX
physicalRuntime_004a0f00:
    SUB ESP,0x1a4
physicalRuntime_004a0f06:
    MOV EDI,ECX
physicalRuntime_004a0f08:
    MOV ECX,dword ptr [EDI + 0x11c]
physicalRuntime_004a0f0e:
    TEST ECX,ECX
physicalRuntime_004a0f10:
    JZ physicalRuntime_004a0f2b
physicalRuntime_004a0f12:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a0f14:
    PUSH 0x434364eb
physicalRuntime_004a0f19:
    CALL dword ptr [EAX + 0xc]
physicalRuntime_004a0f1c:
    MOVZX EAX,AL
physicalRuntime_004a0f1f:
    TEST EAX,EAX
physicalRuntime_004a0f21:
    MOV EBX,0x0
physicalRuntime_004a0f26:
    SETZ BL
physicalRuntime_004a0f29:
    JMP physicalRuntime_004a0f2d
physicalRuntime_004a0f2b:
    XOR EBX,EBX
physicalRuntime_004a0f2d:
    MOV EAX,dword ptr [ESP + 0x1b8]
physicalRuntime_004a0f34:
    MOV EAX,dword ptr [EAX + 0xe4]
physicalRuntime_004a0f3a:
    TEST EAX,EAX
physicalRuntime_004a0f3c:
    JL physicalRuntime_004a1fbf
physicalRuntime_004a0f42:
    LEA EBP,[EAX + EAX*0x4]
physicalRuntime_004a0f45:
    ADD EBP,EBP
physicalRuntime_004a0f47:
    ADD EBP,EBP
physicalRuntime_004a0f49:
    LEA ESI,[EBP + EBP*0x1]
physicalRuntime_004a0f4d:
    ADD ESI,ESI
physicalRuntime_004a0f4f:
    ADD ESI,ESI
physicalRuntime_004a0f51:
    ADD ESI,ESI
physicalRuntime_004a0f53:
    SUB ESI,EBP
physicalRuntime_004a0f55:
    MOV EBP,dword ptr [EDI + 0x4bc]
physicalRuntime_004a0f5b:
    LEA EAX,[EBP + ESI*0x1]
physicalRuntime_004a0f5f:
    XOR EDX,EDX
physicalRuntime_004a0f61:
    FLD dword ptr [EAX + 0xcc]
physicalRuntime_004a0f67:
    MOV dword ptr [ESP + 0x174],EDX
physicalRuntime_004a0f6e:
    MOV dword ptr [ESP + 0x178],EDX
physicalRuntime_004a0f75:
    MOV dword ptr [ESP + 0x17c],EDX
physicalRuntime_004a0f7c:
    MOV dword ptr [ESP + 0x180],EDX
physicalRuntime_004a0f83:
    MOV dword ptr [ESP + 0x184],EDX
physicalRuntime_004a0f8a:
    MOV dword ptr [ESP + 0x188],EDX
physicalRuntime_004a0f91:
    MOV dword ptr [ESP + 0x18c],EDX
physicalRuntime_004a0f98:
    MOV dword ptr [ESP + 0x190],EDX
physicalRuntime_004a0f9f:
    MOV dword ptr [ESP + 0x194],EDX
physicalRuntime_004a0fa6:
    MOV dword ptr [ESP + 0x198],EDX
physicalRuntime_004a0fad:
    MOV dword ptr [ESP + 0x19c],EDX
physicalRuntime_004a0fb4:
    MOV dword ptr [ESP + 0x1a0],EDX
physicalRuntime_004a0fbb:
    MOV EDX,0x3f800000
physicalRuntime_004a0fc0:
    MOV dword ptr [ESP + 0x194],EDX
physicalRuntime_004a0fc7:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a0fcd:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a0fd3:
    FXCH ST(2)
physicalRuntime_004a0fd5:
    FCOM dword ptr [physicalRuntimeConstant008fafa0]
physicalRuntime_004a0fdb:
    FNSTSW AX
physicalRuntime_004a0fdd:
    SAHF
physicalRuntime_004a0fde:
    JZ physicalRuntime_004a2047
physicalRuntime_004a0fe4:
    FSTP ST(2)
physicalRuntime_004a0fe6:
    FSTP ST(0)
physicalRuntime_004a0fe8:
    FSINCOS
physicalRuntime_004a0fea:
    FLD ST(0)
physicalRuntime_004a0fec:
    FLD ST(2)
physicalRuntime_004a0fee:
    FXCH ST(2)
physicalRuntime_004a0ff0:
    FST dword ptr [ESP + 0x184]
physicalRuntime_004a0ff7:
    FXCH ST(2)
physicalRuntime_004a0ff9:
    FCHS
physicalRuntime_004a0ffb:
    FXCH ST(2)
physicalRuntime_004a0ffd:
    FST dword ptr [ESP + 0x174]
physicalRuntime_004a1004:
    FXCH ST(3)
physicalRuntime_004a1006:
    FST dword ptr [ESP + 0x180]
physicalRuntime_004a100d:
    FXCH ST(2)
physicalRuntime_004a100f:
    FST dword ptr [ESP + 0x28]
physicalRuntime_004a1013:
    FSTP dword ptr [ESP + 0x178]
physicalRuntime_004a101a:
    FXCH ST(1)
physicalRuntime_004a101c:
    FST dword ptr [ESP + 0x24]
physicalRuntime_004a1020:
    MOV EAX,dword ptr [ESP + 0x1b8]
physicalRuntime_004a1027:
    FXCH ST(2)
physicalRuntime_004a1029:
    FST dword ptr [ESP + 0x20]
physicalRuntime_004a102d:
    FXCH ST(1)
physicalRuntime_004a102f:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_004a1033:
    FLD dword ptr [EAX + 0x40]
physicalRuntime_004a1036:
    FMUL ST(1), ST(0)
physicalRuntime_004a1038:
    FLD dword ptr [EAX + 0x4c]
physicalRuntime_004a103b:
    FMUL ST(3), ST(0)
physicalRuntime_004a103d:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004a1041:
    FMUL st(0), ST(1)
physicalRuntime_004a1043:
    FADDP ST(3), ST(0)
physicalRuntime_004a1045:
    FLD dword ptr [EAX + 0x58]
physicalRuntime_004a1048:
    FLD ST(0)
physicalRuntime_004a104a:
    FLD dword ptr [ESP + 0x17c]
physicalRuntime_004a1051:
    FMUL ST(1), ST(0)
physicalRuntime_004a1053:
    FXCH ST(1)
physicalRuntime_004a1055:
    FADDP ST(5), ST(0)
physicalRuntime_004a1057:
    FXCH ST(4)
physicalRuntime_004a1059:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004a105d:
    FLD ST(5)
physicalRuntime_004a105f:
    FMUL st(0), ST(3)
physicalRuntime_004a1061:
    FADDP ST(5), ST(0)
physicalRuntime_004a1063:
    FLD ST(0)
physicalRuntime_004a1065:
    FLD ST(2)
physicalRuntime_004a1067:
    FXCH ST(1)
physicalRuntime_004a1069:
    FMUL dword ptr [ESP + 0x188]
physicalRuntime_004a1070:
    FADDP ST(6), ST(0)
physicalRuntime_004a1072:
    FLD ST(3)
physicalRuntime_004a1074:
    FXCH ST(6)
physicalRuntime_004a1076:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004a107a:
    FXCH ST(5)
physicalRuntime_004a107c:
    FMUL dword ptr [ESP + 0x18c]
physicalRuntime_004a1083:
    FLD dword ptr [ESP + 0x190]
physicalRuntime_004a108a:
    FMUL ST(6), ST(0)
physicalRuntime_004a108c:
    FXCH ST(6)
physicalRuntime_004a108e:
    FADDP ST(1), ST(0)
physicalRuntime_004a1090:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a1096:
    FMUL st(0), ST(2)
physicalRuntime_004a1098:
    FADDP ST(1), ST(0)
physicalRuntime_004a109a:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004a109e:
    FXCH ST(2)
physicalRuntime_004a10a0:
    FMUL dword ptr [ESP + 0x198]
physicalRuntime_004a10a7:
    FADD dword ptr [EAX + 0x64]
physicalRuntime_004a10aa:
    FXCH ST(1)
physicalRuntime_004a10ac:
    FMUL dword ptr [ESP + 0x19c]
physicalRuntime_004a10b3:
    FADDP ST(1), ST(0)
physicalRuntime_004a10b5:
    FXCH ST(1)
physicalRuntime_004a10b7:
    FMUL dword ptr [ESP + 0x1a0]
physicalRuntime_004a10be:
    FADDP ST(1), ST(0)
physicalRuntime_004a10c0:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_004a10c4:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004a10c8:
    FLD dword ptr [EAX + 0x44]
physicalRuntime_004a10cb:
    FMUL ST(1), ST(0)
physicalRuntime_004a10cd:
    FMUL ST(4), ST(0)
physicalRuntime_004a10cf:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004a10d3:
    FLD dword ptr [EAX + 0x50]
physicalRuntime_004a10d6:
    FMUL ST(1), ST(0)
physicalRuntime_004a10d8:
    FXCH ST(1)
physicalRuntime_004a10da:
    FADDP ST(3), ST(0)
physicalRuntime_004a10dc:
    FLD dword ptr [EAX + 0x5c]
physicalRuntime_004a10df:
    FLD ST(0)
physicalRuntime_004a10e1:
    FMUL st(0), ST(5)
physicalRuntime_004a10e3:
    FADDP ST(4), ST(0)
physicalRuntime_004a10e5:
    FLD ST(0)
physicalRuntime_004a10e7:
    FXCH ST(4)
physicalRuntime_004a10e9:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_004a10ed:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004a10f1:
    FMUL st(0), ST(2)
physicalRuntime_004a10f3:
    FADDP ST(7), ST(0)
physicalRuntime_004a10f5:
    FLD dword ptr [ESP + 0x188]
physicalRuntime_004a10fc:
    FMUL ST(4), ST(0)
physicalRuntime_004a10fe:
    FXCH ST(4)
physicalRuntime_004a1100:
    FADDP ST(7), ST(0)
physicalRuntime_004a1102:
    FXCH ST(6)
physicalRuntime_004a1104:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004a1108:
    FLD ST(1)
physicalRuntime_004a110a:
    FLD ST(1)
physicalRuntime_004a110c:
    FXCH ST(1)
physicalRuntime_004a110e:
    FMUL dword ptr [ESP + 0x18c]
physicalRuntime_004a1115:
    FXCH ST(1)
physicalRuntime_004a1117:
    FMUL st(0), ST(6)
physicalRuntime_004a1119:
    FADDP ST(1), ST(0)
physicalRuntime_004a111b:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a1121:
    FMUL st(0), ST(7)
physicalRuntime_004a1123:
    FADDP ST(1), ST(0)
physicalRuntime_004a1125:
    FSTP dword ptr [ESP]
physicalRuntime_004a1128:
    FLD dword ptr [ESP + 0x198]
physicalRuntime_004a112f:
    FMUL ST(2), ST(0)
physicalRuntime_004a1131:
    FXCH ST(2)
physicalRuntime_004a1133:
    FADD dword ptr [EAX + 0x68]
physicalRuntime_004a1136:
    FXCH ST(1)
physicalRuntime_004a1138:
    FMUL dword ptr [ESP + 0x19c]
physicalRuntime_004a113f:
    FADDP ST(1), ST(0)
physicalRuntime_004a1141:
    FXCH ST(5)
physicalRuntime_004a1143:
    FMUL dword ptr [ESP + 0x1a0]
physicalRuntime_004a114a:
    FADDP ST(5), ST(0)
physicalRuntime_004a114c:
    FXCH ST(4)
physicalRuntime_004a114e:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_004a1152:
    FLD dword ptr [EAX + 0x48]
physicalRuntime_004a1155:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004a1159:
    FMUL st(0), ST(1)
physicalRuntime_004a115b:
    FLD dword ptr [EAX + 0x54]
physicalRuntime_004a115e:
    FMUL ST(5), ST(0)
physicalRuntime_004a1160:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004a1164:
    FMUL st(0), ST(1)
physicalRuntime_004a1166:
    FADDP ST(2), ST(0)
physicalRuntime_004a1168:
    FLD dword ptr [EAX + 0x60]
physicalRuntime_004a116b:
    FMUL ST(5), ST(0)
physicalRuntime_004a116d:
    FXCH ST(5)
physicalRuntime_004a116f:
    FADDP ST(2), ST(0)
physicalRuntime_004a1171:
    FXCH ST(1)
physicalRuntime_004a1173:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_004a1177:
    FXCH ST(2)
physicalRuntime_004a1179:
    FMUL st(0), ST(3)
physicalRuntime_004a117b:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004a117f:
    FMUL st(0), ST(2)
physicalRuntime_004a1181:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004a1185:
    FMUL st(0), ST(4)
physicalRuntime_004a1187:
    FADDP ST(1), ST(0)
physicalRuntime_004a1189:
    FADDP ST(1), ST(0)
physicalRuntime_004a118b:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_004a118f:
    FLD dword ptr [ESP + 0x18c]
physicalRuntime_004a1196:
    FMUL st(0), ST(1)
physicalRuntime_004a1198:
    FADDP ST(4), ST(0)
physicalRuntime_004a119a:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a11a0:
    FMUL st(0), ST(3)
physicalRuntime_004a11a2:
    FADDP ST(4), ST(0)
physicalRuntime_004a11a4:
    FXCH ST(3)
physicalRuntime_004a11a6:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_004a11aa:
    FXCH ST(3)
physicalRuntime_004a11ac:
    FMULP ST(2), ST(0)
physicalRuntime_004a11ae:
    FXCH ST(1)
physicalRuntime_004a11b0:
    FADD dword ptr [EAX + 0x6c]
physicalRuntime_004a11b3:
    FXCH ST(2)
physicalRuntime_004a11b5:
    FMUL dword ptr [ESP + 0x19c]
physicalRuntime_004a11bc:
    FADDP ST(2), ST(0)
physicalRuntime_004a11be:
    FMUL dword ptr [ESP + 0x1a0]
physicalRuntime_004a11c5:
    FADDP ST(1), ST(0)
physicalRuntime_004a11c7:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_004a11cb:
    FLD dword ptr [ESI + EBP*0x1 + 0x14]
physicalRuntime_004a11cf:
    FLD ST(0)
physicalRuntime_004a11d1:
    FLD dword ptr [ESI + EBP*0x1 + 0x18]
physicalRuntime_004a11d5:
    FLD ST(0)
physicalRuntime_004a11d7:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004a11db:
    FMUL ST(3), ST(0)
physicalRuntime_004a11dd:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a11e1:
    FMUL ST(2), ST(0)
physicalRuntime_004a11e3:
    FXCH ST(2)
physicalRuntime_004a11e5:
    FADDP ST(4), ST(0)
physicalRuntime_004a11e7:
    FLD dword ptr [ESI + EBP*0x1 + 0x1c]
physicalRuntime_004a11eb:
    FLD ST(0)
physicalRuntime_004a11ed:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004a11f1:
    FMUL ST(1), ST(0)
physicalRuntime_004a11f3:
    FXCH ST(1)
physicalRuntime_004a11f5:
    FADDP ST(6), ST(0)
physicalRuntime_004a11f7:
    FXCH ST(5)
physicalRuntime_004a11f9:
    FSTP dword ptr [ESP + 0x114]
physicalRuntime_004a1200:
    MOV EDX,dword ptr [ESP + 0x114]
physicalRuntime_004a1207:
    FLD dword ptr [ESI + EBP*0x1 + 0x20]
physicalRuntime_004a120b:
    FMUL st(0), ST(2)
physicalRuntime_004a120d:
    FLD dword ptr [ESI + EBP*0x1 + 0x24]
physicalRuntime_004a1211:
    FMUL st(0), ST(4)
physicalRuntime_004a1213:
    FADDP ST(1), ST(0)
physicalRuntime_004a1215:
    FLD dword ptr [ESI + EBP*0x1 + 0x28]
physicalRuntime_004a1219:
    FMUL st(0), ST(6)
physicalRuntime_004a121b:
    FADDP ST(1), ST(0)
physicalRuntime_004a121d:
    FSTP dword ptr [ESP + 0x120]
physicalRuntime_004a1224:
    FLD dword ptr [ESI + EBP*0x1 + 0x2c]
physicalRuntime_004a1228:
    FMUL st(0), ST(2)
physicalRuntime_004a122a:
    FLD dword ptr [ESI + EBP*0x1 + 0x30]
physicalRuntime_004a122e:
    FMUL st(0), ST(4)
physicalRuntime_004a1230:
    FADDP ST(1), ST(0)
physicalRuntime_004a1232:
    FLD dword ptr [ESI + EBP*0x1 + 0x34]
physicalRuntime_004a1236:
    FMUL st(0), ST(6)
physicalRuntime_004a1238:
    FADDP ST(1), ST(0)
physicalRuntime_004a123a:
    FSTP dword ptr [ESP + 0x12c]
physicalRuntime_004a1241:
    FLD dword ptr [ESI + EBP*0x1 + 0x38]
physicalRuntime_004a1245:
    FMUL ST(2), ST(0)
physicalRuntime_004a1247:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004a124b:
    FADDP ST(3), ST(0)
physicalRuntime_004a124d:
    FLD dword ptr [ESI + EBP*0x1 + 0x3c]
physicalRuntime_004a1251:
    FMUL ST(4), ST(0)
physicalRuntime_004a1253:
    FXCH ST(4)
physicalRuntime_004a1255:
    FADDP ST(3), ST(0)
physicalRuntime_004a1257:
    FLD dword ptr [ESI + EBP*0x1 + 0x40]
physicalRuntime_004a125b:
    FMUL ST(6), ST(0)
physicalRuntime_004a125d:
    FXCH ST(6)
physicalRuntime_004a125f:
    FADDP ST(3), ST(0)
physicalRuntime_004a1261:
    FXCH ST(2)
physicalRuntime_004a1263:
    FSTP dword ptr [ESP + 0x138]
physicalRuntime_004a126a:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004a126e:
    FMUL ST(6), ST(0)
physicalRuntime_004a1270:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_004a1274:
    FMUL ST(5), ST(0)
physicalRuntime_004a1276:
    FXCH ST(5)
physicalRuntime_004a1278:
    FADDP ST(7), ST(0)
physicalRuntime_004a127a:
    FLD dword ptr [ESP]
physicalRuntime_004a127d:
    FMUL ST(2), ST(0)
physicalRuntime_004a127f:
    FXCH ST(2)
physicalRuntime_004a1281:
    FADDP ST(7), ST(0)
physicalRuntime_004a1283:
    FXCH ST(6)
physicalRuntime_004a1285:
    FSTP dword ptr [ESP + 0x118]
physicalRuntime_004a128c:
    MOV EAX,dword ptr [ESP + 0x118]
physicalRuntime_004a1293:
    FLD dword ptr [ESI + EBP*0x1 + 0x20]
physicalRuntime_004a1297:
    FMUL st(0), ST(6)
physicalRuntime_004a1299:
    FLD dword ptr [ESI + EBP*0x1 + 0x24]
physicalRuntime_004a129d:
    FMUL st(0), ST(5)
physicalRuntime_004a129f:
    FADDP ST(1), ST(0)
physicalRuntime_004a12a1:
    FLD dword ptr [ESI + EBP*0x1 + 0x28]
physicalRuntime_004a12a5:
    FMUL st(0), ST(2)
physicalRuntime_004a12a7:
    FADDP ST(1), ST(0)
physicalRuntime_004a12a9:
    FSTP dword ptr [ESP + 0x124]
physicalRuntime_004a12b0:
    FLD dword ptr [ESI + EBP*0x1 + 0x2c]
physicalRuntime_004a12b4:
    FMUL st(0), ST(6)
physicalRuntime_004a12b6:
    FXCH ST(2)
physicalRuntime_004a12b8:
    FMUL ST(6), ST(0)
physicalRuntime_004a12ba:
    FLD dword ptr [ESI + EBP*0x1 + 0x30]
physicalRuntime_004a12be:
    FMUL st(0), ST(5)
physicalRuntime_004a12c0:
    FADDP ST(3), ST(0)
physicalRuntime_004a12c2:
    FLD dword ptr [ESI + EBP*0x1 + 0x34]
physicalRuntime_004a12c6:
    FMUL st(0), ST(2)
physicalRuntime_004a12c8:
    FADDP ST(3), ST(0)
physicalRuntime_004a12ca:
    FXCH ST(2)
physicalRuntime_004a12cc:
    FSTP dword ptr [ESP + 0x130]
physicalRuntime_004a12d3:
    FXCH ST(2)
physicalRuntime_004a12d5:
    FMUL ST(3), ST(0)
physicalRuntime_004a12d7:
    FXCH ST(2)
physicalRuntime_004a12d9:
    FMUL st(0), ST(4)
physicalRuntime_004a12db:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004a12df:
    FADDP ST(6), ST(0)
physicalRuntime_004a12e1:
    FXCH ST(3)
physicalRuntime_004a12e3:
    FADDP ST(5), ST(0)
physicalRuntime_004a12e5:
    FXCH ST(2)
physicalRuntime_004a12e7:
    FADDP ST(4), ST(0)
physicalRuntime_004a12e9:
    FXCH ST(3)
physicalRuntime_004a12eb:
    FSTP dword ptr [ESP + 0x13c]
physicalRuntime_004a12f2:
    FLD dword ptr [ESI + EBP*0x1 + 0x14]
physicalRuntime_004a12f6:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004a12fa:
    FMUL ST(1), ST(0)
physicalRuntime_004a12fc:
    FLD dword ptr [ESI + EBP*0x1 + 0x18]
physicalRuntime_004a1300:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004a1304:
    FMUL ST(1), ST(0)
physicalRuntime_004a1306:
    FXCH ST(1)
physicalRuntime_004a1308:
    FADDP ST(3), ST(0)
physicalRuntime_004a130a:
    FLD dword ptr [ESI + EBP*0x1 + 0x1c]
physicalRuntime_004a130e:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004a1312:
    FMUL ST(1), ST(0)
physicalRuntime_004a1314:
    FXCH ST(1)
physicalRuntime_004a1316:
    FADDP ST(4), ST(0)
physicalRuntime_004a1318:
    FXCH ST(3)
physicalRuntime_004a131a:
    FSTP dword ptr [ESP + 0x11c]
physicalRuntime_004a1321:
    FLD dword ptr [ESI + EBP*0x1 + 0x20]
physicalRuntime_004a1325:
    FMUL st(0), ST(2)
physicalRuntime_004a1327:
    FLD dword ptr [ESI + EBP*0x1 + 0x24]
physicalRuntime_004a132b:
    FMUL st(0), ST(2)
physicalRuntime_004a132d:
    FADDP ST(1), ST(0)
physicalRuntime_004a132f:
    FLD dword ptr [ESI + EBP*0x1 + 0x28]
physicalRuntime_004a1333:
    FMUL st(0), ST(4)
physicalRuntime_004a1335:
    FADDP ST(1), ST(0)
physicalRuntime_004a1337:
    FSTP dword ptr [ESP + 0x128]
physicalRuntime_004a133e:
    FLD dword ptr [ESI + EBP*0x1 + 0x2c]
physicalRuntime_004a1342:
    FMUL st(0), ST(2)
physicalRuntime_004a1344:
    FXCH ST(4)
physicalRuntime_004a1346:
    FMULP ST(2), ST(0)
physicalRuntime_004a1348:
    FLD dword ptr [ESI + EBP*0x1 + 0x30]
physicalRuntime_004a134c:
    FMUL st(0), ST(1)
physicalRuntime_004a134e:
    FADDP ST(4), ST(0)
physicalRuntime_004a1350:
    FLD dword ptr [ESI + EBP*0x1 + 0x34]
physicalRuntime_004a1354:
    FMUL st(0), ST(3)
physicalRuntime_004a1356:
    FADDP ST(4), ST(0)
physicalRuntime_004a1358:
    FXCH ST(3)
physicalRuntime_004a135a:
    FSTP dword ptr [ESP + 0x134]
physicalRuntime_004a1361:
    FXCH ST(4)
physicalRuntime_004a1363:
    FMULP ST(2), ST(0)
physicalRuntime_004a1365:
    FMULP ST(2), ST(0)
physicalRuntime_004a1367:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004a136b:
    FADDP ST(3), ST(0)
physicalRuntime_004a136d:
    FADDP ST(2), ST(0)
physicalRuntime_004a136f:
    FADDP ST(1), ST(0)
physicalRuntime_004a1371:
    FSTP dword ptr [ESP + 0x140]
physicalRuntime_004a1378:
    MOV dword ptr [ESI + EBP*0x1 + 0x44],EDX
physicalRuntime_004a137c:
    MOV dword ptr [ESI + EBP*0x1 + 0x48],EAX
physicalRuntime_004a1380:
    MOV EAX,dword ptr [ESP + 0x11c]
physicalRuntime_004a1387:
    MOV dword ptr [ESI + EBP*0x1 + 0x4c],EAX
physicalRuntime_004a138b:
    MOV EAX,dword ptr [ESP + 0x120]
physicalRuntime_004a1392:
    MOV dword ptr [ESI + EBP*0x1 + 0x50],EAX
physicalRuntime_004a1396:
    MOV EAX,dword ptr [ESP + 0x124]
physicalRuntime_004a139d:
    MOV dword ptr [ESI + EBP*0x1 + 0x54],EAX
physicalRuntime_004a13a1:
    MOV EAX,dword ptr [ESP + 0x128]
physicalRuntime_004a13a8:
    MOV dword ptr [ESI + EBP*0x1 + 0x58],EAX
physicalRuntime_004a13ac:
    MOV EAX,dword ptr [ESP + 0x12c]
physicalRuntime_004a13b3:
    MOV dword ptr [ESI + EBP*0x1 + 0x5c],EAX
physicalRuntime_004a13b7:
    MOV EAX,dword ptr [ESP + 0x130]
physicalRuntime_004a13be:
    MOV dword ptr [ESI + EBP*0x1 + 0x60],EAX
physicalRuntime_004a13c2:
    MOV EAX,dword ptr [ESP + 0x134]
physicalRuntime_004a13c9:
    MOV dword ptr [ESI + EBP*0x1 + 0x64],EAX
physicalRuntime_004a13cd:
    MOV EAX,dword ptr [ESP + 0x138]
physicalRuntime_004a13d4:
    MOV dword ptr [ESI + EBP*0x1 + 0x68],EAX
physicalRuntime_004a13d8:
    MOV EAX,dword ptr [ESP + 0x13c]
physicalRuntime_004a13df:
    MOV dword ptr [ESI + EBP*0x1 + 0x6c],EAX
physicalRuntime_004a13e3:
    MOV EAX,dword ptr [ESP + 0x140]
physicalRuntime_004a13ea:
    MOV dword ptr [ESI + EBP*0x1 + 0x70],EAX
physicalRuntime_004a13ee:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_004a13f3:
    MOVZX EAX,AL
physicalRuntime_004a13f6:
    TEST EAX,EAX
physicalRuntime_004a13f8:
    JNZ physicalRuntime_004a1fac
physicalRuntime_004a13fe:
    MOVZX EAX,byte ptr [ESI + EBP*0x1 + 0x114]
physicalRuntime_004a1406:
    TEST EAX,EAX
physicalRuntime_004a1408:
    JZ physicalRuntime_004a1b0d
physicalRuntime_004a140e:
    TEST EBX,EBX
physicalRuntime_004a1410:
    JZ physicalRuntime_004a1b0d
physicalRuntime_004a1416:
    FILD dword ptr [EDI + 0x384]
physicalRuntime_004a141c:
    MOVZX EAX,byte ptr [ESI + EBP*0x1 + 0x116]
physicalRuntime_004a1424:
    TEST EAX,EAX
physicalRuntime_004a1426:
    FDIVR dword ptr [EDI + 0x38c]
physicalRuntime_004a142c:
    FSUB dword ptr [EDI + 0x2a8]
physicalRuntime_004a1432:
    JNZ physicalRuntime_004a1436
physicalRuntime_004a1434:
    FCHS
physicalRuntime_004a1436:
    XOR EAX,EAX
physicalRuntime_004a1438:
    MOV dword ptr [ESP + 0xb4],EAX
physicalRuntime_004a143f:
    MOV dword ptr [ESP + 0xb8],EAX
physicalRuntime_004a1446:
    MOV dword ptr [ESP + 0xbc],EAX
physicalRuntime_004a144d:
    MOV dword ptr [ESP + 0xc0],EAX
physicalRuntime_004a1454:
    MOV dword ptr [ESP + 0xc4],EAX
physicalRuntime_004a145b:
    MOV dword ptr [ESP + 0xc8],EAX
physicalRuntime_004a1462:
    MOV dword ptr [ESP + 0xcc],EAX
physicalRuntime_004a1469:
    MOV dword ptr [ESP + 0xd0],EAX
physicalRuntime_004a1470:
    MOV dword ptr [ESP + 0xd4],EAX
physicalRuntime_004a1477:
    MOV dword ptr [ESP + 0xd8],EAX
physicalRuntime_004a147e:
    MOV dword ptr [ESP + 0xdc],EAX
physicalRuntime_004a1485:
    MOV dword ptr [ESP + 0xe0],EAX
physicalRuntime_004a148c:
    MOV EDX,0x3f800000
physicalRuntime_004a1491:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a1497:
    MOV dword ptr [ESP + 0xc4],EDX
physicalRuntime_004a149e:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a14a4:
    FXCH ST(2)
physicalRuntime_004a14a6:
    FCOM dword ptr [physicalRuntimeConstant008fafa0]
physicalRuntime_004a14ac:
    FNSTSW AX
physicalRuntime_004a14ae:
    SAHF
physicalRuntime_004a14af:
    JZ physicalRuntime_004a1ff3
physicalRuntime_004a14b5:
    FSTP ST(1)
physicalRuntime_004a14b7:
    FSTP ST(1)
physicalRuntime_004a14b9:
    FSINCOS
physicalRuntime_004a14bb:
    FLD ST(0)
physicalRuntime_004a14bd:
    FLD ST(2)
physicalRuntime_004a14bf:
    FXCH ST(2)
physicalRuntime_004a14c1:
    FST dword ptr [ESP + 0xb4]
physicalRuntime_004a14c8:
    FXCH ST(2)
physicalRuntime_004a14ca:
    FCHS
physicalRuntime_004a14cc:
    FXCH ST(2)
physicalRuntime_004a14ce:
    FST dword ptr [ESP + 0xd4]
physicalRuntime_004a14d5:
    FXCH ST(3)
physicalRuntime_004a14d7:
    FST dword ptr [ESP + 0xbc]
physicalRuntime_004a14de:
    FXCH ST(2)
physicalRuntime_004a14e0:
    FST dword ptr [ESP + 0xcc]
physicalRuntime_004a14e7:
    FST dword ptr [ESP + 0x34]
physicalRuntime_004a14eb:
    MOV EAX,dword ptr [ESP + 0x1b8]
physicalRuntime_004a14f2:
    FXCH ST(2)
physicalRuntime_004a14f4:
    FST dword ptr [ESP + 0x30]
physicalRuntime_004a14f8:
    XOR EDX,EDX
physicalRuntime_004a14fa:
    FXCH ST(3)
physicalRuntime_004a14fc:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_004a1500:
    FLD dword ptr [EAX + 0x40]
physicalRuntime_004a1503:
    FMUL ST(1), ST(0)
physicalRuntime_004a1505:
    FMUL ST(3), ST(0)
physicalRuntime_004a1507:
    FLD dword ptr [EAX + 0x4c]
physicalRuntime_004a150a:
    FLD ST(0)
physicalRuntime_004a150c:
    FMUL dword ptr [ESP + 0xb8]
physicalRuntime_004a1513:
    FADDP ST(3), ST(0)
physicalRuntime_004a1515:
    FLD dword ptr [EAX + 0x58]
physicalRuntime_004a1518:
    FMUL ST(6), ST(0)
physicalRuntime_004a151a:
    FXCH ST(6)
physicalRuntime_004a151c:
    FADDP ST(3), ST(0)
physicalRuntime_004a151e:
    FXCH ST(2)
physicalRuntime_004a1520:
    FSTP dword ptr [ESP]
physicalRuntime_004a1523:
    FLD ST(0)
physicalRuntime_004a1525:
    FLD ST(5)
physicalRuntime_004a1527:
    FXCH ST(1)
physicalRuntime_004a1529:
    FMUL dword ptr [ESP + 0xc0]
physicalRuntime_004a1530:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a1536:
    FMUL st(0), ST(4)
physicalRuntime_004a1538:
    FADDP ST(1), ST(0)
physicalRuntime_004a153a:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_004a1541:
    FMUL ST(2), ST(0)
physicalRuntime_004a1543:
    FXCH ST(2)
physicalRuntime_004a1545:
    FADDP ST(1), ST(0)
physicalRuntime_004a1547:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_004a154b:
    FLD ST(2)
physicalRuntime_004a154d:
    FLD dword ptr [ESP + 0xd0]
physicalRuntime_004a1554:
    FMUL ST(1), ST(0)
physicalRuntime_004a1556:
    FXCH ST(1)
physicalRuntime_004a1558:
    FADDP ST(6), ST(0)
physicalRuntime_004a155a:
    FLD ST(4)
physicalRuntime_004a155c:
    FMUL st(0), ST(7)
physicalRuntime_004a155e:
    FADDP ST(6), ST(0)
physicalRuntime_004a1560:
    FXCH ST(5)
physicalRuntime_004a1562:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004a1566:
    FXCH ST(1)
physicalRuntime_004a1568:
    FMUL dword ptr [ESP + 0xd8]
physicalRuntime_004a156f:
    FADD dword ptr [EAX + 0x64]
physicalRuntime_004a1572:
    FXCH ST(2)
physicalRuntime_004a1574:
    FMUL dword ptr [ESP + 0xdc]
physicalRuntime_004a157b:
    FADDP ST(2), ST(0)
physicalRuntime_004a157d:
    FXCH ST(4)
physicalRuntime_004a157f:
    FMUL dword ptr [ESP + 0xe0]
physicalRuntime_004a1586:
    FADDP ST(1), ST(0)
physicalRuntime_004a1588:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_004a158c:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004a1590:
    FLD dword ptr [EAX + 0x44]
physicalRuntime_004a1593:
    FMUL ST(1), ST(0)
physicalRuntime_004a1595:
    FLD dword ptr [EAX + 0x50]
physicalRuntime_004a1598:
    FLD ST(0)
physicalRuntime_004a159a:
    FMUL dword ptr [ESP + 0xb8]
physicalRuntime_004a15a1:
    FADDP ST(3), ST(0)
physicalRuntime_004a15a3:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004a15a7:
    FLD dword ptr [EAX + 0x5c]
physicalRuntime_004a15aa:
    FMUL ST(1), ST(0)
physicalRuntime_004a15ac:
    FXCH ST(1)
physicalRuntime_004a15ae:
    FADDP ST(4), ST(0)
physicalRuntime_004a15b0:
    FXCH ST(3)
physicalRuntime_004a15b2:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004a15b6:
    FLD ST(1)
physicalRuntime_004a15b8:
    FMUL dword ptr [ESP + 0xc0]
physicalRuntime_004a15bf:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a15c5:
    FMUL st(0), ST(2)
physicalRuntime_004a15c7:
    FADDP ST(1), ST(0)
physicalRuntime_004a15c9:
    FLD ST(3)
physicalRuntime_004a15cb:
    FMUL st(0), ST(7)
physicalRuntime_004a15cd:
    FADDP ST(1), ST(0)
physicalRuntime_004a15cf:
    FLD ST(1)
physicalRuntime_004a15d1:
    FXCH ST(1)
physicalRuntime_004a15d3:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_004a15d7:
    FMUL st(0), ST(5)
physicalRuntime_004a15d9:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004a15dd:
    FMUL st(0), ST(3)
physicalRuntime_004a15df:
    FADDP ST(1), ST(0)
physicalRuntime_004a15e1:
    FLD ST(4)
physicalRuntime_004a15e3:
    FMUL st(0), ST(4)
physicalRuntime_004a15e5:
    FADDP ST(1), ST(0)
physicalRuntime_004a15e7:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004a15eb:
    FXCH ST(1)
physicalRuntime_004a15ed:
    FMUL dword ptr [ESP + 0xd8]
physicalRuntime_004a15f4:
    FADD dword ptr [EAX + 0x68]
physicalRuntime_004a15f7:
    FXCH ST(1)
physicalRuntime_004a15f9:
    FMUL dword ptr [ESP + 0xdc]
physicalRuntime_004a1600:
    FADDP ST(1), ST(0)
physicalRuntime_004a1602:
    FXCH ST(1)
physicalRuntime_004a1604:
    FMUL dword ptr [ESP + 0xe0]
physicalRuntime_004a160b:
    FADDP ST(1), ST(0)
physicalRuntime_004a160d:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004a1611:
    FLD dword ptr [EAX + 0x48]
physicalRuntime_004a1614:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004a1618:
    FMUL st(0), ST(1)
physicalRuntime_004a161a:
    FLD dword ptr [EAX + 0x54]
physicalRuntime_004a161d:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_004a1624:
    FMUL st(0), ST(1)
physicalRuntime_004a1626:
    FADDP ST(2), ST(0)
physicalRuntime_004a1628:
    FLD dword ptr [EAX + 0x60]
physicalRuntime_004a162b:
    FMUL ST(6), ST(0)
physicalRuntime_004a162d:
    FXCH ST(1)
physicalRuntime_004a162f:
    FMUL ST(5), ST(0)
physicalRuntime_004a1631:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004a1635:
    FMUL st(0), ST(2)
physicalRuntime_004a1637:
    FADDP ST(3), ST(0)
physicalRuntime_004a1639:
    FXCH ST(2)
physicalRuntime_004a163b:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_004a163f:
    FMUL ST(3), ST(0)
physicalRuntime_004a1641:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_004a1648:
    FMUL st(0), ST(3)
physicalRuntime_004a164a:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a1650:
    FMUL st(0), ST(3)
physicalRuntime_004a1652:
    FADDP ST(1), ST(0)
physicalRuntime_004a1654:
    FADDP ST(6), ST(0)
physicalRuntime_004a1656:
    FXCH ST(5)
physicalRuntime_004a1658:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_004a165c:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004a1660:
    FMUL st(0), ST(2)
physicalRuntime_004a1662:
    FADDP ST(4), ST(0)
physicalRuntime_004a1664:
    FXCH ST(2)
physicalRuntime_004a1666:
    FADDP ST(3), ST(0)
physicalRuntime_004a1668:
    FMUL dword ptr [ESP + 0xd8]
physicalRuntime_004a166f:
    FADD dword ptr [EAX + 0x6c]
physicalRuntime_004a1672:
    FXCH ST(1)
physicalRuntime_004a1674:
    FMUL dword ptr [ESP + 0xdc]
physicalRuntime_004a167b:
    FADDP ST(1), ST(0)
physicalRuntime_004a167d:
    FXCH ST(2)
physicalRuntime_004a167f:
    FMUL dword ptr [ESP + 0xe0]
physicalRuntime_004a1686:
    FADDP ST(2), ST(0)
physicalRuntime_004a1688:
    FLD dword ptr [ESI + EBP*0x1 + 0xcc]
physicalRuntime_004a168f:
    MOV dword ptr [ESP + 0xe4],EDX
physicalRuntime_004a1696:
    MOV dword ptr [ESP + 0xe8],EDX
physicalRuntime_004a169d:
    MOV dword ptr [ESP + 0xec],EDX
physicalRuntime_004a16a4:
    MOV dword ptr [ESP + 0xf0],EDX
physicalRuntime_004a16ab:
    MOV dword ptr [ESP + 0xf4],EDX
physicalRuntime_004a16b2:
    MOV dword ptr [ESP + 0xf8],EDX
physicalRuntime_004a16b9:
    MOV dword ptr [ESP + 0xfc],EDX
physicalRuntime_004a16c0:
    MOV dword ptr [ESP + 0x100],EDX
physicalRuntime_004a16c7:
    MOV dword ptr [ESP + 0x104],EDX
physicalRuntime_004a16ce:
    MOV dword ptr [ESP + 0x108],EDX
physicalRuntime_004a16d5:
    MOV dword ptr [ESP + 0x10c],EDX
physicalRuntime_004a16dc:
    MOV dword ptr [ESP + 0x110],EDX
physicalRuntime_004a16e3:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_004a16e7:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004a16eb:
    MOV EDX,0x3f800000
physicalRuntime_004a16f0:
    MOV dword ptr [ESP + 0x104],EDX
physicalRuntime_004a16f7:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a16fd:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_004a1701:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a1707:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_004a170b:
    FXCH ST(2)
physicalRuntime_004a170d:
    FCOM dword ptr [physicalRuntimeConstant008fafa0]
physicalRuntime_004a1713:
    FNSTSW AX
physicalRuntime_004a1715:
    SAHF
physicalRuntime_004a1716:
    JZ physicalRuntime_004a1fcc
physicalRuntime_004a171c:
    FSINCOS
physicalRuntime_004a171e:
    FLD ST(1)
physicalRuntime_004a1720:
    FCHS
physicalRuntime_004a1722:
    FXCH ST(1)
physicalRuntime_004a1724:
    FST dword ptr [ESP + 0x28]
physicalRuntime_004a1728:
    FST dword ptr [ESP + 0xf4]
physicalRuntime_004a172f:
    FST dword ptr [ESP + 0x24]
physicalRuntime_004a1733:
    FSTP dword ptr [ESP + 0xe4]
physicalRuntime_004a173a:
    FXCH ST(1)
physicalRuntime_004a173c:
    FST dword ptr [ESP + 0xf0]
physicalRuntime_004a1743:
    FXCH ST(1)
physicalRuntime_004a1745:
    FST dword ptr [ESP + 0x18]
physicalRuntime_004a1749:
    FSTP dword ptr [ESP + 0xe8]
physicalRuntime_004a1750:
    FST dword ptr [ESP + 0x30]
physicalRuntime_004a1754:
    FXCH ST(3)
physicalRuntime_004a1756:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_004a175a:
    FXCH ST(1)
physicalRuntime_004a175c:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_004a1760:
    FXCH ST(2)
physicalRuntime_004a1762:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_004a1766:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004a176a:
    FLD ST(0)
physicalRuntime_004a176c:
    FMUL dword ptr [ESP + 0xec]
physicalRuntime_004a1773:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004a1777:
    FLD ST(0)
physicalRuntime_004a1779:
    FLD ST(1)
physicalRuntime_004a177b:
    FXCH ST(1)
physicalRuntime_004a177d:
    FMUL dword ptr [ESP + 0x18]
physicalRuntime_004a1781:
    FADDP ST(3), ST(0)
physicalRuntime_004a1783:
    FLD dword ptr [ESP]
physicalRuntime_004a1786:
    FLD ST(0)
physicalRuntime_004a1788:
    FMUL dword ptr [ESP + 0x24]
physicalRuntime_004a178c:
    FADDP ST(4), ST(0)
physicalRuntime_004a178e:
    FXCH ST(3)
physicalRuntime_004a1790:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_004a1794:
    FLD ST(3)
physicalRuntime_004a1796:
    FMUL dword ptr [ESP + 0xf8]
physicalRuntime_004a179d:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004a17a1:
    FMUL ST(2), ST(0)
physicalRuntime_004a17a3:
    FXCH ST(2)
physicalRuntime_004a17a5:
    FADDP ST(1), ST(0)
physicalRuntime_004a17a7:
    FLD ST(3)
physicalRuntime_004a17a9:
    FMULP ST(6), ST(0)
physicalRuntime_004a17ab:
    FADDP ST(5), ST(0)
physicalRuntime_004a17ad:
    FLD ST(3)
physicalRuntime_004a17af:
    FXCH ST(5)
physicalRuntime_004a17b1:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_004a17b5:
    FLD ST(1)
physicalRuntime_004a17b7:
    FLD ST(3)
physicalRuntime_004a17b9:
    FXCH ST(6)
physicalRuntime_004a17bb:
    FMUL dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a17c1:
    FXCH ST(1)
physicalRuntime_004a17c3:
    FMUL dword ptr [ESP + 0x100]
physicalRuntime_004a17ca:
    FADDP ST(1), ST(0)
physicalRuntime_004a17cc:
    FLD dword ptr [ESP + 0xfc]
physicalRuntime_004a17d3:
    FMUL ST(6), ST(0)
physicalRuntime_004a17d5:
    FXCH ST(6)
physicalRuntime_004a17d7:
    FADDP ST(1), ST(0)
physicalRuntime_004a17d9:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_004a17dd:
    FXCH ST(3)
physicalRuntime_004a17df:
    FMUL dword ptr [ESP + 0x110]
physicalRuntime_004a17e6:
    FADDP ST(5), ST(0)
physicalRuntime_004a17e8:
    FMUL dword ptr [ESP + 0x10c]
physicalRuntime_004a17ef:
    FADDP ST(4), ST(0)
physicalRuntime_004a17f1:
    FMUL dword ptr [ESP + 0x108]
physicalRuntime_004a17f8:
    FADDP ST(3), ST(0)
physicalRuntime_004a17fa:
    FXCH ST(2)
physicalRuntime_004a17fc:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_004a1800:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a1804:
    FLD ST(0)
physicalRuntime_004a1806:
    FMUL dword ptr [ESP + 0xec]
physicalRuntime_004a180d:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004a1811:
    FLD ST(0)
physicalRuntime_004a1813:
    FMUL dword ptr [ESP + 0x18]
physicalRuntime_004a1817:
    FADDP ST(2), ST(0)
physicalRuntime_004a1819:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_004a181d:
    FLD ST(0)
physicalRuntime_004a181f:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004a1823:
    FMUL ST(1), ST(0)
physicalRuntime_004a1825:
    FXCH ST(1)
physicalRuntime_004a1827:
    FADDP ST(4), ST(0)
physicalRuntime_004a1829:
    FLD ST(2)
physicalRuntime_004a182b:
    FXCH ST(4)
physicalRuntime_004a182d:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004a1831:
    FLD ST(4)
physicalRuntime_004a1833:
    FXCH ST(7)
physicalRuntime_004a1835:
    FMULP ST(4), ST(0)
physicalRuntime_004a1837:
    FXCH ST(6)
physicalRuntime_004a1839:
    FMUL dword ptr [ESP + 0xf8]
physicalRuntime_004a1840:
    FADDP ST(3), ST(0)
physicalRuntime_004a1842:
    FLD ST(0)
physicalRuntime_004a1844:
    FMUL dword ptr [ESP + 0x30]
physicalRuntime_004a1848:
    FADDP ST(3), ST(0)
physicalRuntime_004a184a:
    FLD ST(3)
physicalRuntime_004a184c:
    FXCH ST(3)
physicalRuntime_004a184e:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_004a1852:
    FLD ST(1)
physicalRuntime_004a1854:
    FXCH ST(3)
physicalRuntime_004a1856:
    FMUL dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a185c:
    FLD dword ptr [ESP + 0x100]
physicalRuntime_004a1863:
    FMUL ST(4), ST(0)
physicalRuntime_004a1865:
    FXCH ST(4)
physicalRuntime_004a1867:
    FADDP ST(1), ST(0)
physicalRuntime_004a1869:
    FLD ST(1)
physicalRuntime_004a186b:
    FMUL st(0), ST(6)
physicalRuntime_004a186d:
    FADDP ST(1), ST(0)
physicalRuntime_004a186f:
    FSTP dword ptr [ESP]
physicalRuntime_004a1872:
    FLD dword ptr [ESP + 0x110]
physicalRuntime_004a1879:
    FMUL ST(4), ST(0)
physicalRuntime_004a187b:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004a187f:
    FADDP ST(5), ST(0)
physicalRuntime_004a1881:
    FXCH ST(2)
physicalRuntime_004a1883:
    FMUL dword ptr [ESP + 0x10c]
physicalRuntime_004a188a:
    FADDP ST(4), ST(0)
physicalRuntime_004a188c:
    FMUL dword ptr [ESP + 0x108]
physicalRuntime_004a1893:
    FADDP ST(3), ST(0)
physicalRuntime_004a1895:
    FXCH ST(2)
physicalRuntime_004a1897:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004a189b:
    FLD dword ptr [ESP + 0xec]
physicalRuntime_004a18a2:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004a18a6:
    FMUL ST(1), ST(0)
physicalRuntime_004a18a8:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004a18ac:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004a18b0:
    FMUL st(0), ST(1)
physicalRuntime_004a18b2:
    FADDP ST(3), ST(0)
physicalRuntime_004a18b4:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004a18b8:
    FMUL ST(7), ST(0)
physicalRuntime_004a18ba:
    FXCH ST(7)
physicalRuntime_004a18bc:
    FADDP ST(3), ST(0)
physicalRuntime_004a18be:
    FXCH ST(2)
physicalRuntime_004a18c0:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_004a18c4:
    FXCH ST(1)
physicalRuntime_004a18c6:
    FMUL ST(2), ST(0)
physicalRuntime_004a18c8:
    FXCH ST(4)
physicalRuntime_004a18ca:
    FMUL st(0), ST(5)
physicalRuntime_004a18cc:
    FLD dword ptr [ESP + 0xf8]
physicalRuntime_004a18d3:
    FMUL st(0), ST(2)
physicalRuntime_004a18d5:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004a18d9:
    FMUL st(0), ST(6)
physicalRuntime_004a18db:
    FADDP ST(1), ST(0)
physicalRuntime_004a18dd:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004a18e1:
    FMUL st(0), ST(7)
physicalRuntime_004a18e3:
    FADDP ST(1), ST(0)
physicalRuntime_004a18e5:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_004a18e9:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a18ef:
    FMUL st(0), ST(2)
physicalRuntime_004a18f1:
    FADDP ST(3), ST(0)
physicalRuntime_004a18f3:
    FADDP ST(2), ST(0)
physicalRuntime_004a18f5:
    FXCH ST(1)
physicalRuntime_004a18f7:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_004a18fb:
    FMULP ST(1), ST(0)
physicalRuntime_004a18fd:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_004a1901:
    FADDP ST(1), ST(0)
physicalRuntime_004a1903:
    FXCH ST(1)
physicalRuntime_004a1905:
    FMUL dword ptr [ESP + 0x10c]
physicalRuntime_004a190c:
    FADDP ST(1), ST(0)
physicalRuntime_004a190e:
    FXCH ST(1)
physicalRuntime_004a1910:
    FMUL dword ptr [ESP + 0x108]
physicalRuntime_004a1917:
    FADDP ST(1), ST(0)
physicalRuntime_004a1919:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_004a191d:
    FLD dword ptr [ESI + EBP*0x1 + 0x14]
physicalRuntime_004a1921:
    FLD dword ptr [ESI + EBP*0x1 + 0x18]
physicalRuntime_004a1925:
    FLD ST(1)
physicalRuntime_004a1927:
    FLD ST(1)
physicalRuntime_004a1929:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_004a192d:
    FMUL ST(2), ST(0)
physicalRuntime_004a192f:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_004a1933:
    FMUL ST(2), ST(0)
physicalRuntime_004a1935:
    FXCH ST(2)
physicalRuntime_004a1937:
    FADDP ST(3), ST(0)
physicalRuntime_004a1939:
    FLD dword ptr [ESI + EBP*0x1 + 0x1c]
physicalRuntime_004a193d:
    FLD ST(0)
physicalRuntime_004a193f:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_004a1943:
    FMUL ST(1), ST(0)
physicalRuntime_004a1945:
    FXCH ST(1)
physicalRuntime_004a1947:
    FADDP ST(5), ST(0)
physicalRuntime_004a1949:
    FXCH ST(4)
physicalRuntime_004a194b:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_004a194f:
    MOV EAX,dword ptr [ESP + 0x54]
physicalRuntime_004a1953:
    FLD dword ptr [ESI + EBP*0x1 + 0x20]
physicalRuntime_004a1957:
    FMUL st(0), ST(2)
physicalRuntime_004a1959:
    FLD dword ptr [ESI + EBP*0x1 + 0x24]
physicalRuntime_004a195d:
    FMUL st(0), ST(4)
physicalRuntime_004a195f:
    FADDP ST(1), ST(0)
physicalRuntime_004a1961:
    FLD dword ptr [ESI + EBP*0x1 + 0x28]
physicalRuntime_004a1965:
    FMUL st(0), ST(5)
physicalRuntime_004a1967:
    FADDP ST(1), ST(0)
physicalRuntime_004a1969:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_004a196d:
    MOV EBX,dword ptr [ESP + 0x60]
physicalRuntime_004a1971:
    FLD dword ptr [ESI + EBP*0x1 + 0x2c]
physicalRuntime_004a1975:
    FMUL st(0), ST(2)
physicalRuntime_004a1977:
    FLD dword ptr [ESI + EBP*0x1 + 0x30]
physicalRuntime_004a197b:
    FMUL st(0), ST(4)
physicalRuntime_004a197d:
    FADDP ST(1), ST(0)
physicalRuntime_004a197f:
    FLD dword ptr [ESI + EBP*0x1 + 0x34]
physicalRuntime_004a1983:
    FMUL st(0), ST(5)
physicalRuntime_004a1985:
    FADDP ST(1), ST(0)
physicalRuntime_004a1987:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_004a198b:
    FLD dword ptr [ESI + EBP*0x1 + 0x38]
physicalRuntime_004a198f:
    FMUL ST(2), ST(0)
physicalRuntime_004a1991:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_004a1995:
    FADDP ST(3), ST(0)
physicalRuntime_004a1997:
    FLD dword ptr [ESI + EBP*0x1 + 0x3c]
physicalRuntime_004a199b:
    FMUL ST(4), ST(0)
physicalRuntime_004a199d:
    FXCH ST(4)
physicalRuntime_004a199f:
    FADDP ST(3), ST(0)
physicalRuntime_004a19a1:
    FLD dword ptr [ESI + EBP*0x1 + 0x40]
physicalRuntime_004a19a5:
    FMUL ST(5), ST(0)
physicalRuntime_004a19a7:
    FXCH ST(5)
physicalRuntime_004a19a9:
    FADDP ST(3), ST(0)
physicalRuntime_004a19ab:
    FXCH ST(2)
physicalRuntime_004a19ad:
    FSTP dword ptr [ESP + 0x78]
physicalRuntime_004a19b1:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004a19b5:
    FMUL ST(6), ST(0)
physicalRuntime_004a19b7:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004a19bb:
    FMUL ST(6), ST(0)
physicalRuntime_004a19bd:
    FXCH ST(6)
physicalRuntime_004a19bf:
    FADDP ST(7), ST(0)
physicalRuntime_004a19c1:
    FLD dword ptr [ESP]
physicalRuntime_004a19c4:
    FMUL ST(2), ST(0)
physicalRuntime_004a19c6:
    FXCH ST(2)
physicalRuntime_004a19c8:
    FADDP ST(7), ST(0)
physicalRuntime_004a19ca:
    FXCH ST(6)
physicalRuntime_004a19cc:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_004a19d0:
    MOV EDX,dword ptr [ESP + 0x58]
physicalRuntime_004a19d4:
    FLD dword ptr [ESI + EBP*0x1 + 0x20]
physicalRuntime_004a19d8:
    FMUL st(0), ST(6)
physicalRuntime_004a19da:
    FLD dword ptr [ESI + EBP*0x1 + 0x24]
physicalRuntime_004a19de:
    FMUL st(0), ST(6)
physicalRuntime_004a19e0:
    FADDP ST(1), ST(0)
physicalRuntime_004a19e2:
    FLD dword ptr [ESI + EBP*0x1 + 0x28]
physicalRuntime_004a19e6:
    FMUL st(0), ST(2)
physicalRuntime_004a19e8:
    FADDP ST(1), ST(0)
physicalRuntime_004a19ea:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_004a19ee:
    MOV EDI,dword ptr [ESP + 0x64]
physicalRuntime_004a19f2:
    FLD dword ptr [ESI + EBP*0x1 + 0x2c]
physicalRuntime_004a19f6:
    FMUL st(0), ST(6)
physicalRuntime_004a19f8:
    FXCH ST(2)
physicalRuntime_004a19fa:
    FMUL ST(6), ST(0)
physicalRuntime_004a19fc:
    FLD dword ptr [ESI + EBP*0x1 + 0x30]
physicalRuntime_004a1a00:
    FMUL st(0), ST(6)
physicalRuntime_004a1a02:
    FADDP ST(3), ST(0)
physicalRuntime_004a1a04:
    FLD dword ptr [ESI + EBP*0x1 + 0x34]
physicalRuntime_004a1a08:
    FMUL st(0), ST(2)
physicalRuntime_004a1a0a:
    FADDP ST(3), ST(0)
physicalRuntime_004a1a0c:
    FXCH ST(2)
physicalRuntime_004a1a0e:
    FSTP dword ptr [ESP + 0x70]
physicalRuntime_004a1a12:
    FXCH ST(2)
physicalRuntime_004a1a14:
    FMUL ST(4), ST(0)
physicalRuntime_004a1a16:
    FXCH ST(2)
physicalRuntime_004a1a18:
    FMUL st(0), ST(3)
physicalRuntime_004a1a1a:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004a1a1e:
    FADDP ST(6), ST(0)
physicalRuntime_004a1a20:
    FXCH ST(4)
physicalRuntime_004a1a22:
    FADDP ST(5), ST(0)
physicalRuntime_004a1a24:
    FXCH ST(3)
physicalRuntime_004a1a26:
    FADDP ST(4), ST(0)
physicalRuntime_004a1a28:
    FXCH ST(3)
physicalRuntime_004a1a2a:
    FSTP dword ptr [ESP + 0x7c]
physicalRuntime_004a1a2e:
    FLD dword ptr [ESI + EBP*0x1 + 0x14]
physicalRuntime_004a1a32:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_004a1a36:
    FMUL ST(1), ST(0)
physicalRuntime_004a1a38:
    FLD dword ptr [ESI + EBP*0x1 + 0x18]
physicalRuntime_004a1a3c:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_004a1a40:
    FMUL ST(1), ST(0)
physicalRuntime_004a1a42:
    FXCH ST(1)
physicalRuntime_004a1a44:
    FADDP ST(3), ST(0)
physicalRuntime_004a1a46:
    FLD dword ptr [ESI + EBP*0x1 + 0x1c]
physicalRuntime_004a1a4a:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004a1a4e:
    FMUL ST(1), ST(0)
physicalRuntime_004a1a50:
    FXCH ST(1)
physicalRuntime_004a1a52:
    FADDP ST(4), ST(0)
physicalRuntime_004a1a54:
    FXCH ST(3)
physicalRuntime_004a1a56:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_004a1a5a:
    MOV ECX,dword ptr [ESP + 0x5c]
physicalRuntime_004a1a5e:
    FLD dword ptr [ESI + EBP*0x1 + 0x20]
physicalRuntime_004a1a62:
    FMUL st(0), ST(2)
physicalRuntime_004a1a64:
    FLD dword ptr [ESI + EBP*0x1 + 0x24]
physicalRuntime_004a1a68:
    FMUL st(0), ST(2)
physicalRuntime_004a1a6a:
    FADDP ST(1), ST(0)
physicalRuntime_004a1a6c:
    FLD dword ptr [ESI + EBP*0x1 + 0x28]
physicalRuntime_004a1a70:
    FMUL st(0), ST(4)
physicalRuntime_004a1a72:
    FADDP ST(1), ST(0)
physicalRuntime_004a1a74:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_004a1a78:
    FLD dword ptr [ESI + EBP*0x1 + 0x2c]
physicalRuntime_004a1a7c:
    FMUL st(0), ST(2)
physicalRuntime_004a1a7e:
    FXCH ST(5)
physicalRuntime_004a1a80:
    FMULP ST(2), ST(0)
physicalRuntime_004a1a82:
    FLD dword ptr [ESI + EBP*0x1 + 0x30]
physicalRuntime_004a1a86:
    FMUL st(0), ST(1)
physicalRuntime_004a1a88:
    FADDP ST(5), ST(0)
physicalRuntime_004a1a8a:
    FLD dword ptr [ESI + EBP*0x1 + 0x34]
physicalRuntime_004a1a8e:
    FMUL st(0), ST(3)
physicalRuntime_004a1a90:
    FADDP ST(5), ST(0)
physicalRuntime_004a1a92:
    FXCH ST(4)
physicalRuntime_004a1a94:
    FSTP dword ptr [ESP + 0x74]
physicalRuntime_004a1a98:
    FXCH ST(4)
physicalRuntime_004a1a9a:
    FMULP ST(3), ST(0)
physicalRuntime_004a1a9c:
    FMULP ST(1), ST(0)
physicalRuntime_004a1a9e:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_004a1aa2:
    FADDP ST(3), ST(0)
physicalRuntime_004a1aa4:
    FXCH ST(1)
physicalRuntime_004a1aa6:
    FADDP ST(2), ST(0)
physicalRuntime_004a1aa8:
    FADDP ST(1), ST(0)
physicalRuntime_004a1aaa:
    FSTP dword ptr [ESP + 0x80]
physicalRuntime_004a1ab1:
    MOV dword ptr [ESI + EBP*0x1 + 0x44],EAX
physicalRuntime_004a1ab5:
    MOV EAX,dword ptr [ESP + 0x68]
physicalRuntime_004a1ab9:
    MOV dword ptr [ESI + EBP*0x1 + 0x48],EDX
physicalRuntime_004a1abd:
    MOV dword ptr [ESI + EBP*0x1 + 0x4c],ECX
physicalRuntime_004a1ac1:
    MOV dword ptr [ESI + EBP*0x1 + 0x50],EBX
physicalRuntime_004a1ac5:
    MOV dword ptr [ESI + EBP*0x1 + 0x54],EDI
physicalRuntime_004a1ac9:
    MOV dword ptr [ESI + EBP*0x1 + 0x58],EAX
physicalRuntime_004a1acd:
    MOV EAX,dword ptr [ESP + 0x6c]
physicalRuntime_004a1ad1:
    MOV dword ptr [ESI + EBP*0x1 + 0x5c],EAX
physicalRuntime_004a1ad5:
    MOV EAX,dword ptr [ESP + 0x70]
physicalRuntime_004a1ad9:
    MOV dword ptr [ESI + EBP*0x1 + 0x60],EAX
physicalRuntime_004a1add:
    MOV EAX,dword ptr [ESP + 0x74]
physicalRuntime_004a1ae1:
    MOV dword ptr [ESI + EBP*0x1 + 0x64],EAX
physicalRuntime_004a1ae5:
    MOV EAX,dword ptr [ESP + 0x78]
physicalRuntime_004a1ae9:
    MOV dword ptr [ESI + EBP*0x1 + 0x68],EAX
physicalRuntime_004a1aed:
    MOV EAX,dword ptr [ESP + 0x7c]
physicalRuntime_004a1af1:
    MOV dword ptr [ESI + EBP*0x1 + 0x6c],EAX
physicalRuntime_004a1af5:
    MOV EAX,dword ptr [ESP + 0x80]
physicalRuntime_004a1afc:
    MOV dword ptr [ESI + EBP*0x1 + 0x70],EAX
physicalRuntime_004a1b00:
    ADD ESP,0x1a4
physicalRuntime_004a1b06:
    POP EBX
physicalRuntime_004a1b07:
    POP EBP
physicalRuntime_004a1b08:
    POP ESI
physicalRuntime_004a1b09:
    POP EDI
physicalRuntime_004a1b0a:
    RET 0x4
physicalRuntime_004a1b0d:
    FLD dword ptr [ESI + EBP*0x1 + 0xcc]
physicalRuntime_004a1b14:
    XOR EAX,EAX
physicalRuntime_004a1b16:
    MOV dword ptr [ESP + 0x144],EAX
physicalRuntime_004a1b1d:
    MOV dword ptr [ESP + 0x148],EAX
physicalRuntime_004a1b24:
    MOV dword ptr [ESP + 0x14c],EAX
physicalRuntime_004a1b2b:
    MOV dword ptr [ESP + 0x150],EAX
physicalRuntime_004a1b32:
    MOV dword ptr [ESP + 0x154],EAX
physicalRuntime_004a1b39:
    MOV dword ptr [ESP + 0x158],EAX
physicalRuntime_004a1b40:
    MOV dword ptr [ESP + 0x15c],EAX
physicalRuntime_004a1b47:
    MOV dword ptr [ESP + 0x160],EAX
physicalRuntime_004a1b4e:
    MOV dword ptr [ESP + 0x164],EAX
physicalRuntime_004a1b55:
    MOV dword ptr [ESP + 0x168],EAX
physicalRuntime_004a1b5c:
    MOV dword ptr [ESP + 0x16c],EAX
physicalRuntime_004a1b63:
    MOV dword ptr [ESP + 0x170],EAX
physicalRuntime_004a1b6a:
    MOV EDX,0x3f800000
physicalRuntime_004a1b6f:
    MOV dword ptr [ESP + 0x164],EDX
physicalRuntime_004a1b76:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a1b7c:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a1b82:
    FXCH ST(2)
physicalRuntime_004a1b84:
    FCOM dword ptr [physicalRuntimeConstant008fafa0]
physicalRuntime_004a1b8a:
    FNSTSW AX
physicalRuntime_004a1b8c:
    SAHF
physicalRuntime_004a1b8d:
    JZ physicalRuntime_004a201c
physicalRuntime_004a1b93:
    FSTP ST(2)
physicalRuntime_004a1b95:
    FSTP ST(0)
physicalRuntime_004a1b97:
    FSINCOS
physicalRuntime_004a1b99:
    FLD ST(0)
physicalRuntime_004a1b9b:
    FLD ST(2)
physicalRuntime_004a1b9d:
    FXCH ST(2)
physicalRuntime_004a1b9f:
    FST dword ptr [ESP + 0x154]
physicalRuntime_004a1ba6:
    FXCH ST(2)
physicalRuntime_004a1ba8:
    FCHS
physicalRuntime_004a1baa:
    FXCH ST(2)
physicalRuntime_004a1bac:
    FST dword ptr [ESP + 0x144]
physicalRuntime_004a1bb3:
    FXCH ST(3)
physicalRuntime_004a1bb5:
    FST dword ptr [ESP + 0x150]
physicalRuntime_004a1bbc:
    FXCH ST(2)
physicalRuntime_004a1bbe:
    FST dword ptr [ESP + 0x28]
physicalRuntime_004a1bc2:
    FSTP dword ptr [ESP + 0x148]
physicalRuntime_004a1bc9:
    FXCH ST(1)
physicalRuntime_004a1bcb:
    FST dword ptr [ESP + 0x50]
physicalRuntime_004a1bcf:
    MOV EAX,dword ptr [ESP + 0x1b8]
physicalRuntime_004a1bd6:
    FXCH ST(2)
physicalRuntime_004a1bd8:
    FST dword ptr [ESP + 0x4c]
physicalRuntime_004a1bdc:
    FXCH ST(1)
physicalRuntime_004a1bde:
    FST dword ptr [ESP + 0x48]
physicalRuntime_004a1be2:
    FLD dword ptr [EAX + 0x40]
physicalRuntime_004a1be5:
    FMUL ST(1), ST(0)
physicalRuntime_004a1be7:
    FLD dword ptr [EAX + 0x4c]
physicalRuntime_004a1bea:
    FMUL ST(3), ST(0)
physicalRuntime_004a1bec:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004a1bf0:
    FMUL st(0), ST(1)
physicalRuntime_004a1bf2:
    FADDP ST(3), ST(0)
physicalRuntime_004a1bf4:
    FLD dword ptr [EAX + 0x58]
physicalRuntime_004a1bf7:
    FLD ST(0)
physicalRuntime_004a1bf9:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_004a1c00:
    FMUL ST(1), ST(0)
physicalRuntime_004a1c02:
    FXCH ST(1)
physicalRuntime_004a1c04:
    FADDP ST(5), ST(0)
physicalRuntime_004a1c06:
    FXCH ST(4)
physicalRuntime_004a1c08:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_004a1c0c:
    FLD ST(5)
physicalRuntime_004a1c0e:
    FMUL st(0), ST(3)
physicalRuntime_004a1c10:
    FADDP ST(5), ST(0)
physicalRuntime_004a1c12:
    FLD ST(0)
physicalRuntime_004a1c14:
    FLD ST(2)
physicalRuntime_004a1c16:
    FXCH ST(1)
physicalRuntime_004a1c18:
    FMUL dword ptr [ESP + 0x158]
physicalRuntime_004a1c1f:
    FADDP ST(6), ST(0)
physicalRuntime_004a1c21:
    FLD ST(3)
physicalRuntime_004a1c23:
    FXCH ST(6)
physicalRuntime_004a1c25:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_004a1c29:
    FXCH ST(5)
physicalRuntime_004a1c2b:
    FMUL dword ptr [ESP + 0x15c]
physicalRuntime_004a1c32:
    FLD dword ptr [ESP + 0x160]
physicalRuntime_004a1c39:
    FMUL ST(6), ST(0)
physicalRuntime_004a1c3b:
    FXCH ST(6)
physicalRuntime_004a1c3d:
    FADDP ST(1), ST(0)
physicalRuntime_004a1c3f:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a1c45:
    FMUL st(0), ST(2)
physicalRuntime_004a1c47:
    FADDP ST(1), ST(0)
physicalRuntime_004a1c49:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_004a1c4d:
    FXCH ST(2)
physicalRuntime_004a1c4f:
    FMUL dword ptr [ESP + 0x168]
physicalRuntime_004a1c56:
    FADD dword ptr [EAX + 0x64]
physicalRuntime_004a1c59:
    FXCH ST(1)
physicalRuntime_004a1c5b:
    FMUL dword ptr [ESP + 0x16c]
physicalRuntime_004a1c62:
    FADDP ST(1), ST(0)
physicalRuntime_004a1c64:
    FXCH ST(1)
physicalRuntime_004a1c66:
    FMUL dword ptr [ESP + 0x170]
physicalRuntime_004a1c6d:
    FADDP ST(1), ST(0)
physicalRuntime_004a1c6f:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_004a1c73:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_004a1c77:
    FLD dword ptr [EAX + 0x44]
physicalRuntime_004a1c7a:
    FMUL ST(1), ST(0)
physicalRuntime_004a1c7c:
    FMUL ST(4), ST(0)
physicalRuntime_004a1c7e:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004a1c82:
    FLD dword ptr [EAX + 0x50]
physicalRuntime_004a1c85:
    FMUL ST(1), ST(0)
physicalRuntime_004a1c87:
    FXCH ST(1)
physicalRuntime_004a1c89:
    FADDP ST(3), ST(0)
physicalRuntime_004a1c8b:
    FLD dword ptr [EAX + 0x5c]
physicalRuntime_004a1c8e:
    FLD ST(0)
physicalRuntime_004a1c90:
    FMUL st(0), ST(5)
physicalRuntime_004a1c92:
    FADDP ST(4), ST(0)
physicalRuntime_004a1c94:
    FLD ST(0)
physicalRuntime_004a1c96:
    FXCH ST(4)
physicalRuntime_004a1c98:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_004a1c9c:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_004a1ca0:
    FMUL st(0), ST(2)
physicalRuntime_004a1ca2:
    FADDP ST(7), ST(0)
physicalRuntime_004a1ca4:
    FLD dword ptr [ESP + 0x158]
physicalRuntime_004a1cab:
    FMUL ST(4), ST(0)
physicalRuntime_004a1cad:
    FXCH ST(4)
physicalRuntime_004a1caf:
    FADDP ST(7), ST(0)
physicalRuntime_004a1cb1:
    FXCH ST(6)
physicalRuntime_004a1cb3:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_004a1cb7:
    FLD ST(1)
physicalRuntime_004a1cb9:
    FLD ST(1)
physicalRuntime_004a1cbb:
    FXCH ST(1)
physicalRuntime_004a1cbd:
    FMUL dword ptr [ESP + 0x15c]
physicalRuntime_004a1cc4:
    FXCH ST(1)
physicalRuntime_004a1cc6:
    FMUL st(0), ST(6)
physicalRuntime_004a1cc8:
    FADDP ST(1), ST(0)
physicalRuntime_004a1cca:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a1cd0:
    FMUL st(0), ST(7)
physicalRuntime_004a1cd2:
    FADDP ST(1), ST(0)
physicalRuntime_004a1cd4:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_004a1cd8:
    FLD dword ptr [ESP + 0x168]
physicalRuntime_004a1cdf:
    FMUL ST(2), ST(0)
physicalRuntime_004a1ce1:
    FXCH ST(2)
physicalRuntime_004a1ce3:
    FADD dword ptr [EAX + 0x68]
physicalRuntime_004a1ce6:
    FXCH ST(1)
physicalRuntime_004a1ce8:
    FMUL dword ptr [ESP + 0x16c]
physicalRuntime_004a1cef:
    FADDP ST(1), ST(0)
physicalRuntime_004a1cf1:
    FXCH ST(5)
physicalRuntime_004a1cf3:
    FMUL dword ptr [ESP + 0x170]
physicalRuntime_004a1cfa:
    FADDP ST(5), ST(0)
physicalRuntime_004a1cfc:
    FXCH ST(4)
physicalRuntime_004a1cfe:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_004a1d02:
    FLD dword ptr [EAX + 0x48]
physicalRuntime_004a1d05:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_004a1d09:
    FMUL st(0), ST(1)
physicalRuntime_004a1d0b:
    FLD dword ptr [EAX + 0x54]
physicalRuntime_004a1d0e:
    FMUL ST(5), ST(0)
physicalRuntime_004a1d10:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004a1d14:
    FMUL st(0), ST(1)
physicalRuntime_004a1d16:
    FADDP ST(2), ST(0)
physicalRuntime_004a1d18:
    FLD dword ptr [EAX + 0x60]
physicalRuntime_004a1d1b:
    FMUL ST(5), ST(0)
physicalRuntime_004a1d1d:
    FXCH ST(5)
physicalRuntime_004a1d1f:
    FADDP ST(2), ST(0)
physicalRuntime_004a1d21:
    FXCH ST(1)
physicalRuntime_004a1d23:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_004a1d27:
    FXCH ST(2)
physicalRuntime_004a1d29:
    FMUL st(0), ST(3)
physicalRuntime_004a1d2b:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_004a1d2f:
    FMUL st(0), ST(2)
physicalRuntime_004a1d31:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_004a1d35:
    FMUL st(0), ST(4)
physicalRuntime_004a1d37:
    FADDP ST(1), ST(0)
physicalRuntime_004a1d39:
    FADDP ST(1), ST(0)
physicalRuntime_004a1d3b:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_004a1d3f:
    FLD dword ptr [ESP + 0x15c]
physicalRuntime_004a1d46:
    FMUL st(0), ST(1)
physicalRuntime_004a1d48:
    FADDP ST(4), ST(0)
physicalRuntime_004a1d4a:
    FLD dword ptr [physicalRuntimeConstant008faf9c]
physicalRuntime_004a1d50:
    FMUL st(0), ST(3)
physicalRuntime_004a1d52:
    FADDP ST(4), ST(0)
physicalRuntime_004a1d54:
    FXCH ST(3)
physicalRuntime_004a1d56:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004a1d5a:
    FXCH ST(3)
physicalRuntime_004a1d5c:
    FMULP ST(2), ST(0)
physicalRuntime_004a1d5e:
    FXCH ST(1)
physicalRuntime_004a1d60:
    FADD dword ptr [EAX + 0x6c]
physicalRuntime_004a1d63:
    FXCH ST(2)
physicalRuntime_004a1d65:
    FMUL dword ptr [ESP + 0x16c]
physicalRuntime_004a1d6c:
    FADDP ST(2), ST(0)
physicalRuntime_004a1d6e:
    FMUL dword ptr [ESP + 0x170]
physicalRuntime_004a1d75:
    FADDP ST(1), ST(0)
physicalRuntime_004a1d77:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_004a1d7b:
    FLD dword ptr [ESI + EBP*0x1 + 0x14]
physicalRuntime_004a1d7f:
    FLD ST(0)
physicalRuntime_004a1d81:
    FLD dword ptr [ESI + EBP*0x1 + 0x18]
physicalRuntime_004a1d85:
    FLD ST(0)
physicalRuntime_004a1d87:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_004a1d8b:
    FMUL ST(3), ST(0)
physicalRuntime_004a1d8d:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_004a1d91:
    FMUL ST(2), ST(0)
physicalRuntime_004a1d93:
    FXCH ST(2)
physicalRuntime_004a1d95:
    FADDP ST(4), ST(0)
physicalRuntime_004a1d97:
    FLD dword ptr [ESI + EBP*0x1 + 0x1c]
physicalRuntime_004a1d9b:
    FLD ST(0)
physicalRuntime_004a1d9d:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_004a1da1:
    FMUL ST(1), ST(0)
physicalRuntime_004a1da3:
    FXCH ST(1)
physicalRuntime_004a1da5:
    FADDP ST(6), ST(0)
physicalRuntime_004a1da7:
    FXCH ST(5)
physicalRuntime_004a1da9:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_004a1db0:
    MOV EDX,dword ptr [ESP + 0x84]
physicalRuntime_004a1db7:
    FLD dword ptr [ESI + EBP*0x1 + 0x20]
physicalRuntime_004a1dbb:
    FMUL st(0), ST(2)
physicalRuntime_004a1dbd:
    FLD dword ptr [ESI + EBP*0x1 + 0x24]
physicalRuntime_004a1dc1:
    FMUL st(0), ST(4)
physicalRuntime_004a1dc3:
    FADDP ST(1), ST(0)
physicalRuntime_004a1dc5:
    FLD dword ptr [ESI + EBP*0x1 + 0x28]
physicalRuntime_004a1dc9:
    FMUL st(0), ST(6)
physicalRuntime_004a1dcb:
    FADDP ST(1), ST(0)
physicalRuntime_004a1dcd:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_004a1dd4:
    MOV EDI,dword ptr [ESP + 0x90]
physicalRuntime_004a1ddb:
    FLD dword ptr [ESI + EBP*0x1 + 0x2c]
physicalRuntime_004a1ddf:
    FMUL st(0), ST(2)
physicalRuntime_004a1de1:
    FLD dword ptr [ESI + EBP*0x1 + 0x30]
physicalRuntime_004a1de5:
    FMUL st(0), ST(4)
physicalRuntime_004a1de7:
    FADDP ST(1), ST(0)
physicalRuntime_004a1de9:
    FLD dword ptr [ESI + EBP*0x1 + 0x34]
physicalRuntime_004a1ded:
    FMUL st(0), ST(6)
physicalRuntime_004a1def:
    FADDP ST(1), ST(0)
physicalRuntime_004a1df1:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_004a1df8:
    FLD dword ptr [ESI + EBP*0x1 + 0x38]
physicalRuntime_004a1dfc:
    FMUL ST(2), ST(0)
physicalRuntime_004a1dfe:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_004a1e02:
    FADDP ST(3), ST(0)
physicalRuntime_004a1e04:
    FLD dword ptr [ESI + EBP*0x1 + 0x3c]
physicalRuntime_004a1e08:
    FMUL ST(4), ST(0)
physicalRuntime_004a1e0a:
    FXCH ST(4)
physicalRuntime_004a1e0c:
    FADDP ST(3), ST(0)
physicalRuntime_004a1e0e:
    FLD dword ptr [ESI + EBP*0x1 + 0x40]
physicalRuntime_004a1e12:
    FMUL ST(6), ST(0)
physicalRuntime_004a1e14:
    FXCH ST(6)
physicalRuntime_004a1e16:
    FADDP ST(3), ST(0)
physicalRuntime_004a1e18:
    FXCH ST(2)
physicalRuntime_004a1e1a:
    FSTP dword ptr [ESP + 0xa8]
physicalRuntime_004a1e21:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004a1e25:
    FMUL ST(6), ST(0)
physicalRuntime_004a1e27:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004a1e2b:
    FMUL ST(5), ST(0)
physicalRuntime_004a1e2d:
    FXCH ST(5)
physicalRuntime_004a1e2f:
    FADDP ST(7), ST(0)
physicalRuntime_004a1e31:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004a1e35:
    FMUL ST(2), ST(0)
physicalRuntime_004a1e37:
    FXCH ST(2)
physicalRuntime_004a1e39:
    FADDP ST(7), ST(0)
physicalRuntime_004a1e3b:
    FXCH ST(6)
physicalRuntime_004a1e3d:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_004a1e44:
    MOV ECX,dword ptr [ESP + 0x88]
physicalRuntime_004a1e4b:
    FLD dword ptr [ESI + EBP*0x1 + 0x20]
physicalRuntime_004a1e4f:
    FMUL st(0), ST(6)
physicalRuntime_004a1e51:
    FLD dword ptr [ESI + EBP*0x1 + 0x24]
physicalRuntime_004a1e55:
    FMUL st(0), ST(5)
physicalRuntime_004a1e57:
    FADDP ST(1), ST(0)
physicalRuntime_004a1e59:
    FLD dword ptr [ESI + EBP*0x1 + 0x28]
physicalRuntime_004a1e5d:
    FMUL st(0), ST(2)
physicalRuntime_004a1e5f:
    FADDP ST(1), ST(0)
physicalRuntime_004a1e61:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_004a1e68:
    MOV EAX,dword ptr [ESP + 0x94]
physicalRuntime_004a1e6f:
    FLD dword ptr [ESI + EBP*0x1 + 0x2c]
physicalRuntime_004a1e73:
    FMUL st(0), ST(6)
physicalRuntime_004a1e75:
    FXCH ST(2)
physicalRuntime_004a1e77:
    FMUL ST(6), ST(0)
physicalRuntime_004a1e79:
    FLD dword ptr [ESI + EBP*0x1 + 0x30]
physicalRuntime_004a1e7d:
    FMUL st(0), ST(5)
physicalRuntime_004a1e7f:
    FADDP ST(3), ST(0)
physicalRuntime_004a1e81:
    FLD dword ptr [ESI + EBP*0x1 + 0x34]
physicalRuntime_004a1e85:
    FMUL st(0), ST(2)
physicalRuntime_004a1e87:
    FADDP ST(3), ST(0)
physicalRuntime_004a1e89:
    FXCH ST(2)
physicalRuntime_004a1e8b:
    FSTP dword ptr [ESP + 0xa0]
physicalRuntime_004a1e92:
    FXCH ST(2)
physicalRuntime_004a1e94:
    FMUL ST(3), ST(0)
physicalRuntime_004a1e96:
    FXCH ST(2)
physicalRuntime_004a1e98:
    FMUL st(0), ST(4)
physicalRuntime_004a1e9a:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004a1e9e:
    FADDP ST(6), ST(0)
physicalRuntime_004a1ea0:
    FXCH ST(3)
physicalRuntime_004a1ea2:
    FADDP ST(5), ST(0)
physicalRuntime_004a1ea4:
    FXCH ST(2)
physicalRuntime_004a1ea6:
    FADDP ST(4), ST(0)
physicalRuntime_004a1ea8:
    FXCH ST(3)
physicalRuntime_004a1eaa:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_004a1eb1:
    FLD dword ptr [ESI + EBP*0x1 + 0x14]
physicalRuntime_004a1eb5:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_004a1eb9:
    FMUL ST(1), ST(0)
physicalRuntime_004a1ebb:
    FLD dword ptr [ESI + EBP*0x1 + 0x18]
physicalRuntime_004a1ebf:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_004a1ec3:
    FMUL ST(1), ST(0)
physicalRuntime_004a1ec5:
    FXCH ST(1)
physicalRuntime_004a1ec7:
    FADDP ST(3), ST(0)
physicalRuntime_004a1ec9:
    FLD dword ptr [ESI + EBP*0x1 + 0x1c]
physicalRuntime_004a1ecd:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004a1ed1:
    FMUL ST(1), ST(0)
physicalRuntime_004a1ed3:
    FXCH ST(1)
physicalRuntime_004a1ed5:
    FADDP ST(4), ST(0)
physicalRuntime_004a1ed7:
    FXCH ST(3)
physicalRuntime_004a1ed9:
    FSTP dword ptr [ESP + 0x8c]
physicalRuntime_004a1ee0:
    MOV EBX,dword ptr [ESP + 0x8c]
physicalRuntime_004a1ee7:
    FLD dword ptr [ESI + EBP*0x1 + 0x20]
physicalRuntime_004a1eeb:
    FMUL st(0), ST(2)
physicalRuntime_004a1eed:
    FLD dword ptr [ESI + EBP*0x1 + 0x24]
physicalRuntime_004a1ef1:
    FMUL st(0), ST(2)
physicalRuntime_004a1ef3:
    FADDP ST(1), ST(0)
physicalRuntime_004a1ef5:
    FLD dword ptr [ESI + EBP*0x1 + 0x28]
physicalRuntime_004a1ef9:
    FMUL st(0), ST(4)
physicalRuntime_004a1efb:
    FADDP ST(1), ST(0)
physicalRuntime_004a1efd:
    FSTP dword ptr [ESP + 0x98]
physicalRuntime_004a1f04:
    FLD dword ptr [ESI + EBP*0x1 + 0x2c]
physicalRuntime_004a1f08:
    FMUL st(0), ST(2)
physicalRuntime_004a1f0a:
    FXCH ST(4)
physicalRuntime_004a1f0c:
    FMULP ST(2), ST(0)
physicalRuntime_004a1f0e:
    FLD dword ptr [ESI + EBP*0x1 + 0x30]
physicalRuntime_004a1f12:
    FMUL st(0), ST(1)
physicalRuntime_004a1f14:
    FADDP ST(4), ST(0)
physicalRuntime_004a1f16:
    FLD dword ptr [ESI + EBP*0x1 + 0x34]
physicalRuntime_004a1f1a:
    FMUL st(0), ST(3)
physicalRuntime_004a1f1c:
    FADDP ST(4), ST(0)
physicalRuntime_004a1f1e:
    FXCH ST(3)
physicalRuntime_004a1f20:
    FSTP dword ptr [ESP + 0xa4]
physicalRuntime_004a1f27:
    FXCH ST(4)
physicalRuntime_004a1f29:
    FMULP ST(2), ST(0)
physicalRuntime_004a1f2b:
    FMULP ST(2), ST(0)
physicalRuntime_004a1f2d:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004a1f31:
    FADDP ST(3), ST(0)
physicalRuntime_004a1f33:
    FADDP ST(2), ST(0)
physicalRuntime_004a1f35:
    FADDP ST(1), ST(0)
physicalRuntime_004a1f37:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_004a1f3e:
    MOV dword ptr [ESI + EBP*0x1 + 0x44],EDX
physicalRuntime_004a1f42:
    MOV dword ptr [ESI + EBP*0x1 + 0x48],ECX
physicalRuntime_004a1f46:
    MOV dword ptr [ESI + EBP*0x1 + 0x4c],EBX
physicalRuntime_004a1f4a:
    MOV dword ptr [ESI + EBP*0x1 + 0x50],EDI
physicalRuntime_004a1f4e:
    MOV dword ptr [ESI + EBP*0x1 + 0x54],EAX
physicalRuntime_004a1f52:
    MOV EAX,dword ptr [ESP + 0x98]
physicalRuntime_004a1f59:
    MOV dword ptr [ESI + EBP*0x1 + 0x58],EAX
physicalRuntime_004a1f5d:
    MOV EAX,dword ptr [ESP + 0x9c]
physicalRuntime_004a1f64:
    MOV dword ptr [ESI + EBP*0x1 + 0x5c],EAX
physicalRuntime_004a1f68:
    MOV EAX,dword ptr [ESP + 0xa0]
physicalRuntime_004a1f6f:
    MOV dword ptr [ESI + EBP*0x1 + 0x60],EAX
physicalRuntime_004a1f73:
    MOV EAX,dword ptr [ESP + 0xa4]
physicalRuntime_004a1f7a:
    MOV dword ptr [ESI + EBP*0x1 + 0x64],EAX
physicalRuntime_004a1f7e:
    MOV EAX,dword ptr [ESP + 0xa8]
physicalRuntime_004a1f85:
    MOV dword ptr [ESI + EBP*0x1 + 0x68],EAX
physicalRuntime_004a1f89:
    MOV EAX,dword ptr [ESP + 0xac]
physicalRuntime_004a1f90:
    MOV dword ptr [ESI + EBP*0x1 + 0x6c],EAX
physicalRuntime_004a1f94:
    MOV EAX,dword ptr [ESP + 0xb0]
physicalRuntime_004a1f9b:
    MOV dword ptr [ESI + EBP*0x1 + 0x70],EAX
physicalRuntime_004a1f9f:
    ADD ESP,0x1a4
physicalRuntime_004a1fa5:
    POP EBX
physicalRuntime_004a1fa6:
    POP EBP
physicalRuntime_004a1fa7:
    POP ESI
physicalRuntime_004a1fa8:
    POP EDI
physicalRuntime_004a1fa9:
    RET 0x4
physicalRuntime_004a1fac:
    LEA EAX,[EBP + ESI*0x1 + 0x44]
physicalRuntime_004a1fb0:
    MOV ECX,EDI
physicalRuntime_004a1fb2:
    MOV EDX,dword ptr [ESI + EBP*0x1 + 0x90]
physicalRuntime_004a1fb9:
    PUSH EAX
physicalRuntime_004a1fba:
    CALL Native0050bd48
physicalRuntime_004a1fbf:
    ADD ESP,0x1a4
physicalRuntime_004a1fc5:
    POP EBX
physicalRuntime_004a1fc6:
    POP EBP
physicalRuntime_004a1fc7:
    POP ESI
physicalRuntime_004a1fc8:
    POP EDI
physicalRuntime_004a1fc9:
    RET 0x4
physicalRuntime_004a1fcc:
    FSTP ST(0)
physicalRuntime_004a1fce:
    MOV dword ptr [ESP + 0xe4],EDX
physicalRuntime_004a1fd5:
    MOV dword ptr [ESP + 0xf4],EDX
physicalRuntime_004a1fdc:
    FLD dword ptr [ESP + 0xf0]
physicalRuntime_004a1fe3:
    FLD dword ptr [ESP + 0xe8]
physicalRuntime_004a1fea:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004a1fee:
    JMP physicalRuntime_004a1750
physicalRuntime_004a1ff3:
    FSTP ST(0)
physicalRuntime_004a1ff5:
    MOV dword ptr [ESP + 0xb4],EDX
physicalRuntime_004a1ffc:
    MOV dword ptr [ESP + 0xd4],EDX
physicalRuntime_004a2003:
    FLD dword ptr [ESP + 0xbc]
physicalRuntime_004a200a:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_004a2011:
    FXCH ST(1)
physicalRuntime_004a2013:
    FXCH ST(2)
physicalRuntime_004a2015:
    FXCH ST(1)
physicalRuntime_004a2017:
    JMP physicalRuntime_004a14e7
physicalRuntime_004a201c:
    FSTP ST(0)
physicalRuntime_004a201e:
    MOV dword ptr [ESP + 0x144],EDX
physicalRuntime_004a2025:
    MOV dword ptr [ESP + 0x154],EDX
physicalRuntime_004a202c:
    FLD dword ptr [ESP + 0x150]
physicalRuntime_004a2033:
    FLD dword ptr [ESP + 0x148]
physicalRuntime_004a203a:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_004a203e:
    FXCH ST(1)
physicalRuntime_004a2040:
    FXCH ST(2)
physicalRuntime_004a2042:
    JMP physicalRuntime_004a1bc9
physicalRuntime_004a2047:
    FSTP ST(0)
physicalRuntime_004a2049:
    MOV dword ptr [ESP + 0x174],EDX
physicalRuntime_004a2050:
    MOV dword ptr [ESP + 0x184],EDX
physicalRuntime_004a2057:
    FLD dword ptr [ESP + 0x180]
physicalRuntime_004a205e:
    FLD dword ptr [ESP + 0x178]
physicalRuntime_004a2065:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_004a2069:
    FXCH ST(1)
physicalRuntime_004a206b:
    FXCH ST(2)
physicalRuntime_004a206d:
    JMP physicalRuntime_004a101a
