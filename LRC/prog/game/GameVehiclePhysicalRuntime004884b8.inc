//Complete original004884b8; recovery\native\output\garage_physical_lifecycle_tables\function_004884b8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004884b8:
    PUSH EBP
physicalRuntime_004884b9:
    MOV EBP,ESP
physicalRuntime_004884bb:
    PUSH -0x1
physicalRuntime_004884bd:
    PUSH offset lrcPhysicalRuntimeHandler004884b8
physicalRuntime_004884c2:
    MOV EAX,FS:[0x0]
physicalRuntime_004884c8:
    PUSH EAX
physicalRuntime_004884c9:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_004884d0:
    SUB ESP,0x1fc
physicalRuntime_004884d6:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_004884d9:
    MOV dword ptr [EBP + -0x4c],EDI
physicalRuntime_004884dc:
    MOV dword ptr [EBP + -0x48],ESI
physicalRuntime_004884df:
    MOV dword ptr [EBP + -0x44],EBX
physicalRuntime_004884e2:
    MOV dword ptr [EBP + -0x14],ECX
physicalRuntime_004884e5:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_004884e8:
    TEST EAX,EAX
physicalRuntime_004884ea:
    JZ physicalRuntime_004888a0
physicalRuntime_004884f0:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_004884f3:
    CMP dword ptr [EAX + 0x88],0x0
physicalRuntime_004884fa:
    JZ physicalRuntime_00488873
physicalRuntime_00488500:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_00488503:
    CALL physicalRuntimeDependency006e84b0
physicalRuntime_00488508:
    MOV dword ptr [EBP + -0x18],EAX
physicalRuntime_0048850b:
    TEST EAX,EAX
physicalRuntime_0048850d:
    JZ physicalRuntime_00488873
physicalRuntime_00488513:
    PUSH 0x4
physicalRuntime_00488515:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_00488518:
    PUSH offset physicalRuntimeText009c1ad8
physicalRuntime_0048851d:
    PUSH dword ptr [EAX + 0x88]
physicalRuntime_00488523:
    CALL physicalRuntimeDependency007bee4d
physicalRuntime_00488528:
    ADD ESP,0xc
physicalRuntime_0048852b:
    TEST EAX,EAX
physicalRuntime_0048852d:
    JNZ physicalRuntime_004886d7
physicalRuntime_00488533:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00488536:
    LEA EAX,[EDX + 0x1bc]
physicalRuntime_0048853c:
    MOV ECX,dword ptr [EDX + 0x1c0]
physicalRuntime_00488542:
    MOV dword ptr [EBP + -0x34],EAX
physicalRuntime_00488545:
    MOV EBX,dword ptr [EBP + -0x18]
physicalRuntime_00488548:
    MOV ESI,dword ptr [EBX + 0x4]
physicalRuntime_0048854b:
    MOV dword ptr [EBP + -0x1c],ECX
physicalRuntime_0048854e:
    TEST ESI,ESI
physicalRuntime_00488550:
    MOV dword ptr [EBP + -0x38],ESI
physicalRuntime_00488553:
    JLE physicalRuntime_00488e77
physicalRuntime_00488559:
    MOV EDX,ESI
physicalRuntime_0048855b:
    MOV EAX,ECX
physicalRuntime_0048855d:
    LEA EDX,[EDX + EAX*0x1]
physicalRuntime_00488560:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_00488563:
    MOV EAX,dword ptr [ECX + 0x1bc]
physicalRuntime_00488569:
    CMP EDX,EAX
physicalRuntime_0048856b:
    JG physicalRuntime_0048857a
physicalRuntime_0048856d:
    MOV EAX,ECX
physicalRuntime_0048856f:
    MOV dword ptr [EAX + 0x1c0],EDX
physicalRuntime_00488575:
    MOV EAX,dword ptr [EBP + -0x1c]
physicalRuntime_00488578:
    JMP physicalRuntime_004885f6
physicalRuntime_0048857a:
    JLE physicalRuntime_0048859c
physicalRuntime_0048857c:
    MOV ECX,ESI
physicalRuntime_0048857e:
    MOV EBX,dword ptr [EBP + -0x1c]
physicalRuntime_00488581:
    LEA ESI,[ECX + EBX*0x1 + 0x7]
physicalRuntime_00488585:
    MOV EAX,0x80000001
physicalRuntime_0048858a:
    IMUL ESI
physicalRuntime_0048858c:
    ADD EDX,ESI
physicalRuntime_0048858e:
    SAR EDX,0x2
physicalRuntime_00488591:
    SAR ESI,0x1f
physicalRuntime_00488594:
    SUB EDX,ESI
physicalRuntime_00488596:
    ADD EDX,EDX
physicalRuntime_00488598:
    ADD EDX,EDX
physicalRuntime_0048859a:
    ADD EDX,EDX
physicalRuntime_0048859c:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048859f:
    MOV ECX,dword ptr [EAX + 0x1c8]
physicalRuntime_004885a5:
    ADD EDX,EDX
physicalRuntime_004885a7:
    MOV dword ptr [EBP + -0x30],ECX
physicalRuntime_004885aa:
    ADD EDX,EDX
physicalRuntime_004885ac:
    ADD EDX,EDX
physicalRuntime_004885ae:
    ADD EDX,EDX
physicalRuntime_004885b0:
    ADD EDX,EDX
physicalRuntime_004885b2:
    ADD EDX,EDX
physicalRuntime_004885b4:
    MOV EBX,dword ptr [ECX]
physicalRuntime_004885b6:
    PUSH EDX
physicalRuntime_004885b7:
    PUSH dword ptr [EAX + 0x1c4]
physicalRuntime_004885bd:
    CALL dword ptr [EBX + 0x20]
physicalRuntime_004885c0:
    MOV EBX,EAX
physicalRuntime_004885c2:
    MOV ECX,dword ptr [EBP + -0x30]
physicalRuntime_004885c5:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004885c7:
    PUSH EBX
physicalRuntime_004885c8:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_004885cb:
    TEST EBX,EBX
physicalRuntime_004885cd:
    JZ physicalRuntime_00488e44
physicalRuntime_004885d3:
    SHR EAX,0x6
physicalRuntime_004885d6:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_004885d9:
    MOV dword ptr [EDX + 0x1bc],EAX
physicalRuntime_004885df:
    MOV EAX,dword ptr [EDX + 0x1c0]
physicalRuntime_004885e5:
    MOV dword ptr [EDX + 0x1c4],EBX
physicalRuntime_004885eb:
    MOV EBX,dword ptr [EBP + -0x38]
physicalRuntime_004885ee:
    ADD EBX,EAX
physicalRuntime_004885f0:
    MOV dword ptr [EDX + 0x1c0],EBX
physicalRuntime_004885f6:
    TEST EAX,EAX
physicalRuntime_004885f8:
    JL physicalRuntime_00488e0f
physicalRuntime_004885fe:
    XOR EBX,EBX
physicalRuntime_00488600:
    MOV EAX,dword ptr [EBP + -0x18]
physicalRuntime_00488603:
    CMP dword ptr [EAX + 0x4],0x0
physicalRuntime_00488607:
    JLE physicalRuntime_004888b9
physicalRuntime_0048860d:
    MOV ESI,dword ptr [EBP + -0x1c]
physicalRuntime_00488610:
    LEA ECX,[EBX + ESI*0x1]
physicalRuntime_00488613:
    ADD ECX,ECX
physicalRuntime_00488615:
    ADD ECX,ECX
physicalRuntime_00488617:
    ADD ECX,ECX
physicalRuntime_00488619:
    MOV EDI,dword ptr [EBP + -0x14]
physicalRuntime_0048861c:
    MOV EDX,dword ptr [EDI + 0x1c4]
physicalRuntime_00488622:
    LEA ESI,[EBX + EBX*0x1]
physicalRuntime_00488625:
    ADD ESI,ESI
physicalRuntime_00488627:
    LEA EAX,[ESI + ESI*0x1]
physicalRuntime_0048862a:
    ADD EAX,ESI
physicalRuntime_0048862c:
    MOV ESI,dword ptr [EBP + -0x18]
physicalRuntime_0048862f:
    MOV ESI,dword ptr [ESI + 0x8]
physicalRuntime_00488632:
    MOV EDI,dword ptr [EBP + 0x8]
physicalRuntime_00488635:
    INC EBX
physicalRuntime_00488636:
    FLD dword ptr [EDI + 0x44]
physicalRuntime_00488639:
    FMUL dword ptr [EAX + ESI*0x1]
physicalRuntime_0048863c:
    FLD dword ptr [EDI + 0x50]
physicalRuntime_0048863f:
    FMUL dword ptr [EAX + ESI*0x1 + 0x4]
physicalRuntime_00488643:
    FADDP ST(1), ST(0)
physicalRuntime_00488645:
    FLD dword ptr [EDI + 0x5c]
physicalRuntime_00488648:
    FMUL dword ptr [EAX + ESI*0x1 + 0x8]
physicalRuntime_0048864c:
    FADDP ST(1), ST(0)
physicalRuntime_0048864e:
    FADD dword ptr [EDI + 0x68]
physicalRuntime_00488651:
    FSTP dword ptr [EBP + -0x58]
physicalRuntime_00488654:
    FLD dword ptr [EDI + 0x48]
physicalRuntime_00488657:
    FMUL dword ptr [EAX + ESI*0x1]
physicalRuntime_0048865a:
    FLD dword ptr [EDI + 0x54]
physicalRuntime_0048865d:
    FMUL dword ptr [EAX + ESI*0x1 + 0x4]
physicalRuntime_00488661:
    FADDP ST(1), ST(0)
physicalRuntime_00488663:
    FLD dword ptr [EDI + 0x60]
physicalRuntime_00488666:
    FMUL dword ptr [EAX + ESI*0x1 + 0x8]
physicalRuntime_0048866a:
    FADDP ST(1), ST(0)
physicalRuntime_0048866c:
    FADD dword ptr [EDI + 0x6c]
physicalRuntime_0048866f:
    FSTP dword ptr [EBP + -0x54]
physicalRuntime_00488672:
    FLD dword ptr [EDI + 0x4c]
physicalRuntime_00488675:
    FMUL dword ptr [EAX + ESI*0x1]
physicalRuntime_00488678:
    FLD dword ptr [EDI + 0x58]
physicalRuntime_0048867b:
    FMUL dword ptr [EAX + ESI*0x1 + 0x4]
physicalRuntime_0048867f:
    FADDP ST(1), ST(0)
physicalRuntime_00488681:
    FLD dword ptr [EDI + 0x64]
physicalRuntime_00488684:
    FMUL dword ptr [EAX + ESI*0x1 + 0x8]
physicalRuntime_00488688:
    FADDP ST(1), ST(0)
physicalRuntime_0048868a:
    FADD dword ptr [EDI + 0x70]
physicalRuntime_0048868d:
    FSTP dword ptr [EBP + -0x50]
physicalRuntime_00488690:
    MOV EAX,dword ptr [EBP + -0x58]
physicalRuntime_00488693:
    MOV dword ptr [EDX + ECX*0x8 + 0x2c],EAX
physicalRuntime_00488697:
    MOV ESI,dword ptr [EBP + -0x54]
physicalRuntime_0048869a:
    MOV dword ptr [EDX + ECX*0x8 + 0x30],ESI
physicalRuntime_0048869e:
    MOV EDI,dword ptr [EBP + -0x50]
physicalRuntime_004886a1:
    MOV dword ptr [EDX + ECX*0x8 + 0x34],EDI
physicalRuntime_004886a5:
    MOV dword ptr [EDX + ECX*0x8 + 0x20],EAX
physicalRuntime_004886a9:
    MOV EAX,0x3f800000
physicalRuntime_004886ae:
    MOV dword ptr [EDX + ECX*0x8 + 0x24],ESI
physicalRuntime_004886b2:
    MOV dword ptr [EDX + ECX*0x8 + 0x28],EDI
physicalRuntime_004886b6:
    MOV dword ptr [EDX + ECX*0x8 + 0x38],EAX
physicalRuntime_004886ba:
    MOV EAX,dword ptr [EBP + -0x18]
physicalRuntime_004886bd:
    MOV dword ptr [EDX + ECX*0x8 + 0x3c],0x3f800000
physicalRuntime_004886c5:
    MOV byte ptr [EDX + ECX*0x8],0x0
physicalRuntime_004886c9:
    CMP EBX,dword ptr [EAX + 0x4]
physicalRuntime_004886cc:
    JL physicalRuntime_0048860d
physicalRuntime_004886d2:
    JMP physicalRuntime_004888b9
physicalRuntime_004886d7:
    PUSH 0x7
physicalRuntime_004886d9:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_004886dc:
    PUSH offset physicalRuntimeText009c7f9c
physicalRuntime_004886e1:
    PUSH dword ptr [EAX + 0x88]
physicalRuntime_004886e7:
    CALL physicalRuntimeDependency007bee4d
physicalRuntime_004886ec:
    ADD ESP,0xc
physicalRuntime_004886ef:
    TEST EAX,EAX
physicalRuntime_004886f1:
    JNZ physicalRuntime_00488873
physicalRuntime_004886f7:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_004886fa:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004886fc:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_004886ff:
    PUSH dword ptr [EAX + 0x10]
physicalRuntime_00488702:
    CALL dword ptr [EDX + 0x98]
physicalRuntime_00488708:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0048870b:
    ADD EDX,EDX
physicalRuntime_0048870d:
    SUB EDX,EAX
physicalRuntime_0048870f:
    LEA ECX,[EAX + EDX*0x4]
physicalRuntime_00488712:
    LEA EAX,[EAX + ECX*0x4]
