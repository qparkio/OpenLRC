//Complete native 0071f5ec from output/garage_legacy_texture_native_dependencies; source only.
texture_0071f5ec:
    PUSH EDI
texture_0071f5ed:
    PUSH ESI
texture_0071f5ee:
    PUSH EBP
texture_0071f5ef:
    PUSH EBX
texture_0071f5f0:
    SUB ESP,0xac
texture_0071f5f6:
    MOV dword ptr [ESP],EDX
texture_0071f5f9:
    MOV EDI,dword ptr [ESP + 0xc0]
texture_0071f600:
    MOV EDX,0x1
texture_0071f605:
    CALL textureFileOpen
texture_0071f60a:
    MOV ESI,EAX
texture_0071f60c:
    TEST ESI,ESI
texture_0071f60e:
    JZ texture_0071f851
texture_0071f614:
    XOR EDX,EDX
texture_0071f616:
    MOV EBP,0x3f800000
texture_0071f61b:
    MOV dword ptr [ESP + 0x8c],EDX
texture_0071f622:
    MOV byte ptr [ESP + 0x90],DL
texture_0071f629:
    MOV dword ptr [ESP + 0xa4],EBP
texture_0071f630:
    MOV dword ptr [ESP + 0xa0],EBP
texture_0071f637:
    PUSH ESI
texture_0071f638:
    LEA ECX,[ESP + 0x10]
texture_0071f63c:
    MOV EDX,0x80
texture_0071f641:
    CALL textureFileReadLine
texture_0071f646:
    TEST EAX,EAX
texture_0071f648:
    JZ texture_0071f749
texture_0071f64e:
    MOVZX EDX,byte ptr [ESP + 0xc]
texture_0071f653:
    CMP EDX,0x23
texture_0071f656:
    JZ texture_0071f884
texture_0071f65c:
    XOR EBP,EBP
texture_0071f65e:
    MOV EBX,ESI
texture_0071f660:
    JMP texture_0071f667
texture_0071f662:
    MOVZX EDX,byte ptr [ESP + 0xc]
texture_0071f667:
    TEST EDX,EDX
texture_0071f669:
    JZ texture_0071f876
texture_0071f66f:
    CMP EDX,0xa
texture_0071f672:
    JZ texture_0071f75f
texture_0071f678:
    LEA EDI,[ESP + 0xc]
texture_0071f67c:
    MOV ESI,offset textureText00a063b4
texture_0071f681:
    MOV DL,byte ptr [EDI]
texture_0071f683:
    CMP DL,byte ptr [ESI]
texture_0071f685:
    JNZ texture_0071f6a1
texture_0071f687:
    OR DL,DL
texture_0071f689:
    JZ texture_0071f69d
texture_0071f68b:
    MOV DL,byte ptr [EDI + 0x1]
texture_0071f68e:
    CMP DL,byte ptr [ESI + 0x1]
texture_0071f691:
    JNZ texture_0071f6a1
texture_0071f693:
    ADD EDI,0x2
texture_0071f696:
    ADD ESI,0x2
texture_0071f699:
    OR DL,DL
texture_0071f69b:
    JNZ texture_0071f681
texture_0071f69d:
    XOR EAX,EAX
texture_0071f69f:
    JMP texture_0071f6a6
texture_0071f6a1:
    SBB EAX,EAX
texture_0071f6a3:
    OR EAX,0x1
texture_0071f6a6:
    TEST EAX,EAX
texture_0071f6a8:
    JNZ texture_0071f6b1
texture_0071f6aa:
    MOV EBP,0x1
texture_0071f6af:
    JMP texture_0071f70e
texture_0071f6b1:
    LEA EDI,[ESP + 0xc]
texture_0071f6b5:
    LEA EDX,[ESP + 0xa8]
texture_0071f6bc:
    PUSH EDX
texture_0071f6bd:
    PUSH offset textureText00a063a8
texture_0071f6c2:
    PUSH EDI
texture_0071f6c3:
    CALL textureScanText
texture_0071f6c8:
    ADD ESP,0xc
texture_0071f6cb:
    CMP EAX,0x1
texture_0071f6ce:
    JZ texture_0071f726
texture_0071f6d0:
    LEA EDI,[ESP + 0xc]
texture_0071f6d4:
    LEA EDX,[ESP + 0xa8]
texture_0071f6db:
    PUSH EDX
texture_0071f6dc:
    PUSH offset textureText00a0639c
texture_0071f6e1:
    PUSH EDI
texture_0071f6e2:
    CALL textureScanText
texture_0071f6e7:
    ADD ESP,0xc
texture_0071f6ea:
    CMP EAX,0x1
texture_0071f6ed:
    JNZ texture_0071f70e
