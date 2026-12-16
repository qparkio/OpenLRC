//Complete original004a3b34; recovery\native\output\garage_physical_lifecycle_tables\function_004a3b34.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a3b34:
    PUSH EBP
physicalRuntime_004a3b35:
    PUSH EBX
physicalRuntime_004a3b36:
    SUB ESP,0xd8
physicalRuntime_004a3b3c:
    MOV EBX,ECX
physicalRuntime_004a3b3e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a764]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_004a3b44:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_004a3b4b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931300]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_004a3b51:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_004a3b58:
    CALL physicalRuntimeDependency004cd54c
physicalRuntime_004a3b5d:
    MOVZX EAX,AL
physicalRuntime_004a3b60:
    TEST EAX,EAX
physicalRuntime_004a3b62:
    JNZ physicalRuntime_004a3b9a
physicalRuntime_004a3b64:
    MOV EAX,dword ptr [EBX]
physicalRuntime_004a3b66:
    MOV ECX,EBX
physicalRuntime_004a3b68:
    CALL dword ptr [EAX + 0x74]
physicalRuntime_004a3b6b:
    LEA EDX,[EBX + 0x158]
physicalRuntime_004a3b71:
    MOV ECX,EAX
physicalRuntime_004a3b73:
    PUSH EDX
physicalRuntime_004a3b74:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal0092a764]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_004a3b7a:
    CALL Native0070310c
physicalRuntime_004a3b7f:
    MOV EAX,0xffffffff
physicalRuntime_004a3b84:
    MOV dword ptr [EBX + 0x434],EAX
physicalRuntime_004a3b8a:
    MOV dword ptr [EBX + 0x438],EAX
physicalRuntime_004a3b90:
    MOV dword ptr [EBX + 0x43c],0xbf800000
physicalRuntime_004a3b9a:
    MOV EAX,dword ptr [EBX + 0x3d8]
physicalRuntime_004a3ba0:
    TEST EAX,EAX
physicalRuntime_004a3ba2:
    JLE physicalRuntime_004a43dd
physicalRuntime_004a3ba8:
    MOV EDX,dword ptr [EBX + 0x3dc]
physicalRuntime_004a3bae:
    ADD EAX,EAX
physicalRuntime_004a3bb0:
    ADD EAX,EAX
physicalRuntime_004a3bb2:
    PUSH EAX
physicalRuntime_004a3bb3:
    PUSH 0x0
physicalRuntime_004a3bb5:
    PUSH EDX
physicalRuntime_004a3bb6:
    CALL physicalRuntimeDependency007be020
physicalRuntime_004a3bbb:
    ADD ESP,0xc
physicalRuntime_004a3bbe:
    MOV EAX,0x1
physicalRuntime_004a3bc3:
    TEST byte ptr [EBX + 0x250],0x1
physicalRuntime_004a3bca:
    MOV byte ptr [EBX + 0x5ac],AL
physicalRuntime_004a3bd0:
    MOV byte ptr [EBX + 0x5ad],AL
physicalRuntime_004a3bd6:
    MOV byte ptr [EBX + 0x5ae],AL
physicalRuntime_004a3bdc:
    JZ physicalRuntime_004a3be7
physicalRuntime_004a3bde:
    ADD ESP,0xd8
physicalRuntime_004a3be4:
    POP EBX
physicalRuntime_004a3be5:
    POP EBP
physicalRuntime_004a3be6:
    RET
physicalRuntime_004a3be7:
    MOV ECX,EBX
physicalRuntime_004a3be9:
    CALL Native004a4400
physicalRuntime_004a3bee:
    TEST dword ptr [EBX + 0x250],0x10000
physicalRuntime_004a3bf8:
    JZ physicalRuntime_004a3c0b
physicalRuntime_004a3bfa:
    FLD dword ptr [physicalRuntimeConstant008fb00c]
physicalRuntime_004a3c00:
    LEA EBP,[EBX + 0x4b4]
physicalRuntime_004a3c06:
    JMP physicalRuntime_004a42db
physicalRuntime_004a3c0b:
    MOV EAX,dword ptr [EBX]
physicalRuntime_004a3c0d:
    MOV ECX,EBX
physicalRuntime_004a3c0f:
    CALL dword ptr [EAX + 0x70]
physicalRuntime_004a3c12:
    MOVZX EAX,AL
physicalRuntime_004a3c15:
    TEST EAX,EAX
physicalRuntime_004a3c17:
    JNZ physicalRuntime_004a4077
physicalRuntime_004a3c1d:
    FLD dword ptr [physicalRuntimeConstant008fb00c]
physicalRuntime_004a3c23:
    FLD dword ptr [EBX + 0x2b8]
physicalRuntime_004a3c29:
    FCOM ST(1)
physicalRuntime_004a3c2b:
    FNSTSW AX
physicalRuntime_004a3c2d:
    SAHF
physicalRuntime_004a3c2e:
    JA physicalRuntime_004a3c34
physicalRuntime_004a3c30:
    FSTP ST(0)
physicalRuntime_004a3c32:
    JMP physicalRuntime_004a3c99
physicalRuntime_004a3c34:
    FLD dword ptr [EBX + 0x544]
physicalRuntime_004a3c3a:
    FMULP ST(1), ST(0)
physicalRuntime_004a3c3c:
    FLD ST(1)
physicalRuntime_004a3c3e:
    FXCH ST(1)
physicalRuntime_004a3c40:
    FMUL dword ptr [ESP + 0xd4]
physicalRuntime_004a3c47:
    FMUL ST(1), ST(0)
physicalRuntime_004a3c49:
    XOR EDX,EDX
