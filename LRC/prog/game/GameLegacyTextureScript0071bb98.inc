//Native 0071bb98 from output/garage_bparser_input_and_hud_speed; complete source body and original ownership.
script_0071bb98:
    PUSH EBX
script_0071bb99:
    MOV EBX,ECX
script_0071bb9b:
    MOV ECX,EBX
script_0071bb9d:
    CALL scriptNative0071bbb8
script_0071bba2:
    TEST byte ptr [ESP + 0x8],0x1
script_0071bba7:
    JNZ script_0071bbad
script_0071bba9:
    POP EBX
script_0071bbaa:
    RET 0x4
script_0071bbad:
    MOV ECX,EBX
script_0071bbaf:
    CALL scriptReleaseMemory
script_0071bbb4:
    POP EBX
script_0071bbb5:
    RET 0x4
