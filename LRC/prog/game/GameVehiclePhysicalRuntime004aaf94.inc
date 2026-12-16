//Complete original004aaf94; recovery\native\output\garage_physical_runtime_tails\function_004aaf94.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004aaf94:
    PUSH EBP
physicalRuntime_004aaf95:
    MOV EBP,ESP
physicalRuntime_004aaf97:
    PUSH -0x1
physicalRuntime_004aaf99:
    PUSH offset lrcPhysicalRuntimeHandler004aaf94
physicalRuntime_004aaf9e:
    MOV EAX,FS:[0x0]
physicalRuntime_004aafa4:
    PUSH EAX
physicalRuntime_004aafa5:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_004aafac:
    SUB ESP,0x524
physicalRuntime_004aafb2:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_004aafb5:
    MOV dword ptr [EBP - 0xa4],EDI
physicalRuntime_004aafbb:
    MOV dword ptr [EBP - 0xa0],ESI
physicalRuntime_004aafc1:
    MOV dword ptr [EBP - 0x9c],EBX
physicalRuntime_004aafc7:
    MOV dword ptr [EBP + -0x58],ECX
physicalRuntime_004aafca:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00934dd4]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004aafcf:
    TEST EAX,EAX
physicalRuntime_004aafd1:
    JZ physicalRuntime_004aafec
physicalRuntime_004aafd3:
    MOVZX EAX,byte ptr [EAX + 0xc5]
physicalRuntime_004aafda:
    TEST EAX,EAX
physicalRuntime_004aafdc:
    JZ physicalRuntime_004aafec
physicalRuntime_004aafde:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_004aafe1:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_004aafe8:
    MOV ESP,EBP
physicalRuntime_004aafea:
    POP EBP
physicalRuntime_004aafeb:
    RET
physicalRuntime_004aafec:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009b6a28]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_004aaff2:
    LEA ECX,[EBP - 0xb4]
physicalRuntime_004aaff8:
    CALL Native006b0594
physicalRuntime_004aaffd:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_004ab004:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009b6a28]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_004ab00a:
    LEA ECX,[EBP - 0x1b0]
physicalRuntime_004ab010:
    CALL Native006b0594
physicalRuntime_004ab015:
    MOV dword ptr [EBP + -0x4],0x1
physicalRuntime_004ab01c:
    LEA ECX,[EBP - 0xb4]
physicalRuntime_004ab022:
    MOV EDX,0x1
physicalRuntime_004ab027:
    CALL Native004766d4
physicalRuntime_004ab02c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00934848]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
physicalRuntime_004ab033:
    TEST EAX,EAX
physicalRuntime_004ab035:
    JNZ physicalRuntime_004acfd9
physicalRuntime_004ab03b:
    XOR EAX,EAX
physicalRuntime_004ab03d:
    CMP dword ptr [EBP - 0xb0],0x0
physicalRuntime_004ab044:
    MOV dword ptr [EBP + -0x1c],EAX
physicalRuntime_004ab047:
    JLE physicalRuntime_004acfd9
physicalRuntime_004ab04d:
    MOV ESI,dword ptr [EBP + -0x1c]
physicalRuntime_004ab050:
    LEA EAX,[ESI + ESI*0x1]
physicalRuntime_004ab053:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_004ab056:
    MOV dword ptr [EBP + -0x20],EAX
physicalRuntime_004ab059:
    MOV EBX,dword ptr [EBP - 0xac]
physicalRuntime_004ab05f:
    MOV ECX,dword ptr [EBX + ESI*0x4]
physicalRuntime_004ab062:
    MOV dword ptr [EBP + -0x28],EDX
physicalRuntime_004ab065:
    MOV EDI,dword ptr [ECX]
physicalRuntime_004ab067:
    CALL dword ptr [EDI + 0x80]
physicalRuntime_004ab06d:
    MOVZX EAX,AL
physicalRuntime_004ab070:
    TEST EAX,EAX
physicalRuntime_004ab072:
    JZ physicalRuntime_004acfc6
physicalRuntime_004ab078:
    MOV EAX,dword ptr [EBP - 0xac]
physicalRuntime_004ab07e:
    MOV EDX,dword ptr [EBP + -0x20]
physicalRuntime_004ab081:
    MOV ECX,dword ptr [EAX + EDX*0x2]
physicalRuntime_004ab084:
    MOV ESI,dword ptr [ECX]
physicalRuntime_004ab086:
    LEA EBX,[EBP - 0x210]
physicalRuntime_004ab08c:
    PUSH EBX
physicalRuntime_004ab08d:
    CALL dword ptr [ESI]
physicalRuntime_004ab08f:
    MOV EAX,dword ptr [EBP - 0xac]
physicalRuntime_004ab095:
    MOV EDX,dword ptr [EBP + -0x20]
physicalRuntime_004ab098:
    MOV ECX,dword ptr [EAX + EDX*0x2]
physicalRuntime_004ab09b:
    MOV EBX,dword ptr [ECX]
physicalRuntime_004ab09d:
    CALL dword ptr [EBX + 0x8c]
physicalRuntime_004ab0a3:
    MOV EDX,dword ptr [EAX]
physicalRuntime_004ab0a5:
    MOV ECX,dword ptr [EAX + 0x4]
physicalRuntime_004ab0a8:
    MOV EBX,dword ptr [EAX + 0x8]
physicalRuntime_004ab0ab:
    FLD dword ptr [EAX]
physicalRuntime_004ab0ad:
    MOV ESI,dword ptr [EAX + 0xc]
physicalRuntime_004ab0b0:
    MOV EDI,dword ptr [EAX + 0x10]
physicalRuntime_004ab0b3:
    MOV dword ptr [EBP - 0x170],EDX
physicalRuntime_004ab0b9:
    MOV dword ptr [EBP - 0x16c],ECX
physicalRuntime_004ab0bf:
    MOV dword ptr [EBP - 0x168],EBX
physicalRuntime_004ab0c5:
    FLD dword ptr [EAX + 0xc]
physicalRuntime_004ab0c8:
    MOV dword ptr [EBP - 0x164],ESI
physicalRuntime_004ab0ce:
    MOV EAX,dword ptr [EAX + 0x14]
physicalRuntime_004ab0d1:
    MOV dword ptr [EBP - 0x160],EDI
physicalRuntime_004ab0d7:
    MOV dword ptr [EBP - 0x15c],EAX
physicalRuntime_004ab0dd:
    FLD dword ptr [EBP - 0x1ec]
physicalRuntime_004ab0e3:
    MOV EAX,0x7f7fffff
physicalRuntime_004ab0e8:
    FSTP dword ptr [EBP + -0x2c]
physicalRuntime_004ab0eb:
    FLD dword ptr [EBP - 0x1e8]
physicalRuntime_004ab0f1:
    FLD dword ptr [EBP - 0x1e4]
physicalRuntime_004ab0f7:
    MOV dword ptr [EBP - 0x3ac],EAX
physicalRuntime_004ab0fd:
    MOV dword ptr [EBP - 0x3a8],EAX
physicalRuntime_004ab103:
    MOV dword ptr [EBP - 0x3a4],EAX
physicalRuntime_004ab109:
    MOV dword ptr [EBP - 0x128],0x7f7fffff
physicalRuntime_004ab113:
    MOV EAX,0xff7fffff
physicalRuntime_004ab118:
    MOV dword ptr [EBP - 0x124],0x7f7fffff
physicalRuntime_004ab122:
    MOV dword ptr [EBP - 0x120],0x7f7fffff
physicalRuntime_004ab12c:
    MOV dword ptr [EBP - 0x3b8],EAX
physicalRuntime_004ab132:
    MOV dword ptr [EBP - 0x3b4],EAX
physicalRuntime_004ab138:
    MOV dword ptr [EBP - 0x3b0],EAX
physicalRuntime_004ab13e:
    FXCH ST(3)
physicalRuntime_004ab140:
    FCOMP ST(2)
physicalRuntime_004ab142:
    FXCH ST(1)
physicalRuntime_004ab144:
    FSTP ST(0)
physicalRuntime_004ab146:
    FNSTSW AX
physicalRuntime_004ab148:
    SAHF
physicalRuntime_004ab149:
    MOV dword ptr [EBP - 0x11c],0xff7fffff
physicalRuntime_004ab153:
    MOV dword ptr [EBP - 0x118],0xff7fffff
physicalRuntime_004ab15d:
    MOV dword ptr [EBP - 0x114],0xff7fffff
physicalRuntime_004ab167:
    JA physicalRuntime_004ab18b
physicalRuntime_004ab169:
    FLD dword ptr [EBP - 0x16c]
physicalRuntime_004ab16f:
    FCOMP dword ptr [EBP - 0x160]
physicalRuntime_004ab175:
    FNSTSW AX
physicalRuntime_004ab177:
    SAHF
physicalRuntime_004ab178:
    JA physicalRuntime_004ab18b
physicalRuntime_004ab17a:
    FLD dword ptr [EBP - 0x168]
physicalRuntime_004ab180:
    FCOMP dword ptr [EBP - 0x15c]
physicalRuntime_004ab186:
    FNSTSW AX
physicalRuntime_004ab188:
    SAHF
physicalRuntime_004ab189:
    JBE physicalRuntime_004ab192
physicalRuntime_004ab18b:
    MOV EAX,0x1
physicalRuntime_004ab190:
    JMP physicalRuntime_004ab194
physicalRuntime_004ab192:
    XOR EAX,EAX
physicalRuntime_004ab194:
    TEST EAX,EAX
physicalRuntime_004ab196:
    JNZ physicalRuntime_004ab48e
physicalRuntime_004ab19c:
    XOR EAX,EAX
physicalRuntime_004ab19e:
    MOV EDX,dword ptr [EBP - 0x168]
physicalRuntime_004ab1a4:
    MOV ECX,dword ptr [EBP - 0x15c]
physicalRuntime_004ab1aa:
    MOV dword ptr [EBP + -0x24],EAX
physicalRuntime_004ab1ad:
    MOV dword ptr [EBP + -0x30],EDX
physicalRuntime_004ab1b0:
    FLD dword ptr [EBP - 0x168]
physicalRuntime_004ab1b6:
    FSTP dword ptr [EBP + -0x50]
physicalRuntime_004ab1b9:
    MOV dword ptr [EBP + -0x3c],ECX
physicalRuntime_004ab1bc:
    FLD dword ptr [EBP - 0x15c]
physicalRuntime_004ab1c2:
    FSTP dword ptr [EBP + -0x4c]
physicalRuntime_004ab1c5:
    XOR EBX,EBX
physicalRuntime_004ab1c7:
    MOV ECX,dword ptr [EBP + -0x24]
physicalRuntime_004ab1ca:
    LEA EAX,[ECX + ECX*0x1]
physicalRuntime_004ab1cd:
    ADD EAX,EAX
physicalRuntime_004ab1cf:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_004ab1d2:
    ADD EDX,EAX
physicalRuntime_004ab1d4:
    MOV ECX,dword ptr [EBP + EDX*0x1 - 0x170]
physicalRuntime_004ab1db:
    FLD dword ptr [EBP + EDX*0x1 - 0x170]
physicalRuntime_004ab1e2:
    FSTP dword ptr [EBP + -0x34]
physicalRuntime_004ab1e5:
    FLD dword ptr [EBP + EDX*0x1 - 0x170]
physicalRuntime_004ab1ec:
    FSTP dword ptr [EBP + -0x38]
physicalRuntime_004ab1ef:
    LEA ESI,[EBX + EBX*0x1]
physicalRuntime_004ab1f2:
    ADD ESI,ESI
physicalRuntime_004ab1f4:
    LEA EDX,[ESI + ESI*0x1]
physicalRuntime_004ab1f7:
    ADD EDX,ESI
physicalRuntime_004ab1f9:
    MOV ESI,dword ptr [EBP + EDX*0x1 - 0x16c]
physicalRuntime_004ab200:
    MOV EDI,dword ptr [EBP + -0x30]
physicalRuntime_004ab203:
    MOV dword ptr [EBP - 0xc0],ECX
physicalRuntime_004ab209:
    MOV dword ptr [EBP - 0xbc],ESI
physicalRuntime_004ab20f:
    MOV dword ptr [EBP - 0xb8],EDI
physicalRuntime_004ab215:
    FLD dword ptr [EBP - 0x210]
physicalRuntime_004ab21b:
    FMUL dword ptr [EBP + -0x38]
physicalRuntime_004ab21e:
    FADD dword ptr [EBP - 0x1ec]
physicalRuntime_004ab224:
    FLD dword ptr [EBP - 0x204]
physicalRuntime_004ab22a:
    FMUL dword ptr [EBP + EDX*0x1 - 0x16c]
physicalRuntime_004ab231:
    FADDP ST(1), ST(0)
physicalRuntime_004ab233:
    FLD dword ptr [EBP - 0x1f8]
physicalRuntime_004ab239:
    FMUL dword ptr [EBP + -0x50]
physicalRuntime_004ab23c:
    FADDP ST(1), ST(0)
physicalRuntime_004ab23e:
    FST dword ptr [EBP - 0xf8]
physicalRuntime_004ab244:
    FLD dword ptr [EBP - 0x20c]
physicalRuntime_004ab24a:
    FMUL dword ptr [EBP - 0xc0]
physicalRuntime_004ab250:
    FADD dword ptr [EBP - 0x1e8]
physicalRuntime_004ab256:
    FLD dword ptr [EBP - 0x200]
physicalRuntime_004ab25c:
    FMUL dword ptr [EBP - 0xbc]
physicalRuntime_004ab262:
    FADDP ST(1), ST(0)
physicalRuntime_004ab264:
    FLD dword ptr [EBP - 0x1f4]
physicalRuntime_004ab26a:
    FMUL dword ptr [EBP - 0xb8]
physicalRuntime_004ab270:
    FADDP ST(1), ST(0)
physicalRuntime_004ab272:
    FSTP dword ptr [EBP - 0xf4]
physicalRuntime_004ab278:
    FLD dword ptr [EBP - 0x208]
physicalRuntime_004ab27e:
    FMUL dword ptr [EBP - 0xc0]
physicalRuntime_004ab284:
    FADD dword ptr [EBP - 0x1e4]
physicalRuntime_004ab28a:
    FLD dword ptr [EBP - 0x1fc]
physicalRuntime_004ab290:
    FMUL dword ptr [EBP - 0xbc]
physicalRuntime_004ab296:
    FADDP ST(1), ST(0)
physicalRuntime_004ab298:
    FLD dword ptr [EBP - 0x1f0]
physicalRuntime_004ab29e:
    FMUL dword ptr [EBP - 0xb8]
physicalRuntime_004ab2a4:
    FADDP ST(1), ST(0)
physicalRuntime_004ab2a6:
    FSTP dword ptr [EBP - 0xf0]
physicalRuntime_004ab2ac:
    FLD dword ptr [EBP - 0x128]
physicalRuntime_004ab2b2:
    FCOM ST(1)
physicalRuntime_004ab2b4:
    FNSTSW AX
physicalRuntime_004ab2b6:
    SAHF
physicalRuntime_004ab2b7:
    FXCH ST(1)
physicalRuntime_004ab2b9:
    JBE physicalRuntime_004ab2bd
physicalRuntime_004ab2bb:
    FST ST(1)
physicalRuntime_004ab2bd:
    FXCH ST(1)
physicalRuntime_004ab2bf:
    FSTP dword ptr [EBP - 0x128]
physicalRuntime_004ab2c5:
    FLD dword ptr [EBP - 0x11c]
physicalRuntime_004ab2cb:
    FCOM ST(1)
physicalRuntime_004ab2cd:
    FNSTSW AX
physicalRuntime_004ab2cf:
    SAHF
physicalRuntime_004ab2d0:
    JC physicalRuntime_004ab2d4
physicalRuntime_004ab2d2:
    FST ST(1)
physicalRuntime_004ab2d4:
    FSTP ST(0)
physicalRuntime_004ab2d6:
    FLD dword ptr [EBP - 0xf4]
physicalRuntime_004ab2dc:
    FLD dword ptr [EBP - 0x124]
physicalRuntime_004ab2e2:
    FCOM ST(1)
physicalRuntime_004ab2e4:
    FNSTSW AX
physicalRuntime_004ab2e6:
    SAHF
physicalRuntime_004ab2e7:
    FXCH ST(1)
physicalRuntime_004ab2e9:
    JBE physicalRuntime_004ab2ed
physicalRuntime_004ab2eb:
    FST ST(1)
physicalRuntime_004ab2ed:
    FXCH ST(1)
physicalRuntime_004ab2ef:
    FSTP dword ptr [EBP - 0x124]
physicalRuntime_004ab2f5:
    FLD dword ptr [EBP - 0x118]
physicalRuntime_004ab2fb:
    FCOM ST(1)
physicalRuntime_004ab2fd:
    FNSTSW AX
physicalRuntime_004ab2ff:
    SAHF
physicalRuntime_004ab300:
    JC physicalRuntime_004ab304
physicalRuntime_004ab302:
    FST ST(1)
physicalRuntime_004ab304:
    FSTP ST(0)
physicalRuntime_004ab306:
    FLD dword ptr [EBP - 0xf0]
physicalRuntime_004ab30c:
    FLD dword ptr [EBP - 0x120]
physicalRuntime_004ab312:
    FCOM ST(1)
physicalRuntime_004ab314:
    FNSTSW AX
physicalRuntime_004ab316:
    SAHF
physicalRuntime_004ab317:
    FXCH ST(1)
physicalRuntime_004ab319:
    JBE physicalRuntime_004ab31d
physicalRuntime_004ab31b:
    FST ST(1)
physicalRuntime_004ab31d:
    FXCH ST(1)
physicalRuntime_004ab31f:
    FSTP dword ptr [EBP - 0x120]
physicalRuntime_004ab325:
    FLD dword ptr [EBP - 0x114]
physicalRuntime_004ab32b:
    FCOM ST(1)
physicalRuntime_004ab32d:
    FNSTSW AX
physicalRuntime_004ab32f:
    SAHF
physicalRuntime_004ab330:
    JC physicalRuntime_004ab334
physicalRuntime_004ab332:
    FST ST(1)
physicalRuntime_004ab334:
    FSTP ST(0)
physicalRuntime_004ab336:
    MOV EAX,dword ptr [EBP + -0x3c]
physicalRuntime_004ab339:
    MOV dword ptr [EBP - 0xcc],ECX
physicalRuntime_004ab33f:
    MOV dword ptr [EBP - 0xc8],ESI
physicalRuntime_004ab345:
    MOV dword ptr [EBP - 0xc4],EAX
physicalRuntime_004ab34b:
    FLD dword ptr [EBP - 0x210]
physicalRuntime_004ab351:
    FMUL dword ptr [EBP + -0x34]
physicalRuntime_004ab354:
    FADD dword ptr [EBP - 0x1ec]
physicalRuntime_004ab35a:
    FLD dword ptr [EBP - 0x204]
physicalRuntime_004ab360:
    FMUL dword ptr [EBP + EDX*0x1 - 0x16c]
physicalRuntime_004ab367:
    FADDP ST(1), ST(0)
physicalRuntime_004ab369:
    FLD dword ptr [EBP - 0x1f8]
physicalRuntime_004ab36f:
    FMUL dword ptr [EBP + -0x4c]
physicalRuntime_004ab372:
    FADDP ST(1), ST(0)
physicalRuntime_004ab374:
    FST dword ptr [EBP - 0x104]
physicalRuntime_004ab37a:
    FLD dword ptr [EBP - 0x20c]
physicalRuntime_004ab380:
    FMUL dword ptr [EBP - 0xcc]
physicalRuntime_004ab386:
    FADD dword ptr [EBP - 0x1e8]
physicalRuntime_004ab38c:
    FLD dword ptr [EBP - 0x200]
physicalRuntime_004ab392:
    FMUL dword ptr [EBP - 0xc8]
physicalRuntime_004ab398:
    FADDP ST(1), ST(0)
physicalRuntime_004ab39a:
    FLD dword ptr [EBP - 0x1f4]
physicalRuntime_004ab3a0:
    FMUL dword ptr [EBP - 0xc4]
physicalRuntime_004ab3a6:
    FADDP ST(1), ST(0)
physicalRuntime_004ab3a8:
    FSTP dword ptr [EBP - 0x100]
physicalRuntime_004ab3ae:
    FLD dword ptr [EBP - 0x208]
physicalRuntime_004ab3b4:
    FMUL dword ptr [EBP - 0xcc]
physicalRuntime_004ab3ba:
    FADD dword ptr [EBP - 0x1e4]
physicalRuntime_004ab3c0:
    FLD dword ptr [EBP - 0x1fc]
physicalRuntime_004ab3c6:
    FMUL dword ptr [EBP - 0xc8]
physicalRuntime_004ab3cc:
    FADDP ST(1), ST(0)
physicalRuntime_004ab3ce:
    FLD dword ptr [EBP - 0x1f0]
physicalRuntime_004ab3d4:
    FMUL dword ptr [EBP - 0xc4]
physicalRuntime_004ab3da:
    FADDP ST(1), ST(0)
physicalRuntime_004ab3dc:
    FSTP dword ptr [EBP - 0xfc]
physicalRuntime_004ab3e2:
    FLD dword ptr [EBP - 0x128]
physicalRuntime_004ab3e8:
    FCOM ST(1)
physicalRuntime_004ab3ea:
    FNSTSW AX
physicalRuntime_004ab3ec:
    SAHF
physicalRuntime_004ab3ed:
    FXCH ST(1)
physicalRuntime_004ab3ef:
    FCOM ST(4)
physicalRuntime_004ab3f1:
    FNSTSW AX
physicalRuntime_004ab3f3:
    JBE physicalRuntime_004ab3f7
physicalRuntime_004ab3f5:
    FST ST(1)
physicalRuntime_004ab3f7:
    SAHF
physicalRuntime_004ab3f8:
    FXCH ST(1)
physicalRuntime_004ab3fa:
    FSTP dword ptr [EBP - 0x128]
physicalRuntime_004ab400:
    FXCH ST(3)
physicalRuntime_004ab402:
    JA physicalRuntime_004ab406
physicalRuntime_004ab404:
    FST ST(3)
physicalRuntime_004ab406:
    FSTP ST(0)
physicalRuntime_004ab408:
    FXCH ST(2)
physicalRuntime_004ab40a:
    FSTP dword ptr [EBP - 0x11c]
physicalRuntime_004ab410:
    INC EBX
physicalRuntime_004ab411:
    FLD dword ptr [EBP - 0x100]
physicalRuntime_004ab417:
    FLD dword ptr [EBP - 0x124]
physicalRuntime_004ab41d:
    FCOM ST(1)
physicalRuntime_004ab41f:
    FNSTSW AX
physicalRuntime_004ab421:
    SAHF
physicalRuntime_004ab422:
    FXCH ST(1)
physicalRuntime_004ab424:
    FCOM ST(2)
physicalRuntime_004ab426:
    FNSTSW AX
physicalRuntime_004ab428:
    JBE physicalRuntime_004ab42c
physicalRuntime_004ab42a:
    FST ST(1)
physicalRuntime_004ab42c:
    SAHF
physicalRuntime_004ab42d:
    FXCH ST(1)
physicalRuntime_004ab42f:
    FSTP dword ptr [EBP - 0x124]
physicalRuntime_004ab435:
    FXCH ST(1)
physicalRuntime_004ab437:
    JA physicalRuntime_004ab43b
physicalRuntime_004ab439:
    FST ST(1)
physicalRuntime_004ab43b:
    FSTP ST(0)
physicalRuntime_004ab43d:
    FSTP dword ptr [EBP - 0x118]
physicalRuntime_004ab443:
    FLD dword ptr [EBP - 0xfc]
physicalRuntime_004ab449:
    FLD dword ptr [EBP - 0x120]
physicalRuntime_004ab44f:
    FCOM ST(1)
physicalRuntime_004ab451:
    FNSTSW AX
physicalRuntime_004ab453:
    SAHF
physicalRuntime_004ab454:
    FXCH ST(1)
