//Native 0049cf54; complete source from output/actor_car_path_geometry, no execution.
control_0049cf54:
    FLD dword ptr [ESP + 0x4]
control_0049cf58:
    FLD dword ptr [physicalControlConstant008faf20]
control_0049cf5e:
    FADD dword ptr [ECX + 0x304]
control_0049cf64:
    FXCH ST(1)
control_0049cf66:
    FCOM dword ptr [ECX + 0x510]
control_0049cf6c:
    FNSTSW AX
control_0049cf6e:
    SAHF
control_0049cf6f:
    JA control_0049cf9a
control_0049cf71:
    FLD dword ptr [physicalControlConstant008faf24]
control_0049cf77:
    FCOM ST(1)
control_0049cf79:
    FNSTSW AX
control_0049cf7b:
    SAHF
control_0049cf7c:
    JC control_0049cf85
control_0049cf7e:
    FSTP ST(1)
control_0049cf80:
    FSTP ST(1)
control_0049cf82:
    RET 0x4
control_0049cf85:
    FSTP ST(0)
control_0049cf87:
    FLD dword ptr [ECX + 0x594]
control_0049cf8d:
    FMULP ST(1), ST(0)
control_0049cf8f:
    FADD dword ptr [ECX + 0x598]
control_0049cf95:
    FMULP ST(1), ST(0)
control_0049cf97:
    RET 0x4
control_0049cf9a:
    FCOM dword ptr [ECX + 0x514]
control_0049cfa0:
    FNSTSW AX
control_0049cfa2:
    SAHF
control_0049cfa3:
    JBE control_0049cfd8
control_0049cfa5:
    FCOM dword ptr [ECX + 0x53c]
control_0049cfab:
    FNSTSW AX
control_0049cfad:
    SAHF
control_0049cfae:
    JC control_0049cfbd
control_0049cfb0:
    FSTP ST(0)
control_0049cfb2:
    FSTP ST(0)
control_0049cfb4:
    FLD dword ptr [physicalControlConstant008faf24]
control_0049cfba:
    RET 0x4
control_0049cfbd:
    FLD dword ptr [ECX + 0x59c]
control_0049cfc3:
    FMUL st(0), ST(1)
control_0049cfc5:
    FADD dword ptr [ECX + 0x5a0]
control_0049cfcb:
    FMULP ST(1), ST(0)
control_0049cfcd:
    FADD dword ptr [ECX + 0x5a4]
control_0049cfd3:
    FMULP ST(1), ST(0)
control_0049cfd5:
    RET 0x4
control_0049cfd8:
    FLD dword ptr [ECX + 0x58c]
control_0049cfde:
    FMULP ST(1), ST(0)
control_0049cfe0:
    FADD dword ptr [ECX + 0x590]
control_0049cfe6:
    FMULP ST(1), ST(0)
control_0049cfe8:
    RET 0x4
