//Complete original00462b44; recovery\native\output\garage_physical_owner_lifecycle\function_00462b44.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00462b44:
    PUSH EBP
physicalRuntime_00462b45:
    PUSH EBX
physicalRuntime_00462b46:
    SUB ESP,0x38
physicalRuntime_00462b49:
    MOV EBX,ECX
physicalRuntime_00462b4b:
    MOV EBP,dword ptr [ESP + 0x4c]
physicalRuntime_00462b4f:
    PUSH 0xb
physicalRuntime_00462b51:
    PUSH offset physicalRuntimeText009c6ea8
physicalRuntime_00462b56:
    PUSH EBP
physicalRuntime_00462b57:
    CALL physicalRuntimeDependency007bee4d
physicalRuntime_00462b5c:
    ADD ESP,0xc
physicalRuntime_00462b5f:
    TEST EAX,EAX
physicalRuntime_00462b61:
    JNZ physicalRuntime_00462b7b
physicalRuntime_00462b63:
    PUSH 0x0
physicalRuntime_00462b65:
    MOV EAX,dword ptr [ESP + 0x4c]
physicalRuntime_00462b69:
    MOV ECX,EBX
physicalRuntime_00462b6b:
    PUSH EAX
physicalRuntime_00462b6c:
    MOV EDX,dword ptr [ESP + 0x4c]
physicalRuntime_00462b70:
    PUSH EDX
physicalRuntime_00462b71:
    CALL Native00462e1c
physicalRuntime_00462b76:
    JMP physicalRuntime_00462e0d
physicalRuntime_00462b7b:
    PUSH 0xd
physicalRuntime_00462b7d:
    PUSH offset physicalRuntimeText009c6e98
physicalRuntime_00462b82:
    PUSH EBP
physicalRuntime_00462b83:
    CALL physicalRuntimeDependency007bee4d
physicalRuntime_00462b88:
    ADD ESP,0xc
physicalRuntime_00462b8b:
    TEST EAX,EAX
physicalRuntime_00462b8d:
    JNZ physicalRuntime_00462ba7
physicalRuntime_00462b8f:
    PUSH 0x1
physicalRuntime_00462b91:
    MOV EAX,dword ptr [ESP + 0x4c]
physicalRuntime_00462b95:
    MOV ECX,EBX
physicalRuntime_00462b97:
    PUSH EAX
physicalRuntime_00462b98:
    MOV EDX,dword ptr [ESP + 0x4c]
physicalRuntime_00462b9c:
    PUSH EDX
physicalRuntime_00462b9d:
    CALL Native00462e1c
physicalRuntime_00462ba2:
    JMP physicalRuntime_00462e0d
physicalRuntime_00462ba7:
    PUSH 0xf
physicalRuntime_00462ba9:
    PUSH offset physicalRuntimeText009c6e88
physicalRuntime_00462bae:
    PUSH EBP
physicalRuntime_00462baf:
    CALL physicalRuntimeDependency007bee4d
physicalRuntime_00462bb4:
    ADD ESP,0xc
physicalRuntime_00462bb7:
    TEST EAX,EAX
physicalRuntime_00462bb9:
    JNZ physicalRuntime_00462bd3
physicalRuntime_00462bbb:
    PUSH 0x2
physicalRuntime_00462bbd:
    MOV EAX,dword ptr [ESP + 0x4c]
physicalRuntime_00462bc1:
    MOV ECX,EBX
physicalRuntime_00462bc3:
    PUSH EAX
physicalRuntime_00462bc4:
    MOV EDX,dword ptr [ESP + 0x4c]
physicalRuntime_00462bc8:
    PUSH EDX
physicalRuntime_00462bc9:
    CALL Native00462e1c
physicalRuntime_00462bce:
    JMP physicalRuntime_00462e0d
physicalRuntime_00462bd3:
    PUSH 0xd
physicalRuntime_00462bd5:
    PUSH offset physicalRuntimeText009c6e78
physicalRuntime_00462bda:
    PUSH EBP
physicalRuntime_00462bdb:
    CALL physicalRuntimeDependency007bee4d
physicalRuntime_00462be0:
    ADD ESP,0xc
physicalRuntime_00462be3:
    TEST EAX,EAX
physicalRuntime_00462be5:
    JNZ physicalRuntime_00462bf3
physicalRuntime_00462be7:
    MOV EAX,dword ptr [ESP + 0x48]
