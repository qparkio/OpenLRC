//Complete original004a0c2c; recovery\native\output\garage_physical_lifecycle_tables\function_004a0c2c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a0c2c:
    SUB ESP,0x70
physicalRuntime_004a0c2f:
    CMP dword ptr [ECX + 0x478],0x0
physicalRuntime_004a0c36:
    JZ physicalRuntime_004a0ed7
physicalRuntime_004a0c3c:
    FLD dword ptr [ECX + 0x2a8]
physicalRuntime_004a0c42:
    XOR EAX,EAX
physicalRuntime_004a0c44:
    FMUL dword ptr [ECX + 0x37c]
physicalRuntime_004a0c4a:
    MOV dword ptr [ESP + 0x40],EAX
physicalRuntime_004a0c4e:
    MOV dword ptr [ESP + 0x44],EAX
physicalRuntime_004a0c52:
    MOV dword ptr [ESP + 0x48],EAX
physicalRuntime_004a0c56:
    MOV dword ptr [ESP + 0x4c],EAX
physicalRuntime_004a0c5a:
    MOV dword ptr [ESP + 0x50],EAX
physicalRuntime_004a0c5e:
    MOV dword ptr [ESP + 0x54],EAX
physicalRuntime_004a0c62:
    MOV dword ptr [ESP + 0x58],EAX
physicalRuntime_004a0c66:
    MOV dword ptr [ESP + 0x5c],EAX
physicalRuntime_004a0c6a:
    MOV dword ptr [ESP + 0x60],EAX
physicalRuntime_004a0c6e:
    MOV dword ptr [ESP + 0x64],EAX
physicalRuntime_004a0c72:
    MOV dword ptr [ESP + 0x68],EAX
physicalRuntime_004a0c76:
    MOV dword ptr [ESP + 0x6c],EAX
physicalRuntime_004a0c7a:
    MOV EDX,0x3f800000
physicalRuntime_004a0c7f:
    MOV dword ptr [ESP + 0x60],EDX
physicalRuntime_004a0c83:
    FLD dword ptr [physicalRuntimeConstant008faf94]
physicalRuntime_004a0c89:
    FLD dword ptr [physicalRuntimeConstant008faf94]
physicalRuntime_004a0c8f:
    FXCH ST(2)
physicalRuntime_004a0c91:
    FCOM dword ptr [physicalRuntimeConstant008faf98]
physicalRuntime_004a0c97:
    FNSTSW AX
physicalRuntime_004a0c99:
    SAHF
physicalRuntime_004a0c9a:
    JZ physicalRuntime_004a0edb
physicalRuntime_004a0ca0:
    FSTP ST(2)
physicalRuntime_004a0ca2:
    FSTP ST(0)
physicalRuntime_004a0ca4:
    FSINCOS
physicalRuntime_004a0ca6:
    FLD ST(0)
physicalRuntime_004a0ca8:
    FLD ST(2)
physicalRuntime_004a0caa:
    FXCH ST(2)
physicalRuntime_004a0cac:
    FST dword ptr [ESP + 0x50]
physicalRuntime_004a0cb0:
    FXCH ST(2)
physicalRuntime_004a0cb2:
    FCHS
physicalRuntime_004a0cb4:
    FXCH ST(2)
physicalRuntime_004a0cb6:
    FST dword ptr [ESP + 0x40]
physicalRuntime_004a0cba:
    FXCH ST(3)
physicalRuntime_004a0cbc:
    FST dword ptr [ESP + 0x4c]
physicalRuntime_004a0cc0:
    FXCH ST(2)
physicalRuntime_004a0cc2:
    FST dword ptr [ESP]
physicalRuntime_004a0cc5:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_004a0cc9:
    FXCH ST(1)
physicalRuntime_004a0ccb:
    FST dword ptr [ESP + 0x4]
physicalRuntime_004a0ccf:
    MOV EAX,dword ptr [ECX + 0x478]
physicalRuntime_004a0cd5:
    FXCH ST(2)
physicalRuntime_004a0cd7:
    FST dword ptr [ESP + 0x8]
physicalRuntime_004a0cdb:
    FXCH ST(1)
physicalRuntime_004a0cdd:
    FST dword ptr [ESP + 0xc]
