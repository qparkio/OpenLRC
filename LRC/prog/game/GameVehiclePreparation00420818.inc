// Native 00420818, source-only transcription from output/garage_factory_visual_delegate.
native_00420818:
    SUB ESP,0x20
native_0042081b:
    MOV EDX,dword ptr [ESP + 0x24]
native_0042081f:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    MOVZX EAX,byte ptr [ECX+0x40]
    POP ECX
native_00420826:
    TEST EAX,EAX
native_00420828:
    JNZ native_00420832
native_0042082a:
    XOR EAX,EAX
native_0042082c:
    ADD ESP,0x20
native_0042082f:
    RET 0x8
native_00420832:
    FLD dword ptr [EDX]
native_00420834:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x44]
    POP ECX
native_0042083a:
    FSUBR st(0), ST(1)
native_0042083c:
    FMUL st(0), ST(0)
native_0042083e:
    FLD dword ptr [EDX + 0x4]
native_00420841:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x48]
    POP ECX
native_00420847:
    FSUBR st(0), ST(1)
native_00420849:
    FMUL st(0), ST(0)
native_0042084b:
    FADDP ST(2), ST(0)
native_0042084d:
    FLD dword ptr [EDX + 0x8]
native_00420850:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x4c]
    POP ECX
native_00420856:
    FSUBR st(0), ST(1)
native_00420858:
    FMUL st(0), ST(0)
native_0042085a:
    FADDP ST(3), ST(0)
native_0042085c:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x50]
    POP ECX
native_00420862:
    FLD dword ptr [EDX + 0xc]
native_00420865:
    FADD ST(1), ST(0)
native_00420867:
    FXCH ST(1)
native_00420869:
    FMUL st(0), ST(0)
native_0042086b:
    FCOMP ST(4)
native_0042086d:
    FXCH ST(3)
native_0042086f:
    FSTP ST(0)
native_00420871:
    FNSTSW AX
native_00420873:
    SAHF
native_00420874:
    JNC native_00420886
native_00420876:
    FSTP ST(3)
native_00420878:
    FSTP ST(1)
native_0042087a:
    FSTP ST(1)
native_0042087c:
    FSTP ST(0)
native_0042087e:
    XOR EAX,EAX
native_00420880:
    ADD ESP,0x20
native_00420883:
    RET 0x8
native_00420886:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x8]
    POP ECX
native_0042088c:
    FMUL st(0), ST(4)
native_0042088e:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FADD dword ptr [ECX+0x38]
    POP ECX
native_00420894:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x18]
    POP ECX
native_0042089a:
    FMUL st(0), ST(3)
native_0042089c:
    FADDP ST(1), ST(0)
native_0042089e:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x28]
    POP ECX
native_004208a4:
    FMUL st(0), ST(2)
native_004208a6:
    FADDP ST(1), ST(0)
native_004208a8:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x5c]
    POP ECX
native_004208ae:
    FMUL st(0), ST(4)
native_004208b0:
    FLD ST(1)
native_004208b2:
    FADD st(0), ST(1)
native_004208b4:
    FCOM dword ptr [preparationConstant008f97e8]
native_004208ba:
    FNSTSW AX
native_004208bc:
    SAHF
native_004208bd:
    JA native_004208d7
native_004208bf:
    FSTP ST(6)
native_004208c1:
    FSTP ST(1)
native_004208c3:
    FSTP ST(4)
native_004208c5:
    FSTP ST(2)
native_004208c7:
    FSTP ST(1)
native_004208c9:
    FSTP ST(0)
native_004208cb:
    FSTP ST(0)
native_004208cd:
    MOV EAX,0x20fff
native_004208d2:
    JMP native_00420aa3
native_004208d7:
    FXCH ST(6)
native_004208d9:
    FST dword ptr [ESP + 0x1c]
native_004208dd:
    FXCH ST(1)
native_004208df:
    FSUBP ST(2), ST(0)
native_004208e1:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0xc]
    POP ECX
native_004208e7:
    FMULP ST(1), ST(0)
native_004208e9:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FADD dword ptr [ECX+0x3c]
    POP ECX
native_004208ef:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x1c]
    POP ECX
native_004208f5:
    FMUL st(0), ST(4)
native_004208f7:
    FADDP ST(1), ST(0)
native_004208f9:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x2c]
    POP ECX
