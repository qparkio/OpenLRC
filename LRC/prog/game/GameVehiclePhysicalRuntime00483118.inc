//Complete original00483118; recovery\native\output\garage_physical_lifecycle_tables\function_00483118.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00483118:
    PUSH EDI
physicalRuntime_00483119:
    PUSH ESI
physicalRuntime_0048311a:
    PUSH EBP
physicalRuntime_0048311b:
    PUSH EBX
physicalRuntime_0048311c:
    SUB ESP,0x64
physicalRuntime_0048311f:
    MOV EBX,ECX
physicalRuntime_00483121:
    MOV EDI,dword ptr [ESP + 0x8c]
physicalRuntime_00483128:
    MOV ESI,dword ptr [ESP + 0xac]
physicalRuntime_0048312f:
    MOV EBP,dword ptr [ESP + 0xb4]
physicalRuntime_00483136:
    MOV ECX,dword ptr [ESP + 0xb0]
physicalRuntime_0048313d:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_00483142:
    MOV EDX,EAX
physicalRuntime_00483144:
    FLD dword ptr [physicalRuntimeConstant008faae4]
physicalRuntime_0048314a:
    FST dword ptr [ESP + 0x24]
physicalRuntime_0048314e:
    FCOMP dword ptr [EDX + 0x2c]
physicalRuntime_00483151:
    FNSTSW AX
physicalRuntime_00483153:
    SAHF
physicalRuntime_00483154:
    JZ physicalRuntime_004836d5
physicalRuntime_0048315a:
    FLD dword ptr [ESI]
physicalRuntime_0048315c:
    FST dword ptr [ESP + 0x10]
physicalRuntime_00483160:
    FLD dword ptr [EDI]
physicalRuntime_00483162:
    FMUL ST(1), ST(0)
physicalRuntime_00483164:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_00483168:
    FLD dword ptr [ESI + 0x4]
physicalRuntime_0048316b:
    FST dword ptr [ESP + 0x14]
physicalRuntime_0048316f:
    FLD dword ptr [EDI + 0x4]
physicalRuntime_00483172:
    FMUL ST(1), ST(0)
physicalRuntime_00483174:
    FXCH ST(1)
physicalRuntime_00483176:
    FADDP ST(2), ST(0)
physicalRuntime_00483178:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0048317c:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_0048317f:
    FST dword ptr [ESP + 0x20]
physicalRuntime_00483183:
    FLD dword ptr [EDI + 0x8]
physicalRuntime_00483186:
    FMUL ST(1), ST(0)
physicalRuntime_00483188:
    FXCH ST(1)
physicalRuntime_0048318a:
    FADDP ST(2), ST(0)
physicalRuntime_0048318c:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_00483190:
    FST dword ptr [ESP + 0xc]
physicalRuntime_00483194:
    FCOMP dword ptr [ESP + 0x24]
physicalRuntime_00483198:
    FNSTSW AX
physicalRuntime_0048319a:
    SAHF
physicalRuntime_0048319b:
    JNC physicalRuntime_00483654
physicalRuntime_004831a1:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004831a5:
    TEST EBP,EBP
physicalRuntime_004831a7:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004831ab:
    FMUL st(0), ST(1)
physicalRuntime_004831ad:
    FST dword ptr [ESP + 0x18]
physicalRuntime_004831b1:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004831b5:
    FMUL st(0), ST(2)
physicalRuntime_004831b7:
    FST dword ptr [ESP + 0x8]
physicalRuntime_004831bb:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004831bf:
    FMULP ST(3), ST(0)
physicalRuntime_004831c1:
    FXCH ST(2)
physicalRuntime_004831c3:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_004831c7:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004831cb:
    FSUBRP ST(2), ST(0)
physicalRuntime_004831cd:
    FXCH ST(1)
physicalRuntime_004831cf:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004831d3:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004831d7:
    FSUBRP ST(2), ST(0)
physicalRuntime_004831d9:
    FXCH ST(1)
physicalRuntime_004831db:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004831df:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004831e3:
    FSUBRP ST(1), ST(0)
physicalRuntime_004831e5:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004831e9:
    JL physicalRuntime_004836ca
physicalRuntime_004831ef:
    MOV ECX,dword ptr [ESP + 0xb0]
physicalRuntime_004831f6:
    MOV EDX,EBP
