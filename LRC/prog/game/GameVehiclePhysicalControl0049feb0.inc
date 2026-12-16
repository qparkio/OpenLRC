//Native 0049feb0; complete source from output/garage_animation_script_and_ground_distance, no execution.
control_0049feb0:
    PUSH EDI
control_0049feb1:
    PUSH ESI
control_0049feb2:
    PUSH EBP
control_0049feb3:
    PUSH EBX
control_0049feb4:
    SUB ESP,0xbc
control_0049feba:
    XOR EDX,EDX
control_0049febc:
    MOV EAX,dword ptr [ECX + 0x4b8]
control_0049fec2:
    TEST EAX,EAX
control_0049fec4:
    JLE control_004a028e
control_0049feca:
    LEA EAX,[EDX + EDX*0x4]
control_0049fecd:
    ADD EAX,EAX
control_0049fecf:
    ADD EAX,EAX
control_0049fed1:
    LEA EBX,[EAX + EAX*0x1]
control_0049fed4:
    ADD EBX,EBX
control_0049fed6:
    ADD EBX,EBX
control_0049fed8:
    ADD EBX,EBX
control_0049feda:
    SUB EBX,EAX
control_0049fedc:
    MOV dword ptr [ESP + 0x4],EDX
control_0049fee0:
    MOV dword ptr [ESP],ECX
control_0049fee3:
    MOV EAX,dword ptr [ESP]
control_0049fee6:
    MOV EBP,dword ptr [EAX + 0x4bc]
control_0049feec:
    MOV EDI,dword ptr [EBX + EBP*0x1 + 0x94]
control_0049fef3:
    LEA ESI,[EDI + EDI*0x1]
control_0049fef6:
    ADD ESI,ESI
control_0049fef8:
    SUB ESI,EDI
control_0049fefa:
    LEA EDX,[EDI + ESI*0x4]
control_0049fefd:
    LEA ESI,[EDI + EDX*0x4]
control_0049ff00:
    LEA ECX,[ESI + ESI*0x1]
control_0049ff03:
    ADD ECX,ECX
control_0049ff05:
    ADD ECX,ECX
control_0049ff07:
    MOV EDI,dword ptr [EAX + 0x1f4]
control_0049ff0d:
    ADD ECX,EDI
control_0049ff0f:
    LEA EDX,[ESP + 0x8c]
control_0049ff16:
    PUSH dword ptr [EAX + 0x1c4]
control_0049ff1c:
    PUSH EDX
control_0049ff1d:
    CALL VehicleBodyTransform
control_0049ff22:
    FLD dword ptr [ESP + 0x8c]
control_0049ff29:
    FLD ST(0)
control_0049ff2b:
    FLD dword ptr [EDI + ESI*0x8 + 0xa8]
control_0049ff32:
    FMUL ST(1), ST(0)
control_0049ff34:
    FLD dword ptr [ESP + 0x98]
control_0049ff3b:
    FLD ST(0)
control_0049ff3d:
    FLD dword ptr [EDI + ESI*0x8 + 0xac]
control_0049ff44:
    FMUL ST(1), ST(0)
control_0049ff46:
    FXCH ST(1)
control_0049ff48:
    FADDP ST(4), ST(0)
control_0049ff4a:
    FLD dword ptr [ESP + 0xa4]
control_0049ff51:
    FLD ST(0)
control_0049ff53:
    FLD ST(1)
control_0049ff55:
    FXCH ST(1)
control_0049ff57:
    FMUL dword ptr [EDI + ESI*0x8 + 0xb0]
control_0049ff5e:
    FADDP ST(6), ST(0)
control_0049ff60:
    FLD ST(3)
control_0049ff62:
    FXCH ST(6)
control_0049ff64:
    FSTP dword ptr [ESP + 0x50]
control_0049ff68:
    FLD ST(6)
control_0049ff6a:
    FMUL dword ptr [EDI + ESI*0x8 + 0xb4]
control_0049ff71:
    FXCH ST(6)
control_0049ff73:
    FMUL dword ptr [EDI + ESI*0x8 + 0xb8]
control_0049ff7a:
    FADDP ST(6), ST(0)
control_0049ff7c:
    FLD ST(1)
control_0049ff7e:
    FMUL dword ptr [EDI + ESI*0x8 + 0xbc]
control_0049ff85:
    FADDP ST(6), ST(0)
control_0049ff87:
    FLD ST(6)
control_0049ff89:
    FXCH ST(6)
control_0049ff8b:
    FSTP dword ptr [ESP + 0x5c]
control_0049ff8f:
    FLD ST(3)
control_0049ff91:
    FXCH ST(6)
control_0049ff93:
    FMUL dword ptr [EDI + ESI*0x8 + 0xc0]
control_0049ff9a:
    FXCH ST(6)
control_0049ff9c:
    FMUL dword ptr [EDI + ESI*0x8 + 0xc4]
control_0049ffa3:
    FADDP ST(6), ST(0)
control_0049ffa5:
    FLD dword ptr [EDI + ESI*0x8 + 0xc8]
control_0049ffac:
    FMUL ST(1), ST(0)
control_0049ffae:
    FXCH ST(1)
control_0049ffb0:
    FADDP ST(6), ST(0)
control_0049ffb2:
    FXCH ST(5)
control_0049ffb4:
    FSTP dword ptr [ESP + 0x68]
control_0049ffb8:
    FLD dword ptr [EDI + ESI*0x8 + 0xcc]
control_0049ffbf:
    FMUL ST(6), ST(0)
control_0049ffc1:
    FXCH ST(6)
control_0049ffc3:
    FADD dword ptr [ESP + 0xb0]
control_0049ffca:
    FXCH ST(3)
control_0049ffcc:
    FMUL dword ptr [EDI + ESI*0x8 + 0xd0]
control_0049ffd3:
    FADDP ST(3), ST(0)
control_0049ffd5:
    FMUL dword ptr [EDI + ESI*0x8 + 0xd4]
control_0049ffdc:
    FADDP ST(2), ST(0)
control_0049ffde:
    FXCH ST(1)
control_0049ffe0:
    FSTP dword ptr [ESP + 0x74]
control_0049ffe4:
    FLD dword ptr [ESP + 0x90]
control_0049ffeb:
    FLD ST(0)
control_0049ffed:
    FMULP ST(3), ST(0)
control_0049ffef:
    FLD dword ptr [ESP + 0x9c]
control_0049fff6:
    FLD ST(0)
control_0049fff8:
    FMULP ST(3), ST(0)
control_0049fffa:
    FXCH ST(2)
control_0049fffc:
    FADDP ST(3), ST(0)
control_0049fffe:
    FLD ST(1)
control_004a0000:
    FLD dword ptr [ESP + 0xa8]
control_004a0007:
    FLD ST(0)
control_004a0009:
    FMUL dword ptr [EDI + ESI*0x8 + 0xb0]
control_004a0010:
    FADDP ST(5), ST(0)
control_004a0012:
    FLD ST(3)
control_004a0014:
    FXCH ST(5)
control_004a0016:
    FSTP dword ptr [ESP + 0x54]
control_004a001a:
    FLD ST(2)
control_004a001c:
    FMUL dword ptr [EDI + ESI*0x8 + 0xb4]
control_004a0023:
    FXCH ST(5)
control_004a0025:
    FMUL dword ptr [EDI + ESI*0x8 + 0xb8]
control_004a002c:
    FADDP ST(5), ST(0)
control_004a002e:
    FLD ST(0)
control_004a0030:
    FMUL dword ptr [EDI + ESI*0x8 + 0xbc]
control_004a0037:
    FADDP ST(5), ST(0)
control_004a0039:
    FLD ST(2)
control_004a003b:
    FXCH ST(5)
control_004a003d:
    FSTP dword ptr [ESP + 0x60]
control_004a0041:
    FXCH ST(2)
control_004a0043:
    FMUL st(0), ST(6)
control_004a0045:
    FXCH ST(4)
control_004a0047:
    FMUL DWORD PTR [EDI + ESI*8 + 0xc0]
control_004a004e:
    FLD DWORD PTR [EDI + ESI*8 + 0xc4]
control_004a0055:
    FMUL ST(2), ST(0)
control_004a0057:
    FXCH ST(2)
control_004a0059:
    FADDP ST(1), ST(0)
control_004a005b:
    FLD ST(2)
control_004a005d:
    FMUL st(0), ST(6)
control_004a005f:
    FADDP ST(1), ST(0)
control_004a0061:
    FSTP DWORD PTR [ESP + 0x6c]
control_004a0065:
    FXCH ST(3)
control_004a0067:
    FADD DWORD PTR [ESP + 0xb4]
control_004a006e:
    FXCH ST(2)
