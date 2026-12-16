//Complete original007a26d0; source-only native general memory writer.
generalSave_007a26d0:
    PUSH EBX
generalSave_007a26d1:
    PUSH ESI
generalSave_007a26d2:
    MOV EBX,ECX
generalSave_007a26d4:
    MOV EAX,dword ptr [EBX + 0x24]
generalSave_007a26d7:
    TEST EAX,EAX
generalSave_007a26d9:
    JL generalSave_007a26e0
generalSave_007a26db:
    CMP EAX,dword ptr [EBX + 0x18]
generalSave_007a26de:
    JLE generalSave_007a26f1
generalSave_007a26e0:
    LEA EAX,[ESP]
generalSave_007a26e3:
    PUSH offset generalSaveStreamErrorMarker
generalSave_007a26e8:
    PUSH EAX
generalSave_007a26e9:
    CALL generalSaveThrow
generalSave_007a26ee:
    MOV EAX,dword ptr [EBX + 0x24]
generalSave_007a26f1:
    POP ECX
generalSave_007a26f2:
    POP EBX
generalSave_007a26f3:
    RET
