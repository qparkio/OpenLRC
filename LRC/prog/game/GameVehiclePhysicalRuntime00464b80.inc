//Complete original00464b80; recovery\native\output\garage_physical_runtime_tails\function_00464b80.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00464b80:
    PUSH ESI
physicalRuntime_00464b81:
    PUSH EBX
physicalRuntime_00464b82:
    SUB ESP,0xd0
physicalRuntime_00464b88:
    MOV EBX,ECX
physicalRuntime_00464b8a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930fcc]
    CMP dword ptr [EDX],0x0
    POP EDX
physicalRuntime_00464b91:
    JZ physicalRuntime_00465064
physicalRuntime_00464b97:
    CALL physicalRuntimeDependency0064d7ec
physicalRuntime_00464b9c:
    CALL physicalRuntimeDependency0064d138
physicalRuntime_00464ba1:
    FLD dword ptr [physicalRuntimeConstant008fa710]
physicalRuntime_00464ba7:
    XOR EAX,EAX
physicalRuntime_00464ba9:
    MOV ESI,EAX
physicalRuntime_00464bab:
    FLD dword ptr [EBX + 0x88]
physicalRuntime_00464bb1:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a730]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_00464bb7:
    FLD dword ptr [physicalRuntimeConstant008fa714]
physicalRuntime_00464bbd:
    FSTP dword ptr [ESP]
physicalRuntime_00464bc0:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_00464bc4:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_00464bc8:
    PUSH EDI
physicalRuntime_00464bc9:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_00464bcd:
    FSTP dword ptr [ESP]
physicalRuntime_00464bd0:
    CALL physicalRuntimeDependency006795f8
physicalRuntime_00464bd5:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_00464bd9:
    FMUL ST(1), ST(0)
physicalRuntime_00464bdb:
    INC ESI
physicalRuntime_00464bdc:
    FLD dword ptr [ESP]
physicalRuntime_00464bdf:
    FADDP ST(2), ST(0)
physicalRuntime_00464be1:
    CMP ESI,0x3
physicalRuntime_00464be4:
    FXCH ST(1)
physicalRuntime_00464be6:
    FSTP dword ptr [ESP]
physicalRuntime_00464be9:
    FMUL dword ptr [physicalRuntimeConstant008fa718]
physicalRuntime_00464bef:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_00464bf3:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_00464bf7:
    FADD st(0), ST(0)
physicalRuntime_00464bf9:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_00464bfd:
    JL physicalRuntime_00464bc8
physicalRuntime_00464bff:
    FLD dword ptr [ESP]
physicalRuntime_00464c02:
    XOR EAX,EAX
physicalRuntime_00464c04:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930fd4]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00464c0a:
    FMUL st(0), ST(1)
physicalRuntime_00464c0c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930fd0]
    FADD dword ptr [EDX]
    POP EDX
physicalRuntime_00464c12:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_00464c16:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930fdc]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00464c1c:
    FMULP ST(1), ST(0)
physicalRuntime_00464c1e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930fd8]
    FADD dword ptr [EDX]
    POP EDX
physicalRuntime_00464c24:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_00464c28:
    MOV dword ptr [ESP + 0xa0],EAX
physicalRuntime_00464c2f:
    MOV dword ptr [ESP + 0xa4],EAX
physicalRuntime_00464c36:
    MOV dword ptr [ESP + 0xa8],EAX
physicalRuntime_00464c3d:
    MOV dword ptr [ESP + 0xac],EAX
physicalRuntime_00464c44:
    MOV dword ptr [ESP + 0xb0],EAX
physicalRuntime_00464c4b:
    MOV dword ptr [ESP + 0xb4],EAX
physicalRuntime_00464c52:
    MOV dword ptr [ESP + 0xb8],EAX
physicalRuntime_00464c59:
    MOV dword ptr [ESP + 0xbc],EAX
physicalRuntime_00464c60:
    MOV dword ptr [ESP + 0xc0],EAX
physicalRuntime_00464c67:
    MOV dword ptr [ESP + 0xc4],EAX
physicalRuntime_00464c6e:
    MOV dword ptr [ESP + 0xc8],EAX
physicalRuntime_00464c75:
    MOV dword ptr [ESP + 0xcc],EAX
