//Native 00471ac8: complete source from output/garage_physical_lifetime_dependencies.
physicalLife_00471ac8:
    PUSH EBP
physicalLife_00471ac9:
    MOV EBP,ESP
physicalLife_00471acb:
    PUSH -0x1
physicalLife_00471acd:
    PUSH offset lrcPhysicalLifetimeHandler00471ac8
physicalLife_00471ad2:
    MOV EAX,FS:[0x0]
physicalLife_00471ad8:
    PUSH EAX
physicalLife_00471ad9:
    MOV dword ptr FS:[0x0],ESP
physicalLife_00471ae0:
    SUB ESP,0x38
physicalLife_00471ae3:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_00471ae6:
    MOV dword ptr [EBP + -0x24],EDI
physicalLife_00471ae9:
    MOV dword ptr [EBP + -0x20],ESI
physicalLife_00471aec:
    MOV dword ptr [EBP + -0x1c],EBX
physicalLife_00471aef:
    MOV dword ptr [EBP + -0x28],ECX
physicalLife_00471af2:
    PUSH EDX
    MOV EDX,dword ptr [physicalLifetimeTable009c7d60]
    MOV dword ptr [ECX],EDX
    POP EDX
physicalLife_00471af8:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_00471aff:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_00471b06:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_00471b0d:
    MOV dword ptr [EBP + -0x4],0x3
physicalLife_00471b14:
    MOV dword ptr [EBP + -0x4],0x4
physicalLife_00471b1b:
    MOV dword ptr [EBP + -0x4],0x5
physicalLife_00471b22:
    MOV dword ptr [EBP + -0x4],0x6
physicalLife_00471b29:
    MOV dword ptr [EBP + -0x4],0x7
physicalLife_00471b30:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471b33:
    MOV ECX,dword ptr [EAX + 0x11c]
physicalLife_00471b39:
    TEST ECX,ECX
physicalLife_00471b3b:
    JZ physicalLife_00471b4f
physicalLife_00471b3d:
    MOV EAX,dword ptr [ECX]
physicalLife_00471b3f:
    CALL dword ptr [EAX + 0x4]
physicalLife_00471b42:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471b45:
    MOV dword ptr [EAX + 0x11c],0x0
physicalLife_00471b4f:
    MOV ECX,dword ptr [EAX + 0x234]
physicalLife_00471b55:
    TEST ECX,ECX
physicalLife_00471b57:
    JZ physicalLife_00471b6e
physicalLife_00471b59:
    JZ physicalLife_00471b64
physicalLife_00471b5b:
    MOV EAX,dword ptr [ECX]
physicalLife_00471b5d:
    PUSH 0x1
physicalLife_00471b5f:
    CALL dword ptr [EAX]
physicalLife_00471b61:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471b64:
    MOV dword ptr [EAX + 0x234],0x0
physicalLife_00471b6e:
    MOV ECX,dword ptr [EAX + 0x230]
physicalLife_00471b74:
    TEST ECX,ECX
physicalLife_00471b76:
    JZ physicalLife_00471b8e
physicalLife_00471b78:
    JZ physicalLife_00471b84
physicalLife_00471b7a:
    MOV EAX,dword ptr [ECX]
physicalLife_00471b7c:
    PUSH 0x1
physicalLife_00471b7e:
    CALL dword ptr [EAX + 0x20]
physicalLife_00471b81:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471b84:
    MOV dword ptr [EAX + 0x230],0x0
physicalLife_00471b8e:
    MOV ECX,dword ptr [EAX + 0xa4]
physicalLife_00471b94:
    TEST ECX,ECX
physicalLife_00471b96:
    JZ physicalLife_00471bad
physicalLife_00471b98:
    JZ physicalLife_00471ba3
physicalLife_00471b9a:
    MOV EAX,dword ptr [ECX]
physicalLife_00471b9c:
    PUSH 0x1
physicalLife_00471b9e:
    CALL dword ptr [EAX]
physicalLife_00471ba0:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471ba3:
    MOV dword ptr [EAX + 0xa4],0x0
physicalLife_00471bad:
    MOV ECX,dword ptr [EAX + 0xa8]
physicalLife_00471bb3:
    TEST ECX,ECX
