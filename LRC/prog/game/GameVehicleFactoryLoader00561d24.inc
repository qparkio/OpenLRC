//Full native 00561d24; source only from output/garage_vehicle_constructor_dependencies.
loader_00561d24:
    PUSH EBP
loader_00561d25:
    MOV EBP,ESP
loader_00561d27:
    PUSH -0x1
loader_00561d29:
    PUSH offset lrcVehicleLoaderHandler00561d24
loader_00561d2e:
    MOV EAX,FS:[0x0]
loader_00561d34:
    PUSH EAX
loader_00561d35:
    MOV dword ptr FS:[0x0],ESP
loader_00561d3c:
    SUB ESP,0x414
loader_00561d42:
    MOV dword ptr [EBP + -0x10],ESP
loader_00561d45:
    MOV dword ptr [EBP + -0x7c],EDI
loader_00561d48:
    MOV dword ptr [EBP + -0x78],ESI
loader_00561d4b:
    MOV dword ptr [EBP + -0x74],EBX
loader_00561d4e:
    MOV dword ptr [EBP + -0x30],ECX
loader_00561d51:
    MOV ECX,dword ptr [EBP + 0x8]
loader_00561d54:
    PUSH offset loaderText009c9ca4
loader_00561d59:
    CALL loaderFindName
loader_00561d5e:
    MOV dword ptr [EBP + -0x64],EAX
loader_00561d61:
    XOR EAX,EAX
loader_00561d63:
    MOV dword ptr [EBP + -0x44],EAX
loader_00561d66:
    MOV EAX,dword ptr [EBP + -0x44]
loader_00561d69:
    MOV ECX,dword ptr [EBP + 0x8]
loader_00561d6c:
    PUSH EAX
loader_00561d6d:
    CALL loaderGetBlock
loader_00561d72:
    MOV dword ptr [EBP + -0x34],EAX
loader_00561d75:
    TEST EAX,EAX
loader_00561d77:
    JZ loader_00563a26
loader_00561d7d:
    MOV EAX,dword ptr [EBP + -0x64]
loader_00561d80:
    MOV EDX,dword ptr [EBP + -0x34]
loader_00561d83:
    PUSH ECX
    PUSH EDX
    PUSH EAX
    MOV ECX,EDX
    CALL loaderBlockNameId
    CMP dword ptr [ESP],EAX
    POP EAX
    POP EDX
    POP ECX
loader_00561d86:
    JZ loader_00561d8d
loader_00561d88:
    INC dword ptr [EBP + -0x44]
loader_00561d8b:
    JMP loader_00561d66
loader_00561d8d:
    MOV ECX,dword ptr [EBP + -0x30]
loader_00561d90:
    CALL VehicleSelectedSegment
loader_00561d95:
    MOV dword ptr [EBP - 0x2e8],0x3f800000
loader_00561d9f:
    XOR EAX,EAX
loader_00561da1:
    LEA EBX,[EBP - 0x2c4]
loader_00561da7:
    MOV dword ptr [EBP - 0x2e4],EAX
loader_00561dad:
    LEA EDX,[EBP - 0x2e8]
loader_00561db3:
    MOV ECX,dword ptr [EBP + -0x34]
loader_00561db6:
    MOV dword ptr [EBP - 0x2e0],EAX
loader_00561dbc:
    PUSH EDX
loader_00561dbd:
    PUSH offset loaderText009dd200
loader_00561dc2:
    PUSH EBX
loader_00561dc3:
    CALL loaderBlockPoint3
loader_00561dc8:
    MOV EAX,dword ptr [EBP - 0x2c4]
loader_00561dce:
    XOR ESI,ESI
loader_00561dd0:
    LEA ECX,[EBP - 0x2d0]
loader_00561dd6:
    MOV dword ptr [EBP - 0x370],EAX
loader_00561ddc:
    MOV EDX,dword ptr [EBP - 0x2c0]
loader_00561de2:
    MOV EBX,dword ptr [EBP - 0x2bc]
loader_00561de8:
    MOV dword ptr [EBP - 0x36c],EDX
loader_00561dee:
    LEA EDI,[EBP - 0x2f4]
loader_00561df4:
    MOV dword ptr [EBP - 0x368],EBX
loader_00561dfa:
    MOV dword ptr [EBP - 0x2f4],ESI
loader_00561e00:
    MOV dword ptr [EBP - 0x2f0],0x3f800000
loader_00561e0a:
    MOV dword ptr [EBP - 0x2ec],ESI
loader_00561e10:
    PUSH EDI
loader_00561e11:
    PUSH offset loaderText009dd208
loader_00561e16:
    PUSH ECX
loader_00561e17:
    MOV ECX,dword ptr [EBP + -0x34]
loader_00561e1a:
    CALL loaderBlockPoint3
loader_00561e1f:
    MOV EAX,dword ptr [EBP - 0x2d0]
loader_00561e25:
    MOV EDX,dword ptr [EBP - 0x2cc]
loader_00561e2b:
    MOV EBX,dword ptr [EBP - 0x2c8]
loader_00561e31:
    MOV dword ptr [EBP - 0x364],EAX
loader_00561e37:
    XOR ESI,ESI
loader_00561e39:
    LEA ECX,[EBP - 0x2dc]
loader_00561e3f:
    MOV dword ptr [EBP - 0x360],EDX
loader_00561e45:
    LEA EDI,[EBP - 0x300]
loader_00561e4b:
    MOV dword ptr [EBP - 0x35c],EBX
loader_00561e51:
    MOV dword ptr [EBP - 0x300],ESI
loader_00561e57:
    MOV dword ptr [EBP - 0x2fc],ESI
loader_00561e5d:
    MOV dword ptr [EBP - 0x2f8],0x3f800000
loader_00561e67:
    PUSH EDI
loader_00561e68:
    PUSH offset loaderText009dd210
loader_00561e6d:
    PUSH ECX
loader_00561e6e:
    MOV ECX,dword ptr [EBP + -0x34]
loader_00561e71:
    CALL loaderBlockPoint3
loader_00561e76:
    MOV EAX,dword ptr [EBP - 0x2dc]
loader_00561e7c:
    MOV EDX,dword ptr [EBP - 0x2d8]
loader_00561e82:
    MOV ECX,dword ptr [EBP - 0x2d4]
loader_00561e88:
    MOV dword ptr [EBP - 0x358],EAX
loader_00561e8e:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009a10e8]
    MOV EBX,dword ptr [EAX]
    POP EAX
loader_00561e94:
    TEST EBX,EBX
loader_00561e96:
    MOV dword ptr [EBP - 0x354],EDX
loader_00561e9c:
    MOV dword ptr [EBP - 0x350],ECX
loader_00561ea2:
    MOV dword ptr [EBP + -0x4c],EBX
loader_00561ea5:
    JZ loader_005639dd
loader_00561eab:
    MOV ECX,dword ptr [EBP + -0x4c]
loader_00561eae:
    CALL loaderResetBlock
loader_00561eb3:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009a10e8]
    MOV EBX,dword ptr [EAX]
    POP EAX
loader_00561eb9:
    MOV ECX,dword ptr [EBP + -0x34]
loader_00561ebc:
    PUSH offset loaderText009dd1cc
loader_00561ec1:
    CALL loaderFindName
loader_00561ec6:
    PUSH -0x1
loader_00561ec8:
    MOV ECX,dword ptr [EBP + -0x34]
loader_00561ecb:
    PUSH EAX
loader_00561ecc:
    CALL loaderFindNextBlock
loader_00561ed1:
    TEST EAX,EAX
loader_00561ed3:
    JZ loader_005639d6
loader_00561ed9:
    XOR EDX,EDX
loader_00561edb:
    LEA ESI,[EBP - 0x318]
loader_00561ee1:
    LEA EBX,[EBP - 0x30c]
loader_00561ee7:
    MOV dword ptr [EBP - 0x30c],EDX
loader_00561eed:
    MOV ECX,EAX
loader_00561eef:
    MOV dword ptr [EBP - 0x308],EDX
loader_00561ef5:
    MOV dword ptr [EBP - 0x304],EDX
loader_00561efb:
    PUSH EBX
loader_00561efc:
    PUSH offset loaderText009cdc48
loader_00561f01:
    PUSH ESI
loader_00561f02:
    CALL loaderBlockPoint3
loader_00561f07:
    FLD dword ptr [EBP - 0x318]
loader_00561f0d:
    MOV EAX,dword ptr [EBP + -0x30]
loader_00561f10:
    MOV ECX,dword ptr [EBP + -0x34]
loader_00561f13:
    FSUB dword ptr [EAX + 0xa40]
loader_00561f19:
    FLD dword ptr [EBP - 0x314]
loader_00561f1f:
    FSUB dword ptr [EAX + 0xa44]
loader_00561f25:
    FLD dword ptr [EBP - 0x310]
loader_00561f2b:
    FSUB dword ptr [EAX + 0xa48]
loader_00561f31:
    FXCH ST(2)
loader_00561f33:
    FSTP dword ptr [EBP - 0x248]
loader_00561f39:
    FSTP dword ptr [EBP - 0x244]
loader_00561f3f:
    FSTP dword ptr [EBP - 0x240]
loader_00561f45:
    MOV EDX,dword ptr [EBP - 0x248]
loader_00561f4b:
    MOV EBX,dword ptr [EBP - 0x244]
loader_00561f51:
    MOV dword ptr [EBP - 0x34c],EDX
loader_00561f57:
    MOV ESI,dword ptr [EBP - 0x240]
loader_00561f5d:
    MOV dword ptr [EBP - 0x348],EBX
loader_00561f63:
    MOV dword ptr [EBP - 0x344],ESI
loader_00561f69:
    PUSH offset loaderText009bc520
loader_00561f6e:
    PUSH offset loaderText009bd4a4
loader_00561f73:
    CALL loaderBlockString
loader_00561f78:
    MOV dword ptr [EBP + -0x4c],EAX
loader_00561f7b:
    LEA EAX,[EBP - 0x1d4]
loader_00561f81:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00561f87:
    MOV EDX,0x0
loader_00561f8c:
    MOV dword ptr [EBP - 0x320],EAX
loader_00561f92:
    MOV dword ptr [EBP - 0x1cc],EDX
loader_00561f98:
    MOV dword ptr [EBP - 0x1d0],EDX
loader_00561f9e:
    MOV dword ptr [EBP - 0x1d4],EDX
loader_00561fa4:
    MOV dword ptr [EBP - 0x1c8],ECX
loader_00561faa:
    MOV dword ptr [EBP + -0x4],0x1
loader_00561fb1:
    MOV EAX,dword ptr [EBP + -0x4c]
loader_00561fb4:
    TEST EAX,EAX
loader_00561fb6:
    JZ loader_00562034
loader_00561fbc:
    MOV EDI,EAX
loader_00561fbe:
    XOR EAX,EAX
loader_00561fc0:
    MOV DH,byte ptr [EDI]
loader_00561fc2:
    MOV ECX,EDI
loader_00561fc4:
    TEST DH,DH
loader_00561fc6:
    JZ loader_00561fd0
loader_00561fc8:
    INC ECX
loader_00561fc9:
    INC EAX
loader_00561fca:
    MOV DL,byte ptr [ECX]
loader_00561fcc:
    TEST DL,DL
loader_00561fce:
    JNZ loader_00561fc8
loader_00561fd0:
    MOV ESI,EAX
loader_00561fd2:
    INC ESI
loader_00561fd3:
    CMP ESI,dword ptr [EBP - 0x1d4]
loader_00561fd9:
    JG loader_00561fe9
loader_00561fdb:
    MOV dword ptr [EBP - 0x1d0],ESI
loader_00561fe1:
    MOV EBX,dword ptr [EBP - 0x1cc]
loader_00561fe7:
    JMP loader_00562026
loader_00561fe9:
    MOV ECX,dword ptr [EBP - 0x1c8]
loader_00561fef:
    MOV EDX,dword ptr [ECX]
loader_00561ff1:
    MOV dword ptr [EBP + -0x5c],ECX
loader_00561ff4:
    PUSH ESI
loader_00561ff5:
    PUSH dword ptr [EBP - 0x1cc]
loader_00561ffb:
    CALL dword ptr [EDX + 0x20]
loader_00561ffe:
    MOV EBX,EAX
loader_00562000:
    MOV ECX,dword ptr [EBP + -0x5c]
loader_00562003:
    MOV EDX,dword ptr [ECX]
loader_00562005:
    PUSH EBX
loader_00562006:
    CALL dword ptr [EDX + 0x8]
loader_00562009:
    TEST EBX,EBX
loader_0056200b:
    JZ loader_00562034
loader_00562011:
    MOV dword ptr [EBP - 0x1d0],ESI
loader_00562017:
    SHR EAX,0x0
loader_0056201a:
    MOV dword ptr [EBP - 0x1d4],EAX
loader_00562020:
    MOV dword ptr [EBP - 0x1cc],EBX
loader_00562026:
    PUSH ESI
loader_00562027:
    MOV EDX,dword ptr [EBP + -0x4c]
loader_0056202a:
    PUSH EDX
loader_0056202b:
    PUSH EBX
loader_0056202c:
    CALL loaderCopyBytes
loader_00562031:
    ADD ESP,0xc
loader_00562034:
    MOV dword ptr [EBP + -0x4],0x2
loader_0056203b:
    LEA EAX,[EBP - 0x1f4]
loader_00562041:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00562047:
    MOV EDX,0x0
loader_0056204c:
    MOV dword ptr [EBP - 0x328],EAX
loader_00562052:
    MOV dword ptr [EBP - 0x1ec],EDX
loader_00562058:
    MOV dword ptr [EBP - 0x1f0],EDX
loader_0056205e:
    MOV dword ptr [EBP - 0x1f4],EDX
loader_00562064:
    MOV dword ptr [EBP - 0x1e8],ECX
loader_0056206a:
    MOV dword ptr [EBP + -0x4],0x3
loader_00562071:
    MOV EAX,offset loaderText009dd1cc
loader_00562076:
    TEST EAX,EAX
loader_00562078:
    JZ loader_005620f9
loader_0056207e:
    MOV EAX,dword ptr [EBP - 0x1f4]
loader_00562084:
    CMP EAX,0xb
loader_00562087:
    JL loader_0056209b
loader_00562089:
    MOV dword ptr [EBP - 0x1f0],0xb
loader_00562093:
    MOV EBX,dword ptr [EBP - 0x1ec]
loader_00562099:
    JMP loader_005620db
loader_0056209b:
    MOV ESI,dword ptr [EBP - 0x1e8]
loader_005620a1:
    MOV EAX,dword ptr [ESI]
loader_005620a3:
    MOV ECX,ESI
loader_005620a5:
    PUSH 0xb
loader_005620a7:
    PUSH dword ptr [EBP - 0x1ec]
loader_005620ad:
    CALL dword ptr [EAX + 0x20]
loader_005620b0:
    MOV EBX,EAX
loader_005620b2:
    MOV EDX,dword ptr [ESI]
loader_005620b4:
    MOV ECX,ESI
loader_005620b6:
    PUSH EBX
loader_005620b7:
    CALL dword ptr [EDX + 0x8]
loader_005620ba:
    TEST EBX,EBX
loader_005620bc:
    JZ loader_005620f9
loader_005620c2:
    MOV dword ptr [EBP - 0x1f0],0xb
loader_005620cc:
    SHR EAX,0x0
loader_005620cf:
    MOV dword ptr [EBP - 0x1f4],EAX
loader_005620d5:
    MOV dword ptr [EBP - 0x1ec],EBX
loader_005620db:
    MOV ECX,offset loaderText009dd1cc
loader_005620e0:
    MOV ESI,dword ptr [ECX]
loader_005620e2:
    MOV EDI,dword ptr [ECX + 0x4]
loader_005620e5:
    MOV dword ptr [EBX],ESI
loader_005620e7:
    MOVZX EDX,word ptr [ECX + 0x8]
loader_005620eb:
    MOV dword ptr [EBX + 0x4],EDI
loader_005620ee:
    MOV word ptr [EBX + 0x8],DX
loader_005620f2:
    MOVZX EDX,byte ptr [ECX + 0xa]
