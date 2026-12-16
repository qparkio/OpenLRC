//Native 007abe30 007abe30; source only from output/garage_fx_parameter_and_atan_abi.
fx_007abe30:
    PUSH EAX
    MOV EAX,dword ptr [effectsMathClassification]
    TEST dword ptr [EAX],0xfffffe00
    POP EAX
fx_007abe3a:
    JNZ fx_007b2a10
fx_007abe40:
    PUSH EAX
    MOV EAX,dword ptr [effectsMathClassification]
    TEST dword ptr [EAX],0xffffffff
    POP EAX
fx_007abe4a:
    JNZ fx_007b2c68
fx_007abe50:
    CALL effectsInitializeMathCpu
fx_007abe55:
    JMP fx_007abe30
fx_007b2a10:
    MOVLPD XMM0,qword ptr [ESP + 0x4]
fx_007b2a16:
    MOVLPD XMM3,qword ptr [effectsAtanWords + 0x48]
fx_007b2a1e:
    XORPD XMM2,XMM2
fx_007b2a22:
    MOVLPD XMM6,qword ptr [effectsAtanWords + 0x40]
fx_007b2a2a:
    MOVLPD XMM7,qword ptr [effectsAtanWords + 0x10]
fx_007b2a32:
    PEXTRW EDX,XMM0,0x3
fx_007b2a37:
    MOV EAX,EDX
fx_007b2a39:
    AND EDX,0x7fff
fx_007b2a3f:
    MOV ECX,0x4040
fx_007b2a44:
    PINSRW XMM2,ECX,0x3
fx_007b2a49:
    ANDPD XMM0,XMM7
fx_007b2a4d:
    XORPD XMM7,XMM7
fx_007b2a51:
    MOVSD XMM1,XMM0
fx_007b2a55:
    ANDPD XMM3,XMM0
fx_007b2a59:
    PINSRW XMM7,ECX,0x3
fx_007b2a5e:
    ORPD XMM3,XMM6
fx_007b2a62:
    MOVLPD XMM5,qword ptr [effectsAtanWords + 0x38]
fx_007b2a6a:
    SUB EDX,0x3fa0
fx_007b2a70:
    CMP EDX,0x45f
fx_007b2a76:
    JA fx_007b2b42
fx_007b2a7c:
    CMPNLESD XMM2,XMM0
fx_007b2a81:
    MINSD XMM3,XMM7
fx_007b2a85:
    ANDPD XMM5,XMM2
fx_007b2a89:
    ANDPD XMM0,XMM2
fx_007b2a8d:
    MULSD XMM1,XMM3
fx_007b2a91:
    SUBSD XMM0,XMM3
fx_007b2a95:
    ADDSD XMM1,XMM5
fx_007b2a99:
    DIVSD XMM0,XMM1
fx_007b2a9d:
    PEXTRW EDX,XMM3,0x3
fx_007b2aa2:
    SUB EDX,0x3f9f
fx_007b2aa8:
    MOVLPD XMM2,qword ptr [effectsAtanWords + 0x28]
fx_007b2ab0:
    MOVLPD XMM4,qword ptr [effectsAtanWords + 0x18]
fx_007b2ab8:
    AND EAX,0x8000
fx_007b2abd:
    PINSRW XMM7,EAX,0x3
fx_007b2ac2:
    ADD EDX,EDX
fx_007b2ac4:
    MOVLPD XMM6,qword ptr [EDX*0x8 + effectsAtanLookup]
fx_007b2acd:
    ADD EDX,0x1
fx_007b2ad0:
    MOVLPD XMM5,qword ptr [EDX*0x8 + effectsAtanLookup]
fx_007b2ad9:
    XORPD XMM5,XMM7
fx_007b2add:
    SUB ESP,0x10
fx_007b2ae0:
    XORPD XMM6,XMM7
fx_007b2ae4:
    MOVSD XMM1,XMM0
fx_007b2ae8:
    XORPD XMM1,XMM7
fx_007b2aec:
    MOVSD XMM3,XMM1
fx_007b2af0:
    MULSD XMM0,XMM0