physicalLife_00471bb5:
    JZ physicalLife_00471bcc
physicalLife_00471bb7:
    JZ physicalLife_00471bc2
physicalLife_00471bb9:
    MOV EAX,dword ptr [ECX]
physicalLife_00471bbb:
    PUSH 0x1
physicalLife_00471bbd:
    CALL dword ptr [EAX]
physicalLife_00471bbf:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471bc2:
    MOV dword ptr [EAX + 0xa8],0x0
physicalLife_00471bcc:
    MOV ECX,dword ptr [EAX + 0xac]
physicalLife_00471bd2:
    TEST ECX,ECX
physicalLife_00471bd4:
    JZ physicalLife_00471beb
physicalLife_00471bd6:
    JZ physicalLife_00471be1
physicalLife_00471bd8:
    MOV EAX,dword ptr [ECX]
physicalLife_00471bda:
    PUSH 0x1
physicalLife_00471bdc:
    CALL dword ptr [EAX]
physicalLife_00471bde:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471be1:
    MOV dword ptr [EAX + 0xac],0x0
physicalLife_00471beb:
    MOV ECX,dword ptr [EAX + 0xb0]
physicalLife_00471bf1:
    TEST ECX,ECX
physicalLife_00471bf3:
    JZ physicalLife_00471c0a
physicalLife_00471bf5:
    JZ physicalLife_00471c00
physicalLife_00471bf7:
    MOV EAX,dword ptr [ECX]
physicalLife_00471bf9:
    PUSH 0x1
physicalLife_00471bfb:
    CALL dword ptr [EAX]
physicalLife_00471bfd:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471c00:
    MOV dword ptr [EAX + 0xb0],0x0
physicalLife_00471c0a:
    MOV dword ptr [EBP + -0x4],0x6
physicalLife_00471c11:
    LEA EDX,[EAX + 0x1ec]
physicalLife_00471c17:
    XOR ECX,ECX
physicalLife_00471c19:
    CMP dword ptr [EAX + 0x1f0],0x0
physicalLife_00471c20:
    MOV dword ptr [EBP + -0x18],EDX
physicalLife_00471c23:
    MOV dword ptr [EBP + -0x14],ECX
physicalLife_00471c26:
    JLE physicalLife_00471d06
physicalLife_00471c2c:
    MOV EDX,dword ptr [EBP + -0x14]
physicalLife_00471c2f:
    LEA EAX,[EDX + EDX*0x1]
physicalLife_00471c32:
    ADD EAX,EAX
physicalLife_00471c34:
    SUB EAX,EDX
physicalLife_00471c36:
    LEA ECX,[EDX + EAX*0x4]
physicalLife_00471c39:
    LEA EDI,[EDX + ECX*0x4]
physicalLife_00471c3c:
    ADD EDI,EDI
physicalLife_00471c3e:
    ADD EDI,EDI
physicalLife_00471c40:
    ADD EDI,EDI
physicalLife_00471c42:
    MOV ESI,dword ptr [EBP + -0x18]
physicalLife_00471c45:
    ADD EDI,dword ptr [ESI + 0x8]
physicalLife_00471c48:
    MOV dword ptr [EBP + -0x2c],EDI
physicalLife_00471c4b:
    MOV dword ptr [EBP + -0x4],0x8
physicalLife_00471c52:
    MOV dword ptr [EBP + -0x4],0x9
physicalLife_00471c59:
    MOV dword ptr [EBP + -0x4],0xa
physicalLife_00471c60:
    MOV dword ptr [EBP + -0x4],0xb
physicalLife_00471c67:
    MOV dword ptr [EBP + -0x4],0xa
physicalLife_00471c6e:
    MOV EAX,dword ptr [EBP + -0x2c]
physicalLife_00471c71:
    LEA EDX,[EAX + 0x98]
physicalLife_00471c77:
    MOV EBX,dword ptr [EAX + 0xa0]
physicalLife_00471c7d:
    TEST EBX,EBX
physicalLife_00471c7f:
    JZ physicalLife_00471c8d
physicalLife_00471c81:
    MOV ECX,dword ptr [EDX + 0xc]
physicalLife_00471c84:
    MOV EAX,dword ptr [ECX]
physicalLife_00471c86:
    PUSH EBX
