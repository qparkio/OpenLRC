//Native 0071e5ac from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071e5ac:
    PUSH EDI
script_0071e5ad:
    MOV EDI,ECX
script_0071e5af:
    MOV EAX,dword ptr [ESP + 0x8]
script_0071e5b3:
    CMP EAX,0x1
script_0071e5b6:
    JZ script_0071e5c0
script_0071e5b8:
    TEST EAX,EAX
script_0071e5ba:
    JZ script_0071e5c0
script_0071e5bc:
    POP EDI
script_0071e5bd:
    RET 0xc
script_0071e5c0:
    MOV ECX,offset scriptText00a06280
script_0071e5c5:
    MOV EDX,0x150
script_0071e5ca:
    CALL scriptDiagnosticContext
script_0071e5cf:
    MOV EAX,dword ptr [EDI]
script_0071e5d1:
    MOV ECX,EDI
script_0071e5d3:
    CALL dword ptr [EAX + 0x9c]
script_0071e5d9:
    PUSH dword ptr [ESP + 0xc]
script_0071e5dd:
    PUSH EAX
script_0071e5de:
    PUSH offset scriptText009f78c4
script_0071e5e3:
    CALL scriptDiagnosticFatal
script_0071e5e8:
    ADD ESP,0xc
script_0071e5eb:
    POP EDI
script_0071e5ec:
    RET 0xc
