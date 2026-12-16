//Native 00473d80; complete source from output/garage_physical_activation_dependencies, no execution.
control_00473d80:
    PUSH EDI
control_00473d81:
    PUSH ESI
control_00473d82:
    PUSH EBP
control_00473d83:
    PUSH EBX
control_00473d84:
    SUB ESP,0x28
control_00473d87:
    MOV dword ptr [ESP + 0x4],ECX
control_00473d8b:
    MOV EBX,dword ptr [ECX + 0x28c]
control_00473d91:
    MOV EDX,dword ptr [ECX + 0x290]
control_00473d97:
    MOV EAX,dword ptr [ECX + 0x294]
control_00473d9d:
    MOV EDI,dword ptr [ECX + 0x298]
control_00473da3:
    MOV ESI,dword ptr [ECX + 0x29c]
control_00473da9:
    MOV ECX,dword ptr [ECX + 0x2a0]
control_00473daf:
    CMP EBX,EDI
control_00473db1:
    JNZ control_00473f23
control_00473db7:
    CMP EDX,ESI
control_00473db9:
    JNZ control_00473f23
control_00473dbf:
    CMP EAX,ECX
control_00473dc1:
    JNZ control_00473f23
control_00473dc7:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal0093123c]
    MOV EBP,dword ptr [EDX]
    POP EDX
control_00473dcd:
    DEC EBP
control_00473dce:
    MOV EDI,EBP
control_00473dd0:
    NOT EDI
control_00473dd2:
    MOV ECX,EBX
control_00473dd4:
    AND ECX,EDI
control_00473dd6:
    MOV dword ptr [ESP + 0x8],ECX
control_00473dda:
    MOV ESI,EDX
control_00473ddc:
    AND ESI,EDI
control_00473dde:
    MOV dword ptr [ESP],ESI
control_00473de1:
    AND EDI,EAX
control_00473de3:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal0093122c]
    MOV ESI,dword ptr [EDX]
    POP EDX
control_00473de9:
    MOV dword ptr [ESP + 0xc],EDI
control_00473ded:
    XOR EDI,EDI
control_00473def:
    TEST ESI,ESI
control_00473df1:
    JLE control_00473e51
control_00473df3:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931230]
    MOV ECX,dword ptr [EDX]
    POP EDX
control_00473df9:
    MOV dword ptr [ESP + 0x24],EBP
control_00473dfd:
    MOV dword ptr [ESP + 0x14],EDX
control_00473e01:
    MOV EDX,dword ptr [ESP + 0xc]
control_00473e05:
    MOV EBP,dword ptr [ESP + 0x8]
control_00473e09:
    MOV dword ptr [ESP + 0x1c],EBX
control_00473e0d:
    MOV EBX,dword ptr [ESP]
control_00473e10:
    MOV dword ptr [ESP + 0x10],EAX
control_00473e14:
    MOV EAX,dword ptr [ECX + EDI*0x4]
control_00473e17:
    TEST EAX,EAX
control_00473e19:
    JZ control_00473e3c
control_00473e1b:
    CMP EBP,dword ptr [EAX + 0x20]
control_00473e1e:
    JNZ control_00473e3c
control_00473e20:
    CMP EBX,dword ptr [EAX + 0x24]
control_00473e23:
    JNZ control_00473e3c
control_00473e25:
    CMP EDX,dword ptr [EAX + 0x28]
control_00473e28:
    JNZ control_00473e3c
control_00473e2a:
    MOV EBP,dword ptr [ESP + 0x24]
control_00473e2e:
    MOV EDX,dword ptr [ESP + 0x14]
control_00473e32:
    MOV EBX,dword ptr [ESP + 0x1c]
control_00473e36:
    MOV EAX,dword ptr [ESP + 0x10]
control_00473e3a:
    JMP control_00473e51
control_00473e3c:
    INC EDI
control_00473e3d:
    CMP EDI,ESI
control_00473e3f:
    JL control_00473e14
control_00473e41:
    MOV EBP,dword ptr [ESP + 0x24]
control_00473e45:
    MOV EDX,dword ptr [ESP + 0x14]
control_00473e49:
    MOV EBX,dword ptr [ESP + 0x1c]
