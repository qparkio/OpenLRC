// Native 004ca81c; complete source transcription from output/garage_resource_queries_and_wheel_effect.
native_004ca81c:
    PUSH EDI
native_004ca81d:
    PUSH ESI
native_004ca81e:
    PUSH EBP
native_004ca81f:
    PUSH EBX
native_004ca820:
    SUB ESP,0xc8
native_004ca826:
    MOV EBP,ECX
native_004ca828:
    MOV EDX,dword ptr [ESP + 0xdc]
native_004ca82f:
    MOV EDI,dword ptr [ESP + 0xec]
native_004ca836:
    MOV EBX,dword ptr [ESP + 0xf4]
native_004ca83d:
    FLD dword ptr [ESP + 0xf0]
native_004ca844:
    FSTP dword ptr [ESP + 0x48]
native_004ca848:
    FLD dword ptr [EDX]
native_004ca84a:
    FLD ST(0)
native_004ca84c:
    FMUL st(0), ST(0)
native_004ca84e:
    FLD dword ptr [EDX + 0x4]
native_004ca851:
    FLD ST(0)
native_004ca853:
    FMUL st(0), ST(0)
native_004ca855:
    FLD dword ptr [EDX + 0x8]
native_004ca858:
    FXCH ST(1)
native_004ca85a:
    FADDP ST(3), ST(0)
native_004ca85c:
    FLD ST(0)
native_004ca85e:
    FMUL st(0), ST(0)
native_004ca860:
    FADDP ST(3), ST(0)
native_004ca862:
    FXCH ST(2)
native_004ca864:
    FSQRT
native_004ca866:
    FLD dword ptr [wheelConstant008fb8fc]
native_004ca86c:
    FCOM ST(1)
native_004ca86e:
    FNSTSW AX
native_004ca870:
    SAHF
native_004ca871:
    JZ native_004cb64b
native_004ca877:
    FXCH ST(1)
native_004ca879:
    FDIV ST(4), ST(0)
native_004ca87b:
    FDIV ST(2), ST(0)
native_004ca87d:
    FDIVP ST(3), ST(0)
native_004ca87f:
    FXCH ST(3)
native_004ca881:
    FST dword ptr [EBP + 0x20]
native_004ca884:
    FLD ST(0)
native_004ca886:
    FMUL st(0), ST(4)
native_004ca888:
    FXCH ST(2)
native_004ca88a:
    FST dword ptr [EBP + 0x24]
native_004ca88d:
    FADD ST(2), ST(0)
native_004ca88f:
    FLD ST(3)
native_004ca891:
    FXCH ST(4)
native_004ca893:
    FST dword ptr [EBP + 0x28]
native_004ca896:
    MOV EDX,dword ptr [EDI]
native_004ca898:
    FXCH ST(4)
native_004ca89a:
    FMUL st(0), ST(5)
native_004ca89c:
    MOV dword ptr [EBP + 0x38],EDX
native_004ca89f:
    MOV ESI,dword ptr [EDI + 0x4]
native_004ca8a2:
    FADDP ST(3), ST(0)
native_004ca8a4:
    MOV dword ptr [EBP + 0x3c],ESI
native_004ca8a7:
    MOV EDI,dword ptr [EDI + 0x8]
native_004ca8aa:
    FXCH ST(2)
native_004ca8ac:
    FCOMP ST(4)
native_004ca8ae:
    FNSTSW AX
native_004ca8b0:
    MOV dword ptr [EBP + 0x40],EDI
native_004ca8b3:
    SAHF
native_004ca8b4:
    JNC native_004ca8d1
native_004ca8b6:
    FCHS
native_004ca8b8:
    FXCH ST(1)
native_004ca8ba:
    FCHS
native_004ca8bc:
    FXCH ST(2)
native_004ca8be:
    FCHS
native_004ca8c0:
    FXCH ST(1)
native_004ca8c2:
    FST dword ptr [EBP + 0x20]
native_004ca8c5:
    FXCH ST(2)
native_004ca8c7:
    FST dword ptr [EBP + 0x24]
native_004ca8ca:
    FXCH ST(1)
native_004ca8cc:
    FST dword ptr [EBP + 0x28]
native_004ca8cf:
    FXCH ST(2)
native_004ca8d1:
    FSTP ST(0)
native_004ca8d3:
    FSTP ST(0)
native_004ca8d5:
    FSTP ST(0)
native_004ca8d7:
    FLD dword ptr [ESP + 0x48]
native_004ca8db:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a40]
    FCOMP dword ptr [EDX]
    POP EDX
native_004ca8e1:
    FNSTSW AX
native_004ca8e3:
    SAHF
native_004ca8e4:
    JNC native_004ca8fd
native_004ca8e6:
    FSTP ST(0)
native_004ca8e8:
    MOV EAX,dword ptr [EBP]
native_004ca8eb:
    MOV ECX,EBP
native_004ca8ed:
    CALL dword ptr [EAX + 0x4]
native_004ca8f0:
    ADD ESP,0xc8
native_004ca8f6:
    POP EBX
native_004ca8f7:
    POP EBP
native_004ca8f8:
    POP ESI
native_004ca8f9:
    POP EDI
native_004ca8fa:
    RET 0x1c
native_004ca8fd:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a40]
    FLD dword ptr [EDX]
    POP EDX
native_004ca903:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a44]
    FLD dword ptr [EDX]
    POP EDX
native_004ca909:
    FCOM ST(1)
native_004ca90b:
    FNSTSW AX
native_004ca90d:
    SAHF
native_004ca90e:
    JBE native_004ca917
native_004ca910:
    MOV EDX,dword ptr [wheelGlobal00931a40]
native_004ca915:
    JMP native_004ca91c
native_004ca917:
    MOV EDX,dword ptr [wheelGlobal00931a44]
native_004ca91c:
    FLD dword ptr [ESP + 0x48]
native_004ca920:
    FCOMP dword ptr [EDX]
native_004ca922:
    FNSTSW AX
native_004ca924:
    SAHF
native_004ca925:
    JNC native_004ca942
native_004ca927:
    FCOM ST(1)
native_004ca929:
    FNSTSW AX
native_004ca92b:
    SAHF
native_004ca92c:
    JBE native_004ca935
native_004ca92e:
    MOV EAX,dword ptr [wheelGlobal00931a40]
native_004ca933:
    JMP native_004ca93a
native_004ca935:
    MOV EAX,dword ptr [wheelGlobal00931a44]
native_004ca93a:
    FLD dword ptr [EAX]
native_004ca93c:
    FSTP dword ptr [ESP + 0x48]
native_004ca940:
    JMP native_004ca979
native_004ca942:
    FCOM ST(1)
native_004ca944:
    FNSTSW AX
native_004ca946:
    SAHF
native_004ca947:
    JNC native_004ca950
native_004ca949:
    MOV EDX,dword ptr [wheelGlobal00931a40]
native_004ca94e:
    JMP native_004ca955
native_004ca950:
    MOV EDX,dword ptr [wheelGlobal00931a44]
native_004ca955:
    FLD dword ptr [ESP + 0x48]
native_004ca959:
    FCOMP dword ptr [EDX]
native_004ca95b:
    FNSTSW AX
native_004ca95d:
    SAHF
native_004ca95e:
    JBE native_004ca979
native_004ca960:
    FCOM ST(1)
native_004ca962:
    FNSTSW AX
native_004ca964:
    SAHF
native_004ca965:
    JNC native_004ca96e
native_004ca967:
    MOV EAX,dword ptr [wheelGlobal00931a40]
native_004ca96c:
    JMP native_004ca973
native_004ca96e:
    MOV EAX,dword ptr [wheelGlobal00931a44]
native_004ca973:
    FLD dword ptr [EAX]
native_004ca975:
    FSTP dword ptr [ESP + 0x48]
native_004ca979:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal009b8b8c]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
native_004ca980:
    TEST AL,0x1
native_004ca982:
    JNZ native_004ca9c5
native_004ca984:
    FSTP ST(2)
native_004ca986:
    FSTP ST(0)
native_004ca988:
    FSTP ST(0)
native_004ca98a:
    OR EAX,0xffffff01
native_004ca98f:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal009b8b8c]
    MOV [EDX],AL
    POP EDX
native_004ca994:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal009b8b90]
    MOV dword ptr [EDX],0x32
    POP EDX
native_004ca99e:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal009b8b94]
    MOV dword ptr [EDX],0xff
    POP EDX
native_004ca9a8:
    PUSH offset wheelEmptyTeardown
native_004ca9ad:
    CALL wheelRegisterTeardown
native_004ca9b2:
    POP ECX
native_004ca9b3:
    FLD dword ptr [wheelConstant008fb8fc]
native_004ca9b9:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a40]
    FLD dword ptr [EDX]
    POP EDX
native_004ca9bf:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a44]
    FLD dword ptr [EDX]
    POP EDX
native_004ca9c5:
    FSUBRP ST(1), ST(0)
native_004ca9c7:
    FABS
native_004ca9c9:
    FCOM ST(1)
native_004ca9cb:
    FXCH ST(1)
native_004ca9cd:
    FSTP ST(0)
native_004ca9cf:
    FNSTSW AX
native_004ca9d1:
    SAHF
native_004ca9d2:
    JZ native_004ca9e9
