//Complete native 007a491c from output/garage_legacy_texture_native_dependencies; source only.
texture_007a491c:
    PUSH EDI
texture_007a491d:
    PUSH ESI
texture_007a491e:
    PUSH EBP
texture_007a491f:
    PUSH EBX
texture_007a4920:
    SUB ESP,0x9c
texture_007a4926:
    MOV EDI,EDX
texture_007a4928:
    MOV EBP,ECX
texture_007a492a:
    MOV EBX,dword ptr [EBP]
texture_007a492d:
    MOVSX EAX,word ptr [EBX]
texture_007a4930:
    CMP EDI,EAX
texture_007a4932:
    JNZ texture_007a4955
texture_007a4934:
    MOVSX EBX,word ptr [EBX + 0x2]
texture_007a4938:
    MOV EAX,dword ptr [ESP + 0xb0]
texture_007a493f:
    CMP EAX,EBX
texture_007a4941:
    JNZ texture_007a4955
texture_007a4943:
    MOV EAX,0x1
texture_007a4948:
    ADD ESP,0x9c
texture_007a494e:
    POP EBX
texture_007a494f:
    POP EBP
texture_007a4950:
    POP ESI
texture_007a4951:
    POP EDI
texture_007a4952:
    RET 0x8
texture_007a4955:
    MOV EBX,EDI
texture_007a4957:
    MOV EAX,dword ptr [ESP + 0xb4]
texture_007a495e:
    MOV ESI,dword ptr [EAX]
texture_007a4960:
    IMUL EBX,dword ptr [ESP + 0xb0]
texture_007a4968:
    ADD EBX,0x4
texture_007a496b:
    PUSH EBX
texture_007a496c:
    MOV ECX,dword ptr [ESP + 0xb8]
texture_007a4973:
    CALL dword ptr [ESI + 0x10]
texture_007a4976:
    MOV ESI,EAX
texture_007a4978:
    TEST ESI,ESI
texture_007a497a:
    JZ texture_007a4f4a
texture_007a4980:
    MOV word ptr [ESI],DI
texture_007a4983:
    MOV EDX,dword ptr [ESP + 0xb0]
texture_007a498a:
    LEA ECX,[ESI + 0x4]
texture_007a498d:
    MOV word ptr [ESI + 0x2],DX
texture_007a4991:
    MOV EBX,dword ptr [EBP]
texture_007a4994:
    LEA EAX,[EBX + 0x4]
texture_007a4997:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b64f0]
    MOV [EDX],EAX
    POP EDX
texture_007a499c:
    TEST EDX,EDX
texture_007a499e:
    MOV dword ptr [ESP + 0x60],ECX
texture_007a49a2:
    MOV ECX,0x0
texture_007a49a7:
    JLE texture_007a4f3e
texture_007a49ad:
    MOV dword ptr [ESP + 0x5c],ECX
texture_007a49b1:
    MOV dword ptr [ESP + 0x64],EAX
texture_007a49b5:
    MOV dword ptr [ESP + 0x68],ESI
texture_007a49b9:
    MOV dword ptr [ESP + 0x6c],EBP
texture_007a49bd:
    MOV dword ptr [ESP + 0x70],EDI
texture_007a49c1:
    MOV EBP,dword ptr [ESP + 0xb0]
texture_007a49c8:
    JMP texture_007a49d0
texture_007a49ca:
    MOV EAX,dword ptr [ESP + 0x6c]
texture_007a49ce:
    MOV EBX,dword ptr [EAX]
texture_007a49d0:
    MOVSX ESI,word ptr [EBX + 0x2]
texture_007a49d4:
    SHL ESI,0x8
texture_007a49d7:
    MOV EDI,dword ptr [ESP + 0x5c]
texture_007a49db:
    IMUL EDI,ESI
texture_007a49de:
    MOV EAX,EDI
texture_007a49e0:
    CDQ
texture_007a49e1:
    ADD ESI,EDI
texture_007a49e3:
    IDIV EBP
texture_007a49e5:
    MOV ECX,EAX
texture_007a49e7:
    MOV EAX,ESI
texture_007a49e9:
    CDQ
texture_007a49ea:
    IDIV EBP
texture_007a49ec:
    MOV EDX,ECX
