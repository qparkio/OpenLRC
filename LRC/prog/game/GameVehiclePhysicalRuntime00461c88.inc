//Complete original00461c88; recovery\native\output\garage_physical_lifecycle_tables\function_00461c88.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00461c88:
    PUSH EDI
physicalRuntime_00461c89:
    PUSH ESI
physicalRuntime_00461c8a:
    PUSH EBP
physicalRuntime_00461c8b:
    PUSH EBX
physicalRuntime_00461c8c:
    SUB ESP,0x6c
physicalRuntime_00461c8f:
    MOV EDI,ECX
physicalRuntime_00461c91:
    MOVZX ESI,byte ptr [EDI + 0xa]
physicalRuntime_00461c95:
    MOVZX EAX,byte ptr [EDI + 0xd]
physicalRuntime_00461c99:
    MOVZX EDX,byte ptr [EDI + 0xb]
physicalRuntime_00461c9d:
    MOV dword ptr [ESP + 0x68],EAX
physicalRuntime_00461ca1:
    MOVZX EAX,byte ptr [EDI + 0xc]
physicalRuntime_00461ca5:
    MOV dword ptr [ESP + 0x60],EDX
physicalRuntime_00461ca9:
    MOV dword ptr [ESP + 0x64],EAX
physicalRuntime_00461cad:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_00461cb2:
    MOVZX EAX,AL
physicalRuntime_00461cb5:
    TEST EAX,EAX
physicalRuntime_00461cb7:
    JNZ physicalRuntime_00461d5e
physicalRuntime_00461cbd:
    MOV byte ptr [EDI + 0xa],0x0
physicalRuntime_00461cc1:
    XOR EBP,EBP
physicalRuntime_00461cc3:
    MOV EDX,dword ptr [EDI + 0x4]
physicalRuntime_00461cc6:
    MOV EBX,dword ptr [EDX + 0x4b8]
physicalRuntime_00461ccc:
    TEST EBX,EBX
physicalRuntime_00461cce:
    JLE physicalRuntime_00461cef
physicalRuntime_00461cd0:
    FLD dword ptr [physicalRuntimeConstant008fa698]
physicalRuntime_00461cd6:
    FLD dword ptr [EDX + EBP*0x4 + 0x2c0]
physicalRuntime_00461cdd:
    INC EBP
physicalRuntime_00461cde:
    FCOMP ST(1)
physicalRuntime_00461ce0:
    FNSTSW AX
physicalRuntime_00461ce2:
    SAHF
physicalRuntime_00461ce3:
    JA physicalRuntime_00461ed7
physicalRuntime_00461ce9:
    CMP EBP,EBX
physicalRuntime_00461ceb:
    JL physicalRuntime_00461cd6
physicalRuntime_00461ced:
    FSTP ST(0)
physicalRuntime_00461cef:
    FLD dword ptr [physicalRuntimeConstant008fa69c]
physicalRuntime_00461cf5:
    XOR EBP,EBP
physicalRuntime_00461cf7:
    MOV EBX,0x1
physicalRuntime_00461cfc:
    FCOM dword ptr [EDX + 0x528]
physicalRuntime_00461d02:
    FNSTSW AX
physicalRuntime_00461d04:
    SAHF
physicalRuntime_00461d05:
    MOVZX EAX,byte ptr [EDI + 0x8]
physicalRuntime_00461d09:
    JA physicalRuntime_00461d0d
physicalRuntime_00461d0b:
    MOV EBX,EBP
physicalRuntime_00461d0d:
    TEST EAX,EAX
physicalRuntime_00461d0f:
    MOV byte ptr [EDI + 0xd],BL
physicalRuntime_00461d12:
    JZ physicalRuntime_00461d2b
physicalRuntime_00461d14:
    MOVZX EAX,byte ptr [EDI + 0x9]
physicalRuntime_00461d18:
    TEST EAX,EAX
physicalRuntime_00461d1a:
    MOV dword ptr [ESP + 0x5c],EAX
physicalRuntime_00461d1e:
    JZ physicalRuntime_00461d33
physicalRuntime_00461d20:
    MOV EAX,0x1
physicalRuntime_00461d25:
    MOV dword ptr [ESP + 0x58],EAX
physicalRuntime_00461d29:
    JMP physicalRuntime_00461d39
physicalRuntime_00461d2b:
    MOVZX EAX,byte ptr [EDI + 0x9]