physicalRuntime_00462beb:
    MOV dword ptr [EBX + 0x20],EAX
physicalRuntime_00462bee:
    JMP physicalRuntime_00462e0d
physicalRuntime_00462bf3:
    PUSH 0xf
physicalRuntime_00462bf5:
    PUSH offset physicalRuntimeText009c6e68
physicalRuntime_00462bfa:
    PUSH EBP
physicalRuntime_00462bfb:
    CALL physicalRuntimeDependency007bee4d
physicalRuntime_00462c00:
    ADD ESP,0xc
physicalRuntime_00462c03:
    TEST EAX,EAX
physicalRuntime_00462c05:
    JNZ physicalRuntime_00462c1f
physicalRuntime_00462c07:
    PUSH 0x3
physicalRuntime_00462c09:
    MOV EAX,dword ptr [ESP + 0x4c]
physicalRuntime_00462c0d:
    MOV ECX,EBX
physicalRuntime_00462c0f:
    PUSH EAX
physicalRuntime_00462c10:
    MOV EDX,dword ptr [ESP + 0x4c]
physicalRuntime_00462c14:
    PUSH EDX
physicalRuntime_00462c15:
    CALL Native00462e1c
physicalRuntime_00462c1a:
    JMP physicalRuntime_00462e0d
physicalRuntime_00462c1f:
    PUSH offset physicalRuntimeText009c6e58
physicalRuntime_00462c24:
    PUSH EBP
physicalRuntime_00462c25:
    CALL physicalRuntimeDependency007ce5cd
physicalRuntime_00462c2a:
    ADD ESP,0x8
physicalRuntime_00462c2d:
    TEST EAX,EAX
physicalRuntime_00462c2f:
    JZ physicalRuntime_00462de4
physicalRuntime_00462c35:
    PUSH 0xe
physicalRuntime_00462c37:
    PUSH offset physicalRuntimeText009c6e48
physicalRuntime_00462c3c:
    PUSH EBP
physicalRuntime_00462c3d:
    CALL physicalRuntimeDependency007bee4d
physicalRuntime_00462c42:
    ADD ESP,0xc
physicalRuntime_00462c45:
    TEST EAX,EAX
physicalRuntime_00462c47:
    JZ physicalRuntime_00462e0d
physicalRuntime_00462c4d:
    PUSH 0xa
physicalRuntime_00462c4f:
    PUSH offset physicalRuntimeText009c6e38
physicalRuntime_00462c54:
    PUSH EBP
physicalRuntime_00462c55:
    CALL physicalRuntimeDependency007bee4d
physicalRuntime_00462c5a:
    ADD ESP,0xc
physicalRuntime_00462c5d:
    TEST EAX,EAX
physicalRuntime_00462c5f:
    JNZ physicalRuntime_00462dad
physicalRuntime_00462c65:
    MOV ECX,dword ptr [ESP + 0x44]
physicalRuntime_00462c69:
    CALL physicalRuntimeDependency006e84b0
physicalRuntime_00462c6e:
    MOV ECX,EAX
physicalRuntime_00462c70:
    TEST ECX,ECX
physicalRuntime_00462c72:
    JZ physicalRuntime_00462e0d
physicalRuntime_00462c78:
    MOV EDX,0x7f7fffff
physicalRuntime_00462c7d:
    MOV EBP,0xff7fffff
physicalRuntime_00462c82:
    MOV dword ptr [ESP + 0x14],EDX
physicalRuntime_00462c86:
    MOV dword ptr [ESP + 0x18],EDX
physicalRuntime_00462c8a:
    MOV dword ptr [ESP + 0x1c],EDX
physicalRuntime_00462c8e:
    MOV dword ptr [ESP + 0x20],0x7f7fffff
physicalRuntime_00462c96:
    MOV dword ptr [ESP + 0x24],0x7f7fffff
physicalRuntime_00462c9e:
    MOV dword ptr [ESP + 0x28],0x7f7fffff
physicalRuntime_00462ca6:
    MOV dword ptr [ESP + 0x8],EBP
physicalRuntime_00462caa:
    MOV dword ptr [ESP + 0xc],EBP
physicalRuntime_00462cae:
    MOV dword ptr [ESP + 0x10],EBP
physicalRuntime_00462cb2:
    XOR EBP,EBP
physicalRuntime_00462cb4:
    MOV dword ptr [ESP + 0x2c],0xff7fffff
physicalRuntime_00462cbc:
    MOV dword ptr [ESP + 0x30],0xff7fffff
