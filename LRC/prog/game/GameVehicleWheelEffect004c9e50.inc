// Native 004c9e50; complete source transcription from output/garage_resource_queries_and_wheel_effect.
native_004c9e50:
    PUSH EBP
native_004c9e51:
    MOV EBP,ESP
native_004c9e53:
    PUSH -0x1
native_004c9e55:
    PUSH offset lrcVehicleWheelEffectHandler004c9e50
native_004c9e5a:
    MOV EAX,FS:[0x0]
native_004c9e60:
    PUSH EAX
native_004c9e61:
    MOV dword ptr FS:[0x0],ESP
native_004c9e68:
    SUB ESP,0xbc
native_004c9e6e:
    MOV dword ptr [EBP + -0x10],ESP
native_004c9e71:
    MOV dword ptr [EBP + -0x54],EDI
native_004c9e74:
    MOV dword ptr [EBP + -0x50],ESI
native_004c9e77:
    MOV dword ptr [EBP + -0x4c],EBX
native_004c9e7a:
    MOV dword ptr [EBP + -0x1c],ECX
native_004c9e7d:
    MOV dword ptr [EBP + -0x60],ECX
native_004c9e80:
    MOV dword ptr [ECX],offset wheelEffectMethods
native_004c9e86:
    MOV dword ptr [EBP + -0x4],0x0
native_004c9e8d:
    MOV EAX,ECX
native_004c9e8f:
    MOV ECX,dword ptr [EAX + 0x4]
native_004c9e92:
    TEST ECX,ECX
native_004c9e94:
    JZ native_004ca5f6
native_004c9e9a:
    MOV EDX,dword ptr [ECX + 0x30]
native_004c9e9d:
    CMP EDX,0x4
native_004c9ea0:
    FLD dword ptr [EAX + 0x8]
native_004c9ea3:
    FLD dword ptr [EAX + 0x14]
native_004c9ea6:
    FSUBR st(0), ST(1)
native_004c9ea8:
    FST dword ptr [EBP + -0x28]
native_004c9eab:
    FLD dword ptr [EAX + 0xc]
native_004c9eae:
    FXCH ST(1)
native_004c9eb0:
    FMUL st(0), ST(0)
native_004c9eb2:
    FLD dword ptr [EAX + 0x18]
native_004c9eb5:
    FSUBR st(0), ST(2)
native_004c9eb7:
    FST dword ptr [EBP + -0x20]
native_004c9eba:
    FMUL st(0), ST(0)
native_004c9ebc:
    FLD dword ptr [EAX + 0x10]
native_004c9ebf:
    FXCH ST(1)
native_004c9ec1:
    FADDP ST(2), ST(0)
native_004c9ec3:
    FLD dword ptr [EAX + 0x1c]
native_004c9ec6:
    FSUBR st(0), ST(1)
native_004c9ec8:
    FST dword ptr [EBP + -0x24]
native_004c9ecb:
    FMUL st(0), ST(0)
native_004c9ecd:
    FADDP ST(2), ST(0)
native_004c9ecf:
    FXCH ST(1)
native_004c9ed1:
    FSQRT
native_004c9ed3:
    FSTP dword ptr [EBP + -0x2c]
native_004c9ed6:
    JG native_004c9ef4
native_004c9ed8:
    FSTP ST(0)
native_004c9eda:
    FSTP ST(0)
native_004c9edc:
    FSTP ST(0)
native_004c9ede:
    MOV byte ptr [ECX],0x0
native_004c9ee1:
    MOV ECX,dword ptr [EAX + 0x4]
native_004c9ee4:
    CALL wheelReturnStorage
native_004c9ee9:
    FLD dword ptr [wheelConstant008fb8d4]
native_004c9eef:
    JMP native_004ca528
native_004c9ef4:
    FLD dword ptr [wheelConstant008fb8d4]
native_004c9efa:
    FLD dword ptr [EBP + -0x2c]
native_004c9efd:
    FCOMP ST(1)
native_004c9eff:
    FNSTSW AX
native_004c9f01:
    SAHF
native_004c9f02:
    JZ native_004ca692
native_004c9f08:
    FLD dword ptr [EBP + -0x2c]
native_004c9f0b:
    FLD dword ptr [EBP + -0x28]
native_004c9f0e:
    FDIV st(0), ST(1)
native_004c9f10:
    FSTP dword ptr [EBP + -0x28]
native_004c9f13:
    FLD dword ptr [EBP + -0x20]
native_004c9f16:
    FDIV st(0), ST(1)
native_004c9f18:
    FSTP dword ptr [EBP + -0x20]
native_004c9f1b:
    FLD dword ptr [EBP + -0x24]
native_004c9f1e:
    FDIVRP ST(1), ST(0)
native_004c9f20:
    FSTP dword ptr [EBP + -0x24]
native_004c9f23:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a20]
    FLD dword ptr [EDX]
    POP EDX
native_004c9f29:
    MOV EAX,dword ptr [EBP + -0x1c]
native_004c9f2c:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a28]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004c9f32:
    FLD dword ptr [EBP + -0x28]
native_004c9f35:
    FMUL st(0), ST(1)
native_004c9f37:
    FADDP ST(5), ST(0)
native_004c9f39:
    FLD dword ptr [EBP + -0x20]
native_004c9f3c:
    FMUL st(0), ST(1)
native_004c9f3e:
    FADDP ST(4), ST(0)
native_004c9f40:
    FMUL dword ptr [EBP + -0x24]
native_004c9f43:
    FADDP ST(2), ST(0)
native_004c9f45:
    ADD EDX,0x2
native_004c9f48:
    FXCH ST(3)
native_004c9f4a:
    FSTP dword ptr [EBP + -0x3c]