texture_007a49ee:
    SAR EDX,0x8
texture_007a49f1:
    MOV dword ptr [ESP + 0x50],EDX
texture_007a49f5:
    MOV EDI,EAX
texture_007a49f7:
    SAR EDI,0x8
texture_007a49fa:
    MOV dword ptr [ESP + 0x4c],EDI
texture_007a49fe:
    CMP EDX,EDI
texture_007a4a00:
    JNZ texture_007a4a1c
texture_007a4a02:
    XOR EDX,EDX
texture_007a4a04:
    XOR EDI,EDI
texture_007a4a06:
    XOR ESI,ESI
texture_007a4a08:
    MOV dword ptr [ESP + 0x40],EDX
texture_007a4a0c:
    XOR EDX,EDX
texture_007a4a0e:
    MOV dword ptr [ESP + 0x3c],EDI
texture_007a4a12:
    MOV dword ptr [ESP + 0x44],EDX
texture_007a4a16:
    MOV EDX,EAX
texture_007a4a18:
    SUB EDX,ECX
texture_007a4a1a:
    JMP texture_007a4a3d
texture_007a4a1c:
    MOVZX ESI,CL
texture_007a4a1f:
    NEG ESI
texture_007a4a21:
    ADD ESI,0x100
texture_007a4a27:
    MOV dword ptr [ESP + 0x44],ESI
texture_007a4a2b:
    MOV EDX,EDI
texture_007a4a2d:
    SUB EDX,dword ptr [ESP + 0x50]
texture_007a4a31:
    DEC EDX
texture_007a4a32:
    MOV dword ptr [ESP + 0x40],EDX
texture_007a4a36:
    MOV dword ptr [ESP + 0x3c],EDX
texture_007a4a3a:
    MOVZX EDX,AL
texture_007a4a3d:
    XOR EDI,EDI
texture_007a4a3f:
    MOV dword ptr [ESP + 0x34],EDI
texture_007a4a43:
    MOV EDI,dword ptr [ESP + 0x70]
texture_007a4a47:
    TEST EDI,EDI
texture_007a4a49:
    JLE texture_007a4ee1
texture_007a4a4f:
    MOV EDI,EAX
texture_007a4a51:
    SUB EDI,ECX
texture_007a4a53:
    MOV dword ptr [ESP + 0x30],EDI
texture_007a4a57:
    MOV EDI,ESI
texture_007a4a59:
    SHL EDI,0x8
texture_007a4a5c:
    MOV dword ptr [ESP + 0x74],EDI
texture_007a4a60:
    MOV EDI,EDX
texture_007a4a62:
    SHL EDI,0x8
texture_007a4a65:
    MOV dword ptr [ESP + 0x2c],EDI
texture_007a4a69:
    MOV dword ptr [ESP + 0x38],EDX
texture_007a4a6d:
    MOV dword ptr [ESP + 0x48],ESI
texture_007a4a71:
    MOV dword ptr [ESP + 0x54],EAX
texture_007a4a75:
    MOV dword ptr [ESP + 0x58],ECX
texture_007a4a79:
    JMP texture_007a4a81
texture_007a4a7b:
    MOV EAX,dword ptr [ESP + 0x6c]
texture_007a4a7f:
    MOV EBX,dword ptr [EAX]
texture_007a4a81:
    MOVSX EAX,word ptr [EBX]
texture_007a4a84:
    MOV ECX,EAX
texture_007a4a86:
    SHL ECX,0x8
texture_007a4a89:
    MOV dword ptr [ESP + 0x28],EAX
texture_007a4a8d:
    MOV ESI,dword ptr [ESP + 0x34]
texture_007a4a91:
    IMUL ESI,ECX
texture_007a4a94:
    MOV EAX,ESI
texture_007a4a96:
    MOV EBP,dword ptr [ESP + 0x70]
texture_007a4a9a:
    CDQ
texture_007a4a9b:
    ADD ECX,ESI
texture_007a4a9d:
    IDIV EBP
texture_007a4a9f:
    MOV EBX,EAX
texture_007a4aa1:
    MOV EAX,ECX
texture_007a4aa3:
    MOV dword ptr [ESP + 0x24],EBX
texture_007a4aa7:
    MOV ESI,EBX