physicalRuntime_004831f8:
    CALL physicalRuntimeDependency006b7cd8
physicalRuntime_004831fd:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_00483200:
    MOV EDX,dword ptr [ESP + 0xa8]
physicalRuntime_00483207:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0048320b:
    FLD dword ptr [physicalRuntimeConstant008faae8]
physicalRuntime_00483211:
    FADD dword ptr [EAX + 0x4]
physicalRuntime_00483214:
    FMUL dword ptr [physicalRuntimeConstant008faaec]
physicalRuntime_0048321a:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0048321e:
    FMUL st(0), ST(1)
physicalRuntime_00483220:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_00483224:
    FMUL st(0), ST(2)
physicalRuntime_00483226:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0048322a:
    FMULP ST(3), ST(0)
physicalRuntime_0048322c:
    FXCH ST(1)
physicalRuntime_0048322e:
    FST dword ptr [ESP + 0x58]
physicalRuntime_00483232:
    FXCH ST(1)
physicalRuntime_00483234:
    FST dword ptr [ESP + 0x5c]
physicalRuntime_00483238:
    FXCH ST(2)
physicalRuntime_0048323a:
    FST dword ptr [ESP + 0x60]
physicalRuntime_0048323e:
    FLD dword ptr [EDX]
physicalRuntime_00483240:
    FMULP ST(2), ST(0)
physicalRuntime_00483242:
    FLD dword ptr [EDX + 0xc]
physicalRuntime_00483245:
    FMULP ST(3), ST(0)
physicalRuntime_00483247:
    FXCH ST(2)
physicalRuntime_00483249:
    FADDP ST(1), ST(0)
physicalRuntime_0048324b:
    FLD dword ptr [EDX + 0x18]
physicalRuntime_0048324e:
    FMULP ST(2), ST(0)
physicalRuntime_00483250:
    FADDP ST(1), ST(0)
physicalRuntime_00483252:
    FST dword ptr [ESP + 0x24]
physicalRuntime_00483256:
    FST dword ptr [ESP + 0x4c]
physicalRuntime_0048325a:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_0048325d:
    FMUL dword ptr [ESP + 0x58]
physicalRuntime_00483261:
    FLD dword ptr [EDX + 0x10]
physicalRuntime_00483264:
    FMUL dword ptr [ESP + 0x5c]
physicalRuntime_00483268:
    FADDP ST(1), ST(0)
physicalRuntime_0048326a:
    FLD dword ptr [EDX + 0x1c]
physicalRuntime_0048326d:
    FMUL dword ptr [ESP + 0x60]
physicalRuntime_00483271:
    FADDP ST(1), ST(0)
physicalRuntime_00483273:
    FST dword ptr [ESP + 0x18]
physicalRuntime_00483277:
    FST dword ptr [ESP + 0x50]
physicalRuntime_0048327b:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_0048327e:
    FMUL dword ptr [ESP + 0x58]
physicalRuntime_00483282:
    FLD dword ptr [EDX + 0x14]
physicalRuntime_00483285:
    FMUL dword ptr [ESP + 0x5c]
physicalRuntime_00483289:
    FADDP ST(1), ST(0)
physicalRuntime_0048328b:
    FLD dword ptr [EDX + 0x20]
physicalRuntime_0048328e:
    FMUL dword ptr [ESP + 0x60]
physicalRuntime_00483292:
    FADDP ST(1), ST(0)
physicalRuntime_00483294:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_00483298:
    FST dword ptr [ESP + 0x54]
physicalRuntime_0048329c:
    FLD dword ptr [EDI]
physicalRuntime_0048329e:
    FMULP ST(3), ST(0)
physicalRuntime_004832a0:
    MOV EBP,dword ptr [EBX + 0x264]
physicalRuntime_004832a6:
    FLD dword ptr [EDI + 0x4]
physicalRuntime_004832a9:
    FMULP ST(2), ST(0)
physicalRuntime_004832ab:
    FXCH ST(1)
physicalRuntime_004832ad:
    FADDP ST(2), ST(0)
physicalRuntime_004832af:
    FLD dword ptr [EDI + 0x8]
physicalRuntime_004832b2:
    FMULP ST(1), ST(0)
physicalRuntime_004832b4:
    FADDP ST(1), ST(0)
