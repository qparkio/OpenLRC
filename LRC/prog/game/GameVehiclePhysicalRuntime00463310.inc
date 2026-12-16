//Complete original00463310; recovery\native\output\garage_physical_runtime_tails\function_00463310.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00463310:
    PUSH EDI
physicalRuntime_00463311:
    PUSH ESI
physicalRuntime_00463312:
    PUSH EBP
physicalRuntime_00463313:
    PUSH EBX
physicalRuntime_00463314:
    SUB ESP,0x30
physicalRuntime_00463317:
    MOV EDI,ECX
physicalRuntime_00463319:
    MOV ESI,dword ptr [ESP + 0x44]
physicalRuntime_0046331d:
    MOV EBX,dword ptr [ESP + 0x48]
physicalRuntime_00463321:
    MOV ECX,dword ptr [ESI + 0x3c]
physicalRuntime_00463324:
    CALL physicalRuntimeDependency006b7d24
physicalRuntime_00463329:
    MOV EBP,EAX
physicalRuntime_0046332b:
    MOV ECX,dword ptr [EDI + 0x4]
physicalRuntime_0046332e:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00463330:
    PUSH 0x10000001
physicalRuntime_00463335:
    CALL dword ptr [EDX + 0x78]
physicalRuntime_00463338:
    MOVZX EAX,AL
physicalRuntime_0046333b:
    TEST EAX,EAX
physicalRuntime_0046333d:
    JZ physicalRuntime_0046335a
physicalRuntime_0046333f:
    MOV EDX,dword ptr [EDI + 0x4]
physicalRuntime_00463342:
    FLD dword ptr [EDX + 0x848]
physicalRuntime_00463348:
    FCOMP dword ptr [physicalRuntimeConstant008fa6e4]
physicalRuntime_0046334e:
    FNSTSW AX
physicalRuntime_00463350:
    SAHF
physicalRuntime_00463351:
    JBE physicalRuntime_0046335a
physicalRuntime_00463353:
    MOV ECX,0x1
physicalRuntime_00463358:
    JMP physicalRuntime_0046335c
physicalRuntime_0046335a:
    XOR ECX,ECX
physicalRuntime_0046335c:
    XOR EAX,EAX
physicalRuntime_0046335e:
    MOV EDX,dword ptr [EBP + 0x10]
physicalRuntime_00463361:
    MOV dword ptr [ESP],ECX
physicalRuntime_00463364:
    MOV dword ptr [ESP + 0x18],EBP
physicalRuntime_00463368:
    MOV dword ptr [ESP + 0xc],EDI
physicalRuntime_0046336c:
    MOV EBP,EBX
physicalRuntime_0046336e:
    MOV EBX,EAX
physicalRuntime_00463370:
    CMP EBX,EDX
physicalRuntime_00463372:
    JGE physicalRuntime_0046372b
physicalRuntime_00463378:
    CMP EBP,-0x1
physicalRuntime_0046337b:
    JZ physicalRuntime_00463719
physicalRuntime_00463381:
    MOV ECX,dword ptr [ESP + 0x18]
physicalRuntime_00463385:
    MOV ESI,dword ptr [ECX + 0x14]
physicalRuntime_00463388:
    MOV ESI,dword ptr [ESI + EBX*0x4]
physicalRuntime_0046338b:
    MOV EDI,dword ptr [ESI + 0x10]
physicalRuntime_0046338e:
    CMP EBP,EDI
physicalRuntime_00463390:
    JNZ physicalRuntime_00463431
physicalRuntime_00463396:
    CMP EDI,0x1
physicalRuntime_00463399:
    JZ physicalRuntime_004634f4
physicalRuntime_0046339f:
    CMP EDI,0x3
physicalRuntime_004633a2:
    JZ physicalRuntime_004634d6
physicalRuntime_004633a8:
    CMP EDI,0x2
physicalRuntime_004633ab:
    JZ physicalRuntime_004633c2
