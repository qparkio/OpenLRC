//Native 0071c1e4 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071c1e4:
    PUSH EBP
script_0071c1e5:
    MOV EBP,ECX
script_0071c1e7:
    MOV EDX,dword ptr [EBP + 0x4]
script_0071c1ea:
    TEST EDX,EDX
script_0071c1ec:
    JZ script_0071c202
script_0071c1ee:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071c1f4:
    MOV EAX,dword ptr [ECX]
script_0071c1f6:
    PUSH EDX
script_0071c1f7:
    CALL dword ptr [EAX + 0x24]
script_0071c1fa:
    XOR EAX,EAX
script_0071c1fc:
    MOV dword ptr [EBP + 0x4],EAX
script_0071c1ff:
    MOV dword ptr [EBP + 0x8],EAX
script_0071c202:
    POP EBP
script_0071c203:
    RET