native_004c9f4d:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal0092a7b8]
    CMP EDX,dword ptr [ECX]
    POP ECX
native_004c9f53:
    FXCH ST(1)
native_004c9f55:
    FSTP dword ptr [EBP + -0x34]
native_004c9f58:
    FSTP dword ptr [EBP + -0x30]
native_004c9f5b:
    FLD dword ptr [EBP + -0x2c]
native_004c9f5e:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a20]
    FADD dword ptr [EDX]
    POP EDX
native_004c9f64:
    FADD dword ptr [EAX + 0x30]
native_004c9f67:
    FSTP dword ptr [EBP + -0x2c]
native_004c9f6a:
    JLE native_004c9f8c
native_004c9f6c:
    FSTP ST(0)
native_004c9f6e:
    CALL wheelRecycleStorage
native_004c9f73:
    MOVZX EAX,AL
native_004c9f76:
    TEST EAX,EAX
native_004c9f78:
    JZ native_004c9f82
native_004c9f7a:
    FLD dword ptr [wheelConstant008fb8d4]
native_004c9f80:
    JMP native_004c9f8c
native_004c9f82:
    XOR EAX,EAX
native_004c9f84:
    FLD dword ptr [wheelConstant008fb8d4]
native_004c9f8a:
    JMP native_004c9f91
native_004c9f8c:
    MOV EAX,0x1
native_004c9f91:
    TEST EAX,EAX
native_004c9f93:
    JZ native_004ca51f
native_004c9f99:
    FLD dword ptr [EBP + -0x28]
native_004c9f9c:
    FCHS
native_004c9f9e:
    MOV EDX,dword ptr [EBP + -0x1c]
native_004c9fa1:
    FLD dword ptr [EBP + -0x20]
native_004c9fa4:
    FCHS
native_004c9fa6:
    FLD dword ptr [EBP + -0x24]
native_004c9fa9:
    FCHS
native_004c9fab:
    FLD dword ptr [EDX + 0x24]
native_004c9fae:
    FLD ST(0)
native_004c9fb0:
    FMUL st(0), ST(2)
native_004c9fb2:
    FLD dword ptr [EDX + 0x28]
native_004c9fb5:
    FLD ST(0)
native_004c9fb7:
    FMUL st(0), ST(5)
native_004c9fb9:
    FXCH ST(1)
native_004c9fbb:
    FST dword ptr [EBP + -0x18]
native_004c9fbe:
    FXCH ST(1)
native_004c9fc0:
    FSUBP ST(2), ST(0)
native_004c9fc2:
    FXCH ST(1)
native_004c9fc4:
    FST dword ptr [EBP + -0x38]
native_004c9fc7:
    FXCH ST(1)
native_004c9fc9:
    FMUL st(0), ST(5)
native_004c9fcb:
    FXCH ST(2)
native_004c9fcd:
    FMUL ST(5), ST(0)
native_004c9fcf:
    FLD dword ptr [EDX + 0x20]
native_004c9fd2:
    FMUL ST(4), ST(0)
native_004c9fd4:
    FXCH ST(4)
native_004c9fd6:
    FSUBP ST(3), ST(0)
native_004c9fd8:
    FXCH ST(3)
native_004c9fda:
    FMUL ST(4), ST(0)
native_004c9fdc:
    FXCH ST(5)
native_004c9fde:
    FSUBP ST(4), ST(0)
native_004c9fe0:
    FXCH ST(3)
native_004c9fe2:
    FST dword ptr [EBP + -0x20]
native_004c9fe5:
    FXCH ST(3)
native_004c9fe7:
    FMUL st(0), ST(0)
native_004c9fe9:
    FLD ST(1)
native_004c9feb:
    FMUL st(0), ST(0)
native_004c9fed:
    FADDP ST(1), ST(0)
native_004c9fef:
    FXCH ST(3)
native_004c9ff1:
    FMUL st(0), ST(0)
native_004c9ff3:
    FADDP ST(3), ST(0)
native_004c9ff5:
    FXCH ST(2)
native_004c9ff7:
    FSQRT
native_004c9ff9:
    FCOM ST(4)
native_004c9ffb:
    FNSTSW AX
native_004c9ffd:
    SAHF
native_004c9ffe:
    FLD dword ptr [EBP + -0x18]
native_004ca001:
    JZ native_004ca67c
native_004ca007:
    FSTP ST(5)
native_004ca009:
    FLD dword ptr [EBP + -0x38]
native_004ca00c:
    FDIV st(0), ST(1)
native_004ca00e:
    FXCH ST(1)
native_004ca010:
    FDIV ST(3), ST(0)
native_004ca012:
    FLD dword ptr [EBP + -0x20]
native_004ca015:
    FDIVRP ST(1), ST(0)
native_004ca017:
    FSTP dword ptr [EBP + -0x20]
native_004ca01a:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal0092a7bc]
    FLD dword ptr [EDX]
    POP EDX
native_004ca020:
    FMUL ST(4), ST(0)
native_004ca022:
    FMUL ST(2), ST(0)
native_004ca024:
    FMULP ST(5), ST(0)
native_004ca026:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal0092a7c0]
    FLD dword ptr [EDX]
    POP EDX
native_004ca02c:
    FMUL dword ptr [wheelConstant008fb8d8]
native_004ca032:
    FMUL ST(1), ST(0)
native_004ca034:
    FMUL ST(3), ST(0)
native_004ca036:
    FXCH ST(3)
native_004ca038:
    FST dword ptr [EBP + -0x14]
native_004ca03b:
    FLD dword ptr [EBP + -0x20]
native_004ca03e:
    FMULP ST(4), ST(0)
native_004ca040:
    FLD dword ptr [EBP + -0x3c]
native_004ca043:
    FSUB st(0), ST(2)
