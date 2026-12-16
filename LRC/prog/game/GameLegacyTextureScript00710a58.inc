//Native 00710a58 from output/garage_legacy_material_texture_factories; complete source body and original ownership.
    PUSH EAX
    MOV EAX,offset script_00711537
    MOV dword ptr [scriptCatchEntry00710a58],EAX
    POP EAX
script_00710a58:
    PUSH EBP
script_00710a59:
    MOV EBP,ESP
script_00710a5b:
    PUSH -0x1
script_00710a5d:
    PUSH offset lrcTextureScriptHandler00710a58
script_00710a62:
    MOV EAX,FS:[0x0]
script_00710a68:
    PUSH EAX
script_00710a69:
    MOV dword ptr FS:[0x0],ESP
script_00710a70:
    ADD ESP,0xfffffd80
script_00710a76:
    MOV dword ptr [EBP + -0x10],ESP
script_00710a79:
    MOV dword ptr [EBP + -0x30],EDI
script_00710a7c:
    MOV dword ptr [EBP + -0x2c],ESI
script_00710a7f:
    MOV dword ptr [EBP + -0x28],EBX
script_00710a82:
    MOV dword ptr [EBP + -0x1c],EDX
script_00710a85:
    MOV dword ptr [EBP + -0x18],ECX
script_00710a88:
    LEA EAX,[EBP - 0xa8]
script_00710a8e:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b6a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_00710a94:
    MOV dword ptr [EBP - 0x12c],EAX
script_00710a9a:
    MOV EAX,0x0
script_00710a9f:
    MOV dword ptr [EBP - 0xa0],EAX
script_00710aa5:
    MOV dword ptr [EBP - 0xa4],EAX
script_00710aab:
    MOV dword ptr [EBP - 0xa8],EAX
script_00710ab1:
    MOV dword ptr [EBP - 0x9c],EDX
script_00710ab7:
    MOV dword ptr [EBP + -0x4],0x0
script_00710abe:
    MOV EAX,ECX
script_00710ac0:
    TEST EAX,EAX
script_00710ac2:
    JZ script_00710b40
script_00710ac8:
    MOV EDI,EAX
script_00710aca:
    XOR EAX,EAX
script_00710acc:
    MOV DH,byte ptr [EDI]
script_00710ace:
    MOV ECX,EDI
script_00710ad0:
    TEST DH,DH
script_00710ad2:
    JZ script_00710adc
script_00710ad4:
    INC ECX
script_00710ad5:
    INC EAX
script_00710ad6:
    MOV DL,byte ptr [ECX]
script_00710ad8:
    TEST DL,DL
script_00710ada:
    JNZ script_00710ad4
script_00710adc:
    MOV ESI,EAX
script_00710ade:
    INC ESI
script_00710adf:
    CMP ESI,dword ptr [EBP - 0xa8]
script_00710ae5:
    JG script_00710af5
script_00710ae7:
    MOV dword ptr [EBP - 0xa4],ESI
script_00710aed:
    MOV EBX,dword ptr [EBP - 0xa0]
script_00710af3:
    JMP script_00710b32
script_00710af5:
    MOV ECX,dword ptr [EBP - 0x9c]
script_00710afb:
    MOV EDX,dword ptr [ECX]
script_00710afd:
    MOV dword ptr [EBP + -0x24],ECX
script_00710b00:
    PUSH ESI
script_00710b01:
    PUSH dword ptr [EBP - 0xa0]
script_00710b07:
    CALL dword ptr [EDX + 0x20]
script_00710b0a:
    MOV EBX,EAX
script_00710b0c:
    MOV ECX,dword ptr [EBP + -0x24]
script_00710b0f:
    MOV EDX,dword ptr [ECX]
script_00710b11:
    PUSH EBX
script_00710b12:
    CALL dword ptr [EDX + 0x8]
script_00710b15:
    TEST EBX,EBX
script_00710b17:
    JZ script_00710b40
script_00710b1d:
    MOV dword ptr [EBP - 0xa4],ESI
script_00710b23:
    SHR EAX,0x0
script_00710b26:
    MOV dword ptr [EBP - 0xa8],EAX
script_00710b2c:
    MOV dword ptr [EBP - 0xa0],EBX
script_00710b32:
    PUSH ESI
script_00710b33:
    MOV EDX,dword ptr [EBP + -0x18]
script_00710b36:
    PUSH EDX
script_00710b37:
    PUSH EBX
script_00710b38:
    CALL scriptCopyBytes
script_00710b3d:
    ADD ESP,0xc
script_00710b40:
    MOV dword ptr [EBP + -0x4],0x1
script_00710b47:
    LEA ECX,[EBP - 0xc0]
script_00710b4d:
    LEA EDX,[EBP - 0xa8]
script_00710b53:
    CALL ResolveLegacyTextureFilename
script_00710b58:
    MOV dword ptr [EBP + -0x5c],0x1
script_00710b5f:
    MOV dword ptr [EBP + -0x4],0x2
script_00710b66:
    LEA EAX,[EBP - 0xa8]
script_00710b6c:
    MOV dword ptr [EBP - 0x94],EAX
script_00710b72:
    MOV dword ptr [EBP + -0x4],0x3
script_00710b79:
    MOV dword ptr [EBP + -0x4],0x2
script_00710b80:
    MOV EAX,dword ptr [EBP - 0xa0]
script_00710b86:
    TEST EAX,EAX
script_00710b88:
    JZ script_00710b96
script_00710b8a:
    MOV ECX,dword ptr [EBP - 0x9c]
script_00710b90:
    MOV EDX,dword ptr [ECX]
script_00710b92:
    PUSH EAX
script_00710b93:
    CALL dword ptr [EDX + 0x24]
script_00710b96:
    PUSH EDX
    MOV EDX,dword ptr [scriptDdsMethods]
    MOV dword ptr [EBP - 0x100],EDX
    POP EDX
script_00710ba0:
    XOR EAX,EAX
script_00710ba2:
    MOV EDX,dword ptr [EBP + -0x1c]
script_00710ba5:
    MOV dword ptr [EBP - 0xf4],0x4c0
script_00710baf:
    TEST EDX,EDX
script_00710bb1:
    MOV dword ptr [EBP - 0xf0],EAX
script_00710bb7:
    MOV dword ptr [EBP - 0xf8],EAX
script_00710bbd:
    MOV dword ptr [EBP - 0xfc],EAX
script_00710bc3:
    JNZ script_00710bce
script_00710bc5:
    LEA EAX,[EBP - 0x100]
script_00710bcb:
    MOV dword ptr [EBP + -0x1c],EAX
script_00710bce:
    LEA ECX,[EBP - 0x28c]
script_00710bd4:
    CALL scriptNative00711754
script_00710bd9:
    MOV dword ptr [EBP + -0x60],0x1
script_00710be0:
    MOV dword ptr [EBP + -0x4],0x4
script_00710be7:
    MOV ECX,offset scriptText00a04d40
