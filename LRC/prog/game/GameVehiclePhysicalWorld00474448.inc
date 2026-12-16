//Native 00474448; complete source from output/garage_physical_step_and_recompute; source analysis only.
world_00474448:
    PUSH EBX
world_00474449:
    MOV EBX,ESP
world_0047444b:
    AND ESP,0xfffffff8
world_0047444e:
    PUSH EBP
world_0047444f:
    PUSH EBP
world_00474450:
    MOV EBP,dword ptr [EBX + 0x4]
world_00474453:
    MOV dword ptr [ESP + 0x4],EBP
world_00474457:
    MOV EBP,ESP
world_00474459:
    PUSH -0x1
world_0047445b:
    PUSH 0x0
world_00474460:
    MOV EAX,0x0
world_00474466:
    PUSH EAX
world_00474467:
world_0047446e:
    SUB ESP,0x144
world_00474474:
    MOV dword ptr [EBP + -0x10],ESP
world_00474477:
    MOV dword ptr [EBP + -0x14],EBX
world_0047447a:
    MOV dword ptr [EBP + -0x40],EDI
world_0047447d:
    MOV dword ptr [EBP + -0x3c],ESI
world_00474480:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931308]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
world_00474487:
    TEST EAX,EAX
world_00474489:
    JNZ world_0047449e
world_0047448b:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931220]
    MOV EAX,[EDX]
    POP EDX
world_00474490:
    INC EAX
world_00474491:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0092a770]
    CMP EAX,dword ptr [EDX]
    POP EDX
world_00474497:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931220]
    MOV [EDX],EAX
    POP EDX
world_0047449c:
    JGE world_004744b7
world_0047449e:
    MOV EDI,dword ptr [EBP + -0x40]
world_004744a1:
    MOV ESI,dword ptr [EBP + -0x3c]
world_004744a4:
    MOV ECX,dword ptr [EBP + -0xc]
world_004744a7:
world_004744ae:
    MOV ESP,EBP
world_004744b0:
    POP EBP
world_004744b1:
    MOV ESP,EBX
world_004744b3:
    POP EBX
world_004744b4:
    RET 0x4
world_004744b7:
    FLD dword ptr [EBX + 0x8]
world_004744ba:
    FCOMP dword ptr [worldConstant008faa44]
world_004744c0:
    FNSTSW AX
world_004744c2:
    SAHF
world_004744c3:
    JZ world_00475832
world_004744c9:
    CALL worldFpClear
world_004744ce:
    XOR EAX,EAX
world_004744d0:
    PUSH EAX
world_004744d1:
    PUSH EAX
world_004744d2:
    CALL worldControlFp
world_004744d7:
    MOV dword ptr [EBP - 0x120],EAX
world_004744dd:
    PUSH 0x8001f
world_004744e2:
    PUSH 0x3
world_004744e4:
    CALL worldControlFp
world_004744e9:
    ADD ESP,0x10
world_004744ec:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0092a750]
    FLD float ptr [EDX]
    POP EDX
world_004744f2:
    FCOM dword ptr [EBX + 0x8]
world_004744f5:
    FNSTSW AX
world_004744f7:
    SAHF
world_004744f8:
    JZ world_00475851
world_004744fe:
    FDIVR dword ptr [EBX + 0x8]
world_00474501:
    XOR EAX,EAX
world_00474503:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931244]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_00474509:
    MOV dword ptr [EBP + -0x2c],EDX
world_0047450c:
    TEST EDX,EDX
world_0047450e:
    JLE world_00475858
world_00474514:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931248]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_0047451a:
    MOV dword ptr [EBP + -0x30],EDX
world_0047451d:
    MOV EDX,dword ptr [EBP + -0x30]
world_00474520:
    MOV EDI,dword ptr [EDX + EAX*0x4]
world_00474523:
    XOR ESI,ESI
world_00474525:
    CMP dword ptr [EDI + 0x1c0],0x0
world_0047452c:
    JLE world_00474f17
world_00474532:
    MOV EDX,dword ptr [EDI + 0x1c4]
world_00474538:
    LEA ECX,[ESI + ESI*0x1]
world_0047453b:
    ADD ECX,ECX
world_0047453d:
    ADD ECX,ECX
world_0047453f:
    INC ESI
world_00474540:
    FLD dword ptr [EDX + ECX*0x8 + 0x20]
world_00474544:
    FLD dword ptr [EDX + ECX*0x8 + 0x2c]
world_00474548:
    FSUB st(0), ST(1)
world_0047454a:
    FMUL st(0), ST(2)
world_0047454c:
    FADDP ST(1), ST(0)
world_0047454e:
    FLD dword ptr [EDX + ECX*0x8 + 0x24]
world_00474552:
    FLD dword ptr [EDX + ECX*0x8 + 0x30]
world_00474556:
    FSUB st(0), ST(1)
world_00474558:
    FMUL st(0), ST(3)
world_0047455a:
    FADDP ST(1), ST(0)
world_0047455c:
    FLD dword ptr [EDX + ECX*0x8 + 0x28]
world_00474560:
    FLD dword ptr [EDX + ECX*0x8 + 0x34]
world_00474564:
    FSUB st(0), ST(1)
world_00474566:
    FMUL st(0), ST(4)
world_00474568:
    FADDP ST(1), ST(0)
world_0047456a:
    FXCH ST(2)
world_0047456c:
    FSTP dword ptr [EDX + ECX*0x8 + 0x2c]
world_00474570:
    FSTP dword ptr [EDX + ECX*0x8 + 0x30]
world_00474574:
    FSTP dword ptr [EDX + ECX*0x8 + 0x34]
world_00474578:
    CMP ESI,dword ptr [EDI + 0x1c0]
world_0047457e:
    JL world_00474532
world_00474580:
    JMP world_00474f17
world_00474597:
    MOV EBX,dword ptr [EBP + -0x14]
world_0047459a:
    XOR EAX,EAX
world_0047459c:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931310]
    CMP dword ptr [EDX],0x0
    POP EDX
world_004745a3:
    MOV dword ptr [EBP + -0x2c],EAX
world_004745a6:
    JLE world_00474b65
world_004745ac:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931314]
    MOV EAX,[EDX]
    POP EDX
world_004745b1:
    MOV EDX,dword ptr [EBP + -0x2c]
world_004745b4:
    MOV ECX,dword ptr [EAX + EDX*0x4]
world_004745b7:
    MOV dword ptr [EBP + -0x24],ECX
world_004745ba:
    CMP dword ptr [ECX + 0x11c],0x0
world_004745c1:
    JZ world_004745d6
world_004745c3:
    MOV EAX,ECX
world_004745c5:
    MOV ECX,dword ptr [EAX + 0x11c]
world_004745cb:
    MOV EDX,dword ptr [ECX]
world_004745cd:
    PUSH EAX
    MOV EAX,dword ptr [worldReference0092a750]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
world_004745d3:
    CALL dword ptr [EDX + 0x8]
world_004745d6:
    MOV EDX,dword ptr [EBP + -0x24]
world_004745d9:
    FLD dword ptr [EDX + 0x238]
world_004745df:
    FCOMP dword ptr [EDX + 0x244]
world_004745e5:
    FNSTSW AX
world_004745e7:
    SAHF
world_004745e8:
    JA world_0047460c
world_004745ea:
    FLD dword ptr [EDX + 0x23c]
world_004745f0:
    FCOMP dword ptr [EDX + 0x248]
world_004745f6:
    FNSTSW AX
world_004745f8:
    SAHF
world_004745f9:
    JA world_0047460c
world_004745fb:
    FLD dword ptr [EDX + 0x240]
world_00474601:
    FCOMP dword ptr [EDX + 0x24c]
world_00474607:
    FNSTSW AX
world_00474609:
    SAHF
world_0047460a:
    JBE world_00474613
world_0047460c:
    MOV EAX,0x1
world_00474611:
    JMP world_00474615
world_00474613:
    XOR EAX,EAX
world_00474615:
    TEST EAX,EAX
world_00474617:
    JNZ world_0047462b
world_00474619:
    MOV EAX,EDX
world_0047461b:
    TEST dword ptr [EAX + 0x250],0x800
world_00474625:
    JZ world_00474b52
world_0047462b:
    MOV EAX,EDX
world_0047462d:
    TEST dword ptr [EAX + 0x250],0x800
world_00474637:
    JZ world_004746ab
world_00474639:
    MOV EDX,0x7f7fffff
world_0047463e:
    MOV EDI,0xff7fffff
world_00474643:
    MOV dword ptr [EBP - 0x12c],EDX
world_00474649:
    MOV dword ptr [EBP - 0x128],EDX
world_0047464f:
    MOV dword ptr [EBP - 0x124],EDX
world_00474655:
    MOV dword ptr [EAX + 0x238],0x7f7fffff
world_0047465f:
    MOV ECX,dword ptr [EBP - 0x128]
world_00474665:
    MOV dword ptr [EAX + 0x23c],ECX
world_0047466b:
    MOV ESI,dword ptr [EBP - 0x124]
world_00474671:
    MOV dword ptr [EAX + 0x240],ESI
world_00474677:
    MOV dword ptr [EBP - 0x138],EDI
world_0047467d:
    MOV dword ptr [EBP - 0x134],EDI
world_00474683:
    MOV dword ptr [EBP - 0x130],EDI
world_00474689:
    MOV dword ptr [EAX + 0x244],0xff7fffff
world_00474693:
    MOV EDX,dword ptr [EBP - 0x134]
world_00474699:
    MOV dword ptr [EAX + 0x248],EDX
world_0047469f:
    MOV EDX,dword ptr [EBP - 0x130]
world_004746a5:
    MOV dword ptr [EAX + 0x24c],EDX
world_004746ab:
    MOV ECX,EAX
world_004746ad:
    MOV EDX,dword ptr [ECX]
world_004746af:
    LEA EAX,[EBP - 0xb8]
world_004746b5:
    PUSH EAX
world_004746b6:
    CALL dword ptr [EDX]
world_004746b8:
    XOR EAX,EAX
world_004746ba:
    MOV EDX,dword ptr [EBP + -0x24]
world_004746bd:
    CMP dword ptr [EDX + 0x1f0],0x0
world_004746c4:
    MOV dword ptr [EBP + -0x28],EAX
world_004746c7:
    JLE world_00474b52
world_004746cd:
    MOV EDX,dword ptr [EBP + -0x28]
world_004746d0:
    LEA ESI,[EDX + EDX*0x1]
world_004746d3:
    ADD ESI,ESI
world_004746d5:
    SUB ESI,EDX
world_004746d7:
    LEA ECX,[EDX + ESI*0x4]
world_004746da:
    LEA EDI,[EDX + ECX*0x4]
world_004746dd:
    MOV dword ptr [EBP + -0x34],EDI
world_004746e0:
    LEA ESI,[EDI + EDI*0x1]
world_004746e3:
    ADD ESI,ESI
world_004746e5:
    ADD ESI,ESI
