    PUSH EBP
    MOV EBP,ESP
    SUB ESP,0x70
    MOV dword ptr [EBP-0x2c],EDI
    MOV dword ptr [EBP-0x28],ESI
    MOV dword ptr [EBP-0x24],EBX
    MOV dword ptr [EBP-0x30],ECX
    MOV EDX,dword ptr [EBP+0xc]
    MOV dword ptr [EBP-0x14],EDX
    MOV EBX,ECX
    XOR EDI,EDI
    LEA ECX,[EBP-0x60]
flare_00570d6a:
    MOV dword ptr [EBP + -0x58],EDI
flare_00570d6d:
    LEA EAX,[EBP + -0x58]
flare_00570d70:
    MOV dword ptr [EBP + -0x54],0x42b40000
flare_00570d77:
    PUSH EAX
flare_00570d78:
    PUSH offset flareText009c7070
flare_00570d7d:
    PUSH ECX
flare_00570d7e:
    MOV ECX,dword ptr [EBP + -0x14]
flare_00570d81:
    CALL flareBlockPoint2
flare_00570d86:
    MOV EBX,dword ptr [EBP + -0x30]
flare_00570d89:
    FLD dword ptr [flareConstant008fcbd8]
flare_00570d8f:
    FLD dword ptr [EBP + -0x60]
flare_00570d92:
    FMUL st(0), ST(1)
flare_00570d94:
    FLD dword ptr [EBP + -0x5c]
flare_00570d97:
    FMULP ST(2), ST(0)
flare_00570d99:
    FCOM ST(1)
flare_00570d9b:
    FNSTSW AX
flare_00570d9d:
    FXCH ST(1)
flare_00570d9f:
    FSTP dword ptr [EBP + -0x18]
flare_00570da2:
    SAHF
flare_00570da3:
    JNC flare_00570dad
flare_00570da5:
    FLD dword ptr [EBP + -0x18]
flare_00570da8:
    FXCH ST(1)
flare_00570daa:
    FSTP dword ptr [EBP + -0x18]
flare_00570dad:
    FCOM dword ptr [flareConstant008fcbd0]
flare_00570db3:
    FNSTSW AX
flare_00570db5:
    SAHF
flare_00570db6:
    JA flare_00570dc3
flare_00570db8:
    FSTP ST(0)
flare_00570dba:
    MOV dword ptr [EBX + 0x40],0x3f800000
flare_00570dc1:
    JMP flare_00570de6
flare_00570dc3:
    FCOM dword ptr [flareConstant008fcbdc]
flare_00570dc9:
    FNSTSW AX
flare_00570dcb:
    SAHF
flare_00570dcc:
    JC flare_00570dd9
flare_00570dce:
    FSTP ST(0)
flare_00570dd0:
    MOV dword ptr [EBX + 0x40],0xbf800000
flare_00570dd7:
    JMP flare_00570de6
flare_00570dd9:
    PUSH EDI
flare_00570dda:
    FSTP dword ptr [ESP]
flare_00570ddd:
    CALL flareCosine
flare_00570de2:
    POP ECX
flare_00570de3:
    FSTP dword ptr [EBX + 0x40]
flare_00570de6:
    FLD dword ptr [EBP + -0x18]
flare_00570de9:
    FCOMP dword ptr [flareConstant008fcbd0]
flare_00570def:
    FNSTSW AX
flare_00570df1:
    SAHF
flare_00570df2:
    JA flare_00570dfd
flare_00570df4:
    MOV dword ptr [EBX + 0x44],0x3f800000
flare_00570dfb:
    JMP flare_00570e24
flare_00570dfd:
    FLD dword ptr [EBP + -0x18]
flare_00570e00:
    FCOMP dword ptr [flareConstant008fcbdc]
flare_00570e06:
    FNSTSW AX
flare_00570e08:
    SAHF
flare_00570e09:
    JC flare_00570e14
flare_00570e0b:
    MOV dword ptr [EBX + 0x44],0xbf800000
flare_00570e12:
    JMP flare_00570e24
