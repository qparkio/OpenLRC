// Native part_relative, source-only transcription from output/garage_ground_clone_and_segment_helpers.
native_00563c2f:
    MOV ECX,dword ptr [EBP + 0x8]
native_00563c32:
    MOV EAX,dword ptr [ECX]
native_00563c34:
    MOV EDX,dword ptr [EBP + -0x40]
native_00563c37:
    MOV dword ptr [EBX + ESI*0x8 + 0x40],EAX
native_00563c3b:
    MOV EDI,dword ptr [ECX + 0x4]
native_00563c3e:
    MOV dword ptr [EBX + ESI*0x8 + 0x44],EDI
native_00563c42:
    MOV EAX,dword ptr [ECX + 0x8]
native_00563c45:
    MOV EDI,dword ptr [EBP + -0x5c]
native_00563c48:
    MOV dword ptr [EBX + ESI*0x8 + 0x48],EAX
native_00563c4c:
    MOV EAX,dword ptr [ECX + 0xc]
native_00563c4f:
    MOV dword ptr [EBX + ESI*0x8 + 0x4c],EAX
native_00563c53:
    MOV EAX,dword ptr [ECX + 0x10]
native_00563c56:
    MOV dword ptr [EBX + ESI*0x8 + 0x50],EAX
native_00563c5a:
    MOV EAX,dword ptr [ECX + 0x14]
native_00563c5d:
    MOV dword ptr [EBX + ESI*0x8 + 0x54],EAX
native_00563c61:
    MOV EAX,dword ptr [ECX + 0x18]
native_00563c64:
    MOV dword ptr [EBX + ESI*0x8 + 0x58],EAX
native_00563c68:
    MOV EAX,dword ptr [ECX + 0x1c]
native_00563c6b:
    MOV dword ptr [EBX + ESI*0x8 + 0x5c],EAX
native_00563c6f:
    MOV EAX,dword ptr [ECX + 0x20]
native_00563c72:
    MOV dword ptr [EBX + ESI*0x8 + 0x60],EAX
native_00563c76:
    MOV EAX,dword ptr [ECX + 0x24]
native_00563c79:
    MOV dword ptr [EBX + ESI*0x8 + 0x64],EAX
native_00563c7d:
    MOV EAX,dword ptr [ECX + 0x28]
native_00563c80:
    MOV dword ptr [EBX + ESI*0x8 + 0x68],EAX
native_00563c84:
    MOV EAX,dword ptr [ECX + 0x2c]
native_00563c87:
    MOV dword ptr [EBX + ESI*0x8 + 0x6c],EAX
native_00563c8b:
    FLD dword ptr [EDX + 0x2c]
native_00563c8e:
    FLD dword ptr [EDX + 0x1c]
native_00563c91:
    FMUL st(0), ST(1)
native_00563c93:
    FST dword ptr [EBP + -0x3c]
native_00563c96:
    FLD dword ptr [EDX + 0x20]
native_00563c99:
    FLD ST(0)
native_00563c9b:
    FMUL dword ptr [EDX + 0x30]
native_00563c9e:
    FST dword ptr [EBP + -0x38]
native_00563ca1:
    FLD dword ptr [EDX + 0x28]
native_00563ca4:
    FLD ST(0)
native_00563ca6:
    FMUL dword ptr [EDX + 0x38]
native_00563ca9:
    FST dword ptr [EBP + -0x34]
native_00563cac:
    FLD dword ptr [EDX + 0x3c]
native_00563caf:
    FMULP ST(5), ST(0)
native_00563cb1:
    FLD dword ptr [EDX + 0x34]
native_00563cb4:
    FLD ST(0)
native_00563cb6:
    FMULP ST(4), ST(0)
native_00563cb8:
    FXCH ST(3)
native_00563cba:
    FADDP ST(5), ST(0)
native_00563cbc:
    FLD dword ptr [EDX + 0x24]