fx_007b2af4:
    MULSD XMM2,XMM0
fx_007b2af8:
    ADDSD XMM4,XMM0
fx_007b2afc:
    ADDSD XMM1,XMM6
fx_007b2b00:
    SUBSD XMM6,XMM1
fx_007b2b04:
    ADDSD XMM6,XMM3
fx_007b2b08:
    ADDSD XMM2,qword ptr [effectsAtanWords + 0x30]
fx_007b2b10:
    MULSD XMM4,XMM0
fx_007b2b14:
    MULSD XMM3,XMM0
fx_007b2b18:
    ADDSD XMM6,XMM5
fx_007b2b1c:
    MULSD XMM2,XMM3
fx_007b2b20:
    ADDSD XMM4,qword ptr [effectsAtanWords + 0x20]
fx_007b2b28:
    MULSD XMM2,XMM4
fx_007b2b2c:
    ADDSD XMM2,XMM6
fx_007b2b30:
    ADDSD XMM1,XMM2
fx_007b2b34:
    MOVLPD qword ptr [ESP + 0x4],XMM1
fx_007b2b3a:
    FLD qword ptr [ESP + 0x4]
fx_007b2b3e:
    ADD ESP,0x10
fx_007b2b41:
    RET
fx_007b2b42:
    ADD EDX,0x3b0
fx_007b2b48:
    CMP EDX,0x80f
fx_007b2b4e:
    JA fx_007b2bb7
fx_007b2b54:
    MOVLPD XMM4,qword ptr [effectsAtanWords + 0x28]
fx_007b2b5c:
    MOVLPD XMM7,qword ptr [effectsAtanWords + 0x18]
fx_007b2b64:
    MOVLPD XMM0,qword ptr [ESP + 0x4]
fx_007b2b6a:
    MULSD XMM1,XMM1
fx_007b2b6e:
    MOVLPD XMM2,qword ptr [effectsAtanWords + 0x30]
fx_007b2b76:
    MOVLPD XMM5,qword ptr [effectsAtanWords + 0x20]
fx_007b2b7e:
    MULSD XMM4,XMM1
fx_007b2b82:
    ADDSD XMM7,XMM1
fx_007b2b86:
    MOVSD XMM6,XMM1
fx_007b2b8a:
    MULSD XMM1,XMM0
fx_007b2b8e:
    ADDSD XMM2,XMM4
fx_007b2b92:
    SUB ESP,0x10
fx_007b2b95:
    MULSD XMM7,XMM6
fx_007b2b99:
    MULSD XMM2,XMM1
fx_007b2b9d:
    ADDSD XMM7,XMM5
fx_007b2ba1:
    MULSD XMM2,XMM7
fx_007b2ba5:
    ADDSD XMM0,XMM2
fx_007b2ba9:
    MOVLPD qword ptr [ESP + 0x4],XMM0
fx_007b2baf:
    FLD qword ptr [ESP + 0x4]
fx_007b2bb3:
    ADD ESP,0x10
fx_007b2bb6:
    RET
fx_007b2bb7:
    ADD EDX,0x3bf0
fx_007b2bbd:
    CMP EDX,0x43f0
fx_007b2bc3:
    JNC fx_007b2be1
fx_007b2bc9:
    MOVLPD XMM0,qword ptr [ESP + 0x4]
fx_007b2bcf:
    CMP EDX,0x10
fx_007b2bd2:
    JNC fx_007b2bdc
fx_007b2bd8:
    MULSD XMM0,XMM0
fx_007b2bdc:
    FLD qword ptr [ESP + 0x4]
fx_007b2be0:
    RET
fx_007b2be1:
    MOVLPD XMM4,qword ptr [ESP + 0x4]
fx_007b2be7:
    MOVLPD XMM0,qword ptr [effectsAtanWords + 0x10]
fx_007b2bef:
    MOVLPD XMM2,qword ptr [effectsAtanWords + 0x0]
fx_007b2bf7:
    MOVLPD XMM3,qword ptr [effectsAtanWords + 0x8]
fx_007b2bff:
    MOVD EAX,XMM1
fx_007b2c03:
    PSRLQ XMM1,0x20