control_00473e4d:
    MOV EAX,dword ptr [ESP + 0x10]
control_00473e51:
    CMP EDI,ESI
control_00473e53:
    JL control_00473e5c
control_00473e55:
    XOR EBX,EBX
control_00473e57:
    JMP control_00473ee2
control_00473e5c:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931230]
    MOV ESI,dword ptr [EDX]
    POP EDX
control_00473e62:
    MOV EDI,dword ptr [ESI + EDI*0x4]
control_00473e65:
    AND EBX,EBP
control_00473e67:
    MOV dword ptr [ESP],EDI
control_00473e6a:
    AND EDX,EBP
control_00473e6c:
    AND EBP,EAX
control_00473e6e:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931238]
    MOV ECX,dword ptr [EDX]
    POP EDX
control_00473e74:
    MOV EAX,0x1
control_00473e79:
    SHL EAX,CL
control_00473e7b:
    SAR EAX,0x1
control_00473e7d:
    CMP EAX,0x1
control_00473e80:
    JZ control_004740fc
control_00473e86:
    TEST EAX,EBX
control_00473e88:
    JZ control_00473e91
control_00473e8a:
    MOV EDI,0x1
control_00473e8f:
    JMP control_00473e93
control_00473e91:
    XOR EDI,EDI
control_00473e93:
    TEST EDX,EAX
control_00473e95:
    JZ control_00473e9e
control_00473e97:
    MOV ESI,0x1
control_00473e9c:
    JMP control_00473ea0
control_00473e9e:
    XOR ESI,ESI
control_00473ea0:
    TEST EBP,EAX
control_00473ea2:
    JZ control_00473eaf
control_00473ea4:
    MOV ECX,0x1
control_00473ea9:
    MOV dword ptr [ESP + 0xc],ECX
control_00473ead:
    JMP control_00473eb5
control_00473eaf:
    XOR ECX,ECX
control_00473eb1:
    MOV dword ptr [ESP + 0xc],ECX
control_00473eb5:
    ADD EDI,EDI
control_00473eb7:
    ADD EDI,EDI
control_00473eb9:
    MOV ECX,dword ptr [ESP]
control_00473ebc:
    ADD ECX,EDI
control_00473ebe:
    ADD ESI,ESI
control_00473ec0:
    ADD ESI,ESI
control_00473ec2:
    ADD ESI,ESI
control_00473ec4:
    ADD ECX,ESI
control_00473ec6:
    MOV ESI,dword ptr [ESP + 0xc]
control_00473eca:
    ADD ESI,ESI
control_00473ecc:
    MOV ECX,dword ptr [ECX + ESI*0x8]
control_00473ecf:
    TEST ECX,ECX
control_00473ed1:
    JZ control_004740f5
control_00473ed7:
    PUSH EAX
control_00473ed8:
    PUSH EBP
control_00473ed9:
    PUSH EDX
control_00473eda:
    PUSH EBX
control_00473edb:
    CALL physicalSpatialLeaf
control_00473ee0:
    MOV EBX,EAX
control_00473ee2:
    TEST EBX,EBX
control_00473ee4:
    JZ control_004740b6
control_00473eea:
    MOV EDI,dword ptr [EBX + 0x4]
control_00473eed:
    LEA ESI,[EDI + -0x1]
control_00473ef0:
    MOV EBP,ESI
control_00473ef2:
    TEST ESI,ESI
control_00473ef4:
    JL control_004740b6
control_00473efa:
    MOV ECX,dword ptr [EBX + 0x8]
control_00473efd:
    LEA EDX,[EBP + EBP*0x1]
control_00473f01:
    ADD EDX,EDX
control_00473f03:
    MOV dword ptr [ESP],EBX
control_00473f06:
    MOV EBX,dword ptr [ESP + 0x4]
control_00473f0a:
    LEA EAX,[EDX + ECX*0x1]
control_00473f0d:
    CMP EBX,dword ptr [ECX + EBP*0x4]
control_00473f10:
    JZ control_004740be
control_00473f16:
    ADD EDX,-0x4
control_00473f19:
    DEC EBP
control_00473f1a:
    TEST EBP,EBP
control_00473f1c:
    JGE control_00473f0a
control_00473f1e:
    JMP control_004740b6