control_004a0070:
    FMUL DWORD PTR [EDI + ESI*8 + 0xd0]
control_004a0077:
    FADDP ST(2), ST(0)
control_004a0079:
    FMUL DWORD PTR [EDI + ESI*8 + 0xd4]
control_004a0080:
    FADDP ST(1), ST(0)
control_004a0082:
    FSTP DWORD PTR [ESP + 0x78]
control_004a0086:
    FLD DWORD PTR [ESP + 0x94]
control_004a008d:
    FLD DWORD PTR [ESP + 0xa0]
control_004a0094:
    FMUL ST(2), ST(0)
control_004a0096:
    FLD DWORD PTR [EDI + ESI*8 + 0xa8]
control_004a009d:
    FMUL st(0), ST(2)
control_004a009f:
    FLD DWORD PTR [EDI + ESI*8 + 0xac]
control_004a00a6:
    FMUL st(0), ST(2)
control_004a00a8:
    FADDP ST(1), ST(0)
control_004a00aa:
    FLD DWORD PTR [ESP + 0xac]
control_004a00b1:
    FMUL ST(5), ST(0)
control_004a00b3:
    FLD DWORD PTR [EDI + ESI*8 + 0xb0]
control_004a00ba:
    FMUL st(0), ST(1)
control_004a00bc:
    FADDP ST(2), ST(0)
control_004a00be:
    FXCH ST(1)
control_004a00c0:
    FSTP DWORD PTR [ESP + 0x58]
control_004a00c4:
    FLD DWORD PTR [EDI + ESI*8 + 0xb4]
control_004a00cb:
    FMUL st(0), ST(3)
control_004a00cd:
    FLD DWORD PTR [EDI + ESI*8 + 0xb8]
control_004a00d4:
    FMUL st(0), ST(3)
control_004a00d6:
    FADDP ST(1), ST(0)
control_004a00d8:
    FLD DWORD PTR [EDI + ESI*8 + 0xbc]
control_004a00df:
    FMUL st(0), ST(2)
control_004a00e1:
    FADDP ST(1), ST(0)
control_004a00e3:
    FSTP DWORD PTR [ESP + 0x64]
control_004a00e7:
    FLD DWORD PTR [EDI + ESI*8 + 0xc0]
control_004a00ee:
    FMUL st(0), ST(3)
control_004a00f0:
    FADDP ST(4), ST(0)
control_004a00f2:
    FXCH ST(4)
control_004a00f4:
    FADDP ST(3), ST(0)
control_004a00f6:
    FXCH ST(2)
control_004a00f8:
    FSTP DWORD PTR [ESP + 0x70]
control_004a00fc:
    FMULP ST(3), ST(0)
control_004a00fe:
    FXCH ST(2)
control_004a0100:
    FADD DWORD PTR [ESP + 0xb8]
control_004a0107:
    FXCH ST(2)
control_004a0109:
    FMUL DWORD PTR [EDI + ESI*8 + 0xd0]
control_004a0110:
    FADDP ST(2), ST(0)
control_004a0112:
    FMUL DWORD PTR [EDI + ESI*8 + 0xd4]
control_004a0119:
    FADDP ST(1), ST(0)
control_004a011b:
    FSTP DWORD PTR [ESP + 0x7c]
control_004a011f:
    MOV EAX, DWORD PTR [ESP + 0x50]
control_004a0123:
    MOV EDX, DWORD PTR [ESP + 0x54]
control_004a0127:
    MOV ECX, DWORD PTR [ESP + 0x58]
control_004a012b:
    MOV DWORD PTR [ESP + 0x8c], EAX
control_004a0132:
    MOV ESI, DWORD PTR [ESP + 0x5c]
control_004a0136:
    MOV EDI, DWORD PTR [ESP + 0x60]
control_004a013a:
    MOV DWORD PTR [ESP + 0x90], EDX
control_004a0141:
    MOV EAX, DWORD PTR [ESP + 0x64]
control_004a0145:
    MOV DWORD PTR [ESP + 0x94], ECX
control_004a014c:
    MOV DWORD PTR [ESP + 0x98], ESI
control_004a0153:
    MOV DWORD PTR [ESP + 0x9c], EDI
control_004a015a:
    MOV DWORD PTR [ESP + 0xa0], EAX
control_004a0161:
    MOV EAX, DWORD PTR [ESP + 0x68]
control_004a0165:
    MOV DWORD PTR [ESP + 0xa4], EAX
control_004a016c:
    MOV EAX, DWORD PTR [ESP + 0x6c]
control_004a0170:
    MOV DWORD PTR [ESP + 0xa8], EAX
control_004a0177:
    MOV EAX, DWORD PTR [ESP + 0x70]
control_004a017b:
    MOV DWORD PTR [ESP + 0xac], EAX
control_004a0182:
    MOV EAX, DWORD PTR [ESP + 0x74]
control_004a0186:
    MOV DWORD PTR [ESP + 0xb0], EAX
control_004a018d:
    MOV EAX, DWORD PTR [ESP + 0x78]
control_004a0191:
    MOV DWORD PTR [ESP + 0xb4], EAX
control_004a0198:
    MOV EAX, DWORD PTR [ESP + 0x7c]
control_004a019c:
    MOV DWORD PTR [ESP + 0xb8], EAX
control_004a01a3:
    FLD DWORD PTR [ESP + 0x8c]
control_004a01aa:
    MOV ESI, DWORD PTR [ESP + 4]
control_004a01ae:
    INC ESI
control_004a01af:
    FMUL DWORD PTR [EBX + EBP + 0xf0]
control_004a01b6:
    FLD DWORD PTR [ESP + 0x98]
control_004a01bd:
    FMUL DWORD PTR [EBX + EBP + 0xf4]
control_004a01c4:
    FADDP ST(1), ST(0)
control_004a01c6:
    FLD DWORD PTR [ESP + 0xa4]
control_004a01cd:
    FMUL DWORD PTR [EBX + EBP + 0xf8]
control_004a01d4:
    FADDP ST(1), ST(0)
control_004a01d6:
    FSTP DWORD PTR [ESP + 0x80]
control_004a01dd:
    FLD DWORD PTR [ESP + 0x90]
control_004a01e4:
    FMUL DWORD PTR [EBX + EBP + 0xf0]
control_004a01eb:
    FLD DWORD PTR [ESP + 0x9c]
control_004a01f2:
    FMUL DWORD PTR [EBX + EBP + 0xf4]
control_004a01f9:
    FADDP ST(1), ST(0)
control_004a01fb:
    FLD DWORD PTR [ESP + 0xa8]
control_004a0202:
    FMUL DWORD PTR [EBX + EBP + 0xf8]
control_004a0209:
    FADDP ST(1), ST(0)
control_004a020b:
    FSTP DWORD PTR [ESP + 0x84]
control_004a0212:
    FLD DWORD PTR [ESP + 0x94]
control_004a0219:
    FMUL DWORD PTR [EBX + EBP + 0xf0]
control_004a0220:
    FLD DWORD PTR [ESP + 0xa0]
control_004a0227:
    FMUL DWORD PTR [EBX + EBP + 0xf4]
control_004a022e:
    FADDP ST(1), ST(0)
control_004a0230:
    FLD DWORD PTR [ESP + 0xac]
control_004a0237:
    FMUL DWORD PTR [EBX + EBP + 0xf8]
control_004a023e:
    FADDP ST(1), ST(0)
control_004a0240:
    FSTP DWORD PTR [ESP + 0x88]
control_004a0247:
    MOV EAX, DWORD PTR [ESP + 0x80]
control_004a024e:
    MOV DWORD PTR [EBX + EBP + 0xfc], EAX
control_004a0255:
    MOV EDX, DWORD PTR [ESP + 0x84]
control_004a025c:
    MOV DWORD PTR [EBX + EBP + 0x100], EDX
control_004a0263:
    MOV ECX, DWORD PTR [ESP + 0x88]
control_004a026a:
    MOV DWORD PTR [EBX + EBP + 0x104], ECX
control_004a0271:
    ADD EBX, 0x12c
control_004a0277:
    MOV EBP, DWORD PTR [ESP]
control_004a027a:
    MOV EAX, DWORD PTR [EBP + 0x4b8]
control_004a0280:
    MOV DWORD PTR [ESP + 4], ESI
control_004a0284:
    CMP ESI, EAX
control_004a0286:
    JL control_0049fee3
control_004a028c:
    MOV ECX, EBP
control_004a028e:
    XOR ESI,ESI
control_004a0290:
    TEST EAX,EAX
control_004a0292:
    JLE control_004a0b9e
control_004a0298:
    FLD dword ptr [physicalControlConstant008faf8c]
control_004a029e:
    LEA EBX,[ESI + ESI*0x4]
control_004a02a1:
    ADD EBX,EBX