native_004208ff:
    FMUL st(0), ST(3)
native_00420901:
    FADDP ST(1), ST(0)
native_00420903:
    FST dword ptr [ESP + 0x14]
native_00420907:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x60]
    POP ECX
native_0042090d:
    FMUL st(0), ST(5)
native_0042090f:
    FSUB ST(1), ST(0)
native_00420911:
    FSTP dword ptr [ESP + 0x18]
native_00420915:
    FCOM ST(1)
native_00420917:
    FNSTSW AX
native_00420919:
    SAHF
native_0042091a:
    FSTP dword ptr [ESP + 0x10]
native_0042091e:
    FLD dword ptr [ESP + 0x1c]
native_00420922:
    JNC native_0042093a
native_00420924:
    FSTP ST(0)
native_00420926:
    FSTP ST(0)
native_00420928:
    FSTP ST(3)
native_0042092a:
    FSTP ST(1)
native_0042092c:
    FSTP ST(1)
native_0042092e:
    FSTP ST(0)
native_00420930:
    MOV EAX,0x10fff
native_00420935:
    JMP native_00420aa3
native_0042093a:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x0]
    POP ECX
native_00420940:
    FMUL st(0), ST(1)
native_00420942:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FADD dword ptr [ECX+0x30]
    POP ECX
native_00420948:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x10]
    POP ECX
native_0042094e:
    FMUL st(0), ST(5)
native_00420950:
    FADDP ST(1), ST(0)
native_00420952:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x20]
    POP ECX
native_00420958:
    FMUL st(0), ST(4)
native_0042095a:
    FADDP ST(1), ST(0)
native_0042095c:
    FST dword ptr [ESP + 0xc]
native_00420960:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x54]
    POP ECX
native_00420966:
    FMUL st(0), ST(6)
native_00420968:
    FADD ST(1), ST(0)
native_0042096a:
    FSTP dword ptr [ESP]
native_0042096d:
    FST dword ptr [ESP + 0x4]
native_00420971:
    FLD dword ptr [ESP + 0x14]
native_00420975:
    FADD dword ptr [ESP + 0x18]
native_00420979:
    FCHS
native_0042097b:
    FXCH ST(1)
native_0042097d:
    FCOMP ST(1)
native_0042097f:
    FNSTSW AX
native_00420981:
    SAHF
native_00420982:
    FSTP dword ptr [ESP + 0x8]
native_00420986:
    JBE native_00420a92
native_0042098c:
    FLD dword ptr [ESP + 0xc]
native_00420990:
    FSUB dword ptr [ESP]
native_00420993:
    FST dword ptr [ESP + 0xc]
native_00420997:
    FLD dword ptr [ESP + 0x14]
native_0042099b:
    FADD dword ptr [ESP + 0x18]
native_0042099f:
    FXCH ST(1)
native_004209a1:
    FCOMP ST(1)
native_004209a3:
    FNSTSW AX
native_004209a5:
    SAHF
native_004209a6:
    FSTP dword ptr [ESP]
native_004209a9:
    JBE native_004209c1
native_004209ab:
    FSTP ST(0)
native_004209ad:
    FSTP ST(0)
native_004209af:
    FSTP ST(3)
native_004209b1:
    FSTP ST(1)
native_004209b3:
    FSTP ST(1)
native_004209b5:
    FSTP ST(0)
native_004209b7:
    MOV EAX,0x2fff
native_004209bc:
    JMP native_00420aa3
native_004209c1:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FMUL dword ptr [ECX+0x4]
    POP ECX
native_004209c7:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FADD dword ptr [ECX+0x34]
    POP ECX
native_004209cd:
    FXCH ST(3)
native_004209cf:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FMUL dword ptr [ECX+0x14]
    POP ECX
native_004209d5:
    FADDP ST(3), ST(0)
native_004209d7:
    FXCH ST(1)
native_004209d9:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FMUL dword ptr [ECX+0x24]
    POP ECX
native_004209df:
    FADDP ST(2), ST(0)
native_004209e1:
    PUSH ECX
    MOV ECX,lrcFactoryVisualProjector
    FLD dword ptr [ECX+0x58]
    POP ECX
native_004209e7:
    FMULP ST(3), ST(0)
native_004209e9:
    FLD ST(1)
native_004209eb:
    FADD st(0), ST(3)