native_004ca9d4:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal009b8b94]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004ca9da:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal009b8b90]
    SUB ECX,dword ptr [EDX]
    POP EDX
native_004ca9e0:
    MOV EAX,ECX
native_004ca9e2:
    CDQ
native_004ca9e3:
    XOR ECX,EDX
native_004ca9e5:
    SUB ECX,EDX
native_004ca9e7:
    JNZ native_004ca9ef
native_004ca9e9:
    FSTP ST(0)
native_004ca9eb:
    XOR EDI,EDI
native_004ca9ed:
    JMP native_004caa23
native_004ca9ef:
    FLD dword ptr [ESP + 0x48]
native_004ca9f3:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a40]
    FSUB dword ptr [EDX]
    POP EDX
native_004ca9f9:
    FDIVRP ST(1), ST(0)
native_004ca9fb:
    FNSTCW word ptr [ESP]
native_004ca9fe:
    MOVZX EAX,word ptr [ESP]
native_004caa02:
    OR EAX,0xc00
native_004caa07:
    MOV dword ptr [ESP + 0x8],EAX
native_004caa0b:
    FLDCW word ptr [ESP + 0x8]
native_004caa0f:
    FISTP dword ptr [ESP + 0x10]
native_004caa13:
    FLDCW word ptr [ESP]
native_004caa16:
    MOV EDI,dword ptr [ESP + 0x10]
native_004caa1a:
    IMUL EDI,ECX
native_004caa1d:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal009b8b90]
    ADD EDI,dword ptr [EDX]
    POP EDX
native_004caa23:
    XOR ESI,ESI
native_004caa25:
    CMP EBX,dword ptr [EBP + 0x2c]
native_004caa28:
    JZ native_004caa32
native_004caa2a:
    MOV EAX,dword ptr [EBP]
native_004caa2d:
    MOV ECX,EBP
native_004caa2f:
    CALL dword ptr [EAX + 0x4]
native_004caa32:
    MOV dword ptr [EBP + 0x2c],EBX
native_004caa35:
    MOV EDX,dword ptr [EBP + 0x4]
native_004caa38:
    TEST EDX,EDX
native_004caa3a:
    JZ native_004cb5b8
native_004caa40:
    FLD dword ptr [wheelConstant008fb8fc]
native_004caa46:
    FLD dword ptr [EBP + 0x30]
native_004caa49:
    MOV EAX,dword ptr [ESP + 0xe0]
native_004caa50:
    MOV EBX,dword ptr [EAX]
native_004caa52:
    FLD dword ptr [EAX]
native_004caa54:
    FST dword ptr [ESP + 0x34]
native_004caa58:
    FLD dword ptr [EBP + 0x14]
native_004caa5b:
    FSUBP ST(1), ST(0)
native_004caa5d:
    FST dword ptr [ESP + 0x30]
native_004caa61:
    FMUL st(0), ST(0)
native_004caa63:
    FLD dword ptr [EAX + 0x4]
native_004caa66:
    FLD dword ptr [EBP + 0x18]
native_004caa69:
    FSUBR st(0), ST(1)
native_004caa6b:
    FST dword ptr [ESP + 0x48]
native_004caa6f:
    FLD dword ptr [EAX + 0x8]
native_004caa72:
    FXCH ST(1)
native_004caa74:
    FMUL st(0), ST(0)
native_004caa76:
    FLD dword ptr [EBP + 0x1c]
native_004caa79:
    FSUBR st(0), ST(2)
native_004caa7b:
    FXCH ST(1)
native_004caa7d:
    FADDP ST(4), ST(0)
native_004caa7f:
    FST dword ptr [ESP + 0x38]
native_004caa83:
    FMUL st(0), ST(0)
native_004caa85:
    FADDP ST(3), ST(0)
native_004caa87:
    FXCH ST(2)
native_004caa89:
    FSQRT
native_004caa8b:
    FCOM ST(4)
native_004caa8d:
    FNSTSW AX
native_004caa8f:
    FSTP dword ptr [ESP + 0x3c]
native_004caa93:
    SAHF
native_004caa94:
    JZ native_004cb53c
native_004caa9a:
    TEST ESI,ESI
native_004caa9c:
    JNZ native_004cab23
native_004caaa2:
    FLD dword ptr [ESP + 0x3c]
native_004caaa6:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a24]
    FCOMP dword ptr [EDX]
    POP EDX
native_004caaac:
    FNSTSW AX
native_004caaae:
    SAHF
native_004caaaf:
    JBE native_004cab23
native_004caab1:
    FSTP ST(0)
native_004caab3:
    FSTP ST(0)
native_004caab5:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a24]
    FLD dword ptr [EDX]
    POP EDX
native_004caabb:
    MOV EAX,dword ptr [ESP + 0xe0]
native_004caac2:
    FADDP ST(1), ST(0)
native_004caac4:
    MOV dword ptr [EBP + 0x14],EBX
native_004caac7:
    MOV EBX,dword ptr [EAX + 0x4]
native_004caaca:
    MOV dword ptr [EBP + 0x18],EBX
native_004caacd:
    MOV ESI,dword ptr [EAX + 0x8]
native_004caad0:
    MOV dword ptr [EBP + 0x1c],ESI
native_004caad3:
    FST dword ptr [EBP + 0x30]
native_004caad6:
    FLD dword ptr [EAX]
native_004caad8:
    FST dword ptr [ESP + 0x34]
native_004caadc:
    FLD dword ptr [EBP + 0x8]
native_004caadf:
    FSUBP ST(1), ST(0)
native_004caae1:
    FST dword ptr [ESP + 0x30]
native_004caae5:
    FMUL st(0), ST(0)
native_004caae7:
    FLD dword ptr [EAX + 0x4]
native_004caaea:
    FLD dword ptr [EBP + 0xc]
native_004caaed:
    FSUBR st(0), ST(1)
native_004caaef:
    FST dword ptr [ESP + 0x48]
native_004caaf3:
    FLD dword ptr [EAX + 0x8]
native_004caaf6:
    FXCH ST(1)
native_004caaf8:
    FMUL st(0), ST(0)
native_004caafa:
    FLD dword ptr [EBP + 0x10]
native_004caafd:
    FSUBR st(0), ST(2)
native_004caaff:
    FXCH ST(1)
native_004cab01:
    FADDP ST(4), ST(0)
native_004cab03:
    FST dword ptr [ESP + 0x38]
native_004cab07:
    FMUL st(0), ST(0)
native_004cab09:
    FADDP ST(3), ST(0)
native_004cab0b:
    FXCH ST(2)
native_004cab0d:
    FSQRT
native_004cab0f:
    FCOM ST(4)
native_004cab11:
    FNSTSW AX
native_004cab13:
    FSTP dword ptr [ESP + 0x3c]
native_004cab17:
    SAHF
native_004cab18:
    JZ native_004cb4be
native_004cab1e:
    MOV ESI,0x1
native_004cab23:
    MOV dword ptr [ESP + 0x18],EDI
native_004cab27:
    TEST ESI,ESI
native_004cab29:
    FILD dword ptr [ESP + 0x18]
native_004cab2d:
    FSTP dword ptr [ESP + 0x2c]
native_004cab31:
    FLD dword ptr [ESP + 0x3c]
native_004cab35:
    FADDP ST(3), ST(0)
native_004cab37:
    FXCH ST(2)
native_004cab39:
    FSTP dword ptr [ESP + 0x3c]
native_004cab3d:
    JNZ native_004cab47
native_004cab3f:
    MOV EAX,dword ptr [EDX + 0x30]
native_004cab42:
    CMP EAX,0x4
native_004cab45:
    JGE native_004cab96
native_004cab47:
    FSTP ST(2)
native_004cab49:
    FSTP ST(1)
native_004cab4b:
    FSTP ST(0)
native_004cab4d:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a28]
    MOV EAX,[EDX]
    POP EDX
native_004cab52:
    ADD EAX,0x2
native_004cab55:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal0092a7b8]
    CMP EAX,dword ptr [EDX]
    POP EDX
native_004cab5b:
    JLE native_004cab6d
native_004cab5d:
    CALL wheelRecycleStorage
native_004cab62:
    MOVZX EAX,AL
native_004cab65:
    TEST EAX,EAX
native_004cab67:
    JNZ native_004cab6d
native_004cab69:
    XOR EAX,EAX
native_004cab6b:
    JMP native_004cab72
native_004cab6d:
    MOV EAX,0x1
native_004cab72:
    TEST EAX,EAX
native_004cab74:
    JNZ native_004cab7d
native_004cab76:
    XOR EAX,EAX
native_004cab78:
    JMP native_004cb448
native_004cab7d:
    FLD dword ptr [wheelConstant008fb8fc]
native_004cab83:
    MOV EAX,dword ptr [ESP + 0xe0]
native_004cab8a:
    FLD dword ptr [EAX]
native_004cab8c:
    FSTP dword ptr [ESP + 0x34]
native_004cab90:
    FLD dword ptr [EAX + 0x4]
native_004cab93:
    FLD dword ptr [EAX + 0x8]
native_004cab96:
    FXCH ST(1)
native_004cab98:
    FSTP dword ptr [ESP + 0x4c]
native_004cab9c:
    FSTP dword ptr [ESP + 0x50]
native_004caba0:
    FLD dword ptr [ESP + 0x30]
