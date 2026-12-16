//Native 0054ba7c: complete source from output/garage_physical_controller_tables.
physicalLife_0054ba7c:
    PUSH EBP
physicalLife_0054ba7d:
    MOV EBP,ESP
physicalLife_0054ba7f:
    PUSH -0x1
physicalLife_0054ba81:
    PUSH offset lrcPhysicalLifetimeHandler0054ba7c
physicalLife_0054ba86:
    MOV EAX,FS:[0x0]
physicalLife_0054ba8c:
    PUSH EAX
physicalLife_0054ba8d:
    MOV dword ptr FS:[0x0],ESP
physicalLife_0054ba94:
    SUB ESP,0x18
physicalLife_0054ba97:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_0054ba9a:
    MOV dword ptr [EBP + -0x20],EDI
physicalLife_0054ba9d:
    MOV dword ptr [EBP + -0x1c],ESI
physicalLife_0054baa0:
    MOV dword ptr [EBP + -0x18],EBX
physicalLife_0054baa3:
    MOV dword ptr [EBP + -0x14],ECX
physicalLife_0054baa6:
    MOV dword ptr [EBP + -0x24],ECX
physicalLife_0054baa9:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_0054bab0:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_0054bab7:
    CALL physicalLifetimeNative004c759c
physicalLife_0054babc:
    TEST byte ptr [EBP + 0x8],0x1
physicalLife_0054bac0:
    JNZ physicalLife_0054bad2
physicalLife_0054bac2:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_0054bac5:
    MOV dword ptr FS:[0x0],ECX
physicalLife_0054bacc:
    MOV ESP,EBP
physicalLife_0054bace:
    POP EBP
physicalLife_0054bacf:
    RET 0x4
physicalLife_0054bad2:
    MOV ECX,dword ptr [EBP + -0x14]
physicalLife_0054bad5:
    CALL physicalLifetimeReleaseMemory
physicalLife_0054bada:
    JMP physicalLife_0054bac2
