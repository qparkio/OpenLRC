//Native 0056b564 numeric; source only from output/garage_factory_configuration_owners.
fx_0056b58e:
    MOV ESI,dword ptr [EBP + 0x10]
fx_0056b591:
    MOV dword ptr [EBP + -0x14],ECX
fx_0056b594:
    MOV EAX,dword ptr [ECX + 0x4]
fx_0056b597:
    MOV EBX,dword ptr [EAX + 0x4b8]
fx_0056b59d:
    CMP EBX,dword ptr [ECX + 0x98]
fx_0056b5a3:
    JG fx_0056b5af
fx_0056b5a5:
    MOV EAX,ECX
fx_0056b5a7:
    MOV dword ptr [EAX + 0x9c],EBX
fx_0056b5ad:
    JMP fx_0056b5f6
fx_0056b5af:
    MOV EDI,ECX
fx_0056b5b1:
    MOV ECX,dword ptr [EDI + 0xa4]
fx_0056b5b7:
    LEA EDX,[EBX + EBX*0x1]
fx_0056b5ba:
    MOV dword ptr [EBP + -0x40],ECX
fx_0056b5bd:
    ADD EDX,EDX
fx_0056b5bf:
    MOV EAX,dword ptr [ECX]
fx_0056b5c1:
    PUSH EDX
fx_0056b5c2:
    PUSH dword ptr [EDI + 0xa0]
fx_0056b5c8:
    CALL dword ptr [EAX + 0x20]
fx_0056b5cb:
    MOV EDI,EAX
fx_0056b5cd:
    MOV ECX,dword ptr [EBP + -0x40]
fx_0056b5d0:
    MOV EDX,dword ptr [ECX]
fx_0056b5d2:
    PUSH EDI
fx_0056b5d3:
    CALL dword ptr [EDX + 0x8]
fx_0056b5d6:
    TEST EDI,EDI
fx_0056b5d8:
    JZ fx_0056bdc5
fx_0056b5de:
    MOV EDX,dword ptr [EBP + -0x14]
fx_0056b5e1:
    SHR EAX,0x2
fx_0056b5e4:
    MOV dword ptr [EDX + 0x9c],EBX
fx_0056b5ea:
    MOV dword ptr [EDX + 0x98],EAX
fx_0056b5f0:
    MOV dword ptr [EDX + 0xa0],EDI
fx_0056b5f6:
    XOR ECX,ECX
fx_0056b5f8:
    TEST EBX,EBX
fx_0056b5fa:
    JLE fx_0056b613
fx_0056b5fc:
    XOR EDX,EDX
fx_0056b5fe:
    MOV EBX,dword ptr [EBP + -0x14]
fx_0056b601:
    MOV EAX,dword ptr [EBX + 0xa0]
fx_0056b607:
    MOV dword ptr [EAX + ECX*0x4],EDX
fx_0056b60a:
    INC ECX
fx_0056b60b:
    CMP ECX,dword ptr [EBX + 0x9c]
fx_0056b611:
    JL fx_0056b5fe
fx_0056b613:
    PUSH dword ptr [EBP + 0x8]
fx_0056b616:
    MOV ECX,dword ptr [EBP + -0x14]
fx_0056b619:
    CALL effectsConfigureParticles
fx_0056b61e:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b621:
    CMP dword ptr [EAX + 0x20],0x0
fx_0056b625:
    JZ fx_0056b6fb
fx_0056b62b:
    PUSH 0x1
fx_0056b62d:
    MOV ECX,dword ptr [EBP + 0xc]
fx_0056b630:
    PUSH offset effectsText009bff80
fx_0056b635:
    CALL effectsBlockBool
fx_0056b63a:
    MOVZX EAX,AL
fx_0056b63d:
    TEST EAX,EAX
fx_0056b63f:
    JNZ fx_0056b64b
fx_0056b641:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b644:
    MOV dword ptr [EAX + 0x20],0x0
fx_0056b64b:
    PUSH 0x41a00000
fx_0056b650:
    MOV ECX,dword ptr [EBP + 0xc]
fx_0056b653:
    PUSH offset effectsText009dd53c
fx_0056b658:
    CALL effectsBlockReal
fx_0056b65d:
    ADD ESP,-0x8
fx_0056b660:
    FLD dword ptr [effectsConstant008fcb3c]
fx_0056b666:
    FMULP ST(1), ST(0)
fx_0056b668:
    FDIV qword ptr [effectsConstant008fc938]
fx_0056b66e:
    FSTP qword ptr [ESP]
fx_0056b671:
    CALL effectsAtanDouble
fx_0056b676:
    ADD ESP,0x8
fx_0056b679:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b67c:
    FSTP dword ptr [EAX + 0x24]
fx_0056b67f:
    MOV ECX,dword ptr [EBP + 0xc]
fx_0056b682:
    PUSH 0x41a00000
fx_0056b687:
    PUSH offset effectsText009dd544
fx_0056b68c:
    CALL effectsBlockReal
fx_0056b691:
    ADD ESP,-0x8
fx_0056b694:
    FLD dword ptr [effectsConstant008fcb3c]