native_00563cbf:
    FLD ST(0)
native_00563cc1:
    FMULP ST(2), ST(0)
native_00563cc3:
    FXCH ST(1)
native_00563cc5:
    FADDP ST(5), ST(0)
native_00563cc7:
    FMUL st(0), ST(5)
native_00563cc9:
    FMULP ST(2), ST(0)
native_00563ccb:
    FXCH ST(1)
native_00563ccd:
    FSUBP ST(3), ST(0)
native_00563ccf:
    FLD ST(1)
native_00563cd1:
    FMULP ST(1), ST(0)
native_00563cd3:
    FLD ST(3)
native_00563cd5:
    FLD dword ptr [EDX + 0x3c]
native_00563cd8:
    FMUL ST(2), ST(0)
native_00563cda:
    FXCH ST(2)
native_00563cdc:
    FSUBP ST(4), ST(0)
native_00563cde:
    FLD dword ptr [EDX + 0x30]
native_00563ce1:
    FLD ST(0)
native_00563ce3:
    FXCH ST(2)
native_00563ce5:
    FMUL st(0), ST(3)
native_00563ce7:
    FLD dword ptr [EDX + 0x38]
native_00563cea:
    FMUL ST(3), ST(0)
native_00563cec:
    FXCH ST(5)
native_00563cee:
    FCHS
native_00563cf0:
    FXCH ST(3)
native_00563cf2:
    FMUL dword ptr [EDX + 0x1c]
native_00563cf5:
    FSUBP ST(6), ST(0)
native_00563cf7:
    FLD ST(4)
native_00563cf9:
    FMUL st(0), ST(2)
native_00563cfb:
    FSUBP ST(1), ST(0)
native_00563cfd:
    FDIV st(0), ST(5)
native_00563cff:
    FSTP dword ptr [EBP + -0x30]
native_00563d02:
    FXCH ST(1)
native_00563d04:
    FMUL st(0), ST(2)
native_00563d06:
    FLD dword ptr [EDX + 0x24]
native_00563d09:
    FMUL ST(4), ST(0)
native_00563d0b:
    FXCH ST(4)
native_00563d0d:
    FADDP ST(1), ST(0)
native_00563d0f:
    FDIV st(0), ST(4)
native_00563d11:
    FXCH ST(3)
native_00563d13:
    FMUL ST(5), ST(0)
native_00563d15:
    FXCH ST(3)
native_00563d17:
    FSTP dword ptr [EBP + -0x2c]
native_00563d1a:
    FLD dword ptr [EBP + -0x38]
native_00563d1d:
    FSUBRP ST(5), ST(0)
native_00563d1f:
    FXCH ST(3)
native_00563d21:
    FDIV ST(4), ST(0)
native_00563d23:
    FXCH ST(4)
native_00563d25:
    FSTP dword ptr [EBP + -0x38]
native_00563d28:
    FLD dword ptr [EDX + 0x28]
native_00563d2b:
    FLD ST(0)
native_00563d2d:
    FCHS
native_00563d2f:
    FMUL st(0), ST(2)
native_00563d31:
    FLD dword ptr [EDX + 0x34]
native_00563d34:
    FLD ST(0)
native_00563d36:
    FMUL st(0), ST(6)
native_00563d38:
    FADDP ST(2), ST(0)
native_00563d3a:
    FXCH ST(1)
native_00563d3c:
    FDIV st(0), ST(6)
native_00563d3e:
    FLD ST(1)
native_00563d40:
    FXCH ST(1)
native_00563d42:
    FSTP dword ptr [EBP + -0x28]
native_00563d45:
    FMUL st(0), ST(4)
native_00563d47:
    FXCH ST(2)
native_00563d49:
    FMUL ST(4), ST(0)
native_00563d4b:
    FLD dword ptr [EDX + 0x1c]
native_00563d4e:
    FMUL ST(4), ST(0)
native_00563d50:
    FXCH ST(3)