physicalRuntime_004a0ce1:
    FLD dword ptr [ECX + 0x34c]
physicalRuntime_004a0ce7:
    FMUL ST(1), ST(0)
physicalRuntime_004a0ce9:
    FLD dword ptr [ECX + 0x358]
physicalRuntime_004a0cef:
    FMUL ST(3), ST(0)
physicalRuntime_004a0cf1:
    FLD dword ptr [ESP]
physicalRuntime_004a0cf4:
    FMUL st(0), ST(1)
physicalRuntime_004a0cf6:
    FADDP ST(3), ST(0)
physicalRuntime_004a0cf8:
    FLD dword ptr [ECX + 0x364]
physicalRuntime_004a0cfe:
    FLD ST(0)
physicalRuntime_004a0d00:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_004a0d04:
    FMUL ST(1), ST(0)
physicalRuntime_004a0d06:
    FXCH ST(1)
physicalRuntime_004a0d08:
    FADDP ST(5), ST(0)
physicalRuntime_004a0d0a:
    FXCH ST(4)
physicalRuntime_004a0d0c:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004a0d10:
    FLD ST(5)
physicalRuntime_004a0d12:
    FMUL st(0), ST(3)
physicalRuntime_004a0d14:
    FADDP ST(5), ST(0)
physicalRuntime_004a0d16:
    FLD ST(0)
physicalRuntime_004a0d18:
    FLD ST(2)
physicalRuntime_004a0d1a:
    FXCH ST(1)
physicalRuntime_004a0d1c:
    FMUL dword ptr [ESP + 0x54]
physicalRuntime_004a0d20:
    FADDP ST(6), ST(0)
physicalRuntime_004a0d22:
    FLD ST(3)
physicalRuntime_004a0d24:
    FXCH ST(6)
physicalRuntime_004a0d26:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_004a0d2a:
    MOV EDX,dword ptr [ESP + 0x10]
physicalRuntime_004a0d2e:
    FXCH ST(5)
physicalRuntime_004a0d30:
    FMUL dword ptr [ESP + 0x58]
physicalRuntime_004a0d34:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_004a0d38:
    FMUL ST(6), ST(0)
physicalRuntime_004a0d3a:
    FXCH ST(6)
physicalRuntime_004a0d3c:
    FADDP ST(1), ST(0)
physicalRuntime_004a0d3e:
    FLD dword ptr [physicalRuntimeConstant008faf94]
physicalRuntime_004a0d44:
    FMUL st(0), ST(2)
physicalRuntime_004a0d46:
    FADDP ST(1), ST(0)
physicalRuntime_004a0d48:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_004a0d4c:
    FXCH ST(2)
physicalRuntime_004a0d4e:
    FMUL dword ptr [ESP + 0x64]
physicalRuntime_004a0d52:
    FADD dword ptr [ECX + 0x370]
physicalRuntime_004a0d58:
    FXCH ST(1)
physicalRuntime_004a0d5a:
    FMUL dword ptr [ESP + 0x68]
physicalRuntime_004a0d5e:
    FADDP ST(1), ST(0)
physicalRuntime_004a0d60:
    FXCH ST(1)
physicalRuntime_004a0d62:
    FMUL dword ptr [ESP + 0x6c]
physicalRuntime_004a0d66:
    FADDP ST(1), ST(0)
physicalRuntime_004a0d68:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_004a0d6c:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004a0d70:
    FLD dword ptr [ECX + 0x350]
physicalRuntime_004a0d76:
    FMUL ST(1), ST(0)
physicalRuntime_004a0d78:
    FMUL ST(4), ST(0)
physicalRuntime_004a0d7a:
    FLD dword ptr [ESP]
physicalRuntime_004a0d7d:
    FLD dword ptr [ECX + 0x35c]
physicalRuntime_004a0d83:
    FMUL ST(1), ST(0)
physicalRuntime_004a0d85:
    FXCH ST(1)
physicalRuntime_004a0d87:
    FADDP ST(3), ST(0)
physicalRuntime_004a0d89:
    FLD dword ptr [ECX + 0x368]
physicalRuntime_004a0d8f:
    FLD ST(0)
