//Native 004c7244: complete source from output/garage_damage_owner_tails.
physicalLife_004c7244:
    PUSH EBP
physicalLife_004c7245:
    MOV EBP,ESP
physicalLife_004c7247:
    PUSH -0x1
physicalLife_004c7249:
    PUSH offset lrcPhysicalLifetimeHandler004c7244
physicalLife_004c724e:
    MOV EAX,FS:[0x0]
physicalLife_004c7254:
    PUSH EAX
physicalLife_004c7255:
    MOV dword ptr FS:[0x0],ESP
physicalLife_004c725c:
    SUB ESP,0x20
physicalLife_004c725f:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_004c7262:
    MOV dword ptr [EBP + -0x20],EDI
physicalLife_004c7265:
    MOV dword ptr [EBP + -0x1c],ESI
physicalLife_004c7268:
    MOV dword ptr [EBP + -0x18],EBX
physicalLife_004c726b:
    MOV dword ptr [EBP + -0x14],ECX
physicalLife_004c726e:
    MOV dword ptr [EBP + -0x2c],ECX
physicalLife_004c7271:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_004c7278:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_004c727f:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_004c7286:
    MOV EAX,ECX
physicalLife_004c7288:
    MOV EDX,dword ptr [EAX + 0x1c]
physicalLife_004c728b:
    TEST EDX,EDX
physicalLife_004c728d:
    JZ physicalLife_004c7298
physicalLife_004c728f:
    MOV ECX,dword ptr [EAX + 0x20]
physicalLife_004c7292:
    MOV EBX,dword ptr [ECX]
physicalLife_004c7294:
    PUSH EDX
physicalLife_004c7295:
    CALL dword ptr [EBX + 0x24]
physicalLife_004c7298:
    MOV EAX,dword ptr [EBP + -0x14]
physicalLife_004c729b:
    LEA EDX,[EAX + 0x4]
physicalLife_004c729e:
    MOV dword ptr [EBP + -0x24],EDX
physicalLife_004c72a1:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_004c72a8:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_004c72af:
    MOV EAX,dword ptr [EBP + -0x24]
physicalLife_004c72b2:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_004c72b5:
    TEST EDX,EDX
physicalLife_004c72b7:
    JZ physicalLife_004c72c2
physicalLife_004c72b9:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_004c72bc:
    MOV EAX,dword ptr [ECX]
physicalLife_004c72be:
    PUSH EDX
physicalLife_004c72bf:
    CALL dword ptr [EAX + 0x24]
physicalLife_004c72c2:
    TEST byte ptr [EBP + 0x8],0x1
physicalLife_004c72c6:
    JNZ physicalLife_004c72db
physicalLife_004c72c8:
    MOV EBX,dword ptr [EBP + -0x18]
physicalLife_004c72cb:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_004c72ce:
    MOV dword ptr FS:[0x0],ECX
physicalLife_004c72d5:
    MOV ESP,EBP
physicalLife_004c72d7:
    POP EBP
physicalLife_004c72d8:
    RET 0x4
physicalLife_004c72db:
    MOV ECX,dword ptr [EBP + -0x14]
physicalLife_004c72de:
    CALL physicalLifetimeReleaseMemory
physicalLife_004c72e3:
    JMP physicalLife_004c72c8
