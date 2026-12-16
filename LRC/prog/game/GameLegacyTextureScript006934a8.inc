//Native 006934a8 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_006934a8:
    MOV EAX,dword ptr [ECX + 0x2c]
script_006934ab:
    TEST EAX,EAX
script_006934ad:
    JZ script_006934b6
script_006934af:
    CMP dword ptr [ECX + 0x28],0x0
script_006934b3:
    JLE script_006934b6
script_006934b5:
    RET
script_006934b6:
    MOV EAX,offset scriptText009bc520
script_006934bb:
    RET
