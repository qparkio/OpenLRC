//Full native 00561a9c; source only from output/garage_wheel_effect_and_loader_helpers.
loader_00561a9c:
    PUSH EBP
loader_00561a9d:
    MOV EBP,ESP
loader_00561a9f:
    PUSH -0x1
loader_00561aa1:
    PUSH offset lrcVehicleLoaderHandler00561a9c
loader_00561aa6:
    MOV EAX,FS:[0x0]
loader_00561aac:
    PUSH EAX
loader_00561aad:
    MOV dword ptr FS:[0x0],ESP
loader_00561ab4:
    SUB ESP,0x4c
loader_00561ab7:
    MOV dword ptr [EBP + -0x10],ESP
loader_00561aba:
    MOV dword ptr [EBP + -0x3c],EDI
loader_00561abd:
    MOV dword ptr [EBP + -0x38],ESI
loader_00561ac0:
    MOV dword ptr [EBP + -0x34],EBX
loader_00561ac3:
    LEA ESI,[ECX + 0x4]
loader_00561ac6:
    MOV dword ptr [EBP + -0x2c],ECX
loader_00561ac9:
    MOV EAX,dword ptr [ECX + 0x8]
loader_00561acc:
    LEA EBX,[EAX + 0x1]
loader_00561acf:
    MOV dword ptr [EBP + -0x30],EAX
loader_00561ad2:
    MOV EAX,dword ptr [ECX + 0x4]
loader_00561ad5:
    CMP EBX,EAX
loader_00561ad7:
    JG loader_00561ae6
loader_00561ad9:
    MOV EAX,ECX
loader_00561adb:
    MOV EDX,dword ptr [EAX + 0xc]
loader_00561ade:
    MOV dword ptr [EAX + 0x8],EBX
loader_00561ae1:
    MOV dword ptr [EBP + -0x24],EDX
loader_00561ae4:
    JMP loader_00561b4c
loader_00561ae6:
    JLE loader_00561b03
loader_00561ae8:
    ADD EBX,0x7
loader_00561aeb:
    MOV EAX,0x80000001
loader_00561af0:
    IMUL EBX
loader_00561af2:
    ADD EDX,EBX
loader_00561af4:
    SAR EDX,0x2
loader_00561af7:
    SAR EBX,0x1f
loader_00561afa:
    SUB EDX,EBX
loader_00561afc:
    ADD EDX,EDX
loader_00561afe:
    ADD EDX,EDX
loader_00561b00:
    LEA EBX,[EDX + EDX*0x1]
loader_00561b03:
    MOV EAX,ECX
loader_00561b05:
    MOV ECX,dword ptr [EAX + 0x10]
loader_00561b08:
    ADD EBX,EBX
loader_00561b0a:
    MOV dword ptr [EBP + -0x30],ECX
loader_00561b0d:
    ADD EBX,EBX
loader_00561b0f:
    ADD EBX,EBX
loader_00561b11:
    MOV EDX,dword ptr [ECX]
loader_00561b13:
    PUSH EBX
loader_00561b14:
    PUSH dword ptr [EAX + 0xc]
loader_00561b17:
    CALL dword ptr [EDX + 0x20]
loader_00561b1a:
    MOV dword ptr [EBP + -0x24],EAX
loader_00561b1d:
    MOV ECX,dword ptr [EBP + -0x30]
loader_00561b20:
    MOV EDX,dword ptr [ECX]
loader_00561b22:
    PUSH EAX
loader_00561b23:
    CALL dword ptr [EDX + 0x8]
loader_00561b26:
    MOV EDX,dword ptr [EBP + -0x24]
loader_00561b29:
    TEST EDX,EDX
loader_00561b2b:
    JZ loader_00561cf0
loader_00561b31:
    SHR EAX,0x3
loader_00561b34:
    MOV EBX,dword ptr [EBP + -0x2c]
loader_00561b37:
    MOV EDX,dword ptr [EBX + 0x8]
