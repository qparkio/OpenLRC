// Complete 00679678, source: recovery/native/output/garage_projection_inverse/function_00679678.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_00679678:
        PUSH EDI
    native_00679679:
        PUSH EBP
    native_0067967a:
        PUSH ESI
    native_0067967b:
        MOV EDI,EDX
    native_0067967d:
        MOV EBP,ECX
    native_0067967f:
        MOV ECX,EDI
    native_00679681:
        MOV EDX,EBP
    native_00679683:
        CALL lrcGarageAdjugate4
    native_00679688:
        MOV ECX,EDI
    native_0067968a:
        CALL lrcGarageDeterminant4
    native_0067968f:
        FST dword ptr [ESP]
    native_00679692:
        FABS
    native_00679694:
        FCOMP qword ptr [lrcGarageFloat00903e48]
    native_0067969a:
        FNSTSW AX
    native_0067969c:
        SAHF
    native_0067969d:
        JC native_006796d9
    native_0067969f:
        MOV EDI,EBP
    native_006796a1:
        LEA EAX,[EBP + 0x40]
    native_006796a4:
        FLD dword ptr [ESP]
    native_006796a7:
        JMP native_006796ac
    native_006796a9:
        FSTP dword ptr [EDI + -0x4]
    native_006796ac:
        FLD dword ptr [EDI]
    native_006796ae:
        FDIV st(0), ST(1)
    native_006796b0:
        FSTP dword ptr [EDI]
    native_006796b2:
        FLD dword ptr [EDI + 0x4]
    native_006796b5:
        FDIV st(0), ST(1)
    native_006796b7:
        FSTP dword ptr [EDI + 0x4]
    native_006796ba:
        FLD dword ptr [EDI + 0x8]
    native_006796bd:
        FDIV st(0), ST(1)
    native_006796bf:
        FSTP dword ptr [EDI + 0x8]
    native_006796c2:
        FLD dword ptr [EDI + 0xc]
    native_006796c5:
        FDIV st(0), ST(1)
    native_006796c7:
        ADD EDI,0x10
    native_006796ca:
        CMP EAX,EDI
    native_006796cc:
        JA native_006796a9
    native_006796ce:
        FSTP dword ptr [EDI + -0x4]
    native_006796d1:
        FSTP ST(0)
    native_006796d3:
        MOV EAX,EBP
    native_006796d5:
        POP ECX
    native_006796d6:
        POP EBP
    native_006796d7:
        POP EDI
    native_006796d8:
        RET
    native_006796d9:
        MOV ECX,OFFSET lrcGarageInverseSourceFile
    native_006796de:
        MOV EDX,0x231
    native_006796e3:
        CALL lrcGarageInverseSource
    native_006796e8:
        PUSH OFFSET lrcGarageInverseError
    native_006796ed:
        CALL lrcGarageInverseFatal
    native_006796f2:
        POP ECX
    native_006796f3:
        JMP native_0067969f
