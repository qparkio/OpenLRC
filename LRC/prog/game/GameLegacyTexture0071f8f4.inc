//Complete native 0071f8f4 from output/garage_legacy_texture_decoder_and_string; source only.
texture_0071f8f4:
    PUSH EDI
texture_0071f8f5:
    PUSH ESI
texture_0071f8f6:
    PUSH EBP
texture_0071f8f7:
    PUSH EBX
texture_0071f8f8:
    SUB ESP,0x54
texture_0071f8fb:
    MOV ESI,EDX
texture_0071f8fd:
    MOV EDI,ECX
texture_0071f8ff:
    MOV EBX,dword ptr [ESP + 0x68]
texture_0071f903:
    MOV EBP,dword ptr [ESP + 0x6c]
texture_0071f907:
    CMP EBX,0x8
texture_0071f90a:
    JL texture_0071fbab
texture_0071f910:
    CMP EBX,0x7fff
texture_0071f916:
    JG texture_0071fbab
texture_0071f91c:
    XOR EAX,EAX
texture_0071f91e:
    TEST EBP,EBP
texture_0071f920:
    MOV dword ptr [ESP + 0x40],EAX
texture_0071f924:
    JLE texture_0071fdc2
texture_0071f92a:
    MOV dword ptr [ESP + 0x30],EBP
texture_0071f92e:
    MOV EBP,EAX
texture_0071f930:
    MOV dword ptr [ESP + 0x50],ESI
texture_0071f934:
    MOV dword ptr [ESP + 0x2c],EDI
texture_0071f938:
    PUSH 0x4
texture_0071f93a:
    MOV ECX,dword ptr [ESP + 0x30]
texture_0071f93e:
    LEA EDX,[ESP + 0x18]
texture_0071f942:
    CALL textureFileRead
texture_0071f947:
    CMP EAX,0x4
texture_0071f94a:
    JNZ texture_0071fe80
texture_0071f950:
    MOVZX ECX,byte ptr [ESP + 0x14]
texture_0071f955:
    CMP ECX,0x2
texture_0071f958:
    JZ texture_0071f970
texture_0071f95a:
    MOV dword ptr [ESP + 0x4c],ECX
texture_0071f95e:
    MOV ESI,dword ptr [ESP + 0x50]
texture_0071f962:
    MOV EDI,dword ptr [ESP + 0x2c]
texture_0071f966:
    MOV dword ptr [ESP + 0x40],EBP
texture_0071f96a:
    MOV EBP,dword ptr [ESP + 0x30]
texture_0071f96e:
    JMP texture_0071f992
texture_0071f970:
    MOVZX EDX,byte ptr [ESP + 0x15]
texture_0071f975:
    CMP EDX,0x2
texture_0071f978:
    JZ texture_0071fac9
texture_0071f97e:
    MOV dword ptr [ESP + 0x4c],ECX
texture_0071f982:
    MOV ESI,dword ptr [ESP + 0x50]
texture_0071f986:
    MOV EDI,dword ptr [ESP + 0x2c]
texture_0071f98a:
    MOV dword ptr [ESP + 0x40],EBP
texture_0071f98e:
    MOV EBP,dword ptr [ESP + 0x30]
texture_0071f992:
    LEA EAX,[ESI + 0x4]
texture_0071f995:
    MOV dword ptr [ESP + 0x44],EAX
texture_0071f999:
    LEA EAX,[ESI + 0x8]
texture_0071f99c:
    MOV dword ptr [ESP + 0x48],EAX
texture_0071f9a0:
    MOVZX EAX,byte ptr [ESP + 0x17]
texture_0071f9a5:
    TEST EAX,EAX
texture_0071f9a7:
    JZ texture_0071f9fc
texture_0071f9a9:
    FLD qword ptr [textureConstant00905cb0]
texture_0071f9af:
    ADD EAX,0xffffff78
texture_0071f9b4:
    FSTP qword ptr [ESP]
texture_0071f9b7:
    MOV dword ptr [ESP + 0x8],EAX
texture_0071f9bb:
    CALL textureLdexp
texture_0071f9c0:
    MOV EAX,dword ptr [ESP + 0x4c]
texture_0071f9c4:
    MOV dword ptr [ESP + 0x1c],EAX
texture_0071f9c8:
    FILD dword ptr [ESP + 0x1c]