fx_0056b69a:
    FMULP ST(1), ST(0)
fx_0056b69c:
    FDIV qword ptr [effectsConstant008fc938]
fx_0056b6a2:
    FSTP qword ptr [ESP]
fx_0056b6a5:
    CALL effectsAtanDouble
fx_0056b6aa:
    ADD ESP,0x8
fx_0056b6ad:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b6b0:
    FSTP dword ptr [EAX + 0x28]
fx_0056b6b3:
    MOV ECX,dword ptr [EBP + 0xc]
fx_0056b6b6:
    PUSH 0x40c00000
fx_0056b6bb:
    PUSH offset effectsText009dd550
fx_0056b6c0:
    CALL effectsBlockReal
fx_0056b6c5:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b6c8:
    MOV ECX,dword ptr [EBP + 0xc]
fx_0056b6cb:
    FSTP dword ptr [EAX + 0x2c]
fx_0056b6ce:
    PUSH 0x43480000
fx_0056b6d3:
    PUSH offset effectsText009dd560
fx_0056b6d8:
    CALL effectsBlockReal
fx_0056b6dd:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b6e0:
    MOV ECX,dword ptr [EBP + 0xc]
fx_0056b6e3:
    FSTP dword ptr [EAX + 0x34]
fx_0056b6e6:
    PUSH 0x41300000
fx_0056b6eb:
    PUSH offset effectsText009dd56c
fx_0056b6f0:
    CALL effectsBlockReal
fx_0056b6f5:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b6f8:
    FSTP dword ptr [EAX + 0x30]
fx_0056b6fb:
    PUSH 0x1
fx_0056b6fd:
    MOV ECX,ESI
fx_0056b6ff:
    PUSH offset effectsText009dd578
fx_0056b704:
    CALL effectsBlockBool
fx_0056b709:
    MOV EDX,dword ptr [EBP + -0x14]
fx_0056b70c:
    MOV ECX,ESI
fx_0056b70e:
    MOV byte ptr [EDX + 0xa8],AL
fx_0056b714:
    PUSH 0x0
fx_0056b716:
    PUSH offset effectsText009dd580
fx_0056b71b:
    CALL effectsBlockReal
fx_0056b720:
    MOV EDX,dword ptr [EBP + -0x14]
fx_0056b723:
    MOV ECX,ESI
fx_0056b725:
    FNSTCW word ptr [EBP + -0x6c]
fx_0056b728:
    MOVZX EAX,word ptr [EBP + -0x6c]
fx_0056b72c:
    OR EAX,0xc00
fx_0056b731:
    MOV dword ptr [EBP + -0x64],EAX
fx_0056b734:
    FLDCW word ptr [EBP + -0x64]
fx_0056b737:
    FISTP dword ptr [EDX + 0xac]
fx_0056b73d:
    FLDCW word ptr [EBP + -0x6c]
fx_0056b740:
    PUSH 0x0
fx_0056b742:
    PUSH offset effectsText009dd590
fx_0056b747:
    CALL effectsBlockReal
fx_0056b74c:
    MOV EDX,dword ptr [EBP + -0x14]
fx_0056b74f:
    MOV ECX,ESI
fx_0056b751:
    FNSTCW word ptr [EBP + -0x6c]
fx_0056b754:
    MOVZX EAX,word ptr [EBP + -0x6c]
fx_0056b758:
    OR EAX,0xc00
fx_0056b75d:
    MOV dword ptr [EBP + -0x64],EAX
fx_0056b760:
    FLDCW word ptr [EBP + -0x64]
fx_0056b763:
    FISTP dword ptr [EDX + 0xb0]
fx_0056b769:
    FLDCW word ptr [EBP + -0x6c]
fx_0056b76c:
    PUSH 0x44ed8000
fx_0056b771:
    PUSH offset effectsText009dd5a0
fx_0056b776:
    CALL effectsBlockReal
fx_0056b77b:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b77e:
    MOV ECX,ESI
fx_0056b780:
    FSTP dword ptr [EAX + 0xb4]
fx_0056b786:
    PUSH 0x44fa0000
fx_0056b78b:
    PUSH offset effectsText009dd5ac
fx_0056b790:
    CALL effectsBlockReal
fx_0056b795:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b798:
    MOV ECX,ESI
fx_0056b79a:
    FSTP dword ptr [EAX + 0xb8]
fx_0056b7a0:
    PUSH 0x3f800000
fx_0056b7a5:
    PUSH offset effectsText009dd5b8
fx_0056b7aa:
    CALL effectsBlockReal
fx_0056b7af:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b7b2:
    MOV ECX,ESI
fx_0056b7b4:
    FSTP dword ptr [EAX + 0xbc]
fx_0056b7ba:
    PUSH 0x41200000
fx_0056b7bf:
    PUSH offset effectsText009dd5c4
fx_0056b7c4:
    CALL effectsBlockReal
fx_0056b7c9:
    MOV EDI,dword ptr [EBP + -0x14]
fx_0056b7cc:
    MOV EAX,0x60
fx_0056b7d1:
    LEA EDX,[EBP - 0xd8]
