//Native 00471e30: complete source from output/garage_physical_unwind_members.
physicalLife_00471e30:
    PUSH EBP
physicalLife_00471e31:
    MOV EBP,ECX
physicalLife_00471e33:
    MOV ECX,dword ptr [EBP + 0xc]
physicalLife_00471e36:
    TEST ECX,ECX
physicalLife_00471e38:
    JZ physicalLife_00471e3f
physicalLife_00471e3a:
    CALL physicalLifetimeReleaseMemory
physicalLife_00471e3f:
    MOV dword ptr [EBP + 0xc],0x0
physicalLife_00471e46:
    POP EBP
physicalLife_00471e47:
    RET