texture_0071f9cc:
    FMUL st(0), ST(1)
texture_0071f9ce:
    FSTP dword ptr [ESI]
texture_0071f9d0:
    MOVZX EAX,byte ptr [ESP + 0x15]
texture_0071f9d5:
    MOV dword ptr [ESP + 0x24],EAX
texture_0071f9d9:
    FILD dword ptr [ESP + 0x24]
texture_0071f9dd:
    FMUL st(0), ST(1)
texture_0071f9df:
    MOV EAX,dword ptr [ESP + 0x44]
texture_0071f9e3:
    FSTP dword ptr [EAX]
texture_0071f9e5:
    MOVZX EAX,byte ptr [ESP + 0x16]
texture_0071f9ea:
    MOV dword ptr [ESP + 0x24],EAX
texture_0071f9ee:
    MOV EAX,dword ptr [ESP + 0x48]
texture_0071f9f2:
    FILD dword ptr [ESP + 0x24]
texture_0071f9f6:
    FMULP ST(1), ST(0)
texture_0071f9f8:
    FSTP dword ptr [EAX]
texture_0071f9fa:
    JMP texture_0071fa0c
texture_0071f9fc:
    XOR EDX,EDX
texture_0071f9fe:
    MOV EAX,dword ptr [ESP + 0x48]
texture_0071fa02:
    MOV dword ptr [EAX],EDX
texture_0071fa04:
    MOV EAX,dword ptr [ESP + 0x44]
texture_0071fa08:
    MOV dword ptr [EAX],EDX
texture_0071fa0a:
    MOV dword ptr [ESI],EDX
texture_0071fa0c:
    ADD ESI,0xc
texture_0071fa0f:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_0071fa15:
    MOV EAX,dword ptr [ECX]
texture_0071fa17:
    MOV EDX,dword ptr [ESP + 0x40]
texture_0071fa1b:
    PUSH EDX
texture_0071fa1c:
    CALL dword ptr [EAX + 0x24]
texture_0071fa1f:
    IMUL EBP,EBX
texture_0071fa22:
    LEA EAX,[EBP + -0x1]
texture_0071fa25:
    ADD EBP,-0x2
texture_0071fa28:
    TEST EAX,EAX
texture_0071fa2a:
    JLE texture_0071fabd
texture_0071fa30:
    MOV dword ptr [ESP + 0x2c],EDI
texture_0071fa34:
    PUSH 0x4
texture_0071fa36:
    MOV ECX,dword ptr [ESP + 0x30]
texture_0071fa3a:
    LEA EDX,[ESP + 0x10]
texture_0071fa3e:
    CALL textureFileRead
texture_0071fa43:
    CMP EAX,0x4
texture_0071fa46:
    JNZ texture_0071fc54
texture_0071fa4c:
    LEA EDI,[ESI + 0x4]
texture_0071fa4f:
    LEA EBX,[ESI + 0x8]
texture_0071fa52:
    MOVZX EAX,byte ptr [ESP + 0xf]
texture_0071fa57:
    TEST EAX,EAX
texture_0071fa59:
    JZ texture_0071faa7
texture_0071fa5b:
    FLD qword ptr [textureConstant00905cb0]
texture_0071fa61:
    ADD EAX,0xffffff78
texture_0071fa66:
    FSTP qword ptr [ESP]
texture_0071fa69:
    MOV dword ptr [ESP + 0x8],EAX
texture_0071fa6d:
    CALL textureLdexp
texture_0071fa72:
    MOVZX EAX,byte ptr [ESP + 0xc]
texture_0071fa77:
    MOV dword ptr [ESP + 0x24],EAX
texture_0071fa7b:
    FILD dword ptr [ESP + 0x24]
texture_0071fa7f:
    FMUL st(0), ST(1)
texture_0071fa81:
    FSTP dword ptr [ESI]
texture_0071fa83:
    MOVZX EDX,byte ptr [ESP + 0xd]
texture_0071fa88:
    MOV dword ptr [ESP + 0x24],EDX
texture_0071fa8c:
    FILD dword ptr [ESP + 0x24]
texture_0071fa90:
    FMUL st(0), ST(1)
texture_0071fa92:
    FSTP dword ptr [EDI]
texture_0071fa94:
    MOVZX ECX,byte ptr [ESP + 0xe]
texture_0071fa99:
    MOV dword ptr [ESP + 0x24],ECX