loader_00561b3a:
    MOV dword ptr [EBX + 0x4],EAX
loader_00561b3d:
    MOV EAX,dword ptr [EBP + -0x24]
loader_00561b40:
    LEA ECX,[EDX + 0x1]
loader_00561b43:
    MOV dword ptr [EBX + 0xc],EAX
loader_00561b46:
    MOV dword ptr [EBP + -0x30],EDX
loader_00561b49:
    MOV dword ptr [EBX + 0x8],ECX
loader_00561b4c:
    MOV EAX,dword ptr [EBP + -0x30]
loader_00561b4f:
    LEA EDX,[EAX + EAX*0x1]
loader_00561b52:
    ADD EDX,EDX
loader_00561b54:
    ADD EDX,EDX
loader_00561b56:
    MOV ESI,dword ptr [EBP + -0x24]
loader_00561b59:
    ADD ESI,EDX
loader_00561b5b:
    MOV dword ptr [EBP + -0x24],ESI
loader_00561b5e:
    MOV EBX,dword ptr [EBP + 0x8]
loader_00561b61:
    PUSHFD
    PUSH ECX
    PUSH EDX
    PUSH EAX
    MOV ECX,EBX
    CALL loaderBlockCount
    MOV EDI,EAX
    POP EAX
    POP EDX
    POP ECX
    POPFD
loader_00561b64:
    MOV dword ptr [ESI + 0x4],EDI
loader_00561b67:
    ADD EDI,EDI
loader_00561b69:
    ADD EDI,EDI
loader_00561b6b:
    ADD EDI,EDI
loader_00561b6d:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a30]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00561b73:
    MOV EAX,dword ptr [ECX]
loader_00561b75:
    PUSH EDI
loader_00561b76:
    CALL dword ptr [EAX + 0x10]
loader_00561b79:
    MOV EDX,ESI
loader_00561b7b:
    MOV ECX,dword ptr [EBP + 0x8]
loader_00561b7e:
    MOV dword ptr [EDX],EAX
loader_00561b80:
    XOR EAX,EAX
loader_00561b82:
    PUSH ECX
    PUSH EDX
    PUSH EAX
    CALL loaderBlockCount
    CMP EAX,0
    POP EAX
    POP EDX
    POP ECX
loader_00561b86:
    MOV dword ptr [EBP + -0x14],EAX
loader_00561b89:
    JLE loader_00561cd4
loader_00561b8f:
    MOV EAX,dword ptr [EBP + -0x14]
loader_00561b92:
    MOV ECX,dword ptr [EBP + 0x8]
loader_00561b95:
    PUSH EAX
loader_00561b96:
    CALL loaderGetBlock
loader_00561b9b:
    MOV EBX,EAX
loader_00561b9d:
    PUSH offset loaderText009bc520
loader_00561ba2:
    MOV ECX,EBX
loader_00561ba4:
    PUSH offset loaderText009bd4a4
loader_00561ba9:
    CALL loaderBlockString
loader_00561bae:
    MOV dword ptr [EBP + -0x20],EAX
loader_00561bb1:
    PUSH 0x42c80000
loader_00561bb6:
    MOV ECX,EBX
loader_00561bb8:
    PUSH offset loaderText009c01c8
loader_00561bbd:
    CALL loaderBlockReal
loader_00561bc2:
    FSTP dword ptr [EBP + -0x18]
loader_00561bc5:
    FLD dword ptr [EBP + -0x18]
loader_00561bc8:
    MOV EAX,dword ptr [EBP + -0x2c]
loader_00561bcb:
    MOV EDX,dword ptr [EAX + 0x5c]
loader_00561bce:
    FMUL dword ptr [loaderConstant008fc9e8]
loader_00561bd4:
    LEA ECX,[EBP + -0x50]
loader_00561bd7:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV EDI,dword ptr [EAX]
    POP EAX
loader_00561bdd:
    FSTP dword ptr [EBP + -0x18]
