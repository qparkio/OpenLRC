//Native 0071e7b0 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071e7b0:
    PUSH EDI
script_0071e7b1:
    PUSH ESI
script_0071e7b2:
    PUSH EBP
script_0071e7b3:
    PUSH EBX
script_0071e7b4:
    MOV ESI,ECX
script_0071e7b6:
    MOV EDI,dword ptr [ESP + 0x14]
script_0071e7ba:
    MOV EAX,dword ptr [ESI]
script_0071e7bc:
    MOV ECX,ESI
script_0071e7be:
    CALL dword ptr [EAX + 0xa0]
script_0071e7c4:
    MOV EBP,EAX
script_0071e7c6:
    MOV EDX,dword ptr [ESI]
script_0071e7c8:
    MOV ECX,ESI
script_0071e7ca:
    CALL dword ptr [EDX + 0xa4]
script_0071e7d0:
    MOV EBX,EAX
script_0071e7d2:
    MOV EDX,dword ptr [ESI]
script_0071e7d4:
    MOV ECX,ESI
script_0071e7d6:
    CALL dword ptr [EDX + 0xa8]
script_0071e7dc:
    TEST EDI,EDI
script_0071e7de:
    JZ script_0071e7f9
script_0071e7e0:
    MOV EDX,dword ptr [ESI]
script_0071e7e2:
    MOV ECX,ESI
script_0071e7e4:
    PUSH -0x1
script_0071e7e6:
    PUSH EDI
script_0071e7e7:
    PUSH EAX
script_0071e7e8:
    PUSH EBX
script_0071e7e9:
    PUSH EBP
script_0071e7ea:
    PUSH 0x2
script_0071e7ec:
    CALL dword ptr [EDX + 0x8c]
script_0071e7f2:
    POP EBX
script_0071e7f3:
    POP EBP
script_0071e7f4:
    POP ESI
script_0071e7f5:
    POP EDI
script_0071e7f6:
    RET 0x4
script_0071e7f9:
    MOV EDI,offset scriptText009f1c7c
script_0071e7fe:
    JMP script_0071e7e0