physicalRuntime_004633ad:
    CMP EDI,0x4
physicalRuntime_004633b0:
    JNZ physicalRuntime_00463431
physicalRuntime_004633b6:
    MOV EDI,dword ptr [ESP + 0x44]
physicalRuntime_004633ba:
    CMP dword ptr [EDI + 0x44],0x0
physicalRuntime_004633be:
    JL physicalRuntime_00463437
physicalRuntime_004633c0:
    JMP physicalRuntime_00463431
physicalRuntime_004633c2:
    MOV EDI,dword ptr [ESP]
physicalRuntime_004633c5:
    TEST EDI,EDI
physicalRuntime_004633c7:
    JNZ physicalRuntime_00463431
physicalRuntime_004633c9:
    ADD ESI,0x14
physicalRuntime_004633cc:
    MOV EDX,dword ptr [ESP + 0x44]
physicalRuntime_004633d0:
    MOV ECX,ESI
physicalRuntime_004633d2:
    FLD dword ptr [EDX + 0x18]
physicalRuntime_004633d5:
    FMUL st(0), ST(0)
physicalRuntime_004633d7:
    FLD dword ptr [EDX + 0x1c]
physicalRuntime_004633da:
    FMUL st(0), ST(0)
physicalRuntime_004633dc:
    FADDP ST(1), ST(0)
physicalRuntime_004633de:
    FLD dword ptr [EDX + 0x20]
physicalRuntime_004633e1:
    FMUL st(0), ST(0)
physicalRuntime_004633e3:
    FADDP ST(1), ST(0)
physicalRuntime_004633e5:
    FSQRT
physicalRuntime_004633e7:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004633eb:
    PUSH 0x0
physicalRuntime_004633ed:
    PUSH 0x20776f70
physicalRuntime_004633f2:
    CALL Native006e5b78
physicalRuntime_004633f7:
    ADD ESP,-0xc
physicalRuntime_004633fa:
    MOV ECX,dword ptr [ESP + 0x50]
physicalRuntime_004633fe:
    LEA EDX,[ECX + 0xc]
physicalRuntime_00463401:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00463405:
    FMULP ST(1), ST(0)
physicalRuntime_00463407:
    MOV EDI,dword ptr [ESP + 0x18]
physicalRuntime_0046340b:
    FSTP dword ptr [ESP]
physicalRuntime_0046340e:
    MOV ESI,dword ptr [EDI + 0x4]
physicalRuntime_00463411:
    ADD ESI,0x168
physicalRuntime_00463417:
    MOV dword ptr [ESP + 0x4],ESI
physicalRuntime_0046341b:
    LEA ESI,[EDI + 0x84]
physicalRuntime_00463421:
    MOV dword ptr [ESP + 0x8],ESI
physicalRuntime_00463425:
    CALL physicalRuntimeDependency00417f44
physicalRuntime_0046342a:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_0046342e:
    MOV EDX,dword ptr [EDX + 0x10]
physicalRuntime_00463431:
    INC EBX
physicalRuntime_00463432:
    JMP physicalRuntime_00463370
physicalRuntime_00463437:
    MOV EDI,dword ptr [ESP + 0xc]
physicalRuntime_0046343b:
    CMP dword ptr [EDI + 0x58],0x0
physicalRuntime_0046343f:
    JZ physicalRuntime_00463431
physicalRuntime_00463441:
    MOV EDI,dword ptr [ESP]
physicalRuntime_00463444:
    TEST EDI,EDI
physicalRuntime_00463446:
    JNZ physicalRuntime_00463431
physicalRuntime_00463448:
    ADD ESI,0x14
physicalRuntime_0046344b:
    MOV ECX,ESI
physicalRuntime_0046344d:
    PUSH 0x0
physicalRuntime_0046344f:
    PUSH 0x6d726673
physicalRuntime_00463454:
    CALL Native006e5bc8
physicalRuntime_00463459:
    MOV EDX,dword ptr [ESP + 0xc]