native_004209ed:
    FCOM dword ptr [ESP + 0x8]
native_004209f1:
    FNSTSW AX
native_004209f3:
    SAHF
native_004209f4:
    JBE native_00420a81
native_004209fa:
    FXCH ST(3)
native_004209fc:
    FSUBP ST(2), ST(0)
native_004209fe:
    FXCH ST(1)
native_00420a00:
    FCOM dword ptr [ESP]
native_00420a03:
    FNSTSW AX
native_00420a05:
    SAHF
native_00420a06:
    JA native_00420a72
native_00420a08:
    FXCH ST(1)
native_00420a0a:
    FCOMP dword ptr [preparationConstant008f97e8]
native_00420a10:
    FNSTSW AX
native_00420a12:
    SAHF
native_00420a13:
    JBE native_00420a65
native_00420a15:
    FXCH ST(2)
native_00420a17:
    FCOMP dword ptr [ESP]
native_00420a1a:
    FNSTSW AX
native_00420a1c:
    SAHF
native_00420a1d:
    JA native_00420abd
native_00420a23:
    FLD dword ptr [ESP + 0x18]
native_00420a27:
    FSUB dword ptr [ESP + 0x14]
native_00420a2b:
    FST dword ptr [ESP + 0x18]
native_00420a2f:
    FLD dword ptr [ESP + 0xc]
native_00420a33:
    FCOMPP
native_00420a35:
    FNSTSW AX
native_00420a37:
    SAHF
native_00420a38:
    JBE native_00420ac1
native_00420a3e:
    FLD dword ptr [ESP + 0x4]
native_00420a42:
    FCOMP dword ptr [ESP + 0x10]
native_00420a46:
    FNSTSW AX
native_00420a48:
    SAHF
native_00420a49:
    JA native_00420ac5
native_00420a4b:
    FXCH ST(1)
native_00420a4d:
    FCOMP dword ptr [ESP + 0x18]
native_00420a51:
    FNSTSW AX
native_00420a53:
    SAHF
native_00420a54:
    JBE native_00420a69
native_00420a56:
    FCOM dword ptr [ESP + 0x10]
native_00420a5a:
    FNSTSW AX
native_00420a5c:
    SAHF
native_00420a5d:
    JA native_00420a69
native_00420a5f:
    FSTP ST(0)
native_00420a61:
    XOR EAX,EAX
native_00420a63:
    JMP native_00420aa3
native_00420a65:
    FSTP ST(0)
native_00420a67:
    FSTP ST(1)
native_00420a69:
    FSTP ST(0)
native_00420a6b:
    MOV EAX,0xfff
native_00420a70:
    JMP native_00420aa3
native_00420a72:
    FSTP ST(0)
native_00420a74:
    FSTP ST(0)
native_00420a76:
    FSTP ST(1)
native_00420a78:
    FSTP ST(0)
native_00420a7a:
    MOV EAX,0x4fff
native_00420a7f:
    JMP native_00420aa3
native_00420a81:
    FSTP ST(2)
native_00420a83:
    FSTP ST(0)
native_00420a85:
    FSTP ST(2)
native_00420a87:
    FSTP ST(1)
native_00420a89:
    FSTP ST(0)
native_00420a8b:
    MOV EAX,0x8fff
native_00420a90:
    JMP native_00420aa3
native_00420a92:
    FSTP ST(0)
native_00420a94:
    FSTP ST(0)
native_00420a96:
    FSTP ST(3)
native_00420a98:
    FSTP ST(1)
native_00420a9a:
    FSTP ST(1)
native_00420a9c:
    FSTP ST(0)
native_00420a9e:
    MOV EAX,0x1fff
native_00420aa3:
    TEST EAX,0x1fff000
native_00420aa8:
    JZ native_00420ab2
native_00420aaa:
    XOR EAX,EAX
native_00420aac:
    ADD ESP,0x20
native_00420aaf:
    RET 0x8
native_00420ab2:
    MOV EAX,0x1
native_00420ab7:
    ADD ESP,0x20
native_00420aba:
    RET 0x8
native_00420abd:
    FSTP ST(1)
native_00420abf:
    JMP native_00420a69
native_00420ac1:
    FSTP ST(1)
native_00420ac3:
    JMP native_00420a69
native_00420ac5:
    FSTP ST(1)
native_00420ac7:
    JMP native_00420a69
