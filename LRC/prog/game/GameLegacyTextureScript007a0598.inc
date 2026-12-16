//Native 007a0598 from output/garage_texture_script_path_normalization; complete source body and original ownership.
script_007a0598:
    PUSH EDI
script_007a0599:
    PUSH ESI
script_007a059a:
    PUSH EBP
script_007a059b:
    SUB ESP,0xc
script_007a059e:
    MOV ESI,ECX
script_007a05a0:
    TEST ESI,ESI
script_007a05a2:
    JZ script_007a07d8
script_007a05a8:
    MOV EDI,ESI
script_007a05aa:
    XOR EAX,EAX
script_007a05ac:
    MOV DH,byte ptr [EDI]
script_007a05ae:
    MOV ECX,EDI
script_007a05b0:
    TEST DH,DH
script_007a05b2:
    JZ script_007a05bc
script_007a05b4:
    INC ECX
script_007a05b5:
    INC EAX
script_007a05b6:
    MOV DL,byte ptr [ECX]
script_007a05b8:
    TEST DL,DL
script_007a05ba:
    JNZ script_007a05b4
script_007a05bc:
    MOV EBP,EAX
script_007a05be:
    XOR EAX,EAX
script_007a05c0:
    XOR EDX,EDX
script_007a05c2:
    TEST EBP,EBP
script_007a05c4:
    JLE script_007a05fe
script_007a05c6:
    MOVZX ECX,byte ptr [EDX + ESI*0x1]
script_007a05ca:
    CMP ECX,0x20
script_007a05cd:
    JZ script_007a05de
script_007a05cf:
    CMP ECX,0x9
script_007a05d2:
    JZ script_007a05de
script_007a05d4:
    CMP ECX,0xa
script_007a05d7:
    JZ script_007a05de
script_007a05d9:
    CMP ECX,0xd
script_007a05dc:
    JNZ script_007a05e3
script_007a05de:
    INC EDX
script_007a05df:
    CMP EDX,EBP
script_007a05e1:
    JL script_007a05c6
script_007a05e3:
    TEST EDX,EDX
script_007a05e5:
    JLE script_007a05fe
script_007a05e7:
    SUB EBP,EDX
script_007a05e9:
    ADD EDX,ESI
script_007a05eb:
    LEA ECX,[EBP + 0x1]
script_007a05ee:
    PUSH ECX
script_007a05ef:
    PUSH EDX
script_007a05f0:
    PUSH ESI
script_007a05f1:
    CALL scriptCopyBytes
script_007a05f6:
    ADD ESP,0xc
script_007a05f9:
    MOV EAX,0x1
script_007a05fe:
    LEA ECX,[EBP + -0x1]
script_007a0601:
    MOV EDX,ECX
script_007a0603:
    TEST ECX,ECX
script_007a0605:
    JL script_007a0624
script_007a0607:
    MOVZX EDI,byte ptr [EDX + ESI*0x1]
script_007a060b:
    CMP EDI,0x20
script_007a060e:
    JZ script_007a061f
script_007a0610:
    CMP EDI,0x9
script_007a0613:
    JZ script_007a061f
script_007a0615:
    CMP EDI,0xa
script_007a0618:
    JZ script_007a061f
script_007a061a:
    CMP EDI,0xd
script_007a061d:
    JNZ script_007a0624
script_007a061f:
    DEC EDX
script_007a0620:
    TEST EDX,EDX
script_007a0622:
    JGE script_007a0607
script_007a0624:
    CMP EDX,ECX
script_007a0626:
    JGE script_007a0635
script_007a0628:
    LEA EBP,[EDX + 0x1]
script_007a062b:
    MOV EAX,0x1
script_007a0630:
    MOV byte ptr [EBP + ESI*0x1],0x0
script_007a0635:
    XOR ECX,ECX
script_007a0637:
    TEST EBP,EBP
script_007a0639:
    JLE script_007a0959