script_00710bec:
    MOV EDX,0x2c5
script_00710bf1:
    CALL scriptLoadingSource
script_00710bf6:
    MOV dword ptr [EBP + -0x4],0x5
script_00710bfd:
    MOV EDX,dword ptr [EBP - 0xb8]
script_00710c03:
    TEST EDX,EDX
script_00710c05:
    JZ script_0071174a
script_00710c0b:
    CMP dword ptr [EBP - 0xbc],0x0
script_00710c12:
    JLE script_0071174a
script_00710c18:
    MOV EAX,dword ptr [EBP - 0x1e4]
script_00710c1e:
    PUSH EDX
script_00710c1f:
    LEA ECX,[EBP - 0x1e4]
script_00710c25:
    CALL dword ptr [EAX + 0x24]
script_00710c28:
    MOVZX EAX,AL
script_00710c2b:
    TEST EAX,EAX
script_00710c2d:
    JNZ script_00710cdc
script_00710c33:
    MOVZX EAX,byte ptr [EBP + 0x8]
script_00710c37:
    TEST EAX,EAX
script_00710c39:
    JNZ script_007114fb
script_00710c3f:
    MOV dword ptr [EBP + -0x60],0x0
script_00710c46:
    LEA EAX,[EBP - 0x28c]
script_00710c4c:
    MOV dword ptr [EBP + -0x64],EAX
script_00710c4f:
    MOV dword ptr [EBP + -0x4],0x6
script_00710c56:
    MOV dword ptr [EBP + -0x4],0x7
script_00710c5d:
    MOV dword ptr [EBP + -0x4],0x8
script_00710c64:
    MOV dword ptr [EBP + -0x4],0x9
script_00710c6b:
    MOV dword ptr [EBP + -0x4],0xa
script_00710c72:
    MOV dword ptr [EBP + -0x4],0xb
script_00710c79:
    MOV dword ptr [EBP + -0x4],0xa
script_00710c80:
    XOR EAX,EAX
script_00710c82:
    CMP dword ptr [EBP - 0x17c],0x0
script_00710c89:
    MOV dword ptr [EBP + -0x14],EAX
script_00710c8c:
    JLE script_007113df
script_00710c92:
    MOV EAX,dword ptr [EBP + -0x14]
script_00710c95:
    LEA EDX,[EAX + EAX*0x1]
script_00710c98:
    ADD EDX,EDX
script_00710c9a:
    ADD EDX,EDX
script_00710c9c:
    ADD EDX,EDX
script_00710c9e:
    ADD EDX,dword ptr [EBP - 0x178]
script_00710ca4:
    MOV dword ptr [EBP + -0x3c],EDX
script_00710ca7:
    MOV dword ptr [EBP + -0x4],0xc
script_00710cae:
    MOV dword ptr [EBP + -0x4],0xa
script_00710cb5:
    MOV EAX,dword ptr [EBP + -0x3c]
script_00710cb8:
    MOV EDX,dword ptr [EAX + 0x8]
script_00710cbb:
    TEST EDX,EDX
script_00710cbd:
    JZ script_00710cc8
script_00710cbf:
    MOV ECX,dword ptr [EAX + 0xc]
script_00710cc2:
    MOV EAX,dword ptr [ECX]
script_00710cc4:
    PUSH EDX
script_00710cc5:
    CALL dword ptr [EAX + 0x24]
script_00710cc8:
    MOV EAX,dword ptr [EBP + -0x14]
script_00710ccb:
    INC EAX
script_00710ccc:
    CMP EAX,dword ptr [EBP - 0x17c]
script_00710cd2:
    MOV dword ptr [EBP + -0x14],EAX
script_00710cd5:
    JL script_00710c92
script_00710cd7:
    JMP script_007113df
script_00710cdc:
    MOV dword ptr [EBP + -0x4],0x4
script_00710ce3:
    MOV EDI,dword ptr [EBP - 0xb8]
script_00710ce9:
    TEST EDI,EDI
script_00710ceb:
    JZ script_00711740
script_00710cf1:
    CMP dword ptr [EBP - 0xbc],0x0
script_00710cf8:
    JLE script_00711740
script_00710cfe:
    XOR EAX,EAX
script_00710d00:
    MOV DH,byte ptr [EDI]
script_00710d02:
    MOV ECX,EDI
script_00710d04:
    TEST DH,DH
script_00710d06:
    JZ script_00710d10
script_00710d08:
    INC ECX
script_00710d09:
    INC EAX
script_00710d0a:
    MOV DL,byte ptr [ECX]
script_00710d0c:
    TEST DL,DL
script_00710d0e:
    JNZ script_00710d08
script_00710d10:
    LEA EBX,[EAX + -0x1]
script_00710d13:
    TEST EBX,EBX
script_00710d15:
    MOV dword ptr [EBP + -0x14],EAX
script_00710d18:
    JL script_00711737
script_00710d1e:
    LEA ESI,[EBX + EDI*0x1]
script_00710d21:
    MOVZX EAX,byte ptr [ESI]
script_00710d24:
    CMP EAX,0x5c
script_00710d27:
    JZ script_00710d3b
script_00710d29:
    CMP EAX,0x2f
script_00710d2c:
    JZ script_00710d3b
script_00710d2e:
    CMP EAX,0x3a
script_00710d31:
    JZ script_00710d3b
script_00710d33:
    DEC EBX
script_00710d34:
    TEST EBX,EBX
script_00710d36:
    JGE script_00710d1e
script_00710d38:
    LEA ESI,[EBX + EDI*0x1]
script_00710d3b:
    LEA EAX,[EBX + 0x2]
script_00710d3e:
    CMP EAX,dword ptr [EBP - 0x1a0]
script_00710d44:
    MOV dword ptr [EBP + -0x20],EAX
script_00710d47:
    JG script_00710d5a
script_00710d49:
    MOV EDX,dword ptr [EBP - 0x198]
script_00710d4f:
    MOV dword ptr [EBP - 0x19c],EAX
script_00710d55:
    MOV dword ptr [EBP + -0x18],EDX
script_00710d58:
    JMP script_00710da7
script_00710d5a:
    MOV ECX,dword ptr [EBP - 0x194]
script_00710d60:
    MOV EAX,dword ptr [ECX]
script_00710d62:
    MOV EDX,dword ptr [EBP + -0x20]
script_00710d65:
    MOV dword ptr [EBP + -0x24],ECX
script_00710d68:
    PUSH EDX
script_00710d69:
    PUSH dword ptr [EBP - 0x198]
script_00710d6f:
    CALL dword ptr [EAX + 0x20]
script_00710d72:
    MOV dword ptr [EBP + -0x18],EAX
script_00710d75:
    MOV ECX,dword ptr [EBP + -0x24]
script_00710d78:
    MOV EAX,dword ptr [ECX]
script_00710d7a:
    MOV EDX,dword ptr [EBP + -0x18]
script_00710d7d:
    PUSH EDX
