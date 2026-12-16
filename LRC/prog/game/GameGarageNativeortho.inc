// Complete ortho, source: recovery/native/output/garage_save_and_world_dependencies/function_0045f99c.asm.txt.
// Relocated by recovery/native/garage_rasterizer_source.py; no calls into the EXE.
    native_0045ff5f:
        MOV EAX,dword ptr [EBX + 0x18]
    native_0045ff62:
        MOV EDX,dword ptr [EBX + 0x18]
    native_0045ff65:
        MOV ECX,0x3f000000
    native_0045ff6a:
        FLD dword ptr [EAX]
    native_0045ff6c:
        FLD ST(0)
    native_0045ff6e:
        FMUL st(0), ST(0)
    native_0045ff70:
        FLD dword ptr [EDX + 0x4]
    native_0045ff73:
        FLD ST(0)
    native_0045ff75:
        FMUL st(0), ST(0)
    native_0045ff77:
        FADDP ST(2), ST(0)
    native_0045ff79:
        FXCH ST(1)
    native_0045ff7b:
        FSQRT
    native_0045ff7d:
        XOR ESI,ESI
    native_0045ff7f:
        FMUL dword ptr [lrcGarageFloat008fa5d0]
    native_0045ff85:
        MOV EDI,0x3f800000
    native_0045ff8a:
        FST dword ptr [EBP + -0x50]
    native_0045ff8d:
        FLD dword ptr [lrcGarageFloat008fa5d4]
    native_0045ff93:
        FMUL st(0), ST(1)
    native_0045ff95:
        FLD dword ptr [lrcGarageFloat008fa5d8]
    native_0045ff9b:
        FMULP ST(2), ST(0)
    native_0045ff9d:
        FLD ST(1)
    native_0045ff9f:
        FSUB st(0), ST(1)
    native_0045ffa1:
        FLD dword ptr [lrcGarageFloat008fa5dc]
    native_0045ffa7:
        FDIVR ST(5), ST(0)
    native_0045ffa9:
        FDIVRP ST(4), ST(0)
    native_0045ffab:
        FXCH ST(4)
    native_0045ffad:
        FSTP dword ptr [EBP - 0x438]
    native_0045ffb3:
        FSUBR ST(1), ST(0)
    native_0045ffb5:
        FDIVRP ST(1), ST(0)
    native_0045ffb7:
        FLD dword ptr [lrcGarageFloat008fa5c4]
    native_0045ffbd:
        MOV dword ptr [EBP - 0x434],ESI
    native_0045ffc3:
        MOV dword ptr [EBP - 0x430],ESI
    native_0045ffc9:
        MOV dword ptr [EBP - 0x42c],ESI
    native_0045ffcf:
        MOV dword ptr [EBP - 0x428],ESI
    native_0045ffd5:
        FXCH ST(2)
    native_0045ffd7:
        FSTP dword ptr [EBP - 0x424]
    native_0045ffdd:
        MOV dword ptr [EBP - 0x420],ESI
    native_0045ffe3:
        MOV dword ptr [EBP - 0x41c],ESI
    native_0045ffe9:
        MOV dword ptr [EBP - 0x418],ESI
    native_0045ffef:
        MOV dword ptr [EBP - 0x414],ESI
    native_0045fff5:
        FXCH ST(2)
    native_0045fff7:
        FDIVR dword ptr [lrcGarageFloat008fa5c8]
    native_0045fffd:
        FSTP dword ptr [EBP - 0x410]
    native_00460003:
        MOV dword ptr [EBP - 0x40c],ESI
    native_00460009:
        MOV dword ptr [EBP - 0x408],ESI
    native_0046000f:
        MOV dword ptr [EBP - 0x404],ESI
    native_00460015:
        FXCH ST(1)
    native_00460017:
        FSTP dword ptr [EBP - 0x400]
    native_0046001d:
        MOV dword ptr [EBP - 0x3fc],EDI
    native_00460023:
        MOV dword ptr [EBP - 0x478],ECX
    native_00460029:
        MOV dword ptr [EBP - 0x474],ESI
    native_0046002f:
        MOV dword ptr [EBP - 0x470],ESI
    native_00460035:
        MOV dword ptr [EBP - 0x46c],ESI
    native_0046003b:
        MOV dword ptr [EBP - 0x468],ESI
    native_00460041:
        MOV dword ptr [EBP - 0x464],0xbf000000
    native_0046004b:
        MOV dword ptr [EBP - 0x460],ESI
    native_00460051:
        MOV dword ptr [EBP - 0x45c],ESI
    native_00460057:
        MOV dword ptr [EBP - 0x458],ESI
    native_0046005d:
        MOV dword ptr [EBP - 0x454],ESI
    native_00460063:
        MOV dword ptr [EBP - 0x450],EDI
    native_00460069:
        MOV dword ptr [EBP - 0x44c],ESI
    native_0046006f:
        MOV dword ptr [EBP - 0x448],ECX
    native_00460075:
        MOV dword ptr [EBP - 0x444],ECX
    native_0046007b:
        MOV dword ptr [EBP - 0x440],ESI
    native_00460081:
        MOV dword ptr [EBP - 0x43c],EDI