world_004746e7:
    MOV EAX,dword ptr [EBP + -0x24]
world_004746ea:
    MOV EAX,dword ptr [EAX + 0x1f4]
world_004746f0:
    MOV dword ptr [EBP + -0x30],EAX
world_004746f3:
    ADD ESI,EAX
world_004746f5:
    MOV EAX,0x7f7fffff
world_004746fa:
    MOV dword ptr [EBP - 0xc4],EAX
world_00474700:
    MOV dword ptr [EBP - 0xc0],EAX
world_00474706:
    MOV dword ptr [EBP - 0xbc],EAX
world_0047470c:
    MOV EAX,0xff7fffff
world_00474711:
    MOV dword ptr [EBP - 0x88],0x7f7fffff
world_0047471b:
    MOV dword ptr [EBP - 0x84],0x7f7fffff
world_00474725:
    MOV dword ptr [EBP + -0x80],0x7f7fffff
world_0047472c:
    MOV dword ptr [EBP - 0xd0],EAX
world_00474732:
    MOV dword ptr [EBP - 0xcc],EAX
world_00474738:
    MOV dword ptr [EBP - 0xc8],EAX
world_0047473e:
    MOV dword ptr [EBP + -0x7c],0xff7fffff
world_00474745:
    MOV EAX,dword ptr [EBP - 0xcc]
world_0047474b:
    MOV dword ptr [EBP + -0x78],EAX
world_0047474e:
    MOV EAX,dword ptr [EBP - 0xc8]
world_00474754:
    MOV dword ptr [EBP + -0x74],EAX
world_00474757:
    FLD dword ptr [ESI + 0xe8]
world_0047475d:
    FCOMP dword ptr [ESI + 0xf4]
world_00474763:
    FNSTSW AX
world_00474765:
    SAHF
world_00474766:
    JA world_00474793
world_00474768:
    MOV EDX,dword ptr [EBP + -0x30]
world_0047476b:
    MOV ECX,EDI
world_0047476d:
    FLD dword ptr [EDX + ECX*0x8 + 0xec]
world_00474774:
    FCOMP dword ptr [EDX + ECX*0x8 + 0xf8]
world_0047477b:
    FNSTSW AX
world_0047477d:
    SAHF
world_0047477e:
    JA world_00474793
world_00474780:
    FLD dword ptr [EDX + ECX*0x8 + 0xf0]
world_00474787:
    FCOMP dword ptr [EDX + ECX*0x8 + 0xfc]
world_0047478e:
    FNSTSW AX
world_00474790:
    SAHF
world_00474791:
    JBE world_0047479a
world_00474793:
    MOV EAX,0x1
world_00474798:
    JMP world_0047479c
world_0047479a:
    XOR EAX,EAX
world_0047479c:
    TEST EAX,EAX
world_0047479e:
    JNZ world_00474a5f
world_004747a4:
    XOR EAX,EAX
world_004747a6:
    MOV dword ptr [EBP + -0x38],EAX
world_004747a9:
    XOR EDX,EDX
world_004747ab:
    MOV dword ptr [EBP + -0x20],ESI
world_004747ae:
    MOV EAX,dword ptr [EBP + -0x38]
world_004747b1:
    LEA EAX,[EAX + EAX*0x1]
world_004747b4:
    MOV dword ptr [EBP + -0x1c],EDX
world_004747b7:
    ADD EAX,EAX
world_004747b9:
    LEA ECX,[EAX + EAX*0x1]
world_004747bc:
    ADD ECX,EAX
world_004747be:
    MOV EDI,dword ptr [ECX + ESI*0x1 + 0xe8]
world_004747c5:
    LEA EAX,[EDX + EDX*0x1]
world_004747c8:
    FLD dword ptr [ECX + ESI*0x1 + 0xe8]
world_004747cf:
    ADD EAX,EAX
world_004747d1:
    LEA EDX,[EAX + EAX*0x1]
world_004747d4:
    ADD EDX,EAX
world_004747d6:
    MOV EAX,dword ptr [EDX + ESI*0x1 + 0xec]
world_004747dd:
    MOV ECX,dword ptr [EBP + -0x30]
world_004747e0:
    FLD dword ptr [EDX + ESI*0x1 + 0xec]
world_004747e7:
    MOV EDX,dword ptr [EBP + -0x34]
world_004747ea:
    MOV ESI,dword ptr [ECX + EDX*0x8 + 0xf0]
world_004747f1:
    FLD dword ptr [ECX + EDX*0x8 + 0xf0]
world_004747f8:
    MOV dword ptr [EBP + -0x4c],EDI
world_004747fb:
    MOV dword ptr [EBP + -0x48],EAX
world_004747fe:
    MOV dword ptr [EBP + -0x44],ESI
world_00474801:
    FXCH ST(2)
world_00474803:
    FMUL dword ptr [EBP - 0xb8]
world_00474809:
    FADD dword ptr [EBP - 0x94]
world_0047480f:
    FXCH ST(1)
world_00474811:
    FMUL dword ptr [EBP - 0xac]
world_00474817:
    FADDP ST(1), ST(0)
world_00474819:
    FXCH ST(1)
world_0047481b:
    FMUL dword ptr [EBP - 0xa0]
world_00474821:
    FADDP ST(1), ST(0)
world_00474823:
    FST dword ptr [EBP + -0x64]
world_00474826:
    FLD dword ptr [EBP - 0xb4]
world_0047482c:
    FMUL dword ptr [EBP + -0x4c]
world_0047482f:
    FADD dword ptr [EBP - 0x90]
world_00474835:
    FLD dword ptr [EBP - 0xa8]
world_0047483b:
    FMUL dword ptr [EBP + -0x48]
world_0047483e:
    FADDP ST(1), ST(0)
world_00474840:
    FLD dword ptr [EBP - 0x9c]
world_00474846:
    FMUL dword ptr [EBP + -0x44]
world_00474849:
    FADDP ST(1), ST(0)
world_0047484b:
    FSTP dword ptr [EBP + -0x60]
world_0047484e:
    FLD dword ptr [EBP - 0xb0]
world_00474854:
    FMUL dword ptr [EBP + -0x4c]
world_00474857:
    FADD dword ptr [EBP - 0x8c]
world_0047485d:
    FLD dword ptr [EBP - 0xa4]
world_00474863:
    FMUL dword ptr [EBP + -0x48]
world_00474866:
    FADDP ST(1), ST(0)
world_00474868:
    FLD dword ptr [EBP - 0x98]
world_0047486e:
    FMUL dword ptr [EBP + -0x44]
world_00474871:
    FADDP ST(1), ST(0)
world_00474873:
    FSTP dword ptr [EBP + -0x5c]
world_00474876:
    FLD dword ptr [EBP - 0x88]
world_0047487c:
    FCOM ST(1)
world_0047487e:
    FNSTSW AX
world_00474880:
    SAHF
world_00474881:
    JA world_00474885
world_00474883:
    FST ST(1)
world_00474885:
    FSTP ST(0)
world_00474887:
    FSTP dword ptr [EBP - 0x88]
world_0047488d:
    FLD dword ptr [EBP + -0x64]
world_00474890:
    FLD dword ptr [EBP + -0x7c]
world_00474893:
    FCOM ST(1)
world_00474895:
    FNSTSW AX
world_00474897:
    SAHF
world_00474898:
    JC world_0047489c
world_0047489a:
    FST ST(1)
world_0047489c:
    FSTP ST(0)
world_0047489e:
    FST dword ptr [EBP + -0x7c]
world_004748a1:
    FLD dword ptr [EBP + -0x60]
world_004748a4:
    FLD dword ptr [EBP - 0x84]
world_004748aa:
    FCOM ST(1)
world_004748ac:
    FNSTSW AX
world_004748ae:
    SAHF
world_004748af:
    JA world_004748b3
world_004748b1:
    FST ST(1)
world_004748b3:
    FSTP ST(0)
world_004748b5:
    FSTP dword ptr [EBP - 0x84]
world_004748bb:
    FLD dword ptr [EBP + -0x60]
world_004748be:
    FLD dword ptr [EBP + -0x78]
world_004748c1:
    FCOM ST(1)
world_004748c3:
    FNSTSW AX
world_004748c5:
    SAHF
world_004748c6:
    JC world_004748ca
world_004748c8:
    FST ST(1)
world_004748ca:
    FSTP ST(0)
world_004748cc:
    FST dword ptr [EBP + -0x78]
world_004748cf:
    FLD dword ptr [EBP + -0x5c]
world_004748d2:
    FLD dword ptr [EBP + -0x80]
world_004748d5:
    FCOM ST(1)
world_004748d7:
    FNSTSW AX
world_004748d9:
    SAHF
world_004748da:
    JA world_004748de
world_004748dc:
    FST ST(1)
world_004748de:
    FSTP ST(0)
world_004748e0:
    FSTP dword ptr [EBP + -0x80]
world_004748e3:
    FLD dword ptr [EBP + -0x5c]
world_004748e6:
    FLD dword ptr [EBP + -0x74]
world_004748e9:
    FCOM ST(1)
world_004748eb:
    FNSTSW AX
world_004748ed:
    SAHF
world_004748ee:
    MOV EAX,dword ptr [EBP + -0x38]
world_004748f1:
    JC world_004748f5
world_004748f3:
    FST ST(1)
world_004748f5:
    FSTP ST(0)
world_004748f7:
    LEA ESI,[EAX + EAX*0x1]
world_004748fa:
    ADD ESI,ESI
world_004748fc:
    FST dword ptr [EBP + -0x74]
world_004748ff:
    LEA EAX,[ESI + ESI*0x1]
world_00474902:
    ADD EAX,ESI
world_00474904:
    MOV ESI,dword ptr [EBP + -0x20]
world_00474907:
    MOV EDI,dword ptr [EAX + ESI*0x1 + 0xe8]
world_0047490e:
    MOV dword ptr [EBP + -0x18],EDI
world_00474911:
    FLD dword ptr [EAX + ESI*0x1 + 0xe8]
world_00474918:
    MOV EAX,dword ptr [EBP + -0x1c]
world_0047491b:
    LEA EAX,[EAX + EAX*0x1]
world_0047491e:
    ADD EAX,EAX
world_00474920:
    LEA EDI,[EAX + EAX*0x1]
world_00474923:
    ADD EDI,EAX
world_00474925:
    MOV EAX,dword ptr [EDI + ESI*0x1 + 0xec]
world_0047492c:
    FLD dword ptr [EDI + ESI*0x1 + 0xec]
world_00474933:
    MOV EDI,dword ptr [ECX + EDX*0x8 + 0xfc]
world_0047493a:
    FLD dword ptr [ECX + EDX*0x8 + 0xfc]
world_00474941:
    MOV EDX,dword ptr [EBP + -0x18]
world_00474944:
    MOV dword ptr [EBP + -0x58],EDX
world_00474947:
    MOV EDX,dword ptr [EBP + -0x1c]
world_0047494a:
    MOV dword ptr [EBP + -0x54],EAX
