//Native 0071c2d4 from output/garage_bparser_input_and_hud_speed; complete source body and original ownership.
script_0071c2d4:
    PUSH EDI
script_0071c2d5:
    PUSH ESI
script_0071c2d6:
    PUSH EBP
script_0071c2d7:
    PUSH EBX
script_0071c2d8:
    SUB ESP,0x14
script_0071c2db:
    MOV EDI,ECX
script_0071c2dd:
    MOV ESI,dword ptr [ESP + 0x28]
script_0071c2e1:
    TEST ESI,ESI
script_0071c2e3:
    JL script_0071c461
script_0071c2e9:
    CMP ESI,dword ptr [EDI + 0xc]
script_0071c2ec:
    JGE script_0071c461
script_0071c2f2:
    MOV EAX,dword ptr [EDI + 0x28]
script_0071c2f5:
    TEST EAX,EAX
script_0071c2f7:
    JL script_0071c40d
script_0071c2fd:
    MOV dword ptr [ESP],EAX
script_0071c300:
    MOV ECX,dword ptr [EDI + 0x4]
script_0071c303:
    TEST ECX,ECX
script_0071c305:
    JZ script_0071c331
script_0071c307:
    MOV EAX,dword ptr [ECX]
script_0071c309:
    CALL dword ptr [EAX + 0x40]
script_0071c30c:
    MOV dword ptr [ESP + 0x4],EAX
script_0071c310:
    MOV ECX,dword ptr [EDI + 0x4]
script_0071c313:
    MOV EAX,dword ptr [ECX]
script_0071c315:
    CALL dword ptr [EAX + 0x44]
script_0071c318:
    MOV dword ptr [ESP + 0x8],EAX
script_0071c31c:
    MOV ECX,dword ptr [EDI + 0x4]
script_0071c31f:
    MOV EAX,dword ptr [ECX]
script_0071c321:
    CALL dword ptr [EAX + 0x5c]
script_0071c324:
    SUB dword ptr [EDI + 0x2c],EAX
script_0071c327:
    MOV ECX,dword ptr [EDI + 0x4]
script_0071c32a:
    MOV EAX,dword ptr [ECX]
script_0071c32c:
    CALL dword ptr [EAX + 0x60]
script_0071c32f:
    JMP script_0071c33e
script_0071c331:
    MOV EAX,0x1
script_0071c336:
    MOV dword ptr [ESP + 0x4],EAX
script_0071c33a:
    MOV dword ptr [ESP + 0x8],EAX
script_0071c33e:
    MOV EAX,dword ptr [EDI + 0x2c]
script_0071c341:
    LEA EBX,[EDI + 0x18]
script_0071c344:
    MOV dword ptr [ESP + 0xc],EAX
script_0071c348:
    MOV EAX,dword ptr [EDI + 0x1c]
script_0071c34b:
    LEA EBP,[EAX + 0x1]
script_0071c34e:
    MOV EDX,dword ptr [EDI + 0x18]
script_0071c351:
    CMP EBP,EDX
script_0071c353:
    JG script_0071c387
script_0071c355:
    LEA EDX,[EAX + EAX*0x1]
script_0071c358:
    ADD EDX,EDX
script_0071c35a:
    ADD EDX,EDX
script_0071c35c:
    ADD EDX,EDX
script_0071c35e:
    ADD EDX,dword ptr [EDI + 0x20]
script_0071c361:
    MOV EBX,dword ptr [ESP]
script_0071c364:
    MOV EBP,dword ptr [ESP + 0x4]
script_0071c368:
    MOV dword ptr [EDX],EBX
script_0071c36a:
    MOV EBX,dword ptr [ESP + 0x8]
script_0071c36e:
    MOV dword ptr [EDX + 0x4],EBP
script_0071c371:
    MOV dword ptr [EDX + 0x8],EBX
script_0071c374:
    MOV EBX,dword ptr [ESP + 0xc]
script_0071c378:
    MOV dword ptr [EDX + 0xc],EBX
script_0071c37b:
    MOV EBP,dword ptr [EDI + 0x1c]
script_0071c37e:
    INC EBP
script_0071c37f:
    MOV dword ptr [EDI + 0x1c],EBP
script_0071c382:
    JMP script_0071c409
script_0071c387:
    JLE script_0071c3a4
script_0071c389:
    ADD EBP,0x7
script_0071c38c:
    MOV EAX,0x80000001
script_0071c391:
    IMUL EBP
script_0071c393:
    ADD EDX,EBP
script_0071c395:
    SAR EDX,0x2
script_0071c398:
    SAR EBP,0x1f
script_0071c39b:
    SUB EDX,EBP
script_0071c39d:
    ADD EDX,EDX
script_0071c39f:
    ADD EDX,EDX
script_0071c3a1:
    LEA EBP,[EDX + EDX*0x1]
script_0071c3a4:
    MOV ECX,dword ptr [EDI + 0x24]
script_0071c3a7:
    ADD EBP,EBP
script_0071c3a9:
    ADD EBP,EBP
script_0071c3ab:
    MOV dword ptr [ESP + 0x10],ECX
script_0071c3af:
    ADD EBP,EBP
script_0071c3b1:
    ADD EBP,EBP
script_0071c3b3:
    MOV EAX,dword ptr [ECX]
