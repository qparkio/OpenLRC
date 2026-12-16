//Complete original007a199c; source-only native general memory writer.
generalSave_007a199c:
    PUSH EBX
generalSave_007a199d:
    MOV EBX,ECX
generalSave_007a199f:
    MOV ECX,EBX
generalSave_007a19a1:
    CALL generalSaveNative007a19bc
generalSave_007a19a6:
    TEST byte ptr [ESP + 0x8],0x1
generalSave_007a19ab:
    JNZ generalSave_007a19b1
generalSave_007a19ad:
    POP EBX
generalSave_007a19ae:
    RET 0x4
generalSave_007a19b1:
    MOV ECX,EBX
generalSave_007a19b3:
    CALL generalSaveReleaseMemory
generalSave_007a19b8:
    POP EBX
generalSave_007a19b9:
    RET 0x4
