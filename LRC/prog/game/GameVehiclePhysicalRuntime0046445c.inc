//Complete original0046445c; recovery\native\output\garage_physical_runtime_tails\function_0046445c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046445c:
    PUSH EBP
physicalRuntime_0046445d:
    MOV EBP,ESP
physicalRuntime_0046445f:
    PUSH -0x1
physicalRuntime_00464461:
    PUSH offset lrcPhysicalRuntimeHandler0046445c
physicalRuntime_00464466:
    MOV EAX,FS:[0x0]
physicalRuntime_0046446c:
    PUSH EAX
physicalRuntime_0046446d:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_00464474:
    SUB ESP,0xe4
physicalRuntime_0046447a:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_0046447d:
    MOV dword ptr [EBP + -0x20],EDI
physicalRuntime_00464480:
    MOV dword ptr [EBP + -0x1c],ESI
physicalRuntime_00464483:
    MOV dword ptr [EBP + -0x18],EBX
physicalRuntime_00464486:
    MOV dword ptr [EBP + -0x14],ECX
physicalRuntime_00464489:
    MOV ECX,dword ptr [ECX + 0x64]
physicalRuntime_0046448c:
    TEST ECX,ECX
physicalRuntime_0046448e:
    JZ physicalRuntime_00464b65
physicalRuntime_00464494:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00464497:
    MOV EDX,dword ptr [EAX + 0x4]
physicalRuntime_0046449a:
    CMP dword ptr [EDX + 0x230],0x0
physicalRuntime_004644a1:
    JZ physicalRuntime_00464b65
physicalRuntime_004644a7:
    CMP dword ptr [EDX + 0x164],0x0
physicalRuntime_004644ae:
    JZ physicalRuntime_00464b65
physicalRuntime_004644b4:
    CMP dword ptr [EDX + 0x47c],0x0
physicalRuntime_004644bb:
    JZ physicalRuntime_00464b65
physicalRuntime_004644c1:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_004644c4:
    MOV EBX,EAX
physicalRuntime_004644c6:
    FCOMP dword ptr [EBX + 0x104]
physicalRuntime_004644cc:
    FNSTSW AX
physicalRuntime_004644ce:
    SAHF
physicalRuntime_004644cf:
    JC physicalRuntime_00464b65
physicalRuntime_004644d5:
    FLD dword ptr [EBX + 0x100]
physicalRuntime_004644db:
    FMUL dword ptr [EBP + 0xc]
physicalRuntime_004644de:
    FADD dword ptr [EBX + 0xfc]
physicalRuntime_004644e4:
    FCOM dword ptr [physicalRuntimeConstant008fa708]
physicalRuntime_004644ea:
    FNSTSW AX
physicalRuntime_004644ec:
    SAHF
physicalRuntime_004644ed:
    JNC physicalRuntime_0046450a
physicalRuntime_004644ef:
    MOV EAX,EBX
physicalRuntime_004644f1:
    FSTP dword ptr [EAX + 0xfc]
physicalRuntime_004644f7:
    MOV EBX,dword ptr [EBP + -0x18]
physicalRuntime_004644fa:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_004644fd:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_00464504:
    MOV ESP,EBP
physicalRuntime_00464506:
    POP EBP
physicalRuntime_00464507:
    RET 0x8
physicalRuntime_0046450a:
    FNSTCW word ptr [EBP + -0x38]
physicalRuntime_0046450d:
    MOVZX EAX,word ptr [EBP + -0x38]
physicalRuntime_00464511:
    OR EAX,0xc00
physicalRuntime_00464516:
    MOV dword ptr [EBP + -0x30],EAX
physicalRuntime_00464519:
    FLDCW word ptr [EBP + -0x30]
physicalRuntime_0046451c:
    FIST dword ptr [EBP + -0x28]
physicalRuntime_0046451f:
    FLDCW word ptr [EBP + -0x38]
physicalRuntime_00464522:
    MOV EAX,dword ptr [EBP + -0x28]
physicalRuntime_00464525:
    MOV dword ptr [EBP + -0x4c],EAX
physicalRuntime_00464528:
    FILD dword ptr [EBP + -0x28]
physicalRuntime_0046452b:
    FSUBP ST(1), ST(0)
physicalRuntime_0046452d:
    FSTP dword ptr [EBX + 0xfc]
physicalRuntime_00464533:
    MOV EAX,dword ptr [EDX + 0x47c]
