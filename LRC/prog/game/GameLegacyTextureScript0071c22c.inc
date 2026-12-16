//Native 0071c22c from output/garage_bparser_input_and_hud_speed; complete source body and original ownership.
script_0071c22c:
    MOV EAX,dword ptr [ESP + 0x4]
script_0071c230:
    TEST EAX,EAX
script_0071c232:
    JL script_0071c24c
script_0071c234:
    CMP EAX,dword ptr [ECX + 0xc]
script_0071c237:
    JGE script_0071c24c
script_0071c239:
    LEA EAX,[EAX + EAX*0x1]
script_0071c23c:
    ADD EAX,EAX
script_0071c23e:
    LEA EDX,[EAX + EAX*0x1]
script_0071c241:
    ADD EDX,EAX
script_0071c243:
    MOV ECX,dword ptr [ECX + 0x10]
script_0071c246:
    MOV EAX,dword ptr [EDX + ECX*0x1]
script_0071c249:
    RET 0x4
script_0071c24c:
    XOR EAX,EAX
script_0071c24e:
    RET 0x4
