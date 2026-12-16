//007abd68 dispatcher;007af2e4 SIMD;007af784 baseline,exact x87 operands.
inverseFloat_007abd68:
    PUSH EAX
    PUSH ECX
    PUSH EDX
    CALL nativeClassificationAddress
    TEST dword ptr [EAX],0xfffffe00
    POP EDX
    POP ECX
    POP EAX
inverseFloat_007abd72:
    JNZ inverseFloat_007af2e4
inverseFloat_007abd78:
    PUSH EAX
    PUSH ECX
    PUSH EDX
    CALL nativeClassificationAddress
    TEST dword ptr [EAX],0xffffffff
    POP EDX
    POP ECX
    POP EAX
inverseFloat_007abd82:
    JNZ inverseFloat_007af784
inverseFloat_007abd88:
    CALL nativeMathCpuInitialize
inverseFloat_007abd8d:
    JMP inverseFloat_007abd68
inverseFloat_007af2e4:
    MOVSS XMM0,dword ptr [ESP + 0x4]
inverseFloat_007af2ea:
    MOV EAX,dword ptr [ESP + 0x4]
inverseFloat_007af2ee:
    MOV ECX,0x3f800000
inverseFloat_007af2f3:
    MOVD XMM3,ECX
inverseFloat_007af2f7:
    XORPS XMM7,XMM7
inverseFloat_007af2fa:
    MOV ECX,0xfffe0000
inverseFloat_007af2ff:
    MOVD XMM2,ECX
inverseFloat_007af303:
    MOV EDX,0x7fffffff
inverseFloat_007af308:
    AND EDX,EAX
inverseFloat_007af30a:
    SUB EDX,0x3d800000
inverseFloat_007af310:
    CMP EDX,0x1ddb3d7
inverseFloat_007af316:
    JNC inverseFloat_007af3e7
inverseFloat_007af31c:
    MOVSS XMM1,XMM0
inverseFloat_007af320:
    MULSS XMM0,XMM0
inverseFloat_007af324:
    MOV ECX,0x1
inverseFloat_007af329:
    PINSRW XMM7,ECX,0x1
inverseFloat_007af32e:
    SUBSS XMM3,XMM0
inverseFloat_007af332:
    SQRTSS XMM3,XMM3
inverseFloat_007af336:
    SHR EDX,0x10
inverseFloat_007af339:
    AND EDX,0x1fe
inverseFloat_007af33f:
    MOVSS XMM5,dword ptr [EDX*0x2 + inverseFloatMathTable + 0x800]
inverseFloat_007af348:
    MOVUPS XMM4,xmmword ptr [EDX*0x4 + inverseFloatMathTable + 0x0]
inverseFloat_007af350:
    ANDPS XMM2,XMM1
inverseFloat_007af353:
    ORPS XMM2,XMM7
inverseFloat_007af356:
    PSHUFD XMM6,XMM1,0x0
inverseFloat_007af35b:
    PSHUFD XMM7,XMM1,0x0
inverseFloat_007af360:
    ADDSS XMM1,XMM2
inverseFloat_007af364:
    MULSS XMM6,XMM5
inverseFloat_007af368:
    SUBSS XMM7,XMM2
inverseFloat_007af36c:
    MOV ECX,0x3e2aaaab
inverseFloat_007af371:
    MOVD XMM0,ECX
inverseFloat_007af375:
    MULSS XMM7,XMM1
inverseFloat_007af379:
    MOVSS XMM5,XMM6
inverseFloat_007af37d:
    MULSS XMM2,XMM3
inverseFloat_007af381:
    MOVUPS XMM1,xmmword ptr [inverseFloatMathTable + 0xc10]
inverseFloat_007af388:
    ADDSS XMM5,XMM2
inverseFloat_007af38c:
    DIVSS XMM7,XMM5
inverseFloat_007af390:
    SUBSS XMM2,XMM6
inverseFloat_007af394:
    AND EAX,0x80000000
inverseFloat_007af399:
    MOVD XMM3,EAX
inverseFloat_007af39d:
    MULSS XMM0,XMM2
inverseFloat_007af3a1:
    MULSS XMM2,XMM2
inverseFloat_007af3a5:
    SUB ESP,0x10