script_00710d7e:
    CALL dword ptr [EAX + 0x8]
script_00710d81:
    MOV EDX,dword ptr [EBP + -0x18]
script_00710d84:
    TEST EDX,EDX
script_00710d86:
    JZ script_007113d1
script_00710d8c:
    MOV EDX,dword ptr [EBP + -0x20]
script_00710d8f:
    SHR EAX,0x0
script_00710d92:
    MOV dword ptr [EBP - 0x19c],EDX
script_00710d98:
    MOV dword ptr [EBP - 0x1a0],EAX
script_00710d9e:
    MOV EAX,dword ptr [EBP + -0x18]
script_00710da1:
    MOV dword ptr [EBP - 0x198],EAX
script_00710da7:
    LEA EAX,[EBX + 0x1]
script_00710daa:
    MOV EDX,dword ptr [EBP + -0x18]
script_00710dad:
    MOV dword ptr [EBP + -0x24],EAX
script_00710db0:
    PUSH EAX
script_00710db1:
    PUSH EDI
script_00710db2:
    PUSH EDX
script_00710db3:
    CALL scriptCopyBytes
script_00710db8:
    ADD ESP,0xc
script_00710dbb:
    MOV EDX,dword ptr [EBP - 0x198]
script_00710dc1:
    MOV EAX,dword ptr [EBP + -0x24]
script_00710dc4:
    LEA ECX,[EBP - 0x1a0]
script_00710dca:
    MOV byte ptr [EAX + EDX*0x1],0x0
script_00710dce:
    CALL scriptNative007a09b8
script_00710dd3:
    MOV EAX,dword ptr [EBP + -0x14]
script_00710dd6:
    SUB EAX,EBX
script_00710dd8:
    DEC EAX
script_00710dd9:
    MOV dword ptr [EBP + -0x14],EAX
script_00710ddc:
    INC ESI
script_00710ddd:
    MOV ECX,ESI
script_00710ddf:
    CALL scriptFileExtension
script_00710de4:
    TEST EAX,EAX
script_00710de6:
    JZ script_00710df3
script_00710de8:
    ADD EBX,EDI
script_00710dea:
    NEG EBX
script_00710dec:
    LEA EAX,[EBX + EAX*0x1 + -0x1]
script_00710df0:
    MOV dword ptr [EBP + -0x14],EAX
script_00710df3:
    MOV EAX,dword ptr [EBP + -0x14]
script_00710df6:
    LEA EDI,[EAX + 0x1]
script_00710df9:
    CMP EDI,dword ptr [EBP - 0x190]
script_00710dff:
    JG script_00710e0f
script_00710e01:
    MOV dword ptr [EBP - 0x18c],EDI
script_00710e07:
    MOV EBX,dword ptr [EBP - 0x188]
script_00710e0d:
    JMP script_00710e4c
script_00710e0f:
    MOV ECX,dword ptr [EBP - 0x184]
script_00710e15:
    MOV EAX,dword ptr [ECX]
script_00710e17:
    MOV dword ptr [EBP + -0x24],ECX
script_00710e1a:
    PUSH EDI
script_00710e1b:
    PUSH dword ptr [EBP - 0x188]
script_00710e21:
    CALL dword ptr [EAX + 0x20]
script_00710e24:
    MOV EBX,EAX
script_00710e26:
    MOV ECX,dword ptr [EBP + -0x24]
script_00710e29:
    MOV EDX,dword ptr [ECX]
script_00710e2b:
    PUSH EBX
script_00710e2c:
    CALL dword ptr [EDX + 0x8]
script_00710e2f:
    TEST EBX,EBX
script_00710e31:
    JZ script_007113c6
script_00710e37:
    MOV dword ptr [EBP - 0x18c],EDI
script_00710e3d:
    SHR EAX,0x0
script_00710e40:
    MOV dword ptr [EBP - 0x190],EAX
script_00710e46:
    MOV dword ptr [EBP - 0x188],EBX
script_00710e4c:
    MOV EDX,dword ptr [EBP + -0x14]
script_00710e4f:
    PUSH EDX
script_00710e50:
    PUSH ESI
script_00710e51:
    PUSH EBX
script_00710e52:
    CALL scriptCopyBytes
script_00710e57:
    ADD ESP,0xc
script_00710e5a:
    MOV EDI,dword ptr [EBP - 0x188]
script_00710e60:
    XOR EAX,EAX
script_00710e62:
    MOV ESI,dword ptr [EBP + -0x14]
script_00710e65:
    MOV byte ptr [ESI + EDI*0x1],AL
script_00710e68:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a30]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_00710e6e:
    MOV dword ptr [EBP - 0xac],EAX
script_00710e74:
    MOV EDX,dword ptr [ECX]
script_00710e76:
    PUSH 0x24
script_00710e78:
    CALL dword ptr [EDX + 0x10]
script_00710e7b:
    MOV dword ptr [EBP + -0x18],EAX
script_00710e7e:
    MOV dword ptr [EBP - 0x124],EAX
script_00710e84:
    MOV dword ptr [EBP - 0xb0],0x0
script_00710e8e:
    MOV dword ptr [EBP + -0x4],0x1d
script_00710e95:
    TEST EAX,EAX
script_00710e97:
    JZ script_00710ef7
script_00710e99:
    MOV EAX,0x1
script_00710e9e:
    MOV EDX,dword ptr [EBP + -0x18]
script_00710ea1:
    MOV dword ptr [EBP - 0xac],EAX
script_00710ea7:
    MOV dword ptr [EBP - 0xb0],EAX
script_00710ead:
    MOV dword ptr [EBP - 0xcc],EDX
script_00710eb3:
    CALL scriptScoreAllocator
script_00710eb8:
    MOV EDX,0x0
script_00710ebd:
    MOV ECX,dword ptr [EBP + -0x18]
script_00710ec0:
    MOV dword ptr [ECX + 0x8],EDX
script_00710ec3:
    MOV dword ptr [ECX + 0x4],EDX
script_00710ec6:
    MOV dword ptr [ECX],EDX
script_00710ec8:
    MOV dword ptr [ECX + 0xc],EAX
script_00710ecb:
    MOV dword ptr [EBP + -0x4],0x1e
script_00710ed2:
    CALL scriptScoreAllocator
script_00710ed7:
    XOR ECX,ECX
script_00710ed9:
    MOV EDX,dword ptr [EBP + -0x18]
script_00710edc:
    MOV dword ptr [EDX + 0x18],ECX
script_00710edf:
    MOV dword ptr [EDX + 0x14],ECX
script_00710ee2:
    MOV dword ptr [EDX + 0x10],ECX
script_00710ee5:
    MOV dword ptr [EDX + 0x1c],EAX
script_00710ee8:
    MOV dword ptr [EDX + 0x20],0x41c80000
script_00710eef:
    MOV dword ptr [EBP - 0xac],ECX
script_00710ef5:
    JMP script_00710efc
script_00710ef7:
    XOR EAX,EAX
