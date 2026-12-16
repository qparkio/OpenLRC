//Complete original0048f218; recovery\native\output\garage_physical_lifecycle_tables\function_0048f218.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0048f218:
    PUSH EDI
physicalRuntime_0048f219:
    PUSH ESI
physicalRuntime_0048f21a:
    PUSH EBX
physicalRuntime_0048f21b:
    SUB ESP,0xdc
physicalRuntime_0048f221:
    MOV ESI,ECX
physicalRuntime_0048f223:
    CALL Native0050c9a8
physicalRuntime_0048f228:
    MOVZX EAX,AL
physicalRuntime_0048f22b:
    TEST EAX,EAX
physicalRuntime_0048f22d:
    JZ physicalRuntime_0048f726
physicalRuntime_0048f233:
    CMP dword ptr [ESI + 0x47c],0x0
physicalRuntime_0048f23a:
    JZ physicalRuntime_0048f3e4
physicalRuntime_0048f240:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_0048f245:
    MOVZX EAX,AL
physicalRuntime_0048f248:
    TEST EAX,EAX
physicalRuntime_0048f24a:
    JZ physicalRuntime_0048f353
physicalRuntime_0048f250:
    MOV EDX,dword ptr [ESI]
physicalRuntime_0048f252:
    LEA EAX,[ESP + 0x48]
physicalRuntime_0048f256:
    MOV ECX,ESI
physicalRuntime_0048f258:
    PUSH EAX
physicalRuntime_0048f259:
    CALL dword ptr [EDX]
physicalRuntime_0048f25b:
    MOV EBX,dword ptr [ESI + 0x47c]
physicalRuntime_0048f261:
    MOV EAX,dword ptr [EBX + 0x24]
physicalRuntime_0048f264:
    MOV ECX,ESI
physicalRuntime_0048f266:
    FLD dword ptr [EBX + 0x24]
physicalRuntime_0048f269:
    MOV dword ptr [ESP + 0xcc],EAX
physicalRuntime_0048f270:
    MOV EDX,dword ptr [EBX + 0x28]
physicalRuntime_0048f273:
    FLD dword ptr [EBX + 0x28]
physicalRuntime_0048f276:
    MOV dword ptr [ESP + 0xd0],EDX
physicalRuntime_0048f27d:
    MOV EDI,dword ptr [EBX + 0x2c]
physicalRuntime_0048f280:
    FLD dword ptr [EBX + 0x2c]
physicalRuntime_0048f283:
    MOV dword ptr [ESP + 0xd4],EDI
physicalRuntime_0048f28a:
    FXCH ST(2)
physicalRuntime_0048f28c:
    FMUL dword ptr [ESP + 0x48]
physicalRuntime_0048f290:
    FADD dword ptr [ESP + 0x6c]
physicalRuntime_0048f294:
    FXCH ST(1)
physicalRuntime_0048f296:
    FMUL dword ptr [ESP + 0x54]
physicalRuntime_0048f29a:
    FADDP ST(1), ST(0)
physicalRuntime_0048f29c:
    FXCH ST(1)
physicalRuntime_0048f29e:
    FMUL dword ptr [ESP + 0x60]
physicalRuntime_0048f2a2:
    FADDP ST(1), ST(0)
physicalRuntime_0048f2a4:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_0048f2ab:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_0048f2af:
    FMUL dword ptr [ESP + 0xcc]
physicalRuntime_0048f2b6:
    FADD dword ptr [ESP + 0x70]
physicalRuntime_0048f2ba:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_0048f2be:
    FMUL dword ptr [ESP + 0xd0]
physicalRuntime_0048f2c5:
    FADDP ST(1), ST(0)
physicalRuntime_0048f2c7:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_0048f2cb:
    FMUL dword ptr [ESP + 0xd4]
physicalRuntime_0048f2d2:
    FADDP ST(1), ST(0)
physicalRuntime_0048f2d4:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_0048f2db:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_0048f2df:
    FMUL dword ptr [ESP + 0xcc]
physicalRuntime_0048f2e6:
    FADD dword ptr [ESP + 0x74]
physicalRuntime_0048f2ea:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_0048f2ee:
    FMUL dword ptr [ESP + 0xd0]
physicalRuntime_0048f2f5:
    FADDP ST(1), ST(0)
