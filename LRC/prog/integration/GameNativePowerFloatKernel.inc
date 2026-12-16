//007abf20 dispatcher;007b4318 SIMD;007b4a84 x87 CRT powf.
powerFloat_007abf20:
    PUSH EAX
    PUSH ECX
    PUSH EDX
    CALL nativeClassificationAddress
    TEST dword ptr [EAX],0xfffffe00
    POP EDX
    POP ECX
    POP EAX
powerFloat_007abf2a:
    JNZ powerFloat_007b4318
powerFloat_007abf30:
    PUSH EAX
    PUSH ECX
    PUSH EDX
    CALL nativeClassificationAddress
    TEST dword ptr [EAX],0xffffffff
    POP EDX
    POP ECX
    POP EAX
powerFloat_007abf3a:
    JNZ powerFloat_007b4a84
powerFloat_007abf40:
    CALL nativeMathCpuInitialize
powerFloat_007abf45:
    JMP powerFloat_007abf20
powerFloat_007b4318:
    MOVSS XMM0,dword ptr [ESP + 0x4]
powerFloat_007b431e:
    MOVLPD XMM1,qword ptr [powerFloatMathTable + 0x598]
powerFloat_007b4326:
    MOVLPD XMM3,qword ptr [powerFloatMathTable + 0x590]
powerFloat_007b432e:
    MOVSS XMM5,dword ptr [ESP + 0x8]
powerFloat_007b4334:
    PEXTRW EAX,XMM0,0x1
powerFloat_007b4339:
    MOVAPS XMM4,XMM0
powerFloat_007b433c:
    PSLLQ XMM0,0x1d
powerFloat_007b4341:
    ANDPD XMM1,XMM0
powerFloat_007b4345:
    ORPD XMM1,XMM3
powerFloat_007b4349:
    MOVAPD XMM6,xmmword ptr [powerFloatMathTable + 0x570]
powerFloat_007b4351:
    MOVAPD XMM2,xmmword ptr [powerFloatMathTable + 0x580]
powerFloat_007b4359:
    CVTSS2SD XMM5,XMM5
powerFloat_007b435d:
    MOV EDX,EAX
powerFloat_007b435f:
    MOV ECX,0x7f7f
powerFloat_007b4364:
    SUB ECX,EDX
powerFloat_007b4366:
    SUB EDX,0x80
powerFloat_007b436c:
    OR ECX,EDX
powerFloat_007b436e:
    CMP ECX,0x8000
powerFloat_007b4374:
    JNC powerFloat_007b4504
powerFloat_007b437a:
    MOV EDX,0x3f3f
powerFloat_007b437f:
    MOV ECX,0x0
powerFloat_007b4384:
    MOVD XMM0,EDX
powerFloat_007b4388:
    AND EAX,0x7f
powerFloat_007b438b:
    ADD EAX,0x1
powerFloat_007b438e:
    AND EAX,0xfe
powerFloat_007b4393:
    MOVLPD XMM7,qword ptr [EAX*0x4 + powerFloatMathTable + 0x100]
powerFloat_007b439c:
    MULSD XMM5,qword ptr [powerFloatMathTable + 0x5b0]
powerFloat_007b43a4:
    MOVSD XMM3,XMM7
powerFloat_007b43a8:
    PSRLQ XMM7,0x1a
powerFloat_007b43ad:
    PSLLQ XMM7,0x1a
powerFloat_007b43b2:
    PSRLQ XMM4,0x10
powerFloat_007b43b7:
    PSUBD XMM4,XMM0
powerFloat_007b43bb:
    PSRAD XMM4,0x7
powerFloat_007b43c0:
    CVTDQ2PD XMM4,XMM4
powerFloat_007b43c4:
    MOVLPD XMM0,qword ptr [EAX*0x4 + powerFloatMathTable + 0x320]
powerFloat_007b43cd:
    SUBSD XMM3,XMM7
powerFloat_007b43d1:
    MULSD XMM7,XMM1
powerFloat_007b43d5:
    MULSD XMM1,XMM3
powerFloat_007b43d9:
    SUBSD XMM7,qword ptr [powerFloatMathTable + 0x100]
powerFloat_007b43e1:
    ADDSD XMM1,XMM7
powerFloat_007b43e5:
    PSHUFD XMM7,XMM1,0x44
powerFloat_007b43ea:
    MOVLPD XMM3,qword ptr [powerFloatMathTable + 0x5a8]
powerFloat_007b43f2:
    ADDSD XMM0,XMM1
powerFloat_007b43f6:
    MULPD XMM6,XMM7
powerFloat_007b43fa:
    MULPD XMM7,XMM7
powerFloat_007b43fe:
    ADDSD XMM0,XMM4
powerFloat_007b4402:
    MULSD XMM2,XMM7
powerFloat_007b4406:
    ADDSD XMM0,XMM2
powerFloat_007b440a:
    PSHUFD XMM2,XMM2,0xee
powerFloat_007b440f:
    ADDSD XMM6,XMM2
powerFloat_007b4413:
    MULSD XMM0,XMM5
powerFloat_007b4417:
    MULSD XMM7,XMM7
powerFloat_007b441b:
    PEXTRW EDX,XMM0,0x3
powerFloat_007b4420:
    MOVSD XMM4,XMM0
powerFloat_007b4424:
    ADDSD XMM0,XMM3
powerFloat_007b4428:
    SUBSD XMM0,XMM3
powerFloat_007b442c:
    MULPD XMM6,XMM7
powerFloat_007b4430:
    MOV EAX,0x41d0
powerFloat_007b4435:
    AND EDX,0x7ff0
powerFloat_007b443b:
    SUB EAX,EDX
powerFloat_007b443d:
    SUB EDX,0x3e60
powerFloat_007b4443:
    OR EDX,EAX
powerFloat_007b4445:
    CMP EDX,0x80000000
powerFloat_007b444b:
    JNC powerFloat_007b4a03
powerFloat_007b4451:
    CVTSD2SI EAX,XMM0
powerFloat_007b4455:
    SUBSD XMM4,XMM0
powerFloat_007b4459:
    PSHUFD XMM7,XMM6,0xee
powerFloat_007b445e:
    ADDSD XMM6,XMM7
powerFloat_007b4462:
    MOVAPD XMM7,xmmword ptr [powerFloatMathTable + 0x550]
powerFloat_007b446a:
    MULSD XMM5,XMM6
powerFloat_007b446e:
    MOVAPD XMM2,xmmword ptr [powerFloatMathTable + 0x560]
powerFloat_007b4476:
    XORPD XMM6,XMM6
powerFloat_007b447a:
    ADDSD XMM4,XMM5
powerFloat_007b447e:
    SUB ESP,0x10
powerFloat_007b4481:
    PSHUFD XMM1,XMM4,0x44
powerFloat_007b4486:
    MOV EDX,0xfbf
powerFloat_007b448b:
    SUB EDX,EAX
powerFloat_007b448d:
    ADD EAX,0xfa0
powerFloat_007b4492:
    OR EDX,EAX
powerFloat_007b4494:
    SUB EAX,0xfa0
powerFloat_007b4499:
    CMP EDX,0x80000000
powerFloat_007b449f:
    JNC powerFloat_007b48d3
powerFloat_007b44a5:
    MOV EDX,EAX
powerFloat_007b44a7:
    SAR EDX,0x1
powerFloat_007b44a9:
    AND EAX,0x1f
powerFloat_007b44ac:
    MOVLPD XMM3,qword ptr [EAX*0x8 + powerFloatMathTable + 0x0]
powerFloat_007b44b5:
    OR ECX,0x3ff0
powerFloat_007b44bb:
    AND EDX,0xfffffff0
powerFloat_007b44be:
    ADD ECX,EDX
powerFloat_007b44c0:
    PINSRW XMM6,ECX,0x3
powerFloat_007b44c5:
    MULPD XMM7,XMM1
powerFloat_007b44c9:
    MULSD XMM1,XMM1
powerFloat_007b44cd:
    MULSD XMM4,XMM3
powerFloat_007b44d1:
    ADDPD XMM2,XMM7
powerFloat_007b44d5:
    MULSD XMM3,XMM6
powerFloat_007b44d9:
    MULSD XMM4,XMM6
powerFloat_007b44dd:
    MULSD XMM1,XMM2
powerFloat_007b44e1:
    PSHUFD XMM0,XMM2,0xee
powerFloat_007b44e6:
    ADDSD XMM0,XMM1
powerFloat_007b44ea:
    MULSD XMM0,XMM4
powerFloat_007b44ee:
    ADDSD XMM0,XMM3
powerFloat_007b44f2:
    CVTPD2PS XMM0,XMM0
powerFloat_007b44f6:
    MOVSS dword ptr [ESP + 0x4],XMM0
powerFloat_007b44fc:
    FLD dword ptr [ESP + 0x4]
powerFloat_007b4500:
    ADD ESP,0x10
powerFloat_007b4503:
    RET
powerFloat_007b4504:
    MOVLPD XMM3,qword ptr [powerFloatMathTable + 0x530]
powerFloat_007b450c:
    MOVD EDX,XMM5
powerFloat_007b4510:
    MOVSD XMM0,XMM5
powerFloat_007b4514:
    MOVSD XMM7,XMM5
powerFloat_007b4518:
    ANDPD XMM0,XMM3
powerFloat_007b451c:
    PSRLQ XMM0,0x20
powerFloat_007b4521:
    MOVD ECX,XMM0
powerFloat_007b4525:
    CMP ECX,0x7ff00000
powerFloat_007b452b:
    JNC powerFloat_007b4609