texture_007a4aa9:
    SAR ESI,0x8
texture_007a4aac:
    CDQ
texture_007a4aad:
    IDIV EBP
texture_007a4aaf:
    MOV EDI,EAX
texture_007a4ab1:
    SAR EDI,0x8
texture_007a4ab4:
    MOV dword ptr [ESP + 0x20],EAX
texture_007a4ab8:
    MOV ECX,EAX
texture_007a4aba:
    SUB ECX,EBX
texture_007a4abc:
    MOV dword ptr [ESP + 0x1c],EDI
texture_007a4ac0:
    CMP ESI,EDI
texture_007a4ac2:
    JNZ texture_007a4ade
texture_007a4ac4:
    XOR EDX,EDX
texture_007a4ac6:
    XOR EBP,EBP
texture_007a4ac8:
    XOR EBX,EBX
texture_007a4aca:
    MOV dword ptr [ESP + 0x14],EBP
texture_007a4ace:
    XOR EBP,EBP
texture_007a4ad0:
    MOV dword ptr [ESP + 0x18],EBX
texture_007a4ad4:
    MOV dword ptr [ESP + 0x10],ECX
texture_007a4ad8:
    MOV dword ptr [ESP + 0xc],ECX
texture_007a4adc:
    JMP texture_007a4b08
texture_007a4ade:
    MOV EBP,EBX
texture_007a4ae0:
    AND EBP,0xff
texture_007a4ae6:
    NEG EBP
texture_007a4ae8:
    ADD EBP,0x100
texture_007a4aee:
    MOV EDX,EDI
texture_007a4af0:
    MOV dword ptr [ESP + 0x18],EBP
texture_007a4af4:
    SUB EDX,ESI
texture_007a4af6:
    DEC EDX
texture_007a4af7:
    MOV dword ptr [ESP + 0x14],EDX
texture_007a4afb:
    MOV EBX,EAX
texture_007a4afd:
    MOVZX EBX,BL
texture_007a4b00:
    MOV dword ptr [ESP + 0x10],EBX
texture_007a4b04:
    MOV dword ptr [ESP + 0xc],EBX
texture_007a4b08:
    XOR EAX,EAX
texture_007a4b0a:
    MOV EBX,dword ptr [ESP + 0x48]
texture_007a4b0e:
    TEST EBX,EBX
texture_007a4b10:
    JZ texture_007a4c2f
texture_007a4b16:
    TEST EBP,EBP
texture_007a4b18:
    JZ texture_007a4b38
texture_007a4b1a:
    MOV EBX,dword ptr [ESP + 0x64]
texture_007a4b1e:
    LEA EBX,[EBX + ESI*0x1]
texture_007a4b21:
    MOV EDI,dword ptr [ESP + 0x50]
texture_007a4b25:
    MOV EAX,EBP
texture_007a4b27:
    IMUL EDI,dword ptr [ESP + 0x28]
texture_007a4b2c:
    MOVZX EBX,byte ptr [EDI + EBX*0x1]
texture_007a4b30:
    IMUL EAX,dword ptr [ESP + 0x48]
texture_007a4b35:
    IMUL EAX,EBX
texture_007a4b38:
    TEST EDX,EDX
texture_007a4b3a:
    JZ texture_007a4c01
texture_007a4b40:
    MOV EDI,dword ptr [ESP + 0x64]
texture_007a4b44:
    LEA EBX,[EDI + ESI*0x1]
texture_007a4b47:
    MOV EDI,dword ptr [ESP + 0x50]
texture_007a4b4b:
    IMUL EDI,dword ptr [ESP + 0x28]
texture_007a4b50:
    LEA EBX,[EBX + EDI*0x1 + 0x1]
texture_007a4b54:
    TEST EDX,EDX
texture_007a4b56:
    MOV dword ptr [ESP + 0x90],EBX
texture_007a4b5d:
    MOV EBX,0x0
texture_007a4b62:
    JLE texture_007a4c01
texture_007a4b68:
    CMP EDX,0x6
texture_007a4b6b:
    JL texture_007a4bd8
texture_007a4b6d:
    LEA EDI,[EDX + -0x6]
texture_007a4b70:
    MOV dword ptr [ESP + 0x8c],EDI
