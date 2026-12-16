//Native 00795cc4 from output/garage_texture_script_cleanup_and_strings; complete source body and original ownership.
script_00795cc4:
    PUSH EBP
script_00795cc5:
    MOV EBP,ESP
script_00795cc7:
    PUSH -0x1
script_00795cc9:
    PUSH offset lrcTextureScriptHandler00795cc4
script_00795cce:
    MOV EAX,FS:[0x0]
script_00795cd4:
    PUSH EAX
script_00795cd5:
    MOV dword ptr FS:[0x0],ESP
script_00795cdc:
    SUB ESP,0x18
script_00795cdf:
    MOV dword ptr [EBP + -0x10],ESP
script_00795ce2:
    MOV dword ptr [EBP + -0x20],EDI
script_00795ce5:
    MOV dword ptr [EBP + -0x1c],ESI
script_00795ce8:
    MOV dword ptr [EBP + -0x18],EBX
script_00795ceb:
    MOV EDI,ECX
script_00795ced:
    MOV EDX,dword ptr [EBP + 0xc]
script_00795cf0:
    MOV dword ptr [EBP + -0x14],EDX
script_00795cf3:
    MOV EDX,dword ptr [EBP + 0x8]
script_00795cf6:
    MOV EBX,dword ptr [EDI + 0xc]
script_00795cf9:
    MOV dword ptr [EDX + 0xc],EBX
script_00795cfc:
    XOR EAX,EAX
script_00795cfe:
    MOV dword ptr [EDX + 0x4],EAX
script_00795d01:
    MOV dword ptr [EDX],EAX
script_00795d03:
    MOV EAX,dword ptr [EDI + 0x4]
script_00795d06:
    TEST EAX,EAX
script_00795d08:
    JNZ script_00795d17
script_00795d0a:
    XOR ESI,ESI
script_00795d0c:
    XOR EAX,EAX
script_00795d0e:
    MOV dword ptr [EDX + 0x8],0x0
script_00795d15:
    JMP script_00795d33
script_00795d17:
    MOV EDX,dword ptr [EBX]
script_00795d19:
    MOV ECX,EBX
script_00795d1b:
    PUSH EAX
script_00795d1c:
    CALL dword ptr [EDX + 0x10]
script_00795d1f:
    MOV ESI,EAX
script_00795d21:
    MOV EDX,dword ptr [EBX]
script_00795d23:
    MOV ECX,EBX
script_00795d25:
    PUSH ESI
script_00795d26:
    CALL dword ptr [EDX + 0x8]
script_00795d29:
    MOV EDX,dword ptr [EBP + 0x8]
script_00795d2c:
    TEST ESI,ESI
script_00795d2e:
    MOV dword ptr [EDX + 0x8],ESI
script_00795d31:
    JZ script_00795d48
script_00795d33:
    MOV EBX,dword ptr [EDI + 0x4]
script_00795d36:
    MOV dword ptr [EDX + 0x4],EBX
script_00795d39:
    MOV dword ptr [EDX],EAX
script_00795d3b:
    PUSH EBX
script_00795d3c:
    PUSH dword ptr [EDI + 0x8]
script_00795d3f:
    PUSH ESI
script_00795d40:
    CALL scriptCopyBytes
script_00795d45:
    ADD ESP,0xc
script_00795d48:
    MOV dword ptr [EBP + -0x24],0x1
script_00795d4f:
    MOV dword ptr [EBP + -0x4],0x0
script_00795d56:
    MOV EDX,dword ptr [EBP + 0x8]
script_00795d59:
    MOV EAX,dword ptr [EDX + 0x4]
script_00795d5c:
    TEST EAX,EAX
script_00795d5e:
    JNZ script_00795da9
script_00795d60:
    CMP dword ptr [EDX],0x0
script_00795d63:
    JLE script_00795d71
script_00795d65:
    MOV dword ptr [EDX + 0x4],0x1
