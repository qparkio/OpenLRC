//Complete original007a2720; source-only native general memory writer.
generalSave_007a2720:
    PUSH EDI
generalSave_007a2721:
    PUSH EBX
generalSave_007a2722:
    PUSH ESI
generalSave_007a2723:
    MOV EDI,ECX
generalSave_007a2725:
    MOV EBX,dword ptr [ESP + 0x10]
generalSave_007a2729:
    MOV EAX,dword ptr [EDI + 0x18]
generalSave_007a272c:
    ADD EAX,EBX
generalSave_007a272e:
    TEST EAX,EAX
generalSave_007a2730:
    JL generalSave_007a2736
generalSave_007a2732:
    TEST EBX,EBX
generalSave_007a2734:
    JLE generalSave_007a2749
generalSave_007a2736:
    LEA EAX,[ESP]
generalSave_007a2739:
    PUSH offset generalSaveStreamErrorMarker
generalSave_007a273e:
    PUSH EAX
generalSave_007a273f:
    CALL generalSaveThrow
generalSave_007a2744:
    MOV EAX,dword ptr [EDI + 0x18]
generalSave_007a2747:
    ADD EAX,EBX
generalSave_007a2749:
    MOV dword ptr [EDI + 0x24],EAX
generalSave_007a274c:
    POP ECX
generalSave_007a274d:
    POP EBX
generalSave_007a274e:
    POP EDI
generalSave_007a274f:
    RET 0x4
