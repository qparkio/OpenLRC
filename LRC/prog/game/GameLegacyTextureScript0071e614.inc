//Native 0071e614 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071e614:
    MOV EAX,dword ptr [ECX + 0x84]
script_0071e61a:
    CMP EAX,dword ptr [ECX + 0x5c]
script_0071e61d:
    JGE script_0071e62a
script_0071e61f:
    LEA EDX,[EAX + EAX*0x4]
script_0071e622:
    MOV ECX,dword ptr [ECX + 0x60]
script_0071e625:
    MOV EAX,dword ptr [ECX + EDX*0x4 + 0x8]
script_0071e629:
    RET
script_0071e62a:
    MOV EAX,dword ptr [ECX]
script_0071e62c:
    CALL dword ptr [EAX + 0x40]
script_0071e62f:
    RET
