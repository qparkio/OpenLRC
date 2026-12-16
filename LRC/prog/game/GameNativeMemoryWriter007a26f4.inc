//Complete original007a26f4; source-only native general memory writer.
generalSave_007a26f4:
    PUSH EBP
generalSave_007a26f5:
    PUSH EBX
generalSave_007a26f6:
    PUSH ESI
generalSave_007a26f7:
    MOV EBP,ECX
generalSave_007a26f9:
    MOV EBX,dword ptr [ESP + 0x10]
generalSave_007a26fd:
    TEST EBX,EBX
generalSave_007a26ff:
    JL generalSave_007a2706
generalSave_007a2701:
    CMP EBX,dword ptr [EBP + 0x18]
generalSave_007a2704:
    JLE generalSave_007a2714
generalSave_007a2706:
    LEA EAX,[ESP]
generalSave_007a2709:
    PUSH offset generalSaveStreamErrorMarker
generalSave_007a270e:
    PUSH EAX
generalSave_007a270f:
    CALL generalSaveThrow
generalSave_007a2714:
    MOV dword ptr [EBP + 0x24],EBX
generalSave_007a2717:
    POP ECX
generalSave_007a2718:
    POP EBX
generalSave_007a2719:
    POP EBP
generalSave_007a271a:
    RET 0x4