inverseFloat_007af3a8:
    PSHUFD XMM3,XMM3,0x0
inverseFloat_007af3ad:
    MULSS XMM0,XMM2
inverseFloat_007af3b1:
    XORPS XMM4,XMM3
inverseFloat_007af3b4:
    SUBPS XMM1,XMM4
inverseFloat_007af3b7:
    PSHUFD XMM5,XMM1,0x55
inverseFloat_007af3bc:
    ADDSS XMM0,XMM1
inverseFloat_007af3c0:
    PSHUFD XMM6,XMM1,0x55
inverseFloat_007af3c5:
    SUBSS XMM5,XMM7
inverseFloat_007af3c9:
    SUBSS XMM6,XMM5
inverseFloat_007af3cd:
    SUBSS XMM7,XMM6
inverseFloat_007af3d1:
    SUBSS XMM0,XMM7
inverseFloat_007af3d5:
    ADDSS XMM0,XMM5
inverseFloat_007af3d9:
    MOVSS dword ptr [ESP + 0x4],XMM0
inverseFloat_007af3df:
    FLD dword ptr [ESP + 0x4]
inverseFloat_007af3e3:
    ADD ESP,0x10
inverseFloat_007af3e6:
    RET
inverseFloat_007af3e7:
    SUB EDX,0x1ddb3d7
inverseFloat_007af3ed:
    CMP EDX,0x204c29
inverseFloat_007af3f3:
    JNC inverseFloat_007af4f5
inverseFloat_007af3f9:
    PSHUFD XMM7,XMM0,0x0
inverseFloat_007af3fe:
    MOVSS XMM1,XMM0
inverseFloat_007af402:
    PSRLQ XMM7,0xc
inverseFloat_007af407:
    PSLLQ XMM7,0xc
inverseFloat_007af40c:
    AND EAX,0x80000000
inverseFloat_007af411:
    SUBSS XMM1,XMM7
inverseFloat_007af415:
    PSHUFD XMM6,XMM7,0x0
inverseFloat_007af41a:
    MULSS XMM7,XMM7
inverseFloat_007af41e:
    ADDSS XMM0,XMM6
inverseFloat_007af422:
    SUBSS XMM3,XMM7
inverseFloat_007af426:
    MULSS XMM0,XMM1
inverseFloat_007af42a:
    PSHUFD XMM4,XMM3,0x0
inverseFloat_007af42f:
    SUBSS XMM3,XMM0
inverseFloat_007af433:
    SQRTSS XMM3,XMM3
inverseFloat_007af437:
    MOV ECX,0x10000
inverseFloat_007af43c:
    OR ECX,EAX
inverseFloat_007af43e:
    MOVD XMM5,ECX
inverseFloat_007af442:
    SHR EAX,0x1f
inverseFloat_007af445:
    NEG EAX
inverseFloat_007af447:
    ANDPS XMM2,XMM3
inverseFloat_007af44a:
    PEXTRW EDX,XMM3,0x1
inverseFloat_007af44f:
    ORPS XMM2,XMM5
inverseFloat_007af452:
    AND EAX,0x8
inverseFloat_007af455:
    SHR EAX,0x3
inverseFloat_007af458:
    NEG EAX
inverseFloat_007af45a:
    MOVD XMM7,EAX
inverseFloat_007af45e:
    PSHUFD XMM7,XMM7,0x0
inverseFloat_007af463:
    SUB EDX,0x3d80
inverseFloat_007af469:
    AND EDX,0xfffe
inverseFloat_007af46f:
    MULSS XMM3,dword ptr [EDX*0x2 + inverseFloatMathTable + 0x800]
inverseFloat_007af478:
    MULSS XMM6,XMM2
inverseFloat_007af47c:
    MULSS XMM1,XMM2
inverseFloat_007af480:
    MULSS XMM2,XMM2
inverseFloat_007af484:
    SUBSS XMM6,XMM3
inverseFloat_007af488:
    ANDPS XMM7,xmmword ptr [inverseFloatMathTable + 0xc20]
inverseFloat_007af48f:
    SUB ESP,0x10
inverseFloat_007af492:
    ADDSS XMM6,XMM1
inverseFloat_007af496:
    SUBSS XMM4,XMM2