physicalRuntime_004ab456:
    JBE physicalRuntime_004ab45a
physicalRuntime_004ab458:
    FST ST(1)
physicalRuntime_004ab45a:
    FCOM ST(2)
physicalRuntime_004ab45c:
    FNSTSW AX
physicalRuntime_004ab45e:
    SAHF
physicalRuntime_004ab45f:
    FXCH ST(1)
physicalRuntime_004ab461:
    FSTP dword ptr [EBP - 0x120]
physicalRuntime_004ab467:
    FXCH ST(1)
physicalRuntime_004ab469:
    JA physicalRuntime_004ab46d
physicalRuntime_004ab46b:
    FST ST(1)
physicalRuntime_004ab46d:
    FSTP ST(0)
physicalRuntime_004ab46f:
    FSTP dword ptr [EBP - 0x114]
physicalRuntime_004ab475:
    CMP EBX,0x2
physicalRuntime_004ab478:
    JL physicalRuntime_004ab1ef
physicalRuntime_004ab47e:
    MOV EAX,dword ptr [EBP + -0x24]
physicalRuntime_004ab481:
    INC EAX
physicalRuntime_004ab482:
    CMP EAX,0x2
physicalRuntime_004ab485:
    MOV dword ptr [EBP + -0x24],EAX
physicalRuntime_004ab488:
    JL physicalRuntime_004ab1c5
physicalRuntime_004ab48e:
    MOV EDX,dword ptr [EBP - 0x128]
physicalRuntime_004ab494:
    MOV EBX,dword ptr [EBP - 0x124]
physicalRuntime_004ab49a:
    MOV ESI,dword ptr [EBP - 0x120]
physicalRuntime_004ab4a0:
    FLD dword ptr [EBP - 0x128]
physicalRuntime_004ab4a6:
    MOV EDI,dword ptr [EBP - 0x11c]
physicalRuntime_004ab4ac:
    MOV EAX,dword ptr [EBP - 0x118]
physicalRuntime_004ab4b2:
    MOV dword ptr [EBP - 0x170],EDX
physicalRuntime_004ab4b8:
    MOV ECX,dword ptr [EBP - 0x114]
physicalRuntime_004ab4be:
    MOV dword ptr [EBP - 0x16c],EBX
physicalRuntime_004ab4c4:
    MOV dword ptr [EBP - 0x168],ESI
physicalRuntime_004ab4ca:
    FLD dword ptr [EBP - 0x11c]
physicalRuntime_004ab4d0:
    MOV dword ptr [EBP - 0x164],EDI
physicalRuntime_004ab4d6:
    MOV dword ptr [EBP - 0x160],EAX
physicalRuntime_004ab4dc:
    MOV dword ptr [EBP - 0x15c],ECX
physicalRuntime_004ab4e2:
    FLD dword ptr [physicalRuntimeConstant008fb22c]
physicalRuntime_004ab4e8:
    FADD ST(4), ST(0)
physicalRuntime_004ab4ea:
    LEA ECX,[EBP - 0x530]
physicalRuntime_004ab4f0:
    FLD dword ptr [EBP + -0x2c]
physicalRuntime_004ab4f3:
    FADDP ST(1), ST(0)
physicalRuntime_004ab4f5:
    FCOM ST(2)
physicalRuntime_004ab4f7:
    FNSTSW AX
physicalRuntime_004ab4f9:
    FXCH ST(3)
physicalRuntime_004ab4fb:
    FADD dword ptr [physicalRuntimeConstant008fb230]
physicalRuntime_004ab501:
    SAHF
physicalRuntime_004ab502:
    FXCH ST(3)
physicalRuntime_004ab504:
    FCOM ST(1)
physicalRuntime_004ab506:
    FNSTSW AX
physicalRuntime_004ab508:
    JNC physicalRuntime_004ab50c
physicalRuntime_004ab50a:
    FST ST(2)
physicalRuntime_004ab50c:
    SAHF
physicalRuntime_004ab50d:
    FXCH ST(2)
physicalRuntime_004ab50f:
    FSTP dword ptr [EBP - 0x170]
physicalRuntime_004ab515:
    JA physicalRuntime_004ab519
physicalRuntime_004ab517:
    FST ST(1)
physicalRuntime_004ab519:
    FSTP ST(0)
physicalRuntime_004ab51b:
    FSTP dword ptr [EBP - 0x164]
physicalRuntime_004ab521:
    FLD dword ptr [EBP - 0x16c]
physicalRuntime_004ab527:
    FCOM ST(1)
physicalRuntime_004ab529:
    FNSTSW AX
physicalRuntime_004ab52b:
    SAHF
physicalRuntime_004ab52c:
    FXCH ST(1)
physicalRuntime_004ab52e:
    JBE physicalRuntime_004ab532
physicalRuntime_004ab530:
    FST ST(1)
physicalRuntime_004ab532:
    FXCH ST(1)
physicalRuntime_004ab534:
    FSTP dword ptr [EBP - 0x16c]
physicalRuntime_004ab53a:
    FLD dword ptr [EBP - 0x160]
physicalRuntime_004ab540:
    FCOM ST(1)
physicalRuntime_004ab542:
    FNSTSW AX
physicalRuntime_004ab544:
    SAHF
physicalRuntime_004ab545:
    JC physicalRuntime_004ab549
physicalRuntime_004ab547:
    FST ST(1)
physicalRuntime_004ab549:
    FSTP ST(0)
physicalRuntime_004ab54b:
    FSTP dword ptr [EBP - 0x160]
physicalRuntime_004ab551:
    FLD dword ptr [EBP - 0x168]
physicalRuntime_004ab557:
    FCOM ST(1)
physicalRuntime_004ab559:
    FNSTSW AX
physicalRuntime_004ab55b:
    SAHF
physicalRuntime_004ab55c:
    FXCH ST(1)
physicalRuntime_004ab55e:
    JBE physicalRuntime_004ab562
physicalRuntime_004ab560:
    FST ST(1)
physicalRuntime_004ab562:
    FXCH ST(1)
physicalRuntime_004ab564:
    FSTP dword ptr [EBP - 0x168]
physicalRuntime_004ab56a:
    FLD dword ptr [EBP - 0x15c]
physicalRuntime_004ab570:
    FCOM ST(1)
physicalRuntime_004ab572:
    FNSTSW AX
physicalRuntime_004ab574:
    SAHF
physicalRuntime_004ab575:
    JC physicalRuntime_004ab579
physicalRuntime_004ab577:
    FST ST(1)
physicalRuntime_004ab579:
    FSTP ST(0)
physicalRuntime_004ab57b:
    FSTP dword ptr [EBP - 0x15c]
physicalRuntime_004ab581:
    CALL Native004a9a18
physicalRuntime_004ab586:
    MOV dword ptr [EBP + -0x4],0x2
physicalRuntime_004ab58d:
    MOV ECX,dword ptr [EBP - 0x1ac]
physicalRuntime_004ab593:
    LEA EDX,[ECX + 0x1]
physicalRuntime_004ab596:
    MOV EAX,dword ptr [EBP - 0x1b0]
physicalRuntime_004ab59c:
    CMP EDX,EAX
physicalRuntime_004ab59e:
    JG physicalRuntime_004ab5e4
physicalRuntime_004ab5a0:
    ADD ECX,ECX
physicalRuntime_004ab5a2:
    ADD ECX,ECX
physicalRuntime_004ab5a4:
    ADD ECX,ECX
physicalRuntime_004ab5a6:
    LEA EDX,[ECX + ECX*0x1]
physicalRuntime_004ab5a9:
    ADD EDX,EDX
physicalRuntime_004ab5ab:
    ADD EDX,EDX
physicalRuntime_004ab5ad:
    ADD EDX,EDX
physicalRuntime_004ab5af:
    ADD EDX,ECX
physicalRuntime_004ab5b1:
    LEA EAX,[EBP - 0x530]
physicalRuntime_004ab5b7:
    ADD EDX,dword ptr [EBP - 0x1a8]
physicalRuntime_004ab5bd:
    PUSH 0x88
physicalRuntime_004ab5c2:
    PUSH EAX
physicalRuntime_004ab5c3:
    PUSH EDX
physicalRuntime_004ab5c4:
    CALL physicalRuntimeDependency007bde60
physicalRuntime_004ab5c9:
    ADD ESP,0xc
physicalRuntime_004ab5cc:
    MOV EDX,dword ptr [EBP - 0x1ac]
physicalRuntime_004ab5d2:
    INC EDX
physicalRuntime_004ab5d3:
    MOV dword ptr [EBP - 0x1ac],EDX
physicalRuntime_004ab5d9:
    MOV EBX,dword ptr [EBP - 0x1a8]
physicalRuntime_004ab5df:
    JMP physicalRuntime_004ab692
physicalRuntime_004ab5e4:
    JLE physicalRuntime_004ab600
physicalRuntime_004ab5e6:
    ADD ECX,0x8
physicalRuntime_004ab5e9:
    MOV EAX,0x80000001
physicalRuntime_004ab5ee:
    IMUL ECX
physicalRuntime_004ab5f0:
    ADD EDX,ECX
physicalRuntime_004ab5f2:
    SAR EDX,0x2
physicalRuntime_004ab5f5:
    SAR ECX,0x1f
physicalRuntime_004ab5f8:
    SUB EDX,ECX
physicalRuntime_004ab5fa:
    ADD EDX,EDX
physicalRuntime_004ab5fc:
    ADD EDX,EDX
physicalRuntime_004ab5fe:
    ADD EDX,EDX
physicalRuntime_004ab600:
    MOV ECX,dword ptr [EBP - 0x1a4]
physicalRuntime_004ab606:
    ADD EDX,EDX
physicalRuntime_004ab608:
    ADD EDX,EDX
physicalRuntime_004ab60a:
    MOV dword ptr [EBP + -0x3c],ECX
physicalRuntime_004ab60d:
    ADD EDX,EDX
physicalRuntime_004ab60f:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_004ab612:
    ADD EAX,EAX
physicalRuntime_004ab614:
    ADD EAX,EAX
physicalRuntime_004ab616:
    ADD EAX,EAX
physicalRuntime_004ab618:
    ADD EAX,EDX
physicalRuntime_004ab61a:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004ab61c:
    PUSH EAX
physicalRuntime_004ab61d:
    PUSH dword ptr [EBP - 0x1a8]
physicalRuntime_004ab623:
    CALL dword ptr [EDX + 0x20]
physicalRuntime_004ab626:
    MOV EBX,EAX
physicalRuntime_004ab628:
    MOV ECX,dword ptr [EBP + -0x3c]
physicalRuntime_004ab62b:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004ab62d:
    PUSH EBX
physicalRuntime_004ab62e:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_004ab631:
    MOV EDX,EAX
physicalRuntime_004ab633:
    TEST EBX,EBX
physicalRuntime_004ab635:
    JZ physicalRuntime_004ad0d1
physicalRuntime_004ab63b:
    MOV EAX,0xf0f0f0f1
physicalRuntime_004ab640:
    MUL EDX
physicalRuntime_004ab642:
    SHR EDX,0x7
physicalRuntime_004ab645:
    MOV dword ptr [EBP - 0x1b0],EDX
physicalRuntime_004ab64b:
    MOV EDX,dword ptr [EBP - 0x1ac]
physicalRuntime_004ab651:
    MOV dword ptr [EBP - 0x1a8],EBX
physicalRuntime_004ab657:
    ADD EDX,EDX
physicalRuntime_004ab659:
    ADD EDX,EDX
physicalRuntime_004ab65b:
    ADD EDX,EDX
physicalRuntime_004ab65d:
    LEA ECX,[EDX + EDX*0x1]
physicalRuntime_004ab660:
    ADD ECX,ECX
physicalRuntime_004ab662:
    ADD ECX,ECX
physicalRuntime_004ab664:
    ADD ECX,ECX
physicalRuntime_004ab666:
    ADD ECX,EDX
physicalRuntime_004ab668:
    ADD EBX,ECX
physicalRuntime_004ab66a:
    LEA EDX,[EBP - 0x530]
physicalRuntime_004ab670:
    PUSH 0x88
physicalRuntime_004ab675:
    PUSH EDX
physicalRuntime_004ab676:
    PUSH EBX
physicalRuntime_004ab677:
    CALL physicalRuntimeDependency007bde60
physicalRuntime_004ab67c:
    ADD ESP,0xc
physicalRuntime_004ab67f:
    MOV EBX,dword ptr [EBP - 0x1a8]
physicalRuntime_004ab685:
    MOV EDX,dword ptr [EBP - 0x1ac]
physicalRuntime_004ab68b:
    INC EDX
physicalRuntime_004ab68c:
    MOV dword ptr [EBP - 0x1ac],EDX
physicalRuntime_004ab692:
    ADD EDX,EDX
physicalRuntime_004ab694:
    ADD EDX,EDX
physicalRuntime_004ab696:
    ADD EDX,EDX
physicalRuntime_004ab698:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_004ab69b:
    ADD EAX,EAX
physicalRuntime_004ab69d:
    ADD EAX,EAX
physicalRuntime_004ab69f:
    ADD EAX,EAX
physicalRuntime_004ab6a1:
    ADD EAX,EDX
physicalRuntime_004ab6a3:
    MOV EDX,dword ptr [EBP - 0x170]
physicalRuntime_004ab6a9:
    MOV dword ptr [EAX + EBX*0x1 + -0x1c],EDX
physicalRuntime_004ab6ad:
    MOV ESI,dword ptr [EBP - 0x16c]
physicalRuntime_004ab6b3:
    MOV EDI,dword ptr [EBP - 0x168]
physicalRuntime_004ab6b9:
    MOV dword ptr [EAX + EBX*0x1 + -0x18],ESI
physicalRuntime_004ab6bd:
    MOV ECX,dword ptr [EBP - 0x164]
physicalRuntime_004ab6c3:
    MOV EDX,dword ptr [EBP - 0x160]
physicalRuntime_004ab6c9:
    MOV dword ptr [EAX + EBX*0x1 + -0x14],EDI
physicalRuntime_004ab6cd:
    MOV dword ptr [EAX + EBX*0x1 + -0x10],ECX
physicalRuntime_004ab6d1:
    MOV dword ptr [EAX + EBX*0x1 + -0xc],EDX
physicalRuntime_004ab6d5:
    MOV EDX,dword ptr [EBP - 0x15c]
physicalRuntime_004ab6db:
    MOV dword ptr [EAX + EBX*0x1 + -0x8],EDX
physicalRuntime_004ab6df:
    MOV EBX,dword ptr [EBP - 0xac]
physicalRuntime_004ab6e5:
    MOV EAX,dword ptr [EBP + -0x20]
physicalRuntime_004ab6e8:
    MOV ECX,dword ptr [EBX + EAX*0x2]
physicalRuntime_004ab6eb:
    LEA EDX,[EBP - 0x214]
physicalRuntime_004ab6f1:
    LEA EAX,[EBP - 0x210]
physicalRuntime_004ab6f7:
    PUSH EAX
physicalRuntime_004ab6f8:
    MOV ECX,dword ptr [ECX + 0x790]
physicalRuntime_004ab6fe:
    PUSH EDX
physicalRuntime_004ab6ff:
    CALL Native0046517c
physicalRuntime_004ab704:
    MOV EAX,dword ptr [EBP - 0x1ac]
physicalRuntime_004ab70a:
    ADD EAX,EAX
physicalRuntime_004ab70c:
    ADD EAX,EAX
physicalRuntime_004ab70e:
    ADD EAX,EAX
physicalRuntime_004ab710:
    LEA ECX,[EAX + EAX*0x1]
physicalRuntime_004ab713:
    ADD ECX,ECX
physicalRuntime_004ab715:
    ADD ECX,ECX
physicalRuntime_004ab717:
    ADD ECX,ECX
physicalRuntime_004ab719:
    ADD ECX,EAX
physicalRuntime_004ab71b:
    MOV EBX,dword ptr [EBP - 0x1a8]
physicalRuntime_004ab721:
    MOV EDX,dword ptr [EBP - 0x214]
physicalRuntime_004ab727:
    MOV dword ptr [ECX + EBX*0x1 + -0x4],EDX
physicalRuntime_004ab72b:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_004ab730:
    MOV EDX,dword ptr [EBP - 0xac]
physicalRuntime_004ab736:
    MOVZX EAX,AL
physicalRuntime_004ab739:
    TEST EAX,EAX
physicalRuntime_004ab73b:
    JZ physicalRuntime_004ab979
physicalRuntime_004ab741:
    ADD EDX,dword ptr [EBP + -0x28]
physicalRuntime_004ab744:
    MOV EAX,dword ptr [EDX]
physicalRuntime_004ab746:
    MOV ECX,dword ptr [EAX + 0x790]
physicalRuntime_004ab74c:
    MOV EBX,dword ptr [ECX + 0x40]
physicalRuntime_004ab74f:
    MOV ESI,dword ptr [EBX + 0x30]
physicalRuntime_004ab752:
    FLD dword ptr [EBP - 0x210]
physicalRuntime_004ab758:
    FLD ST(0)
physicalRuntime_004ab75a:
    FLD dword ptr [EBP - 0x204]
physicalRuntime_004ab760:
    FLD ST(0)
physicalRuntime_004ab762:
    FLD dword ptr [EBP - 0x1f8]
physicalRuntime_004ab768:
    FLD ST(0)
physicalRuntime_004ab76a:
    FLD dword ptr [ESI]
physicalRuntime_004ab76c:
    FMUL ST(5), ST(0)
physicalRuntime_004ab76e:
    FLD dword ptr [ESI + 0x4]
physicalRuntime_004ab771:
    FMUL ST(4), ST(0)
physicalRuntime_004ab773:
    FXCH ST(4)
physicalRuntime_004ab775:
    FADDP ST(6), ST(0)
physicalRuntime_004ab777:
    FLD ST(2)
physicalRuntime_004ab779:
    FMUL dword ptr [ESI + 0x8]
physicalRuntime_004ab77c:
    FADDP ST(6), ST(0)
physicalRuntime_004ab77e:
    FLD ST(4)
physicalRuntime_004ab780:
    FXCH ST(6)
physicalRuntime_004ab782:
    FSTP dword ptr [EBP - 0x4a8]
physicalRuntime_004ab788:
    FLD ST(6)
physicalRuntime_004ab78a:
    MOV EDI,dword ptr [EBP - 0x4a8]
physicalRuntime_004ab790:
    FMUL dword ptr [ESI + 0xc]
physicalRuntime_004ab793:
    FXCH ST(6)
physicalRuntime_004ab795:
    FMUL dword ptr [ESI + 0x10]
physicalRuntime_004ab798:
    FADDP ST(6), ST(0)
physicalRuntime_004ab79a:
    FLD ST(2)
physicalRuntime_004ab79c:
    FMUL dword ptr [ESI + 0x14]
physicalRuntime_004ab79f:
    FADDP ST(6), ST(0)
physicalRuntime_004ab7a1:
    FLD ST(6)
physicalRuntime_004ab7a3:
    FXCH ST(6)
physicalRuntime_004ab7a5:
    FSTP dword ptr [EBP - 0x49c]
physicalRuntime_004ab7ab:
    FLD ST(4)
physicalRuntime_004ab7ad:
    FXCH ST(6)
physicalRuntime_004ab7af:
    FMUL dword ptr [ESI + 0x18]
physicalRuntime_004ab7b2:
    FXCH ST(6)
physicalRuntime_004ab7b4:
    FMUL dword ptr [ESI + 0x1c]
physicalRuntime_004ab7b7:
    FADDP ST(6), ST(0)
physicalRuntime_004ab7b9:
    FLD dword ptr [ESI + 0x20]
physicalRuntime_004ab7bc:
    FMUL ST(2), ST(0)
physicalRuntime_004ab7be:
    FXCH ST(2)
physicalRuntime_004ab7c0:
    FADDP ST(6), ST(0)
physicalRuntime_004ab7c2:
    FXCH ST(5)
physicalRuntime_004ab7c4:
    FSTP dword ptr [EBP - 0x490]
physicalRuntime_004ab7ca:
    FLD dword ptr [ESI + 0x24]
physicalRuntime_004ab7cd:
    FMUL ST(6), ST(0)
physicalRuntime_004ab7cf:
    FXCH ST(6)
physicalRuntime_004ab7d1:
    FADD dword ptr [EBP - 0x1ec]
physicalRuntime_004ab7d7:
    FXCH ST(4)
physicalRuntime_004ab7d9:
    FMUL dword ptr [ESI + 0x28]
physicalRuntime_004ab7dc:
    FADDP ST(4), ST(0)
physicalRuntime_004ab7de:
    FXCH ST(1)
physicalRuntime_004ab7e0:
    FMUL dword ptr [ESI + 0x2c]
physicalRuntime_004ab7e3:
    FADDP ST(3), ST(0)
physicalRuntime_004ab7e5:
    FXCH ST(2)
physicalRuntime_004ab7e7:
    FSTP dword ptr [EBP - 0x484]
physicalRuntime_004ab7ed:
    FLD dword ptr [EBP - 0x20c]
physicalRuntime_004ab7f3:
    FLD ST(0)
physicalRuntime_004ab7f5:
    FMULP ST(4), ST(0)
physicalRuntime_004ab7f7:
    FLD dword ptr [EBP - 0x200]
physicalRuntime_004ab7fd:
    FLD ST(0)
physicalRuntime_004ab7ff:
    FMULP ST(3), ST(0)
physicalRuntime_004ab801:
    FXCH ST(2)
physicalRuntime_004ab803:
    FADDP ST(4), ST(0)
physicalRuntime_004ab805:
    FLD ST(1)
physicalRuntime_004ab807:
    FLD dword ptr [EBP - 0x1f4]
physicalRuntime_004ab80d:
    FLD ST(0)
physicalRuntime_004ab80f:
    FMUL dword ptr [ESI + 0x8]
physicalRuntime_004ab812:
    FADDP ST(6), ST(0)
physicalRuntime_004ab814:
    FLD ST(3)
physicalRuntime_004ab816:
    FXCH ST(6)
physicalRuntime_004ab818:
    FSTP dword ptr [EBP - 0x4a4]
physicalRuntime_004ab81e:
    FLD ST(2)
physicalRuntime_004ab820:
    MOV EAX,dword ptr [EBP - 0x4a4]
physicalRuntime_004ab826:
    FMUL dword ptr [ESI + 0xc]
physicalRuntime_004ab829:
    FXCH ST(6)
physicalRuntime_004ab82b:
    FMUL dword ptr [ESI + 0x10]
physicalRuntime_004ab82e:
    FADDP ST(6), ST(0)
physicalRuntime_004ab830:
    FLD ST(0)
physicalRuntime_004ab832:
    FMUL dword ptr [ESI + 0x14]
physicalRuntime_004ab835:
    FADDP ST(6), ST(0)
physicalRuntime_004ab837:
    FLD ST(2)
physicalRuntime_004ab839:
    FXCH ST(6)
physicalRuntime_004ab83b:
    FSTP dword ptr [EBP - 0x498]
physicalRuntime_004ab841:
    FXCH ST(2)
physicalRuntime_004ab843:
    FMUL st(0), ST(6)
physicalRuntime_004ab845:
    FXCH ST(5)
physicalRuntime_004ab847:
    FMUL dword ptr [ESI + 0x18]
physicalRuntime_004ab84a:
    FLD dword ptr [ESI + 0x1c]
physicalRuntime_004ab84d:
    FMUL ST(2), ST(0)
physicalRuntime_004ab84f:
    FXCH ST(2)
physicalRuntime_004ab851:
    FADDP ST(1), ST(0)
physicalRuntime_004ab853:
    FLD ST(2)
physicalRuntime_004ab855:
    FMUL st(0), ST(5)
physicalRuntime_004ab857:
    FADDP ST(1), ST(0)
physicalRuntime_004ab859:
    FSTP dword ptr [EBP - 0x48c]
physicalRuntime_004ab85f:
    FXCH ST(4)
physicalRuntime_004ab861:
    FADD dword ptr [EBP - 0x1e8]