loader_005620f6:
    MOV byte ptr [EBX + 0xa],DL
loader_005620f9:
    MOV dword ptr [EBP + -0x4],0x4
loader_00562100:
    LEA EDX,[EBP - 0x2b8]
loader_00562106:
    LEA EAX,[EBP - 0x1d4]
loader_0056210c:
    LEA ECX,[EBP - 0x1f4]
loader_00562112:
    PUSH EAX
loader_00562113:
    PUSH EDX
loader_00562114:
    CALL loaderConcatString
loader_00562119:
    MOV dword ptr [EBP + -0x4],0x5
loader_00562120:
    LEA EDX,[EBP - 0x370]
loader_00562126:
    LEA EAX,[EBP - 0x2b8]
loader_0056212c:
    MOV ECX,dword ptr [EBP + -0x30]
loader_0056212f:
    PUSH EAX
loader_00562130:
    PUSH EDX
loader_00562131:
    CALL loaderAddPart
loader_00562136:
    MOV dword ptr [EBP + -0x2c],EAX
loader_00562139:
    LEA EAX,[EBP - 0x2b8]
loader_0056213f:
    MOV dword ptr [EBP - 0x1b0],EAX
loader_00562145:
    MOV dword ptr [EBP + -0x4],0x6
loader_0056214c:
    MOV dword ptr [EBP + -0x4],0x4
loader_00562153:
    MOV EAX,dword ptr [EBP - 0x2b0]
loader_00562159:
    TEST EAX,EAX
loader_0056215b:
    JZ loader_00562169
loader_0056215d:
    MOV ECX,dword ptr [EBP - 0x2ac]
loader_00562163:
    MOV EDX,dword ptr [ECX]
loader_00562165:
    PUSH EAX
loader_00562166:
    CALL dword ptr [EDX + 0x24]
loader_00562169:
    LEA EAX,[EBP - 0x1f4]
loader_0056216f:
    MOV dword ptr [EBP - 0x1b8],EAX
loader_00562175:
    MOV dword ptr [EBP + -0x4],0x7
loader_0056217c:
    MOV dword ptr [EBP + -0x4],0x2
loader_00562183:
    MOV EAX,dword ptr [EBP - 0x1ec]
loader_00562189:
    TEST EAX,EAX
loader_0056218b:
    JZ loader_00562199
loader_0056218d:
    MOV ECX,dword ptr [EBP - 0x1e8]
loader_00562193:
    MOV EDX,dword ptr [ECX]
loader_00562195:
    PUSH EAX
loader_00562196:
    CALL dword ptr [EDX + 0x24]
loader_00562199:
    MOV EAX,dword ptr [EBP + -0x30]
loader_0056219c:
    MOV EDX,dword ptr [EAX + 0x4c4]
loader_005621a2:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal0092adf8]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_005621a8:
    MOV dword ptr [EBP + -0x60],EDX
loader_005621ab:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009a10e8]
    MOV EBX,dword ptr [EAX]
    POP EAX
loader_005621b1:
    TEST EBX,EBX
loader_005621b3:
    MOV dword ptr [EBP + -0x4c],ECX
loader_005621b6:
    MOV dword ptr [EBP + -0x50],EBX
loader_005621b9:
    JZ loader_0056398d
loader_005621bf:
    MOV ECX,dword ptr [EBP + -0x50]
loader_005621c2:
    CALL loaderResetBlock
loader_005621c7:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009a10e8]
    MOV EBX,dword ptr [EAX]
    POP EAX
loader_005621cd:
    MOV EAX,dword ptr [EBP + -0x4c]
loader_005621d0:
    MOV ECX,dword ptr [EBP + 0x8]
loader_005621d3:
    PUSH EAX
loader_005621d4:
    CALL loaderFindName
loader_005621d9:
    PUSH -0x1
loader_005621db:
    MOV ECX,dword ptr [EBP + 0x8]
loader_005621de:
    PUSH EAX
loader_005621df:
    CALL loaderFindNextBlock
loader_005621e4:
    TEST EAX,EAX
loader_005621e6:
    JZ loader_00563986
loader_005621ec:
    PUSH 0x0
loader_005621ee:
    MOV ECX,EAX
loader_005621f0:
    PUSH offset loaderText009d956c
loader_005621f5:
    CALL loaderBlockString
loader_005621fa:
    MOV dword ptr [EBP + -0x50],EAX
loader_005621fd:
    LEA EAX,[EBP - 0x1e4]
loader_00562203:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00562209:
    MOV EDX,0x0
loader_0056220e:
    MOV dword ptr [EBP - 0x330],EAX
loader_00562214:
    MOV dword ptr [EBP - 0x1dc],EDX
loader_0056221a:
    MOV dword ptr [EBP - 0x1e0],EDX
loader_00562220:
    MOV dword ptr [EBP - 0x1e4],EDX
loader_00562226:
    MOV dword ptr [EBP - 0x1d8],ECX
loader_0056222c:
    MOV dword ptr [EBP + -0x4],0x9
loader_00562233:
    MOV EAX,dword ptr [EBP + -0x50]
loader_00562236:
    TEST EAX,EAX
loader_00562238:
    JZ loader_005622b6
loader_0056223e:
    MOV EDI,EAX
loader_00562240:
    XOR EAX,EAX
loader_00562242:
    MOV DH,byte ptr [EDI]
loader_00562244:
    MOV ECX,EDI
loader_00562246:
    TEST DH,DH
loader_00562248:
    JZ loader_00562252
loader_0056224a:
    INC ECX
loader_0056224b:
    INC EAX
loader_0056224c:
    MOV DL,byte ptr [ECX]
loader_0056224e:
    TEST DL,DL
loader_00562250:
    JNZ loader_0056224a
loader_00562252:
    MOV ESI,EAX
loader_00562254:
    INC ESI
loader_00562255:
    CMP ESI,dword ptr [EBP - 0x1e4]
loader_0056225b:
    JG loader_0056226b
loader_0056225d:
    MOV dword ptr [EBP - 0x1e0],ESI
loader_00562263:
    MOV EBX,dword ptr [EBP - 0x1dc]
loader_00562269:
    JMP loader_005622a8
loader_0056226b:
    MOV ECX,dword ptr [EBP - 0x1d8]
loader_00562271:
    MOV EDX,dword ptr [ECX]
loader_00562273:
    MOV dword ptr [EBP + -0x5c],ECX
loader_00562276:
    PUSH ESI
loader_00562277:
    PUSH dword ptr [EBP - 0x1dc]
loader_0056227d:
    CALL dword ptr [EDX + 0x20]
loader_00562280:
    MOV EBX,EAX
loader_00562282:
    MOV ECX,dword ptr [EBP + -0x5c]
loader_00562285:
    MOV EDX,dword ptr [ECX]
loader_00562287:
    PUSH EBX
loader_00562288:
    CALL dword ptr [EDX + 0x8]
loader_0056228b:
    TEST EBX,EBX
loader_0056228d:
    JZ loader_005622b6
loader_00562293:
    MOV dword ptr [EBP - 0x1e0],ESI
loader_00562299:
    SHR EAX,0x0
loader_0056229c:
    MOV dword ptr [EBP - 0x1e4],EAX
loader_005622a2:
    MOV dword ptr [EBP - 0x1dc],EBX
loader_005622a8:
    PUSH ESI
loader_005622a9:
    MOV EDX,dword ptr [EBP + -0x50]
loader_005622ac:
    PUSH EDX
loader_005622ad:
    PUSH EBX
loader_005622ae:
    CALL loaderCopyBytes
loader_005622b3:
    ADD ESP,0xc
loader_005622b6:
    MOV dword ptr [EBP + -0x4],0xa
loader_005622bd:
    MOV EAX,dword ptr [EBP - 0x1dc]
loader_005622c3:
    TEST EAX,EAX
loader_005622c5:
    MOV dword ptr [EBP + -0x4c],EAX
loader_005622c8:
    JZ loader_0056397c
loader_005622ce:
    CMP dword ptr [EBP - 0x1e0],0x0
loader_005622d5:
    JLE loader_0056397c
loader_005622db:
    MOV EDI,EAX
loader_005622dd:
    MOV ESI,offset loaderText009bc520
loader_005622e2:
    MOV DL,byte ptr [EDI]
loader_005622e4:
    CMP DL,byte ptr [ESI]
loader_005622e6:
    JNZ loader_00562302
loader_005622e8:
    OR DL,DL
loader_005622ea:
    JZ loader_005622fe
loader_005622ec:
    MOV DL,byte ptr [EDI + 0x1]
loader_005622ef:
    CMP DL,byte ptr [ESI + 0x1]
loader_005622f2:
    JNZ loader_00562302
loader_005622f4:
    ADD EDI,0x2
loader_005622f7:
    ADD ESI,0x2
loader_005622fa:
    OR DL,DL
loader_005622fc:
    JNZ loader_005622e2
loader_005622fe:
    XOR EAX,EAX
loader_00562300:
    JMP loader_00562307
loader_00562302:
    SBB EAX,EAX
loader_00562304:
    OR EAX,0x1
loader_00562307:
    TEST EAX,EAX
loader_00562309:
    JZ loader_0056232d
loader_0056230b:
    MOV EAX,dword ptr [EBP + -0x4c]
loader_0056230e:
    TEST EAX,EAX
loader_00562310:
    JZ loader_0056396f
loader_00562316:
    CMP dword ptr [EBP - 0x1e0],0x0
loader_0056231d:
    JLE loader_0056396f
loader_00562323:
    MOV ECX,EAX
loader_00562325:
    CALL loaderFindMaterial
loader_0056232a:
    MOV dword ptr [EBP + -0x60],EAX
loader_0056232d:
    PUSH 0x3f333333
loader_00562332:
    MOV ECX,dword ptr [EBP + -0x34]
loader_00562335:
    PUSH offset loaderText009dd218
loader_0056233a:
    CALL loaderBlockReal
loader_0056233f:
    FSTP dword ptr [EBP + -0x58]
loader_00562342:
    PUSH 0x3dcccccd
loader_00562347:
    MOV ECX,dword ptr [EBP + -0x34]
loader_0056234a:
    PUSH offset loaderText009dd228
loader_0056234f:
    CALL loaderBlockReal
loader_00562354:
    FSTP dword ptr [EBP + -0x38]
loader_00562357:
    PUSH 0x6
loader_00562359:
    MOV ECX,dword ptr [EBP + -0x34]
loader_0056235c:
    PUSH offset loaderText009dd238
loader_00562361:
    CALL loaderBlockInteger
loader_00562366:
    MOV EBX,EAX
loader_00562368:
    FLD dword ptr [loaderConstant008fc9fc]
loader_0056236e:
    LEA ECX,[EBP - 0x19c]
loader_00562374:
    FMUL dword ptr [EBP + -0x58]
loader_00562377:
    FSUB dword ptr [EBP + -0x38]
loader_0056237a:
    FSTP dword ptr [EBP + -0x3c]
loader_0056237d:
    CALL loaderInitializeElement
loader_00562382:
    FLD dword ptr [loaderConstant008fc9f0]
loader_00562388:
    FSTP dword ptr [EBP + -0x20]
loader_0056238b:
    FLD dword ptr [EBP + -0x3c]
loader_0056238e:
    FCHS
loader_00562390:
    FSTP dword ptr [EBP + -0x40]
loader_00562393:
    MOV dword ptr [EBP - 0x84],EBX
loader_00562399:
    FILD dword ptr [EBP - 0x84]
loader_0056239f:
    FSTP dword ptr [EBP + -0x48]
loader_005623a2:
    XOR EAX,EAX
loader_005623a4:
    MOV dword ptr [EBP - 0xf8],EAX
loader_005623aa:
    MOV dword ptr [EBP - 0xf4],EAX
loader_005623b0:
    MOV dword ptr [EBP - 0xf0],EAX
loader_005623b6:
    MOV dword ptr [EBP - 0xec],EAX
loader_005623bc:
    MOV dword ptr [EBP - 0xe8],EAX
loader_005623c2:
    MOV dword ptr [EBP - 0xe4],EAX
loader_005623c8:
    MOV dword ptr [EBP - 0xe0],EAX
loader_005623ce:
    MOV dword ptr [EBP - 0xdc],EAX
loader_005623d4:
    MOV dword ptr [EBP - 0xd8],EAX
loader_005623da:
    MOV dword ptr [EBP - 0xd4],EAX
loader_005623e0:
    MOV dword ptr [EBP - 0xd0],EAX
loader_005623e6:
    MOV dword ptr [EBP - 0xcc],EAX
loader_005623ec:
    FLD dword ptr [loaderConstant008fc9ec]
loader_005623f2:
    MOV EDX,0x3f800000
loader_005623f7:
    MOV dword ptr [EBP - 0xd8],EDX
loader_005623fd:
    FLD dword ptr [loaderConstant008fc9ec]
loader_00562403:
    FLD dword ptr [loaderConstant008fc9f0]
loader_00562409:
    FLD dword ptr [EBP + -0x20]
loader_0056240c:
    FCOMP ST(1)
loader_0056240e:
    FNSTSW AX
loader_00562410:
    SAHF
loader_00562411:
    JZ loader_00563952
loader_00562417:
    FSTP ST(1)
loader_00562419:
    FLD dword ptr [EBP + -0x20]
loader_0056241c:
    FSINCOS
loader_0056241e:
    FST dword ptr [EBP - 0xe8]
loader_00562424:
    FLD ST(1)
loader_00562426:
    FCHS
loader_00562428:
    FXCH ST(1)
loader_0056242a:
    FST dword ptr [EBP - 0xf8]
loader_00562430:
    FXCH ST(2)
loader_00562432:
    FST dword ptr [EBP - 0xec]
loader_00562438:
    FXCH ST(1)
loader_0056243a:
    FSTP dword ptr [EBP - 0xf4]
loader_00562440:
    XOR ECX,ECX
loader_00562442:
    MOV dword ptr [EBP - 0x94],ECX
loader_00562448:
    FLD dword ptr [EBP + -0x3c]
loader_0056244b:
    FMUL ST(1), ST(0)
loader_0056244d:
    FSTP dword ptr [EBP - 0x90]
loader_00562453:
    MOV dword ptr [EBP - 0x8c],ECX
loader_00562459:
    FXCH ST(1)
loader_0056245b:
    FMUL dword ptr [EBP - 0x94]
loader_00562461:
    FADD dword ptr [EBP - 0xd4]
loader_00562467:
    FADDP ST(1), ST(0)
loader_00562469:
    FLD dword ptr [EBP - 0xe0]
loader_0056246f:
    FMUL dword ptr [EBP - 0x8c]
loader_00562475:
    FADDP ST(1), ST(0)
loader_00562477:
    FSTP dword ptr [EBP - 0xbc]
loader_0056247d:
    FLD dword ptr [EBP - 0xf4]
loader_00562483:
    FMUL dword ptr [EBP - 0x94]
loader_00562489:
    FADD dword ptr [EBP - 0xd0]
loader_0056248f:
    FLD dword ptr [EBP - 0xe8]
loader_00562495:
    FMUL dword ptr [EBP - 0x90]
loader_0056249b:
    FADDP ST(1), ST(0)
loader_0056249d:
    FLD dword ptr [EBP - 0xdc]
loader_005624a3:
    FMUL dword ptr [EBP - 0x8c]
loader_005624a9:
    FADDP ST(1), ST(0)
loader_005624ab:
    FSTP dword ptr [EBP - 0xb8]
loader_005624b1:
    FLD dword ptr [EBP - 0xf0]
loader_005624b7:
    FMUL dword ptr [EBP - 0x94]
loader_005624bd:
    FADD dword ptr [EBP - 0xcc]
loader_005624c3:
    FLD dword ptr [EBP - 0xe4]
loader_005624c9:
    FMUL dword ptr [EBP - 0x90]
loader_005624cf:
    FADDP ST(1), ST(0)
loader_005624d1:
    FLD dword ptr [EBP - 0xd8]
loader_005624d7:
    FMUL dword ptr [EBP - 0x8c]
loader_005624dd:
    FADDP ST(1), ST(0)
loader_005624df:
    FSTP dword ptr [EBP - 0xb4]