physicalRuntime_004a3c4b:
    CMP dword ptr [EBX + 0x1c0],0x0
physicalRuntime_004a3c52:
    JLE physicalRuntime_004a43e4
physicalRuntime_004a3c58:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_004a3c5b:
    ADD EAX,EAX
physicalRuntime_004a3c5d:
    ADD EAX,EAX
physicalRuntime_004a3c5f:
    ADD EAX,EAX
physicalRuntime_004a3c61:
    ADD EAX,EAX
physicalRuntime_004a3c63:
    ADD EAX,EAX
physicalRuntime_004a3c65:
    MOV EBP,dword ptr [EBX + 0x1c4]
physicalRuntime_004a3c6b:
    INC EDX
physicalRuntime_004a3c6c:
    FLD dword ptr [EAX + EBP*0x1 + 0x20]
physicalRuntime_004a3c70:
    FADD st(0), ST(2)
physicalRuntime_004a3c72:
    FSTP dword ptr [EAX + EBP*0x1 + 0x20]
physicalRuntime_004a3c76:
    FLD dword ptr [EAX + EBP*0x1 + 0x24]
physicalRuntime_004a3c7a:
    FADD st(0), ST(1)
physicalRuntime_004a3c7c:
    FSTP dword ptr [EAX + EBP*0x1 + 0x24]
physicalRuntime_004a3c80:
    FLD dword ptr [EAX + EBP*0x1 + 0x28]
physicalRuntime_004a3c84:
    FADD st(0), ST(2)
physicalRuntime_004a3c86:
    FSTP dword ptr [EAX + EBP*0x1 + 0x28]
physicalRuntime_004a3c8a:
    ADD EAX,0x40
physicalRuntime_004a3c8d:
    CMP EDX,dword ptr [EBX + 0x1c0]
physicalRuntime_004a3c93:
    JL physicalRuntime_004a3c65
physicalRuntime_004a3c95:
    FSTP ST(1)
physicalRuntime_004a3c97:
    FSTP ST(0)
physicalRuntime_004a3c99:
    MOV EAX,dword ptr [EBX + 0x2b0]
physicalRuntime_004a3c9f:
    MOV EDX,dword ptr [EBX + 0x2b4]
physicalRuntime_004a3ca5:
    XOR EBP,EBP
physicalRuntime_004a3ca7:
    MOV dword ptr [ESP + 0x68],EAX
physicalRuntime_004a3cab:
    MOV dword ptr [ESP + 0x6c],EDX
physicalRuntime_004a3caf:
    MOV dword ptr [ESP + 0x30],0x2
physicalRuntime_004a3cb7:
    MOV dword ptr [ESP + 0x34],0x0
physicalRuntime_004a3cbf:
    FCOM dword ptr [ESP + EBP*0x4 + 0x68]
physicalRuntime_004a3cc3:
    FNSTSW AX
physicalRuntime_004a3cc5:
    SAHF
physicalRuntime_004a3cc6:
    JZ physicalRuntime_004a406b
physicalRuntime_004a3ccc:
    FSTP ST(0)
physicalRuntime_004a3cce:
    MOV ECX,EBX
physicalRuntime_004a3cd0:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_004a3cd5:
    LEA EDX,[ESP + 0x38]
physicalRuntime_004a3cd9:
    MOV ECX,EAX
physicalRuntime_004a3cdb:
    PUSH dword ptr [EBX + 0x1c4]
physicalRuntime_004a3ce1:
    PUSH EDX
physicalRuntime_004a3ce2:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_004a3ce7:
    MOV ECX,EBX
physicalRuntime_004a3ce9:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_004a3cee:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_004a3cf2:
    FLD ST(0)
physicalRuntime_004a3cf4:
    FLD dword ptr [EAX + 0xa8]
physicalRuntime_004a3cfa:
    FMUL ST(1), ST(0)
physicalRuntime_004a3cfc:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_004a3d00:
    FLD ST(0)
physicalRuntime_004a3d02:
    FLD dword ptr [EAX + 0xac]
physicalRuntime_004a3d08:
    FMUL ST(1), ST(0)
physicalRuntime_004a3d0a:
    FXCH ST(1)
physicalRuntime_004a3d0c:
    FADDP ST(4), ST(0)
physicalRuntime_004a3d0e:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_004a3d12:
    FLD ST(0)
physicalRuntime_004a3d14:
    FLD ST(1)
physicalRuntime_004a3d16:
    FXCH ST(1)
physicalRuntime_004a3d18:
    FMUL dword ptr [EAX + 0xb0]
physicalRuntime_004a3d1e:
    FADDP ST(6), ST(0)
physicalRuntime_004a3d20:
    FLD ST(3)
physicalRuntime_004a3d22:
    FXCH ST(6)
physicalRuntime_004a3d24:
    FSTP dword ptr [ESP]
physicalRuntime_004a3d27:
    FLD ST(6)
physicalRuntime_004a3d29:
    FMUL dword ptr [EAX + 0xb4]
physicalRuntime_004a3d2f:
    FXCH ST(6)
physicalRuntime_004a3d31:
    FMUL dword ptr [EAX + 0xb8]
physicalRuntime_004a3d37:
    FADDP ST(6), ST(0)
physicalRuntime_004a3d39:
    FLD ST(1)
physicalRuntime_004a3d3b:
    FMUL dword ptr [EAX + 0xbc]
physicalRuntime_004a3d41:
    FADDP ST(6), ST(0)
physicalRuntime_004a3d43:
    FLD ST(6)
physicalRuntime_004a3d45:
    FXCH ST(6)
physicalRuntime_004a3d47:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_004a3d4b:
    FLD ST(3)
