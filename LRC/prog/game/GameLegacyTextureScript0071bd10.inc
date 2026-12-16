//Native 0071bd10 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071bd10:
    PUSH EBX
script_0071bd11:
    MOV EBX,ECX
script_0071bd13:
    MOV ECX,EBX
script_0071bd15:
    CALL scriptNative0071bd30
script_0071bd1a:
    TEST byte ptr [ESP + 0x8],0x1
script_0071bd1f:
    JNZ script_0071bd25
script_0071bd21:
    POP EBX
script_0071bd22:
    RET 0x4
script_0071bd25:
    MOV ECX,EBX
script_0071bd27:
    CALL scriptReleaseMemory
script_0071bd2c:
    POP EBX
script_0071bd2d:
    RET 0x4
