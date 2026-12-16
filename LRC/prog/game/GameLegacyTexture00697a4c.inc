//Complete native 00697a4c from output/garage_legacy_material_texture_factories; source only.
texture_00697a4c:
    PUSH EDI
texture_00697a4d:
    PUSH EBP
texture_00697a4e:
    MOV ECX,dword ptr [ESP + 0xc]
texture_00697a52:
    PUSH ECX
    MOV ECX,dword ptr [textureGlobal009b6a28]
    MOV EDX,dword ptr [ECX]
    POP ECX
texture_00697a58:
    CALL textureLoadColorImage
texture_00697a5d:
    MOV EDI,EAX
texture_00697a5f:
    TEST EDI,EDI
texture_00697a61:
    JZ texture_00697af4
texture_00697a67:
    LEA EDX,[EDI + 0x4]
texture_00697a6a:
    MOVSX ECX,word ptr [EDI + 0x2]
texture_00697a6e:
    MOVSX EAX,word ptr [EDI]
texture_00697a71:
    IMUL EAX,ECX
texture_00697a74:
    TEST EAX,EAX
texture_00697a76:
    JZ texture_00697a8a
texture_00697a78:
    MOV ECX,dword ptr [EDX]
texture_00697a7a:
    SHR ECX,0x1
texture_00697a7c:
    AND ECX,0x7f7f7f7f
texture_00697a82:
    MOV dword ptr [EDX],ECX
texture_00697a84:
    ADD EDX,0x4
texture_00697a87:
    DEC EAX
texture_00697a88:
    JNZ texture_00697a78
texture_00697a8a:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00697a90:
    MOV EBP,dword ptr [ECX]
texture_00697a92:
    XOR EDX,EDX
texture_00697a94:
    PUSH EDX
texture_00697a95:
    PUSH EDX
texture_00697a96:
    PUSH EDX
texture_00697a97:
    PUSH EDX
texture_00697a98:
    PUSH EDI
texture_00697a99:
    CALL dword ptr [EBP + 0x48]
texture_00697a9c:
    MOV EBP,EAX
texture_00697a9e:
    TEST EBP,EBP
texture_00697aa0:
    JNZ texture_00697ab2
texture_00697aa2:
    MOVZX EAX,byte ptr [ESP + 0x10]
texture_00697aa7:
    TEST EAX,EAX
texture_00697aa9:
    JNZ texture_00697ac5
texture_00697aab:
    XOR EAX,EAX
texture_00697aad:
    POP EBP
texture_00697aae:
    POP EDI
texture_00697aaf:
    RET 0x8
texture_00697ab2:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00697ab8:
    MOV EDX,dword ptr [ECX]
texture_00697aba:
    PUSH EDI
texture_00697abb:
    CALL dword ptr [EDX + 0x24]
texture_00697abe:
    MOV EAX,EBP
texture_00697ac0:
    POP EBP
texture_00697ac1:
    POP EDI
texture_00697ac2:
    RET 0x8
texture_00697ac5:
    MOV ECX,offset textureText009fa26c
texture_00697aca:
    MOV EDX,0xe4
texture_00697acf:
    CALL textureDiagnosticContext
texture_00697ad4:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00697ada:
    MOV EAX,dword ptr [ECX]
texture_00697adc:
    CALL dword ptr [EAX + 0x10]
texture_00697adf:
    PUSH EAX
texture_00697ae0:
    MOV EAX,dword ptr [ESP + 0x10]
texture_00697ae4:
    PUSH EAX
texture_00697ae5:
    PUSH offset textureText009fa314
texture_00697aea:
    CALL textureDiagnosticFatal
texture_00697aef:
    ADD ESP,0xc
texture_00697af2:
    JMP texture_00697aab
texture_00697af4:
    MOVZX EAX,byte ptr [ESP + 0x10]
texture_00697af9:
    TEST EAX,EAX
texture_00697afb:
    JNZ texture_00697b04
texture_00697afd:
    XOR EAX,EAX
texture_00697aff:
    POP EBP
texture_00697b00:
    POP EDI
texture_00697b01:
    RET 0x8
texture_00697b04:
    MOV ECX,offset textureText009fa26c
texture_00697b09:
    MOV EDX,0xdf
texture_00697b0e:
    CALL textureDiagnosticContext
texture_00697b13:
    MOV EAX,dword ptr [ESP + 0xc]
texture_00697b17:
    PUSH EAX
texture_00697b18:
    PUSH offset textureText009fa2f8
texture_00697b1d:
    CALL textureDiagnosticFatal
texture_00697b22:
    ADD ESP,0x8
texture_00697b25:
    JMP texture_00697afd