fx_007b2c08:
    MOVD EDX,XMM1
fx_007b2c0c:
    CMP EDX,0x7ff00000
fx_007b2c12:
    JNC fx_007b2c35
fx_007b2c14:
    ANDNPD XMM0,XMM4
fx_007b2c18:
    ORPD XMM2,XMM0
fx_007b2c1c:
    ORPD XMM0,XMM3
fx_007b2c20:
    ADDSD XMM0,XMM2
fx_007b2c24:
    SUB ESP,0x10
fx_007b2c27:
    MOVLPD qword ptr [ESP + 0x4],XMM0
fx_007b2c2d:
    FLD qword ptr [ESP + 0x4]
fx_007b2c31:
    ADD ESP,0x10
fx_007b2c34:
    RET
fx_007b2c35:
    SUB EDX,0x7ff00000
fx_007b2c3b:
    OR EAX,EDX
fx_007b2c3d:
    CMP EAX,0x0
fx_007b2c40:
    JZ fx_007b2c14
fx_007b2c42:
    MOVSD XMM0,XMM4
fx_007b2c46:
    ADDSD XMM0,XMM0
fx_007b2c4a:
    SUB ESP,0x10
fx_007b2c4d:
    MOVLPD qword ptr [ESP + 0x4],XMM0
fx_007b2c53:
    FLD qword ptr [ESP + 0x4]
fx_007b2c57:
    ADD ESP,0x10
fx_007b2c5a:
    RET
fx_007b2c68:
    PUSH EBP
fx_007b2c69:
    MOV EBP,ESP
fx_007b2c6b:
    AND ESP,0xfffffff8
fx_007b2c6e:
    SUB ESP,0x10
fx_007b2c71:
    MOV EAX,dword ptr [EBP + 0xc]
fx_007b2c74:
    MOV ECX,EAX
fx_007b2c76:
    AND ECX,0x7fffffff
fx_007b2c7c:
    CMP ECX,0x40200000
fx_007b2c82:
    JGE fx_007b2e80
fx_007b2c88:
    CMP ECX,0x3fd00000
fx_007b2c8e:
    JGE fx_007b2e74
fx_007b2c94:
    CMP ECX,0x3fa00000
fx_007b2c9a:
    JGE fx_007b2daa
fx_007b2ca0:
    CMP ECX,0x3f800000
fx_007b2ca6:
    JGE fx_007b2d5a
fx_007b2cac:
    CMP ECX,0x3f000000
fx_007b2cb2:
    JGE fx_007b2d1e
fx_007b2cb4:
    CMP ECX,0x3e400000
fx_007b2cba:
    JGE fx_007b2cfe
fx_007b2cbc:
    SHR EAX,0x1f
fx_007b2cbf:
    CMP ECX,0x100000
fx_007b2cc5:
    JL fx_007b2cdb
fx_007b2cc7:
    FLD qword ptr [effectsAtanWords + 0x138]
fx_007b2ccd:
    FCHS
fx_007b2ccf:
    FMUL qword ptr [EAX*0x8 + effectsAtanWords + 0x138]
fx_007b2cd6:
    FADD qword ptr [EBP + 0x8]
fx_007b2cd9:
    JMP fx_007b2cfa
fx_007b2cdb:
    MOV EDX,dword ptr [EBP + 0x8]
fx_007b2cde:
    OR ECX,EDX
fx_007b2ce0:
    JZ fx_007b2cf7
fx_007b2ce2:
    FLD qword ptr [EAX*0x8 + effectsAtanWords + 0x138]
fx_007b2ce9:
    FMUL qword ptr [effectsAtanWords + 0x138]
fx_007b2cef:
    FSTP qword ptr [ESP]
fx_007b2cf2:
    FLD qword ptr [EBP + 0x8]
fx_007b2cf5:
    JMP fx_007b2cfa
fx_007b2cf7:
    FLD qword ptr [EBP + 0x8]
fx_007b2cfa:
    MOV ESP,EBP
fx_007b2cfc:
    POP EBP
fx_007b2cfd:
    RET
