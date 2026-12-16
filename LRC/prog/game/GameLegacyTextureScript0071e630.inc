//Native 0071e630 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071e630:
    MOV EAX,dword ptr [ECX + 0x84]
script_0071e636:
    CMP EAX,dword ptr [ECX + 0x5c]
script_0071e639:
    JGE script_0071e646
script_0071e63b:
    LEA EDX,[EAX + EAX*0x4]
script_0071e63e:
    MOV ECX,dword ptr [ECX + 0x60]
script_0071e641:
    MOV EAX,dword ptr [ECX + EDX*0x4 + 0xc]
script_0071e645:
    RET
script_0071e646:
    MOV EAX,dword ptr [ECX]
script_0071e648:
    CALL dword ptr [EAX + 0x44]
script_0071e64b:
    RET
