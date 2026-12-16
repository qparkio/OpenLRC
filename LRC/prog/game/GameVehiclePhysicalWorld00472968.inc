//Native 00472968; complete source from output/garage_physical_world_dependencies; source analysis only.
world_00472968:
    PUSH EBP
world_00472969:
    MOV EBP,ESP
world_0047296b:
    PUSH -0x1
world_0047296d:
    PUSH 0x0
world_00472972:
    MOV EAX,0x0
world_00472978:
    PUSH EAX
world_00472979:
world_00472980:
    SUB ESP,0x158
world_00472986:
    MOV dword ptr [EBP + -0x10],ESP
world_00472989:
    MOV dword ptr [EBP + -0x5c],EDI
world_0047298c:
    MOV dword ptr [EBP + -0x58],ESI
world_0047298f:
    MOV dword ptr [EBP + -0x54],EBX
world_00472992:
    MOV EAX,0x7f7fffff
world_00472997:
    MOV dword ptr [EBP + -0x2c],ECX
world_0047299a:
    MOV EDX,0xff7fffff
world_0047299f:
    MOV dword ptr [EBP - 0x140],EAX
world_004729a5:
    MOV dword ptr [EBP - 0x13c],EAX
world_004729ab:
    MOV dword ptr [EBP - 0x138],EAX
world_004729b1:
    LEA EAX,[EBP - 0x104]
world_004729b7:
    MOV dword ptr [EBP - 0x134],0x7f7fffff
world_004729c1:
    MOV dword ptr [EBP - 0x130],0x7f7fffff
world_004729cb:
    MOV dword ptr [EBP - 0x12c],0x7f7fffff
world_004729d5:
    MOV dword ptr [EBP - 0x14c],EDX
world_004729db:
    MOV dword ptr [EBP - 0x148],EDX
world_004729e1:
    MOV dword ptr [EBP - 0x144],EDX
world_004729e7:
    MOV dword ptr [EBP - 0x128],0xff7fffff
world_004729f1:
    MOV dword ptr [EBP - 0x124],0xff7fffff
world_004729fb:
    MOV dword ptr [EBP - 0x120],0xff7fffff
world_00472a05:
    MOV EDX,dword ptr [ECX]
world_00472a07:
    PUSH EAX
world_00472a08:
    CALL dword ptr [EDX]
world_00472a0a:
    XOR EAX,EAX
world_00472a0c:
    MOV EDX,dword ptr [EBP + -0x2c]
world_00472a0f:
    CMP dword ptr [EDX + 0x1f0],0x0
world_00472a16:
    MOV dword ptr [EBP + -0x30],EAX
world_00472a19:
    JLE world_00472f25
world_00472a1f:
    MOV ECX,dword ptr [EBP + -0x30]
world_00472a22:
    LEA EDX,[ECX + ECX*0x1]
world_00472a25:
    ADD EDX,EDX
world_00472a27:
    SUB EDX,ECX
world_00472a29:
    LEA EBX,[ECX + EDX*0x4]
world_00472a2c:
    LEA ESI,[ECX + EBX*0x4]
world_00472a2f:
    MOV dword ptr [EBP + -0x3c],ESI
world_00472a32:
    LEA EDX,[ESI + ESI*0x1]
world_00472a35:
    ADD EDX,EDX
world_00472a37:
    ADD EDX,EDX
world_00472a39:
    MOV EDI,dword ptr [EBP + -0x2c]
world_00472a3c:
    MOV EAX,dword ptr [EDI + 0x1f4]
world_00472a42:
    MOV dword ptr [EBP + -0x38],EAX
world_00472a45:
    ADD EDX,EAX
world_00472a47:
    MOV EAX,0x7f7fffff
world_00472a4c:
    MOV dword ptr [EBP - 0x110],EAX
world_00472a52:
    MOV dword ptr [EBP - 0x10c],EAX
world_00472a58:
    MOV dword ptr [EBP - 0x108],EAX
world_00472a5e:
    MOV EAX,0xff7fffff
world_00472a63:
    MOV dword ptr [EBP - 0xd4],0x7f7fffff
world_00472a6d:
    MOV dword ptr [EBP - 0xd0],0x7f7fffff
world_00472a77:
    MOV dword ptr [EBP - 0xcc],0x7f7fffff
world_00472a81:
    MOV dword ptr [EBP - 0x11c],EAX
world_00472a87:
    MOV dword ptr [EBP - 0x118],EAX
world_00472a8d:
    MOV dword ptr [EBP - 0x114],EAX
world_00472a93:
    MOV dword ptr [EBP - 0xc8],0xff7fffff
world_00472a9d:
    MOV dword ptr [EBP - 0xc4],0xff7fffff
world_00472aa7:
    MOV dword ptr [EBP - 0xc0],0xff7fffff
world_00472ab1:
    FLD dword ptr [EDX + 0xe8]
world_00472ab7:
    FCOMP dword ptr [EDX + 0xf4]
world_00472abd:
    FNSTSW AX
world_00472abf:
    SAHF
world_00472ac0:
    JA world_00472aed
world_00472ac2:
    MOV ECX,dword ptr [EBP + -0x38]
world_00472ac5:
    MOV EBX,ESI
world_00472ac7:
    FLD dword ptr [ECX + EBX*0x8 + 0xec]
world_00472ace:
    FCOMP dword ptr [ECX + EBX*0x8 + 0xf8]
world_00472ad5:
    FNSTSW AX
world_00472ad7:
    SAHF
world_00472ad8:
    JA world_00472aed
world_00472ada:
    FLD dword ptr [ECX + EBX*0x8 + 0xf0]
world_00472ae1:
    FCOMP dword ptr [ECX + EBX*0x8 + 0xfc]
world_00472ae8:
    FNSTSW AX
world_00472aea:
    SAHF
world_00472aeb:
    JBE world_00472af4
world_00472aed:
    MOV EAX,0x1
world_00472af2:
    JMP world_00472af6
world_00472af4:
    XOR EAX,EAX
world_00472af6:
    TEST EAX,EAX
world_00472af8:
    JNZ world_00472e21
world_00472afe:
    XOR EAX,EAX
world_00472b00:
    MOV dword ptr [EBP + -0x34],EAX
world_00472b03:
    XOR ECX,ECX
world_00472b05:
    MOV EAX,dword ptr [EBP + -0x34]
world_00472b08:
    LEA EBX,[EAX + EAX*0x1]
world_00472b0b:
    ADD EBX,EBX
world_00472b0d:
    LEA ESI,[EBX + EBX*0x1]
world_00472b10:
    ADD ESI,EBX
world_00472b12:
    MOV dword ptr [EBP + -0x40],ESI
world_00472b15:
    MOV dword ptr [EBP + -0x14],ECX
world_00472b18:
    MOV EAX,dword ptr [EBP + -0x40]
world_00472b1b:
    MOV ESI,dword ptr [EAX + EDX*0x1 + 0xe8]
world_00472b22:
    FLD dword ptr [EAX + EDX*0x1 + 0xe8]
world_00472b29:
    LEA EAX,[ECX + ECX*0x1]
world_00472b2c:
    ADD EAX,EAX
world_00472b2e:
    LEA ECX,[EAX + EAX*0x1]
world_00472b31:
    ADD ECX,EAX
world_00472b33:
    MOV EAX,dword ptr [ECX + EDX*0x1 + 0xec]
world_00472b3a:
    MOV dword ptr [EBP + -0x18],ECX
world_00472b3d:
    MOV EBX,dword ptr [EBP + -0x38]
world_00472b40:
    FLD dword ptr [ECX + EDX*0x1 + 0xec]
world_00472b47:
    MOV ECX,dword ptr [EBP + -0x3c]
world_00472b4a:
    MOV EDI,dword ptr [EBX + ECX*0x8 + 0xf0]
world_00472b51:
    FLD dword ptr [EBX + ECX*0x8 + 0xf0]
world_00472b58:
    MOV dword ptr [EBP - 0x98],ESI
world_00472b5e:
    MOV dword ptr [EBP - 0x94],EAX
world_00472b64:
    MOV dword ptr [EBP - 0x90],EDI
world_00472b6a:
    FXCH ST(2)
world_00472b6c:
    FMUL dword ptr [EBP - 0x104]
world_00472b72:
    FADD dword ptr [EBP - 0xe0]
world_00472b78:
    FXCH ST(1)
world_00472b7a:
    FMUL dword ptr [EBP - 0xf8]
world_00472b80:
    FADDP ST(1), ST(0)
world_00472b82:
    FXCH ST(1)
world_00472b84:
    FMUL dword ptr [EBP - 0xec]
world_00472b8a:
    FADDP ST(1), ST(0)
world_00472b8c:
    FST dword ptr [EBP - 0xb0]
world_00472b92:
    FLD dword ptr [EBP - 0x100]
world_00472b98:
    FMUL dword ptr [EBP - 0x98]
world_00472b9e:
    FADD dword ptr [EBP - 0xdc]
world_00472ba4:
    FLD dword ptr [EBP - 0xf4]
world_00472baa:
    FMUL dword ptr [EBP - 0x94]
world_00472bb0:
    FADDP ST(1), ST(0)
world_00472bb2:
    FLD dword ptr [EBP - 0xe8]
world_00472bb8:
    FMUL dword ptr [EBP - 0x90]
world_00472bbe:
    FADDP ST(1), ST(0)
world_00472bc0:
    FSTP dword ptr [EBP - 0xac]
world_00472bc6:
    FLD dword ptr [EBP - 0xfc]
world_00472bcc:
    FMUL dword ptr [EBP - 0x98]
world_00472bd2:
    FADD dword ptr [EBP - 0xd8]
world_00472bd8:
    FLD dword ptr [EBP - 0xf0]
world_00472bde:
    FMUL dword ptr [EBP - 0x94]
world_00472be4:
    FADDP ST(1), ST(0)
world_00472be6:
    FLD dword ptr [EBP - 0xe4]
world_00472bec:
    FMUL dword ptr [EBP - 0x90]
world_00472bf2:
    FADDP ST(1), ST(0)
world_00472bf4:
    FSTP dword ptr [EBP - 0xa8]
world_00472bfa:
    FLD dword ptr [EBP - 0xd4]
world_00472c00:
    FCOM ST(1)
world_00472c02:
    FNSTSW AX
world_00472c04:
    SAHF
world_00472c05:
    FXCH ST(1)
world_00472c07:
    JBE world_00472c0b
world_00472c09:
    FST ST(1)
world_00472c0b:
    FXCH ST(1)
world_00472c0d:
    FSTP dword ptr [EBP - 0xd4]
world_00472c13:
    FLD dword ptr [EBP - 0xc8]
world_00472c19:
    FCOM ST(1)
world_00472c1b:
    FNSTSW AX
world_00472c1d:
    SAHF
world_00472c1e:
    JC world_00472c22
world_00472c20:
    FST ST(1)
world_00472c22:
    FSTP ST(0)