fx_007b2cfe:
    FLD qword ptr [EBP + 0x8]
fx_007b2d01:
    FLD qword ptr [EBP + 0x8]
fx_007b2d04:
    FMUL st(0), ST(0)
fx_007b2d06:
    FLD qword ptr [effectsAtanWords + 0x158]
fx_007b2d0c:
    FMUL st(0), ST(1)
fx_007b2d0e:
    FADD qword ptr [effectsAtanWords + 0x150]
fx_007b2d14:
    FMULP ST(1), ST(0)
fx_007b2d16:
    FMUL st(0), ST(1)
fx_007b2d18:
    FADDP ST(1), ST(0)
fx_007b2d1a:
    MOV ESP,EBP
fx_007b2d1c:
    POP EBP
fx_007b2d1d:
    RET
fx_007b2d1e:
    FLD qword ptr [EBP + 0x8]
fx_007b2d21:
    FLD qword ptr [EBP + 0x8]
fx_007b2d24:
    FMUL st(0), ST(0)
fx_007b2d26:
    FLD ST(0)
fx_007b2d28:
    FLD qword ptr [effectsAtanWords + 0x168]
fx_007b2d2e:
    FXCH ST(1)
fx_007b2d30:
    FMUL st(0), ST(0)
fx_007b2d32:
    FMUL ST(1), ST(0)
fx_007b2d34:
    FXCH ST(1)
fx_007b2d36:
    FADD qword ptr [effectsAtanWords + 0x158]
fx_007b2d3c:
    FMUL st(0), ST(1)
fx_007b2d3e:
    FLD qword ptr [effectsAtanWords + 0x160]
fx_007b2d44:
    FMULP ST(2), ST(0)
fx_007b2d46:
    FXCH ST(1)
fx_007b2d48:
    FADD qword ptr [effectsAtanWords + 0x150]
fx_007b2d4e:
    FMULP ST(2), ST(0)
fx_007b2d50:
    FADDP ST(1), ST(0)
fx_007b2d52:
    FMUL st(0), ST(1)
fx_007b2d54:
    FADDP ST(1), ST(0)
fx_007b2d56:
    MOV ESP,EBP
fx_007b2d58:
    POP EBP
fx_007b2d59:
    RET
fx_007b2d5a:
    FLD qword ptr [EBP + 0x8]
fx_007b2d5d:
    FLD qword ptr [EBP + 0x8]
fx_007b2d60:
    FMUL st(0), ST(0)
fx_007b2d62:
    FLD ST(0)
fx_007b2d64:
    FLD qword ptr [effectsAtanWords + 0x198]
fx_007b2d6a:
    FXCH ST(1)
fx_007b2d6c:
    FMUL st(0), ST(0)
fx_007b2d6e:
    FMUL ST(1), ST(0)
fx_007b2d70:
    FXCH ST(1)
fx_007b2d72:
    FADD qword ptr [effectsAtanWords + 0x188]
fx_007b2d78:
    FMUL st(0), ST(1)
fx_007b2d7a:
    FLD qword ptr [effectsAtanWords + 0x190]
fx_007b2d80:
    FMUL st(0), ST(2)
fx_007b2d82:
    FXCH ST(1)
fx_007b2d84:
    FADD qword ptr [effectsAtanWords + 0x178]
fx_007b2d8a:
    FMUL st(0), ST(2)
fx_007b2d8c:
    FXCH ST(1)
fx_007b2d8e:
    FADD qword ptr [effectsAtanWords + 0x180]
fx_007b2d94:
    FMULP ST(2), ST(0)
fx_007b2d96:
    FXCH ST(1)
fx_007b2d98:
    FADD qword ptr [effectsAtanWords + 0x170]
fx_007b2d9e:
    FMULP ST(2), ST(0)
fx_007b2da0:
    FADDP ST(1), ST(0)
fx_007b2da2:
    FMUL st(0), ST(1)
fx_007b2da4:
    FADDP ST(1), ST(0)
fx_007b2da6:
    MOV ESP,EBP
fx_007b2da8:
    POP EBP
fx_007b2da9:
    RET