native_004caba4:
    FCHS
native_004caba6:
    FLD dword ptr [ESP + 0x48]
native_004cabaa:
    FCHS
native_004cabac:
    FLD dword ptr [ESP + 0x38]
native_004cabb0:
    FCHS
native_004cabb2:
    FLD dword ptr [EBP + 0x24]
native_004cabb5:
    FLD ST(0)
native_004cabb7:
    FMUL st(0), ST(2)
native_004cabb9:
    FLD dword ptr [EBP + 0x28]
native_004cabbc:
    FLD ST(0)
native_004cabbe:
    FMUL st(0), ST(5)
native_004cabc0:
    FSUBP ST(2), ST(0)
native_004cabc2:
    FMUL st(0), ST(5)
native_004cabc4:
    FXCH ST(1)
native_004cabc6:
    FST dword ptr [ESP + 0x44]
native_004cabca:
    FXCH ST(2)
native_004cabcc:
    FMUL ST(5), ST(0)
native_004cabce:
    FLD dword ptr [EBP + 0x20]
native_004cabd1:
    FMUL ST(4), ST(0)
native_004cabd3:
    FXCH ST(4)
native_004cabd5:
    FSUBP ST(2), ST(0)
native_004cabd7:
    FXCH ST(1)
native_004cabd9:
    FST dword ptr [ESP + 0x40]
native_004cabdd:
    FXCH ST(3)
native_004cabdf:
    FMUL ST(4), ST(0)
native_004cabe1:
    FXCH ST(5)
native_004cabe3:
    FSUBP ST(4), ST(0)
native_004cabe5:
    FXCH ST(3)
native_004cabe7:
    FST dword ptr [ESP + 0x48]
native_004cabeb:
    FXCH ST(1)
native_004cabed:
    FMUL st(0), ST(0)
native_004cabef:
    FXCH ST(2)
native_004cabf1:
    FMUL st(0), ST(0)
native_004cabf3:
    FADDP ST(2), ST(0)
native_004cabf5:
    FMUL st(0), ST(0)
native_004cabf7:
    FADDP ST(1), ST(0)
native_004cabf9:
    FSQRT
native_004cabfb:
    FST dword ptr [ESP + 0x30]
native_004cabff:
    FCOMP ST(3)
native_004cac01:
    FNSTSW AX
native_004cac03:
    SAHF
native_004cac04:
    FLD dword ptr [ESP + 0x50]
native_004cac08:
    FLD dword ptr [ESP + 0x4c]
native_004cac0c:
    FLD dword ptr [EBP + 0x28]
native_004cac0f:
    JZ native_004cb4a9
native_004cac15:
    FLD dword ptr [ESP + 0x30]
native_004cac19:
    FLD dword ptr [ESP + 0x44]
native_004cac1d:
    FDIV st(0), ST(1)
native_004cac1f:
    FSTP dword ptr [ESP + 0x44]
native_004cac23:
    FLD dword ptr [ESP + 0x40]
native_004cac27:
    FDIV st(0), ST(1)
native_004cac29:
    FSTP dword ptr [ESP + 0x40]
native_004cac2d:
    FLD dword ptr [ESP + 0x48]
native_004cac31:
    FDIVRP ST(1), ST(0)
native_004cac33:
    FSTP dword ptr [ESP + 0x48]
native_004cac37:
    FXCH ST(5)
native_004cac39:
    FSTP dword ptr [ESP + 0x54]
native_004cac3d:
    MOV EDI,dword ptr [ESP + 0xe0]
native_004cac44:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal0092a7bc]
    FLD dword ptr [EDX]
    POP EDX
native_004cac4a:
    FMUL ST(4), ST(0)
native_004cac4c:
    FMUL ST(3), ST(0)
native_004cac4e:
    FXCH ST(3)
native_004cac50:
    FST dword ptr [ESP + 0x58]
native_004cac54:
    FXCH ST(3)
native_004cac56:
    FMULP ST(5), ST(0)
native_004cac58:
    FXCH ST(4)
native_004cac5a:
    FSTP dword ptr [ESP + 0x5c]
native_004cac5e:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal0092a7c0]
    FLD dword ptr [EDX]
    POP EDX
native_004cac64:
    FMUL dword ptr [wheelConstant008fb900]
native_004cac6a:
    FLD dword ptr [ESP + 0x44]
native_004cac6e:
    FMUL st(0), ST(1)
native_004cac70:
    FLD dword ptr [ESP + 0x40]
native_004cac74:
    FMUL st(0), ST(2)
native_004cac76:
    FSUB ST(6), ST(0)
native_004cac78:
    FXCH ST(4)
native_004cac7a:
    FADDP ST(6), ST(0)
native_004cac7c:
    FLD dword ptr [ESP + 0x48]
native_004cac80:
    FMULP ST(2), ST(0)
native_004cac82:
    FXCH ST(1)
native_004cac84:
    FSUB ST(2), ST(0)
native_004cac86:
    FLD dword ptr [ESP + 0x34]
native_004cac8a:
    FSUB st(0), ST(2)
native_004cac8c:
    FADD st(0), ST(5)
native_004cac8e:
    FLD dword ptr [ESP + 0x5c]
native_004cac92:
    FADD ST(4), ST(0)
native_004cac94:
    FXCH ST(1)
native_004cac96:
    FSTP dword ptr [ESP + 0xa0]
native_004cac9d:
    MOV EAX,dword ptr [ESP + 0xa0]
native_004caca4:
    FXCH ST(6)
native_004caca6:
    FSTP dword ptr [ESP + 0xa4]
native_004cacad:
    MOV EDX,dword ptr [ESP + 0xa4]
native_004cacb4:
    FXCH ST(2)
native_004cacb6:
    FSTP dword ptr [ESP + 0xa8]
native_004cacbd:
    MOV EBX,dword ptr [ESP + 0xa8]
native_004cacc4:
    MOV dword ptr [ESP + 0x64],EAX
native_004cacc8:
    MOV dword ptr [ESP + 0x68],EDX
native_004caccc:
    MOV dword ptr [ESP + 0x6c],EBX
native_004cacd0:
    FLD dword ptr [EDI]
native_004cacd2:
    FADDP ST(1), ST(0)
native_004cacd4:
    FADDP ST(3), ST(0)
native_004cacd6:
    FLD dword ptr [EDI + 0x4]
native_004cacd9:
    FADDP ST(2), ST(0)
native_004cacdb:
    FLD dword ptr [EDI + 0x8]
native_004cacde:
    FADDP ST(1), ST(0)
native_004cace0:
    FADDP ST(3), ST(0)
native_004cace2:
    FLD dword ptr [ESP + 0x58]
native_004cace6:
    FADDP ST(1), ST(0)
native_004cace8:
    FXCH ST(1)
native_004cacea:
    FSTP dword ptr [ESP + 0x94]
native_004cacf1:
    MOV EAX,dword ptr [ESP + 0x94]
native_004cacf8:
    FSTP dword ptr [ESP + 0x98]
native_004cacff:
    FSTP dword ptr [ESP + 0x9c]
native_004cad06:
    MOV dword ptr [ESP + 0x7c],EAX
native_004cad0a:
    MOV EAX,dword ptr [ESP + 0x98]
native_004cad11:
    MOV dword ptr [ESP + 0x80],EAX
native_004cad18:
    MOV EAX,dword ptr [ESP + 0x9c]
native_004cad1f:
    MOV dword ptr [ESP + 0x84],EAX
native_004cad26:
    FLD dword ptr [EBP + 0x38]
native_004cad29:
    FLD dword ptr [wheelConstant008fb904]
native_004cad2f:
    FADD ST(1), ST(0)
native_004cad31:
    FXCH ST(1)
native_004cad33:
    FSTP dword ptr [ESP + 0xc4]
native_004cad3a:
    MOV EAX,dword ptr [ESP + 0xc4]
native_004cad41:
    CMP EAX,0x40000000
native_004cad46:
    FLD dword ptr [ESP + 0x54]
native_004cad4a:
    JC native_004cad53
native_004cad4c:
    MOV EAX,0xff
native_004cad51:
    JMP native_004cad64
native_004cad53:
    CMP EAX,0x3f800000
native_004cad58:
    JA native_004cad5e
native_004cad5a:
    XOR EAX,EAX
native_004cad5c:
    JMP native_004cad64
native_004cad5e:
    SHR EAX,0xf
native_004cad61:
    MOVZX EAX,AL
native_004cad64:
    FLD dword ptr [EBP + 0x3c]
native_004cad67:
    FADD st(0), ST(2)
native_004cad69:
    FSTP dword ptr [ESP + 0xc0]
native_004cad70:
    MOV EDX,dword ptr [ESP + 0xc0]
native_004cad77:
    CMP EDX,0x40000000
native_004cad7d:
    JC native_004cad86
native_004cad7f:
    MOV EDX,0xff
native_004cad84:
    JMP native_004cad98
native_004cad86:
    CMP EDX,0x3f800000
native_004cad8c:
    JA native_004cad92
native_004cad8e:
    XOR EDX,EDX
native_004cad90:
    JMP native_004cad98
native_004cad92:
    SHR EDX,0xf
native_004cad95:
    MOVZX EDX,DL
native_004cad98:
    FLD dword ptr [EBP + 0x40]
native_004cad9b:
    FADDP ST(2), ST(0)