script_0071c3b5:
    PUSH EBP
script_0071c3b6:
    PUSH dword ptr [EDI + 0x20]
script_0071c3b9:
    CALL dword ptr [EAX + 0x20]
script_0071c3bc:
    MOV EBP,EAX
script_0071c3be:
    MOV ECX,dword ptr [ESP + 0x10]
script_0071c3c2:
    MOV EAX,dword ptr [ECX]
script_0071c3c4:
    PUSH EBP
script_0071c3c5:
    CALL dword ptr [EAX + 0x8]
script_0071c3c8:
    TEST EBP,EBP
script_0071c3ca:
    JZ script_0071c46d
script_0071c3d0:
    SHR EAX,0x4
script_0071c3d3:
    MOV EDX,dword ptr [EDI + 0x1c]
script_0071c3d6:
    MOV dword ptr [EDI + 0x18],EAX
script_0071c3d9:
    MOV EAX,EDX
script_0071c3db:
    MOV dword ptr [EDI + 0x20],EBP
script_0071c3de:
    ADD EDX,EDX
script_0071c3e0:
    ADD EDX,EDX
script_0071c3e2:
    ADD EDX,EDX
script_0071c3e4:
    ADD EDX,EDX
script_0071c3e6:
    ADD EDX,EBP
script_0071c3e8:
    MOV EBX,dword ptr [ESP]
script_0071c3eb:
    MOV dword ptr [EDX],EBX
script_0071c3ed:
    MOV EBP,dword ptr [ESP + 0x4]
script_0071c3f1:
    MOV EBX,dword ptr [ESP + 0x8]
script_0071c3f5:
    MOV dword ptr [EDX + 0x4],EBP
script_0071c3f8:
    MOV dword ptr [EDX + 0x8],EBX
script_0071c3fb:
    MOV EBX,dword ptr [ESP + 0xc]
script_0071c3ff:
    MOV dword ptr [EDX + 0xc],EBX
script_0071c402:
    MOV EDX,dword ptr [EDI + 0x1c]
script_0071c405:
    INC EDX
script_0071c406:
    MOV dword ptr [EDI + 0x1c],EDX
script_0071c409:
    TEST EAX,EAX
script_0071c40b:
    JL script_0071c45a
script_0071c40d:
    MOV dword ptr [EDI + 0x28],ESI
script_0071c410:
    MOV ECX,dword ptr [EDI + 0x4]
script_0071c413:
    TEST ECX,ECX
script_0071c415:
    MOV dword ptr [EDI + 0x2c],0x0
script_0071c41c:
    JZ script_0071c44b
script_0071c41e:
    MOV EAX,dword ptr [ECX]
script_0071c420:
    PUSH ESI
script_0071c421:
    CALL dword ptr [EAX + 0x38]
script_0071c424:
    MOV ECX,dword ptr [EDI + 0x4]
script_0071c427:
    MOV EAX,dword ptr [ECX]
script_0071c429:
    PUSH 0x1
script_0071c42b:
    CALL dword ptr [EAX + 0x2c]
script_0071c42e:
    MOV ECX,dword ptr [EDI + 0x4]
script_0071c431:
    MOV EAX,dword ptr [ECX]
script_0071c433:
    PUSH 0x1
script_0071c435:
    CALL dword ptr [EAX + 0x30]
script_0071c438:
    MOV ECX,dword ptr [EDI + 0x4]
script_0071c43b:
    MOV EAX,dword ptr [ECX]
script_0071c43d:
    PUSH dword ptr [EDI + 0x2c]
script_0071c440:
    CALL dword ptr [EAX + 0x34]
script_0071c443:
    MOV ECX,dword ptr [EDI + 0x4]
script_0071c446:
    MOV EAX,dword ptr [ECX]
script_0071c448:
    CALL dword ptr [EAX + 0x58]
script_0071c44b:
    MOV EAX,0x1
script_0071c450:
    ADD ESP,0x14
script_0071c453:
    POP EBX
script_0071c454:
    POP EBP
script_0071c455:
    POP ESI
script_0071c456:
    POP EDI
script_0071c457:
    RET 0x4
script_0071c45a:
    MOV EAX,dword ptr [EDI]
script_0071c45c:
    MOV ECX,EDI
script_0071c45e:
    CALL dword ptr [EAX + 0x28]
script_0071c461:
    XOR EAX,EAX
script_0071c463:
    ADD ESP,0x14
script_0071c466:
    POP EBX
script_0071c467:
    POP EBP
script_0071c468:
    POP ESI
script_0071c469:
    POP EDI
script_0071c46a:
    RET 0x4
script_0071c46d:
    LEA ECX,[EDI + 0x20]
script_0071c470:
    LEA EBP,[EDI + 0x1c]
script_0071c473:
    LEA EAX,[ESP]
script_0071c476:
    PUSH 0x8
script_0071c478:
    MOV EDX,EBX
script_0071c47a:
    PUSH EAX
script_0071c47b:
    PUSH 0x10
script_0071c47d:
    PUSH 0x1
script_0071c47f:
    PUSH dword ptr [EDI + 0x1c]
script_0071c482:
    PUSH dword ptr [EDI + 0x24]
script_0071c485:
    PUSH EBP
script_0071c486:
    CALL scriptInsertArray
script_0071c48b:
    JMP script_0071c409