physicalRuntime_004832b6:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004832ba:
    FABS
physicalRuntime_004832bc:
    LEA EDX,[EBP + EBP*0x4]
physicalRuntime_004832c0:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009312c8]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004832c5:
    FLD dword ptr [EAX + EDX*0x4 + 0xc]
physicalRuntime_004832c9:
    FMUL dword ptr [ESP + 0x80]
physicalRuntime_004832d0:
    FCOMPP
physicalRuntime_004832d2:
    FNSTSW AX
physicalRuntime_004832d4:
    SAHF
physicalRuntime_004832d5:
    JC physicalRuntime_00483471
physicalRuntime_004832db:
    FSTP ST(0)
physicalRuntime_004832dd:
    MOV EDX,dword ptr [ESP + 0xa8]
physicalRuntime_004832e4:
    FLD dword ptr [EDX]
physicalRuntime_004832e6:
    FMUL dword ptr [ESI]
physicalRuntime_004832e8:
    FLD dword ptr [EDX + 0xc]
physicalRuntime_004832eb:
    FMUL dword ptr [ESI + 0x4]
physicalRuntime_004832ee:
    FADDP ST(1), ST(0)
physicalRuntime_004832f0:
    FLD dword ptr [EDX + 0x18]
physicalRuntime_004832f3:
    FMUL dword ptr [ESI + 0x8]
physicalRuntime_004832f6:
    FADDP ST(1), ST(0)
physicalRuntime_004832f8:
    FST dword ptr [ESP + 0x24]
physicalRuntime_004832fc:
    FST dword ptr [ESP + 0x40]
physicalRuntime_00483300:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_00483303:
    FMUL dword ptr [ESI]
physicalRuntime_00483305:
    FLD dword ptr [EDX + 0x10]
physicalRuntime_00483308:
    FMUL dword ptr [ESI + 0x4]
physicalRuntime_0048330b:
    FADDP ST(1), ST(0)
physicalRuntime_0048330d:
    FLD dword ptr [EDX + 0x1c]
physicalRuntime_00483310:
    FMUL dword ptr [ESI + 0x8]
physicalRuntime_00483313:
    FADDP ST(1), ST(0)
physicalRuntime_00483315:
    FST dword ptr [ESP + 0x18]
physicalRuntime_00483319:
    FST dword ptr [ESP + 0x44]
physicalRuntime_0048331d:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_00483320:
    FMUL dword ptr [ESI]
physicalRuntime_00483322:
    FLD dword ptr [EDX + 0x14]
physicalRuntime_00483325:
    FMUL dword ptr [ESI + 0x4]
physicalRuntime_00483328:
    FADDP ST(1), ST(0)
physicalRuntime_0048332a:
    FLD dword ptr [EDX + 0x20]
physicalRuntime_0048332d:
    FMUL dword ptr [ESI + 0x8]
physicalRuntime_00483330:
    FADDP ST(1), ST(0)
physicalRuntime_00483332:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_00483336:
    FST dword ptr [ESP + 0x48]
physicalRuntime_0048333a:
    FLD dword ptr [EDI]
physicalRuntime_0048333c:
    FST dword ptr [ESP + 0x8]
physicalRuntime_00483340:
    FMULP ST(3), ST(0)
physicalRuntime_00483342:
    FLD dword ptr [EDI + 0x4]
physicalRuntime_00483345:
    FLD ST(0)
physicalRuntime_00483347:
    FMULP ST(3), ST(0)
physicalRuntime_00483349:
    FLD dword ptr [EDI + 0x8]
physicalRuntime_0048334c:
    FXCH ST(3)
physicalRuntime_0048334e:
    FADDP ST(4), ST(0)
physicalRuntime_00483350:
    FLD ST(2)
physicalRuntime_00483352:
    FMULP ST(2), ST(0)
physicalRuntime_00483354:
    FXCH ST(1)
physicalRuntime_00483356:
    FADDP ST(3), ST(0)
physicalRuntime_00483358:
    FXCH ST(2)
physicalRuntime_0048335a:
    FST dword ptr [ESP]
physicalRuntime_0048335d:
    FLD dword ptr [physicalRuntimeConstant008faae4]
physicalRuntime_00483363:
    FXCH ST(1)
physicalRuntime_00483365:
    FCOMP ST(1)