loader_005624e5:
    MOV dword ptr [EBP - 0xa0],ECX
loader_005624eb:
    FLD dword ptr [EBP + -0x40]
loader_005624ee:
    FST dword ptr [EBP - 0x9c]
loader_005624f4:
    MOV dword ptr [EBP - 0x98],ECX
loader_005624fa:
    FLD dword ptr [EBP - 0xf8]
loader_00562500:
    FMUL dword ptr [EBP - 0xa0]
loader_00562506:
    FADD dword ptr [EBP - 0xd4]
loader_0056250c:
    FXCH ST(1)
loader_0056250e:
    FMUL dword ptr [EBP - 0xec]
loader_00562514:
    FADDP ST(1), ST(0)
loader_00562516:
    FLD dword ptr [EBP - 0xe0]
loader_0056251c:
    FMUL dword ptr [EBP - 0x98]
loader_00562522:
    FADDP ST(1), ST(0)
loader_00562524:
    FSTP dword ptr [EBP - 0xc8]
loader_0056252a:
    FLD dword ptr [EBP - 0xf4]
loader_00562530:
    FMUL dword ptr [EBP - 0xa0]
loader_00562536:
    FADD dword ptr [EBP - 0xd0]
loader_0056253c:
    FLD dword ptr [EBP - 0xe8]
loader_00562542:
    FMUL dword ptr [EBP - 0x9c]
loader_00562548:
    FADDP ST(1), ST(0)
loader_0056254a:
    FLD dword ptr [EBP - 0xdc]
loader_00562550:
    FMUL dword ptr [EBP - 0x98]
loader_00562556:
    FADDP ST(1), ST(0)
loader_00562558:
    FSTP dword ptr [EBP - 0xc4]
loader_0056255e:
    FLD dword ptr [EBP - 0xf0]
loader_00562564:
    FMUL dword ptr [EBP - 0xa0]
loader_0056256a:
    FADD dword ptr [EBP - 0xcc]
loader_00562570:
    FLD dword ptr [EBP - 0xe4]
loader_00562576:
    FMUL dword ptr [EBP - 0x9c]
loader_0056257c:
    FADDP ST(1), ST(0)
loader_0056257e:
    FLD dword ptr [EBP - 0xd8]
loader_00562584:
    FMUL dword ptr [EBP - 0x98]
loader_0056258a:
    FADDP ST(1), ST(0)
loader_0056258c:
    FSTP dword ptr [EBP - 0xc0]
loader_00562592:
    MOV EBX,dword ptr [EBP - 0xbc]
loader_00562598:
    MOV ESI,dword ptr [EBP - 0xb8]
loader_0056259e:
    FLD dword ptr [EBP - 0xbc]
loader_005625a4:
    MOV EDI,dword ptr [EBP - 0xb4]
loader_005625aa:
    MOV EAX,dword ptr [EBP - 0xc8]
loader_005625b0:
    MOV dword ptr [EBP - 0x19c],EBX
loader_005625b6:
    FLD dword ptr [EBP - 0xb8]
loader_005625bc:
    FST dword ptr [EBP + -0x18]
loader_005625bf:
    MOV dword ptr [EBP - 0x198],ESI
loader_005625c5:
    FLD dword ptr [EBP - 0xb4]
loader_005625cb:
    FST dword ptr [EBP + -0x1c]
loader_005625ce:
    MOV dword ptr [EBP - 0x194],EDI
loader_005625d4:
    FLD dword ptr [EBP - 0xc8]
loader_005625da:
    FST dword ptr [EBP + -0x24]
loader_005625dd:
    FSUB st(0), ST(3)
loader_005625df:
    MOV dword ptr [EBP - 0x190],EAX
loader_005625e5:
    MOV EAX,dword ptr [EBP - 0xc4]
loader_005625eb:
    FLD dword ptr [EBP - 0xc4]
loader_005625f1:
    FST dword ptr [EBP + -0x28]
loader_005625f4:
    MOV dword ptr [EBP - 0x18c],EAX
loader_005625fa:
    MOV EAX,dword ptr [EBP - 0xc0]
loader_00562600:
    MOV dword ptr [EBP - 0x188],EAX
loader_00562606:
    FSUBRP ST(3), ST(0)
loader_00562608:
    FLD dword ptr [EBP + -0x38]
loader_0056260b:
    FST dword ptr [EBP - 0x13c]
loader_00562611:
    FMUL st(0), ST(0)
loader_00562613:
    FSTP dword ptr [EBP - 0x138]
loader_00562619:
    FST dword ptr [EBP + -0x14]
loader_0056261c:
    FLD dword ptr [EBP - 0xc0]
loader_00562622:
    FLD ST(0)
loader_00562624:
    FSUBRP ST(3), ST(0)
loader_00562626:
    FXCH ST(1)
loader_00562628:
    FMUL st(0), ST(0)
loader_0056262a:
    FLD ST(3)
loader_0056262c:
    FMUL st(0), ST(0)
loader_0056262e:
    FADDP ST(1), ST(0)
loader_00562630:
    FLD ST(2)
loader_00562632:
    FMUL st(0), ST(0)
loader_00562634:
    FADDP ST(1), ST(0)
loader_00562636:
    FLD dword ptr [loaderConstant008fca00]
loader_0056263c:
    FCOM ST(1)
loader_0056263e:
    FNSTSW AX
loader_00562640:
    SAHF
loader_00562641:
    JBE loader_00562645
loader_00562643:
    FST ST(1)
loader_00562645:
    FSTP ST(0)
loader_00562647:
    FST dword ptr [EBP - 0x130]
loader_0056264d:
    FSQRT
loader_0056264f:
    FCOM ST(5)
loader_00562651:
    FNSTSW AX
loader_00562653:
    SAHF
loader_00562654:
    FST dword ptr [EBP - 0x134]
loader_0056265a:
    JZ loader_0056392a
loader_00562660:
    FSTP ST(5)
loader_00562662:
    FSTP ST(5)
loader_00562664:
    FLD dword ptr [EBP + -0x14]
loader_00562667:
    FDIV st(0), ST(4)
loader_00562669:
    FXCH ST(2)
loader_0056266b:
    FDIV st(0), ST(4)
loader_0056266d:
    FXCH ST(2)
loader_0056266f:
    FST dword ptr [EBP - 0x184]
loader_00562675:
    FXCH ST(4)
loader_00562677:
    FDIVP ST(1), ST(0)
loader_00562679:
    FXCH ST(1)
loader_0056267b:
    FST dword ptr [EBP - 0x180]
loader_00562681:
    FXCH ST(1)
loader_00562683:
    FST dword ptr [EBP - 0x17c]
loader_00562689:
    FXCH ST(3)
loader_0056268b:
    FXCH ST(4)
loader_0056268d:
    FXCH ST(1)
loader_0056268f:
    FLD ST(4)
loader_00562691:
    FCHS
loader_00562693:
    FLD ST(1)
loader_00562695:
    FCHS
loader_00562697:
    FLD ST(5)
loader_00562699:
    FCHS
loader_0056269b:
    FXCH ST(5)
loader_0056269d:
    FMULP ST(2), ST(0)
loader_0056269f:
    FXCH ST(3)
loader_005626a1:
    FMULP ST(5), ST(0)
loader_005626a3:
    LEA EAX,[EBP - 0xb0]
loader_005626a9:
    FXCH ST(2)
loader_005626ab:
    FMUL dword ptr [EBP + -0x18]
loader_005626ae:
    FADDP ST(2), ST(0)
loader_005626b0:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_005626b6:
    FXCH ST(2)
loader_005626b8:
    FMUL dword ptr [EBP + -0x1c]
loader_005626bb:
    FADDP ST(1), ST(0)
loader_005626bd:
    MOV EDX,0x0
loader_005626c2:
    FSTP dword ptr [EBP - 0x12c]
loader_005626c8:
    FXCH ST(2)
loader_005626ca:
    FMUL dword ptr [EBP + -0x24]
loader_005626cd:
    FXCH ST(2)
loader_005626cf:
    FMUL dword ptr [EBP + -0x28]
loader_005626d2:
    FADDP ST(2), ST(0)
loader_005626d4:
    FADDP ST(1), ST(0)
loader_005626d6:
    FSTP dword ptr [EBP - 0x128]
loader_005626dc:
    MOV dword ptr [EBP - 0x100],EAX
loader_005626e2:
    MOV dword ptr [EBP - 0xa8],EDX
loader_005626e8:
    MOV dword ptr [EBP - 0xac],EDX
loader_005626ee:
    MOV dword ptr [EBP - 0xb0],EDX
loader_005626f4:
    MOV dword ptr [EBP - 0xa4],ECX
loader_005626fa:
    MOV dword ptr [EBP + -0x4],0xb
loader_00562701:
    MOV EAX,offset loaderText009dd248
loader_00562706:
    TEST EAX,EAX
loader_00562708:
    JZ loader_00562786
loader_0056270e:
    MOV EAX,dword ptr [EBP - 0xb0]
loader_00562714:
    CMP EAX,0x10
loader_00562717:
    JL loader_0056272b
loader_00562719:
    MOV dword ptr [EBP - 0xac],0x10
loader_00562723:
    MOV EBX,dword ptr [EBP - 0xa8]
loader_00562729:
    JMP loader_0056276b
loader_0056272b:
    MOV ESI,dword ptr [EBP - 0xa4]
loader_00562731:
    MOV EAX,dword ptr [ESI]
loader_00562733:
    MOV ECX,ESI
loader_00562735:
    PUSH 0x10
loader_00562737:
    PUSH dword ptr [EBP - 0xa8]
loader_0056273d:
    CALL dword ptr [EAX + 0x20]
loader_00562740:
    MOV EBX,EAX
loader_00562742:
    MOV EDX,dword ptr [ESI]
loader_00562744:
    MOV ECX,ESI
loader_00562746:
    PUSH EBX
loader_00562747:
    CALL dword ptr [EDX + 0x8]
loader_0056274a:
    TEST EBX,EBX
loader_0056274c:
    JZ loader_00562786
loader_00562752:
    MOV dword ptr [EBP - 0xac],0x10
loader_0056275c:
    SHR EAX,0x0
loader_0056275f:
    MOV dword ptr [EBP - 0xb0],EAX
loader_00562765:
    MOV dword ptr [EBP - 0xa8],EBX
loader_0056276b:
    MOV EDI,offset loaderText009dd248
loader_00562770:
    MOV EDX,dword ptr [EDI]
loader_00562772:
    MOV ECX,dword ptr [EDI + 0x4]
loader_00562775:
    MOV dword ptr [EBX],EDX
loader_00562777:
    MOV ESI,dword ptr [EDI + 0x8]
loader_0056277a:
    MOV EDX,dword ptr [EDI + 0xc]
loader_0056277d:
    MOV dword ptr [EBX + 0x4],ECX
loader_00562780:
    MOV dword ptr [EBX + 0x8],ESI
loader_00562783:
    MOV dword ptr [EBX + 0xc],EDX
loader_00562786:
    MOV dword ptr [EBP + -0x4],0xc
loader_0056278d:
    LEA EBX,[EBP - 0x19c]
loader_00562793:
    LEA EDX,[EBP - 0xb0]
loader_00562799:
    MOV EAX,dword ptr [EBP + -0x60]
loader_0056279c:
    PUSH -0x1
loader_0056279e:
    MOV ESI,dword ptr [EBP + -0x2c]
loader_005627a1:
    MOV ECX,dword ptr [EBP + -0x30]
loader_005627a4:
    PUSH EAX
loader_005627a5:
    PUSH EDX
loader_005627a6:
    PUSH EBX
loader_005627a7:
    PUSH ESI
loader_005627a8:
    CALL AddPhysicalFactoryElement
loader_005627ad:
    LEA EAX,[EBP - 0xb0]
loader_005627b3:
    MOV dword ptr [EBP - 0x88],EAX
loader_005627b9:
    MOV dword ptr [EBP + -0x4],0xd
loader_005627c0:
    MOV dword ptr [EBP + -0x4],0xa
loader_005627c7:
    MOV EAX,dword ptr [EBP - 0xa8]
loader_005627cd:
    TEST EAX,EAX
loader_005627cf:
    JZ loader_005627dd
loader_005627d1:
    MOV ECX,dword ptr [EBP - 0xa4]
loader_005627d7:
    MOV EDX,dword ptr [ECX]
loader_005627d9:
    PUSH EAX
loader_005627da:
    CALL dword ptr [EDX + 0x24]
loader_005627dd:
    FLD dword ptr [loaderConstant008fca04]
loader_005627e3:
    FLD dword ptr [EBP + -0x48]
loader_005627e6:
    FDIVR st(0), ST(1)
loader_005627e8:
    FLD dword ptr [EBP + -0x20]
loader_005627eb:
    FADDP ST(1), ST(0)
loader_005627ed:
    FCOM ST(1)
loader_005627ef:
    FXCH ST(1)
loader_005627f1:
    FSTP ST(0)
loader_005627f3:
    FNSTSW AX
loader_005627f5:
    SAHF
loader_005627f6:
    FSTP dword ptr [EBP + -0x20]
loader_005627f9:
    JC loader_005623a2
loader_005627ff:
    FLD dword ptr [EBP + -0x58]
loader_00562802:
    XOR EDX,EDX
loader_00562804:
    FMUL dword ptr [loaderConstant008fc9fc]
loader_0056280a:
    FLD dword ptr [loaderConstant008fc9f0]
loader_00562810:
    MOV dword ptr [EBP - 0x19c],EDX
loader_00562816:
    MOV dword ptr [EBP - 0x198],EDX
loader_0056281c:
    MOV dword ptr [EBP - 0x194],EDX
loader_00562822:
    MOV dword ptr [EBP - 0x190],EDX
loader_00562828:
    MOV dword ptr [EBP - 0x18c],EDX
loader_0056282e:
    MOV dword ptr [EBP - 0x188],EDX
loader_00562834:
    FXCH ST(1)
loader_00562836:
    FST dword ptr [EBP - 0x13c]
loader_0056283c:
    FMUL st(0), ST(0)
loader_0056283e:
    FSTP dword ptr [EBP - 0x138]
loader_00562844:
    FLD dword ptr [loaderConstant008fc9f0]
loader_0056284a:
    FLD dword ptr [loaderConstant008fca00]
loader_00562850:
    FCOM ST(1)
loader_00562852:
    FNSTSW AX
loader_00562854:
    SAHF
loader_00562855:
    FXCH ST(1)
loader_00562857:
    JA loader_0056285b
loader_00562859:
    FST ST(1)
loader_0056285b:
    FSTP ST(0)
loader_0056285d:
    FST dword ptr [EBP - 0x130]
loader_00562863:
    FSQRT
loader_00562865:
    FCOM ST(1)
loader_00562867:
    FNSTSW AX
loader_00562869:
    FST dword ptr [EBP - 0x134]
loader_0056286f:
    SAHF
loader_00562870:
    JZ loader_005638fb
loader_00562876:
    FLD dword ptr [loaderConstant008fc9f0]
loader_0056287c:
    FDIV st(0), ST(1)
loader_0056287e:
    FST dword ptr [EBP - 0x184]
loader_00562884:
    FLD dword ptr [loaderConstant008fc9f0]
loader_0056288a:
    FDIV st(0), ST(2)
loader_0056288c:
    FST dword ptr [EBP - 0x180]
loader_00562892:
    FLD dword ptr [loaderConstant008fc9f0]
loader_00562898:
    FDIVRP ST(3), ST(0)
loader_0056289a:
    FXCH ST(2)
loader_0056289c:
    FST dword ptr [EBP - 0x17c]
loader_005628a2:
    FXCH ST(1)
loader_005628a4:
    FXCH ST(2)
loader_005628a6:
    FXCH ST(1)
loader_005628a8:
    FLD ST(2)
loader_005628aa:
    FCHS
loader_005628ac:
    FLD ST(2)
loader_005628ae:
    FCHS
loader_005628b0:
    FLD ST(2)
loader_005628b2:
    FCHS
loader_005628b4:
    FXCH ST(2)
loader_005628b6:
    FMUL st(0), ST(6)