control_004a02a3:
    ADD EBX,EBX
control_004a02a5:
    LEA EDX,[EBX + EBX*0x1]
control_004a02a8:
    ADD EDX,EDX
control_004a02aa:
    ADD EDX,EDX
control_004a02ac:
    ADD EDX,EDX
control_004a02ae:
    SUB EDX,EBX
control_004a02b0:
    MOV dword ptr [ESP + 0x28],ESI
control_004a02b4:
    MOV dword ptr [ESP + 0x1c],EAX
control_004a02b8:
    MOV dword ptr [ESP],ECX
control_004a02bb:
    FSTP ST(0)
control_004a02bd:
    MOV EBX,dword ptr [ESP]
control_004a02c0:
    MOV EBP,dword ptr [EBX + 0x4bc]
control_004a02c6:
    MOV ECX,dword ptr [EDX + EBP*0x1 + 0x7c]
control_004a02ca:
    MOV EBX,dword ptr [EBX + 0x1c4]
control_004a02d0:
    ADD ECX,ECX
control_004a02d2:
    ADD ECX,ECX
control_004a02d4:
    ADD ECX,ECX
control_004a02d6:
    MOV EDI,dword ptr [EDX + EBP*0x1 + 0x80]
control_004a02dd:
    ADD EDI,EDI
control_004a02df:
    ADD EDI,EDI
control_004a02e1:
    ADD EDI,EDI
control_004a02e3:
    MOV ESI,dword ptr [EDX + EBP*0x1 + 0x84]
control_004a02ea:
    MOV dword ptr [ESP + 0x2c],EDI
control_004a02ee:
    ADD ESI,ESI
control_004a02f0:
    ADD ESI,ESI
control_004a02f2:
    ADD ESI,ESI
control_004a02f4:
    MOV EAX,dword ptr [EDX + EBP*0x1 + 0x88]
control_004a02fb:
    ADD EAX,EAX
control_004a02fd:
    ADD EAX,EAX
control_004a02ff:
    ADD EAX,EAX
control_004a0301:
    MOV dword ptr [ESP + 0x38],EAX
control_004a0305:
    MOV EAX,dword ptr [EDX + EBP*0x1 + 0x8c]
control_004a030c:
    ADD EAX,EAX
control_004a030e:
    ADD EAX,EAX
control_004a0310:
    ADD EAX,EAX
control_004a0312:
    MOV dword ptr [ESP + 0x4],EAX
control_004a0316:
    FLD dword ptr [EBX + ECX*0x8 + 0x20]
control_004a031a:
    FST dword ptr [ESP + 0x18]
control_004a031e:
    FLD dword ptr [EBX + EDI*0x8 + 0x20]
control_004a0322:
    FSUBRP ST(1), ST(0)
control_004a0324:
    FLD dword ptr [EBX + ECX*0x8 + 0x24]
control_004a0328:
    FST dword ptr [ESP + 0x14]
control_004a032c:
    FLD dword ptr [EBX + EDI*0x8 + 0x24]
control_004a0330:
    FSUBRP ST(1), ST(0)
control_004a0332:
    FLD ST(0)
control_004a0334:
    FMUL st(0), ST(0)
control_004a0336:
    FLD dword ptr [EBX + ECX*0x8 + 0x28]
control_004a033a:
    FST dword ptr [ESP + 0x20]
control_004a033e:
    FLD dword ptr [EBX + EDI*0x8 + 0x28]
control_004a0342:
    FSUBRP ST(1), ST(0)
control_004a0344:
    FLD ST(3)
control_004a0346:
    FMUL st(0), ST(0)
control_004a0348:
    FADDP ST(2), ST(0)
control_004a034a:
    FLD ST(0)
control_004a034c:
    FMUL st(0), ST(0)
control_004a034e:
    FADDP ST(2), ST(0)
control_004a0350:
    MOV EDI,dword ptr [ESP + 0x38]
control_004a0354:
    FXCH ST(1)
control_004a0356:
    FCOM dword ptr [physicalControlConstant008faf8c]
control_004a035c:
    FNSTSW AX
control_004a035e:
    SAHF
control_004a035f:
    JZ control_004a0b7b
control_004a0365:
    FXCH ST(3)
control_004a0367:
    FST dword ptr [ESP + 0x8]
control_004a036b:
    FLD ST(0)
control_004a036d:
    FDIV st(0), ST(4)
control_004a036f:
    FXCH ST(3)
control_004a0371:
    FST dword ptr [ESP + 0x3c]
control_004a0375:
    FDIV st(0), ST(4)
control_004a0377:
    FXCH ST(2)
control_004a0379:
    FST dword ptr [ESP + 0x40]
control_004a037d:
    FDIVRP ST(4), ST(0)
control_004a037f:
    FXCH ST(2)
control_004a0381:
    FST dword ptr [ESP + 0x34]
control_004a0385:
    FXCH ST(1)
control_004a0387:
    FST dword ptr [ESP + 0x30]
control_004a038b:
    FXCH ST(3)
control_004a038d:
    FST dword ptr [ESP + 0x24]
control_004a0391:
    FLD dword ptr [ESP + 0x18]
control_004a0395:
    FSUBR dword ptr [EBX + ESI*0x8 + 0x20]
control_004a0399:
    FMULP ST(2), ST(0)
control_004a039b:
    FLD dword ptr [ESP + 0x14]
control_004a039f:
    FSUBR dword ptr [EBX + ESI*0x8 + 0x24]
control_004a03a3:
    FLD dword ptr [ESP + 0x20]
control_004a03a7:
    FXCH ST(5)
control_004a03a9:
    FMULP ST(1), ST(0)
control_004a03ab:
    FADDP ST(2), ST(0)
control_004a03ad:
    FLD dword ptr [EBX + ESI*0x8 + 0x28]
control_004a03b1:
    FSUBR ST(4), ST(0)
control_004a03b3:
    FXCH ST(1)
control_004a03b5:
    FMULP ST(4), ST(0)
control_004a03b7:
    FXCH ST(3)
control_004a03b9:
    FADDP ST(1), ST(0)
control_004a03bb:
    FMUL ST(1), ST(0)
control_004a03bd:
    FLD dword ptr [ESP + 0x3c]
control_004a03c1:
    FMUL st(0), ST(1)
control_004a03c3:
    FXCH ST(1)
control_004a03c5:
    FMUL dword ptr [ESP + 0x40]
control_004a03c9:
    FLD dword ptr [ESP + 0x18]
control_004a03cd:
    FADD ST(3), ST(0)
control_004a03cf:
    FLD dword ptr [ESP + 0x14]
control_004a03d3:
    FADD ST(3), ST(0)
control_004a03d5:
    FXCH ST(2)
control_004a03d7:
    FADD dword ptr [ESP + 0x20]
control_004a03db:
    FLD dword ptr [EBX + ESI*0x8 + 0x20]
control_004a03df:
    FSUB st(0), ST(5)
control_004a03e1:
    FXCH ST(1)
control_004a03e3:
    FSUB ST(6), ST(0)
control_004a03e5:
    FLD dword ptr [EBX + ESI*0x8 + 0x24]
control_004a03e9:
    FSUB st(0), ST(5)
control_004a03eb:
    FXCH ST(2)
control_004a03ed:
    FMUL dword ptr [EDX + EBP*0x1 + 0xc0]
control_004a03f4:
    FADDP ST(6), ST(0)
control_004a03f6:
    FLD ST(2)
control_004a03f8:
    FXCH ST(2)
control_004a03fa:
    FMUL dword ptr [EDX + EBP*0x1 + 0xc0]
control_004a0401:
    FADDP ST(5), ST(0)
control_004a0403:
    FXCH ST(6)
control_004a0405:
    FMUL dword ptr [EDX + EBP*0x1 + 0xc0]
control_004a040c:
    FADDP ST(6), ST(0)
control_004a040e:
    FXCH ST(4)
control_004a0410:
    FSTP dword ptr [ESP + 0x44]
control_004a0414:
    FXCH ST(2)
control_004a0416:
    FSTP dword ptr [ESP + 0x48]
control_004a041a:
    FXCH ST(3)
control_004a041c:
    FSTP dword ptr [ESP + 0x4c]
control_004a0420:
    FLD ST(2)
control_004a0422:
    FLD dword ptr [EBX + EDI*0x8 + 0x20]
control_004a0426:
    FSUBR ST(3), ST(0)
control_004a0428:
    FXCH ST(1)
control_004a042a:
    FSUBR dword ptr [EBX + EDI*0x8 + 0x24]
control_004a042e:
    FLD dword ptr [ESP + 0x20]
control_004a0432:
    FLD ST(0)
control_004a0434:
    FSUBR dword ptr [EBX + EDI*0x8 + 0x28]
