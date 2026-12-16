//Native 0071bef0 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071bef0:
    PUSH EBP
script_0071bef1:
    MOV EBP,ESP
script_0071bef3:
    PUSH -0x1
script_0071bef5:
    PUSH offset lrcTextureScriptHandler0071bef0
script_0071befa:
    MOV EAX,FS:[0x0]
script_0071bf00:
    PUSH EAX
script_0071bf01:
    MOV dword ptr FS:[0x0],ESP
script_0071bf08:
    SUB ESP,0x18
script_0071bf0b:
    MOV dword ptr [EBP + -0x10],ESP
script_0071bf0e:
    MOV dword ptr [EBP + -0x1c],EDI
script_0071bf11:
    MOV dword ptr [EBP + -0x18],ESI
script_0071bf14:
    MOV dword ptr [EBP + -0x14],EBX
script_0071bf17:
    MOV dword ptr [EBP + -0x20],ECX
script_0071bf1a:
    MOV dword ptr [EBP + -0x4],0x0
script_0071bf21:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071bf24:
    MOV dword ptr [EBP + -0x24],EAX
script_0071bf27:
    MOV dword ptr [EBP + -0x4],0x1
script_0071bf2e:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_0071bf35:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071bf38:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071bf3b:
    TEST EDX,EDX
script_0071bf3d:
    JZ script_0071bf48
script_0071bf3f:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071bf42:
    MOV EAX,dword ptr [ECX]
script_0071bf44:
    PUSH EDX
script_0071bf45:
    CALL dword ptr [EAX + 0x24]
script_0071bf48:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071bf4b:
    MOV dword ptr FS:[0x0],ECX
script_0071bf52:
    MOV ESP,EBP
script_0071bf54:
    POP EBP
script_0071bf55:
    RET