loader_005628b8:
    FXCH ST(1)
loader_005628ba:
    FMUL st(0), ST(6)
loader_005628bc:
    FADDP ST(1), ST(0)
loader_005628be:
    FXCH ST(1)
loader_005628c0:
    FMUL st(0), ST(5)
loader_005628c2:
    FADDP ST(1), ST(0)
loader_005628c4:
    FXCH ST(3)
loader_005628c6:
    FMUL st(0), ST(4)
loader_005628c8:
    FXCH ST(3)
loader_005628ca:
    FSTP dword ptr [EBP - 0x12c]
loader_005628d0:
    FXCH ST(1)
loader_005628d2:
    FMUL st(0), ST(3)
loader_005628d4:
    FADDP ST(2), ST(0)
loader_005628d6:
    FMULP ST(2), ST(0)
loader_005628d8:
    FADDP ST(1), ST(0)
loader_005628da:
    LEA EAX,[EBP - 0x2a8]
loader_005628e0:
    FSTP dword ptr [EBP - 0x128]
loader_005628e6:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_005628ec:
    MOV EDX,0x0
loader_005628f1:
    MOV dword ptr [EBP - 0x3a0],EAX
loader_005628f7:
    MOV dword ptr [EBP - 0x2a0],EDX
loader_005628fd:
    MOV dword ptr [EBP - 0x2a4],EDX
loader_00562903:
    MOV dword ptr [EBP - 0x2a8],EDX
loader_00562909:
    MOV dword ptr [EBP - 0x29c],ECX
loader_0056290f:
    MOV dword ptr [EBP + -0x4],0xe
loader_00562916:
    MOV EAX,offset loaderText009dd258
loader_0056291b:
    TEST EAX,EAX
loader_0056291d:
    JZ loader_005629a7
loader_00562923:
    MOV EAX,dword ptr [EBP - 0x2a8]
loader_00562929:
    CMP EAX,0x10
loader_0056292c:
    JL loader_00562943
loader_0056292e:
    MOV dword ptr [EBP - 0x2a4],0x10
loader_00562938:
    MOV EAX,dword ptr [EBP - 0x2a0]
loader_0056293e:
    MOV dword ptr [EBP + -0x54],EAX
loader_00562941:
    JMP loader_00562989
loader_00562943:
    MOV EBX,dword ptr [EBP - 0x29c]
loader_00562949:
    MOV EAX,dword ptr [EBX]
loader_0056294b:
    MOV ECX,EBX
loader_0056294d:
    PUSH 0x10
loader_0056294f:
    PUSH dword ptr [EBP - 0x2a0]
loader_00562955:
    CALL dword ptr [EAX + 0x20]
loader_00562958:
    MOV dword ptr [EBP + -0x54],EAX
loader_0056295b:
    MOV EDX,dword ptr [EBX]
loader_0056295d:
    MOV ECX,EBX
loader_0056295f:
    PUSH EAX
loader_00562960:
    CALL dword ptr [EDX + 0x8]
loader_00562963:
    MOV EDX,dword ptr [EBP + -0x54]
loader_00562966:
    TEST EDX,EDX
loader_00562968:
    JZ loader_005629a7
loader_0056296e:
    MOV dword ptr [EBP - 0x2a4],0x10
loader_00562978:
    SHR EAX,0x0
loader_0056297b:
    MOV dword ptr [EBP - 0x2a8],EAX
loader_00562981:
    MOV EAX,EDX
loader_00562983:
    MOV dword ptr [EBP - 0x2a0],EAX
loader_00562989:
    MOV EBX,offset loaderText009dd258
loader_0056298e:
    MOV EAX,dword ptr [EBX]
loader_00562990:
    MOV EDI,dword ptr [EBP + -0x54]
loader_00562993:
    MOV dword ptr [EDI],EAX
loader_00562995:
    MOV EDX,dword ptr [EBX + 0x4]
loader_00562998:
    MOV ECX,dword ptr [EBX + 0x8]
loader_0056299b:
    MOV dword ptr [EDI + 0x4],EDX
loader_0056299e:
    MOV ESI,dword ptr [EBX + 0xc]
loader_005629a1:
    MOV dword ptr [EDI + 0x8],ECX
loader_005629a4:
    MOV dword ptr [EDI + 0xc],ESI
loader_005629a7:
    MOV dword ptr [EBP + -0x4],0xf
loader_005629ae:
    LEA EBX,[EBP - 0x19c]
loader_005629b4:
    LEA EDX,[EBP - 0x2a8]
loader_005629ba:
    MOV EAX,dword ptr [EBP + -0x60]
loader_005629bd:
    PUSH -0x1
loader_005629bf:
    MOV ESI,dword ptr [EBP + -0x2c]
loader_005629c2:
    MOV ECX,dword ptr [EBP + -0x30]
loader_005629c5:
    PUSH EAX
loader_005629c6:
    PUSH EDX
loader_005629c7:
    PUSH EBX
loader_005629c8:
    PUSH ESI
loader_005629c9:
    CALL AddPhysicalFactoryElement
loader_005629ce:
    LEA EAX,[EBP - 0x2a8]
loader_005629d4:
    MOV dword ptr [EBP - 0x220],EAX
loader_005629da:
    MOV dword ptr [EBP + -0x4],0x10
loader_005629e1:
    MOV dword ptr [EBP + -0x4],0xa
loader_005629e8:
    MOV EAX,dword ptr [EBP - 0x2a0]
loader_005629ee:
    TEST EAX,EAX
loader_005629f0:
    JZ loader_005629fe
loader_005629f2:
    MOV ECX,dword ptr [EBP - 0x29c]
loader_005629f8:
    MOV EDX,dword ptr [ECX]
loader_005629fa:
    PUSH EAX
loader_005629fb:
    CALL dword ptr [EDX + 0x24]
loader_005629fe:
    MOV EAX,dword ptr [EBP - 0x1cc]
loader_00562a04:
    TEST EAX,EAX
loader_00562a06:
    MOV dword ptr [EBP + -0x68],EAX
loader_00562a09:
    JZ loader_005638ee
loader_00562a0f:
    CMP dword ptr [EBP - 0x1d0],0x0
loader_00562a16:
    JLE loader_005638ee
loader_00562a1c:
    MOV ECX,dword ptr [EBP + -0x30]
loader_00562a1f:
    LEA EAX,[ECX + 0x4b4]
loader_00562a25:
    MOV EDX,dword ptr [ECX + 0x4b8]
loader_00562a2b:
    MOV dword ptr [EBP + -0x54],EAX
loader_00562a2e:
    LEA EAX,[EDX + 0x1]
loader_00562a31:
    MOV dword ptr [EBP + -0x60],EDX
loader_00562a34:
    MOV EDX,dword ptr [ECX + 0x4b4]
loader_00562a3a:
    CMP EAX,EDX
loader_00562a3c:
    JG loader_00562a48
loader_00562a3e:
    MOV EDX,ECX
loader_00562a40:
    MOV dword ptr [EDX + 0x4b8],EAX
loader_00562a46:
    JMP loader_00562ac1
loader_00562a48:
    ADD EDX,0x8
loader_00562a4b:
    CMP EAX,EDX
loader_00562a4d:
    JG loader_00562a51
loader_00562a4f:
    MOV EAX,EDX
loader_00562a51:
    MOV EDX,ECX
loader_00562a53:
    MOV ECX,dword ptr [EDX + 0x4c0]
loader_00562a59:
    MOV dword ptr [EBP + -0x60],ECX
loader_00562a5c:
    MOV ESI,dword ptr [EDX + 0x4bc]
loader_00562a62:
    LEA EAX,[EAX + EAX*0x4]
loader_00562a65:
    MOV dword ptr [EBP + -0x5c],ESI
loader_00562a68:
    ADD EAX,EAX
loader_00562a6a:
    ADD EAX,EAX
loader_00562a6c:
    LEA EBX,[EAX + EAX*0x1]
loader_00562a6f:
    ADD EBX,EBX
loader_00562a71:
    ADD EBX,EBX
loader_00562a73:
    ADD EBX,EBX
loader_00562a75:
    SUB EBX,EAX
loader_00562a77:
    MOV EDI,dword ptr [ECX]
loader_00562a79:
    PUSH EBX
loader_00562a7a:
    PUSH ESI
loader_00562a7b:
    CALL dword ptr [EDI + 0x1c]
loader_00562a7e:
    MOV EBX,EAX
loader_00562a80:
    MOV ECX,dword ptr [EBP + -0x60]
loader_00562a83:
    MOV ESI,dword ptr [ECX]
loader_00562a85:
    MOV EDX,dword ptr [EBP + -0x5c]
loader_00562a88:
    PUSH EDX
loader_00562a89:
    CALL dword ptr [ESI + 0x8]
loader_00562a8c:
    MOV EDX,EAX
loader_00562a8e:
    MOVZX ECX,BL
loader_00562a91:
    TEST ECX,ECX
loader_00562a93:
    JZ loader_005638af
loader_00562a99:
    MOV EBX,dword ptr [EBP + -0x30]
loader_00562a9c:
    MOV ESI,dword ptr [EBX + 0x4b8]
loader_00562aa2:
    MOV EAX,0x1b4e81b5
loader_00562aa7:
    MUL EDX
loader_00562aa9:
    SHR EDX,0x5
loader_00562aac:
    MOV dword ptr [EBP + -0x60],ESI
loader_00562aaf:
    MOV dword ptr [EBX + 0x4b4],EDX
loader_00562ab5:
    MOV dword ptr [EBX + 0x4bc],ECX
loader_00562abb:
    INC dword ptr [EBX + 0x4b8]
loader_00562ac1:
    MOV EAX,dword ptr [EBP + -0x60]
loader_00562ac4:
    LEA EDX,[EAX + 0x1]
loader_00562ac7:
    CMP EAX,EDX
loader_00562ac9:
    MOV dword ptr [EBP + -0x54],EAX
loader_00562acc:
    MOV dword ptr [EBP + -0x5c],EDX
loader_00562acf:
    JGE loader_00562b9d
loader_00562ad5:
    MOV EAX,dword ptr [EBP + -0x54]
loader_00562ad8:
    LEA EDX,[EAX + EAX*0x4]
loader_00562adb:
    ADD EDX,EDX
loader_00562add:
    ADD EDX,EDX
loader_00562adf:
    LEA EBX,[EDX + EDX*0x1]
loader_00562ae2:
    ADD EBX,EBX
loader_00562ae4:
    ADD EBX,EBX
loader_00562ae6:
    ADD EBX,EBX
loader_00562ae8:
    SUB EBX,EDX
loader_00562aea:
    MOV dword ptr [EBP + -0x4c],EBX
loader_00562aed:
    MOV ECX,dword ptr [EBP + -0x30]
loader_00562af0:
    MOV ESI,dword ptr [ECX + 0x4bc]
loader_00562af6:
    MOV dword ptr [EBP + -0x50],ESI
loader_00562af9:
    ADD EBX,ESI
loader_00562afb:
    JZ loader_00562b8b
loader_00562b01:
    MOV dword ptr [EBP + -0x4],0x12
loader_00562b08:
    MOV EAX,0x0
loader_00562b0d:
    MOV EDI,dword ptr [EBP + -0x4c]
loader_00562b10:
    MOV dword ptr [ESI + EDI*0x1],EAX
loader_00562b13:
    LEA EDX,[EDI + ESI*0x1 + 0x4]
loader_00562b17:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00562b1d:
    MOV dword ptr [EBP - 0x1c0],EDX
loader_00562b23:
    MOV dword ptr [EBP - 0x1bc],ECX
loader_00562b29:
    MOV dword ptr [ESI + EDI*0x1 + 0xc],EAX
loader_00562b2d:
    MOV EBX,dword ptr [EBP - 0x1c0]
loader_00562b33:
    MOV dword ptr [EBX + 0x4],EAX
loader_00562b36:
    MOV EDX,dword ptr [EBP - 0x1c0]
loader_00562b3c:
    MOV dword ptr [EDX],EAX
loader_00562b3e:
    MOV EDX,dword ptr [EBP - 0x1c0]
loader_00562b44:
    MOV EAX,dword ptr [EBP - 0x1bc]
loader_00562b4a:
    MOV dword ptr [EDX + 0xc],EAX
loader_00562b4d:
    MOV dword ptr [EBP + -0x4],0x13
loader_00562b54:
    CMP dword ptr [EBP - 0x1bc],0x0
loader_00562b5b:
    JZ loader_00563810
loader_00562b61:
    MOV EAX,0xffffffff
loader_00562b66:
    MOV ECX,dword ptr [EBP + -0x50]
loader_00562b69:
    MOV EBX,dword ptr [EBP + -0x4c]
loader_00562b6c:
    MOV dword ptr [ECX + EBX*0x1 + 0x74],EAX
loader_00562b70:
    XOR EDX,EDX
loader_00562b72:
    MOV dword ptr [ECX + EBX*0x1 + 0x78],EAX
loader_00562b76:
    MOV dword ptr [ECX + EBX*0x1 + 0x124],EDX
loader_00562b7d:
    MOV dword ptr [ECX + EBX*0x1 + 0x128],EDX
loader_00562b84:
    MOV dword ptr [EBP + -0x4],0xa
loader_00562b8b:
    MOV EAX,dword ptr [EBP + -0x54]
loader_00562b8e:
    INC EAX
loader_00562b8f:
    MOV EDX,dword ptr [EBP + -0x5c]
loader_00562b92:
    MOV dword ptr [EBP + -0x54],EAX
loader_00562b95:
    CMP EAX,EDX
loader_00562b97:
    JL loader_00562ad5
loader_00562b9d:
    MOV EAX,dword ptr [EBP + -0x60]
loader_00562ba0:
    TEST EAX,EAX
loader_00562ba2:
    JL loader_005637db
loader_00562ba8:
    MOV EAX,dword ptr [EBP + -0x60]
loader_00562bab:
    LEA EDX,[EAX + EAX*0x4]
loader_00562bae:
    ADD EDX,EDX
loader_00562bb0:
    ADD EDX,EDX
loader_00562bb2:
    LEA EDI,[EDX + EDX*0x1]
loader_00562bb5:
    ADD EDI,EDI
loader_00562bb7:
    ADD EDI,EDI
loader_00562bb9:
    ADD EDI,EDI
loader_00562bbb:
    SUB EDI,EDX
loader_00562bbd:
    MOV dword ptr [EBP + -0x70],EDI
loader_00562bc0:
    MOV ECX,dword ptr [EBP + -0x30]
loader_00562bc3:
    MOV ESI,dword ptr [ECX + 0x4bc]
loader_00562bc9:
    MOV dword ptr [EBP + -0x54],ESI
loader_00562bcc:
    LEA EBX,[ESI + EDI*0x1]
loader_00562bcf:
    LEA EAX,[EBP - 0x258]
loader_00562bd5:
    MOV dword ptr [EBP + -0x6c],EBX
loader_00562bd8:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV EDX,dword ptr [EAX]
    POP EAX
loader_00562bde:
    MOV dword ptr [EBP - 0x378],EAX
loader_00562be4:
    MOV EAX,0x0
loader_00562be9:
    MOV dword ptr [EBP - 0x250],EAX
loader_00562bef:
    MOV dword ptr [EBP - 0x254],EAX
loader_00562bf5:
    MOV dword ptr [EBP - 0x258],EAX
loader_00562bfb:
    MOV dword ptr [EBP - 0x24c],EDX
loader_00562c01:
    MOV dword ptr [EBP + -0x4],0x14
loader_00562c08:
    MOV EAX,offset loaderText009dd28c
loader_00562c0d:
    TEST EAX,EAX
loader_00562c0f:
    JZ loader_00562c8a
loader_00562c15:
    MOV EAX,dword ptr [EBP - 0x258]
loader_00562c1b:
    CMP EAX,0x9
loader_00562c1e:
    JL loader_00562c32
loader_00562c20:
    MOV dword ptr [EBP - 0x254],0x9
loader_00562c2a:
    MOV EBX,dword ptr [EBP - 0x250]
loader_00562c30:
    JMP loader_00562c74
loader_00562c32:
    MOV ECX,dword ptr [EBP - 0x24c]
