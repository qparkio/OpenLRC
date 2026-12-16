//Complete original0046ff38; recovery\native\output\garage_physical_runtime_dependencies\function_0046ff38.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046ff38:
    PUSH EDI
physicalRuntime_0046ff39:
    PUSH ESI
physicalRuntime_0046ff3a:
    PUSH EBP
physicalRuntime_0046ff3b:
    PUSH EBX
physicalRuntime_0046ff3c:
    SUB ESP,0x20
physicalRuntime_0046ff3f:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_0046ff43:
    MOV EBP,dword ptr [ESP + 0x38]
physicalRuntime_0046ff47:
    MOV EAX,dword ptr [ESP + 0x3c]
physicalRuntime_0046ff4b:
    FLD dword ptr [physicalRuntimeConstant008fa958]
physicalRuntime_0046ff51:
    XOR EBX,EBX
physicalRuntime_0046ff53:
    MOV dword ptr [EBP],EBX
physicalRuntime_0046ff56:
    MOV dword ptr [EBP + 0x4],EBX
physicalRuntime_0046ff59:
    MOV dword ptr [EBP + 0x8],EBX
physicalRuntime_0046ff5c:
    MOV dword ptr [EDX],EBX
physicalRuntime_0046ff5e:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_0046ff61:
    MOV EBX,dword ptr [EBP + 0x4]
physicalRuntime_0046ff64:
    MOV dword ptr [EDX + 0x4],EBX
physicalRuntime_0046ff67:
    MOV EBX,dword ptr [EBP + 0x8]
physicalRuntime_0046ff6a:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_0046ff6d:
    MOV dword ptr [EDX + 0x8],EBX
physicalRuntime_0046ff70:
    XOR EBX,EBX
physicalRuntime_0046ff72:
    CMP dword ptr [ECX + 0x7c],0x0
physicalRuntime_0046ff76:
    JLE physicalRuntime_0046fff3
physicalRuntime_0046ff78:
    MOV ESI,dword ptr [ESP + 0x44]
physicalRuntime_0046ff7c:
    JMP physicalRuntime_0046ff86
physicalRuntime_0046ff7e:
    FLD dword ptr [EDX]
physicalRuntime_0046ff80:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_0046ff83:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_0046ff86:
    MOV EDI,dword ptr [ECX + 0x80]
physicalRuntime_0046ff8c:
    MOV EDI,dword ptr [EDI + EBX*0x4]
physicalRuntime_0046ff8f:
    ADD EDI,EDI
physicalRuntime_0046ff91:
    ADD EDI,EDI
physicalRuntime_0046ff93:
    ADD EDI,EDI
physicalRuntime_0046ff95:
    INC EBX
physicalRuntime_0046ff96:
    FLD dword ptr [ESI + EDI*0x8 + 0x38]
physicalRuntime_0046ff9a:
    FLD dword ptr [ESI + EDI*0x8 + 0x20]
physicalRuntime_0046ff9e:
    FMUL st(0), ST(1)
physicalRuntime_0046ffa0:
    FADDP ST(4), ST(0)
physicalRuntime_0046ffa2:
    FLD dword ptr [ESI + EDI*0x8 + 0x24]
physicalRuntime_0046ffa6:
    FMUL st(0), ST(1)
physicalRuntime_0046ffa8:
    FADDP ST(3), ST(0)
physicalRuntime_0046ffaa:
    FLD dword ptr [ESI + EDI*0x8 + 0x28]
physicalRuntime_0046ffae:
    FMULP ST(1), ST(0)
physicalRuntime_0046ffb0:
    FADDP ST(1), ST(0)
physicalRuntime_0046ffb2:
    FXCH ST(2)
physicalRuntime_0046ffb4:
    FSTP dword ptr [EDX]
physicalRuntime_0046ffb6:
    FSTP dword ptr [EDX + 0x4]
physicalRuntime_0046ffb9:
    FSTP dword ptr [EDX + 0x8]
physicalRuntime_0046ffbc:
    FLD dword ptr [ESI + EDI*0x8 + 0x38]
physicalRuntime_0046ffc0:
    FLD dword ptr [ESI + EDI*0x8 + 0x2c]
physicalRuntime_0046ffc4:
    FMUL st(0), ST(1)
