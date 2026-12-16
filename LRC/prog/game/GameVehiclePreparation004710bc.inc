// Native 004710bc, source-only transcription from output/garage_vehicle_constructor_dependencies.
native_004710bc:
    PUSH EDI
native_004710bd:
    PUSH ESI
native_004710be:
    PUSH EBP
native_004710bf:
    PUSH EBX
native_004710c0:
    SUB ESP,0x108
native_004710c6:
    MOV EBX,ECX
native_004710c8:
    MOV EBP,dword ptr [ESP + 0x11c]
native_004710cf:
    MOV EAX,dword ptr [EBX + 0x7c]
native_004710d2:
    CMP EAX,0x3
native_004710d5:
    JL native_00471a59
native_004710db:
    FLD dword ptr [preparationConstant008fa98c]
native_004710e1:
    XOR EDX,EDX
native_004710e3:
    XOR EAX,EAX
native_004710e5:
    FLD dword ptr [preparationConstant008fa98c]
native_004710eb:
    CMP dword ptr [EBX + 0x7c],0x0
native_004710ef:
    MOV dword ptr [EBX + 0xdc],EDX
native_004710f5:
    JLE native_00471116
native_004710f7:
    MOV ECX,dword ptr [EBX + 0x80]
native_004710fd:
    MOV ESI,dword ptr [ECX + EAX*0x4]
native_00471100:
    ADD ESI,ESI
native_00471102:
    ADD ESI,ESI
native_00471104:
    ADD ESI,ESI
native_00471106:
    INC EAX
native_00471107:
    FADD dword ptr [EBP + ESI*0x8 + 0x38]
native_0047110b:
    CMP EAX,dword ptr [EBX + 0x7c]
native_0047110e:
    FST dword ptr [EBX + 0xdc]
native_00471114:
    JL native_004710f7
native_00471116:
    FCOM ST(1)
native_00471118:
    FNSTSW AX
native_0047111a:
    SAHF
native_0047111b:
    JZ native_00471a4c
native_00471121:
    FDIVR dword ptr [preparationConstant008fa990]
native_00471127:
    FSTP dword ptr [EBX + 0xe0]
native_0047112d:
    MOV ESI,dword ptr [EBX + 0x80]
native_00471133:
    MOV EDX,dword ptr [ESI]
native_00471135:
    ADD EDX,EDX
native_00471137:
    ADD EDX,EDX
native_00471139:
    ADD EDX,EDX
native_0047113b:
    MOV EDI,dword ptr [ESI + 0x4]
native_0047113e:
    FLD dword ptr [EBP + EDX*0x8 + 0x20]
native_00471142:
    ADD EDI,EDI
native_00471144:
    ADD EDI,EDI
native_00471146:
    FST dword ptr [ESP + 0x8]
native_0047114a:
    ADD EDI,EDI
native_0047114c:
    FLD dword ptr [EBP + EDX*0x8 + 0x24]
native_00471150:
    FST dword ptr [ESP + 0xc]
native_00471154:
    FLD dword ptr [EBP + EDX*0x8 + 0x28]
native_00471158:
    FST dword ptr [ESP + 0x10]
native_0047115c:
    FLD dword ptr [EBP + EDI*0x8 + 0x20]
native_00471160:
    FSUBRP ST(3), ST(0)
native_00471162:
    FLD dword ptr [EBP + EDI*0x8 + 0x24]
native_00471166:
    FSUBRP ST(2), ST(0)
native_00471168:
    FLD ST(1)
native_0047116a:
    FLD dword ptr [EBP + EDI*0x8 + 0x28]
native_0047116e:
    FSUBRP ST(2), ST(0)
native_00471170:
    FLD ST(3)
native_00471172:
    FMUL st(0), ST(0)
native_00471174:
    FXCH ST(1)
native_00471176:
    FMUL st(0), ST(0)
native_00471178:
    FADDP ST(1), ST(0)
native_0047117a:
    FLD ST(1)
native_0047117c:
    FMUL st(0), ST(0)
native_0047117e:
    FADDP ST(1), ST(0)
native_00471180:
    FSQRT
native_00471182:
    FCOM ST(4)
native_00471184:
    FNSTSW AX
native_00471186:
    SAHF
native_00471187:
    JZ native_00471a2f
native_0047118d:
    FSTP ST(4)
native_0047118f:
    FXCH ST(2)
native_00471191:
    FDIV st(0), ST(3)
native_00471193:
    FXCH ST(1)
native_00471195:
    FDIV st(0), ST(3)
native_00471197:
    FXCH ST(3)
native_00471199:
    FDIVP ST(2), ST(0)
native_0047119b:
    MOV ECX,0x2
native_004711a0:
    MOV EDX,dword ptr [ESI + 0x8]
native_004711a3:
    LEA EAX,[EDX + EDX*0x1]
native_004711a6:
    ADD EAX,EAX
native_004711a8:
    ADD EAX,EAX
native_004711aa:
    FLD ST(0)
native_004711ac:
    FLD dword ptr [EBP + EAX*0x8 + 0x20]
native_004711b0:
    FLD ST(4)
native_004711b2:
    MOV EDI,dword ptr [EBX + 0x7c]
native_004711b5:
    FXCH ST(1)
native_004711b7:
    FSUB dword ptr [ESP + 0x8]
native_004711bb:
    FMUL ST(2), ST(0)
native_004711bd:
    FMUL st(0), ST(0)
native_004711bf:
    FLD dword ptr [EBP + EAX*0x8 + 0x24]
native_004711c3:
    CMP EDI,0x3
native_004711c6:
    FSUB dword ptr [ESP + 0xc]
native_004711ca:
    FMUL ST(2), ST(0)
native_004711cc:
    FXCH ST(2)
native_004711ce:
    FADDP ST(3), ST(0)