fx_007b2daa:
    FLD qword ptr [EBP + 0x8]
fx_007b2dad:
    FADD qword ptr [effectsAtanWords + 0x1c0]
fx_007b2db3:
    FLD qword ptr [EBP + 0x8]
fx_007b2db6:
    FXCH ST(1)
fx_007b2db8:
    FSTP qword ptr [ESP]
fx_007b2dbb:
    FLD qword ptr [EBP + 0x8]
fx_007b2dbe:
    FLD qword ptr [EBP + 0x8]
fx_007b2dc1:
    FLD qword ptr [ESP]
fx_007b2dc4:
    FSUB qword ptr [effectsAtanWords + 0x1c0]
fx_007b2dca:
    FLD qword ptr [effectsAtanWords + 0x108]
fx_007b2dd0:
    FXCH ST(1)
fx_007b2dd2:
    FST qword ptr [ESP + 0x8]
fx_007b2dd6:
    FSUB ST(3), ST(0)
fx_007b2dd8:
    FXCH ST(2)
fx_007b2dda:
    FMUL st(0), ST(3)
fx_007b2ddc:
    FLD ST(2)
fx_007b2dde:
    FMUL st(0), ST(4)
fx_007b2de0:
    FXCH ST(3)
fx_007b2de2:
    FMUL st(0), ST(0)
fx_007b2de4:
    FXCH ST(1)
fx_007b2de6:
    FADDP ST(3), ST(0)
fx_007b2de8:
    FLD ST(2)
fx_007b2dea:
    FADD st(0), ST(1)
fx_007b2dec:
    FLD ST(0)
fx_007b2dee:
    FLD qword ptr [effectsAtanWords + 0x100]
fx_007b2df4:
    FXCH ST(1)
fx_007b2df6:
    FMUL st(0), ST(0)
fx_007b2df8:
    FMUL ST(4), ST(0)
fx_007b2dfa:
    FMUL ST(1), ST(0)
fx_007b2dfc:
    FXCH ST(4)
fx_007b2dfe:
    FADD qword ptr [effectsAtanWords + 0xf8]
fx_007b2e04:
    FMUL st(0), ST(4)
fx_007b2e06:
    FXCH ST(1)
fx_007b2e08:
    FADD qword ptr [effectsAtanWords + 0xf0]
fx_007b2e0e:
    FMUL st(0), ST(4)
fx_007b2e10:
    FXCH ST(1)
fx_007b2e12:
    FADD qword ptr [effectsAtanWords + 0xe8]
fx_007b2e18:
    FMUL st(0), ST(4)
fx_007b2e1a:
    FXCH ST(1)
fx_007b2e1c:
    FADD qword ptr [effectsAtanWords + 0xe0]
fx_007b2e22:
    FMUL st(0), ST(4)
fx_007b2e24:
    FXCH ST(1)
fx_007b2e26:
    FADD qword ptr [effectsAtanWords + 0xd8]
fx_007b2e2c:
    FMUL st(0), ST(4)
fx_007b2e2e:
    FXCH ST(1)
fx_007b2e30:
    FADD qword ptr [effectsAtanWords + 0xd0]
fx_007b2e36:
    FMUL st(0), ST(4)
fx_007b2e38:
    FXCH ST(1)
fx_007b2e3a:
    FADD qword ptr [effectsAtanWords + 0xc8]
fx_007b2e40:
    FMULP ST(4), ST(0)
fx_007b2e42:
    FADD qword ptr [effectsAtanWords + 0xc0]
fx_007b2e48:
    FMULP ST(1), ST(0)
fx_007b2e4a:
    FADDP ST(2), ST(0)
fx_007b2e4c:
    FLD qword ptr [effectsAtanWords + 0x110]
fx_007b2e52:
    FMUL ST(3), ST(0)
fx_007b2e54:
    FMULP ST(1), ST(0)
fx_007b2e56:
    FXCH ST(1)
fx_007b2e58:
    FADDP ST(2), ST(0)
fx_007b2e5a:
    FXCH ST(3)
fx_007b2e5c:
    FMULP ST(1), ST(0)
fx_007b2e5e:
    FLD ST(1)
