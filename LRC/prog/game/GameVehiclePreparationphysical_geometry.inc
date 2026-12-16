// Native physical_geometry, source-only transcription from output/garage_preparation_physical_configuration.
native_0056be77:
    XOR EAX,EAX
native_0056be79:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056be7c:
    LEA EDX,[ECX + 0x1ec]
native_0056be82:
    MOV dword ptr [EBP + -0x4c],EAX
native_0056be85:
    CMP dword ptr [ECX + 0x1f0],0x0
native_0056be8c:
    MOV dword ptr [EBP + -0x64],EDX
native_0056be8f:
    JLE native_0056bf68
native_0056be95:
    MOV EDX,dword ptr [EBP + -0x4c]
native_0056be98:
    LEA EAX,[EDX + EDX*0x1]
native_0056be9b:
    ADD EAX,EAX
native_0056be9d:
    SUB EAX,EDX
native_0056be9f:
    LEA ECX,[EDX + EAX*0x4]
native_0056bea2:
    LEA ESI,[EDX + ECX*0x4]
native_0056bea5:
    MOV dword ptr [EBP + -0x54],ESI
native_0056bea8:
    LEA EAX,[ESI + ESI*0x1]
native_0056beab:
    ADD EAX,EAX
native_0056bead:
    ADD EAX,EAX
native_0056beaf:
    MOV EDX,dword ptr [EBP + -0x44]
native_0056beb2:
    MOV EDI,dword ptr [EDX + 0x1f4]
native_0056beb8:
    MOV dword ptr [EBP + -0x50],EDI
native_0056bebb:
    ADD EAX,EDI
native_0056bebd:
    CMP dword ptr [EDX + 0x230],0x0
native_0056bec4:
    MOV dword ptr [EBP + -0x48],EAX
native_0056bec7:
    JZ native_0056befb
native_0056bec9:
    MOV ECX,EAX
native_0056becb:
    CALL geometrySegmentName
native_0056bed0:
    PUSH EAX
native_0056bed1:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056bed4:
    MOV ECX,dword ptr [EAX + 0x230]
native_0056beda:
    CALL geometryFindActorSceneNode
native_0056bedf:
    MOV EDX,EDI
native_0056bee1:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056bee4:
    MOV dword ptr [EDX + ESI*0x8 + 0x1a4],EAX
native_0056beeb:
    CALL VehicleSelectedSegment
native_0056bef0:
    MOV EDX,dword ptr [EBP + -0x48]
native_0056bef3:
    CMP EDX,EAX
native_0056bef5:
    JZ native_0056e607
native_0056befb:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056befe:
    MOV EDX,dword ptr [ECX]
native_0056bf00:
    MOV EAX,dword ptr [EBP + -0x4c]
native_0056bf03:
    PUSH EAX
native_0056bf04:
    CALL dword ptr [EDX + 0xb0]
native_0056bf0a:
    MOV dword ptr [EBP + -0x48],EAX
native_0056bf0d:
    XOR ECX,ECX
native_0056bf0f:
    MOV EAX,EDI
native_0056bf11:
    MOV EDX,ESI
native_0056bf13:
    MOV EDX,dword ptr [EAX + EDX*0x8 + 0x9c]
native_0056bf1a:
    TEST EDX,EDX
native_0056bf1c:
    JLE native_0056bf52
native_0056bf1e:
    LEA ESI,[ECX + ECX*0x1]
native_0056bf21:
    ADD ESI,ESI
native_0056bf23:
    LEA EAX,[ESI + ESI*0x1]
native_0056bf26:
    ADD EAX,ESI
native_0056bf28:
    MOV EDI,dword ptr [EBP + -0x50]
native_0056bf2b:
    MOV ESI,dword ptr [EBP + -0x54]
native_0056bf2e:
    MOV ESI,dword ptr [EDI + ESI*0x8 + 0xa0]
native_0056bf35:
    CMP dword ptr [EAX + ESI*0x1],-0x1
native_0056bf39:
    JNZ native_0056bf4d
native_0056bf3b:
    MOV EDX,dword ptr [EBP + -0x48]
native_0056bf3e:
    MOV dword ptr [EAX + ESI*0x1],EDX
native_0056bf41:
    MOV EAX,EDI
native_0056bf43:
    MOV ESI,dword ptr [EBP + -0x54]
native_0056bf46:
    MOV EDX,dword ptr [EAX + ESI*0x8 + 0x9c]
native_0056bf4d:
    INC ECX
native_0056bf4e:
    CMP ECX,EDX
native_0056bf50:
    JL native_0056bf1e
native_0056bf52:
    MOV EAX,dword ptr [EBP + -0x4c]
native_0056bf55:
    INC EAX
native_0056bf56:
    MOV EDX,dword ptr [EBP + -0x44]
native_0056bf59:
    MOV dword ptr [EBP + -0x4c],EAX
native_0056bf5c:
    CMP EAX,dword ptr [EDX + 0x1f0]
native_0056bf62:
    JL native_0056be95
native_0056bf68:
    FLD dword ptr [preparationConstant008fcb64]
native_0056bf6e:
    XOR EDX,EDX
native_0056bf70:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056bf73:
    FLD dword ptr [preparationConstant008fcb64]
native_0056bf79:
    CMP dword ptr [EAX + 0x1c0],0x0
native_0056bf80:
    MOV dword ptr [EAX + 0x220],EDX
native_0056bf86:
    MOV EDX,0x0
native_0056bf8b:
    JLE native_0056c00a
native_0056bf8d:
    LEA EAX,[EDX + EDX*0x1]
native_0056bf90:
    ADD EAX,EAX
native_0056bf92:
    ADD EAX,EAX
native_0056bf94:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056bf97:
    MOV ESI,dword ptr [ECX + 0x1c4]
native_0056bf9d:
    MOV EDI,dword ptr [ECX + 0x1c4]
native_0056bfa3:
    FADD dword ptr [ESI + EAX*0x8 + 0x38]
native_0056bfa7:
    INC EDX
native_0056bfa8:
    FSTP dword ptr [ECX + 0x220]
native_0056bfae:
    MOV ESI,dword ptr [EDI + EAX*0x8 + 0x20]
native_0056bfb2:
    MOV dword ptr [EDI + EAX*0x8 + 0x20],ESI
native_0056bfb6:
    MOV EDI,dword ptr [ECX + 0x1c4]
native_0056bfbc:
    MOV dword ptr [EDI + EAX*0x8 + 0x2c],ESI
native_0056bfc0:
    MOV ESI,dword ptr [ECX + 0x1c4]
native_0056bfc6:
    MOV EDI,dword ptr [ESI + EAX*0x8 + 0x24]
native_0056bfca:
    MOV dword ptr [ESI + EAX*0x8 + 0x24],EDI
native_0056bfce:
    MOV ESI,dword ptr [ECX + 0x1c4]
native_0056bfd4:
    MOV dword ptr [ESI + EAX*0x8 + 0x30],EDI
native_0056bfd8:
    MOV EDI,dword ptr [ECX + 0x1c4]
native_0056bfde:
    MOV ESI,dword ptr [EDI + EAX*0x8 + 0x28]
native_0056bfe2:
    MOV dword ptr [EDI + EAX*0x8 + 0x28],ESI
native_0056bfe6:
    MOV EDI,dword ptr [ECX + 0x1c4]
native_0056bfec:
    MOV dword ptr [EDI + EAX*0x8 + 0x34],ESI
native_0056bff0:
    CMP EDX,dword ptr [ECX + 0x1c0]
native_0056bff6:
    JGE native_0056c002
native_0056bff8:
    MOV EAX,ECX
native_0056bffa:
    FLD dword ptr [EAX + 0x220]
native_0056c000:
    JMP native_0056bf8d
native_0056c002:
    MOV EAX,ECX
native_0056c004:
    FLD dword ptr [EAX + 0x220]
native_0056c00a:
    FCOM ST(1)
native_0056c00c:
    FXCH ST(1)
native_0056c00e:
    FSTP ST(0)
native_0056c010:
    FNSTSW AX
native_0056c012:
    SAHF
native_0056c013:
    JZ native_0056e5f5
native_0056c019:
    FDIVR dword ptr [preparationConstant008fcb68]
native_0056c01f:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056c022:
    FSTP dword ptr [EAX + 0x224]
native_0056c028:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056c02b:
    CALL VehicleSelectedSegment
native_0056c030:
    TEST EAX,EAX
native_0056c032:
    JZ native_0056e5c0
native_0056c038:
    MOV EDX,dword ptr [EBP + -0x44]
native_0056c03b:
    MOV EAX,dword ptr [EDX + 0x1f0]
native_0056c041:
    MOV EDX,dword ptr [EDX + 0x22c]
native_0056c047:
    TEST EDX,EDX
native_0056c049:
    JL native_0056c078
native_0056c04b:
    CMP EDX,EAX
native_0056c04d:
    JGE native_0056c078
native_0056c04f:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056c052:
    FLD dword ptr [ECX + 0x114]
native_0056c058:
    FMUL dword ptr [preparationConstant008fcb6c]
native_0056c05e:
    FSTP dword ptr [EBP + -0x68]
native_0056c061:
    CALL VehicleSelectedSegment
native_0056c066:
    FLD dword ptr [EBP + -0x68]
native_0056c069:
    FSTP dword ptr [EAX + 0x19c]
native_0056c06f:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056c072:
    MOV EAX,dword ptr [EAX + 0x1f0]
native_0056c078:
    XOR EDI,EDI
native_0056c07a:
    TEST EAX,EAX
native_0056c07c:
    JLE native_0056c0b0
native_0056c07e:
    LEA ESI,[EDI + EDI*0x1]
native_0056c081:
    ADD ESI,ESI
native_0056c083:
    SUB ESI,EDI
native_0056c085:
    LEA EDX,[EDI + ESI*0x4]
native_0056c088:
    LEA ESI,[EDI + EDX*0x4]
native_0056c08b:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056c08e:
    MOV ECX,dword ptr [ECX + 0x1f4]
native_0056c094:
    MOV EDX,dword ptr [ECX + ESI*0x8 + 0x9c]
native_0056c09b:
    CMP EDX,dword ptr [ECX + ESI*0x8 + 0x8c]
native_0056c0a2:
    MOV dword ptr [EBP + -0x48],ECX
native_0056c0a5:
    JNZ native_0056e585
native_0056c0ab:
    INC EDI
native_0056c0ac:
    CMP EDI,EAX
native_0056c0ae:
    JL native_0056c07e
native_0056c0b0:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056c0b3:
    MOV ESI,dword ptr [EAX + 0x1c0]
native_0056c0b9:
    CMP ESI,dword ptr [EAX + 0x4c]
native_0056c0bc:
    JG native_0056c0c3
native_0056c0be:
    MOV dword ptr [EAX + 0x50],ESI
native_0056c0c1:
    JMP native_0056c105
native_0056c0c3:
    MOV EDX,EAX
native_0056c0c5:
    MOV ECX,dword ptr [EDX + 0x58]
native_0056c0c8:
    LEA EAX,[ESI + ESI*0x1]
native_0056c0cb:
    MOV dword ptr [EBP + -0x60],ECX
native_0056c0ce:
    ADD EAX,EAX
native_0056c0d0:
    LEA EDI,[EAX + EAX*0x1]
native_0056c0d3:
    ADD EDI,EAX
native_0056c0d5:
    MOV EAX,dword ptr [ECX]
native_0056c0d7:
    PUSH EDI
native_0056c0d8:
    PUSH dword ptr [EDX + 0x54]
native_0056c0db:
    CALL dword ptr [EAX + 0x20]
native_0056c0de:
    MOV EDI,EAX
native_0056c0e0:
    MOV ECX,dword ptr [EBP + -0x60]
native_0056c0e3:
    MOV EDX,dword ptr [ECX]
native_0056c0e5:
    PUSH EDI
native_0056c0e6:
    CALL dword ptr [EDX + 0x8]
native_0056c0e9:
    MOV EDX,EAX
native_0056c0eb:
    TEST EDI,EDI
native_0056c0ed:
    JZ native_0056c105
native_0056c0ef:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056c0f2:
    MOV EAX,0xaaaaaaab
native_0056c0f7:
    MOV dword ptr [ECX + 0x50],ESI
native_0056c0fa:
    MUL EDX
native_0056c0fc:
    SHR EDX,0x3
native_0056c0ff:
    MOV dword ptr [ECX + 0x4c],EDX
native_0056c102:
    MOV dword ptr [ECX + 0x54],EDI
native_0056c105:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056c108:
    CALL VehicleSelectedSegment
native_0056c10d:
    MOV ESI,EAX
native_0056c10f:
    LEA EDI,[EBP - 0x124]
native_0056c115:
    MOV EDX,dword ptr [EBP + -0x44]
native_0056c118:
    MOV ECX,ESI
native_0056c11a:
    PUSH dword ptr [EDX + 0x1c4]
native_0056c120:
    PUSH EDI
native_0056c121:
    CALL VehicleBodyTransform
native_0056c126:
    FLD dword ptr [EBP - 0x124]
native_0056c12c:
    FLD ST(0)
native_0056c12e:
    FLD dword ptr [ESI + 0xa8]
native_0056c134:
    FMUL ST(1), ST(0)
native_0056c136:
    FLD dword ptr [EBP - 0x118]
native_0056c13c:
    FLD ST(0)
native_0056c13e:
    FLD dword ptr [ESI + 0xac]
native_0056c144:
    FMUL ST(1), ST(0)
native_0056c146:
    FXCH ST(1)
native_0056c148:
    FADDP ST(4), ST(0)
native_0056c14a:
    FLD dword ptr [EBP - 0x10c]
native_0056c150:
    FLD ST(0)
native_0056c152:
    FLD ST(1)
native_0056c154:
    FXCH ST(1)
native_0056c156:
    FMUL dword ptr [ESI + 0xb0]
native_0056c15c:
    FADDP ST(6), ST(0)
native_0056c15e:
    FLD ST(3)
native_0056c160:
    FXCH ST(6)
native_0056c162:
    FSTP dword ptr [EBP - 0x2f0]
native_0056c168:
    FLD ST(6)
native_0056c16a:
    FMUL dword ptr [ESI + 0xb4]
native_0056c170:
    FXCH ST(6)
native_0056c172:
    FMUL dword ptr [ESI + 0xb8]
native_0056c178:
    FADDP ST(6), ST(0)
native_0056c17a:
    FLD ST(1)
native_0056c17c:
    FMUL dword ptr [ESI + 0xbc]
native_0056c182:
    FADDP ST(6), ST(0)
native_0056c184:
    FLD ST(6)
native_0056c186:
    FXCH ST(6)
native_0056c188:
    FSTP dword ptr [EBP - 0x2e4]
native_0056c18e:
    FLD ST(3)
native_0056c190:
    FXCH ST(6)
native_0056c192:
    FMUL dword ptr [ESI + 0xc0]
native_0056c198:
    FXCH ST(6)
native_0056c19a:
    FMUL dword ptr [ESI + 0xc4]
native_0056c1a0:
    FADDP ST(6), ST(0)
native_0056c1a2:
    FLD dword ptr [ESI + 0xc8]
native_0056c1a8:
    FMUL ST(1), ST(0)
native_0056c1aa:
    FXCH ST(1)
native_0056c1ac:
    FADDP ST(6), ST(0)
native_0056c1ae:
    FXCH ST(5)
native_0056c1b0:
    FSTP dword ptr [EBP - 0x2d8]
native_0056c1b6:
    FLD dword ptr [ESI + 0xcc]
native_0056c1bc:
    FMUL ST(6), ST(0)
native_0056c1be:
    FXCH ST(6)
native_0056c1c0:
    FADD dword ptr [EBP - 0x100]
native_0056c1c6:
    FXCH ST(3)
native_0056c1c8:
    FMUL dword ptr [ESI + 0xd0]
native_0056c1ce:
    FADDP ST(3), ST(0)
native_0056c1d0:
    FMUL dword ptr [ESI + 0xd4]
native_0056c1d6:
    FADDP ST(2), ST(0)
native_0056c1d8:
    FXCH ST(1)
native_0056c1da:
    FSTP dword ptr [EBP - 0x2cc]
native_0056c1e0:
    FLD dword ptr [EBP - 0x120]
native_0056c1e6:
    FLD ST(0)
native_0056c1e8:
    FMULP ST(3), ST(0)
native_0056c1ea:
    FLD dword ptr [EBP - 0x114]
native_0056c1f0:
    FLD ST(0)
native_0056c1f2:
    FMULP ST(3), ST(0)
native_0056c1f4:
    FXCH ST(2)
native_0056c1f6:
    FADDP ST(3), ST(0)
native_0056c1f8:
    FLD ST(1)
native_0056c1fa:
    FLD dword ptr [EBP - 0x108]
native_0056c200:
    FLD ST(0)
native_0056c202:
    FMUL dword ptr [ESI + 0xb0]
native_0056c208:
    FADDP ST(5), ST(0)
native_0056c20a:
    FLD ST(3)
native_0056c20c:
    FXCH ST(5)
native_0056c20e:
    FSTP dword ptr [EBP - 0x2ec]
native_0056c214:
    FLD ST(2)
native_0056c216:
    FMUL dword ptr [ESI + 0xb4]
native_0056c21c:
    FXCH ST(5)
native_0056c21e:
    FMUL dword ptr [ESI + 0xb8]
native_0056c224:
    FADDP ST(5), ST(0)
native_0056c226:
    FLD ST(0)
native_0056c228:
    FMUL dword ptr [ESI + 0xbc]
native_0056c22e:
    FADDP ST(5), ST(0)
native_0056c230:
    FLD ST(2)
native_0056c232:
    FXCH ST(5)
native_0056c234:
    FSTP dword ptr [EBP - 0x2e0]
native_0056c23a:
    FXCH ST(2)
native_0056c23c:
    FMUL st(0), ST(6)
native_0056c23e:
    FXCH ST(4)
native_0056c240:
    FMUL dword ptr [ESI + 0xc0]
native_0056c246:
    FLD dword ptr [ESI + 0xc4]
native_0056c24c:
    FMUL ST(2), ST(0)
native_0056c24e:
    FXCH ST(2)
native_0056c250:
    FADDP ST(1), ST(0)
native_0056c252:
    FLD ST(2)
native_0056c254:
    FMUL st(0), ST(6)
native_0056c256:
    FADDP ST(1), ST(0)
native_0056c258:
    FSTP dword ptr [EBP - 0x2d4]
native_0056c25e:
    FXCH ST(3)
native_0056c260:
    FADD dword ptr [EBP - 0xfc]
native_0056c266:
    FXCH ST(2)
native_0056c268:
    FMUL dword ptr [ESI + 0xd0]
native_0056c26e:
    FADDP ST(2), ST(0)
native_0056c270:
    FMUL dword ptr [ESI + 0xd4]
native_0056c276:
    FADDP ST(1), ST(0)
native_0056c278:
    FSTP dword ptr [EBP - 0x2c8]
native_0056c27e:
    FLD dword ptr [EBP - 0x11c]
native_0056c284:
    FLD dword ptr [EBP - 0x110]
native_0056c28a:
    FMUL ST(2), ST(0)
native_0056c28c:
    FLD dword ptr [ESI + 0xa8]
native_0056c292:
    FMUL st(0), ST(2)
native_0056c294:
    FLD dword ptr [ESI + 0xac]
native_0056c29a:
    FMUL st(0), ST(2)
native_0056c29c:
    FADDP ST(1), ST(0)
native_0056c29e:
    FLD dword ptr [EBP - 0x104]
native_0056c2a4:
    FMUL ST(5), ST(0)
native_0056c2a6:
    FLD dword ptr [ESI + 0xb0]
native_0056c2ac:
    FMUL st(0), ST(1)
native_0056c2ae:
    FADDP ST(2), ST(0)
native_0056c2b0:
    FXCH ST(1)
native_0056c2b2:
    FSTP dword ptr [EBP - 0x2e8]
native_0056c2b8:
    FLD dword ptr [ESI + 0xb4]
native_0056c2be:
    FMUL st(0), ST(3)
native_0056c2c0:
    FLD dword ptr [ESI + 0xb8]
native_0056c2c6:
    FMUL st(0), ST(3)
native_0056c2c8:
    FADDP ST(1), ST(0)
native_0056c2ca:
    FLD dword ptr [ESI + 0xbc]
native_0056c2d0:
    FMUL st(0), ST(2)
native_0056c2d2:
    FADDP ST(1), ST(0)
native_0056c2d4:
    FSTP dword ptr [EBP - 0x2dc]
native_0056c2da:
    FLD dword ptr [ESI + 0xc0]
native_0056c2e0:
    FMUL st(0), ST(3)
native_0056c2e2:
    FADDP ST(4), ST(0)
native_0056c2e4:
    FXCH ST(4)
native_0056c2e6:
    FADDP ST(3), ST(0)
native_0056c2e8:
    FXCH ST(2)
native_0056c2ea:
    FSTP dword ptr [EBP - 0x2d0]
native_0056c2f0:
    FMULP ST(3), ST(0)
native_0056c2f2:
    FXCH ST(2)
native_0056c2f4:
    FADD dword ptr [EBP - 0xf8]
native_0056c2fa:
    FXCH ST(2)
native_0056c2fc:
    FMUL dword ptr [ESI + 0xd0]
native_0056c302:
    FADDP ST(2), ST(0)
native_0056c304:
    FMUL dword ptr [ESI + 0xd4]
native_0056c30a:
    FADDP ST(1), ST(0)
native_0056c30c:
    FSTP dword ptr [EBP - 0x2c4]
native_0056c312:
    MOV EAX,dword ptr [EBP - 0x2f0]
native_0056c318:
    MOV EDX,dword ptr [EBP - 0x2ec]
native_0056c31e:
    MOV ECX,dword ptr [EBP - 0x2e8]
native_0056c324:
    MOV dword ptr [EBP - 0x124],EAX
native_0056c32a:
    MOV ESI,dword ptr [EBP - 0x2e4]
native_0056c330:
    MOV EDI,dword ptr [EBP - 0x2e0]
native_0056c336:
    MOV dword ptr [EBP - 0x120],EDX
native_0056c33c:
    MOV EAX,dword ptr [EBP - 0x2dc]
native_0056c342:
    MOV dword ptr [EBP - 0x11c],ECX
native_0056c348:
    MOV dword ptr [EBP - 0x118],ESI
native_0056c34e:
    MOV dword ptr [EBP - 0x114],EDI
native_0056c354:
    MOV dword ptr [EBP - 0x110],EAX
native_0056c35a:
    MOV EAX,dword ptr [EBP - 0x2d8]
native_0056c360:
    MOV dword ptr [EBP - 0x10c],EAX
native_0056c366:
    MOV EAX,dword ptr [EBP - 0x2d4]
native_0056c36c:
    MOV dword ptr [EBP - 0x108],EAX
native_0056c372:
    MOV EAX,dword ptr [EBP - 0x2d0]
native_0056c378:
    MOV dword ptr [EBP - 0x104],EAX
native_0056c37e:
    MOV EAX,dword ptr [EBP - 0x2cc]
