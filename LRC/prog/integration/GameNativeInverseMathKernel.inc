//Actual ACOS7abdb8: dispatcher, SIMD7afff8, baseline7b053c.
//Every x87 destination is decoded from PE bytes; no host acos substitute.
inverseMath_007abdb8:
    PUSH EAX
    PUSH ECX
    PUSH EDX
    CALL nativeClassificationAddress
    TEST dword ptr [EAX],0xfffffe00
    POP EDX
    POP ECX
    POP EAX
inverseMath_007abdc2:
    JNZ inverseMath_007afff8
inverseMath_007abdc8:
    PUSH EAX
    PUSH ECX
    PUSH EDX
    CALL nativeClassificationAddress
    TEST dword ptr [EAX],0xffffffff
    POP EDX
    POP ECX
    POP EAX
inverseMath_007abdd2:
    JNZ inverseMath_007b053c
inverseMath_007abdd8:
    CALL nativeMathCpuInitialize
inverseMath_007abddd:
    JMP inverseMath_007abdb8
inverseMath_007afff8:
    MOVLPD XMM0,qword ptr [ESP + 0x4]
inverseMath_007afffe:
    MOVLPD XMM4,qword ptr [inverseMathTable + 0x1780]
inverseMath_007b0006:
    MOVLPD XMM3,qword ptr [inverseMathTable + 0x17c0]
inverseMath_007b000e:
    XORPD XMM5,XMM5
inverseMath_007b0012:
    MOVLPD XMM2,qword ptr [inverseMathTable + 0x17b8]
inverseMath_007b001a:
    MOVSD XMM1,XMM0
inverseMath_007b001e:
    PSRLQ XMM0,0x2c
inverseMath_007b0023:
    MOVD EDX,XMM0
inverseMath_007b0027:
    MOVSD XMM7,XMM1
inverseMath_007b002b:
    MOV ECX,0x2000
inverseMath_007b0030:
    PINSRW XMM5,ECX,0x2
inverseMath_007b0035:
    MOVSD XMM0,XMM1
inverseMath_007b0039:
    MOV EAX,0x7ffff
inverseMath_007b003e:
    AND EAX,EDX
inverseMath_007b0040:
    SUB EAX,0x3fb00
inverseMath_007b0045:
    CMP EAX,0x3bb
inverseMath_007b004a:
    JNC inverseMath_007b0126
inverseMath_007b0050:
    MULSD XMM1,XMM1
inverseMath_007b0054:
    AND EDX,0xffff
inverseMath_007b005a:
    SUBSD XMM3,XMM1
inverseMath_007b005e:
    SQRTSD XMM3,XMM3
inverseMath_007b0062:
    ANDPD XMM2,XMM7
inverseMath_007b0066:
    AND EDX,0xfffffffc
inverseMath_007b0069:
    SUB EDX,0xfb00
inverseMath_007b006f:
    MOVLPD XMM1,qword ptr [EDX*0x2 + inverseMathTable + 0xf40]
inverseMath_007b0078:
    ORPD XMM2,XMM5
inverseMath_007b007c:
    MOVAPD XMM4,xmmword ptr [EDX*0x4 + inverseMathTable + 0x40]
inverseMath_007b0085:
    MOVSD XMM6,XMM7
inverseMath_007b0089:
    ADDSD XMM7,XMM2
inverseMath_007b008d:
    SUBSD XMM0,XMM2
inverseMath_007b0091:
    MULSD XMM7,XMM0
inverseMath_007b0095:
    MULSD XMM6,XMM1
inverseMath_007b0099:
    MULSD XMM3,XMM2
inverseMath_007b009d:
    MOVSD XMM1,XMM6
inverseMath_007b00a1:
    ADDSD XMM6,XMM3
inverseMath_007b00a5:
    DIVSD XMM7,XMM6
inverseMath_007b00a9:
    MOVLPD XMM0,qword ptr [inverseMathTable + 0x17a8]
inverseMath_007b00b1:
    MOVLPD XMM5,qword ptr [inverseMathTable + 0x1798]
inverseMath_007b00b9:
    SUBSD XMM1,XMM3
inverseMath_007b00bd:
    PSRLQ XMM2,0x3f
inverseMath_007b00c2:
    MOVSD XMM3,XMM1
inverseMath_007b00c6:
    PSLLQ XMM2,0x3f
inverseMath_007b00cb:
    MULSD XMM1,XMM1
inverseMath_007b00cf:
    PSHUFD XMM2,XMM2,0x44
inverseMath_007b00d4:
    MOVLPD XMM6,qword ptr [inverseMathTable + 0x17a0]
inverseMath_007b00dc:
    MULSD XMM3,XMM1
inverseMath_007b00e0:
    MULSD XMM0,XMM1
inverseMath_007b00e4:
    SUB ESP,0x10
inverseMath_007b00e7:
    XORPD XMM4,XMM2
inverseMath_007b00eb:
    MULSD XMM5,XMM3
inverseMath_007b00ef:
    SUBPD XMM4,xmmword ptr [inverseMathTable + 0x1740]
inverseMath_007b00f7:
    MULSD XMM3,XMM1
inverseMath_007b00fb:
    ADDSD XMM0,XMM6
inverseMath_007b00ff:
    MULSD XMM0,XMM3
inverseMath_007b0103:
    SUBSD XMM5,XMM4
inverseMath_007b0107:
    PSHUFD XMM4,XMM4,0xee
inverseMath_007b010c:
    ADDSD XMM0,XMM5
inverseMath_007b0110:
    SUBSD XMM0,XMM7
inverseMath_007b0114:
    SUBSD XMM0,XMM4
inverseMath_007b0118:
    MOVLPD qword ptr [ESP + 0x4],XMM0
inverseMath_007b011e:
    FLD qword ptr [ESP + 0x4]
inverseMath_007b0122:
    ADD ESP,0x10
inverseMath_007b0125:
    RET
inverseMath_007b0126:
    SUB EAX,0x3bb
inverseMath_007b012b:
    CMP EAX,0x41