fx_0056b7d7:
    FSTP dword ptr [EDI + 0xc0]
fx_0056b7dd:
    MOV ECX,ESI
fx_0056b7df:
    MOV byte ptr [EBP - 0xa0],AL
fx_0056b7e5:
    MOV byte ptr [EBP - 0x9f],AL
fx_0056b7eb:
    MOV byte ptr [EBP - 0x9e],AL
fx_0056b7f1:
    MOV byte ptr [EBP - 0x9d],0xc8
fx_0056b7f8:
    PUSH dword ptr [EBP - 0xa0]
fx_0056b7fe:
    PUSH offset effectsText009dd5d0
fx_0056b803:
    PUSH EDX
fx_0056b804:
    CALL effectsBlockColor
fx_0056b809:
    MOV EDI,dword ptr [EBP - 0xd8]
fx_0056b80f:
    MOV EAX,EDI
fx_0056b811:
    SHR EAX,0x10
fx_0056b814:
    FLD dword ptr [effectsConstant008fcb5c]
fx_0056b81a:
    MOVZX EAX,AL
fx_0056b81d:
    MOV EDX,EDI
fx_0056b81f:
    MOV dword ptr [EBP + -0x5c],EAX
fx_0056b822:
    SHR EDX,0x8
fx_0056b825:
    MOVZX EDX,DL
fx_0056b828:
    FILD dword ptr [EBP + -0x5c]
fx_0056b82b:
    FDIV st(0), ST(1)
fx_0056b82d:
    MOV EBX,EDI
fx_0056b82f:
    AND EBX,0xff
fx_0056b835:
    MOV dword ptr [EBP + -0x5c],EDX
fx_0056b838:
    SHR EDI,0x18
fx_0056b83b:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b83e:
    FILD dword ptr [EBP + -0x5c]
fx_0056b841:
    FDIV st(0), ST(2)
fx_0056b843:
    MOV ECX,ESI
fx_0056b845:
    MOV dword ptr [EBP + -0x5c],EBX
fx_0056b848:
    FILD dword ptr [EBP + -0x5c]
fx_0056b84b:
    FDIV st(0), ST(3)
fx_0056b84d:
    MOV dword ptr [EBP + -0x5c],EDI
fx_0056b850:
    FILD dword ptr [EBP + -0x5c]
fx_0056b853:
    FDIVRP ST(4), ST(0)
fx_0056b855:
    FXCH ST(2)
fx_0056b857:
    FSTP dword ptr [EAX + 0xc4]
fx_0056b85d:
    FSTP dword ptr [EAX + 0xc8]
fx_0056b863:
    FSTP dword ptr [EAX + 0xcc]
fx_0056b869:
    FSTP dword ptr [EAX + 0xd0]
fx_0056b86f:
    MOV EAX,0x20
fx_0056b874:
    MOV byte ptr [EBP - 0xa4],AL
fx_0056b87a:
    MOV byte ptr [EBP - 0xa3],AL
fx_0056b880:
    MOV byte ptr [EBP - 0xa2],AL
fx_0056b886:
    MOV byte ptr [EBP - 0xa1],0xff
fx_0056b88d:
    LEA EAX,[EBP - 0xdc]
fx_0056b893:
    PUSH dword ptr [EBP - 0xa4]
fx_0056b899:
    PUSH offset effectsText009dd5dc
fx_0056b89e:
    PUSH EAX
fx_0056b89f:
    CALL effectsBlockColor
fx_0056b8a4:
    MOV EAX,dword ptr [EBP - 0xdc]
fx_0056b8aa:
    MOV EDX,EAX
fx_0056b8ac:
    SHR EDX,0x10
fx_0056b8af:
    FLD dword ptr [effectsConstant008fcb5c]
fx_0056b8b5:
    MOVZX EDX,DL
fx_0056b8b8:
    MOV EBX,EAX
fx_0056b8ba:
    MOV dword ptr [EBP + -0x5c],EDX
fx_0056b8bd:
    SHR EBX,0x8
fx_0056b8c0:
    MOVZX EBX,BL
fx_0056b8c3:
    FILD dword ptr [EBP + -0x5c]
fx_0056b8c6:
    FDIV st(0), ST(1)
fx_0056b8c8:
    MOVZX EDI,AL
fx_0056b8cb:
    MOV dword ptr [EBP + -0x5c],EBX
fx_0056b8ce:
    SHR EAX,0x18
fx_0056b8d1:
    MOV ECX,ESI
fx_0056b8d3:
    FILD dword ptr [EBP + -0x5c]
fx_0056b8d6:
    FDIV st(0), ST(2)
fx_0056b8d8:
    MOV dword ptr [EBP + -0x5c],EDI
fx_0056b8db:
    FILD dword ptr [EBP + -0x5c]
fx_0056b8de:
    FDIV st(0), ST(3)
fx_0056b8e0:
    MOV dword ptr [EBP + -0x5c],EAX
fx_0056b8e3:
    FILD dword ptr [EBP + -0x5c]
fx_0056b8e6:
    FDIVRP ST(4), ST(0)
fx_0056b8e8:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b8eb:
    FXCH ST(2)