powerFloat_007b4531:
    OR EDX,ECX
powerFloat_007b4533:
    CMP EDX,0x0
powerFloat_007b4536:
    JZ powerFloat_007b4888
powerFloat_007b453c:
    MOVD EDX,XMM4
powerFloat_007b4540:
    CMP EDX,0x7f7fffff
powerFloat_007b4546:
    JBE powerFloat_007b4639
powerFloat_007b454c:
    PSLLQ XMM3,0x34
powerFloat_007b4551:
    ORPD XMM7,XMM3
powerFloat_007b4555:
    MOV ECX,0x3f3
powerFloat_007b455a:
    MOVD XMM3,ECX
powerFloat_007b455e:
    PSRLQ XMM0,0x14
powerFloat_007b4563:
    PSUBD XMM0,XMM3
powerFloat_007b4567:
    PXOR XMM3,XMM3
powerFloat_007b456b:
    PMAXSW XMM0,XMM3
powerFloat_007b456f:
    PSLLQ XMM7,XMM0
powerFloat_007b4573:
    PCMPEQD XMM7,XMM3
powerFloat_007b4577:
    PMOVMSKB ECX,XMM7
powerFloat_007b457b:
    AND ECX,0xff
powerFloat_007b4581:
    AND EDX,0x7fffffff
powerFloat_007b4587:
    CMP EDX,0x7f800000
powerFloat_007b458d:
    JNC powerFloat_007b46ea
powerFloat_007b4593:
    CMP ECX,0xff
powerFloat_007b4599:
    JNZ powerFloat_007b47a7
powerFloat_007b459f:
    MOVLPD XMM3,qword ptr [powerFloatMathTable + 0x530]
powerFloat_007b45a7:
    MOVSD XMM0,XMM5
powerFloat_007b45ab:
    MOVSD XMM7,XMM5
powerFloat_007b45af:
    ANDPD XMM0,XMM3
powerFloat_007b45b3:
    MOV ECX,0x3f4
powerFloat_007b45b8:
    MOVD XMM3,ECX
powerFloat_007b45bc:
    ANDPD XMM0,xmmword ptr [powerFloatMathTable + 0x530]
powerFloat_007b45c4:
    PSRLQ XMM0,0x34
powerFloat_007b45c9:
    PSUBD XMM0,XMM3
powerFloat_007b45cd:
    MOVLPD XMM3,qword ptr [powerFloatMathTable + 0x5a0]
powerFloat_007b45d5:
    PSLLQ XMM7,XMM0
powerFloat_007b45d9:
    PCMPEQD XMM7,XMM3
powerFloat_007b45dd:
    PMOVMSKB ECX,XMM7
powerFloat_007b45e1:
    AND ECX,0xff
powerFloat_007b45e7:
    ADD ECX,0x7f01
powerFloat_007b45ed:
    AND ECX,0x8000
powerFloat_007b45f3:
    CMP EDX,0x800000
powerFloat_007b45f9:
    JC powerFloat_007b463e
powerFloat_007b45ff:
    MOV EDX,0xbf3f
powerFloat_007b4604:
    JMP powerFloat_007b4384
powerFloat_007b4609:
    MOVD EDX,XMM4
powerFloat_007b460d:
    AND EDX,0x7fffffff
powerFloat_007b4613:
    CMP EDX,0x7f800000
powerFloat_007b4619:
    JA powerFloat_007b4624
powerFloat_007b461f:
    JMP powerFloat_007b47cc
powerFloat_007b4624:
    ADDSS XMM4,XMM4
powerFloat_007b4628:
    SUB ESP,0x10
powerFloat_007b462b:
    MOVSS dword ptr [ESP + 0x4],XMM4
powerFloat_007b4631:
    FLD dword ptr [ESP + 0x4]
powerFloat_007b4635:
    ADD ESP,0x10
powerFloat_007b4638:
    RET
powerFloat_007b4639:
    MOV ECX,0x0
powerFloat_007b463e:
    XORPD XMM0,XMM0
powerFloat_007b4642:
    MOV EDX,0x5f80
powerFloat_007b4647:
    PINSRW XMM0,EDX,0x1
powerFloat_007b464c:
    MOVLPD XMM1,qword ptr [powerFloatMathTable + 0x598]
powerFloat_007b4654:
    MOVLPD XMM3,qword ptr [powerFloatMathTable + 0x590]
powerFloat_007b465c:
    MULSS XMM4,XMM0
powerFloat_007b4660:
    MOVD EDX,XMM4
powerFloat_007b4664:
    AND EDX,0x7fffffff
powerFloat_007b466a:
    CMP EDX,0x0
powerFloat_007b466d:
    JZ powerFloat_007b4699
powerFloat_007b4673:
    PEXTRW EAX,XMM4,0x1
powerFloat_007b4678:
    MOVAPS XMM0,XMM4
powerFloat_007b467b:
    ANDPS XMM4,xmmword ptr [powerFloatMathTable + 0x540]
powerFloat_007b4682:
    PSLLQ XMM0,0x1d
powerFloat_007b4687:
    ANDPD XMM1,XMM0
powerFloat_007b468b:
    ORPD XMM1,XMM3
powerFloat_007b468f:
    MOV EDX,0x5f3f
powerFloat_007b4694:
    JMP powerFloat_007b4384
powerFloat_007b4699:
    MOV EDX,dword ptr [ESP + 0x8]
powerFloat_007b469d:
    AND EDX,0x80000000
powerFloat_007b46a3:
    CMP EDX,0x0
powerFloat_007b46a6:
    JZ powerFloat_007b46d5
powerFloat_007b46ac:
    SHL ECX,0x10
powerFloat_007b46af:
    MOVD EDX,XMM4
powerFloat_007b46b3:
    AND EDX,ECX
powerFloat_007b46b5:
    OR EDX,0x7f800000
powerFloat_007b46bb:
    MOVD XMM0,EDX
powerFloat_007b46bf:
    MOVSS XMM1,dword ptr [powerFloatMathTable + 0x5b8]
powerFloat_007b46c7:
    DIVSS XMM1,XMM4
powerFloat_007b46cb:
    MOV EDX,0x21
powerFloat_007b46d0:
    JMP powerFloat_007b49ca
powerFloat_007b46d5:
    SHL ECX,0x10
powerFloat_007b46d8:
    MOVD EDX,XMM4
powerFloat_007b46dc:
    AND EDX,ECX
powerFloat_007b46de:
    CMP EDX,0x0
powerFloat_007b46e1:
    JNZ powerFloat_007b476d
powerFloat_007b46e7:
    FLDZ
powerFloat_007b46e9:
    RET
powerFloat_007b46ea:
    MOVD EDX,XMM4
powerFloat_007b46ee:
    CMP EDX,0x7f800000
powerFloat_007b46f4:
    JZ powerFloat_007b4791
powerFloat_007b46fa:
    AND EDX,0x7fffffff
powerFloat_007b4700:
    CMP EDX,0x7f800000
powerFloat_007b4706:
    JA powerFloat_007b4624
powerFloat_007b470c:
    CMP ECX,0xff
powerFloat_007b4712:
    JNZ powerFloat_007b477b
powerFloat_007b4718:
    MOVSD XMM1,XMM5
powerFloat_007b471c:
    MOVSD XMM2,XMM5
powerFloat_007b4720:
    MOV ECX,0x3f4
powerFloat_007b4725:
    MOVD XMM3,ECX
powerFloat_007b4729:
    ANDPD XMM1,xmmword ptr [powerFloatMathTable + 0x530]
powerFloat_007b4731:
    PSRLQ XMM1,0x34
powerFloat_007b4736:
    PSUBD XMM1,XMM3
powerFloat_007b473a:
    PXOR XMM3,XMM3
powerFloat_007b473e:
    PSLLQ XMM2,XMM1
powerFloat_007b4742:
    PCMPEQD XMM2,XMM3
powerFloat_007b4746:
    PMOVMSKB EAX,XMM2
powerFloat_007b474a:
    AND EAX,0xff
powerFloat_007b474f:
    CMP EAX,0xff
powerFloat_007b4754:
    JZ powerFloat_007b477b
powerFloat_007b475a:
    PEXTRW EAX,XMM5,0x3
powerFloat_007b475f:
    AND EAX,0x8000
powerFloat_007b4764:
    CMP EAX,0x0
powerFloat_007b4767:
    JZ powerFloat_007b4774
powerFloat_007b476d:
    FLD dword ptr [powerFloatMathTable + 0x5c8]
powerFloat_007b4773:
    RET
powerFloat_007b4774:
    FLD dword ptr [powerFloatMathTable + 0x5c4]
powerFloat_007b477a:
    RET
powerFloat_007b477b:
    PEXTRW EAX,XMM5,0x3
powerFloat_007b4780:
    AND EAX,0x8000
powerFloat_007b4785:
    CMP EAX,0x0
powerFloat_007b4788:
    JZ powerFloat_007b4866
powerFloat_007b478e:
    FLDZ
powerFloat_007b4790:
    RET
powerFloat_007b4791:
    PEXTRW EAX,XMM5,0x3
powerFloat_007b4796:
    AND EAX,0x8000
powerFloat_007b479b:
    CMP EAX,0x0
powerFloat_007b479e:
    JZ powerFloat_007b4866
powerFloat_007b47a4:
    FLDZ
powerFloat_007b47a6:
    RET
powerFloat_007b47a7:
    MOVD EAX,XMM4
powerFloat_007b47ab:
    CMP EAX,0x80000000
powerFloat_007b47b0:
    JZ powerFloat_007b4699
powerFloat_007b47b6:
    MOVSS XMM0,dword ptr [powerFloatMathTable + 0x5c0]
