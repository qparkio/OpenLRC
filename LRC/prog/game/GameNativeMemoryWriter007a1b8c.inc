//Complete original007a1b8c; source-only native general memory writer.
generalSave_007a1b8c:
    PUSH EDI
generalSave_007a1b8d:
    PUSH ESI
generalSave_007a1b8e:
    PUSH EBP
generalSave_007a1b8f:
    PUSH EBX
generalSave_007a1b90:
    SUB ESP,0x8
generalSave_007a1b93:
    MOV ESI,ECX
generalSave_007a1b95:
    MOV dword ptr [ESP],0x0
generalSave_007a1b9c:
    MOV EDX,dword ptr [ESI]
generalSave_007a1b9e:
    LEA EAX,[ESP]
generalSave_007a1ba1:
    PUSH 0x4
generalSave_007a1ba3:
    MOV ECX,ESI
generalSave_007a1ba5:
    PUSH EAX
generalSave_007a1ba6:
    CALL dword ptr [EDX + 0x4]
generalSave_007a1ba9:
    MOV EAX,dword ptr [ESI]
generalSave_007a1bab:
    MOV ECX,ESI
generalSave_007a1bad:
    CALL dword ptr [EAX + 0x8]
generalSave_007a1bb0:
    MOV EBP,EAX
generalSave_007a1bb2:
    LEA EBX,[ESI + 0x4]
generalSave_007a1bb5:
    MOV EAX,dword ptr [ESI + 0x8]
generalSave_007a1bb8:
    LEA EDI,[EAX + 0x1]
generalSave_007a1bbb:
    MOV EDX,dword ptr [ESI + 0x4]
generalSave_007a1bbe:
    CMP EDI,EDX
generalSave_007a1bc0:
    JG generalSave_007a1bca
generalSave_007a1bc2:
    MOV dword ptr [ESI + 0x8],EDI
generalSave_007a1bc5:
    MOV EDI,dword ptr [ESI + 0xc]
generalSave_007a1bc8:
    JMP generalSave_007a1c1d
generalSave_007a1bca:
    JLE generalSave_007a1be7
generalSave_007a1bcc:
    ADD EDI,0x7
generalSave_007a1bcf:
    MOV EAX,0x80000001
generalSave_007a1bd4:
    IMUL EDI
generalSave_007a1bd6:
    ADD EDX,EDI
generalSave_007a1bd8:
    SAR EDX,0x2
generalSave_007a1bdb:
    SAR EDI,0x1f
generalSave_007a1bde:
    SUB EDX,EDI
generalSave_007a1be0:
    ADD EDX,EDX
generalSave_007a1be2:
    ADD EDX,EDX
generalSave_007a1be4:
    LEA EDI,[EDX + EDX*0x1]
generalSave_007a1be7:
    MOV ECX,dword ptr [ESI + 0x10]
generalSave_007a1bea:
    ADD EDI,EDI
generalSave_007a1bec:
    ADD EDI,EDI
generalSave_007a1bee:
    MOV dword ptr [ESP + 0x4],ECX
generalSave_007a1bf2:
    MOV EAX,dword ptr [ECX]
generalSave_007a1bf4:
    PUSH EDI
generalSave_007a1bf5:
    PUSH dword ptr [ESI + 0xc]
generalSave_007a1bf8:
    CALL dword ptr [EAX + 0x20]
generalSave_007a1bfb:
    MOV EDI,EAX
generalSave_007a1bfd:
    MOV ECX,dword ptr [ESP + 0x4]
generalSave_007a1c01:
    MOV EAX,dword ptr [ECX]
generalSave_007a1c03:
    PUSH EDI
generalSave_007a1c04:
    CALL dword ptr [EAX + 0x8]
generalSave_007a1c07:
    TEST EDI,EDI
generalSave_007a1c09:
    JZ generalSave_007a1c28
generalSave_007a1c0b:
    SHR EAX,0x2
generalSave_007a1c0e:
    MOV dword ptr [ESI + 0x4],EAX
generalSave_007a1c11:
    MOV dword ptr [ESI + 0xc],EDI
generalSave_007a1c14:
    MOV EAX,dword ptr [ESI + 0x8]
generalSave_007a1c17:
    LEA EDX,[EAX + 0x1]
generalSave_007a1c1a:
    MOV dword ptr [ESI + 0x8],EDX
generalSave_007a1c1d:
    MOV dword ptr [EDI + EAX*0x4],EBP
generalSave_007a1c20:
    ADD ESP,0x8
generalSave_007a1c23:
    POP EBX
generalSave_007a1c24:
    POP EBP
generalSave_007a1c25:
    POP ESI
generalSave_007a1c26:
    POP EDI
generalSave_007a1c27:
    RET
generalSave_007a1c28:
    LEA ECX,[ESI + 0xc]
generalSave_007a1c2b:
    LEA EDI,[ESI + 0x8]
generalSave_007a1c2e:
    PUSH 0x8
generalSave_007a1c30:
    MOV EDX,EBX
generalSave_007a1c32:
    PUSH 0x0
generalSave_007a1c34:
    PUSH 0x4
generalSave_007a1c36:
    PUSH 0x1
generalSave_007a1c38:
    PUSH dword ptr [ESI + 0x8]
generalSave_007a1c3b:
    PUSH dword ptr [ESI + 0x10]
generalSave_007a1c3e:
    PUSH EDI
generalSave_007a1c3f:
    CALL generalSaveInsertArray
generalSave_007a1c44:
    MOV EDI,dword ptr [ESI + 0xc]
generalSave_007a1c47:
    JMP generalSave_007a1c1d