fx_0056b8ed:
    FSTP dword ptr [EAX + 0xd4]
fx_0056b8f3:
    FSTP dword ptr [EAX + 0xd8]
fx_0056b8f9:
    FSTP dword ptr [EAX + 0xdc]
fx_0056b8ff:
    FSTP dword ptr [EAX + 0xe0]
fx_0056b905:
    PUSH 0x3dcccccd
fx_0056b90a:
    PUSH offset effectsText009dd5e8
fx_0056b90f:
    CALL effectsBlockReal
fx_0056b914:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b917:
    MOV ECX,ESI
fx_0056b919:
    FSTP dword ptr [EAX + 0xf0]
fx_0056b91f:
    PUSH 0x3f800000
fx_0056b924:
    PUSH offset effectsText009dd5f4
fx_0056b929:
    CALL effectsBlockReal
fx_0056b92e:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b931:
    MOV ECX,dword ptr [EAX + 0x4]
fx_0056b934:
    LEA EDX,[EBP - 0xd4]
fx_0056b93a:
    FSTP dword ptr [EAX + 0xf4]
fx_0056b940:
    MOV dword ptr [EAX + 0xf8],0x0
fx_0056b94a:
    MOV EBX,dword ptr [ECX]
fx_0056b94c:
    PUSH EDX
fx_0056b94d:
    CALL dword ptr [EBX]
fx_0056b94f:
    FLD dword ptr [EBP - 0xc4]
fx_0056b955:
    XOR EBX,EBX
fx_0056b957:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056b95a:
    FLD dword ptr [EBP - 0xd4]
fx_0056b960:
    FMUL st(0), ST(1)
fx_0056b962:
    CMP dword ptr [EAX + 0x4c],0x0
fx_0056b966:
    FST dword ptr [EBP + -0x28]
fx_0056b969:
    FLD dword ptr [EBP - 0xd0]
fx_0056b96f:
    FLD ST(0)
fx_0056b971:
    FMUL dword ptr [EBP - 0xc0]
fx_0056b977:
    FST dword ptr [EBP + -0x2c]
fx_0056b97a:
    FLD dword ptr [EBP - 0xc8]
fx_0056b980:
    FLD ST(0)
fx_0056b982:
    FMUL dword ptr [EBP - 0xb8]
fx_0056b988:
    FST dword ptr [EBP + -0x24]
fx_0056b98b:
    FLD dword ptr [EBP - 0xb4]
fx_0056b991:
    FMULP ST(5), ST(0)
fx_0056b993:
    FLD dword ptr [EBP - 0xbc]
fx_0056b999:
    FLD ST(0)
fx_0056b99b:
    FMULP ST(4), ST(0)
fx_0056b99d:
    FXCH ST(3)
fx_0056b99f:
    FADDP ST(5), ST(0)
fx_0056b9a1:
    FLD dword ptr [EBP - 0xcc]
fx_0056b9a7:
    FLD ST(0)
fx_0056b9a9:
    FMULP ST(2), ST(0)
fx_0056b9ab:
    FXCH ST(1)
fx_0056b9ad:
    FADDP ST(5), ST(0)
fx_0056b9af:
    FMUL st(0), ST(5)
fx_0056b9b1:
    FMULP ST(2), ST(0)
fx_0056b9b3:
    FXCH ST(1)
fx_0056b9b5:
    FSUBP ST(3), ST(0)
fx_0056b9b7:
    FLD ST(1)
fx_0056b9b9:
    FMULP ST(1), ST(0)
fx_0056b9bb:
    FLD ST(3)
fx_0056b9bd:
    FLD dword ptr [EBP - 0xb4]
fx_0056b9c3:
    FMUL ST(2), ST(0)
fx_0056b9c5:
    FXCH ST(2)
fx_0056b9c7:
    FSUBP ST(4), ST(0)
fx_0056b9c9:
    FLD dword ptr [EBP - 0xc0]
fx_0056b9cf:
    FLD ST(0)
fx_0056b9d1:
    FXCH ST(2)
fx_0056b9d3:
    FMUL st(0), ST(3)
fx_0056b9d5:
    FLD dword ptr [EBP - 0xb8]
fx_0056b9db:
    FMUL ST(3), ST(0)
fx_0056b9dd:
    FXCH ST(5)
fx_0056b9df:
    FCHS
fx_0056b9e1:
    FXCH ST(3)
fx_0056b9e3:
    FMUL dword ptr [EBP - 0xd4]
fx_0056b9e9:
    FSUBP ST(6), ST(0)
fx_0056b9eb:
    FLD ST(4)
fx_0056b9ed:
    FMUL st(0), ST(2)
fx_0056b9ef:
    FSUBP ST(1), ST(0)
fx_0056b9f1:
    FDIV st(0), ST(5)
fx_0056b9f3:
    FSTP dword ptr [EBP + -0x38]
fx_0056b9f6:
    FXCH ST(1)
fx_0056b9f8:
    FMUL st(0), ST(2)
fx_0056b9fa:
    FLD dword ptr [EBP - 0xcc]
fx_0056ba00:
    FMUL ST(4), ST(0)