control_004a0438:
    FXCH ST(5)
control_004a043a:
    FMUL dword ptr [ESP + 0x34]
control_004a043e:
    FXCH ST(2)
control_004a0440:
    FMUL dword ptr [ESP + 0x30]
control_004a0444:
    FADDP ST(2), ST(0)
control_004a0446:
    FXCH ST(4)
control_004a0448:
    FMUL dword ptr [ESP + 0x24]
control_004a044c:
    FADDP ST(1), ST(0)
control_004a044e:
    FLD dword ptr [ESP + 0x8]
control_004a0452:
    FMUL st(0), ST(1)
control_004a0454:
    FADDP ST(3), ST(0)
control_004a0456:
    FXCH ST(1)
control_004a0458:
    FSUB st(0), ST(2)
control_004a045a:
    FLD dword ptr [ESP + 0x3c]
control_004a045e:
    FMUL st(0), ST(2)
control_004a0460:
    FADDP ST(5), ST(0)
control_004a0462:
    FLD dword ptr [ESP + 0x40]
control_004a0466:
    FMULP ST(2), ST(0)
control_004a0468:
    FXCH ST(3)
control_004a046a:
    FADDP ST(1), ST(0)
control_004a046c:
    FLD dword ptr [EBX + EDI*0x8 + 0x24]
control_004a0470:
    FSUB st(0), ST(4)
control_004a0472:
    FLD dword ptr [EBX + EDI*0x8 + 0x28]
control_004a0476:
    FSUB st(0), ST(2)
control_004a0478:
    FXCH ST(4)
control_004a047a:
    FMUL dword ptr [EDX + EBP*0x1 + 0xc0]
control_004a0481:
    FADDP ST(3), ST(0)
control_004a0483:
    FMUL dword ptr [EDX + EBP*0x1 + 0xc0]
control_004a048a:
    FADDP ST(4), ST(0)
control_004a048c:
    FLD ST(1)
control_004a048e:
    FXCH ST(3)
control_004a0490:
    FMUL dword ptr [EDX + EBP*0x1 + 0xc0]
control_004a0497:
    FADDP ST(1), ST(0)
control_004a0499:
    FLD ST(3)
control_004a049b:
    FLD dword ptr [ESP + 0x44]
control_004a049f:
    FSUB ST(4), ST(0)
control_004a04a1:
    FLD ST(2)
control_004a04a3:
    FXCH ST(5)
control_004a04a5:
    FST dword ptr [ESP + 0x14]
control_004a04a9:
    FMUL st(0), ST(0)
control_004a04ab:
    FXCH ST(2)
control_004a04ad:
    FSUB dword ptr [ESP + 0x48]
control_004a04b1:
    FST dword ptr [ESP + 0x20]
control_004a04b5:
    FLD dword ptr [ESP + 0x4c]
control_004a04b9:
    FSUB ST(6), ST(0)
control_004a04bb:
    FXCH ST(6)
control_004a04bd:
    FST dword ptr [ESP + 0x24]
control_004a04c1:
    FXCH ST(1)
control_004a04c3:
    FMUL st(0), ST(0)
control_004a04c5:
    FADDP ST(3), ST(0)
control_004a04c7:
    FMUL st(0), ST(0)
control_004a04c9:
    FADDP ST(2), ST(0)
control_004a04cb:
    FXCH ST(1)
control_004a04cd:
    FSQRT
control_004a04cf:
    FST dword ptr [ESP + 0x18]
control_004a04d3:
    FCOMP dword ptr [physicalControlConstant008faf8c]
control_004a04d9:
    FNSTSW AX
control_004a04db:
    SAHF
control_004a04dc:
    FLD dword ptr [ESP + 0x48]
control_004a04e0:
    JZ control_004a0c1c
control_004a04e6:
    FXCH ST(5)
control_004a04e8:
    FSTP dword ptr [ESP + 0x3c]
control_004a04ec:
    FXCH ST(1)
control_004a04ee:
    FSTP dword ptr [ESP + 0x40]
control_004a04f2:
    FLD dword ptr [EDX + EBP*0x1 + 0xb8]
control_004a04f9:
    FLD dword ptr [ESP + 0x18]
control_004a04fd:
    FSUBR ST(1), ST(0)
control_004a04ff:
    FXCH ST(1)
control_004a0501:
    FMUL dword ptr [physicalControlConstant008faf90]
control_004a0507:
    FDIVRP ST(1), ST(0)
control_004a0509:
    FLD dword ptr [ESP + 0x14]
control_004a050d:
    FMUL st(0), ST(1)
control_004a050f:
    FADD ST(2), ST(0)
control_004a0511:
    FSUBP ST(3), ST(0)
control_004a0513:
    FLD dword ptr [ESP + 0x20]
control_004a0517:
    FMUL st(0), ST(1)
control_004a0519:
    FADD ST(5), ST(0)
control_004a051b:
    FLD dword ptr [ESP + 0x24]
control_004a051f:
    FMULP ST(2), ST(0)
control_004a0521:
    FXCH ST(1)
control_004a0523:
    FADD ST(4), ST(0)
control_004a0525:
    FLD dword ptr [ESP + 0x3c]
control_004a0529:
    FSUBRP ST(2), ST(0)
control_004a052b:
    FLD ST(1)
control_004a052d:
    FLD dword ptr [ESP + 0x40]
control_004a0531:
    FSUBRP ST(2), ST(0)
control_004a0533:
    FLD ST(4)
control_004a0535:
    FXCH ST(2)
control_004a0537:
    FST dword ptr [ESP + 0x40]
control_004a053b:
    FXCH ST(2)
control_004a053d:
    FSUB st(0), ST(4)
control_004a053f:
    FXCH ST(1)
control_004a0541:
    FSUB st(0), ST(7)
control_004a0543:
    FXCH ST(4)
control_004a0545:
    FST dword ptr [EBX + ESI*0x8 + 0x20]
control_004a0549:
    FXCH ST(7)
control_004a054b:
    FST dword ptr [EBX + ESI*0x8 + 0x24]
control_004a054f:
    FXCH ST(6)
control_004a0551:
    FST dword ptr [EBX + ESI*0x8 + 0x28]
control_004a0555:
    FXCH ST(5)
control_004a0557:
    FST dword ptr [EBX + EDI*0x8 + 0x20]
control_004a055b:
    FXCH ST(3)
control_004a055d:
    FST dword ptr [EBX + EDI*0x8 + 0x24]
control_004a0561:
    FXCH ST(2)
control_004a0563:
    FST dword ptr [EBX + EDI*0x8 + 0x28]
control_004a0567:
    FXCH ST(1)
control_004a0569:
    FST dword ptr [ESP + 0x20]
control_004a056d:
    FXCH ST(1)
control_004a056f:
    FSUB st(0), ST(5)
control_004a0571:
    FXCH ST(4)
control_004a0573:
    FST dword ptr [ESP + 0x18]
control_004a0577:
    FXCH ST(1)
control_004a0579:
    FMUL st(0), ST(0)
control_004a057b:
    FXCH ST(4)
control_004a057d:
    FST dword ptr [ESP + 0x24]
control_004a0581:
    FXCH ST(1)
control_004a0583:
    FMUL st(0), ST(0)
control_004a0585:
    FADDP ST(4), ST(0)
control_004a0587:
    FMUL st(0), ST(0)
control_004a0589:
    FADDP ST(3), ST(0)
control_004a058b:
    FXCH ST(2)
control_004a058d:
    FSQRT
control_004a058f:
    FST dword ptr [ESP + 0x14]
control_004a0593:
    FCOMP dword ptr [physicalControlConstant008faf8c]
control_004a0599:
    FNSTSW AX
control_004a059b:
    SAHF
control_004a059c:
    FLD dword ptr [ESP + 0x40]
control_004a05a0:
    JZ control_004a0bf9
control_004a05a6:
    FLD dword ptr [ESP + 0x14]
control_004a05aa:
    FLD dword ptr [ESP + 0x20]
control_004a05ae:
    FDIV st(0), ST(1)
control_004a05b0:
    FSTP dword ptr [ESP + 0x20]
control_004a05b4:
    FLD dword ptr [ESP + 0x18]
control_004a05b8:
    FDIV st(0), ST(1)
control_004a05ba:
    FSTP dword ptr [ESP + 0x18]
control_004a05be:
    FLD dword ptr [ESP + 0x24]
control_004a05c2:
    FDIVRP ST(1), ST(0)
control_004a05c4:
    FSTP dword ptr [ESP + 0x24]
control_004a05c8:
    FXCH ST(4)
control_004a05ca:
    FST dword ptr [ESP + 0x48]
control_004a05ce:
    MOV EAX,dword ptr [ESP + 0x2c]
