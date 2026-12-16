// Native 0041e2d0, source-only transcription from output/garage_factory_visual_delegate.
native_0041e2d0:
    PUSH EDI
native_0041e2d1:
    PUSH ESI
native_0041e2d2:
    PUSH EBP
native_0041e2d3:
    PUSH EBX
native_0041e2d4:
    SUB ESP,0x30
native_0041e2d7:
    MOV ESI,dword ptr [ESP + 0x44]
native_0041e2db:
    MOV EAX,dword ptr [ECX + 0xc]
native_0041e2de:
    XOR EBP,EBP
native_0041e2e0:
    MOV EBX,dword ptr [EAX + 0x34]
native_0041e2e3:
    TEST EBX,EBX
native_0041e2e5:
    JLE native_0041e30f
native_0041e2e7:
    MOV EDX,dword ptr [EAX + 0x38]
native_0041e2ea:
    LEA EAX,[EBP + EBP*0x1]
native_0041e2ee:
    ADD EAX,EAX
native_0041e2f0:
    ADD EAX,EAX
native_0041e2f2:
    SUB EAX,EBP
native_0041e2f4:
    LEA EAX,[EBP + EAX*0x4]
native_0041e2f8:
    ADD EAX,EAX
native_0041e2fa:
    ADD EAX,EAX
native_0041e2fc:
    LEA EDI,[EDX + EAX*0x1]
native_0041e2ff:
    CMP ESI,dword ptr [EDI]
native_0041e301:
    JZ native_0041e503
native_0041e307:
    ADD EAX,0x74
native_0041e30a:
    INC EBP
native_0041e30b:
    CMP EBP,EBX
native_0041e30d:
    JL native_0041e2fc
native_0041e30f:
    MOV EAX,lrcFactoryVisualIdentity
native_0041e314:
    FLD dword ptr [ECX + 0xa4]
native_0041e31a:
    FLD ST(0)
native_0041e31c:
    FLD dword ptr [EAX]
native_0041e31e:
    FMUL ST(1), ST(0)
native_0041e320:
    FLD dword ptr [ECX + 0xb0]
native_0041e326:
    FLD ST(0)
native_0041e328:
    FLD dword ptr [EAX + 0x4]
native_0041e32b:
    FMUL ST(1), ST(0)
native_0041e32d:
    FXCH ST(1)
native_0041e32f:
    FADDP ST(4), ST(0)
native_0041e331:
    FLD dword ptr [ECX + 0xbc]
native_0041e337:
    FLD ST(0)
native_0041e339:
    FLD ST(1)
native_0041e33b:
    FXCH ST(1)
native_0041e33d:
    FMUL dword ptr [EAX + 0x8]
native_0041e340:
    FADDP ST(6), ST(0)
native_0041e342:
    FLD ST(3)
native_0041e344:
    FXCH ST(6)
native_0041e346:
    FSTP dword ptr [ESP]
native_0041e349:
    FLD ST(6)
native_0041e34b:
    MOV EDX,dword ptr [ESP]
native_0041e34e:
    FMUL dword ptr [EAX + 0xc]
native_0041e351:
    FXCH ST(6)
native_0041e353:
    FMUL dword ptr [EAX + 0x10]
native_0041e356:
    FADDP ST(6), ST(0)
native_0041e358:
    FLD ST(1)
native_0041e35a:
    FMUL dword ptr [EAX + 0x14]
native_0041e35d:
    FADDP ST(6), ST(0)
native_0041e35f:
    FLD ST(6)
native_0041e361:
    FXCH ST(6)
native_0041e363:
    FSTP dword ptr [ESP + 0xc]
native_0041e367:
    FLD ST(3)
native_0041e369:
    FXCH ST(6)
native_0041e36b:
    FMUL dword ptr [EAX + 0x18]
native_0041e36e:
    FXCH ST(6)
native_0041e370:
    FMUL dword ptr [EAX + 0x1c]
native_0041e373:
    FADDP ST(6), ST(0)
native_0041e375:
    FLD dword ptr [EAX + 0x20]
native_0041e378:
    FMUL ST(1), ST(0)
native_0041e37a:
    FXCH ST(1)
native_0041e37c:
    FADDP ST(6), ST(0)
native_0041e37e:
    FXCH ST(5)
native_0041e380:
    FSTP dword ptr [ESP + 0x18]
native_0041e384:
    FLD dword ptr [EAX + 0x24]
native_0041e387:
    FMUL ST(6), ST(0)
