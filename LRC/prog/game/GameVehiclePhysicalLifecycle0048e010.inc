//Native 0048e010: complete source from output/garage_physical_controller_tables.
physicalLife_0048e010:
    PUSH EDX
    MOV EDX,dword ptr [physicalLifetimeTable009c9388]
    MOV dword ptr [ECX],EDX
    POP EDX
physicalLife_0048e016:
    TEST byte ptr [ESP + 0x4],0x1
physicalLife_0048e01b:
    JNZ physicalLife_0048e020
physicalLife_0048e01d:
    RET 0x4
physicalLife_0048e020:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048e025:
    RET 0x4
