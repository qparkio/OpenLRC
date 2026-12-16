//Native 00413604 from output/garage_texture_script_cleanup_and_strings; complete source body and original ownership.
script_00413604:
    PUSH EBP
script_00413605:
    MOV EBP,ESP
script_00413607:
    PUSH -0x1
script_00413609:
    PUSH offset lrcTextureScriptHandler00413604
script_0041360e:
    MOV EAX,FS:[0x0]
script_00413614:
    PUSH EAX
script_00413615:
    MOV dword ptr FS:[0x0],ESP
script_0041361c:
    SUB ESP,0x1c
script_0041361f:
    MOV dword ptr [EBP + -0x10],ESP
script_00413622:
    MOV dword ptr [EBP + -0x24],EDI
script_00413625:
    MOV dword ptr [EBP + -0x20],ESI
script_00413628:
    MOV dword ptr [EBP + -0x1c],EBX
script_0041362b:
    XOR EAX,EAX
script_0041362d:
    MOV dword ptr [EBP + -0x18],ECX
script_00413630:
    CMP dword ptr [ECX + 0x4],0x0
script_00413634:
    MOV dword ptr [EBP + -0x14],EAX
script_00413637:
    JLE script_0041367e
script_00413639:
    MOV EAX,dword ptr [EBP + -0x14]
script_0041363c:
    LEA ECX,[EAX + EAX*0x1]
script_0041363f:
    ADD ECX,ECX
script_00413641:
    ADD ECX,ECX
script_00413643:
    ADD ECX,ECX
script_00413645:
    MOV EDX,dword ptr [EBP + -0x18]
script_00413648:
    ADD ECX,dword ptr [EDX + 0x8]
script_0041364b:
    MOV dword ptr [EBP + -0x28],ECX
script_0041364e:
    MOV dword ptr [EBP + -0x4],0x0
script_00413655:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_0041365c:
    MOV EAX,dword ptr [EBP + -0x28]
script_0041365f:
    MOV EDX,dword ptr [EAX + 0x8]
script_00413662:
    TEST EDX,EDX
script_00413664:
    JZ script_0041366f
script_00413666:
    MOV ECX,dword ptr [EAX + 0xc]
script_00413669:
    MOV EAX,dword ptr [ECX]
script_0041366b:
    PUSH EDX
script_0041366c:
    CALL dword ptr [EAX + 0x24]
script_0041366f:
    MOV EAX,dword ptr [EBP + -0x14]
script_00413672:
    INC EAX
script_00413673:
    MOV EDX,dword ptr [EBP + -0x18]
script_00413676:
    MOV dword ptr [EBP + -0x14],EAX
script_00413679:
    CMP EAX,dword ptr [EDX + 0x4]
script_0041367c:
    JL script_00413639
script_0041367e:
    MOV EAX,dword ptr [EBP + -0x18]
script_00413681:
    MOV EDX,dword ptr [EAX + 0x8]
script_00413684:
    TEST EDX,EDX
script_00413686:
    JZ script_00413691
script_00413688:
    MOV ECX,dword ptr [EAX + 0xc]
script_0041368b:
    MOV EBX,dword ptr [ECX]
script_0041368d:
    PUSH EDX
script_0041368e:
    CALL dword ptr [EBX + 0x24]
script_00413691:
    MOV EDI,dword ptr [EBP + -0x24]
script_00413694:
    MOV ESI,dword ptr [EBP + -0x20]
script_00413697:
    MOV EBX,dword ptr [EBP + -0x1c]
script_0041369a:
    MOV ECX,dword ptr [EBP + -0xc]
script_0041369d:
    MOV dword ptr FS:[0x0],ECX
script_004136a4:
    MOV ESP,EBP
script_004136a6:
    POP EBP
script_004136a7:
    RET
