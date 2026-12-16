//Native 00472388; complete source from output/garage_physical_world_dependencies; source analysis only.
world_00472388:
    PUSH EDI
world_00472389:
    PUSH ESI
world_0047238a:
    PUSH EBP
world_0047238b:
    PUSH EBX
world_0047238c:
    SUB ESP,0xb4
world_00472392:
    MOV EBX,ECX
world_00472394:
    MOV EBP,dword ptr [ESP + 0xc8]
world_0047239b:
    MOV EDX,0x3f800000
world_004723a0:
    XOR EAX,EAX
world_004723a2:
    MOV dword ptr [ESP + 0xa8],EDX
world_004723a9:
    MOV ECX,EBX
world_004723ab:
    MOV dword ptr [ESP + 0xac],EAX
world_004723b2:
    MOV dword ptr [ESP + 0xb0],EAX
world_004723b9:
    MOV dword ptr [ESP + 0x60],0x3f800000
world_004723c1:
    MOV dword ptr [ESP + 0x64],0x0
world_004723c9:
    MOV dword ptr [ESP + 0x68],0x0
world_004723d1:
    MOV dword ptr [ESP + 0x9c],EAX
world_004723d8:
    MOV dword ptr [ESP + 0xa0],EDX
world_004723df:
    MOV dword ptr [ESP + 0xa4],EAX
world_004723e6:
    MOV dword ptr [ESP + 0x78],0x0
world_004723ee:
    MOV dword ptr [ESP + 0x7c],0x3f800000
world_004723f6:
    MOV dword ptr [ESP + 0x80],0x0
world_00472401:
    MOV dword ptr [ESP + 0x90],EAX
world_00472408:
    MOV dword ptr [ESP + 0x94],EAX
world_0047240f:
    MOV dword ptr [ESP + 0x98],EDX
world_00472416:
    MOV dword ptr [ESP + 0x6c],0x0
world_0047241e:
    MOV dword ptr [ESP + 0x70],0x0
world_00472426:
    MOV dword ptr [ESP + 0x74],0x3f800000
world_0047242e:
    MOV EAX,dword ptr [EBP]
world_00472431:
    MOV dword ptr [ESP + 0x84],EAX
world_00472438:
    MOV EAX,dword ptr [EBP + 0x4]
world_0047243b:
    MOV dword ptr [ESP + 0x88],EAX
world_00472442:
    MOV EAX,dword ptr [EBP + 0x8]
world_00472445:
    MOV dword ptr [ESP + 0x8c],EAX
world_0047244c:
    MOV EAX,dword ptr [EBX]
world_0047244e:
    CALL dword ptr [EAX + 0x7c]
world_00472451:
    XOR ECX,ECX
world_00472453:
    CMP dword ptr [EBX + 0x1c0],0x0
world_0047245a:
    JLE world_004724c0
world_0047245c:
    LEA EAX,[ECX + ECX*0x1]
world_0047245f:
    ADD EAX,EAX
world_00472461:
    LEA EDX,[EAX + EAX*0x1]
world_00472464:
    ADD EDX,EAX
world_00472466:
    LEA EAX,[ECX + ECX*0x1]
world_00472469:
    ADD EAX,EAX
world_0047246b:
    ADD EAX,EAX
world_0047246d:
    ADD EAX,EAX
world_0047246f:
    ADD EAX,EAX
world_00472471:
    ADD EAX,EAX
world_00472473:
    MOV ESI,dword ptr [EBX + 0x54]
world_00472476:
    MOV EDI,dword ptr [EBX + 0x1c4]
world_0047247c:
    MOV EBP,dword ptr [EDX + ESI*0x1]
world_0047247f:
    MOV dword ptr [EAX + EDI*0x1 + 0x20],EBP
world_00472483:
    MOV EBP,dword ptr [EDX + ESI*0x1 + 0x4]
world_00472487:
    INC ECX
world_00472488:
    MOV dword ptr [EAX + EDI*0x1 + 0x24],EBP
world_0047248c:
    MOV EBP,dword ptr [EDX + ESI*0x1 + 0x8]
world_00472490:
    ADD EDX,0xc
