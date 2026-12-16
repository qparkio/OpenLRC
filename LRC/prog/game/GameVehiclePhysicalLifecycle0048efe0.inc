//Native 0048efe0: complete source from output/garage_physical_unwind_members.
physicalLife_0048efe0:
    PUSH EBP
physicalLife_0048efe1:
    MOV EBP,ESP
physicalLife_0048efe3:
    PUSH -0x1
physicalLife_0048efe5:
    PUSH offset lrcPhysicalLifetimeHandler0048efe0
physicalLife_0048efea:
    MOV EAX,FS:[0x0]
physicalLife_0048eff0:
    PUSH EAX
physicalLife_0048eff1:
    MOV dword ptr FS:[0x0],ESP
physicalLife_0048eff8:
    SUB ESP,0x24
physicalLife_0048effb:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_0048effe:
    MOV dword ptr [EBP + -0x24],EDI
physicalLife_0048f001:
    MOV dword ptr [EBP + -0x20],ESI
physicalLife_0048f004:
    MOV dword ptr [EBP + -0x1c],EBX
physicalLife_0048f007:
    XOR EAX,EAX
physicalLife_0048f009:
    MOV dword ptr [EBP + -0x18],ECX
physicalLife_0048f00c:
    CMP dword ptr [ECX + 0x4],0x0
physicalLife_0048f010:
    MOV dword ptr [EBP + -0x14],EAX
physicalLife_0048f013:
    JLE physicalLife_0048f073
physicalLife_0048f015:
    MOV EAX,dword ptr [EBP + -0x14]
physicalLife_0048f018:
    LEA EDX,[EAX + EAX*0x4]
physicalLife_0048f01b:
    ADD EDX,EDX
physicalLife_0048f01d:
    ADD EDX,EDX
physicalLife_0048f01f:
    LEA ESI,[EDX + EDX*0x1]
physicalLife_0048f022:
    ADD ESI,ESI
physicalLife_0048f024:
    ADD ESI,ESI
physicalLife_0048f026:
    ADD ESI,ESI
physicalLife_0048f028:
    SUB ESI,EDX
physicalLife_0048f02a:
    MOV ECX,dword ptr [EBP + -0x18]
physicalLife_0048f02d:
    ADD ESI,dword ptr [ECX + 0x8]
physicalLife_0048f030:
    MOV dword ptr [EBP + -0x30],ESI
physicalLife_0048f033:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_0048f03a:
    MOV EAX,dword ptr [EBP + -0x30]
physicalLife_0048f03d:
    ADD EAX,0x4
physicalLife_0048f040:
    MOV dword ptr [EBP + -0x28],EAX
physicalLife_0048f043:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_0048f04a:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_0048f051:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048f054:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_0048f057:
    TEST EDX,EDX
physicalLife_0048f059:
    JZ physicalLife_0048f064
physicalLife_0048f05b:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0048f05e:
    MOV EAX,dword ptr [ECX]
physicalLife_0048f060:
    PUSH EDX
physicalLife_0048f061:
    CALL dword ptr [EAX + 0x24]
physicalLife_0048f064:
    MOV EAX,dword ptr [EBP + -0x14]
physicalLife_0048f067:
    INC EAX
physicalLife_0048f068:
    MOV EDX,dword ptr [EBP + -0x18]
physicalLife_0048f06b:
    MOV dword ptr [EBP + -0x14],EAX
physicalLife_0048f06e:
    CMP EAX,dword ptr [EDX + 0x4]
physicalLife_0048f071:
    JL physicalLife_0048f015
physicalLife_0048f073:
    MOV EAX,dword ptr [EBP + -0x18]
physicalLife_0048f076:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_0048f079:
    TEST EDX,EDX
physicalLife_0048f07b:
    JZ physicalLife_0048f086
physicalLife_0048f07d:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0048f080:
    MOV EBX,dword ptr [ECX]
physicalLife_0048f082:
    PUSH EDX
physicalLife_0048f083:
    CALL dword ptr [EBX + 0x24]
physicalLife_0048f086:
    MOV EDI,dword ptr [EBP + -0x24]
physicalLife_0048f089:
    MOV ESI,dword ptr [EBP + -0x20]
physicalLife_0048f08c:
    MOV EBX,dword ptr [EBP + -0x1c]
physicalLife_0048f08f:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_0048f092:
    MOV dword ptr FS:[0x0],ECX
physicalLife_0048f099:
    MOV ESP,EBP
physicalLife_0048f09b:
    POP EBP
physicalLife_0048f09c:
    RET
