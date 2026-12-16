//Native 007a7e74 from output/garage_texture_script_cleanup_and_strings; complete source body and original ownership.
script_007a7e74:
    PUSH EDI
script_007a7e75:
    PUSH EBP
script_007a7e76:
    PUSH EBX
script_007a7e77:
    MOV EBX,EDX
script_007a7e79:
    MOV EDI,ECX
script_007a7e7b:
    TEST EDI,EDI
script_007a7e7d:
    JZ script_007a7eb3
script_007a7e7f:
    XOR EAX,EAX
script_007a7e81:
    MOV DH,byte ptr [EDI]
script_007a7e83:
    MOV ECX,EDI
script_007a7e85:
    TEST DH,DH
script_007a7e87:
    JZ script_007a7e91
script_007a7e89:
    INC ECX
script_007a7e8a:
    INC EAX
script_007a7e8b:
    MOV DL,byte ptr [ECX]
script_007a7e8d:
    TEST DL,DL
script_007a7e8f:
    JNZ script_007a7e89
script_007a7e91:
    MOV EBP,EAX
script_007a7e93:
    INC EBP
script_007a7e94:
    MOV EAX,dword ptr [EBX]
script_007a7e96:
    PUSH EBP
script_007a7e97:
    MOV ECX,EBX
script_007a7e99:
    CALL dword ptr [EAX + 0x10]
script_007a7e9c:
    MOV EBX,EAX
script_007a7e9e:
    TEST EBX,EBX
script_007a7ea0:
    JZ script_007a7ead
script_007a7ea2:
    PUSH EBP
script_007a7ea3:
    PUSH EDI
script_007a7ea4:
    PUSH EBX
script_007a7ea5:
    CALL scriptCopyBytes
script_007a7eaa:
    ADD ESP,0xc
script_007a7ead:
    MOV EAX,EBX
script_007a7eaf:
    POP EBX
script_007a7eb0:
    POP EBP
script_007a7eb1:
    POP EDI
script_007a7eb2:
    RET
script_007a7eb3:
    XOR EAX,EAX
script_007a7eb5:
    POP EBX
script_007a7eb6:
    POP EBP
script_007a7eb7:
    POP EDI
script_007a7eb8:
    RET
