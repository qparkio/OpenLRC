//Native 0071bc94 from output/garage_texture_script_cleanup_and_strings; complete source body and original ownership.
script_0071bc94:
    PUSH EBX
script_0071bc95:
    SUB ESP,0xc
script_0071bc98:
    MOV EBX,ECX
script_0071bc9a:
    XOR EDX,EDX
script_0071bc9c:
    CMP dword ptr [EBX + 0x4],0x0
script_0071bca0:
    JLE script_0071bcfa
script_0071bca2:
    LEA ECX,[EDX + EDX*0x1]
script_0071bca5:
    ADD ECX,ECX
script_0071bca7:
    LEA EAX,[ECX + ECX*0x1]
script_0071bcaa:
    ADD EAX,ECX
script_0071bcac:
    MOV dword ptr [ESP + 0x8],ESI
script_0071bcb0:
    MOV dword ptr [ESP + 0x4],EDI
script_0071bcb4:
    MOV ESI,EDX
script_0071bcb6:
    MOV dword ptr [ESP],EBP
script_0071bcb9:
    MOV EBP,EAX
script_0071bcbb:
    MOV EDI,dword ptr [EBX + 0x8]
script_0071bcbe:
    MOV EDX,dword ptr [EBP + EDI*0x1]
script_0071bcc2:
    TEST EDX,EDX
script_0071bcc4:
    JZ script_0071bcd2
script_0071bcc6:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071bccc:
    MOV EAX,dword ptr [ECX]
script_0071bcce:
    PUSH EDX
script_0071bccf:
    CALL dword ptr [EAX + 0x24]
script_0071bcd2:
    MOV EDI,dword ptr [EBP + EDI*0x1 + 0x4]
script_0071bcd6:
    TEST EDI,EDI
script_0071bcd8:
    JZ script_0071bce6
script_0071bcda:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071bce0:
    MOV EAX,dword ptr [ECX]
script_0071bce2:
    PUSH EDI
script_0071bce3:
    CALL dword ptr [EAX + 0x24]
script_0071bce6:
    ADD EBP,0xc
script_0071bce9:
    INC ESI
script_0071bcea:
    CMP ESI,dword ptr [EBX + 0x4]
script_0071bced:
    JL script_0071bcbb
script_0071bcef:
    MOV ESI,dword ptr [ESP + 0x8]
script_0071bcf3:
    MOV EDI,dword ptr [ESP + 0x4]
script_0071bcf7:
    MOV EBP,dword ptr [ESP]
script_0071bcfa:
    MOV EAX,dword ptr [EBX + 0x8]
script_0071bcfd:
    TEST EAX,EAX
script_0071bcff:
    JZ script_0071bd0a
script_0071bd01:
    MOV ECX,dword ptr [EBX + 0xc]
script_0071bd04:
    MOV EDX,dword ptr [ECX]
script_0071bd06:
    PUSH EAX
script_0071bd07:
    CALL dword ptr [EDX + 0x24]
script_0071bd0a:
    ADD ESP,0xc
script_0071bd0d:
    POP EBX
script_0071bd0e:
    RET