physicalRuntime_00464539:
    MOV ESI,dword ptr [EAX + 0x54]
physicalRuntime_0046453c:
    MOV dword ptr [EBP + -0x6c],ESI
physicalRuntime_0046453f:
    MOV EDI,dword ptr [EAX + 0x58]
physicalRuntime_00464542:
    MOV dword ptr [EBP + -0x68],EDI
physicalRuntime_00464545:
    MOV EAX,dword ptr [EAX + 0x5c]
physicalRuntime_00464548:
    MOV dword ptr [EBP + -0x64],EAX
physicalRuntime_0046454b:
    MOVZX EAX,byte ptr [EDX + 0x90]
physicalRuntime_00464552:
    TEST EAX,EAX
physicalRuntime_00464554:
    JZ physicalRuntime_00464582
physicalRuntime_00464556:
    FLD dword ptr [EDX + 0x78]
physicalRuntime_00464559:
    FLD dword ptr [EDX + 0x7c]
physicalRuntime_0046455c:
    FLD dword ptr [EDX + 0x80]
physicalRuntime_00464562:
    FLD dword ptr [physicalRuntimeConstant008fa70c]
physicalRuntime_00464568:
    FMUL ST(3), ST(0)
physicalRuntime_0046456a:
    FMUL ST(2), ST(0)
physicalRuntime_0046456c:
    FMULP ST(1), ST(0)
physicalRuntime_0046456e:
    FXCH ST(2)
physicalRuntime_00464570:
    FADD dword ptr [EBP + -0x6c]
physicalRuntime_00464573:
    FSTP dword ptr [EBP + -0x6c]
physicalRuntime_00464576:
    FADD dword ptr [EBP + -0x68]
physicalRuntime_00464579:
    FSTP dword ptr [EBP + -0x68]
physicalRuntime_0046457c:
    FADD dword ptr [EBP + -0x64]
physicalRuntime_0046457f:
    FSTP dword ptr [EBP + -0x64]
physicalRuntime_00464582:
    MOV EAX,dword ptr [EDX + 0x168]
physicalRuntime_00464588:
    MOV dword ptr [EBP + -0x78],EAX
physicalRuntime_0046458b:
    MOV EBX,dword ptr [EDX + 0x16c]
physicalRuntime_00464591:
    MOV dword ptr [EBP + -0x74],EBX
physicalRuntime_00464594:
    MOV EDX,dword ptr [EDX + 0x170]
physicalRuntime_0046459a:
    MOV dword ptr [EBP + -0x70],EDX
physicalRuntime_0046459d:
    MOV ESI,dword ptr [ECX]
physicalRuntime_0046459f:
    PUSH 0x0
physicalRuntime_004645a1:
    CALL dword ptr [ESI + 0x50]
physicalRuntime_004645a4:
    MOV EBX,EAX
physicalRuntime_004645a6:
    TEST EBX,EBX
physicalRuntime_004645a8:
    JZ physicalRuntime_00464b65
physicalRuntime_004645ae:
    MOV EDX,dword ptr [EBX]
physicalRuntime_004645b0:
    MOV ECX,EBX
physicalRuntime_004645b2:
    PUSH dword ptr [EBP + -0x4c]
physicalRuntime_004645b5:
    PUSH 0x6e777073
physicalRuntime_004645ba:
    CALL dword ptr [EDX + 0x44]
physicalRuntime_004645bd:
    MOV ESI,dword ptr [EBX]
physicalRuntime_004645bf:
    LEA EDX,[EBP + -0x6c]
physicalRuntime_004645c2:
    MOV ECX,EBX
physicalRuntime_004645c4:
    PUSH EDX
physicalRuntime_004645c5:
    PUSH 0x20736f70
physicalRuntime_004645ca:
    CALL dword ptr [ESI + 0x50]
physicalRuntime_004645cd:
    MOV ESI,dword ptr [EBX]
physicalRuntime_004645cf:
    LEA EDX,[EBP + -0x78]
physicalRuntime_004645d2:
    MOV ECX,EBX
physicalRuntime_004645d4:
    PUSH EDX
physicalRuntime_004645d5:
    PUSH 0x206d726e
physicalRuntime_004645da:
    CALL dword ptr [ESI + 0x50]
physicalRuntime_004645dd:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_004645e0:
    MOV ESI,dword ptr [EDX + 0x4]
physicalRuntime_004645e3:
    FLD dword ptr [EDX + 0x118]