physicalRuntime_004ab867:
    FXCH ST(2)
physicalRuntime_004ab869:
    FMUL dword ptr [ESI + 0x28]
physicalRuntime_004ab86c:
    FADDP ST(2), ST(0)
physicalRuntime_004ab86e:
    FMUL dword ptr [ESI + 0x2c]
physicalRuntime_004ab871:
    FADDP ST(1), ST(0)
physicalRuntime_004ab873:
    FSTP dword ptr [EBP - 0x480]
physicalRuntime_004ab879:
    FLD dword ptr [EBP - 0x208]
physicalRuntime_004ab87f:
    FLD dword ptr [EBP - 0x1fc]
physicalRuntime_004ab885:
    FMUL ST(3), ST(0)
physicalRuntime_004ab887:
    FLD dword ptr [ESI]
physicalRuntime_004ab889:
    FMUL st(0), ST(2)
physicalRuntime_004ab88b:
    FLD dword ptr [ESI + 0x4]
physicalRuntime_004ab88e:
    FMUL st(0), ST(2)
physicalRuntime_004ab890:
    FADDP ST(1), ST(0)
physicalRuntime_004ab892:
    FLD dword ptr [EBP - 0x1f0]
physicalRuntime_004ab898:
    FMUL ST(4), ST(0)
physicalRuntime_004ab89a:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_004ab89d:
    FMUL st(0), ST(1)
physicalRuntime_004ab89f:
    FADDP ST(2), ST(0)
physicalRuntime_004ab8a1:
    FXCH ST(1)
physicalRuntime_004ab8a3:
    FSTP dword ptr [EBP - 0x4a0]
physicalRuntime_004ab8a9:
    FLD dword ptr [ESI + 0xc]
physicalRuntime_004ab8ac:
    FMUL st(0), ST(3)
physicalRuntime_004ab8ae:
    FLD dword ptr [ESI + 0x10]
physicalRuntime_004ab8b1:
    FMUL st(0), ST(3)
physicalRuntime_004ab8b3:
    FADDP ST(1), ST(0)
physicalRuntime_004ab8b5:
    FLD dword ptr [ESI + 0x14]
physicalRuntime_004ab8b8:
    FMUL st(0), ST(2)
physicalRuntime_004ab8ba:
    FADDP ST(1), ST(0)
physicalRuntime_004ab8bc:
    FSTP dword ptr [EBP - 0x494]
physicalRuntime_004ab8c2:
    FLD dword ptr [ESI + 0x18]
physicalRuntime_004ab8c5:
    FMUL st(0), ST(3)
physicalRuntime_004ab8c7:
    FADDP ST(5), ST(0)
physicalRuntime_004ab8c9:
    FXCH ST(3)
physicalRuntime_004ab8cb:
    FADDP ST(4), ST(0)
physicalRuntime_004ab8cd:
    FXCH ST(3)
physicalRuntime_004ab8cf:
    FSTP dword ptr [EBP - 0x488]
physicalRuntime_004ab8d5:
    FMULP ST(3), ST(0)
physicalRuntime_004ab8d7:
    FXCH ST(2)
physicalRuntime_004ab8d9:
    FADD dword ptr [EBP - 0x1e4]
physicalRuntime_004ab8df:
    FXCH ST(1)
physicalRuntime_004ab8e1:
    FMUL dword ptr [ESI + 0x28]
physicalRuntime_004ab8e4:
    FADDP ST(1), ST(0)
physicalRuntime_004ab8e6:
    FXCH ST(1)
physicalRuntime_004ab8e8:
    FMUL dword ptr [ESI + 0x2c]
physicalRuntime_004ab8eb:
    FADDP ST(1), ST(0)
physicalRuntime_004ab8ed:
    FSTP dword ptr [EBP - 0x47c]
physicalRuntime_004ab8f3:
    MOV dword ptr [EBP - 0x1a0],EDI
physicalRuntime_004ab8f9:
    MOV dword ptr [EBP - 0x19c],EAX
physicalRuntime_004ab8ff:
    MOV EAX,dword ptr [EBP - 0x4a0]
physicalRuntime_004ab905:
    MOV dword ptr [EBP - 0x198],EAX
physicalRuntime_004ab90b:
    MOV EAX,dword ptr [EBP - 0x49c]
physicalRuntime_004ab911:
    MOV dword ptr [EBP - 0x194],EAX
physicalRuntime_004ab917:
    MOV EAX,dword ptr [EBP - 0x498]
physicalRuntime_004ab91d:
    MOV dword ptr [EBP - 0x190],EAX
physicalRuntime_004ab923:
    MOV EAX,dword ptr [EBP - 0x494]
physicalRuntime_004ab929:
    MOV dword ptr [EBP - 0x18c],EAX
physicalRuntime_004ab92f:
    MOV EAX,dword ptr [EBP - 0x490]
physicalRuntime_004ab935:
    MOV dword ptr [EBP - 0x188],EAX
physicalRuntime_004ab93b:
    MOV EAX,dword ptr [EBP - 0x48c]
physicalRuntime_004ab941:
    MOV dword ptr [EBP - 0x184],EAX
physicalRuntime_004ab947:
    MOV EAX,dword ptr [EBP - 0x488]
physicalRuntime_004ab94d:
    MOV dword ptr [EBP - 0x180],EAX
physicalRuntime_004ab953:
    MOV EAX,dword ptr [EBP - 0x484]
physicalRuntime_004ab959:
    MOV dword ptr [EBP - 0x17c],EAX
physicalRuntime_004ab95f:
    MOV EAX,dword ptr [EBP - 0x480]
physicalRuntime_004ab965:
    MOV dword ptr [EBP - 0x178],EAX
physicalRuntime_004ab96b:
    MOV EAX,dword ptr [EBP - 0x47c]
physicalRuntime_004ab971:
    MOV dword ptr [EBP - 0x174],EAX
physicalRuntime_004ab977:
    JMP physicalRuntime_004ab9f6
physicalRuntime_004ab979:
    ADD EDX,dword ptr [EBP + -0x28]
physicalRuntime_004ab97c:
    MOV ECX,dword ptr [EDX]
physicalRuntime_004ab97e:
    MOV EBX,dword ptr [ECX + 0x790]
physicalRuntime_004ab984:
    MOV ESI,dword ptr [EBX + 0x40]
physicalRuntime_004ab987:
    MOV EAX,dword ptr [ESI + 0x30]
physicalRuntime_004ab98a:
    MOV EDI,dword ptr [EAX + 0x30]
physicalRuntime_004ab98d:
    MOV dword ptr [EBP - 0x1a0],EDI
physicalRuntime_004ab993:
    MOV ECX,dword ptr [EAX + 0x34]
physicalRuntime_004ab996:
    MOV dword ptr [EBP - 0x19c],ECX
physicalRuntime_004ab99c:
    MOV ECX,dword ptr [EAX + 0x38]
physicalRuntime_004ab99f:
    MOV dword ptr [EBP - 0x198],ECX
physicalRuntime_004ab9a5:
    MOV ECX,dword ptr [EAX + 0x3c]
physicalRuntime_004ab9a8:
    MOV dword ptr [EBP - 0x194],ECX
physicalRuntime_004ab9ae:
    MOV ECX,dword ptr [EAX + 0x40]
physicalRuntime_004ab9b1:
    MOV dword ptr [EBP - 0x190],ECX
physicalRuntime_004ab9b7:
    MOV ECX,dword ptr [EAX + 0x44]
physicalRuntime_004ab9ba:
    MOV dword ptr [EBP - 0x18c],ECX
physicalRuntime_004ab9c0:
    MOV ECX,dword ptr [EAX + 0x48]
physicalRuntime_004ab9c3:
    MOV dword ptr [EBP - 0x188],ECX
physicalRuntime_004ab9c9:
    MOV ECX,dword ptr [EAX + 0x4c]
physicalRuntime_004ab9cc:
    MOV dword ptr [EBP - 0x184],ECX
physicalRuntime_004ab9d2:
    MOV ECX,dword ptr [EAX + 0x50]
physicalRuntime_004ab9d5:
    MOV dword ptr [EBP - 0x180],ECX
physicalRuntime_004ab9db:
    MOV ECX,dword ptr [EAX + 0x54]
physicalRuntime_004ab9de:
    MOV dword ptr [EBP - 0x17c],ECX
physicalRuntime_004ab9e4:
    MOV ECX,dword ptr [EAX + 0x58]
physicalRuntime_004ab9e7:
    MOV dword ptr [EBP - 0x178],ECX
physicalRuntime_004ab9ed:
    MOV EAX,dword ptr [EAX + 0x5c]
physicalRuntime_004ab9f0:
    MOV dword ptr [EBP - 0x174],EAX
physicalRuntime_004ab9f6:
    MOV ECX,dword ptr [EDX]
physicalRuntime_004ab9f8:
    MOV EBX,dword ptr [ECX + 0x790]
physicalRuntime_004ab9fe:
    MOV EDX,dword ptr [EBX + 0x40]
physicalRuntime_004aba01:
    MOV ESI,dword ptr [EDX]
physicalRuntime_004aba03:
    MOV EDI,dword ptr [EDX + 0x4]
physicalRuntime_004aba06:
    MOV EAX,dword ptr [EDX + 0x8]
physicalRuntime_004aba09:
    MOV dword ptr [EBP - 0x158],ESI
physicalRuntime_004aba0f:
    XOR ESI,ESI
physicalRuntime_004aba11:
    MOV dword ptr [EBP - 0x154],EDI
physicalRuntime_004aba17:
    MOV dword ptr [EBP - 0x150],EAX
physicalRuntime_004aba1d:
    MOV EAX,dword ptr [EDX + 0xc]
physicalRuntime_004aba20:
    MOV dword ptr [EBP - 0x14c],EAX
physicalRuntime_004aba26:
    MOV EAX,dword ptr [EDX + 0x10]
physicalRuntime_004aba29:
    MOV dword ptr [EBP - 0x148],EAX
physicalRuntime_004aba2f:
    MOV EAX,dword ptr [EDX + 0x14]
physicalRuntime_004aba32:
    MOV dword ptr [EBP - 0x144],EAX
physicalRuntime_004aba38:
    MOV EAX,dword ptr [EDX + 0x18]
physicalRuntime_004aba3b:
    MOV dword ptr [EBP - 0x140],EAX
physicalRuntime_004aba41:
    MOV EAX,dword ptr [EDX + 0x1c]
physicalRuntime_004aba44:
    MOV dword ptr [EBP - 0x13c],EAX
physicalRuntime_004aba4a:
    MOV EAX,dword ptr [EDX + 0x20]
physicalRuntime_004aba4d:
    MOV dword ptr [EBP - 0x138],EAX
physicalRuntime_004aba53:
    MOV EAX,dword ptr [EDX + 0x24]
physicalRuntime_004aba56:
    MOV dword ptr [EBP - 0x134],EAX
physicalRuntime_004aba5c:
    MOV EAX,dword ptr [EDX + 0x28]
physicalRuntime_004aba5f:
    MOV dword ptr [EBP - 0x130],EAX
physicalRuntime_004aba65:
    MOV EAX,dword ptr [EDX + 0x2c]
physicalRuntime_004aba68:
    MOV dword ptr [EBP - 0x12c],EAX
physicalRuntime_004aba6e:
    FLD dword ptr [EBP - 0x1a0]
physicalRuntime_004aba74:
    FLD ST(0)
physicalRuntime_004aba76:
    FMUL st(0), ST(0)
physicalRuntime_004aba78:
    FLD dword ptr [EBP - 0x198]
physicalRuntime_004aba7e:
    FLD ST(0)
physicalRuntime_004aba80:
    FMUL st(0), ST(0)
physicalRuntime_004aba82:
    FXCH ST(2)
physicalRuntime_004aba84:
    FADD dword ptr [physicalRuntimeConstant008fb22c]
physicalRuntime_004aba8a:
    FADDP ST(2), ST(0)
physicalRuntime_004aba8c:
    FXCH ST(1)
physicalRuntime_004aba8e:
    FSQRT
physicalRuntime_004aba90:
    FCOM dword ptr [physicalRuntimeConstant008fb22c]
physicalRuntime_004aba96:
    FNSTSW AX
physicalRuntime_004aba98:
    SAHF
physicalRuntime_004aba99:
    JZ physicalRuntime_004ad0a6
physicalRuntime_004aba9f:
    FDIV ST(2), ST(0)
physicalRuntime_004abaa1:
    FDIV ST(1), ST(0)
physicalRuntime_004abaa3:
    FXCH ST(2)
physicalRuntime_004abaa5:
    FST dword ptr [EBP - 0x110]
physicalRuntime_004abaab:
    FLD dword ptr [physicalRuntimeConstant008fb22c]
physicalRuntime_004abab1:
    FDIVRP ST(3), ST(0)
physicalRuntime_004abab3:
    FXCH ST(2)
physicalRuntime_004abab5:
    FSTP dword ptr [EBP - 0x10c]
physicalRuntime_004ababb:
    FST dword ptr [EBP - 0x108]
physicalRuntime_004abac1:
    MOV EDI,dword ptr [EBP - 0x110]
physicalRuntime_004abac7:
    FXCH ST(1)
physicalRuntime_004abac9:
    FCHS
physicalRuntime_004abacb:
    MOV EDX,dword ptr [EBP - 0x178]
physicalRuntime_004abad1:
    MOV dword ptr [EBP - 0x1a0],EDI
physicalRuntime_004abad7:
    MOV EAX,dword ptr [EBP - 0x10c]
physicalRuntime_004abadd:
    MOV ECX,dword ptr [EBP - 0x174]
physicalRuntime_004abae3:
    MOV dword ptr [EBP - 0x19c],EAX
physicalRuntime_004abae9:
    MOV EAX,dword ptr [EBP - 0x108]
physicalRuntime_004abaef:
    MOV EBX,0xff7fffff
physicalRuntime_004abaf4:
    MOV dword ptr [EBP - 0x198],EAX
physicalRuntime_004abafa:
    FXCH ST(1)
physicalRuntime_004abafc:
    FSTP dword ptr [EBP - 0x340]
physicalRuntime_004abb02:
    MOV dword ptr [EBP - 0x33c],ESI
physicalRuntime_004abb08:
    FSTP dword ptr [EBP - 0x338]
physicalRuntime_004abb0e:
    MOV EAX,dword ptr [EBP - 0x340]
physicalRuntime_004abb14:
    MOV dword ptr [EBP - 0x194],EAX
physicalRuntime_004abb1a:
    MOV dword ptr [EBP - 0x190],0x0
physicalRuntime_004abb24:
    MOV EAX,dword ptr [EBP - 0x338]
physicalRuntime_004abb2a:
    MOV dword ptr [EBP - 0x18c],EAX
physicalRuntime_004abb30:
    MOV EAX,dword ptr [EBP - 0x17c]
physicalRuntime_004abb36:
    MOV dword ptr [EBP - 0x34c],ESI
physicalRuntime_004abb3c:
    MOV dword ptr [EBP - 0x348],0xbf800000
physicalRuntime_004abb46:
    MOV dword ptr [EBP - 0x344],ESI
physicalRuntime_004abb4c:
    MOV dword ptr [EBP - 0x188],0x0
physicalRuntime_004abb56:
    MOV dword ptr [EBP - 0x184],0xbf800000
physicalRuntime_004abb60:
    MOV dword ptr [EBP - 0x180],0x0
physicalRuntime_004abb6a:
    MOV dword ptr [EBP - 0x358],EAX
physicalRuntime_004abb70:
    MOV dword ptr [EBP - 0x354],EDX
physicalRuntime_004abb76:
    MOV dword ptr [EBP - 0x350],ECX
physicalRuntime_004abb7c:
    MOV dword ptr [EBP - 0x17c],EAX
physicalRuntime_004abb82:
    MOV dword ptr [EBP - 0x178],EDX
physicalRuntime_004abb88:
    MOV EDX,dword ptr [EBP + -0x20]
physicalRuntime_004abb8b:
    MOV dword ptr [EBP - 0x174],ECX
physicalRuntime_004abb91:
    MOV ECX,0x7f7fffff
physicalRuntime_004abb96:
    MOV dword ptr [EBP - 0x3c4],ECX
physicalRuntime_004abb9c:
    MOV dword ptr [EBP - 0x3c0],ECX
physicalRuntime_004abba2:
    MOV dword ptr [EBP - 0x3bc],ECX
physicalRuntime_004abba8:
    MOV dword ptr [EBP - 0xec],0x7f7fffff
physicalRuntime_004abbb2:
    MOV dword ptr [EBP - 0xe8],0x7f7fffff
physicalRuntime_004abbbc:
    MOV dword ptr [EBP - 0xe4],0x7f7fffff
physicalRuntime_004abbc6:
    MOV dword ptr [EBP - 0x3d0],EBX
physicalRuntime_004abbcc:
    MOV dword ptr [EBP - 0x3cc],EBX
physicalRuntime_004abbd2:
    MOV dword ptr [EBP - 0x3c8],EBX
physicalRuntime_004abbd8:
    MOV dword ptr [EBP - 0xe0],0xff7fffff
physicalRuntime_004abbe2:
    MOV dword ptr [EBP - 0xdc],0xff7fffff
physicalRuntime_004abbec:
    MOV dword ptr [EBP - 0xd8],0xff7fffff
physicalRuntime_004abbf6:
    FLD dword ptr [EBP - 0x19c]
physicalRuntime_004abbfc:
    FLD ST(0)
physicalRuntime_004abbfe:
    MOV EAX,dword ptr [EBP - 0xac]
physicalRuntime_004abc04:
    FLD dword ptr [EBP - 0x194]
physicalRuntime_004abc0a:
    FLD ST(0)
physicalRuntime_004abc0c:
    MOV EAX,dword ptr [EAX + EDX*0x2]
physicalRuntime_004abc0f:
    FLD dword ptr [EBP - 0x190]
physicalRuntime_004abc15:
    MOV EAX,dword ptr [EAX + 0x790]
physicalRuntime_004abc1b:
    MOV EAX,dword ptr [EAX + 0x40]
physicalRuntime_004abc1e:
    FLD dword ptr [EBP - 0x1a0]
physicalRuntime_004abc24:
    FMUL st(0), ST(1)
physicalRuntime_004abc26:
    MOV EDX,dword ptr [EAX + 0x30]
physicalRuntime_004abc29:
    FST dword ptr [EBP + -0x2c]
physicalRuntime_004abc2c:
    MOV EAX,dword ptr [EDX + 0x30]
physicalRuntime_004abc2f:
    FXCH ST(4)
physicalRuntime_004abc31:
    FMUL dword ptr [EBP - 0x18c]
physicalRuntime_004abc37:
    FST dword ptr [EBP + -0x38]
physicalRuntime_004abc3a:
    FXCH ST(2)
physicalRuntime_004abc3c:
    FMUL dword ptr [EBP - 0x184]
physicalRuntime_004abc42:
    FST dword ptr [EBP + -0x40]
physicalRuntime_004abc45:
    FLD dword ptr [EBP - 0x180]
physicalRuntime_004abc4b:
    FMULP ST(5), ST(0)
physicalRuntime_004abc4d:
    FLD dword ptr [EBP - 0x188]
physicalRuntime_004abc53:
    FLD ST(0)
physicalRuntime_004abc55:
    FMULP ST(4), ST(0)
physicalRuntime_004abc57:
    FXCH ST(3)
physicalRuntime_004abc59:
    FADDP ST(5), ST(0)
physicalRuntime_004abc5b:
    FLD dword ptr [EBP - 0x198]
physicalRuntime_004abc61:
    FLD ST(0)
physicalRuntime_004abc63:
    FMULP ST(2), ST(0)
physicalRuntime_004abc65:
    FXCH ST(1)
physicalRuntime_004abc67:
    FADDP ST(5), ST(0)
physicalRuntime_004abc69:
    FMUL st(0), ST(1)
physicalRuntime_004abc6b:
    FMULP ST(2), ST(0)
physicalRuntime_004abc6d:
    FXCH ST(1)
physicalRuntime_004abc6f:
    FSUBP ST(3), ST(0)
physicalRuntime_004abc71:
    FLD ST(3)
physicalRuntime_004abc73:
    FMULP ST(2), ST(0)
physicalRuntime_004abc75:
    FLD dword ptr [EBP - 0x180]
physicalRuntime_004abc7b:
    FMUL ST(2), ST(0)
physicalRuntime_004abc7d:
    FXCH ST(2)
physicalRuntime_004abc7f:
    FSUBP ST(3), ST(0)
physicalRuntime_004abc81:
    FLD dword ptr [EBP - 0x18c]
physicalRuntime_004abc87:
    FLD ST(0)
physicalRuntime_004abc89:
    FLD ST(2)
physicalRuntime_004abc8b:
    FLD dword ptr [EBP - 0x184]
physicalRuntime_004abc91:
    FMUL ST(2), ST(0)
physicalRuntime_004abc93:
    FXCH ST(1)
physicalRuntime_004abc95:
    FMUL st(0), ST(5)
physicalRuntime_004abc97:
    FXCH ST(2)
physicalRuntime_004abc99:
    FMUL dword ptr [EBP - 0x1a0]
physicalRuntime_004abc9f:
    FSUBP ST(6), ST(0)
physicalRuntime_004abca1:
    FLD ST(0)
physicalRuntime_004abca3:
    FMUL st(0), ST(3)
physicalRuntime_004abca5:
    FSUBP ST(2), ST(0)
physicalRuntime_004abca7:
    FXCH ST(1)
physicalRuntime_004abca9:
    FDIV st(0), ST(5)
physicalRuntime_004abcab:
    FSTP dword ptr [EBP + -0x44]
physicalRuntime_004abcae:
    FXCH ST(5)
physicalRuntime_004abcb0:
    FCHS
physicalRuntime_004abcb2:
    FMUL st(0), ST(3)
physicalRuntime_004abcb4:
    FLD dword ptr [EBP - 0x198]
physicalRuntime_004abcba:
    FMUL ST(6), ST(0)
physicalRuntime_004abcbc:
    FXCH ST(6)
physicalRuntime_004abcbe:
    FADDP ST(1), ST(0)
physicalRuntime_004abcc0:
    FDIV st(0), ST(4)
physicalRuntime_004abcc2:
    FXCH ST(2)
physicalRuntime_004abcc4:
    FMUL st(0), ST(5)
physicalRuntime_004abcc6:
    FXCH ST(2)
physicalRuntime_004abcc8:
    FSTP dword ptr [EBP + -0x60]
physicalRuntime_004abccb:
    FLD dword ptr [EBP + -0x38]
physicalRuntime_004abcce:
    FSUBRP ST(2), ST(0)
physicalRuntime_004abcd0:
    FXCH ST(1)
physicalRuntime_004abcd2:
    FDIV st(0), ST(3)
physicalRuntime_004abcd4:
    FSTP dword ptr [EBP + -0x38]
physicalRuntime_004abcd7:
    FLD dword ptr [EBP - 0x194]
physicalRuntime_004abcdd:
    FLD ST(0)
physicalRuntime_004abcdf:
    FCHS
physicalRuntime_004abce1:
    FMUL st(0), ST(3)
physicalRuntime_004abce3:
    FLD dword ptr [EBP - 0x188]
physicalRuntime_004abce9:
    FLD ST(0)
physicalRuntime_004abceb:
    FMUL st(0), ST(4)
physicalRuntime_004abced:
    FADDP ST(2), ST(0)
physicalRuntime_004abcef:
    FXCH ST(1)
physicalRuntime_004abcf1:
    FDIV st(0), ST(5)
physicalRuntime_004abcf3:
    FSTP dword ptr [EBP + -0x64]
physicalRuntime_004abcf6:
    FLD ST(0)
physicalRuntime_004abcf8:
    FMUL st(0), ST(6)
physicalRuntime_004abcfa:
    FLD dword ptr [EBP - 0x1a0]
physicalRuntime_004abd00:
    FMUL ST(5), ST(0)
physicalRuntime_004abd02:
    FXCH ST(1)
