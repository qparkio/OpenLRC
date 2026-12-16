//Native 004c759c: complete source from output/garage_mode_and_effect_tails.
physicalLife_004c759c:
    PUSH EBP
physicalLife_004c759d:
    MOV EBP,ESP
physicalLife_004c759f:
    PUSH -0x1
physicalLife_004c75a1:
    PUSH offset lrcPhysicalLifetimeHandler004c759c
physicalLife_004c75a6:
    MOV EAX,FS:[0x0]
physicalLife_004c75ac:
    PUSH EAX
physicalLife_004c75ad:
    MOV dword ptr FS:[0x0],ESP
physicalLife_004c75b4:
    SUB ESP,0x14
physicalLife_004c75b7:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_004c75ba:
    MOV dword ptr [EBP + -0x1c],EDI
physicalLife_004c75bd:
    MOV dword ptr [EBP + -0x18],ESI
physicalLife_004c75c0:
    MOV dword ptr [EBP + -0x14],EBX
physicalLife_004c75c3:
    MOV dword ptr [EBP + -0x20],ECX
physicalLife_004c75c6:
    PUSH EDX
    MOV EDX,dword ptr [physicalLifetimeTable009cbd60]
    MOV dword ptr [ECX],EDX
    POP EDX
physicalLife_004c75cc:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_004c75d3:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_004c75da:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_004c75e1:
    MOV dword ptr [EBP + -0x4],0x3
physicalLife_004c75e8:
    MOV EBX,dword ptr [EBP + -0x20]
physicalLife_004c75eb:
    LEA EAX,[EBX + 0x4]
physicalLife_004c75ee:
    MOV EDX,dword ptr [EBX + 0xc]
physicalLife_004c75f1:
    TEST EDX,EDX
physicalLife_004c75f3:
    JZ physicalLife_004c7616
physicalLife_004c75f5:
    XOR ESI,ESI
physicalLife_004c75f7:
    CMP dword ptr [EAX + 0x4],0x0
physicalLife_004c75fb:
    JLE physicalLife_004c7616
physicalLife_004c75fd:
    MOV ECX,dword ptr [EDX + ESI*0x8]
physicalLife_004c7600:
    CALL physicalLifetimeReleaseMemory
physicalLife_004c7605:
    INC ESI
physicalLife_004c7606:
    MOV EBX,dword ptr [EBP + -0x20]
physicalLife_004c7609:
    LEA EAX,[EBX + 0x4]
physicalLife_004c760c:
    CMP ESI,dword ptr [EBX + 0x8]
physicalLife_004c760f:
    JGE physicalLife_004c7616
physicalLife_004c7611:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_004c7614:
    JMP physicalLife_004c75fd
physicalLife_004c7616:
    XOR ESI,ESI
physicalLife_004c7618:
    ADD EBX,0x8c
physicalLife_004c761e:
    MOV EDX,dword ptr [EBX + 0x4]
physicalLife_004c7621:
    TEST EDX,EDX
physicalLife_004c7623:
    JLE physicalLife_004c76eb
physicalLife_004c7629:
    MOV EAX,dword ptr [EBX + 0x8]
physicalLife_004c762c:
    MOV ECX,dword ptr [EAX + ESI*0x4]
physicalLife_004c762f:
    TEST ECX,ECX
physicalLife_004c7631:
    JZ physicalLife_004c7649
physicalLife_004c7633:
    PUSH 0x1
physicalLife_004c7635:
    CALL physicalLifetimeNative004c7244
physicalLife_004c763a:
    MOV EBX,dword ptr [EBP + -0x20]
physicalLife_004c763d:
    ADD EBX,0x8c
physicalLife_004c7643:
    MOV EDX,dword ptr [EBX + 0x4]
physicalLife_004c7646:
    MOV EAX,dword ptr [EBX + 0x8]
physicalLife_004c7649:
    INC ESI
physicalLife_004c764a:
    CMP ESI,EDX
physicalLife_004c764c:
    JL physicalLife_004c762c
physicalLife_004c764e:
    TEST EAX,EAX
physicalLife_004c7650:
    JZ physicalLife_004c765b
physicalLife_004c7652:
    MOV ECX,dword ptr [EBX + 0xc]
physicalLife_004c7655:
    MOV EDX,dword ptr [ECX]
physicalLife_004c7657:
    PUSH EAX
physicalLife_004c7658:
    CALL dword ptr [EDX + 0x24]
physicalLife_004c765b:
    XOR EAX,EAX
physicalLife_004c765d:
    MOV dword ptr [EBX + 0x8],EAX
physicalLife_004c7660:
    MOV dword ptr [EBX + 0x4],EAX
physicalLife_004c7663:
    MOV dword ptr [EBX],EAX
physicalLife_004c7665:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_004c766c:
    MOV ECX,dword ptr [EBP + -0x20]
physicalLife_004c766f:
    LEA EAX,[ECX + 0x8c]
physicalLife_004c7675:
    MOV EDX,dword ptr [ECX + 0x94]
physicalLife_004c767b:
    TEST EDX,EDX
physicalLife_004c767d:
    JZ physicalLife_004c768b
physicalLife_004c767f:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_004c7682:
    MOV EAX,dword ptr [ECX]
physicalLife_004c7684:
    PUSH EDX
physicalLife_004c7685:
    CALL dword ptr [EAX + 0x24]
physicalLife_004c7688:
    MOV ECX,dword ptr [EBP + -0x20]
physicalLife_004c768b:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_004c7692:
    ADD ECX,0x28
physicalLife_004c7695:
    CALL physicalLifetimeDataBlock
physicalLife_004c769a:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_004c76a1:
    MOV ECX,dword ptr [EBP + -0x20]
physicalLife_004c76a4:
    LEA EAX,[ECX + 0x14]
physicalLife_004c76a7:
    MOV EDX,dword ptr [ECX + 0x1c]
physicalLife_004c76aa:
    TEST EDX,EDX
physicalLife_004c76ac:
    JZ physicalLife_004c76ba
physicalLife_004c76ae:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_004c76b1:
    MOV EAX,dword ptr [ECX]
physicalLife_004c76b3:
    PUSH EDX
physicalLife_004c76b4:
    CALL dword ptr [EAX + 0x24]
physicalLife_004c76b7:
    MOV ECX,dword ptr [EBP + -0x20]
physicalLife_004c76ba:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_004c76c1:
    LEA EAX,[ECX + 0x4]
physicalLife_004c76c4:
    MOV EDX,dword ptr [ECX + 0xc]
physicalLife_004c76c7:
    TEST EDX,EDX
physicalLife_004c76c9:
    JZ physicalLife_004c76d4
physicalLife_004c76cb:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_004c76ce:
    MOV EAX,dword ptr [ECX]
physicalLife_004c76d0:
    PUSH EDX
physicalLife_004c76d1:
    CALL dword ptr [EAX + 0x24]
physicalLife_004c76d4:
    MOV EDI,dword ptr [EBP + -0x1c]
physicalLife_004c76d7:
    MOV ESI,dword ptr [EBP + -0x18]
physicalLife_004c76da:
    MOV EBX,dword ptr [EBP + -0x14]
physicalLife_004c76dd:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_004c76e0:
    MOV dword ptr FS:[0x0],ECX
physicalLife_004c76e7:
    MOV ESP,EBP
physicalLife_004c76e9:
    POP EBP
physicalLife_004c76ea:
    RET
physicalLife_004c76eb:
    MOV EAX,dword ptr [EBX + 0x8]
physicalLife_004c76ee:
    JMP physicalLife_004c764e