physicalRuntime_004645e9:
    FSUB dword ptr [EDX + 0x108]
physicalRuntime_004645ef:
    FLD dword ptr [EDX + 0x11c]
physicalRuntime_004645f5:
    FSUB dword ptr [EDX + 0x10c]
physicalRuntime_004645fb:
    FLD dword ptr [EDX + 0x120]
physicalRuntime_00464601:
    FSUB dword ptr [EDX + 0x110]
physicalRuntime_00464607:
    FLD dword ptr [EDX + 0x124]
physicalRuntime_0046460d:
    FSUB dword ptr [EDX + 0x114]
physicalRuntime_00464613:
    FLD dword ptr [EDX + 0x104]
physicalRuntime_00464619:
    FLD dword ptr [physicalRuntimeConstant008fa708]
physicalRuntime_0046461f:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_00464622:
    FSUB st(0), ST(2)
physicalRuntime_00464624:
    FXCH ST(1)
physicalRuntime_00464626:
    FSUBR ST(2), ST(0)
physicalRuntime_00464628:
    FXCH ST(2)
physicalRuntime_0046462a:
    FDIVP ST(1), ST(0)
physicalRuntime_0046462c:
    FMUL ST(5), ST(0)
physicalRuntime_0046462e:
    FMUL ST(4), ST(0)
physicalRuntime_00464630:
    FMUL ST(3), ST(0)
physicalRuntime_00464632:
    FMULP ST(2), ST(0)
physicalRuntime_00464634:
    FXCH ST(4)
physicalRuntime_00464636:
    FADD dword ptr [EDX + 0x108]
physicalRuntime_0046463c:
    FXCH ST(3)
physicalRuntime_0046463e:
    FADD dword ptr [EDX + 0x10c]
physicalRuntime_00464644:
    FXCH ST(2)
physicalRuntime_00464646:
    FADD dword ptr [EDX + 0x110]
physicalRuntime_0046464c:
    FXCH ST(1)
physicalRuntime_0046464e:
    FADD dword ptr [EDX + 0x114]
physicalRuntime_00464654:
    FXCH ST(3)
physicalRuntime_00464656:
    FMUL dword ptr [ESI + 0x158]
physicalRuntime_0046465c:
    FXCH ST(3)
physicalRuntime_0046465e:
    FADD st(0), ST(4)
physicalRuntime_00464660:
    FXCH ST(2)
physicalRuntime_00464662:
    FMUL dword ptr [ESI + 0x15c]
physicalRuntime_00464668:
    FXCH ST(1)
physicalRuntime_0046466a:
    FMUL dword ptr [ESI + 0x160]
physicalRuntime_00464670:
    FXCH ST(2)
physicalRuntime_00464672:
    FSTP dword ptr [EBP + -0x54]
physicalRuntime_00464675:
    MOV EDX,dword ptr [EBP + -0x54]
physicalRuntime_00464678:
    CMP EDX,0x40000000
physicalRuntime_0046467e:
    JC physicalRuntime_00464687
physicalRuntime_00464680:
    MOV EDX,0xff
physicalRuntime_00464685:
    JMP physicalRuntime_00464699
physicalRuntime_00464687:
    CMP EDX,0x3f800000
physicalRuntime_0046468d:
    JA physicalRuntime_00464693
physicalRuntime_0046468f:
    XOR EDX,EDX
physicalRuntime_00464691:
    JMP physicalRuntime_00464699
physicalRuntime_00464693:
    SHR EDX,0xf
physicalRuntime_00464696:
    MOVZX EDX,DL
physicalRuntime_00464699:
    FXCH ST(2)
physicalRuntime_0046469b:
    FADD st(0), ST(3)
physicalRuntime_0046469d:
    FSTP dword ptr [EBP + -0x58]
physicalRuntime_004646a0:
    MOV EAX,dword ptr [EBP + -0x58]
physicalRuntime_004646a3:
    CMP EAX,0x40000000
physicalRuntime_004646a8:
    JC physicalRuntime_004646b1
physicalRuntime_004646aa:
    MOV EAX,0xff
physicalRuntime_004646af:
    JMP physicalRuntime_004646c2
physicalRuntime_004646b1:
    CMP EAX,0x3f800000
physicalRuntime_004646b6:
    JA physicalRuntime_004646bc
physicalRuntime_004646b8:
    XOR EAX,EAX
physicalRuntime_004646ba:
    JMP physicalRuntime_004646c2
