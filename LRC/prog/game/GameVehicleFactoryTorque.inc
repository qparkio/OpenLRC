// Full004a9a70 x87 torque coefficients. No host arithmetic substitution.
    PUSH ESI
    FLD dword ptr [factoryConstant008fb190]
    MOV EAX,dword ptr [ECX + 0x524]
    FMUL dword ptr [ECX + 0x54c]
    FADD dword ptr [ECX + 0x518]
    FLD dword ptr [ECX + 0x51c]
    FADD dword ptr [ECX + 0x54c]
    FLD dword ptr [ECX + 0x514]
    FLD ST(1)
    FSUB st(0), ST(3)
    FLD dword ptr [ECX + 0x510]
    FLD ST(2)
    FSUB st(0), ST(1)
    FDIVP ST(2), ST(0)
    FLD ST(0)
    FMUL st(0), ST(2)
    FXCH ST(2)
    FST dword ptr [ECX + 0x58c]
    FXCH ST(2)
    FSUBR st(0), ST(5)
    FLD ST(3)
    FXCH ST(1)
    FSTP dword ptr [ECX + 0x590]
    FXCH ST(5)
    FSUB dword ptr [ECX + 0x524]
    FDIVRP ST(1), ST(0)
    FSTP dword ptr [ECX + 0x594]
    MOV dword ptr [ECX + 0x598],EAX
    FLD dword ptr [ECX + 0x53c]
    FSUB ST(4), ST(0)
    FLD ST(4)
    FMUL st(0), ST(0)
    FXCH ST(5)
    FST dword ptr [ESP]
    FMUL st(0), ST(2)
    FSUB st(0), ST(4)
    FDIV st(0), ST(5)
    FLD ST(1)
    FXCH ST(1)
    FSTP dword ptr [ECX + 0x59c]
    FMUL st(0), ST(0)
    FLD ST(3)
    FLD dword ptr [factoryConstant008fb194]
    FMUL st(0), ST(5)
    FMUL st(0), ST(6)
    FXCH ST(1)
    FMUL st(0), ST(0)
    FSUBP ST(2), ST(0)
    FXCH ST(1)
    FMUL st(0), ST(3)
    FADD st(0), ST(1)
    FDIV st(0), ST(6)
    FXCH ST(5)
    FMULP ST(2), ST(0)
    FXCH ST(4)
    FSTP dword ptr [ECX + 0x5a0]
    FSUBRP ST(3), ST(0)
    FMULP ST(1), ST(0)
    FMUL dword ptr [ESP]
    FADDP ST(1), ST(0)
    FDIVRP ST(1), ST(0)
    FSTP dword ptr [ECX + 0x5a4]
    POP ECX
    RET