native_004711d0:
    FLD dword ptr [EBP + EAX*0x8 + 0x28]
native_004711d4:
    FLD ST(5)
native_004711d6:
    FXCH ST(3)
native_004711d8:
    FMUL st(0), ST(0)
native_004711da:
    FXCH ST(1)
native_004711dc:
    FSUB dword ptr [ESP + 0x10]
native_004711e0:
    FMUL ST(3), ST(0)
native_004711e2:
    FXCH ST(3)
native_004711e4:
    FADDP ST(4), ST(0)
native_004711e6:
    FADDP ST(1), ST(0)
native_004711e8:
    FXCH ST(1)
native_004711ea:
    FMUL st(0), ST(0)
native_004711ec:
    FADDP ST(1), ST(0)
native_004711ee:
    FXCH ST(1)
native_004711f0:
    FMUL st(0), ST(0)
native_004711f2:
    FSUBP ST(1), ST(0)
native_004711f4:
    MOV EAX,0x3
native_004711f9:
    JLE native_00471a93
native_004711ff:
    MOV dword ptr [ESP],EBX
native_00471202:
    MOV EBX,EAX
native_00471204:
    FXCH ST(1)
native_00471206:
    FSTP dword ptr [ESP + 0x4]
native_0047120a:
    MOV EAX,dword ptr [ESI + EBX*0x4]
native_0047120d:
    ADD EAX,EAX
native_0047120f:
    ADD EAX,EAX
native_00471211:
    ADD EAX,EAX
native_00471213:
    FLD ST(2)
native_00471215:
    FLD dword ptr [EBP + EAX*0x8 + 0x20]
native_00471219:
    FSUB dword ptr [ESP + 0x8]
native_0047121d:
    FLD dword ptr [EBP + EAX*0x8 + 0x24]
native_00471221:
    FSUB dword ptr [ESP + 0xc]
native_00471225:
    FLD dword ptr [EBP + EAX*0x8 + 0x28]
native_00471229:
    FXCH ST(1)
native_0047122b:
    FMUL ST(3), ST(0)
native_0047122d:
    FMUL st(0), ST(0)
native_0047122f:
    FXCH ST(1)
native_00471231:
    FSUB dword ptr [ESP + 0x10]
native_00471235:
    FLD dword ptr [ESP + 0x4]
native_00471239:
    FMUL st(0), ST(3)
native_0047123b:
    FADDP ST(4), ST(0)
native_0047123d:
    FLD ST(5)
native_0047123f:
    FMUL st(0), ST(1)
native_00471241:
    FADDP ST(4), ST(0)
native_00471243:
    FXCH ST(2)
native_00471245:
    FMUL st(0), ST(0)
native_00471247:
    FADDP ST(1), ST(0)
native_00471249:
    FXCH ST(1)
native_0047124b:
    FMUL st(0), ST(0)
native_0047124d:
    FADDP ST(1), ST(0)
native_0047124f:
    FXCH ST(1)
native_00471251:
    FMUL st(0), ST(0)
native_00471253:
    FSUBP ST(1), ST(0)
native_00471255:
    FCOM ST(1)
native_00471257:
    FNSTSW AX
native_00471259:
    SAHF
native_0047125a:
    JBE native_00471260
native_0047125c:
    FST ST(1)
native_0047125e:
    MOV ECX,EBX
native_00471260:
    FSTP ST(0)
native_00471262:
    INC EBX
native_00471263:
    CMP EBX,EDI
native_00471265:
    JL native_0047120a
native_00471267:
    FSTP ST(0)
native_00471269:
    FSTP ST(0)
native_0047126b:
    FSTP ST(0)
native_0047126d:
    MOV EBX,dword ptr [ESP]
native_00471270:
    MOV EAX,dword ptr [ESI + ECX*0x4]
native_00471273:
    MOV dword ptr [ESI + 0x8],EAX
native_00471276:
    MOV ESI,dword ptr [EBX + 0x80]
native_0047127c:
    MOV dword ptr [ESI + ECX*0x4],EDX
native_0047127f:
    LEA EDX,[ESP + 0x78]
native_00471283:
    MOV ECX,EBX
native_00471285:
    PUSH EBP
native_00471286:
    PUSH EDX
native_00471287:
    CALL VehicleBodyTransform
native_0047128c:
    FLD dword ptr [ESP + 0x88]
native_00471293:
    XOR ECX,ECX
native_00471295:
    CMP dword ptr [EBX + 0x8c],0x0
native_0047129c:
    FLD dword ptr [ESP + 0x78]
native_004712a0:
    FMUL st(0), ST(1)
native_004712a2:
    FST dword ptr [ESP + 0x10]
native_004712a6:
    FLD dword ptr [ESP + 0x7c]
native_004712aa:
    FLD ST(0)
native_004712ac:
    FMUL dword ptr [ESP + 0x8c]
native_004712b3:
    FST dword ptr [ESP + 0xc]
native_004712b7:
    FLD dword ptr [ESP + 0x84]
native_004712be:
    FLD ST(0)
native_004712c0:
    FMUL dword ptr [ESP + 0x94]
native_004712c7:
    FST dword ptr [ESP + 0x8]
native_004712cb:
    FLD dword ptr [ESP + 0x98]
native_004712d2:
    FMULP ST(5), ST(0)
native_004712d4:
    FLD dword ptr [ESP + 0x90]
native_004712db:
    FLD ST(0)
native_004712dd:
    FMULP ST(4), ST(0)
native_004712df:
    FXCH ST(3)
native_004712e1:
    FADDP ST(5), ST(0)
native_004712e3:
    FLD dword ptr [ESP + 0x80]
native_004712ea:
    FLD ST(0)
native_004712ec:
    FMULP ST(2), ST(0)
native_004712ee:
    FXCH ST(1)
native_004712f0:
    FADDP ST(5), ST(0)
