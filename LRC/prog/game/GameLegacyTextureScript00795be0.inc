//Native 00795be0 from output/garage_texture_script_format_writer; complete source body and original ownership.
script_00795be0:
    PUSH EDI
script_00795be1:
    PUSH EBP
script_00795be2:
    PUSH EBX
script_00795be3:
    SUB ESP,0x14
script_00795be6:
    MOV EDI,ECX
script_00795be8:
    CMP dword ptr [EDI + 0x4],0x0
script_00795bec:
    JNZ script_00795c30
script_00795bee:
    CMP dword ptr [EDI],0x0
script_00795bf1:
    JLE script_00795bff
script_00795bf3:
    MOV dword ptr [EDI + 0x4],0x1
script_00795bfa:
    MOV EBX,dword ptr [EDI + 0x8]
script_00795bfd:
    JMP script_00795c2d
script_00795bff:
    MOV EBP,dword ptr [EDI + 0xc]
script_00795c02:
    MOV EAX,dword ptr [EBP]
script_00795c05:
    MOV ECX,EBP
script_00795c07:
    PUSH 0x1
script_00795c09:
    PUSH dword ptr [EDI + 0x8]
script_00795c0c:
    CALL dword ptr [EAX + 0x20]
script_00795c0f:
    MOV EBX,EAX
script_00795c11:
    MOV EDX,dword ptr [EBP]
script_00795c14:
    MOV ECX,EBP
script_00795c16:
    PUSH EBX
script_00795c17:
    CALL dword ptr [EDX + 0x8]
script_00795c1a:
    TEST EBX,EBX
script_00795c1c:
    JZ script_00795c69
script_00795c1e:
    MOV dword ptr [EDI + 0x4],0x1
script_00795c25:
    SHR EAX,0x0
script_00795c28:
    MOV dword ptr [EDI],EAX
script_00795c2a:
    MOV dword ptr [EDI + 0x8],EBX
script_00795c2d:
    MOV byte ptr [EBX],0x0
script_00795c30:
    MOV dword ptr [ESP],offset scriptFormatMethods
script_00795c37:
    MOV EAX,dword ptr [ESP + 0x24]
script_00795c3b:
    MOV dword ptr [ESP + 0x4],EDI
script_00795c3f:
    MOV dword ptr [ESP + 0xc],EAX
script_00795c43:
    MOV dword ptr [ESP + 0x8],EAX
script_00795c47:
    MOV dword ptr [ESP + 0x10],0x0
script_00795c4f:
    PUSH dword ptr [ESP + 0x30]
script_00795c53:
    LEA ECX,[ESP + 0x4]
script_00795c57:
    MOV EDX,dword ptr [ESP + 0x30]
script_00795c5b:
    CALL scriptFormatTo
script_00795c60:
    ADD ESP,0x14
script_00795c63:
    POP EBX
script_00795c64:
    POP EBP
script_00795c65:
    POP EDI
script_00795c66:
    RET 0x10
script_00795c69:
    MOV EAX,0xffffffff
script_00795c6e:
    ADD ESP,0x14
script_00795c71:
    POP EBX
script_00795c72:
    POP EBP
script_00795c73:
    POP EDI
script_00795c74:
    RET 0x10
