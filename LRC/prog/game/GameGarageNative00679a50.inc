// Complete 00679a50, source: recovery/native/output/garage_projection_inverse/function_00679a50.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_00679a50:
        FLD dword ptr [ESP + 0x8]
    native_00679a54:
        FLD dword ptr [ESP + 0xc]
    native_00679a58:
        FLD dword ptr [ESP + 0x14]
    native_00679a5c:
        FLD ST(0)
    native_00679a5e:
        FLD dword ptr [ESP + 0x18]
    native_00679a62:
        FLD ST(0)
    native_00679a64:
        FLD dword ptr [ESP + 0x20]
    native_00679a68:
        FMUL ST(1), ST(0)
    native_00679a6a:
        FLD dword ptr [ESP + 0x24]
    native_00679a6e:
        FMUL ST(4), ST(0)
    native_00679a70:
        FXCH ST(2)
    native_00679a72:
        FSUBP ST(4), ST(0)
    native_00679a74:
        FMUL st(0), ST(5)
    native_00679a76:
        FXCH ST(1)
    native_00679a78:
        FMUL st(0), ST(6)
    native_00679a7a:
        FSUBRP ST(1), ST(0)
    native_00679a7c:
        FXCH ST(3)
    native_00679a7e:
        FMULP ST(4), ST(0)
    native_00679a80:
        FMULP ST(4), ST(0)
    native_00679a82:
        FXCH ST(2)
    native_00679a84:
        FSUBP ST(3), ST(0)
    native_00679a86:
        FXCH ST(1)
    native_00679a88:
        FMUL dword ptr [ESP + 0x4]
    native_00679a8c:
        FXCH ST(1)
    native_00679a8e:
        FMUL dword ptr [ESP + 0x10]
    native_00679a92:
        FSUBP ST(1), ST(0)
    native_00679a94:
        FXCH ST(1)
    native_00679a96:
        FMUL dword ptr [ESP + 0x1c]
    native_00679a9a:
        FADDP ST(1), ST(0)
    native_00679a9c:
        RET 0x24
