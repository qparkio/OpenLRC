//Full native 00564460; source only from output/garage_wheel_effect_and_loader_helpers.
loader_00564460:
    PUSH EBP
loader_00564461:
    MOV EBP,ESP
loader_00564463:
    PUSH -0x1
loader_00564465:
    PUSH offset lrcVehicleLoaderHandler00564460
loader_0056446a:
    MOV EAX,FS:[0x0]
loader_00564470:
    PUSH EAX
loader_00564471:
    MOV dword ptr FS:[0x0],ESP
loader_00564478:
    SUB ESP,0x6c
loader_0056447b:
    MOV dword ptr [EBP + -0x10],ESP
loader_0056447e:
    MOV dword ptr [EBP + -0x34],EDI
loader_00564481:
    MOV dword ptr [EBP + -0x30],ESI
loader_00564484:
    MOV dword ptr [EBP + -0x2c],EBX
loader_00564487:
    MOV dword ptr [EBP + -0x28],ECX
loader_0056448a:
    MOV EAX,dword ptr [EBP + 0x8]
loader_0056448d:
    MOV EDX,dword ptr [EAX + 0x8]
loader_00564490:
    TEST EDX,EDX
loader_00564492:
    MOV dword ptr [EBP + -0x24],EDX
loader_00564495:
    JZ loader_005647f3
loader_0056449b:
    MOV EAX,dword ptr [EBP + 0x8]
loader_0056449e:
    CMP dword ptr [EAX + 0x4],0x0
loader_005644a2:
    JLE loader_005647f3
loader_005644a8:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV EAX,[EDX]
    POP EDX
loader_005644ad:
    TEST EAX,EAX
loader_005644af:
    MOV dword ptr [EBP + -0x1c],EAX
loader_005644b2:
    JZ loader_005647b0
loader_005644b8:
    MOV ECX,EAX
loader_005644ba:
    CALL loaderResetBlock
loader_005644bf:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009a10e8]
    MOV EBX,dword ptr [EAX]
    POP EAX
loader_005644c5:
    MOV EAX,dword ptr [EBP + -0x24]
loader_005644c8:
    MOV ECX,dword ptr [EBP + 0x10]
loader_005644cb:
    PUSH EAX
loader_005644cc:
    CALL loaderFindName
loader_005644d1:
    PUSH -0x1
loader_005644d3:
    MOV ECX,dword ptr [EBP + 0x10]
loader_005644d6:
    PUSH EAX
loader_005644d7:
    CALL loaderFindNextBlock
loader_005644dc:
    MOV dword ptr [EBP + -0x1c],EAX
loader_005644df:
    TEST EAX,EAX
loader_005644e1:
    JZ loader_005647a8
loader_005644e7:
    LEA EAX,[EBP + -0x44]
loader_005644ea:
    MOV ECX,dword ptr [EBP + 0x8]
loader_005644ed:
    PUSH dword ptr [EBP + 0xc]
loader_005644f0:
    PUSH EAX
loader_005644f1:
    CALL loaderConcatString
loader_005644f6:
    MOV dword ptr [EBP + -0x4],0x1
loader_005644fd:
    PUSH 0x0
loader_005644ff:
    MOV ECX,dword ptr [EBP + -0x1c]
loader_00564502:
    PUSH offset loaderText009c7fd0
loader_00564507:
    CALL loaderBlockReal
loader_0056450c:
    FSTP dword ptr [EBP + -0x20]
loader_0056450f:
    XOR EAX,EAX
loader_00564511:
    LEA EBX,[EBP + -0x64]
loader_00564514:
    LEA EDX,[EBP + -0x58]
loader_00564517:
    MOV dword ptr [EBP + -0x58],EAX
loader_0056451a:
    MOV ECX,dword ptr [EBP + -0x1c]
loader_0056451d:
    MOV dword ptr [EBP + -0x54],EAX
loader_00564520:
    MOV dword ptr [EBP + -0x50],EAX
loader_00564523:
    PUSH EDX
loader_00564524:
    PUSH offset loaderText009cdc48
loader_00564529:
    PUSH EBX
loader_0056452a:
    CALL loaderBlockPoint3
loader_0056452f:
    FLD dword ptr [EBP + -0x64]
loader_00564532:
    MOV EAX,dword ptr [EBP + -0x28]
loader_00564535:
    MOV EDX,0xffffffff
loader_0056453a:
    FSUB dword ptr [EAX + 0xa40]
loader_00564540:
    MOV EBX,dword ptr [EBP + -0x3c]
loader_00564543:
    TEST EBX,EBX
loader_00564545:
    FLD dword ptr [EBP + -0x60]
loader_00564548:
    FSUB dword ptr [EAX + 0xa44]
loader_0056454e:
    FLD dword ptr [EBP + -0x5c]
