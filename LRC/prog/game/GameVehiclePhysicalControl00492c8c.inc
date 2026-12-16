//Native 00492c8c; complete source from output/garage_physical_controls_and_fx_config, no execution.
control_00492c8c:
    PUSH EBX
control_00492c8d:
    PUSH ESI
control_00492c8e:
    MOV EBX,ECX
control_00492c90:
    FLD dword ptr [ESP + 0xc]
control_00492c94:
    FLD dword ptr [EBX + 0x2ac]
control_00492c9a:
    FLD ST(0)
control_00492c9c:
    FCHS
control_00492c9e:
    FCOM ST(2)
control_00492ca0:
    FNSTSW AX
control_00492ca2:
    FSTP dword ptr [ESP]
control_00492ca5:
    SAHF
control_00492ca6:
    JBE control_00492cae
control_00492ca8:
    FSTP ST(0)
control_00492caa:
    FSTP ST(0)
control_00492cac:
    JMP control_00492cbe
control_00492cae:
    FCOM ST(1)
control_00492cb0:
    FNSTSW AX
control_00492cb2:
    SAHF
control_00492cb3:
    FXCH ST(1)
control_00492cb5:
    JC control_00492cb9
control_00492cb7:
    FST ST(1)
control_00492cb9:
    FSTP ST(0)
control_00492cbb:
    FSTP dword ptr [ESP]
control_00492cbe:
    FLD dword ptr [ESP]
control_00492cc1:
    FSUBR dword ptr [EBX + 0x2a8]
control_00492cc7:
    FABS
control_00492cc9:
    FCOMP qword ptr [physicalControlConstant008fac98]
control_00492ccf:
    FNSTSW AX
control_00492cd1:
    SAHF
control_00492cd2:
    JBE control_00492ce4
control_00492cd4:
    MOV EAX,dword ptr [EBX]
control_00492cd6:
    MOV ECX,EBX
control_00492cd8:
    CALL dword ptr [EAX + 0x7c]
control_00492cdb:
    FLD dword ptr [ESP]
control_00492cde:
    FSTP dword ptr [EBX + 0x2a8]
control_00492ce4:
    POP ECX
control_00492ce5:
    POP EBX
control_00492ce6:
    RET 0x4
