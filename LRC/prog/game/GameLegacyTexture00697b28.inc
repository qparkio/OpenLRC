//Complete native 00697b28 from output/garage_legacy_material_texture_factories; source only.
texture_00697b28:
    PUSH EDI
texture_00697b29:
    PUSH EBP
texture_00697b2a:
    SUB ESP,0x8
texture_00697b2d:
    MOV ECX,dword ptr [ESP + 0x14]
texture_00697b31:
    PUSH ECX
    MOV ECX,dword ptr [textureGlobal009b6a28]
    MOV EDX,dword ptr [ECX]
    POP ECX
texture_00697b37:
    CALL textureLoadColorImage
texture_00697b3c:
    MOV EBP,EAX
texture_00697b3e:
    TEST EBP,EBP
texture_00697b40:
    JZ texture_00697c1e
texture_00697b46:
    LEA EDX,[EBP + 0x4]
texture_00697b49:
    MOVSX ECX,word ptr [EBP + 0x2]
texture_00697b4d:
    MOVSX EAX,word ptr [EBP]
texture_00697b51:
    IMUL EAX,ECX
texture_00697b54:
    TEST EAX,EAX
texture_00697b56:
    JZ texture_00697bae
texture_00697b58:
    MOV dword ptr [ESP],EBX
texture_00697b5b:
    MOV dword ptr [ESP + 0x4],ESI
texture_00697b5f:
    MOVZX ECX,byte ptr [EDX]
texture_00697b62:
    NEG ECX
texture_00697b64:
    ADD ECX,0xff
texture_00697b6a:
    SAR ECX,0x1
texture_00697b6c:
    MOVZX EBX,byte ptr [EDX + 0x1]
texture_00697b70:
    NEG EBX
texture_00697b72:
    MOV byte ptr [EDX],CL
texture_00697b74:
    ADD EBX,0xff
texture_00697b7a:
    SAR EBX,0x1
texture_00697b7c:
    MOV byte ptr [EDX + 0x1],BL
texture_00697b7f:
    MOVZX ECX,byte ptr [EDX + 0x2]
texture_00697b83:
    NEG ECX
texture_00697b85:
    ADD ECX,0xff
texture_00697b8b:
    SAR ECX,0x1
texture_00697b8d:
    MOV byte ptr [EDX + 0x2],CL
texture_00697b90:
    MOVZX ECX,byte ptr [EDX + 0x3]
texture_00697b94:
    NEG ECX
texture_00697b96:
    ADD ECX,0xff
texture_00697b9c:
    SAR ECX,0x1
texture_00697b9e:
    MOV byte ptr [EDX + 0x3],CL
texture_00697ba1:
    ADD EDX,0x4
texture_00697ba4:
    DEC EAX
texture_00697ba5:
    JNZ texture_00697b5f
texture_00697ba7:
    MOV EBX,dword ptr [ESP]
texture_00697baa:
    MOV ESI,dword ptr [ESP + 0x4]
texture_00697bae:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00697bb4:
    MOV EDI,dword ptr [ECX]
texture_00697bb6:
    XOR EDX,EDX
texture_00697bb8:
    PUSH EDX
texture_00697bb9:
    PUSH EDX
texture_00697bba:
    PUSH EDX
texture_00697bbb:
    PUSH EDX
texture_00697bbc:
    PUSH EBP
texture_00697bbd:
    CALL dword ptr [EDI + 0x48]
texture_00697bc0:
    MOV EDI,EAX
texture_00697bc2:
    TEST EDI,EDI
texture_00697bc4:
    JNZ texture_00697bd9
texture_00697bc6:
    MOVZX EAX,byte ptr [ESP + 0x18]
texture_00697bcb:
    TEST EAX,EAX
texture_00697bcd:
    JNZ texture_00697bef
texture_00697bcf:
    XOR EAX,EAX
texture_00697bd1:
    ADD ESP,0x8
texture_00697bd4:
    POP EBP
texture_00697bd5:
    POP EDI
texture_00697bd6:
    RET 0x8
texture_00697bd9:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00697bdf:
    MOV EDX,dword ptr [ECX]
texture_00697be1:
    PUSH EBP
texture_00697be2:
    CALL dword ptr [EDX + 0x24]
texture_00697be5:
    MOV EAX,EDI
texture_00697be7:
    ADD ESP,0x8
texture_00697bea:
    POP EBP
texture_00697beb:
    POP EDI
texture_00697bec:
    RET 0x8
texture_00697bef:
    MOV ECX,offset textureText009fa26c
texture_00697bf4:
    MOV EDX,0xf8
texture_00697bf9:
    CALL textureDiagnosticContext
texture_00697bfe:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00697c04:
    MOV EAX,dword ptr [ECX]
texture_00697c06:
    CALL dword ptr [EAX + 0x10]
texture_00697c09:
    PUSH EAX
texture_00697c0a:
    MOV EAX,dword ptr [ESP + 0x18]
texture_00697c0e:
    PUSH EAX
texture_00697c0f:
    PUSH offset textureText009fa314
texture_00697c14:
    CALL textureDiagnosticFatal
texture_00697c19:
    ADD ESP,0xc
texture_00697c1c:
    JMP texture_00697bcf
texture_00697c1e:
    MOVZX EAX,byte ptr [ESP + 0x18]
texture_00697c23:
    TEST EAX,EAX
texture_00697c25:
    JNZ texture_00697c31
texture_00697c27:
    XOR EAX,EAX
texture_00697c29:
    ADD ESP,0x8
texture_00697c2c:
    POP EBP
texture_00697c2d:
    POP EDI
texture_00697c2e:
    RET 0x8
texture_00697c31:
    MOV ECX,offset textureText009fa26c
texture_00697c36:
    MOV EDX,0xef
texture_00697c3b:
    CALL textureDiagnosticContext
texture_00697c40:
    MOV EAX,dword ptr [ESP + 0x14]
texture_00697c44:
    PUSH EAX
texture_00697c45:
    PUSH offset textureText009fa2f8
texture_00697c4a:
    CALL textureDiagnosticFatal
texture_00697c4f:
    ADD ESP,0x8
texture_00697c52:
    JMP texture_00697c27