physicalLife_00471c87:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471c8a:
    MOV EAX,dword ptr [EBP + -0x2c]
physicalLife_00471c8d:
    MOV dword ptr [EBP + -0x4],0x9
physicalLife_00471c94:
    LEA EDX,[EAX + 0x88]
physicalLife_00471c9a:
    MOV EBX,dword ptr [EAX + 0x90]
physicalLife_00471ca0:
    TEST EBX,EBX
physicalLife_00471ca2:
    JZ physicalLife_00471cb0
physicalLife_00471ca4:
    MOV ECX,dword ptr [EDX + 0xc]
physicalLife_00471ca7:
    MOV EAX,dword ptr [ECX]
physicalLife_00471ca9:
    PUSH EBX
physicalLife_00471caa:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471cad:
    MOV EAX,dword ptr [EBP + -0x2c]
physicalLife_00471cb0:
    MOV dword ptr [EBP + -0x4],0x8
physicalLife_00471cb7:
    LEA EDX,[EAX + 0x78]
physicalLife_00471cba:
    MOV EBX,dword ptr [EAX + 0x80]
physicalLife_00471cc0:
    TEST EBX,EBX
physicalLife_00471cc2:
    JZ physicalLife_00471cd0
physicalLife_00471cc4:
    MOV ECX,dword ptr [EDX + 0xc]
physicalLife_00471cc7:
    MOV EAX,dword ptr [ECX]
physicalLife_00471cc9:
    PUSH EBX
physicalLife_00471cca:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471ccd:
    MOV EAX,dword ptr [EBP + -0x2c]
physicalLife_00471cd0:
    MOV dword ptr [EBP + -0x34],EAX
physicalLife_00471cd3:
    MOV dword ptr [EBP + -0x4],0xc
physicalLife_00471cda:
    MOV dword ptr [EBP + -0x4],0x6
physicalLife_00471ce1:
    MOV EAX,dword ptr [EBP + -0x34]
physicalLife_00471ce4:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_00471ce7:
    TEST EDX,EDX
physicalLife_00471ce9:
    JZ physicalLife_00471cf4
physicalLife_00471ceb:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_00471cee:
    MOV EAX,dword ptr [ECX]
physicalLife_00471cf0:
    PUSH EDX
physicalLife_00471cf1:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471cf4:
    MOV EAX,dword ptr [EBP + -0x14]
physicalLife_00471cf7:
    INC EAX
physicalLife_00471cf8:
    MOV EDX,ESI
physicalLife_00471cfa:
    MOV dword ptr [EBP + -0x14],EAX
physicalLife_00471cfd:
    CMP EAX,dword ptr [EDX + 0x4]
physicalLife_00471d00:
    JL physicalLife_00471c2c
physicalLife_00471d06:
    MOV EAX,EDX
physicalLife_00471d08:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_00471d0b:
    TEST EDX,EDX
physicalLife_00471d0d:
    JZ physicalLife_00471d18
physicalLife_00471d0f:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_00471d12:
    MOV EBX,dword ptr [ECX]
physicalLife_00471d14:
    PUSH EDX
physicalLife_00471d15:
    CALL dword ptr [EBX + 0x24]
physicalLife_00471d18:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471d1b:
    ADD EAX,0x1dc
physicalLife_00471d20:
    MOV dword ptr [EBP + -0x3c],EAX
physicalLife_00471d23:
    MOV dword ptr [EBP + -0x4],0xd
physicalLife_00471d2a:
    MOV dword ptr [EBP + -0x4],0x5
physicalLife_00471d31:
    MOV EAX,dword ptr [EBP + -0x3c]
physicalLife_00471d34:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_00471d37:
    TEST EDX,EDX
physicalLife_00471d39:
    JZ physicalLife_00471d44
physicalLife_00471d3b:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_00471d3e:
    MOV EAX,dword ptr [ECX]
physicalLife_00471d40:
    PUSH EDX
physicalLife_00471d41:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471d44:
    MOV dword ptr [EBP + -0x4],0x4
physicalLife_00471d4b:
    MOV ECX,dword ptr [EBP + -0x28]
physicalLife_00471d4e:
    LEA EAX,[ECX + 0x1cc]
