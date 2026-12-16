//Complete original007a17f0; source-only native general memory writer.
generalSave_007a17f0:
    PUSH EBX
generalSave_007a17f1:
    MOV EBX, ECX
generalSave_007a17f3:
    MOV ECX, EBX
generalSave_007a17f5:
    CALL generalSaveNative007a1890
generalSave_007a17fa:
    TEST byte ptr [ESP + 8], 1
generalSave_007a17ff:
    JNE generalSave_007a1805
generalSave_007a1801:
    POP EBX
generalSave_007a1802:
    RET 4
generalSave_007a1805:
    MOV ECX, EBX
generalSave_007a1807:
    CALL generalSaveReleaseMemory
generalSave_007a180c:
    POP EBX
generalSave_007a180d:
    RET 4
