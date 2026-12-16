//Native 00473bec; complete source from output/garage_physical_world_fp_and_spatial; source analysis only.
world_00473bec:
    PUSH EBP
world_00473bed:
    MOV EBP,ESP
world_00473bef:
    PUSH -0x1
world_00473bf1:
    PUSH 0x0
world_00473bf6:
    MOV EAX,0x0
world_00473bfc:
    PUSH EAX
world_00473bfd:
world_00473c04:
    ADD ESP,-0x24
world_00473c07:
    MOV dword ptr [EBP + -0x10],ESP
world_00473c0a:
    MOV dword ptr [EBP + -0x28],EDI
world_00473c0d:
    MOV dword ptr [EBP + -0x24],ESI
world_00473c10:
    MOV dword ptr [EBP + -0x20],EBX
world_00473c13:
    MOV dword ptr [EBP + -0x14],ECX
world_00473c16:
    MOV EAX,dword ptr [EBP + 0x14]
world_00473c19:
    SAR EAX,0x1
world_00473c1b:
    CMP EAX,0x1
world_00473c1e:
    MOV dword ptr [EBP + -0x18],EAX
world_00473c21:
    JZ world_00473d07
world_00473c27:
    MOV EAX,dword ptr [EBP + 0x8]
world_00473c2a:
    MOV EDX,dword ptr [EBP + -0x18]
world_00473c2d:
    TEST EDX,EAX
world_00473c2f:
    JZ world_00473c38
world_00473c31:
    MOV EDX,0x1
world_00473c36:
    JMP world_00473c3a
world_00473c38:
    XOR EDX,EDX
world_00473c3a:
    MOV ECX,dword ptr [EBP + 0xc]
world_00473c3d:
    MOV EAX,dword ptr [EBP + -0x18]
world_00473c40:
    TEST ECX,EAX
world_00473c42:
    JZ world_00473c4b
world_00473c44:
    MOV EAX,0x1
world_00473c49:
    JMP world_00473c4d
world_00473c4b:
    XOR EAX,EAX
world_00473c4d:
    MOV EBX,dword ptr [EBP + 0x10]
world_00473c50:
    MOV ECX,dword ptr [EBP + -0x18]
world_00473c53:
    TEST EBX,ECX
world_00473c55:
    JZ world_00473c61
world_00473c57:
    MOV ECX,0x1
world_00473c5c:
    MOV dword ptr [EBP + -0x1c],ECX
world_00473c5f:
    JMP world_00473c66
world_00473c61:
    XOR ECX,ECX
world_00473c63:
    MOV dword ptr [EBP + -0x1c],ECX
world_00473c66:
    ADD EDX,EDX
world_00473c68:
    ADD EDX,EDX
world_00473c6a:
    MOV ECX,dword ptr [EBP + -0x14]
world_00473c6d:
    ADD ECX,EDX
world_00473c6f:
    ADD EAX,EAX
world_00473c71:
    ADD EAX,EAX
world_00473c73:
    ADD EAX,EAX
world_00473c75:
    ADD ECX,EAX
world_00473c77:
    MOV EAX,dword ptr [EBP + -0x1c]
world_00473c7a:
    MOV dword ptr [EBP + -0x14],ECX
world_00473c7d:
    ADD EAX,EAX
world_00473c7f:
    MOV dword ptr [EBP + -0x1c],EAX
world_00473c82:
    MOV EAX,dword ptr [ECX + EAX*0x8]
world_00473c85:
    TEST EAX,EAX
world_00473c87:
    JZ world_00473cbd
world_00473c89:
    MOV EDX,dword ptr [EBP + 0x18]
world_00473c8c:
    MOV EBX,dword ptr [EBP + -0x18]
world_00473c8f:
    MOV ESI,dword ptr [EBP + 0x10]
world_00473c92:
    PUSH EDX
world_00473c93:
    MOV EDI,dword ptr [EBP + 0xc]
world_00473c96:
    MOV ECX,dword ptr [EBP + 0x8]
world_00473c99:
    PUSH EBX
world_00473c9a:
    PUSH ESI
world_00473c9b:
    PUSH EDI
world_00473c9c:
    PUSH ECX
world_00473c9d:
    MOV ECX,EAX
world_00473c9f:
    CALL worldSpatialLeaf
world_00473ca4:
    MOV EDI,dword ptr [EBP + -0x28]
world_00473ca7:
    MOV ESI,dword ptr [EBP + -0x24]
world_00473caa:
    MOV EBX,dword ptr [EBP + -0x20]
world_00473cad:
    MOV ECX,dword ptr [EBP + -0xc]
world_00473cb0:
world_00473cb7:
    MOV ESP,EBP
