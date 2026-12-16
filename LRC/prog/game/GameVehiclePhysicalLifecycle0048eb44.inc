//Native 0048eb44: complete source from output/garage_physical_lifecycle_tables.
physicalLife_0048eb44:
    PUSH EBP
physicalLife_0048eb45:
    MOV EBP,ESP
physicalLife_0048eb47:
    PUSH -0x1
physicalLife_0048eb49:
    PUSH offset lrcPhysicalLifetimeHandler0048eb44
physicalLife_0048eb4e:
    MOV EAX,FS:[0x0]
physicalLife_0048eb54:
    PUSH EAX
physicalLife_0048eb55:
    MOV dword ptr FS:[0x0],ESP
physicalLife_0048eb5c:
    SUB ESP,0x28
physicalLife_0048eb5f:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_0048eb62:
    MOV dword ptr [EBP + -0x24],EDI
physicalLife_0048eb65:
    MOV dword ptr [EBP + -0x20],ESI
physicalLife_0048eb68:
    MOV dword ptr [EBP + -0x1c],EBX
physicalLife_0048eb6b:
    MOV dword ptr [EBP + -0x28],ECX
physicalLife_0048eb6e:
    PUSH EDX
    MOV EDX,dword ptr [physicalLifetimeTable009c9460]
    MOV dword ptr [ECX],EDX
    POP EDX
physicalLife_0048eb74:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_0048eb7b:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_0048eb82:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_0048eb89:
    MOV dword ptr [EBP + -0x4],0x3
physicalLife_0048eb90:
    MOV dword ptr [EBP + -0x4],0x4
physicalLife_0048eb97:
    MOV dword ptr [EBP + -0x4],0x5
physicalLife_0048eb9e:
    MOV dword ptr [EBP + -0x4],0x6
physicalLife_0048eba5:
    MOV dword ptr [EBP + -0x4],0x7
physicalLife_0048ebac:
    MOV dword ptr [EBP + -0x4],0x8
physicalLife_0048ebb3:
    MOV dword ptr [EBP + -0x4],0x9
physicalLife_0048ebba:
    MOV dword ptr [EBP + -0x4],0xa
physicalLife_0048ebc1:
    MOV dword ptr [EBP + -0x4],0xb
physicalLife_0048ebc8:
    XOR ESI,ESI
physicalLife_0048ebca:
    MOV EDI,dword ptr [EBP + -0x28]
physicalLife_0048ebcd:
    LEA EDX,[EDI + 0x4b4]
physicalLife_0048ebd3:
    CMP dword ptr [EDX + 0x4],0x0
physicalLife_0048ebd7:
    JLE physicalLife_0048ec46
physicalLife_0048ebd9:
    LEA EAX,[ESI + ESI*0x4]
physicalLife_0048ebdc:
    ADD EAX,EAX
physicalLife_0048ebde:
    ADD EAX,EAX
physicalLife_0048ebe0:
    LEA EBX,[EAX + EAX*0x1]
physicalLife_0048ebe3:
    ADD EBX,EBX
physicalLife_0048ebe5:
    ADD EBX,EBX
physicalLife_0048ebe7:
    ADD EBX,EBX
physicalLife_0048ebe9:
    SUB EBX,EAX
physicalLife_0048ebeb:
    MOV EDX,dword ptr [EDX + 0x8]
physicalLife_0048ebee:
    MOV ECX,dword ptr [EBX + EDX*0x1 + 0x124]
physicalLife_0048ebf5:
    CALL ReleasePhysicalWheelEffect
physicalLife_0048ebfa:
    MOV EDI,dword ptr [EBP + -0x28]
physicalLife_0048ebfd:
    LEA EDX,[EDI + 0x4b4]
physicalLife_0048ec03:
    MOV EAX,dword ptr [EDX + 0x8]
physicalLife_0048ec06:
    LEA ECX,[EBX + EAX*0x1]
physicalLife_0048ec09:
    CMP dword ptr [ECX + 0x128],0x0
physicalLife_0048ec10:
    JZ physicalLife_0048ec40
physicalLife_0048ec12:
    MOV ECX,dword ptr [ECX + 0x128]
physicalLife_0048ec18:
    TEST ECX,ECX
physicalLife_0048ec1a:
    JZ physicalLife_0048ec2c
physicalLife_0048ec1c:
    MOV EAX,dword ptr [ECX]
physicalLife_0048ec1e:
    PUSH 0x1
physicalLife_0048ec20:
    CALL dword ptr [EAX + 0x20]