texture_0071fa9d:
    FILD dword ptr [ESP + 0x24]
texture_0071faa1:
    FMULP ST(1), ST(0)
texture_0071faa3:
    FSTP dword ptr [EBX]
texture_0071faa5:
    JMP texture_0071faaf
texture_0071faa7:
    XOR EAX,EAX
texture_0071faa9:
    MOV dword ptr [EBX],EAX
texture_0071faab:
    MOV dword ptr [EDI],EAX
texture_0071faad:
    MOV dword ptr [ESI],EAX
texture_0071faaf:
    ADD ESI,0xc
texture_0071fab2:
    MOV EAX,EBP
texture_0071fab4:
    DEC EBP
texture_0071fab5:
    TEST EAX,EAX
texture_0071fab7:
    JG texture_0071fa34
texture_0071fabd:
    XOR EAX,EAX
texture_0071fabf:
    ADD ESP,0x54
texture_0071fac2:
    POP EBX
texture_0071fac3:
    POP EBP
texture_0071fac4:
    POP ESI
texture_0071fac5:
    POP EDI
texture_0071fac6:
    RET 0x8
texture_0071fac9:
    MOVZX ESI,byte ptr [ESP + 0x16]
texture_0071face:
    TEST ESI,0x80
texture_0071fad4:
    JNZ texture_0071fe67
texture_0071fada:
    SHL ESI,0x8
texture_0071fadd:
    MOVZX EDX,byte ptr [ESP + 0x17]
texture_0071fae2:
    OR ESI,EDX
texture_0071fae4:
    CMP ESI,EBX
texture_0071fae6:
    JNZ texture_0071fe46
texture_0071faec:
    TEST EBP,EBP
texture_0071faee:
    JZ texture_0071fe1c
texture_0071faf4:
    MOV EDI,EBP
texture_0071faf6:
    XOR ECX,ECX
texture_0071faf8:
    LEA ESI,[EBP + EBX*0x1]
texture_0071fafc:
    MOV dword ptr [ESP + 0x40],EBP
texture_0071fb00:
    CMP EDI,ESI
texture_0071fb02:
    JNC texture_0071fca9
texture_0071fb08:
    MOV dword ptr [ESP + 0x4c],ECX
texture_0071fb0c:
    PUSH 0x2
texture_0071fb0e:
    MOV ECX,dword ptr [ESP + 0x30]
texture_0071fb12:
    LEA EDX,[ESP + 0x1c]
texture_0071fb16:
    CALL textureFileRead
texture_0071fb1b:
    CMP EAX,0x2
texture_0071fb1e:
    JNZ texture_0071fdfd
texture_0071fb24:
    MOVZX EBP,byte ptr [ESP + 0x18]
texture_0071fb29:
    CMP EBP,0x80
texture_0071fb2f:
    JLE texture_0071fb63
texture_0071fb31:
    MOV ECX,EBP
texture_0071fb33:
    ADD ECX,-0x80
texture_0071fb36:
    JZ texture_0071fc63
texture_0071fb3c:
    MOV EAX,ESI
texture_0071fb3e:
    SUB EAX,EDI
texture_0071fb40:
    CMP ECX,EAX
texture_0071fb42:
    JG texture_0071fc63
texture_0071fb48:
    ADD EBP,0xffffff7f
texture_0071fb4e:
    TEST ECX,ECX
texture_0071fb50:
    JLE texture_0071fb0c
texture_0071fb52:
    MOVZX EAX,byte ptr [ESP + 0x19]
texture_0071fb57:
    MOV ECX,EBP
texture_0071fb59:
    DEC EBP
texture_0071fb5a:
    MOV byte ptr [EDI],AL
texture_0071fb5c:
    INC EDI
texture_0071fb5d:
    TEST ECX,ECX
texture_0071fb5f:
    JG texture_0071fb52
texture_0071fb61:
    JMP texture_0071fb9e
texture_0071fb63:
    TEST EBP,EBP
texture_0071fb65:
    JZ texture_0071fdde
texture_0071fb6b:
    MOV EAX,ESI
texture_0071fb6d:
    SUB EAX,EDI
texture_0071fb6f:
    CMP EBP,EAX
texture_0071fb71:
    JG texture_0071fdde
texture_0071fb77:
    MOVZX EAX,byte ptr [ESP + 0x19]
