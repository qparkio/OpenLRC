//Complete original004cc910; recovery\native\output\garage_physical_runtime_tails\function_004cc910.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004cc910:
    PUSH EBX
physicalRuntime_004cc911:
    SUB ESP,0x28
physicalRuntime_004cc914:
    CALL physicalRuntimeDependency0066e2c0
physicalRuntime_004cc919:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009787c8]
    MOV ECX,EDX
    POP EDX
physicalRuntime_004cc91e:
    CALL physicalRuntimeDependency0064ff38
physicalRuntime_004cc923:
    CALL physicalRuntimeDependency0066e808
physicalRuntime_004cc928:
    MOV EBX,EAX
physicalRuntime_004cc92a:
    CALL physicalRuntimeDependency0066e7f0
physicalRuntime_004cc92f:
    MOV ECX,EAX
physicalRuntime_004cc931:
    XOR EDX,EDX
physicalRuntime_004cc933:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931a4c]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004cc938:
    TEST EAX,EAX
physicalRuntime_004cc93a:
    JLE physicalRuntime_004ccbca
physicalRuntime_004cc940:
    MOV dword ptr [ESP + 0x4],ESI
physicalRuntime_004cc944:
    MOV dword ptr [ESP],EDI
physicalRuntime_004cc947:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931a50]
    MOV ESI,dword ptr [EDX]
    POP EDX
physicalRuntime_004cc94d:
    MOV ESI,dword ptr [ESI + EDX*0x4]
physicalRuntime_004cc950:
    MOVZX EDI,byte ptr [ESI + 0x2]
physicalRuntime_004cc954:
    TEST EDI,EDI
physicalRuntime_004cc956:
    JZ physicalRuntime_004ccbba
physicalRuntime_004cc95c:
    MOVZX EDI,byte ptr [ESI]
physicalRuntime_004cc95f:
    TEST EDI,EDI
physicalRuntime_004cc961:
    JNZ physicalRuntime_004ccbba
physicalRuntime_004cc967:
    FLD dword ptr [ESI + 0x1c]
physicalRuntime_004cc96a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799c0]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_004cc970:
    FSUBR st(0), ST(1)
physicalRuntime_004cc972:
    FMUL st(0), ST(0)
physicalRuntime_004cc974:
    FLD dword ptr [ESI + 0x20]
physicalRuntime_004cc977:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799c4]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_004cc97d:
    FSUBR st(0), ST(1)
physicalRuntime_004cc97f:
    FMUL st(0), ST(0)
physicalRuntime_004cc981:
    FADDP ST(2), ST(0)
physicalRuntime_004cc983:
    FLD dword ptr [ESI + 0x24]
physicalRuntime_004cc986:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799c8]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_004cc98c:
    FSUBR st(0), ST(1)
physicalRuntime_004cc98e:
    FMUL st(0), ST(0)
physicalRuntime_004cc990:
    FADDP ST(3), ST(0)
physicalRuntime_004cc992:
    FXCH ST(2)
physicalRuntime_004cc994:
    FSQRT
physicalRuntime_004cc996:
    FLD dword ptr [ESI + 0x28]
physicalRuntime_004cc999:
    FSUB ST(1), ST(0)
physicalRuntime_004cc99b:
    FXCH ST(1)
physicalRuntime_004cc99d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a7d0]
    FCOMP dword ptr [EDX]
    POP EDX
physicalRuntime_004cc9a3:
    FNSTSW AX
physicalRuntime_004cc9a5:
    SAHF
physicalRuntime_004cc9a6:
    JC physicalRuntime_004cc9be
physicalRuntime_004cc9a8:
    FSTP ST(3)
physicalRuntime_004cc9aa:
    FSTP ST(2)
physicalRuntime_004cc9ac:
    FSTP ST(0)
physicalRuntime_004cc9ae:
    FSTP ST(0)
physicalRuntime_004cc9b0:
    MOV byte ptr [ESI + 0x1],0x0
physicalRuntime_004cc9b4:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931a4c]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004cc9b9:
    JMP physicalRuntime_004ccbba
physicalRuntime_004cc9be:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_004cc9c1:
    FMUL st(0), ST(4)
physicalRuntime_004cc9c3:
    FADD dword ptr [EBX + 0x38]
physicalRuntime_004cc9c6:
    FLD dword ptr [EBX + 0x18]
physicalRuntime_004cc9c9:
    FMUL st(0), ST(3)
physicalRuntime_004cc9cb:
    FADDP ST(1), ST(0)