fx_0056ba02:
    FXCH ST(4)
fx_0056ba04:
    FADDP ST(1), ST(0)
fx_0056ba06:
    FDIV st(0), ST(4)
fx_0056ba08:
    FXCH ST(3)
fx_0056ba0a:
    FMUL ST(5), ST(0)
fx_0056ba0c:
    FXCH ST(3)
fx_0056ba0e:
    FSTP dword ptr [EBP + -0x34]
fx_0056ba11:
    FLD dword ptr [EBP + -0x2c]
fx_0056ba14:
    FSUBRP ST(5), ST(0)
fx_0056ba16:
    FXCH ST(3)
fx_0056ba18:
    FDIV ST(4), ST(0)
fx_0056ba1a:
    FXCH ST(4)
fx_0056ba1c:
    FSTP dword ptr [EBP + -0x2c]
fx_0056ba1f:
    FLD dword ptr [EBP - 0xc8]
fx_0056ba25:
    FLD ST(0)
fx_0056ba27:
    FCHS
fx_0056ba29:
    FMUL st(0), ST(2)
fx_0056ba2b:
    FLD dword ptr [EBP - 0xbc]
fx_0056ba31:
    FLD ST(0)
fx_0056ba33:
    FMUL st(0), ST(6)
fx_0056ba35:
    FADDP ST(2), ST(0)
fx_0056ba37:
    FXCH ST(1)
fx_0056ba39:
    FDIV st(0), ST(6)
fx_0056ba3b:
    FSTP dword ptr [EBP + -0x30]
fx_0056ba3e:
    FLD ST(0)
fx_0056ba40:
    FMUL st(0), ST(4)
fx_0056ba42:
    FLD dword ptr [EBP - 0xd4]
fx_0056ba48:
    FMUL ST(4), ST(0)
fx_0056ba4a:
    FXCH ST(1)
fx_0056ba4c:
    FSUBP ST(4), ST(0)
fx_0056ba4e:
    FXCH ST(3)
fx_0056ba50:
    FDIV st(0), ST(6)
fx_0056ba52:
    FXCH ST(3)
fx_0056ba54:
    FCHS
fx_0056ba56:
    FMUL ST(5), ST(0)
fx_0056ba58:
    FXCH ST(3)
fx_0056ba5a:
    FST dword ptr [EBP + -0x1c]
fx_0056ba5d:
    FXCH ST(2)
fx_0056ba5f:
    FMUL ST(4), ST(0)
fx_0056ba61:
    FXCH ST(4)
fx_0056ba63:
    FADDP ST(5), ST(0)
fx_0056ba65:
    FXCH ST(4)
fx_0056ba67:
    FDIV st(0), ST(5)
fx_0056ba69:
    FST dword ptr [EBP + -0x20]
fx_0056ba6c:
    FLD dword ptr [EBP - 0xc4]
fx_0056ba72:
    FMUL st(0), ST(5)
fx_0056ba74:
    FLD dword ptr [EBP + -0x24]
fx_0056ba77:
    FSUBRP ST(1), ST(0)
fx_0056ba79:
    FDIV st(0), ST(6)
fx_0056ba7b:
    FST dword ptr [EBP + -0x24]
fx_0056ba7e:
    FXCH ST(3)
fx_0056ba80:
    FMUL dword ptr [EBP - 0xb8]
fx_0056ba86:
    FLD dword ptr [EBP - 0xd0]
fx_0056ba8c:
    FMUL ST(6), ST(0)
fx_0056ba8e:
    FXCH ST(6)
fx_0056ba90:
    FADDP ST(1), ST(0)
fx_0056ba92:
    FDIV st(0), ST(6)
fx_0056ba94:
    FXCH ST(5)
fx_0056ba96:
    FMULP ST(4), ST(0)
fx_0056ba98:
    FXCH ST(4)
fx_0056ba9a:
    FST dword ptr [EBP + -0x18]
fx_0056ba9d:
    FLD dword ptr [EBP + -0x28]
fx_0056baa0:
    FSUBRP ST(4), ST(0)
fx_0056baa2:
    FXCH ST(5)
fx_0056baa4:
    FDIVP ST(3), ST(0)
fx_0056baa6:
    FXCH ST(2)
fx_0056baa8:
    FST dword ptr [EBP + -0x28]
fx_0056baab:
    FLD dword ptr [EBP - 0xa8]
fx_0056bab1:
    FCHS
fx_0056bab3:
    FLD ST(0)
fx_0056bab5:
    FMULP ST(3), ST(0)
fx_0056bab7:
    FLD dword ptr [EBP - 0xac]
fx_0056babd:
    FCHS
fx_0056babf:
    FLD ST(0)
fx_0056bac1:
    FMUL dword ptr [EBP + -0x30]
fx_0056bac4:
    FADDP ST(4), ST(0)
fx_0056bac6:
    FLD dword ptr [EBP + -0x38]
fx_0056bac9:
    FCHS
fx_0056bacb:
    FMUL dword ptr [EBP - 0xb0]
fx_0056bad1:
    FADDP ST(4), ST(0)
fx_0056bad3:
    FLD ST(1)