native_0041e389:
    FXCH ST(6)
native_0041e38b:
    FADD dword ptr [ECX + 0xc8]
native_0041e391:
    FXCH ST(3)
native_0041e393:
    FMUL dword ptr [EAX + 0x28]
native_0041e396:
    FADDP ST(3), ST(0)
native_0041e398:
    FMUL dword ptr [EAX + 0x2c]
native_0041e39b:
    FADDP ST(2), ST(0)
native_0041e39d:
    FXCH ST(1)
native_0041e39f:
    FSTP dword ptr [ESP + 0x24]
native_0041e3a3:
    FLD dword ptr [ECX + 0xa8]
native_0041e3a9:
    FLD ST(0)
native_0041e3ab:
    FMULP ST(3), ST(0)
native_0041e3ad:
    FLD dword ptr [ECX + 0xb4]
native_0041e3b3:
    FLD ST(0)
native_0041e3b5:
    FMULP ST(3), ST(0)
native_0041e3b7:
    FXCH ST(2)
native_0041e3b9:
    FADDP ST(3), ST(0)
native_0041e3bb:
    FLD ST(1)
native_0041e3bd:
    FLD dword ptr [ECX + 0xc0]
native_0041e3c3:
    FLD ST(0)
native_0041e3c5:
    FMUL dword ptr [EAX + 0x8]
native_0041e3c8:
    FADDP ST(5), ST(0)
native_0041e3ca:
    FLD ST(3)
native_0041e3cc:
    FXCH ST(5)
native_0041e3ce:
    FSTP dword ptr [ESP + 0x4]
native_0041e3d2:
    FLD ST(2)
native_0041e3d4:
    MOV EBX,dword ptr [ESP + 0x4]
native_0041e3d8:
    FMUL dword ptr [EAX + 0xc]
native_0041e3db:
    FXCH ST(5)
native_0041e3dd:
    FMUL dword ptr [EAX + 0x10]
native_0041e3e0:
    FADDP ST(5), ST(0)
native_0041e3e2:
    FLD ST(0)
native_0041e3e4:
    FMUL dword ptr [EAX + 0x14]
native_0041e3e7:
    FADDP ST(5), ST(0)
native_0041e3e9:
    FLD ST(2)
native_0041e3eb:
    FXCH ST(5)
native_0041e3ed:
    FSTP dword ptr [ESP + 0x10]
native_0041e3f1:
    FXCH ST(2)
native_0041e3f3:
    FMUL st(0), ST(6)
native_0041e3f5:
    FXCH ST(4)
native_0041e3f7:
    FMUL dword ptr [EAX + 0x18]
native_0041e3fa:
    FLD dword ptr [EAX + 0x1c]
native_0041e3fd:
    FMUL ST(2), ST(0)
native_0041e3ff:
    FXCH ST(2)
native_0041e401:
    FADDP ST(1), ST(0)
native_0041e403:
    FLD ST(2)
native_0041e405:
    FMUL st(0), ST(6)
native_0041e407:
    FADDP ST(1), ST(0)
native_0041e409:
    FSTP dword ptr [ESP + 0x1c]
native_0041e40d:
    FXCH ST(3)
native_0041e40f:
    FADD dword ptr [ECX + 0xcc]
native_0041e415:
    FXCH ST(2)
native_0041e417:
    FMUL dword ptr [EAX + 0x28]
native_0041e41a:
    FADDP ST(2), ST(0)
native_0041e41c:
    FMUL dword ptr [EAX + 0x2c]
native_0041e41f:
    FADDP ST(1), ST(0)
native_0041e421:
    FSTP dword ptr [ESP + 0x28]
native_0041e425:
    FLD dword ptr [ECX + 0xac]
native_0041e42b:
    FLD dword ptr [ECX + 0xb8]
native_0041e431:
    FMUL ST(2), ST(0)
native_0041e433:
    FLD dword ptr [EAX]
native_0041e435:
    FMUL st(0), ST(2)
native_0041e437:
    FLD dword ptr [EAX + 0x4]
native_0041e43a:
    FMUL st(0), ST(2)
native_0041e43c:
    FADDP ST(1), ST(0)
native_0041e43e:
    FLD dword ptr [ECX + 0xc4]
native_0041e444:
    FMUL ST(5), ST(0)
native_0041e446:
    FLD dword ptr [EAX + 0x8]
native_0041e449:
    FMUL st(0), ST(1)
native_0041e44b:
    FADDP ST(2), ST(0)
native_0041e44d:
    FXCH ST(1)