powerFloat_007b47be:
    MULSS XMM0,XMM0
powerFloat_007b47c2:
    MOV EDX,0x22
powerFloat_007b47c7:
    JMP powerFloat_007b49ca
powerFloat_007b47cc:
    MOV EAX,dword ptr [ESP + 0x8]
powerFloat_007b47d0:
    MOV ECX,EAX
powerFloat_007b47d2:
    AND EAX,0x7fffffff
powerFloat_007b47d7:
    CMP EAX,0x7f800000
powerFloat_007b47dc:
    JA powerFloat_007b486d
powerFloat_007b47e2:
    AND ECX,0x80000000
powerFloat_007b47e8:
    MOVD EDX,XMM4
powerFloat_007b47ec:
    XOR EDX,0xbf800000
powerFloat_007b47f2:
    CMP EDX,0x0
powerFloat_007b47f5:
    JZ powerFloat_007b4836
powerFloat_007b47fb:
    CMP ECX,0x0
powerFloat_007b47fe:
    JZ powerFloat_007b484e
powerFloat_007b4804:
    MOVD EAX,XMM4
powerFloat_007b4808:
    AND EAX,0x7fffffff
powerFloat_007b480d:
    CMP EAX,0x3f800000
powerFloat_007b4812:
    JNC powerFloat_007b4833
powerFloat_007b4818:
    CMP EAX,0x0
powerFloat_007b481b:
    JNZ powerFloat_007b4866
powerFloat_007b4821:
    MOV ECX,0x3f800000
powerFloat_007b4826:
    MOVD XMM1,ECX
powerFloat_007b482a:
    DIVSS XMM1,XMM4
powerFloat_007b482e:
    JMP powerFloat_007b4866
powerFloat_007b4833:
    FLDZ
powerFloat_007b4835:
    RET
powerFloat_007b4836:
    SUB ESP,0x10
powerFloat_007b4839:
    STMXCSR dword ptr [ESP + 0xc]
powerFloat_007b483e:
    AND dword ptr [ESP + 0xc],0xffffffde
powerFloat_007b4843:
    LDMXCSR dword ptr [ESP + 0xc]
powerFloat_007b4848:
    ADD ESP,0x10
powerFloat_007b484b:
    FLD1
powerFloat_007b484d:
    RET
powerFloat_007b484e:
    PEXTRW EAX,XMM4,0x1
powerFloat_007b4853:
    AND EAX,0x7f80
powerFloat_007b4858:
    CMP EAX,0x3f80
powerFloat_007b485d:
    JNC powerFloat_007b4866
powerFloat_007b4863:
    FLDZ
powerFloat_007b4865:
    RET
powerFloat_007b4866:
    FLD dword ptr [powerFloatMathTable + 0x5bc]
powerFloat_007b486c:
    RET
powerFloat_007b486d:
    MOVSS XMM5,dword ptr [ESP + 0x8]
powerFloat_007b4873:
    ADDSS XMM5,XMM5
powerFloat_007b4877:
    SUB ESP,0x10
powerFloat_007b487a:
    MOVSS dword ptr [ESP + 0x4],XMM5
powerFloat_007b4880:
    FLD dword ptr [ESP + 0x4]
powerFloat_007b4884:
    ADD ESP,0x10
powerFloat_007b4887:
    RET
powerFloat_007b4888:
    MOVD EAX,XMM4
powerFloat_007b488c:
    MOVSS XMM0,dword ptr [powerFloatMathTable + 0x5b8]
powerFloat_007b4894:
    MOV EDX,0x20
powerFloat_007b4899:
    CMP EAX,0x0
powerFloat_007b489c:
    JZ powerFloat_007b49ca
powerFloat_007b48a2:
    MOVD EAX,XMM4
powerFloat_007b48a6:
    XORPS XMM2,XMM2
powerFloat_007b48a9:
    ADDSS XMM4,XMM2
powerFloat_007b48ad:
    MOV EDX,0x23
powerFloat_007b48b2:
    AND EAX,0x7fffffff
powerFloat_007b48b7:
    CMP EAX,0x7f800000
powerFloat_007b48bc:
    JA powerFloat_007b49ca
powerFloat_007b48c2:
    SUB ESP,0x10
powerFloat_007b48c5:
    MOVSS dword ptr [ESP + 0x4],XMM0
powerFloat_007b48cb:
    FLD dword ptr [ESP + 0x4]
powerFloat_007b48cf:
    ADD ESP,0x10
powerFloat_007b48d2:
    RET
powerFloat_007b48d3:
    ADD ESP,0x10
powerFloat_007b48d6:
    CMP EAX,0x2000
powerFloat_007b48db:
    JGE powerFloat_007b4992
powerFloat_007b48e1:
    CMP EAX,0xffffe000
powerFloat_007b48e6:
    JLE powerFloat_007b49af
powerFloat_007b48ec:
    XORPD XMM5,XMM5
powerFloat_007b48f0:
    MOV EDX,EAX
powerFloat_007b48f2:
    SAR EDX,0x5
powerFloat_007b48f5:
    AND EAX,0x1f
powerFloat_007b48f8:
    MOVLPD XMM3,qword ptr [EAX*0x8 + powerFloatMathTable + 0x0]
powerFloat_007b4901:
    MOV EAX,EDX
powerFloat_007b4903:
    SAR EDX,0x1
powerFloat_007b4905:
    SUB EAX,EDX
powerFloat_007b4907:
    SHL EDX,0x4
powerFloat_007b490a:
    ADD EAX,0x3ff
powerFloat_007b490f:
    SHL EAX,0x4
powerFloat_007b4912:
    OR ECX,0x3ff0
powerFloat_007b4918:
    ADD ECX,EDX
powerFloat_007b491a:
    PINSRW XMM6,ECX,0x3
powerFloat_007b491f:
    PINSRW XMM5,EAX,0x3
powerFloat_007b4924:
    MULPD XMM7,XMM1
powerFloat_007b4928:
    MULSD XMM1,XMM1
powerFloat_007b492c:
    MULSD XMM4,XMM3
powerFloat_007b4930:
    ADDPD XMM2,XMM7
powerFloat_007b4934:
    MULSD XMM3,XMM6
powerFloat_007b4938:
    MULSD XMM4,XMM6
powerFloat_007b493c:
    MULSD XMM1,XMM2
powerFloat_007b4940:
    PSHUFD XMM0,XMM2,0xee
powerFloat_007b4945:
    ADDSD XMM0,XMM1
powerFloat_007b4949:
    MULSD XMM0,XMM4
powerFloat_007b494d:
    ADDSD XMM0,XMM3
powerFloat_007b4951:
    MULSD XMM0,XMM5
powerFloat_007b4955:
    CVTPD2PS XMM0,XMM0
powerFloat_007b4959:
    PEXTRW EAX,XMM0,0x1
powerFloat_007b495e:
    AND EAX,0x7fff
powerFloat_007b4963:
    MOV EDX,0x1e
powerFloat_007b4968:
    CMP EAX,0x7f80
powerFloat_007b496d:
    JNC powerFloat_007b49ca
powerFloat_007b4973:
    MOV EDX,0x1f
powerFloat_007b4978:
    CMP EAX,0x10
powerFloat_007b497b:
    JC powerFloat_007b49ca
powerFloat_007b4981:
    SUB ESP,0x10
powerFloat_007b4984:
    MOVSS dword ptr [ESP + 0x4],XMM0
powerFloat_007b498a:
    FLD dword ptr [ESP + 0x4]
powerFloat_007b498e:
    ADD ESP,0x10
powerFloat_007b4991:
    RET
powerFloat_007b4992:
    MOV EDX,0x1e
powerFloat_007b4997:
    OR ECX,0x7f7f
powerFloat_007b499d:
    XORPD XMM0,XMM0
powerFloat_007b49a1:
    PINSRW XMM0,ECX,0x1
powerFloat_007b49a6:
    ADDSS XMM0,XMM0
powerFloat_007b49aa:
    JMP powerFloat_007b49ca
powerFloat_007b49af:
    MOV EDX,0x1f
powerFloat_007b49b4:
    MOV EAX,0x800000
powerFloat_007b49b9:
    MOVD XMM1,EAX
powerFloat_007b49bd:
    MULSS XMM1,XMM1
powerFloat_007b49c1:
    XORPD XMM0,XMM0
powerFloat_007b49c5:
    PINSRW XMM0,ECX,0x1
powerFloat_007b49ca:
    SUB ESP,0x14
powerFloat_007b49cd:
    MOVSS dword ptr [ESP + 0x10],XMM0
powerFloat_007b49d3:
    MOV dword ptr [ESP + 0xc],EDX
powerFloat_007b49d7:
    MOV EDX,ESP
powerFloat_007b49d9:
    ADD EDX,0x10
powerFloat_007b49dc:
    MOV dword ptr [ESP + 0x8],EDX
powerFloat_007b49e0:
    ADD EDX,0x8
powerFloat_007b49e3:
    MOV dword ptr [ESP + 0x4],EDX
powerFloat_007b49e7:
    MOV dword ptr [ESP],EDX
powerFloat_007b49ea:
    CALL nativeFloatMathError
powerFloat_007b49ef:
    MOVSS XMM0,dword ptr [ESP + 0x10]
powerFloat_007b49f5:
    MOVSS dword ptr [ESP + 0x10],XMM0
powerFloat_007b49fb:
    FLD dword ptr [ESP + 0x10]
powerFloat_007b49ff:
    ADD ESP,0x14
powerFloat_007b4a02:
    RET