physicalRuntime_00483367:
    FNSTSW AX
physicalRuntime_00483369:
    SAHF
physicalRuntime_0048336a:
    JZ physicalRuntime_0048344a
physicalRuntime_00483370:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00483374:
    FMUL st(0), ST(0)
physicalRuntime_00483376:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0048337a:
    FMUL st(0), ST(0)
physicalRuntime_0048337c:
    FADDP ST(1), ST(0)
physicalRuntime_0048337e:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_00483382:
    FMUL st(0), ST(0)
physicalRuntime_00483384:
    FADDP ST(1), ST(0)
physicalRuntime_00483386:
    FLD dword ptr [ESP]
physicalRuntime_00483389:
    FMUL st(0), ST(0)
physicalRuntime_0048338b:
    FSUB ST(1), ST(0)
physicalRuntime_0048338d:
    FDIVP ST(1), ST(0)
physicalRuntime_0048338f:
    FCOM ST(1)
physicalRuntime_00483391:
    FXCH ST(1)
physicalRuntime_00483393:
    FSTP ST(0)
physicalRuntime_00483395:
    FNSTSW AX
physicalRuntime_00483397:
    SAHF
physicalRuntime_00483398:
    JZ physicalRuntime_0048368a
physicalRuntime_0048339e:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004833a2:
    FMUL st(0), ST(0)
physicalRuntime_004833a4:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004833a8:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004833ac:
    FMUL st(0), ST(0)
physicalRuntime_004833ae:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004833b2:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004833b6:
    FMUL st(0), ST(0)
physicalRuntime_004833b8:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004833bc:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_004833c0:
    FMUL st(0), ST(0)
physicalRuntime_004833c2:
    FCOMP ST(1)
physicalRuntime_004833c4:
    FNSTSW AX
physicalRuntime_004833c6:
    SAHF
physicalRuntime_004833c7:
    JC physicalRuntime_004833e6
physicalRuntime_004833c9:
    FSTP ST(0)
physicalRuntime_004833cb:
    FSTP ST(1)
physicalRuntime_004833cd:
    FSTP ST(0)
physicalRuntime_004833cf:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004833d3:
    FADD dword ptr [ESP + 0x14]
physicalRuntime_004833d7:
    FADD dword ptr [ESP + 0x20]
physicalRuntime_004833db:
    FSQRT
physicalRuntime_004833dd:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_004833e1:
    JMP physicalRuntime_004834f4
physicalRuntime_004833e6:
    FLD dword ptr [ESP]
physicalRuntime_004833e9:
    FMUL ST(3), ST(0)
physicalRuntime_004833eb:
    FMUL ST(2), ST(0)
physicalRuntime_004833ed:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004833f1:
    FMULP ST(1), ST(0)
physicalRuntime_004833f3:
    FXCH ST(1)
physicalRuntime_004833f5:
    FSQRT
physicalRuntime_004833f7:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004833fb:
    FSUBR ST(2), ST(0)
physicalRuntime_004833fd:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_00483401:
    FSUBR ST(5), ST(0)
physicalRuntime_00483403:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_00483407:
    FSUBR ST(5), ST(0)
physicalRuntime_00483409:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0048340d:
    FSUBR st(0), ST(4)
physicalRuntime_0048340f:
    FDIVRP ST(4), ST(0)
physicalRuntime_00483411:
    FXCH ST(3)
physicalRuntime_00483413:
    FMUL ST(4), ST(0)
physicalRuntime_00483415:
    FMUL ST(6), ST(0)
physicalRuntime_00483417:
    FMULP ST(5), ST(0)
physicalRuntime_00483419:
    FXCH ST(3)
physicalRuntime_0048341b:
    FSUBP ST(1), ST(0)
physicalRuntime_0048341d:
    FXCH ST(4)
physicalRuntime_0048341f:
    FSUBP ST(2), ST(0)
physicalRuntime_00483421:
    FSUBRP ST(2), ST(0)
physicalRuntime_00483423:
    FXCH ST(2)
physicalRuntime_00483425:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_00483429:
    FXCH ST(1)
physicalRuntime_0048342b:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0048342f:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_00483433:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00483437:
    FADD dword ptr [ESP + 0x14]
physicalRuntime_0048343b:
    FADD dword ptr [ESP + 0x20]