script_00710ef9:
    MOV dword ptr [EBP + -0x18],EAX
script_00710efc:
    MOV dword ptr [EBP + -0x4],0x4
script_00710f03:
    MOV EAX,dword ptr [EBP + -0x18]
script_00710f06:
    TEST EAX,EAX
script_00710f08:
    JNZ script_00710fe6
script_00710f0e:
    MOVZX EAX,byte ptr [EBP + 0x8]
script_00710f12:
    TEST EAX,EAX
script_00710f14:
    JZ script_00710f46
script_00710f16:
    MOV ECX,offset scriptText00a04d40
script_00710f1b:
    MOV EDX,0x2d2
script_00710f20:
    CALL scriptDiagnosticContext
script_00710f25:
    PUSH offset scriptText009f8b00
script_00710f2a:
    PUSH offset scriptText00a04ed4
script_00710f2f:
    PUSH 0x2d2
script_00710f34:
    PUSH offset scriptText00a04d40
script_00710f39:
    PUSH offset scriptText009bdd44
script_00710f3e:
    CALL scriptDiagnosticFatal
script_00710f43:
    ADD ESP,0x14
script_00710f46:
    MOV dword ptr [EBP + -0x60],0x0
script_00710f4d:
    LEA EAX,[EBP - 0x28c]
script_00710f53:
    MOV dword ptr [EBP - 0xc4],EAX
script_00710f59:
    MOV dword ptr [EBP + -0x4],0x1f
script_00710f60:
    MOV dword ptr [EBP + -0x4],0x20
script_00710f67:
    MOV dword ptr [EBP + -0x4],0x21
script_00710f6e:
    MOV dword ptr [EBP + -0x4],0x22
script_00710f75:
    MOV dword ptr [EBP + -0x4],0x23
script_00710f7c:
    MOV dword ptr [EBP + -0x4],0x24
script_00710f83:
    MOV dword ptr [EBP + -0x4],0x23
script_00710f8a:
    XOR EAX,EAX
script_00710f8c:
    CMP dword ptr [EBP - 0x17c],0x0
script_00710f93:
    MOV dword ptr [EBP + -0x14],EAX
script_00710f96:
    JLE script_00711264
script_00710f9c:
    MOV EAX,dword ptr [EBP + -0x14]
script_00710f9f:
    LEA EDX,[EAX + EAX*0x1]
script_00710fa2:
    ADD EDX,EDX
script_00710fa4:
    ADD EDX,EDX
script_00710fa6:
    ADD EDX,EDX
script_00710fa8:
    ADD EDX,dword ptr [EBP - 0x178]
script_00710fae:
    MOV dword ptr [EBP + -0x54],EDX
script_00710fb1:
    MOV dword ptr [EBP + -0x4],0x25
script_00710fb8:
    MOV dword ptr [EBP + -0x4],0x23
script_00710fbf:
    MOV EAX,dword ptr [EBP + -0x54]
script_00710fc2:
    MOV EDX,dword ptr [EAX + 0x8]
script_00710fc5:
    TEST EDX,EDX
script_00710fc7:
    JZ script_00710fd2
script_00710fc9:
    MOV ECX,dword ptr [EAX + 0xc]
script_00710fcc:
    MOV EAX,dword ptr [ECX]
script_00710fce:
    PUSH EDX
script_00710fcf:
    CALL dword ptr [EAX + 0x24]
script_00710fd2:
    MOV EAX,dword ptr [EBP + -0x14]
script_00710fd5:
    INC EAX
script_00710fd6:
    CMP EAX,dword ptr [EBP - 0x17c]
script_00710fdc:
    MOV dword ptr [EBP + -0x14],EAX
script_00710fdf:
    JL script_00710f9c
script_00710fe1:
    JMP script_00711264
script_00710fe6:
    MOV ECX,offset scriptText00a04d40
script_00710feb:
    MOV EDX,0x2d5
script_00710ff0:
    CALL scriptLoadingSource
script_00710ff5:
    MOVZX EAX,byte ptr [EBP + 0x8]
script_00710ff9:
    MOV EDX,dword ptr [EBP + -0x1c]
script_00710ffc:
    MOV EBX,dword ptr [EBP + -0x18]
script_00710fff:
    PUSH EAX
script_00711000:
    LEA ECX,[EBP - 0x28c]
script_00711006:
    PUSH EDX
script_00711007:
    PUSH EBX
script_00711008:
    CALL scriptNative00711c20
script_0071100d:
    MOVZX EAX,AL
script_00711010:
    TEST EAX,EAX
script_00711012:
    JNZ script_00711020
script_00711014:
    MOVZX EAX,byte ptr [EBP + 0x8]
script_00711018:
    TEST EAX,EAX
script_0071101a:
    JNZ script_00711380
script_00711020:
    MOV ECX,offset scriptText00a04d40
script_00711025:
    MOV EDX,0x2d9
script_0071102a:
    CALL scriptLoadingSource
script_0071102f:
    MOV EDX,dword ptr [EBP - 0xb8]
script_00711035:
    TEST EDX,EDX
script_00711037:
    JZ script_007113bc
script_0071103d:
    CMP dword ptr [EBP - 0xbc],0x0
script_00711044:
    JLE script_007113bc
script_0071104a:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071104d:
    MOV EAX,dword ptr [ECX]
script_0071104f:
    PUSH EDX
script_00711050:
    CALL dword ptr [EAX + 0x4]
script_00711053:
    MOV ESI,dword ptr [EBP - 0x16c]
script_00711059:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b24c0]
    MOV EBX,dword ptr [EDX]
    POP EDX
script_0071105f:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b24c4]
    MOV EAX,[EDX]
    POP EDX
script_00711064:
    MOV dword ptr [ESI + 0x4],EBX
script_00711067:
    MOV EDX,dword ptr [EBP - 0x16c]
script_0071106d:
    MOV EDI,dword ptr [EBP + -0x18]
script_00711070:
    MOV dword ptr [EDX + 0x8],EAX
script_00711073:
    MOV EBX,dword ptr [EDI + 0xc]
script_00711076:
    MOV ESI,dword ptr [EDI + 0x8]
script_00711079:
    MOV EAX,dword ptr [EDI + 0x4]
script_0071107c:
    ADD EAX,EAX
script_0071107e:
    ADD EAX,EAX
script_00711080:
    MOV EDX,dword ptr [EBX]
script_00711082:
    MOV ECX,EBX
script_00711084:
    PUSH EAX
script_00711085:
    PUSH ESI
script_00711086:
    CALL dword ptr [EDX + 0x18]
script_00711089:
    MOV EAX,dword ptr [EBX]
script_0071108b:
    MOV ECX,EBX
script_0071108d:
    PUSH ESI
script_0071108e:
    CALL dword ptr [EAX + 0x8]
script_00711091:
    SHR EAX,0x2
script_00711094:
    MOV EDX,EDI
script_00711096:
    LEA EBX,[EDX + 0x10]