physicalRuntime_004a3d4d:
    FXCH ST(6)
physicalRuntime_004a3d4f:
    FMUL dword ptr [EAX + 0xc0]
physicalRuntime_004a3d55:
    FXCH ST(6)
physicalRuntime_004a3d57:
    FMUL dword ptr [EAX + 0xc4]
physicalRuntime_004a3d5d:
    FADDP ST(6), ST(0)
physicalRuntime_004a3d5f:
    FLD dword ptr [EAX + 0xc8]
physicalRuntime_004a3d65:
    FMUL ST(1), ST(0)
physicalRuntime_004a3d67:
    FXCH ST(1)
physicalRuntime_004a3d69:
    FADDP ST(6), ST(0)
physicalRuntime_004a3d6b:
    FXCH ST(5)
physicalRuntime_004a3d6d:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004a3d71:
    FLD dword ptr [EAX + 0xcc]
physicalRuntime_004a3d77:
    FMUL ST(6), ST(0)
physicalRuntime_004a3d79:
    FXCH ST(6)
physicalRuntime_004a3d7b:
    FADD dword ptr [ESP + 0x5c]
physicalRuntime_004a3d7f:
    FXCH ST(3)
physicalRuntime_004a3d81:
    FMUL dword ptr [EAX + 0xd0]
physicalRuntime_004a3d87:
    FADDP ST(3), ST(0)
physicalRuntime_004a3d89:
    FMUL dword ptr [EAX + 0xd4]
physicalRuntime_004a3d8f:
    FADDP ST(2), ST(0)
physicalRuntime_004a3d91:
    FXCH ST(1)
physicalRuntime_004a3d93:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_004a3d97:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_004a3d9b:
    FLD ST(0)
physicalRuntime_004a3d9d:
    FMULP ST(3), ST(0)
physicalRuntime_004a3d9f:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_004a3da3:
    FLD ST(0)
physicalRuntime_004a3da5:
    FMULP ST(3), ST(0)
physicalRuntime_004a3da7:
    FXCH ST(2)
physicalRuntime_004a3da9:
    FADDP ST(3), ST(0)
physicalRuntime_004a3dab:
    FLD ST(1)
physicalRuntime_004a3dad:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004a3db1:
    FLD ST(0)
physicalRuntime_004a3db3:
    FMUL dword ptr [EAX + 0xb0]
physicalRuntime_004a3db9:
    FADDP ST(5), ST(0)
physicalRuntime_004a3dbb:
    FLD ST(3)
physicalRuntime_004a3dbd:
    FXCH ST(5)
physicalRuntime_004a3dbf:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004a3dc3:
    FLD ST(2)
physicalRuntime_004a3dc5:
    FMUL dword ptr [EAX + 0xb4]
physicalRuntime_004a3dcb:
    FXCH ST(5)
physicalRuntime_004a3dcd:
    FMUL dword ptr [EAX + 0xb8]
physicalRuntime_004a3dd3:
    FADDP ST(5), ST(0)
physicalRuntime_004a3dd5:
    FLD ST(0)
physicalRuntime_004a3dd7:
    FMUL dword ptr [EAX + 0xbc]
physicalRuntime_004a3ddd:
    FADDP ST(5), ST(0)
physicalRuntime_004a3ddf:
    FLD ST(2)
physicalRuntime_004a3de1:
    FXCH ST(5)
physicalRuntime_004a3de3:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004a3de7:
    FXCH ST(2)
physicalRuntime_004a3de9:
    FMUL st(0), ST(6)
physicalRuntime_004a3deb:
    FXCH ST(4)
physicalRuntime_004a3ded:
    FMUL dword ptr [EAX + 0xc0]
physicalRuntime_004a3df3:
    FLD dword ptr [EAX + 0xc4]
physicalRuntime_004a3df9:
    FMUL ST(2), ST(0)
physicalRuntime_004a3dfb:
    FXCH ST(2)
physicalRuntime_004a3dfd:
    FADDP ST(1), ST(0)
physicalRuntime_004a3dff:
    FLD ST(2)
physicalRuntime_004a3e01:
    FMUL st(0), ST(6)
physicalRuntime_004a3e03:
    FADDP ST(1), ST(0)
physicalRuntime_004a3e05:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_004a3e09:
    FXCH ST(3)
physicalRuntime_004a3e0b:
    FADD dword ptr [ESP + 0x60]
physicalRuntime_004a3e0f:
    FXCH ST(2)
physicalRuntime_004a3e11:
    FMUL dword ptr [EAX + 0xd0]
physicalRuntime_004a3e17:
    FADDP ST(2), ST(0)
physicalRuntime_004a3e19:
    FMUL dword ptr [EAX + 0xd4]
physicalRuntime_004a3e1f:
    FADDP ST(1), ST(0)
physicalRuntime_004a3e21:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_004a3e25:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_004a3e29:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_004a3e2d:
    FMUL ST(2), ST(0)
physicalRuntime_004a3e2f:
    FLD dword ptr [EAX + 0xa8]
physicalRuntime_004a3e35:
    FMUL st(0), ST(2)
physicalRuntime_004a3e37:
    FLD dword ptr [EAX + 0xac]
physicalRuntime_004a3e3d:
    FMUL st(0), ST(2)
physicalRuntime_004a3e3f:
    FADDP ST(1), ST(0)
physicalRuntime_004a3e41:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004a3e45:
    FMUL ST(5), ST(0)
physicalRuntime_004a3e47:
    FLD dword ptr [EAX + 0xb0]
physicalRuntime_004a3e4d:
    FMUL st(0), ST(1)
physicalRuntime_004a3e4f:
    FADDP ST(2), ST(0)
