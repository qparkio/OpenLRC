//Native 0071e6f4 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071e6f4:
    PUSH ESI
script_0071e6f5:
    MOV ESI,ECX
script_0071e6f7:
    MOV EAX,dword ptr [ESI + 0x84]
script_0071e6fd:
    CMP EAX,dword ptr [ESI + 0x5c]
script_0071e700:
    JGE script_0071e706
script_0071e702:
    XOR EAX,EAX
script_0071e704:
    POP ESI
script_0071e705:
    RET
script_0071e706:
    MOV ECX,ESI
script_0071e708:
    CALL scriptNative0071eed4
script_0071e70d:
    MOVZX EAX,AL
script_0071e710:
    TEST EAX,EAX
script_0071e712:
    JNZ script_0071e718
script_0071e714:
    XOR EAX,EAX
script_0071e716:
    POP ESI
script_0071e717:
    RET
script_0071e718:
    MOV ECX,dword ptr [ESI + 0xc]
script_0071e71b:
    MOV EAX,dword ptr [ECX]
script_0071e71d:
    CALL dword ptr [EAX + 0xc]
script_0071e720:
    POP ESI
script_0071e721:
    RET
