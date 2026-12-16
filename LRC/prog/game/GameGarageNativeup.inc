// Complete up, source: recovery/native/output/garage_save_and_world_dependencies/function_0045f99c.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_0045fe74:
        MOV EDX,dword ptr [EBX + 0x14]
    native_0045fe77:
        FLD dword ptr [EDX + 0x4]
    native_0045fe7a:
        FLD ST(0)
    native_0045fe7c:
        FABS
    native_0045fe7e:
        FCOMP dword ptr [lrcGarageFloat008fa5cc]
    native_0045fe84:
        FNSTSW AX
    native_0045fe86:
        SAHF
    native_0045fe87:
        JNC native_0045fef7
    native_0045fe89:
        FST dword ptr [EBP + -0x50]
    native_0045fe8c:
        MOV EAX,dword ptr [EBX + 0x14]
    native_0045fe8f:
        FLD dword ptr [EBX + 0x1c]
    native_0045fe92:
        MOV EDX,dword ptr [EBX + 0x14]
    native_0045fe95:
        FSINCOS
    native_0045fe97:
        FLD dword ptr [lrcGarageFloat008fa5c4]
    native_0045fe9d:
        FMUL ST(3), ST(0)
    native_0045fe9f:
        FLD dword ptr [EAX + 0x8]
    native_0045fea2:
        FST dword ptr [EBP + -0x30]
    native_0045fea5:
        FLD ST(0)
    native_0045fea7:
        FSUBR st(0), ST(5)
    native_0045fea9:
        FLD dword ptr [EDX]
    native_0045feab:
        FXCH ST(2)
    native_0045fead:
        FMUL st(0), ST(3)
    native_0045feaf:
        FLD ST(2)
    native_0045feb1:
        FMUL st(0), ST(4)
    native_0045feb3:
        FADDP ST(1), ST(0)
    native_0045feb5:
        FXCH ST(2)
    native_0045feb7:
        FSUBR ST(6), ST(0)
    native_0045feb9:
        FXCH ST(1)
    native_0045febb:
        FMUL st(0), ST(5)
    native_0045febd:
        FXCH ST(2)
    native_0045febf:
        FMUL st(0), ST(5)
    native_0045fec1:
        FXCH ST(5)
    native_0045fec3:
        FMULP ST(6), ST(0)
    native_0045fec5:
        FXCH ST(2)
    native_0045fec7:
        FMUL st(0), ST(3)
    native_0045fec9:
        FADD ST(1), ST(0)
    native_0045fecb:
        FXCH ST(3)
    native_0045fecd:
        FADDP ST(4), ST(0)
    native_0045fecf:
        FXCH ST(2)
    native_0045fed1:
        FADDP ST(4), ST(0)
    native_0045fed3:
        FXCH ST(1)
    native_0045fed5:
        FSTP dword ptr [EBP - 0x560]
    native_0045fedb:
        FXCH ST(1)
    native_0045fedd:
        FSTP dword ptr [EBP - 0x55c]
    native_0045fee3:
        FXCH ST(1)
    native_0045fee5:
        FSTP dword ptr [EBP - 0x558]
    native_0045feeb:
        FLD dword ptr [EBP + -0x30]
    native_0045feee:
        FLD dword ptr [EBP + -0x50]
    native_0045fef1:
        FXCH ST(2)
    native_0045fef3:
        FXCH ST(1)
    native_0045fef5:
        JMP native_0045ff1f
    native_0045fef7:
        FLD dword ptr [EBX + 0x1c]
    native_0045fefa:
        MOV EAX,dword ptr [EBX + 0x14]
    native_0045fefd:
        MOV EDX,dword ptr [EBX + 0x14]
    native_0045ff00:
        FSINCOS
    native_0045ff02:
        FXCH ST(1)
    native_0045ff04:
        FSTP dword ptr [EBP - 0x560]
    native_0045ff0a:
        MOV dword ptr [EBP - 0x55c],0x0
    native_0045ff14:
        FSTP dword ptr [EBP - 0x558]
    native_0045ff1a:
        FLD dword ptr [EAX]
    native_0045ff1c:
        FLD dword ptr [EDX + 0x8]
    native_0045ff1f:
        MOV EDX,dword ptr [EBX + 0x10]
    native_0045ff22:
        LEA ESI,[EBP - 0x524]
    native_0045ff28:
        LEA EAX,[EBP - 0x560]
    native_0045ff2e:
        FXCH ST(1)
    native_0045ff30:
        FSUBR dword ptr [EDX]
    native_0045ff32:
        LEA ECX,[EBP - 0x4b8]
    native_0045ff38:
        FLD dword ptr [EDX + 0x4]
    native_0045ff3b:
        FSUBRP ST(3), ST(0)
    native_0045ff3d:
        FXCH ST(1)
    native_0045ff3f:
        FSUBR dword ptr [EDX + 0x8]
    native_0045ff42:
        FXCH ST(1)
    native_0045ff44:
        FSTP dword ptr [EBP - 0x524]
    native_0045ff4a:
        FXCH ST(1)
    native_0045ff4c:
        FSTP dword ptr [EBP - 0x520]
    native_0045ff52:
        FSTP dword ptr [EBP - 0x51c]
