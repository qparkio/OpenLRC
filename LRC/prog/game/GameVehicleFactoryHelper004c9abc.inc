// Native 004c9abc, source transcription from output/garage_factory_configuration_owners.
native_004c9abc:
    PUSH EDI
native_004c9abd:
    PUSH ESI
native_004c9abe:
    PUSH EBP
native_004c9abf:
    SUB ESP,0x6c
native_004c9ac2:
    MOV EDI,ECX
native_004c9ac4:
    MOV ECX,helperFactory
native_004c9ac9:
    CALL helperEnsurePhysics
native_004c9ace:
    PUSH offset helperString009c70fc
native_004c9ad3:
    MOV ECX,helperFactory
native_004c9ad8:
    CALL helperSelectIniSection
native_004c9add:
    MOV ECX,helperFactory
native_004c9ae2:
    CALL helperEnsurePhysics
native_004c9ae7:
    PUSH 0x0
native_004c9ae9:
    MOV ECX,helperFactory
native_004c9aee:
    PUSH offset helperString009c3d64
native_004c9af3:
    CALL helperIniString
native_004c9af8:
    PUSH EAX
native_004c9af9:
    MOV ECX,EDI
native_004c9afb:
    CALL FindPhysicalWindowVisualName
native_004c9b00:
    MOV dword ptr [EDI + 0x4],EAX
native_004c9b03:
    MOV ECX,helperFactory
native_004c9b08:
    CALL helperEnsurePhysics
native_004c9b0d:
    PUSH 0x0
native_004c9b0f:
    MOV ECX,helperFactory
native_004c9b14:
    PUSH offset helperString009cbeb0
native_004c9b19:
    CALL helperIniString
native_004c9b1e:
    PUSH EAX
native_004c9b1f:
    MOV ECX,EDI
native_004c9b21:
    CALL FindPhysicalWindowVisualName
native_004c9b26:
    MOV dword ptr [EDI + 0x8],EAX
native_004c9b29:
    XOR EAX,EAX
native_004c9b2b:
    MOV ECX,helperFactory
native_004c9b30:
    MOV dword ptr [EDI + 0xc],0xffffffff
native_004c9b37:
    MOV dword ptr [ESP + 0x54],EAX
native_004c9b3b:
    MOV dword ptr [ESP + 0x58],EAX
native_004c9b3f:
    MOV dword ptr [ESP + 0x5c],EAX
native_004c9b43:
    MOV dword ptr [EDI + 0x14],0x0
native_004c9b4a:
    MOV dword ptr [EDI + 0x18],0x0
native_004c9b51:
    MOV dword ptr [EDI + 0x1c],0x0
native_004c9b58:
    MOV dword ptr [ESP + 0x48],EAX
native_004c9b5c:
    MOV dword ptr [ESP + 0x4c],0x3f800000
native_004c9b64:
    MOV dword ptr [ESP + 0x50],EAX
native_004c9b68:
    MOV dword ptr [EDI + 0x20],0x0
native_004c9b6f:
    MOV dword ptr [EDI + 0x24],0x3f800000
native_004c9b76:
    MOV dword ptr [EDI + 0x28],0x0
native_004c9b7d:
    CALL helperEnsurePhysics
native_004c9b82:
    PUSH 0x0
native_004c9b84:
    MOV ECX,helperFactory
native_004c9b89:
    PUSH offset helperString009cbebc
native_004c9b8e:
    CALL helperIniString
native_004c9b93:
    PUSH EAX
native_004c9b94:
    MOV ECX,EDI
native_004c9b96:
    CALL FindPhysicalWindowVisualName
native_004c9b9b:
    MOV dword ptr [EDI + 0x7c],EAX
native_004c9b9e:
    MOV ECX,helperFactory
native_004c9ba3:
    CALL helperEnsurePhysics
native_004c9ba8:
    PUSH 0x0
native_004c9baa:
    MOV ECX,helperFactory
native_004c9baf:
    PUSH offset helperString009cbec4
native_004c9bb4:
    CALL helperIniString
native_004c9bb9:
    PUSH EAX
native_004c9bba:
    MOV ECX,EDI
native_004c9bbc:
    CALL FindPhysicalWindowVisualName
native_004c9bc1:
    MOV dword ptr [EDI + 0x80],EAX
native_004c9bc7:
    XOR EAX,EAX
native_004c9bc9:
    MOV ECX,helperFactory
native_004c9bce:
    MOV dword ptr [EDI + 0x84],0xffffffff
native_004c9bd8:
    MOV dword ptr [ESP + 0x3c],EAX
native_004c9bdc:
    MOV dword ptr [ESP + 0x40],EAX
native_004c9be0:
    MOV dword ptr [ESP + 0x44],EAX
native_004c9be4:
    MOV dword ptr [EDI + 0x8c],0x0
native_004c9bee:
    MOV dword ptr [EDI + 0x90],0x0
native_004c9bf8:
    MOV dword ptr [EDI + 0x94],0x0
native_004c9c02:
    MOV dword ptr [ESP + 0x30],EAX