control_004a05d2:
    FXCH ST(5)
control_004a05d4:
    FST dword ptr [ESP + 0x44]
control_004a05d8:
    FXCH ST(1)
control_004a05da:
    FSTP dword ptr [ESP + 0x8]
control_004a05de:
    FXCH ST(1)
control_004a05e0:
    FSTP dword ptr [ESP + 0x3c]
control_004a05e4:
    FXCH ST(2)
control_004a05e6:
    FSTP dword ptr [ESP + 0x40]
control_004a05ea:
    FLD dword ptr [EBX + ECX*0x8 + 0x20]
control_004a05ee:
    FSUB st(0), ST(2)
control_004a05f0:
    FLD dword ptr [EBX + ECX*0x8 + 0x24]
control_004a05f4:
    FSUB st(0), ST(4)
control_004a05f6:
    FLD dword ptr [EBX + ECX*0x8 + 0x28]
control_004a05fa:
    FSUB st(0), ST(3)
control_004a05fc:
    FLD dword ptr [ESP + 0x20]
control_004a0600:
    FMUL ST(3), ST(0)
control_004a0602:
    FLD dword ptr [ESP + 0x18]
control_004a0606:
    FMUL ST(3), ST(0)
control_004a0608:
    FXCH ST(3)
control_004a060a:
    FADDP ST(4), ST(0)
control_004a060c:
    FLD dword ptr [ESP + 0x24]
control_004a0610:
    FMUL ST(2), ST(0)
control_004a0612:
    FXCH ST(2)
control_004a0614:
    FADDP ST(4), ST(0)
control_004a0616:
    FLD dword ptr [EBX + EAX*0x8 + 0x20]
control_004a061a:
    FSUBRP ST(6), ST(0)
control_004a061c:
    FMULP ST(5), ST(0)
control_004a061e:
    FLD dword ptr [EBX + EAX*0x8 + 0x24]
control_004a0622:
    FSUBRP ST(6), ST(0)
control_004a0624:
    FXCH ST(1)
control_004a0626:
    FMULP ST(5), ST(0)
control_004a0628:
    FLD dword ptr [EBX + EAX*0x8 + 0x28]
control_004a062c:
    FSUB st(0), ST(3)
control_004a062e:
    FXCH ST(5)
control_004a0630:
    FADDP ST(4), ST(0)
control_004a0632:
    FMULP ST(4), ST(0)
control_004a0634:
    FXCH ST(3)
control_004a0636:
    FADDP ST(2), ST(0)
control_004a0638:
    FLD dword ptr [EDX + EBP*0x1 + 0xb4]
control_004a063f:
    FADD st(0), ST(3)
control_004a0641:
    FCHS
control_004a0643:
    FADD st(0), ST(2)
control_004a0645:
    FMUL dword ptr [physicalControlConstant008faf90]
control_004a064b:
    FADD ST(3), ST(0)
control_004a064d:
    FSUBP ST(2), ST(0)
control_004a064f:
    FXCH ST(2)
control_004a0651:
    FST dword ptr [ESP + 0x34]
control_004a0655:
    FXCH ST(1)
control_004a0657:
    FSTP dword ptr [ESP + 0xc]
control_004a065b:
    FLD dword ptr [EDX + EBP*0x1 + 0x98]
control_004a0662:
    FSUBRP ST(1), ST(0)
control_004a0664:
    FST dword ptr [ESP + 0x10]
control_004a0668:
    FLD dword ptr [EDX + EBP*0x1 + 0xdc]
control_004a066f:
    FST dword ptr [ESP + 0x30]
control_004a0673:
    FCOMPP
control_004a0675:
    FNSTSW AX
control_004a0677:
    SAHF
control_004a0678:
    FLD dword ptr [ESP + 0x40]
control_004a067c:
    FLD dword ptr [ESP + 0x3c]
control_004a0680:
    FLD dword ptr [ESP + 0x8]
control_004a0684:
    FLD dword ptr [ESP + 0x44]
control_004a0688:
    FLD dword ptr [ESP + 0x48]
control_004a068c:
    JC control_004a06a7
control_004a068e:
    FLD dword ptr [ESP + 0x30]
control_004a0692:
    FCHS
control_004a0694:
    FLD dword ptr [ESP + 0x10]
control_004a0698:
    FCOM ST(1)
control_004a069a:
    FNSTSW AX
control_004a069c:
    SAHF
control_004a069d:
    JC control_004a06a1
control_004a069f:
    FST ST(1)
control_004a06a1:
    FSTP ST(0)
control_004a06a3:
    FSTP dword ptr [ESP + 0x30]
control_004a06a7:
    FXCH ST(4)
control_004a06a9:
    FSTP dword ptr [ESP + 0x40]
control_004a06ad:
    MOV EAX,dword ptr [ESP + 0x2c]
control_004a06b1:
    FLD dword ptr [ESP + 0x34]
control_004a06b5:
    FSTP dword ptr [ESP + 0x34]
control_004a06b9:
    FLD dword ptr [ESP + 0x30]
control_004a06bd:
    FMUL dword ptr [EDX + EBP*0x1 + 0xbc]
control_004a06c4:
    FSTP dword ptr [ESP + 0x30]
control_004a06c8:
    FLD dword ptr [EBX + ECX*0x8 + 0x2c]
control_004a06cc:
    FCHS
control_004a06ce:
    FLD dword ptr [EBX + ECX*0x8 + 0x30]
control_004a06d2:
    FCHS
control_004a06d4:
    FLD dword ptr [EBX + ECX*0x8 + 0x34]
control_004a06d8:
    FCHS
control_004a06da:
    FXCH ST(2)
control_004a06dc:
    FSUB dword ptr [EBX + EAX*0x8 + 0x2c]
control_004a06e0:
    FXCH ST(1)
control_004a06e2:
    FSUB dword ptr [EBX + EAX*0x8 + 0x30]
control_004a06e6:
    FXCH ST(1)
control_004a06e8:
    FADD st(0), ST(3)
control_004a06ea:
    FXCH ST(1)
control_004a06ec:
    FADD st(0), ST(6)
control_004a06ee:
    FXCH ST(2)
control_004a06f0:
    FSUB dword ptr [EBX + EAX*0x8 + 0x34]
control_004a06f4:
    FADD st(0), ST(7)
control_004a06f6:
    FXCH ST(4)
control_004a06f8:
    FSUBP ST(1), ST(0)
control_004a06fa:
    FXCH ST(4)
control_004a06fc:
    FSUBP ST(1), ST(0)
control_004a06fe:
    FXCH ST(2)
control_004a0700:
    FSUB dword ptr [ESP + 0x40]
control_004a0704:
    FXCH ST(3)
control_004a0706:
    FADD dword ptr [EBX + ESI*0x8 + 0x2c]
control_004a070a:
    FXCH ST(2)
control_004a070c:
    FADD dword ptr [EBX + ESI*0x8 + 0x30]
control_004a0710:
    FXCH ST(3)
control_004a0712:
    FADD dword ptr [EBX + ESI*0x8 + 0x34]
control_004a0716:
    FXCH ST(2)
control_004a0718:
    FADD dword ptr [EBX + EDI*0x8 + 0x2c]
control_004a071c:
    FXCH ST(3)
control_004a071e:
    FADD dword ptr [EBX + EDI*0x8 + 0x30]
control_004a0722:
    FXCH ST(2)
control_004a0724:
    FADD dword ptr [EBX + EDI*0x8 + 0x34]
control_004a0728:
    FXCH ST(3)
control_004a072a:
    FMUL dword ptr [ESP + 0x20]
control_004a072e:
    FXCH ST(2)
control_004a0730:
    FMUL dword ptr [ESP + 0x18]
control_004a0734:
    FADDP ST(2), ST(0)
control_004a0736:
    FXCH ST(2)
control_004a0738:
    FMUL dword ptr [ESP + 0x24]
control_004a073c:
    FADDP ST(1), ST(0)
control_004a073e:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal0092a764]
    FLD dword ptr [EDX]
    POP EDX
control_004a0744:
    FLD dword ptr [ESP + 0x34]
control_004a0748:
    FLD ST(1)
control_004a074a:
    FCHS
control_004a074c:
    FXCH ST(1)
control_004a074e:
    FADD dword ptr [ESP + 0xc]
control_004a0752:
    FADDP ST(3), ST(0)
control_004a0754:
    FXCH ST(2)
control_004a0756:
    FMUL dword ptr [physicalControlConstant008faf90]
control_004a075c:
    FDIV st(0), ST(1)
control_004a075e:
    FLD dword ptr [EDX + EBP*0x1 + 0xac]
control_004a0765:
    FST dword ptr [ESP + 0x10]
control_004a0769:
    FLD dword ptr [EDX + EBP*0x1 + 0xb0]