fx_007b2e60:
    FMUL st(0), ST(3)
fx_007b2e62:
    FADDP ST(1), ST(0)
fx_007b2e64:
    FADDP ST(1), ST(0)
fx_007b2e66:
    FLD qword ptr [ESP + 0x8]
fx_007b2e6a:
    FMUL ST(2), ST(0)
fx_007b2e6c:
    FADDP ST(2), ST(0)
fx_007b2e6e:
    FADDP ST(1), ST(0)
fx_007b2e70:
    MOV ESP,EBP
fx_007b2e72:
    POP EBP
fx_007b2e73:
    RET
fx_007b2e74:
    LEA ECX,[EBP + 0x8]
fx_007b2e77:
    CALL effectsAtanX87
fx_007b2e7c:
    MOV ESP,EBP
fx_007b2e7e:
    POP EBP
fx_007b2e7f:
    RET
fx_007b2e80:
    SHR EAX,0x1f
fx_007b2e83:
    CMP ECX,0x43600000
fx_007b2e89:
    JGE fx_007b3067
fx_007b2e8f:
    CMP ECX,0x40600000
fx_007b2e95:
    JGE fx_007b2fa7
fx_007b2e9b:
    FLD qword ptr [EBP + 0x8]
fx_007b2e9e:
    FLD qword ptr [effectsAtanWords + 0x148]
fx_007b2ea4:
    FADD st(0), ST(1)
fx_007b2ea6:
    FSTP qword ptr [ESP]
fx_007b2ea9:
    FLD qword ptr [ESP]
fx_007b2eac:
    CMP ECX,0x40400000
fx_007b2eb2:
    FLD qword ptr [effectsAtanWords + 0x148]
fx_007b2eb8:
    FSUB ST(1), ST(0)
fx_007b2eba:
    FXCH ST(1)
fx_007b2ebc:
    FSUB ST(2), ST(0)
fx_007b2ebe:
    FLD ST(0)
fx_007b2ec0:
    FLD ST(1)
fx_007b2ec2:
    FXCH ST(1)
fx_007b2ec4:
    FADD st(0), ST(4)
fx_007b2ec6:
    FDIVR qword ptr [effectsAtanWords + 0x120]
fx_007b2ecc:
    FST qword ptr [EBP + 0x8]
fx_007b2ecf:
    FADD ST(3), ST(0)
fx_007b2ed1:
    FXCH ST(3)
fx_007b2ed3:
    FSTP qword ptr [ESP]
fx_007b2ed6:
    FLD qword ptr [ESP]
fx_007b2ed9:
    FSUB qword ptr [effectsAtanWords + 0x148]
fx_007b2edf:
    FMUL ST(2), ST(0)
fx_007b2ee1:
    FLD ST(0)
fx_007b2ee3:
    FXCH ST(3)
fx_007b2ee5:
    FADD qword ptr [effectsAtanWords + 0x118]
fx_007b2eeb:
    FLD ST(1)
fx_007b2eed:
    FXCH ST(4)
fx_007b2eef:
    FSUBR st(0), ST(5)
fx_007b2ef1:
    FMUL ST(3), ST(0)
fx_007b2ef3:
    FADD ST(4), ST(0)
fx_007b2ef5:
    FXCH ST(4)
fx_007b2ef7:
    FMUL ST(6), ST(0)
fx_007b2ef9:
    FXCH ST(6)
fx_007b2efb:
    FADDP ST(3), ST(0)
fx_007b2efd:
    FADDP ST(2), ST(0)
fx_007b2eff:
    FXCH ST(1)
fx_007b2f01:
    FMULP ST(4), ST(0)
fx_007b2f03:
    FXCH ST(3)
fx_007b2f05:
    FADDP ST(1), ST(0)
fx_007b2f07:
    FLD ST(1)
fx_007b2f09:
    FMUL st(0), ST(0)
fx_007b2f0b:
    FLD ST(0)
fx_007b2f0d:
    FMUL st(0), ST(0)
fx_007b2f0f:
    JGE fx_007b2f66
fx_007b2f11:
    FLD qword ptr [effectsAtanWords + 0xb8]