native_004712f2:
    FMUL st(0), ST(5)
native_004712f4:
    FMULP ST(2), ST(0)
native_004712f6:
    FXCH ST(1)
native_004712f8:
    FSUBP ST(3), ST(0)
native_004712fa:
    FLD ST(1)
native_004712fc:
    FMULP ST(1), ST(0)
native_004712fe:
    FLD ST(3)
native_00471300:
    FLD dword ptr [ESP + 0x98]
native_00471307:
    FMUL ST(2), ST(0)
native_00471309:
    FXCH ST(2)
native_0047130b:
    FSUBP ST(4), ST(0)
native_0047130d:
    FLD dword ptr [ESP + 0x8c]
native_00471314:
    FLD ST(0)
native_00471316:
    FXCH ST(2)
native_00471318:
    FMUL st(0), ST(3)
native_0047131a:
    FLD dword ptr [ESP + 0x94]
native_00471321:
    FMUL ST(3), ST(0)
native_00471323:
    FXCH ST(5)
native_00471325:
    FCHS
native_00471327:
    FXCH ST(3)
native_00471329:
    FMUL dword ptr [ESP + 0x78]
native_0047132d:
    FSUBP ST(6), ST(0)
native_0047132f:
    FLD ST(4)
native_00471331:
    FMUL st(0), ST(2)
native_00471333:
    FSUBP ST(1), ST(0)
native_00471335:
    FDIV st(0), ST(5)
native_00471337:
    FSTP dword ptr [ESP + 0x4]
native_0047133b:
    FXCH ST(1)
native_0047133d:
    FMUL st(0), ST(2)
native_0047133f:
    FLD dword ptr [ESP + 0x80]
native_00471346:
    FMUL ST(4), ST(0)
native_00471348:
    FXCH ST(4)
native_0047134a:
    FADDP ST(1), ST(0)
native_0047134c:
    FDIV st(0), ST(4)
native_0047134e:
    FXCH ST(3)
native_00471350:
    FMUL ST(5), ST(0)
native_00471352:
    FXCH ST(3)
native_00471354:
    FSTP dword ptr [ESP + 0x14]
native_00471358:
    FLD dword ptr [ESP + 0xc]
native_0047135c:
    FSUBRP ST(5), ST(0)
native_0047135e:
    FXCH ST(3)
native_00471360:
    FDIV ST(4), ST(0)
native_00471362:
    FXCH ST(4)
native_00471364:
    FSTP dword ptr [ESP + 0xc]
native_00471368:
    FLD dword ptr [ESP + 0x84]
native_0047136f:
    FLD ST(0)
native_00471371:
    FCHS
native_00471373:
    FMUL st(0), ST(2)
native_00471375:
    FLD dword ptr [ESP + 0x90]
native_0047137c:
    FLD ST(0)
native_0047137e:
    FMUL st(0), ST(6)
native_00471380:
    FADDP ST(2), ST(0)
native_00471382:
    FXCH ST(1)
native_00471384:
    FDIV st(0), ST(6)
native_00471386:
    FLD ST(1)
native_00471388:
    FXCH ST(1)
native_0047138a:
    FSTP dword ptr [ESP + 0x18]
native_0047138e:
    FMUL st(0), ST(4)
native_00471390:
    FXCH ST(2)
native_00471392:
    FMUL ST(4), ST(0)
native_00471394:
    FLD dword ptr [ESP + 0x78]
native_00471398:
    FMUL ST(4), ST(0)
native_0047139a:
    FXCH ST(3)
native_0047139c:
    FSUBP ST(4), ST(0)
native_0047139e:
    FXCH ST(3)
native_004713a0:
    FDIV st(0), ST(6)
native_004713a2:
    FXCH ST(2)
native_004713a4:
    FCHS
native_004713a6:
    FMUL ST(5), ST(0)
native_004713a8:
    FXCH ST(2)
native_004713aa:
    FST dword ptr [ESP + 0x1c]
native_004713ae:
    FXCH ST(4)
native_004713b0:
    FADDP ST(5), ST(0)
native_004713b2:
    FXCH ST(4)
native_004713b4:
    FDIV st(0), ST(5)
native_004713b6:
    FSTP dword ptr [ESP + 0x20]
native_004713ba:
    FLD dword ptr [ESP + 0x88]
native_004713c1:
    FMUL st(0), ST(4)
native_004713c3:
    FLD dword ptr [ESP + 0x8]
native_004713c7:
    FSUBRP ST(1), ST(0)
native_004713c9:
    FDIV st(0), ST(5)
native_004713cb:
    FST dword ptr [ESP + 0x8]
native_004713cf:
    FXCH ST(1)
native_004713d1:
    FMUL dword ptr [ESP + 0x94]
native_004713d8:
    FLD dword ptr [ESP + 0x7c]
native_004713dc:
    FMUL ST(5), ST(0)
native_004713de:
    FXCH ST(5)
native_004713e0:
    FADDP ST(1), ST(0)
native_004713e2:
    FDIV st(0), ST(5)
native_004713e4:
    FXCH ST(4)
native_004713e6:
    FMULP ST(2), ST(0)
native_004713e8:
    FXCH ST(3)
native_004713ea:
    FST dword ptr [ESP + 0x24]
native_004713ee:
    FLD dword ptr [ESP + 0x10]
native_004713f2:
    FSUBRP ST(2), ST(0)
native_004713f4:
    FXCH ST(4)
native_004713f6:
    FDIVP ST(1), ST(0)
native_004713f8:
    FST dword ptr [ESP + 0x10]
native_004713fc:
    FLD dword ptr [ESP + 0xa4]
native_00471403:
    FCHS
native_00471405:
    FLD ST(0)
native_00471407:
    FMULP ST(4), ST(0)
native_00471409:
    FLD dword ptr [ESP + 0xa0]
native_00471410:
    FCHS