physicalRuntime_004abd04:
    FSUBP ST(5), ST(0)
physicalRuntime_004abd06:
    FXCH ST(4)
physicalRuntime_004abd08:
    FDIV st(0), ST(5)
physicalRuntime_004abd0a:
    FXCH ST(4)
physicalRuntime_004abd0c:
    FCHS
physicalRuntime_004abd0e:
    FMUL ST(3), ST(0)
physicalRuntime_004abd10:
    FXCH ST(4)
physicalRuntime_004abd12:
    FSTP dword ptr [EBP + -0x68]
physicalRuntime_004abd15:
    FXCH ST(1)
physicalRuntime_004abd17:
    FMUL ST(5), ST(0)
physicalRuntime_004abd19:
    FXCH ST(5)
physicalRuntime_004abd1b:
    FADDP ST(2), ST(0)
physicalRuntime_004abd1d:
    FXCH ST(1)
physicalRuntime_004abd1f:
    FDIV st(0), ST(3)
physicalRuntime_004abd21:
    FSTP dword ptr [EBP + -0x6c]
physicalRuntime_004abd24:
    FLD dword ptr [EBP - 0x190]
physicalRuntime_004abd2a:
    FMUL st(0), ST(1)
physicalRuntime_004abd2c:
    FLD dword ptr [EBP + -0x40]
physicalRuntime_004abd2f:
    FSUBRP ST(1), ST(0)
physicalRuntime_004abd31:
    FDIV st(0), ST(3)
physicalRuntime_004abd33:
    FXCH ST(2)
physicalRuntime_004abd35:
    FMUL dword ptr [EBP - 0x184]
physicalRuntime_004abd3b:
    FLD dword ptr [EBP - 0x19c]
physicalRuntime_004abd41:
    FMUL ST(2), ST(0)
physicalRuntime_004abd43:
    FXCH ST(2)
physicalRuntime_004abd45:
    FADDP ST(1), ST(0)
physicalRuntime_004abd47:
    FDIV st(0), ST(3)
physicalRuntime_004abd49:
    FSTP dword ptr [EBP + -0x70]
physicalRuntime_004abd4c:
    FMULP ST(3), ST(0)
physicalRuntime_004abd4e:
    FLD dword ptr [EBP + -0x2c]
physicalRuntime_004abd51:
    FSUBRP ST(3), ST(0)
physicalRuntime_004abd53:
    FXCH ST(1)
physicalRuntime_004abd55:
    FDIVP ST(2), ST(0)
physicalRuntime_004abd57:
    FXCH ST(1)
physicalRuntime_004abd59:
    FSTP dword ptr [EBP + -0x2c]
physicalRuntime_004abd5c:
    FLD dword ptr [EDX + 0x30]
physicalRuntime_004abd5f:
    FST dword ptr [EBP + -0x74]
physicalRuntime_004abd62:
    MOV dword ptr [EBP - 0x3a0],EAX
physicalRuntime_004abd68:
    MOV EAX,dword ptr [EDX + 0x34]
physicalRuntime_004abd6b:
    FLD dword ptr [EDX + 0x34]
physicalRuntime_004abd6e:
    FST dword ptr [EBP + -0x78]
physicalRuntime_004abd71:
    MOV dword ptr [EBP - 0x39c],EAX
physicalRuntime_004abd77:
    MOV EAX,dword ptr [EDX + 0x38]
physicalRuntime_004abd7a:
    FLD dword ptr [EDX + 0x38]
physicalRuntime_004abd7d:
    FST dword ptr [EBP + -0x54]
physicalRuntime_004abd80:
    MOV dword ptr [EBP - 0x398],EAX
physicalRuntime_004abd86:
    MOV EAX,dword ptr [EDX + 0x3c]
physicalRuntime_004abd89:
    FLD dword ptr [EDX + 0x3c]
physicalRuntime_004abd8c:
    FXCH ST(1)
physicalRuntime_004abd8e:
    FMUL st(0), ST(4)
physicalRuntime_004abd90:
    MOV dword ptr [EBP - 0x394],EAX
physicalRuntime_004abd96:
    MOV EAX,dword ptr [EDX + 0x40]
physicalRuntime_004abd99:
    FLD dword ptr [EDX + 0x40]
physicalRuntime_004abd9c:
    MOV dword ptr [EBP - 0x390],EAX
physicalRuntime_004abda2:
    MOV EAX,dword ptr [EDX + 0x44]
physicalRuntime_004abda5:
    FLD dword ptr [EDX + 0x44]
physicalRuntime_004abda8:
    MOV dword ptr [EBP - 0x38c],EAX
physicalRuntime_004abdae:
    MOV EAX,dword ptr [EDX + 0x48]
physicalRuntime_004abdb1:
    FLD dword ptr [EDX + 0x48]
physicalRuntime_004abdb4:
    FSTP dword ptr [EBP + -0x7c]
physicalRuntime_004abdb7:
    MOV dword ptr [EBP - 0x388],EAX
physicalRuntime_004abdbd:
    MOV EAX,dword ptr [EDX + 0x4c]
physicalRuntime_004abdc0:
    FLD dword ptr [EDX + 0x4c]
physicalRuntime_004abdc3:
    FSTP dword ptr [EBP + -0x80]
physicalRuntime_004abdc6:
    MOV dword ptr [EBP - 0x384],EAX
physicalRuntime_004abdcc:
    MOV EAX,dword ptr [EDX + 0x50]
physicalRuntime_004abdcf:
    FLD dword ptr [EDX + 0x50]
physicalRuntime_004abdd2:
    FSTP dword ptr [EBP + -0x4c]
physicalRuntime_004abdd5:
    MOV dword ptr [EBP - 0x380],EAX
physicalRuntime_004abddb:
    MOV EAX,dword ptr [EDX + 0x54]
physicalRuntime_004abdde:
    MOV dword ptr [EBP - 0x37c],EAX
physicalRuntime_004abde4:
    MOV EAX,dword ptr [EDX + 0x58]
physicalRuntime_004abde7:
    MOV dword ptr [EBP - 0x378],EAX
physicalRuntime_004abded:
    MOV EAX,dword ptr [EDX + 0x5c]
physicalRuntime_004abdf0:
    MOV dword ptr [EBP - 0x374],EAX
physicalRuntime_004abdf6:
    MOV dword ptr [EBP - 0x364],ESI
physicalRuntime_004abdfc:
    MOV dword ptr [EBP - 0x360],ESI
physicalRuntime_004abe02:
    MOV dword ptr [EBP - 0x35c],ESI
physicalRuntime_004abe08:
    FLD dword ptr [EBP - 0x364]
physicalRuntime_004abe0e:
    FSTP dword ptr [EBP + -0x48]
physicalRuntime_004abe11:
    FLD dword ptr [EBP - 0x360]
physicalRuntime_004abe17:
    FSTP dword ptr [EBP + -0x5c]
physicalRuntime_004abe1a:
    FLD dword ptr [EBP - 0x35c]
physicalRuntime_004abe20:
    FSTP dword ptr [EBP + -0x34]
physicalRuntime_004abe23:
    MOV dword ptr [EBP - 0x370],ESI
physicalRuntime_004abe29:
    MOV dword ptr [EBP - 0x36c],ESI
physicalRuntime_004abe2f:
    MOV dword ptr [EBP - 0x368],ESI
physicalRuntime_004abe35:
    FLD dword ptr [EBP + -0x64]
physicalRuntime_004abe38:
    FMUL ST(5), ST(0)
physicalRuntime_004abe3a:
    FXCH ST(5)
physicalRuntime_004abe3c:
    FADDP ST(3), ST(0)
physicalRuntime_004abe3e:
    FLD dword ptr [EBP + -0x44]
physicalRuntime_004abe41:
    FMUL ST(6), ST(0)
physicalRuntime_004abe43:
    FXCH ST(6)
physicalRuntime_004abe45:
    FADDP ST(3), ST(0)
physicalRuntime_004abe47:
    FXCH ST(2)
physicalRuntime_004abe49:
    FST dword ptr [EBP - 0x98]
physicalRuntime_004abe4f:
    FLD ST(2)
physicalRuntime_004abe51:
    FMUL st(0), ST(7)
physicalRuntime_004abe53:
    FXCH ST(1)
physicalRuntime_004abe55:
    FSTP dword ptr [EBP - 0x418]
physicalRuntime_004abe5b:
    FLD ST(1)
physicalRuntime_004abe5d:
    FMUL st(0), ST(5)
physicalRuntime_004abe5f:
    FADDP ST(1), ST(0)
physicalRuntime_004abe61:
    FLD ST(3)
physicalRuntime_004abe63:
    FMUL st(0), ST(6)
physicalRuntime_004abe65:
    FADDP ST(1), ST(0)
physicalRuntime_004abe67:
    MOV EAX,dword ptr [EBP - 0x418]
physicalRuntime_004abe6d:
    FST dword ptr [EBP - 0x94]
physicalRuntime_004abe73:
    FSTP dword ptr [EBP - 0x40c]
physicalRuntime_004abe79:
    FLD dword ptr [EBP + -0x4c]
physicalRuntime_004abe7c:
    FMUL st(0), ST(6)
physicalRuntime_004abe7e:
    FLD dword ptr [EBP + -0x80]
physicalRuntime_004abe81:
    FMUL st(0), ST(5)
physicalRuntime_004abe83:
    FADDP ST(1), ST(0)
physicalRuntime_004abe85:
    FLD dword ptr [EBP + -0x7c]
physicalRuntime_004abe88:
    FMUL st(0), ST(6)
physicalRuntime_004abe8a:
    FADDP ST(1), ST(0)
physicalRuntime_004abe8c:
    FST dword ptr [EBP - 0x90]
physicalRuntime_004abe92:
    FSTP dword ptr [EBP - 0x400]
physicalRuntime_004abe98:
    FXCH ST(5)
physicalRuntime_004abe9a:
    FMUL dword ptr [EBP - 0x368]
physicalRuntime_004abea0:
    FLD dword ptr [EBP + -0x48]
physicalRuntime_004abea3:
    FADDP ST(1), ST(0)
physicalRuntime_004abea5:
    FXCH ST(3)
physicalRuntime_004abea7:
    FMUL dword ptr [EBP - 0x36c]
physicalRuntime_004abead:
    FADDP ST(3), ST(0)
physicalRuntime_004abeaf:
    FXCH ST(3)
physicalRuntime_004abeb1:
    FMUL dword ptr [EBP - 0x370]
physicalRuntime_004abeb7:
    FADDP ST(2), ST(0)
physicalRuntime_004abeb9:
    FXCH ST(1)
physicalRuntime_004abebb:
    FST dword ptr [EBP + -0x48]
physicalRuntime_004abebe:
    FSTP dword ptr [EBP - 0x3f4]
physicalRuntime_004abec4:
    FLD dword ptr [EBP + -0x54]
physicalRuntime_004abec7:
    FLD dword ptr [EBP + -0x70]
physicalRuntime_004abeca:
    FMUL ST(1), ST(0)
physicalRuntime_004abecc:
    FLD dword ptr [EBP + -0x78]
physicalRuntime_004abecf:
    FLD dword ptr [EBP + -0x68]
physicalRuntime_004abed2:
    FMUL ST(1), ST(0)
physicalRuntime_004abed4:
    FXCH ST(1)
physicalRuntime_004abed6:
    FADDP ST(3), ST(0)
physicalRuntime_004abed8:
    FLD dword ptr [EBP + -0x74]
physicalRuntime_004abedb:
    FLD dword ptr [EBP + -0x60]
physicalRuntime_004abede:
    FMUL ST(1), ST(0)
physicalRuntime_004abee0:
    FXCH ST(1)
physicalRuntime_004abee2:
    FADDP ST(4), ST(0)
physicalRuntime_004abee4:
    FLD ST(6)
physicalRuntime_004abee6:
    FXCH ST(4)
physicalRuntime_004abee8:
    FST dword ptr [EBP - 0x8c]
physicalRuntime_004abeee:
    FXCH ST(2)
physicalRuntime_004abef0:
    FMUL ST(4), ST(0)
physicalRuntime_004abef2:
    FXCH ST(2)
physicalRuntime_004abef4:
    FSTP dword ptr [EBP - 0x414]
physicalRuntime_004abefa:
    FLD ST(5)
physicalRuntime_004abefc:
    FMUL st(0), ST(3)
physicalRuntime_004abefe:
    FADDP ST(4), ST(0)
physicalRuntime_004abf00:
    FLD ST(4)
physicalRuntime_004abf02:
    FMUL st(0), ST(1)
physicalRuntime_004abf04:
    FADDP ST(4), ST(0)
physicalRuntime_004abf06:
    FXCH ST(3)
physicalRuntime_004abf08:
    FST dword ptr [EBP - 0x88]
physicalRuntime_004abf0e:
    FSTP dword ptr [EBP - 0x408]
physicalRuntime_004abf14:
    FLD dword ptr [EBP + -0x4c]
physicalRuntime_004abf17:
    FMUL st(0), ST(2)
physicalRuntime_004abf19:
    FLD dword ptr [EBP + -0x80]
physicalRuntime_004abf1c:
    FMUL st(0), ST(2)
physicalRuntime_004abf1e:
    FADDP ST(1), ST(0)
physicalRuntime_004abf20:
    FLD dword ptr [EBP + -0x7c]
physicalRuntime_004abf23:
    FMUL st(0), ST(4)
physicalRuntime_004abf25:
    FADDP ST(1), ST(0)
physicalRuntime_004abf27:
    FST dword ptr [EBP - 0x84]
physicalRuntime_004abf2d:
    FSTP dword ptr [EBP - 0x3fc]
physicalRuntime_004abf33:
    FXCH ST(1)
physicalRuntime_004abf35:
    FMUL dword ptr [EBP - 0x368]
physicalRuntime_004abf3b:
    FLD dword ptr [EBP + -0x5c]
physicalRuntime_004abf3e:
    FADDP ST(1), ST(0)
physicalRuntime_004abf40:
    FXCH ST(1)
physicalRuntime_004abf42:
    FMUL dword ptr [EBP - 0x36c]
physicalRuntime_004abf48:
    FADDP ST(1), ST(0)
physicalRuntime_004abf4a:
    FXCH ST(1)
physicalRuntime_004abf4c:
    FMUL dword ptr [EBP - 0x370]
physicalRuntime_004abf52:
    FADDP ST(1), ST(0)
physicalRuntime_004abf54:
    FST dword ptr [EBP + -0x5c]
physicalRuntime_004abf57:
    FSTP dword ptr [EBP - 0x3f0]
physicalRuntime_004abf5d:
    FLD dword ptr [EBP + -0x54]
physicalRuntime_004abf60:
    FLD dword ptr [EBP + -0x2c]
physicalRuntime_004abf63:
    FMUL ST(1), ST(0)
physicalRuntime_004abf65:
    FMUL ST(3), ST(0)
physicalRuntime_004abf67:
    FLD dword ptr [EBP + -0x78]
physicalRuntime_004abf6a:
    FLD dword ptr [EBP + -0x6c]
physicalRuntime_004abf6d:
    FMUL ST(1), ST(0)
physicalRuntime_004abf6f:
    FXCH ST(1)
physicalRuntime_004abf71:
    FADDP ST(3), ST(0)
physicalRuntime_004abf73:
    FMUL ST(5), ST(0)
physicalRuntime_004abf75:
    FLD dword ptr [EBP + -0x74]
physicalRuntime_004abf78:
    FXCH ST(6)
physicalRuntime_004abf7a:
    FADDP ST(5), ST(0)
physicalRuntime_004abf7c:
    FLD dword ptr [EBP + -0x38]
physicalRuntime_004abf7f:
    FMUL ST(6), ST(0)
physicalRuntime_004abf81:
    FXCH ST(6)
physicalRuntime_004abf83:
    FADDP ST(3), ST(0)
physicalRuntime_004abf85:
    FXCH ST(2)
physicalRuntime_004abf87:
    FST dword ptr [EBP + -0x54]
physicalRuntime_004abf8a:
    FXCH ST(3)
physicalRuntime_004abf8c:
    FMUL st(0), ST(5)
physicalRuntime_004abf8e:
    FADDP ST(4), ST(0)
physicalRuntime_004abf90:
    FXCH ST(2)
physicalRuntime_004abf92:
    FST dword ptr [EBP - 0x410]
physicalRuntime_004abf98:
    FXCH ST(3)
physicalRuntime_004abf9a:
    FST dword ptr [EBP + -0x50]
physicalRuntime_004abf9d:
    FSTP dword ptr [EBP - 0x404]
physicalRuntime_004abfa3:
    FLD dword ptr [EBP + -0x4c]
physicalRuntime_004abfa6:
    FMUL st(0), ST(2)
physicalRuntime_004abfa8:
    FLD dword ptr [EBP + -0x80]
physicalRuntime_004abfab:
    FMUL st(0), ST(2)
physicalRuntime_004abfad:
    FADDP ST(1), ST(0)
physicalRuntime_004abfaf:
    FLD dword ptr [EBP + -0x7c]
physicalRuntime_004abfb2:
    FMUL st(0), ST(5)
physicalRuntime_004abfb4:
    FADDP ST(1), ST(0)
physicalRuntime_004abfb6:
    FST dword ptr [EBP + -0x4c]
physicalRuntime_004abfb9:
    FSTP dword ptr [EBP - 0x3f8]
physicalRuntime_004abfbf:
    FLD dword ptr [EBP - 0x368]
physicalRuntime_004abfc5:
    FMULP ST(2), ST(0)
physicalRuntime_004abfc7:
    FLD dword ptr [EBP + -0x34]
physicalRuntime_004abfca:
    FADDP ST(2), ST(0)
physicalRuntime_004abfcc:
    FLD dword ptr [EBP - 0x36c]
physicalRuntime_004abfd2:
    FMULP ST(1), ST(0)
physicalRuntime_004abfd4:
    FADDP ST(1), ST(0)
physicalRuntime_004abfd6:
    FLD dword ptr [EBP - 0x370]
physicalRuntime_004abfdc:
    FMULP ST(3), ST(0)
physicalRuntime_004abfde:
    FADDP ST(2), ST(0)
physicalRuntime_004abfe0:
    FXCH ST(1)
physicalRuntime_004abfe2:
    FST dword ptr [EBP + -0x34]
physicalRuntime_004abfe5:
    FSTP dword ptr [EBP - 0x3ec]
physicalRuntime_004abfeb:
    MOV dword ptr [EBP - 0x1e0],EAX
physicalRuntime_004abff1:
    MOV EAX,dword ptr [EBP - 0x414]
physicalRuntime_004abff7:
    MOV dword ptr [EBP - 0x1dc],EAX
physicalRuntime_004abffd:
    MOV EAX,dword ptr [EBP - 0x410]
physicalRuntime_004ac003:
    MOV dword ptr [EBP - 0x1d8],EAX
physicalRuntime_004ac009:
    MOV EAX,dword ptr [EBP - 0x40c]
physicalRuntime_004ac00f:
    MOV dword ptr [EBP - 0x1d4],EAX
physicalRuntime_004ac015:
    MOV EAX,dword ptr [EBP - 0x408]
physicalRuntime_004ac01b:
    MOV dword ptr [EBP - 0x1d0],EAX
physicalRuntime_004ac021:
    MOV EAX,dword ptr [EBP - 0x404]
physicalRuntime_004ac027:
    MOV dword ptr [EBP - 0x1cc],EAX
physicalRuntime_004ac02d:
    MOV EAX,dword ptr [EBP - 0x400]
physicalRuntime_004ac033:
    MOV dword ptr [EBP - 0x1c8],EAX
physicalRuntime_004ac039:
    MOV EAX,dword ptr [EBP - 0x3fc]
physicalRuntime_004ac03f:
    MOV dword ptr [EBP - 0x1c4],EAX
physicalRuntime_004ac045:
    MOV EAX,dword ptr [EBP - 0x3f8]
physicalRuntime_004ac04b:
    MOV dword ptr [EBP - 0x1c0],EAX
physicalRuntime_004ac051:
    MOV EAX,dword ptr [EBP - 0x3f4]
physicalRuntime_004ac057:
    MOV dword ptr [EBP - 0x1bc],EAX
physicalRuntime_004ac05d:
    MOV EAX,dword ptr [EBP - 0x3f0]
physicalRuntime_004ac063:
    MOV dword ptr [EBP - 0x1b8],EAX
physicalRuntime_004ac069:
    MOV EAX,dword ptr [EBP - 0x3ec]
physicalRuntime_004ac06f:
    MOV dword ptr [EBP - 0x1b4],EAX
physicalRuntime_004ac075:
    MOV dword ptr [EBP - 0x3dc],ECX
physicalRuntime_004ac07b:
    MOV dword ptr [EBP - 0x3d8],ECX
physicalRuntime_004ac081:
    MOV dword ptr [EBP - 0x3d4],ECX
physicalRuntime_004ac087:
    MOV dword ptr [EBP - 0xec],0x7f7fffff
physicalRuntime_004ac091:
    MOV dword ptr [EBP - 0xe8],0x7f7fffff
physicalRuntime_004ac09b:
    MOV dword ptr [EBP - 0xe4],0x7f7fffff
physicalRuntime_004ac0a5:
    MOV dword ptr [EBP - 0x3e8],EBX
physicalRuntime_004ac0ab:
    MOV dword ptr [EBP - 0x3e4],EBX
physicalRuntime_004ac0b1:
    MOV dword ptr [EBP - 0x3e0],EBX
physicalRuntime_004ac0b7:
    MOV dword ptr [EBP - 0xe0],0xff7fffff
physicalRuntime_004ac0c1:
    MOV dword ptr [EBP - 0xdc],0xff7fffff
physicalRuntime_004ac0cb:
    MOV dword ptr [EBP - 0xd8],0xff7fffff
physicalRuntime_004ac0d5:
    MOV dword ptr [EBP - 0x220],ESI
physicalRuntime_004ac0db:
    MOV dword ptr [EBP - 0x21c],ESI
physicalRuntime_004ac0e1:
    MOV dword ptr [EBP - 0x218],ESI
physicalRuntime_004ac0e7:
    FLD dword ptr [EBP - 0x134]
physicalRuntime_004ac0ed:
    FST dword ptr [EBP + -0x44]
physicalRuntime_004ac0f0:
    FLD dword ptr [EBP - 0x158]
physicalRuntime_004ac0f6:
    FST dword ptr [EBP + -0x6c]
physicalRuntime_004ac0f9:
    FLD dword ptr [EBP - 0x14c]
physicalRuntime_004ac0ff:
    FST dword ptr [EBP + -0x70]
physicalRuntime_004ac102:
    FLD dword ptr [EBP - 0x140]
physicalRuntime_004ac108:
    FST dword ptr [EBP + -0x60]
physicalRuntime_004ac10b:
    FLD dword ptr [EBP - 0x220]
physicalRuntime_004ac111:
    FMULP ST(3), ST(0)
physicalRuntime_004ac113:
    FXCH ST(3)
physicalRuntime_004ac115:
    FADDP ST(2), ST(0)
physicalRuntime_004ac117:
    FLD dword ptr [EBP - 0x21c]
physicalRuntime_004ac11d:
    FMULP ST(1), ST(0)
physicalRuntime_004ac11f:
    FADDP ST(1), ST(0)
physicalRuntime_004ac121:
    FLD dword ptr [EBP - 0x218]
physicalRuntime_004ac127:
    FMULP ST(2), ST(0)
physicalRuntime_004ac129:
    FADDP ST(1), ST(0)
physicalRuntime_004ac12b:
    FST dword ptr [EBP - 0x280]
physicalRuntime_004ac131:
    FLD dword ptr [EBP - 0x130]
physicalRuntime_004ac137:
    FST dword ptr [EBP + -0x40]
physicalRuntime_004ac13a:
    FLD dword ptr [EBP - 0x154]
physicalRuntime_004ac140:
    FST dword ptr [EBP + -0x74]
physicalRuntime_004ac143:
    FLD dword ptr [EBP - 0x148]
physicalRuntime_004ac149:
    FST dword ptr [EBP + -0x78]