physicalRuntime_004a0d91:
    FMUL st(0), ST(5)
physicalRuntime_004a0d93:
    FADDP ST(4), ST(0)
physicalRuntime_004a0d95:
    FLD ST(0)
physicalRuntime_004a0d97:
    FXCH ST(4)
physicalRuntime_004a0d99:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004a0d9d:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004a0da1:
    FMUL st(0), ST(2)
physicalRuntime_004a0da3:
    FADDP ST(7), ST(0)
physicalRuntime_004a0da5:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004a0da9:
    FMUL ST(4), ST(0)
physicalRuntime_004a0dab:
    FXCH ST(4)
physicalRuntime_004a0dad:
    FADDP ST(7), ST(0)
physicalRuntime_004a0daf:
    FXCH ST(6)
physicalRuntime_004a0db1:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004a0db5:
    FLD ST(1)
physicalRuntime_004a0db7:
    FLD ST(1)
physicalRuntime_004a0db9:
    FXCH ST(1)
physicalRuntime_004a0dbb:
    FMUL dword ptr [ESP + 0x58]
physicalRuntime_004a0dbf:
    FXCH ST(1)
physicalRuntime_004a0dc1:
    FMUL st(0), ST(6)
physicalRuntime_004a0dc3:
    FADDP ST(1), ST(0)
physicalRuntime_004a0dc5:
    FLD dword ptr [physicalRuntimeConstant008faf94]
physicalRuntime_004a0dcb:
    FMUL st(0), ST(7)
physicalRuntime_004a0dcd:
    FADDP ST(1), ST(0)
physicalRuntime_004a0dcf:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_004a0dd3:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_004a0dd7:
    FMUL ST(2), ST(0)
physicalRuntime_004a0dd9:
    FXCH ST(2)
physicalRuntime_004a0ddb:
    FADD dword ptr [ECX + 0x374]
physicalRuntime_004a0de1:
    FXCH ST(1)
physicalRuntime_004a0de3:
    FMUL dword ptr [ESP + 0x68]
physicalRuntime_004a0de7:
    FADDP ST(1), ST(0)
physicalRuntime_004a0de9:
    FXCH ST(5)
physicalRuntime_004a0deb:
    FMUL dword ptr [ESP + 0x6c]
physicalRuntime_004a0def:
    FADDP ST(5), ST(0)
physicalRuntime_004a0df1:
    FXCH ST(4)
physicalRuntime_004a0df3:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_004a0df7:
    FLD dword ptr [ECX + 0x354]
physicalRuntime_004a0dfd:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004a0e01:
    FMUL st(0), ST(1)
physicalRuntime_004a0e03:
    FLD dword ptr [ECX + 0x360]
physicalRuntime_004a0e09:
    FMUL ST(5), ST(0)
physicalRuntime_004a0e0b:
    FLD dword ptr [ESP]
physicalRuntime_004a0e0e:
    FMUL st(0), ST(1)
physicalRuntime_004a0e10:
    FADDP ST(2), ST(0)
physicalRuntime_004a0e12:
    FLD dword ptr [ECX + 0x36c]
physicalRuntime_004a0e18:
    FMUL ST(5), ST(0)
physicalRuntime_004a0e1a:
    FXCH ST(5)
physicalRuntime_004a0e1c:
    FADDP ST(2), ST(0)
physicalRuntime_004a0e1e:
    FXCH ST(1)
physicalRuntime_004a0e20:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004a0e24:
    FXCH ST(2)
physicalRuntime_004a0e26:
    FMUL st(0), ST(3)
physicalRuntime_004a0e28:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_004a0e2c:
    FMUL st(0), ST(2)
physicalRuntime_004a0e2e:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004a0e32:
    FMUL st(0), ST(4)
physicalRuntime_004a0e34:
    FADDP ST(1), ST(0)
physicalRuntime_004a0e36:
    FADDP ST(1), ST(0)
physicalRuntime_004a0e38:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_004a0e3c:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004a0e40:
    FMUL st(0), ST(1)
physicalRuntime_004a0e42:
    FADDP ST(4), ST(0)
physicalRuntime_004a0e44:
    FLD dword ptr [physicalRuntimeConstant008faf94]
