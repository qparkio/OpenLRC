//Complete original0046a4fc; recovery\native\output\garage_ground_leaves_and_damage_parameters\function_0046a4fc.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046a4fc:
    PUSH EDI
physicalRuntime_0046a4fd:
    PUSH ESI
physicalRuntime_0046a4fe:
    PUSH EBP
physicalRuntime_0046a4ff:
    PUSH EBX
physicalRuntime_0046a500:
    SUB ESP,0x34
physicalRuntime_0046a503:
    MOV EDI,ECX
physicalRuntime_0046a505:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_0046a50a:
    TEST EAX,EAX
physicalRuntime_0046a50c:
    JNZ physicalRuntime_0046a518
physicalRuntime_0046a50e:
    ADD ESP,0x34
physicalRuntime_0046a511:
    POP EBX
physicalRuntime_0046a512:
    POP EBP
physicalRuntime_0046a513:
    POP ESI
physicalRuntime_0046a514:
    POP EDI
physicalRuntime_0046a515:
    RET 0x4
physicalRuntime_0046a518:
    CALL physicalRuntimeDependency0053ea18
physicalRuntime_0046a51d:
    MOVZX EAX,AL
physicalRuntime_0046a520:
    TEST EAX,EAX
physicalRuntime_0046a522:
    JZ physicalRuntime_0046a53a
physicalRuntime_0046a524:
    CALL physicalRuntimeDependency005440cc
physicalRuntime_0046a529:
    MOVZX EAX,AL
physicalRuntime_0046a52c:
    TEST EAX,EAX
physicalRuntime_0046a52e:
    JNZ physicalRuntime_0046a53a
physicalRuntime_0046a530:
    ADD ESP,0x34
physicalRuntime_0046a533:
    POP EBX
physicalRuntime_0046a534:
    POP EBP
physicalRuntime_0046a535:
    POP ESI
physicalRuntime_0046a536:
    POP EDI
physicalRuntime_0046a537:
    RET 0x4
physicalRuntime_0046a53a:
    FLD dword ptr [EDI + 0x20]
physicalRuntime_0046a53d:
    MOVZX EAX,byte ptr [EDI + 0x5]
physicalRuntime_0046a541:
    TEST EAX,EAX
physicalRuntime_0046a543:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0046a547:
    FSUBP ST(1), ST(0)
physicalRuntime_0046a549:
    FST dword ptr [EDI + 0x20]
physicalRuntime_0046a54c:
    JNZ physicalRuntime_0046aaab
physicalRuntime_0046a552:
    FCOMP dword ptr [physicalRuntimeConstant008fa8e0]
physicalRuntime_0046a558:
    FNSTSW AX
physicalRuntime_0046a55a:
    SAHF
physicalRuntime_0046a55b:
    JNC physicalRuntime_0046a530
physicalRuntime_0046a55d:
    MOV byte ptr [EDI + 0x5],0x1
physicalRuntime_0046a561:
    XOR EAX,EAX
physicalRuntime_0046a563:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal0092d8f4]
    IMUL EDX,dword ptr [EAX],0x41c64e6d
    POP EAX
physicalRuntime_0046a56d:
    MOV byte ptr [EDI + 0x6],AL
physicalRuntime_0046a570:
    ADD EDX,0x3039
physicalRuntime_0046a576:
    MOV byte ptr [EDI + 0x4],AL
physicalRuntime_0046a579:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal0092d8f4]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0046a57f:
    SHR EDX,0x10
physicalRuntime_0046a582:
    TEST DL,0x3
physicalRuntime_0046a585:
    JNZ physicalRuntime_0046a58c
physicalRuntime_0046a587:
    CALL physicalRuntimeDependency004dad78
physicalRuntime_0046a58c:
    XOR EBX,EBX
physicalRuntime_0046a58e:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_0046a593:
    TEST EAX,EAX
physicalRuntime_0046a595:
    JLE physicalRuntime_0046a5c6
physicalRuntime_0046a597:
    MOV ECX,EBX
physicalRuntime_0046a599:
    CALL physicalRuntimeDependency004deaa0
physicalRuntime_0046a59e:
    TEST EAX,EAX
physicalRuntime_0046a5a0:
    JZ physicalRuntime_0046a5bc
physicalRuntime_0046a5a2:
    MOV EBP,dword ptr [EAX + 0x94]
physicalRuntime_0046a5a8:
    TEST EBP,EBP