native_00563d52:
    FSUBP ST(4), ST(0)
native_00563d54:
    FXCH ST(3)
native_00563d56:
    FDIV st(0), ST(6)
native_00563d58:
    FXCH ST(2)
native_00563d5a:
    FCHS
native_00563d5c:
    FMUL ST(5), ST(0)
native_00563d5e:
    FXCH ST(2)
native_00563d60:
    FST dword ptr [EBP + -0x24]
native_00563d63:
    FXCH ST(4)
native_00563d65:
    FADDP ST(5), ST(0)
native_00563d67:
    FXCH ST(4)
native_00563d69:
    FDIV st(0), ST(5)
native_00563d6b:
    FSTP dword ptr [EBP + -0x20]
native_00563d6e:
    FLD dword ptr [EDX + 0x2c]
native_00563d71:
    FMUL st(0), ST(4)
native_00563d73:
    FLD dword ptr [EBP + -0x34]
native_00563d76:
    FSUBRP ST(1), ST(0)
native_00563d78:
    FDIV st(0), ST(5)
native_00563d7a:
    FST dword ptr [EBP + -0x34]
native_00563d7d:
    FXCH ST(1)
native_00563d7f:
    FMUL dword ptr [EDX + 0x38]
native_00563d82:
    FLD dword ptr [EDX + 0x20]
native_00563d85:
    FMUL ST(5), ST(0)
native_00563d87:
    FXCH ST(5)
native_00563d89:
    FADDP ST(1), ST(0)
native_00563d8b:
    FDIV st(0), ST(5)
native_00563d8d:
    FXCH ST(4)
native_00563d8f:
    FMULP ST(2), ST(0)
native_00563d91:
    FXCH ST(3)
native_00563d93:
    FST dword ptr [EBP + -0x1c]
native_00563d96:
    FLD dword ptr [EBP + -0x3c]
native_00563d99:
    FSUBRP ST(2), ST(0)
native_00563d9b:
    FXCH ST(4)
native_00563d9d:
    FDIVP ST(1), ST(0)
native_00563d9f:
    FST dword ptr [EBP + -0x3c]
native_00563da2:
    FLD dword ptr [EDX + 0x48]
native_00563da5:
    FLD dword ptr [EDX + 0x44]
native_00563da8:
    FLD ST(1)
native_00563daa:
    FMULP ST(5), ST(0)
native_00563dac:
    FLD ST(0)
native_00563dae:
    FLD dword ptr [EBP + -0x28]
native_00563db1:
    FMUL ST(1), ST(0)
native_00563db3:
    FXCH ST(1)
native_00563db5:
    FADDP ST(6), ST(0)
native_00563db7:
    FXCH ST(5)
native_00563db9:
    FCHS
native_00563dbb:
    FLD dword ptr [EBP + -0x30]
native_00563dbe:
    FCHS
native_00563dc0:
    FMUL dword ptr [EDX + 0x40]
native_00563dc3:
    FADDP ST(1), ST(0)
native_00563dc5:
    FLD ST(2)
native_00563dc7:
    FMULP ST(7), ST(0)
native_00563dc9:
    FLD ST(1)
native_00563dcb:
    FMULP ST(5), ST(0)
native_00563dcd:
    FXCH ST(4)
native_00563dcf:
    FADDP ST(6), ST(0)
native_00563dd1:
    FXCH ST(5)
native_00563dd3:
    FCHS
native_00563dd5:
    FXCH ST(2)
native_00563dd7:
    FMULP ST(1), ST(0)
native_00563dd9:
    FLD dword ptr [EBP + -0x2c]
native_00563ddc:
    FCHS
native_00563dde:
    FMUL dword ptr [EDX + 0x40]
native_00563de1:
    FADDP ST(2), ST(0)
native_00563de3:
    FXCH ST(1)
native_00563de5:
    FSTP dword ptr [EBP + -0x18]
native_00563de8:
    FXCH ST(3)