physicalRuntime_004a0e4a:
    FMUL st(0), ST(3)
physicalRuntime_004a0e4c:
    FADDP ST(4), ST(0)
physicalRuntime_004a0e4e:
    FXCH ST(3)
physicalRuntime_004a0e50:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_004a0e54:
    FXCH ST(3)
physicalRuntime_004a0e56:
    FMULP ST(2), ST(0)
physicalRuntime_004a0e58:
    FXCH ST(1)
physicalRuntime_004a0e5a:
    FADD dword ptr [ECX + 0x378]
physicalRuntime_004a0e60:
    FXCH ST(2)
physicalRuntime_004a0e62:
    FMUL dword ptr [ESP + 0x68]
physicalRuntime_004a0e66:
    FADDP ST(2), ST(0)
physicalRuntime_004a0e68:
    FMUL dword ptr [ESP + 0x6c]
physicalRuntime_004a0e6c:
    FADDP ST(1), ST(0)
physicalRuntime_004a0e6e:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_004a0e72:
    MOV dword ptr [EAX + 0x14],EDX
physicalRuntime_004a0e75:
    MOV EDX,dword ptr [ESP + 0x14]
physicalRuntime_004a0e79:
    MOV dword ptr [EAX + 0x18],EDX
physicalRuntime_004a0e7c:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_004a0e80:
    MOV dword ptr [EAX + 0x1c],EDX
physicalRuntime_004a0e83:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_004a0e87:
    MOV dword ptr [EAX + 0x20],EDX
physicalRuntime_004a0e8a:
    MOV EDX,dword ptr [ESP + 0x20]
physicalRuntime_004a0e8e:
    MOV dword ptr [EAX + 0x24],EDX
physicalRuntime_004a0e91:
    MOV EDX,dword ptr [ESP + 0x24]
physicalRuntime_004a0e95:
    MOV dword ptr [EAX + 0x28],EDX
physicalRuntime_004a0e98:
    MOV EDX,dword ptr [ESP + 0x28]
physicalRuntime_004a0e9c:
    MOV dword ptr [EAX + 0x2c],EDX
physicalRuntime_004a0e9f:
    MOV EDX,dword ptr [ESP + 0x2c]
physicalRuntime_004a0ea3:
    MOV dword ptr [EAX + 0x30],EDX
physicalRuntime_004a0ea6:
    MOV EDX,dword ptr [ESP + 0x30]
physicalRuntime_004a0eaa:
    MOV dword ptr [EAX + 0x34],EDX
physicalRuntime_004a0ead:
    MOV EDX,dword ptr [ESP + 0x34]
physicalRuntime_004a0eb1:
    MOV dword ptr [EAX + 0x38],EDX
physicalRuntime_004a0eb4:
    MOV EDX,dword ptr [ESP + 0x38]
physicalRuntime_004a0eb8:
    MOV dword ptr [EAX + 0x3c],EDX
physicalRuntime_004a0ebb:
    MOV EDX,dword ptr [ESP + 0x3c]
physicalRuntime_004a0ebf:
    MOV dword ptr [EAX + 0x40],EDX
physicalRuntime_004a0ec2:
    MOV EAX,dword ptr [ECX + 0x478]
physicalRuntime_004a0ec8:
    MOV ECX,dword ptr [EAX + 0x84]
physicalRuntime_004a0ece:
    OR ECX,0x1
physicalRuntime_004a0ed1:
    MOV dword ptr [EAX + 0x84],ECX
physicalRuntime_004a0ed7:
    ADD ESP,0x70
physicalRuntime_004a0eda:
    RET
physicalRuntime_004a0edb:
    FSTP ST(0)
physicalRuntime_004a0edd:
    MOV dword ptr [ESP + 0x40],EDX
physicalRuntime_004a0ee1:
    MOV dword ptr [ESP + 0x50],EDX
physicalRuntime_004a0ee5:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_004a0ee9:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_004a0eed:
    FSTP dword ptr [ESP]
physicalRuntime_004a0ef0:
    FXCH ST(1)
physicalRuntime_004a0ef2:
    FXCH ST(2)
physicalRuntime_004a0ef4:
    JMP physicalRuntime_004a0cc9