native_004cad9d:
    FXCH ST(1)
native_004cad9f:
    FSTP dword ptr [ESP + 0xbc]
native_004cada6:
    MOV EBX,dword ptr [ESP + 0xbc]
native_004cadad:
    CMP EBX,0x40000000
native_004cadb3:
    JC native_004cadbc
native_004cadb5:
    MOV EBX,0xff
native_004cadba:
    JMP native_004cadce
native_004cadbc:
    CMP EBX,0x3f800000
native_004cadc2:
    JA native_004cadc8
native_004cadc4:
    XOR EBX,EBX
native_004cadc6:
    JMP native_004cadce
native_004cadc8:
    SHR EBX,0xf
native_004cadcb:
    MOVZX EBX,BL
native_004cadce:
    SHL EAX,0x10
native_004cadd1:
    OR EAX,0xff000000
native_004cadd6:
    SHL EDX,0x8
native_004cadd9:
    OR EAX,EDX
native_004caddb:
    OR EAX,EBX
native_004caddd:
    MOV dword ptr [ESP + 0x88],EAX
native_004cade4:
    MOV dword ptr [ESP + 0x70],EAX
native_004cade8:
    FLD dword ptr [ESP + 0x2c]
native_004cadec:
    FNSTCW word ptr [ESP]
native_004cadef:
    MOVZX EAX,word ptr [ESP]
native_004cadf3:
    OR EAX,0xc00
native_004cadf8:
    MOV dword ptr [ESP + 0x8],EAX
native_004cadfc:
    FLDCW word ptr [ESP + 0x8]
native_004cae00:
    FISTP qword ptr [ESP + 0x10]
native_004cae04:
    FLDCW word ptr [ESP]
native_004cae07:
    MOVZX EAX,byte ptr [ESP + 0x10]
native_004cae0c:
    MOV byte ptr [ESP + 0x8b],AL
native_004cae13:
    MOV byte ptr [ESP + 0x73],AL
native_004cae17:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal0092a7c4]
    FLD dword ptr [EDX]
    POP EDX
native_004cae1d:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a2c]
    FILD dword ptr [EDX]
    POP EDX
native_004cae23:
    FILD dword ptr [EBP + 0x2c]
native_004cae26:
    FDIV st(0), ST(1)
native_004cae28:
    FADD st(0), ST(2)
native_004cae2a:
    FSTP dword ptr [ESP + 0xb4]
native_004cae31:
    MOV EDX,dword ptr [ESP + 0xb4]
native_004cae38:
    FLD dword ptr [ESP + 0x3c]
native_004cae3c:
    FST dword ptr [ESP + 0xb8]
native_004cae43:
    MOV dword ptr [ESP + 0x74],EDX
native_004cae47:
    MOV EBX,dword ptr [ESP + 0xb8]
native_004cae4e:
    MOV dword ptr [ESP + 0x78],EBX
native_004cae52:
    MOV EDI,dword ptr [EBP + 0x2c]
native_004cae55:
    INC EDI
native_004cae56:
    MOV dword ptr [ESP + 0x18],EDI
native_004cae5a:
    TEST ESI,ESI
native_004cae5c:
    FILD dword ptr [ESP + 0x18]
native_004cae60:
    FDIVRP ST(2), ST(0)
native_004cae62:
    FXCH ST(2)
native_004cae64:
    FSUBP ST(1), ST(0)
native_004cae66:
    FSTP dword ptr [ESP + 0xac]
native_004cae6d:
    MOV EAX,dword ptr [ESP + 0xac]
native_004cae74:
    FSTP dword ptr [ESP + 0xb0]
native_004cae7b:
    MOV dword ptr [ESP + 0x8c],EAX
native_004cae82:
    MOV EAX,dword ptr [ESP + 0xb0]
native_004cae89:
    MOV dword ptr [ESP + 0x90],EAX
native_004cae90:
    JZ native_004caea2
native_004cae92:
    FSTP ST(0)
native_004cae94:
    MOV EBX,dword ptr [EBP + 0x4]
native_004cae97:
    LEA ESI,[EBX + 0x2c]
native_004cae9a:
    MOV EAX,dword ptr [ESI + 0x4]
native_004cae9d:
    JMP native_004cb084
native_004caea2:
    MOV EBX,dword ptr [EBP + 0x4]
native_004caea5:
    LEA ESI,[EBX + 0x2c]
native_004caea8:
    MOV EAX,dword ptr [ESI + 0x4]
native_004caeab:
    CMP EAX,0x4
native_004caeae:
    JL native_004cb66e
native_004caeb4:
    LEA EDX,[EAX + EAX*0x1]
native_004caeb7:
    ADD EDX,EDX
native_004caeb9:
    SUB EDX,EAX
native_004caebb:
    MOV EDI,dword ptr [ESI + 0x8]
native_004caebe:
    MOV ECX,dword ptr [ESP + 0x64]
native_004caec2:
    MOV dword ptr [EDI + EDX*0x8 + -0x30],ECX
native_004caec6:
    MOV ECX,dword ptr [ESP + 0x68]
native_004caeca:
    MOV dword ptr [EDI + EDX*0x8 + -0x2c],ECX
native_004caece:
    MOV ECX,dword ptr [ESP + 0x6c]
native_004caed2:
    MOV dword ptr [EDI + EDX*0x8 + -0x28],ECX
native_004caed6:
    MOV ECX,dword ptr [ESP + 0x70]
native_004caeda:
    MOV dword ptr [EDI + EDX*0x8 + -0x24],ECX
native_004caede:
    MOV ECX,dword ptr [ESP + 0x74]
native_004caee2:
    MOV dword ptr [EDI + EDX*0x8 + -0x20],ECX
native_004caee6:
    MOV ECX,dword ptr [ESP + 0x78]
native_004caeea:
    MOV dword ptr [EDI + EDX*0x8 + -0x1c],ECX
native_004caeee:
    LEA EDI,[EAX + EAX*0x1]
native_004caef1:
    ADD EDI,EDI
native_004caef3:
    SUB EDI,EAX
native_004caef5:
    MOV ESI,dword ptr [ESI + 0x8]
native_004caef8:
    MOV EAX,dword ptr [ESP + 0x7c]
native_004caefc:
    MOV dword ptr [ESI + EDI*0x8 + -0x18],EAX
native_004caf00:
    MOV EAX,dword ptr [ESP + 0x80]
native_004caf07:
    MOV dword ptr [ESI + EDI*0x8 + -0x14],EAX
native_004caf0b:
    MOV EAX,dword ptr [ESP + 0x84]
native_004caf12:
    MOV dword ptr [ESI + EDI*0x8 + -0x10],EAX
native_004caf16:
    MOV EAX,dword ptr [ESP + 0x88]
native_004caf1d:
    MOV dword ptr [ESI + EDI*0x8 + -0xc],EAX
native_004caf21:
    MOV EAX,dword ptr [ESP + 0x8c]
native_004caf28:
    MOV dword ptr [ESI + EDI*0x8 + -0x8],EAX
native_004caf2c:
    MOV EAX,dword ptr [ESP + 0x90]
native_004caf33:
    MOV dword ptr [ESI + EDI*0x8 + -0x4],EAX
native_004caf37:
    FLD dword ptr [ESP + 0x64]
native_004caf3b:
    FLD dword ptr [EBX + 0x4]
native_004caf3e:
    FCOM ST(1)
native_004caf40:
    FNSTSW AX
native_004caf42:
    SAHF
native_004caf43:
    JA native_004caf47
native_004caf45:
    FST ST(1)
native_004caf47:
    FSTP ST(0)
native_004caf49:
    FST dword ptr [EBX + 0x4]
native_004caf4c:
    FLD dword ptr [ESP + 0x64]
native_004caf50:
    FLD dword ptr [EBX + 0x10]
native_004caf53:
    FCOM ST(1)
native_004caf55:
    FNSTSW AX
native_004caf57:
    SAHF
native_004caf58:
    JC native_004caf5c
native_004caf5a:
    FST ST(1)
native_004caf5c:
    FSTP ST(0)
native_004caf5e:
    FST dword ptr [EBX + 0x10]
native_004caf61:
    FLD dword ptr [ESP + 0x68]
native_004caf65:
    FLD dword ptr [EBX + 0x8]
native_004caf68:
    FCOM ST(1)
native_004caf6a:
    FNSTSW AX
native_004caf6c:
    SAHF
native_004caf6d:
    JA native_004caf71
native_004caf6f:
    FST ST(1)
native_004caf71:
    FSTP ST(0)
native_004caf73:
    FST dword ptr [EBX + 0x8]
native_004caf76:
    FLD dword ptr [ESP + 0x68]
native_004caf7a:
    FLD dword ptr [EBX + 0x14]
native_004caf7d:
    FCOM ST(1)
native_004caf7f:
    FNSTSW AX
native_004caf81:
    SAHF
native_004caf82:
    JC native_004caf86
native_004caf84:
    FST ST(1)
native_004caf86:
    FSTP ST(0)
native_004caf88:
    FST dword ptr [EBX + 0x14]
native_004caf8b:
    FLD dword ptr [ESP + 0x6c]
native_004caf8f:
    FLD dword ptr [EBX + 0xc]
native_004caf92:
    FCOM ST(1)
native_004caf94:
    FNSTSW AX