script_00795d6c:
    MOV EBX,dword ptr [EDX + 0x8]
script_00795d6f:
    JMP script_00795da0
script_00795d71:
    MOV ESI,dword ptr [EDX + 0xc]
script_00795d74:
    MOV EAX,dword ptr [ESI]
script_00795d76:
    MOV ECX,ESI
script_00795d78:
    PUSH 0x1
script_00795d7a:
    PUSH dword ptr [EDX + 0x8]
script_00795d7d:
    CALL dword ptr [EAX + 0x20]
script_00795d80:
    MOV EBX,EAX
script_00795d82:
    MOV EDX,dword ptr [ESI]
script_00795d84:
    MOV ECX,ESI
script_00795d86:
    PUSH EBX
script_00795d87:
    CALL dword ptr [EDX + 0x8]
script_00795d8a:
    TEST EBX,EBX
script_00795d8c:
    JZ script_00795df0
script_00795d8e:
    MOV EDX,dword ptr [EBP + 0x8]
script_00795d91:
    SHR EAX,0x0
script_00795d94:
    MOV dword ptr [EDX + 0x4],0x1
script_00795d9b:
    MOV dword ptr [EDX],EAX
script_00795d9d:
    MOV dword ptr [EDX + 0x8],EBX
script_00795da0:
    MOV byte ptr [EBX],0x0
script_00795da3:
    MOV EDX,dword ptr [EBP + 0x8]
script_00795da6:
    MOV EAX,dword ptr [EDX + 0x4]
script_00795da9:
    MOV ECX,dword ptr [EBP + -0x14]
script_00795dac:
    MOV EDI,dword ptr [ECX + 0x4]
script_00795daf:
    TEST EDI,EDI
script_00795db1:
    JLE script_00795dec
script_00795db3:
    DEC EDI
script_00795db4:
    DEC EAX
script_00795db5:
    LEA ECX,[EDX + 0x8]
script_00795db8:
    LEA ESI,[EDX + 0x4]
script_00795dbb:
    PUSH 0x8
script_00795dbd:
    MOV EBX,dword ptr [EBP + -0x14]
script_00795dc0:
    PUSH dword ptr [EBX + 0x8]
script_00795dc3:
    PUSH 0x1
script_00795dc5:
    PUSH EDI
script_00795dc6:
    PUSH EAX
script_00795dc7:
    PUSH dword ptr [EDX + 0xc]
script_00795dca:
    PUSH ESI
script_00795dcb:
    CALL scriptInsertArray
script_00795dd0:
    MOV EAX,dword ptr [EBP + 0x8]
script_00795dd3:
    MOV EDI,dword ptr [EBP + -0x20]
script_00795dd6:
    MOV ESI,dword ptr [EBP + -0x1c]
script_00795dd9:
    MOV EBX,dword ptr [EBP + -0x18]
script_00795ddc:
    MOV ECX,dword ptr [EBP + -0xc]
script_00795ddf:
    MOV dword ptr FS:[0x0],ECX
script_00795de6:
    MOV ESP,EBP
script_00795de8:
    POP EBP
script_00795de9:
    RET 0x8
script_00795dec:
    XOR EDI,EDI
script_00795dee:
    JMP script_00795db4
script_00795df0:
    MOV dword ptr [EBP + -0x24],0x0
script_00795df7:
    MOV EAX,dword ptr [EBP + 0x8]
script_00795dfa:
    MOV EDI,dword ptr [EBP + -0x20]
script_00795dfd:
    MOV ESI,dword ptr [EBP + -0x1c]
script_00795e00:
    MOV EBX,dword ptr [EBP + -0x18]
script_00795e03:
    MOV ECX,dword ptr [EBP + -0xc]
script_00795e06:
    MOV dword ptr FS:[0x0],ECX
script_00795e0d:
    MOV ESP,EBP
script_00795e0f:
    POP EBP
script_00795e10:
    RET 0x8
