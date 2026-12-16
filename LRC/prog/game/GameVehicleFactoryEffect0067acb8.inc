//Native 0067acb8 0067acb8; source only from output/garage_fx_parameter_and_atan_abi.
fx_0067acb8:
    PUSH ESI
fx_0067acb9:
    MOV ESI,ECX
fx_0067acbb:
    MOV ECX,dword ptr [ESP + 0x8]
fx_0067acbf:
    PUSH dword ptr [ESP + 0xc]
fx_0067acc3:
    PUSH offset effectsText009e33e8
fx_0067acc8:
    CALL effectsBlockReal
fx_0067accd:
    FSTP dword ptr [ESI]
fx_0067accf:
    PUSH dword ptr [ESP + 0x10]
fx_0067acd3:
    PUSH offset effectsText009f7c40
fx_0067acd8:
    MOV ECX,dword ptr [ESP + 0x10]
fx_0067acdc:
    CALL effectsBlockReal
fx_0067ace1:
    FSTP dword ptr [ESI + 0x4]
fx_0067ace4:
    POP ESI
fx_0067ace5:
    RET 0xc