control_00473f23:
    CMP EBX,EDI
control_00473f25:
    JG control_004740b6
control_00473f2b:
    MOV EBP,EDX
control_00473f2d:
    CMP EDX,ESI
control_00473f2f:
    JG control_004740ad
control_00473f35:
    MOV dword ptr [ESP + 0x14],EDX
control_00473f39:
    MOV dword ptr [ESP + 0x1c],EBX
control_00473f3d:
    MOV dword ptr [ESP + 0x8],EDI
control_00473f41:
    MOV EDX,EAX
control_00473f43:
    CMP EAX,ECX
control_00473f45:
    JG control_00474098
control_00473f4b:
    MOV dword ptr [ESP + 0x24],EDX
control_00473f4f:
    MOV dword ptr [ESP + 0x18],EBP
control_00473f53:
    MOV dword ptr [ESP + 0x20],ECX
control_00473f57:
    MOV dword ptr [ESP],ESI
control_00473f5a:
    MOV dword ptr [ESP + 0x10],EAX
control_00473f5e:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal0093123c]
    MOV ECX,dword ptr [EDX]
    POP EDX
control_00473f64:
    DEC ECX
control_00473f65:
    MOV EDX,dword ptr [ESP + 0x1c]
control_00473f69:
    MOV dword ptr [ESP + 0xc],ECX
control_00473f6d:
    NOT ECX
control_00473f6f:
    AND EDX,ECX
control_00473f71:
    MOV ESI,dword ptr [ESP + 0x18]
control_00473f75:
    AND ESI,ECX
control_00473f77:
    XOR EAX,EAX
control_00473f79:
    AND ECX,dword ptr [ESP + 0x24]
control_00473f7d:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal0093122c]
    MOV EBP,dword ptr [EDX]
    POP EDX
control_00473f83:
    TEST EBP,EBP
control_00473f85:
    JLE control_00473fa8
control_00473f87:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931230]
    MOV EBX,dword ptr [EDX]
    POP EDX
control_00473f8d:
    MOV EDI,dword ptr [EBX + EAX*0x4]
control_00473f90:
    TEST EDI,EDI
control_00473f92:
    JZ control_00473fa3
control_00473f94:
    CMP EDX,dword ptr [EDI + 0x20]
control_00473f97:
    JNZ control_00473fa3
control_00473f99:
    CMP ESI,dword ptr [EDI + 0x24]
control_00473f9c:
    JNZ control_00473fa3
control_00473f9e:
    CMP ECX,dword ptr [EDI + 0x28]
control_00473fa1:
    JZ control_00473fa8
control_00473fa3:
    INC EAX
control_00473fa4:
    CMP EAX,EBP
control_00473fa6:
    JL control_00473f8d
control_00473fa8:
    CMP EAX,EBP
control_00473faa:
    JL control_00473fb3
control_00473fac:
    XOR EBX,EBX
control_00473fae:
    JMP control_00474041
control_00473fb3:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931230]
    MOV EDI,dword ptr [EDX]
    POP EDX
control_00473fb9:
    MOV EDI,dword ptr [EDI + EAX*0x4]
control_00473fbc:
    MOV ESI,dword ptr [ESP + 0x1c]
control_00473fc0:
    MOV EAX,dword ptr [ESP + 0xc]
control_00473fc4:
    AND ESI,EAX
control_00473fc6:
    MOV EBP,dword ptr [ESP + 0x18]
control_00473fca:
    AND EBP,EAX
control_00473fcc:
    AND EAX,dword ptr [ESP + 0x24]
control_00473fd0:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931238]
    MOV ECX,dword ptr [EDX]
    POP EDX
control_00473fd6:
    MOV EBX,0x1
control_00473fdb:
    MOV dword ptr [ESP + 0xc],EAX
control_00473fdf:
    SHL EBX,CL
control_00473fe1:
    SAR EBX,0x1
control_00473fe3:
    CMP EBX,0x1
control_00473fe6:
    JZ control_00474161
control_00473fec:
    TEST EBX,ESI
control_00473fee:
    JZ control_00473ff7
control_00473ff0:
    MOV EAX,0x1
control_00473ff5:
    JMP control_00473ff9
