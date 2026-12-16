//Native 00795a68 from output/garage_texture_script_format_writer; complete source body and original ownership.
script_00795a68:
    PUSH EDI
script_00795a69:
    PUSH ESI
script_00795a6a:
    PUSH EBP
script_00795a6b:
    PUSH EBX
script_00795a6c:
    MOV EBX,ECX
script_00795a6e:
    MOV EDI,dword ptr [ESP + 0x14]
script_00795a72:
    MOV EBP,dword ptr [EBX + 0x4]
script_00795a75:
    TEST EBP,EBP
script_00795a77:
    JNZ script_00795abd
script_00795a79:
    CMP dword ptr [EBX],0x0
script_00795a7c:
    JLE script_00795a8a
script_00795a7e:
    MOV dword ptr [EBX + 0x4],0x1
script_00795a85:
    MOV EBP,dword ptr [EBX + 0x8]
script_00795a88:
    JMP script_00795ab6
script_00795a8a:
    MOV ESI,dword ptr [EBX + 0xc]
script_00795a8d:
    MOV EAX,dword ptr [ESI]
script_00795a8f:
    MOV ECX,ESI
script_00795a91:
    PUSH 0x1
script_00795a93:
    PUSH dword ptr [EBX + 0x8]
script_00795a96:
    CALL dword ptr [EAX + 0x20]
script_00795a99:
    MOV EBP,EAX
script_00795a9b:
    MOV EDX,dword ptr [ESI]
script_00795a9d:
    MOV ECX,ESI
script_00795a9f:
    PUSH EBP
script_00795aa0:
    CALL dword ptr [EDX + 0x8]
script_00795aa3:
    TEST EBP,EBP
script_00795aa5:
    JZ script_00795af3
script_00795aa7:
    MOV dword ptr [EBX + 0x4],0x1
script_00795aae:
    SHR EAX,0x0
script_00795ab1:
    MOV dword ptr [EBX],EAX
script_00795ab3:
    MOV dword ptr [EBX + 0x8],EBP
script_00795ab6:
    MOV byte ptr [EBP],0x0
script_00795aba:
    MOV EBP,dword ptr [EBX + 0x4]
script_00795abd:
    TEST EDI,EDI
script_00795abf:
    JZ script_00795aff
script_00795ac1:
    XOR EAX,EAX
script_00795ac3:
    MOV DH,byte ptr [EDI]
script_00795ac5:
    MOV ECX,EDI
script_00795ac7:
    TEST DH,DH
script_00795ac9:
    JZ script_00795ad3
script_00795acb:
    INC ECX
script_00795acc:
    INC EAX
script_00795acd:
    MOV DL,byte ptr [ECX]
script_00795acf:
    TEST DL,DL
script_00795ad1:
    JNZ script_00795acb
script_00795ad3:
    DEC EBP
script_00795ad4:
    LEA ECX,[EBX + 0x8]
script_00795ad7:
    LEA ESI,[EBX + 0x4]
script_00795ada:
    MOV EDX,EBX
script_00795adc:
    PUSH 0x8
script_00795ade:
    PUSH EDI
script_00795adf:
    PUSH 0x1
script_00795ae1:
    PUSH EAX
script_00795ae2:
    PUSH EBP
script_00795ae3:
    PUSH dword ptr [EBX + 0xc]
script_00795ae6:
    PUSH ESI
script_00795ae7:
    CALL scriptInsertArray
script_00795aec:
    POP EBX
script_00795aed:
    POP EBP
script_00795aee:
    POP ESI
script_00795aef:
    POP EDI
script_00795af0:
    RET 0x4
script_00795af3:
    MOV EAX,0xffffffff
script_00795af8:
    POP EBX
script_00795af9:
    POP EBP
script_00795afa:
    POP ESI
script_00795afb:
    POP EDI
script_00795afc:
    RET 0x4
script_00795aff:
    DEC EBP
script_00795b00:
    MOV EAX,EBP
script_00795b02:
    POP EBX
script_00795b03:
    POP EBP
script_00795b04:
    POP ESI
script_00795b05:
    POP EDI
script_00795b06:
    RET 0x4