loader_00562c38:
    MOV EAX,dword ptr [ECX]
loader_00562c3a:
    MOV dword ptr [EBP + -0x5c],ECX
loader_00562c3d:
    PUSH 0x9
loader_00562c3f:
    PUSH dword ptr [EBP - 0x250]
loader_00562c45:
    CALL dword ptr [EAX + 0x20]
loader_00562c48:
    MOV EBX,EAX
loader_00562c4a:
    MOV ECX,dword ptr [EBP + -0x5c]
loader_00562c4d:
    MOV EDX,dword ptr [ECX]
loader_00562c4f:
    PUSH EBX
loader_00562c50:
    CALL dword ptr [EDX + 0x8]
loader_00562c53:
    TEST EBX,EBX
loader_00562c55:
    JZ loader_00562c8a
loader_00562c5b:
    MOV dword ptr [EBP - 0x254],0x9
loader_00562c65:
    SHR EAX,0x0
loader_00562c68:
    MOV dword ptr [EBP - 0x258],EAX
loader_00562c6e:
    MOV dword ptr [EBP - 0x250],EBX
loader_00562c74:
    MOV EDX,offset loaderText009dd28c
loader_00562c79:
    MOV ESI,dword ptr [EDX]
loader_00562c7b:
    MOV EDI,dword ptr [EDX + 0x4]
loader_00562c7e:
    MOV dword ptr [EBX],ESI
loader_00562c80:
    MOVZX ECX,byte ptr [EDX + 0x8]
loader_00562c84:
    MOV dword ptr [EBX + 0x4],EDI
loader_00562c87:
    MOV byte ptr [EBX + 0x8],CL
loader_00562c8a:
    MOV dword ptr [EBP + -0x4],0x15
loader_00562c91:
    LEA EBX,[EBP - 0x258]
loader_00562c97:
    LEA EDX,[EBP - 0x1d4]
loader_00562c9d:
    MOV EAX,dword ptr [EBP + -0x34]
loader_00562ca0:
    PUSH EAX
loader_00562ca1:
    MOV ECX,dword ptr [EBP + -0x30]
loader_00562ca4:
    PUSH EDX
loader_00562ca5:
    PUSH EBX
loader_00562ca6:
    CALL AddPhysicalFactoryBody
loader_00562cab:
    MOV EDX,dword ptr [EBP + -0x70]
loader_00562cae:
    MOV ECX,dword ptr [EBP + -0x54]
loader_00562cb1:
    MOV dword ptr [EDX + ECX*0x1 + 0x7c],EAX
loader_00562cb5:
    LEA EAX,[EBP - 0x258]
loader_00562cbb:
    MOV dword ptr [EBP - 0x1f8],EAX
loader_00562cc1:
    MOV dword ptr [EBP + -0x4],0x16
loader_00562cc8:
    MOV dword ptr [EBP + -0x4],0xa
loader_00562ccf:
    MOV EAX,dword ptr [EBP - 0x250]
loader_00562cd5:
    TEST EAX,EAX
loader_00562cd7:
    JZ loader_00562ce5
loader_00562cd9:
    MOV ECX,dword ptr [EBP - 0x24c]
loader_00562cdf:
    MOV EDX,dword ptr [ECX]
loader_00562ce1:
    PUSH EAX
loader_00562ce2:
    CALL dword ptr [EDX + 0x24]
loader_00562ce5:
    LEA EAX,[EBP - 0x268]
loader_00562ceb:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00562cf1:
    MOV EDX,0x0
loader_00562cf6:
    MOV dword ptr [EBP - 0x380],EAX
loader_00562cfc:
    MOV dword ptr [EBP - 0x260],EDX
loader_00562d02:
    MOV dword ptr [EBP - 0x264],EDX
loader_00562d08:
    MOV dword ptr [EBP - 0x268],EDX
loader_00562d0e:
    MOV dword ptr [EBP - 0x25c],ECX
loader_00562d14:
    MOV dword ptr [EBP + -0x4],0x17
loader_00562d1b:
    MOV EAX,offset loaderText009dd298
loader_00562d20:
    TEST EAX,EAX
loader_00562d22:
    JZ loader_00562d9d
loader_00562d28:
    MOV EAX,dword ptr [EBP - 0x268]
loader_00562d2e:
    CMP EAX,0x9
loader_00562d31:
    JL loader_00562d45
loader_00562d33:
    MOV dword ptr [EBP - 0x264],0x9
loader_00562d3d:
    MOV EBX,dword ptr [EBP - 0x260]
loader_00562d43:
    JMP loader_00562d87
loader_00562d45:
    MOV ECX,dword ptr [EBP - 0x25c]
loader_00562d4b:
    MOV EAX,dword ptr [ECX]
loader_00562d4d:
    MOV dword ptr [EBP + -0x5c],ECX
loader_00562d50:
    PUSH 0x9
loader_00562d52:
    PUSH dword ptr [EBP - 0x260]
loader_00562d58:
    CALL dword ptr [EAX + 0x20]
loader_00562d5b:
    MOV EBX,EAX
loader_00562d5d:
    MOV ECX,dword ptr [EBP + -0x5c]
loader_00562d60:
    MOV EDX,dword ptr [ECX]
loader_00562d62:
    PUSH EBX
loader_00562d63:
    CALL dword ptr [EDX + 0x8]
loader_00562d66:
    TEST EBX,EBX
loader_00562d68:
    JZ loader_00562d9d
loader_00562d6e:
    MOV dword ptr [EBP - 0x264],0x9
loader_00562d78:
    SHR EAX,0x0
loader_00562d7b:
    MOV dword ptr [EBP - 0x268],EAX
loader_00562d81:
    MOV dword ptr [EBP - 0x260],EBX
loader_00562d87:
    MOV EDX,offset loaderText009dd298
loader_00562d8c:
    MOV ESI,dword ptr [EDX]
loader_00562d8e:
    MOV EDI,dword ptr [EDX + 0x4]
loader_00562d91:
    MOV dword ptr [EBX],ESI
loader_00562d93:
    MOVZX ECX,byte ptr [EDX + 0x8]
loader_00562d97:
    MOV dword ptr [EBX + 0x4],EDI
loader_00562d9a:
    MOV byte ptr [EBX + 0x8],CL
loader_00562d9d:
    MOV dword ptr [EBP + -0x4],0x18
loader_00562da4:
    LEA EBX,[EBP - 0x268]
loader_00562daa:
    LEA EDX,[EBP - 0x1d4]
loader_00562db0:
    MOV EAX,dword ptr [EBP + -0x34]
loader_00562db3:
    PUSH EAX
loader_00562db4:
    MOV ECX,dword ptr [EBP + -0x30]
loader_00562db7:
    PUSH EDX
loader_00562db8:
    PUSH EBX
loader_00562db9:
    CALL AddPhysicalFactoryBody
loader_00562dbe:
    MOV EDX,dword ptr [EBP + -0x70]
loader_00562dc1:
    MOV ECX,dword ptr [EBP + -0x54]
loader_00562dc4:
    MOV dword ptr [EDX + ECX*0x1 + 0x80],EAX
loader_00562dcb:
    LEA EAX,[EBP - 0x268]
loader_00562dd1:
    MOV dword ptr [EBP - 0x200],EAX
loader_00562dd7:
    MOV dword ptr [EBP + -0x4],0x19
loader_00562dde:
    MOV dword ptr [EBP + -0x4],0xa
loader_00562de5:
    MOV EAX,dword ptr [EBP - 0x260]
loader_00562deb:
    TEST EAX,EAX
loader_00562ded:
    JZ loader_00562dfb
loader_00562def:
    MOV ECX,dword ptr [EBP - 0x25c]
loader_00562df5:
    MOV EDX,dword ptr [ECX]
loader_00562df7:
    PUSH EAX
loader_00562df8:
    CALL dword ptr [EDX + 0x24]
loader_00562dfb:
    LEA EAX,[EBP - 0x278]
loader_00562e01:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00562e07:
    MOV EDX,0x0
loader_00562e0c:
    MOV dword ptr [EBP - 0x388],EAX
loader_00562e12:
    MOV dword ptr [EBP - 0x270],EDX
loader_00562e18:
    MOV dword ptr [EBP - 0x274],EDX
loader_00562e1e:
    MOV dword ptr [EBP - 0x278],EDX
loader_00562e24:
    MOV dword ptr [EBP - 0x26c],ECX
loader_00562e2a:
    MOV dword ptr [EBP + -0x4],0x1a
loader_00562e31:
    MOV EAX,offset loaderText009dd1e4
loader_00562e36:
    TEST EAX,EAX
loader_00562e38:
    JZ loader_00562eb3
loader_00562e3e:
    MOV EAX,dword ptr [EBP - 0x278]
loader_00562e44:
    CMP EAX,0x9
loader_00562e47:
    JL loader_00562e5b
loader_00562e49:
    MOV dword ptr [EBP - 0x274],0x9
loader_00562e53:
    MOV EBX,dword ptr [EBP - 0x270]
loader_00562e59:
    JMP loader_00562e9d
loader_00562e5b:
    MOV ECX,dword ptr [EBP - 0x26c]
loader_00562e61:
    MOV EAX,dword ptr [ECX]
loader_00562e63:
    MOV dword ptr [EBP + -0x5c],ECX
loader_00562e66:
    PUSH 0x9
loader_00562e68:
    PUSH dword ptr [EBP - 0x270]
loader_00562e6e:
    CALL dword ptr [EAX + 0x20]
loader_00562e71:
    MOV EBX,EAX
loader_00562e73:
    MOV ECX,dword ptr [EBP + -0x5c]
loader_00562e76:
    MOV EDX,dword ptr [ECX]
loader_00562e78:
    PUSH EBX
loader_00562e79:
    CALL dword ptr [EDX + 0x8]
loader_00562e7c:
    TEST EBX,EBX
loader_00562e7e:
    JZ loader_00562eb3
loader_00562e84:
    MOV dword ptr [EBP - 0x274],0x9
loader_00562e8e:
    SHR EAX,0x0
loader_00562e91:
    MOV dword ptr [EBP - 0x278],EAX
loader_00562e97:
    MOV dword ptr [EBP - 0x270],EBX
loader_00562e9d:
    MOV EDX,offset loaderText009dd1e4
loader_00562ea2:
    MOV ESI,dword ptr [EDX]
loader_00562ea4:
    MOV EDI,dword ptr [EDX + 0x4]
loader_00562ea7:
    MOV dword ptr [EBX],ESI
loader_00562ea9:
    MOVZX ECX,byte ptr [EDX + 0x8]
loader_00562ead:
    MOV dword ptr [EBX + 0x4],EDI
loader_00562eb0:
    MOV byte ptr [EBX + 0x8],CL
loader_00562eb3:
    MOV dword ptr [EBP + -0x4],0x1b
loader_00562eba:
    LEA EBX,[EBP - 0x278]
loader_00562ec0:
    LEA EDX,[EBP - 0x1d4]
loader_00562ec6:
    MOV EAX,dword ptr [EBP + -0x34]
loader_00562ec9:
    PUSH EAX
loader_00562eca:
    MOV ECX,dword ptr [EBP + -0x30]
loader_00562ecd:
    PUSH EDX
loader_00562ece:
    PUSH EBX
loader_00562ecf:
    CALL AddPhysicalFactoryBody
loader_00562ed4:
    MOV EDX,dword ptr [EBP + -0x70]
loader_00562ed7:
    MOV ECX,dword ptr [EBP + -0x54]
loader_00562eda:
    MOV dword ptr [EDX + ECX*0x1 + 0x84],EAX
loader_00562ee1:
    LEA EAX,[EBP - 0x278]
loader_00562ee7:
    MOV dword ptr [EBP - 0x208],EAX
loader_00562eed:
    MOV dword ptr [EBP + -0x4],0x1c
loader_00562ef4:
    MOV dword ptr [EBP + -0x4],0xa
loader_00562efb:
    MOV EAX,dword ptr [EBP - 0x270]
loader_00562f01:
    TEST EAX,EAX
loader_00562f03:
    JZ loader_00562f11
loader_00562f05:
    MOV ECX,dword ptr [EBP - 0x26c]
loader_00562f0b:
    MOV EDX,dword ptr [ECX]
loader_00562f0d:
    PUSH EAX
loader_00562f0e:
    CALL dword ptr [EDX + 0x24]
loader_00562f11:
    LEA EAX,[EBP - 0x288]
loader_00562f17:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00562f1d:
    MOV EDX,0x0
loader_00562f22:
    MOV dword ptr [EBP - 0x390],EAX
loader_00562f28:
    MOV dword ptr [EBP - 0x280],EDX
loader_00562f2e:
    MOV dword ptr [EBP - 0x284],EDX
loader_00562f34:
    MOV dword ptr [EBP - 0x288],EDX
loader_00562f3a:
    MOV dword ptr [EBP - 0x27c],ECX
loader_00562f40:
    MOV dword ptr [EBP + -0x4],0x1d
loader_00562f47:
    MOV EAX,offset loaderText009dd1d8
loader_00562f4c:
    TEST EAX,EAX
loader_00562f4e:
    JZ loader_00562fc9
loader_00562f54:
    MOV EAX,dword ptr [EBP - 0x288]
loader_00562f5a:
    CMP EAX,0x9
loader_00562f5d:
    JL loader_00562f71
loader_00562f5f:
    MOV dword ptr [EBP - 0x284],0x9
loader_00562f69:
    MOV EBX,dword ptr [EBP - 0x280]
loader_00562f6f:
    JMP loader_00562fb3
loader_00562f71:
    MOV ECX,dword ptr [EBP - 0x27c]
loader_00562f77:
    MOV EAX,dword ptr [ECX]
loader_00562f79:
    MOV dword ptr [EBP + -0x5c],ECX
loader_00562f7c:
    PUSH 0x9
loader_00562f7e:
    PUSH dword ptr [EBP - 0x280]
loader_00562f84:
    CALL dword ptr [EAX + 0x20]
loader_00562f87:
    MOV EBX,EAX
loader_00562f89:
    MOV ECX,dword ptr [EBP + -0x5c]
loader_00562f8c:
    MOV EDX,dword ptr [ECX]
loader_00562f8e:
    PUSH EBX
loader_00562f8f:
    CALL dword ptr [EDX + 0x8]
loader_00562f92:
    TEST EBX,EBX
loader_00562f94:
    JZ loader_00562fc9
loader_00562f9a:
    MOV dword ptr [EBP - 0x284],0x9
loader_00562fa4:
    SHR EAX,0x0
loader_00562fa7:
    MOV dword ptr [EBP - 0x288],EAX
loader_00562fad:
    MOV dword ptr [EBP - 0x280],EBX
loader_00562fb3:
    MOV EDX,offset loaderText009dd1d8
loader_00562fb8:
    MOV ESI,dword ptr [EDX]
loader_00562fba:
    MOV EDI,dword ptr [EDX + 0x4]
loader_00562fbd:
    MOV dword ptr [EBX],ESI
loader_00562fbf:
    MOVZX ECX,byte ptr [EDX + 0x8]
loader_00562fc3:
    MOV dword ptr [EBX + 0x4],EDI
loader_00562fc6:
    MOV byte ptr [EBX + 0x8],CL
loader_00562fc9:
    MOV dword ptr [EBP + -0x4],0x1e
loader_00562fd0:
    LEA EBX,[EBP - 0x288]
loader_00562fd6:
    LEA EDX,[EBP - 0x1d4]
loader_00562fdc:
    MOV EAX,dword ptr [EBP + -0x34]
loader_00562fdf:
    PUSH EAX
loader_00562fe0:
    MOV ECX,dword ptr [EBP + -0x30]
loader_00562fe3:
    PUSH EDX
loader_00562fe4:
    PUSH EBX
loader_00562fe5:
    CALL AddPhysicalFactoryBody
loader_00562fea:
    MOV EDX,dword ptr [EBP + -0x70]
loader_00562fed:
    MOV ECX,dword ptr [EBP + -0x54]
loader_00562ff0:
    MOV dword ptr [EDX + ECX*0x1 + 0x88],EAX
