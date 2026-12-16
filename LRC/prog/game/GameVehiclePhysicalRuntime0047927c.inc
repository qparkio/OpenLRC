//Complete original0047927c; recovery\native\output\garage_physical_lifecycle_tables\function_0047927c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0047927c:
    PUSH EBP
physicalRuntime_0047927d:
    MOV EBP,ESP
physicalRuntime_0047927f:
    AND ESP,0xfffffff8
physicalRuntime_00479282:
    PUSH EDI
physicalRuntime_00479283:
    PUSH EBX
physicalRuntime_00479284:
    SUB ESP,0xd18
physicalRuntime_0047928a:
    MOV EBX,ECX
physicalRuntime_0047928c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a764]
    MOV EDI,dword ptr [EDX]
    POP EDX
physicalRuntime_00479292:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009312b0]
    MOV dword ptr [EDX],EBX
    POP EDX
physicalRuntime_00479298:
    MOV EAX,0x1
physicalRuntime_0047929d:
    TEST dword ptr [EBX + 0x250],0x801
physicalRuntime_004792a7:
    JNZ physicalRuntime_004825d4
physicalRuntime_004792ad:
    XOR EDX,EDX
physicalRuntime_004792af:
    CMP dword ptr [EBX + 0x1f0],0x0
physicalRuntime_004792b6:
    JLE physicalRuntime_004825c6
physicalRuntime_004792bc:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_004792bf:
    LEA ECX,[ECX + 0x1]
physicalRuntime_004792c2:
    MOV dword ptr [ESP + 0x28],ECX
physicalRuntime_004792c6:
    LEA ECX,[EBX + 0x238]
physicalRuntime_004792cc:
    MOV dword ptr [ESP + 0x64],EAX
physicalRuntime_004792d0:
    MOV dword ptr [ESP + 0x2c],ECX
physicalRuntime_004792d4:
    MOV dword ptr [ESP + 0x24],EDX
physicalRuntime_004792d8:
    MOV dword ptr [ESP + 0x20],EDI
physicalRuntime_004792dc:
    MOV dword ptr [ESP + 0x68],ESI
physicalRuntime_004792e0:
    MOV ESI,dword ptr [ESP + 0x24]
physicalRuntime_004792e4:
    MOV EAX,dword ptr [EBX + ESI*0x4 + 0x1fc]
physicalRuntime_004792eb:
    LEA EDI,[EAX + EAX*0x1]
physicalRuntime_004792ee:
    MOV dword ptr [ESP + 0x30],EAX
physicalRuntime_004792f2:
    ADD EDI,EDI
physicalRuntime_004792f4:
    SUB EDI,EAX
physicalRuntime_004792f6:
    LEA EDX,[EAX + EDI*0x4]
physicalRuntime_004792f9:
    LEA EAX,[EAX + EDX*0x4]
physicalRuntime_004792fc:
    LEA ESI,[EAX + EAX*0x1]
physicalRuntime_004792ff:
    MOV dword ptr [ESP + 0x34],EAX
physicalRuntime_00479303:
    ADD ESI,ESI
physicalRuntime_00479305:
    ADD ESI,ESI
physicalRuntime_00479307:
    MOV EDI,dword ptr [EBX + 0x1f4]
physicalRuntime_0047930d:
    LEA ECX,[EDI + ESI*0x1]
physicalRuntime_00479310:
    MOV EAX,0xffffffff
physicalRuntime_00479315:
    MOV dword ptr [ESP + 0x3c],ECX
physicalRuntime_00479319:
    LEA EDX,[ESP + 0x864]
physicalRuntime_00479320:
    MOV dword ptr [ESP + 0x898],EAX
physicalRuntime_00479327:
    MOV dword ptr [ESP + 0x864],EAX
physicalRuntime_0047932e:
    MOV dword ptr [ESP + 0x83c],EAX
physicalRuntime_00479335:
    LEA EAX,[ESP + 0x83c]
physicalRuntime_0047933c:
    PUSH EAX
physicalRuntime_0047933d:
    PUSH EDX
physicalRuntime_0047933e:
    LEA EAX,[ESP + 0x8a0]
physicalRuntime_00479345:
    PUSH EAX
physicalRuntime_00479346:
    PUSH EBX
physicalRuntime_00479347:
    LEA EAX,[ESP + 0xb58]
physicalRuntime_0047934e:
    PUSH EAX
physicalRuntime_0047934f:
    LEA EAX,[ESP + 0xcac]
physicalRuntime_00479356:
    PUSH EAX
physicalRuntime_00479357:
    LEA EAX,[ESP + 0xcd4]
physicalRuntime_0047935e:
    PUSH EAX
physicalRuntime_0047935f:
    CALL Native00470264
physicalRuntime_00479364:
    MOVZX EAX,AL
physicalRuntime_00479367:
    TEST EAX,EAX
physicalRuntime_00479369:
    JZ physicalRuntime_0047ae18
physicalRuntime_0047936f:
    PUSH dword ptr [ESP + 0x898]
physicalRuntime_00479376:
    MOV ECX,offset physicalRuntimeText009c7e20
physicalRuntime_0047937b:
    MOV EDX,0x3cb
physicalRuntime_00479380:
    CALL Native006b7890
physicalRuntime_00479385:
    MOV EAX,dword ptr [ESP + 0x34]
physicalRuntime_00479389:
    MOV EDX,dword ptr [EDI + EAX*0x8 + 0xe4]
physicalRuntime_00479390:
    CMP EDX,-0x1
physicalRuntime_00479393:
    JZ physicalRuntime_004793d6
physicalRuntime_00479395:
    MOV ECX,dword ptr [ESP + 0x898]
physicalRuntime_0047939c:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_004793a1:
    MOVZX EAX,byte ptr [EAX + 0x31]
physicalRuntime_004793a5:
    TEST EAX,EAX
physicalRuntime_004793a7:
    JNZ physicalRuntime_004793d6
physicalRuntime_004793a9:
    MOV EAX,dword ptr [EBX]
physicalRuntime_004793ab:
    LEA ECX,[ESP + 0xcbc]
physicalRuntime_004793b2:
    LEA EDX,[ESP + 0xc98]
physicalRuntime_004793b9:
    PUSH EDX
physicalRuntime_004793ba:
    PUSH ECX
physicalRuntime_004793bb:
    MOV EDX,dword ptr [ESP + 0x3c]
physicalRuntime_004793bf:
    MOV ECX,EBX
physicalRuntime_004793c1:
    PUSH dword ptr [EDI + EDX*0x8 + 0xe4]
physicalRuntime_004793c8:
    CALL dword ptr [EAX + 0x38]
physicalRuntime_004793cb:
    MOVZX EAX,AL
physicalRuntime_004793ce:
    TEST EAX,EAX
physicalRuntime_004793d0:
    JNZ physicalRuntime_004825a9
physicalRuntime_004793d6:
    XOR EAX,EAX
physicalRuntime_004793d8:
    TEST dword ptr [EBX + 0x250],0x400
physicalRuntime_004793e2:
    MOV dword ptr [ESP + 0x64],EAX
physicalRuntime_004793e6:
    JZ physicalRuntime_0047942b
physicalRuntime_004793e8:
    LEA ECX,[ESP + 0x668]
physicalRuntime_004793ef:
    LEA EDX,[ESP + 0x6d4]
physicalRuntime_004793f6:
    LEA EAX,[ESP + 0x71c]
physicalRuntime_004793fd:
    PUSH dword ptr [EBX + 0x1c4]
physicalRuntime_00479403:
    PUSH EAX
physicalRuntime_00479404:
    PUSH EDX
physicalRuntime_00479405:
    PUSH ECX
physicalRuntime_00479406:
    LEA EAX,[ESP + 0x850]
physicalRuntime_0047940d:
    PUSH EAX
physicalRuntime_0047940e:
    MOV ECX,dword ptr [ESP + 0x50]
physicalRuntime_00479412:
    CALL Native0046ff38
physicalRuntime_00479417:
    MOV EAX,dword ptr [ESP + 0x34]
physicalRuntime_0047941b:
    FLD dword ptr [EDI + EAX*0x8 + 0xe0]
physicalRuntime_00479422:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_00479429:
    JMP physicalRuntime_00479464
physicalRuntime_0047942b:
    LEA ECX,[ESP + 0x668]
physicalRuntime_00479432:
    LEA EDX,[ESP + 0x6d4]
physicalRuntime_00479439:
    LEA EAX,[ESP + 0x71c]
physicalRuntime_00479440:
    PUSH EAX
physicalRuntime_00479441:
    PUSH EDX
physicalRuntime_00479442:
    PUSH ECX
physicalRuntime_00479443:
    LEA EAX,[ESP + 0x84c]
physicalRuntime_0047944a:
    MOV ECX,EBX
physicalRuntime_0047944c:
    PUSH EAX
physicalRuntime_0047944d:
    CALL physicalRuntimeDependency00482614
physicalRuntime_00479452:
    MOV EAX,dword ptr [ESP + 0x34]
physicalRuntime_00479456:
    FLD dword ptr [EDI + EAX*0x8 + 0xe0]
physicalRuntime_0047945d:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_00479464:
    FLD dword ptr [ESP + 0x6e4]
physicalRuntime_0047946b:
    XOR EAX,EAX
physicalRuntime_0047946d:
    FLD dword ptr [ESP + 0x6d4]
physicalRuntime_00479474:
    FMUL st(0), ST(1)
physicalRuntime_00479476:
    FST dword ptr [ESP + 0xd0]
physicalRuntime_0047947d:
    FLD dword ptr [ESP + 0x6d8]
physicalRuntime_00479484:
    FLD ST(0)
physicalRuntime_00479486:
    FMUL dword ptr [ESP + 0x6e8]
physicalRuntime_0047948d:
    FST dword ptr [ESP + 0xcc]
physicalRuntime_00479494:
    FLD dword ptr [ESP + 0x6e0]
physicalRuntime_0047949b:
    FLD ST(0)
physicalRuntime_0047949d:
    FMUL dword ptr [ESP + 0x6f0]
physicalRuntime_004794a4:
    FST dword ptr [ESP + 0xc8]
physicalRuntime_004794ab:
    FLD dword ptr [ESP + 0x6f4]
physicalRuntime_004794b2:
    FMULP ST(5), ST(0)
physicalRuntime_004794b4:
    FLD dword ptr [ESP + 0x6ec]
physicalRuntime_004794bb:
    FLD ST(0)
physicalRuntime_004794bd:
    FMULP ST(4), ST(0)
physicalRuntime_004794bf:
    FXCH ST(3)
physicalRuntime_004794c1:
    FADDP ST(5), ST(0)
physicalRuntime_004794c3:
    FLD dword ptr [ESP + 0x6dc]
physicalRuntime_004794ca:
    FLD ST(0)
physicalRuntime_004794cc:
    FMULP ST(2), ST(0)
physicalRuntime_004794ce:
    FXCH ST(1)
physicalRuntime_004794d0:
    FADDP ST(5), ST(0)
physicalRuntime_004794d2:
    FMUL st(0), ST(5)
physicalRuntime_004794d4:
    FMULP ST(2), ST(0)
physicalRuntime_004794d6:
    FXCH ST(1)
physicalRuntime_004794d8:
    FSUBP ST(3), ST(0)
physicalRuntime_004794da:
    FLD ST(1)
physicalRuntime_004794dc:
    FMULP ST(1), ST(0)
physicalRuntime_004794de:
    FLD ST(3)
physicalRuntime_004794e0:
    FLD dword ptr [ESP + 0x6f4]
physicalRuntime_004794e7:
    FMUL ST(2), ST(0)
physicalRuntime_004794e9:
    FXCH ST(2)
physicalRuntime_004794eb:
    FSUBP ST(4), ST(0)
physicalRuntime_004794ed:
    FLD dword ptr [ESP + 0x6e8]
physicalRuntime_004794f4:
    FLD ST(0)
physicalRuntime_004794f6:
    FXCH ST(2)
physicalRuntime_004794f8:
    FMUL st(0), ST(3)
physicalRuntime_004794fa:
    FLD dword ptr [ESP + 0x6f0]
physicalRuntime_00479501:
    FMUL ST(3), ST(0)
physicalRuntime_00479503:
    FXCH ST(3)
physicalRuntime_00479505:
    FMUL dword ptr [ESP + 0x6d4]
physicalRuntime_0047950c:
    FSUBP ST(6), ST(0)
physicalRuntime_0047950e:
    FLD ST(2)
physicalRuntime_00479510:
    FMUL st(0), ST(2)
physicalRuntime_00479512:
    FSUBP ST(1), ST(0)
physicalRuntime_00479514:
    FDIV st(0), ST(5)
physicalRuntime_00479516:
    FSTP dword ptr [ESP + 0x6f8]
physicalRuntime_0047951d:
    FXCH ST(3)
physicalRuntime_0047951f:
    FCHS
physicalRuntime_00479521:
    FMUL st(0), ST(2)
physicalRuntime_00479523:
    FLD dword ptr [ESP + 0x6dc]
physicalRuntime_0047952a:
    FMUL ST(2), ST(0)
physicalRuntime_0047952c:
    FXCH ST(2)
physicalRuntime_0047952e:
    FADDP ST(1), ST(0)
physicalRuntime_00479530:
    FDIV st(0), ST(4)
physicalRuntime_00479532:
    FXCH ST(1)
physicalRuntime_00479534:
    FMUL ST(5), ST(0)
physicalRuntime_00479536:
    FXCH ST(1)
physicalRuntime_00479538:
    FSTP dword ptr [ESP + 0x6fc]
physicalRuntime_0047953f:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_00479546:
    FSUBRP ST(5), ST(0)
physicalRuntime_00479548:
    FXCH ST(3)
physicalRuntime_0047954a:
    FDIV ST(4), ST(0)
physicalRuntime_0047954c:
    FXCH ST(4)
physicalRuntime_0047954e:
    FSTP dword ptr [ESP + 0x700]
physicalRuntime_00479555:
    FLD dword ptr [ESP + 0x6e0]
physicalRuntime_0047955c:
    FLD ST(0)
physicalRuntime_0047955e:
    FCHS
physicalRuntime_00479560:
    FMUL st(0), ST(2)
physicalRuntime_00479562:
    FLD dword ptr [ESP + 0x6ec]
physicalRuntime_00479569:
    FLD ST(0)
physicalRuntime_0047956b:
    FMUL st(0), ST(5)
physicalRuntime_0047956d:
    FADDP ST(2), ST(0)
physicalRuntime_0047956f:
    FXCH ST(1)
physicalRuntime_00479571:
    FDIV st(0), ST(6)
physicalRuntime_00479573:
    FLD ST(1)
physicalRuntime_00479575:
    FXCH ST(1)
physicalRuntime_00479577:
    FSTP dword ptr [ESP + 0x704]
physicalRuntime_0047957e:
    FMUL st(0), ST(5)
physicalRuntime_00479580:
    FXCH ST(2)
physicalRuntime_00479582:
    FMUL ST(5), ST(0)
physicalRuntime_00479584:
    FLD dword ptr [ESP + 0x6d4]
physicalRuntime_0047958b:
    FMUL ST(4), ST(0)
physicalRuntime_0047958d:
    FXCH ST(3)
physicalRuntime_0047958f:
    FSUBP ST(4), ST(0)
physicalRuntime_00479591:
    FXCH ST(3)
physicalRuntime_00479593:
    FDIV st(0), ST(6)
physicalRuntime_00479595:
    FXCH ST(2)
physicalRuntime_00479597:
    FCHS
physicalRuntime_00479599:
    FMUL ST(4), ST(0)
physicalRuntime_0047959b:
    FXCH ST(2)
physicalRuntime_0047959d:
    FSTP dword ptr [ESP + 0x708]
physicalRuntime_004795a4:
    FXCH ST(4)
physicalRuntime_004795a6:
    FADDP ST(3), ST(0)
physicalRuntime_004795a8:
    FXCH ST(2)
physicalRuntime_004795aa:
    FDIV st(0), ST(4)
physicalRuntime_004795ac:
    FSTP dword ptr [ESP + 0x70c]
physicalRuntime_004795b3:
    FLD dword ptr [ESP + 0x6e4]
physicalRuntime_004795ba:
    FMUL st(0), ST(3)
physicalRuntime_004795bc:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_004795c3:
    FSUBRP ST(1), ST(0)
physicalRuntime_004795c5:
    FDIV st(0), ST(4)
physicalRuntime_004795c7:
    FSTP dword ptr [ESP + 0x710]
physicalRuntime_004795ce:
    FXCH ST(1)
physicalRuntime_004795d0:
    FMUL dword ptr [ESP + 0x6f0]
physicalRuntime_004795d7:
    FLD dword ptr [ESP + 0x6d8]
physicalRuntime_004795de:
    FMUL ST(3), ST(0)
physicalRuntime_004795e0:
    FXCH ST(3)
physicalRuntime_004795e2:
    FADDP ST(1), ST(0)
physicalRuntime_004795e4:
    FDIV st(0), ST(3)
physicalRuntime_004795e6:
    FXCH ST(2)
physicalRuntime_004795e8:
    FMULP ST(1), ST(0)
physicalRuntime_004795ea:
    FXCH ST(1)
physicalRuntime_004795ec:
    FSTP dword ptr [ESP + 0x714]
physicalRuntime_004795f3:
    FLD dword ptr [ESP + 0xd0]
physicalRuntime_004795fa:
    FSUBRP ST(1), ST(0)
physicalRuntime_004795fc:
    FDIVRP ST(1), ST(0)
physicalRuntime_004795fe:
    FSTP dword ptr [ESP + 0x718]
physicalRuntime_00479605:
    MOV dword ptr [ESP + 0x764],EAX
physicalRuntime_0047960c:
    MOV dword ptr [ESP + 0x768],EAX
physicalRuntime_00479613:
    MOV dword ptr [ESP + 0x76c],EAX
physicalRuntime_0047961a:
    MOV dword ptr [ESP + 0x770],EAX
physicalRuntime_00479621:
    MOV dword ptr [ESP + 0x774],EAX
physicalRuntime_00479628:
    MOV dword ptr [ESP + 0x778],EAX
physicalRuntime_0047962f:
    MOV dword ptr [ESP + 0x77c],EAX
physicalRuntime_00479636:
    MOV dword ptr [ESP + 0x780],EAX
physicalRuntime_0047963d:
    MOV dword ptr [ESP + 0x784],EAX
physicalRuntime_00479644:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_0047964b:
    XOR EDX,EDX
physicalRuntime_0047964d:
    LEA ECX,[ESP + 0x620]
physicalRuntime_00479654:
    FSUB dword ptr [ESP + 0x840]
physicalRuntime_0047965b:
    FST dword ptr [ESP + 0xd0]
physicalRuntime_00479662:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_00479669:
    FSUB dword ptr [ESP + 0x844]
physicalRuntime_00479670:
    FST dword ptr [ESP + 0xcc]
physicalRuntime_00479677:
    FLD ST(0)
physicalRuntime_00479679:
    FCHS
physicalRuntime_0047967b:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_00479682:
    FSUB dword ptr [ESP + 0x848]
physicalRuntime_00479689:
    FST dword ptr [ESP + 0xc8]
physicalRuntime_00479690:
    FLD ST(0)
physicalRuntime_00479692:
    FCHS
physicalRuntime_00479694:
    MOV dword ptr [ESP + 0x6b8],EDX
physicalRuntime_0047969b:
    MOV dword ptr [ESP + 0x6a8],EDX
physicalRuntime_004796a2:
    MOV dword ptr [ESP + 0x698],EDX
physicalRuntime_004796a9:
    FXCH ST(1)
physicalRuntime_004796ab:
    FST dword ptr [ESP + 0x69c]
physicalRuntime_004796b2:
    FXCH ST(1)
physicalRuntime_004796b4:
    FST dword ptr [ESP + 0xc4]
physicalRuntime_004796bb:
    FST dword ptr [ESP + 0x6a4]
physicalRuntime_004796c2:
    FXCH ST(2)
physicalRuntime_004796c4:
    FST dword ptr [ESP + 0xc0]
physicalRuntime_004796cb:
    FSTP dword ptr [ESP + 0x6a0]
physicalRuntime_004796d2:
    FXCH ST(2)
physicalRuntime_004796d4:
    FST dword ptr [ESP + 0x6b0]
physicalRuntime_004796db:
    FXCH ST(3)
physicalRuntime_004796dd:
    FST dword ptr [ESP + 0x6ac]
physicalRuntime_004796e4:
    FCHS
physicalRuntime_004796e6:
    FST dword ptr [ESP + 0xbc]
physicalRuntime_004796ed:
    FSTP dword ptr [ESP + 0x6b4]
physicalRuntime_004796f4:
    FLD dword ptr [ESP + 0x6f8]
physicalRuntime_004796fb:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_00479701:
    FMUL st(0), ST(1)
physicalRuntime_00479703:
    FLD dword ptr [ESP + 0x6fc]
physicalRuntime_0047970a:
    FLD ST(0)
physicalRuntime_0047970c:
    FMUL st(0), ST(4)
physicalRuntime_0047970e:
    FADDP ST(2), ST(0)
physicalRuntime_00479710:
    FLD dword ptr [ESP + 0x700]
physicalRuntime_00479717:
    FLD ST(0)
physicalRuntime_00479719:
    FMUL st(0), ST(7)
physicalRuntime_0047971b:
    FADDP ST(3), ST(0)
physicalRuntime_0047971d:
    FXCH ST(2)
physicalRuntime_0047971f:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_00479726:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047972c:
    FMUL dword ptr [ESP + 0x704]
physicalRuntime_00479733:
    FLD dword ptr [ESP + 0x708]
physicalRuntime_0047973a:
    FMUL st(0), ST(5)
physicalRuntime_0047973c:
    FADDP ST(1), ST(0)
physicalRuntime_0047973e:
    FLD dword ptr [ESP + 0x70c]
physicalRuntime_00479745:
    FMUL st(0), ST(7)
physicalRuntime_00479747:
    FADDP ST(1), ST(0)
physicalRuntime_00479749:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_00479750:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_00479756:
    FMUL dword ptr [ESP + 0x710]
physicalRuntime_0047975d:
    FLD dword ptr [ESP + 0x714]
physicalRuntime_00479764:
    FMULP ST(5), ST(0)
physicalRuntime_00479766:
    FADDP ST(4), ST(0)
physicalRuntime_00479768:
    FLD dword ptr [ESP + 0x718]
physicalRuntime_0047976f:
    FLD ST(0)
physicalRuntime_00479771:
    FMULP ST(7), ST(0)
physicalRuntime_00479773:
    FXCH ST(6)
physicalRuntime_00479775:
    FADDP ST(4), ST(0)
physicalRuntime_00479777:
    FLD ST(2)
physicalRuntime_00479779:
    FMUL st(0), ST(5)
physicalRuntime_0047977b:
    FXCH ST(4)
physicalRuntime_0047977d:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_00479784:
    FLD dword ptr [ESP + 0x6a8]
physicalRuntime_0047978b:
    FLD ST(0)
physicalRuntime_0047978d:
    FMULP ST(2), ST(0)
physicalRuntime_0047978f:
    FXCH ST(1)
physicalRuntime_00479791:
    FADDP ST(4), ST(0)
physicalRuntime_00479793:
    FLD dword ptr [ESP + 0xbc]
physicalRuntime_0047979a:
    FMUL ST(2), ST(0)
physicalRuntime_0047979c:
    FXCH ST(2)
physicalRuntime_0047979e:
    FADDP ST(4), ST(0)
physicalRuntime_004797a0:
    FLD ST(0)
physicalRuntime_004797a2:
    FXCH ST(4)
physicalRuntime_004797a4:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_004797ab:
    FXCH ST(1)
physicalRuntime_004797ad:
    FMUL ST(5), ST(0)
physicalRuntime_004797af:
    FLD dword ptr [ESP + 0x704]
physicalRuntime_004797b6:
    FMUL st(0), ST(5)
physicalRuntime_004797b8:
    FLD dword ptr [ESP + 0x708]
physicalRuntime_004797bf:
    FMUL ST(5), ST(0)
physicalRuntime_004797c1:
    FXCH ST(5)
physicalRuntime_004797c3:
    FADDP ST(1), ST(0)
physicalRuntime_004797c5:
    FLD dword ptr [ESP + 0x70c]
physicalRuntime_004797cc:
    FMULP ST(2), ST(0)
physicalRuntime_004797ce:
    FADDP ST(1), ST(0)
physicalRuntime_004797d0:
    FSTP dword ptr [ESP + 0xa8]
physicalRuntime_004797d7:
    FLD dword ptr [ESP + 0x710]
physicalRuntime_004797de:
    FLD ST(0)
physicalRuntime_004797e0:
    FMULP ST(5), ST(0)
physicalRuntime_004797e2:
    FLD dword ptr [ESP + 0x714]
physicalRuntime_004797e9:
    FMUL ST(2), ST(0)
physicalRuntime_004797eb:
    FXCH ST(2)
physicalRuntime_004797ed:
    FADDP ST(5), ST(0)
physicalRuntime_004797ef:
    FXCH ST(5)
physicalRuntime_004797f1:
    FADDP ST(4), ST(0)
physicalRuntime_004797f3:
    FXCH ST(3)
physicalRuntime_004797f5:
    FSTP dword ptr [ESP + 0xa4]
physicalRuntime_004797fc:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_00479803:
    FMUL ST(1), ST(0)
physicalRuntime_00479805:
    FMUL ST(4), ST(0)
physicalRuntime_00479807:
    FLD dword ptr [ESP + 0x6fc]
physicalRuntime_0047980e:
    FLD dword ptr [ESP + 0xd0]
physicalRuntime_00479815:
    FMUL ST(1), ST(0)
physicalRuntime_00479817:
    FXCH ST(1)
physicalRuntime_00479819:
    FADDP ST(3), ST(0)
physicalRuntime_0047981b:
    FMUL ST(3), ST(0)
physicalRuntime_0047981d:
    FLD dword ptr [ESP + 0x6b8]
physicalRuntime_00479824:
    FXCH ST(1)
physicalRuntime_00479826:
    FMUL ST(5), ST(0)
physicalRuntime_00479828:
    FXCH ST(5)
physicalRuntime_0047982a:
    FADDP ST(6), ST(0)
physicalRuntime_0047982c:
    FLD dword ptr [ESP + 0x700]
physicalRuntime_00479833:
    FMUL st(0), ST(1)
physicalRuntime_00479835:
    FADDP ST(3), ST(0)
physicalRuntime_00479837:
    FXCH ST(2)
physicalRuntime_00479839:
    FSTP dword ptr [ESP + 0xa0]
physicalRuntime_00479840:
    FLD dword ptr [ESP + 0x704]
physicalRuntime_00479847:
    FMUL st(0), ST(1)
physicalRuntime_00479849:
    FADDP ST(3), ST(0)
physicalRuntime_0047984b:
    FLD dword ptr [ESP + 0x70c]
physicalRuntime_00479852:
    FMUL st(0), ST(2)
physicalRuntime_00479854:
    FADDP ST(3), ST(0)
physicalRuntime_00479856:
    FXCH ST(2)
physicalRuntime_00479858:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_0047985f:
    FMUL dword ptr [ESP + 0x718]
physicalRuntime_00479866:
    FADDP ST(3), ST(0)
physicalRuntime_00479868:
    FXCH ST(2)
physicalRuntime_0047986a:
    FSTP dword ptr [ESP + 0x98]
physicalRuntime_00479871:
    MOV dword ptr [ESP + 0x694],EDX
physicalRuntime_00479878:
    MOV dword ptr [ESP + 0x684],EDX
physicalRuntime_0047987f:
    MOV dword ptr [ESP + 0x674],EDX
physicalRuntime_00479886:
    LEA EDX,[ESP + 0x644]
physicalRuntime_0047988d:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_00479894:
    FST dword ptr [ESP + 0x678]
physicalRuntime_0047989b:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_004798a2:
    FST dword ptr [ESP + 0x680]
physicalRuntime_004798a9:
    FXCH ST(3)
physicalRuntime_004798ab:
    FST dword ptr [ESP + 0x67c]
physicalRuntime_004798b2:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_004798b9:
    FSTP dword ptr [ESP + 0x68c]
physicalRuntime_004798c0:
    FXCH ST(2)
physicalRuntime_004798c2:
    FST dword ptr [ESP + 0x688]
physicalRuntime_004798c9:
    FLD dword ptr [ESP + 0xbc]
physicalRuntime_004798d0:
    FST dword ptr [ESP + 0x690]
physicalRuntime_004798d7:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_004798de:
    FMUL ST(4), ST(0)
physicalRuntime_004798e0:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_004798e7:
    FLD ST(0)
physicalRuntime_004798e9:
    FMULP ST(5), ST(0)
physicalRuntime_004798eb:
    FXCH ST(4)
physicalRuntime_004798ed:
    FADDP ST(5), ST(0)
physicalRuntime_004798ef:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_004798f5:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_004798fc:
    FMUL ST(1), ST(0)
physicalRuntime_004798fe:
    FXCH ST(1)
physicalRuntime_00479900:
    FADDP ST(6), ST(0)
physicalRuntime_00479902:
    FLD ST(1)
physicalRuntime_00479904:
    FXCH ST(6)
physicalRuntime_00479906:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_0047990d:
    FXCH ST(3)
physicalRuntime_0047990f:
    FMUL ST(5), ST(0)
physicalRuntime_00479911:
    FLD dword ptr [ESP + 0x684]
physicalRuntime_00479918:
    FMUL st(0), ST(5)
physicalRuntime_0047991a:
    FADDP ST(6), ST(0)
physicalRuntime_0047991c:
    FLD ST(6)
physicalRuntime_0047991e:
    FMUL st(0), ST(4)
physicalRuntime_00479920:
    FADDP ST(6), ST(0)
physicalRuntime_00479922:
    FXCH ST(5)
physicalRuntime_00479924:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_0047992b:
    FXCH ST(1)
physicalRuntime_0047992d:
    FMULP ST(3), ST(0)
physicalRuntime_0047992f:
    FLD dword ptr [ESP + 0x694]
physicalRuntime_00479936:
    FMUL ST(1), ST(0)
physicalRuntime_00479938:
    FXCH ST(3)
physicalRuntime_0047993a:
    FADDP ST(1), ST(0)
physicalRuntime_0047993c:
    FXCH ST(1)
physicalRuntime_0047993e:
    FMUL dword ptr [ESP + 0xcc]
physicalRuntime_00479945:
    FADDP ST(1), ST(0)
physicalRuntime_00479947:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_0047994e:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_00479955:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_0047995c:
    FMUL ST(1), ST(0)
physicalRuntime_0047995e:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_00479965:
    FLD ST(0)
physicalRuntime_00479967:
    FMUL dword ptr [ESP + 0xc8]
physicalRuntime_0047996e:
    FADDP ST(3), ST(0)
physicalRuntime_00479970:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_00479976:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_0047997d:
    FMUL ST(1), ST(0)
physicalRuntime_0047997f:
    FXCH ST(1)
physicalRuntime_00479981:
    FADDP ST(4), ST(0)
physicalRuntime_00479983:
    FXCH ST(3)
physicalRuntime_00479985:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_0047998c:
    FLD ST(1)
physicalRuntime_0047998e:
    FMUL st(0), ST(5)
physicalRuntime_00479990:
    FLD dword ptr [ESP + 0x684]
physicalRuntime_00479997:
    FMUL st(0), ST(2)
physicalRuntime_00479999:
    FADDP ST(1), ST(0)
physicalRuntime_0047999b:
    FLD ST(6)
physicalRuntime_0047999d:
    FMUL st(0), ST(4)
physicalRuntime_0047999f:
    FADDP ST(1), ST(0)
physicalRuntime_004799a1:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_004799a8:
    FXCH ST(1)
physicalRuntime_004799aa:
    FMUL st(0), ST(3)
physicalRuntime_004799ac:
    FXCH ST(1)
physicalRuntime_004799ae:
    FMUL dword ptr [ESP + 0xbc]
physicalRuntime_004799b5:
    FADDP ST(1), ST(0)
physicalRuntime_004799b7:
    FXCH ST(1)
physicalRuntime_004799b9:
    FMUL dword ptr [ESP + 0xcc]
physicalRuntime_004799c0:
    FADDP ST(1), ST(0)
physicalRuntime_004799c2:
    FSTP dword ptr [ESP + 0xa4]
physicalRuntime_004799c9:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_004799d0:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_004799d7:
    FMUL ST(1), ST(0)
physicalRuntime_004799d9:
    FMUL ST(3), ST(0)
physicalRuntime_004799db:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_004799e2:
    FXCH ST(3)
physicalRuntime_004799e4:
    FMULP ST(1), ST(0)
physicalRuntime_004799e6:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_004799ed:
    FMUL ST(3), ST(0)
physicalRuntime_004799ef:
    FXCH ST(3)
physicalRuntime_004799f1:
    FADDP ST(2), ST(0)
physicalRuntime_004799f3:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_004799f9:
    FLD dword ptr [ESP + 0xa0]
physicalRuntime_00479a00:
    FMUL ST(1), ST(0)
physicalRuntime_00479a02:
    FXCH ST(1)
physicalRuntime_00479a04:
    FADDP ST(3), ST(0)
physicalRuntime_00479a06:
    FMUL ST(5), ST(0)
physicalRuntime_00479a08:
    FLD dword ptr [ESP + 0x684]
physicalRuntime_00479a0f:
    FMUL st(0), ST(4)
physicalRuntime_00479a11:
    FADDP ST(5), ST(0)
physicalRuntime_00479a13:
    FXCH ST(5)
physicalRuntime_00479a15:
    FADDP ST(4), ST(0)
physicalRuntime_00479a17:
    FXCH ST(2)
physicalRuntime_00479a19:
    FMUL dword ptr [ESP + 0xbc]
physicalRuntime_00479a20:
    FADDP ST(2), ST(0)
physicalRuntime_00479a22:
    FXCH ST(3)
physicalRuntime_00479a24:
    FMUL dword ptr [ESP + 0xcc]
physicalRuntime_00479a2b:
    FADDP ST(1), ST(0)
physicalRuntime_00479a2d:
    FLD dword ptr [ESP + 0xd4]
physicalRuntime_00479a34:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_00479a3b:
    FSUBR st(0), ST(1)
physicalRuntime_00479a3d:
    FXCH ST(1)
physicalRuntime_00479a3f:
    FSUBR ST(2), ST(0)
physicalRuntime_00479a41:
    FXCH ST(1)
physicalRuntime_00479a43:
    FST dword ptr [ESP + 0x94]
physicalRuntime_00479a4a:
    FST dword ptr [ESP + 0x764]
physicalRuntime_00479a51:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_00479a58:
    FSUBR dword ptr [ESP + 0x768]
physicalRuntime_00479a5f:
    FST dword ptr [ESP + 0xb8]
physicalRuntime_00479a66:
    FST dword ptr [ESP + 0x768]
physicalRuntime_00479a6d:
    FXCH ST(5)
physicalRuntime_00479a6f:
    FSUBR dword ptr [ESP + 0x76c]
physicalRuntime_00479a76:
    FST dword ptr [ESP + 0xc0]
physicalRuntime_00479a7d:
    FSTP dword ptr [ESP + 0x76c]
physicalRuntime_00479a84:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_00479a8b:
    FSUBR dword ptr [ESP + 0x770]
physicalRuntime_00479a92:
    FST dword ptr [ESP + 0x90]
physicalRuntime_00479a99:
    FST dword ptr [ESP + 0x770]
physicalRuntime_00479aa0:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_00479aa7:
    FSUBP ST(3), ST(0)
physicalRuntime_00479aa9:
    FXCH ST(1)
physicalRuntime_00479aab:
    FMUL st(0), ST(2)
physicalRuntime_00479aad:
    FXCH ST(2)
physicalRuntime_00479aaf:
    FST dword ptr [ESP + 0xb4]
physicalRuntime_00479ab6:
    FLD ST(5)
physicalRuntime_00479ab8:
    FXCH ST(1)
physicalRuntime_00479aba:
    FST dword ptr [ESP + 0x774]
physicalRuntime_00479ac1:
    FXCH ST(5)
physicalRuntime_00479ac3:
    FSUBR dword ptr [ESP + 0x778]
physicalRuntime_00479aca:
    FST dword ptr [ESP + 0xd0]
physicalRuntime_00479ad1:
    FMUL ST(1), ST(0)
physicalRuntime_00479ad3:
    FSTP dword ptr [ESP + 0x778]
physicalRuntime_00479ada:
    FLD ST(1)
physicalRuntime_00479adc:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_00479ae3:
    FSUBR dword ptr [ESP + 0x77c]
physicalRuntime_00479aea:
    FST dword ptr [ESP + 0xb0]
physicalRuntime_00479af1:
    FSTP dword ptr [ESP + 0x77c]
physicalRuntime_00479af8:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_00479aff:
    FSUBR dword ptr [ESP + 0x780]
physicalRuntime_00479b06:
    FST dword ptr [ESP + 0xa4]
physicalRuntime_00479b0d:
    FMUL ST(1), ST(0)
physicalRuntime_00479b0f:
    FSTP dword ptr [ESP + 0x780]
physicalRuntime_00479b16:
    FXCH ST(4)
physicalRuntime_00479b18:
    FST dword ptr [ESP + 0x98]
physicalRuntime_00479b1f:
    FST dword ptr [ESP + 0x784]
physicalRuntime_00479b26:
    FMUL st(0), ST(3)
physicalRuntime_00479b28:
    FXCH ST(3)
physicalRuntime_00479b2a:
    FSTP dword ptr [ESP + 0xcc]
physicalRuntime_00479b31:
    FST dword ptr [ESP + 0xc8]
physicalRuntime_00479b38:
    FXCH ST(3)
physicalRuntime_00479b3a:
    FST dword ptr [ESP + 0xc4]
physicalRuntime_00479b41:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_00479b48:
    FLD ST(0)
physicalRuntime_00479b4a:
    FMULP ST(5), ST(0)
physicalRuntime_00479b4c:
    FXCH ST(4)
physicalRuntime_00479b4e:
    FADDP ST(3), ST(0)
physicalRuntime_00479b50:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_00479b57:
    FLD ST(0)
physicalRuntime_00479b59:
    FMULP ST(2), ST(0)
physicalRuntime_00479b5b:
    FXCH ST(1)
physicalRuntime_00479b5d:
    FADDP ST(3), ST(0)
physicalRuntime_00479b5f:
    FMUL st(0), ST(4)
physicalRuntime_00479b61:
    FMULP ST(3), ST(0)
physicalRuntime_00479b63:
    FXCH ST(2)
physicalRuntime_00479b65:
    FSUBP ST(1), ST(0)
physicalRuntime_00479b67:
    FLD ST(3)
physicalRuntime_00479b69:
    FMULP ST(2), ST(0)
physicalRuntime_00479b6b:
    FLD ST(2)
physicalRuntime_00479b6d:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_00479b74:
    FMUL ST(3), ST(0)
physicalRuntime_00479b76:
    FXCH ST(3)
physicalRuntime_00479b78:
    FSUBP ST(2), ST(0)
physicalRuntime_00479b7a:
    FLD dword ptr [ESP + 0xd0]
physicalRuntime_00479b81:
    FLD ST(0)
physicalRuntime_00479b83:
    FXCH ST(2)
physicalRuntime_00479b85:
    FMUL st(0), ST(4)
physicalRuntime_00479b87:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_00479b8e:
    FMUL ST(3), ST(0)
physicalRuntime_00479b90:
    FXCH ST(3)
physicalRuntime_00479b92:
    FMUL dword ptr [ESP + 0x94]
physicalRuntime_00479b99:
    FSUBP ST(4), ST(0)
physicalRuntime_00479b9b:
    FLD ST(2)
physicalRuntime_00479b9d:
    FMUL st(0), ST(2)
physicalRuntime_00479b9f:
    FSUBP ST(1), ST(0)
physicalRuntime_00479ba1:
    FDIV st(0), ST(3)
physicalRuntime_00479ba3:
    FSTP dword ptr [ESP + 0x620]
physicalRuntime_00479baa:
    FXCH ST(5)
physicalRuntime_00479bac:
    FCHS
physicalRuntime_00479bae:
    FMUL st(0), ST(3)
physicalRuntime_00479bb0:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_00479bb7:
    FMUL ST(2), ST(0)
physicalRuntime_00479bb9:
    FXCH ST(2)
physicalRuntime_00479bbb:
    FADDP ST(1), ST(0)
physicalRuntime_00479bbd:
    FDIV st(0), ST(2)
physicalRuntime_00479bbf:
    FXCH ST(1)
physicalRuntime_00479bc1:
    FMUL ST(4), ST(0)
physicalRuntime_00479bc3:
    FXCH ST(1)
physicalRuntime_00479bc5:
    FSTP dword ptr [ESP + 0x624]
physicalRuntime_00479bcc:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_00479bd3:
    FSUBRP ST(4), ST(0)
physicalRuntime_00479bd5:
    FXCH ST(1)
physicalRuntime_00479bd7:
    FDIV ST(3), ST(0)
physicalRuntime_00479bd9:
    FXCH ST(3)
physicalRuntime_00479bdb:
    FSTP dword ptr [ESP + 0x628]
physicalRuntime_00479be2:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_00479be9:
    FLD ST(0)
physicalRuntime_00479beb:
    FCHS
physicalRuntime_00479bed:
    FMUL st(0), ST(3)
physicalRuntime_00479bef:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_00479bf6:
    FLD ST(0)
physicalRuntime_00479bf8:
    FMUL st(0), ST(7)
physicalRuntime_00479bfa:
    FADDP ST(2), ST(0)
physicalRuntime_00479bfc:
    FXCH ST(1)
physicalRuntime_00479bfe:
    FDIV st(0), ST(5)
physicalRuntime_00479c00:
    FSTP dword ptr [ESP + 0x62c]
physicalRuntime_00479c07:
    FLD ST(0)
physicalRuntime_00479c09:
    FMUL st(0), ST(3)
physicalRuntime_00479c0b:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_00479c12:
    FMUL ST(5), ST(0)
physicalRuntime_00479c14:
    FXCH ST(1)
physicalRuntime_00479c16:
    FSUBP ST(5), ST(0)
physicalRuntime_00479c18:
    FXCH ST(4)
physicalRuntime_00479c1a:
    FDIV st(0), ST(5)
physicalRuntime_00479c1c:
    FXCH ST(4)
physicalRuntime_00479c1e:
    FCHS
physicalRuntime_00479c20:
    FMUL ST(6), ST(0)
physicalRuntime_00479c22:
    FXCH ST(4)
physicalRuntime_00479c24:
    FSTP dword ptr [ESP + 0x630]
physicalRuntime_00479c2b:
    FXCH ST(1)
physicalRuntime_00479c2d:
    FMUL ST(2), ST(0)
physicalRuntime_00479c2f:
    FXCH ST(2)
physicalRuntime_00479c31:
    FADDP ST(5), ST(0)
physicalRuntime_00479c33:
    FXCH ST(3)
physicalRuntime_00479c35:
    FDIV ST(4), ST(0)
physicalRuntime_00479c37:
    FXCH ST(4)
physicalRuntime_00479c39:
    FSTP dword ptr [ESP + 0x634]
physicalRuntime_00479c40:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_00479c47:
    FMUL st(0), ST(3)
physicalRuntime_00479c49:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_00479c50:
    FSUBRP ST(1), ST(0)
physicalRuntime_00479c52:
    FDIV st(0), ST(4)
physicalRuntime_00479c54:
    FSTP dword ptr [ESP + 0x638]
physicalRuntime_00479c5b:
    FXCH ST(1)
physicalRuntime_00479c5d:
    FMUL dword ptr [ESP + 0xa4]
physicalRuntime_00479c64:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_00479c6b:
    FMUL ST(3), ST(0)
physicalRuntime_00479c6d:
    FXCH ST(3)
physicalRuntime_00479c6f:
    FADDP ST(1), ST(0)
physicalRuntime_00479c71:
    FDIV st(0), ST(3)
physicalRuntime_00479c73:
    FXCH ST(2)
physicalRuntime_00479c75:
    FMULP ST(1), ST(0)
physicalRuntime_00479c77:
    FXCH ST(1)
physicalRuntime_00479c79:
    FSTP dword ptr [ESP + 0x63c]
physicalRuntime_00479c80:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_00479c87:
    FSUBRP ST(1), ST(0)
physicalRuntime_00479c89:
    FDIVRP ST(1), ST(0)
physicalRuntime_00479c8b:
    FSTP dword ptr [ESP + 0x640]
physicalRuntime_00479c92:
    FLD dword ptr [ESP + 0x840]
physicalRuntime_00479c99:
    FSUB dword ptr [ESP + 0x668]
physicalRuntime_00479ca0:
    FSTP dword ptr [ESP + 0x8c]
physicalRuntime_00479ca7:
    FLD dword ptr [ESP + 0x844]
physicalRuntime_00479cae:
    FSUB dword ptr [ESP + 0x66c]
physicalRuntime_00479cb5:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_00479cbc:
    FLD dword ptr [ESP + 0x848]
physicalRuntime_00479cc3:
    FSUB dword ptr [ESP + 0x670]
physicalRuntime_00479cca:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_00479cd1:
    FLD dword ptr [ESP + 0x6f8]
physicalRuntime_00479cd8:
    FMUL dword ptr [ESP + 0x71c]
physicalRuntime_00479cdf:
    FLD dword ptr [ESP + 0x704]
physicalRuntime_00479ce6:
    FMUL dword ptr [ESP + 0x720]
physicalRuntime_00479ced:
    FADDP ST(1), ST(0)
physicalRuntime_00479cef:
    FLD dword ptr [ESP + 0x710]
physicalRuntime_00479cf6:
    FMUL dword ptr [ESP + 0x724]
physicalRuntime_00479cfd:
    FADDP ST(1), ST(0)
physicalRuntime_00479cff:
    FST dword ptr [ESP + 0x6c8]
physicalRuntime_00479d06:
    FLD dword ptr [ESP + 0x6fc]
physicalRuntime_00479d0d:
    FMUL dword ptr [ESP + 0x71c]
physicalRuntime_00479d14:
    FLD dword ptr [ESP + 0x708]
physicalRuntime_00479d1b:
    FMUL dword ptr [ESP + 0x720]
physicalRuntime_00479d22:
    FADDP ST(1), ST(0)
physicalRuntime_00479d24:
    FLD dword ptr [ESP + 0x714]
physicalRuntime_00479d2b:
    FMUL dword ptr [ESP + 0x724]
physicalRuntime_00479d32:
    FADDP ST(1), ST(0)
physicalRuntime_00479d34:
    FLD ST(0)
physicalRuntime_00479d36:
    FXCH ST(1)
physicalRuntime_00479d38:
    FST dword ptr [ESP + 0x6cc]
physicalRuntime_00479d3f:
    FCHS
physicalRuntime_00479d41:
    FLD dword ptr [ESP + 0x700]
physicalRuntime_00479d48:
    FMUL dword ptr [ESP + 0x71c]
physicalRuntime_00479d4f:
    FLD dword ptr [ESP + 0x70c]
physicalRuntime_00479d56:
    FMUL dword ptr [ESP + 0x720]
physicalRuntime_00479d5d:
    FADDP ST(1), ST(0)
physicalRuntime_00479d5f:
    FLD dword ptr [ESP + 0x718]
physicalRuntime_00479d66:
    FMUL dword ptr [ESP + 0x724]
physicalRuntime_00479d6d:
    FADDP ST(1), ST(0)
physicalRuntime_00479d6f:
    FLD ST(0)
physicalRuntime_00479d71:
    FXCH ST(1)
physicalRuntime_00479d73:
    FST dword ptr [ESP + 0x6d0]
physicalRuntime_00479d7a:
    FXCH ST(1)
physicalRuntime_00479d7c:
    FCHS
physicalRuntime_00479d7e:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00479d80:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_00479d87:
    FSUB dword ptr [ESP + 0x840]
physicalRuntime_00479d8e:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_00479d95:
    FXCH ST(1)
physicalRuntime_00479d97:
    FMUL ST(3), ST(0)
physicalRuntime_00479d99:
    FMULP ST(4), ST(0)
physicalRuntime_00479d9b:
    FSUB dword ptr [ESP + 0x844]
physicalRuntime_00479da2:
    FMUL ST(1), ST(0)
physicalRuntime_00479da4:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_00479dab:
    FSUB dword ptr [ESP + 0x848]
physicalRuntime_00479db2:
    FMUL ST(5), ST(0)
physicalRuntime_00479db4:
    FXCH ST(5)
physicalRuntime_00479db6:
    FADDP ST(2), ST(0)
physicalRuntime_00479db8:
    FLD ST(5)
physicalRuntime_00479dba:
    FCHS
physicalRuntime_00479dbc:
    FMULP ST(5), ST(0)
physicalRuntime_00479dbe:
    FXCH ST(4)
physicalRuntime_00479dc0:
    FADDP ST(2), ST(0)
physicalRuntime_00479dc2:
    FXCH ST(3)
physicalRuntime_00479dc4:
    FMULP ST(4), ST(0)
physicalRuntime_00479dc6:
    FXCH ST(3)
physicalRuntime_00479dc8:
    FADDP ST(1), ST(0)
physicalRuntime_00479dca:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_00479dd1:
    FADDP ST(2), ST(0)
physicalRuntime_00479dd3:
    FXCH ST(1)
physicalRuntime_00479dd5:
    FCHS
physicalRuntime_00479dd7:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_00479dde:
    FADDP ST(3), ST(0)
physicalRuntime_00479de0:
    FXCH ST(2)
physicalRuntime_00479de2:
    FCHS
physicalRuntime_00479de4:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_00479deb:
    FADDP ST(2), ST(0)
physicalRuntime_00479ded:
    FXCH ST(1)
physicalRuntime_00479def:
    FCHS
physicalRuntime_00479df1:
    FXCH ST(2)
physicalRuntime_00479df3:
    FSTP dword ptr [ESP + 0x644]
physicalRuntime_00479dfa:
    FSTP dword ptr [ESP + 0x648]
physicalRuntime_00479e01:
    FSTP dword ptr [ESP + 0x64c]
physicalRuntime_00479e08:
    PUSH dword ptr [ESP + 0x864]
physicalRuntime_00479e0f:
    PUSH dword ptr [ESP + 0x89c]
physicalRuntime_00479e16:
    PUSH EDX
physicalRuntime_00479e17:
    PUSH ECX
physicalRuntime_00479e18:
    LEA EDX,[ESP + 0x774]
physicalRuntime_00479e1f:
    MOV ECX,EBX
physicalRuntime_00479e21:
    PUSH EDX
physicalRuntime_00479e22:
    LEA EDX,[ESP + 0x70c]
physicalRuntime_00479e29:
    PUSH EDX
physicalRuntime_00479e2a:
    LEA EDX,[ESP + 0x6ec]
physicalRuntime_00479e31:
    PUSH EDX
physicalRuntime_00479e32:
    LEA EDX,[ESP + 0x738]
physicalRuntime_00479e39:
    PUSH EDX
physicalRuntime_00479e3a:
    LEA EDX,[ESP + 0x688]
physicalRuntime_00479e41:
    PUSH EDX
physicalRuntime_00479e42:
    LEA EDX,[ESP + 0x864]
physicalRuntime_00479e49:
    PUSH EDX
physicalRuntime_00479e4a:
    LEA EDX,[ESP + 0xb70]
physicalRuntime_00479e51:
    PUSH EDX
physicalRuntime_00479e52:
    LEA EDX,[ESP + 0xcc4]
physicalRuntime_00479e59:
    PUSH EDX
physicalRuntime_00479e5a:
    LEA EDX,[ESP + 0xcec]
physicalRuntime_00479e61:
    PUSH EDX
physicalRuntime_00479e62:
    MOV EDX,dword ptr [ESP + 0x54]
physicalRuntime_00479e66:
    PUSH EDX
physicalRuntime_00479e67:
    MOV EDX,dword ptr [ESP + 0x68]
physicalRuntime_00479e6b:
    PUSH EDX
physicalRuntime_00479e6c:
    LEA EDX,[ESP + 0x794]
physicalRuntime_00479e73:
    PUSH EDX
physicalRuntime_00479e74:
    CALL dword ptr [EAX + 0x30]
physicalRuntime_00479e77:
    FLD dword ptr [ESP + 0xc98]
physicalRuntime_00479e7e:
    LEA ECX,[ESP + 0x758]
physicalRuntime_00479e85:
    MOV EDX,dword ptr [ESP + 0x3c]
physicalRuntime_00479e89:
    FSUB dword ptr [ESP + 0xcbc]
physicalRuntime_00479e90:
    FLD dword ptr [ESP + 0xc9c]
physicalRuntime_00479e97:
    FSUB dword ptr [ESP + 0xcc0]
physicalRuntime_00479e9e:
    FLD dword ptr [ESP + 0xca0]
physicalRuntime_00479ea5:
    FSUB dword ptr [ESP + 0xcc4]
physicalRuntime_00479eac:
    FXCH ST(2)
physicalRuntime_00479eae:
    FST dword ptr [ESP + 0x74c]
physicalRuntime_00479eb5:
    FXCH ST(1)
physicalRuntime_00479eb7:
    FST dword ptr [ESP + 0x750]
physicalRuntime_00479ebe:
    FXCH ST(2)
physicalRuntime_00479ec0:
    FST dword ptr [ESP + 0x754]
physicalRuntime_00479ec7:
    FLD dword ptr [ESP + 0x620]
physicalRuntime_00479ece:
    FMULP ST(2), ST(0)
physicalRuntime_00479ed0:
    FLD dword ptr [ESP + 0x62c]
physicalRuntime_00479ed7:
    FMULP ST(3), ST(0)
physicalRuntime_00479ed9:
    FXCH ST(2)
physicalRuntime_00479edb:
    FADDP ST(1), ST(0)
physicalRuntime_00479edd:
    FLD dword ptr [ESP + 0x638]
physicalRuntime_00479ee4:
    FMULP ST(2), ST(0)
physicalRuntime_00479ee6:
    FADDP ST(1), ST(0)
physicalRuntime_00479ee8:
    FSTP dword ptr [ESP + 0x740]
physicalRuntime_00479eef:
    FLD dword ptr [ESP + 0x624]
physicalRuntime_00479ef6:
    FMUL dword ptr [ESP + 0x74c]
physicalRuntime_00479efd:
    FLD dword ptr [ESP + 0x630]
physicalRuntime_00479f04:
    FMUL dword ptr [ESP + 0x750]
physicalRuntime_00479f0b:
    FADDP ST(1), ST(0)
physicalRuntime_00479f0d:
    FLD dword ptr [ESP + 0x63c]
physicalRuntime_00479f14:
    FMUL dword ptr [ESP + 0x754]
physicalRuntime_00479f1b:
    FADDP ST(1), ST(0)
physicalRuntime_00479f1d:
    FSTP dword ptr [ESP + 0x744]
physicalRuntime_00479f24:
    FLD dword ptr [ESP + 0x628]
physicalRuntime_00479f2b:
    FMUL dword ptr [ESP + 0x74c]
physicalRuntime_00479f32:
    FLD dword ptr [ESP + 0x634]
physicalRuntime_00479f39:
    FMUL dword ptr [ESP + 0x750]
physicalRuntime_00479f40:
    FADDP ST(1), ST(0)
physicalRuntime_00479f42:
    FLD dword ptr [ESP + 0x640]
physicalRuntime_00479f49:
    FMUL dword ptr [ESP + 0x754]
physicalRuntime_00479f50:
    FADDP ST(1), ST(0)
physicalRuntime_00479f52:
    FSTP dword ptr [ESP + 0x748]
physicalRuntime_00479f59:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00479f5b:
    PUSH EDX
physicalRuntime_00479f5c:
    PUSH dword ptr [ESP + 0x89c]
physicalRuntime_00479f63:
    PUSH ECX
physicalRuntime_00479f64:
    MOV ECX,EBX
physicalRuntime_00479f66:
    CALL dword ptr [EAX + 0x40]
physicalRuntime_00479f69:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00479f6b:
    MOV ECX,EBX
physicalRuntime_00479f6d:
    PUSH 0x10000001
physicalRuntime_00479f72:
    CALL dword ptr [EAX + 0x78]
physicalRuntime_00479f75:
    MOVZX EAX,AL
physicalRuntime_00479f78:
    TEST EAX,EAX
physicalRuntime_00479f7a:
    JZ physicalRuntime_0047a0a9
physicalRuntime_00479f80:
    FLD dword ptr [ESP + 0x758]
physicalRuntime_00479f87:
    FMUL st(0), ST(0)
physicalRuntime_00479f89:
    FLD dword ptr [ESP + 0x75c]
physicalRuntime_00479f90:
    FMUL st(0), ST(0)
physicalRuntime_00479f92:
    FADDP ST(1), ST(0)
physicalRuntime_00479f94:
    FLD dword ptr [ESP + 0x760]
physicalRuntime_00479f9b:
    FMUL st(0), ST(0)
physicalRuntime_00479f9d:
    FADDP ST(1), ST(0)
physicalRuntime_00479f9f:
    FCOMP dword ptr [physicalRuntimeConstant008faac0]
physicalRuntime_00479fa5:
    FNSTSW AX
physicalRuntime_00479fa7:
    SAHF
physicalRuntime_00479fa8:
    JBE physicalRuntime_0047a0a9
physicalRuntime_00479fae:
    MOV byte ptr [ESP + 0x61c],0x0
physicalRuntime_00479fb6:
    MOV EAX,dword ptr [EBX + 0x798]
physicalRuntime_00479fbc:
    TEST EAX,EAX
physicalRuntime_00479fbe:
    MOV dword ptr [ESP + 0xec],EAX
physicalRuntime_00479fc5:
    JZ physicalRuntime_0047a0a9
physicalRuntime_00479fcb:
    FLD dword ptr [EBX + 0x168]
physicalRuntime_00479fd1:
    XOR EAX,EAX
physicalRuntime_00479fd3:
    FLD dword ptr [EBX + 0x16c]
physicalRuntime_00479fd9:
    FLD dword ptr [EBX + 0x170]
physicalRuntime_00479fdf:
    FXCH ST(2)
physicalRuntime_00479fe1:
    FMUL dword ptr [ESP + 0xb48]
physicalRuntime_00479fe8:
    FXCH ST(1)
physicalRuntime_00479fea:
    FMUL dword ptr [ESP + 0xb4c]
physicalRuntime_00479ff1:
    FADDP ST(1), ST(0)
physicalRuntime_00479ff3:
    FXCH ST(1)
physicalRuntime_00479ff5:
    FMUL dword ptr [ESP + 0xb50]
physicalRuntime_00479ffc:
    FADDP ST(1), ST(0)
physicalRuntime_00479ffe:
    FMUL st(0), ST(0)
physicalRuntime_0047a000:
    MOV dword ptr [ESP + 0x338],EAX
physicalRuntime_0047a007:
    MOV dword ptr [ESP + 0x33c],EAX
physicalRuntime_0047a00e:
    MOV dword ptr [ESP + 0x340],EAX
physicalRuntime_0047a015:
    MOV dword ptr [ESP + 0x32c],EAX
physicalRuntime_0047a01c:
    MOV dword ptr [ESP + 0x330],EAX
physicalRuntime_0047a023:
    MOV dword ptr [ESP + 0x334],EAX
physicalRuntime_0047a02a:
    ADD ESP,-0x30
physicalRuntime_0047a02d:
    MOV EDX,dword ptr [ESP + 0x86c]
physicalRuntime_0047a034:
    MOV ECX,dword ptr [ESP + 0x11c]
physicalRuntime_0047a03b:
    MOV dword ptr [ESP],EAX
physicalRuntime_0047a03e:
    MOV EAX,dword ptr [EBX + 0x220]
physicalRuntime_0047a044:
    MOV dword ptr [ESP + 0x4],EDX
physicalRuntime_0047a048:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0047a04c:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_0047a050:
    MOV EAX,dword ptr [ESP + 0x894]
physicalRuntime_0047a057:
    MOV dword ptr [ESP + 0x10],EAX
physicalRuntime_0047a05b:
    MOV EAX,dword ptr [ESP + 0x8c8]
physicalRuntime_0047a062:
    MOV dword ptr [ESP + 0x14],EAX
physicalRuntime_0047a066:
    LEA EAX,[ESP + 0x368]
physicalRuntime_0047a06d:
    MOV dword ptr [ESP + 0x18],EAX
physicalRuntime_0047a071:
    LEA EAX,[ESP + 0x35c]
physicalRuntime_0047a078:
    MOV dword ptr [ESP + 0x1c],EAX
physicalRuntime_0047a07c:
    LEA EAX,[ESP + 0x64c]
physicalRuntime_0047a083:
    MOV byte ptr [ESP + 0x20],0x1
physicalRuntime_0047a088:
    MOV dword ptr [ESP + 0x24],EAX
physicalRuntime_0047a08c:
    LEA EAX,[ESP + 0xcec]
physicalRuntime_0047a093:
    MOV dword ptr [ESP + 0x28],EAX
physicalRuntime_0047a097:
    LEA EAX,[ESP + 0xb78]
physicalRuntime_0047a09e:
    MOV dword ptr [ESP + 0x2c],EAX
physicalRuntime_0047a0a2:
    CALL physicalRuntimeDependency004c76f4
physicalRuntime_0047a0a7:
    FSTP ST(0)
physicalRuntime_0047a0a9:
    FLD dword ptr [ESP + 0x740]
physicalRuntime_0047a0b0:
    XOR ECX,ECX
physicalRuntime_0047a0b2:
    MOV EAX,dword ptr [ESP + 0x34]
physicalRuntime_0047a0b6:
    FLD dword ptr [ESP + 0xd4]
physicalRuntime_0047a0bd:
    FLD ST(0)
physicalRuntime_0047a0bf:
    FMUL st(0), ST(2)
physicalRuntime_0047a0c1:
    FSTP dword ptr [ESP + 0xd0]
physicalRuntime_0047a0c8:
    FLD ST(0)
physicalRuntime_0047a0ca:
    FLD dword ptr [ESP + 0x744]
physicalRuntime_0047a0d1:
    FMUL ST(1), ST(0)
physicalRuntime_0047a0d3:
    FXCH ST(1)
physicalRuntime_0047a0d5:
    FSTP dword ptr [ESP + 0xcc]
physicalRuntime_0047a0dc:
    FLD ST(0)
physicalRuntime_0047a0de:
    FCHS
physicalRuntime_0047a0e0:
    FLD dword ptr [ESP + 0x748]
physicalRuntime_0047a0e7:
    FMUL ST(3), ST(0)
physicalRuntime_0047a0e9:
    FLD ST(0)
physicalRuntime_0047a0eb:
    FXCH ST(4)
physicalRuntime_0047a0ed:
    FSTP dword ptr [ESP + 0xc8]
physicalRuntime_0047a0f4:
    FCHS
physicalRuntime_0047a0f6:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_0047a0fd:
    FSUB dword ptr [ESP + 0x840]
physicalRuntime_0047a104:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_0047a10b:
    FXCH ST(1)
physicalRuntime_0047a10d:
    FMUL ST(2), ST(0)
physicalRuntime_0047a10f:
    FMULP ST(4), ST(0)
physicalRuntime_0047a111:
    FSUB dword ptr [ESP + 0x844]
physicalRuntime_0047a118:
    FMUL ST(4), ST(0)
physicalRuntime_0047a11a:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_0047a121:
    FSUB dword ptr [ESP + 0x848]
physicalRuntime_0047a128:
    FMUL ST(3), ST(0)
physicalRuntime_0047a12a:
    FXCH ST(3)
physicalRuntime_0047a12c:
    FADDP ST(5), ST(0)
physicalRuntime_0047a12e:
    FXCH ST(2)
physicalRuntime_0047a130:
    FMUL st(0), ST(5)
physicalRuntime_0047a132:
    FADDP ST(1), ST(0)
physicalRuntime_0047a134:
    FXCH ST(4)
physicalRuntime_0047a136:
    FCHS
physicalRuntime_0047a138:
    FMULP ST(1), ST(0)
physicalRuntime_0047a13a:
    FADDP ST(1), ST(0)
physicalRuntime_0047a13c:
    FXCH ST(1)
physicalRuntime_0047a13e:
    FST dword ptr [ESP + 0x734]
physicalRuntime_0047a145:
    FXCH ST(2)
physicalRuntime_0047a147:
    FST dword ptr [ESP + 0x738]
physicalRuntime_0047a14e:
    FXCH ST(1)
physicalRuntime_0047a150:
    FST dword ptr [ESP + 0x73c]
physicalRuntime_0047a157:
    FLD dword ptr [ESP + 0x6f8]
physicalRuntime_0047a15e:
    FMULP ST(3), ST(0)
physicalRuntime_0047a160:
    FLD dword ptr [ESP + 0x704]
physicalRuntime_0047a167:
    FMULP ST(2), ST(0)
physicalRuntime_0047a169:
    FXCH ST(1)
physicalRuntime_0047a16b:
    FADDP ST(2), ST(0)
physicalRuntime_0047a16d:
    FLD dword ptr [ESP + 0x710]
physicalRuntime_0047a174:
    FMULP ST(1), ST(0)
physicalRuntime_0047a176:
    FADDP ST(1), ST(0)
physicalRuntime_0047a178:
    FSTP dword ptr [ESP + 0x858]
physicalRuntime_0047a17f:
    FLD dword ptr [ESP + 0x6fc]
physicalRuntime_0047a186:
    FMUL dword ptr [ESP + 0x734]
physicalRuntime_0047a18d:
    FLD dword ptr [ESP + 0x708]
physicalRuntime_0047a194:
    FMUL dword ptr [ESP + 0x738]
physicalRuntime_0047a19b:
    FADDP ST(1), ST(0)
physicalRuntime_0047a19d:
    FLD dword ptr [ESP + 0x714]
physicalRuntime_0047a1a4:
    FMUL dword ptr [ESP + 0x73c]
physicalRuntime_0047a1ab:
    FADDP ST(1), ST(0)
physicalRuntime_0047a1ad:
    FSTP dword ptr [ESP + 0x85c]
physicalRuntime_0047a1b4:
    FLD dword ptr [ESP + 0x700]
physicalRuntime_0047a1bb:
    FMUL dword ptr [ESP + 0x734]
physicalRuntime_0047a1c2:
    FLD dword ptr [ESP + 0x70c]
physicalRuntime_0047a1c9:
    FMUL dword ptr [ESP + 0x738]
physicalRuntime_0047a1d0:
    FADDP ST(1), ST(0)
physicalRuntime_0047a1d2:
    FLD dword ptr [ESP + 0x718]
physicalRuntime_0047a1d9:
    FMUL dword ptr [ESP + 0x73c]
physicalRuntime_0047a1e0:
    FADDP ST(1), ST(0)
physicalRuntime_0047a1e2:
    FSTP dword ptr [ESP + 0x860]
physicalRuntime_0047a1e9:
    FLD dword ptr [ESP + 0x758]
physicalRuntime_0047a1f0:
    FLD dword ptr [ESP + 0xd4]
physicalRuntime_0047a1f7:
    FLD ST(0)
physicalRuntime_0047a1f9:
    FMUL st(0), ST(2)
physicalRuntime_0047a1fb:
    FSTP dword ptr [ESP + 0xc0]
physicalRuntime_0047a202:
    FLD ST(0)
physicalRuntime_0047a204:
    FLD dword ptr [ESP + 0x75c]
physicalRuntime_0047a20b:
    FMUL ST(1), ST(0)
physicalRuntime_0047a20d:
    FLD ST(0)
physicalRuntime_0047a20f:
    FXCH ST(2)
physicalRuntime_0047a211:
    FSTP dword ptr [ESP + 0xc4]
physicalRuntime_0047a218:
    FXCH ST(1)
physicalRuntime_0047a21a:
    FCHS
physicalRuntime_0047a21c:
    FLD dword ptr [ESP + 0x760]
physicalRuntime_0047a223:
    FMUL ST(3), ST(0)
physicalRuntime_0047a225:
    FLD ST(0)
physicalRuntime_0047a227:
    FXCH ST(4)
physicalRuntime_0047a229:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_0047a230:
    FCHS
physicalRuntime_0047a232:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_0047a239:
    FSUB dword ptr [ESP + 0x840]
physicalRuntime_0047a240:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_0047a247:
    FXCH ST(1)
physicalRuntime_0047a249:
    FMUL ST(2), ST(0)
physicalRuntime_0047a24b:
    FMULP ST(4), ST(0)
physicalRuntime_0047a24d:
    FSUB dword ptr [ESP + 0x844]
physicalRuntime_0047a254:
    FMUL ST(4), ST(0)
physicalRuntime_0047a256:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_0047a25d:
    FSUB dword ptr [ESP + 0x848]
physicalRuntime_0047a264:
    FMUL ST(3), ST(0)
physicalRuntime_0047a266:
    FXCH ST(3)
physicalRuntime_0047a268:
    FADDP ST(5), ST(0)
physicalRuntime_0047a26a:
    FXCH ST(2)
physicalRuntime_0047a26c:
    FMUL st(0), ST(5)
physicalRuntime_0047a26e:
    FADDP ST(1), ST(0)
physicalRuntime_0047a270:
    FXCH ST(4)
physicalRuntime_0047a272:
    FCHS
physicalRuntime_0047a274:
    FMULP ST(1), ST(0)
physicalRuntime_0047a276:
    FADDP ST(1), ST(0)
physicalRuntime_0047a278:
    FXCH ST(1)
physicalRuntime_0047a27a:
    FST dword ptr [ESP + 0x728]
physicalRuntime_0047a281:
    FXCH ST(2)
physicalRuntime_0047a283:
    FST dword ptr [ESP + 0x72c]
physicalRuntime_0047a28a:
    FXCH ST(1)
physicalRuntime_0047a28c:
    FST dword ptr [ESP + 0x730]
physicalRuntime_0047a293:
    FLD dword ptr [ESP + 0x6f8]
physicalRuntime_0047a29a:
    FMULP ST(3), ST(0)
physicalRuntime_0047a29c:
    FLD dword ptr [ESP + 0x704]
physicalRuntime_0047a2a3:
    FMULP ST(2), ST(0)
physicalRuntime_0047a2a5:
    FXCH ST(1)
physicalRuntime_0047a2a7:
    FADDP ST(2), ST(0)
physicalRuntime_0047a2a9:
    FLD dword ptr [ESP + 0x710]
physicalRuntime_0047a2b0:
    FMULP ST(1), ST(0)
physicalRuntime_0047a2b2:
    FADDP ST(1), ST(0)
physicalRuntime_0047a2b4:
    FSTP dword ptr [ESP + 0x84c]
physicalRuntime_0047a2bb:
    FLD dword ptr [ESP + 0x6fc]
physicalRuntime_0047a2c2:
    FMUL dword ptr [ESP + 0x728]
physicalRuntime_0047a2c9:
    FLD dword ptr [ESP + 0x708]
physicalRuntime_0047a2d0:
    FMUL dword ptr [ESP + 0x72c]
physicalRuntime_0047a2d7:
    FADDP ST(1), ST(0)
physicalRuntime_0047a2d9:
    FLD dword ptr [ESP + 0x714]
physicalRuntime_0047a2e0:
    FMUL dword ptr [ESP + 0x730]
physicalRuntime_0047a2e7:
    FADDP ST(1), ST(0)
physicalRuntime_0047a2e9:
    FSTP dword ptr [ESP + 0x850]
physicalRuntime_0047a2f0:
    FLD dword ptr [ESP + 0x700]
physicalRuntime_0047a2f7:
    FMUL dword ptr [ESP + 0x728]
physicalRuntime_0047a2fe:
    FLD dword ptr [ESP + 0x70c]
physicalRuntime_0047a305:
    FMUL dword ptr [ESP + 0x72c]
physicalRuntime_0047a30c:
    FADDP ST(1), ST(0)
physicalRuntime_0047a30e:
    FLD dword ptr [ESP + 0x718]
physicalRuntime_0047a315:
    FMUL dword ptr [ESP + 0x730]
physicalRuntime_0047a31c:
    FADDP ST(1), ST(0)
physicalRuntime_0047a31e:
    FSTP dword ptr [ESP + 0x854]
physicalRuntime_0047a325:
    MOV EDX,dword ptr [EDI + EAX*0x8 + 0x7c]
physicalRuntime_0047a329:
    TEST EDX,EDX
physicalRuntime_0047a32b:
    JLE physicalRuntime_0047a4f4
physicalRuntime_0047a331:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047a337:
    MOV dword ptr [ESP + 0x38],EDI
physicalRuntime_0047a33b:
    MOV dword ptr [ESP + 0x7c],ESI
physicalRuntime_0047a33f:
    MOV dword ptr [ESP + 0x1c],EBX
physicalRuntime_0047a343:
    FSTP ST(0)
physicalRuntime_0047a345:
    MOV EBX,dword ptr [ESP + 0x34]
physicalRuntime_0047a349:
    MOV ESI,dword ptr [ESP + 0x38]
physicalRuntime_0047a34d:
    MOV EDI,dword ptr [ESI + EBX*0x8 + 0x80]
physicalRuntime_0047a354:
    MOV ESI,dword ptr [EDI + ECX*0x4]
physicalRuntime_0047a357:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_0047a35b:
    MOV EBX,dword ptr [EAX + 0x1c4]
physicalRuntime_0047a361:
    LEA EDI,[ESI + ESI*0x1]
physicalRuntime_0047a364:
    ADD EDI,EDI
physicalRuntime_0047a366:
    ADD EDI,EDI
physicalRuntime_0047a368:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047a36e:
    FCOMP dword ptr [EBX + EDI*0x8 + 0x3c]
physicalRuntime_0047a372:
    FNSTSW AX
physicalRuntime_0047a374:
    SAHF
physicalRuntime_0047a375:
    JZ physicalRuntime_0047a4df
physicalRuntime_0047a37b:
    LEA EDI,[ESI + ESI*0x1]
physicalRuntime_0047a37e:
    ADD EDI,EDI
physicalRuntime_0047a380:
    ADD EDI,EDI
physicalRuntime_0047a382:
    FLD dword ptr [EBX + EDI*0x8 + 0x20]
physicalRuntime_0047a386:
    ADD ESI,ESI
physicalRuntime_0047a388:
    ADD ESI,ESI
physicalRuntime_0047a38a:
    FSUB dword ptr [ESP + 0x840]
physicalRuntime_0047a391:
    ADD ESI,ESI
physicalRuntime_0047a393:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_0047a397:
    FLD dword ptr [EBX + EDI*0x8 + 0x24]
physicalRuntime_0047a39b:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_0047a39f:
    FSUB dword ptr [ESP + 0x844]
physicalRuntime_0047a3a6:
    FLD dword ptr [EBX + EDI*0x8 + 0x28]
physicalRuntime_0047a3aa:
    FSUB dword ptr [ESP + 0x848]
physicalRuntime_0047a3b1:
    FLD dword ptr [ESP + 0x860]
physicalRuntime_0047a3b8:
    FLD dword ptr [ESP + 0x85c]
physicalRuntime_0047a3bf:
    FLD ST(1)
physicalRuntime_0047a3c1:
    FCHS
physicalRuntime_0047a3c3:
    FMUL st(0), ST(4)
physicalRuntime_0047a3c5:
    FLD ST(1)
physicalRuntime_0047a3c7:
    FMUL st(0), ST(4)
physicalRuntime_0047a3c9:
    FADDP ST(1), ST(0)
physicalRuntime_0047a3cb:
    FXCH ST(2)
physicalRuntime_0047a3cd:
    FMUL st(0), ST(5)
physicalRuntime_0047a3cf:
    FXCH ST(1)
physicalRuntime_0047a3d1:
    FCHS
physicalRuntime_0047a3d3:
    FLD dword ptr [ESP + 0x858]
physicalRuntime_0047a3da:
    FLD ST(0)
physicalRuntime_0047a3dc:
    FCHS
physicalRuntime_0047a3de:
    FMUL st(0), ST(5)
physicalRuntime_0047a3e0:
    FADDP ST(3), ST(0)
physicalRuntime_0047a3e2:
    FXCH ST(1)
physicalRuntime_0047a3e4:
    FMUL st(0), ST(6)
physicalRuntime_0047a3e6:
    FXCH ST(1)
physicalRuntime_0047a3e8:
    FMUL st(0), ST(5)
physicalRuntime_0047a3ea:
    FADDP ST(1), ST(0)
physicalRuntime_0047a3ec:
    FXCH ST(2)
physicalRuntime_0047a3ee:
    FADD dword ptr [ESP + 0xd0]
physicalRuntime_0047a3f5:
    FXCH ST(1)
physicalRuntime_0047a3f7:
    FADD dword ptr [ESP + 0xcc]
physicalRuntime_0047a3fe:
    FXCH ST(2)
physicalRuntime_0047a400:
    FADD dword ptr [ESP + 0xc8]
physicalRuntime_0047a407:
    FLD dword ptr [EBX + ESI*0x8 + 0x20]
physicalRuntime_0047a40b:
    FADD st(0), ST(2)
physicalRuntime_0047a40d:
    FSTP dword ptr [EBX + ESI*0x8 + 0x20]
physicalRuntime_0047a411:
    FLD dword ptr [EBX + ESI*0x8 + 0x24]
physicalRuntime_0047a415:
    FADD st(0), ST(3)
physicalRuntime_0047a417:
    FSTP dword ptr [EBX + ESI*0x8 + 0x24]
physicalRuntime_0047a41b:
    FLD dword ptr [EBX + ESI*0x8 + 0x28]
physicalRuntime_0047a41f:
    FADD st(0), ST(1)
physicalRuntime_0047a421:
    FSTP dword ptr [EBX + ESI*0x8 + 0x28]
physicalRuntime_0047a425:
    MOV EBX,dword ptr [EAX + EDX*0x8 + 0x80]
physicalRuntime_0047a42c:
    MOV EDI,dword ptr [EBX + ECX*0x4]
physicalRuntime_0047a42f:
    ADD EDI,EDI
physicalRuntime_0047a431:
    ADD EDI,EDI
physicalRuntime_0047a433:
    ADD EDI,EDI
physicalRuntime_0047a435:
    MOV ESI,dword ptr [ESP + 0x1c]
physicalRuntime_0047a439:
    MOV EBX,dword ptr [ESI + 0x1c4]
physicalRuntime_0047a43f:
    FXCH ST(1)
physicalRuntime_0047a441:
    FSUB dword ptr [ESP + 0xc0]
physicalRuntime_0047a448:
    FXCH ST(2)
physicalRuntime_0047a44a:
    FSUB dword ptr [ESP + 0xc4]
physicalRuntime_0047a451:
    FSTP dword ptr [ESP + 0xbc]
physicalRuntime_0047a458:
    FSUB dword ptr [ESP + 0xd4]
physicalRuntime_0047a45f:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_0047a466:
    FLD dword ptr [ESP + 0x854]
physicalRuntime_0047a46d:
    FLD ST(0)
physicalRuntime_0047a46f:
    FCHS
physicalRuntime_0047a471:
    FMUL st(0), ST(4)
physicalRuntime_0047a473:
    FXCH ST(1)
physicalRuntime_0047a475:
    FMUL st(0), ST(5)
physicalRuntime_0047a477:
    FLD dword ptr [ESP + 0x850]
physicalRuntime_0047a47e:
    FLD ST(0)
physicalRuntime_0047a480:
    FMUL st(0), ST(5)
physicalRuntime_0047a482:
    FADDP ST(3), ST(0)
physicalRuntime_0047a484:
    FCHS
physicalRuntime_0047a486:
    FMULP ST(6), ST(0)
physicalRuntime_0047a488:
    FXCH ST(1)
physicalRuntime_0047a48a:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_0047a491:
    FLD dword ptr [ESP + 0x84c]
physicalRuntime_0047a498:
    FLD ST(0)
physicalRuntime_0047a49a:
    FCHS
physicalRuntime_0047a49c:
    FMULP ST(4), ST(0)
physicalRuntime_0047a49e:
    FXCH ST(3)
physicalRuntime_0047a4a0:
    FADDP ST(1), ST(0)
physicalRuntime_0047a4a2:
    FXCH ST(3)
physicalRuntime_0047a4a4:
    FMULP ST(2), ST(0)
physicalRuntime_0047a4a6:
    FXCH ST(1)
physicalRuntime_0047a4a8:
    FADDP ST(3), ST(0)
physicalRuntime_0047a4aa:
    FSUB dword ptr [ESP + 0xb4]
physicalRuntime_0047a4b1:
    FLD dword ptr [ESP + 0xbc]
physicalRuntime_0047a4b8:
    FSUBRP ST(2), ST(0)
physicalRuntime_0047a4ba:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_0047a4c1:
    FSUBRP ST(3), ST(0)
physicalRuntime_0047a4c3:
    FADD dword ptr [EBX + EDI*0x8 + 0x2c]
physicalRuntime_0047a4c7:
    FSTP dword ptr [EBX + EDI*0x8 + 0x2c]
physicalRuntime_0047a4cb:
    FADD dword ptr [EBX + EDI*0x8 + 0x30]
physicalRuntime_0047a4cf:
    FSTP dword ptr [EBX + EDI*0x8 + 0x30]
physicalRuntime_0047a4d3:
    FADD dword ptr [EBX + EDI*0x8 + 0x34]
physicalRuntime_0047a4d7:
    FSTP dword ptr [EBX + EDI*0x8 + 0x34]
physicalRuntime_0047a4db:
    MOV EDX,dword ptr [EAX + EDX*0x8 + 0x7c]
physicalRuntime_0047a4df:
    INC ECX
physicalRuntime_0047a4e0:
    CMP ECX,EDX
physicalRuntime_0047a4e2:
    JL physicalRuntime_0047a345
physicalRuntime_0047a4e8:
    MOV EDI,dword ptr [ESP + 0x38]
physicalRuntime_0047a4ec:
    MOV ESI,dword ptr [ESP + 0x7c]
physicalRuntime_0047a4f0:
    MOV EBX,dword ptr [ESP + 0x1c]
physicalRuntime_0047a4f4:
    MOV EAX,dword ptr [EBX]
physicalRuntime_0047a4f6:
    MOV ECX,EBX
physicalRuntime_0047a4f8:
    CALL dword ptr [EAX + 0x3c]
physicalRuntime_0047a4fb:
    LEA EAX,[ESP + 0x794]
physicalRuntime_0047a502:
    PUSH dword ptr [EBX + 0x1c4]
physicalRuntime_0047a508:
    PUSH EAX
physicalRuntime_0047a509:
    MOV ECX,dword ptr [ESP + 0x44]
physicalRuntime_0047a50d:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_0047a512:
    FLD dword ptr [ESP + 0x794]
physicalRuntime_0047a519:
    MOV EAX,dword ptr [ESP + 0x34]
physicalRuntime_0047a51d:
    FLD ST(0)
physicalRuntime_0047a51f:
    FLD dword ptr [EDI + EAX*0x8 + 0xa8]
physicalRuntime_0047a526:
    FMUL ST(1), ST(0)
physicalRuntime_0047a528:
    FLD dword ptr [ESP + 0x7a0]
physicalRuntime_0047a52f:
    FLD ST(0)
physicalRuntime_0047a531:
    FLD dword ptr [EDI + EAX*0x8 + 0xac]
physicalRuntime_0047a538:
    FMUL ST(1), ST(0)
physicalRuntime_0047a53a:
    FXCH ST(1)
physicalRuntime_0047a53c:
    FADDP ST(4), ST(0)
physicalRuntime_0047a53e:
    FLD dword ptr [ESP + 0x7ac]
physicalRuntime_0047a545:
    FLD ST(0)
physicalRuntime_0047a547:
    FLD ST(1)
physicalRuntime_0047a549:
    FXCH ST(1)
physicalRuntime_0047a54b:
    FMUL dword ptr [EDI + EAX*0x8 + 0xb0]
physicalRuntime_0047a552:
    FADDP ST(6), ST(0)
physicalRuntime_0047a554:
    FLD ST(3)
physicalRuntime_0047a556:
    FXCH ST(6)
physicalRuntime_0047a558:
    FSTP dword ptr [ESP + 0x584]
physicalRuntime_0047a55f:
    FLD ST(6)
physicalRuntime_0047a561:
    FMUL dword ptr [EDI + EAX*0x8 + 0xb4]
physicalRuntime_0047a568:
    FXCH ST(6)
physicalRuntime_0047a56a:
    FMUL dword ptr [EDI + EAX*0x8 + 0xb8]
physicalRuntime_0047a571:
    FADDP ST(6), ST(0)
physicalRuntime_0047a573:
    FLD ST(1)
physicalRuntime_0047a575:
    FMUL dword ptr [EDI + EAX*0x8 + 0xbc]
physicalRuntime_0047a57c:
    FADDP ST(6), ST(0)
physicalRuntime_0047a57e:
    FLD ST(6)
physicalRuntime_0047a580:
    FXCH ST(6)
physicalRuntime_0047a582:
    FSTP dword ptr [ESP + 0x590]
physicalRuntime_0047a589:
    FLD ST(3)
physicalRuntime_0047a58b:
    FXCH ST(6)
physicalRuntime_0047a58d:
    FMUL dword ptr [EDI + EAX*0x8 + 0xc0]
physicalRuntime_0047a594:
    FXCH ST(6)
physicalRuntime_0047a596:
    FMUL dword ptr [EDI + EAX*0x8 + 0xc4]
physicalRuntime_0047a59d:
    FADDP ST(6), ST(0)
physicalRuntime_0047a59f:
    FLD dword ptr [EDI + EAX*0x8 + 0xc8]
physicalRuntime_0047a5a6:
    FMUL ST(1), ST(0)
physicalRuntime_0047a5a8:
    FXCH ST(1)
physicalRuntime_0047a5aa:
    FADDP ST(6), ST(0)
physicalRuntime_0047a5ac:
    FXCH ST(5)
physicalRuntime_0047a5ae:
    FSTP dword ptr [ESP + 0x59c]
physicalRuntime_0047a5b5:
    FLD dword ptr [EDI + EAX*0x8 + 0xcc]
physicalRuntime_0047a5bc:
    FMUL ST(6), ST(0)
physicalRuntime_0047a5be:
    FXCH ST(6)
physicalRuntime_0047a5c0:
    FADD dword ptr [ESP + 0x7b8]
physicalRuntime_0047a5c7:
    FXCH ST(3)
physicalRuntime_0047a5c9:
    FMUL dword ptr [EDI + EAX*0x8 + 0xd0]
physicalRuntime_0047a5d0:
    FADDP ST(3), ST(0)
physicalRuntime_0047a5d2:
    FMUL dword ptr [EDI + EAX*0x8 + 0xd4]
physicalRuntime_0047a5d9:
    FADDP ST(2), ST(0)
physicalRuntime_0047a5db:
    FXCH ST(1)
physicalRuntime_0047a5dd:
    FSTP dword ptr [ESP + 0x5a8]
physicalRuntime_0047a5e4:
    FLD dword ptr [ESP + 0x798]
physicalRuntime_0047a5eb:
    FLD ST(0)
physicalRuntime_0047a5ed:
    FMULP ST(3), ST(0)
physicalRuntime_0047a5ef:
    FLD dword ptr [ESP + 0x7a4]
physicalRuntime_0047a5f6:
    FLD ST(0)
physicalRuntime_0047a5f8:
    FMULP ST(3), ST(0)
physicalRuntime_0047a5fa:
    FXCH ST(2)
physicalRuntime_0047a5fc:
    FADDP ST(3), ST(0)
physicalRuntime_0047a5fe:
    FLD ST(1)
physicalRuntime_0047a600:
    FLD dword ptr [ESP + 0x7b0]
physicalRuntime_0047a607:
    FLD ST(0)
physicalRuntime_0047a609:
    FMUL dword ptr [EDI + EAX*0x8 + 0xb0]
physicalRuntime_0047a610:
    FADDP ST(5), ST(0)
physicalRuntime_0047a612:
    FLD ST(3)
physicalRuntime_0047a614:
    FXCH ST(5)
physicalRuntime_0047a616:
    FSTP dword ptr [ESP + 0x588]
physicalRuntime_0047a61d:
    FLD ST(2)
physicalRuntime_0047a61f:
    FMUL dword ptr [EDI + EAX*0x8 + 0xb4]
physicalRuntime_0047a626:
    FXCH ST(5)
physicalRuntime_0047a628:
    FMUL dword ptr [EDI + EAX*0x8 + 0xb8]
physicalRuntime_0047a62f:
    FADDP ST(5), ST(0)
physicalRuntime_0047a631:
    FLD ST(0)
physicalRuntime_0047a633:
    FMUL dword ptr [EDI + EAX*0x8 + 0xbc]
physicalRuntime_0047a63a:
    FADDP ST(5), ST(0)
physicalRuntime_0047a63c:
    FLD ST(2)
physicalRuntime_0047a63e:
    FXCH ST(5)
physicalRuntime_0047a640:
    FSTP dword ptr [ESP + 0x594]
physicalRuntime_0047a647:
    FXCH ST(2)
physicalRuntime_0047a649:
    FMUL st(0), ST(6)
physicalRuntime_0047a64b:
    FXCH ST(4)
physicalRuntime_0047a64d:
    FMUL dword ptr [EDI + EAX*0x8 + 0xc0]
physicalRuntime_0047a654:
    FLD dword ptr [EDI + EAX*0x8 + 0xc4]
physicalRuntime_0047a65b:
    FMUL ST(2), ST(0)
physicalRuntime_0047a65d:
    FXCH ST(2)
physicalRuntime_0047a65f:
    FADDP ST(1), ST(0)
physicalRuntime_0047a661:
    FLD ST(2)
physicalRuntime_0047a663:
    FMUL st(0), ST(6)
physicalRuntime_0047a665:
    FADDP ST(1), ST(0)
physicalRuntime_0047a667:
    FSTP dword ptr [ESP + 0x5a0]
physicalRuntime_0047a66e:
    FXCH ST(3)
physicalRuntime_0047a670:
    FADD dword ptr [ESP + 0x7bc]
physicalRuntime_0047a677:
    FXCH ST(2)
physicalRuntime_0047a679:
    FMUL dword ptr [EDI + EAX*0x8 + 0xd0]
physicalRuntime_0047a680:
    FADDP ST(2), ST(0)
physicalRuntime_0047a682:
    FMUL dword ptr [EDI + EAX*0x8 + 0xd4]
physicalRuntime_0047a689:
    FADDP ST(1), ST(0)
physicalRuntime_0047a68b:
    FSTP dword ptr [ESP + 0x5ac]
physicalRuntime_0047a692:
    FLD dword ptr [ESP + 0x79c]
physicalRuntime_0047a699:
    FLD dword ptr [ESP + 0x7a8]
physicalRuntime_0047a6a0:
    FMUL ST(2), ST(0)
physicalRuntime_0047a6a2:
    FLD dword ptr [EDI + EAX*0x8 + 0xa8]
physicalRuntime_0047a6a9:
    FMUL st(0), ST(2)
physicalRuntime_0047a6ab:
    FLD dword ptr [EDI + EAX*0x8 + 0xac]
physicalRuntime_0047a6b2:
    FMUL st(0), ST(2)
physicalRuntime_0047a6b4:
    FADDP ST(1), ST(0)
physicalRuntime_0047a6b6:
    FLD dword ptr [ESP + 0x7b4]
physicalRuntime_0047a6bd:
    FMUL ST(5), ST(0)
physicalRuntime_0047a6bf:
    FLD dword ptr [EDI + EAX*0x8 + 0xb0]
physicalRuntime_0047a6c6:
    FMUL st(0), ST(1)
physicalRuntime_0047a6c8:
    FADDP ST(2), ST(0)
physicalRuntime_0047a6ca:
    FXCH ST(1)
physicalRuntime_0047a6cc:
    FSTP dword ptr [ESP + 0x58c]
physicalRuntime_0047a6d3:
    FLD dword ptr [EDI + EAX*0x8 + 0xb4]
physicalRuntime_0047a6da:
    FMUL st(0), ST(3)
physicalRuntime_0047a6dc:
    FLD dword ptr [EDI + EAX*0x8 + 0xb8]
physicalRuntime_0047a6e3:
    FMUL st(0), ST(3)
physicalRuntime_0047a6e5:
    FADDP ST(1), ST(0)
physicalRuntime_0047a6e7:
    FLD dword ptr [EDI + EAX*0x8 + 0xbc]
physicalRuntime_0047a6ee:
    FMUL st(0), ST(2)
physicalRuntime_0047a6f0:
    FADDP ST(1), ST(0)
physicalRuntime_0047a6f2:
    FSTP dword ptr [ESP + 0x598]
physicalRuntime_0047a6f9:
    FLD dword ptr [EDI + EAX*0x8 + 0xc0]
physicalRuntime_0047a700:
    FMUL st(0), ST(3)
physicalRuntime_0047a702:
    FADDP ST(4), ST(0)
physicalRuntime_0047a704:
    FXCH ST(4)
physicalRuntime_0047a706:
    FADDP ST(3), ST(0)
physicalRuntime_0047a708:
    FXCH ST(2)
physicalRuntime_0047a70a:
    FSTP dword ptr [ESP + 0x5a4]
physicalRuntime_0047a711:
    FMULP ST(3), ST(0)
physicalRuntime_0047a713:
    FXCH ST(2)
physicalRuntime_0047a715:
    FADD dword ptr [ESP + 0x7c0]
physicalRuntime_0047a71c:
    FXCH ST(2)
physicalRuntime_0047a71e:
    FMUL dword ptr [EDI + EAX*0x8 + 0xd0]
physicalRuntime_0047a725:
    FADDP ST(2), ST(0)
physicalRuntime_0047a727:
    FMUL dword ptr [EDI + EAX*0x8 + 0xd4]
physicalRuntime_0047a72e:
    FADDP ST(1), ST(0)
physicalRuntime_0047a730:
    FSTP dword ptr [ESP + 0x5b0]
physicalRuntime_0047a737:
    MOV EDX,dword ptr [ESP + 0x584]
physicalRuntime_0047a73e:
    MOV EAX,dword ptr [ESP + 0x588]
physicalRuntime_0047a745:
    MOV dword ptr [ESP + 0x794],EDX
physicalRuntime_0047a74c:
    MOV dword ptr [ESP + 0x798],EAX
physicalRuntime_0047a753:
    MOV EAX,dword ptr [ESP + 0x58c]
physicalRuntime_0047a75a:
    MOV dword ptr [ESP + 0x79c],EAX
physicalRuntime_0047a761:
    MOV EAX,dword ptr [ESP + 0x590]
physicalRuntime_0047a768:
    MOV dword ptr [ESP + 0x7a0],EAX
physicalRuntime_0047a76f:
    MOV EAX,dword ptr [ESP + 0x594]
physicalRuntime_0047a776:
    MOV dword ptr [ESP + 0x7a4],EAX
physicalRuntime_0047a77d:
    MOV EAX,dword ptr [ESP + 0x598]
physicalRuntime_0047a784:
    MOV dword ptr [ESP + 0x7a8],EAX
physicalRuntime_0047a78b:
    MOV EAX,dword ptr [ESP + 0x59c]
physicalRuntime_0047a792:
    MOV dword ptr [ESP + 0x7ac],EAX
physicalRuntime_0047a799:
    MOV EAX,dword ptr [ESP + 0x5a0]
physicalRuntime_0047a7a0:
    MOV dword ptr [ESP + 0x7b0],EAX
physicalRuntime_0047a7a7:
    MOV EAX,dword ptr [ESP + 0x5a4]
physicalRuntime_0047a7ae:
    MOV dword ptr [ESP + 0x7b4],EAX
physicalRuntime_0047a7b5:
    MOV EAX,dword ptr [ESP + 0x5a8]
physicalRuntime_0047a7bc:
    MOV dword ptr [ESP + 0x7b8],EAX
physicalRuntime_0047a7c3:
    MOV EAX,dword ptr [ESP + 0x5ac]
physicalRuntime_0047a7ca:
    MOV dword ptr [ESP + 0x7bc],EAX
physicalRuntime_0047a7d1:
    MOV EAX,dword ptr [ESP + 0x5b0]
physicalRuntime_0047a7d8:
    MOV dword ptr [ESP + 0x7c0],EAX
physicalRuntime_0047a7df:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_0047a7e3:
    CMP EAX,dword ptr [EBX + 0x22c]
physicalRuntime_0047a7e9:
    JNZ physicalRuntime_0047a97e
physicalRuntime_0047a7ef:
    FLD dword ptr [ESP + 0x794]
physicalRuntime_0047a7f6:
    FMUL dword ptr [EBX + 0x198]
physicalRuntime_0047a7fc:
    FADD dword ptr [ESP + 0x7b8]
physicalRuntime_0047a803:
    FLD dword ptr [ESP + 0x7a0]
physicalRuntime_0047a80a:
    FMUL dword ptr [EBX + 0x19c]
physicalRuntime_0047a810:
    FADDP ST(1), ST(0)
physicalRuntime_0047a812:
    FLD dword ptr [ESP + 0x7ac]
physicalRuntime_0047a819:
    FMUL dword ptr [EBX + 0x1a0]
physicalRuntime_0047a81f:
    FADDP ST(1), ST(0)
physicalRuntime_0047a821:
    FSTP dword ptr [ESP + 0x4f4]
physicalRuntime_0047a828:
    FLD dword ptr [ESP + 0x798]
physicalRuntime_0047a82f:
    FMUL dword ptr [EBX + 0x198]
physicalRuntime_0047a835:
    FADD dword ptr [ESP + 0x7bc]
physicalRuntime_0047a83c:
    FLD dword ptr [ESP + 0x7a4]
physicalRuntime_0047a843:
    FMUL dword ptr [EBX + 0x19c]
physicalRuntime_0047a849:
    FADDP ST(1), ST(0)
physicalRuntime_0047a84b:
    FLD dword ptr [ESP + 0x7b0]
physicalRuntime_0047a852:
    FMUL dword ptr [EBX + 0x1a0]
physicalRuntime_0047a858:
    FADDP ST(1), ST(0)
physicalRuntime_0047a85a:
    FSTP dword ptr [ESP + 0x4f8]
physicalRuntime_0047a861:
    FLD dword ptr [ESP + 0x79c]
physicalRuntime_0047a868:
    FMUL dword ptr [EBX + 0x198]
physicalRuntime_0047a86e:
    FADD dword ptr [ESP + 0x7c0]
physicalRuntime_0047a875:
    FLD dword ptr [ESP + 0x7a8]
physicalRuntime_0047a87c:
    FMUL dword ptr [EBX + 0x19c]
physicalRuntime_0047a882:
    FADDP ST(1), ST(0)
physicalRuntime_0047a884:
    FLD dword ptr [ESP + 0x7b4]
physicalRuntime_0047a88b:
    FMUL dword ptr [EBX + 0x1a0]
physicalRuntime_0047a891:
    FADDP ST(1), ST(0)
physicalRuntime_0047a893:
    FSTP dword ptr [ESP + 0x4fc]
physicalRuntime_0047a89a:
    MOV EAX,dword ptr [ESP + 0x4f4]
physicalRuntime_0047a8a1:
    MOV dword ptr [EBX + 0x180],EAX
physicalRuntime_0047a8a7:
    MOV EDX,dword ptr [ESP + 0x4f8]
physicalRuntime_0047a8ae:
    MOV dword ptr [EBX + 0x184],EDX
physicalRuntime_0047a8b4:
    MOV EAX,dword ptr [ESP + 0x4fc]
physicalRuntime_0047a8bb:
    MOV dword ptr [EBX + 0x188],EAX
physicalRuntime_0047a8c1:
    FLD dword ptr [ESP + 0x794]
physicalRuntime_0047a8c8:
    FMUL dword ptr [EBX + 0x1a4]
physicalRuntime_0047a8ce:
    FLD dword ptr [ESP + 0x7a0]
physicalRuntime_0047a8d5:
    FMUL dword ptr [EBX + 0x1a8]
physicalRuntime_0047a8db:
    FADDP ST(1), ST(0)
physicalRuntime_0047a8dd:
    FLD dword ptr [ESP + 0x7ac]
physicalRuntime_0047a8e4:
    FMUL dword ptr [EBX + 0x1ac]
physicalRuntime_0047a8ea:
    FADDP ST(1), ST(0)
physicalRuntime_0047a8ec:
    FSTP dword ptr [ESP + 0x4e8]
physicalRuntime_0047a8f3:
    FLD dword ptr [ESP + 0x798]
physicalRuntime_0047a8fa:
    FMUL dword ptr [EBX + 0x1a4]
physicalRuntime_0047a900:
    FLD dword ptr [ESP + 0x7a4]
physicalRuntime_0047a907:
    FMUL dword ptr [EBX + 0x1a8]
physicalRuntime_0047a90d:
    FADDP ST(1), ST(0)
physicalRuntime_0047a90f:
    FLD dword ptr [ESP + 0x7b0]
physicalRuntime_0047a916:
    FMUL dword ptr [EBX + 0x1ac]
physicalRuntime_0047a91c:
    FADDP ST(1), ST(0)
physicalRuntime_0047a91e:
    FSTP dword ptr [ESP + 0x4ec]
physicalRuntime_0047a925:
    FLD dword ptr [ESP + 0x79c]
physicalRuntime_0047a92c:
    FMUL dword ptr [EBX + 0x1a4]
physicalRuntime_0047a932:
    FLD dword ptr [ESP + 0x7a8]
physicalRuntime_0047a939:
    FMUL dword ptr [EBX + 0x1a8]
physicalRuntime_0047a93f:
    FADDP ST(1), ST(0)
physicalRuntime_0047a941:
    FLD dword ptr [ESP + 0x7b4]
physicalRuntime_0047a948:
    FMUL dword ptr [EBX + 0x1ac]
physicalRuntime_0047a94e:
    FADDP ST(1), ST(0)
physicalRuntime_0047a950:
    FSTP dword ptr [ESP + 0x4f0]
physicalRuntime_0047a957:
    MOV EAX,dword ptr [ESP + 0x4e8]
physicalRuntime_0047a95e:
    MOV dword ptr [EBX + 0x18c],EAX
physicalRuntime_0047a964:
    MOV EAX,dword ptr [ESP + 0x4ec]
physicalRuntime_0047a96b:
    MOV dword ptr [EBX + 0x190],EAX
physicalRuntime_0047a971:
    MOV EAX,dword ptr [ESP + 0x4f0]
physicalRuntime_0047a978:
    MOV dword ptr [EBX + 0x194],EAX
physicalRuntime_0047a97e:
    MOV EAX,dword ptr [ESP + 0x794]
physicalRuntime_0047a985:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_0047a989:
    LEA ESI,[EDI + ESI*0x1 + 0xe8]
physicalRuntime_0047a990:
    MOV dword ptr [EDI + EDX*0x8 + 0x40],EAX
physicalRuntime_0047a994:
    MOV EAX,dword ptr [ESP + 0x798]
physicalRuntime_0047a99b:
    MOV dword ptr [EDI + EDX*0x8 + 0x44],EAX
physicalRuntime_0047a99f:
    MOV EAX,dword ptr [ESP + 0x79c]
physicalRuntime_0047a9a6:
    MOV dword ptr [EDI + EDX*0x8 + 0x48],EAX
physicalRuntime_0047a9aa:
    MOV EAX,dword ptr [ESP + 0x7a0]
physicalRuntime_0047a9b1:
    MOV dword ptr [EDI + EDX*0x8 + 0x4c],EAX
physicalRuntime_0047a9b5:
    MOV EAX,dword ptr [ESP + 0x7a4]
physicalRuntime_0047a9bc:
    MOV dword ptr [EDI + EDX*0x8 + 0x50],EAX
physicalRuntime_0047a9c0:
    MOV EAX,dword ptr [ESP + 0x7a8]
physicalRuntime_0047a9c7:
    MOV dword ptr [EDI + EDX*0x8 + 0x54],EAX
physicalRuntime_0047a9cb:
    MOV EAX,dword ptr [ESP + 0x7ac]
physicalRuntime_0047a9d2:
    MOV dword ptr [EDI + EDX*0x8 + 0x58],EAX
physicalRuntime_0047a9d6:
    MOV EAX,dword ptr [ESP + 0x7b0]
physicalRuntime_0047a9dd:
    MOV dword ptr [EDI + EDX*0x8 + 0x5c],EAX
physicalRuntime_0047a9e1:
    MOV EAX,dword ptr [ESP + 0x7b4]
physicalRuntime_0047a9e8:
    MOV dword ptr [EDI + EDX*0x8 + 0x60],EAX
physicalRuntime_0047a9ec:
    MOV EAX,dword ptr [ESP + 0x7b8]
physicalRuntime_0047a9f3:
    MOV dword ptr [EDI + EDX*0x8 + 0x64],EAX
physicalRuntime_0047a9f7:
    MOV EAX,dword ptr [ESP + 0x7bc]
physicalRuntime_0047a9fe:
    MOV dword ptr [EDI + EDX*0x8 + 0x68],EAX
physicalRuntime_0047aa02:
    MOV EAX,dword ptr [ESP + 0x7c0]
physicalRuntime_0047aa09:
    MOV dword ptr [EDI + EDX*0x8 + 0x6c],EAX
physicalRuntime_0047aa0d:
    MOV EAX,0x7f7fffff
physicalRuntime_0047aa12:
    MOV dword ptr [ESP + 0x610],EAX
physicalRuntime_0047aa19:
    MOV dword ptr [ESP + 0x614],EAX
physicalRuntime_0047aa20:
    MOV dword ptr [ESP + 0x618],EAX
physicalRuntime_0047aa27:
    MOV EAX,0xff7fffff
physicalRuntime_0047aa2c:
    MOV dword ptr [ESP + 0x7c4],0x7f7fffff
physicalRuntime_0047aa37:
    MOV dword ptr [ESP + 0x7c8],0x7f7fffff
physicalRuntime_0047aa42:
    MOV dword ptr [ESP + 0x7cc],0x7f7fffff
physicalRuntime_0047aa4d:
    MOV dword ptr [ESP + 0x604],EAX
physicalRuntime_0047aa54:
    MOV dword ptr [ESP + 0x608],EAX
physicalRuntime_0047aa5b:
    MOV dword ptr [ESP + 0x60c],EAX
physicalRuntime_0047aa62:
    MOV dword ptr [ESP + 0x7d0],0xff7fffff
physicalRuntime_0047aa6d:
    MOV dword ptr [ESP + 0x7d4],0xff7fffff
physicalRuntime_0047aa78:
    MOV dword ptr [ESP + 0x7d8],0xff7fffff
physicalRuntime_0047aa83:
    FLD dword ptr [ESI]
physicalRuntime_0047aa85:
    FCOMP dword ptr [ESI + 0xc]
physicalRuntime_0047aa88:
    FNSTSW AX
physicalRuntime_0047aa8a:
    SAHF
physicalRuntime_0047aa8b:
    JA physicalRuntime_0047aaa3
physicalRuntime_0047aa8d:
    FLD dword ptr [ESI + 0x4]
physicalRuntime_0047aa90:
    FCOMP dword ptr [ESI + 0x10]
physicalRuntime_0047aa93:
    FNSTSW AX
physicalRuntime_0047aa95:
    SAHF
physicalRuntime_0047aa96:
    JA physicalRuntime_0047aaa3
physicalRuntime_0047aa98:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_0047aa9b:
    FCOMP dword ptr [ESI + 0x14]
physicalRuntime_0047aa9e:
    FNSTSW AX
physicalRuntime_0047aaa0:
    SAHF
physicalRuntime_0047aaa1:
    JBE physicalRuntime_0047aaaa
physicalRuntime_0047aaa3:
    MOV EAX,0x1
physicalRuntime_0047aaa8:
    JMP physicalRuntime_0047aaac
physicalRuntime_0047aaaa:
    XOR EAX,EAX
physicalRuntime_0047aaac:
    TEST EAX,EAX
physicalRuntime_0047aaae:
    JNZ physicalRuntime_0047aded
physicalRuntime_0047aab4:
    XOR EAX,EAX
physicalRuntime_0047aab6:
    LEA EDX,[ESI + 0x8]
physicalRuntime_0047aab9:
    LEA ECX,[ESI + 0x14]
physicalRuntime_0047aabc:
    MOV dword ptr [ESP + 0xec],EDX
physicalRuntime_0047aac3:
    MOV EDX,ESI
physicalRuntime_0047aac5:
    MOV dword ptr [ESP + 0x74],ECX
physicalRuntime_0047aac9:
    MOV dword ptr [ESP + 0x38],EDI
physicalRuntime_0047aacd:
    MOV dword ptr [ESP + 0x1c],EBX
physicalRuntime_0047aad1:
    LEA ECX,[ESI + 0x4]
physicalRuntime_0047aad4:
    LEA EBX,[ESI + 0x1c]
physicalRuntime_0047aad7:
    MOV dword ptr [ESP + 0x40],ESI
physicalRuntime_0047aadb:
    MOV dword ptr [ESP + 0x78],EBX
physicalRuntime_0047aadf:
    MOV dword ptr [ESP + 0x7c],EAX
physicalRuntime_0047aae3:
    MOV ESI,dword ptr [EDX]
physicalRuntime_0047aae5:
    MOV EDI,dword ptr [ECX]
physicalRuntime_0047aae7:
    MOV EBX,dword ptr [ESP + 0xec]
physicalRuntime_0047aaee:
    FLD dword ptr [EDX]
physicalRuntime_0047aaf0:
    MOV EAX,dword ptr [EBX]
physicalRuntime_0047aaf2:
    FLD dword ptr [ECX]
physicalRuntime_0047aaf4:
    FLD dword ptr [EBX]
physicalRuntime_0047aaf6:
    MOV dword ptr [ESP + 0x830],ESI
physicalRuntime_0047aafd:
    MOV dword ptr [ESP + 0x834],EDI
physicalRuntime_0047ab04:
    MOV dword ptr [ESP + 0x838],EAX
physicalRuntime_0047ab0b:
    FXCH ST(2)
physicalRuntime_0047ab0d:
    FMUL dword ptr [ESP + 0x794]
physicalRuntime_0047ab14:
    FADD dword ptr [ESP + 0x7b8]
physicalRuntime_0047ab1b:
    FXCH ST(1)
physicalRuntime_0047ab1d:
    FMUL dword ptr [ESP + 0x7a0]
physicalRuntime_0047ab24:
    FADDP ST(1), ST(0)
physicalRuntime_0047ab26:
    FXCH ST(1)
physicalRuntime_0047ab28:
    FMUL dword ptr [ESP + 0x7ac]
physicalRuntime_0047ab2f:
    FADDP ST(1), ST(0)
physicalRuntime_0047ab31:
    FST dword ptr [ESP + 0x800]
physicalRuntime_0047ab38:
    FLD dword ptr [ESP + 0x798]
physicalRuntime_0047ab3f:
    FMUL dword ptr [ESP + 0x830]
physicalRuntime_0047ab46:
    FADD dword ptr [ESP + 0x7bc]
physicalRuntime_0047ab4d:
    FLD dword ptr [ESP + 0x7a4]
physicalRuntime_0047ab54:
    FMUL dword ptr [ESP + 0x834]
physicalRuntime_0047ab5b:
    FADDP ST(1), ST(0)
physicalRuntime_0047ab5d:
    FLD dword ptr [ESP + 0x7b0]
physicalRuntime_0047ab64:
    FMUL dword ptr [ESP + 0x838]
physicalRuntime_0047ab6b:
    FADDP ST(1), ST(0)
physicalRuntime_0047ab6d:
    FSTP dword ptr [ESP + 0x804]
physicalRuntime_0047ab74:
    FLD dword ptr [ESP + 0x79c]
physicalRuntime_0047ab7b:
    FMUL dword ptr [ESP + 0x830]
physicalRuntime_0047ab82:
    FADD dword ptr [ESP + 0x7c0]
physicalRuntime_0047ab89:
    FLD dword ptr [ESP + 0x7a8]
physicalRuntime_0047ab90:
    FMUL dword ptr [ESP + 0x834]
physicalRuntime_0047ab97:
    FADDP ST(1), ST(0)
physicalRuntime_0047ab99:
    FLD dword ptr [ESP + 0x7b4]
physicalRuntime_0047aba0:
    FMUL dword ptr [ESP + 0x838]
physicalRuntime_0047aba7:
    FADDP ST(1), ST(0)
physicalRuntime_0047aba9:
    FSTP dword ptr [ESP + 0x808]
physicalRuntime_0047abb0:
    FLD dword ptr [ESP + 0x7c4]
physicalRuntime_0047abb7:
    FCOM ST(1)
physicalRuntime_0047abb9:
    FNSTSW AX
physicalRuntime_0047abbb:
    SAHF
physicalRuntime_0047abbc:
    FXCH ST(1)
physicalRuntime_0047abbe:
    JBE physicalRuntime_0047abc2
physicalRuntime_0047abc0:
    FST ST(1)
physicalRuntime_0047abc2:
    FXCH ST(1)
physicalRuntime_0047abc4:
    FSTP dword ptr [ESP + 0x7c4]
physicalRuntime_0047abcb:
    FLD dword ptr [ESP + 0x7d0]
physicalRuntime_0047abd2:
    FCOM ST(1)
physicalRuntime_0047abd4:
    FNSTSW AX
physicalRuntime_0047abd6:
    SAHF
physicalRuntime_0047abd7:
    JC physicalRuntime_0047abdb
physicalRuntime_0047abd9:
    FST ST(1)
physicalRuntime_0047abdb:
    FSTP ST(0)
physicalRuntime_0047abdd:
    FST dword ptr [ESP + 0x7d0]
physicalRuntime_0047abe4:
    FLD dword ptr [ESP + 0x804]
physicalRuntime_0047abeb:
    FLD dword ptr [ESP + 0x7c8]
physicalRuntime_0047abf2:
    FCOM ST(1)
physicalRuntime_0047abf4:
    FNSTSW AX
physicalRuntime_0047abf6:
    SAHF
physicalRuntime_0047abf7:
    FXCH ST(1)
physicalRuntime_0047abf9:
    JBE physicalRuntime_0047abfd
physicalRuntime_0047abfb:
    FST ST(1)
physicalRuntime_0047abfd:
    FXCH ST(1)
physicalRuntime_0047abff:
    FSTP dword ptr [ESP + 0x7c8]
physicalRuntime_0047ac06:
    FLD dword ptr [ESP + 0x7d4]
physicalRuntime_0047ac0d:
    FCOM ST(1)
physicalRuntime_0047ac0f:
    FNSTSW AX
physicalRuntime_0047ac11:
    SAHF
physicalRuntime_0047ac12:
    JC physicalRuntime_0047ac16
physicalRuntime_0047ac14:
    FST ST(1)
physicalRuntime_0047ac16:
    FSTP ST(0)
physicalRuntime_0047ac18:
    FST dword ptr [ESP + 0x7d4]
physicalRuntime_0047ac1f:
    FLD dword ptr [ESP + 0x808]
physicalRuntime_0047ac26:
    FLD dword ptr [ESP + 0x7cc]
physicalRuntime_0047ac2d:
    FCOM ST(1)
physicalRuntime_0047ac2f:
    FNSTSW AX
physicalRuntime_0047ac31:
    SAHF
physicalRuntime_0047ac32:
    FXCH ST(1)
physicalRuntime_0047ac34:
    JBE physicalRuntime_0047ac38
physicalRuntime_0047ac36:
    FST ST(1)
physicalRuntime_0047ac38:
    FXCH ST(1)
physicalRuntime_0047ac3a:
    FSTP dword ptr [ESP + 0x7cc]
physicalRuntime_0047ac41:
    FLD dword ptr [ESP + 0x7d8]
physicalRuntime_0047ac48:
    FCOM ST(1)
physicalRuntime_0047ac4a:
    FNSTSW AX
physicalRuntime_0047ac4c:
    SAHF
physicalRuntime_0047ac4d:
    JC physicalRuntime_0047ac51
physicalRuntime_0047ac4f:
    FST ST(1)
physicalRuntime_0047ac51:
    FSTP ST(0)
physicalRuntime_0047ac53:
    MOV EAX,dword ptr [ESP + 0x74]
physicalRuntime_0047ac57:
    FST dword ptr [ESP + 0x7d8]
physicalRuntime_0047ac5e:
    MOV EBX,dword ptr [EDX]
physicalRuntime_0047ac60:
    MOV ESI,dword ptr [ECX]
physicalRuntime_0047ac62:
    FLD dword ptr [EDX]
physicalRuntime_0047ac64:
    MOV EDI,dword ptr [EAX]
physicalRuntime_0047ac66:
    FLD dword ptr [ECX]
physicalRuntime_0047ac68:
    FLD dword ptr [EAX]
physicalRuntime_0047ac6a:
    MOV dword ptr [ESP + 0x824],EBX
physicalRuntime_0047ac71:
    MOV dword ptr [ESP + 0x828],ESI
physicalRuntime_0047ac78:
    MOV dword ptr [ESP + 0x82c],EDI
physicalRuntime_0047ac7f:
    FXCH ST(2)
physicalRuntime_0047ac81:
    FMUL dword ptr [ESP + 0x794]
physicalRuntime_0047ac88:
    FADD dword ptr [ESP + 0x7b8]
physicalRuntime_0047ac8f:
    FXCH ST(1)
physicalRuntime_0047ac91:
    FMUL dword ptr [ESP + 0x7a0]
physicalRuntime_0047ac98:
    FADDP ST(1), ST(0)
physicalRuntime_0047ac9a:
    FXCH ST(1)
physicalRuntime_0047ac9c:
    FMUL dword ptr [ESP + 0x7ac]
physicalRuntime_0047aca3:
    FADDP ST(1), ST(0)
physicalRuntime_0047aca5:
    FST dword ptr [ESP + 0x7f4]
physicalRuntime_0047acac:
    FLD dword ptr [ESP + 0x798]
physicalRuntime_0047acb3:
    FMUL dword ptr [ESP + 0x824]
physicalRuntime_0047acba:
    FADD dword ptr [ESP + 0x7bc]
physicalRuntime_0047acc1:
    FLD dword ptr [ESP + 0x7a4]
physicalRuntime_0047acc8:
    FMUL dword ptr [ESP + 0x828]
physicalRuntime_0047accf:
    FADDP ST(1), ST(0)
physicalRuntime_0047acd1:
    FLD dword ptr [ESP + 0x7b0]
physicalRuntime_0047acd8:
    FMUL dword ptr [ESP + 0x82c]
physicalRuntime_0047acdf:
    FADDP ST(1), ST(0)
physicalRuntime_0047ace1:
    FSTP dword ptr [ESP + 0x7f8]
physicalRuntime_0047ace8:
    FLD dword ptr [ESP + 0x79c]
physicalRuntime_0047acef:
    FMUL dword ptr [ESP + 0x824]
physicalRuntime_0047acf6:
    FADD dword ptr [ESP + 0x7c0]
physicalRuntime_0047acfd:
    FLD dword ptr [ESP + 0x7a8]
physicalRuntime_0047ad04:
    FMUL dword ptr [ESP + 0x828]
physicalRuntime_0047ad0b:
    FADDP ST(1), ST(0)
physicalRuntime_0047ad0d:
    FLD dword ptr [ESP + 0x7b4]
physicalRuntime_0047ad14:
    FMUL dword ptr [ESP + 0x82c]
physicalRuntime_0047ad1b:
    FADDP ST(1), ST(0)
physicalRuntime_0047ad1d:
    FSTP dword ptr [ESP + 0x7fc]
physicalRuntime_0047ad24:
    FLD dword ptr [ESP + 0x7c4]
physicalRuntime_0047ad2b:
    FCOM ST(1)
physicalRuntime_0047ad2d:
    FNSTSW AX
physicalRuntime_0047ad2f:
    SAHF
physicalRuntime_0047ad30:
    FXCH ST(1)
physicalRuntime_0047ad32:
    FCOM ST(4)
physicalRuntime_0047ad34:
    FNSTSW AX
physicalRuntime_0047ad36:
    JBE physicalRuntime_0047ad3a
physicalRuntime_0047ad38:
    FST ST(1)
physicalRuntime_0047ad3a:
    SAHF
physicalRuntime_0047ad3b:
    MOV EBX,dword ptr [ESP + 0x78]
physicalRuntime_0047ad3f:
    FXCH ST(1)
physicalRuntime_0047ad41:
    FSTP dword ptr [ESP + 0x7c4]
physicalRuntime_0047ad48:
    FXCH ST(3)
physicalRuntime_0047ad4a:
    JA physicalRuntime_0047ad4e
physicalRuntime_0047ad4c:
    FST ST(3)
physicalRuntime_0047ad4e:
    FSTP ST(0)
physicalRuntime_0047ad50:
    FXCH ST(2)
physicalRuntime_0047ad52:
    FSTP dword ptr [ESP + 0x7d0]
physicalRuntime_0047ad59:
    ADD ECX,0xc
physicalRuntime_0047ad5c:
    FLD dword ptr [ESP + 0x7f8]
physicalRuntime_0047ad63:
    FLD dword ptr [ESP + 0x7c8]
physicalRuntime_0047ad6a:
    FCOM ST(1)
physicalRuntime_0047ad6c:
    FNSTSW AX
physicalRuntime_0047ad6e:
    SAHF
physicalRuntime_0047ad6f:
    FXCH ST(1)
physicalRuntime_0047ad71:
    FCOM ST(2)
physicalRuntime_0047ad73:
    FNSTSW AX
physicalRuntime_0047ad75:
    JBE physicalRuntime_0047ad79
physicalRuntime_0047ad77:
    FST ST(1)
physicalRuntime_0047ad79:
    SAHF
physicalRuntime_0047ad7a:
    FXCH ST(1)
physicalRuntime_0047ad7c:
    FSTP dword ptr [ESP + 0x7c8]
physicalRuntime_0047ad83:
    FXCH ST(1)
physicalRuntime_0047ad85:
    JA physicalRuntime_0047ad89
physicalRuntime_0047ad87:
    FST ST(1)
physicalRuntime_0047ad89:
    FSTP ST(0)
physicalRuntime_0047ad8b:
    FSTP dword ptr [ESP + 0x7d4]
physicalRuntime_0047ad92:
    FLD dword ptr [ESP + 0x7fc]
physicalRuntime_0047ad99:
    FLD dword ptr [ESP + 0x7cc]
physicalRuntime_0047ada0:
    FCOM ST(1)
physicalRuntime_0047ada2:
    FNSTSW AX
physicalRuntime_0047ada4:
    SAHF
physicalRuntime_0047ada5:
    FXCH ST(1)
physicalRuntime_0047ada7:
    JBE physicalRuntime_0047adab
physicalRuntime_0047ada9:
    FST ST(1)
physicalRuntime_0047adab:
    FCOM ST(2)
physicalRuntime_0047adad:
    FNSTSW AX
physicalRuntime_0047adaf:
    SAHF
physicalRuntime_0047adb0:
    FXCH ST(1)
physicalRuntime_0047adb2:
    FSTP dword ptr [ESP + 0x7cc]
physicalRuntime_0047adb9:
    FXCH ST(1)
physicalRuntime_0047adbb:
    JA physicalRuntime_0047adbf
physicalRuntime_0047adbd:
    FST ST(1)
physicalRuntime_0047adbf:
    FSTP ST(0)
physicalRuntime_0047adc1:
    FSTP dword ptr [ESP + 0x7d8]
physicalRuntime_0047adc8:
    CMP EBX,ECX
physicalRuntime_0047adca:
    JA physicalRuntime_0047aae3
physicalRuntime_0047add0:
    MOV ESI,dword ptr [ESP + 0x40]
physicalRuntime_0047add4:
    MOV EAX,dword ptr [ESP + 0x7c]
physicalRuntime_0047add8:
    ADD EDX,0xc
physicalRuntime_0047addb:
    INC EAX
physicalRuntime_0047addc:
    CMP EAX,0x2
physicalRuntime_0047addf:
    JL physicalRuntime_0047aad1
physicalRuntime_0047ade5:
    MOV EDI,dword ptr [ESP + 0x38]
physicalRuntime_0047ade9:
    MOV EBX,dword ptr [ESP + 0x1c]
physicalRuntime_0047aded:
    MOV ECX,dword ptr [EBX + 0x234]
physicalRuntime_0047adf3:
    LEA EDX,[ESP + 0x7c4]
physicalRuntime_0047adfa:
    CALL Native00467b3c
physicalRuntime_0047adff:
    LEA EAX,[ESP + 0x794]
physicalRuntime_0047ae06:
    PUSH dword ptr [EBX + 0x108]
physicalRuntime_0047ae0c:
    PUSH EAX
physicalRuntime_0047ae0d:
    MOV ECX,dword ptr [ESP + 0x44]
physicalRuntime_0047ae11:
    CALL Native0046f868
physicalRuntime_0047ae16:
    JMP physicalRuntime_0047ae1f
physicalRuntime_0047ae18:
    LEA ESI,[EDI + ESI*0x1 + 0xe8]
physicalRuntime_0047ae1f:
    CALL Native004829c8
physicalRuntime_0047ae24:
    TEST dword ptr [EBX + 0x250],0x4000
physicalRuntime_0047ae2e:
    MOV EDX,0x0
physicalRuntime_0047ae33:
    MOV EAX,dword ptr [ESP + 0x28]
physicalRuntime_0047ae37:
    SETNZ DL
physicalRuntime_0047ae3a:
    MOV dword ptr [ESP + 0x18],EDX
physicalRuntime_0047ae3e:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931254]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0047ae44:
    CMP EAX,EDX
physicalRuntime_0047ae46:
    JGE physicalRuntime_0047e94e
physicalRuntime_0047ae4c:
    MOV dword ptr [ESP + 0x40],ESI
physicalRuntime_0047ae50:
    MOV dword ptr [ESP + 0x38],EDI
physicalRuntime_0047ae54:
    MOV dword ptr [ESP + 0x1c],EBX
physicalRuntime_0047ae58:
    MOV EDI,EAX
physicalRuntime_0047ae5a:
    MOV EBX,dword ptr [ESP + 0x18]
physicalRuntime_0047ae5e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931258]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0047ae64:
    MOV ESI,dword ptr [ECX + EDI*0x4]
physicalRuntime_0047ae67:
    TEST ESI,ESI
physicalRuntime_0047ae69:
    JZ physicalRuntime_0047e939
physicalRuntime_0047ae6f:
    TEST EBX,EBX
physicalRuntime_0047ae71:
    JZ physicalRuntime_0047ae83
physicalRuntime_0047ae73:
    TEST dword ptr [ESI + 0x250],0x4000
physicalRuntime_0047ae7d:
    JNZ physicalRuntime_0047e939
physicalRuntime_0047ae83:
    MOV EAX,dword ptr [ESI + 0x104]
physicalRuntime_0047ae89:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a754]
    CMP EAX,dword ptr [EDX]
    POP EDX
physicalRuntime_0047ae8f:
    JZ physicalRuntime_0047e939
physicalRuntime_0047ae95:
    MOV ECX,ESI
physicalRuntime_0047ae97:
    CALL Native00482c40
physicalRuntime_0047ae9c:
    TEST dword ptr [ESI + 0x250],0x800
physicalRuntime_0047aea6:
    JZ physicalRuntime_0047b14b
physicalRuntime_0047aeac:
    LEA EDX,[ESP + 0x56c]
physicalRuntime_0047aeb3:
    MOV ECX,ESI
physicalRuntime_0047aeb5:
    PUSH EDX
physicalRuntime_0047aeb6:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_0047aebb:
    FLD dword ptr [ESI + 0x1b0]
physicalRuntime_0047aec1:
    LEA EDX,[ESP + 0x560]
physicalRuntime_0047aec8:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_0047aecf:
    FLD dword ptr [ESP + 0x56c]
physicalRuntime_0047aed6:
    FSTP dword ptr [ESP + 0xbc]
physicalRuntime_0047aedd:
    FLD dword ptr [ESP + 0x570]
physicalRuntime_0047aee4:
    FSTP dword ptr [ESP + 0xc4]
physicalRuntime_0047aeeb:
    FLD dword ptr [ESP + 0x574]
physicalRuntime_0047aef2:
    FSTP dword ptr [ESP + 0xc0]
physicalRuntime_0047aef9:
    PUSH EDX
physicalRuntime_0047aefa:
    MOV ECX,dword ptr [ESP + 0x20]
physicalRuntime_0047aefe:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_0047af03:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_0047af07:
    MOV ECX,ESI
physicalRuntime_0047af09:
    FLD dword ptr [EDX + 0x1b0]
physicalRuntime_0047af0f:
    LEA EDX,[ESP + 0x5f0]
physicalRuntime_0047af16:
    FSTP dword ptr [ESP + 0xc8]
physicalRuntime_0047af1d:
    FLD dword ptr [ESP + 0x560]
physicalRuntime_0047af24:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_0047af2b:
    FLD dword ptr [ESP + 0x564]
physicalRuntime_0047af32:
    FSTP dword ptr [ESP + 0xd0]
physicalRuntime_0047af39:
    FLD dword ptr [ESP + 0x568]
physicalRuntime_0047af40:
    FSTP dword ptr [ESP + 0xcc]
physicalRuntime_0047af47:
    PUSH EDX
physicalRuntime_0047af48:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_0047af4d:
    FLD dword ptr [ESP + 0x5f0]
physicalRuntime_0047af54:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_0047af58:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799c0]
    FSUB dword ptr [EDX]
    POP EDX
physicalRuntime_0047af5e:
    FMUL st(0), ST(0)
physicalRuntime_0047af60:
    FLD dword ptr [ESP + 0x5f4]
physicalRuntime_0047af67:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799c4]
    FSUB dword ptr [EDX]
    POP EDX
physicalRuntime_0047af6d:
    FLD dword ptr [ESP + 0x5f8]
physicalRuntime_0047af74:
    FXCH ST(1)
physicalRuntime_0047af76:
    FMUL st(0), ST(0)
physicalRuntime_0047af78:
    FADDP ST(2), ST(0)
physicalRuntime_0047af7a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799c8]
    FSUB dword ptr [EDX]
    POP EDX
physicalRuntime_0047af80:
    FMUL st(0), ST(0)
physicalRuntime_0047af82:
    FADDP ST(1), ST(0)
physicalRuntime_0047af84:
    FLD dword ptr [EDX + 0x124]
physicalRuntime_0047af8a:
    FMUL qword ptr [physicalRuntimeConstant008fa9c0]
physicalRuntime_0047af90:
    FCOMPP
physicalRuntime_0047af92:
    FNSTSW AX
physicalRuntime_0047af94:
    SAHF
physicalRuntime_0047af95:
    JNC physicalRuntime_0047afa2
physicalRuntime_0047af97:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931254]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0047af9d:
    JMP physicalRuntime_0047e939
physicalRuntime_0047afa2:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047afa8:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_0047afaf:
    FCOMP ST(1)
physicalRuntime_0047afb1:
    FNSTSW AX
physicalRuntime_0047afb3:
    SAHF
physicalRuntime_0047afb4:
    JC physicalRuntime_0047afc4
physicalRuntime_0047afb6:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_0047afbd:
    FCOMP ST(1)
physicalRuntime_0047afbf:
    FNSTSW AX
physicalRuntime_0047afc1:
    SAHF
physicalRuntime_0047afc2:
    JNC physicalRuntime_0047afca
physicalRuntime_0047afc4:
    FSTP ST(0)
physicalRuntime_0047afc6:
    XOR EAX,EAX
physicalRuntime_0047afc8:
    JMP physicalRuntime_0047b027
physicalRuntime_0047afca:
    FSTP ST(0)
physicalRuntime_0047afcc:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_0047afd3:
    XOR EDX,EDX
physicalRuntime_0047afd5:
    FADD dword ptr [ESP + 0xc8]
physicalRuntime_0047afdc:
    FMUL st(0), ST(0)
physicalRuntime_0047afde:
    FLD dword ptr [ESP + 0xbc]
physicalRuntime_0047afe5:
    FSUB dword ptr [ESP + 0xd4]
physicalRuntime_0047afec:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_0047aff3:
    FXCH ST(1)
physicalRuntime_0047aff5:
    FMUL st(0), ST(0)
physicalRuntime_0047aff7:
    FXCH ST(1)
physicalRuntime_0047aff9:
    FSUB dword ptr [ESP + 0xd0]
physicalRuntime_0047b000:
    FMUL st(0), ST(0)
physicalRuntime_0047b002:
    FADDP ST(1), ST(0)
physicalRuntime_0047b004:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_0047b00b:
    FSUB dword ptr [ESP + 0xcc]
physicalRuntime_0047b012:
    FMUL st(0), ST(0)
physicalRuntime_0047b014:
    FADDP ST(1), ST(0)
physicalRuntime_0047b016:
    FCOMPP
physicalRuntime_0047b018:
    FNSTSW AX
physicalRuntime_0047b01a:
    SAHF
physicalRuntime_0047b01b:
    MOV EAX,0x1
physicalRuntime_0047b020:
    JC physicalRuntime_0047b024
physicalRuntime_0047b022:
    MOV EAX,EDX
physicalRuntime_0047b024:
    MOVZX EAX,AL
physicalRuntime_0047b027:
    TEST EAX,EAX
physicalRuntime_0047b029:
    JZ physicalRuntime_0047b03b
physicalRuntime_0047b02b:
    LEA EDX,[ESI + 0x238]
physicalRuntime_0047b031:
    PUSH EDX
physicalRuntime_0047b032:
    MOV ECX,dword ptr [ESP + 0x30]
physicalRuntime_0047b036:
    CALL Native00482c4c
physicalRuntime_0047b03b:
    MOVZX EAX,AL
physicalRuntime_0047b03e:
    TEST EAX,EAX
physicalRuntime_0047b040:
    JZ physicalRuntime_0047b134
physicalRuntime_0047b046:
    MOV EDX,dword ptr [ESI + 0x250]
physicalRuntime_0047b04c:
    AND EDX,0xfffff7ff
physicalRuntime_0047b052:
    MOV ECX,ESI
physicalRuntime_0047b054:
    MOV dword ptr [ESI + 0x250],EDX
physicalRuntime_0047b05a:
    CALL Native00482a14
physicalRuntime_0047b05f:
    MOV EDX,dword ptr [ESI + 0x250]
physicalRuntime_0047b065:
    OR EDX,0x2
physicalRuntime_0047b068:
    TEST EDX,0x8000
physicalRuntime_0047b06e:
    JZ physicalRuntime_0047b081
physicalRuntime_0047b070:
    OR EDX,0x800
physicalRuntime_0047b076:
    MOV dword ptr [ESI + 0x250],EDX
physicalRuntime_0047b07c:
    JMP physicalRuntime_0047b134
physicalRuntime_0047b081:
    MOV dword ptr [ESI + 0x250],EDX
physicalRuntime_0047b087:
    XOR EAX,EAX
physicalRuntime_0047b089:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931244]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0047b08f:
    TEST ECX,ECX
physicalRuntime_0047b091:
    JLE physicalRuntime_0047b0a3
physicalRuntime_0047b093:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931248]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0047b099:
    CMP ESI,dword ptr [EDX + EAX*0x4]
physicalRuntime_0047b09c:
    JZ physicalRuntime_0047b0a3
physicalRuntime_0047b09e:
    INC EAX
physicalRuntime_0047b09f:
    CMP EAX,ECX
physicalRuntime_0047b0a1:
    JL physicalRuntime_0047b099
physicalRuntime_0047b0a3:
    DEC EAX
physicalRuntime_0047b0a4:
    TEST EAX,EAX
physicalRuntime_0047b0a6:
    JL physicalRuntime_0047b0ea
physicalRuntime_0047b0a8:
    MOV dword ptr [ESP + 0x44],EDI
physicalRuntime_0047b0ac:
    MOV EBX,EAX
physicalRuntime_0047b0ae:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931248]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0047b0b4:
    MOV EDI,dword ptr [EDX + EBX*0x4]
physicalRuntime_0047b0b7:
    TEST EDI,EDI
physicalRuntime_0047b0b9:
    JZ physicalRuntime_0047b0dd
physicalRuntime_0047b0bb:
    TEST dword ptr [EDI + 0x250],0x800
physicalRuntime_0047b0c5:
    JZ physicalRuntime_0047b0dd
physicalRuntime_0047b0c7:
    PUSH EBX
physicalRuntime_0047b0c8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931240]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0047b0cd:
    CALL Native00482a1c
physicalRuntime_0047b0d2:
    PUSH EDI
physicalRuntime_0047b0d3:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931240]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0047b0d8:
    CALL Native00482a68
physicalRuntime_0047b0dd:
    DEC EBX
physicalRuntime_0047b0de:
    TEST EBX,EBX
physicalRuntime_0047b0e0:
    JGE physicalRuntime_0047b0ae
physicalRuntime_0047b0e2:
    MOV EDI,dword ptr [ESP + 0x44]
physicalRuntime_0047b0e6:
    MOV EBX,dword ptr [ESP + 0x18]
physicalRuntime_0047b0ea:
    LEA EAX,[EDI + -0x1]
physicalRuntime_0047b0ed:
    TEST EAX,EAX
physicalRuntime_0047b0ef:
    JL physicalRuntime_0047b134
physicalRuntime_0047b0f1:
    MOV dword ptr [ESP + 0x48],ESI
physicalRuntime_0047b0f5:
    MOV EBX,EAX
physicalRuntime_0047b0f7:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931258]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0047b0fd:
    MOV ESI,dword ptr [EDX + EBX*0x4]
physicalRuntime_0047b100:
    TEST ESI,ESI
physicalRuntime_0047b102:
    JZ physicalRuntime_0047b127
physicalRuntime_0047b104:
    TEST dword ptr [ESI + 0x250],0x800
physicalRuntime_0047b10e:
    JZ physicalRuntime_0047b127
physicalRuntime_0047b110:
    PUSH EBX
physicalRuntime_0047b111:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931250]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0047b116:
    CALL Native00482a1c
physicalRuntime_0047b11b:
    PUSH ESI
physicalRuntime_0047b11c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931250]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0047b121:
    CALL Native00482a68
physicalRuntime_0047b126:
    DEC EDI
physicalRuntime_0047b127:
    DEC EBX
physicalRuntime_0047b128:
    TEST EBX,EBX
physicalRuntime_0047b12a:
    JGE physicalRuntime_0047b0f7
physicalRuntime_0047b12c:
    MOV ESI,dword ptr [ESP + 0x48]
physicalRuntime_0047b130:
    MOV EBX,dword ptr [ESP + 0x18]
physicalRuntime_0047b134:
    TEST dword ptr [ESI + 0x250],0x8000
physicalRuntime_0047b13e:
    JNZ physicalRuntime_0047b14b
physicalRuntime_0047b140:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931254]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0047b146:
    JMP physicalRuntime_0047e939
physicalRuntime_0047b14b:
    LEA EDX,[ESI + 0x238]
physicalRuntime_0047b151:
    PUSH EDX
physicalRuntime_0047b152:
    MOV ECX,dword ptr [ESP + 0x30]
physicalRuntime_0047b156:
    CALL Native00482c4c
physicalRuntime_0047b15b:
    MOVZX EAX,AL
physicalRuntime_0047b15e:
    TEST EAX,EAX
physicalRuntime_0047b160:
    JNZ physicalRuntime_0047b16d
physicalRuntime_0047b162:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931254]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0047b168:
    JMP physicalRuntime_0047e939
physicalRuntime_0047b16d:
    LEA EDX,[ESP + 0x38c]
physicalRuntime_0047b174:
    MOV ECX,ESI
physicalRuntime_0047b176:
    PUSH EDX
physicalRuntime_0047b177:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_0047b17c:
    FLD dword ptr [ESI + 0x1b0]
physicalRuntime_0047b182:
    FLD dword ptr [ESP + 0x38c]
physicalRuntime_0047b189:
    FLD dword ptr [ESP + 0x390]
physicalRuntime_0047b190:
    FLD dword ptr [ESP + 0x394]
physicalRuntime_0047b197:
    FXCH ST(3)
physicalRuntime_0047b199:
    FCOM dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047b19f:
    FNSTSW AX
physicalRuntime_0047b1a1:
    SAHF
physicalRuntime_0047b1a2:
    JC physicalRuntime_0047b255
physicalRuntime_0047b1a8:
    FLD dword ptr [physicalRuntimeConstant008faacc]
physicalRuntime_0047b1ae:
    FMULP ST(1), ST(0)
physicalRuntime_0047b1b0:
    FLD ST(2)
physicalRuntime_0047b1b2:
    FXCH ST(1)
physicalRuntime_0047b1b4:
    FMUL dword ptr [physicalRuntimeConstant008faad0]
physicalRuntime_0047b1ba:
    FSUB ST(1), ST(0)
physicalRuntime_0047b1bc:
    FLD ST(2)
physicalRuntime_0047b1be:
    FSUB st(0), ST(1)
physicalRuntime_0047b1c0:
    FLD ST(5)
physicalRuntime_0047b1c2:
    FSUB st(0), ST(2)
physicalRuntime_0047b1c4:
    FXCH ST(3)
physicalRuntime_0047b1c6:
    FSTP dword ptr [ESP + 0x368]
physicalRuntime_0047b1cd:
    MOV EDX,dword ptr [ESP + 0x368]
physicalRuntime_0047b1d4:
    FXCH ST(1)
physicalRuntime_0047b1d6:
    FADD ST(4), ST(0)
physicalRuntime_0047b1d8:
    FXCH ST(1)
physicalRuntime_0047b1da:
    FSTP dword ptr [ESP + 0x36c]
physicalRuntime_0047b1e1:
    FADD ST(2), ST(0)
physicalRuntime_0047b1e3:
    FADDP ST(4), ST(0)
physicalRuntime_0047b1e5:
    FSTP dword ptr [ESP + 0x370]
physicalRuntime_0047b1ec:
    MOV dword ptr [ESP + 0x230],EDX
physicalRuntime_0047b1f3:
    MOV EDX,dword ptr [ESP + 0x36c]
physicalRuntime_0047b1fa:
    MOV dword ptr [ESP + 0x234],EDX
physicalRuntime_0047b201:
    MOV EDX,dword ptr [ESP + 0x370]
physicalRuntime_0047b208:
    MOV dword ptr [ESP + 0x238],EDX
physicalRuntime_0047b20f:
    FXCH ST(1)
physicalRuntime_0047b211:
    FSTP dword ptr [ESP + 0x35c]
physicalRuntime_0047b218:
    MOV EDX,dword ptr [ESP + 0x35c]
physicalRuntime_0047b21f:
    FSTP dword ptr [ESP + 0x360]
physicalRuntime_0047b226:
    FSTP dword ptr [ESP + 0x364]
physicalRuntime_0047b22d:
    MOV dword ptr [ESP + 0x23c],EDX
physicalRuntime_0047b234:
    MOV EDX,dword ptr [ESP + 0x360]
physicalRuntime_0047b23b:
    MOV dword ptr [ESP + 0x240],EDX
physicalRuntime_0047b242:
    MOV EDX,dword ptr [ESP + 0x364]
physicalRuntime_0047b249:
    MOV dword ptr [ESP + 0x244],EDX
physicalRuntime_0047b250:
    JMP physicalRuntime_0047b2d3
physicalRuntime_0047b255:
    FSTP ST(0)
physicalRuntime_0047b257:
    FSTP ST(1)
physicalRuntime_0047b259:
    FSTP ST(0)
physicalRuntime_0047b25b:
    FSTP ST(0)
physicalRuntime_0047b25d:
    MOV EDX,0x7f7fffff
physicalRuntime_0047b262:
    MOV dword ptr [ESP + 0x380],EDX
physicalRuntime_0047b269:
    MOV dword ptr [ESP + 0x384],EDX
physicalRuntime_0047b270:
    MOV dword ptr [ESP + 0x388],EDX
physicalRuntime_0047b277:
    MOV dword ptr [ESP + 0x230],0x7f7fffff
physicalRuntime_0047b282:
    MOV EDX,0xff7fffff
physicalRuntime_0047b287:
    MOV dword ptr [ESP + 0x234],0x7f7fffff
physicalRuntime_0047b292:
    MOV dword ptr [ESP + 0x238],0x7f7fffff
physicalRuntime_0047b29d:
    MOV dword ptr [ESP + 0x374],EDX
physicalRuntime_0047b2a4:
    MOV dword ptr [ESP + 0x378],EDX
physicalRuntime_0047b2ab:
    MOV dword ptr [ESP + 0x37c],EDX
physicalRuntime_0047b2b2:
    MOV dword ptr [ESP + 0x23c],0xff7fffff
physicalRuntime_0047b2bd:
    MOV dword ptr [ESP + 0x240],0xff7fffff
physicalRuntime_0047b2c8:
    MOV dword ptr [ESP + 0x244],0xff7fffff
physicalRuntime_0047b2d3:
    LEA EDX,[ESP + 0x230]
physicalRuntime_0047b2da:
    PUSH EDX
physicalRuntime_0047b2db:
    MOV ECX,dword ptr [ESP + 0x30]
physicalRuntime_0047b2df:
    CALL Native00482c4c
physicalRuntime_0047b2e4:
    MOVZX EAX,AL
physicalRuntime_0047b2e7:
    TEST EAX,EAX
physicalRuntime_0047b2e9:
    JNZ physicalRuntime_0047b2f6
physicalRuntime_0047b2eb:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931254]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0047b2f1:
    JMP physicalRuntime_0047e939
physicalRuntime_0047b2f6:
    LEA EDX,[ESP + 0x284]
physicalRuntime_0047b2fd:
    PUSH EDX
physicalRuntime_0047b2fe:
    MOV ECX,dword ptr [ESP + 0x20]
physicalRuntime_0047b302:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_0047b307:
    LEA EDX,[ESP + 0x278]
physicalRuntime_0047b30e:
    MOV ECX,ESI
physicalRuntime_0047b310:
    PUSH EDX
physicalRuntime_0047b311:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_0047b316:
    FLD dword ptr [ESP + 0x284]
physicalRuntime_0047b31d:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_0047b321:
    FSUB dword ptr [ESP + 0x278]
physicalRuntime_0047b328:
    FMUL st(0), ST(0)
physicalRuntime_0047b32a:
    FLD dword ptr [ESP + 0x288]
physicalRuntime_0047b331:
    FSUB dword ptr [ESP + 0x27c]
physicalRuntime_0047b338:
    FLD dword ptr [ESP + 0x28c]
physicalRuntime_0047b33f:
    FXCH ST(1)
physicalRuntime_0047b341:
    FMUL st(0), ST(0)
physicalRuntime_0047b343:
    FADDP ST(2), ST(0)
physicalRuntime_0047b345:
    FSUB dword ptr [ESP + 0x280]
physicalRuntime_0047b34c:
    FMUL st(0), ST(0)
physicalRuntime_0047b34e:
    FADDP ST(1), ST(0)
physicalRuntime_0047b350:
    FLD dword ptr [EDX + 0x1b0]
physicalRuntime_0047b356:
    FADD dword ptr [ESI + 0x1b0]
physicalRuntime_0047b35c:
    FMUL st(0), ST(0)
physicalRuntime_0047b35e:
    FCOMPP
physicalRuntime_0047b360:
    FNSTSW AX
physicalRuntime_0047b362:
    SAHF
physicalRuntime_0047b363:
    JNC physicalRuntime_0047b370
physicalRuntime_0047b365:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931254]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0047b36b:
    JMP physicalRuntime_0047e939
physicalRuntime_0047b370:
    XOR EDX,EDX
physicalRuntime_0047b372:
    MOV EAX,dword ptr [ESI + 0x1f0]
physicalRuntime_0047b378:
    TEST EAX,EAX
physicalRuntime_0047b37a:
    MOV dword ptr [ESP + 0xec],EAX
physicalRuntime_0047b381:
    JLE physicalRuntime_004825f4
physicalRuntime_0047b387:
    MOV EAX,dword ptr [ESP + 0x40]
physicalRuntime_0047b38b:
    LEA ECX,[EAX + 0xc]
physicalRuntime_0047b38e:
    MOV dword ptr [ESP + 0x50],ECX
physicalRuntime_0047b392:
    LEA ECX,[EAX + 0x4]
physicalRuntime_0047b395:
    MOV dword ptr [ESP + 0x54],ECX
physicalRuntime_0047b399:
    LEA ECX,[EAX + 0x10]
physicalRuntime_0047b39c:
    MOV dword ptr [ESP + 0x58],ECX
physicalRuntime_0047b3a0:
    LEA ECX,[EAX + 0x8]
physicalRuntime_0047b3a3:
    LEA EAX,[EAX + 0x14]
physicalRuntime_0047b3a6:
    MOV dword ptr [ESP + 0x5c],ECX
physicalRuntime_0047b3aa:
    MOV dword ptr [ESP + 0x60],EAX
physicalRuntime_0047b3ae:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_0047b3b1:
    ADD EAX,EAX
physicalRuntime_0047b3b3:
    SUB EAX,EDX
physicalRuntime_0047b3b5:
    LEA EAX,[EDX + EAX*0x4]
physicalRuntime_0047b3b8:
    LEA EAX,[EDX + EAX*0x4]
physicalRuntime_0047b3bb:
    ADD EAX,EAX
physicalRuntime_0047b3bd:
    ADD EAX,EAX
physicalRuntime_0047b3bf:
    ADD EAX,EAX
physicalRuntime_0047b3c1:
    MOV dword ptr [ESP + 0x4c],EDX
physicalRuntime_0047b3c5:
    MOV dword ptr [ESP + 0x48],ESI
physicalRuntime_0047b3c9:
    MOV dword ptr [ESP + 0x44],EDI
physicalRuntime_0047b3cd:
    MOV ESI,EAX
physicalRuntime_0047b3cf:
    MOV EDI,dword ptr [ESP + 0x38]
physicalRuntime_0047b3d3:
    MOV EBX,dword ptr [ESP + 0x48]
physicalRuntime_0047b3d7:
    MOV EBX,dword ptr [EBX + 0x1f4]
physicalRuntime_0047b3dd:
    LEA EDX,[ESI + EBX*0x1]
physicalRuntime_0047b3e0:
    MOV dword ptr [ESP + 0x70],EDX
physicalRuntime_0047b3e4:
    MOV ECX,dword ptr [ESP + 0x34]
physicalRuntime_0047b3e8:
    FLD qword ptr [physicalRuntimeConstant008fa9c8]
physicalRuntime_0047b3ee:
    FCOM dword ptr [EDI + ECX*0x8 + 0x160]
physicalRuntime_0047b3f5:
    FNSTSW AX
physicalRuntime_0047b3f7:
    SAHF
physicalRuntime_0047b3f8:
    JZ physicalRuntime_0048260b
physicalRuntime_0047b3fe:
    FCOMP dword ptr [ESI + EBX*0x1 + 0x160]
physicalRuntime_0047b405:
    FNSTSW AX
physicalRuntime_0047b407:
    SAHF
physicalRuntime_0047b408:
    JZ physicalRuntime_0047b7de
physicalRuntime_0047b40e:
    FLD dword ptr [ESI + EBX*0x1 + 0x180]
physicalRuntime_0047b415:
    FLD dword ptr [ESI + EBX*0x1 + 0x18c]
physicalRuntime_0047b41c:
    FCOM ST(1)
physicalRuntime_0047b41e:
    FNSTSW AX
physicalRuntime_0047b420:
    SAHF
physicalRuntime_0047b421:
    JC physicalRuntime_0047b449
physicalRuntime_0047b423:
    FLD dword ptr [ESI + EBX*0x1 + 0x184]
physicalRuntime_0047b42a:
    FCOMP dword ptr [ESI + EBX*0x1 + 0x190]
physicalRuntime_0047b431:
    FNSTSW AX
physicalRuntime_0047b433:
    SAHF
physicalRuntime_0047b434:
    JA physicalRuntime_0047b449
physicalRuntime_0047b436:
    FLD dword ptr [ESI + EBX*0x1 + 0x188]
physicalRuntime_0047b43d:
    FCOMP dword ptr [ESI + EBX*0x1 + 0x194]
physicalRuntime_0047b444:
    FNSTSW AX
physicalRuntime_0047b446:
    SAHF
physicalRuntime_0047b447:
    JBE physicalRuntime_0047b450
physicalRuntime_0047b449:
    MOV EDX,0x1
physicalRuntime_0047b44e:
    JMP physicalRuntime_0047b452
physicalRuntime_0047b450:
    XOR EDX,EDX
physicalRuntime_0047b452:
    TEST EDX,EDX
physicalRuntime_0047b454:
    JNZ physicalRuntime_0047b4e3
physicalRuntime_0047b45a:
    MOV EDX,ECX
physicalRuntime_0047b45c:
    FXCH ST(1)
physicalRuntime_0047b45e:
    FCOMP dword ptr [EDI + EDX*0x8 + 0x18c]
physicalRuntime_0047b465:
    FNSTSW AX
physicalRuntime_0047b467:
    SAHF
physicalRuntime_0047b468:
    JA physicalRuntime_0047b4dd
physicalRuntime_0047b46a:
    FCOMP dword ptr [EDI + EDX*0x8 + 0x180]
physicalRuntime_0047b471:
    FNSTSW AX
physicalRuntime_0047b473:
    SAHF
physicalRuntime_0047b474:
    JC physicalRuntime_0047b4d9
physicalRuntime_0047b476:
    FLD dword ptr [ESI + EBX*0x1 + 0x184]
physicalRuntime_0047b47d:
    FCOMP dword ptr [EDI + EDX*0x8 + 0x190]
physicalRuntime_0047b484:
    FNSTSW AX
physicalRuntime_0047b486:
    SAHF
physicalRuntime_0047b487:
    JA physicalRuntime_0047b4d5
physicalRuntime_0047b489:
    FLD dword ptr [ESI + EBX*0x1 + 0x190]
physicalRuntime_0047b490:
    FCOMP dword ptr [EDI + EDX*0x8 + 0x184]
physicalRuntime_0047b497:
    FNSTSW AX
physicalRuntime_0047b499:
    SAHF
physicalRuntime_0047b49a:
    JC physicalRuntime_0047b4d1
physicalRuntime_0047b49c:
    FLD dword ptr [ESI + EBX*0x1 + 0x188]
physicalRuntime_0047b4a3:
    FCOMP dword ptr [EDI + EDX*0x8 + 0x194]
physicalRuntime_0047b4aa:
    FNSTSW AX
physicalRuntime_0047b4ac:
    SAHF
physicalRuntime_0047b4ad:
    JA physicalRuntime_0047b4cd
physicalRuntime_0047b4af:
    FLD dword ptr [ESI + EBX*0x1 + 0x194]
physicalRuntime_0047b4b6:
    FCOMP dword ptr [EDI + EDX*0x8 + 0x188]
physicalRuntime_0047b4bd:
    FNSTSW AX
physicalRuntime_0047b4bf:
    SAHF
physicalRuntime_0047b4c0:
    JNC physicalRuntime_0047b4c6
physicalRuntime_0047b4c2:
    XOR EDX,EDX
physicalRuntime_0047b4c4:
    JMP physicalRuntime_0047b4e9
physicalRuntime_0047b4c6:
    MOV EDX,0x1
physicalRuntime_0047b4cb:
    JMP physicalRuntime_0047b4e9
physicalRuntime_0047b4cd:
    XOR EDX,EDX
physicalRuntime_0047b4cf:
    JMP physicalRuntime_0047b4e9
physicalRuntime_0047b4d1:
    XOR EDX,EDX
physicalRuntime_0047b4d3:
    JMP physicalRuntime_0047b4e9
physicalRuntime_0047b4d5:
    XOR EDX,EDX
physicalRuntime_0047b4d7:
    JMP physicalRuntime_0047b4e9
physicalRuntime_0047b4d9:
    XOR EDX,EDX
physicalRuntime_0047b4db:
    JMP physicalRuntime_0047b4e9
physicalRuntime_0047b4dd:
    FSTP ST(0)
physicalRuntime_0047b4df:
    XOR EDX,EDX
physicalRuntime_0047b4e1:
    JMP physicalRuntime_0047b4e9
physicalRuntime_0047b4e3:
    FSTP ST(1)
physicalRuntime_0047b4e5:
    FSTP ST(0)
physicalRuntime_0047b4e7:
    XOR EDX,EDX
physicalRuntime_0047b4e9:
    TEST EDX,EDX
physicalRuntime_0047b4eb:
    JNZ physicalRuntime_0047b4f4
physicalRuntime_0047b4ed:
    XOR EDX,EDX
physicalRuntime_0047b4ef:
    JMP physicalRuntime_0047b7d6
physicalRuntime_0047b4f4:
    MOV EDX,ECX
physicalRuntime_0047b4f6:
    FLD dword ptr [EDI + EDX*0x8 + 0x14c]
physicalRuntime_0047b4fd:
    FLD dword ptr [EDI + EDX*0x8 + 0x148]
physicalRuntime_0047b504:
    FLD ST(0)
physicalRuntime_0047b506:
    FLD ST(2)
physicalRuntime_0047b508:
    FLD dword ptr [ESI + EBX*0x1 + 0x148]
physicalRuntime_0047b50f:
    FMUL ST(2), ST(0)
physicalRuntime_0047b511:
    FLD dword ptr [ESI + EBX*0x1 + 0x14c]
physicalRuntime_0047b518:
    FMUL ST(2), ST(0)
physicalRuntime_0047b51a:
    FXCH ST(2)
physicalRuntime_0047b51c:
    FADDP ST(3), ST(0)
physicalRuntime_0047b51e:
    FLD dword ptr [ESI + EBX*0x1 + 0x150]
physicalRuntime_0047b525:
    FLD dword ptr [EDI + EDX*0x8 + 0x150]
physicalRuntime_0047b52c:
    FMUL st(0), ST(1)
physicalRuntime_0047b52e:
    FADDP ST(4), ST(0)
physicalRuntime_0047b530:
    FLD dword ptr [ESI + EBX*0x1 + 0x124]
physicalRuntime_0047b537:
    FXCH ST(2)
physicalRuntime_0047b539:
    FMUL st(0), ST(4)
physicalRuntime_0047b53b:
    FXCH ST(3)
physicalRuntime_0047b53d:
    FMUL st(0), ST(4)
physicalRuntime_0047b53f:
    FXCH ST(2)
physicalRuntime_0047b541:
    FST dword ptr [ESP + 0xc8]
physicalRuntime_0047b548:
    FLD dword ptr [EDI + EDX*0x8 + 0x124]
physicalRuntime_0047b54f:
    FSUB ST(1), ST(0)
physicalRuntime_0047b551:
    FXCH ST(2)
physicalRuntime_0047b553:
    FMUL st(0), ST(5)
physicalRuntime_0047b555:
    FXCH ST(2)
physicalRuntime_0047b557:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_0047b55e:
    FXCH ST(3)
physicalRuntime_0047b560:
    FSUBR st(0), ST(5)
physicalRuntime_0047b562:
    FXCH ST(2)
physicalRuntime_0047b564:
    FSUBR st(0), ST(6)
physicalRuntime_0047b566:
    FXCH ST(3)
physicalRuntime_0047b568:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_0047b56f:
    FXCH ST(3)
physicalRuntime_0047b571:
    FMUL st(0), ST(0)
physicalRuntime_0047b573:
    FLD dword ptr [ESI + EBX*0x1 + 0x128]
physicalRuntime_0047b57a:
    FST dword ptr [ESP + 0xc4]
physicalRuntime_0047b581:
    FLD dword ptr [EDI + EDX*0x8 + 0x128]
physicalRuntime_0047b588:
    FSUB ST(1), ST(0)
physicalRuntime_0047b58a:
    FSTP dword ptr [ESP + 0xd0]
physicalRuntime_0047b591:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_0047b598:
    FLD dword ptr [ESI + EBX*0x1 + 0x12c]
physicalRuntime_0047b59f:
    FST dword ptr [ESP + 0xc0]
physicalRuntime_0047b5a6:
    FLD dword ptr [EDI + EDX*0x8 + 0x12c]
physicalRuntime_0047b5ad:
    FSUB ST(1), ST(0)
physicalRuntime_0047b5af:
    FSTP dword ptr [ESP + 0xcc]
physicalRuntime_0047b5b6:
    FLD dword ptr [EDI + EDX*0x8 + 0x150]
physicalRuntime_0047b5bd:
    FST dword ptr [ESP + 0xac]
physicalRuntime_0047b5c4:
    FSUBRP ST(5), ST(0)
physicalRuntime_0047b5c6:
    FMULP ST(4), ST(0)
physicalRuntime_0047b5c8:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_0047b5cf:
    FMULP ST(2), ST(0)
physicalRuntime_0047b5d1:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_0047b5d8:
    FMULP ST(3), ST(0)
physicalRuntime_0047b5da:
    FXCH ST(2)
physicalRuntime_0047b5dc:
    FADDP ST(1), ST(0)
physicalRuntime_0047b5de:
    FADDP ST(2), ST(0)
physicalRuntime_0047b5e0:
    FSUBR dword ptr [physicalRuntimeConstant008faac0]
physicalRuntime_0047b5e6:
    FST dword ptr [ESP + 0xbc]
physicalRuntime_0047b5ed:
    FCOMP dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047b5f3:
    FNSTSW AX
physicalRuntime_0047b5f5:
    SAHF
physicalRuntime_0047b5f6:
    FLD dword ptr [ESI + EBX*0x1 + 0x14c]
physicalRuntime_0047b5fd:
    FLD dword ptr [ESI + EBX*0x1 + 0x150]
physicalRuntime_0047b604:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_0047b60b:
    FLD dword ptr [ESI + EBX*0x1 + 0x148]
physicalRuntime_0047b612:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_0047b619:
    JZ physicalRuntime_004825e7
physicalRuntime_0047b61f:
    FXCH ST(3)
physicalRuntime_0047b621:
    FDIV dword ptr [ESP + 0xbc]
physicalRuntime_0047b628:
    FCOM dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047b62e:
    FNSTSW AX
physicalRuntime_0047b630:
    SAHF
physicalRuntime_0047b631:
    JNC physicalRuntime_0047b63d
physicalRuntime_0047b633:
    FSTP ST(0)
physicalRuntime_0047b635:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047b63b:
    JMP physicalRuntime_0047b651
physicalRuntime_0047b63d:
    FLD dword ptr [EDI + EDX*0x8 + 0x168]
physicalRuntime_0047b644:
    FCOM ST(1)
physicalRuntime_0047b646:
    FNSTSW AX
physicalRuntime_0047b648:
    SAHF
physicalRuntime_0047b649:
    FXCH ST(1)
physicalRuntime_0047b64b:
    JC physicalRuntime_0047b64f
physicalRuntime_0047b64d:
    FST ST(1)
physicalRuntime_0047b64f:
    FSTP ST(0)
physicalRuntime_0047b651:
    FLD ST(4)
physicalRuntime_0047b653:
    FMUL st(0), ST(1)
physicalRuntime_0047b655:
    FLD ST(6)
physicalRuntime_0047b657:
    FMUL st(0), ST(2)
physicalRuntime_0047b659:
    FXCH ST(2)
physicalRuntime_0047b65b:
    FMUL st(0), ST(5)
physicalRuntime_0047b65d:
    FXCH ST(1)
physicalRuntime_0047b65f:
    FADD dword ptr [ESP + 0xd4]
physicalRuntime_0047b666:
    FXCH ST(2)
physicalRuntime_0047b668:
    FADD dword ptr [ESP + 0xd0]
physicalRuntime_0047b66f:
    FXCH ST(1)
physicalRuntime_0047b671:
    FADD dword ptr [ESP + 0xcc]
physicalRuntime_0047b678:
    FXCH ST(2)
physicalRuntime_0047b67a:
    FSUB dword ptr [ESP + 0xc8]
physicalRuntime_0047b681:
    FXCH ST(1)
physicalRuntime_0047b683:
    FSUB dword ptr [ESP + 0xc4]
physicalRuntime_0047b68a:
    FXCH ST(1)
physicalRuntime_0047b68c:
    FMUL st(0), ST(3)
physicalRuntime_0047b68e:
    FXCH ST(1)
physicalRuntime_0047b690:
    FMUL st(0), ST(4)
physicalRuntime_0047b692:
    FXCH ST(2)
physicalRuntime_0047b694:
    FSUB dword ptr [ESP + 0xc0]
physicalRuntime_0047b69b:
    FXCH ST(2)
physicalRuntime_0047b69d:
    FADDP ST(1), ST(0)
physicalRuntime_0047b69f:
    FXCH ST(1)
physicalRuntime_0047b6a1:
    FMUL dword ptr [ESP + 0xb8]
physicalRuntime_0047b6a8:
    FADDP ST(1), ST(0)
physicalRuntime_0047b6aa:
    FST dword ptr [ESP + 0xbc]
physicalRuntime_0047b6b1:
    FCOMP dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047b6b7:
    FNSTSW AX
physicalRuntime_0047b6b9:
    SAHF
physicalRuntime_0047b6ba:
    JNC physicalRuntime_0047b6c4
physicalRuntime_0047b6bc:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047b6c2:
    JMP physicalRuntime_0047b6dd
physicalRuntime_0047b6c4:
    FLD dword ptr [ESI + EBX*0x1 + 0x168]
physicalRuntime_0047b6cb:
    FLD dword ptr [ESP + 0xbc]
physicalRuntime_0047b6d2:
    FCOM ST(1)
physicalRuntime_0047b6d4:
    FNSTSW AX
physicalRuntime_0047b6d6:
    SAHF
physicalRuntime_0047b6d7:
    JA physicalRuntime_0047b6db
physicalRuntime_0047b6d9:
    FST ST(1)
physicalRuntime_0047b6db:
    FSTP ST(0)
physicalRuntime_0047b6dd:
    FMUL ST(1), ST(0)
physicalRuntime_0047b6df:
    FMUL ST(2), ST(0)
physicalRuntime_0047b6e1:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_0047b6e8:
    FMULP ST(1), ST(0)
physicalRuntime_0047b6ea:
    FXCH ST(1)
physicalRuntime_0047b6ec:
    FADD dword ptr [ESP + 0xc8]
physicalRuntime_0047b6f3:
    FXCH ST(2)
physicalRuntime_0047b6f5:
    FADD dword ptr [ESP + 0xc4]
physicalRuntime_0047b6fc:
    FST dword ptr [ESP + 0xa8]
physicalRuntime_0047b703:
    FXCH ST(1)
physicalRuntime_0047b705:
    FADD dword ptr [ESP + 0xc0]
physicalRuntime_0047b70c:
    FST dword ptr [ESP + 0xb8]
physicalRuntime_0047b713:
    FLD dword ptr [ESP + 0xd4]
physicalRuntime_0047b71a:
    FSUBR st(0), ST(3)
physicalRuntime_0047b71c:
    FMUL st(0), ST(5)
physicalRuntime_0047b71e:
    FLD dword ptr [ESP + 0xd0]
physicalRuntime_0047b725:
    FSUBP ST(3), ST(0)
physicalRuntime_0047b727:
    FXCH ST(2)
physicalRuntime_0047b729:
    FMUL st(0), ST(6)
physicalRuntime_0047b72b:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_0047b732:
    FSUBP ST(2), ST(0)
physicalRuntime_0047b734:
    FADDP ST(2), ST(0)
physicalRuntime_0047b736:
    FMUL st(0), ST(3)
physicalRuntime_0047b738:
    FADDP ST(1), ST(0)
physicalRuntime_0047b73a:
    FST dword ptr [ESP + 0xc8]
physicalRuntime_0047b741:
    FCOMP dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047b747:
    FNSTSW AX
physicalRuntime_0047b749:
    SAHF
physicalRuntime_0047b74a:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_0047b751:
    JNC physicalRuntime_0047b75b
physicalRuntime_0047b753:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047b759:
    JMP physicalRuntime_0047b774
physicalRuntime_0047b75b:
    FLD dword ptr [EDI + EDX*0x8 + 0x168]
physicalRuntime_0047b762:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_0047b769:
    FCOM ST(1)
physicalRuntime_0047b76b:
    FNSTSW AX
physicalRuntime_0047b76d:
    SAHF
physicalRuntime_0047b76e:
    JA physicalRuntime_0047b772
physicalRuntime_0047b770:
    FST ST(1)
physicalRuntime_0047b772:
    FSTP ST(0)
physicalRuntime_0047b774:
    FMUL ST(4), ST(0)
physicalRuntime_0047b776:
    FMUL ST(5), ST(0)
physicalRuntime_0047b778:
    FMULP ST(3), ST(0)
physicalRuntime_0047b77a:
    FXCH ST(3)
physicalRuntime_0047b77c:
    FADD dword ptr [ESP + 0xd4]
physicalRuntime_0047b783:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047b785:
    FMUL st(0), ST(0)
physicalRuntime_0047b787:
    FXCH ST(3)
physicalRuntime_0047b789:
    FADD dword ptr [ESP + 0xd0]
physicalRuntime_0047b790:
    FSUBRP ST(2), ST(0)
physicalRuntime_0047b792:
    FXCH ST(1)
physicalRuntime_0047b794:
    FMUL st(0), ST(0)
physicalRuntime_0047b796:
    FXCH ST(1)
physicalRuntime_0047b798:
    FADD dword ptr [ESP + 0xcc]
physicalRuntime_0047b79f:
    FXCH ST(1)
physicalRuntime_0047b7a1:
    FADDP ST(2), ST(0)
physicalRuntime_0047b7a3:
    FSUB dword ptr [ESP + 0xb8]
physicalRuntime_0047b7aa:
    FMUL st(0), ST(0)
physicalRuntime_0047b7ac:
    FADDP ST(1), ST(0)
physicalRuntime_0047b7ae:
    FSQRT
physicalRuntime_0047b7b0:
    FLD dword ptr [EDI + EDX*0x8 + 0x160]
physicalRuntime_0047b7b7:
    FADD dword ptr [ESI + EBX*0x1 + 0x160]
physicalRuntime_0047b7be:
    FCHS
physicalRuntime_0047b7c0:
    FADDP ST(1), ST(0)
physicalRuntime_0047b7c2:
    FCOMP dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047b7c8:
    FNSTSW AX
physicalRuntime_0047b7ca:
    SAHF
physicalRuntime_0047b7cb:
    JC physicalRuntime_0047b7d1
physicalRuntime_0047b7cd:
    XOR EDX,EDX
physicalRuntime_0047b7cf:
    JMP physicalRuntime_0047b7d6
physicalRuntime_0047b7d1:
    MOV EDX,0x1
physicalRuntime_0047b7d6:
    TEST EDX,EDX
physicalRuntime_0047b7d8:
    JZ physicalRuntime_0047e909
physicalRuntime_0047b7de:
    XOR EDX,EDX
physicalRuntime_0047b7e0:
    LEA EAX,[ESP + 0xb48]
physicalRuntime_0047b7e7:
    LEA ECX,[ESP + 0x600]
physicalRuntime_0047b7ee:
    MOV dword ptr [ESP + 0x600],EDX
physicalRuntime_0047b7f5:
    MOV dword ptr [ESP + 0x5fc],EDX
physicalRuntime_0047b7fc:
    LEA EDX,[ESP + 0x5fc]
physicalRuntime_0047b803:
    PUSH EDX
physicalRuntime_0047b804:
    PUSH ECX
physicalRuntime_0047b805:
    MOV EDX,dword ptr [ESP + 0x24]
physicalRuntime_0047b809:
    PUSH EDX
physicalRuntime_0047b80a:
    PUSH EAX
physicalRuntime_0047b80b:
    LEA EDX,[ESP + 0xca8]
physicalRuntime_0047b812:
    PUSH EDX
physicalRuntime_0047b813:
    LEA EDX,[ESP + 0xcd0]
physicalRuntime_0047b81a:
    PUSH EDX
physicalRuntime_0047b81b:
    MOV EDX,dword ptr [ESP + 0x60]
physicalRuntime_0047b81f:
    PUSH EDX
physicalRuntime_0047b820:
    MOV EDX,dword ptr [ESP + 0x8c]
physicalRuntime_0047b827:
    PUSH EDX
physicalRuntime_0047b828:
    MOV ECX,dword ptr [ESP + 0x5c]
physicalRuntime_0047b82c:
    CALL Native00470458
physicalRuntime_0047b831:
    MOVZX EAX,AL
physicalRuntime_0047b834:
    TEST EAX,EAX
physicalRuntime_0047b836:
    JNZ physicalRuntime_0047b84e
physicalRuntime_0047b838:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_0047b83c:
    MOV ECX,dword ptr [EDX + 0x1f0]
physicalRuntime_0047b842:
    MOV dword ptr [ESP + 0xec],ECX
physicalRuntime_0047b849:
    JMP physicalRuntime_0047e909
physicalRuntime_0047b84e:
    XOR EDX,EDX
physicalRuntime_0047b850:
    LEA EAX,[ESP + 0x320]
physicalRuntime_0047b857:
    LEA ECX,[ESP + 0x3f8]
physicalRuntime_0047b85e:
    MOV dword ptr [ESP + 0x64],EDX
physicalRuntime_0047b862:
    LEA EDX,[ESP + 0x470]
physicalRuntime_0047b869:
    PUSH EDX
physicalRuntime_0047b86a:
    PUSH ECX
physicalRuntime_0047b86b:
    PUSH EAX
physicalRuntime_0047b86c:
    LEA EDX,[ESP + 0x5d8]
physicalRuntime_0047b873:
    PUSH EDX
physicalRuntime_0047b874:
    MOV ECX,dword ptr [ESP + 0x2c]
physicalRuntime_0047b878:
    CALL physicalRuntimeDependency00482614
physicalRuntime_0047b87d:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_0047b881:
    LEA EAX,[ESP + 0x314]
physicalRuntime_0047b888:
    LEA ECX,[ESP + 0x3d4]
physicalRuntime_0047b88f:
    FLD dword ptr [EDI + EDX*0x8 + 0xe0]
physicalRuntime_0047b896:
    LEA EDX,[ESP + 0x41c]
physicalRuntime_0047b89d:
    FSTP dword ptr [ESP + 0xc8]
physicalRuntime_0047b8a4:
    PUSH EDX
physicalRuntime_0047b8a5:
    PUSH ECX
physicalRuntime_0047b8a6:
    PUSH EAX
physicalRuntime_0047b8a7:
    LEA EDX,[ESP + 0x4c4]
physicalRuntime_0047b8ae:
    PUSH EDX
physicalRuntime_0047b8af:
    MOV ECX,dword ptr [ESP + 0x58]
physicalRuntime_0047b8b3:
    CALL physicalRuntimeDependency00482614
physicalRuntime_0047b8b8:
    FLD dword ptr [ESI + EBX*0x1 + 0xe0]
physicalRuntime_0047b8bf:
    XOR EDX,EDX
physicalRuntime_0047b8c1:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_0047b8c8:
    FLD dword ptr [ESP + 0x408]
physicalRuntime_0047b8cf:
    FLD dword ptr [ESP + 0x3f8]
physicalRuntime_0047b8d6:
    FMUL st(0), ST(1)
physicalRuntime_0047b8d8:
    FST dword ptr [ESP + 0xd4]
physicalRuntime_0047b8df:
    FLD dword ptr [ESP + 0x3fc]
physicalRuntime_0047b8e6:
    FLD ST(0)
physicalRuntime_0047b8e8:
    FMUL dword ptr [ESP + 0x40c]
physicalRuntime_0047b8ef:
    FST dword ptr [ESP + 0xd0]
physicalRuntime_0047b8f6:
    FLD dword ptr [ESP + 0x404]
physicalRuntime_0047b8fd:
    FLD ST(0)
physicalRuntime_0047b8ff:
    FMUL dword ptr [ESP + 0x414]
physicalRuntime_0047b906:
    FST dword ptr [ESP + 0xcc]
physicalRuntime_0047b90d:
    FLD dword ptr [ESP + 0x418]
physicalRuntime_0047b914:
    FMULP ST(5), ST(0)
physicalRuntime_0047b916:
    FLD dword ptr [ESP + 0x410]
physicalRuntime_0047b91d:
    FLD ST(0)
physicalRuntime_0047b91f:
    FMULP ST(4), ST(0)
physicalRuntime_0047b921:
    FXCH ST(3)
physicalRuntime_0047b923:
    FADDP ST(5), ST(0)
physicalRuntime_0047b925:
    FLD dword ptr [ESP + 0x400]
physicalRuntime_0047b92c:
    FLD ST(0)
physicalRuntime_0047b92e:
    FMULP ST(2), ST(0)
physicalRuntime_0047b930:
    FXCH ST(1)
physicalRuntime_0047b932:
    FADDP ST(5), ST(0)
physicalRuntime_0047b934:
    FMUL st(0), ST(5)
physicalRuntime_0047b936:
    FMULP ST(2), ST(0)
physicalRuntime_0047b938:
    FXCH ST(1)
physicalRuntime_0047b93a:
    FSUBP ST(3), ST(0)
physicalRuntime_0047b93c:
    FLD ST(1)
physicalRuntime_0047b93e:
    FMULP ST(1), ST(0)
physicalRuntime_0047b940:
    FLD ST(3)
physicalRuntime_0047b942:
    FLD dword ptr [ESP + 0x418]
physicalRuntime_0047b949:
    FMUL ST(2), ST(0)
physicalRuntime_0047b94b:
    FXCH ST(2)
physicalRuntime_0047b94d:
    FSUBP ST(4), ST(0)
physicalRuntime_0047b94f:
    FLD dword ptr [ESP + 0x40c]
physicalRuntime_0047b956:
    FLD ST(0)
physicalRuntime_0047b958:
    FXCH ST(2)
physicalRuntime_0047b95a:
    FMUL st(0), ST(3)
physicalRuntime_0047b95c:
    FLD dword ptr [ESP + 0x414]
physicalRuntime_0047b963:
    FMUL ST(3), ST(0)
physicalRuntime_0047b965:
    FXCH ST(5)
physicalRuntime_0047b967:
    FCHS
physicalRuntime_0047b969:
    FXCH ST(3)
physicalRuntime_0047b96b:
    FMUL dword ptr [ESP + 0x3f8]
physicalRuntime_0047b972:
    FSUBP ST(6), ST(0)
physicalRuntime_0047b974:
    FLD ST(4)
physicalRuntime_0047b976:
    FMUL st(0), ST(2)
physicalRuntime_0047b978:
    FSUBP ST(1), ST(0)
physicalRuntime_0047b97a:
    FDIV st(0), ST(5)
physicalRuntime_0047b97c:
    FSTP dword ptr [ESP + 0x494]
physicalRuntime_0047b983:
    FXCH ST(1)
physicalRuntime_0047b985:
    FMUL st(0), ST(2)
physicalRuntime_0047b987:
    FLD dword ptr [ESP + 0x400]
physicalRuntime_0047b98e:
    FMUL ST(4), ST(0)
physicalRuntime_0047b990:
    FXCH ST(4)
physicalRuntime_0047b992:
    FADDP ST(1), ST(0)
physicalRuntime_0047b994:
    FDIV st(0), ST(4)
physicalRuntime_0047b996:
    FXCH ST(3)
physicalRuntime_0047b998:
    FMUL ST(5), ST(0)
physicalRuntime_0047b99a:
    FXCH ST(3)
physicalRuntime_0047b99c:
    FSTP dword ptr [ESP + 0x498]
physicalRuntime_0047b9a3:
    FLD dword ptr [ESP + 0xd0]
physicalRuntime_0047b9aa:
    FSUBRP ST(5), ST(0)
physicalRuntime_0047b9ac:
    FXCH ST(3)
physicalRuntime_0047b9ae:
    FDIV ST(4), ST(0)
physicalRuntime_0047b9b0:
    FXCH ST(4)
physicalRuntime_0047b9b2:
    FSTP dword ptr [ESP + 0x49c]
physicalRuntime_0047b9b9:
    FLD dword ptr [ESP + 0x404]
physicalRuntime_0047b9c0:
    FLD ST(0)
physicalRuntime_0047b9c2:
    FCHS
physicalRuntime_0047b9c4:
    FMUL st(0), ST(2)
physicalRuntime_0047b9c6:
    FLD dword ptr [ESP + 0x410]
physicalRuntime_0047b9cd:
    FLD ST(0)
physicalRuntime_0047b9cf:
    FMUL st(0), ST(6)
physicalRuntime_0047b9d1:
    FADDP ST(2), ST(0)
physicalRuntime_0047b9d3:
    FXCH ST(1)
physicalRuntime_0047b9d5:
    FDIV st(0), ST(6)
physicalRuntime_0047b9d7:
    FSTP dword ptr [ESP + 0x4a0]
physicalRuntime_0047b9de:
    FLD ST(0)
physicalRuntime_0047b9e0:
    FMUL st(0), ST(4)
physicalRuntime_0047b9e2:
    FLD dword ptr [ESP + 0x3f8]
physicalRuntime_0047b9e9:
    FMUL ST(4), ST(0)
physicalRuntime_0047b9eb:
    FXCH ST(1)
physicalRuntime_0047b9ed:
    FSUBP ST(4), ST(0)
physicalRuntime_0047b9ef:
    FXCH ST(3)
physicalRuntime_0047b9f1:
    FDIV st(0), ST(6)
physicalRuntime_0047b9f3:
    FXCH ST(3)
physicalRuntime_0047b9f5:
    FCHS
physicalRuntime_0047b9f7:
    FMUL ST(5), ST(0)
physicalRuntime_0047b9f9:
    FXCH ST(3)
physicalRuntime_0047b9fb:
    FSTP dword ptr [ESP + 0x4a4]
physicalRuntime_0047ba02:
    FXCH ST(1)
physicalRuntime_0047ba04:
    FMUL ST(3), ST(0)
physicalRuntime_0047ba06:
    FXCH ST(3)
physicalRuntime_0047ba08:
    FADDP ST(4), ST(0)
physicalRuntime_0047ba0a:
    FXCH ST(3)
physicalRuntime_0047ba0c:
    FDIV st(0), ST(4)
physicalRuntime_0047ba0e:
    FSTP dword ptr [ESP + 0x4a8]
physicalRuntime_0047ba15:
    FLD dword ptr [ESP + 0x408]
physicalRuntime_0047ba1c:
    FMUL st(0), ST(3)
physicalRuntime_0047ba1e:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_0047ba25:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047ba27:
    FDIV st(0), ST(4)
physicalRuntime_0047ba29:
    FSTP dword ptr [ESP + 0x4ac]
physicalRuntime_0047ba30:
    FMUL dword ptr [ESP + 0x414]
physicalRuntime_0047ba37:
    FLD dword ptr [ESP + 0x3fc]
physicalRuntime_0047ba3e:
    FMUL ST(3), ST(0)
physicalRuntime_0047ba40:
    FXCH ST(3)
physicalRuntime_0047ba42:
    FADDP ST(1), ST(0)
physicalRuntime_0047ba44:
    FDIV st(0), ST(3)
physicalRuntime_0047ba46:
    FXCH ST(2)
physicalRuntime_0047ba48:
    FMULP ST(1), ST(0)
physicalRuntime_0047ba4a:
    FXCH ST(1)
physicalRuntime_0047ba4c:
    FSTP dword ptr [ESP + 0x4b0]
physicalRuntime_0047ba53:
    FLD dword ptr [ESP + 0xd4]
physicalRuntime_0047ba5a:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047ba5c:
    FDIVRP ST(1), ST(0)
physicalRuntime_0047ba5e:
    FSTP dword ptr [ESP + 0x4b4]
physicalRuntime_0047ba65:
    FLD dword ptr [ESP + 0x3e4]
physicalRuntime_0047ba6c:
    FLD dword ptr [ESP + 0x3d4]
physicalRuntime_0047ba73:
    FMUL st(0), ST(1)
physicalRuntime_0047ba75:
    FST dword ptr [ESP + 0x9c]
physicalRuntime_0047ba7c:
    FLD dword ptr [ESP + 0x3d8]
physicalRuntime_0047ba83:
    FLD ST(0)
physicalRuntime_0047ba85:
    FMUL dword ptr [ESP + 0x3e8]
physicalRuntime_0047ba8c:
    FST dword ptr [ESP + 0xb4]
physicalRuntime_0047ba93:
    FLD dword ptr [ESP + 0x3e0]
physicalRuntime_0047ba9a:
    FLD ST(0)
physicalRuntime_0047ba9c:
    FMUL dword ptr [ESP + 0x3f0]
physicalRuntime_0047baa3:
    FST dword ptr [ESP + 0xa4]
physicalRuntime_0047baaa:
    FLD dword ptr [ESP + 0x3f4]
physicalRuntime_0047bab1:
    FMULP ST(5), ST(0)
physicalRuntime_0047bab3:
    FLD dword ptr [ESP + 0x3ec]
physicalRuntime_0047baba:
    FLD ST(0)
physicalRuntime_0047babc:
    FMULP ST(4), ST(0)
physicalRuntime_0047babe:
    FXCH ST(3)
physicalRuntime_0047bac0:
    FADDP ST(5), ST(0)
physicalRuntime_0047bac2:
    FLD dword ptr [ESP + 0x3dc]
physicalRuntime_0047bac9:
    FLD ST(0)
physicalRuntime_0047bacb:
    FMULP ST(2), ST(0)
physicalRuntime_0047bacd:
    FXCH ST(1)
physicalRuntime_0047bacf:
    FADDP ST(5), ST(0)
physicalRuntime_0047bad1:
    FMUL st(0), ST(5)
physicalRuntime_0047bad3:
    FMULP ST(2), ST(0)
physicalRuntime_0047bad5:
    FXCH ST(1)
physicalRuntime_0047bad7:
    FSUBP ST(3), ST(0)
physicalRuntime_0047bad9:
    FLD ST(1)
physicalRuntime_0047badb:
    FMULP ST(1), ST(0)
physicalRuntime_0047badd:
    FLD ST(3)
physicalRuntime_0047badf:
    FLD dword ptr [ESP + 0x3f4]
physicalRuntime_0047bae6:
    FMUL ST(2), ST(0)
physicalRuntime_0047bae8:
    FXCH ST(2)
physicalRuntime_0047baea:
    FSUBP ST(4), ST(0)
physicalRuntime_0047baec:
    FLD dword ptr [ESP + 0x3e8]
physicalRuntime_0047baf3:
    FLD ST(0)
physicalRuntime_0047baf5:
    FXCH ST(2)
physicalRuntime_0047baf7:
    FMUL st(0), ST(3)
physicalRuntime_0047baf9:
    FLD dword ptr [ESP + 0x3f0]
physicalRuntime_0047bb00:
    FMUL ST(3), ST(0)
physicalRuntime_0047bb02:
    FXCH ST(3)
physicalRuntime_0047bb04:
    FMUL dword ptr [ESP + 0x3d4]
physicalRuntime_0047bb0b:
    FSUBP ST(6), ST(0)
physicalRuntime_0047bb0d:
    FLD ST(2)
physicalRuntime_0047bb0f:
    FMUL st(0), ST(2)
physicalRuntime_0047bb11:
    FSUBP ST(1), ST(0)
physicalRuntime_0047bb13:
    FDIV st(0), ST(5)
physicalRuntime_0047bb15:
    FSTP dword ptr [ESP + 0xbc]
physicalRuntime_0047bb1c:
    FXCH ST(3)
physicalRuntime_0047bb1e:
    FCHS
physicalRuntime_0047bb20:
    FMUL st(0), ST(2)
physicalRuntime_0047bb22:
    FLD dword ptr [ESP + 0x3dc]
physicalRuntime_0047bb29:
    FMUL ST(2), ST(0)
physicalRuntime_0047bb2b:
    FXCH ST(2)
physicalRuntime_0047bb2d:
    FADDP ST(1), ST(0)
physicalRuntime_0047bb2f:
    FDIV st(0), ST(4)
physicalRuntime_0047bb31:
    FXCH ST(1)
physicalRuntime_0047bb33:
    FMUL ST(5), ST(0)
physicalRuntime_0047bb35:
    FXCH ST(1)
physicalRuntime_0047bb37:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_0047bb3e:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_0047bb45:
    FSUBRP ST(5), ST(0)
physicalRuntime_0047bb47:
    FXCH ST(3)
physicalRuntime_0047bb49:
    FDIV ST(4), ST(0)
physicalRuntime_0047bb4b:
    FXCH ST(4)
physicalRuntime_0047bb4d:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_0047bb54:
    FLD dword ptr [ESP + 0x3e0]
physicalRuntime_0047bb5b:
    FLD ST(0)
physicalRuntime_0047bb5d:
    FCHS
physicalRuntime_0047bb5f:
    FMUL st(0), ST(2)
physicalRuntime_0047bb61:
    FLD dword ptr [ESP + 0x3ec]
physicalRuntime_0047bb68:
    FLD ST(0)
physicalRuntime_0047bb6a:
    FMUL st(0), ST(5)
physicalRuntime_0047bb6c:
    FADDP ST(2), ST(0)
physicalRuntime_0047bb6e:
    FXCH ST(1)
physicalRuntime_0047bb70:
    FDIV st(0), ST(6)
physicalRuntime_0047bb72:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_0047bb79:
    FLD ST(0)
physicalRuntime_0047bb7b:
    FMUL st(0), ST(5)
physicalRuntime_0047bb7d:
    FLD dword ptr [ESP + 0x3d4]
physicalRuntime_0047bb84:
    FMUL ST(4), ST(0)
physicalRuntime_0047bb86:
    FXCH ST(1)
physicalRuntime_0047bb88:
    FSUBP ST(4), ST(0)
physicalRuntime_0047bb8a:
    FXCH ST(3)
physicalRuntime_0047bb8c:
    FDIV st(0), ST(6)
physicalRuntime_0047bb8e:
    FXCH ST(3)
physicalRuntime_0047bb90:
    FCHS
physicalRuntime_0047bb92:
    FMUL ST(4), ST(0)
physicalRuntime_0047bb94:
    FXCH ST(3)
physicalRuntime_0047bb96:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_0047bb9d:
    FXCH ST(1)
physicalRuntime_0047bb9f:
    FMUL ST(4), ST(0)
physicalRuntime_0047bba1:
    FXCH ST(4)
physicalRuntime_0047bba3:
    FADDP ST(3), ST(0)
physicalRuntime_0047bba5:
    FXCH ST(2)
physicalRuntime_0047bba7:
    FDIV st(0), ST(4)
physicalRuntime_0047bba9:
    FSTP dword ptr [ESP + 0xa8]
physicalRuntime_0047bbb0:
    FLD dword ptr [ESP + 0x3e4]
physicalRuntime_0047bbb7:
    FMUL st(0), ST(2)
physicalRuntime_0047bbb9:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_0047bbc0:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047bbc2:
    FDIV st(0), ST(4)
physicalRuntime_0047bbc4:
    FSTP dword ptr [ESP + 0xa4]
physicalRuntime_0047bbcb:
    FMUL dword ptr [ESP + 0x3f0]
physicalRuntime_0047bbd2:
    FLD dword ptr [ESP + 0x3d8]
physicalRuntime_0047bbd9:
    FMUL ST(2), ST(0)
physicalRuntime_0047bbdb:
    FXCH ST(2)
physicalRuntime_0047bbdd:
    FADDP ST(1), ST(0)
physicalRuntime_0047bbdf:
    FDIV st(0), ST(3)
physicalRuntime_0047bbe1:
    FXCH ST(1)
physicalRuntime_0047bbe3:
    FMULP ST(2), ST(0)
physicalRuntime_0047bbe5:
    FSTP dword ptr [ESP + 0xa0]
physicalRuntime_0047bbec:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_0047bbf3:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047bbf5:
    FDIVRP ST(1), ST(0)
physicalRuntime_0047bbf7:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_0047bbfe:
    MOV dword ptr [ESP + 0x4c4],EDX
physicalRuntime_0047bc05:
    MOV dword ptr [ESP + 0x4c8],EDX
physicalRuntime_0047bc0c:
    MOV dword ptr [ESP + 0x4cc],EDX
physicalRuntime_0047bc13:
    MOV dword ptr [ESP + 0x4d0],EDX
physicalRuntime_0047bc1a:
    MOV dword ptr [ESP + 0x4d4],EDX
physicalRuntime_0047bc21:
    MOV dword ptr [ESP + 0x4d8],EDX
physicalRuntime_0047bc28:
    MOV dword ptr [ESP + 0x4dc],EDX
physicalRuntime_0047bc2f:
    MOV dword ptr [ESP + 0x4e0],EDX
physicalRuntime_0047bc36:
    MOV dword ptr [ESP + 0x4e4],EDX
physicalRuntime_0047bc3d:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_0047bc44:
    XOR EDX,EDX
physicalRuntime_0047bc46:
    FADD dword ptr [ESP + 0x84]
physicalRuntime_0047bc4d:
    FST dword ptr [ESP + 0xd4]
physicalRuntime_0047bc54:
    FSTP dword ptr [ESP + 0xc0]
physicalRuntime_0047bc5b:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_0047bc62:
    FSUB dword ptr [ESP + 0x5cc]
physicalRuntime_0047bc69:
    FST dword ptr [ESP + 0x98]
physicalRuntime_0047bc70:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_0047bc77:
    FSUB dword ptr [ESP + 0x5d0]
physicalRuntime_0047bc7e:
    FST dword ptr [ESP + 0x94]
physicalRuntime_0047bc85:
    FLD ST(0)
physicalRuntime_0047bc87:
    FCHS
physicalRuntime_0047bc89:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_0047bc90:
    FSUB dword ptr [ESP + 0x5d4]
physicalRuntime_0047bc97:
    FST dword ptr [ESP + 0x90]
physicalRuntime_0047bc9e:
    FLD ST(0)
physicalRuntime_0047bca0:
    FCHS
physicalRuntime_0047bca2:
    MOV dword ptr [ESP + 0x46c],EDX
physicalRuntime_0047bca9:
    MOV dword ptr [ESP + 0x45c],EDX
physicalRuntime_0047bcb0:
    MOV dword ptr [ESP + 0x44c],EDX
physicalRuntime_0047bcb7:
    FXCH ST(1)
physicalRuntime_0047bcb9:
    FST dword ptr [ESP + 0x450]
physicalRuntime_0047bcc0:
    FXCH ST(1)
physicalRuntime_0047bcc2:
    FST dword ptr [ESP + 0x8c]
physicalRuntime_0047bcc9:
    FST dword ptr [ESP + 0x458]
physicalRuntime_0047bcd0:
    FXCH ST(2)
physicalRuntime_0047bcd2:
    FST dword ptr [ESP + 0x88]
physicalRuntime_0047bcd9:
    FSTP dword ptr [ESP + 0x454]
physicalRuntime_0047bce0:
    FXCH ST(2)
physicalRuntime_0047bce2:
    FST dword ptr [ESP + 0x464]
physicalRuntime_0047bce9:
    FXCH ST(3)
physicalRuntime_0047bceb:
    FST dword ptr [ESP + 0x460]
physicalRuntime_0047bcf2:
    FCHS
physicalRuntime_0047bcf4:
    FST dword ptr [ESP + 0x80]
physicalRuntime_0047bcfb:
    FSTP dword ptr [ESP + 0x468]
physicalRuntime_0047bd02:
    FLD dword ptr [ESP + 0xc98]
physicalRuntime_0047bd09:
    FSUB dword ptr [ESP + 0x4b8]
physicalRuntime_0047bd10:
    FST dword ptr [ESP + 0x104]
physicalRuntime_0047bd17:
    FLD dword ptr [ESP + 0xc9c]
physicalRuntime_0047bd1e:
    FSUB dword ptr [ESP + 0x4bc]
physicalRuntime_0047bd25:
    FST dword ptr [ESP + 0x108]
physicalRuntime_0047bd2c:
    FLD dword ptr [ESP + 0xca0]
physicalRuntime_0047bd33:
    FSUB dword ptr [ESP + 0x4c0]
physicalRuntime_0047bd3a:
    FST dword ptr [ESP + 0x10c]
physicalRuntime_0047bd41:
    MOV dword ptr [ESP + 0x448],EDX
physicalRuntime_0047bd48:
    MOV dword ptr [ESP + 0x438],EDX
physicalRuntime_0047bd4f:
    MOV dword ptr [ESP + 0x428],EDX
physicalRuntime_0047bd56:
    FST dword ptr [ESP + 0x42c]
physicalRuntime_0047bd5d:
    FCHS
physicalRuntime_0047bd5f:
    FST dword ptr [ESP + 0x110]
physicalRuntime_0047bd66:
    FSTP dword ptr [ESP + 0x434]
physicalRuntime_0047bd6d:
    FLD ST(0)
physicalRuntime_0047bd6f:
    FCHS
physicalRuntime_0047bd71:
    FST dword ptr [ESP + 0x114]
physicalRuntime_0047bd78:
    FSTP dword ptr [ESP + 0x430]
physicalRuntime_0047bd7f:
    FSTP dword ptr [ESP + 0x440]
physicalRuntime_0047bd86:
    FST dword ptr [ESP + 0x43c]
physicalRuntime_0047bd8d:
    FCHS
physicalRuntime_0047bd8f:
    FST dword ptr [ESP + 0x118]
physicalRuntime_0047bd96:
    FSTP dword ptr [ESP + 0x444]
physicalRuntime_0047bd9d:
    FLD dword ptr [ESP + 0x44c]
physicalRuntime_0047bda4:
    FLD ST(0)
physicalRuntime_0047bda6:
    FLD dword ptr [ESP + 0x494]
physicalRuntime_0047bdad:
    FMUL ST(1), ST(0)
physicalRuntime_0047bdaf:
    FLD dword ptr [ESP + 0x498]
physicalRuntime_0047bdb6:
    FLD ST(0)
physicalRuntime_0047bdb8:
    FMUL st(0), ST(5)
physicalRuntime_0047bdba:
    FADDP ST(3), ST(0)
physicalRuntime_0047bdbc:
    FXCH ST(1)
physicalRuntime_0047bdbe:
    FMUL st(0), ST(5)
physicalRuntime_0047bdc0:
    FLD dword ptr [ESP + 0x49c]
physicalRuntime_0047bdc7:
    FMUL st(0), ST(7)
physicalRuntime_0047bdc9:
    FADDP ST(3), ST(0)
physicalRuntime_0047bdcb:
    FXCH ST(2)
physicalRuntime_0047bdcd:
    FSTP dword ptr [ESP + 0x11c]
physicalRuntime_0047bdd4:
    FLD ST(2)
physicalRuntime_0047bdd6:
    FMUL dword ptr [ESP + 0x4a0]
physicalRuntime_0047bddd:
    FLD dword ptr [ESP + 0x4a4]
physicalRuntime_0047bde4:
    FMUL st(0), ST(5)
physicalRuntime_0047bde6:
    FADDP ST(1), ST(0)
physicalRuntime_0047bde8:
    FLD dword ptr [ESP + 0x4a8]
physicalRuntime_0047bdef:
    FMUL st(0), ST(7)
physicalRuntime_0047bdf1:
    FADDP ST(1), ST(0)
physicalRuntime_0047bdf3:
    FSTP dword ptr [ESP + 0x120]
physicalRuntime_0047bdfa:
    FLD dword ptr [ESP + 0x4ac]
physicalRuntime_0047be01:
    FMUL ST(3), ST(0)
physicalRuntime_0047be03:
    FLD dword ptr [ESP + 0x4b0]
physicalRuntime_0047be0a:
    FMULP ST(5), ST(0)
physicalRuntime_0047be0c:
    FXCH ST(4)
physicalRuntime_0047be0e:
    FADDP ST(3), ST(0)
physicalRuntime_0047be10:
    FLD dword ptr [ESP + 0x4b4]
physicalRuntime_0047be17:
    FLD ST(0)
physicalRuntime_0047be19:
    FMULP ST(7), ST(0)
physicalRuntime_0047be1b:
    FXCH ST(6)
physicalRuntime_0047be1d:
    FADDP ST(3), ST(0)
physicalRuntime_0047be1f:
    FXCH ST(2)
physicalRuntime_0047be21:
    FSTP dword ptr [ESP + 0x124]
physicalRuntime_0047be28:
    FLD dword ptr [ESP + 0x45c]
physicalRuntime_0047be2f:
    FLD ST(0)
physicalRuntime_0047be31:
    FMULP ST(3), ST(0)
physicalRuntime_0047be33:
    FXCH ST(2)
physicalRuntime_0047be35:
    FADDP ST(1), ST(0)
physicalRuntime_0047be37:
    FLD dword ptr [ESP + 0x49c]
physicalRuntime_0047be3e:
    FLD ST(2)
physicalRuntime_0047be40:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_0047be47:
    FMUL ST(2), ST(0)
physicalRuntime_0047be49:
    FXCH ST(2)
physicalRuntime_0047be4b:
    FADDP ST(3), ST(0)
physicalRuntime_0047be4d:
    FXCH ST(2)
physicalRuntime_0047be4f:
    FSTP dword ptr [ESP + 0x128]
physicalRuntime_0047be56:
    FMUL ST(5), ST(0)
physicalRuntime_0047be58:
    FLD dword ptr [ESP + 0x4a0]
physicalRuntime_0047be5f:
    FMUL st(0), ST(5)
physicalRuntime_0047be61:
    FLD dword ptr [ESP + 0x4a4]
physicalRuntime_0047be68:
    FMUL ST(3), ST(0)
physicalRuntime_0047be6a:
    FXCH ST(3)
physicalRuntime_0047be6c:
    FADDP ST(1), ST(0)
physicalRuntime_0047be6e:
    FLD dword ptr [ESP + 0x4a8]
physicalRuntime_0047be75:
    FMULP ST(2), ST(0)
physicalRuntime_0047be77:
    FADDP ST(1), ST(0)
physicalRuntime_0047be79:
    FSTP dword ptr [ESP + 0x12c]
physicalRuntime_0047be80:
    FLD ST(2)
physicalRuntime_0047be82:
    FMULP ST(4), ST(0)
physicalRuntime_0047be84:
    FXCH ST(1)
physicalRuntime_0047be86:
    FMUL dword ptr [ESP + 0x4b0]
physicalRuntime_0047be8d:
    FADDP ST(3), ST(0)
physicalRuntime_0047be8f:
    FXCH ST(3)
physicalRuntime_0047be91:
    FADDP ST(2), ST(0)
physicalRuntime_0047be93:
    FXCH ST(1)
physicalRuntime_0047be95:
    FSTP dword ptr [ESP + 0x130]
physicalRuntime_0047be9c:
    FLD dword ptr [ESP + 0x494]
physicalRuntime_0047bea3:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_0047beaa:
    FMUL ST(1), ST(0)
physicalRuntime_0047beac:
    FMUL ST(2), ST(0)
physicalRuntime_0047beae:
    FLD dword ptr [ESP + 0x498]
physicalRuntime_0047beb5:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_0047bebc:
    FMUL ST(1), ST(0)
physicalRuntime_0047bebe:
    FXCH ST(1)
physicalRuntime_0047bec0:
    FADDP ST(3), ST(0)
physicalRuntime_0047bec2:
    FMUL ST(4), ST(0)
physicalRuntime_0047bec4:
    FLD dword ptr [ESP + 0x46c]
physicalRuntime_0047becb:
    FLD ST(0)
physicalRuntime_0047becd:
    FMUL dword ptr [ESP + 0x49c]
physicalRuntime_0047bed4:
    FADDP ST(4), ST(0)
physicalRuntime_0047bed6:
    FXCH ST(3)
physicalRuntime_0047bed8:
    FSTP dword ptr [ESP + 0x134]
physicalRuntime_0047bedf:
    FLD ST(1)
physicalRuntime_0047bee1:
    FLD dword ptr [ESP + 0x4a0]
physicalRuntime_0047bee8:
    FMUL st(0), ST(3)
physicalRuntime_0047beea:
    FADDP ST(6), ST(0)
physicalRuntime_0047beec:
    FLD ST(3)
physicalRuntime_0047beee:
    FMUL dword ptr [ESP + 0x4a8]
physicalRuntime_0047bef5:
    FADDP ST(6), ST(0)
physicalRuntime_0047bef7:
    FXCH ST(5)
physicalRuntime_0047bef9:
    FSTP dword ptr [ESP + 0x138]
physicalRuntime_0047bf00:
    FLD dword ptr [ESP + 0x4b0]
physicalRuntime_0047bf07:
    FMUL st(0), ST(1)
physicalRuntime_0047bf09:
    FADDP ST(4), ST(0)
physicalRuntime_0047bf0b:
    FLD ST(2)
physicalRuntime_0047bf0d:
    FMUL dword ptr [ESP + 0x4b4]
physicalRuntime_0047bf14:
    FADDP ST(4), ST(0)
physicalRuntime_0047bf16:
    FXCH ST(3)
physicalRuntime_0047bf18:
    FSTP dword ptr [ESP + 0x13c]
physicalRuntime_0047bf1f:
    FLD dword ptr [ESP + 0x124]
physicalRuntime_0047bf26:
    FMUL ST(4), ST(0)
physicalRuntime_0047bf28:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_0047bf2f:
    FLD ST(0)
physicalRuntime_0047bf31:
    FMUL dword ptr [ESP + 0x90]
physicalRuntime_0047bf38:
    FADDP ST(6), ST(0)
physicalRuntime_0047bf3a:
    FLD dword ptr [ESP + 0x44c]
physicalRuntime_0047bf41:
    FLD dword ptr [ESP + 0x11c]
physicalRuntime_0047bf48:
    FMUL ST(1), ST(0)
physicalRuntime_0047bf4a:
    FXCH ST(1)
physicalRuntime_0047bf4c:
    FADDP ST(7), ST(0)
physicalRuntime_0047bf4e:
    FXCH ST(6)
physicalRuntime_0047bf50:
    FSTP dword ptr [ESP + 0x140]
physicalRuntime_0047bf57:
    FLD ST(1)
physicalRuntime_0047bf59:
    FMUL st(0), ST(5)
physicalRuntime_0047bf5b:
    FLD dword ptr [ESP + 0x45c]
physicalRuntime_0047bf62:
    FMUL st(0), ST(2)
physicalRuntime_0047bf64:
    FADDP ST(1), ST(0)
physicalRuntime_0047bf66:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_0047bf6d:
    FMUL st(0), ST(7)
physicalRuntime_0047bf6f:
    FADDP ST(1), ST(0)
physicalRuntime_0047bf71:
    FSTP dword ptr [ESP + 0x144]
physicalRuntime_0047bf78:
    FXCH ST(1)
physicalRuntime_0047bf7a:
    FMUL st(0), ST(3)
physicalRuntime_0047bf7c:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_0047bf83:
    FMUL ST(2), ST(0)
physicalRuntime_0047bf85:
    FXCH ST(2)
physicalRuntime_0047bf87:
    FADDP ST(1), ST(0)
physicalRuntime_0047bf89:
    FXCH ST(5)
physicalRuntime_0047bf8b:
    FMUL dword ptr [ESP + 0x94]
physicalRuntime_0047bf92:
    FADDP ST(5), ST(0)
physicalRuntime_0047bf94:
    FXCH ST(4)
physicalRuntime_0047bf96:
    FSTP dword ptr [ESP + 0x124]
physicalRuntime_0047bf9d:
    FLD dword ptr [ESP + 0x130]
physicalRuntime_0047bfa4:
    FMUL ST(1), ST(0)
physicalRuntime_0047bfa6:
    FLD dword ptr [ESP + 0x12c]
physicalRuntime_0047bfad:
    FLD ST(0)
physicalRuntime_0047bfaf:
    FMUL dword ptr [ESP + 0x90]
physicalRuntime_0047bfb6:
    FADDP ST(3), ST(0)
physicalRuntime_0047bfb8:
    FLD dword ptr [ESP + 0x44c]
physicalRuntime_0047bfbf:
    FLD dword ptr [ESP + 0x128]
physicalRuntime_0047bfc6:
    FMUL ST(1), ST(0)
physicalRuntime_0047bfc8:
    FXCH ST(1)
physicalRuntime_0047bfca:
    FADDP ST(4), ST(0)
physicalRuntime_0047bfcc:
    FXCH ST(3)
physicalRuntime_0047bfce:
    FSTP dword ptr [ESP + 0x120]
physicalRuntime_0047bfd5:
    FLD ST(1)
physicalRuntime_0047bfd7:
    FMUL st(0), ST(5)
physicalRuntime_0047bfd9:
    FLD dword ptr [ESP + 0x45c]
physicalRuntime_0047bfe0:
    FMUL st(0), ST(2)
physicalRuntime_0047bfe2:
    FADDP ST(1), ST(0)
physicalRuntime_0047bfe4:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_0047bfeb:
    FMUL st(0), ST(4)
physicalRuntime_0047bfed:
    FADDP ST(1), ST(0)
physicalRuntime_0047bfef:
    FSTP dword ptr [ESP + 0x11c]
physicalRuntime_0047bff6:
    FXCH ST(1)
physicalRuntime_0047bff8:
    FMUL st(0), ST(3)
physicalRuntime_0047bffa:
    FXCH ST(1)
physicalRuntime_0047bffc:
    FMUL st(0), ST(5)
physicalRuntime_0047bffe:
    FADDP ST(1), ST(0)
physicalRuntime_0047c000:
    FXCH ST(1)
physicalRuntime_0047c002:
    FMUL dword ptr [ESP + 0x94]
physicalRuntime_0047c009:
    FADDP ST(1), ST(0)
physicalRuntime_0047c00b:
    FSTP dword ptr [ESP + 0x130]
physicalRuntime_0047c012:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_0047c019:
    FLD dword ptr [ESP + 0x13c]
physicalRuntime_0047c020:
    FMUL ST(1), ST(0)
physicalRuntime_0047c022:
    FMUL ST(3), ST(0)
physicalRuntime_0047c024:
    FMULP ST(2), ST(0)
physicalRuntime_0047c026:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_0047c02d:
    FLD dword ptr [ESP + 0x138]
physicalRuntime_0047c034:
    FMUL ST(1), ST(0)
physicalRuntime_0047c036:
    FXCH ST(1)
physicalRuntime_0047c038:
    FADDP ST(2), ST(0)
physicalRuntime_0047c03a:
    FLD dword ptr [ESP + 0x44c]
physicalRuntime_0047c041:
    FLD dword ptr [ESP + 0x134]
physicalRuntime_0047c048:
    FMUL ST(1), ST(0)
physicalRuntime_0047c04a:
    FXCH ST(1)
physicalRuntime_0047c04c:
    FADDP ST(3), ST(0)
physicalRuntime_0047c04e:
    FLD dword ptr [ESP + 0x45c]
physicalRuntime_0047c055:
    FMUL st(0), ST(2)
physicalRuntime_0047c057:
    FADDP ST(5), ST(0)
physicalRuntime_0047c059:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_0047c060:
    FMUL st(0), ST(1)
physicalRuntime_0047c062:
    FADDP ST(5), ST(0)
physicalRuntime_0047c064:
    FXCH ST(5)
physicalRuntime_0047c066:
    FMULP ST(1), ST(0)
physicalRuntime_0047c068:
    FADDP ST(2), ST(0)
physicalRuntime_0047c06a:
    FXCH ST(3)
physicalRuntime_0047c06c:
    FMUL dword ptr [ESP + 0x94]
physicalRuntime_0047c073:
    FADDP ST(1), ST(0)
physicalRuntime_0047c075:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_0047c07c:
    FSUB dword ptr [ESP + 0x140]
physicalRuntime_0047c083:
    FSTP dword ptr [ESP + 0xc0]
physicalRuntime_0047c08a:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_0047c091:
    FSUBR dword ptr [ESP + 0x4c8]
physicalRuntime_0047c098:
    FSTP dword ptr [ESP + 0x120]
physicalRuntime_0047c09f:
    FXCH ST(2)
physicalRuntime_0047c0a1:
    FSUBR dword ptr [ESP + 0x4cc]
physicalRuntime_0047c0a8:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_0047c0af:
    FLD dword ptr [ESP + 0x144]
physicalRuntime_0047c0b6:
    FSUBR dword ptr [ESP + 0x4d0]
physicalRuntime_0047c0bd:
    FSTP dword ptr [ESP + 0x144]
physicalRuntime_0047c0c4:
    FLD dword ptr [ESP + 0x11c]
physicalRuntime_0047c0cb:
    FLD dword ptr [ESP + 0xd4]
physicalRuntime_0047c0d2:
    FSUBR ST(1), ST(0)
physicalRuntime_0047c0d4:
    FSUBRP ST(3), ST(0)
physicalRuntime_0047c0d6:
    FSTP dword ptr [ESP + 0x11c]
physicalRuntime_0047c0dd:
    FSUBR dword ptr [ESP + 0x4d8]
physicalRuntime_0047c0e4:
    FSTP dword ptr [ESP + 0x98]
physicalRuntime_0047c0eb:
    FLD dword ptr [ESP + 0x124]
physicalRuntime_0047c0f2:
    FSUBR dword ptr [ESP + 0x4dc]
physicalRuntime_0047c0f9:
    FSTP dword ptr [ESP + 0x124]
physicalRuntime_0047c100:
    FLD dword ptr [ESP + 0x130]
physicalRuntime_0047c107:
    FSUBR dword ptr [ESP + 0x4e0]
physicalRuntime_0047c10e:
    FSTP dword ptr [ESP + 0x130]
physicalRuntime_0047c115:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_0047c11c:
    FLD dword ptr [ESP + 0x428]
physicalRuntime_0047c123:
    FLD ST(0)
physicalRuntime_0047c125:
    FLD dword ptr [ESP + 0x494]
physicalRuntime_0047c12c:
    FMUL ST(1), ST(0)
physicalRuntime_0047c12e:
    FLD dword ptr [ESP + 0x498]
physicalRuntime_0047c135:
    FLD ST(0)
physicalRuntime_0047c137:
    FLD dword ptr [ESP + 0x110]
physicalRuntime_0047c13e:
    FMUL ST(1), ST(0)
physicalRuntime_0047c140:
    FXCH ST(1)
physicalRuntime_0047c142:
    FADDP ST(4), ST(0)
physicalRuntime_0047c144:
    FLD dword ptr [ESP + 0x49c]
physicalRuntime_0047c14b:
    FLD ST(0)
physicalRuntime_0047c14d:
    FLD dword ptr [ESP + 0x108]
physicalRuntime_0047c154:
    FMUL ST(1), ST(0)
physicalRuntime_0047c156:
    FXCH ST(1)
physicalRuntime_0047c158:
    FADDP ST(6), ST(0)
physicalRuntime_0047c15a:
    FXCH ST(5)
physicalRuntime_0047c15c:
    FSTP dword ptr [ESP + 0x140]
physicalRuntime_0047c163:
    FLD ST(5)
physicalRuntime_0047c165:
    FMUL dword ptr [ESP + 0x4a0]
physicalRuntime_0047c16c:
    FLD dword ptr [ESP + 0x4a4]
physicalRuntime_0047c173:
    FMUL st(0), ST(3)
physicalRuntime_0047c175:
    FADDP ST(1), ST(0)
physicalRuntime_0047c177:
    FLD dword ptr [ESP + 0x4a8]
physicalRuntime_0047c17e:
    FMUL st(0), ST(6)
physicalRuntime_0047c180:
    FADDP ST(1), ST(0)
physicalRuntime_0047c182:
    FSTP dword ptr [ESP + 0x13c]
physicalRuntime_0047c189:
    FLD dword ptr [ESP + 0x4ac]
physicalRuntime_0047c190:
    FMUL ST(6), ST(0)
physicalRuntime_0047c192:
    FLD dword ptr [ESP + 0x4b0]
physicalRuntime_0047c199:
    FMULP ST(3), ST(0)
physicalRuntime_0047c19b:
    FXCH ST(2)
physicalRuntime_0047c19d:
    FADDP ST(6), ST(0)
physicalRuntime_0047c19f:
    FLD dword ptr [ESP + 0x4b4]
physicalRuntime_0047c1a6:
    FLD ST(0)
physicalRuntime_0047c1a8:
    FMULP ST(6), ST(0)
physicalRuntime_0047c1aa:
    FXCH ST(5)
physicalRuntime_0047c1ac:
    FADDP ST(6), ST(0)
physicalRuntime_0047c1ae:
    FXCH ST(5)
physicalRuntime_0047c1b0:
    FSTP dword ptr [ESP + 0x138]
physicalRuntime_0047c1b7:
    FLD dword ptr [ESP + 0x10c]
physicalRuntime_0047c1be:
    FMUL ST(3), ST(0)
physicalRuntime_0047c1c0:
    FLD dword ptr [ESP + 0x438]
physicalRuntime_0047c1c7:
    FLD ST(0)
physicalRuntime_0047c1c9:
    FMULP ST(4), ST(0)
physicalRuntime_0047c1cb:
    FXCH ST(3)
physicalRuntime_0047c1cd:
    FADDP ST(4), ST(0)
physicalRuntime_0047c1cf:
    FLD dword ptr [ESP + 0x118]
physicalRuntime_0047c1d6:
    FMUL ST(6), ST(0)
physicalRuntime_0047c1d8:
    FXCH ST(6)
physicalRuntime_0047c1da:
    FADDP ST(4), ST(0)
physicalRuntime_0047c1dc:
    FXCH ST(3)
physicalRuntime_0047c1de:
    FSTP dword ptr [ESP + 0x134]
physicalRuntime_0047c1e5:
    FLD ST(1)
physicalRuntime_0047c1e7:
    FLD dword ptr [ESP + 0x4a0]
physicalRuntime_0047c1ee:
    FMUL st(0), ST(4)
physicalRuntime_0047c1f0:
    FXCH ST(5)
physicalRuntime_0047c1f2:
    FMUL st(0), ST(6)
physicalRuntime_0047c1f4:
    FLD dword ptr [ESP + 0x4a4]
physicalRuntime_0047c1fb:
    FMUL ST(2), ST(0)
physicalRuntime_0047c1fd:
    FXCH ST(2)
physicalRuntime_0047c1ff:
    FADDP ST(6), ST(0)
physicalRuntime_0047c201:
    FLD dword ptr [ESP + 0x4a8]
physicalRuntime_0047c208:
    FMULP ST(7), ST(0)
physicalRuntime_0047c20a:
    FXCH ST(6)
physicalRuntime_0047c20c:
    FADDP ST(5), ST(0)
physicalRuntime_0047c20e:
    FXCH ST(4)
physicalRuntime_0047c210:
    FSTP dword ptr [ESP + 0x12c]
physicalRuntime_0047c217:
    FLD ST(0)
physicalRuntime_0047c219:
    FMULP ST(3), ST(0)
physicalRuntime_0047c21b:
    FLD dword ptr [ESP + 0x4b0]
physicalRuntime_0047c222:
    FMUL ST(2), ST(0)
physicalRuntime_0047c224:
    FXCH ST(2)
physicalRuntime_0047c226:
    FADDP ST(3), ST(0)
physicalRuntime_0047c228:
    FXCH ST(4)
physicalRuntime_0047c22a:
    FADDP ST(2), ST(0)
physicalRuntime_0047c22c:
    FXCH ST(1)
physicalRuntime_0047c22e:
    FSTP dword ptr [ESP + 0x128]
physicalRuntime_0047c235:
    FLD dword ptr [ESP + 0x494]
physicalRuntime_0047c23c:
    FLD dword ptr [ESP + 0x114]
physicalRuntime_0047c243:
    FMUL ST(1), ST(0)
physicalRuntime_0047c245:
    FMUL ST(4), ST(0)
physicalRuntime_0047c247:
    FLD dword ptr [ESP + 0x498]
physicalRuntime_0047c24e:
    FLD dword ptr [ESP + 0x104]
physicalRuntime_0047c255:
    FMUL ST(1), ST(0)
physicalRuntime_0047c257:
    FXCH ST(1)
physicalRuntime_0047c259:
    FADDP ST(3), ST(0)
physicalRuntime_0047c25b:
    FMUL ST(4), ST(0)
physicalRuntime_0047c25d:
    FLD dword ptr [ESP + 0x448]
physicalRuntime_0047c264:
    FXCH ST(1)
physicalRuntime_0047c266:
    FMUL ST(4), ST(0)
physicalRuntime_0047c268:
    FXCH ST(4)
physicalRuntime_0047c26a:
    FADDP ST(6), ST(0)
physicalRuntime_0047c26c:
    FLD dword ptr [ESP + 0x49c]
physicalRuntime_0047c273:
    FMUL st(0), ST(1)
physicalRuntime_0047c275:
    FADDP ST(3), ST(0)
physicalRuntime_0047c277:
    FXCH ST(2)
physicalRuntime_0047c279:
    FSTP dword ptr [ESP + 0x148]
physicalRuntime_0047c280:
    FLD dword ptr [ESP + 0x4a0]
physicalRuntime_0047c287:
    FMUL st(0), ST(1)
physicalRuntime_0047c289:
    FADDP ST(4), ST(0)
physicalRuntime_0047c28b:
    FLD dword ptr [ESP + 0x4a8]
physicalRuntime_0047c292:
    FMUL st(0), ST(2)
physicalRuntime_0047c294:
    FADDP ST(4), ST(0)
physicalRuntime_0047c296:
    FXCH ST(3)
physicalRuntime_0047c298:
    FSTP dword ptr [ESP + 0x14c]
physicalRuntime_0047c29f:
    FLD dword ptr [ESP + 0x4b4]
physicalRuntime_0047c2a6:
    FMUL st(0), ST(1)
physicalRuntime_0047c2a8:
    FADDP ST(4), ST(0)
physicalRuntime_0047c2aa:
    FLD ST(2)
physicalRuntime_0047c2ac:
    FXCH ST(4)
physicalRuntime_0047c2ae:
    FSTP dword ptr [ESP + 0x150]
physicalRuntime_0047c2b5:
    FLD dword ptr [ESP + 0x138]
physicalRuntime_0047c2bc:
    FMUL ST(4), ST(0)
physicalRuntime_0047c2be:
    FLD dword ptr [ESP + 0x13c]
physicalRuntime_0047c2c5:
    FLD ST(0)
physicalRuntime_0047c2c7:
    FMUL dword ptr [ESP + 0x10c]
physicalRuntime_0047c2ce:
    FADDP ST(6), ST(0)
physicalRuntime_0047c2d0:
    FLD dword ptr [ESP + 0x428]
physicalRuntime_0047c2d7:
    FLD dword ptr [ESP + 0x140]
physicalRuntime_0047c2de:
    FMUL ST(1), ST(0)
physicalRuntime_0047c2e0:
    FXCH ST(1)
physicalRuntime_0047c2e2:
    FADDP ST(7), ST(0)
physicalRuntime_0047c2e4:
    FXCH ST(6)
physicalRuntime_0047c2e6:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_0047c2ed:
    FLD ST(1)
physicalRuntime_0047c2ef:
    FMUL st(0), ST(4)
physicalRuntime_0047c2f1:
    FLD dword ptr [ESP + 0x438]
physicalRuntime_0047c2f8:
    FMUL st(0), ST(2)
physicalRuntime_0047c2fa:
    FADDP ST(1), ST(0)
physicalRuntime_0047c2fc:
    FLD dword ptr [ESP + 0x110]
physicalRuntime_0047c303:
    FMUL st(0), ST(7)
physicalRuntime_0047c305:
    FADDP ST(1), ST(0)
physicalRuntime_0047c307:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_0047c30e:
    FXCH ST(1)
physicalRuntime_0047c310:
    FMUL st(0), ST(2)
physicalRuntime_0047c312:
    FLD dword ptr [ESP + 0x118]
physicalRuntime_0047c319:
    FMUL ST(2), ST(0)
physicalRuntime_0047c31b:
    FXCH ST(2)
physicalRuntime_0047c31d:
    FADDP ST(1), ST(0)
physicalRuntime_0047c31f:
    FXCH ST(5)
physicalRuntime_0047c321:
    FMUL dword ptr [ESP + 0x108]
physicalRuntime_0047c328:
    FADDP ST(5), ST(0)
physicalRuntime_0047c32a:
    FXCH ST(4)
physicalRuntime_0047c32c:
    FSTP dword ptr [ESP + 0x138]
physicalRuntime_0047c333:
    FLD dword ptr [ESP + 0x128]
physicalRuntime_0047c33a:
    FMUL ST(3), ST(0)
physicalRuntime_0047c33c:
    FLD dword ptr [ESP + 0x12c]
physicalRuntime_0047c343:
    FLD ST(0)
physicalRuntime_0047c345:
    FMUL dword ptr [ESP + 0x10c]
physicalRuntime_0047c34c:
    FADDP ST(5), ST(0)
physicalRuntime_0047c34e:
    FLD dword ptr [ESP + 0x428]
physicalRuntime_0047c355:
    FLD dword ptr [ESP + 0x134]
physicalRuntime_0047c35c:
    FMUL ST(1), ST(0)
physicalRuntime_0047c35e:
    FXCH ST(1)
physicalRuntime_0047c360:
    FADDP ST(6), ST(0)
physicalRuntime_0047c362:
    FXCH ST(5)
physicalRuntime_0047c364:
    FSTP dword ptr [ESP + 0x140]
physicalRuntime_0047c36b:
    FLD ST(1)
physicalRuntime_0047c36d:
    FMUL st(0), ST(4)
physicalRuntime_0047c36f:
    FLD dword ptr [ESP + 0x438]
physicalRuntime_0047c376:
    FMUL st(0), ST(2)
physicalRuntime_0047c378:
    FADDP ST(1), ST(0)
physicalRuntime_0047c37a:
    FLD dword ptr [ESP + 0x110]
physicalRuntime_0047c381:
    FMUL st(0), ST(6)
physicalRuntime_0047c383:
    FADDP ST(1), ST(0)
physicalRuntime_0047c385:
    FSTP dword ptr [ESP + 0x13c]
physicalRuntime_0047c38c:
    FXCH ST(1)
physicalRuntime_0047c38e:
    FMUL st(0), ST(2)
physicalRuntime_0047c390:
    FXCH ST(1)
physicalRuntime_0047c392:
    FMUL st(0), ST(5)
physicalRuntime_0047c394:
    FADDP ST(1), ST(0)
physicalRuntime_0047c396:
    FXCH ST(3)
physicalRuntime_0047c398:
    FMUL dword ptr [ESP + 0x108]
physicalRuntime_0047c39f:
    FADDP ST(3), ST(0)
physicalRuntime_0047c3a1:
    FXCH ST(2)
physicalRuntime_0047c3a3:
    FSTP dword ptr [ESP + 0x128]
physicalRuntime_0047c3aa:
    FLD dword ptr [ESP + 0x114]
physicalRuntime_0047c3b1:
    FLD dword ptr [ESP + 0x150]
physicalRuntime_0047c3b8:
    FMUL ST(1), ST(0)
physicalRuntime_0047c3ba:
    FMUL ST(2), ST(0)
physicalRuntime_0047c3bc:
    FMULP ST(3), ST(0)
physicalRuntime_0047c3be:
    FLD dword ptr [ESP + 0x10c]
physicalRuntime_0047c3c5:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_0047c3cc:
    FMUL ST(1), ST(0)
physicalRuntime_0047c3ce:
    FXCH ST(1)
physicalRuntime_0047c3d0:
    FADDP ST(2), ST(0)
physicalRuntime_0047c3d2:
    FLD dword ptr [ESP + 0x428]
physicalRuntime_0047c3d9:
    FLD dword ptr [ESP + 0x148]
physicalRuntime_0047c3e0:
    FMUL ST(1), ST(0)
physicalRuntime_0047c3e2:
    FXCH ST(1)
physicalRuntime_0047c3e4:
    FADDP ST(3), ST(0)
physicalRuntime_0047c3e6:
    FLD dword ptr [ESP + 0x438]
physicalRuntime_0047c3ed:
    FMUL st(0), ST(2)
physicalRuntime_0047c3ef:
    FADDP ST(4), ST(0)
physicalRuntime_0047c3f1:
    FLD dword ptr [ESP + 0x110]
physicalRuntime_0047c3f8:
    FMUL st(0), ST(1)
physicalRuntime_0047c3fa:
    FADDP ST(4), ST(0)
physicalRuntime_0047c3fc:
    FXCH ST(5)
physicalRuntime_0047c3fe:
    FMULP ST(1), ST(0)
physicalRuntime_0047c400:
    FADDP ST(3), ST(0)
physicalRuntime_0047c402:
    FXCH ST(3)
physicalRuntime_0047c404:
    FMUL dword ptr [ESP + 0x108]
physicalRuntime_0047c40b:
    FADDP ST(2), ST(0)
physicalRuntime_0047c40d:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_0047c414:
    FSUB dword ptr [ESP + 0x94]
physicalRuntime_0047c41b:
    FST dword ptr [ESP + 0xc0]
physicalRuntime_0047c422:
    FST dword ptr [ESP + 0x4c4]
physicalRuntime_0047c429:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_0047c430:
    FSUB dword ptr [ESP + 0x140]
physicalRuntime_0047c437:
    FST dword ptr [ESP + 0x120]
physicalRuntime_0047c43e:
    FST dword ptr [ESP + 0x4c8]
physicalRuntime_0047c445:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_0047c44c:
    FSUBRP ST(5), ST(0)
physicalRuntime_0047c44e:
    FXCH ST(4)
physicalRuntime_0047c450:
    FST dword ptr [ESP + 0x88]
physicalRuntime_0047c457:
    FSTP dword ptr [ESP + 0x4cc]
physicalRuntime_0047c45e:
    FLD dword ptr [ESP + 0x144]
physicalRuntime_0047c465:
    FSUB dword ptr [ESP + 0x90]
physicalRuntime_0047c46c:
    FST dword ptr [ESP + 0x144]
physicalRuntime_0047c473:
    FST dword ptr [ESP + 0x4d0]
physicalRuntime_0047c47a:
    FLD dword ptr [ESP + 0x11c]
physicalRuntime_0047c481:
    FSUB dword ptr [ESP + 0x13c]
physicalRuntime_0047c488:
    FMUL ST(2), ST(0)
physicalRuntime_0047c48a:
    FST dword ptr [ESP + 0x11c]
physicalRuntime_0047c491:
    FST dword ptr [ESP + 0x4d4]
physicalRuntime_0047c498:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_0047c49f:
    FSUBRP ST(4), ST(0)
physicalRuntime_0047c4a1:
    FXCH ST(3)
physicalRuntime_0047c4a3:
    FST dword ptr [ESP + 0x98]
physicalRuntime_0047c4aa:
    FST dword ptr [ESP + 0x4d8]
physicalRuntime_0047c4b1:
    FLD dword ptr [ESP + 0x124]
physicalRuntime_0047c4b8:
    FSUB dword ptr [ESP + 0x138]
physicalRuntime_0047c4bf:
    FST dword ptr [ESP + 0x124]
physicalRuntime_0047c4c6:
    FSTP dword ptr [ESP + 0x4dc]
physicalRuntime_0047c4cd:
    FLD dword ptr [ESP + 0x130]
physicalRuntime_0047c4d4:
    FSUB dword ptr [ESP + 0x128]
physicalRuntime_0047c4db:
    FST dword ptr [ESP + 0x130]
physicalRuntime_0047c4e2:
    FST dword ptr [ESP + 0x4e0]
physicalRuntime_0047c4e9:
    FLD dword ptr [ESP + 0xd4]
physicalRuntime_0047c4f0:
    FSUBRP ST(6), ST(0)
physicalRuntime_0047c4f2:
    FLD ST(6)
physicalRuntime_0047c4f4:
    FXCH ST(6)
physicalRuntime_0047c4f6:
    FST dword ptr [ESP + 0xd4]
physicalRuntime_0047c4fd:
    FXCH ST(2)
physicalRuntime_0047c4ff:
    FMULP ST(6), ST(0)
physicalRuntime_0047c501:
    FLD ST(2)
physicalRuntime_0047c503:
    FXCH ST(2)
physicalRuntime_0047c505:
    FST dword ptr [ESP + 0x4e4]
physicalRuntime_0047c50c:
    FXCH ST(1)
physicalRuntime_0047c50e:
    FMULP ST(2), ST(0)
physicalRuntime_0047c510:
    FXCH ST(3)
physicalRuntime_0047c512:
    FST dword ptr [ESP + 0x150]
physicalRuntime_0047c519:
    FMULP ST(3), ST(0)
physicalRuntime_0047c51b:
    FXCH ST(4)
physicalRuntime_0047c51d:
    FST dword ptr [ESP + 0x14c]
physicalRuntime_0047c524:
    FXCH ST(4)
physicalRuntime_0047c526:
    FST dword ptr [ESP + 0x148]
physicalRuntime_0047c52d:
    FLD dword ptr [ESP + 0x124]
physicalRuntime_0047c534:
    FLD ST(0)
physicalRuntime_0047c536:
    FMULP ST(6), ST(0)
physicalRuntime_0047c538:
    FXCH ST(5)
physicalRuntime_0047c53a:
    FADDP ST(3), ST(0)
physicalRuntime_0047c53c:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_0047c543:
    FLD ST(0)
physicalRuntime_0047c545:
    FMULP ST(2), ST(0)
physicalRuntime_0047c547:
    FXCH ST(1)
physicalRuntime_0047c549:
    FADDP ST(3), ST(0)
physicalRuntime_0047c54b:
    FMUL st(0), ST(3)
physicalRuntime_0047c54d:
    FMULP ST(4), ST(0)
physicalRuntime_0047c54f:
    FXCH ST(3)
physicalRuntime_0047c551:
    FSUBP ST(1), ST(0)
physicalRuntime_0047c553:
    FLD ST(3)
physicalRuntime_0047c555:
    FMULP ST(3), ST(0)
physicalRuntime_0047c557:
    FLD dword ptr [ESP + 0xd4]
physicalRuntime_0047c55e:
    FMUL ST(3), ST(0)
physicalRuntime_0047c560:
    FXCH ST(3)
physicalRuntime_0047c562:
    FSUBP ST(1), ST(0)
physicalRuntime_0047c564:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_0047c56b:
    FLD ST(0)
physicalRuntime_0047c56d:
    FLD ST(3)
physicalRuntime_0047c56f:
    FLD dword ptr [ESP + 0x130]
physicalRuntime_0047c576:
    FMUL ST(2), ST(0)
physicalRuntime_0047c578:
    FXCH ST(1)
physicalRuntime_0047c57a:
    FMUL st(0), ST(6)
physicalRuntime_0047c57c:
    FXCH ST(2)
physicalRuntime_0047c57e:
    FMUL dword ptr [ESP + 0xc0]
physicalRuntime_0047c585:
    FSUBP ST(4), ST(0)
physicalRuntime_0047c587:
    FLD ST(0)
physicalRuntime_0047c589:
    FMUL st(0), ST(3)
physicalRuntime_0047c58b:
    FSUBP ST(2), ST(0)
physicalRuntime_0047c58d:
    FXCH ST(1)
physicalRuntime_0047c58f:
    FDIV st(0), ST(3)
physicalRuntime_0047c591:
    FSTP dword ptr [ESP + 0x254]
physicalRuntime_0047c598:
    FXCH ST(5)
physicalRuntime_0047c59a:
    FCHS
physicalRuntime_0047c59c:
    FMUL st(0), ST(4)
physicalRuntime_0047c59e:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_0047c5a5:
    FMUL ST(6), ST(0)
physicalRuntime_0047c5a7:
    FXCH ST(6)
physicalRuntime_0047c5a9:
    FADDP ST(1), ST(0)
physicalRuntime_0047c5ab:
    FDIV st(0), ST(2)
physicalRuntime_0047c5ad:
    FXCH ST(3)
physicalRuntime_0047c5af:
    FMUL st(0), ST(5)
physicalRuntime_0047c5b1:
    FXCH ST(3)
physicalRuntime_0047c5b3:
    FSTP dword ptr [ESP + 0x258]
physicalRuntime_0047c5ba:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_0047c5c1:
    FSUBRP ST(3), ST(0)
physicalRuntime_0047c5c3:
    FXCH ST(1)
physicalRuntime_0047c5c5:
    FDIV ST(2), ST(0)
physicalRuntime_0047c5c7:
    FXCH ST(2)
physicalRuntime_0047c5c9:
    FSTP dword ptr [ESP + 0x25c]
physicalRuntime_0047c5d0:
    FLD dword ptr [ESP + 0x144]
physicalRuntime_0047c5d7:
    FLD ST(0)
physicalRuntime_0047c5d9:
    FCHS
physicalRuntime_0047c5db:
    FMUL st(0), ST(4)
physicalRuntime_0047c5dd:
    FLD dword ptr [ESP + 0x124]
physicalRuntime_0047c5e4:
    FLD ST(0)
physicalRuntime_0047c5e6:
    FMUL st(0), ST(4)
physicalRuntime_0047c5e8:
    FADDP ST(2), ST(0)
physicalRuntime_0047c5ea:
    FXCH ST(1)
physicalRuntime_0047c5ec:
    FDIV st(0), ST(4)
physicalRuntime_0047c5ee:
    FSTP dword ptr [ESP + 0x260]
physicalRuntime_0047c5f5:
    FLD ST(0)
physicalRuntime_0047c5f7:
    FMUL st(0), ST(6)
physicalRuntime_0047c5f9:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_0047c600:
    FMUL ST(6), ST(0)
physicalRuntime_0047c602:
    FXCH ST(1)
physicalRuntime_0047c604:
    FSUBP ST(6), ST(0)
physicalRuntime_0047c606:
    FXCH ST(4)
physicalRuntime_0047c608:
    FDIV ST(5), ST(0)
physicalRuntime_0047c60a:
    FXCH ST(4)
physicalRuntime_0047c60c:
    FCHS
physicalRuntime_0047c60e:
    FMUL ST(3), ST(0)
physicalRuntime_0047c610:
    FXCH ST(5)
physicalRuntime_0047c612:
    FSTP dword ptr [ESP + 0x264]
physicalRuntime_0047c619:
    FXCH ST(1)
physicalRuntime_0047c61b:
    FMUL ST(5), ST(0)
physicalRuntime_0047c61d:
    FXCH ST(5)
physicalRuntime_0047c61f:
    FADDP ST(2), ST(0)
physicalRuntime_0047c621:
    FXCH ST(1)
physicalRuntime_0047c623:
    FDIV st(0), ST(2)
physicalRuntime_0047c625:
    FSTP dword ptr [ESP + 0x268]
physicalRuntime_0047c62c:
    FLD dword ptr [ESP + 0x11c]
physicalRuntime_0047c633:
    FMUL st(0), ST(1)
physicalRuntime_0047c635:
    FLD dword ptr [ESP + 0x148]
physicalRuntime_0047c63c:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047c63e:
    FDIV st(0), ST(2)
physicalRuntime_0047c640:
    FSTP dword ptr [ESP + 0x26c]
physicalRuntime_0047c647:
    FXCH ST(2)
physicalRuntime_0047c649:
    FMUL dword ptr [ESP + 0x130]
physicalRuntime_0047c650:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_0047c657:
    FMUL ST(3), ST(0)
physicalRuntime_0047c659:
    FXCH ST(3)
physicalRuntime_0047c65b:
    FADDP ST(1), ST(0)
physicalRuntime_0047c65d:
    FDIV st(0), ST(1)
physicalRuntime_0047c65f:
    FXCH ST(2)
physicalRuntime_0047c661:
    FMULP ST(3), ST(0)
physicalRuntime_0047c663:
    FXCH ST(1)
physicalRuntime_0047c665:
    FSTP dword ptr [ESP + 0x270]
physicalRuntime_0047c66c:
    FLD dword ptr [ESP + 0x150]
physicalRuntime_0047c673:
    FSUBRP ST(2), ST(0)
physicalRuntime_0047c675:
    FDIVP ST(1), ST(0)
physicalRuntime_0047c677:
    FSTP dword ptr [ESP + 0x274]
physicalRuntime_0047c67e:
    FLD dword ptr [ESP + 0x4b8]
physicalRuntime_0047c685:
    FSUB dword ptr [ESP + 0x314]
physicalRuntime_0047c68c:
    FSTP dword ptr [ESP + 0xd0]
physicalRuntime_0047c693:
    FLD dword ptr [ESP + 0x4bc]
physicalRuntime_0047c69a:
    FSUB dword ptr [ESP + 0x318]
physicalRuntime_0047c6a1:
    FSTP dword ptr [ESP + 0xcc]
physicalRuntime_0047c6a8:
    FLD dword ptr [ESP + 0x4c0]
physicalRuntime_0047c6af:
    FSUB dword ptr [ESP + 0x31c]
physicalRuntime_0047c6b6:
    FSTP dword ptr [ESP + 0xc4]
physicalRuntime_0047c6bd:
    FLD dword ptr [ESP + 0x41c]
physicalRuntime_0047c6c4:
    FMUL dword ptr [ESP + 0xbc]
physicalRuntime_0047c6cb:
    FLD dword ptr [ESP + 0x420]
physicalRuntime_0047c6d2:
    FMUL dword ptr [ESP + 0xb0]
physicalRuntime_0047c6d9:
    FADDP ST(1), ST(0)
physicalRuntime_0047c6db:
    FLD dword ptr [ESP + 0x424]
physicalRuntime_0047c6e2:
    FMUL dword ptr [ESP + 0xa4]
physicalRuntime_0047c6e9:
    FADDP ST(1), ST(0)
physicalRuntime_0047c6eb:
    FST dword ptr [ESP + 0x3c8]
physicalRuntime_0047c6f2:
    FLD dword ptr [ESP + 0x41c]
physicalRuntime_0047c6f9:
    FMUL dword ptr [ESP + 0xb8]
physicalRuntime_0047c700:
    FLD dword ptr [ESP + 0x420]
physicalRuntime_0047c707:
    FMUL dword ptr [ESP + 0xac]
physicalRuntime_0047c70e:
    FADDP ST(1), ST(0)
physicalRuntime_0047c710:
    FLD dword ptr [ESP + 0x424]
physicalRuntime_0047c717:
    FMUL dword ptr [ESP + 0xa0]
physicalRuntime_0047c71e:
    FADDP ST(1), ST(0)
physicalRuntime_0047c720:
    FST dword ptr [ESP + 0x3cc]
physicalRuntime_0047c727:
    FLD dword ptr [ESP + 0x41c]
physicalRuntime_0047c72e:
    FMUL dword ptr [ESP + 0xb4]
physicalRuntime_0047c735:
    FLD dword ptr [ESP + 0x420]
physicalRuntime_0047c73c:
    FMUL dword ptr [ESP + 0xa8]
physicalRuntime_0047c743:
    FADDP ST(1), ST(0)
physicalRuntime_0047c745:
    FLD dword ptr [ESP + 0x424]
physicalRuntime_0047c74c:
    FMUL dword ptr [ESP + 0x9c]
physicalRuntime_0047c753:
    FADDP ST(1), ST(0)
physicalRuntime_0047c755:
    FST dword ptr [ESP + 0x3d0]
physicalRuntime_0047c75c:
    FLD dword ptr [ESP + 0xc98]
physicalRuntime_0047c763:
    FLD ST(1)
physicalRuntime_0047c765:
    FCHS
physicalRuntime_0047c767:
    FXCH ST(1)
physicalRuntime_0047c769:
    FSUB dword ptr [ESP + 0x4b8]
physicalRuntime_0047c770:
    FLD ST(3)
physicalRuntime_0047c772:
    FXCH ST(1)
physicalRuntime_0047c774:
    FMUL ST(3), ST(0)
physicalRuntime_0047c776:
    FLD dword ptr [ESP + 0xc9c]
physicalRuntime_0047c77d:
    FXCH ST(5)
physicalRuntime_0047c77f:
    FCHS
physicalRuntime_0047c781:
    FMULP ST(1), ST(0)
physicalRuntime_0047c783:
    FXCH ST(4)
physicalRuntime_0047c785:
    FSUB dword ptr [ESP + 0x4bc]
physicalRuntime_0047c78c:
    FMUL ST(2), ST(0)
physicalRuntime_0047c78e:
    MOV ECX,dword ptr [ESP + 0x1c]
physicalRuntime_0047c792:
    FLD dword ptr [ESP + 0xca0]
physicalRuntime_0047c799:
    FSUB dword ptr [ESP + 0x4c0]
physicalRuntime_0047c7a0:
    FMUL ST(2), ST(0)
physicalRuntime_0047c7a2:
    FXCH ST(2)
physicalRuntime_0047c7a4:
    FADDP ST(3), ST(0)
physicalRuntime_0047c7a6:
    FLD ST(5)
physicalRuntime_0047c7a8:
    FCHS
physicalRuntime_0047c7aa:
    FMULP ST(2), ST(0)
physicalRuntime_0047c7ac:
    FXCH ST(1)
physicalRuntime_0047c7ae:
    FADDP ST(3), ST(0)
physicalRuntime_0047c7b0:
    FMULP ST(4), ST(0)
physicalRuntime_0047c7b2:
    FXCH ST(3)
physicalRuntime_0047c7b4:
    FADDP ST(2), ST(0)
physicalRuntime_0047c7b6:
    FLD dword ptr [ESP + 0xd0]
physicalRuntime_0047c7bd:
    FADDP ST(3), ST(0)
physicalRuntime_0047c7bf:
    FXCH ST(2)
physicalRuntime_0047c7c1:
    FSTP dword ptr [ESP + 0xd0]
physicalRuntime_0047c7c8:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_0047c7cf:
    FADDP ST(2), ST(0)
physicalRuntime_0047c7d1:
    FXCH ST(1)
physicalRuntime_0047c7d3:
    FSTP dword ptr [ESP + 0xcc]
physicalRuntime_0047c7da:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_0047c7e1:
    FADDP ST(1), ST(0)
physicalRuntime_0047c7e3:
    FSTP dword ptr [ESP + 0xc4]
physicalRuntime_0047c7ea:
    FLD dword ptr [ESP + 0x5cc]
physicalRuntime_0047c7f1:
    FSUB dword ptr [ESP + 0x320]
physicalRuntime_0047c7f8:
    FSTP dword ptr [ESP + 0x150]
physicalRuntime_0047c7ff:
    FLD dword ptr [ESP + 0x5d0]
physicalRuntime_0047c806:
    FSUB dword ptr [ESP + 0x324]
physicalRuntime_0047c80d:
    FSTP dword ptr [ESP + 0x14c]
physicalRuntime_0047c814:
    FLD dword ptr [ESP + 0x5d4]
physicalRuntime_0047c81b:
    FSUB dword ptr [ESP + 0x328]
physicalRuntime_0047c822:
    FSTP dword ptr [ESP + 0x148]
physicalRuntime_0047c829:
    FLD dword ptr [ESP + 0x494]
physicalRuntime_0047c830:
    FMUL dword ptr [ESP + 0x470]
physicalRuntime_0047c837:
    FLD dword ptr [ESP + 0x4a0]
physicalRuntime_0047c83e:
    FMUL dword ptr [ESP + 0x474]
physicalRuntime_0047c845:
    FADDP ST(1), ST(0)
physicalRuntime_0047c847:
    FLD dword ptr [ESP + 0x4ac]
physicalRuntime_0047c84e:
    FMUL dword ptr [ESP + 0x478]
physicalRuntime_0047c855:
    FADDP ST(1), ST(0)
physicalRuntime_0047c857:
    FST dword ptr [ESP + 0x3bc]
physicalRuntime_0047c85e:
    FLD dword ptr [ESP + 0x498]
physicalRuntime_0047c865:
    FMUL dword ptr [ESP + 0x470]
physicalRuntime_0047c86c:
    FLD dword ptr [ESP + 0x4a4]
physicalRuntime_0047c873:
    FMUL dword ptr [ESP + 0x474]
physicalRuntime_0047c87a:
    FADDP ST(1), ST(0)
physicalRuntime_0047c87c:
    FLD dword ptr [ESP + 0x4b0]
physicalRuntime_0047c883:
    FMUL dword ptr [ESP + 0x478]
physicalRuntime_0047c88a:
    FADDP ST(1), ST(0)
physicalRuntime_0047c88c:
    FLD ST(0)
physicalRuntime_0047c88e:
    FXCH ST(1)
physicalRuntime_0047c890:
    FST dword ptr [ESP + 0x3c0]
physicalRuntime_0047c897:
    FCHS
physicalRuntime_0047c899:
    FLD dword ptr [ESP + 0x49c]
physicalRuntime_0047c8a0:
    FMUL dword ptr [ESP + 0x470]
physicalRuntime_0047c8a7:
    FLD dword ptr [ESP + 0x4a8]
physicalRuntime_0047c8ae:
    FMUL dword ptr [ESP + 0x474]
physicalRuntime_0047c8b5:
    FADDP ST(1), ST(0)
physicalRuntime_0047c8b7:
    FLD dword ptr [ESP + 0x4b4]
physicalRuntime_0047c8be:
    FMUL dword ptr [ESP + 0x478]
physicalRuntime_0047c8c5:
    FADDP ST(1), ST(0)
physicalRuntime_0047c8c7:
    FLD ST(0)
physicalRuntime_0047c8c9:
    FXCH ST(1)
physicalRuntime_0047c8cb:
    FST dword ptr [ESP + 0x3c4]
physicalRuntime_0047c8d2:
    FXCH ST(1)
physicalRuntime_0047c8d4:
    FCHS
physicalRuntime_0047c8d6:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0047c8d8:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_0047c8df:
    MOV EDX,dword ptr [ESP + 0x600]
physicalRuntime_0047c8e6:
    FSUB dword ptr [ESP + 0x5cc]
physicalRuntime_0047c8ed:
    FMUL ST(2), ST(0)
physicalRuntime_0047c8ef:
    FMULP ST(3), ST(0)
physicalRuntime_0047c8f1:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_0047c8f8:
    FSUB dword ptr [ESP + 0x5d0]
physicalRuntime_0047c8ff:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_0047c906:
    FXCH ST(1)
physicalRuntime_0047c908:
    FMUL ST(2), ST(0)
physicalRuntime_0047c90a:
    FXCH ST(1)
physicalRuntime_0047c90c:
    FSUB dword ptr [ESP + 0x5d4]
physicalRuntime_0047c913:
    FMUL ST(5), ST(0)
physicalRuntime_0047c915:
    FXCH ST(5)
physicalRuntime_0047c917:
    FADDP ST(2), ST(0)
physicalRuntime_0047c919:
    FLD ST(5)
physicalRuntime_0047c91b:
    FCHS
physicalRuntime_0047c91d:
    FMULP ST(5), ST(0)
physicalRuntime_0047c91f:
    FXCH ST(4)
physicalRuntime_0047c921:
    FADDP ST(2), ST(0)
physicalRuntime_0047c923:
    FXCH ST(3)
physicalRuntime_0047c925:
    FMULP ST(4), ST(0)
physicalRuntime_0047c927:
    FXCH ST(3)
physicalRuntime_0047c929:
    FADDP ST(1), ST(0)
physicalRuntime_0047c92b:
    FLD dword ptr [ESP + 0x150]
physicalRuntime_0047c932:
    FADDP ST(2), ST(0)
physicalRuntime_0047c934:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_0047c93b:
    FADDP ST(3), ST(0)
physicalRuntime_0047c93d:
    FLD dword ptr [ESP + 0x148]
physicalRuntime_0047c944:
    FADDP ST(1), ST(0)
physicalRuntime_0047c946:
    FLD dword ptr [ESP + 0xd0]
physicalRuntime_0047c94d:
    FSUBRP ST(2), ST(0)
physicalRuntime_0047c94f:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_0047c956:
    FSUBRP ST(3), ST(0)
physicalRuntime_0047c958:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_0047c95f:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047c961:
    FXCH ST(1)
physicalRuntime_0047c963:
    FSTP dword ptr [ESP + 0x308]
physicalRuntime_0047c96a:
    FXCH ST(1)
physicalRuntime_0047c96c:
    FSTP dword ptr [ESP + 0x30c]
physicalRuntime_0047c973:
    FSTP dword ptr [ESP + 0x310]
physicalRuntime_0047c97a:
    PUSH dword ptr [EDX]
physicalRuntime_0047c97c:
    MOV EDX,dword ptr [ESP + 0x600]
physicalRuntime_0047c983:
    PUSH dword ptr [EDX]
physicalRuntime_0047c985:
    LEA EDX,[ESP + 0x310]
physicalRuntime_0047c98c:
    PUSH EDX
physicalRuntime_0047c98d:
    LEA EDX,[ESP + 0x260]
physicalRuntime_0047c994:
    PUSH EDX
physicalRuntime_0047c995:
    LEA EDX,[ESP + 0x4d4]
physicalRuntime_0047c99c:
    PUSH EDX
physicalRuntime_0047c99d:
    LEA EDX,[ESP + 0x4a8]
physicalRuntime_0047c9a4:
    PUSH EDX
physicalRuntime_0047c9a5:
    LEA EDX,[ESP + 0x410]
physicalRuntime_0047c9ac:
    PUSH EDX
physicalRuntime_0047c9ad:
    LEA EDX,[ESP + 0x48c]
physicalRuntime_0047c9b4:
    PUSH EDX
physicalRuntime_0047c9b5:
    LEA EDX,[ESP + 0x340]
physicalRuntime_0047c9bc:
    PUSH EDX
physicalRuntime_0047c9bd:
    LEA EDX,[ESP + 0x5f0]
physicalRuntime_0047c9c4:
    PUSH EDX
physicalRuntime_0047c9c5:
    LEA EDX,[ESP + 0xb70]
physicalRuntime_0047c9cc:
    PUSH EDX
physicalRuntime_0047c9cd:
    LEA EDX,[ESP + 0xcc4]
physicalRuntime_0047c9d4:
    PUSH EDX
physicalRuntime_0047c9d5:
    LEA EDX,[ESP + 0xcec]
physicalRuntime_0047c9dc:
    PUSH EDX
physicalRuntime_0047c9dd:
    MOV EDX,dword ptr [ESP + 0x54]
physicalRuntime_0047c9e1:
    PUSH EDX
physicalRuntime_0047c9e2:
    MOV EDX,dword ptr [ESP + 0x84]
physicalRuntime_0047c9e9:
    PUSH EDX
physicalRuntime_0047c9ea:
    MOV EDX,dword ptr [ESP + 0x84]
physicalRuntime_0047c9f1:
    PUSH EDX
physicalRuntime_0047c9f2:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_0047c9f6:
    PUSH EDX
physicalRuntime_0047c9f7:
    LEA EDX,[ESP + 0x5bc]
physicalRuntime_0047c9fe:
    PUSH EDX
physicalRuntime_0047c9ff:
    CALL dword ptr [EAX + 0x34]
physicalRuntime_0047ca02:
    FLD dword ptr [ESP + 0x57c]
physicalRuntime_0047ca09:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_0047ca0d:
    FMUL dword ptr [physicalRuntimeConstant008faad4]
physicalRuntime_0047ca13:
    FST dword ptr [ESP + 0x57c]
physicalRuntime_0047ca1a:
    TEST dword ptr [EDX + 0x250],0x8000
physicalRuntime_0047ca24:
    JNZ physicalRuntime_0047cb21
physicalRuntime_0047ca2a:
    FSTP ST(0)
physicalRuntime_0047ca2c:
    FLD dword ptr [ESP + 0xc98]
physicalRuntime_0047ca33:
    FSUB dword ptr [ESP + 0xcbc]
physicalRuntime_0047ca3a:
    FLD dword ptr [ESP + 0xc9c]
physicalRuntime_0047ca41:
    FSUB dword ptr [ESP + 0xcc0]
physicalRuntime_0047ca48:
    FLD dword ptr [ESP + 0xca0]
physicalRuntime_0047ca4f:
    FSUB dword ptr [ESP + 0xcc4]
physicalRuntime_0047ca56:
    FXCH ST(2)
physicalRuntime_0047ca58:
    FST dword ptr [ESP + 0x398]
physicalRuntime_0047ca5f:
    FXCH ST(1)
physicalRuntime_0047ca61:
    FST dword ptr [ESP + 0x39c]
physicalRuntime_0047ca68:
    FXCH ST(2)
physicalRuntime_0047ca6a:
    FST dword ptr [ESP + 0x3a0]
physicalRuntime_0047ca71:
    FLD dword ptr [ESP + 0x254]
physicalRuntime_0047ca78:
    FMULP ST(2), ST(0)
physicalRuntime_0047ca7a:
    FLD dword ptr [ESP + 0x260]
physicalRuntime_0047ca81:
    FMULP ST(3), ST(0)
physicalRuntime_0047ca83:
    FXCH ST(2)
physicalRuntime_0047ca85:
    FADDP ST(1), ST(0)
physicalRuntime_0047ca87:
    FLD dword ptr [ESP + 0x26c]
physicalRuntime_0047ca8e:
    FMULP ST(2), ST(0)
physicalRuntime_0047ca90:
    FADDP ST(1), ST(0)
physicalRuntime_0047ca92:
    FST dword ptr [ESP + 0x98]
physicalRuntime_0047ca99:
    FSTP dword ptr [ESP + 0x248]
physicalRuntime_0047caa0:
    FLD dword ptr [ESP + 0x258]
physicalRuntime_0047caa7:
    FMUL dword ptr [ESP + 0x398]
physicalRuntime_0047caae:
    FLD dword ptr [ESP + 0x264]
physicalRuntime_0047cab5:
    FMUL dword ptr [ESP + 0x39c]
physicalRuntime_0047cabc:
    FADDP ST(1), ST(0)
physicalRuntime_0047cabe:
    FLD dword ptr [ESP + 0x270]
physicalRuntime_0047cac5:
    FMUL dword ptr [ESP + 0x3a0]
physicalRuntime_0047cacc:
    FADDP ST(1), ST(0)
physicalRuntime_0047cace:
    FST dword ptr [ESP + 0x94]
physicalRuntime_0047cad5:
    FSTP dword ptr [ESP + 0x24c]
physicalRuntime_0047cadc:
    FLD dword ptr [ESP + 0x25c]
physicalRuntime_0047cae3:
    FMUL dword ptr [ESP + 0x398]
physicalRuntime_0047caea:
    FLD dword ptr [ESP + 0x268]
physicalRuntime_0047caf1:
    FMUL dword ptr [ESP + 0x39c]
physicalRuntime_0047caf8:
    FADDP ST(1), ST(0)
physicalRuntime_0047cafa:
    FLD dword ptr [ESP + 0x274]
physicalRuntime_0047cb01:
    FMUL dword ptr [ESP + 0x3a0]
physicalRuntime_0047cb08:
    FADDP ST(1), ST(0)
physicalRuntime_0047cb0a:
    FST dword ptr [ESP + 0x90]
physicalRuntime_0047cb11:
    FSTP dword ptr [ESP + 0x250]
physicalRuntime_0047cb18:
    FLD dword ptr [ESP + 0x57c]
physicalRuntime_0047cb1f:
    JMP physicalRuntime_0047cb6f
physicalRuntime_0047cb21:
    FLD dword ptr [ESP + 0xc98]
physicalRuntime_0047cb28:
    FSUB dword ptr [ESP + 0xcbc]
physicalRuntime_0047cb2f:
    FLD dword ptr [ESP + 0xc9c]
physicalRuntime_0047cb36:
    FSUB dword ptr [ESP + 0xcc0]
physicalRuntime_0047cb3d:
    FLD dword ptr [ESP + 0xca0]
physicalRuntime_0047cb44:
    FSUB dword ptr [ESP + 0xcc4]
physicalRuntime_0047cb4b:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_0047cb52:
    FDIV ST(3), ST(0)
physicalRuntime_0047cb54:
    FDIV ST(2), ST(0)
physicalRuntime_0047cb56:
    FXCH ST(3)
physicalRuntime_0047cb58:
    FSTP dword ptr [ESP + 0x98]
physicalRuntime_0047cb5f:
    FDIVRP ST(2), ST(0)
physicalRuntime_0047cb61:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_0047cb68:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_0047cb6f:
    FLD dword ptr [ESP + 0x578]
physicalRuntime_0047cb76:
    FCHS
physicalRuntime_0047cb78:
    FXCH ST(1)
physicalRuntime_0047cb7a:
    FCHS
physicalRuntime_0047cb7c:
    FLD dword ptr [ESP + 0x580]
physicalRuntime_0047cb83:
    FCHS
physicalRuntime_0047cb85:
    MOV ECX,dword ptr [ESP + 0x1c]
physicalRuntime_0047cb89:
    FXCH ST(2)
physicalRuntime_0047cb8b:
    FSTP dword ptr [ESP + 0x2fc]
physicalRuntime_0047cb92:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0047cb94:
    LEA EDX,[ESP + 0x578]
physicalRuntime_0047cb9b:
    FSTP dword ptr [ESP + 0x300]
physicalRuntime_0047cba2:
    FSTP dword ptr [ESP + 0x304]
physicalRuntime_0047cba9:
    PUSH EDX
physicalRuntime_0047cbaa:
    LEA EDX,[ESP + 0x300]
physicalRuntime_0047cbb1:
    PUSH EDX
physicalRuntime_0047cbb2:
    MOV EDX,dword ptr [ESP + 0x50]
physicalRuntime_0047cbb6:
    PUSH EDX
physicalRuntime_0047cbb7:
    CALL dword ptr [EAX + 0x44]
physicalRuntime_0047cbba:
    FLD dword ptr [ESP + 0x578]
physicalRuntime_0047cbc1:
    FCHS
physicalRuntime_0047cbc3:
    MOV ECX,dword ptr [ESP + 0x48]
physicalRuntime_0047cbc7:
    FLD dword ptr [ESP + 0x57c]
physicalRuntime_0047cbce:
    FCHS
physicalRuntime_0047cbd0:
    LEA EDX,[ESP + 0x2f0]
physicalRuntime_0047cbd7:
    FLD dword ptr [ESP + 0x580]
physicalRuntime_0047cbde:
    FCHS
physicalRuntime_0047cbe0:
    FXCH ST(2)
physicalRuntime_0047cbe2:
    FSTP dword ptr [ESP + 0x2f0]
physicalRuntime_0047cbe9:
    FSTP dword ptr [ESP + 0x2f4]
physicalRuntime_0047cbf0:
    FSTP dword ptr [ESP + 0x2f8]
physicalRuntime_0047cbf7:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0047cbf9:
    PUSH EDX
physicalRuntime_0047cbfa:
    LEA EDX,[ESP + 0x57c]
physicalRuntime_0047cc01:
    PUSH EDX
physicalRuntime_0047cc02:
    MOV EDX,dword ptr [ESP + 0x24]
physicalRuntime_0047cc06:
    PUSH EDX
physicalRuntime_0047cc07:
    CALL dword ptr [EAX + 0x44]
physicalRuntime_0047cc0a:
    FLD dword ptr [ESP + 0x578]
physicalRuntime_0047cc11:
    FCHS
physicalRuntime_0047cc13:
    LEA EAX,[ESP + 0x1f4]
physicalRuntime_0047cc1a:
    FLD dword ptr [ESP + 0x57c]
physicalRuntime_0047cc21:
    FCHS
physicalRuntime_0047cc23:
    LEA ECX,[ESP + 0x2d8]
physicalRuntime_0047cc2a:
    FLD dword ptr [ESP + 0x580]
physicalRuntime_0047cc31:
    FCHS
physicalRuntime_0047cc33:
    LEA EDX,[ESP + 0xb48]
physicalRuntime_0047cc3a:
    FXCH ST(2)
physicalRuntime_0047cc3c:
    FSTP dword ptr [ESP + 0x2e4]
physicalRuntime_0047cc43:
    FSTP dword ptr [ESP + 0x2e8]
physicalRuntime_0047cc4a:
    FSTP dword ptr [ESP + 0x2ec]
physicalRuntime_0047cc51:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_0047cc58:
    FADD dword ptr [ESP + 0xc98]
physicalRuntime_0047cc5f:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_0047cc66:
    FADD dword ptr [ESP + 0xc9c]
physicalRuntime_0047cc6d:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_0047cc74:
    FADD dword ptr [ESP + 0xca0]
physicalRuntime_0047cc7b:
    FXCH ST(2)
physicalRuntime_0047cc7d:
    FMUL dword ptr [physicalRuntimeConstant008faad0]
physicalRuntime_0047cc83:
    FXCH ST(1)
physicalRuntime_0047cc85:
    FMUL dword ptr [physicalRuntimeConstant008faad0]
physicalRuntime_0047cc8b:
    FXCH ST(2)
physicalRuntime_0047cc8d:
    FMUL dword ptr [physicalRuntimeConstant008faad0]
physicalRuntime_0047cc93:
    FXCH ST(1)
physicalRuntime_0047cc95:
    FSTP dword ptr [ESP + 0x2d8]
physicalRuntime_0047cc9c:
    FXCH ST(1)
physicalRuntime_0047cc9e:
    FSTP dword ptr [ESP + 0x2dc]
physicalRuntime_0047cca5:
    FSTP dword ptr [ESP + 0x2e0]
physicalRuntime_0047ccac:
    PUSH EDX
physicalRuntime_0047ccad:
    PUSH ECX
physicalRuntime_0047ccae:
    PUSH EAX
physicalRuntime_0047ccaf:
    LEA EDX,[ESP + 0x1f4]
physicalRuntime_0047ccb6:
    PUSH EDX
physicalRuntime_0047ccb7:
    LEA EDX,[ESP + 0xb58]
physicalRuntime_0047ccbe:
    PUSH EDX
physicalRuntime_0047ccbf:
    LEA EDX,[ESP + 0x2f8]
physicalRuntime_0047ccc6:
    PUSH EDX
physicalRuntime_0047ccc7:
    PUSH dword ptr [ESP + 0x614]
physicalRuntime_0047ccce:
    MOV EDX,dword ptr [ESP + 0x64]
physicalRuntime_0047ccd2:
    PUSH EDX
physicalRuntime_0047ccd3:
    LEA EDX,[ESP + 0x598]
physicalRuntime_0047ccda:
    PUSH EDX
physicalRuntime_0047ccdb:
    MOV ECX,dword ptr [ESP + 0x40]
physicalRuntime_0047ccdf:
    MOV EDX,dword ptr [ESP + 0x624]
physicalRuntime_0047cce6:
    CALL physicalRuntimeDependency00482cd4
physicalRuntime_0047cceb:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_0047ccf2:
    FLD ST(0)
physicalRuntime_0047ccf4:
    XOR ECX,ECX
physicalRuntime_0047ccf6:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_0047ccfd:
    FMUL ST(1), ST(0)
physicalRuntime_0047ccff:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_0047cd03:
    FXCH ST(1)
physicalRuntime_0047cd05:
    FSTP dword ptr [ESP + 0xc4]
physicalRuntime_0047cd0c:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_0047cd13:
    FLD ST(0)
physicalRuntime_0047cd15:
    FMUL st(0), ST(2)
physicalRuntime_0047cd17:
    FLD ST(1)
physicalRuntime_0047cd19:
    FXCH ST(1)
physicalRuntime_0047cd1b:
    FSTP dword ptr [ESP + 0xc0]
physicalRuntime_0047cd22:
    FCHS
physicalRuntime_0047cd24:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_0047cd2b:
    FLD ST(0)
physicalRuntime_0047cd2d:
    FMULP ST(4), ST(0)
physicalRuntime_0047cd2f:
    FXCH ST(3)
physicalRuntime_0047cd31:
    FSTP dword ptr [ESP + 0xcc]
physicalRuntime_0047cd38:
    FLD ST(2)
physicalRuntime_0047cd3a:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_0047cd41:
    FXCH ST(4)
physicalRuntime_0047cd43:
    FCHS
physicalRuntime_0047cd45:
    FXCH ST(4)
physicalRuntime_0047cd47:
    FSUB dword ptr [ESP + 0x5cc]
physicalRuntime_0047cd4e:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_0047cd55:
    FSUB dword ptr [ESP + 0x5d0]
physicalRuntime_0047cd5c:
    FMUL ST(2), ST(0)
physicalRuntime_0047cd5e:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_0047cd65:
    FSUB dword ptr [ESP + 0x5d4]
physicalRuntime_0047cd6c:
    FXCH ST(4)
physicalRuntime_0047cd6e:
    FST dword ptr [ESP + 0x80]
physicalRuntime_0047cd75:
    FMUL st(0), ST(4)
physicalRuntime_0047cd77:
    FADDP ST(3), ST(0)
physicalRuntime_0047cd79:
    FXCH ST(3)
physicalRuntime_0047cd7b:
    FMUL st(0), ST(6)
physicalRuntime_0047cd7d:
    FXCH ST(5)
physicalRuntime_0047cd7f:
    FST dword ptr [ESP + 0x8c]
physicalRuntime_0047cd86:
    FMUL st(0), ST(1)
physicalRuntime_0047cd88:
    FADDP ST(5), ST(0)
physicalRuntime_0047cd8a:
    FXCH ST(5)
physicalRuntime_0047cd8c:
    FCHS
physicalRuntime_0047cd8e:
    FXCH ST(3)
physicalRuntime_0047cd90:
    FMULP ST(5), ST(0)
physicalRuntime_0047cd92:
    FXCH ST(2)
physicalRuntime_0047cd94:
    FST dword ptr [ESP + 0x88]
physicalRuntime_0047cd9b:
    FMULP ST(1), ST(0)
physicalRuntime_0047cd9d:
    FADDP ST(3), ST(0)
physicalRuntime_0047cd9f:
    FST dword ptr [ESP + 0x488]
physicalRuntime_0047cda6:
    FXCH ST(1)
physicalRuntime_0047cda8:
    FST dword ptr [ESP + 0x48c]
physicalRuntime_0047cdaf:
    FXCH ST(2)
physicalRuntime_0047cdb1:
    FST dword ptr [ESP + 0x490]
physicalRuntime_0047cdb8:
    FLD dword ptr [ESP + 0x494]
physicalRuntime_0047cdbf:
    FMULP ST(2), ST(0)
physicalRuntime_0047cdc1:
    FLD dword ptr [ESP + 0x4a0]
physicalRuntime_0047cdc8:
    FMULP ST(3), ST(0)
physicalRuntime_0047cdca:
    FXCH ST(2)
physicalRuntime_0047cdcc:
    FADDP ST(1), ST(0)
physicalRuntime_0047cdce:
    FLD dword ptr [ESP + 0x4ac]
physicalRuntime_0047cdd5:
    FMULP ST(2), ST(0)
physicalRuntime_0047cdd7:
    FADDP ST(1), ST(0)
physicalRuntime_0047cdd9:
    FSTP dword ptr [ESP + 0x5e4]
physicalRuntime_0047cde0:
    FLD dword ptr [ESP + 0x498]
physicalRuntime_0047cde7:
    FMUL dword ptr [ESP + 0x488]
physicalRuntime_0047cdee:
    FLD dword ptr [ESP + 0x4a4]
physicalRuntime_0047cdf5:
    FMUL dword ptr [ESP + 0x48c]
physicalRuntime_0047cdfc:
    FADDP ST(1), ST(0)
physicalRuntime_0047cdfe:
    FLD dword ptr [ESP + 0x4b0]
physicalRuntime_0047ce05:
    FMUL dword ptr [ESP + 0x490]
physicalRuntime_0047ce0c:
    FADDP ST(1), ST(0)
physicalRuntime_0047ce0e:
    FSTP dword ptr [ESP + 0x5e8]
physicalRuntime_0047ce15:
    FLD dword ptr [ESP + 0x49c]
physicalRuntime_0047ce1c:
    FMUL dword ptr [ESP + 0x488]
physicalRuntime_0047ce23:
    FLD dword ptr [ESP + 0x4a8]
physicalRuntime_0047ce2a:
    FMUL dword ptr [ESP + 0x48c]
physicalRuntime_0047ce31:
    FADDP ST(1), ST(0)
physicalRuntime_0047ce33:
    FLD dword ptr [ESP + 0x4b4]
physicalRuntime_0047ce3a:
    FMUL dword ptr [ESP + 0x490]
physicalRuntime_0047ce41:
    FADDP ST(1), ST(0)
physicalRuntime_0047ce43:
    FSTP dword ptr [ESP + 0x5ec]
physicalRuntime_0047ce4a:
    FLD dword ptr [ESP + 0x578]
physicalRuntime_0047ce51:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_0047ce58:
    FLD ST(0)
physicalRuntime_0047ce5a:
    FMUL st(0), ST(2)
physicalRuntime_0047ce5c:
    FSTP dword ptr [ESP + 0xd0]
physicalRuntime_0047ce63:
    FLD ST(0)
physicalRuntime_0047ce65:
    FLD dword ptr [ESP + 0x57c]
physicalRuntime_0047ce6c:
    FMUL ST(1), ST(0)
physicalRuntime_0047ce6e:
    FLD ST(0)
physicalRuntime_0047ce70:
    FXCH ST(2)
physicalRuntime_0047ce72:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_0047ce79:
    FXCH ST(1)
physicalRuntime_0047ce7b:
    FCHS
physicalRuntime_0047ce7d:
    FLD dword ptr [ESP + 0x580]
physicalRuntime_0047ce84:
    FMUL ST(3), ST(0)
physicalRuntime_0047ce86:
    FLD ST(0)
physicalRuntime_0047ce88:
    FXCH ST(4)
physicalRuntime_0047ce8a:
    FSTP dword ptr [ESP + 0xc8]
physicalRuntime_0047ce91:
    FCHS
physicalRuntime_0047ce93:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_0047ce9a:
    FSUB dword ptr [ESP + 0x5cc]
physicalRuntime_0047cea1:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_0047cea8:
    FXCH ST(1)
physicalRuntime_0047ceaa:
    FMUL ST(2), ST(0)
physicalRuntime_0047ceac:
    FMULP ST(4), ST(0)
physicalRuntime_0047ceae:
    FSUB dword ptr [ESP + 0x5d0]
physicalRuntime_0047ceb5:
    FMUL ST(4), ST(0)
physicalRuntime_0047ceb7:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_0047cebe:
    FSUB dword ptr [ESP + 0x5d4]
physicalRuntime_0047cec5:
    FMUL ST(3), ST(0)
physicalRuntime_0047cec7:
    FXCH ST(3)
physicalRuntime_0047cec9:
    FADDP ST(5), ST(0)
physicalRuntime_0047cecb:
    FXCH ST(2)
physicalRuntime_0047cecd:
    FMUL st(0), ST(5)
physicalRuntime_0047cecf:
    FADDP ST(1), ST(0)
physicalRuntime_0047ced1:
    FXCH ST(4)
physicalRuntime_0047ced3:
    FCHS
physicalRuntime_0047ced5:
    FMULP ST(1), ST(0)
physicalRuntime_0047ced7:
    FADDP ST(1), ST(0)
physicalRuntime_0047ced9:
    FXCH ST(1)
physicalRuntime_0047cedb:
    FST dword ptr [ESP + 0x47c]
physicalRuntime_0047cee2:
    FXCH ST(2)
physicalRuntime_0047cee4:
    FST dword ptr [ESP + 0x480]
physicalRuntime_0047ceeb:
    FXCH ST(1)
physicalRuntime_0047ceed:
    FST dword ptr [ESP + 0x484]
physicalRuntime_0047cef4:
    FLD dword ptr [ESP + 0x494]
physicalRuntime_0047cefb:
    FMULP ST(3), ST(0)
physicalRuntime_0047cefd:
    FLD dword ptr [ESP + 0x4a0]
physicalRuntime_0047cf04:
    FMULP ST(2), ST(0)
physicalRuntime_0047cf06:
    FXCH ST(1)
physicalRuntime_0047cf08:
    FADDP ST(2), ST(0)
physicalRuntime_0047cf0a:
    FLD dword ptr [ESP + 0x4ac]
physicalRuntime_0047cf11:
    FMULP ST(1), ST(0)
physicalRuntime_0047cf13:
    FADDP ST(1), ST(0)
physicalRuntime_0047cf15:
    FSTP dword ptr [ESP + 0x5d8]
physicalRuntime_0047cf1c:
    FLD dword ptr [ESP + 0x498]
physicalRuntime_0047cf23:
    FMUL dword ptr [ESP + 0x47c]
physicalRuntime_0047cf2a:
    FLD dword ptr [ESP + 0x4a4]
physicalRuntime_0047cf31:
    FMUL dword ptr [ESP + 0x480]
physicalRuntime_0047cf38:
    FADDP ST(1), ST(0)
physicalRuntime_0047cf3a:
    FLD dword ptr [ESP + 0x4b0]
physicalRuntime_0047cf41:
    FMUL dword ptr [ESP + 0x484]
physicalRuntime_0047cf48:
    FADDP ST(1), ST(0)
physicalRuntime_0047cf4a:
    FSTP dword ptr [ESP + 0x5dc]
physicalRuntime_0047cf51:
    FLD dword ptr [ESP + 0x49c]
physicalRuntime_0047cf58:
    FMUL dword ptr [ESP + 0x47c]
physicalRuntime_0047cf5f:
    FLD dword ptr [ESP + 0x4a8]
physicalRuntime_0047cf66:
    FMUL dword ptr [ESP + 0x480]
physicalRuntime_0047cf6d:
    FADDP ST(1), ST(0)
physicalRuntime_0047cf6f:
    FLD dword ptr [ESP + 0x4b4]
physicalRuntime_0047cf76:
    FMUL dword ptr [ESP + 0x484]
physicalRuntime_0047cf7d:
    FADDP ST(1), ST(0)
physicalRuntime_0047cf7f:
    FSTP dword ptr [ESP + 0x5e0]
physicalRuntime_0047cf86:
    MOV EDX,dword ptr [EDI + EDX*0x8 + 0x7c]
physicalRuntime_0047cf8a:
    TEST EDX,EDX
physicalRuntime_0047cf8c:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_0047cf93:
    JLE physicalRuntime_0047d16c
physicalRuntime_0047cf99:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047cf9f:
    MOV dword ptr [ESP + 0x78],EBX
physicalRuntime_0047cfa3:
    MOV dword ptr [ESP + 0x74],ESI
physicalRuntime_0047cfa7:
    MOV dword ptr [ESP + 0x38],EDI
physicalRuntime_0047cfab:
    FSTP ST(0)
physicalRuntime_0047cfad:
    FSTP dword ptr [ESP + 0x80]
physicalRuntime_0047cfb4:
    MOV EBX,dword ptr [ESP + 0x34]
physicalRuntime_0047cfb8:
    MOV ESI,dword ptr [ESP + 0x38]
physicalRuntime_0047cfbc:
    MOV EDI,dword ptr [ESI + EBX*0x8 + 0x80]
physicalRuntime_0047cfc3:
    MOV ESI,dword ptr [EDI + ECX*0x4]
physicalRuntime_0047cfc6:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_0047cfca:
    MOV EBX,dword ptr [EAX + 0x1c4]
physicalRuntime_0047cfd0:
    LEA EDI,[ESI + ESI*0x1]
physicalRuntime_0047cfd3:
    ADD EDI,EDI
physicalRuntime_0047cfd5:
    ADD EDI,EDI
physicalRuntime_0047cfd7:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047cfdd:
    FCOMP dword ptr [EBX + EDI*0x8 + 0x3c]
physicalRuntime_0047cfe1:
    FNSTSW AX
physicalRuntime_0047cfe3:
    SAHF
physicalRuntime_0047cfe4:
    JZ physicalRuntime_0047d150
physicalRuntime_0047cfea:
    LEA EDI,[ESI + ESI*0x1]
physicalRuntime_0047cfed:
    ADD EDI,EDI
physicalRuntime_0047cfef:
    ADD EDI,EDI
physicalRuntime_0047cff1:
    FLD dword ptr [EBX + EDI*0x8 + 0x20]
physicalRuntime_0047cff5:
    ADD ESI,ESI
physicalRuntime_0047cff7:
    ADD ESI,ESI
physicalRuntime_0047cff9:
    FSUB dword ptr [ESP + 0x5cc]
physicalRuntime_0047d000:
    ADD ESI,ESI
physicalRuntime_0047d002:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_0047d006:
    FLD dword ptr [EBX + EDI*0x8 + 0x24]
physicalRuntime_0047d00a:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_0047d00e:
    FSUB dword ptr [ESP + 0x5d0]
physicalRuntime_0047d015:
    FLD dword ptr [EBX + EDI*0x8 + 0x28]
physicalRuntime_0047d019:
    FSUB dword ptr [ESP + 0x5d4]
physicalRuntime_0047d020:
    FLD dword ptr [ESP + 0x5e8]
physicalRuntime_0047d027:
    FLD dword ptr [ESP + 0x5ec]
physicalRuntime_0047d02e:
    FLD ST(0)
physicalRuntime_0047d030:
    FCHS
physicalRuntime_0047d032:
    FMUL st(0), ST(4)
physicalRuntime_0047d034:
    FLD ST(2)
physicalRuntime_0047d036:
    FMUL st(0), ST(4)
physicalRuntime_0047d038:
    FADDP ST(1), ST(0)
physicalRuntime_0047d03a:
    FXCH ST(1)
physicalRuntime_0047d03c:
    FMUL st(0), ST(5)
physicalRuntime_0047d03e:
    FXCH ST(2)
physicalRuntime_0047d040:
    FCHS
physicalRuntime_0047d042:
    FLD dword ptr [ESP + 0x5e4]
physicalRuntime_0047d049:
    FLD ST(0)
physicalRuntime_0047d04b:
    FCHS
physicalRuntime_0047d04d:
    FMUL st(0), ST(5)
physicalRuntime_0047d04f:
    FADDP ST(4), ST(0)
physicalRuntime_0047d051:
    FXCH ST(1)
physicalRuntime_0047d053:
    FMUL st(0), ST(6)
physicalRuntime_0047d055:
    FXCH ST(1)
physicalRuntime_0047d057:
    FMUL st(0), ST(5)
physicalRuntime_0047d059:
    FADDP ST(1), ST(0)
physicalRuntime_0047d05b:
    FXCH ST(1)
physicalRuntime_0047d05d:
    FADD dword ptr [ESP + 0xc4]
physicalRuntime_0047d064:
    FXCH ST(2)
physicalRuntime_0047d066:
    FADD dword ptr [ESP + 0xc0]
physicalRuntime_0047d06d:
    FXCH ST(1)
physicalRuntime_0047d06f:
    FADD dword ptr [ESP + 0xcc]
physicalRuntime_0047d076:
    FLD dword ptr [EBX + ESI*0x8 + 0x20]
physicalRuntime_0047d07a:
    FADD st(0), ST(3)
physicalRuntime_0047d07c:
    FSTP dword ptr [EBX + ESI*0x8 + 0x20]
physicalRuntime_0047d080:
    FLD dword ptr [EBX + ESI*0x8 + 0x24]
physicalRuntime_0047d084:
    FADD st(0), ST(2)
physicalRuntime_0047d086:
    FSTP dword ptr [EBX + ESI*0x8 + 0x24]
physicalRuntime_0047d08a:
    FLD dword ptr [EBX + ESI*0x8 + 0x28]
physicalRuntime_0047d08e:
    FADD st(0), ST(1)
physicalRuntime_0047d090:
    FSTP dword ptr [EBX + ESI*0x8 + 0x28]
physicalRuntime_0047d094:
    MOV EBX,dword ptr [EAX + EDX*0x8 + 0x80]
physicalRuntime_0047d09b:
    MOV EDI,dword ptr [EBX + ECX*0x4]
physicalRuntime_0047d09e:
    ADD EDI,EDI
physicalRuntime_0047d0a0:
    ADD EDI,EDI
physicalRuntime_0047d0a2:
    ADD EDI,EDI
physicalRuntime_0047d0a4:
    MOV ESI,dword ptr [ESP + 0x1c]
physicalRuntime_0047d0a8:
    MOV EBX,dword ptr [ESI + 0x1c4]
physicalRuntime_0047d0ae:
    FXCH ST(2)
physicalRuntime_0047d0b0:
    FSUB dword ptr [ESP + 0xd0]
physicalRuntime_0047d0b7:
    FXCH ST(1)
physicalRuntime_0047d0b9:
    FSUB dword ptr [ESP + 0xd4]
physicalRuntime_0047d0c0:
    FSTP dword ptr [ESP + 0x150]
physicalRuntime_0047d0c7:
    FXCH ST(1)
physicalRuntime_0047d0c9:
    FSUB dword ptr [ESP + 0xc8]
physicalRuntime_0047d0d0:
    FSTP dword ptr [ESP + 0x14c]
physicalRuntime_0047d0d7:
    FLD dword ptr [ESP + 0x5e0]
physicalRuntime_0047d0de:
    FLD ST(0)
physicalRuntime_0047d0e0:
    FCHS
physicalRuntime_0047d0e2:
    FMUL st(0), ST(4)
physicalRuntime_0047d0e4:
    FXCH ST(1)
physicalRuntime_0047d0e6:
    FMUL st(0), ST(5)
physicalRuntime_0047d0e8:
    FLD dword ptr [ESP + 0x5dc]
physicalRuntime_0047d0ef:
    FLD ST(0)
physicalRuntime_0047d0f1:
    FMUL st(0), ST(5)
physicalRuntime_0047d0f3:
    FADDP ST(3), ST(0)
physicalRuntime_0047d0f5:
    FCHS
physicalRuntime_0047d0f7:
    FMULP ST(6), ST(0)
physicalRuntime_0047d0f9:
    FXCH ST(1)
physicalRuntime_0047d0fb:
    FSTP dword ptr [ESP + 0x148]
physicalRuntime_0047d102:
    FLD dword ptr [ESP + 0x5d8]
physicalRuntime_0047d109:
    FLD ST(0)
physicalRuntime_0047d10b:
    FCHS
physicalRuntime_0047d10d:
    FMULP ST(4), ST(0)
physicalRuntime_0047d10f:
    FXCH ST(3)
physicalRuntime_0047d111:
    FADDP ST(1), ST(0)
physicalRuntime_0047d113:
    FXCH ST(3)
physicalRuntime_0047d115:
    FMULP ST(2), ST(0)
physicalRuntime_0047d117:
    FXCH ST(1)
physicalRuntime_0047d119:
    FADDP ST(3), ST(0)
physicalRuntime_0047d11b:
    FSUB dword ptr [ESP + 0x148]
physicalRuntime_0047d122:
    FLD dword ptr [ESP + 0x150]
physicalRuntime_0047d129:
    FSUBRP ST(2), ST(0)
physicalRuntime_0047d12b:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_0047d132:
    FSUBRP ST(3), ST(0)
physicalRuntime_0047d134:
    FADD dword ptr [EBX + EDI*0x8 + 0x2c]
physicalRuntime_0047d138:
    FSTP dword ptr [EBX + EDI*0x8 + 0x2c]
physicalRuntime_0047d13c:
    FADD dword ptr [EBX + EDI*0x8 + 0x30]
physicalRuntime_0047d140:
    FSTP dword ptr [EBX + EDI*0x8 + 0x30]
physicalRuntime_0047d144:
    FADD dword ptr [EBX + EDI*0x8 + 0x34]
physicalRuntime_0047d148:
    FSTP dword ptr [EBX + EDI*0x8 + 0x34]
physicalRuntime_0047d14c:
    MOV EDX,dword ptr [EAX + EDX*0x8 + 0x7c]
physicalRuntime_0047d150:
    INC ECX
physicalRuntime_0047d151:
    CMP ECX,EDX
physicalRuntime_0047d153:
    JL physicalRuntime_0047cfb4
physicalRuntime_0047d159:
    MOV EBX,dword ptr [ESP + 0x78]
physicalRuntime_0047d15d:
    MOV ESI,dword ptr [ESP + 0x74]
physicalRuntime_0047d161:
    MOV EDI,dword ptr [ESP + 0x38]
physicalRuntime_0047d165:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_0047d16c:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_0047d170:
    TEST dword ptr [EDX + 0x250],0x8000
physicalRuntime_0047d17a:
    JZ physicalRuntime_0047d183
physicalRuntime_0047d17c:
    FSTP ST(0)
physicalRuntime_0047d17e:
    JMP physicalRuntime_0047d623
physicalRuntime_0047d183:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_0047d18a:
    FCHS
physicalRuntime_0047d18c:
    FST dword ptr [ESP + 0x84]
physicalRuntime_0047d193:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_0047d19a:
    FLD ST(0)
physicalRuntime_0047d19c:
    FMUL st(0), ST(2)
physicalRuntime_0047d19e:
    FSTP dword ptr [ESP + 0xc0]
physicalRuntime_0047d1a5:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_0047d1ac:
    FLD ST(0)
physicalRuntime_0047d1ae:
    FMUL st(0), ST(3)
physicalRuntime_0047d1b0:
    FSTP dword ptr [ESP + 0xc4]
physicalRuntime_0047d1b7:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_0047d1be:
    FLD ST(0)
physicalRuntime_0047d1c0:
    FMULP ST(4), ST(0)
physicalRuntime_0047d1c2:
    FXCH ST(3)
physicalRuntime_0047d1c4:
    FSTP dword ptr [ESP + 0xc8]
physicalRuntime_0047d1cb:
    FLD dword ptr [ESP + 0xc98]
physicalRuntime_0047d1d2:
    FSUB dword ptr [ESP + 0x4b8]
physicalRuntime_0047d1d9:
    FMUL ST(3), ST(0)
physicalRuntime_0047d1db:
    FMULP ST(4), ST(0)
physicalRuntime_0047d1dd:
    FLD dword ptr [ESP + 0xc9c]
physicalRuntime_0047d1e4:
    FSUB dword ptr [ESP + 0x4bc]
physicalRuntime_0047d1eb:
    FLD dword ptr [ESP + 0xca0]
physicalRuntime_0047d1f2:
    FXCH ST(1)
physicalRuntime_0047d1f4:
    FMUL ST(3), ST(0)
physicalRuntime_0047d1f6:
    FXCH ST(3)
physicalRuntime_0047d1f8:
    FADDP ST(5), ST(0)
physicalRuntime_0047d1fa:
    FSUB dword ptr [ESP + 0x4c0]
physicalRuntime_0047d201:
    FMUL ST(1), ST(0)
physicalRuntime_0047d203:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_0047d20a:
    FMULP ST(3), ST(0)
physicalRuntime_0047d20c:
    FXCH ST(1)
physicalRuntime_0047d20e:
    FADDP ST(2), ST(0)
physicalRuntime_0047d210:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_0047d217:
    FMULP ST(1), ST(0)
physicalRuntime_0047d219:
    FADDP ST(2), ST(0)
physicalRuntime_0047d21b:
    FST dword ptr [ESP + 0x29c]
physicalRuntime_0047d222:
    FXCH ST(1)
physicalRuntime_0047d224:
    FST dword ptr [ESP + 0x2a0]
physicalRuntime_0047d22b:
    FXCH ST(2)
physicalRuntime_0047d22d:
    FST dword ptr [ESP + 0x2a4]
physicalRuntime_0047d234:
    FXCH ST(1)
physicalRuntime_0047d236:
    FMUL dword ptr [ESP + 0xbc]
physicalRuntime_0047d23d:
    FXCH ST(2)
physicalRuntime_0047d23f:
    FMUL dword ptr [ESP + 0xb0]
physicalRuntime_0047d246:
    FADDP ST(2), ST(0)
physicalRuntime_0047d248:
    FMUL dword ptr [ESP + 0xa4]
physicalRuntime_0047d24f:
    FADDP ST(1), ST(0)
physicalRuntime_0047d251:
    FSTP dword ptr [ESP + 0x1dc]
physicalRuntime_0047d258:
    FLD dword ptr [ESP + 0x29c]
physicalRuntime_0047d25f:
    FMUL dword ptr [ESP + 0xb8]
physicalRuntime_0047d266:
    FLD dword ptr [ESP + 0x2a0]
physicalRuntime_0047d26d:
    FMUL dword ptr [ESP + 0xac]
physicalRuntime_0047d274:
    FADDP ST(1), ST(0)
physicalRuntime_0047d276:
    FLD dword ptr [ESP + 0x2a4]
physicalRuntime_0047d27d:
    FMUL dword ptr [ESP + 0xa0]
physicalRuntime_0047d284:
    FADDP ST(1), ST(0)
physicalRuntime_0047d286:
    FSTP dword ptr [ESP + 0x1e0]
physicalRuntime_0047d28d:
    FLD dword ptr [ESP + 0x29c]
physicalRuntime_0047d294:
    FMUL dword ptr [ESP + 0xb4]
physicalRuntime_0047d29b:
    FLD dword ptr [ESP + 0x2a0]
physicalRuntime_0047d2a2:
    FMUL dword ptr [ESP + 0xa8]
physicalRuntime_0047d2a9:
    FADDP ST(1), ST(0)
physicalRuntime_0047d2ab:
    FLD dword ptr [ESP + 0x2a4]
physicalRuntime_0047d2b2:
    FMUL dword ptr [ESP + 0x9c]
physicalRuntime_0047d2b9:
    FADDP ST(1), ST(0)
physicalRuntime_0047d2bb:
    FSTP dword ptr [ESP + 0x1e4]
physicalRuntime_0047d2c2:
    MOV EDX,dword ptr [ESP + 0x1dc]
physicalRuntime_0047d2c9:
    MOV ECX,dword ptr [ESP + 0x1e0]
physicalRuntime_0047d2d0:
    MOV dword ptr [ESP + 0x5e4],EDX
physicalRuntime_0047d2d7:
    MOV EDX,dword ptr [ESP + 0x1e4]
physicalRuntime_0047d2de:
    MOV dword ptr [ESP + 0x5e8],ECX
physicalRuntime_0047d2e5:
    XOR ECX,ECX
physicalRuntime_0047d2e7:
    MOV dword ptr [ESP + 0x5ec],EDX
physicalRuntime_0047d2ee:
    FLD dword ptr [ESP + 0x578]
physicalRuntime_0047d2f5:
    FLD ST(0)
physicalRuntime_0047d2f7:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_0047d2fe:
    FMUL ST(1), ST(0)
physicalRuntime_0047d300:
    FXCH ST(1)
physicalRuntime_0047d302:
    FSTP dword ptr [ESP + 0x98]
physicalRuntime_0047d309:
    FLD dword ptr [ESP + 0x57c]
physicalRuntime_0047d310:
    FLD ST(0)
physicalRuntime_0047d312:
    FMUL st(0), ST(2)
physicalRuntime_0047d314:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_0047d31b:
    FLD ST(0)
physicalRuntime_0047d31d:
    FXCH ST(1)
physicalRuntime_0047d31f:
    FCHS
physicalRuntime_0047d321:
    FLD dword ptr [ESP + 0x580]
physicalRuntime_0047d328:
    FMUL ST(3), ST(0)
physicalRuntime_0047d32a:
    FLD ST(0)
physicalRuntime_0047d32c:
    FXCH ST(4)
physicalRuntime_0047d32e:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_0047d335:
    FXCH ST(3)
physicalRuntime_0047d337:
    FCHS
physicalRuntime_0047d339:
    FLD dword ptr [ESP + 0xc98]
physicalRuntime_0047d340:
    FSUB dword ptr [ESP + 0x4b8]
physicalRuntime_0047d347:
    FLD dword ptr [ESP + 0xc9c]
physicalRuntime_0047d34e:
    FXCH ST(1)
physicalRuntime_0047d350:
    FMUL ST(5), ST(0)
physicalRuntime_0047d352:
    FMULP ST(3), ST(0)
physicalRuntime_0047d354:
    FSUB dword ptr [ESP + 0x4bc]
physicalRuntime_0047d35b:
    FMUL ST(1), ST(0)
physicalRuntime_0047d35d:
    FLD dword ptr [ESP + 0xca0]
physicalRuntime_0047d364:
    FSUB dword ptr [ESP + 0x4c0]
physicalRuntime_0047d36b:
    FMUL ST(4), ST(0)
physicalRuntime_0047d36d:
    FXCH ST(4)
physicalRuntime_0047d36f:
    FADDP ST(2), ST(0)
physicalRuntime_0047d371:
    FLD ST(5)
physicalRuntime_0047d373:
    FCHS
physicalRuntime_0047d375:
    FMULP ST(4), ST(0)
physicalRuntime_0047d377:
    FXCH ST(3)
physicalRuntime_0047d379:
    FADDP ST(4), ST(0)
physicalRuntime_0047d37b:
    FXCH ST(2)
physicalRuntime_0047d37d:
    FMULP ST(4), ST(0)
physicalRuntime_0047d37f:
    FADDP ST(3), ST(0)
physicalRuntime_0047d381:
    FST dword ptr [ESP + 0x290]
physicalRuntime_0047d388:
    FXCH ST(1)
physicalRuntime_0047d38a:
    FST dword ptr [ESP + 0x294]
physicalRuntime_0047d391:
    FXCH ST(2)
physicalRuntime_0047d393:
    FST dword ptr [ESP + 0x298]
physicalRuntime_0047d39a:
    FXCH ST(1)
physicalRuntime_0047d39c:
    FMUL dword ptr [ESP + 0xbc]
physicalRuntime_0047d3a3:
    FXCH ST(2)
physicalRuntime_0047d3a5:
    FMUL dword ptr [ESP + 0xb0]
physicalRuntime_0047d3ac:
    FADDP ST(2), ST(0)
physicalRuntime_0047d3ae:
    FMUL dword ptr [ESP + 0xa4]
physicalRuntime_0047d3b5:
    FADDP ST(1), ST(0)
physicalRuntime_0047d3b7:
    FSTP dword ptr [ESP + 0x1d0]
physicalRuntime_0047d3be:
    FLD dword ptr [ESP + 0x290]
physicalRuntime_0047d3c5:
    FMUL dword ptr [ESP + 0xb8]
physicalRuntime_0047d3cc:
    FLD dword ptr [ESP + 0x294]
physicalRuntime_0047d3d3:
    FMUL dword ptr [ESP + 0xac]
physicalRuntime_0047d3da:
    FADDP ST(1), ST(0)
physicalRuntime_0047d3dc:
    FLD dword ptr [ESP + 0x298]
physicalRuntime_0047d3e3:
    FMUL dword ptr [ESP + 0xa0]
physicalRuntime_0047d3ea:
    FADDP ST(1), ST(0)
physicalRuntime_0047d3ec:
    FSTP dword ptr [ESP + 0x1d4]
physicalRuntime_0047d3f3:
    FLD dword ptr [ESP + 0x290]
physicalRuntime_0047d3fa:
    FMUL dword ptr [ESP + 0xb4]
physicalRuntime_0047d401:
    FLD dword ptr [ESP + 0x294]
physicalRuntime_0047d408:
    FMUL dword ptr [ESP + 0xa8]
physicalRuntime_0047d40f:
    FADDP ST(1), ST(0)
physicalRuntime_0047d411:
    FLD dword ptr [ESP + 0x298]
physicalRuntime_0047d418:
    FMUL dword ptr [ESP + 0x9c]
physicalRuntime_0047d41f:
    FADDP ST(1), ST(0)
physicalRuntime_0047d421:
    FSTP dword ptr [ESP + 0x1d8]
physicalRuntime_0047d428:
    MOV EDX,dword ptr [ESP + 0x1d0]
physicalRuntime_0047d42f:
    MOV dword ptr [ESP + 0x5d8],EDX
physicalRuntime_0047d436:
    MOV EDX,dword ptr [ESP + 0x1d4]
physicalRuntime_0047d43d:
    MOV dword ptr [ESP + 0x5dc],EDX
physicalRuntime_0047d444:
    MOV EDX,dword ptr [ESP + 0x1d8]
physicalRuntime_0047d44b:
    MOV dword ptr [ESP + 0x5e0],EDX
physicalRuntime_0047d452:
    MOV EDX,dword ptr [ESI + EBX*0x1 + 0x7c]
physicalRuntime_0047d456:
    TEST EDX,EDX
physicalRuntime_0047d458:
    JLE physicalRuntime_0047d623
physicalRuntime_0047d45e:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047d464:
    MOV dword ptr [ESP + 0x78],EBX
physicalRuntime_0047d468:
    MOV dword ptr [ESP + 0x74],ESI
physicalRuntime_0047d46c:
    MOV dword ptr [ESP + 0x38],EDI
physicalRuntime_0047d470:
    FSTP ST(0)
physicalRuntime_0047d472:
    MOV ESI,dword ptr [ESP + 0x74]
physicalRuntime_0047d476:
    MOV EBX,dword ptr [ESP + 0x78]
physicalRuntime_0047d47a:
    MOV EDI,dword ptr [ESI + EBX*0x1 + 0x80]
physicalRuntime_0047d481:
    MOV ESI,dword ptr [EDI + ECX*0x4]
physicalRuntime_0047d484:
    MOV EAX,dword ptr [ESP + 0x48]
physicalRuntime_0047d488:
    MOV EBX,dword ptr [EAX + 0x1c4]
physicalRuntime_0047d48e:
    LEA EDI,[ESI + ESI*0x1]
physicalRuntime_0047d491:
    ADD EDI,EDI
physicalRuntime_0047d493:
    ADD EDI,EDI
physicalRuntime_0047d495:
    FLD dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047d49b:
    FCOMP dword ptr [EBX + EDI*0x8 + 0x3c]
physicalRuntime_0047d49f:
    FNSTSW AX
physicalRuntime_0047d4a1:
    SAHF
physicalRuntime_0047d4a2:
    JZ physicalRuntime_0047d60e
physicalRuntime_0047d4a8:
    LEA EDI,[ESI + ESI*0x1]
physicalRuntime_0047d4ab:
    ADD EDI,EDI
physicalRuntime_0047d4ad:
    ADD EDI,EDI
physicalRuntime_0047d4af:
    FLD dword ptr [EBX + EDI*0x8 + 0x20]
physicalRuntime_0047d4b3:
    ADD ESI,ESI
physicalRuntime_0047d4b5:
    ADD ESI,ESI
physicalRuntime_0047d4b7:
    FSUB dword ptr [ESP + 0x4b8]
physicalRuntime_0047d4be:
    ADD ESI,ESI
physicalRuntime_0047d4c0:
    MOV EAX,dword ptr [ESP + 0x74]
physicalRuntime_0047d4c4:
    FLD dword ptr [EBX + EDI*0x8 + 0x24]
physicalRuntime_0047d4c8:
    MOV EDX,dword ptr [ESP + 0x78]
physicalRuntime_0047d4cc:
    FSUB dword ptr [ESP + 0x4bc]
physicalRuntime_0047d4d3:
    FLD dword ptr [EBX + EDI*0x8 + 0x28]
physicalRuntime_0047d4d7:
    FSUB dword ptr [ESP + 0x4c0]
physicalRuntime_0047d4de:
    FLD dword ptr [ESP + 0x5e8]
physicalRuntime_0047d4e5:
    FLD dword ptr [ESP + 0x5ec]
physicalRuntime_0047d4ec:
    FLD ST(0)
physicalRuntime_0047d4ee:
    FCHS
physicalRuntime_0047d4f0:
    FMUL st(0), ST(4)
physicalRuntime_0047d4f2:
    FLD ST(2)
physicalRuntime_0047d4f4:
    FMUL st(0), ST(4)
physicalRuntime_0047d4f6:
    FADDP ST(1), ST(0)
physicalRuntime_0047d4f8:
    FXCH ST(1)
physicalRuntime_0047d4fa:
    FMUL st(0), ST(5)
physicalRuntime_0047d4fc:
    FXCH ST(2)
physicalRuntime_0047d4fe:
    FCHS
physicalRuntime_0047d500:
    FLD dword ptr [ESP + 0x5e4]
physicalRuntime_0047d507:
    FLD ST(0)
physicalRuntime_0047d509:
    FCHS
physicalRuntime_0047d50b:
    FMUL st(0), ST(5)
physicalRuntime_0047d50d:
    FADDP ST(4), ST(0)
physicalRuntime_0047d50f:
    FXCH ST(1)
physicalRuntime_0047d511:
    FMUL st(0), ST(6)
physicalRuntime_0047d513:
    FXCH ST(1)
physicalRuntime_0047d515:
    FMUL st(0), ST(5)
physicalRuntime_0047d517:
    FADDP ST(1), ST(0)
physicalRuntime_0047d519:
    FXCH ST(1)
physicalRuntime_0047d51b:
    FADD dword ptr [ESP + 0xc0]
physicalRuntime_0047d522:
    FXCH ST(2)
physicalRuntime_0047d524:
    FADD dword ptr [ESP + 0xc4]
physicalRuntime_0047d52b:
    FXCH ST(1)
physicalRuntime_0047d52d:
    FADD dword ptr [ESP + 0xc8]
physicalRuntime_0047d534:
    FLD dword ptr [EBX + ESI*0x8 + 0x20]
physicalRuntime_0047d538:
    FADD st(0), ST(3)
physicalRuntime_0047d53a:
    FSTP dword ptr [EBX + ESI*0x8 + 0x20]
physicalRuntime_0047d53e:
    FLD dword ptr [EBX + ESI*0x8 + 0x24]
physicalRuntime_0047d542:
    FADD st(0), ST(2)
physicalRuntime_0047d544:
    FSTP dword ptr [EBX + ESI*0x8 + 0x24]
physicalRuntime_0047d548:
    FLD dword ptr [EBX + ESI*0x8 + 0x28]
physicalRuntime_0047d54c:
    FADD st(0), ST(1)
physicalRuntime_0047d54e:
    FSTP dword ptr [EBX + ESI*0x8 + 0x28]
physicalRuntime_0047d552:
    MOV EBX,dword ptr [EAX + EDX*0x1 + 0x80]
physicalRuntime_0047d559:
    MOV EDI,dword ptr [EBX + ECX*0x4]
physicalRuntime_0047d55c:
    ADD EDI,EDI
physicalRuntime_0047d55e:
    ADD EDI,EDI
physicalRuntime_0047d560:
    ADD EDI,EDI
physicalRuntime_0047d562:
    MOV ESI,dword ptr [ESP + 0x48]
physicalRuntime_0047d566:
    MOV EBX,dword ptr [ESI + 0x1c4]
physicalRuntime_0047d56c:
    FXCH ST(2)
physicalRuntime_0047d56e:
    FSUB dword ptr [ESP + 0x98]
physicalRuntime_0047d575:
    FXCH ST(1)
physicalRuntime_0047d577:
    FSUB dword ptr [ESP + 0x94]
physicalRuntime_0047d57e:
    FSTP dword ptr [ESP + 0x150]
physicalRuntime_0047d585:
    FXCH ST(1)
physicalRuntime_0047d587:
    FSUB dword ptr [ESP + 0x84]
physicalRuntime_0047d58e:
    FSTP dword ptr [ESP + 0x14c]
physicalRuntime_0047d595:
    FLD dword ptr [ESP + 0x5e0]
physicalRuntime_0047d59c:
    FLD ST(0)
physicalRuntime_0047d59e:
    FCHS
physicalRuntime_0047d5a0:
    FMUL st(0), ST(4)
physicalRuntime_0047d5a2:
    FXCH ST(1)
physicalRuntime_0047d5a4:
    FMUL st(0), ST(5)
physicalRuntime_0047d5a6:
    FLD dword ptr [ESP + 0x5dc]
physicalRuntime_0047d5ad:
    FLD ST(0)
physicalRuntime_0047d5af:
    FMUL st(0), ST(5)
physicalRuntime_0047d5b1:
    FADDP ST(3), ST(0)
physicalRuntime_0047d5b3:
    FCHS
physicalRuntime_0047d5b5:
    FMULP ST(6), ST(0)
physicalRuntime_0047d5b7:
    FXCH ST(1)
physicalRuntime_0047d5b9:
    FSTP dword ptr [ESP + 0x148]
physicalRuntime_0047d5c0:
    FLD dword ptr [ESP + 0x5d8]
physicalRuntime_0047d5c7:
    FLD ST(0)
physicalRuntime_0047d5c9:
    FCHS
physicalRuntime_0047d5cb:
    FMULP ST(4), ST(0)
physicalRuntime_0047d5cd:
    FXCH ST(3)
physicalRuntime_0047d5cf:
    FADDP ST(1), ST(0)
physicalRuntime_0047d5d1:
    FXCH ST(3)
physicalRuntime_0047d5d3:
    FMULP ST(2), ST(0)
physicalRuntime_0047d5d5:
    FXCH ST(1)
physicalRuntime_0047d5d7:
    FADDP ST(3), ST(0)
physicalRuntime_0047d5d9:
    FSUB dword ptr [ESP + 0x148]
physicalRuntime_0047d5e0:
    FLD dword ptr [ESP + 0x150]
physicalRuntime_0047d5e7:
    FSUBRP ST(2), ST(0)
physicalRuntime_0047d5e9:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_0047d5f0:
    FSUBRP ST(3), ST(0)
physicalRuntime_0047d5f2:
    FADD dword ptr [EBX + EDI*0x8 + 0x2c]
physicalRuntime_0047d5f6:
    FSTP dword ptr [EBX + EDI*0x8 + 0x2c]
physicalRuntime_0047d5fa:
    FADD dword ptr [EBX + EDI*0x8 + 0x30]
physicalRuntime_0047d5fe:
    FSTP dword ptr [EBX + EDI*0x8 + 0x30]
physicalRuntime_0047d602:
    FADD dword ptr [EBX + EDI*0x8 + 0x34]
physicalRuntime_0047d606:
    FSTP dword ptr [EBX + EDI*0x8 + 0x34]
physicalRuntime_0047d60a:
    MOV EDX,dword ptr [EAX + EDX*0x1 + 0x7c]
physicalRuntime_0047d60e:
    INC ECX
physicalRuntime_0047d60f:
    CMP ECX,EDX
physicalRuntime_0047d611:
    JL physicalRuntime_0047d472
physicalRuntime_0047d617:
    MOV EBX,dword ptr [ESP + 0x78]
physicalRuntime_0047d61b:
    MOV ESI,dword ptr [ESP + 0x74]
physicalRuntime_0047d61f:
    MOV EDI,dword ptr [ESP + 0x38]
physicalRuntime_0047d623:
    MOV ECX,dword ptr [ESP + 0x1c]
physicalRuntime_0047d627:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0047d629:
    CALL dword ptr [EDX + 0x3c]
physicalRuntime_0047d62c:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_0047d630:
    TEST dword ptr [EDX + 0x250],0x8000
physicalRuntime_0047d63a:
    JNZ physicalRuntime_0047d643
physicalRuntime_0047d63c:
    MOV ECX,EDX
physicalRuntime_0047d63e:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0047d640:
    CALL dword ptr [EDX + 0x3c]
physicalRuntime_0047d643:
    LEA ECX,[ESP + 0x500]
physicalRuntime_0047d64a:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_0047d64e:
    PUSH dword ptr [EDX + 0x1c4]
physicalRuntime_0047d654:
    PUSH ECX
physicalRuntime_0047d655:
    MOV ECX,dword ptr [ESP + 0x44]
physicalRuntime_0047d659:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_0047d65e:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_0047d662:
    FLD dword ptr [EDI + EDX*0x8 + 0xa8]
physicalRuntime_0047d669:
    FLD dword ptr [EDI + EDX*0x8 + 0xac]
physicalRuntime_0047d670:
    FLD dword ptr [ESP + 0x500]
physicalRuntime_0047d677:
    FLD dword ptr [ESP + 0x50c]
physicalRuntime_0047d67e:
    FLD ST(1)
physicalRuntime_0047d680:
    FMUL st(0), ST(4)
physicalRuntime_0047d682:
    FLD dword ptr [ESP + 0x518]
physicalRuntime_0047d689:
    FLD ST(2)
physicalRuntime_0047d68b:
    FMUL st(0), ST(5)
physicalRuntime_0047d68d:
    FADDP ST(2), ST(0)
physicalRuntime_0047d68f:
    FLD ST(0)
physicalRuntime_0047d691:
    FLD ST(1)
physicalRuntime_0047d693:
    FXCH ST(1)
physicalRuntime_0047d695:
    FMUL dword ptr [EDI + EDX*0x8 + 0xb0]
physicalRuntime_0047d69c:
    FADDP ST(3), ST(0)
physicalRuntime_0047d69e:
    FLD ST(3)
physicalRuntime_0047d6a0:
    FXCH ST(3)
physicalRuntime_0047d6a2:
    FSTP dword ptr [ESP + 0x200]
physicalRuntime_0047d6a9:
    FLD ST(4)
physicalRuntime_0047d6ab:
    FMUL dword ptr [EDI + EDX*0x8 + 0xb4]
physicalRuntime_0047d6b2:
    FXCH ST(3)
physicalRuntime_0047d6b4:
    FMUL dword ptr [EDI + EDX*0x8 + 0xb8]
physicalRuntime_0047d6bb:
    FADDP ST(3), ST(0)
physicalRuntime_0047d6bd:
    FLD ST(1)
physicalRuntime_0047d6bf:
    FMUL dword ptr [EDI + EDX*0x8 + 0xbc]
physicalRuntime_0047d6c6:
    FADDP ST(3), ST(0)
physicalRuntime_0047d6c8:
    FLD ST(4)
physicalRuntime_0047d6ca:
    FXCH ST(3)
physicalRuntime_0047d6cc:
    FSTP dword ptr [ESP + 0x20c]
physicalRuntime_0047d6d3:
    FLD ST(3)
physicalRuntime_0047d6d5:
    FXCH ST(3)
physicalRuntime_0047d6d7:
    FMUL dword ptr [EDI + EDX*0x8 + 0xc0]
physicalRuntime_0047d6de:
    FXCH ST(3)
physicalRuntime_0047d6e0:
    FMUL dword ptr [EDI + EDX*0x8 + 0xc4]
physicalRuntime_0047d6e7:
    FADDP ST(3), ST(0)
physicalRuntime_0047d6e9:
    FLD dword ptr [EDI + EDX*0x8 + 0xc8]
physicalRuntime_0047d6f0:
    FMUL ST(1), ST(0)
physicalRuntime_0047d6f2:
    FXCH ST(1)
physicalRuntime_0047d6f4:
    FADDP ST(3), ST(0)
physicalRuntime_0047d6f6:
    FXCH ST(2)
physicalRuntime_0047d6f8:
    FSTP dword ptr [ESP + 0x218]
physicalRuntime_0047d6ff:
    FLD dword ptr [EDI + EDX*0x8 + 0xcc]
physicalRuntime_0047d706:
    FMUL ST(4), ST(0)
physicalRuntime_0047d708:
    FXCH ST(4)
physicalRuntime_0047d70a:
    FADD dword ptr [ESP + 0x524]
physicalRuntime_0047d711:
    FXCH ST(3)
physicalRuntime_0047d713:
    FMUL dword ptr [EDI + EDX*0x8 + 0xd0]
physicalRuntime_0047d71a:
    FADDP ST(3), ST(0)
physicalRuntime_0047d71c:
    FMUL dword ptr [EDI + EDX*0x8 + 0xd4]
physicalRuntime_0047d723:
    FADDP ST(2), ST(0)
physicalRuntime_0047d725:
    FXCH ST(1)
physicalRuntime_0047d727:
    FSTP dword ptr [ESP + 0x224]
physicalRuntime_0047d72e:
    FLD dword ptr [ESP + 0x504]
physicalRuntime_0047d735:
    FLD ST(0)
physicalRuntime_0047d737:
    FMULP ST(5), ST(0)
physicalRuntime_0047d739:
    FLD dword ptr [ESP + 0x510]
physicalRuntime_0047d740:
    FLD ST(0)
physicalRuntime_0047d742:
    FMULP ST(5), ST(0)
physicalRuntime_0047d744:
    FXCH ST(4)
physicalRuntime_0047d746:
    FADDP ST(5), ST(0)
physicalRuntime_0047d748:
    FLD ST(3)
physicalRuntime_0047d74a:
    FLD dword ptr [ESP + 0x51c]
physicalRuntime_0047d751:
    FLD ST(0)
physicalRuntime_0047d753:
    FMUL dword ptr [EDI + EDX*0x8 + 0xb0]
physicalRuntime_0047d75a:
    FADDP ST(7), ST(0)
physicalRuntime_0047d75c:
    FLD ST(5)
physicalRuntime_0047d75e:
    FXCH ST(7)
physicalRuntime_0047d760:
    FSTP dword ptr [ESP + 0x204]
physicalRuntime_0047d767:
    FLD ST(2)
physicalRuntime_0047d769:
    FMUL dword ptr [EDI + EDX*0x8 + 0xb4]
physicalRuntime_0047d770:
    FXCH ST(7)
physicalRuntime_0047d772:
    FMUL dword ptr [EDI + EDX*0x8 + 0xb8]
physicalRuntime_0047d779:
    FADDP ST(7), ST(0)
physicalRuntime_0047d77b:
    FLD ST(0)
physicalRuntime_0047d77d:
    FMUL dword ptr [EDI + EDX*0x8 + 0xbc]
physicalRuntime_0047d784:
    FADDP ST(7), ST(0)
physicalRuntime_0047d786:
    FLD ST(2)
physicalRuntime_0047d788:
    FXCH ST(7)
physicalRuntime_0047d78a:
    FSTP dword ptr [ESP + 0x210]
physicalRuntime_0047d791:
    FXCH ST(2)
physicalRuntime_0047d793:
    FMUL st(0), ST(4)
physicalRuntime_0047d795:
    FXCH ST(6)
physicalRuntime_0047d797:
    FMUL dword ptr [EDI + EDX*0x8 + 0xc0]
physicalRuntime_0047d79e:
    FLD dword ptr [EDI + EDX*0x8 + 0xc4]
physicalRuntime_0047d7a5:
    FMUL ST(2), ST(0)
physicalRuntime_0047d7a7:
    FXCH ST(2)
physicalRuntime_0047d7a9:
    FADDP ST(1), ST(0)
physicalRuntime_0047d7ab:
    FLD ST(2)
physicalRuntime_0047d7ad:
    FMUL st(0), ST(4)
physicalRuntime_0047d7af:
    FADDP ST(1), ST(0)
physicalRuntime_0047d7b1:
    FSTP dword ptr [ESP + 0x21c]
physicalRuntime_0047d7b8:
    FXCH ST(5)
physicalRuntime_0047d7ba:
    FADD dword ptr [ESP + 0x528]
physicalRuntime_0047d7c1:
    FXCH ST(4)
physicalRuntime_0047d7c3:
    FMUL dword ptr [EDI + EDX*0x8 + 0xd0]
physicalRuntime_0047d7ca:
    FADDP ST(4), ST(0)
physicalRuntime_0047d7cc:
    FMUL dword ptr [EDI + EDX*0x8 + 0xd4]
physicalRuntime_0047d7d3:
    FADDP ST(3), ST(0)
physicalRuntime_0047d7d5:
    FXCH ST(2)
physicalRuntime_0047d7d7:
    FSTP dword ptr [ESP + 0x228]
physicalRuntime_0047d7de:
    FLD dword ptr [ESP + 0x508]
physicalRuntime_0047d7e5:
    FLD dword ptr [ESP + 0x514]
physicalRuntime_0047d7ec:
    FMUL ST(4), ST(0)
physicalRuntime_0047d7ee:
    FLD dword ptr [EDI + EDX*0x8 + 0xa8]
physicalRuntime_0047d7f5:
    FMUL st(0), ST(2)
physicalRuntime_0047d7f7:
    FLD dword ptr [EDI + EDX*0x8 + 0xac]
physicalRuntime_0047d7fe:
    FMUL st(0), ST(2)
physicalRuntime_0047d800:
    FADDP ST(1), ST(0)
physicalRuntime_0047d802:
    FLD dword ptr [ESP + 0x520]
physicalRuntime_0047d809:
    FMUL ST(5), ST(0)
physicalRuntime_0047d80b:
    FLD dword ptr [EDI + EDX*0x8 + 0xb0]
physicalRuntime_0047d812:
    FMUL st(0), ST(1)
physicalRuntime_0047d814:
    FADDP ST(2), ST(0)
physicalRuntime_0047d816:
    FXCH ST(1)
physicalRuntime_0047d818:
    FSTP dword ptr [ESP + 0x208]
physicalRuntime_0047d81f:
    FLD dword ptr [EDI + EDX*0x8 + 0xb4]
physicalRuntime_0047d826:
    FMUL st(0), ST(3)
physicalRuntime_0047d828:
    FLD dword ptr [EDI + EDX*0x8 + 0xb8]
physicalRuntime_0047d82f:
    FMUL st(0), ST(3)
physicalRuntime_0047d831:
    FADDP ST(1), ST(0)
physicalRuntime_0047d833:
    FLD dword ptr [EDI + EDX*0x8 + 0xbc]
physicalRuntime_0047d83a:
    FMUL st(0), ST(2)
physicalRuntime_0047d83c:
    FADDP ST(1), ST(0)
physicalRuntime_0047d83e:
    FSTP dword ptr [ESP + 0x214]
physicalRuntime_0047d845:
    FLD dword ptr [EDI + EDX*0x8 + 0xc0]
physicalRuntime_0047d84c:
    FMUL st(0), ST(3)
physicalRuntime_0047d84e:
    FADDP ST(6), ST(0)
physicalRuntime_0047d850:
    FXCH ST(4)
physicalRuntime_0047d852:
    FADDP ST(5), ST(0)
physicalRuntime_0047d854:
    FXCH ST(4)
physicalRuntime_0047d856:
    FSTP dword ptr [ESP + 0x220]
physicalRuntime_0047d85d:
    FMULP ST(1), ST(0)
physicalRuntime_0047d85f:
    FADD dword ptr [ESP + 0x52c]
physicalRuntime_0047d866:
    FXCH ST(2)
physicalRuntime_0047d868:
    FMUL dword ptr [EDI + EDX*0x8 + 0xd0]
physicalRuntime_0047d86f:
    FADDP ST(2), ST(0)
physicalRuntime_0047d871:
    FMUL dword ptr [EDI + EDX*0x8 + 0xd4]
physicalRuntime_0047d878:
    FADDP ST(1), ST(0)
physicalRuntime_0047d87a:
    FSTP dword ptr [ESP + 0x22c]
physicalRuntime_0047d881:
    MOV ECX,dword ptr [ESP + 0x200]
physicalRuntime_0047d888:
    MOV EDX,dword ptr [ESP + 0x204]
physicalRuntime_0047d88f:
    MOV dword ptr [ESP + 0x500],ECX
physicalRuntime_0047d896:
    MOV dword ptr [ESP + 0x504],EDX
physicalRuntime_0047d89d:
    MOV EDX,dword ptr [ESP + 0x208]
physicalRuntime_0047d8a4:
    MOV dword ptr [ESP + 0x508],EDX
physicalRuntime_0047d8ab:
    MOV EDX,dword ptr [ESP + 0x20c]
physicalRuntime_0047d8b2:
    MOV dword ptr [ESP + 0x50c],EDX
physicalRuntime_0047d8b9:
    MOV EDX,dword ptr [ESP + 0x210]
physicalRuntime_0047d8c0:
    MOV dword ptr [ESP + 0x510],EDX
physicalRuntime_0047d8c7:
    MOV EDX,dword ptr [ESP + 0x214]
physicalRuntime_0047d8ce:
    MOV dword ptr [ESP + 0x514],EDX
physicalRuntime_0047d8d5:
    MOV EDX,dword ptr [ESP + 0x218]
physicalRuntime_0047d8dc:
    MOV dword ptr [ESP + 0x518],EDX
physicalRuntime_0047d8e3:
    MOV EDX,dword ptr [ESP + 0x21c]
physicalRuntime_0047d8ea:
    MOV dword ptr [ESP + 0x51c],EDX
physicalRuntime_0047d8f1:
    MOV EDX,dword ptr [ESP + 0x220]
physicalRuntime_0047d8f8:
    MOV dword ptr [ESP + 0x520],EDX
physicalRuntime_0047d8ff:
    MOV EDX,dword ptr [ESP + 0x224]
physicalRuntime_0047d906:
    MOV dword ptr [ESP + 0x524],EDX
physicalRuntime_0047d90d:
    MOV EDX,dword ptr [ESP + 0x228]
physicalRuntime_0047d914:
    MOV dword ptr [ESP + 0x528],EDX
physicalRuntime_0047d91b:
    MOV EDX,dword ptr [ESP + 0x22c]
physicalRuntime_0047d922:
    MOV dword ptr [ESP + 0x52c],EDX
physicalRuntime_0047d929:
    MOV EDX,dword ptr [ESP + 0x30]
physicalRuntime_0047d92d:
    MOV ECX,dword ptr [ESP + 0x1c]
physicalRuntime_0047d931:
    CMP EDX,dword ptr [ECX + 0x22c]
physicalRuntime_0047d937:
    JNZ physicalRuntime_0047dace
physicalRuntime_0047d93d:
    FLD dword ptr [ESP + 0x500]
physicalRuntime_0047d944:
    MOV EAX,ECX
physicalRuntime_0047d946:
    FMUL dword ptr [EAX + 0x198]
physicalRuntime_0047d94c:
    FADD dword ptr [ESP + 0x524]
physicalRuntime_0047d953:
    FLD dword ptr [ESP + 0x50c]
physicalRuntime_0047d95a:
    FMUL dword ptr [EAX + 0x19c]
physicalRuntime_0047d960:
    FADDP ST(1), ST(0)
physicalRuntime_0047d962:
    FLD dword ptr [ESP + 0x518]
physicalRuntime_0047d969:
    FMUL dword ptr [EAX + 0x1a0]
physicalRuntime_0047d96f:
    FADDP ST(1), ST(0)
physicalRuntime_0047d971:
    FSTP dword ptr [ESP + 0x1c4]
physicalRuntime_0047d978:
    FLD dword ptr [ESP + 0x504]
physicalRuntime_0047d97f:
    FMUL dword ptr [EAX + 0x198]
physicalRuntime_0047d985:
    FADD dword ptr [ESP + 0x528]
physicalRuntime_0047d98c:
    FLD dword ptr [ESP + 0x510]
physicalRuntime_0047d993:
    FMUL dword ptr [EAX + 0x19c]
physicalRuntime_0047d999:
    FADDP ST(1), ST(0)
physicalRuntime_0047d99b:
    FLD dword ptr [ESP + 0x51c]
physicalRuntime_0047d9a2:
    FMUL dword ptr [EAX + 0x1a0]
physicalRuntime_0047d9a8:
    FADDP ST(1), ST(0)
physicalRuntime_0047d9aa:
    FSTP dword ptr [ESP + 0x1c8]
physicalRuntime_0047d9b1:
    FLD dword ptr [ESP + 0x508]
physicalRuntime_0047d9b8:
    FMUL dword ptr [EAX + 0x198]
physicalRuntime_0047d9be:
    FADD dword ptr [ESP + 0x52c]
physicalRuntime_0047d9c5:
    FLD dword ptr [ESP + 0x514]
physicalRuntime_0047d9cc:
    FMUL dword ptr [EAX + 0x19c]
physicalRuntime_0047d9d2:
    FADDP ST(1), ST(0)
physicalRuntime_0047d9d4:
    FLD dword ptr [ESP + 0x520]
physicalRuntime_0047d9db:
    FMUL dword ptr [EAX + 0x1a0]
physicalRuntime_0047d9e1:
    FADDP ST(1), ST(0)
physicalRuntime_0047d9e3:
    FSTP dword ptr [ESP + 0x1cc]
physicalRuntime_0047d9ea:
    MOV EDX,dword ptr [ESP + 0x1c4]
physicalRuntime_0047d9f1:
    MOV dword ptr [EAX + 0x180],EDX
physicalRuntime_0047d9f7:
    MOV ECX,dword ptr [ESP + 0x1c8]
physicalRuntime_0047d9fe:
    MOV dword ptr [EAX + 0x184],ECX
physicalRuntime_0047da04:
    MOV EDX,dword ptr [ESP + 0x1cc]
physicalRuntime_0047da0b:
    MOV dword ptr [EAX + 0x188],EDX
physicalRuntime_0047da11:
    FLD dword ptr [ESP + 0x500]
physicalRuntime_0047da18:
    FMUL dword ptr [EAX + 0x1a4]
physicalRuntime_0047da1e:
    FLD dword ptr [ESP + 0x50c]
physicalRuntime_0047da25:
    FMUL dword ptr [EAX + 0x1a8]
physicalRuntime_0047da2b:
    FADDP ST(1), ST(0)
physicalRuntime_0047da2d:
    FLD dword ptr [ESP + 0x518]
physicalRuntime_0047da34:
    FMUL dword ptr [EAX + 0x1ac]
physicalRuntime_0047da3a:
    FADDP ST(1), ST(0)
physicalRuntime_0047da3c:
    FSTP dword ptr [ESP + 0x1b8]
physicalRuntime_0047da43:
    FLD dword ptr [ESP + 0x504]
physicalRuntime_0047da4a:
    FMUL dword ptr [EAX + 0x1a4]
physicalRuntime_0047da50:
    FLD dword ptr [ESP + 0x510]
physicalRuntime_0047da57:
    FMUL dword ptr [EAX + 0x1a8]
physicalRuntime_0047da5d:
    FADDP ST(1), ST(0)
physicalRuntime_0047da5f:
    FLD dword ptr [ESP + 0x51c]
physicalRuntime_0047da66:
    FMUL dword ptr [EAX + 0x1ac]
physicalRuntime_0047da6c:
    FADDP ST(1), ST(0)
physicalRuntime_0047da6e:
    FSTP dword ptr [ESP + 0x1bc]
physicalRuntime_0047da75:
    FLD dword ptr [ESP + 0x508]
physicalRuntime_0047da7c:
    FMUL dword ptr [EAX + 0x1a4]
physicalRuntime_0047da82:
    FLD dword ptr [ESP + 0x514]
physicalRuntime_0047da89:
    FMUL dword ptr [EAX + 0x1a8]
physicalRuntime_0047da8f:
    FADDP ST(1), ST(0)
physicalRuntime_0047da91:
    FLD dword ptr [ESP + 0x520]
physicalRuntime_0047da98:
    FMUL dword ptr [EAX + 0x1ac]
physicalRuntime_0047da9e:
    FADDP ST(1), ST(0)
physicalRuntime_0047daa0:
    FSTP dword ptr [ESP + 0x1c0]
physicalRuntime_0047daa7:
    MOV EDX,dword ptr [ESP + 0x1b8]
physicalRuntime_0047daae:
    MOV dword ptr [EAX + 0x18c],EDX
physicalRuntime_0047dab4:
    MOV EDX,dword ptr [ESP + 0x1bc]
physicalRuntime_0047dabb:
    MOV dword ptr [EAX + 0x190],EDX
physicalRuntime_0047dac1:
    MOV EDX,dword ptr [ESP + 0x1c0]
physicalRuntime_0047dac8:
    MOV dword ptr [EAX + 0x194],EDX
physicalRuntime_0047dace:
    MOV ECX,dword ptr [ESP + 0x500]
physicalRuntime_0047dad5:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_0047dad9:
    MOV dword ptr [EDI + EDX*0x8 + 0x40],ECX
physicalRuntime_0047dadd:
    MOV ECX,dword ptr [ESP + 0x504]
physicalRuntime_0047dae4:
    MOV dword ptr [EDI + EDX*0x8 + 0x44],ECX
physicalRuntime_0047dae8:
    MOV ECX,dword ptr [ESP + 0x508]
physicalRuntime_0047daef:
    MOV dword ptr [EDI + EDX*0x8 + 0x48],ECX
physicalRuntime_0047daf3:
    MOV ECX,dword ptr [ESP + 0x50c]
physicalRuntime_0047dafa:
    MOV dword ptr [EDI + EDX*0x8 + 0x4c],ECX
physicalRuntime_0047dafe:
    MOV ECX,dword ptr [ESP + 0x510]
physicalRuntime_0047db05:
    MOV dword ptr [EDI + EDX*0x8 + 0x50],ECX
physicalRuntime_0047db09:
    MOV ECX,dword ptr [ESP + 0x514]
physicalRuntime_0047db10:
    MOV dword ptr [EDI + EDX*0x8 + 0x54],ECX
physicalRuntime_0047db14:
    MOV ECX,dword ptr [ESP + 0x518]
physicalRuntime_0047db1b:
    MOV dword ptr [EDI + EDX*0x8 + 0x58],ECX
physicalRuntime_0047db1f:
    MOV ECX,dword ptr [ESP + 0x51c]
physicalRuntime_0047db26:
    MOV dword ptr [EDI + EDX*0x8 + 0x5c],ECX
physicalRuntime_0047db2a:
    MOV ECX,dword ptr [ESP + 0x520]
physicalRuntime_0047db31:
    MOV dword ptr [EDI + EDX*0x8 + 0x60],ECX
physicalRuntime_0047db35:
    MOV ECX,dword ptr [ESP + 0x524]
physicalRuntime_0047db3c:
    MOV dword ptr [EDI + EDX*0x8 + 0x64],ECX
physicalRuntime_0047db40:
    MOV ECX,dword ptr [ESP + 0x528]
physicalRuntime_0047db47:
    MOV dword ptr [EDI + EDX*0x8 + 0x68],ECX
physicalRuntime_0047db4b:
    MOV ECX,dword ptr [ESP + 0x52c]
physicalRuntime_0047db52:
    MOV dword ptr [EDI + EDX*0x8 + 0x6c],ECX
physicalRuntime_0047db56:
    MOV EDX,0x7f7fffff
physicalRuntime_0047db5b:
    MOV dword ptr [ESP + 0x2cc],EDX
physicalRuntime_0047db62:
    MOV dword ptr [ESP + 0x2d0],EDX
physicalRuntime_0047db69:
    MOV dword ptr [ESP + 0x2d4],EDX
physicalRuntime_0047db70:
    MOV EDX,0xff7fffff
physicalRuntime_0047db75:
    MOV dword ptr [ESP + 0x530],0x7f7fffff
physicalRuntime_0047db80:
    MOV dword ptr [ESP + 0x534],0x7f7fffff
physicalRuntime_0047db8b:
    MOV dword ptr [ESP + 0x538],0x7f7fffff
physicalRuntime_0047db96:
    MOV dword ptr [ESP + 0x2c0],EDX
physicalRuntime_0047db9d:
    MOV dword ptr [ESP + 0x2c4],EDX
physicalRuntime_0047dba4:
    MOV dword ptr [ESP + 0x2c8],EDX
physicalRuntime_0047dbab:
    MOV dword ptr [ESP + 0x53c],0xff7fffff
physicalRuntime_0047dbb6:
    MOV EDX,dword ptr [ESP + 0x40]
physicalRuntime_0047dbba:
    MOV dword ptr [ESP + 0x540],0xff7fffff
physicalRuntime_0047dbc5:
    MOV dword ptr [ESP + 0x544],0xff7fffff
physicalRuntime_0047dbd0:
    FLD dword ptr [EDX]
physicalRuntime_0047dbd2:
    MOV EDX,dword ptr [ESP + 0x50]
physicalRuntime_0047dbd6:
    FCOMP dword ptr [EDX]
physicalRuntime_0047dbd8:
    FNSTSW AX
physicalRuntime_0047dbda:
    SAHF
physicalRuntime_0047dbdb:
    JA physicalRuntime_0047dbff
physicalRuntime_0047dbdd:
    MOV EDX,dword ptr [ESP + 0x54]
physicalRuntime_0047dbe1:
    MOV ECX,dword ptr [ESP + 0x58]
physicalRuntime_0047dbe5:
    FLD dword ptr [EDX]
physicalRuntime_0047dbe7:
    FCOMP dword ptr [ECX]
physicalRuntime_0047dbe9:
    FNSTSW AX
physicalRuntime_0047dbeb:
    SAHF
physicalRuntime_0047dbec:
    JA physicalRuntime_0047dbff
physicalRuntime_0047dbee:
    MOV EDX,dword ptr [ESP + 0x5c]
physicalRuntime_0047dbf2:
    MOV ECX,dword ptr [ESP + 0x60]
physicalRuntime_0047dbf6:
    FLD dword ptr [EDX]
physicalRuntime_0047dbf8:
    FCOMP dword ptr [ECX]
physicalRuntime_0047dbfa:
    FNSTSW AX
physicalRuntime_0047dbfc:
    SAHF
physicalRuntime_0047dbfd:
    JBE physicalRuntime_0047dc06
physicalRuntime_0047dbff:
    MOV EDX,0x1
physicalRuntime_0047dc04:
    JMP physicalRuntime_0047dc08
physicalRuntime_0047dc06:
    XOR EDX,EDX
physicalRuntime_0047dc08:
    TEST EDX,EDX
physicalRuntime_0047dc0a:
    JNZ physicalRuntime_0047df3d
physicalRuntime_0047dc10:
    XOR EAX,EAX
physicalRuntime_0047dc12:
    MOV EDX,dword ptr [ESP + 0x40]
physicalRuntime_0047dc16:
    MOV dword ptr [ESP + 0x78],EBX
physicalRuntime_0047dc1a:
    MOV dword ptr [ESP + 0x74],ESI
physicalRuntime_0047dc1e:
    MOV dword ptr [ESP + 0x38],EDI
physicalRuntime_0047dc22:
    MOV ESI,EDX
physicalRuntime_0047dc24:
    LEA ECX,[ESI + 0x4]
physicalRuntime_0047dc27:
    LEA EBX,[ESI + 0x1c]
physicalRuntime_0047dc2a:
    MOV dword ptr [ESP + 0x6c],EBX
physicalRuntime_0047dc2e:
    MOV dword ptr [ESP + 0x7c],EAX
physicalRuntime_0047dc32:
    MOV ESI,dword ptr [EDX]
physicalRuntime_0047dc34:
    MOV EDI,dword ptr [ECX]
physicalRuntime_0047dc36:
    MOV EBX,dword ptr [ESP + 0x5c]
physicalRuntime_0047dc3a:
    FLD dword ptr [EDX]
physicalRuntime_0047dc3c:
    MOV EAX,dword ptr [EBX]
physicalRuntime_0047dc3e:
    FLD dword ptr [ECX]
physicalRuntime_0047dc40:
    FLD dword ptr [EBX]
physicalRuntime_0047dc42:
    MOV dword ptr [ESP + 0x5c0],ESI
physicalRuntime_0047dc49:
    MOV dword ptr [ESP + 0x5c4],EDI
physicalRuntime_0047dc50:
    MOV dword ptr [ESP + 0x5c8],EAX
physicalRuntime_0047dc57:
    FXCH ST(2)
physicalRuntime_0047dc59:
    FMUL dword ptr [ESP + 0x500]
physicalRuntime_0047dc60:
    FADD dword ptr [ESP + 0x524]
physicalRuntime_0047dc67:
    FXCH ST(1)
physicalRuntime_0047dc69:
    FMUL dword ptr [ESP + 0x50c]
physicalRuntime_0047dc70:
    FADDP ST(1), ST(0)
physicalRuntime_0047dc72:
    FXCH ST(1)
physicalRuntime_0047dc74:
    FMUL dword ptr [ESP + 0x518]
physicalRuntime_0047dc7b:
    FADDP ST(1), ST(0)
physicalRuntime_0047dc7d:
    FST dword ptr [ESP + 0x554]
physicalRuntime_0047dc84:
    FLD dword ptr [ESP + 0x504]
physicalRuntime_0047dc8b:
    FMUL dword ptr [ESP + 0x5c0]
physicalRuntime_0047dc92:
    FADD dword ptr [ESP + 0x528]
physicalRuntime_0047dc99:
    FLD dword ptr [ESP + 0x510]
physicalRuntime_0047dca0:
    FMUL dword ptr [ESP + 0x5c4]
physicalRuntime_0047dca7:
    FADDP ST(1), ST(0)
physicalRuntime_0047dca9:
    FLD dword ptr [ESP + 0x51c]
physicalRuntime_0047dcb0:
    FMUL dword ptr [ESP + 0x5c8]
physicalRuntime_0047dcb7:
    FADDP ST(1), ST(0)
physicalRuntime_0047dcb9:
    FSTP dword ptr [ESP + 0x558]
physicalRuntime_0047dcc0:
    FLD dword ptr [ESP + 0x508]
physicalRuntime_0047dcc7:
    FMUL dword ptr [ESP + 0x5c0]
physicalRuntime_0047dcce:
    FADD dword ptr [ESP + 0x52c]
physicalRuntime_0047dcd5:
    FLD dword ptr [ESP + 0x514]
physicalRuntime_0047dcdc:
    FMUL dword ptr [ESP + 0x5c4]
physicalRuntime_0047dce3:
    FADDP ST(1), ST(0)
physicalRuntime_0047dce5:
    FLD dword ptr [ESP + 0x520]
physicalRuntime_0047dcec:
    FMUL dword ptr [ESP + 0x5c8]
physicalRuntime_0047dcf3:
    FADDP ST(1), ST(0)
physicalRuntime_0047dcf5:
    FSTP dword ptr [ESP + 0x55c]
physicalRuntime_0047dcfc:
    FLD dword ptr [ESP + 0x530]
physicalRuntime_0047dd03:
    FCOM ST(1)
physicalRuntime_0047dd05:
    FNSTSW AX
physicalRuntime_0047dd07:
    SAHF
physicalRuntime_0047dd08:
    FXCH ST(1)
physicalRuntime_0047dd0a:
    JBE physicalRuntime_0047dd0e
physicalRuntime_0047dd0c:
    FST ST(1)
physicalRuntime_0047dd0e:
    FXCH ST(1)
physicalRuntime_0047dd10:
    FSTP dword ptr [ESP + 0x530]
physicalRuntime_0047dd17:
    FLD dword ptr [ESP + 0x53c]
physicalRuntime_0047dd1e:
    FCOM ST(1)
physicalRuntime_0047dd20:
    FNSTSW AX
physicalRuntime_0047dd22:
    SAHF
physicalRuntime_0047dd23:
    JC physicalRuntime_0047dd27
physicalRuntime_0047dd25:
    FST ST(1)
physicalRuntime_0047dd27:
    FSTP ST(0)
physicalRuntime_0047dd29:
    FST dword ptr [ESP + 0x53c]
physicalRuntime_0047dd30:
    FLD dword ptr [ESP + 0x558]
physicalRuntime_0047dd37:
    FLD dword ptr [ESP + 0x534]
physicalRuntime_0047dd3e:
    FCOM ST(1)
physicalRuntime_0047dd40:
    FNSTSW AX
physicalRuntime_0047dd42:
    SAHF
physicalRuntime_0047dd43:
    FXCH ST(1)
physicalRuntime_0047dd45:
    JBE physicalRuntime_0047dd49
physicalRuntime_0047dd47:
    FST ST(1)
physicalRuntime_0047dd49:
    FXCH ST(1)
physicalRuntime_0047dd4b:
    FSTP dword ptr [ESP + 0x534]
physicalRuntime_0047dd52:
    FLD dword ptr [ESP + 0x540]
physicalRuntime_0047dd59:
    FCOM ST(1)
physicalRuntime_0047dd5b:
    FNSTSW AX
physicalRuntime_0047dd5d:
    SAHF
physicalRuntime_0047dd5e:
    JC physicalRuntime_0047dd62
physicalRuntime_0047dd60:
    FST ST(1)
physicalRuntime_0047dd62:
    FSTP ST(0)
physicalRuntime_0047dd64:
    FST dword ptr [ESP + 0x540]
physicalRuntime_0047dd6b:
    FLD dword ptr [ESP + 0x55c]
physicalRuntime_0047dd72:
    FLD dword ptr [ESP + 0x538]
physicalRuntime_0047dd79:
    FCOM ST(1)
physicalRuntime_0047dd7b:
    FNSTSW AX
physicalRuntime_0047dd7d:
    SAHF
physicalRuntime_0047dd7e:
    FXCH ST(1)
physicalRuntime_0047dd80:
    JBE physicalRuntime_0047dd84
physicalRuntime_0047dd82:
    FST ST(1)
physicalRuntime_0047dd84:
    FXCH ST(1)
physicalRuntime_0047dd86:
    FSTP dword ptr [ESP + 0x538]
physicalRuntime_0047dd8d:
    FLD dword ptr [ESP + 0x544]
physicalRuntime_0047dd94:
    FCOM ST(1)
physicalRuntime_0047dd96:
    FNSTSW AX
physicalRuntime_0047dd98:
    SAHF
physicalRuntime_0047dd99:
    JC physicalRuntime_0047dd9d
physicalRuntime_0047dd9b:
    FST ST(1)
physicalRuntime_0047dd9d:
    FSTP ST(0)
physicalRuntime_0047dd9f:
    MOV EAX,dword ptr [ESP + 0x60]
physicalRuntime_0047dda3:
    FST dword ptr [ESP + 0x544]
physicalRuntime_0047ddaa:
    MOV EBX,dword ptr [EDX]
physicalRuntime_0047ddac:
    MOV ESI,dword ptr [ECX]
physicalRuntime_0047ddae:
    FLD dword ptr [EDX]
physicalRuntime_0047ddb0:
    MOV EDI,dword ptr [EAX]
physicalRuntime_0047ddb2:
    FLD dword ptr [ECX]
physicalRuntime_0047ddb4:
    FLD dword ptr [EAX]
physicalRuntime_0047ddb6:
    MOV dword ptr [ESP + 0x5b4],EBX
physicalRuntime_0047ddbd:
    MOV dword ptr [ESP + 0x5b8],ESI
physicalRuntime_0047ddc4:
    MOV dword ptr [ESP + 0x5bc],EDI
physicalRuntime_0047ddcb:
    FXCH ST(2)
physicalRuntime_0047ddcd:
    FMUL dword ptr [ESP + 0x500]
physicalRuntime_0047ddd4:
    FADD dword ptr [ESP + 0x524]
physicalRuntime_0047dddb:
    FXCH ST(1)
physicalRuntime_0047dddd:
    FMUL dword ptr [ESP + 0x50c]
physicalRuntime_0047dde4:
    FADDP ST(1), ST(0)
physicalRuntime_0047dde6:
    FXCH ST(1)
physicalRuntime_0047dde8:
    FMUL dword ptr [ESP + 0x518]
physicalRuntime_0047ddef:
    FADDP ST(1), ST(0)
physicalRuntime_0047ddf1:
    FST dword ptr [ESP + 0x548]
physicalRuntime_0047ddf8:
    FLD dword ptr [ESP + 0x504]
physicalRuntime_0047ddff:
    FMUL dword ptr [ESP + 0x5b4]
physicalRuntime_0047de06:
    FADD dword ptr [ESP + 0x528]
physicalRuntime_0047de0d:
    FLD dword ptr [ESP + 0x510]
physicalRuntime_0047de14:
    FMUL dword ptr [ESP + 0x5b8]
physicalRuntime_0047de1b:
    FADDP ST(1), ST(0)
physicalRuntime_0047de1d:
    FLD dword ptr [ESP + 0x51c]
physicalRuntime_0047de24:
    FMUL dword ptr [ESP + 0x5bc]
physicalRuntime_0047de2b:
    FADDP ST(1), ST(0)
physicalRuntime_0047de2d:
    FSTP dword ptr [ESP + 0x54c]
physicalRuntime_0047de34:
    FLD dword ptr [ESP + 0x508]
physicalRuntime_0047de3b:
    FMUL dword ptr [ESP + 0x5b4]
physicalRuntime_0047de42:
    FADD dword ptr [ESP + 0x52c]
physicalRuntime_0047de49:
    FLD dword ptr [ESP + 0x514]
physicalRuntime_0047de50:
    FMUL dword ptr [ESP + 0x5b8]
physicalRuntime_0047de57:
    FADDP ST(1), ST(0)
physicalRuntime_0047de59:
    FLD dword ptr [ESP + 0x520]
physicalRuntime_0047de60:
    FMUL dword ptr [ESP + 0x5bc]
physicalRuntime_0047de67:
    FADDP ST(1), ST(0)
physicalRuntime_0047de69:
    FSTP dword ptr [ESP + 0x550]
physicalRuntime_0047de70:
    FLD dword ptr [ESP + 0x530]
physicalRuntime_0047de77:
    FCOM ST(1)
physicalRuntime_0047de79:
    FNSTSW AX
physicalRuntime_0047de7b:
    SAHF
physicalRuntime_0047de7c:
    FXCH ST(1)
physicalRuntime_0047de7e:
    FCOM ST(4)
physicalRuntime_0047de80:
    FNSTSW AX
physicalRuntime_0047de82:
    JBE physicalRuntime_0047de86
physicalRuntime_0047de84:
    FST ST(1)
physicalRuntime_0047de86:
    SAHF
physicalRuntime_0047de87:
    MOV EBX,dword ptr [ESP + 0x6c]
physicalRuntime_0047de8b:
    FXCH ST(1)
physicalRuntime_0047de8d:
    FSTP dword ptr [ESP + 0x530]
physicalRuntime_0047de94:
    FXCH ST(3)
physicalRuntime_0047de96:
    JA physicalRuntime_0047de9a
physicalRuntime_0047de98:
    FST ST(3)
physicalRuntime_0047de9a:
    FSTP ST(0)
physicalRuntime_0047de9c:
    FXCH ST(2)
physicalRuntime_0047de9e:
    FSTP dword ptr [ESP + 0x53c]
physicalRuntime_0047dea5:
    ADD ECX,0xc
physicalRuntime_0047dea8:
    FLD dword ptr [ESP + 0x54c]
physicalRuntime_0047deaf:
    FLD dword ptr [ESP + 0x534]
physicalRuntime_0047deb6:
    FCOM ST(1)
physicalRuntime_0047deb8:
    FNSTSW AX
physicalRuntime_0047deba:
    SAHF
physicalRuntime_0047debb:
    FXCH ST(1)
physicalRuntime_0047debd:
    FCOM ST(2)
physicalRuntime_0047debf:
    FNSTSW AX
physicalRuntime_0047dec1:
    JBE physicalRuntime_0047dec5
physicalRuntime_0047dec3:
    FST ST(1)
physicalRuntime_0047dec5:
    SAHF
physicalRuntime_0047dec6:
    FXCH ST(1)
physicalRuntime_0047dec8:
    FSTP dword ptr [ESP + 0x534]
physicalRuntime_0047decf:
    FXCH ST(1)
physicalRuntime_0047ded1:
    JA physicalRuntime_0047ded5
physicalRuntime_0047ded3:
    FST ST(1)
physicalRuntime_0047ded5:
    FSTP ST(0)
physicalRuntime_0047ded7:
    FSTP dword ptr [ESP + 0x540]
physicalRuntime_0047dede:
    FLD dword ptr [ESP + 0x550]
physicalRuntime_0047dee5:
    FLD dword ptr [ESP + 0x538]
physicalRuntime_0047deec:
    FCOM ST(1)
physicalRuntime_0047deee:
    FNSTSW AX
physicalRuntime_0047def0:
    SAHF
physicalRuntime_0047def1:
    FXCH ST(1)
physicalRuntime_0047def3:
    JBE physicalRuntime_0047def7
physicalRuntime_0047def5:
    FST ST(1)
physicalRuntime_0047def7:
    FCOM ST(2)
physicalRuntime_0047def9:
    FNSTSW AX
physicalRuntime_0047defb:
    SAHF
physicalRuntime_0047defc:
    FXCH ST(1)
physicalRuntime_0047defe:
    FSTP dword ptr [ESP + 0x538]
physicalRuntime_0047df05:
    FXCH ST(1)
physicalRuntime_0047df07:
    JA physicalRuntime_0047df0b
physicalRuntime_0047df09:
    FST ST(1)
physicalRuntime_0047df0b:
    FSTP ST(0)
physicalRuntime_0047df0d:
    FSTP dword ptr [ESP + 0x544]
physicalRuntime_0047df14:
    CMP EBX,ECX
physicalRuntime_0047df16:
    JA physicalRuntime_0047dc32
physicalRuntime_0047df1c:
    MOV EAX,dword ptr [ESP + 0x7c]
physicalRuntime_0047df20:
    MOV ESI,dword ptr [ESP + 0x40]
physicalRuntime_0047df24:
    ADD EDX,0xc
physicalRuntime_0047df27:
    INC EAX
physicalRuntime_0047df28:
    CMP EAX,0x2
physicalRuntime_0047df2b:
    JL physicalRuntime_0047dc24
physicalRuntime_0047df31:
    MOV EBX,dword ptr [ESP + 0x78]
physicalRuntime_0047df35:
    MOV ESI,dword ptr [ESP + 0x74]
physicalRuntime_0047df39:
    MOV EDI,dword ptr [ESP + 0x38]
physicalRuntime_0047df3d:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_0047df41:
    MOV ECX,dword ptr [EDX + 0x234]
physicalRuntime_0047df47:
    LEA EDX,[ESP + 0x530]
physicalRuntime_0047df4e:
    CALL Native00467b3c
physicalRuntime_0047df53:
    LEA ECX,[ESP + 0x500]
physicalRuntime_0047df5a:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_0047df5e:
    PUSH dword ptr [EDX + 0x108]
physicalRuntime_0047df64:
    PUSH ECX
physicalRuntime_0047df65:
    MOV ECX,dword ptr [ESP + 0x44]
physicalRuntime_0047df69:
    CALL Native0046f868
physicalRuntime_0047df6e:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_0047df72:
    TEST dword ptr [EDX + 0x250],0x8000
physicalRuntime_0047df7c:
    JZ physicalRuntime_0047df90
physicalRuntime_0047df7e:
    MOV ECX,dword ptr [EDX + 0x1f0]
physicalRuntime_0047df84:
    MOV dword ptr [ESP + 0xec],ECX
physicalRuntime_0047df8b:
    JMP physicalRuntime_0047e909
physicalRuntime_0047df90:
    LEA ECX,[ESP + 0x500]
physicalRuntime_0047df97:
    PUSH dword ptr [EDX + 0x1c4]
physicalRuntime_0047df9d:
    PUSH ECX
physicalRuntime_0047df9e:
    MOV ECX,dword ptr [ESP + 0x78]
physicalRuntime_0047dfa2:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_0047dfa7:
    FLD dword ptr [ESP + 0x500]
physicalRuntime_0047dfae:
    FLD ST(0)
physicalRuntime_0047dfb0:
    FLD dword ptr [ESP + 0x50c]
physicalRuntime_0047dfb7:
    FLD ST(0)
physicalRuntime_0047dfb9:
    FLD dword ptr [ESP + 0x518]
physicalRuntime_0047dfc0:
    FLD ST(0)
physicalRuntime_0047dfc2:
    FLD dword ptr [ESI + EBX*0x1 + 0xa8]
physicalRuntime_0047dfc9:
    FMUL ST(5), ST(0)
physicalRuntime_0047dfcb:
    FLD dword ptr [ESI + EBX*0x1 + 0xac]
physicalRuntime_0047dfd2:
    FMUL ST(4), ST(0)
physicalRuntime_0047dfd4:
    FXCH ST(4)
physicalRuntime_0047dfd6:
    FADDP ST(6), ST(0)
physicalRuntime_0047dfd8:
    FLD ST(2)
physicalRuntime_0047dfda:
    FMUL dword ptr [ESI + EBX*0x1 + 0xb0]
physicalRuntime_0047dfe1:
    FADDP ST(6), ST(0)
physicalRuntime_0047dfe3:
    FLD ST(4)
physicalRuntime_0047dfe5:
    FXCH ST(6)
physicalRuntime_0047dfe7:
    FSTP dword ptr [ESP + 0x170]
physicalRuntime_0047dfee:
    FLD ST(6)
physicalRuntime_0047dff0:
    FMUL dword ptr [ESI + EBX*0x1 + 0xb4]
physicalRuntime_0047dff7:
    FXCH ST(6)
physicalRuntime_0047dff9:
    FMUL dword ptr [ESI + EBX*0x1 + 0xb8]
physicalRuntime_0047e000:
    FADDP ST(6), ST(0)
physicalRuntime_0047e002:
    FLD ST(2)
physicalRuntime_0047e004:
    FMUL dword ptr [ESI + EBX*0x1 + 0xbc]
physicalRuntime_0047e00b:
    FADDP ST(6), ST(0)
physicalRuntime_0047e00d:
    FLD ST(6)
physicalRuntime_0047e00f:
    FXCH ST(6)
physicalRuntime_0047e011:
    FSTP dword ptr [ESP + 0x17c]
physicalRuntime_0047e018:
    FLD ST(4)
physicalRuntime_0047e01a:
    FXCH ST(6)
physicalRuntime_0047e01c:
    FMUL dword ptr [ESI + EBX*0x1 + 0xc0]
physicalRuntime_0047e023:
    FXCH ST(6)
physicalRuntime_0047e025:
    FMUL dword ptr [ESI + EBX*0x1 + 0xc4]
physicalRuntime_0047e02c:
    FADDP ST(6), ST(0)
physicalRuntime_0047e02e:
    FLD dword ptr [ESI + EBX*0x1 + 0xc8]
physicalRuntime_0047e035:
    FMUL ST(2), ST(0)
physicalRuntime_0047e037:
    FXCH ST(2)
physicalRuntime_0047e039:
    FADDP ST(6), ST(0)
physicalRuntime_0047e03b:
    FXCH ST(5)
physicalRuntime_0047e03d:
    FSTP dword ptr [ESP + 0x188]
physicalRuntime_0047e044:
    FLD dword ptr [ESI + EBX*0x1 + 0xcc]
physicalRuntime_0047e04b:
    FMUL ST(6), ST(0)
physicalRuntime_0047e04d:
    FXCH ST(6)
physicalRuntime_0047e04f:
    FADD dword ptr [ESP + 0x524]
physicalRuntime_0047e056:
    FXCH ST(4)
physicalRuntime_0047e058:
    FMUL dword ptr [ESI + EBX*0x1 + 0xd0]
physicalRuntime_0047e05f:
    FADDP ST(4), ST(0)
physicalRuntime_0047e061:
    FXCH ST(1)
physicalRuntime_0047e063:
    FMUL dword ptr [ESI + EBX*0x1 + 0xd4]
physicalRuntime_0047e06a:
    FADDP ST(3), ST(0)
physicalRuntime_0047e06c:
    FXCH ST(2)
physicalRuntime_0047e06e:
    FSTP dword ptr [ESP + 0x194]
physicalRuntime_0047e075:
    FLD dword ptr [ESP + 0x504]
physicalRuntime_0047e07c:
    FLD ST(0)
physicalRuntime_0047e07e:
    FMULP ST(4), ST(0)
physicalRuntime_0047e080:
    FLD dword ptr [ESP + 0x510]
physicalRuntime_0047e087:
    FLD ST(0)
physicalRuntime_0047e089:
    FMULP ST(3), ST(0)
physicalRuntime_0047e08b:
    FXCH ST(2)
physicalRuntime_0047e08d:
    FADDP ST(4), ST(0)
physicalRuntime_0047e08f:
    FLD ST(1)
physicalRuntime_0047e091:
    FLD dword ptr [ESP + 0x51c]
physicalRuntime_0047e098:
    FLD ST(0)
physicalRuntime_0047e09a:
    FMUL dword ptr [ESI + EBX*0x1 + 0xb0]
physicalRuntime_0047e0a1:
    FADDP ST(6), ST(0)
physicalRuntime_0047e0a3:
    FLD ST(3)
physicalRuntime_0047e0a5:
    FXCH ST(6)
physicalRuntime_0047e0a7:
    FSTP dword ptr [ESP + 0x174]
physicalRuntime_0047e0ae:
    FLD ST(2)
physicalRuntime_0047e0b0:
    FMUL dword ptr [ESI + EBX*0x1 + 0xb4]
physicalRuntime_0047e0b7:
    FXCH ST(6)
physicalRuntime_0047e0b9:
    FMUL dword ptr [ESI + EBX*0x1 + 0xb8]
physicalRuntime_0047e0c0:
    FADDP ST(6), ST(0)
physicalRuntime_0047e0c2:
    FLD ST(0)
physicalRuntime_0047e0c4:
    FMUL dword ptr [ESI + EBX*0x1 + 0xbc]
physicalRuntime_0047e0cb:
    FADDP ST(6), ST(0)
physicalRuntime_0047e0cd:
    FLD ST(2)
physicalRuntime_0047e0cf:
    FXCH ST(6)
physicalRuntime_0047e0d1:
    FSTP dword ptr [ESP + 0x180]
physicalRuntime_0047e0d8:
    FXCH ST(2)
physicalRuntime_0047e0da:
    FMUL st(0), ST(6)
physicalRuntime_0047e0dc:
    FXCH ST(5)
physicalRuntime_0047e0de:
    FMUL dword ptr [ESI + EBX*0x1 + 0xc0]
physicalRuntime_0047e0e5:
    FLD dword ptr [ESI + EBX*0x1 + 0xc4]
physicalRuntime_0047e0ec:
    FMUL ST(2), ST(0)
physicalRuntime_0047e0ee:
    FXCH ST(2)
physicalRuntime_0047e0f0:
    FADDP ST(1), ST(0)
physicalRuntime_0047e0f2:
    FLD ST(2)
physicalRuntime_0047e0f4:
    FMUL st(0), ST(5)
physicalRuntime_0047e0f6:
    FADDP ST(1), ST(0)
physicalRuntime_0047e0f8:
    FSTP dword ptr [ESP + 0x18c]
physicalRuntime_0047e0ff:
    FXCH ST(4)
physicalRuntime_0047e101:
    FADD dword ptr [ESP + 0x528]
physicalRuntime_0047e108:
    FXCH ST(2)
physicalRuntime_0047e10a:
    FMUL dword ptr [ESI + EBX*0x1 + 0xd0]
physicalRuntime_0047e111:
    FADDP ST(2), ST(0)
physicalRuntime_0047e113:
    FMUL dword ptr [ESI + EBX*0x1 + 0xd4]
physicalRuntime_0047e11a:
    FADDP ST(1), ST(0)
physicalRuntime_0047e11c:
    FSTP dword ptr [ESP + 0x198]
physicalRuntime_0047e123:
    FLD dword ptr [ESP + 0x508]
physicalRuntime_0047e12a:
    FLD dword ptr [ESP + 0x514]
physicalRuntime_0047e131:
    FMUL ST(3), ST(0)
physicalRuntime_0047e133:
    FLD dword ptr [ESI + EBX*0x1 + 0xa8]
physicalRuntime_0047e13a:
    FMUL st(0), ST(2)
physicalRuntime_0047e13c:
    FLD dword ptr [ESI + EBX*0x1 + 0xac]
physicalRuntime_0047e143:
    FMUL st(0), ST(2)
physicalRuntime_0047e145:
    FADDP ST(1), ST(0)
physicalRuntime_0047e147:
    FLD dword ptr [ESP + 0x520]
physicalRuntime_0047e14e:
    FMUL ST(4), ST(0)
physicalRuntime_0047e150:
    FLD dword ptr [ESI + EBX*0x1 + 0xb0]
physicalRuntime_0047e157:
    FMUL st(0), ST(1)
physicalRuntime_0047e159:
    FADDP ST(2), ST(0)
physicalRuntime_0047e15b:
    FXCH ST(1)
physicalRuntime_0047e15d:
    FSTP dword ptr [ESP + 0x178]
physicalRuntime_0047e164:
    FLD dword ptr [ESI + EBX*0x1 + 0xb4]
physicalRuntime_0047e16b:
    FMUL st(0), ST(3)
physicalRuntime_0047e16d:
    FLD dword ptr [ESI + EBX*0x1 + 0xb8]
physicalRuntime_0047e174:
    FMUL st(0), ST(3)
physicalRuntime_0047e176:
    FADDP ST(1), ST(0)
physicalRuntime_0047e178:
    FLD dword ptr [ESI + EBX*0x1 + 0xbc]
physicalRuntime_0047e17f:
    FMUL st(0), ST(2)
physicalRuntime_0047e181:
    FADDP ST(1), ST(0)
physicalRuntime_0047e183:
    FSTP dword ptr [ESP + 0x184]
physicalRuntime_0047e18a:
    FLD dword ptr [ESI + EBX*0x1 + 0xc0]
physicalRuntime_0047e191:
    FMUL st(0), ST(3)
physicalRuntime_0047e193:
    FADDP ST(5), ST(0)
physicalRuntime_0047e195:
    FXCH ST(3)
physicalRuntime_0047e197:
    FADDP ST(4), ST(0)
physicalRuntime_0047e199:
    FXCH ST(3)
physicalRuntime_0047e19b:
    FSTP dword ptr [ESP + 0x190]
physicalRuntime_0047e1a2:
    FMULP ST(3), ST(0)
physicalRuntime_0047e1a4:
    FXCH ST(2)
physicalRuntime_0047e1a6:
    FADD dword ptr [ESP + 0x52c]
physicalRuntime_0047e1ad:
    FXCH ST(1)
physicalRuntime_0047e1af:
    FMUL dword ptr [ESI + EBX*0x1 + 0xd0]
physicalRuntime_0047e1b6:
    FADDP ST(1), ST(0)
physicalRuntime_0047e1b8:
    FXCH ST(1)
physicalRuntime_0047e1ba:
    FMUL dword ptr [ESI + EBX*0x1 + 0xd4]
physicalRuntime_0047e1c1:
    FADDP ST(1), ST(0)
physicalRuntime_0047e1c3:
    FSTP dword ptr [ESP + 0x19c]
physicalRuntime_0047e1ca:
    MOV EDX,dword ptr [ESP + 0x170]
physicalRuntime_0047e1d1:
    MOV ECX,dword ptr [ESP + 0x174]
physicalRuntime_0047e1d8:
    MOV dword ptr [ESP + 0x500],EDX
physicalRuntime_0047e1df:
    MOV EDX,dword ptr [ESP + 0x178]
physicalRuntime_0047e1e6:
    MOV dword ptr [ESP + 0x504],ECX
physicalRuntime_0047e1ed:
    MOV dword ptr [ESP + 0x508],EDX
physicalRuntime_0047e1f4:
    MOV EDX,dword ptr [ESP + 0x17c]
physicalRuntime_0047e1fb:
    MOV dword ptr [ESP + 0x50c],EDX
physicalRuntime_0047e202:
    MOV EDX,dword ptr [ESP + 0x180]
physicalRuntime_0047e209:
    MOV dword ptr [ESP + 0x510],EDX
physicalRuntime_0047e210:
    MOV EDX,dword ptr [ESP + 0x184]
physicalRuntime_0047e217:
    MOV dword ptr [ESP + 0x514],EDX
physicalRuntime_0047e21e:
    MOV EDX,dword ptr [ESP + 0x188]
physicalRuntime_0047e225:
    MOV dword ptr [ESP + 0x518],EDX
physicalRuntime_0047e22c:
    MOV EDX,dword ptr [ESP + 0x18c]
physicalRuntime_0047e233:
    MOV dword ptr [ESP + 0x51c],EDX
physicalRuntime_0047e23a:
    MOV EDX,dword ptr [ESP + 0x190]
physicalRuntime_0047e241:
    MOV dword ptr [ESP + 0x520],EDX
physicalRuntime_0047e248:
    MOV EDX,dword ptr [ESP + 0x194]
physicalRuntime_0047e24f:
    MOV dword ptr [ESP + 0x524],EDX
physicalRuntime_0047e256:
    MOV EDX,dword ptr [ESP + 0x198]
physicalRuntime_0047e25d:
    MOV dword ptr [ESP + 0x528],EDX
physicalRuntime_0047e264:
    MOV EDX,dword ptr [ESP + 0x19c]
physicalRuntime_0047e26b:
    MOV dword ptr [ESP + 0x52c],EDX
physicalRuntime_0047e272:
    MOV ECX,dword ptr [ESP + 0x48]
physicalRuntime_0047e276:
    MOV EDX,dword ptr [ESP + 0x4c]
physicalRuntime_0047e27a:
    CMP EDX,dword ptr [ECX + 0x22c]
physicalRuntime_0047e280:
    JNZ physicalRuntime_0047e417
physicalRuntime_0047e286:
    FLD dword ptr [ESP + 0x500]
physicalRuntime_0047e28d:
    MOV EAX,ECX
physicalRuntime_0047e28f:
    FMUL dword ptr [EAX + 0x198]
physicalRuntime_0047e295:
    FADD dword ptr [ESP + 0x524]
physicalRuntime_0047e29c:
    FLD dword ptr [ESP + 0x50c]
physicalRuntime_0047e2a3:
    FMUL dword ptr [EAX + 0x19c]
physicalRuntime_0047e2a9:
    FADDP ST(1), ST(0)
physicalRuntime_0047e2ab:
    FLD dword ptr [ESP + 0x518]
physicalRuntime_0047e2b2:
    FMUL dword ptr [EAX + 0x1a0]
physicalRuntime_0047e2b8:
    FADDP ST(1), ST(0)
physicalRuntime_0047e2ba:
    FSTP dword ptr [ESP + 0x164]
physicalRuntime_0047e2c1:
    FLD dword ptr [ESP + 0x504]
physicalRuntime_0047e2c8:
    FMUL dword ptr [EAX + 0x198]
physicalRuntime_0047e2ce:
    FADD dword ptr [ESP + 0x528]
physicalRuntime_0047e2d5:
    FLD dword ptr [ESP + 0x510]
physicalRuntime_0047e2dc:
    FMUL dword ptr [EAX + 0x19c]
physicalRuntime_0047e2e2:
    FADDP ST(1), ST(0)
physicalRuntime_0047e2e4:
    FLD dword ptr [ESP + 0x51c]
physicalRuntime_0047e2eb:
    FMUL dword ptr [EAX + 0x1a0]
physicalRuntime_0047e2f1:
    FADDP ST(1), ST(0)
physicalRuntime_0047e2f3:
    FSTP dword ptr [ESP + 0x168]
physicalRuntime_0047e2fa:
    FLD dword ptr [ESP + 0x508]
physicalRuntime_0047e301:
    FMUL dword ptr [EAX + 0x198]
physicalRuntime_0047e307:
    FADD dword ptr [ESP + 0x52c]
physicalRuntime_0047e30e:
    FLD dword ptr [ESP + 0x514]
physicalRuntime_0047e315:
    FMUL dword ptr [EAX + 0x19c]
physicalRuntime_0047e31b:
    FADDP ST(1), ST(0)
physicalRuntime_0047e31d:
    FLD dword ptr [ESP + 0x520]
physicalRuntime_0047e324:
    FMUL dword ptr [EAX + 0x1a0]
physicalRuntime_0047e32a:
    FADDP ST(1), ST(0)
physicalRuntime_0047e32c:
    FSTP dword ptr [ESP + 0x16c]
physicalRuntime_0047e333:
    MOV EDX,dword ptr [ESP + 0x164]
physicalRuntime_0047e33a:
    MOV dword ptr [EAX + 0x180],EDX
physicalRuntime_0047e340:
    MOV ECX,dword ptr [ESP + 0x168]
physicalRuntime_0047e347:
    MOV dword ptr [EAX + 0x184],ECX
physicalRuntime_0047e34d:
    MOV EDX,dword ptr [ESP + 0x16c]
physicalRuntime_0047e354:
    MOV dword ptr [EAX + 0x188],EDX
physicalRuntime_0047e35a:
    FLD dword ptr [ESP + 0x500]
physicalRuntime_0047e361:
    FMUL dword ptr [EAX + 0x1a4]
physicalRuntime_0047e367:
    FLD dword ptr [ESP + 0x50c]
physicalRuntime_0047e36e:
    FMUL dword ptr [EAX + 0x1a8]
physicalRuntime_0047e374:
    FADDP ST(1), ST(0)
physicalRuntime_0047e376:
    FLD dword ptr [ESP + 0x518]
physicalRuntime_0047e37d:
    FMUL dword ptr [EAX + 0x1ac]
physicalRuntime_0047e383:
    FADDP ST(1), ST(0)
physicalRuntime_0047e385:
    FSTP dword ptr [ESP + 0x158]
physicalRuntime_0047e38c:
    FLD dword ptr [ESP + 0x504]
physicalRuntime_0047e393:
    FMUL dword ptr [EAX + 0x1a4]
physicalRuntime_0047e399:
    FLD dword ptr [ESP + 0x510]
physicalRuntime_0047e3a0:
    FMUL dword ptr [EAX + 0x1a8]
physicalRuntime_0047e3a6:
    FADDP ST(1), ST(0)
physicalRuntime_0047e3a8:
    FLD dword ptr [ESP + 0x51c]
physicalRuntime_0047e3af:
    FMUL dword ptr [EAX + 0x1ac]
physicalRuntime_0047e3b5:
    FADDP ST(1), ST(0)
physicalRuntime_0047e3b7:
    FSTP dword ptr [ESP + 0x15c]
physicalRuntime_0047e3be:
    FLD dword ptr [ESP + 0x508]
physicalRuntime_0047e3c5:
    FMUL dword ptr [EAX + 0x1a4]
physicalRuntime_0047e3cb:
    FLD dword ptr [ESP + 0x514]
physicalRuntime_0047e3d2:
    FMUL dword ptr [EAX + 0x1a8]
physicalRuntime_0047e3d8:
    FADDP ST(1), ST(0)
physicalRuntime_0047e3da:
    FLD dword ptr [ESP + 0x520]
physicalRuntime_0047e3e1:
    FMUL dword ptr [EAX + 0x1ac]
physicalRuntime_0047e3e7:
    FADDP ST(1), ST(0)
physicalRuntime_0047e3e9:
    FSTP dword ptr [ESP + 0x160]
physicalRuntime_0047e3f0:
    MOV EDX,dword ptr [ESP + 0x158]
physicalRuntime_0047e3f7:
    MOV dword ptr [EAX + 0x18c],EDX
physicalRuntime_0047e3fd:
    MOV EDX,dword ptr [ESP + 0x15c]
physicalRuntime_0047e404:
    MOV dword ptr [EAX + 0x190],EDX
physicalRuntime_0047e40a:
    MOV EDX,dword ptr [ESP + 0x160]
physicalRuntime_0047e411:
    MOV dword ptr [EAX + 0x194],EDX
physicalRuntime_0047e417:
    MOV EDX,dword ptr [ESP + 0x500]
physicalRuntime_0047e41e:
    MOV dword ptr [ESI + EBX*0x1 + 0x40],EDX
physicalRuntime_0047e422:
    MOV ECX,dword ptr [ESP + 0x504]
physicalRuntime_0047e429:
    MOV dword ptr [ESI + EBX*0x1 + 0x44],ECX
physicalRuntime_0047e42d:
    MOV EDX,dword ptr [ESP + 0x508]
physicalRuntime_0047e434:
    MOV dword ptr [ESI + EBX*0x1 + 0x48],EDX
physicalRuntime_0047e438:
    MOV EDX,dword ptr [ESP + 0x50c]
physicalRuntime_0047e43f:
    MOV dword ptr [ESI + EBX*0x1 + 0x4c],EDX
physicalRuntime_0047e443:
    MOV EDX,dword ptr [ESP + 0x510]
physicalRuntime_0047e44a:
    MOV dword ptr [ESI + EBX*0x1 + 0x50],EDX
physicalRuntime_0047e44e:
    MOV EDX,dword ptr [ESP + 0x514]
physicalRuntime_0047e455:
    MOV dword ptr [ESI + EBX*0x1 + 0x54],EDX
physicalRuntime_0047e459:
    MOV EDX,dword ptr [ESP + 0x518]
physicalRuntime_0047e460:
    MOV dword ptr [ESI + EBX*0x1 + 0x58],EDX
physicalRuntime_0047e464:
    MOV EDX,dword ptr [ESP + 0x51c]
physicalRuntime_0047e46b:
    MOV dword ptr [ESI + EBX*0x1 + 0x5c],EDX
physicalRuntime_0047e46f:
    MOV EDX,dword ptr [ESP + 0x520]
physicalRuntime_0047e476:
    MOV dword ptr [ESI + EBX*0x1 + 0x60],EDX
physicalRuntime_0047e47a:
    MOV EDX,dword ptr [ESP + 0x524]
physicalRuntime_0047e481:
    MOV dword ptr [ESI + EBX*0x1 + 0x64],EDX
physicalRuntime_0047e485:
    MOV EDX,dword ptr [ESP + 0x528]
physicalRuntime_0047e48c:
    MOV dword ptr [ESI + EBX*0x1 + 0x68],EDX
physicalRuntime_0047e490:
    MOV EDX,dword ptr [ESP + 0x52c]
physicalRuntime_0047e497:
    MOV dword ptr [ESI + EBX*0x1 + 0x6c],EDX
physicalRuntime_0047e49b:
    MOV EDX,0x7f7fffff
physicalRuntime_0047e4a0:
    MOV dword ptr [ESP + 0x1ac],EDX
physicalRuntime_0047e4a7:
    MOV dword ptr [ESP + 0x1b0],EDX
physicalRuntime_0047e4ae:
    MOV dword ptr [ESP + 0x1b4],EDX
physicalRuntime_0047e4b5:
    MOV dword ptr [ESP + 0x2a8],0x7f7fffff
physicalRuntime_0047e4c0:
    MOV EDX,0xff7fffff
physicalRuntime_0047e4c5:
    MOV dword ptr [ESP + 0x2ac],0x7f7fffff
physicalRuntime_0047e4d0:
    MOV dword ptr [ESP + 0x2b0],0x7f7fffff
physicalRuntime_0047e4db:
    MOV dword ptr [ESP + 0x1a0],EDX
physicalRuntime_0047e4e2:
    MOV dword ptr [ESP + 0x1a4],EDX
physicalRuntime_0047e4e9:
    MOV dword ptr [ESP + 0x1a8],EDX
physicalRuntime_0047e4f0:
    MOV dword ptr [ESP + 0x2b4],0xff7fffff
physicalRuntime_0047e4fb:
    MOV dword ptr [ESP + 0x2b8],0xff7fffff
physicalRuntime_0047e506:
    MOV dword ptr [ESP + 0x2bc],0xff7fffff
physicalRuntime_0047e511:
    FLD dword ptr [ESI + EBX*0x1 + 0xe8]
physicalRuntime_0047e518:
    FCOMP dword ptr [ESI + EBX*0x1 + 0xf4]
physicalRuntime_0047e51f:
    FNSTSW AX
physicalRuntime_0047e521:
    SAHF
physicalRuntime_0047e522:
    JA physicalRuntime_0047e54a
physicalRuntime_0047e524:
    FLD dword ptr [ESI + EBX*0x1 + 0xec]
physicalRuntime_0047e52b:
    FCOMP dword ptr [ESI + EBX*0x1 + 0xf8]
physicalRuntime_0047e532:
    FNSTSW AX
physicalRuntime_0047e534:
    SAHF
physicalRuntime_0047e535:
    JA physicalRuntime_0047e54a
physicalRuntime_0047e537:
    FLD dword ptr [ESI + EBX*0x1 + 0xf0]
physicalRuntime_0047e53e:
    FCOMP dword ptr [ESI + EBX*0x1 + 0xfc]
physicalRuntime_0047e545:
    FNSTSW AX
physicalRuntime_0047e547:
    SAHF
physicalRuntime_0047e548:
    JBE physicalRuntime_0047e551
physicalRuntime_0047e54a:
    MOV EDX,0x1
physicalRuntime_0047e54f:
    JMP physicalRuntime_0047e553
physicalRuntime_0047e551:
    XOR EDX,EDX
physicalRuntime_0047e553:
    TEST EDX,EDX
physicalRuntime_0047e555:
    JNZ physicalRuntime_0047e8c7
physicalRuntime_0047e55b:
    XOR EAX,EAX
physicalRuntime_0047e55d:
    MOV ECX,dword ptr [ESP + 0x70]
physicalRuntime_0047e561:
    MOV dword ptr [ESP + 0x78],EBX
physicalRuntime_0047e565:
    MOV dword ptr [ESP + 0x74],ESI
physicalRuntime_0047e569:
    MOV dword ptr [ESP + 0x38],EDI
physicalRuntime_0047e56d:
    LEA ESI,[ECX + 0xec]
physicalRuntime_0047e573:
    LEA EDX,[ECX + 0x104]
physicalRuntime_0047e579:
    MOV dword ptr [ESP + 0x6c],EDX
physicalRuntime_0047e57d:
    MOV dword ptr [ESP + 0x7c],EAX
physicalRuntime_0047e581:
    MOV dword ptr [ESP + 0x100],ESI
physicalRuntime_0047e588:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_0047e58c:
    MOV EAX,dword ptr [ESP + 0x7c]
physicalRuntime_0047e590:
    MOV EDI,dword ptr [EAX + EDX*0x1 + 0xe8]
physicalRuntime_0047e597:
    MOV ECX,dword ptr [ESP + 0x78]
physicalRuntime_0047e59b:
    MOV EBX,dword ptr [ESP + 0x74]
physicalRuntime_0047e59f:
    FLD dword ptr [EAX + EDX*0x1 + 0xe8]
physicalRuntime_0047e5a6:
    MOV EAX,dword ptr [ESI]
physicalRuntime_0047e5a8:
    FLD dword ptr [ESI]
physicalRuntime_0047e5aa:
    MOV ESI,dword ptr [EBX + ECX*0x1 + 0xf0]
physicalRuntime_0047e5b1:
    FLD dword ptr [EBX + ECX*0x1 + 0xf0]
physicalRuntime_0047e5b8:
    MOV dword ptr [ESP + 0x3b0],EDI
physicalRuntime_0047e5bf:
    MOV dword ptr [ESP + 0x3b4],EAX
physicalRuntime_0047e5c6:
    MOV dword ptr [ESP + 0x3b8],ESI
physicalRuntime_0047e5cd:
    FXCH ST(2)
physicalRuntime_0047e5cf:
    FMUL dword ptr [ESP + 0x500]
physicalRuntime_0047e5d6:
    MOV ESI,dword ptr [ESP + 0x100]
physicalRuntime_0047e5dd:
    FADD dword ptr [ESP + 0x524]
physicalRuntime_0047e5e4:
    FXCH ST(1)
physicalRuntime_0047e5e6:
    FMUL dword ptr [ESP + 0x50c]
physicalRuntime_0047e5ed:
    FADDP ST(1), ST(0)
physicalRuntime_0047e5ef:
    FXCH ST(1)
physicalRuntime_0047e5f1:
    FMUL dword ptr [ESP + 0x518]
physicalRuntime_0047e5f8:
    FADDP ST(1), ST(0)
physicalRuntime_0047e5fa:
    FST dword ptr [ESP + 0x350]
physicalRuntime_0047e601:
    FLD dword ptr [ESP + 0x504]
physicalRuntime_0047e608:
    FMUL dword ptr [ESP + 0x3b0]
physicalRuntime_0047e60f:
    FADD dword ptr [ESP + 0x528]
physicalRuntime_0047e616:
    FLD dword ptr [ESP + 0x510]
physicalRuntime_0047e61d:
    FMUL dword ptr [ESP + 0x3b4]
physicalRuntime_0047e624:
    FADDP ST(1), ST(0)
physicalRuntime_0047e626:
    FLD dword ptr [ESP + 0x51c]
physicalRuntime_0047e62d:
    FMUL dword ptr [ESP + 0x3b8]
physicalRuntime_0047e634:
    FADDP ST(1), ST(0)
physicalRuntime_0047e636:
    FSTP dword ptr [ESP + 0x354]
physicalRuntime_0047e63d:
    FLD dword ptr [ESP + 0x508]
physicalRuntime_0047e644:
    FMUL dword ptr [ESP + 0x3b0]
physicalRuntime_0047e64b:
    FADD dword ptr [ESP + 0x52c]
physicalRuntime_0047e652:
    FLD dword ptr [ESP + 0x514]
physicalRuntime_0047e659:
    FMUL dword ptr [ESP + 0x3b4]
physicalRuntime_0047e660:
    FADDP ST(1), ST(0)
physicalRuntime_0047e662:
    FLD dword ptr [ESP + 0x520]
physicalRuntime_0047e669:
    FMUL dword ptr [ESP + 0x3b8]
physicalRuntime_0047e670:
    FADDP ST(1), ST(0)
physicalRuntime_0047e672:
    FSTP dword ptr [ESP + 0x358]
physicalRuntime_0047e679:
    FLD dword ptr [ESP + 0x2a8]
physicalRuntime_0047e680:
    FCOM ST(1)
physicalRuntime_0047e682:
    FNSTSW AX
physicalRuntime_0047e684:
    SAHF
physicalRuntime_0047e685:
    FXCH ST(1)
physicalRuntime_0047e687:
    JBE physicalRuntime_0047e68b
physicalRuntime_0047e689:
    FST ST(1)
physicalRuntime_0047e68b:
    FXCH ST(1)
physicalRuntime_0047e68d:
    FSTP dword ptr [ESP + 0x2a8]
physicalRuntime_0047e694:
    FLD dword ptr [ESP + 0x2b4]
physicalRuntime_0047e69b:
    FCOM ST(1)
physicalRuntime_0047e69d:
    FNSTSW AX
physicalRuntime_0047e69f:
    SAHF
physicalRuntime_0047e6a0:
    JC physicalRuntime_0047e6a4
physicalRuntime_0047e6a2:
    FST ST(1)
physicalRuntime_0047e6a4:
    FSTP ST(0)
physicalRuntime_0047e6a6:
    FST dword ptr [ESP + 0x2b4]
physicalRuntime_0047e6ad:
    FLD dword ptr [ESP + 0x354]
physicalRuntime_0047e6b4:
    FLD dword ptr [ESP + 0x2ac]
physicalRuntime_0047e6bb:
    FCOM ST(1)
physicalRuntime_0047e6bd:
    FNSTSW AX
physicalRuntime_0047e6bf:
    SAHF
physicalRuntime_0047e6c0:
    FXCH ST(1)
physicalRuntime_0047e6c2:
    JBE physicalRuntime_0047e6c6
physicalRuntime_0047e6c4:
    FST ST(1)
physicalRuntime_0047e6c6:
    FXCH ST(1)
physicalRuntime_0047e6c8:
    FSTP dword ptr [ESP + 0x2ac]
physicalRuntime_0047e6cf:
    FLD dword ptr [ESP + 0x2b8]
physicalRuntime_0047e6d6:
    FCOM ST(1)
physicalRuntime_0047e6d8:
    FNSTSW AX
physicalRuntime_0047e6da:
    SAHF
physicalRuntime_0047e6db:
    JC physicalRuntime_0047e6df
physicalRuntime_0047e6dd:
    FST ST(1)
physicalRuntime_0047e6df:
    FSTP ST(0)
physicalRuntime_0047e6e1:
    FST dword ptr [ESP + 0x2b8]
physicalRuntime_0047e6e8:
    FLD dword ptr [ESP + 0x358]
physicalRuntime_0047e6ef:
    FLD dword ptr [ESP + 0x2b0]
physicalRuntime_0047e6f6:
    FCOM ST(1)
physicalRuntime_0047e6f8:
    FNSTSW AX
physicalRuntime_0047e6fa:
    SAHF
physicalRuntime_0047e6fb:
    FXCH ST(1)
physicalRuntime_0047e6fd:
    JBE physicalRuntime_0047e701
physicalRuntime_0047e6ff:
    FST ST(1)
physicalRuntime_0047e701:
    FXCH ST(1)
physicalRuntime_0047e703:
    FSTP dword ptr [ESP + 0x2b0]
physicalRuntime_0047e70a:
    FLD dword ptr [ESP + 0x2bc]
physicalRuntime_0047e711:
    FCOM ST(1)
physicalRuntime_0047e713:
    FNSTSW AX
physicalRuntime_0047e715:
    SAHF
physicalRuntime_0047e716:
    JC physicalRuntime_0047e71a
physicalRuntime_0047e718:
    FST ST(1)
physicalRuntime_0047e71a:
    FSTP ST(0)
physicalRuntime_0047e71c:
    MOV EAX,dword ptr [ESP + 0x7c]
physicalRuntime_0047e720:
    FST dword ptr [ESP + 0x2bc]
physicalRuntime_0047e727:
    MOV EDI,dword ptr [EAX + EDX*0x1 + 0xe8]
physicalRuntime_0047e72e:
    FLD dword ptr [EAX + EDX*0x1 + 0xe8]
physicalRuntime_0047e735:
    MOV EAX,dword ptr [ESI]
physicalRuntime_0047e737:
    MOV EDX,dword ptr [EBX + ECX*0x1 + 0xfc]
physicalRuntime_0047e73e:
    FLD dword ptr [ESI]
physicalRuntime_0047e740:
    FLD dword ptr [EBX + ECX*0x1 + 0xfc]
physicalRuntime_0047e747:
    MOV dword ptr [ESP + 0x3a4],EDI
physicalRuntime_0047e74e:
    MOV dword ptr [ESP + 0x3a8],EAX
physicalRuntime_0047e755:
    MOV dword ptr [ESP + 0x3ac],EDX
physicalRuntime_0047e75c:
    FXCH ST(2)
physicalRuntime_0047e75e:
    FMUL dword ptr [ESP + 0x500]
physicalRuntime_0047e765:
    FADD dword ptr [ESP + 0x524]
physicalRuntime_0047e76c:
    FXCH ST(1)
physicalRuntime_0047e76e:
    FMUL dword ptr [ESP + 0x50c]
physicalRuntime_0047e775:
    FADDP ST(1), ST(0)
physicalRuntime_0047e777:
    FXCH ST(1)
physicalRuntime_0047e779:
    FMUL dword ptr [ESP + 0x518]
physicalRuntime_0047e780:
    FADDP ST(1), ST(0)
physicalRuntime_0047e782:
    FST dword ptr [ESP + 0x344]
physicalRuntime_0047e789:
    FLD dword ptr [ESP + 0x504]
physicalRuntime_0047e790:
    FMUL dword ptr [ESP + 0x3a4]
physicalRuntime_0047e797:
    FADD dword ptr [ESP + 0x528]
physicalRuntime_0047e79e:
    FLD dword ptr [ESP + 0x510]
physicalRuntime_0047e7a5:
    FMUL dword ptr [ESP + 0x3a8]
physicalRuntime_0047e7ac:
    FADDP ST(1), ST(0)
physicalRuntime_0047e7ae:
    FLD dword ptr [ESP + 0x51c]
physicalRuntime_0047e7b5:
    FMUL dword ptr [ESP + 0x3ac]
physicalRuntime_0047e7bc:
    FADDP ST(1), ST(0)
physicalRuntime_0047e7be:
    FSTP dword ptr [ESP + 0x348]
physicalRuntime_0047e7c5:
    FLD dword ptr [ESP + 0x508]
physicalRuntime_0047e7cc:
    FMUL dword ptr [ESP + 0x3a4]
physicalRuntime_0047e7d3:
    FADD dword ptr [ESP + 0x52c]
physicalRuntime_0047e7da:
    FLD dword ptr [ESP + 0x514]
physicalRuntime_0047e7e1:
    FMUL dword ptr [ESP + 0x3a8]
physicalRuntime_0047e7e8:
    FADDP ST(1), ST(0)
physicalRuntime_0047e7ea:
    FLD dword ptr [ESP + 0x520]
physicalRuntime_0047e7f1:
    FMUL dword ptr [ESP + 0x3ac]
physicalRuntime_0047e7f8:
    FADDP ST(1), ST(0)
physicalRuntime_0047e7fa:
    FSTP dword ptr [ESP + 0x34c]
physicalRuntime_0047e801:
    FLD dword ptr [ESP + 0x2a8]
physicalRuntime_0047e808:
    FCOM ST(1)
physicalRuntime_0047e80a:
    FNSTSW AX
physicalRuntime_0047e80c:
    SAHF
physicalRuntime_0047e80d:
    FXCH ST(1)
physicalRuntime_0047e80f:
    FCOM ST(4)
physicalRuntime_0047e811:
    FNSTSW AX
physicalRuntime_0047e813:
    JBE physicalRuntime_0047e817
physicalRuntime_0047e815:
    FST ST(1)
physicalRuntime_0047e817:
    SAHF
physicalRuntime_0047e818:
    MOV EDX,dword ptr [ESP + 0x6c]
physicalRuntime_0047e81c:
    FXCH ST(1)
physicalRuntime_0047e81e:
    FSTP dword ptr [ESP + 0x2a8]
physicalRuntime_0047e825:
    FXCH ST(3)
physicalRuntime_0047e827:
    JA physicalRuntime_0047e82b
physicalRuntime_0047e829:
    FST ST(3)
physicalRuntime_0047e82b:
    FSTP ST(0)
physicalRuntime_0047e82d:
    FXCH ST(2)
physicalRuntime_0047e82f:
    FSTP dword ptr [ESP + 0x2b4]
physicalRuntime_0047e836:
    ADD ESI,0xc
physicalRuntime_0047e839:
    FLD dword ptr [ESP + 0x348]
physicalRuntime_0047e840:
    FLD dword ptr [ESP + 0x2ac]
physicalRuntime_0047e847:
    FCOM ST(1)
physicalRuntime_0047e849:
    FNSTSW AX
physicalRuntime_0047e84b:
    SAHF
physicalRuntime_0047e84c:
    FXCH ST(1)
physicalRuntime_0047e84e:
    FCOM ST(2)
physicalRuntime_0047e850:
    FNSTSW AX
physicalRuntime_0047e852:
    JBE physicalRuntime_0047e856
physicalRuntime_0047e854:
    FST ST(1)
physicalRuntime_0047e856:
    SAHF
physicalRuntime_0047e857:
    FXCH ST(1)
physicalRuntime_0047e859:
    FSTP dword ptr [ESP + 0x2ac]
physicalRuntime_0047e860:
    FXCH ST(1)
physicalRuntime_0047e862:
    JA physicalRuntime_0047e866
physicalRuntime_0047e864:
    FST ST(1)
physicalRuntime_0047e866:
    FSTP ST(0)
physicalRuntime_0047e868:
    FSTP dword ptr [ESP + 0x2b8]
physicalRuntime_0047e86f:
    FLD dword ptr [ESP + 0x34c]
physicalRuntime_0047e876:
    FLD dword ptr [ESP + 0x2b0]
physicalRuntime_0047e87d:
    FCOM ST(1)
physicalRuntime_0047e87f:
    FNSTSW AX
physicalRuntime_0047e881:
    SAHF
physicalRuntime_0047e882:
    FXCH ST(1)
physicalRuntime_0047e884:
    JBE physicalRuntime_0047e888
physicalRuntime_0047e886:
    FST ST(1)
physicalRuntime_0047e888:
    FCOM ST(2)
physicalRuntime_0047e88a:
    FNSTSW AX
physicalRuntime_0047e88c:
    SAHF
physicalRuntime_0047e88d:
    FXCH ST(1)
physicalRuntime_0047e88f:
    FSTP dword ptr [ESP + 0x2b0]
physicalRuntime_0047e896:
    FXCH ST(1)
physicalRuntime_0047e898:
    JA physicalRuntime_0047e89c
physicalRuntime_0047e89a:
    FST ST(1)
physicalRuntime_0047e89c:
    FSTP ST(0)
physicalRuntime_0047e89e:
    FSTP dword ptr [ESP + 0x2bc]
physicalRuntime_0047e8a5:
    CMP EDX,ESI
physicalRuntime_0047e8a7:
    JA physicalRuntime_0047e581
physicalRuntime_0047e8ad:
    MOV EAX,dword ptr [ESP + 0x7c]
physicalRuntime_0047e8b1:
    MOV ECX,dword ptr [ESP + 0x70]
physicalRuntime_0047e8b5:
    ADD EAX,0xc
physicalRuntime_0047e8b8:
    CMP EAX,0x18
physicalRuntime_0047e8bb:
    JL physicalRuntime_0047e56d
physicalRuntime_0047e8c1:
    MOV ESI,EBX
physicalRuntime_0047e8c3:
    MOV EDI,dword ptr [ESP + 0x38]
physicalRuntime_0047e8c7:
    MOV EBX,dword ptr [ESP + 0x48]
physicalRuntime_0047e8cb:
    MOV ECX,dword ptr [EBX + 0x234]
physicalRuntime_0047e8d1:
    LEA EDX,[ESP + 0x2a8]
physicalRuntime_0047e8d8:
    CALL Native00467b3c
physicalRuntime_0047e8dd:
    LEA EBX,[ESP + 0x500]
physicalRuntime_0047e8e4:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_0047e8e8:
    PUSH dword ptr [EDX + 0x108]
physicalRuntime_0047e8ee:
    PUSH EBX
physicalRuntime_0047e8ef:
    MOV ECX,dword ptr [ESP + 0x78]
physicalRuntime_0047e8f3:
    CALL Native0046f868
physicalRuntime_0047e8f8:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_0047e8fc:
    MOV ECX,dword ptr [EDX + 0x1f0]
physicalRuntime_0047e902:
    MOV dword ptr [ESP + 0xec],ECX
physicalRuntime_0047e909:
    ADD ESI,0x1a8
physicalRuntime_0047e90f:
    MOV EDX,dword ptr [ESP + 0x4c]
physicalRuntime_0047e913:
    INC EDX
physicalRuntime_0047e914:
    MOV dword ptr [ESP + 0x4c],EDX
physicalRuntime_0047e918:
    MOV ECX,dword ptr [ESP + 0xec]
physicalRuntime_0047e91f:
    CMP EDX,ECX
physicalRuntime_0047e921:
    JL physicalRuntime_0047b3d3
physicalRuntime_0047e927:
    MOV dword ptr [ESP + 0x38],EDI
physicalRuntime_0047e92b:
    MOV EDI,dword ptr [ESP + 0x44]
physicalRuntime_0047e92f:
    MOV EBX,dword ptr [ESP + 0x18]
physicalRuntime_0047e933:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931254]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0047e939:
    INC EDI
physicalRuntime_0047e93a:
    CMP EDI,EDX
physicalRuntime_0047e93c:
    JL physicalRuntime_0047ae5e
physicalRuntime_0047e942:
    MOV ESI,dword ptr [ESP + 0x40]
physicalRuntime_0047e946:
    MOV EDI,dword ptr [ESP + 0x38]
physicalRuntime_0047e94a:
    MOV EBX,dword ptr [ESP + 0x1c]
physicalRuntime_0047e94e:
    FLD dword ptr [ESI + 0xc]
physicalRuntime_0047e951:
    FST dword ptr [ESP + 0xd4]
physicalRuntime_0047e958:
    FLD dword ptr [ESI]
physicalRuntime_0047e95a:
    FSUB ST(1), ST(0)
physicalRuntime_0047e95c:
    FLD dword ptr [ESI + 0x10]
physicalRuntime_0047e95f:
    FLD ST(0)
physicalRuntime_0047e961:
    FXCH ST(3)
physicalRuntime_0047e963:
    FMUL st(0), ST(0)
physicalRuntime_0047e965:
    FLD dword ptr [ESI + 0x4]
physicalRuntime_0047e968:
    FSUB ST(4), ST(0)
physicalRuntime_0047e96a:
    FXCH ST(4)
physicalRuntime_0047e96c:
    FMUL st(0), ST(0)
physicalRuntime_0047e96e:
    FLD dword ptr [ESI + 0x14]
physicalRuntime_0047e971:
    FLD ST(0)
physicalRuntime_0047e973:
    FXCH ST(2)
physicalRuntime_0047e975:
    FADDP ST(3), ST(0)
physicalRuntime_0047e977:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_0047e97a:
    FSUB ST(2), ST(0)
physicalRuntime_0047e97c:
    FXCH ST(2)
physicalRuntime_0047e97e:
    FMUL st(0), ST(0)
physicalRuntime_0047e980:
    FADDP ST(3), ST(0)
physicalRuntime_0047e982:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a74c]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_0047e988:
    FLD ST(0)
physicalRuntime_0047e98a:
    FMUL st(0), ST(0)
physicalRuntime_0047e98c:
    FMUL dword ptr [physicalRuntimeConstant008faad8]
physicalRuntime_0047e992:
    FCOMP ST(4)
physicalRuntime_0047e994:
    FXCH ST(3)
physicalRuntime_0047e996:
    FSTP ST(0)
physicalRuntime_0047e998:
    FNSTSW AX
physicalRuntime_0047e99a:
    SAHF
physicalRuntime_0047e99b:
    JNC physicalRuntime_0047ee8a
physicalRuntime_0047e9a1:
    FSTP ST(0)
physicalRuntime_0047e9a3:
    FSTP ST(2)
physicalRuntime_0047e9a5:
    FSTP ST(1)
physicalRuntime_0047e9a7:
    FSTP ST(2)
physicalRuntime_0047e9a9:
    FSTP ST(0)
physicalRuntime_0047e9ab:
    MOV EDX,0x7f7fffff
physicalRuntime_0047e9b0:
    MOV EAX,0xff7fffff
physicalRuntime_0047e9b5:
    MOV dword ptr [ESP + 0x65c],EDX
physicalRuntime_0047e9bc:
    MOV dword ptr [ESP + 0x660],EDX
physicalRuntime_0047e9c3:
    MOV dword ptr [ESP + 0x664],EDX
physicalRuntime_0047e9ca:
    MOV dword ptr [ESP + 0x7dc],0x7f7fffff
physicalRuntime_0047e9d5:
    MOV dword ptr [ESP + 0x7e0],0x7f7fffff
physicalRuntime_0047e9e0:
    MOV dword ptr [ESP + 0x7e4],0x7f7fffff
physicalRuntime_0047e9eb:
    MOV dword ptr [ESP + 0x650],EAX
physicalRuntime_0047e9f2:
    MOV dword ptr [ESP + 0x654],EAX
physicalRuntime_0047e9f9:
    MOV dword ptr [ESP + 0x658],EAX
physicalRuntime_0047ea00:
    MOV dword ptr [ESP + 0x7e8],0xff7fffff
physicalRuntime_0047ea0b:
    MOV dword ptr [ESP + 0x7ec],0xff7fffff
physicalRuntime_0047ea16:
    MOV dword ptr [ESP + 0x7f0],0xff7fffff
physicalRuntime_0047ea21:
    FLD dword ptr [ESI]
physicalRuntime_0047ea23:
    FCOMP dword ptr [ESI + 0xc]
physicalRuntime_0047ea26:
    FNSTSW AX
physicalRuntime_0047ea28:
    SAHF
physicalRuntime_0047ea29:
    JA physicalRuntime_0047ea41
physicalRuntime_0047ea2b:
    FLD dword ptr [ESI + 0x4]
physicalRuntime_0047ea2e:
    FCOMP dword ptr [ESI + 0x10]
physicalRuntime_0047ea31:
    FNSTSW AX
physicalRuntime_0047ea33:
    SAHF
physicalRuntime_0047ea34:
    JA physicalRuntime_0047ea41
physicalRuntime_0047ea36:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_0047ea39:
    FCOMP dword ptr [ESI + 0x14]
physicalRuntime_0047ea3c:
    FNSTSW AX
physicalRuntime_0047ea3e:
    SAHF
physicalRuntime_0047ea3f:
    JBE physicalRuntime_0047ea48
physicalRuntime_0047ea41:
    MOV EAX,0x1
physicalRuntime_0047ea46:
    JMP physicalRuntime_0047ea4a
physicalRuntime_0047ea48:
    XOR EAX,EAX
physicalRuntime_0047ea4a:
    TEST EAX,EAX
physicalRuntime_0047ea4c:
    JNZ physicalRuntime_0047ed67
physicalRuntime_0047ea52:
    XOR EAX,EAX
physicalRuntime_0047ea54:
    LEA ECX,[ESI + 0x8]
physicalRuntime_0047ea57:
    LEA EDX,[ESI + 0x14]
physicalRuntime_0047ea5a:
    MOV dword ptr [ESP + 0x7c],EAX
physicalRuntime_0047ea5e:
    MOV EAX,ESI
physicalRuntime_0047ea60:
    MOV dword ptr [ESP + 0x74],EDX
physicalRuntime_0047ea64:
    MOV dword ptr [ESP + 0x70],ECX
physicalRuntime_0047ea68:
    MOV dword ptr [ESP + 0x38],EDI
physicalRuntime_0047ea6c:
    MOV ECX,dword ptr [ESP + 0x7c]
physicalRuntime_0047ea70:
    MOV dword ptr [ESP + 0x1c],EBX
physicalRuntime_0047ea74:
    LEA EBX,[ESI + 0x4]
physicalRuntime_0047ea77:
    LEA EDX,[ESI + 0x1c]
physicalRuntime_0047ea7a:
    MOV dword ptr [ESP + 0x78],EDX
physicalRuntime_0047ea7e:
    MOV dword ptr [ESP + 0x6c],EAX
physicalRuntime_0047ea82:
    MOV dword ptr [ESP + 0x7c],ECX
physicalRuntime_0047ea86:
    MOV dword ptr [ESP + 0x40],ESI
physicalRuntime_0047ea8a:
    MOV dword ptr [ESP + 0x100],EBX
physicalRuntime_0047ea91:
    MOV ESI,dword ptr [ESP + 0x6c]
physicalRuntime_0047ea95:
    MOV EDX,dword ptr [ESI]
physicalRuntime_0047ea97:
    FLD dword ptr [ESI]
physicalRuntime_0047ea99:
    MOV ECX,dword ptr [EBX]
physicalRuntime_0047ea9b:
    MOV EAX,dword ptr [ESP + 0x70]
physicalRuntime_0047ea9f:
    FLD dword ptr [EBX]
physicalRuntime_0047eaa1:
    MOV EDI,dword ptr [EAX]
physicalRuntime_0047eaa3:
    FLD dword ptr [EAX]
physicalRuntime_0047eaa5:
    MOV dword ptr [ESP + 0x874],EDX
physicalRuntime_0047eaac:
    MOV dword ptr [ESP + 0x878],ECX
physicalRuntime_0047eab3:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_0047eab7:
    MOV ECX,dword ptr [ESP + 0x38]
physicalRuntime_0047eabb:
    MOV dword ptr [ESP + 0x87c],EDI
physicalRuntime_0047eac2:
    FXCH ST(2)
physicalRuntime_0047eac4:
    FMUL dword ptr [ECX + EDX*0x8 + 0x40]
physicalRuntime_0047eac8:
    FADD dword ptr [ECX + EDX*0x8 + 0x64]
physicalRuntime_0047eacc:
    FXCH ST(1)
physicalRuntime_0047eace:
    FMUL dword ptr [ECX + EDX*0x8 + 0x4c]
physicalRuntime_0047ead2:
    FADDP ST(1), ST(0)
physicalRuntime_0047ead4:
    FXCH ST(1)
physicalRuntime_0047ead6:
    FMUL dword ptr [ECX + EDX*0x8 + 0x58]
physicalRuntime_0047eada:
    FADDP ST(1), ST(0)
physicalRuntime_0047eadc:
    FST dword ptr [ESP + 0x818]
physicalRuntime_0047eae3:
    FLD dword ptr [ECX + EDX*0x8 + 0x44]
physicalRuntime_0047eae7:
    FMUL dword ptr [ESP + 0x874]
physicalRuntime_0047eaee:
    FADD dword ptr [ECX + EDX*0x8 + 0x68]
physicalRuntime_0047eaf2:
    FLD dword ptr [ECX + EDX*0x8 + 0x50]
physicalRuntime_0047eaf6:
    FMUL dword ptr [ESP + 0x878]
physicalRuntime_0047eafd:
    FADDP ST(1), ST(0)
physicalRuntime_0047eaff:
    FLD dword ptr [ECX + EDX*0x8 + 0x5c]
physicalRuntime_0047eb03:
    FMUL dword ptr [ESP + 0x87c]
physicalRuntime_0047eb0a:
    FADDP ST(1), ST(0)
physicalRuntime_0047eb0c:
    FSTP dword ptr [ESP + 0x81c]
physicalRuntime_0047eb13:
    FLD dword ptr [ECX + EDX*0x8 + 0x48]
physicalRuntime_0047eb17:
    FMUL dword ptr [ESP + 0x874]
physicalRuntime_0047eb1e:
    FADD dword ptr [ECX + EDX*0x8 + 0x6c]
physicalRuntime_0047eb22:
    FLD dword ptr [ECX + EDX*0x8 + 0x54]
physicalRuntime_0047eb26:
    FMUL dword ptr [ESP + 0x878]
physicalRuntime_0047eb2d:
    FADDP ST(1), ST(0)
physicalRuntime_0047eb2f:
    FLD dword ptr [ECX + EDX*0x8 + 0x60]
physicalRuntime_0047eb33:
    FMUL dword ptr [ESP + 0x87c]
physicalRuntime_0047eb3a:
    FADDP ST(1), ST(0)
physicalRuntime_0047eb3c:
    FSTP dword ptr [ESP + 0x820]
physicalRuntime_0047eb43:
    FLD dword ptr [ESP + 0x7dc]
physicalRuntime_0047eb4a:
    FCOM ST(1)
physicalRuntime_0047eb4c:
    FNSTSW AX
physicalRuntime_0047eb4e:
    SAHF
physicalRuntime_0047eb4f:
    FXCH ST(1)
physicalRuntime_0047eb51:
    JBE physicalRuntime_0047eb55
physicalRuntime_0047eb53:
    FST ST(1)
physicalRuntime_0047eb55:
    FXCH ST(1)
physicalRuntime_0047eb57:
    FSTP dword ptr [ESP + 0x7dc]
physicalRuntime_0047eb5e:
    FLD dword ptr [ESP + 0x7e8]
physicalRuntime_0047eb65:
    FCOM ST(1)
physicalRuntime_0047eb67:
    FNSTSW AX
physicalRuntime_0047eb69:
    SAHF
physicalRuntime_0047eb6a:
    JC physicalRuntime_0047eb6e
physicalRuntime_0047eb6c:
    FST ST(1)
physicalRuntime_0047eb6e:
    FSTP ST(0)
physicalRuntime_0047eb70:
    FST dword ptr [ESP + 0x7e8]
physicalRuntime_0047eb77:
    FLD dword ptr [ESP + 0x81c]
physicalRuntime_0047eb7e:
    FLD dword ptr [ESP + 0x7e0]
physicalRuntime_0047eb85:
    FCOM ST(1)
physicalRuntime_0047eb87:
    FNSTSW AX
physicalRuntime_0047eb89:
    SAHF
physicalRuntime_0047eb8a:
    FXCH ST(1)
physicalRuntime_0047eb8c:
    JBE physicalRuntime_0047eb90
physicalRuntime_0047eb8e:
    FST ST(1)
physicalRuntime_0047eb90:
    FXCH ST(1)
physicalRuntime_0047eb92:
    FSTP dword ptr [ESP + 0x7e0]
physicalRuntime_0047eb99:
    FLD dword ptr [ESP + 0x7ec]
physicalRuntime_0047eba0:
    FCOM ST(1)
physicalRuntime_0047eba2:
    FNSTSW AX
physicalRuntime_0047eba4:
    SAHF
physicalRuntime_0047eba5:
    JC physicalRuntime_0047eba9
physicalRuntime_0047eba7:
    FST ST(1)
physicalRuntime_0047eba9:
    FSTP ST(0)
physicalRuntime_0047ebab:
    FST dword ptr [ESP + 0x7ec]
physicalRuntime_0047ebb2:
    FLD dword ptr [ESP + 0x820]
physicalRuntime_0047ebb9:
    FLD dword ptr [ESP + 0x7e4]
physicalRuntime_0047ebc0:
    FCOM ST(1)
physicalRuntime_0047ebc2:
    FNSTSW AX
physicalRuntime_0047ebc4:
    SAHF
physicalRuntime_0047ebc5:
    FXCH ST(1)
physicalRuntime_0047ebc7:
    JBE physicalRuntime_0047ebcb
physicalRuntime_0047ebc9:
    FST ST(1)
physicalRuntime_0047ebcb:
    FXCH ST(1)
physicalRuntime_0047ebcd:
    FSTP dword ptr [ESP + 0x7e4]
physicalRuntime_0047ebd4:
    FLD dword ptr [ESP + 0x7f0]
physicalRuntime_0047ebdb:
    FCOM ST(1)
physicalRuntime_0047ebdd:
    FNSTSW AX
physicalRuntime_0047ebdf:
    SAHF
physicalRuntime_0047ebe0:
    JC physicalRuntime_0047ebe4
physicalRuntime_0047ebe2:
    FST ST(1)
physicalRuntime_0047ebe4:
    FSTP ST(0)
physicalRuntime_0047ebe6:
    FST dword ptr [ESP + 0x7f0]
physicalRuntime_0047ebed:
    MOV EDI,dword ptr [ESI]
physicalRuntime_0047ebef:
    FLD dword ptr [ESI]
physicalRuntime_0047ebf1:
    MOV ESI,dword ptr [EBX]
physicalRuntime_0047ebf3:
    FLD dword ptr [EBX]
physicalRuntime_0047ebf5:
    MOV EBX,dword ptr [ESP + 0x74]
physicalRuntime_0047ebf9:
    MOV EAX,dword ptr [EBX]
physicalRuntime_0047ebfb:
    FLD dword ptr [EBX]
physicalRuntime_0047ebfd:
    MOV EBX,dword ptr [ESP + 0x100]
physicalRuntime_0047ec04:
    MOV dword ptr [ESP + 0x868],EDI
physicalRuntime_0047ec0b:
    MOV dword ptr [ESP + 0x86c],ESI
physicalRuntime_0047ec12:
    MOV dword ptr [ESP + 0x870],EAX
physicalRuntime_0047ec19:
    FXCH ST(2)
physicalRuntime_0047ec1b:
    FMUL dword ptr [ECX + EDX*0x8 + 0x40]
physicalRuntime_0047ec1f:
    FADD dword ptr [ECX + EDX*0x8 + 0x64]
physicalRuntime_0047ec23:
    FXCH ST(1)
physicalRuntime_0047ec25:
    FMUL dword ptr [ECX + EDX*0x8 + 0x4c]
physicalRuntime_0047ec29:
    FADDP ST(1), ST(0)
physicalRuntime_0047ec2b:
    FXCH ST(1)
physicalRuntime_0047ec2d:
    FMUL dword ptr [ECX + EDX*0x8 + 0x58]
physicalRuntime_0047ec31:
    FADDP ST(1), ST(0)
physicalRuntime_0047ec33:
    FST dword ptr [ESP + 0x80c]
physicalRuntime_0047ec3a:
    FLD dword ptr [ECX + EDX*0x8 + 0x44]
physicalRuntime_0047ec3e:
    FMUL dword ptr [ESP + 0x868]
physicalRuntime_0047ec45:
    FADD dword ptr [ECX + EDX*0x8 + 0x68]
physicalRuntime_0047ec49:
    FLD dword ptr [ECX + EDX*0x8 + 0x50]
physicalRuntime_0047ec4d:
    FMUL dword ptr [ESP + 0x86c]
physicalRuntime_0047ec54:
    FADDP ST(1), ST(0)
physicalRuntime_0047ec56:
    FLD dword ptr [ECX + EDX*0x8 + 0x5c]
physicalRuntime_0047ec5a:
    FMUL dword ptr [ESP + 0x870]
physicalRuntime_0047ec61:
    FADDP ST(1), ST(0)
physicalRuntime_0047ec63:
    FSTP dword ptr [ESP + 0x810]
physicalRuntime_0047ec6a:
    FLD dword ptr [ECX + EDX*0x8 + 0x48]
physicalRuntime_0047ec6e:
    FMUL dword ptr [ESP + 0x868]
physicalRuntime_0047ec75:
    FADD dword ptr [ECX + EDX*0x8 + 0x6c]
physicalRuntime_0047ec79:
    FLD dword ptr [ECX + EDX*0x8 + 0x54]
physicalRuntime_0047ec7d:
    FMUL dword ptr [ESP + 0x86c]
physicalRuntime_0047ec84:
    FADDP ST(1), ST(0)
physicalRuntime_0047ec86:
    FLD dword ptr [ECX + EDX*0x8 + 0x60]
physicalRuntime_0047ec8a:
    FMUL dword ptr [ESP + 0x870]
physicalRuntime_0047ec91:
    FADDP ST(1), ST(0)
physicalRuntime_0047ec93:
    FSTP dword ptr [ESP + 0x814]
physicalRuntime_0047ec9a:
    FLD dword ptr [ESP + 0x7dc]
physicalRuntime_0047eca1:
    FCOM ST(1)
physicalRuntime_0047eca3:
    FNSTSW AX
physicalRuntime_0047eca5:
    SAHF
physicalRuntime_0047eca6:
    FXCH ST(1)
physicalRuntime_0047eca8:
    FCOM ST(4)
physicalRuntime_0047ecaa:
    FNSTSW AX
physicalRuntime_0047ecac:
    JBE physicalRuntime_0047ecb0
physicalRuntime_0047ecae:
    FST ST(1)
physicalRuntime_0047ecb0:
    SAHF
physicalRuntime_0047ecb1:
    MOV EDX,dword ptr [ESP + 0x78]
physicalRuntime_0047ecb5:
    FXCH ST(1)
physicalRuntime_0047ecb7:
    FSTP dword ptr [ESP + 0x7dc]
physicalRuntime_0047ecbe:
    FXCH ST(3)
physicalRuntime_0047ecc0:
    JA physicalRuntime_0047ecc4
physicalRuntime_0047ecc2:
    FST ST(3)
physicalRuntime_0047ecc4:
    FSTP ST(0)
physicalRuntime_0047ecc6:
    FXCH ST(2)
physicalRuntime_0047ecc8:
    FSTP dword ptr [ESP + 0x7e8]
physicalRuntime_0047eccf:
    ADD EBX,0xc
physicalRuntime_0047ecd2:
    FLD dword ptr [ESP + 0x810]
physicalRuntime_0047ecd9:
    FLD dword ptr [ESP + 0x7e0]
physicalRuntime_0047ece0:
    FCOM ST(1)
physicalRuntime_0047ece2:
    FNSTSW AX
physicalRuntime_0047ece4:
    SAHF
physicalRuntime_0047ece5:
    FXCH ST(1)
physicalRuntime_0047ece7:
    FCOM ST(2)
physicalRuntime_0047ece9:
    FNSTSW AX
physicalRuntime_0047eceb:
    JBE physicalRuntime_0047ecef
physicalRuntime_0047eced:
    FST ST(1)
physicalRuntime_0047ecef:
    SAHF
physicalRuntime_0047ecf0:
    FXCH ST(1)
physicalRuntime_0047ecf2:
    FSTP dword ptr [ESP + 0x7e0]
physicalRuntime_0047ecf9:
    FXCH ST(1)
physicalRuntime_0047ecfb:
    JA physicalRuntime_0047ecff
physicalRuntime_0047ecfd:
    FST ST(1)
physicalRuntime_0047ecff:
    FSTP ST(0)
physicalRuntime_0047ed01:
    FSTP dword ptr [ESP + 0x7ec]
physicalRuntime_0047ed08:
    FLD dword ptr [ESP + 0x814]
physicalRuntime_0047ed0f:
    FLD dword ptr [ESP + 0x7e4]
physicalRuntime_0047ed16:
    FCOM ST(1)
physicalRuntime_0047ed18:
    FNSTSW AX
physicalRuntime_0047ed1a:
    SAHF
physicalRuntime_0047ed1b:
    FXCH ST(1)
physicalRuntime_0047ed1d:
    JBE physicalRuntime_0047ed21
physicalRuntime_0047ed1f:
    FST ST(1)
physicalRuntime_0047ed21:
    FCOM ST(2)
physicalRuntime_0047ed23:
    FNSTSW AX
physicalRuntime_0047ed25:
    SAHF
physicalRuntime_0047ed26:
    FXCH ST(1)
physicalRuntime_0047ed28:
    FSTP dword ptr [ESP + 0x7e4]
physicalRuntime_0047ed2f:
    FXCH ST(1)
physicalRuntime_0047ed31:
    JA physicalRuntime_0047ed35
physicalRuntime_0047ed33:
    FST ST(1)
physicalRuntime_0047ed35:
    FSTP ST(0)
physicalRuntime_0047ed37:
    FSTP dword ptr [ESP + 0x7f0]
physicalRuntime_0047ed3e:
    CMP EDX,EBX
physicalRuntime_0047ed40:
    JA physicalRuntime_0047ea8a
physicalRuntime_0047ed46:
    MOV EAX,dword ptr [ESP + 0x6c]
physicalRuntime_0047ed4a:
    MOV ECX,dword ptr [ESP + 0x7c]
physicalRuntime_0047ed4e:
    MOV ESI,dword ptr [ESP + 0x40]
physicalRuntime_0047ed52:
    ADD EAX,0xc
physicalRuntime_0047ed55:
    INC ECX
physicalRuntime_0047ed56:
    CMP ECX,0x2
physicalRuntime_0047ed59:
    JL physicalRuntime_0047ea74
physicalRuntime_0047ed5f:
    MOV EDI,dword ptr [ESP + 0x38]
physicalRuntime_0047ed63:
    MOV EBX,dword ptr [ESP + 0x1c]
physicalRuntime_0047ed67:
    FLD dword ptr [ESP + 0x7dc]
physicalRuntime_0047ed6e:
    FDIV st(0), ST(1)
physicalRuntime_0047ed70:
    FNSTCW word ptr [ESP]
physicalRuntime_0047ed73:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_0047ed77:
    AND EAX,0xfffff3ff
physicalRuntime_0047ed7c:
    OR EAX,0x400
physicalRuntime_0047ed81:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0047ed85:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_0047ed89:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_0047ed8d:
    FLDCW word ptr [ESP]
physicalRuntime_0047ed90:
    MOV ECX,dword ptr [ESP + 0x10]
physicalRuntime_0047ed94:
    FLD dword ptr [ESP + 0x7e0]
physicalRuntime_0047ed9b:
    FDIV st(0), ST(1)
physicalRuntime_0047ed9d:
    FNSTCW word ptr [ESP]
physicalRuntime_0047eda0:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_0047eda4:
    AND EAX,0xfffff3ff
physicalRuntime_0047eda9:
    OR EAX,0x400
physicalRuntime_0047edae:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0047edb2:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_0047edb6:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_0047edba:
    FLDCW word ptr [ESP]
physicalRuntime_0047edbd:
    MOV EDX,dword ptr [ESP + 0x10]
physicalRuntime_0047edc1:
    MOV dword ptr [ESP + 0x78],EDX
physicalRuntime_0047edc5:
    FLD dword ptr [ESP + 0x7e4]
physicalRuntime_0047edcc:
    FDIV st(0), ST(1)
physicalRuntime_0047edce:
    FNSTCW word ptr [ESP]
physicalRuntime_0047edd1:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_0047edd5:
    AND EAX,0xfffff3ff
physicalRuntime_0047edda:
    OR EAX,0x400
physicalRuntime_0047eddf:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0047ede3:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_0047ede7:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_0047edeb:
    FLDCW word ptr [ESP]
physicalRuntime_0047edee:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_0047edf2:
    MOV dword ptr [ESP + 0x74],EAX
physicalRuntime_0047edf6:
    FLD dword ptr [ESP + 0x7e8]
physicalRuntime_0047edfd:
    FDIV st(0), ST(1)
physicalRuntime_0047edff:
    FNSTCW word ptr [ESP]
physicalRuntime_0047ee02:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_0047ee06:
    AND EAX,0xfffff3ff
physicalRuntime_0047ee0b:
    OR EAX,0x400
physicalRuntime_0047ee10:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0047ee14:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_0047ee18:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_0047ee1c:
    FLDCW word ptr [ESP]
physicalRuntime_0047ee1f:
    MOV EDX,dword ptr [ESP + 0x10]
physicalRuntime_0047ee23:
    FLD dword ptr [ESP + 0x7ec]
physicalRuntime_0047ee2a:
    FDIV st(0), ST(1)
physicalRuntime_0047ee2c:
    FNSTCW word ptr [ESP]
physicalRuntime_0047ee2f:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_0047ee33:
    AND EAX,0xfffff3ff
physicalRuntime_0047ee38:
    OR EAX,0x400
physicalRuntime_0047ee3d:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0047ee41:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_0047ee45:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_0047ee49:
    FLDCW word ptr [ESP]
physicalRuntime_0047ee4c:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_0047ee50:
    MOV dword ptr [ESP + 0x6c],EAX
physicalRuntime_0047ee54:
    FLD dword ptr [ESP + 0x7f0]
physicalRuntime_0047ee5b:
    FDIVRP ST(1), ST(0)
physicalRuntime_0047ee5d:
    FNSTCW word ptr [ESP]
physicalRuntime_0047ee60:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_0047ee64:
    AND EAX,0xfffff3ff
physicalRuntime_0047ee69:
    OR EAX,0x400
physicalRuntime_0047ee6e:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0047ee72:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_0047ee76:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_0047ee7a:
    FLDCW word ptr [ESP]
physicalRuntime_0047ee7d:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_0047ee81:
    MOV dword ptr [ESP + 0x60],EAX
physicalRuntime_0047ee85:
    JMP physicalRuntime_0047efdf
physicalRuntime_0047ee8a:
    FXCH ST(4)
physicalRuntime_0047ee8c:
    FADD dword ptr [ESP + 0xd4]
physicalRuntime_0047ee93:
    FXCH ST(3)
physicalRuntime_0047ee95:
    FADDP ST(5), ST(0)
physicalRuntime_0047ee97:
    FADDP ST(3), ST(0)
physicalRuntime_0047ee99:
    FLD dword ptr [physicalRuntimeConstant008faad0]
physicalRuntime_0047ee9f:
    FMUL ST(2), ST(0)
physicalRuntime_0047eea1:
    FMUL ST(4), ST(0)
physicalRuntime_0047eea3:
    FMULP ST(3), ST(0)
physicalRuntime_0047eea5:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_0047eea9:
    FXCH ST(1)
physicalRuntime_0047eeab:
    FST dword ptr [ESP + 0x788]
physicalRuntime_0047eeb2:
    FXCH ST(3)
physicalRuntime_0047eeb4:
    FST dword ptr [ESP + 0x78c]
physicalRuntime_0047eebb:
    FXCH ST(2)
physicalRuntime_0047eebd:
    FST dword ptr [ESP + 0x790]
physicalRuntime_0047eec4:
    FLD dword ptr [EDI + EDX*0x8 + 0x40]
physicalRuntime_0047eec8:
    FMULP ST(4), ST(0)
physicalRuntime_0047eeca:
    FLD dword ptr [EDI + EDX*0x8 + 0x4c]
physicalRuntime_0047eece:
    FMULP ST(3), ST(0)
physicalRuntime_0047eed0:
    FXCH ST(2)
physicalRuntime_0047eed2:
    FADDP ST(3), ST(0)
physicalRuntime_0047eed4:
    FLD dword ptr [EDI + EDX*0x8 + 0x58]
physicalRuntime_0047eed8:
    FMULP ST(2), ST(0)
physicalRuntime_0047eeda:
    FXCH ST(1)
physicalRuntime_0047eedc:
    FADDP ST(2), ST(0)
physicalRuntime_0047eede:
    FXCH ST(1)
physicalRuntime_0047eee0:
    FADD dword ptr [EDI + EDX*0x8 + 0x64]
physicalRuntime_0047eee4:
    FST dword ptr [ESP + 0x6bc]
physicalRuntime_0047eeeb:
    FLD dword ptr [EDI + EDX*0x8 + 0x44]
physicalRuntime_0047eeef:
    FXCH ST(1)
physicalRuntime_0047eef1:
    FDIV st(0), ST(2)
physicalRuntime_0047eef3:
    FXCH ST(1)
physicalRuntime_0047eef5:
    FMUL dword ptr [ESP + 0x788]
physicalRuntime_0047eefc:
    FLD dword ptr [EDI + EDX*0x8 + 0x50]
physicalRuntime_0047ef00:
    FMUL dword ptr [ESP + 0x78c]
physicalRuntime_0047ef07:
    FADDP ST(1), ST(0)
physicalRuntime_0047ef09:
    FLD dword ptr [EDI + EDX*0x8 + 0x5c]
physicalRuntime_0047ef0d:
    FMUL dword ptr [ESP + 0x790]
physicalRuntime_0047ef14:
    FADDP ST(1), ST(0)
physicalRuntime_0047ef16:
    FADD dword ptr [EDI + EDX*0x8 + 0x68]
physicalRuntime_0047ef1a:
    FST dword ptr [ESP + 0x6c0]
physicalRuntime_0047ef21:
    FDIV st(0), ST(2)
physicalRuntime_0047ef23:
    FLD dword ptr [EDI + EDX*0x8 + 0x48]
physicalRuntime_0047ef27:
    FMUL dword ptr [ESP + 0x788]
physicalRuntime_0047ef2e:
    FLD dword ptr [EDI + EDX*0x8 + 0x54]
physicalRuntime_0047ef32:
    FMUL dword ptr [ESP + 0x78c]
physicalRuntime_0047ef39:
    FADDP ST(1), ST(0)
physicalRuntime_0047ef3b:
    FLD dword ptr [EDI + EDX*0x8 + 0x60]
physicalRuntime_0047ef3f:
    FMUL dword ptr [ESP + 0x790]
physicalRuntime_0047ef46:
    FADDP ST(1), ST(0)
physicalRuntime_0047ef48:
    FADD dword ptr [EDI + EDX*0x8 + 0x6c]
physicalRuntime_0047ef4c:
    FST dword ptr [ESP + 0x6c4]
physicalRuntime_0047ef53:
    FXCH ST(2)
physicalRuntime_0047ef55:
    FNSTCW word ptr [ESP]
physicalRuntime_0047ef58:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_0047ef5c:
    AND EAX,0xfffff3ff
physicalRuntime_0047ef61:
    OR EAX,0x400
physicalRuntime_0047ef66:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0047ef6a:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_0047ef6e:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_0047ef72:
    FLDCW word ptr [ESP]
physicalRuntime_0047ef75:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_0047ef79:
    FXCH ST(2)
physicalRuntime_0047ef7b:
    FDIVP ST(1), ST(0)
physicalRuntime_0047ef7d:
    MOV dword ptr [ESP + 0x7c],EAX
physicalRuntime_0047ef81:
    MOV EDX,EAX
physicalRuntime_0047ef83:
    FXCH ST(1)
physicalRuntime_0047ef85:
    FNSTCW word ptr [ESP]
physicalRuntime_0047ef88:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_0047ef8c:
    AND EAX,0xfffff3ff
physicalRuntime_0047ef91:
    OR EAX,0x400
physicalRuntime_0047ef96:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0047ef9a:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_0047ef9e:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_0047efa2:
    FLDCW word ptr [ESP]
physicalRuntime_0047efa5:
    MOV ECX,dword ptr [ESP + 0x10]
physicalRuntime_0047efa9:
    MOV dword ptr [ESP + 0x78],ECX
physicalRuntime_0047efad:
    FNSTCW word ptr [ESP]
physicalRuntime_0047efb0:
    MOVZX EAX,word ptr [ESP]
physicalRuntime_0047efb4:
    AND EAX,0xfffff3ff
physicalRuntime_0047efb9:
    OR EAX,0x400
physicalRuntime_0047efbe:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0047efc2:
    FLDCW word ptr [ESP + 0x8]
physicalRuntime_0047efc6:
    FISTP dword ptr [ESP + 0x10]
physicalRuntime_0047efca:
    FLDCW word ptr [ESP]
physicalRuntime_0047efcd:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_0047efd1:
    MOV dword ptr [ESP + 0x74],EAX
physicalRuntime_0047efd5:
    MOV dword ptr [ESP + 0x6c],ECX
physicalRuntime_0047efd9:
    MOV ECX,EDX
physicalRuntime_0047efdb:
    MOV dword ptr [ESP + 0x60],EAX
physicalRuntime_0047efdf:
    CMP ECX,EDX
physicalRuntime_0047efe1:
    JG physicalRuntime_004825a9
physicalRuntime_0047efe7:
    LEA EAX,[ESI + 0xc]
physicalRuntime_0047efea:
    MOV dword ptr [ESP + 0xf4],EAX
physicalRuntime_0047eff1:
    LEA EAX,[ESI + 0x4]
physicalRuntime_0047eff4:
    MOV dword ptr [ESP + 0xf8],EAX
physicalRuntime_0047effb:
    LEA EAX,[ESI + 0x10]
physicalRuntime_0047effe:
    MOV dword ptr [ESP + 0xfc],EAX
physicalRuntime_0047f005:
    LEA EAX,[ESI + 0x8]
physicalRuntime_0047f008:
    MOV dword ptr [ESP + 0x100],EAX
physicalRuntime_0047f00f:
    LEA EAX,[ESI + 0x14]
physicalRuntime_0047f012:
    MOV dword ptr [ESP + 0xf0],EAX
physicalRuntime_0047f019:
    MOV dword ptr [ESP + 0x40],ESI
physicalRuntime_0047f01d:
    MOV ESI,dword ptr [ESP + 0x78]
physicalRuntime_0047f021:
    MOV dword ptr [ESP + 0x38],EDI
physicalRuntime_0047f025:
    MOV EDI,dword ptr [ESP + 0x60]
physicalRuntime_0047f029:
    MOV dword ptr [ESP + 0x1c],EBX
physicalRuntime_0047f02d:
    MOV EBX,ECX
physicalRuntime_0047f02f:
    MOV ECX,dword ptr [ESP + 0x6c]
physicalRuntime_0047f033:
    MOV EAX,ESI
physicalRuntime_0047f035:
    CMP ESI,ECX
physicalRuntime_0047f037:
    JG physicalRuntime_0048259c
physicalRuntime_0047f03d:
    MOV dword ptr [ESP + 0x70],EDX
physicalRuntime_0047f041:
    MOV EDX,dword ptr [ESP + 0x74]
physicalRuntime_0047f045:
    MOV ESI,EDX
physicalRuntime_0047f047:
    CMP EDX,EDI
physicalRuntime_0047f049:
    JG physicalRuntime_0048258b
physicalRuntime_0047f04f:
    MOV dword ptr [ESP + 0x5c],EAX
physicalRuntime_0047f053:
    PUSH ESI
physicalRuntime_0047f054:
    MOV EAX,dword ptr [ESP + 0x60]
physicalRuntime_0047f058:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931224]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0047f05d:
    PUSH EAX
physicalRuntime_0047f05e:
    PUSH EBX
physicalRuntime_0047f05f:
    CALL Native00482b1c
physicalRuntime_0047f064:
    MOV ECX,EAX
physicalRuntime_0047f066:
    TEST ECX,ECX
physicalRuntime_0047f068:
    JZ physicalRuntime_00482576
physicalRuntime_0047f06e:
    XOR EAX,EAX
physicalRuntime_0047f070:
    MOV EDX,dword ptr [ECX + 0x4]
physicalRuntime_0047f073:
    TEST EDX,EDX
physicalRuntime_0047f075:
    JLE physicalRuntime_00482576
physicalRuntime_0047f07b:
    MOV dword ptr [ESP + 0x54],ECX
physicalRuntime_0047f07f:
    MOV dword ptr [ESP + 0x58],ESI
physicalRuntime_0047f083:
    MOV dword ptr [ESP + 0x7c],EBX
physicalRuntime_0047f087:
    MOV ESI,EAX
physicalRuntime_0047f089:
    MOV ECX,dword ptr [ESP + 0x54]
physicalRuntime_0047f08d:
    MOV EBX,dword ptr [ECX + 0x8]
physicalRuntime_0047f090:
    MOV EBX,dword ptr [EBX + ESI*0x4]
physicalRuntime_0047f093:
    TEST EBX,EBX
physicalRuntime_0047f095:
    JZ physicalRuntime_00482561
physicalRuntime_0047f09b:
    XOR EDI,EDI
physicalRuntime_0047f09d:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_0047f0a1:
    TEST EAX,EAX
physicalRuntime_0047f0a3:
    JZ physicalRuntime_0047f0b5
physicalRuntime_0047f0a5:
    TEST dword ptr [EBX + 0x250],0x4000
physicalRuntime_0047f0af:
    JNZ physicalRuntime_00482561
physicalRuntime_0047f0b5:
    MOV EAX,dword ptr [EBX + 0x104]
physicalRuntime_0047f0bb:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a754]
    CMP EAX,dword ptr [EDX]
    POP EDX
physicalRuntime_0047f0c1:
    JZ physicalRuntime_00482561
physicalRuntime_0047f0c7:
    MOV ECX,EBX
physicalRuntime_0047f0c9:
    CALL Native00482c40
physicalRuntime_0047f0ce:
    LEA EDX,[EBX + 0x238]
physicalRuntime_0047f0d4:
    PUSH EDX
physicalRuntime_0047f0d5:
    MOV ECX,dword ptr [ESP + 0x30]
physicalRuntime_0047f0d9:
    CALL Native00482c4c
physicalRuntime_0047f0de:
    MOVZX EAX,AL
physicalRuntime_0047f0e1:
    TEST EAX,EAX
physicalRuntime_0047f0e3:
    JNZ physicalRuntime_0047f0f1
physicalRuntime_0047f0e5:
    MOV EDX,dword ptr [ESP + 0x54]
physicalRuntime_0047f0e9:
    MOV EDX,dword ptr [EDX + 0x4]
physicalRuntime_0047f0ec:
    JMP physicalRuntime_00482561
physicalRuntime_0047f0f1:
    LEA EDX,[ESP + 0x9c8]
physicalRuntime_0047f0f8:
    MOV ECX,EBX
physicalRuntime_0047f0fa:
    PUSH EDX
physicalRuntime_0047f0fb:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_0047f100:
    FLD dword ptr [EBX + 0x1b0]
physicalRuntime_0047f106:
    FLD dword ptr [ESP + 0x9c8]
physicalRuntime_0047f10d:
    FLD dword ptr [ESP + 0x9cc]
physicalRuntime_0047f114:
    FLD dword ptr [ESP + 0x9d0]
physicalRuntime_0047f11b:
    FXCH ST(3)
physicalRuntime_0047f11d:
    FCOM dword ptr [physicalRuntimeConstant008faabc]
physicalRuntime_0047f123:
    FNSTSW AX
physicalRuntime_0047f125:
    SAHF
physicalRuntime_0047f126:
    JC physicalRuntime_0047f1d9
physicalRuntime_0047f12c:
    FLD dword ptr [physicalRuntimeConstant008faacc]
physicalRuntime_0047f132:
    FMULP ST(1), ST(0)
physicalRuntime_0047f134:
    FLD ST(2)
physicalRuntime_0047f136:
    FXCH ST(1)
physicalRuntime_0047f138:
    FMUL dword ptr [physicalRuntimeConstant008faad0]
physicalRuntime_0047f13e:
    FSUB ST(1), ST(0)
physicalRuntime_0047f140:
    FLD ST(2)
physicalRuntime_0047f142:
    FSUB st(0), ST(1)
physicalRuntime_0047f144:
    FLD ST(5)
physicalRuntime_0047f146:
    FSUB st(0), ST(2)
physicalRuntime_0047f148:
    FXCH ST(3)
physicalRuntime_0047f14a:
    FSTP dword ptr [ESP + 0x9a4]
physicalRuntime_0047f151:
    MOV EDX,dword ptr [ESP + 0x9a4]
physicalRuntime_0047f158:
    FXCH ST(1)
physicalRuntime_0047f15a:
    FADD ST(4), ST(0)
physicalRuntime_0047f15c:
    FXCH ST(1)
physicalRuntime_0047f15e:
    FSTP dword ptr [ESP + 0x9a8]
physicalRuntime_0047f165:
    FADD ST(2), ST(0)
physicalRuntime_0047f167:
    FADDP ST(4), ST(0)
physicalRuntime_0047f169:
    FSTP dword ptr [ESP + 0x9ac]
physicalRuntime_0047f170:
    MOV dword ptr [ESP + 0x8cc],EDX
physicalRuntime_0047f177:
    MOV EDX,dword ptr [ESP + 0x9a8]
physicalRuntime_0047f17e:
    MOV dword ptr [ESP + 0x8d0],EDX
physicalRuntime_0047f185:
    MOV EDX,dword ptr [ESP + 0x9ac]
physicalRuntime_0047f18c:
    MOV dword ptr [ESP + 0x8d4],EDX
physicalRuntime_0047f193:
    FXCH ST(1)
physicalRuntime_0047f195:
    FSTP dword ptr [ESP + 0x998]
physicalRuntime_0047f19c:
    MOV EDX,dword ptr [ESP + 0x998]
physicalRuntime_0047f1a3:
    FSTP dword ptr [ESP + 0x99c]
physicalRuntime_0047f1aa:
    FSTP dword ptr [ESP + 0x9a0]
physicalRuntime_0047f1b1:
    MOV dword ptr [ESP + 0x8d8],EDX
physicalRuntime_0047f1b8:
    MOV EDX,dword ptr [ESP + 0x99c]
physicalRuntime_0047f1bf:
    MOV dword ptr [ESP + 0x8dc],EDX
physicalRuntime_0047f1c6:
    MOV EDX,dword ptr [ESP + 0x9a0]
physicalRuntime_0047f1cd:
    MOV dword ptr [ESP + 0x8e0],EDX
physicalRuntime_0047f1d4:
    JMP physicalRuntime_0047f257
physicalRuntime_0047f1d9:
    FSTP ST(0)
physicalRuntime_0047f1db:
    FSTP ST(1)
physicalRuntime_0047f1dd:
    FSTP ST(0)
physicalRuntime_0047f1df:
    FSTP ST(0)
physicalRuntime_0047f1e1:
    MOV EDX,0x7f7fffff
physicalRuntime_0047f1e6:
    MOV dword ptr [ESP + 0x9bc],EDX
physicalRuntime_0047f1ed:
    MOV dword ptr [ESP + 0x9c0],EDX
physicalRuntime_0047f1f4:
    MOV dword ptr [ESP + 0x9c4],EDX
physicalRuntime_0047f1fb:
    MOV dword ptr [ESP + 0x8cc],0x7f7fffff
physicalRuntime_0047f206:
    MOV EDX,0xff7fffff
physicalRuntime_0047f20b:
    MOV dword ptr [ESP + 0x8d0],0x7f7fffff
physicalRuntime_0047f216:
    MOV dword ptr [ESP + 0x8d4],0x7f7fffff
physicalRuntime_0047f221:
    MOV dword ptr [ESP + 0x9b0],EDX
physicalRuntime_0047f228:
    MOV dword ptr [ESP + 0x9b4],EDX
physicalRuntime_0047f22f:
    MOV dword ptr [ESP + 0x9b8],EDX
physicalRuntime_0047f236:
    MOV dword ptr [ESP + 0x8d8],0xff7fffff
physicalRuntime_0047f241:
    MOV dword ptr [ESP + 0x8dc],0xff7fffff
physicalRuntime_0047f24c:
    MOV dword ptr [ESP + 0x8e0],0xff7fffff
physicalRuntime_0047f257:
    LEA EDX,[ESP + 0x8cc]
physicalRuntime_0047f25e:
    PUSH EDX
physicalRuntime_0047f25f:
    MOV ECX,dword ptr [ESP + 0x30]
physicalRuntime_0047f263:
    CALL Native00482c4c
physicalRuntime_0047f268:
    MOVZX EAX,AL
physicalRuntime_0047f26b:
    TEST EAX,EAX
physicalRuntime_0047f26d:
    JNZ physicalRuntime_0047f27b
physicalRuntime_0047f26f:
    MOV EDX,dword ptr [ESP + 0x54]
physicalRuntime_0047f273:
    MOV EDX,dword ptr [EDX + 0x4]
physicalRuntime_0047f276:
    JMP physicalRuntime_00482561
physicalRuntime_0047f27b:
    LEA EDX,[ESP + 0x938]
physicalRuntime_0047f282:
    PUSH EDX
physicalRuntime_0047f283:
    MOV ECX,dword ptr [ESP + 0x20]
physicalRuntime_0047f287:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_0047f28c:
    LEA EDX,[ESP + 0x92c]
physicalRuntime_0047f293:
    MOV ECX,EBX
physicalRuntime_0047f295:
    PUSH EDX
physicalRuntime_0047f296:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_0047f29b:
    FLD dword ptr [ESP + 0x938]
physicalRuntime_0047f2a2:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_0047f2a6:
    FSUB dword ptr [ESP + 0x92c]
physicalRuntime_0047f2ad:
    FMUL st(0), ST(0)
physicalRuntime_0047f2af:
    FLD dword ptr [ESP + 0x93c]
physicalRuntime_0047f2b6:
    FSUB dword ptr [ESP + 0x930]
physicalRuntime_0047f2bd:
    FLD dword ptr [ESP + 0x940]
physicalRuntime_0047f2c4:
    FXCH ST(1)
physicalRuntime_0047f2c6:
    FMUL st(0), ST(0)
physicalRuntime_0047f2c8:
    FADDP ST(2), ST(0)
physicalRuntime_0047f2ca:
    FSUB dword ptr [ESP + 0x934]
physicalRuntime_0047f2d1:
    FMUL st(0), ST(0)
physicalRuntime_0047f2d3:
    FADDP ST(1), ST(0)
physicalRuntime_0047f2d5:
    FLD dword ptr [EDX + 0x1b0]
physicalRuntime_0047f2db:
    FADD dword ptr [EBX + 0x1b0]
physicalRuntime_0047f2e1:
    FMUL st(0), ST(0)
physicalRuntime_0047f2e3:
    FCOMPP
physicalRuntime_0047f2e5:
    FNSTSW AX
physicalRuntime_0047f2e7:
    SAHF
physicalRuntime_0047f2e8:
    JNC physicalRuntime_0047f2f6
physicalRuntime_0047f2ea:
    MOV EDX,dword ptr [ESP + 0x54]
physicalRuntime_0047f2ee:
    MOV EDX,dword ptr [EDX + 0x4]
physicalRuntime_0047f2f1:
    JMP physicalRuntime_00482561
physicalRuntime_0047f2f6:
    XOR EDX,EDX
physicalRuntime_0047f2f8:
    XOR EAX,EAX
physicalRuntime_0047f2fa:
    MOV dword ptr [ESP + 0xcf0],EDX
physicalRuntime_0047f301:
    MOV dword ptr [ESP + 0xcec],EDX
physicalRuntime_0047f308:
    CMP dword ptr [EBX + 0x1f0],0x0
physicalRuntime_0047f30f:
    JLE physicalRuntime_004825ff
physicalRuntime_0047f315:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0047f318:
    ADD EDX,EDX
physicalRuntime_0047f31a:
    SUB EDX,EAX
physicalRuntime_0047f31c:
    LEA EDX,[EAX + EDX*0x4]
physicalRuntime_0047f31f:
    LEA EDX,[EAX + EDX*0x4]
physicalRuntime_0047f322:
    ADD EDX,EDX
physicalRuntime_0047f324:
    ADD EDX,EDX
physicalRuntime_0047f326:
    ADD EDX,EDX
physicalRuntime_0047f328:
    MOV dword ptr [ESP + 0x48],EDI
physicalRuntime_0047f32c:
    MOV EDI,EBX
physicalRuntime_0047f32e:
    MOV EBX,EDX
physicalRuntime_0047f330:
    MOV dword ptr [ESP + 0x50],ESI
physicalRuntime_0047f334:
    MOV ESI,EAX
physicalRuntime_0047f336:
    MOV EDX,EBX
physicalRuntime_0047f338:
    LEA ECX,[ESP + 0xcf0]
physicalRuntime_0047f33f:
    LEA EAX,[ESP + 0xcec]
physicalRuntime_0047f346:
    ADD EDX,dword ptr [EDI + 0x1f4]
physicalRuntime_0047f34c:
    PUSH EAX
physicalRuntime_0047f34d:
    PUSH ECX
physicalRuntime_0047f34e:
    MOV EAX,dword ptr [ESP + 0x24]
physicalRuntime_0047f352:
    PUSH EAX
physicalRuntime_0047f353:
    LEA EAX,[ESP + 0xb54]
physicalRuntime_0047f35a:
    PUSH EAX
physicalRuntime_0047f35b:
    LEA EAX,[ESP + 0xca8]
physicalRuntime_0047f362:
    PUSH EAX
physicalRuntime_0047f363:
    LEA EAX,[ESP + 0xcd0]
physicalRuntime_0047f36a:
    PUSH EAX
physicalRuntime_0047f36b:
    PUSH EDI
physicalRuntime_0047f36c:
    PUSH EDX
physicalRuntime_0047f36d:
    MOV ECX,dword ptr [ESP + 0x5c]
physicalRuntime_0047f371:
    CALL Native00470458
physicalRuntime_0047f376:
    MOVZX EAX,AL
physicalRuntime_0047f379:
    TEST EAX,EAX
physicalRuntime_0047f37b:
    JZ physicalRuntime_00482543
physicalRuntime_0047f381:
    MOV EAX,dword ptr [EDI + 0x1f4]
physicalRuntime_0047f387:
    LEA ECX,[ESP + 0xa88]
physicalRuntime_0047f38e:
    LEA EDX,[ESP + 0xba8]
physicalRuntime_0047f395:
    MOV dword ptr [ESP + 0xe8],EAX
physicalRuntime_0047f39c:
    LEA EAX,[EBX + EAX*0x1]
physicalRuntime_0047f39f:
    MOV dword ptr [ESP + 0xdc],EAX
physicalRuntime_0047f3a6:
    XOR EAX,EAX
physicalRuntime_0047f3a8:
    MOV dword ptr [ESP + 0x64],EAX
physicalRuntime_0047f3ac:
    LEA EAX,[ESP + 0xbd8]
physicalRuntime_0047f3b3:
    PUSH EAX
physicalRuntime_0047f3b4:
    PUSH EDX
physicalRuntime_0047f3b5:
    PUSH ECX
physicalRuntime_0047f3b6:
    LEA EAX,[ESP + 0xd00]
physicalRuntime_0047f3bd:
    PUSH EAX
physicalRuntime_0047f3be:
    MOV ECX,dword ptr [ESP + 0x2c]
physicalRuntime_0047f3c2:
    CALL physicalRuntimeDependency00482614
physicalRuntime_0047f3c7:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_0047f3cb:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_0047f3cf:
    LEA ECX,[ESP + 0xa64]
physicalRuntime_0047f3d6:
    FLD dword ptr [EAX + EDX*0x8 + 0xe0]
physicalRuntime_0047f3dd:
    LEA EDX,[ESP + 0xb84]
physicalRuntime_0047f3e4:
    LEA EAX,[ESP + 0xbcc]
physicalRuntime_0047f3eb:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_0047f3f2:
    PUSH EAX
physicalRuntime_0047f3f3:
    PUSH EDX
physicalRuntime_0047f3f4:
    PUSH ECX
physicalRuntime_0047f3f5:
    LEA EAX,[ESP + 0xc98]
physicalRuntime_0047f3fc:
    MOV ECX,EDI
physicalRuntime_0047f3fe:
    PUSH EAX
physicalRuntime_0047f3ff:
    CALL physicalRuntimeDependency00482614
physicalRuntime_0047f404:
    MOV EAX,dword ptr [ESP + 0xe8]
physicalRuntime_0047f40b:
    FLD dword ptr [EBX + EAX*0x1 + 0xe0]
physicalRuntime_0047f412:
    FSTP dword ptr [ESP + 0x98]
physicalRuntime_0047f419:
    XOR EAX,EAX
physicalRuntime_0047f41b:
    FLD dword ptr [ESP + 0xbb8]
physicalRuntime_0047f422:
    FLD dword ptr [ESP + 0xba8]
physicalRuntime_0047f429:
    FMUL st(0), ST(1)
physicalRuntime_0047f42b:
    FST dword ptr [ESP + 0x150]
physicalRuntime_0047f432:
    FLD dword ptr [ESP + 0xbac]
physicalRuntime_0047f439:
    FLD ST(0)
physicalRuntime_0047f43b:
    FMUL dword ptr [ESP + 0xbbc]
physicalRuntime_0047f442:
    FST dword ptr [ESP + 0x14c]
physicalRuntime_0047f449:
    FLD dword ptr [ESP + 0xbb4]
physicalRuntime_0047f450:
    FLD ST(0)
physicalRuntime_0047f452:
    FMUL dword ptr [ESP + 0xbc4]
physicalRuntime_0047f459:
    FST dword ptr [ESP + 0x148]
physicalRuntime_0047f460:
    FLD dword ptr [ESP + 0xbc8]
physicalRuntime_0047f467:
    FMULP ST(5), ST(0)
physicalRuntime_0047f469:
    FLD dword ptr [ESP + 0xbc0]
physicalRuntime_0047f470:
    FLD ST(0)
physicalRuntime_0047f472:
    FMULP ST(4), ST(0)
physicalRuntime_0047f474:
    FXCH ST(3)
physicalRuntime_0047f476:
    FADDP ST(5), ST(0)
physicalRuntime_0047f478:
    FLD dword ptr [ESP + 0xbb0]
physicalRuntime_0047f47f:
    FLD ST(0)
physicalRuntime_0047f481:
    FMULP ST(2), ST(0)
physicalRuntime_0047f483:
    FXCH ST(1)
physicalRuntime_0047f485:
    FADDP ST(5), ST(0)
physicalRuntime_0047f487:
    FMUL st(0), ST(5)
physicalRuntime_0047f489:
    FMULP ST(2), ST(0)
physicalRuntime_0047f48b:
    FXCH ST(1)
physicalRuntime_0047f48d:
    FSUBP ST(3), ST(0)
physicalRuntime_0047f48f:
    FLD ST(1)
physicalRuntime_0047f491:
    FMULP ST(1), ST(0)
physicalRuntime_0047f493:
    FLD dword ptr [ESP + 0xbc8]
physicalRuntime_0047f49a:
    FMUL ST(1), ST(0)
physicalRuntime_0047f49c:
    FXCH ST(1)
physicalRuntime_0047f49e:
    FSUBP ST(3), ST(0)
physicalRuntime_0047f4a0:
    FLD dword ptr [ESP + 0xbbc]
physicalRuntime_0047f4a7:
    FLD ST(0)
physicalRuntime_0047f4a9:
    FLD ST(5)
physicalRuntime_0047f4ab:
    FLD dword ptr [ESP + 0xbc4]
physicalRuntime_0047f4b2:
    FMUL ST(2), ST(0)
physicalRuntime_0047f4b4:
    FXCH ST(1)
physicalRuntime_0047f4b6:
    FMUL st(0), ST(4)
physicalRuntime_0047f4b8:
    FXCH ST(2)
physicalRuntime_0047f4ba:
    FMUL dword ptr [ESP + 0xba8]
physicalRuntime_0047f4c1:
    FSUBP ST(6), ST(0)
physicalRuntime_0047f4c3:
    FLD ST(0)
physicalRuntime_0047f4c5:
    FMUL st(0), ST(3)
physicalRuntime_0047f4c7:
    FSUBP ST(2), ST(0)
physicalRuntime_0047f4c9:
    FXCH ST(1)
physicalRuntime_0047f4cb:
    FDIV st(0), ST(5)
physicalRuntime_0047f4cd:
    FSTP dword ptr [ESP + 0xbfc]
physicalRuntime_0047f4d4:
    FXCH ST(3)
physicalRuntime_0047f4d6:
    FCHS
physicalRuntime_0047f4d8:
    FMUL st(0), ST(2)
physicalRuntime_0047f4da:
    FLD dword ptr [ESP + 0xbb0]
physicalRuntime_0047f4e1:
    FMUL ST(4), ST(0)
physicalRuntime_0047f4e3:
    FXCH ST(4)
physicalRuntime_0047f4e5:
    FADDP ST(1), ST(0)
physicalRuntime_0047f4e7:
    FDIV st(0), ST(4)
physicalRuntime_0047f4e9:
    FXCH ST(3)
physicalRuntime_0047f4eb:
    FMUL ST(5), ST(0)
physicalRuntime_0047f4ed:
    FXCH ST(3)
physicalRuntime_0047f4ef:
    FSTP dword ptr [ESP + 0xc00]
physicalRuntime_0047f4f6:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_0047f4fd:
    FSUBRP ST(5), ST(0)
physicalRuntime_0047f4ff:
    FXCH ST(3)
physicalRuntime_0047f501:
    FDIV ST(4), ST(0)
physicalRuntime_0047f503:
    FXCH ST(4)
physicalRuntime_0047f505:
    FSTP dword ptr [ESP + 0xc04]
physicalRuntime_0047f50c:
    FLD dword ptr [ESP + 0xbb4]
physicalRuntime_0047f513:
    FLD ST(0)
physicalRuntime_0047f515:
    FCHS
physicalRuntime_0047f517:
    FMUL st(0), ST(2)
physicalRuntime_0047f519:
    FLD dword ptr [ESP + 0xbc0]
physicalRuntime_0047f520:
    FLD ST(0)
physicalRuntime_0047f522:
    FMUL st(0), ST(6)
physicalRuntime_0047f524:
    FADDP ST(2), ST(0)
physicalRuntime_0047f526:
    FXCH ST(1)
physicalRuntime_0047f528:
    FDIV st(0), ST(6)
physicalRuntime_0047f52a:
    FSTP dword ptr [ESP + 0xc08]
physicalRuntime_0047f531:
    FLD ST(0)
physicalRuntime_0047f533:
    FMUL st(0), ST(4)
physicalRuntime_0047f535:
    FLD dword ptr [ESP + 0xba8]
physicalRuntime_0047f53c:
    FMUL ST(4), ST(0)
physicalRuntime_0047f53e:
    FXCH ST(1)
physicalRuntime_0047f540:
    FSUBP ST(4), ST(0)
physicalRuntime_0047f542:
    FXCH ST(3)
physicalRuntime_0047f544:
    FDIV st(0), ST(6)
physicalRuntime_0047f546:
    FXCH ST(3)
physicalRuntime_0047f548:
    FCHS
physicalRuntime_0047f54a:
    FMUL ST(5), ST(0)
physicalRuntime_0047f54c:
    FXCH ST(3)
physicalRuntime_0047f54e:
    FSTP dword ptr [ESP + 0xc0c]
physicalRuntime_0047f555:
    FXCH ST(1)
physicalRuntime_0047f557:
    FMUL ST(3), ST(0)
physicalRuntime_0047f559:
    FXCH ST(3)
physicalRuntime_0047f55b:
    FADDP ST(4), ST(0)
physicalRuntime_0047f55d:
    FXCH ST(3)
physicalRuntime_0047f55f:
    FDIV st(0), ST(4)
physicalRuntime_0047f561:
    FSTP dword ptr [ESP + 0xc10]
physicalRuntime_0047f568:
    FLD dword ptr [ESP + 0xbb8]
physicalRuntime_0047f56f:
    FMUL st(0), ST(3)
physicalRuntime_0047f571:
    FLD dword ptr [ESP + 0x148]
physicalRuntime_0047f578:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047f57a:
    FDIV st(0), ST(4)
physicalRuntime_0047f57c:
    FSTP dword ptr [ESP + 0xc14]
physicalRuntime_0047f583:
    FMUL dword ptr [ESP + 0xbc4]
physicalRuntime_0047f58a:
    FLD dword ptr [ESP + 0xbac]
physicalRuntime_0047f591:
    FMUL ST(3), ST(0)
physicalRuntime_0047f593:
    FXCH ST(3)
physicalRuntime_0047f595:
    FADDP ST(1), ST(0)
physicalRuntime_0047f597:
    FDIV st(0), ST(3)
physicalRuntime_0047f599:
    FXCH ST(2)
physicalRuntime_0047f59b:
    FMULP ST(1), ST(0)
physicalRuntime_0047f59d:
    FXCH ST(1)
physicalRuntime_0047f59f:
    FSTP dword ptr [ESP + 0xc18]
physicalRuntime_0047f5a6:
    FLD dword ptr [ESP + 0x150]
physicalRuntime_0047f5ad:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047f5af:
    FDIVRP ST(1), ST(0)
physicalRuntime_0047f5b1:
    FSTP dword ptr [ESP + 0xc1c]
physicalRuntime_0047f5b8:
    FLD dword ptr [ESP + 0xb94]
physicalRuntime_0047f5bf:
    FLD dword ptr [ESP + 0xb84]
physicalRuntime_0047f5c6:
    FMUL st(0), ST(1)
physicalRuntime_0047f5c8:
    FST dword ptr [ESP + 0xb4]
physicalRuntime_0047f5cf:
    FLD dword ptr [ESP + 0xb88]
physicalRuntime_0047f5d6:
    FLD ST(0)
physicalRuntime_0047f5d8:
    FMUL dword ptr [ESP + 0xb98]
physicalRuntime_0047f5df:
    FST dword ptr [ESP + 0xcc]
physicalRuntime_0047f5e6:
    FLD dword ptr [ESP + 0xb90]
physicalRuntime_0047f5ed:
    FLD ST(0)
physicalRuntime_0047f5ef:
    FMUL dword ptr [ESP + 0xba0]
physicalRuntime_0047f5f6:
    FST dword ptr [ESP + 0xbc]
physicalRuntime_0047f5fd:
    FLD dword ptr [ESP + 0xba4]
physicalRuntime_0047f604:
    FMULP ST(5), ST(0)
physicalRuntime_0047f606:
    FLD dword ptr [ESP + 0xb9c]
physicalRuntime_0047f60d:
    FLD ST(0)
physicalRuntime_0047f60f:
    FMULP ST(4), ST(0)
physicalRuntime_0047f611:
    FXCH ST(3)
physicalRuntime_0047f613:
    FADDP ST(5), ST(0)
physicalRuntime_0047f615:
    FLD dword ptr [ESP + 0xb8c]
physicalRuntime_0047f61c:
    FLD ST(0)
physicalRuntime_0047f61e:
    FMULP ST(2), ST(0)
physicalRuntime_0047f620:
    FXCH ST(1)
physicalRuntime_0047f622:
    FADDP ST(5), ST(0)
physicalRuntime_0047f624:
    FMUL st(0), ST(5)
physicalRuntime_0047f626:
    FMULP ST(2), ST(0)
physicalRuntime_0047f628:
    FXCH ST(1)
physicalRuntime_0047f62a:
    FSUBP ST(3), ST(0)
physicalRuntime_0047f62c:
    FLD ST(1)
physicalRuntime_0047f62e:
    FMULP ST(1), ST(0)
physicalRuntime_0047f630:
    FLD ST(3)
physicalRuntime_0047f632:
    FLD dword ptr [ESP + 0xba4]
physicalRuntime_0047f639:
    FMUL ST(2), ST(0)
physicalRuntime_0047f63b:
    FXCH ST(2)
physicalRuntime_0047f63d:
    FSUBP ST(4), ST(0)
physicalRuntime_0047f63f:
    FLD dword ptr [ESP + 0xb98]
physicalRuntime_0047f646:
    FLD ST(0)
physicalRuntime_0047f648:
    FXCH ST(2)
physicalRuntime_0047f64a:
    FMUL st(0), ST(3)
physicalRuntime_0047f64c:
    FLD dword ptr [ESP + 0xba0]
physicalRuntime_0047f653:
    FMUL ST(3), ST(0)
physicalRuntime_0047f655:
    FXCH ST(3)
physicalRuntime_0047f657:
    FMUL dword ptr [ESP + 0xb84]
physicalRuntime_0047f65e:
    FSUBP ST(6), ST(0)
physicalRuntime_0047f660:
    FLD ST(2)
physicalRuntime_0047f662:
    FMUL st(0), ST(2)
physicalRuntime_0047f664:
    FSUBP ST(1), ST(0)
physicalRuntime_0047f666:
    FDIV st(0), ST(5)
physicalRuntime_0047f668:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_0047f66f:
    FXCH ST(3)
physicalRuntime_0047f671:
    FCHS
physicalRuntime_0047f673:
    FMUL st(0), ST(2)
physicalRuntime_0047f675:
    FLD dword ptr [ESP + 0xb8c]
physicalRuntime_0047f67c:
    FMUL ST(2), ST(0)
physicalRuntime_0047f67e:
    FXCH ST(2)
physicalRuntime_0047f680:
    FADDP ST(1), ST(0)
physicalRuntime_0047f682:
    FDIV st(0), ST(4)
physicalRuntime_0047f684:
    FXCH ST(1)
physicalRuntime_0047f686:
    FMUL ST(5), ST(0)
physicalRuntime_0047f688:
    FXCH ST(1)
physicalRuntime_0047f68a:
    FSTP dword ptr [ESP + 0xd0]
physicalRuntime_0047f691:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_0047f698:
    FSUBRP ST(5), ST(0)
physicalRuntime_0047f69a:
    FXCH ST(3)
physicalRuntime_0047f69c:
    FDIV ST(4), ST(0)
physicalRuntime_0047f69e:
    FXCH ST(4)
physicalRuntime_0047f6a0:
    FSTP dword ptr [ESP + 0xcc]
physicalRuntime_0047f6a7:
    FLD dword ptr [ESP + 0xb90]
physicalRuntime_0047f6ae:
    FLD ST(0)
physicalRuntime_0047f6b0:
    FCHS
physicalRuntime_0047f6b2:
    FMUL st(0), ST(2)
physicalRuntime_0047f6b4:
    FLD dword ptr [ESP + 0xb9c]
physicalRuntime_0047f6bb:
    FLD ST(0)
physicalRuntime_0047f6bd:
    FMUL st(0), ST(5)
physicalRuntime_0047f6bf:
    FADDP ST(2), ST(0)
physicalRuntime_0047f6c1:
    FXCH ST(1)
physicalRuntime_0047f6c3:
    FDIV st(0), ST(6)
physicalRuntime_0047f6c5:
    FSTP dword ptr [ESP + 0xc8]
physicalRuntime_0047f6cc:
    FLD ST(0)
physicalRuntime_0047f6ce:
    FMUL st(0), ST(5)
physicalRuntime_0047f6d0:
    FLD dword ptr [ESP + 0xb84]
physicalRuntime_0047f6d7:
    FMUL ST(4), ST(0)
physicalRuntime_0047f6d9:
    FXCH ST(1)
physicalRuntime_0047f6db:
    FSUBP ST(4), ST(0)
physicalRuntime_0047f6dd:
    FXCH ST(3)
physicalRuntime_0047f6df:
    FDIV st(0), ST(6)
physicalRuntime_0047f6e1:
    FXCH ST(3)
physicalRuntime_0047f6e3:
    FCHS
physicalRuntime_0047f6e5:
    FMUL ST(4), ST(0)
physicalRuntime_0047f6e7:
    FXCH ST(3)
physicalRuntime_0047f6e9:
    FSTP dword ptr [ESP + 0xc4]
physicalRuntime_0047f6f0:
    FXCH ST(1)
physicalRuntime_0047f6f2:
    FMUL ST(4), ST(0)
physicalRuntime_0047f6f4:
    FXCH ST(4)
physicalRuntime_0047f6f6:
    FADDP ST(3), ST(0)
physicalRuntime_0047f6f8:
    FXCH ST(2)
physicalRuntime_0047f6fa:
    FDIV st(0), ST(4)
physicalRuntime_0047f6fc:
    FSTP dword ptr [ESP + 0xc0]
physicalRuntime_0047f703:
    FLD dword ptr [ESP + 0xb94]
physicalRuntime_0047f70a:
    FMUL st(0), ST(2)
physicalRuntime_0047f70c:
    FLD dword ptr [ESP + 0xbc]
physicalRuntime_0047f713:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047f715:
    FDIV st(0), ST(4)
physicalRuntime_0047f717:
    FSTP dword ptr [ESP + 0xbc]
physicalRuntime_0047f71e:
    FMUL dword ptr [ESP + 0xba0]
physicalRuntime_0047f725:
    FLD dword ptr [ESP + 0xb88]
physicalRuntime_0047f72c:
    FMUL ST(2), ST(0)
physicalRuntime_0047f72e:
    FXCH ST(2)
physicalRuntime_0047f730:
    FADDP ST(1), ST(0)
physicalRuntime_0047f732:
    FDIV st(0), ST(3)
physicalRuntime_0047f734:
    FXCH ST(1)
physicalRuntime_0047f736:
    FMULP ST(2), ST(0)
physicalRuntime_0047f738:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_0047f73f:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_0047f746:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047f748:
    FDIVRP ST(1), ST(0)
physicalRuntime_0047f74a:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_0047f751:
    MOV dword ptr [ESP + 0xc20],EAX
physicalRuntime_0047f758:
    MOV dword ptr [ESP + 0xc24],EAX
physicalRuntime_0047f75f:
    MOV dword ptr [ESP + 0xc28],EAX
physicalRuntime_0047f766:
    MOV dword ptr [ESP + 0xc2c],EAX
physicalRuntime_0047f76d:
    MOV dword ptr [ESP + 0xc30],EAX
physicalRuntime_0047f774:
    MOV dword ptr [ESP + 0xc34],EAX
physicalRuntime_0047f77b:
    MOV dword ptr [ESP + 0xc38],EAX
physicalRuntime_0047f782:
    MOV dword ptr [ESP + 0xc3c],EAX
physicalRuntime_0047f789:
    MOV dword ptr [ESP + 0xc40],EAX
physicalRuntime_0047f790:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_0047f797:
    XOR EAX,EAX
physicalRuntime_0047f799:
    FADD dword ptr [ESP + 0x98]
physicalRuntime_0047f7a0:
    FST dword ptr [ESP + 0x150]
physicalRuntime_0047f7a7:
    FSTP dword ptr [ESP + 0x8c]
physicalRuntime_0047f7ae:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_0047f7b5:
    FSUB dword ptr [ESP + 0xcf4]
physicalRuntime_0047f7bc:
    FST dword ptr [ESP + 0x14c]
physicalRuntime_0047f7c3:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_0047f7ca:
    FSUB dword ptr [ESP + 0xcf8]
physicalRuntime_0047f7d1:
    FST dword ptr [ESP + 0x148]
physicalRuntime_0047f7d8:
    FLD ST(0)
physicalRuntime_0047f7da:
    FCHS
physicalRuntime_0047f7dc:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_0047f7e3:
    FSUB dword ptr [ESP + 0xcfc]
physicalRuntime_0047f7ea:
    FST dword ptr [ESP + 0x144]
physicalRuntime_0047f7f1:
    FLD ST(0)
physicalRuntime_0047f7f3:
    FCHS
physicalRuntime_0047f7f5:
    MOV dword ptr [ESP + 0xb38],EAX
physicalRuntime_0047f7fc:
    MOV dword ptr [ESP + 0xb28],EAX
physicalRuntime_0047f803:
    MOV dword ptr [ESP + 0xb18],EAX
physicalRuntime_0047f80a:
    FXCH ST(1)
physicalRuntime_0047f80c:
    FST dword ptr [ESP + 0xb1c]
physicalRuntime_0047f813:
    FXCH ST(1)
physicalRuntime_0047f815:
    FST dword ptr [ESP + 0x140]
physicalRuntime_0047f81c:
    FST dword ptr [ESP + 0xb24]
physicalRuntime_0047f823:
    FXCH ST(2)
physicalRuntime_0047f825:
    FST dword ptr [ESP + 0x13c]
physicalRuntime_0047f82c:
    FSTP dword ptr [ESP + 0xb20]
physicalRuntime_0047f833:
    FXCH ST(2)
physicalRuntime_0047f835:
    FST dword ptr [ESP + 0xb30]
physicalRuntime_0047f83c:
    FXCH ST(3)
physicalRuntime_0047f83e:
    FST dword ptr [ESP + 0xb2c]
physicalRuntime_0047f845:
    FCHS
physicalRuntime_0047f847:
    FST dword ptr [ESP + 0x138]
physicalRuntime_0047f84e:
    FSTP dword ptr [ESP + 0xb34]
physicalRuntime_0047f855:
    FLD dword ptr [ESP + 0xb18]
physicalRuntime_0047f85c:
    FLD ST(0)
physicalRuntime_0047f85e:
    FLD dword ptr [ESP + 0xbfc]
physicalRuntime_0047f865:
    FMUL ST(1), ST(0)
physicalRuntime_0047f867:
    FLD dword ptr [ESP + 0xc00]
physicalRuntime_0047f86e:
    FLD ST(0)
physicalRuntime_0047f870:
    FMUL st(0), ST(5)
physicalRuntime_0047f872:
    FADDP ST(3), ST(0)
physicalRuntime_0047f874:
    FXCH ST(1)
physicalRuntime_0047f876:
    FMUL st(0), ST(5)
physicalRuntime_0047f878:
    FLD dword ptr [ESP + 0xc04]
physicalRuntime_0047f87f:
    FMUL st(0), ST(7)
physicalRuntime_0047f881:
    FADDP ST(3), ST(0)
physicalRuntime_0047f883:
    FXCH ST(2)
physicalRuntime_0047f885:
    FSTP dword ptr [ESP + 0x134]
physicalRuntime_0047f88c:
    FLD ST(2)
physicalRuntime_0047f88e:
    FMUL dword ptr [ESP + 0xc08]
physicalRuntime_0047f895:
    FLD dword ptr [ESP + 0xc0c]
physicalRuntime_0047f89c:
    FMUL st(0), ST(5)
physicalRuntime_0047f89e:
    FADDP ST(1), ST(0)
physicalRuntime_0047f8a0:
    FLD dword ptr [ESP + 0xc10]
physicalRuntime_0047f8a7:
    FMUL st(0), ST(7)
physicalRuntime_0047f8a9:
    FADDP ST(1), ST(0)
physicalRuntime_0047f8ab:
    FSTP dword ptr [ESP + 0x130]
physicalRuntime_0047f8b2:
    FLD dword ptr [ESP + 0xc14]
physicalRuntime_0047f8b9:
    FMUL ST(3), ST(0)
physicalRuntime_0047f8bb:
    FLD dword ptr [ESP + 0xc18]
physicalRuntime_0047f8c2:
    FMULP ST(5), ST(0)
physicalRuntime_0047f8c4:
    FXCH ST(4)
physicalRuntime_0047f8c6:
    FADDP ST(3), ST(0)
physicalRuntime_0047f8c8:
    FLD dword ptr [ESP + 0xc1c]
physicalRuntime_0047f8cf:
    FLD ST(0)
physicalRuntime_0047f8d1:
    FMULP ST(7), ST(0)
physicalRuntime_0047f8d3:
    FXCH ST(6)
physicalRuntime_0047f8d5:
    FADDP ST(3), ST(0)
physicalRuntime_0047f8d7:
    FXCH ST(2)
physicalRuntime_0047f8d9:
    FSTP dword ptr [ESP + 0x12c]
physicalRuntime_0047f8e0:
    FLD dword ptr [ESP + 0xb28]
physicalRuntime_0047f8e7:
    FLD ST(0)
physicalRuntime_0047f8e9:
    FMULP ST(3), ST(0)
physicalRuntime_0047f8eb:
    FXCH ST(2)
physicalRuntime_0047f8ed:
    FADDP ST(1), ST(0)
physicalRuntime_0047f8ef:
    FLD dword ptr [ESP + 0xc04]
physicalRuntime_0047f8f6:
    FLD ST(2)
physicalRuntime_0047f8f8:
    FLD dword ptr [ESP + 0x138]
physicalRuntime_0047f8ff:
    FMUL ST(2), ST(0)
physicalRuntime_0047f901:
    FXCH ST(2)
physicalRuntime_0047f903:
    FADDP ST(3), ST(0)
physicalRuntime_0047f905:
    FXCH ST(2)
physicalRuntime_0047f907:
    FSTP dword ptr [ESP + 0x128]
physicalRuntime_0047f90e:
    FMUL ST(5), ST(0)
physicalRuntime_0047f910:
    FLD dword ptr [ESP + 0xc08]
physicalRuntime_0047f917:
    FMUL st(0), ST(5)
physicalRuntime_0047f919:
    FLD dword ptr [ESP + 0xc0c]
physicalRuntime_0047f920:
    FMUL ST(3), ST(0)
physicalRuntime_0047f922:
    FXCH ST(3)
physicalRuntime_0047f924:
    FADDP ST(1), ST(0)
physicalRuntime_0047f926:
    FLD dword ptr [ESP + 0xc10]
physicalRuntime_0047f92d:
    FMULP ST(2), ST(0)
physicalRuntime_0047f92f:
    FADDP ST(1), ST(0)
physicalRuntime_0047f931:
    FSTP dword ptr [ESP + 0x124]
physicalRuntime_0047f938:
    FLD ST(2)
physicalRuntime_0047f93a:
    FMULP ST(4), ST(0)
physicalRuntime_0047f93c:
    FXCH ST(1)
physicalRuntime_0047f93e:
    FMUL dword ptr [ESP + 0xc18]
physicalRuntime_0047f945:
    FADDP ST(3), ST(0)
physicalRuntime_0047f947:
    FXCH ST(3)
physicalRuntime_0047f949:
    FADDP ST(2), ST(0)
physicalRuntime_0047f94b:
    FXCH ST(1)
physicalRuntime_0047f94d:
    FSTP dword ptr [ESP + 0x120]
physicalRuntime_0047f954:
    FLD dword ptr [ESP + 0xbfc]
physicalRuntime_0047f95b:
    FLD dword ptr [ESP + 0x13c]
physicalRuntime_0047f962:
    FMUL ST(1), ST(0)
physicalRuntime_0047f964:
    FMUL ST(2), ST(0)
physicalRuntime_0047f966:
    FLD dword ptr [ESP + 0xc00]
physicalRuntime_0047f96d:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_0047f974:
    FMUL ST(1), ST(0)
physicalRuntime_0047f976:
    FXCH ST(1)
physicalRuntime_0047f978:
    FADDP ST(3), ST(0)
physicalRuntime_0047f97a:
    FMUL ST(4), ST(0)
physicalRuntime_0047f97c:
    FLD dword ptr [ESP + 0xb38]
physicalRuntime_0047f983:
    FLD ST(0)
physicalRuntime_0047f985:
    FMUL dword ptr [ESP + 0xc04]
physicalRuntime_0047f98c:
    FADDP ST(4), ST(0)
physicalRuntime_0047f98e:
    FXCH ST(3)
physicalRuntime_0047f990:
    FSTP dword ptr [ESP + 0x11c]
physicalRuntime_0047f997:
    FLD dword ptr [ESP + 0xc08]
physicalRuntime_0047f99e:
    FMUL st(0), ST(2)
physicalRuntime_0047f9a0:
    FADDP ST(5), ST(0)
physicalRuntime_0047f9a2:
    FLD ST(2)
physicalRuntime_0047f9a4:
    FMUL dword ptr [ESP + 0xc10]
physicalRuntime_0047f9ab:
    FADDP ST(5), ST(0)
physicalRuntime_0047f9ad:
    FXCH ST(4)
physicalRuntime_0047f9af:
    FSTP dword ptr [ESP + 0x118]
physicalRuntime_0047f9b6:
    FLD dword ptr [ESP + 0xc18]
physicalRuntime_0047f9bd:
    FMUL st(0), ST(4)
physicalRuntime_0047f9bf:
    FADDP ST(3), ST(0)
physicalRuntime_0047f9c1:
    FXCH ST(1)
physicalRuntime_0047f9c3:
    FMUL dword ptr [ESP + 0xc1c]
physicalRuntime_0047f9ca:
    FADDP ST(2), ST(0)
physicalRuntime_0047f9cc:
    FXCH ST(1)
physicalRuntime_0047f9ce:
    FSTP dword ptr [ESP + 0x114]
physicalRuntime_0047f9d5:
    MOV dword ptr [ESP + 0xb14],EAX
physicalRuntime_0047f9dc:
    MOV dword ptr [ESP + 0xb04],EAX
physicalRuntime_0047f9e3:
    MOV dword ptr [ESP + 0xaf4],EAX
physicalRuntime_0047f9ea:
    FLD dword ptr [ESP + 0x144]
physicalRuntime_0047f9f1:
    FST dword ptr [ESP + 0xaf8]
physicalRuntime_0047f9f8:
    FLD dword ptr [ESP + 0x140]
physicalRuntime_0047f9ff:
    FST dword ptr [ESP + 0xb00]
physicalRuntime_0047fa06:
    FXCH ST(2)
physicalRuntime_0047fa08:
    FST dword ptr [ESP + 0xafc]
physicalRuntime_0047fa0f:
    FLD dword ptr [ESP + 0x148]
physicalRuntime_0047fa16:
    FSTP dword ptr [ESP + 0xb0c]
physicalRuntime_0047fa1d:
    FXCH ST(3)
physicalRuntime_0047fa1f:
    FST dword ptr [ESP + 0xb08]
physicalRuntime_0047fa26:
    FLD dword ptr [ESP + 0x138]
physicalRuntime_0047fa2d:
    FST dword ptr [ESP + 0xb10]
physicalRuntime_0047fa34:
    FLD dword ptr [ESP + 0x12c]
physicalRuntime_0047fa3b:
    FMUL ST(5), ST(0)
physicalRuntime_0047fa3d:
    FLD dword ptr [ESP + 0x130]
physicalRuntime_0047fa44:
    FLD ST(0)
physicalRuntime_0047fa46:
    FMULP ST(5), ST(0)
physicalRuntime_0047fa48:
    FXCH ST(4)
physicalRuntime_0047fa4a:
    FADDP ST(6), ST(0)
physicalRuntime_0047fa4c:
    FLD dword ptr [ESP + 0xaf4]
physicalRuntime_0047fa53:
    FLD dword ptr [ESP + 0x134]
physicalRuntime_0047fa5a:
    FMUL ST(1), ST(0)
physicalRuntime_0047fa5c:
    FXCH ST(1)
physicalRuntime_0047fa5e:
    FADDP ST(7), ST(0)
physicalRuntime_0047fa60:
    FXCH ST(6)
physicalRuntime_0047fa62:
    FSTP dword ptr [ESP + 0x110]
physicalRuntime_0047fa69:
    FLD ST(0)
physicalRuntime_0047fa6b:
    FMUL st(0), ST(3)
physicalRuntime_0047fa6d:
    FLD dword ptr [ESP + 0xb04]
physicalRuntime_0047fa74:
    FMUL st(0), ST(5)
physicalRuntime_0047fa76:
    FADDP ST(1), ST(0)
physicalRuntime_0047fa78:
    FLD ST(5)
physicalRuntime_0047fa7a:
    FMUL st(0), ST(7)
physicalRuntime_0047fa7c:
    FADDP ST(1), ST(0)
physicalRuntime_0047fa7e:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_0047fa85:
    FXCH ST(1)
physicalRuntime_0047fa87:
    FMULP ST(3), ST(0)
physicalRuntime_0047fa89:
    FLD dword ptr [ESP + 0xb14]
physicalRuntime_0047fa90:
    FMUL ST(1), ST(0)
physicalRuntime_0047fa92:
    FXCH ST(3)
physicalRuntime_0047fa94:
    FADDP ST(1), ST(0)
physicalRuntime_0047fa96:
    FXCH ST(4)
physicalRuntime_0047fa98:
    FMUL dword ptr [ESP + 0x148]
physicalRuntime_0047fa9f:
    FADDP ST(4), ST(0)
physicalRuntime_0047faa1:
    FXCH ST(3)
physicalRuntime_0047faa3:
    FSTP dword ptr [ESP + 0x12c]
physicalRuntime_0047faaa:
    FLD dword ptr [ESP + 0x13c]
physicalRuntime_0047fab1:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_0047fab8:
    FMUL ST(1), ST(0)
physicalRuntime_0047faba:
    FLD dword ptr [ESP + 0x124]
physicalRuntime_0047fac1:
    FLD ST(0)
physicalRuntime_0047fac3:
    FMUL dword ptr [ESP + 0x144]
physicalRuntime_0047faca:
    FADDP ST(3), ST(0)
physicalRuntime_0047facc:
    FLD dword ptr [ESP + 0xaf4]
physicalRuntime_0047fad3:
    FLD dword ptr [ESP + 0x128]
physicalRuntime_0047fada:
    FMUL ST(1), ST(0)
physicalRuntime_0047fadc:
    FXCH ST(1)
physicalRuntime_0047fade:
    FADDP ST(4), ST(0)
physicalRuntime_0047fae0:
    FXCH ST(3)
physicalRuntime_0047fae2:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_0047fae9:
    FLD ST(1)
physicalRuntime_0047faeb:
    FMUL st(0), ST(6)
physicalRuntime_0047faed:
    FLD dword ptr [ESP + 0xb04]
physicalRuntime_0047faf4:
    FMUL st(0), ST(2)
physicalRuntime_0047faf6:
    FADDP ST(1), ST(0)
physicalRuntime_0047faf8:
    FLD ST(5)
physicalRuntime_0047fafa:
    FMUL st(0), ST(4)
physicalRuntime_0047fafc:
    FADDP ST(1), ST(0)
physicalRuntime_0047fafe:
    FSTP dword ptr [ESP + 0x134]
physicalRuntime_0047fb05:
    FXCH ST(1)
physicalRuntime_0047fb07:
    FMUL st(0), ST(3)
physicalRuntime_0047fb09:
    FXCH ST(1)
physicalRuntime_0047fb0b:
    FMUL dword ptr [ESP + 0x138]
physicalRuntime_0047fb12:
    FADDP ST(1), ST(0)
physicalRuntime_0047fb14:
    FXCH ST(1)
physicalRuntime_0047fb16:
    FMUL dword ptr [ESP + 0x148]
physicalRuntime_0047fb1d:
    FADDP ST(1), ST(0)
physicalRuntime_0047fb1f:
    FSTP dword ptr [ESP + 0x120]
physicalRuntime_0047fb26:
    FLD dword ptr [ESP + 0x13c]
physicalRuntime_0047fb2d:
    FLD dword ptr [ESP + 0x114]
physicalRuntime_0047fb34:
    FMUL ST(1), ST(0)
physicalRuntime_0047fb36:
    FMUL ST(4), ST(0)
physicalRuntime_0047fb38:
    FLD dword ptr [ESP + 0x144]
physicalRuntime_0047fb3f:
    FXCH ST(3)
physicalRuntime_0047fb41:
    FMULP ST(1), ST(0)
physicalRuntime_0047fb43:
    FLD dword ptr [ESP + 0x118]
physicalRuntime_0047fb4a:
    FMUL ST(3), ST(0)
physicalRuntime_0047fb4c:
    FXCH ST(3)
physicalRuntime_0047fb4e:
    FADDP ST(2), ST(0)
physicalRuntime_0047fb50:
    FLD dword ptr [ESP + 0xaf4]
physicalRuntime_0047fb57:
    FLD dword ptr [ESP + 0x11c]
physicalRuntime_0047fb5e:
    FMUL ST(1), ST(0)
physicalRuntime_0047fb60:
    FXCH ST(1)
physicalRuntime_0047fb62:
    FADDP ST(3), ST(0)
physicalRuntime_0047fb64:
    FMUL ST(4), ST(0)
physicalRuntime_0047fb66:
    FLD dword ptr [ESP + 0xb04]
physicalRuntime_0047fb6d:
    FMUL st(0), ST(4)
physicalRuntime_0047fb6f:
    FADDP ST(6), ST(0)
physicalRuntime_0047fb71:
    FXCH ST(4)
physicalRuntime_0047fb73:
    FADDP ST(5), ST(0)
physicalRuntime_0047fb75:
    FXCH ST(2)
physicalRuntime_0047fb77:
    FMUL dword ptr [ESP + 0x138]
physicalRuntime_0047fb7e:
    FADDP ST(2), ST(0)
physicalRuntime_0047fb80:
    FXCH ST(2)
physicalRuntime_0047fb82:
    FMUL dword ptr [ESP + 0x148]
physicalRuntime_0047fb89:
    FADDP ST(1), ST(0)
physicalRuntime_0047fb8b:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_0047fb92:
    FSUB dword ptr [ESP + 0x110]
physicalRuntime_0047fb99:
    FSTP dword ptr [ESP + 0x8c]
physicalRuntime_0047fba0:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_0047fba7:
    FSUBR dword ptr [ESP + 0xc24]
physicalRuntime_0047fbae:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_0047fbb5:
    FXCH ST(1)
physicalRuntime_0047fbb7:
    FSUBR dword ptr [ESP + 0xc28]
physicalRuntime_0047fbbe:
    FSTP dword ptr [ESP + 0x13c]
physicalRuntime_0047fbc5:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_0047fbcc:
    FSUBR dword ptr [ESP + 0xc2c]
physicalRuntime_0047fbd3:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_0047fbda:
    FLD dword ptr [ESP + 0x134]
physicalRuntime_0047fbe1:
    FLD dword ptr [ESP + 0x150]
physicalRuntime_0047fbe8:
    FSUBR ST(1), ST(0)
physicalRuntime_0047fbea:
    FSUBRP ST(2), ST(0)
physicalRuntime_0047fbec:
    FSTP dword ptr [ESP + 0x134]
physicalRuntime_0047fbf3:
    FXCH ST(1)
physicalRuntime_0047fbf5:
    FSUBR dword ptr [ESP + 0xc34]
physicalRuntime_0047fbfc:
    FSTP dword ptr [ESP + 0x14c]
physicalRuntime_0047fc03:
    FLD dword ptr [ESP + 0x12c]
physicalRuntime_0047fc0a:
    FSUBR dword ptr [ESP + 0xc38]
physicalRuntime_0047fc11:
    FSTP dword ptr [ESP + 0x12c]
physicalRuntime_0047fc18:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_0047fc1f:
    FSUBR dword ptr [ESP + 0xc3c]
physicalRuntime_0047fc26:
    FSTP dword ptr [ESP + 0x120]
physicalRuntime_0047fc2d:
    FSTP dword ptr [ESP + 0x150]
physicalRuntime_0047fc34:
    FLD dword ptr [ESP + 0xc8c]
physicalRuntime_0047fc3b:
    FST dword ptr [ESP + 0xa8]
physicalRuntime_0047fc42:
    FLD dword ptr [ESP + 0xc98]
physicalRuntime_0047fc49:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047fc4b:
    FST dword ptr [ESP + 0x148]
physicalRuntime_0047fc52:
    FLD dword ptr [ESP + 0xc90]
physicalRuntime_0047fc59:
    FST dword ptr [ESP + 0xa4]
physicalRuntime_0047fc60:
    FLD dword ptr [ESP + 0xc9c]
physicalRuntime_0047fc67:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047fc69:
    FST dword ptr [ESP + 0x144]
physicalRuntime_0047fc70:
    FLD dword ptr [ESP + 0xc94]
physicalRuntime_0047fc77:
    FST dword ptr [ESP + 0xa0]
physicalRuntime_0047fc7e:
    FLD dword ptr [ESP + 0xca0]
physicalRuntime_0047fc85:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047fc87:
    FLD ST(0)
physicalRuntime_0047fc89:
    FXCH ST(1)
physicalRuntime_0047fc8b:
    FST dword ptr [ESP + 0x140]
physicalRuntime_0047fc92:
    FXCH ST(1)
physicalRuntime_0047fc94:
    FCHS
physicalRuntime_0047fc96:
    FLD ST(2)
physicalRuntime_0047fc98:
    MOV dword ptr [ESP + 0xaf0],EAX
physicalRuntime_0047fc9f:
    FCHS
physicalRuntime_0047fca1:
    MOV dword ptr [ESP + 0xae0],EAX
physicalRuntime_0047fca8:
    MOV dword ptr [ESP + 0xad0],EAX
physicalRuntime_0047fcaf:
    FXCH ST(2)
physicalRuntime_0047fcb1:
    FST dword ptr [ESP + 0xad4]
physicalRuntime_0047fcb8:
    FXCH ST(1)
physicalRuntime_0047fcba:
    FST dword ptr [ESP + 0x138]
physicalRuntime_0047fcc1:
    FST dword ptr [ESP + 0xadc]
physicalRuntime_0047fcc8:
    FXCH ST(2)
physicalRuntime_0047fcca:
    FST dword ptr [ESP + 0x130]
physicalRuntime_0047fcd1:
    FSTP dword ptr [ESP + 0xad8]
physicalRuntime_0047fcd8:
    FXCH ST(2)
physicalRuntime_0047fcda:
    FST dword ptr [ESP + 0xae8]
physicalRuntime_0047fce1:
    FXCH ST(3)
physicalRuntime_0047fce3:
    FST dword ptr [ESP + 0xae4]
physicalRuntime_0047fcea:
    FCHS
physicalRuntime_0047fcec:
    FST dword ptr [ESP + 0x128]
physicalRuntime_0047fcf3:
    FSTP dword ptr [ESP + 0xaec]
physicalRuntime_0047fcfa:
    FLD dword ptr [ESP + 0xad0]
physicalRuntime_0047fd01:
    FLD ST(0)
physicalRuntime_0047fd03:
    FLD dword ptr [ESP + 0xbfc]
physicalRuntime_0047fd0a:
    FMUL ST(1), ST(0)
physicalRuntime_0047fd0c:
    FLD dword ptr [ESP + 0xc00]
physicalRuntime_0047fd13:
    FLD ST(0)
physicalRuntime_0047fd15:
    FMUL st(0), ST(5)
physicalRuntime_0047fd17:
    FADDP ST(3), ST(0)
physicalRuntime_0047fd19:
    FXCH ST(1)
physicalRuntime_0047fd1b:
    FMUL st(0), ST(5)
physicalRuntime_0047fd1d:
    FLD dword ptr [ESP + 0xc04]
physicalRuntime_0047fd24:
    FMUL st(0), ST(7)
physicalRuntime_0047fd26:
    FADDP ST(3), ST(0)
physicalRuntime_0047fd28:
    FXCH ST(2)
physicalRuntime_0047fd2a:
    FSTP dword ptr [ESP + 0x124]
physicalRuntime_0047fd31:
    FLD ST(2)
physicalRuntime_0047fd33:
    FMUL dword ptr [ESP + 0xc08]
physicalRuntime_0047fd3a:
    FLD dword ptr [ESP + 0xc0c]
physicalRuntime_0047fd41:
    FMUL st(0), ST(5)
physicalRuntime_0047fd43:
    FADDP ST(1), ST(0)
physicalRuntime_0047fd45:
    FLD dword ptr [ESP + 0xc10]
physicalRuntime_0047fd4c:
    FMUL st(0), ST(7)
physicalRuntime_0047fd4e:
    FADDP ST(1), ST(0)
physicalRuntime_0047fd50:
    FSTP dword ptr [ESP + 0x11c]
physicalRuntime_0047fd57:
    FLD dword ptr [ESP + 0xc14]
physicalRuntime_0047fd5e:
    FMUL ST(3), ST(0)
physicalRuntime_0047fd60:
    FLD dword ptr [ESP + 0xc18]
physicalRuntime_0047fd67:
    FMULP ST(5), ST(0)
physicalRuntime_0047fd69:
    FXCH ST(4)
physicalRuntime_0047fd6b:
    FADDP ST(3), ST(0)
physicalRuntime_0047fd6d:
    FLD dword ptr [ESP + 0xc1c]
physicalRuntime_0047fd74:
    FLD ST(0)
physicalRuntime_0047fd76:
    FMULP ST(7), ST(0)
physicalRuntime_0047fd78:
    FXCH ST(6)
physicalRuntime_0047fd7a:
    FADDP ST(3), ST(0)
physicalRuntime_0047fd7c:
    FXCH ST(2)
physicalRuntime_0047fd7e:
    FSTP dword ptr [ESP + 0x118]
physicalRuntime_0047fd85:
    FLD dword ptr [ESP + 0xae0]
physicalRuntime_0047fd8c:
    FLD ST(0)
physicalRuntime_0047fd8e:
    FMULP ST(3), ST(0)
physicalRuntime_0047fd90:
    FXCH ST(2)
physicalRuntime_0047fd92:
    FADDP ST(1), ST(0)
physicalRuntime_0047fd94:
    FLD dword ptr [ESP + 0xc04]
physicalRuntime_0047fd9b:
    FLD ST(2)
physicalRuntime_0047fd9d:
    FLD dword ptr [ESP + 0x128]
physicalRuntime_0047fda4:
    FMUL ST(2), ST(0)
physicalRuntime_0047fda6:
    FXCH ST(2)
physicalRuntime_0047fda8:
    FADDP ST(3), ST(0)
physicalRuntime_0047fdaa:
    FXCH ST(2)
physicalRuntime_0047fdac:
    FSTP dword ptr [ESP + 0x114]
physicalRuntime_0047fdb3:
    FMUL ST(5), ST(0)
physicalRuntime_0047fdb5:
    FLD dword ptr [ESP + 0xc08]
physicalRuntime_0047fdbc:
    FMUL st(0), ST(5)
physicalRuntime_0047fdbe:
    FLD dword ptr [ESP + 0xc0c]
physicalRuntime_0047fdc5:
    FMUL ST(3), ST(0)
physicalRuntime_0047fdc7:
    FXCH ST(3)
physicalRuntime_0047fdc9:
    FADDP ST(1), ST(0)
physicalRuntime_0047fdcb:
    FLD dword ptr [ESP + 0xc10]
physicalRuntime_0047fdd2:
    FMULP ST(2), ST(0)
physicalRuntime_0047fdd4:
    FADDP ST(1), ST(0)
physicalRuntime_0047fdd6:
    FSTP dword ptr [ESP + 0x110]
physicalRuntime_0047fddd:
    FLD ST(2)
physicalRuntime_0047fddf:
    FMULP ST(4), ST(0)
physicalRuntime_0047fde1:
    FLD dword ptr [ESP + 0xc18]
physicalRuntime_0047fde8:
    FMUL ST(2), ST(0)
physicalRuntime_0047fdea:
    FXCH ST(2)
physicalRuntime_0047fdec:
    FADDP ST(4), ST(0)
physicalRuntime_0047fdee:
    FXCH ST(4)
physicalRuntime_0047fdf0:
    FADDP ST(3), ST(0)
physicalRuntime_0047fdf2:
    FXCH ST(2)
physicalRuntime_0047fdf4:
    FSTP dword ptr [ESP + 0x10c]
physicalRuntime_0047fdfb:
    FLD dword ptr [ESP + 0xbfc]
physicalRuntime_0047fe02:
    FLD dword ptr [ESP + 0x130]
physicalRuntime_0047fe09:
    FMUL ST(1), ST(0)
physicalRuntime_0047fe0b:
    FMUL ST(2), ST(0)
physicalRuntime_0047fe0d:
    FLD dword ptr [ESP + 0xc00]
physicalRuntime_0047fe14:
    FLD dword ptr [ESP + 0x148]
physicalRuntime_0047fe1b:
    FMUL ST(1), ST(0)
physicalRuntime_0047fe1d:
    FXCH ST(1)
physicalRuntime_0047fe1f:
    FADDP ST(3), ST(0)
physicalRuntime_0047fe21:
    FMUL ST(5), ST(0)
physicalRuntime_0047fe23:
    FLD dword ptr [ESP + 0xaf0]
physicalRuntime_0047fe2a:
    FXCH ST(1)
physicalRuntime_0047fe2c:
    FMUL ST(5), ST(0)
physicalRuntime_0047fe2e:
    FXCH ST(5)
physicalRuntime_0047fe30:
    FADDP ST(4), ST(0)
physicalRuntime_0047fe32:
    FLD dword ptr [ESP + 0xc04]
physicalRuntime_0047fe39:
    FMUL st(0), ST(1)
physicalRuntime_0047fe3b:
    FADDP ST(3), ST(0)
physicalRuntime_0047fe3d:
    FXCH ST(2)
physicalRuntime_0047fe3f:
    FSTP dword ptr [ESP + 0x108]
physicalRuntime_0047fe46:
    FLD dword ptr [ESP + 0xc08]
physicalRuntime_0047fe4d:
    FMUL st(0), ST(1)
physicalRuntime_0047fe4f:
    FADDP ST(5), ST(0)
physicalRuntime_0047fe51:
    FLD dword ptr [ESP + 0xc10]
physicalRuntime_0047fe58:
    FMUL st(0), ST(2)
physicalRuntime_0047fe5a:
    FADDP ST(5), ST(0)
physicalRuntime_0047fe5c:
    FXCH ST(4)
physicalRuntime_0047fe5e:
    FSTP dword ptr [ESP + 0x104]
physicalRuntime_0047fe65:
    FMUL dword ptr [ESP + 0xc1c]
physicalRuntime_0047fe6c:
    FADDP ST(1), ST(0)
physicalRuntime_0047fe6e:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_0047fe75:
    MOV dword ptr [ESP + 0xacc],EAX
physicalRuntime_0047fe7c:
    MOV dword ptr [ESP + 0xabc],EAX
physicalRuntime_0047fe83:
    MOV dword ptr [ESP + 0xaac],EAX
physicalRuntime_0047fe8a:
    FLD dword ptr [ESP + 0x140]
physicalRuntime_0047fe91:
    FST dword ptr [ESP + 0xab0]
physicalRuntime_0047fe98:
    FLD dword ptr [ESP + 0x138]
physicalRuntime_0047fe9f:
    FST dword ptr [ESP + 0xab8]
physicalRuntime_0047fea6:
    FXCH ST(3)
physicalRuntime_0047fea8:
    FST dword ptr [ESP + 0xab4]
physicalRuntime_0047feaf:
    FLD dword ptr [ESP + 0x144]
physicalRuntime_0047feb6:
    FSTP dword ptr [ESP + 0xac4]
physicalRuntime_0047febd:
    FXCH ST(2)
physicalRuntime_0047febf:
    FST dword ptr [ESP + 0xac0]
physicalRuntime_0047fec6:
    FLD dword ptr [ESP + 0x128]
physicalRuntime_0047fecd:
    FST dword ptr [ESP + 0xac8]
physicalRuntime_0047fed4:
    FLD dword ptr [ESP + 0x118]
physicalRuntime_0047fedb:
    FMUL ST(4), ST(0)
physicalRuntime_0047fedd:
    FLD dword ptr [ESP + 0x11c]
physicalRuntime_0047fee4:
    FLD ST(0)
physicalRuntime_0047fee6:
    FMULP ST(5), ST(0)
physicalRuntime_0047fee8:
    FXCH ST(4)
physicalRuntime_0047feea:
    FADDP ST(5), ST(0)
physicalRuntime_0047feec:
    FLD dword ptr [ESP + 0xaac]
physicalRuntime_0047fef3:
    FLD dword ptr [ESP + 0x124]
physicalRuntime_0047fefa:
    FMUL ST(1), ST(0)
physicalRuntime_0047fefc:
    FXCH ST(1)
physicalRuntime_0047fefe:
    FADDP ST(6), ST(0)
physicalRuntime_0047ff00:
    FXCH ST(5)
physicalRuntime_0047ff02:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_0047ff09:
    FLD ST(0)
physicalRuntime_0047ff0b:
    FMUL st(0), ST(3)
physicalRuntime_0047ff0d:
    FLD dword ptr [ESP + 0xabc]
physicalRuntime_0047ff14:
    FMUL st(0), ST(5)
physicalRuntime_0047ff16:
    FADDP ST(1), ST(0)
physicalRuntime_0047ff18:
    FLD ST(6)
physicalRuntime_0047ff1a:
    FMUL st(0), ST(6)
physicalRuntime_0047ff1c:
    FADDP ST(1), ST(0)
physicalRuntime_0047ff1e:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_0047ff25:
    FXCH ST(1)
physicalRuntime_0047ff27:
    FMULP ST(3), ST(0)
physicalRuntime_0047ff29:
    FLD dword ptr [ESP + 0xacc]
physicalRuntime_0047ff30:
    FMUL ST(1), ST(0)
physicalRuntime_0047ff32:
    FXCH ST(3)
physicalRuntime_0047ff34:
    FADDP ST(1), ST(0)
physicalRuntime_0047ff36:
    FXCH ST(3)
physicalRuntime_0047ff38:
    FMUL dword ptr [ESP + 0x144]
physicalRuntime_0047ff3f:
    FADDP ST(3), ST(0)
physicalRuntime_0047ff41:
    FXCH ST(2)
physicalRuntime_0047ff43:
    FSTP dword ptr [ESP + 0x118]
physicalRuntime_0047ff4a:
    FLD dword ptr [ESP + 0x130]
physicalRuntime_0047ff51:
    FLD dword ptr [ESP + 0x10c]
physicalRuntime_0047ff58:
    FMUL ST(1), ST(0)
physicalRuntime_0047ff5a:
    FLD dword ptr [ESP + 0x110]
physicalRuntime_0047ff61:
    FLD ST(0)
physicalRuntime_0047ff63:
    FMUL dword ptr [ESP + 0x140]
physicalRuntime_0047ff6a:
    FADDP ST(3), ST(0)
physicalRuntime_0047ff6c:
    FLD dword ptr [ESP + 0xaac]
physicalRuntime_0047ff73:
    FLD dword ptr [ESP + 0x114]
physicalRuntime_0047ff7a:
    FMUL ST(1), ST(0)
physicalRuntime_0047ff7c:
    FXCH ST(1)
physicalRuntime_0047ff7e:
    FADDP ST(4), ST(0)
physicalRuntime_0047ff80:
    FXCH ST(3)
physicalRuntime_0047ff82:
    FSTP dword ptr [ESP + 0x124]
physicalRuntime_0047ff89:
    FLD ST(1)
physicalRuntime_0047ff8b:
    FMUL st(0), ST(5)
physicalRuntime_0047ff8d:
    FLD dword ptr [ESP + 0xabc]
physicalRuntime_0047ff94:
    FMUL st(0), ST(2)
physicalRuntime_0047ff96:
    FADDP ST(1), ST(0)
physicalRuntime_0047ff98:
    FLD ST(6)
physicalRuntime_0047ff9a:
    FMUL st(0), ST(4)
physicalRuntime_0047ff9c:
    FADDP ST(1), ST(0)
physicalRuntime_0047ff9e:
    FSTP dword ptr [ESP + 0x11c]
physicalRuntime_0047ffa5:
    FXCH ST(1)
physicalRuntime_0047ffa7:
    FMUL st(0), ST(3)
physicalRuntime_0047ffa9:
    FXCH ST(1)
physicalRuntime_0047ffab:
    FMUL dword ptr [ESP + 0x128]
physicalRuntime_0047ffb2:
    FADDP ST(1), ST(0)
physicalRuntime_0047ffb4:
    FXCH ST(1)
physicalRuntime_0047ffb6:
    FMUL dword ptr [ESP + 0x144]
physicalRuntime_0047ffbd:
    FADDP ST(1), ST(0)
physicalRuntime_0047ffbf:
    FSTP dword ptr [ESP + 0x10c]
physicalRuntime_0047ffc6:
    FLD dword ptr [ESP + 0x130]
physicalRuntime_0047ffcd:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_0047ffd4:
    FMUL ST(1), ST(0)
physicalRuntime_0047ffd6:
    FMUL ST(3), ST(0)
physicalRuntime_0047ffd8:
    FLD dword ptr [ESP + 0x140]
physicalRuntime_0047ffdf:
    FXCH ST(3)
physicalRuntime_0047ffe1:
    FMULP ST(1), ST(0)
physicalRuntime_0047ffe3:
    FLD dword ptr [ESP + 0x104]
physicalRuntime_0047ffea:
    FMUL ST(3), ST(0)
physicalRuntime_0047ffec:
    FXCH ST(3)
physicalRuntime_0047ffee:
    FADDP ST(2), ST(0)
physicalRuntime_0047fff0:
    FLD dword ptr [ESP + 0xaac]
physicalRuntime_0047fff7:
    FLD dword ptr [ESP + 0x108]
physicalRuntime_0047fffe:
    FMUL ST(1), ST(0)
physicalRuntime_00480000:
    FXCH ST(1)
physicalRuntime_00480002:
    FADDP ST(3), ST(0)
physicalRuntime_00480004:
    FMUL ST(5), ST(0)
physicalRuntime_00480006:
    FLD dword ptr [ESP + 0xabc]
physicalRuntime_0048000d:
    FMUL st(0), ST(4)
physicalRuntime_0048000f:
    FADDP ST(5), ST(0)
physicalRuntime_00480011:
    FXCH ST(5)
physicalRuntime_00480013:
    FADDP ST(4), ST(0)
physicalRuntime_00480015:
    FXCH ST(2)
physicalRuntime_00480017:
    FMUL dword ptr [ESP + 0x128]
physicalRuntime_0048001e:
    FADDP ST(2), ST(0)
physicalRuntime_00480020:
    FXCH ST(3)
physicalRuntime_00480022:
    FMUL dword ptr [ESP + 0x144]
physicalRuntime_00480029:
    FADDP ST(1), ST(0)
physicalRuntime_0048002b:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_00480032:
    FSUB dword ptr [ESP + 0xac]
physicalRuntime_00480039:
    FST dword ptr [ESP + 0x8c]
physicalRuntime_00480040:
    FST dword ptr [ESP + 0xc20]
physicalRuntime_00480047:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_0048004e:
    FSUB dword ptr [ESP + 0x124]
physicalRuntime_00480055:
    FST dword ptr [ESP + 0x9c]
physicalRuntime_0048005c:
    FST dword ptr [ESP + 0xc24]
physicalRuntime_00480063:
    FLD dword ptr [ESP + 0x13c]
physicalRuntime_0048006a:
    FSUBRP ST(5), ST(0)
physicalRuntime_0048006c:
    FXCH ST(4)
physicalRuntime_0048006e:
    FST dword ptr [ESP + 0x13c]
physicalRuntime_00480075:
    FSTP dword ptr [ESP + 0xc28]
physicalRuntime_0048007c:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_00480083:
    FSUB dword ptr [ESP + 0x88]
physicalRuntime_0048008a:
    FST dword ptr [ESP + 0x90]
physicalRuntime_00480091:
    FST dword ptr [ESP + 0xc2c]
physicalRuntime_00480098:
    FLD dword ptr [ESP + 0x134]
physicalRuntime_0048009f:
    FSUB dword ptr [ESP + 0x11c]
physicalRuntime_004800a6:
    FST dword ptr [ESP + 0x134]
physicalRuntime_004800ad:
    FMUL ST(2), ST(0)
physicalRuntime_004800af:
    FST dword ptr [ESP + 0xc30]
physicalRuntime_004800b6:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_004800bd:
    FSUBRP ST(5), ST(0)
physicalRuntime_004800bf:
    FXCH ST(4)
physicalRuntime_004800c1:
    FST dword ptr [ESP + 0x14c]
physicalRuntime_004800c8:
    FST dword ptr [ESP + 0xc34]
physicalRuntime_004800cf:
    FLD dword ptr [ESP + 0x12c]
physicalRuntime_004800d6:
    FSUB dword ptr [ESP + 0x118]
physicalRuntime_004800dd:
    FST dword ptr [ESP + 0x12c]
physicalRuntime_004800e4:
    FSTP dword ptr [ESP + 0xc38]
physicalRuntime_004800eb:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_004800f2:
    FSUB dword ptr [ESP + 0x10c]
physicalRuntime_004800f9:
    FST dword ptr [ESP + 0x120]
physicalRuntime_00480100:
    FST dword ptr [ESP + 0xc3c]
physicalRuntime_00480107:
    FLD dword ptr [ESP + 0x150]
physicalRuntime_0048010e:
    FSUBRP ST(5), ST(0)
physicalRuntime_00480110:
    FLD ST(6)
physicalRuntime_00480112:
    FMULP ST(2), ST(0)
physicalRuntime_00480114:
    FXCH ST(4)
physicalRuntime_00480116:
    FST dword ptr [ESP + 0x150]
physicalRuntime_0048011d:
    FLD ST(2)
physicalRuntime_0048011f:
    FMULP ST(5), ST(0)
physicalRuntime_00480121:
    FST dword ptr [ESP + 0xc40]
physicalRuntime_00480128:
    FMUL st(0), ST(3)
physicalRuntime_0048012a:
    FXCH ST(3)
physicalRuntime_0048012c:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_00480133:
    FST dword ptr [ESP + 0x148]
physicalRuntime_0048013a:
    FXCH ST(3)
physicalRuntime_0048013c:
    FST dword ptr [ESP + 0xac]
physicalRuntime_00480143:
    FLD dword ptr [ESP + 0x12c]
physicalRuntime_0048014a:
    FLD ST(0)
physicalRuntime_0048014c:
    FMULP ST(5), ST(0)
physicalRuntime_0048014e:
    FXCH ST(4)
physicalRuntime_00480150:
    FADDP ST(3), ST(0)
physicalRuntime_00480152:
    FLD dword ptr [ESP + 0x13c]
physicalRuntime_00480159:
    FLD ST(0)
physicalRuntime_0048015b:
    FMULP ST(2), ST(0)
physicalRuntime_0048015d:
    FXCH ST(1)
physicalRuntime_0048015f:
    FADDP ST(3), ST(0)
physicalRuntime_00480161:
    FMUL st(0), ST(4)
physicalRuntime_00480163:
    FMULP ST(3), ST(0)
physicalRuntime_00480165:
    FXCH ST(2)
physicalRuntime_00480167:
    FSUBP ST(1), ST(0)
physicalRuntime_00480169:
    FLD ST(3)
physicalRuntime_0048016b:
    FMULP ST(2), ST(0)
physicalRuntime_0048016d:
    FLD ST(2)
physicalRuntime_0048016f:
    FLD dword ptr [ESP + 0x150]
physicalRuntime_00480176:
    FMUL ST(3), ST(0)
physicalRuntime_00480178:
    FXCH ST(3)
physicalRuntime_0048017a:
    FSUBP ST(2), ST(0)
physicalRuntime_0048017c:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_00480183:
    FLD ST(0)
physicalRuntime_00480185:
    FXCH ST(2)
physicalRuntime_00480187:
    FMUL st(0), ST(4)
physicalRuntime_00480189:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_00480190:
    FMUL ST(3), ST(0)
physicalRuntime_00480192:
    FXCH ST(7)
physicalRuntime_00480194:
    FCHS
physicalRuntime_00480196:
    FXCH ST(3)
physicalRuntime_00480198:
    FMUL dword ptr [ESP + 0x8c]
physicalRuntime_0048019f:
    FSUBP ST(4), ST(0)
physicalRuntime_004801a1:
    FLD ST(6)
physicalRuntime_004801a3:
    FMUL st(0), ST(2)
physicalRuntime_004801a5:
    FSUBP ST(1), ST(0)
physicalRuntime_004801a7:
    FDIV st(0), ST(3)
physicalRuntime_004801a9:
    FSTP dword ptr [ESP + 0x9d4]
physicalRuntime_004801b0:
    FXCH ST(1)
physicalRuntime_004801b2:
    FMUL st(0), ST(3)
physicalRuntime_004801b4:
    FLD dword ptr [ESP + 0x13c]
physicalRuntime_004801bb:
    FMUL ST(6), ST(0)
physicalRuntime_004801bd:
    FXCH ST(6)
physicalRuntime_004801bf:
    FADDP ST(1), ST(0)
physicalRuntime_004801c1:
    FDIV st(0), ST(2)
physicalRuntime_004801c3:
    FXCH ST(4)
physicalRuntime_004801c5:
    FMUL st(0), ST(5)
physicalRuntime_004801c7:
    FXCH ST(4)
physicalRuntime_004801c9:
    FSTP dword ptr [ESP + 0x9d8]
physicalRuntime_004801d0:
    FLD dword ptr [ESP + 0x148]
physicalRuntime_004801d7:
    FSUBRP ST(4), ST(0)
physicalRuntime_004801d9:
    FXCH ST(1)
physicalRuntime_004801db:
    FDIV ST(3), ST(0)
physicalRuntime_004801dd:
    FXCH ST(3)
physicalRuntime_004801df:
    FSTP dword ptr [ESP + 0x9dc]
physicalRuntime_004801e6:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_004801ed:
    FLD ST(0)
physicalRuntime_004801ef:
    FCHS
physicalRuntime_004801f1:
    FMUL st(0), ST(3)
physicalRuntime_004801f3:
    FLD dword ptr [ESP + 0x12c]
physicalRuntime_004801fa:
    FLD ST(0)
physicalRuntime_004801fc:
    FMUL st(0), ST(4)
physicalRuntime_004801fe:
    FADDP ST(2), ST(0)
physicalRuntime_00480200:
    FXCH ST(1)
physicalRuntime_00480202:
    FDIV st(0), ST(5)
physicalRuntime_00480204:
    FLD ST(1)
physicalRuntime_00480206:
    FXCH ST(1)
physicalRuntime_00480208:
    FSTP dword ptr [ESP + 0x9e0]
physicalRuntime_0048020f:
    FMUL st(0), ST(6)
physicalRuntime_00480211:
    FXCH ST(2)
physicalRuntime_00480213:
    FMULP ST(6), ST(0)
physicalRuntime_00480215:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_0048021c:
    FMUL ST(4), ST(0)
physicalRuntime_0048021e:
    FXCH ST(2)
physicalRuntime_00480220:
    FSUBP ST(4), ST(0)
physicalRuntime_00480222:
    FXCH ST(3)
physicalRuntime_00480224:
    FDIV st(0), ST(4)
physicalRuntime_00480226:
    FXCH ST(1)
physicalRuntime_00480228:
    FCHS
physicalRuntime_0048022a:
    FMUL ST(2), ST(0)
physicalRuntime_0048022c:
    FXCH ST(1)
physicalRuntime_0048022e:
    FSTP dword ptr [ESP + 0x9e4]
physicalRuntime_00480235:
    FXCH ST(4)
physicalRuntime_00480237:
    FADDP ST(1), ST(0)
physicalRuntime_00480239:
    FDIV st(0), ST(2)
physicalRuntime_0048023b:
    FXCH ST(3)
physicalRuntime_0048023d:
    FSTP dword ptr [ESP + 0x8c]
physicalRuntime_00480244:
    FXCH ST(2)
physicalRuntime_00480246:
    FSTP dword ptr [ESP + 0x9e8]
physicalRuntime_0048024d:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_00480254:
    FLD dword ptr [ESP + 0x134]
physicalRuntime_0048025b:
    FMUL st(0), ST(3)
physicalRuntime_0048025d:
    MOV ECX,dword ptr [ESP + 0x1c]
physicalRuntime_00480261:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_00480268:
    FSUBRP ST(1), ST(0)
physicalRuntime_0048026a:
    FDIV st(0), ST(2)
physicalRuntime_0048026c:
    FSTP dword ptr [ESP + 0x9ec]
physicalRuntime_00480273:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_0048027a:
    FMULP ST(1), ST(0)
physicalRuntime_0048027c:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_00480283:
    FMUL ST(3), ST(0)
physicalRuntime_00480285:
    FXCH ST(3)
physicalRuntime_00480287:
    FADDP ST(1), ST(0)
physicalRuntime_00480289:
    FDIV st(0), ST(1)
physicalRuntime_0048028b:
    FSTP dword ptr [ESP + 0x9f0]
physicalRuntime_00480292:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_00480299:
    FMULP ST(2), ST(0)
physicalRuntime_0048029b:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_004802a2:
    FSUBRP ST(2), ST(0)
physicalRuntime_004802a4:
    FDIVP ST(1), ST(0)
physicalRuntime_004802a6:
    FSTP dword ptr [ESP + 0x9f4]
physicalRuntime_004802ad:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_004802b4:
    FSUB dword ptr [ESP + 0xa64]
physicalRuntime_004802bb:
    FSTP dword ptr [ESP + 0xa8]
physicalRuntime_004802c2:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_004802c9:
    FSUB dword ptr [ESP + 0xa68]
physicalRuntime_004802d0:
    FSTP dword ptr [ESP + 0xa4]
physicalRuntime_004802d7:
    FLD dword ptr [ESP + 0xa0]
physicalRuntime_004802de:
    FSUB dword ptr [ESP + 0xa6c]
physicalRuntime_004802e5:
    FSTP dword ptr [ESP + 0xa0]
physicalRuntime_004802ec:
    FLD dword ptr [ESP + 0xbcc]
physicalRuntime_004802f3:
    FMUL dword ptr [ESP + 0xd4]
physicalRuntime_004802fa:
    FLD dword ptr [ESP + 0xbd0]
physicalRuntime_00480301:
    FMUL dword ptr [ESP + 0xc8]
physicalRuntime_00480308:
    FADDP ST(1), ST(0)
physicalRuntime_0048030a:
    FLD dword ptr [ESP + 0xbd4]
physicalRuntime_00480311:
    FMUL dword ptr [ESP + 0xbc]
physicalRuntime_00480318:
    FADDP ST(1), ST(0)
physicalRuntime_0048031a:
    FST dword ptr [ESP + 0xb78]
physicalRuntime_00480321:
    FLD dword ptr [ESP + 0xbcc]
physicalRuntime_00480328:
    FMUL dword ptr [ESP + 0xd0]
physicalRuntime_0048032f:
    FLD dword ptr [ESP + 0xbd0]
physicalRuntime_00480336:
    FMUL dword ptr [ESP + 0xc4]
physicalRuntime_0048033d:
    FADDP ST(1), ST(0)
physicalRuntime_0048033f:
    FLD dword ptr [ESP + 0xbd4]
physicalRuntime_00480346:
    FMUL dword ptr [ESP + 0xb8]
physicalRuntime_0048034d:
    FADDP ST(1), ST(0)
physicalRuntime_0048034f:
    FLD ST(0)
physicalRuntime_00480351:
    FXCH ST(1)
physicalRuntime_00480353:
    FST dword ptr [ESP + 0xb7c]
physicalRuntime_0048035a:
    FCHS
physicalRuntime_0048035c:
    FLD dword ptr [ESP + 0xbcc]
physicalRuntime_00480363:
    FMUL dword ptr [ESP + 0xcc]
physicalRuntime_0048036a:
    FLD dword ptr [ESP + 0xbd0]
physicalRuntime_00480371:
    FMUL dword ptr [ESP + 0xc0]
physicalRuntime_00480378:
    FADDP ST(1), ST(0)
physicalRuntime_0048037a:
    FLD dword ptr [ESP + 0xbd4]
physicalRuntime_00480381:
    FMUL dword ptr [ESP + 0xb4]
physicalRuntime_00480388:
    FADDP ST(1), ST(0)
physicalRuntime_0048038a:
    FLD ST(0)
physicalRuntime_0048038c:
    FXCH ST(1)
physicalRuntime_0048038e:
    FST dword ptr [ESP + 0xb80]
physicalRuntime_00480395:
    FXCH ST(1)
physicalRuntime_00480397:
    FCHS
physicalRuntime_00480399:
    FLD dword ptr [ESP + 0xc98]
physicalRuntime_004803a0:
    FSUB dword ptr [ESP + 0xc8c]
physicalRuntime_004803a7:
    FLD dword ptr [ESP + 0xc9c]
physicalRuntime_004803ae:
    FXCH ST(1)
physicalRuntime_004803b0:
    FMUL ST(3), ST(0)
physicalRuntime_004803b2:
    FMULP ST(4), ST(0)
physicalRuntime_004803b4:
    FSUB dword ptr [ESP + 0xc90]
physicalRuntime_004803bb:
    FMUL ST(1), ST(0)
physicalRuntime_004803bd:
    FLD dword ptr [ESP + 0xca0]
physicalRuntime_004803c4:
    FSUB dword ptr [ESP + 0xc94]
physicalRuntime_004803cb:
    FMUL ST(5), ST(0)
physicalRuntime_004803cd:
    FXCH ST(5)
physicalRuntime_004803cf:
    FADDP ST(2), ST(0)
physicalRuntime_004803d1:
    FLD ST(5)
physicalRuntime_004803d3:
    FCHS
physicalRuntime_004803d5:
    FMULP ST(5), ST(0)
physicalRuntime_004803d7:
    FXCH ST(4)
physicalRuntime_004803d9:
    FADDP ST(2), ST(0)
physicalRuntime_004803db:
    FXCH ST(3)
physicalRuntime_004803dd:
    FMULP ST(4), ST(0)
physicalRuntime_004803df:
    FXCH ST(3)
physicalRuntime_004803e1:
    FADDP ST(1), ST(0)
physicalRuntime_004803e3:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_004803ea:
    FADDP ST(2), ST(0)
physicalRuntime_004803ec:
    FXCH ST(1)
physicalRuntime_004803ee:
    FSTP dword ptr [ESP + 0xa8]
physicalRuntime_004803f5:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_004803fc:
    FADDP ST(2), ST(0)
physicalRuntime_004803fe:
    FXCH ST(1)
physicalRuntime_00480400:
    FSTP dword ptr [ESP + 0xa4]
physicalRuntime_00480407:
    FLD dword ptr [ESP + 0xa0]
physicalRuntime_0048040e:
    FADDP ST(1), ST(0)
physicalRuntime_00480410:
    FSTP dword ptr [ESP + 0xa0]
physicalRuntime_00480417:
    FLD dword ptr [ESP + 0xcf4]
physicalRuntime_0048041e:
    FSUB dword ptr [ESP + 0xa88]
physicalRuntime_00480425:
    FSTP dword ptr [ESP + 0x150]
physicalRuntime_0048042c:
    FLD dword ptr [ESP + 0xcf8]
physicalRuntime_00480433:
    FSUB dword ptr [ESP + 0xa8c]
physicalRuntime_0048043a:
    FSTP dword ptr [ESP + 0x14c]
physicalRuntime_00480441:
    FLD dword ptr [ESP + 0xcfc]
physicalRuntime_00480448:
    FSUB dword ptr [ESP + 0xa90]
physicalRuntime_0048044f:
    FSTP dword ptr [ESP + 0x148]
physicalRuntime_00480456:
    FLD dword ptr [ESP + 0xbfc]
physicalRuntime_0048045d:
    FMUL dword ptr [ESP + 0xbd8]
physicalRuntime_00480464:
    FLD dword ptr [ESP + 0xc08]
physicalRuntime_0048046b:
    FMUL dword ptr [ESP + 0xbdc]
physicalRuntime_00480472:
    FADDP ST(1), ST(0)
physicalRuntime_00480474:
    FLD dword ptr [ESP + 0xc14]
physicalRuntime_0048047b:
    FMUL dword ptr [ESP + 0xbe0]
physicalRuntime_00480482:
    FADDP ST(1), ST(0)
physicalRuntime_00480484:
    FST dword ptr [ESP + 0xb6c]
physicalRuntime_0048048b:
    FLD dword ptr [ESP + 0xc00]
physicalRuntime_00480492:
    FMUL dword ptr [ESP + 0xbd8]
physicalRuntime_00480499:
    FLD dword ptr [ESP + 0xc0c]
physicalRuntime_004804a0:
    FMUL dword ptr [ESP + 0xbdc]
physicalRuntime_004804a7:
    FADDP ST(1), ST(0)
physicalRuntime_004804a9:
    FLD dword ptr [ESP + 0xc18]
physicalRuntime_004804b0:
    FMUL dword ptr [ESP + 0xbe0]
physicalRuntime_004804b7:
    FADDP ST(1), ST(0)
physicalRuntime_004804b9:
    FLD ST(0)
physicalRuntime_004804bb:
    FXCH ST(1)
physicalRuntime_004804bd:
    FST dword ptr [ESP + 0xb70]
physicalRuntime_004804c4:
    FCHS
physicalRuntime_004804c6:
    FLD dword ptr [ESP + 0xc04]
physicalRuntime_004804cd:
    FMUL dword ptr [ESP + 0xbd8]
physicalRuntime_004804d4:
    FLD dword ptr [ESP + 0xc10]
physicalRuntime_004804db:
    FMUL dword ptr [ESP + 0xbdc]
physicalRuntime_004804e2:
    FADDP ST(1), ST(0)
physicalRuntime_004804e4:
    FLD dword ptr [ESP + 0xc1c]
physicalRuntime_004804eb:
    FMUL dword ptr [ESP + 0xbe0]
physicalRuntime_004804f2:
    FADDP ST(1), ST(0)
physicalRuntime_004804f4:
    FLD ST(0)
physicalRuntime_004804f6:
    FXCH ST(1)
physicalRuntime_004804f8:
    FST dword ptr [ESP + 0xb74]
physicalRuntime_004804ff:
    FXCH ST(1)
physicalRuntime_00480501:
    FCHS
physicalRuntime_00480503:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00480505:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_0048050c:
    MOV EAX,dword ptr [ESP + 0xcf0]
physicalRuntime_00480513:
    FSUB dword ptr [ESP + 0xcf4]
physicalRuntime_0048051a:
    FMUL ST(2), ST(0)
physicalRuntime_0048051c:
    FMULP ST(3), ST(0)
physicalRuntime_0048051e:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_00480525:
    FSUB dword ptr [ESP + 0xcf8]
physicalRuntime_0048052c:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_00480533:
    FXCH ST(1)
physicalRuntime_00480535:
    FMUL ST(2), ST(0)
physicalRuntime_00480537:
    FXCH ST(1)
physicalRuntime_00480539:
    FSUB dword ptr [ESP + 0xcfc]
physicalRuntime_00480540:
    FMUL ST(5), ST(0)
physicalRuntime_00480542:
    FXCH ST(5)
physicalRuntime_00480544:
    FADDP ST(2), ST(0)
physicalRuntime_00480546:
    FLD ST(5)
physicalRuntime_00480548:
    FCHS
physicalRuntime_0048054a:
    FMULP ST(5), ST(0)
physicalRuntime_0048054c:
    FXCH ST(4)
physicalRuntime_0048054e:
    FADDP ST(2), ST(0)
physicalRuntime_00480550:
    FXCH ST(3)
physicalRuntime_00480552:
    FMULP ST(4), ST(0)
physicalRuntime_00480554:
    FXCH ST(3)
physicalRuntime_00480556:
    FADDP ST(1), ST(0)
physicalRuntime_00480558:
    FLD dword ptr [ESP + 0x150]
physicalRuntime_0048055f:
    FADDP ST(2), ST(0)
physicalRuntime_00480561:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_00480568:
    FADDP ST(3), ST(0)
physicalRuntime_0048056a:
    FLD dword ptr [ESP + 0x148]
physicalRuntime_00480571:
    FADDP ST(1), ST(0)
physicalRuntime_00480573:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_0048057a:
    FSUBRP ST(2), ST(0)
physicalRuntime_0048057c:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_00480583:
    FSUBRP ST(3), ST(0)
physicalRuntime_00480585:
    FLD dword ptr [ESP + 0xa0]
physicalRuntime_0048058c:
    FSUBRP ST(1), ST(0)
physicalRuntime_0048058e:
    FXCH ST(1)
physicalRuntime_00480590:
    FSTP dword ptr [ESP + 0xa58]
physicalRuntime_00480597:
    FXCH ST(1)
physicalRuntime_00480599:
    FSTP dword ptr [ESP + 0xa5c]
physicalRuntime_004805a0:
    FSTP dword ptr [ESP + 0xa60]
physicalRuntime_004805a7:
    PUSH dword ptr [EAX]
physicalRuntime_004805a9:
    MOV EAX,dword ptr [ESP + 0xcf0]
physicalRuntime_004805b0:
    PUSH dword ptr [EAX]
physicalRuntime_004805b2:
    LEA EAX,[ESP + 0xa60]
physicalRuntime_004805b9:
    PUSH EAX
physicalRuntime_004805ba:
    LEA EAX,[ESP + 0x9e0]
physicalRuntime_004805c1:
    PUSH EAX
physicalRuntime_004805c2:
    LEA EAX,[ESP + 0xc30]
physicalRuntime_004805c9:
    PUSH EAX
physicalRuntime_004805ca:
    LEA EAX,[ESP + 0xc10]
physicalRuntime_004805d1:
    PUSH EAX
physicalRuntime_004805d2:
    LEA EAX,[ESP + 0xbc0]
physicalRuntime_004805d9:
    PUSH EAX
physicalRuntime_004805da:
    LEA EAX,[ESP + 0xbf4]
physicalRuntime_004805e1:
    PUSH EAX
physicalRuntime_004805e2:
    LEA EAX,[ESP + 0xaa8]
physicalRuntime_004805e9:
    PUSH EAX
physicalRuntime_004805ea:
    LEA EAX,[ESP + 0xd18]
physicalRuntime_004805f1:
    PUSH EAX
physicalRuntime_004805f2:
    LEA EAX,[ESP + 0xb70]
physicalRuntime_004805f9:
    PUSH EAX
physicalRuntime_004805fa:
    LEA EAX,[ESP + 0xcc4]
physicalRuntime_00480601:
    PUSH EAX
physicalRuntime_00480602:
    LEA EAX,[ESP + 0xcec]
physicalRuntime_00480609:
    PUSH EAX
physicalRuntime_0048060a:
    MOV EAX,dword ptr [ESP + 0x54]
physicalRuntime_0048060e:
    PUSH EAX
physicalRuntime_0048060f:
    PUSH ESI
physicalRuntime_00480610:
    PUSH EDI
physicalRuntime_00480611:
    MOV EAX,dword ptr [ESP + 0x70]
physicalRuntime_00480615:
    PUSH EAX
physicalRuntime_00480616:
    LEA EAX,[ESP + 0xd0c]
physicalRuntime_0048061d:
    PUSH EAX
physicalRuntime_0048061e:
    CALL dword ptr [EDX + 0x34]
physicalRuntime_00480621:
    FLD dword ptr [ESP + 0xccc]
physicalRuntime_00480628:
    MOV EAX,dword ptr [ESP + 0x48]
physicalRuntime_0048062c:
    FMUL dword ptr [physicalRuntimeConstant008faad4]
physicalRuntime_00480632:
    TEST EAX,EAX
physicalRuntime_00480634:
    FST dword ptr [ESP + 0xccc]
physicalRuntime_0048063b:
    MOV dword ptr [ESP + 0xe4],EAX
physicalRuntime_00480642:
    JZ physicalRuntime_00480648
physicalRuntime_00480644:
    FSTP ST(0)
physicalRuntime_00480646:
    JMP physicalRuntime_0048068f
physicalRuntime_00480648:
    FLD dword ptr [ESP + 0xcc8]
physicalRuntime_0048064f:
    FMUL st(0), ST(0)
physicalRuntime_00480651:
    FXCH ST(1)
physicalRuntime_00480653:
    FMUL st(0), ST(0)
physicalRuntime_00480655:
    FLD dword ptr [ESP + 0xcd0]
physicalRuntime_0048065c:
    FXCH ST(1)
physicalRuntime_0048065e:
    FADDP ST(2), ST(0)
physicalRuntime_00480660:
    FMUL st(0), ST(0)
physicalRuntime_00480662:
    FADDP ST(1), ST(0)
physicalRuntime_00480664:
    FCOMP dword ptr [EDI + 0x258]
physicalRuntime_0048066a:
    FNSTSW AX
physicalRuntime_0048066c:
    SAHF
physicalRuntime_0048066d:
    JBE physicalRuntime_0048068f
physicalRuntime_0048066f:
    MOV EAX,dword ptr [EDI]
physicalRuntime_00480671:
    MOV ECX,EDI
physicalRuntime_00480673:
    CALL dword ptr [EAX + 0x7c]
physicalRuntime_00480676:
    DEC dword ptr [ESP + 0x50]
physicalRuntime_0048067a:
    MOV EAX,0x1
physicalRuntime_0048067f:
    MOV dword ptr [ESP + 0x48],EAX
physicalRuntime_00480683:
    MOV EAX,0x1
physicalRuntime_00480688:
    MOV dword ptr [ESP + 0xe4],EAX
physicalRuntime_0048068f:
    MOV EAX,dword ptr [ESP + 0xe4]
physicalRuntime_00480696:
    TEST EAX,EAX
physicalRuntime_00480698:
    JZ physicalRuntime_0048078c
physicalRuntime_0048069e:
    FLD dword ptr [ESP + 0xc98]
physicalRuntime_004806a5:
    FSUB dword ptr [ESP + 0xcbc]
physicalRuntime_004806ac:
    FLD dword ptr [ESP + 0xc9c]
physicalRuntime_004806b3:
    FSUB dword ptr [ESP + 0xcc0]
physicalRuntime_004806ba:
    FLD dword ptr [ESP + 0xca0]
physicalRuntime_004806c1:
    FSUB dword ptr [ESP + 0xcc4]
physicalRuntime_004806c8:
    FXCH ST(2)
physicalRuntime_004806ca:
    FST dword ptr [ESP + 0xb3c]
physicalRuntime_004806d1:
    FXCH ST(1)
physicalRuntime_004806d3:
    FST dword ptr [ESP + 0xb40]
physicalRuntime_004806da:
    FXCH ST(2)
physicalRuntime_004806dc:
    FST dword ptr [ESP + 0xb44]
physicalRuntime_004806e3:
    FLD dword ptr [ESP + 0x9d4]
physicalRuntime_004806ea:
    FMULP ST(2), ST(0)
physicalRuntime_004806ec:
    FLD dword ptr [ESP + 0x9e0]
physicalRuntime_004806f3:
    FMULP ST(3), ST(0)
physicalRuntime_004806f5:
    FXCH ST(2)
physicalRuntime_004806f7:
    FADDP ST(1), ST(0)
physicalRuntime_004806f9:
    FLD dword ptr [ESP + 0x9ec]
physicalRuntime_00480700:
    FMULP ST(2), ST(0)
physicalRuntime_00480702:
    FADDP ST(1), ST(0)
physicalRuntime_00480704:
    FST dword ptr [ESP + 0xb0]
physicalRuntime_0048070b:
    FSTP dword ptr [ESP + 0x98c]
physicalRuntime_00480712:
    FLD dword ptr [ESP + 0x9d8]
physicalRuntime_00480719:
    FMUL dword ptr [ESP + 0xb3c]
physicalRuntime_00480720:
    FLD dword ptr [ESP + 0x9e4]
physicalRuntime_00480727:
    FMUL dword ptr [ESP + 0xb40]
physicalRuntime_0048072e:
    FADDP ST(1), ST(0)
physicalRuntime_00480730:
    FLD dword ptr [ESP + 0x9f0]
physicalRuntime_00480737:
    FMUL dword ptr [ESP + 0xb44]
physicalRuntime_0048073e:
    FADDP ST(1), ST(0)
physicalRuntime_00480740:
    FST dword ptr [ESP + 0xac]
physicalRuntime_00480747:
    FSTP dword ptr [ESP + 0x990]
physicalRuntime_0048074e:
    FLD dword ptr [ESP + 0x9dc]
physicalRuntime_00480755:
    FMUL dword ptr [ESP + 0xb3c]
physicalRuntime_0048075c:
    FLD dword ptr [ESP + 0x9e8]
physicalRuntime_00480763:
    FMUL dword ptr [ESP + 0xb40]
physicalRuntime_0048076a:
    FADDP ST(1), ST(0)
physicalRuntime_0048076c:
    FLD dword ptr [ESP + 0x9f4]
physicalRuntime_00480773:
    FMUL dword ptr [ESP + 0xb44]
physicalRuntime_0048077a:
    FADDP ST(1), ST(0)
physicalRuntime_0048077c:
    FST dword ptr [ESP + 0xa8]
physicalRuntime_00480783:
    FSTP dword ptr [ESP + 0x994]
physicalRuntime_0048078a:
    JMP physicalRuntime_004807da
physicalRuntime_0048078c:
    FLD dword ptr [ESP + 0xc98]
physicalRuntime_00480793:
    FSUB dword ptr [ESP + 0xcbc]
physicalRuntime_0048079a:
    FLD dword ptr [ESP + 0xc9c]
physicalRuntime_004807a1:
    FSUB dword ptr [ESP + 0xcc0]
physicalRuntime_004807a8:
    FLD dword ptr [ESP + 0xca0]
physicalRuntime_004807af:
    FSUB dword ptr [ESP + 0xcc4]
physicalRuntime_004807b6:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_004807bd:
    FDIV ST(3), ST(0)
physicalRuntime_004807bf:
    FDIV ST(2), ST(0)
physicalRuntime_004807c1:
    FXCH ST(3)
physicalRuntime_004807c3:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_004807ca:
    FDIVRP ST(2), ST(0)
physicalRuntime_004807cc:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_004807d3:
    FSTP dword ptr [ESP + 0xa8]
physicalRuntime_004807da:
    FLD dword ptr [ESP + 0xcc8]
physicalRuntime_004807e1:
    FCHS
physicalRuntime_004807e3:
    MOV ECX,dword ptr [ESP + 0x1c]
physicalRuntime_004807e7:
    FLD dword ptr [ESP + 0xccc]
physicalRuntime_004807ee:
    FCHS
physicalRuntime_004807f0:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004807f2:
    FLD dword ptr [ESP + 0xcd0]
physicalRuntime_004807f9:
    FCHS
physicalRuntime_004807fb:
    LEA EAX,[ESP + 0xcc8]
physicalRuntime_00480802:
    FXCH ST(2)
physicalRuntime_00480804:
    FSTP dword ptr [ESP + 0xa4c]
physicalRuntime_0048080b:
    FSTP dword ptr [ESP + 0xa50]
physicalRuntime_00480812:
    FSTP dword ptr [ESP + 0xa54]
physicalRuntime_00480819:
    PUSH EAX
physicalRuntime_0048081a:
    LEA EAX,[ESP + 0xa50]
physicalRuntime_00480821:
    PUSH EAX
physicalRuntime_00480822:
    PUSH EDI
physicalRuntime_00480823:
    CALL dword ptr [EDX + 0x44]
physicalRuntime_00480826:
    FLD dword ptr [ESP + 0xcc8]
physicalRuntime_0048082d:
    FCHS
physicalRuntime_0048082f:
    LEA ECX,[ESP + 0xcc8]
physicalRuntime_00480836:
    FLD dword ptr [ESP + 0xccc]
physicalRuntime_0048083d:
    FCHS
physicalRuntime_0048083f:
    LEA EAX,[ESP + 0xa40]
physicalRuntime_00480846:
    FLD dword ptr [ESP + 0xcd0]
physicalRuntime_0048084d:
    FCHS
physicalRuntime_0048084f:
    FXCH ST(2)
physicalRuntime_00480851:
    FSTP dword ptr [ESP + 0xa40]
physicalRuntime_00480858:
    FSTP dword ptr [ESP + 0xa44]
physicalRuntime_0048085f:
    FSTP dword ptr [ESP + 0xa48]
physicalRuntime_00480866:
    MOV EDX,dword ptr [EDI]
physicalRuntime_00480868:
    PUSH EAX
physicalRuntime_00480869:
    PUSH ECX
physicalRuntime_0048086a:
    MOV EAX,dword ptr [ESP + 0x24]
physicalRuntime_0048086e:
    MOV ECX,EDI
physicalRuntime_00480870:
    PUSH EAX
physicalRuntime_00480871:
    CALL dword ptr [EDX + 0x44]
physicalRuntime_00480874:
    FLD dword ptr [ESP + 0xcc8]
physicalRuntime_0048087b:
    FCHS
physicalRuntime_0048087d:
    LEA ECX,[ESP + 0x950]
physicalRuntime_00480884:
    FLD dword ptr [ESP + 0xccc]
physicalRuntime_0048088b:
    FCHS
physicalRuntime_0048088d:
    LEA EDX,[ESP + 0xa28]
physicalRuntime_00480894:
    FLD dword ptr [ESP + 0xcd0]
physicalRuntime_0048089b:
    FCHS
physicalRuntime_0048089d:
    LEA EAX,[ESP + 0xb48]
physicalRuntime_004808a4:
    FXCH ST(2)
physicalRuntime_004808a6:
    FSTP dword ptr [ESP + 0xa34]
physicalRuntime_004808ad:
    FSTP dword ptr [ESP + 0xa38]
physicalRuntime_004808b4:
    FSTP dword ptr [ESP + 0xa3c]
physicalRuntime_004808bb:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_004808c2:
    FADD dword ptr [ESP + 0xc98]
physicalRuntime_004808c9:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_004808d0:
    FADD dword ptr [ESP + 0xc9c]
physicalRuntime_004808d7:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_004808de:
    FADD dword ptr [ESP + 0xca0]
physicalRuntime_004808e5:
    FXCH ST(2)
physicalRuntime_004808e7:
    FMUL dword ptr [physicalRuntimeConstant008faad0]
physicalRuntime_004808ed:
    FXCH ST(1)
physicalRuntime_004808ef:
    FMUL dword ptr [physicalRuntimeConstant008faad0]
physicalRuntime_004808f5:
    FXCH ST(2)
physicalRuntime_004808f7:
    FMUL dword ptr [physicalRuntimeConstant008faad0]
physicalRuntime_004808fd:
    FXCH ST(1)
physicalRuntime_004808ff:
    FSTP dword ptr [ESP + 0xa28]
physicalRuntime_00480906:
    FXCH ST(1)
physicalRuntime_00480908:
    FSTP dword ptr [ESP + 0xa2c]
physicalRuntime_0048090f:
    FSTP dword ptr [ESP + 0xa30]
physicalRuntime_00480916:
    PUSH EAX
physicalRuntime_00480917:
    PUSH EDX
physicalRuntime_00480918:
    PUSH ECX
physicalRuntime_00480919:
    LEA EAX,[ESP + 0x950]
physicalRuntime_00480920:
    PUSH EAX
physicalRuntime_00480921:
    LEA EAX,[ESP + 0xb58]
physicalRuntime_00480928:
    PUSH EAX
physicalRuntime_00480929:
    LEA EAX,[ESP + 0xa48]
physicalRuntime_00480930:
    PUSH EAX
physicalRuntime_00480931:
    PUSH dword ptr [ESP + 0xd04]
physicalRuntime_00480938:
    PUSH EDI
physicalRuntime_00480939:
    LEA EAX,[ESP + 0xce8]
physicalRuntime_00480940:
    PUSH EAX
physicalRuntime_00480941:
    MOV ECX,dword ptr [ESP + 0x40]
physicalRuntime_00480945:
    MOV EDX,dword ptr [ESP + 0xd14]
physicalRuntime_0048094c:
    CALL physicalRuntimeDependency00482cd4
physicalRuntime_00480951:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_00480958:
    FLD ST(0)
physicalRuntime_0048095a:
    XOR EAX,EAX
physicalRuntime_0048095c:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_00480963:
    FMUL ST(1), ST(0)
physicalRuntime_00480965:
    MOV ECX,dword ptr [ESP + 0x34]
physicalRuntime_00480969:
    FXCH ST(1)
physicalRuntime_0048096b:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_00480972:
    MOV EDX,dword ptr [ESP + 0x38]
physicalRuntime_00480976:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_0048097d:
    FLD ST(0)
physicalRuntime_0048097f:
    FMUL st(0), ST(2)
physicalRuntime_00480981:
    FSTP dword ptr [ESP + 0x8c]
physicalRuntime_00480988:
    FLD ST(0)
physicalRuntime_0048098a:
    FCHS
physicalRuntime_0048098c:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_00480993:
    FLD ST(0)
physicalRuntime_00480995:
    FMULP ST(4), ST(0)
physicalRuntime_00480997:
    FXCH ST(3)
physicalRuntime_00480999:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_004809a0:
    FLD ST(2)
physicalRuntime_004809a2:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_004809a9:
    FXCH ST(4)
physicalRuntime_004809ab:
    FCHS
physicalRuntime_004809ad:
    FXCH ST(4)
physicalRuntime_004809af:
    FSUB dword ptr [ESP + 0xcf4]
physicalRuntime_004809b6:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_004809bd:
    FSUB dword ptr [ESP + 0xcf8]
physicalRuntime_004809c4:
    FMUL ST(2), ST(0)
physicalRuntime_004809c6:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_004809cd:
    FSUB dword ptr [ESP + 0xcfc]
physicalRuntime_004809d4:
    FXCH ST(4)
physicalRuntime_004809d6:
    FST dword ptr [ESP + 0xa4]
physicalRuntime_004809dd:
    FMUL st(0), ST(4)
physicalRuntime_004809df:
    FADDP ST(3), ST(0)
physicalRuntime_004809e1:
    FXCH ST(3)
physicalRuntime_004809e3:
    FMUL st(0), ST(6)
physicalRuntime_004809e5:
    FXCH ST(5)
physicalRuntime_004809e7:
    FST dword ptr [ESP + 0xa0]
physicalRuntime_004809ee:
    FMUL st(0), ST(1)
physicalRuntime_004809f0:
    FADDP ST(5), ST(0)
physicalRuntime_004809f2:
    FXCH ST(5)
physicalRuntime_004809f4:
    FCHS
physicalRuntime_004809f6:
    FXCH ST(3)
physicalRuntime_004809f8:
    FMULP ST(5), ST(0)
physicalRuntime_004809fa:
    FXCH ST(2)
physicalRuntime_004809fc:
    FST dword ptr [ESP + 0x9c]
physicalRuntime_00480a03:
    FMULP ST(1), ST(0)
physicalRuntime_00480a05:
    FADDP ST(3), ST(0)
physicalRuntime_00480a07:
    FST dword ptr [ESP + 0xbf0]
physicalRuntime_00480a0e:
    FXCH ST(1)
physicalRuntime_00480a10:
    FST dword ptr [ESP + 0xbf4]
physicalRuntime_00480a17:
    FXCH ST(2)
physicalRuntime_00480a19:
    FST dword ptr [ESP + 0xbf8]
physicalRuntime_00480a20:
    FLD dword ptr [ESP + 0xbfc]
physicalRuntime_00480a27:
    FMULP ST(2), ST(0)
physicalRuntime_00480a29:
    FLD dword ptr [ESP + 0xc08]
physicalRuntime_00480a30:
    FMULP ST(3), ST(0)
physicalRuntime_00480a32:
    FXCH ST(2)
physicalRuntime_00480a34:
    FADDP ST(1), ST(0)
physicalRuntime_00480a36:
    FLD dword ptr [ESP + 0xc14]
physicalRuntime_00480a3d:
    FMULP ST(2), ST(0)
physicalRuntime_00480a3f:
    FADDP ST(1), ST(0)
physicalRuntime_00480a41:
    FSTP dword ptr [ESP + 0xd0c]
physicalRuntime_00480a48:
    FLD dword ptr [ESP + 0xc00]
physicalRuntime_00480a4f:
    FMUL dword ptr [ESP + 0xbf0]
physicalRuntime_00480a56:
    FLD dword ptr [ESP + 0xc0c]
physicalRuntime_00480a5d:
    FMUL dword ptr [ESP + 0xbf4]
physicalRuntime_00480a64:
    FADDP ST(1), ST(0)
physicalRuntime_00480a66:
    FLD dword ptr [ESP + 0xc18]
physicalRuntime_00480a6d:
    FMUL dword ptr [ESP + 0xbf8]
physicalRuntime_00480a74:
    FADDP ST(1), ST(0)
physicalRuntime_00480a76:
    FSTP dword ptr [ESP + 0xd10]
physicalRuntime_00480a7d:
    FLD dword ptr [ESP + 0xc04]
physicalRuntime_00480a84:
    FMUL dword ptr [ESP + 0xbf0]
physicalRuntime_00480a8b:
    FLD dword ptr [ESP + 0xc10]
physicalRuntime_00480a92:
    FMUL dword ptr [ESP + 0xbf4]
physicalRuntime_00480a99:
    FADDP ST(1), ST(0)
physicalRuntime_00480a9b:
    FLD dword ptr [ESP + 0xc1c]
physicalRuntime_00480aa2:
    FMUL dword ptr [ESP + 0xbf8]
physicalRuntime_00480aa9:
    FADDP ST(1), ST(0)
physicalRuntime_00480aab:
    FSTP dword ptr [ESP + 0xd14]
physicalRuntime_00480ab2:
    FLD dword ptr [ESP + 0xcc8]
physicalRuntime_00480ab9:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_00480ac0:
    FLD ST(0)
physicalRuntime_00480ac2:
    FMUL st(0), ST(2)
physicalRuntime_00480ac4:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_00480acb:
    FLD ST(0)
physicalRuntime_00480acd:
    FLD dword ptr [ESP + 0xccc]
physicalRuntime_00480ad4:
    FMUL ST(1), ST(0)
physicalRuntime_00480ad6:
    FLD ST(0)
physicalRuntime_00480ad8:
    FXCH ST(2)
physicalRuntime_00480ada:
    FSTP dword ptr [ESP + 0x80]
physicalRuntime_00480ae1:
    FXCH ST(1)
physicalRuntime_00480ae3:
    FCHS
physicalRuntime_00480ae5:
    FLD dword ptr [ESP + 0xcd0]
physicalRuntime_00480aec:
    FMUL ST(3), ST(0)
physicalRuntime_00480aee:
    FLD ST(0)
physicalRuntime_00480af0:
    FXCH ST(4)
physicalRuntime_00480af2:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_00480af9:
    FCHS
physicalRuntime_00480afb:
    FLD dword ptr [ESP + 0xcbc]
physicalRuntime_00480b02:
    FSUB dword ptr [ESP + 0xcf4]
physicalRuntime_00480b09:
    FLD dword ptr [ESP + 0xcc0]
physicalRuntime_00480b10:
    FXCH ST(1)
physicalRuntime_00480b12:
    FMUL ST(2), ST(0)
physicalRuntime_00480b14:
    FMULP ST(4), ST(0)
physicalRuntime_00480b16:
    FSUB dword ptr [ESP + 0xcf8]
physicalRuntime_00480b1d:
    FMUL ST(4), ST(0)
physicalRuntime_00480b1f:
    FLD dword ptr [ESP + 0xcc4]
physicalRuntime_00480b26:
    FSUB dword ptr [ESP + 0xcfc]
physicalRuntime_00480b2d:
    FMUL ST(3), ST(0)
physicalRuntime_00480b2f:
    FXCH ST(3)
physicalRuntime_00480b31:
    FADDP ST(5), ST(0)
physicalRuntime_00480b33:
    FXCH ST(2)
physicalRuntime_00480b35:
    FMUL st(0), ST(5)
physicalRuntime_00480b37:
    FADDP ST(1), ST(0)
physicalRuntime_00480b39:
    FXCH ST(4)
physicalRuntime_00480b3b:
    FCHS
physicalRuntime_00480b3d:
    FMULP ST(1), ST(0)
physicalRuntime_00480b3f:
    FADDP ST(1), ST(0)
physicalRuntime_00480b41:
    FXCH ST(1)
physicalRuntime_00480b43:
    FST dword ptr [ESP + 0xbe4]
physicalRuntime_00480b4a:
    FXCH ST(2)
physicalRuntime_00480b4c:
    FST dword ptr [ESP + 0xbe8]
physicalRuntime_00480b53:
    FXCH ST(1)
physicalRuntime_00480b55:
    FST dword ptr [ESP + 0xbec]
physicalRuntime_00480b5c:
    FLD dword ptr [ESP + 0xbfc]
physicalRuntime_00480b63:
    FMULP ST(3), ST(0)
physicalRuntime_00480b65:
    FLD dword ptr [ESP + 0xc08]
physicalRuntime_00480b6c:
    FMULP ST(2), ST(0)
physicalRuntime_00480b6e:
    FXCH ST(1)
physicalRuntime_00480b70:
    FADDP ST(2), ST(0)
physicalRuntime_00480b72:
    FLD dword ptr [ESP + 0xc14]
physicalRuntime_00480b79:
    FMULP ST(1), ST(0)
physicalRuntime_00480b7b:
    FADDP ST(1), ST(0)
physicalRuntime_00480b7d:
    FSTP dword ptr [ESP + 0xd00]
physicalRuntime_00480b84:
    FLD dword ptr [ESP + 0xc00]
physicalRuntime_00480b8b:
    FMUL dword ptr [ESP + 0xbe4]
physicalRuntime_00480b92:
    FLD dword ptr [ESP + 0xc0c]
physicalRuntime_00480b99:
    FMUL dword ptr [ESP + 0xbe8]
physicalRuntime_00480ba0:
    FADDP ST(1), ST(0)
physicalRuntime_00480ba2:
    FLD dword ptr [ESP + 0xc18]
physicalRuntime_00480ba9:
    FMUL dword ptr [ESP + 0xbec]
physicalRuntime_00480bb0:
    FADDP ST(1), ST(0)
physicalRuntime_00480bb2:
    FSTP dword ptr [ESP + 0xd04]
physicalRuntime_00480bb9:
    FLD dword ptr [ESP + 0xc04]
physicalRuntime_00480bc0:
    FMUL dword ptr [ESP + 0xbe4]
physicalRuntime_00480bc7:
    FLD dword ptr [ESP + 0xc10]
physicalRuntime_00480bce:
    FMUL dword ptr [ESP + 0xbe8]
physicalRuntime_00480bd5:
    FADDP ST(1), ST(0)
physicalRuntime_00480bd7:
    FLD dword ptr [ESP + 0xc1c]
physicalRuntime_00480bde:
    FMUL dword ptr [ESP + 0xbec]
physicalRuntime_00480be5:
    FADDP ST(1), ST(0)
physicalRuntime_00480be7:
    FSTP dword ptr [ESP + 0xd08]
physicalRuntime_00480bee:
    CMP dword ptr [EDX + ECX*0x8 + 0x7c],0x0
physicalRuntime_00480bf3:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_00480bfa:
    JLE physicalRuntime_00480dad
physicalRuntime_00480c00:
    MOV dword ptr [ESP + 0xe0],EBX
physicalRuntime_00480c07:
    MOV ECX,EDX
physicalRuntime_00480c09:
    MOV EBX,dword ptr [ESP + 0x34]
physicalRuntime_00480c0d:
    MOV dword ptr [ESP + 0x44],ESI
physicalRuntime_00480c11:
    MOV dword ptr [ESP + 0x4c],EDI
physicalRuntime_00480c15:
    FSTP dword ptr [ESP + 0xa4]
physicalRuntime_00480c1c:
    MOV ESI,dword ptr [ECX + EBX*0x8 + 0x80]
physicalRuntime_00480c23:
    MOV EDX,dword ptr [ESI + EAX*0x4]
physicalRuntime_00480c26:
    MOV EDI,dword ptr [ESP + 0x1c]
physicalRuntime_00480c2a:
    MOV EDI,dword ptr [EDI + 0x1c4]
physicalRuntime_00480c30:
    LEA ESI,[EDX + EDX*0x1]
physicalRuntime_00480c33:
    ADD ESI,ESI
physicalRuntime_00480c35:
    ADD ESI,ESI
physicalRuntime_00480c37:
    ADD EDX,EDX
physicalRuntime_00480c39:
    ADD EDX,EDX
physicalRuntime_00480c3b:
    FLD dword ptr [EDI + ESI*0x8 + 0x20]
physicalRuntime_00480c3f:
    ADD EDX,EDX
physicalRuntime_00480c41:
    FSUB dword ptr [ESP + 0xcf4]
physicalRuntime_00480c48:
    FLD dword ptr [EDI + ESI*0x8 + 0x24]
physicalRuntime_00480c4c:
    FSUB dword ptr [ESP + 0xcf8]
physicalRuntime_00480c53:
    FLD dword ptr [EDI + ESI*0x8 + 0x28]
physicalRuntime_00480c57:
    FSUB dword ptr [ESP + 0xcfc]
physicalRuntime_00480c5e:
    FLD dword ptr [ESP + 0xd10]
physicalRuntime_00480c65:
    FLD dword ptr [ESP + 0xd14]
physicalRuntime_00480c6c:
    FLD ST(0)
physicalRuntime_00480c6e:
    FCHS
physicalRuntime_00480c70:
    FMUL st(0), ST(4)
physicalRuntime_00480c72:
    FLD ST(2)
physicalRuntime_00480c74:
    FMUL st(0), ST(4)
physicalRuntime_00480c76:
    FADDP ST(1), ST(0)
physicalRuntime_00480c78:
    FXCH ST(1)
physicalRuntime_00480c7a:
    FMUL st(0), ST(5)
physicalRuntime_00480c7c:
    FXCH ST(2)
physicalRuntime_00480c7e:
    FCHS
physicalRuntime_00480c80:
    FLD dword ptr [ESP + 0xd0c]
physicalRuntime_00480c87:
    FLD ST(0)
physicalRuntime_00480c89:
    FCHS
physicalRuntime_00480c8b:
    FMUL st(0), ST(5)
physicalRuntime_00480c8d:
    FADDP ST(4), ST(0)
physicalRuntime_00480c8f:
    FXCH ST(1)
physicalRuntime_00480c91:
    FMUL st(0), ST(6)
physicalRuntime_00480c93:
    FXCH ST(1)
physicalRuntime_00480c95:
    FMUL st(0), ST(5)
physicalRuntime_00480c97:
    FADDP ST(1), ST(0)
physicalRuntime_00480c99:
    FXCH ST(1)
physicalRuntime_00480c9b:
    FADD dword ptr [ESP + 0x88]
physicalRuntime_00480ca2:
    FXCH ST(2)
physicalRuntime_00480ca4:
    FADD dword ptr [ESP + 0x8c]
physicalRuntime_00480cab:
    FXCH ST(1)
physicalRuntime_00480cad:
    FADD dword ptr [ESP + 0x90]
physicalRuntime_00480cb4:
    FLD dword ptr [EDI + EDX*0x8 + 0x20]
physicalRuntime_00480cb8:
    FADD st(0), ST(3)
physicalRuntime_00480cba:
    FSTP dword ptr [EDI + EDX*0x8 + 0x20]
physicalRuntime_00480cbe:
    FLD dword ptr [EDI + EDX*0x8 + 0x24]
physicalRuntime_00480cc2:
    FADD st(0), ST(2)
physicalRuntime_00480cc4:
    FSTP dword ptr [EDI + EDX*0x8 + 0x24]
physicalRuntime_00480cc8:
    FLD dword ptr [EDI + EDX*0x8 + 0x28]
physicalRuntime_00480ccc:
    FADD st(0), ST(1)
physicalRuntime_00480cce:
    FSTP dword ptr [EDI + EDX*0x8 + 0x28]
physicalRuntime_00480cd2:
    MOV EDX,dword ptr [ECX + EBX*0x8 + 0x80]
physicalRuntime_00480cd9:
    MOV ESI,dword ptr [EDX + EAX*0x4]
physicalRuntime_00480cdc:
    ADD ESI,ESI
physicalRuntime_00480cde:
    ADD ESI,ESI
physicalRuntime_00480ce0:
    ADD ESI,ESI
physicalRuntime_00480ce2:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_00480ce6:
    MOV EDX,dword ptr [EDX + 0x1c4]
physicalRuntime_00480cec:
    INC EAX
physicalRuntime_00480ced:
    FXCH ST(2)
physicalRuntime_00480cef:
    FSUB dword ptr [ESP + 0x84]
physicalRuntime_00480cf6:
    FXCH ST(1)
physicalRuntime_00480cf8:
    FSUB dword ptr [ESP + 0x80]
physicalRuntime_00480cff:
    FSTP dword ptr [ESP + 0x150]
physicalRuntime_00480d06:
    FXCH ST(1)
physicalRuntime_00480d08:
    FSUB dword ptr [ESP + 0x94]
physicalRuntime_00480d0f:
    FSTP dword ptr [ESP + 0x14c]
physicalRuntime_00480d16:
    FLD dword ptr [ESP + 0xd08]
physicalRuntime_00480d1d:
    FLD ST(0)
physicalRuntime_00480d1f:
    FCHS
physicalRuntime_00480d21:
    FMUL st(0), ST(4)
physicalRuntime_00480d23:
    FLD dword ptr [ESP + 0xd04]
physicalRuntime_00480d2a:
    FLD ST(0)
physicalRuntime_00480d2c:
    FMUL st(0), ST(5)
physicalRuntime_00480d2e:
    FADDP ST(2), ST(0)
physicalRuntime_00480d30:
    FXCH ST(2)
physicalRuntime_00480d32:
    FMUL st(0), ST(6)
physicalRuntime_00480d34:
    FXCH ST(2)
physicalRuntime_00480d36:
    FCHS
physicalRuntime_00480d38:
    FXCH ST(1)
physicalRuntime_00480d3a:
    FSTP dword ptr [ESP + 0x148]
physicalRuntime_00480d41:
    FMULP ST(5), ST(0)
physicalRuntime_00480d43:
    FLD dword ptr [ESP + 0xd00]
physicalRuntime_00480d4a:
    FLD ST(0)
physicalRuntime_00480d4c:
    FCHS
physicalRuntime_00480d4e:
    FMULP ST(4), ST(0)
physicalRuntime_00480d50:
    FXCH ST(3)
physicalRuntime_00480d52:
    FADDP ST(1), ST(0)
physicalRuntime_00480d54:
    FXCH ST(3)
physicalRuntime_00480d56:
    FMULP ST(2), ST(0)
physicalRuntime_00480d58:
    FXCH ST(1)
physicalRuntime_00480d5a:
    FADDP ST(3), ST(0)
physicalRuntime_00480d5c:
    FSUB dword ptr [ESP + 0x148]
physicalRuntime_00480d63:
    FLD dword ptr [ESP + 0x150]
physicalRuntime_00480d6a:
    FSUBRP ST(2), ST(0)
physicalRuntime_00480d6c:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_00480d73:
    FSUBRP ST(3), ST(0)
physicalRuntime_00480d75:
    FADD dword ptr [EDX + ESI*0x8 + 0x2c]
physicalRuntime_00480d79:
    FSTP dword ptr [EDX + ESI*0x8 + 0x2c]
physicalRuntime_00480d7d:
    FADD dword ptr [EDX + ESI*0x8 + 0x30]
physicalRuntime_00480d81:
    FSTP dword ptr [EDX + ESI*0x8 + 0x30]
physicalRuntime_00480d85:
    FADD dword ptr [EDX + ESI*0x8 + 0x34]
physicalRuntime_00480d89:
    FSTP dword ptr [EDX + ESI*0x8 + 0x34]
physicalRuntime_00480d8d:
    CMP EAX,dword ptr [ECX + EBX*0x8 + 0x7c]
physicalRuntime_00480d91:
    JL physicalRuntime_00480c1c
physicalRuntime_00480d97:
    MOV EBX,dword ptr [ESP + 0xe0]
physicalRuntime_00480d9e:
    MOV ESI,dword ptr [ESP + 0x44]
physicalRuntime_00480da2:
    MOV EDI,dword ptr [ESP + 0x4c]
physicalRuntime_00480da6:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_00480dad:
    MOV EAX,dword ptr [ESP + 0xe4]
physicalRuntime_00480db4:
    TEST EAX,EAX
physicalRuntime_00480db6:
    JNZ physicalRuntime_00480dbf
physicalRuntime_00480db8:
    FSTP ST(0)
physicalRuntime_00480dba:
    JMP physicalRuntime_0048122d
physicalRuntime_00480dbf:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_00480dc6:
    FCHS
physicalRuntime_00480dc8:
    XOR ECX,ECX
physicalRuntime_00480dca:
    FST dword ptr [ESP + 0x98]
physicalRuntime_00480dd1:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_00480dd8:
    FLD ST(0)
physicalRuntime_00480dda:
    FMUL st(0), ST(2)
physicalRuntime_00480ddc:
    FSTP dword ptr [ESP + 0x8c]
physicalRuntime_00480de3:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_00480dea:
    FLD ST(0)
physicalRuntime_00480dec:
    FMUL st(0), ST(3)
physicalRuntime_00480dee:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_00480df5:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_00480dfc:
    FLD ST(0)
physicalRuntime_00480dfe:
    FMULP ST(4), ST(0)
physicalRuntime_00480e00:
    FXCH ST(3)
physicalRuntime_00480e02:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_00480e09:
    FLD dword ptr [ESP + 0xc98]
physicalRuntime_00480e10:
    FSUB dword ptr [ESP + 0xc8c]
physicalRuntime_00480e17:
    FMUL ST(3), ST(0)
physicalRuntime_00480e19:
    FMULP ST(4), ST(0)
physicalRuntime_00480e1b:
    FLD dword ptr [ESP + 0xc9c]
physicalRuntime_00480e22:
    FSUB dword ptr [ESP + 0xc90]
physicalRuntime_00480e29:
    FLD dword ptr [ESP + 0xca0]
physicalRuntime_00480e30:
    FXCH ST(1)
physicalRuntime_00480e32:
    FMUL ST(3), ST(0)
physicalRuntime_00480e34:
    FXCH ST(3)
physicalRuntime_00480e36:
    FADDP ST(5), ST(0)
physicalRuntime_00480e38:
    FSUB dword ptr [ESP + 0xc94]
physicalRuntime_00480e3f:
    FMUL ST(1), ST(0)
physicalRuntime_00480e41:
    FLD dword ptr [ESP + 0xa0]
physicalRuntime_00480e48:
    FMULP ST(3), ST(0)
physicalRuntime_00480e4a:
    FXCH ST(1)
physicalRuntime_00480e4c:
    FADDP ST(2), ST(0)
physicalRuntime_00480e4e:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_00480e55:
    FMULP ST(1), ST(0)
physicalRuntime_00480e57:
    FADDP ST(2), ST(0)
physicalRuntime_00480e59:
    FST dword ptr [ESP + 0xa04]
physicalRuntime_00480e60:
    FXCH ST(1)
physicalRuntime_00480e62:
    FST dword ptr [ESP + 0xa08]
physicalRuntime_00480e69:
    FXCH ST(2)
physicalRuntime_00480e6b:
    FST dword ptr [ESP + 0xa0c]
physicalRuntime_00480e72:
    FXCH ST(1)
physicalRuntime_00480e74:
    FMUL dword ptr [ESP + 0xd4]
physicalRuntime_00480e7b:
    FXCH ST(2)
physicalRuntime_00480e7d:
    FMUL dword ptr [ESP + 0xc8]
physicalRuntime_00480e84:
    FADDP ST(2), ST(0)
physicalRuntime_00480e86:
    FMUL dword ptr [ESP + 0xbc]
physicalRuntime_00480e8d:
    FADDP ST(1), ST(0)
physicalRuntime_00480e8f:
    FSTP dword ptr [ESP + 0x908]
physicalRuntime_00480e96:
    FLD dword ptr [ESP + 0xa04]
physicalRuntime_00480e9d:
    FMUL dword ptr [ESP + 0xd0]
physicalRuntime_00480ea4:
    FLD dword ptr [ESP + 0xa08]
physicalRuntime_00480eab:
    FMUL dword ptr [ESP + 0xc4]
physicalRuntime_00480eb2:
    FADDP ST(1), ST(0)
physicalRuntime_00480eb4:
    FLD dword ptr [ESP + 0xa0c]
physicalRuntime_00480ebb:
    FMUL dword ptr [ESP + 0xb8]
physicalRuntime_00480ec2:
    FADDP ST(1), ST(0)
physicalRuntime_00480ec4:
    FSTP dword ptr [ESP + 0x90c]
physicalRuntime_00480ecb:
    FLD dword ptr [ESP + 0xa04]
physicalRuntime_00480ed2:
    FMUL dword ptr [ESP + 0xcc]
physicalRuntime_00480ed9:
    FLD dword ptr [ESP + 0xa08]
physicalRuntime_00480ee0:
    FMUL dword ptr [ESP + 0xc0]
physicalRuntime_00480ee7:
    FADDP ST(1), ST(0)
physicalRuntime_00480ee9:
    FLD dword ptr [ESP + 0xa0c]
physicalRuntime_00480ef0:
    FMUL dword ptr [ESP + 0xb4]
physicalRuntime_00480ef7:
    FADDP ST(1), ST(0)
physicalRuntime_00480ef9:
    FSTP dword ptr [ESP + 0x910]
physicalRuntime_00480f00:
    MOV EAX,dword ptr [ESP + 0x908]
physicalRuntime_00480f07:
    MOV dword ptr [ESP + 0xd0c],EAX
physicalRuntime_00480f0e:
    MOV EAX,dword ptr [ESP + 0x90c]
physicalRuntime_00480f15:
    MOV dword ptr [ESP + 0xd10],EAX
physicalRuntime_00480f1c:
    MOV EAX,dword ptr [ESP + 0x910]
physicalRuntime_00480f23:
    MOV dword ptr [ESP + 0xd14],EAX
physicalRuntime_00480f2a:
    FLD dword ptr [ESP + 0xcc8]
physicalRuntime_00480f31:
    FLD ST(0)
physicalRuntime_00480f33:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_00480f3a:
    FMUL ST(1), ST(0)
physicalRuntime_00480f3c:
    FXCH ST(1)
physicalRuntime_00480f3e:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_00480f45:
    FLD dword ptr [ESP + 0xccc]
physicalRuntime_00480f4c:
    FLD ST(0)
physicalRuntime_00480f4e:
    FMUL st(0), ST(2)
physicalRuntime_00480f50:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_00480f57:
    FLD ST(0)
physicalRuntime_00480f59:
    FXCH ST(1)
physicalRuntime_00480f5b:
    FCHS
physicalRuntime_00480f5d:
    FLD dword ptr [ESP + 0xcd0]
physicalRuntime_00480f64:
    FMUL ST(3), ST(0)
physicalRuntime_00480f66:
    FLD ST(0)
physicalRuntime_00480f68:
    FXCH ST(4)
physicalRuntime_00480f6a:
    FSTP dword ptr [ESP + 0x98]
physicalRuntime_00480f71:
    FXCH ST(3)
physicalRuntime_00480f73:
    FCHS
physicalRuntime_00480f75:
    FLD dword ptr [ESP + 0xc98]
physicalRuntime_00480f7c:
    FSUB dword ptr [ESP + 0xc8c]
physicalRuntime_00480f83:
    FLD dword ptr [ESP + 0xc9c]
physicalRuntime_00480f8a:
    FXCH ST(1)
physicalRuntime_00480f8c:
    FMUL ST(5), ST(0)
physicalRuntime_00480f8e:
    FMULP ST(3), ST(0)
physicalRuntime_00480f90:
    FSUB dword ptr [ESP + 0xc90]
physicalRuntime_00480f97:
    FMUL ST(1), ST(0)
physicalRuntime_00480f99:
    FLD dword ptr [ESP + 0xca0]
physicalRuntime_00480fa0:
    FSUB dword ptr [ESP + 0xc94]
physicalRuntime_00480fa7:
    FMUL ST(4), ST(0)
physicalRuntime_00480fa9:
    FXCH ST(4)
physicalRuntime_00480fab:
    FADDP ST(2), ST(0)
physicalRuntime_00480fad:
    FLD ST(5)
physicalRuntime_00480faf:
    FCHS
physicalRuntime_00480fb1:
    FMULP ST(4), ST(0)
physicalRuntime_00480fb3:
    FXCH ST(3)
physicalRuntime_00480fb5:
    FADDP ST(4), ST(0)
physicalRuntime_00480fb7:
    FXCH ST(2)
physicalRuntime_00480fb9:
    FMULP ST(4), ST(0)
physicalRuntime_00480fbb:
    FADDP ST(3), ST(0)
physicalRuntime_00480fbd:
    FST dword ptr [ESP + 0x9f8]
physicalRuntime_00480fc4:
    FXCH ST(1)
physicalRuntime_00480fc6:
    FST dword ptr [ESP + 0x9fc]
physicalRuntime_00480fcd:
    FXCH ST(2)
physicalRuntime_00480fcf:
    FST dword ptr [ESP + 0xa00]
physicalRuntime_00480fd6:
    FXCH ST(1)
physicalRuntime_00480fd8:
    FMUL dword ptr [ESP + 0xd4]
physicalRuntime_00480fdf:
    FXCH ST(2)
physicalRuntime_00480fe1:
    FMUL dword ptr [ESP + 0xc8]
physicalRuntime_00480fe8:
    FADDP ST(2), ST(0)
physicalRuntime_00480fea:
    FMUL dword ptr [ESP + 0xbc]
physicalRuntime_00480ff1:
    FADDP ST(1), ST(0)
physicalRuntime_00480ff3:
    FSTP dword ptr [ESP + 0x8fc]
physicalRuntime_00480ffa:
    FLD dword ptr [ESP + 0x9f8]
physicalRuntime_00481001:
    FMUL dword ptr [ESP + 0xd0]
physicalRuntime_00481008:
    FLD dword ptr [ESP + 0x9fc]
physicalRuntime_0048100f:
    FMUL dword ptr [ESP + 0xc4]
physicalRuntime_00481016:
    FADDP ST(1), ST(0)
physicalRuntime_00481018:
    FLD dword ptr [ESP + 0xa00]
physicalRuntime_0048101f:
    FMUL dword ptr [ESP + 0xb8]
physicalRuntime_00481026:
    FADDP ST(1), ST(0)
physicalRuntime_00481028:
    FSTP dword ptr [ESP + 0x900]
physicalRuntime_0048102f:
    FLD dword ptr [ESP + 0x9f8]
physicalRuntime_00481036:
    FMUL dword ptr [ESP + 0xcc]
physicalRuntime_0048103d:
    FLD dword ptr [ESP + 0x9fc]
physicalRuntime_00481044:
    FMUL dword ptr [ESP + 0xc0]
physicalRuntime_0048104b:
    FADDP ST(1), ST(0)
physicalRuntime_0048104d:
    FLD dword ptr [ESP + 0xa00]
physicalRuntime_00481054:
    FMUL dword ptr [ESP + 0xb4]
physicalRuntime_0048105b:
    FADDP ST(1), ST(0)
physicalRuntime_0048105d:
    FSTP dword ptr [ESP + 0x904]
physicalRuntime_00481064:
    MOV EAX,dword ptr [ESP + 0x8fc]
physicalRuntime_0048106b:
    MOV dword ptr [ESP + 0xd00],EAX
physicalRuntime_00481072:
    MOV EAX,dword ptr [ESP + 0x900]
physicalRuntime_00481079:
    MOV dword ptr [ESP + 0xd04],EAX
physicalRuntime_00481080:
    MOV EAX,dword ptr [ESP + 0x904]
physicalRuntime_00481087:
    MOV dword ptr [ESP + 0xd08],EAX
physicalRuntime_0048108e:
    MOV EAX,dword ptr [ESP + 0xe8]
physicalRuntime_00481095:
    CMP dword ptr [EBX + EAX*0x1 + 0x7c],0x0
physicalRuntime_0048109a:
    JLE physicalRuntime_0048122d
physicalRuntime_004810a0:
    MOV dword ptr [ESP + 0x44],ESI
physicalRuntime_004810a4:
    MOV EDX,EAX
physicalRuntime_004810a6:
    MOV dword ptr [ESP + 0x4c],EDI
physicalRuntime_004810aa:
    MOV ESI,dword ptr [EBX + EDX*0x1 + 0x80]
physicalRuntime_004810b1:
    MOV EAX,dword ptr [ESI + ECX*0x4]
physicalRuntime_004810b4:
    MOV EDI,dword ptr [ESP + 0x4c]
physicalRuntime_004810b8:
    MOV EDI,dword ptr [EDI + 0x1c4]
physicalRuntime_004810be:
    LEA ESI,[EAX + EAX*0x1]
physicalRuntime_004810c1:
    ADD ESI,ESI
physicalRuntime_004810c3:
    ADD ESI,ESI
physicalRuntime_004810c5:
    ADD EAX,EAX
physicalRuntime_004810c7:
    ADD EAX,EAX
physicalRuntime_004810c9:
    FLD dword ptr [EDI + ESI*0x8 + 0x20]
physicalRuntime_004810cd:
    ADD EAX,EAX
physicalRuntime_004810cf:
    FSUB dword ptr [ESP + 0xc8c]
physicalRuntime_004810d6:
    FLD dword ptr [EDI + ESI*0x8 + 0x24]
physicalRuntime_004810da:
    FSUB dword ptr [ESP + 0xc90]
physicalRuntime_004810e1:
    FLD dword ptr [EDI + ESI*0x8 + 0x28]
physicalRuntime_004810e5:
    FSUB dword ptr [ESP + 0xc94]
physicalRuntime_004810ec:
    FLD dword ptr [ESP + 0xd10]
physicalRuntime_004810f3:
    FLD dword ptr [ESP + 0xd14]
physicalRuntime_004810fa:
    FLD ST(0)
physicalRuntime_004810fc:
    FCHS
physicalRuntime_004810fe:
    FMUL st(0), ST(4)
physicalRuntime_00481100:
    FLD ST(2)
physicalRuntime_00481102:
    FMUL st(0), ST(4)
physicalRuntime_00481104:
    FADDP ST(1), ST(0)
physicalRuntime_00481106:
    FXCH ST(1)
physicalRuntime_00481108:
    FMUL st(0), ST(5)
physicalRuntime_0048110a:
    FXCH ST(2)
physicalRuntime_0048110c:
    FCHS
physicalRuntime_0048110e:
    FLD dword ptr [ESP + 0xd0c]
physicalRuntime_00481115:
    FLD ST(0)
physicalRuntime_00481117:
    FCHS
physicalRuntime_00481119:
    FMUL st(0), ST(5)
physicalRuntime_0048111b:
    FADDP ST(4), ST(0)
physicalRuntime_0048111d:
    FXCH ST(1)
physicalRuntime_0048111f:
    FMUL st(0), ST(6)
physicalRuntime_00481121:
    FXCH ST(1)
physicalRuntime_00481123:
    FMUL st(0), ST(5)
physicalRuntime_00481125:
    FADDP ST(1), ST(0)
physicalRuntime_00481127:
    FXCH ST(1)
physicalRuntime_00481129:
    FADD dword ptr [ESP + 0x8c]
physicalRuntime_00481130:
    FXCH ST(2)
physicalRuntime_00481132:
    FADD dword ptr [ESP + 0x90]
physicalRuntime_00481139:
    FXCH ST(1)
physicalRuntime_0048113b:
    FADD dword ptr [ESP + 0x94]
physicalRuntime_00481142:
    FLD dword ptr [EDI + EAX*0x8 + 0x20]
physicalRuntime_00481146:
    FADD st(0), ST(3)
physicalRuntime_00481148:
    FSTP dword ptr [EDI + EAX*0x8 + 0x20]
physicalRuntime_0048114c:
    FLD dword ptr [EDI + EAX*0x8 + 0x24]
physicalRuntime_00481150:
    FADD st(0), ST(2)
physicalRuntime_00481152:
    FSTP dword ptr [EDI + EAX*0x8 + 0x24]
physicalRuntime_00481156:
    FLD dword ptr [EDI + EAX*0x8 + 0x28]
physicalRuntime_0048115a:
    FADD st(0), ST(1)
physicalRuntime_0048115c:
    FSTP dword ptr [EDI + EAX*0x8 + 0x28]
physicalRuntime_00481160:
    MOV EAX,dword ptr [EBX + EDX*0x1 + 0x80]
physicalRuntime_00481167:
    MOV ESI,dword ptr [EAX + ECX*0x4]
physicalRuntime_0048116a:
    ADD ESI,ESI
physicalRuntime_0048116c:
    ADD ESI,ESI
physicalRuntime_0048116e:
    ADD ESI,ESI
physicalRuntime_00481170:
    MOV EAX,dword ptr [ESP + 0x4c]
physicalRuntime_00481174:
    MOV EAX,dword ptr [EAX + 0x1c4]
physicalRuntime_0048117a:
    INC ECX
physicalRuntime_0048117b:
    FXCH ST(2)
physicalRuntime_0048117d:
    FSUB dword ptr [ESP + 0xac]
physicalRuntime_00481184:
    FXCH ST(1)
physicalRuntime_00481186:
    FSUB dword ptr [ESP + 0xb0]
physicalRuntime_0048118d:
    FSTP dword ptr [ESP + 0x150]
physicalRuntime_00481194:
    FXCH ST(1)
physicalRuntime_00481196:
    FSUB dword ptr [ESP + 0x98]
physicalRuntime_0048119d:
    FSTP dword ptr [ESP + 0x14c]
physicalRuntime_004811a4:
    FLD dword ptr [ESP + 0xd08]
physicalRuntime_004811ab:
    FLD ST(0)
physicalRuntime_004811ad:
    FCHS
physicalRuntime_004811af:
    FMUL st(0), ST(4)
physicalRuntime_004811b1:
    FLD dword ptr [ESP + 0xd04]
physicalRuntime_004811b8:
    FLD ST(0)
physicalRuntime_004811ba:
    FMUL st(0), ST(5)
physicalRuntime_004811bc:
    FADDP ST(2), ST(0)
physicalRuntime_004811be:
    FXCH ST(2)
physicalRuntime_004811c0:
    FMUL st(0), ST(6)
physicalRuntime_004811c2:
    FXCH ST(2)
physicalRuntime_004811c4:
    FCHS
physicalRuntime_004811c6:
    FXCH ST(1)
physicalRuntime_004811c8:
    FSTP dword ptr [ESP + 0x148]
physicalRuntime_004811cf:
    FMULP ST(5), ST(0)
physicalRuntime_004811d1:
    FLD dword ptr [ESP + 0xd00]
physicalRuntime_004811d8:
    FLD ST(0)
physicalRuntime_004811da:
    FCHS
physicalRuntime_004811dc:
    FMULP ST(4), ST(0)
physicalRuntime_004811de:
    FXCH ST(3)
physicalRuntime_004811e0:
    FADDP ST(1), ST(0)
physicalRuntime_004811e2:
    FXCH ST(3)
physicalRuntime_004811e4:
    FMULP ST(2), ST(0)
physicalRuntime_004811e6:
    FXCH ST(1)
physicalRuntime_004811e8:
    FADDP ST(3), ST(0)
physicalRuntime_004811ea:
    FSUB dword ptr [ESP + 0x148]
physicalRuntime_004811f1:
    FLD dword ptr [ESP + 0x150]
physicalRuntime_004811f8:
    FSUBRP ST(2), ST(0)
physicalRuntime_004811fa:
    FLD dword ptr [ESP + 0x14c]
physicalRuntime_00481201:
    FSUBRP ST(3), ST(0)
physicalRuntime_00481203:
    FADD dword ptr [EAX + ESI*0x8 + 0x2c]
physicalRuntime_00481207:
    FSTP dword ptr [EAX + ESI*0x8 + 0x2c]
physicalRuntime_0048120b:
    FADD dword ptr [EAX + ESI*0x8 + 0x30]
physicalRuntime_0048120f:
    FSTP dword ptr [EAX + ESI*0x8 + 0x30]
physicalRuntime_00481213:
    FADD dword ptr [EAX + ESI*0x8 + 0x34]
physicalRuntime_00481217:
    FSTP dword ptr [EAX + ESI*0x8 + 0x34]
physicalRuntime_0048121b:
    CMP ECX,dword ptr [EBX + EDX*0x1 + 0x7c]
physicalRuntime_0048121f:
    JL physicalRuntime_004810aa
physicalRuntime_00481225:
    MOV ESI,dword ptr [ESP + 0x44]
physicalRuntime_00481229:
    MOV EDI,dword ptr [ESP + 0x4c]
physicalRuntime_0048122d:
    MOV ECX,dword ptr [ESP + 0x1c]
physicalRuntime_00481231:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00481233:
    CALL dword ptr [EAX + 0x3c]
physicalRuntime_00481236:
    MOV EAX,dword ptr [ESP + 0xe4]
physicalRuntime_0048123d:
    TEST EAX,EAX
physicalRuntime_0048123f:
    JZ physicalRuntime_00481248
physicalRuntime_00481241:
    MOV EAX,dword ptr [EDI]
physicalRuntime_00481243:
    MOV ECX,EDI
physicalRuntime_00481245:
    CALL dword ptr [EAX + 0x3c]
physicalRuntime_00481248:
    LEA EDX,[ESP + 0xc44]
physicalRuntime_0048124f:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_00481253:
    PUSH dword ptr [EAX + 0x1c4]
physicalRuntime_00481259:
    PUSH EDX
physicalRuntime_0048125a:
    MOV ECX,dword ptr [ESP + 0x44]
physicalRuntime_0048125e:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_00481263:
    FLD dword ptr [ESP + 0xc44]
physicalRuntime_0048126a:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_0048126e:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_00481272:
    FLD dword ptr [EAX + EDX*0x8 + 0xa8]
physicalRuntime_00481279:
    FLD ST(1)
physicalRuntime_0048127b:
    FMUL st(0), ST(1)
physicalRuntime_0048127d:
    FLD dword ptr [ESP + 0xc50]
physicalRuntime_00481284:
    FLD ST(0)
physicalRuntime_00481286:
    FLD dword ptr [EAX + EDX*0x8 + 0xac]
physicalRuntime_0048128d:
    FMUL ST(1), ST(0)
physicalRuntime_0048128f:
    FXCH ST(1)
physicalRuntime_00481291:
    FADDP ST(3), ST(0)
physicalRuntime_00481293:
    FLD dword ptr [ESP + 0xc5c]
physicalRuntime_0048129a:
    FLD ST(0)
physicalRuntime_0048129c:
    FLD ST(1)
physicalRuntime_0048129e:
    FXCH ST(1)
physicalRuntime_004812a0:
    FMUL dword ptr [EAX + EDX*0x8 + 0xb0]
physicalRuntime_004812a7:
    FADDP ST(5), ST(0)
physicalRuntime_004812a9:
    FLD ST(3)
physicalRuntime_004812ab:
    FXCH ST(5)
physicalRuntime_004812ad:
    FSTP dword ptr [ESP + 0x95c]
physicalRuntime_004812b4:
    FLD ST(6)
physicalRuntime_004812b6:
    FMUL dword ptr [EAX + EDX*0x8 + 0xb4]
physicalRuntime_004812bd:
    FXCH ST(5)
physicalRuntime_004812bf:
    FMUL dword ptr [EAX + EDX*0x8 + 0xb8]
physicalRuntime_004812c6:
    FADDP ST(5), ST(0)
physicalRuntime_004812c8:
    FLD ST(1)
physicalRuntime_004812ca:
    FMUL dword ptr [EAX + EDX*0x8 + 0xbc]
physicalRuntime_004812d1:
    FADDP ST(5), ST(0)
physicalRuntime_004812d3:
    FLD ST(6)
physicalRuntime_004812d5:
    FXCH ST(5)
physicalRuntime_004812d7:
    FSTP dword ptr [ESP + 0x968]
physicalRuntime_004812de:
    FLD ST(3)
physicalRuntime_004812e0:
    FXCH ST(5)
physicalRuntime_004812e2:
    FMUL dword ptr [EAX + EDX*0x8 + 0xc0]
physicalRuntime_004812e9:
    FXCH ST(5)
physicalRuntime_004812eb:
    FMUL dword ptr [EAX + EDX*0x8 + 0xc4]
physicalRuntime_004812f2:
    FADDP ST(5), ST(0)
physicalRuntime_004812f4:
    FLD dword ptr [EAX + EDX*0x8 + 0xc8]
physicalRuntime_004812fb:
    FMUL ST(1), ST(0)
physicalRuntime_004812fd:
    FXCH ST(1)
physicalRuntime_004812ff:
    FADDP ST(5), ST(0)
physicalRuntime_00481301:
    FXCH ST(4)
physicalRuntime_00481303:
    FSTP dword ptr [ESP + 0x974]
physicalRuntime_0048130a:
    FLD dword ptr [EAX + EDX*0x8 + 0xcc]
physicalRuntime_00481311:
    FMUL ST(6), ST(0)
physicalRuntime_00481313:
    FXCH ST(6)
physicalRuntime_00481315:
    FADD dword ptr [ESP + 0xc68]
physicalRuntime_0048131c:
    FXCH ST(3)
physicalRuntime_0048131e:
    FMUL dword ptr [EAX + EDX*0x8 + 0xd0]
physicalRuntime_00481325:
    FADDP ST(3), ST(0)
physicalRuntime_00481327:
    FMUL dword ptr [EAX + EDX*0x8 + 0xd4]
physicalRuntime_0048132e:
    FADDP ST(2), ST(0)
physicalRuntime_00481330:
    FXCH ST(1)
physicalRuntime_00481332:
    FSTP dword ptr [ESP + 0x980]
physicalRuntime_00481339:
    FLD dword ptr [ESP + 0xc48]
physicalRuntime_00481340:
    FLD ST(0)
physicalRuntime_00481342:
    FMULP ST(4), ST(0)
physicalRuntime_00481344:
    FLD dword ptr [ESP + 0xc54]
physicalRuntime_0048134b:
    FLD ST(0)
physicalRuntime_0048134d:
    FMULP ST(3), ST(0)
physicalRuntime_0048134f:
    FXCH ST(2)
physicalRuntime_00481351:
    FADDP ST(4), ST(0)
physicalRuntime_00481353:
    FLD ST(1)
physicalRuntime_00481355:
    FLD dword ptr [ESP + 0xc60]
physicalRuntime_0048135c:
    FLD ST(0)
physicalRuntime_0048135e:
    FMUL dword ptr [EAX + EDX*0x8 + 0xb0]
physicalRuntime_00481365:
    FADDP ST(6), ST(0)
physicalRuntime_00481367:
    FLD ST(3)
physicalRuntime_00481369:
    FXCH ST(6)
physicalRuntime_0048136b:
    FSTP dword ptr [ESP + 0x960]
physicalRuntime_00481372:
    FLD ST(2)
physicalRuntime_00481374:
    FMUL dword ptr [EAX + EDX*0x8 + 0xb4]
physicalRuntime_0048137b:
    FXCH ST(6)
physicalRuntime_0048137d:
    FMUL dword ptr [EAX + EDX*0x8 + 0xb8]
physicalRuntime_00481384:
    FADDP ST(6), ST(0)
physicalRuntime_00481386:
    FLD ST(0)
physicalRuntime_00481388:
    FMUL dword ptr [EAX + EDX*0x8 + 0xbc]
physicalRuntime_0048138f:
    FADDP ST(6), ST(0)
physicalRuntime_00481391:
    FLD ST(2)
physicalRuntime_00481393:
    FXCH ST(6)
physicalRuntime_00481395:
    FSTP dword ptr [ESP + 0x96c]
physicalRuntime_0048139c:
    FXCH ST(2)
physicalRuntime_0048139e:
    FMUL st(0), ST(6)
physicalRuntime_004813a0:
    FXCH ST(5)
physicalRuntime_004813a2:
    FMUL dword ptr [EAX + EDX*0x8 + 0xc0]
physicalRuntime_004813a9:
    FLD dword ptr [EAX + EDX*0x8 + 0xc4]
physicalRuntime_004813b0:
    FMUL ST(2), ST(0)
physicalRuntime_004813b2:
    FXCH ST(2)
physicalRuntime_004813b4:
    FADDP ST(1), ST(0)
physicalRuntime_004813b6:
    FLD ST(2)
physicalRuntime_004813b8:
    FMUL st(0), ST(5)
physicalRuntime_004813ba:
    FADDP ST(1), ST(0)
physicalRuntime_004813bc:
    FSTP dword ptr [ESP + 0x978]
physicalRuntime_004813c3:
    FXCH ST(4)
physicalRuntime_004813c5:
    FADD dword ptr [ESP + 0xc6c]
physicalRuntime_004813cc:
    FXCH ST(2)
physicalRuntime_004813ce:
    FMUL dword ptr [EAX + EDX*0x8 + 0xd0]
physicalRuntime_004813d5:
    FADDP ST(2), ST(0)
physicalRuntime_004813d7:
    FMUL dword ptr [EAX + EDX*0x8 + 0xd4]
physicalRuntime_004813de:
    FADDP ST(1), ST(0)
physicalRuntime_004813e0:
    FSTP dword ptr [ESP + 0x984]
physicalRuntime_004813e7:
    FLD dword ptr [ESP + 0xc4c]
physicalRuntime_004813ee:
    FLD dword ptr [ESP + 0xc58]
physicalRuntime_004813f5:
    FMUL ST(3), ST(0)
physicalRuntime_004813f7:
    FLD dword ptr [EAX + EDX*0x8 + 0xa8]
physicalRuntime_004813fe:
    FMUL st(0), ST(2)
physicalRuntime_00481400:
    FLD dword ptr [EAX + EDX*0x8 + 0xac]
physicalRuntime_00481407:
    FMUL st(0), ST(2)
physicalRuntime_00481409:
    FADDP ST(1), ST(0)
physicalRuntime_0048140b:
    FLD dword ptr [ESP + 0xc64]
physicalRuntime_00481412:
    FMUL ST(4), ST(0)
physicalRuntime_00481414:
    FLD dword ptr [EAX + EDX*0x8 + 0xb0]
physicalRuntime_0048141b:
    FMUL st(0), ST(1)
physicalRuntime_0048141d:
    FADDP ST(2), ST(0)
physicalRuntime_0048141f:
    FXCH ST(1)
physicalRuntime_00481421:
    FSTP dword ptr [ESP + 0x964]
physicalRuntime_00481428:
    FLD dword ptr [EAX + EDX*0x8 + 0xb4]
physicalRuntime_0048142f:
    FMUL st(0), ST(3)
physicalRuntime_00481431:
    FLD dword ptr [EAX + EDX*0x8 + 0xb8]
physicalRuntime_00481438:
    FMUL st(0), ST(3)
physicalRuntime_0048143a:
    FADDP ST(1), ST(0)
physicalRuntime_0048143c:
    FLD dword ptr [EAX + EDX*0x8 + 0xbc]
physicalRuntime_00481443:
    FMUL st(0), ST(2)
physicalRuntime_00481445:
    FADDP ST(1), ST(0)
physicalRuntime_00481447:
    FSTP dword ptr [ESP + 0x970]
physicalRuntime_0048144e:
    FLD dword ptr [EAX + EDX*0x8 + 0xc0]
physicalRuntime_00481455:
    FMUL st(0), ST(3)
physicalRuntime_00481457:
    FADDP ST(5), ST(0)
physicalRuntime_00481459:
    FXCH ST(3)
physicalRuntime_0048145b:
    FADDP ST(4), ST(0)
physicalRuntime_0048145d:
    FXCH ST(3)
physicalRuntime_0048145f:
    FSTP dword ptr [ESP + 0x97c]
physicalRuntime_00481466:
    FMULP ST(3), ST(0)
physicalRuntime_00481468:
    FXCH ST(2)
physicalRuntime_0048146a:
    FADD dword ptr [ESP + 0xc70]
physicalRuntime_00481471:
    FXCH ST(1)
physicalRuntime_00481473:
    FMUL dword ptr [EAX + EDX*0x8 + 0xd0]
physicalRuntime_0048147a:
    FADDP ST(1), ST(0)
physicalRuntime_0048147c:
    FXCH ST(1)
physicalRuntime_0048147e:
    FMUL dword ptr [EAX + EDX*0x8 + 0xd4]
physicalRuntime_00481485:
    FADDP ST(1), ST(0)
physicalRuntime_00481487:
    FSTP dword ptr [ESP + 0x988]
physicalRuntime_0048148e:
    MOV EAX,dword ptr [ESP + 0x95c]
physicalRuntime_00481495:
    MOV dword ptr [ESP + 0xc44],EAX
physicalRuntime_0048149c:
    MOV EAX,dword ptr [ESP + 0x960]
physicalRuntime_004814a3:
    MOV dword ptr [ESP + 0xc48],EAX
physicalRuntime_004814aa:
    MOV EAX,dword ptr [ESP + 0x964]
physicalRuntime_004814b1:
    MOV dword ptr [ESP + 0xc4c],EAX
physicalRuntime_004814b8:
    MOV EAX,dword ptr [ESP + 0x968]
physicalRuntime_004814bf:
    MOV dword ptr [ESP + 0xc50],EAX
physicalRuntime_004814c6:
    MOV EAX,dword ptr [ESP + 0x96c]
physicalRuntime_004814cd:
    MOV dword ptr [ESP + 0xc54],EAX
physicalRuntime_004814d4:
    MOV EAX,dword ptr [ESP + 0x970]
physicalRuntime_004814db:
    MOV dword ptr [ESP + 0xc58],EAX
physicalRuntime_004814e2:
    MOV EAX,dword ptr [ESP + 0x974]
physicalRuntime_004814e9:
    MOV dword ptr [ESP + 0xc5c],EAX
physicalRuntime_004814f0:
    MOV EAX,dword ptr [ESP + 0x978]
physicalRuntime_004814f7:
    MOV dword ptr [ESP + 0xc60],EAX
physicalRuntime_004814fe:
    MOV EAX,dword ptr [ESP + 0x97c]
physicalRuntime_00481505:
    MOV dword ptr [ESP + 0xc64],EAX
physicalRuntime_0048150c:
    MOV EAX,dword ptr [ESP + 0x980]
physicalRuntime_00481513:
    MOV dword ptr [ESP + 0xc68],EAX
physicalRuntime_0048151a:
    MOV EAX,dword ptr [ESP + 0x984]
physicalRuntime_00481521:
    MOV dword ptr [ESP + 0xc6c],EAX
physicalRuntime_00481528:
    MOV EAX,dword ptr [ESP + 0x988]
physicalRuntime_0048152f:
    MOV dword ptr [ESP + 0xc70],EAX
physicalRuntime_00481536:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_0048153a:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_0048153e:
    CMP EAX,dword ptr [EDX + 0x22c]
physicalRuntime_00481544:
    JNZ physicalRuntime_004816d9
physicalRuntime_0048154a:
    FLD dword ptr [ESP + 0xc44]
physicalRuntime_00481551:
    FMUL dword ptr [EDX + 0x198]
physicalRuntime_00481557:
    FADD dword ptr [ESP + 0xc68]
physicalRuntime_0048155e:
    FLD dword ptr [ESP + 0xc50]
physicalRuntime_00481565:
    FMUL dword ptr [EDX + 0x19c]
physicalRuntime_0048156b:
    FADDP ST(1), ST(0)
physicalRuntime_0048156d:
    FLD dword ptr [ESP + 0xc5c]
physicalRuntime_00481574:
    FMUL dword ptr [EDX + 0x1a0]
physicalRuntime_0048157a:
    FADDP ST(1), ST(0)
physicalRuntime_0048157c:
    FSTP dword ptr [ESP + 0x920]
physicalRuntime_00481583:
    FLD dword ptr [ESP + 0xc48]
physicalRuntime_0048158a:
    FMUL dword ptr [EDX + 0x198]
physicalRuntime_00481590:
    FADD dword ptr [ESP + 0xc6c]
physicalRuntime_00481597:
    FLD dword ptr [ESP + 0xc54]
physicalRuntime_0048159e:
    FMUL dword ptr [EDX + 0x19c]
physicalRuntime_004815a4:
    FADDP ST(1), ST(0)
physicalRuntime_004815a6:
    FLD dword ptr [ESP + 0xc60]
physicalRuntime_004815ad:
    FMUL dword ptr [EDX + 0x1a0]
physicalRuntime_004815b3:
    FADDP ST(1), ST(0)
physicalRuntime_004815b5:
    FSTP dword ptr [ESP + 0x924]
physicalRuntime_004815bc:
    FLD dword ptr [ESP + 0xc4c]
physicalRuntime_004815c3:
    FMUL dword ptr [EDX + 0x198]
physicalRuntime_004815c9:
    FADD dword ptr [ESP + 0xc70]
physicalRuntime_004815d0:
    FLD dword ptr [ESP + 0xc58]
physicalRuntime_004815d7:
    FMUL dword ptr [EDX + 0x19c]
physicalRuntime_004815dd:
    FADDP ST(1), ST(0)
physicalRuntime_004815df:
    FLD dword ptr [ESP + 0xc64]
physicalRuntime_004815e6:
    FMUL dword ptr [EDX + 0x1a0]
physicalRuntime_004815ec:
    FADDP ST(1), ST(0)
physicalRuntime_004815ee:
    FSTP dword ptr [ESP + 0x928]
physicalRuntime_004815f5:
    MOV EAX,dword ptr [ESP + 0x920]
physicalRuntime_004815fc:
    MOV dword ptr [EDX + 0x180],EAX
physicalRuntime_00481602:
    MOV EAX,dword ptr [ESP + 0x924]
physicalRuntime_00481609:
    MOV dword ptr [EDX + 0x184],EAX
physicalRuntime_0048160f:
    MOV EAX,dword ptr [ESP + 0x928]
physicalRuntime_00481616:
    MOV dword ptr [EDX + 0x188],EAX
physicalRuntime_0048161c:
    FLD dword ptr [ESP + 0xc44]
physicalRuntime_00481623:
    FMUL dword ptr [EDX + 0x1a4]
physicalRuntime_00481629:
    FLD dword ptr [ESP + 0xc50]
physicalRuntime_00481630:
    FMUL dword ptr [EDX + 0x1a8]
physicalRuntime_00481636:
    FADDP ST(1), ST(0)
physicalRuntime_00481638:
    FLD dword ptr [ESP + 0xc5c]
physicalRuntime_0048163f:
    FMUL dword ptr [EDX + 0x1ac]
physicalRuntime_00481645:
    FADDP ST(1), ST(0)
physicalRuntime_00481647:
    FSTP dword ptr [ESP + 0x914]
physicalRuntime_0048164e:
    FLD dword ptr [ESP + 0xc48]
physicalRuntime_00481655:
    FMUL dword ptr [EDX + 0x1a4]
physicalRuntime_0048165b:
    FLD dword ptr [ESP + 0xc54]
physicalRuntime_00481662:
    FMUL dword ptr [EDX + 0x1a8]
physicalRuntime_00481668:
    FADDP ST(1), ST(0)
physicalRuntime_0048166a:
    FLD dword ptr [ESP + 0xc60]
physicalRuntime_00481671:
    FMUL dword ptr [EDX + 0x1ac]
physicalRuntime_00481677:
    FADDP ST(1), ST(0)
physicalRuntime_00481679:
    FSTP dword ptr [ESP + 0x918]
physicalRuntime_00481680:
    FLD dword ptr [ESP + 0xc4c]
physicalRuntime_00481687:
    FMUL dword ptr [EDX + 0x1a4]
physicalRuntime_0048168d:
    FLD dword ptr [ESP + 0xc58]
physicalRuntime_00481694:
    FMUL dword ptr [EDX + 0x1a8]
physicalRuntime_0048169a:
    FADDP ST(1), ST(0)
physicalRuntime_0048169c:
    FLD dword ptr [ESP + 0xc64]
physicalRuntime_004816a3:
    FMUL dword ptr [EDX + 0x1ac]
physicalRuntime_004816a9:
    FADDP ST(1), ST(0)
physicalRuntime_004816ab:
    FSTP dword ptr [ESP + 0x91c]
physicalRuntime_004816b2:
    MOV EAX,dword ptr [ESP + 0x914]
physicalRuntime_004816b9:
    MOV dword ptr [EDX + 0x18c],EAX
physicalRuntime_004816bf:
    MOV EAX,dword ptr [ESP + 0x918]
physicalRuntime_004816c6:
    MOV dword ptr [EDX + 0x190],EAX
physicalRuntime_004816cc:
    MOV EAX,dword ptr [ESP + 0x91c]
physicalRuntime_004816d3:
    MOV dword ptr [EDX + 0x194],EAX
physicalRuntime_004816d9:
    MOV ECX,dword ptr [ESP + 0xc44]
physicalRuntime_004816e0:
    MOV EAX,dword ptr [ESP + 0x34]
physicalRuntime_004816e4:
    MOV EDX,dword ptr [ESP + 0x38]
physicalRuntime_004816e8:
    MOV dword ptr [EDX + EAX*0x8 + 0x40],ECX
physicalRuntime_004816ec:
    MOV ECX,dword ptr [ESP + 0xc48]
physicalRuntime_004816f3:
    MOV dword ptr [EDX + EAX*0x8 + 0x44],ECX
physicalRuntime_004816f7:
    MOV ECX,dword ptr [ESP + 0xc4c]
physicalRuntime_004816fe:
    MOV dword ptr [EDX + EAX*0x8 + 0x48],ECX
physicalRuntime_00481702:
    MOV ECX,dword ptr [ESP + 0xc50]
physicalRuntime_00481709:
    MOV dword ptr [EDX + EAX*0x8 + 0x4c],ECX
physicalRuntime_0048170d:
    MOV ECX,dword ptr [ESP + 0xc54]
physicalRuntime_00481714:
    MOV dword ptr [EDX + EAX*0x8 + 0x50],ECX
physicalRuntime_00481718:
    MOV ECX,dword ptr [ESP + 0xc58]
physicalRuntime_0048171f:
    MOV dword ptr [EDX + EAX*0x8 + 0x54],ECX
physicalRuntime_00481723:
    MOV ECX,dword ptr [ESP + 0xc5c]
physicalRuntime_0048172a:
    MOV dword ptr [EDX + EAX*0x8 + 0x58],ECX
physicalRuntime_0048172e:
    MOV ECX,dword ptr [ESP + 0xc60]
physicalRuntime_00481735:
    MOV dword ptr [EDX + EAX*0x8 + 0x5c],ECX
physicalRuntime_00481739:
    MOV ECX,dword ptr [ESP + 0xc64]
physicalRuntime_00481740:
    MOV dword ptr [EDX + EAX*0x8 + 0x60],ECX
physicalRuntime_00481744:
    MOV ECX,dword ptr [ESP + 0xc68]
physicalRuntime_0048174b:
    MOV dword ptr [EDX + EAX*0x8 + 0x64],ECX
physicalRuntime_0048174f:
    MOV ECX,dword ptr [ESP + 0xc6c]
physicalRuntime_00481756:
    MOV dword ptr [EDX + EAX*0x8 + 0x68],ECX
physicalRuntime_0048175a:
    MOV ECX,dword ptr [ESP + 0xc70]
physicalRuntime_00481761:
    MOV dword ptr [EDX + EAX*0x8 + 0x6c],ECX
physicalRuntime_00481765:
    MOV EAX,0x7f7fffff
physicalRuntime_0048176a:
    MOV EDX,dword ptr [ESP + 0xf4]
physicalRuntime_00481771:
    MOV dword ptr [ESP + 0xa7c],EAX
physicalRuntime_00481778:
    MOV dword ptr [ESP + 0xa80],EAX
physicalRuntime_0048177f:
    MOV dword ptr [ESP + 0xa84],EAX
physicalRuntime_00481786:
    MOV EAX,0xff7fffff
physicalRuntime_0048178b:
    MOV dword ptr [ESP + 0xc74],0x7f7fffff
physicalRuntime_00481796:
    MOV dword ptr [ESP + 0xc78],0x7f7fffff
physicalRuntime_004817a1:
    MOV dword ptr [ESP + 0xc7c],0x7f7fffff
physicalRuntime_004817ac:
    MOV dword ptr [ESP + 0xa70],EAX
physicalRuntime_004817b3:
    MOV dword ptr [ESP + 0xa74],EAX
physicalRuntime_004817ba:
    MOV dword ptr [ESP + 0xa78],EAX
physicalRuntime_004817c1:
    MOV dword ptr [ESP + 0xc80],0xff7fffff
physicalRuntime_004817cc:
    MOV EAX,dword ptr [ESP + 0x40]
physicalRuntime_004817d0:
    MOV dword ptr [ESP + 0xc84],0xff7fffff
physicalRuntime_004817db:
    MOV dword ptr [ESP + 0xc88],0xff7fffff
physicalRuntime_004817e6:
    FLD dword ptr [EAX]
physicalRuntime_004817e8:
    FCOMP dword ptr [EDX]
physicalRuntime_004817ea:
    FNSTSW AX
physicalRuntime_004817ec:
    SAHF
physicalRuntime_004817ed:
    JA physicalRuntime_0048181d
physicalRuntime_004817ef:
    MOV EAX,dword ptr [ESP + 0xf8]
physicalRuntime_004817f6:
    MOV EDX,dword ptr [ESP + 0xfc]
physicalRuntime_004817fd:
    FLD dword ptr [EAX]
physicalRuntime_004817ff:
    FCOMP dword ptr [EDX]
physicalRuntime_00481801:
    FNSTSW AX
physicalRuntime_00481803:
    SAHF
physicalRuntime_00481804:
    JA physicalRuntime_0048181d
physicalRuntime_00481806:
    MOV EAX,dword ptr [ESP + 0x100]
physicalRuntime_0048180d:
    MOV EDX,dword ptr [ESP + 0xf0]
physicalRuntime_00481814:
    FLD dword ptr [EAX]
physicalRuntime_00481816:
    FCOMP dword ptr [EDX]
physicalRuntime_00481818:
    FNSTSW AX
physicalRuntime_0048181a:
    SAHF
physicalRuntime_0048181b:
    JBE physicalRuntime_00481824
physicalRuntime_0048181d:
    MOV EAX,0x1
physicalRuntime_00481822:
    JMP physicalRuntime_00481826
physicalRuntime_00481824:
    XOR EAX,EAX
physicalRuntime_00481826:
    TEST EAX,EAX
physicalRuntime_00481828:
    JNZ physicalRuntime_00481b73
physicalRuntime_0048182e:
    XOR EAX,EAX
physicalRuntime_00481830:
    MOV EDX,dword ptr [ESP + 0x40]
physicalRuntime_00481834:
    MOV dword ptr [ESP + 0xe0],EBX
physicalRuntime_0048183b:
    MOV dword ptr [ESP + 0x44],ESI
physicalRuntime_0048183f:
    MOV dword ptr [ESP + 0x4c],EDI
physicalRuntime_00481843:
    MOV ESI,EDX
physicalRuntime_00481845:
    LEA ECX,[ESI + 0x4]
physicalRuntime_00481848:
    LEA EBX,[ESI + 0x1c]
physicalRuntime_0048184b:
    MOV dword ptr [ESP + 0xec],EBX
physicalRuntime_00481852:
    MOV dword ptr [ESP + 0xd8],EAX
physicalRuntime_00481859:
    MOV ESI,dword ptr [EDX]
physicalRuntime_0048185b:
    MOV EDI,dword ptr [ECX]
physicalRuntime_0048185d:
    MOV EBX,dword ptr [ESP + 0x100]
physicalRuntime_00481864:
    FLD dword ptr [EDX]
physicalRuntime_00481866:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00481868:
    FLD dword ptr [ECX]
physicalRuntime_0048186a:
    FLD dword ptr [EBX]
physicalRuntime_0048186c:
    MOV dword ptr [ESP + 0xce0],ESI
physicalRuntime_00481873:
    MOV dword ptr [ESP + 0xce4],EDI
physicalRuntime_0048187a:
    MOV dword ptr [ESP + 0xce8],EAX
physicalRuntime_00481881:
    FXCH ST(2)
physicalRuntime_00481883:
    FMUL dword ptr [ESP + 0xc44]
physicalRuntime_0048188a:
    FADD dword ptr [ESP + 0xc68]
physicalRuntime_00481891:
    FXCH ST(1)
physicalRuntime_00481893:
    FMUL dword ptr [ESP + 0xc50]
physicalRuntime_0048189a:
    FADDP ST(1), ST(0)
physicalRuntime_0048189c:
    FXCH ST(1)
physicalRuntime_0048189e:
    FMUL dword ptr [ESP + 0xc5c]
physicalRuntime_004818a5:
    FADDP ST(1), ST(0)
physicalRuntime_004818a7:
    FST dword ptr [ESP + 0xcb0]
physicalRuntime_004818ae:
    FLD dword ptr [ESP + 0xc48]
physicalRuntime_004818b5:
    FMUL dword ptr [ESP + 0xce0]
physicalRuntime_004818bc:
    FADD dword ptr [ESP + 0xc6c]
physicalRuntime_004818c3:
    FLD dword ptr [ESP + 0xc54]
physicalRuntime_004818ca:
    FMUL dword ptr [ESP + 0xce4]
physicalRuntime_004818d1:
    FADDP ST(1), ST(0)
physicalRuntime_004818d3:
    FLD dword ptr [ESP + 0xc60]
physicalRuntime_004818da:
    FMUL dword ptr [ESP + 0xce8]
physicalRuntime_004818e1:
    FADDP ST(1), ST(0)
physicalRuntime_004818e3:
    FSTP dword ptr [ESP + 0xcb4]
physicalRuntime_004818ea:
    FLD dword ptr [ESP + 0xc4c]
physicalRuntime_004818f1:
    FMUL dword ptr [ESP + 0xce0]
physicalRuntime_004818f8:
    FADD dword ptr [ESP + 0xc70]
physicalRuntime_004818ff:
    FLD dword ptr [ESP + 0xc58]
physicalRuntime_00481906:
    FMUL dword ptr [ESP + 0xce4]
physicalRuntime_0048190d:
    FADDP ST(1), ST(0)
physicalRuntime_0048190f:
    FLD dword ptr [ESP + 0xc64]
physicalRuntime_00481916:
    FMUL dword ptr [ESP + 0xce8]
physicalRuntime_0048191d:
    FADDP ST(1), ST(0)
physicalRuntime_0048191f:
    FSTP dword ptr [ESP + 0xcb8]
physicalRuntime_00481926:
    FLD dword ptr [ESP + 0xc74]
physicalRuntime_0048192d:
    FCOM ST(1)
physicalRuntime_0048192f:
    FNSTSW AX
physicalRuntime_00481931:
    SAHF
physicalRuntime_00481932:
    FXCH ST(1)
physicalRuntime_00481934:
    JBE physicalRuntime_00481938
physicalRuntime_00481936:
    FST ST(1)
physicalRuntime_00481938:
    FXCH ST(1)
physicalRuntime_0048193a:
    FSTP dword ptr [ESP + 0xc74]
physicalRuntime_00481941:
    FLD dword ptr [ESP + 0xc80]
physicalRuntime_00481948:
    FCOM ST(1)
physicalRuntime_0048194a:
    FNSTSW AX
physicalRuntime_0048194c:
    SAHF
physicalRuntime_0048194d:
    JC physicalRuntime_00481951
physicalRuntime_0048194f:
    FST ST(1)
physicalRuntime_00481951:
    FSTP ST(0)
physicalRuntime_00481953:
    FST dword ptr [ESP + 0xc80]
physicalRuntime_0048195a:
    FLD dword ptr [ESP + 0xcb4]
physicalRuntime_00481961:
    FLD dword ptr [ESP + 0xc78]
physicalRuntime_00481968:
    FCOM ST(1)
physicalRuntime_0048196a:
    FNSTSW AX
physicalRuntime_0048196c:
    SAHF
physicalRuntime_0048196d:
    FXCH ST(1)
physicalRuntime_0048196f:
    JBE physicalRuntime_00481973
physicalRuntime_00481971:
    FST ST(1)
physicalRuntime_00481973:
    FXCH ST(1)
physicalRuntime_00481975:
    FSTP dword ptr [ESP + 0xc78]
physicalRuntime_0048197c:
    FLD dword ptr [ESP + 0xc84]
physicalRuntime_00481983:
    FCOM ST(1)
physicalRuntime_00481985:
    FNSTSW AX
physicalRuntime_00481987:
    SAHF
physicalRuntime_00481988:
    JC physicalRuntime_0048198c
physicalRuntime_0048198a:
    FST ST(1)
physicalRuntime_0048198c:
    FSTP ST(0)
physicalRuntime_0048198e:
    FST dword ptr [ESP + 0xc84]
physicalRuntime_00481995:
    FLD dword ptr [ESP + 0xcb8]
physicalRuntime_0048199c:
    FLD dword ptr [ESP + 0xc7c]
physicalRuntime_004819a3:
    FCOM ST(1)
physicalRuntime_004819a5:
    FNSTSW AX
physicalRuntime_004819a7:
    SAHF
physicalRuntime_004819a8:
    FXCH ST(1)
physicalRuntime_004819aa:
    JBE physicalRuntime_004819ae
physicalRuntime_004819ac:
    FST ST(1)
physicalRuntime_004819ae:
    FXCH ST(1)
physicalRuntime_004819b0:
    FSTP dword ptr [ESP + 0xc7c]
physicalRuntime_004819b7:
    FLD dword ptr [ESP + 0xc88]
physicalRuntime_004819be:
    FCOM ST(1)
physicalRuntime_004819c0:
    FNSTSW AX
physicalRuntime_004819c2:
    SAHF
physicalRuntime_004819c3:
    JC physicalRuntime_004819c7
physicalRuntime_004819c5:
    FST ST(1)
physicalRuntime_004819c7:
    FSTP ST(0)
physicalRuntime_004819c9:
    MOV EAX,dword ptr [ESP + 0xf0]
physicalRuntime_004819d0:
    FST dword ptr [ESP + 0xc88]
physicalRuntime_004819d7:
    MOV EBX,dword ptr [EDX]
physicalRuntime_004819d9:
    MOV ESI,dword ptr [ECX]
physicalRuntime_004819db:
    FLD dword ptr [EDX]
physicalRuntime_004819dd:
    MOV EDI,dword ptr [EAX]
physicalRuntime_004819df:
    FLD dword ptr [ECX]
physicalRuntime_004819e1:
    FLD dword ptr [EAX]
physicalRuntime_004819e3:
    MOV dword ptr [ESP + 0xcd4],EBX
physicalRuntime_004819ea:
    MOV dword ptr [ESP + 0xcd8],ESI
physicalRuntime_004819f1:
    MOV dword ptr [ESP + 0xcdc],EDI
physicalRuntime_004819f8:
    FXCH ST(2)
physicalRuntime_004819fa:
    FMUL dword ptr [ESP + 0xc44]
physicalRuntime_00481a01:
    FADD dword ptr [ESP + 0xc68]
physicalRuntime_00481a08:
    FXCH ST(1)
physicalRuntime_00481a0a:
    FMUL dword ptr [ESP + 0xc50]
physicalRuntime_00481a11:
    FADDP ST(1), ST(0)
physicalRuntime_00481a13:
    FXCH ST(1)
physicalRuntime_00481a15:
    FMUL dword ptr [ESP + 0xc5c]
physicalRuntime_00481a1c:
    FADDP ST(1), ST(0)
physicalRuntime_00481a1e:
    FST dword ptr [ESP + 0xca4]
physicalRuntime_00481a25:
    FLD dword ptr [ESP + 0xc48]
physicalRuntime_00481a2c:
    FMUL dword ptr [ESP + 0xcd4]
physicalRuntime_00481a33:
    FADD dword ptr [ESP + 0xc6c]
physicalRuntime_00481a3a:
    FLD dword ptr [ESP + 0xc54]
physicalRuntime_00481a41:
    FMUL dword ptr [ESP + 0xcd8]
physicalRuntime_00481a48:
    FADDP ST(1), ST(0)
physicalRuntime_00481a4a:
    FLD dword ptr [ESP + 0xc60]
physicalRuntime_00481a51:
    FMUL dword ptr [ESP + 0xcdc]
physicalRuntime_00481a58:
    FADDP ST(1), ST(0)
physicalRuntime_00481a5a:
    FSTP dword ptr [ESP + 0xca8]
physicalRuntime_00481a61:
    FLD dword ptr [ESP + 0xc4c]
physicalRuntime_00481a68:
    FMUL dword ptr [ESP + 0xcd4]
physicalRuntime_00481a6f:
    FADD dword ptr [ESP + 0xc70]
physicalRuntime_00481a76:
    FLD dword ptr [ESP + 0xc58]
physicalRuntime_00481a7d:
    FMUL dword ptr [ESP + 0xcd8]
physicalRuntime_00481a84:
    FADDP ST(1), ST(0)
physicalRuntime_00481a86:
    FLD dword ptr [ESP + 0xc64]
physicalRuntime_00481a8d:
    FMUL dword ptr [ESP + 0xcdc]
physicalRuntime_00481a94:
    FADDP ST(1), ST(0)
physicalRuntime_00481a96:
    FSTP dword ptr [ESP + 0xcac]
physicalRuntime_00481a9d:
    FLD dword ptr [ESP + 0xc74]
physicalRuntime_00481aa4:
    FCOM ST(1)
physicalRuntime_00481aa6:
    FNSTSW AX
physicalRuntime_00481aa8:
    SAHF
physicalRuntime_00481aa9:
    FXCH ST(1)
physicalRuntime_00481aab:
    FCOM ST(4)
physicalRuntime_00481aad:
    FNSTSW AX
physicalRuntime_00481aaf:
    JBE physicalRuntime_00481ab3
physicalRuntime_00481ab1:
    FST ST(1)
physicalRuntime_00481ab3:
    SAHF
physicalRuntime_00481ab4:
    MOV EBX,dword ptr [ESP + 0xec]
physicalRuntime_00481abb:
    FXCH ST(1)
physicalRuntime_00481abd:
    FSTP dword ptr [ESP + 0xc74]
physicalRuntime_00481ac4:
    FXCH ST(3)
physicalRuntime_00481ac6:
    JA physicalRuntime_00481aca
physicalRuntime_00481ac8:
    FST ST(3)
physicalRuntime_00481aca:
    FSTP ST(0)
physicalRuntime_00481acc:
    FXCH ST(2)
physicalRuntime_00481ace:
    FSTP dword ptr [ESP + 0xc80]
physicalRuntime_00481ad5:
    ADD ECX,0xc
physicalRuntime_00481ad8:
    FLD dword ptr [ESP + 0xca8]
physicalRuntime_00481adf:
    FLD dword ptr [ESP + 0xc78]
physicalRuntime_00481ae6:
    FCOM ST(1)
physicalRuntime_00481ae8:
    FNSTSW AX
physicalRuntime_00481aea:
    SAHF
physicalRuntime_00481aeb:
    FXCH ST(1)
physicalRuntime_00481aed:
    FCOM ST(2)
physicalRuntime_00481aef:
    FNSTSW AX
physicalRuntime_00481af1:
    JBE physicalRuntime_00481af5
physicalRuntime_00481af3:
    FST ST(1)
physicalRuntime_00481af5:
    SAHF
physicalRuntime_00481af6:
    FXCH ST(1)
physicalRuntime_00481af8:
    FSTP dword ptr [ESP + 0xc78]
physicalRuntime_00481aff:
    FXCH ST(1)
physicalRuntime_00481b01:
    JA physicalRuntime_00481b05
physicalRuntime_00481b03:
    FST ST(1)
physicalRuntime_00481b05:
    FSTP ST(0)
physicalRuntime_00481b07:
    FSTP dword ptr [ESP + 0xc84]
physicalRuntime_00481b0e:
    FLD dword ptr [ESP + 0xcac]
physicalRuntime_00481b15:
    FLD dword ptr [ESP + 0xc7c]
physicalRuntime_00481b1c:
    FCOM ST(1)
physicalRuntime_00481b1e:
    FNSTSW AX
physicalRuntime_00481b20:
    SAHF
physicalRuntime_00481b21:
    FXCH ST(1)
physicalRuntime_00481b23:
    JBE physicalRuntime_00481b27
physicalRuntime_00481b25:
    FST ST(1)
physicalRuntime_00481b27:
    FCOM ST(2)
physicalRuntime_00481b29:
    FNSTSW AX
physicalRuntime_00481b2b:
    SAHF
physicalRuntime_00481b2c:
    FXCH ST(1)
physicalRuntime_00481b2e:
    FSTP dword ptr [ESP + 0xc7c]
physicalRuntime_00481b35:
    FXCH ST(1)
physicalRuntime_00481b37:
    JA physicalRuntime_00481b3b
physicalRuntime_00481b39:
    FST ST(1)
physicalRuntime_00481b3b:
    FSTP ST(0)
physicalRuntime_00481b3d:
    FSTP dword ptr [ESP + 0xc88]
physicalRuntime_00481b44:
    CMP EBX,ECX
physicalRuntime_00481b46:
    JA physicalRuntime_00481859
physicalRuntime_00481b4c:
    MOV EAX,dword ptr [ESP + 0xd8]
physicalRuntime_00481b53:
    MOV ESI,dword ptr [ESP + 0x40]
physicalRuntime_00481b57:
    ADD EDX,0xc
physicalRuntime_00481b5a:
    INC EAX
physicalRuntime_00481b5b:
    CMP EAX,0x2
physicalRuntime_00481b5e:
    JL physicalRuntime_00481845
physicalRuntime_00481b64:
    MOV EBX,dword ptr [ESP + 0xe0]
physicalRuntime_00481b6b:
    MOV ESI,dword ptr [ESP + 0x44]
physicalRuntime_00481b6f:
    MOV EDI,dword ptr [ESP + 0x4c]
physicalRuntime_00481b73:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_00481b77:
    MOV ECX,dword ptr [EAX + 0x234]
physicalRuntime_00481b7d:
    LEA EDX,[ESP + 0xc74]
physicalRuntime_00481b84:
    CALL Native00467b3c
physicalRuntime_00481b89:
    LEA EDX,[ESP + 0xc44]
physicalRuntime_00481b90:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_00481b94:
    PUSH dword ptr [EAX + 0x108]
physicalRuntime_00481b9a:
    PUSH EDX
physicalRuntime_00481b9b:
    MOV ECX,dword ptr [ESP + 0x44]
physicalRuntime_00481b9f:
    CALL Native0046f868
physicalRuntime_00481ba4:
    MOV EAX,dword ptr [ESP + 0xe4]
physicalRuntime_00481bab:
    TEST EAX,EAX
physicalRuntime_00481bad:
    JZ physicalRuntime_00482543
physicalRuntime_00481bb3:
    LEA EAX,[ESP + 0xc44]
physicalRuntime_00481bba:
    PUSH dword ptr [EDI + 0x1c4]
physicalRuntime_00481bc0:
    PUSH EAX
physicalRuntime_00481bc1:
    MOV ECX,dword ptr [ESP + 0xe4]
physicalRuntime_00481bc8:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_00481bcd:
    FLD dword ptr [ESP + 0xc44]
physicalRuntime_00481bd4:
    MOV EAX,dword ptr [ESP + 0xe8]
physicalRuntime_00481bdb:
    FLD ST(0)
physicalRuntime_00481bdd:
    FLD dword ptr [ESP + 0xc50]
physicalRuntime_00481be4:
    FLD ST(0)
physicalRuntime_00481be6:
    FLD dword ptr [ESP + 0xc5c]
physicalRuntime_00481bed:
    FLD ST(0)
physicalRuntime_00481bef:
    FLD dword ptr [EBX + EAX*0x1 + 0xa8]
physicalRuntime_00481bf6:
    FMUL ST(5), ST(0)
physicalRuntime_00481bf8:
    FLD dword ptr [EBX + EAX*0x1 + 0xac]
physicalRuntime_00481bff:
    FMUL ST(4), ST(0)
physicalRuntime_00481c01:
    FXCH ST(4)
physicalRuntime_00481c03:
    FADDP ST(6), ST(0)
physicalRuntime_00481c05:
    FLD ST(2)
physicalRuntime_00481c07:
    FMUL dword ptr [EBX + EAX*0x1 + 0xb0]
physicalRuntime_00481c0e:
    FADDP ST(6), ST(0)
physicalRuntime_00481c10:
    FLD ST(4)
physicalRuntime_00481c12:
    FXCH ST(6)
physicalRuntime_00481c14:
    FSTP dword ptr [ESP + 0x89c]
physicalRuntime_00481c1b:
    FLD ST(6)
physicalRuntime_00481c1d:
    FMUL dword ptr [EBX + EAX*0x1 + 0xb4]
physicalRuntime_00481c24:
    FXCH ST(6)
physicalRuntime_00481c26:
    FMUL dword ptr [EBX + EAX*0x1 + 0xb8]
physicalRuntime_00481c2d:
    FADDP ST(6), ST(0)
physicalRuntime_00481c2f:
    FLD ST(2)
physicalRuntime_00481c31:
    FMUL dword ptr [EBX + EAX*0x1 + 0xbc]
physicalRuntime_00481c38:
    FADDP ST(6), ST(0)
physicalRuntime_00481c3a:
    FLD ST(6)
physicalRuntime_00481c3c:
    FXCH ST(6)
physicalRuntime_00481c3e:
    FSTP dword ptr [ESP + 0x8a8]
physicalRuntime_00481c45:
    FLD ST(4)
physicalRuntime_00481c47:
    FXCH ST(6)
physicalRuntime_00481c49:
    FMUL dword ptr [EBX + EAX*0x1 + 0xc0]
physicalRuntime_00481c50:
    FXCH ST(6)
physicalRuntime_00481c52:
    FMUL dword ptr [EBX + EAX*0x1 + 0xc4]
physicalRuntime_00481c59:
    FADDP ST(6), ST(0)
physicalRuntime_00481c5b:
    FLD dword ptr [EBX + EAX*0x1 + 0xc8]
physicalRuntime_00481c62:
    FMUL ST(2), ST(0)
physicalRuntime_00481c64:
    FXCH ST(2)
physicalRuntime_00481c66:
    FADDP ST(6), ST(0)
physicalRuntime_00481c68:
    FXCH ST(5)
physicalRuntime_00481c6a:
    FSTP dword ptr [ESP + 0x8b4]
physicalRuntime_00481c71:
    FLD dword ptr [EBX + EAX*0x1 + 0xcc]
physicalRuntime_00481c78:
    FMUL ST(6), ST(0)
physicalRuntime_00481c7a:
    FXCH ST(6)
physicalRuntime_00481c7c:
    FADD dword ptr [ESP + 0xc68]
physicalRuntime_00481c83:
    FXCH ST(4)
physicalRuntime_00481c85:
    FMUL dword ptr [EBX + EAX*0x1 + 0xd0]
physicalRuntime_00481c8c:
    FADDP ST(4), ST(0)
physicalRuntime_00481c8e:
    FXCH ST(1)
physicalRuntime_00481c90:
    FMUL dword ptr [EBX + EAX*0x1 + 0xd4]
physicalRuntime_00481c97:
    FADDP ST(3), ST(0)
physicalRuntime_00481c99:
    FXCH ST(2)
physicalRuntime_00481c9b:
    FSTP dword ptr [ESP + 0x8c0]
physicalRuntime_00481ca2:
    FLD dword ptr [ESP + 0xc48]
physicalRuntime_00481ca9:
    FLD ST(0)
physicalRuntime_00481cab:
    FMULP ST(4), ST(0)
physicalRuntime_00481cad:
    FLD dword ptr [ESP + 0xc54]
physicalRuntime_00481cb4:
    FLD ST(0)
physicalRuntime_00481cb6:
    FMULP ST(3), ST(0)
physicalRuntime_00481cb8:
    FXCH ST(2)
physicalRuntime_00481cba:
    FADDP ST(4), ST(0)
physicalRuntime_00481cbc:
    FLD ST(1)
physicalRuntime_00481cbe:
    FLD dword ptr [ESP + 0xc60]
physicalRuntime_00481cc5:
    FLD ST(0)
physicalRuntime_00481cc7:
    FMUL dword ptr [EBX + EAX*0x1 + 0xb0]
physicalRuntime_00481cce:
    FADDP ST(6), ST(0)
physicalRuntime_00481cd0:
    FLD ST(3)
physicalRuntime_00481cd2:
    FXCH ST(6)
physicalRuntime_00481cd4:
    FSTP dword ptr [ESP + 0x8a0]
physicalRuntime_00481cdb:
    FLD ST(2)
physicalRuntime_00481cdd:
    FMUL dword ptr [EBX + EAX*0x1 + 0xb4]
physicalRuntime_00481ce4:
    FXCH ST(6)
physicalRuntime_00481ce6:
    FMUL dword ptr [EBX + EAX*0x1 + 0xb8]
physicalRuntime_00481ced:
    FADDP ST(6), ST(0)
physicalRuntime_00481cef:
    FLD ST(0)
physicalRuntime_00481cf1:
    FMUL dword ptr [EBX + EAX*0x1 + 0xbc]
physicalRuntime_00481cf8:
    FADDP ST(6), ST(0)
physicalRuntime_00481cfa:
    FLD ST(2)
physicalRuntime_00481cfc:
    FXCH ST(6)
physicalRuntime_00481cfe:
    FSTP dword ptr [ESP + 0x8ac]
physicalRuntime_00481d05:
    FXCH ST(2)
physicalRuntime_00481d07:
    FMUL st(0), ST(6)
physicalRuntime_00481d09:
    FXCH ST(5)
physicalRuntime_00481d0b:
    FMUL dword ptr [EBX + EAX*0x1 + 0xc0]
physicalRuntime_00481d12:
    FLD dword ptr [EBX + EAX*0x1 + 0xc4]
physicalRuntime_00481d19:
    FMUL ST(2), ST(0)
physicalRuntime_00481d1b:
    FXCH ST(2)
physicalRuntime_00481d1d:
    FADDP ST(1), ST(0)
physicalRuntime_00481d1f:
    FLD ST(2)
physicalRuntime_00481d21:
    FMUL st(0), ST(5)
physicalRuntime_00481d23:
    FADDP ST(1), ST(0)
physicalRuntime_00481d25:
    FSTP dword ptr [ESP + 0x8b8]
physicalRuntime_00481d2c:
    FXCH ST(4)
physicalRuntime_00481d2e:
    FADD dword ptr [ESP + 0xc6c]
physicalRuntime_00481d35:
    FXCH ST(2)
physicalRuntime_00481d37:
    FMUL dword ptr [EBX + EAX*0x1 + 0xd0]
physicalRuntime_00481d3e:
    FADDP ST(2), ST(0)
physicalRuntime_00481d40:
    FMUL dword ptr [EBX + EAX*0x1 + 0xd4]
physicalRuntime_00481d47:
    FADDP ST(1), ST(0)
physicalRuntime_00481d49:
    FSTP dword ptr [ESP + 0x8c4]
physicalRuntime_00481d50:
    FLD dword ptr [ESP + 0xc4c]
physicalRuntime_00481d57:
    FLD dword ptr [ESP + 0xc58]
physicalRuntime_00481d5e:
    FMUL ST(3), ST(0)
physicalRuntime_00481d60:
    FLD dword ptr [EBX + EAX*0x1 + 0xa8]
physicalRuntime_00481d67:
    FMUL st(0), ST(2)
physicalRuntime_00481d69:
    FLD dword ptr [EBX + EAX*0x1 + 0xac]
physicalRuntime_00481d70:
    FMUL st(0), ST(2)
physicalRuntime_00481d72:
    FADDP ST(1), ST(0)
physicalRuntime_00481d74:
    FLD dword ptr [ESP + 0xc64]
physicalRuntime_00481d7b:
    FMUL ST(4), ST(0)
physicalRuntime_00481d7d:
    FLD dword ptr [EBX + EAX*0x1 + 0xb0]
physicalRuntime_00481d84:
    FMUL st(0), ST(1)
physicalRuntime_00481d86:
    FADDP ST(2), ST(0)
physicalRuntime_00481d88:
    FXCH ST(1)
physicalRuntime_00481d8a:
    FSTP dword ptr [ESP + 0x8a4]
physicalRuntime_00481d91:
    FLD dword ptr [EBX + EAX*0x1 + 0xb4]
physicalRuntime_00481d98:
    FMUL st(0), ST(3)
physicalRuntime_00481d9a:
    FLD dword ptr [EBX + EAX*0x1 + 0xb8]
physicalRuntime_00481da1:
    FMUL st(0), ST(3)
physicalRuntime_00481da3:
    FADDP ST(1), ST(0)
physicalRuntime_00481da5:
    FLD dword ptr [EBX + EAX*0x1 + 0xbc]
physicalRuntime_00481dac:
    FMUL st(0), ST(2)
physicalRuntime_00481dae:
    FADDP ST(1), ST(0)
physicalRuntime_00481db0:
    FSTP dword ptr [ESP + 0x8b0]
physicalRuntime_00481db7:
    FLD dword ptr [EBX + EAX*0x1 + 0xc0]
physicalRuntime_00481dbe:
    FMUL st(0), ST(3)
physicalRuntime_00481dc0:
    FADDP ST(5), ST(0)
physicalRuntime_00481dc2:
    FXCH ST(3)
physicalRuntime_00481dc4:
    FADDP ST(4), ST(0)
physicalRuntime_00481dc6:
    FXCH ST(3)
physicalRuntime_00481dc8:
    FSTP dword ptr [ESP + 0x8bc]
physicalRuntime_00481dcf:
    FMULP ST(3), ST(0)
physicalRuntime_00481dd1:
    FXCH ST(2)
physicalRuntime_00481dd3:
    FADD dword ptr [ESP + 0xc70]
physicalRuntime_00481dda:
    FXCH ST(1)
physicalRuntime_00481ddc:
    FMUL dword ptr [EBX + EAX*0x1 + 0xd0]
physicalRuntime_00481de3:
    FADDP ST(1), ST(0)
physicalRuntime_00481de5:
    FXCH ST(1)
physicalRuntime_00481de7:
    FMUL dword ptr [EBX + EAX*0x1 + 0xd4]
physicalRuntime_00481dee:
    FADDP ST(1), ST(0)
physicalRuntime_00481df0:
    FSTP dword ptr [ESP + 0x8c8]
physicalRuntime_00481df7:
    MOV EAX,dword ptr [ESP + 0x89c]
physicalRuntime_00481dfe:
    MOV dword ptr [ESP + 0xc44],EAX
physicalRuntime_00481e05:
    MOV EAX,dword ptr [ESP + 0x8a0]
physicalRuntime_00481e0c:
    MOV dword ptr [ESP + 0xc48],EAX
physicalRuntime_00481e13:
    MOV EAX,dword ptr [ESP + 0x8a4]
physicalRuntime_00481e1a:
    MOV dword ptr [ESP + 0xc4c],EAX
physicalRuntime_00481e21:
    MOV EAX,dword ptr [ESP + 0x8a8]
physicalRuntime_00481e28:
    MOV dword ptr [ESP + 0xc50],EAX
physicalRuntime_00481e2f:
    MOV EAX,dword ptr [ESP + 0x8ac]
physicalRuntime_00481e36:
    MOV dword ptr [ESP + 0xc54],EAX
physicalRuntime_00481e3d:
    MOV EAX,dword ptr [ESP + 0x8b0]
physicalRuntime_00481e44:
    MOV dword ptr [ESP + 0xc58],EAX
physicalRuntime_00481e4b:
    MOV EAX,dword ptr [ESP + 0x8b4]
physicalRuntime_00481e52:
    MOV dword ptr [ESP + 0xc5c],EAX
physicalRuntime_00481e59:
    MOV EAX,dword ptr [ESP + 0x8b8]
physicalRuntime_00481e60:
    MOV dword ptr [ESP + 0xc60],EAX
physicalRuntime_00481e67:
    MOV EAX,dword ptr [ESP + 0x8bc]
physicalRuntime_00481e6e:
    MOV dword ptr [ESP + 0xc64],EAX
physicalRuntime_00481e75:
    MOV EAX,dword ptr [ESP + 0x8c0]
physicalRuntime_00481e7c:
    MOV dword ptr [ESP + 0xc68],EAX
physicalRuntime_00481e83:
    MOV EAX,dword ptr [ESP + 0x8c4]
physicalRuntime_00481e8a:
    MOV dword ptr [ESP + 0xc6c],EAX
physicalRuntime_00481e91:
    MOV EAX,dword ptr [ESP + 0x8c8]
physicalRuntime_00481e98:
    MOV dword ptr [ESP + 0xc70],EAX
physicalRuntime_00481e9f:
    CMP ESI,dword ptr [EDI + 0x22c]
physicalRuntime_00481ea5:
    JNZ physicalRuntime_0048203a
physicalRuntime_00481eab:
    FLD dword ptr [ESP + 0xc44]
physicalRuntime_00481eb2:
    FMUL dword ptr [EDI + 0x198]
physicalRuntime_00481eb8:
    FADD dword ptr [ESP + 0xc68]
physicalRuntime_00481ebf:
    FLD dword ptr [ESP + 0xc50]
physicalRuntime_00481ec6:
    FMUL dword ptr [EDI + 0x19c]
physicalRuntime_00481ecc:
    FADDP ST(1), ST(0)
physicalRuntime_00481ece:
    FLD dword ptr [ESP + 0xc5c]
physicalRuntime_00481ed5:
    FMUL dword ptr [EDI + 0x1a0]
physicalRuntime_00481edb:
    FADDP ST(1), ST(0)
physicalRuntime_00481edd:
    FSTP dword ptr [ESP + 0x88c]
physicalRuntime_00481ee4:
    FLD dword ptr [ESP + 0xc48]
physicalRuntime_00481eeb:
    FMUL dword ptr [EDI + 0x198]
physicalRuntime_00481ef1:
    FADD dword ptr [ESP + 0xc6c]
physicalRuntime_00481ef8:
    FLD dword ptr [ESP + 0xc54]
physicalRuntime_00481eff:
    FMUL dword ptr [EDI + 0x19c]
physicalRuntime_00481f05:
    FADDP ST(1), ST(0)
physicalRuntime_00481f07:
    FLD dword ptr [ESP + 0xc60]
physicalRuntime_00481f0e:
    FMUL dword ptr [EDI + 0x1a0]
physicalRuntime_00481f14:
    FADDP ST(1), ST(0)
physicalRuntime_00481f16:
    FSTP dword ptr [ESP + 0x890]
physicalRuntime_00481f1d:
    FLD dword ptr [ESP + 0xc4c]
physicalRuntime_00481f24:
    FMUL dword ptr [EDI + 0x198]
physicalRuntime_00481f2a:
    FADD dword ptr [ESP + 0xc70]
physicalRuntime_00481f31:
    FLD dword ptr [ESP + 0xc58]
physicalRuntime_00481f38:
    FMUL dword ptr [EDI + 0x19c]
physicalRuntime_00481f3e:
    FADDP ST(1), ST(0)
physicalRuntime_00481f40:
    FLD dword ptr [ESP + 0xc64]
physicalRuntime_00481f47:
    FMUL dword ptr [EDI + 0x1a0]
physicalRuntime_00481f4d:
    FADDP ST(1), ST(0)
physicalRuntime_00481f4f:
    FSTP dword ptr [ESP + 0x894]
physicalRuntime_00481f56:
    MOV EAX,dword ptr [ESP + 0x88c]
physicalRuntime_00481f5d:
    MOV dword ptr [EDI + 0x180],EAX
physicalRuntime_00481f63:
    MOV EAX,dword ptr [ESP + 0x890]
physicalRuntime_00481f6a:
    MOV dword ptr [EDI + 0x184],EAX
physicalRuntime_00481f70:
    MOV EAX,dword ptr [ESP + 0x894]
physicalRuntime_00481f77:
    MOV dword ptr [EDI + 0x188],EAX
physicalRuntime_00481f7d:
    FLD dword ptr [ESP + 0xc44]
physicalRuntime_00481f84:
    FMUL dword ptr [EDI + 0x1a4]
physicalRuntime_00481f8a:
    FLD dword ptr [ESP + 0xc50]
physicalRuntime_00481f91:
    FMUL dword ptr [EDI + 0x1a8]
physicalRuntime_00481f97:
    FADDP ST(1), ST(0)
physicalRuntime_00481f99:
    FLD dword ptr [ESP + 0xc5c]
physicalRuntime_00481fa0:
    FMUL dword ptr [EDI + 0x1ac]
physicalRuntime_00481fa6:
    FADDP ST(1), ST(0)
physicalRuntime_00481fa8:
    FSTP dword ptr [ESP + 0x880]
physicalRuntime_00481faf:
    FLD dword ptr [ESP + 0xc48]
physicalRuntime_00481fb6:
    FMUL dword ptr [EDI + 0x1a4]
physicalRuntime_00481fbc:
    FLD dword ptr [ESP + 0xc54]
physicalRuntime_00481fc3:
    FMUL dword ptr [EDI + 0x1a8]
physicalRuntime_00481fc9:
    FADDP ST(1), ST(0)
physicalRuntime_00481fcb:
    FLD dword ptr [ESP + 0xc60]
physicalRuntime_00481fd2:
    FMUL dword ptr [EDI + 0x1ac]
physicalRuntime_00481fd8:
    FADDP ST(1), ST(0)
physicalRuntime_00481fda:
    FSTP dword ptr [ESP + 0x884]
physicalRuntime_00481fe1:
    FLD dword ptr [ESP + 0xc4c]
physicalRuntime_00481fe8:
    FMUL dword ptr [EDI + 0x1a4]
physicalRuntime_00481fee:
    FLD dword ptr [ESP + 0xc58]
physicalRuntime_00481ff5:
    FMUL dword ptr [EDI + 0x1a8]
physicalRuntime_00481ffb:
    FADDP ST(1), ST(0)
physicalRuntime_00481ffd:
    FLD dword ptr [ESP + 0xc64]
physicalRuntime_00482004:
    FMUL dword ptr [EDI + 0x1ac]
physicalRuntime_0048200a:
    FADDP ST(1), ST(0)
physicalRuntime_0048200c:
    FSTP dword ptr [ESP + 0x888]
physicalRuntime_00482013:
    MOV EAX,dword ptr [ESP + 0x880]
physicalRuntime_0048201a:
    MOV dword ptr [EDI + 0x18c],EAX
physicalRuntime_00482020:
    MOV EAX,dword ptr [ESP + 0x884]
physicalRuntime_00482027:
    MOV dword ptr [EDI + 0x190],EAX
physicalRuntime_0048202d:
    MOV EAX,dword ptr [ESP + 0x888]
physicalRuntime_00482034:
    MOV dword ptr [EDI + 0x194],EAX
physicalRuntime_0048203a:
    MOV EAX,dword ptr [ESP + 0xc44]
physicalRuntime_00482041:
    MOV EDX,dword ptr [ESP + 0xe8]
physicalRuntime_00482048:
    MOV dword ptr [EBX + EDX*0x1 + 0x40],EAX
physicalRuntime_0048204c:
    MOV EAX,dword ptr [ESP + 0xc48]
physicalRuntime_00482053:
    MOV dword ptr [EBX + EDX*0x1 + 0x44],EAX
physicalRuntime_00482057:
    MOV EAX,dword ptr [ESP + 0xc4c]
physicalRuntime_0048205e:
    MOV dword ptr [EBX + EDX*0x1 + 0x48],EAX
physicalRuntime_00482062:
    MOV EAX,dword ptr [ESP + 0xc50]
physicalRuntime_00482069:
    MOV dword ptr [EBX + EDX*0x1 + 0x4c],EAX
physicalRuntime_0048206d:
    MOV EAX,dword ptr [ESP + 0xc54]
physicalRuntime_00482074:
    MOV dword ptr [EBX + EDX*0x1 + 0x50],EAX
physicalRuntime_00482078:
    MOV EAX,dword ptr [ESP + 0xc58]
physicalRuntime_0048207f:
    MOV dword ptr [EBX + EDX*0x1 + 0x54],EAX
physicalRuntime_00482083:
    MOV EAX,dword ptr [ESP + 0xc5c]
physicalRuntime_0048208a:
    MOV dword ptr [EBX + EDX*0x1 + 0x58],EAX
physicalRuntime_0048208e:
    MOV EAX,dword ptr [ESP + 0xc60]
physicalRuntime_00482095:
    MOV dword ptr [EBX + EDX*0x1 + 0x5c],EAX
physicalRuntime_00482099:
    MOV EAX,dword ptr [ESP + 0xc64]
physicalRuntime_004820a0:
    MOV dword ptr [EBX + EDX*0x1 + 0x60],EAX
physicalRuntime_004820a4:
    MOV EAX,dword ptr [ESP + 0xc68]
physicalRuntime_004820ab:
    MOV dword ptr [EBX + EDX*0x1 + 0x64],EAX
physicalRuntime_004820af:
    MOV EAX,dword ptr [ESP + 0xc6c]
physicalRuntime_004820b6:
    MOV dword ptr [EBX + EDX*0x1 + 0x68],EAX
physicalRuntime_004820ba:
    MOV EAX,dword ptr [ESP + 0xc70]
physicalRuntime_004820c1:
    MOV dword ptr [EBX + EDX*0x1 + 0x6c],EAX
physicalRuntime_004820c5:
    MOV EAX,0x7f7fffff
physicalRuntime_004820ca:
    MOV dword ptr [ESP + 0x8f0],EAX
physicalRuntime_004820d1:
    MOV dword ptr [ESP + 0x8f4],EAX
physicalRuntime_004820d8:
    MOV dword ptr [ESP + 0x8f8],EAX
physicalRuntime_004820df:
    MOV EAX,0xff7fffff
physicalRuntime_004820e4:
    MOV dword ptr [ESP + 0xa10],0x7f7fffff
physicalRuntime_004820ef:
    MOV dword ptr [ESP + 0xa14],0x7f7fffff
physicalRuntime_004820fa:
    MOV dword ptr [ESP + 0xa18],0x7f7fffff
physicalRuntime_00482105:
    MOV dword ptr [ESP + 0x8e4],EAX
physicalRuntime_0048210c:
    MOV dword ptr [ESP + 0x8e8],EAX
physicalRuntime_00482113:
    MOV dword ptr [ESP + 0x8ec],EAX
physicalRuntime_0048211a:
    MOV dword ptr [ESP + 0xa1c],0xff7fffff
physicalRuntime_00482125:
    MOV dword ptr [ESP + 0xa20],0xff7fffff
physicalRuntime_00482130:
    MOV dword ptr [ESP + 0xa24],0xff7fffff
physicalRuntime_0048213b:
    FLD dword ptr [EBX + EDX*0x1 + 0xe8]
physicalRuntime_00482142:
    FCOMP dword ptr [EBX + EDX*0x1 + 0xf4]
physicalRuntime_00482149:
    FNSTSW AX
physicalRuntime_0048214b:
    SAHF
physicalRuntime_0048214c:
    JA physicalRuntime_00482174
physicalRuntime_0048214e:
    FLD dword ptr [EBX + EDX*0x1 + 0xec]
physicalRuntime_00482155:
    FCOMP dword ptr [EBX + EDX*0x1 + 0xf8]
physicalRuntime_0048215c:
    FNSTSW AX
physicalRuntime_0048215e:
    SAHF
physicalRuntime_0048215f:
    JA physicalRuntime_00482174
physicalRuntime_00482161:
    FLD dword ptr [EBX + EDX*0x1 + 0xf0]
physicalRuntime_00482168:
    FCOMP dword ptr [EBX + EDX*0x1 + 0xfc]
physicalRuntime_0048216f:
    FNSTSW AX
physicalRuntime_00482171:
    SAHF
physicalRuntime_00482172:
    JBE physicalRuntime_0048217b
physicalRuntime_00482174:
    MOV EAX,0x1
physicalRuntime_00482179:
    JMP physicalRuntime_0048217d
physicalRuntime_0048217b:
    XOR EAX,EAX
physicalRuntime_0048217d:
    TEST EAX,EAX
physicalRuntime_0048217f:
    JNZ physicalRuntime_00482517
physicalRuntime_00482185:
    XOR EDX,EDX
physicalRuntime_00482187:
    MOV ECX,dword ptr [ESP + 0xdc]
physicalRuntime_0048218e:
    MOV dword ptr [ESP + 0xe0],EBX
physicalRuntime_00482195:
    MOV dword ptr [ESP + 0x44],ESI
physicalRuntime_00482199:
    MOV dword ptr [ESP + 0x4c],EDI
physicalRuntime_0048219d:
    LEA ESI,[ECX + 0xec]
physicalRuntime_004821a3:
    LEA EAX,[ECX + 0x104]
physicalRuntime_004821a9:
    MOV dword ptr [ESP + 0xd8],EAX
physicalRuntime_004821b0:
    MOV dword ptr [ESP + 0xe4],EDX
physicalRuntime_004821b7:
    MOV dword ptr [ESP + 0xec],ESI
physicalRuntime_004821be:
    MOV EDX,dword ptr [ESP + 0xdc]
physicalRuntime_004821c5:
    MOV EAX,dword ptr [ESP + 0xe4]
physicalRuntime_004821cc:
    MOV EDI,dword ptr [EAX + EDX*0x1 + 0xe8]
physicalRuntime_004821d3:
    MOV ECX,dword ptr [ESP + 0xe8]
physicalRuntime_004821da:
    MOV EBX,dword ptr [ESP + 0xe0]
physicalRuntime_004821e1:
    FLD dword ptr [EAX + EDX*0x1 + 0xe8]
physicalRuntime_004821e8:
    MOV EAX,dword ptr [ESI]
physicalRuntime_004821ea:
    FLD dword ptr [ESI]
physicalRuntime_004821ec:
    MOV ESI,dword ptr [EBX + ECX*0x1 + 0xf0]
physicalRuntime_004821f3:
    FLD dword ptr [EBX + ECX*0x1 + 0xf0]
physicalRuntime_004821fa:
    MOV dword ptr [ESP + 0xb60],EDI
physicalRuntime_00482201:
    MOV dword ptr [ESP + 0xb64],EAX
physicalRuntime_00482208:
    MOV dword ptr [ESP + 0xb68],ESI
physicalRuntime_0048220f:
    FXCH ST(2)
physicalRuntime_00482211:
    FMUL dword ptr [ESP + 0xc44]
physicalRuntime_00482218:
    MOV ESI,dword ptr [ESP + 0xec]
physicalRuntime_0048221f:
    FADD dword ptr [ESP + 0xc68]
physicalRuntime_00482226:
    FXCH ST(1)
physicalRuntime_00482228:
    FMUL dword ptr [ESP + 0xc50]
physicalRuntime_0048222f:
    FADDP ST(1), ST(0)
physicalRuntime_00482231:
    FXCH ST(1)
physicalRuntime_00482233:
    FMUL dword ptr [ESP + 0xc5c]
physicalRuntime_0048223a:
    FADDP ST(1), ST(0)
physicalRuntime_0048223c:
    FST dword ptr [ESP + 0xaa0]
physicalRuntime_00482243:
    FLD dword ptr [ESP + 0xc48]
physicalRuntime_0048224a:
    FMUL dword ptr [ESP + 0xb60]
physicalRuntime_00482251:
    FADD dword ptr [ESP + 0xc6c]
physicalRuntime_00482258:
    FLD dword ptr [ESP + 0xc54]
physicalRuntime_0048225f:
    FMUL dword ptr [ESP + 0xb64]
physicalRuntime_00482266:
    FADDP ST(1), ST(0)
physicalRuntime_00482268:
    FLD dword ptr [ESP + 0xc60]
physicalRuntime_0048226f:
    FMUL dword ptr [ESP + 0xb68]
physicalRuntime_00482276:
    FADDP ST(1), ST(0)
physicalRuntime_00482278:
    FSTP dword ptr [ESP + 0xaa4]
physicalRuntime_0048227f:
    FLD dword ptr [ESP + 0xc4c]
physicalRuntime_00482286:
    FMUL dword ptr [ESP + 0xb60]
physicalRuntime_0048228d:
    FADD dword ptr [ESP + 0xc70]
physicalRuntime_00482294:
    FLD dword ptr [ESP + 0xc58]
physicalRuntime_0048229b:
    FMUL dword ptr [ESP + 0xb64]
physicalRuntime_004822a2:
    FADDP ST(1), ST(0)
physicalRuntime_004822a4:
    FLD dword ptr [ESP + 0xc64]
physicalRuntime_004822ab:
    FMUL dword ptr [ESP + 0xb68]
physicalRuntime_004822b2:
    FADDP ST(1), ST(0)
physicalRuntime_004822b4:
    FSTP dword ptr [ESP + 0xaa8]
physicalRuntime_004822bb:
    FLD dword ptr [ESP + 0xa10]
physicalRuntime_004822c2:
    FCOM ST(1)
physicalRuntime_004822c4:
    FNSTSW AX
physicalRuntime_004822c6:
    SAHF
physicalRuntime_004822c7:
    FXCH ST(1)
physicalRuntime_004822c9:
    JBE physicalRuntime_004822cd
physicalRuntime_004822cb:
    FST ST(1)
physicalRuntime_004822cd:
    FXCH ST(1)
physicalRuntime_004822cf:
    FSTP dword ptr [ESP + 0xa10]
physicalRuntime_004822d6:
    FLD dword ptr [ESP + 0xa1c]
physicalRuntime_004822dd:
    FCOM ST(1)
physicalRuntime_004822df:
    FNSTSW AX
physicalRuntime_004822e1:
    SAHF
physicalRuntime_004822e2:
    JC physicalRuntime_004822e6
physicalRuntime_004822e4:
    FST ST(1)
physicalRuntime_004822e6:
    FSTP ST(0)
physicalRuntime_004822e8:
    FST dword ptr [ESP + 0xa1c]
physicalRuntime_004822ef:
    FLD dword ptr [ESP + 0xaa4]
physicalRuntime_004822f6:
    FLD dword ptr [ESP + 0xa14]
physicalRuntime_004822fd:
    FCOM ST(1)
physicalRuntime_004822ff:
    FNSTSW AX
physicalRuntime_00482301:
    SAHF
physicalRuntime_00482302:
    FXCH ST(1)
physicalRuntime_00482304:
    JBE physicalRuntime_00482308
physicalRuntime_00482306:
    FST ST(1)
physicalRuntime_00482308:
    FXCH ST(1)
physicalRuntime_0048230a:
    FSTP dword ptr [ESP + 0xa14]
physicalRuntime_00482311:
    FLD dword ptr [ESP + 0xa20]
physicalRuntime_00482318:
    FCOM ST(1)
physicalRuntime_0048231a:
    FNSTSW AX
physicalRuntime_0048231c:
    SAHF
physicalRuntime_0048231d:
    JC physicalRuntime_00482321
physicalRuntime_0048231f:
    FST ST(1)
physicalRuntime_00482321:
    FSTP ST(0)
physicalRuntime_00482323:
    FST dword ptr [ESP + 0xa20]
physicalRuntime_0048232a:
    FLD dword ptr [ESP + 0xaa8]
physicalRuntime_00482331:
    FLD dword ptr [ESP + 0xa18]
physicalRuntime_00482338:
    FCOM ST(1)
physicalRuntime_0048233a:
    FNSTSW AX
physicalRuntime_0048233c:
    SAHF
physicalRuntime_0048233d:
    FXCH ST(1)
physicalRuntime_0048233f:
    JBE physicalRuntime_00482343
physicalRuntime_00482341:
    FST ST(1)
physicalRuntime_00482343:
    FXCH ST(1)
physicalRuntime_00482345:
    FSTP dword ptr [ESP + 0xa18]
physicalRuntime_0048234c:
    FLD dword ptr [ESP + 0xa24]
physicalRuntime_00482353:
    FCOM ST(1)
physicalRuntime_00482355:
    FNSTSW AX
physicalRuntime_00482357:
    SAHF
physicalRuntime_00482358:
    JC physicalRuntime_0048235c
physicalRuntime_0048235a:
    FST ST(1)
physicalRuntime_0048235c:
    FSTP ST(0)
physicalRuntime_0048235e:
    MOV EAX,dword ptr [ESP + 0xe4]
physicalRuntime_00482365:
    FST dword ptr [ESP + 0xa24]
physicalRuntime_0048236c:
    MOV EDI,dword ptr [EAX + EDX*0x1 + 0xe8]
physicalRuntime_00482373:
    FLD dword ptr [EAX + EDX*0x1 + 0xe8]
physicalRuntime_0048237a:
    MOV EAX,dword ptr [ESI]
physicalRuntime_0048237c:
    MOV EDX,dword ptr [EBX + ECX*0x1 + 0xfc]
physicalRuntime_00482383:
    FLD dword ptr [ESI]
physicalRuntime_00482385:
    FLD dword ptr [EBX + ECX*0x1 + 0xfc]
physicalRuntime_0048238c:
    MOV dword ptr [ESP + 0xb54],EDI
physicalRuntime_00482393:
    MOV dword ptr [ESP + 0xb58],EAX
physicalRuntime_0048239a:
    MOV dword ptr [ESP + 0xb5c],EDX
physicalRuntime_004823a1:
    FXCH ST(2)
physicalRuntime_004823a3:
    FMUL dword ptr [ESP + 0xc44]
physicalRuntime_004823aa:
    FADD dword ptr [ESP + 0xc68]
physicalRuntime_004823b1:
    FXCH ST(1)
physicalRuntime_004823b3:
    FMUL dword ptr [ESP + 0xc50]
physicalRuntime_004823ba:
    FADDP ST(1), ST(0)
physicalRuntime_004823bc:
    FXCH ST(1)
physicalRuntime_004823be:
    FMUL dword ptr [ESP + 0xc5c]
physicalRuntime_004823c5:
    FADDP ST(1), ST(0)
physicalRuntime_004823c7:
    FST dword ptr [ESP + 0xa94]
physicalRuntime_004823ce:
    FLD dword ptr [ESP + 0xc48]
physicalRuntime_004823d5:
    FMUL dword ptr [ESP + 0xb54]
physicalRuntime_004823dc:
    FADD dword ptr [ESP + 0xc6c]
physicalRuntime_004823e3:
    FLD dword ptr [ESP + 0xc54]
physicalRuntime_004823ea:
    FMUL dword ptr [ESP + 0xb58]
physicalRuntime_004823f1:
    FADDP ST(1), ST(0)
physicalRuntime_004823f3:
    FLD dword ptr [ESP + 0xc60]
physicalRuntime_004823fa:
    FMUL dword ptr [ESP + 0xb5c]
physicalRuntime_00482401:
    FADDP ST(1), ST(0)
physicalRuntime_00482403:
    FSTP dword ptr [ESP + 0xa98]
physicalRuntime_0048240a:
    FLD dword ptr [ESP + 0xc4c]
physicalRuntime_00482411:
    FMUL dword ptr [ESP + 0xb54]
physicalRuntime_00482418:
    FADD dword ptr [ESP + 0xc70]
physicalRuntime_0048241f:
    FLD dword ptr [ESP + 0xc58]
physicalRuntime_00482426:
    FMUL dword ptr [ESP + 0xb58]
physicalRuntime_0048242d:
    FADDP ST(1), ST(0)
physicalRuntime_0048242f:
    FLD dword ptr [ESP + 0xc64]
physicalRuntime_00482436:
    FMUL dword ptr [ESP + 0xb5c]
physicalRuntime_0048243d:
    FADDP ST(1), ST(0)
physicalRuntime_0048243f:
    FSTP dword ptr [ESP + 0xa9c]
physicalRuntime_00482446:
    FLD dword ptr [ESP + 0xa10]
physicalRuntime_0048244d:
    FCOM ST(1)
physicalRuntime_0048244f:
    FNSTSW AX
physicalRuntime_00482451:
    SAHF
physicalRuntime_00482452:
    FXCH ST(1)
physicalRuntime_00482454:
    FCOM ST(4)
physicalRuntime_00482456:
    FNSTSW AX
physicalRuntime_00482458:
    JBE physicalRuntime_0048245c
physicalRuntime_0048245a:
    FST ST(1)
physicalRuntime_0048245c:
    SAHF
physicalRuntime_0048245d:
    MOV EDX,dword ptr [ESP + 0xd8]
physicalRuntime_00482464:
    FXCH ST(1)
physicalRuntime_00482466:
    FSTP dword ptr [ESP + 0xa10]
physicalRuntime_0048246d:
    FXCH ST(3)
physicalRuntime_0048246f:
    JA physicalRuntime_00482473
physicalRuntime_00482471:
    FST ST(3)
physicalRuntime_00482473:
    FSTP ST(0)
physicalRuntime_00482475:
    FXCH ST(2)
physicalRuntime_00482477:
    FSTP dword ptr [ESP + 0xa1c]
physicalRuntime_0048247e:
    ADD ESI,0xc
physicalRuntime_00482481:
    FLD dword ptr [ESP + 0xa98]
physicalRuntime_00482488:
    FLD dword ptr [ESP + 0xa14]
physicalRuntime_0048248f:
    FCOM ST(1)
physicalRuntime_00482491:
    FNSTSW AX
physicalRuntime_00482493:
    SAHF
physicalRuntime_00482494:
    FXCH ST(1)
physicalRuntime_00482496:
    FCOM ST(2)
physicalRuntime_00482498:
    FNSTSW AX
physicalRuntime_0048249a:
    JBE physicalRuntime_0048249e
physicalRuntime_0048249c:
    FST ST(1)
physicalRuntime_0048249e:
    SAHF
physicalRuntime_0048249f:
    FXCH ST(1)
physicalRuntime_004824a1:
    FSTP dword ptr [ESP + 0xa14]
physicalRuntime_004824a8:
    FXCH ST(1)
physicalRuntime_004824aa:
    JA physicalRuntime_004824ae
physicalRuntime_004824ac:
    FST ST(1)
physicalRuntime_004824ae:
    FSTP ST(0)
physicalRuntime_004824b0:
    FSTP dword ptr [ESP + 0xa20]
physicalRuntime_004824b7:
    FLD dword ptr [ESP + 0xa9c]
physicalRuntime_004824be:
    FLD dword ptr [ESP + 0xa18]
physicalRuntime_004824c5:
    FCOM ST(1)
physicalRuntime_004824c7:
    FNSTSW AX
physicalRuntime_004824c9:
    SAHF
physicalRuntime_004824ca:
    FXCH ST(1)
physicalRuntime_004824cc:
    JBE physicalRuntime_004824d0
physicalRuntime_004824ce:
    FST ST(1)
physicalRuntime_004824d0:
    FCOM ST(2)
physicalRuntime_004824d2:
    FNSTSW AX
physicalRuntime_004824d4:
    SAHF
physicalRuntime_004824d5:
    FXCH ST(1)
physicalRuntime_004824d7:
    FSTP dword ptr [ESP + 0xa18]
physicalRuntime_004824de:
    FXCH ST(1)
physicalRuntime_004824e0:
    JA physicalRuntime_004824e4
physicalRuntime_004824e2:
    FST ST(1)
physicalRuntime_004824e4:
    FSTP ST(0)
physicalRuntime_004824e6:
    FSTP dword ptr [ESP + 0xa24]
physicalRuntime_004824ed:
    CMP EDX,ESI
physicalRuntime_004824ef:
    JA physicalRuntime_004821b7
physicalRuntime_004824f5:
    MOV EDX,dword ptr [ESP + 0xe4]
physicalRuntime_004824fc:
    MOV ECX,dword ptr [ESP + 0xdc]
physicalRuntime_00482503:
    ADD EDX,0xc
physicalRuntime_00482506:
    CMP EDX,0x18
physicalRuntime_00482509:
    JL physicalRuntime_0048219d
physicalRuntime_0048250f:
    MOV ESI,dword ptr [ESP + 0x44]
physicalRuntime_00482513:
    MOV EDI,dword ptr [ESP + 0x4c]
physicalRuntime_00482517:
    MOV ECX,dword ptr [EDI + 0x234]
physicalRuntime_0048251d:
    LEA EDX,[ESP + 0xa10]
physicalRuntime_00482524:
    CALL Native00467b3c
physicalRuntime_00482529:
    LEA EAX,[ESP + 0xc44]
physicalRuntime_00482530:
    PUSH dword ptr [EDI + 0x108]
physicalRuntime_00482536:
    PUSH EAX
physicalRuntime_00482537:
    MOV ECX,dword ptr [ESP + 0xe4]
physicalRuntime_0048253e:
    CALL Native0046f868
physicalRuntime_00482543:
    ADD EBX,0x1a8
physicalRuntime_00482549:
    INC ESI
physicalRuntime_0048254a:
    CMP ESI,dword ptr [EDI + 0x1f0]
physicalRuntime_00482550:
    JL physicalRuntime_0047f336
physicalRuntime_00482556:
    MOV ESI,dword ptr [ESP + 0x50]
physicalRuntime_0048255a:
    MOV EDX,dword ptr [ESP + 0x54]
physicalRuntime_0048255e:
    MOV EDX,dword ptr [EDX + 0x4]
physicalRuntime_00482561:
    INC ESI
physicalRuntime_00482562:
    CMP ESI,EDX
physicalRuntime_00482564:
    JL physicalRuntime_0047f089
physicalRuntime_0048256a:
    MOV ESI,dword ptr [ESP + 0x58]
physicalRuntime_0048256e:
    MOV EDI,dword ptr [ESP + 0x60]
physicalRuntime_00482572:
    MOV EBX,dword ptr [ESP + 0x7c]
physicalRuntime_00482576:
    INC ESI
physicalRuntime_00482577:
    CMP ESI,EDI
physicalRuntime_00482579:
    JLE physicalRuntime_0047f053
physicalRuntime_0048257f:
    MOV EAX,dword ptr [ESP + 0x5c]
physicalRuntime_00482583:
    MOV ECX,dword ptr [ESP + 0x6c]
physicalRuntime_00482587:
    MOV EDX,dword ptr [ESP + 0x74]
physicalRuntime_0048258b:
    INC EAX
physicalRuntime_0048258c:
    CMP EAX,ECX
physicalRuntime_0048258e:
    JLE physicalRuntime_0047f045
physicalRuntime_00482594:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_00482598:
    MOV ESI,dword ptr [ESP + 0x78]
physicalRuntime_0048259c:
    INC EBX
physicalRuntime_0048259d:
    CMP EBX,EDX
physicalRuntime_0048259f:
    JLE physicalRuntime_0047f033
physicalRuntime_004825a5:
    MOV EBX,dword ptr [ESP + 0x1c]
physicalRuntime_004825a9:
    MOV EAX,dword ptr [ESP + 0x24]
physicalRuntime_004825ad:
    INC EAX
physicalRuntime_004825ae:
    CMP EAX,dword ptr [EBX + 0x1f0]
physicalRuntime_004825b4:
    MOV dword ptr [ESP + 0x24],EAX
physicalRuntime_004825b8:
    JL physicalRuntime_004792e0
physicalRuntime_004825be:
    MOV EAX,dword ptr [ESP + 0x64]
physicalRuntime_004825c2:
    MOV ESI,dword ptr [ESP + 0x68]
physicalRuntime_004825c6:
    ADD ESP,0xd18
physicalRuntime_004825cc:
    POP EBX
physicalRuntime_004825cd:
    POP EDI
physicalRuntime_004825ce:
    MOV ESP,EBP
physicalRuntime_004825d0:
    POP EBP
physicalRuntime_004825d1:
    RET 0x4
physicalRuntime_004825d4:
    MOV EAX,0x1
physicalRuntime_004825d9:
    ADD ESP,0xd18
physicalRuntime_004825df:
    POP EBX
physicalRuntime_004825e0:
    POP EDI
physicalRuntime_004825e1:
    MOV ESP,EBP
physicalRuntime_004825e3:
    POP EBP
physicalRuntime_004825e4:
    RET 0x4
physicalRuntime_004825e7:
    FSTP ST(3)
physicalRuntime_004825e9:
    FLD dword ptr [physicalRuntimeConstant008faad0]
physicalRuntime_004825ef:
    JMP physicalRuntime_0047b63d
physicalRuntime_004825f4:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931254]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_004825fa:
    JMP physicalRuntime_0047e939
physicalRuntime_004825ff:
    MOV EDX,dword ptr [ESP + 0x54]
physicalRuntime_00482603:
    MOV EDX,dword ptr [EDX + 0x4]
physicalRuntime_00482606:
    JMP physicalRuntime_00482561
physicalRuntime_0048260b:
    FSTP ST(0)
physicalRuntime_0048260d:
    JMP physicalRuntime_0047b7de