inverseFloat_007af49a:
    ADDSS XMM3,XMM3
inverseFloat_007af49e:
    SUBSS XMM4,XMM0
inverseFloat_007af4a2:
    ADDSS XMM3,XMM6
inverseFloat_007af4a6:
    MOV ECX,0xbe2aaaab
inverseFloat_007af4ab:
    MOVD XMM5,ECX
inverseFloat_007af4af:
    DIVSS XMM4,XMM3
inverseFloat_007af4b3:
    MOVUPS XMM2,xmmword ptr [EDX*0x4 + inverseFloatMathTable + 0x0]
inverseFloat_007af4bb:
    MULSS XMM5,XMM6
inverseFloat_007af4bf:
    MULSS XMM6,XMM6
inverseFloat_007af4c3:
    MULSS XMM5,XMM6
inverseFloat_007af4c7:
    ADDPS XMM7,XMM2
inverseFloat_007af4ca:
    ADDSS XMM5,XMM7
inverseFloat_007af4ce:
    AND EAX,0x80000000
inverseFloat_007af4d3:
    MOVD XMM0,EAX
inverseFloat_007af4d7:
    PSHUFD XMM3,XMM7,0x55
inverseFloat_007af4dc:
    ADDSS XMM5,XMM4
inverseFloat_007af4e0:
    ADDSS XMM5,XMM3
inverseFloat_007af4e4:
    XORPS XMM0,XMM5
inverseFloat_007af4e7:
    MOVSS dword ptr [ESP + 0x4],XMM0
inverseFloat_007af4ed:
    FLD dword ptr [ESP + 0x4]
inverseFloat_007af4f1:
    ADD ESP,0x10
inverseFloat_007af4f4:
    RET
inverseFloat_007af4f5:
    ADD EDX,0x7ddb3d7
inverseFloat_007af4fb:
    CMP EDX,0x6000000
inverseFloat_007af501:
    JNC inverseFloat_007af57d
inverseFloat_007af507:
    MOV ECX,0xbe2aaaab
inverseFloat_007af50c:
    MOVD XMM1,ECX
inverseFloat_007af510:
    PSHUFD XMM5,XMM0,0x0
inverseFloat_007af515:
    MULSS XMM0,XMM0
inverseFloat_007af519:
    MOV EDX,0xbd99999a
inverseFloat_007af51e:
    MOVD XMM2,EDX
inverseFloat_007af522:
    MULSS XMM1,XMM5
inverseFloat_007af526:
    PSHUFD XMM4,XMM5,0x0
inverseFloat_007af52b:
    MULSS XMM2,XMM5
inverseFloat_007af52f:
    MOVSS XMM6,dword ptr [inverseFloatMathTable + 0xc10]
inverseFloat_007af537:
    MOVSS XMM7,dword ptr [inverseFloatMathTable + 0xc14]
inverseFloat_007af53f:
    PSHUFD XMM3,XMM0,0x0
inverseFloat_007af544:
    MULSS XMM0,XMM0
inverseFloat_007af548:
    MULSS XMM1,XMM3
inverseFloat_007af54c:
    SUBSS XMM4,XMM7
inverseFloat_007af550:
    SUB ESP,0x10
inverseFloat_007af553:
    MULSS XMM0,XMM2
inverseFloat_007af557:
    ADDSS XMM7,XMM4
inverseFloat_007af55b:
    ADDSS XMM1,XMM6
inverseFloat_007af55f:
    SUBSS XMM5,XMM7
inverseFloat_007af563:
    ADDSS XMM0,XMM1
inverseFloat_007af567:
    SUBSS XMM0,XMM5
inverseFloat_007af56b:
    SUBSS XMM0,XMM4
inverseFloat_007af56f:
    MOVSS dword ptr [ESP + 0x4],XMM0
inverseFloat_007af575:
    FLD dword ptr [ESP + 0x4]
inverseFloat_007af579:
    ADD ESP,0x10
inverseFloat_007af57c:
    RET
inverseFloat_007af57d:
    SUB EDX,0x7fe0000
inverseFloat_007af583:
    CMP EDX,0x20000
inverseFloat_007af589:
    JNC inverseFloat_007af67c
