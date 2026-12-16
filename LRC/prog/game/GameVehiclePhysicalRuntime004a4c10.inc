//Complete original004a4c10; recovery\native\output\garage_physical_runtime_helper_owners\function_004a4c10.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a4c10:
    PUSH EDI
physicalRuntime_004a4c11:
    PUSH ESI
physicalRuntime_004a4c12:
    PUSH EBP
physicalRuntime_004a4c13:
    PUSH EBX
physicalRuntime_004a4c14:
    SUB ESP,0xbc
physicalRuntime_004a4c1a:
    MOV ESI,ECX
physicalRuntime_004a4c1c:
    MOV ECX,offset physicalRuntimeText009ca970
physicalRuntime_004a4c21:
    CALL physicalRuntimeDependency006b7c18
physicalRuntime_004a4c26:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_004a4c2a:
    MOV EDX,dword ptr [ESI]
physicalRuntime_004a4c2c:
    LEA EAX,[ESP + 0x1c]
physicalRuntime_004a4c30:
    MOV ECX,ESI
physicalRuntime_004a4c32:
    PUSH EAX
physicalRuntime_004a4c33:
    CALL dword ptr [EDX]
physicalRuntime_004a4c35:
    MOV EBP,dword ptr [ESP + 0x34]
physicalRuntime_004a4c39:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_004a4c3d:
    MOV EDX,dword ptr [ESP + 0x3c]
physicalRuntime_004a4c41:
    MOV dword ptr [ESP + 0xa0],EBP
physicalRuntime_004a4c48:
    MOV EBX,dword ptr [ESI + 0x78c]
physicalRuntime_004a4c4e:
    MOV ECX,dword ptr [ESI + 0x180]
physicalRuntime_004a4c54:
    MOV dword ptr [ESP + 0xa4],EAX
physicalRuntime_004a4c5b:
    MOV EAX,dword ptr [ESI + 0x188]
physicalRuntime_004a4c61:
    FLDZ
physicalRuntime_004a4c63:
    MOV dword ptr [ESP + 0xa8],EDX
physicalRuntime_004a4c6a:
    MOV EBP,dword ptr [EBX + 0x24]
physicalRuntime_004a4c6d:
    MOV EDX,dword ptr [ESI + 0x184]
physicalRuntime_004a4c73:
    FLD dword ptr [EBX + 0x2c]
physicalRuntime_004a4c76:
    MOV EBX,0x1f4
physicalRuntime_004a4c7b:
    MOV dword ptr [ESP + 0xac],ECX
physicalRuntime_004a4c82:
    MOV dword ptr [ESP + 0xb0],EDX
physicalRuntime_004a4c89:
    MOV dword ptr [ESP + 0xb4],EAX
physicalRuntime_004a4c90:
    FXCH ST(1)
physicalRuntime_004a4c92:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004a4c96:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004a4c9a:
    JMP physicalRuntime_004a4cb1
physicalRuntime_004a4c9c:
    MOV ECX,dword ptr [ESP + 0xac]
physicalRuntime_004a4ca3:
    MOV EDX,dword ptr [ESP + 0xb0]
physicalRuntime_004a4caa:
    MOV EAX,dword ptr [ESP + 0xb4]
physicalRuntime_004a4cb1:
    MOV dword ptr [ESP + 0x58],ECX
physicalRuntime_004a4cb5:
    LEA EDI,[ESP + 0x58]
physicalRuntime_004a4cb9:
    MOV ECX,EBP
physicalRuntime_004a4cbb:
    MOV dword ptr [ESP + 0x5c],EDX
physicalRuntime_004a4cbf:
    LEA EDX,[ESP + 0xac]
physicalRuntime_004a4cc6:
    MOV dword ptr [ESP + 0x60],EAX
physicalRuntime_004a4cca:
    LEA EAX,[ESP + 0x88]
physicalRuntime_004a4cd1:
    PUSH EAX
physicalRuntime_004a4cd2:
    PUSH EDX
physicalRuntime_004a4cd3:
    PUSH EDI
physicalRuntime_004a4cd4:
    CALL physicalRuntimeDependency0043d400
physicalRuntime_004a4cd9:
    LEA EDX,[ESP + 0x7c]
physicalRuntime_004a4cdd:
    MOV ECX,EBP
physicalRuntime_004a4cdf:
    PUSH dword ptr [ESP + 0x88]
physicalRuntime_004a4ce6:
    PUSH EAX
physicalRuntime_004a4ce7:
    PUSH EDX