physicalRuntime_004cc9cd:
    FLD dword ptr [EBX + 0x28]
physicalRuntime_004cc9d0:
    FMUL st(0), ST(4)
physicalRuntime_004cc9d2:
    FADDP ST(1), ST(0)
physicalRuntime_004cc9d4:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_004cc9d7:
    FMUL st(0), ST(2)
physicalRuntime_004cc9d9:
    FLD ST(1)
physicalRuntime_004cc9db:
    FADD st(0), ST(1)
physicalRuntime_004cc9dd:
    FCOM dword ptr [physicalRuntimeConstant008fb944]
physicalRuntime_004cc9e3:
    FNSTSW AX
physicalRuntime_004cc9e5:
    SAHF
physicalRuntime_004cc9e6:
    JA physicalRuntime_004cca00
physicalRuntime_004cc9e8:
    FSTP ST(6)
physicalRuntime_004cc9ea:
    FSTP ST(1)
physicalRuntime_004cc9ec:
    FSTP ST(4)
physicalRuntime_004cc9ee:
    FSTP ST(0)
physicalRuntime_004cc9f0:
    FSTP ST(1)
physicalRuntime_004cc9f2:
    FSTP ST(0)
physicalRuntime_004cc9f4:
    FSTP ST(0)
physicalRuntime_004cc9f6:
    MOV EDI,0x20fff
physicalRuntime_004cc9fb:
    JMP physicalRuntime_004ccba4
physicalRuntime_004cca00:
    FXCH ST(6)
physicalRuntime_004cca02:
    FST dword ptr [ESP + 0x24]
physicalRuntime_004cca06:
    FXCH ST(1)
physicalRuntime_004cca08:
    FSUBP ST(2), ST(0)
physicalRuntime_004cca0a:
    FLD dword ptr [EBX + 0xc]
physicalRuntime_004cca0d:
    FMULP ST(1), ST(0)
physicalRuntime_004cca0f:
    FLD dword ptr [EBX + 0x1c]
physicalRuntime_004cca12:
    FMUL st(0), ST(4)
physicalRuntime_004cca14:
    FADDP ST(1), ST(0)
physicalRuntime_004cca16:
    FLD dword ptr [EBX + 0x2c]
physicalRuntime_004cca19:
    FMUL st(0), ST(5)
physicalRuntime_004cca1b:
    FADDP ST(1), ST(0)
physicalRuntime_004cca1d:
    FADD dword ptr [EBX + 0x3c]
physicalRuntime_004cca20:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_004cca24:
    FLD dword ptr [ECX + 0xc]
physicalRuntime_004cca27:
    FMUL st(0), ST(3)
physicalRuntime_004cca29:
    FST dword ptr [ESP + 0x20]
physicalRuntime_004cca2d:
    FSUBP ST(1), ST(0)
physicalRuntime_004cca2f:
    FCOM ST(1)
physicalRuntime_004cca31:
    FNSTSW AX
physicalRuntime_004cca33:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004cca37:
    SAHF
physicalRuntime_004cca38:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004cca3c:
    JNC physicalRuntime_004cca54
physicalRuntime_004cca3e:
    FSTP ST(0)
physicalRuntime_004cca40:
    FSTP ST(0)
physicalRuntime_004cca42:
    FSTP ST(3)
physicalRuntime_004cca44:
    FSTP ST(2)
physicalRuntime_004cca46:
    FSTP ST(0)
physicalRuntime_004cca48:
    FSTP ST(0)
physicalRuntime_004cca4a:
    MOV EDI,0x10fff
physicalRuntime_004cca4f:
    JMP physicalRuntime_004ccba4
physicalRuntime_004cca54:
    FLD dword ptr [EBX]
physicalRuntime_004cca56:
    FMUL st(0), ST(1)
physicalRuntime_004cca58:
    FLD dword ptr [EBX + 0x10]
physicalRuntime_004cca5b:
    FMUL st(0), ST(5)
physicalRuntime_004cca5d:
    FADDP ST(1), ST(0)
physicalRuntime_004cca5f:
    FLD dword ptr [EBX + 0x20]
physicalRuntime_004cca62:
    FMUL st(0), ST(6)
physicalRuntime_004cca64:
    FADDP ST(1), ST(0)
physicalRuntime_004cca66:
    FADD dword ptr [EBX + 0x30]
physicalRuntime_004cca69:
    FST dword ptr [ESP + 0x14]
physicalRuntime_004cca6d:
    FLD dword ptr [ECX]
physicalRuntime_004cca6f:
    FMUL st(0), ST(4)