native_0056c384:
    MOV dword ptr [EBP - 0x100],EAX
native_0056c38a:
    MOV EAX,dword ptr [EBP - 0x2c8]
native_0056c390:
    MOV dword ptr [EBP - 0xfc],EAX
native_0056c396:
    MOV EAX,dword ptr [EBP - 0x2c4]
native_0056c39c:
    MOV dword ptr [EBP - 0xf8],EAX
native_0056c3a2:
    XOR ESI,ESI
native_0056c3a4:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056c3a7:
    CMP dword ptr [EAX + 0x1c0],0x0
native_0056c3ae:
    JLE native_0056c60e
native_0056c3b4:
    FLD dword ptr [EBP - 0x118]
native_0056c3ba:
    FLD ST(0)
native_0056c3bc:
    LEA EAX,[ESI + ESI*0x1]
native_0056c3bf:
    FLD dword ptr [EBP - 0x120]
native_0056c3c5:
    FLD ST(0)
native_0056c3c7:
    ADD EAX,EAX
native_0056c3c9:
    FLD dword ptr [EBP - 0x114]
native_0056c3cf:
    ADD EAX,EAX
native_0056c3d1:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056c3d4:
    FLD dword ptr [EBP - 0x124]
native_0056c3da:
    FMUL st(0), ST(1)
native_0056c3dc:
    MOV EDI,dword ptr [ECX + 0x1c4]
native_0056c3e2:
    FST dword ptr [EBP + -0x40]
native_0056c3e5:
    FXCH ST(4)
native_0056c3e7:
    FMUL dword ptr [EBP - 0x108]
native_0056c3ed:
    FST dword ptr [EBP + -0x58]
native_0056c3f0:
    FXCH ST(2)
native_0056c3f2:
    FMUL dword ptr [EBP - 0x110]
native_0056c3f8:
    FST dword ptr [EBP + -0x5c]
native_0056c3fb:
    FLD dword ptr [EBP - 0x104]
native_0056c401:
    FMULP ST(5), ST(0)
native_0056c403:
    FLD dword ptr [EBP - 0x10c]
native_0056c409:
    FLD ST(0)
native_0056c40b:
    FMULP ST(2), ST(0)
native_0056c40d:
    FXCH ST(1)
native_0056c40f:
    FADDP ST(5), ST(0)
native_0056c411:
    FLD dword ptr [EBP - 0x11c]
native_0056c417:
    FLD ST(0)
native_0056c419:
    FMULP ST(4), ST(0)
native_0056c41b:
    FXCH ST(3)
native_0056c41d:
    FADDP ST(5), ST(0)
native_0056c41f:
    FXCH ST(1)
native_0056c421:
    FMUL ST(2), ST(0)
native_0056c423:
    FXCH ST(1)
native_0056c425:
    FMULP ST(2), ST(0)
native_0056c427:
    FXCH ST(1)
native_0056c429:
    FSUBP ST(3), ST(0)
native_0056c42b:
    FLD ST(1)
native_0056c42d:
    FMULP ST(4), ST(0)
native_0056c42f:
    FLD ST(0)
native_0056c431:
    FLD dword ptr [EBP - 0x104]
native_0056c437:
    FMUL ST(5), ST(0)
native_0056c439:
    FXCH ST(5)
native_0056c43b:
    FSUBP ST(4), ST(0)
native_0056c43d:
    FLD dword ptr [EBP - 0x110]
native_0056c443:
    FLD ST(0)
native_0056c445:
    FXCH ST(2)
native_0056c447:
    FMUL st(0), ST(6)
native_0056c449:
    FLD dword ptr [EBP - 0x108]
native_0056c44f:
    FMUL ST(3), ST(0)
native_0056c451:
    FXCH ST(5)
native_0056c453:
    FCHS
native_0056c455:
    FXCH ST(3)
native_0056c457:
    FMUL dword ptr [EBP - 0x124]
native_0056c45d:
    FSUBP ST(6), ST(0)
native_0056c45f:
    FLD ST(4)
native_0056c461:
    FMUL st(0), ST(2)
native_0056c463:
    FSUBP ST(1), ST(0)
native_0056c465:
    FDIV st(0), ST(5)
native_0056c467:
    FSTP dword ptr [EBP + -0x68]
native_0056c46a:
    FXCH ST(1)
native_0056c46c:
    FMUL st(0), ST(5)
native_0056c46e:
    FLD dword ptr [EBP - 0x11c]
native_0056c474:
    FMUL ST(4), ST(0)
native_0056c476:
    FXCH ST(4)
native_0056c478:
    FADDP ST(1), ST(0)
native_0056c47a:
    FDIV st(0), ST(4)
native_0056c47c:
    FXCH ST(2)
native_0056c47e:
    FMUL st(0), ST(3)
native_0056c480:
    FXCH ST(2)
native_0056c482:
    FSTP dword ptr [EBP + -0x3c]
native_0056c485:
    FLD dword ptr [EBP + -0x5c]
native_0056c488:
    FSUBRP ST(2), ST(0)
native_0056c48a:
    FXCH ST(1)
native_0056c48c:
    FDIV st(0), ST(3)
native_0056c48e:
    FSTP dword ptr [EBP + -0x5c]
native_0056c491:
    FLD dword ptr [EBP - 0x118]
native_0056c497:
    FLD ST(0)
native_0056c499:
    FCHS
native_0056c49b:
    FMUL st(0), ST(5)
native_0056c49d:
    FLD dword ptr [EBP - 0x10c]
native_0056c4a3:
    FLD ST(0)
native_0056c4a5:
    FMUL st(0), ST(4)
native_0056c4a7:
    FADDP ST(2), ST(0)
native_0056c4a9:
    FXCH ST(1)
native_0056c4ab:
    FDIV st(0), ST(5)
native_0056c4ad:
    FLD ST(1)
native_0056c4af:
    FXCH ST(1)
native_0056c4b1:
    FSTP dword ptr [EBP + -0x38]
native_0056c4b4:
    FMUL st(0), ST(4)
native_0056c4b6:
    FXCH ST(2)
native_0056c4b8:
    FMUL ST(4), ST(0)
native_0056c4ba:
    FLD dword ptr [EBP - 0x124]
native_0056c4c0:
    FMUL ST(7), ST(0)
native_0056c4c2:
    FXCH ST(3)
native_0056c4c4:
    FSUBP ST(7), ST(0)
native_0056c4c6:
    FXCH ST(5)
native_0056c4c8:
    FDIV ST(6), ST(0)
native_0056c4ca:
    FXCH ST(2)
native_0056c4cc:
    FCHS
native_0056c4ce:
    FMUL ST(3), ST(0)
native_0056c4d0:
    FXCH ST(4)
native_0056c4d2:
    FADDP ST(3), ST(0)
native_0056c4d4:
    FXCH ST(1)
native_0056c4d6:
    FDIV ST(2), ST(0)
native_0056c4d8:
    FXCH ST(2)
native_0056c4da:
    FSTP dword ptr [EBP + -0x34]
native_0056c4dd:
    FLD dword ptr [EBP - 0x114]
native_0056c4e3:
    FMUL st(0), ST(1)
native_0056c4e5:
    FLD dword ptr [EBP + -0x58]
native_0056c4e8:
    FSUBRP ST(1), ST(0)
native_0056c4ea:
    FDIV st(0), ST(2)
native_0056c4ec:
    FST dword ptr [EBP + -0x58]
native_0056c4ef:
    FXCH ST(3)
native_0056c4f1:
    FMUL dword ptr [EBP - 0x108]
native_0056c4f7:
    FLD dword ptr [EBP - 0x120]
native_0056c4fd:
    FMUL ST(2), ST(0)
native_0056c4ff:
    FXCH ST(2)
native_0056c501:
    FADDP ST(1), ST(0)
native_0056c503:
    FDIV st(0), ST(2)
native_0056c505:
    FXCH ST(1)
native_0056c507:
    FMULP ST(4), ST(0)
native_0056c509:
    FST dword ptr [EBP + -0x30]
native_0056c50c:
    FLD dword ptr [EBP + -0x40]
native_0056c50f:
    FSUBRP ST(4), ST(0)
native_0056c511:
    FXCH ST(1)
native_0056c513:
    FDIVP ST(3), ST(0)
native_0056c515:
    FLD dword ptr [EBP - 0xfc]
native_0056c51b:
    FCHS
native_0056c51d:
    FLD dword ptr [EBP - 0xf8]
native_0056c523:
    FCHS
native_0056c525:
    FLD ST(0)
native_0056c527:
    FMULP ST(4), ST(0)
native_0056c529:
    FLD ST(1)
native_0056c52b:
    FLD dword ptr [EBP + -0x38]
native_0056c52e:
    FMUL ST(1), ST(0)
native_0056c530:
    FXCH ST(1)
native_0056c532:
    FADDP ST(5), ST(0)
native_0056c534:
    FLD dword ptr [EBP + -0x68]
native_0056c537:
    FCHS
native_0056c539:
    FMUL dword ptr [EBP - 0x100]
native_0056c53f:
    FADDP ST(5), ST(0)
native_0056c541:
    FLD ST(1)
native_0056c543:
    FMULP ST(4), ST(0)
native_0056c545:
    FLD ST(2)
native_0056c547:
    FMUL st(0), ST(7)
native_0056c549:
    FADDP ST(4), ST(0)
native_0056c54b:
    FXCH ST(1)
native_0056c54d:
    FMUL st(0), ST(5)
native_0056c54f:
    FLD dword ptr [EBP + -0x3c]
native_0056c552:
    FCHS
native_0056c554:
    FMUL dword ptr [EBP - 0x100]
native_0056c55a:
    FADDP ST(4), ST(0)
native_0056c55c:
    FLD dword ptr [EBP + -0x34]
native_0056c55f:
    FMUL ST(3), ST(0)
native_0056c561:
    FXCH ST(3)
native_0056c563:
    FADDP ST(1), ST(0)
native_0056c565:
    FLD dword ptr [EBP + -0x5c]
native_0056c568:
    FCHS
native_0056c56a:
    FMUL dword ptr [EBP - 0x100]
native_0056c570:
    FADDP ST(1), ST(0)
native_0056c572:
    FLD dword ptr [EDI + EAX*0x8 + 0x28]
native_0056c576:
    FMUL dword ptr [EBP + -0x58]
native_0056c579:
    FADDP ST(5), ST(0)
native_0056c57b:
    FLD dword ptr [EDI + EAX*0x8 + 0x24]
native_0056c57f:
    FMULP ST(2), ST(0)
native_0056c581:
    FXCH ST(1)
native_0056c583:
    FADDP ST(4), ST(0)
native_0056c585:
    FLD dword ptr [EDI + EAX*0x8 + 0x20]
native_0056c589:
    FMUL dword ptr [EBP + -0x68]
native_0056c58c:
    FADDP ST(4), ST(0)
native_0056c58e:
    FXCH ST(3)
native_0056c590:
    FSTP dword ptr [EBP - 0x130]
native_0056c596:
    FLD dword ptr [EDI + EAX*0x8 + 0x28]
native_0056c59a:
    FMUL dword ptr [EBP + -0x30]
native_0056c59d:
    FADDP ST(2), ST(0)
native_0056c59f:
    FLD dword ptr [EDI + EAX*0x8 + 0x24]
native_0056c5a3:
    FMULP ST(5), ST(0)
native_0056c5a5:
    FXCH ST(4)
native_0056c5a7:
    FADDP ST(1), ST(0)
native_0056c5a9:
    FLD dword ptr [EDI + EAX*0x8 + 0x20]
native_0056c5ad:
    FMUL dword ptr [EBP + -0x3c]
native_0056c5b0:
    FADDP ST(1), ST(0)
native_0056c5b2:
    FSTP dword ptr [EBP - 0x12c]
native_0056c5b8:
    FLD dword ptr [EDI + EAX*0x8 + 0x28]
native_0056c5bc:
    FMULP ST(2), ST(0)
native_0056c5be:
    FADDP ST(1), ST(0)
native_0056c5c0:
    FLD dword ptr [EDI + EAX*0x8 + 0x24]
native_0056c5c4:
    FMULP ST(2), ST(0)
native_0056c5c6:
    FADDP ST(1), ST(0)
native_0056c5c8:
    FLD dword ptr [EDI + EAX*0x8 + 0x20]
native_0056c5cc:
    LEA EAX,[ESI + ESI*0x1]
native_0056c5cf:
    ADD EAX,EAX
native_0056c5d1:
    FMUL dword ptr [EBP + -0x5c]
native_0056c5d4:
    FADDP ST(1), ST(0)
native_0056c5d6:
    LEA EDX,[EAX + EAX*0x1]
native_0056c5d9:
    FSTP dword ptr [EBP - 0x128]
native_0056c5df:
    ADD EDX,EAX
native_0056c5e1:
    MOV EAX,dword ptr [ECX + 0x54]
native_0056c5e4:
    MOV EDI,dword ptr [EBP - 0x130]
native_0056c5ea:
    INC ESI
native_0056c5eb:
    MOV dword ptr [EDX + EAX*0x1],EDI
native_0056c5ee:
    MOV EDI,dword ptr [EBP - 0x12c]
native_0056c5f4:
    MOV dword ptr [EDX + EAX*0x1 + 0x4],EDI
native_0056c5f8:
    MOV EDI,dword ptr [EBP - 0x128]
native_0056c5fe:
    MOV dword ptr [EDX + EAX*0x1 + 0x8],EDI
native_0056c602:
    CMP ESI,dword ptr [ECX + 0x1c0]
native_0056c608:
    JL native_0056c3b4
native_0056c60e:
    MOV ECX,dword ptr [EBP + -0x64]
native_0056c611:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056c614:
    MOV EDX,dword ptr [EAX + 0x22c]
native_0056c61a:
    CALL geometryArrayIndexInRange
native_0056c61f:
    MOVZX EAX,AL
native_0056c622:
    TEST EAX,EAX
native_0056c624:
    JZ native_0056e555
native_0056c62a:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056c62d:
    CALL VehicleSelectedSegment
native_0056c632:
    LEA ESI,[EBP - 0x178]
native_0056c638:
    MOV EDX,dword ptr [EBP + -0x44]
native_0056c63b:
    MOV ECX,EAX
native_0056c63d:
    PUSH dword ptr [EDX + 0x1c4]
native_0056c643:
    PUSH ESI
native_0056c644:
    CALL VehicleBodyTransform
native_0056c649:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056c64c:
    CALL VehicleSelectedSegment
native_0056c651:
    FLD dword ptr [EBP - 0x178]
native_0056c657:
    FLD ST(0)
native_0056c659:
    FLD dword ptr [EAX + 0xa8]
native_0056c65f:
    FMUL ST(1), ST(0)
native_0056c661:
    FLD dword ptr [EBP - 0x16c]
native_0056c667:
    FLD ST(0)
native_0056c669:
    FLD dword ptr [EAX + 0xac]
native_0056c66f:
    FMUL ST(1), ST(0)
native_0056c671:
    FXCH ST(1)
native_0056c673:
    FADDP ST(4), ST(0)
native_0056c675:
    FLD dword ptr [EBP - 0x160]
native_0056c67b:
    FLD ST(0)
native_0056c67d:
    FLD ST(1)
native_0056c67f:
    FXCH ST(1)
native_0056c681:
    FMUL dword ptr [EAX + 0xb0]
native_0056c687:
    FADDP ST(6), ST(0)
native_0056c689:
    FLD ST(3)
native_0056c68b:
    FXCH ST(6)
native_0056c68d:
    FSTP dword ptr [EBP - 0x320]
native_0056c693:
    FLD ST(6)
native_0056c695:
    FMUL dword ptr [EAX + 0xb4]
native_0056c69b:
    FXCH ST(6)
native_0056c69d:
    FMUL dword ptr [EAX + 0xb8]
native_0056c6a3:
    FADDP ST(6), ST(0)
native_0056c6a5:
    FLD ST(1)
native_0056c6a7:
    FMUL dword ptr [EAX + 0xbc]
native_0056c6ad:
    FADDP ST(6), ST(0)
native_0056c6af:
    FLD ST(6)
native_0056c6b1:
    FXCH ST(6)
native_0056c6b3:
    FSTP dword ptr [EBP - 0x314]
native_0056c6b9:
    FLD ST(3)
native_0056c6bb:
    FXCH ST(6)
native_0056c6bd:
    FMUL dword ptr [EAX + 0xc0]
native_0056c6c3:
    FXCH ST(6)
native_0056c6c5:
    FMUL dword ptr [EAX + 0xc4]
native_0056c6cb:
    FADDP ST(6), ST(0)
native_0056c6cd:
    FLD dword ptr [EAX + 0xc8]
native_0056c6d3:
    FMUL ST(1), ST(0)
native_0056c6d5:
    FXCH ST(1)
native_0056c6d7:
    FADDP ST(6), ST(0)
native_0056c6d9:
    FXCH ST(5)
native_0056c6db:
    FSTP dword ptr [EBP - 0x308]
native_0056c6e1:
    FLD dword ptr [EAX + 0xcc]
native_0056c6e7:
    FMUL ST(6), ST(0)
native_0056c6e9:
    FXCH ST(6)
native_0056c6eb:
    FADD dword ptr [EBP - 0x154]
native_0056c6f1:
    FXCH ST(3)
native_0056c6f3:
    FMUL dword ptr [EAX + 0xd0]
native_0056c6f9:
    FADDP ST(3), ST(0)
native_0056c6fb:
    FMUL dword ptr [EAX + 0xd4]
native_0056c701:
    FADDP ST(2), ST(0)
native_0056c703:
    FXCH ST(1)
native_0056c705:
    FSTP dword ptr [EBP - 0x2fc]
native_0056c70b:
    FLD dword ptr [EBP - 0x174]
native_0056c711:
    FLD ST(0)
native_0056c713:
    FMULP ST(3), ST(0)
native_0056c715:
    FLD dword ptr [EBP - 0x168]
native_0056c71b:
    FLD ST(0)
native_0056c71d:
    FMULP ST(3), ST(0)
native_0056c71f:
    FXCH ST(2)
native_0056c721:
    FADDP ST(3), ST(0)
native_0056c723:
    FLD ST(1)
native_0056c725:
    FLD dword ptr [EBP - 0x15c]
native_0056c72b:
    FLD ST(0)
native_0056c72d:
    FMUL dword ptr [EAX + 0xb0]
native_0056c733:
    FADDP ST(5), ST(0)
native_0056c735:
    FLD ST(3)
native_0056c737:
    FXCH ST(5)
native_0056c739:
    FSTP dword ptr [EBP - 0x31c]
native_0056c73f:
    FLD ST(2)
native_0056c741:
    FMUL dword ptr [EAX + 0xb4]
native_0056c747:
    FXCH ST(5)
native_0056c749:
    FMUL dword ptr [EAX + 0xb8]
native_0056c74f:
    FADDP ST(5), ST(0)
native_0056c751:
    FLD ST(0)
native_0056c753:
    FMUL dword ptr [EAX + 0xbc]
native_0056c759:
    FADDP ST(5), ST(0)
native_0056c75b:
    FLD ST(2)
native_0056c75d:
    FXCH ST(5)
native_0056c75f:
    FSTP dword ptr [EBP - 0x310]
native_0056c765:
    FXCH ST(2)
native_0056c767:
    FMUL st(0), ST(6)
native_0056c769:
    FXCH ST(4)
native_0056c76b:
    FMUL dword ptr [EAX + 0xc0]
native_0056c771:
    FLD dword ptr [EAX + 0xc4]
native_0056c777:
    FMUL ST(2), ST(0)
native_0056c779:
    FXCH ST(2)
native_0056c77b:
    FADDP ST(1), ST(0)
native_0056c77d:
    FLD ST(2)
native_0056c77f:
    FMUL st(0), ST(6)
native_0056c781:
    FADDP ST(1), ST(0)
native_0056c783:
    FSTP dword ptr [EBP - 0x304]
native_0056c789:
    FXCH ST(3)
native_0056c78b:
    FADD dword ptr [EBP - 0x150]
native_0056c791:
    FXCH ST(2)
native_0056c793:
    FMUL dword ptr [EAX + 0xd0]
native_0056c799:
    FADDP ST(2), ST(0)
native_0056c79b:
    FMUL dword ptr [EAX + 0xd4]
native_0056c7a1:
    FADDP ST(1), ST(0)
native_0056c7a3:
    FSTP dword ptr [EBP - 0x2f8]
native_0056c7a9:
    FLD dword ptr [EBP - 0x170]
native_0056c7af:
    FLD dword ptr [EBP - 0x164]
native_0056c7b5:
    FMUL ST(2), ST(0)
native_0056c7b7:
    FLD dword ptr [EAX + 0xa8]
native_0056c7bd:
    FMUL st(0), ST(2)
native_0056c7bf:
    FLD dword ptr [EAX + 0xac]
native_0056c7c5:
    FMUL st(0), ST(2)
native_0056c7c7:
    FADDP ST(1), ST(0)
native_0056c7c9:
    FLD dword ptr [EBP - 0x158]
native_0056c7cf:
    FMUL ST(5), ST(0)
native_0056c7d1:
    FLD dword ptr [EAX + 0xb0]
native_0056c7d7:
    FMUL st(0), ST(1)
native_0056c7d9:
    FADDP ST(2), ST(0)
native_0056c7db:
    FXCH ST(1)
native_0056c7dd:
    FSTP dword ptr [EBP - 0x318]
native_0056c7e3:
    FLD dword ptr [EAX + 0xb4]
native_0056c7e9:
    FMUL st(0), ST(3)
native_0056c7eb:
    FLD dword ptr [EAX + 0xb8]
native_0056c7f1:
    FMUL st(0), ST(3)
native_0056c7f3:
    FADDP ST(1), ST(0)
native_0056c7f5:
    FLD dword ptr [EAX + 0xbc]
native_0056c7fb:
    FMUL st(0), ST(2)
native_0056c7fd:
    FADDP ST(1), ST(0)
native_0056c7ff:
    FSTP dword ptr [EBP - 0x30c]
native_0056c805:
    FLD dword ptr [EAX + 0xc0]
native_0056c80b:
    FMUL st(0), ST(3)
native_0056c80d:
    FADDP ST(4), ST(0)
native_0056c80f:
    FXCH ST(4)
native_0056c811:
    FADDP ST(3), ST(0)
native_0056c813:
    FXCH ST(2)
native_0056c815:
    FSTP dword ptr [EBP - 0x300]
native_0056c81b:
    FMULP ST(3), ST(0)
native_0056c81d:
    FXCH ST(2)
native_0056c81f:
    FADD dword ptr [EBP - 0x14c]
native_0056c825:
    FXCH ST(2)
native_0056c827:
    FMUL dword ptr [EAX + 0xd0]
native_0056c82d:
    FADDP ST(2), ST(0)
native_0056c82f:
    FMUL dword ptr [EAX + 0xd4]
native_0056c835:
    FADDP ST(1), ST(0)
native_0056c837:
    FSTP dword ptr [EBP - 0x2f4]
native_0056c83d:
    MOV EAX,dword ptr [EBP - 0x320]
native_0056c843:
    MOV EDX,dword ptr [EBP - 0x31c]
