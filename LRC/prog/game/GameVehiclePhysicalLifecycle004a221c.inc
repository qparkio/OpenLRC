//Native 004a221c: complete source from output/garage_physical_owner_lifecycle.
physicalLife_004a221c:
    PUSH EBP
physicalLife_004a221d:
    MOV EBP,ESP
physicalLife_004a221f:
    PUSH -0x1
physicalLife_004a2221:
    PUSH offset lrcPhysicalLifetimeHandler004a221c
physicalLife_004a2226:
    MOV EAX,FS:[0x0]
physicalLife_004a222c:
    PUSH EAX
physicalLife_004a222d:
    MOV dword ptr FS:[0x0],ESP
physicalLife_004a2234:
    SUB ESP,0x14
physicalLife_004a2237:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_004a223a:
    MOV dword ptr [EBP + -0x1c],EDI
physicalLife_004a223d:
    MOV dword ptr [EBP + -0x18],ESI
physicalLife_004a2240:
    MOV dword ptr [EBP + -0x14],EBX
physicalLife_004a2243:
    MOV dword ptr [EBP + -0x20],ECX
physicalLife_004a2246:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_004a224d:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_004a2254:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_004a225b:
    MOV dword ptr [EBP + -0x4],0x3
physicalLife_004a2262:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_004a2269:
    MOV ECX,dword ptr [EBP + -0x20]
physicalLife_004a226c:
    LEA EAX,[ECX + 0x5c]
physicalLife_004a226f:
    MOV EDX,dword ptr [ECX + 0x64]
physicalLife_004a2272:
    TEST EDX,EDX
physicalLife_004a2274:
    JZ physicalLife_004a2282
physicalLife_004a2276:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_004a2279:
    MOV EAX,dword ptr [ECX]
physicalLife_004a227b:
    PUSH EDX
physicalLife_004a227c:
    CALL dword ptr [EAX + 0x24]
physicalLife_004a227f:
    MOV ECX,dword ptr [EBP + -0x20]
physicalLife_004a2282:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_004a2289:
    ADD ECX,0x30
physicalLife_004a228c:
    CALL physicalLifetimeMaterialSelector
physicalLife_004a2291:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_004a2298:
    MOV ECX,dword ptr [EBP + -0x20]
physicalLife_004a229b:
    ADD ECX,0x18
physicalLife_004a229e:
    CALL physicalLifetimeMaterialSelector
physicalLife_004a22a3:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_004a22aa:
    MOV ECX,dword ptr [EBP + -0x20]
physicalLife_004a22ad:
    CALL physicalLifetimeMaterialSelector
physicalLife_004a22b2:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_004a22b5:
    MOV dword ptr FS:[0x0],ECX
physicalLife_004a22bc:
    MOV ESP,EBP
physicalLife_004a22be:
    POP EBP
physicalLife_004a22bf:
    RET
