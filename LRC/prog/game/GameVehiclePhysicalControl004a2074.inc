//Native 004a2074; complete source from output/actor_ai_player_dependencies, no execution.
control_004a2074:
    FLD dword ptr [ESP + 0x4]
control_004a2078:
    FLD dword ptr [physicalControlConstant008fafa4]
control_004a207e:
    FCOM ST(1)
control_004a2080:
    FNSTSW AX
control_004a2082:
    SAHF
control_004a2083:
    JNC control_004a2089
control_004a2085:
    FSTP ST(1)
control_004a2087:
    JMP control_004a209e
control_004a2089:
    FSTP ST(0)
control_004a208b:
    FLD dword ptr [physicalControlConstant008fafa8]
control_004a2091:
    FCOM ST(1)
control_004a2093:
    FNSTSW AX
control_004a2095:
    SAHF
control_004a2096:
    FXCH ST(1)
control_004a2098:
    JA control_004a209c
control_004a209a:
    FST ST(1)
control_004a209c:
    FSTP ST(0)
control_004a209e:
    FST dword ptr [ECX + 0x2c0]
control_004a20a4:
    FST dword ptr [ECX + 0x2c4]
control_004a20aa:
    FST dword ptr [ECX + 0x2c8]
control_004a20b0:
    FST dword ptr [ECX + 0x2cc]
control_004a20b6:
    FST dword ptr [ECX + 0x2d0]
control_004a20bc:
    FST dword ptr [ECX + 0x2d4]
control_004a20c2:
    FST dword ptr [ECX + 0x2d8]
control_004a20c8:
    FSTP dword ptr [ECX + 0x2dc]
control_004a20ce:
    RET 0x4
