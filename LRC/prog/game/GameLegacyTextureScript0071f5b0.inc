//Native 0071f5b0 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071f5b0:
    PUSH EDI
script_0071f5b1:
    PUSH EBP
script_0071f5b2:
    PUSH EBX
script_0071f5b3:
    MOV EDI,ECX
script_0071f5b5:
    MOV EAX,dword ptr [EDI]
script_0071f5b7:
    MOV byte ptr [EDI + 0x44],0x1
script_0071f5bb:
    MOV ECX,EDI
script_0071f5bd:
    CALL dword ptr [EAX + 0x4c]
script_0071f5c0:
    MOV EBP,EAX
script_0071f5c2:
    MOV EDX,dword ptr [EDI]
script_0071f5c4:
    MOV ECX,EDI
script_0071f5c6:
    CALL dword ptr [EDX + 0x40]
script_0071f5c9:
    MOV EBX,EAX
script_0071f5cb:
    MOV EDX,dword ptr [EDI]
script_0071f5cd:
    MOV ECX,EDI
script_0071f5cf:
    CALL dword ptr [EDX + 0x44]
script_0071f5d2:
    MOV EDX,dword ptr [EDI]
script_0071f5d4:
    MOV ECX,EDI
script_0071f5d6:
    PUSH dword ptr [ESP + 0x10]
script_0071f5da:
    PUSH EAX
script_0071f5db:
    PUSH EBX
script_0071f5dc:
    PUSH EBP
script_0071f5dd:
    CALL dword ptr [EDX]
script_0071f5df:
    MOV EAX,0x1
script_0071f5e4:
    POP EBX
script_0071f5e5:
    POP EBP
script_0071f5e6:
    POP EDI
script_0071f5e7:
    RET 0x4