world_0047494d:
    MOV dword ptr [EBP + -0x50],EDI
world_00474950:
    FXCH ST(2)
world_00474952:
    FMUL dword ptr [EBP - 0xb8]
world_00474958:
    FADD dword ptr [EBP - 0x94]
world_0047495e:
    FXCH ST(1)
world_00474960:
    FMUL dword ptr [EBP - 0xac]
world_00474966:
    FADDP ST(1), ST(0)
world_00474968:
    FXCH ST(1)
world_0047496a:
    FMUL dword ptr [EBP - 0xa0]
world_00474970:
    FADDP ST(1), ST(0)
world_00474972:
    FST dword ptr [EBP + -0x70]
world_00474975:
    FLD dword ptr [EBP - 0xb4]
world_0047497b:
    FMUL dword ptr [EBP + -0x58]
world_0047497e:
    FADD dword ptr [EBP - 0x90]
world_00474984:
    FLD dword ptr [EBP - 0xa8]
world_0047498a:
    FMUL dword ptr [EBP + -0x54]
world_0047498d:
    FADDP ST(1), ST(0)
world_0047498f:
    FLD dword ptr [EBP - 0x9c]
world_00474995:
    FMUL dword ptr [EBP + -0x50]
world_00474998:
    FADDP ST(1), ST(0)
world_0047499a:
    FSTP dword ptr [EBP + -0x6c]
world_0047499d:
    FLD dword ptr [EBP - 0xb0]
world_004749a3:
    FMUL dword ptr [EBP + -0x58]
world_004749a6:
    FADD dword ptr [EBP - 0x8c]
world_004749ac:
    FLD dword ptr [EBP - 0xa4]
world_004749b2:
    FMUL dword ptr [EBP + -0x54]
world_004749b5:
    FADDP ST(1), ST(0)
world_004749b7:
    FLD dword ptr [EBP - 0x98]
world_004749bd:
    FMUL dword ptr [EBP + -0x50]
world_004749c0:
    FADDP ST(1), ST(0)
world_004749c2:
    FSTP dword ptr [EBP + -0x68]
world_004749c5:
    FLD dword ptr [EBP - 0x88]
world_004749cb:
    FCOM ST(1)
world_004749cd:
    FNSTSW AX
world_004749cf:
    SAHF
world_004749d0:
    JA world_004749d4
world_004749d2:
    FST ST(1)
world_004749d4:
    FSTP ST(0)
world_004749d6:
    INC EDX
world_004749d7:
    FSTP dword ptr [EBP - 0x88]
world_004749dd:
    FLD dword ptr [EBP + -0x70]
world_004749e0:
    FCOM ST(3)
world_004749e2:
    FNSTSW AX
world_004749e4:
    SAHF
world_004749e5:
    FXCH ST(3)
world_004749e7:
    JA world_004749eb
world_004749e9:
    FST ST(3)
world_004749eb:
    FSTP ST(0)
world_004749ed:
    FXCH ST(2)
world_004749ef:
    FSTP dword ptr [EBP + -0x7c]
world_004749f2:
    FLD dword ptr [EBP + -0x6c]
world_004749f5:
    FLD dword ptr [EBP - 0x84]
world_004749fb:
    FCOM ST(1)
world_004749fd:
    FNSTSW AX
world_004749ff:
    SAHF
world_00474a00:
    JA world_00474a04
world_00474a02:
    FST ST(1)
world_00474a04:
    FSTP ST(0)
world_00474a06:
    FSTP dword ptr [EBP - 0x84]
world_00474a0c:
    FLD dword ptr [EBP + -0x6c]
world_00474a0f:
    FCOM ST(1)
world_00474a11:
    FNSTSW AX
world_00474a13:
    SAHF
world_00474a14:
    FXCH ST(1)
world_00474a16:
    JA world_00474a1a
world_00474a18:
    FST ST(1)
world_00474a1a:
    FSTP ST(0)
world_00474a1c:
    FSTP dword ptr [EBP + -0x78]
world_00474a1f:
    FLD dword ptr [EBP + -0x68]
world_00474a22:
    FLD dword ptr [EBP + -0x80]
world_00474a25:
    FCOM ST(1)
world_00474a27:
    FNSTSW AX
world_00474a29:
    SAHF
world_00474a2a:
    JA world_00474a2e
world_00474a2c:
    FST ST(1)
world_00474a2e:
    FSTP ST(0)
world_00474a30:
    FSTP dword ptr [EBP + -0x80]
world_00474a33:
    FLD dword ptr [EBP + -0x68]
world_00474a36:
    FCOM ST(1)
world_00474a38:
    FNSTSW AX
world_00474a3a:
    SAHF
world_00474a3b:
    FXCH ST(1)
world_00474a3d:
    JA world_00474a41
world_00474a3f:
    FST ST(1)
world_00474a41:
    FSTP ST(0)
world_00474a43:
    CMP EDX,0x2
world_00474a46:
    FSTP dword ptr [EBP + -0x74]
world_00474a49:
    JL world_004747ab
world_00474a4f:
    MOV EAX,dword ptr [EBP + -0x38]
world_00474a52:
    INC EAX
world_00474a53:
    CMP EAX,0x2
world_00474a56:
    MOV dword ptr [EBP + -0x38],EAX
world_00474a59:
    JL world_004747a9
world_00474a5f:
    FLD dword ptr [EBP - 0x88]
world_00474a65:
    FCOMP dword ptr [EBP + -0x7c]
world_00474a68:
    FNSTSW AX
world_00474a6a:
    SAHF
world_00474a6b:
    JA world_00474a86
world_00474a6d:
    FLD dword ptr [EBP - 0x84]
world_00474a73:
    FCOMP dword ptr [EBP + -0x78]
world_00474a76:
    FNSTSW AX
world_00474a78:
    SAHF
world_00474a79:
    JA world_00474a86
world_00474a7b:
    FLD dword ptr [EBP + -0x80]
world_00474a7e:
    FCOMP dword ptr [EBP + -0x74]
world_00474a81:
    FNSTSW AX
world_00474a83:
    SAHF
world_00474a84:
    JBE world_00474a8d
world_00474a86:
    MOV EAX,0x1
world_00474a8b:
    JMP world_00474a8f
world_00474a8d:
    XOR EAX,EAX
world_00474a8f:
    TEST EAX,EAX
world_00474a91:
    JNZ world_00474b3c
world_00474a97:
    FLD dword ptr [EBP - 0x88]
world_00474a9d:
    MOV EDX,dword ptr [EBP + -0x24]
world_00474aa0:
    FLD dword ptr [EDX + 0x238]
world_00474aa6:
    FCOM ST(1)
world_00474aa8:
    FNSTSW AX
world_00474aaa:
    SAHF
world_00474aab:
    JA world_00474aaf
world_00474aad:
    FST ST(1)
world_00474aaf:
    FSTP ST(0)
world_00474ab1:
    FSTP dword ptr [EDX + 0x238]
world_00474ab7:
    FLD dword ptr [EBP + -0x7c]
world_00474aba:
    FLD dword ptr [EDX + 0x244]
world_00474ac0:
    FCOM ST(1)
world_00474ac2:
    FNSTSW AX
world_00474ac4:
    SAHF
world_00474ac5:
    JC world_00474ac9
world_00474ac7:
    FST ST(1)
world_00474ac9:
    FSTP ST(0)
world_00474acb:
    FSTP dword ptr [EDX + 0x244]
world_00474ad1:
    FLD dword ptr [EBP - 0x84]
world_00474ad7:
    FLD dword ptr [EDX + 0x23c]
world_00474add:
    FCOM ST(1)
world_00474adf:
    FNSTSW AX
world_00474ae1:
    SAHF
world_00474ae2:
    JA world_00474ae6
world_00474ae4:
    FST ST(1)
world_00474ae6:
    FSTP ST(0)
world_00474ae8:
    FSTP dword ptr [EDX + 0x23c]
world_00474aee:
    FLD dword ptr [EBP + -0x78]
world_00474af1:
    FLD dword ptr [EDX + 0x248]
world_00474af7:
    FCOM ST(1)
world_00474af9:
    FNSTSW AX
world_00474afb:
    SAHF
world_00474afc:
    JC world_00474b00
world_00474afe:
    FST ST(1)
world_00474b00:
    FSTP ST(0)
world_00474b02:
    FSTP dword ptr [EDX + 0x248]
world_00474b08:
    FLD dword ptr [EBP + -0x80]
world_00474b0b:
    FLD dword ptr [EDX + 0x240]
world_00474b11:
    FCOM ST(1)
world_00474b13:
    FNSTSW AX
world_00474b15:
    SAHF
world_00474b16:
    JA world_00474b1a
world_00474b18:
    FST ST(1)
world_00474b1a:
    FSTP ST(0)
world_00474b1c:
    FSTP dword ptr [EDX + 0x240]
world_00474b22:
    FLD dword ptr [EBP + -0x74]
world_00474b25:
    FLD dword ptr [EDX + 0x24c]
world_00474b2b:
    FCOM ST(1)
world_00474b2d:
    FNSTSW AX
world_00474b2f:
    SAHF
world_00474b30:
    JC world_00474b34
world_00474b32:
    FST ST(1)
world_00474b34:
    FSTP ST(0)
world_00474b36:
    FSTP dword ptr [EDX + 0x24c]
world_00474b3c:
    MOV EAX,dword ptr [EBP + -0x28]
world_00474b3f:
    INC EAX
world_00474b40:
    MOV EDX,dword ptr [EBP + -0x24]
world_00474b43:
    MOV dword ptr [EBP + -0x28],EAX
world_00474b46:
    CMP EAX,dword ptr [EDX + 0x1f0]
world_00474b4c:
    JL world_004746cd
world_00474b52:
    MOV EAX,dword ptr [EBP + -0x2c]
world_00474b55:
    INC EAX
world_00474b56:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931310]
    CMP EAX,dword ptr [EDX]
    POP EDX
world_00474b5c:
    MOV dword ptr [EBP + -0x2c],EAX
world_00474b5f:
    JL world_004745ac
world_00474b65:
    XOR EDI,EDI
world_00474b67:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931254]
    CMP dword ptr [EDX],0x0
    POP EDX
world_00474b6e:
    JLE world_00474c7a
world_00474b74:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV EAX,[EDX]
    POP EDX
world_00474b79:
    MOV ESI,dword ptr [EAX + EDI*0x4]
world_00474b7c:
    TEST ESI,ESI
world_00474b7e:
    JZ world_00474c6d
world_00474b84:
    MOV EAX,dword ptr [ESI]
world_00474b86:
    MOV ECX,ESI
world_00474b88:
    PUSH 0x10000001
world_00474b8d:
    CALL dword ptr [EAX + 0x78]
world_00474b90:
    MOVZX EAX,AL
world_00474b93:
    TEST EAX,EAX
world_00474b95:
    JNZ world_00474c6d
world_00474b9b:
    TEST dword ptr [ESI + 0x250],0x800
world_00474ba5:
    JNZ world_00474c6d