physicalRuntime_0046345d:
    MOV EDI,dword ptr [EDX + 0x58]
physicalRuntime_00463460:
    MOV ECX,ESI
physicalRuntime_00463462:
    MOV dword ptr [EDI + 0x50],EAX
physicalRuntime_00463465:
    PUSH 0x0
physicalRuntime_00463467:
    PUSH 0x6d726665
physicalRuntime_0046346c:
    CALL Native006e5bc8
physicalRuntime_00463471:
    MOV EDX,dword ptr [ESP + 0xc]
physicalRuntime_00463475:
    MOV ESI,dword ptr [EDX + 0x58]
physicalRuntime_00463478:
    MOV ECX,dword ptr [ESP + 0x44]
physicalRuntime_0046347c:
    MOV dword ptr [ESI + 0x54],EAX
physicalRuntime_0046347f:
    MOV EDI,dword ptr [EDX + 0x5c]
physicalRuntime_00463482:
    MOV EAX,dword ptr [EDX + 0x4]
physicalRuntime_00463485:
    FLD dword ptr [ECX + 0x18]
physicalRuntime_00463488:
    FMUL st(0), ST(0)
physicalRuntime_0046348a:
    ADD ESP,-0x18
physicalRuntime_0046348d:
    FLD dword ptr [ECX + 0x1c]
physicalRuntime_00463490:
    FMUL st(0), ST(0)
physicalRuntime_00463492:
    FADDP ST(1), ST(0)
physicalRuntime_00463494:
    FLD dword ptr [ECX + 0x20]
physicalRuntime_00463497:
    FMUL st(0), ST(0)
physicalRuntime_00463499:
    FADDP ST(1), ST(0)
physicalRuntime_0046349b:
    FSQRT
physicalRuntime_0046349d:
    MOV dword ptr [ESP],EDI
physicalRuntime_004634a0:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004634a4:
    MOV dword ptr [ESP + 0x8],ECX
physicalRuntime_004634a8:
    LEA ECX,[ECX + 0xc]
physicalRuntime_004634ab:
    MOV dword ptr [ESP + 0xc],ECX
physicalRuntime_004634af:
    LEA ECX,[EAX + 0x168]
physicalRuntime_004634b5:
    ADD EAX,0x158
physicalRuntime_004634ba:
    MOV dword ptr [ESP + 0x10],ECX
physicalRuntime_004634be:
    MOV ECX,dword ptr [EDX + 0x58]
physicalRuntime_004634c1:
    MOV dword ptr [ESP + 0x14],EAX
physicalRuntime_004634c5:
    CALL physicalRuntimeDependency00463bb4
physicalRuntime_004634ca:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_004634ce:
    MOV EDX,dword ptr [EDX + 0x10]
physicalRuntime_004634d1:
    JMP physicalRuntime_00463431
physicalRuntime_004634d6:
    ADD ESI,0x14
physicalRuntime_004634d9:
    PUSH ESI
physicalRuntime_004634da:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_004634de:
    PUSH EDX
physicalRuntime_004634df:
    MOV ECX,dword ptr [ESP + 0x14]
physicalRuntime_004634e3:
    CALL Native00463738
physicalRuntime_004634e8:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_004634ec:
    MOV EDX,dword ptr [EDX + 0x10]
physicalRuntime_004634ef:
    JMP physicalRuntime_00463431
physicalRuntime_004634f4:
    ADD ESI,0x14
physicalRuntime_004634f7:
    MOV EDI,dword ptr [ESP + 0xc]
physicalRuntime_004634fb:
    MOV ECX,dword ptr [EDI + 0x60]
physicalRuntime_004634fe:
    TEST ECX,ECX
physicalRuntime_00463500:
    JZ physicalRuntime_00463431
physicalRuntime_00463506:
    MOV EDI,dword ptr [EDI + 0x4]
physicalRuntime_00463509:
    CMP dword ptr [EDI + 0x230],0x0
