//Native 0071eb28 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071eb28:
    PUSH EBP
script_0071eb29:
    MOV EBP,ESP
script_0071eb2b:
    PUSH -0x1
script_0071eb2d:
    PUSH offset lrcTextureScriptHandler0071eb28
script_0071eb32:
    MOV EAX,FS:[0x0]
script_0071eb38:
    PUSH EAX
script_0071eb39:
    MOV dword ptr FS:[0x0],ESP
script_0071eb40:
    SUB ESP,0x68
script_0071eb43:
    MOV dword ptr [EBP + -0x10],ESP
script_0071eb46:
    MOV dword ptr [EBP + -0x20],EDI
script_0071eb49:
    MOV dword ptr [EBP + -0x1c],ESI
script_0071eb4c:
    MOV dword ptr [EBP + -0x18],EBX
script_0071eb4f:
    MOV EAX,dword ptr [ECX + 0x4]
script_0071eb52:
    MOV dword ptr [EBP + -0x14],EAX
script_0071eb55:
    TEST EAX,EAX
script_0071eb57:
    JZ script_0071ed32
script_0071eb5d:
    LEA EAX,[EBP + -0x44]
script_0071eb60:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071eb66:
    MOV EDX,0x0
script_0071eb6b:
    MOV dword ptr [EBP + -0x5c],EAX
script_0071eb6e:
    MOV dword ptr [EBP + -0x3c],EDX
script_0071eb71:
    MOV dword ptr [EBP + -0x40],EDX
script_0071eb74:
    MOV dword ptr [EBP + -0x44],EDX
script_0071eb77:
    MOV dword ptr [EBP + -0x38],ECX
script_0071eb7a:
    MOV dword ptr [EBP + -0x4],0x0
script_0071eb81:
    MOV EAX,offset scriptText00a062c0
script_0071eb86:
    TEST EAX,EAX
script_0071eb88:
    JZ script_0071ebf5
script_0071eb8e:
    MOV EAX,dword ptr [EBP + -0x44]
script_0071eb91:
    CMP EAX,0x11
script_0071eb94:
    JL script_0071eba2
script_0071eb96:
    MOV dword ptr [EBP + -0x40],0x11
script_0071eb9d:
    MOV EBX,dword ptr [EBP + -0x3c]
script_0071eba0:
    JMP script_0071ebd3
script_0071eba2:
    MOV ESI,dword ptr [EBP + -0x38]
script_0071eba5:
    MOV EAX,dword ptr [ESI]
script_0071eba7:
    MOV ECX,ESI
script_0071eba9:
    PUSH 0x11
script_0071ebab:
    PUSH dword ptr [EBP + -0x3c]
script_0071ebae:
    CALL dword ptr [EAX + 0x20]
script_0071ebb1:
    MOV EBX,EAX
script_0071ebb3:
    MOV EDX,dword ptr [ESI]
script_0071ebb5:
    MOV ECX,ESI
script_0071ebb7:
    PUSH EBX
script_0071ebb8:
    CALL dword ptr [EDX + 0x8]
script_0071ebbb:
    TEST EBX,EBX
script_0071ebbd:
    JZ script_0071ebf5
script_0071ebc3:
    MOV dword ptr [EBP + -0x40],0x11
script_0071ebca:
    SHR EAX,0x0
script_0071ebcd:
    MOV dword ptr [EBP + -0x44],EAX
script_0071ebd0:
    MOV dword ptr [EBP + -0x3c],EBX
script_0071ebd3:
    MOV EAX,offset scriptText00a062c0
script_0071ebd8:
    MOV ESI,dword ptr [EAX]
script_0071ebda:
    MOV EDI,dword ptr [EAX + 0x4]
script_0071ebdd:
    MOV dword ptr [EBX],ESI
script_0071ebdf:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071ebe2:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071ebe5:
    MOV dword ptr [EBX + 0x4],EDI