world_00474bab:
    CALL worldPlaybackEnabled
world_00474bb0:
    MOVZX EAX,AL
world_00474bb3:
    TEST EAX,EAX
world_00474bb5:
    JZ world_00474bcc
world_00474bb7:
    PUSH dword ptr [ESI + 0x22c]
world_00474bbd:
    LEA ECX,[EBP - 0x144]
world_00474bc3:
    MOV EDX,ESI
world_00474bc5:
    CALL ReplayVehicleRoadPosition
world_00474bca:
    JMP world_00474bf0
world_00474bcc:
    MOV EAX,dword ptr [ESI + 0x180]
world_00474bd2:
    MOV dword ptr [EBP - 0x144],EAX
world_00474bd8:
    MOV EAX,dword ptr [ESI + 0x184]
world_00474bde:
    MOV dword ptr [EBP - 0x140],EAX
world_00474be4:
    MOV EAX,dword ptr [ESI + 0x188]
world_00474bea:
    MOV dword ptr [EBP - 0x13c],EAX
world_00474bf0:
    FLD dword ptr [EBP - 0x140]
world_00474bf6:
    FCOMP dword ptr [worldConstant008faa54]
world_00474bfc:
    FNSTSW AX
world_00474bfe:
    SAHF
world_00474bff:
    JNC world_00474c6d
world_00474c01:
    CALL worldPlaybackEnabled
world_00474c06:
    MOVZX EAX,AL
world_00474c09:
    TEST EAX,EAX
world_00474c0b:
    JZ world_00474c22
world_00474c0d:
    PUSH dword ptr [ESI + 0x22c]
world_00474c13:
    LEA ECX,[EBP - 0x150]
world_00474c19:
    MOV EDX,ESI
world_00474c1b:
    CALL ReplayVehicleRoadPosition
world_00474c20:
    JMP world_00474c46
world_00474c22:
    MOV EAX,dword ptr [ESI + 0x180]
world_00474c28:
    MOV dword ptr [EBP - 0x150],EAX
world_00474c2e:
    MOV EAX,dword ptr [ESI + 0x184]
world_00474c34:
    MOV dword ptr [EBP - 0x14c],EAX
world_00474c3a:
    MOV EAX,dword ptr [ESI + 0x188]
world_00474c40:
    MOV dword ptr [EBP - 0x148],EAX
world_00474c46:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931264]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_00474c4c:
    DEC ECX
world_00474c4d:
    TEST ECX,ECX
world_00474c4f:
    JL world_00474d60
world_00474c55:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931268]
    MOV EAX,[EDX]
    POP EDX
world_00474c5a:
    CMP ESI,dword ptr [EAX + ECX*0x4]
world_00474c5d:
    JZ world_00474d0f
world_00474c63:
    DEC ECX
world_00474c64:
    TEST ECX,ECX
world_00474c66:
    JGE world_00474c55
world_00474c68:
    JMP world_00474d60
world_00474c6d:
    INC EDI
world_00474c6e:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931254]
    CMP EDI,dword ptr [EDX]
    POP EDX
world_00474c74:
    JL world_00474b74
world_00474c7a:
    CALL worldFpStatus
world_00474c7f:
    MOV EAX,dword ptr [EBP - 0x120]
world_00474c85:
    AND EAX,0x8001f
world_00474c8a:
    PUSH 0x8001f
world_00474c8f:
    PUSH EAX
world_00474c90:
    CALL worldControlFp
world_00474c95:
    ADD ESP,0x8
world_00474c98:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312a4]
    CMP dword ptr [EDX],0x0
    POP EDX
world_00474c9f:
    JZ world_0047449e
world_00474ca5:
    XOR ESI,ESI
world_00474ca7:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312a4]
    CMP dword ptr [EDX],0x0
    POP EDX
world_00474cae:
    JLE world_00474d00
world_00474cb0:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312a8]
    MOV EAX,[EDX]
    POP EDX
world_00474cb5:
    CMP dword ptr [EAX + ESI*0x4],0x0
world_00474cb9:
    JZ world_00474cf7
world_00474cbb:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312a8]
    MOV EDI,dword ptr [EDX]
    POP EDX
world_00474cc1:
    MOV EAX,0x447a0000
world_00474cc6:
    LEA EDX,[EBP - 0x11c]
world_00474ccc:
    MOV dword ptr [EBP - 0x11c],EAX
world_00474cd2:
    MOV dword ptr [EBP - 0x118],0x47c35000
world_00474cdc:
    MOV dword ptr [EBP - 0x114],EAX
world_00474ce2:
    MOV ECX,dword ptr [EDI + ESI*0x4]
world_00474ce5:
    PUSH EDX
world_00474ce6:
    CALL worldPlaceVehicle
world_00474ceb:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312a8]
    MOV EAX,[EDX]
    POP EDX
world_00474cf0:
    MOV dword ptr [EAX + ESI*0x4],0x0
world_00474cf7:
    INC ESI
world_00474cf8:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312a4]
    CMP ESI,dword ptr [EDX]
    POP EDX
world_00474cfe:
    JL world_00474cb0
world_00474d00:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312a4]
    MOV dword ptr [EDX],0x0
    POP EDX
world_00474d0a:
    JMP world_0047449e
world_00474d0f:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931264]
    MOV EAX,[EDX]
    POP EDX
world_00474d14:
    SUB EAX,ECX
world_00474d16:
    DEC EAX
world_00474d17:
    TEST EAX,EAX
world_00474d19:
    JLE world_00474d5a
world_00474d1b:
    MOV dword ptr [EBP + -0x18],ESI
world_00474d1e:
    LEA EDX,[ECX + ECX*0x1]
world_00474d21:
    ADD EDX,EDX
world_00474d23:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931268]
    ADD EDX,dword ptr [ECX]
    POP ECX
world_00474d29:
    LEA EAX,[ECX + ECX*0x1]
world_00474d2c:
    ADD EAX,EAX
world_00474d2e:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931268]
    MOV ESI,dword ptr [EDX]
    POP EDX
world_00474d34:
    LEA EAX,[ESI + EAX*0x1 + 0x4]
world_00474d38:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931264]
    MOV ESI,dword ptr [EDX]
    POP EDX
world_00474d3e:
    LEA ESI,[ESI + ESI*0x1 + -0x2]
world_00474d42:
    ADD ESI,ESI
world_00474d44:
    NEG ECX
world_00474d46:
    ADD ECX,ECX
world_00474d48:
    ADD ECX,ECX
world_00474d4a:
    ADD ESI,ECX
world_00474d4c:
    PUSH ESI
world_00474d4d:
    MOV ESI,dword ptr [EBP + -0x18]
world_00474d50:
    PUSH EAX
world_00474d51:
    PUSH EDX
world_00474d52:
    CALL worldCopyBytes
world_00474d57:
    ADD ESP,0xc
world_00474d5a:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931264]
    DEC dword ptr [EDX]
    POP EDX
world_00474d60:
    MOV EAX,dword ptr [ESI]
world_00474d62:
    MOV ECX,ESI
world_00474d64:
    PUSH 0x10000001
world_00474d69:
    CALL dword ptr [EAX + 0x78]
world_00474d6c:
    MOVZX EAX,AL
world_00474d6f:
    TEST EAX,EAX
world_00474d71:
    JZ world_00474db9
world_00474d73:
    MOV dword ptr [EBP + -0x1c],EDI
world_00474d76:
    MOV EDI,dword ptr [ESI + 0x790]
world_00474d7c:
    MOVZX EAX,byte ptr [EDI + 0x8]
world_00474d80:
    MOV dword ptr [EBP + -0x20],EAX
world_00474d83:
    MOV EAX,dword ptr [ESI + 0x790]
world_00474d89:
    MOVZX EAX,byte ptr [EAX + 0x9]
world_00474d8d:
    MOV EDI,dword ptr [ESI + 0x790]
world_00474d93:
    XOR EDX,EDX
world_00474d95:
    MOV byte ptr [EDI + 0x8],DL
world_00474d98:
    MOV EDI,dword ptr [ESI + 0x790]
world_00474d9e:
    MOV byte ptr [EDI + 0x9],DL
world_00474da1:
    MOV EDI,dword ptr [ESI + 0x790]
world_00474da7:
    MOV EDX,dword ptr [EBP + -0x20]
world_00474daa:
    MOV byte ptr [EDI + 0x8],DL
world_00474dad:
    MOV EDI,dword ptr [ESI + 0x790]
world_00474db3:
    MOV byte ptr [EDI + 0x9],AL
world_00474db6:
    MOV EDI,dword ptr [EBP + -0x1c]
world_00474db9:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931244]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_00474dbf:
    DEC ECX
world_00474dc0:
    TEST ECX,ECX
world_00474dc2:
    JL world_00474dd7
world_00474dc4:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931248]
    MOV EAX,[EDX]
    POP EDX
world_00474dc9:
    CMP ESI,dword ptr [EAX + ECX*0x4]
world_00474dcc:
    JZ world_00474ebc
world_00474dd2:
    DEC ECX
world_00474dd3:
    TEST ECX,ECX
world_00474dd5:
    JGE world_00474dc4
world_00474dd7:
    XOR EAX,EAX
world_00474dd9:
    TEST EAX,EAX
world_00474ddb:
    JNZ world_00474de4
world_00474ddd:
    MOV ECX,ESI
world_00474ddf:
    CALL RemovePhysicalVehicleFromSpatialTree
world_00474de4:
    XOR ECX,ECX
world_00474de6:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931310]
    CMP dword ptr [EDX],0x0
    POP EDX
world_00474ded:
    JLE world_00474e02
world_00474def:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931314]
    MOV EAX,[EDX]
    POP EDX
world_00474df4:
    CMP ESI,dword ptr [EAX + ECX*0x4]
world_00474df7:
    JZ world_00474e66
world_00474df9:
    INC ECX
world_00474dfa:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931310]
    CMP ECX,dword ptr [EDX]
    POP EDX
world_00474e00:
    JL world_00474def
world_00474e02:
    XOR EDX,EDX
world_00474e04:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931254]
    CMP dword ptr [EDX],0x0
    POP EDX
world_00474e0b:
    JLE world_00474e20
world_00474e0d:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV EAX,[EDX]
    POP EDX
world_00474e12:
    CMP ESI,dword ptr [EAX + EDX*0x4]
world_00474e15:
    JZ world_00474e58
world_00474e17:
    INC EDX
world_00474e18:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931254]
    CMP EDX,dword ptr [ECX]
    POP ECX
world_00474e1e:
    JL world_00474e0d
world_00474e20:
    XOR EDX,EDX
world_00474e22:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931294]
    CMP dword ptr [EDX],0x0
    POP EDX
world_00474e29:
    JLE world_00474c6d
world_00474e2f:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931298]
    MOV EAX,[EDX]
    POP EDX
world_00474e34:
    CMP ESI,dword ptr [EAX + EDX*0x8]
world_00474e37:
    JZ world_00474e47
world_00474e39:
    INC EDX