script_007a063f:
    CMP EBP,0x6
script_007a0642:
    JL script_007a0691
script_007a0644:
    LEA EDX,[EBP + -0x6]
script_007a0647:
    MOVZX EDI,byte ptr [ECX + ESI*0x1]
script_007a064b:
    CMP EDI,0x22
script_007a064e:
    JZ script_007a0959
script_007a0654:
    INC ECX
script_007a0655:
    MOVZX EDI,byte ptr [ECX + ESI*0x1]
script_007a0659:
    CMP EDI,0x22
script_007a065c:
    JZ script_007a0959
script_007a0662:
    INC ECX
script_007a0663:
    MOVZX EDI,byte ptr [ECX + ESI*0x1]
script_007a0667:
    CMP EDI,0x22
script_007a066a:
    JZ script_007a0959
script_007a0670:
    INC ECX
script_007a0671:
    MOVZX EDI,byte ptr [ECX + ESI*0x1]
script_007a0675:
    CMP EDI,0x22
script_007a0678:
    JZ script_007a0959
script_007a067e:
    INC ECX
script_007a067f:
    MOVZX EDI,byte ptr [ECX + ESI*0x1]
script_007a0683:
    CMP EDI,0x22
script_007a0686:
    JZ script_007a0959
script_007a068c:
    INC ECX
script_007a068d:
    CMP ECX,EDX
script_007a068f:
    JLE script_007a0647
script_007a0691:
    MOVZX EDX,byte ptr [ECX + ESI*0x1]
script_007a0695:
    CMP EDX,0x22
script_007a0698:
    JZ script_007a0959
script_007a069e:
    INC ECX
script_007a069f:
    CMP ECX,EBP
script_007a06a1:
    JGE script_007a0747
script_007a06a7:
    MOVZX EDX,byte ptr [ECX + ESI*0x1]
script_007a06ab:
    CMP EDX,0x22
script_007a06ae:
    JNZ script_007a069e
script_007a06b0:
    LEA EDI,[ECX + 0x1]
script_007a06b3:
    CMP EDI,EBP
script_007a06b5:
    JGE script_007a0747
script_007a06bb:
    MOV EDX,EBP
script_007a06bd:
    SUB EDX,EDI
script_007a06bf:
    CMP EDX,0x6
script_007a06c2:
    JL script_007a094b
script_007a06c8:
    MOVZX EDX,byte ptr [EDI + ESI*0x1]
script_007a06cc:
    CMP EDX,0x22
script_007a06cf:
    JZ script_007a0712
script_007a06d1:
    INC EDI
script_007a06d2:
    MOVZX EDX,byte ptr [EDI + ESI*0x1]
script_007a06d6:
    CMP EDX,0x22
script_007a06d9:
    JZ script_007a070e
script_007a06db:
    INC EDI
script_007a06dc:
    MOVZX EDX,byte ptr [EDI + ESI*0x1]
script_007a06e0:
    CMP EDX,0x22
script_007a06e3:
    JZ script_007a070e
script_007a06e5:
    INC EDI
script_007a06e6:
    MOVZX EDX,byte ptr [EDI + ESI*0x1]
script_007a06ea:
    CMP EDX,0x22
script_007a06ed:
    JZ script_007a070e
script_007a06ef:
    INC EDI
script_007a06f0:
    MOVZX EDX,byte ptr [EDI + ESI*0x1]
script_007a06f4:
    CMP EDX,0x22
script_007a06f7:
    JZ script_007a070e
script_007a06f9:
    INC EDI
script_007a06fa:
    LEA EDX,[EBP + -0x6]
script_007a06fd:
    CMP EDI,EDX
script_007a06ff:
    JG script_007a0927
script_007a0705:
    MOVZX EDX,byte ptr [EDI + ESI*0x1]
script_007a0709:
    CMP EDX,0x22
script_007a070c:
    JNZ script_007a06d1