powerFloat_007b4a03:
    MOV EDX,dword ptr [ESP + 0x4]
powerFloat_007b4a07:
    MOVSS XMM4,dword ptr [ESP + 0x4]
powerFloat_007b4a0d:
    CMP EDX,0x3f800000
powerFloat_007b4a13:
    JZ powerFloat_007b4836
powerFloat_007b4a19:
    MOV EAX,dword ptr [ESP + 0x8]
powerFloat_007b4a1d:
    MOVSS XMM5,dword ptr [ESP + 0x8]
powerFloat_007b4a23:
    AND EAX,0x7fffffff
powerFloat_007b4a28:
    CMP EAX,0x7f800000
powerFloat_007b4a2d:
    JNC powerFloat_007b47cc
powerFloat_007b4a33:
    CMP EAX,0x0
powerFloat_007b4a36:
    JZ powerFloat_007b4888
powerFloat_007b4a3c:
    PEXTRW EDX,XMM0,0x3
powerFloat_007b4a41:
    MOV EAX,EDX
powerFloat_007b4a43:
    AND EDX,0x7ff0
powerFloat_007b4a49:
    CMP EDX,0x3e60
powerFloat_007b4a4f:
    JBE powerFloat_007b4a64
powerFloat_007b4a51:
    AND EAX,0x8000
powerFloat_007b4a56:
    CMP EAX,0x0
powerFloat_007b4a59:
    JZ powerFloat_007b4992
powerFloat_007b4a5f:
    JMP powerFloat_007b49af
powerFloat_007b4a64:
    SHL ECX,0x10
powerFloat_007b4a67:
    OR ECX,0x3f800000
powerFloat_007b4a6d:
    MOVD XMM0,ECX
powerFloat_007b4a71:
    SUB ESP,0x10
powerFloat_007b4a74:
    MOVSS dword ptr [ESP + 0x4],XMM0
powerFloat_007b4a7a:
    FLD dword ptr [ESP + 0x4]
powerFloat_007b4a7e:
    ADD ESP,0x10
powerFloat_007b4a81:
    RET
powerFloat_007b4a84:
    PUSH EBP
powerFloat_007b4a85:
    MOV EBP,ESP
powerFloat_007b4a87:
    AND ESP,0xfffffff8
powerFloat_007b4a8a:
    PUSH EDI
powerFloat_007b4a8b:
    PUSH ESI
powerFloat_007b4a8c:
    PUSH EBX
powerFloat_007b4a8d:
    SUB ESP,0x54
powerFloat_007b4a90:
    MOV ECX,dword ptr [EBP + 0x8]
powerFloat_007b4a93:
    MOV EAX,dword ptr [EBP + 0xc]
powerFloat_007b4a96:
    MOV EDX,ECX
powerFloat_007b4a98:
    AND EDX,0x7fffffff
powerFloat_007b4a9e:
    MOV EBX,ECX
powerFloat_007b4aa0:
    SHR EBX,0x1f
powerFloat_007b4aa3:
    MOV ESI,EAX
powerFloat_007b4aa5:
    AND ESI,0x7fffffff
powerFloat_007b4aab:
    MOV EDI,EAX
powerFloat_007b4aad:
    SHR EDI,0x1f
powerFloat_007b4ab0:
    MOV dword ptr [ESP + 0x48],EDI
powerFloat_007b4ab4:
    TEST ESI,ESI
powerFloat_007b4ab6:
    JZ powerFloat_007b5002
powerFloat_007b4abc:
    CMP ECX,0x3f800000
powerFloat_007b4ac2:
    JZ powerFloat_007b5002
powerFloat_007b4ac8:
    XOR EDI,EDI
powerFloat_007b4aca:
    MOV dword ptr [ESP + 0x40],EDI
powerFloat_007b4ace:
    XOR EDI,EDI
powerFloat_007b4ad0:
    MOV dword ptr [ESP + 0x44],EDI
powerFloat_007b4ad4:
    LEA EDI,[ESI + 0xc0800000]
powerFloat_007b4ada:
    MOV dword ptr [ESP + 0x3c],EDI
powerFloat_007b4ade:
    CMP EDI,0xc000000
powerFloat_007b4ae4:
    JNC powerFloat_007b4b34
powerFloat_007b4ae6:
    MOV EDI,ESI
powerFloat_007b4ae8:
    SHR EDI,0x17
powerFloat_007b4aeb:
    MOV dword ptr [ESP + 0x38],EDI
powerFloat_007b4aef:
    LEA ECX,[EDI + -0x77]
powerFloat_007b4af2:
    MOV EDI,EAX
powerFloat_007b4af4:
    SHL EDI,CL
powerFloat_007b4af6:
    CMP ESI,0x4b000000
powerFloat_007b4afc:
    MOV dword ptr [ESP + 0x4c],EDI
powerFloat_007b4b00:
    JNC powerFloat_007b4b13
powerFloat_007b4b02:
    MOV ECX,dword ptr [ESP + 0x38]
powerFloat_007b4b06:
    ADD ECX,-0x76
powerFloat_007b4b09:
    MOV EDI,EAX
powerFloat_007b4b0b:
    SHL EDI,CL
powerFloat_007b4b0d:
    MOV dword ptr [ESP + 0x38],EDI
powerFloat_007b4b11:
    JMP powerFloat_007b4b19
powerFloat_007b4b13:
    XOR EDI,EDI
powerFloat_007b4b15:
    MOV dword ptr [ESP + 0x38],EDI
powerFloat_007b4b19:
    MOV EDI,dword ptr [ESP + 0x4c]
powerFloat_007b4b1d:
    TEST EDI,0x80000000
powerFloat_007b4b23:
    JZ powerFloat_007b4b48
powerFloat_007b4b25:
    MOV dword ptr [ESP + 0x44],EBX
powerFloat_007b4b29:
    MOV EDI,0x1
powerFloat_007b4b2e:
    MOV dword ptr [ESP + 0x40],EDI
powerFloat_007b4b32:
    JMP powerFloat_007b4b48
powerFloat_007b4b34:
    CMP ESI,0x3f800000
powerFloat_007b4b3a:
    JNC powerFloat_007b4b42
powerFloat_007b4b3c:
    MOV dword ptr [ESP + 0x38],ESI
powerFloat_007b4b40:
    JMP powerFloat_007b4b48
powerFloat_007b4b42:
    XOR EDI,EDI
powerFloat_007b4b44:
    MOV dword ptr [ESP + 0x38],EDI
powerFloat_007b4b48:
    MOV ECX,EDX
powerFloat_007b4b4a:
    NEG ECX
powerFloat_007b4b4c:
    ADD ECX,0x7f7fffff
powerFloat_007b4b52:
    MOV EDI,ESI
powerFloat_007b4b54:
    NEG EDI
powerFloat_007b4b56:
    ADD EDI,0x7f7fffff
powerFloat_007b4b5c:
    OR ECX,EDI
powerFloat_007b4b5e:
    TEST ECX,0x80000000
powerFloat_007b4b64:
    JZ powerFloat_007b4c4c
powerFloat_007b4b6a:
    MOV ECX,EDX
powerFloat_007b4b6c:
    NEG ECX
powerFloat_007b4b6e:
    ADD ECX,0x7f800000
powerFloat_007b4b74:
    MOV EDI,ESI
powerFloat_007b4b76:
    NEG EDI
powerFloat_007b4b78:
    ADD EDI,0x7f800000
powerFloat_007b4b7e:
    OR ECX,EDI
powerFloat_007b4b80:
    TEST ECX,0x80000000
powerFloat_007b4b86:
    JZ powerFloat_007b4ba0
powerFloat_007b4b88:
    FLD dword ptr [EBP + 0x8]
powerFloat_007b4b8b:
    FMUL dword ptr [EBP + 0xc]
powerFloat_007b4b8e:
    FST dword ptr [ESP + 0x28]
powerFloat_007b4b92:
    FST dword ptr [ESP + 0x2c]
powerFloat_007b4b96:
    ADD ESP,0x54
powerFloat_007b4b99:
    POP EBX
powerFloat_007b4b9a:
    POP ESI
powerFloat_007b4b9b:
    POP EDI
powerFloat_007b4b9c:
    MOV ESP,EBP
powerFloat_007b4b9e:
    POP EBP
powerFloat_007b4b9f:
    RET
powerFloat_007b4ba0:
    CMP EDX,0x7f800000
powerFloat_007b4ba6:
    JC powerFloat_007b4bd3
powerFloat_007b4ba8:
    MOV EAX,dword ptr [ESP + 0x38]
powerFloat_007b4bac:
    TEST EAX,EAX
powerFloat_007b4bae:
    JZ powerFloat_007b4bb6
powerFloat_007b4bb0:
    XOR EAX,EAX
powerFloat_007b4bb2:
    MOV dword ptr [ESP + 0x44],EAX
powerFloat_007b4bb6:
    MOV EAX,dword ptr [ESP + 0x48]
powerFloat_007b4bba:
    MOV EDX,dword ptr [ESP + 0x44]
powerFloat_007b4bbe:
    ADD EAX,EAX
powerFloat_007b4bc0:
    ADD EAX,EAX
powerFloat_007b4bc2:
    FLD dword ptr [EAX + EDX*0x8 + powerFloatMathTable + 0x6e8]
powerFloat_007b4bc9:
    ADD ESP,0x54
powerFloat_007b4bcc:
    POP EBX
powerFloat_007b4bcd:
    POP ESI
powerFloat_007b4bce:
    POP EDI
powerFloat_007b4bcf:
    MOV ESP,EBP
powerFloat_007b4bd1:
    POP EBP
powerFloat_007b4bd2:
    RET