physicalRuntime_00463510:
    JZ physicalRuntime_00463431
physicalRuntime_00463516:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00463518:
    PUSH 0x0
physicalRuntime_0046351a:
    CALL dword ptr [EDX + 0x50]
physicalRuntime_0046351d:
    MOV dword ptr [ESP + 0x14],EAX
physicalRuntime_00463521:
    MOV EDX,EAX
physicalRuntime_00463523:
    TEST EDX,EDX
physicalRuntime_00463525:
    JZ physicalRuntime_004636f1
physicalRuntime_0046352b:
    PUSH 0x0
physicalRuntime_0046352d:
    MOV ECX,ESI
physicalRuntime_0046352f:
    PUSH 0x20776f70
physicalRuntime_00463534:
    CALL Native006e5b78
physicalRuntime_00463539:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0046353d:
    MOV EDX,dword ptr [ESP + 0x44]
physicalRuntime_00463541:
    FLD dword ptr [EDX + 0x18]
physicalRuntime_00463544:
    FLD dword ptr [EDX + 0x1c]
physicalRuntime_00463547:
    FXCH ST(1)
physicalRuntime_00463549:
    FMUL st(0), ST(0)
physicalRuntime_0046354b:
    FXCH ST(1)
physicalRuntime_0046354d:
    FMUL st(0), ST(0)
physicalRuntime_0046354f:
    FLD dword ptr [EDX + 0x20]
physicalRuntime_00463552:
    FXCH ST(1)
physicalRuntime_00463554:
    FADDP ST(2), ST(0)
physicalRuntime_00463556:
    FMUL st(0), ST(0)
physicalRuntime_00463558:
    FADDP ST(1), ST(0)
physicalRuntime_0046355a:
    FST dword ptr [ESP + 0x4]
physicalRuntime_0046355e:
    FLD dword ptr [physicalRuntimeConstant008fa6e4]
physicalRuntime_00463564:
    FXCH ST(1)
physicalRuntime_00463566:
    FCOMP ST(1)
physicalRuntime_00463568:
    FNSTSW AX
physicalRuntime_0046356a:
    SAHF
physicalRuntime_0046356b:
    JZ physicalRuntime_0046370b
physicalRuntime_00463571:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_00463575:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a84c]
    FCOMP dword ptr [EDX]
    POP EDX
physicalRuntime_0046357b:
    FNSTSW AX
physicalRuntime_0046357d:
    SAHF
physicalRuntime_0046357e:
    JC physicalRuntime_004635a1
physicalRuntime_00463580:
    FSTP ST(0)
physicalRuntime_00463582:
    XOR EDX,EDX
physicalRuntime_00463584:
    MOV ECX,ESI
physicalRuntime_00463586:
    PUSH EDX
physicalRuntime_00463587:
    PUSH 0x776f7073
physicalRuntime_0046358c:
    CALL Native006e5b78
physicalRuntime_00463591:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00463595:
    FADDP ST(1), ST(0)
physicalRuntime_00463597:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0046359b:
    FLD dword ptr [physicalRuntimeConstant008fa6e4]
physicalRuntime_004635a1:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004635a5:
    FCOMP ST(1)
physicalRuntime_004635a7:
    FNSTSW AX
physicalRuntime_004635a9:
    SAHF
physicalRuntime_004635aa:
    JZ physicalRuntime_004636fd
physicalRuntime_004635b0:
    MOV EDX,dword ptr [ESP + 0x44]
physicalRuntime_004635b4:
    MOV EDI,dword ptr [EDX + 0x44]
physicalRuntime_004635b7:
    TEST EDI,EDI
physicalRuntime_004635b9:
    JL physicalRuntime_004635f5
physicalRuntime_004635bb:
    MOV EDX,dword ptr [ESP + 0xc]
physicalRuntime_004635bf:
    MOV EDX,dword ptr [EDX + 0x4]
physicalRuntime_004635c2:
    LEA EDI,[EDI + EDI*0x4]
