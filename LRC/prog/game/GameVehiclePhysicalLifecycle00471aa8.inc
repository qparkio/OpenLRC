//Native 00471aa8: complete source from output/garage_physical_lifecycle_tables.
physicalLife_00471aa8:
    PUSH EBX
physicalLife_00471aa9:
    MOV EBX,ECX
physicalLife_00471aab:
    MOV ECX,EBX
physicalLife_00471aad:
    CALL physicalLifetimeNative00471ac8
physicalLife_00471ab2:
    TEST byte ptr [ESP + 0x8],0x1
physicalLife_00471ab7:
    JNZ physicalLife_00471abd
physicalLife_00471ab9:
    POP EBX
physicalLife_00471aba:
    RET 0x4
physicalLife_00471abd:
    MOV ECX,EBX
physicalLife_00471abf:
    CALL physicalLifetimeReleaseMemory
physicalLife_00471ac4:
    POP EBX
physicalLife_00471ac5:
    RET 0x4
