//Native 00693488 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_00693488:
    MOV EDX,dword ptr [ESP + 0x4]
script_0069348c:
    TEST EDX,EDX
script_0069348e:
    JZ script_0069349b
script_00693490:
    MOV dword ptr [ECX + 0xc],EDX
script_00693493:
    MOV EAX,dword ptr [EDX]
script_00693495:
    PUSH ECX
script_00693496:
    MOV ECX,EDX
script_00693498:
    CALL dword ptr [EAX + 0x8]
script_0069349b:
    RET 0x4