loader_00561be0:
    MOV ESI,0x0
loader_00561be5:
    MOV dword ptr [EBP + -0x1c],EDX
loader_00561be8:
    MOV dword ptr [EBP + -0x58],ECX
loader_00561beb:
    MOV dword ptr [EBP + -0x48],ESI
loader_00561bee:
    MOV dword ptr [EBP + -0x4c],ESI
loader_00561bf1:
    MOV dword ptr [EBP + -0x50],ESI
loader_00561bf4:
    MOV dword ptr [EBP + -0x44],EDI
loader_00561bf7:
    MOV dword ptr [EBP + -0x4],0x0
loader_00561bfe:
    MOV EAX,dword ptr [EBP + -0x20]
loader_00561c01:
    TEST EAX,EAX
loader_00561c03:
    JZ loader_00561c69
loader_00561c09:
    MOV EDI,EAX
loader_00561c0b:
    XOR EAX,EAX
loader_00561c0d:
    MOV DH,byte ptr [EDI]
loader_00561c0f:
    MOV ECX,EDI
loader_00561c11:
    TEST DH,DH
loader_00561c13:
    JZ loader_00561c1d
loader_00561c15:
    INC ECX
loader_00561c16:
    INC EAX
loader_00561c17:
    MOV DL,byte ptr [ECX]
loader_00561c19:
    TEST DL,DL
loader_00561c1b:
    JNZ loader_00561c15
loader_00561c1d:
    MOV ESI,EAX
loader_00561c1f:
    INC ESI
loader_00561c20:
    CMP ESI,dword ptr [EBP + -0x50]
loader_00561c23:
    JG loader_00561c2d
loader_00561c25:
    MOV dword ptr [EBP + -0x4c],ESI
loader_00561c28:
    MOV EBX,dword ptr [EBP + -0x48]
loader_00561c2b:
    JMP loader_00561c5b
loader_00561c2d:
    MOV ECX,dword ptr [EBP + -0x44]
loader_00561c30:
    MOV EDX,dword ptr [ECX]
loader_00561c32:
    MOV dword ptr [EBP + -0x28],ECX
loader_00561c35:
    PUSH ESI
loader_00561c36:
    PUSH dword ptr [EBP + -0x48]
loader_00561c39:
    CALL dword ptr [EDX + 0x20]
loader_00561c3c:
    MOV EBX,EAX
loader_00561c3e:
    MOV ECX,dword ptr [EBP + -0x28]
loader_00561c41:
    MOV EDX,dword ptr [ECX]
loader_00561c43:
    PUSH EBX
loader_00561c44:
    CALL dword ptr [EDX + 0x8]
loader_00561c47:
    TEST EBX,EBX
loader_00561c49:
    JZ loader_00561c69
loader_00561c4f:
    MOV dword ptr [EBP + -0x4c],ESI
loader_00561c52:
    SHR EAX,0x0
loader_00561c55:
    MOV dword ptr [EBP + -0x50],EAX
loader_00561c58:
    MOV dword ptr [EBP + -0x48],EBX
loader_00561c5b:
    PUSH ESI
loader_00561c5c:
    MOV EDX,dword ptr [EBP + -0x20]
loader_00561c5f:
    PUSH EDX
loader_00561c60:
    PUSH EBX
loader_00561c61:
    CALL loaderCopyBytes
loader_00561c66:
    ADD ESP,0xc
loader_00561c69:
    MOV dword ptr [EBP + -0x4],0x1
loader_00561c70:
    MOV ECX,dword ptr [EBP + -0x1c]
loader_00561c73:
    MOV EDX,dword ptr [ECX]
loader_00561c75:
    LEA EAX,[EBP + -0x50]
loader_00561c78:
    PUSH EAX
loader_00561c79:
    CALL dword ptr [EDX + 0x50]
loader_00561c7c:
    MOV dword ptr [EBP + -0x20],EAX