texture_007a4b77:
    MOV dword ptr [ESP],EBP
texture_007a4b7a:
    MOV EBP,dword ptr [ESP + 0x90]
texture_007a4b81:
    MOV dword ptr [ESP + 0x4],ECX
texture_007a4b85:
    MOV ECX,EDI
texture_007a4b87:
    MOV dword ptr [ESP + 0x8],ESI
texture_007a4b8b:
    MOV ESI,dword ptr [ESP + 0x74]
texture_007a4b8f:
    MOVZX EDI,byte ptr [EBP]
texture_007a4b93:
    IMUL EDI,ESI
texture_007a4b96:
    ADD EAX,EDI
texture_007a4b98:
    MOVZX EDI,byte ptr [EBP + 0x1]
texture_007a4b9c:
    IMUL EDI,ESI
texture_007a4b9f:
    ADD EAX,EDI
texture_007a4ba1:
    MOVZX EDI,byte ptr [EBP + 0x2]
texture_007a4ba5:
    IMUL EDI,ESI
texture_007a4ba8:
    ADD EAX,EDI
texture_007a4baa:
    MOVZX EDI,byte ptr [EBP + 0x3]
texture_007a4bae:
    IMUL EDI,ESI
texture_007a4bb1:
    ADD EAX,EDI
texture_007a4bb3:
    MOVZX EDI,byte ptr [EBP + 0x4]
texture_007a4bb7:
    IMUL EDI,ESI
texture_007a4bba:
    ADD EAX,EDI
texture_007a4bbc:
    ADD EBP,0x5
texture_007a4bbf:
    ADD EBX,0x5
texture_007a4bc2:
    CMP EBX,ECX
texture_007a4bc4:
    JLE texture_007a4b8f
texture_007a4bc6:
    MOV dword ptr [ESP + 0x90],EBP
texture_007a4bcd:
    MOV EBP,dword ptr [ESP]
texture_007a4bd0:
    MOV ECX,dword ptr [ESP + 0x4]
texture_007a4bd4:
    MOV ESI,dword ptr [ESP + 0x8]
texture_007a4bd8:
    MOV dword ptr [ESP + 0x4],ECX
texture_007a4bdc:
    MOV EDI,dword ptr [ESP + 0x90]
texture_007a4be3:
    MOV dword ptr [ESP + 0x8],ESI
texture_007a4be7:
    MOV ESI,dword ptr [ESP + 0x74]
texture_007a4beb:
    MOVZX ECX,byte ptr [EDI]
texture_007a4bee:
    IMUL ECX,ESI
texture_007a4bf1:
    ADD EAX,ECX
texture_007a4bf3:
    INC EBX
texture_007a4bf4:
    INC EDI
texture_007a4bf5:
    CMP EBX,EDX
texture_007a4bf7:
    JL texture_007a4beb
texture_007a4bf9:
    MOV ECX,dword ptr [ESP + 0x4]
texture_007a4bfd:
    MOV ESI,dword ptr [ESP + 0x8]
texture_007a4c01:
    MOV EBX,dword ptr [ESP + 0x10]
texture_007a4c05:
    TEST EBX,EBX
texture_007a4c07:
    JZ texture_007a4c2f
texture_007a4c09:
    MOV EBX,dword ptr [ESP + 0x64]
texture_007a4c0d:
    MOV EDI,dword ptr [ESP + 0x1c]
texture_007a4c11:
    LEA EDI,[EBX + EDI*0x1]
texture_007a4c14:
    MOV EBX,dword ptr [ESP + 0x50]
texture_007a4c18:
    IMUL EBX,dword ptr [ESP + 0x28]
texture_007a4c1d:
    MOVZX EBX,byte ptr [EBX + EDI*0x1]
texture_007a4c21:
    MOV EDI,dword ptr [ESP + 0x48]
texture_007a4c25:
    IMUL EDI,dword ptr [ESP + 0x10]
texture_007a4c2a:
    IMUL EDI,EBX
texture_007a4c2d:
    ADD EAX,EDI
texture_007a4c2f:
    MOV EBX,dword ptr [ESP + 0x40]
texture_007a4c33:
    TEST EBX,EBX
texture_007a4c35:
    JZ texture_007a4da3