texture_0071fb7c:
    LEA EBX,[EBP + -0x1]
texture_0071fb7f:
    MOV byte ptr [EDI],AL
texture_0071fb81:
    INC EDI
texture_0071fb82:
    TEST EBX,EBX
texture_0071fb84:
    JLE texture_0071fb9e
texture_0071fb86:
    PUSH EBX
texture_0071fb87:
    MOV ECX,dword ptr [ESP + 0x30]
texture_0071fb8b:
    MOV EDX,EDI
texture_0071fb8d:
    CALL textureFileRead
texture_0071fb92:
    CMP EAX,EBX
texture_0071fb94:
    JNZ texture_0071fc82
texture_0071fb9a:
    LEA EDI,[EDI + EBP*0x1 + -0x1]
texture_0071fb9e:
    CMP EDI,ESI
texture_0071fba0:
    JC texture_0071fb0c
texture_0071fba6:
    JMP texture_0071fca1
texture_0071fbab:
    IMUL EBP,EBX
texture_0071fbae:
    LEA EBX,[EBP + -0x1]
texture_0071fbb1:
    TEST EBP,EBP
texture_0071fbb3:
    JLE texture_0071fc48
texture_0071fbb9:
    MOV dword ptr [ESP + 0x2c],EDI
texture_0071fbbd:
    PUSH 0x4
texture_0071fbbf:
    MOV ECX,dword ptr [ESP + 0x30]
texture_0071fbc3:
    LEA EDX,[ESP + 0x14]
texture_0071fbc7:
    CALL textureFileRead
texture_0071fbcc:
    CMP EAX,0x4
texture_0071fbcf:
    JNZ texture_0071fea1
texture_0071fbd5:
    LEA EDI,[ESI + 0x4]
texture_0071fbd8:
    LEA EBP,[ESI + 0x8]
texture_0071fbdb:
    MOVZX EAX,byte ptr [ESP + 0x13]
texture_0071fbe0:
    TEST EAX,EAX
texture_0071fbe2:
    JZ texture_0071fc31
texture_0071fbe4:
    FLD qword ptr [textureConstant00905cb0]
texture_0071fbea:
    ADD EAX,0xffffff78
texture_0071fbef:
    FSTP qword ptr [ESP]
texture_0071fbf2:
    MOV dword ptr [ESP + 0x8],EAX
texture_0071fbf6:
    CALL textureLdexp
texture_0071fbfb:
    MOVZX EAX,byte ptr [ESP + 0x10]
texture_0071fc00:
    MOV dword ptr [ESP + 0x24],EAX
texture_0071fc04:
    FILD dword ptr [ESP + 0x24]
texture_0071fc08:
    FMUL st(0), ST(1)
texture_0071fc0a:
    FSTP dword ptr [ESI]
texture_0071fc0c:
    MOVZX EDX,byte ptr [ESP + 0x11]
texture_0071fc11:
    MOV dword ptr [ESP + 0x24],EDX
texture_0071fc15:
    FILD dword ptr [ESP + 0x24]
texture_0071fc19:
    FMUL st(0), ST(1)
texture_0071fc1b:
    FSTP dword ptr [EDI]
texture_0071fc1d:
    MOVZX ECX,byte ptr [ESP + 0x12]
texture_0071fc22:
    MOV dword ptr [ESP + 0x24],ECX
texture_0071fc26:
    FILD dword ptr [ESP + 0x24]
texture_0071fc2a:
    FMULP ST(1), ST(0)
texture_0071fc2c:
    FSTP dword ptr [EBP]
texture_0071fc2f:
    JMP texture_0071fc3a
texture_0071fc31:
    XOR EAX,EAX
texture_0071fc33:
    MOV dword ptr [EBP],EAX
texture_0071fc36:
    MOV dword ptr [EDI],EAX
texture_0071fc38:
    MOV dword ptr [ESI],EAX
texture_0071fc3a:
    ADD ESI,0xc
texture_0071fc3d:
    MOV EAX,EBX
texture_0071fc3f:
    DEC EBX
texture_0071fc40:
    TEST EAX,EAX
texture_0071fc42:
    JG texture_0071fbbd
texture_0071fc48:
    XOR EAX,EAX
texture_0071fc4a:
    ADD ESP,0x54
texture_0071fc4d:
    POP EBX
texture_0071fc4e:
    POP EBP