physicalRuntime_00488715:
    LEA EBX,[EAX + EAX*0x1]
physicalRuntime_00488718:
    MOV dword ptr [EBP + -0x34],EAX
physicalRuntime_0048871b:
    ADD EBX,EBX
physicalRuntime_0048871d:
    ADD EBX,EBX
physicalRuntime_0048871f:
    MOV dword ptr [EBP + -0x38],EBX
physicalRuntime_00488722:
    MOV ESI,dword ptr [EBP + -0x14]
physicalRuntime_00488725:
    MOV EDI,dword ptr [ESI + 0x1f4]
physicalRuntime_0048872b:
    MOV dword ptr [EBP + -0x30],EDI
physicalRuntime_0048872e:
    MOV EAX,0x7f7fffff
physicalRuntime_00488733:
    XOR EDX,EDX
physicalRuntime_00488735:
    FLD dword ptr [physicalRuntimeConstant008fab80]
physicalRuntime_0048873b:
    MOV dword ptr [EBP - 0xdc],EAX
physicalRuntime_00488741:
    MOV dword ptr [EBP - 0xd8],EAX
physicalRuntime_00488747:
    MOV dword ptr [EBP - 0xd4],EAX
physicalRuntime_0048874d:
    MOV dword ptr [EBP - 0x94],0x7f7fffff
physicalRuntime_00488757:
    MOV EAX,0xff7fffff
physicalRuntime_0048875c:
    MOV dword ptr [EBP - 0x90],0x7f7fffff
physicalRuntime_00488766:
    MOV dword ptr [EBP - 0x8c],0x7f7fffff
physicalRuntime_00488770:
    FLD dword ptr [physicalRuntimeConstant008fab84]
physicalRuntime_00488776:
    FSTP dword ptr [EBP + -0x20]
physicalRuntime_00488779:
    MOV dword ptr [EBP - 0xe8],EAX
physicalRuntime_0048877f:
    MOV dword ptr [EBP - 0xe4],EAX
physicalRuntime_00488785:
    MOV dword ptr [EBP - 0xe0],EAX
physicalRuntime_0048878b:
    MOV EAX,dword ptr [EBP + -0x18]
physicalRuntime_0048878e:
    MOV dword ptr [EBP - 0x88],0xff7fffff
physicalRuntime_00488798:
    MOV dword ptr [EBP - 0x84],0xff7fffff
physicalRuntime_004887a2:
    MOV dword ptr [EBP + -0x80],0xff7fffff
physicalRuntime_004887a9:
    CMP dword ptr [EAX + 0x4],0x0
physicalRuntime_004887ad:
    JLE physicalRuntime_00488e8a
physicalRuntime_004887b3:
    FLD dword ptr [EBP - 0x94]
physicalRuntime_004887b9:
    FLD dword ptr [EBP - 0x88]
physicalRuntime_004887bf:
    FLD dword ptr [EBP - 0x90]
physicalRuntime_004887c5:
    FLD dword ptr [EBP - 0x84]
physicalRuntime_004887cb:
    FLD dword ptr [EBP - 0x8c]
physicalRuntime_004887d1:
    FLD dword ptr [EBP + -0x80]
physicalRuntime_004887d4:
    LEA ECX,[EDX + EDX*0x1]
physicalRuntime_004887d7:
    ADD ECX,ECX
physicalRuntime_004887d9:
    LEA EBX,[ECX + ECX*0x1]
physicalRuntime_004887dc:
    ADD EBX,ECX
physicalRuntime_004887de:
    MOV EDI,dword ptr [EBP + -0x18]
physicalRuntime_004887e1:
    MOV ESI,dword ptr [EDI + 0x8]
physicalRuntime_004887e4:
    FLD dword ptr [EBX + ESI*0x1]
physicalRuntime_004887e7:
    FCOM ST(6)
physicalRuntime_004887e9:
    FNSTSW AX
physicalRuntime_004887eb:
    SAHF
physicalRuntime_004887ec:
    JNC physicalRuntime_004887f0
physicalRuntime_004887ee:
    FST ST(6)
physicalRuntime_004887f0:
    FCOM ST(5)
physicalRuntime_004887f2:
    FNSTSW AX
physicalRuntime_004887f4:
    SAHF
physicalRuntime_004887f5:
    FXCH ST(6)
physicalRuntime_004887f7:
    FST dword ptr [EBP - 0x94]
physicalRuntime_004887fd:
    FXCH ST(6)
physicalRuntime_004887ff:
    JBE physicalRuntime_00488803
physicalRuntime_00488801:
    FST ST(5)
physicalRuntime_00488803:
    FSTP ST(0)
physicalRuntime_00488805:
    FXCH ST(4)
physicalRuntime_00488807:
    FST dword ptr [EBP - 0x88]
physicalRuntime_0048880d:
    INC EDX
physicalRuntime_0048880e:
    FLD dword ptr [EBX + ESI*0x1 + 0x4]
physicalRuntime_00488812:
    FCOM ST(4)
physicalRuntime_00488814:
    FNSTSW AX
physicalRuntime_00488816:
    SAHF
physicalRuntime_00488817:
    JNC physicalRuntime_0048881b
physicalRuntime_00488819:
    FST ST(4)
physicalRuntime_0048881b:
    FCOM ST(3)
physicalRuntime_0048881d:
    FNSTSW AX
physicalRuntime_0048881f:
    SAHF
physicalRuntime_00488820:
    FXCH ST(4)
physicalRuntime_00488822:
    FST dword ptr [EBP - 0x90]
physicalRuntime_00488828:
    FXCH ST(4)
physicalRuntime_0048882a:
    JBE physicalRuntime_0048882e
physicalRuntime_0048882c:
    FST ST(3)
physicalRuntime_0048882e:
    FSTP ST(0)
physicalRuntime_00488830:
    FXCH ST(2)
physicalRuntime_00488832:
    FST dword ptr [EBP - 0x84]
physicalRuntime_00488838:
    FLD dword ptr [EBX + ESI*0x1 + 0x8]
physicalRuntime_0048883c:
    FCOM ST(2)
physicalRuntime_0048883e:
    FNSTSW AX
physicalRuntime_00488840:
    SAHF
physicalRuntime_00488841:
    FCOM ST(5)
physicalRuntime_00488843:
    FNSTSW AX
physicalRuntime_00488845:
    JNC physicalRuntime_00488849
physicalRuntime_00488847:
    FST ST(2)
physicalRuntime_00488849:
    SAHF
physicalRuntime_0048884a:
    FXCH ST(2)
physicalRuntime_0048884c:
    FST dword ptr [EBP - 0x8c]
physicalRuntime_00488852:
    FXCH ST(2)
physicalRuntime_00488854:
    JBE physicalRuntime_00488858
physicalRuntime_00488856:
    FST ST(5)
physicalRuntime_00488858:
    FSTP ST(0)
physicalRuntime_0048885a:
    FXCH ST(4)
physicalRuntime_0048885c:
    FST dword ptr [EBP + -0x80]
physicalRuntime_0048885f:
    CMP EDX,dword ptr [EDI + 0x4]
physicalRuntime_00488862:
    FXCH ST(4)
physicalRuntime_00488864:
    FXCH ST(2)
physicalRuntime_00488866:
    FXCH ST(4)
physicalRuntime_00488868:
    JL physicalRuntime_004887d4
physicalRuntime_0048886e:
    JMP physicalRuntime_00488e7e
physicalRuntime_00488873:
    XOR EBX,EBX
physicalRuntime_00488875:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_00488878:
    CMP dword ptr [EAX + 0x4],0x0
physicalRuntime_0048887c:
    JLE physicalRuntime_004888a0
physicalRuntime_0048887e:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_00488881:
    MOV ESI,dword ptr [EAX + 0x8]
physicalRuntime_00488884:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_00488887:
    MOV EDI,dword ptr [ECX]
physicalRuntime_00488889:
    MOVZX EDX,byte ptr [EBP + 0xc]
physicalRuntime_0048888d:
    PUSH EDX
physicalRuntime_0048888e:
    PUSH dword ptr [ESI + EBX*0x4]
physicalRuntime_00488891:
    CALL dword ptr [EDI + 0x9c]
physicalRuntime_00488897:
    INC EBX
physicalRuntime_00488898:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_0048889b:
    CMP EBX,dword ptr [EAX + 0x4]
physicalRuntime_0048889e:
    JL physicalRuntime_0048887e
physicalRuntime_004888a0:
    MOV EDI,dword ptr [EBP + -0x4c]
physicalRuntime_004888a3:
    MOV ESI,dword ptr [EBP + -0x48]
physicalRuntime_004888a6:
    MOV EBX,dword ptr [EBP + -0x44]
physicalRuntime_004888a9:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_004888ac:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_004888b3:
    MOV ESP,EBP
physicalRuntime_004888b5:
    POP EBP
physicalRuntime_004888b6:
    RET 0x8
physicalRuntime_004888b9:
    XOR EAX,EAX
physicalRuntime_004888bb:
    MOV EDX,dword ptr [EBP + -0x18]
physicalRuntime_004888be:
    CMP dword ptr [EDX + 0x14],0x0
physicalRuntime_004888c2:
    MOV dword ptr [EBP + -0x3c],EAX
physicalRuntime_004888c5:
    JLE physicalRuntime_00488a85
physicalRuntime_004888cb:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_004888ce:
    LEA EDX,[EAX + 0x1dc]
physicalRuntime_004888d4:
    MOV dword ptr [EBP + -0x34],EDX
physicalRuntime_004888d7:
    MOV EBX,dword ptr [EBP + -0x18]
physicalRuntime_004888da:
    MOV EDX,dword ptr [EBX + 0x18]
physicalRuntime_004888dd:
    MOV EAX,dword ptr [EBP + -0x3c]
physicalRuntime_004888e0:
    LEA ECX,[EAX + EAX*0x4]
physicalRuntime_004888e3:
    MOV EAX,dword ptr [EDX + ECX*0x4]
physicalRuntime_004888e6:
    MOV ESI,dword ptr [EBP + -0x1c]
physicalRuntime_004888e9:
    MOV dword ptr [EBP + -0x40],ECX
physicalRuntime_004888ec:
    ADD EAX,ESI
physicalRuntime_004888ee:
    MOV EBX,dword ptr [EDX + ECX*0x4 + 0x4]
physicalRuntime_004888f2:
    ADD EBX,ESI
physicalRuntime_004888f4:
    CMP EAX,EBX
physicalRuntime_004888f6:
    JGE physicalRuntime_00488902
physicalRuntime_004888f8:
    MOV EDX,EAX
physicalRuntime_004888fa:
    MOV dword ptr [EBP + -0x64],EAX
physicalRuntime_004888fd:
    MOV dword ptr [EBP + -0x60],EBX
physicalRuntime_00488900:
    JMP physicalRuntime_0048890c
physicalRuntime_00488902:
    MOV EDX,EBX
physicalRuntime_00488904:
    MOV dword ptr [EBP + -0x64],EBX
physicalRuntime_00488907:
    MOV EBX,EAX
physicalRuntime_00488909:
    MOV dword ptr [EBP + -0x60],EAX
physicalRuntime_0048890c:
    MOV ECX,EDX
physicalRuntime_0048890e:
    CMP EDX,EBX
physicalRuntime_00488910:
    JLE physicalRuntime_00488916
physicalRuntime_00488912:
    MOV ECX,EBX
physicalRuntime_00488914:
    MOV EBX,EDX
physicalRuntime_00488916:
    XOR EDX,EDX
physicalRuntime_00488918:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048891b:
    MOV ESI,dword ptr [EAX + 0x1e0]
physicalRuntime_00488921:
    MOV dword ptr [EBP + -0x30],ESI
physicalRuntime_00488924:
    TEST ESI,ESI
physicalRuntime_00488926:
    JLE physicalRuntime_00488958
physicalRuntime_00488928:
    MOV EAX,dword ptr [EAX + 0x1e4]
physicalRuntime_0048892e:
    LEA ESI,[EDX + EDX*0x1]
physicalRuntime_00488931:
    ADD ESI,ESI
physicalRuntime_00488933:
    LEA EDI,[ESI + ESI*0x1]
physicalRuntime_00488936:
    ADD EDI,ESI
physicalRuntime_00488938:
    CMP ECX,dword ptr [EDI + EAX*0x1]
physicalRuntime_0048893b:
    JNZ physicalRuntime_0048894a
physicalRuntime_0048893d:
    CMP EBX,dword ptr [EDI + EAX*0x1 + 0x4]
physicalRuntime_00488941:
    JNZ physicalRuntime_0048894a
physicalRuntime_00488943:
    MOV ESI,0x1
physicalRuntime_00488948:
    JMP physicalRuntime_0048894c
physicalRuntime_0048894a:
    XOR ESI,ESI
physicalRuntime_0048894c:
    TEST ESI,ESI
physicalRuntime_0048894e:
    JNZ physicalRuntime_0048895d
physicalRuntime_00488950:
    INC EDX
physicalRuntime_00488951:
    MOV ESI,dword ptr [EBP + -0x30]
physicalRuntime_00488954:
    CMP EDX,ESI
physicalRuntime_00488956:
    JL physicalRuntime_0048892e
physicalRuntime_00488958:
    MOV EDX,0xffffffff
physicalRuntime_0048895d:
    TEST EDX,EDX
physicalRuntime_0048895f:
    JL physicalRuntime_00488ce9
physicalRuntime_00488965:
    MOV EBX,dword ptr [EBP + -0x18]
physicalRuntime_00488968:
    MOV EAX,dword ptr [EBX + 0x18]