physicalRuntime_0048f2f7:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_0048f2fb:
    FMUL dword ptr [ESP + 0xd4]
physicalRuntime_0048f302:
    FADDP ST(1), ST(0)
physicalRuntime_0048f304:
    FSTP dword ptr [ESP + 0xbc]
physicalRuntime_0048f30b:
    MOV EAX,dword ptr [ESP + 0xb4]
physicalRuntime_0048f312:
    MOV dword ptr [ESP + 0x9c],EAX
physicalRuntime_0048f319:
    MOV EAX,dword ptr [ESP + 0xb8]
physicalRuntime_0048f320:
    MOV dword ptr [ESP + 0xa0],EAX
physicalRuntime_0048f327:
    MOV EAX,dword ptr [ESP + 0xbc]
physicalRuntime_0048f32e:
    MOV dword ptr [ESP + 0xa4],EAX
physicalRuntime_0048f335:
    XOR EAX,EAX
physicalRuntime_0048f337:
    MOV dword ptr [ESP + 0x90],EAX
physicalRuntime_0048f33e:
    MOV dword ptr [ESP + 0x94],EAX
physicalRuntime_0048f345:
    MOV dword ptr [ESP + 0x98],EAX
physicalRuntime_0048f34c:
    CALL Native0050c8fc
physicalRuntime_0048f351:
    JMP physicalRuntime_0048f3b1
physicalRuntime_0048f353:
    MOV EAX,dword ptr [ESI + 0x47c]
physicalRuntime_0048f359:
    MOV EDX,dword ptr [EAX + 0x54]
physicalRuntime_0048f35c:
    MOV EBX,dword ptr [EAX + 0x58]
physicalRuntime_0048f35f:
    MOV EDI,dword ptr [EAX + 0x5c]
physicalRuntime_0048f362:
    MOV ECX,ESI
physicalRuntime_0048f364:
    MOV dword ptr [ESP + 0x9c],EDX
physicalRuntime_0048f36b:
    MOV dword ptr [ESP + 0xa0],EBX
physicalRuntime_0048f372:
    MOV dword ptr [ESP + 0xa4],EDI
physicalRuntime_0048f379:
    MOV EAX,dword ptr [ESI + 0x168]
physicalRuntime_0048f37f:
    MOV dword ptr [ESP + 0x90],EAX
physicalRuntime_0048f386:
    MOV EAX,dword ptr [ESI + 0x16c]
physicalRuntime_0048f38c:
    MOV dword ptr [ESP + 0x94],EAX
physicalRuntime_0048f393:
    MOV EAX,dword ptr [ESI + 0x170]
physicalRuntime_0048f399:
    MOV dword ptr [ESP + 0x98],EAX
physicalRuntime_0048f3a0:
    PUSH dword ptr [ESI + 0x4ac]
physicalRuntime_0048f3a6:
    CALL physicalRuntimeDependency004a7784
physicalRuntime_0048f3ab:
    FMUL dword ptr [ESI + 0x528]
physicalRuntime_0048f3b1:
    MOV ECX,dword ptr [ESI + 0x460]
physicalRuntime_0048f3b7:
    TEST ECX,ECX
physicalRuntime_0048f3b9:
    JZ physicalRuntime_0048f73d
physicalRuntime_0048f3bf:
    MOV EBX,dword ptr [ECX]
physicalRuntime_0048f3c1:
    ADD ESP,-0x10
physicalRuntime_0048f3c4:
    LEA EAX,[ESP + 0xac]
physicalRuntime_0048f3cb:
    FSTP dword ptr [ESP]
physicalRuntime_0048f3ce:
    LEA EDX,[ESP + 0xa0]
physicalRuntime_0048f3d5:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_0048f3d9:
    MOV dword ptr [ESP + 0x8],EDX
physicalRuntime_0048f3dd:
    MOV byte ptr [ESP + 0xc],0x1
physicalRuntime_0048f3e2:
    CALL dword ptr [EBX]
physicalRuntime_0048f3e4:
    CMP dword ptr [ESI + 0x480],0x0
physicalRuntime_0048f3eb:
    JZ physicalRuntime_0048f589
physicalRuntime_0048f3f1:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_0048f3f6:
    MOVZX EAX,AL
physicalRuntime_0048f3f9:
    TEST EAX,EAX
physicalRuntime_0048f3fb:
    JZ physicalRuntime_0048f4fe