world_00472c24:
    FST dword ptr [EBP - 0xc8]
world_00472c2a:
    FLD dword ptr [EBP - 0xac]
world_00472c30:
    FLD dword ptr [EBP - 0xd0]
world_00472c36:
    FCOM ST(1)
world_00472c38:
    FNSTSW AX
world_00472c3a:
    SAHF
world_00472c3b:
    FXCH ST(1)
world_00472c3d:
    JBE world_00472c41
world_00472c3f:
    FST ST(1)
world_00472c41:
    FXCH ST(1)
world_00472c43:
    FSTP dword ptr [EBP - 0xd0]
world_00472c49:
    FLD dword ptr [EBP - 0xc4]
world_00472c4f:
    FCOM ST(1)
world_00472c51:
    FNSTSW AX
world_00472c53:
    SAHF
world_00472c54:
    JC world_00472c58
world_00472c56:
    FST ST(1)
world_00472c58:
    FSTP ST(0)
world_00472c5a:
    FST dword ptr [EBP - 0xc4]
world_00472c60:
    FLD dword ptr [EBP - 0xa8]
world_00472c66:
    FLD dword ptr [EBP - 0xcc]
world_00472c6c:
    FCOM ST(1)
world_00472c6e:
    FNSTSW AX
world_00472c70:
    SAHF
world_00472c71:
    FXCH ST(1)
world_00472c73:
    JBE world_00472c77
world_00472c75:
    FST ST(1)
world_00472c77:
    FXCH ST(1)
world_00472c79:
    FSTP dword ptr [EBP - 0xcc]
world_00472c7f:
    FLD dword ptr [EBP - 0xc0]
world_00472c85:
    FCOM ST(1)
world_00472c87:
    FNSTSW AX
world_00472c89:
    SAHF
world_00472c8a:
    JC world_00472c8e
world_00472c8c:
    FST ST(1)
world_00472c8e:
    FSTP ST(0)
world_00472c90:
    MOV EAX,dword ptr [EBP + -0x40]
world_00472c93:
    FST dword ptr [EBP - 0xc0]
world_00472c99:
    MOV EDI,dword ptr [EAX + EDX*0x1 + 0xe8]
world_00472ca0:
    FLD dword ptr [EAX + EDX*0x1 + 0xe8]
world_00472ca7:
    MOV EAX,dword ptr [EBP + -0x18]
world_00472caa:
    MOV ESI,dword ptr [EAX + EDX*0x1 + 0xec]
world_00472cb1:
    FLD dword ptr [EAX + EDX*0x1 + 0xec]
world_00472cb8:
    MOV EAX,dword ptr [EBX + ECX*0x8 + 0xfc]
world_00472cbf:
    FLD dword ptr [EBX + ECX*0x8 + 0xfc]
world_00472cc6:
    MOV ECX,dword ptr [EBP + -0x14]
world_00472cc9:
    MOV dword ptr [EBP - 0xa4],EDI
world_00472ccf:
    MOV dword ptr [EBP - 0xa0],ESI
world_00472cd5:
    MOV dword ptr [EBP - 0x9c],EAX
world_00472cdb:
    FXCH ST(2)
world_00472cdd:
    FMUL dword ptr [EBP - 0x104]
world_00472ce3:
    FADD dword ptr [EBP - 0xe0]
world_00472ce9:
    FXCH ST(1)
world_00472ceb:
    FMUL dword ptr [EBP - 0xf8]
world_00472cf1:
    FADDP ST(1), ST(0)
world_00472cf3:
    FXCH ST(1)
world_00472cf5:
    FMUL dword ptr [EBP - 0xec]
world_00472cfb:
    FADDP ST(1), ST(0)
world_00472cfd:
    FST dword ptr [EBP - 0xbc]
world_00472d03:
    FLD dword ptr [EBP - 0x100]
world_00472d09:
    FMUL dword ptr [EBP - 0xa4]
world_00472d0f:
    FADD dword ptr [EBP - 0xdc]
world_00472d15:
    FLD dword ptr [EBP - 0xf4]
world_00472d1b:
    FMUL dword ptr [EBP - 0xa0]
world_00472d21:
    FADDP ST(1), ST(0)
world_00472d23:
    FLD dword ptr [EBP - 0xe8]
world_00472d29:
    FMUL dword ptr [EBP - 0x9c]
world_00472d2f:
    FADDP ST(1), ST(0)
world_00472d31:
    FSTP dword ptr [EBP - 0xb8]
world_00472d37:
    FLD dword ptr [EBP - 0xfc]
world_00472d3d:
    FMUL dword ptr [EBP - 0xa4]
world_00472d43:
    FADD dword ptr [EBP - 0xd8]
world_00472d49:
    FLD dword ptr [EBP - 0xf0]
world_00472d4f:
    FMUL dword ptr [EBP - 0xa0]
world_00472d55:
    FADDP ST(1), ST(0)
world_00472d57:
    FLD dword ptr [EBP - 0xe4]
world_00472d5d:
    FMUL dword ptr [EBP - 0x9c]
world_00472d63:
    FADDP ST(1), ST(0)
world_00472d65:
    FSTP dword ptr [EBP - 0xb4]
world_00472d6b:
    FLD dword ptr [EBP - 0xd4]
world_00472d71:
    FCOM ST(1)
world_00472d73:
    FNSTSW AX
world_00472d75:
    SAHF
world_00472d76:
    FXCH ST(1)
world_00472d78:
    FCOM ST(4)
world_00472d7a:
    FNSTSW AX
world_00472d7c:
    JBE world_00472d80
world_00472d7e:
    FST ST(1)
world_00472d80:
    SAHF
world_00472d81:
    FXCH ST(1)
world_00472d83:
    FST dword ptr [EBP - 0xd4]
world_00472d89:
    FXCH ST(4)
world_00472d8b:
    JA world_00472d8f
world_00472d8d:
    FST ST(1)
world_00472d8f:
    FSTP ST(0)
world_00472d91:
    FST dword ptr [EBP - 0xc8]
world_00472d97:
    INC ECX
world_00472d98:
    FLD dword ptr [EBP - 0xb8]
world_00472d9e:
    FLD dword ptr [EBP - 0xd0]
world_00472da4:
    FCOM ST(1)
world_00472da6:
    FNSTSW AX
world_00472da8:
    SAHF
world_00472da9:
    FXCH ST(1)
world_00472dab:
    FCOM ST(4)
world_00472dad:
    FNSTSW AX
world_00472daf:
    JBE world_00472db3
world_00472db1:
    FST ST(1)
world_00472db3:
    SAHF
world_00472db4:
    FXCH ST(1)
world_00472db6:
    FSTP dword ptr [EBP - 0xd0]
world_00472dbc:
    FXCH ST(3)
world_00472dbe:
    JA world_00472dc2
world_00472dc0:
    FST ST(3)
world_00472dc2:
    FSTP ST(0)
world_00472dc4:
    FXCH ST(2)
world_00472dc6:
    FSTP dword ptr [EBP - 0xc4]
world_00472dcc:
    FLD dword ptr [EBP - 0xb4]
world_00472dd2:
    FLD dword ptr [EBP - 0xcc]
world_00472dd8:
    FCOM ST(1)
world_00472dda:
    FNSTSW AX
world_00472ddc:
    SAHF
world_00472ddd:
    FXCH ST(1)
world_00472ddf:
    JBE world_00472de3
world_00472de1:
    FST ST(1)
world_00472de3:
    FCOM ST(2)
world_00472de5:
    FNSTSW AX
world_00472de7:
    SAHF
world_00472de8:
    FXCH ST(1)
world_00472dea:
    FSTP dword ptr [EBP - 0xcc]
world_00472df0:
    FXCH ST(1)
world_00472df2:
    JA world_00472df6
world_00472df4:
    FST ST(1)
world_00472df6:
    FSTP ST(0)
world_00472df8:
    FSTP dword ptr [EBP - 0xc0]
world_00472dfe:
    CMP ECX,0x2
world_00472e01:
    JGE world_00472e0c
world_00472e03:
    FSTP ST(1)
world_00472e05:
    FSTP ST(0)
world_00472e07:
    JMP world_00472b15
world_00472e0c:
    MOV EAX,dword ptr [EBP + -0x34]
world_00472e0f:
    INC EAX
world_00472e10:
    CMP EAX,0x2
world_00472e13:
    MOV dword ptr [EBP + -0x34],EAX
world_00472e16:
    JGE world_00472e2d
world_00472e18:
    FSTP ST(1)
world_00472e1a:
    FSTP ST(0)
world_00472e1c:
    JMP world_00472b03
world_00472e21:
    FLD dword ptr [EBP - 0xd4]
world_00472e27:
    FLD dword ptr [EBP - 0xc8]
world_00472e2d:
    FCOM ST(1)
world_00472e2f:
    FNSTSW AX
world_00472e31:
    SAHF
world_00472e32:
    JC world_00472e56
world_00472e34:
    FLD dword ptr [EBP - 0xd0]
world_00472e3a:
    FCOMP dword ptr [EBP - 0xc4]
world_00472e40:
    FNSTSW AX
world_00472e42:
    SAHF
world_00472e43:
    JA world_00472e56
world_00472e45:
    FLD dword ptr [EBP - 0xcc]
world_00472e4b:
    FCOMP dword ptr [EBP - 0xc0]
world_00472e51:
    FNSTSW AX
world_00472e53:
    SAHF
world_00472e54:
    JBE world_00472e5d
world_00472e56:
    MOV EAX,0x1
world_00472e5b:
    JMP world_00472e5f
world_00472e5d:
    XOR EAX,EAX
world_00472e5f:
    TEST EAX,EAX
world_00472e61:
    JNZ world_00472f0b
world_00472e67:
    FLD dword ptr [EBP - 0x134]
world_00472e6d:
    FCOM ST(2)
world_00472e6f:
    FNSTSW AX
world_00472e71:
    SAHF
world_00472e72:
    JA world_00472e76
world_00472e74:
    FST ST(2)
world_00472e76:
    FSTP ST(0)
world_00472e78:
    FXCH ST(1)
world_00472e7a:
    FSTP dword ptr [EBP - 0x134]
world_00472e80:
    FLD dword ptr [EBP - 0x128]
world_00472e86:
    FCOM ST(1)
world_00472e88:
    FNSTSW AX
world_00472e8a:
    SAHF
world_00472e8b:
    JC world_00472e8f
world_00472e8d:
    FST ST(1)
world_00472e8f:
    FSTP ST(0)
world_00472e91:
    FSTP dword ptr [EBP - 0x128]
world_00472e97:
    FLD dword ptr [EBP - 0xd0]
world_00472e9d:
    FLD dword ptr [EBP - 0x130]
world_00472ea3:
    FCOM ST(1)
world_00472ea5:
    FNSTSW AX
world_00472ea7:
    SAHF
world_00472ea8:
    JA world_00472eac
world_00472eaa:
    FST ST(1)
