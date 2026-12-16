//Native 007be85a; complete source from output/garage_physical_world_dependencies; source analysis only.
world_007be85a:
    PUSH ECX
world_007be85b:
    FSTSW word ptr [ESP]
world_007be85f:
    PUSH dword ptr [ESP]
world_007be862:
    CALL worldMapFpStatus
world_007be867:
    POP ECX
world_007be868:
    POP ECX
world_007be869:
    RET
