// Complete 00482c4c, source: recovery/native/output/contact_dispatch_and_score_owner/function_00482c4c.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_00482c4c:
        MOV EDX,dword ptr [ESP + 0x4]
    native_00482c50:
        FLD dword ptr [EDX]
    native_00482c52:
        FLD dword ptr [EDX + 0xc]
    native_00482c55:
        FCOM ST(1)
    native_00482c57:
        FNSTSW AX
    native_00482c59:
        SAHF
    native_00482c5a:
        JC native_00482c72
    native_00482c5c:
        FLD dword ptr [EDX + 0x4]
    native_00482c5f:
        FCOMP dword ptr [EDX + 0x10]
    native_00482c62:
        FNSTSW AX
    native_00482c64:
        SAHF
    native_00482c65:
        JA native_00482c72
    native_00482c67:
        FLD dword ptr [EDX + 0x8]
    native_00482c6a:
        FCOMP dword ptr [EDX + 0x14]
    native_00482c6d:
        FNSTSW AX
    native_00482c6f:
        SAHF
    native_00482c70:
        JBE native_00482c79
    native_00482c72:
        MOV EAX,0x1
    native_00482c77:
        JMP native_00482c7b
    native_00482c79:
        XOR EAX,EAX
    native_00482c7b:
        TEST EAX,EAX
    native_00482c7d:
        JNZ native_00482cbe
    native_00482c7f:
        FXCH ST(1)
    native_00482c81:
        FCOMP dword ptr [ECX + 0xc]
    native_00482c84:
        FNSTSW AX
    native_00482c86:
        SAHF
    native_00482c87:
        JA native_00482ccf
    native_00482c89:
        FCOMP dword ptr [ECX]
    native_00482c8b:
        FNSTSW AX
    native_00482c8d:
        SAHF
    native_00482c8e:
        JC native_00482cc2
    native_00482c90:
        FLD dword ptr [EDX + 0x4]
    native_00482c93:
        FCOMP dword ptr [ECX + 0x10]
    native_00482c96:
        FNSTSW AX
    native_00482c98:
        SAHF
    native_00482c99:
        JA native_00482cc2
    native_00482c9b:
        FLD dword ptr [EDX + 0x10]
    native_00482c9e:
        FCOMP dword ptr [ECX + 0x4]
    native_00482ca1:
        FNSTSW AX
    native_00482ca3:
        SAHF
    native_00482ca4:
        JC native_00482cc2
    native_00482ca6:
        FLD dword ptr [EDX + 0x8]
    native_00482ca9:
        FCOMP dword ptr [ECX + 0x14]
    native_00482cac:
        FNSTSW AX
    native_00482cae:
        SAHF
    native_00482caf:
        JA native_00482cc2
    native_00482cb1:
        FLD dword ptr [EDX + 0x14]
    native_00482cb4:
        FCOMP dword ptr [ECX + 0x8]
    native_00482cb7:
        FNSTSW AX
    native_00482cb9:
        SAHF
    native_00482cba:
        JC native_00482cc2
    native_00482cbc:
        JMP native_00482cc7
    native_00482cbe:
        FSTP ST(1)
    native_00482cc0:
        FSTP ST(0)
    native_00482cc2:
        XOR EAX,EAX
    native_00482cc4:
        RET 0x4
    native_00482cc7:
        MOV EAX,0x1
    native_00482ccc:
        RET 0x4
    native_00482ccf:
        FSTP ST(0)
    native_00482cd1:
        JMP native_00482cc2