physicalRuntime_004646bc:
    SHR EAX,0xf
physicalRuntime_004646bf:
    MOVZX EAX,AL
physicalRuntime_004646c2:
    FXCH ST(1)
physicalRuntime_004646c4:
    FADD st(0), ST(2)
physicalRuntime_004646c6:
    FSTP dword ptr [EBP + -0x5c]
physicalRuntime_004646c9:
    MOV ESI,dword ptr [EBP + -0x5c]
physicalRuntime_004646cc:
    CMP ESI,0x40000000
physicalRuntime_004646d2:
    JC physicalRuntime_004646db
physicalRuntime_004646d4:
    MOV ESI,0xff
physicalRuntime_004646d9:
    JMP physicalRuntime_004646f0
physicalRuntime_004646db:
    CMP ESI,0x3f800000
physicalRuntime_004646e1:
    JA physicalRuntime_004646e7
physicalRuntime_004646e3:
    XOR ESI,ESI
physicalRuntime_004646e5:
    JMP physicalRuntime_004646f0
physicalRuntime_004646e7:
    SHR ESI,0xf
physicalRuntime_004646ea:
    AND ESI,0xff
physicalRuntime_004646f0:
    FADDP ST(1), ST(0)
physicalRuntime_004646f2:
    FSTP dword ptr [EBP + -0x60]
physicalRuntime_004646f5:
    MOV EDI,dword ptr [EBP + -0x60]
physicalRuntime_004646f8:
    CMP EDI,0x40000000
physicalRuntime_004646fe:
    JC physicalRuntime_00464707
physicalRuntime_00464700:
    MOV EDI,0xff
physicalRuntime_00464705:
    JMP physicalRuntime_0046471c
physicalRuntime_00464707:
    CMP EDI,0x3f800000
physicalRuntime_0046470d:
    JA physicalRuntime_00464713
physicalRuntime_0046470f:
    XOR EDI,EDI
physicalRuntime_00464711:
    JMP physicalRuntime_0046471c
physicalRuntime_00464713:
    SHR EDI,0xf
physicalRuntime_00464716:
    AND EDI,0xff
physicalRuntime_0046471c:
    SHL EDX,0x18
physicalRuntime_0046471f:
    SHL EAX,0x10
physicalRuntime_00464722:
    OR EDX,EAX
physicalRuntime_00464724:
    SHL ESI,0x8
physicalRuntime_00464727:
    OR EDX,ESI
physicalRuntime_00464729:
    OR EDX,EDI
physicalRuntime_0046472b:
    MOV dword ptr [EBP + -0x50],EDX
physicalRuntime_0046472e:
    MOV ESI,dword ptr [EBX]
physicalRuntime_00464730:
    MOV ECX,EBX
physicalRuntime_00464732:
    PUSH EDX
physicalRuntime_00464733:
    PUSH 0x206c6f63
physicalRuntime_00464738:
    CALL dword ptr [ESI + 0x60]
physicalRuntime_0046473b:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0046473e:
    MOV ECX,dword ptr [EDX + 0x64]
physicalRuntime_00464741:
    MOV ESI,dword ptr [ECX]
physicalRuntime_00464743:
    PUSH EBX
physicalRuntime_00464744:
    CALL dword ptr [ESI + 0x54]
physicalRuntime_00464747:
    CALL physicalRuntimeDependency0050c9a0
physicalRuntime_0046474c:
    MOVZX EAX,AL
physicalRuntime_0046474f:
    TEST EAX,EAX
physicalRuntime_00464751:
    JZ physicalRuntime_00464b65
physicalRuntime_00464757:
    MOV EAX,0x1000
physicalRuntime_0046475c:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464762:
    PUSH EAX
physicalRuntime_00464763:
    PUSH EAX
physicalRuntime_00464764:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009b6a28]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0046476a:
    CALL physicalRuntimeDependency007a2550
physicalRuntime_0046476f:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_00464776:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00464779:
    MOV ECX,dword ptr [EAX + 0x4]
physicalRuntime_0046477c:
    CALL physicalRuntimeDependency0050c9c8
physicalRuntime_00464781:
    LEA EDX,[EBP - 0xc0]
physicalRuntime_00464787:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_0046478d:
    MOV dword ptr [EBP + -0x80],EDX
physicalRuntime_00464790:
    MOV dword ptr [EBP + -0x7c],EAX
physicalRuntime_00464793:
    MOV EBX,dword ptr [EBP - 0xc0]
