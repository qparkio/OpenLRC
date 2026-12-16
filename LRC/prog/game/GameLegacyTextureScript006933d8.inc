//Native 006933d8 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_006933d8:
    PUSH EDI
script_006933d9:
    PUSH ESI
script_006933da:
    PUSH EBP
script_006933db:
    PUSH EBX
script_006933dc:
    PUSH ESI
script_006933dd:
    MOV EBX,ECX
script_006933df:
    MOVZX EBP,byte ptr [ESP + 0x18]
script_006933e4:
    CMP EBP,0xa
script_006933e7:
    JZ script_006933f1
script_006933e9:
    MOVZX EAX,byte ptr [EBX + 0x8]
script_006933ed:
    TEST EAX,EAX
script_006933ef:
    JZ script_0069340e
script_006933f1:
    MOV EAX,dword ptr [EBX]
script_006933f3:
    MOV ECX,EBX
script_006933f5:
    CALL dword ptr [EAX + 0x40]
script_006933f8:
    MOV EDX,dword ptr [EBX]
script_006933fa:
    INC EAX
script_006933fb:
    MOV ECX,EBX
script_006933fd:
    PUSH EAX
script_006933fe:
    CALL dword ptr [EDX + 0x2c]
script_00693401:
    MOV EAX,dword ptr [EBX]
script_00693403:
    MOV ECX,EBX
script_00693405:
    PUSH 0x1
script_00693407:
    CALL dword ptr [EAX + 0x30]
script_0069340a:
    MOV byte ptr [EBX + 0x8],0x0
script_0069340e:
    CMP EBP,0xa
script_00693411:
    JZ script_0069342d
script_00693413:
    CMP EBP,0xd
script_00693416:
    JZ script_0069347f
script_00693418:
    CMP EBP,0x9
script_0069341b:
    JZ script_00693445
script_0069341d:
    MOV EAX,dword ptr [EBX]
script_0069341f:
    MOV ECX,EBX
script_00693421:
    CALL dword ptr [EAX + 0x44]
script_00693424:
    MOV EDX,dword ptr [EBX]
script_00693426:
    INC EAX
script_00693427:
    MOV ECX,EBX
script_00693429:
    PUSH EAX
script_0069342a:
    CALL dword ptr [EDX + 0x30]
script_0069342d:
    MOV EAX,dword ptr [EBX]
script_0069342f:
    MOV ECX,EBX
script_00693431:
    CALL dword ptr [EAX + 0x48]
script_00693434:
    MOV EDX,dword ptr [EBX]
script_00693436:
    INC EAX
script_00693437:
    MOV ECX,EBX
script_00693439:
    PUSH EAX
script_0069343a:
    CALL dword ptr [EDX + 0x34]
script_0069343d:
    POP ECX
script_0069343e:
    POP EBX
script_0069343f:
    POP EBP
script_00693440:
    POP ESI
script_00693441:
    POP EDI
script_00693442:
    RET 0x4
script_00693445:
    MOV EAX,dword ptr [EBX]
script_00693447:
    MOV ECX,EBX
script_00693449:
    CALL dword ptr [EAX + 0x44]
script_0069344c:
    MOV EDI,EAX
script_0069344e:
    MOV EDX,dword ptr [EBX]
script_00693450:
    MOV ECX,EBX
script_00693452:
    CALL dword ptr [EDX + 0x50]
script_00693455:
    MOV dword ptr [ESP],EAX
script_00693458:
    MOV EDX,dword ptr [EBX]
script_0069345a:
    MOV ECX,EBX
script_0069345c:
    CALL dword ptr [EDX + 0x44]
script_0069345f:
    MOV ESI,EAX
script_00693461:
    MOV EDX,dword ptr [EBX]
script_00693463:
    MOV ECX,EBX
script_00693465:
    CALL dword ptr [EDX + 0x50]
script_00693468:
    MOV ECX,EAX
script_0069346a:
    MOV EBP,dword ptr [EBX]
script_0069346c:
    DEC ESI
script_0069346d:
    MOV EAX,ESI
script_0069346f:
    ADD EDI,dword ptr [ESP]
script_00693472:
    CDQ
script_00693473:
    IDIV ECX
script_00693475:
    SUB EDI,EDX
script_00693477:
    PUSH EDI
script_00693478:
    MOV ECX,EBX
script_0069347a:
    CALL dword ptr [EBP + 0x30]
script_0069347d:
    JMP script_0069342d
script_0069347f:
    MOV byte ptr [EBX + 0x8],0x1
script_00693483:
    JMP script_0069342d
