//Native 0048eb04: complete source from output/garage_physical_unwind_members.
physicalLife_0048eb04:
    PUSH EDI
physicalLife_0048eb05:
    MOV EDI,ECX
physicalLife_0048eb07:
    MOV ECX,dword ptr [EDI + 0x48]
physicalLife_0048eb0a:
    TEST ECX,ECX
physicalLife_0048eb0c:
    JZ physicalLife_0048eb13
physicalLife_0048eb0e:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048eb13:
    MOV dword ptr [EDI + 0x48],0x0
physicalLife_0048eb1a:
    MOV ECX,dword ptr [EDI + 0x38]
physicalLife_0048eb1d:
    TEST ECX,ECX
physicalLife_0048eb1f:
    JZ physicalLife_0048eb26
physicalLife_0048eb21:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048eb26:
    MOV dword ptr [EDI + 0x38],0x0
physicalLife_0048eb2d:
    MOV ECX,dword ptr [EDI + 0x20]
physicalLife_0048eb30:
    TEST ECX,ECX
physicalLife_0048eb32:
    JZ physicalLife_0048eb39
physicalLife_0048eb34:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048eb39:
    MOV dword ptr [EDI + 0x20],0x0
physicalLife_0048eb40:
    POP EDI
physicalLife_0048eb41:
    RET