world_00474e3a:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931294]
    CMP EDX,dword ptr [ECX]
    POP ECX
world_00474e40:
    JL world_00474e2f
world_00474e42:
    JMP world_00474c6d
world_00474e47:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931298]
    MOV EAX,[EDX]
    POP EDX
world_00474e4c:
    MOV dword ptr [EAX + EDX*0x8],0x0
world_00474e53:
    JMP world_00474c6d
world_00474e58:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV EAX,[EDX]
    POP EDX
world_00474e5d:
    MOV dword ptr [EAX + EDX*0x4],0x0
world_00474e64:
    JMP world_00474e20
world_00474e66:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931310]
    MOV EAX,[EDX]
    POP EDX
world_00474e6b:
    SUB EAX,ECX
world_00474e6d:
    DEC EAX
world_00474e6e:
    TEST EAX,EAX
world_00474e70:
    JLE world_00474eb1
world_00474e72:
    MOV dword ptr [EBP + -0x18],ESI
world_00474e75:
    LEA EDX,[ECX + ECX*0x1]
world_00474e78:
    ADD EDX,EDX
world_00474e7a:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931314]
    ADD EDX,dword ptr [ECX]
    POP ECX
world_00474e80:
    LEA EAX,[ECX + ECX*0x1]
world_00474e83:
    ADD EAX,EAX
world_00474e85:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931314]
    MOV ESI,dword ptr [EDX]
    POP EDX
world_00474e8b:
    LEA EAX,[ESI + EAX*0x1 + 0x4]
world_00474e8f:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931310]
    MOV ESI,dword ptr [EDX]
    POP EDX
world_00474e95:
    LEA ESI,[ESI + ESI*0x1 + -0x2]
world_00474e99:
    ADD ESI,ESI
world_00474e9b:
    NEG ECX
world_00474e9d:
    ADD ECX,ECX
world_00474e9f:
    ADD ECX,ECX
world_00474ea1:
    ADD ESI,ECX
world_00474ea3:
    PUSH ESI
world_00474ea4:
    MOV ESI,dword ptr [EBP + -0x18]
world_00474ea7:
    PUSH EAX
world_00474ea8:
    PUSH EDX
world_00474ea9:
    CALL worldCopyBytes
world_00474eae:
    ADD ESP,0xc
world_00474eb1:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931310]
    DEC dword ptr [EDX]
    POP EDX
world_00474eb7:
    JMP world_00474e02
world_00474ebc:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931244]
    MOV EAX,[EDX]
    POP EDX
world_00474ec1:
    SUB EAX,ECX
world_00474ec3:
    DEC EAX
world_00474ec4:
    TEST EAX,EAX
world_00474ec6:
    JLE world_00474f07
world_00474ec8:
    MOV dword ptr [EBP + -0x18],ESI
world_00474ecb:
    LEA EDX,[ECX + ECX*0x1]
world_00474ece:
    ADD EDX,EDX
world_00474ed0:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931248]
    ADD EDX,dword ptr [ECX]
    POP ECX
world_00474ed6:
    LEA EAX,[ECX + ECX*0x1]
world_00474ed9:
    ADD EAX,EAX
world_00474edb:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931248]
    MOV ESI,dword ptr [EDX]
    POP EDX
world_00474ee1:
    LEA EAX,[ESI + EAX*0x1 + 0x4]
world_00474ee5:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931244]
    MOV ESI,dword ptr [EDX]
    POP EDX
world_00474eeb:
    LEA ESI,[ESI + ESI*0x1 + -0x2]
world_00474eef:
    ADD ESI,ESI
world_00474ef1:
    NEG ECX
world_00474ef3:
    ADD ECX,ECX
world_00474ef5:
    ADD ECX,ECX
world_00474ef7:
    ADD ESI,ECX
world_00474ef9:
    PUSH ESI
world_00474efa:
    MOV ESI,dword ptr [EBP + -0x18]
world_00474efd:
    PUSH EAX
world_00474efe:
    PUSH EDX
world_00474eff:
    CALL worldCopyBytes
world_00474f04:
    ADD ESP,0xc
world_00474f07:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931244]
    DEC dword ptr [EDX]
    POP EDX
world_00474f0d:
    MOV EAX,0x1
world_00474f12:
    JMP world_00474dd9
world_00474f17:
    INC EAX
world_00474f18:
    MOV EDX,dword ptr [EBP + -0x2c]
world_00474f1b:
    CMP EAX,EDX
world_00474f1d:
    JL world_0047451d
world_00474f23:
    FSTP ST(0)
world_00474f25:
    MOV EAX,dword ptr [EBX + 0x8]
world_00474f28:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0092a750]
    MOV [EDX],EAX
    POP EDX
world_00474f2d:
    XOR EDI,EDI
world_00474f2f:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931310]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_00474f35:
    TEST EDX,EDX
world_00474f37:
    JLE world_00474f5c
world_00474f39:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931314]
    MOV ESI,dword ptr [EDX]
    POP EDX
world_00474f3f:
    MOV ECX,dword ptr [ESI + EDI*0x4]
world_00474f42:
    TEST ECX,ECX
world_00474f44:
    JZ world_00474f57
world_00474f46:
    MOV EAX,dword ptr [ECX + 0x250]
world_00474f4c:
    AND EAX,0xfdffffff
world_00474f51:
    MOV dword ptr [ECX + 0x250],EAX
world_00474f57:
    INC EDI
world_00474f58:
    CMP EDI,EDX
world_00474f5a:
    JL world_00474f3f
world_00474f5c:
    XOR EAX,EAX
world_00474f5e:
    TEST EDX,EDX
world_00474f60:
    MOV dword ptr [EBP + -0x2c],EAX
world_00474f63:
    JLE world_00474fce
world_00474f65:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931314]
    MOV EAX,[EDX]
    POP EDX
world_00474f6a:
    MOV EDI,dword ptr [EBP + -0x2c]
world_00474f6d:
    MOV EDI,dword ptr [EAX + EDI*0x4]
world_00474f70:
    MOV ESI,dword ptr [EDI + 0x250]
world_00474f76:
    AND ESI,0x10000001
world_00474f7c:
    CMP ESI,0x10000001
world_00474f82:
    JNZ world_00474fc3
world_00474f84:
    XOR ESI,ESI
world_00474f86:
    TEST EDX,EDX
world_00474f88:
    JLE world_00474fc3
world_00474f8a:
    MOV EAX,dword ptr [EAX + ESI*0x4]
world_00474f8d:
    CMP EAX,EDI
world_00474f8f:
    JZ world_00474fb7
world_00474f91:
    TEST dword ptr [EAX + 0x250],0x800
world_00474f9b:
    JZ world_00474fb7
world_00474f9d:
    MOV ECX,EDI
world_00474f9f:
    MOV EDX,EAX
world_00474fa1:
    CALL worldOverlap
world_00474fa6:
    MOVZX EAX,AL
world_00474fa9:
    TEST EAX,EAX
world_00474fab:
    JNZ world_00475820
world_00474fb1:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931310]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_00474fb7:
    INC ESI
world_00474fb8:
    CMP ESI,EDX
world_00474fba:
    JGE world_00474fc3
world_00474fbc:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931314]
    MOV EAX,[EDX]
    POP EDX
world_00474fc1:
    JMP world_00474f8a
world_00474fc3:
    MOV EAX,dword ptr [EBP + -0x2c]
world_00474fc6:
    INC EAX
world_00474fc7:
    CMP EAX,EDX
world_00474fc9:
    MOV dword ptr [EBP + -0x2c],EAX
world_00474fcc:
    JL world_00474f65
world_00474fce:
    MOV dword ptr [EBP + -0x4],0x0
world_00474fd5:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931220]
    MOV dword ptr [EDX],0x0
    POP EDX
world_00474fdf:
    PUSH ECX
    MOV ECX,dword ptr [worldReference0092a76c]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_00474fe5:
    MOV dword ptr [EBP + -0x38],EDX
world_00474fe8:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0092a76c]
    FILD dword ptr [EDX]
    POP EDX
world_00474fee:
    FDIVR dword ptr [EBX + 0x8]
world_00474ff1:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0092a764]
    FST float ptr [EDX]
    POP EDX
world_00474ff7:
    FMUL st(0), ST(0)
world_00474ff9:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931300]
    FSTP float ptr [EDX]
    POP EDX
world_00474fff:
    XOR EAX,EAX
world_00475001:
    MOV dword ptr [EBP + -0x34],EAX
world_00475004:
    TEST EDX,EDX
world_00475006:
    JLE world_004755ed
world_0047500c:
    XOR EDI,EDI
world_0047500e:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931254]
    MOV dword ptr [EDX],0x0
    POP EDX
world_00475018:
    XOR ESI,ESI
world_0047501a:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931244]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_00475020:
    TEST EDX,EDX
world_00475022:
    JLE world_004752fa
world_00475028:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931248]
    MOV EAX,[EDX]
    POP EDX
world_0047502d:
    MOV EDI,dword ptr [EAX + ESI*0x4]
world_00475030:
    TEST EDI,EDI
world_00475032:
    JZ world_004752e9
world_00475038:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312b0]
    MOV dword ptr [EDX],EDI
    POP EDX
world_0047503e:
    MOV EAX,dword ptr [EDI + 0x250]
world_00475044:
    TEST AH,0x8
world_00475047:
    JNZ world_00475212
world_0047504d:
    MOV EDX,dword ptr [EDI]
world_0047504f:
    LEA EAX,[EBP - 0x110]
world_00475055:
    PUSH EAX
world_00475056:
    MOV ECX,EDI
world_00475058:
    CALL dword ptr [EDX]
world_0047505a:
    FLD dword ptr [EBP - 0xec]
world_00475060:
    FLD dword ptr [EBP - 0xe8]
world_00475066:
    FLD dword ptr [EBP - 0xe4]
world_0047506c:
    FXCH ST(2)
world_0047506e:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009799c0]
    FSUB float ptr [EDX]
    POP EDX
world_00475074:
    FXCH ST(1)
world_00475076:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009799c4]
    FSUB float ptr [EDX]
    POP EDX
world_0047507c:
    FXCH ST(2)
world_0047507e:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009799c8]
    FSUB float ptr [EDX]
    POP EDX
world_00475084:
    FXCH ST(1)
world_00475086:
    FMUL st(0), ST(0)
world_00475088:
    FXCH ST(2)
world_0047508a:
    FMUL st(0), ST(0)
world_0047508c:
    FADDP ST(2), ST(0)
world_0047508e:
    FMUL st(0), ST(0)
world_00475090:
    FADDP ST(1), ST(0)
world_00475092:
    FCOM dword ptr [EDI + 0x12c]
world_00475098:
    FNSTSW AX
world_0047509a:
    SAHF
world_0047509b:
    JBE world_004750bb
world_0047509d:
    FSTP ST(0)
world_0047509f:
    MOV EAX,dword ptr [EDI + 0x250]
world_004750a5:
    OR EAX,0x4000000
