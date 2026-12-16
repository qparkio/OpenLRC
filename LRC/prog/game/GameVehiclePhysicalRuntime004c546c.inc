//Complete original004c546c; recovery\native\output\garage_physical_runtime_sound_and_ground_closure\function_004c546c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004c546c:
    PUSH ESI
physicalRuntime_004c546d:
    FLD dword ptr [ECX + 0x180]
physicalRuntime_004c5473:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799c0]
    FSUB dword ptr [EDX]
    POP EDX
physicalRuntime_004c5479:
    FLD dword ptr [ECX + 0x184]
physicalRuntime_004c547f:
    FXCH ST(1)
physicalRuntime_004c5481:
    FMUL st(0), ST(0)
physicalRuntime_004c5483:
    FXCH ST(1)
physicalRuntime_004c5485:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799c4]
    FSUB dword ptr [EDX]
    POP EDX
physicalRuntime_004c548b:
    FMUL st(0), ST(0)
physicalRuntime_004c548d:
    FADDP ST(1), ST(0)
physicalRuntime_004c548f:
    FLD dword ptr [ECX + 0x188]
physicalRuntime_004c5495:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799c8]
    FSUB dword ptr [EDX]
    POP EDX
physicalRuntime_004c549b:
    FMUL st(0), ST(0)
physicalRuntime_004c549d:
    FADDP ST(1), ST(0)
physicalRuntime_004c549f:
    FSTP dword ptr [ESP]
physicalRuntime_004c54a2:
    CALL physicalRuntimeDependency004dfb9c
physicalRuntime_004c54a7:
    MOV ECX,EAX
physicalRuntime_004c54a9:
    XOR EDX,EDX
physicalRuntime_004c54ab:
    FLD dword ptr [ESP]
physicalRuntime_004c54ae:
    FCOMP dword ptr [ECX + 0x10]
physicalRuntime_004c54b1:
    FNSTSW AX
physicalRuntime_004c54b3:
    SAHF
physicalRuntime_004c54b4:
    MOV EAX,0x1
physicalRuntime_004c54b9:
    JA physicalRuntime_004c54bd
physicalRuntime_004c54bb:
    MOV EAX,EDX
physicalRuntime_004c54bd:
    MOVZX EAX,AL
physicalRuntime_004c54c0:
    POP ECX
physicalRuntime_004c54c1:
    RET