physicalRuntime_0046a5aa:
    JZ physicalRuntime_0046a5bc
physicalRuntime_0046a5ac:
    MOV EAX,dword ptr [EBP]
physicalRuntime_0046a5af:
    MOV ECX,EBP
physicalRuntime_0046a5b1:
    CALL dword ptr [EAX + 0x1c]
physicalRuntime_0046a5b4:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0046a5b7:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0046a5b9:
    CALL dword ptr [EAX + 0x7c]
physicalRuntime_0046a5bc:
    INC EBX
physicalRuntime_0046a5bd:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_0046a5c2:
    CMP EBX,EAX
physicalRuntime_0046a5c4:
    JL physicalRuntime_0046a597
physicalRuntime_0046a5c6:
    PUSH dword ptr [ESP + 0x48]
physicalRuntime_0046a5ca:
    CALL Native004dab90
physicalRuntime_0046a5cf:
    FLD dword ptr [EDI + 0x18]
physicalRuntime_0046a5d2:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931ec0]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0046a5d8:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0046a5dc:
    FSUBP ST(1), ST(0)
physicalRuntime_0046a5de:
    FSTP dword ptr [EDI + 0x18]
physicalRuntime_0046a5e1:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0046a5e3:
    CALL dword ptr [EAX + 0x4]
physicalRuntime_0046a5e6:
    CMP EAX,0x1
physicalRuntime_0046a5e9:
    JNZ physicalRuntime_0046a5fd
physicalRuntime_0046a5eb:
    FLD dword ptr [EDI + 0x18]
physicalRuntime_0046a5ee:
    FCOMP dword ptr [physicalRuntimeConstant008fa8e0]
physicalRuntime_0046a5f4:
    FNSTSW AX
physicalRuntime_0046a5f6:
    SAHF
physicalRuntime_0046a5f7:
    JBE physicalRuntime_0046a8cb
physicalRuntime_0046a5fd:
    LEA EDX,[EDI + 0x8]
physicalRuntime_0046a600:
    MOV ECX,0xc
physicalRuntime_0046a605:
    CALL physicalRuntimeDependency004dcc88
physicalRuntime_0046a60a:
    CALL physicalRuntimeDependency00500504
physicalRuntime_0046a60f:
    MOV ECX,EAX
physicalRuntime_0046a611:
    CALL physicalRuntimeDependency00500b94
physicalRuntime_0046a616:
    MOV ESI,EAX
physicalRuntime_0046a618:
    TEST ESI,ESI
physicalRuntime_0046a61a:
    JZ physicalRuntime_0046a624
physicalRuntime_0046a61c:
    MOV EBP,dword ptr [ESI + 0xa4]
physicalRuntime_0046a622:
    JMP physicalRuntime_0046a629
physicalRuntime_0046a624:
    MOV EBP,0x0
physicalRuntime_0046a629:
    JZ physicalRuntime_0046a659
physicalRuntime_0046a62b:
    FLD dword ptr [ESI + 0x64]
physicalRuntime_0046a62e:
    FCOMP dword ptr [physicalRuntimeConstant008fa8e0]
physicalRuntime_0046a634:
    FNSTSW AX
physicalRuntime_0046a636:
    SAHF
physicalRuntime_0046a637:
    JC physicalRuntime_0046a659
physicalRuntime_0046a639:
    CALL physicalRuntimeDependency004daba4
physicalRuntime_0046a63e:
    FCOMP dword ptr [ESI + 0x64]
physicalRuntime_0046a641:
    FNSTSW AX
physicalRuntime_0046a643:
    SAHF
physicalRuntime_0046a644:
    JC physicalRuntime_0046a651
physicalRuntime_0046a646:
    MOV EDX,0x1
physicalRuntime_0046a64b:
    MOV dword ptr [ESP + 0xc],EDX
physicalRuntime_0046a64f:
    JMP physicalRuntime_0046a65f
physicalRuntime_0046a651:
    XOR EDX,EDX
physicalRuntime_0046a653:
    MOV dword ptr [ESP + 0xc],EDX
physicalRuntime_0046a657:
    JMP physicalRuntime_0046a65f
physicalRuntime_0046a659:
    XOR EDX,EDX
physicalRuntime_0046a65b:
    MOV dword ptr [ESP + 0xc],EDX
physicalRuntime_0046a65f:
    XOR ECX,ECX
physicalRuntime_0046a661:
    MOV EDX,0x1
physicalRuntime_0046a666:
    XOR EBX,EBX
