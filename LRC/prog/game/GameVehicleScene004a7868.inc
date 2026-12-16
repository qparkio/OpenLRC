// Complete source004a7868 from output/garage_vehicle_scene_dependencies; garage_scene_source.py.
// Compiled calls/required mutable owners replace all absolute EXE dependencies.
    scene_004a7868:
        PUSH EDI
    scene_004a7869:
        PUSH ESI
    scene_004a786a:
        PUSH EBP
    scene_004a786b:
        PUSH EBX
    scene_004a786c:
        SUB ESP,0x168
    scene_004a7872:
        MOV EBX,ECX
    scene_004a7874:
        MOV ECX,EBX
    scene_004a7876:
        CALL scenePhysicalTransforms
    scene_004a787b:
        XOR ESI,ESI
    scene_004a787d:
        CMP dword ptr [EBX + 0x490],0x0
    scene_004a7884:
        JLE scene_004a7a9a
    scene_004a788a:
        MOV ECX,EBX
    scene_004a788c:
        CALL VehicleSelectedSegment
    scene_004a7891:
        MOV EDI,dword ptr [EBX + 0x494]
    scene_004a7897:
        MOV EDX,dword ptr [EDI + ESI*0x4]
    scene_004a789a:
        INC ESI
    scene_004a789b:
        FLD dword ptr [EAX + 0x40]
    scene_004a789e:
        FLD ST(0)
    scene_004a78a0:
        FLD dword ptr [EDX]
    scene_004a78a2:
        FMUL ST(1), ST(0)
    scene_004a78a4:
        FLD dword ptr [EAX + 0x4c]
    scene_004a78a7:
        FLD ST(0)
    scene_004a78a9:
        FLD dword ptr [EDX + 0x4]
    scene_004a78ac:
        FMUL ST(1), ST(0)
    scene_004a78ae:
        FXCH ST(1)
    scene_004a78b0:
        FADDP ST(4), ST(0)
    scene_004a78b2:
        FLD dword ptr [EAX + 0x58]
    scene_004a78b5:
        FLD ST(0)
    scene_004a78b7:
        FLD ST(1)
    scene_004a78b9:
        FXCH ST(1)
    scene_004a78bb:
        FMUL dword ptr [EDX + 0x8]
    scene_004a78be:
        FADDP ST(6), ST(0)
    scene_004a78c0:
        FLD ST(3)
    scene_004a78c2:
        FXCH ST(6)
    scene_004a78c4:
        FSTP dword ptr [ESP + 0xcc]
    scene_004a78cb:
        FLD ST(6)
    scene_004a78cd:
        FMUL dword ptr [EDX + 0xc]
    scene_004a78d0:
        FXCH ST(6)
    scene_004a78d2:
        FMUL dword ptr [EDX + 0x10]
    scene_004a78d5:
        FADDP ST(6), ST(0)
    scene_004a78d7:
        FLD ST(1)
    scene_004a78d9:
        FMUL dword ptr [EDX + 0x14]
    scene_004a78dc:
        FADDP ST(6), ST(0)
    scene_004a78de:
        FLD ST(6)
    scene_004a78e0:
        FXCH ST(6)
    scene_004a78e2:
        FSTP dword ptr [ESP + 0xd8]
    scene_004a78e9:
        FLD ST(3)
    scene_004a78eb:
        FXCH ST(6)
    scene_004a78ed:
        FMUL dword ptr [EDX + 0x18]
    scene_004a78f0:
        FXCH ST(6)
    scene_004a78f2:
        FMUL dword ptr [EDX + 0x1c]
    scene_004a78f5:
        FADDP ST(6), ST(0)
    scene_004a78f7:
        FLD dword ptr [EDX + 0x20]
    scene_004a78fa:
        FMUL ST(1), ST(0)
    scene_004a78fc:
        FXCH ST(1)
    scene_004a78fe:
        FADDP ST(6), ST(0)
    scene_004a7900:
        FXCH ST(5)
    scene_004a7902:
        FSTP dword ptr [ESP + 0xe4]
    scene_004a7909:
        FLD dword ptr [EDX + 0x24]
    scene_004a790c:
        FMUL ST(6), ST(0)
    scene_004a790e:
        FXCH ST(6)
    scene_004a7910:
        FADD dword ptr [EAX + 0x64]
    scene_004a7913:
        FXCH ST(3)
    scene_004a7915:
        FMUL dword ptr [EDX + 0x28]
    scene_004a7918:
        FADDP ST(3), ST(0)
    scene_004a791a:
        FMUL dword ptr [EDX + 0x2c]
    scene_004a791d:
        FADDP ST(2), ST(0)
    scene_004a791f:
        FXCH ST(1)
    scene_004a7921:
        FSTP dword ptr [ESP + 0xf0]
    scene_004a7928:
        FLD dword ptr [EAX + 0x44]
    scene_004a792b:
        FLD ST(0)
    scene_004a792d:
        FMULP ST(3), ST(0)
    scene_004a792f:
        FLD dword ptr [EAX + 0x50]
    scene_004a7932:
        FLD ST(0)
    scene_004a7934:
        FMULP ST(3), ST(0)
    scene_004a7936:
        FXCH ST(2)
    scene_004a7938:
        FADDP ST(3), ST(0)
    scene_004a793a:
        FLD ST(1)
    scene_004a793c:
        FLD dword ptr [EAX + 0x5c]
    scene_004a793f:
        FLD ST(0)
    scene_004a7941:
        FMUL dword ptr [EDX + 0x8]
    scene_004a7944:
        FADDP ST(5), ST(0)
    scene_004a7946:
        FLD ST(3)
    scene_004a7948:
        FXCH ST(5)
    scene_004a794a:
        FSTP dword ptr [ESP + 0xd0]
    scene_004a7951:
        FLD ST(2)
    scene_004a7953:
        FMUL dword ptr [EDX + 0xc]
    scene_004a7956:
        FXCH ST(5)
    scene_004a7958:
        FMUL dword ptr [EDX + 0x10]
    scene_004a795b:
        FADDP ST(5), ST(0)
    scene_004a795d:
        FLD ST(0)
    scene_004a795f:
        FMUL dword ptr [EDX + 0x14]
    scene_004a7962:
        FADDP ST(5), ST(0)
    scene_004a7964:
        FLD ST(2)
    scene_004a7966:
        FXCH ST(5)
    scene_004a7968:
        FSTP dword ptr [ESP + 0xdc]
    scene_004a796f:
        FXCH ST(2)
    scene_004a7971:
        FMUL st(0), ST(6)
    scene_004a7973:
        FXCH ST(4)
    scene_004a7975:
        FMUL dword ptr [EDX + 0x18]
    scene_004a7978:
        FLD dword ptr [EDX + 0x1c]
    scene_004a797b:
        FMUL ST(2), ST(0)
    scene_004a797d:
        FXCH ST(2)
    scene_004a797f:
        FADDP ST(1), ST(0)
    scene_004a7981:
        FLD ST(2)
    scene_004a7983:
        FMUL st(0), ST(6)
    scene_004a7985:
        FADDP ST(1), ST(0)
    scene_004a7987:
        FSTP dword ptr [ESP + 0xe8]
    scene_004a798e:
        FXCH ST(3)
    scene_004a7990:
        FADD dword ptr [EAX + 0x68]
    scene_004a7993:
        FXCH ST(2)
    scene_004a7995:
        FMUL dword ptr [EDX + 0x28]
    scene_004a7998:
        FADDP ST(2), ST(0)
    scene_004a799a:
        FMUL dword ptr [EDX + 0x2c]
    scene_004a799d:
        FADDP ST(1), ST(0)
    scene_004a799f:
        FSTP dword ptr [ESP + 0xf4]
    scene_004a79a6:
        FLD dword ptr [EAX + 0x48]
    scene_004a79a9:
        FLD dword ptr [EAX + 0x54]
    scene_004a79ac:
        FMUL ST(2), ST(0)
    scene_004a79ae:
        FLD dword ptr [EDX]
    scene_004a79b0:
        FMUL st(0), ST(2)
    scene_004a79b2:
        FLD dword ptr [EDX + 0x4]
    scene_004a79b5:
        FMUL st(0), ST(2)
    scene_004a79b7:
        FADDP ST(1), ST(0)
    scene_004a79b9:
        FLD dword ptr [EAX + 0x60]
    scene_004a79bc:
        FMUL ST(5), ST(0)
    scene_004a79be:
        FLD dword ptr [EDX + 0x8]
    scene_004a79c1:
        FMUL st(0), ST(1)
    scene_004a79c3:
        FADDP ST(2), ST(0)
    scene_004a79c5:
        FXCH ST(1)
    scene_004a79c7:
        FSTP dword ptr [ESP + 0xd4]
    scene_004a79ce:
        FLD dword ptr [EDX + 0xc]
    scene_004a79d1:
        FMUL st(0), ST(3)
    scene_004a79d3:
        FLD dword ptr [EDX + 0x10]
    scene_004a79d6:
        FMUL st(0), ST(3)
    scene_004a79d8:
        FADDP ST(1), ST(0)
    scene_004a79da:
        FLD dword ptr [EDX + 0x14]
    scene_004a79dd:
        FMUL st(0), ST(2)
    scene_004a79df:
        FADDP ST(1), ST(0)
    scene_004a79e1:
        FSTP dword ptr [ESP + 0xe0]
    scene_004a79e8:
        FLD dword ptr [EDX + 0x18]
    scene_004a79eb:
        FMUL st(0), ST(3)
    scene_004a79ed:
        FADDP ST(4), ST(0)
    scene_004a79ef:
        FXCH ST(4)
    scene_004a79f1:
        FADDP ST(3), ST(0)
    scene_004a79f3:
        FXCH ST(2)
    scene_004a79f5:
        FSTP dword ptr [ESP + 0xec]
    scene_004a79fc:
        FMULP ST(3), ST(0)
    scene_004a79fe:
        FXCH ST(2)
    scene_004a7a00:
        FADD dword ptr [EAX + 0x6c]
    scene_004a7a03:
        MOV EAX,dword ptr [ESP + 0xcc]
    scene_004a7a0a:
        FXCH ST(2)
    scene_004a7a0c:
        FMUL dword ptr [EDX + 0x28]
    scene_004a7a0f:
        FADDP ST(2), ST(0)
    scene_004a7a11:
        FMUL dword ptr [EDX + 0x2c]
    scene_004a7a14:
        FADDP ST(1), ST(0)
    scene_004a7a16:
        FSTP dword ptr [ESP + 0xf8]
    scene_004a7a1d:
        MOV dword ptr [EDX + 0x30],EAX
    scene_004a7a20:
        MOV EAX,dword ptr [ESP + 0xd0]
    scene_004a7a27:
        MOV dword ptr [EDX + 0x34],EAX
    scene_004a7a2a:
        MOV EAX,dword ptr [ESP + 0xd4]
    scene_004a7a31:
        MOV dword ptr [EDX + 0x38],EAX
    scene_004a7a34:
        MOV EAX,dword ptr [ESP + 0xd8]
    scene_004a7a3b:
        MOV dword ptr [EDX + 0x3c],EAX
    scene_004a7a3e:
        MOV EAX,dword ptr [ESP + 0xdc]
    scene_004a7a45:
        MOV dword ptr [EDX + 0x40],EAX
    scene_004a7a48:
        MOV EAX,dword ptr [ESP + 0xe0]
    scene_004a7a4f:
        MOV dword ptr [EDX + 0x44],EAX
    scene_004a7a52:
        MOV EAX,dword ptr [ESP + 0xe4]
    scene_004a7a59:
        MOV dword ptr [EDX + 0x48],EAX
    scene_004a7a5c:
        MOV EAX,dword ptr [ESP + 0xe8]
    scene_004a7a63:
        MOV dword ptr [EDX + 0x4c],EAX
    scene_004a7a66:
        MOV EAX,dword ptr [ESP + 0xec]
    scene_004a7a6d:
        MOV dword ptr [EDX + 0x50],EAX
    scene_004a7a70:
        MOV EAX,dword ptr [ESP + 0xf0]
    scene_004a7a77:
        MOV dword ptr [EDX + 0x54],EAX
    scene_004a7a7a:
        MOV EAX,dword ptr [ESP + 0xf4]
    scene_004a7a81:
        MOV dword ptr [EDX + 0x58],EAX
    scene_004a7a84:
        MOV EAX,dword ptr [ESP + 0xf8]
    scene_004a7a8b:
        MOV dword ptr [EDX + 0x5c],EAX
    scene_004a7a8e:
        CMP ESI,dword ptr [EBX + 0x490]
    scene_004a7a94:
        JL scene_004a788a
    scene_004a7a9a:
        XOR EDI,EDI
    scene_004a7a9c:
        MOV EAX,dword ptr [EBX + 0x4b8]
    scene_004a7aa2:
        TEST EAX,EAX
    scene_004a7aa4:
        JLE scene_004a810b
    scene_004a7aaa:
        LEA EDX,[EDI + EDI*0x4]
    scene_004a7aad:
        ADD EDX,EDX
    scene_004a7aaf:
        ADD EDX,EDX
    scene_004a7ab1:
        LEA ESI,[EDX + EDX*0x1]
    scene_004a7ab4:
        ADD ESI,ESI
    scene_004a7ab6:
        ADD ESI,ESI
    scene_004a7ab8:
        ADD ESI,ESI
    scene_004a7aba:
        SUB ESI,EDX
    scene_004a7abc:
        MOV EBP,dword ptr [EBX + 0x4bc]
    scene_004a7ac2:
        LEA EDX,[ESI + EBP*0x1]
    scene_004a7ac5:
        MOV ECX,dword ptr [EDX + 0x128]
    scene_004a7acb:
        MOV dword ptr [ESP],EDX
    scene_004a7ace:
        TEST ECX,ECX
    scene_004a7ad0:
        JZ scene_004a80fc
    scene_004a7ad6:
        MOVZX EAX,byte ptr [ESI + EBP*0x1 + 0x116]
    scene_004a7ade:
        TEST EAX,EAX
    scene_004a7ae0:
        JZ scene_004a7cd1
    scene_004a7ae6:
        MOV EDX,dword ptr [ESI + EBP*0x1 + 0x90]
    scene_004a7aed:
        LEA EAX,[EDX + EDX*0x1]
    scene_004a7af0:
        ADD EAX,EAX
    scene_004a7af2:
        SUB EAX,EDX
    scene_004a7af4:
        LEA EAX,[EDX + EAX*0x4]
    scene_004a7af7:
        LEA EDX,[EDX + EAX*0x4]
    scene_004a7afa:
        MOV EAX,dword ptr [EBX + 0x1f4]
    scene_004a7b00:
        FLD dword ptr [EAX + EDX*0x8 + 0x40]
    scene_004a7b04:
        FMUL dword ptr [ESI + EBP*0x1 + 0x14]
    scene_004a7b08:
        FLD dword ptr [EAX + EDX*0x8 + 0x4c]
    scene_004a7b0c:
        FMUL dword ptr [ESI + EBP*0x1 + 0x18]
    scene_004a7b10:
        FADDP ST(1), ST(0)
    scene_004a7b12:
        FLD dword ptr [EAX + EDX*0x8 + 0x58]
    scene_004a7b16:
        FMUL dword ptr [ESI + EBP*0x1 + 0x1c]
    scene_004a7b1a:
        FADDP ST(1), ST(0)
    scene_004a7b1c:
        FSTP dword ptr [ESP + 0x6c]
    scene_004a7b20:
        FLD dword ptr [EAX + EDX*0x8 + 0x40]
    scene_004a7b24:
        FMUL dword ptr [ESI + EBP*0x1 + 0x20]
    scene_004a7b28:
        FLD dword ptr [EAX + EDX*0x8 + 0x4c]
    scene_004a7b2c:
        FMUL dword ptr [ESI + EBP*0x1 + 0x24]
    scene_004a7b30:
        FADDP ST(1), ST(0)
    scene_004a7b32:
        FLD dword ptr [EAX + EDX*0x8 + 0x58]
    scene_004a7b36:
        FMUL dword ptr [ESI + EBP*0x1 + 0x28]
    scene_004a7b3a:
        FADDP ST(1), ST(0)
    scene_004a7b3c:
        FSTP dword ptr [ESP + 0x78]
    scene_004a7b40:
        FLD dword ptr [EAX + EDX*0x8 + 0x40]
    scene_004a7b44:
        FMUL dword ptr [ESI + EBP*0x1 + 0x2c]
    scene_004a7b48:
        FLD dword ptr [EAX + EDX*0x8 + 0x4c]
    scene_004a7b4c:
        FMUL dword ptr [ESI + EBP*0x1 + 0x30]
    scene_004a7b50:
        FADDP ST(1), ST(0)
    scene_004a7b52:
        FLD dword ptr [EAX + EDX*0x8 + 0x58]
    scene_004a7b56:
        FMUL dword ptr [ESI + EBP*0x1 + 0x34]
    scene_004a7b5a:
        FADDP ST(1), ST(0)
    scene_004a7b5c:
        FSTP dword ptr [ESP + 0x84]
    scene_004a7b63:
        FLD dword ptr [EAX + EDX*0x8 + 0x40]
    scene_004a7b67:
        FMUL dword ptr [ESI + EBP*0x1 + 0x38]
    scene_004a7b6b:
        FADD dword ptr [EAX + EDX*0x8 + 0x64]
    scene_004a7b6f:
        FLD dword ptr [EAX + EDX*0x8 + 0x4c]
    scene_004a7b73:
        FMUL dword ptr [ESI + EBP*0x1 + 0x3c]
    scene_004a7b77:
        FADDP ST(1), ST(0)
    scene_004a7b79:
        FLD dword ptr [EAX + EDX*0x8 + 0x58]
    scene_004a7b7d:
        FMUL dword ptr [ESI + EBP*0x1 + 0x40]
    scene_004a7b81:
        FADDP ST(1), ST(0)
    scene_004a7b83:
        FSTP dword ptr [ESP + 0x90]
    scene_004a7b8a:
        FLD dword ptr [EAX + EDX*0x8 + 0x44]
    scene_004a7b8e:
        FMUL dword ptr [ESI + EBP*0x1 + 0x14]
    scene_004a7b92:
        FLD dword ptr [EAX + EDX*0x8 + 0x50]
    scene_004a7b96:
        FMUL dword ptr [ESI + EBP*0x1 + 0x18]
    scene_004a7b9a:
        FADDP ST(1), ST(0)
    scene_004a7b9c:
        FLD dword ptr [EAX + EDX*0x8 + 0x5c]
    scene_004a7ba0:
        FMUL dword ptr [ESI + EBP*0x1 + 0x1c]
    scene_004a7ba4:
        FADDP ST(1), ST(0)
    scene_004a7ba6:
        FSTP dword ptr [ESP + 0x70]
    scene_004a7baa:
        FLD dword ptr [EAX + EDX*0x8 + 0x44]
    scene_004a7bae:
        FMUL dword ptr [ESI + EBP*0x1 + 0x20]
    scene_004a7bb2:
        FLD dword ptr [EAX + EDX*0x8 + 0x50]
    scene_004a7bb6:
        FMUL dword ptr [ESI + EBP*0x1 + 0x24]
    scene_004a7bba:
        FADDP ST(1), ST(0)
    scene_004a7bbc:
        FLD dword ptr [EAX + EDX*0x8 + 0x5c]
    scene_004a7bc0:
        FMUL dword ptr [ESI + EBP*0x1 + 0x28]
    scene_004a7bc4:
        FADDP ST(1), ST(0)
    scene_004a7bc6:
        FSTP dword ptr [ESP + 0x7c]
    scene_004a7bca:
        FLD dword ptr [EAX + EDX*0x8 + 0x44]
    scene_004a7bce:
        FMUL dword ptr [ESI + EBP*0x1 + 0x2c]
    scene_004a7bd2:
        FLD dword ptr [EAX + EDX*0x8 + 0x50]
    scene_004a7bd6:
        FMUL dword ptr [ESI + EBP*0x1 + 0x30]
    scene_004a7bda:
        FADDP ST(1), ST(0)
    scene_004a7bdc:
        FLD dword ptr [EAX + EDX*0x8 + 0x5c]
    scene_004a7be0:
        FMUL dword ptr [ESI + EBP*0x1 + 0x34]
    scene_004a7be4:
        FADDP ST(1), ST(0)
    scene_004a7be6:
        FSTP dword ptr [ESP + 0x88]
    scene_004a7bed:
        FLD dword ptr [EAX + EDX*0x8 + 0x44]
    scene_004a7bf1:
        FMUL dword ptr [ESI + EBP*0x1 + 0x38]
    scene_004a7bf5:
        FADD dword ptr [EAX + EDX*0x8 + 0x68]
    scene_004a7bf9:
        FLD dword ptr [EAX + EDX*0x8 + 0x50]
    scene_004a7bfd:
        FMUL dword ptr [ESI + EBP*0x1 + 0x3c]
    scene_004a7c01:
        FADDP ST(1), ST(0)
    scene_004a7c03:
        FLD dword ptr [EAX + EDX*0x8 + 0x5c]
    scene_004a7c07:
        FMUL dword ptr [ESI + EBP*0x1 + 0x40]
    scene_004a7c0b:
        FADDP ST(1), ST(0)
    scene_004a7c0d:
        FSTP dword ptr [ESP + 0x94]
    scene_004a7c14:
        FLD dword ptr [EAX + EDX*0x8 + 0x48]
    scene_004a7c18:
        FMUL dword ptr [ESI + EBP*0x1 + 0x14]
    scene_004a7c1c:
        FLD dword ptr [EAX + EDX*0x8 + 0x54]
    scene_004a7c20:
        FMUL dword ptr [ESI + EBP*0x1 + 0x18]
    scene_004a7c24:
        FADDP ST(1), ST(0)
    scene_004a7c26:
        FLD dword ptr [EAX + EDX*0x8 + 0x60]
    scene_004a7c2a:
        FMUL dword ptr [ESI + EBP*0x1 + 0x1c]
    scene_004a7c2e:
        FADDP ST(1), ST(0)
    scene_004a7c30:
        FSTP dword ptr [ESP + 0x74]
    scene_004a7c34:
        FLD dword ptr [EAX + EDX*0x8 + 0x48]
    scene_004a7c38:
        FMUL dword ptr [ESI + EBP*0x1 + 0x20]
    scene_004a7c3c:
        FLD dword ptr [EAX + EDX*0x8 + 0x54]
    scene_004a7c40:
        FMUL dword ptr [ESI + EBP*0x1 + 0x24]
    scene_004a7c44:
        FADDP ST(1), ST(0)
    scene_004a7c46:
        FLD dword ptr [EAX + EDX*0x8 + 0x60]
    scene_004a7c4a:
        FMUL dword ptr [ESI + EBP*0x1 + 0x28]
    scene_004a7c4e:
        FADDP ST(1), ST(0)
    scene_004a7c50:
        FSTP dword ptr [ESP + 0x80]
    scene_004a7c57:
        FLD dword ptr [EAX + EDX*0x8 + 0x48]
    scene_004a7c5b:
        FMUL dword ptr [ESI + EBP*0x1 + 0x2c]
    scene_004a7c5f:
        FLD dword ptr [EAX + EDX*0x8 + 0x54]
    scene_004a7c63:
        FMUL dword ptr [ESI + EBP*0x1 + 0x30]
    scene_004a7c67:
        FADDP ST(1), ST(0)
    scene_004a7c69:
        FLD dword ptr [EAX + EDX*0x8 + 0x60]
    scene_004a7c6d:
        FMUL dword ptr [ESI + EBP*0x1 + 0x34]
    scene_004a7c71:
        FADDP ST(1), ST(0)
    scene_004a7c73:
        FSTP dword ptr [ESP + 0x8c]
    scene_004a7c7a:
        FLD dword ptr [EAX + EDX*0x8 + 0x48]
    scene_004a7c7e:
        FMUL dword ptr [ESI + EBP*0x1 + 0x38]
    scene_004a7c82:
        FADD dword ptr [EAX + EDX*0x8 + 0x6c]
    scene_004a7c86:
        FLD dword ptr [EAX + EDX*0x8 + 0x54]
    scene_004a7c8a:
        FMUL dword ptr [ESI + EBP*0x1 + 0x3c]
    scene_004a7c8e:
        FADDP ST(1), ST(0)
    scene_004a7c90:
        FLD dword ptr [EAX + EDX*0x8 + 0x60]
    scene_004a7c94:
        LEA EDX,[ESP + 0x6c]
    scene_004a7c98:
        FMUL dword ptr [ESI + EBP*0x1 + 0x40]
    scene_004a7c9c:
        FADDP ST(1), ST(0)
    scene_004a7c9e:
        FSTP dword ptr [ESP + 0x98]
    scene_004a7ca5:
        MOV EAX,dword ptr [ECX]
    scene_004a7ca7:
        PUSH EDX
    scene_004a7ca8:
        PUSH dword ptr [ESI + EBP*0x1 + 0x78]
    scene_004a7cac:
        CALL dword ptr [EAX + 0x24]
    scene_004a7caf:
        MOV ECX,dword ptr [ESI + EBP*0x1 + 0x128]
    scene_004a7cb6:
        MOV EAX,dword ptr [ECX]
    scene_004a7cb8:
        MOV EDX,dword ptr [ESP]
    scene_004a7cbb:
        ADD EDX,0x44
    scene_004a7cbe:
        PUSH EDX
    scene_004a7cbf:
        PUSH dword ptr [ESI + EBP*0x1 + 0x74]
    scene_004a7cc3:
        CALL dword ptr [EAX + 0x24]
    scene_004a7cc6:
        MOV EAX,dword ptr [EBX + 0x4b8]
    scene_004a7ccc:
        JMP scene_004a80fc
    scene_004a7cd1:
        MOV EDX,dword ptr [ESI + EBP*0x1 + 0x90]
    scene_004a7cd8:
        LEA EAX,[EDX + EDX*0x1]
    scene_004a7cdb:
        ADD EAX,EAX
    scene_004a7cdd:
        SUB EAX,EDX
    scene_004a7cdf:
        LEA EAX,[EDX + EAX*0x4]
    scene_004a7ce2:
        LEA EAX,[EDX + EAX*0x4]
    scene_004a7ce5:
        MOV EDX,dword ptr [EBX + 0x1f4]
    scene_004a7ceb:
        MOV ECX,dword ptr [EDX + EAX*0x8 + 0x40]
    scene_004a7cef:
        FLD dword ptr [EDX + EAX*0x8 + 0x40]
    scene_004a7cf3:
        FCHS
    scene_004a7cf5:
        MOV dword ptr [ESP + 0x12c],ECX
    scene_004a7cfc:
        MOV ECX,dword ptr [EDX + EAX*0x8 + 0x44]
    scene_004a7d00:
        FLD dword ptr [EDX + EAX*0x8 + 0x44]
    scene_004a7d04:
        FCHS
    scene_004a7d06:
        MOV dword ptr [ESP + 0x130],ECX
    scene_004a7d0d:
        MOV ECX,dword ptr [EDX + EAX*0x8 + 0x48]
    scene_004a7d11:
        FLD dword ptr [EDX + EAX*0x8 + 0x48]
    scene_004a7d15:
        FCHS
    scene_004a7d17:
        MOV dword ptr [ESP + 0x134],ECX
    scene_004a7d1e:
        MOV ECX,dword ptr [EDX + EAX*0x8 + 0x4c]
    scene_004a7d22:
        MOV dword ptr [ESP + 0x138],ECX
    scene_004a7d29:
        MOV ECX,dword ptr [EDX + EAX*0x8 + 0x50]
    scene_004a7d2d:
        MOV dword ptr [ESP + 0x13c],ECX
    scene_004a7d34:
        MOV ECX,dword ptr [EDX + EAX*0x8 + 0x54]
    scene_004a7d38:
        MOV dword ptr [ESP + 0x140],ECX
    scene_004a7d3f:
        MOV ECX,dword ptr [EDX + EAX*0x8 + 0x58]
    scene_004a7d43:
        MOV dword ptr [ESP + 0x144],ECX
    scene_004a7d4a:
        MOV ECX,dword ptr [EDX + EAX*0x8 + 0x5c]
    scene_004a7d4e:
        MOV dword ptr [ESP + 0x148],ECX
    scene_004a7d55:
        MOV ECX,dword ptr [EDX + EAX*0x8 + 0x60]
    scene_004a7d59:
        MOV dword ptr [ESP + 0x14c],ECX
    scene_004a7d60:
        MOV ECX,dword ptr [EDX + EAX*0x8 + 0x64]
    scene_004a7d64:
        MOV dword ptr [ESP + 0x150],ECX
    scene_004a7d6b:
        MOV ECX,dword ptr [EDX + EAX*0x8 + 0x68]
    scene_004a7d6f:
        MOV dword ptr [ESP + 0x154],ECX
    scene_004a7d76:
        MOV EAX,dword ptr [EDX + EAX*0x8 + 0x6c]
    scene_004a7d7a:
        LEA EDX,[ESP + 0x9c]
    scene_004a7d81:
        MOV dword ptr [ESP + 0x158],EAX
    scene_004a7d88:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x14]
    scene_004a7d8c:
        FLD dword ptr [ESI + EBP*0x1 + 0x14]
    scene_004a7d90:
        FST dword ptr [ESP + 0x4]
    scene_004a7d94:
        MOV dword ptr [ESP + 0xfc],EAX
    scene_004a7d9b:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x18]
    scene_004a7d9f:
        FLD dword ptr [ESI + EBP*0x1 + 0x18]
    scene_004a7da3:
        FXCH ST(1)
    scene_004a7da5:
        FMUL st(0), ST(4)
    scene_004a7da7:
        FXCH ST(1)
    scene_004a7da9:
        FST dword ptr [ESP + 0x8]
    scene_004a7dad:
        MOV dword ptr [ESP + 0x100],EAX
    scene_004a7db4:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x1c]
    scene_004a7db8:
        FLD dword ptr [ESI + EBP*0x1 + 0x1c]
    scene_004a7dbc:
        FST dword ptr [ESP + 0xc]
    scene_004a7dc0:
        MOV dword ptr [ESP + 0x104],EAX
    scene_004a7dc7:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x20]
    scene_004a7dcb:
        FLD dword ptr [ESI + EBP*0x1 + 0x20]
    scene_004a7dcf:
        FST dword ptr [ESP + 0x10]
    scene_004a7dd3:
        FMUL st(0), ST(6)
    scene_004a7dd5:
        MOV dword ptr [ESP + 0x108],EAX
    scene_004a7ddc:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x24]
    scene_004a7de0:
        FLD dword ptr [ESI + EBP*0x1 + 0x24]
    scene_004a7de4:
        FSTP dword ptr [ESP + 0x14]
    scene_004a7de8:
        MOV dword ptr [ESP + 0x10c],EAX
    scene_004a7def:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x28]
    scene_004a7df3:
        FLD dword ptr [ESI + EBP*0x1 + 0x28]
    scene_004a7df7:
        FSTP dword ptr [ESP + 0x18]
    scene_004a7dfb:
        MOV dword ptr [ESP + 0x110],EAX
    scene_004a7e02:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x2c]
    scene_004a7e06:
        FLD dword ptr [ESI + EBP*0x1 + 0x2c]
    scene_004a7e0a:
        FSTP dword ptr [ESP + 0x1c]
    scene_004a7e0e:
        MOV dword ptr [ESP + 0x114],EAX
    scene_004a7e15:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x30]
    scene_004a7e19:
        FLD dword ptr [ESI + EBP*0x1 + 0x30]
    scene_004a7e1d:
        FSTP dword ptr [ESP + 0x20]
    scene_004a7e21:
        MOV dword ptr [ESP + 0x118],EAX
    scene_004a7e28:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x34]
    scene_004a7e2c:
        FLD dword ptr [ESI + EBP*0x1 + 0x34]
    scene_004a7e30:
        FSTP dword ptr [ESP + 0x24]
    scene_004a7e34:
        MOV dword ptr [ESP + 0x11c],EAX
    scene_004a7e3b:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x38]
    scene_004a7e3f:
        FLD dword ptr [ESI + EBP*0x1 + 0x38]
    scene_004a7e43:
        FSTP dword ptr [ESP + 0x28]
    scene_004a7e47:
        MOV dword ptr [ESP + 0x120],EAX
    scene_004a7e4e:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x3c]
    scene_004a7e52:
        FLD dword ptr [ESI + EBP*0x1 + 0x3c]
    scene_004a7e56:
        FSTP dword ptr [ESP + 0x2c]
    scene_004a7e5a:
        MOV dword ptr [ESP + 0x124],EAX
    scene_004a7e61:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x40]
    scene_004a7e65:
        FLD dword ptr [ESI + EBP*0x1 + 0x40]
    scene_004a7e69:
        FST dword ptr [ESP + 0x30]
    scene_004a7e6d:
        MOV dword ptr [ESP + 0x128],EAX
    scene_004a7e74:
        FXCH ST(6)
    scene_004a7e76:
        FST dword ptr [ESP + 0x34]
    scene_004a7e7a:
        FXCH ST(5)
    scene_004a7e7c:
        FST dword ptr [ESP + 0x38]
    scene_004a7e80:
        FXCH ST(7)
    scene_004a7e82:
        FST dword ptr [ESP + 0x15c]
    scene_004a7e89:
        FXCH ST(5)
    scene_004a7e8b:
        FSTP dword ptr [ESP + 0x160]
    scene_004a7e92:
        FXCH ST(6)
    scene_004a7e94:
        FSTP dword ptr [ESP + 0x164]
    scene_004a7e9b:
        MOV EAX,dword ptr [ESP + 0x15c]
    scene_004a7ea2:
        MOV dword ptr [ESP + 0x12c],EAX
    scene_004a7ea9:
        MOV EAX,dword ptr [ESP + 0x160]
    scene_004a7eb0:
        MOV dword ptr [ESP + 0x130],EAX
    scene_004a7eb7:
        MOV EAX,dword ptr [ESP + 0x164]
    scene_004a7ebe:
        MOV dword ptr [ESP + 0x134],EAX
    scene_004a7ec5:
        FLD dword ptr [ESP + 0x138]
    scene_004a7ecc:
        FLD ST(0)
    scene_004a7ece:
        FMULP ST(3), ST(0)
    scene_004a7ed0:
        FXCH ST(2)
    scene_004a7ed2:
        FADDP ST(3), ST(0)
    scene_004a7ed4:
        FLD dword ptr [ESP + 0x144]
    scene_004a7edb:
        FLD ST(0)
    scene_004a7edd:
        FMUL st(0), ST(2)
    scene_004a7edf:
        FADDP ST(4), ST(0)
    scene_004a7ee1:
        FXCH ST(3)
    scene_004a7ee3:
        FSTP dword ptr [ESP + 0x9c]
    scene_004a7eea:
        FLD ST(1)
    scene_004a7eec:
        FLD ST(2)
    scene_004a7eee:
        FXCH ST(1)
    scene_004a7ef0:
        FMUL dword ptr [ESP + 0x14]
    scene_004a7ef4:
        FADDP ST(7), ST(0)
    scene_004a7ef6:
        FLD ST(3)
    scene_004a7ef8:
        FMUL dword ptr [ESP + 0x18]
    scene_004a7efc:
        FADDP ST(7), ST(0)
    scene_004a7efe:
        FXCH ST(6)
    scene_004a7f00:
        FSTP dword ptr [ESP + 0xa8]
    scene_004a7f07:
        FLD ST(2)
    scene_004a7f09:
        FXCH ST(5)
    scene_004a7f0b:
        FMULP ST(3), ST(0)
    scene_004a7f0d:
        FLD dword ptr [ESP + 0x1c]
    scene_004a7f11:
        FMUL st(0), ST(4)
    scene_004a7f13:
        FXCH ST(6)
    scene_004a7f15:
        FMUL dword ptr [ESP + 0x20]
    scene_004a7f19:
        FADDP ST(6), ST(0)
    scene_004a7f1b:
        FLD dword ptr [ESP + 0x24]
    scene_004a7f1f:
        FMUL ST(5), ST(0)
    scene_004a7f21:
        FXCH ST(5)
    scene_004a7f23:
        FADDP ST(6), ST(0)
    scene_004a7f25:
        FXCH ST(5)
    scene_004a7f27:
        FSTP dword ptr [ESP + 0xb4]
    scene_004a7f2e:
        FLD dword ptr [ESP + 0x28]
    scene_004a7f32:
        FMUL ST(3), ST(0)
    scene_004a7f34:
        FXCH ST(3)
    scene_004a7f36:
        FADD dword ptr [ESP + 0x150]
    scene_004a7f3d:
        FXCH ST(1)
    scene_004a7f3f:
        FMUL dword ptr [ESP + 0x2c]
    scene_004a7f43:
        FADDP ST(1), ST(0)
    scene_004a7f45:
        FADDP ST(1), ST(0)
    scene_004a7f47:
        FSTP dword ptr [ESP + 0xc0]
    scene_004a7f4e:
        FLD dword ptr [ESP + 0x4]
    scene_004a7f52:
        FLD dword ptr [ESP + 0x34]
    scene_004a7f56:
        FMUL ST(1), ST(0)
    scene_004a7f58:
        FLD dword ptr [ESP + 0x13c]
    scene_004a7f5f:
        FLD ST(0)
    scene_004a7f61:
        FMUL dword ptr [ESP + 0x8]
    scene_004a7f65:
        FADDP ST(3), ST(0)
    scene_004a7f67:
        FLD dword ptr [ESP + 0x148]
    scene_004a7f6e:
        FLD ST(0)
    scene_004a7f70:
        FMULP ST(7), ST(0)
    scene_004a7f72:
        FXCH ST(6)
    scene_004a7f74:
        FADDP ST(3), ST(0)
    scene_004a7f76:
        FLD ST(0)
    scene_004a7f78:
        FLD ST(1)
    scene_004a7f7a:
        FXCH ST(4)
    scene_004a7f7c:
        FSTP dword ptr [ESP + 0xa0]
    scene_004a7f83:
        FLD dword ptr [ESP + 0x10]
    scene_004a7f87:
        FMUL st(0), ST(3)
    scene_004a7f89:
        FXCH ST(1)
    scene_004a7f8b:
        FMUL dword ptr [ESP + 0x14]
    scene_004a7f8f:
        FADDP ST(1), ST(0)
    scene_004a7f91:
        FLD ST(6)
    scene_004a7f93:
        FMUL dword ptr [ESP + 0x18]
    scene_004a7f97:
        FADDP ST(1), ST(0)
    scene_004a7f99:
        FSTP dword ptr [ESP + 0xac]
    scene_004a7fa0:
        FLD dword ptr [ESP + 0x1c]
    scene_004a7fa4:
        FMUL st(0), ST(2)
    scene_004a7fa6:
        FXCH ST(2)
    scene_004a7fa8:
        FMUL st(0), ST(4)
    scene_004a7faa:
        FLD dword ptr [ESP + 0x20]
    scene_004a7fae:
        FMUL ST(4), ST(0)
    scene_004a7fb0:
        FXCH ST(4)
    scene_004a7fb2:
        FADDP ST(3), ST(0)
    scene_004a7fb4:
        FLD ST(6)
    scene_004a7fb6:
        FMUL st(0), ST(6)
    scene_004a7fb8:
        FADDP ST(3), ST(0)
    scene_004a7fba:
        FXCH ST(2)
    scene_004a7fbc:
        FSTP dword ptr [ESP + 0xb8]
    scene_004a7fc3:
        FXCH ST(1)
    scene_004a7fc5:
        FADD dword ptr [ESP + 0x154]
    scene_004a7fcc:
        FXCH ST(1)
    scene_004a7fce:
        FMUL dword ptr [ESP + 0x2c]
    scene_004a7fd2:
        FADDP ST(1), ST(0)
    scene_004a7fd4:
        FXCH ST(4)
    scene_004a7fd6:
        FMUL dword ptr [ESP + 0x30]
    scene_004a7fda:
        FADDP ST(4), ST(0)
    scene_004a7fdc:
        FXCH ST(3)
    scene_004a7fde:
        FSTP dword ptr [ESP + 0xc4]
    scene_004a7fe5:
        FLD dword ptr [ESP + 0x140]
    scene_004a7fec:
        FLD dword ptr [ESP + 0x4]
    scene_004a7ff0:
        FXCH ST(1)
    scene_004a7ff2:
        FMUL ST(4), ST(0)
    scene_004a7ff4:
        FLD dword ptr [ESP + 0x38]
    scene_004a7ff8:
        FMUL ST(2), ST(0)
    scene_004a7ffa:
        FLD dword ptr [ESP + 0x8]
    scene_004a7ffe:
        FMUL st(0), ST(2)
    scene_004a8000:
        FADDP ST(3), ST(0)
    scene_004a8002:
        FLD dword ptr [ESP + 0x14c]
    scene_004a8009:
        FMUL ST(5), ST(0)
    scene_004a800b:
        FLD dword ptr [ESP + 0xc]
    scene_004a800f:
        FMUL st(0), ST(1)
    scene_004a8011:
        FADDP ST(4), ST(0)
    scene_004a8013:
        FXCH ST(3)
    scene_004a8015:
        FSTP dword ptr [ESP + 0xa4]
    scene_004a801c:
        FLD dword ptr [ESP + 0x10]
    scene_004a8020:
        FMUL st(0), ST(1)
    scene_004a8022:
        FLD dword ptr [ESP + 0x14]
    scene_004a8026:
        FMUL st(0), ST(3)
    scene_004a8028:
        FADDP ST(1), ST(0)
    scene_004a802a:
        FLD dword ptr [ESP + 0x18]
    scene_004a802e:
        FMUL st(0), ST(4)
    scene_004a8030:
        FADDP ST(1), ST(0)
    scene_004a8032:
        FSTP dword ptr [ESP + 0xb0]
    scene_004a8039:
        FLD dword ptr [ESP + 0x1c]
    scene_004a803d:
        FMUL st(0), ST(1)
    scene_004a803f:
        FADDP ST(6), ST(0)
    scene_004a8041:
        FXCH ST(4)
    scene_004a8043:
        FADDP ST(5), ST(0)
    scene_004a8045:
        FXCH ST(4)
    scene_004a8047:
        FSTP dword ptr [ESP + 0xbc]
    scene_004a804e:
        FXCH ST(1)
    scene_004a8050:
        FMULP ST(2), ST(0)
    scene_004a8052:
        FXCH ST(1)
    scene_004a8054:
        FADD dword ptr [ESP + 0x158]
    scene_004a805b:
        FXCH ST(2)
    scene_004a805d:
        FMUL dword ptr [ESP + 0x2c]
    scene_004a8061:
        FADDP ST(2), ST(0)
    scene_004a8063:
        FMUL dword ptr [ESP + 0x30]
    scene_004a8067:
        FADDP ST(1), ST(0)
    scene_004a8069:
        FSTP dword ptr [ESP + 0xc8]
    scene_004a8070:
        MOV ECX,dword ptr [ESI + EBP*0x1 + 0x128]
    scene_004a8077:
        MOV EAX,dword ptr [ECX]
    scene_004a8079:
        PUSH EDX
    scene_004a807a:
        PUSH dword ptr [ESI + EBP*0x1 + 0x78]
    scene_004a807e:
        CALL dword ptr [EAX + 0x24]
    scene_004a8081:
        MOV EDX,dword ptr [ESI + EBP*0x1 + 0x44]
    scene_004a8085:
        MOV dword ptr [ESP + 0x3c],EDX
    scene_004a8089:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x48]
    scene_004a808d:
        LEA EDX,[ESP + 0x3c]
    scene_004a8091:
        MOV dword ptr [ESP + 0x40],EAX
    scene_004a8095:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x4c]
    scene_004a8099:
        MOV dword ptr [ESP + 0x44],EAX
    scene_004a809d:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x50]
    scene_004a80a1:
        MOV dword ptr [ESP + 0x48],EAX
    scene_004a80a5:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x54]
    scene_004a80a9:
        MOV dword ptr [ESP + 0x4c],EAX
    scene_004a80ad:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x58]
    scene_004a80b1:
        MOV dword ptr [ESP + 0x50],EAX
    scene_004a80b5:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x5c]
    scene_004a80b9:
        MOV dword ptr [ESP + 0x54],EAX
    scene_004a80bd:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x60]
    scene_004a80c1:
        MOV dword ptr [ESP + 0x58],EAX
    scene_004a80c5:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x64]
    scene_004a80c9:
        MOV dword ptr [ESP + 0x5c],EAX
    scene_004a80cd:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x68]
    scene_004a80d1:
        MOV dword ptr [ESP + 0x60],EAX
    scene_004a80d5:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x6c]
    scene_004a80d9:
        MOV dword ptr [ESP + 0x64],EAX
    scene_004a80dd:
        MOV EAX,dword ptr [ESI + EBP*0x1 + 0x70]
    scene_004a80e1:
        MOV dword ptr [ESP + 0x68],EAX
    scene_004a80e5:
        MOV ECX,dword ptr [ESI + EBP*0x1 + 0x128]
    scene_004a80ec:
        MOV EAX,dword ptr [ECX]
    scene_004a80ee:
        PUSH EDX
    scene_004a80ef:
        PUSH dword ptr [ESI + EBP*0x1 + 0x74]
    scene_004a80f3:
        CALL dword ptr [EAX + 0x24]
    scene_004a80f6:
        MOV EAX,dword ptr [EBX + 0x4b8]
    scene_004a80fc:
        ADD ESI,0x12c
    scene_004a8102:
        INC EDI
    scene_004a8103:
        CMP EDI,EAX
    scene_004a8105:
        JL scene_004a7abc
    scene_004a810b:
        TEST byte ptr [EBX + 0x250],0x1
    scene_004a8112:
        JZ scene_004a8124
    scene_004a8114:
        CALL sceneCurrentMode
    scene_004a811f:
        CMP EAX,0x1
    scene_004a8122:
        JZ scene_004a8179
    scene_004a8124:
        MOV ECX,dword ptr [EBX + 0x230]
    scene_004a812a:
        MOV EAX,dword ptr [ECX]
    scene_004a812c:
        CALL dword ptr [EAX + 0x18]
    scene_004a812f:
        XOR EDI,EDI
    scene_004a8131:
        MOV EDX,dword ptr [EBX + 0x4b8]
    scene_004a8137:
        TEST EDX,EDX
    scene_004a8139:
        JLE scene_004a8179
    scene_004a813b:
        LEA ECX,[EDI + EDI*0x4]
    scene_004a813e:
        ADD ECX,ECX
    scene_004a8140:
        ADD ECX,ECX
    scene_004a8142:
        LEA ESI,[ECX + ECX*0x1]
    scene_004a8145:
        ADD ESI,ESI
    scene_004a8147:
        ADD ESI,ESI
    scene_004a8149:
        ADD ESI,ESI
    scene_004a814b:
        SUB ESI,ECX
    scene_004a814d:
        MOV EBP,EBX
    scene_004a814f:
        MOV EBX,EAX
    scene_004a8151:
        MOV EAX,dword ptr [EBP + 0x4bc]
    scene_004a8157:
        MOV ECX,dword ptr [ESI + EAX*0x1 + 0x128]
    scene_004a815e:
        TEST ECX,ECX
    scene_004a8160:
        JZ scene_004a816e
    scene_004a8162:
        MOV EDX,dword ptr [ECX]
    scene_004a8164:
        PUSH EBX
    scene_004a8165:
        CALL dword ptr [EDX + 0x2c]
    scene_004a8168:
        MOV EDX,dword ptr [EBP + 0x4b8]
    scene_004a816e:
        ADD ESI,0x12c
    scene_004a8174:
        INC EDI
    scene_004a8175:
        CMP EDI,EDX
    scene_004a8177:
        JL scene_004a8151
    scene_004a8179:
        ADD ESP,0x168
    scene_004a817f:
        POP EBX
    scene_004a8180:
        POP EBP
    scene_004a8181:
        POP ESI
    scene_004a8182:
        POP EDI
    scene_004a8183:
        RET
