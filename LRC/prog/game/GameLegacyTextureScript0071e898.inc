//Native 0071e898 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071e898:
    PUSH EDI
script_0071e899:
    PUSH ESI
script_0071e89a:
    PUSH EBP
script_0071e89b:
    PUSH EBX
script_0071e89c:
    MOV EDI,ECX
script_0071e89e:
    MOV ECX,offset scriptText00a06280
script_0071e8a3:
    MOV EDX,0xbe
script_0071e8a8:
    CALL scriptDiagnosticContext
script_0071e8ad:
    MOV EAX,dword ptr [EDI]
script_0071e8af:
    MOV ECX,EDI
script_0071e8b1:
    CALL dword ptr [EAX + 0x9c]
script_0071e8b7:
    MOV ESI,EAX
script_0071e8b9:
    MOV EDX,dword ptr [EDI]
script_0071e8bb:
    MOV ECX,EDI
script_0071e8bd:
    CALL dword ptr [EDX + 0xa0]
script_0071e8c3:
    MOV EDX,dword ptr [EDI]
script_0071e8c5:
    MOV ECX,EDI
script_0071e8c7:
    PUSH EAX
script_0071e8c8:
    CALL dword ptr [EDX + 0xac]
script_0071e8ce:
    MOV EBP,EAX
script_0071e8d0:
    MOV EDX,dword ptr [EDI]
script_0071e8d2:
    MOV ECX,EDI
script_0071e8d4:
    CALL dword ptr [EDX + 0xa4]
script_0071e8da:
    MOV EBX,EAX
script_0071e8dc:
    MOV EDX,dword ptr [EDI]
script_0071e8de:
    MOV ECX,EDI
script_0071e8e0:
    CALL dword ptr [EDX + 0xa8]
script_0071e8e6:
    PUSH EAX
script_0071e8e7:
    PUSH EBX
script_0071e8e8:
    PUSH EBP
script_0071e8e9:
    PUSH ESI
script_0071e8ea:
    PUSH offset scriptText00a062e8
script_0071e8ef:
    CALL scriptDiagnosticFatal
script_0071e8f4:
    ADD ESP,0x14
script_0071e8f7:
    POP EBX
script_0071e8f8:
    POP EBP
script_0071e8f9:
    POP ESI
script_0071e8fa:
    POP EDI
script_0071e8fb:
    RET