fx_0056bad5:
    FXCH ST(4)
fx_0056bad7:
    FSTP dword ptr [EBP + -0x48]
fx_0056bada:
    FXCH ST(6)
fx_0056badc:
    FMULP ST(3), ST(0)
fx_0056bade:
    FLD ST(5)
fx_0056bae0:
    FMULP ST(4), ST(0)
fx_0056bae2:
    FXCH ST(3)
fx_0056bae4:
    FADDP ST(2), ST(0)
fx_0056bae6:
    FMULP ST(2), ST(0)
fx_0056bae8:
    FLD dword ptr [EBP + -0x34]
fx_0056baeb:
    FCHS
fx_0056baed:
    FXCH ST(3)
fx_0056baef:
    FMULP ST(4), ST(0)
fx_0056baf1:
    FXCH ST(2)
fx_0056baf3:
    FMUL dword ptr [EBP - 0xb0]
fx_0056baf9:
    FADDP ST(2), ST(0)
fx_0056bafb:
    FADDP ST(2), ST(0)
fx_0056bafd:
    FSTP dword ptr [EBP + -0x44]
fx_0056bb00:
    FLD dword ptr [EBP + -0x2c]
fx_0056bb03:
    FCHS
fx_0056bb05:
    FMUL dword ptr [EBP - 0xb0]
fx_0056bb0b:
    FADDP ST(1), ST(0)
fx_0056bb0d:
    FSTP dword ptr [EBP + -0x3c]
fx_0056bb10:
    JLE fx_0056bd14
fx_0056bb16:
    MOV ECX,dword ptr [EBP + -0x14]
fx_0056bb19:
    MOV EAX,dword ptr [ECX + 0x50]
fx_0056bb1c:
    LEA EDX,[EBX + EBX*0x1]
fx_0056bb1f:
    ADD EDX,EDX
fx_0056bb21:
    SUB EDX,EBX
fx_0056bb23:
    ADD EDX,EDX
fx_0056bb25:
    FLD dword ptr [EAX + EDX*0x8]
fx_0056bb28:
    INC EBX
fx_0056bb29:
    FLD dword ptr [EAX + EDX*0x8 + 0x4]
fx_0056bb2d:
    FLD dword ptr [EBP + -0x38]
fx_0056bb30:
    FLD ST(0)
fx_0056bb32:
    FMUL st(0), ST(3)
fx_0056bb34:
    FLD dword ptr [EBP + -0x30]
fx_0056bb37:
    FLD ST(0)
fx_0056bb39:
    FMUL st(0), ST(4)
fx_0056bb3b:
    FADDP ST(2), ST(0)
fx_0056bb3d:
    FLD dword ptr [EBP + -0x24]
fx_0056bb40:
    FLD ST(0)
fx_0056bb42:
    FLD ST(1)
fx_0056bb44:
    FXCH ST(1)
fx_0056bb46:
    FMUL dword ptr [EAX + EDX*0x8 + 0x8]
fx_0056bb4a:
    FADDP ST(4), ST(0)
fx_0056bb4c:
    FLD ST(2)
fx_0056bb4e:
    FXCH ST(4)
fx_0056bb50:
    FSTP dword ptr [EBP - 0x9c]
fx_0056bb56:
    FLD ST(4)
fx_0056bb58:
    MOV ESI,dword ptr [EBP - 0x9c]
fx_0056bb5e:
    FMUL dword ptr [EAX + EDX*0x8 + 0xc]
fx_0056bb62:
    FXCH ST(4)
fx_0056bb64:
    FMUL dword ptr [EAX + EDX*0x8 + 0x10]
fx_0056bb68:
    FADDP ST(4), ST(0)
fx_0056bb6a:
    FLD ST(1)
fx_0056bb6c:
    FMUL dword ptr [EAX + EDX*0x8 + 0x14]
fx_0056bb70:
    FADDP ST(4), ST(0)
fx_0056bb72:
    FLD ST(2)
fx_0056bb74:
    FXCH ST(4)
fx_0056bb76:
    FSTP dword ptr [EBP - 0x90]
fx_0056bb7c:
    FLD ST(4)
fx_0056bb7e:
    FMUL dword ptr [EAX + EDX*0x8 + 0x18]
fx_0056bb82:
    FXCH ST(4)
fx_0056bb84:
    FMUL dword ptr [EAX + EDX*0x8 + 0x1c]
fx_0056bb88:
    FADDP ST(4), ST(0)
fx_0056bb8a:
    FLD dword ptr [EAX + EDX*0x8 + 0x20]
fx_0056bb8e:
    FMUL ST(1), ST(0)
fx_0056bb90:
    FXCH ST(1)
fx_0056bb92:
    FADDP ST(4), ST(0)
fx_0056bb94:
    FXCH ST(3)
fx_0056bb96:
    FSTP dword ptr [EBP - 0x84]
fx_0056bb9c:
    FLD dword ptr [EAX + EDX*0x8 + 0x24]
fx_0056bba0:
    FMUL ST(4), ST(0)
fx_0056bba2:
    FXCH ST(4)
fx_0056bba4:
    FADD dword ptr [EBP + -0x48]