script_0071ebe8:
    MOV dword ptr [EBX + 0x8],EDX
script_0071ebeb:
    MOV dword ptr [EBX + 0xc],ECX
script_0071ebee:
    MOVZX EDX,byte ptr [EAX + 0x10]
script_0071ebf2:
    MOV byte ptr [EBX + 0x10],DL
script_0071ebf5:
    MOV dword ptr [EBP + -0x4],0x1
script_0071ebfc:
    LEA EAX,[EBP + -0x54]
script_0071ebff:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071ec05:
    MOV EDX,0x0
script_0071ec0a:
    MOV dword ptr [EBP + -0x64],EAX
script_0071ec0d:
    MOV dword ptr [EBP + -0x4c],EDX
script_0071ec10:
    MOV dword ptr [EBP + -0x50],EDX
script_0071ec13:
    MOV dword ptr [EBP + -0x54],EDX
script_0071ec16:
    MOV dword ptr [EBP + -0x48],ECX
script_0071ec19:
    MOV dword ptr [EBP + -0x4],0x2
script_0071ec20:
    MOV EAX,dword ptr [EBP + 0x8]
script_0071ec23:
    TEST EAX,EAX
script_0071ec25:
    JZ script_0071ec8a
script_0071ec2b:
    MOV EDI,dword ptr [EBP + 0x8]
script_0071ec2e:
    XOR EAX,EAX
script_0071ec30:
    MOV DH,byte ptr [EDI]
script_0071ec32:
    MOV ECX,EDI
script_0071ec34:
    TEST DH,DH
script_0071ec36:
    JZ script_0071ec40
script_0071ec38:
    INC ECX
script_0071ec39:
    INC EAX
script_0071ec3a:
    MOV DL,byte ptr [ECX]
script_0071ec3c:
    TEST DL,DL
script_0071ec3e:
    JNZ script_0071ec38
script_0071ec40:
    MOV EDI,EAX
script_0071ec42:
    INC EDI
script_0071ec43:
    CMP EDI,dword ptr [EBP + -0x54]
script_0071ec46:
    JG script_0071ec50
script_0071ec48:
    MOV dword ptr [EBP + -0x50],EDI
script_0071ec4b:
    MOV EBX,dword ptr [EBP + -0x4c]
script_0071ec4e:
    JMP script_0071ec7c
script_0071ec50:
    MOV ESI,dword ptr [EBP + -0x48]
script_0071ec53:
    MOV EDX,dword ptr [ESI]
script_0071ec55:
    MOV ECX,ESI
script_0071ec57:
    PUSH EDI
script_0071ec58:
    PUSH dword ptr [EBP + -0x4c]
script_0071ec5b:
    CALL dword ptr [EDX + 0x20]
script_0071ec5e:
    MOV EBX,EAX
script_0071ec60:
    MOV EDX,dword ptr [ESI]
script_0071ec62:
    MOV ECX,ESI
script_0071ec64:
    PUSH EBX
script_0071ec65:
    CALL dword ptr [EDX + 0x8]
script_0071ec68:
    TEST EBX,EBX
script_0071ec6a:
    JZ script_0071ec8a
script_0071ec70:
    MOV dword ptr [EBP + -0x50],EDI
script_0071ec73:
    SHR EAX,0x0
script_0071ec76:
    MOV dword ptr [EBP + -0x54],EAX
script_0071ec79:
    MOV dword ptr [EBP + -0x4c],EBX
script_0071ec7c:
    PUSH EDI
script_0071ec7d:
    MOV EDX,dword ptr [EBP + 0x8]
script_0071ec80:
    PUSH EDX
script_0071ec81:
    PUSH EBX
script_0071ec82:
    CALL scriptCopyBytes
script_0071ec87:
    ADD ESP,0xc
script_0071ec8a:
    MOV dword ptr [EBP + -0x4],0x3
script_0071ec91:
    LEA EDX,[EBP + -0x74]
