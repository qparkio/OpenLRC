//Native 0071bbb8 from output/garage_animation_script_and_ground_distance; complete source body and original ownership.
script_0071bbb8:
    PUSH EBP
script_0071bbb9:
    MOV EBP,ESP
script_0071bbbb:
    PUSH -0x1
script_0071bbbd:
    PUSH offset lrcTextureScriptHandler0071bbb8
script_0071bbc2:
    MOV EAX,FS:[0x0]
script_0071bbc8:
    PUSH EAX
script_0071bbc9:
    MOV dword ptr FS:[0x0],ESP
script_0071bbd0:
    SUB ESP,0x18
script_0071bbd3:
    MOV dword ptr [EBP + -0x10],ESP
script_0071bbd6:
    MOV dword ptr [EBP + -0x20],EDI
script_0071bbd9:
    MOV dword ptr [EBP + -0x1c],ESI
script_0071bbdc:
    MOV dword ptr [EBP + -0x18],EBX
script_0071bbdf:
    MOV dword ptr [EBP + -0x24],ECX
script_0071bbe2:
    MOV dword ptr [ECX],offset scriptInputMethods
script_0071bbe8:
    MOV dword ptr [EBP + -0x4],0x0
script_0071bbef:
    MOV dword ptr [EBP + -0x4],0x1
script_0071bbf6:
    MOV dword ptr [EBP + -0x4],0x0
script_0071bbfd:
    MOV ECX,dword ptr [EBP + -0x24]
script_0071bc00:
    LEA EAX,[ECX + 0x18]
script_0071bc03:
    MOV EDX,dword ptr [ECX + 0x20]
script_0071bc06:
    TEST EDX,EDX
script_0071bc08:
    JZ script_0071bc16
script_0071bc0a:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071bc0d:
    MOV EAX,dword ptr [ECX]
script_0071bc0f:
    PUSH EDX
script_0071bc10:
    CALL dword ptr [EAX + 0x24]
script_0071bc13:
    MOV ECX,dword ptr [EBP + -0x24]
script_0071bc16:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_0071bc1d:
    LEA EAX,[ECX + 0x8]
script_0071bc20:
    XOR EDI,EDI
script_0071bc22:
    CMP dword ptr [ECX + 0xc],0x0
script_0071bc26:
    MOV dword ptr [EBP + -0x14],EAX
script_0071bc29:
    JLE script_0071bc6b
script_0071bc2b:
    LEA EAX,[EDI + EDI*0x1]
script_0071bc2e:
    ADD EAX,EAX
script_0071bc30:
    LEA ESI,[EAX + EAX*0x1]
script_0071bc33:
    ADD ESI,EAX
script_0071bc35:
    MOV EDX,dword ptr [EBP + -0x14]
script_0071bc38:
    MOV EBX,dword ptr [EDX + 0x8]
script_0071bc3b:
    MOV EDX,dword ptr [ESI + EBX*0x1]
script_0071bc3e:
    TEST EDX,EDX
script_0071bc40:
    JZ script_0071bc4e
script_0071bc42:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071bc48:
    MOV EAX,dword ptr [ECX]
script_0071bc4a:
    PUSH EDX
script_0071bc4b:
    CALL dword ptr [EAX + 0x24]
script_0071bc4e:
    MOV EAX,dword ptr [ESI + EBX*0x1 + 0x4]
script_0071bc52:
    TEST EAX,EAX
script_0071bc54:
    JZ script_0071bc62
script_0071bc56:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071bc5c:
    MOV EDX,dword ptr [ECX]
script_0071bc5e:
    PUSH EAX
script_0071bc5f:
    CALL dword ptr [EDX + 0x24]
script_0071bc62:
    INC EDI
script_0071bc63:
    MOV EAX,dword ptr [EBP + -0x14]
script_0071bc66:
    CMP EDI,dword ptr [EAX + 0x4]
script_0071bc69:
    JL script_0071bc2b
script_0071bc6b:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071bc6e:
    TEST EDX,EDX
script_0071bc70:
    JZ script_0071bc7b
script_0071bc72:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071bc75:
    MOV EBX,dword ptr [ECX]
script_0071bc77:
    PUSH EDX
script_0071bc78:
    CALL dword ptr [EBX + 0x24]
script_0071bc7b:
    MOV EDI,dword ptr [EBP + -0x20]
script_0071bc7e:
    MOV ESI,dword ptr [EBP + -0x1c]
script_0071bc81:
    MOV EBX,dword ptr [EBP + -0x18]
script_0071bc84:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071bc87:
    MOV dword ptr FS:[0x0],ECX
script_0071bc8e:
    MOV ESP,EBP
script_0071bc90:
    POP EBP
script_0071bc91:
    RET