native_004c9c06:
    MOV dword ptr [ESP + 0x34],0x3f800000
native_004c9c0e:
    MOV dword ptr [ESP + 0x38],EAX
native_004c9c12:
    MOV dword ptr [EDI + 0x98],0x0
native_004c9c1c:
    MOV dword ptr [EDI + 0x9c],0x3f800000
native_004c9c26:
    MOV dword ptr [EDI + 0xa0],0x0
native_004c9c30:
    CALL helperEnsurePhysics
native_004c9c35:
    PUSH 0x0
native_004c9c37:
    MOV ECX,helperFactory
native_004c9c3c:
    PUSH offset helperString009c3d58
native_004c9c41:
    CALL helperIniString
native_004c9c46:
    PUSH EAX
native_004c9c47:
    MOV ECX,EDI
native_004c9c49:
    CALL FindPhysicalWindowVisualName
native_004c9c4e:
    MOV dword ptr [EDI + 0x54],EAX
native_004c9c51:
    MOV ECX,helperFactory
native_004c9c56:
    CALL helperEnsurePhysics
native_004c9c5b:
    PUSH 0x0
native_004c9c5d:
    MOV ECX,helperFactory
native_004c9c62:
    PUSH offset helperString009cbed0
native_004c9c67:
    CALL helperIniString
native_004c9c6c:
    PUSH EAX
native_004c9c6d:
    MOV ECX,EDI
native_004c9c6f:
    CALL FindPhysicalWindowVisualName
native_004c9c74:
    MOV dword ptr [EDI + 0x58],EAX
native_004c9c77:
    XOR EAX,EAX
native_004c9c79:
    MOV ECX,helperFactory
native_004c9c7e:
    MOV dword ptr [EDI + 0x5c],0xffffffff
native_004c9c85:
    MOV dword ptr [ESP + 0x24],EAX
native_004c9c89:
    MOV dword ptr [ESP + 0x28],EAX
native_004c9c8d:
    MOV dword ptr [ESP + 0x2c],EAX
native_004c9c91:
    MOV dword ptr [EDI + 0x64],0x0
native_004c9c98:
    MOV dword ptr [EDI + 0x68],0x0
native_004c9c9f:
    MOV dword ptr [EDI + 0x6c],0x0
native_004c9ca6:
    MOV dword ptr [ESP + 0x18],EAX
native_004c9caa:
    MOV dword ptr [ESP + 0x1c],0x3f800000
native_004c9cb2:
    MOV dword ptr [ESP + 0x20],EAX
native_004c9cb6:
    MOV dword ptr [EDI + 0x70],0x0
native_004c9cbd:
    MOV dword ptr [EDI + 0x74],0x3f800000
native_004c9cc4:
    MOV dword ptr [EDI + 0x78],0x0
native_004c9ccb:
    CALL helperEnsurePhysics
native_004c9cd0:
    PUSH 0x0
native_004c9cd2:
    MOV ECX,helperFactory
native_004c9cd7:
    PUSH offset helperString009c3d50
native_004c9cdc:
    CALL helperIniString
native_004c9ce1:
    PUSH EAX
native_004c9ce2:
    MOV ECX,EDI
native_004c9ce4:
    CALL FindPhysicalWindowVisualName
native_004c9ce9:
    MOV dword ptr [EDI + 0x2c],EAX
native_004c9cec:
    MOV ECX,helperFactory
native_004c9cf1:
    CALL helperEnsurePhysics
native_004c9cf6:
    PUSH 0x0
native_004c9cf8:
    MOV ECX,helperFactory
native_004c9cfd:
    PUSH offset helperString009cbedc
native_004c9d02:
    CALL helperIniString
native_004c9d07:
    PUSH EAX
native_004c9d08:
    MOV ECX,EDI
native_004c9d0a:
    CALL FindPhysicalWindowVisualName
native_004c9d0f:
    MOV dword ptr [EDI + 0x30],EAX
native_004c9d12:
    XOR EAX,EAX
native_004c9d14:
    XOR EDX,EDX
native_004c9d16:
    MOV dword ptr [EDI + 0x34],0xffffffff
native_004c9d1d:
    MOV dword ptr [ESP + 0xc],EAX
native_004c9d21:
    MOV dword ptr [ESP + 0x10],EAX
native_004c9d25:
    MOV dword ptr [ESP + 0x14],EAX
native_004c9d29:
    MOV dword ptr [EDI + 0x3c],0x0
native_004c9d30:
    MOV dword ptr [EDI + 0x40],0x0
native_004c9d37:
    MOV dword ptr [EDI + 0x44],0x0
native_004c9d3e:
    MOV dword ptr [ESP + 0x60],EAX
native_004c9d42:
    MOV dword ptr [ESP + 0x64],0x3f800000
native_004c9d4a:
    MOV dword ptr [ESP + 0x68],EAX
native_004c9d4e:
    MOV dword ptr [EDI + 0x48],0x0
native_004c9d55:
    MOV EAX,EDI
