//Native 00413604: complete source from output/garage_texture_script_cleanup_and_strings.
physicalLife_00413604:
    PUSH EBP
physicalLife_00413605:
    MOV EBP,ESP
physicalLife_00413607:
    PUSH -0x1
physicalLife_00413609:
    PUSH offset lrcPhysicalLifetimeHandler00413604
physicalLife_0041360e:
    MOV EAX,FS:[0x0]
physicalLife_00413614:
    PUSH EAX
physicalLife_00413615:
    MOV dword ptr FS:[0x0],ESP
physicalLife_0041361c:
    SUB ESP,0x1c
physicalLife_0041361f:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_00413622:
    MOV dword ptr [EBP + -0x24],EDI
physicalLife_00413625:
    MOV dword ptr [EBP + -0x20],ESI
physicalLife_00413628:
    MOV dword ptr [EBP + -0x1c],EBX
physicalLife_0041362b:
    XOR EAX,EAX
physicalLife_0041362d:
    MOV dword ptr [EBP + -0x18],ECX
physicalLife_00413630:
    CMP dword ptr [ECX + 0x4],0x0
physicalLife_00413634:
    MOV dword ptr [EBP + -0x14],EAX
physicalLife_00413637:
    JLE physicalLife_0041367e
physicalLife_00413639:
    MOV EAX,dword ptr [EBP + -0x14]
physicalLife_0041363c:
    LEA ECX,[EAX + EAX*0x1]
physicalLife_0041363f:
    ADD ECX,ECX
physicalLife_00413641:
    ADD ECX,ECX
physicalLife_00413643:
    ADD ECX,ECX
physicalLife_00413645:
    MOV EDX,dword ptr [EBP + -0x18]
physicalLife_00413648:
    ADD ECX,dword ptr [EDX + 0x8]
physicalLife_0041364b:
    MOV dword ptr [EBP + -0x28],ECX
physicalLife_0041364e:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_00413655:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_0041365c:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0041365f:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_00413662:
    TEST EDX,EDX
physicalLife_00413664:
    JZ physicalLife_0041366f
physicalLife_00413666:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_00413669:
    MOV EAX,dword ptr [ECX]
physicalLife_0041366b:
    PUSH EDX
physicalLife_0041366c:
    CALL dword ptr [EAX + 0x24]
physicalLife_0041366f:
    MOV EAX,dword ptr [EBP + -0x14]
physicalLife_00413672:
    INC EAX
physicalLife_00413673:
    MOV EDX,dword ptr [EBP + -0x18]
physicalLife_00413676:
    MOV dword ptr [EBP + -0x14],EAX
physicalLife_00413679:
    CMP EAX,dword ptr [EDX + 0x4]
physicalLife_0041367c:
    JL physicalLife_00413639
physicalLife_0041367e:
    MOV EAX,dword ptr [EBP + -0x18]
physicalLife_00413681:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_00413684:
    TEST EDX,EDX
physicalLife_00413686:
    JZ physicalLife_00413691
physicalLife_00413688:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0041368b:
    MOV EBX,dword ptr [ECX]
physicalLife_0041368d:
    PUSH EDX
physicalLife_0041368e:
    CALL dword ptr [EBX + 0x24]
physicalLife_00413691:
    MOV EDI,dword ptr [EBP + -0x24]
physicalLife_00413694:
    MOV ESI,dword ptr [EBP + -0x20]
physicalLife_00413697:
    MOV EBX,dword ptr [EBP + -0x1c]
physicalLife_0041369a:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_0041369d:
    MOV dword ptr FS:[0x0],ECX
physicalLife_004136a4:
    MOV ESP,EBP
physicalLife_004136a6:
    POP EBP
physicalLife_004136a7:
    RET