native_004caf96:
    SAHF
native_004caf97:
    JA native_004caf9b
native_004caf99:
    FST ST(1)
native_004caf9b:
    FSTP ST(0)
native_004caf9d:
    FST dword ptr [EBX + 0xc]
native_004cafa0:
    FLD dword ptr [ESP + 0x6c]
native_004cafa4:
    FLD dword ptr [EBX + 0x18]
native_004cafa7:
    FCOM ST(1)
native_004cafa9:
    FNSTSW AX
native_004cafab:
    SAHF
native_004cafac:
    JC native_004cafb0
native_004cafae:
    FST ST(1)
native_004cafb0:
    FSTP ST(0)
native_004cafb2:
    FST dword ptr [EBX + 0x18]
native_004cafb5:
    FLD dword ptr [ESP + 0x7c]
native_004cafb9:
    FCOM ST(6)
native_004cafbb:
    FNSTSW AX
native_004cafbd:
    SAHF
native_004cafbe:
    FXCH ST(6)
native_004cafc0:
    JC native_004cafc4
native_004cafc2:
    FST ST(6)
native_004cafc4:
    FSTP ST(0)
native_004cafc6:
    FXCH ST(5)
native_004cafc8:
    FST dword ptr [EBX + 0x4]
native_004cafcb:
    FLD dword ptr [ESP + 0x7c]
native_004cafcf:
    FCOM ST(5)
native_004cafd1:
    FNSTSW AX
native_004cafd3:
    SAHF
native_004cafd4:
    FXCH ST(5)
native_004cafd6:
    JA native_004cafda
native_004cafd8:
    FST ST(5)
native_004cafda:
    FSTP ST(0)
native_004cafdc:
    FXCH ST(4)
native_004cafde:
    FST dword ptr [EBX + 0x10]
native_004cafe1:
    FLD dword ptr [ESP + 0x80]
native_004cafe8:
    FCOM ST(4)
native_004cafea:
    FNSTSW AX
native_004cafec:
    SAHF
native_004cafed:
    FXCH ST(4)
native_004cafef:
    JC native_004caff3
native_004caff1:
    FST ST(4)
native_004caff3:
    FSTP ST(0)
native_004caff5:
    FADD st(0), ST(4)
native_004caff7:
    FXCH ST(3)
native_004caff9:
    FST dword ptr [EBX + 0x8]
native_004caffc:
    FLD dword ptr [ESP + 0x80]
native_004cb003:
    FCOM ST(3)
native_004cb005:
    FNSTSW AX
native_004cb007:
    SAHF
native_004cb008:
    FXCH ST(3)
native_004cb00a:
    JA native_004cb00e
native_004cb00c:
    FST ST(3)
native_004cb00e:
    FSTP ST(0)
native_004cb010:
    FXCH ST(2)
native_004cb012:
    FST dword ptr [EBX + 0x14]
native_004cb015:
    FLD dword ptr [ESP + 0x84]
native_004cb01c:
    FCOM ST(2)
native_004cb01e:
    FNSTSW AX
native_004cb020:
    SAHF
native_004cb021:
    FXCH ST(2)
native_004cb023:
    JC native_004cb027
native_004cb025:
    FST ST(2)
native_004cb027:
    FSTP ST(0)
native_004cb029:
    FADD st(0), ST(2)
native_004cb02b:
    FXCH ST(1)
native_004cb02d:
    FST dword ptr [EBX + 0xc]
native_004cb030:
    FLD dword ptr [ESP + 0x84]
native_004cb037:
    FCOM ST(6)
native_004cb039:
    FNSTSW AX
native_004cb03b:
    SAHF
native_004cb03c:
    FXCH ST(6)
native_004cb03e:
    JA native_004cb042
native_004cb040:
    FST ST(6)
native_004cb042:
    FSTP ST(0)
native_004cb044:
    FXCH ST(5)
native_004cb046:
    FST dword ptr [EBX + 0x18]
native_004cb049:
    FADD st(0), ST(5)
native_004cb04b:
    FLD dword ptr [wheelConstant008fb908]
native_004cb051:
    FDIV ST(4), ST(0)
native_004cb053:
    FDIV ST(2), ST(0)
native_004cb055:
    FDIVP ST(1), ST(0)
native_004cb057:
    FXCH ST(3)
native_004cb059:
    FST dword ptr [EBX + 0x1c]
native_004cb05c:
    FSUBP ST(4), ST(0)
native_004cb05e:
    FSUB ST(1), ST(0)
native_004cb060:
    FSTP dword ptr [EBX + 0x20]
native_004cb063:
    FXCH ST(1)
native_004cb065:
    FSUB ST(3), ST(0)
native_004cb067:
    FXCH ST(2)
native_004cb069:
    FMUL st(0), ST(0)
native_004cb06b:
    FXCH ST(2)
native_004cb06d:
    FSTP dword ptr [EBX + 0x24]
native_004cb070:
    FMUL st(0), ST(0)
native_004cb072:
    FADDP ST(1), ST(0)
native_004cb074:
    FXCH ST(1)
native_004cb076:
    FMUL st(0), ST(0)
native_004cb078:
    FADDP ST(1), ST(0)
native_004cb07a:
    FSQRT
native_004cb07c:
    FSTP dword ptr [EBX + 0x28]
native_004cb07f:
    JMP native_004cb428
native_004cb084:
    LEA EDI,[EAX + 0x2]
native_004cb087:
    MOV EDX,dword ptr [ESI]
native_004cb089:
    CMP EDI,EDX
native_004cb08b:
    JG native_004cb111
native_004cb091:
    LEA EDI,[EAX + EAX*0x1]
native_004cb094:
    ADD EDI,EDI
native_004cb096:
    SUB EDI,EAX
native_004cb098:
    ADD EDI,EDI
native_004cb09a:
    ADD EDI,EDI
native_004cb09c:
    ADD EDI,EDI
native_004cb09e:
    ADD EDI,dword ptr [ESI + 0x8]
native_004cb0a1:
    MOV EAX,dword ptr [ESP + 0x64]
native_004cb0a5:
    MOV dword ptr [EDI],EAX
native_004cb0a7:
    MOV EAX,dword ptr [ESP + 0x68]
native_004cb0ab:
    MOV dword ptr [EDI + 0x4],EAX
native_004cb0ae:
    MOV EAX,dword ptr [ESP + 0x6c]
native_004cb0b2:
    MOV dword ptr [EDI + 0x8],EAX
native_004cb0b5:
    MOV EAX,dword ptr [ESP + 0x70]
native_004cb0b9:
    MOV dword ptr [EDI + 0xc],EAX
native_004cb0bc:
    MOV EAX,dword ptr [ESP + 0x74]
native_004cb0c0:
    MOV dword ptr [EDI + 0x10],EAX
native_004cb0c3:
    MOV EAX,dword ptr [ESP + 0x78]
native_004cb0c7:
    MOV dword ptr [EDI + 0x14],EAX
native_004cb0ca:
    MOV EAX,dword ptr [ESP + 0x7c]
native_004cb0ce:
    MOV dword ptr [EDI + 0x18],EAX
native_004cb0d1:
    MOV EAX,dword ptr [ESP + 0x80]
native_004cb0d8:
    MOV dword ptr [EDI + 0x1c],EAX
native_004cb0db:
    MOV EAX,dword ptr [ESP + 0x84]
native_004cb0e2:
    MOV dword ptr [EDI + 0x20],EAX
native_004cb0e5:
    MOV EAX,dword ptr [ESP + 0x88]
native_004cb0ec:
    MOV dword ptr [EDI + 0x24],EAX
native_004cb0ef:
    MOV EAX,dword ptr [ESP + 0x8c]
native_004cb0f6:
    MOV dword ptr [EDI + 0x28],EAX
native_004cb0f9:
    MOV EAX,dword ptr [ESP + 0x90]
native_004cb100:
    MOV dword ptr [EDI + 0x2c],EAX
native_004cb103:
    MOV EDI,dword ptr [ESI + 0x4]
native_004cb106:
    ADD EDI,0x2
native_004cb109:
    MOV dword ptr [ESI + 0x4],EDI
native_004cb10c:
    JMP native_004cb1ed
native_004cb111:
    JLE native_004cb12e
native_004cb113:
    ADD EDI,0x7
native_004cb116:
    MOV EAX,0x80000001
native_004cb11b:
    IMUL EDI
native_004cb11d:
    ADD EDX,EDI
native_004cb11f:
    SAR EDX,0x2
native_004cb122:
    SAR EDI,0x1f
native_004cb125:
    SUB EDX,EDI
native_004cb127:
    ADD EDX,EDX
native_004cb129:
    ADD EDX,EDX
native_004cb12b:
    LEA EDI,[EDX + EDX*0x1]
native_004cb12e:
    MOV ECX,dword ptr [ESI + 0xc]
native_004cb131:
    LEA EAX,[EDI + EDI*0x1]
native_004cb134:
    ADD EAX,EAX
native_004cb136:
    MOV dword ptr [ESP + 0x28],ECX
native_004cb13a:
    SUB EAX,EDI
native_004cb13c:
    ADD EAX,EAX
native_004cb13e:
    ADD EAX,EAX
native_004cb140:
    ADD EAX,EAX
native_004cb142:
    MOV EDI,dword ptr [ECX]