fx_007b2f17:
    FMUL st(0), ST(1)
fx_007b2f19:
    FADD qword ptr [effectsAtanWords + 0xa8]
fx_007b2f1f:
    FMUL st(0), ST(1)
fx_007b2f21:
    FLD qword ptr [effectsAtanWords + 0xb0]
fx_007b2f27:
    FMUL st(0), ST(2)
fx_007b2f29:
    FXCH ST(1)
fx_007b2f2b:
    FADD qword ptr [effectsAtanWords + 0x98]
fx_007b2f31:
    FMUL st(0), ST(2)
fx_007b2f33:
    FXCH ST(1)
fx_007b2f35:
    FADD qword ptr [effectsAtanWords + 0xa0]
fx_007b2f3b:
    FMUL st(0), ST(2)
fx_007b2f3d:
    FXCH ST(1)
fx_007b2f3f:
    FADD qword ptr [effectsAtanWords + 0x88]
fx_007b2f45:
    FMUL st(0), ST(2)
fx_007b2f47:
    FXCH ST(1)
fx_007b2f49:
    FADD qword ptr [effectsAtanWords + 0x90]
fx_007b2f4f:
    FMULP ST(2), ST(0)
fx_007b2f51:
    FXCH ST(1)
fx_007b2f53:
    FADD qword ptr [effectsAtanWords + 0x80]
fx_007b2f59:
    FMULP ST(2), ST(0)
fx_007b2f5b:
    FADDP ST(1), ST(0)
fx_007b2f5d:
    FMULP ST(2), ST(0)
fx_007b2f5f:
    FXCH ST(1)
fx_007b2f61:
    JMP fx_007b3049
fx_007b2f66:
    FLD qword ptr [effectsAtanWords + 0x198]
fx_007b2f6c:
    FMUL st(0), ST(1)
fx_007b2f6e:
    FADD qword ptr [effectsAtanWords + 0x188]
fx_007b2f74:
    FMUL st(0), ST(1)
fx_007b2f76:
    FLD qword ptr [effectsAtanWords + 0x190]
fx_007b2f7c:
    FMUL st(0), ST(2)
fx_007b2f7e:
    FXCH ST(1)
fx_007b2f80:
    FADD qword ptr [effectsAtanWords + 0x178]
fx_007b2f86:
    FMUL st(0), ST(2)
fx_007b2f88:
    FXCH ST(1)
fx_007b2f8a:
    FADD qword ptr [effectsAtanWords + 0x180]
fx_007b2f90:
    FMULP ST(2), ST(0)
fx_007b2f92:
    FXCH ST(1)
fx_007b2f94:
    FADD qword ptr [effectsAtanWords + 0x170]
fx_007b2f9a:
    FMULP ST(2), ST(0)
fx_007b2f9c:
    FADDP ST(1), ST(0)
fx_007b2f9e:
    FMULP ST(2), ST(0)
fx_007b2fa0:
    FXCH ST(1)
fx_007b2fa2:
    JMP fx_007b3049
fx_007b2fa7:
    FLD qword ptr [effectsAtanWords + 0x120]
fx_007b2fad:
    FDIV qword ptr [EBP + 0x8]
fx_007b2fb0:
    FLD qword ptr [effectsAtanWords + 0x148]
fx_007b2fb6:
    FXCH ST(1)
fx_007b2fb8:
    FST qword ptr [EBP + 0x8]
fx_007b2fbb:
    FADD ST(1), ST(0)
fx_007b2fbd:
    FXCH ST(1)
fx_007b2fbf:
    FSTP qword ptr [ESP]
fx_007b2fc2:
    FLD ST(0)
fx_007b2fc4:
    FMUL st(0), ST(0)
fx_007b2fc6:
    FLD ST(0)
fx_007b2fc8:
    FMUL st(0), ST(0)
fx_007b2fca:
    FLD qword ptr [ESP]
fx_007b2fcd:
    FSUB qword ptr [effectsAtanWords + 0x148]
fx_007b2fd3:
    FLD ST(0)
fx_007b2fd5:
    FSUBR st(0), ST(4)