physicalRuntime_00464c7c:
    MOV EDX,0x3f800000
physicalRuntime_00464c81:
    MOV ECX,dword ptr [EBX + 0x4]
physicalRuntime_00464c84:
    MOV dword ptr [ESP + 0xc0],EDX
physicalRuntime_00464c8b:
    MOV dword ptr [ESP + 0xb0],EDX
physicalRuntime_00464c92:
    MOV dword ptr [ESP + 0xa0],EDX
physicalRuntime_00464c99:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00464c9b:
    LEA EDX,[ESP + 0x70]
physicalRuntime_00464c9f:
    PUSH EDX
physicalRuntime_00464ca0:
    CALL dword ptr [EAX]
physicalRuntime_00464ca2:
    XOR EDX,EDX
physicalRuntime_00464ca4:
    CMP dword ptr [EBX + 0x4c],0x0
physicalRuntime_00464ca8:
    JLE physicalRuntime_00465064
physicalRuntime_00464cae:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_00464cb1:
    ADD EAX,EAX
physicalRuntime_00464cb3:
    SUB EAX,EDX
physicalRuntime_00464cb5:
    ADD EAX,EAX
physicalRuntime_00464cb7:
    ADD EAX,EAX
physicalRuntime_00464cb9:
    ADD EAX,EAX
physicalRuntime_00464cbb:
    ADD EAX,EAX
physicalRuntime_00464cbd:
    MOV ESI,EDX
physicalRuntime_00464cbf:
    MOV dword ptr [ESP + 0xc],EDI
physicalRuntime_00464cc3:
    MOV EDI,EBX
physicalRuntime_00464cc5:
    MOV EBX,EAX
physicalRuntime_00464cc7:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_00464ccb:
    FST dword ptr [ESP + 0xa0]
physicalRuntime_00464cd2:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_00464cd9:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930fd0]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00464cdf:
    FMUL dword ptr [ESP + 0x8]
physicalRuntime_00464ce3:
    FST dword ptr [ESP]
physicalRuntime_00464ce6:
    FSTP dword ptr [ESP + 0xc0]
physicalRuntime_00464ced:
    MOV ECX,dword ptr [EDI + 0x50]
physicalRuntime_00464cf0:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_00464cf4:
    FLD ST(0)
physicalRuntime_00464cf6:
    FLD dword ptr [EBX + ECX*0x1]
physicalRuntime_00464cf9:
    FMUL ST(1), ST(0)
physicalRuntime_00464cfb:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_00464cff:
    FLD ST(0)
physicalRuntime_00464d01:
    FLD dword ptr [EBX + ECX*0x1 + 0x4]
physicalRuntime_00464d05:
    FMUL ST(1), ST(0)
physicalRuntime_00464d07:
    FXCH ST(1)
physicalRuntime_00464d09:
    FADDP ST(4), ST(0)
physicalRuntime_00464d0b:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_00464d12:
    FLD ST(0)
physicalRuntime_00464d14:
    FLD ST(1)
physicalRuntime_00464d16:
    FXCH ST(1)
physicalRuntime_00464d18:
    FMUL dword ptr [EBX + ECX*0x1 + 0x8]
physicalRuntime_00464d1c:
    FADDP ST(6), ST(0)
physicalRuntime_00464d1e:
    FLD ST(3)
physicalRuntime_00464d20:
    FXCH ST(6)
physicalRuntime_00464d22:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_00464d26:
    FLD ST(6)
physicalRuntime_00464d28:
    FMUL dword ptr [EBX + ECX*0x1 + 0xc]
physicalRuntime_00464d2c:
    FXCH ST(6)
physicalRuntime_00464d2e:
    FMUL dword ptr [EBX + ECX*0x1 + 0x10]
physicalRuntime_00464d32:
    FADDP ST(6), ST(0)
physicalRuntime_00464d34:
    FLD ST(1)
physicalRuntime_00464d36:
    FMUL dword ptr [EBX + ECX*0x1 + 0x14]
physicalRuntime_00464d3a:
    FADDP ST(6), ST(0)
physicalRuntime_00464d3c:
    FLD ST(6)
physicalRuntime_00464d3e:
    FXCH ST(6)