physicalRuntime_0046a668:
    MOV dword ptr [ESP + 0x10],EDX
physicalRuntime_0046a66c:
    MOV EDX,0x1
physicalRuntime_0046a671:
    MOV EAX,dword ptr [EDI + 0xc]
physicalRuntime_0046a674:
    TEST EAX,EAX
physicalRuntime_0046a676:
    JLE physicalRuntime_0046a854
physicalRuntime_0046a67c:
    MOV dword ptr [ESP + 0x14],EDX
physicalRuntime_0046a680:
    MOV dword ptr [ESP + 0x18],ECX
physicalRuntime_0046a684:
    MOV dword ptr [ESP + 0x24],EBP
physicalRuntime_0046a688:
    MOV dword ptr [ESP + 0x1c],ESI
physicalRuntime_0046a68c:
    MOV dword ptr [ESP + 0x8],EDI
physicalRuntime_0046a690:
    MOV EDX,dword ptr [ESP + 0x8]
physicalRuntime_0046a694:
    MOV ECX,dword ptr [EDX + 0x10]
physicalRuntime_0046a697:
    MOV EBP,dword ptr [ECX + EBX*0x4]
physicalRuntime_0046a69a:
    MOV dword ptr [ESP + 0x2c],EBP
physicalRuntime_0046a69e:
    MOV ESI,dword ptr [EBP + 0x94]
physicalRuntime_0046a6a4:
    TEST ESI,ESI
physicalRuntime_0046a6a6:
    JZ physicalRuntime_0046a837
physicalRuntime_0046a6ac:
    CALL physicalRuntimeDependency004dad78
physicalRuntime_0046a6b1:
    MOV EDX,EBP
physicalRuntime_0046a6b3:
    CMP EDX,EAX
physicalRuntime_0046a6b5:
    JNZ physicalRuntime_0046a6c0
physicalRuntime_0046a6b7:
    MOV EAX,0x1
physicalRuntime_0046a6bc:
    MOV dword ptr [ESP + 0x18],EAX
physicalRuntime_0046a6c0:
    XOR EBP,EBP
physicalRuntime_0046a6c2:
    XOR EDI,EDI
physicalRuntime_0046a6c4:
    XOR EAX,EAX
physicalRuntime_0046a6c6:
    MOV dword ptr [ESP + 0x30],EDI
physicalRuntime_0046a6ca:
    XOR EDX,EDX
physicalRuntime_0046a6cc:
    MOV ECX,dword ptr [ESP + 0x24]
physicalRuntime_0046a6d0:
    MOV dword ptr [ESP + 0x28],EAX
physicalRuntime_0046a6d4:
    TEST ECX,ECX
physicalRuntime_0046a6d6:
    MOV dword ptr [ESP + 0x20],EDX
physicalRuntime_0046a6da:
    JZ physicalRuntime_0046a6fc
physicalRuntime_0046a6dc:
    MOV EAX,ECX
physicalRuntime_0046a6de:
    CMP EAX,0x5
physicalRuntime_0046a6e1:
    JZ physicalRuntime_0046a6fc
physicalRuntime_0046a6e3:
    CMP EAX,0x2
physicalRuntime_0046a6e6:
    JZ physicalRuntime_0046a6fc
physicalRuntime_0046a6e8:
    CMP EAX,0x8
physicalRuntime_0046a6eb:
    JZ physicalRuntime_0046a901
physicalRuntime_0046a6f1:
    CMP EAX,0x7
physicalRuntime_0046a6f4:
    JZ physicalRuntime_0046a8ea
physicalRuntime_0046a6fa:
    JMP physicalRuntime_0046a75b
physicalRuntime_0046a6fc:
    MOV EAX,0x1
physicalRuntime_0046a701:
    MOV EDX,dword ptr [ESP + 0x8]
physicalRuntime_0046a705:
    MOV dword ptr [ESP + 0x28],EAX
physicalRuntime_0046a709:
    MOV EAX,dword ptr [EDX + 0x24]
physicalRuntime_0046a70c:
    TEST EAX,EAX
physicalRuntime_0046a70e:
    JLE physicalRuntime_0046a720
physicalRuntime_0046a710:
    CMP EAX,dword ptr [ESI + 0x3c]
physicalRuntime_0046a713:
    JGE physicalRuntime_0046a71c
physicalRuntime_0046a715:
    MOV EBP,0x1
physicalRuntime_0046a71a:
    JMP physicalRuntime_0046a722