texture_0071fc4f:
    POP ESI
texture_0071fc50:
    POP EDI
texture_0071fc51:
    RET 0x8
texture_0071fc54:
    MOV EAX,0xffffffff
texture_0071fc59:
    ADD ESP,0x54
texture_0071fc5c:
    POP EBX
texture_0071fc5d:
    POP EBP
texture_0071fc5e:
    POP ESI
texture_0071fc5f:
    POP EDI
texture_0071fc60:
    RET 0x8
texture_0071fc63:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_0071fc69:
    MOV EDX,dword ptr [ECX]
texture_0071fc6b:
    MOV EAX,dword ptr [ESP + 0x40]
texture_0071fc6f:
    PUSH EAX
texture_0071fc70:
    CALL dword ptr [EDX + 0x24]
texture_0071fc73:
    MOV EAX,0xffffffff
texture_0071fc78:
    ADD ESP,0x54
texture_0071fc7b:
    POP EBX
texture_0071fc7c:
    POP EBP
texture_0071fc7d:
    POP ESI
texture_0071fc7e:
    POP EDI
texture_0071fc7f:
    RET 0x8
texture_0071fc82:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_0071fc88:
    MOV EDX,dword ptr [ECX]
texture_0071fc8a:
    MOV EAX,dword ptr [ESP + 0x40]
texture_0071fc8e:
    PUSH EAX
texture_0071fc8f:
    CALL dword ptr [EDX + 0x24]
texture_0071fc92:
    MOV EAX,0xffffffff
texture_0071fc97:
    ADD ESP,0x54
texture_0071fc9a:
    POP EBX
texture_0071fc9b:
    POP EBP
texture_0071fc9c:
    POP ESI
texture_0071fc9d:
    POP EDI
texture_0071fc9e:
    RET 0x8
texture_0071fca1:
    MOV ECX,dword ptr [ESP + 0x4c]
texture_0071fca5:
    MOV EBX,dword ptr [ESP + 0x68]
texture_0071fca9:
    ADD ESI,EBX
texture_0071fcab:
    INC ECX
texture_0071fcac:
    CMP ECX,0x4
texture_0071fcaf:
    JL texture_0071fb00
texture_0071fcb5:
    MOV EBP,dword ptr [ESP + 0x40]
texture_0071fcb9:
    XOR ESI,ESI
texture_0071fcbb:
    TEST EBX,EBX
texture_0071fcbd:
    JLE texture_0071fdad
texture_0071fcc3:
    XOR EDI,EDI
texture_0071fcc5:
    LEA ECX,[EBX + EBP*0x1]
texture_0071fcc8:
    LEA EDX,[EBX + EBX*0x1]
texture_0071fccb:
    FLD qword ptr [textureConstant00905cb0]
texture_0071fcd1:
    ADD EDX,EBP
texture_0071fcd3:
    LEA EAX,[EBX + EBX*0x1]
texture_0071fcd6:
    ADD EAX,EBX
texture_0071fcd8:
    ADD EAX,EBP
texture_0071fcda:
    MOV dword ptr [ESP + 0x34],EAX
texture_0071fcde:
    MOV dword ptr [ESP + 0x38],EDX
texture_0071fce2:
    MOV dword ptr [ESP + 0x3c],ECX
texture_0071fce6:
    MOV dword ptr [ESP + 0x40],EBP
texture_0071fcea:
    FSTP ST(0)
texture_0071fcec:
    MOV EBP,dword ptr [ESP + 0x50]
texture_0071fcf0:
    MOV EDI,dword ptr [ESP + 0x40]
texture_0071fcf4:
    MOVZX EDX,byte ptr [EDI + ESI*0x1]
texture_0071fcf8:
    MOV ECX,dword ptr [ESP + 0x3c]
texture_0071fcfc:
    MOV dword ptr [ESP + 0x44],EDX
texture_0071fd00:
    MOV EAX,dword ptr [ESP + 0x38]
texture_0071fd04:
    MOV byte ptr [ESP + 0x14],DL
texture_0071fd08:
    MOVZX EBX,byte ptr [ECX + ESI*0x1]
texture_0071fd0c:
    LEA EDX,[EBP + 0x4]
texture_0071fd0f:
    MOV byte ptr [ESP + 0x15],BL
texture_0071fd13:
    MOVZX EAX,byte ptr [EAX + ESI*0x1]