physicalRuntime_004a3e51:
    FXCH ST(1)
physicalRuntime_004a3e53:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_004a3e57:
    FLD dword ptr [EAX + 0xb4]
physicalRuntime_004a3e5d:
    FMUL st(0), ST(3)
physicalRuntime_004a3e5f:
    FLD dword ptr [EAX + 0xb8]
physicalRuntime_004a3e65:
    FMUL st(0), ST(3)
physicalRuntime_004a3e67:
    FADDP ST(1), ST(0)
physicalRuntime_004a3e69:
    FLD dword ptr [EAX + 0xbc]
physicalRuntime_004a3e6f:
    FMUL st(0), ST(2)
physicalRuntime_004a3e71:
    FADDP ST(1), ST(0)
physicalRuntime_004a3e73:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004a3e77:
    FLD dword ptr [EAX + 0xc0]
physicalRuntime_004a3e7d:
    FMUL st(0), ST(3)
physicalRuntime_004a3e7f:
    FADDP ST(4), ST(0)
physicalRuntime_004a3e81:
    FXCH ST(4)
physicalRuntime_004a3e83:
    FADDP ST(3), ST(0)
physicalRuntime_004a3e85:
    FXCH ST(2)
physicalRuntime_004a3e87:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004a3e8b:
    FMULP ST(3), ST(0)
physicalRuntime_004a3e8d:
    FXCH ST(2)
physicalRuntime_004a3e8f:
    FADD dword ptr [ESP + 0x64]
physicalRuntime_004a3e93:
    FXCH ST(2)
physicalRuntime_004a3e95:
    FMUL dword ptr [EAX + 0xd0]
physicalRuntime_004a3e9b:
    FADDP ST(2), ST(0)
physicalRuntime_004a3e9d:
    FMUL dword ptr [EAX + 0xd4]
physicalRuntime_004a3ea3:
    FADDP ST(1), ST(0)
physicalRuntime_004a3ea5:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_004a3ea9:
    MOV EAX,dword ptr [ESP]
physicalRuntime_004a3eac:
    MOV EDX,dword ptr [ESP + 0x4]
physicalRuntime_004a3eb0:
    MOV dword ptr [ESP + 0x38],EAX
physicalRuntime_004a3eb4:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_004a3eb8:
    MOV dword ptr [ESP + 0x3c],EDX
physicalRuntime_004a3ebc:
    MOV dword ptr [ESP + 0x40],EAX
physicalRuntime_004a3ec0:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_004a3ec4:
    MOV dword ptr [ESP + 0x44],EAX
physicalRuntime_004a3ec8:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_004a3ecc:
    MOV dword ptr [ESP + 0x48],EAX
physicalRuntime_004a3ed0:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_004a3ed4:
    MOV dword ptr [ESP + 0x4c],EAX
physicalRuntime_004a3ed8:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_004a3edc:
    MOV dword ptr [ESP + 0x50],EAX
physicalRuntime_004a3ee0:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_004a3ee4:
    MOV dword ptr [ESP + 0x54],EAX
physicalRuntime_004a3ee8:
    MOV EAX,dword ptr [ESP + 0x20]
physicalRuntime_004a3eec:
    MOV dword ptr [ESP + 0x58],EAX
physicalRuntime_004a3ef0:
    MOV EAX,dword ptr [ESP + 0x24]
physicalRuntime_004a3ef4:
    MOV dword ptr [ESP + 0x5c],EAX
physicalRuntime_004a3ef8:
    MOV EAX,dword ptr [ESP + 0x28]
physicalRuntime_004a3efc:
    MOV dword ptr [ESP + 0x60],EAX
physicalRuntime_004a3f00:
    MOV EAX,dword ptr [ESP + 0x2c]
physicalRuntime_004a3f04:
    MOV dword ptr [ESP + 0x64],EAX
physicalRuntime_004a3f08:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_004a3f0c:
    MOV EDX,dword ptr [ESP + EBP*0x4 + 0x30]
physicalRuntime_004a3f10:
    ADD EDX,EDX
physicalRuntime_004a3f12:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_004a3f16:
    ADD EDX,EDX
physicalRuntime_004a3f18:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_004a3f1b:
    FSTP dword ptr [ESP + 0xc4]
physicalRuntime_004a3f22:
    ADD EAX,EDX
physicalRuntime_004a3f24:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_004a3f28:
    FSTP dword ptr [ESP + 0xcc]
physicalRuntime_004a3f2f:
    FLD dword ptr [ESP + EAX*0x1 + 0x38]
physicalRuntime_004a3f33:
    FLD ST(0)
physicalRuntime_004a3f35:
    FMUL st(0), ST(0)
physicalRuntime_004a3f37:
    FLD dword ptr [ESP + EAX*0x1 + 0x3c]
physicalRuntime_004a3f3b:
    FLD ST(0)
physicalRuntime_004a3f3d:
    FMUL st(0), ST(0)
physicalRuntime_004a3f3f:
    FLD dword ptr [ESP + EAX*0x1 + 0x40]
physicalRuntime_004a3f43:
    FXCH ST(1)
physicalRuntime_004a3f45:
    FADDP ST(3), ST(0)
physicalRuntime_004a3f47:
    FLD ST(0)
physicalRuntime_004a3f49:
    FMUL st(0), ST(0)
physicalRuntime_004a3f4b:
    FADDP ST(3), ST(0)
physicalRuntime_004a3f4d:
    FXCH ST(2)
physicalRuntime_004a3f4f:
    FSQRT
physicalRuntime_004a3f51:
    FLD dword ptr [physicalRuntimeConstant008fb00c]