world_00472eac:
    FSTP ST(0)
world_00472eae:
    FSTP dword ptr [EBP - 0x130]
world_00472eb4:
    FLD dword ptr [EBP - 0xc4]
world_00472eba:
    FLD dword ptr [EBP - 0x124]
world_00472ec0:
    FCOM ST(1)
world_00472ec2:
    FNSTSW AX
world_00472ec4:
    SAHF
world_00472ec5:
    JC world_00472ec9
world_00472ec7:
    FST ST(1)
world_00472ec9:
    FSTP ST(0)
world_00472ecb:
    FSTP dword ptr [EBP - 0x124]
world_00472ed1:
    FLD dword ptr [EBP - 0xcc]
world_00472ed7:
    FLD dword ptr [EBP - 0x12c]
world_00472edd:
    FCOM ST(1)
world_00472edf:
    FNSTSW AX
world_00472ee1:
    SAHF
world_00472ee2:
    JA world_00472ee6
world_00472ee4:
    FST ST(1)
world_00472ee6:
    FSTP ST(0)
world_00472ee8:
    FSTP dword ptr [EBP - 0x12c]
world_00472eee:
    FLD dword ptr [EBP - 0xc0]
world_00472ef4:
    FLD dword ptr [EBP - 0x120]
world_00472efa:
    FCOM ST(1)
world_00472efc:
    FNSTSW AX
world_00472efe:
    SAHF
world_00472eff:
    JC world_00472f03
world_00472f01:
    FST ST(1)
world_00472f03:
    FXCH ST(1)
world_00472f05:
    FST dword ptr [EBP - 0x120]
world_00472f0b:
    FSTP ST(0)
world_00472f0d:
    FSTP ST(0)
world_00472f0f:
    MOV EAX,dword ptr [EBP + -0x30]
world_00472f12:
    INC EAX
world_00472f13:
    MOV EDX,dword ptr [EBP + -0x2c]
world_00472f16:
    MOV dword ptr [EBP + -0x30],EAX
world_00472f19:
    CMP EAX,dword ptr [EDX + 0x1f0]
world_00472f1f:
    JL world_00472a1f
world_00472f25:
    MOV EAX,dword ptr [EBP - 0x134]
world_00472f2b:
    MOV EBX,EDX
world_00472f2d:
    MOV dword ptr [EBX + 0x238],EAX
world_00472f33:
    MOV EAX,dword ptr [EBP - 0x130]
world_00472f39:
    MOV dword ptr [EBX + 0x23c],EAX
world_00472f3f:
    MOV EAX,dword ptr [EBP - 0x12c]
world_00472f45:
    MOV dword ptr [EBX + 0x240],EAX
world_00472f4b:
    MOV EAX,dword ptr [EBP - 0x128]
world_00472f51:
    MOV dword ptr [EBX + 0x244],EAX
world_00472f57:
    MOV EAX,dword ptr [EBP - 0x124]
world_00472f5d:
    MOV dword ptr [EBX + 0x248],EAX
world_00472f63:
    MOV EAX,dword ptr [EBP - 0x120]
world_00472f69:
    MOV dword ptr [EBX + 0x24c],EAX
world_00472f6f:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931288]
    INC dword ptr [EDX]
    POP EDX
world_00472f75:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0092a74c]
    FLD float ptr [EDX]
    POP EDX
world_00472f7b:
    FLD dword ptr [EBP - 0x134]
world_00472f81:
    FDIV st(0), ST(1)
world_00472f83:
    FNSTCW word ptr [EBP + -0x74]
world_00472f86:
    MOVZX EAX,word ptr [EBP + -0x74]
world_00472f8a:
    AND EAX,0xfffff3ff
world_00472f8f:
    OR EAX,0x400
world_00472f94:
    MOV dword ptr [EBP + -0x6c],EAX
world_00472f97:
    FLDCW word ptr [EBP + -0x6c]
world_00472f9a:
    FRNDINT
world_00472f9c:
    FLDCW word ptr [EBP + -0x74]
world_00472f9f:
    FLD dword ptr [worldConstant008faa3c]
world_00472fa5:
    FADD ST(1), ST(0)
world_00472fa7:
    FXCH ST(1)
world_00472fa9:
    FNSTCW word ptr [EBP + -0x74]
world_00472fac:
    MOVZX EAX,word ptr [EBP + -0x74]
world_00472fb0:
    OR EAX,0xc00
world_00472fb5:
    MOV dword ptr [EBP + -0x6c],EAX
world_00472fb8:
    FLDCW word ptr [EBP + -0x6c]
world_00472fbb:
    FISTP dword ptr [EBP + -0x64]
world_00472fbe:
    FLDCW word ptr [EBP + -0x74]
world_00472fc1:
    MOV ESI,dword ptr [EBP + -0x64]
world_00472fc4:
    MOV dword ptr [EBP + -0x28],ESI
world_00472fc7:
    FLD dword ptr [EBP - 0x130]
world_00472fcd:
    FDIV st(0), ST(2)
world_00472fcf:
    FNSTCW word ptr [EBP + -0x74]
world_00472fd2:
    MOVZX EAX,word ptr [EBP + -0x74]
world_00472fd6:
    AND EAX,0xfffff3ff
world_00472fdb:
    OR EAX,0x400
world_00472fe0:
    MOV dword ptr [EBP + -0x6c],EAX
world_00472fe3:
    FLDCW word ptr [EBP + -0x6c]
world_00472fe6:
    FRNDINT
world_00472fe8:
    FLDCW word ptr [EBP + -0x74]
world_00472feb:
    FADD st(0), ST(1)
world_00472fed:
    FNSTCW word ptr [EBP + -0x74]
world_00472ff0:
    MOVZX EAX,word ptr [EBP + -0x74]
world_00472ff4:
    OR EAX,0xc00
world_00472ff9:
    MOV dword ptr [EBP + -0x6c],EAX
world_00472ffc:
    FLDCW word ptr [EBP + -0x6c]
world_00472fff:
    FISTP dword ptr [EBP + -0x64]
world_00473002:
    FLDCW word ptr [EBP + -0x74]
world_00473005:
    MOV EDX,dword ptr [EBP + -0x64]
world_00473008:
    MOV dword ptr [EBP + -0x34],EDX
world_0047300b:
    FLD dword ptr [EBP - 0x12c]
world_00473011:
    FDIV st(0), ST(2)
world_00473013:
    FNSTCW word ptr [EBP + -0x74]
world_00473016:
    MOVZX EAX,word ptr [EBP + -0x74]
world_0047301a:
    AND EAX,0xfffff3ff
world_0047301f:
    OR EAX,0x400
world_00473024:
    MOV dword ptr [EBP + -0x6c],EAX
world_00473027:
    FLDCW word ptr [EBP + -0x6c]
world_0047302a:
    FRNDINT
world_0047302c:
    FLDCW word ptr [EBP + -0x74]
world_0047302f:
    FADDP ST(1), ST(0)
world_00473031:
    FNSTCW word ptr [EBP + -0x74]
world_00473034:
    MOVZX EAX,word ptr [EBP + -0x74]
world_00473038:
    OR EAX,0xc00
world_0047303d:
    MOV dword ptr [EBP + -0x6c],EAX
world_00473040:
    FLDCW word ptr [EBP + -0x6c]
world_00473043:
    FISTP dword ptr [EBP + -0x64]
world_00473046:
    FLDCW word ptr [EBP + -0x74]
world_00473049:
    MOV ECX,dword ptr [EBP + -0x64]
world_0047304c:
    MOV dword ptr [EBP + -0x30],ECX
world_0047304f:
    FLD dword ptr [EBP - 0x128]
world_00473055:
    FDIV st(0), ST(1)
world_00473057:
    FNSTCW word ptr [EBP + -0x74]
world_0047305a:
    MOVZX EAX,word ptr [EBP + -0x74]
world_0047305e:
    AND EAX,0xfffff3ff
world_00473063:
    OR EAX,0x400
world_00473068:
    MOV dword ptr [EBP + -0x6c],EAX
world_0047306b:
    FLDCW word ptr [EBP + -0x6c]
world_0047306e:
    FRNDINT
world_00473070:
    FLDCW word ptr [EBP + -0x74]
world_00473073:
    FLD dword ptr [worldConstant008faa40]
world_00473079:
    FADD ST(1), ST(0)
world_0047307b:
    FXCH ST(1)
world_0047307d:
    FNSTCW word ptr [EBP + -0x74]
world_00473080:
    MOVZX EAX,word ptr [EBP + -0x74]
world_00473084:
    OR EAX,0xc00
world_00473089:
    MOV dword ptr [EBP + -0x6c],EAX
world_0047308c:
    FLDCW word ptr [EBP + -0x6c]
world_0047308f:
    FISTP dword ptr [EBP + -0x64]
world_00473092:
    FLDCW word ptr [EBP + -0x74]
world_00473095:
    MOV EDI,dword ptr [EBP + -0x64]
world_00473098:
    MOV dword ptr [EBP + -0x38],EDI
world_0047309b:
    FLD dword ptr [EBP - 0x124]
world_004730a1:
    FDIV st(0), ST(2)
world_004730a3:
    FNSTCW word ptr [EBP + -0x74]
world_004730a6:
    MOVZX EAX,word ptr [EBP + -0x74]
world_004730aa:
    AND EAX,0xfffff3ff
world_004730af:
    OR EAX,0x400
world_004730b4:
    MOV dword ptr [EBP + -0x6c],EAX
world_004730b7:
    FLDCW word ptr [EBP + -0x6c]
world_004730ba:
    FRNDINT
world_004730bc:
    FLDCW word ptr [EBP + -0x74]
world_004730bf:
    FADD st(0), ST(1)
world_004730c1:
    FNSTCW word ptr [EBP + -0x74]
world_004730c4:
    MOVZX EAX,word ptr [EBP + -0x74]
world_004730c8:
    OR EAX,0xc00
world_004730cd:
    MOV dword ptr [EBP + -0x6c],EAX
world_004730d0:
    FLDCW word ptr [EBP + -0x6c]
world_004730d3:
    FISTP dword ptr [EBP + -0x64]
world_004730d6:
    FLDCW word ptr [EBP + -0x74]
world_004730d9:
    MOV EAX,dword ptr [EBP + -0x64]
world_004730dc:
    MOV dword ptr [EBP + -0x3c],EAX
world_004730df:
    FLD dword ptr [EBP - 0x120]
world_004730e5:
    FDIVRP ST(2), ST(0)
world_004730e7:
    FXCH ST(1)
world_004730e9:
    FNSTCW word ptr [EBP + -0x74]
world_004730ec:
    MOVZX EAX,word ptr [EBP + -0x74]
world_004730f0:
    AND EAX,0xfffff3ff
world_004730f5:
    OR EAX,0x400
world_004730fa:
    MOV dword ptr [EBP + -0x6c],EAX
world_004730fd:
    FLDCW word ptr [EBP + -0x6c]
world_00473100:
    FRNDINT
