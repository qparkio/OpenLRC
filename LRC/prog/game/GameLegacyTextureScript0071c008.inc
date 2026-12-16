//Native 0071c008 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071c008:
    MOV EAX,ECX
script_0071c00a:
    MOV EDX,dword ptr [ESP + 0x4]
script_0071c00e:
    MOV dword ptr [EAX],offset scriptInputMethods
script_0071c014:
    MOV dword ptr [EAX + 0x4],EDX
script_0071c017:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071c01d:
    XOR EDX,EDX
script_0071c01f:
    MOV dword ptr [EAX + 0x10],EDX
script_0071c022:
    MOV dword ptr [EAX + 0xc],EDX
script_0071c025:
    MOV dword ptr [EAX + 0x8],EDX
script_0071c028:
    MOV dword ptr [EAX + 0x14],ECX
script_0071c02b:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071c031:
    MOV dword ptr [EAX + 0x20],EDX
script_0071c034:
    MOV dword ptr [EAX + 0x1c],EDX
script_0071c037:
    MOV dword ptr [EAX + 0x18],EDX
script_0071c03a:
    MOV dword ptr [EAX + 0x24],ECX
script_0071c03d:
    MOV dword ptr [EAX + 0x28],0xffffffff
script_0071c044:
    MOV dword ptr [EAX + 0x2c],EDX
script_0071c047:
    MOV byte ptr [EAX + 0x30],DL
script_0071c04a:
    MOV byte ptr [EAX + 0x31],DL
script_0071c04d:
    RET 0x4
