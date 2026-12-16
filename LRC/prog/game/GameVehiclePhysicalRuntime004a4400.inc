//Complete original004a4400; recovery\native\output\garage_physical_runtime_tails\function_004a4400.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a4400:
    FLD dword ptr [ECX + 0x588]
physicalRuntime_004a4406:
    FCOM qword ptr [physicalRuntimeConstant008fad00]
physicalRuntime_004a440c:
    FNSTSW AX
physicalRuntime_004a440e:
    SAHF
physicalRuntime_004a440f:
    JZ physicalRuntime_004a44e4
physicalRuntime_004a4415:
    FLD dword ptr [ECX + 0x570]
physicalRuntime_004a441b:
    FMUL st(0), ST(1)
physicalRuntime_004a441d:
    FLD dword ptr [ECX + 0x574]
physicalRuntime_004a4423:
    FMUL st(0), ST(2)
physicalRuntime_004a4425:
    FLD dword ptr [ECX + 0x578]
physicalRuntime_004a442b:
    FMUL st(0), ST(3)
physicalRuntime_004a442d:
    FLD qword ptr [physicalRuntimeConstant008fad08]
physicalRuntime_004a4433:
    FSUB st(0), ST(4)
physicalRuntime_004a4435:
    FLD dword ptr [ECX + 0x168]
physicalRuntime_004a443b:
    FMUL st(0), ST(1)
physicalRuntime_004a443d:
    FADDP ST(4), ST(0)
physicalRuntime_004a443f:
    FLD dword ptr [ECX + 0x16c]
physicalRuntime_004a4445:
    FMUL st(0), ST(1)
physicalRuntime_004a4447:
    FADDP ST(3), ST(0)
physicalRuntime_004a4449:
    FLD dword ptr [ECX + 0x170]
physicalRuntime_004a444f:
    FMUL st(0), ST(1)
physicalRuntime_004a4451:
    FADDP ST(2), ST(0)
physicalRuntime_004a4453:
    FXCH ST(3)
physicalRuntime_004a4455:
    FST dword ptr [ECX + 0x570]
physicalRuntime_004a445b:
    FXCH ST(2)
physicalRuntime_004a445d:
    FST dword ptr [ECX + 0x574]
physicalRuntime_004a4463:
    FXCH ST(1)
physicalRuntime_004a4465:
    FST dword ptr [ECX + 0x578]
physicalRuntime_004a446b:
    FXCH ST(2)
physicalRuntime_004a446d:
    FSTP dword ptr [ECX + 0x168]
physicalRuntime_004a4473:
    FSTP dword ptr [ECX + 0x16c]
physicalRuntime_004a4479:
    FSTP dword ptr [ECX + 0x170]
physicalRuntime_004a447f:
    FLD dword ptr [ECX + 0x57c]
physicalRuntime_004a4485:
    FMUL st(0), ST(2)
physicalRuntime_004a4487:
    FLD dword ptr [ECX + 0x580]
physicalRuntime_004a448d:
    FMUL st(0), ST(3)
physicalRuntime_004a448f:
    FLD dword ptr [ECX + 0x584]
physicalRuntime_004a4495:
    FMULP ST(4), ST(0)
physicalRuntime_004a4497:
    FLD dword ptr [ECX + 0x174]
physicalRuntime_004a449d:
    FMUL st(0), ST(3)
physicalRuntime_004a449f:
    FADDP ST(2), ST(0)
physicalRuntime_004a44a1:
    FLD dword ptr [ECX + 0x178]
physicalRuntime_004a44a7:
    FMUL st(0), ST(3)
physicalRuntime_004a44a9:
    FADDP ST(1), ST(0)
physicalRuntime_004a44ab:
    FLD dword ptr [ECX + 0x17c]
physicalRuntime_004a44b1:
    FMULP ST(3), ST(0)
physicalRuntime_004a44b3:
    FXCH ST(2)
physicalRuntime_004a44b5:
    FADDP ST(3), ST(0)
physicalRuntime_004a44b7:
    FST dword ptr [ECX + 0x57c]
physicalRuntime_004a44bd:
    FXCH ST(1)
physicalRuntime_004a44bf:
    FST dword ptr [ECX + 0x580]
physicalRuntime_004a44c5:
    FXCH ST(2)
physicalRuntime_004a44c7:
    FST dword ptr [ECX + 0x584]
physicalRuntime_004a44cd:
    FXCH ST(1)
physicalRuntime_004a44cf:
    FSTP dword ptr [ECX + 0x174]
physicalRuntime_004a44d5:
    FXCH ST(1)
physicalRuntime_004a44d7:
    FSTP dword ptr [ECX + 0x178]
physicalRuntime_004a44dd:
    FSTP dword ptr [ECX + 0x17c]
physicalRuntime_004a44e3:
    RET
physicalRuntime_004a44e4:
    FSTP ST(0)
physicalRuntime_004a44e6:
    RET