loader_00561c7f:
    LEA EAX,[EBP + -0x50]
loader_00561c82:
    MOV dword ptr [EBP + -0x40],EAX
loader_00561c85:
    MOV dword ptr [EBP + -0x4],0x2
loader_00561c8c:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_00561c93:
    MOV EAX,dword ptr [EBP + -0x48]
loader_00561c96:
    TEST EAX,EAX
loader_00561c98:
    JZ loader_00561ca3
loader_00561c9a:
    MOV ECX,dword ptr [EBP + -0x44]
loader_00561c9d:
    MOV EDX,dword ptr [ECX]
loader_00561c9f:
    PUSH EAX
loader_00561ca0:
    CALL dword ptr [EDX + 0x24]
loader_00561ca3:
    MOV EBX,dword ptr [EBP + -0x14]
loader_00561ca6:
    LEA EAX,[EBX + EBX*0x1]
loader_00561ca9:
    MOV EDX,dword ptr [EBP + -0x24]
loader_00561cac:
    MOV ECX,dword ptr [EDX]
loader_00561cae:
    MOV ESI,dword ptr [EBP + -0x20]
loader_00561cb1:
    CMP ESI,-0x1
loader_00561cb4:
    MOV dword ptr [ECX + EBX*0x8],ESI
loader_00561cb7:
    JZ loader_00561cc2
loader_00561cb9:
    MOV ECX,dword ptr [EDX]
loader_00561cbb:
    FLD dword ptr [EBP + -0x18]
loader_00561cbe:
    FSTP dword ptr [ECX + EAX*0x4 + 0x4]
loader_00561cc2:
    MOV EAX,EBX
loader_00561cc4:
    INC EAX
loader_00561cc5:
    MOV EDX,dword ptr [EBP + 0x8]
loader_00561cc8:
    MOV dword ptr [EBP + -0x14],EAX
loader_00561ccb:
    PUSH ECX
    PUSH EDX
    PUSH EAX
    MOV ECX,EDX
    CALL loaderBlockCount
    CMP dword ptr [ESP],EAX
    POP EAX
    POP EDX
    POP ECX
loader_00561cce:
    JL loader_00561b8f
loader_00561cd4:
    MOV EAX,dword ptr [EBP + -0x30]
loader_00561cd7:
    MOV EDI,dword ptr [EBP + -0x3c]
loader_00561cda:
    MOV ESI,dword ptr [EBP + -0x38]
loader_00561cdd:
    MOV EBX,dword ptr [EBP + -0x34]
loader_00561ce0:
    MOV ECX,dword ptr [EBP + -0xc]
loader_00561ce3:
    MOV dword ptr FS:[0x0],ECX
loader_00561cea:
    MOV ESP,EBP
loader_00561cec:
    POP EBP
loader_00561ced:
    RET 0x4
loader_00561cf0:
    MOV EBX,dword ptr [EBP + -0x2c]
loader_00561cf3:
    LEA ECX,[EBX + 0xc]
loader_00561cf6:
    LEA EDI,[EBX + 0x8]
loader_00561cf9:
    MOV EAX,0x8
loader_00561cfe:
    MOV EDX,ESI
loader_00561d00:
    PUSH EAX
loader_00561d01:
    PUSH 0x0
loader_00561d03:
    PUSH EAX
loader_00561d04:
    PUSH 0x1
loader_00561d06:
    PUSH dword ptr [EBX + 0x8]
loader_00561d09:
    PUSH dword ptr [EBX + 0x10]
loader_00561d0c:
    PUSH EDI
loader_00561d0d:
    CALL loaderInsertArray
loader_00561d12:
    MOV dword ptr [EBP + -0x30],EAX
loader_00561d15:
    MOV EAX,EBX
loader_00561d17:
    MOV EDX,dword ptr [EAX + 0xc]
loader_00561d1a:
    MOV dword ptr [EBP + -0x24],EDX
loader_00561d1d:
    JMP loader_00561b4c