inverseMath_007b012e:
    JNC inverseMath_007b0261
inverseMath_007b0134:
    PSRLQ XMM7,0x26
inverseMath_007b0139:
    PSLLQ XMM7,0x26
inverseMath_007b013e:
    PMOVMSKB EAX,XMM0
inverseMath_007b0142:
    ANDNPD XMM4,XMM0
inverseMath_007b0146:
    SUBSD XMM1,XMM7
inverseMath_007b014a:
    MOVSD XMM6,XMM7
inverseMath_007b014e:
    MULSD XMM7,XMM7
inverseMath_007b0152:
    ADDSD XMM0,XMM6
inverseMath_007b0156:
    ORPD XMM5,XMM4
inverseMath_007b015a:
    SUBSD XMM3,XMM7
inverseMath_007b015e:
    MULSD XMM0,XMM1
inverseMath_007b0162:
    MOVSD XMM4,XMM3
inverseMath_007b0166:
    SUBSD XMM3,XMM0
inverseMath_007b016a:
    SQRTSD XMM3,XMM3
inverseMath_007b016e:
    AND EAX,0x80
inverseMath_007b0173:
    SHR EAX,0x7
inverseMath_007b0176:
    NEG EAX
inverseMath_007b0178:
    MOVSD XMM7,XMM3
inverseMath_007b017c:
    ANDPD XMM2,XMM3
inverseMath_007b0180:
    PSLLQ XMM3,0x2
inverseMath_007b0185:
    PEXTRW EDX,XMM3,0x3
inverseMath_007b018a:
    ORPD XMM2,XMM5
inverseMath_007b018e:
    MOVD XMM3,EAX
inverseMath_007b0192:
    PSHUFD XMM3,XMM3,0x0
inverseMath_007b0197:
    SUB EDX,0xfec0
inverseMath_007b019d:
    ADD EDX,EDX
inverseMath_007b019f:
    MULSD XMM7,qword ptr [EDX*0x4 + inverseMathTable + 0xf40]
inverseMath_007b01a8:
    MULSD XMM6,XMM2
inverseMath_007b01ac:
    MULSD XMM1,XMM2
inverseMath_007b01b0:
    MULSD XMM2,XMM2
inverseMath_007b01b4:
    SUBSD XMM6,XMM7
inverseMath_007b01b8:
    ANDPD XMM3,xmmword ptr [inverseMathTable + 0x1760]
inverseMath_007b01c0:
    ADDSD XMM6,XMM1
inverseMath_007b01c4:
    SUBSD XMM4,XMM2
inverseMath_007b01c8:
    ADDSD XMM7,XMM7
inverseMath_007b01cc:
    MOVLPD XMM5,qword ptr [inverseMathTable + 0x1798]
inverseMath_007b01d4:
    SUBSD XMM4,XMM0
inverseMath_007b01d8:
    ADDSD XMM7,XMM6
inverseMath_007b01dc:
    MOVLPD XMM0,qword ptr [inverseMathTable + 0x17a8]
inverseMath_007b01e4:
    DIVSD XMM4,XMM7
inverseMath_007b01e8:
    MOVLPD XMM2,qword ptr [inverseMathTable + 0x17a0]
inverseMath_007b01f0:
    ADDPD XMM3,xmmword ptr [EDX*0x8 + inverseMathTable + 0x40]
inverseMath_007b01f9:
    MOVSD XMM1,XMM6
inverseMath_007b01fd:
    MULSD XMM6,XMM6
inverseMath_007b0201:
    MULSD XMM0,XMM6
inverseMath_007b0205:
    MULSD XMM1,XMM6
inverseMath_007b0209:
    SUB ESP,0x10
inverseMath_007b020c:
    MULSD XMM5,XMM1
inverseMath_007b0210:
    MULSD XMM1,XMM6
inverseMath_007b0214:
    ADDSD XMM0,XMM2
inverseMath_007b0218:
    PXOR XMM6,XMM6
inverseMath_007b021c:
    MULSD XMM0,XMM1
inverseMath_007b0220:
    ADDSD XMM5,XMM3
inverseMath_007b0224:
    ADDSD XMM0,XMM5
inverseMath_007b0228:
    AND EAX,0x8000
inverseMath_007b022d:
    PINSRW XMM6,EAX,0x3
inverseMath_007b0232:
    MOVSD XMM5,XMM4
inverseMath_007b0236:
    PSHUFD XMM3,XMM3,0xee
inverseMath_007b023b:
    ADDSD XMM4,XMM3
inverseMath_007b023f:
    SUBSD XMM3,XMM4
inverseMath_007b0243:
    ADDSD XMM5,XMM3
inverseMath_007b0247:
    ADDSD XMM0,XMM5
inverseMath_007b024b:
    ADDSD XMM0,XMM4
inverseMath_007b024f:
    XORPD XMM0,XMM6
inverseMath_007b0253:
    MOVLPD qword ptr [ESP + 0x4],XMM0
inverseMath_007b0259:
    FLD qword ptr [ESP + 0x4]
inverseMath_007b025d:
    ADD ESP,0x10
inverseMath_007b0260:
    RET
inverseMath_007b0261:
    ADD EAX,0x3bbb
inverseMath_007b0266:
    CMP EAX,0x3800
inverseMath_007b026b:
    JNC inverseMath_007b0301
inverseMath_007b0271:
    UNPCKLPD XMM0,XMM0
inverseMath_007b0275:
    MOVAPD XMM6,xmmword ptr [inverseMathTable + 0x0]
inverseMath_007b027d:
    UNPCKLPD XMM1,XMM0
inverseMath_007b0281:
    MOVAPD XMM2,xmmword ptr [inverseMathTable + 0x10]
inverseMath_007b0289:
    MOVAPD XMM4,xmmword ptr [inverseMathTable + 0x20]
inverseMath_007b0291:
    MULPD XMM0,XMM0
inverseMath_007b0295:
    MOVAPD XMM5,xmmword ptr [inverseMathTable + 0x1740]