native_004ca045:
    FADD st(0), ST(5)
native_004ca047:
    FLD dword ptr [EBP + -0x34]
native_004ca04a:
    FSUBRP ST(2), ST(0)
native_004ca04c:
    FXCH ST(1)
native_004ca04e:
    FADD st(0), ST(3)
native_004ca050:
    FLD dword ptr [EBP + -0x30]
native_004ca053:
    FSUB st(0), ST(5)
native_004ca055:
    FADD st(0), ST(7)
native_004ca057:
    FXCH ST(2)
native_004ca059:
    FSTP dword ptr [EBP - 0x88]
native_004ca05f:
    MOV EAX,dword ptr [EBP - 0x88]
native_004ca065:
    FSTP dword ptr [EBP - 0x84]
native_004ca06b:
    MOV EDX,dword ptr [EBP - 0x84]
native_004ca071:
    FSTP dword ptr [EBP + -0x80]
native_004ca074:
    MOV ECX,dword ptr [EBP + -0x80]
native_004ca077:
    MOV dword ptr [EBP - 0xc4],EAX
native_004ca07d:
    MOV EAX,dword ptr [EBP + -0x1c]
native_004ca080:
    MOV dword ptr [EBP - 0xc0],EDX
native_004ca086:
    MOV dword ptr [EBP - 0xbc],ECX
native_004ca08c:
    FADD dword ptr [EBP + -0x3c]
native_004ca08f:
    FADDP ST(3), ST(0)
native_004ca091:
    FLD dword ptr [EBP + -0x14]
native_004ca094:
    FADD dword ptr [EBP + -0x34]
native_004ca097:
    FXCH ST(2)
native_004ca099:
    FADD dword ptr [EBP + -0x30]
native_004ca09c:
    FXCH ST(2)
native_004ca09e:
    FADDP ST(1), ST(0)
native_004ca0a0:
    FXCH ST(1)
native_004ca0a2:
    FADDP ST(3), ST(0)
native_004ca0a4:
    FXCH ST(1)
native_004ca0a6:
    FSTP dword ptr [EBP - 0x94]
native_004ca0ac:
    MOV EBX,dword ptr [EBP - 0x94]
native_004ca0b2:
    FSTP dword ptr [EBP - 0x90]
native_004ca0b8:
    MOV ESI,dword ptr [EBP - 0x90]
native_004ca0be:
    FSTP dword ptr [EBP - 0x8c]
native_004ca0c4:
    MOV EDI,dword ptr [EBP - 0x8c]
native_004ca0ca:
    MOV dword ptr [EBP - 0xac],EBX
native_004ca0d0:
    MOV dword ptr [EBP - 0xa8],ESI
native_004ca0d6:
    MOV dword ptr [EBP - 0xa4],EDI
native_004ca0dc:
    FLD dword ptr [EAX + 0x38]
native_004ca0df:
    FLD dword ptr [wheelConstant008fb8dc]
native_004ca0e5:
    FADD ST(1), ST(0)
native_004ca0e7:
    FXCH ST(1)
native_004ca0e9:
    FSTP dword ptr [EBP + -0x64]
native_004ca0ec:
    MOV EAX,dword ptr [EBP + -0x64]
native_004ca0ef:
    CMP EAX,0x40000000
native_004ca0f4:
    JC native_004ca0fd
native_004ca0f6:
    MOV EAX,0xff
native_004ca0fb:
    JMP native_004ca10e
native_004ca0fd:
    CMP EAX,0x3f800000
native_004ca102:
    JA native_004ca108
native_004ca104:
    XOR EAX,EAX
native_004ca106:
    JMP native_004ca10e
native_004ca108:
    SHR EAX,0xf
native_004ca10b:
    MOVZX EAX,AL
native_004ca10e:
    MOV EDX,dword ptr [EBP + -0x1c]
native_004ca111:
    FLD dword ptr [EDX + 0x3c]
native_004ca114:
    FADD st(0), ST(1)
native_004ca116:
    FSTP dword ptr [EBP + -0x68]
native_004ca119:
    MOV EDX,dword ptr [EBP + -0x68]
native_004ca11c:
    CMP EDX,0x40000000
native_004ca122:
    JC native_004ca12b
native_004ca124:
    MOV EDX,0xff
native_004ca129:
    JMP native_004ca13d
native_004ca12b:
    CMP EDX,0x3f800000
native_004ca131:
    JA native_004ca137
native_004ca133:
    XOR EDX,EDX
native_004ca135:
    JMP native_004ca13d
native_004ca137:
    SHR EDX,0xf
native_004ca13a:
    MOVZX EDX,DL
native_004ca13d:
    MOV ECX,dword ptr [EBP + -0x1c]
native_004ca140:
    FLD dword ptr [ECX + 0x40]
native_004ca143:
    FADDP ST(1), ST(0)
native_004ca145:
    FSTP dword ptr [EBP + -0x6c]
native_004ca148:
    MOV ECX,dword ptr [EBP + -0x6c]
native_004ca14b:
    CMP ECX,0x40000000
native_004ca151:
    JC native_004ca15a
native_004ca153:
    MOV ECX,0xff
native_004ca158:
    JMP native_004ca16c
native_004ca15a:
    CMP ECX,0x3f800000
native_004ca160:
    JA native_004ca166
native_004ca162:
    XOR ECX,ECX
native_004ca164:
    JMP native_004ca16c
native_004ca166:
    SHR ECX,0xf
native_004ca169:
    MOVZX ECX,CL
native_004ca16c:
    SHL EAX,0x10
native_004ca16f:
    OR EAX,0xff000000
native_004ca174:
    SHL EDX,0x8
native_004ca177:
    OR EAX,EDX