world_004750aa:
    MOV dword ptr [EDI + 0x250],EAX
world_004750b0:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931244]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004750b6:
    JMP world_004752e9
world_004750bb:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312fc]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
world_004750c2:
    TEST EAX,EAX
world_004750c4:
    JZ world_004750dd
world_004750c6:
    FSTP ST(0)
world_004750c8:
    TEST byte ptr [EDI + 0x10c],0x2
world_004750cf:
    JZ world_00475122
world_004750d1:
    MOV dword ptr [EDI + 0x108],0x2
world_004750db:
    JMP world_00475122
world_004750dd:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0092a75c]
    FLD float ptr [EDX]
    POP EDX
world_004750e3:
    FLD ST(0)
world_004750e5:
    FMUL st(0), ST(0)
world_004750e7:
    FCOMP ST(2)
world_004750e9:
    FNSTSW AX
world_004750eb:
    SAHF
world_004750ec:
    JBE world_004750fe
world_004750ee:
    FSTP ST(0)
world_004750f0:
    FSTP ST(0)
world_004750f2:
    MOV dword ptr [EDI + 0x108],0x1
world_004750fc:
    JMP world_00475122
world_004750fe:
    FLD dword ptr [worldConstant008faa48]
world_00475104:
    FADDP ST(1), ST(0)
world_00475106:
    FMUL st(0), ST(0)
world_00475108:
    FCOMPP
world_0047510a:
    FNSTSW AX
world_0047510c:
    SAHF
world_0047510d:
    JNC world_00475122
world_0047510f:
    TEST byte ptr [EDI + 0x10c],0x2
world_00475116:
    JZ world_00475122
world_00475118:
    MOV dword ptr [EDI + 0x108],0x2
world_00475122:
    MOV EAX,dword ptr [worldReference00931250]
world_00475127:
    MOV dword ptr [EBP - 0xe0],EAX
world_0047512d:
    MOV dword ptr [EBP - 0xdc],EDI
world_00475133:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931254]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_00475139:
    LEA EDX,[ECX + 0x1]
world_0047513c:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931250]
    MOV EAX,[EDX]
    POP EDX
world_00475141:
    CMP EDX,EAX
world_00475143:
    JG world_00475169
world_00475145:
    ADD ECX,ECX
world_00475147:
    ADD ECX,ECX
world_00475149:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    ADD ECX,dword ptr [EDX]
    POP EDX
world_0047514f:
    MOV EAX,dword ptr [EBP - 0xdc]
world_00475155:
    MOV dword ptr [ECX],EAX
world_00475157:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931254]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_0047515d:
    INC EDX
world_0047515e:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931254]
    MOV dword ptr [ECX],EDX
    POP ECX
world_00475164:
    JMP world_004751ea
world_00475169:
    JLE world_00475185
world_0047516b:
    ADD ECX,0x8
world_0047516e:
    MOV EAX,0x80000001
world_00475173:
    IMUL ECX
world_00475175:
    ADD EDX,ECX
world_00475177:
    SAR EDX,0x2
world_0047517a:
    SAR ECX,0x1f
world_0047517d:
    SUB EDX,ECX
world_0047517f:
    ADD EDX,EDX
world_00475181:
    ADD EDX,EDX
world_00475183:
    ADD EDX,EDX
world_00475185:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093125c]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_0047518b:
    ADD EDX,EDX
world_0047518d:
    ADD EDX,EDX
world_0047518f:
    MOV dword ptr [EBP + -0x2c],ECX
world_00475192:
    MOV EAX,dword ptr [ECX]
world_00475194:
    PUSH EDX
world_00475195:
    PUSH EAX
    MOV EAX,dword ptr [worldReference00931258]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
world_0047519b:
    CALL dword ptr [EAX + 0x20]
world_0047519e:
    MOV dword ptr [EBP + -0x28],EAX
world_004751a1:
    MOV ECX,dword ptr [EBP + -0x2c]
world_004751a4:
    MOV EAX,dword ptr [ECX]
world_004751a6:
    MOV EDX,dword ptr [EBP + -0x28]
world_004751a9:
    PUSH EDX
world_004751aa:
    CALL dword ptr [EAX + 0x8]
world_004751ad:
    MOV EDX,dword ptr [EBP + -0x28]
world_004751b0:
    TEST EDX,EDX
world_004751b2:
    JZ world_004757b6
world_004751b8:
    SHR EAX,0x2
world_004751bb:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931254]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004751c1:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931250]
    MOV [EDX],EAX
    POP EDX
world_004751c6:
    MOV EAX,dword ptr [EBP + -0x28]
world_004751c9:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV [EDX],EAX
    POP EDX
world_004751ce:
    ADD EDX,EDX
world_004751d0:
    ADD EDX,EDX
world_004751d2:
    MOV EAX,dword ptr [EBP - 0xdc]
world_004751d8:
    ADD EDX,dword ptr [EBP + -0x28]
world_004751db:
    MOV dword ptr [EDX],EAX
world_004751dd:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931254]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004751e3:
    INC EDX
world_004751e4:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931254]
    MOV dword ptr [ECX],EDX
    POP ECX
world_004751ea:
    MOV EAX,dword ptr [EDI + 0x250]
world_004751f0:
    AND EAX,0xfbffffff
world_004751f5:
    OR EAX,0x2000000
world_004751fa:
    MOV dword ptr [EDI + 0x250],EAX
world_00475200:
    MOV EDX,dword ptr [EDI]
world_00475202:
    MOV ECX,EDI
world_00475204:
    CALL dword ptr [EDX + 0x18]
world_00475207:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931244]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_0047520d:
    JMP world_004752e9
world_00475212:
    OR EAX,0x2000000
world_00475217:
    AND EAX,0xfbffffff
world_0047521c:
    MOV dword ptr [EDI + 0x250],EAX
world_00475222:
    MOV EAX,dword ptr [worldReference00931250]
world_00475227:
    MOV dword ptr [EBP - 0xd8],EAX
world_0047522d:
    MOV dword ptr [EBP - 0xd4],EDI
world_00475233:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931254]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_00475239:
    LEA EDX,[ECX + 0x1]
world_0047523c:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931250]
    MOV EAX,[EDX]
    POP EDX
world_00475241:
    CMP EDX,EAX
world_00475243:
    JG world_0047526c
world_00475245:
    ADD ECX,ECX
world_00475247:
    ADD ECX,ECX
world_00475249:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    ADD ECX,dword ptr [EDX]
    POP EDX
world_0047524f:
    MOV EAX,dword ptr [EBP - 0xd4]
world_00475255:
    MOV dword ptr [ECX],EAX
world_00475257:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931254]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_0047525d:
    INC EDX
world_0047525e:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931254]
    MOV dword ptr [ECX],EDX
    POP ECX
world_00475264:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931244]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_0047526a:
    JMP world_004752e9
world_0047526c:
    JLE world_00475288
world_0047526e:
    ADD ECX,0x8
world_00475271:
    MOV EAX,0x80000001
world_00475276:
    IMUL ECX
world_00475278:
    ADD EDX,ECX
world_0047527a:
    SAR EDX,0x2
world_0047527d:
    SAR ECX,0x1f
world_00475280:
    SUB EDX,ECX
world_00475282:
    ADD EDX,EDX
world_00475284:
    ADD EDX,EDX
world_00475286:
    ADD EDX,EDX
world_00475288:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093125c]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_0047528e:
    ADD EDX,EDX
world_00475290:
    ADD EDX,EDX
world_00475292:
    MOV dword ptr [EBP + -0x28],ECX
world_00475295:
    MOV EAX,dword ptr [ECX]
world_00475297:
    PUSH EDX
world_00475298:
    PUSH EAX
    MOV EAX,dword ptr [worldReference00931258]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
world_0047529e:
    CALL dword ptr [EAX + 0x20]
world_004752a1:
    MOV EDI,EAX
world_004752a3:
    MOV ECX,dword ptr [EBP + -0x28]
world_004752a6:
    MOV EDX,dword ptr [ECX]
world_004752a8:
    PUSH EDI
world_004752a9:
    CALL dword ptr [EDX + 0x8]
world_004752ac:
    TEST EDI,EDI
world_004752ae:
    JZ world_004757e8
world_004752b4:
    SHR EAX,0x2
world_004752b7:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931254]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004752bd:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931250]
    MOV [EDX],EAX
    POP EDX
world_004752c2:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV dword ptr [EDX],EDI
    POP EDX
world_004752c8:
    ADD EDX,EDX
world_004752ca:
    ADD EDX,EDX
world_004752cc:
    ADD EDX,EDI
world_004752ce:
    MOV EAX,dword ptr [EBP - 0xd4]
world_004752d4:
    MOV dword ptr [EDX],EAX
world_004752d6:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931254]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004752dc:
    INC EDX
world_004752dd:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931254]
    MOV dword ptr [ECX],EDX
    POP ECX
world_004752e3:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931244]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004752e9:
    ADD ESI,0x1
world_004752ec:
    CMP ESI,EDX
world_004752ee:
    JL world_00475028
world_004752f4:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931254]
    MOV EDI,dword ptr [EDX]
    POP EDX
world_004752fa:
    XOR EAX,EAX
world_004752fc:
    MOV dword ptr [EBP + -0x2c],EAX
world_004752ff:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0092a768]
    CMP dword ptr [EDX],0x0
    POP EDX
world_00475306:
    JLE world_0047540c
world_0047530c:
    XOR ESI,ESI
world_0047530e:
    TEST EDI,EDI
world_00475310:
    JLE world_0047535c
world_00475312:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV EAX,[EDX]
    POP EDX
world_00475317:
    LEA EDX,[ESI + ESI*0x1]
world_0047531a:
    MOV dword ptr [EBP + -0x24],EDX
world_0047531d:
    MOV ECX,dword ptr [EAX + ESI*0x4]
world_00475320:
    TEST ECX,ECX
world_00475322:
    JZ world_00475355
world_00475324:
    TEST dword ptr [ECX + 0x250],0x800
world_0047532e:
    JNZ world_00475355
world_00475330:
    MOV EAX,dword ptr [ECX]
world_00475332:
    CALL dword ptr [EAX + 0x24]
world_00475335:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV EAX,[EDX]
    POP EDX
world_0047533a:
    MOV EDX,dword ptr [EBP + -0x24]
world_0047533d:
    MOV EDI,dword ptr [EAX + EDX*0x2]
world_00475340:
    MOV ECX,dword ptr [EDI + 0x250]
world_00475346:
    OR ECX,0x2
world_00475349:
    MOV dword ptr [EDI + 0x250],ECX
world_0047534f:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931254]
    MOV EDI,dword ptr [EDX]
    POP EDX
world_00475355:
    ADD ESI,0x1
world_00475358:
    CMP ESI,EDI
world_0047535a:
    JL world_00475317
world_0047535c:
    MOV EAX,0x1
world_00475361:
    MOV dword ptr [EBP + -0x24],EAX
world_00475364:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312b4]
    ADD dword ptr [EDX],0x1
    POP EDX
