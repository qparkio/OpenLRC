//Native 007a0528 from output/garage_bparser_input_and_hud_speed; complete source body and original ownership.
script_007a0528:
    PUSH EDI
script_007a0529:
    PUSH ESI
script_007a052a:
    PUSH EBP
script_007a052b:
    PUSH EBX
script_007a052c:
    MOV ESI,ECX
script_007a052e:
    MOV EAX,dword ptr [ESI + 0x4]
script_007a0531:
    TEST EAX,EAX
script_007a0533:
    JLE script_007a0538
script_007a0535:
    DEC EAX
script_007a0536:
    JNZ script_007a053d
script_007a0538:
    POP EBX
script_007a0539:
    POP EBP
script_007a053a:
    POP ESI
script_007a053b:
    POP EDI
script_007a053c:
    RET
script_007a053d:
    MOV ECX,dword ptr [ESI + 0x8]
script_007a0540:
    CALL scriptNative007a0598
script_007a0545:
    MOV EDI,dword ptr [ESI + 0x8]
script_007a0548:
    XOR EAX,EAX
script_007a054a:
    MOV DH,byte ptr [EDI]
script_007a054c:
    MOV ECX,EDI
script_007a054e:
    TEST DH,DH
script_007a0550:
    JZ script_007a055a
script_007a0552:
    INC ECX
script_007a0553:
    INC EAX
script_007a0554:
    MOV DL,byte ptr [ECX]
script_007a0556:
    TEST DL,DL
script_007a0558:
    JNZ script_007a0552
script_007a055a:
    MOV EBX,EAX
script_007a055c:
    INC EBX
script_007a055d:
    CMP EBX,dword ptr [ESI]
script_007a055f:
    JG script_007a0569
script_007a0561:
    MOV dword ptr [ESI + 0x4],EBX
script_007a0564:
    POP EBX
script_007a0565:
    POP EBP
script_007a0566:
    POP ESI
script_007a0567:
    POP EDI
script_007a0568:
    RET
script_007a0569:
    MOV EBP,dword ptr [ESI + 0xc]
script_007a056c:
    MOV EDX,dword ptr [EBP]
script_007a056f:
    MOV ECX,EBP
script_007a0571:
    PUSH EBX
script_007a0572:
    PUSH EDI
script_007a0573:
    CALL dword ptr [EDX + 0x20]
script_007a0576:
    MOV EDI,EAX
script_007a0578:
    MOV EDX,dword ptr [EBP]
script_007a057b:
    MOV ECX,EBP
script_007a057d:
    PUSH EDI
script_007a057e:
    CALL dword ptr [EDX + 0x8]
script_007a0581:
    TEST EDI,EDI
script_007a0583:
    JZ script_007a0590
script_007a0585:
    MOV dword ptr [ESI + 0x4],EBX
script_007a0588:
    SHR EAX,0x0
script_007a058b:
    MOV dword ptr [ESI],EAX
script_007a058d:
    MOV dword ptr [ESI + 0x8],EDI
script_007a0590:
    POP EBX
script_007a0591:
    POP EBP
script_007a0592:
    POP ESI
script_007a0593:
    POP EDI
script_007a0594:
    RET