physicalLife_0048ec23:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048ec26:
    MOV EAX,dword ptr [EAX + 0x4bc]
physicalLife_0048ec2c:
    MOV dword ptr [EBX + EAX*0x1 + 0x128],0x0
physicalLife_0048ec37:
    MOV EDI,dword ptr [EBP + -0x28]
physicalLife_0048ec3a:
    LEA EDX,[EDI + 0x4b4]
physicalLife_0048ec40:
    INC ESI
physicalLife_0048ec41:
    CMP ESI,dword ptr [EDX + 0x4]
physicalLife_0048ec44:
    JL physicalLife_0048ebd9
physicalLife_0048ec46:
    MOV ECX,dword ptr [EDI + 0x450]
physicalLife_0048ec4c:
    TEST ECX,ECX
physicalLife_0048ec4e:
    JZ physicalLife_0048ec65
physicalLife_0048ec50:
    JZ physicalLife_0048ec5b
physicalLife_0048ec52:
    MOV EAX,dword ptr [ECX]
physicalLife_0048ec54:
    PUSH 0x1
physicalLife_0048ec56:
    CALL dword ptr [EAX]
physicalLife_0048ec58:
    MOV EDI,dword ptr [EBP + -0x28]
physicalLife_0048ec5b:
    MOV dword ptr [EDI + 0x450],0x0
physicalLife_0048ec65:
    MOV ECX,dword ptr [EDI + 0x454]
physicalLife_0048ec6b:
    TEST ECX,ECX
physicalLife_0048ec6d:
    JZ physicalLife_0048ec84
physicalLife_0048ec6f:
    JZ physicalLife_0048ec7a
physicalLife_0048ec71:
    MOV EAX,dword ptr [ECX]
physicalLife_0048ec73:
    PUSH 0x1
physicalLife_0048ec75:
    CALL dword ptr [EAX]
physicalLife_0048ec77:
    MOV EDI,dword ptr [EBP + -0x28]
physicalLife_0048ec7a:
    MOV dword ptr [EDI + 0x454],0x0
physicalLife_0048ec84:
    MOV ECX,dword ptr [EDI + 0x458]
physicalLife_0048ec8a:
    TEST ECX,ECX
physicalLife_0048ec8c:
    JZ physicalLife_0048eca3
physicalLife_0048ec8e:
    JZ physicalLife_0048ec99
physicalLife_0048ec90:
    MOV EAX,dword ptr [ECX]
physicalLife_0048ec92:
    PUSH 0x1
physicalLife_0048ec94:
    CALL dword ptr [EAX]
physicalLife_0048ec96:
    MOV EDI,dword ptr [EBP + -0x28]
physicalLife_0048ec99:
    MOV dword ptr [EDI + 0x458],0x0
physicalLife_0048eca3:
    MOV ECX,dword ptr [EDI + 0x45c]
physicalLife_0048eca9:
    TEST ECX,ECX
physicalLife_0048ecab:
    JZ physicalLife_0048ecc2
physicalLife_0048ecad:
    JZ physicalLife_0048ecb8
physicalLife_0048ecaf:
    MOV EAX,dword ptr [ECX]
physicalLife_0048ecb1:
    PUSH 0x1
physicalLife_0048ecb3:
    CALL dword ptr [EAX]
physicalLife_0048ecb5:
    MOV EDI,dword ptr [EBP + -0x28]
physicalLife_0048ecb8:
    MOV dword ptr [EDI + 0x45c],0x0
physicalLife_0048ecc2:
    MOV ECX,dword ptr [EDI + 0x460]
physicalLife_0048ecc8:
    TEST ECX,ECX
physicalLife_0048ecca:
    JZ physicalLife_0048ecde
physicalLife_0048eccc:
    MOV EAX,dword ptr [ECX]
physicalLife_0048ecce:
    CALL dword ptr [EAX + 0x4]
physicalLife_0048ecd1:
    MOV EDI,dword ptr [EBP + -0x28]
physicalLife_0048ecd4:
    MOV dword ptr [EDI + 0x460],0x0
physicalLife_0048ecde:
    MOV ECX,dword ptr [EDI + 0x464]
physicalLife_0048ece4:
    TEST ECX,ECX
physicalLife_0048ece6:
    JZ physicalLife_0048ecfa
physicalLife_0048ece8:
    MOV EAX,dword ptr [ECX]
physicalLife_0048ecea:
    CALL dword ptr [EAX + 0x4]