world_0047536b:
    XOR ESI,ESI
world_0047536d:
    TEST EDI,EDI
world_0047536f:
    JLE world_0047539c
world_00475371:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV EAX,[EDX]
    POP EDX
world_00475376:
    MOV ECX,dword ptr [EAX + ESI*0x4]
world_00475379:
    TEST ECX,ECX
world_0047537b:
    JZ world_00475395
world_0047537d:
    MOV EAX,dword ptr [ECX]
world_0047537f:
    PUSH ESI
world_00475380:
    CALL dword ptr [EAX + 0x28]
world_00475383:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931254]
    MOV EDI,dword ptr [EDX]
    POP EDX
world_00475389:
    MOVZX EAX,AL
world_0047538c:
    TEST EAX,EAX
world_0047538e:
    JNZ world_00475395
world_00475390:
    XOR EAX,EAX
world_00475392:
    MOV dword ptr [EBP + -0x24],EAX
world_00475395:
    ADD ESI,0x1
world_00475398:
    CMP ESI,EDI
world_0047539a:
    JL world_00475371
world_0047539c:
    XOR ESI,ESI
world_0047539e:
    TEST EDI,EDI
world_004753a0:
    JLE world_004753ec
world_004753a2:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV EAX,[EDX]
    POP EDX
world_004753a7:
    LEA EDX,[ESI + ESI*0x1]
world_004753aa:
    MOV dword ptr [EBP + -0x28],EDX
world_004753ad:
    MOV ECX,dword ptr [EAX + ESI*0x4]
world_004753b0:
    TEST ECX,ECX
world_004753b2:
    JZ world_004753e5
world_004753b4:
    TEST dword ptr [ECX + 0x250],0x800
world_004753be:
    JNZ world_004753e5
world_004753c0:
    MOV EAX,dword ptr [ECX]
world_004753c2:
    CALL dword ptr [EAX + 0x2c]
world_004753c5:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV EAX,[EDX]
    POP EDX
world_004753ca:
    MOV EDX,dword ptr [EBP + -0x28]
world_004753cd:
    MOV EDI,dword ptr [EAX + EDX*0x2]
world_004753d0:
    MOV ECX,dword ptr [EDI + 0x250]
world_004753d6:
    AND ECX,0xfffffffd
world_004753d9:
    MOV dword ptr [EDI + 0x250],ECX
world_004753df:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931254]
    MOV EDI,dword ptr [EDX]
    POP EDX
world_004753e5:
    ADD ESI,0x1
world_004753e8:
    CMP ESI,EDI
world_004753ea:
    JL world_004753a7
world_004753ec:
    MOV EAX,dword ptr [EBP + -0x24]
world_004753ef:
    TEST EAX,EAX
world_004753f1:
    JNZ world_004756e0
world_004753f7:
    MOV EAX,dword ptr [EBP + -0x2c]
world_004753fa:
    ADD EAX,0x1
world_004753fd:
    MOV dword ptr [EBP + -0x2c],EAX
world_00475400:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0092a768]
    CMP EAX,dword ptr [EDX]
    POP EDX
world_00475406:
    JL world_0047530c
world_0047540c:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312bc]
    ADD dword ptr [EDX],EDI
    POP EDX
world_00475412:
    ADD EDI,-0x1
world_00475415:
    TEST EDI,EDI
world_00475417:
    JL world_0047559c
world_0047541d:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV EAX,[EDX]
    POP EDX
world_00475422:
    MOV ESI,dword ptr [EAX + EDI*0x4]
world_00475425:
    TEST ESI,ESI
world_00475427:
    JZ world_00475591
world_0047542d:
    TEST dword ptr [ESI + 0x250],0x800
world_00475437:
    JNZ world_00475591
world_0047543d:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312b0]
    MOV dword ptr [EDX],ESI
    POP EDX
world_00475443:
    MOV EAX,dword ptr [ESI]
world_00475445:
    MOV ECX,ESI
world_00475447:
    CALL dword ptr [EAX + 0x20]
world_0047544a:
    FLD dword ptr [ESI + 0x168]
world_00475450:
    FMUL st(0), ST(0)
world_00475452:
    MOV EAX,dword ptr [ESI + 0x264]
world_00475458:
    FLD dword ptr [ESI + 0x16c]
world_0047545e:
    FMUL st(0), ST(0)
world_00475460:
    FADDP ST(1), ST(0)
world_00475462:
    FLD dword ptr [ESI + 0x170]
world_00475468:
    FMUL st(0), ST(0)
world_0047546a:
    FADDP ST(1), ST(0)
world_0047546c:
    PUSH ECX
    MOV ECX,dword ptr [worldReference009312c8]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_00475472:
    LEA ECX,[EAX + EAX*0x4]
world_00475475:
    MOV dword ptr [EBP + -0x24],EDX
world_00475478:
    MOV dword ptr [EBP + -0x2c],ECX
world_0047547b:
    FCOMP dword ptr [EDX + ECX*0x4]
world_0047547e:
    FNSTSW AX
world_00475480:
    SAHF
world_00475481:
    JNC world_004754fa
world_00475483:
    FLD dword ptr [ESI + 0x174]
world_00475489:
    FMUL st(0), ST(0)
world_0047548b:
    FLD dword ptr [ESI + 0x178]
world_00475491:
    FMUL st(0), ST(0)
world_00475493:
    FADDP ST(1), ST(0)
world_00475495:
    FLD dword ptr [ESI + 0x17c]
world_0047549b:
    FMUL st(0), ST(0)
world_0047549d:
    FADDP ST(1), ST(0)
world_0047549f:
    FCOMP dword ptr [EDX + ECX*0x4 + 0x4]
world_004754a3:
    FNSTSW AX
world_004754a5:
    SAHF
world_004754a6:
    JNC world_004754fa
world_004754a8:
    MOV EAX,dword ptr [ESI + 0x250]
world_004754ae:
    TEST EAX,0x8000000
world_004754b3:
    MOV dword ptr [EBP + -0x28],EAX
world_004754b6:
    JNZ world_004754d2
world_004754b8:
    OR EAX,0x8000000
world_004754bd:
    MOV dword ptr [EBP + -0x28],EAX
world_004754c0:
    MOV dword ptr [ESI + 0x250],EAX
world_004754c6:
    MOV dword ptr [ESI + 0x260],0x0
world_004754d0:
    JMP world_004754e5
world_004754d2:
    MOV EAX,dword ptr [ESI + 0x260]
world_004754d8:
    INC EAX
world_004754d9:
    MOV dword ptr [ESI + 0x260],EAX
world_004754df:
    CMP EAX,dword ptr [EDX + ECX*0x4 + 0x8]
world_004754e3:
    JG world_004754e9
world_004754e5:
    XOR EAX,EAX
world_004754e7:
    JMP world_0047551a
world_004754e9:
    MOV dword ptr [ESI + 0x260],0x0
world_004754f3:
    MOV EAX,0x1
world_004754f8:
    JMP world_0047551a
world_004754fa:
    MOV dword ptr [ESI + 0x260],0x0
world_00475504:
    MOV EAX,dword ptr [ESI + 0x250]
world_0047550a:
    AND EAX,0xf7ffffff
world_0047550f:
    MOV dword ptr [EBP + -0x28],EAX
world_00475512:
    MOV dword ptr [ESI + 0x250],EAX
world_00475518:
    XOR EAX,EAX
world_0047551a:
    TEST EAX,EAX
world_0047551c:
    JZ world_00475591
world_0047551e:
    MOV EAX,dword ptr [EBP + -0x28]
world_00475521:
    TEST EAX,0x801
world_00475526:
    JNZ world_00475591
world_00475528:
    MOV ECX,dword ptr [ESI + 0x11c]
world_0047552e:
    TEST ECX,ECX
world_00475530:
    JZ world_00475552
world_00475532:
    MOV EAX,dword ptr [ECX]
world_00475534:
    CALL dword ptr [EAX + 0x28]
world_00475537:
    MOVZX EAX,AL
world_0047553a:
    TEST EAX,EAX
world_0047553c:
    JNZ world_00475549
world_0047553e:
    MOV EAX,dword ptr [ESI + 0x250]
world_00475544:
    MOV dword ptr [EBP + -0x28],EAX
world_00475547:
    JMP world_00475552
world_00475549:
    MOV ECX,ESI
world_0047554b:
    CALL worldFlag800
world_00475550:
    JMP world_00475591
world_00475552:
    TEST AH,0x20
world_00475555:
    JNZ world_00475591
world_00475557:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931244]
    MOV EAX,[EDX]
    POP EDX
world_0047555c:
    LEA EDX,[EAX + -0x1]
world_0047555f:
    MOV dword ptr [EBP + -0x30],EAX
world_00475562:
    MOV dword ptr [EBP + -0x2c],EDX
world_00475565:
    TEST EDX,EDX
world_00475567:
    JL world_0047563a
world_0047556d:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931248]
    MOV EAX,[EDX]
    POP EDX
world_00475572:
    MOV dword ptr [EBP + -0x28],EAX
world_00475575:
    LEA EAX,[EDX + EDX*0x1]
world_00475578:
    ADD EAX,EAX
world_0047557a:
    MOV ECX,dword ptr [EBP + -0x28]
world_0047557d:
    LEA ECX,[ECX + EAX*0x1]
world_00475580:
    CMP ESI,dword ptr [ECX]
world_00475582:
    MOV dword ptr [EBP + -0x24],ECX
world_00475585:
    JZ world_004755f9
world_00475587:
    DEC EDX
world_00475588:
    TEST EDX,EDX
world_0047558a:
    JGE world_00475575
world_0047558c:
    JMP world_0047563a
world_00475591:
    ADD EDI,-0x1
world_00475594:
    TEST EDI,EDI
world_00475596:
    JGE world_0047541d
world_0047559c:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931264]
    MOV ESI,dword ptr [EDX]
    POP EDX
world_004755a2:
    ADD ESI,-0x1
world_004755a5:
    TEST ESI,ESI
world_004755a7:
    JL world_004755d9
world_004755a9:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931268]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004755af:
    LEA ECX,[ESI + ESI*0x1]
world_004755b2:
    MOV EAX,dword ptr [EDX + ESI*0x4]
world_004755b5:
    TEST EAX,EAX
world_004755b7:
    JZ world_004755d2
world_004755b9:
    TEST dword ptr [EAX + 0x250],0x801
world_004755c3:
    JZ world_004755d2
world_004755c5:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312b0]
    MOV [EDX],EAX
    POP EDX
world_004755ca:
    MOV ECX,dword ptr [EDX + ECX*0x2]
world_004755cd:
    MOV EAX,dword ptr [ECX]
world_004755cf:
    CALL dword ptr [EAX + 0x1c]
world_004755d2:
    ADD ESI,-0x1
world_004755d5:
    TEST ESI,ESI
world_004755d7:
    JGE world_004755a9
world_004755d9:
    MOV EAX,dword ptr [EBP + -0x34]
world_004755dc:
    ADD EAX,0x1