physicalRuntime_0046ffc6:
    FLD dword ptr [ESI + EDI*0x8 + 0x30]
physicalRuntime_0046ffca:
    FMUL st(0), ST(2)
physicalRuntime_0046ffcc:
    FLD dword ptr [ESI + EDI*0x8 + 0x34]
physicalRuntime_0046ffd0:
    FMULP ST(3), ST(0)
physicalRuntime_0046ffd2:
    FXCH ST(1)
physicalRuntime_0046ffd4:
    FADD dword ptr [EBP]
physicalRuntime_0046ffd7:
    FSTP dword ptr [EBP]
physicalRuntime_0046ffda:
    FADD dword ptr [EBP + 0x4]
physicalRuntime_0046ffdd:
    FSTP dword ptr [EBP + 0x4]
physicalRuntime_0046ffe0:
    FADD dword ptr [EBP + 0x8]
physicalRuntime_0046ffe3:
    FSTP dword ptr [EBP + 0x8]
physicalRuntime_0046ffe6:
    CMP EBX,dword ptr [ECX + 0x7c]
physicalRuntime_0046ffe9:
    JL physicalRuntime_0046ff7e
physicalRuntime_0046ffeb:
    FLD dword ptr [EDX]
physicalRuntime_0046ffed:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_0046fff0:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_0046fff3:
    FLD dword ptr [ECX + 0xe0]
physicalRuntime_0046fff9:
    FMUL ST(3), ST(0)
physicalRuntime_0046fffb:
    FMUL ST(2), ST(0)
physicalRuntime_0046fffd:
    FXCH ST(3)
physicalRuntime_0046ffff:
    FSTP dword ptr [EDX]
physicalRuntime_00470001:
    FMULP ST(2), ST(0)
physicalRuntime_00470003:
    XOR EBX,EBX
physicalRuntime_00470005:
    FSTP dword ptr [EDX + 0x4]
physicalRuntime_00470008:
    FSTP dword ptr [EDX + 0x8]
physicalRuntime_0047000b:
    FLD dword ptr [ECX + 0xe0]
physicalRuntime_00470011:
    FLD dword ptr [EBP]
physicalRuntime_00470014:
    FMUL st(0), ST(1)
physicalRuntime_00470016:
    FSTP dword ptr [EBP]
physicalRuntime_00470019:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_0047001c:
    FMUL st(0), ST(1)
physicalRuntime_0047001e:
    FSTP dword ptr [EBP + 0x4]
physicalRuntime_00470021:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_00470024:
    FMULP ST(1), ST(0)
physicalRuntime_00470026:
    FSTP dword ptr [EBP + 0x8]
physicalRuntime_00470029:
    MOV dword ptr [EAX],EBX
physicalRuntime_0047002b:
    MOV dword ptr [EAX + 0x4],EBX
physicalRuntime_0047002e:
    MOV dword ptr [EAX + 0x8],EBX
physicalRuntime_00470031:
    MOV dword ptr [EAX + 0xc],EBX
physicalRuntime_00470034:
    MOV dword ptr [EAX + 0x10],EBX
physicalRuntime_00470037:
    MOV dword ptr [EAX + 0x14],EBX
physicalRuntime_0047003a:
    MOV dword ptr [EAX + 0x18],EBX
physicalRuntime_0047003d:
    MOV dword ptr [EAX + 0x1c],EBX
physicalRuntime_00470040:
    MOV dword ptr [EAX + 0x20],EBX
physicalRuntime_00470043:
    XOR ESI,ESI
physicalRuntime_00470045:
    CMP dword ptr [ECX + 0x7c],0x0
physicalRuntime_00470049:
    JLE physicalRuntime_00470247
physicalRuntime_0047004f:
    LEA EBP,[EAX + 0x4]
physicalRuntime_00470052:
    LEA EBX,[EAX + 0xc]
physicalRuntime_00470055:
    LEA EDI,[EAX + 0x8]
physicalRuntime_00470058:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0047005b:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0047005e:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_00470061:
    FLD dword ptr [EAX]
physicalRuntime_00470063:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_00470066:
    FLD dword ptr [EAX + 0x20]
physicalRuntime_00470069:
    MOV dword ptr [ESP + 0x8],EBX
physicalRuntime_0047006d:
    MOV dword ptr [ESP + 0xc],EDI