physicalRuntime_0048f401:
    MOV EDX,dword ptr [ESI]
physicalRuntime_0048f403:
    LEA EAX,[ESP + 0x18]
physicalRuntime_0048f407:
    MOV ECX,ESI
physicalRuntime_0048f409:
    PUSH EAX
physicalRuntime_0048f40a:
    CALL dword ptr [EDX]
physicalRuntime_0048f40c:
    MOV EBX,dword ptr [ESI + 0x480]
physicalRuntime_0048f412:
    MOV EAX,dword ptr [EBX + 0x24]
physicalRuntime_0048f415:
    MOV ECX,ESI
physicalRuntime_0048f417:
    FLD dword ptr [EBX + 0x24]
physicalRuntime_0048f41a:
    MOV dword ptr [ESP + 0xc0],EAX
physicalRuntime_0048f421:
    MOV EDX,dword ptr [EBX + 0x28]
physicalRuntime_0048f424:
    FLD dword ptr [EBX + 0x28]
physicalRuntime_0048f427:
    MOV dword ptr [ESP + 0xc4],EDX
physicalRuntime_0048f42e:
    MOV EDI,dword ptr [EBX + 0x2c]
physicalRuntime_0048f431:
    FLD dword ptr [EBX + 0x2c]
physicalRuntime_0048f434:
    MOV dword ptr [ESP + 0xc8],EDI
physicalRuntime_0048f43b:
    FXCH ST(2)
physicalRuntime_0048f43d:
    FMUL dword ptr [ESP + 0x18]
physicalRuntime_0048f441:
    FADD dword ptr [ESP + 0x3c]
physicalRuntime_0048f445:
    FXCH ST(1)
physicalRuntime_0048f447:
    FMUL dword ptr [ESP + 0x24]
physicalRuntime_0048f44b:
    FADDP ST(1), ST(0)
physicalRuntime_0048f44d:
    FXCH ST(1)
physicalRuntime_0048f44f:
    FMUL dword ptr [ESP + 0x30]
physicalRuntime_0048f453:
    FADDP ST(1), ST(0)
physicalRuntime_0048f455:
    FSTP dword ptr [ESP + 0xa8]
physicalRuntime_0048f45c:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0048f460:
    FMUL dword ptr [ESP + 0xc0]
physicalRuntime_0048f467:
    FADD dword ptr [ESP + 0x40]
physicalRuntime_0048f46b:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0048f46f:
    FMUL dword ptr [ESP + 0xc4]
physicalRuntime_0048f476:
    FADDP ST(1), ST(0)
physicalRuntime_0048f478:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_0048f47c:
    FMUL dword ptr [ESP + 0xc8]
physicalRuntime_0048f483:
    FADDP ST(1), ST(0)
physicalRuntime_0048f485:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_0048f48c:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0048f490:
    FMUL dword ptr [ESP + 0xc0]
physicalRuntime_0048f497:
    FADD dword ptr [ESP + 0x44]
physicalRuntime_0048f49b:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0048f49f:
    FMUL dword ptr [ESP + 0xc4]
physicalRuntime_0048f4a6:
    FADDP ST(1), ST(0)
physicalRuntime_0048f4a8:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_0048f4ac:
    FMUL dword ptr [ESP + 0xc8]
physicalRuntime_0048f4b3:
    FADDP ST(1), ST(0)
physicalRuntime_0048f4b5:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_0048f4bc:
    MOV EAX,dword ptr [ESP + 0xa8]
physicalRuntime_0048f4c3:
    MOV dword ptr [ESP + 0x84],EAX
physicalRuntime_0048f4ca:
    MOV EAX,dword ptr [ESP + 0xac]
physicalRuntime_0048f4d1:
    MOV dword ptr [ESP + 0x88],EAX
physicalRuntime_0048f4d8:
    MOV EAX,dword ptr [ESP + 0xb0]
physicalRuntime_0048f4df:
    MOV dword ptr [ESP + 0x8c],EAX
physicalRuntime_0048f4e6:
    XOR EAX,EAX
physicalRuntime_0048f4e8:
    MOV dword ptr [ESP + 0x78],EAX
physicalRuntime_0048f4ec:
    MOV dword ptr [ESP + 0x7c],EAX
physicalRuntime_0048f4f0:
    MOV dword ptr [ESP + 0x80],EAX