texture_007a4c3b:
    XOR EBX,EBX
texture_007a4c3d:
    MOV EDI,dword ptr [ESP + 0x40]
texture_007a4c41:
    TEST EDI,EDI
texture_007a4c43:
    MOV dword ptr [ESP + 0x78],EBX
texture_007a4c47:
    JLE texture_007a4da3
texture_007a4c4d:
    MOV dword ptr [ESP + 0x98],EAX
texture_007a4c54:
    MOV EBX,dword ptr [ESP + 0x64]
texture_007a4c58:
    LEA EAX,[EBX + ESI*0x1]
texture_007a4c5b:
    MOV EDI,dword ptr [ESP + 0x28]
texture_007a4c5f:
    ADD EAX,EDI
texture_007a4c61:
    MOV dword ptr [ESP + 0x94],EAX
texture_007a4c68:
    MOV EAX,dword ptr [ESP + 0x1c]
texture_007a4c6c:
    LEA EBX,[EBX + EAX*0x1]
texture_007a4c6f:
    ADD EBX,EDI
texture_007a4c71:
    MOV EDI,dword ptr [ESP + 0x50]
texture_007a4c75:
    MOV EAX,dword ptr [ESP + 0x98]
texture_007a4c7c:
    MOV dword ptr [ESP + 0x88],EBX
texture_007a4c83:
    MOV EBX,EBP
texture_007a4c85:
    SHL EBX,0x8
texture_007a4c88:
    MOV dword ptr [ESP + 0x84],EBX
texture_007a4c8f:
    LEA EBX,[EDX + -0x6]
texture_007a4c92:
    MOV dword ptr [ESP + 0x8c],EBX
texture_007a4c99:
    MOV EBX,dword ptr [ESP + 0x10]
texture_007a4c9d:
    SHL EBX,0x8
texture_007a4ca0:
    MOV dword ptr [ESP + 0x80],EBX
texture_007a4ca7:
    MOV EBX,dword ptr [ESP + 0x78]
texture_007a4cab:
    LEA EBX,[EBX + EDI*0x1]
texture_007a4cae:
    MOV EDI,dword ptr [ESP + 0x78]
texture_007a4cb2:
    MOV dword ptr [ESP + 0x90],EBX
texture_007a4cb9:
    MOV dword ptr [ESP],EBP
texture_007a4cbc:
    MOV dword ptr [ESP + 0x4],ECX
texture_007a4cc0:
    MOV EBP,EBX
texture_007a4cc2:
    MOV dword ptr [ESP + 0x8],ESI
texture_007a4cc6:
    MOV ESI,dword ptr [ESP + 0x94]
texture_007a4ccd:
    MOV ECX,dword ptr [ESP]
texture_007a4cd0:
    TEST ECX,ECX
texture_007a4cd2:
    JZ texture_007a4ce9
texture_007a4cd4:
    MOV ECX,dword ptr [ESP + 0x28]
texture_007a4cd8:
    IMUL ECX,EBP
texture_007a4cdb:
    MOVZX EBX,byte ptr [ECX + ESI*0x1]
texture_007a4cdf:
    IMUL EBX,dword ptr [ESP + 0x84]
texture_007a4ce7:
    ADD EAX,EBX
texture_007a4ce9:
    TEST EDX,EDX
texture_007a4ceb:
    JZ texture_007a4d66
texture_007a4ced:
    MOV ECX,dword ptr [ESP + 0x28]
texture_007a4cf1:
    IMUL ECX,EBP
texture_007a4cf4:
    LEA EBX,[ESI + ECX*0x1 + 0x1]
texture_007a4cf8:
    XOR ECX,ECX
texture_007a4cfa:
    TEST EDX,EDX
texture_007a4cfc:
    JLE texture_007a4d66
texture_007a4cfe:
    CMP EDX,0x6
texture_007a4d01:
    JL texture_007a4d50
texture_007a4d03:
    MOV dword ptr [ESP + 0x78],EDI
texture_007a4d07:
    MOV dword ptr [ESP + 0x7c],EDX
texture_007a4d0b:
    MOV EDX,dword ptr [ESP + 0x8c]
texture_007a4d12:
    MOVZX EDI,byte ptr [EBX]