native_0056c849:
    MOV ECX,dword ptr [EBP - 0x318]
native_0056c84f:
    MOV dword ptr [EBP - 0x178],EAX
native_0056c855:
    MOV ESI,dword ptr [EBP - 0x314]
native_0056c85b:
    MOV EDI,dword ptr [EBP - 0x310]
native_0056c861:
    MOV dword ptr [EBP - 0x174],EDX
native_0056c867:
    MOV EAX,dword ptr [EBP - 0x30c]
native_0056c86d:
    MOV dword ptr [EBP - 0x170],ECX
native_0056c873:
    MOV dword ptr [EBP - 0x16c],ESI
native_0056c879:
    MOV dword ptr [EBP - 0x168],EDI
native_0056c87f:
    MOV dword ptr [EBP - 0x164],EAX
native_0056c885:
    MOV EAX,dword ptr [EBP - 0x308]
native_0056c88b:
    MOV dword ptr [EBP - 0x160],EAX
native_0056c891:
    MOV EAX,dword ptr [EBP - 0x304]
native_0056c897:
    MOV dword ptr [EBP - 0x15c],EAX
native_0056c89d:
    MOV EAX,dword ptr [EBP - 0x300]
native_0056c8a3:
    MOV dword ptr [EBP - 0x158],EAX
native_0056c8a9:
    MOV EAX,dword ptr [EBP - 0x2fc]
native_0056c8af:
    MOV dword ptr [EBP - 0x154],EAX
native_0056c8b5:
    MOV EAX,dword ptr [EBP - 0x2f8]
native_0056c8bb:
    MOV dword ptr [EBP - 0x150],EAX
native_0056c8c1:
    MOV EAX,dword ptr [EBP - 0x2f4]
native_0056c8c7:
    MOV dword ptr [EBP - 0x14c],EAX
native_0056c8cd:
    MOV EAX,0x7f7fffff
native_0056c8d2:
    MOV EDX,0xff7fffff
native_0056c8d7:
    XOR ECX,ECX
native_0056c8d9:
    MOV dword ptr [EBP - 0x1fc],EAX
native_0056c8df:
    MOV ESI,dword ptr [EBP + -0x44]
native_0056c8e2:
    MOV dword ptr [EBP - 0x1f8],EAX
native_0056c8e8:
    MOV dword ptr [EBP - 0x1f4],EAX
native_0056c8ee:
    MOV dword ptr [EBP - 0x208],EDX
native_0056c8f4:
    MOV dword ptr [EBP - 0x204],EDX
native_0056c8fa:
    MOV dword ptr [EBP - 0x200],EDX
native_0056c900:
    MOV dword ptr [EBP - 0x214],EAX
native_0056c906:
    MOV dword ptr [EBP - 0x210],EAX
native_0056c90c:
    MOV dword ptr [EBP - 0x20c],EAX
native_0056c912:
    MOV dword ptr [EBP - 0x220],EDX
native_0056c918:
    MOV dword ptr [EBP - 0x21c],EDX
native_0056c91e:
    MOV dword ptr [EBP - 0x218],EDX
native_0056c924:
    MOV dword ptr [EBP - 0x22c],EAX
native_0056c92a:
    MOV dword ptr [EBP - 0x228],EAX
native_0056c930:
    MOV dword ptr [EBP - 0x224],EAX
native_0056c936:
    MOV dword ptr [EBP - 0xdc],0x7f7fffff
native_0056c940:
    MOV dword ptr [EBP - 0xd8],0x7f7fffff
native_0056c94a:
    MOV dword ptr [EBP - 0xd4],0x7f7fffff
native_0056c954:
    MOV dword ptr [EBP - 0x238],EDX
native_0056c95a:
    MOV dword ptr [EBP - 0x234],EDX
native_0056c960:
    MOV dword ptr [EBP - 0x230],EDX
native_0056c966:
    MOV dword ptr [EBP - 0xd0],0xff7fffff
native_0056c970:
    MOV dword ptr [EBP - 0xcc],0xff7fffff
native_0056c97a:
    MOV dword ptr [EBP - 0xc8],0xff7fffff
native_0056c984:
    MOV dword ptr [EBP - 0x244],EAX
native_0056c98a:
    MOV dword ptr [EBP - 0x240],EAX
native_0056c990:
    MOV dword ptr [EBP - 0x23c],EAX
native_0056c996:
    MOV dword ptr [EBP - 0x148],0x7f7fffff
native_0056c9a0:
    MOV dword ptr [EBP - 0x144],0x7f7fffff
native_0056c9aa:
    MOV dword ptr [EBP - 0x140],0x7f7fffff
native_0056c9b4:
    MOV dword ptr [EBP - 0x250],EDX
native_0056c9ba:
    MOV dword ptr [EBP - 0x24c],EDX
native_0056c9c0:
    MOV dword ptr [EBP - 0x248],EDX
native_0056c9c6:
    MOV dword ptr [EBP - 0x13c],0xff7fffff
native_0056c9d0:
    MOV dword ptr [EBP - 0x138],0xff7fffff
native_0056c9da:
    MOV dword ptr [EBP - 0x134],0xff7fffff
native_0056c9e4:
    CMP dword ptr [ESI + 0x1f0],0x0
native_0056c9eb:
    MOV dword ptr [EBP + -0x50],ECX
native_0056c9ee:
    JLE native_0056e547
native_0056c9f4:
    LEA EAX,[EBP - 0x13c]
native_0056c9fa:
    MOV dword ptr [EBP + -0x60],EAX
native_0056c9fd:
    MOV EDX,dword ptr [EBP + -0x50]
native_0056ca00:
    LEA EAX,[EDX + EDX*0x1]
native_0056ca03:
    ADD EAX,EAX
native_0056ca05:
    SUB EAX,EDX
native_0056ca07:
    LEA ESI,[EDX + EAX*0x4]
native_0056ca0a:
    LEA EDI,[EDX + ESI*0x4]
native_0056ca0d:
    MOV dword ptr [EBP + -0x4c],EDI
native_0056ca10:
    LEA ESI,[EDI + EDI*0x1]
native_0056ca13:
    ADD ESI,ESI
native_0056ca15:
    ADD ESI,ESI
native_0056ca17:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056ca1a:
    MOV ECX,dword ptr [EAX + 0x1f4]
native_0056ca20:
    MOV dword ptr [EBP + -0x48],ECX
native_0056ca23:
    ADD ESI,ECX
native_0056ca25:
    LEA EDX,[EBP - 0xac]
native_0056ca2b:
    PUSH dword ptr [EAX + 0x1c4]
native_0056ca31:
    MOV ECX,ESI
native_0056ca33:
    PUSH EDX
native_0056ca34:
    CALL VehicleBodyTransform
native_0056ca39:
    FLD dword ptr [EBP - 0xac]
native_0056ca3f:
    MOV EAX,dword ptr [EBP + -0x48]
native_0056ca42:
    MOV EDX,EDI
native_0056ca44:
    FLD dword ptr [EAX + EDX*0x8 + 0xa8]
native_0056ca4b:
    FLD ST(1)
native_0056ca4d:
    FMUL st(0), ST(1)
native_0056ca4f:
    FLD dword ptr [EBP - 0xa0]
native_0056ca55:
    FLD ST(0)
native_0056ca57:
    FLD dword ptr [EAX + EDX*0x8 + 0xac]
native_0056ca5e:
    FMUL ST(1), ST(0)
native_0056ca60:
    FXCH ST(1)
native_0056ca62:
    FADDP ST(3), ST(0)
native_0056ca64:
    FLD dword ptr [EBP - 0x94]
native_0056ca6a:
    FLD ST(0)
native_0056ca6c:
    FLD ST(1)
native_0056ca6e:
    FXCH ST(1)
native_0056ca70:
    FMUL dword ptr [EAX + EDX*0x8 + 0xb0]
native_0056ca77:
    FADDP ST(5), ST(0)
native_0056ca79:
    FLD ST(3)
native_0056ca7b:
    FXCH ST(5)
native_0056ca7d:
    FSTP dword ptr [EBP - 0x1a8]
native_0056ca83:
    FLD ST(6)
native_0056ca85:
    FMUL dword ptr [EAX + EDX*0x8 + 0xb4]
native_0056ca8c:
    FXCH ST(5)
native_0056ca8e:
    FMUL dword ptr [EAX + EDX*0x8 + 0xb8]
native_0056ca95:
    FADDP ST(5), ST(0)
native_0056ca97:
    FLD ST(1)
native_0056ca99:
    FMUL dword ptr [EAX + EDX*0x8 + 0xbc]
native_0056caa0:
    FADDP ST(5), ST(0)
native_0056caa2:
    FLD ST(6)
native_0056caa4:
    FXCH ST(5)
native_0056caa6:
    FSTP dword ptr [EBP - 0x19c]
native_0056caac:
    FLD ST(3)
native_0056caae:
    FXCH ST(5)
native_0056cab0:
    FMUL dword ptr [EAX + EDX*0x8 + 0xc0]
native_0056cab7:
    FXCH ST(5)
native_0056cab9:
    FMUL dword ptr [EAX + EDX*0x8 + 0xc4]
native_0056cac0:
    FADDP ST(5), ST(0)
native_0056cac2:
    FLD dword ptr [EAX + EDX*0x8 + 0xc8]
native_0056cac9:
    FMUL ST(1), ST(0)
native_0056cacb:
    FXCH ST(1)
native_0056cacd:
    FADDP ST(5), ST(0)
native_0056cacf:
    FXCH ST(4)
native_0056cad1:
    FSTP dword ptr [EBP - 0x190]
native_0056cad7:
    FLD dword ptr [EAX + EDX*0x8 + 0xcc]
native_0056cade:
    FMUL ST(6), ST(0)
native_0056cae0:
    FXCH ST(6)
native_0056cae2:
    FADD dword ptr [EBP - 0x88]
native_0056cae8:
    FXCH ST(3)
native_0056caea:
    FMUL dword ptr [EAX + EDX*0x8 + 0xd0]
native_0056caf1:
    FADDP ST(3), ST(0)
native_0056caf3:
    FMUL dword ptr [EAX + EDX*0x8 + 0xd4]
native_0056cafa:
    FADDP ST(2), ST(0)
native_0056cafc:
    FXCH ST(1)
native_0056cafe:
    FSTP dword ptr [EBP - 0x184]
native_0056cb04:
    FLD dword ptr [EBP - 0xa8]
native_0056cb0a:
    FLD ST(0)
native_0056cb0c:
    FMULP ST(4), ST(0)
native_0056cb0e:
    FLD dword ptr [EBP - 0x9c]
native_0056cb14:
    FLD ST(0)
native_0056cb16:
    FMULP ST(3), ST(0)
native_0056cb18:
    FXCH ST(2)
native_0056cb1a:
    FADDP ST(4), ST(0)
native_0056cb1c:
    FLD ST(1)
native_0056cb1e:
    FLD dword ptr [EBP - 0x90]
native_0056cb24:
    FLD ST(0)
native_0056cb26:
    FMUL dword ptr [EAX + EDX*0x8 + 0xb0]
native_0056cb2d:
    FADDP ST(6), ST(0)
native_0056cb2f:
    FLD ST(3)
native_0056cb31:
    FXCH ST(6)
native_0056cb33:
    FSTP dword ptr [EBP - 0x1a4]
native_0056cb39:
    FLD ST(2)
native_0056cb3b:
    FMUL dword ptr [EAX + EDX*0x8 + 0xb4]
native_0056cb42:
    FXCH ST(6)
native_0056cb44:
    FMUL dword ptr [EAX + EDX*0x8 + 0xb8]
native_0056cb4b:
    FADDP ST(6), ST(0)
native_0056cb4d:
    FLD ST(0)
native_0056cb4f:
    FMUL dword ptr [EAX + EDX*0x8 + 0xbc]
native_0056cb56:
    FADDP ST(6), ST(0)
native_0056cb58:
    FLD ST(2)
native_0056cb5a:
    FXCH ST(6)
native_0056cb5c:
    FSTP dword ptr [EBP - 0x198]
native_0056cb62:
    FXCH ST(2)
native_0056cb64:
    FMUL st(0), ST(6)
native_0056cb66:
    FXCH ST(5)
native_0056cb68:
    FMUL dword ptr [EAX + EDX*0x8 + 0xc0]
native_0056cb6f:
    FLD dword ptr [EAX + EDX*0x8 + 0xc4]
native_0056cb76:
    FMUL ST(2), ST(0)
native_0056cb78:
    FXCH ST(2)
native_0056cb7a:
    FADDP ST(1), ST(0)
native_0056cb7c:
    FLD ST(2)
native_0056cb7e:
    FMUL st(0), ST(5)
native_0056cb80:
    FADDP ST(1), ST(0)
native_0056cb82:
    FSTP dword ptr [EBP - 0x18c]
native_0056cb88:
    FXCH ST(4)
native_0056cb8a:
    FADD dword ptr [EBP - 0x84]
native_0056cb90:
    FXCH ST(2)
native_0056cb92:
    FMUL dword ptr [EAX + EDX*0x8 + 0xd0]
native_0056cb99:
    FADDP ST(2), ST(0)
native_0056cb9b:
    FMUL dword ptr [EAX + EDX*0x8 + 0xd4]
native_0056cba2:
    FADDP ST(1), ST(0)
native_0056cba4:
    FSTP dword ptr [EBP - 0x180]
native_0056cbaa:
    FLD dword ptr [EBP - 0xa4]
native_0056cbb0:
    FLD dword ptr [EBP - 0x98]
native_0056cbb6:
    FMUL ST(3), ST(0)
native_0056cbb8:
    FLD dword ptr [EAX + EDX*0x8 + 0xa8]
native_0056cbbf:
    FMUL st(0), ST(2)
native_0056cbc1:
    FLD dword ptr [EAX + EDX*0x8 + 0xac]
native_0056cbc8:
    FMUL st(0), ST(2)
native_0056cbca:
    FADDP ST(1), ST(0)
native_0056cbcc:
    FLD dword ptr [EBP - 0x8c]
native_0056cbd2:
    FMUL ST(4), ST(0)
native_0056cbd4:
    FLD dword ptr [EAX + EDX*0x8 + 0xb0]
native_0056cbdb:
    FMUL st(0), ST(1)
native_0056cbdd:
    FADDP ST(2), ST(0)
native_0056cbdf:
    FXCH ST(1)
native_0056cbe1:
    FSTP dword ptr [EBP - 0x1a0]
native_0056cbe7:
    FLD dword ptr [EAX + EDX*0x8 + 0xb4]
native_0056cbee:
    FMUL st(0), ST(3)
native_0056cbf0:
    FLD dword ptr [EAX + EDX*0x8 + 0xb8]
native_0056cbf7:
    FMUL st(0), ST(3)
native_0056cbf9:
    FADDP ST(1), ST(0)
native_0056cbfb:
    FLD dword ptr [EAX + EDX*0x8 + 0xbc]
native_0056cc02:
    FMUL st(0), ST(2)
native_0056cc04:
    FADDP ST(1), ST(0)
native_0056cc06:
    FSTP dword ptr [EBP - 0x194]
native_0056cc0c:
    FLD dword ptr [EAX + EDX*0x8 + 0xc0]
native_0056cc13:
    FMUL st(0), ST(3)
native_0056cc15:
    FADDP ST(5), ST(0)
native_0056cc17:
    FXCH ST(3)
native_0056cc19:
    FADDP ST(4), ST(0)
native_0056cc1b:
    FXCH ST(3)
native_0056cc1d:
    FSTP dword ptr [EBP - 0x188]
native_0056cc23:
    FMULP ST(3), ST(0)
native_0056cc25:
    FXCH ST(2)
native_0056cc27:
    FADD dword ptr [EBP + -0x80]
native_0056cc2a:
    FXCH ST(1)
native_0056cc2c:
    FMUL dword ptr [EAX + EDX*0x8 + 0xd0]
native_0056cc33:
    FADDP ST(1), ST(0)
native_0056cc35:
    FXCH ST(1)
native_0056cc37:
    FMUL dword ptr [EAX + EDX*0x8 + 0xd4]
native_0056cc3e:
    FADDP ST(1), ST(0)
native_0056cc40:
    FSTP dword ptr [EBP - 0x17c]
native_0056cc46:
    MOV ECX,dword ptr [EBP - 0x1a8]
native_0056cc4c:
    MOV ESI,dword ptr [EBP - 0x1a4]
native_0056cc52:
    MOV EDI,dword ptr [EBP - 0x1a0]
native_0056cc58:
    MOV dword ptr [EBP - 0xac],ECX
native_0056cc5e:
    MOV EAX,dword ptr [EBP - 0x19c]
native_0056cc64:
    MOV dword ptr [EBP - 0xa8],ESI
native_0056cc6a:
    MOV dword ptr [EBP - 0xa4],EDI
native_0056cc70:
    MOV dword ptr [EBP - 0xa0],EAX
native_0056cc76:
    MOV EAX,dword ptr [EBP - 0x198]
native_0056cc7c:
    MOV dword ptr [EBP - 0x9c],EAX
native_0056cc82:
    MOV EAX,dword ptr [EBP - 0x194]
native_0056cc88:
    MOV dword ptr [EBP - 0x98],EAX
native_0056cc8e:
    MOV EAX,dword ptr [EBP - 0x190]
native_0056cc94:
    MOV dword ptr [EBP - 0x94],EAX
native_0056cc9a:
    MOV EAX,dword ptr [EBP - 0x18c]
native_0056cca0:
    MOV dword ptr [EBP - 0x90],EAX
native_0056cca6:
    MOV EAX,dword ptr [EBP - 0x188]
native_0056ccac:
    MOV dword ptr [EBP - 0x8c],EAX
native_0056ccb2:
    MOV EAX,dword ptr [EBP - 0x184]
native_0056ccb8:
    MOV dword ptr [EBP - 0x88],EAX
native_0056ccbe:
    MOV EAX,dword ptr [EBP - 0x180]
native_0056ccc4:
    MOV dword ptr [EBP - 0x84],EAX
native_0056ccca:
    MOV EAX,dword ptr [EBP - 0x17c]
native_0056ccd0:
    MOV dword ptr [EBP + -0x80],EAX
native_0056ccd3:
    XOR EDI,EDI
native_0056ccd5:
    MOV EAX,dword ptr [EBP + -0x48]
native_0056ccd8:
    CMP dword ptr [EAX + EDX*0x8 + 0x8c],0x0
native_0056cce0:
    JLE native_0056d29d
native_0056cce6:
    MOV dword ptr [EBP + -0x54],EDI
native_0056cce9:
    LEA ESI,[EDI + EDI*0x4]
native_0056ccec:
    ADD ESI,ESI
native_0056ccee:
    ADD ESI,ESI
native_0056ccf0:
    SUB ESI,EDI
native_0056ccf2:
    MOV ECX,dword ptr [EBP + -0x48]
native_0056ccf5:
    MOV EDI,dword ptr [EBP + -0x4c]
native_0056ccf8:
    MOV EDX,dword ptr [ECX + EDI*0x8 + 0x90]
native_0056ccff:
    FLD dword ptr [EBP - 0xac]
native_0056cd05:
    FMUL dword ptr [EDX + ESI*0x8]
native_0056cd08:
    FADD dword ptr [EBP - 0x88]
native_0056cd0e:
    FLD dword ptr [EBP - 0xa0]
native_0056cd14:
    FMUL dword ptr [EDX + ESI*0x8 + 0x4]
native_0056cd18:
    FADDP ST(1), ST(0)
native_0056cd1a:
    FLD dword ptr [EBP - 0x94]
native_0056cd20:
    FMUL dword ptr [EDX + ESI*0x8 + 0x8]
native_0056cd24:
    FADDP ST(1), ST(0)
native_0056cd26:
    FSTP dword ptr [EBP - 0xb8]
native_0056cd2c:
    FLD dword ptr [EBP - 0xa8]
native_0056cd32:
    FMUL dword ptr [EDX + ESI*0x8]
native_0056cd35:
    FADD dword ptr [EBP - 0x84]
native_0056cd3b:
    FLD dword ptr [EBP - 0x9c]
native_0056cd41:
    FMUL dword ptr [EDX + ESI*0x8 + 0x4]
native_0056cd45:
    FADDP ST(1), ST(0)
native_0056cd47:
    FLD dword ptr [EBP - 0x90]
native_0056cd4d:
    FMUL dword ptr [EDX + ESI*0x8 + 0x8]
native_0056cd51:
    FADDP ST(1), ST(0)
native_0056cd53:
    FSTP dword ptr [EBP - 0xb4]
native_0056cd59:
    FLD dword ptr [EBP - 0xa4]
native_0056cd5f:
    FMUL dword ptr [EDX + ESI*0x8]
native_0056cd62:
    FADD dword ptr [EBP + -0x80]
native_0056cd65:
    FLD dword ptr [EBP - 0x98]
native_0056cd6b:
    FMUL dword ptr [EDX + ESI*0x8 + 0x4]
native_0056cd6f:
    FADDP ST(1), ST(0)
native_0056cd71:
    FLD dword ptr [EBP - 0x8c]
native_0056cd77:
    FMUL dword ptr [EDX + ESI*0x8 + 0x8]
native_0056cd7b:
    FADDP ST(1), ST(0)
native_0056cd7d:
    FSTP dword ptr [EBP - 0xb0]
native_0056cd83:
    MOV EAX,dword ptr [EBP - 0xb8]
native_0056cd89:
    MOV dword ptr [EDX + ESI*0x8 + 0x24],EAX
native_0056cd8d:
    MOV ECX,dword ptr [EBP - 0xb4]
native_0056cd93:
    MOV dword ptr [EDX + ESI*0x8 + 0x28],ECX
native_0056cd97:
    MOV EDI,dword ptr [EBP - 0xb0]
native_0056cd9d:
    MOV dword ptr [EDX + ESI*0x8 + 0x2c],EDI
native_0056cda1:
    MOV dword ptr [EDX + ESI*0x8 + 0x8c],EAX
native_0056cda8:
    MOV dword ptr [EDX + ESI*0x8 + 0x90],ECX
native_0056cdaf:
    MOV dword ptr [EDX + ESI*0x8 + 0x94],EDI
native_0056cdb6:
    MOV dword ptr [EDX + ESI*0x8 + 0x80],EAX
native_0056cdbd:
    MOV dword ptr [EDX + ESI*0x8 + 0x84],ECX
native_0056cdc4:
    MOV dword ptr [EDX + ESI*0x8 + 0x88],EDI
native_0056cdcb:
    FLD dword ptr [EBP - 0xac]
native_0056cdd1:
    MOV EDI,dword ptr [EBP + -0x54]
native_0056cdd4:
    FMUL dword ptr [EDX + ESI*0x8 + 0xc]
native_0056cdd8:
    FADD dword ptr [EBP - 0x88]
native_0056cdde:
    FLD dword ptr [EBP - 0xa0]
native_0056cde4:
    FMUL dword ptr [EDX + ESI*0x8 + 0x10]
native_0056cde8:
    FADDP ST(1), ST(0)
