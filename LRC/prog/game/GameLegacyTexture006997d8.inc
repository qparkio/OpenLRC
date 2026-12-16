//Complete native 006997d8 from output/garage_legacy_texture_native_dependencies; source only.
texture_006997d8:
    PUSH EDI
texture_006997d9:
    PUSH ESI
texture_006997da:
    PUSH EBP
texture_006997db:
    PUSH EBX
texture_006997dc:
    SUB ESP,0x100
texture_006997e2:
    MOV EBP,EDX
texture_006997e4:
    MOV EBX,ECX
texture_006997e6:
    MOV EDI,EBX
texture_006997e8:
    XOR EAX,EAX
texture_006997ea:
    MOV DH,byte ptr [EDI]
texture_006997ec:
    MOV ECX,EDI
texture_006997ee:
    TEST DH,DH
texture_006997f0:
    JZ texture_006997fa
texture_006997f2:
    INC ECX
texture_006997f3:
    INC EAX
texture_006997f4:
    MOV DL,byte ptr [ECX]
texture_006997f6:
    TEST DL,DL
texture_006997f8:
    JNZ texture_006997f2
texture_006997fa:
    LEA ESI,[EAX + -0x4]
texture_006997fd:
    TEST ESI,ESI
texture_006997ff:
    JLE texture_00699851
texture_00699801:
    LEA ESI,[EBX + EAX*0x1 + -0x4]
texture_00699805:
    PUSH offset textureText009c3dc4
texture_0069980a:
    PUSH ESI
texture_0069980b:
    CALL textureCompareCaseInsensitive
texture_00699810:
    ADD ESP,0x8
texture_00699813:
    TEST EAX,EAX
texture_00699815:
    JNZ texture_0069982b
texture_00699817:
    MOV ECX,EBX
texture_00699819:
    MOV EDX,EBP
texture_0069981b:
    CALL textureLoadTgaGray
texture_00699820:
    ADD ESP,0x100
texture_00699826:
    POP EBX
texture_00699827:
    POP EBP
texture_00699828:
    POP ESI
texture_00699829:
    POP EDI
texture_0069982a:
    RET
texture_0069982b:
    PUSH offset textureText009fa4a0
texture_00699830:
    PUSH ESI
texture_00699831:
    CALL textureCompareCaseInsensitive
texture_00699836:
    ADD ESP,0x8
texture_00699839:
    TEST EAX,EAX
texture_0069983b:
    JNZ texture_00699851
texture_0069983d:
    MOV ECX,EBX
texture_0069983f:
    MOV EDX,EBP
texture_00699841:
    CALL textureLoadJpegGray
texture_00699846:
    ADD ESP,0x100
texture_0069984c:
    POP EBX
texture_0069984d:
    POP EBP
texture_0069984e:
    POP ESI
texture_0069984f:
    POP EDI
texture_00699850:
    RET
texture_00699851:
    LEA ESI,[ESP]
texture_00699854:
    MOV EDI,EBX
texture_00699856:
    MOV EAX,ESI
texture_00699858:
    MOV DL,byte ptr [EDI]
texture_0069985a:
    INC EDI
texture_0069985b:
    MOV byte ptr [ESI],DL
texture_0069985d:
    INC ESI
texture_0069985e:
    TEST DL,DL
texture_00699860:
    JNZ texture_00699858
texture_00699862:
    MOV EDI,EAX
texture_00699864:
    MOV EDX,offset textureText009c3dc4
texture_00699869:
    MOV ECX,0xffffffff
texture_0069986e:
    XOR EAX,EAX
texture_00699870:
    REPNE SCASB
texture_00699872:
    DEC EDI
texture_00699873:
    MOV AL,byte ptr [EDX]
texture_00699875:
    INC EDX
texture_00699876:
    MOV byte ptr [EDI],AL
texture_00699878:
    INC EDI
texture_00699879:
    TEST AL,AL
texture_0069987b:
    JNZ texture_00699873
texture_0069987d:
    LEA ECX,[ESP]
texture_00699880:
    MOV EDX,EBP
texture_00699882:
    CALL textureLoadTgaGray
texture_00699887:
    TEST EAX,EAX
texture_00699889:
    JZ texture_00699896
texture_0069988b:
    ADD ESP,0x100
texture_00699891:
    POP EBX
texture_00699892:
    POP EBP
texture_00699893:
    POP ESI
texture_00699894:
    POP EDI
texture_00699895:
    RET
texture_00699896:
    LEA ESI,[ESP]
texture_00699899:
    MOV EDI,EBX
texture_0069989b:
    MOV EAX,ESI
texture_0069989d:
    MOV DL,byte ptr [EDI]
texture_0069989f:
    INC EDI
texture_006998a0:
    MOV byte ptr [ESI],DL
texture_006998a2:
    INC ESI
texture_006998a3:
    TEST DL,DL
texture_006998a5:
    JNZ texture_0069989d
texture_006998a7:
    MOV EDI,EAX
texture_006998a9:
    MOV EDX,offset textureText009fa4a0
texture_006998ae:
    MOV ECX,0xffffffff
texture_006998b3:
    XOR EAX,EAX
texture_006998b5:
    REPNE SCASB
texture_006998b7:
    DEC EDI
texture_006998b8:
    MOV AL,byte ptr [EDX]
texture_006998ba:
    INC EDX
texture_006998bb:
    MOV byte ptr [EDI],AL
texture_006998bd:
    INC EDI
texture_006998be:
    TEST AL,AL
texture_006998c0:
    JNZ texture_006998b8
texture_006998c2:
    LEA ECX,[ESP]
texture_006998c5:
    MOV EDX,EBP
texture_006998c7:
    CALL textureLoadJpegGray
texture_006998cc:
    TEST EAX,EAX
texture_006998ce:
    JZ texture_006998db
texture_006998d0:
    ADD ESP,0x100
texture_006998d6:
    POP EBX
texture_006998d7:
    POP EBP
texture_006998d8:
    POP ESI
texture_006998d9:
    POP EDI
texture_006998da:
    RET
texture_006998db:
    XOR EAX,EAX
texture_006998dd:
    ADD ESP,0x100
texture_006998e3:
    POP EBX
texture_006998e4:
    POP EBP
texture_006998e5:
    POP ESI
texture_006998e6:
    POP EDI
texture_006998e7:
    RET
