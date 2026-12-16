// Complete constructor rotation004a2cf9..004a2fa9; garage_car_source.py.
// Preserves all x87 temporaries and float32 store points; no EXE calls/data.
    // 004a2cf9
        MOV dword ptr [EBP + -0x64],ECX
    // 004a2cfc
        MOV dword ptr [EBP + -0x60],ECX
    // 004a2cff
        MOV dword ptr [EBP + -0x5c],ECX
    // 004a2d02
        MOV dword ptr [EBP + -0x58],ECX
    // 004a2d05
        MOV dword ptr [EBP + -0x54],ECX
    // 004a2d08
        MOV dword ptr [EBP + -0x50],ECX
    // 004a2d0b
        MOV dword ptr [EBP + -0x4c],ECX
    // 004a2d0e
        MOV dword ptr [EBP + -0x48],ECX
    // 004a2d11
        MOV dword ptr [EBP + -0x44],ECX
    // 004a2d14
        MOV dword ptr [EBP + -0x40],ECX
    // 004a2d17
        MOV dword ptr [EBP + -0x3c],ECX
    // 004a2d1a
        MOV dword ptr [EBP + -0x38],ECX
    // 004a2d1d
        XOR EAX,EAX
    // 004a2d1f
        MOV dword ptr [EBP + -0x64],EAX
    // 004a2d22
        MOV dword ptr [EBP + -0x60],EAX
    // 004a2d25
        MOV dword ptr [EBP + -0x5c],EAX
    // 004a2d28
        MOV dword ptr [EBP + -0x58],EAX
    // 004a2d2b
        MOV dword ptr [EBP + -0x54],EAX
    // 004a2d2e
        MOV dword ptr [EBP + -0x50],EAX
    // 004a2d31
        MOV dword ptr [EBP + -0x4c],EAX
    // 004a2d34
        MOV dword ptr [EBP + -0x48],EAX
    // 004a2d37
        MOV dword ptr [EBP + -0x44],EAX
    // 004a2d3a
        MOV dword ptr [EBP + -0x40],EAX
    // 004a2d3d
        MOV dword ptr [EBP + -0x3c],EAX
    // 004a2d40
        MOV dword ptr [EBP + -0x38],EAX
    // 004a2d43
        MOV dword ptr [EBP + -0x54],0x3f800000
    // 004a2d4a
        MOV EDX,dword ptr [EBP + -0x28]
    // 004a2d4d
        LEA EAX,[EDX + 0x9dc]
    // 004a2d53
        FLD dword ptr [carFloat008fafdc]
    // 004a2d59
        FSINCOS
    // 004a2d5b
        FST dword ptr [EBP + -0x64]
    // 004a2d5e
        FLD ST(1)
    // 004a2d60
        FCHS
    // 004a2d62
        FXCH ST(1)
    // 004a2d64
        FST dword ptr [EBP + -0x44]
    // 004a2d67
        FXCH ST(2)
    // 004a2d69
        FST dword ptr [EBP + -0x5c]
    // 004a2d6c
        FXCH ST(1)
    // 004a2d6e
        FST dword ptr [EBP + -0x4c]
    // 004a2d71
        FLD dword ptr [EDX + 0x9dc]
    // 004a2d77
        FMUL st(0), ST(3)
    // 004a2d79
        FLD dword ptr [EDX + 0x9e8]
    // 004a2d7f
        FMUL dword ptr [EBP + -0x60]
    // 004a2d82
        FADDP ST(1), ST(0)
    // 004a2d84
        FLD dword ptr [EDX + 0x9f4]
    // 004a2d8a
        FMUL st(0), ST(3)
    // 004a2d8c
        FADDP ST(1), ST(0)
    // 004a2d8e
        FSTP dword ptr [EBP - 0xb4]
    // 004a2d94
        FLD dword ptr [EDX + 0x9dc]
    // 004a2d9a
        FMUL dword ptr [EBP + -0x58]
    // 004a2d9d
        FLD dword ptr [EDX + 0x9e8]
    // 004a2da3
        FMUL dword ptr [carFloat008fafc8]
    // 004a2da9
        FADDP ST(1), ST(0)
    // 004a2dab
        FLD dword ptr [EDX + 0x9f4]
    // 004a2db1
        FMUL dword ptr [EBP + -0x50]
    // 004a2db4
        FADDP ST(1), ST(0)
    // 004a2db6
        FSTP dword ptr [EBP - 0xa8]
    // 004a2dbc
        FLD dword ptr [EDX + 0x9dc]
    // 004a2dc2
        FMUL st(0), ST(1)
    // 004a2dc4
        FLD dword ptr [EDX + 0x9e8]
    // 004a2dca
        FMUL dword ptr [EBP + -0x48]
    // 004a2dcd
        FADDP ST(1), ST(0)
    // 004a2dcf
        FLD dword ptr [EDX + 0x9f4]
    // 004a2dd5
        FMUL st(0), ST(4)
    // 004a2dd7
        FADDP ST(1), ST(0)
    // 004a2dd9
        FSTP dword ptr [EBP - 0x9c]
    // 004a2ddf
        FLD dword ptr [EDX + 0x9dc]
    // 004a2de5
        FMUL dword ptr [EBP + -0x40]
    // 004a2de8
        FADD dword ptr [EDX + 0xa00]
    // 004a2dee
        FLD dword ptr [EDX + 0x9e8]
    // 004a2df4
        FMUL dword ptr [EBP + -0x3c]
    // 004a2df7
        FADDP ST(1), ST(0)
    // 004a2df9
        FLD dword ptr [EDX + 0x9f4]
    // 004a2dff
        FMUL dword ptr [EBP + -0x38]
    // 004a2e02
        FADDP ST(1), ST(0)
    // 004a2e04
        FSTP dword ptr [EBP - 0x90]
    // 004a2e0a
        FLD dword ptr [EDX + 0x9e0]
    // 004a2e10
        FMUL st(0), ST(3)
    // 004a2e12
        FLD dword ptr [EDX + 0x9ec]
    // 004a2e18
        FMUL dword ptr [EBP + -0x60]
    // 004a2e1b
        FADDP ST(1), ST(0)
    // 004a2e1d
        FLD dword ptr [EDX + 0x9f8]
    // 004a2e23
        FMUL st(0), ST(3)
    // 004a2e25
        FADDP ST(1), ST(0)
    // 004a2e27
        FSTP dword ptr [EBP - 0xb0]
    // 004a2e2d
        FLD dword ptr [EDX + 0x9e0]
    // 004a2e33
        FMUL dword ptr [EBP + -0x58]
    // 004a2e36
        FLD dword ptr [EDX + 0x9ec]
    // 004a2e3c
        FMUL dword ptr [carFloat008fafc8]
    // 004a2e42
        FADDP ST(1), ST(0)
    // 004a2e44
        FLD dword ptr [EDX + 0x9f8]
    // 004a2e4a
        FMUL dword ptr [EBP + -0x50]
    // 004a2e4d
        FADDP ST(1), ST(0)
    // 004a2e4f
        FSTP dword ptr [EBP - 0xa4]
    // 004a2e55
        FLD dword ptr [EDX + 0x9e0]
    // 004a2e5b
        FMUL st(0), ST(1)
    // 004a2e5d
        FLD dword ptr [EDX + 0x9ec]
    // 004a2e63
        FMUL dword ptr [EBP + -0x48]
    // 004a2e66
        FADDP ST(1), ST(0)
    // 004a2e68
        FLD dword ptr [EDX + 0x9f8]
    // 004a2e6e
        FMUL st(0), ST(4)
    // 004a2e70
        FADDP ST(1), ST(0)
    // 004a2e72
        FSTP dword ptr [EBP - 0x98]
    // 004a2e78
        FLD dword ptr [EDX + 0x9e0]
    // 004a2e7e
        FMUL dword ptr [EBP + -0x40]
    // 004a2e81
        FADD dword ptr [EDX + 0xa04]
    // 004a2e87
        FLD dword ptr [EDX + 0x9ec]
    // 004a2e8d
        FMUL dword ptr [EBP + -0x3c]
    // 004a2e90
        FADDP ST(1), ST(0)
    // 004a2e92
        FLD dword ptr [EDX + 0x9f8]
    // 004a2e98
        FMUL dword ptr [EBP + -0x38]
    // 004a2e9b
        FADDP ST(1), ST(0)
    // 004a2e9d
        FSTP dword ptr [EBP - 0x8c]
    // 004a2ea3
        FLD dword ptr [EDX + 0x9e4]
    // 004a2ea9
        FMUL st(0), ST(3)
    // 004a2eab
        FLD dword ptr [EDX + 0x9f0]
    // 004a2eb1
        FMUL dword ptr [EBP + -0x60]
    // 004a2eb4
        FADDP ST(1), ST(0)
    // 004a2eb6
        FLD dword ptr [EDX + 0x9fc]
    // 004a2ebc
        FMULP ST(3), ST(0)
    // 004a2ebe
        FADDP ST(2), ST(0)
    // 004a2ec0
        FXCH ST(1)
    // 004a2ec2
        FSTP dword ptr [EBP - 0xac]
    // 004a2ec8
        FLD dword ptr [EDX + 0x9e4]
    // 004a2ece
        FMUL dword ptr [EBP + -0x58]
    // 004a2ed1
        FLD dword ptr [EDX + 0x9f0]
    // 004a2ed7
        FMUL dword ptr [carFloat008fafc8]
    // 004a2edd
        FADDP ST(1), ST(0)
    // 004a2edf
        FLD dword ptr [EDX + 0x9fc]
    // 004a2ee5
        FMUL dword ptr [EBP + -0x50]
    // 004a2ee8
        FADDP ST(1), ST(0)
    // 004a2eea
        FSTP dword ptr [EBP - 0xa0]
    // 004a2ef0
        FLD dword ptr [EDX + 0x9e4]
    // 004a2ef6
        FMULP ST(1), ST(0)
    // 004a2ef8
        FLD dword ptr [EDX + 0x9f0]
    // 004a2efe
        FMUL dword ptr [EBP + -0x48]
    // 004a2f01
        FADDP ST(1), ST(0)
    // 004a2f03
        FLD dword ptr [EDX + 0x9fc]
    // 004a2f09
        FMULP ST(2), ST(0)
    // 004a2f0b
        FADDP ST(1), ST(0)
    // 004a2f0d
        FSTP dword ptr [EBP - 0x94]
    // 004a2f13
        FLD dword ptr [EDX + 0x9e4]
    // 004a2f19
        FMUL dword ptr [EBP + -0x40]
    // 004a2f1c
        FADD dword ptr [EDX + 0xa08]
    // 004a2f22
        FLD dword ptr [EDX + 0x9f0]
    // 004a2f28
        FMUL dword ptr [EBP + -0x3c]
    // 004a2f2b
        FADDP ST(1), ST(0)
    // 004a2f2d
        FLD dword ptr [EDX + 0x9fc]
    // 004a2f33
        FMUL dword ptr [EBP + -0x38]
    // 004a2f36
        FADDP ST(1), ST(0)
    // 004a2f38
        FSTP dword ptr [EBP - 0x88]
    // 004a2f3e
        MOV ECX,dword ptr [EBP - 0xb4]
    // 004a2f44
        MOV EBX,dword ptr [EBP - 0xb0]
    // 004a2f4a
        MOV dword ptr [EAX],ECX
    // 004a2f4c
        MOV ESI,dword ptr [EBP - 0xac]
    // 004a2f52
        MOV EDI,dword ptr [EBP - 0xa8]
    // 004a2f58
        MOV dword ptr [EAX + 0x4],EBX
    // 004a2f5b
        MOV EDX,dword ptr [EBP - 0xa4]
    // 004a2f61
        MOV dword ptr [EAX + 0x8],ESI
    // 004a2f64
        MOV dword ptr [EAX + 0xc],EDI
    // 004a2f67
        MOV dword ptr [EAX + 0x10],EDX
    // 004a2f6a
        MOV EDX,dword ptr [EBP - 0xa0]
    // 004a2f70
        MOV dword ptr [EAX + 0x14],EDX
    // 004a2f73
        MOV EDX,dword ptr [EBP - 0x9c]
    // 004a2f79
        MOV dword ptr [EAX + 0x18],EDX
    // 004a2f7c
        MOV EDX,dword ptr [EBP - 0x98]
    // 004a2f82
        MOV dword ptr [EAX + 0x1c],EDX
    // 004a2f85
        MOV EDX,dword ptr [EBP - 0x94]
    // 004a2f8b
        MOV dword ptr [EAX + 0x20],EDX
    // 004a2f8e
        MOV EDX,dword ptr [EBP - 0x90]
    // 004a2f94
        MOV dword ptr [EAX + 0x24],EDX
    // 004a2f97
        MOV EDX,dword ptr [EBP - 0x8c]
    // 004a2f9d
        MOV dword ptr [EAX + 0x28],EDX
    // 004a2fa0
        MOV EDX,dword ptr [EBP - 0x88]
    // 004a2fa6
        MOV dword ptr [EAX + 0x2c],EDX