physicalRuntime_0048343f:
    FSQRT
physicalRuntime_00483441:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_00483445:
    JMP physicalRuntime_004834f4
physicalRuntime_0048344a:
    FSTP ST(2)
physicalRuntime_0048344c:
    FSTP ST(0)
physicalRuntime_0048344e:
    FSTP ST(0)
physicalRuntime_00483450:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00483454:
    FMUL st(0), ST(0)
physicalRuntime_00483456:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0048345a:
    FMUL st(0), ST(0)
physicalRuntime_0048345c:
    FADDP ST(1), ST(0)
physicalRuntime_0048345e:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_00483462:
    FMUL st(0), ST(0)
physicalRuntime_00483464:
    FADDP ST(1), ST(0)
physicalRuntime_00483466:
    FSQRT
physicalRuntime_00483468:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0048346c:
    JMP physicalRuntime_004834f4
physicalRuntime_00483471:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00483475:
    FMUL st(0), ST(0)
physicalRuntime_00483477:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0048347b:
    FMUL st(0), ST(0)
physicalRuntime_0048347d:
    FADDP ST(1), ST(0)
physicalRuntime_0048347f:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_00483483:
    FMUL st(0), ST(0)
physicalRuntime_00483485:
    FADDP ST(1), ST(0)
physicalRuntime_00483487:
    FSQRT
physicalRuntime_00483489:
    FST dword ptr [ESP + 0x8]
physicalRuntime_0048348d:
    FLD dword ptr [physicalRuntimeConstant008faae4]
physicalRuntime_00483493:
    FXCH ST(1)
physicalRuntime_00483495:
    FCOMP ST(1)
physicalRuntime_00483497:
    FNSTSW AX
physicalRuntime_00483499:
    SAHF
physicalRuntime_0048349a:
    JZ physicalRuntime_004836b1
physicalRuntime_004834a0:
    FSTP ST(0)
physicalRuntime_004834a2:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004834a6:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004834aa:
    FDIV ST(1), ST(0)
physicalRuntime_004834ac:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004834b0:
    FDIV st(0), ST(1)
physicalRuntime_004834b2:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004834b6:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004834ba:
    FDIVRP ST(1), ST(0)
physicalRuntime_004834bc:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004834c0:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_004834c4:
    FMULP ST(2), ST(0)
physicalRuntime_004834c6:
    FMUL st(0), ST(1)
physicalRuntime_004834c8:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004834cc:
    FMUL st(0), ST(2)
physicalRuntime_004834ce:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004834d2:
    FMULP ST(3), ST(0)
physicalRuntime_004834d4:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004834d8:
    FSUBRP ST(2), ST(0)
physicalRuntime_004834da:
    FXCH ST(1)
physicalRuntime_004834dc:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_004834e0:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004834e4:
    FSUBRP ST(1), ST(0)
physicalRuntime_004834e6:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004834ea:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004834ee:
    FSUBRP ST(1), ST(0)
physicalRuntime_004834f0:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_004834f4:
    MOV ECX,dword ptr [EBX + 0xa4]
physicalRuntime_004834fa:
    TEST ECX,ECX
physicalRuntime_004834fc:
    JZ physicalRuntime_004835b7
physicalRuntime_00483502:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_00483506:
    FCHS
physicalRuntime_00483508:
    FCOMP dword ptr [EBX + 0x94]
physicalRuntime_0048350e:
    FNSTSW AX
physicalRuntime_00483510:
    SAHF
physicalRuntime_00483511:
    JBE physicalRuntime_004835b7
physicalRuntime_00483517:
    MOV EAX,dword ptr [ESP + 0x84]
physicalRuntime_0048351e:
    MOV EDX,dword ptr [ESP + 0x88]
physicalRuntime_00483525:
    MOV EBP,dword ptr [ESP + 0x84]
physicalRuntime_0048352c:
    FLD dword ptr [EAX]
physicalRuntime_0048352e:
    MOV ESI,dword ptr [ESP + 0x88]
physicalRuntime_00483535:
    MOV EDI,dword ptr [ESP + 0x84]
physicalRuntime_0048353c:
    FADD dword ptr [EDX]
physicalRuntime_0048353e:
    MOV EAX,dword ptr [ESP + 0x88]
physicalRuntime_00483545:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_00483548:
    FADD dword ptr [ESI + 0x4]