inverseFloat_007af58f:
    MOV ECX,0x7fffffff
inverseFloat_007af594:
    MOVD XMM7,ECX
inverseFloat_007af598:
    ANDPS XMM7,XMM0
inverseFloat_007af59b:
    MOV EDX,0x3f000000
inverseFloat_007af5a0:
    MOVD XMM4,EDX
inverseFloat_007af5a4:
    MOV ECX,0xbd99999a
inverseFloat_007af5a9:
    MOVD XMM1,ECX
inverseFloat_007af5ad:
    MULSS XMM7,XMM4
inverseFloat_007af5b1:
    MOV EDX,0xbe2aaaab
inverseFloat_007af5b6:
    MOVD XMM2,EDX
inverseFloat_007af5ba:
    SUBSS XMM4,XMM7
inverseFloat_007af5be:
    MOV EDX,0xbd36db6e
inverseFloat_007af5c3:
    MOVD XMM3,EDX
inverseFloat_007af5c7:
    PSHUFD XMM7,XMM4,0x0
inverseFloat_007af5cc:
    SQRTSS XMM4,XMM4
inverseFloat_007af5d0:
    MULSS XMM1,XMM7
inverseFloat_007af5d4:
    PSHUFD XMM5,XMM7,0x0
inverseFloat_007af5d9:
    AND EAX,0x80000000
inverseFloat_007af5de:
    SHR EAX,0x1f
inverseFloat_007af5e1:
    NEG EAX
inverseFloat_007af5e3:
    MOVD XMM0,EAX
inverseFloat_007af5e7:
    MULSS XMM7,XMM7
inverseFloat_007af5eb:
    ADDSS XMM2,XMM1
inverseFloat_007af5ef:
    MOV ECX,0xfffff000
inverseFloat_007af5f4:
    MOVD XMM1,ECX
inverseFloat_007af5f8:
    MULSS XMM3,XMM7
inverseFloat_007af5fc:
    PSHUFD XMM0,XMM0,0x0
inverseFloat_007af601:
    ADDSS XMM2,XMM3
inverseFloat_007af605:
    ANDPS XMM0,xmmword ptr [inverseFloatMathTable + 0xc00]
inverseFloat_007af60c:
    MULSS XMM2,XMM5
inverseFloat_007af610:
    ANDPS XMM1,XMM4
inverseFloat_007af613:
    PSHUFD XMM3,XMM4,0x0
inverseFloat_007af618:
    SUBSS XMM4,XMM1
inverseFloat_007af61c:
    ADDSS XMM3,XMM3
inverseFloat_007af620:
    MULSS XMM1,XMM1
inverseFloat_007af624:
    SUBSS XMM3,XMM4
inverseFloat_007af628:
    SUBSS XMM5,XMM1
inverseFloat_007af62c:
    MULSS XMM4,XMM3
inverseFloat_007af630:
    PSHUFD XMM3,XMM3,0x55
inverseFloat_007af635:
    SUBSS XMM5,XMM4
inverseFloat_007af639:
    DIVSS XMM5,XMM3
inverseFloat_007af63d:
    SUB ESP,0x10
inverseFloat_007af640:
    ADDSS XMM3,XMM3
inverseFloat_007af644:
    MULSS XMM2,XMM3
inverseFloat_007af648:
    ADDSS XMM2,XMM0
inverseFloat_007af64c:
    AND EAX,0x80000000
inverseFloat_007af651:
    XOR EAX,0x80000000
inverseFloat_007af656:
    MOVD XMM6,EAX
inverseFloat_007af65a:
    PSHUFD XMM0,XMM0,0x55
inverseFloat_007af65f:
    SUBSS XMM2,XMM5
inverseFloat_007af663:
    SUBSS XMM2,XMM3
inverseFloat_007af667:
    ADDSS XMM0,XMM2
inverseFloat_007af66b:
    XORPS XMM0,XMM6
inverseFloat_007af66e:
    MOVSS dword ptr [ESP + 0x4],XMM0
inverseFloat_007af674:
    FLD dword ptr [ESP + 0x4]
inverseFloat_007af678:
    ADD ESP,0x10
inverseFloat_007af67b:
    RET
inverseFloat_007af67c:
    ADD EDX,0x3f7e0000
