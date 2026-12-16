//Complete original007a1c4c; source-only native general memory writer.
generalSave_007a1c4c:
    PUSH EDI
generalSave_007a1c4d:
    PUSH ESI
generalSave_007a1c4e:
    PUSH EBP
generalSave_007a1c4f:
    PUSH EBX
generalSave_007a1c50:
    SUB ESP,0x10
generalSave_007a1c53:
    MOV ESI,ECX
generalSave_007a1c55:
    MOV dword ptr [ESP + 0xc],0x0
generalSave_007a1c5d:
    MOV EDX,dword ptr [ESI]
generalSave_007a1c5f:
    LEA EAX,[ESP + 0xc]
generalSave_007a1c63:
    PUSH 0x4
generalSave_007a1c65:
    MOV ECX,ESI
generalSave_007a1c67:
    PUSH EAX
generalSave_007a1c68:
    CALL dword ptr [EDX + 0x4]
generalSave_007a1c6b:
    MOV EAX,dword ptr [ESI]
generalSave_007a1c6d:
    MOV ECX,ESI
generalSave_007a1c6f:
    CALL dword ptr [EAX + 0x8]
generalSave_007a1c72:
    MOV EBP,EAX
generalSave_007a1c74:
    LEA EBX,[ESI + 0x4]
generalSave_007a1c77:
    MOV EAX,dword ptr [ESI + 0x8]
generalSave_007a1c7a:
    LEA EDI,[EAX + 0x1]
generalSave_007a1c7d:
    MOV EDX,dword ptr [ESI + 0x4]
generalSave_007a1c80:
    CMP EDI,EDX
generalSave_007a1c82:
    JG generalSave_007a1c8c
generalSave_007a1c84:
    MOV dword ptr [ESI + 0x8],EDI
generalSave_007a1c87:
    MOV EDI,dword ptr [ESI + 0xc]
generalSave_007a1c8a:
    JMP generalSave_007a1cdd
generalSave_007a1c8c:
    JLE generalSave_007a1ca9
generalSave_007a1c8e:
    ADD EDI,0x7
generalSave_007a1c91:
    MOV EAX,0x80000001
generalSave_007a1c96:
    IMUL EDI
generalSave_007a1c98:
    ADD EDX,EDI
generalSave_007a1c9a:
    SAR EDX,0x2
generalSave_007a1c9d:
    SAR EDI,0x1f
generalSave_007a1ca0:
    SUB EDX,EDI
generalSave_007a1ca2:
    ADD EDX,EDX
generalSave_007a1ca4:
    ADD EDX,EDX
generalSave_007a1ca6:
    LEA EDI,[EDX + EDX*0x1]
generalSave_007a1ca9:
    MOV ECX,dword ptr [ESI + 0x10]
generalSave_007a1cac:
    ADD EDI,EDI
generalSave_007a1cae:
    ADD EDI,EDI
generalSave_007a1cb0:
    MOV dword ptr [ESP],ECX
generalSave_007a1cb3:
    MOV EAX,dword ptr [ECX]
generalSave_007a1cb5:
    PUSH EDI
generalSave_007a1cb6:
    PUSH dword ptr [ESI + 0xc]
generalSave_007a1cb9:
    CALL dword ptr [EAX + 0x20]
generalSave_007a1cbc:
    MOV EDI,EAX
generalSave_007a1cbe:
    MOV ECX,dword ptr [ESP]
generalSave_007a1cc1:
    MOV EAX,dword ptr [ECX]
generalSave_007a1cc3:
    PUSH EDI
generalSave_007a1cc4:
    CALL dword ptr [EAX + 0x8]
generalSave_007a1cc7:
    TEST EDI,EDI
generalSave_007a1cc9:
    JZ generalSave_007a1d04
generalSave_007a1ccb:
    SHR EAX,0x2
generalSave_007a1cce:
    MOV dword ptr [ESI + 0x4],EAX
generalSave_007a1cd1:
    MOV dword ptr [ESI + 0xc],EDI
generalSave_007a1cd4:
    MOV EAX,dword ptr [ESI + 0x8]
generalSave_007a1cd7:
    LEA EDX,[EAX + 0x1]
generalSave_007a1cda:
    MOV dword ptr [ESI + 0x8],EDX
generalSave_007a1cdd:
    MOV dword ptr [EDI + EAX*0x4],EBP
generalSave_007a1ce0:
    MOV EAX,dword ptr [ESP + 0x24]
generalSave_007a1ce4:
    LEA EDX,[ESP + 0x8]
generalSave_007a1ce8:
    MOV dword ptr [ESP + 0x4],ESI
generalSave_007a1cec:
    MOV ECX,ESI
generalSave_007a1cee:
    MOV dword ptr [ESP + 0x8],EAX
generalSave_007a1cf2:
    MOV EBX,dword ptr [ESI]
generalSave_007a1cf4:
    PUSH 0x4
generalSave_007a1cf6:
    PUSH EDX
generalSave_007a1cf7:
    CALL dword ptr [EBX + 0x4]
generalSave_007a1cfa:
    ADD ESP,0x10
generalSave_007a1cfd:
    POP EBX
generalSave_007a1cfe:
    POP EBP
generalSave_007a1cff:
    POP ESI
generalSave_007a1d00:
    POP EDI
generalSave_007a1d01:
    RET 0x4
generalSave_007a1d04:
    LEA ECX,[ESI + 0xc]
generalSave_007a1d07:
    LEA EDI,[ESI + 0x8]
generalSave_007a1d0a:
    PUSH 0x8
generalSave_007a1d0c:
    MOV EDX,EBX
generalSave_007a1d0e:
    PUSH 0x0
generalSave_007a1d10:
    PUSH 0x4
generalSave_007a1d12:
    PUSH 0x1
generalSave_007a1d14:
    PUSH dword ptr [ESI + 0x8]
generalSave_007a1d17:
    PUSH dword ptr [ESI + 0x10]
generalSave_007a1d1a:
    PUSH EDI
generalSave_007a1d1b:
    CALL generalSaveInsertArray
generalSave_007a1d20:
    MOV EDI,dword ptr [ESI + 0xc]
generalSave_007a1d23:
    JMP generalSave_007a1cdd