native_00471412:
    FLD ST(0)
native_00471414:
    FLD dword ptr [ESP + 0x18]
native_00471418:
    FMUL ST(1), ST(0)
native_0047141a:
    FXCH ST(1)
native_0047141c:
    FADDP ST(6), ST(0)
native_0047141e:
    FLD dword ptr [ESP + 0x4]
native_00471422:
    FCHS
native_00471424:
    FMUL dword ptr [ESP + 0x9c]
native_0047142b:
    FADDP ST(6), ST(0)
native_0047142d:
    FLD ST(2)
native_0047142f:
    FMULP ST(7), ST(0)
native_00471431:
    FLD ST(1)
native_00471433:
    FMULP ST(5), ST(0)
native_00471435:
    FXCH ST(4)
native_00471437:
    FADDP ST(6), ST(0)
native_00471439:
    FXCH ST(2)
native_0047143b:
    FMULP ST(1), ST(0)
native_0047143d:
    FLD dword ptr [ESP + 0x14]
native_00471441:
    FCHS
native_00471443:
    FMUL dword ptr [ESP + 0x9c]
native_0047144a:
    FADDP ST(5), ST(0)
native_0047144c:
    FXCH ST(4)
native_0047144e:
    FSTP dword ptr [ESP + 0x28]
native_00471452:
    FMUL dword ptr [ESP + 0x20]
native_00471456:
    FADDP ST(3), ST(0)
native_00471458:
    FLD dword ptr [ESP + 0xc]
native_0047145c:
    FCHS
native_0047145e:
    FMUL dword ptr [ESP + 0x9c]
native_00471465:
    FADDP ST(3), ST(0)
native_00471467:
    FXCH ST(2)
native_00471469:
    FSTP dword ptr [ESP + 0x2c]
native_0047146d:
    FLD dword ptr [EBX + 0x48]
native_00471470:
    FLD ST(0)
native_00471472:
    FLD dword ptr [ESP + 0x8]
native_00471476:
    FMUL ST(1), ST(0)
native_00471478:
    FLD dword ptr [EBX + 0x44]
native_0047147b:
    FLD ST(0)
native_0047147d:
    FMUL st(0), ST(6)
native_0047147f:
    FADDP ST(3), ST(0)
native_00471481:
    FLD dword ptr [EBX + 0x40]
native_00471484:
    FLD dword ptr [ESP + 0x4]
native_00471488:
    FMUL ST(1), ST(0)
native_0047148a:
    FXCH ST(1)
native_0047148c:
    FADDP ST(4), ST(0)
native_0047148e:
    FXCH ST(3)
native_00471490:
    FSTP dword ptr [ESP + 0x30]
native_00471494:
    MOV EAX,dword ptr [ESP + 0x30]
native_00471498:
    FLD dword ptr [EBX + 0x54]
native_0047149b:
    FMUL st(0), ST(2)
native_0047149d:
    FLD dword ptr [EBX + 0x50]
native_004714a0:
    FMUL st(0), ST(7)
native_004714a2:
    FADDP ST(1), ST(0)
native_004714a4:
    FLD dword ptr [EBX + 0x4c]
native_004714a7:
    FMUL st(0), ST(4)
native_004714a9:
    FADDP ST(1), ST(0)
native_004714ab:
    FSTP dword ptr [ESP + 0x3c]
native_004714af:
    MOV ESI,dword ptr [ESP + 0x3c]
native_004714b3:
    FLD dword ptr [EBX + 0x60]
native_004714b6:
    FMUL st(0), ST(2)
native_004714b8:
    FLD dword ptr [EBX + 0x5c]
native_004714bb:
    FMUL st(0), ST(7)
native_004714bd:
    FADDP ST(1), ST(0)
native_004714bf:
    FLD dword ptr [EBX + 0x58]
native_004714c2:
    FMUL st(0), ST(4)
native_004714c4:
    FADDP ST(1), ST(0)
native_004714c6:
    FSTP dword ptr [ESP + 0x48]
native_004714ca:
    FLD dword ptr [EBX + 0x6c]
native_004714cd:
    FLD dword ptr [EBX + 0x64]
native_004714d0:
    FXCH ST(1)
native_004714d2:
    FMUL ST(3), ST(0)
native_004714d4:
    FXCH ST(3)
native_004714d6:
    FADDP ST(6), ST(0)
native_004714d8:
    FLD dword ptr [EBX + 0x68]
native_004714db:
    FMUL ST(7), ST(0)
native_004714dd:
    FXCH ST(7)
native_004714df:
    FADDP ST(6), ST(0)
native_004714e1:
    FMUL ST(3), ST(0)
native_004714e3:
    FXCH ST(3)
native_004714e5:
    FADDP ST(5), ST(0)
native_004714e7:
    FXCH ST(4)
native_004714e9:
    FSTP dword ptr [ESP + 0x54]
native_004714ed:
    FLD dword ptr [ESP + 0x24]
native_004714f1:
    FMUL ST(3), ST(0)
native_004714f3:
    FLD dword ptr [ESP + 0x1c]
native_004714f7:
    FMUL ST(5), ST(0)
native_004714f9:
    FXCH ST(5)
native_004714fb:
    FADDP ST(4), ST(0)
native_004714fd:
    FLD dword ptr [EBX + 0x40]
native_00471500:
    FLD dword ptr [ESP + 0x14]
native_00471504:
    FMUL ST(1), ST(0)
native_00471506:
    FXCH ST(1)
native_00471508:
    FADDP ST(5), ST(0)
native_0047150a:
    FXCH ST(4)
native_0047150c:
    FSTP dword ptr [ESP + 0x34]
native_00471510:
    MOV EDX,dword ptr [ESP + 0x34]
native_00471514:
    FLD dword ptr [EBX + 0x54]
native_00471517:
    FMUL st(0), ST(1)