physicalRuntime_004cca71:
    FST dword ptr [ESP + 0x8]
physicalRuntime_004cca75:
    FADDP ST(1), ST(0)
physicalRuntime_004cca77:
    FST dword ptr [ESP + 0xc]
physicalRuntime_004cca7b:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004cca7f:
    FADD dword ptr [ESP + 0x20]
physicalRuntime_004cca83:
    FCHS
physicalRuntime_004cca85:
    FXCH ST(1)
physicalRuntime_004cca87:
    FCOMP ST(1)
physicalRuntime_004cca89:
    FNSTSW AX
physicalRuntime_004cca8b:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004cca8f:
    SAHF
physicalRuntime_004cca90:
    JBE physicalRuntime_004ccb93
physicalRuntime_004cca96:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004cca9a:
    FSUB dword ptr [ESP + 0x8]
physicalRuntime_004cca9e:
    FST dword ptr [ESP + 0x14]
physicalRuntime_004ccaa2:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004ccaa6:
    FADD dword ptr [ESP + 0x20]
physicalRuntime_004ccaaa:
    FXCH ST(1)
physicalRuntime_004ccaac:
    FCOMP ST(1)
physicalRuntime_004ccaae:
    FNSTSW AX
physicalRuntime_004ccab0:
    SAHF
physicalRuntime_004ccab1:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_004ccab5:
    JBE physicalRuntime_004ccacd
physicalRuntime_004ccab7:
    FSTP ST(0)
physicalRuntime_004ccab9:
    FSTP ST(0)
physicalRuntime_004ccabb:
    FSTP ST(3)
physicalRuntime_004ccabd:
    FSTP ST(2)
physicalRuntime_004ccabf:
    FSTP ST(0)
physicalRuntime_004ccac1:
    FSTP ST(0)
physicalRuntime_004ccac3:
    MOV EDI,0x2fff
physicalRuntime_004ccac8:
    JMP physicalRuntime_004ccba4
physicalRuntime_004ccacd:
    FMUL dword ptr [EBX + 0x4]
physicalRuntime_004ccad0:
    FXCH ST(3)
physicalRuntime_004ccad2:
    FMUL dword ptr [EBX + 0x14]
physicalRuntime_004ccad5:
    FADDP ST(3), ST(0)
physicalRuntime_004ccad7:
    FXCH ST(3)
physicalRuntime_004ccad9:
    FMUL dword ptr [EBX + 0x24]
physicalRuntime_004ccadc:
    FADDP ST(2), ST(0)
physicalRuntime_004ccade:
    FXCH ST(1)
physicalRuntime_004ccae0:
    FADD dword ptr [EBX + 0x34]
physicalRuntime_004ccae3:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_004ccae6:
    FMULP ST(2), ST(0)
physicalRuntime_004ccae8:
    FLD ST(0)
physicalRuntime_004ccaea:
    FADD st(0), ST(2)
physicalRuntime_004ccaec:
    FCOM dword ptr [ESP + 0x10]
physicalRuntime_004ccaf0:
    FNSTSW AX
physicalRuntime_004ccaf2:
    SAHF
physicalRuntime_004ccaf3:
    JBE physicalRuntime_004ccb82
physicalRuntime_004ccaf9:
    FXCH ST(2)
physicalRuntime_004ccafb:
    FSUBP ST(1), ST(0)
physicalRuntime_004ccafd:
    FCOM dword ptr [ESP + 0x8]
physicalRuntime_004ccb01:
    FNSTSW AX
physicalRuntime_004ccb03:
    SAHF
physicalRuntime_004ccb04:
    JA physicalRuntime_004ccb73
physicalRuntime_004ccb06:
    FXCH ST(2)
physicalRuntime_004ccb08:
    FCOMP dword ptr [physicalRuntimeConstant008fb944]
physicalRuntime_004ccb0e:
    FNSTSW AX
physicalRuntime_004ccb10:
    SAHF
physicalRuntime_004ccb11:
    JBE physicalRuntime_004ccb66
physicalRuntime_004ccb13:
    FXCH ST(2)
physicalRuntime_004ccb15:
    FCOMP dword ptr [ESP + 0x8]
physicalRuntime_004ccb19:
    FNSTSW AX
physicalRuntime_004ccb1b:
    SAHF
physicalRuntime_004ccb1c:
    JA physicalRuntime_004ccbcf
physicalRuntime_004ccb22:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004ccb26:
    FSUB dword ptr [ESP + 0x1c]
physicalRuntime_004ccb2a:
    FST dword ptr [ESP + 0x20]