inverseMath_007b029d:
    SUB ESP,0x10
inverseMath_007b02a0:
    MULPD XMM1,XMM0
inverseMath_007b02a4:
    MULPD XMM6,XMM0
inverseMath_007b02a8:
    MULPD XMM0,XMM0
inverseMath_007b02ac:
    MOVSD XMM3,XMM1
inverseMath_007b02b0:
    MULSD XMM1,XMM1
inverseMath_007b02b4:
    ADDPD XMM6,XMM2
inverseMath_007b02b8:
    MULPD XMM4,XMM0
inverseMath_007b02bc:
    MULSD XMM1,XMM3
inverseMath_007b02c0:
    ADDPD XMM6,XMM4
inverseMath_007b02c4:
    PSHUFD XMM0,XMM5,0xee
inverseMath_007b02c9:
    MULPD XMM1,XMM6
inverseMath_007b02cd:
    PSHUFD XMM6,XMM5,0xee
inverseMath_007b02d2:
    SUBSD XMM0,XMM7
inverseMath_007b02d6:
    PSHUFD XMM2,XMM1,0xee
inverseMath_007b02db:
    SUBSD XMM5,XMM1
inverseMath_007b02df:
    SUBSD XMM6,XMM0
inverseMath_007b02e3:
    SUBSD XMM5,XMM2
inverseMath_007b02e7:
    SUBSD XMM7,XMM6
inverseMath_007b02eb:
    SUBSD XMM5,XMM7
inverseMath_007b02ef:
    ADDSD XMM0,XMM5
inverseMath_007b02f3:
    MOVLPD qword ptr [ESP + 0x4],XMM0
inverseMath_007b02f9:
    FLD qword ptr [ESP + 0x4]
inverseMath_007b02fd:
    ADD ESP,0x10
inverseMath_007b0300:
    RET
inverseMath_007b0301:
    SUB EAX,0x3bfc
inverseMath_007b0306:
    CMP EAX,0x4
inverseMath_007b0309:
    JNC inverseMath_007b0403
inverseMath_007b030f:
    XORPD XMM6,XMM6
inverseMath_007b0313:
    ANDPD XMM7,xmmword ptr [inverseMathTable + 0x1780]
inverseMath_007b031b:
    MOVLPD XMM4,qword ptr [inverseMathTable + 0x17b0]
inverseMath_007b0323:
    MOVAPD XMM1,xmmword ptr [inverseMathTable + 0x0]
inverseMath_007b032b:
    MULSD XMM7,XMM4
inverseMath_007b032f:
    MOVAPD XMM2,xmmword ptr [inverseMathTable + 0x10]
inverseMath_007b0337:
    SUBSD XMM4,XMM7
inverseMath_007b033b:
    MOVAPD XMM3,xmmword ptr [inverseMathTable + 0x20]
inverseMath_007b0343:
    PSHUFD XMM7,XMM4,0x44
inverseMath_007b0348:
    SQRTSD XMM4,XMM4
inverseMath_007b034c:
    MULPD XMM1,XMM7
inverseMath_007b0350:
    PSHUFD XMM5,XMM7,0x44
inverseMath_007b0355:
    PEXTRW EAX,XMM0,0x3
inverseMath_007b035a:
    MULPD XMM7,XMM7
inverseMath_007b035e:
    ADDPD XMM2,XMM1
inverseMath_007b0362:
    MOVLPD XMM1,qword ptr [inverseMathTable + 0x1770]
inverseMath_007b036a:
    MULPD XMM3,XMM7
inverseMath_007b036e:
    CMPLTSD XMM0,XMM6
inverseMath_007b0373:
    MULSD XMM7,XMM5
inverseMath_007b0377:
    ADDPD XMM2,XMM3
inverseMath_007b037b:
    PSHUFD XMM0,XMM0,0x44
inverseMath_007b0380:
    MULSD XMM2,XMM7
inverseMath_007b0384:
    ANDPD XMM0,xmmword ptr [inverseMathTable + 0x1760]
inverseMath_007b038c:
    MULPD XMM2,XMM5
inverseMath_007b0390:
    ANDPD XMM1,XMM4
inverseMath_007b0394:
    PSHUFD XMM3,XMM4,0x44
inverseMath_007b0399:
    SUBSD XMM4,XMM1
inverseMath_007b039d:
    ADDSD XMM3,XMM3
inverseMath_007b03a1:
    MULSD XMM1,XMM1
inverseMath_007b03a5:
    SUBSD XMM3,XMM4
inverseMath_007b03a9:
    SUBSD XMM5,XMM1
inverseMath_007b03ad:
    MULSD XMM4,XMM3
inverseMath_007b03b1:
    PSHUFD XMM3,XMM3,0xee
inverseMath_007b03b6:
    SUBSD XMM5,XMM4
inverseMath_007b03ba:
    DIVSD XMM5,XMM3
inverseMath_007b03be:
    SUB ESP,0x10
inverseMath_007b03c1:
    ADDPD XMM3,XMM3
inverseMath_007b03c5:
    MULPD XMM2,XMM3
inverseMath_007b03c9:
    PSHUFD XMM4,XMM2,0xee
inverseMath_007b03ce:
    ADDSD XMM2,XMM0
inverseMath_007b03d2:
    AND EAX,0x8000
inverseMath_007b03d7:
    PINSRW XMM6,EAX,0x3
inverseMath_007b03dc:
    PSHUFD XMM0,XMM0,0xee
inverseMath_007b03e1:
    ADDSD XMM2,XMM4
inverseMath_007b03e5:
    ADDSD XMM2,XMM5
inverseMath_007b03e9:
    ADDSD XMM2,XMM3
inverseMath_007b03ed:
    ADDSD XMM0,XMM2
inverseMath_007b03f1:
    XORPD XMM0,XMM6
inverseMath_007b03f5:
    MOVLPD qword ptr [ESP + 0x4],XMM0
inverseMath_007b03fb:
    FLD qword ptr [ESP + 0x4]