physicalRuntime_0048896b:
    MOV EDX,dword ptr [EBP + -0x40]
physicalRuntime_0048896e:
    MOV ESI,dword ptr [EAX + EDX*0x4 + 0x4]
physicalRuntime_00488972:
    MOV ECX,dword ptr [EBP + -0x1c]
physicalRuntime_00488975:
    ADD ESI,ECX
physicalRuntime_00488977:
    MOV EBX,dword ptr [EAX + EDX*0x4 + 0x8]
physicalRuntime_0048897b:
    ADD EBX,ECX
physicalRuntime_0048897d:
    CMP ESI,EBX
physicalRuntime_0048897f:
    JGE physicalRuntime_0048898b
physicalRuntime_00488981:
    MOV EAX,ESI
physicalRuntime_00488983:
    MOV dword ptr [EBP + -0x70],ESI
physicalRuntime_00488986:
    MOV dword ptr [EBP + -0x6c],EBX
physicalRuntime_00488989:
    JMP physicalRuntime_00488995
physicalRuntime_0048898b:
    MOV EAX,EBX
physicalRuntime_0048898d:
    MOV dword ptr [EBP + -0x70],EBX
physicalRuntime_00488990:
    MOV EBX,ESI
physicalRuntime_00488992:
    MOV dword ptr [EBP + -0x6c],ESI
physicalRuntime_00488995:
    MOV ECX,EAX
physicalRuntime_00488997:
    CMP EAX,EBX
physicalRuntime_00488999:
    JLE physicalRuntime_0048899f
physicalRuntime_0048899b:
    MOV ECX,EBX
physicalRuntime_0048899d:
    MOV EBX,EAX
physicalRuntime_0048899f:
    XOR EDX,EDX
physicalRuntime_004889a1:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_004889a4:
    MOV ESI,dword ptr [EAX + 0x1e0]
physicalRuntime_004889aa:
    MOV dword ptr [EBP + -0x30],ESI
physicalRuntime_004889ad:
    TEST ESI,ESI
physicalRuntime_004889af:
    JLE physicalRuntime_004889e1
physicalRuntime_004889b1:
    MOV EAX,dword ptr [EAX + 0x1e4]
physicalRuntime_004889b7:
    LEA ESI,[EDX + EDX*0x1]
physicalRuntime_004889ba:
    ADD ESI,ESI
physicalRuntime_004889bc:
    LEA EDI,[ESI + ESI*0x1]
physicalRuntime_004889bf:
    ADD EDI,ESI
physicalRuntime_004889c1:
    CMP ECX,dword ptr [EDI + EAX*0x1]
physicalRuntime_004889c4:
    JNZ physicalRuntime_004889d3
physicalRuntime_004889c6:
    CMP EBX,dword ptr [EDI + EAX*0x1 + 0x4]
physicalRuntime_004889ca:
    JNZ physicalRuntime_004889d3
physicalRuntime_004889cc:
    MOV ESI,0x1
physicalRuntime_004889d1:
    JMP physicalRuntime_004889d5
physicalRuntime_004889d3:
    XOR ESI,ESI
physicalRuntime_004889d5:
    TEST ESI,ESI
physicalRuntime_004889d7:
    JNZ physicalRuntime_004889e6
physicalRuntime_004889d9:
    INC EDX
physicalRuntime_004889da:
    MOV ESI,dword ptr [EBP + -0x30]
physicalRuntime_004889dd:
    CMP EDX,ESI
physicalRuntime_004889df:
    JL physicalRuntime_004889b7
physicalRuntime_004889e1:
    MOV EDX,0xffffffff
physicalRuntime_004889e6:
    TEST EDX,EDX
physicalRuntime_004889e8:
    JL physicalRuntime_00488bc3
physicalRuntime_004889ee:
    MOV EBX,dword ptr [EBP + -0x18]
physicalRuntime_004889f1:
    MOV EAX,dword ptr [EBX + 0x18]
physicalRuntime_004889f4:
    MOV EDX,dword ptr [EBP + -0x40]
physicalRuntime_004889f7:
    MOV ESI,dword ptr [EAX + EDX*0x4 + 0x8]
physicalRuntime_004889fb:
    MOV ECX,dword ptr [EBP + -0x1c]
physicalRuntime_004889fe:
    ADD ESI,ECX
physicalRuntime_00488a00:
    MOV EBX,dword ptr [EAX + EDX*0x4]
physicalRuntime_00488a03:
    ADD EBX,ECX
physicalRuntime_00488a05:
    CMP ESI,EBX
physicalRuntime_00488a07:
    JGE physicalRuntime_00488a13
physicalRuntime_00488a09:
    MOV EAX,ESI
physicalRuntime_00488a0b:
    MOV dword ptr [EBP + -0x7c],ESI
physicalRuntime_00488a0e:
    MOV dword ptr [EBP + -0x78],EBX
physicalRuntime_00488a11:
    JMP physicalRuntime_00488a1d
physicalRuntime_00488a13:
    MOV EAX,EBX
physicalRuntime_00488a15:
    MOV dword ptr [EBP + -0x7c],EBX
physicalRuntime_00488a18:
    MOV EBX,ESI
physicalRuntime_00488a1a:
    MOV dword ptr [EBP + -0x78],ESI
physicalRuntime_00488a1d:
    MOV ECX,EAX
physicalRuntime_00488a1f:
    CMP EAX,EBX
physicalRuntime_00488a21:
    JLE physicalRuntime_00488a27
physicalRuntime_00488a23:
    MOV ECX,EBX
physicalRuntime_00488a25:
    MOV EBX,EAX
physicalRuntime_00488a27:
    XOR EDX,EDX
physicalRuntime_00488a29:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00488a2c:
    MOV ESI,dword ptr [EAX + 0x1e0]
physicalRuntime_00488a32:
    MOV dword ptr [EBP + -0x30],ESI
physicalRuntime_00488a35:
    TEST ESI,ESI
physicalRuntime_00488a37:
    JLE physicalRuntime_00488a69
physicalRuntime_00488a39:
    MOV EAX,dword ptr [EAX + 0x1e4]
physicalRuntime_00488a3f:
    LEA ESI,[EDX + EDX*0x1]
physicalRuntime_00488a42:
    ADD ESI,ESI
physicalRuntime_00488a44:
    LEA EDI,[ESI + ESI*0x1]
physicalRuntime_00488a47:
    ADD EDI,ESI
physicalRuntime_00488a49:
    CMP ECX,dword ptr [EDI + EAX*0x1]
physicalRuntime_00488a4c:
    JNZ physicalRuntime_00488a5b
physicalRuntime_00488a4e:
    CMP EBX,dword ptr [EDI + EAX*0x1 + 0x4]
physicalRuntime_00488a52:
    JNZ physicalRuntime_00488a5b
physicalRuntime_00488a54:
    MOV ESI,0x1
physicalRuntime_00488a59:
    JMP physicalRuntime_00488a5d
physicalRuntime_00488a5b:
    XOR ESI,ESI
physicalRuntime_00488a5d:
    TEST ESI,ESI
physicalRuntime_00488a5f:
    JNZ physicalRuntime_00488a6e
physicalRuntime_00488a61:
    INC EDX
physicalRuntime_00488a62:
    MOV ESI,dword ptr [EBP + -0x30]
physicalRuntime_00488a65:
    CMP EDX,ESI
physicalRuntime_00488a67:
    JL physicalRuntime_00488a3f
physicalRuntime_00488a69:
    MOV EDX,0xffffffff
physicalRuntime_00488a6e:
    TEST EDX,EDX
physicalRuntime_00488a70:
    JL physicalRuntime_00488aa0
physicalRuntime_00488a72:
    MOV EAX,dword ptr [EBP + -0x3c]
physicalRuntime_00488a75:
    INC EAX
physicalRuntime_00488a76:
    MOV EDX,dword ptr [EBP + -0x18]
physicalRuntime_00488a79:
    MOV dword ptr [EBP + -0x3c],EAX
physicalRuntime_00488a7c:
    CMP EAX,dword ptr [EDX + 0x14]
physicalRuntime_00488a7f:
    JL physicalRuntime_004888d7
physicalRuntime_00488a85:
    MOVZX EAX,byte ptr [EBP + 0xc]
physicalRuntime_00488a89:
    TEST EAX,EAX
physicalRuntime_00488a8b:
    JZ physicalRuntime_00488873
physicalRuntime_00488a91:
    PUSH 0x0
physicalRuntime_00488a93:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_00488a96:
    CALL Native006d8b88
physicalRuntime_00488a9b:
    JMP physicalRuntime_00488873
physicalRuntime_00488aa0:
    MOV EDX,dword ptr [EBP + -0x30]
physicalRuntime_00488aa3:
    LEA EDX,[EDX + 0x1]
physicalRuntime_00488aa6:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00488aa9:
    MOV EAX,dword ptr [EAX + 0x1dc]
physicalRuntime_00488aaf:
    CMP EDX,EAX
physicalRuntime_00488ab1:
    JG physicalRuntime_00488aea
physicalRuntime_00488ab3:
    MOV EAX,dword ptr [EBP + -0x30]
physicalRuntime_00488ab6:
    ADD EAX,EAX
physicalRuntime_00488ab8:
    ADD EAX,EAX
physicalRuntime_00488aba:
    LEA EDI,[EAX + EAX*0x1]
physicalRuntime_00488abd:
    ADD EDI,EAX
physicalRuntime_00488abf:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00488ac2:
    ADD EDI,dword ptr [EDX + 0x1e4]
physicalRuntime_00488ac8:
    MOV ECX,dword ptr [EBP + -0x7c]
physicalRuntime_00488acb:
    MOV EBX,dword ptr [EBP + -0x78]
physicalRuntime_00488ace:
    MOV dword ptr [EDI],ECX
physicalRuntime_00488ad0:
    MOV ESI,dword ptr [EBP + -0x74]
physicalRuntime_00488ad3:
    MOV dword ptr [EDI + 0x4],EBX
physicalRuntime_00488ad6:
    MOV dword ptr [EDI + 0x8],ESI
physicalRuntime_00488ad9:
    MOV EAX,EDX
physicalRuntime_00488adb:
    MOV EDX,dword ptr [EAX + 0x1e0]
physicalRuntime_00488ae1:
    INC EDX
physicalRuntime_00488ae2:
    MOV dword ptr [EAX + 0x1e0],EDX
physicalRuntime_00488ae8:
    JMP physicalRuntime_00488a72
physicalRuntime_00488aea:
    JLE physicalRuntime_00488b09
physicalRuntime_00488aec:
    MOV ECX,dword ptr [EBP + -0x30]
physicalRuntime_00488aef:
    ADD ECX,0x8
physicalRuntime_00488af2:
    MOV EAX,0x80000001
physicalRuntime_00488af7:
    IMUL ECX
physicalRuntime_00488af9:
    ADD EDX,ECX
physicalRuntime_00488afb:
    SAR EDX,0x2
physicalRuntime_00488afe:
    SAR ECX,0x1f
physicalRuntime_00488b01:
    SUB EDX,ECX
physicalRuntime_00488b03:
    ADD EDX,EDX
physicalRuntime_00488b05:
    ADD EDX,EDX
physicalRuntime_00488b07:
    ADD EDX,EDX
physicalRuntime_00488b09:
    MOV EBX,dword ptr [EBP + -0x14]
physicalRuntime_00488b0c:
    MOV ECX,dword ptr [EBX + 0x1e8]
physicalRuntime_00488b12:
    ADD EDX,EDX
physicalRuntime_00488b14:
    MOV dword ptr [EBP + -0x30],ECX
physicalRuntime_00488b17:
    ADD EDX,EDX
physicalRuntime_00488b19:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_00488b1c:
    ADD EAX,EDX
physicalRuntime_00488b1e:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00488b20:
    PUSH EAX
physicalRuntime_00488b21:
    PUSH dword ptr [EBX + 0x1e4]
physicalRuntime_00488b27:
    CALL dword ptr [EDX + 0x20]
physicalRuntime_00488b2a:
    MOV dword ptr [EBP + -0x38],EAX
physicalRuntime_00488b2d:
    MOV ECX,dword ptr [EBP + -0x30]
physicalRuntime_00488b30:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00488b32:
    PUSH EAX
physicalRuntime_00488b33:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_00488b36:
    MOV ECX,EAX
physicalRuntime_00488b38:
    MOV EDX,dword ptr [EBP + -0x38]
physicalRuntime_00488b3b:
    TEST EDX,EDX
physicalRuntime_00488b3d:
    JZ physicalRuntime_00488b93
physicalRuntime_00488b3f:
    MOV EAX,0xaaaaaaab
physicalRuntime_00488b44:
    MUL ECX
physicalRuntime_00488b46:
    SHR EDX,0x3
physicalRuntime_00488b49:
    MOV dword ptr [EBX + 0x1dc],EDX
physicalRuntime_00488b4f:
    MOV ECX,dword ptr [EBP + -0x38]
physicalRuntime_00488b52:
    MOV EAX,dword ptr [EBX + 0x1e0]
physicalRuntime_00488b58:
    MOV dword ptr [EBX + 0x1e4],ECX
physicalRuntime_00488b5e:
    ADD EAX,EAX
physicalRuntime_00488b60:
    ADD EAX,EAX
physicalRuntime_00488b62:
    LEA EBX,[EAX + EAX*0x1]
physicalRuntime_00488b65:
    ADD EBX,EAX
physicalRuntime_00488b67:
    MOV EAX,dword ptr [EBP + -0x7c]
physicalRuntime_00488b6a:
    MOV EDX,dword ptr [EBP + -0x78]
