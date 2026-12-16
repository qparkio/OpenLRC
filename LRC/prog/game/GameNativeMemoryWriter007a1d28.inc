//Complete original007a1d28; source-only native general memory writer.
generalSave_007a1d28:
    PUSH EDI
generalSave_007a1d29:
    PUSH ESI
generalSave_007a1d2a:
    PUSH EBP
generalSave_007a1d2b:
    PUSH EBX
generalSave_007a1d2c:
    SUB ESP,0x8
generalSave_007a1d2f:
    MOV EBX,ECX
generalSave_007a1d31:
    MOV EDI,dword ptr [EBX + 0x8]
generalSave_007a1d34:
    TEST EDI,EDI
generalSave_007a1d36:
    JLE generalSave_007a1dbf
generalSave_007a1d3c:
    DEC EDI
generalSave_007a1d3d:
    MOV ESI,dword ptr [EBX + 0xc]
generalSave_007a1d40:
    MOV EAX,dword ptr [EBX]
generalSave_007a1d42:
    MOV ECX,EBX
generalSave_007a1d44:
    CALL dword ptr [EAX + 0x8]
generalSave_007a1d47:
    MOV EBP,EAX
generalSave_007a1d49:
    MOV EAX,dword ptr [EBX]
generalSave_007a1d4b:
    MOV EDX,dword ptr [ESI + EDI*0x4]
generalSave_007a1d4e:
    ADD EDX,-0x4
generalSave_007a1d51:
    PUSH EDX
generalSave_007a1d52:
    MOV ECX,EBX
generalSave_007a1d54:
    CALL dword ptr [EAX + 0xc]
generalSave_007a1d57:
    MOV EDX,dword ptr [ESI + EDI*0x4]
generalSave_007a1d5a:
    NEG EDX
generalSave_007a1d5c:
    ADD EDX,EBP
generalSave_007a1d5e:
    MOV dword ptr [ESP + 0x4],EDX
generalSave_007a1d62:
    MOV EDI,dword ptr [EBX]
generalSave_007a1d64:
    LEA ESI,[ESP + 0x4]
generalSave_007a1d68:
    PUSH 0x4
generalSave_007a1d6a:
    MOV ECX,EBX
generalSave_007a1d6c:
    PUSH ESI
generalSave_007a1d6d:
    CALL dword ptr [EDI + 0x4]
generalSave_007a1d70:
    MOV EDX,dword ptr [EBX]
generalSave_007a1d72:
    MOV ECX,EBX
generalSave_007a1d74:
    PUSH EBP
generalSave_007a1d75:
    CALL dword ptr [EDX + 0xc]
generalSave_007a1d78:
    MOV EBP,dword ptr [EBX + 0x8]
generalSave_007a1d7b:
    LEA EDX,[EBP - 0x1]
generalSave_007a1d7e:
    MOV EAX,EBP
generalSave_007a1d80:
    SUB EAX,EDX
generalSave_007a1d82:
    DEC EAX
generalSave_007a1d83:
    TEST EAX,EAX
generalSave_007a1d85:
    JLE generalSave_007a1db4
generalSave_007a1d87:
    MOV EDI,dword ptr [EBX + 0xc]
generalSave_007a1d8a:
    LEA ESI,[EBP + EBP*0x1 - 0x2]
generalSave_007a1d8e:
    ADD ESI,ESI
generalSave_007a1d90:
    LEA EAX,[ESI + EDI*0x1]
generalSave_007a1d93:
    LEA ESI,[ESI + EDI*0x1 + 0x4]
generalSave_007a1d97:
    NEG EDX
generalSave_007a1d99:
    ADD EDX,EDX
generalSave_007a1d9b:
    ADD EDX,EDX
generalSave_007a1d9d:
    ADD EBP,EBP
generalSave_007a1d9f:
    ADD EBP,EBP
generalSave_007a1da1:
    LEA EDX,[EDX + EBP*0x1 - 0x4]
generalSave_007a1da5:
    PUSH EDX
generalSave_007a1da6:
    PUSH ESI
generalSave_007a1da7:
    PUSH EAX
generalSave_007a1da8:
    CALL generalSaveCopyBytes
generalSave_007a1dad:
    ADD ESP,0xc
generalSave_007a1db0:
    MOV EDX,dword ptr [EBX + 0x8]
generalSave_007a1db3:
    DEC EDX
generalSave_007a1db4:
    MOV dword ptr [EBX + 0x8],EDX
generalSave_007a1db7:
    ADD ESP,0x8
generalSave_007a1dba:
    POP EBX
generalSave_007a1dbb:
    POP EBP
generalSave_007a1dbc:
    POP ESI
generalSave_007a1dbd:
    POP EDI
generalSave_007a1dbe:
    RET
generalSave_007a1dbf:
    LEA EAX,[ESP]
generalSave_007a1dc2:
    PUSH offset generalSaveStreamErrorMarker
generalSave_007a1dc7:
    PUSH EAX
generalSave_007a1dc8:
    CALL generalSaveThrow
generalSave_007a1dcd:
    MOV EDI,dword ptr [EBX + 0x8]
generalSave_007a1dd0:
    JMP generalSave_007a1d3c