texture_007a4d15:
    SHL EDI,0x10
texture_007a4d18:
    ADD EAX,EDI
texture_007a4d1a:
    MOVZX EDI,byte ptr [EBX + 0x1]
texture_007a4d1e:
    SHL EDI,0x10
texture_007a4d21:
    ADD EAX,EDI
texture_007a4d23:
    MOVZX EDI,byte ptr [EBX + 0x2]
texture_007a4d27:
    SHL EDI,0x10
texture_007a4d2a:
    ADD EAX,EDI
texture_007a4d2c:
    MOVZX EDI,byte ptr [EBX + 0x3]
texture_007a4d30:
    SHL EDI,0x10
texture_007a4d33:
    ADD EAX,EDI
texture_007a4d35:
    MOVZX EDI,byte ptr [EBX + 0x4]
texture_007a4d39:
    SHL EDI,0x10
texture_007a4d3c:
    ADD EAX,EDI
texture_007a4d3e:
    ADD EBX,0x5
texture_007a4d41:
    ADD ECX,0x5
texture_007a4d44:
    CMP ECX,EDX
texture_007a4d46:
    JLE texture_007a4d12
texture_007a4d48:
    MOV EDI,dword ptr [ESP + 0x78]
texture_007a4d4c:
    MOV EDX,dword ptr [ESP + 0x7c]
texture_007a4d50:
    MOV dword ptr [ESP + 0x78],EDI
texture_007a4d54:
    MOVZX EDI,byte ptr [EBX]
texture_007a4d57:
    SHL EDI,0x10
texture_007a4d5a:
    ADD EAX,EDI
texture_007a4d5c:
    INC ECX
texture_007a4d5d:
    INC EBX
texture_007a4d5e:
    CMP ECX,EDX
texture_007a4d60:
    JL texture_007a4d54
texture_007a4d62:
    MOV EDI,dword ptr [ESP + 0x78]
texture_007a4d66:
    MOV ECX,dword ptr [ESP + 0x10]
texture_007a4d6a:
    TEST ECX,ECX
texture_007a4d6c:
    JZ texture_007a4d8a
texture_007a4d6e:
    MOV ECX,dword ptr [ESP + 0x28]
texture_007a4d72:
    IMUL ECX,EBP
texture_007a4d75:
    MOV EBX,dword ptr [ESP + 0x88]
texture_007a4d7c:
    MOVZX ECX,byte ptr [ECX + EBX*0x1]
texture_007a4d80:
    IMUL ECX,dword ptr [ESP + 0x80]
texture_007a4d88:
    ADD EAX,ECX
texture_007a4d8a:
    INC EBP
texture_007a4d8b:
    INC EDI
texture_007a4d8c:
    MOV ECX,dword ptr [ESP + 0x40]
texture_007a4d90:
    CMP EDI,ECX
texture_007a4d92:
    JL texture_007a4ccd
texture_007a4d98:
    MOV EBP,dword ptr [ESP]
texture_007a4d9b:
    MOV ECX,dword ptr [ESP + 0x4]
texture_007a4d9f:
    MOV ESI,dword ptr [ESP + 0x8]
texture_007a4da3:
    MOV EBX,dword ptr [ESP + 0x38]
texture_007a4da7:
    TEST EBX,EBX
texture_007a4da9:
    JZ texture_007a4e73
texture_007a4daf:
    TEST EBP,EBP
texture_007a4db1:
    JZ texture_007a4dd1
texture_007a4db3:
    IMUL EBP,dword ptr [ESP + 0x38]
texture_007a4db8:
    MOV EDI,dword ptr [ESP + 0x64]
texture_007a4dbc:
    LEA EBX,[EDI + ESI*0x1]
texture_007a4dbf:
    MOV EDI,dword ptr [ESP + 0x28]
texture_007a4dc3:
    IMUL EDI,dword ptr [ESP + 0x4c]
texture_007a4dc8:
    MOVZX EBX,byte ptr [EDI + EBX*0x1]
texture_007a4dcc:
    IMUL EBP,EBX
texture_007a4dcf:
    ADD EAX,EBP
texture_007a4dd1:
    TEST EDX,EDX
texture_007a4dd3:
    JZ texture_007a4e48
