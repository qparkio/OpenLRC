//Complete original00482c4c; recovery\native\output\contact_dispatch_and_score_owner\function_00482c4c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00482c4c:
    MOV EDX,dword ptr [ESP + 0x4]
physicalRuntime_00482c50:
    FLD dword ptr [EDX]
physicalRuntime_00482c52:
    FLD dword ptr [EDX + 0xc]
physicalRuntime_00482c55:
    FCOM ST(1)
physicalRuntime_00482c57:
    FNSTSW AX
physicalRuntime_00482c59:
    SAHF
physicalRuntime_00482c5a:
    JC physicalRuntime_00482c72
physicalRuntime_00482c5c:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_00482c5f:
    FCOMP dword ptr [EDX + 0x10]
physicalRuntime_00482c62:
    FNSTSW AX
physicalRuntime_00482c64:
    SAHF
physicalRuntime_00482c65:
    JA physicalRuntime_00482c72
physicalRuntime_00482c67:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_00482c6a:
    FCOMP dword ptr [EDX + 0x14]
physicalRuntime_00482c6d:
    FNSTSW AX
physicalRuntime_00482c6f:
    SAHF
physicalRuntime_00482c70:
    JBE physicalRuntime_00482c79
physicalRuntime_00482c72:
    MOV EAX,0x1
physicalRuntime_00482c77:
    JMP physicalRuntime_00482c7b
physicalRuntime_00482c79:
    XOR EAX,EAX
physicalRuntime_00482c7b:
    TEST EAX,EAX
physicalRuntime_00482c7d:
    JNZ physicalRuntime_00482cbe
physicalRuntime_00482c7f:
    FXCH ST(1)
physicalRuntime_00482c81:
    FCOMP dword ptr [ECX + 0xc]
physicalRuntime_00482c84:
    FNSTSW AX
physicalRuntime_00482c86:
    SAHF
physicalRuntime_00482c87:
    JA physicalRuntime_00482ccf
physicalRuntime_00482c89:
    FCOMP dword ptr [ECX]
physicalRuntime_00482c8b:
    FNSTSW AX
physicalRuntime_00482c8d:
    SAHF
physicalRuntime_00482c8e:
    JC physicalRuntime_00482cc2
physicalRuntime_00482c90:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_00482c93:
    FCOMP dword ptr [ECX + 0x10]
physicalRuntime_00482c96:
    FNSTSW AX
physicalRuntime_00482c98:
    SAHF
physicalRuntime_00482c99:
    JA physicalRuntime_00482cc2
physicalRuntime_00482c9b:
    FLD dword ptr [EDX + 0x10]
physicalRuntime_00482c9e:
    FCOMP dword ptr [ECX + 0x4]
physicalRuntime_00482ca1:
    FNSTSW AX
physicalRuntime_00482ca3:
    SAHF
physicalRuntime_00482ca4:
    JC physicalRuntime_00482cc2
physicalRuntime_00482ca6:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_00482ca9:
    FCOMP dword ptr [ECX + 0x14]
physicalRuntime_00482cac:
    FNSTSW AX
physicalRuntime_00482cae:
    SAHF
physicalRuntime_00482caf:
    JA physicalRuntime_00482cc2
physicalRuntime_00482cb1:
    FLD dword ptr [EDX + 0x14]
physicalRuntime_00482cb4:
    FCOMP dword ptr [ECX + 0x8]
physicalRuntime_00482cb7:
    FNSTSW AX
physicalRuntime_00482cb9:
    SAHF
physicalRuntime_00482cba:
    JC physicalRuntime_00482cc2
physicalRuntime_00482cbc:
    JMP physicalRuntime_00482cc7
physicalRuntime_00482cbe:
    FSTP ST(1)
physicalRuntime_00482cc0:
    FSTP ST(0)
physicalRuntime_00482cc2:
    XOR EAX,EAX
physicalRuntime_00482cc4:
    RET 0x4
physicalRuntime_00482cc7:
    MOV EAX,0x1
physicalRuntime_00482ccc:
    RET 0x4
physicalRuntime_00482ccf:
    FSTP ST(0)
physicalRuntime_00482cd1:
    JMP physicalRuntime_00482cc2
