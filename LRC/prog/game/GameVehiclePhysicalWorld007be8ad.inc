//Native 007be8ad; complete source from output/garage_physical_world_dependencies; source analysis only.
world_007be8ad:
    MOV EAX,dword ptr [ESP + 0x8]
world_007be8b1:
    AND EAX,0xfff7ffff
world_007be8b6:
    PUSH EAX
world_007be8b7:
    PUSH dword ptr [ESP + 0x8]
world_007be8bb:
    CALL worldControl87
world_007be8c0:
    POP ECX
world_007be8c1:
    POP ECX
world_007be8c2:
    RET
