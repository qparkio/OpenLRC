//Native 0071c204 from output/garage_bparser_input_and_hud_speed; complete source body and original ownership.
script_0071c204:
    PUSH EDI
script_0071c205:
    MOV EDI,ECX
script_0071c207:
    MOV ECX,dword ptr [ESP + 0x8]
script_0071c20b:
    MOV dword ptr [EDI + 0x4],ECX
script_0071c20e:
    TEST ECX,ECX
script_0071c210:
    JZ script_0071c225
script_0071c212:
    MOV EAX,dword ptr [ECX]
script_0071c214:
    PUSH dword ptr [EDI + 0x28]
script_0071c217:
    CALL dword ptr [EAX + 0x38]
script_0071c21a:
    MOV ECX,dword ptr [EDI + 0x4]
script_0071c21d:
    MOV EAX,dword ptr [ECX]
script_0071c21f:
    PUSH dword ptr [EDI + 0x2c]
script_0071c222:
    CALL dword ptr [EAX + 0x34]
script_0071c225:
    POP EDI
script_0071c226:
    RET 0x4