script_00711099:
    MOV dword ptr [EDX],EAX
script_0071109b:
    MOV ESI,dword ptr [EDX + 0x1c]
script_0071109e:
    MOV EDI,dword ptr [EDX + 0x18]
script_007110a1:
    MOV EAX,dword ptr [EDX + 0x14]
script_007110a4:
    ADD EAX,EAX
script_007110a6:
    ADD EAX,EAX
script_007110a8:
    MOV EDX,dword ptr [ESI]
script_007110aa:
    MOV ECX,ESI
script_007110ac:
    PUSH EAX
script_007110ad:
    PUSH EDI
script_007110ae:
    CALL dword ptr [EDX + 0x18]
script_007110b1:
    MOV EAX,dword ptr [ESI]
script_007110b3:
    MOV ECX,ESI
script_007110b5:
    PUSH EDI
script_007110b6:
    CALL dword ptr [EAX + 0x8]
script_007110b9:
    SHR EAX,0x2
script_007110bc:
    MOV dword ptr [EBX],EAX
script_007110be:
    LEA EAX,[EBP - 0x28c]
script_007110c4:
    MOV dword ptr [EBP - 0x8c],EAX
script_007110ca:
    MOV dword ptr [EBP + -0x4],0x2a
script_007110d1:
    MOV dword ptr [EBP + -0x4],0x2b
script_007110d8:
    MOV dword ptr [EBP + -0x4],0x2c
script_007110df:
    MOV dword ptr [EBP + -0x4],0x2d
script_007110e6:
    MOV dword ptr [EBP + -0x4],0x2e
script_007110ed:
    MOV dword ptr [EBP + -0x4],0x2f
script_007110f4:
    MOV dword ptr [EBP + -0x4],0x2e
script_007110fb:
    XOR EAX,EAX
script_007110fd:
    CMP dword ptr [EBP - 0x17c],0x0
script_00711104:
    MOV dword ptr [EBP + -0x14],EAX
script_00711107:
    JLE script_0071114e
script_00711109:
    MOV EAX,dword ptr [EBP + -0x14]
script_0071110c:
    LEA EDX,[EAX + EAX*0x1]
script_0071110f:
    ADD EDX,EDX
script_00711111:
    ADD EDX,EDX
script_00711113:
    ADD EDX,EDX
script_00711115:
    ADD EDX,dword ptr [EBP - 0x178]
script_0071111b:
    MOV dword ptr [EBP + -0x4c],EDX
script_0071111e:
    MOV dword ptr [EBP + -0x4],0x30
script_00711125:
    MOV dword ptr [EBP + -0x4],0x2e
script_0071112c:
    MOV EAX,dword ptr [EBP + -0x4c]
script_0071112f:
    MOV EDX,dword ptr [EAX + 0x8]
script_00711132:
    TEST EDX,EDX
script_00711134:
    JZ script_0071113f
script_00711136:
    MOV ECX,dword ptr [EAX + 0xc]
script_00711139:
    MOV EAX,dword ptr [ECX]
script_0071113b:
    PUSH EDX
script_0071113c:
    CALL dword ptr [EAX + 0x24]
script_0071113f:
    MOV EAX,dword ptr [EBP + -0x14]
script_00711142:
    INC EAX
script_00711143:
    CMP EAX,dword ptr [EBP - 0x17c]
script_00711149:
    MOV dword ptr [EBP + -0x14],EAX
script_0071114c:
    JL script_00711109
script_0071114e:
    MOV EAX,dword ptr [EBP - 0x178]
script_00711154:
    TEST EAX,EAX
script_00711156:
    JZ script_00711164
script_00711158:
    MOV ECX,dword ptr [EBP - 0x174]
script_0071115e:
    MOV EDX,dword ptr [ECX]
script_00711160:
    PUSH EAX
script_00711161:
    CALL dword ptr [EDX + 0x24]
script_00711164:
    LEA EAX,[EBP - 0x190]
script_0071116a:
    MOV dword ptr [EBP - 0x104],EAX
script_00711170:
    MOV dword ptr [EBP + -0x4],0x31
script_00711177:
    MOV dword ptr [EBP + -0x4],0x2d
script_0071117e:
    MOV EAX,dword ptr [EBP - 0x188]
script_00711184:
    TEST EAX,EAX
script_00711186:
    JZ script_00711194
script_00711188:
    MOV ECX,dword ptr [EBP - 0x184]
script_0071118e:
    MOV EDX,dword ptr [ECX]
script_00711190:
    PUSH EAX
script_00711191:
    CALL dword ptr [EDX + 0x24]
script_00711194:
    LEA EAX,[EBP - 0x1a0]
script_0071119a:
    MOV dword ptr [EBP - 0x10c],EAX
script_007111a0:
    MOV dword ptr [EBP + -0x4],0x32
script_007111a7:
    MOV dword ptr [EBP + -0x4],0x2c
script_007111ae:
    MOV EAX,dword ptr [EBP - 0x198]
script_007111b4:
    TEST EAX,EAX
script_007111b6:
    JZ script_007111c4
script_007111b8:
    MOV ECX,dword ptr [EBP - 0x194]
script_007111be:
    MOV EDX,dword ptr [ECX]
script_007111c0:
    PUSH EAX
script_007111c1:
    CALL dword ptr [EDX + 0x24]
script_007111c4:
    LEA EAX,[EBP - 0x1b0]
script_007111ca:
    MOV dword ptr [EBP - 0x114],EAX
script_007111d0:
    MOV dword ptr [EBP + -0x4],0x33
script_007111d7:
    MOV dword ptr [EBP + -0x4],0x2b
script_007111de:
    MOV EAX,dword ptr [EBP - 0x1a8]
script_007111e4:
    TEST EAX,EAX
script_007111e6:
    JZ script_007111f4
script_007111e8:
    MOV ECX,dword ptr [EBP - 0x1a4]
script_007111ee:
    MOV EDX,dword ptr [ECX]
script_007111f0:
    PUSH EAX
script_007111f1:
    CALL dword ptr [EDX + 0x24]
script_007111f4:
    MOV dword ptr [EBP + -0x4],0x2a
script_007111fb:
    LEA ECX,[EBP - 0x1e4]
script_00711201:
    CALL scriptNative0071bbb8
script_00711206:
    MOV dword ptr [EBP + -0x4],0x2
script_0071120d:
    LEA ECX,[EBP - 0x28c]
script_00711213:
    CALL scriptNative0071bd30
script_00711218:
    LEA EAX,[EBP - 0xc0]
script_0071121e:
    MOV dword ptr [EBP - 0x11c],EAX
script_00711224:
    MOV dword ptr [EBP + -0x4],0x34
script_0071122b:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_00711232:
    MOV EAX,dword ptr [EBP - 0xb8]
script_00711238:
    TEST EAX,EAX
script_0071123a:
    JZ script_00711248
script_0071123c:
    MOV ECX,dword ptr [EBP - 0xb4]