inverseMath_007b03ff:
    ADD ESP,0x10
inverseMath_007b0402:
    RET
inverseMath_007b0403:
    ADD EAX,0x3fefc
inverseMath_007b0408:
    CMP EAX,0x3ff00
inverseMath_007b040d:
    JC inverseMath_007b04fd
inverseMath_007b0413:
    MOVD ECX,XMM7
inverseMath_007b0417:
    PSRLQ XMM7,0x20
inverseMath_007b041c:
    MOVD EDX,XMM7
inverseMath_007b0420:
    AND EDX,0x7fffffff
inverseMath_007b0426:
    MOV EAX,0x3ff00000
inverseMath_007b042b:
    SUB EAX,EDX
inverseMath_007b042d:
    OR EAX,ECX
inverseMath_007b042f:
    CMP EAX,0x0
inverseMath_007b0432:
    JZ inverseMath_007b04bd
inverseMath_007b0438:
    MOVLPD XMM2,qword ptr [ESP + 0x4]
inverseMath_007b043e:
    MOVD EDX,XMM2
inverseMath_007b0442:
    PSRLQ XMM2,0x20
inverseMath_007b0447:
    MOVD ECX,XMM2
inverseMath_007b044b:
    AND ECX,0x7fffffff
inverseMath_007b0451:
    SUB EDX,0x1
inverseMath_007b0454:
    SBB ECX,0x7ff00000
inverseMath_007b045a:
    CMP ECX,0x0
inverseMath_007b045d:
    JGE inverseMath_007b0522
inverseMath_007b0463:
    XORPD XMM1,XMM1
inverseMath_007b0467:
    XORPD XMM0,XMM0
inverseMath_007b046b:
    MOV EDX,0x7ff0
inverseMath_007b0470:
    PINSRW XMM1,EDX,0x3
inverseMath_007b0475:
    MULSD XMM0,XMM1
inverseMath_007b0479:
    MOV EDX,0x3d
inverseMath_007b047e:
    SUB ESP,0x1c
inverseMath_007b0481:
    MOVLPD qword ptr [ESP + 0x10],XMM0
inverseMath_007b0487:
    MOV dword ptr [ESP + 0xc],EDX
inverseMath_007b048b:
    MOV EDX,ESP
inverseMath_007b048d:
    ADD EDX,0x10
inverseMath_007b0490:
    MOV dword ptr [ESP + 0x8],EDX
inverseMath_007b0494:
    ADD EDX,0xc
inverseMath_007b0497:
    MOV dword ptr [ESP + 0x4],EDX
inverseMath_007b049b:
    MOV dword ptr [ESP],EDX
inverseMath_007b049e:
    CALL nativeDoubleMathError
inverseMath_007b04a3:
    MOVLPD XMM0,qword ptr [ESP + 0x10]
inverseMath_007b04a9:
    ADD ESP,0x1c
inverseMath_007b04ac:
    SUB ESP,0x10
inverseMath_007b04af:
    MOVLPD qword ptr [ESP + 0x4],XMM0
inverseMath_007b04b5:
    FLD qword ptr [ESP + 0x4]
inverseMath_007b04b9:
    ADD ESP,0x10
inverseMath_007b04bc:
    RET
inverseMath_007b04bd:
    PEXTRW EDX,XMM7,0x1
inverseMath_007b04c2:
    SHR EDX,0xf
inverseMath_007b04c5:
    NEG EDX
inverseMath_007b04c7:
    MOVD XMM7,EDX
inverseMath_007b04cb:
    PSHUFD XMM7,XMM7,0x0
inverseMath_007b04d0:
    MOVLPD XMM2,qword ptr [inverseMathTable + 0x1750]
inverseMath_007b04d8:
    MOVLPD XMM0,qword ptr [inverseMathTable + 0x1758]
inverseMath_007b04e0:
    ANDPD XMM2,XMM7
inverseMath_007b04e4:
    ANDPD XMM0,XMM7
inverseMath_007b04e8:
    ADDSD XMM0,XMM2
inverseMath_007b04ec:
    SUB ESP,0x10
inverseMath_007b04ef:
    MOVLPD qword ptr [ESP + 0x4],XMM0
inverseMath_007b04f5:
    FLD qword ptr [ESP + 0x4]
inverseMath_007b04f9:
    ADD ESP,0x10
inverseMath_007b04fc:
    RET
inverseMath_007b04fd:
    MOVLPD XMM2,qword ptr [inverseMathTable + 0x1740]
inverseMath_007b0505:
    MOVLPD XMM0,qword ptr [inverseMathTable + 0x1748]
inverseMath_007b050d:
    ADDSD XMM0,XMM2
inverseMath_007b0511:
    SUB ESP,0x10
inverseMath_007b0514:
    MOVLPD qword ptr [ESP + 0x4],XMM0
inverseMath_007b051a:
    FLD qword ptr [ESP + 0x4]
inverseMath_007b051e:
    ADD ESP,0x10
inverseMath_007b0521:
    RET
inverseMath_007b0522:
    XORPD XMM6,XMM6
inverseMath_007b0526:
    SUB ESP,0x10
inverseMath_007b0529:
    ADDSD XMM0,XMM6
inverseMath_007b052d:
    MOVLPD qword ptr [ESP + 0x4],XMM0
inverseMath_007b0533:
    FLD qword ptr [ESP + 0x4]
inverseMath_007b0537:
    ADD ESP,0x10
inverseMath_007b053a:
    RET
inverseMath_007b053c:
    PUSH EBP
inverseMath_007b053d:
    MOV EBP,ESP
inverseMath_007b053f:
    AND ESP,0xfffffff8
inverseMath_007b0542:
    PUSH EDI
inverseMath_007b0543:
    PUSH ESI
inverseMath_007b0544:
    SUB ESP,0x18
inverseMath_007b0547:
    MOV EDX,0x0
inverseMath_007b054c:
    FNSTCW word ptr [ESP + 0x10]
inverseMath_007b0550:
    MOV ECX,dword ptr [EBP + 0xc]