native_00563dea:
    FMUL dword ptr [EBP + -0x20]
native_00563ded:
    FADDP ST(3), ST(0)
native_00563def:
    FXCH ST(2)
native_00563df1:
    FCHS
native_00563df3:
    FLD dword ptr [EBP + -0x38]
native_00563df6:
    FCHS
native_00563df8:
    FMUL dword ptr [EDX + 0x40]
native_00563dfb:
    FADDP ST(1), ST(0)
native_00563dfd:
    ADD EDX,0x108
native_00563e03:
    FSTP dword ptr [EBP + -0x14]
native_00563e06:
    FLD dword ptr [ECX + 0x8]
native_00563e09:
    FLD ST(0)
native_00563e0b:
    FLD dword ptr [EBP + -0x34]
native_00563e0e:
    FMUL ST(1), ST(0)
native_00563e10:
    FLD dword ptr [ECX + 0x4]
native_00563e13:
    FLD ST(0)
native_00563e15:
    FMUL st(0), ST(5)
native_00563e17:
    FADDP ST(3), ST(0)
native_00563e19:
    FLD dword ptr [ECX]
native_00563e1b:
    FLD dword ptr [EBP + -0x30]
native_00563e1e:
    FMUL ST(1), ST(0)
native_00563e20:
    FXCH ST(1)
native_00563e22:
    FADDP ST(4), ST(0)
native_00563e24:
    FXCH ST(3)
native_00563e26:
    FSTP dword ptr [EBP - 0x8c]
native_00563e2c:
    MOV EAX,dword ptr [EBP - 0x8c]
native_00563e32:
    FLD dword ptr [ECX + 0x14]
native_00563e35:
    FMUL st(0), ST(2)
native_00563e37:
    FLD dword ptr [ECX + 0x10]
native_00563e3a:
    FMUL st(0), ST(6)
native_00563e3c:
    FADDP ST(1), ST(0)
native_00563e3e:
    FLD dword ptr [ECX + 0xc]
native_00563e41:
    FMUL st(0), ST(4)
native_00563e43:
    FADDP ST(1), ST(0)
native_00563e45:
    FSTP dword ptr [EBP + -0x80]
native_00563e48:
    FLD dword ptr [ECX + 0x20]
native_00563e4b:
    FMUL st(0), ST(2)
native_00563e4d:
    FLD dword ptr [ECX + 0x1c]
native_00563e50:
    FMUL st(0), ST(6)
native_00563e52:
    FADDP ST(1), ST(0)
native_00563e54:
    FLD dword ptr [ECX + 0x18]
native_00563e57:
    FMUL st(0), ST(4)
native_00563e59:
    FADDP ST(1), ST(0)
native_00563e5b:
    FSTP dword ptr [EBP + -0x74]
native_00563e5e:
    FLD dword ptr [ECX + 0x2c]
native_00563e61:
    FLD dword ptr [ECX + 0x24]
native_00563e64:
    FXCH ST(1)
native_00563e66:
    FMUL ST(3), ST(0)
native_00563e68:
    FXCH ST(3)
native_00563e6a:
    FADDP ST(7), ST(0)
native_00563e6c:
    FLD dword ptr [ECX + 0x28]
native_00563e6f:
    FMUL ST(6), ST(0)
native_00563e71:
    FXCH ST(6)
native_00563e73:
    FADDP ST(7), ST(0)
native_00563e75:
    FMUL ST(3), ST(0)
native_00563e77:
    FXCH ST(3)
native_00563e79:
    FADDP ST(6), ST(0)
native_00563e7b:
    FXCH ST(5)
native_00563e7d:
    FSTP dword ptr [EBP + -0x68]
native_00563e80:
    FLD dword ptr [EBP + -0x1c]
native_00563e83:
    FMUL ST(3), ST(0)
native_00563e85:
    FLD dword ptr [EBP + -0x24]
native_00563e88:
    FMUL ST(6), ST(0)
