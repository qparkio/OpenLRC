// Complete 00460ddc, source: recovery/native/output/garage_vehicle_creation_tail/function_00460ddc.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_00460ddc:
        PUSH EBP
    native_00460ddd:
        MOV EBP,ESP
    native_00460ddf:
        AND ESP,0xfffffff8
    native_00460de2:
        SUB ESP,0x10
    native_00460de5:
        MOV EAX,dword ptr [EBP + 0x8]
    native_00460de8:
        FLD dword ptr [EAX]
    native_00460dea:
        FSUB dword ptr [EDX]
    native_00460dec:
        FLD ST(0)
    native_00460dee:
        FMUL st(0), ST(0)
    native_00460df0:
        FLD dword ptr [EAX + 0x4]
    native_00460df3:
        FSUB dword ptr [EDX + 0x4]
    native_00460df6:
        FLD dword ptr [EAX + 0x8]
    native_00460df9:
        FLD ST(1)
    native_00460dfb:
        FMUL st(0), ST(0)
    native_00460dfd:
        FXCH ST(1)
    native_00460dff:
        FSUB dword ptr [EDX + 0x8]
    native_00460e02:
        FXCH ST(1)
    native_00460e04:
        FADDP ST(3), ST(0)
    native_00460e06:
        FLD ST(0)
    native_00460e08:
        FMUL st(0), ST(0)
    native_00460e0a:
        FADDP ST(3), ST(0)
    native_00460e0c:
        FXCH ST(2)
    native_00460e0e:
        FSQRT
    native_00460e10:
        FCOM dword ptr [lrcGarageFloat008fa5f0]
    native_00460e16:
        FNSTSW AX
    native_00460e18:
        SAHF
    native_00460e19:
        JZ native_00460f79
    native_00460e1f:
        FDIV ST(3), ST(0)
    native_00460e21:
        FDIV ST(1), ST(0)
    native_00460e23:
        FDIVP ST(2), ST(0)
    native_00460e25:
        MOV EAX,dword ptr [EBP + 0xc]
    native_00460e28:
        FLD ST(1)
    native_00460e2a:
        FLD dword ptr [EAX + 0x8]
    native_00460e2d:
        FLD ST(0)
    native_00460e2f:
        FCHS
    native_00460e31:
        FLD dword ptr [EAX + 0x4]
    native_00460e34:
        FXCH ST(1)
    native_00460e36:
        FMUL st(0), ST(4)
    native_00460e38:
        FXCH ST(1)
    native_00460e3a:
        FMUL ST(3), ST(0)
    native_00460e3c:
        FXCH ST(3)
    native_00460e3e:
        FADDP ST(1), ST(0)
    native_00460e40:
        FXCH ST(1)
    native_00460e42:
        FMUL st(0), ST(5)
    native_00460e44:
        FXCH ST(2)
    native_00460e46:
        FCHS
    native_00460e48:
        FLD dword ptr [EAX]
    native_00460e4a:
        FLD ST(0)
    native_00460e4c:
        FCHS
    native_00460e4e:
        FMUL st(0), ST(6)
    native_00460e50:
        FADDP ST(4), ST(0)
    native_00460e52:
        FXCH ST(1)
    native_00460e54:
        FMUL st(0), ST(6)
    native_00460e56:
        FXCH ST(1)
    native_00460e58:
        FMUL st(0), ST(4)
    native_00460e5a:
        FADDP ST(1), ST(0)
    native_00460e5c:
        FLD ST(1)
    native_00460e5e:
        FMUL st(0), ST(0)
    native_00460e60:
        FLD ST(3)
    native_00460e62:
        FMUL st(0), ST(0)
    native_00460e64:
        FADDP ST(1), ST(0)
    native_00460e66:
        FLD ST(1)
    native_00460e68:
        FMUL st(0), ST(0)
    native_00460e6a:
        FADDP ST(1), ST(0)
    native_00460e6c:
        FSQRT
    native_00460e6e:
        FCOM dword ptr [lrcGarageFloat008fa5f0]
    native_00460e74:
        FNSTSW AX
    native_00460e76:
        SAHF
    native_00460e77:
        JZ native_00460f54
    native_00460e7d:
        FDIV ST(2), ST(0)
    native_00460e7f:
        FDIV ST(3), ST(0)
    native_00460e81:
        FDIVP ST(1), ST(0)
    native_00460e83:
        FXCH ST(3)
    native_00460e85:
        FST dword ptr [ESP]
    native_00460e88:
        FLD ST(4)
    native_00460e8a:
        FCHS
    native_00460e8c:
        FXCH ST(4)
    native_00460e8e:
        FST dword ptr [ESP + 0x4]
    native_00460e92:
        FXCH ST(3)
    native_00460e94:
        FMUL ST(4), ST(0)
    native_00460e96:
        FLD ST(1)
    native_00460e98:
        FXCH ST(6)
    native_00460e9a:
        FST dword ptr [ESP + 0x8]
    native_00460e9e:
        FXCH ST(4)
    native_00460ea0:
        FMUL ST(6), ST(0)
    native_00460ea2:
        FXCH ST(6)
    native_00460ea4:
        FADDP ST(5), ST(0)
    native_00460ea6:
        FXCH ST(2)
    native_00460ea8:
        FMUL ST(3), ST(0)
    native_00460eaa:
        FLD ST(6)
    native_00460eac:
        FCHS
    native_00460eae:
        FMULP ST(6), ST(0)
    native_00460eb0:
        FXCH ST(5)
    native_00460eb2:
        FADDP ST(3), ST(0)
    native_00460eb4:
        FLD ST(0)
    native_00460eb6:
        FCHS
    native_00460eb8:
        FMUL st(0), ST(5)
    native_00460eba:
        FLD ST(6)
    native_00460ebc:
        FMUL st(0), ST(3)
    native_00460ebe:
        FADDP ST(1), ST(0)
    native_00460ec0:
        FXCH ST(5)
    native_00460ec2:
        FST dword ptr [ECX]
    native_00460ec4:
        XOR EAX,EAX
    native_00460ec6:
        FXCH ST(4)
    native_00460ec8:
        FST dword ptr [ECX + 0x4]
    native_00460ecb:
        FXCH ST(6)
    native_00460ecd:
        FST dword ptr [ECX + 0x8]
    native_00460ed0:
        MOV dword ptr [ECX + 0xc],EAX
    native_00460ed3:
        FXCH ST(2)
    native_00460ed5:
        FST dword ptr [ECX + 0x10]
    native_00460ed8:
        FXCH ST(3)
    native_00460eda:
        FST dword ptr [ECX + 0x14]
    native_00460edd:
        FXCH ST(1)
    native_00460edf:
        FSTP dword ptr [ECX + 0x18]
    native_00460ee2:
        MOV dword ptr [ECX + 0x1c],EAX
    native_00460ee5:
        FLD dword ptr [ESP + 0x4]
    native_00460ee9:
        FST dword ptr [ECX + 0x20]
    native_00460eec:
        FXCH ST(5)
    native_00460eee:
        FST dword ptr [ECX + 0x24]
    native_00460ef1:
        FLD dword ptr [ESP + 0x8]
    native_00460ef5:
        FST dword ptr [ECX + 0x28]
    native_00460ef8:
        MOV dword ptr [ECX + 0x2c],EAX
    native_00460efb:
        MOV EAX,ECX
    native_00460efd:
        FXCH ST(5)
    native_00460eff:
        FMUL dword ptr [EDX]
    native_00460f01:
        FXCH ST(4)
    native_00460f03:
        FMUL dword ptr [EDX + 0x4]
    native_00460f06:
        FADDP ST(4), ST(0)
    native_00460f08:
        FXCH ST(5)
    native_00460f0a:
        FMUL dword ptr [EDX + 0x8]
    native_00460f0d:
        FADDP ST(3), ST(0)
    native_00460f0f:
        FXCH ST(2)
    native_00460f11:
        FCHS
    native_00460f13:
        FSTP dword ptr [ECX + 0x30]
    native_00460f16:
        FXCH ST(4)
    native_00460f18:
        FMUL dword ptr [EDX]
    native_00460f1a:
        FXCH ST(1)
    native_00460f1c:
        FMUL dword ptr [EDX + 0x4]
    native_00460f1f:
        FADDP ST(1), ST(0)
    native_00460f21:
        FXCH ST(2)
    native_00460f23:
        FMUL dword ptr [EDX + 0x8]
    native_00460f26:
        FADDP ST(2), ST(0)
    native_00460f28:
        FXCH ST(1)
    native_00460f2a:
        FCHS
    native_00460f2c:
        FSTP dword ptr [ECX + 0x34]
    native_00460f2f:
        FXCH ST(1)
    native_00460f31:
        FMUL dword ptr [EDX]
    native_00460f33:
        FLD dword ptr [ESP]
    native_00460f36:
        FMUL dword ptr [EDX + 0x4]
    native_00460f39:
        FADDP ST(1), ST(0)
    native_00460f3b:
        FXCH ST(1)
    native_00460f3d:
        FMUL dword ptr [EDX + 0x8]
    native_00460f40:
        FADDP ST(1), ST(0)
    native_00460f42:
        FCHS
    native_00460f44:
        FSTP dword ptr [ECX + 0x38]
    native_00460f47:
        MOV dword ptr [ECX + 0x3c],0x3f800000
    native_00460f4e:
        MOV ESP,EBP
    native_00460f50:
        POP EBP
    native_00460f51:
        RET 0x8
    native_00460f54:
        FSTP ST(1)
    native_00460f56:
        FSTP ST(2)
    native_00460f58:
        FSTP ST(0)
    native_00460f5a:
        FSTP ST(0)
    native_00460f5c:
        FLD dword ptr [lrcGarageFloat008fa5f0]
    native_00460f62:
        FLD dword ptr [lrcGarageFloat008fa5f0]
    native_00460f68:
        FLD dword ptr [lrcGarageFloat008fa5f0]
    native_00460f6e:
        FXCH ST(1)
    native_00460f70:
        FXCH ST(2)
    native_00460f72:
        FXCH ST(1)
    native_00460f74:
        JMP native_00460e83
    native_00460f79:
        FSTP ST(1)
    native_00460f7b:
        FSTP ST(0)
    native_00460f7d:
        FSTP ST(0)
    native_00460f7f:
        FSTP ST(0)
    native_00460f81:
        FLD dword ptr [lrcGarageFloat008fa5f0]
    native_00460f87:
        FLD dword ptr [lrcGarageFloat008fa5f0]
    native_00460f8d:
        FLD dword ptr [lrcGarageFloat008fa5f0]
    native_00460f93:
        FXCH ST(1)
    native_00460f95:
        JMP native_00460e25