physicalRuntime_00464799:
    LEA EAX,[EBP + -0x7c]
physicalRuntime_0046479c:
    PUSH 0x4
physicalRuntime_0046479e:
    PUSH EAX
physicalRuntime_0046479f:
    CALL dword ptr [EBX + 0x4]
physicalRuntime_004647a2:
    LEA EAX,[EBP - 0xc0]
physicalRuntime_004647a8:
    LEA EDX,[EBP - 0x84]
physicalRuntime_004647ae:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_004647b4:
    MOV dword ptr [EBP - 0x88],EAX
physicalRuntime_004647ba:
    MOV dword ptr [EBP - 0x84],0x2
physicalRuntime_004647c4:
    MOV EBX,dword ptr [EBP - 0xc0]
physicalRuntime_004647ca:
    PUSH 0x4
physicalRuntime_004647cc:
    PUSH EDX
physicalRuntime_004647cd:
    CALL dword ptr [EBX + 0x4]
physicalRuntime_004647d0:
    LEA EAX,[EBP - 0xc0]
physicalRuntime_004647d6:
    MOV EDX,0x4
physicalRuntime_004647db:
    LEA EBX,[EBP - 0x8c]
physicalRuntime_004647e1:
    MOV dword ptr [EBP - 0x90],EAX
physicalRuntime_004647e7:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_004647ed:
    MOV dword ptr [EBP - 0x8c],EDX
physicalRuntime_004647f3:
    MOV ESI,dword ptr [EBP - 0xc0]
physicalRuntime_004647f9:
    PUSH EDX
physicalRuntime_004647fa:
    PUSH EBX
physicalRuntime_004647fb:
    CALL dword ptr [ESI + 0x4]
physicalRuntime_004647fe:
    MOV byte ptr [EBP + -0x3c],0x0
physicalRuntime_00464802:
    MOV EDX,dword ptr [EBP - 0xc0]
physicalRuntime_00464808:
    LEA EAX,[EBP + -0x3c]
physicalRuntime_0046480b:
    PUSH 0x1
physicalRuntime_0046480d:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464813:
    PUSH EAX
physicalRuntime_00464814:
    CALL dword ptr [EDX + 0x4]
physicalRuntime_00464817:
    MOV ESI,dword ptr [EBP - 0xc0]
physicalRuntime_0046481d:
    LEA EBX,[EBP + -0x4c]
physicalRuntime_00464820:
    MOVZX EDX,byte ptr [EBP + -0x3c]
physicalRuntime_00464824:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_00464827:
    ADD EAX,EAX
physicalRuntime_00464829:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_0046482f:
    PUSH dword ptr [EAX + EDX*0x8 + physicalRuntimeEffectSchema + 0x28]
physicalRuntime_00464836:
    PUSH EBX
physicalRuntime_00464837:
    CALL dword ptr [ESI + 0x4]
physicalRuntime_0046483a:
    XOR EDX,EDX
physicalRuntime_0046483c:
    XOR EAX,EAX
physicalRuntime_0046483e:
    XOR EBX,EBX
physicalRuntime_00464840:
    LEA ECX,[EBX + EBX*0x1]
physicalRuntime_00464843:
    ADD ECX,ECX
physicalRuntime_00464845:
    MOV EBX,dword ptr [ECX + EBX*0x8 + physicalRuntimeEffectSchema + 0x20]
physicalRuntime_0046484c:
    CMP EBX,0x20736f70
physicalRuntime_00464852:
    JZ physicalRuntime_00464b25
physicalRuntime_00464858:
    INC EDX
physicalRuntime_00464859:
    MOV EAX,EDX
physicalRuntime_0046485b:
    MOVZX EBX,DL
physicalRuntime_0046485e:
    CMP EBX,0x9
physicalRuntime_00464861:
    JC physicalRuntime_00464840
physicalRuntime_00464863:
    MOV byte ptr [EBP + -0x44],DL
physicalRuntime_00464866:
    MOV EAX,dword ptr [EBP - 0xc0]
physicalRuntime_0046486c:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464872:
    PUSH 0x1
physicalRuntime_00464874:
    PUSH offset physicalRuntimeEffectSchema + 0xc
physicalRuntime_00464879:
    CALL dword ptr [EAX + 0x4]
physicalRuntime_0046487c:
    LEA EAX,[EBP - 0xc0]
physicalRuntime_00464882:
    LEA EDX,[EBP - 0xc4]