powerFloat_007b4bd3:
    CMP ESI,0x7f800000
powerFloat_007b4bd9:
    JC powerFloat_007b4c4c
powerFloat_007b4bdb:
    CMP EDX,0x3f800000
powerFloat_007b4be1:
    JNC powerFloat_007b4c20
powerFloat_007b4be3:
    TEST EDX,EDX
powerFloat_007b4be5:
    JNZ powerFloat_007b4c08
powerFloat_007b4be7:
    MOV EAX,dword ptr [ESP + 0x48]
powerFloat_007b4beb:
    TEST EAX,EAX
powerFloat_007b4bed:
    JNZ powerFloat_007b5012
powerFloat_007b4bf3:
    MOV EAX,dword ptr [ESP + 0x44]
powerFloat_007b4bf7:
    FLD dword ptr [EAX*0x4 + powerFloatMathTable + 0x700]
powerFloat_007b4bfe:
    ADD ESP,0x54
powerFloat_007b4c01:
    POP EBX
powerFloat_007b4c02:
    POP ESI
powerFloat_007b4c03:
    POP EDI
powerFloat_007b4c04:
    MOV ESP,EBP
powerFloat_007b4c06:
    POP EBP
powerFloat_007b4c07:
    RET
powerFloat_007b4c08:
    MOV EAX,dword ptr [ESP + 0x48]
powerFloat_007b4c0c:
    XOR EAX,0x1
powerFloat_007b4c0f:
    FLD dword ptr [EAX*0x4 + powerFloatMathTable + 0x6e8]
powerFloat_007b4c16:
    ADD ESP,0x54
powerFloat_007b4c19:
    POP EBX
powerFloat_007b4c1a:
    POP ESI
powerFloat_007b4c1b:
    POP EDI
powerFloat_007b4c1c:
    MOV ESP,EBP
powerFloat_007b4c1e:
    POP EBP
powerFloat_007b4c1f:
    RET
powerFloat_007b4c20:
    JNZ powerFloat_007b4c37
powerFloat_007b4c22:
    MOV EAX,dword ptr [ESP + 0x40]
powerFloat_007b4c26:
    FLD dword ptr [EAX*0x4 + powerFloatMathTable + 0x6f8]
powerFloat_007b4c2d:
    ADD ESP,0x54
powerFloat_007b4c30:
    POP EBX
powerFloat_007b4c31:
    POP ESI
powerFloat_007b4c32:
    POP EDI
powerFloat_007b4c33:
    MOV ESP,EBP
powerFloat_007b4c35:
    POP EBP
powerFloat_007b4c36:
    RET
powerFloat_007b4c37:
    MOV EAX,dword ptr [ESP + 0x48]
powerFloat_007b4c3b:
    FLD dword ptr [EAX*0x4 + powerFloatMathTable + 0x6e8]
powerFloat_007b4c42:
    ADD ESP,0x54
powerFloat_007b4c45:
    POP EBX
powerFloat_007b4c46:
    POP ESI
powerFloat_007b4c47:
    POP EDI
powerFloat_007b4c48:
    MOV ESP,EBP
powerFloat_007b4c4a:
    POP EBP
powerFloat_007b4c4b:
    RET
powerFloat_007b4c4c:
    TEST EDX,0x807fffff
powerFloat_007b4c52:
    JNZ powerFloat_007b4c8b
powerFloat_007b4c54:
    TEST EDX,EDX
powerFloat_007b4c56:
    JNZ powerFloat_007b4c8b
powerFloat_007b4c58:
    MOV ESI,dword ptr [ESP + 0x38]
powerFloat_007b4c5c:
    MOV EDX,dword ptr [ESP + 0x48]
powerFloat_007b4c60:
    TEST ESI,ESI
powerFloat_007b4c62:
    MOV EAX,0x0
powerFloat_007b4c67:
    SETZ AL
powerFloat_007b4c6a:
    AND dword ptr [ESP + 0x44],EAX
powerFloat_007b4c6e:
    TEST EDX,EDX
powerFloat_007b4c70:
    JNZ powerFloat_007b5045
powerFloat_007b4c76:
    MOV EAX,dword ptr [ESP + 0x44]
powerFloat_007b4c7a:
    FLD dword ptr [EAX*0x4 + powerFloatMathTable + 0x700]
powerFloat_007b4c81:
    ADD ESP,0x54
powerFloat_007b4c84:
    POP EBX
powerFloat_007b4c85:
    POP ESI
powerFloat_007b4c86:
    POP EDI
powerFloat_007b4c87:
    MOV ESP,EBP
powerFloat_007b4c89:
    POP EBP
powerFloat_007b4c8a:
    RET
powerFloat_007b4c8b:
    TEST EBX,EBX
powerFloat_007b4c8d:
    JZ powerFloat_007b4cc0
powerFloat_007b4c8f:
    CMP ESI,0x4b000000
powerFloat_007b4c95:
    JNC powerFloat_007b4ca3
powerFloat_007b4c97:
    MOV EBX,dword ptr [ESP + 0x38]
powerFloat_007b4c9b:
    TEST EBX,EBX
powerFloat_007b4c9d:
    JNZ powerFloat_007b507c
powerFloat_007b4ca3:
    CMP EDX,0x3f800000
powerFloat_007b4ca9:
    JNZ powerFloat_007b4cc0
powerFloat_007b4cab:
    MOV EAX,dword ptr [ESP + 0x40]
powerFloat_007b4caf:
    FLD dword ptr [EAX*0x4 + powerFloatMathTable + 0x6f8]
powerFloat_007b4cb6:
    ADD ESP,0x54
powerFloat_007b4cb9:
    POP EBX
powerFloat_007b4cba:
    POP ESI
powerFloat_007b4cbb:
    POP EDI
powerFloat_007b4cbc:
    MOV ESP,EBP
powerFloat_007b4cbe:
    POP EBP
powerFloat_007b4cbf:
    RET
powerFloat_007b4cc0:
    TEST ESI,0x807fffff
powerFloat_007b4cc6:
    JNZ powerFloat_007b4d2c
powerFloat_007b4cc8:
    CMP ESI,0x3f800000
powerFloat_007b4cce:
    JNZ powerFloat_007b4cf8
powerFloat_007b4cd0:
    MOV EAX,dword ptr [ESP + 0x48]
powerFloat_007b4cd4:
    TEST EAX,EAX
powerFloat_007b4cd6:
    JZ powerFloat_007b4ceb
powerFloat_007b4cd8:
    FLD dword ptr [powerFloatMathTable + 0x6d0]
powerFloat_007b4cde:
    FDIV dword ptr [EBP + 0x8]
powerFloat_007b4ce1:
    ADD ESP,0x54
powerFloat_007b4ce4:
    POP EBX
powerFloat_007b4ce5:
    POP ESI
powerFloat_007b4ce6:
    POP EDI
powerFloat_007b4ce7:
    MOV ESP,EBP
powerFloat_007b4ce9:
    POP EBP
powerFloat_007b4cea:
    RET
powerFloat_007b4ceb:
    FLD dword ptr [EBP + 0x8]
powerFloat_007b4cee:
    ADD ESP,0x54
powerFloat_007b4cf1:
    POP EBX
powerFloat_007b4cf2:
    POP ESI
powerFloat_007b4cf3:
    POP EDI
powerFloat_007b4cf4:
    MOV ESP,EBP
powerFloat_007b4cf6:
    POP EBP
powerFloat_007b4cf7:
    RET
powerFloat_007b4cf8:
    CMP ESI,0x3f000000
powerFloat_007b4cfe:
    JNZ powerFloat_007b4d2c
powerFloat_007b4d00:
    MOV EAX,dword ptr [ESP + 0x48]
powerFloat_007b4d04:
    TEST EAX,EAX
powerFloat_007b4d06:
    JZ powerFloat_007b4d1d
powerFloat_007b4d08:
    FLD dword ptr [powerFloatMathTable + 0x6d0]
powerFloat_007b4d0e:
    FDIV dword ptr [EBP + 0x8]
powerFloat_007b4d11:
    FSQRT
powerFloat_007b4d13:
    ADD ESP,0x54
powerFloat_007b4d16:
    POP EBX
powerFloat_007b4d17:
    POP ESI
powerFloat_007b4d18:
    POP EDI
powerFloat_007b4d19:
    MOV ESP,EBP
powerFloat_007b4d1b:
    POP EBP
powerFloat_007b4d1c:
    RET
powerFloat_007b4d1d:
    FLD dword ptr [EBP + 0x8]
powerFloat_007b4d20:
    FSQRT
powerFloat_007b4d22:
    ADD ESP,0x54
powerFloat_007b4d25:
    POP EBX
powerFloat_007b4d26:
    POP ESI
powerFloat_007b4d27:
    POP EDI
powerFloat_007b4d28:
    MOV ESP,EBP
powerFloat_007b4d2a:
    POP EBP
powerFloat_007b4d2b:
    RET
powerFloat_007b4d2c:
    FLD dword ptr [EBP + 0x8]
powerFloat_007b4d2f:
    MOV EBX,dword ptr [ESP + 0x38]
powerFloat_007b4d33:
    FABS
powerFloat_007b4d35:
    TEST EBX,EBX
powerFloat_007b4d37:
    JNZ powerFloat_007b4d99
powerFloat_007b4d39:
    MOV EBX,dword ptr [ESP + 0x3c]
powerFloat_007b4d3d:
    CMP EBX,0xb800000
powerFloat_007b4d43:
    JNC powerFloat_007b4d99
powerFloat_007b4d45:
    AND EAX,0x7fffff
