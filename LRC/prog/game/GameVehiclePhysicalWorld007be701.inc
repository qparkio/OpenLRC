//Native 007be701; complete source from output/garage_physical_world_fp_mapping; source analysis only.
world_007be701:
    XOR EAX,EAX
world_007be703:
    TEST BL,0x1
world_007be706:
    JZ world_007be70b
world_007be708:
    PUSH 0x10
world_007be70a:
    POP EAX
world_007be70b:
    TEST BL,0x4
world_007be70e:
    JZ world_007be713
world_007be710:
    OR EAX,0x8
world_007be713:
    TEST BL,0x8
world_007be716:
    JZ world_007be71b
world_007be718:
    OR EAX,0x4
world_007be71b:
    TEST BL,0x10
world_007be71e:
    JZ world_007be723
world_007be720:
    OR EAX,0x2
world_007be723:
    TEST BL,0x20
world_007be726:
    JZ world_007be72b
world_007be728:
    OR EAX,0x1
world_007be72b:
    TEST BL,0x2
world_007be72e:
    JZ world_007be735
world_007be730:
    OR EAX,0x80000
world_007be735:
    PUSH EBP
world_007be736:
    MOVZX EDX,BX
world_007be739:
    PUSH ESI
world_007be73a:
    MOV ECX,EDX
world_007be73c:
    MOV ESI,0xc00
world_007be741:
    AND ECX,ESI
world_007be743:
    PUSH EDI
world_007be744:
    MOV EDI,0x300
world_007be749:
    MOV EBP,0x200
world_007be74e:
    JZ world_007be771
world_007be750:
    CMP ECX,0x400
world_007be756:
    JZ world_007be76c
world_007be758:
    CMP ECX,0x800
world_007be75e:
    JZ world_007be768
world_007be760:
    CMP ECX,ESI
world_007be762:
    JNZ world_007be771
world_007be764:
    OR EAX,EDI
world_007be766:
    JMP world_007be771
world_007be768:
    OR EAX,EBP
world_007be76a:
    JMP world_007be771
world_007be76c:
    OR EAX,0x100
world_007be771:
    AND EDX,EDI
world_007be773:
    JZ world_007be780
world_007be775:
    CMP EDX,EBP
world_007be777:
    JNZ world_007be785
world_007be779:
    OR EAX,0x10000
world_007be77e:
    JMP world_007be785
world_007be780:
    OR EAX,0x20000
world_007be785:
    TEST BH,0x10
world_007be788:
    POP EDI
world_007be789:
    POP ESI
world_007be78a:
    POP EBP
world_007be78b:
    JZ world_007be792
world_007be78d:
    OR EAX,0x40000
world_007be792:
    RET