physicalRuntime_0046a71c:
    XOR EBP,EBP
physicalRuntime_0046a71e:
    JMP physicalRuntime_0046a722
physicalRuntime_0046a720:
    XOR EBP,EBP
physicalRuntime_0046a722:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_0046a726:
    TEST EAX,EAX
physicalRuntime_0046a728:
    JZ physicalRuntime_0046a755
physicalRuntime_0046a72a:
    MOV EAX,dword ptr [EAX + 0xc]
physicalRuntime_0046a72d:
    TEST EAX,EAX
physicalRuntime_0046a72f:
    JLE physicalRuntime_0046a755
physicalRuntime_0046a731:
    MOV dword ptr [ESP],EAX
physicalRuntime_0046a734:
    FILD dword ptr [ESP]
physicalRuntime_0046a737:
    FCOMP dword ptr [ESI + 0xc4]
physicalRuntime_0046a73d:
    FNSTSW AX
physicalRuntime_0046a73f:
    SAHF
physicalRuntime_0046a740:
    JNC physicalRuntime_0046a74d
physicalRuntime_0046a742:
    MOV EAX,0x1
physicalRuntime_0046a747:
    MOV dword ptr [ESP + 0x30],EAX
physicalRuntime_0046a74b:
    JMP physicalRuntime_0046a75b
physicalRuntime_0046a74d:
    XOR EAX,EAX
physicalRuntime_0046a74f:
    MOV dword ptr [ESP + 0x30],EAX
physicalRuntime_0046a753:
    JMP physicalRuntime_0046a75b
physicalRuntime_0046a755:
    XOR EAX,EAX
physicalRuntime_0046a757:
    MOV dword ptr [ESP + 0x30],EAX
physicalRuntime_0046a75b:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_0046a75f:
    TEST EAX,EAX
physicalRuntime_0046a761:
    JNZ physicalRuntime_0046a7b2
physicalRuntime_0046a763:
    TEST EBP,EBP
physicalRuntime_0046a765:
    JNZ physicalRuntime_0046a7b2
physicalRuntime_0046a767:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_0046a76b:
    TEST EAX,EAX
physicalRuntime_0046a76d:
    JNZ physicalRuntime_0046a7b2
physicalRuntime_0046a76f:
    MOV EAX,dword ptr [ESP + 0x20]
physicalRuntime_0046a773:
    TEST EAX,EAX
physicalRuntime_0046a775:
    JNZ physicalRuntime_0046a7b2
physicalRuntime_0046a777:
    MOVZX EAX,byte ptr [ESI + 0x11]
physicalRuntime_0046a77b:
    TEST EAX,EAX
physicalRuntime_0046a77d:
    JZ physicalRuntime_0046a78b
physicalRuntime_0046a77f:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_0046a783:
    MOV EAX,dword ptr [EAX + 0xc]
physicalRuntime_0046a786:
    JMP physicalRuntime_0046a837
physicalRuntime_0046a78b:
    XOR EAX,EAX
physicalRuntime_0046a78d:
    MOV EBP,dword ptr [ESI + 0x80]
physicalRuntime_0046a793:
    MOV dword ptr [ESP + 0x14],EAX
physicalRuntime_0046a797:
    CALL physicalRuntimeDependency004dad78
physicalRuntime_0046a79c:
    MOV ECX,EAX
physicalRuntime_0046a79e:
    MOV EDX,dword ptr [ESP + 0x8]
physicalRuntime_0046a7a2:
    MOV EAX,dword ptr [EDX + 0xc]
physicalRuntime_0046a7a5:
    CMP EBP,ECX
physicalRuntime_0046a7a7:
    JZ physicalRuntime_0046a933
physicalRuntime_0046a7ad:
    JMP physicalRuntime_0046a837
physicalRuntime_0046a7b2:
    MOVZX EAX,byte ptr [ESI + 0x11]
physicalRuntime_0046a7b6:
    TEST EAX,EAX
physicalRuntime_0046a7b8:
    JNZ physicalRuntime_0046a815
physicalRuntime_0046a7ba:
    CMP dword ptr [ESI + 0x80],0x0
physicalRuntime_0046a7c1:
    JZ physicalRuntime_0046a7d1
physicalRuntime_0046a7c3:
    CALL physicalRuntimeDependency004daba4
physicalRuntime_0046a7c8:
    MOV EAX,dword ptr [ESI + 0x80]
