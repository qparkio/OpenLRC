// Complete 006e4c90, source: recovery/native/output/garage_visual_registry_tail/function_006e4c90.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_006e4c90:
        SUB ESP,0x44
    native_006e4c93:
        MOV EAX,dword ptr [ESP + 0x50]
    native_006e4c97:
        FLD dword ptr [ECX]
    native_006e4c99:
        FST dword ptr [ESP + 0xc]
    native_006e4c9d:
        FLD dword ptr [EDX]
    native_006e4c9f:
        FSUB st(0), ST(1)
    native_006e4ca1:
        FLD dword ptr [ECX + 0x4]
    native_006e4ca4:
        FST dword ptr [ESP + 0x8]
    native_006e4ca8:
        FLD dword ptr [EDX + 0x4]
    native_006e4cab:
        FSUB st(0), ST(1)
    native_006e4cad:
        FST dword ptr [ESP + 0x20]
    native_006e4cb1:
        FLD dword ptr [ECX + 0x8]
    native_006e4cb4:
        FST dword ptr [ESP + 0x4]
    native_006e4cb8:
        XOR ECX,ECX
    native_006e4cba:
        FLD dword ptr [EDX + 0x8]
    native_006e4cbd:
        FSUB st(0), ST(1)
    native_006e4cbf:
        MOV EDX,dword ptr [ESP + 0x48]
    native_006e4cc3:
        FST dword ptr [ESP + 0x1c]
    native_006e4cc7:
        FLD dword ptr [EDX]
    native_006e4cc9:
        FSUBRP ST(6), ST(0)
    native_006e4ccb:
        FLD dword ptr [EDX + 0x4]
    native_006e4cce:
        FSUBRP ST(4), ST(0)
    native_006e4cd0:
        FLD ST(0)
    native_006e4cd2:
        FMUL st(0), ST(4)
    native_006e4cd4:
        FXCH ST(4)
    native_006e4cd6:
        FST dword ptr [ESP + 0x14]
    native_006e4cda:
        FXCH ST(1)
    native_006e4cdc:
        FMUL st(0), ST(6)
    native_006e4cde:
        FLD dword ptr [EDX + 0x8]
    native_006e4ce1:
        FSUBRP ST(3), ST(0)
    native_006e4ce3:
        MOV EDX,dword ptr [ESP + 0x4c]
    native_006e4ce7:
        FXCH ST(2)
    native_006e4ce9:
        FST dword ptr [ESP + 0x18]
    native_006e4ced:
        FLD dword ptr [EAX]
    native_006e4cef:
        FSUBR dword ptr [EDX]
    native_006e4cf1:
        FSTP dword ptr [ESP + 0x24]
    native_006e4cf5:
        FLD dword ptr [EAX + 0x4]
    native_006e4cf8:
        FSUBR dword ptr [EDX + 0x4]
    native_006e4cfb:
        FSTP dword ptr [ESP + 0x10]
    native_006e4cff:
        FLD dword ptr [EAX + 0x8]
    native_006e4d02:
        FSUBR dword ptr [EDX + 0x8]
    native_006e4d05:
        FSTP dword ptr [ESP + 0x28]
    native_006e4d09:
        FLD ST(3)
    native_006e4d0b:
        FMUL st(0), ST(1)
    native_006e4d0d:
        FSUBRP ST(5), ST(0)
    native_006e4d0f:
        FLD ST(5)
    native_006e4d11:
        FMULP ST(1), ST(0)
    native_006e4d13:
        FSUBP ST(2), ST(0)
    native_006e4d15:
        FXCH ST(1)
    native_006e4d17:
        FST dword ptr [ESP + 0x30]
    native_006e4d1b:
        FXCH ST(2)
    native_006e4d1d:
        FMUL st(0), ST(5)
    native_006e4d1f:
        FLD ST(4)
    native_006e4d21:
        FMULP ST(2), ST(0)
    native_006e4d23:
        FSUBP ST(1), ST(0)
    native_006e4d25:
        FST dword ptr [ESP + 0x2c]
    native_006e4d29:
        FLD ST(2)
    native_006e4d2b:
        FMUL dword ptr [ESP + 0x24]
    native_006e4d2f:
        FXCH ST(2)
    native_006e4d31:
        FMUL dword ptr [ESP + 0x10]
    native_006e4d35:
        FADDP ST(2), ST(0)
    native_006e4d37:
        FMUL dword ptr [ESP + 0x28]
    native_006e4d3b:
        FADDP ST(1), ST(0)
    native_006e4d3d:
        FLD dword ptr [lrcGarageFloat00904940]
    native_006e4d43:
        FADD st(0), ST(1)
    native_006e4d45:
        FSTP dword ptr [ESP]
    native_006e4d48:
        MOV EAX,dword ptr [ESP]
    native_006e4d4b:
        AND EAX,0x7fffffff
    native_006e4d50:
        MOV dword ptr [ESP],EAX
    native_006e4d53:
        FLD dword ptr [ESP]
    native_006e4d56:
        FCOMP dword ptr [lrcGarageFloat00904944]
    native_006e4d5c:
        FNSTSW AX
    native_006e4d5e:
        SAHF
    native_006e4d5f:
        MOV EAX,0x1
    native_006e4d64:
        JC native_006e4d68
    native_006e4d66:
        MOV EAX,ECX
    native_006e4d68:
        MOVZX EAX,AL
    native_006e4d6b:
        TEST EAX,EAX
    native_006e4d6d:
        FLD dword ptr [EDX]
    native_006e4d6f:
        FLD dword ptr [EDX + 0x4]
    native_006e4d72:
        FLD dword ptr [EDX + 0x8]
    native_006e4d75:
        JZ native_006e4d91
    native_006e4d77:
        FSTP ST(5)
    native_006e4d79:
        FSTP ST(3)
    native_006e4d7b:
        FSTP ST(4)
    native_006e4d7d:
        FSTP ST(0)
    native_006e4d7f:
        FSTP ST(1)
    native_006e4d81:
        FSTP ST(0)
    native_006e4d83:
        FSTP ST(0)
    native_006e4d85:
        FLD dword ptr [lrcGarageFloat0090494c]
    native_006e4d8b:
        ADD ESP,0x44
    native_006e4d8e:
        RET 0x14
    native_006e4d91:
        FLD dword ptr [lrcGarageFloat00904948]
    native_006e4d97:
        FDIVR ST(4), ST(0)
    native_006e4d99:
        FXCH ST(3)
    native_006e4d9b:
        FSUB dword ptr [ESP + 0xc]
    native_006e4d9f:
        FMUL ST(5), ST(0)
    native_006e4da1:
        FSTP dword ptr [ESP + 0x34]
    native_006e4da5:
        FXCH ST(1)
    native_006e4da7:
        FSUB dword ptr [ESP + 0x8]
    native_006e4dab:
        FXCH ST(1)
    native_006e4dad:
        FSUB dword ptr [ESP + 0x4]
    native_006e4db1:
        FLD dword ptr [ESP + 0x30]
    native_006e4db5:
        FMUL st(0), ST(2)
    native_006e4db7:
        FADDP ST(5), ST(0)
    native_006e4db9:
        FLD dword ptr [ESP + 0x2c]
    native_006e4dbd:
        FMUL st(0), ST(1)
    native_006e4dbf:
        FADDP ST(5), ST(0)
    native_006e4dc1:
        FXCH ST(3)
    native_006e4dc3:
        FMUL ST(4), ST(0)
    native_006e4dc5:
        FXCH ST(2)
    native_006e4dc7:
        FCOMP ST(4)
    native_006e4dc9:
        FNSTSW AX
    native_006e4dcb:
        SAHF
    native_006e4dcc:
        FLD dword ptr [ESP + 0x34]
    native_006e4dd0:
        JBE native_006e4ddf
    native_006e4dd2:
        FLD dword ptr [lrcGarageFloat00904940]
    native_006e4dd8:
        FCOMP ST(5)
    native_006e4dda:
        FNSTSW AX
    native_006e4ddc:
        SAHF
    native_006e4ddd:
        JC native_006e4df9
    native_006e4ddf:
        FSTP ST(0)
    native_006e4de1:
        FSTP ST(0)
    native_006e4de3:
        FSTP ST(1)
    native_006e4de5:
        FSTP ST(0)
    native_006e4de7:
        FSTP ST(2)
    native_006e4de9:
        FSTP ST(1)
    native_006e4deb:
        FSTP ST(0)
    native_006e4ded:
        FLD dword ptr [lrcGarageFloat0090494c]
    native_006e4df3:
        ADD ESP,0x44
    native_006e4df6:
        RET 0x14
    native_006e4df9:
        FXCH ST(2)
    native_006e4dfb:
        FSTP dword ptr [ESP + 0x38]
    native_006e4dff:
        FLD ST(0)
    native_006e4e01:
        MOV EAX,dword ptr [ESP + 0x54]
    native_006e4e05:
        FXCH ST(5)
    native_006e4e07:
        FSTP dword ptr [ESP + 0x3c]
    native_006e4e0b:
        MOV EDX,dword ptr [ESP + 0x58]
    native_006e4e0f:
        FXCH ST(3)
    native_006e4e11:
        FSTP dword ptr [ESP + 0x40]
    native_006e4e15:
        FLD dword ptr [ESP + 0x28]
    native_006e4e19:
        FMUL ST(4), ST(0)
    native_006e4e1b:
        FCHS
    native_006e4e1d:
        FMUL st(0), ST(1)
    native_006e4e1f:
        FLD dword ptr [ESP + 0x10]
    native_006e4e23:
        FLD ST(0)
    native_006e4e25:
        FCHS
    native_006e4e27:
        FMUL st(0), ST(4)
    native_006e4e29:
        FADDP ST(6), ST(0)
    native_006e4e2b:
        FMULP ST(2), ST(0)
    native_006e4e2d:
        FLD dword ptr [ESP + 0x24]
    native_006e4e31:
        FMUL ST(3), ST(0)
    native_006e4e33:
        FXCH ST(3)
    native_006e4e35:
        FADDP ST(1), ST(0)
    native_006e4e37:
        FXCH ST(2)
    native_006e4e39:
        FCHS
    native_006e4e3b:
        FMULP ST(3), ST(0)
    native_006e4e3d:
        FADDP ST(2), ST(0)
    native_006e4e3f:
        FXCH ST(2)
    native_006e4e41:
        FMUL ST(3), ST(0)
    native_006e4e43:
        FLD dword ptr [ESP + 0x14]
    native_006e4e47:
        FMUL st(0), ST(3)
    native_006e4e49:
        FADDP ST(4), ST(0)
    native_006e4e4b:
        FLD dword ptr [ESP + 0x18]
    native_006e4e4f:
        FMUL st(0), ST(2)
    native_006e4e51:
        FADDP ST(4), ST(0)
    native_006e4e53:
        FXCH ST(3)
    native_006e4e55:
        FCHS
    native_006e4e57:
        FLD dword ptr [ESP + 0x38]
    native_006e4e5b:
        FMUL ST(1), ST(0)
    native_006e4e5d:
        FXCH ST(1)
    native_006e4e5f:
        FSTP dword ptr [EAX]
    native_006e4e61:
        FLD dword ptr [ESP + 0x3c]
    native_006e4e65:
        FMULP ST(4), ST(0)
    native_006e4e67:
        FLD dword ptr [ESP + 0x20]
    native_006e4e6b:
        FMULP ST(3), ST(0)
    native_006e4e6d:
        FXCH ST(2)
    native_006e4e6f:
        FADDP ST(3), ST(0)
    native_006e4e71:
        FLD dword ptr [ESP + 0x1c]
    native_006e4e75:
        FMULP ST(1), ST(0)
    native_006e4e77:
        FADDP ST(2), ST(0)
    native_006e4e79:
        FMULP ST(1), ST(0)
    native_006e4e7b:
        FSTP dword ptr [EDX]
    native_006e4e7d:
        FLD dword ptr [ESP + 0x40]
    native_006e4e81:
        ADD ESP,0x44
    native_006e4e84:
        RET 0x14
