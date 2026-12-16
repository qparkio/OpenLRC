//Native 00795b54 from output/garage_texture_script_cleanup_and_strings; complete source body and original ownership.
script_00795b54:
    PUSH EDI
script_00795b55:
    PUSH ESI
script_00795b56:
    PUSH EBP
script_00795b57:
    SUB ESP,0x14
script_00795b5a:
    MOV EDI,ECX
script_00795b5c:
    CMP dword ptr [EDI],0x0
script_00795b5f:
    JLE script_00795b6d
script_00795b61:
    MOV dword ptr [EDI + 0x4],0x1
script_00795b68:
    MOV EBP,dword ptr [EDI + 0x8]
script_00795b6b:
    JMP script_00795b99
script_00795b6d:
    MOV ESI,dword ptr [EDI + 0xc]
script_00795b70:
    MOV EAX,dword ptr [ESI]
script_00795b72:
    MOV ECX,ESI
script_00795b74:
    PUSH 0x1
script_00795b76:
    PUSH dword ptr [EDI + 0x8]
script_00795b79:
    CALL dword ptr [EAX + 0x20]
script_00795b7c:
    MOV EBP,EAX
script_00795b7e:
    MOV EDX,dword ptr [ESI]
script_00795b80:
    MOV ECX,ESI
script_00795b82:
    PUSH EBP
script_00795b83:
    CALL dword ptr [EDX + 0x8]
script_00795b86:
    TEST EBP,EBP
script_00795b88:
    JZ script_00795bcf
script_00795b8a:
    MOV dword ptr [EDI + 0x4],0x1
script_00795b91:
    SHR EAX,0x0
script_00795b94:
    MOV dword ptr [EDI],EAX
script_00795b96:
    MOV dword ptr [EDI + 0x8],EBP
script_00795b99:
    XOR EDX,EDX
script_00795b9b:
    MOV byte ptr [EBP],DL
script_00795b9e:
    MOV dword ptr [ESP],offset scriptFormatMethods
script_00795ba5:
    MOV dword ptr [ESP + 0x4],EDI
script_00795ba9:
    MOV dword ptr [ESP + 0xc],EDX
script_00795bad:
    MOV dword ptr [ESP + 0x8],EDX
script_00795bb1:
    MOV dword ptr [ESP + 0x10],EDX
script_00795bb5:
    PUSH dword ptr [ESP + 0x2c]
script_00795bb9:
    LEA ECX,[ESP + 0x4]
script_00795bbd:
    MOV EDX,dword ptr [ESP + 0x2c]
script_00795bc1:
    CALL scriptFormatTo
script_00795bc6:
    ADD ESP,0x14
script_00795bc9:
    POP EBP
script_00795bca:
    POP ESI
script_00795bcb:
    POP EDI
script_00795bcc:
    RET 0xc
script_00795bcf:
    MOV EAX,0xffffffff
script_00795bd4:
    ADD ESP,0x14
script_00795bd7:
    POP EBP
script_00795bd8:
    POP ESI
script_00795bd9:
    POP EDI
script_00795bda:
    RET 0xc