inverseFloat_007af682:
    CMP EDX,0x37800000
inverseFloat_007af688:
    JC inverseFloat_007af6f4
inverseFloat_007af68e:
    CMP EDX,0x3f800000
inverseFloat_007af694:
    JZ inverseFloat_007af74b
inverseFloat_007af69a:
    CMP EDX,0x7f800000
inverseFloat_007af6a0:
    JA inverseFloat_007af733
inverseFloat_007af6a6:
    MOV EDX,0x7f800000
inverseFloat_007af6ab:
    MOVD XMM1,EDX
inverseFloat_007af6af:
    XORPS XMM0,XMM0
inverseFloat_007af6b2:
    MULSS XMM0,XMM1
inverseFloat_007af6b6:
    MOV EDX,0x3e
inverseFloat_007af6bb:
    SUB ESP,0x14
inverseFloat_007af6be:
    MOVSS dword ptr [ESP + 0x10],XMM0
inverseFloat_007af6c4:
    MOV dword ptr [ESP + 0xc],EDX
inverseFloat_007af6c8:
    MOV EDX,ESP
inverseFloat_007af6ca:
    ADD EDX,0x10
inverseFloat_007af6cd:
    MOV dword ptr [ESP + 0x8],EDX
inverseFloat_007af6d1:
    ADD EDX,0x8
inverseFloat_007af6d4:
    MOV dword ptr [ESP + 0x4],EDX
inverseFloat_007af6d8:
    MOV dword ptr [ESP],EDX
inverseFloat_007af6db:
    CALL nativeFloatMathError
inverseFloat_007af6e0:
    MOVSS XMM0,dword ptr [ESP + 0x10]
inverseFloat_007af6e6:
    MOVSS dword ptr [ESP + 0x10],XMM0
inverseFloat_007af6ec:
    FLD dword ptr [ESP + 0x10]
inverseFloat_007af6f0:
    ADD ESP,0x14
inverseFloat_007af6f3:
    RET
inverseFloat_007af6f4:
    PSHUFD XMM1,XMM0,0x0
inverseFloat_007af6f9:
    MOVSS XMM2,dword ptr [inverseFloatMathTable + 0xc14]
inverseFloat_007af701:
    PSHUFD XMM3,XMM0,0x0
inverseFloat_007af706:
    MOVSS XMM0,dword ptr [inverseFloatMathTable + 0xc10]
inverseFloat_007af70e:
    SUBSS XMM1,XMM2
inverseFloat_007af712:
    ADDSS XMM2,XMM1
inverseFloat_007af716:
    SUBSS XMM2,XMM3
inverseFloat_007af71a:
    ADDSS XMM0,XMM2
inverseFloat_007af71e:
    SUBSS XMM0,XMM1
inverseFloat_007af722:
    SUB ESP,0x10
inverseFloat_007af725:
    MOVSS dword ptr [ESP + 0x4],XMM0
inverseFloat_007af72b:
    FLD dword ptr [ESP + 0x4]
inverseFloat_007af72f:
    ADD ESP,0x10
inverseFloat_007af732:
    RET
inverseFloat_007af733:
    XORPS XMM7,XMM7
inverseFloat_007af736:
    SUB ESP,0x10
inverseFloat_007af739:
    ADDSS XMM0,XMM7
inverseFloat_007af73d:
    MOVSS dword ptr [ESP + 0x4],XMM0
inverseFloat_007af743:
    FLD dword ptr [ESP + 0x4]
inverseFloat_007af747:
    ADD ESP,0x10
inverseFloat_007af74a:
    RET
inverseFloat_007af74b:
    AND EAX,0x80000000
inverseFloat_007af750:
    SHR EAX,0x1f
inverseFloat_007af753:
    NEG EAX
inverseFloat_007af755:
    MOVD XMM0,EAX
inverseFloat_007af759:
    MOVSS XMM2,dword ptr [inverseFloatMathTable + 0xc00]
inverseFloat_007af761:
    MOVSS XMM1,dword ptr [inverseFloatMathTable + 0xc04]
inverseFloat_007af769:
    ANDPS XMM2,XMM0
inverseFloat_007af76c:
    ANDPS XMM0,XMM1