physicalLife_0048eced:
    MOV EDI,dword ptr [EBP + -0x28]
physicalLife_0048ecf0:
    MOV dword ptr [EDI + 0x464],0x0
physicalLife_0048ecfa:
    XOR EBX,EBX
physicalLife_0048ecfc:
    LEA EAX,[EDI + 0x48c]
physicalLife_0048ed02:
    CMP dword ptr [EAX + 0x4],0x0
physicalLife_0048ed06:
    JLE physicalLife_0048ed22
physicalLife_0048ed08:
    MOV EAX,dword ptr [EAX + 0x8]
physicalLife_0048ed0b:
    MOV ECX,dword ptr [EAX + EBX*0x4]
physicalLife_0048ed0e:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048ed13:
    INC EBX
physicalLife_0048ed14:
    MOV EDI,dword ptr [EBP + -0x28]
physicalLife_0048ed17:
    LEA EAX,[EDI + 0x48c]
physicalLife_0048ed1d:
    CMP EBX,dword ptr [EAX + 0x4]
physicalLife_0048ed20:
    JL physicalLife_0048ed08
physicalLife_0048ed22:
    MOV dword ptr [EBP + -0x4],0xa
physicalLife_0048ed29:
    LEA EAX,[EDI + 0x4e8]
physicalLife_0048ed2f:
    MOV EDX,dword ptr [EDI + 0x4f0]
physicalLife_0048ed35:
    TEST EDX,EDX
physicalLife_0048ed37:
    JZ physicalLife_0048ed45
physicalLife_0048ed39:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0048ed3c:
    MOV EAX,dword ptr [ECX]
physicalLife_0048ed3e:
    PUSH EDX
physicalLife_0048ed3f:
    CALL dword ptr [EAX + 0x24]
physicalLife_0048ed42:
    MOV EDI,dword ptr [EBP + -0x28]
physicalLife_0048ed45:
    MOV dword ptr [EBP + -0x4],0x9
physicalLife_0048ed4c:
    LEA EAX,[EDI + 0x4b4]
physicalLife_0048ed52:
    XOR EDX,EDX
physicalLife_0048ed54:
    CMP dword ptr [EDI + 0x4b8],0x0
physicalLife_0048ed5b:
    MOV dword ptr [EBP + -0x18],EAX
physicalLife_0048ed5e:
    MOV dword ptr [EBP + -0x14],EDX
physicalLife_0048ed61:
    JLE physicalLife_0048edc1
physicalLife_0048ed63:
    MOV EAX,dword ptr [EBP + -0x14]
physicalLife_0048ed66:
    LEA EDX,[EAX + EAX*0x4]
physicalLife_0048ed69:
    ADD EDX,EDX
physicalLife_0048ed6b:
    ADD EDX,EDX
physicalLife_0048ed6d:
    LEA ESI,[EDX + EDX*0x1]
physicalLife_0048ed70:
    ADD ESI,ESI
physicalLife_0048ed72:
    ADD ESI,ESI
physicalLife_0048ed74:
    ADD ESI,ESI
physicalLife_0048ed76:
    SUB ESI,EDX
physicalLife_0048ed78:
    MOV ECX,dword ptr [EBP + -0x18]
physicalLife_0048ed7b:
    ADD ESI,dword ptr [ECX + 0x8]
physicalLife_0048ed7e:
    MOV dword ptr [EBP + -0x34],ESI
physicalLife_0048ed81:
    MOV dword ptr [EBP + -0x4],0xc
physicalLife_0048ed88:
    MOV EAX,dword ptr [EBP + -0x34]
physicalLife_0048ed8b:
    ADD EAX,0x4
physicalLife_0048ed8e:
    MOV dword ptr [EBP + -0x2c],EAX
physicalLife_0048ed91:
    MOV dword ptr [EBP + -0x4],0xd
physicalLife_0048ed98:
    MOV dword ptr [EBP + -0x4],0x9
physicalLife_0048ed9f:
    MOV EAX,dword ptr [EBP + -0x2c]
physicalLife_0048eda2:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_0048eda5:
    TEST EDX,EDX
physicalLife_0048eda7:
    JZ physicalLife_0048edb2
physicalLife_0048eda9:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0048edac:
    MOV EAX,dword ptr [ECX]
physicalLife_0048edae:
    PUSH EDX
physicalLife_0048edaf:
    CALL dword ptr [EAX + 0x24]
physicalLife_0048edb2:
    MOV EAX,dword ptr [EBP + -0x14]
