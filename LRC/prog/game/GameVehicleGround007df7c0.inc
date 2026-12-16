// Complete native007df7c0 from output/garage_ground_collision_dependencies.
// Local compiled source; no original executable addresses or callbacks.
    native_007df7c0:
        PUSH EDI
    native_007df7c1:
        PUSH ESI
    native_007df7c2:
        PUSH EBP
    native_007df7c3:
        PUSH EBX
    native_007df7c4:
        SUB ESP,0xb4
    native_007df7ca:
        MOV EBX,ECX
    native_007df7cc:
        MOVZX EBP,byte ptr [ESP + 0xcb]
    native_007df7d4:
        MOV ESI,dword ptr [ESP + 0xc8]
    native_007df7db:
        AND ESI,0xffffff
    native_007df7e1:
        TEST dword ptr [EBX + 0x10],EBP
    native_007df7e4:
        JNZ native_007df7eb
    native_007df7e6:
        TEST dword ptr [EBX + 0xc],EBP
    native_007df7e9:
        JNZ native_007df7fa
    native_007df7eb:
        XOR EAX,EAX
    native_007df7ed:
        ADD ESP,0xb4
    native_007df7f3:
        POP EBX
    native_007df7f4:
        POP EBP
    native_007df7f5:
        POP ESI
    native_007df7f6:
        POP EDI
    native_007df7f7:
        RET 0x18
    native_007df7fa:
        LEA EAX,[ESI + ESI*0x1]
    native_007df7fd:
        ADD EAX,EAX
    native_007df7ff:
        LEA ECX,[EAX + EAX*0x1]
    native_007df802:
        ADD ECX,ECX
    native_007df804:
        ADD ECX,ECX
    native_007df806:
        SUB ECX,EAX
    native_007df808:
        MOV EDX,dword ptr [EBX + 0x8c]
    native_007df80e:
        TEST EBP,0x2
    native_007df814:
        JZ native_007df81b
    native_007df816:
        FLD dword ptr [EDX + ECX*0x1]
    native_007df819:
        JMP native_007df854
    native_007df81b:
        FLD dword ptr [EDX + ECX*0x1]
    native_007df81e:
        MOV EDI,dword ptr [ESP + 0xdc]
    native_007df825:
        MOV EAX,dword ptr [ESP + 0xdc]
    native_007df82c:
        FLD dword ptr [EDI]
    native_007df82e:
        FMUL st(0), ST(1)
    native_007df830:
        FLD dword ptr [EDX + ECX*0x1 + 0x4]
    native_007df834:
        FMUL dword ptr [EAX + 0x4]
    native_007df837:
        FADDP ST(1), ST(0)
    native_007df839:
        MOV EAX,dword ptr [ESP + 0xdc]
    native_007df840:
        FLD dword ptr [EDX + ECX*0x1 + 0x8]
    native_007df844:
        FMUL dword ptr [EAX + 0x8]
    native_007df847:
        FADDP ST(1), ST(0)
    native_007df849:
        FCOMP dword ptr [groundFloat00925df0]
    native_007df84f:
        FNSTSW AX
    native_007df851:
        SAHF
    native_007df852:
        JA native_007df893
    native_007df854:
        TEST EBP,0x1
    native_007df85a:
        JNZ native_007df8a4
    native_007df85c:
        FLD ST(0)
    native_007df85e:
        MOV EBP,dword ptr [ESP + 0xdc]
    native_007df865:
        MOV EDI,dword ptr [ESP + 0xdc]
    native_007df86c:
        FMUL dword ptr [EBP]
    native_007df86f:
        MOV EAX,dword ptr [ESP + 0xdc]
    native_007df876:
        FLD dword ptr [EDX + ECX*0x1 + 0x4]
    native_007df87a:
        FMUL dword ptr [EDI + 0x4]
    native_007df87d:
        FADDP ST(1), ST(0)
    native_007df87f:
        FLD dword ptr [EDX + ECX*0x1 + 0x8]
    native_007df883:
        FMUL dword ptr [EAX + 0x8]
    native_007df886:
        FADDP ST(1), ST(0)
    native_007df888:
        FCOMP dword ptr [groundFloat00925df4]
    native_007df88e:
        FNSTSW AX
    native_007df890:
        SAHF
    native_007df891:
        JNC native_007df8a4
    native_007df893:
        FSTP ST(0)
    native_007df895:
        XOR EAX,EAX
    native_007df897:
        ADD ESP,0xb4
    native_007df89d:
        POP EBX
    native_007df89e:
        POP EBP
    native_007df89f:
        POP ESI
    native_007df8a0:
        POP EDI
    native_007df8a1:
        RET 0x18
    native_007df8a4:
        FLD dword ptr [groundFloat00925df8]
    native_007df8aa:
        ADD ESI,ESI
    native_007df8ac:
        ADD ESI,ESI
    native_007df8ae:
        FLD dword ptr [groundFloat00925df8]
    native_007df8b4:
        LEA EBP,[ESI + ESI*0x1]
    native_007df8b7:
        ADD EBP,ESI
    native_007df8b9:
        FSTP dword ptr [ESP]
    native_007df8bc:
        MOV ESI,dword ptr [EBX + 0x84]
    native_007df8c2:
        MOV EAX,dword ptr [ESI + EBP*0x1]
    native_007df8c5:
        MOV EDI,dword ptr [EBX + 0x7c]
    native_007df8c8:
        ADD EAX,EAX
    native_007df8ca:
        ADD EAX,EAX
    native_007df8cc:
        LEA EBX,[EAX + EAX*0x1]
    native_007df8cf:
        ADD EBX,EAX
    native_007df8d1:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x4]
    native_007df8d5:
        MOV dword ptr [ESP + 0x48],EBX
    native_007df8d9:
        ADD EAX,EAX
    native_007df8db:
        ADD EAX,EAX
    native_007df8dd:
        LEA EBX,[EAX + EAX*0x1]
    native_007df8e0:
        ADD EBX,EAX
    native_007df8e2:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x8]
    native_007df8e6:
        ADD EAX,EAX
    native_007df8e8:
        ADD EAX,EAX
    native_007df8ea:
        LEA EBP,[EAX + EAX*0x1]
    native_007df8ed:
        ADD EBP,EAX
    native_007df8ef:
        MOV EAX,dword ptr [EDX + ECX*0x1 + 0x18]
    native_007df8f3:
        FXCH ST(1)
    native_007df8f5:
        FSTP dword ptr [ESP + 0x68]
    native_007df8f9:
        MOV ESI,dword ptr [EDX + ECX*0x1 + 0x4]
    native_007df8fd:
        MOV dword ptr [ESP + 0x6c],ESI
    native_007df901:
        MOV ESI,dword ptr [EDX + ECX*0x1 + 0x8]
    native_007df905:
        MOV dword ptr [ESP + 0x70],ESI
    native_007df909:
        MOV ESI,dword ptr [EDX + ECX*0x1 + 0xc]
    native_007df90d:
        MOV dword ptr [ESP + 0x74],ESI
    native_007df911:
        MOV ESI,dword ptr [EDX + ECX*0x1 + 0x10]
    native_007df915:
        MOV dword ptr [ESP + 0x78],ESI
    native_007df919:
        MOV EDX,dword ptr [EDX + ECX*0x1 + 0x14]
    native_007df91d:
        MOV dword ptr [ESP + 0x7c],EDX
    native_007df921:
        MOV EDX,dword ptr [ESP + 0x48]
    native_007df925:
        MOV dword ptr [ESP + 0x80],EAX
    native_007df92c:
        MOV ECX,dword ptr [EDX + EDI*0x1]
    native_007df92f:
        MOV dword ptr [ESP + 0x84],ECX
    native_007df936:
        MOV EAX,dword ptr [EDX + EDI*0x1 + 0x4]
    native_007df93a:
        MOV dword ptr [ESP + 0x88],EAX
    native_007df941:
        MOV EAX,dword ptr [EDX + EDI*0x1 + 0x8]
    native_007df945:
        MOV EDX,dword ptr [ESP + 0xcc]
    native_007df94c:
        MOV dword ptr [ESP + 0x8c],EAX
    native_007df953:
        MOV EAX,dword ptr [EBX + EDI*0x1]
    native_007df956:
        MOV dword ptr [ESP + 0x90],EAX
    native_007df95d:
        MOV EAX,dword ptr [EBX + EDI*0x1 + 0x4]
    native_007df961:
        MOV dword ptr [ESP + 0x94],EAX
    native_007df968:
        MOV EAX,dword ptr [EBX + EDI*0x1 + 0x8]
    native_007df96c:
        MOV dword ptr [ESP + 0x98],EAX
    native_007df973:
        MOV EAX,dword ptr [EBP + EDI*0x1]
    native_007df977:
        MOV dword ptr [ESP + 0x9c],EAX
    native_007df97e:
        MOV EAX,dword ptr [EBP + EDI*0x1 + 0x4]
    native_007df982:
        MOV dword ptr [ESP + 0xa0],EAX
    native_007df989:
        MOV EAX,dword ptr [EBP + EDI*0x1 + 0x8]
    native_007df98d:
        MOV dword ptr [ESP + 0xa4],EAX
    native_007df994:
        FCOMP dword ptr [EDX + 0x48]
    native_007df997:
        FNSTSW AX
    native_007df999:
        SAHF
    native_007df99a:
        JZ native_007e0557
    native_007df9a0:
        FLD dword ptr [ESP + 0x68]
    native_007df9a4:
        MOV EDX,dword ptr [ESP + 0xcc]
    native_007df9ab:
        MOV ECX,dword ptr [ESP + 0xcc]
    native_007df9b2:
        FLD dword ptr [ESP + 0x6c]
    native_007df9b6:
        MOV EBX,dword ptr [ESP + 0xcc]
    native_007df9bd:
        MOV EBP,dword ptr [ESP + 0xcc]
    native_007df9c4:
        FLD dword ptr [ESP + 0x70]
    native_007df9c8:
        MOV ESI,dword ptr [ESP + 0xcc]
    native_007df9cf:
        MOV EDI,dword ptr [ESP + 0xcc]
    native_007df9d6:
        FLD dword ptr [ESP + 0x84]
    native_007df9dd:
        FMUL st(0), ST(3)
    native_007df9df:
        FLD dword ptr [ESP + 0x88]
    native_007df9e6:
        FMUL st(0), ST(3)
    native_007df9e8:
        FADDP ST(1), ST(0)
    native_007df9ea:
        FLD dword ptr [ESP + 0x8c]
    native_007df9f1:
        FMUL st(0), ST(2)
    native_007df9f3:
        FADDP ST(1), ST(0)
    native_007df9f5:
        FCHS
    native_007df9f7:
        FLD dword ptr [EDX + 0x24]
    native_007df9fa:
        FST dword ptr [ESP + 0x38]
    native_007df9fe:
        FMUL st(0), ST(4)
    native_007dfa00:
        FLD dword ptr [ECX + 0x28]
    native_007dfa03:
        FST dword ptr [ESP + 0x34]
    native_007dfa07:
        FLD dword ptr [EBX + 0x2c]
    native_007dfa0a:
        FXCH ST(1)
    native_007dfa0c:
        FMUL st(0), ST(5)
    native_007dfa0e:
        FXCH ST(1)
    native_007dfa10:
        FST dword ptr [ESP + 0x3c]
    native_007dfa14:
        FXCH ST(1)
    native_007dfa16:
        FADDP ST(2), ST(0)
    native_007dfa18:
        FMUL st(0), ST(3)
    native_007dfa1a:
        FADDP ST(1), ST(0)
    native_007dfa1c:
        FADD st(0), ST(1)
    native_007dfa1e:
        FLD dword ptr [EBP + 0x30]
    native_007dfa21:
        FST dword ptr [ESP + 0x44]
    native_007dfa25:
        FLD dword ptr [ESI + 0x34]
    native_007dfa28:
        FXCH ST(1)
    native_007dfa2a:
        FMUL st(0), ST(6)
    native_007dfa2c:
        FXCH ST(1)
    native_007dfa2e:
        FST dword ptr [ESP + 0x40]
    native_007dfa32:
        FMUL st(0), ST(5)
    native_007dfa34:
        FLD dword ptr [EDI + 0x38]
    native_007dfa37:
        FXCH ST(1)
    native_007dfa39:
        FADDP ST(2), ST(0)
    native_007dfa3b:
        FLD ST(0)
    native_007dfa3d:
        FMUL st(0), ST(5)
    native_007dfa3f:
        FADDP ST(2), ST(0)
    native_007dfa41:
        FXCH ST(3)
    native_007dfa43:
        FADDP ST(1), ST(0)
    native_007dfa45:
        FST dword ptr [ESP + 0x2c]
    native_007dfa49:
        FLD ST(1)
    native_007dfa4b:
        FABS
    native_007dfa4d:
        FXCH ST(1)
    native_007dfa4f:
        FABS
    native_007dfa51:
        FCOMPP
    native_007dfa53:
        FNSTSW AX
    native_007dfa55:
        SAHF
    native_007dfa56:
        JC native_007dfa60
    native_007dfa58:
        FLD ST(0)
    native_007dfa5a:
        FLD dword ptr [ESP + 0x2c]
    native_007dfa5e:
        JMP native_007dfa66
    native_007dfa60:
        FLD dword ptr [ESP + 0x2c]
    native_007dfa64:
        FLD ST(1)
    native_007dfa66:
        FCOMP dword ptr [groundFloat00925df8]
    native_007dfa6c:
        FNSTSW AX
    native_007dfa6e:
        SAHF
    native_007dfa6f:
        JC native_007dfa90
    native_007dfa71:
        MOV EDX,dword ptr [ESP + 0xcc]
    native_007dfa78:
        FLD dword ptr [EDX + 0x60]
    native_007dfa7b:
        FST dword ptr [ESP + 0x30]
    native_007dfa7f:
        FCOMPP
    native_007dfa81:
        FNSTSW AX
    native_007dfa83:
        SAHF
    native_007dfa84:
        FXCH ST(1)
    native_007dfa86:
        FXCH ST(3)
    native_007dfa88:
        FXCH ST(2)
    native_007dfa8a:
        FXCH ST(3)
    native_007dfa8c:
        JNC native_007dfacc
    native_007dfa8e:
        JMP native_007dfaaf
    native_007dfa90:
        MOV EDX,dword ptr [ESP + 0xcc]
    native_007dfa97:
        FLD dword ptr [EDX + 0x60]
    native_007dfa9a:
        FST dword ptr [ESP + 0x30]
    native_007dfa9e:
        FCHS
    native_007dfaa0:
        FCOMPP
    native_007dfaa2:
        FNSTSW AX
    native_007dfaa4:
        SAHF
    native_007dfaa5:
        FXCH ST(1)
    native_007dfaa7:
        FXCH ST(3)
    native_007dfaa9:
        FXCH ST(2)
    native_007dfaab:
        FXCH ST(3)
    native_007dfaad:
        JBE native_007dfacc
    native_007dfaaf:
        FSTP ST(3)
    native_007dfab1:
        FSTP ST(1)
    native_007dfab3:
        FSTP ST(2)
    native_007dfab5:
        FSTP ST(1)
    native_007dfab7:
        FSTP ST(0)
    native_007dfab9:
        XOR EDX,EDX
    native_007dfabb:
        FLDZ
    native_007dfabd:
        FLDZ
    native_007dfabf:
        FLDZ
    native_007dfac1:
        FLDZ
    native_007dfac3:
        FLDZ
    native_007dfac5:
        FLDZ
    native_007dfac7:
        JMP native_007e0374
    native_007dfacc:
        FLD dword ptr [groundFloat00925df8]
    native_007dfad2:
        XOR EDX,EDX
    native_007dfad4:
        FLD ST(3)
    native_007dfad6:
        FXCH ST(1)
    native_007dfad8:
        FSTP dword ptr [ESP + 0x20]
    native_007dfadc:
        FLD ST(5)
    native_007dfade:
        FCHS
    native_007dfae0:
        FLD dword ptr [groundFloat00925dfc]
    native_007dfae6:
        FXCH ST(2)
    native_007dfae8:
        FCHS
    native_007dfaea:
        FXCH ST(2)
    native_007dfaec:
        FSTP dword ptr [ESP + 0x24]
    native_007dfaf0:
        FLD ST(5)
    native_007dfaf2:
        FCHS
    native_007dfaf4:
        FXCH ST(2)
    native_007dfaf6:
        FSTP dword ptr [ESP + 0x10]
    native_007dfafa:
        FXCH ST(6)
    native_007dfafc:
        FSTP dword ptr [ESP + 0x4]
    native_007dfb00:
        FXCH ST(3)
    native_007dfb02:
        FSTP dword ptr [ESP + 0x8]
    native_007dfb06:
        FXCH ST(3)
    native_007dfb08:
        FSTP dword ptr [ESP + 0xc]
    native_007dfb0c:
        FSTP dword ptr [ESP + 0x28]
    native_007dfb10:
        FXCH ST(1)
    native_007dfb12:
        FSTP dword ptr [ESP + 0x1c]
    native_007dfb16:
        FSTP dword ptr [ESP + 0x18]
    native_007dfb1a:
        FSTP dword ptr [ESP + 0x14]
    native_007dfb1e:
        LEA EAX,[EDX + 0x1]
    native_007dfb21:
        JMP native_007dfb25
    native_007dfb23:
        XOR EAX,EAX
    native_007dfb25:
        ADD EAX,EAX
    native_007dfb27:
        ADD EAX,EAX
    native_007dfb29:
        LEA EBP,[EAX + EAX*0x1]
    native_007dfb2c:
        ADD EBP,EAX
    native_007dfb2e:
        LEA ECX,[EDX + EDX*0x1]
    native_007dfb31:
        ADD ECX,ECX
    native_007dfb33:
        LEA EBX,[ECX + ECX*0x1]
    native_007dfb36:
        ADD EBX,ECX
    native_007dfb38:
        FLD dword ptr [ESP + EBX*0x1 + 0x84]
    native_007dfb3f:
        FLD dword ptr [ESP + EBP*0x1 + 0x84]
    native_007dfb46:
        FSUB st(0), ST(1)
    native_007dfb48:
        FLD dword ptr [ESP + EBX*0x1 + 0x88]
    native_007dfb4f:
        FLD dword ptr [ESP + EBP*0x1 + 0x88]
    native_007dfb56:
        FSUB st(0), ST(1)
    native_007dfb58:
        FLD dword ptr [ESP + EBX*0x1 + 0x8c]
    native_007dfb5f:
        FLD dword ptr [ESP + EBP*0x1 + 0x8c]
    native_007dfb66:
        FSUB st(0), ST(1)
    native_007dfb68:
        FLD dword ptr [ESP + 0x18]
    native_007dfb6c:
        FMUL st(0), ST(3)
    native_007dfb6e:
        FLD dword ptr [ESP + 0x8]
    native_007dfb72:
        FMUL st(0), ST(2)
    native_007dfb74:
        FADDP ST(1), ST(0)
    native_007dfb76:
        FLD dword ptr [ESP + 0xc]
    native_007dfb7a:
        FMUL st(0), ST(6)
    native_007dfb7c:
        FXCH ST(2)
    native_007dfb7e:
        FMUL dword ptr [ESP + 0x14]
    native_007dfb82:
        FADDP ST(2), ST(0)
    native_007dfb84:
        FLD ST(1)
    native_007dfb86:
        FXCH ST(6)
    native_007dfb88:
        FMUL dword ptr [ESP + 0x10]
    native_007dfb8c:
        FXCH ST(6)
    native_007dfb8e:
        FMUL st(0), ST(0)
    native_007dfb90:
        FXCH ST(4)
    native_007dfb92:
        FMUL dword ptr [ESP + 0x4]
    native_007dfb96:
        FADDP ST(6), ST(0)
    native_007dfb98:
        FLD ST(0)
    native_007dfb9a:
        FMUL st(0), ST(0)
    native_007dfb9c:
        FADDP ST(4), ST(0)
    native_007dfb9e:
        FLD ST(5)
    native_007dfba0:
        FMUL st(0), ST(0)
    native_007dfba2:
        FADDP ST(4), ST(0)
    native_007dfba4:
        FXCH ST(3)
    native_007dfba6:
        FSQRT
    native_007dfba8:
        FCOM dword ptr [groundFloat00925df8]
    native_007dfbae:
        FNSTSW AX
    native_007dfbb0:
        SAHF
    native_007dfbb1:
        JZ native_007e0534
    native_007dfbb7:
        FDIV ST(3), ST(0)
    native_007dfbb9:
        FDIV ST(1), ST(0)
    native_007dfbbb:
        FDIVP ST(5), ST(0)
    native_007dfbbd:
        FXCH ST(2)
    native_007dfbbf:
        FMUL ST(5), ST(0)
    native_007dfbc1:
        FXCH ST(2)
    native_007dfbc3:
        FMUL ST(3), ST(0)
    native_007dfbc5:
        FXCH ST(3)
    native_007dfbc7:
        FADDP ST(5), ST(0)
    native_007dfbc9:
        FMUL st(0), ST(3)
    native_007dfbcb:
        FADDP ST(4), ST(0)
    native_007dfbcd:
        FXCH ST(3)
    native_007dfbcf:
        FCHS
    native_007dfbd1:
        FLD ST(3)
    native_007dfbd3:
        FLD ST(2)
    native_007dfbd5:
        FLD ST(4)
    native_007dfbd7:
        FXCH ST(2)
    native_007dfbd9:
        FMUL dword ptr [ESP + 0x38]
    native_007dfbdd:
        FXCH ST(1)
    native_007dfbdf:
        FMUL dword ptr [ESP + 0x34]
    native_007dfbe3:
        FADDP ST(1), ST(0)
    native_007dfbe5:
        FXCH ST(1)
    native_007dfbe7:
        FMUL dword ptr [ESP + 0x3c]
    native_007dfbeb:
        FADDP ST(1), ST(0)
    native_007dfbed:
        FADD st(0), ST(1)
    native_007dfbef:
        FXCH ST(4)
    native_007dfbf1:
        FMUL dword ptr [ESP + 0x44]
    native_007dfbf5:
        FXCH ST(2)
    native_007dfbf7:
        FMUL dword ptr [ESP + 0x40]
    native_007dfbfb:
        FADDP ST(2), ST(0)
    native_007dfbfd:
        FXCH ST(2)
    native_007dfbff:
        FMUL dword ptr [ESP + 0x1c]
    native_007dfc03:
        FADDP ST(1), ST(0)
    native_007dfc05:
        FADDP ST(1), ST(0)
    native_007dfc07:
        FXCH ST(1)
    native_007dfc09:
        FCOM dword ptr [groundFloat00925df8]
    native_007dfc0f:
        FNSTSW AX
    native_007dfc11:
        SAHF
    native_007dfc12:
        JNC native_007dfc40
    native_007dfc14:
        FXCH ST(1)
    native_007dfc16:
        FCOM dword ptr [groundFloat00925df8]
    native_007dfc1c:
        FNSTSW AX
    native_007dfc1e:
        SAHF
    native_007dfc1f:
        JC native_007e03ea
    native_007dfc25:
        FSUBR st(0), ST(1)
    native_007dfc27:
        FDIV ST(1), ST(0)
    native_007dfc29:
        FLD dword ptr [ESP + 0x20]
    native_007dfc2d:
        FCOM ST(2)
    native_007dfc2f:
        FNSTSW AX
    native_007dfc31:
        SAHF
    native_007dfc32:
        FXCH ST(2)
    native_007dfc34:
        JNC native_007dfc38
    native_007dfc36:
        FST ST(2)
    native_007dfc38:
        FXCH ST(2)
    native_007dfc3a:
        FSTP dword ptr [ESP + 0x20]
    native_007dfc3e:
        JMP native_007dfc66
    native_007dfc40:
        FXCH ST(1)
    native_007dfc42:
        FCOM dword ptr [groundFloat00925df8]
    native_007dfc48:
        FNSTSW AX
    native_007dfc4a:
        SAHF
    native_007dfc4b:
        JNC native_007dfc66
    native_007dfc4d:
        FSUBR st(0), ST(1)
    native_007dfc4f:
        FDIV ST(1), ST(0)
    native_007dfc51:
        FLD dword ptr [ESP + 0x24]
    native_007dfc55:
        FCOM ST(2)
    native_007dfc57:
        FNSTSW AX
    native_007dfc59:
        SAHF
    native_007dfc5a:
        FXCH ST(2)
    native_007dfc5c:
        JBE native_007dfc60
    native_007dfc5e:
        FST ST(2)
    native_007dfc60:
        FXCH ST(2)
    native_007dfc62:
        FSTP dword ptr [ESP + 0x24]
    native_007dfc66:
        FSTP ST(0)
    native_007dfc68:
        FSTP ST(0)
    native_007dfc6a:
        INC EDX
    native_007dfc6b:
        CMP EDX,0x3
    native_007dfc6e:
        JGE native_007dfc7e
    native_007dfc70:
        CMP EDX,0x2
    native_007dfc73:
        JZ native_007dfb23
    native_007dfc79:
        JMP native_007dfb1e
    native_007dfc7e:
        FLD dword ptr [ESP + 0x4]
    native_007dfc82:
        FLD dword ptr [ESP + 0x8]
    native_007dfc86:
        FLD dword ptr [ESP + 0xc]
    native_007dfc8a:
        FLD dword ptr [ESP + 0x28]
    native_007dfc8e:
        FLD dword ptr [ESP + 0x20]
    native_007dfc92:
        FCOMP dword ptr [ESP + 0x24]
    native_007dfc96:
        FNSTSW AX
    native_007dfc98:
        SAHF
    native_007dfc99:
        JBE native_007dfca8
    native_007dfc9b:
        FSTP ST(0)
    native_007dfc9d:
        FSTP ST(2)
    native_007dfc9f:
        FSTP ST(0)
    native_007dfca1:
        FSTP ST(0)
    native_007dfca3:
        JMP native_007dff26
    native_007dfca8:
        XOR EDX,EDX
    native_007dfcaa:
        FLD dword ptr [ESP + 0x2c]
    native_007dfcae:
        FSUB st(0), ST(1)
    native_007dfcb0:
        FLD dword ptr [ESP + 0x20]
    native_007dfcb4:
        FMUL st(0), ST(1)
    native_007dfcb6:
        FADD st(0), ST(2)
    native_007dfcb8:
        FST dword ptr [ESP + 0x40]
    native_007dfcbc:
        FXCH ST(1)
    native_007dfcbe:
        FMUL dword ptr [ESP + 0x24]
    native_007dfcc2:
        FADDP ST(2), ST(0)
    native_007dfcc4:
        FLD dword ptr [ESP + 0x30]
    native_007dfcc8:
        FCHS
    native_007dfcca:
        FXCH ST(1)
    native_007dfccc:
        FCOMP ST(1)
    native_007dfcce:
        FNSTSW AX
    native_007dfcd0:
        SAHF
    native_007dfcd1:
        FSTP dword ptr [ESP + 0x2c]
    native_007dfcd5:
        JA native_007dfd0f
    native_007dfcd7:
        FLDZ
    native_007dfcd9:
        FLDZ
    native_007dfcdb:
        FLDZ
    native_007dfcdd:
        FXCH ST(3)
    native_007dfcdf:
        FCOM dword ptr [ESP + 0x2c]
    native_007dfce3:
        FNSTSW AX
    native_007dfce5:
        SAHF
    native_007dfce6:
        FXCH ST(3)
    native_007dfce8:
        JA native_007dfdc4
    native_007dfcee:
        FSTP ST(1)
    native_007dfcf0:
        FSTP ST(1)
    native_007dfcf2:
        FSTP ST(1)
    native_007dfcf4:
        FSTP ST(3)
    native_007dfcf6:
        FSTP ST(1)
    native_007dfcf8:
        FSTP ST(0)
    native_007dfcfa:
        FSTP ST(0)
    native_007dfcfc:
        XOR EDX,EDX
    native_007dfcfe:
        FLDZ
    native_007dfd00:
        FLDZ
    native_007dfd02:
        FLDZ
    native_007dfd04:
        FLDZ
    native_007dfd06:
        FLDZ
    native_007dfd08:
        FLDZ
    native_007dfd0a:
        JMP native_007e0374
    native_007dfd0f:
        FLDZ
    native_007dfd11:
        FLDZ
    native_007dfd13:
        FLDZ
    native_007dfd15:
        FLD dword ptr [ESP + 0x40]
    native_007dfd19:
        FCOMP dword ptr [ESP + 0x30]
    native_007dfd1d:
        FNSTSW AX
    native_007dfd1f:
        SAHF
    native_007dfd20:
        JC native_007dfdc4
    native_007dfd26:
        FSTP ST(1)
    native_007dfd28:
        FSTP ST(1)
    native_007dfd2a:
        FSTP ST(0)
    native_007dfd2c:
        FCOM dword ptr [ESP + 0x30]
    native_007dfd30:
        FNSTSW AX
    native_007dfd32:
        SAHF
    native_007dfd33:
        JNC native_007dfda9
    native_007dfd35:
        FLD ST(0)
    native_007dfd37:
        FSUB dword ptr [ESP + 0x30]
    native_007dfd3b:
        FCOM dword ptr [groundFloat00925df8]
    native_007dfd41:
        FNSTSW AX
    native_007dfd43:
        SAHF
    native_007dfd44:
        JNC native_007dfd8c
    native_007dfd46:
        FSTP dword ptr [ESP]
    native_007dfd49:
        MOV EAX,dword ptr [ESP + 0xcc]
    native_007dfd50:
        MOV EDX,dword ptr [ESP + 0xcc]
    native_007dfd57:
        FLD dword ptr [EAX + 0x3c]
    native_007dfd5a:
        MOV ECX,dword ptr [ESP + 0xcc]
    native_007dfd61:
        FLD dword ptr [ESP + 0x24]
    native_007dfd65:
        FMUL ST(1), ST(0)
    native_007dfd67:
        FLD dword ptr [EDX + 0x40]
    native_007dfd6a:
        FMUL st(0), ST(1)
    native_007dfd6c:
        MOV EDX,0x1
    native_007dfd71:
        FLD dword ptr [ECX + 0x44]
    native_007dfd74:
        FMULP ST(2), ST(0)
    native_007dfd76:
        FXCH ST(2)
    native_007dfd78:
        FADD dword ptr [ESP + 0x38]
    native_007dfd7c:
        FXCH ST(2)
    native_007dfd7e:
        FADD dword ptr [ESP + 0x34]
    native_007dfd82:
        FXCH ST(1)
    native_007dfd84:
        FADD dword ptr [ESP + 0x3c]
    native_007dfd88:
        FXCH ST(2)
    native_007dfd8a:
        JMP native_007dfdc4
    native_007dfd8c:
        FSTP ST(0)
    native_007dfd8e:
        FSTP ST(0)
    native_007dfd90:
        FSTP ST(2)
    native_007dfd92:
        FSTP ST(0)
    native_007dfd94:
        FSTP ST(0)
    native_007dfd96:
        XOR EDX,EDX
    native_007dfd98:
        FLDZ
    native_007dfd9a:
        FLDZ
    native_007dfd9c:
        FLDZ
    native_007dfd9e:
        FLDZ
    native_007dfda0:
        FLDZ
    native_007dfda2:
        FLDZ
    native_007dfda4:
        JMP native_007e0374
    native_007dfda9:
        FSTP ST(0)
    native_007dfdab:
        FSTP ST(2)
    native_007dfdad:
        FSTP ST(0)
    native_007dfdaf:
        FSTP ST(0)
    native_007dfdb1:
        XOR EDX,EDX
    native_007dfdb3:
        FLDZ
    native_007dfdb5:
        FLDZ
    native_007dfdb7:
        FLDZ
    native_007dfdb9:
        FLDZ
    native_007dfdbb:
        FLDZ
    native_007dfdbd:
        FLDZ
    native_007dfdbf:
        JMP native_007e0374
    native_007dfdc4:
        FLD dword ptr [ESP + 0x40]
    native_007dfdc8:
        FCOMP ST(4)
    native_007dfdca:
        FNSTSW AX
    native_007dfdcc:
        SAHF
    native_007dfdcd:
        JNC native_007dfe5b
    native_007dfdd3:
        FSTP ST(3)
    native_007dfdd5:
        FLD dword ptr [ESP + 0x40]
    native_007dfdd9:
        FSUB dword ptr [ESP + 0x30]
    native_007dfddd:
        FST dword ptr [ESP + 0x40]
    native_007dfde1:
        FCOMP dword ptr [ESP]
    native_007dfde4:
        FNSTSW AX
    native_007dfde6:
        SAHF
    native_007dfde7:
        JC native_007dfe10
    native_007dfde9:
        TEST EDX,EDX
    native_007dfdeb:
        JNZ native_007dfed3
    native_007dfdf1:
        FSTP ST(5)
    native_007dfdf3:
        FSTP ST(3)
    native_007dfdf5:
        FSTP ST(1)
    native_007dfdf7:
        XOR EDX,EDX
    native_007dfdf9:
        FLDZ
    native_007dfdfb:
        FLDZ
    native_007dfdfd:
        FLDZ
    native_007dfdff:
        FXCH ST(3)
    native_007dfe01:
        FXCH ST(5)
    native_007dfe03:
        FXCH ST(1)
    native_007dfe05:
        FXCH ST(4)
    native_007dfe07:
        FXCH ST(2)
    native_007dfe09:
        FXCH ST(5)
    native_007dfe0b:
        JMP native_007e0374
    native_007dfe10:
        FSTP ST(0)
    native_007dfe12:
        FSTP ST(0)
    native_007dfe14:
        FSTP ST(0)
    native_007dfe16:
        FLD dword ptr [ESP + 0x40]
    native_007dfe1a:
        MOV EAX,dword ptr [ESP + 0xcc]
    native_007dfe21:
        MOV EDX,dword ptr [ESP + 0xcc]
    native_007dfe28:
        FSTP dword ptr [ESP]
    native_007dfe2b:
        MOV ECX,dword ptr [ESP + 0xcc]
    native_007dfe32:
        FLD dword ptr [EAX + 0x3c]
    native_007dfe35:
        FLD dword ptr [ESP + 0x20]
    native_007dfe39:
        FMUL ST(1), ST(0)
    native_007dfe3b:
        FLD dword ptr [EDX + 0x40]
    native_007dfe3e:
        FMUL st(0), ST(1)
    native_007dfe40:
        FLD dword ptr [ECX + 0x44]
    native_007dfe43:
        FMULP ST(2), ST(0)
    native_007dfe45:
        FXCH ST(2)
    native_007dfe47:
        FADD dword ptr [ESP + 0x38]
    native_007dfe4b:
        FXCH ST(2)
    native_007dfe4d:
        FADD dword ptr [ESP + 0x34]
    native_007dfe51:
        FXCH ST(1)
    native_007dfe53:
        FADD dword ptr [ESP + 0x3c]
    native_007dfe57:
        FXCH ST(1)
    native_007dfe59:
        JMP native_007dfed3
    native_007dfe5b:
        FXCH ST(3)
    native_007dfe5d:
        FSUB dword ptr [ESP + 0x30]
    native_007dfe61:
        FCOM dword ptr [ESP]
    native_007dfe64:
        FNSTSW AX
    native_007dfe66:
        SAHF
    native_007dfe67:
        JC native_007dfe8e
    native_007dfe69:
        FSTP ST(0)
    native_007dfe6b:
        TEST EDX,EDX
    native_007dfe6d:
        JNZ native_007dfed3
    native_007dfe6f:
        FSTP ST(5)
    native_007dfe71:
        FSTP ST(3)
    native_007dfe73:
        FSTP ST(1)
    native_007dfe75:
        XOR EDX,EDX
    native_007dfe77:
        FLDZ
    native_007dfe79:
        FLDZ
    native_007dfe7b:
        FLDZ
    native_007dfe7d:
        FXCH ST(3)
    native_007dfe7f:
        FXCH ST(5)
    native_007dfe81:
        FXCH ST(1)
    native_007dfe83:
        FXCH ST(4)
    native_007dfe85:
        FXCH ST(2)
    native_007dfe87:
        FXCH ST(5)
    native_007dfe89:
        JMP native_007e0374
    native_007dfe8e:
        FSTP ST(1)
    native_007dfe90:
        FSTP ST(1)
    native_007dfe92:
        FSTP ST(1)
    native_007dfe94:
        FSTP dword ptr [ESP]
    native_007dfe97:
        MOV EAX,dword ptr [ESP + 0xcc]
    native_007dfe9e:
        MOV EDX,dword ptr [ESP + 0xcc]
    native_007dfea5:
        FLD dword ptr [EAX + 0x3c]
    native_007dfea8:
        MOV ECX,dword ptr [ESP + 0xcc]
    native_007dfeaf:
        FLD dword ptr [ESP + 0x24]
    native_007dfeb3:
        FMUL ST(1), ST(0)
    native_007dfeb5:
        FLD dword ptr [EDX + 0x40]
    native_007dfeb8:
        FMUL st(0), ST(1)
    native_007dfeba:
        FLD dword ptr [ECX + 0x44]
    native_007dfebd:
        FMULP ST(2), ST(0)
    native_007dfebf:
        FXCH ST(2)
    native_007dfec1:
        FADD dword ptr [ESP + 0x38]
    native_007dfec5:
        FXCH ST(2)
    native_007dfec7:
        FADD dword ptr [ESP + 0x34]
    native_007dfecb:
        FXCH ST(1)
    native_007dfecd:
        FADD dword ptr [ESP + 0x3c]
    native_007dfed1:
        FXCH ST(1)
    native_007dfed3:
        FXCH ST(4)
    native_007dfed5:
        FST dword ptr [ESP + 0x8]
    native_007dfed9:
        MOV EDX,0x1
    native_007dfede:
        FXCH ST(5)
    native_007dfee0:
        FST dword ptr [ESP + 0x4]
    native_007dfee4:
        FLD dword ptr [ESP + 0x30]
    native_007dfee8:
        FMUL ST(1), ST(0)
    native_007dfeea:
        FMUL ST(6), ST(0)
    native_007dfeec:
        FMUL st(0), ST(4)
    native_007dfeee:
        FXCH ST(1)
    native_007dfef0:
        FSUBP ST(3), ST(0)
    native_007dfef2:
        FXCH ST(5)
    native_007dfef4:
        FSUBP ST(4), ST(0)
    native_007dfef6:
        FSUBRP ST(4), ST(0)
    native_007dfef8:
        FLD dword ptr [ESP + 0x4]
    native_007dfefc:
        FLD dword ptr [ESP]
    native_007dfeff:
        FMUL ST(1), ST(0)
    native_007dff01:
        FMUL ST(3), ST(0)
    native_007dff03:
        FLD dword ptr [ESP + 0x8]
    native_007dff07:
        FMULP ST(1), ST(0)
    native_007dff09:
        FXCH ST(1)
    native_007dff0b:
        FSUBR st(0), ST(2)
    native_007dff0d:
        FXCH ST(1)
    native_007dff0f:
        FSUBR st(0), ST(4)
    native_007dff11:
        FXCH ST(3)
    native_007dff13:
        FSUBR st(0), ST(5)
    native_007dff15:
        FXCH ST(5)
    native_007dff17:
        FXCH ST(2)
    native_007dff19:
        FXCH ST(4)
    native_007dff1b:
        FXCH ST(1)
    native_007dff1d:
        FXCH ST(3)
    native_007dff1f:
        FXCH ST(4)
    native_007dff21:
        JMP native_007e0374
    native_007dff26:
        XOR EDX,EDX
    native_007dff28:
        XOR EAX,EAX
    native_007dff2a:
        FLDZ
    native_007dff2c:
        FLDZ
    native_007dff2e:
        FLDZ
    native_007dff30:
        FLDZ
    native_007dff32:
        FLDZ
    native_007dff34:
        FLDZ
    native_007dff36:
        MOV ECX,dword ptr [ESP + 0xcc]
    native_007dff3d:
        FLD dword ptr [ECX + 0x48]
    native_007dff40:
        MOV EBX,dword ptr [ESP + 0xcc]
    native_007dff47:
        MOV EBP,dword ptr [ESP + 0xcc]
    native_007dff4e:
        FSTP dword ptr [ESP + 0x40]
    native_007dff52:
        FLD dword ptr [EBX + 0x4c]
    native_007dff55:
        FSTP dword ptr [ESP + 0x44]
    native_007dff59:
        FLD dword ptr [EBP + 0x50]
    native_007dff5c:
        FXCH ST(1)
    native_007dff5e:
        FSTP dword ptr [ESP + 0x10]
    native_007dff62:
        FXCH ST(1)
    native_007dff64:
        FSTP dword ptr [ESP + 0x18]
    native_007dff68:
        FXCH ST(1)
    native_007dff6a:
        FSTP dword ptr [ESP + 0x1c]
    native_007dff6e:
        FXCH ST(1)
    native_007dff70:
        FSTP dword ptr [ESP + 0x4]
    native_007dff74:
        FXCH ST(1)
    native_007dff76:
        FSTP dword ptr [ESP + 0x8]
    native_007dff7a:
        FXCH ST(1)
    native_007dff7c:
        FSTP dword ptr [ESP + 0xc]
    native_007dff80:
        FSTP dword ptr [ESP + 0x14]
    native_007dff84:
        LEA ECX,[EAX + EAX*0x1]
    native_007dff87:
        ADD ECX,ECX
    native_007dff89:
        LEA ESI,[ECX + ECX*0x1]
    native_007dff8c:
        ADD ESI,ECX
    native_007dff8e:
        MOV EBX,dword ptr [ESP + ESI*0x1 + 0x84]
    native_007dff95:
        MOV EBP,dword ptr [ESP + ESI*0x1 + 0x88]
    native_007dff9c:
        MOV dword ptr [ESP + 0xa8],EBX
    native_007dffa3:
        MOV EDI,dword ptr [ESP + ESI*0x1 + 0x8c]
    native_007dffaa:
        LEA EBX,[EAX + 0x1]
    native_007dffad:
        MOV dword ptr [ESP + 0xac],EBP
    native_007dffb4:
        CMP EAX,0x2
    native_007dffb7:
        MOV dword ptr [ESP + 0xb0],EDI
    native_007dffbe:
        JZ native_007e052d
    native_007dffc4:
        MOV EAX,EBX
    native_007dffc6:
        ADD EAX,EAX
    native_007dffc8:
        ADD EAX,EAX
    native_007dffca:
        LEA ECX,[EAX + EAX*0x1]
    native_007dffcd:
        ADD ECX,EAX
    native_007dffcf:
        FLD dword ptr [ESP + 0xa8]
    native_007dffd6:
        FLD dword ptr [ESP + ECX*0x1 + 0x84]
    native_007dffdd:
        FSUB st(0), ST(1)
    native_007dffdf:
        FST dword ptr [ESP + 0x24]
    native_007dffe3:
        FMUL st(0), ST(0)
    native_007dffe5:
        FLD dword ptr [ESP + 0xac]
    native_007dffec:
        FLD dword ptr [ESP + ECX*0x1 + 0x88]
    native_007dfff3:
        FSUB st(0), ST(1)
    native_007dfff5:
        FST dword ptr [ESP + 0x28]
    native_007dfff9:
        FLD dword ptr [ESP + 0xb0]
    native_007e0000:
        FXCH ST(1)
    native_007e0002:
        FMUL st(0), ST(0)
    native_007e0004:
        FLD dword ptr [ESP + ECX*0x1 + 0x8c]
    native_007e000b:
        FSUB st(0), ST(2)
    native_007e000d:
        FXCH ST(1)
    native_007e000f:
        FADDP ST(4), ST(0)
    native_007e0011:
        FLD ST(0)
    native_007e0013:
        FMUL st(0), ST(0)
    native_007e0015:
        FADDP ST(4), ST(0)
    native_007e0017:
        FXCH ST(3)
    native_007e0019:
        FSQRT
    native_007e001b:
        FCOM dword ptr [groundFloat00925df8]
    native_007e0021:
        FNSTSW AX
    native_007e0023:
        SAHF
    native_007e0024:
        JZ native_007e0040
    native_007e0026:
        FLD dword ptr [ESP + 0x24]
    native_007e002a:
        FDIV st(0), ST(1)
    native_007e002c:
        FXCH ST(1)
    native_007e002e:
        FDIV ST(4), ST(0)
    native_007e0030:
        FXCH ST(1)
    native_007e0032:
        FSTP dword ptr [ESP + 0x24]
    native_007e0036:
        FLD dword ptr [ESP + 0x28]
    native_007e003a:
        FDIV st(0), ST(1)
    native_007e003c:
        FSTP dword ptr [ESP + 0x28]
    native_007e0040:
        FXCH ST(1)
    native_007e0042:
        FST dword ptr [ESP + 0x4c]
    native_007e0046:
        FXCH ST(2)
    native_007e0048:
        FST dword ptr [ESP + 0x50]
    native_007e004c:
        FXCH ST(4)
    native_007e004e:
        FST dword ptr [ESP + 0x54]
    native_007e0052:
        FXCH ST(3)
    native_007e0054:
        FST dword ptr [ESP + 0x58]
    native_007e0058:
        FXCH ST(1)
    native_007e005a:
        FSTP dword ptr [ESP + 0x5c]
    native_007e005e:
        FLD dword ptr [ESP + 0x24]
    native_007e0062:
        FLD dword ptr [ESP + 0x40]
    native_007e0066:
        FMUL ST(1), ST(0)
    native_007e0068:
        FLD dword ptr [ESP + 0x28]
    native_007e006c:
        FMUL dword ptr [ESP + 0x44]
    native_007e0070:
        FADDP ST(2), ST(0)
    native_007e0072:
        FLD dword ptr [ESP + 0x14]
    native_007e0076:
        FMUL ST(3), ST(0)
    native_007e0078:
        FXCH ST(3)
    native_007e007a:
        FADDP ST(2), ST(0)
    native_007e007c:
        FMUL st(0), ST(1)
    native_007e007e:
        FLD dword ptr [ESP + 0x38]
    native_007e0082:
        FSUBRP ST(5), ST(0)
    native_007e0084:
        FLD dword ptr [ESP + 0x34]
    native_007e0088:
        FSUBRP ST(6), ST(0)
    native_007e008a:
        FXCH ST(1)
    native_007e008c:
        FMUL ST(2), ST(0)
    native_007e008e:
        FLD dword ptr [ESP + 0x3c]
    native_007e0092:
        FSUBRP ST(4), ST(0)
    native_007e0094:
        FLD dword ptr [ESP + 0x44]
    native_007e0098:
        FMUL st(0), ST(1)
    native_007e009a:
        FXCH ST(1)
    native_007e009c:
        FMUL st(0), ST(0)
    native_007e009e:
        FXCH ST(2)
    native_007e00a0:
        FSUBR dword ptr [ESP + 0x24]
    native_007e00a4:
        FMULP ST(5), ST(0)
    native_007e00a6:
        FSUBR dword ptr [ESP + 0x28]
    native_007e00aa:
        FMULP ST(5), ST(0)
    native_007e00ac:
        FXCH ST(4)
    native_007e00ae:
        FADDP ST(3), ST(0)
    native_007e00b0:
        FLD dword ptr [ESP + 0x58]
    native_007e00b4:
        FSUBR ST(1), ST(0)
    native_007e00b6:
        FXCH ST(1)
    native_007e00b8:
        FMULP ST(2), ST(0)
    native_007e00ba:
        FXCH ST(1)
    native_007e00bc:
        FADDP ST(2), ST(0)
    native_007e00be:
        FXCH ST(2)
    native_007e00c0:
        FSUBR dword ptr [groundFloat00925dfc]
    native_007e00c6:
        FCOM dword ptr [groundFloat00925df8]
    native_007e00cc:
        FNSTSW AX
    native_007e00ce:
        SAHF
    native_007e00cf:
        FLD dword ptr [ESP + 0x5c]
    native_007e00d3:
        FLD dword ptr [ESP + 0x54]
    native_007e00d7:
        FLD dword ptr [ESP + 0x50]
    native_007e00db:
        FLD dword ptr [ESP + 0x4c]
    native_007e00df:
        JZ native_007e051e
    native_007e00e5:
        FXCH ST(4)
    native_007e00e7:
        FDIVP ST(5), ST(0)
    native_007e00e9:
        FXCH ST(4)
    native_007e00eb:
        FCOM dword ptr [groundFloat00925df8]
    native_007e00f1:
        FNSTSW AX
    native_007e00f3:
        SAHF
    native_007e00f4:
        JNC native_007e0102
    native_007e00f6:
        FSTP ST(0)
    native_007e00f8:
        FLD dword ptr [groundFloat00925df8]
    native_007e00fe:
        FXCH ST(2)
    native_007e0100:
        JMP native_007e010d
    native_007e0102:
        FCOM ST(2)
    native_007e0104:
        FNSTSW AX
    native_007e0106:
        SAHF
    native_007e0107:
        FXCH ST(2)
    native_007e0109:
        JBE native_007e010d
    native_007e010b:
        FST ST(2)
    native_007e010d:
        FLD dword ptr [ESP + 0x24]
    native_007e0111:
        FMUL st(0), ST(3)
    native_007e0113:
        FADD st(0), ST(2)
    native_007e0115:
        FLD dword ptr [ESP + 0x28]
    native_007e0119:
        FMUL st(0), ST(4)
    native_007e011b:
        FXCH ST(4)
    native_007e011d:
        FMUL st(0), ST(7)
    native_007e011f:
        FXCH ST(4)
    native_007e0121:
        FADD st(0), ST(6)
    native_007e0123:
        FXCH ST(4)
    native_007e0125:
        FADD st(0), ST(5)
    native_007e0127:
        FXCH ST(1)
    native_007e0129:
        FSUB dword ptr [ESP + 0x38]
    native_007e012d:
        FXCH ST(4)
    native_007e012f:
        FSUB dword ptr [ESP + 0x34]
    native_007e0133:
        FXCH ST(1)
    native_007e0135:
        FSUB dword ptr [ESP + 0x3c]
    native_007e0139:
        FXCH ST(4)
    native_007e013b:
        FMUL dword ptr [ESP + 0x40]
    native_007e013f:
        FXCH ST(1)
    native_007e0141:
        FMUL dword ptr [ESP + 0x44]
    native_007e0145:
        FADDP ST(1), ST(0)
    native_007e0147:
        FXCH ST(3)
    native_007e0149:
        FMUL dword ptr [ESP + 0x14]
    native_007e014d:
        FADDP ST(3), ST(0)
    native_007e014f:
        FXCH ST(2)
    native_007e0151:
        FST dword ptr [ESP + 0x20]
    native_007e0155:
        FCOMP dword ptr [groundFloat00925df8]
    native_007e015b:
        FNSTSW AX
    native_007e015d:
        SAHF
    native_007e015e:
        JNC native_007e0168
    native_007e0160:
        FLD dword ptr [groundFloat00925df8]
    native_007e0166:
        JMP native_007e0181
    native_007e0168:
        MOV ECX,dword ptr [ESP + 0xcc]
    native_007e016f:
        FLD dword ptr [ECX + 0x68]
    native_007e0172:
        FLD dword ptr [ESP + 0x20]
    native_007e0176:
        FCOM ST(1)
    native_007e0178:
        FNSTSW AX
    native_007e017a:
        SAHF
    native_007e017b:
        JA native_007e017f
    native_007e017d:
        FST ST(1)
    native_007e017f:
        FSTP ST(0)
    native_007e0181:
        FXCH ST(2)
    native_007e0183:
        FSTP dword ptr [ESP + 0x5c]
    native_007e0187:
        FLD dword ptr [ESP + 0x40]
    native_007e018b:
        FMUL st(0), ST(2)
    native_007e018d:
        FST dword ptr [ESP + 0x2c]
    native_007e0191:
        FLD dword ptr [ESP + 0x44]
    native_007e0195:
        FMUL st(0), ST(3)
    native_007e0197:
        FST dword ptr [ESP + 0x60]
    native_007e019b:
        FXCH ST(3)
    native_007e019d:
        FMUL dword ptr [ESP + 0x14]
    native_007e01a1:
        FLD dword ptr [ESP + 0x38]
    native_007e01a5:
        FADDP ST(2), ST(0)
    native_007e01a7:
        FXCH ST(1)
    native_007e01a9:
        FSUB st(0), ST(2)
    native_007e01ab:
        FLD dword ptr [ESP + 0x34]
    native_007e01af:
        FADDP ST(4), ST(0)
    native_007e01b1:
        FXCH ST(3)
    native_007e01b3:
        FSUB st(0), ST(5)
    native_007e01b5:
        FLD dword ptr [ESP + 0x3c]
    native_007e01b9:
        FADD st(0), ST(2)
    native_007e01bb:
        FSUB st(0), ST(5)
    native_007e01bd:
        FXCH ST(4)
    native_007e01bf:
        FMUL dword ptr [ESP + 0x24]
    native_007e01c3:
        FXCH ST(4)
    native_007e01c5:
        FMUL st(0), ST(7)
    native_007e01c7:
        FXCH ST(1)
    native_007e01c9:
        FMUL dword ptr [ESP + 0x28]
    native_007e01cd:
        FADDP ST(4), ST(0)
    native_007e01cf:
        FADDP ST(3), ST(0)
    native_007e01d1:
        FXCH ST(2)
    native_007e01d3:
        FST dword ptr [ESP + 0x20]
    native_007e01d7:
        FCOMP dword ptr [groundFloat00925df8]
    native_007e01dd:
        FNSTSW AX
    native_007e01df:
        SAHF
    native_007e01e0:
        FLD dword ptr [ESP + 0x5c]
    native_007e01e4:
        FLD dword ptr [ESP + 0x60]
    native_007e01e8:
        JNC native_007e01f6
    native_007e01ea:
        FSTP ST(1)
    native_007e01ec:
        FLD dword ptr [groundFloat00925df8]
    native_007e01f2:
        FXCH ST(1)
    native_007e01f4:
        JMP native_007e0205
    native_007e01f6:
        FLD dword ptr [ESP + 0x20]
    native_007e01fa:
        FCOM ST(2)
    native_007e01fc:
        FNSTSW AX
    native_007e01fe:
        SAHF
    native_007e01ff:
        JA native_007e0203
    native_007e0201:
        FST ST(2)
    native_007e0203:
        FSTP ST(0)
    native_007e0205:
        FXCH ST(3)
    native_007e0207:
        FSTP dword ptr [ESP + 0x64]
    native_007e020b:
        FLD dword ptr [ESP + 0x24]
    native_007e020f:
        FMUL st(0), ST(1)
    native_007e0211:
        FADDP ST(2), ST(0)
    native_007e0213:
        FLD dword ptr [ESP + 0x28]
    native_007e0217:
        FMUL st(0), ST(1)
    native_007e0219:
        FXCH ST(1)
    native_007e021b:
        FMUL st(0), ST(6)
    native_007e021d:
        FXCH ST(1)
    native_007e021f:
        FADDP ST(5), ST(0)
    native_007e0221:
        FADDP ST(3), ST(0)
    native_007e0223:
        FLD ST(0)
    native_007e0225:
        FLD dword ptr [ESP + 0x2c]
    native_007e0229:
        FADD dword ptr [ESP + 0x38]
    native_007e022d:
        FST dword ptr [ESP + 0x2c]
    native_007e0231:
        FSUBP ST(1), ST(0)
    native_007e0233:
        FLD ST(4)
    native_007e0235:
        FXCH ST(3)
    native_007e0237:
        FADD dword ptr [ESP + 0x34]
    native_007e023b:
        FSUB ST(3), ST(0)
    native_007e023d:
        FXCH ST(1)
    native_007e023f:
        FMUL st(0), ST(0)
    native_007e0241:
        FXCH ST(1)
    native_007e0243:
        FSTP dword ptr [ESP + 0x60]
    native_007e0247:
        FLD ST(3)
    native_007e0249:
        FXCH ST(3)
    native_007e024b:
        FMUL st(0), ST(0)
    native_007e024d:
        FLD dword ptr [ESP + 0x64]
    native_007e0251:
        FXCH ST(1)
    native_007e0253:
        FADDP ST(2), ST(0)
    native_007e0255:
        FADD dword ptr [ESP + 0x3c]
    native_007e0259:
        FSUB ST(3), ST(0)
    native_007e025b:
        FXCH ST(3)
    native_007e025d:
        FMUL st(0), ST(0)
    native_007e025f:
        FADDP ST(1), ST(0)
    native_007e0261:
        FSQRT
    native_007e0263:
        FST dword ptr [ESP + 0x20]
    native_007e0267:
        FLD dword ptr [ESP + 0x30]
    native_007e026b:
        FSUBP ST(1), ST(0)
    native_007e026d:
        FCOM dword ptr [groundFloat00925df8]
    native_007e0273:
        FNSTSW AX
    native_007e0275:
        SAHF
    native_007e0276:
        FLD dword ptr [ESP + 0x60]
    native_007e027a:
        JNC native_007e0335
    native_007e0280:
        FXCH ST(1)
    native_007e0282:
        FCOM dword ptr [ESP]
    native_007e0285:
        FNSTSW AX
    native_007e0287:
        SAHF
    native_007e0288:
        FXCH ST(1)
    native_007e028a:
        JNC native_007e0335
    native_007e0290:
        FXCH ST(1)
    native_007e0292:
        FSTP dword ptr [ESP]
    native_007e0295:
        FLD dword ptr [ESP + 0x20]
    native_007e0299:
        FCOMP dword ptr [groundFloat00925df8]
    native_007e029f:
        FNSTSW AX
    native_007e02a1:
        SAHF
    native_007e02a2:
        JZ native_007e043d
    native_007e02a8:
        FSTP ST(5)
    native_007e02aa:
        FXCH ST(1)
    native_007e02ac:
        FST dword ptr [ESP + 0x64]
    native_007e02b0:
        FLD ST(4)
    native_007e02b2:
        FSUB st(0), ST(4)
    native_007e02b4:
        FLD dword ptr [ESP + 0x2c]
    native_007e02b8:
        FSUB st(0), ST(3)
    native_007e02ba:
        FXCH ST(2)
    native_007e02bc:
        FSUB st(0), ST(4)
    native_007e02be:
        FLD dword ptr [ESP + 0x20]
    native_007e02c2:
        FDIV ST(3), ST(0)
    native_007e02c4:
        FDIV ST(2), ST(0)
    native_007e02c6:
        FDIVP ST(1), ST(0)
    native_007e02c8:
        FXCH ST(2)
    native_007e02ca:
        FSTP dword ptr [ESP + 0x10]
    native_007e02ce:
        FSTP dword ptr [ESP + 0x18]
    native_007e02d2:
        FSTP dword ptr [ESP + 0x1c]
    native_007e02d6:
        FLD dword ptr [ESP + 0x64]
    native_007e02da:
        FXCH ST(3)
    native_007e02dc:
        FXCH ST(2)
    native_007e02de:
        FXCH ST(1)
    native_007e02e0:
        FXCH ST(4)
    native_007e02e2:
        FXCH ST(2)
    native_007e02e4:
        FXCH ST(4)
    native_007e02e6:
        FST dword ptr [ESP + 0x4]
    native_007e02ea:
        MOV EDX,0x1
    native_007e02ef:
        FXCH ST(4)
    native_007e02f1:
        FSTP dword ptr [ESP + 0x8]
    native_007e02f5:
        FSTP dword ptr [ESP + 0xc]
    native_007e02f9:
        FLD dword ptr [ESP + 0x30]
    native_007e02fd:
        FLD dword ptr [ESP + 0x10]
    native_007e0301:
        FMUL st(0), ST(1)
    native_007e0303:
        FLD dword ptr [ESP + 0x18]
    native_007e0307:
        FMUL st(0), ST(2)
    native_007e0309:
        FSUBR st(0), ST(3)
    native_007e030b:
        FLD dword ptr [ESP + 0x1c]
    native_007e030f:
        FMUL st(0), ST(3)
    native_007e0311:
        FSUBR st(0), ST(5)
    native_007e0313:
        FXCH ST(2)
    native_007e0315:
        FSUBR dword ptr [ESP + 0x2c]
    native_007e0319:
        FST dword ptr [ESP + 0x10]
    native_007e031d:
        FXCH ST(1)
    native_007e031f:
        FST dword ptr [ESP + 0x18]
    native_007e0323:
        FXCH ST(2)
    native_007e0325:
        FST dword ptr [ESP + 0x1c]
    native_007e0329:
        FXCH ST(5)
    native_007e032b:
        FXCH ST(3)
    native_007e032d:
        FXCH ST(1)
    native_007e032f:
        FXCH ST(6)
    native_007e0331:
        FXCH ST(2)
    native_007e0333:
        FXCH ST(4)
    native_007e0335:
        FSTP ST(0)
    native_007e0337:
        FSTP ST(2)
    native_007e0339:
        FSTP ST(0)
    native_007e033b:
        FSTP ST(2)
    native_007e033d:
        FSTP ST(0)
    native_007e033f:
        FSTP ST(1)
    native_007e0341:
        FSTP ST(0)
    native_007e0343:
        MOV EAX,EBX
    native_007e0345:
        CMP EBX,0x3
    native_007e0348:
        JL native_007dff84
    native_007e034e:
        FLD dword ptr [ESP + 0x10]
    native_007e0352:
        FLD dword ptr [ESP + 0x18]
    native_007e0356:
        FLD dword ptr [ESP + 0x1c]
    native_007e035a:
        FLD dword ptr [ESP + 0x4]
    native_007e035e:
        FLD dword ptr [ESP + 0x8]
    native_007e0362:
        FLD dword ptr [ESP + 0xc]
    native_007e0366:
        FXCH ST(5)
    native_007e0368:
        FXCH ST(4)
    native_007e036a:
        FXCH ST(1)
    native_007e036c:
        FXCH ST(4)
    native_007e036e:
        FXCH ST(3)
    native_007e0370:
        FXCH ST(2)
    native_007e0372:
        FXCH ST(3)
    native_007e0374:
        TEST EDX,EDX
    native_007e0376:
        JZ native_007e06db
    native_007e037c:
        MOV EDX,dword ptr [ESP + 0xd8]
    native_007e0383:
        FLD dword ptr [ESP]
    native_007e0386:
        FCOMP dword ptr [EDX]
    native_007e0388:
        FNSTSW AX
    native_007e038a:
        SAHF
    native_007e038b:
        JNC native_007e06ea
    native_007e0391:
        MOV EDX,dword ptr [ESP + 0xd8]
    native_007e0398:
        MOV ECX,dword ptr [ESP + 0xd0]
    native_007e039f:
        MOV EAX,dword ptr [ESP + 0xd0]
    native_007e03a6:
        FLD dword ptr [ESP]
    native_007e03a9:
        MOV EBX,dword ptr [ESP + 0xd0]
    native_007e03b0:
        MOV EBP,dword ptr [ESP + 0xd4]
    native_007e03b7:
        FSTP dword ptr [EDX]
    native_007e03b9:
        MOV ESI,dword ptr [ESP + 0xd4]
    native_007e03c0:
        MOV EDI,dword ptr [ESP + 0xd4]
    native_007e03c7:
        FSTP dword ptr [ECX]
    native_007e03c9:
        FSTP dword ptr [EAX + 0x4]
    native_007e03cc:
        FSTP dword ptr [EBX + 0x8]
    native_007e03cf:
        MOV EAX,0x1
    native_007e03d4:
        FSTP dword ptr [EBP]
    native_007e03d7:
        FSTP dword ptr [ESI + 0x4]
    native_007e03da:
        FSTP dword ptr [EDI + 0x8]
    native_007e03dd:
        ADD ESP,0xb4
    native_007e03e3:
        POP EBX
    native_007e03e4:
        POP EBP
    native_007e03e5:
        POP ESI
    native_007e03e6:
        POP EDI
    native_007e03e7:
        RET 0x18
    native_007e03ea:
        FCOM ST(1)
    native_007e03ec:
        FNSTSW AX
    native_007e03ee:
        SAHF
    native_007e03ef:
        JNC native_007e0417
    native_007e03f1:
        FSTP ST(0)
    native_007e03f3:
        FLD dword ptr [ESP + 0x30]
    native_007e03f7:
        FCHS
    native_007e03f9:
        FCOMPP
    native_007e03fb:
        FNSTSW AX
    native_007e03fd:
        SAHF
    native_007e03fe:
        JBE native_007dff26
    native_007e0404:
        XOR EDX,EDX
    native_007e0406:
        FLDZ
    native_007e0408:
        FLDZ
    native_007e040a:
        FLDZ
    native_007e040c:
        FLDZ
    native_007e040e:
        FLDZ
    native_007e0410:
        FLDZ
    native_007e0412:
        JMP native_007e0374
    native_007e0417:
        FSTP ST(1)
    native_007e0419:
        FLD dword ptr [ESP + 0x30]
    native_007e041d:
        FCHS
    native_007e041f:
        FCOMPP
    native_007e0421:
        FNSTSW AX
    native_007e0423:
        SAHF
    native_007e0424:
        JBE native_007dff26
    native_007e042a:
        XOR EDX,EDX
    native_007e042c:
        FLDZ
    native_007e042e:
        FLDZ
    native_007e0430:
        FLDZ
    native_007e0432:
        FLDZ
    native_007e0434:
        FLDZ
    native_007e0436:
        FLDZ
    native_007e0438:
        JMP native_007e0374
    native_007e043d:
        FXCH ST(1)
    native_007e043f:
        FSTP dword ptr [ESP + 0x54]
    native_007e0443:
        FXCH ST(3)
    native_007e0445:
        FSTP dword ptr [ESP + 0x50]
    native_007e0449:
        FXCH ST(1)
    native_007e044b:
        FSTP dword ptr [ESP + 0x4c]
    native_007e044f:
        FXCH ST(1)
    native_007e0451:
        FSTP dword ptr [ESP + 0x60]
    native_007e0455:
        FSTP dword ptr [ESP + 0x64]
    native_007e0459:
        FLD ST(0)
    native_007e045b:
        FCHS
    native_007e045d:
        FLD dword ptr [ESP + 0x28]
    native_007e0461:
        FLD ST(0)
    native_007e0463:
        FXCH ST(1)
    native_007e0465:
        FCHS
    native_007e0467:
        FLD dword ptr [ESP + 0x14]
    native_007e046b:
        FMUL ST(2), ST(0)
    native_007e046d:
        FLD dword ptr [ESP + 0x44]
    native_007e0471:
        FMUL ST(4), ST(0)
    native_007e0473:
        FXCH ST(4)
    native_007e0475:
        FADDP ST(3), ST(0)
    native_007e0477:
        FXCH ST(2)
    native_007e0479:
        FST dword ptr [ESP + 0x10]
    native_007e047d:
        FMUL st(0), ST(0)
    native_007e047f:
        FLD dword ptr [ESP + 0x40]
    native_007e0483:
        FMUL ST(5), ST(0)
    native_007e0485:
        FMULP ST(2), ST(0)
    native_007e0487:
        FLD dword ptr [ESP + 0x24]
    native_007e048b:
        FLD ST(0)
    native_007e048d:
        FCHS
    native_007e048f:
        FMULP ST(4), ST(0)
    native_007e0491:
        FXCH ST(3)
    native_007e0493:
        FADDP ST(5), ST(0)
    native_007e0495:
        FXCH ST(3)
    native_007e0497:
        FMULP ST(2), ST(0)
    native_007e0499:
        FADDP ST(1), ST(0)
    native_007e049b:
        FLD ST(2)
    native_007e049d:
        FMUL st(0), ST(0)
    native_007e049f:
        FXCH ST(1)
    native_007e04a1:
        FST dword ptr [ESP + 0x24]
    native_007e04a5:
        FXCH ST(1)
    native_007e04a7:
        FADDP ST(2), ST(0)
    native_007e04a9:
        FMUL st(0), ST(0)
    native_007e04ab:
        FADDP ST(1), ST(0)
    native_007e04ad:
        FSQRT
    native_007e04af:
        FST dword ptr [ESP + 0x1c]
    native_007e04b3:
        FCOMP dword ptr [groundFloat00925df8]
    native_007e04b9:
        FNSTSW AX
    native_007e04bb:
        SAHF
    native_007e04bc:
        FLD dword ptr [ESP + 0x64]
    native_007e04c0:
        FLD dword ptr [ESP + 0x60]
    native_007e04c4:
        FLD dword ptr [ESP + 0x4c]
    native_007e04c8:
        FLD dword ptr [ESP + 0x50]
    native_007e04cc:
        FLD dword ptr [ESP + 0x54]
    native_007e04d0:
        JZ native_007e04f9
    native_007e04d2:
        FLD dword ptr [ESP + 0x10]
    native_007e04d6:
        FLD dword ptr [ESP + 0x1c]
    native_007e04da:
        FDIV ST(1), ST(0)
    native_007e04dc:
        FDIV ST(7), ST(0)
    native_007e04de:
        FXCH ST(1)
    native_007e04e0:
        FSTP dword ptr [ESP + 0x10]
    native_007e04e4:
        FXCH ST(6)
    native_007e04e6:
        FSTP dword ptr [ESP + 0x18]
    native_007e04ea:
        FXCH ST(5)
    native_007e04ec:
        FDIVR dword ptr [ESP + 0x24]
    native_007e04f0:
        FSTP dword ptr [ESP + 0x1c]
    native_007e04f4:
        JMP native_007e02e4
    native_007e04f9:
        FSTP ST(5)
    native_007e04fb:
        FLD dword ptr [groundFloat00925df8]
    native_007e0501:
        FSTP dword ptr [ESP + 0x10]
    native_007e0505:
        FLD dword ptr [groundFloat00925df8]
    native_007e050b:
        FSTP dword ptr [ESP + 0x18]
    native_007e050f:
        FLD dword ptr [groundFloat00925df8]
    native_007e0515:
        FSTP dword ptr [ESP + 0x1c]
    native_007e0519:
        JMP native_007e02e4
    native_007e051e:
        FSTP ST(4)
    native_007e0520:
        FSTP ST(4)
    native_007e0522:
        FLD dword ptr [groundFloat00925e00]
    native_007e0528:
        JMP native_007e0102
    native_007e052d:
        XOR EAX,EAX
    native_007e052f:
        JMP native_007dffc6
    native_007e0534:
        FSTP ST(3)
    native_007e0536:
        FSTP ST(4)
    native_007e0538:
        FSTP ST(3)
    native_007e053a:
        FSTP ST(0)
    native_007e053c:
        FLD dword ptr [groundFloat00925df8]
    native_007e0542:
        FLD dword ptr [groundFloat00925df8]
    native_007e0548:
        FLD dword ptr [groundFloat00925df8]
    native_007e054e:
        FXCH ST(4)
    native_007e0550:
        FXCH ST(1)
    native_007e0552:
        JMP native_007dfbbd
    native_007e0557:
        MOV EDX,dword ptr [ESP + 0xcc]
    native_007e055e:
        FLD dword ptr [groundFloat00925df8]
    native_007e0564:
        FCOMP dword ptr [EDX + 0x4c]
    native_007e0567:
        FNSTSW AX
    native_007e0569:
        SAHF
    native_007e056a:
        JNZ native_007df9a0
    native_007e0570:
        MOV EDX,dword ptr [ESP + 0xcc]
    native_007e0577:
        FLD dword ptr [groundFloat00925df8]
    native_007e057d:
        FCOMP dword ptr [EDX + 0x50]
    native_007e0580:
        FNSTSW AX
    native_007e0582:
        SAHF
    native_007e0583:
        JNZ native_007df9a0
    native_007e0589:
        MOV EDX,dword ptr [ESP + 0xcc]
    native_007e0590:
        MOV ECX,dword ptr [ESP + 0xcc]
    native_007e0597:
        MOV EBX,dword ptr [ESP + 0xcc]
    native_007e059e:
        FLD dword ptr [EDX + 0x24]
    native_007e05a1:
        MOV EBP,dword ptr [ESP + 0xcc]
    native_007e05a8:
        FST dword ptr [ESP + 0x38]
    native_007e05ac:
        FLD dword ptr [ESP + 0x74]
    native_007e05b0:
        FSUBP ST(1), ST(0)
    native_007e05b2:
        FST dword ptr [ESP + 0x1c]
    native_007e05b6:
        FLD dword ptr [ECX + 0x28]
    native_007e05b9:
        FST dword ptr [ESP + 0x34]
    native_007e05bd:
        FLD dword ptr [ESP + 0x78]
    native_007e05c1:
        FSUBP ST(1), ST(0)
    native_007e05c3:
        FST dword ptr [ESP + 0x24]
    native_007e05c7:
        FLD dword ptr [EBX + 0x2c]
    native_007e05ca:
        FST dword ptr [ESP + 0x3c]
    native_007e05ce:
        FLD dword ptr [ESP + 0x7c]
    native_007e05d2:
        FSUBP ST(1), ST(0)
    native_007e05d4:
        FST dword ptr [ESP + 0x20]
    native_007e05d8:
        FLD dword ptr [ESP + 0x68]
    native_007e05dc:
        FLD ST(0)
    native_007e05de:
        FMULP ST(4), ST(0)
    native_007e05e0:
        FLD dword ptr [ESP + 0x6c]
    native_007e05e4:
        FLD ST(0)
    native_007e05e6:
        FMULP ST(4), ST(0)
    native_007e05e8:
        FLD dword ptr [ESP + 0x70]
    native_007e05ec:
        FXCH ST(4)
    native_007e05ee:
        FADDP ST(5), ST(0)
    native_007e05f0:
        FLD ST(3)
    native_007e05f2:
        FMULP ST(3), ST(0)
    native_007e05f4:
        FXCH ST(2)
    native_007e05f6:
        FADDP ST(4), ST(0)
    native_007e05f8:
        FXCH ST(3)
    native_007e05fa:
        FST dword ptr [ESP + 0x2c]
    native_007e05fe:
        FLD ST(0)
    native_007e0600:
        FABS
    native_007e0602:
        FLD dword ptr [EBP + 0x60]
    native_007e0605:
        FST dword ptr [ESP + 0x30]
    native_007e0609:
        FCOMPP
    native_007e060b:
        FNSTSW AX
    native_007e060d:
        SAHF
    native_007e060e:
        JC native_007e06c0
    native_007e0614:
        FLD dword ptr [ESP + 0x1c]
    native_007e0618:
        FMUL st(0), ST(0)
    native_007e061a:
        MOV EDX,dword ptr [ESP + 0xcc]
    native_007e0621:
        FLD dword ptr [ESP + 0x24]
    native_007e0625:
        FMUL st(0), ST(0)
    native_007e0627:
        FADDP ST(1), ST(0)
    native_007e0629:
        FLD dword ptr [ESP + 0x20]
    native_007e062d:
        FMUL st(0), ST(0)
    native_007e062f:
        FADDP ST(1), ST(0)
    native_007e0631:
        FLD dword ptr [ESP + 0x2c]
    native_007e0635:
        FMUL st(0), ST(0)
    native_007e0637:
        FSUBP ST(1), ST(0)
    native_007e0639:
        FLD dword ptr [groundFloat00925df8]
    native_007e063f:
        FCOM ST(1)
    native_007e0641:
        FNSTSW AX
    native_007e0643:
        SAHF
    native_007e0644:
        JBE native_007e0648
    native_007e0646:
        FST ST(1)
    native_007e0648:
        FLD dword ptr [ESP + 0x80]
    native_007e064f:
        FLD dword ptr [EDX + 0x64]
    native_007e0652:
        FADD st(0), ST(1)
    native_007e0654:
        FSUBP ST(3), ST(0)
    native_007e0656:
        FXCH ST(2)
    native_007e0658:
        FST dword ptr [ESP + 0x1c]
    native_007e065c:
        FCOMPP
    native_007e065e:
        FNSTSW AX
    native_007e0660:
        SAHF
    native_007e0661:
        JA native_007e06a3
    native_007e0663:
        FSQRT
    native_007e0665:
        FADD st(0), ST(0)
    native_007e0667:
        FMUL dword ptr [ESP + 0x30]
    native_007e066b:
        FLD dword ptr [ESP + 0x1c]
    native_007e066f:
        FCOMP ST(1)
    native_007e0671:
        FNSTSW AX
    native_007e0673:
        SAHF
    native_007e0674:
        JA native_007e06a3
    native_007e0676:
        FSTP ST(0)
    native_007e0678:
        MOV EAX,dword ptr [ESP + 0xcc]
    native_007e067f:
        MOV EDX,dword ptr [ESP + 0xcc]
    native_007e0686:
        MOV ECX,dword ptr [ESP + 0xcc]
    native_007e068d:
        FLD dword ptr [EAX + 0x30]
    native_007e0690:
        FSTP dword ptr [ESP + 0x44]
    native_007e0694:
        FLD dword ptr [EDX + 0x34]
    native_007e0697:
        FSTP dword ptr [ESP + 0x40]
    native_007e069b:
        FLD dword ptr [ECX + 0x38]
    native_007e069e:
        JMP native_007dfacc
    native_007e06a3:
        FSTP ST(3)
    native_007e06a5:
        FSTP ST(1)
    native_007e06a7:
        FSTP ST(2)
    native_007e06a9:
        FSTP ST(1)
    native_007e06ab:
        FSTP ST(0)
    native_007e06ad:
        XOR EDX,EDX
    native_007e06af:
        FLDZ
    native_007e06b1:
        FLDZ
    native_007e06b3:
        FLDZ
    native_007e06b5:
        FLDZ
    native_007e06b7:
        FLDZ
    native_007e06b9:
        FLDZ
    native_007e06bb:
        JMP native_007e0374
    native_007e06c0:
        FSTP ST(0)
    native_007e06c2:
        FSTP ST(2)
    native_007e06c4:
        FSTP ST(1)
    native_007e06c6:
        FSTP ST(0)
    native_007e06c8:
        XOR EDX,EDX
    native_007e06ca:
        FLDZ
    native_007e06cc:
        FLDZ
    native_007e06ce:
        FLDZ
    native_007e06d0:
        FLDZ
    native_007e06d2:
        FLDZ
    native_007e06d4:
        FLDZ
    native_007e06d6:
        JMP native_007e0374
    native_007e06db:
        FSTP ST(2)
    native_007e06dd:
        FSTP ST(2)
    native_007e06df:
        FSTP ST(2)
    native_007e06e1:
        FSTP ST(2)
    native_007e06e3:
        FSTP ST(0)
    native_007e06e5:
        JMP native_007df893
    native_007e06ea:
        FSTP ST(2)
    native_007e06ec:
        FSTP ST(2)
    native_007e06ee:
        FSTP ST(2)
    native_007e06f0:
        FSTP ST(2)
    native_007e06f2:
        FSTP ST(0)
    native_007e06f4:
        JMP native_007df893
