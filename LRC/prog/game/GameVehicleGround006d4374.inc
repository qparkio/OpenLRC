// Complete native006d4374 from output/garage_animation_script_and_ground_distance.
// Local compiled source; no original executable addresses or callbacks.
    native_006d4374:
        SUB ESP,0xc
    native_006d4377:
        MOV EDX,dword ptr [ESP + 0x14]
    native_006d437b:
        FLD dword ptr [EDX]
    native_006d437d:
        FLD dword ptr [EDX + 0x4]
    native_006d4380:
        FLD ST(1)
    native_006d4382:
        FMUL st(0), ST(0)
    native_006d4384:
        FLD dword ptr [EDX + 0x8]
    native_006d4387:
        FLD ST(2)
    native_006d4389:
        FMUL st(0), ST(0)
    native_006d438b:
        FADDP ST(2), ST(0)
    native_006d438d:
        FLD ST(0)
    native_006d438f:
        FMUL st(0), ST(0)
    native_006d4391:
        FADDP ST(2), ST(0)
    native_006d4393:
        FXCH ST(1)
    native_006d4395:
        FSQRT
    native_006d4397:
        FLD dword ptr [ESP + 0x18]
    native_006d439b:
        FMUL st(0), ST(1)
    native_006d439d:
        FXCH ST(1)
    native_006d439f:
        FCOM qword ptr [groundFloat00904830]
    native_006d43a5:
        FNSTSW AX
    native_006d43a7:
        SAHF
    native_006d43a8:
        JZ native_006d43c4
    native_006d43aa:
        FDIV ST(4), ST(0)
    native_006d43ac:
        FDIV ST(3), ST(0)
    native_006d43ae:
        FDIVP ST(2), ST(0)
    native_006d43b0:
        FXCH ST(3)
    native_006d43b2:
        FSTP dword ptr [ESP]
    native_006d43b5:
        LEA EDX,[ESP]
    native_006d43b8:
        FXCH ST(1)
    native_006d43ba:
        FSTP dword ptr [ESP + 0x4]
    native_006d43be:
        FSTP dword ptr [ESP + 0x8]
    native_006d43c2:
        JMP native_006d43cc
    native_006d43c4:
        FSTP ST(0)
    native_006d43c6:
        FSTP ST(3)
    native_006d43c8:
        FSTP ST(1)
    native_006d43ca:
        FSTP ST(0)
    native_006d43cc:
        ADD ESP,-0xc
    native_006d43cf:
        MOV EAX,dword ptr [ESP + 0x1c]
    native_006d43d3:
        MOV dword ptr [ESP],EAX
    native_006d43d6:
        MOV dword ptr [ESP + 0x4],EDX
    native_006d43da:
        FSTP dword ptr [ESP + 0x8]
    native_006d43de:
        CALL groundAnyMeshes
    native_006d43e3:
        ADD ESP,0xc
    native_006d43e6:
        RET 0xc