physicalLife_0048edb5:
    INC EAX
physicalLife_0048edb6:
    MOV EDX,dword ptr [EBP + -0x18]
physicalLife_0048edb9:
    MOV dword ptr [EBP + -0x14],EAX
physicalLife_0048edbc:
    CMP EAX,dword ptr [EDX + 0x4]
physicalLife_0048edbf:
    JL physicalLife_0048ed63
physicalLife_0048edc1:
    MOV EAX,dword ptr [EBP + -0x18]
physicalLife_0048edc4:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_0048edc7:
    TEST EDX,EDX
physicalLife_0048edc9:
    JZ physicalLife_0048edd4
physicalLife_0048edcb:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0048edce:
    MOV EBX,dword ptr [ECX]
physicalLife_0048edd0:
    PUSH EDX
physicalLife_0048edd1:
    CALL dword ptr [EBX + 0x24]
physicalLife_0048edd4:
    MOV dword ptr [EBP + -0x4],0x8
physicalLife_0048eddb:
    MOV ECX,dword ptr [EBP + -0x28]
physicalLife_0048edde:
    LEA EAX,[ECX + 0x49c]
physicalLife_0048ede4:
    MOV EDX,dword ptr [ECX + 0x4a4]
physicalLife_0048edea:
    TEST EDX,EDX
physicalLife_0048edec:
    JZ physicalLife_0048edfa
physicalLife_0048edee:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0048edf1:
    MOV EAX,dword ptr [ECX]
physicalLife_0048edf3:
    PUSH EDX
physicalLife_0048edf4:
    CALL dword ptr [EAX + 0x24]
physicalLife_0048edf7:
    MOV ECX,dword ptr [EBP + -0x28]
physicalLife_0048edfa:
    MOV dword ptr [EBP + -0x4],0x7
physicalLife_0048ee01:
    LEA EAX,[ECX + 0x48c]
physicalLife_0048ee07:
    MOV EDX,dword ptr [ECX + 0x494]
physicalLife_0048ee0d:
    TEST EDX,EDX
physicalLife_0048ee0f:
    JZ physicalLife_0048ee1d
physicalLife_0048ee11:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0048ee14:
    MOV EAX,dword ptr [ECX]
physicalLife_0048ee16:
    PUSH EDX
physicalLife_0048ee17:
    CALL dword ptr [EAX + 0x24]
physicalLife_0048ee1a:
    MOV ECX,dword ptr [EBP + -0x28]
physicalLife_0048ee1d:
    MOV dword ptr [EBP + -0x4],0x6
physicalLife_0048ee24:
    ADD ECX,0x3e4
physicalLife_0048ee2a:
    PUSH offset physicalLifetimeNative004a221c
physicalLife_0048ee2f:
    PUSH 0x1
physicalLife_0048ee31:
    PUSH 0x6c
physicalLife_0048ee33:
    PUSH ECX
physicalLife_0048ee34:
    CALL DestroyPhysicalArray
physicalLife_0048ee39:
    MOV dword ptr [EBP + -0x4],0x5
physicalLife_0048ee40:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048ee43:
    LEA ESI,[EAX + 0x3d4]
physicalLife_0048ee49:
    XOR ECX,ECX
physicalLife_0048ee4b:
    MOV EBX,dword ptr [EAX + 0x3d8]
physicalLife_0048ee51:
    TEST EBX,EBX
physicalLife_0048ee53:
    JLE physicalLife_0048ee69
physicalLife_0048ee55:
    CMP EBX,0x6
physicalLife_0048ee58:
    JL physicalLife_0048ee64
physicalLife_0048ee5a:
    LEA EDX,[EBX + -0x6]
physicalLife_0048ee5d:
    ADD ECX,0x5
physicalLife_0048ee60:
    CMP ECX,EDX
physicalLife_0048ee62:
    JLE physicalLife_0048ee5d
physicalLife_0048ee64:
    INC ECX
physicalLife_0048ee65:
    CMP ECX,EBX
physicalLife_0048ee67:
    JL physicalLife_0048ee64
physicalLife_0048ee69:
    MOV EDX,dword ptr [ESI + 0x8]
physicalLife_0048ee6c:
    TEST EDX,EDX
physicalLife_0048ee6e:
    JZ physicalLife_0048ee7c
physicalLife_0048ee70:
    MOV ECX,dword ptr [ESI + 0xc]
physicalLife_0048ee73:
    MOV EAX,dword ptr [ECX]
physicalLife_0048ee75:
    PUSH EDX