physicalRuntime_00461d2f:
    MOV dword ptr [ESP + 0x5c],EAX
physicalRuntime_00461d33:
    XOR EAX,EAX
physicalRuntime_00461d35:
    MOV dword ptr [ESP + 0x58],EAX
physicalRuntime_00461d39:
    MOV EBX,EAX
physicalRuntime_00461d3b:
    MOV EAX,dword ptr [ESP + 0x5c]
physicalRuntime_00461d3f:
    MOV byte ptr [EDI + 0xc],BL
physicalRuntime_00461d42:
    MOV byte ptr [EDI + 0xb],AL
physicalRuntime_00461d45:
    FCOMP dword ptr [EDX + 0x110]
physicalRuntime_00461d4b:
    FNSTSW AX
physicalRuntime_00461d4d:
    SAHF
physicalRuntime_00461d4e:
    JC physicalRuntime_00461d5e
physicalRuntime_00461d50:
    XOR EAX,EAX
physicalRuntime_00461d52:
    MOV byte ptr [EDI + 0xb],AL
physicalRuntime_00461d55:
    MOV byte ptr [EDI + 0xc],AL
physicalRuntime_00461d58:
    MOV byte ptr [EDI + 0xd],AL
physicalRuntime_00461d5b:
    MOV byte ptr [EDI + 0xa],AL
physicalRuntime_00461d5e:
    XOR EBP,EBP
physicalRuntime_00461d60:
    MOV EAX,dword ptr [EDI + 0x14]
physicalRuntime_00461d63:
    CMP EBP,EAX
physicalRuntime_00461d65:
    JGE physicalRuntime_00461f0a
physicalRuntime_00461d6b:
    MOV EDX,dword ptr [EDI + 0x18]
physicalRuntime_00461d6e:
    MOV EBX,dword ptr [EDX + EBP*0x4]
physicalRuntime_00461d71:
    MOV EDX,dword ptr [EBX + 0x6c]
physicalRuntime_00461d74:
    CMP EDX,0x2
physicalRuntime_00461d77:
    JZ physicalRuntime_00461ef6
physicalRuntime_00461d7d:
    CMP EDX,0x3
physicalRuntime_00461d80:
    JZ physicalRuntime_00461ee2
physicalRuntime_00461d86:
    TEST EDX,EDX
physicalRuntime_00461d88:
    JZ physicalRuntime_00461eb2
physicalRuntime_00461d8e:
    CMP EDX,0x1
physicalRuntime_00461d91:
    JNZ physicalRuntime_00461db7
physicalRuntime_00461d93:
    MOVZX EAX,byte ptr [EDI + 0xd]
physicalRuntime_00461d97:
    TEST EAX,EAX
physicalRuntime_00461d99:
    JZ physicalRuntime_00461da2
physicalRuntime_00461d9b:
    MOV EAX,0x1
physicalRuntime_00461da0:
    JMP physicalRuntime_00461da4
physicalRuntime_00461da2:
    XOR EAX,EAX
physicalRuntime_00461da4:
    MOV dword ptr [ESP + 0x48],EAX
physicalRuntime_00461da8:
    FILD dword ptr [ESP + 0x48]
physicalRuntime_00461dac:
    FSTP dword ptr [EBX + 0x38]
physicalRuntime_00461daf:
    MOV EAX,dword ptr [EDI + 0x14]
physicalRuntime_00461db2:
    JMP physicalRuntime_00461ed1
physicalRuntime_00461db7:
    CMP EDX,0x4
physicalRuntime_00461dba:
    JNZ physicalRuntime_00461ed1
physicalRuntime_00461dc0:
    MOV ECX,dword ptr [EDI + 0x4]
physicalRuntime_00461dc3:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00461dc5:
    LEA EDX,[ESP]
physicalRuntime_00461dc8:
    PUSH EDX
physicalRuntime_00461dc9:
    CALL dword ptr [EAX]
physicalRuntime_00461dcb:
    FLD dword ptr [ESP]
physicalRuntime_00461dce:
    FMUL dword ptr [EBX + 0x8]
physicalRuntime_00461dd1:
    FADD dword ptr [ESP + 0x24]
physicalRuntime_00461dd5:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_00461dd9:
    FMUL dword ptr [EBX + 0xc]
physicalRuntime_00461ddc:
    FADDP ST(1), ST(0)
