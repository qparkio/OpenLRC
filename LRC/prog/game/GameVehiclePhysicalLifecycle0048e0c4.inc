//Native 0048e0c4: complete source from output/garage_physical_owner_lifecycle.
physicalLife_0048e0c4:
    PUSH EBX
physicalLife_0048e0c5:
    MOV EBX,ECX
physicalLife_0048e0c7:
    MOV ECX,EBX
physicalLife_0048e0c9:
    CALL physicalLifetimeNative0048eb44
physicalLife_0048e0ce:
    TEST byte ptr [ESP + 0x8],0x1
physicalLife_0048e0d3:
    JNZ physicalLife_0048e0d9
physicalLife_0048e0d5:
    POP EBX
physicalLife_0048e0d6:
    RET 0x4
physicalLife_0048e0d9:
    MOV ECX,EBX
physicalLife_0048e0db:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048e0e0:
    POP EBX
physicalLife_0048e0e1:
    RET 0x4
