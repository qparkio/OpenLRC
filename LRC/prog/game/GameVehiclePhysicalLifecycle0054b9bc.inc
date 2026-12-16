//Native 0054b9bc: complete source from output/garage_physical_controller_tables.
physicalLife_0054b9bc:
    PUSH EBX
physicalLife_0054b9bd:
    MOV EBX,ECX
physicalLife_0054b9bf:
    MOV ECX,EBX
physicalLife_0054b9c1:
    CALL physicalLifetimeNative0054b9dc
physicalLife_0054b9c6:
    TEST byte ptr [ESP + 0x8],0x1
physicalLife_0054b9cb:
    JNZ physicalLife_0054b9d1
physicalLife_0054b9cd:
    POP EBX
physicalLife_0054b9ce:
    RET 0x4
physicalLife_0054b9d1:
    MOV ECX,EBX
physicalLife_0054b9d3:
    CALL physicalLifetimeReleaseMemory
physicalLife_0054b9d8:
    POP EBX
physicalLife_0054b9d9:
    RET 0x4
