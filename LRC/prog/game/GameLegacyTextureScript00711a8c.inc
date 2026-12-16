//Native 00711a8c from output/garage_texture_script_cleanup_and_strings; complete source body and original ownership.
script_00711a8c:
    PUSH EBP
script_00711a8d:
    MOV EBP,ESP
script_00711a8f:
    PUSH -0x1
script_00711a91:
    PUSH offset lrcTextureScriptHandler00711a8c
script_00711a96:
    MOV EAX,FS:[0x0]
script_00711a9c:
    PUSH EAX
script_00711a9d:
    MOV dword ptr FS:[0x0],ESP
script_00711aa4:
    SUB ESP,0x38
script_00711aa7:
    MOV dword ptr [EBP + -0x10],ESP
script_00711aaa:
    MOV dword ptr [EBP + -0x24],EDI
script_00711aad:
    MOV dword ptr [EBP + -0x20],ESI
script_00711ab0:
    MOV dword ptr [EBP + -0x1c],EBX
script_00711ab3:
    MOV dword ptr [EBP + -0x28],ECX
script_00711ab6:
    MOV dword ptr [EBP + -0x4],0x0
script_00711abd:
    MOV dword ptr [EBP + -0x4],0x1
script_00711ac4:
    MOV dword ptr [EBP + -0x4],0x2
script_00711acb:
    MOV dword ptr [EBP + -0x4],0x3
script_00711ad2:
    MOV dword ptr [EBP + -0x4],0x4
script_00711ad9:
    MOV dword ptr [EBP + -0x4],0x5
script_00711ae0:
    MOV dword ptr [EBP + -0x4],0x4
script_00711ae7:
    MOV EDX,dword ptr [EBP + -0x28]
script_00711aea:
    XOR EAX,EAX
script_00711aec:
    CMP dword ptr [EDX + 0x110],0x0
script_00711af3:
    MOV dword ptr [EBP + -0x18],EDX
script_00711af6:
    MOV dword ptr [EBP + -0x14],EAX
script_00711af9:
    JLE script_00711b46
script_00711afb:
    MOV EAX,dword ptr [EBP + -0x14]
script_00711afe:
    LEA ECX,[EAX + EAX*0x1]
script_00711b01:
    ADD ECX,ECX
script_00711b03:
    ADD ECX,ECX
script_00711b05:
    ADD ECX,ECX
script_00711b07:
    MOV EDX,dword ptr [EBP + -0x18]
script_00711b0a:
    ADD ECX,dword ptr [EDX + 0x114]
script_00711b10:
    MOV dword ptr [EBP + -0x2c],ECX
script_00711b13:
    MOV dword ptr [EBP + -0x4],0x6
script_00711b1a:
    MOV dword ptr [EBP + -0x4],0x4
script_00711b21:
    MOV EAX,dword ptr [EBP + -0x2c]
script_00711b24:
    MOV EDX,dword ptr [EAX + 0x8]
script_00711b27:
    TEST EDX,EDX
script_00711b29:
    JZ script_00711b34
script_00711b2b:
    MOV ECX,dword ptr [EAX + 0xc]
script_00711b2e:
    MOV EAX,dword ptr [ECX]
script_00711b30:
    PUSH EDX
script_00711b31:
    CALL dword ptr [EAX + 0x24]
script_00711b34:
    MOV EAX,dword ptr [EBP + -0x14]
script_00711b37:
    INC EAX
script_00711b38:
    MOV EDX,dword ptr [EBP + -0x18]
script_00711b3b:
    MOV dword ptr [EBP + -0x14],EAX
script_00711b3e:
    CMP EAX,dword ptr [EDX + 0x110]
script_00711b44:
    JL script_00711afb
script_00711b46:
    MOV EAX,EDX
script_00711b48:
    MOV EDX,dword ptr [EAX + 0x114]
script_00711b4e:
    TEST EDX,EDX
script_00711b50:
    JZ script_00711b5e