native_0056cdea:
    FLD dword ptr [EBP - 0x94]
native_0056cdf0:
    FMUL dword ptr [EDX + ESI*0x8 + 0x14]
native_0056cdf4:
    FADDP ST(1), ST(0)
native_0056cdf6:
    FST dword ptr [EBP + -0x7c]
native_0056cdf9:
    FLD dword ptr [EBP - 0xa8]
native_0056cdff:
    FMUL dword ptr [EDX + ESI*0x8 + 0xc]
native_0056ce03:
    FADD dword ptr [EBP - 0x84]
native_0056ce09:
    FLD dword ptr [EBP - 0x9c]
native_0056ce0f:
    FMUL dword ptr [EDX + ESI*0x8 + 0x10]
native_0056ce13:
    FADDP ST(1), ST(0)
native_0056ce15:
    FLD dword ptr [EBP - 0x90]
native_0056ce1b:
    FMUL dword ptr [EDX + ESI*0x8 + 0x14]
native_0056ce1f:
    FADDP ST(1), ST(0)
native_0056ce21:
    FSTP dword ptr [EBP + -0x78]
native_0056ce24:
    FLD dword ptr [EBP - 0xa4]
native_0056ce2a:
    FMUL dword ptr [EDX + ESI*0x8 + 0xc]
native_0056ce2e:
    FADD dword ptr [EBP + -0x80]
native_0056ce31:
    FLD dword ptr [EBP - 0x98]
native_0056ce37:
    FMUL dword ptr [EDX + ESI*0x8 + 0x10]
native_0056ce3b:
    FADDP ST(1), ST(0)
native_0056ce3d:
    FLD dword ptr [EBP - 0x8c]
native_0056ce43:
    FMUL dword ptr [EDX + ESI*0x8 + 0x14]
native_0056ce47:
    FADDP ST(1), ST(0)
native_0056ce49:
    FSTP dword ptr [EBP + -0x74]
native_0056ce4c:
    MOV EAX,dword ptr [EBP + -0x7c]
native_0056ce4f:
    MOV dword ptr [EDX + ESI*0x8 + 0x30],EAX
native_0056ce53:
    MOV EAX,dword ptr [EBP + -0x78]
native_0056ce56:
    FLD dword ptr [EBP + -0x78]
native_0056ce59:
    MOV dword ptr [EDX + ESI*0x8 + 0x34],EAX
native_0056ce5d:
    FLD dword ptr [EBP + -0x74]
native_0056ce60:
    MOV EAX,dword ptr [EBP + -0x74]
native_0056ce63:
    MOV dword ptr [EDX + ESI*0x8 + 0x38],EAX
native_0056ce67:
    FXCH ST(2)
native_0056ce69:
    FSUB dword ptr [EDX + ESI*0x8 + 0x24]
native_0056ce6d:
    FXCH ST(1)
native_0056ce6f:
    FSUB dword ptr [EDX + ESI*0x8 + 0x28]
native_0056ce73:
    FXCH ST(2)
native_0056ce75:
    FSUB dword ptr [EDX + ESI*0x8 + 0x2c]
native_0056ce79:
    FXCH ST(1)
native_0056ce7b:
    FSTP dword ptr [EDX + ESI*0x8 + 0x3c]
native_0056ce7f:
    FXCH ST(1)
native_0056ce81:
    FSTP dword ptr [EDX + ESI*0x8 + 0x40]
native_0056ce85:
    FSTP dword ptr [EDX + ESI*0x8 + 0x44]
native_0056ce89:
    FLD dword ptr [EBP - 0xac]
native_0056ce8f:
    FMUL dword ptr [EDX + ESI*0x8 + 0x18]
native_0056ce93:
    FLD dword ptr [EBP - 0xa0]
native_0056ce99:
    FMUL dword ptr [EDX + ESI*0x8 + 0x1c]
native_0056ce9d:
    FADDP ST(1), ST(0)
native_0056ce9f:
    FLD dword ptr [EBP - 0x94]
native_0056cea5:
    FMUL dword ptr [EDX + ESI*0x8 + 0x20]
native_0056cea9:
    FADDP ST(1), ST(0)
native_0056ceab:
    FST dword ptr [EBP - 0xc4]
native_0056ceb1:
    FLD dword ptr [EBP - 0xa8]
native_0056ceb7:
    FMUL dword ptr [EDX + ESI*0x8 + 0x18]
native_0056cebb:
    FLD dword ptr [EBP - 0x9c]
native_0056cec1:
    FMUL dword ptr [EDX + ESI*0x8 + 0x1c]
native_0056cec5:
    FADDP ST(1), ST(0)
native_0056cec7:
    FLD dword ptr [EBP - 0x90]
native_0056cecd:
    FMUL dword ptr [EDX + ESI*0x8 + 0x20]
native_0056ced1:
    FADDP ST(1), ST(0)
native_0056ced3:
    FSTP dword ptr [EBP - 0xc0]
native_0056ced9:
    FLD dword ptr [EBP - 0xa4]
native_0056cedf:
    FMUL dword ptr [EDX + ESI*0x8 + 0x18]
native_0056cee3:
    FLD dword ptr [EBP - 0x98]
native_0056cee9:
    FMUL dword ptr [EDX + ESI*0x8 + 0x1c]
native_0056ceed:
    FADDP ST(1), ST(0)
native_0056ceef:
    FLD dword ptr [EBP - 0x8c]
native_0056cef5:
    FMUL dword ptr [EDX + ESI*0x8 + 0x20]
native_0056cef9:
    FADDP ST(1), ST(0)
native_0056cefb:
    FSTP dword ptr [EBP - 0xbc]
native_0056cf01:
    MOV EAX,dword ptr [EBP - 0xc4]
native_0056cf07:
    MOV dword ptr [EDX + ESI*0x8 + 0x48],EAX
native_0056cf0b:
    MOV EAX,dword ptr [EBP - 0xc0]
native_0056cf11:
    FLD dword ptr [EBP - 0xc0]
native_0056cf17:
    FSTP dword ptr [EBP + -0x30]
native_0056cf1a:
    MOV dword ptr [EDX + ESI*0x8 + 0x4c],EAX
native_0056cf1e:
    MOV EAX,dword ptr [EBP - 0xbc]
native_0056cf24:
    FLD dword ptr [EBP - 0xbc]
native_0056cf2a:
    FSTP dword ptr [EBP + -0x34]
native_0056cf2d:
    MOV dword ptr [EDX + ESI*0x8 + 0x50],EAX
native_0056cf31:
    FLD dword ptr [EDX + ESI*0x8 + 0x3c]
native_0056cf35:
    FDIV dword ptr [EDX + ESI*0x8 + 0x6c]
native_0056cf39:
    FLD dword ptr [EDX + ESI*0x8 + 0x40]
native_0056cf3d:
    FDIV dword ptr [EDX + ESI*0x8 + 0x6c]
native_0056cf41:
    FLD dword ptr [EDX + ESI*0x8 + 0x44]
native_0056cf45:
    FDIV dword ptr [EDX + ESI*0x8 + 0x6c]
native_0056cf49:
    FXCH ST(2)
native_0056cf4b:
    FSTP dword ptr [EDX + ESI*0x8 + 0x54]
native_0056cf4f:
    FSTP dword ptr [EDX + ESI*0x8 + 0x58]
native_0056cf53:
    FSTP dword ptr [EDX + ESI*0x8 + 0x5c]
native_0056cf57:
    FLD dword ptr [EDX + ESI*0x8 + 0x30]
native_0056cf5b:
    FLD dword ptr [EDX + ESI*0x8 + 0x80]
native_0056cf62:
    FCOM ST(1)
native_0056cf64:
    FNSTSW AX
native_0056cf66:
    SAHF
native_0056cf67:
    JA native_0056cf6b
native_0056cf69:
    FST ST(1)
native_0056cf6b:
    FSTP ST(0)
native_0056cf6d:
    FLD dword ptr [EDX + ESI*0x8 + 0x30]
native_0056cf71:
    FLD dword ptr [EDX + ESI*0x8 + 0x8c]
native_0056cf78:
    FCOM ST(1)
native_0056cf7a:
    FNSTSW AX
native_0056cf7c:
    SAHF
native_0056cf7d:
    JC native_0056cf81
native_0056cf7f:
    FST ST(1)
native_0056cf81:
    FSTP ST(0)
native_0056cf83:
    FLD dword ptr [EDX + ESI*0x8 + 0x34]
native_0056cf87:
    FLD dword ptr [EDX + ESI*0x8 + 0x84]
native_0056cf8e:
    FCOM ST(1)
native_0056cf90:
    FNSTSW AX
native_0056cf92:
    SAHF
native_0056cf93:
    JA native_0056cf97
native_0056cf95:
    FST ST(1)
native_0056cf97:
    FSTP ST(0)
native_0056cf99:
    FLD dword ptr [EDX + ESI*0x8 + 0x34]
native_0056cf9d:
    FLD dword ptr [EDX + ESI*0x8 + 0x90]
native_0056cfa4:
    FCOM ST(1)
native_0056cfa6:
    FNSTSW AX
native_0056cfa8:
    SAHF
native_0056cfa9:
    JC native_0056cfad
native_0056cfab:
    FST ST(1)
native_0056cfad:
    FSTP ST(0)
native_0056cfaf:
    FLD dword ptr [EDX + ESI*0x8 + 0x88]
native_0056cfb6:
    FLD dword ptr [EDX + ESI*0x8 + 0x38]
native_0056cfba:
    FCOM ST(1)
native_0056cfbc:
    FNSTSW AX
native_0056cfbe:
    SAHF
native_0056cfbf:
    FXCH ST(1)
native_0056cfc1:
    JC native_0056cfc5
native_0056cfc3:
    FST ST(1)
native_0056cfc5:
    FSTP ST(0)
native_0056cfc7:
    FLD dword ptr [EDX + ESI*0x8 + 0x94]
native_0056cfce:
    FLD dword ptr [EDX + ESI*0x8 + 0x38]
native_0056cfd2:
    FCOM ST(1)
native_0056cfd4:
    FNSTSW AX
native_0056cfd6:
    SAHF
native_0056cfd7:
    FXCH ST(1)
native_0056cfd9:
    JA native_0056cfdd
native_0056cfdb:
    FST ST(1)
native_0056cfdd:
    FSTP ST(0)
native_0056cfdf:
    MOV EAX,dword ptr [EBP + -0x48]
native_0056cfe2:
    FXCH ST(5)
native_0056cfe4:
    FSUB dword ptr [EDX + ESI*0x8 + 0x60]
native_0056cfe8:
    FSTP dword ptr [EDX + ESI*0x8 + 0x80]
native_0056cfef:
    FXCH ST(2)
native_0056cff1:
    FSUB dword ptr [EDX + ESI*0x8 + 0x60]
native_0056cff5:
    FSTP dword ptr [EDX + ESI*0x8 + 0x84]
native_0056cffc:
    FXCH ST(1)
native_0056cffe:
    FSUB dword ptr [EDX + ESI*0x8 + 0x60]
native_0056d002:
    FSTP dword ptr [EDX + ESI*0x8 + 0x88]
native_0056d009:
    FXCH ST(1)
native_0056d00b:
    FADD dword ptr [EDX + ESI*0x8 + 0x60]
native_0056d00f:
    FSTP dword ptr [EDX + ESI*0x8 + 0x8c]
native_0056d016:
    FADD dword ptr [EDX + ESI*0x8 + 0x60]
native_0056d01a:
    FSTP dword ptr [EDX + ESI*0x8 + 0x90]
native_0056d021:
    FADD dword ptr [EDX + ESI*0x8 + 0x60]
native_0056d025:
    FSTP dword ptr [EDX + ESI*0x8 + 0x94]
native_0056d02c:
    FMUL dword ptr [EBP - 0x88]
native_0056d032:
    FLD dword ptr [EBP + -0x30]
native_0056d035:
    FMUL dword ptr [EBP - 0x84]
native_0056d03b:
    FADDP ST(1), ST(0)
native_0056d03d:
    FLD dword ptr [EBP + -0x34]
native_0056d040:
    FMUL dword ptr [EBP + -0x80]
native_0056d043:
    FADDP ST(1), ST(0)
native_0056d045:
    FLD dword ptr [EDX + ESI*0x8 + 0x70]
native_0056d049:
    FSUB st(0), ST(1)
native_0056d04b:
    FSTP dword ptr [EDX + ESI*0x8 + 0x78]
native_0056d04f:
    FLD dword ptr [EDX + ESI*0x8 + 0x74]
native_0056d053:
    FADDP ST(1), ST(0)
native_0056d055:
    FSTP dword ptr [EDX + ESI*0x8 + 0x7c]
native_0056d059:
    MOV EDX,dword ptr [EBP + -0x4c]
native_0056d05c:
    MOV EDX,dword ptr [EAX + EDX*0x8 + 0x90]
native_0056d063:
    FLD dword ptr [EDX + ESI*0x8 + 0x80]
native_0056d06a:
    FLD dword ptr [EDX + ESI*0x8 + 0x8c]
native_0056d071:
    FCOM ST(1)
native_0056d073:
    FNSTSW AX
native_0056d075:
    SAHF
native_0056d076:
    JC native_0056d09e
native_0056d078:
    FLD dword ptr [EDX + ESI*0x8 + 0x84]
native_0056d07f:
    FCOMP dword ptr [EDX + ESI*0x8 + 0x90]
native_0056d086:
    FNSTSW AX
native_0056d088:
    SAHF
native_0056d089:
    JA native_0056d09e
native_0056d08b:
    FLD dword ptr [EDX + ESI*0x8 + 0x88]
native_0056d092:
    FCOMP dword ptr [EDX + ESI*0x8 + 0x94]
native_0056d099:
    FNSTSW AX
native_0056d09b:
    SAHF
native_0056d09c:
    JBE native_0056d0a5
native_0056d09e:
    MOV EAX,0x1
native_0056d0a3:
    JMP native_0056d0a7
native_0056d0a5:
    XOR EAX,EAX
native_0056d0a7:
    TEST EAX,EAX
native_0056d0a9:
    JNZ native_0056d159
native_0056d0af:
    FLD dword ptr [EBP - 0xdc]
native_0056d0b5:
    FCOM ST(2)
native_0056d0b7:
    FNSTSW AX
native_0056d0b9:
    SAHF
native_0056d0ba:
    JA native_0056d0be
native_0056d0bc:
    FST ST(2)
native_0056d0be:
    FSTP ST(0)
native_0056d0c0:
    FXCH ST(1)
native_0056d0c2:
    FSTP dword ptr [EBP - 0xdc]
native_0056d0c8:
    FLD dword ptr [EBP - 0xd0]
native_0056d0ce:
    FCOM ST(1)
native_0056d0d0:
    FNSTSW AX
native_0056d0d2:
    SAHF
native_0056d0d3:
    JC native_0056d0d7
native_0056d0d5:
    FST ST(1)
native_0056d0d7:
    FSTP ST(0)
native_0056d0d9:
    FSTP dword ptr [EBP - 0xd0]
native_0056d0df:
    FLD dword ptr [EDX + ESI*0x8 + 0x84]
native_0056d0e6:
    FLD dword ptr [EBP - 0xd8]
native_0056d0ec:
    FCOM ST(1)
native_0056d0ee:
    FNSTSW AX
native_0056d0f0:
    SAHF
native_0056d0f1:
    JA native_0056d0f5
native_0056d0f3:
    FST ST(1)
native_0056d0f5:
    FXCH ST(1)
native_0056d0f7:
    FSTP dword ptr [EBP - 0xd8]
native_0056d0fd:
    FLD dword ptr [EDX + ESI*0x8 + 0x90]
native_0056d104:
    FLD dword ptr [EBP - 0xcc]
native_0056d10a:
    FCOM ST(1)
native_0056d10c:
    FNSTSW AX
native_0056d10e:
    SAHF
native_0056d10f:
    JC native_0056d113
native_0056d111:
    FST ST(1)
native_0056d113:
    FSTP ST(0)
native_0056d115:
    FSTP dword ptr [EBP - 0xcc]
native_0056d11b:
    FLD dword ptr [EDX + ESI*0x8 + 0x88]
native_0056d122:
    FLD dword ptr [EBP - 0xd4]
native_0056d128:
    FCOM ST(1)
native_0056d12a:
    FNSTSW AX
native_0056d12c:
    SAHF
native_0056d12d:
    JA native_0056d131
native_0056d12f:
    FST ST(1)
native_0056d131:
    FSTP ST(0)
native_0056d133:
    FSTP dword ptr [EBP - 0xd4]
native_0056d139:
    FLD dword ptr [EDX + ESI*0x8 + 0x94]
native_0056d140:
    FLD dword ptr [EBP - 0xc8]
native_0056d146:
    FCOM ST(1)
native_0056d148:
    FNSTSW AX
native_0056d14a:
    SAHF
native_0056d14b:
    JC native_0056d14f
native_0056d14d:
    FST ST(1)
native_0056d14f:
    FSTP ST(0)
native_0056d151:
    FST dword ptr [EBP - 0xc8]
native_0056d157:
    FXCH ST(1)
native_0056d159:
    FSTP ST(0)
native_0056d15b:
    FSTP ST(0)
native_0056d15d:
    LEA EDX,[EDI + EDI*0x1]
native_0056d160:
    ADD EDX,EDX
native_0056d162:
    LEA EAX,[EDX + EDX*0x1]
native_0056d165:
    ADD EAX,EDX
native_0056d167:
    MOV EDX,dword ptr [EBP + -0x48]
native_0056d16a:
    MOV ECX,dword ptr [EBP + -0x4c]
native_0056d16d:
    MOV EDX,dword ptr [EDX + ECX*0x8 + 0xa0]
native_0056d174:
    MOV ECX,dword ptr [EAX + EDX*0x1]
native_0056d177:
    CALL geometryPhysicalObjectsOnly
native_0056d17c:
    MOVZX EAX,AL
native_0056d180:
    TEST EAX,EAX
native_0056d182:
    JNZ native_0056d289
native_0056d188:
    MOV EDX,dword ptr [EBP + -0x48]
native_0056d18b:
    MOV ECX,dword ptr [EBP + -0x4c]
native_0056d18e:
    MOV EDX,dword ptr [EDX + ECX*0x8 + 0x90]
native_0056d195:
    FLD dword ptr [EDX + ESI*0x8 + 0x80]
native_0056d19c:
    FLD dword ptr [EDX + ESI*0x8 + 0x8c]
native_0056d1a3:
    FCOM ST(1)
native_0056d1a5:
    FNSTSW AX
native_0056d1a7:
    SAHF
native_0056d1a8:
    JC native_0056d1d0
native_0056d1aa:
    FLD dword ptr [EDX + ESI*0x8 + 0x84]
native_0056d1b1:
    FCOMP dword ptr [EDX + ESI*0x8 + 0x90]
native_0056d1b8:
    FNSTSW AX
native_0056d1ba:
    SAHF
native_0056d1bb:
    JA native_0056d1d0
native_0056d1bd:
    FLD dword ptr [EDX + ESI*0x8 + 0x88]
native_0056d1c4:
    FCOMP dword ptr [EDX + ESI*0x8 + 0x94]
native_0056d1cb:
    FNSTSW AX
native_0056d1cd:
    SAHF
native_0056d1ce:
    JBE native_0056d1d7
native_0056d1d0:
    MOV EAX,0x1
native_0056d1d5:
    JMP native_0056d1d9
native_0056d1d7:
    XOR EAX,EAX
native_0056d1d9:
    TEST EAX,EAX
native_0056d1db:
    JZ native_0056d1e6
native_0056d1dd:
    FSTP ST(1)
native_0056d1df:
    FSTP ST(0)
native_0056d1e1:
    JMP native_0056d289
native_0056d1e6:
    FLD dword ptr [EBP - 0x148]
native_0056d1ec:
    FCOM ST(2)
native_0056d1ee:
    FNSTSW AX
native_0056d1f0:
    SAHF
native_0056d1f1:
    JA native_0056d1f5
native_0056d1f3:
    FST ST(2)
native_0056d1f5:
    FSTP ST(0)
native_0056d1f7:
    MOV ECX,dword ptr [EBP + -0x60]
native_0056d1fa:
    FXCH ST(1)
native_0056d1fc:
    FSTP dword ptr [EBP - 0x148]
native_0056d202:
    FLD dword ptr [ECX]
native_0056d204:
    FCOM ST(1)
native_0056d206:
    FNSTSW AX
native_0056d208:
    SAHF
native_0056d209:
    JC native_0056d20d
native_0056d20b:
    FST ST(1)
native_0056d20d:
    FSTP ST(0)
native_0056d20f:
    FSTP dword ptr [ECX]
native_0056d211:
    FLD dword ptr [EDX + ESI*0x8 + 0x84]
native_0056d218:
    FLD dword ptr [EBP - 0x144]
native_0056d21e:
    FCOM ST(1)
native_0056d220:
    FNSTSW AX
native_0056d222:
    SAHF
native_0056d223:
    JA native_0056d227
native_0056d225:
    FST ST(1)
native_0056d227:
    FSTP ST(0)
native_0056d229:
    FSTP dword ptr [EBP - 0x144]
native_0056d22f:
    FLD dword ptr [EDX + ESI*0x8 + 0x90]
native_0056d236:
    FLD dword ptr [EBP - 0x138]
native_0056d23c:
    FCOM ST(1)
native_0056d23e:
    FNSTSW AX
native_0056d240:
    SAHF
native_0056d241:
    JC native_0056d245
native_0056d243:
    FST ST(1)
native_0056d245:
    FSTP ST(0)
native_0056d247:
    FSTP dword ptr [EBP - 0x138]
native_0056d24d:
    FLD dword ptr [EDX + ESI*0x8 + 0x88]
native_0056d254:
    FLD dword ptr [EBP - 0x140]
native_0056d25a:
    FCOM ST(1)
native_0056d25c:
    FNSTSW AX
native_0056d25e:
    SAHF
native_0056d25f:
    JA native_0056d263
native_0056d261:
    FST ST(1)
native_0056d263:
    FSTP ST(0)
native_0056d265:
    FSTP dword ptr [EBP - 0x140]
native_0056d26b:
    FLD dword ptr [EDX + ESI*0x8 + 0x94]
native_0056d272:
    FLD dword ptr [EBP - 0x134]
native_0056d278:
    FCOM ST(1)
native_0056d27a:
    FNSTSW AX
native_0056d27c:
    SAHF
native_0056d27d:
    JC native_0056d281
native_0056d27f:
    FST ST(1)
native_0056d281:
    FSTP ST(0)
native_0056d283:
    FSTP dword ptr [EBP - 0x134]
native_0056d289:
    INC EDI
native_0056d28a:
    MOV EAX,dword ptr [EBP + -0x48]
native_0056d28d:
    MOV EDX,dword ptr [EBP + -0x4c]
native_0056d290:
    CMP EDI,dword ptr [EAX + EDX*0x8 + 0x8c]
native_0056d297:
    JL native_0056cce6
native_0056d29d:
    MOV EAX,dword ptr [EBP + -0x50]
native_0056d2a0:
    INC EAX