physicalRuntime_00464888:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_0046488e:
    MOV dword ptr [EBP - 0xc8],EAX
physicalRuntime_00464894:
    MOV dword ptr [EBP - 0xc4],0x20736f70
physicalRuntime_0046489e:
    MOV EBX,dword ptr [EBP - 0xc0]
physicalRuntime_004648a4:
    PUSH 0x4
physicalRuntime_004648a6:
    PUSH EDX
physicalRuntime_004648a7:
    CALL dword ptr [EBX + 0x4]
physicalRuntime_004648aa:
    LEA EAX,[EBP - 0xc0]
physicalRuntime_004648b0:
    LEA EDX,[EBP - 0xcc]
physicalRuntime_004648b6:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_004648bc:
    MOV dword ptr [EBP - 0xd0],EAX
physicalRuntime_004648c2:
    MOV dword ptr [EBP - 0xcc],0x3
physicalRuntime_004648cc:
    MOV EBX,dword ptr [EBP - 0xc0]
physicalRuntime_004648d2:
    PUSH 0x4
physicalRuntime_004648d4:
    PUSH EDX
physicalRuntime_004648d5:
    CALL dword ptr [EBX + 0x4]
physicalRuntime_004648d8:
    MOV EDX,dword ptr [EBP - 0xc0]
physicalRuntime_004648de:
    LEA EAX,[EBP + -0x6c]
physicalRuntime_004648e1:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_004648e7:
    PUSH 0xc
physicalRuntime_004648e9:
    PUSH EAX
physicalRuntime_004648ea:
    CALL dword ptr [EDX + 0x4]
physicalRuntime_004648ed:
    XOR EDX,EDX
physicalRuntime_004648ef:
    XOR EAX,EAX
physicalRuntime_004648f1:
    XOR EBX,EBX
physicalRuntime_004648f3:
    LEA ECX,[EBX + EBX*0x1]
physicalRuntime_004648f6:
    ADD ECX,ECX
physicalRuntime_004648f8:
    MOV EBX,dword ptr [ECX + EBX*0x8 + physicalRuntimeEffectSchema + 0x20]
physicalRuntime_004648ff:
    CMP EBX,0x206d726e
physicalRuntime_00464905:
    JZ physicalRuntime_00464ae5
physicalRuntime_0046490b:
    INC EDX
physicalRuntime_0046490c:
    MOV EAX,EDX
physicalRuntime_0046490e:
    MOVZX EBX,DL
physicalRuntime_00464911:
    CMP EBX,0x9
physicalRuntime_00464914:
    JC physicalRuntime_004648f3
physicalRuntime_00464916:
    MOV byte ptr [EBP + -0x48],DL
physicalRuntime_00464919:
    MOV EAX,dword ptr [EBP - 0xc0]
physicalRuntime_0046491f:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464925:
    PUSH 0x1
physicalRuntime_00464927:
    PUSH offset physicalRuntimeEffectSchema + 0x8
physicalRuntime_0046492c:
    CALL dword ptr [EAX + 0x4]
physicalRuntime_0046492f:
    LEA EAX,[EBP - 0xc0]
physicalRuntime_00464935:
    LEA EDX,[EBP - 0xd4]
physicalRuntime_0046493b:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464941:
    MOV dword ptr [EBP - 0xd8],EAX
physicalRuntime_00464947:
    MOV dword ptr [EBP - 0xd4],0x206d726e
physicalRuntime_00464951:
    MOV EBX,dword ptr [EBP - 0xc0]
physicalRuntime_00464957:
    PUSH 0x4
physicalRuntime_00464959:
    PUSH EDX
physicalRuntime_0046495a:
    CALL dword ptr [EBX + 0x4]
physicalRuntime_0046495d:
    LEA EAX,[EBP - 0xc0]
physicalRuntime_00464963:
    LEA EDX,[EBP - 0xdc]
physicalRuntime_00464969:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_0046496f:
    MOV dword ptr [EBP - 0xe0],EAX
physicalRuntime_00464975:
    MOV dword ptr [EBP - 0xdc],0x3
physicalRuntime_0046497f:
    MOV EBX,dword ptr [EBP - 0xc0]
physicalRuntime_00464985:
    PUSH 0x4
physicalRuntime_00464987:
    PUSH EDX
physicalRuntime_00464988:
    CALL dword ptr [EBX + 0x4]