fx_0056bba7:
    FXCH ST(2)
fx_0056bba9:
    FMUL dword ptr [EAX + EDX*0x8 + 0x28]
fx_0056bbad:
    FADDP ST(2), ST(0)
fx_0056bbaf:
    FMUL dword ptr [EAX + EDX*0x8 + 0x2c]
fx_0056bbb3:
    FADDP ST(1), ST(0)
fx_0056bbb5:
    FSTP dword ptr [EBP + -0x78]
fx_0056bbb8:
    FLD dword ptr [EBP + -0x34]
fx_0056bbbb:
    FLD ST(0)
fx_0056bbbd:
    FMULP ST(5), ST(0)
fx_0056bbbf:
    FLD dword ptr [EBP + -0x1c]
fx_0056bbc2:
    FLD ST(0)
fx_0056bbc4:
    FMULP ST(5), ST(0)
fx_0056bbc6:
    FXCH ST(4)
fx_0056bbc8:
    FADDP ST(5), ST(0)
fx_0056bbca:
    FLD ST(3)
fx_0056bbcc:
    FLD dword ptr [EBP + -0x18]
fx_0056bbcf:
    FLD ST(0)
fx_0056bbd1:
    FMUL dword ptr [EAX + EDX*0x8 + 0x8]
fx_0056bbd5:
    FADDP ST(7), ST(0)
fx_0056bbd7:
    FLD ST(2)
fx_0056bbd9:
    FXCH ST(7)
fx_0056bbdb:
    FSTP dword ptr [EBP - 0x98]
fx_0056bbe1:
    FLD ST(5)
fx_0056bbe3:
    FXCH ST(7)
fx_0056bbe5:
    FMUL dword ptr [EAX + EDX*0x8 + 0xc]
fx_0056bbe9:
    MOV EDI,dword ptr [EBP - 0x98]
fx_0056bbef:
    FXCH ST(7)
fx_0056bbf1:
    FMUL dword ptr [EAX + EDX*0x8 + 0x10]
fx_0056bbf5:
    FADDP ST(7), ST(0)
fx_0056bbf7:
    FLD ST(0)
fx_0056bbf9:
    FMUL dword ptr [EAX + EDX*0x8 + 0x14]
fx_0056bbfd:
    FADDP ST(7), ST(0)
fx_0056bbff:
    FXCH ST(6)
fx_0056bc01:
    FSTP dword ptr [EBP - 0x8c]
fx_0056bc07:
    FLD ST(1)
fx_0056bc09:
    FMUL dword ptr [EAX + EDX*0x8 + 0x18]
fx_0056bc0d:
    FXCH ST(2)
fx_0056bc0f:
    FMUL st(0), ST(4)
fx_0056bc11:
    FLD dword ptr [EAX + EDX*0x8 + 0x1c]
fx_0056bc15:
    FMUL ST(2), ST(0)
fx_0056bc17:
    FXCH ST(2)
fx_0056bc19:
    FADDP ST(3), ST(0)
fx_0056bc1b:
    FLD ST(6)
fx_0056bc1d:
    FMUL st(0), ST(4)
fx_0056bc1f:
    FADDP ST(3), ST(0)
fx_0056bc21:
    FXCH ST(2)
fx_0056bc23:
    FSTP dword ptr [EBP + -0x80]
fx_0056bc26:
    FXCH ST(1)
fx_0056bc28:
    FADD dword ptr [EBP + -0x44]
fx_0056bc2b:
    FXCH ST(4)
fx_0056bc2d:
    FMUL dword ptr [EAX + EDX*0x8 + 0x28]
fx_0056bc31:
    FADDP ST(4), ST(0)
fx_0056bc33:
    FXCH ST(4)
fx_0056bc35:
    FMUL dword ptr [EAX + EDX*0x8 + 0x2c]
fx_0056bc39:
    FADDP ST(3), ST(0)
fx_0056bc3b:
    FXCH ST(2)
fx_0056bc3d:
    FSTP dword ptr [EBP + -0x74]
fx_0056bc40:
    FLD dword ptr [EBP + -0x2c]
fx_0056bc43:
    FMUL ST(1), ST(0)
fx_0056bc45:
    FLD dword ptr [EAX + EDX*0x8]
fx_0056bc48:
    FMUL st(0), ST(1)
fx_0056bc4a:
    FLD dword ptr [EBP + -0x20]
fx_0056bc4d:
    FMUL ST(5), ST(0)
fx_0056bc4f:
    FLD dword ptr [EAX + EDX*0x8 + 0x4]
fx_0056bc53:
    FMUL st(0), ST(1)
fx_0056bc55:
    FADDP ST(2), ST(0)
fx_0056bc57:
    FLD dword ptr [EBP + -0x28]
fx_0056bc5a:
    FMUL ST(5), ST(0)
fx_0056bc5c:
    FLD dword ptr [EAX + EDX*0x8 + 0x8]
fx_0056bc60:
    FMUL st(0), ST(1)
fx_0056bc62:
    FADDP ST(3), ST(0)
fx_0056bc64:
    FXCH ST(2)