script_007a070e:
    CMP EDI,EBP
script_007a0710:
    JGE script_007a0747
script_007a0712:
    LEA EAX,[ESI + ECX*0x1]
script_007a0715:
    LEA EDX,[ESI + ECX*0x1 + 0x1]
script_007a0719:
    NEG ECX
script_007a071b:
    ADD ECX,EBP
script_007a071d:
    PUSH ECX
script_007a071e:
    PUSH EDX
script_007a071f:
    PUSH EAX
script_007a0720:
    CALL scriptCopyBytes
script_007a0725:
    LEA EDX,[EDI + -0x1]
script_007a0728:
    LEA EDI,[ESI + EDI*0x1 + -0x1]
script_007a072c:
    LEA ECX,[EDI + 0x1]
script_007a072f:
    NEG EDX
script_007a0731:
    ADD EDX,EBP
script_007a0733:
    DEC EDX
script_007a0734:
    PUSH EDX
script_007a0735:
    PUSH ECX
script_007a0736:
    PUSH EDI
script_007a0737:
    CALL scriptCopyBytes
script_007a073c:
    ADD ESP,0x18
script_007a073f:
    ADD EBP,-0x2
script_007a0742:
    MOV EAX,0x1
script_007a0747:
    TEST EAX,EAX
script_007a0749:
    JNZ script_007a05be
script_007a074f:
    MOV EDX,0x1
script_007a0754:
    CMP EBP,0x1
script_007a0757:
    JLE script_007a076b
script_007a0759:
    MOVZX ECX,byte ptr [EDX + ESI*0x1]
script_007a075d:
    CMP ECX,0x5c
script_007a0760:
    JNZ script_007a0766
script_007a0762:
    MOV byte ptr [EDX + ESI*0x1],0x2f
script_007a0766:
    INC EDX
script_007a0767:
    CMP EDX,EBP
script_007a0769:
    JL script_007a0759
script_007a076b:
    MOV EDI,0x1
script_007a0770:
    CMP EBP,0x1
script_007a0773:
    JLE script_007a0789
script_007a0775:
    LEA EDX,[ESI + EDI*0x1]
script_007a0778:
    MOVZX ECX,byte ptr [EDX]
script_007a077b:
    CMP ECX,0x2f
script_007a077e:
    JZ script_007a0900
script_007a0784:
    INC EDI
script_007a0785:
    CMP EDI,EBP
script_007a0787:
    JL script_007a0775
script_007a0789:
    TEST EBP,EBP
script_007a078b:
    JLE script_007a0799
script_007a078d:
    MOVZX EDX,byte ptr [ESI]
script_007a0790:
    CMP EDX,0x2e
script_007a0793:
    JZ script_007a08cd
script_007a0799:
    MOV EDI,0x1
script_007a079e:
    CMP EBP,0x1
script_007a07a1:
    JLE script_007a07b7
script_007a07a3:
    LEA ECX,[ESI + EDI*0x1]
script_007a07a6:
    MOVZX EDX,byte ptr [ECX]
script_007a07a9:
    CMP EDX,0x2e
script_007a07ac:
    JZ script_007a0881
script_007a07b2:
    INC EDI
script_007a07b3:
    CMP EDI,EBP
script_007a07b5:
    JL script_007a07a3
script_007a07b7:
    MOV EDI,0x2
script_007a07bc:
    CMP EBP,0x2
script_007a07bf:
    JLE script_007a07d8
script_007a07c1:
    MOV dword ptr [ESP],EBX
script_007a07c4:
    LEA ECX,[ESI + EDI*0x1]
script_007a07c7:
    MOVZX EDX,byte ptr [ECX + -0x2]
script_007a07cb:
    CMP EDX,0x2f
script_007a07ce:
    JZ script_007a07df
script_007a07d0:
    INC EDI
script_007a07d1:
    CMP EDI,EBP
script_007a07d3:
    JL script_007a07c4