physicalRuntime_00462cc4:
    MOV dword ptr [ESP + 0x34],0xff7fffff
physicalRuntime_00462ccc:
    CMP dword ptr [ECX + 0x4],0x0
physicalRuntime_00462cd0:
    JLE physicalRuntime_00462d9a
physicalRuntime_00462cd6:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_00462cda:
    LEA EAX,[EBP + EBP*0x1]
physicalRuntime_00462cde:
    ADD EAX,EAX
physicalRuntime_00462ce0:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00462ce4:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_00462ce7:
    ADD EDX,EAX
physicalRuntime_00462ce9:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00462ced:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_00462cf1:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_00462cf5:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_00462cf9:
    MOV dword ptr [ESP + 0x4],ESI
physicalRuntime_00462cfd:
    MOV dword ptr [ESP],EDI
physicalRuntime_00462d00:
    MOV ESI,dword ptr [ECX + 0x8]
physicalRuntime_00462d03:
    INC EBP
physicalRuntime_00462d04:
    FLD dword ptr [EDX + ESI*0x1]
physicalRuntime_00462d07:
    FCOM ST(6)
physicalRuntime_00462d09:
    FNSTSW AX
physicalRuntime_00462d0b:
    SAHF
physicalRuntime_00462d0c:
    JNC physicalRuntime_00462d10
physicalRuntime_00462d0e:
    FST ST(6)
physicalRuntime_00462d10:
    FCOM ST(5)
physicalRuntime_00462d12:
    FNSTSW AX
physicalRuntime_00462d14:
    SAHF
physicalRuntime_00462d15:
    FXCH ST(6)
physicalRuntime_00462d17:
    FST dword ptr [ESP + 0x20]
physicalRuntime_00462d1b:
    FXCH ST(6)
physicalRuntime_00462d1d:
    JBE physicalRuntime_00462d21
physicalRuntime_00462d1f:
    FST ST(5)
physicalRuntime_00462d21:
    FSTP ST(0)
physicalRuntime_00462d23:
    FXCH ST(4)
physicalRuntime_00462d25:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_00462d29:
    FLD dword ptr [EDX + ESI*0x1 + 0x4]
physicalRuntime_00462d2d:
    FCOM ST(4)
physicalRuntime_00462d2f:
    FNSTSW AX
physicalRuntime_00462d31:
    SAHF
physicalRuntime_00462d32:
    FCOM ST(3)
physicalRuntime_00462d34:
    FNSTSW AX
physicalRuntime_00462d36:
    JNC physicalRuntime_00462d3a
physicalRuntime_00462d38:
    FST ST(4)
physicalRuntime_00462d3a:
    SAHF
physicalRuntime_00462d3b:
    FXCH ST(4)
physicalRuntime_00462d3d:
    FST dword ptr [ESP + 0x24]
physicalRuntime_00462d41:
    FXCH ST(4)
physicalRuntime_00462d43:
    JBE physicalRuntime_00462d47
physicalRuntime_00462d45:
    FST ST(3)
physicalRuntime_00462d47:
    FSTP ST(0)
physicalRuntime_00462d49:
    FXCH ST(2)
physicalRuntime_00462d4b:
    FST dword ptr [ESP + 0x30]
physicalRuntime_00462d4f:
    FLD dword ptr [EDX + ESI*0x1 + 0x8]
physicalRuntime_00462d53:
    FCOM ST(2)
physicalRuntime_00462d55:
    FNSTSW AX
physicalRuntime_00462d57:
    SAHF
physicalRuntime_00462d58:
    FCOM ST(5)
physicalRuntime_00462d5a:
    FNSTSW AX
physicalRuntime_00462d5c:
    JNC physicalRuntime_00462d60
physicalRuntime_00462d5e:
    FST ST(2)
physicalRuntime_00462d60:
    SAHF
physicalRuntime_00462d61:
    FXCH ST(2)
physicalRuntime_00462d63:
    FST dword ptr [ESP + 0x28]
physicalRuntime_00462d67:
    FXCH ST(2)
physicalRuntime_00462d69:
    JBE physicalRuntime_00462d6d
physicalRuntime_00462d6b:
    FST ST(5)
physicalRuntime_00462d6d:
    FSTP ST(0)
physicalRuntime_00462d6f:
    FXCH ST(4)
physicalRuntime_00462d71:
    FST dword ptr [ESP + 0x34]
physicalRuntime_00462d75:
    ADD EDX,0xc