native_00471519:
    FLD dword ptr [EBX + 0x50]
native_0047151c:
    FMUL st(0), ST(6)
native_0047151e:
    FADDP ST(1), ST(0)
native_00471520:
    FLD dword ptr [EBX + 0x4c]
native_00471523:
    FMUL st(0), ST(5)
native_00471525:
    FADDP ST(1), ST(0)
native_00471527:
    FSTP dword ptr [ESP + 0x40]
native_0047152b:
    MOV EDI,dword ptr [ESP + 0x40]
native_0047152f:
    FLD dword ptr [EBX + 0x60]
native_00471532:
    FMUL st(0), ST(1)
native_00471534:
    FXCH ST(1)
native_00471536:
    FMUL st(0), ST(2)
native_00471538:
    FLD dword ptr [EBX + 0x5c]
native_0047153b:
    FMUL st(0), ST(6)
native_0047153d:
    FADDP ST(2), ST(0)
native_0047153f:
    FLD dword ptr [EBX + 0x58]
native_00471542:
    FMUL st(0), ST(5)
native_00471544:
    FADDP ST(2), ST(0)
native_00471546:
    FXCH ST(1)
native_00471548:
    FSTP dword ptr [ESP + 0x4c]
native_0047154c:
    FXCH ST(4)
native_0047154e:
    FMUL st(0), ST(5)
native_00471550:
    FXCH ST(2)
native_00471552:
    FMUL ST(3), ST(0)
native_00471554:
    FLD dword ptr [ESP + 0x28]
native_00471558:
    FADDP ST(5), ST(0)
native_0047155a:
    FXCH ST(2)
native_0047155c:
    FADDP ST(4), ST(0)
native_0047155e:
    FXCH ST(2)
native_00471560:
    FADDP ST(3), ST(0)
native_00471562:
    FXCH ST(2)
native_00471564:
    FSTP dword ptr [ESP + 0x58]
native_00471568:
    FLD dword ptr [EBX + 0x48]
native_0047156b:
    FLD dword ptr [ESP + 0x10]
native_0047156f:
    FMUL ST(1), ST(0)
native_00471571:
    FMUL ST(2), ST(0)
native_00471573:
    FLD dword ptr [EBX + 0x44]
native_00471576:
    FLD dword ptr [ESP + 0x20]
native_0047157a:
    FMUL ST(1), ST(0)
native_0047157c:
    FXCH ST(1)
native_0047157e:
    FADDP ST(3), ST(0)
native_00471580:
    FMUL ST(5), ST(0)
native_00471582:
    FLD dword ptr [EBX + 0x40]
native_00471585:
    FLD dword ptr [ESP + 0xc]
native_00471589:
    FMUL ST(1), ST(0)
native_0047158b:
    FXCH ST(1)
native_0047158d:
    FADDP ST(4), ST(0)
native_0047158f:
    FMUL ST(5), ST(0)
native_00471591:
    FXCH ST(3)
native_00471593:
    FSTP dword ptr [ESP + 0x38]
native_00471597:
    MOV EBP,dword ptr [ESP + 0x38]
native_0047159b:
    FLD dword ptr [EBX + 0x54]
native_0047159e:
    FMUL st(0), ST(2)
native_004715a0:
    FLD dword ptr [EBX + 0x50]
native_004715a3:
    FMUL st(0), ST(2)
native_004715a5:
    FADDP ST(1), ST(0)
native_004715a7:
    FLD dword ptr [EBX + 0x4c]
native_004715aa:
    FMUL st(0), ST(4)
native_004715ac:
    FADDP ST(1), ST(0)
native_004715ae:
    FSTP dword ptr [ESP + 0x44]
native_004715b2:
    FLD dword ptr [EBX + 0x60]
native_004715b5:
    FMULP ST(2), ST(0)
native_004715b7:
    FLD dword ptr [EBX + 0x5c]
native_004715ba:
    FMULP ST(1), ST(0)
native_004715bc:
    FADDP ST(1), ST(0)
native_004715be:
    FLD dword ptr [EBX + 0x58]
native_004715c1:
    FMULP ST(2), ST(0)
native_004715c3:
    FADDP ST(1), ST(0)
native_004715c5:
    FSTP dword ptr [ESP + 0x50]
native_004715c9:
    FLD dword ptr [ESP + 0x2c]
native_004715cd:
    FADDP ST(1), ST(0)
native_004715cf:
    FADDP ST(2), ST(0)
native_004715d1:
    FADDP ST(1), ST(0)
native_004715d3:
    FSTP dword ptr [ESP + 0x5c]
native_004715d7:
    MOV dword ptr [EBX + 0xa8],EAX
native_004715dd:
    MOV dword ptr [EBX + 0xac],EDX
native_004715e3:
    MOV EAX,dword ptr [ESP + 0x44]
native_004715e7:
    MOV dword ptr [EBX + 0xb0],EBP
native_004715ed:
    MOV dword ptr [EBX + 0xb4],ESI
native_004715f3:
    MOV dword ptr [EBX + 0xb8],EDI
native_004715f9:
    MOV dword ptr [EBX + 0xbc],EAX
native_004715ff:
    MOV EAX,dword ptr [ESP + 0x48]
native_00471603:
    MOV dword ptr [EBX + 0xc0],EAX
native_00471609:
    MOV EAX,dword ptr [ESP + 0x4c]
native_0047160d:
    MOV dword ptr [EBX + 0xc4],EAX
native_00471613:
    MOV EAX,dword ptr [ESP + 0x50]
native_00471617:
    MOV dword ptr [EBX + 0xc8],EAX
native_0047161d:
    MOV EAX,dword ptr [ESP + 0x54]
native_00471621:
    MOV dword ptr [EBX + 0xcc],EAX
native_00471627:
    MOV EAX,dword ptr [ESP + 0x58]