texture_007a4dd5:
    ADD ESI,dword ptr [ESP + 0x64]
texture_007a4dd9:
    MOV EBX,dword ptr [ESP + 0x28]
texture_007a4ddd:
    IMUL EBX,dword ptr [ESP + 0x4c]
texture_007a4de2:
    LEA ESI,[ESI + EBX*0x1 + 0x1]
texture_007a4de6:
    XOR EBP,EBP
texture_007a4de8:
    TEST EDX,EDX
texture_007a4dea:
    JLE texture_007a4e48
texture_007a4dec:
    CMP EDX,0x6
texture_007a4def:
    JL texture_007a4e36
texture_007a4df1:
    LEA EBX,[EDX + -0x6]
texture_007a4df4:
    MOV dword ptr [ESP + 0x4],ECX
texture_007a4df8:
    MOV ECX,dword ptr [ESP + 0x2c]
texture_007a4dfc:
    MOVZX EDI,byte ptr [ESI]
texture_007a4dff:
    IMUL EDI,ECX
texture_007a4e02:
    ADD EAX,EDI
texture_007a4e04:
    MOVZX EDI,byte ptr [ESI + 0x1]
texture_007a4e08:
    IMUL EDI,ECX
texture_007a4e0b:
    ADD EAX,EDI
texture_007a4e0d:
    MOVZX EDI,byte ptr [ESI + 0x2]
texture_007a4e11:
    IMUL EDI,ECX
texture_007a4e14:
    ADD EAX,EDI
texture_007a4e16:
    MOVZX EDI,byte ptr [ESI + 0x3]
texture_007a4e1a:
    IMUL EDI,ECX
texture_007a4e1d:
    ADD EAX,EDI
texture_007a4e1f:
    MOVZX EDI,byte ptr [ESI + 0x4]
texture_007a4e23:
    IMUL EDI,ECX
texture_007a4e26:
    ADD EAX,EDI
texture_007a4e28:
    ADD ESI,0x5
texture_007a4e2b:
    ADD EBP,0x5
texture_007a4e2e:
    CMP EBP,EBX
texture_007a4e30:
    JLE texture_007a4dfc
texture_007a4e32:
    MOV ECX,dword ptr [ESP + 0x4]
texture_007a4e36:
    MOV EDI,dword ptr [ESP + 0x2c]
texture_007a4e3a:
    MOVZX EBX,byte ptr [ESI]
texture_007a4e3d:
    IMUL EBX,EDI
texture_007a4e40:
    ADD EAX,EBX
texture_007a4e42:
    INC EBP
texture_007a4e43:
    INC ESI
texture_007a4e44:
    CMP EBP,EDX
texture_007a4e46:
    JL texture_007a4e3a
texture_007a4e48:
    MOV EDX,dword ptr [ESP + 0x10]
texture_007a4e4c:
    TEST EDX,EDX
texture_007a4e4e:
    JZ texture_007a4e73
texture_007a4e50:
    MOV EBX,dword ptr [ESP + 0x1c]
texture_007a4e54:
    MOV EDX,dword ptr [ESP + 0x28]
texture_007a4e58:
    MOV ESI,dword ptr [ESP + 0x10]
texture_007a4e5c:
    IMUL EDX,dword ptr [ESP + 0x4c]
texture_007a4e61:
    ADD EBX,dword ptr [ESP + 0x64]
texture_007a4e65:
    IMUL ESI,dword ptr [ESP + 0x38]
texture_007a4e6a:
    MOVZX EBP,byte ptr [EDX + EBX*0x1]
texture_007a4e6e:
    IMUL ESI,EBP
texture_007a4e71:
    ADD EAX,ESI
texture_007a4e73:
    IMUL ECX,dword ptr [ESP + 0x30]
texture_007a4e78:
    XOR EDX,EDX
texture_007a4e7a:
    DIV ECX
texture_007a4e7c:
    MOV ECX,dword ptr [ESP + 0x60]
texture_007a4e80:
    MOV byte ptr [ECX],AL
texture_007a4e82:
    MOV EBX,dword ptr [ESP + 0x34]
texture_007a4e86:
    INC EBX
texture_007a4e87:
    MOV dword ptr [ESP + 0x34],EBX
