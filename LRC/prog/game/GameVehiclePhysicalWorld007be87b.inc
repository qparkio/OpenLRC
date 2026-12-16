//Native 007be87b; complete source from output/garage_physical_world_fp_and_spatial; source analysis only.
world_007be87b:
    PUSH EBP
world_007be87c:
    MOV EBP,ESP
world_007be87e:
    PUSH ECX
world_007be87f:
    PUSH EBX
world_007be880:
    FSTCW word ptr [EBP + -0x4]
world_007be884:
    MOV EBX,dword ptr [EBP + -0x4]
world_007be887:
    CALL worldDecodeFpControl
world_007be88c:
    MOV EBX,EAX
world_007be88e:
    MOV EAX,dword ptr [EBP + 0xc]
world_007be891:
    NOT EAX
world_007be893:
    AND EBX,EAX
world_007be895:
    MOV EAX,dword ptr [EBP + 0x8]
world_007be898:
    AND EAX,dword ptr [EBP + 0xc]
world_007be89b:
    OR EBX,EAX
world_007be89d:
    CALL worldEncodeFpControl
world_007be8a2:
    MOV dword ptr [EBP + 0xc],EAX
world_007be8a5:
    FLDCW word ptr [EBP + 0xc]
world_007be8a8:
    MOV EAX,EBX
world_007be8aa:
    POP EBX
world_007be8ab:
    LEAVE
world_007be8ac:
    RET
