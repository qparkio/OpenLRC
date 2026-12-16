//Native 0054badc: complete source from output/garage_physical_controller_tables.
physicalLife_0054badc:
    PUSH EBP
physicalLife_0054badd:
    MOV EBP,ESP
physicalLife_0054badf:
    PUSH -0x1
physicalLife_0054bae1:
    PUSH offset lrcPhysicalLifetimeHandler0054badc
physicalLife_0054bae6:
    MOV EAX,FS:[0x0]
physicalLife_0054baec:
    PUSH EAX
physicalLife_0054baed:
    MOV dword ptr FS:[0x0],ESP
physicalLife_0054baf4:
    SUB ESP,0x18
physicalLife_0054baf7:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_0054bafa:
    MOV dword ptr [EBP + -0x20],EDI
physicalLife_0054bafd:
    MOV dword ptr [EBP + -0x1c],ESI
physicalLife_0054bb00:
    MOV dword ptr [EBP + -0x18],EBX
physicalLife_0054bb03:
    MOV dword ptr [EBP + -0x14],ECX
physicalLife_0054bb06:
    MOV dword ptr [EBP + -0x24],ECX
physicalLife_0054bb09:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_0054bb10:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_0054bb17:
    CALL physicalLifetimeNative00462a10
physicalLife_0054bb1c:
    TEST byte ptr [EBP + 0x8],0x1
physicalLife_0054bb20:
    JNZ physicalLife_0054bb32
physicalLife_0054bb22:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_0054bb25:
    MOV dword ptr FS:[0x0],ECX
physicalLife_0054bb2c:
    MOV ESP,EBP
physicalLife_0054bb2e:
    POP EBP
physicalLife_0054bb2f:
    RET 0x4
physicalLife_0054bb32:
    MOV ECX,dword ptr [EBP + -0x14]
physicalLife_0054bb35:
    CALL physicalLifetimeReleaseMemory
physicalLife_0054bb3a:
    JMP physicalLife_0054bb22