flare_00570e14:
    PUSH EDI
flare_00570e15:
    FLD dword ptr [EBP + -0x18]
flare_00570e18:
    FSTP dword ptr [ESP]
flare_00570e1b:
    CALL flareCosine
flare_00570e20:
    POP ECX
flare_00570e21:
    FSTP dword ptr [EBX + 0x44]
flare_00570e24:
    PUSH 0x3dcccccd
flare_00570e29:
    MOV ECX,dword ptr [EBP + -0x14]
flare_00570e2c:
    PUSH offset flareText009c3d88
flare_00570e31:
    CALL flareBlockReal
flare_00570e36:
    MOV EDX,dword ptr [EBP + -0x30]
flare_00570e39:
    FLD dword ptr [flareConstant008fcbe8]
flare_00570e3f:
    FMULP ST(1), ST(0)
flare_00570e41:
    FCOM dword ptr [flareConstant008fcbd0]
flare_00570e47:
    FNSTSW AX
flare_00570e49:
    SAHF
flare_00570e4a:
    JA flare_00570e5d
flare_00570e4c:
    FSTP ST(0)
flare_00570e4e:
    FLD dword ptr [flareConstant008fcbec]
flare_00570e54:
    MOV dword ptr [EDX + 0x48],0x3c23d70a
flare_00570e5b:
    JMP flare_00570e60
flare_00570e5d:
    FST dword ptr [EDX + 0x48]
flare_00570e60:
    ADD ESP,-0x8
flare_00570e63:
    MOV ECX,dword ptr [EBP + -0x14]
flare_00570e66:
    MOV dword ptr [ESP],offset flareText009ddaa8
flare_00570e6d:
    FMUL dword ptr [flareConstant008fcbf0]
flare_00570e73:
    FSTP dword ptr [ESP + 0x4]
flare_00570e77:
    CALL flareBlockReal
flare_00570e7c:
    MOV EDX,dword ptr [EBP + -0x30]
flare_00570e7f:
    FLD dword ptr [flareConstant008fcbe8]
flare_00570e85:
    FMULP ST(1), ST(0)
flare_00570e87:
    FCOM dword ptr [flareConstant008fcbd0]
flare_00570e8d:
    FNSTSW AX
flare_00570e8f:
    SAHF
flare_00570e90:
    JA flare_00570e9d
flare_00570e92:
    FSTP ST(0)
flare_00570e94:
    MOV dword ptr [EDX + 0x4c],0x3ba3d70a
flare_00570e9b:
    JMP flare_00570ea0
flare_00570e9d:
    FSTP dword ptr [EDX + 0x4c]
flare_00570ea0:
    PUSH 0x3f800000
flare_00570ea5:
    MOV ECX,dword ptr [EBP + -0x14]
flare_00570ea8:
    PUSH offset flareText009be510
flare_00570ead:
    CALL flareBlockReal
flare_00570eb2:
    MOV EDX,dword ptr [EBP + -0x30]
flare_00570eb5:
    FCOM dword ptr [flareConstant008fcbd0]
flare_00570ebb:
    FNSTSW AX
flare_00570ebd:
    SAHF
flare_00570ebe:
    JZ flare_005712ff
flare_00570ec4:
    FLD dword ptr [flareConstant008fcbcc]
flare_00570eca:
    FDIVRP ST(1), ST(0)
flare_00570ecc:
    FSTP dword ptr [EDX + 0x3c]
flare_00570ecf:
    MOV EAX,0xff
flare_00570ed4:
    LEA EDX,[EBP + -0x50]
flare_00570ed7:
    MOV ECX,dword ptr [EBP + -0x14]
flare_00570eda:
    MOV byte ptr [EBP + -0x34],AL
flare_00570edd:
    MOV byte ptr [EBP + -0x33],AL
flare_00570ee0:
    MOV byte ptr [EBP + -0x32],AL
flare_00570ee3:
    MOV byte ptr [EBP + -0x31],AL
flare_00570ee6:
    PUSH dword ptr [EBP + -0x34]
flare_00570ee9:
    PUSH offset flareText009c1434