native_0047162b:
    MOV dword ptr [EBX + 0xd0],EAX
native_00471631:
    MOV EAX,dword ptr [ESP + 0x5c]
native_00471635:
    MOV dword ptr [EBX + 0xd4],EAX
native_0047163b:
    MOV EAX,0x7f7fffff
native_00471640:
    MOV dword ptr [ESP + 0x6c],EAX
native_00471644:
    MOV dword ptr [ESP + 0x70],EAX
native_00471648:
    MOV dword ptr [ESP + 0x74],EAX
native_0047164c:
    MOV dword ptr [EBX + 0xe8],0x7f7fffff
native_00471656:
    MOV EAX,0xff7fffff
native_0047165b:
    MOV dword ptr [EBX + 0xec],0x7f7fffff
native_00471665:
    MOV dword ptr [EBX + 0xf0],0x7f7fffff
native_0047166f:
    MOV dword ptr [ESP + 0x60],EAX
native_00471673:
    MOV dword ptr [ESP + 0x64],EAX
native_00471677:
    MOV dword ptr [ESP + 0x68],EAX
native_0047167b:
    MOV dword ptr [EBX + 0xf4],0xff7fffff
native_00471685:
    MOV dword ptr [EBX + 0xf8],0xff7fffff
native_0047168f:
    MOV dword ptr [EBX + 0xfc],0xff7fffff
native_00471699:
    JLE native_00471a22
native_0047169f:
    FLD dword ptr [preparationConstant008fa99c]
native_004716a5:
    LEA EDX,[ECX + ECX*0x4]
native_004716a8:
    ADD EDX,EDX
native_004716aa:
    FLD dword ptr [preparationConstant008fa9a0]
native_004716b0:
    ADD EDX,EDX
native_004716b2:
    SUB EDX,ECX
native_004716b4:
    ADD EDX,EDX
native_004716b6:
    ADD EDX,EDX
native_004716b8:
    ADD EDX,EDX
native_004716ba:
    FSTP ST(0)
native_004716bc:
    MOV EBP,dword ptr [EBX + 0x90]
native_004716c2:
    FLD dword ptr [EDX + EBP*0x1]
native_004716c5:
    FLD dword ptr [EDX + EBP*0x1 + 0x4]
native_004716c9:
    FLD ST(1)
native_004716cb:
    FLD ST(1)
native_004716cd:
    FLD dword ptr [EDX + EBP*0x1 + 0x8]
native_004716d1:
    FLD ST(0)
native_004716d3:
    FLD dword ptr [EDX + EBP*0x1 + 0x60]
native_004716d7:
    FMUL st(0), ST(7)
native_004716d9:
    FMUL dword ptr [preparationConstant008fa9a0]
native_004716df:
    FSUB ST(4), ST(0)
native_004716e1:
    FSUB ST(3), ST(0)
native_004716e3:
    FSUB ST(1), ST(0)
native_004716e5:
    FADD ST(6), ST(0)
native_004716e7:
    FADD ST(5), ST(0)
native_004716e9:
    FXCH ST(4)
native_004716eb:
    FST dword ptr [ESP + 0xfc]
native_004716f2:
    MOV ESI,dword ptr [ESP + 0xfc]
native_004716f9:
    FXCH ST(4)
native_004716fb:
    FADDP ST(2), ST(0)
native_004716fd:
    FXCH ST(2)
native_004716ff:
    FSTP dword ptr [ESP + 0x100]
native_00471706:
    MOV EDI,dword ptr [ESP + 0x100]
native_0047170d:
    FXCH ST(1)
native_0047170f:
    FSTP dword ptr [ESP + 0x104]
native_00471716:
    MOV EAX,dword ptr [ESP + 0x104]
native_0047171d:
    MOV dword ptr [ESP + 0xc0],ESI
native_00471724:
    MOV dword ptr [ESP + 0xc4],EDI
native_0047172b:
    MOV dword ptr [ESP + 0xc8],EAX
native_00471732:
    FXCH ST(3)
native_00471734:
    FST dword ptr [ESP + 0xf0]
native_0047173b:
    FXCH ST(2)
native_0047173d:
    FSTP dword ptr [ESP + 0xf4]
native_00471744:
    MOV EAX,dword ptr [ESP + 0xf0]
native_0047174b:
    FXCH ST(2)
native_0047174d:
    FSTP dword ptr [ESP + 0xf8]
native_00471754:
    MOV dword ptr [ESP + 0xcc],EAX
native_0047175b:
    MOV EAX,dword ptr [ESP + 0xf4]
native_00471762:
    MOV dword ptr [ESP + 0xd0],EAX
native_00471769:
    MOV EAX,dword ptr [ESP + 0xf8]
native_00471770:
    MOV dword ptr [ESP + 0xd4],EAX
native_00471777:
    FCOMP ST(1)
native_00471779:
    FNSTSW AX
native_0047177b:
    SAHF
native_0047177c:
    JC native_004717a4
native_0047177e:
    FLD dword ptr [ESP + 0xc4]
native_00471785:
    FCOMP dword ptr [ESP + 0xd0]
native_0047178c:
    FNSTSW AX
native_0047178e:
    SAHF
native_0047178f:
    JA native_004717a4
native_00471791:
    FLD dword ptr [ESP + 0xc8]
native_00471798:
    FCOMP dword ptr [ESP + 0xd4]
native_0047179f:
    FNSTSW AX
native_004717a1:
    SAHF
native_004717a2:
    JBE native_004717ab
native_004717a4:
    MOV EAX,0x1
native_004717a9:
    JMP native_004717ad
native_004717ab:
    XOR EAX,EAX
native_004717ad:
    TEST EAX,EAX
native_004717af:
    JNZ native_00471862
native_004717b5:
    FLD dword ptr [EBX + 0xe8]
native_004717bb:
    FCOM ST(1)