physicalRuntime_0048f4f7:
    CALL Native0050c8fc
physicalRuntime_0048f4fc:
    JMP physicalRuntime_0048f556
physicalRuntime_0048f4fe:
    MOV EAX,dword ptr [ESI + 0x480]
physicalRuntime_0048f504:
    MOV EDX,dword ptr [EAX + 0x54]
physicalRuntime_0048f507:
    MOV EBX,dword ptr [EAX + 0x58]
physicalRuntime_0048f50a:
    MOV EDI,dword ptr [EAX + 0x5c]
physicalRuntime_0048f50d:
    MOV ECX,ESI
physicalRuntime_0048f50f:
    MOV dword ptr [ESP + 0x84],EDX
physicalRuntime_0048f516:
    MOV dword ptr [ESP + 0x88],EBX
physicalRuntime_0048f51d:
    MOV dword ptr [ESP + 0x8c],EDI
physicalRuntime_0048f524:
    MOV EAX,dword ptr [ESI + 0x168]
physicalRuntime_0048f52a:
    MOV dword ptr [ESP + 0x78],EAX
physicalRuntime_0048f52e:
    MOV EAX,dword ptr [ESI + 0x16c]
physicalRuntime_0048f534:
    MOV dword ptr [ESP + 0x7c],EAX
physicalRuntime_0048f538:
    MOV EAX,dword ptr [ESI + 0x170]
physicalRuntime_0048f53e:
    MOV dword ptr [ESP + 0x80],EAX
physicalRuntime_0048f545:
    PUSH dword ptr [ESI + 0x4ac]
physicalRuntime_0048f54b:
    CALL physicalRuntimeDependency004a7784
physicalRuntime_0048f550:
    FMUL dword ptr [ESI + 0x528]
physicalRuntime_0048f556:
    MOV ECX,dword ptr [ESI + 0x464]
physicalRuntime_0048f55c:
    TEST ECX,ECX
physicalRuntime_0048f55e:
    JZ physicalRuntime_0048f744
physicalRuntime_0048f564:
    MOV EBX,dword ptr [ECX]
physicalRuntime_0048f566:
    ADD ESP,-0x10
physicalRuntime_0048f569:
    LEA EAX,[ESP + 0x94]
physicalRuntime_0048f570:
    FSTP dword ptr [ESP]
physicalRuntime_0048f573:
    LEA EDX,[ESP + 0x88]
physicalRuntime_0048f57a:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_0048f57e:
    MOV dword ptr [ESP + 0x8],EDX
physicalRuntime_0048f582:
    MOV byte ptr [ESP + 0xc],0x1
physicalRuntime_0048f587:
    CALL dword ptr [EBX]
physicalRuntime_0048f589:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_0048f58e:
    MOVZX EAX,AL
physicalRuntime_0048f591:
    TEST EAX,EAX
physicalRuntime_0048f593:
    JZ physicalRuntime_0048f59f
physicalRuntime_0048f595:
    ADD ESP,0xdc
physicalRuntime_0048f59b:
    POP EBX
physicalRuntime_0048f59c:
    POP ESI
physicalRuntime_0048f59d:
    POP EDI
physicalRuntime_0048f59e:
    RET
physicalRuntime_0048f59f:
    MOV ECX,ESI
physicalRuntime_0048f5a1:
    CALL physicalRuntimeDependency0050c9c8
physicalRuntime_0048f5a6:
    MOV EBX,EAX
physicalRuntime_0048f5a8:
    MOV ECX,dword ptr [ESI + 0x450]
physicalRuntime_0048f5ae:
    TEST ECX,ECX
physicalRuntime_0048f5b0:
    JZ physicalRuntime_0048f610
physicalRuntime_0048f5b2:
    CALL Native006918a0
physicalRuntime_0048f5b7:
    MOVZX EAX,AL
physicalRuntime_0048f5ba:
    TEST EAX,EAX
physicalRuntime_0048f5bc:
    JZ physicalRuntime_0048f610
physicalRuntime_0048f5be:
    LEA EDI,[ESP + 0xc]
physicalRuntime_0048f5c2:
    MOV ECX,ESI
physicalRuntime_0048f5c4:
    PUSH EDI
physicalRuntime_0048f5c5:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_0048f5ca:
    LEA EDI,[ESP + 0xc]