physicalRuntime_00488b6d:
    ADD EBX,dword ptr [EBP + -0x38]
physicalRuntime_00488b70:
    MOV ECX,dword ptr [EBP + -0x74]
physicalRuntime_00488b73:
    MOV dword ptr [EBX],EAX
physicalRuntime_00488b75:
    MOV dword ptr [EBX + 0x4],EDX
physicalRuntime_00488b78:
    MOV dword ptr [EBX + 0x8],ECX
physicalRuntime_00488b7b:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00488b7e:
    MOV EAX,dword ptr [EAX + 0x1e0]
physicalRuntime_00488b84:
    INC EAX
physicalRuntime_00488b85:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00488b88:
    MOV dword ptr [EDX + 0x1e0],EAX
physicalRuntime_00488b8e:
    JMP physicalRuntime_00488a72
physicalRuntime_00488b93:
    LEA ECX,[EBX + 0x1e4]
physicalRuntime_00488b99:
    LEA ESI,[EBX + 0x1e0]
physicalRuntime_00488b9f:
    LEA EAX,[EBP + -0x7c]
physicalRuntime_00488ba2:
    MOV EDX,dword ptr [EBP + -0x34]
physicalRuntime_00488ba5:
    PUSH 0x8
physicalRuntime_00488ba7:
    PUSH EAX
physicalRuntime_00488ba8:
    PUSH 0xc
physicalRuntime_00488baa:
    PUSH 0x1
physicalRuntime_00488bac:
    PUSH dword ptr [EBX + 0x1e0]
physicalRuntime_00488bb2:
    PUSH dword ptr [EBX + 0x1e8]
physicalRuntime_00488bb8:
    PUSH ESI
physicalRuntime_00488bb9:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_00488bbe:
    JMP physicalRuntime_00488a72
physicalRuntime_00488bc3:
    MOV EDX,dword ptr [EBP + -0x30]
physicalRuntime_00488bc6:
    LEA EDX,[EDX + 0x1]
physicalRuntime_00488bc9:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00488bcc:
    MOV EAX,dword ptr [EAX + 0x1dc]
physicalRuntime_00488bd2:
    CMP EDX,EAX
physicalRuntime_00488bd4:
    JG physicalRuntime_00488c10
physicalRuntime_00488bd6:
    MOV EAX,dword ptr [EBP + -0x30]
physicalRuntime_00488bd9:
    ADD EAX,EAX
physicalRuntime_00488bdb:
    ADD EAX,EAX
physicalRuntime_00488bdd:
    LEA EDI,[EAX + EAX*0x1]
physicalRuntime_00488be0:
    ADD EDI,EAX
physicalRuntime_00488be2:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00488be5:
    ADD EDI,dword ptr [EDX + 0x1e4]
physicalRuntime_00488beb:
    MOV ECX,dword ptr [EBP + -0x70]
physicalRuntime_00488bee:
    MOV EBX,dword ptr [EBP + -0x6c]
physicalRuntime_00488bf1:
    MOV dword ptr [EDI],ECX
physicalRuntime_00488bf3:
    MOV ESI,dword ptr [EBP + -0x68]
physicalRuntime_00488bf6:
    MOV dword ptr [EDI + 0x4],EBX
physicalRuntime_00488bf9:
    MOV dword ptr [EDI + 0x8],ESI
physicalRuntime_00488bfc:
    MOV EAX,EDX
physicalRuntime_00488bfe:
    MOV EDX,dword ptr [EAX + 0x1e0]
physicalRuntime_00488c04:
    INC EDX
physicalRuntime_00488c05:
    MOV dword ptr [EAX + 0x1e0],EDX
physicalRuntime_00488c0b:
    JMP physicalRuntime_004889ee
physicalRuntime_00488c10:
    JLE physicalRuntime_00488c2f
physicalRuntime_00488c12:
    MOV ECX,dword ptr [EBP + -0x30]
physicalRuntime_00488c15:
    ADD ECX,0x8
physicalRuntime_00488c18:
    MOV EAX,0x80000001
physicalRuntime_00488c1d:
    IMUL ECX
physicalRuntime_00488c1f:
    ADD EDX,ECX
physicalRuntime_00488c21:
    SAR EDX,0x2
physicalRuntime_00488c24:
    SAR ECX,0x1f
physicalRuntime_00488c27:
    SUB EDX,ECX
physicalRuntime_00488c29:
    ADD EDX,EDX
physicalRuntime_00488c2b:
    ADD EDX,EDX
physicalRuntime_00488c2d:
    ADD EDX,EDX
physicalRuntime_00488c2f:
    MOV EBX,dword ptr [EBP + -0x14]
physicalRuntime_00488c32:
    MOV ECX,dword ptr [EBX + 0x1e8]
physicalRuntime_00488c38:
    ADD EDX,EDX
physicalRuntime_00488c3a:
    MOV dword ptr [EBP + -0x30],ECX
physicalRuntime_00488c3d:
    ADD EDX,EDX
physicalRuntime_00488c3f:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_00488c42:
    ADD EAX,EDX
physicalRuntime_00488c44:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00488c46:
    PUSH EAX
physicalRuntime_00488c47:
    PUSH dword ptr [EBX + 0x1e4]
physicalRuntime_00488c4d:
    CALL dword ptr [EDX + 0x20]
physicalRuntime_00488c50:
    MOV dword ptr [EBP + -0x38],EAX
physicalRuntime_00488c53:
    MOV ECX,dword ptr [EBP + -0x30]
physicalRuntime_00488c56:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00488c58:
    PUSH EAX
physicalRuntime_00488c59:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_00488c5c:
    MOV ECX,EAX
physicalRuntime_00488c5e:
    MOV EDX,dword ptr [EBP + -0x38]
physicalRuntime_00488c61:
    TEST EDX,EDX
physicalRuntime_00488c63:
    JZ physicalRuntime_00488cb9
physicalRuntime_00488c65:
    MOV EAX,0xaaaaaaab
physicalRuntime_00488c6a:
    MUL ECX
physicalRuntime_00488c6c:
    SHR EDX,0x3
physicalRuntime_00488c6f:
    MOV dword ptr [EBX + 0x1dc],EDX
physicalRuntime_00488c75:
    MOV ECX,dword ptr [EBP + -0x38]
physicalRuntime_00488c78:
    MOV EAX,dword ptr [EBX + 0x1e0]
physicalRuntime_00488c7e:
    MOV dword ptr [EBX + 0x1e4],ECX
physicalRuntime_00488c84:
    ADD EAX,EAX
physicalRuntime_00488c86:
    ADD EAX,EAX
physicalRuntime_00488c88:
    LEA EBX,[EAX + EAX*0x1]
physicalRuntime_00488c8b:
    ADD EBX,EAX
physicalRuntime_00488c8d:
    MOV EAX,dword ptr [EBP + -0x70]
physicalRuntime_00488c90:
    MOV EDX,dword ptr [EBP + -0x6c]
physicalRuntime_00488c93:
    ADD EBX,dword ptr [EBP + -0x38]
physicalRuntime_00488c96:
    MOV ECX,dword ptr [EBP + -0x68]
physicalRuntime_00488c99:
    MOV dword ptr [EBX],EAX
physicalRuntime_00488c9b:
    MOV dword ptr [EBX + 0x4],EDX
physicalRuntime_00488c9e:
    MOV dword ptr [EBX + 0x8],ECX
physicalRuntime_00488ca1:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00488ca4:
    MOV EAX,dword ptr [EAX + 0x1e0]
physicalRuntime_00488caa:
    INC EAX
physicalRuntime_00488cab:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00488cae:
    MOV dword ptr [EDX + 0x1e0],EAX
physicalRuntime_00488cb4:
    JMP physicalRuntime_004889ee
physicalRuntime_00488cb9:
    LEA ECX,[EBX + 0x1e4]
physicalRuntime_00488cbf:
    LEA ESI,[EBX + 0x1e0]
physicalRuntime_00488cc5:
    LEA EAX,[EBP + -0x70]
physicalRuntime_00488cc8:
    MOV EDX,dword ptr [EBP + -0x34]
physicalRuntime_00488ccb:
    PUSH 0x8
physicalRuntime_00488ccd:
    PUSH EAX
physicalRuntime_00488cce:
    PUSH 0xc
physicalRuntime_00488cd0:
    PUSH 0x1
physicalRuntime_00488cd2:
    PUSH dword ptr [EBX + 0x1e0]
physicalRuntime_00488cd8:
    PUSH dword ptr [EBX + 0x1e8]
physicalRuntime_00488cde:
    PUSH ESI
physicalRuntime_00488cdf:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_00488ce4:
    JMP physicalRuntime_004889ee
physicalRuntime_00488ce9:
    MOV EDX,dword ptr [EBP + -0x30]
physicalRuntime_00488cec:
    LEA EDX,[EDX + 0x1]
physicalRuntime_00488cef:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00488cf2:
    MOV EAX,dword ptr [EAX + 0x1dc]
physicalRuntime_00488cf8:
    CMP EDX,EAX
physicalRuntime_00488cfa:
    JG physicalRuntime_00488d36
physicalRuntime_00488cfc:
    MOV EAX,dword ptr [EBP + -0x30]
physicalRuntime_00488cff:
    ADD EAX,EAX
physicalRuntime_00488d01:
    ADD EAX,EAX
physicalRuntime_00488d03:
    LEA EDI,[EAX + EAX*0x1]
physicalRuntime_00488d06:
    ADD EDI,EAX
physicalRuntime_00488d08:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00488d0b:
    ADD EDI,dword ptr [EDX + 0x1e4]
physicalRuntime_00488d11:
    MOV ECX,dword ptr [EBP + -0x64]
physicalRuntime_00488d14:
    MOV EBX,dword ptr [EBP + -0x60]
physicalRuntime_00488d17:
    MOV dword ptr [EDI],ECX
physicalRuntime_00488d19:
    MOV ESI,dword ptr [EBP + -0x5c]
physicalRuntime_00488d1c:
    MOV dword ptr [EDI + 0x4],EBX
physicalRuntime_00488d1f:
    MOV dword ptr [EDI + 0x8],ESI
physicalRuntime_00488d22:
    MOV EAX,EDX
physicalRuntime_00488d24:
    MOV EDX,dword ptr [EAX + 0x1e0]
physicalRuntime_00488d2a:
    INC EDX
physicalRuntime_00488d2b:
    MOV dword ptr [EAX + 0x1e0],EDX
physicalRuntime_00488d31:
    JMP physicalRuntime_00488965
physicalRuntime_00488d36:
    JLE physicalRuntime_00488d55
physicalRuntime_00488d38:
    MOV ECX,dword ptr [EBP + -0x30]
physicalRuntime_00488d3b:
    ADD ECX,0x8
physicalRuntime_00488d3e:
    MOV EAX,0x80000001
physicalRuntime_00488d43:
    IMUL ECX
physicalRuntime_00488d45:
    ADD EDX,ECX
physicalRuntime_00488d47:
    SAR EDX,0x2
physicalRuntime_00488d4a:
    SAR ECX,0x1f
physicalRuntime_00488d4d:
    SUB EDX,ECX
physicalRuntime_00488d4f:
    ADD EDX,EDX
physicalRuntime_00488d51:
    ADD EDX,EDX
physicalRuntime_00488d53:
    ADD EDX,EDX
physicalRuntime_00488d55:
    MOV EBX,dword ptr [EBP + -0x14]
physicalRuntime_00488d58:
    MOV ECX,dword ptr [EBX + 0x1e8]
physicalRuntime_00488d5e:
    ADD EDX,EDX
physicalRuntime_00488d60:
    MOV dword ptr [EBP + -0x30],ECX
physicalRuntime_00488d63:
    ADD EDX,EDX
physicalRuntime_00488d65:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_00488d68:
    ADD EAX,EDX
physicalRuntime_00488d6a:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00488d6c:
    PUSH EAX
physicalRuntime_00488d6d:
    PUSH dword ptr [EBX + 0x1e4]
physicalRuntime_00488d73:
    CALL dword ptr [EDX + 0x20]
physicalRuntime_00488d76:
    MOV dword ptr [EBP + -0x38],EAX
physicalRuntime_00488d79:
    MOV ECX,dword ptr [EBP + -0x30]
physicalRuntime_00488d7c:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00488d7e:
    PUSH EAX
physicalRuntime_00488d7f:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_00488d82:
    MOV ECX,EAX
physicalRuntime_00488d84:
    MOV EDX,dword ptr [EBP + -0x38]
physicalRuntime_00488d87:
    TEST EDX,EDX
physicalRuntime_00488d89:
    JZ physicalRuntime_00488ddf
physicalRuntime_00488d8b:
    MOV EAX,0xaaaaaaab
physicalRuntime_00488d90:
    MUL ECX
physicalRuntime_00488d92:
    SHR EDX,0x3
physicalRuntime_00488d95:
    MOV dword ptr [EBX + 0x1dc],EDX
physicalRuntime_00488d9b:
    MOV ECX,dword ptr [EBP + -0x38]
physicalRuntime_00488d9e:
    MOV EAX,dword ptr [EBX + 0x1e0]
physicalRuntime_00488da4:
    MOV dword ptr [EBX + 0x1e4],ECX
physicalRuntime_00488daa:
    ADD EAX,EAX
physicalRuntime_00488dac:
    ADD EAX,EAX
physicalRuntime_00488dae:
    LEA EBX,[EAX + EAX*0x1]
physicalRuntime_00488db1:
    ADD EBX,EAX
physicalRuntime_00488db3:
    MOV EAX,dword ptr [EBP + -0x64]