loader_00564551:
    FSUB dword ptr [EAX + 0xa48]
loader_00564557:
    FXCH ST(2)
loader_00564559:
    FSTP dword ptr [EBP + -0x70]
loader_0056455c:
    FSTP dword ptr [EBP + -0x6c]
loader_0056455f:
    FSTP dword ptr [EBP + -0x68]
loader_00564562:
    MOV dword ptr [EBP + -0x18],EDX
loader_00564565:
    JZ loader_0056479e
loader_0056456b:
    CMP dword ptr [EBP + -0x40],0x0
loader_0056456f:
    JLE loader_0056479e
loader_00564575:
    MOV EDI,EBX
loader_00564577:
    MOV ESI,offset loaderText009bc520
loader_0056457c:
    MOV DL,byte ptr [EDI]
loader_0056457e:
    CMP DL,byte ptr [ESI]
loader_00564580:
    JNZ loader_0056459c
loader_00564582:
    OR DL,DL
loader_00564584:
    JZ loader_00564598
loader_00564586:
    MOV DL,byte ptr [EDI + 0x1]
loader_00564589:
    CMP DL,byte ptr [ESI + 0x1]
loader_0056458c:
    JNZ loader_0056459c
loader_0056458e:
    ADD EDI,0x2
loader_00564591:
    ADD ESI,0x2
loader_00564594:
    OR DL,DL
loader_00564596:
    JNZ loader_0056457c
loader_00564598:
    XOR EAX,EAX
loader_0056459a:
    JMP loader_005645a1
loader_0056459c:
    SBB EAX,EAX
loader_0056459e:
    OR EAX,0x1
loader_005645a1:
    TEST EAX,EAX
loader_005645a3:
    JZ loader_0056462f
loader_005645a9:
    XOR ECX,ECX
loader_005645ab:
    MOV EAX,dword ptr [EBP + -0x28]
loader_005645ae:
    LEA EDX,[EAX + 0x1bc]
loader_005645b4:
    MOV dword ptr [EBP + -0x1c],EDX
loader_005645b7:
    MOV ESI,dword ptr [EDX + 0x4]
loader_005645ba:
    TEST ESI,ESI
loader_005645bc:
    MOV dword ptr [EBP + -0x24],ESI
loader_005645bf:
    JLE loader_0056462f
loader_005645c1:
    MOV EAX,EDX
loader_005645c3:
    MOV EDX,dword ptr [EAX + 0x8]
loader_005645c6:
    MOV dword ptr [EBP + -0x14],EDX
loader_005645c9:
    LEA ESI,[ECX + ECX*0x1]
loader_005645cc:
    ADD ESI,ESI
loader_005645ce:
    ADD ESI,ESI
loader_005645d0:
    ADD ESI,ESI
loader_005645d2:
    ADD ESI,ESI
loader_005645d4:
    ADD ESI,ESI
loader_005645d6:
    ADD ESI,dword ptr [EBP + -0x14]
loader_005645d9:
    TEST EBX,EBX
loader_005645db:
    JZ loader_00564752
loader_005645e1:
    CMP dword ptr [EBP + -0x40],0x0
loader_005645e5:
    JLE loader_00564752
loader_005645eb:
    MOV EDI,EBX
loader_005645ed:
    MOV DL,byte ptr [EDI]
loader_005645ef:
    CMP DL,byte ptr [ESI]
loader_005645f1:
    JNZ loader_0056460d
loader_005645f3:
    OR DL,DL
loader_005645f5:
    JZ loader_00564609
loader_005645f7:
    MOV DL,byte ptr [EDI + 0x1]
loader_005645fa:
    CMP DL,byte ptr [ESI + 0x1]
loader_005645fd:
    JNZ loader_0056460d
loader_005645ff:
    ADD EDI,0x2
loader_00564602:
    ADD ESI,0x2
loader_00564605:
    OR DL,DL
loader_00564607:
    JNZ loader_005645ed
loader_00564609:
    XOR EAX,EAX
loader_0056460b:
    JMP loader_00564612
loader_0056460d:
    SBB EAX,EAX
loader_0056460f:
    OR EAX,0x1
loader_00564612:
    TEST EAX,EAX
loader_00564614:
    JZ loader_00564620
loader_00564616:
    INC ECX
loader_00564617:
    MOV EAX,dword ptr [EBP + -0x24]
loader_0056461a:
    CMP ECX,EAX
loader_0056461c:
    JL loader_005645c9
loader_0056461e:
    JMP loader_00564623
loader_00564620:
    MOV dword ptr [EBP + -0x18],ECX
loader_00564623:
    MOV EAX,dword ptr [EBP + -0x18]
loader_00564626:
    CMP EAX,-0x1
loader_00564629:
    JNZ loader_005646c6