loader_00562ff7:
    LEA EAX,[EBP - 0x288]
loader_00562ffd:
    MOV dword ptr [EBP - 0x210],EAX
loader_00563003:
    MOV dword ptr [EBP + -0x4],0x1f
loader_0056300a:
    MOV dword ptr [EBP + -0x4],0xa
loader_00563011:
    MOV EAX,dword ptr [EBP - 0x280]
loader_00563017:
    TEST EAX,EAX
loader_00563019:
    JZ loader_00563027
loader_0056301b:
    MOV ECX,dword ptr [EBP - 0x27c]
loader_00563021:
    MOV EDX,dword ptr [ECX]
loader_00563023:
    PUSH EAX
loader_00563024:
    CALL dword ptr [EDX + 0x24]
loader_00563027:
    LEA EAX,[EBP - 0x298]
loader_0056302d:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00563033:
    MOV EDX,0x0
loader_00563038:
    MOV dword ptr [EBP - 0x398],EAX
loader_0056303e:
    MOV dword ptr [EBP - 0x290],EDX
loader_00563044:
    MOV dword ptr [EBP - 0x294],EDX
loader_0056304a:
    MOV dword ptr [EBP - 0x298],EDX
loader_00563050:
    MOV dword ptr [EBP - 0x28c],ECX
loader_00563056:
    MOV dword ptr [EBP + -0x4],0x20
loader_0056305d:
    MOV EAX,offset loaderText009dd2a4
loader_00563062:
    TEST EAX,EAX
loader_00563064:
    JZ loader_005630df
loader_0056306a:
    MOV EAX,dword ptr [EBP - 0x298]
loader_00563070:
    CMP EAX,0x9
loader_00563073:
    JL loader_00563087
loader_00563075:
    MOV dword ptr [EBP - 0x294],0x9
loader_0056307f:
    MOV EBX,dword ptr [EBP - 0x290]
loader_00563085:
    JMP loader_005630c9
loader_00563087:
    MOV ECX,dword ptr [EBP - 0x28c]
loader_0056308d:
    MOV EAX,dword ptr [ECX]
loader_0056308f:
    MOV dword ptr [EBP + -0x5c],ECX
loader_00563092:
    PUSH 0x9
loader_00563094:
    PUSH dword ptr [EBP - 0x290]
loader_0056309a:
    CALL dword ptr [EAX + 0x20]
loader_0056309d:
    MOV EBX,EAX
loader_0056309f:
    MOV ECX,dword ptr [EBP + -0x5c]
loader_005630a2:
    MOV EDX,dword ptr [ECX]
loader_005630a4:
    PUSH EBX
loader_005630a5:
    CALL dword ptr [EDX + 0x8]
loader_005630a8:
    TEST EBX,EBX
loader_005630aa:
    JZ loader_005630df
loader_005630b0:
    MOV dword ptr [EBP - 0x294],0x9
loader_005630ba:
    SHR EAX,0x0
loader_005630bd:
    MOV dword ptr [EBP - 0x298],EAX
loader_005630c3:
    MOV dword ptr [EBP - 0x290],EBX
loader_005630c9:
    MOV EDX,offset loaderText009dd2a4
loader_005630ce:
    MOV ESI,dword ptr [EDX]
loader_005630d0:
    MOV EDI,dword ptr [EDX + 0x4]
loader_005630d3:
    MOV dword ptr [EBX],ESI
loader_005630d5:
    MOVZX ECX,byte ptr [EDX + 0x8]
loader_005630d9:
    MOV dword ptr [EBX + 0x4],EDI
loader_005630dc:
    MOV byte ptr [EBX + 0x8],CL
loader_005630df:
    MOV dword ptr [EBP + -0x4],0x21
loader_005630e6:
    LEA EBX,[EBP - 0x298]
loader_005630ec:
    LEA EDX,[EBP - 0x1d4]
loader_005630f2:
    MOV EAX,dword ptr [EBP + -0x34]
loader_005630f5:
    PUSH EAX
loader_005630f6:
    MOV ECX,dword ptr [EBP + -0x30]
loader_005630f9:
    PUSH EDX
loader_005630fa:
    PUSH EBX
loader_005630fb:
    CALL AddPhysicalFactoryBody
loader_00563100:
    MOV EDX,dword ptr [EBP + -0x70]
loader_00563103:
    MOV ECX,dword ptr [EBP + -0x54]
loader_00563106:
    MOV dword ptr [EDX + ECX*0x1 + 0x8c],EAX
loader_0056310d:
    LEA EAX,[EBP - 0x298]
loader_00563113:
    MOV dword ptr [EBP - 0x218],EAX
loader_00563119:
    MOV dword ptr [EBP + -0x4],0x22
loader_00563120:
    MOV dword ptr [EBP + -0x4],0xa
loader_00563127:
    MOV EAX,dword ptr [EBP - 0x290]
loader_0056312d:
    TEST EAX,EAX
loader_0056312f:
    JZ loader_0056313d
loader_00563131:
    MOV ECX,dword ptr [EBP - 0x28c]
loader_00563137:
    MOV EDX,dword ptr [ECX]
loader_00563139:
    PUSH EAX
loader_0056313a:
    CALL dword ptr [EDX + 0x24]
loader_0056313d:
    MOV EAX,dword ptr [EBP + -0x70]
loader_00563140:
    MOV EDX,dword ptr [EBP + -0x54]
loader_00563143:
    CMP dword ptr [EAX + EDX*0x1 + 0x7c],0x0
loader_00563148:
    JL loader_005636e3
loader_0056314e:
    CMP dword ptr [EAX + EDX*0x1 + 0x80],0x0
loader_00563156:
    JL loader_005636e3
loader_0056315c:
    CMP dword ptr [EAX + EDX*0x1 + 0x84],0x0
loader_00563164:
    JL loader_005636e3
loader_0056316a:
    CMP dword ptr [EAX + EDX*0x1 + 0x88],0x0
loader_00563172:
    JL loader_005636e3
loader_00563178:
    CMP dword ptr [EAX + EDX*0x1 + 0x8c],0x0
loader_00563180:
    JL loader_005636e3
loader_00563186:
    MOV ECX,dword ptr [EBP + -0x30]
loader_00563189:
    MOV EAX,dword ptr [ECX + 0x1f0]
loader_0056318f:
    DEC EAX
loader_00563190:
    MOV EBX,dword ptr [EBP + -0x70]
loader_00563193:
    MOV ESI,EDX
loader_00563195:
    MOV EDI,dword ptr [EBP + -0x60]
loader_00563198:
    MOV dword ptr [EBX + ESI*0x1 + 0x90],EAX
loader_0056319f:
    MOV EDX,dword ptr [ECX + 0x22c]
loader_005631a5:
    MOV EAX,dword ptr [EBP + -0x2c]
loader_005631a8:
    MOV dword ptr [EBX + ESI*0x1 + 0x94],EDX
loader_005631af:
    MOV dword ptr [EAX + 0xe4],EDI
loader_005631b5:
    CALL VehicleSelectedSegment
loader_005631ba:
    FLD dword ptr [EAX + 0x50]
loader_005631bd:
    MOV EDX,ESI
loader_005631bf:
    MOV ECX,dword ptr [EBP + -0x30]
loader_005631c2:
    FLD dword ptr [EAX + 0x40]
loader_005631c5:
    FMUL st(0), ST(1)
loader_005631c7:
    FST dword ptr [EBP + -0x14]
loader_005631ca:
    FLD dword ptr [EAX + 0x44]
loader_005631cd:
    FLD ST(0)
loader_005631cf:
    FMUL dword ptr [EAX + 0x54]
loader_005631d2:
    FST dword ptr [EBP + -0x18]
loader_005631d5:
    FLD dword ptr [EAX + 0x4c]
loader_005631d8:
    FLD ST(0)
loader_005631da:
    FMUL dword ptr [EAX + 0x5c]
loader_005631dd:
    FST dword ptr [EBP + -0x1c]
loader_005631e0:
    FLD dword ptr [EAX + 0x60]
loader_005631e3:
    FMULP ST(5), ST(0)
loader_005631e5:
    FLD dword ptr [EAX + 0x58]
loader_005631e8:
    FLD ST(0)
loader_005631ea:
    FMULP ST(4), ST(0)
loader_005631ec:
    FXCH ST(3)
loader_005631ee:
    FADDP ST(5), ST(0)
loader_005631f0:
    FLD dword ptr [EAX + 0x48]
loader_005631f3:
    FLD ST(0)
loader_005631f5:
    FMULP ST(2), ST(0)
loader_005631f7:
    FXCH ST(1)
loader_005631f9:
    FADDP ST(5), ST(0)
loader_005631fb:
    FMUL st(0), ST(5)
loader_005631fd:
    FMULP ST(2), ST(0)
loader_005631ff:
    FXCH ST(1)
loader_00563201:
    FSUBP ST(3), ST(0)
loader_00563203:
    FLD ST(1)
loader_00563205:
    FMULP ST(1), ST(0)
loader_00563207:
    FLD ST(3)
loader_00563209:
    FLD dword ptr [EAX + 0x60]
loader_0056320c:
    FMUL ST(2), ST(0)
loader_0056320e:
    FXCH ST(2)
loader_00563210:
    FSUBP ST(4), ST(0)
loader_00563212:
    FLD dword ptr [EAX + 0x54]
loader_00563215:
    FLD ST(0)
loader_00563217:
    FXCH ST(2)
loader_00563219:
    FMUL st(0), ST(3)
loader_0056321b:
    FLD dword ptr [EAX + 0x5c]
loader_0056321e:
    FMUL ST(3), ST(0)
loader_00563220:
    FXCH ST(5)
loader_00563222:
    FCHS
loader_00563224:
    FXCH ST(3)
loader_00563226:
    FMUL dword ptr [EAX + 0x40]
loader_00563229:
    FSUBP ST(6), ST(0)
loader_0056322b:
    FLD ST(4)
loader_0056322d:
    FMUL st(0), ST(2)
loader_0056322f:
    FSUBP ST(1), ST(0)
loader_00563231:
    FDIV st(0), ST(5)
loader_00563233:
    FST dword ptr [EBP + -0x20]
loader_00563236:
    FXCH ST(2)
loader_00563238:
    FMUL st(0), ST(3)
loader_0056323a:
    FXCH ST(2)
loader_0056323c:
    FSTP dword ptr [EBP - 0x3f0]
loader_00563242:
    MOV EBX,dword ptr [EBP - 0x3f0]
loader_00563248:
    FLD dword ptr [EAX + 0x48]
loader_0056324b:
    FMUL ST(4), ST(0)
loader_0056324d:
    FXCH ST(4)
loader_0056324f:
    FADDP ST(2), ST(0)
loader_00563251:
    FXCH ST(1)
loader_00563253:
    FDIV st(0), ST(4)
loader_00563255:
    FXCH ST(3)
loader_00563257:
    FMUL ST(5), ST(0)
loader_00563259:
    FXCH ST(3)
loader_0056325b:
    FST dword ptr [EBP + -0x24]
loader_0056325e:
    FSTP dword ptr [EBP - 0x3ec]
loader_00563264:
    FLD dword ptr [EBP + -0x18]
loader_00563267:
    FSUBRP ST(5), ST(0)
loader_00563269:
    FXCH ST(3)
loader_0056326b:
    FDIV ST(4), ST(0)
loader_0056326d:
    FXCH ST(4)
loader_0056326f:
    FST dword ptr [EBP + -0x18]
loader_00563272:
    MOV ESI,dword ptr [EBP - 0x3ec]
loader_00563278:
    FSTP dword ptr [EBP - 0x3e8]
loader_0056327e:
    MOV EDI,dword ptr [EBP - 0x3e8]
loader_00563284:
    FLD dword ptr [EAX + 0x4c]
loader_00563287:
    FLD ST(0)
loader_00563289:
    FCHS
loader_0056328b:
    FMUL st(0), ST(2)
loader_0056328d:
    FLD dword ptr [EAX + 0x58]
loader_00563290:
    FLD ST(0)
loader_00563292:
    FMUL st(0), ST(6)
loader_00563294:
    FADDP ST(2), ST(0)
loader_00563296:
    FXCH ST(1)
loader_00563298:
    FDIV st(0), ST(6)
loader_0056329a:
    FST dword ptr [EBP + -0x28]
loader_0056329d:
    FSTP dword ptr [EBP - 0x3e4]
loader_005632a3:
    FLD ST(0)
loader_005632a5:
    FMUL st(0), ST(4)
loader_005632a7:
    FLD dword ptr [EAX + 0x40]
loader_005632aa:
    FMUL ST(4), ST(0)
loader_005632ac:
    FXCH ST(1)
loader_005632ae:
    FSUBP ST(4), ST(0)
loader_005632b0:
    FXCH ST(3)
loader_005632b2:
    FDIV st(0), ST(6)
loader_005632b4:
    FXCH ST(3)
loader_005632b6:
    FCHS
loader_005632b8:
    FMUL ST(5), ST(0)
loader_005632ba:
    FXCH ST(3)
loader_005632bc:
    FST dword ptr [EBP + -0x38]
loader_005632bf:
    FXCH ST(2)
loader_005632c1:
    FMUL ST(4), ST(0)
loader_005632c3:
    FXCH ST(4)
loader_005632c5:
    FADDP ST(5), ST(0)
loader_005632c7:
    FXCH ST(1)
loader_005632c9:
    FST dword ptr [EBP - 0x3e0]
loader_005632cf:
    FXCH ST(4)
loader_005632d1:
    FDIV st(0), ST(5)
loader_005632d3:
    FST dword ptr [EBP + -0x3c]
loader_005632d6:
    FXCH ST(4)
loader_005632d8:
    FCHS
loader_005632da:
    FXCH ST(4)
loader_005632dc:
    FST dword ptr [EBP - 0x3dc]
loader_005632e2:
    FCHS
loader_005632e4:
    FLD dword ptr [EAX + 0x50]
loader_005632e7:
    FMUL st(0), ST(2)
loader_005632e9:
    FLD dword ptr [EBP + -0x1c]
loader_005632ec:
    FSUBRP ST(1), ST(0)
loader_005632ee:
    FDIV st(0), ST(6)
loader_005632f0:
    FST dword ptr [EBP - 0x3d8]
loader_005632f6:
    FXCH ST(3)
loader_005632f8:
    FMUL dword ptr [EAX + 0x5c]
loader_005632fb:
    FLD dword ptr [EAX + 0x44]
loader_005632fe:
    FMUL ST(3), ST(0)
loader_00563300:
    FXCH ST(3)
loader_00563302:
    FADDP ST(1), ST(0)
loader_00563304:
    FDIV st(0), ST(6)
loader_00563306:
    FXCH ST(2)
loader_00563308:
    FMULP ST(4), ST(0)
loader_0056330a:
    FXCH ST(1)
loader_0056330c:
    FST dword ptr [EBP - 0x3d4]
loader_00563312:
    FLD dword ptr [EBP + -0x14]
loader_00563315:
    FSUBRP ST(4), ST(0)
loader_00563317:
    FXCH ST(5)
loader_00563319:
    FDIVP ST(3), ST(0)
loader_0056331b:
    FXCH ST(2)
loader_0056331d:
    FST dword ptr [EBP + -0x14]
loader_00563320:
    FST dword ptr [EBP - 0x3d0]
loader_00563326:
    FLD dword ptr [EBP + -0x20]
loader_00563329:
    FLD ST(0)
loader_0056332b:
    FCHS
loader_0056332d:
    FMUL dword ptr [EAX + 0x64]
loader_00563330:
    FXCH ST(2)
loader_00563332:
    FCHS
loader_00563334:
    FLD dword ptr [EBP + -0x28]
loader_00563337:
    FCHS
loader_00563339:
    FMUL dword ptr [EAX + 0x68]
loader_0056333c:
    FADDP ST(3), ST(0)
loader_0056333e:
    FLD ST(3)
loader_00563340:
    FCHS
loader_00563342:
    FMUL dword ptr [EAX + 0x6c]
loader_00563345:
    FADDP ST(3), ST(0)
loader_00563347:
    FXCH ST(2)
loader_00563349:
    FSTP dword ptr [EBP - 0x3cc]