physicalRuntime_00461dde:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_00461de2:
    FMUL dword ptr [EBX + 0x10]
physicalRuntime_00461de5:
    FADDP ST(1), ST(0)
physicalRuntime_00461de7:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_00461deb:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_00461def:
    FMUL dword ptr [EBX + 0x8]
physicalRuntime_00461df2:
    FADD dword ptr [ESP + 0x28]
physicalRuntime_00461df6:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00461dfa:
    FMUL dword ptr [EBX + 0xc]
physicalRuntime_00461dfd:
    FADDP ST(1), ST(0)
physicalRuntime_00461dff:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_00461e03:
    FMUL dword ptr [EBX + 0x10]
physicalRuntime_00461e06:
    FADDP ST(1), ST(0)
physicalRuntime_00461e08:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_00461e0c:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_00461e10:
    FMUL dword ptr [EBX + 0x8]
physicalRuntime_00461e13:
    FADD dword ptr [ESP + 0x2c]
physicalRuntime_00461e17:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_00461e1b:
    FMUL dword ptr [EBX + 0xc]
physicalRuntime_00461e1e:
    FADDP ST(1), ST(0)
physicalRuntime_00461e20:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_00461e24:
    FMUL dword ptr [EBX + 0x10]
physicalRuntime_00461e27:
    FADDP ST(1), ST(0)
physicalRuntime_00461e29:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00461e2d:
    MOV EAX,dword ptr [ESP + 0x3c]
physicalRuntime_00461e31:
    MOV dword ptr [EBX + 0x20],EAX
physicalRuntime_00461e34:
    MOV EDX,dword ptr [ESP + 0x40]
physicalRuntime_00461e38:
    MOV dword ptr [EBX + 0x24],EDX
physicalRuntime_00461e3b:
    MOV EAX,dword ptr [ESP + 0x44]
physicalRuntime_00461e3f:
    MOV dword ptr [EBX + 0x28],EAX
physicalRuntime_00461e42:
    FLD dword ptr [ESP]
physicalRuntime_00461e45:
    FMUL dword ptr [EBX + 0x14]
physicalRuntime_00461e48:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_00461e4c:
    FMUL dword ptr [EBX + 0x18]
physicalRuntime_00461e4f:
    FADDP ST(1), ST(0)
physicalRuntime_00461e51:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_00461e55:
    FMUL dword ptr [EBX + 0x1c]
physicalRuntime_00461e58:
    FADDP ST(1), ST(0)
physicalRuntime_00461e5a:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_00461e5e:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_00461e62:
    FMUL dword ptr [EBX + 0x14]
physicalRuntime_00461e65:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00461e69:
    FMUL dword ptr [EBX + 0x18]
physicalRuntime_00461e6c:
    FADDP ST(1), ST(0)
physicalRuntime_00461e6e:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_00461e72:
    FMUL dword ptr [EBX + 0x1c]
physicalRuntime_00461e75:
    FADDP ST(1), ST(0)
physicalRuntime_00461e77:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_00461e7b:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_00461e7f:
    FMUL dword ptr [EBX + 0x14]
physicalRuntime_00461e82:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_00461e86:
    FMUL dword ptr [EBX + 0x18]
physicalRuntime_00461e89:
    FADDP ST(1), ST(0)
physicalRuntime_00461e8b:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_00461e8f:
    FMUL dword ptr [EBX + 0x1c]
physicalRuntime_00461e92:
    FADDP ST(1), ST(0)
physicalRuntime_00461e94:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_00461e98:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_00461e9c:
    MOV dword ptr [EBX + 0x2c],EAX
physicalRuntime_00461e9f:
    MOV EAX,dword ptr [ESP + 0x34]
physicalRuntime_00461ea3:
    MOV dword ptr [EBX + 0x30],EAX
physicalRuntime_00461ea6:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_00461eaa:
    MOV dword ptr [EBX + 0x34],EAX
physicalRuntime_00461ead:
    MOV EAX,dword ptr [EDI + 0x14]
physicalRuntime_00461eb0:
    JMP physicalRuntime_00461ed1
physicalRuntime_00461eb2:
    MOVZX EAX,byte ptr [EDI + 0xa]
physicalRuntime_00461eb6:
    TEST EAX,EAX
physicalRuntime_00461eb8:
    JZ physicalRuntime_00461ec1