texture_0071fd17:
    LEA EBX,[EBP + 0x8]
texture_0071fd1a:
    MOV byte ptr [ESP + 0x16],AL
texture_0071fd1e:
    MOV EAX,dword ptr [ESP + 0x34]
texture_0071fd22:
    MOVZX EAX,byte ptr [EAX + ESI*0x1]
texture_0071fd26:
    MOV dword ptr [ESP + 0x48],EAX
texture_0071fd2a:
    TEST EAX,EAX
texture_0071fd2c:
    MOV byte ptr [ESP + 0x17],AL
texture_0071fd30:
    MOV dword ptr [ESP + 0x4c],EDX
texture_0071fd34:
    JZ texture_0071fd86
texture_0071fd36:
    FLD qword ptr [textureConstant00905cb0]
texture_0071fd3c:
    ADD EAX,0xffffff78
texture_0071fd41:
    FSTP qword ptr [ESP]
texture_0071fd44:
    MOV dword ptr [ESP + 0x8],EAX
texture_0071fd48:
    CALL textureLdexp
texture_0071fd4d:
    MOV EAX,dword ptr [ESP + 0x44]
texture_0071fd51:
    MOV ECX,dword ptr [ESP + 0x4c]
texture_0071fd55:
    MOV dword ptr [ESP + 0x24],EAX
texture_0071fd59:
    FILD dword ptr [ESP + 0x24]
texture_0071fd5d:
    FMUL st(0), ST(1)
texture_0071fd5f:
    FSTP dword ptr [EBP]
texture_0071fd62:
    MOVZX EDX,byte ptr [ESP + 0x15]
texture_0071fd67:
    MOV dword ptr [ESP + 0x24],EDX
texture_0071fd6b:
    FILD dword ptr [ESP + 0x24]
texture_0071fd6f:
    FMUL st(0), ST(1)
texture_0071fd71:
    FSTP dword ptr [ECX]
texture_0071fd73:
    MOVZX EDI,byte ptr [ESP + 0x16]
texture_0071fd78:
    MOV dword ptr [ESP + 0x24],EDI
texture_0071fd7c:
    FILD dword ptr [ESP + 0x24]
texture_0071fd80:
    FMULP ST(1), ST(0)
texture_0071fd82:
    FSTP dword ptr [EBX]
texture_0071fd84:
    JMP texture_0071fd91
texture_0071fd86:
    XOR EAX,EAX
texture_0071fd88:
    MOV dword ptr [EBX],EAX
texture_0071fd8a:
    MOV EBX,EDX
texture_0071fd8c:
    MOV dword ptr [EBX],EAX
texture_0071fd8e:
    MOV dword ptr [EBP],EAX
texture_0071fd91:
    ADD EBP,0xc
texture_0071fd94:
    INC ESI
texture_0071fd95:
    MOV EAX,dword ptr [ESP + 0x68]
texture_0071fd99:
    CMP ESI,EAX
texture_0071fd9b:
    JL texture_0071fcf0
texture_0071fda1:
    MOV dword ptr [ESP + 0x50],EBP
texture_0071fda5:
    MOV EBP,dword ptr [ESP + 0x40]
texture_0071fda9:
    MOV EBX,dword ptr [ESP + 0x68]
texture_0071fdad:
    MOV EDX,dword ptr [ESP + 0x30]
texture_0071fdb1:
    DEC EDX
texture_0071fdb2:
    TEST EDX,EDX
texture_0071fdb4:
    MOV dword ptr [ESP + 0x30],EDX
texture_0071fdb8:
    JG texture_0071f938
texture_0071fdbe:
    MOV dword ptr [ESP + 0x40],EBP
texture_0071fdc2:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_0071fdc8:
    MOV EDX,dword ptr [ECX]
texture_0071fdca:
    MOV EAX,dword ptr [ESP + 0x40]
texture_0071fdce:
    PUSH EAX
texture_0071fdcf:
    CALL dword ptr [EDX + 0x24]
texture_0071fdd2:
    XOR EAX,EAX
texture_0071fdd4:
    ADD ESP,0x54
texture_0071fdd7:
    POP EBX
texture_0071fdd8:
    POP EBP
texture_0071fdd9:
    POP ESI
texture_0071fdda:
    POP EDI
texture_0071fddb:
    RET 0x8
texture_0071fdde:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_0071fde4:
    MOV EDX,dword ptr [ECX]