world_00473102:
    FLDCW word ptr [EBP + -0x74]
world_00473105:
    FADDP ST(1), ST(0)
world_00473107:
    FNSTCW word ptr [EBP + -0x74]
world_0047310a:
    MOVZX EAX,word ptr [EBP + -0x74]
world_0047310e:
    OR EAX,0xc00
world_00473113:
    MOV dword ptr [EBP + -0x6c],EAX
world_00473116:
    FLDCW word ptr [EBP + -0x6c]
world_00473119:
    FISTP dword ptr [EBP + -0x64]
world_0047311c:
    FLDCW word ptr [EBP + -0x74]
world_0047311f:
    MOV EAX,dword ptr [EBP + -0x64]
world_00473122:
    CMP ESI,EDI
world_00473124:
    MOV dword ptr [EBP + -0x40],EAX
world_00473127:
    MOV dword ptr [EBX + 0x28c],ESI
world_0047312d:
    MOV dword ptr [EBX + 0x290],EDX
world_00473133:
    MOV EDX,dword ptr [EBP + -0x3c]
world_00473136:
    MOV dword ptr [EBX + 0x294],ECX
world_0047313c:
    MOV dword ptr [EBX + 0x298],EDI
world_00473142:
    MOV dword ptr [EBX + 0x29c],EDX
world_00473148:
    MOV dword ptr [EBX + 0x2a0],EAX
world_0047314e:
    JNZ world_00473207
world_00473154:
    MOV EAX,dword ptr [EBP + -0x34]
world_00473157:
    CMP EAX,EDX
world_00473159:
    JNZ world_00473207
world_0047315f:
    MOV EAX,ECX
world_00473161:
    MOV EDX,dword ptr [EBP + -0x40]
world_00473164:
    CMP EAX,EDX
world_00473166:
    JNZ world_00473207
world_0047316c:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093123c]
    MOV EAX,[EDX]
    POP EDX
world_00473171:
    DEC EAX
world_00473172:
    MOV EDX,ESI
world_00473174:
    MOV dword ptr [EBP + -0x38],EAX
world_00473177:
    NOT EAX
world_00473179:
    AND EDX,EAX
world_0047317b:
    MOV ECX,dword ptr [EBP + -0x34]
world_0047317e:
    MOV dword ptr [EBP + -0x40],EDX
world_00473181:
    AND ECX,EAX
world_00473183:
    MOV dword ptr [EBP + -0x3c],ECX
world_00473186:
    XOR EBX,EBX
world_00473188:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093122c]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_0047318e:
    AND EAX,dword ptr [EBP + -0x30]
world_00473191:
    TEST ECX,ECX
world_00473193:
    MOV dword ptr [EBP + -0x48],EAX
world_00473196:
    MOV dword ptr [EBP + -0x44],EBX
world_00473199:
    JLE world_004731c2
world_0047319b:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931230]
    MOV EAX,[EDX]
    POP EDX
world_004731a0:
    MOV EDX,dword ptr [EBP + -0x44]
world_004731a3:
    MOV EBX,dword ptr [EAX + EDX*0x4]
world_004731a6:
    TEST EBX,EBX
world_004731a8:
    JZ world_004731fa
world_004731aa:
    MOV EDX,dword ptr [EBP + -0x40]
world_004731ad:
    CMP EDX,dword ptr [EBX + 0x20]
world_004731b0:
    JNZ world_004731fa
world_004731b2:
    MOV EDX,dword ptr [EBP + -0x3c]
world_004731b5:
    CMP EDX,dword ptr [EBX + 0x24]
world_004731b8:
    JNZ world_004731fa
world_004731ba:
    MOV EDX,dword ptr [EBP + -0x48]
world_004731bd:
    CMP EDX,dword ptr [EBX + 0x28]
world_004731c0:
    JNZ world_004731fa
world_004731c2:
    MOV EAX,dword ptr [EBP + -0x44]
world_004731c5:
    CMP EAX,ECX
world_004731c7:
    JL world_00473748
world_004731cd:
    XOR EAX,EAX
world_004731cf:
    TEST ECX,ECX
world_004731d1:
    MOV dword ptr [EBP + -0x44],EAX
world_004731d4:
    JLE world_004732d1
world_004731da:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931230]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004731e0:
    MOV EAX,dword ptr [EBP + -0x44]
world_004731e3:
    CMP dword ptr [EDX + EAX*0x4],0x0
world_004731e7:
    JZ world_004732d1
world_004731ed:
    INC EAX
world_004731ee:
    CMP EAX,ECX
world_004731f0:
    MOV dword ptr [EBP + -0x44],EAX
world_004731f3:
    JL world_004731e0
world_004731f5:
    JMP world_004732d1
world_004731fa:
    MOV EDX,dword ptr [EBP + -0x44]
world_004731fd:
    INC EDX
world_004731fe:
    CMP EDX,ECX
world_00473200:
    MOV dword ptr [EBP + -0x44],EDX
world_00473203:
    JL world_004731a0
world_00473205:
    JMP world_004731c2
world_00473207:
    MOV EDX,EDI
world_00473209:
    MOV EAX,ESI
world_0047320b:
    CMP EAX,EDX
world_0047320d:
    JG world_004735f4
world_00473213:
    MOV EAX,dword ptr [EBP + -0x34]
world_00473216:
    MOV EDX,dword ptr [EBP + -0x3c]
world_00473219:
    CMP EAX,EDX
world_0047321b:
    MOV dword ptr [EBP + -0x48],EAX
world_0047321e:
    JG world_00473a8b
world_00473224:
    MOV EAX,dword ptr [EBP + -0x30]
world_00473227:
    MOV EDX,dword ptr [EBP + -0x40]
world_0047322a:
    CMP EAX,EDX
world_0047322c:
    MOV dword ptr [EBP + -0x4c],EAX
world_0047322f:
    JG world_00473a79
world_00473235:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093123c]
    MOV EAX,[EDX]
    POP EDX
world_0047323a:
    DEC EAX
world_0047323b:
    MOV EDX,dword ptr [EBP + -0x28]
world_0047323e:
    MOV dword ptr [EBP + -0x14],EAX
world_00473241:
    NOT EAX
world_00473243:
    AND EDX,EAX
world_00473245:
    MOV ECX,dword ptr [EBP + -0x48]
world_00473248:
    MOV dword ptr [EBP + -0x18],EDX
world_0047324b:
    AND ECX,EAX
world_0047324d:
    MOV dword ptr [EBP + -0x20],ECX
world_00473250:
    XOR EBX,EBX
world_00473252:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093122c]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_00473258:
    AND EAX,dword ptr [EBP + -0x4c]
world_0047325b:
    TEST ECX,ECX
world_0047325d:
    MOV dword ptr [EBP + -0x24],EAX
world_00473260:
    MOV dword ptr [EBP + -0x1c],EBX
world_00473263:
    JLE world_0047328c
world_00473265:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931230]
    MOV EAX,[EDX]
    POP EDX
world_0047326a:
    MOV EDX,dword ptr [EBP + -0x1c]
world_0047326d:
    MOV EBX,dword ptr [EAX + EDX*0x4]
world_00473270:
    TEST EBX,EBX
world_00473272:
    JZ world_004732c4
world_00473274:
    MOV EDX,dword ptr [EBP + -0x18]
world_00473277:
    CMP EDX,dword ptr [EBX + 0x20]
world_0047327a:
    JNZ world_004732c4
world_0047327c:
    MOV EDX,dword ptr [EBP + -0x20]
world_0047327f:
    CMP EDX,dword ptr [EBX + 0x24]
world_00473282:
    JNZ world_004732c4
world_00473284:
    MOV EDX,dword ptr [EBP + -0x24]
world_00473287:
    CMP EDX,dword ptr [EBX + 0x28]
world_0047328a:
    JNZ world_004732c4
world_0047328c:
    MOV EAX,dword ptr [EBP + -0x1c]
world_0047328f:
    CMP EAX,ECX
world_00473291:
    JL world_00473bdf
world_00473297:
    XOR EAX,EAX
world_00473299:
    TEST ECX,ECX
world_0047329b:
    MOV dword ptr [EBP + -0x1c],EAX
world_0047329e:
    JLE world_00473754
world_004732a4:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931230]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004732aa:
    MOV EAX,dword ptr [EBP + -0x1c]
world_004732ad:
    CMP dword ptr [EDX + EAX*0x4],0x0
world_004732b1:
    JZ world_00473754
world_004732b7:
    INC EAX
world_004732b8:
    CMP EAX,ECX
world_004732ba:
    MOV dword ptr [EBP + -0x1c],EAX
world_004732bd:
    JL world_004732aa
world_004732bf:
    JMP world_00473754
world_004732c4:
    MOV EDX,dword ptr [EBP + -0x1c]
world_004732c7:
    INC EDX
world_004732c8:
    CMP EDX,ECX
world_004732ca:
    MOV dword ptr [EBP + -0x1c],EDX
world_004732cd:
    JL world_0047326a
world_004732cf:
    JMP world_0047328c
world_004732d1:
    CMP EAX,ECX
world_004732d3:
    JL world_00473368
world_004732d9:
    LEA EDX,[ECX + 0x1]
world_004732dc:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931228]
    MOV EAX,[EDX]
    POP EDX
world_004732e1:
    CMP EDX,EAX
world_004732e3:
    JG world_004732f6
world_004732e5:
    PUSH ECX
    MOV ECX,dword ptr [worldReference0093122c]
    MOV dword ptr [ECX],EDX
    POP ECX
world_004732eb:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931230]
    MOV EBX,dword ptr [EDX]
    POP EDX
world_004732f1:
    MOV dword ptr [EBP + -0x44],ECX
world_004732f4:
    JMP world_0047335e
world_004732f6:
    JLE world_00473312
world_004732f8:
    ADD ECX,0x8
world_004732fb:
    MOV EAX,0x80000001
world_00473300:
    IMUL ECX
world_00473302:
    ADD EDX,ECX
world_00473304:
    SAR EDX,0x2
world_00473307:
    SAR ECX,0x1f
world_0047330a:
    SUB EDX,ECX
world_0047330c:
    ADD EDX,EDX
world_0047330e:
    ADD EDX,EDX
world_00473310:
    ADD EDX,EDX
world_00473312:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931234]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_00473318:
    ADD EDX,EDX
world_0047331a:
    ADD EDX,EDX
world_0047331c:
    MOV dword ptr [EBP + -0x50],ECX
world_0047331f:
    MOV EAX,dword ptr [ECX]
world_00473321:
    PUSH EDX
world_00473322:
    PUSH EAX
    MOV EAX,dword ptr [worldReference00931230]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
world_00473328:
    CALL dword ptr [EAX + 0x20]
world_0047332b:
    MOV EBX,EAX
world_0047332d:
    MOV ECX,dword ptr [EBP + -0x50]
world_00473330:
    MOV EDX,dword ptr [ECX]