physicalRuntime_0048354b:
    FLD dword ptr [EDI + 0x8]
physicalRuntime_0048354e:
    FADD dword ptr [EAX + 0x8]
physicalRuntime_00483551:
    FXCH ST(2)
physicalRuntime_00483553:
    FDIV dword ptr [physicalRuntimeConstant008faaf0]
physicalRuntime_00483559:
    LEA EAX,[ESP + 0x28]
physicalRuntime_0048355d:
    FXCH ST(1)
physicalRuntime_0048355f:
    FDIV dword ptr [physicalRuntimeConstant008faaf0]
physicalRuntime_00483565:
    FXCH ST(2)
physicalRuntime_00483567:
    FDIV dword ptr [physicalRuntimeConstant008faaf0]
physicalRuntime_0048356d:
    FXCH ST(1)
physicalRuntime_0048356f:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_00483573:
    FXCH ST(1)
physicalRuntime_00483575:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_00483579:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_0048357d:
    PUSH EAX
physicalRuntime_0048357e:
    CALL Native00690f90
physicalRuntime_00483583:
    FLD dword ptr [EBX + 0x94]
physicalRuntime_00483589:
    PUSH EDI
physicalRuntime_0048358a:
    MOV ECX,dword ptr [EBX + 0xa4]
physicalRuntime_00483590:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00483594:
    FADD st(0), ST(1)
physicalRuntime_00483596:
    FCHS
physicalRuntime_00483598:
    FLD dword ptr [EBX + 0x98]
physicalRuntime_0048359e:
    FSUBRP ST(2), ST(0)
physicalRuntime_004835a0:
    FDIVRP ST(1), ST(0)
physicalRuntime_004835a2:
    FSTP dword ptr [ESP]
physicalRuntime_004835a5:
    CALL Native00691018
physicalRuntime_004835aa:
    PUSH 0x0
physicalRuntime_004835ac:
    MOV ECX,dword ptr [EBX + 0xa4]
physicalRuntime_004835b2:
    CALL Native00690d04
physicalRuntime_004835b7:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004835bb:
    FCOMP dword ptr [EBX + 0x9c]
physicalRuntime_004835c1:
    FNSTSW AX
physicalRuntime_004835c3:
    SAHF
physicalRuntime_004835c4:
    JBE physicalRuntime_00483668
physicalRuntime_004835ca:
    MOV EDX,dword ptr [ESP + 0x84]
physicalRuntime_004835d1:
    MOV EBP,dword ptr [ESP + 0x88]
physicalRuntime_004835d8:
    MOV ESI,dword ptr [ESP + 0x84]
physicalRuntime_004835df:
    FLD dword ptr [EDX]
physicalRuntime_004835e1:
    MOV EDI,dword ptr [ESP + 0x88]
physicalRuntime_004835e8:
    MOV EAX,dword ptr [ESP + 0x84]
physicalRuntime_004835ef:
    FADD dword ptr [EBP]
physicalRuntime_004835f2:
    FLD dword ptr [ESI + 0x4]
physicalRuntime_004835f5:
    FADD dword ptr [EDI + 0x4]
physicalRuntime_004835f8:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_004835fb:
    MOV EAX,dword ptr [ESP + 0x88]
physicalRuntime_00483602:
    FADD dword ptr [EAX + 0x8]
physicalRuntime_00483605:
    FLD dword ptr [physicalRuntimeConstant008faaf0]
physicalRuntime_0048360b:
    FDIV ST(3), ST(0)
physicalRuntime_0048360d:
    FDIV ST(2), ST(0)
physicalRuntime_0048360f:
    FDIVP ST(1), ST(0)
physicalRuntime_00483611:
    FXCH ST(2)
physicalRuntime_00483613:
    FSTP dword ptr [EBX + 0xb4]
physicalRuntime_00483619:
    FSTP dword ptr [EBX + 0xb8]
physicalRuntime_0048361f:
    FSTP dword ptr [EBX + 0xbc]
physicalRuntime_00483625:
    FLD dword ptr [EBX + 0x9c]
physicalRuntime_0048362b:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0048362f:
    FSUB st(0), ST(1)
physicalRuntime_00483631:
    FLD dword ptr [EBX + 0xa0]
