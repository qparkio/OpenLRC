//Native 00401cac: complete source from output/garage_physical_lifetime_dependencies.
physicalLife_00401cac:
    PUSH EBX
physicalLife_00401cad:
    MOV EBX,ECX
physicalLife_00401caf:
    MOV ECX,EBX
physicalLife_00401cb1:
    CALL physicalLifetimeContactMembers
physicalLife_00401cb6:
    TEST byte ptr [ESP + 0x8],0x1
physicalLife_00401cbb:
    JNZ physicalLife_00401cc1
physicalLife_00401cbd:
    POP EBX
physicalLife_00401cbe:
    RET 0x4
physicalLife_00401cc1:
    MOV ECX,EBX
physicalLife_00401cc3:
    CALL physicalLifetimeReleaseMemory
physicalLife_00401cc8:
    POP EBX
physicalLife_00401cc9:
    RET 0x4