physicalRuntime_004a3f57:
    FCOM ST(1)
physicalRuntime_004a3f59:
    FNSTSW AX
physicalRuntime_004a3f5b:
    SAHF
physicalRuntime_004a3f5c:
    JZ physicalRuntime_004a43a8
physicalRuntime_004a3f62:
    FXCH ST(1)
physicalRuntime_004a3f64:
    FDIV ST(4), ST(0)
physicalRuntime_004a3f66:
    FDIV ST(2), ST(0)
physicalRuntime_004a3f68:
    FDIVP ST(3), ST(0)
physicalRuntime_004a3f6a:
    FLD dword ptr [EBX + 0x548]
physicalRuntime_004a3f70:
    FCHS
physicalRuntime_004a3f72:
    CMP dword ptr [EBX + 0x1c0],0x0
physicalRuntime_004a3f79:
    FMUL dword ptr [ESP + EBP*0x4 + 0x68]
physicalRuntime_004a3f7d:
    MOV EBP,0x0
physicalRuntime_004a3f82:
    FMUL dword ptr [ESP + 0xd4]
physicalRuntime_004a3f89:
    FMUL ST(4), ST(0)
physicalRuntime_004a3f8b:
    FMUL ST(2), ST(0)
physicalRuntime_004a3f8d:
    FMULP ST(3), ST(0)
physicalRuntime_004a3f8f:
    JLE physicalRuntime_004a43ed
physicalRuntime_004a3f95:
    FLD ST(2)
physicalRuntime_004a3f97:
    FCHS
physicalRuntime_004a3f99:
    FLD ST(4)
physicalRuntime_004a3f9b:
    FCHS
physicalRuntime_004a3f9d:
    FLD ST(3)
physicalRuntime_004a3f9f:
    FCHS
physicalRuntime_004a3fa1:
    FSTP dword ptr [ESP + 0xc8]
physicalRuntime_004a3fa8:
    LEA EAX,[EBP + EBP*0x1]
physicalRuntime_004a3fac:
    ADD EAX,EAX
physicalRuntime_004a3fae:
    ADD EAX,EAX
physicalRuntime_004a3fb0:
    ADD EAX,EAX
physicalRuntime_004a3fb2:
    ADD EAX,EAX
physicalRuntime_004a3fb4:
    ADD EAX,EAX
physicalRuntime_004a3fb6:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_004a3fbd:
    FXCH ST(2)
physicalRuntime_004a3fbf:
    FSTP dword ptr [ESP + 0xc0]
physicalRuntime_004a3fc6:
    FXCH ST(3)
physicalRuntime_004a3fc8:
    FSTP dword ptr [ESP + 0xbc]
physicalRuntime_004a3fcf:
    FXCH ST(3)
physicalRuntime_004a3fd1:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_004a3fd8:
    FXCH ST(1)
physicalRuntime_004a3fda:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_004a3fe1:
    MOV EDX,dword ptr [EBX + 0x1c4]
physicalRuntime_004a3fe7:
    FLD ST(1)
physicalRuntime_004a3fe9:
    INC EBP
physicalRuntime_004a3fea:
    FLD dword ptr [EAX + EDX*0x1 + 0x20]
physicalRuntime_004a3fee:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_004a3ff5:
    FSUBR st(0), ST(1)
physicalRuntime_004a3ff7:
    FLD dword ptr [EAX + EDX*0x1 + 0x24]
physicalRuntime_004a3ffb:
    FSUB dword ptr [ESP + 0xc4]
physicalRuntime_004a4002:
    FMUL ST(3), ST(0)
physicalRuntime_004a4004:
    FLD dword ptr [EAX + EDX*0x1 + 0x28]
physicalRuntime_004a4008:
    FSUB dword ptr [ESP + 0xcc]
physicalRuntime_004a400f:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_004a4016:
    FMUL st(0), ST(1)
physicalRuntime_004a4018:
    FADDP ST(5), ST(0)
physicalRuntime_004a401a:
    FLD ST(5)
physicalRuntime_004a401c:
    FMUL st(0), ST(3)
physicalRuntime_004a401e:
    FXCH ST(4)
physicalRuntime_004a4020:
    FADDP ST(5), ST(0)
physicalRuntime_004a4022:
    FMUL dword ptr [ESP + 0xb4]
physicalRuntime_004a4029:
    FADDP ST(3), ST(0)
physicalRuntime_004a402b:
    FXCH ST(1)
physicalRuntime_004a402d:
    FMUL dword ptr [ESP + 0xc8]
physicalRuntime_004a4034:
    FXCH ST(1)
physicalRuntime_004a4036:
    FMUL dword ptr [ESP + 0xbc]
physicalRuntime_004a403d:
    FADDP ST(1), ST(0)
physicalRuntime_004a403f:
    FXCH ST(2)
physicalRuntime_004a4041:
    FSTP dword ptr [EAX + EDX*0x1 + 0x20]
physicalRuntime_004a4045:
    FADD dword ptr [EAX + EDX*0x1 + 0x24]
physicalRuntime_004a4049:
    FSTP dword ptr [EAX + EDX*0x1 + 0x24]
physicalRuntime_004a404d:
    FADD dword ptr [EAX + EDX*0x1 + 0x28]
physicalRuntime_004a4051:
    FSTP dword ptr [EAX + EDX*0x1 + 0x28]
physicalRuntime_004a4055:
    ADD EAX,0x40
physicalRuntime_004a4058:
    CMP EBP,dword ptr [EBX + 0x1c0]
physicalRuntime_004a405e:
    JL physicalRuntime_004a3fe1
physicalRuntime_004a4060:
    FSTP ST(1)