physicalRuntime_00488db6:
    MOV EDX,dword ptr [EBP + -0x60]
physicalRuntime_00488db9:
    ADD EBX,dword ptr [EBP + -0x38]
physicalRuntime_00488dbc:
    MOV ECX,dword ptr [EBP + -0x5c]
physicalRuntime_00488dbf:
    MOV dword ptr [EBX],EAX
physicalRuntime_00488dc1:
    MOV dword ptr [EBX + 0x4],EDX
physicalRuntime_00488dc4:
    MOV dword ptr [EBX + 0x8],ECX
physicalRuntime_00488dc7:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00488dca:
    MOV EAX,dword ptr [EAX + 0x1e0]
physicalRuntime_00488dd0:
    INC EAX
physicalRuntime_00488dd1:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00488dd4:
    MOV dword ptr [EDX + 0x1e0],EAX
physicalRuntime_00488dda:
    JMP physicalRuntime_00488965
physicalRuntime_00488ddf:
    LEA ECX,[EBX + 0x1e4]
physicalRuntime_00488de5:
    LEA ESI,[EBX + 0x1e0]
physicalRuntime_00488deb:
    LEA EAX,[EBP + -0x64]
physicalRuntime_00488dee:
    MOV EDX,dword ptr [EBP + -0x34]
physicalRuntime_00488df1:
    PUSH 0x8
physicalRuntime_00488df3:
    PUSH EAX
physicalRuntime_00488df4:
    PUSH 0xc
physicalRuntime_00488df6:
    PUSH 0x1
physicalRuntime_00488df8:
    PUSH dword ptr [EBX + 0x1e0]
physicalRuntime_00488dfe:
    PUSH dword ptr [EBX + 0x1e8]
physicalRuntime_00488e04:
    PUSH ESI
physicalRuntime_00488e05:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_00488e0a:
    JMP physicalRuntime_00488965
physicalRuntime_00488e0f:
    MOV ECX,offset physicalRuntimeText009c7e20
physicalRuntime_00488e14:
    MOV EDX,0x72f
physicalRuntime_00488e19:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00488e1e:
    PUSH offset physicalRuntimeText009c7f34
physicalRuntime_00488e23:
    PUSH offset physicalRuntimeText009c7f1c
physicalRuntime_00488e28:
    PUSH 0x72f
physicalRuntime_00488e2d:
    PUSH offset physicalRuntimeText009c7e20
physicalRuntime_00488e32:
    PUSH offset physicalRuntimeText009bdd44
physicalRuntime_00488e37:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00488e3c:
    ADD ESP,0x14
physicalRuntime_00488e3f:
    JMP physicalRuntime_004885fe
physicalRuntime_00488e44:
    MOV EBX,dword ptr [EBP + -0x14]
physicalRuntime_00488e47:
    LEA ECX,[EBX + 0x1c4]
physicalRuntime_00488e4d:
    LEA ESI,[EBX + 0x1c0]
physicalRuntime_00488e53:
    PUSH 0x8
physicalRuntime_00488e55:
    MOV EAX,dword ptr [EBP + -0x38]
physicalRuntime_00488e58:
    PUSH 0x0
physicalRuntime_00488e5a:
    MOV EDX,dword ptr [EBP + -0x34]
physicalRuntime_00488e5d:
    PUSH 0x40
physicalRuntime_00488e5f:
    PUSH EAX
physicalRuntime_00488e60:
    PUSH dword ptr [EBX + 0x1c0]
physicalRuntime_00488e66:
    PUSH dword ptr [EBX + 0x1c8]
physicalRuntime_00488e6c:
    PUSH ESI
physicalRuntime_00488e6d:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_00488e72:
    JMP physicalRuntime_004885f6
physicalRuntime_00488e77:
    MOV EAX,ECX
physicalRuntime_00488e79:
    JMP physicalRuntime_004885f6
physicalRuntime_00488e7e:
    FSTP ST(0)
physicalRuntime_00488e80:
    FSTP ST(0)
physicalRuntime_00488e82:
    FSTP ST(0)
physicalRuntime_00488e84:
    FSTP ST(1)
physicalRuntime_00488e86:
    FSTP ST(1)
physicalRuntime_00488e88:
    FSTP ST(0)
physicalRuntime_00488e8a:
    MOV EAX,0xffffffff
physicalRuntime_00488e8f:
    MOV EDX,dword ptr [EBP + 0x8]
physicalRuntime_00488e92:
    CMP dword ptr [EDX + 0x8c],0x0
physicalRuntime_00488e99:
    MOV dword ptr [EBP + -0x3c],EAX
physicalRuntime_00488e9c:
    JZ physicalRuntime_00488f19
physicalRuntime_00488e9e:
    FSTP ST(0)
physicalRuntime_00488ea0:
    LEA ECX,[EBP - 0x208]
physicalRuntime_00488ea6:
    CALL physicalRuntimeDependency00797934
physicalRuntime_00488eab:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_00488eb2:
    PUSH 0x1
physicalRuntime_00488eb4:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_00488eb7:
    LEA ECX,[EBP - 0x208]
physicalRuntime_00488ebd:
    PUSH dword ptr [EAX + 0x8c]
physicalRuntime_00488ec3:
    CALL physicalRuntimeDependency00798720
physicalRuntime_00488ec8:
    PUSH offset physicalRuntimeText009c7f58
physicalRuntime_00488ecd:
    LEA ECX,[EBP - 0x208]
physicalRuntime_00488ed3:
    CALL physicalRuntimeDependency007990a8
physicalRuntime_00488ed8:
    PUSH 0x0
physicalRuntime_00488eda:
    LEA ECX,[EBP - 0x208]
physicalRuntime_00488ee0:
    PUSH offset physicalRuntimeText009c7f58
physicalRuntime_00488ee5:
    CALL physicalRuntimeDependency007991b4
physicalRuntime_00488eea:
    TEST EAX,EAX
physicalRuntime_00488eec:
    JZ physicalRuntime_00488ef8
physicalRuntime_00488eee:
    MOV ECX,EAX
physicalRuntime_00488ef0:
    CALL physicalRuntimeDependency006b7c18
physicalRuntime_00488ef5:
    MOV dword ptr [EBP + -0x3c],EAX
physicalRuntime_00488ef8:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_00488eff:
    LEA ECX,[EBP - 0x208]
physicalRuntime_00488f05:
    CALL physicalRuntimeDependency00797dc0
physicalRuntime_00488f0a:
    FLD dword ptr [physicalRuntimeConstant008fab80]
physicalRuntime_00488f10:
    FLD dword ptr [physicalRuntimeConstant008fab84]
physicalRuntime_00488f16:
    FSTP dword ptr [EBP + -0x20]
physicalRuntime_00488f19:
    FLD dword ptr [EBP - 0x88]
physicalRuntime_00488f1f:
    XOR EDX,EDX
physicalRuntime_00488f21:
    FSUB dword ptr [EBP - 0x94]
physicalRuntime_00488f27:
    FLD dword ptr [EBP - 0x84]
physicalRuntime_00488f2d:
    FSUB dword ptr [EBP - 0x90]
physicalRuntime_00488f33:
    FCOM ST(1)
physicalRuntime_00488f35:
    FNSTSW AX
physicalRuntime_00488f37:
    SAHF
physicalRuntime_00488f38:
    FLD dword ptr [EBP + -0x80]
physicalRuntime_00488f3b:
    FSUB dword ptr [EBP - 0x8c]
physicalRuntime_00488f41:
    FXCH ST(2)
physicalRuntime_00488f43:
    FSTP dword ptr [EBP - 0xc4]
physicalRuntime_00488f49:
    FSTP dword ptr [EBP - 0xc0]
physicalRuntime_00488f4f:
    FSTP dword ptr [EBP - 0xbc]
physicalRuntime_00488f55:
    JBE physicalRuntime_00488f5c
physicalRuntime_00488f57:
    MOV EDX,0x1
physicalRuntime_00488f5c:
    LEA EBX,[EDX + EDX*0x1]
physicalRuntime_00488f5f:
    ADD EBX,EBX
physicalRuntime_00488f61:
    FLD dword ptr [EBP - 0xbc]
physicalRuntime_00488f67:
    FCOMP dword ptr [EBP + EBX*0x1 - 0xc4]
physicalRuntime_00488f6e:
    FNSTSW AX
physicalRuntime_00488f70:
    SAHF
physicalRuntime_00488f71:
    JBE physicalRuntime_00488f7f
physicalRuntime_00488f73:
    MOV EDX,0x2
physicalRuntime_00488f78:
    MOV EBX,0x8
physicalRuntime_00488f7d:
    JMP physicalRuntime_00488f8a
physicalRuntime_00488f7f:
    TEST EDX,EDX
physicalRuntime_00488f81:
    JNZ physicalRuntime_00488f8a
physicalRuntime_00488f83:
    MOV EAX,0x1
physicalRuntime_00488f88:
    JMP physicalRuntime_00488f8c
physicalRuntime_00488f8a:
    XOR EAX,EAX
physicalRuntime_00488f8c:
    FLD dword ptr [EBP + EAX*0x4 - 0xc4]
physicalRuntime_00488f93:
    XOR ECX,ECX
physicalRuntime_00488f95:
    ADD EAX,EAX
physicalRuntime_00488f97:
    FMUL dword ptr [physicalRuntimeConstant008fab88]
physicalRuntime_00488f9d:
    ADD EAX,EAX
physicalRuntime_00488f9f:
    MOV dword ptr [EBP - 0xb8],ECX
physicalRuntime_00488fa5:
    MOV dword ptr [EBP - 0xb4],ECX
physicalRuntime_00488fab:
    MOV dword ptr [EBP - 0xb0],ECX
physicalRuntime_00488fb1:
    FLD dword ptr [EBP + EDX*0x4 - 0xc4]
physicalRuntime_00488fb8:
    FMUL dword ptr [physicalRuntimeConstant008fab88]
physicalRuntime_00488fbe:
    FSUB st(0), ST(1)
physicalRuntime_00488fc0:
    MOV EDX,dword ptr [EBP + 0x8]
physicalRuntime_00488fc3:
    FSTP dword ptr [EBP + EBX*0x1 - 0xb8]
physicalRuntime_00488fca:
    MOV EBX,dword ptr [EDX + 0x14]
physicalRuntime_00488fcd:
    FLD dword ptr [EBP - 0x94]
physicalRuntime_00488fd3:
    FADD dword ptr [EBP - 0x88]
physicalRuntime_00488fd9:
    FLD dword ptr [EBP - 0x90]
physicalRuntime_00488fdf:
    FADD dword ptr [EBP - 0x84]
physicalRuntime_00488fe5:
    FLD dword ptr [EBP - 0x8c]
physicalRuntime_00488feb:
    FADD dword ptr [EBP + -0x80]
physicalRuntime_00488fee:
    FXCH ST(2)
physicalRuntime_00488ff0:
    FMUL dword ptr [physicalRuntimeConstant008fab88]
physicalRuntime_00488ff6:
    FXCH ST(1)
physicalRuntime_00488ff8:
    FMUL dword ptr [physicalRuntimeConstant008fab88]
physicalRuntime_00488ffe:
    FXCH ST(2)
physicalRuntime_00489000:
    FMUL dword ptr [physicalRuntimeConstant008fab88]
physicalRuntime_00489006:
    MOV dword ptr [EBP - 0x148],EBX
physicalRuntime_0048900c:
    MOV ESI,dword ptr [EDX + 0x18]
physicalRuntime_0048900f:
    MOV dword ptr [EBP - 0x144],ESI
physicalRuntime_00489015:
    MOV EDI,dword ptr [EDX + 0x1c]
physicalRuntime_00489018:
    MOV dword ptr [EBP - 0x140],EDI
physicalRuntime_0048901e:
    MOV ECX,dword ptr [EDX + 0x20]
physicalRuntime_00489021:
    MOV dword ptr [EBP - 0x13c],ECX
physicalRuntime_00489027:
    MOV ECX,dword ptr [EDX + 0x24]
physicalRuntime_0048902a:
    MOV dword ptr [EBP - 0x138],ECX
physicalRuntime_00489030:
    MOV ECX,dword ptr [EDX + 0x28]
physicalRuntime_00489033:
    MOV dword ptr [EBP - 0x134],ECX
physicalRuntime_00489039:
    MOV ECX,dword ptr [EDX + 0x2c]
physicalRuntime_0048903c:
    MOV dword ptr [EBP - 0x130],ECX
physicalRuntime_00489042:
    MOV ECX,dword ptr [EDX + 0x30]
physicalRuntime_00489045:
    MOV dword ptr [EBP - 0x12c],ECX
physicalRuntime_0048904b:
    MOV ECX,dword ptr [EDX + 0x34]
physicalRuntime_0048904e:
    MOV dword ptr [EBP - 0x128],ECX
physicalRuntime_00489054:
    MOV ECX,dword ptr [EDX + 0x38]
physicalRuntime_00489057:
    MOV dword ptr [EBP - 0x124],ECX
physicalRuntime_0048905d:
    MOV ECX,dword ptr [EDX + 0x3c]
physicalRuntime_00489060:
    MOV dword ptr [EBP - 0x120],ECX
physicalRuntime_00489066:
    MOV EDX,dword ptr [EDX + 0x40]
physicalRuntime_00489069:
    MOV dword ptr [EBP - 0x11c],EDX
physicalRuntime_0048906f:
    FXCH ST(4)
physicalRuntime_00489071:
    FST dword ptr [EBP - 0xf4]
physicalRuntime_00489077:
    MOV EDX,dword ptr [EBP - 0xf4]