physicalRuntime_0046a7ce:
    FSTP dword ptr [EAX + 0x24]
physicalRuntime_0046a7d1:
    TEST EBP,EBP
physicalRuntime_0046a7d3:
    JNZ physicalRuntime_0046a7ed
physicalRuntime_0046a7d5:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_0046a7d9:
    TEST EAX,EAX
physicalRuntime_0046a7db:
    JNZ physicalRuntime_0046a7ed
physicalRuntime_0046a7dd:
    MOV EAX,dword ptr [ESP + 0x20]
physicalRuntime_0046a7e1:
    TEST EAX,EAX
physicalRuntime_0046a7e3:
    JNZ physicalRuntime_0046a7ed
physicalRuntime_0046a7e5:
    MOV EAX,dword ptr [ESP + 0x28]
physicalRuntime_0046a7e9:
    TEST EAX,EAX
physicalRuntime_0046a7eb:
    JNZ physicalRuntime_0046a7f8
physicalRuntime_0046a7ed:
    MOV EAX,dword ptr [ESP + 0x2c]
physicalRuntime_0046a7f1:
    MOV dword ptr [EAX + 0x2c],0x1
physicalRuntime_0046a7f8:
    CMP dword ptr [ESI + 0x4c],0x0
physicalRuntime_0046a7fc:
    JZ physicalRuntime_0046a811
physicalRuntime_0046a7fe:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_0046a802:
    TEST EAX,EAX
physicalRuntime_0046a804:
    JZ physicalRuntime_0046a811
physicalRuntime_0046a806:
    MOV EAX,dword ptr [ESP + 0x2c]
physicalRuntime_0046a80a:
    MOV dword ptr [EAX + 0x2c],0x4
physicalRuntime_0046a811:
    MOV byte ptr [ESI + 0x11],0x1
physicalRuntime_0046a815:
    MOV byte ptr [ESI + 0x10],0x1
physicalRuntime_0046a819:
    MOV ECX,dword ptr [ESI + 0x8]
physicalRuntime_0046a81c:
    PUSH 0x0
physicalRuntime_0046a81e:
    CALL physicalRuntimeDependency00492c24
physicalRuntime_0046a823:
    PUSH 0x3f800000
physicalRuntime_0046a828:
    MOV ECX,dword ptr [ESI + 0x8]
physicalRuntime_0046a82b:
    CALL physicalRuntimeDependency004a2074
physicalRuntime_0046a830:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_0046a834:
    MOV EAX,dword ptr [EAX + 0xc]
physicalRuntime_0046a837:
    INC EBX
physicalRuntime_0046a838:
    CMP EBX,EAX
physicalRuntime_0046a83a:
    JL physicalRuntime_0046a690
physicalRuntime_0046a840:
    MOV EDX,dword ptr [ESP + 0x14]
physicalRuntime_0046a844:
    MOV ECX,dword ptr [ESP + 0x18]
physicalRuntime_0046a848:
    MOV EBP,dword ptr [ESP + 0x24]
physicalRuntime_0046a84c:
    MOV ESI,dword ptr [ESP + 0x1c]
physicalRuntime_0046a850:
    MOV EDI,dword ptr [ESP + 0x8]
physicalRuntime_0046a854:
    MOVZX EBX,byte ptr [EDI + 0x6]
physicalRuntime_0046a858:
    TEST EBX,EBX
physicalRuntime_0046a85a:
    JNZ physicalRuntime_0046a8ba
physicalRuntime_0046a85c:
    TEST ECX,ECX
physicalRuntime_0046a85e:
    JZ physicalRuntime_0046a868
physicalRuntime_0046a860:
    MOV ECX,dword ptr [ESP + 0x10]
physicalRuntime_0046a864:
    TEST ECX,ECX
physicalRuntime_0046a866:
    JNZ physicalRuntime_0046a880
physicalRuntime_0046a868:
    TEST EDX,EDX
physicalRuntime_0046a86a:
    JNZ physicalRuntime_0046a880
physicalRuntime_0046a86c:
    CMP EBP,0x5
physicalRuntime_0046a86f:
    JZ physicalRuntime_0046a9eb
physicalRuntime_0046a875:
    CMP EBP,0x1
physicalRuntime_0046a878:
    JZ physicalRuntime_0046a93e
physicalRuntime_0046a87e:
    JMP physicalRuntime_0046a8ba
physicalRuntime_0046a880:
    MOV byte ptr [EDI + 0x6],0x1