physicalRuntime_004a4062:
    FSTP ST(0)
physicalRuntime_004a4064:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_004a406b:
    INC EBP
physicalRuntime_004a406c:
    CMP EBP,0x2
physicalRuntime_004a406f:
    JL physicalRuntime_004a3cbf
physicalRuntime_004a4075:
    FSTP ST(0)
physicalRuntime_004a4077:
    MOV EAX,dword ptr [EBX + 0x2a8]
physicalRuntime_004a407d:
    MOV EDX,dword ptr [EBX + 0x380]
physicalRuntime_004a4083:
    MOV EBP,dword ptr [EBX + 0x388]
physicalRuntime_004a4089:
    FLD dword ptr [EBX + 0x38c]
physicalRuntime_004a408f:
    FSUB dword ptr [EDX + EBP*0x4]
physicalRuntime_004a4092:
    FADD dword ptr [EBX + 0x2a8]
physicalRuntime_004a4098:
    FSTP dword ptr [EBX + 0x38c]
physicalRuntime_004a409e:
    MOV dword ptr [EDX + EBP*0x4],EAX
physicalRuntime_004a40a1:
    MOV EAX,dword ptr [EBX + 0x388]
physicalRuntime_004a40a7:
    INC EAX
physicalRuntime_004a40a8:
    CMP EAX,dword ptr [EBX + 0x384]
physicalRuntime_004a40ae:
    JL physicalRuntime_004a40bc
physicalRuntime_004a40b0:
    MOV dword ptr [EBX + 0x388],0x0
physicalRuntime_004a40ba:
    JMP physicalRuntime_004a40c2
physicalRuntime_004a40bc:
    MOV dword ptr [EBX + 0x388],EAX
physicalRuntime_004a40c2:
    FLD dword ptr [EBX + 0x2a8]
physicalRuntime_004a40c8:
    XOR EAX,EAX
physicalRuntime_004a40ca:
    MOV dword ptr [ESP + 0x70],EAX
physicalRuntime_004a40ce:
    MOV dword ptr [ESP + 0x74],EAX
physicalRuntime_004a40d2:
    MOV dword ptr [ESP + 0x78],EAX
physicalRuntime_004a40d6:
    MOV dword ptr [ESP + 0x7c],EAX
physicalRuntime_004a40da:
    MOV dword ptr [ESP + 0x80],EAX
physicalRuntime_004a40e1:
    MOV dword ptr [ESP + 0x84],EAX
physicalRuntime_004a40e8:
    MOV dword ptr [ESP + 0x88],EAX
physicalRuntime_004a40ef:
    MOV dword ptr [ESP + 0x8c],EAX
physicalRuntime_004a40f6:
    MOV dword ptr [ESP + 0x90],EAX
physicalRuntime_004a40fd:
    MOV EDX,0x3f800000
physicalRuntime_004a4102:
    MOV dword ptr [ESP + 0x80],EDX
physicalRuntime_004a4109:
    FLD dword ptr [physicalRuntimeConstant008fb00c]
physicalRuntime_004a410f:
    FCOM ST(1)
physicalRuntime_004a4111:
    FNSTSW AX
physicalRuntime_004a4113:
    SAHF
physicalRuntime_004a4114:
    JZ physicalRuntime_004a43cb
physicalRuntime_004a411a:
    FXCH ST(1)
physicalRuntime_004a411c:
    FSINCOS
physicalRuntime_004a411e:
    FST dword ptr [ESP + 0x70]
physicalRuntime_004a4122:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_004a4129:
    FST dword ptr [ESP + 0x78]
physicalRuntime_004a412d:
    FCHS
physicalRuntime_004a412f:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_004a4136:
    XOR ECX,ECX
physicalRuntime_004a4138:
    LEA EBP,[EBX + 0x4b4]
physicalRuntime_004a413e:
    MOV EAX,dword ptr [EBP + 0x4]
physicalRuntime_004a4141:
    TEST EAX,EAX
physicalRuntime_004a4143:
    JLE physicalRuntime_004a42ab
physicalRuntime_004a4149:
    FLD dword ptr [physicalRuntimeConstant008fb014]
physicalRuntime_004a414f:
    LEA EAX,[ECX + ECX*0x4]
physicalRuntime_004a4152:
    ADD EAX,EAX
physicalRuntime_004a4154:
    ADD EAX,EAX
physicalRuntime_004a4156:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_004a4159:
    ADD EDX,EDX
physicalRuntime_004a415b:
    ADD EDX,EDX
physicalRuntime_004a415d:
    ADD EDX,EDX
physicalRuntime_004a415f:
    SUB EDX,EAX
physicalRuntime_004a4161:
    MOV dword ptr [ESP + 0xd0],ESI
physicalRuntime_004a4168:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_004a416f:
    MOV ESI,dword ptr [EBP + 0x8]
physicalRuntime_004a4172:
    MOVZX EAX,byte ptr [EDX + ESI*0x1 + 0x114]
physicalRuntime_004a417a:
    TEST EAX,EAX
physicalRuntime_004a417c:
    JZ physicalRuntime_004a423f
physicalRuntime_004a4182:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_004a4186:
    FMUL dword ptr [EDX + ESI*0x1 + 0x108]
physicalRuntime_004a418d:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_004a4191:
    FMUL dword ptr [EDX + ESI*0x1 + 0x10c]
physicalRuntime_004a4198:
    FADDP ST(1), ST(0)
physicalRuntime_004a419a:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_004a41a1:
    FMUL dword ptr [EDX + ESI*0x1 + 0x110]
physicalRuntime_004a41a8:
    FADDP ST(1), ST(0)
