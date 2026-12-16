//Native 0071c050 from output/garage_bparser_input_and_hud_speed; complete source body and original ownership.
script_0071c050:
    MOV EAX,dword ptr [ECX + 0x28]
script_0071c053:
    TEST EAX,EAX
script_0071c055:
    JGE script_0071c05d
script_0071c057:
    MOV EAX,0x1
script_0071c05c:
    RET
script_0071c05d:
    CMP EAX,dword ptr [ECX + 0xc]
script_0071c060:
    JL script_0071c068
script_0071c062:
    MOV EAX,0x1
script_0071c067:
    RET
script_0071c068:
    XOR EAX,EAX
script_0071c06a:
    RET