physicalRuntime_0046a884:
    MOVZX EAX,byte ptr [EDI + 0x4]
physicalRuntime_0046a888:
    TEST EAX,EAX
physicalRuntime_0046a88a:
    JNZ physicalRuntime_0046a8ba
physicalRuntime_0046a88c:
    MOV byte ptr [EDI + 0x4],0x1
physicalRuntime_0046a890:
    CALL physicalRuntimeDependency0053ea18
physicalRuntime_0046a895:
    MOVZX EAX,AL
physicalRuntime_0046a898:
    TEST EAX,EAX
physicalRuntime_0046a89a:
    JZ physicalRuntime_0046a8a6
physicalRuntime_0046a89c:
    CALL physicalRuntimeDependency0054074c
physicalRuntime_0046a8a1:
    CALL physicalRuntimeDependency005440e0
physicalRuntime_0046a8a6:
    CALL physicalRuntimeDependency004dad78
physicalRuntime_0046a8ab:
    CALL physicalRuntimeDependency0051239c
physicalRuntime_0046a8b0:
    MOV ECX,0x1
physicalRuntime_0046a8b5:
    CALL physicalRuntimeDependency005124b8
physicalRuntime_0046a8ba:
    MOV dword ptr [EDI + 0xc],0x0
physicalRuntime_0046a8c1:
    ADD ESP,0x34
physicalRuntime_0046a8c4:
    POP EBX
physicalRuntime_0046a8c5:
    POP EBP
physicalRuntime_0046a8c6:
    POP ESI
physicalRuntime_0046a8c7:
    POP EDI
physicalRuntime_0046a8c8:
    RET 0x4
physicalRuntime_0046a8cb:
    MOV EAX,dword ptr [EDI + 0x1c]
physicalRuntime_0046a8ce:
    MOV ECX,0x2
physicalRuntime_0046a8d3:
    MOV dword ptr [EDI + 0x18],EAX
physicalRuntime_0046a8d6:
    CALL physicalRuntimeDependency004de268
physicalRuntime_0046a8db:
    MOV ECX,0x4
physicalRuntime_0046a8e0:
    CALL physicalRuntimeDependency004de268
physicalRuntime_0046a8e5:
    JMP physicalRuntime_0046a5fd
physicalRuntime_0046a8ea:
    MOV EDI,dword ptr [ESI + 0x68]
physicalRuntime_0046a8ed:
    CMP EDI,dword ptr [ESI + 0x4c]
physicalRuntime_0046a8f0:
    MOV EAX,0x0
physicalRuntime_0046a8f5:
    SETZ AL
physicalRuntime_0046a8f8:
    MOV dword ptr [ESP + 0x20],EAX
physicalRuntime_0046a8fc:
    JMP physicalRuntime_0046a75b
physicalRuntime_0046a901:
    MOV EDX,0x1
physicalRuntime_0046a906:
    MOV ECX,dword ptr [ESI + 0x24]
physicalRuntime_0046a909:
    XOR EDI,EDI
physicalRuntime_0046a90b:
    MOV dword ptr [ESP + 0x28],EDX
physicalRuntime_0046a90f:
    FLD dword ptr [physicalRuntimeConstant008fa8e4]
physicalRuntime_0046a915:
    FADD dword ptr [ECX + 0x20]
physicalRuntime_0046a918:
    FCOMP dword ptr [ESI + 0x2c]
physicalRuntime_0046a91b:
    FNSTSW AX
physicalRuntime_0046a91d:
    SAHF
physicalRuntime_0046a91e:
    MOV EAX,0x1
physicalRuntime_0046a923:
    JC physicalRuntime_0046a927
physicalRuntime_0046a925:
    MOV EAX,EDI
physicalRuntime_0046a927:
    MOVZX EAX,AL
physicalRuntime_0046a92a:
    MOV dword ptr [ESP + 0x30],EAX
physicalRuntime_0046a92e:
    JMP physicalRuntime_0046a75b
physicalRuntime_0046a933:
    XOR EDX,EDX
physicalRuntime_0046a935:
    MOV dword ptr [ESP + 0x10],EDX
physicalRuntime_0046a939:
    JMP physicalRuntime_0046a837
physicalRuntime_0046a93e:
    MOV EBP,dword ptr [ESI + 0x7c]
physicalRuntime_0046a941:
    XOR EBX,EBX
physicalRuntime_0046a943:
    XOR ESI,ESI
physicalRuntime_0046a945:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_0046a94a:
    TEST EAX,EAX