native_0056d2a1:
    MOV EDX,dword ptr [EBP + -0x44]
native_0056d2a4:
    MOV dword ptr [EBP + -0x50],EAX
native_0056d2a7:
    CMP EAX,dword ptr [EDX + 0x1f0]
native_0056d2ad:
    JL native_0056c9fd
native_0056d2b3:
    FLD dword ptr [preparationConstant008fcb64]
native_0056d2b9:
    XOR ECX,ECX
native_0056d2bb:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056d2be:
    FLD dword ptr [preparationConstant008fcb64]
native_0056d2c4:
    MOV EDX,dword ptr [EAX + 0x1c0]
native_0056d2ca:
    TEST EDX,EDX
native_0056d2cc:
    FLD dword ptr [preparationConstant008fcb64]
native_0056d2d2:
    FLD dword ptr [preparationConstant008fcb64]
native_0056d2d8:
    JLE native_0056e2b2
native_0056d2de:
    MOV ESI,dword ptr [EAX + 0x1c4]
native_0056d2e4:
    LEA EDI,[ECX + ECX*0x1]
native_0056d2e7:
    ADD EDI,EDI
native_0056d2e9:
    ADD EDI,EDI
native_0056d2eb:
    FLD dword ptr [ESI + EDI*0x8 + 0x38]
native_0056d2ef:
    FCOM dword ptr [preparationConstant008fcb64]
native_0056d2f5:
    FNSTSW AX
native_0056d2f7:
    SAHF
native_0056d2f8:
    JZ native_0056d314
native_0056d2fa:
    FLD dword ptr [ESI + EDI*0x8 + 0x20]
native_0056d2fe:
    FMUL st(0), ST(1)
native_0056d300:
    FADDP ST(5), ST(0)
native_0056d302:
    FLD dword ptr [ESI + EDI*0x8 + 0x24]
native_0056d306:
    FMUL st(0), ST(1)
native_0056d308:
    FADDP ST(4), ST(0)
native_0056d30a:
    FLD dword ptr [ESI + EDI*0x8 + 0x28]
native_0056d30e:
    FMUL st(0), ST(1)
native_0056d310:
    FADDP ST(3), ST(0)
native_0056d312:
    FADD ST(1), ST(0)
native_0056d314:
    FSTP ST(0)
native_0056d316:
    INC ECX
native_0056d317:
    CMP ECX,EDX
native_0056d319:
    JL native_0056d2e4
native_0056d31b:
    FCOM dword ptr [preparationConstant008fcb64]
native_0056d321:
    FNSTSW AX
native_0056d323:
    SAHF
native_0056d324:
    JZ native_0056e2b2
native_0056d32a:
    FXCH ST(3)
native_0056d32c:
    FSTP dword ptr [EBP + -0x30]
native_0056d32f:
    MOV ESI,dword ptr [EBP + -0x44]
native_0056d332:
    FXCH ST(2)
native_0056d334:
    FSTP dword ptr [EBP + -0x34]
native_0056d337:
    FSTP dword ptr [EBP + -0x38]
native_0056d33a:
    FSTP dword ptr [EBP + -0x3c]
native_0056d33d:
    FLD dword ptr [EBP - 0x16c]
native_0056d343:
    FLD dword ptr [EBP - 0x174]
native_0056d349:
    FLD ST(0)
native_0056d34b:
    FMUL st(0), ST(2)
native_0056d34d:
    FLD dword ptr [EBP - 0x178]
native_0056d353:
    FLD ST(0)
native_0056d355:
    FLD dword ptr [EBP - 0x168]
native_0056d35b:
    FMUL ST(1), ST(0)
native_0056d35d:
    FXCH ST(1)
native_0056d35f:
    FSTP dword ptr [EBP + -0x40]
native_0056d362:
    FLD dword ptr [EBP - 0x15c]
native_0056d368:
    FMUL ST(5), ST(0)
native_0056d36a:
    FXCH ST(5)
native_0056d36c:
    FST dword ptr [EBP + -0x58]
native_0056d36f:
    FLD dword ptr [EBP - 0x170]
native_0056d375:
    FLD ST(0)
native_0056d377:
    FMULP ST(3), ST(0)
native_0056d379:
    FLD dword ptr [EBP - 0x160]
native_0056d37f:
    FMUL ST(3), ST(0)
native_0056d381:
    FXCH ST(3)
native_0056d383:
    FSTP dword ptr [EBP + -0x5c]
native_0056d386:
    FMULP ST(1), ST(0)
native_0056d388:
    FLD dword ptr [EBP - 0x164]
native_0056d38e:
    FLD ST(0)
native_0056d390:
    FMUL st(0), ST(7)
native_0056d392:
    FMULP ST(4), ST(0)
native_0056d394:
    FMUL ST(5), ST(0)
native_0056d396:
    FXCH ST(2)
native_0056d398:
    FMUL st(0), ST(5)
native_0056d39a:
    FXCH ST(5)
native_0056d39c:
    FSTP dword ptr [EBP + -0x68]
native_0056d39f:
    FLD dword ptr [EBP - 0x158]
native_0056d3a5:
    FMUL ST(4), ST(0)
native_0056d3a7:
    FMUL dword ptr [EBP + -0x40]
native_0056d3aa:
    FADDP ST(5), ST(0)
native_0056d3ac:
    FADDP ST(4), ST(0)
native_0056d3ae:
    FXCH ST(3)
native_0056d3b0:
    FSUB dword ptr [EBP + -0x5c]
native_0056d3b3:
    FSUBRP ST(2), ST(0)
native_0056d3b5:
    FSUBP ST(1), ST(0)
native_0056d3b7:
    FLD ST(2)
native_0056d3b9:
    FMUL st(0), ST(2)
native_0056d3bb:
    FLD dword ptr [EBP - 0x168]
native_0056d3c1:
    FLD ST(0)
native_0056d3c3:
    FLD dword ptr [EBP - 0x158]
native_0056d3c9:
    FMUL ST(1), ST(0)
native_0056d3cb:
    FXCH ST(3)
native_0056d3cd:
    FSUBP ST(1), ST(0)
native_0056d3cf:
    FDIV st(0), ST(3)
native_0056d3d1:
    FSTP dword ptr [EBP + -0x5c]
native_0056d3d4:
    FLD dword ptr [EBP - 0x174]
native_0056d3da:
    FCHS
native_0056d3dc:
    FMUL st(0), ST(2)
native_0056d3de:
    FLD dword ptr [EBP - 0x170]
native_0056d3e4:
    FMUL ST(6), ST(0)
native_0056d3e6:
    FXCH ST(6)
native_0056d3e8:
    FADDP ST(1), ST(0)
native_0056d3ea:
    FDIV st(0), ST(3)
native_0056d3ec:
    FXCH ST(1)
native_0056d3ee:
    FMUL st(0), ST(5)
native_0056d3f0:
    FXCH ST(1)
native_0056d3f2:
    FSTP dword ptr [EBP + -0x2c]
native_0056d3f5:
    FLD dword ptr [EBP + -0x68]
native_0056d3f8:
    FSUBRP ST(1), ST(0)
native_0056d3fa:
    FDIV st(0), ST(2)
native_0056d3fc:
    FSTP dword ptr [EBP + -0x68]
native_0056d3ff:
    FLD dword ptr [EBP - 0x16c]
native_0056d405:
    FLD ST(0)
native_0056d407:
    FCHS
native_0056d409:
    FMUL st(0), ST(2)
native_0056d40b:
    FLD dword ptr [EBP - 0x160]
native_0056d411:
    FLD ST(0)
native_0056d413:
    FMUL st(0), ST(6)
native_0056d415:
    FADDP ST(2), ST(0)
native_0056d417:
    FXCH ST(1)
native_0056d419:
    FDIV st(0), ST(4)
native_0056d41b:
    FLD ST(1)
native_0056d41d:
    FXCH ST(1)
native_0056d41f:
    FSTP dword ptr [EBP + -0x28]
native_0056d422:
    FMUL st(0), ST(6)
native_0056d424:
    FXCH ST(2)
native_0056d426:
    FMUL ST(6), ST(0)
native_0056d428:
    FLD dword ptr [EBP - 0x178]
native_0056d42e:
    FMUL ST(4), ST(0)
native_0056d430:
    FXCH ST(3)
native_0056d432:
    FSUBP ST(4), ST(0)
native_0056d434:
    FXCH ST(3)
native_0056d436:
    FDIV st(0), ST(4)
native_0056d438:
    FXCH ST(2)
native_0056d43a:
    FCHS
native_0056d43c:
    FMUL ST(5), ST(0)
native_0056d43e:
    FXCH ST(6)
native_0056d440:
    FADDP ST(5), ST(0)
native_0056d442:
    FXCH ST(3)
native_0056d444:
    FDIV ST(4), ST(0)
native_0056d446:
    FXCH ST(4)
native_0056d448:
    FSTP dword ptr [EBP + -0x24]
native_0056d44b:
    FLD dword ptr [EBP - 0x168]
native_0056d451:
    FMUL st(0), ST(3)
native_0056d453:
    FLD dword ptr [EBP + -0x58]
native_0056d456:
    FSUBRP ST(1), ST(0)
native_0056d458:
    FDIV st(0), ST(4)
native_0056d45a:
    FST dword ptr [EBP + -0x58]
native_0056d45d:
    FLD dword ptr [EBP - 0x174]
native_0056d463:
    FMUL ST(4), ST(0)
native_0056d465:
    FMULP ST(3), ST(0)
native_0056d467:
    FXCH ST(5)
native_0056d469:
    FMUL dword ptr [EBP - 0x15c]
native_0056d46f:
    FADDP ST(3), ST(0)
native_0056d471:
    FXCH ST(2)
native_0056d473:
    FDIV st(0), ST(3)
native_0056d475:
    FST dword ptr [EBP + -0x20]
native_0056d478:
    FLD dword ptr [EBP + -0x40]
native_0056d47b:
    FSUBRP ST(2), ST(0)
native_0056d47d:
    FXCH ST(3)
native_0056d47f:
    FDIVP ST(1), ST(0)
native_0056d481:
    FST dword ptr [EBP + -0x40]
native_0056d484:
    FLD dword ptr [EBP - 0x150]
native_0056d48a:
    FCHS
native_0056d48c:
    FLD dword ptr [EBP - 0x14c]
native_0056d492:
    FCHS
native_0056d494:
    FLD ST(0)
native_0056d496:
    FMULP ST(6), ST(0)
native_0056d498:
    FLD ST(1)
native_0056d49a:
    FLD dword ptr [EBP + -0x28]
native_0056d49d:
    FMUL ST(1), ST(0)
native_0056d49f:
    FXCH ST(1)
native_0056d4a1:
    FADDP ST(7), ST(0)
native_0056d4a3:
    FLD dword ptr [EBP + -0x5c]
native_0056d4a6:
    FCHS
native_0056d4a8:
    FMUL dword ptr [EBP - 0x154]
native_0056d4ae:
    FADDP ST(7), ST(0)
native_0056d4b0:
    FLD ST(1)
native_0056d4b2:
    FMULP ST(6), ST(0)
native_0056d4b4:
    FLD ST(2)
native_0056d4b6:
    FMUL st(0), ST(5)
native_0056d4b8:
    FADDP ST(6), ST(0)
native_0056d4ba:
    FXCH ST(3)
native_0056d4bc:
    FMULP ST(1), ST(0)
native_0056d4be:
    FLD dword ptr [EBP + -0x2c]
native_0056d4c1:
    FCHS
native_0056d4c3:
    FMUL dword ptr [EBP - 0x154]
native_0056d4c9:
    FADDP ST(5), ST(0)
native_0056d4cb:
    FXCH ST(1)
native_0056d4cd:
    FMUL dword ptr [EBP + -0x24]
native_0056d4d0:
    FADDP ST(1), ST(0)
native_0056d4d2:
    FLD dword ptr [EBP + -0x68]
native_0056d4d5:
    FCHS
native_0056d4d7:
    FMUL dword ptr [EBP - 0x154]
native_0056d4dd:
    FADDP ST(1), ST(0)
native_0056d4df:
    FSTP dword ptr [EBP + -0x1c]
native_0056d4e2:
    FLD dword ptr [EBP + -0x30]
native_0056d4e5:
    FLD dword ptr [EBP + -0x34]
native_0056d4e8:
    FDIV ST(1), ST(0)
native_0056d4ea:
    FLD dword ptr [EBP + -0x38]
native_0056d4ed:
    FDIV st(0), ST(1)
native_0056d4ef:
    FLD dword ptr [EBP + -0x3c]
native_0056d4f2:
    FDIVRP ST(2), ST(0)
native_0056d4f4:
    FXCH ST(2)
native_0056d4f6:
    FST dword ptr [EBP - 0x1b4]
native_0056d4fc:
    FXCH ST(2)
native_0056d4fe:
    FST dword ptr [EBP - 0x1b0]
native_0056d504:
    FXCH ST(1)
native_0056d506:
    FST dword ptr [EBP - 0x1ac]
native_0056d50c:
    FXCH ST(3)
native_0056d50e:
    FMULP ST(1), ST(0)
native_0056d510:
    FXCH ST(2)
native_0056d512:
    FMUL dword ptr [EBP + -0x58]
native_0056d515:
    FADDP ST(5), ST(0)
native_0056d517:
    FXCH ST(1)
native_0056d519:
    FADDP ST(4), ST(0)
native_0056d51b:
    FMUL dword ptr [EBP + -0x5c]
native_0056d51e:
    FADDP ST(3), ST(0)
native_0056d520:
    FXCH ST(2)
native_0056d522:
    FSTP dword ptr [EBP - 0x25c]
native_0056d528:
    FLD dword ptr [EBP - 0x1ac]
native_0056d52e:
    FMUL dword ptr [EBP + -0x20]
native_0056d531:
    FADDP ST(1), ST(0)
native_0056d533:
    FLD dword ptr [EBP - 0x1b0]
native_0056d539:
    FMULP ST(2), ST(0)
native_0056d53b:
    FADDP ST(1), ST(0)
native_0056d53d:
    FLD dword ptr [EBP - 0x1b4]
native_0056d543:
    FMUL dword ptr [EBP + -0x2c]
native_0056d546:
    FADDP ST(1), ST(0)
native_0056d548:
    FSTP dword ptr [EBP - 0x258]
native_0056d54e:
    FLD dword ptr [EBP - 0x1ac]
native_0056d554:
    FMUL dword ptr [EBP + -0x40]
native_0056d557:
    FLD dword ptr [EBP + -0x1c]
native_0056d55a:
    FADDP ST(1), ST(0)
native_0056d55c:
    FLD dword ptr [EBP - 0x1b0]
native_0056d562:
    FMUL dword ptr [EBP + -0x24]
native_0056d565:
    FADDP ST(1), ST(0)
native_0056d567:
    FLD dword ptr [EBP - 0x1b4]
native_0056d56d:
    FMUL dword ptr [EBP + -0x68]
native_0056d570:
    FADDP ST(1), ST(0)
native_0056d572:
    FSTP dword ptr [EBP - 0x254]
native_0056d578:
    MOV EAX,dword ptr [EBP - 0x25c]
native_0056d57e:
    MOV dword ptr [ESI + 0x198],EAX
native_0056d584:
    MOV EDX,dword ptr [EBP - 0x258]
native_0056d58a:
    MOV dword ptr [ESI + 0x19c],EDX
native_0056d590:
    MOV ECX,dword ptr [EBP - 0x254]
native_0056d596:
    MOV dword ptr [ESI + 0x1a0],ECX
native_0056d59c:
    FLD dword ptr [preparationConstant008fcb78]
native_0056d5a2:
    FLD dword ptr [EBP - 0x148]
native_0056d5a8:
    MOV EDX,dword ptr [EBP + -0x60]
native_0056d5ab:
    FCOMP dword ptr [EDX]
native_0056d5ad:
    FNSTSW AX
native_0056d5af:
    SAHF
native_0056d5b0:
    JA native_0056d5d4
native_0056d5b2:
    FLD dword ptr [EBP - 0x144]
native_0056d5b8:
    FCOMP dword ptr [EBP - 0x138]
native_0056d5be:
    FNSTSW AX
native_0056d5c0:
    SAHF
native_0056d5c1:
    JA native_0056d5d4
native_0056d5c3:
    FLD dword ptr [EBP - 0x140]
native_0056d5c9:
    FCOMP dword ptr [EBP - 0x134]
native_0056d5cf:
    FNSTSW AX
native_0056d5d1:
    SAHF
native_0056d5d2:
    JBE native_0056d5db
native_0056d5d4:
    MOV EAX,0x1
native_0056d5d9:
    JMP native_0056d5dd
native_0056d5db:
    XOR EAX,EAX
native_0056d5dd:
    FLD dword ptr [EBP - 0x150]
native_0056d5e3:
    TEST EAX,EAX
native_0056d5e5:
    JZ native_0056d5f7
native_0056d5e7:
    FSUB dword ptr [EBP - 0xd8]
native_0056d5ed:
    MOV EAX,ESI
native_0056d5ef:
    FSTP dword ptr [EAX + 0x55c]
native_0056d5f5:
    JMP native_0056d605
native_0056d5f7:
    FSUB dword ptr [EBP - 0x144]
native_0056d5fd:
    MOV EAX,ESI
native_0056d5ff:
    FSTP dword ptr [EAX + 0x55c]
native_0056d605:
    FLD dword ptr [EBP - 0xdc]
native_0056d60b:
    FLD dword ptr [EBP - 0xd0]
native_0056d611:
    FADD st(0), ST(1)
native_0056d613:
    FMUL st(0), ST(2)
native_0056d615:
    FSUBR ST(1), ST(0)
native_0056d617:
    FLD dword ptr [EBP - 0xd8]
native_0056d61d:
    FLD dword ptr [EBP - 0xcc]
native_0056d623:
    FADD st(0), ST(1)
native_0056d625:
    FMUL st(0), ST(4)
native_0056d627:
    FSUBR ST(1), ST(0)
native_0056d629:
    FLD dword ptr [EBP - 0xd4]
native_0056d62f:
    FLD dword ptr [EBP - 0xc8]
native_0056d635:
    FADD st(0), ST(1)
native_0056d637:
    FMULP ST(6), ST(0)
native_0056d639:
    FSUBR st(0), ST(5)
native_0056d63b:
    FXCH ST(3)
native_0056d63d:
    FSTP dword ptr [EBP + -0x1c]
native_0056d640:
    FSTP dword ptr [EBP + -0x20]
native_0056d643:
    FXCH ST(3)
native_0056d645:
    FSTP dword ptr [EBP + -0x24]
native_0056d648:
    FXCH ST(1)
native_0056d64a:
    FSTP dword ptr [EBP + -0x5c]
native_0056d64d:
    FXCH ST(1)
native_0056d64f:
    FSTP dword ptr [EBP + -0x58]
native_0056d652:
    FSTP dword ptr [EBP + -0x68]
native_0056d655:
    FLD dword ptr [EBP - 0x168]
native_0056d65b:
    FLD dword ptr [EBP - 0x178]
native_0056d661:
    FMUL st(0), ST(1)
native_0056d663:
    FST dword ptr [EBP + -0x28]
native_0056d666:
    FLD dword ptr [EBP - 0x16c]
native_0056d66c:
    FLD ST(0)
native_0056d66e:
    FMUL dword ptr [EBP - 0x15c]
native_0056d674:
    FST dword ptr [EBP + -0x2c]
native_0056d677:
    FLD dword ptr [EBP - 0x174]
native_0056d67d:
    FLD ST(0)
native_0056d67f:
    FMUL dword ptr [EBP - 0x164]
native_0056d685:
    FST dword ptr [EBP + -0x30]
native_0056d688:
    FLD dword ptr [EBP - 0x158]
native_0056d68e:
    FMULP ST(5), ST(0)
native_0056d690:
    FLD dword ptr [EBP - 0x160]
native_0056d696:
    FLD ST(0)
native_0056d698:
    FMULP ST(2), ST(0)
native_0056d69a:
    FXCH ST(1)
native_0056d69c:
    FADDP ST(5), ST(0)
native_0056d69e:
    FLD dword ptr [EBP - 0x170]
native_0056d6a4:
    FLD ST(0)
native_0056d6a6:
    FMULP ST(4), ST(0)
native_0056d6a8:
    FXCH ST(3)
native_0056d6aa:
    FADDP ST(5), ST(0)
native_0056d6ac:
    FXCH ST(2)
native_0056d6ae:
    FMUL st(0), ST(5)
native_0056d6b0:
    FMULP ST(2), ST(0)
native_0056d6b2:
    FXCH ST(1)
native_0056d6b4:
    FSUBP ST(3), ST(0)
native_0056d6b6:
    FLD ST(0)
native_0056d6b8:
    FMULP ST(2), ST(0)
native_0056d6ba:
    FLD dword ptr [EBP - 0x158]
native_0056d6c0:
    FMUL ST(2), ST(0)
native_0056d6c2:
    FXCH ST(2)
native_0056d6c4:
    FSUBP ST(3), ST(0)
native_0056d6c6:
    FLD dword ptr [EBP - 0x164]
native_0056d6cc:
    FLD ST(0)
native_0056d6ce:
    FLD ST(5)
native_0056d6d0:
    FLD dword ptr [EBP - 0x15c]
native_0056d6d6:
    FMUL ST(2), ST(0)
native_0056d6d8:
    FXCH ST(1)
native_0056d6da:
    FMUL st(0), ST(5)
native_0056d6dc:
    FXCH ST(2)
native_0056d6de:
    FMUL dword ptr [EBP - 0x178]
native_0056d6e4:
    FSUBP ST(6), ST(0)
native_0056d6e6:
    FLD ST(0)
native_0056d6e8:
    FMUL st(0), ST(3)
native_0056d6ea:
    FSUBP ST(2), ST(0)
native_0056d6ec:
    FXCH ST(1)
native_0056d6ee:
    FDIV st(0), ST(5)
native_0056d6f0:
    FST dword ptr [EBP + -0x34]
native_0056d6f3:
    FXCH ST(3)
native_0056d6f5:
    FCHS
native_0056d6f7:
    FXCH ST(3)
native_0056d6f9:
    FSTP dword ptr [EBP - 0x29c]
native_0056d6ff:
    FXCH ST(2)
native_0056d701:
    FMUL st(0), ST(3)
native_0056d703:
    FLD dword ptr [EBP - 0x170]
native_0056d709:
    FMUL ST(3), ST(0)
native_0056d70b:
    FXCH ST(3)
native_0056d70d:
    FADDP ST(1), ST(0)
native_0056d70f:
    FDIV st(0), ST(4)
native_0056d711:
    FXCH ST(2)
native_0056d713:
    FMUL ST(5), ST(0)
native_0056d715:
    FXCH ST(2)
native_0056d717:
    FST dword ptr [EBP + -0x38]
native_0056d71a:
    MOV EDX,dword ptr [EBP - 0x29c]
native_0056d720:
    FSTP dword ptr [EBP - 0x298]
native_0056d726:
    MOV ECX,dword ptr [EBP - 0x298]
native_0056d72c:
    FLD dword ptr [EBP + -0x30]
