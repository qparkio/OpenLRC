//Native 0048e0e4: complete source from output/garage_physical_owner_lifecycle.
physicalLife_0048e0e4:
    PUSH EBX
physicalLife_0048e0e5:
    MOV EBX,ECX
physicalLife_0048e0e7:
    MOV ECX,EBX
physicalLife_0048e0e9:
    CALL physicalLifetimeNative0048e104
physicalLife_0048e0ee:
    TEST byte ptr [ESP + 0x8],0x1
physicalLife_0048e0f3:
    JNZ physicalLife_0048e0f9
physicalLife_0048e0f5:
    POP EBX
physicalLife_0048e0f6:
    RET 0x4
physicalLife_0048e0f9:
    MOV ECX,EBX
physicalLife_0048e0fb:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048e100:
    POP EBX
physicalLife_0048e101:
    RET 0x4
