//Native 00714e6c from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_00714e6c:
    PUSH EDI
script_00714e6d:
    PUSH ESI
script_00714e6e:
    PUSH EBP
script_00714e6f:
    PUSH EBX
script_00714e70:
    PUSH ESI
script_00714e71:
    MOV EBX,ECX
script_00714e73:
    MOV EAX,dword ptr [ESP + 0x1c]
script_00714e77:
    TEST EAX,EAX
script_00714e79:
    JZ script_00714f1b
script_00714e7f:
    MOV EDI,dword ptr [ESP + 0x1c]
script_00714e83:
    XOR EAX,EAX
script_00714e85:
    MOV DH,byte ptr [EDI]
script_00714e87:
    MOV ECX,EDI
script_00714e89:
    TEST DH,DH
script_00714e8b:
    JZ script_00714e95
script_00714e8d:
    INC ECX
script_00714e8e:
    INC EAX
script_00714e8f:
    MOV DL,byte ptr [ECX]
script_00714e91:
    TEST DL,DL
script_00714e93:
    JNZ script_00714e8d
script_00714e95:
    MOV EDI,EAX
script_00714e97:
    INC EDI
script_00714e98:
    CMP EDI,dword ptr [EBX + 0xdc]
script_00714e9e:
    JG script_00714eae
script_00714ea0:
    MOV dword ptr [EBX + 0xe0],EDI
script_00714ea6:
    MOV EBP,dword ptr [EBX + 0xe4]
script_00714eac:
    JMP script_00714ee5
script_00714eae:
    MOV ESI,dword ptr [EBX + 0xe8]
script_00714eb4:
    MOV EDX,dword ptr [ESI]
script_00714eb6:
    MOV ECX,ESI
script_00714eb8:
    PUSH EDI
script_00714eb9:
    PUSH dword ptr [EBX + 0xe4]
script_00714ebf:
    CALL dword ptr [EDX + 0x20]
script_00714ec2:
    MOV EBP,EAX
script_00714ec4:
    MOV EDX,dword ptr [ESI]
script_00714ec6:
    MOV ECX,ESI
script_00714ec8:
    PUSH EBP
script_00714ec9:
    CALL dword ptr [EDX + 0x8]
script_00714ecc:
    TEST EBP,EBP
script_00714ece:
    JZ script_00714ef4
script_00714ed0:
    MOV dword ptr [EBX + 0xe0],EDI
script_00714ed6:
    SHR EAX,0x0
script_00714ed9:
    MOV dword ptr [EBX + 0xdc],EAX
script_00714edf:
    MOV dword ptr [EBX + 0xe4],EBP
script_00714ee5:
    PUSH EDI
script_00714ee6:
    MOV EDX,dword ptr [ESP + 0x20]
script_00714eea:
    PUSH EDX
script_00714eeb:
    PUSH EBP
script_00714eec:
    CALL scriptCopyBytes
script_00714ef1:
    ADD ESP,0xc
script_00714ef4:
    MOV EAX,dword ptr [ESP + 0x18]
script_00714ef8:
    CMP EAX,0x1
script_00714efb:
    JZ script_00714f05
script_00714efd:
    MOV EAX,dword ptr [ESP + 0x18]
script_00714f01:
    TEST EAX,EAX
script_00714f03:
    JNZ script_00714f13
script_00714f05:
    LEA EAX,[ESP]
script_00714f08:
    PUSH offset scriptStopThrowInfo
script_00714f0d:
    PUSH EAX
script_00714f0e:
    CALL scriptThrowStop
script_00714f13:
    POP ECX
script_00714f14:
    POP EBX
script_00714f15:
    POP EBP
script_00714f16:
    POP ESI
script_00714f17:
    POP EDI
script_00714f18:
    RET 0xc
script_00714f1b:
    CMP dword ptr [EBX + 0xdc],0x0
script_00714f22:
    JLE script_00714f36
script_00714f24:
    MOV dword ptr [EBX + 0xe0],0x1
script_00714f2e:
    MOV EBP,dword ptr [EBX + 0xe4]
script_00714f34:
    JMP script_00714f72
script_00714f36:
    MOV ESI,dword ptr [EBX + 0xe8]
script_00714f3c:
    MOV EAX,dword ptr [ESI]
script_00714f3e:
    MOV ECX,ESI
script_00714f40:
    PUSH 0x1
script_00714f42:
    PUSH dword ptr [EBX + 0xe4]
script_00714f48:
    CALL dword ptr [EAX + 0x20]
script_00714f4b:
    MOV EBP,EAX
script_00714f4d:
    MOV EDX,dword ptr [ESI]
script_00714f4f:
    MOV ECX,ESI
script_00714f51:
    PUSH EBP
script_00714f52:
    CALL dword ptr [EDX + 0x8]
script_00714f55:
    TEST EBP,EBP
script_00714f57:
    JZ script_00714ef4
script_00714f59:
    MOV dword ptr [EBX + 0xe0],0x1
script_00714f63:
    SHR EAX,0x0
script_00714f66:
    MOV dword ptr [EBX + 0xdc],EAX
script_00714f6c:
    MOV dword ptr [EBX + 0xe4],EBP
script_00714f72:
    MOV byte ptr [EBP],0x0
script_00714f76:
    JMP script_00714ef4
