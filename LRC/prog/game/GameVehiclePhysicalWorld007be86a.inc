//Native 007be86a; complete source from output/garage_physical_world_dependencies; source analysis only.
world_007be86a:
    PUSH ECX
world_007be86b:
    FNSTSW word ptr [ESP]
world_007be86e:
    FNCLEX
world_007be870:
    PUSH dword ptr [ESP]
world_007be873:
    CALL worldMapFpStatus
world_007be878:
    POP ECX
world_007be879:
    POP ECX
world_007be87a:
    RET