native_004717bd:
    FNSTSW AX
native_004717bf:
    SAHF
native_004717c0:
    JA native_004717c4
native_004717c2:
    FST ST(1)
native_004717c4:
    FSTP ST(0)
native_004717c6:
    FSTP dword ptr [EBX + 0xe8]
native_004717cc:
    FLD dword ptr [ESP + 0xcc]
native_004717d3:
    FLD dword ptr [EBX + 0xf4]
native_004717d9:
    FCOM ST(1)
native_004717db:
    FNSTSW AX
native_004717dd:
    SAHF
native_004717de:
    JC native_004717e2
native_004717e0:
    FST ST(1)
native_004717e2:
    FSTP ST(0)
native_004717e4:
    FSTP dword ptr [EBX + 0xf4]
native_004717ea:
    FLD dword ptr [ESP + 0xc4]
native_004717f1:
    FLD dword ptr [EBX + 0xec]
native_004717f7:
    FCOM ST(1)
native_004717f9:
    FNSTSW AX
native_004717fb:
    SAHF
native_004717fc:
    JA native_00471800
native_004717fe:
    FST ST(1)
native_00471800:
    FSTP ST(0)
native_00471802:
    FSTP dword ptr [EBX + 0xec]
native_00471808:
    FLD dword ptr [ESP + 0xd0]
native_0047180f:
    FLD dword ptr [EBX + 0xf8]
native_00471815:
    FCOM ST(1)
native_00471817:
    FNSTSW AX
native_00471819:
    SAHF
native_0047181a:
    JC native_0047181e
native_0047181c:
    FST ST(1)
native_0047181e:
    FSTP ST(0)
native_00471820:
    FSTP dword ptr [EBX + 0xf8]
native_00471826:
    FLD dword ptr [ESP + 0xc8]
native_0047182d:
    FLD dword ptr [EBX + 0xf0]
native_00471833:
    FCOM ST(1)
native_00471835:
    FNSTSW AX
native_00471837:
    SAHF
native_00471838:
    JA native_0047183c
native_0047183a:
    FST ST(1)
native_0047183c:
    FSTP ST(0)
native_0047183e:
    FSTP dword ptr [EBX + 0xf0]
native_00471844:
    FLD dword ptr [ESP + 0xd4]
native_0047184b:
    FLD dword ptr [EBX + 0xfc]
native_00471851:
    FCOM ST(1)
native_00471853:
    FNSTSW AX
native_00471855:
    SAHF
native_00471856:
    JC native_0047185a
native_00471858:
    FST ST(1)
native_0047185a:
    FXCH ST(1)
native_0047185c:
    FSTP dword ptr [EBX + 0xfc]
native_00471862:
    FSTP ST(0)
native_00471864:
    MOV EBP,dword ptr [EBX + 0x90]
native_0047186a:
    FLD dword ptr [EDX + EBP*0x1 + 0xc]
native_0047186e:
    FLD dword ptr [EDX + EBP*0x1 + 0x10]
native_00471872:
    FLD ST(1)
native_00471874:
    FLD ST(1)
native_00471876:
    FLD dword ptr [EDX + EBP*0x1 + 0x14]
native_0047187a:
    FLD ST(0)
native_0047187c:
    FLD dword ptr [EDX + EBP*0x1 + 0x60]
native_00471880:
    FMUL st(0), ST(7)
native_00471882:
    FMUL dword ptr [preparationConstant008fa9a0]
native_00471888:
    FSUB ST(4), ST(0)
native_0047188a:
    FSUB ST(3), ST(0)
native_0047188c:
    FSUB ST(1), ST(0)
native_0047188e:
    FADD ST(6), ST(0)
native_00471890:
    FADD ST(5), ST(0)
native_00471892:
    FXCH ST(4)
native_00471894:
    FST dword ptr [ESP + 0xe4]
native_0047189b:
    MOV ESI,dword ptr [ESP + 0xe4]
native_004718a2:
    FXCH ST(4)
native_004718a4:
    FADDP ST(2), ST(0)
native_004718a6:
    FXCH ST(2)
native_004718a8:
    FSTP dword ptr [ESP + 0xe8]
native_004718af:
    MOV EDI,dword ptr [ESP + 0xe8]
native_004718b6:
    FXCH ST(1)
native_004718b8:
    FSTP dword ptr [ESP + 0xec]
native_004718bf:
    MOV EAX,dword ptr [ESP + 0xec]
native_004718c6:
    MOV dword ptr [ESP + 0xa8],ESI
native_004718cd:
    MOV dword ptr [ESP + 0xac],EDI
native_004718d4:
    MOV dword ptr [ESP + 0xb0],EAX
native_004718db:
    FXCH ST(3)
native_004718dd:
    FST dword ptr [ESP + 0xd8]
native_004718e4:
    FXCH ST(2)
native_004718e6:
    FSTP dword ptr [ESP + 0xdc]
native_004718ed:
    MOV EAX,dword ptr [ESP + 0xd8]
native_004718f4:
    FXCH ST(2)
native_004718f6:
    FSTP dword ptr [ESP + 0xe0]
native_004718fd:
    MOV dword ptr [ESP + 0xb4],EAX
native_00471904:
    MOV EAX,dword ptr [ESP + 0xdc]
native_0047190b:
    MOV dword ptr [ESP + 0xb8],EAX
native_00471912:
    MOV EAX,dword ptr [ESP + 0xe0]
native_00471919:
    MOV dword ptr [ESP + 0xbc],EAX
native_00471920:
    FCOMP ST(1)
native_00471922:
    FNSTSW AX
native_00471924:
    SAHF
native_00471925:
    JC native_0047194d
native_00471927:
    FLD dword ptr [ESP + 0xac]
native_0047192e:
    FCOMP dword ptr [ESP + 0xb8]
native_00471935:
    FNSTSW AX
native_00471937:
    SAHF