physicalRuntime_0048f5ce:
    MOV ECX,dword ptr [ESI + 0x450]
physicalRuntime_0048f5d4:
    PUSH EDI
physicalRuntime_0048f5d5:
    CALL Native00690f90
physicalRuntime_0048f5da:
    LEA EDI,[ESI + 0x168]
physicalRuntime_0048f5e0:
    MOV ECX,dword ptr [ESI + 0x450]
physicalRuntime_0048f5e6:
    PUSH EDI
physicalRuntime_0048f5e7:
    CALL Native00690fd4
physicalRuntime_0048f5ec:
    CALL physicalRuntimeDependency0050c9a0
physicalRuntime_0048f5f1:
    MOVZX EAX,AL
physicalRuntime_0048f5f4:
    TEST EAX,EAX
physicalRuntime_0048f5f6:
    JZ physicalRuntime_0048f610
physicalRuntime_0048f5f8:
    XOR EDX,EDX
physicalRuntime_0048f5fa:
    LEA EAX,[ESP + 0xc]
physicalRuntime_0048f5fe:
    MOV ECX,0x20646e73
physicalRuntime_0048f603:
    PUSH EDX
physicalRuntime_0048f604:
    PUSH EDI
physicalRuntime_0048f605:
    PUSH EAX
physicalRuntime_0048f606:
    PUSH 0x1
physicalRuntime_0048f608:
    PUSH EDX
physicalRuntime_0048f609:
    MOV EDX,EBX
physicalRuntime_0048f60b:
    CALL Native0050d1b8
physicalRuntime_0048f610:
    MOV ECX,dword ptr [ESI + 0x454]
physicalRuntime_0048f616:
    TEST ECX,ECX
physicalRuntime_0048f618:
    JZ physicalRuntime_0048f675
physicalRuntime_0048f61a:
    CALL Native006918a0
physicalRuntime_0048f61f:
    MOVZX EAX,AL
physicalRuntime_0048f622:
    TEST EAX,EAX
physicalRuntime_0048f624:
    JZ physicalRuntime_0048f675
physicalRuntime_0048f626:
    LEA EDI,[ESP]
physicalRuntime_0048f629:
    MOV ECX,ESI
physicalRuntime_0048f62b:
    PUSH EDI
physicalRuntime_0048f62c:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_0048f631:
    LEA EDI,[ESP]
physicalRuntime_0048f634:
    MOV ECX,dword ptr [ESI + 0x454]
physicalRuntime_0048f63a:
    PUSH EDI
physicalRuntime_0048f63b:
    CALL Native00690f90
physicalRuntime_0048f640:
    LEA EDI,[ESI + 0x168]
physicalRuntime_0048f646:
    MOV ECX,dword ptr [ESI + 0x454]
physicalRuntime_0048f64c:
    PUSH EDI
physicalRuntime_0048f64d:
    CALL Native00690fd4
physicalRuntime_0048f652:
    CALL physicalRuntimeDependency0050c9a0
physicalRuntime_0048f657:
    MOVZX EAX,AL
physicalRuntime_0048f65a:
    TEST EAX,EAX
physicalRuntime_0048f65c:
    JZ physicalRuntime_0048f675
physicalRuntime_0048f65e:
    LEA EAX,[ESP]
physicalRuntime_0048f661:
    MOV ECX,0x20646e73
physicalRuntime_0048f666:
    MOV EDX,EBX
physicalRuntime_0048f668:
    PUSH 0x0
physicalRuntime_0048f66a:
    PUSH EDI
physicalRuntime_0048f66b:
    PUSH EAX
physicalRuntime_0048f66c:
    PUSH 0x1
physicalRuntime_0048f66e:
    PUSH 0x3
physicalRuntime_0048f670:
    CALL Native0050d1b8
physicalRuntime_0048f675:
    CALL physicalRuntimeDependency004dad78
physicalRuntime_0048f67a:
    MOV ECX,EAX
physicalRuntime_0048f67c:
    CALL physicalRuntimeDependency004f5584
physicalRuntime_0048f681:
    LEA ECX,[ESI + 0x3e4]
physicalRuntime_0048f687:
    CMP ESI,EAX
physicalRuntime_0048f689:
    MOV EAX,0x0
physicalRuntime_0048f68e:
    SETZ AL
physicalRuntime_0048f691:
    PUSH EAX