native_004ca179:
    OR EAX,ECX
native_004ca17b:
    MOV dword ptr [EBP - 0xa0],EAX
native_004ca181:
    MOV dword ptr [EBP - 0xb8],EAX
native_004ca187:
    XOR EAX,EAX
native_004ca189:
    MOV byte ptr [EBP - 0x9d],AL
native_004ca18f:
    MOV byte ptr [EBP - 0xb5],AL
native_004ca195:
    MOV EAX,dword ptr [EBP + -0x1c]
native_004ca198:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal0092a7c4]
    FLD dword ptr [EDX]
    POP EDX
native_004ca19e:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a2c]
    FILD dword ptr [EDX]
    POP EDX
native_004ca1a4:
    FILD dword ptr [EAX + 0x2c]
native_004ca1a7:
    FDIV st(0), ST(1)
native_004ca1a9:
    FADD st(0), ST(2)
native_004ca1ab:
    FSTP dword ptr [EBP + -0x74]
native_004ca1ae:
    MOV ESI,dword ptr [EBP + -0x74]
native_004ca1b1:
    FLD dword ptr [EBP + -0x2c]
native_004ca1b4:
    FST dword ptr [EBP + -0x70]
native_004ca1b7:
    MOV dword ptr [EBP - 0xb4],ESI
native_004ca1bd:
    MOV EDX,dword ptr [EBP + -0x70]
native_004ca1c0:
    MOV dword ptr [EBP - 0xb0],EDX
native_004ca1c6:
    MOV ECX,dword ptr [EAX + 0x2c]
native_004ca1c9:
    INC ECX
native_004ca1ca:
    MOV dword ptr [EBP + -0x5c],ECX
native_004ca1cd:
    FILD dword ptr [EBP + -0x5c]
native_004ca1d0:
    FDIVRP ST(2), ST(0)
native_004ca1d2:
    FXCH ST(2)
native_004ca1d4:
    FSUBP ST(1), ST(0)
native_004ca1d6:
    FSTP dword ptr [EBP + -0x7c]
native_004ca1d9:
    MOV EBX,dword ptr [EBP + -0x7c]
native_004ca1dc:
    FSTP dword ptr [EBP + -0x78]
native_004ca1df:
    MOV EDI,dword ptr [EBP + -0x78]
native_004ca1e2:
    MOV dword ptr [EBP - 0x9c],EBX
native_004ca1e8:
    MOV dword ptr [EBP - 0x98],EDI
native_004ca1ee:
    MOV ESI,dword ptr [EAX + 0x4]
native_004ca1f1:
    LEA EAX,[ESI + 0x2c]
native_004ca1f4:
    MOV ECX,dword ptr [ESI + 0x30]
native_004ca1f7:
    MOV dword ptr [EBP + -0x40],EAX
native_004ca1fa:
    LEA EBX,[ECX + 0x2]
native_004ca1fd:
    MOV EAX,dword ptr [ESI + 0x2c]
native_004ca200:
    CMP EBX,EAX
native_004ca202:
    JG native_004ca291
native_004ca208:
    LEA EAX,[ECX + ECX*0x1]
native_004ca20b:
    ADD EAX,EAX
native_004ca20d:
    SUB EAX,ECX
native_004ca20f:
    ADD EAX,EAX
native_004ca211:
    ADD EAX,EAX
native_004ca213:
    ADD EAX,EAX
native_004ca215:
    ADD EAX,dword ptr [ESI + 0x34]
native_004ca218:
    MOV EDX,dword ptr [EBP - 0xc4]
native_004ca21e:
    MOV ECX,dword ptr [EBP - 0xc0]
native_004ca224:
    MOV dword ptr [EAX],EDX
native_004ca226:
    MOV EBX,dword ptr [EBP - 0xbc]
native_004ca22c:
    MOV EDI,dword ptr [EBP - 0xb8]
native_004ca232:
    MOV dword ptr [EAX + 0x4],ECX
native_004ca235:
    MOV EDX,dword ptr [EBP - 0xb4]
native_004ca23b:
    MOV dword ptr [EAX + 0x8],EBX
native_004ca23e:
    MOV dword ptr [EAX + 0xc],EDI
native_004ca241:
    MOV dword ptr [EAX + 0x10],EDX
native_004ca244:
    MOV EDX,dword ptr [EBP - 0xb0]
native_004ca24a:
    MOV dword ptr [EAX + 0x14],EDX
native_004ca24d:
    MOV EDX,dword ptr [EBP - 0xac]
native_004ca253:
    MOV dword ptr [EAX + 0x18],EDX
native_004ca256:
    MOV EDX,dword ptr [EBP - 0xa8]
native_004ca25c:
    MOV dword ptr [EAX + 0x1c],EDX
native_004ca25f:
    MOV EDX,dword ptr [EBP - 0xa4]
native_004ca265:
    MOV dword ptr [EAX + 0x20],EDX
native_004ca268:
    MOV EDX,dword ptr [EBP - 0xa0]
native_004ca26e:
    MOV dword ptr [EAX + 0x24],EDX
native_004ca271:
    MOV EDX,dword ptr [EBP - 0x9c]
native_004ca277:
    MOV dword ptr [EAX + 0x28],EDX
native_004ca27a:
    MOV EDX,dword ptr [EBP - 0x98]
native_004ca280:
    MOV dword ptr [EAX + 0x2c],EDX
native_004ca283:
    MOV EBX,dword ptr [ESI + 0x30]
native_004ca286:
    ADD EBX,0x2
native_004ca289:
    MOV dword ptr [ESI + 0x30],EBX
native_004ca28c:
    JMP native_004ca376
native_004ca291:
    JLE native_004ca2af
native_004ca293:
    ADD ECX,0x9
