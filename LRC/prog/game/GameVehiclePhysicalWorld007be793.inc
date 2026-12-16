//Native 007be793; complete source from output/garage_physical_world_fp_mapping; source analysis only.
world_007be793:
    XOR EAX,EAX
world_007be795:
    TEST BL,0x10
world_007be798:
    JZ world_007be79b
world_007be79a:
    INC EAX
world_007be79b:
    TEST BL,0x8
world_007be79e:
    JZ world_007be7a3
world_007be7a0:
    OR EAX,0x4
world_007be7a3:
    TEST BL,0x4
world_007be7a6:
    JZ world_007be7ab
world_007be7a8:
    OR EAX,0x8
world_007be7ab:
    TEST BL,0x2
world_007be7ae:
    JZ world_007be7b3
world_007be7b0:
    OR EAX,0x10
world_007be7b3:
    TEST BL,0x1
world_007be7b6:
    JZ world_007be7bb
world_007be7b8:
    OR EAX,0x20
world_007be7bb:
    TEST EBX,0x80000
world_007be7c1:
    JZ world_007be7c6
world_007be7c3:
    OR EAX,0x2
world_007be7c6:
    MOV ECX,EBX
world_007be7c8:
    MOV EDX,0x300
world_007be7cd:
    AND ECX,EDX
world_007be7cf:
    PUSH ESI
world_007be7d0:
    MOV ESI,0x200
world_007be7d5:
    JZ world_007be7fa
world_007be7d7:
    CMP ECX,0x100
world_007be7dd:
    JZ world_007be7f5
world_007be7df:
    CMP ECX,ESI
world_007be7e1:
    JZ world_007be7ee
world_007be7e3:
    CMP ECX,EDX
world_007be7e5:
    JNZ world_007be7fa
world_007be7e7:
    OR EAX,0xc00
world_007be7ec:
    JMP world_007be7fa
world_007be7ee:
    OR EAX,0x800
world_007be7f3:
    JMP world_007be7fa
world_007be7f5:
    OR EAX,0x400
world_007be7fa:
    MOV ECX,EBX
world_007be7fc:
    AND ECX,0x30000
world_007be802:
    JZ world_007be810
world_007be804:
    CMP ECX,0x10000
world_007be80a:
    JNZ world_007be812
world_007be80c:
    OR EAX,ESI
world_007be80e:
    JMP world_007be812
world_007be810:
    OR EAX,EDX
world_007be812:
    TEST EBX,0x40000
world_007be818:
    POP ESI
world_007be819:
    JZ world_007be820
world_007be81b:
    OR EAX,0x1000
world_007be820:
    RET