world_00473332:
    PUSH EBX
world_00473333:
    CALL dword ptr [EDX + 0x8]
world_00473336:
    TEST EBX,EBX
world_00473338:
    JZ world_00473712
world_0047333e:
    SHR EAX,0x2
world_00473341:
    PUSH ECX
    MOV ECX,dword ptr [worldReference0093122c]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_00473347:
    LEA ECX,[EDX + 0x1]
world_0047334a:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931228]
    MOV [EDX],EAX
    POP EDX
world_0047334f:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931230]
    MOV dword ptr [EDX],EBX
    POP EDX
world_00473355:
    MOV dword ptr [EBP + -0x44],EDX
world_00473358:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093122c]
    MOV dword ptr [EDX],ECX
    POP EDX
world_0047335e:
    MOV EDX,dword ptr [EBP + -0x44]
world_00473361:
    MOV dword ptr [EBX + EDX*0x4],0x0
world_00473368:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931224]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_0047336e:
    MOV dword ptr [EBP - 0x150],ECX
world_00473374:
    MOV EAX,dword ptr [ECX]
world_00473376:
    PUSH 0x2c
world_00473378:
    CALL dword ptr [EAX + 0x10]
world_0047337b:
    MOV dword ptr [EBP - 0x154],EAX
world_00473381:
    TEST EAX,EAX
world_00473383:
    JZ world_0047370b
world_00473389:
    MOV dword ptr [EBP + -0x4],0x0
world_00473390:
    XOR EDX,EDX
world_00473392:
    MOV dword ptr [EAX],EDX
world_00473394:
    MOV dword ptr [EAX + 0x4],EDX
world_00473397:
    MOV dword ptr [EAX + 0x8],EDX
world_0047339a:
    MOV dword ptr [EAX + 0xc],EDX
world_0047339d:
    MOV dword ptr [EAX + 0x10],EDX
world_004733a0:
    MOV dword ptr [EAX + 0x14],EDX
world_004733a3:
    MOV dword ptr [EAX + 0x18],EDX
world_004733a6:
    MOV dword ptr [EAX + 0x1c],EDX
world_004733a9:
    MOV EDX,dword ptr [EBP + -0x40]
world_004733ac:
    MOV ECX,dword ptr [EBP + -0x3c]
world_004733af:
    MOV EBX,dword ptr [EBP + -0x48]
world_004733b2:
    MOV dword ptr [EAX + 0x20],EDX
world_004733b5:
    MOV dword ptr [EAX + 0x24],ECX
world_004733b8:
    MOV dword ptr [EAX + 0x28],EBX
world_004733bb:
    MOV dword ptr [EBP + -0x4],0xffffffff
world_004733c2:
    MOV ECX,dword ptr [EBP + -0x44]
world_004733c5:
    ADD ECX,ECX
world_004733c7:
    ADD ECX,ECX
world_004733c9:
    MOV dword ptr [EBP + -0x44],ECX
world_004733cc:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931230]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004733d2:
    MOV dword ptr [EDX + ECX*0x1],EAX
world_004733d5:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093123c]
    MOV EAX,[EDX]
    POP EDX
world_004733da:
    DEC EAX
world_004733db:
    MOV dword ptr [EBP + -0x38],EAX
world_004733de:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931230]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004733e4:
    MOV EAX,dword ptr [EBP + -0x44]
world_004733e7:
    MOV EBX,dword ptr [EAX + EDX*0x1]
world_004733ea:
    MOV dword ptr [EBP + -0x40],EBX
world_004733ed:
    MOV EAX,dword ptr [EBP + -0x38]
world_004733f0:
    MOV ESI,EAX
world_004733f2:
    AND ESI,dword ptr [EBP + -0x28]
world_004733f5:
    MOV EDI,EAX
world_004733f7:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931238]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_004733fd:
    MOV dword ptr [EBP + -0x4c],ESI
world_00473400:
    MOV EDX,0x1
world_00473405:
    AND EDI,dword ptr [EBP + -0x34]
world_00473408:
    MOV dword ptr [EBP + -0x48],EDI
world_0047340b:
    AND EAX,dword ptr [EBP + -0x30]
world_0047340e:
    MOV dword ptr [EBP + -0x38],EAX
world_00473411:
    SHL EDX,CL
world_00473413:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931224]
    MOV EAX,[EDX]
    POP EDX
world_00473418:
    SAR EDX,0x1
world_0047341a:
    MOV dword ptr [EBP + -0x50],EAX
world_0047341d:
    CMP EDX,0x1
world_00473420:
    MOV dword ptr [EBP + -0x3c],EDX
world_00473423:
    JZ world_004736a3
world_00473429:
    MOV EAX,ESI
world_0047342b:
    TEST EDX,EAX
world_0047342d:
    JZ world_00473436
world_0047342f:
    MOV EDX,0x1
world_00473434:
    JMP world_00473438
world_00473436:
    XOR EDX,EDX
world_00473438:
    MOV ECX,EDI
world_0047343a:
    MOV EAX,dword ptr [EBP + -0x3c]
world_0047343d:
    TEST ECX,EAX
world_0047343f:
    JZ world_00473448
world_00473441:
    MOV EAX,0x1
world_00473446:
    JMP world_0047344a
world_00473448:
    XOR EAX,EAX
world_0047344a:
    MOV ECX,dword ptr [EBP + -0x3c]
world_0047344d:
    MOV EBX,dword ptr [EBP + -0x38]
world_00473450:
    TEST EBX,ECX
world_00473452:
    JZ world_0047345e
world_00473454:
    MOV ECX,0x1
world_00473459:
    MOV dword ptr [EBP + -0x44],ECX
world_0047345c:
    JMP world_00473463
world_0047345e:
    XOR ECX,ECX
world_00473460:
    MOV dword ptr [EBP + -0x44],ECX
world_00473463:
    ADD EDX,EDX
world_00473465:
    ADD EDX,EDX
world_00473467:
    MOV ECX,dword ptr [EBP + -0x40]
world_0047346a:
    ADD ECX,EDX
world_0047346c:
    ADD EAX,EAX
world_0047346e:
    ADD EAX,EAX
world_00473470:
    ADD EAX,EAX
world_00473472:
    ADD ECX,EAX
world_00473474:
    MOV EAX,dword ptr [EBP + -0x44]
world_00473477:
    MOV dword ptr [EBP + -0x40],ECX
world_0047347a:
    ADD EAX,EAX
world_0047347c:
    MOV dword ptr [EBP + -0x44],EAX
world_0047347f:
    MOV EAX,dword ptr [ECX + EAX*0x8]
world_00473482:
    TEST EAX,EAX
world_00473484:
    JZ world_00473650
world_0047348a:
    MOV EDX,dword ptr [EBP + -0x50]
world_0047348d:
    MOV EBX,dword ptr [EBP + -0x3c]
world_00473490:
    MOV ESI,dword ptr [EBP + -0x38]
world_00473493:
    PUSH EDX
world_00473494:
    MOV ECX,dword ptr [EBP + -0x4c]
world_00473497:
    PUSH EBX
world_00473498:
    PUSH ESI
world_00473499:
    PUSH EDI
world_0047349a:
    PUSH ECX
world_0047349b:
    MOV ECX,EAX
world_0047349d:
    CALL worldSpatialLeaf
world_004734a2:
    MOV ESI,EAX
world_004734a4:
    TEST ESI,ESI
world_004734a6:
    JZ world_00473631
world_004734ac:
    MOV dword ptr [EBP - 0x15c],ESI
world_004734b2:
    MOV EDX,dword ptr [EBP + -0x2c]
world_004734b5:
    MOV dword ptr [EBP - 0x158],EDX
world_004734bb:
    MOV ECX,dword ptr [ESI + 0x4]
world_004734be:
    LEA EDX,[ECX + 0x1]
world_004734c1:
    MOV EBX,dword ptr [ESI]
world_004734c3:
    CMP EDX,EBX
world_004734c5:
    JG world_004734df
world_004734c7:
    ADD ECX,ECX
world_004734c9:
    ADD ECX,ECX
world_004734cb:
    ADD ECX,dword ptr [ESI + 0x8]
world_004734ce:
    MOV EDX,dword ptr [EBP - 0x158]
world_004734d4:
    MOV dword ptr [ECX],EDX
world_004734d6:
    MOV EDX,dword ptr [ESI + 0x4]
world_004734d9:
    INC EDX
world_004734da:
    MOV dword ptr [ESI + 0x4],EDX
world_004734dd:
    JMP world_00473541
world_004734df:
    JLE world_004734fb
world_004734e1:
    ADD ECX,0x8
world_004734e4:
    MOV EAX,0x80000001
world_004734e9:
    IMUL ECX
world_004734eb:
    ADD EDX,ECX
world_004734ed:
    SAR EDX,0x2
world_004734f0:
    SAR ECX,0x1f
world_004734f3:
    SUB EDX,ECX
world_004734f5:
    ADD EDX,EDX
world_004734f7:
    ADD EDX,EDX
world_004734f9:
    ADD EDX,EDX
world_004734fb:
    MOV ECX,dword ptr [ESI + 0xc]
world_004734fe:
    ADD EDX,EDX
world_00473500:
    ADD EDX,EDX
world_00473502:
    MOV dword ptr [EBP + -0x50],ECX
world_00473505:
    MOV EBX,dword ptr [ECX]
world_00473507:
    PUSH EDX
world_00473508:
    PUSH dword ptr [ESI + 0x8]
world_0047350b:
    CALL dword ptr [EBX + 0x20]
world_0047350e:
    MOV EBX,EAX
world_00473510:
    MOV ECX,dword ptr [EBP + -0x50]
world_00473513:
    MOV EDX,dword ptr [ECX]
world_00473515:
    PUSH EBX
world_00473516:
    CALL dword ptr [EDX + 0x8]
world_00473519:
    TEST EBX,EBX
world_0047351b:
    JZ world_0047360b
world_00473521:
    SHR EAX,0x2
world_00473524:
    MOV ECX,dword ptr [ESI + 0x4]
world_00473527:
    MOV dword ptr [ESI],EAX
world_00473529:
    MOV dword ptr [ESI + 0x8],EBX
world_0047352c:
    ADD ECX,ECX
world_0047352e:
    ADD ECX,ECX
world_00473530:
    ADD ECX,EBX
world_00473532:
    MOV EDX,dword ptr [EBP - 0x158]
world_00473538:
    MOV dword ptr [ECX],EDX
world_0047353a:
    MOV ECX,dword ptr [ESI + 0x4]
world_0047353d:
    INC ECX
world_0047353e:
    MOV dword ptr [ESI + 0x4],ECX
world_00473541:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093128c]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
world_00473548:
    TEST EAX,EAX
world_0047354a:
    JZ world_00473580
world_0047354c:
    MOV EAX,dword ptr [EBP + -0x28]
world_0047354f:
    MOV EDX,dword ptr [EBP + -0x34]
world_00473552:
    MOV ECX,dword ptr [EBP + -0x30]