physicalRuntime_00461eba:
    MOV EAX,0x1
physicalRuntime_00461ebf:
    JMP physicalRuntime_00461ec3
physicalRuntime_00461ec1:
    XOR EAX,EAX
physicalRuntime_00461ec3:
    MOV dword ptr [ESP + 0x50],EAX
physicalRuntime_00461ec7:
    FILD dword ptr [ESP + 0x50]
physicalRuntime_00461ecb:
    FSTP dword ptr [EBX + 0x38]
physicalRuntime_00461ece:
    MOV EAX,dword ptr [EDI + 0x14]
physicalRuntime_00461ed1:
    INC EBP
physicalRuntime_00461ed2:
    JMP physicalRuntime_00461d63
physicalRuntime_00461ed7:
    FSTP ST(0)
physicalRuntime_00461ed9:
    MOV byte ptr [EDI + 0xa],0x1
physicalRuntime_00461edd:
    JMP physicalRuntime_00461cef
physicalRuntime_00461ee2:
    MOVZX EDX,byte ptr [EDI + 0xb]
physicalRuntime_00461ee6:
    TEST EDX,EDX
physicalRuntime_00461ee8:
    JZ physicalRuntime_00461ed1
physicalRuntime_00461eea:
    MOV dword ptr [EBX + 0x38],0x3f800000
physicalRuntime_00461ef1:
    MOV EAX,dword ptr [EDI + 0x14]
physicalRuntime_00461ef4:
    JMP physicalRuntime_00461ed1
physicalRuntime_00461ef6:
    MOVZX EDX,byte ptr [EDI + 0xc]
physicalRuntime_00461efa:
    TEST EDX,EDX
physicalRuntime_00461efc:
    JZ physicalRuntime_00461ed1
physicalRuntime_00461efe:
    MOV dword ptr [EBX + 0x38],0x3f800000
physicalRuntime_00461f05:
    MOV EAX,dword ptr [EDI + 0x14]
physicalRuntime_00461f08:
    JMP physicalRuntime_00461ed1
physicalRuntime_00461f0a:
    CALL physicalRuntimeDependency0050c9a0
physicalRuntime_00461f0f:
    MOVZX EAX,AL
physicalRuntime_00461f12:
    TEST EAX,EAX
physicalRuntime_00461f14:
    JZ physicalRuntime_00461f53
physicalRuntime_00461f16:
    MOVZX EAX,byte ptr [EDI + 0xa]
physicalRuntime_00461f1a:
    CMP EAX,ESI
physicalRuntime_00461f1c:
    JNZ physicalRuntime_00461f42
physicalRuntime_00461f1e:
    MOVZX EAX,byte ptr [EDI + 0xd]
physicalRuntime_00461f22:
    MOV EDX,dword ptr [ESP + 0x68]
physicalRuntime_00461f26:
    CMP EAX,EDX
physicalRuntime_00461f28:
    JNZ physicalRuntime_00461f42
physicalRuntime_00461f2a:
    MOVZX EAX,byte ptr [EDI + 0xc]
physicalRuntime_00461f2e:
    MOV EDX,dword ptr [ESP + 0x64]
physicalRuntime_00461f32:
    CMP EAX,EDX
physicalRuntime_00461f34:
    JNZ physicalRuntime_00461f42
physicalRuntime_00461f36:
    MOVZX EAX,byte ptr [EDI + 0xb]
physicalRuntime_00461f3a:
    MOV EDX,dword ptr [ESP + 0x60]
physicalRuntime_00461f3e:
    CMP EAX,EDX
physicalRuntime_00461f40:
    JZ physicalRuntime_00461f53
physicalRuntime_00461f42:
    MOV ECX,dword ptr [EDI + 0x4]
physicalRuntime_00461f45:
    CALL physicalRuntimeDependency0050c9c8
physicalRuntime_00461f4a:
    MOV ECX,EDI
physicalRuntime_00461f4c:
    MOV EDX,EAX
physicalRuntime_00461f4e:
    CALL Native00461f5c
physicalRuntime_00461f53:
    ADD ESP,0x6c
physicalRuntime_00461f56:
    POP EBX
physicalRuntime_00461f57:
    POP EBP
physicalRuntime_00461f58:
    POP ESI
physicalRuntime_00461f59:
    POP EDI
physicalRuntime_00461f5a:
    RET