inverseMath_007b0553:
    MOV EAX,ECX
inverseMath_007b0555:
    AND EAX,0x7fffffff
inverseMath_007b055a:
    SHR ECX,0x1f
inverseMath_007b055d:
    CMP EAX,0x3ff00000
inverseMath_007b0562:
    JNC inverseMath_007b08e6
inverseMath_007b0568:
    CMP EAX,0x3fd87de3
inverseMath_007b056d:
    JA inverseMath_007b07cf
inverseMath_007b0573:
    CMP EAX,0x3fb00000
inverseMath_007b0578:
    JNC inverseMath_007b06c8
inverseMath_007b057e:
    CMP EAX,0x3f900000
inverseMath_007b0583:
    JNC inverseMath_007b062b
inverseMath_007b0589:
    CMP EAX,0x3c600000
inverseMath_007b058e:
    JNC inverseMath_007b05a2
inverseMath_007b0590:
    FLD tbyte ptr [inverseMathTable + 0x1980]
inverseMath_007b0596:
    FSUB qword ptr [EBP + 0x8]
inverseMath_007b0599:
    ADD ESP,0x18
inverseMath_007b059c:
    POP ESI
inverseMath_007b059d:
    POP EDI
inverseMath_007b059e:
    MOV ESP,EBP
inverseMath_007b05a0:
    POP EBP
inverseMath_007b05a1:
    RET
inverseMath_007b05a2:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b05a5:
    FMUL qword ptr [inverseMathTable + 0x19a0]
inverseMath_007b05ab:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b05ae:
    FLD qword ptr [inverseMathTable + 0x1918]
inverseMath_007b05b4:
    FXCH ST(2)
inverseMath_007b05b6:
    FSTP qword ptr [ESP + 0x8]
inverseMath_007b05ba:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b05bd:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b05c0:
    FMUL st(0), ST(0)
inverseMath_007b05c2:
    FLD ST(0)
inverseMath_007b05c4:
    FMUL st(0), ST(0)
inverseMath_007b05c6:
    FLD qword ptr [ESP + 0x8]
inverseMath_007b05ca:
    FLD qword ptr [inverseMathTable + 0x19a8]
inverseMath_007b05d0:
    FMUL st(0), ST(5)
inverseMath_007b05d2:
    FSUBP ST(1), ST(0)
inverseMath_007b05d4:
    FSUB ST(3), ST(0)
inverseMath_007b05d6:
    FLD qword ptr [inverseMathTable + 0x1910]
inverseMath_007b05dc:
    FMUL st(0), ST(2)
inverseMath_007b05de:
    FADD qword ptr [inverseMathTable + 0x1908]
inverseMath_007b05e4:
    FMUL st(0), ST(2)
inverseMath_007b05e6:
    FXCH ST(6)
inverseMath_007b05e8:
    FMULP ST(2), ST(0)
inverseMath_007b05ea:
    FXCH ST(1)
inverseMath_007b05ec:
    FADD qword ptr [inverseMathTable + 0x18f0]
inverseMath_007b05f2:
    FMULP ST(2), ST(0)
inverseMath_007b05f4:
    FXCH ST(1)
inverseMath_007b05f6:
    FADDP ST(4), ST(0)
inverseMath_007b05f8:
    FLD qword ptr [inverseMathTable + 0x19b0]
inverseMath_007b05fe:
    FXCH ST(3)
inverseMath_007b0600:
    FMULP ST(4), ST(0)
inverseMath_007b0602:
    FLD qword ptr [inverseMathTable + 0x19b0]
inverseMath_007b0608:
    FXCH ST(2)
inverseMath_007b060a:
    FADDP ST(4), ST(0)
inverseMath_007b060c:
    FXCH ST(3)
inverseMath_007b060e:
    FSUBR qword ptr [inverseMathTable + 0x19b8]
inverseMath_007b0614:
    FXCH ST(1)
inverseMath_007b0616:
    FSUB st(0), ST(3)
inverseMath_007b0618:
    FSUBR ST(2), ST(0)
inverseMath_007b061a:
    FXCH ST(2)
inverseMath_007b061c:
    FADDP ST(3), ST(0)
inverseMath_007b061e:
    FSUBRP ST(2), ST(0)
inverseMath_007b0620:
    FADDP ST(1), ST(0)
inverseMath_007b0622:
    ADD ESP,0x18
inverseMath_007b0625:
    POP ESI
inverseMath_007b0626:
    POP EDI
inverseMath_007b0627:
    MOV ESP,EBP
inverseMath_007b0629:
    POP EBP
inverseMath_007b062a:
    RET
inverseMath_007b062b:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b062e:
    FMUL qword ptr [inverseMathTable + 0x19a0]
inverseMath_007b0634:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b0637:
    FLD qword ptr [inverseMathTable + 0x1900]
inverseMath_007b063d:
    FXCH ST(2)
inverseMath_007b063f:
    FSTP qword ptr [ESP + 0x8]
inverseMath_007b0643:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b0646:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b0649:
    FMUL st(0), ST(0)
inverseMath_007b064b:
    FLD ST(0)
inverseMath_007b064d:
    FMUL st(0), ST(0)
inverseMath_007b064f:
    FLD qword ptr [ESP + 0x8]
inverseMath_007b0653:
    FXCH ST(1)
inverseMath_007b0655:
    FMUL ST(5), ST(0)
inverseMath_007b0657:
    FXCH ST(5)
inverseMath_007b0659:
    FADD qword ptr [inverseMathTable + 0x18f8]
inverseMath_007b065f:
    FMUL st(0), ST(5)
inverseMath_007b0661:
    FADD qword ptr [inverseMathTable + 0x18f0]
inverseMath_007b0667:
    FLD qword ptr [inverseMathTable + 0x19a8]
inverseMath_007b066d:
    FMUL st(0), ST(5)
inverseMath_007b066f:
    FXCH ST(3)
inverseMath_007b0671:
    FMULP ST(1), ST(0)