world_00473555:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931270]
    MOV [EDX],EAX
    POP EDX
world_0047355a:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931274]
    MOV dword ptr [ECX],EDX
    POP ECX
world_00473560:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931278]
    MOV dword ptr [EDX],ECX
    POP EDX
world_00473566:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093127c]
    MOV [EDX],EAX
    POP EDX
world_0047356b:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931280]
    MOV dword ptr [ECX],EDX
    POP ECX
world_00473571:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931284]
    MOV dword ptr [EDX],ECX
    POP EDX
world_00473577:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093128c]
    MOV byte ptr [EDX],0x0
    POP EDX
world_0047357e:
    JMP world_004735f4
world_00473580:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931270]
    MOV EBX,dword ptr [EDX]
    POP EDX
world_00473586:
    MOV ECX,dword ptr [EBP + -0x28]
world_00473589:
    CMP ECX,EBX
world_0047358b:
    JGE world_0047358f
world_0047358d:
    MOV EBX,ECX
world_0047358f:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931274]
    MOV ESI,dword ptr [EDX]
    POP EDX
world_00473595:
    MOV EDX,dword ptr [EBP + -0x34]
world_00473598:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931270]
    MOV dword ptr [EDX],EBX
    POP EDX
world_0047359e:
    CMP EDX,ESI
world_004735a0:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931278]
    MOV EDI,dword ptr [EDX]
    POP EDX
world_004735a6:
    JGE world_004735aa
world_004735a8:
    MOV ESI,EDX
world_004735aa:
    MOV EAX,dword ptr [EBP + -0x30]
world_004735ad:
    CMP EAX,EDI
world_004735af:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931274]
    MOV dword ptr [EDX],ESI
    POP EDX
world_004735b5:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093127c]
    MOV EBX,dword ptr [EDX]
    POP EDX
world_004735bb:
    JGE world_004735bf
world_004735bd:
    MOV EDI,EAX
world_004735bf:
    CMP ECX,EBX
world_004735c1:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931278]
    MOV dword ptr [EDX],EDI
    POP EDX
world_004735c7:
    JG world_004735cb
world_004735c9:
    MOV ECX,EBX
world_004735cb:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093127c]
    MOV dword ptr [EDX],ECX
    POP EDX
world_004735d1:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931280]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_004735d7:
    CMP EDX,ECX
world_004735d9:
    JG world_004735dd
world_004735db:
    MOV EDX,ECX
world_004735dd:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931280]
    MOV dword ptr [ECX],EDX
    POP ECX
world_004735e3:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931284]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004735e9:
    CMP EAX,EDX
world_004735eb:
    JG world_004735ef
world_004735ed:
    MOV EAX,EDX
world_004735ef:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931284]
    MOV [EDX],EAX
    POP EDX
world_004735f4:
    MOV EDI,dword ptr [EBP + -0x5c]
world_004735f7:
    MOV ESI,dword ptr [EBP + -0x58]
world_004735fa:
    MOV EBX,dword ptr [EBP + -0x54]
world_004735fd:
    MOV ECX,dword ptr [EBP + -0xc]
world_00473600:
world_00473607:
    MOV ESP,EBP
world_00473609:
    POP EBP
world_0047360a:
    RET
world_0047360b:
    LEA ECX,[ESI + 0x8]
world_0047360e:
    LEA EDI,[ESI + 0x4]
world_00473611:
    LEA EBX,[EBP - 0x158]
world_00473617:
    PUSH 0x8
world_00473619:
    MOV EDX,ESI
world_0047361b:
    PUSH EBX
world_0047361c:
    PUSH 0x4
world_0047361e:
    PUSH 0x1
world_00473620:
    PUSH dword ptr [ESI + 0x4]
world_00473623:
    PUSH dword ptr [ESI + 0xc]
world_00473626:
    PUSH EDI
world_00473627:
    CALL worldInsertArray
world_0047362c:
    JMP world_00473541
world_00473631:
    MOV ECX,offset worldText009c7e20
world_00473636:
    MOV EDX,0x11c
world_0047363b:
    CALL worldDiagnosticContext
world_00473640:
    PUSH offset worldText009c7ed0
world_00473645:
    CALL worldDiagnosticFatal
world_0047364a:
    POP ECX
world_0047364b:
    JMP world_004734ac
world_00473650:
    MOV ECX,dword ptr [EBP + -0x50]
world_00473653:
    MOV dword ptr [EBP - 0x160],ECX
world_00473659:
    MOV EAX,dword ptr [ECX]
world_0047365b:
    PUSH 0x20
world_0047365d:
    CALL dword ptr [EAX + 0x10]
world_00473660:
    MOV dword ptr [EBP - 0x164],EAX
world_00473666:
    TEST EAX,EAX
world_00473668:
    JZ world_0047369f
world_0047366a:
    MOV dword ptr [EBP + -0x4],0x1
world_00473671:
    XOR EDX,EDX
world_00473673:
    MOV dword ptr [EAX],EDX
world_00473675:
    MOV dword ptr [EAX + 0x4],EDX
world_00473678:
    MOV dword ptr [EAX + 0x8],EDX
world_0047367b:
    MOV dword ptr [EAX + 0xc],EDX
world_0047367e:
    MOV dword ptr [EAX + 0x10],EDX
world_00473681:
    MOV dword ptr [EAX + 0x14],EDX
world_00473684:
    MOV dword ptr [EAX + 0x18],EDX
world_00473687:
    MOV dword ptr [EAX + 0x1c],EDX
world_0047368a:
    MOV dword ptr [EBP + -0x4],0xffffffff
world_00473691:
    MOV EBX,dword ptr [EBP + -0x44]
world_00473694:
    MOV EDX,dword ptr [EBP + -0x40]
world_00473697:
    MOV dword ptr [EDX + EBX*0x8],EAX
world_0047369a:
    JMP world_0047348a
world_0047369f:
    XOR EAX,EAX
world_004736a1:
    JMP world_00473691
world_004736a3:
    MOV EAX,ESI
world_004736a5:
    AND EAX,0x1
world_004736a8:
    MOV ECX,EDI
world_004736aa:
    AND ECX,0x1
world_004736ad:
    MOV EDX,dword ptr [EBP + -0x38]
world_004736b0:
    AND EDX,0x1
world_004736b3:
    ADD EAX,EAX
world_004736b5:
    ADD EAX,EAX
world_004736b7:
    ADD EBX,EAX
world_004736b9:
    ADD ECX,ECX
world_004736bb:
    ADD ECX,ECX
world_004736bd:
    MOV dword ptr [EBP + -0x40],EBX
world_004736c0:
    ADD ECX,ECX
world_004736c2:
    ADD EDX,EDX
world_004736c4:
    ADD EDX,EDX
world_004736c6:
    ADD EDX,EDX
world_004736c8:
    ADD EDX,EDX
world_004736ca:
    ADD ECX,EDX
world_004736cc:
    MOV ESI,dword ptr [ECX + EBX*0x1]
world_004736cf:
    TEST ESI,ESI
world_004736d1:
    MOV dword ptr [EBP + -0x48],ECX
world_004736d4:
    JNZ world_004734a4
world_004736da:
    MOV ECX,dword ptr [EBP + -0x50]
world_004736dd:
    MOV EAX,dword ptr [ECX]
world_004736df:
    PUSH 0x10
world_004736e1:
    CALL dword ptr [EAX + 0x10]
world_004736e4:
    MOV ESI,EAX
world_004736e6:
    TEST ESI,ESI
world_004736e8:
    JZ world_004736fe
world_004736ea:
    CALL worldScoreAllocator
world_004736ef:
    XOR ECX,ECX
world_004736f1:
    MOV dword ptr [ESI + 0x8],ECX
world_004736f4:
    MOV dword ptr [ESI + 0x4],ECX
world_004736f7:
    MOV dword ptr [ESI],ECX
world_004736f9:
    MOV dword ptr [ESI + 0xc],EAX
world_004736fc:
    JMP world_00473700
world_004736fe:
    XOR ESI,ESI
world_00473700:
    MOV ECX,dword ptr [EBP + -0x48]
world_00473703:
    MOV dword ptr [ECX + EBX*0x1],ESI
world_00473706:
    JMP world_004734a4
world_0047370b:
    XOR EAX,EAX
world_0047370d:
    JMP world_004733c2
world_00473712:
    PUSH 0x8
world_00473714:
    MOV ECX,dword ptr [worldReference00931230]
world_00473719:
    MOV EDX,dword ptr [worldReference00931228]
world_0047371e:
    PUSH 0x0
world_00473720:
    PUSH 0x4
world_00473722:
    PUSH 0x1
world_00473724:
    PUSH EAX
    MOV EAX,dword ptr [worldReference0093122c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
world_0047372a:
    PUSH EAX
    MOV EAX,dword ptr [worldReference00931234]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
world_00473730:
    PUSH dword ptr [worldReference0093122c]
world_00473735:
    CALL worldInsertArray
world_0047373a:
    MOV dword ptr [EBP + -0x44],EAX
world_0047373d:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931230]
    MOV EBX,dword ptr [EDX]
    POP EDX
world_00473743:
    JMP world_0047335e
world_00473748:
    ADD EAX,EAX
world_0047374a:
    ADD EAX,EAX
world_0047374c:
    MOV dword ptr [EBP + -0x44],EAX
world_0047374f:
    JMP world_004733de
world_00473754:
    CMP EAX,ECX
world_00473756:
    JL world_004737eb
world_0047375c:
    LEA EDX,[ECX + 0x1]
world_0047375f:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931228]
    MOV EAX,[EDX]
    POP EDX
world_00473764:
    CMP EDX,EAX
world_00473766:
    JG world_00473779
world_00473768:
    PUSH ECX
    MOV ECX,dword ptr [worldReference0093122c]
    MOV dword ptr [ECX],EDX
    POP ECX
world_0047376e:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931230]
    MOV EBX,dword ptr [EDX]
    POP EDX
world_00473774:
    MOV dword ptr [EBP + -0x1c],ECX
world_00473777:
    JMP world_004737e1
world_00473779:
    JLE world_00473795
world_0047377b:
    ADD ECX,0x8
world_0047377e:
    MOV EAX,0x80000001
world_00473783:
    IMUL ECX
world_00473785:
    ADD EDX,ECX
world_00473787:
    SAR EDX,0x2
world_0047378a:
    SAR ECX,0x1f
world_0047378d:
    SUB EDX,ECX
world_0047378f:
    ADD EDX,EDX
world_00473791:
    ADD EDX,EDX
world_00473793:
    ADD EDX,EDX
world_00473795:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931234]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_0047379b:
    ADD EDX,EDX
world_0047379d:
    ADD EDX,EDX
world_0047379f:
    MOV dword ptr [EBP + -0x44],ECX
world_004737a2:
    MOV EAX,dword ptr [ECX]
world_004737a4:
    PUSH EDX