physicalRuntime_00470071:
    MOV dword ptr [ESP + 0x14],EBP
physicalRuntime_00470075:
    MOV EBP,dword ptr [ESP + 0x44]
physicalRuntime_00470079:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0047007d:
    FXCH ST(1)
physicalRuntime_0047007f:
    FSTP dword ptr [ESP]
physicalRuntime_00470082:
    FXCH ST(1)
physicalRuntime_00470084:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_00470088:
    FXCH ST(1)
physicalRuntime_0047008a:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0047008e:
    MOV EDI,dword ptr [ECX + 0x80]
physicalRuntime_00470094:
    MOV EBX,dword ptr [EDI + ESI*0x4]
physicalRuntime_00470097:
    ADD EBX,EBX
physicalRuntime_00470099:
    ADD EBX,EBX
physicalRuntime_0047009b:
    ADD EBX,EBX
physicalRuntime_0047009d:
    FLD dword ptr [EBP + EBX*0x8 + 0x20]
physicalRuntime_004700a1:
    MOV EDI,dword ptr [ESP + 0x14]
physicalRuntime_004700a5:
    INC ESI
physicalRuntime_004700a6:
    FSUB dword ptr [EDX]
physicalRuntime_004700a8:
    FLD dword ptr [EBP + EBX*0x8 + 0x24]
physicalRuntime_004700ac:
    FSUB dword ptr [EDX + 0x4]
physicalRuntime_004700af:
    FLD ST(0)
physicalRuntime_004700b1:
    FMUL st(0), ST(0)
physicalRuntime_004700b3:
    FLD dword ptr [EBP + EBX*0x8 + 0x28]
physicalRuntime_004700b7:
    FLD ST(1)
physicalRuntime_004700b9:
    FXCH ST(1)
physicalRuntime_004700bb:
    FSUB dword ptr [EDX + 0x8]
physicalRuntime_004700be:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_004700c2:
    FMUL st(0), ST(0)
physicalRuntime_004700c4:
    FADD ST(1), ST(0)
physicalRuntime_004700c6:
    FXCH ST(1)
physicalRuntime_004700c8:
    FMUL dword ptr [EBP + EBX*0x8 + 0x38]
physicalRuntime_004700cc:
    FLD dword ptr [ESP]
physicalRuntime_004700cf:
    FADDP ST(1), ST(0)
physicalRuntime_004700d1:
    FLD ST(4)
physicalRuntime_004700d3:
    FMUL st(0), ST(0)
physicalRuntime_004700d5:
    FXCH ST(1)
physicalRuntime_004700d7:
    FST dword ptr [ESP]
physicalRuntime_004700da:
    FXCH ST(1)
physicalRuntime_004700dc:
    FADD ST(2), ST(0)
physicalRuntime_004700de:
    FADDP ST(3), ST(0)
physicalRuntime_004700e0:
    FSTP dword ptr [EAX]
physicalRuntime_004700e2:
    FMUL dword ptr [EBP + EBX*0x8 + 0x38]
physicalRuntime_004700e6:
    FADDP ST(4), ST(0)
physicalRuntime_004700e8:
    FXCH ST(3)
physicalRuntime_004700ea:
    FST dword ptr [EAX + 0x10]
physicalRuntime_004700ed:
    FXCH ST(3)
physicalRuntime_004700ef:
    FMUL dword ptr [EBP + EBX*0x8 + 0x38]
physicalRuntime_004700f3:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004700f7:
    FADDP ST(1), ST(0)
physicalRuntime_004700f9:
    FST dword ptr [ESP + 0x10]
physicalRuntime_004700fd:
    FSTP dword ptr [EAX + 0x20]
physicalRuntime_00470100:
    FLD dword ptr [EBP + EBX*0x8 + 0x38]
physicalRuntime_00470104:
    FMUL st(0), ST(2)
physicalRuntime_00470106:
    FMUL st(0), ST(1)
physicalRuntime_00470108:
    FSUBP ST(4), ST(0)
physicalRuntime_0047010a:
    FXCH ST(3)
physicalRuntime_0047010c:
    FST dword ptr [EDI]
physicalRuntime_0047010e:
    MOV EDI,dword ptr [ESP + 0xc]