native_0056d72f:
    FSUBRP ST(5), ST(0)
native_0056d731:
    FXCH ST(3)
native_0056d733:
    FDIV ST(4), ST(0)
native_0056d735:
    FXCH ST(4)
native_0056d737:
    FST dword ptr [EBP + -0x30]
native_0056d73a:
    FSTP dword ptr [EBP - 0x294]
native_0056d740:
    FLD dword ptr [EBP - 0x16c]
native_0056d746:
    FLD ST(0)
native_0056d748:
    FCHS
native_0056d74a:
    FMUL st(0), ST(3)
native_0056d74c:
    MOV ESI,dword ptr [EBP - 0x294]
native_0056d752:
    FLD dword ptr [EBP - 0x160]
native_0056d758:
    FLD ST(0)
native_0056d75a:
    FMUL st(0), ST(6)
native_0056d75c:
    FADDP ST(2), ST(0)
native_0056d75e:
    FXCH ST(1)
native_0056d760:
    FDIV st(0), ST(6)
native_0056d762:
    FLD ST(1)
native_0056d764:
    FXCH ST(1)
native_0056d766:
    FST dword ptr [EBP + -0x3c]
native_0056d769:
    FXCH ST(1)
native_0056d76b:
    FMUL st(0), ST(4)
native_0056d76d:
    FXCH ST(3)
native_0056d76f:
    FMUL ST(4), ST(0)
native_0056d771:
    FXCH ST(1)
native_0056d773:
    FSTP dword ptr [EBP - 0x290]
native_0056d779:
    MOV EDI,dword ptr [EBP - 0x290]
native_0056d77f:
    FLD dword ptr [EBP - 0x178]
native_0056d785:
    FMUL ST(5), ST(0)
native_0056d787:
    FXCH ST(3)
native_0056d789:
    FSUBP ST(5), ST(0)
native_0056d78b:
    FXCH ST(4)
native_0056d78d:
    FDIV st(0), ST(6)
native_0056d78f:
    FXCH ST(2)
native_0056d791:
    FCHS
native_0056d793:
    FMUL ST(5), ST(0)
native_0056d795:
    FXCH ST(2)
native_0056d797:
    FST dword ptr [EBP - 0x28c]
native_0056d79d:
    FXCH ST(3)
native_0056d79f:
    FADDP ST(5), ST(0)
native_0056d7a1:
    FXCH ST(4)
native_0056d7a3:
    FDIV st(0), ST(5)
native_0056d7a5:
    FST dword ptr [EBP - 0x288]
native_0056d7ab:
    MOV EAX,dword ptr [EBP - 0x28c]
native_0056d7b1:
    FLD dword ptr [EBP - 0x168]
native_0056d7b7:
    FMUL st(0), ST(5)
native_0056d7b9:
    FLD dword ptr [EBP + -0x2c]
native_0056d7bc:
    FSUBRP ST(1), ST(0)
native_0056d7be:
    FDIV st(0), ST(6)
native_0056d7c0:
    FST dword ptr [EBP - 0x284]
native_0056d7c6:
    FXCH ST(2)
native_0056d7c8:
    FMUL dword ptr [EBP - 0x15c]
native_0056d7ce:
    FLD dword ptr [EBP - 0x174]
native_0056d7d4:
    FMUL ST(6), ST(0)
native_0056d7d6:
    FXCH ST(6)
native_0056d7d8:
    FADDP ST(1), ST(0)
native_0056d7da:
    FDIV st(0), ST(6)
native_0056d7dc:
    FXCH ST(5)
native_0056d7de:
    FMULP ST(4), ST(0)
native_0056d7e0:
    FXCH ST(4)
native_0056d7e2:
    FST dword ptr [EBP - 0x280]
native_0056d7e8:
    FLD dword ptr [EBP + -0x28]
native_0056d7eb:
    FSUBRP ST(4), ST(0)
native_0056d7ed:
    FXCH ST(5)
native_0056d7ef:
    FDIVP ST(3), ST(0)
native_0056d7f1:
    FXCH ST(2)
native_0056d7f3:
    FST dword ptr [EBP - 0x27c]
native_0056d7f9:
    FLD dword ptr [EBP - 0x150]
native_0056d7ff:
    FLD dword ptr [EBP + -0x34]
native_0056d802:
    FCHS
native_0056d804:
    FXCH ST(1)
native_0056d806:
    FMUL ST(3), ST(0)
native_0056d808:
    FXCH ST(1)
native_0056d80a:
    FMUL dword ptr [EBP - 0x154]
native_0056d810:
    FXCH ST(1)
native_0056d812:
    FMUL ST(5), ST(0)
native_0056d814:
    FLD dword ptr [EBP + -0x3c]
native_0056d817:
    FMULP ST(1), ST(0)
native_0056d819:
    FSUBP ST(1), ST(0)
native_0056d81b:
    FLD dword ptr [EBP - 0x14c]
native_0056d821:
    FMUL ST(4), ST(0)
native_0056d823:
    FXCH ST(4)
native_0056d825:
    FSUBP ST(1), ST(0)
native_0056d827:
    FSTP dword ptr [EBP - 0x278]
native_0056d82d:
    FXCH ST(2)
native_0056d82f:
    FMUL ST(4), ST(0)
native_0056d831:
    FMULP ST(2), ST(0)
native_0056d833:
    FLD dword ptr [EBP + -0x38]
native_0056d836:
    FCHS
native_0056d838:
    FMUL dword ptr [EBP - 0x154]
native_0056d83e:
    FSUBRP ST(1), ST(0)
native_0056d840:
    FSUBRP ST(3), ST(0)
native_0056d842:
    FXCH ST(2)
native_0056d844:
    FSTP dword ptr [EBP - 0x274]
native_0056d84a:
    FLD dword ptr [EBP + -0x30]
native_0056d84d:
    FCHS
native_0056d84f:
    FMUL dword ptr [EBP - 0x154]
native_0056d855:
    FSUBRP ST(1), ST(0)
native_0056d857:
    FSUBRP ST(1), ST(0)
native_0056d859:
    FSTP dword ptr [EBP - 0x270]
native_0056d85f:
    MOV dword ptr [EBP - 0x350],EDX
native_0056d865:
    MOV dword ptr [EBP - 0x34c],ECX
native_0056d86b:
    MOV dword ptr [EBP - 0x348],ESI
native_0056d871:
    MOV dword ptr [EBP - 0x344],EDI
native_0056d877:
    MOV dword ptr [EBP - 0x340],EAX
native_0056d87d:
    MOV EAX,dword ptr [EBP - 0x288]
native_0056d883:
    MOV dword ptr [EBP - 0x33c],EAX
native_0056d889:
    MOV EAX,dword ptr [EBP - 0x284]
native_0056d88f:
    MOV dword ptr [EBP - 0x338],EAX
native_0056d895:
    MOV EAX,dword ptr [EBP - 0x280]
native_0056d89b:
    MOV dword ptr [EBP - 0x334],EAX
native_0056d8a1:
    MOV EAX,dword ptr [EBP - 0x27c]
native_0056d8a7:
    MOV dword ptr [EBP - 0x330],EAX
native_0056d8ad:
    FLD dword ptr [EBP + -0x5c]
native_0056d8b0:
    FCOMP dword ptr [EBP + -0x58]
native_0056d8b3:
    FNSTSW AX
native_0056d8b5:
    SAHF
native_0056d8b6:
    FLD dword ptr [EBP + -0x24]
native_0056d8b9:
    FLD dword ptr [EBP + -0x20]
native_0056d8bc:
    FLD dword ptr [EBP + -0x1c]
native_0056d8bf:
    JC native_0056d9af
native_0056d8c5:
    FLD dword ptr [EBP + -0x5c]
native_0056d8c8:
    FCOMP dword ptr [EBP + -0x68]
native_0056d8cb:
    FNSTSW AX
native_0056d8cd:
    SAHF
native_0056d8ce:
    JC native_0056d9af
native_0056d8d4:
    FLD dword ptr [EBP + -0x5c]
native_0056d8d7:
    XOR EAX,EAX
native_0056d8d9:
    MOV EDI,dword ptr [EBP + -0x44]
native_0056d8dc:
    FST dword ptr [EBP - 0x364]
native_0056d8e2:
    MOV dword ptr [EBP - 0x360],EAX
native_0056d8e8:
    MOV dword ptr [EBP - 0x35c],EAX
native_0056d8ee:
    FLD dword ptr [EBP - 0x350]
native_0056d8f4:
    FLD dword ptr [EBP - 0x344]
native_0056d8fa:
    FXCH ST(2)
native_0056d8fc:
    FMULP ST(1), ST(0)
native_0056d8fe:
    FLD dword ptr [EBP - 0x338]
native_0056d904:
    FXCH ST(2)
native_0056d906:
    FMUL dword ptr [EBP - 0x360]
native_0056d90c:
    FADDP ST(1), ST(0)
native_0056d90e:
    FXCH ST(1)
native_0056d910:
    FMUL dword ptr [EBP - 0x35c]
native_0056d916:
    FADDP ST(1), ST(0)
native_0056d918:
    FSTP dword ptr [EBP - 0x388]
native_0056d91e:
    FLD dword ptr [EBP - 0x34c]
native_0056d924:
    FLD dword ptr [EBP - 0x340]
native_0056d92a:
    FLD dword ptr [EBP - 0x334]
native_0056d930:
    FXCH ST(2)
native_0056d932:
    FMUL dword ptr [EBP - 0x364]
native_0056d938:
    FXCH ST(1)
native_0056d93a:
    FMUL dword ptr [EBP - 0x360]
native_0056d940:
    FADDP ST(1), ST(0)
native_0056d942:
    FXCH ST(1)
native_0056d944:
    FMUL dword ptr [EBP - 0x35c]
native_0056d94a:
    FADDP ST(1), ST(0)
native_0056d94c:
    FSTP dword ptr [EBP - 0x384]
native_0056d952:
    FLD dword ptr [EBP - 0x348]
native_0056d958:
    FLD dword ptr [EBP - 0x33c]
native_0056d95e:
    FLD dword ptr [EBP - 0x330]
native_0056d964:
    FXCH ST(2)
native_0056d966:
    FMUL dword ptr [EBP - 0x364]
native_0056d96c:
    FXCH ST(1)
native_0056d96e:
    FMUL dword ptr [EBP - 0x360]
native_0056d974:
    FADDP ST(1), ST(0)
native_0056d976:
    FXCH ST(1)
native_0056d978:
    FMUL dword ptr [EBP - 0x35c]
native_0056d97e:
    FADDP ST(1), ST(0)
native_0056d980:
    FSTP dword ptr [EBP - 0x380]
native_0056d986:
    MOV EDX,dword ptr [EBP - 0x388]
native_0056d98c:
    MOV dword ptr [EDI + 0x1a4],EDX
native_0056d992:
    MOV ECX,dword ptr [EBP - 0x384]
native_0056d998:
    MOV dword ptr [EDI + 0x1a8],ECX
native_0056d99e:
    MOV ESI,dword ptr [EBP - 0x380]
native_0056d9a4:
    MOV dword ptr [EDI + 0x1ac],ESI
native_0056d9aa:
    JMP native_0056db7c
native_0056d9af:
    FLD dword ptr [EBP + -0x58]
native_0056d9b2:
    FCOMP dword ptr [EBP + -0x5c]
native_0056d9b5:
    FNSTSW AX
native_0056d9b7:
    SAHF
native_0056d9b8:
    JC native_0056daa8
native_0056d9be:
    FLD dword ptr [EBP + -0x58]
native_0056d9c1:
    FCOMP dword ptr [EBP + -0x68]
native_0056d9c4:
    FNSTSW AX
native_0056d9c6:
    SAHF
native_0056d9c7:
    JC native_0056daa8
native_0056d9cd:
    XOR EAX,EAX
native_0056d9cf:
    MOV EDI,dword ptr [EBP + -0x44]
native_0056d9d2:
    MOV dword ptr [EBP - 0x2b4],EAX
native_0056d9d8:
    FLD dword ptr [EBP + -0x58]
native_0056d9db:
    FST dword ptr [EBP - 0x2b0]
native_0056d9e1:
    MOV dword ptr [EBP - 0x2ac],EAX
native_0056d9e7:
    FLD dword ptr [EBP - 0x350]
native_0056d9ed:
    FLD dword ptr [EBP - 0x344]
native_0056d9f3:
    FLD dword ptr [EBP - 0x338]
native_0056d9f9:
    FXCH ST(3)
native_0056d9fb:
    FMULP ST(1), ST(0)
native_0056d9fd:
    FXCH ST(1)
native_0056d9ff:
    FMUL dword ptr [EBP - 0x2b4]
native_0056da05:
    FADDP ST(1), ST(0)
native_0056da07:
    FXCH ST(1)
native_0056da09:
    FMUL dword ptr [EBP - 0x2ac]
native_0056da0f:
    FADDP ST(1), ST(0)
native_0056da11:
    FSTP dword ptr [EBP - 0x370]
native_0056da17:
    FLD dword ptr [EBP - 0x34c]
native_0056da1d:
    FLD dword ptr [EBP - 0x340]
native_0056da23:
    FLD dword ptr [EBP - 0x334]
native_0056da29:
    FXCH ST(2)
native_0056da2b:
    FMUL dword ptr [EBP - 0x2b4]
native_0056da31:
    FXCH ST(1)
native_0056da33:
    FMUL dword ptr [EBP - 0x2b0]
native_0056da39:
    FADDP ST(1), ST(0)
native_0056da3b:
    FXCH ST(1)
native_0056da3d:
    FMUL dword ptr [EBP - 0x2ac]
native_0056da43:
    FADDP ST(1), ST(0)
native_0056da45:
    FSTP dword ptr [EBP - 0x36c]
native_0056da4b:
    FLD dword ptr [EBP - 0x348]
native_0056da51:
    FLD dword ptr [EBP - 0x33c]
native_0056da57:
    FLD dword ptr [EBP - 0x330]
native_0056da5d:
    FXCH ST(2)
native_0056da5f:
    FMUL dword ptr [EBP - 0x2b4]
native_0056da65:
    FXCH ST(1)
native_0056da67:
    FMUL dword ptr [EBP - 0x2b0]
native_0056da6d:
    FADDP ST(1), ST(0)
native_0056da6f:
    FXCH ST(1)
native_0056da71:
    FMUL dword ptr [EBP - 0x2ac]
native_0056da77:
    FADDP ST(1), ST(0)
native_0056da79:
    FSTP dword ptr [EBP - 0x368]
native_0056da7f:
    MOV EDX,dword ptr [EBP - 0x370]
native_0056da85:
    MOV dword ptr [EDI + 0x1a4],EDX
native_0056da8b:
    MOV ECX,dword ptr [EBP - 0x36c]
native_0056da91:
    MOV dword ptr [EDI + 0x1a8],ECX
native_0056da97:
    MOV ESI,dword ptr [EBP - 0x368]
native_0056da9d:
    MOV dword ptr [EDI + 0x1ac],ESI
native_0056daa3:
    JMP native_0056db7c
native_0056daa8:
    XOR EAX,EAX
native_0056daaa:
    MOV EDI,dword ptr [EBP + -0x44]
native_0056daad:
    MOV dword ptr [EBP - 0x1c0],EAX
native_0056dab3:
    MOV dword ptr [EBP - 0x1bc],EAX
native_0056dab9:
    FLD dword ptr [EBP + -0x68]
native_0056dabc:
    FST dword ptr [EBP - 0x1b8]
native_0056dac2:
    FLD dword ptr [EBP - 0x350]
native_0056dac8:
    FLD dword ptr [EBP - 0x344]
native_0056dace:
    FLD dword ptr [EBP - 0x338]
native_0056dad4:
    FMULP ST(3), ST(0)
native_0056dad6:
    FXCH ST(1)
native_0056dad8:
    FMUL dword ptr [EBP - 0x1c0]
native_0056dade:
    FXCH ST(1)
native_0056dae0:
    FMUL dword ptr [EBP - 0x1bc]
native_0056dae6:
    FADDP ST(1), ST(0)
native_0056dae8:
    FADDP ST(1), ST(0)
native_0056daea:
    FSTP dword ptr [EBP - 0x2a8]
native_0056daf0:
    FLD dword ptr [EBP - 0x34c]
native_0056daf6:
    FLD dword ptr [EBP - 0x340]
native_0056dafc:
    FLD dword ptr [EBP - 0x334]
native_0056db02:
    FXCH ST(2)
native_0056db04:
    FMUL dword ptr [EBP - 0x1c0]
native_0056db0a:
    FXCH ST(1)
native_0056db0c:
    FMUL dword ptr [EBP - 0x1bc]
native_0056db12:
    FADDP ST(1), ST(0)
native_0056db14:
    FXCH ST(1)
native_0056db16:
    FMUL dword ptr [EBP - 0x1b8]
native_0056db1c:
    FADDP ST(1), ST(0)
native_0056db1e:
    FSTP dword ptr [EBP - 0x2a4]
native_0056db24:
    FLD dword ptr [EBP - 0x348]
native_0056db2a:
    FLD dword ptr [EBP - 0x33c]
native_0056db30:
    FLD dword ptr [EBP - 0x330]
native_0056db36:
    FXCH ST(2)
native_0056db38:
    FMUL dword ptr [EBP - 0x1c0]
native_0056db3e:
    FXCH ST(1)
native_0056db40:
    FMUL dword ptr [EBP - 0x1bc]
native_0056db46:
    FADDP ST(1), ST(0)
native_0056db48:
    FXCH ST(1)
native_0056db4a:
    FMUL dword ptr [EBP - 0x1b8]
native_0056db50:
    FADDP ST(1), ST(0)
native_0056db52:
    FSTP dword ptr [EBP - 0x2a0]
native_0056db58:
    MOV EDX,dword ptr [EBP - 0x2a8]
native_0056db5e:
    MOV dword ptr [EDI + 0x1a4],EDX
native_0056db64:
    MOV ECX,dword ptr [EBP - 0x2a4]
native_0056db6a:
    MOV dword ptr [EDI + 0x1a8],ECX
native_0056db70:
    MOV ESI,dword ptr [EBP - 0x2a0]
native_0056db76:
    MOV dword ptr [EDI + 0x1ac],ESI
native_0056db7c:
    FLD dword ptr [preparationConstant008fcb64]
native_0056db82:
    XOR EAX,EAX
native_0056db84:
    MOV ECX,EDI
native_0056db86:
    MOV dword ptr [ECX + 0x1b0],EAX
native_0056db8c:
    XOR EDX,EDX
native_0056db8e:
    MOV EAX,dword ptr [ECX + 0x1f0]
native_0056db94:
    MOV dword ptr [EBP + -0x48],EDX
native_0056db97:
    TEST EAX,EAX
native_0056db99:
    JLE native_008bbfaf
native_0056db9f:
    MOV EDX,dword ptr [EBP + -0x48]
native_0056dba2:
    LEA ESI,[EDX + EDX*0x1]
native_0056dba5:
    ADD ESI,ESI
native_0056dba7:
    SUB ESI,EDX
native_0056dba9:
    LEA ECX,[EDX + ESI*0x4]
native_0056dbac:
    LEA ESI,[EDX + ECX*0x4]
native_0056dbaf:
    MOV EDI,dword ptr [EBP + -0x44]
native_0056dbb2:
    MOV ECX,dword ptr [EDI + 0x1f4]
native_0056dbb8:
    XOR EDX,EDX
native_0056dbba:
    CMP dword ptr [ECX + ESI*0x8 + 0x8c],0x0
native_0056dbc2:
    JLE native_0056dc57
native_0056dbc8:
    LEA EAX,[EDX + EDX*0x4]
native_0056dbcb:
    ADD EAX,EAX
native_0056dbcd:
    ADD EAX,EAX
native_0056dbcf:
    SUB EAX,EDX
native_0056dbd1:
    MOV EDI,dword ptr [ECX + ESI*0x8 + 0x90]
native_0056dbd8:
    INC EDX
native_0056dbd9:
    FLD dword ptr [EDI + EAX*0x8 + 0x24]
native_0056dbdd:
    FSUB st(0), ST(2)
native_0056dbdf:
    FMUL st(0), ST(0)
native_0056dbe1:
    FLD dword ptr [EDI + EAX*0x8 + 0x28]
native_0056dbe5:
    FSUB st(0), ST(4)
native_0056dbe7:
    FMUL st(0), ST(0)
native_0056dbe9:
    FLD dword ptr [EDI + EAX*0x8 + 0x2c]
native_0056dbed:
    FSUB st(0), ST(6)
native_0056dbef:
    FXCH ST(1)
native_0056dbf1:
    FADDP ST(2), ST(0)
native_0056dbf3:
    FMUL st(0), ST(0)
native_0056dbf5:
    FADDP ST(1), ST(0)
native_0056dbf7:
    FSQRT
native_0056dbf9:
    FADD dword ptr [EDI + EAX*0x8 + 0x60]
native_0056dbfd:
    FLD dword ptr [EDI + EAX*0x8 + 0x30]
native_0056dc01:
    FSUB st(0), ST(3)
native_0056dc03:
    FMUL st(0), ST(0)
native_0056dc05:
    FLD dword ptr [EDI + EAX*0x8 + 0x34]
native_0056dc09:
    FSUB st(0), ST(5)
native_0056dc0b:
    FMUL st(0), ST(0)
native_0056dc0d:
    FLD dword ptr [EDI + EAX*0x8 + 0x38]
native_0056dc11:
    FSUB st(0), ST(7)
native_0056dc13:
    FXCH ST(1)
native_0056dc15:
    FADDP ST(2), ST(0)
native_0056dc17:
    FMUL st(0), ST(0)
native_0056dc19:
    FADDP ST(1), ST(0)
native_0056dc1b:
    FSQRT
native_0056dc1d:
    FADD dword ptr [EDI + EAX*0x8 + 0x60]
native_0056dc21:
    FXCH ST(1)
native_0056dc23:
    FCOM ST(2)
native_0056dc25:
    FNSTSW AX
native_0056dc27:
    SAHF
native_0056dc28:
    FXCH ST(2)
native_0056dc2a:
    JA native_0056dc2e
native_0056dc2c:
    FST ST(2)
native_0056dc2e:
    FSTP ST(0)
native_0056dc30:
    FCOM ST(1)
native_0056dc32:
    FNSTSW AX
native_0056dc34:
    SAHF
native_0056dc35:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056dc38:
    JBE native_0056dc3c
native_0056dc3a:
    FST ST(1)
native_0056dc3c:
    FSTP ST(0)
native_0056dc3e:
    FST dword ptr [EAX + 0x1b0]
native_0056dc44:
    CMP EDX,dword ptr [ECX + ESI*0x8 + 0x8c]
native_0056dc4b:
    JL native_0056dbc8
native_0056dc51:
    MOV EAX,dword ptr [EAX + 0x1f0]
native_0056dc57:
    MOV EDX,dword ptr [EBP + -0x48]
native_0056dc5a:
    INC EDX
native_0056dc5b:
    CMP EDX,EAX
native_0056dc5d:
    MOV dword ptr [EBP + -0x48],EDX