inverseMath_007b0673:
    FXCH ST(2)
inverseMath_007b0675:
    FSUBP ST(1), ST(0)
inverseMath_007b0677:
    FSUB ST(2), ST(0)
inverseMath_007b0679:
    FLD qword ptr [inverseMathTable + 0x18e8]
inverseMath_007b067f:
    FMUL st(0), ST(5)
inverseMath_007b0681:
    FADD qword ptr [inverseMathTable + 0x18e0]
inverseMath_007b0687:
    FMUL st(0), ST(5)
inverseMath_007b0689:
    FLD qword ptr [inverseMathTable + 0x19b0]
inverseMath_007b068f:
    FXCH ST(1)
inverseMath_007b0691:
    FADD qword ptr [inverseMathTable + 0x18d8]
inverseMath_007b0697:
    FMULP ST(6), ST(0)
inverseMath_007b0699:
    FLD qword ptr [inverseMathTable + 0x19b0]
inverseMath_007b069f:
    FXCH ST(3)
inverseMath_007b06a1:
    FADDP ST(6), ST(0)
inverseMath_007b06a3:
    FXCH ST(4)
inverseMath_007b06a5:
    FMULP ST(5), ST(0)
inverseMath_007b06a7:
    FSUB ST(1), ST(0)
inverseMath_007b06a9:
    FXCH ST(2)
inverseMath_007b06ab:
    FADDP ST(4), ST(0)
inverseMath_007b06ad:
    FXCH ST(3)
inverseMath_007b06af:
    FSUBR qword ptr [inverseMathTable + 0x19b8]
inverseMath_007b06b5:
    FXCH ST(2)
inverseMath_007b06b7:
    FSUBR st(0), ST(3)
inverseMath_007b06b9:
    FADDP ST(1), ST(0)
inverseMath_007b06bb:
    FSUBP ST(1), ST(0)
inverseMath_007b06bd:
    FADDP ST(1), ST(0)
inverseMath_007b06bf:
    ADD ESP,0x18
inverseMath_007b06c2:
    POP ESI
inverseMath_007b06c3:
    POP EDI
inverseMath_007b06c4:
    MOV ESP,EBP
inverseMath_007b06c6:
    POP EBP
inverseMath_007b06c7:
    RET
inverseMath_007b06c8:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b06cb:
    FMUL qword ptr [inverseMathTable + 0x19a0]
inverseMath_007b06d1:
    FLD qword ptr [inverseMathTable + 0x1898]
inverseMath_007b06d7:
    FXCH ST(1)
inverseMath_007b06d9:
    FSTP qword ptr [ESP + 0x8]
inverseMath_007b06dd:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b06e0:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b06e3:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b06e6:
    FMUL st(0), ST(0)
inverseMath_007b06e8:
    FLD ST(0)
inverseMath_007b06ea:
    FMUL st(0), ST(0)
inverseMath_007b06ec:
    FLD qword ptr [ESP + 0x8]
inverseMath_007b06f0:
    FXCH ST(1)
inverseMath_007b06f2:
    FMUL ST(5), ST(0)
inverseMath_007b06f4:
    FXCH ST(5)
inverseMath_007b06f6:
    FADD qword ptr [inverseMathTable + 0x1890]
inverseMath_007b06fc:
    FMUL st(0), ST(5)
inverseMath_007b06fe:
    FADD qword ptr [inverseMathTable + 0x1888]
inverseMath_007b0704:
    FLD qword ptr [inverseMathTable + 0x19a8]
inverseMath_007b070a:
    FMUL st(0), ST(5)
inverseMath_007b070c:
    FXCH ST(1)
inverseMath_007b070e:
    FMUL st(0), ST(6)
inverseMath_007b0710:
    FADD qword ptr [inverseMathTable + 0x1880]
inverseMath_007b0716:
    FMUL st(0), ST(6)
inverseMath_007b0718:
    FADD qword ptr [inverseMathTable + 0x1878]
inverseMath_007b071e:
    FXCH ST(1)
inverseMath_007b0720:
    FSUBP ST(2), ST(0)
inverseMath_007b0722:
    FMUL st(0), ST(5)
inverseMath_007b0724:
    FXCH ST(1)
inverseMath_007b0726:
    FSUB ST(3), ST(0)
inverseMath_007b0728:
    FXCH ST(3)
inverseMath_007b072a:
    FMUL ST(4), ST(0)
inverseMath_007b072c:
    FXCH ST(1)
inverseMath_007b072e:
    FADD qword ptr [inverseMathTable + 0x1870]
inverseMath_007b0734:
    FMUL st(0), ST(5)
inverseMath_007b0736:
    FLD ST(3)
inverseMath_007b0738:
    FMUL st(0), ST(2)
inverseMath_007b073a:
    FADDP ST(5), ST(0)
inverseMath_007b073c:
    FLD ST(3)
inverseMath_007b073e:
    FMUL st(0), ST(0)
inverseMath_007b0740:
    FLD qword ptr [inverseMathTable + 0x18c8]
inverseMath_007b0746:
    FMUL st(0), ST(7)
inverseMath_007b0748:
    FADD qword ptr [inverseMathTable + 0x18c0]
inverseMath_007b074e:
    FMUL st(0), ST(7)
inverseMath_007b0750:
    FADD qword ptr [inverseMathTable + 0x18b8]
inverseMath_007b0756:
    FMUL st(0), ST(7)
inverseMath_007b0758:
    FADD qword ptr [inverseMathTable + 0x18b0]
inverseMath_007b075e:
    FMUL st(0), ST(7)
inverseMath_007b0760:
    FADD qword ptr [inverseMathTable + 0x18a8]
inverseMath_007b0766:
    FMULP ST(7), ST(0)
inverseMath_007b0768:
    FLD qword ptr [inverseMathTable + 0x18d0]
inverseMath_007b076e:
    FMUL ST(6), ST(0)
inverseMath_007b0770:
    FMULP ST(1), ST(0)
inverseMath_007b0772:
    FLD ST(4)