physicalRuntime_0046a94c:
    JLE physicalRuntime_0046a97b
physicalRuntime_0046a94e:
    MOV ECX,ESI
physicalRuntime_0046a950:
    CALL physicalRuntimeDependency004deaa0
physicalRuntime_0046a955:
    MOV EAX,dword ptr [EAX + 0x94]
physicalRuntime_0046a95b:
    TEST EAX,EAX
physicalRuntime_0046a95d:
    JZ physicalRuntime_0046a971
physicalRuntime_0046a95f:
    MOV EAX,dword ptr [EAX + 0x18]
physicalRuntime_0046a962:
    TEST EBP,EBP
physicalRuntime_0046a964:
    JLE physicalRuntime_0046a971
physicalRuntime_0046a966:
    CMP EAX,EBP
physicalRuntime_0046a968:
    JL physicalRuntime_0046a971
physicalRuntime_0046a96a:
    MOV EBX,0x1
physicalRuntime_0046a96f:
    JMP physicalRuntime_0046a97b
physicalRuntime_0046a971:
    INC ESI
physicalRuntime_0046a972:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_0046a977:
    CMP ESI,EAX
physicalRuntime_0046a979:
    JL physicalRuntime_0046a94e
physicalRuntime_0046a97b:
    TEST EBX,EBX
physicalRuntime_0046a97d:
    JZ physicalRuntime_0046a8ba
physicalRuntime_0046a983:
    XOR EBX,EBX
physicalRuntime_0046a985:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_0046a98a:
    TEST EAX,EAX
physicalRuntime_0046a98c:
    JLE physicalRuntime_0046a8ba
physicalRuntime_0046a992:
    MOV dword ptr [ESP + 0xc],EBP
physicalRuntime_0046a996:
    MOV dword ptr [ESP + 0x8],EDI
physicalRuntime_0046a99a:
    MOV ECX,EBX
physicalRuntime_0046a99c:
    CALL physicalRuntimeDependency004deaa0
physicalRuntime_0046a9a1:
    MOV ESI,EAX
physicalRuntime_0046a9a3:
    MOV EBP,dword ptr [ESI + 0x94]
physicalRuntime_0046a9a9:
    TEST EBP,EBP
physicalRuntime_0046a9ab:
    JZ physicalRuntime_0046a9c9
physicalRuntime_0046a9ad:
    CALL physicalRuntimeDependency004daba4
physicalRuntime_0046a9b2:
    MOV EDI,dword ptr [EBP + 0x80]
physicalRuntime_0046a9b8:
    MOV EDX,0x1
physicalRuntime_0046a9bd:
    FSTP dword ptr [EDI + 0x24]
physicalRuntime_0046a9c0:
    MOV byte ptr [EBP + 0x10],DL
physicalRuntime_0046a9c3:
    MOV byte ptr [EBP + 0x11],DL
physicalRuntime_0046a9c6:
    MOV dword ptr [ESI + 0x2c],EDX
physicalRuntime_0046a9c9:
    MOV EDX,dword ptr [ESP + 0xc]
physicalRuntime_0046a9cd:
    CMP EDX,dword ptr [EBP + 0x18]
physicalRuntime_0046a9d0:
    JG physicalRuntime_0046a9e5
physicalRuntime_0046a9d2:
    INC EBX
physicalRuntime_0046a9d3:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_0046a9d8:
    CMP EBX,EAX
physicalRuntime_0046a9da:
    JL physicalRuntime_0046a99a
physicalRuntime_0046a9dc:
    MOV EDI,dword ptr [ESP + 0x8]
physicalRuntime_0046a9e0:
    JMP physicalRuntime_0046a8ba
physicalRuntime_0046a9e5:
    MOV byte ptr [ESI + 0x7c],0x1
physicalRuntime_0046a9e9:
    JMP physicalRuntime_0046a9d2
physicalRuntime_0046a9eb:
    DEC EAX
physicalRuntime_0046a9ec:
    TEST EAX,EAX
physicalRuntime_0046a9ee:
    JL physicalRuntime_0046a8ba
physicalRuntime_0046a9f4:
    MOV EBX,EAX
physicalRuntime_0046a9f6:
    MOV ECX,dword ptr [EDI + 0x10]
physicalRuntime_0046a9f9:
    MOV EDX,dword ptr [ECX + EBX*0x4]
physicalRuntime_0046a9fc:
    MOV EBP,dword ptr [EDX + 0x94]