native_0056dc60:
    JL native_0056db9f
native_0056dc66:
    FSTP ST(0)
native_0056dc68:
    FSTP ST(2)
native_0056dc6a:
    FSTP ST(0)
native_0056dc6c:
    FSTP ST(0)
native_0056dc6e:
    XOR EAX,EAX
native_0056dc70:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056dc73:
    XOR EDX,EDX
native_0056dc75:
    MOV dword ptr [ECX + 0x168],EAX
native_0056dc7b:
    MOV ESI,dword ptr [ECX + 0x1f0]
native_0056dc81:
    TEST ESI,ESI
native_0056dc83:
    MOV dword ptr [ECX + 0x16c],EAX
native_0056dc89:
    MOV dword ptr [ECX + 0x170],EAX
native_0056dc8f:
    MOV dword ptr [ECX + 0x174],EAX
native_0056dc95:
    MOV dword ptr [ECX + 0x178],EAX
native_0056dc9b:
    MOV dword ptr [ECX + 0x17c],EAX
native_0056dca1:
    MOV dword ptr [EBP + -0x4c],EDX
native_0056dca4:
    JLE native_0056dcec
native_0056dca6:
    MOV EDX,dword ptr [EBP + -0x4c]
native_0056dca9:
    LEA ECX,[EDX + EDX*0x1]
native_0056dcac:
    ADD ECX,ECX
native_0056dcae:
    SUB ECX,EDX
native_0056dcb0:
    LEA EDI,[EDX + ECX*0x4]
native_0056dcb3:
    LEA ECX,[EDX + EDI*0x4]
native_0056dcb6:
    LEA EDI,[ECX + ECX*0x1]
native_0056dcb9:
    ADD EDI,EDI
native_0056dcbb:
    ADD EDI,EDI
native_0056dcbd:
    MOV dword ptr [EBP + -0x64],EDI
native_0056dcc0:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056dcc3:
    MOV EDX,dword ptr [EAX + 0x1f4]
native_0056dcc9:
    LEA EAX,[EDX + EDI*0x1]
native_0056dccc:
    FLD dword ptr [EAX + 0x160]
native_0056dcd2:
    FCOMP qword ptr [preparationConstant008fc940]
native_0056dcd8:
    FNSTSW AX
native_0056dcda:
    SAHF
native_0056dcdb:
    JZ native_0056de60
native_0056dce1:
    MOV EAX,dword ptr [EBP + -0x4c]
native_0056dce4:
    INC EAX
native_0056dce5:
    CMP EAX,ESI
native_0056dce7:
    MOV dword ptr [EBP + -0x4c],EAX
native_0056dcea:
    JL native_0056dca6
native_0056dcec:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056dcef:
    TEST byte ptr [EAX + 0x10c],0x1
native_0056dcf6:
    JZ native_0056de1b
native_0056dcfc:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056dcff:
    CMP dword ptr [EAX + 0x230],0x0
native_0056dd06:
    JZ native_0056dd3e
native_0056dd08:
    MOV ECX,EAX
native_0056dd0a:
    CALL VehicleSelectedSegment
native_0056dd0f:
    TEST EAX,EAX
native_0056dd11:
    JZ native_0056dd3e
native_0056dd13:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056dd16:
    CALL VehicleSelectedSegment
native_0056dd1b:
    MOV EDX,dword ptr [EBP + -0x44]
native_0056dd1e:
    MOV EDX,dword ptr [EDX + 0x230]
native_0056dd24:
    MOV EAX,dword ptr [EAX + 0x1a4]
native_0056dd2a:
    TEST EAX,EAX
native_0056dd2c:
    JL native_0056dd36
native_0056dd2e:
    CMP EAX,dword ptr [EDX + 0x84]
native_0056dd34:
    JL native_0056dd3b
native_0056dd36:
    MOV EAX,0xffffffff
native_0056dd3b:
    MOV dword ptr [EDX + 0x7c],EAX
native_0056dd3e:
    MOV ECX,lrcPhysicalGeometryFactory
native_0056dd43:
    CALL geometryEnsurePhysics
native_0056dd48:
    PUSH offset preparationString009c81f4
native_0056dd4d:
    MOV ECX,lrcPhysicalGeometryFactory
native_0056dd52:
    CALL geometrySelectIniSection
native_0056dd57:
    MOV ECX,lrcPhysicalGeometryFactory
native_0056dd5c:
    CALL geometryEnsurePhysics
native_0056dd61:
    LEA ESI,[EBP - 0x264]
native_0056dd67:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056dd6a:
    LEA EDX,[EAX + 0x94]
native_0056dd70:
    PUSH EDX
native_0056dd71:
    MOV ECX,lrcPhysicalGeometryFactory
native_0056dd76:
    PUSH offset preparationString009c81f8
native_0056dd7b:
    PUSH ESI
native_0056dd7c:
    CALL geometryIniPoint2
native_0056dd81:
    MOV EAX,dword ptr [EBP - 0x264]
native_0056dd87:
    MOV ESI,dword ptr [EBP + -0x44]
native_0056dd8a:
    MOV ECX,lrcPhysicalGeometryFactory
native_0056dd8f:
    MOV dword ptr [ESI + 0x94],EAX
native_0056dd95:
    MOV EDX,dword ptr [EBP - 0x260]
native_0056dd9b:
    MOV dword ptr [ESI + 0x98],EDX
native_0056dda1:
    CALL geometryEnsurePhysics
native_0056dda6:
    LEA ESI,[EBP - 0x26c]
native_0056ddac:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056ddaf:
    LEA EDX,[EAX + 0x9c]
native_0056ddb5:
    PUSH EDX
native_0056ddb6:
    MOV ECX,lrcPhysicalGeometryFactory
native_0056ddbb:
    PUSH offset preparationString009c820c
native_0056ddc0:
    PUSH ESI
native_0056ddc1:
    CALL geometryIniPoint2
native_0056ddc6:
    MOV EAX,dword ptr [EBP - 0x26c]
native_0056ddcc:
    MOV ECX,dword ptr [EBP + -0x44]
native_0056ddcf:
    CMP dword ptr [ECX + 0x1f0],0x0
native_0056ddd6:
    MOV dword ptr [ECX + 0x9c],EAX
native_0056dddc:
    MOV EDX,dword ptr [EBP - 0x268]
native_0056dde2:
    MOV EAX,0x0
native_0056dde7:
    MOV dword ptr [ECX + 0xa0],EDX
native_0056dded:
    JLE native_0056de02
native_0056ddef:
    MOV EDX,dword ptr [EBP + -0x44]
native_0056ddf2:
    MOV dword ptr [EDX + EAX*0x4 + 0x1fc],EAX
native_0056ddf9:
    INC EAX
native_0056ddfa:
    CMP EAX,dword ptr [EDX + 0x1f0]
native_0056de00:
    JL native_0056ddef
native_0056de02:
    MOV EDI,dword ptr [EBP + -0x70]
native_0056de05:
    MOV ESI,dword ptr [EBP + -0x6c]
native_0056de08:
    NOP
native_0056de0b:
    NOP
native_0056de12:
    MOV ESP,EBP
native_0056de14:
    POP EBP
native_0056de15:
    MOV ESP,EBX
native_0056de17:
    POP EBX
native_0056de18:
    RET 0x4
native_0056de1b:
    MOV ECX,offset preparationString009dc8a0
native_0056de20:
    MOV EDX,0x5a1
native_0056de25:
    CALL geometryDiagnosticContext
native_0056de2a:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056de2d:
    MOV EDX,dword ptr [EAX + 0xfc]
native_0056de33:
    TEST EDX,EDX
native_0056de35:
    JZ native_0056de59
native_0056de37:
    CMP dword ptr [EAX + 0xf8],0x0
native_0056de3e:
    JLE native_0056de59
native_0056de40:
    PUSH dword ptr [EAX + 0x10c]
native_0056de46:
    PUSH EDX
native_0056de47:
    PUSH offset preparationString009c81c4
native_0056de4c:
    CALL geometryDiagnosticImmediate
native_0056de51:
    ADD ESP,0xc
native_0056de54:
    JMP native_0056dcfc
native_0056de59:
    MOV EDX,offset preparationString009bc520
native_0056de5e:
    JMP native_0056de40
native_0056de60:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056de63:
    TEST byte ptr [EAX + 0x10c],0x2
native_0056de6a:
    JZ native_0056debc
native_0056de6c:
    XOR ESI,ESI
native_0056de6e:
    MOV EAX,0xffffffff
native_0056de73:
    MOV EDI,dword ptr [EDX + ECX*0x8 + 0x9c]
native_0056de7a:
    MOV dword ptr [EBP + -0x48],ESI
native_0056de7d:
    XOR ESI,ESI
native_0056de7f:
    TEST EDI,EDI
native_0056de81:
    MOV dword ptr [EBP + -0x60],EAX
native_0056de84:
    MOV dword ptr [EBP + -0x50],EDI
native_0056de87:
    JLE native_0056debc
native_0056de89:
    MOV EAX,dword ptr [EDX + ECX*0x8 + 0xa0]
native_0056de90:
    MOV dword ptr [EBP + -0x54],EAX
native_0056de93:
    LEA EDI,[ESI + ESI*0x1]
native_0056de96:
    ADD EDI,EDI
native_0056de98:
    LEA EAX,[EDI + EDI*0x1]
native_0056de9b:
    ADD EAX,EDI
native_0056de9d:
    MOV EDI,dword ptr [EBP + -0x54]
native_0056dea0:
    MOVZX EAX,byte ptr [EAX + EDI*0x1 + 0x4]
native_0056dea5:
    TEST AL,0x2
native_0056dea7:
    JZ native_0056deaf
native_0056dea9:
    INC dword ptr [EBP + -0x48]
native_0056deac:
    MOV dword ptr [EBP + -0x60],ESI
native_0056deaf:
    INC ESI
native_0056deb0:
    MOV EAX,dword ptr [EBP + -0x50]
native_0056deb3:
    CMP ESI,EAX
native_0056deb5:
    JL native_0056de93
native_0056deb7:
    JMP native_0056e262
native_0056debc:
    MOV EAX,0x7f7fffff
native_0056dec1:
    MOV ESI,0xff7fffff
native_0056dec6:
    XOR EDI,EDI
native_0056dec8:
    MOV dword ptr [EBP - 0x1cc],EAX
native_0056dece:
    MOV dword ptr [EBP - 0x1c8],EAX
native_0056ded4:
    MOV dword ptr [EBP - 0x1c4],EAX
native_0056deda:
    MOV dword ptr [EBP - 0x1d8],ESI
native_0056dee0:
    MOV dword ptr [EBP - 0x1d4],ESI
native_0056dee6:
    MOV dword ptr [EBP - 0x1d0],ESI
native_0056deec:
    MOV dword ptr [EBP - 0x1e4],EAX
native_0056def2:
    MOV dword ptr [EBP - 0x1e0],EAX
native_0056def8:
    MOV dword ptr [EBP - 0x1dc],EAX
native_0056defe:
    MOV dword ptr [EBP - 0xf4],0x7f7fffff
native_0056df08:
    MOV dword ptr [EBP - 0xf0],0x7f7fffff
native_0056df12:
    MOV dword ptr [EBP - 0xec],0x7f7fffff
native_0056df1c:
    MOV dword ptr [EBP - 0x1f0],ESI
native_0056df22:
    MOV dword ptr [EBP - 0x1ec],ESI
native_0056df28:
    MOV dword ptr [EBP - 0x1e8],ESI
native_0056df2e:
    MOV dword ptr [EBP - 0xe8],0xff7fffff
native_0056df38:
    MOV dword ptr [EBP - 0xe4],0xff7fffff
native_0056df42:
    MOV dword ptr [EBP - 0xe0],0xff7fffff
native_0056df4c:
    MOV dword ptr [EBP + -0x48],EDI
native_0056df4f:
    CMP dword ptr [EDX + ECX*0x8 + 0x8c],0x0
native_0056df57:
    JLE native_0056e23f
native_0056df5d:
    FLD dword ptr [EBP - 0xf4]
native_0056df63:
    FLD dword ptr [EBP - 0xe8]
native_0056df69:
    FLD dword ptr [EBP - 0xf0]
native_0056df6f:
    FLD dword ptr [EBP - 0xe4]
native_0056df75:
    FLD dword ptr [EBP - 0xec]
native_0056df7b:
    FLD dword ptr [EBP - 0xe0]
native_0056df81:
    FXCH ST(1)
native_0056df83:
    FSTP dword ptr [EBP + -0x1c]
native_0056df86:
    MOV EAX,dword ptr [EDX + ECX*0x8 + 0x90]
native_0056df8d:
    MOV EDI,dword ptr [EBP + -0x48]
native_0056df90:
    FSTP dword ptr [EBP + -0x20]
native_0056df93:
    LEA ESI,[EDI + EDI*0x4]
native_0056df96:
    ADD ESI,ESI
native_0056df98:
    ADD ESI,ESI
native_0056df9a:
    SUB ESI,EDI
native_0056df9c:
    FLD dword ptr [EAX + ESI*0x8 + 0x60]
native_0056dfa0:
    FLD dword ptr [EAX + ESI*0x8]
native_0056dfa3:
    FSUB st(0), ST(1)
native_0056dfa5:
    FLD dword ptr [EAX + ESI*0x8 + 0x4]
native_0056dfa9:
    FSUB st(0), ST(2)
native_0056dfab:
    FLD dword ptr [EAX + ESI*0x8 + 0x8]
native_0056dfaf:
    FSUB st(0), ST(3)
native_0056dfb1:
    FXCH ST(2)
native_0056dfb3:
    FCOM ST(7)
native_0056dfb5:
    FNSTSW AX
native_0056dfb7:
    SAHF
native_0056dfb8:
    JNC native_0056dfbc
native_0056dfba:
    FST ST(7)
native_0056dfbc:
    FCOM ST(6)
native_0056dfbe:
    FNSTSW AX
native_0056dfc0:
    SAHF
native_0056dfc1:
    FXCH ST(7)
native_0056dfc3:
    FST dword ptr [EBP - 0xf4]
native_0056dfc9:
    FXCH ST(1)
native_0056dfcb:
    FCOM ST(5)
native_0056dfcd:
    FNSTSW AX
native_0056dfcf:
    FXCH ST(6)
native_0056dfd1:
    JA native_0056dfd5
native_0056dfd3:
    FST ST(7)
native_0056dfd5:
    FSTP ST(0)
native_0056dfd7:
    SAHF
native_0056dfd8:
    FXCH ST(5)
native_0056dfda:
    FCOM ST(3)
native_0056dfdc:
    FNSTSW AX
native_0056dfde:
    FXCH ST(6)
native_0056dfe0:
    FST dword ptr [EBP + -0x58]
native_0056dfe3:
    FSTP dword ptr [EBP - 0xe8]
native_0056dfe9:
    FXCH ST(5)
native_0056dfeb:
    JNC native_0056dfef
native_0056dfed:
    FST ST(3)
native_0056dfef:
    SAHF
native_0056dff0:
    FXCH ST(3)
native_0056dff2:
    FST dword ptr [EBP - 0xf0]
native_0056dff8:
    FXCH ST(2)
native_0056dffa:
    JA native_0056dffe
native_0056dffc:
    FST ST(3)
native_0056dffe:
    FSTP ST(0)
native_0056e000:
    FXCH ST(2)
native_0056e002:
    FST dword ptr [EBP + -0x40]
native_0056e005:
    FSTP dword ptr [EBP - 0xe4]
native_0056e00b:
    FLD dword ptr [EBP + -0x1c]
native_0056e00e:
    FCOM ST(4)
native_0056e010:
    FNSTSW AX
native_0056e012:
    SAHF
native_0056e013:
    FXCH ST(4)
native_0056e015:
    JBE native_0056e019
native_0056e017:
    FST ST(4)
native_0056e019:
    FXCH ST(4)
native_0056e01b:
    FST dword ptr [EBP - 0xec]
native_0056e021:
    FLD dword ptr [EBP + -0x20]
native_0056e024:
    FCOM ST(5)
native_0056e026:
    FNSTSW AX
native_0056e028:
    SAHF
native_0056e029:
    JC native_0056e02d
native_0056e02b:
    FST ST(5)
native_0056e02d:
    FSTP ST(0)
native_0056e02f:
    FXCH ST(4)
native_0056e031:
    FST dword ptr [EBP + -0x5c]
native_0056e034:
    FSTP dword ptr [EBP - 0xe0]
native_0056e03a:
    MOV EAX,dword ptr [EDX + ECX*0x8 + 0x90]
native_0056e041:
    FLD dword ptr [EAX + ESI*0x8 + 0xc]
native_0056e045:
    FSUB st(0), ST(2)
native_0056e047:
    FLD dword ptr [EAX + ESI*0x8 + 0x10]
native_0056e04b:
    FSUB st(0), ST(3)
native_0056e04d:
    FLD dword ptr [EAX + ESI*0x8 + 0x14]
native_0056e051:
    FSUB st(0), ST(4)
native_0056e053:
    FSTP dword ptr [EBP + -0x68]
native_0056e056:
    FXCH ST(1)
native_0056e058:
    FCOM ST(4)
native_0056e05a:
    FNSTSW AX
native_0056e05c:
    SAHF
native_0056e05d:
    JNC native_0056e061
native_0056e05f:
    FST ST(4)
native_0056e061:
    FXCH ST(4)
native_0056e063:
    FST dword ptr [EBP - 0xf4]
native_0056e069:
    FLD dword ptr [EBP + -0x58]
native_0056e06c:
    FCOM ST(5)
native_0056e06e:
    FNSTSW AX
native_0056e070:
    SAHF
native_0056e071:
    JC native_0056e075
native_0056e073:
    FST ST(5)
native_0056e075:
    FSTP ST(0)
native_0056e077:
    FXCH ST(1)
native_0056e079:
    FCOM ST(2)
native_0056e07b:
    FNSTSW AX
native_0056e07d:
    SAHF
native_0056e07e:
    FXCH ST(4)
native_0056e080:
    FST dword ptr [EBP - 0xe8]
native_0056e086:
    FXCH ST(4)
native_0056e088:
    JNC native_0056e08c
native_0056e08a:
    FST ST(2)
native_0056e08c:
    FXCH ST(2)
native_0056e08e:
    FST dword ptr [EBP - 0xf0]
native_0056e094:
    FLD dword ptr [EBP + -0x40]
native_0056e097:
    FCOM ST(3)
native_0056e099:
    FNSTSW AX
native_0056e09b:
    SAHF
native_0056e09c:
    JC native_0056e0a0
native_0056e09e:
    FST ST(3)
native_0056e0a0:
    FSTP ST(0)
native_0056e0a2:
    FXCH ST(2)
native_0056e0a4:
    FST dword ptr [EBP - 0xe4]
native_0056e0aa:
    FLD dword ptr [EBP + -0x68]
native_0056e0ad:
    FCOM ST(6)
native_0056e0af:
    FNSTSW AX
native_0056e0b1:
    SAHF
native_0056e0b2:
    JNC native_0056e0b6
native_0056e0b4:
    FST ST(6)
native_0056e0b6:
    FXCH ST(6)
native_0056e0b8:
    FST dword ptr [EBP - 0xec]
native_0056e0be:
    FLD dword ptr [EBP + -0x5c]
native_0056e0c1:
    FCOM ST(7)
native_0056e0c3:
    FNSTSW AX
native_0056e0c5:
    SAHF
native_0056e0c6:
    JC native_0056e0ca
native_0056e0c8:
    FST ST(7)
native_0056e0ca:
    FSTP ST(0)
native_0056e0cc:
    FXCH ST(6)
native_0056e0ce:
    FST dword ptr [EBP + -0x68]
native_0056e0d1:
    FSTP dword ptr [EBP - 0xe0]
native_0056e0d7:
    MOV EDI,dword ptr [EDX + ECX*0x8 + 0x90]
native_0056e0de:
    FLD dword ptr [EDI + ESI*0x8]
native_0056e0e1:
    FADD st(0), ST(4)
native_0056e0e3:
    FSTP dword ptr [EBP + -0x58]
native_0056e0e6:
    FLD dword ptr [EDI + ESI*0x8 + 0x4]
native_0056e0ea:
    FADD st(0), ST(4)
native_0056e0ec:
    FSTP dword ptr [EBP + -0x5c]
native_0056e0ef:
    FLD dword ptr [EDI + ESI*0x8 + 0x8]
native_0056e0f3:
    FADD st(0), ST(4)
native_0056e0f5:
    FLD dword ptr [EBP + -0x58]
native_0056e0f8:
    FCOM ST(3)
native_0056e0fa:
    FNSTSW AX
native_0056e0fc:
    SAHF
native_0056e0fd:
    JNC native_0056e101
native_0056e0ff:
    FST ST(3)
native_0056e101:
    FCOM ST(6)
native_0056e103:
    FNSTSW AX
native_0056e105:
    SAHF
native_0056e106:
    FXCH ST(3)
native_0056e108:
    FST dword ptr [EBP - 0xf4]
native_0056e10e:
    FXCH ST(6)
native_0056e110:
    JA native_0056e114
native_0056e112:
    FST ST(3)
native_0056e114:
    FSTP ST(0)
native_0056e116:
    FXCH ST(2)
native_0056e118:
    FST dword ptr [EBP + -0x58]
native_0056e11b:
    FSTP dword ptr [EBP - 0xe8]
native_0056e121:
    FLD dword ptr [EBP + -0x5c]
native_0056e124:
    FCOM ST(3)
native_0056e126:
    FNSTSW AX
native_0056e128:
    SAHF
native_0056e129:
    JNC native_0056e12d
native_0056e12b:
    FST ST(3)
native_0056e12d:
    FCOM ST(1)
native_0056e12f:
    FNSTSW AX
native_0056e131:
    SAHF
native_0056e132:
    FXCH ST(3)
native_0056e134:
    FST dword ptr [EBP - 0xf0]
native_0056e13a:
    FXCH ST(2)
native_0056e13c:
    FCOM ST(6)
native_0056e13e:
    FNSTSW AX
native_0056e140:
    FXCH ST(1)
native_0056e142:
    JA native_0056e146
native_0056e144:
    FST ST(3)
native_0056e146:
    FSTP ST(0)
native_0056e148:
    SAHF
native_0056e149:
    FXCH ST(2)
native_0056e14b:
    FST dword ptr [EBP + -0x5c]
native_0056e14e:
    FSTP dword ptr [EBP - 0xe4]
native_0056e154:
    FXCH ST(1)
native_0056e156:
    JNC native_0056e15a
native_0056e158:
    FST ST(4)
native_0056e15a:
    FXCH ST(4)
native_0056e15c:
    FST dword ptr [EBP - 0xec]
native_0056e162:
    FLD dword ptr [EBP + -0x68]
native_0056e165:
    FCOM ST(5)
native_0056e167:
    FNSTSW AX
native_0056e169:
    SAHF
native_0056e16a:
    JC native_0056e16e
native_0056e16c:
    FST ST(5)
native_0056e16e:
    FSTP ST(0)
native_0056e170:
    FXCH ST(4)
