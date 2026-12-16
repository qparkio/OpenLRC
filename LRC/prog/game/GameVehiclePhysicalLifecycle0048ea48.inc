//Native 0048ea48: complete source from output/garage_physical_unwind_members.
physicalLife_0048ea48:
    PUSH EBP
physicalLife_0048ea49:
    MOV EBP,ESP
physicalLife_0048ea4b:
    PUSH -0x1
physicalLife_0048ea4d:
    PUSH offset lrcPhysicalLifetimeHandler0048ea48
physicalLife_0048ea52:
    MOV EAX,FS:[0x0]
physicalLife_0048ea58:
    PUSH EAX
physicalLife_0048ea59:
    MOV dword ptr FS:[0x0],ESP
physicalLife_0048ea60:
    SUB ESP,0x14
physicalLife_0048ea63:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_0048ea66:
    MOV dword ptr [EBP + -0x1c],EDI
physicalLife_0048ea69:
    MOV dword ptr [EBP + -0x18],ESI
physicalLife_0048ea6c:
    MOV dword ptr [EBP + -0x14],EBX
physicalLife_0048ea6f:
    MOV dword ptr [EBP + -0x20],ECX
physicalLife_0048ea72:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_0048ea79:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_0048ea80:
    MOV EAX,dword ptr [EBP + -0x20]
physicalLife_0048ea83:
    MOV ECX,dword ptr [EAX + 0x8]
physicalLife_0048ea86:
    TEST ECX,ECX
physicalLife_0048ea88:
    MOV dword ptr [EAX + 0x8],0x0
physicalLife_0048ea8f:
    JZ physicalLife_0048ea96
physicalLife_0048ea91:
    CALL physicalLifetimeReleaseReference
physicalLife_0048ea96:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_0048ea99:
    MOV dword ptr FS:[0x0],ECX
physicalLife_0048eaa0:
    MOV ESP,EBP
physicalLife_0048eaa2:
    POP EBP
physicalLife_0048eaa3:
    RET