script_00711242:
    MOV EDX,dword ptr [ECX]
script_00711244:
    PUSH EAX
script_00711245:
    CALL dword ptr [EDX + 0x24]
script_00711248:
    MOV EAX,dword ptr [EBP + -0x18]
script_0071124b:
    MOV EDI,dword ptr [EBP + -0x30]
script_0071124e:
    MOV ESI,dword ptr [EBP + -0x2c]
script_00711251:
    MOV EBX,dword ptr [EBP + -0x28]
script_00711254:
    MOV ECX,dword ptr [EBP + -0xc]
script_00711257:
    MOV dword ptr FS:[0x0],ECX
script_0071125e:
    MOV ESP,EBP
script_00711260:
    POP EBP
script_00711261:
    RET 0x4
script_00711264:
    MOV EAX,dword ptr [EBP - 0x178]
script_0071126a:
    TEST EAX,EAX
script_0071126c:
    JZ script_0071127a
script_0071126e:
    MOV ECX,dword ptr [EBP - 0x174]
script_00711274:
    MOV EDX,dword ptr [ECX]
script_00711276:
    PUSH EAX
script_00711277:
    CALL dword ptr [EDX + 0x24]
script_0071127a:
    LEA EAX,[EBP - 0x190]
script_00711280:
    MOV dword ptr [EBP - 0x134],EAX
script_00711286:
    MOV dword ptr [EBP + -0x4],0x26
script_0071128d:
    MOV dword ptr [EBP + -0x4],0x22
script_00711294:
    MOV EAX,dword ptr [EBP - 0x188]
script_0071129a:
    TEST EAX,EAX
script_0071129c:
    JZ script_007112aa
script_0071129e:
    MOV ECX,dword ptr [EBP - 0x184]
script_007112a4:
    MOV EDX,dword ptr [ECX]
script_007112a6:
    PUSH EAX
script_007112a7:
    CALL dword ptr [EDX + 0x24]
script_007112aa:
    LEA EAX,[EBP - 0x1a0]
script_007112b0:
    MOV dword ptr [EBP - 0x13c],EAX
script_007112b6:
    MOV dword ptr [EBP + -0x4],0x27
script_007112bd:
    MOV dword ptr [EBP + -0x4],0x21
script_007112c4:
    MOV EAX,dword ptr [EBP - 0x198]
script_007112ca:
    TEST EAX,EAX
script_007112cc:
    JZ script_007112da
script_007112ce:
    MOV ECX,dword ptr [EBP - 0x194]
script_007112d4:
    MOV EDX,dword ptr [ECX]
script_007112d6:
    PUSH EAX
script_007112d7:
    CALL dword ptr [EDX + 0x24]
script_007112da:
    LEA EAX,[EBP - 0x1b0]
script_007112e0:
    MOV dword ptr [EBP - 0x144],EAX
script_007112e6:
    MOV dword ptr [EBP + -0x4],0x28
script_007112ed:
    MOV dword ptr [EBP + -0x4],0x20
script_007112f4:
    MOV EAX,dword ptr [EBP - 0x1a8]
script_007112fa:
    TEST EAX,EAX
script_007112fc:
    JZ script_0071130a
script_007112fe:
    MOV ECX,dword ptr [EBP - 0x1a4]
script_00711304:
    MOV EDX,dword ptr [ECX]
script_00711306:
    PUSH EAX
script_00711307:
    CALL dword ptr [EDX + 0x24]
script_0071130a:
    MOV dword ptr [EBP + -0x4],0x1f
script_00711311:
    LEA ECX,[EBP - 0x1e4]
script_00711317:
    CALL scriptNative0071bbb8
script_0071131c:
    MOV dword ptr [EBP + -0x4],0x4
script_00711323:
    LEA ECX,[EBP - 0x28c]
script_00711329:
    CALL scriptNative0071bd30
script_0071132e:
    MOV dword ptr [EBP + -0x5c],0x0
script_00711335:
    LEA EAX,[EBP - 0xc0]
script_0071133b:
    MOV dword ptr [EBP - 0x14c],EAX
script_00711341:
    MOV dword ptr [EBP + -0x4],0x29
script_00711348:
    MOV dword ptr [EBP + -0x4],0x4
script_0071134f:
    MOV EAX,dword ptr [EBP - 0xb8]
script_00711355:
    TEST EAX,EAX
script_00711357:
    JZ script_00711365
script_00711359:
    MOV ECX,dword ptr [EBP - 0xb4]
script_0071135f:
    MOV EDX,dword ptr [ECX]
script_00711361:
    PUSH EAX
script_00711362:
    CALL dword ptr [EDX + 0x24]
script_00711365:
    XOR EAX,EAX
script_00711367:
    MOV EDI,dword ptr [EBP + -0x30]
script_0071136a:
    MOV ESI,dword ptr [EBP + -0x2c]
script_0071136d:
    MOV EBX,dword ptr [EBP + -0x28]
script_00711370:
    MOV ECX,dword ptr [EBP + -0xc]
script_00711373:
    MOV dword ptr FS:[0x0],ECX
script_0071137a:
    MOV ESP,EBP
script_0071137c:
    POP EBP
script_0071137d:
    RET 0x4
script_00711380:
    MOV ECX,offset scriptText00a04d40
script_00711385:
    MOV EDX,0x2d7
script_0071138a:
    CALL scriptDiagnosticContext
script_0071138f:
    MOV EAX,dword ptr [EBP - 0x1a8]
script_00711395:
    TEST EAX,EAX
script_00711397:
    JZ script_007113b5
script_00711399:
    CMP dword ptr [EBP - 0x1ac],0x0
script_007113a0:
    JLE script_007113b5
script_007113a2:
    PUSH EAX
script_007113a3:
    PUSH offset scriptText00a04ee8
script_007113a8:
    CALL scriptDiagnosticFatal
script_007113ad:
    ADD ESP,0x8
script_007113b0:
    JMP script_00711020
script_007113b5:
    MOV EAX,offset scriptText009bc520
script_007113ba:
    JMP script_007113a2
script_007113bc:
    MOV EDX,offset scriptText009bc520
script_007113c1:
    JMP script_0071104a
script_007113c6:
    MOV EBX,dword ptr [EBP - 0x188]
script_007113cc:
    JMP script_00710e4c
script_007113d1:
    MOV EAX,dword ptr [EBP - 0x198]
script_007113d7:
    MOV dword ptr [EBP + -0x18],EAX
script_007113da:
    JMP script_00710da7
script_007113df:
    MOV EAX,dword ptr [EBP - 0x178]
script_007113e5:
    TEST EAX,EAX
script_007113e7:
    JZ script_007113f5
script_007113e9:
    MOV ECX,dword ptr [EBP - 0x174]
script_007113ef:
    MOV EDX,dword ptr [ECX]
script_007113f1:
    PUSH EAX
script_007113f2:
    CALL dword ptr [EDX + 0x24]
script_007113f5:
    LEA EAX,[EBP - 0x190]