loader_0056462f:
    FLD dword ptr [EBP + -0x20]
loader_00564632:
    FCOMP dword ptr [loaderConstant008fca0c]
loader_00564638:
    FNSTSW AX
loader_0056463a:
    SAHF
loader_0056463b:
    JZ loader_00564791
loader_00564641:
    MOV EBX,dword ptr [EBP + -0x28]
loader_00564644:
    LEA EDX,[EBX + 0x1bc]
loader_0056464a:
    MOV EAX,dword ptr [EDX + 0x4]
loader_0056464d:
    MOV dword ptr [EBP + -0x1c],EDX
loader_00564650:
    LEA EBX,[EAX + 0x1]
loader_00564653:
    MOV dword ptr [EBP + -0x18],EAX
loader_00564656:
    MOV EAX,dword ptr [EDX]
loader_00564658:
    CMP EBX,EAX
loader_0056465a:
    JG loader_00564663
loader_0056465c:
    MOV EAX,EDX
loader_0056465e:
    MOV dword ptr [EAX + 0x4],EBX
loader_00564661:
    JMP loader_005646c6
loader_00564663:
    JLE loader_00564680
loader_00564665:
    ADD EBX,0x7
loader_00564668:
    MOV EAX,0x80000001
loader_0056466d:
    IMUL EBX
loader_0056466f:
    ADD EDX,EBX
loader_00564671:
    SAR EDX,0x2
loader_00564674:
    SAR EBX,0x1f
loader_00564677:
    SUB EDX,EBX
loader_00564679:
    ADD EDX,EDX
loader_0056467b:
    ADD EDX,EDX
loader_0056467d:
    LEA EBX,[EDX + EDX*0x1]
loader_00564680:
    MOV EAX,dword ptr [EBP + -0x1c]
loader_00564683:
    MOV ESI,dword ptr [EAX + 0xc]
loader_00564686:
    ADD EBX,EBX
loader_00564688:
    ADD EBX,EBX
loader_0056468a:
    ADD EBX,EBX
loader_0056468c:
    ADD EBX,EBX
loader_0056468e:
    ADD EBX,EBX
loader_00564690:
    ADD EBX,EBX
loader_00564692:
    MOV EDX,dword ptr [ESI]
loader_00564694:
    PUSH EBX
loader_00564695:
    MOV ECX,ESI
loader_00564697:
    PUSH dword ptr [EAX + 0x8]
loader_0056469a:
    CALL dword ptr [EDX + 0x20]
loader_0056469d:
    MOV EBX,EAX
loader_0056469f:
    MOV EDX,dword ptr [ESI]
loader_005646a1:
    MOV ECX,ESI
loader_005646a3:
    PUSH EBX
loader_005646a4:
    CALL dword ptr [EDX + 0x8]
loader_005646a7:
    TEST EBX,EBX
loader_005646a9:
    JZ loader_00564763
loader_005646af:
    SHR EAX,0x6
loader_005646b2:
    MOV EDX,dword ptr [EBP + -0x1c]
loader_005646b5:
    MOV dword ptr [EDX],EAX
loader_005646b7:
    MOV EAX,dword ptr [EDX + 0x4]
loader_005646ba:
    MOV dword ptr [EDX + 0x8],EBX
loader_005646bd:
    LEA EBX,[EAX + 0x1]
loader_005646c0:
    MOV dword ptr [EBP + -0x18],EAX
loader_005646c3:
    MOV dword ptr [EDX + 0x4],EBX
loader_005646c6:
    ADD ESP,-0xc
loader_005646c9:
    MOV EAX,dword ptr [EBP + -0x18]
loader_005646cc:
    LEA EDX,[EBP + -0x70]
loader_005646cf:
    MOV dword ptr [ESP],EAX
loader_005646d2:
    MOV ECX,dword ptr [EBP + -0x28]
loader_005646d5:
    FLD dword ptr [EBP + -0x20]
loader_005646d8:
    FSTP dword ptr [ESP + 0x4]
loader_005646dc:
    MOV dword ptr [ESP + 0x8],EDX
loader_005646e0:
    CALL SetPhysicalBodyData
loader_005646e5:
    MOV EAX,dword ptr [EBP + -0x18]
loader_005646e8:
    LEA ESI,[EAX + EAX*0x1]
loader_005646eb:
    ADD ESI,ESI
loader_005646ed:
    ADD ESI,ESI
loader_005646ef:
    ADD ESI,ESI
loader_005646f1:
    ADD ESI,ESI
loader_005646f3:
    ADD ESI,ESI
loader_005646f5:
    MOV EDX,dword ptr [EBP + -0x1c]
loader_005646f8:
    MOV EDI,dword ptr [EBP + -0x3c]
loader_005646fb:
    ADD ESI,dword ptr [EDX + 0x8]