physicalRuntime_0046498b:
    MOV EDX,dword ptr [EBP - 0xc0]
physicalRuntime_00464991:
    LEA EAX,[EBP + -0x78]
physicalRuntime_00464994:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_0046499a:
    PUSH 0xc
physicalRuntime_0046499c:
    PUSH EAX
physicalRuntime_0046499d:
    CALL dword ptr [EDX + 0x4]
physicalRuntime_004649a0:
    XOR EDX,EDX
physicalRuntime_004649a2:
    XOR EAX,EAX
physicalRuntime_004649a4:
    XOR EBX,EBX
physicalRuntime_004649a6:
    LEA ECX,[EBX + EBX*0x1]
physicalRuntime_004649a9:
    ADD ECX,ECX
physicalRuntime_004649ab:
    MOV EBX,dword ptr [ECX + EBX*0x8 + physicalRuntimeEffectSchema + 0x20]
physicalRuntime_004649b2:
    CMP EBX,0x206c6f63
physicalRuntime_004649b8:
    JZ physicalRuntime_00464aa5
physicalRuntime_004649be:
    INC EDX
physicalRuntime_004649bf:
    MOV EAX,EDX
physicalRuntime_004649c1:
    MOVZX EBX,DL
physicalRuntime_004649c4:
    CMP EBX,0x9
physicalRuntime_004649c7:
    JC physicalRuntime_004649a6
physicalRuntime_004649c9:
    MOV byte ptr [EBP + -0x40],DL
physicalRuntime_004649cc:
    MOV EAX,dword ptr [EBP - 0xc0]
physicalRuntime_004649d2:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_004649d8:
    PUSH 0x1
physicalRuntime_004649da:
    PUSH offset physicalRuntimeEffectSchema + 0x4
physicalRuntime_004649df:
    CALL dword ptr [EAX + 0x4]
physicalRuntime_004649e2:
    LEA EAX,[EBP - 0xc0]
physicalRuntime_004649e8:
    LEA EDX,[EBP - 0xe4]
physicalRuntime_004649ee:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_004649f4:
    MOV dword ptr [EBP - 0xe8],EAX
physicalRuntime_004649fa:
    MOV dword ptr [EBP - 0xe4],0x206c6f63
physicalRuntime_00464a04:
    MOV EBX,dword ptr [EBP - 0xc0]
physicalRuntime_00464a0a:
    PUSH 0x4
physicalRuntime_00464a0c:
    PUSH EDX
physicalRuntime_00464a0d:
    CALL dword ptr [EBX + 0x4]
physicalRuntime_00464a10:
    LEA EAX,[EBP - 0xc0]
physicalRuntime_00464a16:
    LEA EDX,[EBP - 0xec]
physicalRuntime_00464a1c:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464a22:
    MOV dword ptr [EBP - 0xf0],EAX
physicalRuntime_00464a28:
    MOV dword ptr [EBP - 0xec],0x9
physicalRuntime_00464a32:
    MOV EBX,dword ptr [EBP - 0xc0]
physicalRuntime_00464a38:
    PUSH 0x4
physicalRuntime_00464a3a:
    PUSH EDX
physicalRuntime_00464a3b:
    CALL dword ptr [EBX + 0x4]
physicalRuntime_00464a3e:
    MOV ECX,offset physicalRuntimeText009c6c34
physicalRuntime_00464a43:
    MOV EDX,0x6b
physicalRuntime_00464a48:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00464a4d:
    PUSH offset physicalRuntimeText009c6c54
physicalRuntime_00464a52:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00464a57:
    POP ECX
physicalRuntime_00464a58:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464a5e:
    CALL physicalRuntimeDependency004566d0
physicalRuntime_00464a63:
    MOV EBX,EAX
physicalRuntime_00464a65:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464a6b:
    CALL physicalRuntimeDependency007a2754
physicalRuntime_00464a70:
    PUSH EAX
physicalRuntime_00464a71:
    MOV ECX,0x73797370
physicalRuntime_00464a76:
    MOV EDX,EBX
physicalRuntime_00464a78:
    CALL physicalRuntimeDependency0050c9f4
physicalRuntime_00464a7d:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464a83:
    CALL physicalRuntimeDependency007a2754
physicalRuntime_00464a88:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931050]
    ADD dword ptr [EDX],EAX
    POP EDX
physicalRuntime_00464a8e:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_00464a95:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464a9b:
    CALL physicalRuntimeDependency007a19bc