physicalRuntime_0048f692:
    PUSH ESI
physicalRuntime_0048f693:
    CALL Native0048f74c
physicalRuntime_0048f698:
    MOV EBX,0x1
physicalRuntime_0048f69d:
    XOR EAX,EAX
physicalRuntime_0048f69f:
    MOV EDX,dword ptr [ESI + 0x3c8]
physicalRuntime_0048f6a5:
    TEST EDX,EDX
physicalRuntime_0048f6a7:
    JLE physicalRuntime_0048f71b
physicalRuntime_0048f6a9:
    LEA EDI,[EAX + EAX*0x1]
physicalRuntime_0048f6ac:
    ADD EDI,EDI
physicalRuntime_0048f6ae:
    ADD EDI,EDI
physicalRuntime_0048f6b0:
    ADD EDI,EDI
physicalRuntime_0048f6b2:
    ADD EDI,EDI
physicalRuntime_0048f6b4:
    MOV dword ptr [ESP + 0xd8],EBP
physicalRuntime_0048f6bb:
    MOV EBP,EAX
physicalRuntime_0048f6bd:
    MOV ECX,EDI
physicalRuntime_0048f6bf:
    ADD ECX,dword ptr [ESI + 0x3cc]
physicalRuntime_0048f6c5:
    FILD dword ptr [ECX + 0x10]
physicalRuntime_0048f6c8:
    FDIVR dword ptr [ECX + 0x18]
physicalRuntime_0048f6cb:
    FCOM dword ptr [physicalRuntimeConstant008fad4c]
physicalRuntime_0048f6d1:
    FNSTSW AX
physicalRuntime_0048f6d3:
    SAHF
physicalRuntime_0048f6d4:
    JA physicalRuntime_0048f6da
physicalRuntime_0048f6d6:
    FSTP ST(0)
physicalRuntime_0048f6d8:
    JMP physicalRuntime_0048f70c
physicalRuntime_0048f6da:
    XOR EBX,EBX
physicalRuntime_0048f6dc:
    ADD ESP,-0x14
physicalRuntime_0048f6df:
    LEA EAX,[ESI + 0x394]
physicalRuntime_0048f6e5:
    MOV dword ptr [ESP],EBP
physicalRuntime_0048f6e8:
    LEA EDX,[ESI + 0x168]
physicalRuntime_0048f6ee:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0048f6f2:
    MOV dword ptr [ESP + 0x8],ECX
physicalRuntime_0048f6f6:
    MOV dword ptr [ESP + 0xc],EDX
physicalRuntime_0048f6fa:
    MOV ECX,EAX
physicalRuntime_0048f6fc:
    MOV byte ptr [ESP + 0x10],0x0
physicalRuntime_0048f701:
    CALL Native00691640
physicalRuntime_0048f706:
    MOV EDX,dword ptr [ESI + 0x3c8]
physicalRuntime_0048f70c:
    ADD EDI,0x20
physicalRuntime_0048f70f:
    INC EBP
physicalRuntime_0048f710:
    CMP EBP,EDX
physicalRuntime_0048f712:
    JL physicalRuntime_0048f6bd
physicalRuntime_0048f714:
    MOV EBP,dword ptr [ESP + 0xd8]
physicalRuntime_0048f71b:
    TEST EBX,EBX
physicalRuntime_0048f71d:
    JNZ physicalRuntime_0048f730
physicalRuntime_0048f71f:
    MOV ECX,ESI
physicalRuntime_0048f721:
    CALL Native004773ec
physicalRuntime_0048f726:
    ADD ESP,0xdc
physicalRuntime_0048f72c:
    POP EBX
physicalRuntime_0048f72d:
    POP ESI
physicalRuntime_0048f72e:
    POP EDI
physicalRuntime_0048f72f:
    RET
physicalRuntime_0048f730:
    LEA ECX,[ESI + 0x394]
physicalRuntime_0048f736:
    CALL Native006925d4
physicalRuntime_0048f73b:
    JMP physicalRuntime_0048f71f
physicalRuntime_0048f73d:
    FSTP ST(0)
physicalRuntime_0048f73f:
    JMP physicalRuntime_0048f3e4
physicalRuntime_0048f744:
    FSTP ST(0)
physicalRuntime_0048f746:
    JMP physicalRuntime_0048f589