loader_005646fe:
    TEST EDI,EDI
loader_00564700:
    JZ loader_0056475c
loader_00564702:
    CMP dword ptr [EBP + -0x40],0x0
loader_00564706:
    JLE loader_0056475c
loader_00564708:
    MOV DL,byte ptr [EDI]
loader_0056470a:
    INC EDI
loader_0056470b:
    MOV byte ptr [ESI],DL
loader_0056470d:
    INC ESI
loader_0056470e:
    TEST DL,DL
loader_00564710:
    JNZ loader_00564708
loader_00564712:
    LEA EAX,[EBP + -0x44]
loader_00564715:
    MOV dword ptr [EBP + -0x48],EAX
loader_00564718:
    MOV dword ptr [EBP + -0x4],0x2
loader_0056471f:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_00564726:
    MOV EAX,dword ptr [EBP + -0x3c]
loader_00564729:
    TEST EAX,EAX
loader_0056472b:
    JZ loader_00564736
loader_0056472d:
    MOV ECX,dword ptr [EBP + -0x38]
loader_00564730:
    MOV EDX,dword ptr [ECX]
loader_00564732:
    PUSH EAX
loader_00564733:
    CALL dword ptr [EDX + 0x24]
loader_00564736:
    MOV EAX,dword ptr [EBP + -0x18]
loader_00564739:
    MOV EDI,dword ptr [EBP + -0x34]
loader_0056473c:
    MOV ESI,dword ptr [EBP + -0x30]
loader_0056473f:
    MOV EBX,dword ptr [EBP + -0x2c]
loader_00564742:
    MOV ECX,dword ptr [EBP + -0xc]
loader_00564745:
    MOV dword ptr FS:[0x0],ECX
loader_0056474c:
    MOV ESP,EBP
loader_0056474e:
    POP EBP
loader_0056474f:
    RET 0xc
loader_00564752:
    MOV EDI,offset loaderText009bc520
loader_00564757:
    JMP loader_005645ed
loader_0056475c:
    MOV EDI,offset loaderText009bc520
loader_00564761:
    JMP loader_00564708
loader_00564763:
    MOV EAX,dword ptr [EBP + -0x28]
loader_00564766:
    LEA ECX,[EAX + 0x1c4]
loader_0056476c:
    LEA EBX,[EAX + 0x1c0]
loader_00564772:
    PUSH 0x8
loader_00564774:
    MOV EDX,dword ptr [EBP + -0x1c]
loader_00564777:
    PUSH 0x0
loader_00564779:
    PUSH 0x40
loader_0056477b:
    PUSH 0x1
loader_0056477d:
    PUSH dword ptr [EDX + 0x4]
loader_00564780:
    PUSH dword ptr [EDX + 0xc]
loader_00564783:
    PUSH EBX
loader_00564784:
    CALL loaderInsertArray
loader_00564789:
    MOV dword ptr [EBP + -0x18],EAX
loader_0056478c:
    JMP loader_005646c6
loader_00564791:
    MOV EAX,0xffffffff
loader_00564796:
    MOV dword ptr [EBP + -0x18],EAX
loader_00564799:
    JMP loader_00564712
loader_0056479e:
    MOV EDI,offset loaderText009bc520
loader_005647a3:
    JMP loader_00564577
loader_005647a8:
    MOV dword ptr [EBP + -0x1c],EBX
loader_005647ab:
    JMP loader_005644e7
loader_005647b0:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a2c]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_005647b6:
    MOV dword ptr [EBP + -0x74],ECX
loader_005647b9:
    MOV EAX,dword ptr [ECX]
loader_005647bb:
    PUSH 0x30
loader_005647bd:
    CALL dword ptr [EAX + 0x10]
loader_005647c0:
    MOV dword ptr [EBP + -0x1c],EAX
loader_005647c3:
    TEST EAX,EAX
loader_005647c5:
    MOV dword ptr [EBP + -0x78],EAX
loader_005647c8:
    JZ loader_005647ec
loader_005647ca:
    MOV dword ptr [EBP + -0x4],0x0
loader_005647d1:
    MOV ECX,EAX
loader_005647d3:
    CALL loaderConstructBlock
loader_005647d8:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_005647df:
    MOV EAX,dword ptr [EBP + -0x1c]
loader_005647e2:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV [EDX],EAX
    POP EDX
loader_005647e7:
    JMP loader_005644b8
loader_005647ec:
    XOR EAX,EAX
loader_005647ee:
    MOV dword ptr [EBP + -0x1c],EAX
loader_005647f1:
    JMP loader_005647df
loader_005647f3:
    MOV EAX,offset loaderText009bc520
loader_005647f8:
    MOV dword ptr [EBP + -0x24],EAX
loader_005647fb:
    JMP loader_005644a8