physicalRuntime_0048907d:
    FST dword ptr [EBP - 0xf0]
physicalRuntime_00489083:
    FSTP dword ptr [EBP - 0xec]
physicalRuntime_00489089:
    MOV dword ptr [EBP - 0x160],EDX
physicalRuntime_0048908f:
    MOV EDX,dword ptr [EBP - 0xf0]
physicalRuntime_00489095:
    MOV dword ptr [EBP - 0x15c],EDX
physicalRuntime_0048909b:
    MOV EDX,dword ptr [EBP - 0xec]
physicalRuntime_004890a1:
    MOV dword ptr [EBP - 0x158],EDX
physicalRuntime_004890a7:
    FLD dword ptr [EBP + -0x20]
physicalRuntime_004890aa:
    FST dword ptr [EBP - 0x100]
physicalRuntime_004890b0:
    MOV EDX,dword ptr [EBP - 0x100]
physicalRuntime_004890b6:
    FST dword ptr [EBP - 0xfc]
physicalRuntime_004890bc:
    FSTP dword ptr [EBP - 0xf8]
physicalRuntime_004890c2:
    MOV dword ptr [EBP - 0x154],EDX
physicalRuntime_004890c8:
    MOV EDX,dword ptr [EBP - 0xfc]
physicalRuntime_004890ce:
    MOV dword ptr [EBP - 0x150],EDX
physicalRuntime_004890d4:
    MOV EDX,dword ptr [EBP - 0xf8]
physicalRuntime_004890da:
    MOV dword ptr [EBP - 0x14c],EDX
physicalRuntime_004890e0:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_004890e3:
    ADD EDX,EAX
physicalRuntime_004890e5:
    FLD dword ptr [EBP - 0xb8]
physicalRuntime_004890eb:
    FSUBR st(0), ST(1)
physicalRuntime_004890ed:
    FLD dword ptr [EBP - 0xb4]
physicalRuntime_004890f3:
    FSUBR st(0), ST(3)
physicalRuntime_004890f5:
    FLD dword ptr [EBP - 0xb0]
physicalRuntime_004890fb:
    FSUBR st(0), ST(6)
physicalRuntime_004890fd:
    FXCH ST(2)
physicalRuntime_004890ff:
    FST dword ptr [EBP - 0xa0]
physicalRuntime_00489105:
    FXCH ST(1)
physicalRuntime_00489107:
    FST dword ptr [EBP - 0x9c]
physicalRuntime_0048910d:
    FXCH ST(2)
physicalRuntime_0048910f:
    FST dword ptr [EBP - 0x98]
physicalRuntime_00489115:
    FLD dword ptr [EBP - 0x148]
physicalRuntime_0048911b:
    FMULP ST(2), ST(0)
physicalRuntime_0048911d:
    FXCH ST(1)
physicalRuntime_0048911f:
    FADD dword ptr [EBP - 0x124]
physicalRuntime_00489125:
    FLD dword ptr [EBP - 0x13c]
physicalRuntime_0048912b:
    FMULP ST(3), ST(0)
physicalRuntime_0048912d:
    FADDP ST(2), ST(0)
physicalRuntime_0048912f:
    FLD dword ptr [EBP - 0x130]
physicalRuntime_00489135:
    FMULP ST(1), ST(0)
physicalRuntime_00489137:
    FADDP ST(1), ST(0)
physicalRuntime_00489139:
    FSTP dword ptr [EBP - 0x10c]
physicalRuntime_0048913f:
    FLD dword ptr [EBP - 0x144]
physicalRuntime_00489145:
    FMUL dword ptr [EBP - 0xa0]
physicalRuntime_0048914b:
    FADD dword ptr [EBP - 0x120]
physicalRuntime_00489151:
    FLD dword ptr [EBP - 0x138]
physicalRuntime_00489157:
    FMUL dword ptr [EBP - 0x9c]
physicalRuntime_0048915d:
    FADDP ST(1), ST(0)
physicalRuntime_0048915f:
    FLD dword ptr [EBP - 0x12c]
physicalRuntime_00489165:
    FMUL dword ptr [EBP - 0x98]
physicalRuntime_0048916b:
    FADDP ST(1), ST(0)
physicalRuntime_0048916d:
    FSTP dword ptr [EBP - 0x108]
physicalRuntime_00489173:
    FLD dword ptr [EBP - 0x140]
physicalRuntime_00489179:
    FMUL dword ptr [EBP - 0xa0]
physicalRuntime_0048917f:
    FADD dword ptr [EBP - 0x11c]
physicalRuntime_00489185:
    FLD dword ptr [EBP - 0x134]
physicalRuntime_0048918b:
    FMUL dword ptr [EBP - 0x9c]
physicalRuntime_00489191:
    FADDP ST(1), ST(0)
physicalRuntime_00489193:
    FLD dword ptr [EBP - 0x128]
physicalRuntime_00489199:
    FMUL dword ptr [EBP - 0x98]
physicalRuntime_0048919f:
    FADDP ST(1), ST(0)
physicalRuntime_004891a1:
    FSTP dword ptr [EBP - 0x104]
physicalRuntime_004891a7:
    FLD dword ptr [EBP - 0xb8]
physicalRuntime_004891ad:
    FADDP ST(1), ST(0)
physicalRuntime_004891af:
    FLD dword ptr [EBP - 0xb4]
physicalRuntime_004891b5:
    FADDP ST(2), ST(0)
physicalRuntime_004891b7:
    FLD dword ptr [EBP - 0xb0]
physicalRuntime_004891bd:
    FADDP ST(4), ST(0)
physicalRuntime_004891bf:
    FST dword ptr [EBP - 0xac]
physicalRuntime_004891c5:
    FXCH ST(1)
physicalRuntime_004891c7:
    FST dword ptr [EBP - 0xa8]
physicalRuntime_004891cd:
    FXCH ST(3)
physicalRuntime_004891cf:
    FST dword ptr [EBP - 0xa4]
physicalRuntime_004891d5:
    FLD dword ptr [EBP - 0x148]
physicalRuntime_004891db:
    FMULP ST(2), ST(0)
physicalRuntime_004891dd:
    FXCH ST(1)
physicalRuntime_004891df:
    FADD dword ptr [EBP - 0x124]
physicalRuntime_004891e5:
    FLD dword ptr [EBP - 0x13c]
physicalRuntime_004891eb:
    FMULP ST(4), ST(0)
physicalRuntime_004891ed:
    FADDP ST(3), ST(0)
physicalRuntime_004891ef:
    FLD dword ptr [EBP - 0x130]
physicalRuntime_004891f5:
    FMULP ST(1), ST(0)
physicalRuntime_004891f7:
    FADDP ST(2), ST(0)
physicalRuntime_004891f9:
    FXCH ST(1)
physicalRuntime_004891fb:
    FSTP dword ptr [EBP - 0x118]
physicalRuntime_00489201:
    FLD dword ptr [EBP - 0x144]
physicalRuntime_00489207:
    FMUL dword ptr [EBP - 0xac]
physicalRuntime_0048920d:
    FADD dword ptr [EBP - 0x120]
physicalRuntime_00489213:
    FLD dword ptr [EBP - 0x138]
physicalRuntime_00489219:
    FMUL dword ptr [EBP - 0xa8]
physicalRuntime_0048921f:
    FADDP ST(1), ST(0)
physicalRuntime_00489221:
    FLD dword ptr [EBP - 0x12c]
physicalRuntime_00489227:
    FMUL dword ptr [EBP - 0xa4]
physicalRuntime_0048922d:
    FADDP ST(1), ST(0)
physicalRuntime_0048922f:
    FSTP dword ptr [EBP - 0x114]
physicalRuntime_00489235:
    FLD dword ptr [EBP - 0x140]
physicalRuntime_0048923b:
    FMUL dword ptr [EBP - 0xac]
physicalRuntime_00489241:
    FADD dword ptr [EBP - 0x11c]
physicalRuntime_00489247:
    FLD dword ptr [EBP - 0x134]
physicalRuntime_0048924d:
    FMUL dword ptr [EBP - 0xa8]
physicalRuntime_00489253:
    FADDP ST(1), ST(0)
physicalRuntime_00489255:
    FLD dword ptr [EBP - 0x128]
physicalRuntime_0048925b:
    FMUL dword ptr [EBP - 0xa4]
physicalRuntime_00489261:
    FADDP ST(1), ST(0)
physicalRuntime_00489263:
    FSTP dword ptr [EBP - 0x110]
physicalRuntime_00489269:
    MOV EAX,dword ptr [EBP - 0x10c]
physicalRuntime_0048926f:
    FLD dword ptr [EBP + EDX*0x1 - 0x148]
physicalRuntime_00489276:
    FMUL st(0), ST(0)
physicalRuntime_00489278:
    FLD dword ptr [EBP + EDX*0x1 - 0x144]
physicalRuntime_0048927f:
    FMUL st(0), ST(0)
physicalRuntime_00489281:
    FADDP ST(1), ST(0)
physicalRuntime_00489283:
    FLD dword ptr [EBP + EDX*0x1 - 0x140]
physicalRuntime_0048928a:
    FMUL st(0), ST(0)
physicalRuntime_0048928c:
    FADDP ST(1), ST(0)
physicalRuntime_0048928e:
    FSQRT
physicalRuntime_00489290:
    FMULP ST(1), ST(0)
physicalRuntime_00489292:
    FLD dword ptr [EBP - 0x10c]
physicalRuntime_00489298:
    FST dword ptr [EBP + -0x2c]
physicalRuntime_0048929b:
    MOV dword ptr [EBP - 0x1e0],EAX
physicalRuntime_004892a1:
    MOV EAX,dword ptr [EBP - 0x108]
physicalRuntime_004892a7:
    FLD dword ptr [EBP - 0x108]
physicalRuntime_004892ad:
    FST dword ptr [EBP + -0x28]
physicalRuntime_004892b0:
    MOV dword ptr [EBP - 0x1dc],EAX
physicalRuntime_004892b6:
    MOV EAX,dword ptr [EBP - 0x104]
physicalRuntime_004892bc:
    FLD dword ptr [EBP - 0x104]
physicalRuntime_004892c2:
    MOV dword ptr [EBP - 0x1d8],EAX
physicalRuntime_004892c8:
    FLD dword ptr [EBP - 0x118]
physicalRuntime_004892ce:
    MOV EAX,dword ptr [EBP - 0x118]
physicalRuntime_004892d4:
    FLD ST(0)
physicalRuntime_004892d6:
    MOV dword ptr [EBP - 0x1d4],EAX
physicalRuntime_004892dc:
    MOV EAX,dword ptr [EBP - 0x114]
physicalRuntime_004892e2:
    FSUBRP ST(4), ST(0)
physicalRuntime_004892e4:
    FLD dword ptr [EBP - 0x114]
physicalRuntime_004892ea:
    FST dword ptr [EBP + -0x20]
physicalRuntime_004892ed:
    MOV dword ptr [EBP - 0x1d0],EAX
physicalRuntime_004892f3:
    MOV EAX,dword ptr [EBP - 0x110]
physicalRuntime_004892f9:
    FLD dword ptr [EBP - 0x110]
physicalRuntime_004892ff:
    FXCH ST(4)
physicalRuntime_00489301:
    FSUBP ST(1), ST(0)
physicalRuntime_00489303:
    FLD ST(4)
physicalRuntime_00489305:
    FXCH ST(4)
physicalRuntime_00489307:
    FST dword ptr [EBP + -0x24]
physicalRuntime_0048930a:
    FSUB st(0), ST(3)
physicalRuntime_0048930c:
    MOV dword ptr [EBP - 0x1cc],EAX
physicalRuntime_00489312:
    FXCH ST(4)
physicalRuntime_00489314:
    FMUL st(0), ST(0)
physicalRuntime_00489316:
    FXCH ST(6)
physicalRuntime_00489318:
    FST dword ptr [EBP - 0x180]
physicalRuntime_0048931e:
    FMUL st(0), ST(0)
physicalRuntime_00489320:
    FSTP dword ptr [EBP - 0x17c]
physicalRuntime_00489326:
    FLD ST(0)
physicalRuntime_00489328:
    FMUL st(0), ST(0)
physicalRuntime_0048932a:
    FADDP ST(6), ST(0)
physicalRuntime_0048932c:
    FLD ST(3)
physicalRuntime_0048932e:
    FMUL st(0), ST(0)
physicalRuntime_00489330:
    FADDP ST(6), ST(0)
physicalRuntime_00489332:
    FLD dword ptr [physicalRuntimeConstant008fab90]
physicalRuntime_00489338:
    FCOM ST(6)
physicalRuntime_0048933a:
    FNSTSW AX
physicalRuntime_0048933c:
    SAHF
physicalRuntime_0048933d:
    JBE physicalRuntime_00489341
physicalRuntime_0048933f:
    FST ST(6)
physicalRuntime_00489341:
    FSTP ST(0)
physicalRuntime_00489343:
    FXCH ST(5)
physicalRuntime_00489345:
    FST dword ptr [EBP - 0x174]
physicalRuntime_0048934b:
    FSQRT
physicalRuntime_0048934d:
    FST dword ptr [EBP - 0x178]
physicalRuntime_00489353:
    FLD dword ptr [physicalRuntimeConstant008fab8c]
physicalRuntime_00489359:
    FCOM ST(1)
physicalRuntime_0048935b:
    FNSTSW AX
physicalRuntime_0048935d:
    SAHF
physicalRuntime_0048935e:
    JZ physicalRuntime_0048981d
physicalRuntime_00489364:
    FSTP ST(0)
physicalRuntime_00489366:
    FDIV ST(4), ST(0)