physicalRuntime_004a4ce8:
    CALL physicalRuntimeDependency0043d11c
physicalRuntime_004a4ced:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_004a4cf1:
    FLD ST(0)
physicalRuntime_004a4cf3:
    FMUL st(0), ST(0)
physicalRuntime_004a4cf5:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_004a4cfc:
    FLD ST(0)
physicalRuntime_004a4cfe:
    FMUL st(0), ST(0)
physicalRuntime_004a4d00:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_004a4d07:
    FXCH ST(1)
physicalRuntime_004a4d09:
    FADDP ST(3), ST(0)
physicalRuntime_004a4d0b:
    FLD ST(0)
physicalRuntime_004a4d0d:
    FMUL st(0), ST(0)
physicalRuntime_004a4d0f:
    FADDP ST(3), ST(0)
physicalRuntime_004a4d11:
    FXCH ST(2)
physicalRuntime_004a4d13:
    FSQRT
physicalRuntime_004a4d15:
    FLD dword ptr [physicalRuntimeConstant008fb030]
physicalRuntime_004a4d1b:
    FCOM ST(1)
physicalRuntime_004a4d1d:
    FNSTSW AX
physicalRuntime_004a4d1f:
    SAHF
physicalRuntime_004a4d20:
    JZ physicalRuntime_004a4f84
physicalRuntime_004a4d26:
    FXCH ST(1)
physicalRuntime_004a4d28:
    FDIV ST(4), ST(0)
physicalRuntime_004a4d2a:
    FDIV ST(2), ST(0)
physicalRuntime_004a4d2c:
    FDIVP ST(3), ST(0)
physicalRuntime_004a4d2e:
    FXCH ST(3)
physicalRuntime_004a4d30:
    FST dword ptr [ESP + 0xa0]
physicalRuntime_004a4d37:
    MOV EDI,0x1
physicalRuntime_004a4d3c:
    MOV EAX,0xffffffff
physicalRuntime_004a4d41:
    FXCH ST(1)
physicalRuntime_004a4d43:
    FST dword ptr [ESP + 0xa4]
physicalRuntime_004a4d4a:
    FXCH ST(2)
physicalRuntime_004a4d4c:
    FST dword ptr [ESP + 0xa8]
physicalRuntime_004a4d53:
    MOV dword ptr [ESP + 0xc],EBP
physicalRuntime_004a4d57:
    MOV EBP,EAX
physicalRuntime_004a4d59:
    MOV dword ptr [ESP + 0x10],ESI
physicalRuntime_004a4d5d:
    MOV ESI,dword ptr [ESP + 0x8]
physicalRuntime_004a4d61:
    FXCH ST(1)
physicalRuntime_004a4d63:
    FXCH ST(3)
physicalRuntime_004a4d65:
    JMP physicalRuntime_004a4d82
physicalRuntime_004a4d67:
    FLD dword ptr [ESP + 0xa0]
physicalRuntime_004a4d6e:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_004a4d75:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_004a4d7c:
    FLD dword ptr [physicalRuntimeConstant008fb030]
physicalRuntime_004a4d82:
    MOV dword ptr [ESP + 0x9c],0x42c80000
physicalRuntime_004a4d8d:
    LEA ECX,[ESP + 0x9c]
physicalRuntime_004a4d94:
    LEA EDX,[ESP + 0x98]
physicalRuntime_004a4d9b:
    FLD dword ptr [physicalRuntimeConstant008fb038]
physicalRuntime_004a4da1:
    FMUL ST(4), ST(0)
physicalRuntime_004a4da3:
    FMUL ST(3), ST(0)
physicalRuntime_004a4da5:
    FMULP ST(2), ST(0)
physicalRuntime_004a4da7:
    MOV dword ptr [ESP],EBP
physicalRuntime_004a4daa:
    FILD dword ptr [ESP]
physicalRuntime_004a4dad:
    FMUL ST(4), ST(0)
physicalRuntime_004a4daf:
    FMUL ST(3), ST(0)
physicalRuntime_004a4db1:
    FMULP ST(2), ST(0)
physicalRuntime_004a4db3:
    FXCH ST(3)
physicalRuntime_004a4db5:
    FADD dword ptr [ESP + 0xac]
physicalRuntime_004a4dbc:
    FXCH ST(2)
physicalRuntime_004a4dbe:
    FADD dword ptr [ESP + 0xb0]
physicalRuntime_004a4dc5:
    FXCH ST(2)
physicalRuntime_004a4dc7:
    FADD st(0), ST(3)
physicalRuntime_004a4dc9:
    FXCH ST(1)