physicalRuntime_004635c5:
    ADD EDI,EDI
physicalRuntime_004635c7:
    ADD EDI,EDI
physicalRuntime_004635c9:
    LEA EAX,[EDI + EDI*0x1]
physicalRuntime_004635cc:
    ADD EAX,EAX
physicalRuntime_004635ce:
    ADD EAX,EAX
physicalRuntime_004635d0:
    ADD EAX,EAX
physicalRuntime_004635d2:
    SUB EAX,EDI
physicalRuntime_004635d4:
    MOV ECX,dword ptr [EDX + 0x4bc]
physicalRuntime_004635da:
    MOV EDX,dword ptr [EAX + ECX*0x1 + 0x118]
physicalRuntime_004635e1:
    MOV EDI,dword ptr [EAX + ECX*0x1 + 0x11c]
physicalRuntime_004635e8:
    MOV dword ptr [ESP + 0x8],EDI
physicalRuntime_004635ec:
    FSTP dword ptr [EAX + ECX*0x1 + 0x11c]
physicalRuntime_004635f3:
    JMP physicalRuntime_0046360e
physicalRuntime_004635f5:
    XOR EDX,EDX
physicalRuntime_004635f7:
    MOV EDI,dword ptr [ESP + 0xc]
physicalRuntime_004635fb:
    MOV EAX,dword ptr [EDI + 0x4]
physicalRuntime_004635fe:
    MOV EDI,dword ptr [EAX + 0x484]
physicalRuntime_00463604:
    MOV dword ptr [ESP + 0x8],EDI
physicalRuntime_00463608:
    FSTP dword ptr [EAX + 0x484]
physicalRuntime_0046360e:
    MOV ECX,dword ptr [ESP + 0x14]
physicalRuntime_00463612:
    MOV EDI,dword ptr [ECX]
physicalRuntime_00463614:
    PUSH EDX
physicalRuntime_00463615:
    PUSH 0x64696863
physicalRuntime_0046361a:
    CALL dword ptr [EDI + 0x44]
physicalRuntime_0046361d:
    MOV ECX,dword ptr [ESP + 0x14]
physicalRuntime_00463621:
    MOV EDI,dword ptr [ECX]
physicalRuntime_00463623:
    MOV EDX,dword ptr [ESP + 0x8]
physicalRuntime_00463627:
    PUSH EDX
physicalRuntime_00463628:
    PUSH 0x74736464
physicalRuntime_0046362d:
    CALL dword ptr [EDI + 0x48]
physicalRuntime_00463630:
    MOV ECX,dword ptr [ESP + 0x14]
physicalRuntime_00463634:
    MOV EDI,dword ptr [ECX]
physicalRuntime_00463636:
    MOV EDX,dword ptr [ESP + 0x44]
physicalRuntime_0046363a:
    PUSH EDX
physicalRuntime_0046363b:
    PUSH 0x20736f70
physicalRuntime_00463640:
    CALL dword ptr [EDI + 0x50]
physicalRuntime_00463643:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_00463647:
    FSQRT
physicalRuntime_00463649:
    MOV EDX,dword ptr [ESP + 0x44]
physicalRuntime_0046364d:
    FLD dword ptr [EDX + 0x18]
physicalRuntime_00463650:
    FDIV st(0), ST(1)
physicalRuntime_00463652:
    MOV ECX,dword ptr [ESP + 0x14]
physicalRuntime_00463656:
    FLD dword ptr [EDX + 0x1c]
physicalRuntime_00463659:
    FDIV st(0), ST(2)
physicalRuntime_0046365b:
    LEA EDI,[ESP + 0x1c]
physicalRuntime_0046365f:
    FLD dword ptr [EDX + 0x20]
physicalRuntime_00463662:
    FDIVRP ST(3), ST(0)
physicalRuntime_00463664:
    FXCH ST(1)
physicalRuntime_00463666:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_0046366a:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0046366e:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_00463672:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00463674:
    PUSH EDI