powerFloat_007b4d4a:
    OR EAX,0x800000
powerFloat_007b4d4f:
    SHR ESI,0x17
powerFloat_007b4d52:
    AND ESI,0x7f
powerFloat_007b4d55:
    NEG ESI
powerFloat_007b4d57:
    ADD ESI,0x96
powerFloat_007b4d5d:
    MOV ECX,ESI
powerFloat_007b4d5f:
    SHR EAX,CL
powerFloat_007b4d61:
    CMP EAX,0x19
powerFloat_007b4d64:
    JNC powerFloat_007b4d6b
powerFloat_007b4d66:
    LEA ECX,[EAX + -0x2]
powerFloat_007b4d69:
    JMP powerFloat_007b4d70
powerFloat_007b4d6b:
    MOV ECX,0x19
powerFloat_007b4d70:
    TEST dword ptr [ECX*0x4 + powerFloatMathTable + 0x5e0],EDX
powerFloat_007b4d77:
    JNZ powerFloat_007b4d99
powerFloat_007b4d79:
    FLD ST(0)
powerFloat_007b4d7b:
    FLD qword ptr [powerFloatMathTable + 0x648]
powerFloat_007b4d81:
    JMP powerFloat_007b4d89
powerFloat_007b4d83:
    FXCH ST(1)
powerFloat_007b4d85:
    FMUL st(0), ST(0)
powerFloat_007b4d87:
    FXCH ST(1)
powerFloat_007b4d89:
    TEST AL,0x1
powerFloat_007b4d8b:
    JZ powerFloat_007b4d8f
powerFloat_007b4d8d:
    FMUL st(0), ST(1)
powerFloat_007b4d8f:
    SHR EAX,0x1
powerFloat_007b4d91:
    JZ powerFloat_007b50ae
powerFloat_007b4d97:
    JMP powerFloat_007b4d83
powerFloat_007b4d99:
    FLD dword ptr [EBP + 0xc]
powerFloat_007b4d9c:
    FSTP qword ptr [ESP + 0x8]
powerFloat_007b4da0:
    ADD EDX,0xc0840000
powerFloat_007b4da6:
    CMP EDX,0x7ffff
powerFloat_007b4dac:
    JA powerFloat_007b4df8
powerFloat_007b4dae:
    FLD qword ptr [powerFloatMathTable + 0x648]
powerFloat_007b4db4:
    FSUBR st(0), ST(1)
powerFloat_007b4db6:
    FLD ST(0)
powerFloat_007b4db8:
    FMUL st(0), ST(0)
powerFloat_007b4dba:
    FLD qword ptr [powerFloatMathTable + 0x678]
powerFloat_007b4dc0:
    FMUL st(0), ST(1)
powerFloat_007b4dc2:
    FADD qword ptr [powerFloatMathTable + 0x670]
powerFloat_007b4dc8:
    FMUL st(0), ST(1)
powerFloat_007b4dca:
    FLD qword ptr [powerFloatMathTable + 0x688]
powerFloat_007b4dd0:
    FMUL st(0), ST(2)
powerFloat_007b4dd2:
    FXCH ST(1)
powerFloat_007b4dd4:
    FADD qword ptr [powerFloatMathTable + 0x668]
powerFloat_007b4dda:
    FMUL st(0), ST(2)
powerFloat_007b4ddc:
    FXCH ST(1)
powerFloat_007b4dde:
    FADD qword ptr [powerFloatMathTable + 0x680]
powerFloat_007b4de4:
    FMULP ST(2), ST(0)
powerFloat_007b4de6:
    FXCH ST(1)
powerFloat_007b4de8:
    FMUL st(0), ST(2)
powerFloat_007b4dea:
    FADDP ST(1), ST(0)
powerFloat_007b4dec:
    LEA EBX,[ESP + 0x1c]
powerFloat_007b4df0:
    FADDP ST(1), ST(0)
powerFloat_007b4df2:
    FST qword ptr [ESP + 0x18]
powerFloat_007b4df6:
    JMP powerFloat_007b4e6f
powerFloat_007b4df8:
    FLD qword ptr [powerFloatMathTable + 0x650]
powerFloat_007b4dfe:
    FXCH ST(1)
powerFloat_007b4e00:
    FST qword ptr [ESP + 0x18]
powerFloat_007b4e04:
    LEA EBX,[ESP + 0x1c]
powerFloat_007b4e08:
    MOV EDX,dword ptr [EBX]
powerFloat_007b4e0a:
    MOV ECX,EDX
powerFloat_007b4e0c:
    SHR ECX,0x14
powerFloat_007b4e0f:
    ADD ECX,0xfffffc01
powerFloat_007b4e15:
    MOV dword ptr [ESP + 0x30],ECX
powerFloat_007b4e19:
    FILD dword ptr [ESP + 0x30]
powerFloat_007b4e1d:
    MOV EAX,EDX
powerFloat_007b4e1f:
    FMUL qword ptr [powerFloatMathTable + 0x6b8]
powerFloat_007b4e25:
    AND EAX,0x800fffff
powerFloat_007b4e2a:
    OR EAX,0x3ff00000
powerFloat_007b4e2f:
    MOV dword ptr [EBX],EAX
powerFloat_007b4e31:
    SHR EDX,0xc
powerFloat_007b4e34:
    MOVZX EDX,DL
powerFloat_007b4e37:
    FADD qword ptr [EDX*0x8 + powerFloatMathTable + 0x2700]
powerFloat_007b4e3e:
    FLD qword ptr [ESP + 0x18]
powerFloat_007b4e42:
    FMUL dword ptr [EDX*0x4 + powerFloatMathTable + 0x2300]
powerFloat_007b4e49:
    FSUB qword ptr [powerFloatMathTable + 0x648]
powerFloat_007b4e4f:
    FMUL ST(3), ST(0)
powerFloat_007b4e51:
    FXCH ST(3)
powerFloat_007b4e53:
    FADD qword ptr [powerFloatMathTable + 0x658]
powerFloat_007b4e59:
    FMUL st(0), ST(3)
powerFloat_007b4e5b:
    FADD qword ptr [powerFloatMathTable + 0x660]
powerFloat_007b4e61:
    FMUL st(0), ST(3)
powerFloat_007b4e63:
    FMUL st(0), ST(3)
powerFloat_007b4e65:
    FADDP ST(3), ST(0)
powerFloat_007b4e67:
    FADDP ST(2), ST(0)
powerFloat_007b4e69:
    FXCH ST(1)
powerFloat_007b4e6b:
    FST qword ptr [ESP + 0x18]
powerFloat_007b4e6f:
    MOV ESI,dword ptr [ESP + 0xc]
powerFloat_007b4e73:
    MOV EAX,dword ptr [EBX]
powerFloat_007b4e75:
    MOV ECX,EAX
powerFloat_007b4e77:
    AND ECX,0x7ff00000
powerFloat_007b4e7d:
    MOV EDX,ESI
powerFloat_007b4e7f:
    AND EDX,0x7ff00000
powerFloat_007b4e85:
    LEA EDI,[EDX + ECX*0x1]
powerFloat_007b4e88:
    LEA EBX,[EDX + ECX*0x1 + 0x81cfffff]
powerFloat_007b4e8f:
    CMP EBX,0x21fffff
powerFloat_007b4e95:
    JBE powerFloat_007b4f21
powerFloat_007b4e9b:
    XOR EAX,ESI
powerFloat_007b4e9d:
    SHR EAX,0x1f
powerFloat_007b4ea0:
    CMP EDI,0x80500000
powerFloat_007b4ea6:
    JBE powerFloat_007b4ef7
powerFloat_007b4ea8:
    FSTP ST(0)
powerFloat_007b4eaa:
    MOV EDX,dword ptr [ESP + 0x44]
powerFloat_007b4eae:
    FSTP qword ptr [ESP]
powerFloat_007b4eb1:
    ADD EDX,EDX
powerFloat_007b4eb3:
    MOV dword ptr [ESP + 0x44],EDX
powerFloat_007b4eb7:
    TEST EAX,EAX
powerFloat_007b4eb9:
    JNZ powerFloat_007b518a
powerFloat_007b4ebf:
    MOV EAX,EDX
powerFloat_007b4ec1:
    FLD dword ptr [EAX*0x2 + powerFloatMathTable + 0x708]
powerFloat_007b4ec8:
    FMUL dword ptr [powerFloatMathTable + 0x6dc]
powerFloat_007b4ece:
    FSTP dword ptr [ESP + 0x28]
powerFloat_007b4ed2:
    LEA EBX,[EBP + 0x8]
powerFloat_007b4ed5:
    LEA ECX,[EBP + 0xc]
powerFloat_007b4ed8:
    LEA EDX,[ESP + 0x28]
powerFloat_007b4edc:
    PUSH 0x1e
powerFloat_007b4ede:
    PUSH EDX
powerFloat_007b4edf:
    PUSH ECX
powerFloat_007b4ee0:
    PUSH EBX
powerFloat_007b4ee1:
    CALL nativeFloatMathError
powerFloat_007b4ee6:
    ADD ESP,0x10
powerFloat_007b4ee9:
    FLD dword ptr [ESP + 0x28]
powerFloat_007b4eed:
    ADD ESP,0x54
powerFloat_007b4ef0:
    POP EBX
powerFloat_007b4ef1:
    POP ESI
powerFloat_007b4ef2:
    POP EDI
powerFloat_007b4ef3:
    MOV ESP,EBP
powerFloat_007b4ef5:
    POP EBP
powerFloat_007b4ef6:
    RET
powerFloat_007b4ef7:
    CMP EDI,0x7e300000