script_0071ec94:
    LEA EAX,[EBP + -0x54]
script_0071ec97:
    LEA ECX,[EBP + -0x44]
script_0071ec9a:
    PUSH EAX
script_0071ec9b:
    PUSH EDX
script_0071ec9c:
    CALL scriptNative00795cc4
script_0071eca1:
    MOV dword ptr [EBP + -0x4],0x4
script_0071eca8:
    MOV EDX,dword ptr [EBP + -0x6c]
script_0071ecab:
    TEST EDX,EDX
script_0071ecad:
    JZ script_0071ed4b
script_0071ecb3:
    CMP dword ptr [EBP + -0x70],0x0
script_0071ecb7:
    JLE script_0071ed4b
script_0071ecbd:
    MOV ECX,dword ptr [EBP + -0x14]
script_0071ecc0:
    MOV EAX,dword ptr [ECX]
script_0071ecc2:
    PUSH EDX
script_0071ecc3:
    CALL dword ptr [EAX + 0x4]
script_0071ecc6:
    LEA EAX,[EBP + -0x74]
script_0071ecc9:
    MOV dword ptr [EBP + -0x24],EAX
script_0071eccc:
    MOV dword ptr [EBP + -0x4],0x5
script_0071ecd3:
    MOV dword ptr [EBP + -0x4],0x3
script_0071ecda:
    MOV EAX,dword ptr [EBP + -0x6c]
script_0071ecdd:
    TEST EAX,EAX
script_0071ecdf:
    JZ script_0071ecea
script_0071ece1:
    MOV ECX,dword ptr [EBP + -0x68]
script_0071ece4:
    MOV EDX,dword ptr [ECX]
script_0071ece6:
    PUSH EAX
script_0071ece7:
    CALL dword ptr [EDX + 0x24]
script_0071ecea:
    LEA EAX,[EBP + -0x54]
script_0071eced:
    MOV dword ptr [EBP + -0x2c],EAX
script_0071ecf0:
    MOV dword ptr [EBP + -0x4],0x6
script_0071ecf7:
    MOV dword ptr [EBP + -0x4],0x1
script_0071ecfe:
    MOV EAX,dword ptr [EBP + -0x4c]
script_0071ed01:
    TEST EAX,EAX
script_0071ed03:
    JZ script_0071ed0e
script_0071ed05:
    MOV ECX,dword ptr [EBP + -0x48]
script_0071ed08:
    MOV EDX,dword ptr [ECX]
script_0071ed0a:
    PUSH EAX
script_0071ed0b:
    CALL dword ptr [EDX + 0x24]
script_0071ed0e:
    LEA EAX,[EBP + -0x44]
script_0071ed11:
    MOV dword ptr [EBP + -0x34],EAX
script_0071ed14:
    MOV dword ptr [EBP + -0x4],0x7
script_0071ed1b:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_0071ed22:
    MOV EAX,dword ptr [EBP + -0x3c]
script_0071ed25:
    TEST EAX,EAX
script_0071ed27:
    JZ script_0071ed32
script_0071ed29:
    MOV ECX,dword ptr [EBP + -0x38]
script_0071ed2c:
    MOV EDX,dword ptr [ECX]
script_0071ed2e:
    PUSH EAX
script_0071ed2f:
    CALL dword ptr [EDX + 0x24]
script_0071ed32:
    MOV EDI,dword ptr [EBP + -0x20]
script_0071ed35:
    MOV ESI,dword ptr [EBP + -0x1c]
script_0071ed38:
    MOV EBX,dword ptr [EBP + -0x18]
script_0071ed3b:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071ed3e:
    MOV dword ptr FS:[0x0],ECX
script_0071ed45:
    MOV ESP,EBP
script_0071ed47:
    POP EBP
script_0071ed48:
    RET 0x4
script_0071ed4b:
    MOV EDX,offset scriptText009bc520
script_0071ed50:
    JMP script_0071ecbd