native_004ca296:
    MOV EAX,0x80000001
native_004ca29b:
    IMUL ECX
native_004ca29d:
    MOV EBX,EDX
native_004ca29f:
    ADD EBX,ECX
native_004ca2a1:
    SAR EBX,0x2
native_004ca2a4:
    SAR ECX,0x1f
native_004ca2a7:
    SUB EBX,ECX
native_004ca2a9:
    ADD EBX,EBX
native_004ca2ab:
    ADD EBX,EBX
native_004ca2ad:
    ADD EBX,EBX
native_004ca2af:
    MOV ECX,dword ptr [ESI + 0x38]
native_004ca2b2:
    LEA EAX,[EBX + EBX*0x1]
native_004ca2b5:
    ADD EAX,EAX
native_004ca2b7:
    MOV dword ptr [EBP + -0x44],ECX
native_004ca2ba:
    SUB EAX,EBX
native_004ca2bc:
    ADD EAX,EAX
native_004ca2be:
    ADD EAX,EAX
native_004ca2c0:
    ADD EAX,EAX
native_004ca2c2:
    MOV EDX,dword ptr [ECX]
native_004ca2c4:
    PUSH EAX
native_004ca2c5:
    PUSH dword ptr [ESI + 0x34]
native_004ca2c8:
    CALL dword ptr [EDX + 0x20]
native_004ca2cb:
    MOV EDI,EAX
native_004ca2cd:
    MOV ECX,dword ptr [EBP + -0x44]
native_004ca2d0:
    MOV EDX,dword ptr [ECX]
native_004ca2d2:
    PUSH EDI
native_004ca2d3:
    CALL dword ptr [EDX + 0x8]
native_004ca2d6:
    MOV EDX,EAX
native_004ca2d8:
    TEST EDI,EDI
native_004ca2da:
    JZ native_004ca652
native_004ca2e0:
    MOV EAX,0xaaaaaaab
native_004ca2e5:
    MOV EBX,dword ptr [ESI + 0x30]
native_004ca2e8:
    MUL EDX
native_004ca2ea:
    SHR EDX,0x4
native_004ca2ed:
    MOV dword ptr [ESI + 0x2c],EDX
native_004ca2f0:
    MOV dword ptr [ESI + 0x34],EDI
native_004ca2f3:
    LEA ECX,[EBX + EBX*0x1]
native_004ca2f6:
    ADD ECX,ECX
native_004ca2f8:
    SUB ECX,EBX
native_004ca2fa:
    ADD ECX,ECX
native_004ca2fc:
    ADD ECX,ECX
native_004ca2fe:
    ADD ECX,ECX
native_004ca300:
    ADD ECX,EDI
native_004ca302:
    MOV EAX,dword ptr [EBP - 0xc4]
native_004ca308:
    MOV EDX,dword ptr [EBP - 0xc0]
native_004ca30e:
    MOV dword ptr [ECX],EAX
native_004ca310:
    MOV EBX,dword ptr [EBP - 0xbc]
native_004ca316:
    MOV EDI,dword ptr [EBP - 0xb8]
native_004ca31c:
    MOV dword ptr [ECX + 0x4],EDX
native_004ca31f:
    MOV EAX,dword ptr [EBP - 0xb4]
native_004ca325:
    MOV dword ptr [ECX + 0x8],EBX
native_004ca328:
    MOV dword ptr [ECX + 0xc],EDI
native_004ca32b:
    MOV dword ptr [ECX + 0x10],EAX
native_004ca32e:
    MOV EAX,dword ptr [EBP - 0xb0]
native_004ca334:
    MOV dword ptr [ECX + 0x14],EAX
native_004ca337:
    MOV EAX,dword ptr [EBP - 0xac]
native_004ca33d:
    MOV dword ptr [ECX + 0x18],EAX
native_004ca340:
    MOV EAX,dword ptr [EBP - 0xa8]
native_004ca346:
    MOV dword ptr [ECX + 0x1c],EAX
native_004ca349:
    MOV EAX,dword ptr [EBP - 0xa4]
native_004ca34f:
    MOV dword ptr [ECX + 0x20],EAX
native_004ca352:
    MOV EAX,dword ptr [EBP - 0xa0]
native_004ca358:
    MOV dword ptr [ECX + 0x24],EAX
native_004ca35b:
    MOV EAX,dword ptr [EBP - 0x9c]
native_004ca361:
    MOV dword ptr [ECX + 0x28],EAX
native_004ca364:
    MOV EAX,dword ptr [EBP - 0x98]
native_004ca36a:
    MOV dword ptr [ECX + 0x2c],EAX
native_004ca36d:
    MOV EBX,dword ptr [ESI + 0x30]
native_004ca370:
    ADD EBX,0x2
native_004ca373:
    MOV dword ptr [ESI + 0x30],EBX
native_004ca376:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a28]
    MOV EAX,[EDX]
    POP EDX
native_004ca37b:
    ADD EAX,0x2
native_004ca37e:
    CMP EBX,0x2
native_004ca381:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a28]
    MOV [EDX],EAX
    POP EDX
native_004ca386:
    JLE native_004ca3a0
native_004ca388:
    LEA EAX,[ESI + 0x3c]
native_004ca38b:
    MOV dword ptr [EBP + -0x48],EAX
native_004ca38e:
    MOV EAX,dword ptr [ESI + 0x4c]
native_004ca391:
    CMP EAX,dword ptr [ESI + 0x40]
native_004ca394:
    JZ native_004ca53a
native_004ca39a:
    ADD EAX,0x6
native_004ca39d:
    MOV dword ptr [ESI + 0x4c],EAX
native_004ca3a0:
    FLD dword ptr [EBP - 0xc4]
native_004ca3a6:
    FLD dword ptr [ESI + 0x4]