physicalRuntime_004a41aa:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_004a41b1:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_004a41b5:
    FMUL dword ptr [EDX + ESI*0x1 + 0x108]
physicalRuntime_004a41bc:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_004a41c3:
    FMUL dword ptr [EDX + ESI*0x1 + 0x10c]
physicalRuntime_004a41ca:
    FADDP ST(1), ST(0)
physicalRuntime_004a41cc:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_004a41d3:
    FMUL dword ptr [EDX + ESI*0x1 + 0x110]
physicalRuntime_004a41da:
    FADDP ST(1), ST(0)
physicalRuntime_004a41dc:
    FSTP dword ptr [ESP + 0x98]
physicalRuntime_004a41e3:
    FLD dword ptr [ESP + 0x78]
physicalRuntime_004a41e7:
    FMUL dword ptr [EDX + ESI*0x1 + 0x108]
physicalRuntime_004a41ee:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_004a41f5:
    FMUL dword ptr [EDX + ESI*0x1 + 0x10c]
physicalRuntime_004a41fc:
    FADDP ST(1), ST(0)
physicalRuntime_004a41fe:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_004a4205:
    FMUL dword ptr [EDX + ESI*0x1 + 0x110]
physicalRuntime_004a420c:
    FADDP ST(1), ST(0)
physicalRuntime_004a420e:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_004a4215:
    MOV EAX,dword ptr [ESP + 0x94]
physicalRuntime_004a421c:
    MOV dword ptr [EDX + ESI*0x1 + 0xf0],EAX
physicalRuntime_004a4223:
    MOV EAX,dword ptr [ESP + 0x98]
physicalRuntime_004a422a:
    MOV dword ptr [EDX + ESI*0x1 + 0xf4],EAX
physicalRuntime_004a4231:
    MOV EAX,dword ptr [ESP + 0x9c]
physicalRuntime_004a4238:
    MOV dword ptr [EDX + ESI*0x1 + 0xf8],EAX
physicalRuntime_004a423f:
    FLD dword ptr [EDX + ESI*0x1 + 0xd4]
physicalRuntime_004a4246:
    FMUL st(0), ST(1)
physicalRuntime_004a4248:
    INC ECX
physicalRuntime_004a4249:
    FADD dword ptr [EDX + ESI*0x1 + 0xcc]
physicalRuntime_004a4250:
    FDIV st(0), ST(2)
physicalRuntime_004a4252:
    FLD ST(0)
physicalRuntime_004a4254:
    FNSTCW word ptr [ESP + 0xa0]
physicalRuntime_004a425b:
    MOVZX EAX,word ptr [ESP + 0xa0]
physicalRuntime_004a4263:
    AND EAX,0xfffff3ff
physicalRuntime_004a4268:
    OR EAX,0x400
physicalRuntime_004a426d:
    MOV dword ptr [ESP + 0xa8],EAX
physicalRuntime_004a4274:
    FLDCW word ptr [ESP + 0xa8]
physicalRuntime_004a427b:
    FRNDINT
physicalRuntime_004a427d:
    FLDCW word ptr [ESP + 0xa0]
physicalRuntime_004a4284:
    FSUBP ST(1), ST(0)
physicalRuntime_004a4286:
    FMUL st(0), ST(2)
physicalRuntime_004a4288:
    FSTP dword ptr [EDX + ESI*0x1 + 0xcc]
physicalRuntime_004a428f:
    ADD EDX,0x12c
physicalRuntime_004a4295:
    MOV EAX,dword ptr [EBP + 0x4]
physicalRuntime_004a4298:
    CMP ECX,EAX
physicalRuntime_004a429a:
    JL physicalRuntime_004a416f
physicalRuntime_004a42a0:
    FSTP ST(1)
physicalRuntime_004a42a2:
    FSTP ST(0)
physicalRuntime_004a42a4:
    MOV ESI,dword ptr [ESP + 0xd0]
physicalRuntime_004a42ab:
    XOR EDX,EDX
physicalRuntime_004a42ad:
    TEST EAX,EAX
physicalRuntime_004a42af:
    JLE physicalRuntime_004a42db
physicalRuntime_004a42b1:
    FSTP ST(0)
physicalRuntime_004a42b3:
    MOV dword ptr [ESP + 0xd0],ESI
physicalRuntime_004a42ba:
    MOV ESI,EDX
physicalRuntime_004a42bc:
    MOV EDX,dword ptr [EBX]
physicalRuntime_004a42be:
    XOR EAX,EAX
physicalRuntime_004a42c0:
    MOV ECX,EBX
physicalRuntime_004a42c2:
    PUSH EAX
physicalRuntime_004a42c3:
    PUSH EAX
physicalRuntime_004a42c4:
    PUSH ESI
physicalRuntime_004a42c5:
    CALL dword ptr [EDX + 0x38]
physicalRuntime_004a42c8:
    INC ESI
physicalRuntime_004a42c9:
    CMP ESI,dword ptr [EBP + 0x4]
physicalRuntime_004a42cc:
    JL physicalRuntime_004a42bc
physicalRuntime_004a42ce:
    MOV ESI,dword ptr [ESP + 0xd0]
physicalRuntime_004a42d5:
    FLD dword ptr [physicalRuntimeConstant008fb00c]
physicalRuntime_004a42db:
    FST dword ptr [EBX + 0x5a8]
physicalRuntime_004a42e1:
    XOR EDX,EDX
physicalRuntime_004a42e3:
    FST dword ptr [EBX + 0x344]
physicalRuntime_004a42e9:
    MOV dword ptr [EBX + 0x348],0x0