native_004c9d57:
    MOV dword ptr [EDI + 0x4c],0x3f800000
native_004c9d5e:
    MOV dword ptr [EDI + 0x50],0x0
native_004c9d65:
    MOV ECX,0x1
native_004c9d6a:
    XOR ESI,ESI
native_004c9d6c:
    MOV EBP,dword ptr [EAX + ESI*0x4 + 0x4]
native_004c9d70:
    INC ESI
native_004c9d71:
    TEST EBP,EBP
native_004c9d73:
    JL native_004c9d79
native_004c9d75:
    XOR ECX,ECX
native_004c9d77:
    JMP native_004c9d7e
native_004c9d79:
    CMP ESI,0x3
native_004c9d7c:
    JL native_004c9d6c
native_004c9d7e:
    TEST ECX,ECX
native_004c9d80:
    JZ native_004c9d8c
native_004c9d82:
    MOV dword ptr [EDX + EDI*0x1 + 0x10],0xffffffff
native_004c9d8a:
    JMP native_004c9d94
native_004c9d8c:
    MOV dword ptr [EDX + EDI*0x1 + 0x10],0x0
native_004c9d94:
    ADD EDX,0x28
native_004c9d97:
    ADD EAX,0x28
native_004c9d9a:
    CMP EDX,0xa0
native_004c9da0:
    JL native_004c9d65
native_004c9da2:
    LEA ECX,[EDI + 0x10]
native_004c9da5:
    MOV EDX,EDI
native_004c9da7:
    LEA EAX,[EDI + 0xb0]
native_004c9dad:
    MOV dword ptr [ESP + 0x8],EBX
native_004c9db1:
    MOV EBX,EDX
native_004c9db3:
    CMP dword ptr [ECX],-0x1
native_004c9db6:
    JZ native_004c9df8
native_004c9db8:
    MOV dword ptr [ECX],0x0
native_004c9dbe:
    XOR ESI,ESI
native_004c9dc0:
    MOV dword ptr [ESP + 0x4],EAX
native_004c9dc4:
    MOV dword ptr [ESP],ECX
native_004c9dc7:
    MOV EDX,dword ptr [EBX + ESI*0x4 + 0x4]
native_004c9dcb:
    TEST EDX,EDX
native_004c9dcd:
    JL native_004c9deb
native_004c9dcf:
    TEST ESI,ESI
native_004c9dd1:
    MOV EAX,0x0
native_004c9dd6:
    MOV ECX,dword ptr [EDI]
native_004c9dd8:
    SETNZ AL
native_004c9ddb:
    MOV ECX,dword ptr [ECX + 0x230]
native_004c9de1:
    MOV ECX,dword ptr [ECX + 0xc]
native_004c9de4:
    PUSH EAX
native_004c9de5:
    PUSH EDX
native_004c9de6:
    CALL SetPhysicalVisualNodeExcluded
native_004c9deb:
    INC ESI
native_004c9dec:
    CMP ESI,0x3
native_004c9def:
    JL native_004c9dc7
native_004c9df1:
    MOV EAX,dword ptr [ESP + 0x4]
native_004c9df5:
    MOV ECX,dword ptr [ESP]
native_004c9df8:
    ADD ECX,0x28
native_004c9dfb:
    ADD EBX,0x28
native_004c9dfe:
    CMP EAX,ECX
native_004c9e00:
    JA native_004c9db3
native_004c9e02:
    MOV EBX,dword ptr [ESP + 0x8]
native_004c9e06:
    MOV EAX,dword ptr [EDI + 0x38]
native_004c9e09:
    CMP EAX,-0x1
native_004c9e0c:
    JZ native_004c9e47
native_004c9e0e:
    MOV dword ptr [EDI + 0x38],0x2
native_004c9e15:
    XOR EAX,EAX
native_004c9e17:
    MOV EBP,EDI
native_004c9e19:
    MOV EDI,EAX
native_004c9e1b:
    MOV EDX,dword ptr [EBP + EDI*0x4 + 0x2c]
native_004c9e1f:
    TEST EDX,EDX
native_004c9e21:
    JL native_004c9e41
native_004c9e23:
    CMP EDI,0x2
native_004c9e26:
    MOV EAX,0x0
native_004c9e2b:
    MOV ECX,dword ptr [EBP]
native_004c9e2e:
    SETNZ AL
native_004c9e31:
    MOV ECX,dword ptr [ECX + 0x230]
native_004c9e37:
    MOV ECX,dword ptr [ECX + 0xc]
native_004c9e3a:
    PUSH EAX
native_004c9e3b:
    PUSH EDX
native_004c9e3c:
    CALL SetPhysicalVisualNodeExcluded
native_004c9e41:
    INC EDI
native_004c9e42:
    CMP EDI,0x3
native_004c9e45:
    JL native_004c9e1b
native_004c9e47:
    ADD ESP,0x6c
native_004c9e4a:
    POP EBP
native_004c9e4b:
    POP ESI
native_004c9e4c:
    POP EDI
native_004c9e4d:
    RET
