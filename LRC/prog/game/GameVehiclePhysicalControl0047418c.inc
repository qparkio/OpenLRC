//Native 0047418c; complete source from output/garage_physical_spatial_lookup, no execution.
control_0047418c:
    PUSH EDI
control_0047418d:
    PUSH ESI
control_0047418e:
    PUSH EBP
control_0047418f:
    PUSH EBX
control_00474190:
    MOV EBX,ECX
control_00474192:
    MOV ECX,dword ptr [ESP + 0x14]
control_00474196:
    MOV EDX,dword ptr [ESP + 0x18]
control_0047419a:
    MOV EAX,dword ptr [ESP + 0x20]
control_0047419e:
    SAR EAX,0x1
control_004741a0:
    CMP EAX,0x1
control_004741a3:
    JZ control_004741e9
control_004741a5:
    TEST EAX,ECX
control_004741a7:
    JZ control_004741b0
control_004741a9:
    MOV EBP,0x1
control_004741ae:
    JMP control_004741b2
control_004741b0:
    XOR EBP,EBP
control_004741b2:
    TEST EDX,EAX
control_004741b4:
    JZ control_004741bd
control_004741b6:
    MOV ESI,0x1
control_004741bb:
    JMP control_004741bf
control_004741bd:
    XOR ESI,ESI
control_004741bf:
    MOV EDI,dword ptr [ESP + 0x1c]
control_004741c3:
    TEST EDI,EAX
control_004741c5:
    JZ control_004741ce
control_004741c7:
    MOV EDI,0x1
control_004741cc:
    JMP control_004741d0
control_004741ce:
    XOR EDI,EDI
control_004741d0:
    ADD EBP,EBP
control_004741d2:
    ADD EBP,EBP
control_004741d4:
    ADD EBX,EBP
control_004741d6:
    ADD ESI,ESI
control_004741d8:
    ADD ESI,ESI
control_004741da:
    ADD ESI,ESI
control_004741dc:
    ADD EBX,ESI
control_004741de:
    ADD EDI,EDI
control_004741e0:
    MOV EBX,dword ptr [EBX + EDI*0x8]
control_004741e3:
    TEST EBX,EBX
control_004741e5:
    JZ control_00474216
control_004741e7:
    JMP control_0047419e
control_004741e9:
    AND ECX,0x1
control_004741ec:
    ADD ECX,ECX
control_004741ee:
    ADD ECX,ECX
control_004741f0:
    ADD EBX,ECX
control_004741f2:
    AND EDX,0x1
control_004741f5:
    ADD EDX,EDX
control_004741f7:
    ADD EDX,EDX
control_004741f9:
    ADD EDX,EDX
control_004741fb:
    MOV EAX,dword ptr [ESP + 0x1c]
control_004741ff:
    AND EAX,0x1
control_00474202:
    ADD EAX,EAX
control_00474204:
    ADD EAX,EAX
control_00474206:
    ADD EAX,EAX
control_00474208:
    ADD EAX,EAX
control_0047420a:
    ADD EDX,EAX
control_0047420c:
    MOV EAX,dword ptr [EDX + EBX*0x1]
control_0047420f:
    POP EBX
control_00474210:
    POP EBP
control_00474211:
    POP ESI
control_00474212:
    POP EDI
control_00474213:
    RET 0x10
control_00474216:
    XOR EAX,EAX
control_00474218:
    POP EBX
control_00474219:
    POP EBP
control_0047421a:
    POP ESI
control_0047421b:
    POP EDI
control_0047421c:
    RET 0x10