loader_0056334f:
    FLD dword ptr [EBP + -0x24]
loader_00563352:
    FLD ST(0)
loader_00563354:
    FCHS
loader_00563356:
    FMUL dword ptr [EAX + 0x64]
loader_00563359:
    FXCH ST(6)
loader_0056335b:
    FMUL dword ptr [EAX + 0x68]
loader_0056335e:
    FADDP ST(6), ST(0)
loader_00563360:
    FLD ST(6)
loader_00563362:
    FCHS
loader_00563364:
    FMUL dword ptr [EAX + 0x6c]
loader_00563367:
    FADDP ST(6), ST(0)
loader_00563369:
    FXCH ST(5)
loader_0056336b:
    FSTP dword ptr [EBP - 0x3c8]
loader_00563371:
    FLD dword ptr [EBP + -0x18]
loader_00563374:
    FLD ST(0)
loader_00563376:
    FCHS
loader_00563378:
    FMUL dword ptr [EAX + 0x64]
loader_0056337b:
    FXCH ST(5)
loader_0056337d:
    FMUL dword ptr [EAX + 0x68]
loader_00563380:
    FADDP ST(5), ST(0)
loader_00563382:
    FXCH ST(2)
loader_00563384:
    FMUL dword ptr [EAX + 0x6c]
loader_00563387:
    FADDP ST(4), ST(0)
loader_00563389:
    MOV EAX,dword ptr [EBP - 0x3e4]
loader_0056338f:
    FXCH ST(3)
loader_00563391:
    FSTP dword ptr [EBP - 0x3c4]
loader_00563397:
    MOV dword ptr [EBP - 0x420],EBX
loader_0056339d:
    MOV dword ptr [EBP - 0x41c],ESI
loader_005633a3:
    MOV ESI,dword ptr [ECX + 0x1c4]
loader_005633a9:
    MOV dword ptr [EBP - 0x418],EDI
loader_005633af:
    MOV dword ptr [EBP - 0x414],EAX
loader_005633b5:
    MOV EAX,dword ptr [EBP - 0x3e0]
loader_005633bb:
    MOV dword ptr [EBP - 0x410],EAX
loader_005633c1:
    MOV EAX,dword ptr [EBP - 0x3dc]
loader_005633c7:
    MOV dword ptr [EBP - 0x40c],EAX
loader_005633cd:
    MOV EAX,dword ptr [EBP - 0x3d8]
loader_005633d3:
    MOV dword ptr [EBP - 0x408],EAX
loader_005633d9:
    MOV EAX,dword ptr [EBP - 0x3d4]
loader_005633df:
    MOV dword ptr [EBP - 0x404],EAX
loader_005633e5:
    MOV EAX,dword ptr [EBP - 0x3d0]
loader_005633eb:
    MOV dword ptr [EBP - 0x400],EAX
loader_005633f1:
    MOV EAX,dword ptr [EBP + -0x70]
loader_005633f4:
    MOV EBX,dword ptr [EAX + EDX*0x1 + 0x8c]
loader_005633fb:
    ADD EBX,EBX
loader_005633fd:
    ADD EBX,EBX
loader_005633ff:
    ADD EBX,EBX
loader_00563401:
    MOV EDI,dword ptr [EAX + EDX*0x1 + 0x7c]
loader_00563405:
    ADD EDI,EDI
loader_00563407:
    ADD EDI,EDI
loader_00563409:
    ADD EDI,EDI
loader_0056340b:
    FLD dword ptr [ESI + EBX*0x8 + 0x20]
loader_0056340f:
    FSUB dword ptr [ESI + EDI*0x8 + 0x20]
loader_00563413:
    FLD dword ptr [ESI + EBX*0x8 + 0x24]
loader_00563417:
    FXCH ST(1)
loader_00563419:
    FMUL ST(4), ST(0)
loader_0056341b:
    FXCH ST(1)
loader_0056341d:
    FSUB dword ptr [ESI + EDI*0x8 + 0x24]
loader_00563421:
    FLD dword ptr [ESI + EBX*0x8 + 0x28]
loader_00563425:
    FSUB dword ptr [ESI + EDI*0x8 + 0x28]
loader_00563429:
    FMUL ST(4), ST(0)
loader_0056342b:
    FXCH ST(2)
loader_0056342d:
    FSTP dword ptr [EBP - 0x340]
loader_00563433:
    FST dword ptr [EBP - 0x33c]
loader_00563439:
    FXCH ST(1)
loader_0056343b:
    FSTP dword ptr [EBP - 0x338]
loader_00563441:
    FLD dword ptr [EBP + -0x28]
loader_00563444:
    FMULP ST(1), ST(0)
loader_00563446:
    FADDP ST(3), ST(0)
loader_00563448:
    FXCH ST(1)
loader_0056344a:
    FADDP ST(2), ST(0)
loader_0056344c:
    FXCH ST(1)
loader_0056344e:
    FSTP dword ptr [EBP - 0x3c0]
loader_00563454:
    FXCH ST(1)
loader_00563456:
    FMUL dword ptr [EBP - 0x340]
loader_0056345c:
    FLD dword ptr [EBP + -0x38]
loader_0056345f:
    FMUL dword ptr [EBP - 0x33c]
loader_00563465:
    FADDP ST(1), ST(0)
loader_00563467:
    FXCH ST(2)
loader_00563469:
    FMUL dword ptr [EBP - 0x338]
loader_0056346f:
    FADDP ST(2), ST(0)
loader_00563471:
    FXCH ST(1)
loader_00563473:
    FSTP dword ptr [EBP - 0x3bc]
loader_00563479:
    FMUL dword ptr [EBP - 0x340]
loader_0056347f:
    FLD dword ptr [EBP + -0x3c]
loader_00563482:
    FMUL dword ptr [EBP - 0x33c]
loader_00563488:
    FADDP ST(1), ST(0)
loader_0056348a:
    FLD dword ptr [EBP + -0x14]
loader_0056348d:
    FMUL dword ptr [EBP - 0x338]
loader_00563493:
    FADDP ST(1), ST(0)
loader_00563495:
    FSTP dword ptr [EBP - 0x3b8]
loader_0056349b:
    MOV EBX,dword ptr [EBP - 0x3c0]
loader_005634a1:
    MOV dword ptr [EAX + EDX*0x1 + 0x108],EBX
loader_005634a8:
    MOV ESI,dword ptr [EBP - 0x3bc]
loader_005634ae:
    MOV dword ptr [EAX + EDX*0x1 + 0x10c],ESI
loader_005634b5:
    MOV EDI,dword ptr [EBP - 0x3b8]
loader_005634bb:
    MOV dword ptr [EAX + EDX*0x1 + 0x110],EDI
loader_005634c2:
    MOV dword ptr [EAX + EDX*0x1 + 0xf0],EBX
loader_005634c9:
    MOV dword ptr [EAX + EDX*0x1 + 0xf4],ESI
loader_005634d0:
    MOV dword ptr [EAX + EDX*0x1 + 0xf8],EDI
loader_005634d7:
    MOV EAX,dword ptr [EBP + -0x34]
loader_005634da:
    PUSH EAX
loader_005634db:
    MOV EAX,dword ptr [EBP + -0x68]
loader_005634de:
    PUSH EAX
loader_005634df:
    MOV EAX,dword ptr [EBP + -0x6c]
loader_005634e2:
    PUSH EAX
loader_005634e3:
    CALL ConfigurePhysicalFactoryWheel
loader_005634e8:
    MOV EDX,dword ptr [EBP + -0x70]
loader_005634eb:
    MOV EBX,dword ptr [EBP + -0x54]
loader_005634ee:
    MOV ESI,dword ptr [EDX + EBX*0x1 + 0x8c]
loader_005634f5:
    MOV ECX,dword ptr [EBP + -0x30]
loader_005634f8:
    MOV ECX,dword ptr [ECX + 0x1c4]
loader_005634fe:
    ADD ESI,ESI
loader_00563500:
    ADD ESI,ESI
loader_00563502:
    ADD ESI,ESI
loader_00563504:
    MOV EDX,dword ptr [EDX + EBX*0x1 + 0x7c]
loader_00563508:
    ADD EDX,EDX
loader_0056350a:
    ADD EDX,EDX
loader_0056350c:
    ADD EDX,EDX
loader_0056350e:
    FLD dword ptr [ECX + ESI*0x8 + 0x20]
loader_00563512:
    FSUB dword ptr [ECX + EDX*0x8 + 0x20]
loader_00563516:
    FLD dword ptr [ECX + ESI*0x8 + 0x24]
loader_0056351a:
    FLD ST(1)
loader_0056351c:
    FMUL st(0), ST(0)
loader_0056351e:
    FXCH ST(1)
loader_00563520:
    FSUB dword ptr [ECX + EDX*0x8 + 0x24]
loader_00563524:
    FLD ST(0)
loader_00563526:
    FMUL st(0), ST(0)
loader_00563528:
    FLD dword ptr [ECX + ESI*0x8 + 0x28]
loader_0056352c:
    FXCH ST(1)
loader_0056352e:
    FADDP ST(3), ST(0)
loader_00563530:
    FSUB dword ptr [ECX + EDX*0x8 + 0x28]
loader_00563534:
    FLD ST(0)
loader_00563536:
    FMUL st(0), ST(0)
loader_00563538:
    FADDP ST(3), ST(0)
loader_0056353a:
    FXCH ST(2)
loader_0056353c:
    FSQRT
loader_0056353e:
    FCOM dword ptr [loaderConstant008fc9f0]
loader_00563544:
    FNSTSW AX
loader_00563546:
    SAHF
loader_00563547:
    JZ loader_005636c2
loader_0056354d:
    FDIV ST(3), ST(0)
loader_0056354f:
    FDIV ST(1), ST(0)
loader_00563551:
    FDIVP ST(2), ST(0)
loader_00563553:
    MOV EBX,dword ptr [EBP + -0x70]
loader_00563556:
    MOV ESI,dword ptr [EBP + -0x54]
loader_00563559:
    MOV EDI,dword ptr [EBX + ESI*0x1 + 0x80]
loader_00563560:
    ADD EDI,EDI
loader_00563562:
    ADD EDI,EDI
loader_00563564:
    ADD EDI,EDI
loader_00563566:
    FLD dword ptr [ECX + EDI*0x8 + 0x20]
loader_0056356a:
    FSUB dword ptr [ECX + EDX*0x8 + 0x20]
loader_0056356e:
    FLD dword ptr [ECX + EDI*0x8 + 0x24]
loader_00563572:
    FLD ST(1)
loader_00563574:
    FMUL st(0), ST(0)
loader_00563576:
    FXCH ST(1)
loader_00563578:
    FSUB dword ptr [ECX + EDX*0x8 + 0x24]
loader_0056357c:
    FLD ST(0)
loader_0056357e:
    FMUL st(0), ST(0)
loader_00563580:
    FLD dword ptr [ECX + EDI*0x8 + 0x28]
loader_00563584:
    FXCH ST(1)
loader_00563586:
    FADDP ST(3), ST(0)
loader_00563588:
    FSUB dword ptr [ECX + EDX*0x8 + 0x28]
loader_0056358c:
    FLD ST(0)
loader_0056358e:
    FMUL st(0), ST(0)
loader_00563590:
    FADDP ST(3), ST(0)
loader_00563592:
    FXCH ST(2)
loader_00563594:
    FSQRT
loader_00563596:
    FCOM dword ptr [loaderConstant008fc9f0]
loader_0056359c:
    FNSTSW AX
loader_0056359e:
    SAHF
loader_0056359f:
    JZ loader_005636a1
loader_005635a5:
    FDIV ST(3), ST(0)
loader_005635a7:
    FDIV ST(1), ST(0)
loader_005635a9:
    FDIVP ST(2), ST(0)
loader_005635ab:
    FLD ST(4)
loader_005635ad:
    FCHS
loader_005635af:
    FMUL st(0), ST(1)
loader_005635b1:
    FLD ST(4)
loader_005635b3:
    FMUL st(0), ST(3)
loader_005635b5:
    FADDP ST(1), ST(0)
loader_005635b7:
    FXCH ST(3)
loader_005635b9:
    FMUL ST(5), ST(0)
loader_005635bb:
    FLD ST(6)
loader_005635bd:
    FCHS
loader_005635bf:
    FMULP ST(3), ST(0)
loader_005635c1:
    FXCH ST(2)
loader_005635c3:
    FADDP ST(5), ST(0)
loader_005635c5:
    FXCH ST(3)
loader_005635c7:
    FCHS
loader_005635c9:
    FMULP ST(1), ST(0)
loader_005635cb:
    FXCH ST(2)
loader_005635cd:
    FMULP ST(4), ST(0)
loader_005635cf:
    FXCH ST(3)
loader_005635d1:
    FADDP ST(1), ST(0)
loader_005635d3:
    FXCH ST(2)
loader_005635d5:
    FMUL st(0), ST(0)
loader_005635d7:
    FXCH ST(1)
loader_005635d9:
    FMUL st(0), ST(0)
loader_005635db:
    FADDP ST(1), ST(0)
loader_005635dd:
    FLD ST(1)
loader_005635df:
    FMUL st(0), ST(0)
loader_005635e1:
    FADDP ST(1), ST(0)
loader_005635e3:
    FSQRT
loader_005635e5:
    FCOM dword ptr [loaderConstant008fc9f0]
loader_005635eb:
    FNSTSW AX
loader_005635ed:
    SAHF
loader_005635ee:
    JZ loader_00563692
loader_005635f4:
    FDIVP ST(1), ST(0)
loader_005635f6:
    XOR ESI,ESI
loader_005635f8:
    MOV EDX,0x1
loader_005635fd:
    MOV ECX,EBX
loader_005635ff:
    FCOMP dword ptr [loaderConstant008fc9f0]
loader_00563605:
    FNSTSW AX
loader_00563607:
    SAHF
loader_00563608:
    MOV EBX,dword ptr [EBP + -0x54]
loader_0056360b:
    JA loader_0056360f
loader_0056360d:
    MOV EDX,ESI
loader_0056360f:
    MOV byte ptr [ECX + EBX*0x1 + 0x116],DL
loader_00563616:
    LEA EAX,[EBP - 0x1e4]
loader_0056361c:
    MOV dword ptr [EBP - 0x228],EAX
loader_00563622:
    MOV dword ptr [EBP + -0x4],0x25
loader_00563629:
    MOV dword ptr [EBP + -0x4],0x2
loader_00563630:
    MOV EAX,dword ptr [EBP - 0x1dc]
loader_00563636:
    TEST EAX,EAX
loader_00563638:
    JZ loader_00563646
loader_0056363a:
    MOV ECX,dword ptr [EBP - 0x1d8]
loader_00563640:
    MOV EDX,dword ptr [ECX]
loader_00563642:
    PUSH EAX
loader_00563643:
    CALL dword ptr [EDX + 0x24]
loader_00563646:
    LEA EAX,[EBP - 0x1d4]
loader_0056364c:
    MOV dword ptr [EBP - 0x230],EAX
loader_00563652:
    MOV dword ptr [EBP + -0x4],0x26
loader_00563659:
    LEA EAX,[EBP - 0x1d4]
loader_0056365f:
    MOV dword ptr [EBP - 0x238],EAX
loader_00563665:
    MOV dword ptr [EBP + -0x4],0x27
loader_0056366c:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_00563673:
    MOV EAX,dword ptr [EBP - 0x1cc]
loader_00563679:
    TEST EAX,EAX
loader_0056367b:
    JZ loader_00561d88
loader_00563681:
    MOV ECX,dword ptr [EBP - 0x1c8]
loader_00563687:
    MOV EDX,dword ptr [ECX]
loader_00563689:
    PUSH EAX
loader_0056368a:
    CALL dword ptr [EDX + 0x24]
loader_0056368d:
    JMP loader_00561d88
loader_00563692:
    FSTP ST(0)
loader_00563694:
    FSTP ST(0)
loader_00563696:
    FLD dword ptr [loaderConstant008fc9f0]
loader_0056369c:
    JMP loader_005635f6
loader_005636a1:
    FSTP ST(0)
loader_005636a3:
    FSTP ST(1)