native_00471938:
    JA native_0047194d
native_0047193a:
    FLD dword ptr [ESP + 0xb0]
native_00471941:
    FCOMP dword ptr [ESP + 0xbc]
native_00471948:
    FNSTSW AX
native_0047194a:
    SAHF
native_0047194b:
    JBE native_00471954
native_0047194d:
    MOV EAX,0x1
native_00471952:
    JMP native_00471956
native_00471954:
    XOR EAX,EAX
native_00471956:
    TEST EAX,EAX
native_00471958:
    JNZ native_00471a0b
native_0047195e:
    FLD dword ptr [EBX + 0xe8]
native_00471964:
    FCOM ST(1)
native_00471966:
    FNSTSW AX
native_00471968:
    SAHF
native_00471969:
    JA native_0047196d
native_0047196b:
    FST ST(1)
native_0047196d:
    FSTP ST(0)
native_0047196f:
    FSTP dword ptr [EBX + 0xe8]
native_00471975:
    FLD dword ptr [ESP + 0xb4]
native_0047197c:
    FLD dword ptr [EBX + 0xf4]
native_00471982:
    FCOM ST(1)
native_00471984:
    FNSTSW AX
native_00471986:
    SAHF
native_00471987:
    JC native_0047198b
native_00471989:
    FST ST(1)
native_0047198b:
    FSTP ST(0)
native_0047198d:
    FSTP dword ptr [EBX + 0xf4]
native_00471993:
    FLD dword ptr [ESP + 0xac]
native_0047199a:
    FLD dword ptr [EBX + 0xec]
native_004719a0:
    FCOM ST(1)
native_004719a2:
    FNSTSW AX
native_004719a4:
    SAHF
native_004719a5:
    JA native_004719a9
native_004719a7:
    FST ST(1)
native_004719a9:
    FSTP ST(0)
native_004719ab:
    FSTP dword ptr [EBX + 0xec]
native_004719b1:
    FLD dword ptr [ESP + 0xb8]
native_004719b8:
    FLD dword ptr [EBX + 0xf8]
native_004719be:
    FCOM ST(1)
native_004719c0:
    FNSTSW AX
native_004719c2:
    SAHF
native_004719c3:
    JC native_004719c7
native_004719c5:
    FST ST(1)
native_004719c7:
    FSTP ST(0)
native_004719c9:
    FSTP dword ptr [EBX + 0xf8]
native_004719cf:
    FLD dword ptr [ESP + 0xb0]
native_004719d6:
    FLD dword ptr [EBX + 0xf0]
native_004719dc:
    FCOM ST(1)
native_004719de:
    FNSTSW AX
native_004719e0:
    SAHF
native_004719e1:
    JA native_004719e5
native_004719e3:
    FST ST(1)
native_004719e5:
    FSTP ST(0)
native_004719e7:
    FSTP dword ptr [EBX + 0xf0]
native_004719ed:
    FLD dword ptr [ESP + 0xbc]
native_004719f4:
    FLD dword ptr [EBX + 0xfc]
native_004719fa:
    FCOM ST(1)
native_004719fc:
    FNSTSW AX
native_004719fe:
    SAHF
native_004719ff:
    JC native_00471a03
native_00471a01:
    FST ST(1)
native_00471a03:
    FXCH ST(1)
native_00471a05:
    FSTP dword ptr [EBX + 0xfc]
native_00471a0b:
    FSTP ST(0)
native_00471a0d:
    ADD EDX,0x98
native_00471a13:
    INC ECX
native_00471a14:
    CMP ECX,dword ptr [EBX + 0x8c]
native_00471a1a:
    JL native_004716bc
native_00471a20:
    FSTP ST(0)
native_00471a22:
    ADD ESP,0x108
native_00471a28:
    POP EBX
native_00471a29:
    POP EBP
native_00471a2a:
    POP ESI
native_00471a2b:
    POP EDI
native_00471a2c:
    RET 0x4
native_00471a2f:
    FSTP ST(3)
native_00471a31:
    FSTP ST(0)
native_00471a33:
    FSTP ST(0)
native_00471a35:
    FSTP ST(0)
native_00471a37:
    FLD dword ptr [preparationConstant008fa98c]
native_00471a3d:
    FLD dword ptr [preparationConstant008fa98c]
native_00471a43:
    FXCH ST(1)
native_00471a45:
    FXCH ST(2)
native_00471a47:
    JMP native_0047119b
native_00471a4c:
    FSTP ST(0)
native_00471a4e:
    MOV dword ptr [EBX + 0xe0],EDX
native_00471a54:
    JMP native_0047112d
native_00471a59:
    MOV ECX,offset preparationString009c7858
native_00471a5e:
    MOV EDX,0x8a
native_00471a63:
    CALL factoryDiagnosticContext
native_00471a68:
    MOV EAX,dword ptr [EBX + 0x7c]
native_00471a6b:
    MOV EDX,dword ptr [EBX + 0x8]
native_00471a6e:
    TEST EDX,EDX
native_00471a70:
    JZ native_00471a8c
native_00471a72:
    CMP dword ptr [EBX + 0x4],0x0
native_00471a76:
    JLE native_00471a8c
native_00471a78:
    PUSH EDX
native_00471a79:
    PUSH EAX
native_00471a7a:
    PUSH offset preparationString009c7874
native_00471a7f:
    CALL factoryDiagnosticFatal
native_00471a84:
    ADD ESP,0xc
native_00471a87:
    JMP native_004710db
native_00471a8c:
    MOV EDX,offset preparationString009bc520
native_00471a91:
    JMP native_00471a78
native_00471a93:
    FSTP ST(0)
native_00471a95:
    FSTP ST(1)
native_00471a97:
    FSTP ST(1)
native_00471a99:
    FSTP ST(0)
native_00471a9b:
    JMP native_00471270