flare_00570eee:
    PUSH EDX
flare_00570eef:
    CALL flareBlockColor
flare_00570ef4:
    MOV EDX,dword ptr [EBP + -0x30]
flare_00570ef7:
    MOV EAX,dword ptr [EBP + -0x50]
flare_00570efa:
    MOV ECX,dword ptr [EBP + -0x14]
flare_00570efd:
    MOV dword ptr [EDX + 0x60],EAX
flare_00570f00:
    PUSH 0x42480000
flare_00570f05:
    PUSH offset flareText009ddab0
flare_00570f0a:
    CALL flareBlockReal
flare_00570f0f:
    MOV EDX,dword ptr [EBP + -0x30]
flare_00570f12:
    FCOM dword ptr [flareConstant008fcbd0]
flare_00570f18:
    FNSTSW AX
flare_00570f1a:
    SAHF
flare_00570f1b:
    JA flare_00570f28
flare_00570f1d:
    FSTP ST(0)
flare_00570f1f:
    MOV dword ptr [EDX + 0x5c],0x3f800000
flare_00570f26:
    JMP flare_00570f2b
flare_00570f28:
    FSTP dword ptr [EDX + 0x5c]
flare_00570f2b:
    PUSH 0x42c80000
flare_00570f30:
    MOV ECX,dword ptr [EBP + -0x14]
flare_00570f33:
    PUSH offset flareText009c7098
flare_00570f38:
    CALL flareBlockReal
flare_00570f3d:
    MOV EDX,dword ptr [EBP + -0x30]
flare_00570f40:
    FLD ST(0)
flare_00570f42:
    FXCH ST(1)
flare_00570f44:
    FCOM dword ptr [flareConstant008fcbd0]
flare_00570f4a:
    FNSTSW AX
flare_00570f4c:
    SAHF
flare_00570f4d:
    JA flare_00570f61
flare_00570f4f:
    FSTP ST(0)
flare_00570f51:
    FSTP ST(0)
flare_00570f53:
    FLD dword ptr [flareConstant008fcbcc]
flare_00570f59:
    FLD dword ptr [flareConstant008fcbcc]
flare_00570f5f:
    FXCH ST(1)
flare_00570f61:
    FLD dword ptr [EDX + 0x5c]
flare_00570f64:
    FCOM ST(1)
flare_00570f66:
    FNSTSW AX
flare_00570f68:
    SAHF
flare_00570f69:
    JC flare_00570f7c
flare_00570f6b:
    FSTP ST(1)
flare_00570f6d:
    FSTP ST(1)
flare_00570f6f:
    FLD dword ptr [flareConstant008fcbcc]
flare_00570f75:
    FADDP ST(1), ST(0)
flare_00570f77:
    FST dword ptr [EDX + 0x54]
flare_00570f7a:
    JMP flare_00570f83
flare_00570f7c:
    FSTP ST(0)
flare_00570f7e:
    FXCH ST(1)
flare_00570f80:
    FSTP dword ptr [EDX + 0x54]
flare_00570f83:
    FMUL st(0), ST(0)
flare_00570f85:
    MOV ECX,dword ptr [EBP + -0x14]
flare_00570f88:
    FSTP dword ptr [EDX + 0x58]
flare_00570f8b:
    PUSH dword ptr [EDX + 0x48]
flare_00570f8e:
    PUSH offset flareText009c70a0
flare_00570f93:
    CALL flareBlockReal
flare_00570f98:
    MOV EAX,dword ptr [EBP + -0x30]
flare_00570f9b:
    MOV ECX,dword ptr [EBP + -0x14]
flare_00570f9e:
    FSTP dword ptr [EAX + 0x50]
    MOV EDI,dword ptr [EBP-0x2c]
    MOV ESI,dword ptr [EBP-0x28]
    MOV EBX,dword ptr [EBP-0x24]
    MOV ESP,EBP
    POP EBP
    RET 0x8
flare_005712ff:
    FSTP dword ptr [EDX + 0x3c]
flare_00571302:
    JMP flare_00570ecf
