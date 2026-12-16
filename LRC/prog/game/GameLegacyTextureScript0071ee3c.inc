//Native 0071ee3c from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071ee3c:
    PUSH EDI
script_0071ee3d:
    PUSH ESI
script_0071ee3e:
    PUSH EBX
script_0071ee3f:
    MOV ESI,ECX
script_0071ee41:
    MOV EDX,dword ptr [ESI + 0x14]
script_0071ee44:
    TEST EDX,EDX
script_0071ee46:
    JLE script_0071ee7e
script_0071ee48:
    MOV EAX,dword ptr [ESI + 0x18]
script_0071ee4b:
    MOVZX EBX,byte ptr [EAX]
script_0071ee4e:
    LEA ECX,[EDX + -0x1]
script_0071ee51:
    LEA EDI,[EDX + -0x1]
script_0071ee54:
    TEST EDI,EDI
script_0071ee56:
    JLE script_0071ee6b
script_0071ee58:
    LEA EDI,[EAX + 0x1]
script_0071ee5b:
    DEC EDX
script_0071ee5c:
    PUSH EDX
script_0071ee5d:
    PUSH EDI
script_0071ee5e:
    PUSH EAX
script_0071ee5f:
    CALL scriptCopyBytes
script_0071ee64:
    ADD ESP,0xc
script_0071ee67:
    MOV ECX,dword ptr [ESI + 0x14]
script_0071ee6a:
    DEC ECX
script_0071ee6b:
    MOV dword ptr [ESI + 0x14],ECX
script_0071ee6e:
    MOV EAX,dword ptr [ESI]
script_0071ee70:
    MOV ECX,ESI
script_0071ee72:
    PUSH EBX
script_0071ee73:
    CALL dword ptr [EAX + 0x54]
script_0071ee76:
    MOV EAX,EBX
script_0071ee78:
    POP EBX
script_0071ee79:
    POP ESI
script_0071ee7a:
    POP EDI
script_0071ee7b:
    RET 0x4
script_0071ee7e:
    MOVZX EAX,byte ptr [ESI + 0x20]
script_0071ee82:
    TEST EAX,EAX
script_0071ee84:
    JZ script_0071ee95
script_0071ee86:
    MOV EDX,dword ptr [ESP + 0x10]
script_0071ee8a:
    XOR EAX,EAX
script_0071ee8c:
    MOV byte ptr [EDX],0x1
script_0071ee8f:
    POP EBX
script_0071ee90:
    POP ESI
script_0071ee91:
    POP EDI
script_0071ee92:
    RET 0x4
script_0071ee95:
    MOV ECX,dword ptr [ESI + 0xc]
script_0071ee98:
    MOV EAX,dword ptr [ECX]
script_0071ee9a:
    CALL dword ptr [EAX + 0x4]
script_0071ee9d:
    MOV EBX,EAX
script_0071ee9f:
    MOV ECX,dword ptr [ESI + 0xc]
script_0071eea2:
    MOV EDX,dword ptr [ECX]
script_0071eea4:
    CALL dword ptr [EDX]
script_0071eea6:
    MOVZX EAX,AL
script_0071eea9:
    TEST EAX,EAX
script_0071eeab:
    JZ script_0071eec3
script_0071eead:
    MOV EDX,0x1
script_0071eeb2:
    MOV ECX,dword ptr [ESP + 0x10]
script_0071eeb6:
    XOR EAX,EAX
script_0071eeb8:
    MOV byte ptr [ESI + 0x20],DL
script_0071eebb:
    MOV byte ptr [ECX],DL
script_0071eebd:
    POP EBX
script_0071eebe:
    POP ESI
script_0071eebf:
    POP EDI
script_0071eec0:
    RET 0x4
script_0071eec3:
    MOV EDX,dword ptr [ESI]
script_0071eec5:
    MOV ECX,ESI
script_0071eec7:
    PUSH EBX
script_0071eec8:
    CALL dword ptr [EDX + 0x54]
script_0071eecb:
    MOV EAX,EBX
script_0071eecd:
    POP EBX
script_0071eece:
    POP ESI
script_0071eecf:
    POP EDI
script_0071eed0:
    RET 0x4
