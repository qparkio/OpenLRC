// Native 004ad224; complete source transcription from output/garage_preparation_physical_configuration.
native_004ad224:
    PUSH EDI
native_004ad225:
    PUSH ESI
native_004ad226:
    PUSH EBP
native_004ad227:
    PUSH EBX
native_004ad228:
    MOV EBX,ECX
native_004ad22a:
    MOV EAX,dword ptr [ESP + 0x14]
native_004ad22e:
    XOR EDX,EDX
native_004ad230:
    MOV EBP,dword ptr [EBX + 0x88]
native_004ad236:
    MOV dword ptr [EBX + 0x118],EDX
native_004ad23c:
    ADD EBP,EBP
native_004ad23e:
    ADD EBP,EBP
native_004ad240:
    MOV dword ptr [EBX + 0x11c],EDX
native_004ad246:
    ADD EBP,EBP
native_004ad248:
    MOV ECX,dword ptr [EBX + 0x7c]
native_004ad24b:
    MOV dword ptr [EBX + 0x120],EDX
native_004ad251:
    MOV EDI,dword ptr [EAX + 0x1c4]
native_004ad257:
    MOV EDX,dword ptr [EBX + 0x84]
native_004ad25d:
    ADD EDX,EDX
native_004ad25f:
    ADD EDX,EDX
native_004ad261:
    ADD EDX,EDX
native_004ad263:
    FLD dword ptr [EDI + EBP*0x8 + 0x20]
native_004ad267:
    MOV EAX,dword ptr [EBX + 0x80]
native_004ad26d:
    ADD EAX,EAX
native_004ad26f:
    FSUB dword ptr [EDI + EDX*0x8 + 0x20]
native_004ad273:
    FMUL st(0), ST(0)
native_004ad275:
    ADD EAX,EAX
native_004ad277:
    FLD dword ptr [EDI + EBP*0x8 + 0x24]
native_004ad27b:
    ADD EAX,EAX
native_004ad27d:
    ADD ECX,ECX
native_004ad27f:
    FSUB dword ptr [EDI + EDX*0x8 + 0x24]
native_004ad283:
    FMUL st(0), ST(0)
native_004ad285:
    FADDP ST(1), ST(0)
native_004ad287:
    FLD dword ptr [EDI + EBP*0x8 + 0x28]
native_004ad28b:
    ADD ECX,ECX
native_004ad28d:
    ADD ECX,ECX
native_004ad28f:
    FSUB dword ptr [EDI + EDX*0x8 + 0x28]
native_004ad293:
    FMUL st(0), ST(0)
native_004ad295:
    FADDP ST(1), ST(0)
native_004ad297:
    FSQRT
native_004ad299:
    MOV ESI,dword ptr [EBX + 0x8c]
native_004ad29f:
    ADD ESI,ESI
native_004ad2a1:
    FSTP dword ptr [EBX + 0xb8]
native_004ad2a7:
    ADD ESI,ESI
native_004ad2a9:
    ADD ESI,ESI
native_004ad2ab:
    FLD dword ptr [EDI + EAX*0x8 + 0x20]
native_004ad2af:
    FSUB dword ptr [EDI + ECX*0x8 + 0x20]
native_004ad2b3:
    FLD dword ptr [EDI + EAX*0x8 + 0x24]
native_004ad2b7:
    FLD ST(1)
native_004ad2b9:
    FMUL st(0), ST(0)
native_004ad2bb:
    FXCH ST(1)
native_004ad2bd:
    FSUB dword ptr [EDI + ECX*0x8 + 0x24]
native_004ad2c1:
    FLD ST(0)
native_004ad2c3:
    FMUL st(0), ST(0)
native_004ad2c5:
    FLD dword ptr [EDI + EAX*0x8 + 0x28]
native_004ad2c9:
    FXCH ST(1)
native_004ad2cb:
    FADDP ST(3), ST(0)
native_004ad2cd:
    FSUB dword ptr [EDI + ECX*0x8 + 0x28]
native_004ad2d1:
    FLD ST(0)
native_004ad2d3:
    FMUL st(0), ST(0)
native_004ad2d5:
    FADDP ST(3), ST(0)
native_004ad2d7:
    FLD ST(2)
native_004ad2d9:
    FSQRT
native_004ad2db:
    FSTP dword ptr [EBX + 0xb4]
native_004ad2e1:
    FLD dword ptr [EDI + ESI*0x8 + 0x20]
native_004ad2e5:
    FSUB dword ptr [EDI + ECX*0x8 + 0x20]