control_00473ff7:
    XOR EAX,EAX
control_00473ff9:
    TEST EBP,EBX
control_00473ffb:
    JZ control_00474004
control_00473ffd:
    MOV EDX,0x1
control_00474002:
    JMP control_00474006
control_00474004:
    XOR EDX,EDX
control_00474006:
    MOV ECX,dword ptr [ESP + 0xc]
control_0047400a:
    TEST ECX,EBX
control_0047400c:
    JZ control_00474015
control_0047400e:
    MOV ECX,0x1
control_00474013:
    JMP control_00474017
control_00474015:
    XOR ECX,ECX
control_00474017:
    ADD EAX,EAX
control_00474019:
    ADD EAX,EAX
control_0047401b:
    ADD EDI,EAX
control_0047401d:
    ADD EDX,EDX
control_0047401f:
    ADD EDX,EDX
control_00474021:
    ADD EDX,EDX
control_00474023:
    ADD EDI,EDX
control_00474025:
    ADD ECX,ECX
control_00474027:
    MOV ECX,dword ptr [EDI + ECX*0x8]
control_0047402a:
    TEST ECX,ECX
control_0047402c:
    JZ control_0047415a
control_00474032:
    PUSH EBX
control_00474033:
    MOV EAX,dword ptr [ESP + 0x10]
control_00474037:
    PUSH EAX
control_00474038:
    PUSH EBP
control_00474039:
    PUSH ESI
control_0047403a:
    CALL physicalSpatialLeaf
control_0047403f:
    MOV EBX,EAX
control_00474041:
    TEST EBX,EBX
control_00474043:
    JZ control_00474076
control_00474045:
    MOV EDI,dword ptr [EBX + 0x4]
control_00474048:
    LEA ESI,[EDI + -0x1]
control_0047404b:
    MOV EBP,ESI
control_0047404d:
    TEST ESI,ESI
control_0047404f:
    JL control_00474076
control_00474051:
    MOV ECX,dword ptr [EBX + 0x8]
control_00474054:
    LEA EDX,[EBP + EBP*0x1]
control_00474058:
    ADD EDX,EDX
control_0047405a:
    MOV dword ptr [ESP + 0xc],EBX
control_0047405e:
    MOV EBX,dword ptr [ESP + 0x4]
control_00474062:
    LEA EAX,[EDX + ECX*0x1]
control_00474065:
    CMP EBX,dword ptr [ECX + EBP*0x4]
control_00474068:
    JZ control_00474125
control_0047406e:
    ADD EDX,-0x4
control_00474071:
    DEC EBP
control_00474072:
    TEST EBP,EBP
control_00474074:
    JGE control_00474062
control_00474076:
    MOV EAX,dword ptr [ESP + 0x24]
control_0047407a:
    INC EAX
control_0047407b:
    MOV EDX,dword ptr [ESP + 0x20]
control_0047407f:
    MOV dword ptr [ESP + 0x24],EAX
control_00474083:
    CMP EAX,EDX
control_00474085:
    JLE control_00473f5e
control_0047408b:
    MOV EBP,dword ptr [ESP + 0x18]
control_0047408f:
    MOV ECX,EDX
control_00474091:
    MOV ESI,dword ptr [ESP]
control_00474094:
    MOV EAX,dword ptr [ESP + 0x10]
control_00474098:
    INC EBP
control_00474099:
    CMP EBP,ESI
control_0047409b:
    JLE control_00473f41
control_004740a1:
    MOV EDX,dword ptr [ESP + 0x14]
control_004740a5:
    MOV EBX,dword ptr [ESP + 0x1c]
control_004740a9:
    MOV EDI,dword ptr [ESP + 0x8]
control_004740ad:
    INC EBX
control_004740ae:
    CMP EBX,EDI
control_004740b0:
    JLE control_00473f2b
control_004740b6:
    ADD ESP,0x28
control_004740b9:
    POP EBX
control_004740ba:
    POP EBP
control_004740bb:
    POP ESI
control_004740bc:
    POP EDI
control_004740bd:
    RET
control_004740be:
    MOV EBX,dword ptr [ESP]
control_004740c1:
    MOV EDX,EDI
control_004740c3:
    SUB EDX,EBP
