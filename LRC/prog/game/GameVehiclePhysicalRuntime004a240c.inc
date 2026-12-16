//Complete original004a240c; recovery\native\output\garage_physical_lifecycle_tables\function_004a240c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a240c:
    FLD dword ptr [physicalRuntimeConstant008fafc0]
physicalRuntime_004a2412:
    FLD dword ptr [ECX + 0x510]
physicalRuntime_004a2418:
    FMUL st(0), ST(1)
physicalRuntime_004a241a:
    FSTP dword ptr [ECX + 0x510]
physicalRuntime_004a2420:
    FLD dword ptr [ECX + 0x514]
physicalRuntime_004a2426:
    FMUL st(0), ST(1)
physicalRuntime_004a2428:
    FSTP dword ptr [ECX + 0x514]
physicalRuntime_004a242e:
    FLD dword ptr [ECX + 0x53c]
physicalRuntime_004a2434:
    FMUL st(0), ST(1)
physicalRuntime_004a2436:
    FSTP dword ptr [ECX + 0x53c]
physicalRuntime_004a243c:
    FLD dword ptr [ECX + 0x538]
physicalRuntime_004a2442:
    FMULP ST(1), ST(0)
physicalRuntime_004a2444:
    FSTP dword ptr [ECX + 0x538]
physicalRuntime_004a244a:
    RET