script_007a07d5:
    MOV EBX,dword ptr [ESP]
script_007a07d8:
    ADD ESP,0xc
script_007a07db:
    POP EBP
script_007a07dc:
    POP ESI
script_007a07dd:
    POP EDI
script_007a07de:
    RET
script_007a07df:
    MOVZX EDX,byte ptr [EDI + ESI*0x1 + -0x1]
script_007a07e4:
    CMP EDX,0x2e
script_007a07e7:
    JNZ script_007a07d0
script_007a07e9:
    MOVZX EDX,byte ptr [EDI + ESI*0x1]
script_007a07ed:
    CMP EDX,0x2e
script_007a07f0:
    JNZ script_007a07d0
script_007a07f2:
    MOVZX ECX,byte ptr [ECX + 0x1]
script_007a07f6:
    CMP ECX,0x2f
script_007a07f9:
    JZ script_007a07ff
script_007a07fb:
    TEST ECX,ECX
script_007a07fd:
    JNZ script_007a07d0
script_007a07ff:
    LEA EBX,[EDI + -0x3]
script_007a0802:
    TEST EBX,EBX
script_007a0804:
    JL script_007a0819
script_007a0806:
    MOVZX EDX,byte ptr [EBX + ESI*0x1]
script_007a080a:
    CMP EDX,0x2f
script_007a080d:
    JZ script_007a0819
script_007a080f:
    CMP EDX,0x3a
script_007a0812:
    JZ script_007a0819
script_007a0814:
    DEC EBX
script_007a0815:
    TEST EBX,EBX
script_007a0817:
    JGE script_007a0806
script_007a0819:
    INC EBX
script_007a081a:
    LEA EDX,[EDI + -0x2]
script_007a081d:
    CMP EBX,EDX
script_007a081f:
    JGE script_007a07d0
script_007a0821:
    MOV EDX,EDI
script_007a0823:
    SUB EDX,EBX
script_007a0825:
    MOV dword ptr [ESP + 0x4],EDX
script_007a0829:
    LEA EDX,[EDX + 0x1]
script_007a082c:
    CMP EDX,0x5
script_007a082f:
    JZ script_007a0863
script_007a0831:
    LEA EDI,[ESI + EBX*0x1]
script_007a0834:
    MOV dword ptr [ESP + 0x8],EDI
script_007a0838:
    CMP ECX,0x2f
script_007a083b:
    JNZ script_007a0844
script_007a083d:
    MOV EDX,dword ptr [ESP + 0x4]
script_007a0841:
    LEA EDX,[EDX + 0x2]
script_007a0844:
    SUB EBP,EDX
script_007a0846:
    MOV EDI,dword ptr [ESP + 0x8]
script_007a084a:
    ADD EDX,EDI
script_007a084c:
    MOV ECX,EBP
script_007a084e:
    SUB ECX,EBX
script_007a0850:
    INC ECX
script_007a0851:
    PUSH ECX
script_007a0852:
    PUSH EDX
script_007a0853:
    PUSH EDI
script_007a0854:
    CALL scriptCopyBytes
script_007a0859:
    ADD ESP,0xc
script_007a085c:
    MOV EDI,EBX
script_007a085e:
    JMP script_007a07d0
script_007a0863:
    LEA EAX,[ESI + EBX*0x1]
script_007a0866:
    MOV dword ptr [ESP + 0x8],EAX
script_007a086a:
    MOVZX EAX,byte ptr [EAX]
script_007a086d:
    CMP EAX,0x2e
script_007a0870:
    JNZ script_007a0838
script_007a0872:
    MOVZX EAX,byte ptr [EBX + ESI*0x1 + 0x1]
script_007a0877:
    CMP EAX,0x2e
script_007a087a:
    JNZ script_007a0838
script_007a087c:
    JMP script_007a07d0
script_007a0881:
    MOVZX EDX,byte ptr [ECX + -0x1]
