//Native 0071bf58 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071bf58:
    PUSH EBP
script_0071bf59:
    MOV EBP,ESP
script_0071bf5b:
    PUSH -0x1
script_0071bf5d:
    PUSH offset lrcTextureScriptHandler0071bf58
script_0071bf62:
    MOV EAX,FS:[0x0]
script_0071bf68:
    PUSH EAX
script_0071bf69:
    MOV dword ptr FS:[0x0],ESP
script_0071bf70:
    SUB ESP,0x28
script_0071bf73:
    MOV dword ptr [EBP + -0x10],ESP
script_0071bf76:
    MOV dword ptr [EBP + -0x1c],EDI
script_0071bf79:
    MOV dword ptr [EBP + -0x18],ESI
script_0071bf7c:
    MOV dword ptr [EBP + -0x14],EBX
script_0071bf7f:
    MOV dword ptr [EBP + -0x20],ECX
script_0071bf82:
    MOV dword ptr [ECX],offset scriptBaseMethods
script_0071bf88:
    MOV dword ptr [EBP + -0x4],0x0
script_0071bf8f:
    MOV dword ptr [EBP + -0x4],0x1
script_0071bf96:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071bf99:
    ADD EAX,0x24
script_0071bf9c:
    MOV dword ptr [EBP + -0x24],EAX
script_0071bf9f:
    MOV dword ptr [EBP + -0x4],0x2
script_0071bfa6:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071bfa9:
    MOV dword ptr [EBP + -0x34],EAX
script_0071bfac:
    MOV dword ptr [EBP + -0x4],0x3
script_0071bfb3:
    MOV dword ptr [EBP + -0x4],0x0
script_0071bfba:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071bfbd:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071bfc0:
    TEST EDX,EDX
script_0071bfc2:
    JZ script_0071bfcd
script_0071bfc4:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071bfc7:
    MOV EAX,dword ptr [ECX]
script_0071bfc9:
    PUSH EDX
script_0071bfca:
    CALL dword ptr [EAX + 0x24]
script_0071bfcd:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071bfd0:
    ADD EAX,0x10
script_0071bfd3:
    MOV dword ptr [EBP + -0x2c],EAX
script_0071bfd6:
    MOV dword ptr [EBP + -0x4],0x4
script_0071bfdd:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_0071bfe4:
    MOV EAX,dword ptr [EBP + -0x2c]
script_0071bfe7:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071bfea:
    TEST EDX,EDX
script_0071bfec:
    JZ script_0071bff7
script_0071bfee:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071bff1:
    MOV EAX,dword ptr [ECX]
script_0071bff3:
    PUSH EDX
script_0071bff4:
    CALL dword ptr [EAX + 0x24]
script_0071bff7:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071bffa:
    MOV dword ptr FS:[0x0],ECX
script_0071c001:
    MOV ESP,EBP
script_0071c003:
    POP EBP
script_0071c004:
    RET