native_004cb144:
    PUSH EAX
native_004cb145:
    PUSH dword ptr [ESI + 0x8]
native_004cb148:
    CALL dword ptr [EDI + 0x20]
native_004cb14b:
    MOV EDI,EAX
native_004cb14d:
    MOV ECX,dword ptr [ESP + 0x28]
native_004cb151:
    MOV EAX,dword ptr [ECX]
native_004cb153:
    PUSH EDI
native_004cb154:
    CALL dword ptr [EAX + 0x8]
native_004cb157:
    MOV EDX,EAX
native_004cb159:
    TEST EDI,EDI
native_004cb15b:
    JZ native_004cb485
native_004cb161:
    MOV EAX,0xaaaaaaab
native_004cb166:
    MUL EDX
native_004cb168:
    SHR EDX,0x4
native_004cb16b:
    MOV dword ptr [ESI],EDX
native_004cb16d:
    MOV EDX,dword ptr [ESI + 0x4]
native_004cb170:
    MOV dword ptr [ESI + 0x8],EDI
native_004cb173:
    LEA EAX,[EDX + EDX*0x1]
native_004cb176:
    ADD EAX,EAX
native_004cb178:
    SUB EAX,EDX
native_004cb17a:
    ADD EAX,EAX
native_004cb17c:
    ADD EAX,EAX
native_004cb17e:
    ADD EAX,EAX
native_004cb180:
    ADD EAX,EDI
native_004cb182:
    MOV EDI,dword ptr [ESP + 0x64]
native_004cb186:
    MOV dword ptr [EAX],EDI
native_004cb188:
    MOV EDI,dword ptr [ESP + 0x68]
native_004cb18c:
    MOV dword ptr [EAX + 0x4],EDI
native_004cb18f:
    MOV EDI,dword ptr [ESP + 0x6c]
native_004cb193:
    MOV dword ptr [EAX + 0x8],EDI
native_004cb196:
    MOV EDI,dword ptr [ESP + 0x70]
native_004cb19a:
    MOV dword ptr [EAX + 0xc],EDI
native_004cb19d:
    MOV EDI,dword ptr [ESP + 0x74]
native_004cb1a1:
    MOV dword ptr [EAX + 0x10],EDI
native_004cb1a4:
    MOV EDI,dword ptr [ESP + 0x78]
native_004cb1a8:
    MOV dword ptr [EAX + 0x14],EDI
native_004cb1ab:
    MOV EDI,dword ptr [ESP + 0x7c]
native_004cb1af:
    MOV dword ptr [EAX + 0x18],EDI
native_004cb1b2:
    MOV EDI,dword ptr [ESP + 0x80]
native_004cb1b9:
    MOV dword ptr [EAX + 0x1c],EDI
native_004cb1bc:
    MOV EDI,dword ptr [ESP + 0x84]
native_004cb1c3:
    MOV dword ptr [EAX + 0x20],EDI
native_004cb1c6:
    MOV EDI,dword ptr [ESP + 0x88]
native_004cb1cd:
    MOV dword ptr [EAX + 0x24],EDI
native_004cb1d0:
    MOV EDI,dword ptr [ESP + 0x8c]
native_004cb1d7:
    MOV dword ptr [EAX + 0x28],EDI
native_004cb1da:
    MOV EDI,dword ptr [ESP + 0x90]
native_004cb1e1:
    MOV dword ptr [EAX + 0x2c],EDI
native_004cb1e4:
    MOV EDX,dword ptr [ESI + 0x4]
native_004cb1e7:
    ADD EDX,0x2
native_004cb1ea:
    MOV dword ptr [ESI + 0x4],EDX
native_004cb1ed:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a28]
    MOV EAX,[EDX]
    POP EDX
native_004cb1f2:
    ADD EAX,0x2
native_004cb1f5:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a28]
    MOV [EDX],EAX
    POP EDX
native_004cb1fa:
    MOV EAX,dword ptr [EBX + 0x30]
native_004cb1fd:
    CMP EAX,0x2
native_004cb200:
    JLE native_004cb2da
native_004cb206:
    LEA EDI,[EBX + 0x3c]
native_004cb209:
    MOV ESI,dword ptr [EBX + 0x4c]
native_004cb20c:
    CMP ESI,dword ptr [EBX + 0x40]
native_004cb20f:
    JNZ native_004cb2d4
native_004cb215:
    XOR ESI,ESI
native_004cb217:
    MOV dword ptr [ESP + 0x28],EAX
native_004cb21b:
    MOV dword ptr [ESP + 0x20],EBX
native_004cb21f:
    MOV dword ptr [ESP + 0x24],EBP
native_004cb223:
    MOVZX EAX,word ptr [ESI + wheelIndexPattern]
native_004cb22a:
    MOV ECX,dword ptr [ESP + 0x28]
native_004cb22e:
    LEA EBX,[EAX + ECX*0x1 + -0x4]
native_004cb232:
    MOV dword ptr [ESP + 0x60],EBX
native_004cb236:
    MOV ECX,dword ptr [EDI + 0x4]
native_004cb239:
    LEA EAX,[ECX + 0x1]
native_004cb23c:
    MOV EBX,dword ptr [EDI]
native_004cb23e:
    ADD ESI,0x2
native_004cb241:
    CMP EAX,EBX
native_004cb243:
    JG native_004cb25b
native_004cb245:
    ADD ECX,ECX
native_004cb247:
    ADD ECX,ECX
native_004cb249:
    ADD ECX,dword ptr [EDI + 0x8]
native_004cb24c:
    MOV EAX,dword ptr [ESP + 0x60]
native_004cb250:
    MOV dword ptr [ECX],EAX
native_004cb252:
    MOV EAX,dword ptr [EDI + 0x4]
native_004cb255:
    INC EAX
native_004cb256:
    MOV dword ptr [EDI + 0x4],EAX
native_004cb259:
    JMP native_004cb2c0
native_004cb25b:
    JLE native_004cb27e
native_004cb25d:
    ADD ECX,0x30
native_004cb260:
    MOV EAX,0x2aaaaaab
native_004cb265:
    IMUL ECX
native_004cb267:
    SAR EDX,0x3
native_004cb26a:
    SAR ECX,0x1f
native_004cb26d:
    SUB EDX,ECX
native_004cb26f:
    LEA EAX,[EDX + EDX*0x1]
native_004cb272:
    ADD EAX,EAX
native_004cb274:
    SUB EAX,EDX
native_004cb276:
    ADD EAX,EAX
native_004cb278:
    ADD EAX,EAX
native_004cb27a:
    ADD EAX,EAX
native_004cb27c:
    ADD EAX,EAX
native_004cb27e:
    MOV EBX,dword ptr [EDI + 0xc]
native_004cb281:
    ADD EAX,EAX
native_004cb283:
    ADD EAX,EAX
native_004cb285:
    MOV EBP,dword ptr [EBX]
native_004cb287:
    MOV ECX,EBX
native_004cb289:
    PUSH EAX
native_004cb28a:
    PUSH dword ptr [EDI + 0x8]
native_004cb28d:
    CALL dword ptr [EBP + 0x20]
native_004cb290:
    MOV EBP,EAX
native_004cb292:
    MOV EAX,dword ptr [EBX]
native_004cb294:
    MOV ECX,EBX
native_004cb296:
    PUSH EBP
native_004cb297:
    CALL dword ptr [EAX + 0x8]
native_004cb29a:
    TEST EBP,EBP
native_004cb29c:
    JZ native_004cb461
native_004cb2a2:
    SHR EAX,0x2
native_004cb2a5:
    MOV ECX,dword ptr [EDI + 0x4]
native_004cb2a8:
    MOV dword ptr [EDI],EAX
native_004cb2aa:
    MOV dword ptr [EDI + 0x8],EBP
native_004cb2ad:
    ADD ECX,ECX
native_004cb2af:
    ADD ECX,ECX
native_004cb2b1:
    ADD ECX,EBP
native_004cb2b3:
    MOV EAX,dword ptr [ESP + 0x60]
native_004cb2b7:
    MOV dword ptr [ECX],EAX
native_004cb2b9:
    MOV ECX,dword ptr [EDI + 0x4]
native_004cb2bc:
    INC ECX
native_004cb2bd:
    MOV dword ptr [EDI + 0x4],ECX
native_004cb2c0:
    CMP ESI,0xc
native_004cb2c3:
    JL native_004cb223
native_004cb2c9:
    MOV EBX,dword ptr [ESP + 0x20]
native_004cb2cd:
    MOV EBP,dword ptr [ESP + 0x24]
native_004cb2d1:
    MOV ESI,dword ptr [EBX + 0x4c]
native_004cb2d4:
    ADD ESI,0x6
native_004cb2d7:
    MOV dword ptr [EBX + 0x4c],ESI
native_004cb2da:
    FLD dword ptr [ESP + 0x64]
native_004cb2de:
    FLD dword ptr [EBX + 0x4]
native_004cb2e1:
    FCOM ST(1)
native_004cb2e3:
    FNSTSW AX
native_004cb2e5:
    SAHF
native_004cb2e6:
    JA native_004cb2ea
native_004cb2e8:
    FST ST(1)
native_004cb2ea:
    FSTP ST(0)
native_004cb2ec:
    FST dword ptr [EBX + 0x4]
