//Native 004a8c3c: complete source from output/garage_physical_controller_tables.
physicalLife_004a8c3c:
    FLD dword ptr [ECX - 0x2ac]
physicalLife_004a8c42:
    FCOM dword ptr [physicalLifetimeConstant008fb130]
physicalLife_004a8c48:
    FNSTSW AX
physicalLife_004a8c4a:
    SAHF
physicalLife_004a8c4b:
    JNC physicalLife_004a8c56
physicalLife_004a8c4d:
    FSTP ST(0)
physicalLife_004a8c4f:
    FLD dword ptr [physicalLifetimeConstant008fb134]
physicalLife_004a8c55:
    RET
physicalLife_004a8c56:
    FLD dword ptr [ECX - 0x448]
physicalLife_004a8c5c:
    FMUL st(0), ST(0)
physicalLife_004a8c5e:
    FLD dword ptr [ECX - 0x444]
physicalLife_004a8c64:
    FMUL st(0), ST(0)
physicalLife_004a8c66:
    FADDP ST(1), ST(0)
physicalLife_004a8c68:
    FLD dword ptr [ECX - 0x440]
physicalLife_004a8c6e:
    FMUL st(0), ST(0)
physicalLife_004a8c70:
    FADDP ST(1), ST(0)
physicalLife_004a8c72:
    FSQRT
physicalLife_004a8c74:
    FILD dword ptr [ECX - 0x278]
physicalLife_004a8c7a:
    FDIVR dword ptr [ECX - 0x270]
physicalLife_004a8c80:
    FMULP ST(1), ST(0)
physicalLife_004a8c82:
    FMULP ST(1), ST(0)
physicalLife_004a8c84:
    RET