fx_007b2fd7:
    CMP ECX,0x40e00000
fx_007b2fdd:
    JGE fx_007b301f
fx_007b2fdf:
    FLD qword ptr [effectsAtanWords + 0x198]
fx_007b2fe5:
    FMUL st(0), ST(3)
fx_007b2fe7:
    FADD qword ptr [effectsAtanWords + 0x188]
fx_007b2fed:
    FMUL st(0), ST(3)
fx_007b2fef:
    FLD qword ptr [effectsAtanWords + 0x190]
fx_007b2ff5:
    FMUL st(0), ST(4)
fx_007b2ff7:
    FXCH ST(1)
fx_007b2ff9:
    FADD qword ptr [effectsAtanWords + 0x178]
fx_007b2fff:
    FMUL st(0), ST(4)
fx_007b3001:
    FXCH ST(1)
fx_007b3003:
    FADD qword ptr [effectsAtanWords + 0x180]
fx_007b3009:
    FMULP ST(4), ST(0)
fx_007b300b:
    FXCH ST(3)
fx_007b300d:
    FADD qword ptr [effectsAtanWords + 0x170]
fx_007b3013:
    FMULP ST(4), ST(0)
fx_007b3015:
    FXCH ST(3)
fx_007b3017:
    FADDP ST(2), ST(0)
fx_007b3019:
    FXCH ST(3)
fx_007b301b:
    FMULP ST(1), ST(0)
fx_007b301d:
    JMP fx_007b3049
fx_007b301f:
    FLD qword ptr [effectsAtanWords + 0x168]
fx_007b3025:
    FMUL st(0), ST(3)
fx_007b3027:
    FADD qword ptr [effectsAtanWords + 0x158]
fx_007b302d:
    FMUL st(0), ST(3)
fx_007b302f:
    FLD qword ptr [effectsAtanWords + 0x160]
fx_007b3035:
    FMULP ST(4), ST(0)
fx_007b3037:
    FXCH ST(3)
fx_007b3039:
    FADD qword ptr [effectsAtanWords + 0x150]
fx_007b303f:
    FMULP ST(4), ST(0)
fx_007b3041:
    FXCH ST(3)
fx_007b3043:
    FADDP ST(2), ST(0)
fx_007b3045:
    FXCH ST(3)
fx_007b3047:
    FMULP ST(1), ST(0)
fx_007b3049:
    ADD EAX,EAX
fx_007b304b:
    FXCH ST(1)
fx_007b304d:
    FADD qword ptr [EAX*0x8 + effectsAtanWords + 0x1a8]
fx_007b3054:
    FXCH ST(2)
fx_007b3056:
    FADD qword ptr [EAX*0x8 + effectsAtanWords + 0x1a0]
fx_007b305d:
    FXCH ST(1)
fx_007b305f:
    FADDP ST(2), ST(0)
fx_007b3061:
    FADDP ST(1), ST(0)
fx_007b3063:
    MOV ESP,EBP
fx_007b3065:
    POP EBP
fx_007b3066:
    RET
fx_007b3067:
    CMP ECX,0x7ff00000
fx_007b306d:
    JGE fx_007b3081
fx_007b306f:
    FLD qword ptr [EAX*0x8 + effectsAtanWords + 0x128]
fx_007b3076:
    FSUB qword ptr [EAX*0x8 + effectsAtanWords + 0x138]
fx_007b307d:
    MOV ESP,EBP
fx_007b307f:
    POP EBP
fx_007b3080:
    RET
fx_007b3081:
    JZ fx_007b3090
fx_007b3083:
    FLD qword ptr [EBP + 0x8]
fx_007b3086:
    FMUL qword ptr [effectsAtanWords + 0x118]
fx_007b308c:
    MOV ESP,EBP
fx_007b308e:
    POP EBP
fx_007b308f:
    RET
fx_007b3090:
    MOV EDX,dword ptr [EBP + 0x8]
fx_007b3093:
    TEST EDX,EDX
fx_007b3095:
    JZ fx_007b306f
fx_007b3097:
    JMP fx_007b3083