inverseMath_007b0774:
    FXCH ST(7)
inverseMath_007b0776:
    FADD qword ptr [inverseMathTable + 0x18a0]
inverseMath_007b077c:
    FMULP ST(4), ST(0)
inverseMath_007b077e:
    FXCH ST(3)
inverseMath_007b0780:
    FADDP ST(1), ST(0)
inverseMath_007b0782:
    FADDP ST(4), ST(0)
inverseMath_007b0784:
    FLD ST(2)
inverseMath_007b0786:
    FMUL st(0), ST(4)
inverseMath_007b0788:
    FXCH ST(2)
inverseMath_007b078a:
    FADD ST(4), ST(0)
inverseMath_007b078c:
    FMUL st(0), ST(3)
inverseMath_007b078e:
    FXCH ST(1)
inverseMath_007b0790:
    FMUL ST(4), ST(0)
inverseMath_007b0792:
    FXCH ST(1)
inverseMath_007b0794:
    FADD ST(5), ST(0)
inverseMath_007b0796:
    FXCH ST(4)
inverseMath_007b0798:
    FADDP ST(2), ST(0)
inverseMath_007b079a:
    FXCH ST(2)
inverseMath_007b079c:
    FSUBR st(0), ST(4)
inverseMath_007b079e:
    FXCH ST(1)
inverseMath_007b07a0:
    FADDP ST(2), ST(0)
inverseMath_007b07a2:
    FSUBP ST(2), ST(0)
inverseMath_007b07a4:
    FADDP ST(1), ST(0)
inverseMath_007b07a6:
    FSUBR qword ptr [inverseMathTable + 0x19b8]
inverseMath_007b07ac:
    FLD qword ptr [inverseMathTable + 0x19b0]
inverseMath_007b07b2:
    FLD qword ptr [inverseMathTable + 0x19b0]
inverseMath_007b07b8:
    FSUB st(0), ST(3)
inverseMath_007b07ba:
    FSUBR ST(1), ST(0)
inverseMath_007b07bc:
    FXCH ST(1)
inverseMath_007b07be:
    FADDP ST(3), ST(0)
inverseMath_007b07c0:
    FXCH ST(2)
inverseMath_007b07c2:
    FSUBP ST(1), ST(0)
inverseMath_007b07c4:
    FADDP ST(1), ST(0)
inverseMath_007b07c6:
    ADD ESP,0x18
inverseMath_007b07c9:
    POP ESI
inverseMath_007b07ca:
    POP EDI
inverseMath_007b07cb:
    MOV ESP,EBP
inverseMath_007b07cd:
    POP EBP
inverseMath_007b07ce:
    RET
inverseMath_007b07cf:
    MOVZX EDI,word ptr [ESP + 0x10]
inverseMath_007b07d4:
    MOV ESI,EDI
inverseMath_007b07d6:
    AND ESI,0x300
inverseMath_007b07dc:
    CMP ESI,0x300
inverseMath_007b07e2:
    JZ inverseMath_007b07f8
inverseMath_007b07e4:
    OR EDI,0xffff0300
inverseMath_007b07ea:
    MOV word ptr [ESP + 0x14],DI
inverseMath_007b07ef:
    FLDCW word ptr [ESP + 0x14]
inverseMath_007b07f3:
    MOV EDX,0x1
inverseMath_007b07f8:
    CMP EAX,0x3fed906b
inverseMath_007b07fd:
    JNC inverseMath_007b0830
inverseMath_007b07ff:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b0802:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b0805:
    FXCH ST(1)
inverseMath_007b0807:
    FMUL st(0), ST(0)
inverseMath_007b0809:
    FSUBR qword ptr [inverseMathTable + 0x1970]
inverseMath_007b080f:
    FSQRT
inverseMath_007b0811:
    FXCH ST(1)
inverseMath_007b0813:
    FABS
inverseMath_007b0815:
    FXCH ST(1)
inverseMath_007b0817:
    FPATAN
inverseMath_007b0819:
    FMUL qword ptr [ECX*0x8 + inverseMathTable + 0x1970]
inverseMath_007b0820:
    FLD tbyte ptr [inverseMathTable + 0x1980]
inverseMath_007b0826:
    FSUBRP ST(1), ST(0)
inverseMath_007b0828:
    FSTP qword ptr [ESP]
inverseMath_007b082b:
    JMP inverseMath_007b08d2
inverseMath_007b0830:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b0833:
    FLD tbyte ptr [inverseMathTable + 0x1850]
inverseMath_007b0839:
    FLD tbyte ptr [inverseMathTable + 0x1830]
inverseMath_007b083f:
    FLD tbyte ptr [inverseMathTable + 0x1810]
inverseMath_007b0845:
    FXCH ST(3)
inverseMath_007b0847:
    FABS
inverseMath_007b0849:
    FSUBR qword ptr [inverseMathTable + 0x1970]
inverseMath_007b084f:
    FMUL qword ptr [inverseMathTable + 0x1860]
inverseMath_007b0855:
    FSQRT
inverseMath_007b0857:
    FLD tbyte ptr [inverseMathTable + 0x17f0]
inverseMath_007b085d:
    FLD tbyte ptr [inverseMathTable + 0x1840]
inverseMath_007b0863:
    FXCH ST(2)
inverseMath_007b0865:
    FST qword ptr [EBP + 0x8]
inverseMath_007b0868:
    FLD ST(0)
inverseMath_007b086a:
    FMUL st(0), ST(0)
inverseMath_007b086c:
    FLD ST(0)
inverseMath_007b086e:
    FMUL st(0), ST(0)
inverseMath_007b0870:
    TEST ECX,ECX
inverseMath_007b0872:
    FMUL ST(6), ST(0)
inverseMath_007b0874:
    FMUL ST(4), ST(0)
inverseMath_007b0876:
    FXCH ST(6)
inverseMath_007b0878:
    FADDP ST(5), ST(0)
inverseMath_007b087a:
    FXCH ST(4)
inverseMath_007b087c:
    FMUL st(0), ST(5)