native_004ca3a9:
    FCOM ST(1)
native_004ca3ab:
    FNSTSW AX
native_004ca3ad:
    SAHF
native_004ca3ae:
    JA native_004ca3b2
native_004ca3b0:
    FST ST(1)
native_004ca3b2:
    FSTP ST(0)
native_004ca3b4:
    FST dword ptr [ESI + 0x4]
native_004ca3b7:
    FLD dword ptr [EBP - 0xc4]
native_004ca3bd:
    FLD dword ptr [ESI + 0x10]
native_004ca3c0:
    FCOM ST(1)
native_004ca3c2:
    FNSTSW AX
native_004ca3c4:
    SAHF
native_004ca3c5:
    JC native_004ca3c9
native_004ca3c7:
    FST ST(1)
native_004ca3c9:
    FSTP ST(0)
native_004ca3cb:
    FST dword ptr [ESI + 0x10]
native_004ca3ce:
    FLD dword ptr [EBP - 0xc0]
native_004ca3d4:
    FLD dword ptr [ESI + 0x8]
native_004ca3d7:
    FCOM ST(1)
native_004ca3d9:
    FNSTSW AX
native_004ca3db:
    SAHF
native_004ca3dc:
    JA native_004ca3e0
native_004ca3de:
    FST ST(1)
native_004ca3e0:
    FSTP ST(0)
native_004ca3e2:
    FST dword ptr [ESI + 0x8]
native_004ca3e5:
    FLD dword ptr [EBP - 0xc0]
native_004ca3eb:
    FLD dword ptr [ESI + 0x14]
native_004ca3ee:
    FCOM ST(1)
native_004ca3f0:
    FNSTSW AX
native_004ca3f2:
    SAHF
native_004ca3f3:
    JC native_004ca3f7
native_004ca3f5:
    FST ST(1)
native_004ca3f7:
    FSTP ST(0)
native_004ca3f9:
    FST dword ptr [ESI + 0x14]
native_004ca3fc:
    FLD dword ptr [EBP - 0xbc]
native_004ca402:
    FLD dword ptr [ESI + 0xc]
native_004ca405:
    FCOM ST(1)
native_004ca407:
    FNSTSW AX
native_004ca409:
    SAHF
native_004ca40a:
    JA native_004ca40e
native_004ca40c:
    FST ST(1)
native_004ca40e:
    FSTP ST(0)
native_004ca410:
    FST dword ptr [ESI + 0xc]
native_004ca413:
    FLD dword ptr [EBP - 0xbc]
native_004ca419:
    FLD dword ptr [ESI + 0x18]
native_004ca41c:
    FCOM ST(1)
native_004ca41e:
    FNSTSW AX
native_004ca420:
    SAHF
native_004ca421:
    JC native_004ca425
native_004ca423:
    FST ST(1)
native_004ca425:
    FSTP ST(0)
native_004ca427:
    FST dword ptr [EBP + -0x38]
native_004ca42a:
    FSTP dword ptr [ESI + 0x18]
native_004ca42d:
    FLD dword ptr [EBP - 0xac]
native_004ca433:
    FCOM ST(5)
native_004ca435:
    FNSTSW AX
native_004ca437:
    SAHF
native_004ca438:
    MOV EDX,dword ptr [EBP + -0x1c]
native_004ca43b:
    FXCH ST(5)
native_004ca43d:
    JC native_004ca441
native_004ca43f:
    FST ST(5)
native_004ca441:
    FSTP ST(0)
native_004ca443:
    FXCH ST(4)
native_004ca445:
    FST dword ptr [ESI + 0x4]
native_004ca448:
    FLD dword ptr [EBP - 0xac]
native_004ca44e:
    FCOM ST(4)
native_004ca450:
    FNSTSW AX
native_004ca452:
    SAHF
native_004ca453:
    FXCH ST(4)
native_004ca455:
    JA native_004ca459
native_004ca457:
    FST ST(4)
native_004ca459:
    FSTP ST(0)
native_004ca45b:
    FXCH ST(3)
native_004ca45d:
    FST dword ptr [ESI + 0x10]
native_004ca460:
    FLD dword ptr [EBP - 0xa8]
native_004ca466:
    FCOM ST(3)
native_004ca468:
    FNSTSW AX
native_004ca46a:
    SAHF
native_004ca46b:
    FXCH ST(3)
native_004ca46d:
    JC native_004ca471
native_004ca46f:
    FST ST(3)
native_004ca471:
    FSTP ST(0)
native_004ca473:
    FADD st(0), ST(3)
native_004ca475:
    FXCH ST(2)
native_004ca477:
    FST dword ptr [ESI + 0x8]
native_004ca47a:
    FLD dword ptr [EBP - 0xa8]
native_004ca480:
    FCOM ST(2)
native_004ca482:
    FNSTSW AX
native_004ca484:
    SAHF
native_004ca485:
    FXCH ST(2)
native_004ca487:
    JA native_004ca48b
native_004ca489:
    FST ST(2)
native_004ca48b:
    FSTP ST(0)
native_004ca48d:
    FXCH ST(1)
native_004ca48f:
    FST dword ptr [ESI + 0x14]
native_004ca492:
    FLD dword ptr [EBP - 0xa4]
native_004ca498:
    FCOM ST(5)
native_004ca49a:
    FNSTSW AX
native_004ca49c:
    SAHF
native_004ca49d:
    FXCH ST(5)
native_004ca49f:
    JC native_004ca4a3
native_004ca4a1:
    FST ST(5)
native_004ca4a3:
    FSTP ST(0)
native_004ca4a5:
    FADD st(0), ST(1)
native_004ca4a7:
    FXCH ST(4)
native_004ca4a9:
    FST dword ptr [ESI + 0xc]