physicalRuntime_00489368:
    FDIV ST(5), ST(0)
physicalRuntime_0048936a:
    FXCH ST(4)
physicalRuntime_0048936c:
    FST dword ptr [EBP - 0x1c8]
physicalRuntime_00489372:
    FXCH ST(4)
physicalRuntime_00489374:
    FDIVP ST(3), ST(0)
physicalRuntime_00489376:
    FXCH ST(4)
physicalRuntime_00489378:
    FST dword ptr [EBP - 0x1c4]
physicalRuntime_0048937e:
    FXCH ST(2)
physicalRuntime_00489380:
    FST dword ptr [EBP - 0x1c0]
physicalRuntime_00489386:
    FXCH ST(3)
physicalRuntime_00489388:
    FXCH ST(1)
physicalRuntime_0048938a:
    FXCH ST(2)
physicalRuntime_0048938c:
    FLD ST(1)
physicalRuntime_0048938e:
    FCHS
physicalRuntime_00489390:
    FLD ST(1)
physicalRuntime_00489392:
    FCHS
physicalRuntime_00489394:
    FLD ST(5)
physicalRuntime_00489396:
    FCHS
physicalRuntime_00489398:
    FXCH ST(2)
physicalRuntime_0048939a:
    FMUL dword ptr [EBP + -0x2c]
physicalRuntime_0048939d:
    FXCH ST(5)
physicalRuntime_0048939f:
    FMULP ST(2), ST(0)
physicalRuntime_004893a1:
    FXCH ST(6)
physicalRuntime_004893a3:
    FMULP ST(3), ST(0)
physicalRuntime_004893a5:
    FXCH ST(5)
physicalRuntime_004893a7:
    FMUL dword ptr [EBP + -0x28]
physicalRuntime_004893aa:
    FADDP ST(3), ST(0)
physicalRuntime_004893ac:
    FXCH ST(4)
physicalRuntime_004893ae:
    FADDP ST(2), ST(0)
physicalRuntime_004893b0:
    FXCH ST(1)
physicalRuntime_004893b2:
    FSTP dword ptr [EBP - 0x170]
physicalRuntime_004893b8:
    MOV EAX,dword ptr [EBP + -0x3c]
physicalRuntime_004893bb:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_004893be:
    FXCH ST(2)
physicalRuntime_004893c0:
    FMUL dword ptr [EBP + -0x20]
physicalRuntime_004893c3:
    FADDP ST(2), ST(0)
physicalRuntime_004893c5:
    MOV EDI,dword ptr [ECX]
physicalRuntime_004893c7:
    FMUL dword ptr [EBP + -0x24]
physicalRuntime_004893ca:
    FADDP ST(1), ST(0)
physicalRuntime_004893cc:
    LEA EBX,[EBP - 0xd0]
physicalRuntime_004893d2:
    FSTP dword ptr [EBP - 0x16c]
physicalRuntime_004893d8:
    LEA EDX,[EBP - 0xc8]
physicalRuntime_004893de:
    MOV ESI,dword ptr [EBP + 0x8]
physicalRuntime_004893e1:
    MOV dword ptr [EBP - 0xd0],EAX
physicalRuntime_004893e7:
    PUSH EDX
physicalRuntime_004893e8:
    PUSH EBX
physicalRuntime_004893e9:
    PUSH dword ptr [ESI + 0x88]
physicalRuntime_004893ef:
    CALL dword ptr [EDI + 0x48]
physicalRuntime_004893f2:
    PUSH 0x40
physicalRuntime_004893f4:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_004893f7:
    PUSH dword ptr [EAX + 0x88]
physicalRuntime_004893fd:
    CALL physicalRuntimeDependency007be910
physicalRuntime_00489402:
    ADD ESP,0x8
physicalRuntime_00489405:
    TEST EAX,EAX
physicalRuntime_00489407:
    JZ physicalRuntime_0048980c
physicalRuntime_0048940d:
    MOV ECX,0x1
physicalRuntime_00489412:
    XOR EBX,EBX
physicalRuntime_00489414:
    INC EAX
physicalRuntime_00489415:
    MOV byte ptr [EBP - 0xcc],0x0
physicalRuntime_0048941c:
    MOVZX EDX,byte ptr [EAX]
physicalRuntime_0048941f:
    CMP EDX,0x30
physicalRuntime_00489422:
    JZ physicalRuntime_00489429
physicalRuntime_00489424:
    CMP EDX,0x31
physicalRuntime_00489427:
    JNZ physicalRuntime_00489441
physicalRuntime_00489429:
    CMP EDX,0x31
physicalRuntime_0048942c:
    JNZ physicalRuntime_00489439
physicalRuntime_0048942e:
    OR EBX,ECX
physicalRuntime_00489430:
    MOVZX EBX,BL
physicalRuntime_00489433:
    MOV byte ptr [EBP - 0xcc],BL
physicalRuntime_00489439:
    ADD ECX,ECX
physicalRuntime_0048943b:
    INC EAX
physicalRuntime_0048943c:
    CMP ECX,0x8
physicalRuntime_0048943f:
    JL physicalRuntime_0048941c
physicalRuntime_00489441:
    TEST EBX,EBX
physicalRuntime_00489443:
    JNZ physicalRuntime_00489489
physicalRuntime_00489445:
    MOV ECX,dword ptr [EBP + -0x34]
physicalRuntime_00489448:
    MOV EDX,dword ptr [EBP + -0x30]
physicalRuntime_0048944b:
    FLD dword ptr [EDX + ECX*0x8 + 0x160]
physicalRuntime_00489452:
    FCOMP qword ptr [physicalRuntimeConstant008fa9e8]
physicalRuntime_00489458:
    FNSTSW AX
physicalRuntime_0048945a:
    SAHF
physicalRuntime_0048945b:
    JNZ physicalRuntime_00489718
physicalRuntime_00489461:
    MOV EAX,dword ptr [EBP + -0x38]
physicalRuntime_00489464:
    LEA EDI,[EAX + EDX*0x1 + 0x100]
physicalRuntime_0048946b:
    LEA ESI,[EBP - 0x1e0]
physicalRuntime_00489471:
    MOV ECX,0x98
physicalRuntime_00489476:
    MOV EAX,ECX
physicalRuntime_00489478:
    SHR ECX,0x2
physicalRuntime_0048947b:
    rep movsd
physicalRuntime_0048947d:
    MOV ECX,EAX
physicalRuntime_0048947f:
    AND ECX,0x3
physicalRuntime_00489482:
    rep movsb
physicalRuntime_00489484:
    JMP physicalRuntime_00489718
physicalRuntime_00489489:
    MOV EBX,dword ptr [EBP + -0x38]
physicalRuntime_0048948c:
    MOV EAX,dword ptr [EBP + -0x30]
physicalRuntime_0048948f:
    LEA ESI,[EBX + EAX*0x1 + 0x88]
physicalRuntime_00489496:
    MOV dword ptr [EBP + -0x40],ESI
physicalRuntime_00489499:
    MOV EDX,dword ptr [EBP + -0x34]
physicalRuntime_0048949c:
    MOV EBX,dword ptr [EAX + EDX*0x8 + 0x8c]
physicalRuntime_004894a3:
    LEA ESI,[EBX + 0x1]
physicalRuntime_004894a6:
    MOV EAX,dword ptr [EAX + EDX*0x8 + 0x88]
physicalRuntime_004894ad:
    CMP ESI,EAX
physicalRuntime_004894af:
    JG physicalRuntime_004894f9
physicalRuntime_004894b1:
    LEA ESI,[EBX + EBX*0x4]
physicalRuntime_004894b4:
    ADD ESI,ESI
physicalRuntime_004894b6:
    ADD ESI,ESI
physicalRuntime_004894b8:
    SUB ESI,EBX
physicalRuntime_004894ba:
    ADD ESI,ESI
physicalRuntime_004894bc:
    ADD ESI,ESI
physicalRuntime_004894be:
    ADD ESI,ESI
physicalRuntime_004894c0:
    MOV EAX,dword ptr [EBP + -0x30]
physicalRuntime_004894c3:
    ADD ESI,dword ptr [EAX + EDX*0x8 + 0x90]
physicalRuntime_004894ca:
    LEA ECX,[EBP - 0x1e0]
physicalRuntime_004894d0:
    PUSH 0x98
physicalRuntime_004894d5:
    PUSH ECX
physicalRuntime_004894d6:
    PUSH ESI
physicalRuntime_004894d7:
    CALL physicalRuntimeDependency007bde60
physicalRuntime_004894dc:
    ADD ESP,0xc
physicalRuntime_004894df:
    MOV EDX,dword ptr [EBP + -0x34]
physicalRuntime_004894e2:
    MOV EAX,dword ptr [EBP + -0x30]
physicalRuntime_004894e5:
    MOV ESI,dword ptr [EAX + EDX*0x8 + 0x8c]
physicalRuntime_004894ec:
    INC ESI
physicalRuntime_004894ed:
    MOV dword ptr [EAX + EDX*0x8 + 0x8c],ESI
physicalRuntime_004894f4:
    JMP physicalRuntime_004895c5
physicalRuntime_004894f9:
    JLE physicalRuntime_00489516
physicalRuntime_004894fb:
    ADD ESI,0x7
physicalRuntime_004894fe:
    MOV EAX,0x80000001
physicalRuntime_00489503:
    IMUL ESI
physicalRuntime_00489505:
    ADD EDX,ESI
physicalRuntime_00489507:
    SAR EDX,0x2
physicalRuntime_0048950a:
    SAR ESI,0x1f
physicalRuntime_0048950d:
    SUB EDX,ESI
physicalRuntime_0048950f:
    ADD EDX,EDX
physicalRuntime_00489511:
    ADD EDX,EDX
physicalRuntime_00489513:
    LEA ESI,[EDX + EDX*0x1]
physicalRuntime_00489516:
    MOV EDI,dword ptr [EBP + -0x34]
physicalRuntime_00489519:
    MOV EDX,dword ptr [EBP + -0x30]
physicalRuntime_0048951c:
    MOV EBX,dword ptr [EDX + EDI*0x8 + 0x94]
physicalRuntime_00489523:
    LEA EAX,[ESI + ESI*0x4]
physicalRuntime_00489526:
    ADD EAX,EAX
physicalRuntime_00489528:
    ADD EAX,EAX
physicalRuntime_0048952a:
    SUB EAX,ESI
physicalRuntime_0048952c:
    ADD EAX,EAX
physicalRuntime_0048952e:
    ADD EAX,EAX
physicalRuntime_00489530:
    ADD EAX,EAX
physicalRuntime_00489532:
    MOV ESI,dword ptr [EBX]
physicalRuntime_00489534:
    MOV ECX,EBX
physicalRuntime_00489536:
    PUSH EAX
physicalRuntime_00489537:
    PUSH dword ptr [EDX + EDI*0x8 + 0x90]
physicalRuntime_0048953e:
    CALL dword ptr [ESI + 0x20]
physicalRuntime_00489541:
    MOV dword ptr [EBP + -0x3c],EAX
physicalRuntime_00489544:
    MOV EDX,dword ptr [EBX]
physicalRuntime_00489546:
    MOV ECX,EBX
physicalRuntime_00489548:
    PUSH EAX
physicalRuntime_00489549:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_0048954c:
    MOV ECX,EAX
physicalRuntime_0048954e:
    MOV EDX,dword ptr [EBP + -0x3c]
physicalRuntime_00489551:
    TEST EDX,EDX
physicalRuntime_00489553:
    JZ physicalRuntime_004897d2
physicalRuntime_00489559:
    SHR ECX,0x3
physicalRuntime_0048955c:
    MOV EAX,0x1af286bd
physicalRuntime_00489561:
    MOV ESI,EDI
physicalRuntime_00489563:
    MUL ECX
physicalRuntime_00489565:
    SHR EDX,0x1
physicalRuntime_00489567:
    MOV EBX,dword ptr [EBP + -0x30]
physicalRuntime_0048956a:
    MOV ECX,dword ptr [EBP + -0x3c]
physicalRuntime_0048956d:
    MOV EAX,dword ptr [EBX + ESI*0x8 + 0x8c]
physicalRuntime_00489574:
    MOV dword ptr [EBX + ESI*0x8 + 0x88],EDX
physicalRuntime_0048957b:
    MOV dword ptr [EBX + ESI*0x8 + 0x90],ECX
physicalRuntime_00489582:
    MOV EBX,EAX
physicalRuntime_00489584:
    LEA EDX,[EAX + EAX*0x4]
physicalRuntime_00489587:
    ADD EDX,EDX
physicalRuntime_00489589:
    ADD EDX,EDX
physicalRuntime_0048958b:
    SUB EDX,EAX
physicalRuntime_0048958d:
    ADD EDX,EDX
physicalRuntime_0048958f:
    ADD EDX,EDX
physicalRuntime_00489591:
    ADD EDX,EDX
physicalRuntime_00489593:
    LEA EAX,[EBP - 0x1e0]
physicalRuntime_00489599:
    ADD EDX,dword ptr [EBP + -0x3c]
physicalRuntime_0048959c:
    PUSH 0x98
physicalRuntime_004895a1:
    PUSH EAX
physicalRuntime_004895a2:
    PUSH EDX
physicalRuntime_004895a3:
    CALL physicalRuntimeDependency007bde60
physicalRuntime_004895a8:
    ADD ESP,0xc
physicalRuntime_004895ab:
    MOV EDX,dword ptr [EBP + -0x34]
physicalRuntime_004895ae:
    MOV EAX,dword ptr [EBP + -0x30]