physicalRuntime_004ac14c:
    FLD dword ptr [EBP - 0x13c]
physicalRuntime_004ac152:
    FST dword ptr [EBP + -0x64]
physicalRuntime_004ac155:
    FLD dword ptr [EBP - 0x220]
physicalRuntime_004ac15b:
    FMULP ST(3), ST(0)
physicalRuntime_004ac15d:
    FXCH ST(3)
physicalRuntime_004ac15f:
    FADDP ST(2), ST(0)
physicalRuntime_004ac161:
    FLD dword ptr [EBP - 0x21c]
physicalRuntime_004ac167:
    FMULP ST(1), ST(0)
physicalRuntime_004ac169:
    FADDP ST(1), ST(0)
physicalRuntime_004ac16b:
    FLD dword ptr [EBP - 0x218]
physicalRuntime_004ac171:
    FMULP ST(2), ST(0)
physicalRuntime_004ac173:
    FADDP ST(1), ST(0)
physicalRuntime_004ac175:
    FST dword ptr [EBP - 0x27c]
physicalRuntime_004ac17b:
    FLD dword ptr [EBP - 0x12c]
physicalRuntime_004ac181:
    FST dword ptr [EBP + -0x38]
physicalRuntime_004ac184:
    FLD dword ptr [EBP - 0x150]
physicalRuntime_004ac18a:
    FST dword ptr [EBP + -0x7c]
physicalRuntime_004ac18d:
    FLD dword ptr [EBP - 0x144]
physicalRuntime_004ac193:
    FST dword ptr [EBP + -0x80]
physicalRuntime_004ac196:
    FLD dword ptr [EBP - 0x138]
physicalRuntime_004ac19c:
    FST dword ptr [EBP + -0x68]
physicalRuntime_004ac19f:
    FLD dword ptr [EBP - 0x220]
physicalRuntime_004ac1a5:
    FMULP ST(3), ST(0)
physicalRuntime_004ac1a7:
    FXCH ST(3)
physicalRuntime_004ac1a9:
    FADDP ST(2), ST(0)
physicalRuntime_004ac1ab:
    FLD dword ptr [EBP - 0x21c]
physicalRuntime_004ac1b1:
    FMULP ST(1), ST(0)
physicalRuntime_004ac1b3:
    FADDP ST(1), ST(0)
physicalRuntime_004ac1b5:
    FLD dword ptr [EBP - 0x218]
physicalRuntime_004ac1bb:
    FMULP ST(2), ST(0)
physicalRuntime_004ac1bd:
    FADDP ST(1), ST(0)
physicalRuntime_004ac1bf:
    FST dword ptr [EBP - 0x278]
physicalRuntime_004ac1c5:
    FLD dword ptr [EBP - 0x98]
physicalRuntime_004ac1cb:
    FMUL st(0), ST(3)
physicalRuntime_004ac1cd:
    FADD dword ptr [EBP + -0x48]
physicalRuntime_004ac1d0:
    FLD dword ptr [EBP - 0x94]
physicalRuntime_004ac1d6:
    FMUL st(0), ST(3)
physicalRuntime_004ac1d8:
    FADDP ST(1), ST(0)
physicalRuntime_004ac1da:
    FLD dword ptr [EBP - 0x90]
physicalRuntime_004ac1e0:
    FMUL st(0), ST(2)
physicalRuntime_004ac1e2:
    FADDP ST(1), ST(0)
physicalRuntime_004ac1e4:
    FST dword ptr [EBP - 0x2e0]
physicalRuntime_004ac1ea:
    FLD dword ptr [EBP - 0x8c]
physicalRuntime_004ac1f0:
    FMUL st(0), ST(4)
physicalRuntime_004ac1f2:
    FXCH ST(5)
physicalRuntime_004ac1f4:
    FMULP ST(4), ST(0)
physicalRuntime_004ac1f6:
    FXCH ST(4)
physicalRuntime_004ac1f8:
    FADD dword ptr [EBP + -0x5c]
physicalRuntime_004ac1fb:
    FLD dword ptr [EBP - 0x88]
physicalRuntime_004ac201:
    FMUL st(0), ST(3)
physicalRuntime_004ac203:
    FADDP ST(1), ST(0)
physicalRuntime_004ac205:
    FLD dword ptr [EBP - 0x84]
physicalRuntime_004ac20b:
    FMUL st(0), ST(2)
physicalRuntime_004ac20d:
    FADDP ST(1), ST(0)
physicalRuntime_004ac20f:
    FSTP dword ptr [EBP - 0x2dc]
physicalRuntime_004ac215:
    FXCH ST(2)
physicalRuntime_004ac217:
    FADD dword ptr [EBP + -0x34]
physicalRuntime_004ac21a:
    FXCH ST(1)
physicalRuntime_004ac21c:
    FMUL dword ptr [EBP + -0x50]
physicalRuntime_004ac21f:
    FADDP ST(1), ST(0)
physicalRuntime_004ac221:
    FXCH ST(1)
physicalRuntime_004ac223:
    FMUL dword ptr [EBP + -0x4c]
physicalRuntime_004ac226:
    FADDP ST(1), ST(0)
physicalRuntime_004ac228:
    FSTP dword ptr [EBP - 0x2d8]
physicalRuntime_004ac22e:
    FLD dword ptr [EBP - 0xec]
physicalRuntime_004ac234:
    FCOM ST(1)
physicalRuntime_004ac236:
    FNSTSW AX
physicalRuntime_004ac238:
    SAHF
physicalRuntime_004ac239:
    FXCH ST(1)
physicalRuntime_004ac23b:
    JBE physicalRuntime_004ac23f
physicalRuntime_004ac23d:
    FST ST(1)
physicalRuntime_004ac23f:
    FXCH ST(1)
physicalRuntime_004ac241:
    FSTP dword ptr [EBP - 0xec]
physicalRuntime_004ac247:
    FLD dword ptr [EBP - 0xe0]
physicalRuntime_004ac24d:
    FCOM ST(1)
physicalRuntime_004ac24f:
    FNSTSW AX
physicalRuntime_004ac251:
    SAHF
physicalRuntime_004ac252:
    JC physicalRuntime_004ac256
physicalRuntime_004ac254:
    FST ST(1)
physicalRuntime_004ac256:
    FSTP ST(0)
physicalRuntime_004ac258:
    FLD dword ptr [EBP - 0x2dc]
physicalRuntime_004ac25e:
    FLD dword ptr [EBP - 0xe8]
physicalRuntime_004ac264:
    FCOM ST(1)
physicalRuntime_004ac266:
    FNSTSW AX
physicalRuntime_004ac268:
    SAHF
physicalRuntime_004ac269:
    FXCH ST(1)
physicalRuntime_004ac26b:
    JBE physicalRuntime_004ac26f
physicalRuntime_004ac26d:
    FST ST(1)
physicalRuntime_004ac26f:
    FXCH ST(1)
physicalRuntime_004ac271:
    FSTP dword ptr [EBP - 0xe8]
physicalRuntime_004ac277:
    FLD dword ptr [EBP - 0xdc]
physicalRuntime_004ac27d:
    FCOM ST(1)
physicalRuntime_004ac27f:
    FNSTSW AX
physicalRuntime_004ac281:
    SAHF
physicalRuntime_004ac282:
    JC physicalRuntime_004ac286
physicalRuntime_004ac284:
    FST ST(1)
physicalRuntime_004ac286:
    FSTP ST(0)
physicalRuntime_004ac288:
    MOV EDX,0x3f800000
physicalRuntime_004ac28d:
    FLD dword ptr [EBP - 0x2d8]
physicalRuntime_004ac293:
    FLD dword ptr [EBP - 0xe4]
physicalRuntime_004ac299:
    FCOM ST(1)
physicalRuntime_004ac29b:
    FNSTSW AX
physicalRuntime_004ac29d:
    SAHF
physicalRuntime_004ac29e:
    FXCH ST(1)
physicalRuntime_004ac2a0:
    JBE physicalRuntime_004ac2a4
physicalRuntime_004ac2a2:
    FST ST(1)
physicalRuntime_004ac2a4:
    FXCH ST(1)
physicalRuntime_004ac2a6:
    FSTP dword ptr [EBP - 0xe4]
physicalRuntime_004ac2ac:
    FLD dword ptr [EBP - 0xd8]
physicalRuntime_004ac2b2:
    FCOM ST(1)
physicalRuntime_004ac2b4:
    FNSTSW AX
physicalRuntime_004ac2b6:
    SAHF
physicalRuntime_004ac2b7:
    JC physicalRuntime_004ac2bb
physicalRuntime_004ac2b9:
    FST ST(1)
physicalRuntime_004ac2bb:
    FSTP ST(0)
physicalRuntime_004ac2bd:
    FSTP dword ptr [EBP + -0x2c]
physicalRuntime_004ac2c0:
    MOV dword ptr [EBP - 0x22c],ESI
physicalRuntime_004ac2c6:
    MOV dword ptr [EBP - 0x228],ESI
physicalRuntime_004ac2cc:
    MOV dword ptr [EBP - 0x224],EDX
physicalRuntime_004ac2d2:
    FLD dword ptr [EBP - 0x22c]
physicalRuntime_004ac2d8:
    FMUL dword ptr [EBP + -0x6c]
physicalRuntime_004ac2db:
    FADD dword ptr [EBP + -0x44]
physicalRuntime_004ac2de:
    FLD dword ptr [EBP - 0x228]
physicalRuntime_004ac2e4:
    FMUL dword ptr [EBP + -0x70]
physicalRuntime_004ac2e7:
    FADDP ST(1), ST(0)
physicalRuntime_004ac2e9:
    FLD dword ptr [EBP - 0x224]
physicalRuntime_004ac2ef:
    FMUL dword ptr [EBP + -0x60]
physicalRuntime_004ac2f2:
    FADDP ST(1), ST(0)
physicalRuntime_004ac2f4:
    FST dword ptr [EBP - 0x28c]
physicalRuntime_004ac2fa:
    FLD dword ptr [EBP - 0x22c]
physicalRuntime_004ac300:
    FMUL dword ptr [EBP + -0x74]
physicalRuntime_004ac303:
    FADD dword ptr [EBP + -0x40]
physicalRuntime_004ac306:
    FLD dword ptr [EBP - 0x228]
physicalRuntime_004ac30c:
    FMUL dword ptr [EBP + -0x78]
physicalRuntime_004ac30f:
    FADDP ST(1), ST(0)
physicalRuntime_004ac311:
    FLD dword ptr [EBP - 0x224]
physicalRuntime_004ac317:
    FMUL dword ptr [EBP + -0x64]
physicalRuntime_004ac31a:
    FADDP ST(1), ST(0)
physicalRuntime_004ac31c:
    FST dword ptr [EBP - 0x288]
physicalRuntime_004ac322:
    FLD dword ptr [EBP - 0x22c]
physicalRuntime_004ac328:
    FMUL dword ptr [EBP + -0x7c]
physicalRuntime_004ac32b:
    FADD dword ptr [EBP + -0x38]
physicalRuntime_004ac32e:
    FLD dword ptr [EBP - 0x228]
physicalRuntime_004ac334:
    FMUL dword ptr [EBP + -0x80]
physicalRuntime_004ac337:
    FADDP ST(1), ST(0)
physicalRuntime_004ac339:
    FLD dword ptr [EBP - 0x224]
physicalRuntime_004ac33f:
    FMUL dword ptr [EBP + -0x68]
physicalRuntime_004ac342:
    FADDP ST(1), ST(0)
physicalRuntime_004ac344:
    FST dword ptr [EBP - 0x284]
physicalRuntime_004ac34a:
    FLD dword ptr [EBP - 0x98]
physicalRuntime_004ac350:
    FMUL st(0), ST(3)
physicalRuntime_004ac352:
    FADD dword ptr [EBP + -0x48]
physicalRuntime_004ac355:
    FLD dword ptr [EBP - 0x94]
physicalRuntime_004ac35b:
    FMUL st(0), ST(3)
physicalRuntime_004ac35d:
    FADDP ST(1), ST(0)
physicalRuntime_004ac35f:
    FLD dword ptr [EBP - 0x90]
physicalRuntime_004ac365:
    FMUL st(0), ST(2)
physicalRuntime_004ac367:
    FADDP ST(1), ST(0)
physicalRuntime_004ac369:
    FST dword ptr [EBP - 0x2ec]
physicalRuntime_004ac36f:
    FLD dword ptr [EBP - 0x8c]
physicalRuntime_004ac375:
    FMUL st(0), ST(4)
physicalRuntime_004ac377:
    FADD dword ptr [EBP + -0x5c]
physicalRuntime_004ac37a:
    FLD dword ptr [EBP - 0x88]
physicalRuntime_004ac380:
    FMUL st(0), ST(4)
physicalRuntime_004ac382:
    FADDP ST(1), ST(0)
physicalRuntime_004ac384:
    FLD dword ptr [EBP - 0x84]
physicalRuntime_004ac38a:
    FMUL st(0), ST(3)
physicalRuntime_004ac38c:
    FADDP ST(1), ST(0)
physicalRuntime_004ac38e:
    FSTP dword ptr [EBP - 0x2e8]
physicalRuntime_004ac394:
    FXCH ST(3)
physicalRuntime_004ac396:
    FMUL dword ptr [EBP + -0x54]
physicalRuntime_004ac399:
    FADD dword ptr [EBP + -0x34]
physicalRuntime_004ac39c:
    FXCH ST(2)
physicalRuntime_004ac39e:
    FMUL dword ptr [EBP + -0x50]
physicalRuntime_004ac3a1:
    FADDP ST(2), ST(0)
physicalRuntime_004ac3a3:
    FMUL dword ptr [EBP + -0x4c]
physicalRuntime_004ac3a6:
    FADDP ST(1), ST(0)
physicalRuntime_004ac3a8:
    FSTP dword ptr [EBP - 0x2e4]
physicalRuntime_004ac3ae:
    FLD dword ptr [EBP - 0xec]
physicalRuntime_004ac3b4:
    FCOM ST(1)
physicalRuntime_004ac3b6:
    FNSTSW AX
physicalRuntime_004ac3b8:
    SAHF
physicalRuntime_004ac3b9:
    FXCH ST(1)
physicalRuntime_004ac3bb:
    JBE physicalRuntime_004ac3bf
physicalRuntime_004ac3bd:
    FST ST(1)
physicalRuntime_004ac3bf:
    FCOM ST(3)
physicalRuntime_004ac3c1:
    FNSTSW AX
physicalRuntime_004ac3c3:
    SAHF
physicalRuntime_004ac3c4:
    FXCH ST(1)
physicalRuntime_004ac3c6:
    FSTP dword ptr [EBP - 0xec]
physicalRuntime_004ac3cc:
    FXCH ST(2)
physicalRuntime_004ac3ce:
    JA physicalRuntime_004ac3d2
physicalRuntime_004ac3d0:
    FST ST(2)
physicalRuntime_004ac3d2:
    FSTP ST(0)
physicalRuntime_004ac3d4:
    FLD dword ptr [EBP - 0x2e8]
physicalRuntime_004ac3da:
    FLD dword ptr [EBP - 0xe8]
physicalRuntime_004ac3e0:
    FCOM ST(1)
physicalRuntime_004ac3e2:
    FNSTSW AX
physicalRuntime_004ac3e4:
    SAHF
physicalRuntime_004ac3e5:
    FXCH ST(1)
physicalRuntime_004ac3e7:
    JBE physicalRuntime_004ac3eb
physicalRuntime_004ac3e9:
    FST ST(1)
physicalRuntime_004ac3eb:
    FXCH ST(1)
physicalRuntime_004ac3ed:
    FSTP dword ptr [EBP - 0xe8]
physicalRuntime_004ac3f3:
    FLD dword ptr [EBP + -0x2c]
physicalRuntime_004ac3f6:
    FXCH ST(1)
physicalRuntime_004ac3f8:
    FCOM ST(2)
physicalRuntime_004ac3fa:
    FNSTSW AX
physicalRuntime_004ac3fc:
    SAHF
physicalRuntime_004ac3fd:
    FXCH ST(2)
physicalRuntime_004ac3ff:
    JA physicalRuntime_004ac403
physicalRuntime_004ac401:
    FST ST(2)
physicalRuntime_004ac403:
    FSTP ST(0)
physicalRuntime_004ac405:
    FLD dword ptr [EBP - 0x2e4]
physicalRuntime_004ac40b:
    FLD dword ptr [EBP - 0xe4]
physicalRuntime_004ac411:
    FCOM ST(1)
physicalRuntime_004ac413:
    FNSTSW AX
physicalRuntime_004ac415:
    SAHF
physicalRuntime_004ac416:
    FXCH ST(1)
physicalRuntime_004ac418:
    JBE physicalRuntime_004ac41c
physicalRuntime_004ac41a:
    FST ST(1)
physicalRuntime_004ac41c:
    FCOM ST(2)
physicalRuntime_004ac41e:
    FNSTSW AX
physicalRuntime_004ac420:
    SAHF
physicalRuntime_004ac421:
    FXCH ST(1)
physicalRuntime_004ac423:
    FSTP dword ptr [EBP - 0xe4]
physicalRuntime_004ac429:
    FXCH ST(1)
physicalRuntime_004ac42b:
    JA physicalRuntime_004ac42f
physicalRuntime_004ac42d:
    FST ST(1)
physicalRuntime_004ac42f:
    FSTP ST(0)
physicalRuntime_004ac431:
    FSTP dword ptr [EBP + -0x18]
physicalRuntime_004ac434:
    MOV dword ptr [EBP - 0x238],ESI
physicalRuntime_004ac43a:
    MOV dword ptr [EBP - 0x234],EDX
physicalRuntime_004ac440:
    MOV dword ptr [EBP - 0x230],ESI
physicalRuntime_004ac446:
    FLD dword ptr [EBP - 0x238]
physicalRuntime_004ac44c:
    FMUL dword ptr [EBP + -0x6c]
physicalRuntime_004ac44f:
    FADD dword ptr [EBP + -0x44]
physicalRuntime_004ac452:
    FLD dword ptr [EBP - 0x234]
physicalRuntime_004ac458:
    FMUL dword ptr [EBP + -0x70]
physicalRuntime_004ac45b:
    FADDP ST(1), ST(0)
physicalRuntime_004ac45d:
    FLD dword ptr [EBP - 0x230]
physicalRuntime_004ac463:
    FMUL dword ptr [EBP + -0x60]
physicalRuntime_004ac466:
    FADDP ST(1), ST(0)
physicalRuntime_004ac468:
    FST dword ptr [EBP - 0x298]
physicalRuntime_004ac46e:
    FLD dword ptr [EBP - 0x238]
physicalRuntime_004ac474:
    FMUL dword ptr [EBP + -0x74]
physicalRuntime_004ac477:
    FADD dword ptr [EBP + -0x40]
physicalRuntime_004ac47a:
    FLD dword ptr [EBP - 0x234]
physicalRuntime_004ac480:
    FMUL dword ptr [EBP + -0x78]
physicalRuntime_004ac483:
    FADDP ST(1), ST(0)
physicalRuntime_004ac485:
    FLD dword ptr [EBP - 0x230]
physicalRuntime_004ac48b:
    FMUL dword ptr [EBP + -0x64]
physicalRuntime_004ac48e:
    FADDP ST(1), ST(0)
physicalRuntime_004ac490:
    FST dword ptr [EBP - 0x294]
physicalRuntime_004ac496:
    FLD dword ptr [EBP - 0x238]
physicalRuntime_004ac49c:
    FMUL dword ptr [EBP + -0x7c]
physicalRuntime_004ac49f:
    FADD dword ptr [EBP + -0x38]
physicalRuntime_004ac4a2:
    FLD dword ptr [EBP - 0x234]
physicalRuntime_004ac4a8:
    FMUL dword ptr [EBP + -0x80]
physicalRuntime_004ac4ab:
    FADDP ST(1), ST(0)
physicalRuntime_004ac4ad:
    FLD dword ptr [EBP - 0x230]
physicalRuntime_004ac4b3:
    FMUL dword ptr [EBP + -0x68]
physicalRuntime_004ac4b6:
    FADDP ST(1), ST(0)
physicalRuntime_004ac4b8:
    FST dword ptr [EBP - 0x290]
physicalRuntime_004ac4be:
    FLD dword ptr [EBP - 0x98]
physicalRuntime_004ac4c4:
    FMUL st(0), ST(3)
physicalRuntime_004ac4c6:
    FADD dword ptr [EBP + -0x48]
physicalRuntime_004ac4c9:
    FLD dword ptr [EBP - 0x94]
physicalRuntime_004ac4cf:
    FMUL st(0), ST(3)
physicalRuntime_004ac4d1:
    FADDP ST(1), ST(0)
physicalRuntime_004ac4d3:
    FLD dword ptr [EBP - 0x90]
physicalRuntime_004ac4d9:
    FMUL st(0), ST(2)
physicalRuntime_004ac4db:
    FADDP ST(1), ST(0)
physicalRuntime_004ac4dd:
    FST dword ptr [EBP - 0x2f8]
physicalRuntime_004ac4e3:
    FLD dword ptr [EBP - 0x8c]
physicalRuntime_004ac4e9:
    FMUL st(0), ST(4)
physicalRuntime_004ac4eb:
    FADD dword ptr [EBP + -0x5c]
physicalRuntime_004ac4ee:
    FLD dword ptr [EBP - 0x88]
physicalRuntime_004ac4f4:
    FMUL st(0), ST(4)
physicalRuntime_004ac4f6:
    FADDP ST(1), ST(0)
physicalRuntime_004ac4f8:
    FLD dword ptr [EBP - 0x84]
physicalRuntime_004ac4fe:
    FMUL st(0), ST(3)
physicalRuntime_004ac500:
    FADDP ST(1), ST(0)
physicalRuntime_004ac502:
    FSTP dword ptr [EBP - 0x2f4]
physicalRuntime_004ac508:
    FXCH ST(3)
physicalRuntime_004ac50a:
    FMUL dword ptr [EBP + -0x54]
physicalRuntime_004ac50d:
    FADD dword ptr [EBP + -0x34]
physicalRuntime_004ac510:
    FXCH ST(2)
physicalRuntime_004ac512:
    FMUL dword ptr [EBP + -0x50]
physicalRuntime_004ac515:
    FADDP ST(2), ST(0)
physicalRuntime_004ac517:
    FMUL dword ptr [EBP + -0x4c]
physicalRuntime_004ac51a:
    FADDP ST(1), ST(0)
physicalRuntime_004ac51c:
    FSTP dword ptr [EBP - 0x2f0]
physicalRuntime_004ac522:
    FLD dword ptr [EBP - 0xec]
physicalRuntime_004ac528:
    FCOM ST(1)
physicalRuntime_004ac52a:
    FNSTSW AX
physicalRuntime_004ac52c:
    SAHF
physicalRuntime_004ac52d:
    FXCH ST(1)
physicalRuntime_004ac52f:
    JBE physicalRuntime_004ac533
physicalRuntime_004ac531:
    FST ST(1)
physicalRuntime_004ac533:
    FCOM ST(3)
physicalRuntime_004ac535:
    FNSTSW AX
physicalRuntime_004ac537:
    SAHF
physicalRuntime_004ac538:
    FXCH ST(1)
physicalRuntime_004ac53a:
    FSTP dword ptr [EBP - 0xec]
physicalRuntime_004ac540:
    FXCH ST(2)
physicalRuntime_004ac542:
    JA physicalRuntime_004ac546
physicalRuntime_004ac544:
    FST ST(2)
physicalRuntime_004ac546:
    FSTP ST(0)
physicalRuntime_004ac548:
    FXCH ST(1)
physicalRuntime_004ac54a:
    FSTP dword ptr [EBP + -0x2c]
physicalRuntime_004ac54d:
    FLD dword ptr [EBP - 0x2f4]
physicalRuntime_004ac553:
    FLD dword ptr [EBP - 0xe8]
physicalRuntime_004ac559:
    FCOM ST(1)