script_007a0885:
    CMP EDX,0x2f
script_007a0888:
    JZ script_007a0893
script_007a088a:
    CMP EDX,0x3a
script_007a088d:
    JNZ script_007a07b2
script_007a0893:
    MOVZX EAX,byte ptr [ECX + 0x1]
script_007a0897:
    CMP EAX,0x2f
script_007a089a:
    JZ script_007a08a4
script_007a089c:
    TEST EAX,EAX
script_007a089e:
    JNZ script_007a07b2
script_007a08a4:
    MOV EDX,0x1
script_007a08a9:
    CMP EAX,0x2f
script_007a08ac:
    JNZ script_007a08b3
script_007a08ae:
    MOV EDX,0x2
script_007a08b3:
    SUB EBP,EDX
script_007a08b5:
    ADD EDX,ECX
script_007a08b7:
    MOV EAX,EBP
script_007a08b9:
    SUB EAX,EDI
script_007a08bb:
    INC EAX
script_007a08bc:
    PUSH EAX
script_007a08bd:
    PUSH EDX
script_007a08be:
    PUSH ECX
script_007a08bf:
    CALL scriptCopyBytes
script_007a08c4:
    ADD ESP,0xc
script_007a08c7:
    DEC EDI
script_007a08c8:
    JMP script_007a07b2
script_007a08cd:
    MOVZX EDX,byte ptr [ESI + 0x1]
script_007a08d1:
    CMP EDX,0x2e
script_007a08d4:
    JZ script_007a0799
script_007a08da:
    MOV EAX,0x1
script_007a08df:
    CMP EDX,0x2f
script_007a08e2:
    JNZ script_007a08e9
script_007a08e4:
    MOV EAX,0x2
script_007a08e9:
    SUB EBP,EAX
script_007a08eb:
    ADD EAX,ESI
script_007a08ed:
    LEA EDX,[EBP + 0x1]
script_007a08f0:
    PUSH EDX
script_007a08f1:
    PUSH EAX
script_007a08f2:
    PUSH ESI
script_007a08f3:
    CALL scriptCopyBytes
script_007a08f8:
    ADD ESP,0xc
script_007a08fb:
    JMP script_007a0799
script_007a0900:
    MOVZX ECX,byte ptr [EDI + ESI*0x1 + -0x1]
script_007a0905:
    CMP ECX,0x2f
script_007a0908:
    JNZ script_007a0784
script_007a090e:
    LEA EAX,[EDX + 0x1]
script_007a0911:
    MOV ECX,EBP
script_007a0913:
    SUB ECX,EDI
script_007a0915:
    PUSH ECX
script_007a0916:
    PUSH EAX
script_007a0917:
    PUSH EDX
script_007a0918:
    CALL scriptCopyBytes
script_007a091d:
    ADD ESP,0xc
script_007a0920:
    DEC EBP
script_007a0921:
    DEC EDI
script_007a0922:
    JMP script_007a0784
script_007a0927:
    MOVZX EDX,byte ptr [EDI + ESI*0x1]
script_007a092b:
    CMP EDX,0x22
script_007a092e:
    JZ script_007a070e
script_007a0934:
    INC EDI
script_007a0935:
    CMP EDI,EBP
script_007a0937:
    JGE script_007a0747
script_007a093d:
    MOVZX EDX,byte ptr [EDI + ESI*0x1]
script_007a0941:
    CMP EDX,0x22
script_007a0944:
    JNZ script_007a0934
script_007a0946:
    JMP script_007a0712
script_007a094b:
    MOVZX EDX,byte ptr [EDI + ESI*0x1]
script_007a094f:
    CMP EDX,0x22
script_007a0952:
    JNZ script_007a0934
script_007a0954:
    JMP script_007a0712
script_007a0959:
    CMP ECX,EBP
script_007a095b:
    JL script_007a06b0
script_007a0961:
    JMP script_007a0747