world_00473cb9:
    POP EBP
world_00473cba:
    RET 0x14
world_00473cbd:
    MOV ECX,dword ptr [EBP + 0x18]
world_00473cc0:
    MOV EAX,dword ptr [ECX]
world_00473cc2:
    MOV dword ptr [EBP + -0x2c],ECX
world_00473cc5:
    PUSH 0x20
world_00473cc7:
    CALL dword ptr [EAX + 0x10]
world_00473cca:
    MOV dword ptr [EBP + -0x30],EAX
world_00473ccd:
    TEST EAX,EAX
world_00473ccf:
    JZ world_00473d03
world_00473cd1:
    MOV dword ptr [EBP + -0x4],0x0
world_00473cd8:
    XOR EDX,EDX
world_00473cda:
    MOV dword ptr [EAX],EDX
world_00473cdc:
    MOV dword ptr [EAX + 0x4],EDX
world_00473cdf:
    MOV dword ptr [EAX + 0x8],EDX
world_00473ce2:
    MOV dword ptr [EAX + 0xc],EDX
world_00473ce5:
    MOV dword ptr [EAX + 0x10],EDX
world_00473ce8:
    MOV dword ptr [EAX + 0x14],EDX
world_00473ceb:
    MOV dword ptr [EAX + 0x18],EDX
world_00473cee:
    MOV dword ptr [EAX + 0x1c],EDX
world_00473cf1:
    MOV dword ptr [EBP + -0x4],0xffffffff
world_00473cf8:
    MOV EBX,dword ptr [EBP + -0x1c]
world_00473cfb:
    MOV EDX,dword ptr [EBP + -0x14]
world_00473cfe:
    MOV dword ptr [EDX + EBX*0x8],EAX
world_00473d01:
    JMP world_00473c89
world_00473d03:
    XOR EAX,EAX
world_00473d05:
    JMP world_00473cf8
world_00473d07:
    MOV EAX,dword ptr [EBP + 0x8]
world_00473d0a:
    AND EAX,0x1
world_00473d0d:
    MOV ESI,dword ptr [EBP + 0xc]
world_00473d10:
    AND ESI,0x1
world_00473d13:
    MOV EDX,dword ptr [EBP + 0x10]
world_00473d16:
    AND EDX,0x1
world_00473d19:
    ADD EAX,EAX
world_00473d1b:
    ADD EAX,EAX
world_00473d1d:
    ADD ECX,EAX
world_00473d1f:
    ADD ESI,ESI
world_00473d21:
    ADD ESI,ESI
world_00473d23:
    MOV dword ptr [EBP + -0x14],ECX
world_00473d26:
    ADD ESI,ESI
world_00473d28:
    ADD EDX,EDX
world_00473d2a:
    ADD EDX,EDX
world_00473d2c:
    ADD EDX,EDX
world_00473d2e:
    ADD EDX,EDX
world_00473d30:
    ADD ESI,EDX
world_00473d32:
    MOV EBX,dword ptr [ESI + ECX*0x1]
world_00473d35:
    TEST EBX,EBX
world_00473d37:
    JZ world_00473d51
world_00473d39:
    MOV EAX,EBX
world_00473d3b:
    MOV ESI,dword ptr [EBP + -0x24]
world_00473d3e:
    MOV EBX,dword ptr [EBP + -0x20]
world_00473d41:
    MOV ECX,dword ptr [EBP + -0xc]
world_00473d44:
world_00473d4b:
    MOV ESP,EBP
world_00473d4d:
    POP EBP
world_00473d4e:
    RET 0x14
world_00473d51:
    MOV ECX,dword ptr [EBP + 0x18]
world_00473d54:
    MOV EAX,dword ptr [ECX]
world_00473d56:
    PUSH 0x10
world_00473d58:
    CALL dword ptr [EAX + 0x10]
world_00473d5b:
    MOV EBX,EAX
world_00473d5d:
    TEST EBX,EBX
world_00473d5f:
    JZ world_00473d75
world_00473d61:
    CALL worldScoreAllocator
world_00473d66:
    XOR EDX,EDX
world_00473d68:
    MOV dword ptr [EBX + 0x8],EDX
world_00473d6b:
    MOV dword ptr [EBX + 0x4],EDX
world_00473d6e:
    MOV dword ptr [EBX],EDX
world_00473d70:
    MOV dword ptr [EBX + 0xc],EAX
world_00473d73:
    JMP world_00473d77
world_00473d75:
    XOR EBX,EBX
world_00473d77:
    MOV EDX,dword ptr [EBP + -0x14]
world_00473d7a:
    MOV dword ptr [ESI + EDX*0x1],EBX
world_00473d7d:
    JMP world_00473d39