world_00472493:
    MOV dword ptr [EAX + EDI*0x1 + 0x28],EBP
world_00472497:
    MOV EBP,dword ptr [EBX + 0x1c4]
world_0047249d:
    MOV ESI,dword ptr [EAX + EBP*0x1 + 0x20]
world_004724a1:
    MOV dword ptr [EAX + EBP*0x1 + 0x2c],ESI
world_004724a5:
    MOV ESI,dword ptr [EAX + EBP*0x1 + 0x24]
world_004724a9:
    MOV dword ptr [EAX + EBP*0x1 + 0x30],ESI
world_004724ad:
    MOV ESI,dword ptr [EAX + EBP*0x1 + 0x28]
world_004724b1:
    MOV dword ptr [EAX + EBP*0x1 + 0x34],ESI
world_004724b5:
    ADD EAX,0x40
world_004724b8:
    CMP ECX,dword ptr [EBX + 0x1c0]
world_004724be:
    JL world_00472473
world_004724c0:
    MOV EDX,dword ptr [EBX]
world_004724c2:
    LEA EAX,[ESP + 0x60]
world_004724c6:
    MOV ECX,EBX
world_004724c8:
    PUSH EAX
world_004724c9:
    CALL dword ptr [EDX + 0x4c]
world_004724cc:
    MOV EDX,dword ptr [EBX]
world_004724ce:
    LEA EAX,[ESP + 0x30]
world_004724d2:
    MOV ECX,EBX
world_004724d4:
    PUSH EAX
world_004724d5:
    CALL dword ptr [EDX]
world_004724d7:
    MOV EAX,dword ptr [EBX]
world_004724d9:
    MOV ECX,EBX
world_004724db:
    CALL dword ptr [EAX + 0x20]
world_004724de:
    FLD dword ptr [worldConstant008faa30]
world_004724e4:
    MOV EDX,dword ptr [EBX + 0x1c0]
world_004724ea:
    DEC EDX
world_004724eb:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0092a764]
    FMUL float ptr [EDX]
    POP EDX
world_004724f1:
    TEST EDX,EDX
world_004724f3:
    JL world_00472814
world_004724f9:
    LEA EAX,[EDX + EDX*0x1]
world_004724fc:
    ADD EAX,EAX
world_004724fe:
    ADD EAX,EAX
world_00472500:
    ADD EAX,EAX
world_00472502:
    ADD EAX,EAX
world_00472504:
    ADD EAX,EAX
world_00472506:
    MOV EBP,dword ptr [EBX + 0x1c4]
world_0047250c:
    DEC EDX
world_0047250d:
    FLD dword ptr [EAX + EBP*0x1 + 0x20]
world_00472511:
    FSUB st(0), ST(1)
world_00472513:
    FLD dword ptr [EAX + EBP*0x1 + 0x24]
world_00472517:
    FSUB st(0), ST(2)
world_00472519:
    FLD dword ptr [EAX + EBP*0x1 + 0x28]
world_0047251d:
    FSUB st(0), ST(3)
world_0047251f:
    FXCH ST(2)
world_00472521:
    FSTP dword ptr [EAX + EBP*0x1 + 0x2c]
world_00472525:
    FSTP dword ptr [EAX + EBP*0x1 + 0x30]
world_00472529:
    FSTP dword ptr [EAX + EBP*0x1 + 0x34]
world_0047252d:
    ADD EAX,-0x40
world_00472530:
    TEST EDX,EDX
world_00472532:
    JGE world_00472506
world_00472534:
    FSTP ST(0)
world_00472536:
    MOV EDX,dword ptr [EBX]
world_00472538:
    LEA EAX,[ESP]
world_0047253b:
    MOV ECX,EBX
world_0047253d:
    PUSH EAX
world_0047253e:
    CALL dword ptr [EDX]
world_00472540:
    XOR EAX,EAX
world_00472542:
    MOV EDX,dword ptr [EBX]
world_00472544:
    MOV ECX,EBX
world_00472546:
    MOV dword ptr [EBX + 0x168],EAX
world_0047254c:
    MOV dword ptr [EBX + 0x16c],EAX