native_00563e8a:
    FXCH ST(6)
native_00563e8c:
    FADDP ST(4), ST(0)
native_00563e8e:
    FLD dword ptr [ECX]
native_00563e90:
    FLD dword ptr [EBP + -0x2c]
native_00563e93:
    FMUL ST(1), ST(0)
native_00563e95:
    FXCH ST(1)
native_00563e97:
    FADDP ST(5), ST(0)
native_00563e99:
    FXCH ST(4)
native_00563e9b:
    FSTP dword ptr [EBP - 0x88]
native_00563ea1:
    FLD dword ptr [ECX + 0x14]
native_00563ea4:
    FMUL st(0), ST(1)
native_00563ea6:
    FLD dword ptr [ECX + 0x10]
native_00563ea9:
    FMUL st(0), ST(7)
native_00563eab:
    FADDP ST(1), ST(0)
native_00563ead:
    FLD dword ptr [ECX + 0xc]
native_00563eb0:
    FMUL st(0), ST(5)
native_00563eb2:
    FADDP ST(1), ST(0)
native_00563eb4:
    FSTP dword ptr [EBP + -0x7c]
native_00563eb7:
    FLD dword ptr [ECX + 0x20]
native_00563eba:
    FMUL st(0), ST(1)
native_00563ebc:
    FXCH ST(1)
native_00563ebe:
    FMUL st(0), ST(2)
native_00563ec0:
    FLD dword ptr [ECX + 0x1c]
native_00563ec3:
    FMUL st(0), ST(7)
native_00563ec5:
    FADDP ST(2), ST(0)
native_00563ec7:
    FLD dword ptr [ECX + 0x18]
native_00563eca:
    FMUL st(0), ST(5)
native_00563ecc:
    FADDP ST(2), ST(0)
native_00563ece:
    FXCH ST(1)
native_00563ed0:
    FSTP dword ptr [EBP + -0x70]
native_00563ed3:
    FXCH ST(4)
native_00563ed5:
    FMUL ST(5), ST(0)
native_00563ed7:
    FXCH ST(2)
native_00563ed9:
    FMUL ST(3), ST(0)
native_00563edb:
    FLD dword ptr [EBP + -0x18]
native_00563ede:
    FADDP ST(5), ST(0)
native_00563ee0:
    FXCH ST(5)
native_00563ee2:
    FADDP ST(4), ST(0)
native_00563ee4:
    FXCH ST(2)
native_00563ee6:
    FADDP ST(3), ST(0)
native_00563ee8:
    FXCH ST(2)
native_00563eea:
    FSTP dword ptr [EBP + -0x64]
native_00563eed:
    FLD dword ptr [ECX + 0x8]
native_00563ef0:
    FLD dword ptr [EBP + -0x3c]
native_00563ef3:
    FMUL ST(1), ST(0)
native_00563ef5:
    FMUL ST(2), ST(0)
native_00563ef7:
    FLD dword ptr [ECX + 0x4]
native_00563efa:
    FLD dword ptr [EBP + -0x20]
native_00563efd:
    FMUL ST(1), ST(0)
native_00563eff:
    FXCH ST(1)
native_00563f01:
    FADDP ST(3), ST(0)
native_00563f03:
    FMUL ST(4), ST(0)
native_00563f05:
    FLD dword ptr [ECX]
native_00563f07:
    FLD dword ptr [EBP + -0x38]
native_00563f0a:
    FMUL ST(1), ST(0)
native_00563f0c:
    FXCH ST(1)
native_00563f0e:
    FADDP ST(4), ST(0)
native_00563f10:
    FMUL ST(6), ST(0)
native_00563f12:
    FXCH ST(3)
native_00563f14:
    FSTP dword ptr [EBP - 0x84]
native_00563f1a:
    FLD dword ptr [ECX + 0x14]
native_00563f1d:
    FMUL st(0), ST(2)
