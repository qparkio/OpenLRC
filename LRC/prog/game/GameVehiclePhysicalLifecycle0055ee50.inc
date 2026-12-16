//Native 0055ee50: complete source from output/garage_physical_controller_tables.
physicalLife_0055ee50:
    PUSH EDI
physicalLife_0055ee51:
    PUSH ESI
physicalLife_0055ee52:
    PUSH EBP
physicalLife_0055ee53:
    PUSH EBX
physicalLife_0055ee54:
    MOV EBX,ECX
physicalLife_0055ee56:
    MOV EAX,dword ptr [ESP + 0x14]
physicalLife_0055ee5a:
    MOV dword ptr [EBX + 0x58],EAX
physicalLife_0055ee5d:
    MOV ECX,dword ptr [EAX + 0x28]
physicalLife_0055ee60:
    MOV dword ptr [EBX + 0x5c],ECX
physicalLife_0055ee63:
    MOV EDX,dword ptr [ECX]
physicalLife_0055ee65:
    CALL dword ptr [EDX + 0x4c]
physicalLife_0055ee68:
    MOV EDI,EAX
physicalLife_0055ee6a:
    CMP EDI,dword ptr [EBX + 0x14]
physicalLife_0055ee6d:
    JG physicalLife_0055ee74
physicalLife_0055ee6f:
    MOV dword ptr [EBX + 0x18],EDI
physicalLife_0055ee72:
    JMP physicalLife_0055eea1
physicalLife_0055ee74:
    MOV ESI,dword ptr [EBX + 0x20]
physicalLife_0055ee77:
    LEA EDX,[EDI + EDI*0x1]
physicalLife_0055ee7a:
    ADD EDX,EDX
physicalLife_0055ee7c:
    MOV EBP,dword ptr [ESI]
physicalLife_0055ee7e:
    MOV ECX,ESI
physicalLife_0055ee80:
    PUSH EDX
physicalLife_0055ee81:
    PUSH dword ptr [EBX + 0x1c]
physicalLife_0055ee84:
    CALL dword ptr [EBP + 0x20]
physicalLife_0055ee87:
    MOV EBP,EAX
physicalLife_0055ee89:
    MOV EDX,dword ptr [ESI]
physicalLife_0055ee8b:
    MOV ECX,ESI
physicalLife_0055ee8d:
    PUSH EBP
physicalLife_0055ee8e:
    CALL dword ptr [EDX + 0x8]
physicalLife_0055ee91:
    TEST EBP,EBP
physicalLife_0055ee93:
    JZ physicalLife_0055eea1
physicalLife_0055ee95:
    MOV dword ptr [EBX + 0x18],EDI
physicalLife_0055ee98:
    SHR EAX,0x2
physicalLife_0055ee9b:
    MOV dword ptr [EBX + 0x14],EAX
physicalLife_0055ee9e:
    MOV dword ptr [EBX + 0x1c],EBP
physicalLife_0055eea1:
    XOR EBP,EBP
physicalLife_0055eea3:
    MOV ECX,dword ptr [EBX + 0x5c]
physicalLife_0055eea6:
    MOV EAX,dword ptr [ECX]
physicalLife_0055eea8:
    CALL dword ptr [EAX + 0x4c]
physicalLife_0055eeab:
    TEST EAX,EAX
physicalLife_0055eead:
    JLE physicalLife_0055eec6
physicalLife_0055eeaf:
    MOV EAX,dword ptr [EBX + 0x1c]
physicalLife_0055eeb2:
    MOV dword ptr [EAX + EBP*0x4],0x0
physicalLife_0055eeb9:
    MOV ECX,dword ptr [EBX + 0x5c]
physicalLife_0055eebc:
    INC EBP
physicalLife_0055eebd:
    MOV EDX,dword ptr [ECX]
physicalLife_0055eebf:
    CALL dword ptr [EDX + 0x4c]
physicalLife_0055eec2:
    CMP EBP,EAX
physicalLife_0055eec4:
    JL physicalLife_0055eeaf
physicalLife_0055eec6:
    MOV ECX,EBX
physicalLife_0055eec8:
    CALL physicalLifetimeDamageGroups
physicalLife_0055eecd:
    POP EBX
physicalLife_0055eece:
    POP EBP
physicalLife_0055eecf:
    POP ESI
physicalLife_0055eed0:
    POP EDI
physicalLife_0055eed1:
    RET 0x4