physicalRuntime_00483637:
    FSUBRP ST(2), ST(0)
physicalRuntime_00483639:
    FDIVRP ST(1), ST(0)
physicalRuntime_0048363b:
    FLD dword ptr [EBX + 0xd0]
physicalRuntime_00483641:
    FCOM ST(1)
physicalRuntime_00483643:
    FNSTSW AX
physicalRuntime_00483645:
    SAHF
physicalRuntime_00483646:
    JC physicalRuntime_0048364a
physicalRuntime_00483648:
    FST ST(1)
physicalRuntime_0048364a:
    FSTP ST(0)
physicalRuntime_0048364c:
    FSTP dword ptr [EBX + 0xd0]
physicalRuntime_00483652:
    JMP physicalRuntime_00483668
physicalRuntime_00483654:
    FLD dword ptr [physicalRuntimeConstant008faae4]
physicalRuntime_0048365a:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0048365e:
    FLD dword ptr [physicalRuntimeConstant008faae4]
physicalRuntime_00483664:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_00483668:
    MOV EAX,dword ptr [ESP + 0x78]
physicalRuntime_0048366c:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00483670:
    FSTP dword ptr [EAX]
physicalRuntime_00483672:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_00483676:
    FSTP dword ptr [EAX + 0x4]
physicalRuntime_00483679:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0048367d:
    FSTP dword ptr [EAX + 0x8]
physicalRuntime_00483680:
    ADD ESP,0x64
physicalRuntime_00483683:
    POP EBX
physicalRuntime_00483684:
    POP EBP
physicalRuntime_00483685:
    POP ESI
physicalRuntime_00483686:
    POP EDI
physicalRuntime_00483687:
    RET 0x40
physicalRuntime_0048368a:
    FSTP ST(0)
physicalRuntime_0048368c:
    FSTP ST(1)
physicalRuntime_0048368e:
    FSTP ST(0)
physicalRuntime_00483690:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00483694:
    FMUL st(0), ST(0)
physicalRuntime_00483696:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0048369a:
    FMUL st(0), ST(0)
physicalRuntime_0048369c:
    FADDP ST(1), ST(0)
physicalRuntime_0048369e:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004836a2:
    FMUL st(0), ST(0)
physicalRuntime_004836a4:
    FADDP ST(1), ST(0)
physicalRuntime_004836a6:
    FSQRT
physicalRuntime_004836a8:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_004836ac:
    JMP physicalRuntime_004834f4
physicalRuntime_004836b1:
    FLD dword ptr [physicalRuntimeConstant008faae4]
physicalRuntime_004836b7:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004836bb:
    FLD dword ptr [physicalRuntimeConstant008faae4]
physicalRuntime_004836c1:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004836c5:
    JMP physicalRuntime_004834c0
physicalRuntime_004836ca:
    MOV EBP,dword ptr [EBX + 0x228]
physicalRuntime_004836d0:
    JMP physicalRuntime_004831ef
physicalRuntime_004836d5:
    MOV EAX,0x447a0000
physicalRuntime_004836da:
    LEA EDX,[ESP + 0x34]
physicalRuntime_004836de:
    MOV ECX,EBX
physicalRuntime_004836e0:
    MOV dword ptr [ESP + 0x34],EAX
physicalRuntime_004836e4:
    MOV dword ptr [ESP + 0x38],0x47c35000
physicalRuntime_004836ec:
    MOV dword ptr [ESP + 0x3c],EAX
physicalRuntime_004836f0:
    PUSH EDX
physicalRuntime_004836f1:
    CALL physicalRuntimeDependency00472388
physicalRuntime_004836f6:
    XOR EDX,EDX
physicalRuntime_004836f8:
    MOV EAX,dword ptr [ESP + 0x78]
physicalRuntime_004836fc:
    MOV dword ptr [EAX],EDX
physicalRuntime_004836fe:
    MOV dword ptr [EAX + 0x4],EDX
physicalRuntime_00483701:
    MOV dword ptr [EAX + 0x8],EDX
physicalRuntime_00483704:
    ADD ESP,0x64
physicalRuntime_00483707:
    POP EBX
physicalRuntime_00483708:
    POP EBP
physicalRuntime_00483709:
    POP ESI
physicalRuntime_0048370a:
    POP EDI
physicalRuntime_0048370b:
    RET 0x40