physicalRuntime_00470112:
    FLD dword ptr [EBP + EBX*0x8 + 0x38]
physicalRuntime_00470116:
    FMULP ST(2), ST(0)
physicalRuntime_00470118:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0047011c:
    FMUL ST(2), ST(0)
physicalRuntime_0047011e:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_00470122:
    FSUBRP ST(3), ST(0)
physicalRuntime_00470124:
    FXCH ST(2)
physicalRuntime_00470126:
    FST dword ptr [EDI]
physicalRuntime_00470128:
    FLD dword ptr [EBP + EBX*0x8 + 0x38]
physicalRuntime_0047012c:
    FMULP ST(5), ST(0)
physicalRuntime_0047012e:
    FXCH ST(2)
physicalRuntime_00470130:
    FMULP ST(4), ST(0)
physicalRuntime_00470132:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_00470136:
    FSUBRP ST(4), ST(0)
physicalRuntime_00470138:
    FXCH ST(3)
physicalRuntime_0047013a:
    FST dword ptr [ESP + 0x4]
physicalRuntime_0047013e:
    FSTP dword ptr [EAX + 0x14]
physicalRuntime_00470141:
    CMP ESI,dword ptr [ECX + 0x7c]
physicalRuntime_00470144:
    FXCH ST(1)
physicalRuntime_00470146:
    JL physicalRuntime_00470088
physicalRuntime_0047014c:
    FSTP ST(1)
physicalRuntime_0047014e:
    FSTP ST(0)
physicalRuntime_00470150:
    MOV EBX,dword ptr [ESP + 0x8]
physicalRuntime_00470154:
    FSTP dword ptr [EAX + 0xc]
physicalRuntime_00470157:
    MOV EBP,dword ptr [EAX + 0x8]
physicalRuntime_0047015a:
    MOV ESI,dword ptr [ESP + 0x40]
physicalRuntime_0047015e:
    MOV dword ptr [EAX + 0x18],EBP
physicalRuntime_00470161:
    MOV EBX,dword ptr [EBX + 0x8]
physicalRuntime_00470164:
    MOV dword ptr [EAX + 0x1c],EBX
physicalRuntime_00470167:
    XOR EAX,EAX
physicalRuntime_00470169:
    FLD dword ptr [physicalRuntimeConstant008fa958]
physicalRuntime_0047016f:
    MOV dword ptr [ESI],EAX
physicalRuntime_00470171:
    FLD dword ptr [physicalRuntimeConstant008fa958]
physicalRuntime_00470177:
    MOV dword ptr [ESI + 0x4],EAX
physicalRuntime_0047017a:
    FLD dword ptr [physicalRuntimeConstant008fa958]
physicalRuntime_00470180:
    MOV dword ptr [ESI + 0x8],EAX
physicalRuntime_00470183:
    XOR EAX,EAX
physicalRuntime_00470185:
    CMP dword ptr [ECX + 0x7c],0x0
physicalRuntime_00470189:
    JLE physicalRuntime_00470252
physicalRuntime_0047018f:
    FSTP dword ptr [ESP]
physicalRuntime_00470192:
    MOV ESI,dword ptr [ESP + 0x44]
physicalRuntime_00470196:
    MOV EDI,dword ptr [ESP + 0x40]
physicalRuntime_0047019a:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0047019e:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_004701a2:
    MOV EBX,dword ptr [ECX + 0x80]
physicalRuntime_004701a8:
    MOV EBP,dword ptr [EBX + EAX*0x4]
physicalRuntime_004701ab:
    ADD EBP,EBP
physicalRuntime_004701ad:
    ADD EBP,EBP
physicalRuntime_004701af:
    ADD EBP,EBP
physicalRuntime_004701b1:
    FLD dword ptr [ESI + EBP*0x8 + 0x20]
physicalRuntime_004701b5:
    INC EAX
physicalRuntime_004701b6:
    FLD dword ptr [EDX]
physicalRuntime_004701b8:
    FSUBR st(0), ST(1)
physicalRuntime_004701ba:
    FLD dword ptr [ESI + EBP*0x8 + 0x24]
physicalRuntime_004701be:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_004701c1:
    FSUBR st(0), ST(1)
physicalRuntime_004701c3:
    FLD ST(0)
