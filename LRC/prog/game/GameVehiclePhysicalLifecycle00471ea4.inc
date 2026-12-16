//Native 00471ea4: complete source from output/garage_physical_unwind_members.
physicalLife_00471ea4:
    PUSH EBP
physicalLife_00471ea5:
    MOV EBP,ESP
physicalLife_00471ea7:
    PUSH -0x1
physicalLife_00471ea9:
    PUSH offset lrcPhysicalLifetimeHandler00471ea4
physicalLife_00471eae:
    MOV EAX,FS:[0x0]
physicalLife_00471eb4:
    PUSH EAX
physicalLife_00471eb5:
    MOV dword ptr FS:[0x0],ESP
physicalLife_00471ebc:
    SUB ESP,0x24
physicalLife_00471ebf:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_00471ec2:
    MOV dword ptr [EBP + -0x24],EDI
physicalLife_00471ec5:
    MOV dword ptr [EBP + -0x20],ESI
physicalLife_00471ec8:
    MOV dword ptr [EBP + -0x1c],EBX
physicalLife_00471ecb:
    XOR EAX,EAX
physicalLife_00471ecd:
    MOV dword ptr [EBP + -0x18],ECX
physicalLife_00471ed0:
    CMP dword ptr [ECX + 0x4],0x0
physicalLife_00471ed4:
    MOV dword ptr [EBP + -0x14],EAX
physicalLife_00471ed7:
    JLE physicalLife_00471fb7
physicalLife_00471edd:
    MOV EDX,dword ptr [EBP + -0x14]
physicalLife_00471ee0:
    LEA EAX,[EDX + EDX*0x1]
physicalLife_00471ee3:
    ADD EAX,EAX
physicalLife_00471ee5:
    SUB EAX,EDX
physicalLife_00471ee7:
    LEA ECX,[EDX + EAX*0x4]
physicalLife_00471eea:
    LEA EDI,[EDX + ECX*0x4]
physicalLife_00471eed:
    ADD EDI,EDI
physicalLife_00471eef:
    ADD EDI,EDI
physicalLife_00471ef1:
    ADD EDI,EDI
physicalLife_00471ef3:
    MOV ESI,dword ptr [EBP + -0x18]
physicalLife_00471ef6:
    ADD EDI,dword ptr [ESI + 0x8]
physicalLife_00471ef9:
    MOV dword ptr [EBP + -0x28],EDI
physicalLife_00471efc:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_00471f03:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_00471f0a:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_00471f11:
    MOV dword ptr [EBP + -0x4],0x3
physicalLife_00471f18:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_00471f1f:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471f22:
    LEA EDX,[EAX + 0x98]
physicalLife_00471f28:
    MOV EBX,dword ptr [EAX + 0xa0]
physicalLife_00471f2e:
    TEST EBX,EBX
physicalLife_00471f30:
    JZ physicalLife_00471f3e
physicalLife_00471f32:
    MOV ECX,dword ptr [EDX + 0xc]
physicalLife_00471f35:
    MOV EAX,dword ptr [ECX]
physicalLife_00471f37:
    PUSH EBX
physicalLife_00471f38:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471f3b:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471f3e:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_00471f45:
    LEA EDX,[EAX + 0x88]
physicalLife_00471f4b:
    MOV EBX,dword ptr [EAX + 0x90]
physicalLife_00471f51:
    TEST EBX,EBX
physicalLife_00471f53:
    JZ physicalLife_00471f61
physicalLife_00471f55:
    MOV ECX,dword ptr [EDX + 0xc]
physicalLife_00471f58:
    MOV EAX,dword ptr [ECX]
physicalLife_00471f5a:
    PUSH EBX
physicalLife_00471f5b:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471f5e:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471f61:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_00471f68:
    LEA EDX,[EAX + 0x78]
physicalLife_00471f6b:
    MOV EBX,dword ptr [EAX + 0x80]
physicalLife_00471f71:
    TEST EBX,EBX
physicalLife_00471f73:
    JZ physicalLife_00471f81
physicalLife_00471f75:
    MOV ECX,dword ptr [EDX + 0xc]
physicalLife_00471f78:
    MOV EAX,dword ptr [ECX]
physicalLife_00471f7a:
    PUSH EBX
physicalLife_00471f7b:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471f7e:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471f81:
    MOV dword ptr [EBP + -0x30],EAX
physicalLife_00471f84:
    MOV dword ptr [EBP + -0x4],0x4
physicalLife_00471f8b:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_00471f92:
    MOV EAX,dword ptr [EBP + -0x30]
physicalLife_00471f95:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_00471f98:
    TEST EDX,EDX
physicalLife_00471f9a:
    JZ physicalLife_00471fa5
physicalLife_00471f9c:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_00471f9f:
    MOV EAX,dword ptr [ECX]
physicalLife_00471fa1:
    PUSH EDX
physicalLife_00471fa2:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471fa5:
    MOV EAX,dword ptr [EBP + -0x14]
physicalLife_00471fa8:
    INC EAX
physicalLife_00471fa9:
    MOV EDX,ESI
physicalLife_00471fab:
    MOV dword ptr [EBP + -0x14],EAX
physicalLife_00471fae:
    CMP EAX,dword ptr [EDX + 0x4]
physicalLife_00471fb1:
    JL physicalLife_00471edd
physicalLife_00471fb7:
    MOV EAX,dword ptr [EBP + -0x18]
physicalLife_00471fba:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_00471fbd:
    TEST EDX,EDX
physicalLife_00471fbf:
    JZ physicalLife_00471fca
physicalLife_00471fc1:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_00471fc4:
    MOV EBX,dword ptr [ECX]
physicalLife_00471fc6:
    PUSH EDX
physicalLife_00471fc7:
    CALL dword ptr [EBX + 0x24]
physicalLife_00471fca:
    MOV EDI,dword ptr [EBP + -0x24]
physicalLife_00471fcd:
    MOV ESI,dword ptr [EBP + -0x20]
physicalLife_00471fd0:
    MOV EBX,dword ptr [EBP + -0x1c]
physicalLife_00471fd3:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_00471fd6:
    MOV dword ptr FS:[0x0],ECX
physicalLife_00471fdd:
    MOV ESP,EBP
physicalLife_00471fdf:
    POP EBP
physicalLife_00471fe0:
    RET
