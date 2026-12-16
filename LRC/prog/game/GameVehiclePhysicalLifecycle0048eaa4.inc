//Native 0048eaa4: complete source from output/garage_physical_unwind_members.
physicalLife_0048eaa4:
    PUSH EBP
physicalLife_0048eaa5:
    MOV EBP,ESP
physicalLife_0048eaa7:
    PUSH -0x1
physicalLife_0048eaa9:
    PUSH offset lrcPhysicalLifetimeHandler0048eaa4
physicalLife_0048eaae:
    MOV EAX,FS:[0x0]
physicalLife_0048eab4:
    PUSH EAX
physicalLife_0048eab5:
    MOV dword ptr FS:[0x0],ESP
physicalLife_0048eabc:
    SUB ESP,0x14
physicalLife_0048eabf:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_0048eac2:
    MOV dword ptr [EBP + -0x1c],EDI
physicalLife_0048eac5:
    MOV dword ptr [EBP + -0x18],ESI
physicalLife_0048eac8:
    MOV dword ptr [EBP + -0x14],EBX
physicalLife_0048eacb:
    MOV dword ptr [EBP + -0x20],ECX
physicalLife_0048eace:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_0048ead5:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_0048eadc:
    PUSH offset physicalLifetimeNative00444e88
physicalLife_0048eae1:
    PUSH 0xc
physicalLife_0048eae3:
    PUSH 0x4
physicalLife_0048eae5:
    PUSH dword ptr [EBP + -0x20]
physicalLife_0048eae8:
    CALL DestroyPhysicalArray
physicalLife_0048eaed:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_0048eaf0:
    MOV dword ptr FS:[0x0],ECX
physicalLife_0048eaf7:
    MOV ESP,EBP
physicalLife_0048eaf9:
    POP EBP
physicalLife_0048eafa:
    RET