inverseFloat_007af76f:
    ADDSS XMM0,XMM2
inverseFloat_007af773:
    SUB ESP,0x10
inverseFloat_007af776:
    MOVSS dword ptr [ESP + 0x4],XMM0
inverseFloat_007af77c:
    FLD dword ptr [ESP + 0x4]
inverseFloat_007af780:
    ADD ESP,0x10
inverseFloat_007af783:
    RET
inverseFloat_007af784:
    PUSH EBP
inverseFloat_007af785:
    MOV EBP,ESP
inverseFloat_007af787:
    AND ESP,0xfffffff8
inverseFloat_007af78a:
    SUB ESP,0x8
inverseFloat_007af78d:
    MOV EDX,dword ptr [EBP + 0x8]
inverseFloat_007af790:
    MOV EAX,EDX
inverseFloat_007af792:
    AND EAX,0x7fffffff
inverseFloat_007af797:
    CMP EAX,0x3f800000
inverseFloat_007af79c:
    JNC inverseFloat_007af91d
inverseFloat_007af7a2:
    CMP EAX,0x3f000000
inverseFloat_007af7a7:
    JNC inverseFloat_007af830
inverseFloat_007af7ad:
    CMP EAX,0x32000000
inverseFloat_007af7b2:
    JC inverseFloat_007af823
inverseFloat_007af7b4:
    FLD dword ptr [EBP + 0x8]
inverseFloat_007af7b7:
    FLD dword ptr [EBP + 0x8]
inverseFloat_007af7ba:
    FMUL st(0), ST(0)
inverseFloat_007af7bc:
    FLD ST(0)
inverseFloat_007af7be:
    FLD qword ptr [inverseFloatMathTable + 0xc98]
inverseFloat_007af7c4:
    FXCH ST(1)
inverseFloat_007af7c6:
    FMUL st(0), ST(0)
inverseFloat_007af7c8:
    FXCH ST(1)
inverseFloat_007af7ca:
    FSUB st(0), ST(3)
inverseFloat_007af7cc:
    FLD qword ptr [inverseFloatMathTable + 0xc70]
inverseFloat_007af7d2:
    FMUL st(0), ST(2)
inverseFloat_007af7d4:
    FADD qword ptr [inverseFloatMathTable + 0xc68]
inverseFloat_007af7da:
    FMUL st(0), ST(2)
inverseFloat_007af7dc:
    FLD qword ptr [inverseFloatMathTable + 0xc90]
inverseFloat_007af7e2:
    FMUL st(0), ST(3)
inverseFloat_007af7e4:
    FXCH ST(1)
inverseFloat_007af7e6:
    FADD qword ptr [inverseFloatMathTable + 0xc60]
inverseFloat_007af7ec:
    FMUL st(0), ST(3)
inverseFloat_007af7ee:
    FXCH ST(1)
inverseFloat_007af7f0:
    FADD qword ptr [inverseFloatMathTable + 0xc88]
inverseFloat_007af7f6:
    FMUL st(0), ST(3)
inverseFloat_007af7f8:
    FXCH ST(1)
inverseFloat_007af7fa:
    FADD qword ptr [inverseFloatMathTable + 0xc58]
inverseFloat_007af800:
    FMUL st(0), ST(3)
inverseFloat_007af802:
    FXCH ST(1)
inverseFloat_007af804:
    FADD qword ptr [inverseFloatMathTable + 0xc80]
inverseFloat_007af80a:
    FMULP ST(3), ST(0)
inverseFloat_007af80c:
    FXCH ST(2)
inverseFloat_007af80e:
    FADD qword ptr [inverseFloatMathTable + 0xc78]
inverseFloat_007af814:
    FMULP ST(3), ST(0)
inverseFloat_007af816:
    FXCH ST(2)
inverseFloat_007af818:
    FADDP ST(1), ST(0)
inverseFloat_007af81a:
    FMULP ST(2), ST(0)
inverseFloat_007af81c:
    FSUBRP ST(1), ST(0)
inverseFloat_007af81e:
    JMP inverseFloat_007af919
inverseFloat_007af823:
    FLD qword ptr [inverseFloatMathTable + 0xc98]
inverseFloat_007af829:
    FSUB dword ptr [EBP + 0x8]
