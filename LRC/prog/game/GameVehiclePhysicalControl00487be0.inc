//Native 00487be0; complete source from output/garage_bparser_input_and_hud_speed, no execution.
control_00487be0:
    MOV EDX,dword ptr [ECX + 0x22c]
control_00487be6:
    LEA EAX,[EDX + EDX*0x1]
control_00487be9:
    ADD EAX,EAX
control_00487beb:
    SUB EAX,EDX
control_00487bed:
    LEA EAX,[EDX + EAX*0x4]
control_00487bf0:
    LEA EDX,[EDX + EAX*0x4]
control_00487bf3:
    MOV EAX,dword ptr [ECX + 0x1f4]
control_00487bf9:
    FLD dword ptr [EAX + EDX*0x8 + 0x58]
control_00487bfd:
    FLD dword ptr [EAX + EDX*0x8 + 0x5c]
control_00487c01:
    FLD ST(1)
control_00487c03:
    FMUL st(0), ST(0)
control_00487c05:
    FLD dword ptr [EAX + EDX*0x8 + 0x60]
control_00487c09:
    FLD ST(2)
control_00487c0b:
    FMUL st(0), ST(0)
control_00487c0d:
    FADDP ST(2), ST(0)
control_00487c0f:
    FLD ST(0)
control_00487c11:
    FMUL st(0), ST(0)
control_00487c13:
    FADDP ST(2), ST(0)
control_00487c15:
    FXCH ST(1)
control_00487c17:
    FSQRT
control_00487c19:
    FLD dword ptr [physicalControlConstant008fab5c]
control_00487c1f:
    FCOM ST(1)
control_00487c21:
    FNSTSW AX
control_00487c23:
    SAHF
control_00487c24:
    JZ control_00487c53
control_00487c26:
    FSTP ST(0)
control_00487c28:
    FDIV ST(3), ST(0)
control_00487c2a:
    FDIV ST(2), ST(0)
control_00487c2c:
    FDIVP ST(1), ST(0)
control_00487c2e:
    FXCH ST(2)
control_00487c30:
    FMUL dword ptr [ECX + 0x168]
control_00487c36:
    FXCH ST(1)
control_00487c38:
    FMUL dword ptr [ECX + 0x16c]
control_00487c3e:
    FADDP ST(1), ST(0)
control_00487c40:
    FXCH ST(1)
control_00487c42:
    FMUL dword ptr [ECX + 0x170]
control_00487c48:
    FADDP ST(1), ST(0)
control_00487c4a:
    FABS
control_00487c4c:
    FMUL dword ptr [physicalControlConstant008fab60]
control_00487c52:
    RET
control_00487c53:
    FSTP ST(4)
control_00487c55:
    FSTP ST(0)
control_00487c57:
    FSTP ST(1)
control_00487c59:
    FSTP ST(0)
control_00487c5b:
    FLD dword ptr [physicalControlConstant008fab5c]
control_00487c61:
    FLD dword ptr [physicalControlConstant008fab5c]
control_00487c67:
    JMP control_00487c2e