powerFloat_007b4efd:
    JC powerFloat_007b4f06
powerFloat_007b4eff:
    FXCH ST(1)
powerFloat_007b4f01:
    FSTP qword ptr [ESP]
powerFloat_007b4f04:
    JMP powerFloat_007b4f26
powerFloat_007b4f06:
    FSTP ST(0)
powerFloat_007b4f08:
    FSTP ST(0)
powerFloat_007b4f0a:
    FLD dword ptr [powerFloatMathTable + 0x6d0]
powerFloat_007b4f10:
    FADD dword ptr [EAX*0x4 + powerFloatMathTable + 0x710]
powerFloat_007b4f17:
    ADD ESP,0x54
powerFloat_007b4f1a:
    POP EBX
powerFloat_007b4f1b:
    POP ESI
powerFloat_007b4f1c:
    POP EDI
powerFloat_007b4f1d:
    MOV ESP,EBP
powerFloat_007b4f1f:
    POP EBP
powerFloat_007b4f20:
    RET
powerFloat_007b4f21:
    FXCH ST(1)
powerFloat_007b4f23:
    FSTP qword ptr [ESP]
powerFloat_007b4f26:
    FMUL qword ptr [ESP + 0x8]
powerFloat_007b4f2a:
    FLD qword ptr [powerFloatMathTable + 0x6c0]
powerFloat_007b4f30:
    FLD qword ptr [powerFloatMathTable + 0x6b0]
powerFloat_007b4f36:
    FXCH ST(1)
powerFloat_007b4f38:
    FMUL st(0), ST(2)
powerFloat_007b4f3a:
    FADD qword ptr [powerFloatMathTable + 0x690]
powerFloat_007b4f40:
    FXCH ST(2)
powerFloat_007b4f42:
    FST qword ptr [ESP + 0x18]
powerFloat_007b4f46:
    FXCH ST(2)
powerFloat_007b4f48:
    FSTP dword ptr [ESP + 0x2c]
powerFloat_007b4f4c:
    FLD qword ptr [powerFloatMathTable + 0x6a0]
powerFloat_007b4f52:
    FLD dword ptr [ESP + 0x2c]
powerFloat_007b4f56:
    FSUB dword ptr [powerFloatMathTable + 0x6e4]
powerFloat_007b4f5c:
    FMUL qword ptr [powerFloatMathTable + 0x6c8]
powerFloat_007b4f62:
    MOV EAX,dword ptr [ESP + 0x2c]
powerFloat_007b4f66:
    FADDP ST(3), ST(0)
powerFloat_007b4f68:
    FLD ST(2)
powerFloat_007b4f6a:
    FMUL st(0), ST(0)
powerFloat_007b4f6c:
    FMUL ST(1), ST(0)
powerFloat_007b4f6e:
    FXCH ST(1)
powerFloat_007b4f70:
    FADD qword ptr [powerFloatMathTable + 0x698]
powerFloat_007b4f76:
    MOV dword ptr [ESP + 0x20],0x0
powerFloat_007b4f7e:
    FMUL st(0), ST(1)
powerFloat_007b4f80:
    FXCH ST(2)
powerFloat_007b4f82:
    FMULP ST(1), ST(0)
powerFloat_007b4f84:
    FADD qword ptr [powerFloatMathTable + 0x6a8]
powerFloat_007b4f8a:
    FMULP ST(2), ST(0)
powerFloat_007b4f8c:
    FADDP ST(1), ST(0)
powerFloat_007b4f8e:
    SHL EAX,0xa
powerFloat_007b4f91:
    SAR EAX,0xa
powerFloat_007b4f94:
    MOV EDX,EAX
powerFloat_007b4f96:
    SHL EDX,0x1a
powerFloat_007b4f99:
    SAR EDX,0x1a
powerFloat_007b4f9c:
    FLD qword ptr [EDX*0x8 + powerFloatMathTable + 0x21e0]
powerFloat_007b4fa3:
    FMUL ST(1), ST(0)
powerFloat_007b4fa5:
    SUB EAX,EDX
powerFloat_007b4fa7:
    FADDP ST(1), ST(0)
powerFloat_007b4fa9:
    SAR EAX,0x6
powerFloat_007b4fac:
    ADD EAX,0x3ff
powerFloat_007b4fb1:
    SHL EAX,0x14
powerFloat_007b4fb4:
    MOV dword ptr [ESP + 0x24],EAX
powerFloat_007b4fb8:
    FMUL qword ptr [ESP + 0x20]
powerFloat_007b4fbc:
    FST qword ptr [ESP + 0x10]
powerFloat_007b4fc0:
    MOV ECX,dword ptr [ESP + 0x14]
powerFloat_007b4fc4:
    CMP ECX,0x36900000
powerFloat_007b4fca:
    JL powerFloat_007b51f2
powerFloat_007b4fd0:
    MOV EDX,dword ptr [ESP + 0x10]
powerFloat_007b4fd4:
    MOV EAX,dword ptr [ESP + 0x14]
powerFloat_007b4fd8:
    SUB EDX,dword ptr [powerFloatMathTable + 0x718]
powerFloat_007b4fde:
    SBB EAX,dword ptr [powerFloatMathTable + 0x71c]
powerFloat_007b4fe4:
    JL powerFloat_007b4fee
powerFloat_007b4fe6:
    OR EDX,EAX
powerFloat_007b4fe8:
    JNZ powerFloat_007b51b9
powerFloat_007b4fee:
    MOV EAX,dword ptr [ESP + 0x44]
powerFloat_007b4ff2:
    TEST EAX,EAX
powerFloat_007b4ff4:
    JZ powerFloat_007b4ff8
powerFloat_007b4ff6:
    FCHS
powerFloat_007b4ff8:
    ADD ESP,0x54
powerFloat_007b4ffb:
    POP EBX
powerFloat_007b4ffc:
    POP ESI
powerFloat_007b4ffd:
    POP EDI
powerFloat_007b4ffe:
    MOV ESP,EBP
powerFloat_007b5000:
    POP EBP
powerFloat_007b5001:
    RET
powerFloat_007b5002:
    FLD dword ptr [powerFloatMathTable + 0x6d0]
powerFloat_007b5008:
    ADD ESP,0x54
powerFloat_007b500b:
    POP EBX
powerFloat_007b500c:
    POP ESI
powerFloat_007b500d:
    POP EDI
powerFloat_007b500e:
    MOV ESP,EBP
powerFloat_007b5010:
    POP EBP
powerFloat_007b5011:
    RET
powerFloat_007b5012:
    FLD dword ptr [powerFloatMathTable + 0x6d0]
powerFloat_007b5018:
    FDIV dword ptr [powerFloatMathTable + 0x6d4]
powerFloat_007b501e:
    FSTP dword ptr [ESP + 0x28]
powerFloat_007b5022:
    LEA ECX,[ESP]
powerFloat_007b5025:
    LEA EDX,[ESP + 0x8]
powerFloat_007b5029:
    LEA EAX,[ESP + 0x28]
powerFloat_007b502d:
    PUSH 0x21
powerFloat_007b502f:
    PUSH EAX
powerFloat_007b5030:
    PUSH EDX
powerFloat_007b5031:
    PUSH ECX
powerFloat_007b5032:
    CALL nativeFloatMathError
powerFloat_007b5037:
    FLD dword ptr [ESP + 0x38]
powerFloat_007b503b:
    ADD ESP,0x64
powerFloat_007b503e:
    POP EBX
powerFloat_007b503f:
    POP ESI
powerFloat_007b5040:
    POP EDI
powerFloat_007b5041:
    MOV ESP,EBP
powerFloat_007b5043:
    POP EBP
powerFloat_007b5044:
    RET
powerFloat_007b5045:
    MOV EAX,dword ptr [ESP + 0x44]
powerFloat_007b5049:
    FLD dword ptr [EAX*0x4 + powerFloatMathTable + 0x6f8]
powerFloat_007b5050:
    FDIV dword ptr [powerFloatMathTable + 0x6d4]
powerFloat_007b5056:
    FSTP dword ptr [ESP + 0x28]
powerFloat_007b505a:
    LEA EBX,[EBP + 0x8]
powerFloat_007b505d:
    LEA ECX,[EBP + 0xc]
powerFloat_007b5060:
    LEA EDX,[ESP + 0x28]
powerFloat_007b5064:
    PUSH 0x21
powerFloat_007b5066:
    PUSH EDX
powerFloat_007b5067:
    PUSH ECX
powerFloat_007b5068:
    PUSH EBX
powerFloat_007b5069:
    CALL nativeFloatMathError
powerFloat_007b506e:
    FLD dword ptr [ESP + 0x38]
powerFloat_007b5072:
    ADD ESP,0x64
powerFloat_007b5075:
    POP EBX
powerFloat_007b5076:
    POP ESI
powerFloat_007b5077:
    POP EDI
powerFloat_007b5078:
    MOV ESP,EBP
powerFloat_007b507a:
    POP EBP
powerFloat_007b507b:
    RET
powerFloat_007b507c:
    FLD dword ptr [powerFloatMathTable + 0x6d4]
powerFloat_007b5082:
    FMUL dword ptr [powerFloatMathTable + 0x6d8]
powerFloat_007b5088:
    FSTP dword ptr [ESP + 0x28]
powerFloat_007b508c:
    LEA ECX,[EBP + 0x8]
powerFloat_007b508f:
    LEA EDX,[EBP + 0xc]
powerFloat_007b5092:
    LEA EAX,[ESP + 0x28]
powerFloat_007b5096:
    PUSH 0x22
powerFloat_007b5098:
    PUSH EAX