texture_0071fde6:
    MOV EAX,dword ptr [ESP + 0x40]
texture_0071fdea:
    PUSH EAX
texture_0071fdeb:
    CALL dword ptr [EDX + 0x24]
texture_0071fdee:
    MOV EAX,0xffffffff
texture_0071fdf3:
    ADD ESP,0x54
texture_0071fdf6:
    POP EBX
texture_0071fdf7:
    POP EBP
texture_0071fdf8:
    POP ESI
texture_0071fdf9:
    POP EDI
texture_0071fdfa:
    RET 0x8
texture_0071fdfd:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_0071fe03:
    MOV EDX,dword ptr [ECX]
texture_0071fe05:
    MOV EAX,dword ptr [ESP + 0x40]
texture_0071fe09:
    PUSH EAX
texture_0071fe0a:
    CALL dword ptr [EDX + 0x24]
texture_0071fe0d:
    MOV EAX,0xffffffff
texture_0071fe12:
    ADD ESP,0x54
texture_0071fe15:
    POP EBX
texture_0071fe16:
    POP EBP
texture_0071fe17:
    POP ESI
texture_0071fe18:
    POP EDI
texture_0071fe19:
    RET 0x8
texture_0071fe1c:
    LEA EAX,[EBX + EBX*0x1]
texture_0071fe1f:
    ADD EAX,EAX
texture_0071fe21:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_0071fe27:
    MOV EDX,dword ptr [ECX]
texture_0071fe29:
    PUSH EAX
texture_0071fe2a:
    CALL dword ptr [EDX + 0x10]
texture_0071fe2d:
    MOV EBP,EAX
texture_0071fe2f:
    TEST EBP,EBP
texture_0071fe31:
    JNZ texture_0071faf4
texture_0071fe37:
    MOV EAX,0xffffffff
texture_0071fe3c:
    ADD ESP,0x54
texture_0071fe3f:
    POP EBX
texture_0071fe40:
    POP EBP
texture_0071fe41:
    POP ESI
texture_0071fe42:
    POP EDI
texture_0071fe43:
    RET 0x8
texture_0071fe46:
    MOV dword ptr [ESP + 0x40],EBP
texture_0071fe4a:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_0071fe50:
    MOV EDX,dword ptr [ECX]
texture_0071fe52:
    MOV EAX,EBP
texture_0071fe54:
    PUSH EAX
texture_0071fe55:
    CALL dword ptr [EDX + 0x24]
texture_0071fe58:
    MOV EAX,0xffffffff
texture_0071fe5d:
    ADD ESP,0x54
texture_0071fe60:
    POP EBX
texture_0071fe61:
    POP EBP
texture_0071fe62:
    POP ESI
texture_0071fe63:
    POP EDI
texture_0071fe64:
    RET 0x8
texture_0071fe67:
    MOV dword ptr [ESP + 0x4c],ECX
texture_0071fe6b:
    MOV ESI,dword ptr [ESP + 0x50]
texture_0071fe6f:
    MOV EDI,dword ptr [ESP + 0x2c]
texture_0071fe73:
    MOV dword ptr [ESP + 0x40],EBP
texture_0071fe77:
    MOV EBP,dword ptr [ESP + 0x30]
texture_0071fe7b:
    JMP texture_0071f992
texture_0071fe80:
    MOV dword ptr [ESP + 0x40],EBP
texture_0071fe84:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_0071fe8a:
    MOV EDX,dword ptr [ECX]
texture_0071fe8c:
    MOV EAX,EBP
texture_0071fe8e:
    PUSH EAX
texture_0071fe8f:
    CALL dword ptr [EDX + 0x24]
texture_0071fe92:
    MOV EAX,0xffffffff
texture_0071fe97:
    ADD ESP,0x54
texture_0071fe9a:
    POP EBX
texture_0071fe9b:
    POP EBP
texture_0071fe9c:
    POP ESI
texture_0071fe9d:
    POP EDI
texture_0071fe9e:
    RET 0x8
texture_0071fea1:
    MOV EAX,0xffffffff
texture_0071fea6:
    ADD ESP,0x54
texture_0071fea9:
    POP EBX
texture_0071feaa:
    POP EBP
texture_0071feab:
    POP ESI
texture_0071feac:
    POP EDI
texture_0071fead:
    RET 0x8