physicalRuntime_004ccb2e:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004ccb32:
    FCOMPP
physicalRuntime_004ccb34:
    FNSTSW AX
physicalRuntime_004ccb36:
    SAHF
physicalRuntime_004ccb37:
    JBE physicalRuntime_004ccbd3
physicalRuntime_004ccb3d:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004ccb41:
    FCOMP dword ptr [ESP + 0x18]
physicalRuntime_004ccb45:
    FNSTSW AX
physicalRuntime_004ccb47:
    SAHF
physicalRuntime_004ccb48:
    JA physicalRuntime_004ccbd7
physicalRuntime_004ccb4e:
    FCOMP dword ptr [ESP + 0x20]
physicalRuntime_004ccb52:
    FNSTSW AX
physicalRuntime_004ccb54:
    SAHF
physicalRuntime_004ccb55:
    JBE physicalRuntime_004ccb6a
physicalRuntime_004ccb57:
    FCOM dword ptr [ESP + 0x18]
physicalRuntime_004ccb5b:
    FNSTSW AX
physicalRuntime_004ccb5d:
    SAHF
physicalRuntime_004ccb5e:
    JA physicalRuntime_004ccb6a
physicalRuntime_004ccb60:
    FSTP ST(0)
physicalRuntime_004ccb62:
    XOR EDI,EDI
physicalRuntime_004ccb64:
    JMP physicalRuntime_004ccba4
physicalRuntime_004ccb66:
    FSTP ST(1)
physicalRuntime_004ccb68:
    FSTP ST(1)
physicalRuntime_004ccb6a:
    FSTP ST(0)
physicalRuntime_004ccb6c:
    MOV EDI,0xfff
physicalRuntime_004ccb71:
    JMP physicalRuntime_004ccba4
physicalRuntime_004ccb73:
    FSTP ST(0)
physicalRuntime_004ccb75:
    FSTP ST(1)
physicalRuntime_004ccb77:
    FSTP ST(1)
physicalRuntime_004ccb79:
    FSTP ST(0)
physicalRuntime_004ccb7b:
    MOV EDI,0x4fff
physicalRuntime_004ccb80:
    JMP physicalRuntime_004ccba4
physicalRuntime_004ccb82:
    FSTP ST(1)
physicalRuntime_004ccb84:
    FSTP ST(2)
physicalRuntime_004ccb86:
    FSTP ST(2)
physicalRuntime_004ccb88:
    FSTP ST(0)
physicalRuntime_004ccb8a:
    FSTP ST(0)
physicalRuntime_004ccb8c:
    MOV EDI,0x8fff
physicalRuntime_004ccb91:
    JMP physicalRuntime_004ccba4
physicalRuntime_004ccb93:
    FSTP ST(0)
physicalRuntime_004ccb95:
    FSTP ST(0)
physicalRuntime_004ccb97:
    FSTP ST(3)
physicalRuntime_004ccb99:
    FSTP ST(2)
physicalRuntime_004ccb9b:
    FSTP ST(0)
physicalRuntime_004ccb9d:
    FSTP ST(0)
physicalRuntime_004ccb9f:
    MOV EDI,0x1fff
physicalRuntime_004ccba4:
    TEST EDI,0x1fff000
physicalRuntime_004ccbaa:
    MOV EAX,0x0
physicalRuntime_004ccbaf:
    SETZ AL
physicalRuntime_004ccbb2:
    MOV byte ptr [ESI + 0x1],AL
physicalRuntime_004ccbb5:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931a4c]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004ccbba:
    INC EDX
physicalRuntime_004ccbbb:
    CMP EDX,EAX
physicalRuntime_004ccbbd:
    JL physicalRuntime_004cc947
physicalRuntime_004ccbc3:
    MOV ESI,dword ptr [ESP + 0x4]
physicalRuntime_004ccbc7:
    MOV EDI,dword ptr [ESP]
physicalRuntime_004ccbca:
    ADD ESP,0x28
physicalRuntime_004ccbcd:
    POP EBX
physicalRuntime_004ccbce:
    RET
physicalRuntime_004ccbcf:
    FSTP ST(0)
physicalRuntime_004ccbd1:
    JMP physicalRuntime_004ccb6a
physicalRuntime_004ccbd3:
    FSTP ST(0)
physicalRuntime_004ccbd5:
    JMP physicalRuntime_004ccb6a
physicalRuntime_004ccbd7:
    FSTP ST(0)
physicalRuntime_004ccbd9:
    JMP physicalRuntime_004ccb6a