texture_0071f6ef:
    MOV EDX,dword ptr [ESP + 0xa8]
texture_0071f6f6:
    MOV EDI,dword ptr [ESP + 0x8c]
texture_0071f6fd:
    OR EDI,0x4
texture_0071f700:
    MOV dword ptr [ESP + 0xa4],EDX
texture_0071f707:
    MOV dword ptr [ESP + 0x8c],EDI
texture_0071f70e:
    PUSH EBX
texture_0071f70f:
    LEA ECX,[ESP + 0x10]
texture_0071f713:
    MOV EDX,0x80
texture_0071f718:
    CALL textureFileReadLine
texture_0071f71d:
    TEST EAX,EAX
texture_0071f71f:
    JZ texture_0071f747
texture_0071f721:
    JMP texture_0071f662
texture_0071f726:
    MOV EDX,dword ptr [ESP + 0xa8]
texture_0071f72d:
    MOV EDI,dword ptr [ESP + 0x8c]
texture_0071f734:
    OR EDI,0x2
texture_0071f737:
    MOV dword ptr [ESP + 0xa0],EDX
texture_0071f73e:
    MOV dword ptr [ESP + 0x8c],EDI
texture_0071f745:
    JMP texture_0071f70e
texture_0071f747:
    MOV ESI,EBX
texture_0071f749:
    MOV ECX,ESI
texture_0071f74b:
    CALL textureFileClose
texture_0071f750:
    XOR EAX,EAX
texture_0071f752:
    ADD ESP,0xac
texture_0071f758:
    POP EBX
texture_0071f759:
    POP EBP
texture_0071f75a:
    POP ESI
texture_0071f75b:
    POP EDI
texture_0071f75c:
    RET 0x4
texture_0071f75f:
    MOV ESI,EBX
texture_0071f761:
    MOV EDI,dword ptr [ESP + 0xc0]
texture_0071f768:
    TEST EBP,EBP
texture_0071f76a:
    JZ texture_0071f749
texture_0071f76c:
    PUSH ESI
texture_0071f76d:
    LEA ECX,[ESP + 0x10]
texture_0071f771:
    MOV EDX,0x80
texture_0071f776:
    CALL textureFileReadLine
texture_0071f77b:
    TEST EAX,EAX
texture_0071f77d:
    JZ texture_0071f749
texture_0071f77f:
    LEA EAX,[ESP + 0xc]
texture_0071f783:
    LEA EBP,[ESP + 0x4]
texture_0071f787:
    LEA EDX,[ESP + 0x8]
texture_0071f78b:
    PUSH EDX
texture_0071f78c:
    PUSH EBP
texture_0071f78d:
    PUSH offset textureText00a063cc
texture_0071f792:
    PUSH EAX
texture_0071f793:
    CALL textureScanText
texture_0071f798:
    ADD ESP,0x10
texture_0071f79b:
    CMP EAX,0x2
texture_0071f79e:
    JL texture_0071f749
texture_0071f7a0:
    MOV EDX,dword ptr [ESP + 0x8]
texture_0071f7a4:
    ADD EDX,EDX
texture_0071f7a6:
    ADD EDX,EDX
texture_0071f7a8:
    LEA EBP,[EDX + EDX*0x1]
texture_0071f7ab:
    ADD EBP,EDX
texture_0071f7ad:
    MOV ECX,dword ptr [ESP]
texture_0071f7b0:
    IMUL EBP,dword ptr [ESP + 0x4]
texture_0071f7b5:
    ADD EBP,0x4
texture_0071f7b8:
    MOV EDX,dword ptr [ECX]
texture_0071f7ba:
    PUSH EBP
texture_0071f7bb:
    CALL dword ptr [EDX + 0x10]
texture_0071f7be:
    MOV EBP,EAX
texture_0071f7c0:
    TEST EBP,EBP
texture_0071f7c2:
    JZ texture_0071f860
texture_0071f7c8:
    MOV EDX,dword ptr [ESP + 0x8]
texture_0071f7cc:
    MOV ECX,ESI
texture_0071f7ce:
    MOV word ptr [EBP],DX
texture_0071f7d2:
    MOV EDX,dword ptr [ESP + 0x4]
texture_0071f7d6:
    MOV word ptr [EBP + 0x2],DX
texture_0071f7da:
    LEA EDX,[EBP + 0x4]
texture_0071f7dd:
    PUSH dword ptr [ESP + 0x4]
texture_0071f7e1:
    PUSH dword ptr [ESP + 0xc]
texture_0071f7e5:
    CALL textureReadHdrPixels
texture_0071f7ea:
    CMP EAX,-0x1
texture_0071f7ed:
    JZ texture_0071f841