control_004a0770:
    FADD ST(1), ST(0)
control_004a0772:
    FSTP dword ptr [ESP + 0x8]
control_004a0776:
    FLD ST(0)
control_004a0778:
    FXCH ST(1)
control_004a077a:
    FMULP ST(3), ST(0)
control_004a077c:
    FMUL dword ptr [ESP + 0x30]
control_004a0780:
    FMULP ST(3), ST(0)
control_004a0782:
    FADDP ST(2), ST(0)
control_004a0784:
    FLD ST(1)
control_004a0786:
    FABS
control_004a0788:
    FDIVRP ST(1), ST(0)
control_004a078a:
    FLD dword ptr [EDX + EBP*0x1 + 0xe0]
control_004a0791:
    FSTP dword ptr [ESP + 0x14]
control_004a0795:
    FXCH ST(1)
control_004a0797:
    FCOM dword ptr [physicalControlConstant008faf8c]
control_004a079d:
    FNSTSW AX
control_004a079f:
    SAHF
control_004a07a0:
    JC control_004a07d5
control_004a07a2:
    FLD dword ptr [ESP + 0x14]
control_004a07a6:
    FCOM ST(1)
control_004a07a8:
    FNSTSW AX
control_004a07aa:
    SAHF
control_004a07ab:
    FXCH ST(1)
control_004a07ad:
    JC control_004a07b1
control_004a07af:
    FST ST(1)
control_004a07b1:
    FSTP ST(0)
control_004a07b3:
    FLD dword ptr [EDX + EBP*0x1 + 0xc4]
control_004a07ba:
    FMUL st(0), ST(1)
control_004a07bc:
    FMULP ST(1), ST(0)
control_004a07be:
    FCOM ST(1)
control_004a07c0:
    FNSTSW AX
control_004a07c2:
    SAHF
control_004a07c3:
    JA control_004a07c7
control_004a07c5:
    FST ST(1)
control_004a07c7:
    FSTP ST(0)
control_004a07c9:
    FLD dword ptr [ESP + 0x30]
control_004a07cd:
    FSUBRP ST(1), ST(0)
control_004a07cf:
    FSTP dword ptr [ESP + 0x30]
control_004a07d3:
    JMP control_004a0808
control_004a07d5:
    FLD dword ptr [ESP + 0x14]
control_004a07d9:
    FCHS
control_004a07db:
    FCOM ST(1)
control_004a07dd:
    FNSTSW AX
control_004a07df:
    SAHF
control_004a07e0:
    FXCH ST(1)
control_004a07e2:
    JA control_004a07e6
control_004a07e4:
    FST ST(1)
control_004a07e6:
    FSTP ST(0)
control_004a07e8:
    FLD dword ptr [EDX + EBP*0x1 + 0xc8]
control_004a07ef:
    FMUL st(0), ST(1)
control_004a07f1:
    FMULP ST(1), ST(0)
control_004a07f3:
    FCOM ST(1)
control_004a07f5:
    FNSTSW AX
control_004a07f7:
    SAHF
control_004a07f8:
    JA control_004a07fc
control_004a07fa:
    FST ST(1)
control_004a07fc:
    FSTP ST(0)
control_004a07fe:
    FLD dword ptr [ESP + 0x30]
control_004a0802:
    FADDP ST(1), ST(0)
control_004a0804:
    FSTP dword ptr [ESP + 0x30]
control_004a0808:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal0092a768]
    FILD dword ptr [EDX]
    POP EDX
control_004a080e:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931300]
    FDIVR dword ptr [EDX]
    POP EDX
control_004a0814:
    FLD dword ptr [ESP + 0x30]
control_004a0818:
    FMULP ST(1), ST(0)
control_004a081a:
    FLD dword ptr [ESP + 0x10]
control_004a081e:
    FMUL st(0), ST(1)
control_004a0820:
    FLD dword ptr [ESP + 0x34]
control_004a0824:
    FADD st(0), ST(1)
control_004a0826:
    FST dword ptr [ESP + 0x34]
control_004a082a:
    FLD dword ptr [ESP + 0xc]
control_004a082e:
    FADDP ST(2), ST(0)
control_004a0830:
    FXCH ST(1)
control_004a0832:
    FSTP dword ptr [ESP + 0xc]
control_004a0836:
    FXCH ST(1)
control_004a0838:
    FMUL dword ptr [ESP + 0x8]
control_004a083c:
    FLD dword ptr [ESP + 0x20]
control_004a0840:
    FMUL st(0), ST(1)
control_004a0842:
    FLD dword ptr [ESP + 0x18]
control_004a0846:
    FMUL st(0), ST(2)
control_004a0848:
    FXCH ST(2)
control_004a084a:
    FMUL dword ptr [ESP + 0x24]
control_004a084e:
    FLD dword ptr [EBX + ESI*0x8 + 0x20]
control_004a0852:
    FSUB st(0), ST(2)
control_004a0854:
    FSTP dword ptr [EBX + ESI*0x8 + 0x20]
control_004a0858:
    FLD dword ptr [EBX + ESI*0x8 + 0x24]
control_004a085c:
    FSUB st(0), ST(3)
control_004a085e:
    FSTP dword ptr [EBX + ESI*0x8 + 0x24]
control_004a0862:
    FLD dword ptr [EBX + ESI*0x8 + 0x28]
control_004a0866:
    FSUB st(0), ST(1)
control_004a0868:
    FSTP dword ptr [EBX + ESI*0x8 + 0x28]
control_004a086c:
    FLD dword ptr [EBX + EDI*0x8 + 0x20]
control_004a0870:
    FSUBRP ST(2), ST(0)
control_004a0872:
    FXCH ST(1)
control_004a0874:
    FSTP dword ptr [EBX + EDI*0x8 + 0x20]
control_004a0878:
    FLD dword ptr [EBX + EDI*0x8 + 0x24]
control_004a087c:
    FSUBRP ST(2), ST(0)
control_004a087e:
    FXCH ST(1)
control_004a0880:
    FSTP dword ptr [EBX + EDI*0x8 + 0x24]
control_004a0884:
    FLD dword ptr [EBX + EDI*0x8 + 0x28]
control_004a0888:
    FSUBRP ST(1), ST(0)
control_004a088a:
    FSTP dword ptr [EBX + EDI*0x8 + 0x28]
control_004a088e:
    FLD dword ptr [EDX + EBP*0x1 + 0x9c]
control_004a0895:
    FXCH ST(1)
control_004a0897:
    FCOMP ST(1)
control_004a0899:
    FNSTSW AX
control_004a089b:
    SAHF
control_004a089c:
    JNC control_004a092f
control_004a08a2:
    FLD dword ptr [EDX + EBP*0x1 + 0xac]
control_004a08a9:
    FLD ST(0)
control_004a08ab:
    FLD dword ptr [EDX + EBP*0x1 + 0xb0]
control_004a08b2:
    FADD ST(1), ST(0)
control_004a08b4:
    FLD dword ptr [ESP + 0x34]
control_004a08b8:
    FSUB ST(4), ST(0)
control_004a08ba:
    FXCH ST(2)
control_004a08bc:
    FDIVP ST(4), ST(0)
control_004a08be:
    FXCH ST(2)
control_004a08c0:
    FMUL st(0), ST(3)
control_004a08c2:
    FADD ST(1), ST(0)
control_004a08c4:
    FXCH ST(3)
control_004a08c6:
    FMULP ST(2), ST(0)
control_004a08c8:
    FSTP dword ptr [ESP + 0x34]
control_004a08cc:
    FLD dword ptr [ESP + 0xc]
control_004a08d0:
    FADDP ST(2), ST(0)
control_004a08d2:
    FXCH ST(1)
control_004a08d4:
    FSTP dword ptr [ESP + 0xc]
control_004a08d8:
    FLD dword ptr [ESP + 0x20]
control_004a08dc:
    FMUL st(0), ST(1)
control_004a08de:
    FLD dword ptr [ESP + 0x18]
control_004a08e2:
    FMUL st(0), ST(2)
control_004a08e4:
    FXCH ST(2)
control_004a08e6:
    FMUL dword ptr [ESP + 0x24]
control_004a08ea:
    FLD dword ptr [EBX + ESI*0x8 + 0x20]
control_004a08ee:
    FSUB st(0), ST(2)
control_004a08f0:
    FSTP dword ptr [EBX + ESI*0x8 + 0x20]
control_004a08f4:
    FLD dword ptr [EBX + ESI*0x8 + 0x24]
control_004a08f8:
    FSUB st(0), ST(3)
control_004a08fa:
    FSTP dword ptr [EBX + ESI*0x8 + 0x24]
control_004a08fe:
    FLD dword ptr [EBX + ESI*0x8 + 0x28]