physicalRuntime_00463675:
    PUSH 0x206d726e
physicalRuntime_0046367a:
    CALL dword ptr [EDX + 0x50]
physicalRuntime_0046367d:
    MOV EDX,0xff
physicalRuntime_00463682:
    LEA EDI,[ESP + 0x28]
physicalRuntime_00463686:
    MOV ECX,ESI
physicalRuntime_00463688:
    MOV byte ptr [ESP + 0x2c],DL
physicalRuntime_0046368c:
    MOV byte ptr [ESP + 0x2d],DL
physicalRuntime_00463690:
    MOV byte ptr [ESP + 0x2e],DL
physicalRuntime_00463694:
    MOV byte ptr [ESP + 0x2f],DL
physicalRuntime_00463698:
    PUSH dword ptr [ESP + 0x2c]
physicalRuntime_0046369c:
    PUSH 0x206c6f63
physicalRuntime_004636a1:
    PUSH EDI
physicalRuntime_004636a2:
    CALL Native006e5c18
physicalRuntime_004636a7:
    MOV ECX,dword ptr [ESP + 0x14]
physicalRuntime_004636ab:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004636ad:
    PUSH dword ptr [ESP + 0x28]
physicalRuntime_004636b1:
    PUSH 0x206c6f63
physicalRuntime_004636b6:
    CALL dword ptr [EDX + 0x60]
physicalRuntime_004636b9:
    MOV ECX,dword ptr [ESP + 0x14]
physicalRuntime_004636bd:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004636bf:
    ADD ESP,-0x8
physicalRuntime_004636c2:
    MOV dword ptr [ESP],0x20776f70
physicalRuntime_004636c9:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004636cd:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004636d1:
    CALL dword ptr [EDX + 0x48]
physicalRuntime_004636d4:
    MOV EDX,dword ptr [ESP + 0xc]
physicalRuntime_004636d8:
    MOV ECX,dword ptr [EDX + 0x60]
physicalRuntime_004636db:
    MOV EDI,dword ptr [ECX]
physicalRuntime_004636dd:
    MOV ESI,dword ptr [ESP + 0x14]
physicalRuntime_004636e1:
    PUSH ESI
physicalRuntime_004636e2:
    CALL dword ptr [EDI + 0x54]
physicalRuntime_004636e5:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_004636e9:
    MOV EDX,dword ptr [EDX + 0x10]
physicalRuntime_004636ec:
    JMP physicalRuntime_00463431
physicalRuntime_004636f1:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_004636f5:
    MOV EDX,dword ptr [EDX + 0x10]
physicalRuntime_004636f8:
    JMP physicalRuntime_00463431
physicalRuntime_004636fd:
    FSTP ST(0)
physicalRuntime_004636ff:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_00463703:
    MOV EDX,dword ptr [EDX + 0x10]
physicalRuntime_00463706:
    JMP physicalRuntime_00463431
physicalRuntime_0046370b:
    FSTP ST(0)
physicalRuntime_0046370d:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_00463711:
    MOV EDX,dword ptr [EDX + 0x10]
physicalRuntime_00463714:
    JMP physicalRuntime_00463431
physicalRuntime_00463719:
    MOV ECX,dword ptr [ESP + 0x18]
physicalRuntime_0046371d:
    MOV ESI,dword ptr [ECX + 0x14]
physicalRuntime_00463720:
    MOV ESI,dword ptr [ESI + EBX*0x4]
physicalRuntime_00463723:
    MOV EDI,dword ptr [ESI + 0x10]
physicalRuntime_00463726:
    JMP physicalRuntime_00463396
physicalRuntime_0046372b:
    ADD ESP,0x30
physicalRuntime_0046372e:
    POP EBX
physicalRuntime_0046372f:
    POP EBP
physicalRuntime_00463730:
    POP ESI
physicalRuntime_00463731:
    POP EDI
physicalRuntime_00463732:
    RET 0x8