physicalRuntime_004ac55b:
    FNSTSW AX
physicalRuntime_004ac55d:
    SAHF
physicalRuntime_004ac55e:
    FXCH ST(1)
physicalRuntime_004ac560:
    JBE physicalRuntime_004ac564
physicalRuntime_004ac562:
    FST ST(1)
physicalRuntime_004ac564:
    FXCH ST(1)
physicalRuntime_004ac566:
    FSTP dword ptr [EBP - 0xe8]
physicalRuntime_004ac56c:
    FLD dword ptr [EBP + -0x18]
physicalRuntime_004ac56f:
    FXCH ST(1)
physicalRuntime_004ac571:
    FCOM ST(2)
physicalRuntime_004ac573:
    FNSTSW AX
physicalRuntime_004ac575:
    SAHF
physicalRuntime_004ac576:
    FXCH ST(2)
physicalRuntime_004ac578:
    JA physicalRuntime_004ac57c
physicalRuntime_004ac57a:
    FST ST(2)
physicalRuntime_004ac57c:
    FSTP ST(0)
physicalRuntime_004ac57e:
    FLD dword ptr [EBP - 0x2f0]
physicalRuntime_004ac584:
    FLD dword ptr [EBP - 0xe4]
physicalRuntime_004ac58a:
    FCOM ST(1)
physicalRuntime_004ac58c:
    FNSTSW AX
physicalRuntime_004ac58e:
    SAHF
physicalRuntime_004ac58f:
    FXCH ST(1)
physicalRuntime_004ac591:
    JBE physicalRuntime_004ac595
physicalRuntime_004ac593:
    FST ST(1)
physicalRuntime_004ac595:
    FCOM ST(2)
physicalRuntime_004ac597:
    FNSTSW AX
physicalRuntime_004ac599:
    SAHF
physicalRuntime_004ac59a:
    FXCH ST(1)
physicalRuntime_004ac59c:
    FSTP dword ptr [EBP - 0xe4]
physicalRuntime_004ac5a2:
    FXCH ST(1)
physicalRuntime_004ac5a4:
    JA physicalRuntime_004ac5a8
physicalRuntime_004ac5a6:
    FST ST(1)
physicalRuntime_004ac5a8:
    FSTP ST(0)
physicalRuntime_004ac5aa:
    MOV dword ptr [EBP - 0x244],ESI
physicalRuntime_004ac5b0:
    MOV dword ptr [EBP - 0x240],EDX
physicalRuntime_004ac5b6:
    MOV dword ptr [EBP - 0x23c],EDX
physicalRuntime_004ac5bc:
    FLD dword ptr [EBP - 0x244]
physicalRuntime_004ac5c2:
    FMUL dword ptr [EBP + -0x6c]
physicalRuntime_004ac5c5:
    FADD dword ptr [EBP + -0x44]
physicalRuntime_004ac5c8:
    FLD dword ptr [EBP - 0x240]
physicalRuntime_004ac5ce:
    FMUL dword ptr [EBP + -0x70]
physicalRuntime_004ac5d1:
    FADDP ST(1), ST(0)
physicalRuntime_004ac5d3:
    FLD dword ptr [EBP - 0x23c]
physicalRuntime_004ac5d9:
    FMUL dword ptr [EBP + -0x60]
physicalRuntime_004ac5dc:
    FADDP ST(1), ST(0)
physicalRuntime_004ac5de:
    FST dword ptr [EBP - 0x2a4]
physicalRuntime_004ac5e4:
    FLD dword ptr [EBP - 0x244]
physicalRuntime_004ac5ea:
    FMUL dword ptr [EBP + -0x74]
physicalRuntime_004ac5ed:
    FADD dword ptr [EBP + -0x40]
physicalRuntime_004ac5f0:
    FLD dword ptr [EBP - 0x240]
physicalRuntime_004ac5f6:
    FMUL dword ptr [EBP + -0x78]
physicalRuntime_004ac5f9:
    FADDP ST(1), ST(0)
physicalRuntime_004ac5fb:
    FLD dword ptr [EBP - 0x23c]
physicalRuntime_004ac601:
    FMUL dword ptr [EBP + -0x64]
physicalRuntime_004ac604:
    FADDP ST(1), ST(0)
physicalRuntime_004ac606:
    FST dword ptr [EBP - 0x2a0]
physicalRuntime_004ac60c:
    FLD dword ptr [EBP - 0x244]
physicalRuntime_004ac612:
    FMUL dword ptr [EBP + -0x7c]
physicalRuntime_004ac615:
    FADD dword ptr [EBP + -0x38]
physicalRuntime_004ac618:
    FLD dword ptr [EBP - 0x240]
physicalRuntime_004ac61e:
    FMUL dword ptr [EBP + -0x80]
physicalRuntime_004ac621:
    FADDP ST(1), ST(0)
physicalRuntime_004ac623:
    FLD dword ptr [EBP - 0x23c]
physicalRuntime_004ac629:
    FMUL dword ptr [EBP + -0x68]
physicalRuntime_004ac62c:
    FADDP ST(1), ST(0)
physicalRuntime_004ac62e:
    FST dword ptr [EBP - 0x29c]
physicalRuntime_004ac634:
    FLD dword ptr [EBP - 0x98]
physicalRuntime_004ac63a:
    FMUL st(0), ST(3)
physicalRuntime_004ac63c:
    FADD dword ptr [EBP + -0x48]
physicalRuntime_004ac63f:
    FLD dword ptr [EBP - 0x94]
physicalRuntime_004ac645:
    FMUL st(0), ST(3)
physicalRuntime_004ac647:
    FADDP ST(1), ST(0)
physicalRuntime_004ac649:
    FLD dword ptr [EBP - 0x90]
physicalRuntime_004ac64f:
    FMUL st(0), ST(2)
physicalRuntime_004ac651:
    FADDP ST(1), ST(0)
physicalRuntime_004ac653:
    FST dword ptr [EBP - 0x304]
physicalRuntime_004ac659:
    FLD dword ptr [EBP - 0x8c]
physicalRuntime_004ac65f:
    FMUL st(0), ST(4)
physicalRuntime_004ac661:
    FADD dword ptr [EBP + -0x5c]
physicalRuntime_004ac664:
    FLD dword ptr [EBP - 0x88]
physicalRuntime_004ac66a:
    FMUL st(0), ST(4)
physicalRuntime_004ac66c:
    FADDP ST(1), ST(0)
physicalRuntime_004ac66e:
    FLD dword ptr [EBP - 0x84]
physicalRuntime_004ac674:
    FMUL st(0), ST(3)
physicalRuntime_004ac676:
    FADDP ST(1), ST(0)
physicalRuntime_004ac678:
    FSTP dword ptr [EBP - 0x300]
physicalRuntime_004ac67e:
    FXCH ST(3)
physicalRuntime_004ac680:
    FMUL dword ptr [EBP + -0x54]
physicalRuntime_004ac683:
    FADD dword ptr [EBP + -0x34]
physicalRuntime_004ac686:
    FXCH ST(2)
physicalRuntime_004ac688:
    FMUL dword ptr [EBP + -0x50]
physicalRuntime_004ac68b:
    FADDP ST(2), ST(0)
physicalRuntime_004ac68d:
    FMUL dword ptr [EBP + -0x4c]
physicalRuntime_004ac690:
    FADDP ST(1), ST(0)
physicalRuntime_004ac692:
    FSTP dword ptr [EBP - 0x2fc]
physicalRuntime_004ac698:
    FLD dword ptr [EBP - 0xec]
physicalRuntime_004ac69e:
    FCOM ST(1)
physicalRuntime_004ac6a0:
    FNSTSW AX
physicalRuntime_004ac6a2:
    SAHF
physicalRuntime_004ac6a3:
    FXCH ST(1)
physicalRuntime_004ac6a5:
    JBE physicalRuntime_004ac6a9
physicalRuntime_004ac6a7:
    FST ST(1)
physicalRuntime_004ac6a9:
    FXCH ST(1)
physicalRuntime_004ac6ab:
    FSTP dword ptr [EBP - 0xec]
physicalRuntime_004ac6b1:
    FLD dword ptr [EBP + -0x2c]
physicalRuntime_004ac6b4:
    FCOM ST(1)
physicalRuntime_004ac6b6:
    FNSTSW AX
physicalRuntime_004ac6b8:
    SAHF
physicalRuntime_004ac6b9:
    JC physicalRuntime_004ac6bd
physicalRuntime_004ac6bb:
    FST ST(1)
physicalRuntime_004ac6bd:
    FSTP ST(0)
physicalRuntime_004ac6bf:
    FLD dword ptr [EBP - 0x300]
physicalRuntime_004ac6c5:
    FLD dword ptr [EBP - 0xe8]
physicalRuntime_004ac6cb:
    FCOM ST(1)
physicalRuntime_004ac6cd:
    FNSTSW AX
physicalRuntime_004ac6cf:
    SAHF
physicalRuntime_004ac6d0:
    FXCH ST(1)
physicalRuntime_004ac6d2:
    JBE physicalRuntime_004ac6d6
physicalRuntime_004ac6d4:
    FST ST(1)
physicalRuntime_004ac6d6:
    FXCH ST(1)
physicalRuntime_004ac6d8:
    FSTP dword ptr [EBP - 0xe8]
physicalRuntime_004ac6de:
    FCOM ST(3)
physicalRuntime_004ac6e0:
    FNSTSW AX
physicalRuntime_004ac6e2:
    SAHF
physicalRuntime_004ac6e3:
    FXCH ST(3)
physicalRuntime_004ac6e5:
    JA physicalRuntime_004ac6e9
physicalRuntime_004ac6e7:
    FST ST(3)
physicalRuntime_004ac6e9:
    FSTP ST(0)
physicalRuntime_004ac6eb:
    FLD dword ptr [EBP - 0x2fc]
physicalRuntime_004ac6f1:
    FLD dword ptr [EBP - 0xe4]
physicalRuntime_004ac6f7:
    FCOM ST(1)
physicalRuntime_004ac6f9:
    FNSTSW AX
physicalRuntime_004ac6fb:
    SAHF
physicalRuntime_004ac6fc:
    FXCH ST(1)
physicalRuntime_004ac6fe:
    JBE physicalRuntime_004ac702
physicalRuntime_004ac700:
    FST ST(1)
physicalRuntime_004ac702:
    FCOM ST(3)
physicalRuntime_004ac704:
    FNSTSW AX
physicalRuntime_004ac706:
    SAHF
physicalRuntime_004ac707:
    FXCH ST(1)
physicalRuntime_004ac709:
    FSTP dword ptr [EBP - 0xe4]
physicalRuntime_004ac70f:
    FXCH ST(2)
physicalRuntime_004ac711:
    JA physicalRuntime_004ac715
physicalRuntime_004ac713:
    FST ST(2)
physicalRuntime_004ac715:
    FSTP ST(0)
physicalRuntime_004ac717:
    FXCH ST(1)
physicalRuntime_004ac719:
    FSTP dword ptr [EBP + -0x18]
physicalRuntime_004ac71c:
    MOV dword ptr [EBP - 0x250],EDX
physicalRuntime_004ac722:
    MOV dword ptr [EBP - 0x24c],ESI
physicalRuntime_004ac728:
    MOV dword ptr [EBP - 0x248],ESI
physicalRuntime_004ac72e:
    FLD dword ptr [EBP - 0x250]
physicalRuntime_004ac734:
    FMUL dword ptr [EBP + -0x6c]
physicalRuntime_004ac737:
    FADD dword ptr [EBP + -0x44]
physicalRuntime_004ac73a:
    FLD dword ptr [EBP - 0x24c]
physicalRuntime_004ac740:
    FMUL dword ptr [EBP + -0x70]
physicalRuntime_004ac743:
    FADDP ST(1), ST(0)
physicalRuntime_004ac745:
    FLD dword ptr [EBP - 0x248]
physicalRuntime_004ac74b:
    FMUL dword ptr [EBP + -0x60]
physicalRuntime_004ac74e:
    FADDP ST(1), ST(0)
physicalRuntime_004ac750:
    FST dword ptr [EBP - 0x2b0]
physicalRuntime_004ac756:
    FLD dword ptr [EBP - 0x250]
physicalRuntime_004ac75c:
    FMUL dword ptr [EBP + -0x74]
physicalRuntime_004ac75f:
    FADD dword ptr [EBP + -0x40]
physicalRuntime_004ac762:
    FLD dword ptr [EBP - 0x24c]
physicalRuntime_004ac768:
    FMUL dword ptr [EBP + -0x78]
physicalRuntime_004ac76b:
    FADDP ST(1), ST(0)
physicalRuntime_004ac76d:
    FLD dword ptr [EBP - 0x248]
physicalRuntime_004ac773:
    FMUL dword ptr [EBP + -0x64]
physicalRuntime_004ac776:
    FADDP ST(1), ST(0)
physicalRuntime_004ac778:
    FST dword ptr [EBP - 0x2ac]
physicalRuntime_004ac77e:
    FLD dword ptr [EBP - 0x250]
physicalRuntime_004ac784:
    FMUL dword ptr [EBP + -0x7c]
physicalRuntime_004ac787:
    FADD dword ptr [EBP + -0x38]
physicalRuntime_004ac78a:
    FLD dword ptr [EBP - 0x24c]
physicalRuntime_004ac790:
    FMUL dword ptr [EBP + -0x80]
physicalRuntime_004ac793:
    FADDP ST(1), ST(0)
physicalRuntime_004ac795:
    FLD dword ptr [EBP - 0x248]
physicalRuntime_004ac79b:
    FMUL dword ptr [EBP + -0x68]
physicalRuntime_004ac79e:
    FADDP ST(1), ST(0)
physicalRuntime_004ac7a0:
    FST dword ptr [EBP - 0x2a8]
physicalRuntime_004ac7a6:
    FLD dword ptr [EBP - 0x98]
physicalRuntime_004ac7ac:
    FMUL st(0), ST(3)
physicalRuntime_004ac7ae:
    FADD dword ptr [EBP + -0x48]
physicalRuntime_004ac7b1:
    FLD dword ptr [EBP - 0x94]
physicalRuntime_004ac7b7:
    FMUL st(0), ST(3)
physicalRuntime_004ac7b9:
    FADDP ST(1), ST(0)
physicalRuntime_004ac7bb:
    FLD dword ptr [EBP - 0x90]
physicalRuntime_004ac7c1:
    FMUL st(0), ST(2)
physicalRuntime_004ac7c3:
    FADDP ST(1), ST(0)
physicalRuntime_004ac7c5:
    FST dword ptr [EBP - 0x310]
physicalRuntime_004ac7cb:
    FLD dword ptr [EBP - 0x8c]
physicalRuntime_004ac7d1:
    FMUL st(0), ST(4)
physicalRuntime_004ac7d3:
    FADD dword ptr [EBP + -0x5c]
physicalRuntime_004ac7d6:
    FLD dword ptr [EBP - 0x88]
physicalRuntime_004ac7dc:
    FMUL st(0), ST(4)
physicalRuntime_004ac7de:
    FADDP ST(1), ST(0)
physicalRuntime_004ac7e0:
    FLD dword ptr [EBP - 0x84]
physicalRuntime_004ac7e6:
    FMUL st(0), ST(3)
physicalRuntime_004ac7e8:
    FADDP ST(1), ST(0)
physicalRuntime_004ac7ea:
    FSTP dword ptr [EBP - 0x30c]
physicalRuntime_004ac7f0:
    FXCH ST(3)
physicalRuntime_004ac7f2:
    FMUL dword ptr [EBP + -0x54]
physicalRuntime_004ac7f5:
    FADD dword ptr [EBP + -0x34]
physicalRuntime_004ac7f8:
    FXCH ST(2)
physicalRuntime_004ac7fa:
    FMUL dword ptr [EBP + -0x50]
physicalRuntime_004ac7fd:
    FADDP ST(2), ST(0)
physicalRuntime_004ac7ff:
    FMUL dword ptr [EBP + -0x4c]
physicalRuntime_004ac802:
    FADDP ST(1), ST(0)
physicalRuntime_004ac804:
    FSTP dword ptr [EBP - 0x308]
physicalRuntime_004ac80a:
    FLD dword ptr [EBP - 0xec]
physicalRuntime_004ac810:
    FCOM ST(1)
physicalRuntime_004ac812:
    FNSTSW AX
physicalRuntime_004ac814:
    SAHF
physicalRuntime_004ac815:
    FXCH ST(1)
physicalRuntime_004ac817:
    JBE physicalRuntime_004ac81b
physicalRuntime_004ac819:
    FST ST(1)
physicalRuntime_004ac81b:
    FCOM ST(2)
physicalRuntime_004ac81d:
    FNSTSW AX
physicalRuntime_004ac81f:
    SAHF
physicalRuntime_004ac820:
    FXCH ST(1)
physicalRuntime_004ac822:
    FSTP dword ptr [EBP - 0xec]
physicalRuntime_004ac828:
    FXCH ST(1)
physicalRuntime_004ac82a:
    JA physicalRuntime_004ac82e
physicalRuntime_004ac82c:
    FST ST(1)
physicalRuntime_004ac82e:
    FSTP ST(0)
physicalRuntime_004ac830:
    FLD dword ptr [EBP - 0x30c]
physicalRuntime_004ac836:
    FLD dword ptr [EBP - 0xe8]
physicalRuntime_004ac83c:
    FCOM ST(1)
physicalRuntime_004ac83e:
    FNSTSW AX
physicalRuntime_004ac840:
    SAHF
physicalRuntime_004ac841:
    FXCH ST(1)
physicalRuntime_004ac843:
    JBE physicalRuntime_004ac847
physicalRuntime_004ac845:
    FST ST(1)
physicalRuntime_004ac847:
    FXCH ST(1)
physicalRuntime_004ac849:
    FSTP dword ptr [EBP - 0xe8]
physicalRuntime_004ac84f:
    FLD dword ptr [EBP + -0x18]
physicalRuntime_004ac852:
    FXCH ST(1)
physicalRuntime_004ac854:
    FCOM ST(3)
physicalRuntime_004ac856:
    FNSTSW AX
physicalRuntime_004ac858:
    SAHF
physicalRuntime_004ac859:
    FXCH ST(3)
physicalRuntime_004ac85b:
    JA physicalRuntime_004ac85f
physicalRuntime_004ac85d:
    FST ST(3)
physicalRuntime_004ac85f:
    FSTP ST(0)
physicalRuntime_004ac861:
    FLD dword ptr [EBP - 0x308]
physicalRuntime_004ac867:
    FLD dword ptr [EBP - 0xe4]
physicalRuntime_004ac86d:
    FCOM ST(1)
physicalRuntime_004ac86f:
    FNSTSW AX
physicalRuntime_004ac871:
    SAHF
physicalRuntime_004ac872:
    FXCH ST(1)
physicalRuntime_004ac874:
    JBE physicalRuntime_004ac878
physicalRuntime_004ac876:
    FST ST(1)
physicalRuntime_004ac878:
    FCOM ST(2)
physicalRuntime_004ac87a:
    FNSTSW AX
physicalRuntime_004ac87c:
    SAHF
physicalRuntime_004ac87d:
    FXCH ST(1)
physicalRuntime_004ac87f:
    FSTP dword ptr [EBP - 0xe4]
physicalRuntime_004ac885:
    FXCH ST(1)
physicalRuntime_004ac887:
    JA physicalRuntime_004ac88b
physicalRuntime_004ac889:
    FST ST(1)
physicalRuntime_004ac88b:
    FSTP ST(0)
physicalRuntime_004ac88d:
    FSTP dword ptr [EBP + -0x14]
physicalRuntime_004ac890:
    MOV dword ptr [EBP - 0x25c],EDX
physicalRuntime_004ac896:
    MOV dword ptr [EBP - 0x258],ESI
physicalRuntime_004ac89c:
    MOV dword ptr [EBP - 0x254],EDX
physicalRuntime_004ac8a2:
    FLD dword ptr [EBP - 0x25c]
physicalRuntime_004ac8a8:
    FMUL dword ptr [EBP + -0x6c]
physicalRuntime_004ac8ab:
    FADD dword ptr [EBP + -0x44]
physicalRuntime_004ac8ae:
    FLD dword ptr [EBP - 0x258]
physicalRuntime_004ac8b4:
    FMUL dword ptr [EBP + -0x70]
physicalRuntime_004ac8b7:
    FADDP ST(1), ST(0)
physicalRuntime_004ac8b9:
    FLD dword ptr [EBP - 0x254]
physicalRuntime_004ac8bf:
    FMUL dword ptr [EBP + -0x60]
physicalRuntime_004ac8c2:
    FADDP ST(1), ST(0)
physicalRuntime_004ac8c4:
    FST dword ptr [EBP - 0x2bc]
physicalRuntime_004ac8ca:
    FLD dword ptr [EBP - 0x25c]
physicalRuntime_004ac8d0:
    FMUL dword ptr [EBP + -0x74]
physicalRuntime_004ac8d3:
    FADD dword ptr [EBP + -0x40]
physicalRuntime_004ac8d6:
    FLD dword ptr [EBP - 0x258]
physicalRuntime_004ac8dc:
    FMUL dword ptr [EBP + -0x78]
physicalRuntime_004ac8df:
    FADDP ST(1), ST(0)
physicalRuntime_004ac8e1:
    FLD dword ptr [EBP - 0x254]
physicalRuntime_004ac8e7:
    FMUL dword ptr [EBP + -0x64]
physicalRuntime_004ac8ea:
    FADDP ST(1), ST(0)
physicalRuntime_004ac8ec:
    FST dword ptr [EBP - 0x2b8]
physicalRuntime_004ac8f2:
    FLD dword ptr [EBP - 0x25c]
physicalRuntime_004ac8f8:
    FMUL dword ptr [EBP + -0x7c]
physicalRuntime_004ac8fb:
    FADD dword ptr [EBP + -0x38]
physicalRuntime_004ac8fe:
    FLD dword ptr [EBP - 0x258]
physicalRuntime_004ac904:
    FMUL dword ptr [EBP + -0x80]
physicalRuntime_004ac907:
    FADDP ST(1), ST(0)
physicalRuntime_004ac909:
    FLD dword ptr [EBP - 0x254]
physicalRuntime_004ac90f:
    FMUL dword ptr [EBP + -0x68]
physicalRuntime_004ac912:
    FADDP ST(1), ST(0)
physicalRuntime_004ac914:
    FST dword ptr [EBP - 0x2b4]
physicalRuntime_004ac91a:
    FLD dword ptr [EBP - 0x98]
physicalRuntime_004ac920:
    FMUL st(0), ST(3)
physicalRuntime_004ac922:
    FADD dword ptr [EBP + -0x48]
physicalRuntime_004ac925:
    FLD dword ptr [EBP - 0x94]
physicalRuntime_004ac92b:
    FMUL st(0), ST(3)
physicalRuntime_004ac92d:
    FADDP ST(1), ST(0)
physicalRuntime_004ac92f:
    FLD dword ptr [EBP - 0x90]
physicalRuntime_004ac935:
    FMUL st(0), ST(2)
physicalRuntime_004ac937:
    FADDP ST(1), ST(0)
physicalRuntime_004ac939:
    FST dword ptr [EBP - 0x31c]
physicalRuntime_004ac93f:
    FLD dword ptr [EBP - 0x8c]
physicalRuntime_004ac945:
    FMUL st(0), ST(4)
physicalRuntime_004ac947:
    FADD dword ptr [EBP + -0x5c]
physicalRuntime_004ac94a:
    FLD dword ptr [EBP - 0x88]
physicalRuntime_004ac950:
    FMUL st(0), ST(4)
physicalRuntime_004ac952:
    FADDP ST(1), ST(0)
physicalRuntime_004ac954:
    FLD dword ptr [EBP - 0x84]
physicalRuntime_004ac95a:
    FMUL st(0), ST(3)
physicalRuntime_004ac95c:
    FADDP ST(1), ST(0)
physicalRuntime_004ac95e:
    FSTP dword ptr [EBP - 0x318]