physicalRuntime_0046aa02:
    TEST EBP,EBP
physicalRuntime_0046aa04:
    JZ physicalRuntime_0046aa9d
physicalRuntime_0046aa0a:
    MOVZX EDX,byte ptr [EBP + 0x11]
physicalRuntime_0046aa0e:
    TEST EDX,EDX
physicalRuntime_0046aa10:
    JNZ physicalRuntime_0046aa9d
physicalRuntime_0046aa16:
    MOV EDX,0x1
physicalRuntime_0046aa1b:
    XOR EAX,EAX
physicalRuntime_0046aa1d:
    MOV ESI,dword ptr [EDI + 0xc]
physicalRuntime_0046aa20:
    TEST ESI,ESI
physicalRuntime_0046aa22:
    JLE physicalRuntime_0046aa6b
physicalRuntime_0046aa24:
    MOV dword ptr [ESP + 0x30],EDX
physicalRuntime_0046aa28:
    MOV dword ptr [ESP + 0x8],EDI
physicalRuntime_0046aa2c:
    CMP EBX,EAX
physicalRuntime_0046aa2e:
    JZ physicalRuntime_0046aa56
physicalRuntime_0046aa30:
    MOV EDX,dword ptr [ECX + EAX*0x4]
physicalRuntime_0046aa33:
    TEST EDX,EDX
physicalRuntime_0046aa35:
    JZ physicalRuntime_0046aa56
physicalRuntime_0046aa37:
    CMP dword ptr [EDX + 0x94],0x0
physicalRuntime_0046aa3e:
    JZ physicalRuntime_0046aa56
physicalRuntime_0046aa40:
    MOV EDX,dword ptr [EDX + 0x94]
physicalRuntime_0046aa46:
    MOVZX EDI,byte ptr [EDX + 0x11]
physicalRuntime_0046aa4a:
    TEST EDI,EDI
physicalRuntime_0046aa4c:
    JNZ physicalRuntime_0046aa56
physicalRuntime_0046aa4e:
    MOV EDI,dword ptr [EBP + 0x3c]
physicalRuntime_0046aa51:
    CMP EDI,dword ptr [EDX + 0x3c]
physicalRuntime_0046aa54:
    JGE physicalRuntime_0046aa65
physicalRuntime_0046aa56:
    INC EAX
physicalRuntime_0046aa57:
    CMP EAX,ESI
physicalRuntime_0046aa59:
    JL physicalRuntime_0046aa2c
physicalRuntime_0046aa5b:
    MOV EDX,dword ptr [ESP + 0x30]
physicalRuntime_0046aa5f:
    MOV EDI,dword ptr [ESP + 0x8]
physicalRuntime_0046aa63:
    JMP physicalRuntime_0046aa6b
physicalRuntime_0046aa65:
    MOV EDI,dword ptr [ESP + 0x8]
physicalRuntime_0046aa69:
    XOR EDX,EDX
physicalRuntime_0046aa6b:
    TEST EDX,EDX
physicalRuntime_0046aa6d:
    JZ physicalRuntime_0046a8ba
physicalRuntime_0046aa73:
    CMP dword ptr [EBP + 0x3c],0x0
physicalRuntime_0046aa77:
    JLE physicalRuntime_0046a8ba
physicalRuntime_0046aa7d:
    CALL physicalRuntimeDependency004daba4
physicalRuntime_0046aa82:
    MOV EDX,dword ptr [EBP + 0x80]
physicalRuntime_0046aa88:
    MOV ECX,EBP
physicalRuntime_0046aa8a:
    FSTP dword ptr [EDX + 0x24]
physicalRuntime_0046aa8d:
    MOV ESI,dword ptr [EBP]
physicalRuntime_0046aa90:
    CALL dword ptr [ESI + 0x2c]
physicalRuntime_0046aa93:
    MOV EDX,dword ptr [EDI + 0x10]
physicalRuntime_0046aa96:
    MOV dword ptr [EDX + EBX*0x4],0x0
physicalRuntime_0046aa9d:
    DEC EBX
physicalRuntime_0046aa9e:
    TEST EBX,EBX
physicalRuntime_0046aaa0:
    JGE physicalRuntime_0046a9f6
physicalRuntime_0046aaa6:
    JMP physicalRuntime_0046a8ba
physicalRuntime_0046aaab:
    FSTP ST(0)
physicalRuntime_0046aaad:
    JMP physicalRuntime_0046a5c6