inverseMath_007b087e:
    FADDP ST(6), ST(0)
inverseMath_007b0880:
    FXCH ST(4)
inverseMath_007b0882:
    FMUL ST(5), ST(0)
inverseMath_007b0884:
    FLD tbyte ptr [inverseMathTable + 0x1820]
inverseMath_007b088a:
    FADDP ST(3), ST(0)
inverseMath_007b088c:
    FMUL ST(2), ST(0)
inverseMath_007b088e:
    FXCH ST(5)
inverseMath_007b0890:
    FADDP ST(1), ST(0)
inverseMath_007b0892:
    FMUL st(0), ST(4)
inverseMath_007b0894:
    FLD tbyte ptr [inverseMathTable + 0x1800]
inverseMath_007b089a:
    FADDP ST(2), ST(0)
inverseMath_007b089c:
    FXCH ST(4)
inverseMath_007b089e:
    FMULP ST(1), ST(0)
inverseMath_007b08a0:
    FLD tbyte ptr [inverseMathTable + 0x17e0]
inverseMath_007b08a6:
    FADDP ST(1), ST(0)
inverseMath_007b08a8:
    FMULP ST(1), ST(0)
inverseMath_007b08aa:
    FADDP ST(2), ST(0)
inverseMath_007b08ac:
    FMUL ST(1), ST(0)
inverseMath_007b08ae:
    FADDP ST(1), ST(0)
inverseMath_007b08b0:
    JZ inverseMath_007b08c7
inverseMath_007b08b2:
    FLD qword ptr [inverseMathTable + 0x1928]
inverseMath_007b08b8:
    FMULP ST(1), ST(0)
inverseMath_007b08ba:
    FLD tbyte ptr [inverseMathTable + 0x1950]
inverseMath_007b08c0:
    FADDP ST(1), ST(0)
inverseMath_007b08c2:
    FSTP qword ptr [ESP]
inverseMath_007b08c5:
    JMP inverseMath_007b08d2
inverseMath_007b08c7:
    FLD qword ptr [inverseMathTable + 0x1868]
inverseMath_007b08cd:
    FMULP ST(1), ST(0)
inverseMath_007b08cf:
    FSTP qword ptr [ESP]
inverseMath_007b08d2:
    TEST EDX,EDX
inverseMath_007b08d4:
    JZ inverseMath_007b08da
inverseMath_007b08d6:
    FLDCW word ptr [ESP + 0x10]
inverseMath_007b08da:
    FLD qword ptr [ESP]
inverseMath_007b08dd:
    ADD ESP,0x18
inverseMath_007b08e0:
    POP ESI
inverseMath_007b08e1:
    POP EDI
inverseMath_007b08e2:
    MOV ESP,EBP
inverseMath_007b08e4:
    POP EBP
inverseMath_007b08e5:
    RET
inverseMath_007b08e6:
    MOV ESI,dword ptr [EBP + 0x8]
inverseMath_007b08e9:
    LEA EDX,[EAX + 0xc0100000]
inverseMath_007b08ef:
    OR EDX,ESI
inverseMath_007b08f1:
    JNZ inverseMath_007b091b
inverseMath_007b08f3:
    TEST ECX,ECX
inverseMath_007b08f5:
    JZ inverseMath_007b090c
inverseMath_007b08f7:
    FLD tbyte ptr [inverseMathTable + 0x1950]
inverseMath_007b08fd:
    FSUB qword ptr [inverseMathTable + 0x1960]
inverseMath_007b0903:
    ADD ESP,0x18
inverseMath_007b0906:
    POP ESI
inverseMath_007b0907:
    POP EDI
inverseMath_007b0908:
    MOV ESP,EBP
inverseMath_007b090a:
    POP EBP
inverseMath_007b090b:
    RET
inverseMath_007b090c:
    FLD qword ptr [inverseMathTable + 0x1940]
inverseMath_007b0912:
    ADD ESP,0x18
inverseMath_007b0915:
    POP ESI
inverseMath_007b0916:
    POP EDI
inverseMath_007b0917:
    MOV ESP,EBP
inverseMath_007b0919:
    POP EBP
inverseMath_007b091a:
    RET
inverseMath_007b091b:
    ADD EAX,0x80100000
inverseMath_007b0920:
    TEST EAX,EAX
inverseMath_007b0922:
    JL inverseMath_007b0934
inverseMath_007b0924:
    OR EAX,ESI
inverseMath_007b0926:
    JZ inverseMath_007b0934
inverseMath_007b0928:
    FLD qword ptr [EBP + 0x8]
inverseMath_007b092b:
    ADD ESP,0x18
inverseMath_007b092e:
    POP ESI
inverseMath_007b092f:
    POP EDI
inverseMath_007b0930:
    MOV ESP,EBP
inverseMath_007b0932:
    POP EBP
inverseMath_007b0933:
    RET
inverseMath_007b0934:
    FLD qword ptr [inverseMathTable + 0x1930]
inverseMath_007b093a:
    FMUL qword ptr [inverseMathTable + 0x1940]
inverseMath_007b0940:
    FSTP qword ptr [ESP]
inverseMath_007b0943:
    LEA ECX,[EBP + 0x8]
inverseMath_007b0946:
    LEA EDX,[EBP + 0x8]
inverseMath_007b0949:
    LEA EAX,[ESP]
inverseMath_007b094c:
    PUSH 0x3a
inverseMath_007b094e:
    PUSH EAX
inverseMath_007b094f:
    PUSH EDX
inverseMath_007b0950:
    PUSH ECX
inverseMath_007b0951:
    CALL nativeDoubleMathError
inverseMath_007b0956:
    FLD qword ptr [ESP + 0x10]
inverseMath_007b095a:
    ADD ESP,0x28
inverseMath_007b095d:
    POP ESI
inverseMath_007b095e:
    POP EDI
inverseMath_007b095f:
    MOV ESP,EBP
inverseMath_007b0961:
    POP EBP
inverseMath_007b0962:
    RET