texture_007a4e8b:
    INC ECX
texture_007a4e8c:
    MOV EBP,dword ptr [ESP + 0x70]
texture_007a4e90:
    MOV dword ptr [ESP + 0x60],ECX
texture_007a4e94:
    CMP EBX,EBP
texture_007a4e96:
    JL texture_007a4a7b
texture_007a4e9c:
    MOV EBX,dword ptr [ESP + 0x18]
texture_007a4ea0:
    MOV ESI,dword ptr [ESP + 0x24]
texture_007a4ea4:
    MOV EDX,dword ptr [ESP + 0x38]
texture_007a4ea8:
    MOV EAX,dword ptr [ESP + 0x54]
texture_007a4eac:
    MOV ECX,dword ptr [ESP + 0x58]
texture_007a4eb0:
    MOV EBP,dword ptr [ESP + 0xb0]
texture_007a4eb7:
    MOV EDI,dword ptr [ESP + 0xc]
texture_007a4ebb:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b650c]
    MOV dword ptr [EDX],EDI
    POP EDX
texture_007a4ec1:
    MOV EDI,dword ptr [ESP + 0x14]
texture_007a4ec5:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6510]
    MOV dword ptr [EDX],EDI
    POP EDX
texture_007a4ecb:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6514]
    MOV dword ptr [EDX],EBX
    POP EDX
texture_007a4ed1:
    MOV EBX,dword ptr [ESP + 0x20]
texture_007a4ed5:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6518]
    MOV dword ptr [EDX],EBX
    POP EDX
texture_007a4edb:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b651c]
    MOV dword ptr [EDX],ESI
    POP EDX
texture_007a4ee1:
    MOV EBX,dword ptr [ESP + 0x5c]
texture_007a4ee5:
    INC EBX
texture_007a4ee6:
    CMP EBX,EBP
texture_007a4ee8:
    MOV dword ptr [ESP + 0x5c],EBX
texture_007a4eec:
    JL texture_007a49ca
texture_007a4ef2:
    MOV EBX,dword ptr [ESP + 0x44]
texture_007a4ef6:
    MOV ESI,dword ptr [ESP + 0x68]
texture_007a4efa:
    MOV EBP,dword ptr [ESP + 0x6c]
texture_007a4efe:
    PUSH ECX
    MOV ECX,dword ptr [textureGlobal009b64f4]
    MOV dword ptr [ECX],EDX
    POP ECX
texture_007a4f04:
    MOV EDX,dword ptr [ESP + 0x3c]
texture_007a4f08:
    PUSH ECX
    MOV ECX,dword ptr [textureGlobal009b64f8]
    MOV dword ptr [ECX],EDX
    POP ECX
texture_007a4f0e:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b64fc]
    MOV dword ptr [EDX],EBX
    POP EDX
texture_007a4f14:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6500]
    MOV [EDX],EAX
    POP EDX
texture_007a4f19:
    MOV EBX,dword ptr [ESP + 0x60]
texture_007a4f1d:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6504]
    MOV dword ptr [EDX],ECX
    POP EDX
texture_007a4f23:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6508]
    MOV dword ptr [EDX],EBX
    POP EDX
texture_007a4f29:
    MOV dword ptr [EBP],ESI
texture_007a4f2c:
    MOV EAX,0x1
texture_007a4f31:
    ADD ESP,0x9c
texture_007a4f37:
    POP EBX
texture_007a4f38:
    POP EBP
texture_007a4f39:
    POP ESI
texture_007a4f3a:
    POP EDI
texture_007a4f3b:
    RET 0x8
texture_007a4f3e:
    MOV EDX,dword ptr [ESP + 0x60]
texture_007a4f42:
    PUSH ECX
    MOV ECX,dword ptr [textureGlobal009b6508]
    MOV dword ptr [ECX],EDX
    POP ECX
texture_007a4f48:
    JMP texture_007a4f29
texture_007a4f4a:
    XOR EAX,EAX
texture_007a4f4c:
    ADD ESP,0x9c
texture_007a4f52:
    POP EBX
texture_007a4f53:
    POP EBP
texture_007a4f54:
    POP ESI
texture_007a4f55:
    POP EDI
texture_007a4f56:
    RET 0x8