physicalLife_0048ee76:
    CALL dword ptr [EAX + 0x24]
physicalLife_0048ee79:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_0048ee7c:
    MOV dword ptr [EBP + -0x4],0x4
physicalLife_0048ee83:
    LEA EDX,[EAX + 0x3c4]
physicalLife_0048ee89:
    XOR EBX,EBX
physicalLife_0048ee8b:
    CMP dword ptr [EAX + 0x3c8],0x0
physicalLife_0048ee92:
    MOV dword ptr [EBP + -0x18],EDX
physicalLife_0048ee95:
    JLE physicalLife_0048eec0
physicalLife_0048ee97:
    LEA EDI,[EBX + EBX*0x1]
physicalLife_0048ee9a:
    ADD EDI,EDI
physicalLife_0048ee9c:
    MOV EAX,dword ptr [EBP + -0x18]
physicalLife_0048ee9f:
    MOV ESI,dword ptr [EAX + 0x8]
physicalLife_0048eea2:
    MOV ECX,dword ptr [ESI + EDI*0x8 + 0xc]
physicalLife_0048eea6:
    TEST ECX,ECX
physicalLife_0048eea8:
    JZ physicalLife_0048eeaf
physicalLife_0048eeaa:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048eeaf:
    MOV dword ptr [ESI + EDI*0x8 + 0xc],0x0
physicalLife_0048eeb7:
    INC EBX
physicalLife_0048eeb8:
    MOV EAX,dword ptr [EBP + -0x18]
physicalLife_0048eebb:
    CMP EBX,dword ptr [EAX + 0x4]
physicalLife_0048eebe:
    JL physicalLife_0048ee97
physicalLife_0048eec0:
    MOV EAX,dword ptr [EBP + -0x18]
physicalLife_0048eec3:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_0048eec6:
    TEST EDX,EDX
physicalLife_0048eec8:
    JZ physicalLife_0048eed3
physicalLife_0048eeca:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_0048eecd:
    MOV EBX,dword ptr [ECX]
physicalLife_0048eecf:
    PUSH EDX
physicalLife_0048eed0:
    CALL dword ptr [EBX + 0x24]
physicalLife_0048eed3:
    MOV dword ptr [EBP + -0x4],0x3
physicalLife_0048eeda:
    MOV ECX,dword ptr [EBP + -0x28]
physicalLife_0048eedd:
    ADD ECX,0x3ac
physicalLife_0048eee3:
    CALL physicalLifetimeMaterialSelector
physicalLife_0048eee8:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_0048eeef:
    MOV ECX,dword ptr [EBP + -0x28]
physicalLife_0048eef2:
    ADD ECX,0x394
physicalLife_0048eef8:
    CALL physicalLifetimeMaterialSelector
physicalLife_0048eefd:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_0048ef04:
    MOV EBX,dword ptr [EBP + -0x28]
physicalLife_0048ef07:
    MOV ECX,dword ptr [EBX + 0x380]
physicalLife_0048ef0d:
    TEST ECX,ECX
physicalLife_0048ef0f:
    JZ physicalLife_0048ef16
physicalLife_0048ef11:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048ef16:
    MOV dword ptr [EBX + 0x380],0x0
physicalLife_0048ef20:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_0048ef27:
    MOV EBX,dword ptr [EBP + -0x28]
physicalLife_0048ef2a:
    MOV ECX,dword ptr [EBX + 0x334]
physicalLife_0048ef30:
    TEST ECX,ECX
physicalLife_0048ef32:
    JZ physicalLife_0048ef39
physicalLife_0048ef34:
    CALL physicalLifetimeReleaseMemory
physicalLife_0048ef39:
    MOV dword ptr [EBX + 0x334],0x0
physicalLife_0048ef43:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_0048ef4a:
    MOV ECX,dword ptr [EBP + -0x28]
physicalLife_0048ef4d:
    CALL physicalLifetimeNative00471ac8
physicalLife_0048ef52:
    MOV EDI,dword ptr [EBP + -0x24]
physicalLife_0048ef55:
    MOV ESI,dword ptr [EBP + -0x20]
physicalLife_0048ef58:
    MOV EBX,dword ptr [EBP + -0x1c]
physicalLife_0048ef5b:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_0048ef5e:
    MOV dword ptr FS:[0x0],ECX
physicalLife_0048ef65:
    MOV ESP,EBP
physicalLife_0048ef67:
    POP EBP
physicalLife_0048ef68:
    RET