control_004a0902:
    FSUB st(0), ST(1)
control_004a0904:
    FSTP dword ptr [EBX + ESI*0x8 + 0x28]
control_004a0908:
    FLD dword ptr [EBX + EDI*0x8 + 0x20]
control_004a090c:
    FSUBRP ST(2), ST(0)
control_004a090e:
    FXCH ST(1)
control_004a0910:
    FSTP dword ptr [EBX + EDI*0x8 + 0x20]
control_004a0914:
    FLD dword ptr [EBX + EDI*0x8 + 0x24]
control_004a0918:
    FSUBRP ST(2), ST(0)
control_004a091a:
    FXCH ST(1)
control_004a091c:
    FSTP dword ptr [EBX + EDI*0x8 + 0x24]
control_004a0920:
    FLD dword ptr [EBX + EDI*0x8 + 0x28]
control_004a0924:
    FSUBRP ST(1), ST(0)
control_004a0926:
    FST dword ptr [EBX + EDI*0x8 + 0x28]
control_004a092a:
    JMP control_004a09cf
control_004a092f:
    FSTP ST(0)
control_004a0931:
    FLD dword ptr [EDX + EBP*0x1 + 0xa0]
control_004a0938:
    FLD dword ptr [ESP + 0x34]
control_004a093c:
    FCOMP ST(1)
control_004a093e:
    FNSTSW AX
control_004a0940:
    SAHF
control_004a0941:
    JBE control_004a09cf
control_004a0947:
    FLD dword ptr [EDX + EBP*0x1 + 0xac]
control_004a094e:
    FLD ST(0)
control_004a0950:
    FLD dword ptr [EDX + EBP*0x1 + 0xb0]
control_004a0957:
    FADD ST(1), ST(0)
control_004a0959:
    FLD dword ptr [ESP + 0x34]
control_004a095d:
    FSUB ST(4), ST(0)
control_004a095f:
    FXCH ST(2)
control_004a0961:
    FDIVP ST(4), ST(0)
control_004a0963:
    FXCH ST(2)
control_004a0965:
    FMUL st(0), ST(3)
control_004a0967:
    FADD ST(1), ST(0)
control_004a0969:
    FXCH ST(3)
control_004a096b:
    FMULP ST(2), ST(0)
control_004a096d:
    FSTP dword ptr [ESP + 0x34]
control_004a0971:
    FLD dword ptr [ESP + 0xc]
control_004a0975:
    FADDP ST(2), ST(0)
control_004a0977:
    FXCH ST(1)
control_004a0979:
    FSTP dword ptr [ESP + 0xc]
control_004a097d:
    FLD dword ptr [ESP + 0x20]
control_004a0981:
    FMUL st(0), ST(1)
control_004a0983:
    FLD dword ptr [ESP + 0x18]
control_004a0987:
    FMUL st(0), ST(2)
control_004a0989:
    FXCH ST(2)
control_004a098b:
    FMUL dword ptr [ESP + 0x24]
control_004a098f:
    FLD dword ptr [EBX + ESI*0x8 + 0x20]
control_004a0993:
    FSUB st(0), ST(2)
control_004a0995:
    FSTP dword ptr [EBX + ESI*0x8 + 0x20]
control_004a0999:
    FLD dword ptr [EBX + ESI*0x8 + 0x24]
control_004a099d:
    FSUB st(0), ST(3)
control_004a099f:
    FSTP dword ptr [EBX + ESI*0x8 + 0x24]
control_004a09a3:
    FLD dword ptr [EBX + ESI*0x8 + 0x28]
control_004a09a7:
    FSUB st(0), ST(1)
control_004a09a9:
    FSTP dword ptr [EBX + ESI*0x8 + 0x28]
control_004a09ad:
    FLD dword ptr [EBX + EDI*0x8 + 0x20]
control_004a09b1:
    FSUBRP ST(2), ST(0)
control_004a09b3:
    FXCH ST(1)
control_004a09b5:
    FSTP dword ptr [EBX + EDI*0x8 + 0x20]
control_004a09b9:
    FLD dword ptr [EBX + EDI*0x8 + 0x24]
control_004a09bd:
    FSUBRP ST(2), ST(0)
control_004a09bf:
    FXCH ST(1)
control_004a09c1:
    FSTP dword ptr [EBX + EDI*0x8 + 0x24]
control_004a09c5:
    FLD dword ptr [EBX + EDI*0x8 + 0x28]
control_004a09c9:
    FSUBRP ST(1), ST(0)
control_004a09cb:
    FST dword ptr [EBX + EDI*0x8 + 0x28]
control_004a09cf:
    FSTP ST(0)
control_004a09d1:
    FLD dword ptr [ESP + 0x20]
control_004a09d5:
    FLD ST(0)
control_004a09d7:
    MOV ESI,dword ptr [ESP + 0x2c]
control_004a09db:
    FLD dword ptr [ESP + 0x34]
control_004a09df:
    FMUL ST(1), ST(0)
control_004a09e1:
    FXCH ST(1)
control_004a09e3:
    FADD st(0), ST(3)
control_004a09e5:
    FLD dword ptr [ESP + 0x18]
control_004a09e9:
    FMUL st(0), ST(2)
control_004a09eb:
    FADD st(0), ST(5)
control_004a09ed:
    FLD dword ptr [ESP + 0x24]
control_004a09f1:
    FMUL ST(3), ST(0)
control_004a09f3:
    FXCH ST(3)
control_004a09f5:
    FADD st(0), ST(7)
control_004a09f7:
    FXCH ST(2)
control_004a09f9:
    FSTP dword ptr [EBX + ECX*0x8 + 0x20]
control_004a09fd:
    FSTP dword ptr [EBX + ECX*0x8 + 0x24]
control_004a0a01:
    FSTP dword ptr [EBX + ECX*0x8 + 0x28]
control_004a0a05:
    FLD dword ptr [ESP + 0xc]
control_004a0a09:
    FMUL ST(2), ST(0)
control_004a0a0b:
    FMUL ST(1), ST(0)
control_004a0a0d:
    FXCH ST(2)
control_004a0a0f:
    FADDP ST(3), ST(0)
control_004a0a11:
    FLD dword ptr [ESP + 0x18]
control_004a0a15:
    FMULP ST(2), ST(0)
control_004a0a17:
    FXCH ST(1)
control_004a0a19:
    FADDP ST(3), ST(0)
control_004a0a1b:
    FADDP ST(3), ST(0)
control_004a0a1d:
    FST dword ptr [EBX + ESI*0x8 + 0x20]
control_004a0a21:
    FXCH ST(1)
control_004a0a23:
    FST dword ptr [EBX + ESI*0x8 + 0x24]
control_004a0a27:
    FXCH ST(2)
control_004a0a29:
    FST dword ptr [EBX + ESI*0x8 + 0x28]
control_004a0a2d:
    FLD dword ptr [EBX + ECX*0x8 + 0x20]
control_004a0a31:
    FSUB ST(2), ST(0)
control_004a0a33:
    FLD ST(2)
control_004a0a35:
    FXCH ST(1)
control_004a0a37:
    FSTP dword ptr [ESP + 0x10]
control_004a0a3b:
    FMUL st(0), ST(0)
control_004a0a3d:
    FLD dword ptr [EBX + ECX*0x8 + 0x24]
control_004a0a41:
    FSUB ST(4), ST(0)
control_004a0a43:
    FSTP dword ptr [ESP + 0xc]
control_004a0a47:
    FLD dword ptr [EBX + ECX*0x8 + 0x28]
control_004a0a4b:
    FST dword ptr [ESP + 0x8]
control_004a0a4f:
    FSUBP ST(2), ST(0)
control_004a0a51:
    FLD ST(3)
control_004a0a53:
    FMUL st(0), ST(0)
control_004a0a55:
    FADDP ST(1), ST(0)
control_004a0a57:
    FLD ST(1)
control_004a0a59:
    FMUL st(0), ST(0)
control_004a0a5b:
    FADDP ST(1), ST(0)
control_004a0a5d:
    FSQRT
control_004a0a5f:
    FST dword ptr [ESP + 0x20]
control_004a0a63:
    FCOMP dword ptr [physicalControlConstant008faf8c]
control_004a0a69:
    FNSTSW AX
control_004a0a6b:
    SAHF
control_004a0a6c:
    JZ control_004a0bd6
control_004a0a72:
    FLD ST(1)
control_004a0a74:
    FLD ST(3)
control_004a0a76:
    FLD dword ptr [ESP + 0x20]
control_004a0a7a:
    FDIV ST(2), ST(0)
control_004a0a7c:
    FDIV ST(1), ST(0)
control_004a0a7e:
    FXCH ST(2)
control_004a0a80:
    FSTP dword ptr [ESP + 0x14]