physicalRuntime_00464d40:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_00464d44:
    FLD ST(3)
physicalRuntime_00464d46:
    FXCH ST(6)
physicalRuntime_00464d48:
    FMUL dword ptr [EBX + ECX*0x1 + 0x18]
physicalRuntime_00464d4c:
    FXCH ST(6)
physicalRuntime_00464d4e:
    FMUL dword ptr [EBX + ECX*0x1 + 0x1c]
physicalRuntime_00464d52:
    FADDP ST(6), ST(0)
physicalRuntime_00464d54:
    FLD dword ptr [EBX + ECX*0x1 + 0x20]
physicalRuntime_00464d58:
    FMUL ST(1), ST(0)
physicalRuntime_00464d5a:
    FXCH ST(1)
physicalRuntime_00464d5c:
    FADDP ST(6), ST(0)
physicalRuntime_00464d5e:
    FXCH ST(5)
physicalRuntime_00464d60:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_00464d64:
    FLD dword ptr [EBX + ECX*0x1 + 0x24]
physicalRuntime_00464d68:
    FMUL ST(6), ST(0)
physicalRuntime_00464d6a:
    FXCH ST(6)
physicalRuntime_00464d6c:
    FADD dword ptr [ESP + 0x94]
physicalRuntime_00464d73:
    FXCH ST(3)
physicalRuntime_00464d75:
    FMUL dword ptr [EBX + ECX*0x1 + 0x28]
physicalRuntime_00464d79:
    FADDP ST(3), ST(0)
physicalRuntime_00464d7b:
    FMUL dword ptr [EBX + ECX*0x1 + 0x2c]
physicalRuntime_00464d7f:
    FADDP ST(2), ST(0)
physicalRuntime_00464d81:
    FXCH ST(1)
physicalRuntime_00464d83:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_00464d87:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_00464d8b:
    FLD ST(0)
physicalRuntime_00464d8d:
    FMULP ST(3), ST(0)
physicalRuntime_00464d8f:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_00464d96:
    FLD ST(0)
physicalRuntime_00464d98:
    FMULP ST(3), ST(0)
physicalRuntime_00464d9a:
    FXCH ST(2)
physicalRuntime_00464d9c:
    FADDP ST(3), ST(0)
physicalRuntime_00464d9e:
    FLD ST(1)
physicalRuntime_00464da0:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_00464da7:
    FLD ST(0)
physicalRuntime_00464da9:
    FMUL dword ptr [EBX + ECX*0x1 + 0x8]
physicalRuntime_00464dad:
    FADDP ST(5), ST(0)
physicalRuntime_00464daf:
    FLD ST(3)
physicalRuntime_00464db1:
    FXCH ST(5)
physicalRuntime_00464db3:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_00464db7:
    FLD ST(2)
physicalRuntime_00464db9:
    FMUL dword ptr [EBX + ECX*0x1 + 0xc]
physicalRuntime_00464dbd:
    FXCH ST(5)
physicalRuntime_00464dbf:
    FMUL dword ptr [EBX + ECX*0x1 + 0x10]
physicalRuntime_00464dc3:
    FADDP ST(5), ST(0)
physicalRuntime_00464dc5:
    FLD ST(0)
physicalRuntime_00464dc7:
    FMUL dword ptr [EBX + ECX*0x1 + 0x14]
physicalRuntime_00464dcb:
    FADDP ST(5), ST(0)
physicalRuntime_00464dcd:
    FXCH ST(4)
physicalRuntime_00464dcf:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_00464dd3:
    FLD ST(1)
physicalRuntime_00464dd5:
    FXCH ST(2)
physicalRuntime_00464dd7:
    FMUL st(0), ST(6)
physicalRuntime_00464dd9:
    FXCH ST(2)
physicalRuntime_00464ddb:
    FMUL dword ptr [EBX + ECX*0x1 + 0x18]
physicalRuntime_00464ddf:
    FLD dword ptr [EBX + ECX*0x1 + 0x1c]
physicalRuntime_00464de3:
    FMUL ST(2), ST(0)
physicalRuntime_00464de5:
    FXCH ST(2)
physicalRuntime_00464de7:
    FADDP ST(1), ST(0)
physicalRuntime_00464de9:
    FLD ST(4)