physicalRuntime_004a4dcb:
    FADD dword ptr [ESP + 0xb4]
physicalRuntime_004a4dd2:
    FADD st(0), ST(3)
physicalRuntime_004a4dd4:
    FXCH ST(2)
physicalRuntime_004a4dd6:
    FADD dword ptr [physicalRuntimeConstant008fb03c]
physicalRuntime_004a4ddc:
    FXCH ST(1)
physicalRuntime_004a4dde:
    FSTP dword ptr [ESP + 0x70]
physicalRuntime_004a4de2:
    FSTP dword ptr [ESP + 0x74]
physicalRuntime_004a4de6:
    FSTP dword ptr [ESP + 0x78]
physicalRuntime_004a4dea:
    FST dword ptr [ESP + 0x64]
physicalRuntime_004a4dee:
    MOV dword ptr [ESP + 0x68],0xbf800000
physicalRuntime_004a4df6:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_004a4dfa:
    PUSH EDX
physicalRuntime_004a4dfb:
    PUSH ECX
physicalRuntime_004a4dfc:
    LEA ECX,[ESP + 0x78]
physicalRuntime_004a4e00:
    LEA EDX,[ESP + 0x6c]
physicalRuntime_004a4e04:
    CALL physicalRuntimeDependency00467c48
physicalRuntime_004a4e09:
    TEST EBP,EBP
physicalRuntime_004a4e0b:
    JNZ physicalRuntime_004a4e18
physicalRuntime_004a4e0d:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_004a4e14:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004a4e18:
    MOVZX EAX,AL
physicalRuntime_004a4e1b:
    TEST EAX,EAX
physicalRuntime_004a4e1d:
    JZ physicalRuntime_004a4f7a
physicalRuntime_004a4e23:
    CMP ESI,dword ptr [ESP + 0x98]
physicalRuntime_004a4e2a:
    JZ physicalRuntime_004a4f6b
physicalRuntime_004a4e30:
    INC EBP
physicalRuntime_004a4e31:
    CMP EBP,0x1
physicalRuntime_004a4e34:
    JLE physicalRuntime_004a4d67
physicalRuntime_004a4e3a:
    MOV EBP,dword ptr [ESP + 0xc]
physicalRuntime_004a4e3e:
    MOV ESI,dword ptr [ESP + 0x10]
physicalRuntime_004a4e42:
    TEST EDI,EDI
physicalRuntime_004a4e44:
    JZ physicalRuntime_004a4e57
physicalRuntime_004a4e46:
    MOV ECX,ESI
physicalRuntime_004a4e48:
    LEA EDX,[ESP + 0xac]
physicalRuntime_004a4e4f:
    CALL Native004a4fa8
physicalRuntime_004a4e54:
    MOVZX EDI,AL
physicalRuntime_004a4e57:
    TEST EDI,EDI
physicalRuntime_004a4e59:
    JNZ physicalRuntime_004a4f49
physicalRuntime_004a4e5f:
    MOV EDI,0x14
physicalRuntime_004a4e64:
    FLD dword ptr [physicalRuntimeConstant008fb040]
physicalRuntime_004a4e6a:
    LEA ECX,[ESP + 0xac]
physicalRuntime_004a4e71:
    LEA EDX,[ESP + 0x8c]
physicalRuntime_004a4e78:
    FLD dword ptr [ESP + 0xa0]
physicalRuntime_004a4e7f:
    FMUL st(0), ST(1)
physicalRuntime_004a4e81:
    LEA EAX,[ESP + 0xb8]
physicalRuntime_004a4e88:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_004a4e8f:
    FMUL st(0), ST(2)
physicalRuntime_004a4e91:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_004a4e98:
    FMULP ST(3), ST(0)
physicalRuntime_004a4e9a:
    FXCH ST(1)
physicalRuntime_004a4e9c:
    FADD dword ptr [ESP + 0xac]
physicalRuntime_004a4ea3:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_004a4eaa:
    FADD dword ptr [ESP + 0xb0]
physicalRuntime_004a4eb1:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_004a4eb8:
    FADD dword ptr [ESP + 0xb4]
physicalRuntime_004a4ebf:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_004a4ec6:
    PUSH EAX
physicalRuntime_004a4ec7:
    PUSH EDX
physicalRuntime_004a4ec8:
    PUSH ECX
physicalRuntime_004a4ec9:
    MOV ECX,EBP
physicalRuntime_004a4ecb:
    CALL physicalRuntimeDependency0043d400
physicalRuntime_004a4ed0:
    DEC EDI