native_0041e44f:
    FSTP dword ptr [ESP + 0x8]
native_0041e453:
    MOV EBP,dword ptr [ESP + 0x8]
native_0041e457:
    FLD dword ptr [EAX + 0xc]
native_0041e45a:
    FMUL st(0), ST(3)
native_0041e45c:
    FLD dword ptr [EAX + 0x10]
native_0041e45f:
    FMUL st(0), ST(3)
native_0041e461:
    FADDP ST(1), ST(0)
native_0041e463:
    FLD dword ptr [EAX + 0x14]
native_0041e466:
    FMUL st(0), ST(2)
native_0041e468:
    FADDP ST(1), ST(0)
native_0041e46a:
    FSTP dword ptr [ESP + 0x14]
native_0041e46e:
    FLD dword ptr [EAX + 0x18]
native_0041e471:
    FMUL st(0), ST(3)
native_0041e473:
    FADDP ST(4), ST(0)
native_0041e475:
    FXCH ST(4)
native_0041e477:
    FADDP ST(3), ST(0)
native_0041e479:
    FXCH ST(2)
native_0041e47b:
    FSTP dword ptr [ESP + 0x20]
native_0041e47f:
    FMULP ST(3), ST(0)
native_0041e481:
    FXCH ST(2)
native_0041e483:
    FADD dword ptr [ECX + 0xd0]
native_0041e489:
    MOV ECX,dword ptr [ECX + 0x88]
native_0041e48f:
    FXCH ST(2)
native_0041e491:
    FMUL dword ptr [EAX + 0x28]
native_0041e494:
    FADDP ST(2), ST(0)
native_0041e496:
    FMUL dword ptr [EAX + 0x2c]
native_0041e499:
    FADDP ST(1), ST(0)
native_0041e49b:
    LEA EAX,[ESI + ESI*0x4]
native_0041e49e:
    FSTP dword ptr [ESP + 0x2c]
native_0041e4a2:
    ADD EAX,EAX
native_0041e4a4:
    ADD EAX,EAX
native_0041e4a6:
    MOV dword ptr [ECX + EAX*0x8],EDX
native_0041e4a9:
    MOV ESI,dword ptr [ESP + 0xc]
native_0041e4ad:
    MOV EDX,dword ptr [ESP + 0x10]
native_0041e4b1:
    MOV dword ptr [ECX + EAX*0x8 + 0x4],EBX
native_0041e4b5:
    MOV dword ptr [ECX + EAX*0x8 + 0x8],EBP
native_0041e4b9:
    MOV dword ptr [ECX + EAX*0x8 + 0xc],ESI
native_0041e4bd:
    MOV dword ptr [ECX + EAX*0x8 + 0x10],EDX
native_0041e4c1:
    MOV EDX,dword ptr [ESP + 0x14]
native_0041e4c5:
    MOV dword ptr [ECX + EAX*0x8 + 0x14],EDX
native_0041e4c9:
    MOV EDX,dword ptr [ESP + 0x18]
native_0041e4cd:
    MOV dword ptr [ECX + EAX*0x8 + 0x18],EDX
native_0041e4d1:
    MOV EDX,dword ptr [ESP + 0x1c]
native_0041e4d5:
    MOV dword ptr [ECX + EAX*0x8 + 0x1c],EDX
native_0041e4d9:
    MOV EDX,dword ptr [ESP + 0x20]
native_0041e4dd:
    MOV dword ptr [ECX + EAX*0x8 + 0x20],EDX
native_0041e4e1:
    MOV EDX,dword ptr [ESP + 0x24]
native_0041e4e5:
    MOV dword ptr [ECX + EAX*0x8 + 0x24],EDX
native_0041e4e9:
    MOV EDX,dword ptr [ESP + 0x28]
native_0041e4ed:
    MOV dword ptr [ECX + EAX*0x8 + 0x28],EDX
native_0041e4f1:
    MOV EDX,dword ptr [ESP + 0x2c]
native_0041e4f5:
    MOV dword ptr [ECX + EAX*0x8 + 0x2c],EDX
native_0041e4f9:
    ADD ESP,0x30
native_0041e4fc:
    POP EBX
native_0041e4fd:
    POP EBP
native_0041e4fe:
    POP ESI
native_0041e4ff:
    POP EDI
native_0041e500:
    RET 0x4
native_0041e503:
    MOV EAX,EDI
native_0041e505:
    ADD EAX,0x38
native_0041e508:
    JMP native_0041e314