control_004a0a84:
    FXCH ST(1)
control_004a0a86:
    FDIVR st(0), ST(2)
control_004a0a88:
    FXCH ST(1)
control_004a0a8a:
    FSTP dword ptr [ESP + 0x18]
control_004a0a8e:
    FSTP dword ptr [ESP + 0x20]
control_004a0a92:
    FXCH ST(1)
control_004a0a94:
    FSTP dword ptr [ESP + 0x44]
control_004a0a98:
    FXCH ST(1)
control_004a0a9a:
    FSTP dword ptr [ESP + 0x48]
control_004a0a9e:
    FSTP dword ptr [ESP + 0x4c]
control_004a0aa2:
    FLD dword ptr [EDX + EBP*0x1 + 0xfc]
control_004a0aa9:
    FLD dword ptr [ESP + 0x14]
control_004a0aad:
    FLD ST(0)
control_004a0aaf:
    FMUL st(0), ST(2)
control_004a0ab1:
    FLD dword ptr [ESP + 0x18]
control_004a0ab5:
    FLD ST(0)
control_004a0ab7:
    FLD dword ptr [EDX + EBP*0x1 + 0x100]
control_004a0abe:
    FMUL ST(1), ST(0)
control_004a0ac0:
    FXCH ST(1)
control_004a0ac2:
    FADDP ST(3), ST(0)
control_004a0ac4:
    FLD dword ptr [ESP + 0x20]
control_004a0ac8:
    FLD ST(0)
control_004a0aca:
    FLD dword ptr [EDX + EBP*0x1 + 0x104]
control_004a0ad1:
    FMUL ST(1), ST(0)
control_004a0ad3:
    FXCH ST(1)
control_004a0ad5:
    FADDP ST(5), ST(0)
control_004a0ad7:
    FXCH ST(4)
control_004a0ad9:
    FMUL ST(5), ST(0)
control_004a0adb:
    FMUL ST(3), ST(0)
control_004a0add:
    FMULP ST(1), ST(0)
control_004a0adf:
    FXCH ST(4)
control_004a0ae1:
    FSUBP ST(5), ST(0)
control_004a0ae3:
    FSUBRP ST(1), ST(0)
control_004a0ae5:
    FXCH ST(2)
control_004a0ae7:
    FSUBP ST(1), ST(0)
control_004a0ae9:
    FLD ST(2)
control_004a0aeb:
    FMUL st(0), ST(0)
control_004a0aed:
    FLD ST(2)
control_004a0aef:
    FMUL st(0), ST(0)
control_004a0af1:
    FADDP ST(1), ST(0)
control_004a0af3:
    FLD ST(1)
control_004a0af5:
    FMUL st(0), ST(0)
control_004a0af7:
    FADDP ST(1), ST(0)
control_004a0af9:
    FSQRT
control_004a0afb:
    FCOM dword ptr [physicalControlConstant008faf8c]
control_004a0b01:
    FNSTSW AX
control_004a0b03:
    SAHF
control_004a0b04:
    FLD dword ptr [ESP + 0x4c]
control_004a0b08:
    FLD dword ptr [ESP + 0x48]
control_004a0b0c:
    FLD dword ptr [ESP + 0x44]
control_004a0b10:
    JZ control_004a0ba9
control_004a0b16:
    FXCH ST(3)
control_004a0b18:
    FDIV ST(6), ST(0)
control_004a0b1a:
    FDIV ST(5), ST(0)
control_004a0b1c:
    FDIVP ST(4), ST(0)
control_004a0b1e:
    FLD dword ptr [EDX + EBP*0x1 + 0xa4]
control_004a0b25:
    FMUL ST(3), ST(0)
control_004a0b27:
    FMUL ST(1), ST(0)
control_004a0b29:
    FMUL ST(2), ST(0)
control_004a0b2b:
    MOV EAX,dword ptr [ESP + 0x4]
control_004a0b2f:
    MOV ECX,dword ptr [ESP]
control_004a0b32:
    FXCH ST(3)
control_004a0b34:
    FADD dword ptr [ESP + 0x10]
control_004a0b38:
    FXCH ST(1)
control_004a0b3a:
    FADD dword ptr [ESP + 0xc]
control_004a0b3e:
    FXCH ST(2)
control_004a0b40:
    FADD dword ptr [ESP + 0x8]
control_004a0b44:
    FLD dword ptr [EDX + EBP*0x1 + 0xa8]
control_004a0b4b:
    FMUL ST(7), ST(0)
control_004a0b4d:
    FMUL ST(6), ST(0)
control_004a0b4f:
    FMUL ST(5), ST(0)
control_004a0b51:
    FXCH ST(2)
control_004a0b53:
    FADD st(0), ST(7)
control_004a0b55:
    FXCH ST(6)
control_004a0b57:
    FADDP ST(3), ST(0)
control_004a0b59:
    FADDP ST(4), ST(0)
control_004a0b5b:
    FXCH ST(4)
control_004a0b5d:
    FST dword ptr [EBX + EAX*0x8 + 0x20]
control_004a0b61:
    FXCH ST(1)
control_004a0b63:
    FSTP dword ptr [EBX + EAX*0x8 + 0x24]
control_004a0b67:
    FXCH ST(2)
control_004a0b69:
    FSTP dword ptr [EBX + EAX*0x8 + 0x28]
control_004a0b6d:
    MOV EBX,dword ptr [ECX + 0x4b8]
control_004a0b73:
    MOV dword ptr [ESP + 0x1c],EBX
control_004a0b77:
    FXCH ST(3)
control_004a0b79:
    FXCH ST(1)
control_004a0b7b:
    FSTP ST(2)
control_004a0b7d:
    FSTP ST(2)
control_004a0b7f:
    FSTP ST(0)
control_004a0b81:
    FSTP ST(0)
control_004a0b83:
    ADD EDX,0x12c
control_004a0b89:
    MOV EAX,dword ptr [ESP + 0x28]
control_004a0b8d:
    INC EAX
control_004a0b8e:
    MOV dword ptr [ESP + 0x28],EAX
control_004a0b92:
    MOV ECX,dword ptr [ESP + 0x1c]
control_004a0b96:
    CMP EAX,ECX
control_004a0b98:
    JL control_004a02bd
control_004a0b9e:
    ADD ESP,0xbc
control_004a0ba4:
    POP EBX
control_004a0ba5:
    POP EBP
control_004a0ba6:
    POP ESI
control_004a0ba7:
    POP EDI
control_004a0ba8:
    RET
control_004a0ba9:
    FSTP ST(6)
control_004a0bab:
    FSTP ST(3)
control_004a0bad:
    FSTP ST(3)
control_004a0baf:
    FSTP ST(0)
control_004a0bb1:
    FLD dword ptr [physicalControlConstant008faf8c]
control_004a0bb7:
    FLD dword ptr [physicalControlConstant008faf8c]
control_004a0bbd:
    FLD dword ptr [physicalControlConstant008faf8c]
control_004a0bc3:
    FXCH ST(3)
control_004a0bc5:
    FXCH ST(2)
control_004a0bc7:
    FXCH ST(5)
control_004a0bc9:
    FXCH ST(2)
control_004a0bcb:
    FXCH ST(4)
control_004a0bcd:
    FXCH ST(1)
control_004a0bcf:
    FXCH ST(4)
control_004a0bd1:
    JMP control_004a0b1e
control_004a0bd6:
    FLD dword ptr [physicalControlConstant008faf8c]
control_004a0bdc:
    FSTP dword ptr [ESP + 0x14]
control_004a0be0:
    FLD dword ptr [physicalControlConstant008faf8c]
control_004a0be6:
    FSTP dword ptr [ESP + 0x18]
control_004a0bea:
    FLD dword ptr [physicalControlConstant008faf8c]
control_004a0bf0:
    FSTP dword ptr [ESP + 0x20]
control_004a0bf4:
    JMP control_004a0a92
control_004a0bf9:
    FLD dword ptr [physicalControlConstant008faf8c]
control_004a0bff:
    FSTP dword ptr [ESP + 0x20]
control_004a0c03:
    FLD dword ptr [physicalControlConstant008faf8c]
control_004a0c09:
    FSTP dword ptr [ESP + 0x18]
control_004a0c0d:
    FLD dword ptr [physicalControlConstant008faf8c]
control_004a0c13:
    FSTP dword ptr [ESP + 0x24]
control_004a0c17:
    JMP control_004a05c8
control_004a0c1c:
    FSTP ST(0)
control_004a0c1e:
    FSTP ST(3)
control_004a0c20:
    FXCH ST(1)
control_004a0c22:
    FXCH ST(3)
control_004a0c24:
    FXCH ST(2)
control_004a0c26:
    JMP control_004a0b7b