physicalRuntime_00464deb:
    FMUL st(0), ST(6)
physicalRuntime_00464ded:
    FADDP ST(1), ST(0)
physicalRuntime_00464def:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_00464df3:
    FXCH ST(1)
physicalRuntime_00464df5:
    FADD dword ptr [ESP + 0x98]
physicalRuntime_00464dfc:
    FXCH ST(2)
physicalRuntime_00464dfe:
    FMUL dword ptr [EBX + ECX*0x1 + 0x28]
physicalRuntime_00464e02:
    FADDP ST(2), ST(0)
physicalRuntime_00464e04:
    FXCH ST(2)
physicalRuntime_00464e06:
    FMUL dword ptr [EBX + ECX*0x1 + 0x2c]
physicalRuntime_00464e0a:
    FADDP ST(1), ST(0)
physicalRuntime_00464e0c:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_00464e10:
    FLD dword ptr [ESP + 0x78]
physicalRuntime_00464e14:
    FLD dword ptr [EBX + ECX*0x1]
physicalRuntime_00464e17:
    FMUL st(0), ST(1)
physicalRuntime_00464e19:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_00464e20:
    FMUL ST(3), ST(0)
physicalRuntime_00464e22:
    FLD dword ptr [EBX + ECX*0x1 + 0x4]
physicalRuntime_00464e26:
    FMUL st(0), ST(1)
physicalRuntime_00464e28:
    FADDP ST(2), ST(0)
physicalRuntime_00464e2a:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_00464e31:
    FMUL ST(5), ST(0)
physicalRuntime_00464e33:
    FLD dword ptr [EBX + ECX*0x1 + 0x8]
physicalRuntime_00464e37:
    FMUL st(0), ST(1)
physicalRuntime_00464e39:
    FADDP ST(3), ST(0)
physicalRuntime_00464e3b:
    FXCH ST(2)
physicalRuntime_00464e3d:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_00464e41:
    FLD dword ptr [EBX + ECX*0x1 + 0xc]
physicalRuntime_00464e45:
    FMUL st(0), ST(3)
physicalRuntime_00464e47:
    FLD dword ptr [EBX + ECX*0x1 + 0x10]
physicalRuntime_00464e4b:
    FMUL st(0), ST(2)
physicalRuntime_00464e4d:
    FADDP ST(1), ST(0)
physicalRuntime_00464e4f:
    FLD dword ptr [EBX + ECX*0x1 + 0x14]
physicalRuntime_00464e53:
    FMUL st(0), ST(3)
physicalRuntime_00464e55:
    FADDP ST(1), ST(0)
physicalRuntime_00464e57:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_00464e5b:
    FLD dword ptr [EBX + ECX*0x1 + 0x18]
physicalRuntime_00464e5f:
    FMUL st(0), ST(3)
physicalRuntime_00464e61:
    FADDP ST(4), ST(0)
physicalRuntime_00464e63:
    FXCH ST(4)
physicalRuntime_00464e65:
    FADDP ST(3), ST(0)
physicalRuntime_00464e67:
    FXCH ST(2)
physicalRuntime_00464e69:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_00464e6d:
    FMULP ST(3), ST(0)
physicalRuntime_00464e6f:
    FXCH ST(2)
physicalRuntime_00464e71:
    FADD dword ptr [ESP + 0x9c]
physicalRuntime_00464e78:
    FXCH ST(1)
physicalRuntime_00464e7a:
    FMUL dword ptr [EBX + ECX*0x1 + 0x28]
physicalRuntime_00464e7e:
    FADDP ST(1), ST(0)
physicalRuntime_00464e80:
    FXCH ST(1)
physicalRuntime_00464e82:
    FMUL dword ptr [EBX + ECX*0x1 + 0x2c]
physicalRuntime_00464e86:
    FADDP ST(1), ST(0)
physicalRuntime_00464e88:
    LEA ECX,[ESP + 0x40]
physicalRuntime_00464e8c:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_00464e90:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_00464e97:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_00464e9e:
    FLD ST(1)
physicalRuntime_00464ea0:
    FLD ST(1)
physicalRuntime_00464ea2:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_00464ea6:
    FMUL ST(2), ST(0)