script_007113fb:
    MOV dword ptr [EBP - 0xd4],EAX
script_00711401:
    MOV dword ptr [EBP + -0x4],0xd
script_00711408:
    MOV dword ptr [EBP + -0x4],0x9
script_0071140f:
    MOV EAX,dword ptr [EBP - 0x188]
script_00711415:
    TEST EAX,EAX
script_00711417:
    JZ script_00711425
script_00711419:
    MOV ECX,dword ptr [EBP - 0x184]
script_0071141f:
    MOV EDX,dword ptr [ECX]
script_00711421:
    PUSH EAX
script_00711422:
    CALL dword ptr [EDX + 0x24]
script_00711425:
    LEA EAX,[EBP - 0x1a0]
script_0071142b:
    MOV dword ptr [EBP - 0xdc],EAX
script_00711431:
    MOV dword ptr [EBP + -0x4],0xe
script_00711438:
    MOV dword ptr [EBP + -0x4],0x8
script_0071143f:
    MOV EAX,dword ptr [EBP - 0x198]
script_00711445:
    TEST EAX,EAX
script_00711447:
    JZ script_00711455
script_00711449:
    MOV ECX,dword ptr [EBP - 0x194]
script_0071144f:
    MOV EDX,dword ptr [ECX]
script_00711451:
    PUSH EAX
script_00711452:
    CALL dword ptr [EDX + 0x24]
script_00711455:
    LEA EAX,[EBP - 0x1b0]
script_0071145b:
    MOV dword ptr [EBP - 0xe4],EAX
script_00711461:
    MOV dword ptr [EBP + -0x4],0xf
script_00711468:
    MOV dword ptr [EBP + -0x4],0x7
script_0071146f:
    MOV EAX,dword ptr [EBP - 0x1a8]
script_00711475:
    TEST EAX,EAX
script_00711477:
    JZ script_00711485
script_00711479:
    MOV ECX,dword ptr [EBP - 0x1a4]
script_0071147f:
    MOV EDX,dword ptr [ECX]
script_00711481:
    PUSH EAX
script_00711482:
    CALL dword ptr [EDX + 0x24]
script_00711485:
    MOV dword ptr [EBP + -0x4],0x6
script_0071148c:
    LEA ECX,[EBP - 0x1e4]
script_00711492:
    CALL scriptNative0071bbb8
script_00711497:
    MOV dword ptr [EBP + -0x4],0x4
script_0071149e:
    LEA ECX,[EBP - 0x28c]
script_007114a4:
    CALL scriptNative0071bd30
script_007114a9:
    MOV dword ptr [EBP + -0x5c],0x0
script_007114b0:
    LEA EAX,[EBP - 0xc0]
script_007114b6:
    MOV dword ptr [EBP - 0xec],EAX
script_007114bc:
    MOV dword ptr [EBP + -0x4],0x10
script_007114c3:
    MOV dword ptr [EBP + -0x4],0x4
script_007114ca:
    MOV EAX,dword ptr [EBP - 0xb8]
script_007114d0:
    TEST EAX,EAX
script_007114d2:
    JZ script_007114e0
script_007114d4:
    MOV ECX,dword ptr [EBP - 0xb4]
script_007114da:
    MOV EDX,dword ptr [ECX]
script_007114dc:
    PUSH EAX
script_007114dd:
    CALL dword ptr [EDX + 0x24]
script_007114e0:
    XOR EAX,EAX
script_007114e2:
    MOV EDI,dword ptr [EBP + -0x30]
script_007114e5:
    MOV ESI,dword ptr [EBP + -0x2c]
script_007114e8:
    MOV EBX,dword ptr [EBP + -0x28]
script_007114eb:
    MOV ECX,dword ptr [EBP + -0xc]
script_007114ee:
    MOV dword ptr FS:[0x0],ECX
script_007114f5:
    MOV ESP,EBP
script_007114f7:
    POP EBP
script_007114f8:
    RET 0x4
script_007114fb:
    MOV ECX,offset scriptText00a04d40
script_00711500:
    MOV EDX,0x2c8
script_00711505:
    CALL scriptDiagnosticContext
script_0071150a:
    MOV EAX,dword ptr [EBP - 0xb8]
script_00711510:
    TEST EAX,EAX
script_00711512:
    JZ script_00711530
script_00711514:
    CMP dword ptr [EBP - 0xbc],0x0
script_0071151b:
    JLE script_00711530
script_0071151d:
    PUSH EAX
script_0071151e:
    PUSH offset scriptText00a04ec0
script_00711523:
    CALL scriptDiagnosticFatal
script_00711528:
    ADD ESP,0x8
script_0071152b:
    JMP script_00710c3f
script_00711530:
    MOV EAX,offset scriptText009bc520
script_00711535:
    JMP script_0071151d
script_00711737:
    LEA ESI,[EDI + EAX*0x1 + -0x1]
script_0071173b:
    JMP script_00710d3b
script_00711740:
    MOV EDI,offset scriptText009bc520
script_00711745:
    JMP script_00710cfe
script_0071174a:
    MOV EDX,offset scriptText009bc520
script_0071174f:
    JMP script_00710c18
script_00711537:
    MOVZX EAX, byte ptr [EBP + 8]
script_0071153b:
    TEST EAX, EAX
script_0071153d:
    JNE script_007116fb
script_00711543:
    MOV EAX,offset script_00711549
script_00711548:
    RET
script_00711549:
    MOV dword ptr [EBP - 0x60], 0
script_00711550:
    LEA EAX, [EBP - 0x28c]
script_00711556:
    MOV dword ptr [EBP - 0x44], EAX
script_00711559:
    MOV dword ptr [EBP - 4], 0x12
script_00711560:
    MOV dword ptr [EBP - 4], 0x13
script_00711567:
    MOV dword ptr [EBP - 4], 0x14
script_0071156e:
    MOV dword ptr [EBP - 4], 0x15
script_00711575:
    MOV dword ptr [EBP - 4], 0x16
script_0071157c:
    MOV dword ptr [EBP - 4], 0x17
script_00711583:
    MOV dword ptr [EBP - 4], 0x16
script_0071158a:
    MOV EDX, dword ptr [EBP - 0x44]
script_0071158d:
    XOR EAX, EAX
script_0071158f:
    CMP dword ptr [EDX + 0x110], 0
script_00711596:
    MOV dword ptr [EBP - 0x14], EDX
script_00711599:
    MOV dword ptr [EBP - 0x18], EAX
script_0071159c:
    JLE script_007115e9
script_0071159e:
    MOV EAX, dword ptr [EBP - 0x18]
script_007115a1:
    LEA ECX, [EAX + EAX]
script_007115a4:
    ADD ECX, ECX
script_007115a6:
    ADD ECX, ECX
script_007115a8:
    ADD ECX, ECX
script_007115aa:
    MOV EDX, dword ptr [EBP - 0x14]
script_007115ad:
    ADD ECX, dword ptr [EDX + 0x114]
