//Native 00492c24; complete source from output/actor_ai_player_dependencies, no execution.
control_00492c24:
    PUSH EDI
control_00492c25:
    PUSH ESI
control_00492c26:
    MOV EDI,ECX
control_00492c28:
    FLD dword ptr [ESP + 0xc]
control_00492c2c:
    FLD dword ptr [physicalControlConstant008fae2c]
control_00492c32:
    FST dword ptr [ESP]
control_00492c35:
    FCOMP ST(1)
control_00492c37:
    FNSTSW AX
control_00492c39:
    SAHF
control_00492c3a:
    JNC control_00492c40
control_00492c3c:
    FSTP ST(0)
control_00492c3e:
    JMP control_00492c5b
control_00492c40:
    FLD dword ptr [physicalControlConstant008fae30]
control_00492c46:
    FCOM ST(1)
control_00492c48:
    FNSTSW AX
control_00492c4a:
    SAHF
control_00492c4b:
    JBE control_00492c4f
control_00492c4d:
    FST ST(1)
control_00492c4f:
    FXCH ST(1)
control_00492c51:
    FST dword ptr [ESP]
control_00492c54:
    FCOMPP
control_00492c56:
    FNSTSW AX
control_00492c58:
    SAHF
control_00492c59:
    JZ control_00492c7d
control_00492c5b:
    MOV dword ptr [EDI + 0x260],0x0
control_00492c65:
    MOV EAX,dword ptr [EDI + 0x250]
control_00492c6b:
    AND EAX,0xf7ffffff
control_00492c70:
    MOV dword ptr [EDI + 0x250],EAX
control_00492c76:
    MOV EDX,dword ptr [EDI]
control_00492c78:
    MOV ECX,EDI
control_00492c7a:
    CALL dword ptr [EDX + 0x7c]
control_00492c7d:
    FLD dword ptr [ESP]
control_00492c80:
    FSTP dword ptr [EDI + 0x2bc]
control_00492c86:
    POP ECX
control_00492c87:
    POP EDI
control_00492c88:
    RET 0x4