native_004cb2ef:
    FLD dword ptr [ESP + 0x64]
native_004cb2f3:
    FLD dword ptr [EBX + 0x10]
native_004cb2f6:
    FCOM ST(1)
native_004cb2f8:
    FNSTSW AX
native_004cb2fa:
    SAHF
native_004cb2fb:
    JC native_004cb2ff
native_004cb2fd:
    FST ST(1)
native_004cb2ff:
    FSTP ST(0)
native_004cb301:
    FST dword ptr [EBX + 0x10]
native_004cb304:
    FLD dword ptr [ESP + 0x68]
native_004cb308:
    FLD dword ptr [EBX + 0x8]
native_004cb30b:
    FCOM ST(1)
native_004cb30d:
    FNSTSW AX
native_004cb30f:
    SAHF
native_004cb310:
    JA native_004cb314
native_004cb312:
    FST ST(1)
native_004cb314:
    FSTP ST(0)
native_004cb316:
    FST dword ptr [EBX + 0x8]
native_004cb319:
    FLD dword ptr [ESP + 0x68]
native_004cb31d:
    FLD dword ptr [EBX + 0x14]
native_004cb320:
    FCOM ST(1)
native_004cb322:
    FNSTSW AX
native_004cb324:
    SAHF
native_004cb325:
    JC native_004cb329
native_004cb327:
    FST ST(1)
native_004cb329:
    FSTP ST(0)
native_004cb32b:
    FST dword ptr [EBX + 0x14]
native_004cb32e:
    FLD dword ptr [ESP + 0x6c]
native_004cb332:
    FLD dword ptr [EBX + 0xc]
native_004cb335:
    FCOM ST(1)
native_004cb337:
    FNSTSW AX
native_004cb339:
    SAHF
native_004cb33a:
    JA native_004cb33e
native_004cb33c:
    FST ST(1)
native_004cb33e:
    FSTP ST(0)
native_004cb340:
    FST dword ptr [EBX + 0xc]
native_004cb343:
    FLD dword ptr [ESP + 0x6c]
native_004cb347:
    FLD dword ptr [EBX + 0x18]
native_004cb34a:
    FCOM ST(1)
native_004cb34c:
    FNSTSW AX
native_004cb34e:
    SAHF
native_004cb34f:
    JC native_004cb353
native_004cb351:
    FST ST(1)
native_004cb353:
    FSTP ST(0)
native_004cb355:
    FST dword ptr [EBX + 0x18]
native_004cb358:
    FLD dword ptr [ESP + 0x7c]
native_004cb35c:
    FCOM ST(6)
native_004cb35e:
    FNSTSW AX
native_004cb360:
    SAHF
native_004cb361:
    FXCH ST(6)
native_004cb363:
    JC native_004cb367
native_004cb365:
    FST ST(6)
native_004cb367:
    FSTP ST(0)
native_004cb369:
    FXCH ST(5)
native_004cb36b:
    FST dword ptr [EBX + 0x4]
native_004cb36e:
    FLD dword ptr [ESP + 0x7c]
native_004cb372:
    FCOM ST(5)
native_004cb374:
    FNSTSW AX
native_004cb376:
    SAHF
native_004cb377:
    FXCH ST(5)
native_004cb379:
    JA native_004cb37d
native_004cb37b:
    FST ST(5)
native_004cb37d:
    FSTP ST(0)
native_004cb37f:
    FXCH ST(4)
native_004cb381:
    FST dword ptr [EBX + 0x10]
native_004cb384:
    FLD dword ptr [ESP + 0x80]
native_004cb38b:
    FCOM ST(4)
native_004cb38d:
    FNSTSW AX
native_004cb38f:
    SAHF
native_004cb390:
    FXCH ST(4)
native_004cb392:
    JC native_004cb396
native_004cb394:
    FST ST(4)
native_004cb396:
    FSTP ST(0)
native_004cb398:
    FADD st(0), ST(4)
native_004cb39a:
    FXCH ST(3)
native_004cb39c:
    FST dword ptr [EBX + 0x8]
native_004cb39f:
    FLD dword ptr [ESP + 0x80]
native_004cb3a6:
    FCOM ST(3)
native_004cb3a8:
    FNSTSW AX
native_004cb3aa:
    SAHF
native_004cb3ab:
    FXCH ST(3)
native_004cb3ad:
    JA native_004cb3b1
native_004cb3af:
    FST ST(3)
native_004cb3b1:
    FSTP ST(0)
native_004cb3b3:
    FXCH ST(2)
native_004cb3b5:
    FST dword ptr [EBX + 0x14]
native_004cb3b8:
    FLD dword ptr [ESP + 0x84]
native_004cb3bf:
    FCOM ST(2)
native_004cb3c1:
    FNSTSW AX
native_004cb3c3:
    SAHF
native_004cb3c4:
    FXCH ST(2)
native_004cb3c6:
    JC native_004cb3ca
native_004cb3c8:
    FST ST(2)
native_004cb3ca:
    FSTP ST(0)
native_004cb3cc:
    FADD st(0), ST(2)
native_004cb3ce:
    FXCH ST(1)
native_004cb3d0:
    FST dword ptr [EBX + 0xc]
native_004cb3d3:
    FLD dword ptr [ESP + 0x84]
native_004cb3da:
    FCOM ST(6)
native_004cb3dc:
    FNSTSW AX
native_004cb3de:
    SAHF
native_004cb3df:
    FXCH ST(6)
native_004cb3e1:
    JA native_004cb3e5
native_004cb3e3:
    FST ST(6)
native_004cb3e5:
    FSTP ST(0)
native_004cb3e7:
    FXCH ST(5)
native_004cb3e9:
    FST dword ptr [EBX + 0x18]
native_004cb3ec:
    FADD st(0), ST(5)
native_004cb3ee:
    FLD dword ptr [wheelConstant008fb908]
native_004cb3f4:
    FDIV ST(4), ST(0)
native_004cb3f6:
    FDIV ST(2), ST(0)
native_004cb3f8:
    FDIVP ST(1), ST(0)
native_004cb3fa:
    FXCH ST(3)
native_004cb3fc:
    FST dword ptr [EBX + 0x1c]
native_004cb3ff:
    FSUBP ST(4), ST(0)
native_004cb401:
    FSUB ST(1), ST(0)
native_004cb403:
    FSTP dword ptr [EBX + 0x20]
native_004cb406:
    FXCH ST(1)
native_004cb408:
    FSUB ST(3), ST(0)
native_004cb40a:
    FXCH ST(2)
native_004cb40c:
    FMUL st(0), ST(0)
native_004cb40e:
    FXCH ST(2)
native_004cb410:
    FSTP dword ptr [EBX + 0x24]
native_004cb413:
    FMUL st(0), ST(0)
native_004cb415:
    FADDP ST(1), ST(0)
native_004cb417:
    FXCH ST(1)
native_004cb419:
    FMUL st(0), ST(0)
native_004cb41b:
    FADDP ST(1), ST(0)
native_004cb41d:
    FSQRT
native_004cb41f:
    FSTP dword ptr [EBX + 0x28]
native_004cb422:
    FLD dword ptr [wheelConstant008fb8fc]
native_004cb428:
    MOV EBX,dword ptr [ESP + 0xe0]
native_004cb42f:
    MOV EAX,dword ptr [EBX]
native_004cb431:
    MOV dword ptr [EBP + 0x8],EAX
native_004cb434:
    MOV EDX,dword ptr [EBX + 0x4]
native_004cb437:
    MOV EAX,0x1
native_004cb43c:
    MOV dword ptr [EBP + 0xc],EDX
native_004cb43f:
    MOV ESI,dword ptr [EBX + 0x8]
native_004cb442:
    MOV dword ptr [EBP + 0x10],ESI
native_004cb445:
    FSTP dword ptr [EBP + 0x34]
native_004cb448:
    TEST EAX,EAX
native_004cb44a:
    JNZ native_004cb454
native_004cb44c:
    MOV EAX,dword ptr [EBP]
native_004cb44f:
    MOV ECX,EBP
native_004cb451:
    CALL dword ptr [EAX + 0x4]
native_004cb454:
    ADD ESP,0xc8
native_004cb45a:
    POP EBX
native_004cb45b:
    POP EBP
native_004cb45c:
    POP ESI
native_004cb45d:
    POP EDI
native_004cb45e:
    RET 0x1c
native_004cb461:
    LEA ECX,[EDI + 0x8]
native_004cb464:
    LEA EBX,[EDI + 0x4]
native_004cb467:
    LEA EAX,[ESP + 0x60]
native_004cb46b:
    PUSH 0x30
native_004cb46d:
    MOV EDX,EDI
native_004cb46f:
    PUSH EAX
native_004cb470:
    PUSH 0x4
native_004cb472:
    PUSH 0x1
native_004cb474:
    PUSH dword ptr [EDI + 0x4]
native_004cb477:
    PUSH dword ptr [EDI + 0xc]
native_004cb47a:
    PUSH EBX
native_004cb47b:
    CALL wheelInsertArray
native_004cb480:
    JMP native_004cb2c0
native_004cb485:
    LEA ECX,[ESI + 0x8]
native_004cb488:
    LEA EDI,[ESI + 0x4]
native_004cb48b:
    LEA EAX,[ESP + 0x64]
native_004cb48f:
    PUSH 0x8