physicalRuntime_004a4ed1:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_004a4ed8:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004a4edc:
    FSUBR st(0), ST(1)
physicalRuntime_004a4ede:
    FABS
physicalRuntime_004a4ee0:
    FCOMP dword ptr [physicalRuntimeConstant008fb038]
physicalRuntime_004a4ee6:
    FNSTSW AX
physicalRuntime_004a4ee8:
    SAHF
physicalRuntime_004a4ee9:
    JNC physicalRuntime_004a4ef6
physicalRuntime_004a4eeb:
    TEST EDI,EDI
physicalRuntime_004a4eed:
    JZ physicalRuntime_004a4ef6
physicalRuntime_004a4eef:
    FSTP ST(0)
physicalRuntime_004a4ef1:
    JMP physicalRuntime_004a4e64
physicalRuntime_004a4ef6:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004a4efa:
    DEC EBX
physicalRuntime_004a4efb:
    JNZ physicalRuntime_004a4c9c
physicalRuntime_004a4f01:
    LEA EAX,[ESP + 0xa0]
physicalRuntime_004a4f08:
    MOV ECX,ESI
physicalRuntime_004a4f0a:
    PUSH EAX
physicalRuntime_004a4f0b:
    LEA EDX,[ESP + 0xb0]
physicalRuntime_004a4f12:
    CALL Native004a4950
physicalRuntime_004a4f17:
    LEA EBX,[ESP + 0xac]
physicalRuntime_004a4f1e:
    LEA EDX,[ESP + 0x4c]
physicalRuntime_004a4f22:
    MOV EAX,dword ptr [ESI + 0x78c]
physicalRuntime_004a4f28:
    ADD EAX,0x2c
physicalRuntime_004a4f2b:
    MOV ECX,EBP
physicalRuntime_004a4f2d:
    PUSH EAX
physicalRuntime_004a4f2e:
    PUSH EDX
physicalRuntime_004a4f2f:
    PUSH EBX
physicalRuntime_004a4f30:
    CALL physicalRuntimeDependency0043d400
physicalRuntime_004a4f35:
    MOV EDX,dword ptr [ESI + 0x78c]
physicalRuntime_004a4f3b:
    MOV dword ptr [EDX + 0x28],EAX
physicalRuntime_004a4f3e:
    ADD ESP,0xbc
physicalRuntime_004a4f44:
    POP EBX
physicalRuntime_004a4f45:
    POP EBP
physicalRuntime_004a4f46:
    POP ESI
physicalRuntime_004a4f47:
    POP EDI
physicalRuntime_004a4f48:
    RET
physicalRuntime_004a4f49:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a4f4d:
    FLD dword ptr [physicalRuntimeConstant008fb044]
physicalRuntime_004a4f53:
    FADD dword ptr [ESP + 0xb0]
physicalRuntime_004a4f5a:
    FADD dword ptr [ESI + 0x55c]
physicalRuntime_004a4f60:
    FSUBRP ST(1), ST(0)
physicalRuntime_004a4f62:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_004a4f69:
    JMP physicalRuntime_004a4f01
physicalRuntime_004a4f6b:
    MOV EBP,dword ptr [ESP + 0xc]
physicalRuntime_004a4f6f:
    MOV ESI,dword ptr [ESP + 0x10]
physicalRuntime_004a4f73:
    XOR EDI,EDI
physicalRuntime_004a4f75:
    JMP physicalRuntime_004a4e42
physicalRuntime_004a4f7a:
    MOV EBP,dword ptr [ESP + 0xc]
physicalRuntime_004a4f7e:
    MOV ESI,dword ptr [ESP + 0x10]
physicalRuntime_004a4f82:
    JMP physicalRuntime_004a4f73
physicalRuntime_004a4f84:
    FSTP ST(3)
physicalRuntime_004a4f86:
    FSTP ST(1)
physicalRuntime_004a4f88:
    FSTP ST(2)
physicalRuntime_004a4f8a:
    FSTP ST(1)
physicalRuntime_004a4f8c:
    FLD dword ptr [physicalRuntimeConstant008fb030]
physicalRuntime_004a4f92:
    FLD dword ptr [physicalRuntimeConstant008fb030]
physicalRuntime_004a4f98:
    FLD dword ptr [physicalRuntimeConstant008fb030]
physicalRuntime_004a4f9e:
    FXCH ST(2)
physicalRuntime_004a4fa0:
    FXCH ST(3)
physicalRuntime_004a4fa2:
    JMP physicalRuntime_004a4d2e