physicalRuntime_00462d78:
    CMP EBP,dword ptr [ECX + 0x4]
physicalRuntime_00462d7b:
    FXCH ST(4)
physicalRuntime_00462d7d:
    FXCH ST(2)
physicalRuntime_00462d7f:
    FXCH ST(4)
physicalRuntime_00462d81:
    JL physicalRuntime_00462d00
physicalRuntime_00462d87:
    FSTP ST(0)
physicalRuntime_00462d89:
    FSTP ST(0)
physicalRuntime_00462d8b:
    FSTP ST(0)
physicalRuntime_00462d8d:
    FSTP ST(0)
physicalRuntime_00462d8f:
    FSTP ST(0)
physicalRuntime_00462d91:
    FSTP ST(0)
physicalRuntime_00462d93:
    MOV ESI,dword ptr [ESP + 0x4]
physicalRuntime_00462d97:
    MOV EDI,dword ptr [ESP]
physicalRuntime_00462d9a:
    LEA EAX,[ESP + 0x20]
physicalRuntime_00462d9e:
    MOV ECX,EBX
physicalRuntime_00462da0:
    PUSH EAX
physicalRuntime_00462da1:
    MOV EDX,dword ptr [ESP + 0x4c]
physicalRuntime_00462da5:
    PUSH EDX
physicalRuntime_00462da6:
    CALL physicalRuntimeDependency0046317c
physicalRuntime_00462dab:
    JMP physicalRuntime_00462e0d
physicalRuntime_00462dad:
    PUSH EBP
physicalRuntime_00462dae:
    MOV EAX,dword ptr [ESP + 0x4c]
physicalRuntime_00462db2:
    MOV ECX,EBX
physicalRuntime_00462db4:
    PUSH EAX
physicalRuntime_00462db5:
    CALL Native00462fcc
physicalRuntime_00462dba:
    MOVZX EAX,AL
physicalRuntime_00462dbd:
    TEST EAX,EAX
physicalRuntime_00462dbf:
    JNZ physicalRuntime_00462e0d
physicalRuntime_00462dc1:
    MOV EAX,dword ptr [ESP + 0x44]
physicalRuntime_00462dc5:
    MOV ECX,dword ptr [EAX + 0x7c]
physicalRuntime_00462dc8:
    TEST ECX,ECX
physicalRuntime_00462dca:
    JZ physicalRuntime_00462dda
physicalRuntime_00462dcc:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00462dce:
    PUSH 0x3
physicalRuntime_00462dd0:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_00462dd3:
    MOVZX EAX,AL
physicalRuntime_00462dd6:
    TEST EAX,EAX
physicalRuntime_00462dd8:
    JNZ physicalRuntime_00462e0d
physicalRuntime_00462dda:
    XOR EAX,EAX
physicalRuntime_00462ddc:
    ADD ESP,0x38
physicalRuntime_00462ddf:
    POP EBX
physicalRuntime_00462de0:
    POP EBP
physicalRuntime_00462de1:
    RET 0x10
physicalRuntime_00462de4:
    XOR EBP,EBP
physicalRuntime_00462de6:
    MOV dword ptr [ESP + 0x4],ESI
physicalRuntime_00462dea:
    MOV dword ptr [ESP],EDI
physicalRuntime_00462ded:
    MOV ESI,dword ptr [ESP + 0x48]
physicalRuntime_00462df1:
    MOV EDI,dword ptr [ESP + 0x44]
physicalRuntime_00462df5:
    PUSH 0x4
physicalRuntime_00462df7:
    MOV ECX,EBX
physicalRuntime_00462df9:
    PUSH ESI
physicalRuntime_00462dfa:
    PUSH EDI
physicalRuntime_00462dfb:
    CALL Native00462e1c
physicalRuntime_00462e00:
    INC EBP
physicalRuntime_00462e01:
    CMP EBP,0x5
physicalRuntime_00462e04:
    JL physicalRuntime_00462df5
physicalRuntime_00462e06:
    MOV ESI,dword ptr [ESP + 0x4]
physicalRuntime_00462e0a:
    MOV EDI,dword ptr [ESP]
physicalRuntime_00462e0d:
    MOV EAX,0x1
physicalRuntime_00462e12:
    ADD ESP,0x38
physicalRuntime_00462e15:
    POP EBX
physicalRuntime_00462e16:
    POP EBP
physicalRuntime_00462e17:
    RET 0x10
