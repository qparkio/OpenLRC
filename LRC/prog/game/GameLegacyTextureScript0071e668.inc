//Native 0071e668 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071e668:
    PUSH EDI
script_0071e669:
    PUSH ESI
script_0071e66a:
    PUSH EBP
script_0071e66b:
    MOV EDX,dword ptr [ESP + 0x10]
script_0071e66f:
    MOV byte ptr [EDX],0x0
script_0071e672:
    MOV EAX,dword ptr [ECX + 0x84]
script_0071e678:
    CMP EAX,dword ptr [ECX + 0x5c]
script_0071e67b:
    JGE script_0071e6c4
script_0071e67d:
    MOV EBP,dword ptr [ECX + 0x60]
script_0071e680:
    LEA ESI,[EAX + EAX*0x4]
script_0071e683:
    CMP dword ptr [EBP + ESI*0x4],0x0
script_0071e688:
    JZ script_0071e6e1
script_0071e68a:
    MOV ESI,dword ptr [EBP + ESI*0x4 + 0x10]
script_0071e68e:
    TEST ESI,ESI
script_0071e690:
    JGE script_0071e69b
script_0071e692:
    INC EAX
script_0071e693:
    MOV dword ptr [ECX + 0x84],EAX
script_0071e699:
    JMP script_0071e6bf
script_0071e69b:
    MOV EBP,dword ptr [ECX + 0x8c]
script_0071e6a1:
    ADD ESI,EBP
script_0071e6a3:
    MOV EDI,dword ptr [ECX + 0x50]
script_0071e6a6:
    MOVZX ESI,byte ptr [ESI + EDI*0x1]
script_0071e6aa:
    TEST ESI,ESI
script_0071e6ac:
    JNZ script_0071e6d0
script_0071e6ae:
    INC EAX
script_0071e6af:
    MOV dword ptr [ECX + 0x84],EAX
script_0071e6b5:
    MOV dword ptr [ECX + 0x8c],0x0
script_0071e6bf:
    CMP EAX,dword ptr [ECX + 0x5c]
script_0071e6c2:
    JL script_0071e67d
script_0071e6c4:
    PUSH EDX
script_0071e6c5:
    CALL scriptNative0071ee3c
script_0071e6ca:
    POP EBP
script_0071e6cb:
    POP ESI
script_0071e6cc:
    POP EDI
script_0071e6cd:
    RET 0x4
script_0071e6d0:
    MOV EDX,EBP
script_0071e6d2:
    MOV EAX,ESI
script_0071e6d4:
    INC EDX
script_0071e6d5:
    MOV dword ptr [ECX + 0x8c],EDX
script_0071e6db:
    POP EBP
script_0071e6dc:
    POP ESI
script_0071e6dd:
    POP EDI
script_0071e6de:
    RET 0x4
script_0071e6e1:
    INC EAX
script_0071e6e2:
    MOV dword ptr [ECX + 0x84],EAX
script_0071e6e8:
    MOV byte ptr [EDX],0x1
script_0071e6eb:
    XOR EAX,EAX
script_0071e6ed:
    POP EBP
script_0071e6ee:
    POP ESI
script_0071e6ef:
    POP EDI
script_0071e6f0:
    RET 0x4