inverseFloat_007af82c:
    MOV ESP,EBP
inverseFloat_007af82e:
    POP EBP
inverseFloat_007af82f:
    RET
inverseFloat_007af830:
    FLD dword ptr [EBP + 0x8]
inverseFloat_007af833:
    FLD qword ptr [inverseFloatMathTable + 0xc58]
inverseFloat_007af839:
    FLD qword ptr [inverseFloatMathTable + 0xc78]
inverseFloat_007af83f:
    FLD qword ptr [inverseFloatMathTable + 0xc88]
inverseFloat_007af845:
    TEST EDX,0x80000000
inverseFloat_007af84b:
    JZ inverseFloat_007af8b9
inverseFloat_007af84d:
    FXCH ST(3)
inverseFloat_007af84f:
    FADD qword ptr [inverseFloatMathTable + 0xc40]
inverseFloat_007af855:
    FMUL qword ptr [inverseFloatMathTable + 0xc48]
inverseFloat_007af85b:
    FLD ST(0)
inverseFloat_007af85d:
    FMUL st(0), ST(0)
inverseFloat_007af85f:
    FLD ST(1)
inverseFloat_007af861:
    FSQRT
inverseFloat_007af863:
    FMUL qword ptr [inverseFloatMathTable + 0xc50]
inverseFloat_007af869:
    FLD qword ptr [inverseFloatMathTable + 0xca0]
inverseFloat_007af86f:
    FSUB st(0), ST(1)
inverseFloat_007af871:
    FLD qword ptr [inverseFloatMathTable + 0xc70]
inverseFloat_007af877:
    FMUL st(0), ST(3)
inverseFloat_007af879:
    FADD qword ptr [inverseFloatMathTable + 0xc68]
inverseFloat_007af87f:
    FMUL st(0), ST(3)
inverseFloat_007af881:
    FADD qword ptr [inverseFloatMathTable + 0xc60]
inverseFloat_007af887:
    FMUL st(0), ST(3)
inverseFloat_007af889:
    FADDP ST(6), ST(0)
inverseFloat_007af88b:
    FLD qword ptr [inverseFloatMathTable + 0xc90]
inverseFloat_007af891:
    FMUL st(0), ST(3)
inverseFloat_007af893:
    FXCH ST(3)
inverseFloat_007af895:
    FMUL ST(6), ST(0)
inverseFloat_007af897:
    FXCH ST(7)
inverseFloat_007af899:
    FADDP ST(3), ST(0)
inverseFloat_007af89b:
    FXCH ST(2)
inverseFloat_007af89d:
    FMUL st(0), ST(6)
inverseFloat_007af89f:
    FADD qword ptr [inverseFloatMathTable + 0xc80]
inverseFloat_007af8a5:
    FMULP ST(6), ST(0)
inverseFloat_007af8a7:
    FXCH ST(3)
inverseFloat_007af8a9:
    FADDP ST(5), ST(0)
inverseFloat_007af8ab:
    FXCH ST(1)
inverseFloat_007af8ad:
    FMULP ST(4), ST(0)
inverseFloat_007af8af:
    FXCH ST(3)
inverseFloat_007af8b1:
    FADDP ST(2), ST(0)
inverseFloat_007af8b3:
    FMULP ST(1), ST(0)
inverseFloat_007af8b5:
    FSUBP ST(1), ST(0)
inverseFloat_007af8b7:
    JMP inverseFloat_007af919
inverseFloat_007af8b9:
    FXCH ST(3)
inverseFloat_007af8bb:
    FSUBR qword ptr [inverseFloatMathTable + 0xc40]
inverseFloat_007af8c1:
    FMUL qword ptr [inverseFloatMathTable + 0xc48]
inverseFloat_007af8c7:
    FLD ST(0)
inverseFloat_007af8c9:
    FMUL st(0), ST(0)
inverseFloat_007af8cb:
    FLD ST(1)
inverseFloat_007af8cd:
    FSQRT
inverseFloat_007af8cf:
    FMUL qword ptr [inverseFloatMathTable + 0xc50]
inverseFloat_007af8d5:
    FLD qword ptr [inverseFloatMathTable + 0xc70]