physicalRuntime_004ac964:
    FXCH ST(3)
physicalRuntime_004ac966:
    FMUL dword ptr [EBP + -0x54]
physicalRuntime_004ac969:
    FADD dword ptr [EBP + -0x34]
physicalRuntime_004ac96c:
    FXCH ST(2)
physicalRuntime_004ac96e:
    FMUL dword ptr [EBP + -0x50]
physicalRuntime_004ac971:
    FADDP ST(2), ST(0)
physicalRuntime_004ac973:
    FMUL dword ptr [EBP + -0x4c]
physicalRuntime_004ac976:
    FADDP ST(1), ST(0)
physicalRuntime_004ac978:
    FSTP dword ptr [EBP - 0x314]
physicalRuntime_004ac97e:
    FLD dword ptr [EBP - 0xec]
physicalRuntime_004ac984:
    FCOM ST(1)
physicalRuntime_004ac986:
    FNSTSW AX
physicalRuntime_004ac988:
    SAHF
physicalRuntime_004ac989:
    FXCH ST(1)
physicalRuntime_004ac98b:
    JBE physicalRuntime_004ac98f
physicalRuntime_004ac98d:
    FST ST(1)
physicalRuntime_004ac98f:
    FCOM ST(2)
physicalRuntime_004ac991:
    FNSTSW AX
physicalRuntime_004ac993:
    SAHF
physicalRuntime_004ac994:
    FXCH ST(1)
physicalRuntime_004ac996:
    FSTP dword ptr [EBP - 0xec]
physicalRuntime_004ac99c:
    FXCH ST(1)
physicalRuntime_004ac99e:
    JA physicalRuntime_004ac9a2
physicalRuntime_004ac9a0:
    FST ST(1)
physicalRuntime_004ac9a2:
    FSTP ST(0)
physicalRuntime_004ac9a4:
    FSTP dword ptr [EBP + -0x2c]
physicalRuntime_004ac9a7:
    FLD dword ptr [EBP - 0x318]
physicalRuntime_004ac9ad:
    FLD dword ptr [EBP - 0xe8]
physicalRuntime_004ac9b3:
    FCOM ST(1)
physicalRuntime_004ac9b5:
    FNSTSW AX
physicalRuntime_004ac9b7:
    SAHF
physicalRuntime_004ac9b8:
    FXCH ST(1)
physicalRuntime_004ac9ba:
    JBE physicalRuntime_004ac9be
physicalRuntime_004ac9bc:
    FST ST(1)
physicalRuntime_004ac9be:
    FXCH ST(1)
physicalRuntime_004ac9c0:
    FSTP dword ptr [EBP - 0xe8]
physicalRuntime_004ac9c6:
    FLD dword ptr [EBP + -0x14]
physicalRuntime_004ac9c9:
    FXCH ST(1)
physicalRuntime_004ac9cb:
    FCOM ST(2)
physicalRuntime_004ac9cd:
    FNSTSW AX
physicalRuntime_004ac9cf:
    SAHF
physicalRuntime_004ac9d0:
    FXCH ST(2)
physicalRuntime_004ac9d2:
    JA physicalRuntime_004ac9d6
physicalRuntime_004ac9d4:
    FST ST(2)
physicalRuntime_004ac9d6:
    FSTP ST(0)
physicalRuntime_004ac9d8:
    FLD dword ptr [EBP - 0x314]
physicalRuntime_004ac9de:
    FLD dword ptr [EBP - 0xe4]
physicalRuntime_004ac9e4:
    FCOM ST(1)
physicalRuntime_004ac9e6:
    FNSTSW AX
physicalRuntime_004ac9e8:
    SAHF
physicalRuntime_004ac9e9:
    FXCH ST(1)
physicalRuntime_004ac9eb:
    JBE physicalRuntime_004ac9ef
physicalRuntime_004ac9ed:
    FST ST(1)
physicalRuntime_004ac9ef:
    FCOM ST(2)
physicalRuntime_004ac9f1:
    FNSTSW AX
physicalRuntime_004ac9f3:
    SAHF
physicalRuntime_004ac9f4:
    FXCH ST(1)
physicalRuntime_004ac9f6:
    FSTP dword ptr [EBP - 0xe4]
physicalRuntime_004ac9fc:
    FXCH ST(1)
physicalRuntime_004ac9fe:
    JA physicalRuntime_004aca02
physicalRuntime_004aca00:
    FST ST(1)
physicalRuntime_004aca02:
    FSTP ST(0)
physicalRuntime_004aca04:
    MOV dword ptr [EBP - 0x268],EDX
physicalRuntime_004aca0a:
    MOV dword ptr [EBP - 0x264],EDX
physicalRuntime_004aca10:
    MOV dword ptr [EBP - 0x260],ESI
physicalRuntime_004aca16:
    FLD dword ptr [EBP - 0x268]
physicalRuntime_004aca1c:
    FMUL dword ptr [EBP + -0x6c]
physicalRuntime_004aca1f:
    FADD dword ptr [EBP + -0x44]
physicalRuntime_004aca22:
    FLD dword ptr [EBP - 0x264]
physicalRuntime_004aca28:
    FMUL dword ptr [EBP + -0x70]
physicalRuntime_004aca2b:
    FADDP ST(1), ST(0)
physicalRuntime_004aca2d:
    FLD dword ptr [EBP - 0x260]
physicalRuntime_004aca33:
    FMUL dword ptr [EBP + -0x60]
physicalRuntime_004aca36:
    FADDP ST(1), ST(0)
physicalRuntime_004aca38:
    FST dword ptr [EBP - 0x2c8]
physicalRuntime_004aca3e:
    FLD dword ptr [EBP - 0x268]
physicalRuntime_004aca44:
    FMUL dword ptr [EBP + -0x74]
physicalRuntime_004aca47:
    FADD dword ptr [EBP + -0x40]
physicalRuntime_004aca4a:
    FLD dword ptr [EBP - 0x264]
physicalRuntime_004aca50:
    FMUL dword ptr [EBP + -0x78]
physicalRuntime_004aca53:
    FADDP ST(1), ST(0)
physicalRuntime_004aca55:
    FLD dword ptr [EBP - 0x260]
physicalRuntime_004aca5b:
    FMUL dword ptr [EBP + -0x64]
physicalRuntime_004aca5e:
    FADDP ST(1), ST(0)
physicalRuntime_004aca60:
    FST dword ptr [EBP - 0x2c4]
physicalRuntime_004aca66:
    FLD dword ptr [EBP - 0x268]
physicalRuntime_004aca6c:
    FMUL dword ptr [EBP + -0x7c]
physicalRuntime_004aca6f:
    FADD dword ptr [EBP + -0x38]
physicalRuntime_004aca72:
    FLD dword ptr [EBP - 0x264]
physicalRuntime_004aca78:
    FMUL dword ptr [EBP + -0x80]
physicalRuntime_004aca7b:
    FADDP ST(1), ST(0)
physicalRuntime_004aca7d:
    FLD dword ptr [EBP - 0x260]
physicalRuntime_004aca83:
    FMUL dword ptr [EBP + -0x68]
physicalRuntime_004aca86:
    FADDP ST(1), ST(0)
physicalRuntime_004aca88:
    FST dword ptr [EBP - 0x2c0]
physicalRuntime_004aca8e:
    FLD dword ptr [EBP - 0x98]
physicalRuntime_004aca94:
    FMUL st(0), ST(3)
physicalRuntime_004aca96:
    FADD dword ptr [EBP + -0x48]
physicalRuntime_004aca99:
    FLD dword ptr [EBP - 0x94]
physicalRuntime_004aca9f:
    FMUL st(0), ST(3)
physicalRuntime_004acaa1:
    FADDP ST(1), ST(0)
physicalRuntime_004acaa3:
    FLD dword ptr [EBP - 0x90]
physicalRuntime_004acaa9:
    FMUL st(0), ST(2)
physicalRuntime_004acaab:
    FADDP ST(1), ST(0)
physicalRuntime_004acaad:
    FST dword ptr [EBP - 0x328]
physicalRuntime_004acab3:
    FLD dword ptr [EBP - 0x8c]
physicalRuntime_004acab9:
    FMUL st(0), ST(4)
physicalRuntime_004acabb:
    FADD dword ptr [EBP + -0x5c]
physicalRuntime_004acabe:
    FLD dword ptr [EBP - 0x88]
physicalRuntime_004acac4:
    FMUL st(0), ST(4)
physicalRuntime_004acac6:
    FADDP ST(1), ST(0)
physicalRuntime_004acac8:
    FLD dword ptr [EBP - 0x84]
physicalRuntime_004acace:
    FMUL st(0), ST(3)
physicalRuntime_004acad0:
    FADDP ST(1), ST(0)
physicalRuntime_004acad2:
    FSTP dword ptr [EBP - 0x324]
physicalRuntime_004acad8:
    FXCH ST(3)
physicalRuntime_004acada:
    FMUL dword ptr [EBP + -0x54]
physicalRuntime_004acadd:
    FADD dword ptr [EBP + -0x34]
physicalRuntime_004acae0:
    FXCH ST(2)
physicalRuntime_004acae2:
    FMUL dword ptr [EBP + -0x50]
physicalRuntime_004acae5:
    FADDP ST(2), ST(0)
physicalRuntime_004acae7:
    FMUL dword ptr [EBP + -0x4c]
physicalRuntime_004acaea:
    FADDP ST(1), ST(0)
physicalRuntime_004acaec:
    FSTP dword ptr [EBP - 0x320]
physicalRuntime_004acaf2:
    FLD dword ptr [EBP - 0xec]
physicalRuntime_004acaf8:
    FCOM ST(1)
physicalRuntime_004acafa:
    FNSTSW AX
physicalRuntime_004acafc:
    SAHF
physicalRuntime_004acafd:
    FXCH ST(1)
physicalRuntime_004acaff:
    JBE physicalRuntime_004acb03
physicalRuntime_004acb01:
    FST ST(1)
physicalRuntime_004acb03:
    FXCH ST(1)
physicalRuntime_004acb05:
    FSTP dword ptr [EBP - 0xec]
physicalRuntime_004acb0b:
    FLD dword ptr [EBP + -0x2c]
physicalRuntime_004acb0e:
    FCOM ST(1)
physicalRuntime_004acb10:
    FNSTSW AX
physicalRuntime_004acb12:
    SAHF
physicalRuntime_004acb13:
    JC physicalRuntime_004acb17
physicalRuntime_004acb15:
    FST ST(1)
physicalRuntime_004acb17:
    FSTP ST(0)
physicalRuntime_004acb19:
    FLD dword ptr [EBP - 0x324]
physicalRuntime_004acb1f:
    FLD dword ptr [EBP - 0xe8]
physicalRuntime_004acb25:
    FCOM ST(1)
physicalRuntime_004acb27:
    FNSTSW AX
physicalRuntime_004acb29:
    SAHF
physicalRuntime_004acb2a:
    FXCH ST(1)
physicalRuntime_004acb2c:
    JBE physicalRuntime_004acb30
physicalRuntime_004acb2e:
    FST ST(1)
physicalRuntime_004acb30:
    FXCH ST(1)
physicalRuntime_004acb32:
    FSTP dword ptr [EBP - 0xe8]
physicalRuntime_004acb38:
    FCOM ST(3)
physicalRuntime_004acb3a:
    FNSTSW AX
physicalRuntime_004acb3c:
    SAHF
physicalRuntime_004acb3d:
    FXCH ST(3)
physicalRuntime_004acb3f:
    JA physicalRuntime_004acb43
physicalRuntime_004acb41:
    FST ST(3)
physicalRuntime_004acb43:
    FSTP ST(0)
physicalRuntime_004acb45:
    FLD dword ptr [EBP - 0x320]
physicalRuntime_004acb4b:
    FLD dword ptr [EBP - 0xe4]
physicalRuntime_004acb51:
    FCOM ST(1)
physicalRuntime_004acb53:
    FNSTSW AX
physicalRuntime_004acb55:
    SAHF
physicalRuntime_004acb56:
    FXCH ST(1)
physicalRuntime_004acb58:
    JBE physicalRuntime_004acb5c
physicalRuntime_004acb5a:
    FST ST(1)
physicalRuntime_004acb5c:
    FCOM ST(3)
physicalRuntime_004acb5e:
    FNSTSW AX
physicalRuntime_004acb60:
    SAHF
physicalRuntime_004acb61:
    FXCH ST(1)
physicalRuntime_004acb63:
    FSTP dword ptr [EBP - 0xe4]
physicalRuntime_004acb69:
    FXCH ST(2)
physicalRuntime_004acb6b:
    JA physicalRuntime_004acb6f
physicalRuntime_004acb6d:
    FST ST(2)
physicalRuntime_004acb6f:
    FSTP ST(0)
physicalRuntime_004acb71:
    FXCH ST(1)
physicalRuntime_004acb73:
    FSTP dword ptr [EBP + -0x14]
physicalRuntime_004acb76:
    MOV dword ptr [EBP - 0x274],EDX
physicalRuntime_004acb7c:
    MOV dword ptr [EBP - 0x270],EDX
physicalRuntime_004acb82:
    MOV dword ptr [EBP - 0x26c],EDX
physicalRuntime_004acb88:
    FLD dword ptr [EBP + -0x6c]
physicalRuntime_004acb8b:
    FMUL dword ptr [EBP - 0x274]
physicalRuntime_004acb91:
    FLD dword ptr [EBP + -0x44]
physicalRuntime_004acb94:
    FADDP ST(1), ST(0)
physicalRuntime_004acb96:
    FLD dword ptr [EBP + -0x70]
physicalRuntime_004acb99:
    FMUL dword ptr [EBP - 0x270]
physicalRuntime_004acb9f:
    FADDP ST(1), ST(0)
physicalRuntime_004acba1:
    FLD dword ptr [EBP + -0x60]
physicalRuntime_004acba4:
    FMUL dword ptr [EBP - 0x26c]
physicalRuntime_004acbaa:
    FADDP ST(1), ST(0)
physicalRuntime_004acbac:
    FST dword ptr [EBP - 0x2d4]
physicalRuntime_004acbb2:
    FLD dword ptr [EBP + -0x74]
physicalRuntime_004acbb5:
    FMUL dword ptr [EBP - 0x274]
physicalRuntime_004acbbb:
    FLD dword ptr [EBP + -0x40]
physicalRuntime_004acbbe:
    FADDP ST(1), ST(0)
physicalRuntime_004acbc0:
    FLD dword ptr [EBP + -0x78]
physicalRuntime_004acbc3:
    FMUL dword ptr [EBP - 0x270]
physicalRuntime_004acbc9:
    FADDP ST(1), ST(0)
physicalRuntime_004acbcb:
    FLD dword ptr [EBP + -0x64]
physicalRuntime_004acbce:
    FMUL dword ptr [EBP - 0x26c]
physicalRuntime_004acbd4:
    FADDP ST(1), ST(0)
physicalRuntime_004acbd6:
    FST dword ptr [EBP - 0x2d0]
physicalRuntime_004acbdc:
    FLD dword ptr [EBP + -0x7c]
physicalRuntime_004acbdf:
    FMUL dword ptr [EBP - 0x274]
physicalRuntime_004acbe5:
    FLD dword ptr [EBP + -0x38]
physicalRuntime_004acbe8:
    FADDP ST(1), ST(0)
physicalRuntime_004acbea:
    FLD dword ptr [EBP + -0x80]
physicalRuntime_004acbed:
    FMUL dword ptr [EBP - 0x270]
physicalRuntime_004acbf3:
    FADDP ST(1), ST(0)
physicalRuntime_004acbf5:
    FLD dword ptr [EBP + -0x68]
physicalRuntime_004acbf8:
    FMUL dword ptr [EBP - 0x26c]
physicalRuntime_004acbfe:
    FADDP ST(1), ST(0)
physicalRuntime_004acc00:
    FST dword ptr [EBP - 0x2cc]
physicalRuntime_004acc06:
    FLD dword ptr [EBP - 0x98]
physicalRuntime_004acc0c:
    FMUL st(0), ST(3)
physicalRuntime_004acc0e:
    FLD dword ptr [EBP + -0x48]
physicalRuntime_004acc11:
    FADDP ST(1), ST(0)
physicalRuntime_004acc13:
    FLD dword ptr [EBP - 0x94]
physicalRuntime_004acc19:
    FMUL st(0), ST(3)
physicalRuntime_004acc1b:
    FADDP ST(1), ST(0)
physicalRuntime_004acc1d:
    FLD dword ptr [EBP - 0x90]
physicalRuntime_004acc23:
    FMUL st(0), ST(2)
physicalRuntime_004acc25:
    FADDP ST(1), ST(0)
physicalRuntime_004acc27:
    FST dword ptr [EBP - 0x334]
physicalRuntime_004acc2d:
    FLD dword ptr [EBP - 0x8c]
physicalRuntime_004acc33:
    FMUL st(0), ST(4)
physicalRuntime_004acc35:
    FLD dword ptr [EBP + -0x5c]
physicalRuntime_004acc38:
    FADDP ST(1), ST(0)
physicalRuntime_004acc3a:
    FLD dword ptr [EBP - 0x88]
physicalRuntime_004acc40:
    FMUL st(0), ST(4)
physicalRuntime_004acc42:
    FADDP ST(1), ST(0)
physicalRuntime_004acc44:
    FLD dword ptr [EBP - 0x84]
physicalRuntime_004acc4a:
    FMUL st(0), ST(3)
physicalRuntime_004acc4c:
    FADDP ST(1), ST(0)
physicalRuntime_004acc4e:
    FSTP dword ptr [EBP - 0x330]
physicalRuntime_004acc54:
    FLD dword ptr [EBP + -0x54]
physicalRuntime_004acc57:
    FMULP ST(4), ST(0)
physicalRuntime_004acc59:
    FLD dword ptr [EBP + -0x34]
physicalRuntime_004acc5c:
    FADDP ST(4), ST(0)
physicalRuntime_004acc5e:
    FLD dword ptr [EBP + -0x50]
physicalRuntime_004acc61:
    FMULP ST(3), ST(0)
physicalRuntime_004acc63:
    FXCH ST(2)
physicalRuntime_004acc65:
    FADDP ST(3), ST(0)
physicalRuntime_004acc67:
    FLD dword ptr [EBP + -0x4c]
physicalRuntime_004acc6a:
    FMULP ST(1), ST(0)
physicalRuntime_004acc6c:
    FADDP ST(2), ST(0)
physicalRuntime_004acc6e:
    FXCH ST(1)
physicalRuntime_004acc70:
    FSTP dword ptr [EBP - 0x32c]
physicalRuntime_004acc76:
    FLD dword ptr [EBP - 0xec]
physicalRuntime_004acc7c:
    FCOM ST(1)
physicalRuntime_004acc7e:
    FNSTSW AX
physicalRuntime_004acc80:
    SAHF
physicalRuntime_004acc81:
    FXCH ST(1)
physicalRuntime_004acc83:
    FCOM ST(2)
physicalRuntime_004acc85:
    FNSTSW AX
physicalRuntime_004acc87:
    JBE physicalRuntime_004acc8b
physicalRuntime_004acc89:
    FST ST(1)
physicalRuntime_004acc8b:
    SAHF
physicalRuntime_004acc8c:
    FXCH ST(1)
physicalRuntime_004acc8e:
    FST dword ptr [EBP + -0x4c]
physicalRuntime_004acc91:
    FSTP dword ptr [EBP - 0xec]
physicalRuntime_004acc97:
    FXCH ST(1)
physicalRuntime_004acc99:
    JA physicalRuntime_004acc9d
physicalRuntime_004acc9b:
    FST ST(1)
physicalRuntime_004acc9d:
    FSTP ST(0)
physicalRuntime_004acc9f:
    FST dword ptr [EBP + -0x48]
physicalRuntime_004acca2:
    FSTP dword ptr [EBP - 0xe0]
physicalRuntime_004acca8:
    FLD dword ptr [EBP - 0x330]
physicalRuntime_004accae:
    FLD dword ptr [EBP - 0xe8]
physicalRuntime_004accb4:
    FCOM ST(1)
physicalRuntime_004accb6:
    FNSTSW AX
physicalRuntime_004accb8:
    SAHF
physicalRuntime_004accb9:
    FXCH ST(1)
physicalRuntime_004accbb:
    JBE physicalRuntime_004accbf
physicalRuntime_004accbd:
    FST ST(1)
physicalRuntime_004accbf:
    FXCH ST(1)
physicalRuntime_004accc1:
    FST dword ptr [EBP + -0x44]
physicalRuntime_004accc4:
    FSTP dword ptr [EBP - 0xe8]
physicalRuntime_004accca:
    FLD dword ptr [EBP + -0x14]
physicalRuntime_004acccd:
    FXCH ST(1)
physicalRuntime_004acccf:
    FCOM ST(2)
physicalRuntime_004accd1:
    FNSTSW AX
physicalRuntime_004accd3:
    SAHF
physicalRuntime_004accd4:
    FXCH ST(2)
physicalRuntime_004accd6:
    JA physicalRuntime_004accda
physicalRuntime_004accd8:
    FST ST(2)
physicalRuntime_004accda:
    FSTP ST(0)
physicalRuntime_004accdc:
    FXCH ST(1)
physicalRuntime_004accde:
    FST dword ptr [EBP - 0xdc]
physicalRuntime_004acce4:
    FLD dword ptr [EBP - 0x32c]
physicalRuntime_004accea:
    FLD dword ptr [EBP - 0xe4]
physicalRuntime_004accf0:
    FCOM ST(1)
physicalRuntime_004accf2:
    FNSTSW AX
physicalRuntime_004accf4:
    SAHF
physicalRuntime_004accf5:
    FXCH ST(1)
physicalRuntime_004accf7:
    FCOM ST(3)
physicalRuntime_004accf9:
    FNSTSW AX
physicalRuntime_004accfb:
    JBE physicalRuntime_004accff
physicalRuntime_004accfd:
    FST ST(1)
physicalRuntime_004accff:
    SAHF
physicalRuntime_004acd00:
    FXCH ST(1)
physicalRuntime_004acd02:
    FST dword ptr [EBP + -0x18]
physicalRuntime_004acd05:
    FST dword ptr [EBP - 0xe4]
physicalRuntime_004acd0b:
    FXCH ST(3)
physicalRuntime_004acd0d:
    JA physicalRuntime_004acd11
physicalRuntime_004acd0f:
    FST ST(1)
physicalRuntime_004acd11:
    FSTP ST(0)
physicalRuntime_004acd13:
    MOV EBX,dword ptr [EBP - 0xec]
physicalRuntime_004acd19:
    MOV EDI,dword ptr [EBP - 0xe8]
physicalRuntime_004acd1f:
    FST dword ptr [EBP - 0xd8]
physicalRuntime_004acd25:
    FSUBRP ST(2), ST(0)
physicalRuntime_004acd27:
    MOV EDX,dword ptr [EBP - 0xe4]
physicalRuntime_004acd2d:
    FLD dword ptr [EBP + -0x48]
physicalRuntime_004acd30:
    FSUB dword ptr [EBP + -0x4c]
physicalRuntime_004acd33:
    FST dword ptr [EBP + -0x48]
physicalRuntime_004acd36:
    FST dword ptr [EBP - 0x158]
physicalRuntime_004acd3c:
    MOV dword ptr [EBP - 0x154],ESI
physicalRuntime_004acd42:
    MOV dword ptr [EBP - 0x150],ESI
physicalRuntime_004acd48:
    FXCH ST(1)
physicalRuntime_004acd4a:
    FSUB dword ptr [EBP + -0x44]
physicalRuntime_004acd4d:
    MOV dword ptr [EBP - 0x14c],ESI
physicalRuntime_004acd53:
    FST dword ptr [EBP - 0x148]
physicalRuntime_004acd59:
    MOV dword ptr [EBP - 0x144],ESI
physicalRuntime_004acd5f:
    MOV dword ptr [EBP - 0x140],ESI
physicalRuntime_004acd65:
    MOV dword ptr [EBP - 0x13c],ESI