world_00472552:
    MOV dword ptr [EBX + 0x170],EAX
world_00472558:
    MOV dword ptr [EBX + 0x174],EAX
world_0047255e:
    MOV dword ptr [EBX + 0x178],EAX
world_00472564:
    MOV dword ptr [EBX + 0x17c],EAX
world_0047256a:
    CALL dword ptr [EDX + 0x20]
world_0047256d:
    MOV EAX,dword ptr [EBX]
world_0047256f:
    MOV ECX,EBX
world_00472571:
    PUSH 0x10000001
world_00472576:
    CALL dword ptr [EAX + 0x78]
world_00472579:
    MOVZX EAX,AL
world_0047257c:
    TEST EAX,EAX
world_0047257e:
    JZ world_004725d7
world_00472580:
    PUSH 0x0
world_00472582:
    MOV ECX,EBX
world_00472584:
    CALL SetPhysicalVehicleResetValue
world_00472589:
    PUSH 0x3f800000
world_0047258e:
    MOV ECX,EBX
world_00472590:
    CALL SetPhysicalVehicleResetRates
world_00472595:
    XOR EBP,EBP
world_00472597:
    CMP dword ptr [EBX + 0x4b8],0x0
world_0047259e:
    JLE world_004725d0
world_004725a0:
    XOR EDX,EDX
world_004725a2:
    LEA EDI,[EBP + EBP*0x4]
world_004725a6:
    ADD EDI,EDI
world_004725a8:
    ADD EDI,EDI
world_004725aa:
    LEA EAX,[EDI + EDI*0x1]
world_004725ad:
    ADD EAX,EAX
world_004725af:
    ADD EAX,EAX
world_004725b1:
    ADD EAX,EAX
world_004725b3:
    SUB EAX,EDI
world_004725b5:
    MOV EDI,dword ptr [EBX + 0x4bc]
world_004725bb:
    INC EBP
world_004725bc:
    MOV dword ptr [EAX + EDI*0x1 + 0xd4],EDX
world_004725c3:
    ADD EAX,0x12c
world_004725c8:
    CMP EBP,dword ptr [EBX + 0x4b8]
world_004725ce:
    JL world_004725b5
world_004725d0:
    MOV byte ptr [EBX + 0x390],0x0
world_004725d7:
    MOV EAX,dword ptr [EBX + 0x250]
world_004725dd:
    OR EAX,0x10000
world_004725e2:
    TEST EAX,0x801
world_004725e7:
    MOV dword ptr [EBX + 0x250],EAX
world_004725ed:
    JNZ world_004726f1
world_004725f3:
    MOV ECX,dword ptr [EBX + 0x11c]
world_004725f9:
    TEST ECX,ECX
world_004725fb:
    JZ world_0047261d
world_004725fd:
    MOV EAX,dword ptr [ECX]
world_004725ff:
    CALL dword ptr [EAX + 0x28]
world_00472602:
    MOVZX EAX,AL
world_00472605:
    TEST EAX,EAX
world_00472607:
    JNZ world_00472611
world_00472609:
    MOV EAX,dword ptr [EBX + 0x250]
world_0047260f:
    JMP world_0047261d
world_00472611:
    MOV ECX,EBX
world_00472613:
    CALL worldFlag800
world_00472618:
    JMP world_004726f1
world_0047261d:
    TEST AH,0x20
world_00472620:
    JNZ world_004726f1
world_00472626:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931244]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_0047262c:
    LEA EDX,[ECX + -0x1]
world_0047262f:
    MOV EAX,EDX
world_00472631:
    TEST EDX,EDX
world_00472633:
    JL world_00472656
world_00472635:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931248]
    MOV EBP,dword ptr [EDX]
    POP EDX
world_0047263b:
    LEA EDI,[EAX + EAX*0x1]
world_0047263e:
    ADD EDI,EDI
world_00472640:
    LEA ESI,[EBP + EDI*0x1]
world_00472644:
    CMP EBX,dword ptr [EBP + EAX*0x4]
world_00472648:
    JZ world_0047277d
world_0047264e:
    ADD EDI,-0x4
world_00472651:
    DEC EAX