native_0056e172:
    FST dword ptr [EBP - 0xe0]
native_0056e178:
    MOV EDI,dword ptr [EDX + ECX*0x8 + 0x90]
native_0056e17f:
    FLD dword ptr [EDI + ESI*0x8 + 0xc]
native_0056e183:
    FADD st(0), ST(3)
native_0056e185:
    FLD dword ptr [EDI + ESI*0x8 + 0x10]
native_0056e189:
    FADD st(0), ST(4)
native_0056e18b:
    FXCH ST(4)
native_0056e18d:
    FADD dword ptr [EDI + ESI*0x8 + 0x14]
native_0056e191:
    FXCH ST(1)
native_0056e193:
    FCOM ST(5)
native_0056e195:
    FNSTSW AX
native_0056e197:
    SAHF
native_0056e198:
    MOV ESI,dword ptr [EBP + -0x48]
native_0056e19b:
    JNC native_0056e19f
native_0056e19d:
    FST ST(5)
native_0056e19f:
    INC ESI
native_0056e1a0:
    FXCH ST(5)
native_0056e1a2:
    FST dword ptr [EBP - 0xf4]
native_0056e1a8:
    FLD dword ptr [EBP + -0x58]
native_0056e1ab:
    FCOM ST(6)
native_0056e1ad:
    FNSTSW AX
native_0056e1af:
    SAHF
native_0056e1b0:
    FXCH ST(5)
native_0056e1b2:
    FCOM ST(4)
native_0056e1b4:
    FNSTSW AX
native_0056e1b6:
    FXCH ST(5)
native_0056e1b8:
    JC native_0056e1bc
native_0056e1ba:
    FST ST(6)
native_0056e1bc:
    FSTP ST(0)
native_0056e1be:
    SAHF
native_0056e1bf:
    FXCH ST(5)
native_0056e1c1:
    FST dword ptr [EBP - 0xe8]
native_0056e1c7:
    FXCH ST(4)
native_0056e1c9:
    JNC native_0056e1cd
native_0056e1cb:
    FST ST(3)
native_0056e1cd:
    FXCH ST(3)
native_0056e1cf:
    FST dword ptr [EBP - 0xf0]
native_0056e1d5:
    FLD dword ptr [EBP + -0x5c]
native_0056e1d8:
    FCOM ST(4)
native_0056e1da:
    FNSTSW AX
native_0056e1dc:
    SAHF
native_0056e1dd:
    FXCH ST(2)
native_0056e1df:
    FCOM ST(7)
native_0056e1e1:
    FNSTSW AX
native_0056e1e3:
    FXCH ST(2)
native_0056e1e5:
    JC native_0056e1e9
native_0056e1e7:
    FST ST(4)
native_0056e1e9:
    FSTP ST(0)
native_0056e1eb:
    SAHF
native_0056e1ec:
    FXCH ST(1)
native_0056e1ee:
    FCOM ST(2)
native_0056e1f0:
    FNSTSW AX
native_0056e1f2:
    FXCH ST(3)
native_0056e1f4:
    FST dword ptr [EBP - 0xe4]
native_0056e1fa:
    FXCH ST(3)
native_0056e1fc:
    JNC native_0056e200
native_0056e1fe:
    FST ST(6)
native_0056e200:
    FXCH ST(6)
native_0056e202:
    FST dword ptr [EBP - 0xec]
native_0056e208:
    SAHF
native_0056e209:
    FXCH ST(6)
native_0056e20b:
    JBE native_0056e20f
native_0056e20d:
    FST ST(2)
native_0056e20f:
    FSTP ST(0)
native_0056e211:
    FXCH ST(1)
native_0056e213:
    FST dword ptr [EBP - 0xe0]
native_0056e219:
    MOV dword ptr [EBP + -0x48],ESI
native_0056e21c:
    CMP ESI,dword ptr [EDX + ECX*0x8 + 0x8c]
native_0056e223:
    FXCH ST(4)
native_0056e225:
    FXCH ST(5)
native_0056e227:
    FXCH ST(1)
native_0056e229:
    FXCH ST(3)
native_0056e22b:
    FXCH ST(4)
native_0056e22d:
    JL native_0056df81
native_0056e233:
    FSTP ST(0)
native_0056e235:
    FSTP ST(4)
native_0056e237:
    FSTP ST(1)
native_0056e239:
    FSTP ST(2)
native_0056e23b:
    FSTP ST(0)
native_0056e23d:
    FSTP ST(0)
native_0056e23f:
    MOV EAX,dword ptr [EBP + -0x64]
native_0056e242:
    LEA ECX,[EDX + EAX*0x1 + 0x100]
native_0056e249:
    LEA EDX,[EBP - 0xf4]
native_0056e24f:
    CALL BuildPhysicalSegmentElement
native_0056e254:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056e257:
    MOV ESI,dword ptr [EAX + 0x1f0]
native_0056e25d:
    JMP native_0056dce1
native_0056e262:
    MOV EAX,dword ptr [EBP + -0x48]
native_0056e265:
    CMP EAX,0x1
native_0056e268:
    JNZ native_0056debc
native_0056e26e:
    MOV EAX,dword ptr [EBP + -0x60]
native_0056e271:
    LEA ESI,[EAX + EAX*0x4]
native_0056e274:
    ADD ESI,ESI
native_0056e276:
    ADD ESI,ESI
native_0056e278:
    SUB ESI,EAX
native_0056e27a:
    ADD ESI,ESI
native_0056e27c:
    ADD ESI,ESI
native_0056e27e:
    ADD ESI,ESI
native_0056e280:
    ADD ESI,dword ptr [EDX + ECX*0x8 + 0x90]
native_0056e287:
    MOV ECX,dword ptr [EBP + -0x64]
native_0056e28a:
    LEA EDI,[EDX + ECX*0x1 + 0x100]
native_0056e291:
    MOV ECX,0x98
native_0056e296:
    MOV EAX,ECX
native_0056e298:
    SHR ECX,0x2
native_0056e29b:
    rep movsd
native_0056e29d:
    MOV ECX,EAX
native_0056e29f:
    AND ECX,0x3
native_0056e2a2:
    rep movsb
native_0056e2a4:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056e2a7:
    MOV ESI,dword ptr [EAX + 0x1f0]
native_0056e2ad:
    JMP native_0056dce1
native_0056e2b2:
    FSTP ST(1)
native_0056e2b4:
    FSTP ST(1)
native_0056e2b6:
    FSTP ST(0)
native_0056e2b8:
    FSTP ST(0)
native_0056e2ba:
    FLD dword ptr [EBP - 0x178]
native_0056e2c0:
    FLD ST(0)
native_0056e2c2:
    MOV ESI,dword ptr [EBP + -0x44]
native_0056e2c5:
    FLD dword ptr [EBP - 0x16c]
native_0056e2cb:
    FLD dword ptr [EBP - 0x174]
native_0056e2d1:
    FLD ST(0)
native_0056e2d3:
    FMUL st(0), ST(2)
native_0056e2d5:
    FLD dword ptr [EBP - 0x168]
native_0056e2db:
    FMUL ST(4), ST(0)
native_0056e2dd:
    FXCH ST(4)
native_0056e2df:
    FSTP dword ptr [EBP + -0x1c]
native_0056e2e2:
    FLD dword ptr [EBP - 0x15c]
native_0056e2e8:
    FMUL ST(3), ST(0)
native_0056e2ea:
    FXCH ST(3)
native_0056e2ec:
    FST dword ptr [EBP + -0x20]
native_0056e2ef:
    FLD dword ptr [EBP - 0x170]
native_0056e2f5:
    FLD ST(0)
native_0056e2f7:
    FMULP ST(6), ST(0)
native_0056e2f9:
    FLD dword ptr [EBP - 0x160]
native_0056e2ff:
    FMUL ST(6), ST(0)
native_0056e301:
    FXCH ST(6)
native_0056e303:
    FSTP dword ptr [EBP + -0x24]
native_0056e306:
    FMULP ST(1), ST(0)
native_0056e308:
    FLD dword ptr [EBP - 0x164]
native_0056e30e:
    FLD ST(0)
native_0056e310:
    FMUL st(0), ST(5)
native_0056e312:
    FMULP ST(7), ST(0)
native_0056e314:
    FMUL ST(3), ST(0)
native_0056e316:
    FXCH ST(3)
native_0056e318:
    FMUL ST(5), ST(0)
native_0056e31a:
    FSTP dword ptr [EBP + -0x28]
native_0056e31d:
    FLD dword ptr [EBP - 0x158]
native_0056e323:
    FMUL ST(2), ST(0)
native_0056e325:
    FMUL dword ptr [EBP + -0x1c]
native_0056e328:
    FADDP ST(5), ST(0)
native_0056e32a:
    FADDP ST(4), ST(0)
native_0056e32c:
    FXCH ST(3)
native_0056e32e:
    FSUB dword ptr [EBP + -0x24]
native_0056e331:
    FSUBRP ST(3), ST(0)
native_0056e333:
    FXCH ST(3)
native_0056e335:
    FSUBP ST(2), ST(0)
native_0056e337:
    FLD ST(0)
native_0056e339:
    FMUL st(0), ST(3)
native_0056e33b:
    FLD dword ptr [EBP - 0x168]
native_0056e341:
    FLD ST(0)
native_0056e343:
    FLD dword ptr [EBP - 0x158]
native_0056e349:
    FMUL ST(1), ST(0)
native_0056e34b:
    FXCH ST(3)
native_0056e34d:
    FSUBP ST(1), ST(0)
native_0056e34f:
    FDIV st(0), ST(4)
native_0056e351:
    FSTP dword ptr [EBP + -0x24]
native_0056e354:
    FLD dword ptr [EBP - 0x174]
native_0056e35a:
    FCHS
native_0056e35c:
    FMUL st(0), ST(2)
native_0056e35e:
    FLD dword ptr [EBP - 0x170]
native_0056e364:
    FMUL ST(4), ST(0)
native_0056e366:
    FXCH ST(4)
native_0056e368:
    FADDP ST(1), ST(0)
native_0056e36a:
    FDIV st(0), ST(4)
native_0056e36c:
    FXCH ST(1)
native_0056e36e:
    FMUL st(0), ST(3)
native_0056e370:
    FXCH ST(1)
native_0056e372:
    FSTP dword ptr [EBP + -0x2c]
native_0056e375:
    FLD dword ptr [EBP + -0x28]
native_0056e378:
    FSUBRP ST(1), ST(0)
native_0056e37a:
    FDIV st(0), ST(3)
native_0056e37c:
    FSTP dword ptr [EBP + -0x28]
native_0056e37f:
    FLD dword ptr [EBP - 0x16c]
native_0056e385:
    FLD ST(0)
native_0056e387:
    FCHS
native_0056e389:
    FMUL st(0), ST(2)
native_0056e38b:
    FLD dword ptr [EBP - 0x160]
native_0056e391:
    FLD ST(0)
native_0056e393:
    FMUL st(0), ST(7)
native_0056e395:
    FADDP ST(2), ST(0)
native_0056e397:
    FXCH ST(1)
native_0056e399:
    FDIV st(0), ST(5)
native_0056e39b:
    FSTP dword ptr [EBP + -0x30]
native_0056e39e:
    FLD ST(0)
native_0056e3a0:
    FMUL st(0), ST(4)
native_0056e3a2:
    FLD dword ptr [EBP - 0x178]
native_0056e3a8:
    FMUL ST(4), ST(0)
native_0056e3aa:
    FXCH ST(1)
native_0056e3ac:
    FSUBP ST(4), ST(0)
native_0056e3ae:
    FXCH ST(3)
native_0056e3b0:
    FDIV st(0), ST(5)
native_0056e3b2:
    FXCH ST(3)
native_0056e3b4:
    FCHS
native_0056e3b6:
    FXCH ST(2)
native_0056e3b8:
    FMUL ST(4), ST(0)
native_0056e3ba:
    FXCH ST(2)
native_0056e3bc:
    FMUL ST(6), ST(0)
native_0056e3be:
    FXCH ST(4)
native_0056e3c0:
    FADDP ST(6), ST(0)
native_0056e3c2:
    FXCH ST(4)
native_0056e3c4:
    FDIV ST(5), ST(0)
native_0056e3c6:
    FXCH ST(5)
native_0056e3c8:
    FSTP dword ptr [EBP + -0x34]
native_0056e3cb:
    FLD dword ptr [EBP - 0x168]
native_0056e3d1:
    FMUL st(0), ST(4)
native_0056e3d3:
    FLD dword ptr [EBP + -0x20]
native_0056e3d6:
    FSUBRP ST(1), ST(0)
native_0056e3d8:
    FDIV st(0), ST(5)
native_0056e3da:
    FST dword ptr [EBP + -0x20]
native_0056e3dd:
    FLD dword ptr [EBP - 0x174]
native_0056e3e3:
    FMUL ST(5), ST(0)
native_0056e3e5:
    FMULP ST(2), ST(0)
native_0056e3e7:
    FXCH ST(3)
native_0056e3e9:
    FMUL dword ptr [EBP - 0x15c]
native_0056e3ef:
    FADDP ST(4), ST(0)
native_0056e3f1:
    FXCH ST(3)
native_0056e3f3:
    FDIV st(0), ST(4)
native_0056e3f5:
    FST dword ptr [EBP + -0x38]
native_0056e3f8:
    FLD dword ptr [EBP + -0x1c]
native_0056e3fb:
    FSUBRP ST(4), ST(0)
native_0056e3fd:
    FXCH ST(4)
native_0056e3ff:
    FDIVP ST(3), ST(0)
native_0056e401:
    FXCH ST(2)
native_0056e403:
    FST dword ptr [EBP + -0x1c]
native_0056e406:
    FLD dword ptr [EBP - 0x150]
native_0056e40c:
    FCHS
native_0056e40e:
    FLD dword ptr [EBP - 0x14c]
native_0056e414:
    FCHS
native_0056e416:
    FLD ST(0)
native_0056e418:
    FMULP ST(4), ST(0)
native_0056e41a:
    FLD ST(1)
native_0056e41c:
    FLD dword ptr [EBP + -0x30]
native_0056e41f:
    FMUL ST(1), ST(0)
native_0056e421:
    FXCH ST(1)
native_0056e423:
    FADDP ST(5), ST(0)
native_0056e425:
    FLD dword ptr [EBP + -0x24]
native_0056e428:
    FCHS
native_0056e42a:
    FMUL dword ptr [EBP - 0x154]
native_0056e430:
    FADDP ST(5), ST(0)
native_0056e432:
    FLD ST(1)
native_0056e434:
    FMULP ST(7), ST(0)
native_0056e436:
    FLD ST(2)
native_0056e438:
    FMUL st(0), ST(6)
native_0056e43a:
    FADDP ST(7), ST(0)
native_0056e43c:
    FXCH ST(3)
native_0056e43e:
    FMULP ST(1), ST(0)
native_0056e440:
    FLD dword ptr [EBP + -0x2c]
native_0056e443:
    FCHS
native_0056e445:
    FMUL dword ptr [EBP - 0x154]
native_0056e44b:
    FADDP ST(6), ST(0)
native_0056e44d:
    FXCH ST(1)
native_0056e44f:
    FMUL dword ptr [EBP + -0x34]
native_0056e452:
    FADDP ST(1), ST(0)
native_0056e454:
    FLD dword ptr [EBP + -0x28]
native_0056e457:
    FCHS
native_0056e459:
    FMUL dword ptr [EBP - 0x154]
native_0056e45f:
    FADDP ST(1), ST(0)
native_0056e461:
    FSTP dword ptr [EBP + -0x3c]
native_0056e464:
    FLD dword ptr [EBP - 0xdc]
native_0056e46a:
    FADD dword ptr [EBP - 0xd0]
native_0056e470:
    FLD dword ptr [EBP - 0xd8]
native_0056e476:
    FADD dword ptr [EBP - 0xcc]
native_0056e47c:
    FLD dword ptr [EBP - 0xd4]
native_0056e482:
    FADD dword ptr [EBP - 0xc8]
native_0056e488:
    FLD dword ptr [preparationConstant008fcb78]
native_0056e48e:
    FMUL ST(3), ST(0)
native_0056e490:
    FMUL ST(2), ST(0)
native_0056e492:
    FMUL ST(1), ST(0)
native_0056e494:
    FXCH ST(3)
native_0056e496:
    FST dword ptr [EBP - 0x2c0]
native_0056e49c:
    FXCH ST(2)
native_0056e49e:
    FST dword ptr [EBP - 0x2bc]
native_0056e4a4:
    FXCH ST(1)
native_0056e4a6:
    FST dword ptr [EBP - 0x2b8]
native_0056e4ac:
    FXCH ST(4)
native_0056e4ae:
    FMULP ST(1), ST(0)
native_0056e4b0:
    FXCH ST(3)
native_0056e4b2:
    FMUL dword ptr [EBP + -0x20]
native_0056e4b5:
    FADDP ST(4), ST(0)
native_0056e4b7:
    FXCH ST(2)
native_0056e4b9:
    FADDP ST(3), ST(0)
native_0056e4bb:
    FXCH ST(1)
native_0056e4bd:
    FMUL dword ptr [EBP + -0x24]
native_0056e4c0:
    FADDP ST(2), ST(0)
native_0056e4c2:
    FXCH ST(1)
native_0056e4c4:
    FSTP dword ptr [EBP - 0x37c]
native_0056e4ca:
    FLD dword ptr [EBP - 0x2b8]
native_0056e4d0:
    FMUL dword ptr [EBP + -0x38]
native_0056e4d3:
    FADDP ST(3), ST(0)
native_0056e4d5:
    FLD dword ptr [EBP - 0x2bc]
native_0056e4db:
    FMULP ST(2), ST(0)
native_0056e4dd:
    FXCH ST(1)
native_0056e4df:
    FADDP ST(2), ST(0)
native_0056e4e1:
    FLD dword ptr [EBP - 0x2c0]
native_0056e4e7:
    FMUL dword ptr [EBP + -0x2c]
native_0056e4ea:
    FADDP ST(2), ST(0)
native_0056e4ec:
    FXCH ST(1)
native_0056e4ee:
    FSTP dword ptr [EBP - 0x378]
native_0056e4f4:
    FLD dword ptr [EBP - 0x2b8]
native_0056e4fa:
    FMUL dword ptr [EBP + -0x1c]
native_0056e4fd:
    FLD dword ptr [EBP + -0x3c]
native_0056e500:
    FADDP ST(1), ST(0)
native_0056e502:
    FLD dword ptr [EBP - 0x2bc]
native_0056e508:
    FMUL dword ptr [EBP + -0x34]
native_0056e50b:
    FADDP ST(1), ST(0)
native_0056e50d:
    FLD dword ptr [EBP - 0x2c0]
native_0056e513:
    FMUL dword ptr [EBP + -0x28]
native_0056e516:
    FADDP ST(1), ST(0)
native_0056e518:
    FSTP dword ptr [EBP - 0x374]
native_0056e51e:
    MOV EAX,dword ptr [EBP - 0x37c]
native_0056e524:
    MOV dword ptr [ESI + 0x198],EAX
native_0056e52a:
    MOV EDX,dword ptr [EBP - 0x378]
native_0056e530:
    MOV dword ptr [ESI + 0x19c],EDX
native_0056e536:
    MOV ECX,dword ptr [EBP - 0x374]
native_0056e53c:
    MOV dword ptr [ESI + 0x1a0],ECX
native_0056e542:
    JMP native_0056d5a2
native_0056e547:
    LEA EAX,[EBP - 0x13c]
native_0056e54d:
    MOV dword ptr [EBP + -0x60],EAX
native_0056e550:
    JMP native_0056d2b3
native_0056e555:
    MOV ECX,offset preparationString009dc8a0
native_0056e55a:
    MOV EDX,0x533
native_0056e55f:
    CALL geometryDiagnosticContext
native_0056e564:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056e567:
    PUSH dword ptr [EAX + 0x1f0]
native_0056e56d:
    PUSH dword ptr [EAX + 0x22c]
native_0056e573:
    PUSH offset preparationString009c8198
native_0056e578:
    CALL geometryDiagnosticFatal
native_0056e57d:
    ADD ESP,0xc
native_0056e580:
    JMP native_0056c62a
native_0056e585:
    MOV ECX,offset preparationString009dc8a0
native_0056e58a:
    MOV EDX,0x51f
native_0056e58f:
    CALL geometryDiagnosticContext
native_0056e594:
    MOV EAX,dword ptr [EBP + -0x48]
native_0056e597:
    PUSH dword ptr [EAX + ESI*0x8 + 0x8c]
native_0056e59e:
    PUSH dword ptr [EAX + ESI*0x8 + 0x9c]
native_0056e5a5:
    PUSH offset preparationString009c8174
native_0056e5aa:
    CALL geometryDiagnosticFatal
native_0056e5af:
    ADD ESP,0xc
native_0056e5b2:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056e5b5:
    MOV EAX,dword ptr [EAX + 0x1f0]
native_0056e5bb:
    JMP native_0056c0ab
native_0056e5c0:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056e5c3:
    MOV EAX,dword ptr [EAX + 0x1f0]
native_0056e5c9:
    TEST EAX,EAX
native_0056e5cb:
    JZ native_0056e5e7
native_0056e5cd:
    XOR EDX,EDX
native_0056e5cf:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056e5d2:
    MOV dword ptr [EAX + 0x22c],0x0
native_0056e5dc:
    MOV EAX,dword ptr [EAX + 0x1f0]
native_0056e5e2:
    JMP native_0056c047
native_0056e5e7:
    MOV EDX,dword ptr [EBP + -0x44]
native_0056e5ea:
    MOV EDX,dword ptr [EDX + 0x22c]
native_0056e5f0:
    JMP native_0056c047
native_0056e5f5:
    FSTP ST(0)
native_0056e5f7:
    XOR EAX,EAX
native_0056e5f9:
    MOV EDX,dword ptr [EBP + -0x44]
native_0056e5fc:
    MOV dword ptr [EDX + 0x224],EAX
native_0056e602:
    JMP native_0056c028
native_0056e607:
    MOV EAX,EDI
native_0056e609:
    MOV EDX,ESI
native_0056e60b:
    MOV ECX,dword ptr [EAX + EDX*0x8 + 0x1a4]
native_0056e612:
    CMP ECX,-0x1
native_0056e615:
    JNZ native_0056befb
native_0056e61b:
    PUSH offset preparationString009c7f14
native_0056e620:
    MOV EAX,dword ptr [EBP + -0x44]
native_0056e623:
    MOV ECX,dword ptr [EAX + 0x230]
native_0056e629:
    CALL geometryFindActorSceneNode
native_0056e62e:
    MOV EDX,EDI
native_0056e630:
    MOV ECX,ESI
native_0056e632:
    MOV dword ptr [EDX + ECX*0x8 + 0x1a4],EAX
native_0056e639:
    JMP native_0056befb
native_008bbfaf:
    FSTP ST(0)
native_008bbfb1:
    FSTP ST(2)
native_008bbfb3:
    FSTP ST(0)
native_008bbfb5:
    FSTP ST(0)
native_008bbfb7:
    JMP native_0056dc6e