physicalRuntime_004a42f3:
    FLD dword ptr [EBX + 0x168]
physicalRuntime_004a42f9:
    FMUL st(0), ST(0)
physicalRuntime_004a42fb:
    FLD dword ptr [EBX + 0x16c]
physicalRuntime_004a4301:
    FMUL st(0), ST(0)
physicalRuntime_004a4303:
    FADDP ST(1), ST(0)
physicalRuntime_004a4305:
    FLD dword ptr [EBX + 0x170]
physicalRuntime_004a430b:
    FMUL st(0), ST(0)
physicalRuntime_004a430d:
    FADDP ST(1), ST(0)
physicalRuntime_004a430f:
    FSQRT
physicalRuntime_004a4311:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_004a4318:
    FMULP ST(1), ST(0)
physicalRuntime_004a431a:
    FST dword ptr [ESP + 0xb0]
physicalRuntime_004a4321:
    FLD dword ptr [EBX + 0x484]
physicalRuntime_004a4327:
    FADD st(0), ST(1)
physicalRuntime_004a4329:
    FSTP dword ptr [EBX + 0x484]
physicalRuntime_004a432f:
    FLD dword ptr [EBX + 0x488]
physicalRuntime_004a4335:
    FADDP ST(1), ST(0)
physicalRuntime_004a4337:
    FSTP dword ptr [EBX + 0x488]
physicalRuntime_004a433d:
    CMP dword ptr [EBP + 0x4],0x0
physicalRuntime_004a4341:
    JLE physicalRuntime_004a43fa
physicalRuntime_004a4347:
    LEA ECX,[EDX + EDX*0x4]
physicalRuntime_004a434a:
    ADD ECX,ECX
physicalRuntime_004a434c:
    ADD ECX,ECX
physicalRuntime_004a434e:
    LEA EAX,[ECX + ECX*0x1]
physicalRuntime_004a4351:
    ADD EAX,EAX
physicalRuntime_004a4353:
    ADD EAX,EAX
physicalRuntime_004a4355:
    ADD EAX,EAX
physicalRuntime_004a4357:
    SUB EAX,ECX
physicalRuntime_004a4359:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_004a4360:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_004a4363:
    INC EDX
physicalRuntime_004a4364:
    FXCH ST(1)
physicalRuntime_004a4366:
    FST dword ptr [EAX + ECX*0x1]
physicalRuntime_004a4369:
    MOV EBX,dword ptr [EBP + 0x8]
physicalRuntime_004a436c:
    FLD dword ptr [EAX + EBX*0x1 + 0x11c]
physicalRuntime_004a4373:
    FADD st(0), ST(2)
physicalRuntime_004a4375:
    FSTP dword ptr [EAX + EBX*0x1 + 0x11c]
physicalRuntime_004a437c:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_004a437f:
    FLD dword ptr [EAX + ECX*0x1 + 0x120]
physicalRuntime_004a4386:
    FADD st(0), ST(2)
physicalRuntime_004a4388:
    FSTP dword ptr [EAX + ECX*0x1 + 0x120]
physicalRuntime_004a438f:
    ADD EAX,0x12c
physicalRuntime_004a4394:
    CMP EDX,dword ptr [EBP + 0x4]
physicalRuntime_004a4397:
    FXCH ST(1)
physicalRuntime_004a4399:
    JL physicalRuntime_004a4360
physicalRuntime_004a439b:
    FSTP ST(1)
physicalRuntime_004a439d:
    FSTP ST(0)
physicalRuntime_004a439f:
    ADD ESP,0xd8
physicalRuntime_004a43a5:
    POP EBX
physicalRuntime_004a43a6:
    POP EBP
physicalRuntime_004a43a7:
    RET
physicalRuntime_004a43a8:
    FSTP ST(3)
physicalRuntime_004a43aa:
    FSTP ST(3)
physicalRuntime_004a43ac:
    FSTP ST(0)
physicalRuntime_004a43ae:
    FSTP ST(1)
physicalRuntime_004a43b0:
    FLD dword ptr [physicalRuntimeConstant008fb00c]
physicalRuntime_004a43b6:
    FLD dword ptr [physicalRuntimeConstant008fb00c]
physicalRuntime_004a43bc:
    FLD dword ptr [physicalRuntimeConstant008fb00c]
physicalRuntime_004a43c2:
    FXCH ST(2)
physicalRuntime_004a43c4:
    FXCH ST(3)
physicalRuntime_004a43c6:
    JMP physicalRuntime_004a3f6a
physicalRuntime_004a43cb:
    FSTP ST(1)
physicalRuntime_004a43cd:
    MOV dword ptr [ESP + 0x70],EDX
physicalRuntime_004a43d1:
    MOV dword ptr [ESP + 0x90],EDX
physicalRuntime_004a43d8:
    JMP physicalRuntime_004a4136
physicalRuntime_004a43dd:
    XOR EDX,EDX
physicalRuntime_004a43df:
    JMP physicalRuntime_004a3bae
physicalRuntime_004a43e4:
    FSTP ST(1)
physicalRuntime_004a43e6:
    FSTP ST(0)
physicalRuntime_004a43e8:
    JMP physicalRuntime_004a3c99
physicalRuntime_004a43ed:
    FSTP ST(2)
physicalRuntime_004a43ef:
    FSTP ST(2)
physicalRuntime_004a43f1:
    FSTP ST(1)
physicalRuntime_004a43f3:
    FSTP ST(1)
physicalRuntime_004a43f5:
    JMP physicalRuntime_004a406b
physicalRuntime_004a43fa:
    FSTP ST(0)
physicalRuntime_004a43fc:
    JMP physicalRuntime_004a439f