texture_0071f7ef:
    MOV ECX,ESI
texture_0071f7f1:
    CALL textureFileClose
texture_0071f7f6:
    TEST EDI,EDI
texture_0071f7f8:
    JZ texture_0071f832
texture_0071f7fa:
    TEST byte ptr [ESP + 0x8c],0x4
texture_0071f802:
    JZ texture_0071f80f
texture_0071f804:
    MOV EDX,dword ptr [ESP + 0xa4]
texture_0071f80b:
    MOV dword ptr [EDI],EDX
texture_0071f80d:
    JMP texture_0071f815
texture_0071f80f:
    MOV dword ptr [EDI],0x3f800000
texture_0071f815:
    TEST byte ptr [ESP + 0x8c],0x2
texture_0071f81d:
    JZ texture_0071f82b
texture_0071f81f:
    MOV EDX,dword ptr [ESP + 0xa0]
texture_0071f826:
    MOV dword ptr [EDI + 0x4],EDX
texture_0071f829:
    JMP texture_0071f832
texture_0071f82b:
    MOV dword ptr [EDI + 0x4],0x3f800000
texture_0071f832:
    MOV EAX,EBP
texture_0071f834:
    ADD ESP,0xac
texture_0071f83a:
    POP EBX
texture_0071f83b:
    POP EBP
texture_0071f83c:
    POP ESI
texture_0071f83d:
    POP EDI
texture_0071f83e:
    RET 0x4
texture_0071f841:
    MOV ECX,dword ptr [ESP]
texture_0071f844:
    MOV EDX,dword ptr [ECX]
texture_0071f846:
    PUSH EBP
texture_0071f847:
    CALL dword ptr [EDX + 0x24]
texture_0071f84a:
    MOV ECX,ESI
texture_0071f84c:
    CALL textureFileClose
texture_0071f851:
    XOR EAX,EAX
texture_0071f853:
    ADD ESP,0xac
texture_0071f859:
    POP EBX
texture_0071f85a:
    POP EBP
texture_0071f85b:
    POP ESI
texture_0071f85c:
    POP EDI
texture_0071f85d:
    RET 0x4
texture_0071f860:
    MOV ECX,ESI
texture_0071f862:
    CALL textureFileClose
texture_0071f867:
    XOR EAX,EAX
texture_0071f869:
    ADD ESP,0xac
texture_0071f86f:
    POP EBX
texture_0071f870:
    POP EBP
texture_0071f871:
    POP ESI
texture_0071f872:
    POP EDI
texture_0071f873:
    RET 0x4
texture_0071f876:
    MOV ESI,EBX
texture_0071f878:
    MOV EDI,dword ptr [ESP + 0xc0]
texture_0071f87f:
    JMP texture_0071f768
texture_0071f884:
    MOVZX EBP,byte ptr [ESP + 0xd]
texture_0071f889:
    CMP EBP,0x3f
texture_0071f88c:
    JNZ texture_0071f65c
texture_0071f892:
    MOV EDX,dword ptr [ESP + 0x8c]
texture_0071f899:
    OR EDX,0x1
texture_0071f89c:
    XOR EBP,EBP
texture_0071f89e:
    MOV dword ptr [ESP + 0x8c],EDX
texture_0071f8a5:
    MOVZX EDX,byte ptr [ESP + EBP*0x1 + 0xe]
texture_0071f8aa:
    TEST EDX,EDX
texture_0071f8ac:
    JZ texture_0071f8cb
texture_0071f8ae:
    PUSH EDX
texture_0071f8af:
    CALL textureIsSpace
texture_0071f8b4:
    POP ECX
texture_0071f8b5:
    TEST EAX,EAX
texture_0071f8b7:
    JNZ texture_0071f8cb
texture_0071f8b9:
    MOVZX EDX,byte ptr [ESP + EBP*0x1 + 0xe]
texture_0071f8be:
    MOV byte ptr [ESP + EBP*0x1 + 0x90],DL
texture_0071f8c5:
    INC EBP
texture_0071f8c6:
    CMP EBP,0xf
texture_0071f8c9:
    JC texture_0071f8a5
texture_0071f8cb:
    MOV byte ptr [ESP + EBP*0x1 + 0x90],0x0
texture_0071f8d3:
    MOV EDX,0x80
texture_0071f8d8:
    PUSH ESI
texture_0071f8d9:
    LEA ECX,[ESP + 0x10]
texture_0071f8dd:
    CALL textureFileReadLine
texture_0071f8e2:
    TEST EAX,EAX
texture_0071f8e4:
    JZ texture_0071f749
texture_0071f8ea:
    MOVZX EDX,byte ptr [ESP + 0xc]
texture_0071f8ef:
    JMP texture_0071f65c