inverseFloat_007af8db:
    FMUL st(0), ST(2)
inverseFloat_007af8dd:
    FADD qword ptr [inverseFloatMathTable + 0xc68]
inverseFloat_007af8e3:
    FMUL st(0), ST(2)
inverseFloat_007af8e5:
    FADD qword ptr [inverseFloatMathTable + 0xc60]
inverseFloat_007af8eb:
    FMUL st(0), ST(2)
inverseFloat_007af8ed:
    FADDP ST(5), ST(0)
inverseFloat_007af8ef:
    FLD qword ptr [inverseFloatMathTable + 0xc90]
inverseFloat_007af8f5:
    FMUL st(0), ST(2)
inverseFloat_007af8f7:
    FXCH ST(2)
inverseFloat_007af8f9:
    FMUL ST(5), ST(0)
inverseFloat_007af8fb:
    FXCH ST(6)
inverseFloat_007af8fd:
    FADDP ST(2), ST(0)
inverseFloat_007af8ff:
    FXCH ST(1)
inverseFloat_007af901:
    FMUL st(0), ST(5)
inverseFloat_007af903:
    FADD qword ptr [inverseFloatMathTable + 0xc80]
inverseFloat_007af909:
    FMULP ST(5), ST(0)
inverseFloat_007af90b:
    FXCH ST(2)
inverseFloat_007af90d:
    FADDP ST(4), ST(0)
inverseFloat_007af90f:
    FMULP ST(3), ST(0)
inverseFloat_007af911:
    FXCH ST(2)
inverseFloat_007af913:
    FADDP ST(1), ST(0)
inverseFloat_007af915:
    FMUL st(0), ST(1)
inverseFloat_007af917:
    FADDP ST(1), ST(0)
inverseFloat_007af919:
    MOV ESP,EBP
inverseFloat_007af91b:
    POP EBP
inverseFloat_007af91c:
    RET
inverseFloat_007af91d:
    CMP EAX,0x7f800000
inverseFloat_007af922:
    JA inverseFloat_007af94d
inverseFloat_007af924:
    CMP EAX,0x3f800000
inverseFloat_007af929:
    JNZ inverseFloat_007af954
inverseFloat_007af92b:
    TEST EDX,0x80000000
inverseFloat_007af931:
    JZ inverseFloat_007af943
inverseFloat_007af933:
    FLD qword ptr [inverseFloatMathTable + 0xca0]
inverseFloat_007af939:
    FADD qword ptr [inverseFloatMathTable + 0xcb0]
inverseFloat_007af93f:
    MOV ESP,EBP
inverseFloat_007af941:
    POP EBP
inverseFloat_007af942:
    RET
inverseFloat_007af943:
    FLD dword ptr [inverseFloatMathTable + 0xca8]
inverseFloat_007af949:
    MOV ESP,EBP
inverseFloat_007af94b:
    POP EBP
inverseFloat_007af94c:
    RET
inverseFloat_007af94d:
    FLD dword ptr [EBP + 0x8]
inverseFloat_007af950:
    MOV ESP,EBP
inverseFloat_007af952:
    POP EBP
inverseFloat_007af953:
    RET
inverseFloat_007af954:
    FLD dword ptr [inverseFloatMathTable + 0xca8]
inverseFloat_007af95a:
    FMUL dword ptr [inverseFloatMathTable + 0xcac]
inverseFloat_007af960:
    FSTP dword ptr [ESP]
inverseFloat_007af963:
    LEA ECX,[EBP + 0x8]
inverseFloat_007af966:
    LEA EDX,[EBP + 0x8]
inverseFloat_007af969:
    LEA EAX,[ESP]
inverseFloat_007af96c:
    PUSH 0x3b
inverseFloat_007af96e:
    PUSH EAX
inverseFloat_007af96f:
    PUSH EDX
inverseFloat_007af970:
    PUSH ECX
inverseFloat_007af971:
    CALL nativeFloatMathError
inverseFloat_007af976:
    ADD ESP,0x10
inverseFloat_007af979:
    FLD dword ptr [ESP]
inverseFloat_007af97c:
    MOV ESP,EBP
inverseFloat_007af97e:
    POP EBP
inverseFloat_007af97f:
    RET