physicalLife_00471d54:
    MOV EDX,dword ptr [ECX + 0x1d4]
physicalLife_00471d5a:
    TEST EDX,EDX
physicalLife_00471d5c:
    JZ physicalLife_00471d6a
physicalLife_00471d5e:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_00471d61:
    MOV EAX,dword ptr [ECX]
physicalLife_00471d63:
    PUSH EDX
physicalLife_00471d64:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471d67:
    MOV ECX,dword ptr [EBP + -0x28]
physicalLife_00471d6a:
    MOV dword ptr [EBP + -0x4],0x3
physicalLife_00471d71:
    LEA EAX,[ECX + 0x1bc]
physicalLife_00471d77:
    MOV EDX,dword ptr [ECX + 0x1c4]
physicalLife_00471d7d:
    TEST EDX,EDX
physicalLife_00471d7f:
    JZ physicalLife_00471d8d
physicalLife_00471d81:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_00471d84:
    MOV EAX,dword ptr [ECX]
physicalLife_00471d86:
    PUSH EDX
physicalLife_00471d87:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471d8a:
    MOV ECX,dword ptr [EBP + -0x28]
physicalLife_00471d8d:
    ADD ECX,0xf4
physicalLife_00471d93:
    MOV dword ptr [EBP + -0x44],ECX
physicalLife_00471d96:
    MOV dword ptr [EBP + -0x4],0xe
physicalLife_00471d9d:
    MOV dword ptr [EBP + -0x4],0x2
physicalLife_00471da4:
    MOV EAX,dword ptr [EBP + -0x44]
physicalLife_00471da7:
    MOV EDX,dword ptr [EAX + 0x8]
physicalLife_00471daa:
    TEST EDX,EDX
physicalLife_00471dac:
    JZ physicalLife_00471db7
physicalLife_00471dae:
    MOV ECX,dword ptr [EAX + 0xc]
physicalLife_00471db1:
    MOV EAX,dword ptr [ECX]
physicalLife_00471db3:
    PUSH EDX
physicalLife_00471db4:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471db7:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_00471dbe:
    MOV EBX,dword ptr [EBP + -0x28]
physicalLife_00471dc1:
    MOV ECX,dword ptr [EBX + 0xe0]
physicalLife_00471dc7:
    TEST ECX,ECX
physicalLife_00471dc9:
    JZ physicalLife_00471dd0
physicalLife_00471dcb:
    CALL physicalLifetimeReleaseMemory
physicalLife_00471dd0:
    MOV dword ptr [EBX + 0xe0],0x0
physicalLife_00471dda:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_00471de1:
    MOV EBX,dword ptr [EBP + -0x28]
physicalLife_00471de4:
    MOV ECX,dword ptr [EBX + 0xc0]
physicalLife_00471dea:
    TEST ECX,ECX
physicalLife_00471dec:
    JZ physicalLife_00471df3
physicalLife_00471dee:
    CALL physicalLifetimeReleaseMemory
physicalLife_00471df3:
    MOV dword ptr [EBX + 0xc0],0x0
physicalLife_00471dfd:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_00471e04:
    MOV EAX,dword ptr [EBP + -0x28]
physicalLife_00471e07:
    MOV EDX,dword ptr [EAX + 0x54]
physicalLife_00471e0a:
    TEST EDX,EDX
physicalLife_00471e0c:
    JZ physicalLife_00471e17
physicalLife_00471e0e:
    MOV ECX,dword ptr [EAX + 0x58]
physicalLife_00471e11:
    MOV EAX,dword ptr [ECX]
physicalLife_00471e13:
    PUSH EDX
physicalLife_00471e14:
    CALL dword ptr [EAX + 0x24]
physicalLife_00471e17:
    MOV EDI,dword ptr [EBP + -0x24]
physicalLife_00471e1a:
    MOV ESI,dword ptr [EBP + -0x20]
physicalLife_00471e1d:
    MOV EBX,dword ptr [EBP + -0x1c]
physicalLife_00471e20:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_00471e23:
    MOV dword ptr FS:[0x0],ECX
physicalLife_00471e2a:
    MOV ESP,EBP
physicalLife_00471e2c:
    POP EBP
physicalLife_00471e2d:
    RET
