//Native 007be821; complete source from output/garage_physical_world_fp_and_spatial; source analysis only.
world_007be821:
    MOV CL,byte ptr [ESP + 0x4]
world_007be825:
    XOR EAX,EAX
world_007be827:
    TEST CL,0x1
world_007be82a:
    JZ world_007be82f
world_007be82c:
    PUSH 0x10
world_007be82e:
    POP EAX
world_007be82f:
    TEST CL,0x4
world_007be832:
    JZ world_007be837
world_007be834:
    OR EAX,0x8
world_007be837:
    TEST CL,0x8
world_007be83a:
    JZ world_007be83f
world_007be83c:
    OR EAX,0x4
world_007be83f:
    TEST CL,0x10
world_007be842:
    JZ world_007be847
world_007be844:
    OR EAX,0x2
world_007be847:
    TEST CL,0x20
world_007be84a:
    JZ world_007be84f
world_007be84c:
    OR EAX,0x1
world_007be84f:
    TEST CL,0x2
world_007be852:
    JZ world_007be859
world_007be854:
    OR EAX,0x80000
world_007be859:
    RET