powerFloat_007b5099:
    PUSH EDX
powerFloat_007b509a:
    PUSH ECX
powerFloat_007b509b:
    CALL nativeFloatMathError
powerFloat_007b50a0:
    FLD dword ptr [ESP + 0x38]
powerFloat_007b50a4:
    ADD ESP,0x64
powerFloat_007b50a7:
    POP EBX
powerFloat_007b50a8:
    POP ESI
powerFloat_007b50a9:
    POP EDI
powerFloat_007b50aa:
    MOV ESP,EBP
powerFloat_007b50ac:
    POP EBP
powerFloat_007b50ad:
    RET
powerFloat_007b50ae:
    FSTP ST(1)
powerFloat_007b50b0:
    MOV EAX,dword ptr [ESP + 0x48]
powerFloat_007b50b4:
    TEST EAX,EAX
powerFloat_007b50b6:
    JZ powerFloat_007b50c0
powerFloat_007b50b8:
    FLD qword ptr [powerFloatMathTable + 0x648]
powerFloat_007b50be:
    FDIVRP ST(1), ST(0)
powerFloat_007b50c0:
    MOV EAX,dword ptr [ESP + 0x44]
powerFloat_007b50c4:
    FMUL dword ptr [EAX*0x4 + powerFloatMathTable + 0x6f8]
powerFloat_007b50cb:
    FST dword ptr [ESP + 0x28]
powerFloat_007b50cf:
    MOV EAX,dword ptr [ESP + 0x28]
powerFloat_007b50d3:
    FST dword ptr [ESP + 0x2c]
powerFloat_007b50d7:
    AND EAX,0x7fffffff
powerFloat_007b50dc:
    LEA EDX,[EAX + 0xff7fffff]
powerFloat_007b50e2:
    CMP EDX,0x7effffff
powerFloat_007b50e8:
    JC powerFloat_007b5141
powerFloat_007b50ea:
    FSTP qword ptr [ESP + 0x10]
powerFloat_007b50ee:
    FSTP qword ptr [ESP]
powerFloat_007b50f1:
    CMP EAX,0x7f800000
powerFloat_007b50f6:
    JNC powerFloat_007b5153
powerFloat_007b50f8:
    TEST EAX,EAX
powerFloat_007b50fa:
    JZ powerFloat_007b5109
powerFloat_007b50fc:
    FLD dword ptr [ESP + 0x2c]
powerFloat_007b5100:
    FCOMP qword ptr [ESP + 0x10]
powerFloat_007b5104:
    FNSTSW AX
powerFloat_007b5106:
    SAHF
powerFloat_007b5107:
    JZ powerFloat_007b5145
powerFloat_007b5109:
    MOV EAX,dword ptr [ESP + 0x44]
powerFloat_007b510d:
    FLD dword ptr [EAX*0x4 + powerFloatMathTable + 0x710]
powerFloat_007b5114:
    FMUL dword ptr [powerFloatMathTable + 0x6e0]
powerFloat_007b511a:
    FSTP dword ptr [ESP + 0x2c]
powerFloat_007b511e:
    LEA EBX,[ESP]
powerFloat_007b5121:
    LEA ECX,[ESP + 0x8]
powerFloat_007b5125:
    LEA EDX,[ESP + 0x28]
powerFloat_007b5129:
    PUSH 0x1f
powerFloat_007b512b:
    PUSH EDX
powerFloat_007b512c:
    PUSH ECX
powerFloat_007b512d:
    PUSH EBX
powerFloat_007b512e:
    CALL nativeFloatMathError
powerFloat_007b5133:
    FLD dword ptr [ESP + 0x38]
powerFloat_007b5137:
    ADD ESP,0x64
powerFloat_007b513a:
    POP EBX
powerFloat_007b513b:
    POP ESI
powerFloat_007b513c:
    POP EDI
powerFloat_007b513d:
    MOV ESP,EBP
powerFloat_007b513f:
    POP EBP
powerFloat_007b5140:
    RET
powerFloat_007b5141:
    FSTP ST(0)
powerFloat_007b5143:
    FSTP ST(0)
powerFloat_007b5145:
    FLD dword ptr [ESP + 0x28]
powerFloat_007b5149:
    ADD ESP,0x54
powerFloat_007b514c:
    POP EBX
powerFloat_007b514d:
    POP ESI
powerFloat_007b514e:
    POP EDI
powerFloat_007b514f:
    MOV ESP,EBP
powerFloat_007b5151:
    POP EBP
powerFloat_007b5152:
    RET
powerFloat_007b5153:
    MOV EAX,dword ptr [ESP + 0x44]
powerFloat_007b5157:
    FLD dword ptr [EAX*0x4 + powerFloatMathTable + 0x708]
powerFloat_007b515e:
    FMUL dword ptr [powerFloatMathTable + 0x6dc]
powerFloat_007b5164:
    FSTP dword ptr [ESP + 0x28]
powerFloat_007b5168:
    LEA EBX,[EBP + 0x8]
powerFloat_007b516b:
    LEA ECX,[EBP + 0xc]
powerFloat_007b516e:
    LEA EDX,[ESP + 0x28]
powerFloat_007b5172:
    PUSH 0x1e
powerFloat_007b5174:
    PUSH EDX
powerFloat_007b5175:
    PUSH ECX
powerFloat_007b5176:
    PUSH EBX
powerFloat_007b5177:
    CALL nativeFloatMathError
powerFloat_007b517c:
    FLD dword ptr [ESP + 0x38]
powerFloat_007b5180:
    ADD ESP,0x64
powerFloat_007b5183:
    POP EBX
powerFloat_007b5184:
    POP ESI
powerFloat_007b5185:
    POP EDI
powerFloat_007b5186:
    MOV ESP,EBP
powerFloat_007b5188:
    POP EBP
powerFloat_007b5189:
    RET
powerFloat_007b518a:
    MOV EAX,EDX
powerFloat_007b518c:
    FLD dword ptr [EAX*0x2 + powerFloatMathTable + 0x710]
powerFloat_007b5193:
    FMUL dword ptr [powerFloatMathTable + 0x6e0]
powerFloat_007b5199:
    FSTP dword ptr [ESP + 0x28]
powerFloat_007b519d:
    LEA EBX,[EBP + 0x8]
powerFloat_007b51a0:
    LEA ECX,[EBP + 0xc]
powerFloat_007b51a3:
    LEA EDX,[ESP + 0x28]
powerFloat_007b51a7:
    PUSH 0x1f
powerFloat_007b51a9:
    PUSH EDX
powerFloat_007b51aa:
    PUSH ECX
powerFloat_007b51ab:
    PUSH EBX
powerFloat_007b51ac:
    CALL nativeFloatMathError
powerFloat_007b51b1:
    ADD ESP,0x10
powerFloat_007b51b4:
    JMP powerFloat_007b4ee9
powerFloat_007b51b9:
    FSTP ST(0)
powerFloat_007b51bb:
    MOV EAX,dword ptr [ESP + 0x44]
powerFloat_007b51bf:
    FLD dword ptr [EAX*0x4 + powerFloatMathTable + 0x708]
powerFloat_007b51c6:
    FMUL dword ptr [powerFloatMathTable + 0x6dc]
powerFloat_007b51cc:
    FSTP dword ptr [ESP + 0x28]
powerFloat_007b51d0:
    LEA EBX,[EBP + 0x8]
powerFloat_007b51d3:
    LEA ECX,[EBP + 0xc]
powerFloat_007b51d6:
    LEA EDX,[ESP + 0x28]
powerFloat_007b51da:
    PUSH 0x1e
powerFloat_007b51dc:
    PUSH EDX
powerFloat_007b51dd:
    PUSH ECX
powerFloat_007b51de:
    PUSH EBX
powerFloat_007b51df:
    CALL nativeFloatMathError
powerFloat_007b51e4:
    FLD dword ptr [ESP + 0x38]
powerFloat_007b51e8:
    ADD ESP,0x64
powerFloat_007b51eb:
    POP EBX
powerFloat_007b51ec:
    POP ESI
powerFloat_007b51ed:
    POP EDI
powerFloat_007b51ee:
    MOV ESP,EBP
powerFloat_007b51f0:
    POP EBP
powerFloat_007b51f1:
    RET
powerFloat_007b51f2:
    FSTP ST(0)
powerFloat_007b51f4:
    MOV EAX,dword ptr [ESP + 0x44]
powerFloat_007b51f8:
    FLD dword ptr [EAX*0x4 + powerFloatMathTable + 0x710]
powerFloat_007b51ff:
    FMUL dword ptr [powerFloatMathTable + 0x6e0]
powerFloat_007b5205:
    FSTP dword ptr [ESP + 0x28]
powerFloat_007b5209:
    LEA EBX,[EBP + 0x8]
powerFloat_007b520c:
    LEA ECX,[EBP + 0xc]
powerFloat_007b520f:
    LEA EDX,[ESP + 0x28]
powerFloat_007b5213:
    PUSH 0x1f
powerFloat_007b5215:
    PUSH EDX
powerFloat_007b5216:
    PUSH ECX
powerFloat_007b5217:
    PUSH EBX
powerFloat_007b5218:
    CALL nativeFloatMathError
powerFloat_007b521d:
    FLD dword ptr [ESP + 0x38]
powerFloat_007b5221:
    ADD ESP,0x64
powerFloat_007b5224:
    POP EBX
powerFloat_007b5225:
    POP ESI
powerFloat_007b5226:
    POP EDI
powerFloat_007b5227:
    MOV ESP,EBP
powerFloat_007b5229:
    POP EBP
powerFloat_007b522a:
    RET
