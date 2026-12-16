// Complete segment, source: recovery/native/output/garage_save_and_world_dependencies/function_0045f99c.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_0045fa1b:
        MOV ESI,dword ptr [ECX + 0x70]
    native_0045fa1e:
        FLD dword ptr [ESI + 0x1c]
    native_0045fa21:
        FLD dword ptr [ECX + 0x10]
    native_0045fa24:
        FLD ST(1)
    native_0045fa26:
        FMUL st(0), ST(1)
    native_0045fa28:
        FLD dword ptr [ESI + 0x28]
    native_0045fa2b:
        FLD ST(0)
    native_0045fa2d:
        FLD dword ptr [ECX + 0x14]
    native_0045fa30:
        FMUL ST(1), ST(0)
    native_0045fa32:
        FXCH ST(1)
    native_0045fa34:
        FADDP ST(3), ST(0)
    native_0045fa36:
        FLD dword ptr [ESI + 0x34]
    native_0045fa39:
        FLD ST(0)
    native_0045fa3b:
        FLD ST(1)
    native_0045fa3d:
        FXCH ST(1)
    native_0045fa3f:
        FMUL dword ptr [ECX + 0x18]
    native_0045fa42:
        FADDP ST(5), ST(0)
    native_0045fa44:
        FLD ST(3)
    native_0045fa46:
        FXCH ST(5)
    native_0045fa48:
        FSTP dword ptr [EBP - 0x228]
    native_0045fa4e:
        FLD ST(6)
    native_0045fa50:
        MOV EDI,dword ptr [EBP - 0x228]
    native_0045fa56:
        FMUL dword ptr [ECX + 0x1c]
    native_0045fa59:
        FXCH ST(5)
    native_0045fa5b:
        FMUL dword ptr [ECX + 0x20]
    native_0045fa5e:
        FADDP ST(5), ST(0)
    native_0045fa60:
        FLD ST(1)
    native_0045fa62:
        FMUL dword ptr [ECX + 0x24]
    native_0045fa65:
        FADDP ST(5), ST(0)
    native_0045fa67:
        FLD ST(6)
    native_0045fa69:
        FXCH ST(5)
    native_0045fa6b:
        FSTP dword ptr [EBP - 0x21c]
    native_0045fa71:
        FLD ST(3)
    native_0045fa73:
        FXCH ST(5)
    native_0045fa75:
        FMUL dword ptr [ECX + 0x28]
    native_0045fa78:
        FXCH ST(5)
    native_0045fa7a:
        FMUL dword ptr [ECX + 0x2c]
    native_0045fa7d:
        FADDP ST(5), ST(0)
    native_0045fa7f:
        FLD dword ptr [ECX + 0x30]
    native_0045fa82:
        FMUL ST(1), ST(0)
    native_0045fa84:
        FXCH ST(1)
    native_0045fa86:
        FADDP ST(5), ST(0)
    native_0045fa88:
        FXCH ST(4)
    native_0045fa8a:
        FSTP dword ptr [EBP - 0x210]
    native_0045fa90:
        FLD dword ptr [ECX + 0x34]
    native_0045fa93:
        FMUL ST(6), ST(0)
    native_0045fa95:
        FXCH ST(6)
    native_0045fa97:
        FADD dword ptr [ESI + 0x40]
    native_0045fa9a:
        FXCH ST(3)
    native_0045fa9c:
        FMUL dword ptr [ECX + 0x38]
    native_0045fa9f:
        FADDP ST(3), ST(0)
    native_0045faa1:
        FMUL dword ptr [ECX + 0x3c]
    native_0045faa4:
        FADDP ST(2), ST(0)
    native_0045faa6:
        FXCH ST(1)
    native_0045faa8:
        FSTP dword ptr [EBP - 0x204]
    native_0045faae:
        FLD dword ptr [ESI + 0x20]
    native_0045fab1:
        FLD ST(0)
    native_0045fab3:
        FMULP ST(4), ST(0)
    native_0045fab5:
        FLD dword ptr [ESI + 0x2c]
    native_0045fab8:
        FLD ST(0)
    native_0045faba:
        FMULP ST(3), ST(0)
    native_0045fabc:
        FXCH ST(2)
    native_0045fabe:
        FADDP ST(4), ST(0)
    native_0045fac0:
        FLD ST(1)
    native_0045fac2:
        FLD dword ptr [ESI + 0x38]
    native_0045fac5:
        FLD ST(0)
    native_0045fac7:
        FMUL dword ptr [ECX + 0x18]
    native_0045faca:
        FADDP ST(6), ST(0)
    native_0045facc:
        FLD ST(3)
    native_0045face:
        FXCH ST(6)
    native_0045fad0:
        FSTP dword ptr [EBP - 0x224]
    native_0045fad6:
        FLD ST(2)
    native_0045fad8:
        FMUL dword ptr [ECX + 0x1c]
    native_0045fadb:
        FXCH ST(6)
    native_0045fadd:
        FMUL dword ptr [ECX + 0x20]
    native_0045fae0:
        FADDP ST(6), ST(0)
    native_0045fae2:
        FLD ST(0)
    native_0045fae4:
        FMUL dword ptr [ECX + 0x24]
    native_0045fae7:
        FADDP ST(6), ST(0)
    native_0045fae9:
        FLD ST(2)
    native_0045faeb:
        FXCH ST(6)
    native_0045faed:
        FSTP dword ptr [EBP - 0x218]
    native_0045faf3:
        FXCH ST(2)
    native_0045faf5:
        FMUL st(0), ST(6)
    native_0045faf7:
        FXCH ST(5)
    native_0045faf9:
        FMUL dword ptr [ECX + 0x28]
    native_0045fafc:
        FLD dword ptr [ECX + 0x2c]
    native_0045faff:
        FMUL ST(2), ST(0)
    native_0045fb01:
        FXCH ST(2)
    native_0045fb03:
        FADDP ST(1), ST(0)
    native_0045fb05:
        FLD ST(2)
    native_0045fb07:
        FMUL st(0), ST(5)
    native_0045fb09:
        FADDP ST(1), ST(0)
    native_0045fb0b:
        FSTP dword ptr [EBP - 0x20c]
    native_0045fb11:
        FXCH ST(4)
    native_0045fb13:
        FADD dword ptr [ESI + 0x44]
    native_0045fb16:
        FXCH ST(2)
    native_0045fb18:
        FMUL dword ptr [ECX + 0x38]
    native_0045fb1b:
        FADDP ST(2), ST(0)
    native_0045fb1d:
        FMUL dword ptr [ECX + 0x3c]
    native_0045fb20:
        FADDP ST(1), ST(0)
    native_0045fb22:
        FSTP dword ptr [EBP - 0x200]
    native_0045fb28:
        FLD dword ptr [ESI + 0x24]
    native_0045fb2b:
        FLD dword ptr [ESI + 0x30]
    native_0045fb2e:
        FMUL ST(3), ST(0)
    native_0045fb30:
        FLD dword ptr [ECX + 0x10]
    native_0045fb33:
        FMUL st(0), ST(2)
    native_0045fb35:
        FLD dword ptr [ECX + 0x14]
    native_0045fb38:
        FMUL st(0), ST(2)
    native_0045fb3a:
        FADDP ST(1), ST(0)
    native_0045fb3c:
        FLD dword ptr [ESI + 0x3c]
    native_0045fb3f:
        FMUL ST(4), ST(0)
    native_0045fb41:
        FLD dword ptr [ECX + 0x18]
    native_0045fb44:
        FMUL st(0), ST(1)
    native_0045fb46:
        FADDP ST(2), ST(0)
    native_0045fb48:
        FXCH ST(1)
    native_0045fb4a:
        FSTP dword ptr [EBP - 0x220]
    native_0045fb50:
        FLD dword ptr [ECX + 0x1c]
    native_0045fb53:
        FMUL st(0), ST(3)
    native_0045fb55:
        FLD dword ptr [ECX + 0x20]
    native_0045fb58:
        FMUL st(0), ST(3)
    native_0045fb5a:
        FADDP ST(1), ST(0)
    native_0045fb5c:
        FLD dword ptr [ECX + 0x24]
    native_0045fb5f:
        FMUL st(0), ST(2)
    native_0045fb61:
        FADDP ST(1), ST(0)
    native_0045fb63:
        FSTP dword ptr [EBP - 0x214]
    native_0045fb69:
        FLD dword ptr [ECX + 0x28]
    native_0045fb6c:
        FMUL st(0), ST(3)
    native_0045fb6e:
        FADDP ST(5), ST(0)
    native_0045fb70:
        FXCH ST(3)
    native_0045fb72:
        FADDP ST(4), ST(0)
    native_0045fb74:
        FXCH ST(3)
    native_0045fb76:
        FSTP dword ptr [EBP - 0x208]
    native_0045fb7c:
        FMULP ST(3), ST(0)
    native_0045fb7e:
        FXCH ST(2)
    native_0045fb80:
        FADD dword ptr [ESI + 0x48]
    native_0045fb83:
        MOV ESI,dword ptr [EBP - 0x224]
    native_0045fb89:
        FXCH ST(1)
    native_0045fb8b:
        FMUL dword ptr [ECX + 0x38]
    native_0045fb8e:
        FADDP ST(1), ST(0)
    native_0045fb90:
        FXCH ST(1)
    native_0045fb92:
        FMUL dword ptr [ECX + 0x3c]
    native_0045fb95:
        FADDP ST(1), ST(0)
    native_0045fb97:
        FSTP dword ptr [EBP - 0x1fc]
    native_0045fb9d:
        MOV dword ptr [ECX + 0x40],EDI
    native_0045fba0:
        MOV dword ptr [ECX + 0x44],ESI
    native_0045fba3:
        MOV ESI,dword ptr [EBP - 0x220]
    native_0045fba9:
        MOV dword ptr [ECX + 0x48],ESI
    native_0045fbac:
        MOV ESI,dword ptr [EBP - 0x21c]
    native_0045fbb2:
        MOV dword ptr [ECX + 0x4c],ESI
    native_0045fbb5:
        MOV ESI,dword ptr [EBP - 0x218]
    native_0045fbbb:
        MOV dword ptr [ECX + 0x50],ESI
    native_0045fbbe:
        MOV ESI,dword ptr [EBP - 0x214]
    native_0045fbc4:
        MOV dword ptr [ECX + 0x54],ESI
    native_0045fbc7:
        MOV ESI,dword ptr [EBP - 0x210]
    native_0045fbcd:
        MOV dword ptr [ECX + 0x58],ESI
    native_0045fbd0:
        MOV ESI,dword ptr [EBP - 0x20c]
    native_0045fbd6:
        MOV dword ptr [ECX + 0x5c],ESI
    native_0045fbd9:
        MOV ESI,dword ptr [EBP - 0x208]
    native_0045fbdf:
        MOV dword ptr [ECX + 0x60],ESI
    native_0045fbe2:
        MOV ESI,dword ptr [EBP - 0x204]
    native_0045fbe8:
        MOV dword ptr [ECX + 0x64],ESI
    native_0045fbeb:
        MOV ESI,dword ptr [EBP - 0x200]
    native_0045fbf1:
        MOV dword ptr [ECX + 0x68],ESI
    native_0045fbf4:
        MOV ESI,dword ptr [EBP - 0x1fc]
    native_0045fbfa:
        MOV dword ptr [ECX + 0x6c],ESI