physicalRuntime_004895b1:
    MOV EAX,dword ptr [EAX + EDX*0x8 + 0x8c]
physicalRuntime_004895b8:
    INC EAX
physicalRuntime_004895b9:
    MOV ECX,EDX
physicalRuntime_004895bb:
    MOV EDX,dword ptr [EBP + -0x30]
physicalRuntime_004895be:
    MOV dword ptr [EDX + ECX*0x8 + 0x8c],EAX
physicalRuntime_004895c5:
    TEST EBX,EBX
physicalRuntime_004895c7:
    JL physicalRuntime_0048979d
physicalRuntime_004895cd:
    MOV ESI,dword ptr [EBP + -0x38]
physicalRuntime_004895d0:
    MOV ECX,dword ptr [EBP + -0x30]
physicalRuntime_004895d3:
    LEA EAX,[ESI + ECX*0x1 + 0x98]
physicalRuntime_004895da:
    MOV dword ptr [EBP + -0x40],EAX
physicalRuntime_004895dd:
    MOV EBX,dword ptr [EBP + -0x34]
physicalRuntime_004895e0:
    MOV EDX,dword ptr [ECX + EBX*0x8 + 0x9c]
physicalRuntime_004895e7:
    MOV dword ptr [EBP + -0x38],EDX
physicalRuntime_004895ea:
    LEA ESI,[EDX + 0x1]
physicalRuntime_004895ed:
    MOV EAX,dword ptr [ECX + EBX*0x8 + 0x98]
physicalRuntime_004895f4:
    CMP ESI,EAX
physicalRuntime_004895f6:
    JG physicalRuntime_00489640
physicalRuntime_004895f8:
    LEA ECX,[EDX + EDX*0x1]
physicalRuntime_004895fb:
    ADD ECX,ECX
physicalRuntime_004895fd:
    LEA EAX,[ECX + ECX*0x1]
physicalRuntime_00489600:
    ADD EAX,ECX
physicalRuntime_00489602:
    MOV ESI,EBX
physicalRuntime_00489604:
    MOV EBX,dword ptr [EBP + -0x30]
physicalRuntime_00489607:
    ADD EAX,dword ptr [EBX + ESI*0x8 + 0xa0]
physicalRuntime_0048960e:
    MOV EDI,dword ptr [EBP - 0xd0]
physicalRuntime_00489614:
    MOV EDX,dword ptr [EBP - 0xcc]
physicalRuntime_0048961a:
    MOV dword ptr [EAX],EDI
physicalRuntime_0048961c:
    MOV dword ptr [EAX + 0x4],EDX
physicalRuntime_0048961f:
    MOV EDX,dword ptr [EBP - 0xc8]
physicalRuntime_00489625:
    MOV dword ptr [EAX + 0x8],EDX
physicalRuntime_00489628:
    MOV EDX,ESI
physicalRuntime_0048962a:
    MOV EAX,EBX
physicalRuntime_0048962c:
    MOV ESI,dword ptr [EAX + EDX*0x8 + 0x9c]
physicalRuntime_00489633:
    INC ESI
physicalRuntime_00489634:
    MOV dword ptr [EAX + EDX*0x8 + 0x9c],ESI
physicalRuntime_0048963b:
    JMP physicalRuntime_00489701
physicalRuntime_00489640:
    JLE physicalRuntime_0048965d
physicalRuntime_00489642:
    ADD ESI,0x7
physicalRuntime_00489645:
    MOV EAX,0x80000001
physicalRuntime_0048964a:
    IMUL ESI
physicalRuntime_0048964c:
    ADD EDX,ESI
physicalRuntime_0048964e:
    SAR EDX,0x2
physicalRuntime_00489651:
    SAR ESI,0x1f
physicalRuntime_00489654:
    SUB EDX,ESI
physicalRuntime_00489656:
    ADD EDX,EDX
physicalRuntime_00489658:
    ADD EDX,EDX
physicalRuntime_0048965a:
    LEA ESI,[EDX + EDX*0x1]
physicalRuntime_0048965d:
    MOV EDI,EBX
physicalRuntime_0048965f:
    MOV EDX,ECX
physicalRuntime_00489661:
    MOV EBX,dword ptr [EDX + EDI*0x8 + 0xa4]
physicalRuntime_00489668:
    ADD ESI,ESI
physicalRuntime_0048966a:
    ADD ESI,ESI
physicalRuntime_0048966c:
    LEA EAX,[ESI + ESI*0x1]
physicalRuntime_0048966f:
    ADD EAX,ESI
physicalRuntime_00489671:
    MOV ESI,dword ptr [EBX]
physicalRuntime_00489673:
    MOV ECX,EBX
physicalRuntime_00489675:
    PUSH EAX
physicalRuntime_00489676:
    PUSH dword ptr [EDX + EDI*0x8 + 0xa0]
physicalRuntime_0048967d:
    CALL dword ptr [ESI + 0x20]
physicalRuntime_00489680:
    MOV dword ptr [EBP + -0x3c],EAX
physicalRuntime_00489683:
    MOV EDX,dword ptr [EBX]
physicalRuntime_00489685:
    MOV ECX,EBX
physicalRuntime_00489687:
    PUSH EAX
physicalRuntime_00489688:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_0048968b:
    MOV ECX,EAX
physicalRuntime_0048968d:
    MOV EDX,dword ptr [EBP + -0x3c]
physicalRuntime_00489690:
    TEST EDX,EDX
physicalRuntime_00489692:
    JZ physicalRuntime_00489765
physicalRuntime_00489698:
    MOV EAX,0xaaaaaaab
physicalRuntime_0048969d:
    MOV ESI,EDI
physicalRuntime_0048969f:
    MOV EBX,dword ptr [EBP + -0x30]
physicalRuntime_004896a2:
    MUL ECX
physicalRuntime_004896a4:
    SHR EDX,0x3
physicalRuntime_004896a7:
    MOV dword ptr [EBX + ESI*0x8 + 0x98],EDX
physicalRuntime_004896ae:
    MOV ECX,dword ptr [EBP + -0x3c]
physicalRuntime_004896b1:
    MOV EAX,dword ptr [EBX + ESI*0x8 + 0x9c]
physicalRuntime_004896b8:
    MOV dword ptr [EBX + ESI*0x8 + 0xa0],ECX
physicalRuntime_004896bf:
    MOV dword ptr [EBP + -0x38],EAX
physicalRuntime_004896c2:
    ADD EAX,EAX
physicalRuntime_004896c4:
    ADD EAX,EAX
physicalRuntime_004896c6:
    LEA EBX,[EAX + EAX*0x1]
physicalRuntime_004896c9:
    ADD EBX,EAX
physicalRuntime_004896cb:
    MOV EAX,dword ptr [EBP - 0xd0]
physicalRuntime_004896d1:
    MOV EDX,dword ptr [EBP - 0xcc]
physicalRuntime_004896d7:
    ADD EBX,dword ptr [EBP + -0x3c]
physicalRuntime_004896da:
    MOV ECX,dword ptr [EBP - 0xc8]
physicalRuntime_004896e0:
    MOV dword ptr [EBX],EAX
physicalRuntime_004896e2:
    MOV dword ptr [EBX + 0x4],EDX
physicalRuntime_004896e5:
    MOV dword ptr [EBX + 0x8],ECX
physicalRuntime_004896e8:
    MOV EDX,ESI
physicalRuntime_004896ea:
    MOV EAX,dword ptr [EBP + -0x30]
physicalRuntime_004896ed:
    MOV EAX,dword ptr [EAX + EDX*0x8 + 0x9c]
physicalRuntime_004896f4:
    INC EAX
physicalRuntime_004896f5:
    MOV ECX,EDX
physicalRuntime_004896f7:
    MOV EDX,dword ptr [EBP + -0x30]
physicalRuntime_004896fa:
    MOV dword ptr [EDX + ECX*0x8 + 0x9c],EAX
physicalRuntime_00489701:
    MOV EAX,dword ptr [EBP + -0x38]
physicalRuntime_00489704:
    TEST EAX,EAX
physicalRuntime_00489706:
    JL physicalRuntime_00489733
physicalRuntime_00489708:
    MOVZX EAX,byte ptr [EBP - 0xcc]
physicalRuntime_0048970f:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_00489712:
    OR dword ptr [EDX + 0x10c],EAX
physicalRuntime_00489718:
    MOVZX EAX,byte ptr [EBP + 0xc]
physicalRuntime_0048971c:
    TEST EAX,EAX
physicalRuntime_0048971e:
    JZ physicalRuntime_00488873
physicalRuntime_00489724:
    PUSH 0x0
physicalRuntime_00489726:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_00489729:
    CALL Native006d8b88
physicalRuntime_0048972e:
    JMP physicalRuntime_00488873
physicalRuntime_00489733:
    MOV ECX,offset physicalRuntimeText009c7e20
physicalRuntime_00489738:
    MOV EDX,0x798
physicalRuntime_0048973d:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00489742:
    PUSH offset physicalRuntimeText009c7f80
physicalRuntime_00489747:
    PUSH offset physicalRuntimeText009c7f1c
physicalRuntime_0048974c:
    PUSH 0x798
physicalRuntime_00489751:
    PUSH offset physicalRuntimeText009c7e20
physicalRuntime_00489756:
    PUSH offset physicalRuntimeText009bdd44
physicalRuntime_0048975b:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00489760:
    ADD ESP,0x14
physicalRuntime_00489763:
    JMP physicalRuntime_00489708
physicalRuntime_00489765:
    MOV EDX,dword ptr [EBP + -0x40]
physicalRuntime_00489768:
    LEA ECX,[EDX + 0x8]
physicalRuntime_0048976b:
    LEA EDI,[EDX + 0x4]
physicalRuntime_0048976e:
    LEA EAX,[EBP - 0xd0]
physicalRuntime_00489774:
    MOV ESI,dword ptr [EBP + -0x34]
physicalRuntime_00489777:
    MOV EBX,dword ptr [EBP + -0x30]
physicalRuntime_0048977a:
    PUSH 0x8
physicalRuntime_0048977c:
    PUSH EAX
physicalRuntime_0048977d:
    PUSH 0xc
physicalRuntime_0048977f:
    PUSH 0x1
physicalRuntime_00489781:
    PUSH dword ptr [EBX + ESI*0x8 + 0x9c]
physicalRuntime_00489788:
    PUSH dword ptr [EBX + ESI*0x8 + 0xa4]
physicalRuntime_0048978f:
    PUSH EDI
physicalRuntime_00489790:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_00489795:
    MOV dword ptr [EBP + -0x38],EAX
physicalRuntime_00489798:
    JMP physicalRuntime_00489701
physicalRuntime_0048979d:
    MOV ECX,offset physicalRuntimeText009c7e20
physicalRuntime_004897a2:
    MOV EDX,0x797
physicalRuntime_004897a7:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_004897ac:
    PUSH offset physicalRuntimeText009c7f60
physicalRuntime_004897b1:
    PUSH offset physicalRuntimeText009c7f1c
physicalRuntime_004897b6:
    PUSH 0x797
physicalRuntime_004897bb:
    PUSH offset physicalRuntimeText009c7e20
physicalRuntime_004897c0:
    PUSH offset physicalRuntimeText009bdd44
physicalRuntime_004897c5:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_004897ca:
    ADD ESP,0x14
physicalRuntime_004897cd:
    JMP physicalRuntime_004895cd
physicalRuntime_004897d2:
    MOV EDX,dword ptr [EBP + -0x40]
physicalRuntime_004897d5:
    LEA ECX,[EDX + 0x8]
physicalRuntime_004897d8:
    LEA EDI,[EDX + 0x4]
physicalRuntime_004897db:
    LEA EAX,[EBP - 0x1e0]
physicalRuntime_004897e1:
    MOV ESI,dword ptr [EBP + -0x34]
physicalRuntime_004897e4:
    MOV EBX,dword ptr [EBP + -0x30]
physicalRuntime_004897e7:
    PUSH 0x8
physicalRuntime_004897e9:
    PUSH EAX
physicalRuntime_004897ea:
    PUSH 0x98
physicalRuntime_004897ef:
    PUSH 0x1
physicalRuntime_004897f1:
    PUSH dword ptr [EBX + ESI*0x8 + 0x8c]
physicalRuntime_004897f8:
    PUSH dword ptr [EBX + ESI*0x8 + 0x94]
physicalRuntime_004897ff:
    PUSH EDI
physicalRuntime_00489800:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_00489805:
    MOV EBX,EAX
physicalRuntime_00489807:
    JMP physicalRuntime_004895c5
physicalRuntime_0048980c:
    MOV EBX,0x1
physicalRuntime_00489811:
    MOV byte ptr [EBP - 0xcc],0x1
physicalRuntime_00489818:
    JMP physicalRuntime_00489441
physicalRuntime_0048981d:
    FSTP ST(5)
physicalRuntime_0048981f:
    FSTP ST(5)
physicalRuntime_00489821:
    FSTP ST(4)
physicalRuntime_00489823:
    FSTP ST(1)
physicalRuntime_00489825:
    FLD dword ptr [physicalRuntimeConstant008fab94]
physicalRuntime_0048982b:
    XOR EAX,EAX
physicalRuntime_0048982d:
    MOV dword ptr [EBP - 0x1c8],0x3f800000
physicalRuntime_00489837:
    FLD dword ptr [physicalRuntimeConstant008fab8c]
physicalRuntime_0048983d:
    MOV dword ptr [EBP - 0x1c4],EAX
physicalRuntime_00489843:
    MOV dword ptr [EBP - 0x1c0],EAX
physicalRuntime_00489849:
    JMP physicalRuntime_0048938c