control_004740c5:
    DEC EDX
control_004740c6:
    TEST EDX,EDX
control_004740c8:
    JLE control_004740ea
control_004740ca:
    LEA EDX,[EAX + 0x4]
control_004740cd:
    NEG EBP
control_004740cf:
    ADD EBP,EBP
control_004740d1:
    ADD EBP,EBP
control_004740d3:
    ADD EDI,EDI
control_004740d5:
    ADD EDI,EDI
control_004740d7:
    LEA EBP,[EBP + EDI*0x1 + -0x4]
control_004740db:
    PUSH EBP
control_004740dc:
    PUSH EDX
control_004740dd:
    PUSH EAX
control_004740de:
    CALL physicalCopyBytes
control_004740e3:
    ADD ESP,0xc
control_004740e6:
    MOV ESI,dword ptr [EBX + 0x4]
control_004740e9:
    DEC ESI
control_004740ea:
    MOV dword ptr [EBX + 0x4],ESI
control_004740ed:
    ADD ESP,0x28
control_004740f0:
    POP EBX
control_004740f1:
    POP EBP
control_004740f2:
    POP ESI
control_004740f3:
    POP EDI
control_004740f4:
    RET
control_004740f5:
    XOR EBX,EBX
control_004740f7:
    JMP control_00473ee2
control_004740fc:
    AND EBX,0x1
control_004740ff:
    ADD EBX,EBX
control_00474101:
    ADD EBX,EBX
control_00474103:
    MOV EAX,EDI
control_00474105:
    ADD EAX,EBX
control_00474107:
    AND EDX,0x1
control_0047410a:
    ADD EDX,EDX
control_0047410c:
    ADD EDX,EDX
control_0047410e:
    ADD EDX,EDX
control_00474110:
    AND EBP,0x1
control_00474113:
    ADD EBP,EBP
control_00474115:
    ADD EBP,EBP
control_00474117:
    ADD EBP,EBP
control_00474119:
    ADD EBP,EBP
control_0047411b:
    ADD EDX,EBP
control_0047411d:
    MOV EBX,dword ptr [EDX + EAX*0x1]
control_00474120:
    JMP control_00473ee2
control_00474125:
    MOV EBX,dword ptr [ESP + 0xc]
control_00474129:
    MOV EDX,EDI
control_0047412b:
    SUB EDX,EBP
control_0047412d:
    DEC EDX
control_0047412e:
    TEST EDX,EDX
control_00474130:
    JLE control_00474152
control_00474132:
    LEA EDX,[EAX + 0x4]
control_00474135:
    NEG EBP
control_00474137:
    ADD EBP,EBP
control_00474139:
    ADD EBP,EBP
control_0047413b:
    ADD EDI,EDI
control_0047413d:
    ADD EDI,EDI
control_0047413f:
    LEA EBP,[EBP + EDI*0x1 + -0x4]
control_00474143:
    PUSH EBP
control_00474144:
    PUSH EDX
control_00474145:
    PUSH EAX
control_00474146:
    CALL physicalCopyBytes
control_0047414b:
    ADD ESP,0xc
control_0047414e:
    MOV ESI,dword ptr [EBX + 0x4]
control_00474151:
    DEC ESI
control_00474152:
    MOV dword ptr [EBX + 0x4],ESI
control_00474155:
    JMP control_00474076
control_0047415a:
    XOR EBX,EBX
control_0047415c:
    JMP control_00474041
control_00474161:
    AND ESI,0x1
control_00474164:
    ADD ESI,ESI
control_00474166:
    ADD ESI,ESI
control_00474168:
    ADD EDI,ESI
control_0047416a:
    AND EBP,0x1
control_0047416d:
    ADD EBP,EBP
control_0047416f:
    ADD EBP,EBP
control_00474171:
    ADD EBP,EBP
control_00474173:
    AND EAX,0x1
control_00474176:
    ADD EAX,EAX
control_00474178:
    ADD EAX,EAX
control_0047417a:
    ADD EAX,EAX
control_0047417c:
    ADD EAX,EAX
control_0047417e:
    ADD EBP,EAX
control_00474180:
    MOV EBX,dword ptr [EBP + EDI*0x1]
control_00474184:
    JMP control_00474041