physicalRuntime_00464ea8:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_00464eac:
    FMUL ST(2), ST(0)
physicalRuntime_00464eae:
    FXCH ST(2)
physicalRuntime_00464eb0:
    FADDP ST(3), ST(0)
physicalRuntime_00464eb2:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_00464eb6:
    FLD ST(0)
physicalRuntime_00464eb8:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00464ebc:
    FMUL ST(1), ST(0)
physicalRuntime_00464ebe:
    FXCH ST(1)
physicalRuntime_00464ec0:
    FADDP ST(5), ST(0)
physicalRuntime_00464ec2:
    FXCH ST(4)
physicalRuntime_00464ec4:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_00464ec8:
    FLD ST(0)
physicalRuntime_00464eca:
    FMUL st(0), ST(3)
physicalRuntime_00464ecc:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_00464ed3:
    FMUL st(0), ST(3)
physicalRuntime_00464ed5:
    FADDP ST(1), ST(0)
physicalRuntime_00464ed7:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_00464ede:
    FMUL st(0), ST(5)
physicalRuntime_00464ee0:
    FADDP ST(1), ST(0)
physicalRuntime_00464ee2:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_00464ee6:
    FLD ST(1)
physicalRuntime_00464ee8:
    FMUL dword ptr [ESP]
physicalRuntime_00464eeb:
    FLD dword ptr [ESP + 0xbc]
physicalRuntime_00464ef2:
    FMUL st(0), ST(4)
physicalRuntime_00464ef4:
    FADDP ST(1), ST(0)
physicalRuntime_00464ef6:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_00464efd:
    FMUL st(0), ST(5)
physicalRuntime_00464eff:
    FADDP ST(1), ST(0)
physicalRuntime_00464f01:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_00464f05:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_00464f0c:
    FMUL ST(2), ST(0)
physicalRuntime_00464f0e:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_00464f12:
    FADDP ST(3), ST(0)
physicalRuntime_00464f14:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_00464f1b:
    FMUL ST(4), ST(0)
physicalRuntime_00464f1d:
    FXCH ST(4)
physicalRuntime_00464f1f:
    FADDP ST(3), ST(0)
physicalRuntime_00464f21:
    FXCH ST(4)
physicalRuntime_00464f23:
    FMUL dword ptr [ESP + 0xc4]
physicalRuntime_00464f2a:
    FADDP ST(2), ST(0)
physicalRuntime_00464f2c:
    FXCH ST(1)
physicalRuntime_00464f2e:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_00464f32:
    FLD ST(0)
physicalRuntime_00464f34:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_00464f38:
    FMUL ST(6), ST(0)
physicalRuntime_00464f3a:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00464f3e:
    FMUL ST(6), ST(0)
physicalRuntime_00464f40:
    FXCH ST(6)
physicalRuntime_00464f42:
    FADDP ST(7), ST(0)
physicalRuntime_00464f44:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_00464f48:
    FMUL ST(2), ST(0)
physicalRuntime_00464f4a:
    FXCH ST(2)
physicalRuntime_00464f4c:
    FADDP ST(7), ST(0)
physicalRuntime_00464f4e:
    FXCH ST(6)
physicalRuntime_00464f50:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00464f54:
    FLD ST(1)
physicalRuntime_00464f56:
    FMUL st(0), ST(5)
physicalRuntime_00464f58:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_00464f5f:
    FMUL st(0), ST(7)
physicalRuntime_00464f61:
    FADDP ST(1), ST(0)
physicalRuntime_00464f63:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_00464f6a:
    FMUL st(0), ST(2)
physicalRuntime_00464f6c:
    FADDP ST(1), ST(0)
physicalRuntime_00464f6e:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_00464f72:
    FLD ST(5)
physicalRuntime_00464f74:
    FXCH ST(4)
physicalRuntime_00464f76:
    FMUL ST(6), ST(0)
physicalRuntime_00464f78:
    FXCH ST(4)
physicalRuntime_00464f7a:
    FMUL dword ptr [ESP]
physicalRuntime_00464f7d:
    FLD dword ptr [ESP + 0xbc]
physicalRuntime_00464f84:
    FMUL st(0), ST(6)
physicalRuntime_00464f86:
    FADDP ST(1), ST(0)