native_00563f1f:
    FLD dword ptr [ECX + 0x10]
native_00563f22:
    FMUL st(0), ST(2)
native_00563f24:
    FADDP ST(1), ST(0)
native_00563f26:
    FLD dword ptr [ECX + 0xc]
native_00563f29:
    FMUL st(0), ST(4)
native_00563f2b:
    FADDP ST(1), ST(0)
native_00563f2d:
    FSTP dword ptr [EBP + -0x78]
native_00563f30:
    FLD dword ptr [ECX + 0x20]
native_00563f33:
    FMULP ST(2), ST(0)
native_00563f35:
    FLD dword ptr [ECX + 0x1c]
native_00563f38:
    FMULP ST(1), ST(0)
native_00563f3a:
    FADDP ST(1), ST(0)
native_00563f3c:
    FLD dword ptr [ECX + 0x18]
native_00563f3f:
    FMULP ST(2), ST(0)
native_00563f41:
    FADDP ST(1), ST(0)
native_00563f43:
    FSTP dword ptr [EBP + -0x6c]
native_00563f46:
    FLD dword ptr [EBP + -0x14]
native_00563f49:
    FADDP ST(1), ST(0)
native_00563f4b:
    FADDP ST(1), ST(0)
native_00563f4d:
    FADDP ST(1), ST(0)
native_00563f4f:
    FSTP dword ptr [EBP + -0x60]
native_00563f52:
    MOV dword ptr [EBX + ESI*0x8 + 0x10],EAX
native_00563f56:
    MOV EAX,dword ptr [EBP - 0x88]
native_00563f5c:
    MOV dword ptr [EBX + ESI*0x8 + 0x14],EAX
native_00563f60:
    MOV EAX,dword ptr [EBP - 0x84]
native_00563f66:
    MOV dword ptr [EBX + ESI*0x8 + 0x18],EAX
native_00563f6a:
    MOV EAX,dword ptr [EBP + -0x80]
native_00563f6d:
    MOV dword ptr [EBX + ESI*0x8 + 0x1c],EAX
native_00563f71:
    MOV EAX,dword ptr [EBP + -0x7c]
native_00563f74:
    MOV dword ptr [EBX + ESI*0x8 + 0x20],EAX
native_00563f78:
    MOV EAX,dword ptr [EBP + -0x78]
native_00563f7b:
    MOV dword ptr [EBX + ESI*0x8 + 0x24],EAX
native_00563f7f:
    MOV EAX,dword ptr [EBP + -0x74]
native_00563f82:
    MOV dword ptr [EBX + ESI*0x8 + 0x28],EAX
native_00563f86:
    MOV EAX,dword ptr [EBP + -0x70]
native_00563f89:
    MOV dword ptr [EBX + ESI*0x8 + 0x2c],EAX
native_00563f8d:
    MOV EAX,dword ptr [EBP + -0x6c]
native_00563f90:
    MOV dword ptr [EBX + ESI*0x8 + 0x30],EAX
native_00563f94:
    MOV EAX,dword ptr [EBP + -0x68]
native_00563f97:
    MOV dword ptr [EBX + ESI*0x8 + 0x34],EAX
native_00563f9b:
    MOV EAX,dword ptr [EBP + -0x64]
native_00563f9e:
    MOV dword ptr [EBX + ESI*0x8 + 0x38],EAX
native_00563fa2:
    MOV EAX,dword ptr [EBP + -0x60]
native_00563fa5:
    MOV dword ptr [EBX + ESI*0x8 + 0x3c],EAX
native_00563fa9:
    MOV byte ptr [EBX + ESI*0x8 + 0x74],0x1
native_00563fae:
    MOV EAX,dword ptr [EBP + -0x48]
native_00563fb1:
    MOV dword ptr [EBX + ESI*0x8 + 0x198],EDX
native_00563fb8:
    MOV dword ptr [EBX + ESI*0x8 + 0x160],0x0
