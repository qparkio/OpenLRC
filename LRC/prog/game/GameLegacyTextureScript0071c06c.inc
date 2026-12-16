//Native 0071c06c from output/garage_bparser_input_and_hud_speed; complete source body and original ownership.
script_0071c06c:
    MOV EAX,dword ptr [ECX + 0x28]
script_0071c06f:
    TEST EAX,EAX
script_0071c071:
    JL script_0071c07d
script_0071c073:
    CMP EAX,dword ptr [ECX + 0xc]
script_0071c076:
    JGE script_0071c07d
script_0071c078:
    MOVZX EAX,byte ptr [ECX + 0x30]
script_0071c07c:
    RET
script_0071c07d:
    MOV EAX,0x1
script_0071c082:
    RET