physicalRuntime_00464f88:
    FXCH ST(3)
physicalRuntime_00464f8a:
    FMUL ST(5), ST(0)
physicalRuntime_00464f8c:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_00464f93:
    FMUL st(0), ST(2)
physicalRuntime_00464f95:
    FADDP ST(4), ST(0)
physicalRuntime_00464f97:
    FXCH ST(3)
physicalRuntime_00464f99:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_00464f9d:
    FLD ST(1)
physicalRuntime_00464f9f:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00464fa3:
    FADDP ST(7), ST(0)
physicalRuntime_00464fa5:
    FXCH ST(5)
physicalRuntime_00464fa7:
    FADDP ST(6), ST(0)
physicalRuntime_00464fa9:
    FMUL dword ptr [ESP + 0xc4]
physicalRuntime_00464fb0:
    FADDP ST(5), ST(0)
physicalRuntime_00464fb2:
    FXCH ST(4)
physicalRuntime_00464fb4:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_00464fb8:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_00464fbf:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_00464fc3:
    FMUL ST(1), ST(0)
physicalRuntime_00464fc5:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_00464fcc:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_00464fd0:
    FMUL ST(1), ST(0)
physicalRuntime_00464fd2:
    FXCH ST(1)
physicalRuntime_00464fd4:
    FADDP ST(3), ST(0)
physicalRuntime_00464fd6:
    FMUL ST(6), ST(0)
physicalRuntime_00464fd8:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_00464fdc:
    FMUL ST(6), ST(0)
physicalRuntime_00464fde:
    FXCH ST(6)
physicalRuntime_00464fe0:
    FADDP ST(3), ST(0)
physicalRuntime_00464fe2:
    FXCH ST(2)
physicalRuntime_00464fe4:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_00464fe8:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_00464fef:
    FMUL st(0), ST(1)
physicalRuntime_00464ff1:
    FADDP ST(6), ST(0)
physicalRuntime_00464ff3:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_00464ffa:
    FMUL st(0), ST(5)
physicalRuntime_00464ffc:
    FADDP ST(6), ST(0)
physicalRuntime_00464ffe:
    FXCH ST(5)
physicalRuntime_00465000:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_00465004:
    FLD dword ptr [ESP]
physicalRuntime_00465007:
    FMUL st(0), ST(5)
physicalRuntime_00465009:
    FXCH ST(3)
physicalRuntime_0046500b:
    FMULP ST(5), ST(0)
physicalRuntime_0046500d:
    FLD dword ptr [ESP + 0xbc]
physicalRuntime_00465014:
    FMUL st(0), ST(1)
physicalRuntime_00465016:
    FADDP ST(3), ST(0)
physicalRuntime_00465018:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_0046501f:
    FMUL st(0), ST(4)
physicalRuntime_00465021:
    FADDP ST(3), ST(0)
physicalRuntime_00465023:
    FXCH ST(2)
physicalRuntime_00465025:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_00465029:
    FMULP ST(1), ST(0)
physicalRuntime_0046502b:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_0046502f:
    FADDP ST(3), ST(0)
physicalRuntime_00465031:
    FADDP ST(2), ST(0)
physicalRuntime_00465033:
    FMUL dword ptr [ESP + 0xc4]
physicalRuntime_0046503a:
    FADDP ST(1), ST(0)
physicalRuntime_0046503c:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_00465040:
    CALL physicalRuntimeDependency0064ff38
physicalRuntime_00465045:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930fcc]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0046504b:
    MOV ECX,dword ptr [ECX + 0xc]
physicalRuntime_0046504e:
    CALL physicalRuntimeDependency0064d084
physicalRuntime_00465053:
    ADD EBX,0x30
physicalRuntime_00465056:
    INC ESI
physicalRuntime_00465057:
    CMP ESI,dword ptr [EDI + 0x4c]
physicalRuntime_0046505a:
    JL physicalRuntime_00464cc7
physicalRuntime_00465060:
    MOV EDI,dword ptr [ESP + 0xc]
physicalRuntime_00465064:
    ADD ESP,0xd0
physicalRuntime_0046506a:
    POP EBX
physicalRuntime_0046506b:
    POP ESI
physicalRuntime_0046506c:
    RET 0x8