world_004755df:
    MOV dword ptr [EBP + -0x34],EAX
world_004755e2:
    MOV EDX,dword ptr [EBP + -0x38]
world_004755e5:
    CMP EAX,EDX
world_004755e7:
    JL world_0047500c
world_004755ed:
    MOV dword ptr [EBP + -0x4],0xffffffff
world_004755f4:
    JMP world_00474597
world_004755f9:
    MOV ECX,dword ptr [EBP + -0x30]
world_004755fc:
    SUB ECX,EDX
world_004755fe:
    DEC ECX
world_004755ff:
    TEST ECX,ECX
world_00475601:
    JLE world_00475632
world_00475603:
    MOV ECX,dword ptr [EBP + -0x28]
world_00475606:
    LEA EAX,[ECX + EAX*0x1 + 0x4]
world_0047560a:
    MOV ECX,dword ptr [EBP + -0x30]
world_0047560d:
    LEA ECX,[ECX + ECX*0x1 + -0x2]
world_00475611:
    ADD ECX,ECX
world_00475613:
    NEG EDX
world_00475615:
    ADD EDX,EDX
world_00475617:
    ADD EDX,EDX
world_00475619:
    ADD ECX,EDX
world_0047561b:
    PUSH ECX
world_0047561c:
    MOV EDX,dword ptr [EBP + -0x24]
world_0047561f:
    PUSH EAX
world_00475620:
    PUSH EDX
world_00475621:
    CALL worldCopyBytes
world_00475626:
    ADD ESP,0xc
world_00475629:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931244]
    MOV EAX,[EDX]
    POP EDX
world_0047562e:
    DEC EAX
world_0047562f:
    MOV dword ptr [EBP + -0x2c],EAX
world_00475632:
    MOV EAX,dword ptr [EBP + -0x2c]
world_00475635:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931244]
    MOV [EDX],EAX
    POP EDX
world_0047563a:
    MOV ECX,ESI
world_0047563c:
    CALL worldInsertSpatial
world_00475641:
    XOR EDX,EDX
world_00475643:
    MOV EAX,dword ptr [ESI + 0x250]
world_00475649:
    OR EAX,0x1
world_0047564c:
    MOV dword ptr [ESI + 0x168],EDX
world_00475652:
    AND EAX,0xf7ffffff
world_00475657:
    MOV dword ptr [ESI + 0x16c],EDX
world_0047565d:
    MOV dword ptr [ESI + 0x170],EDX
world_00475663:
    MOV dword ptr [ESI + 0x174],EDX
world_00475669:
    MOV dword ptr [ESI + 0x178],EDX
world_0047566f:
    MOV dword ptr [ESI + 0x17c],EDX
world_00475675:
    MOV dword ptr [ESI + 0x250],EAX
world_0047567b:
    MOV dword ptr [ESI + 0x260],EDX
world_00475681:
    MOV EAX,dword ptr [ESI + 0x1c0]
world_00475687:
    DEC EAX
world_00475688:
    MOV dword ptr [EBP + -0x24],EAX
world_0047568b:
    TEST EAX,EAX
world_0047568d:
    JL world_004756c5
world_0047568f:
    MOV dword ptr [EBP + -0x18],ESI
world_00475692:
    MOV EAX,dword ptr [ESI + 0x1c4]
world_00475698:
    MOV ECX,dword ptr [EBP + -0x24]
world_0047569b:
    LEA EDX,[ECX + ECX*0x1]
world_0047569e:
    ADD EDX,EDX
world_004756a0:
    ADD EDX,EDX
world_004756a2:
    MOV ESI,dword ptr [EAX + EDX*0x8 + 0x20]
world_004756a6:
    DEC ECX
world_004756a7:
    TEST ECX,ECX
world_004756a9:
    MOV dword ptr [EAX + EDX*0x8 + 0x2c],ESI
world_004756ad:
    MOV ESI,dword ptr [EAX + EDX*0x8 + 0x24]
world_004756b1:
    MOV dword ptr [EAX + EDX*0x8 + 0x30],ESI
world_004756b5:
    MOV ESI,dword ptr [EAX + EDX*0x8 + 0x28]
world_004756b9:
    MOV dword ptr [EAX + EDX*0x8 + 0x34],ESI
world_004756bd:
    MOV ESI,dword ptr [EBP + -0x18]
world_004756c0:
    MOV dword ptr [EBP + -0x24],ECX
world_004756c3:
    JGE world_0047568f
world_004756c5:
    MOV EAX,dword ptr [ESI]
world_004756c7:
    MOV ECX,ESI
world_004756c9:
    CALL dword ptr [EAX + 0x24]
world_004756cc:
    MOV EAX,dword ptr [ESI + 0x250]
world_004756d2:
    OR EAX,0x2
world_004756d5:
    MOV dword ptr [ESI + 0x250],EAX
world_004756db:
    JMP world_00475591
world_004756e0:
    MOV EAX,dword ptr [EBP + -0x2c]
world_004756e3:
    ADD EAX,0x1
world_004756e6:
    MOV dword ptr [EBP + -0x2c],EAX
world_004756e9:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0092a768]
    CMP EAX,dword ptr [EDX]
    POP EDX
world_004756ef:
    JGE world_0047540c
world_004756f5:
    PUSH EDX
    MOV EDX,dword ptr [worldReference009312b8]
    ADD dword ptr [EDX],0x1
    POP EDX
world_004756fc:
    XOR ESI,ESI
world_004756fe:
    TEST EDI,EDI
world_00475700:
    JLE world_0047574c
world_00475702:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV EAX,[EDX]
    POP EDX
world_00475707:
    LEA EDX,[ESI + ESI*0x1]
world_0047570a:
    MOV dword ptr [EBP + -0x24],EDX
world_0047570d:
    MOV ECX,dword ptr [EAX + ESI*0x4]
world_00475710:
    TEST ECX,ECX
world_00475712:
    JZ world_00475745
world_00475714:
    TEST dword ptr [ECX + 0x250],0x800
world_0047571e:
    JNZ world_00475745
world_00475720:
    MOV EAX,dword ptr [ECX]
world_00475722:
    CALL dword ptr [EAX + 0x24]
world_00475725:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV EAX,[EDX]
    POP EDX
world_0047572a:
    MOV EDX,dword ptr [EBP + -0x24]
world_0047572d:
    MOV EDI,dword ptr [EAX + EDX*0x2]
world_00475730:
    MOV ECX,dword ptr [EDI + 0x250]
world_00475736:
    OR ECX,0x2
world_00475739:
    MOV dword ptr [EDI + 0x250],ECX
world_0047573f:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931254]
    MOV EDI,dword ptr [EDX]
    POP EDX
world_00475745:
    ADD ESI,0x1
world_00475748:
    CMP ESI,EDI
world_0047574a:
    JL world_00475707
world_0047574c:
    XOR ESI,ESI
world_0047574e:
    TEST EDI,EDI
world_00475750:
    JLE world_0047579c
world_00475752:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV EAX,[EDX]
    POP EDX
world_00475757:
    LEA EDX,[ESI + ESI*0x1]
world_0047575a:
    MOV dword ptr [EBP + -0x24],EDX
world_0047575d:
    MOV ECX,dword ptr [EAX + ESI*0x4]
world_00475760:
    TEST ECX,ECX
world_00475762:
    JZ world_00475795
world_00475764:
    TEST dword ptr [ECX + 0x250],0x800
world_0047576e:
    JNZ world_00475795
world_00475770:
    MOV EAX,dword ptr [ECX]
world_00475772:
    CALL dword ptr [EAX + 0x2c]
world_00475775:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931258]
    MOV EAX,[EDX]
    POP EDX
world_0047577a:
    MOV EDX,dword ptr [EBP + -0x24]
world_0047577d:
    MOV EDI,dword ptr [EAX + EDX*0x2]
world_00475780:
    MOV ECX,dword ptr [EDI + 0x250]
world_00475786:
    AND ECX,0xfffffffd
world_00475789:
    MOV dword ptr [EDI + 0x250],ECX
world_0047578f:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931254]
    MOV EDI,dword ptr [EDX]
    POP EDX
world_00475795:
    ADD ESI,0x1
world_00475798:
    CMP ESI,EDI
world_0047579a:
    JL world_00475757
world_0047579c:
    MOV EAX,dword ptr [EBP + -0x2c]
world_0047579f:
    ADD EAX,0x1
world_004757a2:
    MOV dword ptr [EBP + -0x2c],EAX
world_004757a5:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0092a768]
    CMP EAX,dword ptr [EDX]
    POP EDX
world_004757ab:
    JL world_004756f5
world_004757b1:
    JMP world_0047540c
world_004757b6:
    LEA EAX,[EBP - 0xdc]
world_004757bc:
    MOV ECX,dword ptr [worldReference00931258]
world_004757c1:
    MOV EDX,dword ptr [worldReference00931250]
world_004757c6:
    PUSH 0x8
world_004757c8:
    PUSH EAX
world_004757c9:
    PUSH 0x4
world_004757cb:
    PUSH 0x1
world_004757cd:
    PUSH EAX
    MOV EAX,dword ptr [worldReference00931254]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
world_004757d3:
    PUSH EAX
    MOV EAX,dword ptr [worldReference0093125c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
world_004757d9:
    PUSH dword ptr [worldReference00931254]
world_004757de:
    CALL worldInsertArray
world_004757e3:
    JMP world_004751ea
world_004757e8:
    LEA EAX,[EBP - 0xd4]
world_004757ee:
    MOV ECX,dword ptr [worldReference00931258]
world_004757f3:
    MOV EDX,dword ptr [worldReference00931250]
world_004757f8:
    PUSH 0x8
world_004757fa:
    PUSH EAX
world_004757fb:
    PUSH 0x4
world_004757fd:
    PUSH 0x1
world_004757ff:
    PUSH EAX
    MOV EAX,dword ptr [worldReference00931254]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
world_00475805:
    PUSH EAX
    MOV EAX,dword ptr [worldReference0093125c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
world_0047580b:
    PUSH dword ptr [worldReference00931254]
world_00475810:
    CALL worldInsertArray
world_00475815:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931244]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_0047581b:
    JMP world_004752e9
world_00475820:
    MOV EAX,dword ptr [EDI]
world_00475822:
    MOV ECX,EDI
world_00475824:
    CALL dword ptr [EAX + 0x7c]
world_00475827:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931310]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_0047582d:
    JMP world_00474fc3
world_00475832:
    MOV ECX,offset worldText009c7e20
world_00475837:
    MOV EDX,0xc2c
world_0047583c:
    CALL worldDiagnosticContext
world_00475841:
    PUSH offset worldText009c7e40
world_00475846:
    CALL worldDiagnosticFatal
world_0047584b:
    POP ECX
world_0047584c:
    JMP world_004744c9
world_00475851:
    FSTP ST(0)
world_00475853:
    JMP world_00474f2d
world_00475858:
    FSTP ST(0)
world_0047585a:
    JMP world_00474f25