world_00472652:
    TEST EAX,EAX
world_00472654:
    JGE world_00472640
world_00472656:
    MOV ECX,EBX
world_00472658:
    CALL worldInsertSpatial
world_0047265d:
    XOR EDX,EDX
world_0047265f:
    MOV EAX,dword ptr [EBX + 0x250]
world_00472665:
    OR EAX,0x1
world_00472668:
    MOV dword ptr [EBX + 0x168],EDX
world_0047266e:
    AND EAX,0xf7ffffff
world_00472673:
    MOV dword ptr [EBX + 0x16c],EDX
world_00472679:
    MOV dword ptr [EBX + 0x170],EDX
world_0047267f:
    MOV dword ptr [EBX + 0x174],EDX
world_00472685:
    MOV dword ptr [EBX + 0x178],EDX
world_0047268b:
    MOV dword ptr [EBX + 0x17c],EDX
world_00472691:
    MOV dword ptr [EBX + 0x250],EAX
world_00472697:
    MOV dword ptr [EBX + 0x260],EDX
world_0047269d:
    MOV EDX,dword ptr [EBX + 0x1c0]
world_004726a3:
    DEC EDX
world_004726a4:
    TEST EDX,EDX
world_004726a6:
    JL world_004726db
world_004726a8:
    LEA EAX,[EDX + EDX*0x1]
world_004726ab:
    ADD EAX,EAX
world_004726ad:
    ADD EAX,EAX
world_004726af:
    ADD EAX,EAX
world_004726b1:
    ADD EAX,EAX
world_004726b3:
    ADD EAX,EAX
world_004726b5:
    MOV EBP,dword ptr [EBX + 0x1c4]
world_004726bb:
    MOV EDI,dword ptr [EAX + EBP*0x1 + 0x20]
world_004726bf:
    DEC EDX
world_004726c0:
    MOV dword ptr [EAX + EBP*0x1 + 0x2c],EDI
world_004726c4:
    MOV EDI,dword ptr [EAX + EBP*0x1 + 0x24]
world_004726c8:
    MOV dword ptr [EAX + EBP*0x1 + 0x30],EDI
world_004726cc:
    MOV EDI,dword ptr [EAX + EBP*0x1 + 0x28]
world_004726d0:
    MOV dword ptr [EAX + EBP*0x1 + 0x34],EDI
world_004726d4:
    ADD EAX,-0x40
world_004726d7:
    TEST EDX,EDX
world_004726d9:
    JGE world_004726b5
world_004726db:
    MOV EAX,dword ptr [EBX]
world_004726dd:
    MOV ECX,EBX
world_004726df:
    CALL dword ptr [EAX + 0x24]
world_004726e2:
    MOV EAX,dword ptr [EBX + 0x250]
world_004726e8:
    OR EAX,0x2
world_004726eb:
    MOV dword ptr [EBX + 0x250],EAX
world_004726f1:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931244]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_004726f7:
    LEA EDX,[ECX + -0x1]
world_004726fa:
    MOV EAX,EDX
world_004726fc:
    TEST EDX,EDX
world_004726fe:
    JL world_00472721
world_00472700:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931248]
    MOV EBP,dword ptr [EDX]
    POP EDX
world_00472706:
    LEA EDI,[EAX + EAX*0x1]
world_00472709:
    ADD EDI,EDI
world_0047270b:
    LEA ESI,[EBP + EDI*0x1]
world_0047270f:
    CMP EBX,dword ptr [EBP + EAX*0x4]
world_00472713:
    JZ world_004727d6
world_00472719:
    ADD EDI,-0x4
world_0047271c:
    DEC EAX
world_0047271d:
    TEST EAX,EAX
world_0047271f:
    JGE world_0047270b
world_00472721:
    XOR EAX,EAX
world_00472723:
    TEST EAX,EAX
world_00472725:
    JNZ world_0047272e
world_00472727:
    MOV ECX,EBX
world_00472729:
    CALL RemovePhysicalVehicleFromSpatialTree
world_0047272e:
    XOR EDI,EDI
world_00472730:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931254]
    MOV EBP,dword ptr [EDX]
    POP EDX