native_004ad2e9:
    FMULP ST(4), ST(0)
native_004ad2eb:
    FLD dword ptr [EDI + ESI*0x8 + 0x24]
native_004ad2ef:
    FSUB dword ptr [EDI + ECX*0x8 + 0x24]
native_004ad2f3:
    FLD dword ptr [EDI + ESI*0x8 + 0x28]
native_004ad2f7:
    FXCH ST(3)
native_004ad2f9:
    FMULP ST(1), ST(0)
native_004ad2fb:
    FADDP ST(4), ST(0)
native_004ad2fd:
    FXCH ST(1)
native_004ad2ff:
    FSUB dword ptr [EDI + ECX*0x8 + 0x28]
native_004ad303:
    FMULP ST(1), ST(0)
native_004ad305:
    FADDP ST(2), ST(0)
native_004ad307:
    FDIV ST(1), ST(0)
native_004ad309:
    FCHS
native_004ad30b:
    FXCH ST(1)
native_004ad30d:
    FST dword ptr [EBX + 0xa4]
native_004ad313:
    FMUL st(0), ST(0)
native_004ad315:
    FMULP ST(1), ST(0)
native_004ad317:
    FLD dword ptr [wheelConstant008fb268]
native_004ad31d:
    FLD dword ptr [EDI + ECX*0x8 + 0x38]
native_004ad321:
    FADD dword ptr [EDI + EAX*0x8 + 0x38]
native_004ad325:
    FDIVR st(0), ST(1)
native_004ad327:
    FST dword ptr [EBX + 0xac]
native_004ad32d:
    FLD dword ptr [EDI + EDX*0x8 + 0x38]
native_004ad331:
    FADD dword ptr [EDI + EBP*0x8 + 0x38]
native_004ad335:
    FDIVP ST(2), ST(0)
native_004ad337:
    FXCH ST(1)
native_004ad339:
    FST dword ptr [EBX + 0xb0]
native_004ad33f:
    FLD dword ptr [EDI + ESI*0x8 + 0x20]
native_004ad343:
    FSUB dword ptr [EDI + ECX*0x8 + 0x20]
native_004ad347:
    FMUL st(0), ST(0)
native_004ad349:
    FLD dword ptr [EDI + ESI*0x8 + 0x24]
native_004ad34d:
    FSUB dword ptr [EDI + ECX*0x8 + 0x24]
native_004ad351:
    FLD dword ptr [EDI + ESI*0x8 + 0x28]
native_004ad355:
    FXCH ST(1)
native_004ad357:
    FMUL st(0), ST(0)
native_004ad359:
    FADDP ST(2), ST(0)
native_004ad35b:
    FSUB dword ptr [EDI + ECX*0x8 + 0x28]
native_004ad35f:
    FMUL st(0), ST(0)
native_004ad361:
    FADDP ST(1), ST(0)
native_004ad363:
    FADDP ST(3), ST(0)
native_004ad365:
    FXCH ST(2)
native_004ad367:
    FSQRT
native_004ad369:
    FSTP dword ptr [EBX + 0xa8]
native_004ad36f:
    FLD dword ptr [EBX + 0xc0]
native_004ad375:
    FCOMP dword ptr [wheelConstant008fb264]
native_004ad37b:
    FNSTSW AX
native_004ad37d:
    SAHF
native_004ad37e:
    JNZ native_004ad38a
native_004ad380:
    FADD ST(1), ST(0)
native_004ad382:
    FDIV st(0), ST(1)
native_004ad384:
    FST dword ptr [EBX + 0xc0]
native_004ad38a:
    FSTP ST(0)
native_004ad38c:
    FSTP ST(0)
native_004ad38e:
    XOR EAX,EAX
native_004ad390:
    MOV ECX,dword ptr [EBX + 0x124]
native_004ad396:
    TEST ECX,ECX
native_004ad398:
    MOV dword ptr [EBX],EAX
native_004ad39a:
    MOV dword ptr [EBX + 0xec],0xc1200000
native_004ad3a4:
    JZ native_004ad3ab
native_004ad3a6:
    CALL ReleasePhysicalWheelEffect
native_004ad3ab:
    CALL CreatePhysicalWheelEffect
native_004ad3b0:
    MOV dword ptr [EBX + 0x124],EAX
native_004ad3b6:
    POP EBX
native_004ad3b7:
    POP EBP
native_004ad3b8:
    POP ESI
native_004ad3b9:
    POP EDI
native_004ad3ba:
    RET 0x4
