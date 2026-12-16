// Complete box, source: recovery/native/output/garage_save_and_world_dependencies/function_0045f99c.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_00460a7f:
        MOV EAX,dword ptr [EBP + ECX*0x4 - 0x2f4]
    native_00460a86:
        MOV EDX,dword ptr [EBX + 0x10]
    native_00460a89:
        MOV dword ptr [EBP + ECX*0x4 - 0x1ac],EAX
    native_00460a90:
        FLD dword ptr [EDX]
    native_00460a92:
        FMUL dword ptr [EBP + ECX*0x4 - 0x318]
    native_00460a99:
        FADD dword ptr [EBP + ECX*0x4 - 0x2f4]
    native_00460aa0:
        FST dword ptr [EBP + ECX*0x4 - 0x1ac]
    native_00460aa7:
        FLD dword ptr [EDX + 0x4]
    native_00460aaa:
        FMUL dword ptr [EBP + ECX*0x4 - 0x30c]
    native_00460ab1:
        FADDP ST(1), ST(0)
    native_00460ab3:
        FST dword ptr [EBP + ECX*0x4 - 0x1ac]
    native_00460aba:
        FLD dword ptr [EDX + 0x8]
    native_00460abd:
        FMUL dword ptr [EBP + ECX*0x4 - 0x300]
    native_00460ac4:
        FADDP ST(1), ST(0)
    native_00460ac6:
        FSTP dword ptr [EBP + ECX*0x4 - 0x1ac]
    native_00460acd:
        INC ECX
    native_00460ace:
        CMP ECX,0x3
    native_00460ad1:
        JL native_00460a7f
    native_00460ad3:
        FLD dword ptr [EBP - 0x1ac]
    native_00460ad9:
        FLD ST(0)
    native_00460adb:
        FLD dword ptr [EBP - 0x1a8]
    native_00460ae1:
        FLD ST(0)
    native_00460ae3:
        FLD dword ptr [EBP - 0x1a4]
    native_00460ae9:
        FLD ST(0)
    native_00460aeb:
        FLD dword ptr [lrcGarageFloat008fa5e8]
    native_00460af1:
        FMUL dword ptr [EBP + -0x50]
    native_00460af4:
        FMUL dword ptr [lrcGarageFloat008fa5d0]
    native_00460afa:
        FSUB ST(5), ST(0)
    native_00460afc:
        FSUB ST(3), ST(0)
    native_00460afe:
        FSUB ST(1), ST(0)
    native_00460b00:
        FADD ST(6), ST(0)
    native_00460b02:
        FADD ST(4), ST(0)
    native_00460b04:
        FXCH ST(5)
    native_00460b06:
        FSTP dword ptr [EBP - 0x324]
    native_00460b0c:
        MOV EAX,dword ptr [EBP - 0x324]
    native_00460b12:
        FXCH ST(4)
    native_00460b14:
        FADDP ST(1), ST(0)
    native_00460b16:
        FXCH ST(1)
    native_00460b18:
        FSTP dword ptr [EBP - 0x320]
    native_00460b1e:
        MOV EDX,dword ptr [EBP - 0x320]
    native_00460b24:
        FXCH ST(2)
    native_00460b26:
        FSTP dword ptr [EBP - 0x31c]
    native_00460b2c:
        MOV ESI,dword ptr [EBP - 0x31c]
    native_00460b32:
        MOV dword ptr [EBP - 0x3c8],EAX
    native_00460b38:
        MOV dword ptr [EBP - 0x3c4],EDX
    native_00460b3e:
        MOV dword ptr [EBP - 0x3c0],ESI
    native_00460b44:
        FXCH ST(2)
    native_00460b46:
        FSTP dword ptr [EBP - 0x330]
    native_00460b4c:
        FXCH ST(1)
    native_00460b4e:
        FSTP dword ptr [EBP - 0x32c]
    native_00460b54:
        MOV EDI,dword ptr [EBP - 0x330]
    native_00460b5a:
        MOV EAX,dword ptr [EBP - 0x32c]
    native_00460b60:
        FSTP dword ptr [EBP - 0x328]
    native_00460b66:
        MOV dword ptr [EBP - 0x3bc],EDI
    native_00460b6c:
        MOV dword ptr [EBP - 0x3b8],EAX
    native_00460b72:
        MOV EAX,dword ptr [EBP - 0x328]
    native_00460b7e:
        MOV dword ptr [EBP - 0x3b4],EAX