loader_005636a5:
    FSTP ST(0)
loader_005636a7:
    FSTP ST(0)
loader_005636a9:
    FLD dword ptr [loaderConstant008fc9f0]
loader_005636af:
    FLD dword ptr [loaderConstant008fc9f0]
loader_005636b5:
    FLD dword ptr [loaderConstant008fc9f0]
loader_005636bb:
    FXCH ST(1)
loader_005636bd:
    JMP loader_005635ab
loader_005636c2:
    FSTP ST(0)
loader_005636c4:
    FSTP ST(1)
loader_005636c6:
    FSTP ST(1)
loader_005636c8:
    FSTP ST(0)
loader_005636ca:
    FLD dword ptr [loaderConstant008fc9f0]
loader_005636d0:
    FLD dword ptr [loaderConstant008fc9f0]
loader_005636d6:
    FLD dword ptr [loaderConstant008fc9f0]
loader_005636dc:
    FXCH ST(1)
loader_005636de:
    JMP loader_00563553
loader_005636e3:
    MOV EAX,dword ptr [EBP + -0x60]
loader_005636e6:
    LEA EDX,[EAX + 0x1]
loader_005636e9:
    CMP EAX,EDX
loader_005636eb:
    MOV dword ptr [EBP + -0x34],EAX
loader_005636ee:
    MOV dword ptr [EBP + -0x4c],EDX
loader_005636f1:
    JGE loader_0056375f
loader_005636f3:
    MOV EAX,dword ptr [EBP + -0x34]
loader_005636f6:
    LEA EDX,[EAX + EAX*0x4]
loader_005636f9:
    ADD EDX,EDX
loader_005636fb:
    ADD EDX,EDX
loader_005636fd:
    LEA ESI,[EDX + EDX*0x1]
loader_00563700:
    ADD ESI,ESI
loader_00563702:
    ADD ESI,ESI
loader_00563704:
    ADD ESI,ESI
loader_00563706:
    SUB ESI,EDX
loader_00563708:
    MOV ECX,dword ptr [EBP + -0x30]
loader_0056370b:
    ADD ESI,dword ptr [ECX + 0x4bc]
loader_00563711:
    MOV dword ptr [EBP - 0x1a8],ESI
loader_00563717:
    MOV dword ptr [EBP + -0x4],0x23
loader_0056371e:
    MOV EAX,dword ptr [EBP - 0x1a8]
loader_00563724:
    ADD EAX,0x4
loader_00563727:
    MOV dword ptr [EBP - 0x1a0],EAX
loader_0056372d:
    MOV dword ptr [EBP + -0x4],0x24
loader_00563734:
    MOV dword ptr [EBP + -0x4],0xa
loader_0056373b:
    MOV EAX,dword ptr [EBP - 0x1a0]
loader_00563741:
    MOV EDX,dword ptr [EAX + 0x8]
loader_00563744:
    TEST EDX,EDX
loader_00563746:
    JZ loader_00563751
loader_00563748:
    MOV ECX,dword ptr [EAX + 0xc]
loader_0056374b:
    MOV EAX,dword ptr [ECX]
loader_0056374d:
    PUSH EDX
loader_0056374e:
    CALL dword ptr [EAX + 0x24]
loader_00563751:
    MOV EAX,dword ptr [EBP + -0x34]
loader_00563754:
    INC EAX
loader_00563755:
    MOV EDX,dword ptr [EBP + -0x4c]
loader_00563758:
    MOV dword ptr [EBP + -0x34],EAX
loader_0056375b:
    CMP EAX,EDX
loader_0056375d:
    JL loader_005636f3
loader_0056375f:
    MOV EBX,dword ptr [EBP + -0x30]
loader_00563762:
    MOV EBX,dword ptr [EBX + 0x4b8]
loader_00563768:
    MOV EAX,EBX
loader_0056376a:
    SUB EAX,dword ptr [EBP + -0x60]
loader_0056376d:
    DEC EAX
loader_0056376e:
    TEST EAX,EAX
loader_00563770:
    JLE loader_005637cc
loader_00563772:
    MOV ESI,dword ptr [EBP + -0x30]
loader_00563775:
    MOV EAX,dword ptr [ESI + 0x4bc]
loader_0056377b:
    MOV EDI,dword ptr [EBP + -0x70]
loader_0056377e:
    LEA ECX,[EDI + EAX*0x1]
loader_00563781:
    LEA EDX,[EDI + EAX*0x1 + 0x12c]
loader_00563788:
    MOV EAX,dword ptr [EBP + -0x60]
loader_0056378b:
    NEG EAX
loader_0056378d:
    LEA ESI,[EAX + EAX*0x4]
loader_00563790:
    ADD ESI,ESI
loader_00563792:
    ADD ESI,ESI
loader_00563794:
    LEA EAX,[ESI + ESI*0x1]
loader_00563797:
    ADD EAX,EAX
loader_00563799:
    ADD EAX,EAX
loader_0056379b:
    ADD EAX,EAX
loader_0056379d:
    SUB EAX,ESI
loader_0056379f:
    LEA EBX,[EBX + EBX*0x4]
loader_005637a2:
    ADD EBX,EBX
loader_005637a4:
    ADD EBX,EBX
loader_005637a6:
    LEA ESI,[EBX + EBX*0x1]
loader_005637a9:
    ADD ESI,ESI
loader_005637ab:
    ADD ESI,ESI
loader_005637ad:
    ADD ESI,ESI
loader_005637af:
    SUB ESI,EBX
loader_005637b1:
    LEA EAX,[EAX + ESI*0x1 - 0x12c]
loader_005637b8:
    PUSH EAX
loader_005637b9:
    PUSH EDX
loader_005637ba:
    PUSH ECX
loader_005637bb:
    CALL loaderCopyBytes
loader_005637c0:
    ADD ESP,0xc
loader_005637c3:
    MOV EAX,dword ptr [EBP + -0x30]
loader_005637c6:
    MOV EBX,dword ptr [EAX + 0x4b8]
loader_005637cc:
    DEC EBX
loader_005637cd:
    MOV EAX,dword ptr [EBP + -0x30]
loader_005637d0:
    MOV dword ptr [EAX + 0x4b8],EBX
loader_005637d6:
    JMP loader_00563616
loader_005637db:
    MOV ECX,offset loaderText009dc8a0
loader_005637e0:
    MOV EDX,0x222
loader_005637e5:
    CALL loaderDiagnosticContext
loader_005637ea:
    PUSH offset loaderText009dd284
loader_005637ef:
    PUSH offset loaderText009dd268
loader_005637f4:
    PUSH 0x222
loader_005637f9:
    PUSH offset loaderText009dc8a0
loader_005637fe:
    PUSH offset loaderText009bdd44
loader_00563803:
    CALL loaderDiagnosticFatal
loader_00563808:
    ADD ESP,0x14
loader_0056380b:
    JMP loader_00562ba8
loader_00563810:
    CALL loaderStringAllocator
loader_00563815:
    MOV EBX,EAX
loader_00563817:
    MOV ESI,dword ptr [EBP - 0x1c0]
loader_0056381d:
    CMP EBX,dword ptr [ESI + 0xc]
loader_00563820:
    JZ loader_00562b61
loader_00563826:
    CMP dword ptr [ESI + 0x8],0x0
loader_0056382a:
    JZ loader_005638a7
loader_0056382c:
    MOV EDX,dword ptr [EBX]
loader_0056382e:
    MOV ECX,EBX
loader_00563830:
    PUSH dword ptr [ESI + 0x4]
loader_00563833:
    CALL dword ptr [EDX + 0x10]
loader_00563836:
    MOV dword ptr [EBP + -0x6c],EAX
loader_00563839:
    MOV ESI,dword ptr [EBX]
loader_0056383b:
    MOV EDX,EAX
loader_0056383d:
    MOV ECX,EBX
loader_0056383f:
    PUSH EDX
loader_00563840:
    CALL dword ptr [ESI + 0x8]
loader_00563843:
    MOV dword ptr [EBP + -0x70],EAX
loader_00563846:
    MOV EDX,dword ptr [EBP + -0x6c]
loader_00563849:
    TEST EDX,EDX
loader_0056384b:
    JZ loader_00562b61
loader_00563851:
    MOV EDX,dword ptr [EBP - 0x1c0]
loader_00563857:
    MOV ESI,dword ptr [EBP + -0x6c]
loader_0056385a:
    PUSH dword ptr [EDX + 0x4]
loader_0056385d:
    PUSH dword ptr [EDX + 0x8]
loader_00563860:
    PUSH ESI
loader_00563861:
    CALL loaderCopyBytes
loader_00563866:
    ADD ESP,0xc
loader_00563869:
    MOV ESI,dword ptr [EBP - 0x1c0]
loader_0056386f:
    MOV EDX,dword ptr [ESI + 0x8]
loader_00563872:
    TEST EDX,EDX
loader_00563874:
    JZ loader_00563885
loader_00563876:
    MOV ECX,dword ptr [ESI + 0xc]
loader_00563879:
    MOV ESI,dword ptr [ECX]
loader_0056387b:
    PUSH EDX
loader_0056387c:
    CALL dword ptr [ESI + 0x24]
loader_0056387f:
    MOV ESI,dword ptr [EBP - 0x1c0]
loader_00563885:
    MOV dword ptr [ESI + 0xc],EBX
loader_00563888:
    MOV EDX,dword ptr [EBP - 0x1c0]
loader_0056388e:
    MOV EAX,dword ptr [EBP + -0x6c]
loader_00563891:
    MOV dword ptr [EDX + 0x8],EAX
loader_00563894:
    MOV ECX,dword ptr [EBP + -0x70]
loader_00563897:
    SHR ECX,0x0
loader_0056389a:
    MOV EBX,dword ptr [EBP - 0x1c0]
loader_005638a0:
    MOV dword ptr [EBX],ECX
loader_005638a2:
    JMP loader_00562b61
loader_005638a7:
    MOV dword ptr [ESI + 0xc],EBX
loader_005638aa:
    JMP loader_00562b61
loader_005638af:
    MOV EAX,dword ptr [EBP + -0x30]
loader_005638b2:
    LEA ECX,[EAX + 0x4bc]
loader_005638b8:
    LEA EBX,[EAX + 0x4b8]
loader_005638be:
    PUSH 0x8
loader_005638c0:
    MOV EDX,dword ptr [EBP + -0x54]
loader_005638c3:
    PUSH 0x0
loader_005638c5:
    PUSH 0x12c
loader_005638ca:
    PUSH 0x1
loader_005638cc:
    PUSH dword ptr [EAX + 0x4b8]
loader_005638d2:
    PUSH dword ptr [EAX + 0x4c0]
loader_005638d8:
    PUSH EBX
loader_005638d9:
    CALL loaderInsertArray
loader_005638de:
    MOV dword ptr [EBP + -0x60],EAX
loader_005638e1:
    TEST EAX,EAX
loader_005638e3:
    JL loader_00562b9d
loader_005638e9:
    JMP loader_00562ac1
loader_005638ee:
    MOV EAX,offset loaderText009bc520
loader_005638f3:
    MOV dword ptr [EBP + -0x68],EAX
loader_005638f6:
    JMP loader_00562a1c
loader_005638fb:
    FSTP ST(0)
loader_005638fd:
    FLD dword ptr [loaderConstant008fc9ec]
loader_00563903:
    MOV dword ptr [EBP - 0x184],0x3f800000
loader_0056390d:
    FLD dword ptr [loaderConstant008fc9f0]
loader_00563913:
    MOV dword ptr [EBP - 0x180],EDX
loader_00563919:
    FLD dword ptr [loaderConstant008fc9f0]
loader_0056391f:
    MOV dword ptr [EBP - 0x17c],EDX
loader_00563925:
    JMP loader_005628a8
loader_0056392a:
    FSTP ST(0)
loader_0056392c:
    FSTP ST(2)
loader_0056392e:
    FSTP ST(0)
loader_00563930:
    MOV dword ptr [EBP - 0x184],EDX
loader_00563936:
    MOV EAX,0x0
loader_0056393b:
    FLD dword ptr [loaderConstant008fc9f0]
loader_00563941:
    MOV dword ptr [EBP - 0x180],EAX
loader_00563947:
    MOV dword ptr [EBP - 0x17c],EAX
loader_0056394d:
    JMP loader_0056268f
loader_00563952:
    MOV dword ptr [EBP - 0xf8],EDX
loader_00563958:
    MOV dword ptr [EBP - 0xe8],EDX
loader_0056395e:
    FLD dword ptr [EBP - 0xec]
loader_00563964:
    FXCH ST(2)
loader_00563966:
    FXCH ST(1)
loader_00563968:
    FXCH ST(2)
loader_0056396a:
    JMP loader_00562440
loader_0056396f:
    MOV EAX,offset loaderText009bc520
loader_00563974:
    MOV dword ptr [EBP + -0x4c],EAX
loader_00563977:
    JMP loader_00562323
loader_0056397c:
    MOV EDI,offset loaderText009bc520
loader_00563981:
    JMP loader_005622dd
loader_00563986:
    MOV EAX,EBX
loader_00563988:
    JMP loader_005621ec
loader_0056398d:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a2c]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00563993:
    MOV dword ptr [EBP - 0x3b0],ECX
loader_00563999:
    MOV EAX,dword ptr [ECX]
loader_0056399b:
    PUSH 0x30
loader_0056399d:
    CALL dword ptr [EAX + 0x10]
loader_005639a0:
    MOV dword ptr [EBP + -0x50],EAX
loader_005639a3:
    TEST EAX,EAX
loader_005639a5:
    MOV dword ptr [EBP - 0x3b4],EAX
loader_005639ab:
    JZ loader_005639cf
loader_005639ad:
    MOV dword ptr [EBP + -0x4],0x8
loader_005639b4:
    MOV ECX,EAX
loader_005639b6:
    CALL loaderConstructBlock
loader_005639bb:
    MOV dword ptr [EBP + -0x4],0x2
loader_005639c2:
    MOV EAX,dword ptr [EBP + -0x50]
loader_005639c5:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV [EDX],EAX
    POP EDX
loader_005639ca:
    JMP loader_005621bf
loader_005639cf:
    XOR EAX,EAX
loader_005639d1:
    MOV dword ptr [EBP + -0x50],EAX
loader_005639d4:
    JMP loader_005639c2
loader_005639d6:
    MOV EAX,EBX
loader_005639d8:
    JMP loader_00561ed9
loader_005639dd:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a2c]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_005639e3:
    MOV dword ptr [EBP - 0x3a8],ECX
loader_005639e9:
    MOV EAX,dword ptr [ECX]
loader_005639eb:
    PUSH 0x30
loader_005639ed:
    CALL dword ptr [EAX + 0x10]
loader_005639f0:
    MOV dword ptr [EBP + -0x4c],EAX
loader_005639f3:
    TEST EAX,EAX
loader_005639f5:
    MOV dword ptr [EBP - 0x3ac],EAX
loader_005639fb:
    JZ loader_00563a1f
loader_005639fd:
    MOV dword ptr [EBP + -0x4],0x0
loader_00563a04:
    MOV ECX,EAX
loader_00563a06:
    CALL loaderConstructBlock
loader_00563a0b:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_00563a12:
    MOV EAX,dword ptr [EBP + -0x4c]
loader_00563a15:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV [EDX],EAX
    POP EDX
loader_00563a1a:
    JMP loader_00561eab
loader_00563a1f:
    XOR EAX,EAX
loader_00563a21:
    MOV dword ptr [EBP + -0x4c],EAX
loader_00563a24:
    JMP loader_00563a12
loader_00563a26:
    MOV EDI,dword ptr [EBP + -0x7c]
loader_00563a29:
    MOV ESI,dword ptr [EBP + -0x78]
loader_00563a2c:
    MOV EBX,dword ptr [EBP + -0x74]
loader_00563a2f:
    MOV ECX,dword ptr [EBP + -0xc]
loader_00563a32:
    MOV dword ptr FS:[0x0],ECX
loader_00563a39:
    MOV ESP,EBP
loader_00563a3b:
    POP EBP
loader_00563a3c:
    RET 0x4