script_00711b52:
    MOV ECX,dword ptr [EAX + 0x118]
script_00711b58:
    MOV EBX,dword ptr [ECX]
script_00711b5a:
    PUSH EDX
script_00711b5b:
    CALL dword ptr [EBX + 0x24]
script_00711b5e:
    MOV EAX,dword ptr [EBP + -0x28]
script_00711b61:
    ADD EAX,0xfc
script_00711b66:
    MOV dword ptr [EBP + -0x34],EAX
script_00711b69:
    MOV dword ptr [EBP + -0x4],0x7
script_00711b70:
    MOV dword ptr [EBP + -0x4],0x3
script_00711b77:
    MOV EAX,dword ptr [EBP + -0x34]
script_00711b7a:
    MOV EDX,dword ptr [EAX + 0x8]
script_00711b7d:
    TEST EDX,EDX
script_00711b7f:
    JZ script_00711b8a
script_00711b81:
    MOV ECX,dword ptr [EAX + 0xc]
script_00711b84:
    MOV EAX,dword ptr [ECX]
script_00711b86:
    PUSH EDX
script_00711b87:
    CALL dword ptr [EAX + 0x24]
script_00711b8a:
    MOV EAX,dword ptr [EBP + -0x28]
script_00711b8d:
    ADD EAX,0xec
script_00711b92:
    MOV dword ptr [EBP + -0x3c],EAX
script_00711b95:
    MOV dword ptr [EBP + -0x4],0x8
script_00711b9c:
    MOV dword ptr [EBP + -0x4],0x2
script_00711ba3:
    MOV EAX,dword ptr [EBP + -0x3c]
script_00711ba6:
    MOV EDX,dword ptr [EAX + 0x8]
script_00711ba9:
    TEST EDX,EDX
script_00711bab:
    JZ script_00711bb6
script_00711bad:
    MOV ECX,dword ptr [EAX + 0xc]
script_00711bb0:
    MOV EAX,dword ptr [ECX]
script_00711bb2:
    PUSH EDX
script_00711bb3:
    CALL dword ptr [EAX + 0x24]
script_00711bb6:
    MOV EAX,dword ptr [EBP + -0x28]
script_00711bb9:
    ADD EAX,0xdc
script_00711bbe:
    MOV dword ptr [EBP + -0x44],EAX
script_00711bc1:
    MOV dword ptr [EBP + -0x4],0x9
script_00711bc8:
    MOV dword ptr [EBP + -0x4],0x1
script_00711bcf:
    MOV EAX,dword ptr [EBP + -0x44]
script_00711bd2:
    MOV EDX,dword ptr [EAX + 0x8]
script_00711bd5:
    TEST EDX,EDX
script_00711bd7:
    JZ script_00711be2
script_00711bd9:
    MOV ECX,dword ptr [EAX + 0xc]
script_00711bdc:
    MOV EAX,dword ptr [ECX]
script_00711bde:
    PUSH EDX
script_00711bdf:
    CALL dword ptr [EAX + 0x24]
script_00711be2:
    MOV dword ptr [EBP + -0x4],0x0
script_00711be9:
    MOV ECX,dword ptr [EBP + -0x28]
script_00711bec:
    ADD ECX,0xa8
script_00711bf2:
    CALL scriptNative0071bbb8
script_00711bf7:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_00711bfe:
    MOV ECX,dword ptr [EBP + -0x28]
script_00711c01:
    CALL scriptNative0071bd30
script_00711c06:
    MOV EDI,dword ptr [EBP + -0x24]
script_00711c09:
    MOV ESI,dword ptr [EBP + -0x20]
script_00711c0c:
    MOV EBX,dword ptr [EBP + -0x1c]
script_00711c0f:
    MOV ECX,dword ptr [EBP + -0xc]
script_00711c12:
    MOV dword ptr FS:[0x0],ECX
script_00711c19:
    MOV ESP,EBP
script_00711c1b:
    POP EBP
script_00711c1c:
    RET