native_004cb491:
    MOV EDX,ESI
native_004cb493:
    PUSH EAX
native_004cb494:
    PUSH 0x18
native_004cb496:
    PUSH 0x2
native_004cb498:
    PUSH dword ptr [ESI + 0x4]
native_004cb49b:
    PUSH dword ptr [ESI + 0xc]
native_004cb49e:
    PUSH EDI
native_004cb49f:
    CALL wheelInsertArray
native_004cb4a4:
    JMP native_004cb1ed
native_004cb4a9:
    FXCH ST(5)
native_004cb4ab:
    FST dword ptr [ESP + 0x44]
native_004cb4af:
    FST dword ptr [ESP + 0x40]
native_004cb4b3:
    FST dword ptr [ESP + 0x48]
native_004cb4b7:
    FXCH ST(5)
native_004cb4b9:
    JMP native_004cac37
native_004cb4be:
    MOV EBX,dword ptr [ESP + 0xe4]
native_004cb4c5:
    MOV ESI,dword ptr [ESP + 0xe4]
native_004cb4cc:
    FLD dword ptr [EBX]
native_004cb4ce:
    MOV EBX,dword ptr [ESP + 0xe4]
native_004cb4d5:
    FST dword ptr [ESP + 0x30]
native_004cb4d9:
    FMUL st(0), ST(0)
native_004cb4db:
    FLD dword ptr [ESI + 0x4]
native_004cb4de:
    FST dword ptr [ESP + 0x48]
native_004cb4e2:
    FLD dword ptr [EBX + 0x8]
native_004cb4e5:
    FXCH ST(1)
native_004cb4e7:
    FMUL st(0), ST(0)
native_004cb4e9:
    FXCH ST(1)
native_004cb4eb:
    FST dword ptr [ESP + 0x38]
native_004cb4ef:
    FXCH ST(1)
native_004cb4f1:
    FADDP ST(2), ST(0)
native_004cb4f3:
    FMUL st(0), ST(0)
native_004cb4f5:
    FADDP ST(1), ST(0)
native_004cb4f7:
    FSQRT
native_004cb4f9:
    FCOM ST(4)
native_004cb4fb:
    FNSTSW AX
native_004cb4fd:
    SAHF
native_004cb4fe:
    JZ native_004cb528
native_004cb500:
    FLD dword ptr [ESP + 0x30]
native_004cb504:
    FDIV st(0), ST(1)
native_004cb506:
    FSTP dword ptr [ESP + 0x30]
native_004cb50a:
    FLD dword ptr [ESP + 0x48]
native_004cb50e:
    FDIV st(0), ST(1)
native_004cb510:
    FSTP dword ptr [ESP + 0x48]
native_004cb514:
    FLD dword ptr [ESP + 0x38]
native_004cb518:
    FDIVRP ST(1), ST(0)
native_004cb51a:
    FSTP dword ptr [ESP + 0x38]
native_004cb51e:
    MOV ESI,0x1
native_004cb523:
    JMP native_004cab23
native_004cb528:
    FSTP ST(0)
native_004cb52a:
    FXCH ST(3)
native_004cb52c:
    FST dword ptr [ESP + 0x30]
native_004cb530:
    FST dword ptr [ESP + 0x48]
native_004cb534:
    FST dword ptr [ESP + 0x38]
native_004cb538:
    FXCH ST(3)
native_004cb53a:
    JMP native_004cb51e
native_004cb53c:
    MOV EAX,dword ptr [ESP + 0xe4]
native_004cb543:
    FLD dword ptr [EAX]
native_004cb545:
    FST dword ptr [ESP + 0x30]
native_004cb549:
    MOV EAX,dword ptr [ESP + 0xe4]
native_004cb550:
    FLD dword ptr [EAX + 0x4]
native_004cb553:
    MOV EAX,dword ptr [ESP + 0xe4]
native_004cb55a:
    FXCH ST(1)
native_004cb55c:
    FMUL st(0), ST(0)
native_004cb55e:
    FXCH ST(1)
native_004cb560:
    FST dword ptr [ESP + 0x48]
native_004cb564:
    FMUL st(0), ST(0)
native_004cb566:
    FLD dword ptr [EAX + 0x8]
native_004cb569:
    FXCH ST(1)
native_004cb56b:
    FADDP ST(2), ST(0)
native_004cb56d:
    FST dword ptr [ESP + 0x38]
native_004cb571:
    FMUL st(0), ST(0)
native_004cb573:
    FADDP ST(1), ST(0)
native_004cb575:
    FSQRT
native_004cb577:
    FCOM ST(4)
native_004cb579:
    FNSTSW AX
native_004cb57b:
    SAHF
native_004cb57c:
    JZ native_004cb5a1
native_004cb57e:
    FLD dword ptr [ESP + 0x30]
native_004cb582:
    FDIV st(0), ST(1)
native_004cb584:
    FSTP dword ptr [ESP + 0x30]
native_004cb588:
    FLD dword ptr [ESP + 0x48]
native_004cb58c:
    FDIV st(0), ST(1)
native_004cb58e:
    FSTP dword ptr [ESP + 0x48]
native_004cb592:
    FLD dword ptr [ESP + 0x38]
native_004cb596:
    FDIVRP ST(1), ST(0)
native_004cb598:
    FSTP dword ptr [ESP + 0x38]
native_004cb59c:
    JMP native_004caa9a
native_004cb5a1:
    FSTP ST(0)
native_004cb5a3:
    FXCH ST(3)
native_004cb5a5:
    FST dword ptr [ESP + 0x30]
native_004cb5a9:
    FST dword ptr [ESP + 0x48]
native_004cb5ad:
    FST dword ptr [ESP + 0x38]
native_004cb5b1:
    FXCH ST(3)
native_004cb5b3:
    JMP native_004caa9a
native_004cb5b8:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a28]
    MOV EAX,[EDX]
    POP EDX
native_004cb5bd:
    ADD EAX,0x2
native_004cb5c0:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal0092a7b8]
    CMP EAX,dword ptr [EDX]
    POP EDX
native_004cb5c6:
    JLE native_004cb5d8
native_004cb5c8:
    CALL wheelRecycleStorage
native_004cb5cd:
    MOVZX EAX,AL
native_004cb5d0:
    TEST EAX,EAX
native_004cb5d2:
    JNZ native_004cb5d8
native_004cb5d4:
    XOR EAX,EAX
native_004cb5d6:
    JMP native_004cb5dd
native_004cb5d8:
    MOV EAX,0x1
native_004cb5dd:
    TEST EAX,EAX
native_004cb5df:
    JNZ native_004cb5ee
native_004cb5e1:
    ADD ESP,0xc8
native_004cb5e7:
    POP EBX
native_004cb5e8:
    POP EBP
native_004cb5e9:
    POP ESI
native_004cb5ea:
    POP EDI
native_004cb5eb:
    RET 0x1c
native_004cb5ee:
    CALL wheelAcquireStorage
native_004cb5f3:
    MOV EDX,EAX
native_004cb5f5:
    MOV dword ptr [EBP + 0x4],EDX
native_004cb5f8:
    TEST EDX,EDX
native_004cb5fa:
    JZ native_004cb454
native_004cb600:
    MOV ESI,dword ptr [ESP + 0xe0]
native_004cb607:
    MOV EDI,dword ptr [ESI]
native_004cb609:
    MOV dword ptr [EBP + 0x8],EDI
native_004cb60c:
    MOV EDI,dword ptr [ESI + 0x4]
native_004cb60f:
    MOV dword ptr [EBP + 0xc],EDI
native_004cb612:
    MOV EDI,dword ptr [ESI + 0x8]
native_004cb615:
    MOV dword ptr [EBP + 0x10],EDI
native_004cb618:
    MOV EDI,dword ptr [ESI]
native_004cb61a:
    MOV dword ptr [EBP + 0x14],EDI
native_004cb61d:
    MOV EDI,dword ptr [ESI + 0x4]
native_004cb620:
    MOV dword ptr [EBP + 0x18],EDI
native_004cb623:
    MOV ESI,dword ptr [ESI + 0x8]
native_004cb626:
    XOR EDI,EDI
native_004cb628:
    MOV dword ptr [EBP + 0x1c],ESI
native_004cb62b:
    MOV ESI,0x1
native_004cb630:
    FLD dword ptr [wheelConstant008fb8fc]
native_004cb636:
    FLD dword ptr [wheelConstant008fb8fc]
native_004cb63c:
    MOV dword ptr [EBP + 0x30],0x0
native_004cb643:
    MOV dword ptr [EBP + 0x2c],EBX
native_004cb646:
    JMP native_004caa49
native_004cb64b:
    FSTP ST(3)
native_004cb64d:
    FSTP ST(1)
native_004cb64f:
    FSTP ST(2)
native_004cb651:
    FSTP ST(1)
native_004cb653:
    FLD dword ptr [wheelConstant008fb8fc]
native_004cb659:
    FLD dword ptr [wheelConstant008fb8fc]
native_004cb65f:
    FLD dword ptr [wheelConstant008fb8fc]
native_004cb665:
    FXCH ST(2)
native_004cb667:
    FXCH ST(3)
native_004cb669:
    JMP native_004ca87f
native_004cb66e:
    FSTP ST(0)
native_004cb670:
    JMP native_004cb084