world_004737a5:
    PUSH EAX
    MOV EAX,dword ptr [worldReference00931230]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
world_004737ab:
    CALL dword ptr [EAX + 0x20]
world_004737ae:
    MOV EBX,EAX
world_004737b0:
    MOV ECX,dword ptr [EBP + -0x44]
world_004737b3:
    MOV EDX,dword ptr [ECX]
world_004737b5:
    PUSH EBX
world_004737b6:
    CALL dword ptr [EDX + 0x8]
world_004737b9:
    TEST EBX,EBX
world_004737bb:
    JZ world_00473ba9
world_004737c1:
    SHR EAX,0x2
world_004737c4:
    PUSH ECX
    MOV ECX,dword ptr [worldReference0093122c]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_004737ca:
    LEA ECX,[EDX + 0x1]
world_004737cd:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931228]
    MOV [EDX],EAX
    POP EDX
world_004737d2:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931230]
    MOV dword ptr [EDX],EBX
    POP EDX
world_004737d8:
    MOV dword ptr [EBP + -0x1c],EDX
world_004737db:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093122c]
    MOV dword ptr [EDX],ECX
    POP EDX
world_004737e1:
    MOV EDX,dword ptr [EBP + -0x1c]
world_004737e4:
    MOV dword ptr [EBX + EDX*0x4],0x0
world_004737eb:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931224]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_004737f1:
    MOV dword ptr [EBP + -0x78],ECX
world_004737f4:
    MOV EAX,dword ptr [ECX]
world_004737f6:
    PUSH 0x2c
world_004737f8:
    CALL dword ptr [EAX + 0x10]
world_004737fb:
    MOV dword ptr [EBP + -0x7c],EAX
world_004737fe:
    TEST EAX,EAX
world_00473800:
    JZ world_00473ba2
world_00473806:
    MOV dword ptr [EBP + -0x4],0x2
world_0047380d:
    XOR EDX,EDX
world_0047380f:
    MOV dword ptr [EAX],EDX
world_00473811:
    MOV dword ptr [EAX + 0x4],EDX
world_00473814:
    MOV dword ptr [EAX + 0x8],EDX
world_00473817:
    MOV dword ptr [EAX + 0xc],EDX
world_0047381a:
    MOV dword ptr [EAX + 0x10],EDX
world_0047381d:
    MOV dword ptr [EAX + 0x14],EDX
world_00473820:
    MOV dword ptr [EAX + 0x18],EDX
world_00473823:
    MOV dword ptr [EAX + 0x1c],EDX
world_00473826:
    MOV EDX,dword ptr [EBP + -0x18]
world_00473829:
    MOV ECX,dword ptr [EBP + -0x20]
world_0047382c:
    MOV EBX,dword ptr [EBP + -0x24]
world_0047382f:
    MOV dword ptr [EAX + 0x20],EDX
world_00473832:
    MOV dword ptr [EAX + 0x24],ECX
world_00473835:
    MOV dword ptr [EAX + 0x28],EBX
world_00473838:
    MOV dword ptr [EBP + -0x4],0xffffffff
world_0047383f:
    MOV ECX,dword ptr [EBP + -0x1c]
world_00473842:
    ADD ECX,ECX
world_00473844:
    ADD ECX,ECX
world_00473846:
    MOV dword ptr [EBP + -0x1c],ECX
world_00473849:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931230]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_0047384f:
    MOV dword ptr [EDX + ECX*0x1],EAX
world_00473852:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093123c]
    MOV EAX,[EDX]
    POP EDX
world_00473857:
    DEC EAX
world_00473858:
    MOV dword ptr [EBP + -0x14],EAX
world_0047385b:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931230]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_00473861:
    MOV EAX,dword ptr [EBP + -0x1c]
world_00473864:
    MOV EBX,dword ptr [EAX + EDX*0x1]
world_00473867:
    MOV dword ptr [EBP + -0x18],EBX
world_0047386a:
    MOV ESI,dword ptr [EBP + -0x28]
world_0047386d:
    MOV EAX,dword ptr [EBP + -0x14]
world_00473870:
    AND ESI,EAX
world_00473872:
    MOV EDI,dword ptr [EBP + -0x48]
world_00473875:
    MOV dword ptr [EBP + -0x50],ESI
world_00473878:
    AND EDI,EAX
world_0047387a:
    MOV dword ptr [EBP + -0x24],EDI
world_0047387d:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931238]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_00473883:
    MOV EDX,0x1
world_00473888:
    AND EAX,dword ptr [EBP + -0x4c]
world_0047388b:
    MOV dword ptr [EBP + -0x14],EAX
world_0047388e:
    SHL EDX,CL
world_00473890:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931224]
    MOV EAX,[EDX]
    POP EDX
world_00473895:
    SAR EDX,0x1
world_00473897:
    MOV dword ptr [EBP + -0x44],EAX
world_0047389a:
    CMP EDX,0x1
world_0047389d:
    MOV dword ptr [EBP + -0x1c],EDX
world_004738a0:
    JZ world_00473b37
world_004738a6:
    MOV EAX,ESI
world_004738a8:
    TEST EDX,EAX
world_004738aa:
    JZ world_004738b3
world_004738ac:
    MOV EDX,0x1
world_004738b1:
    JMP world_004738b5
world_004738b3:
    XOR EDX,EDX
world_004738b5:
    MOV ECX,EDI
world_004738b7:
    MOV EAX,dword ptr [EBP + -0x1c]
world_004738ba:
    TEST ECX,EAX
world_004738bc:
    JZ world_004738c5
world_004738be:
    MOV EAX,0x1
world_004738c3:
    JMP world_004738c7
world_004738c5:
    XOR EAX,EAX
world_004738c7:
    MOV ECX,dword ptr [EBP + -0x1c]
world_004738ca:
    MOV EBX,dword ptr [EBP + -0x14]
world_004738cd:
    TEST EBX,ECX
world_004738cf:
    JZ world_004738db
world_004738d1:
    MOV ECX,0x1
world_004738d6:
    MOV dword ptr [EBP + -0x20],ECX
world_004738d9:
    JMP world_004738e0
world_004738db:
    XOR ECX,ECX
world_004738dd:
    MOV dword ptr [EBP + -0x20],ECX
world_004738e0:
    ADD EDX,EDX
world_004738e2:
    ADD EDX,EDX
world_004738e4:
    MOV ECX,dword ptr [EBP + -0x18]
world_004738e7:
    ADD ECX,EDX
world_004738e9:
    ADD EAX,EAX
world_004738eb:
    ADD EAX,EAX
world_004738ed:
    ADD EAX,EAX
world_004738ef:
    ADD ECX,EAX
world_004738f1:
    MOV EAX,dword ptr [EBP + -0x20]
world_004738f4:
    MOV dword ptr [EBP + -0x18],ECX
world_004738f7:
    ADD EAX,EAX
world_004738f9:
    MOV dword ptr [EBP + -0x20],EAX
world_004738fc:
    MOV EAX,dword ptr [ECX + EAX*0x8]
world_004738ff:
    TEST EAX,EAX
world_00473901:
    JZ world_00473ae4
world_00473907:
    MOV EDX,dword ptr [EBP + -0x44]
world_0047390a:
    MOV EBX,dword ptr [EBP + -0x1c]
world_0047390d:
    MOV ESI,dword ptr [EBP + -0x14]
world_00473910:
    PUSH EDX
world_00473911:
    MOV ECX,dword ptr [EBP + -0x50]
world_00473914:
    PUSH EBX
world_00473915:
    PUSH ESI
world_00473916:
    PUSH EDI
world_00473917:
    PUSH ECX
world_00473918:
    MOV ECX,EAX
world_0047391a:
    CALL worldSpatialLeaf
world_0047391f:
    MOV EBX,EAX
world_00473921:
    TEST EBX,EBX
world_00473923:
    JZ world_00473ac5
world_00473929:
    MOV dword ptr [EBP - 0x84],EBX
world_0047392f:
    MOV EDX,dword ptr [EBP + -0x2c]
world_00473932:
    MOV dword ptr [EBP + -0x80],EDX
world_00473935:
    MOV ECX,dword ptr [EBX + 0x4]
world_00473938:
    LEA EDX,[ECX + 0x1]
world_0047393b:
    MOV ESI,dword ptr [EBX]
world_0047393d:
    CMP EDX,ESI
world_0047393f:
    JG world_00473956
world_00473941:
    ADD ECX,ECX
world_00473943:
    ADD ECX,ECX
world_00473945:
    ADD ECX,dword ptr [EBX + 0x8]
world_00473948:
    MOV EDX,dword ptr [EBP + -0x80]
world_0047394b:
    MOV dword ptr [ECX],EDX
world_0047394d:
    MOV EDX,dword ptr [EBX + 0x4]
world_00473950:
    INC EDX
world_00473951:
    MOV dword ptr [EBX + 0x4],EDX
world_00473954:
    JMP world_004739b3
world_00473956:
    JLE world_00473972
world_00473958:
    ADD ECX,0x8
world_0047395b:
    MOV EAX,0x80000001
world_00473960:
    IMUL ECX
world_00473962:
    ADD EDX,ECX
world_00473964:
    SAR EDX,0x2
world_00473967:
    SAR ECX,0x1f
world_0047396a:
    SUB EDX,ECX
world_0047396c:
    ADD EDX,EDX
world_0047396e:
    ADD EDX,EDX
world_00473970:
    ADD EDX,EDX
world_00473972:
    MOV EDI,dword ptr [EBX + 0xc]
world_00473975:
    ADD EDX,EDX
world_00473977:
    ADD EDX,EDX
world_00473979:
    MOV ESI,dword ptr [EDI]
world_0047397b:
    MOV ECX,EDI
world_0047397d:
    PUSH EDX
world_0047397e:
    PUSH dword ptr [EBX + 0x8]
world_00473981:
    CALL dword ptr [ESI + 0x20]
world_00473984:
    MOV ESI,EAX
world_00473986:
    MOV EDX,dword ptr [EDI]
world_00473988:
    MOV ECX,EDI
world_0047398a:
    PUSH ESI
world_0047398b:
    CALL dword ptr [EDX + 0x8]
world_0047398e:
    TEST ESI,ESI
world_00473990:
    JZ world_00473aa2
world_00473996:
    SHR EAX,0x2
world_00473999:
    MOV ECX,dword ptr [EBX + 0x4]
world_0047399c:
    MOV dword ptr [EBX],EAX
world_0047399e:
    MOV dword ptr [EBX + 0x8],ESI
world_004739a1:
    ADD ECX,ECX
world_004739a3:
    ADD ECX,ECX
world_004739a5:
    ADD ECX,ESI
world_004739a7:
    MOV EDX,dword ptr [EBP + -0x80]
world_004739aa:
    MOV dword ptr [ECX],EDX
world_004739ac:
    MOV ECX,dword ptr [EBX + 0x4]
world_004739af:
    INC ECX
world_004739b0:
    MOV dword ptr [EBX + 0x4],ECX