physicalRuntime_004701c5:
    FLD dword ptr [ESI + EBP*0x8 + 0x28]
physicalRuntime_004701c9:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_004701cc:
    FSUBR st(0), ST(1)
physicalRuntime_004701ce:
    FLD ST(0)
physicalRuntime_004701d0:
    FXCH ST(7)
physicalRuntime_004701d2:
    FSUB dword ptr [ESI + EBP*0x8 + 0x2c]
physicalRuntime_004701d6:
    FMUL ST(1), ST(0)
physicalRuntime_004701d8:
    FMULP ST(4), ST(0)
physicalRuntime_004701da:
    FXCH ST(4)
physicalRuntime_004701dc:
    FSUB dword ptr [ESI + EBP*0x8 + 0x30]
physicalRuntime_004701e0:
    FMUL ST(6), ST(0)
physicalRuntime_004701e2:
    FXCH ST(1)
physicalRuntime_004701e4:
    FSUB dword ptr [ESI + EBP*0x8 + 0x34]
physicalRuntime_004701e8:
    FMUL ST(2), ST(0)
physicalRuntime_004701ea:
    FXCH ST(6)
physicalRuntime_004701ec:
    FSUBP ST(2), ST(0)
physicalRuntime_004701ee:
    FXCH ST(4)
physicalRuntime_004701f0:
    FMUL ST(5), ST(0)
physicalRuntime_004701f2:
    FXCH ST(5)
physicalRuntime_004701f4:
    FSUBP ST(3), ST(0)
physicalRuntime_004701f6:
    FXCH ST(3)
physicalRuntime_004701f8:
    FMULP ST(4), ST(0)
physicalRuntime_004701fa:
    FSUBP ST(3), ST(0)
physicalRuntime_004701fc:
    FXCH ST(1)
physicalRuntime_004701fe:
    FMUL dword ptr [ESI + EBP*0x8 + 0x38]
physicalRuntime_00470202:
    FXCH ST(1)
physicalRuntime_00470204:
    FMUL dword ptr [ESI + EBP*0x8 + 0x38]
physicalRuntime_00470208:
    FXCH ST(2)
physicalRuntime_0047020a:
    FMUL dword ptr [ESI + EBP*0x8 + 0x38]
physicalRuntime_0047020e:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_00470212:
    FADDP ST(2), ST(0)
physicalRuntime_00470214:
    FXCH ST(1)
physicalRuntime_00470216:
    FST dword ptr [EDI]
physicalRuntime_00470218:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0047021c:
    FADDP ST(3), ST(0)
physicalRuntime_0047021e:
    FXCH ST(2)
physicalRuntime_00470220:
    FST dword ptr [ESP + 0x4]
physicalRuntime_00470224:
    FSTP dword ptr [EDI + 0x4]
physicalRuntime_00470227:
    FLD dword ptr [ESP]
physicalRuntime_0047022a:
    FADDP ST(1), ST(0)
physicalRuntime_0047022c:
    FST dword ptr [ESP]
physicalRuntime_0047022f:
    FSTP dword ptr [EDI + 0x8]
physicalRuntime_00470232:
    CMP EAX,dword ptr [ECX + 0x7c]
physicalRuntime_00470235:
    JL physicalRuntime_0047019e
physicalRuntime_0047023b:
    FSTP ST(0)
physicalRuntime_0047023d:
    ADD ESP,0x20
physicalRuntime_00470240:
    POP EBX
physicalRuntime_00470241:
    POP EBP
physicalRuntime_00470242:
    POP ESI
physicalRuntime_00470243:
    POP EDI
physicalRuntime_00470244:
    RET 0x14
physicalRuntime_00470247:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0047024a:
    LEA EBX,[EAX + 0xc]
physicalRuntime_0047024d:
    JMP physicalRuntime_00470154
physicalRuntime_00470252:
    FSTP ST(1)
physicalRuntime_00470254:
    FSTP ST(0)
physicalRuntime_00470256:
    FSTP ST(0)
physicalRuntime_00470258:
    ADD ESP,0x20
physicalRuntime_0047025b:
    POP EBX
physicalRuntime_0047025c:
    POP EBP
physicalRuntime_0047025d:
    POP ESI
physicalRuntime_0047025e:
    POP EDI
physicalRuntime_0047025f:
    RET 0x14