script_007115b3:
    MOV dword ptr [EBP - 0x34], ECX
script_007115b6:
    MOV dword ptr [EBP - 4], 0x18
script_007115bd:
    MOV dword ptr [EBP - 4], 0x16
script_007115c4:
    MOV EAX, dword ptr [EBP - 0x34]
script_007115c7:
    MOV EDX, dword ptr [EAX + 8]
script_007115ca:
    TEST EDX, EDX
script_007115cc:
    JE script_007115d7
script_007115ce:
    MOV ECX, dword ptr [EAX + 0xc]
script_007115d1:
    MOV EAX, dword ptr [ECX]
script_007115d3:
    PUSH EDX
script_007115d4:
    CALL dword ptr [EAX + 0x24]
script_007115d7:
    MOV EAX, dword ptr [EBP - 0x18]
script_007115da:
    INC EAX
script_007115db:
    MOV EDX, dword ptr [EBP - 0x14]
script_007115de:
    MOV dword ptr [EBP - 0x18], EAX
script_007115e1:
    CMP EAX, dword ptr [EDX + 0x110]
script_007115e7:
    JL script_0071159e
script_007115e9:
    MOV EAX, EDX
script_007115eb:
    MOV EDX, dword ptr [EAX + 0x114]
script_007115f1:
    TEST EDX, EDX
script_007115f3:
    JE script_00711601
script_007115f5:
    MOV ECX, dword ptr [EAX + 0x118]
script_007115fb:
    MOV EBX, dword ptr [ECX]
script_007115fd:
    PUSH EDX
script_007115fe:
    CALL dword ptr [EBX + 0x24]
script_00711601:
    MOV EAX, dword ptr [EBP - 0x44]
script_00711604:
    ADD EAX, 0xfc
script_00711609:
    MOV dword ptr [EBP - 0x6c], EAX
script_0071160c:
    MOV dword ptr [EBP - 4], 0x19
script_00711613:
    MOV dword ptr [EBP - 4], 0x15
script_0071161a:
    MOV EAX, dword ptr [EBP - 0x6c]
script_0071161d:
    MOV EDX, dword ptr [EAX + 8]
script_00711620:
    TEST EDX, EDX
script_00711622:
    JE script_0071162d
script_00711624:
    MOV ECX, dword ptr [EAX + 0xc]
script_00711627:
    MOV EAX, dword ptr [ECX]
script_00711629:
    PUSH EDX
script_0071162a:
    CALL dword ptr [EAX + 0x24]
script_0071162d:
    MOV EAX, dword ptr [EBP - 0x44]
script_00711630:
    ADD EAX, 0xec
script_00711635:
    MOV dword ptr [EBP - 0x74], EAX
script_00711638:
    MOV dword ptr [EBP - 4], 0x1a
script_0071163f:
    MOV dword ptr [EBP - 4], 0x14
script_00711646:
    MOV EAX, dword ptr [EBP - 0x74]
script_00711649:
    MOV EDX, dword ptr [EAX + 8]
script_0071164c:
    TEST EDX, EDX
script_0071164e:
    JE script_00711659
script_00711650:
    MOV ECX, dword ptr [EAX + 0xc]
script_00711653:
    MOV EAX, dword ptr [ECX]
script_00711655:
    PUSH EDX
script_00711656:
    CALL dword ptr [EAX + 0x24]
script_00711659:
    MOV EAX, dword ptr [EBP - 0x44]
script_0071165c:
    ADD EAX, 0xdc
script_00711661:
    MOV dword ptr [EBP - 0x7c], EAX
script_00711664:
    MOV dword ptr [EBP - 4], 0x1b
script_0071166b:
    MOV dword ptr [EBP - 4], 0x13
script_00711672:
    MOV EAX, dword ptr [EBP - 0x7c]
script_00711675:
    MOV EDX, dword ptr [EAX + 8]
script_00711678:
    TEST EDX, EDX
script_0071167a:
    JE script_00711685
script_0071167c:
    MOV ECX, dword ptr [EAX + 0xc]
script_0071167f:
    MOV EAX, dword ptr [ECX]
script_00711681:
    PUSH EDX
script_00711682:
    CALL dword ptr [EAX + 0x24]
script_00711685:
    MOV dword ptr [EBP - 4], 0x12
script_0071168c:
    MOV ECX, dword ptr [EBP - 0x44]
script_0071168f:
    ADD ECX, 0xa8
script_00711695:
    CALL scriptNative0071bbb8
script_0071169a:
    MOV dword ptr [EBP - 4], 4
script_007116a1:
    MOV ECX, dword ptr [EBP - 0x44]
script_007116a4:
    CALL scriptNative0071bd30
script_007116a9:
    MOV dword ptr [EBP - 0x5c], 0
script_007116b0:
    LEA EAX, [EBP - 0xc0]
script_007116b6:
    MOV dword ptr [EBP - 0x84], EAX
script_007116bc:
    MOV dword ptr [EBP - 4], 0x1c
script_007116c3:
    MOV dword ptr [EBP - 4], 4
script_007116ca:
    MOV EAX, dword ptr [EBP - 0x84]
script_007116d0:
    MOV EDX, dword ptr [EAX + 8]
script_007116d3:
    TEST EDX, EDX
script_007116d5:
    JE script_007116e0
script_007116d7:
    MOV ECX, dword ptr [EAX + 0xc]
script_007116da:
    MOV EAX, dword ptr [ECX]
script_007116dc:
    PUSH EDX
script_007116dd:
    CALL dword ptr [EAX + 0x24]
script_007116e0:
    XOR EAX, EAX
script_007116e2:
    MOV EDI, dword ptr [EBP - 0x30]
script_007116e5:
    MOV ESI, dword ptr [EBP - 0x2c]
script_007116e8:
    MOV EBX, dword ptr [EBP - 0x28]
script_007116eb:
    MOV ECX, dword ptr [EBP - 0xc]
script_007116ee:
    MOV dword ptr FS:[0], ECX
script_007116f5:
    MOV ESP, EBP
script_007116f7:
    POP EBP
script_007116f8:
    RET 4
script_007116fb:
    MOV ECX, offset scriptText00a04d40
script_00711700:
    MOV EDX, 0x2cc
script_00711705:
    CALL scriptDiagnosticContext
script_0071170a:
    MOV EAX, dword ptr [EBP - 0xb8]
script_00711710:
    TEST EAX, EAX
script_00711712:
    JE script_00711730
script_00711714:
    CMP dword ptr [EBP - 0xbc], 0
script_0071171b:
    JLE script_00711730
script_0071171d:
    PUSH EAX
script_0071171e:
    PUSH offset scriptText00a04ec0
script_00711723:
    CALL scriptDiagnosticFatal
script_00711728:
    ADD ESP, 8
script_0071172b:
    JMP script_00711543
script_00711730:
    MOV EAX, offset scriptText009bc520
script_00711735:
    JMP script_0071171d
