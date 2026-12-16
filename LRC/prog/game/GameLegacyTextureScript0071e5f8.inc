//Native 0071e5f8 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071e5f8:
    MOV EAX,dword ptr [ECX + 0x84]
script_0071e5fe:
    CMP EAX,dword ptr [ECX + 0x5c]
script_0071e601:
    JGE script_0071e60e
script_0071e603:
    LEA EDX,[EAX + EAX*0x4]
script_0071e606:
    MOV ECX,dword ptr [ECX + 0x60]
script_0071e609:
    MOV EAX,dword ptr [ECX + EDX*0x4 + 0x4]
script_0071e60d:
    RET
script_0071e60e:
    MOV EAX,dword ptr [ECX]
script_0071e610:
    CALL dword ptr [EAX + 0x4c]
script_0071e613:
    RET
