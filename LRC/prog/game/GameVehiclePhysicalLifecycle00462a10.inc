//Native 00462a10: complete source from output/garage_mode_and_effect_tails.
physicalLife_00462a10:
    PUSH EBP
physicalLife_00462a11:
    MOV EBP,ESP
physicalLife_00462a13:
    PUSH -0x1
physicalLife_00462a15:
    PUSH offset lrcPhysicalLifetimeHandler00462a10
physicalLife_00462a1a:
    MOV EAX,FS:[0x0]
physicalLife_00462a20:
    PUSH EAX
physicalLife_00462a21:
    MOV dword ptr FS:[0x0],ESP
physicalLife_00462a28:
    SUB ESP,0x14
physicalLife_00462a2b:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_00462a2e:
    MOV dword ptr [EBP + -0x1c],EDI
physicalLife_00462a31:
    MOV dword ptr [EBP + -0x18],ESI
physicalLife_00462a34:
    MOV dword ptr [EBP + -0x14],EBX
physicalLife_00462a37:
    MOV dword ptr [EBP + -0x20],ECX
physicalLife_00462a3a:
    PUSH EDX
    MOV EDX,dword ptr [physicalLifetimeTable009c6b88]
    MOV dword ptr [ECX],EDX
    POP EDX
physicalLife_00462a40:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_00462a47:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_00462a4e:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_00462a55:
    MOV dword ptr [EBP + -0x4],0x3
physicalLife_00462a5c:
    MOV ECX,dword ptr [EBP + -0x20]
physicalLife_00462a5f:
    CALL physicalLifetimeTrash
physicalLife_00462a64:
    MOV ECX,dword ptr [EBP + -0x20]
physicalLife_00462a67:
    CALL physicalLifetimeParticles
physicalLife_00462a6c:
    XOR EBX,EBX
physicalLife_00462a6e:
    MOV EAX,dword ptr [EBP + -0x20]
physicalLife_00462a71:
    LEA ESI,[EAX + 0x10]
physicalLife_00462a74:
    MOV EDI,dword ptr [ESI + 0x4]
physicalLife_00462a77:
    TEST EDI,EDI
physicalLife_00462a79:
    JLE physicalLife_00462a99
physicalLife_00462a7b:
    MOV EDX,dword ptr [ESI + 0x8]
physicalLife_00462a7e:
    MOV ECX,dword ptr [EDX + EBX*0x4]
physicalLife_00462a81:
    TEST ECX,ECX
physicalLife_00462a83:
    JZ physicalLife_00462a94
physicalLife_00462a85:
    MOV EAX,dword ptr [ECX]
physicalLife_00462a87:
    PUSH 0x1
physicalLife_00462a89:
    CALL dword ptr [EAX]
physicalLife_00462a8b:
    MOV EAX,dword ptr [EBP + -0x20]
physicalLife_00462a8e:
    LEA ESI,[EAX + 0x10]
physicalLife_00462a91:
    MOV EDI,dword ptr [ESI + 0x4]
physicalLife_00462a94:
    INC EBX
physicalLife_00462a95:
    CMP EBX,EDI
physicalLife_00462a97:
    JL physicalLife_00462a7b
physicalLife_00462a99:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_00462aa0:
    LEA EDX,[EAX + 0x98]
physicalLife_00462aa6:
    MOV EBX,dword ptr [EAX + 0xa0]
physicalLife_00462aac:
    TEST EBX,EBX
physicalLife_00462aae:
    JZ physicalLife_00462abc
physicalLife_00462ab0:
    MOV ECX,dword ptr [EDX + 0xc]
physicalLife_00462ab3:
    MOV EAX,dword ptr [ECX]
physicalLife_00462ab5:
    PUSH EBX
physicalLife_00462ab6:
    CALL dword ptr [EAX + 0x24]
physicalLife_00462ab9:
    MOV EAX,dword ptr [EBP + -0x20]
physicalLife_00462abc:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_00462ac3:
    LEA EDX,[EAX + 0x48]
physicalLife_00462ac6:
    MOV EBX,dword ptr [EAX + 0x50]
physicalLife_00462ac9:
    TEST EBX,EBX
physicalLife_00462acb:
    JZ physicalLife_00462ad9
physicalLife_00462acd:
    MOV ECX,dword ptr [EDX + 0xc]
physicalLife_00462ad0:
    MOV EAX,dword ptr [ECX]
physicalLife_00462ad2:
    PUSH EBX
physicalLife_00462ad3:
    CALL dword ptr [EAX + 0x24]
physicalLife_00462ad6:
    MOV EAX,dword ptr [EBP + -0x20]
physicalLife_00462ad9:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_00462ae0:
    LEA ESI,[EAX + 0x38]
physicalLife_00462ae3:
    XOR ECX,ECX
physicalLife_00462ae5:
    MOV EBX,dword ptr [EAX + 0x3c]
physicalLife_00462ae8:
    TEST EBX,EBX
physicalLife_00462aea:
    JLE physicalLife_00462b00
physicalLife_00462aec:
    CMP EBX,0x6
physicalLife_00462aef:
    JL physicalLife_00462afb
physicalLife_00462af1:
    LEA EDX,[EBX + -0x6]
physicalLife_00462af4:
    ADD ECX,0x5
physicalLife_00462af7:
    CMP ECX,EDX
physicalLife_00462af9:
    JLE physicalLife_00462af4
physicalLife_00462afb:
    INC ECX
physicalLife_00462afc:
    CMP ECX,EBX
physicalLife_00462afe:
    JL physicalLife_00462afb
physicalLife_00462b00:
    MOV EDX,dword ptr [ESI + 0x8]
physicalLife_00462b03:
    TEST EDX,EDX
physicalLife_00462b05:
    JZ physicalLife_00462b13
physicalLife_00462b07:
    MOV ECX,dword ptr [ESI + 0xc]
physicalLife_00462b0a:
    MOV EAX,dword ptr [ECX]
physicalLife_00462b0c:
    PUSH EDX
physicalLife_00462b0d:
    CALL dword ptr [EAX + 0x24]
physicalLife_00462b10:
    MOV EAX,dword ptr [EBP + -0x20]
physicalLife_00462b13:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_00462b1a:
    LEA EDX,[EAX + 0x10]
physicalLife_00462b1d:
    MOV EAX,dword ptr [EAX + 0x18]
physicalLife_00462b20:
    TEST EAX,EAX
physicalLife_00462b22:
    JZ physicalLife_00462b2d
physicalLife_00462b24:
    MOV ECX,dword ptr [EDX + 0xc]
physicalLife_00462b27:
    MOV EDX,dword ptr [ECX]
physicalLife_00462b29:
    PUSH EAX
physicalLife_00462b2a:
    CALL dword ptr [EDX + 0x24]
physicalLife_00462b2d:
    MOV EDI,dword ptr [EBP + -0x1c]
physicalLife_00462b30:
    MOV ESI,dword ptr [EBP + -0x18]
physicalLife_00462b33:
    MOV EBX,dword ptr [EBP + -0x14]
physicalLife_00462b36:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_00462b39:
    MOV dword ptr FS:[0x0],ECX
physicalLife_00462b40:
    MOV ESP,EBP
physicalLife_00462b42:
    POP EBP
physicalLife_00462b43:
    RET