native_004ca4ac:
    FLD dword ptr [EBP - 0xa4]
native_004ca4b2:
    FLD dword ptr [EBP + -0x38]
native_004ca4b5:
    FCOM ST(1)
native_004ca4b7:
    FNSTSW AX
native_004ca4b9:
    SAHF
native_004ca4ba:
    JC native_004ca4be
native_004ca4bc:
    FST ST(1)
native_004ca4be:
    FSTP ST(0)
native_004ca4c0:
    FST dword ptr [ESI + 0x18]
native_004ca4c3:
    FADD st(0), ST(1)
native_004ca4c5:
    FXCH ST(3)
native_004ca4c7:
    FDIV dword ptr [wheelConstant008fb8e0]
native_004ca4cd:
    FXCH ST(5)
native_004ca4cf:
    FDIV dword ptr [wheelConstant008fb8e0]
native_004ca4d5:
    FXCH ST(4)
native_004ca4d7:
    FSUB st(0), ST(5)
native_004ca4d9:
    FXCH ST(2)
native_004ca4db:
    FSUB st(0), ST(4)
native_004ca4dd:
    FXCH ST(3)
native_004ca4df:
    FDIV dword ptr [wheelConstant008fb8e0]
native_004ca4e5:
    FSUB ST(1), ST(0)
native_004ca4e7:
    FXCH ST(2)
native_004ca4e9:
    FMUL st(0), ST(0)
native_004ca4eb:
    FXCH ST(5)
native_004ca4ed:
    FSTP dword ptr [ESI + 0x1c]
native_004ca4f0:
    FXCH ST(2)
native_004ca4f2:
    FMUL st(0), ST(0)
native_004ca4f4:
    FADDP ST(4), ST(0)
native_004ca4f6:
    FXCH ST(2)
native_004ca4f8:
    FSTP dword ptr [ESI + 0x20]
native_004ca4fb:
    FMUL st(0), ST(0)
native_004ca4fd:
    FADDP ST(2), ST(0)
native_004ca4ff:
    FSTP dword ptr [ESI + 0x24]
native_004ca502:
    FSQRT
native_004ca504:
    FSTP dword ptr [ESI + 0x28]
native_004ca507:
    FLD dword ptr [EBP + -0x3c]
native_004ca50a:
    FSTP dword ptr [EDX + 0x8]
native_004ca50d:
    FLD dword ptr [EBP + -0x34]
native_004ca510:
    FSTP dword ptr [EDX + 0xc]
native_004ca513:
    FLD dword ptr [EBP + -0x30]
native_004ca516:
    FSTP dword ptr [EDX + 0x10]
native_004ca519:
    FLD dword ptr [wheelConstant008fb8d4]
native_004ca51f:
    MOV EAX,dword ptr [EBP + -0x1c]
native_004ca522:
    MOV EDX,dword ptr [EAX + 0x4]
native_004ca525:
    MOV byte ptr [EDX],0x0
native_004ca528:
    MOV EAX,dword ptr [EBP + -0x1c]
native_004ca52b:
    MOV dword ptr [EAX + 0x4],0x0
native_004ca532:
    FSTP dword ptr [EAX + 0x34]
native_004ca535:
    JMP native_004ca5f6
native_004ca53a:
    ADD EBX,-0x4
native_004ca53d:
    XOR EDI,EDI
native_004ca53f:
    MOVZX EAX,word ptr [EDI*0x2 + wheelIndexPattern]
native_004ca547:
    ADD EAX,EBX
native_004ca549:
    MOV dword ptr [EBP - 0xc8],EAX
native_004ca54f:
    MOV ECX,dword ptr [ESI + 0x40]
native_004ca552:
    LEA EDX,[ECX + 0x1]
native_004ca555:
    MOV dword ptr [EBP + -0x40],ECX
native_004ca558:
    MOV EAX,dword ptr [ESI + 0x3c]
native_004ca55b:
    CMP EDX,EAX
native_004ca55d:
    JG native_004ca577
native_004ca55f:
    ADD ECX,ECX
native_004ca561:
    ADD ECX,ECX
native_004ca563:
    ADD ECX,dword ptr [ESI + 0x44]
native_004ca566:
    MOV EAX,dword ptr [EBP - 0xc8]
native_004ca56c:
    MOV dword ptr [ECX],EAX
native_004ca56e:
    MOV EDX,dword ptr [ESI + 0x40]
native_004ca571:
    INC EDX
native_004ca572:
    MOV dword ptr [ESI + 0x40],EDX
native_004ca575:
    JMP native_004ca5ea
native_004ca577:
    JLE native_004ca59c
native_004ca579:
    ADD ECX,0x30
native_004ca57c:
    MOV EAX,0x2aaaaaab
native_004ca581:
    IMUL ECX
native_004ca583:
    MOV EAX,EDX
native_004ca585:
    SAR EAX,0x3
native_004ca588:
    SAR ECX,0x1f
native_004ca58b:
    SUB EAX,ECX
native_004ca58d:
    LEA EDX,[EAX + EAX*0x1]
native_004ca590:
    ADD EDX,EDX
native_004ca592:
    SUB EDX,EAX
native_004ca594:
    ADD EDX,EDX
native_004ca596:
    ADD EDX,EDX
native_004ca598:
    ADD EDX,EDX
native_004ca59a:
    ADD EDX,EDX
native_004ca59c:
    MOV ECX,dword ptr [ESI + 0x48]
native_004ca59f:
    ADD EDX,EDX
native_004ca5a1:
    ADD EDX,EDX
native_004ca5a3:
    MOV dword ptr [EBP + -0x44],ECX
native_004ca5a6:
    MOV EAX,dword ptr [ECX]
