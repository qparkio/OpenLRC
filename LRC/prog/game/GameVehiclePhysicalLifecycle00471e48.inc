//Native 00471e48: complete source from output/garage_physical_unwind_members.
physicalLife_00471e48:
    PUSH EBP
physicalLife_00471e49:
    MOV EBP,ESP
physicalLife_00471e4b:
    PUSH -0x1
physicalLife_00471e4d:
    PUSH offset lrcPhysicalLifetimeHandler00471e48
physicalLife_00471e52:
    MOV EAX,FS:[0x0]
physicalLife_00471e58:
    PUSH EAX
physicalLife_00471e59:
    MOV dword ptr FS:[0x0],ESP
physicalLife_00471e60:
    SUB ESP,0x14
physicalLife_00471e63:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_00471e66:
    MOV dword ptr [EBP + -0x1c],EDI
physicalLife_00471e69:
    MOV dword ptr [EBP + -0x18],ESI
physicalLife_00471e6c:
    MOV dword ptr [EBP + -0x14],EBX
physicalLife_00471e6f:
    MOV dword ptr [EBP + -0x20],ECX
physicalLife_00471e72:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_00471e79:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_00471e80:
    MOV EAX,dword ptr [EBP + -0x20]
physicalLife_00471e83:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_00471e86:
    TEST EDX,EDX
physicalLife_00471e88:
    JZ physicalLife_00471e93
physicalLife_00471e8a:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_00471e8d:
    MOV EAX,dword ptr [ECX]
physicalLife_00471e8f:
    PUSH EDX
physicalLife_00471e90:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471e93:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_00471e96:
    MOV dword ptr FS:[0x0],ECX
physicalLife_00471e9d:
    MOV ESP,EBP
physicalLife_00471e9f:
    POP EBP
physicalLife_00471ea0:
    RET