fx_0056bc66:
    FSTP dword ptr [EBP - 0x94]
fx_0056bc6c:
    FLD dword ptr [EAX + EDX*0x8 + 0xc]
fx_0056bc70:
    FMUL st(0), ST(3)
fx_0056bc72:
    FLD dword ptr [EAX + EDX*0x8 + 0x10]
fx_0056bc76:
    FMUL st(0), ST(2)
fx_0056bc78:
    FADDP ST(1), ST(0)
fx_0056bc7a:
    FLD dword ptr [EAX + EDX*0x8 + 0x14]
fx_0056bc7e:
    FMUL st(0), ST(3)
fx_0056bc80:
    FADDP ST(1), ST(0)
fx_0056bc82:
    FSTP dword ptr [EBP - 0x88]
fx_0056bc88:
    FLD dword ptr [EAX + EDX*0x8 + 0x18]
fx_0056bc8c:
    FMULP ST(3), ST(0)
fx_0056bc8e:
    FXCH ST(5)
fx_0056bc90:
    FADDP ST(2), ST(0)
fx_0056bc92:
    FXCH ST(3)
fx_0056bc94:
    FADDP ST(1), ST(0)
fx_0056bc96:
    FSTP dword ptr [EBP + -0x7c]
fx_0056bc99:
    FADD dword ptr [EBP + -0x3c]
fx_0056bc9c:
    FLD dword ptr [EAX + EDX*0x8 + 0x28]
fx_0056bca0:
    FMULP ST(3), ST(0)
fx_0056bca2:
    FADDP ST(2), ST(0)
fx_0056bca4:
    FLD dword ptr [EAX + EDX*0x8 + 0x2c]
fx_0056bca8:
    FMULP ST(1), ST(0)
fx_0056bcaa:
    FADDP ST(1), ST(0)
fx_0056bcac:
    FSTP dword ptr [EBP + -0x70]
fx_0056bcaf:
    MOV dword ptr [EAX + EDX*0x8],ESI
fx_0056bcb2:
    MOV dword ptr [EAX + EDX*0x8 + 0x4],EDI
fx_0056bcb6:
    MOV ESI,dword ptr [EBP - 0x94]
fx_0056bcbc:
    MOV dword ptr [EAX + EDX*0x8 + 0x8],ESI
fx_0056bcc0:
    MOV ESI,dword ptr [EBP - 0x90]
fx_0056bcc6:
    MOV dword ptr [EAX + EDX*0x8 + 0xc],ESI
fx_0056bcca:
    MOV ESI,dword ptr [EBP - 0x8c]
fx_0056bcd0:
    MOV dword ptr [EAX + EDX*0x8 + 0x10],ESI
fx_0056bcd4:
    MOV ESI,dword ptr [EBP - 0x88]
fx_0056bcda:
    MOV dword ptr [EAX + EDX*0x8 + 0x14],ESI
fx_0056bcde:
    MOV ESI,dword ptr [EBP - 0x84]
fx_0056bce4:
    MOV dword ptr [EAX + EDX*0x8 + 0x18],ESI
fx_0056bce8:
    MOV ESI,dword ptr [EBP + -0x80]
fx_0056bceb:
    MOV dword ptr [EAX + EDX*0x8 + 0x1c],ESI
fx_0056bcef:
    MOV ESI,dword ptr [EBP + -0x7c]
fx_0056bcf2:
    MOV dword ptr [EAX + EDX*0x8 + 0x20],ESI
fx_0056bcf6:
    MOV ESI,dword ptr [EBP + -0x78]
fx_0056bcf9:
    MOV dword ptr [EAX + EDX*0x8 + 0x24],ESI
fx_0056bcfd:
    MOV ESI,dword ptr [EBP + -0x74]
fx_0056bd00:
    MOV dword ptr [EAX + EDX*0x8 + 0x28],ESI
fx_0056bd04:
    MOV ESI,dword ptr [EBP + -0x70]
fx_0056bd07:
    MOV dword ptr [EAX + EDX*0x8 + 0x2c],ESI
fx_0056bd0b:
    CMP EBX,dword ptr [ECX + 0x4c]
fx_0056bd0e:
    JL fx_0056bb16
fx_0056bd14:
    JMP effectsNumericDone
fx_0056bdc5:
    MOV ECX,offset effectsText009dc8a0
fx_0056bdca:
    MOV EDX,0x63f
fx_0056bdcf:
    CALL effectsDiagnosticContext
fx_0056bdd4:
    PUSH offset effectsText009c6ed4
fx_0056bdd9:
    PUSH offset effectsText009dd51c
fx_0056bdde:
    PUSH 0x63f
fx_0056bde3:
    PUSH offset effectsText009dc8a0
fx_0056bde8:
    PUSH offset effectsText009bdd44
fx_0056bded:
    CALL effectsDiagnosticFatal
fx_0056bdf2:
    ADD ESP,0x14
fx_0056bdf5:
    MOV EAX,dword ptr [EBP + -0x14]
fx_0056bdf8:
    MOV EBX,dword ptr [EAX + 0x9c]
fx_0056bdfe:
    JMP fx_0056b5f6