world_00472736:
    TEST EBP,EBP
world_00472738:
    JLE world_00472751
world_0047273a:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931258]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_00472740:
    LEA EAX,[EDI + EDI*0x1]
world_00472743:
    CMP EBX,dword ptr [EDX + EDI*0x4]
world_00472746:
    JZ world_004727ca
world_0047274c:
    INC EDI
world_0047274d:
    CMP EDI,EBP
world_0047274f:
    JL world_00472740
world_00472751:
    XOR EDI,EDI
world_00472753:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931294]
    MOV EBP,dword ptr [EDX]
    POP EDX
world_00472759:
    TEST EBP,EBP
world_0047275b:
    JLE world_00472770
world_0047275d:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931298]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_00472763:
    LEA EAX,[EDI + EDI*0x1]
world_00472766:
    CMP EBX,dword ptr [EDX + EDI*0x8]
world_00472769:
    JZ world_004727b6
world_0047276b:
    INC EDI
world_0047276c:
    CMP EDI,EBP
world_0047276e:
    JL world_00472763
world_00472770:
    ADD ESP,0xb4
world_00472776:
    POP EBX
world_00472777:
    POP EBP
world_00472778:
    POP ESI
world_00472779:
    POP EDI
world_0047277a:
    RET 0x4
world_0047277d:
    MOV EBP,ESI
world_0047277f:
    MOV EDI,ECX
world_00472781:
    SUB EDI,EAX
world_00472783:
    DEC EDI
world_00472784:
    TEST EDI,EDI
world_00472786:
    JLE world_004727ab
world_00472788:
    LEA EDI,[EBP + 0x4]
world_0047278b:
    LEA EDX,[ECX + ECX*0x1 + -0x2]
world_0047278f:
    ADD EDX,EDX
world_00472791:
    NEG EAX
world_00472793:
    ADD EAX,EAX
world_00472795:
    ADD EAX,EAX
world_00472797:
    ADD EDX,EAX
world_00472799:
    PUSH EDX
world_0047279a:
    PUSH EDI
world_0047279b:
    PUSH EBP
world_0047279c:
    CALL worldCopyBytes
world_004727a1:
    ADD ESP,0xc
world_004727a4:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931244]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004727aa:
    DEC EDX
world_004727ab:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931244]
    MOV dword ptr [ECX],EDX
    POP ECX
world_004727b1:
    JMP world_00472656
world_004727b6:
    MOV dword ptr [EDX + EAX*0x4],0x0
world_004727bd:
    ADD ESP,0xb4
world_004727c3:
    POP EBX
world_004727c4:
    POP EBP
world_004727c5:
    POP ESI
world_004727c6:
    POP EDI
world_004727c7:
    RET 0x4
world_004727ca:
    MOV dword ptr [EDX + EAX*0x2],0x0
world_004727d1:
    JMP world_00472751
world_004727d6:
    MOV EBP,ESI
world_004727d8:
    MOV EDI,ECX
world_004727da:
    SUB EDI,EAX
world_004727dc:
    DEC EDI
world_004727dd:
    TEST EDI,EDI
world_004727df:
    JLE world_00472804
world_004727e1:
    LEA EDI,[EBP + 0x4]
world_004727e4:
    LEA EDX,[ECX + ECX*0x1 + -0x2]
world_004727e8:
    ADD EDX,EDX
world_004727ea:
    NEG EAX
world_004727ec:
    ADD EAX,EAX
world_004727ee:
    ADD EAX,EAX
world_004727f0:
    ADD EDX,EAX
world_004727f2:
    PUSH EDX
world_004727f3:
    PUSH EDI
world_004727f4:
    PUSH EBP
world_004727f5:
    CALL worldCopyBytes
world_004727fa:
    ADD ESP,0xc
world_004727fd:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931244]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_00472803:
    DEC EDX
world_00472804:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931244]
    MOV dword ptr [ECX],EDX
    POP ECX
world_0047280a:
    MOV EAX,0x1
world_0047280f:
    JMP world_00472723
world_00472814:
    FSTP ST(0)
world_00472816:
    JMP world_00472536
