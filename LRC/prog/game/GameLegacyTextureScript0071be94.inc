//Native 0071be94 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071be94:
    PUSH EBP
script_0071be95:
    MOV EBP,ESP
script_0071be97:
    PUSH -0x1
script_0071be99:
    PUSH offset lrcTextureScriptHandler0071be94
script_0071be9e:
    MOV EAX,FS:[0x0]
script_0071bea4:
    PUSH EAX
script_0071bea5:
    MOV dword ptr FS:[0x0],ESP
script_0071beac:
    SUB ESP,0x14
script_0071beaf:
    MOV dword ptr [EBP + -0x10],ESP
script_0071beb2:
    MOV dword ptr [EBP + -0x1c],EDI
script_0071beb5:
    MOV dword ptr [EBP + -0x18],ESI
script_0071beb8:
    MOV dword ptr [EBP + -0x14],EBX
script_0071bebb:
    MOV dword ptr [EBP + -0x20],ECX
script_0071bebe:
    MOV dword ptr [EBP + -0x4],0x0
script_0071bec5:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_0071becc:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071becf:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071bed2:
    TEST EDX,EDX
script_0071bed4:
    JZ script_0071bedf
script_0071bed6:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071bed9:
    MOV EAX,dword ptr [ECX]
script_0071bedb:
    PUSH EDX
script_0071bedc:
    CALL dword ptr [EAX + 0x24]
script_0071bedf:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071bee2:
    MOV dword ptr FS:[0x0],ECX
script_0071bee9:
    MOV ESP,EBP
script_0071beeb:
    POP EBP
script_0071beec:
    RET