physicalRuntime_004acd6b:
    FXCH ST(2)
physicalRuntime_004acd6d:
    FST dword ptr [EBP - 0x138]
physicalRuntime_004acd73:
    MOV dword ptr [EBP - 0x134],EBX
physicalRuntime_004acd79:
    MOV dword ptr [EBP - 0x130],EDI
physicalRuntime_004acd7f:
    MOV dword ptr [EBP - 0x12c],EDX
physicalRuntime_004acd85:
    FLD dword ptr [EBP - 0x1ec]
physicalRuntime_004acd8b:
    MOV EDX,dword ptr [EBP - 0x1a8]
physicalRuntime_004acd91:
    FLD dword ptr [physicalRuntimeConstant008fb22c]
physicalRuntime_004acd97:
    FMUL ST(1), ST(0)
physicalRuntime_004acd99:
    FLD ST(0)
physicalRuntime_004acd9b:
    FLD dword ptr [EBP - 0x1e8]
physicalRuntime_004acda1:
    FMUL dword ptr [physicalRuntimeConstant008fb234]
physicalRuntime_004acda7:
    FADDP ST(3), ST(0)
physicalRuntime_004acda9:
    FLD dword ptr [EBP - 0x1e4]
physicalRuntime_004acdaf:
    FMUL st(0), ST(2)
physicalRuntime_004acdb1:
    FADDP ST(3), ST(0)
physicalRuntime_004acdb3:
    FXCH ST(2)
physicalRuntime_004acdb5:
    FCHS
physicalRuntime_004acdb7:
    MOV dword ptr [EBP - 0x448],ESI
physicalRuntime_004acdbd:
    FLD ST(1)
physicalRuntime_004acdbf:
    MOV dword ptr [EBP - 0x444],ESI
physicalRuntime_004acdc5:
    MOV dword ptr [EBP - 0x440],ESI
physicalRuntime_004acdcb:
    MOV dword ptr [EBP - 0x43c],0xbe019ec9
physicalRuntime_004acdd5:
    MOV dword ptr [EBP - 0x438],ESI
physicalRuntime_004acddb:
    MOV dword ptr [EBP - 0x434],ESI
physicalRuntime_004acde1:
    MOV dword ptr [EBP - 0x430],ESI
physicalRuntime_004acde7:
    MOV dword ptr [EBP - 0x42c],ESI
physicalRuntime_004acded:
    MOV dword ptr [EBP - 0x428],ESI
physicalRuntime_004acdf3:
    FXCH ST(1)
physicalRuntime_004acdf5:
    FADD dword ptr [physicalRuntimeConstant008fb240]
physicalRuntime_004acdfb:
    FDIV dword ptr [physicalRuntimeConstant008fb244]
physicalRuntime_004ace01:
    FSTP dword ptr [EBP - 0x424]
physicalRuntime_004ace07:
    MOV dword ptr [EBP - 0x420],ESI
physicalRuntime_004ace0d:
    MOV dword ptr [EBP - 0x41c],ESI
physicalRuntime_004ace13:
    MOV ESI,dword ptr [EBP - 0x1ac]
physicalRuntime_004ace19:
    LEA EAX,[ESI + ESI*0x1 + -0x2]
physicalRuntime_004ace1d:
    ADD EAX,EAX
physicalRuntime_004ace1f:
    ADD EAX,EAX
physicalRuntime_004ace21:
    LEA EBX,[EAX + EAX*0x1]
physicalRuntime_004ace24:
    ADD EBX,EBX
physicalRuntime_004ace26:
    ADD EBX,EBX
physicalRuntime_004ace28:
    ADD EBX,EBX
physicalRuntime_004ace2a:
    ADD EBX,EAX
physicalRuntime_004ace2c:
    LEA ECX,[EDX + EBX*0x1]
physicalRuntime_004ace2f:
    LEA EBX,[EDX + EBX*0x1 + 0x30]
physicalRuntime_004ace33:
    FLD dword ptr [EBP - 0x1a0]
physicalRuntime_004ace39:
    FLD ST(0)
physicalRuntime_004ace3b:
    FMULP ST(6), ST(0)
physicalRuntime_004ace3d:
    FLD dword ptr [EBP - 0x194]
physicalRuntime_004ace43:
    FMUL ST(2), ST(0)
physicalRuntime_004ace45:
    FXCH ST(2)
physicalRuntime_004ace47:
    FADDP ST(6), ST(0)
physicalRuntime_004ace49:
    FLD dword ptr [EBP - 0x188]
physicalRuntime_004ace4f:
    FMUL ST(4), ST(0)
physicalRuntime_004ace51:
    FXCH ST(4)
physicalRuntime_004ace53:
    FADDP ST(6), ST(0)
physicalRuntime_004ace55:
    FXCH ST(5)
physicalRuntime_004ace57:
    FSTP dword ptr [EBP - 0x478]
physicalRuntime_004ace5d:
    FLD ST(1)
physicalRuntime_004ace5f:
    FMUL st(0), ST(5)
physicalRuntime_004ace61:
    FLD ST(1)
physicalRuntime_004ace63:
    FMUL st(0), ST(7)
physicalRuntime_004ace65:
    FADDP ST(1), ST(0)
physicalRuntime_004ace67:
    FLD ST(2)
physicalRuntime_004ace69:
    FMUL st(0), ST(4)
physicalRuntime_004ace6b:
    FADDP ST(1), ST(0)
physicalRuntime_004ace6d:
    FSTP dword ptr [EBP - 0x46c]
physicalRuntime_004ace73:
    FLD ST(1)
physicalRuntime_004ace75:
    FMUL st(0), ST(5)
physicalRuntime_004ace77:
    FLD ST(2)
physicalRuntime_004ace79:
    FMUL st(0), ST(2)
physicalRuntime_004ace7b:
    FADDP ST(1), ST(0)
physicalRuntime_004ace7d:
    FLD ST(3)
physicalRuntime_004ace7f:
    FMUL st(0), ST(5)
physicalRuntime_004ace81:
    FADDP ST(1), ST(0)
physicalRuntime_004ace83:
    FSTP dword ptr [EBP - 0x460]
physicalRuntime_004ace89:
    LEA EDX,[EBP - 0x478]
physicalRuntime_004ace8f:
    LEA EAX,[EBP - 0x448]
physicalRuntime_004ace95:
    FXCH ST(4)
physicalRuntime_004ace97:
    FMUL dword ptr [EBP + -0x4c]
physicalRuntime_004ace9a:
    FADD dword ptr [EBP - 0x17c]
physicalRuntime_004acea0:
    FXCH ST(4)
physicalRuntime_004acea2:
    FMUL dword ptr [EBP + -0x44]
physicalRuntime_004acea5:
    FADDP ST(4), ST(0)
physicalRuntime_004acea7:
    FXCH ST(1)
physicalRuntime_004acea9:
    FMUL dword ptr [EBP + -0x18]
physicalRuntime_004aceac:
    FADDP ST(3), ST(0)
physicalRuntime_004aceae:
    FXCH ST(2)
physicalRuntime_004aceb0:
    FSTP dword ptr [EBP - 0x454]
physicalRuntime_004aceb6:
    FLD dword ptr [EBP - 0x19c]
physicalRuntime_004acebc:
    FLD ST(0)
physicalRuntime_004acebe:
    FLD ST(3)
physicalRuntime_004acec0:
    FXCH ST(1)
physicalRuntime_004acec2:
    FMUL dword ptr [EBP + -0x48]
physicalRuntime_004acec5:
    FLD dword ptr [EBP - 0x190]
physicalRuntime_004acecb:
    FMUL ST(2), ST(0)
physicalRuntime_004acecd:
    FXCH ST(2)
physicalRuntime_004acecf:
    FADDP ST(1), ST(0)
physicalRuntime_004aced1:
    FLD ST(4)
physicalRuntime_004aced3:
    FLD dword ptr [EBP - 0x184]
physicalRuntime_004aced9:
    FMUL ST(1), ST(0)
physicalRuntime_004acedb:
    FXCH ST(1)
physicalRuntime_004acedd:
    FADDP ST(2), ST(0)
physicalRuntime_004acedf:
    FXCH ST(1)
physicalRuntime_004acee1:
    FSTP dword ptr [EBP - 0x474]
physicalRuntime_004acee7:
    FLD ST(4)
physicalRuntime_004acee9:
    FMUL st(0), ST(3)
physicalRuntime_004aceeb:
    FLD ST(2)
physicalRuntime_004aceed:
    FMUL st(0), ST(7)
physicalRuntime_004aceef:
    FADDP ST(1), ST(0)
physicalRuntime_004acef1:
    FLD ST(5)
physicalRuntime_004acef3:
    FMUL st(0), ST(2)
physicalRuntime_004acef5:
    FADDP ST(1), ST(0)
physicalRuntime_004acef7:
    FSTP dword ptr [EBP - 0x468]
physicalRuntime_004acefd:
    FLD ST(4)
physicalRuntime_004aceff:
    FMUL st(0), ST(3)
physicalRuntime_004acf01:
    FLD ST(5)
physicalRuntime_004acf03:
    FMUL st(0), ST(3)
physicalRuntime_004acf05:
    FADDP ST(1), ST(0)
physicalRuntime_004acf07:
    FLD ST(1)
physicalRuntime_004acf09:
    FMUL st(0), ST(5)
physicalRuntime_004acf0b:
    FADDP ST(1), ST(0)
physicalRuntime_004acf0d:
    FSTP dword ptr [EBP - 0x45c]
physicalRuntime_004acf13:
    FXCH ST(2)
physicalRuntime_004acf15:
    FMUL dword ptr [EBP + -0x4c]
physicalRuntime_004acf18:
    FADD dword ptr [EBP - 0x178]
physicalRuntime_004acf1e:
    FXCH ST(1)
physicalRuntime_004acf20:
    FMUL dword ptr [EBP + -0x44]
physicalRuntime_004acf23:
    FADDP ST(1), ST(0)
physicalRuntime_004acf25:
    FXCH ST(1)
physicalRuntime_004acf27:
    FMUL dword ptr [EBP + -0x18]
physicalRuntime_004acf2a:
    FADDP ST(1), ST(0)
physicalRuntime_004acf2c:
    FLD ST(2)
physicalRuntime_004acf2e:
    FXCH ST(1)
physicalRuntime_004acf30:
    FSTP dword ptr [EBP - 0x450]
physicalRuntime_004acf36:
    FLD ST(2)
physicalRuntime_004acf38:
    FLD dword ptr [EBP - 0x198]
physicalRuntime_004acf3e:
    FLD dword ptr [EBP + -0x48]
physicalRuntime_004acf41:
    FMUL st(0), ST(1)
physicalRuntime_004acf43:
    FLD dword ptr [EBP - 0x18c]
physicalRuntime_004acf49:
    FMUL ST(3), ST(0)
physicalRuntime_004acf4b:
    FXCH ST(3)
physicalRuntime_004acf4d:
    FADDP ST(1), ST(0)
physicalRuntime_004acf4f:
    FXCH ST(2)
physicalRuntime_004acf51:
    FMUL ST(6), ST(0)
physicalRuntime_004acf53:
    FLD dword ptr [EBP - 0x180]
physicalRuntime_004acf59:
    FMUL ST(4), ST(0)
physicalRuntime_004acf5b:
    FXCH ST(4)
physicalRuntime_004acf5d:
    FADDP ST(3), ST(0)
physicalRuntime_004acf5f:
    FXCH ST(2)
physicalRuntime_004acf61:
    FSTP dword ptr [EBP - 0x470]
physicalRuntime_004acf67:
    FLD ST(4)
physicalRuntime_004acf69:
    FMUL st(0), ST(1)
physicalRuntime_004acf6b:
    FADDP ST(6), ST(0)
physicalRuntime_004acf6d:
    FLD ST(4)
physicalRuntime_004acf6f:
    FMUL st(0), ST(3)
physicalRuntime_004acf71:
    FADDP ST(6), ST(0)
physicalRuntime_004acf73:
    FLD ST(4)
physicalRuntime_004acf75:
    FMUL st(0), ST(1)
physicalRuntime_004acf77:
    FXCH ST(6)
physicalRuntime_004acf79:
    FSTP dword ptr [EBP - 0x464]
physicalRuntime_004acf7f:
    FXCH ST(1)
physicalRuntime_004acf81:
    FMUL ST(4), ST(0)
physicalRuntime_004acf83:
    FXCH ST(4)
physicalRuntime_004acf85:
    FADDP ST(5), ST(0)
physicalRuntime_004acf87:
    FXCH ST(1)
physicalRuntime_004acf89:
    FMUL ST(2), ST(0)
physicalRuntime_004acf8b:
    FXCH ST(2)
physicalRuntime_004acf8d:
    FADDP ST(4), ST(0)
physicalRuntime_004acf8f:
    FXCH ST(3)
physicalRuntime_004acf91:
    FSTP dword ptr [EBP - 0x458]
physicalRuntime_004acf97:
    FXCH ST(2)
physicalRuntime_004acf99:
    FMUL dword ptr [EBP + -0x4c]
physicalRuntime_004acf9c:
    FADD dword ptr [EBP - 0x174]
physicalRuntime_004acfa2:
    FXCH ST(1)
physicalRuntime_004acfa4:
    FMUL dword ptr [EBP + -0x44]
physicalRuntime_004acfa7:
    FADDP ST(1), ST(0)
physicalRuntime_004acfa9:
    FXCH ST(1)
physicalRuntime_004acfab:
    FMUL dword ptr [EBP + -0x18]
physicalRuntime_004acfae:
    FADDP ST(1), ST(0)
physicalRuntime_004acfb0:
    FSTP dword ptr [EBP - 0x44c]
physicalRuntime_004acfb6:
    PUSH EAX
physicalRuntime_004acfb7:
    PUSH EDX
physicalRuntime_004acfb8:
    MOV EDX,EBX
physicalRuntime_004acfba:
    CALL Native0042c9b0
physicalRuntime_004acfbf:
    MOV dword ptr [EBP + -0x4],0x1
physicalRuntime_004acfc6:
    MOV EAX,dword ptr [EBP + -0x1c]
physicalRuntime_004acfc9:
    INC EAX
physicalRuntime_004acfca:
    CMP EAX,dword ptr [EBP - 0xb0]
physicalRuntime_004acfd0:
    MOV dword ptr [EBP + -0x1c],EAX
physicalRuntime_004acfd3:
    JL physicalRuntime_004ab04d
physicalRuntime_004acfd9:
    LEA ECX,[EBP - 0xd4]
physicalRuntime_004acfdf:
    CALL physicalRuntimeDependency0043572c
physicalRuntime_004acfe4:
    XOR EDI,EDI
physicalRuntime_004acfe6:
    MOV EDX,dword ptr [EBP - 0xd0]
physicalRuntime_004acfec:
    TEST EDX,EDX
physicalRuntime_004acfee:
    JBE physicalRuntime_004ad116
physicalRuntime_004acff4:
    MOV EAX,dword ptr [EBP - 0xd4]
physicalRuntime_004acffa:
    LEA ESI,[EDI + EDI*0x1]
physicalRuntime_004acffd:
    MOV ECX,dword ptr [EAX + EDI*0x4]
physicalRuntime_004ad000:
    TEST ECX,ECX
physicalRuntime_004ad002:
    JNZ physicalRuntime_004ad00e
physicalRuntime_004ad004:
    INC EDI
physicalRuntime_004ad005:
    CMP EDI,EDX
physicalRuntime_004ad007:
    JC physicalRuntime_004acff4
physicalRuntime_004ad009:
    JMP physicalRuntime_004ad116
physicalRuntime_004ad00e:
    CALL Native00453994
physicalRuntime_004ad013:
    XOR EBX,EBX
physicalRuntime_004ad015:
    MOV ECX,dword ptr [EBP - 0xb0]
physicalRuntime_004ad01b:
    TEST ECX,ECX
physicalRuntime_004ad01d:
    JBE physicalRuntime_004ad08d
physicalRuntime_004ad01f:
    MOV EDX,dword ptr [EBP - 0xac]
physicalRuntime_004ad025:
    MOV EDX,dword ptr [EDX + EBX*0x4]
physicalRuntime_004ad028:
    FLD dword ptr [EDX + 0x180]
physicalRuntime_004ad02e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799c0]
    FSUB dword ptr [EDX]
    POP EDX
physicalRuntime_004ad034:
    FLD dword ptr [EDX + 0x184]
physicalRuntime_004ad03a:
    FXCH ST(1)
physicalRuntime_004ad03c:
    FMUL st(0), ST(0)
physicalRuntime_004ad03e:
    FXCH ST(1)
physicalRuntime_004ad040:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799c4]
    FSUB dword ptr [EDX]
    POP EDX
physicalRuntime_004ad046:
    FMUL st(0), ST(0)
physicalRuntime_004ad048:
    FADDP ST(1), ST(0)
physicalRuntime_004ad04a:
    FLD dword ptr [EDX + 0x188]
physicalRuntime_004ad050:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799c8]
    FSUB dword ptr [EDX]
    POP EDX
physicalRuntime_004ad056:
    FMUL st(0), ST(0)
physicalRuntime_004ad058:
    FADDP ST(1), ST(0)
physicalRuntime_004ad05a:
    FCOMP dword ptr [physicalRuntimeConstant008fb248]
physicalRuntime_004ad060:
    FNSTSW AX
physicalRuntime_004ad062:
    SAHF
physicalRuntime_004ad063:
    JNC physicalRuntime_004ad088
physicalRuntime_004ad065:
    MOV EAX,dword ptr [EBP - 0xd4]
physicalRuntime_004ad06b:
    TEST EDX,EDX
physicalRuntime_004ad06d:
    JZ physicalRuntime_004ad1c9
physicalRuntime_004ad073:
    ADD EDX,0x5b4
physicalRuntime_004ad079:
    PUSH EDX
physicalRuntime_004ad07a:
    MOV ECX,dword ptr [EAX + ESI*0x2]
physicalRuntime_004ad07d:
    CALL physicalRuntimeDependency0066af2c
physicalRuntime_004ad082:
    MOV ECX,dword ptr [EBP - 0xb0]
physicalRuntime_004ad088:
    INC EBX
physicalRuntime_004ad089:
    CMP EBX,ECX
physicalRuntime_004ad08b:
    JC physicalRuntime_004ad01f
physicalRuntime_004ad08d:
    MOV EAX,dword ptr [EBP - 0xd4]
physicalRuntime_004ad093:
    MOV ECX,dword ptr [EAX + ESI*0x2]
physicalRuntime_004ad096:
    CALL physicalRuntimeDependency0066b664
physicalRuntime_004ad09b:
    MOV EDX,dword ptr [EBP - 0xd0]
physicalRuntime_004ad0a1:
    JMP physicalRuntime_004ad004
physicalRuntime_004ad0a6:
    FSTP ST(0)
physicalRuntime_004ad0a8:
    FSTP ST(0)
physicalRuntime_004ad0aa:
    FSTP ST(0)
physicalRuntime_004ad0ac:
    FLD dword ptr [physicalRuntimeConstant008fb22c]
physicalRuntime_004ad0b2:
    MOV dword ptr [EBP - 0x108],ESI
physicalRuntime_004ad0b8:
    MOV dword ptr [EBP - 0x10c],ESI
physicalRuntime_004ad0be:
    FLD dword ptr [physicalRuntimeConstant008fb22c]
physicalRuntime_004ad0c4:
    MOV dword ptr [EBP - 0x110],ESI
physicalRuntime_004ad0ca:
    FXCH ST(1)
physicalRuntime_004ad0cc:
    JMP physicalRuntime_004abac1
physicalRuntime_004ad0d1:
    LEA EBX,[EBP - 0x1ac]
physicalRuntime_004ad0d7:
    LEA EAX,[EBP - 0x530]
physicalRuntime_004ad0dd:
    LEA ECX,[EBP - 0x1a8]
physicalRuntime_004ad0e3:
    PUSH 0x8
physicalRuntime_004ad0e5:
    LEA EDX,[EBP - 0x1b0]
physicalRuntime_004ad0eb:
    PUSH EAX
physicalRuntime_004ad0ec:
    PUSH 0x88
physicalRuntime_004ad0f1:
    PUSH 0x1
physicalRuntime_004ad0f3:
    PUSH dword ptr [EBP - 0x1ac]
physicalRuntime_004ad0f9:
    PUSH dword ptr [EBP - 0x1a4]
physicalRuntime_004ad0ff:
    PUSH EBX
physicalRuntime_004ad100:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_004ad105:
    MOV EBX,dword ptr [EBP - 0x1a8]
physicalRuntime_004ad10b:
    MOV EDX,dword ptr [EBP - 0x1ac]
physicalRuntime_004ad111:
    JMP physicalRuntime_004ab692
physicalRuntime_004ad116:
    MOV EAX,dword ptr [EBP - 0xac]
physicalRuntime_004ad11c:
    TEST EAX,EAX
physicalRuntime_004ad11e:
    JZ physicalRuntime_004ad12c
physicalRuntime_004ad120:
    MOV ECX,dword ptr [EBP - 0xa8]
physicalRuntime_004ad126:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004ad128:
    PUSH EAX
physicalRuntime_004ad129:
    CALL dword ptr [EDX + 0x24]
physicalRuntime_004ad12c:
    XOR EAX,EAX
physicalRuntime_004ad12e:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00934848]
    MOVZX EDX,byte ptr [EAX]
    POP EAX
physicalRuntime_004ad135:
    TEST EDX,EDX
physicalRuntime_004ad137:
    MOV dword ptr [EBP - 0xac],EAX
physicalRuntime_004ad13d:
    MOV dword ptr [EBP - 0xb0],EAX
physicalRuntime_004ad143:
    MOV dword ptr [EBP - 0xb4],EAX
physicalRuntime_004ad149:
    JZ physicalRuntime_004ad1b9
physicalRuntime_004ad14b:
    MOV EAX,dword ptr [EBP - 0x1a8]
physicalRuntime_004ad151:
    TEST EAX,EAX
physicalRuntime_004ad153:
    JZ physicalRuntime_004ad161
physicalRuntime_004ad155:
    MOV ECX,dword ptr [EBP - 0x1a4]
physicalRuntime_004ad15b:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004ad15d:
    PUSH EAX
physicalRuntime_004ad15e:
    CALL dword ptr [EDX + 0x24]
physicalRuntime_004ad161:
    XOR EAX,EAX
physicalRuntime_004ad163:
    MOV dword ptr [EBP - 0x1a8],EAX
physicalRuntime_004ad169:
    MOV dword ptr [EBP - 0x1ac],EAX
physicalRuntime_004ad16f:
    MOV dword ptr [EBP - 0x1b0],EAX
physicalRuntime_004ad175:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_004ad17c:
    LEA ECX,[EBP - 0x1b0]
physicalRuntime_004ad182:
    CALL physicalRuntimeDependency0044301c
physicalRuntime_004ad187:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_004ad18e:
    LEA ECX,[EBP - 0xb4]
physicalRuntime_004ad194:
    CALL physicalRuntimeDependency0044301c
physicalRuntime_004ad199:
    MOV EDI,dword ptr [EBP - 0xa4]
physicalRuntime_004ad19f:
    MOV ESI,dword ptr [EBP - 0xa0]
physicalRuntime_004ad1a5:
    MOV EBX,dword ptr [EBP - 0x9c]
physicalRuntime_004ad1ab:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_004ad1ae:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_004ad1b5:
    MOV ESP,EBP
physicalRuntime_004ad1b7:
    POP EBP
physicalRuntime_004ad1b8:
    RET
physicalRuntime_004ad1b9:
    MOV ECX,dword ptr [EBP + -0x58]
physicalRuntime_004ad1bc:
    LEA EDX,[EBP - 0x1b0]
physicalRuntime_004ad1c2:
    CALL Native0042d1f0
physicalRuntime_004ad1c7:
    JMP physicalRuntime_004ad14b
physicalRuntime_004ad1c9:
    XOR EDX,EDX
physicalRuntime_004ad1cb:
    JMP physicalRuntime_004ad079