physicalRuntime_00464aa0:
    JMP physicalRuntime_00464b65
physicalRuntime_00464aa5:
    MOV byte ptr [EBP + -0x40],AL
physicalRuntime_00464aa8:
    MOV EDX,dword ptr [EBP - 0xc0]
physicalRuntime_00464aae:
    LEA EAX,[EBP + -0x40]
physicalRuntime_00464ab1:
    PUSH 0x1
physicalRuntime_00464ab3:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464ab9:
    PUSH EAX
physicalRuntime_00464aba:
    CALL dword ptr [EDX + 0x4]
physicalRuntime_00464abd:
    MOV ESI,dword ptr [EBP - 0xc0]
physicalRuntime_00464ac3:
    LEA EBX,[EBP + -0x50]
physicalRuntime_00464ac6:
    MOVZX EDX,byte ptr [EBP + -0x40]
physicalRuntime_00464aca:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_00464acd:
    ADD EAX,EAX
physicalRuntime_00464acf:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464ad5:
    PUSH dword ptr [EAX + EDX*0x8 + physicalRuntimeEffectSchema + 0x28]
physicalRuntime_00464adc:
    PUSH EBX
physicalRuntime_00464add:
    CALL dword ptr [ESI + 0x4]
physicalRuntime_00464ae0:
    JMP physicalRuntime_00464a58
physicalRuntime_00464ae5:
    MOV byte ptr [EBP + -0x48],AL
physicalRuntime_00464ae8:
    MOV EDX,dword ptr [EBP - 0xc0]
physicalRuntime_00464aee:
    LEA EAX,[EBP + -0x48]
physicalRuntime_00464af1:
    PUSH 0x1
physicalRuntime_00464af3:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464af9:
    PUSH EAX
physicalRuntime_00464afa:
    CALL dword ptr [EDX + 0x4]
physicalRuntime_00464afd:
    MOV ESI,dword ptr [EBP - 0xc0]
physicalRuntime_00464b03:
    LEA EBX,[EBP + -0x78]
physicalRuntime_00464b06:
    MOVZX EDX,byte ptr [EBP + -0x48]
physicalRuntime_00464b0a:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_00464b0d:
    ADD EAX,EAX
physicalRuntime_00464b0f:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464b15:
    PUSH dword ptr [EAX + EDX*0x8 + physicalRuntimeEffectSchema + 0x28]
physicalRuntime_00464b1c:
    PUSH EBX
physicalRuntime_00464b1d:
    CALL dword ptr [ESI + 0x4]
physicalRuntime_00464b20:
    JMP physicalRuntime_004649a0
physicalRuntime_00464b25:
    MOV byte ptr [EBP + -0x44],AL
physicalRuntime_00464b28:
    MOV EDX,dword ptr [EBP - 0xc0]
physicalRuntime_00464b2e:
    LEA EAX,[EBP + -0x44]
physicalRuntime_00464b31:
    PUSH 0x1
physicalRuntime_00464b33:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464b39:
    PUSH EAX
physicalRuntime_00464b3a:
    CALL dword ptr [EDX + 0x4]
physicalRuntime_00464b3d:
    MOV ESI,dword ptr [EBP - 0xc0]
physicalRuntime_00464b43:
    LEA EBX,[EBP + -0x6c]
physicalRuntime_00464b46:
    MOVZX EDX,byte ptr [EBP + -0x44]
physicalRuntime_00464b4a:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_00464b4d:
    ADD EAX,EAX
physicalRuntime_00464b4f:
    LEA ECX,[EBP - 0xc0]
physicalRuntime_00464b55:
    PUSH dword ptr [EAX + EDX*0x8 + physicalRuntimeEffectSchema + 0x28]
physicalRuntime_00464b5c:
    PUSH EBX
physicalRuntime_00464b5d:
    CALL dword ptr [ESI + 0x4]
physicalRuntime_00464b60:
    JMP physicalRuntime_004648ed
physicalRuntime_00464b65:
    MOV EDI,dword ptr [EBP + -0x20]
physicalRuntime_00464b68:
    MOV ESI,dword ptr [EBP + -0x1c]
physicalRuntime_00464b6b:
    MOV EBX,dword ptr [EBP + -0x18]
physicalRuntime_00464b6e:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_00464b71:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_00464b78:
    MOV ESP,EBP
physicalRuntime_00464b7a:
    POP EBP
physicalRuntime_00464b7b:
    RET 0x8
