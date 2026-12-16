//Native 00487288; complete source from output/actor_ai_player_dependencies, no execution.
control_00487288:
    PUSH EDI
control_00487289:
    PUSH ESI
control_0048728a:
    PUSH EBX
control_0048728b:
    SUB ESP,0x8
control_0048728e:
    MOV ESI,ECX
control_00487290:
    XOR EBX,EBX
control_00487292:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal009312a4]
    MOV EAX,[EDX]
    POP EDX
control_00487297:
    TEST EAX,EAX
control_00487299:
    JLE control_004872af
control_0048729b:
    PUSH ECX
    MOV ECX,dword ptr [physicalControlGlobal009312a8]
    MOV EDX,dword ptr [ECX]
    POP ECX
control_004872a1:
    CMP ESI,dword ptr [EDX + EBX*0x4]
control_004872a4:
    JZ control_00487369
control_004872aa:
    INC EBX
control_004872ab:
    CMP EBX,EAX
control_004872ad:
    JL control_0048729b
control_004872af:
    MOV EBX,dword ptr [physicalControlGlobal009312a0]
control_004872b4:
    MOV dword ptr [ESP],EBX
control_004872b7:
    MOV dword ptr [ESP + 0x4],ESI
control_004872bb:
    MOV ECX,dword ptr [EBX + 0x4]
control_004872be:
    LEA EDX,[ECX + 0x1]
control_004872c1:
    MOV EAX,dword ptr [EBX]
control_004872c3:
    CMP EDX,EAX
control_004872c5:
    JG control_004872e2
control_004872c7:
    ADD ECX,ECX
control_004872c9:
    ADD ECX,ECX
control_004872cb:
    ADD ECX,dword ptr [EBX + 0x8]
control_004872ce:
    MOV EAX,dword ptr [ESP + 0x4]
control_004872d2:
    MOV dword ptr [ECX],EAX
control_004872d4:
    MOV EDX,dword ptr [EBX + 0x4]
control_004872d7:
    INC EDX
control_004872d8:
    MOV dword ptr [EBX + 0x4],EDX
control_004872db:
    ADD ESP,0x8
control_004872de:
    POP EBX
control_004872df:
    POP ESI
control_004872e0:
    POP EDI
control_004872e1:
    RET
control_004872e2:
    JLE control_004872fe
control_004872e4:
    ADD ECX,0x8
control_004872e7:
    MOV EAX,0x80000001
control_004872ec:
    IMUL ECX
control_004872ee:
    ADD EDX,ECX
control_004872f0:
    SAR EDX,0x2
control_004872f3:
    SAR ECX,0x1f
control_004872f6:
    SUB EDX,ECX
control_004872f8:
    ADD EDX,EDX
control_004872fa:
    ADD EDX,EDX
control_004872fc:
    ADD EDX,EDX
control_004872fe:
    MOV EDI,dword ptr [EBX + 0xc]
control_00487301:
    ADD EDX,EDX
control_00487303:
    ADD EDX,EDX
control_00487305:
    MOV EAX,dword ptr [EDI]
control_00487307:
    MOV ECX,EDI
control_00487309:
    PUSH EDX
control_0048730a:
    PUSH dword ptr [EBX + 0x8]
control_0048730d:
    CALL dword ptr [EAX + 0x20]
control_00487310:
    MOV ESI,EAX
control_00487312:
    MOV EDX,dword ptr [EDI]
control_00487314:
    MOV ECX,EDI
control_00487316:
    PUSH ESI
control_00487317:
    CALL dword ptr [EDX + 0x8]
control_0048731a:
    TEST ESI,ESI
control_0048731c:
    JZ control_00487343
control_0048731e:
    SHR EAX,0x2
control_00487321:
    MOV EDX,dword ptr [EBX + 0x4]
control_00487324:
    MOV dword ptr [EBX],EAX
control_00487326:
    MOV dword ptr [EBX + 0x8],ESI
control_00487329:
    ADD EDX,EDX
control_0048732b:
    ADD EDX,EDX
control_0048732d:
    ADD EDX,ESI
control_0048732f:
    MOV EAX,dword ptr [ESP + 0x4]
control_00487333:
    MOV dword ptr [EDX],EAX
control_00487335:
    MOV EDX,dword ptr [EBX + 0x4]
control_00487338:
    INC EDX
control_00487339:
    MOV dword ptr [EBX + 0x4],EDX
control_0048733c:
    ADD ESP,0x8
control_0048733f:
    POP EBX
control_00487340:
    POP ESI
control_00487341:
    POP EDI
control_00487342:
    RET
control_00487343:
    LEA ECX,[EBX + 0x8]
control_00487346:
    LEA ESI,[EBX + 0x4]
control_00487349:
    LEA EAX,[ESP + 0x4]
control_0048734d:
    PUSH 0x8
control_0048734f:
    MOV EDX,EBX
control_00487351:
    PUSH EAX
control_00487352:
    PUSH 0x4
control_00487354:
    PUSH 0x1
control_00487356:
    PUSH dword ptr [EBX + 0x4]
control_00487359:
    PUSH dword ptr [EBX + 0xc]
control_0048735c:
    PUSH ESI
control_0048735d:
    CALL physicalInsertArray
control_00487362:
    ADD ESP,0x8
control_00487365:
    POP EBX
control_00487366:
    POP ESI
control_00487367:
    POP EDI
control_00487368:
    RET
control_00487369:
    MOV ECX,offset physicalControlText009c7e20
control_0048736e:
    MOV EDX,0xbae
control_00487373:
    CALL physicalDiagnosticContext
control_00487378:
    PUSH offset physicalControlText009c7ed8
control_0048737d:
    CALL physicalDiagnosticFatal
control_00487382:
    POP ECX
control_00487383:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal009312a4]
    MOV EAX,[EDX]
    POP EDX
control_00487388:
    JMP control_004872aa