world_004739b3:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093128c]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
world_004739ba:
    TEST EAX,EAX
world_004739bc:
    JZ world_004739f2
world_004739be:
    MOV EAX,dword ptr [EBP + -0x28]
world_004739c1:
    MOV EDX,dword ptr [EBP + -0x48]
world_004739c4:
    MOV ECX,dword ptr [EBP + -0x4c]
world_004739c7:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931270]
    MOV [EDX],EAX
    POP EDX
world_004739cc:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931274]
    MOV dword ptr [ECX],EDX
    POP ECX
world_004739d2:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931278]
    MOV dword ptr [EDX],ECX
    POP EDX
world_004739d8:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093127c]
    MOV [EDX],EAX
    POP EDX
world_004739dd:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931280]
    MOV dword ptr [ECX],EDX
    POP ECX
world_004739e3:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931284]
    MOV dword ptr [EDX],ECX
    POP EDX
world_004739e9:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093128c]
    MOV byte ptr [EDX],0x0
    POP EDX
world_004739f0:
    JMP world_00473a67
world_004739f2:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931270]
    MOV EBX,dword ptr [EDX]
    POP EDX
world_004739f8:
    MOV ECX,dword ptr [EBP + -0x28]
world_004739fb:
    CMP ECX,EBX
world_004739fd:
    JGE world_00473a01
world_004739ff:
    MOV EBX,ECX
world_00473a01:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931274]
    MOV ESI,dword ptr [EDX]
    POP EDX
world_00473a07:
    MOV EDX,dword ptr [EBP + -0x48]
world_00473a0a:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931270]
    MOV dword ptr [EDX],EBX
    POP EDX
world_00473a10:
    CMP EDX,ESI
world_00473a12:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931278]
    MOV EDI,dword ptr [EDX]
    POP EDX
world_00473a18:
    JGE world_00473a1c
world_00473a1a:
    MOV ESI,EDX
world_00473a1c:
    MOV EAX,dword ptr [EBP + -0x4c]
world_00473a1f:
    CMP EAX,EDI
world_00473a21:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931274]
    MOV dword ptr [EDX],ESI
    POP EDX
world_00473a27:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093127c]
    MOV EBX,dword ptr [EDX]
    POP EDX
world_00473a2d:
    JGE world_00473a31
world_00473a2f:
    MOV EDI,EAX
world_00473a31:
    CMP ECX,EBX
world_00473a33:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931278]
    MOV dword ptr [EDX],EDI
    POP EDX
world_00473a39:
    JLE world_00473a3d
world_00473a3b:
    MOV EBX,ECX
world_00473a3d:
    PUSH EDX
    MOV EDX,dword ptr [worldReference0093127c]
    MOV dword ptr [EDX],EBX
    POP EDX
world_00473a43:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931280]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_00473a49:
    CMP EDX,ECX
world_00473a4b:
    JLE world_00473a4f
world_00473a4d:
    MOV ECX,EDX
world_00473a4f:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931284]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_00473a55:
    CMP EAX,EDX
world_00473a57:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931280]
    MOV dword ptr [EDX],ECX
    POP EDX
world_00473a5d:
    JLE world_00473a61
world_00473a5f:
    MOV EDX,EAX
world_00473a61:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931284]
    MOV dword ptr [ECX],EDX
    POP ECX
world_00473a67:
    MOV EAX,dword ptr [EBP + -0x4c]
world_00473a6a:
    INC EAX
world_00473a6b:
    MOV EDX,dword ptr [EBP + -0x40]
world_00473a6e:
    MOV dword ptr [EBP + -0x4c],EAX
world_00473a71:
    CMP EAX,EDX
world_00473a73:
    JLE world_00473235
world_00473a79:
    MOV EAX,dword ptr [EBP + -0x48]
world_00473a7c:
    INC EAX
world_00473a7d:
    MOV EDX,dword ptr [EBP + -0x3c]
world_00473a80:
    MOV dword ptr [EBP + -0x48],EAX
world_00473a83:
    CMP EAX,EDX
world_00473a85:
    JLE world_00473224
world_00473a8b:
    MOV EAX,dword ptr [EBP + -0x28]
world_00473a8e:
    INC EAX
world_00473a8f:
    MOV EDX,dword ptr [EBP + -0x38]
world_00473a92:
    MOV dword ptr [EBP + -0x28],EAX
world_00473a95:
    CMP EAX,EDX
world_00473a97:
    JLE world_00473213
world_00473a9d:
    JMP world_004735f4
world_00473aa2:
    LEA ECX,[EBX + 0x8]
world_00473aa5:
    LEA EDI,[EBX + 0x4]
world_00473aa8:
    LEA ESI,[EBP + -0x80]
world_00473aab:
    PUSH 0x8
world_00473aad:
    MOV EDX,EBX
world_00473aaf:
    PUSH ESI
world_00473ab0:
    PUSH 0x4
world_00473ab2:
    PUSH 0x1
world_00473ab4:
    PUSH dword ptr [EBX + 0x4]
world_00473ab7:
    PUSH dword ptr [EBX + 0xc]
world_00473aba:
    PUSH EDI
world_00473abb:
    CALL worldInsertArray
world_00473ac0:
    JMP world_004739b3
world_00473ac5:
    MOV ECX,offset worldText009c7e20
world_00473aca:
    MOV EDX,0x125
world_00473acf:
    CALL worldDiagnosticContext
world_00473ad4:
    PUSH offset worldText009c7ed0
world_00473ad9:
    CALL worldDiagnosticFatal
world_00473ade:
    POP ECX
world_00473adf:
    JMP world_00473929
world_00473ae4:
    MOV ECX,dword ptr [EBP + -0x44]
world_00473ae7:
    MOV dword ptr [EBP - 0x88],ECX
world_00473aed:
    MOV EAX,dword ptr [ECX]
world_00473aef:
    PUSH 0x20
world_00473af1:
    CALL dword ptr [EAX + 0x10]
world_00473af4:
    MOV dword ptr [EBP - 0x8c],EAX
world_00473afa:
    TEST EAX,EAX
world_00473afc:
    JZ world_00473b33
world_00473afe:
    MOV dword ptr [EBP + -0x4],0x3
world_00473b05:
    XOR EDX,EDX
world_00473b07:
    MOV dword ptr [EAX],EDX
world_00473b09:
    MOV dword ptr [EAX + 0x4],EDX
world_00473b0c:
    MOV dword ptr [EAX + 0x8],EDX
world_00473b0f:
    MOV dword ptr [EAX + 0xc],EDX
world_00473b12:
    MOV dword ptr [EAX + 0x10],EDX
world_00473b15:
    MOV dword ptr [EAX + 0x14],EDX
world_00473b18:
    MOV dword ptr [EAX + 0x18],EDX
world_00473b1b:
    MOV dword ptr [EAX + 0x1c],EDX
world_00473b1e:
    MOV dword ptr [EBP + -0x4],0xffffffff
world_00473b25:
    MOV EBX,dword ptr [EBP + -0x20]
world_00473b28:
    MOV EDX,dword ptr [EBP + -0x18]
world_00473b2b:
    MOV dword ptr [EDX + EBX*0x8],EAX
world_00473b2e:
    JMP world_00473907
world_00473b33:
    XOR EAX,EAX
world_00473b35:
    JMP world_00473b25
world_00473b37:
    MOV EAX,ESI
world_00473b39:
    AND EAX,0x1
world_00473b3c:
    MOV ECX,EDI
world_00473b3e:
    AND ECX,0x1
world_00473b41:
    MOV EDX,dword ptr [EBP + -0x14]
world_00473b44:
    AND EDX,0x1
world_00473b47:
    ADD EAX,EAX
world_00473b49:
    ADD EAX,EAX
world_00473b4b:
    ADD EBX,EAX
world_00473b4d:
    ADD ECX,ECX
world_00473b4f:
    ADD ECX,ECX
world_00473b51:
    MOV dword ptr [EBP + -0x18],EBX
world_00473b54:
    ADD ECX,ECX
world_00473b56:
    ADD EDX,EDX
world_00473b58:
    ADD EDX,EDX
world_00473b5a:
    ADD EDX,EDX
world_00473b5c:
    ADD EDX,EDX
world_00473b5e:
    ADD ECX,EDX
world_00473b60:
    MOV EBX,dword ptr [ECX + EBX*0x1]
world_00473b63:
    TEST EBX,EBX
world_00473b65:
    MOV dword ptr [EBP + -0x24],ECX
world_00473b68:
    JNZ world_00473921
world_00473b6e:
    MOV ECX,dword ptr [EBP + -0x44]
world_00473b71:
    MOV EAX,dword ptr [ECX]
world_00473b73:
    PUSH 0x10
world_00473b75:
    CALL dword ptr [EAX + 0x10]
world_00473b78:
    MOV EBX,EAX
world_00473b7a:
    TEST EBX,EBX
world_00473b7c:
    JZ world_00473b92
world_00473b7e:
    CALL worldScoreAllocator
world_00473b83:
    XOR ECX,ECX
world_00473b85:
    MOV dword ptr [EBX + 0x8],ECX
world_00473b88:
    MOV dword ptr [EBX + 0x4],ECX
world_00473b8b:
    MOV dword ptr [EBX],ECX
world_00473b8d:
    MOV dword ptr [EBX + 0xc],EAX
world_00473b90:
    JMP world_00473b94
world_00473b92:
    XOR EBX,EBX
world_00473b94:
    MOV ECX,dword ptr [EBP + -0x24]
world_00473b97:
    MOV ESI,dword ptr [EBP + -0x18]
world_00473b9a:
    MOV dword ptr [ECX + ESI*0x1],EBX
world_00473b9d:
    JMP world_00473921
world_00473ba2:
    XOR EAX,EAX
world_00473ba4:
    JMP world_0047383f
world_00473ba9:
    PUSH 0x8
world_00473bab:
    MOV ECX,dword ptr [worldReference00931230]
world_00473bb0:
    MOV EDX,dword ptr [worldReference00931228]
world_00473bb5:
    PUSH 0x0
world_00473bb7:
    PUSH 0x4
world_00473bb9:
    PUSH 0x1
world_00473bbb:
    PUSH EAX
    MOV EAX,dword ptr [worldReference0093122c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
world_00473bc1:
    PUSH EAX
    MOV EAX,dword ptr [worldReference00931234]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
world_00473bc7:
    PUSH dword ptr [worldReference0093122c]
world_00473bcc:
    CALL worldInsertArray
world_00473bd1:
    MOV dword ptr [EBP + -0x1c],EAX
world_00473bd4:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931230]
    MOV EBX,dword ptr [EDX]
    POP EDX
world_00473bda:
    JMP world_004737e1
world_00473bdf:
    ADD EAX,EAX
world_00473be1:
    ADD EAX,EAX
world_00473be3:
    MOV dword ptr [EBP + -0x1c],EAX
world_00473be6:
    JMP world_0047385b