native_004ca5a8:
    PUSH EDX
native_004ca5a9:
    PUSH dword ptr [ESI + 0x44]
native_004ca5ac:
    CALL dword ptr [EAX + 0x20]
native_004ca5af:
    MOV dword ptr [EBP + -0x40],EAX
native_004ca5b2:
    MOV ECX,dword ptr [EBP + -0x44]
native_004ca5b5:
    MOV EAX,dword ptr [ECX]
native_004ca5b7:
    MOV EDX,dword ptr [EBP + -0x40]
native_004ca5ba:
    PUSH EDX
native_004ca5bb:
    CALL dword ptr [EAX + 0x8]
native_004ca5be:
    MOV ECX,dword ptr [EBP + -0x40]
native_004ca5c1:
    TEST ECX,ECX
native_004ca5c3:
    JZ native_004ca62e
native_004ca5c5:
    SHR EAX,0x2
native_004ca5c8:
    MOV ECX,dword ptr [ESI + 0x40]
native_004ca5cb:
    MOV dword ptr [ESI + 0x3c],EAX
native_004ca5ce:
    MOV EAX,dword ptr [EBP + -0x40]
native_004ca5d1:
    MOV dword ptr [ESI + 0x44],EAX
native_004ca5d4:
    ADD ECX,ECX
native_004ca5d6:
    ADD ECX,ECX
native_004ca5d8:
    MOV EAX,dword ptr [EBP - 0xc8]
native_004ca5de:
    ADD ECX,dword ptr [EBP + -0x40]
native_004ca5e1:
    MOV dword ptr [ECX],EAX
native_004ca5e3:
    MOV ECX,dword ptr [ESI + 0x40]
native_004ca5e6:
    INC ECX
native_004ca5e7:
    MOV dword ptr [ESI + 0x40],ECX
native_004ca5ea:
    INC EDI
native_004ca5eb:
    CMP EDI,0x6
native_004ca5ee:
    JL native_004ca53f
native_004ca5f4:
    JMP native_004ca626
native_004ca5f6:
    MOV dword ptr [EBP + -0x4],0xffffffff
native_004ca5fd:
    TEST byte ptr [EBP + 0x8],0x1
native_004ca601:
    MOV dword ptr [EAX],offset wheelEffectBaseMethods
native_004ca607:
    JNZ native_004ca6b2
native_004ca60d:
    MOV EDI,dword ptr [EBP + -0x54]
native_004ca610:
    MOV ESI,dword ptr [EBP + -0x50]
native_004ca613:
    MOV EBX,dword ptr [EBP + -0x4c]
native_004ca616:
    MOV ECX,dword ptr [EBP + -0xc]
native_004ca619:
    MOV dword ptr FS:[0x0],ECX
native_004ca620:
    MOV ESP,EBP
native_004ca622:
    POP EBP
native_004ca623:
    RET 0x4
native_004ca626:
    MOV EAX,dword ptr [ESI + 0x4c]
native_004ca629:
    JMP native_004ca39a
native_004ca62e:
    LEA ECX,[ESI + 0x44]
native_004ca631:
    LEA EDX,[ESI + 0x40]
native_004ca634:
    LEA EAX,[EBP - 0xc8]
native_004ca63a:
    PUSH 0x30
native_004ca63c:
    PUSH EAX
native_004ca63d:
    PUSH 0x4
native_004ca63f:
    PUSH 0x1
native_004ca641:
    PUSH dword ptr [ESI + 0x40]
native_004ca644:
    PUSH dword ptr [ESI + 0x48]
native_004ca647:
    PUSH EDX
native_004ca648:
    MOV EDX,dword ptr [EBP + -0x48]
native_004ca64b:
    CALL wheelInsertArray
native_004ca650:
    JMP native_004ca5ea
native_004ca652:
    LEA ECX,[ESI + 0x34]
native_004ca655:
    LEA EBX,[ESI + 0x30]
native_004ca658:
    LEA EAX,[EBP - 0xc4]
native_004ca65e:
    PUSH 0x8
native_004ca660:
    MOV EDX,dword ptr [EBP + -0x40]
native_004ca663:
    PUSH EAX
native_004ca664:
    PUSH 0x18
native_004ca666:
    PUSH 0x2
native_004ca668:
    PUSH dword ptr [ESI + 0x30]
native_004ca66b:
    PUSH dword ptr [ESI + 0x38]
native_004ca66e:
    PUSH EBX
native_004ca66f:
    CALL wheelInsertArray
native_004ca674:
    MOV EBX,dword ptr [ESI + 0x30]
native_004ca677:
    JMP native_004ca376
native_004ca67c:
    FSTP ST(3)
native_004ca67e:
    FSTP ST(0)
native_004ca680:
    FLD ST(3)
native_004ca682:
    FXCH ST(4)
native_004ca684:
    FST dword ptr [EBP + -0x20]
native_004ca687:
    FXCH ST(4)
native_004ca689:
    FXCH ST(2)
native_004ca68b:
    FXCH ST(4)
native_004ca68d:
    JMP native_004ca01a
native_004ca692:
    FLD dword ptr [wheelConstant008fb8d4]
native_004ca698:
    FSTP dword ptr [EBP + -0x24]
native_004ca69b:
    FLD dword ptr [wheelConstant008fb8d4]
native_004ca6a1:
    FSTP dword ptr [EBP + -0x20]
native_004ca6a4:
    FLD dword ptr [wheelConstant008fb8d4]
native_004ca6aa:
    FSTP dword ptr [EBP + -0x28]
native_004ca6ad:
    JMP native_004c9f23
native_004ca6b2:
    MOV ECX,EAX
native_004ca6b4:
    CALL wheelReleaseMemory
native_004ca6b9:
    JMP native_004ca60d
