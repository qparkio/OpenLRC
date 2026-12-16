//Native 0071e580 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071e580:
    MOV EAX,dword ptr [ESP + 0x4]
script_0071e584:
    TEST EAX,EAX
script_0071e586:
    JL script_0071e5a2
script_0071e588:
    CMP EAX,0x1
script_0071e58b:
    JLE script_0071e59a
script_0071e58d:
    CMP EAX,0x2
script_0071e590:
    JNZ script_0071e5a2
script_0071e592:
    MOV EAX,offset scriptText00a06350
script_0071e597:
    RET 0x4
script_0071e59a:
    MOV EAX,offset scriptText00a06348
script_0071e59f:
    RET 0x4
script_0071e5a2:
    MOV EAX,offset scriptText009bc520
script_0071e5a7:
    RET 0x4
