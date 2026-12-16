//Native 007b2c5c 007b2c5c; source only from output/garage_fx_parameter_and_atan_abi.
fx_007b2c5c:
    FLD qword ptr [ECX]
fx_007b2c5e:
    FLD qword ptr [effectsAtanWords + 0x60]
fx_007b2c64:
    FPATAN
fx_007b2c66:
    RET
