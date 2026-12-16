//Complete original00485150; recovery\native\output\garage_physical_lifecycle_tables\function_00485150.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00485150:
    PUSH EBP
physicalRuntime_00485151:
    MOV EBP,ESP
physicalRuntime_00485153:
    AND ESP,0xfffffff8
physicalRuntime_00485156:
    PUSH EBX
physicalRuntime_00485157:
    SUB ESP,0x1b4
physicalRuntime_0048515d:
    MOV EBX,ECX
physicalRuntime_0048515f:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00485161:
    MOV ECX,EBX
physicalRuntime_00485163:
    CALL dword ptr [EAX + 0x80]
physicalRuntime_00485169:
    MOVZX EAX,AL
physicalRuntime_0048516c:
    TEST EAX,EAX
physicalRuntime_0048516e:
    JZ physicalRuntime_0048517e
physicalRuntime_00485170:
    MOV ECX,dword ptr [EBX + 0x230]
physicalRuntime_00485176:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00485178:
    PUSH dword ptr [EBP + 0x8]
physicalRuntime_0048517b:
    CALL dword ptr [EAX + 0x40]
physicalRuntime_0048517e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931304]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
physicalRuntime_00485185:
    TEST EAX,EAX
physicalRuntime_00485187:
    JZ physicalRuntime_0048615a
physicalRuntime_0048518d:
    CALL physicalRuntimeDependency0064d7ec
physicalRuntime_00485192:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_00485198:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0048519a:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009786e0]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0048519f:
    PUSH 0x100
physicalRuntime_004851a4:
    CALL dword ptr [EAX + 0x104]
physicalRuntime_004851aa:
    XOR EDX,EDX
physicalRuntime_004851ac:
    CMP dword ptr [EBX + 0x1c0],0x0
physicalRuntime_004851b3:
    JLE physicalRuntime_0048522e
physicalRuntime_004851b5:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_004851b8:
    ADD EAX,EAX
physicalRuntime_004851ba:
    ADD EAX,EAX
physicalRuntime_004851bc:
    ADD EAX,EAX
physicalRuntime_004851be:
    ADD EAX,EAX
physicalRuntime_004851c0:
    ADD EAX,EAX
physicalRuntime_004851c2:
    MOV dword ptr [ESP],ESI
physicalRuntime_004851c5:
    MOV ESI,EAX
physicalRuntime_004851c7:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_004851cb:
    MOV EDI,EDX
physicalRuntime_004851cd:
    MOV ECX,dword ptr [EBX + 0x1c4]
physicalRuntime_004851d3:
    MOV EAX,0x40
physicalRuntime_004851d8:
    MOV EDX,0xff
physicalRuntime_004851dd:
    MOV byte ptr [ESP + 0x138],AL
physicalRuntime_004851e4:
    MOV byte ptr [ESP + 0x139],AL
physicalRuntime_004851eb:
    MOV byte ptr [ESP + 0x13a],DL
physicalRuntime_004851f2:
    MOV byte ptr [ESP + 0x13b],DL
physicalRuntime_004851f9:
    PUSH dword ptr [ESP + 0x138]
physicalRuntime_00485200:
    PUSH 0x3c23d70a
physicalRuntime_00485205:
    PUSH dword ptr [ESI + ECX*0x1 + 0x28]
physicalRuntime_00485209:
    PUSH dword ptr [ESI + ECX*0x1 + 0x24]
physicalRuntime_0048520d:
    PUSH dword ptr [ESI + ECX*0x1 + 0x20]
physicalRuntime_00485211:
    MOV ECX,0x1
physicalRuntime_00485216:
    CALL physicalRuntimeDependency0067eb70
physicalRuntime_0048521b:
    ADD ESI,0x40
physicalRuntime_0048521e:
    INC EDI
physicalRuntime_0048521f:
    CMP EDI,dword ptr [EBX + 0x1c0]
physicalRuntime_00485225:
    JL physicalRuntime_004851cd
physicalRuntime_00485227:
    MOV ESI,dword ptr [ESP]
physicalRuntime_0048522a:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_0048522e:
    XOR EDX,EDX
physicalRuntime_00485230:
    CMP dword ptr [EBX + 0x1e0],0x0
physicalRuntime_00485237:
    JLE physicalRuntime_004852d8
physicalRuntime_0048523d:
    LEA ECX,[EDX + EDX*0x1]
physicalRuntime_00485240:
    ADD ECX,ECX
physicalRuntime_00485242:
    LEA EAX,[ECX + ECX*0x1]
physicalRuntime_00485245:
    ADD EAX,ECX
physicalRuntime_00485247:
    MOV dword ptr [ESP + 0x8],EBX
physicalRuntime_0048524b:
    MOV dword ptr [ESP],ESI
physicalRuntime_0048524e:
    MOV EBX,EAX
physicalRuntime_00485250:
    MOV ESI,EDX
physicalRuntime_00485252:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_00485256:
    MOV EDI,dword ptr [ESP + 0x8]
physicalRuntime_0048525a:
    MOV EAX,dword ptr [EDI + 0x1e4]
physicalRuntime_00485260:
    MOV ECX,dword ptr [EBX + EAX*0x1]
physicalRuntime_00485263:
    MOV EDX,dword ptr [EDI + 0x1c4]
physicalRuntime_00485269:
    ADD ECX,ECX
physicalRuntime_0048526b:
    ADD ECX,ECX
physicalRuntime_0048526d:
    ADD ECX,ECX
physicalRuntime_0048526f:
    MOV EDI,dword ptr [EBX + EAX*0x1 + 0x4]
physicalRuntime_00485273:
    ADD EDI,EDI
physicalRuntime_00485275:
    ADD EDI,EDI
physicalRuntime_00485277:
    ADD EDI,EDI
physicalRuntime_00485279:
    MOV EAX,0xff
physicalRuntime_0048527e:
    MOV byte ptr [ESP + 0x13c],0x40
physicalRuntime_00485286:
    MOV byte ptr [ESP + 0x13d],AL
physicalRuntime_0048528d:
    MOV byte ptr [ESP + 0x13e],AL
physicalRuntime_00485294:
    MOV byte ptr [ESP + 0x13f],AL
physicalRuntime_0048529b:
    PUSH dword ptr [ESP + 0x13c]
physicalRuntime_004852a2:
    PUSH dword ptr [EDX + EDI*0x8 + 0x28]
physicalRuntime_004852a6:
    PUSH dword ptr [EDX + EDI*0x8 + 0x24]
physicalRuntime_004852aa:
    PUSH dword ptr [EDX + EDI*0x8 + 0x20]
physicalRuntime_004852ae:
    PUSH dword ptr [EDX + ECX*0x8 + 0x28]
physicalRuntime_004852b2:
    PUSH dword ptr [EDX + ECX*0x8 + 0x24]
physicalRuntime_004852b6:
    PUSH dword ptr [EDX + ECX*0x8 + 0x20]
physicalRuntime_004852ba:
    CALL physicalRuntimeDependency0067f8e8
physicalRuntime_004852bf:
    ADD EBX,0xc
physicalRuntime_004852c2:
    INC ESI
physicalRuntime_004852c3:
    MOV ECX,dword ptr [ESP + 0x8]
physicalRuntime_004852c7:
    CMP ESI,dword ptr [ECX + 0x1e0]
physicalRuntime_004852cd:
    JL physicalRuntime_00485256
physicalRuntime_004852cf:
    MOV EBX,ECX
physicalRuntime_004852d1:
    MOV ESI,dword ptr [ESP]
physicalRuntime_004852d4:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_004852d8:
    XOR EAX,EAX
physicalRuntime_004852da:
    CMP dword ptr [EBX + 0x1f0],0x0
physicalRuntime_004852e1:
    JLE physicalRuntime_00486059
physicalRuntime_004852e7:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_004852ea:
    ADD EDX,EDX
physicalRuntime_004852ec:
    SUB EDX,EAX
physicalRuntime_004852ee:
    LEA EDX,[EAX + EDX*0x4]
physicalRuntime_004852f1:
    LEA EDX,[EAX + EDX*0x4]
physicalRuntime_004852f4:
    ADD EDX,EDX
physicalRuntime_004852f6:
    ADD EDX,EDX
physicalRuntime_004852f8:
    ADD EDX,EDX
physicalRuntime_004852fa:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_004852fe:
    MOV dword ptr [ESP],ESI
physicalRuntime_00485301:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_00485305:
    MOV ESI,EDX
physicalRuntime_00485307:
    MOV EDI,dword ptr [EBX + 0x1f4]
physicalRuntime_0048530d:
    LEA EAX,[ESI + EDI*0x1]
physicalRuntime_00485310:
    MOV dword ptr [ESP + 0x10],EAX
physicalRuntime_00485314:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_00485319:
    MOVZX EAX,AL
physicalRuntime_0048531c:
    TEST EAX,EAX
physicalRuntime_0048531e:
    JZ physicalRuntime_00485338
physicalRuntime_00485320:
    LEA EAX,[ESP + 0x108]
physicalRuntime_00485327:
    MOV ECX,EBX
physicalRuntime_00485329:
    PUSH EAX
physicalRuntime_0048532a:
    MOV EDX,dword ptr [ESP + 0x10]
physicalRuntime_0048532e:
    CALL physicalRuntimeDependency00509208
physicalRuntime_00485333:
    JMP physicalRuntime_00485606
physicalRuntime_00485338:
    LEA EAX,[ESP + 0x108]
physicalRuntime_0048533f:
    PUSH dword ptr [EBX + 0x1c4]
physicalRuntime_00485345:
    PUSH EAX
physicalRuntime_00485346:
    MOV ECX,dword ptr [ESP + 0x18]
physicalRuntime_0048534a:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_0048534f:
    FLD dword ptr [ESP + 0x108]
physicalRuntime_00485356:
    FLD ST(0)
physicalRuntime_00485358:
    FLD dword ptr [ESI + EDI*0x1 + 0xa8]
physicalRuntime_0048535f:
    FMUL ST(1), ST(0)
physicalRuntime_00485361:
    FLD dword ptr [ESP + 0x114]
physicalRuntime_00485368:
    FLD ST(0)
physicalRuntime_0048536a:
    FLD dword ptr [ESI + EDI*0x1 + 0xac]
physicalRuntime_00485371:
    FMUL ST(1), ST(0)
physicalRuntime_00485373:
    FXCH ST(1)
physicalRuntime_00485375:
    FADDP ST(4), ST(0)
physicalRuntime_00485377:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_0048537e:
    FLD ST(0)
physicalRuntime_00485380:
    FLD ST(1)
physicalRuntime_00485382:
    FXCH ST(1)
physicalRuntime_00485384:
    FMUL dword ptr [ESI + EDI*0x1 + 0xb0]
physicalRuntime_0048538b:
    FADDP ST(6), ST(0)
physicalRuntime_0048538d:
    FLD ST(3)
physicalRuntime_0048538f:
    FXCH ST(6)
physicalRuntime_00485391:
    FSTP dword ptr [ESP + 0x74]
physicalRuntime_00485395:
    FLD ST(6)
physicalRuntime_00485397:
    FMUL dword ptr [ESI + EDI*0x1 + 0xb4]
physicalRuntime_0048539e:
    FXCH ST(6)
physicalRuntime_004853a0:
    FMUL dword ptr [ESI + EDI*0x1 + 0xb8]
physicalRuntime_004853a7:
    FADDP ST(6), ST(0)
physicalRuntime_004853a9:
    FLD ST(1)
physicalRuntime_004853ab:
    FMUL dword ptr [ESI + EDI*0x1 + 0xbc]
physicalRuntime_004853b2:
    FADDP ST(6), ST(0)
physicalRuntime_004853b4:
    FLD ST(6)
physicalRuntime_004853b6:
    FXCH ST(6)
physicalRuntime_004853b8:
    FSTP dword ptr [ESP + 0x80]
physicalRuntime_004853bf:
    FLD ST(3)
physicalRuntime_004853c1:
    FXCH ST(6)
physicalRuntime_004853c3:
    FMUL dword ptr [ESI + EDI*0x1 + 0xc0]
physicalRuntime_004853ca:
    FXCH ST(6)
physicalRuntime_004853cc:
    FMUL dword ptr [ESI + EDI*0x1 + 0xc4]
physicalRuntime_004853d3:
    FADDP ST(6), ST(0)
physicalRuntime_004853d5:
    FLD dword ptr [ESI + EDI*0x1 + 0xc8]
physicalRuntime_004853dc:
    FMUL ST(1), ST(0)
physicalRuntime_004853de:
    FXCH ST(1)
physicalRuntime_004853e0:
    FADDP ST(6), ST(0)
physicalRuntime_004853e2:
    FXCH ST(5)
physicalRuntime_004853e4:
    FSTP dword ptr [ESP + 0x8c]
physicalRuntime_004853eb:
    FLD dword ptr [ESI + EDI*0x1 + 0xcc]
physicalRuntime_004853f2:
    FMUL ST(6), ST(0)
physicalRuntime_004853f4:
    FXCH ST(6)
physicalRuntime_004853f6:
    FADD dword ptr [ESP + 0x12c]
physicalRuntime_004853fd:
    FXCH ST(3)
physicalRuntime_004853ff:
    FMUL dword ptr [ESI + EDI*0x1 + 0xd0]
physicalRuntime_00485406:
    FADDP ST(3), ST(0)
physicalRuntime_00485408:
    FMUL dword ptr [ESI + EDI*0x1 + 0xd4]
physicalRuntime_0048540f:
    FADDP ST(2), ST(0)
physicalRuntime_00485411:
    FXCH ST(1)
physicalRuntime_00485413:
    FSTP dword ptr [ESP + 0x98]
physicalRuntime_0048541a:
    FLD dword ptr [ESP + 0x10c]
physicalRuntime_00485421:
    FLD ST(0)
physicalRuntime_00485423:
    FMULP ST(3), ST(0)
physicalRuntime_00485425:
    FLD dword ptr [ESP + 0x118]
physicalRuntime_0048542c:
    FLD ST(0)
physicalRuntime_0048542e:
    FMULP ST(3), ST(0)
physicalRuntime_00485430:
    FXCH ST(2)
physicalRuntime_00485432:
    FADDP ST(3), ST(0)
physicalRuntime_00485434:
    FLD ST(1)
physicalRuntime_00485436:
    FLD dword ptr [ESP + 0x124]
physicalRuntime_0048543d:
    FLD ST(0)
physicalRuntime_0048543f:
    FMUL dword ptr [ESI + EDI*0x1 + 0xb0]
physicalRuntime_00485446:
    FADDP ST(5), ST(0)
physicalRuntime_00485448:
    FLD ST(3)
physicalRuntime_0048544a:
    FXCH ST(5)
physicalRuntime_0048544c:
    FSTP dword ptr [ESP + 0x78]
physicalRuntime_00485450:
    FLD ST(2)
physicalRuntime_00485452:
    FMUL dword ptr [ESI + EDI*0x1 + 0xb4]
physicalRuntime_00485459:
    FXCH ST(5)
physicalRuntime_0048545b:
    FMUL dword ptr [ESI + EDI*0x1 + 0xb8]
physicalRuntime_00485462:
    FADDP ST(5), ST(0)
physicalRuntime_00485464:
    FLD ST(0)
physicalRuntime_00485466:
    FMUL dword ptr [ESI + EDI*0x1 + 0xbc]
physicalRuntime_0048546d:
    FADDP ST(5), ST(0)
physicalRuntime_0048546f:
    FLD ST(2)
physicalRuntime_00485471:
    FXCH ST(5)
physicalRuntime_00485473:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_0048547a:
    FXCH ST(2)
physicalRuntime_0048547c:
    FMUL st(0), ST(6)
physicalRuntime_0048547e:
    FXCH ST(4)
physicalRuntime_00485480:
    FMUL dword ptr [ESI + EDI*0x1 + 0xc0]
physicalRuntime_00485487:
    FLD dword ptr [ESI + EDI*0x1 + 0xc4]
physicalRuntime_0048548e:
    FMUL ST(2), ST(0)
physicalRuntime_00485490:
    FXCH ST(2)
physicalRuntime_00485492:
    FADDP ST(1), ST(0)
physicalRuntime_00485494:
    FLD ST(2)
physicalRuntime_00485496:
    FMUL st(0), ST(6)
physicalRuntime_00485498:
    FADDP ST(1), ST(0)
physicalRuntime_0048549a:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_004854a1:
    FXCH ST(3)
physicalRuntime_004854a3:
    FADD dword ptr [ESP + 0x130]
physicalRuntime_004854aa:
    FXCH ST(2)
physicalRuntime_004854ac:
    FMUL dword ptr [ESI + EDI*0x1 + 0xd0]
physicalRuntime_004854b3:
    FADDP ST(2), ST(0)
physicalRuntime_004854b5:
    FMUL dword ptr [ESI + EDI*0x1 + 0xd4]
physicalRuntime_004854bc:
    FADDP ST(1), ST(0)
physicalRuntime_004854be:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_004854c5:
    FLD dword ptr [ESP + 0x110]
physicalRuntime_004854cc:
    FLD dword ptr [ESP + 0x11c]
physicalRuntime_004854d3:
    FMUL ST(2), ST(0)
physicalRuntime_004854d5:
    FLD dword ptr [ESI + EDI*0x1 + 0xa8]
physicalRuntime_004854dc:
    FMUL st(0), ST(2)
physicalRuntime_004854de:
    FLD dword ptr [ESI + EDI*0x1 + 0xac]
physicalRuntime_004854e5:
    FMUL st(0), ST(2)
physicalRuntime_004854e7:
    FADDP ST(1), ST(0)
physicalRuntime_004854e9:
    FLD dword ptr [ESP + 0x128]
physicalRuntime_004854f0:
    FMUL ST(5), ST(0)
physicalRuntime_004854f2:
    FLD dword ptr [ESI + EDI*0x1 + 0xb0]
physicalRuntime_004854f9:
    FMUL st(0), ST(1)
physicalRuntime_004854fb:
    FADDP ST(2), ST(0)
physicalRuntime_004854fd:
    FXCH ST(1)
physicalRuntime_004854ff:
    FSTP dword ptr [ESP + 0x7c]
physicalRuntime_00485503:
    FLD dword ptr [ESI + EDI*0x1 + 0xb4]
physicalRuntime_0048550a:
    FMUL st(0), ST(3)
physicalRuntime_0048550c:
    FLD dword ptr [ESI + EDI*0x1 + 0xb8]
physicalRuntime_00485513:
    FMUL st(0), ST(3)
physicalRuntime_00485515:
    FADDP ST(1), ST(0)
physicalRuntime_00485517:
    FLD dword ptr [ESI + EDI*0x1 + 0xbc]
physicalRuntime_0048551e:
    FMUL st(0), ST(2)
physicalRuntime_00485520:
    FADDP ST(1), ST(0)
physicalRuntime_00485522:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_00485529:
    FLD dword ptr [ESI + EDI*0x1 + 0xc0]
physicalRuntime_00485530:
    FMUL st(0), ST(3)
physicalRuntime_00485532:
    FADDP ST(4), ST(0)
physicalRuntime_00485534:
    FXCH ST(4)
physicalRuntime_00485536:
    FADDP ST(3), ST(0)
physicalRuntime_00485538:
    FXCH ST(2)
physicalRuntime_0048553a:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_00485541:
    FMULP ST(3), ST(0)
physicalRuntime_00485543:
    FXCH ST(2)
physicalRuntime_00485545:
    FADD dword ptr [ESP + 0x134]
physicalRuntime_0048554c:
    FXCH ST(2)
physicalRuntime_0048554e:
    FMUL dword ptr [ESI + EDI*0x1 + 0xd0]
physicalRuntime_00485555:
    FADDP ST(2), ST(0)
physicalRuntime_00485557:
    FMUL dword ptr [ESI + EDI*0x1 + 0xd4]
physicalRuntime_0048555e:
    FADDP ST(1), ST(0)
physicalRuntime_00485560:
    FSTP dword ptr [ESP + 0xa0]
physicalRuntime_00485567:
    MOV EAX,dword ptr [ESP + 0x74]
physicalRuntime_0048556b:
    MOV dword ptr [ESP + 0x108],EAX
physicalRuntime_00485572:
    MOV EAX,dword ptr [ESP + 0x78]
physicalRuntime_00485576:
    MOV dword ptr [ESP + 0x10c],EAX
physicalRuntime_0048557d:
    MOV EAX,dword ptr [ESP + 0x7c]
physicalRuntime_00485581:
    MOV dword ptr [ESP + 0x110],EAX
physicalRuntime_00485588:
    MOV EAX,dword ptr [ESP + 0x80]
physicalRuntime_0048558f:
    MOV dword ptr [ESP + 0x114],EAX
physicalRuntime_00485596:
    MOV EAX,dword ptr [ESP + 0x84]
physicalRuntime_0048559d:
    MOV dword ptr [ESP + 0x118],EAX
physicalRuntime_004855a4:
    MOV EAX,dword ptr [ESP + 0x88]
physicalRuntime_004855ab:
    MOV dword ptr [ESP + 0x11c],EAX
physicalRuntime_004855b2:
    MOV EAX,dword ptr [ESP + 0x8c]
physicalRuntime_004855b9:
    MOV dword ptr [ESP + 0x120],EAX
physicalRuntime_004855c0:
    MOV EAX,dword ptr [ESP + 0x90]
physicalRuntime_004855c7:
    MOV dword ptr [ESP + 0x124],EAX
physicalRuntime_004855ce:
    MOV EAX,dword ptr [ESP + 0x94]
physicalRuntime_004855d5:
    MOV dword ptr [ESP + 0x128],EAX
physicalRuntime_004855dc:
    MOV EAX,dword ptr [ESP + 0x98]
physicalRuntime_004855e3:
    MOV dword ptr [ESP + 0x12c],EAX
physicalRuntime_004855ea:
    MOV EAX,dword ptr [ESP + 0x9c]
physicalRuntime_004855f1:
    MOV dword ptr [ESP + 0x130],EAX
physicalRuntime_004855f8:
    MOV EAX,dword ptr [ESP + 0xa0]
physicalRuntime_004855ff:
    MOV dword ptr [ESP + 0x134],EAX
physicalRuntime_00485606:
    MOV EDX,dword ptr [EBX + 0x22c]
physicalRuntime_0048560c:
    TEST EDX,EDX
physicalRuntime_0048560e:
    JL physicalRuntime_0048562b
physicalRuntime_00485610:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_00485613:
    ADD EAX,EAX
physicalRuntime_00485615:
    SUB EAX,EDX
physicalRuntime_00485617:
    LEA EAX,[EDX + EAX*0x4]
physicalRuntime_0048561a:
    LEA EDX,[EDX + EAX*0x4]
physicalRuntime_0048561d:
    ADD EDX,EDX
physicalRuntime_0048561f:
    ADD EDX,EDX
physicalRuntime_00485621:
    ADD EDX,EDX
physicalRuntime_00485623:
    ADD EDX,dword ptr [EBX + 0x1f4]
physicalRuntime_00485629:
    JMP physicalRuntime_0048562d
physicalRuntime_0048562b:
    XOR EDX,EDX
physicalRuntime_0048562d:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_00485631:
    CMP EAX,EDX
physicalRuntime_00485633:
    JZ physicalRuntime_004861eb
physicalRuntime_00485639:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0048563f:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00485641:
    LEA EDX,[ESP + 0x108]
physicalRuntime_00485648:
    PUSH EDX
physicalRuntime_00485649:
    PUSH 0x100
physicalRuntime_0048564e:
    CALL dword ptr [EAX + 0x100]
physicalRuntime_00485654:
    XOR EAX,EAX
physicalRuntime_00485656:
    CMP dword ptr [ESI + EDI*0x1 + 0x8c],0x0
physicalRuntime_0048565e:
    JLE physicalRuntime_00485b42
physicalRuntime_00485664:
    LEA EDX,[EAX + EAX*0x4]
physicalRuntime_00485667:
    ADD EDX,EDX
physicalRuntime_00485669:
    ADD EDX,EDX
physicalRuntime_0048566b:
    SUB EDX,EAX
physicalRuntime_0048566d:
    ADD EDX,EDX
physicalRuntime_0048566f:
    ADD EDX,EDX
physicalRuntime_00485671:
    ADD EDX,EDX
physicalRuntime_00485673:
    MOV dword ptr [ESP + 0x40],EDX
physicalRuntime_00485677:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0048567a:
    ADD EDX,EDX
physicalRuntime_0048567c:
    LEA ECX,[EDX + EDX*0x1]
physicalRuntime_0048567f:
    ADD ECX,EDX
physicalRuntime_00485681:
    MOV dword ptr [ESP + 0x3c],ECX
physicalRuntime_00485685:
    MOV dword ptr [ESP + 0x1c],EAX
physicalRuntime_00485689:
    MOV dword ptr [ESP + 0x18],EDI
physicalRuntime_0048568d:
    MOV dword ptr [ESP + 0x14],ESI
physicalRuntime_00485691:
    MOV ESI,ECX
physicalRuntime_00485693:
    MOV EDI,dword ptr [ESP + 0x40]
physicalRuntime_00485697:
    MOV dword ptr [ESP + 0x8],EBX
physicalRuntime_0048569b:
    MOV EDX,dword ptr [ESP + 0x14]
physicalRuntime_0048569f:
    MOV ECX,dword ptr [ESP + 0x18]
physicalRuntime_004856a3:
    MOV EBX,dword ptr [EDX + ECX*0x1 + 0x90]
physicalRuntime_004856aa:
    LEA EAX,[EDI + EBX*0x1]
physicalRuntime_004856ad:
    MOV dword ptr [ESP + 0x20],EAX
physicalRuntime_004856b1:
    MOV EAX,dword ptr [EDX + ECX*0x1 + 0xa0]
physicalRuntime_004856b8:
    MOVZX EAX,byte ptr [ESI + EAX*0x1 + 0x4]
physicalRuntime_004856bd:
    MOV EDX,dword ptr [ESP + 0x8]
physicalRuntime_004856c1:
    TEST dword ptr [EDX + 0x108],EAX
physicalRuntime_004856c7:
    JZ physicalRuntime_004856d5
physicalRuntime_004856c9:
    MOV EAX,0xff40
physicalRuntime_004856ce:
    OR EAX,0xff400000
physicalRuntime_004856d3:
    JMP physicalRuntime_004856df
physicalRuntime_004856d5:
    MOV EAX,0x1040
physicalRuntime_004856da:
    OR EAX,0xff400000
physicalRuntime_004856df:
    MOV dword ptr [ESP + 0x1ac],EAX
physicalRuntime_004856e6:
    PUSH EAX
physicalRuntime_004856e7:
    PUSH dword ptr [EDI + EBX*0x1 + 0x60]
physicalRuntime_004856eb:
    MOV ECX,dword ptr [ESP + 0x28]
physicalRuntime_004856ef:
    CALL physicalRuntimeDependency0067f3fc
physicalRuntime_004856f4:
    MOV ECX,dword ptr [ESP + 0x20]
physicalRuntime_004856f8:
    ADD ECX,0xc
physicalRuntime_004856fb:
    PUSH dword ptr [ESP + 0x1ac]
physicalRuntime_00485702:
    PUSH dword ptr [EDI + EBX*0x1 + 0x60]
physicalRuntime_00485706:
    CALL physicalRuntimeDependency0067f3fc
physicalRuntime_0048570b:
    PUSH dword ptr [ESP + 0x1ac]
physicalRuntime_00485712:
    PUSH dword ptr [EDI + EBX*0x1 + 0x14]
physicalRuntime_00485716:
    PUSH dword ptr [EDI + EBX*0x1 + 0x10]
physicalRuntime_0048571a:
    PUSH dword ptr [EDI + EBX*0x1 + 0xc]
physicalRuntime_0048571e:
    PUSH dword ptr [EDI + EBX*0x1 + 0x8]
physicalRuntime_00485722:
    PUSH dword ptr [EDI + EBX*0x1 + 0x4]
physicalRuntime_00485726:
    PUSH dword ptr [EDI + EBX*0x1]
physicalRuntime_00485729:
    CALL physicalRuntimeDependency0067f8e8
physicalRuntime_0048572e:
    FLD dword ptr [EDI + EBX*0x1 + 0x18]
physicalRuntime_00485732:
    FABS
physicalRuntime_00485734:
    FLD dword ptr [physicalRuntimeConstant008fab28]
physicalRuntime_0048573a:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_0048573e:
    FCOMP dword ptr [physicalRuntimeConstant008fab24]
physicalRuntime_00485744:
    FNSTSW AX
physicalRuntime_00485746:
    SAHF
physicalRuntime_00485747:
    JC physicalRuntime_00485787
physicalRuntime_00485749:
    FLD dword ptr [EDI + EBX*0x1 + 0x1c]
physicalRuntime_0048574d:
    FST dword ptr [ESP + 0x38]
physicalRuntime_00485751:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00485755:
    FLD ST(0)
physicalRuntime_00485757:
    FMULP ST(2), ST(0)
physicalRuntime_00485759:
    FLD dword ptr [EDI + EBX*0x1 + 0x20]
physicalRuntime_0048575d:
    FLD ST(0)
physicalRuntime_0048575f:
    FSUB st(0), ST(3)
physicalRuntime_00485761:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_00485765:
    FLD ST(1)
physicalRuntime_00485767:
    FLD dword ptr [EDI + EBX*0x1 + 0x18]
physicalRuntime_0048576b:
    FMUL ST(1), ST(0)
physicalRuntime_0048576d:
    FXCH ST(2)
physicalRuntime_0048576f:
    FMUL ST(3), ST(0)
physicalRuntime_00485771:
    FXCH ST(3)
physicalRuntime_00485773:
    FADDP ST(1), ST(0)
physicalRuntime_00485775:
    FXCH ST(1)
physicalRuntime_00485777:
    FSUB ST(3), ST(0)
physicalRuntime_00485779:
    FXCH ST(1)
physicalRuntime_0048577b:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0048577f:
    FXCH ST(2)
physicalRuntime_00485781:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_00485785:
    JMP physicalRuntime_004857bf
physicalRuntime_00485787:
    FLD dword ptr [EDI + EBX*0x1 + 0x1c]
physicalRuntime_0048578b:
    FST dword ptr [ESP + 0x38]
physicalRuntime_0048578f:
    FLD dword ptr [EDI + EBX*0x1 + 0x20]
physicalRuntime_00485793:
    FLD ST(0)
physicalRuntime_00485795:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00485799:
    FLD ST(0)
physicalRuntime_0048579b:
    FMUL st(0), ST(4)
physicalRuntime_0048579d:
    FLD ST(1)
physicalRuntime_0048579f:
    FMUL st(0), ST(4)
physicalRuntime_004857a1:
    FADDP ST(1), ST(0)
physicalRuntime_004857a3:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_004857a7:
    FLD dword ptr [EDI + EBX*0x1 + 0x18]
physicalRuntime_004857ab:
    FMUL ST(1), ST(0)
physicalRuntime_004857ad:
    FXCH ST(1)
physicalRuntime_004857af:
    FSUB ST(2), ST(0)
physicalRuntime_004857b1:
    FXCH ST(2)
physicalRuntime_004857b3:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_004857b7:
    FXCH ST(3)
physicalRuntime_004857b9:
    FSUBP ST(1), ST(0)
physicalRuntime_004857bb:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_004857bf:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004857c3:
    FMUL st(0), ST(0)
physicalRuntime_004857c5:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004857c9:
    FMUL st(0), ST(0)
physicalRuntime_004857cb:
    FADDP ST(1), ST(0)
physicalRuntime_004857cd:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004857d1:
    FMUL st(0), ST(0)
physicalRuntime_004857d3:
    FADDP ST(1), ST(0)
physicalRuntime_004857d5:
    FSQRT
physicalRuntime_004857d7:
    FCOM dword ptr [ESP + 0x2c]
physicalRuntime_004857db:
    FNSTSW AX
physicalRuntime_004857dd:
    SAHF
physicalRuntime_004857de:
    JZ physicalRuntime_004861c6
physicalRuntime_004857e4:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004857e8:
    FDIV st(0), ST(1)
physicalRuntime_004857ea:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_004857ee:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004857f2:
    FDIV st(0), ST(1)
physicalRuntime_004857f4:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_004857f8:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004857fc:
    FDIVRP ST(1), ST(0)
physicalRuntime_004857fe:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_00485802:
    FLD dword ptr [EDI + EBX*0x1 + 0x60]
physicalRuntime_00485806:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_0048580a:
    FMUL st(0), ST(1)
physicalRuntime_0048580c:
    FST dword ptr [ESP + 0x30]
physicalRuntime_00485810:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_00485814:
    FMUL st(0), ST(2)
physicalRuntime_00485816:
    FST dword ptr [ESP + 0x28]
physicalRuntime_0048581a:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_0048581e:
    FMULP ST(3), ST(0)
physicalRuntime_00485820:
    FLD ST(3)
physicalRuntime_00485822:
    FMUL st(0), ST(1)
physicalRuntime_00485824:
    FXCH ST(3)
physicalRuntime_00485826:
    FST dword ptr [ESP + 0x34]
physicalRuntime_0048582a:
    FXCH ST(2)
physicalRuntime_0048582c:
    FMUL ST(4), ST(0)
physicalRuntime_0048582e:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_00485832:
    FLD ST(0)
physicalRuntime_00485834:
    FMUL st(0), ST(4)
physicalRuntime_00485836:
    FSUBP ST(5), ST(0)
physicalRuntime_00485838:
    FLD ST(6)
physicalRuntime_0048583a:
    FMULP ST(4), ST(0)
physicalRuntime_0048583c:
    FXCH ST(5)
physicalRuntime_0048583e:
    FSUBP ST(3), ST(0)
physicalRuntime_00485840:
    FMULP ST(4), ST(0)
physicalRuntime_00485842:
    FMULP ST(4), ST(0)
physicalRuntime_00485844:
    FST dword ptr [ESP + 0x24]
physicalRuntime_00485848:
    FXCH ST(3)
physicalRuntime_0048584a:
    FSUBP ST(2), ST(0)
physicalRuntime_0048584c:
    FLD ST(0)
physicalRuntime_0048584e:
    FXCH ST(2)
physicalRuntime_00485850:
    FST dword ptr [ESP + 0x38]
physicalRuntime_00485854:
    FXCH ST(2)
physicalRuntime_00485856:
    FMUL st(0), ST(0)
physicalRuntime_00485858:
    FXCH ST(3)
physicalRuntime_0048585a:
    FMUL st(0), ST(0)
physicalRuntime_0048585c:
    FADDP ST(3), ST(0)
physicalRuntime_0048585e:
    FXCH ST(1)
physicalRuntime_00485860:
    FMUL st(0), ST(0)
physicalRuntime_00485862:
    FADDP ST(2), ST(0)
physicalRuntime_00485864:
    FXCH ST(1)
physicalRuntime_00485866:
    FSQRT
physicalRuntime_00485868:
    FCOM dword ptr [ESP + 0x2c]
physicalRuntime_0048586c:
    FNSTSW AX
physicalRuntime_0048586e:
    SAHF
physicalRuntime_0048586f:
    FLD dword ptr [EDI + EBX*0x1 + 0x60]
physicalRuntime_00485873:
    JZ physicalRuntime_004861a9
physicalRuntime_00485879:
    FXCH ST(1)
physicalRuntime_0048587b:
    FDIV ST(2), ST(0)
physicalRuntime_0048587d:
    FXCH ST(2)
physicalRuntime_0048587f:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_00485883:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00485887:
    FDIV st(0), ST(2)
physicalRuntime_00485889:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0048588d:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_00485891:
    FDIVRP ST(2), ST(0)
physicalRuntime_00485893:
    FXCH ST(1)
physicalRuntime_00485895:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_00485899:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0048589d:
    FMUL st(0), ST(1)
physicalRuntime_0048589f:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_004858a3:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004858a7:
    FMUL st(0), ST(1)
physicalRuntime_004858a9:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_004858ad:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_004858b1:
    FMULP ST(1), ST(0)
physicalRuntime_004858b3:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_004858b7:
    FLD dword ptr [EDI + EBX*0x1]
physicalRuntime_004858ba:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004858be:
    FADD ST(1), ST(0)
physicalRuntime_004858c0:
    FLD dword ptr [EDI + EBX*0x1 + 0x4]
physicalRuntime_004858c4:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004858c8:
    FADD ST(1), ST(0)
physicalRuntime_004858ca:
    FLD dword ptr [EDI + EBX*0x1 + 0x8]
physicalRuntime_004858ce:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004858d2:
    FADD ST(1), ST(0)
physicalRuntime_004858d4:
    FXCH ST(5)
physicalRuntime_004858d6:
    FSTP dword ptr [ESP + 0x198]
physicalRuntime_004858dd:
    FXCH ST(2)
physicalRuntime_004858df:
    FSTP dword ptr [ESP + 0x19c]
physicalRuntime_004858e6:
    FXCH ST(1)
physicalRuntime_004858e8:
    FSTP dword ptr [ESP + 0x1a0]
physicalRuntime_004858ef:
    FLD dword ptr [EDI + EBX*0x1 + 0xc]
physicalRuntime_004858f3:
    FADDP ST(2), ST(0)
physicalRuntime_004858f5:
    FLD dword ptr [EDI + EBX*0x1 + 0x10]
physicalRuntime_004858f9:
    FADDP ST(1), ST(0)
physicalRuntime_004858fb:
    FLD dword ptr [EDI + EBX*0x1 + 0x14]
physicalRuntime_004858ff:
    FADDP ST(3), ST(0)
physicalRuntime_00485901:
    FXCH ST(1)
physicalRuntime_00485903:
    FSTP dword ptr [ESP + 0x18c]
physicalRuntime_0048590a:
    FSTP dword ptr [ESP + 0x190]
physicalRuntime_00485911:
    FSTP dword ptr [ESP + 0x194]
physicalRuntime_00485918:
    PUSH dword ptr [ESP + 0x1ac]
physicalRuntime_0048591f:
    PUSH dword ptr [ESP + 0x198]
physicalRuntime_00485926:
    PUSH dword ptr [ESP + 0x198]
physicalRuntime_0048592d:
    PUSH dword ptr [ESP + 0x198]
physicalRuntime_00485934:
    PUSH dword ptr [ESP + 0x1b0]
physicalRuntime_0048593b:
    PUSH dword ptr [ESP + 0x1b0]
physicalRuntime_00485942:
    PUSH dword ptr [ESP + 0x1b0]
physicalRuntime_00485949:
    CALL physicalRuntimeDependency0067f8e8
physicalRuntime_0048594e:
    FLD dword ptr [EDI + EBX*0x1]
physicalRuntime_00485951:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_00485955:
    FSUB ST(1), ST(0)
physicalRuntime_00485957:
    FLD dword ptr [EDI + EBX*0x1 + 0x4]
physicalRuntime_0048595b:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0048595f:
    FSUB ST(1), ST(0)
physicalRuntime_00485961:
    FLD dword ptr [EDI + EBX*0x1 + 0x8]
physicalRuntime_00485965:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_00485969:
    FSUB ST(1), ST(0)
physicalRuntime_0048596b:
    FXCH ST(5)
physicalRuntime_0048596d:
    FSTP dword ptr [ESP + 0x180]
physicalRuntime_00485974:
    FXCH ST(2)
physicalRuntime_00485976:
    FSTP dword ptr [ESP + 0x184]
physicalRuntime_0048597d:
    FXCH ST(1)
physicalRuntime_0048597f:
    FSTP dword ptr [ESP + 0x188]
physicalRuntime_00485986:
    FLD dword ptr [EDI + EBX*0x1 + 0xc]
physicalRuntime_0048598a:
    FSUBRP ST(2), ST(0)
physicalRuntime_0048598c:
    FLD dword ptr [EDI + EBX*0x1 + 0x10]
physicalRuntime_00485990:
    FSUBRP ST(1), ST(0)
physicalRuntime_00485992:
    FLD dword ptr [EDI + EBX*0x1 + 0x14]
physicalRuntime_00485996:
    FSUBRP ST(3), ST(0)
physicalRuntime_00485998:
    FXCH ST(1)
physicalRuntime_0048599a:
    FSTP dword ptr [ESP + 0x174]
physicalRuntime_004859a1:
    FSTP dword ptr [ESP + 0x178]
physicalRuntime_004859a8:
    FSTP dword ptr [ESP + 0x17c]
physicalRuntime_004859af:
    PUSH dword ptr [ESP + 0x1ac]
physicalRuntime_004859b6:
    PUSH dword ptr [ESP + 0x180]
physicalRuntime_004859bd:
    PUSH dword ptr [ESP + 0x180]
physicalRuntime_004859c4:
    PUSH dword ptr [ESP + 0x180]
physicalRuntime_004859cb:
    PUSH dword ptr [ESP + 0x198]
physicalRuntime_004859d2:
    PUSH dword ptr [ESP + 0x198]
physicalRuntime_004859d9:
    PUSH dword ptr [ESP + 0x198]
physicalRuntime_004859e0:
    CALL physicalRuntimeDependency0067f8e8
physicalRuntime_004859e5:
    FLD dword ptr [EDI + EBX*0x1]
physicalRuntime_004859e8:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004859ec:
    FADD ST(1), ST(0)
physicalRuntime_004859ee:
    FLD dword ptr [EDI + EBX*0x1 + 0x4]
physicalRuntime_004859f2:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004859f6:
    FADD ST(1), ST(0)
physicalRuntime_004859f8:
    FLD dword ptr [EDI + EBX*0x1 + 0x8]
physicalRuntime_004859fc:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_00485a00:
    FADD ST(1), ST(0)
physicalRuntime_00485a02:
    FXCH ST(5)
physicalRuntime_00485a04:
    FSTP dword ptr [ESP + 0x168]
physicalRuntime_00485a0b:
    FXCH ST(2)
physicalRuntime_00485a0d:
    FSTP dword ptr [ESP + 0x16c]
physicalRuntime_00485a14:
    FXCH ST(1)
physicalRuntime_00485a16:
    FSTP dword ptr [ESP + 0x170]
physicalRuntime_00485a1d:
    FLD dword ptr [EDI + EBX*0x1 + 0xc]
physicalRuntime_00485a21:
    FADDP ST(2), ST(0)
physicalRuntime_00485a23:
    FLD dword ptr [EDI + EBX*0x1 + 0x10]
physicalRuntime_00485a27:
    FADDP ST(1), ST(0)
physicalRuntime_00485a29:
    FLD dword ptr [EDI + EBX*0x1 + 0x14]
physicalRuntime_00485a2d:
    FADDP ST(3), ST(0)
physicalRuntime_00485a2f:
    FXCH ST(1)
physicalRuntime_00485a31:
    FSTP dword ptr [ESP + 0x15c]
physicalRuntime_00485a38:
    FSTP dword ptr [ESP + 0x160]
physicalRuntime_00485a3f:
    FSTP dword ptr [ESP + 0x164]
physicalRuntime_00485a46:
    PUSH dword ptr [ESP + 0x1ac]
physicalRuntime_00485a4d:
    PUSH dword ptr [ESP + 0x168]
physicalRuntime_00485a54:
    PUSH dword ptr [ESP + 0x168]
physicalRuntime_00485a5b:
    PUSH dword ptr [ESP + 0x168]
physicalRuntime_00485a62:
    PUSH dword ptr [ESP + 0x180]
physicalRuntime_00485a69:
    PUSH dword ptr [ESP + 0x180]
physicalRuntime_00485a70:
    PUSH dword ptr [ESP + 0x180]
physicalRuntime_00485a77:
    CALL physicalRuntimeDependency0067f8e8
physicalRuntime_00485a7c:
    FLD dword ptr [EDI + EBX*0x1]
physicalRuntime_00485a7f:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00485a83:
    FSUB ST(1), ST(0)
physicalRuntime_00485a85:
    FLD dword ptr [EDI + EBX*0x1 + 0x4]
physicalRuntime_00485a89:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00485a8d:
    FSUB ST(1), ST(0)
physicalRuntime_00485a8f:
    FLD dword ptr [EDI + EBX*0x1 + 0x8]
physicalRuntime_00485a93:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_00485a97:
    FSUB ST(1), ST(0)
physicalRuntime_00485a99:
    FXCH ST(5)
physicalRuntime_00485a9b:
    FSTP dword ptr [ESP + 0x150]
physicalRuntime_00485aa2:
    FXCH ST(2)
physicalRuntime_00485aa4:
    FSTP dword ptr [ESP + 0x154]
physicalRuntime_00485aab:
    FXCH ST(1)
physicalRuntime_00485aad:
    FSTP dword ptr [ESP + 0x158]
physicalRuntime_00485ab4:
    FLD dword ptr [EDI + EBX*0x1 + 0xc]
physicalRuntime_00485ab8:
    FSUBRP ST(2), ST(0)
physicalRuntime_00485aba:
    FLD dword ptr [EDI + EBX*0x1 + 0x10]
physicalRuntime_00485abe:
    FSUBRP ST(1), ST(0)
physicalRuntime_00485ac0:
    FLD dword ptr [EDI + EBX*0x1 + 0x14]
physicalRuntime_00485ac4:
    FSUBRP ST(3), ST(0)
physicalRuntime_00485ac6:
    FXCH ST(1)
physicalRuntime_00485ac8:
    FSTP dword ptr [ESP + 0x144]
physicalRuntime_00485acf:
    FSTP dword ptr [ESP + 0x148]
physicalRuntime_00485ad6:
    FSTP dword ptr [ESP + 0x14c]
physicalRuntime_00485add:
    PUSH dword ptr [ESP + 0x1ac]
physicalRuntime_00485ae4:
    PUSH dword ptr [ESP + 0x150]
physicalRuntime_00485aeb:
    PUSH dword ptr [ESP + 0x150]
physicalRuntime_00485af2:
    PUSH dword ptr [ESP + 0x150]
physicalRuntime_00485af9:
    PUSH dword ptr [ESP + 0x168]
physicalRuntime_00485b00:
    PUSH dword ptr [ESP + 0x168]
physicalRuntime_00485b07:
    PUSH dword ptr [ESP + 0x168]
physicalRuntime_00485b0e:
    CALL physicalRuntimeDependency0067f8e8
physicalRuntime_00485b13:
    ADD EDI,0x98
physicalRuntime_00485b19:
    ADD ESI,0xc
physicalRuntime_00485b1c:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_00485b20:
    INC EAX
physicalRuntime_00485b21:
    MOV EDX,dword ptr [ESP + 0x14]
physicalRuntime_00485b25:
    MOV ECX,dword ptr [ESP + 0x18]
physicalRuntime_00485b29:
    MOV dword ptr [ESP + 0x1c],EAX
physicalRuntime_00485b2d:
    CMP EAX,dword ptr [EDX + ECX*0x1 + 0x8c]
physicalRuntime_00485b34:
    JL physicalRuntime_0048569b
physicalRuntime_00485b3a:
    MOV EDI,ECX
physicalRuntime_00485b3c:
    MOV ESI,EDX
physicalRuntime_00485b3e:
    MOV EBX,dword ptr [ESP + 0x8]
physicalRuntime_00485b42:
    FLD dword ptr [ESI + EDI*0x1 + 0x160]
physicalRuntime_00485b49:
    FCOMP qword ptr [physicalRuntimeConstant008fa9d0]
physicalRuntime_00485b4f:
    FNSTSW AX
physicalRuntime_00485b51:
    SAHF
physicalRuntime_00485b52:
    JZ physicalRuntime_00486037
physicalRuntime_00485b58:
    MOV EAX,0xff
physicalRuntime_00485b5d:
    MOV byte ptr [ESP + 0x140],AL
physicalRuntime_00485b64:
    MOV byte ptr [ESP + 0x141],0x0
physicalRuntime_00485b6c:
    MOV byte ptr [ESP + 0x142],0x40
physicalRuntime_00485b74:
    MOV byte ptr [ESP + 0x143],AL
physicalRuntime_00485b7b:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_00485b7f:
    LEA ECX,[EAX + 0x100]
physicalRuntime_00485b85:
    PUSH dword ptr [ESP + 0x140]
physicalRuntime_00485b8c:
    PUSH dword ptr [ESI + EDI*0x1 + 0x160]
physicalRuntime_00485b93:
    CALL physicalRuntimeDependency0067f3fc
physicalRuntime_00485b98:
    MOV ECX,dword ptr [ESP + 0x10]
physicalRuntime_00485b9c:
    ADD ECX,0x10c
physicalRuntime_00485ba2:
    PUSH dword ptr [ESP + 0x140]
physicalRuntime_00485ba9:
    PUSH dword ptr [ESI + EDI*0x1 + 0x160]
physicalRuntime_00485bb0:
    CALL physicalRuntimeDependency0067f3fc
physicalRuntime_00485bb5:
    PUSH dword ptr [ESP + 0x140]
physicalRuntime_00485bbc:
    PUSH dword ptr [ESI + EDI*0x1 + 0x114]
physicalRuntime_00485bc3:
    PUSH dword ptr [ESI + EDI*0x1 + 0x110]
physicalRuntime_00485bca:
    PUSH dword ptr [ESI + EDI*0x1 + 0x10c]
physicalRuntime_00485bd1:
    PUSH dword ptr [ESI + EDI*0x1 + 0x108]
physicalRuntime_00485bd8:
    PUSH dword ptr [ESI + EDI*0x1 + 0x104]
physicalRuntime_00485bdf:
    PUSH dword ptr [ESI + EDI*0x1 + 0x100]
physicalRuntime_00485be6:
    CALL physicalRuntimeDependency0067f8e8
physicalRuntime_00485beb:
    FLD dword ptr [ESI + EDI*0x1 + 0x118]
physicalRuntime_00485bf2:
    FABS
physicalRuntime_00485bf4:
    FLD dword ptr [physicalRuntimeConstant008fab28]
physicalRuntime_00485bfa:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_00485bfe:
    FCOMP dword ptr [physicalRuntimeConstant008fab24]
physicalRuntime_00485c04:
    FNSTSW AX
physicalRuntime_00485c06:
    SAHF
physicalRuntime_00485c07:
    JC physicalRuntime_00485c50
physicalRuntime_00485c09:
    FLD dword ptr [ESI + EDI*0x1 + 0x11c]
physicalRuntime_00485c10:
    FST dword ptr [ESP + 0x24]
physicalRuntime_00485c14:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_00485c18:
    FLD ST(0)
physicalRuntime_00485c1a:
    FMULP ST(2), ST(0)
physicalRuntime_00485c1c:
    FLD dword ptr [ESI + EDI*0x1 + 0x120]
physicalRuntime_00485c23:
    FLD ST(0)
physicalRuntime_00485c25:
    FSUB st(0), ST(3)
physicalRuntime_00485c27:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_00485c2b:
    FLD ST(1)
physicalRuntime_00485c2d:
    FLD dword ptr [ESI + EDI*0x1 + 0x118]
physicalRuntime_00485c34:
    FMUL ST(1), ST(0)
physicalRuntime_00485c36:
    FXCH ST(2)
physicalRuntime_00485c38:
    FMUL ST(3), ST(0)
physicalRuntime_00485c3a:
    FXCH ST(3)
physicalRuntime_00485c3c:
    FADDP ST(1), ST(0)
physicalRuntime_00485c3e:
    FXCH ST(1)
physicalRuntime_00485c40:
    FSUB ST(3), ST(0)
physicalRuntime_00485c42:
    FXCH ST(1)
physicalRuntime_00485c44:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_00485c48:
    FXCH ST(2)
physicalRuntime_00485c4a:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_00485c4e:
    JMP physicalRuntime_00485c91
physicalRuntime_00485c50:
    FLD dword ptr [ESI + EDI*0x1 + 0x11c]
physicalRuntime_00485c57:
    FST dword ptr [ESP + 0x24]
physicalRuntime_00485c5b:
    FLD dword ptr [ESI + EDI*0x1 + 0x120]
physicalRuntime_00485c62:
    FLD ST(0)
physicalRuntime_00485c64:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_00485c68:
    FLD ST(0)
physicalRuntime_00485c6a:
    FMUL st(0), ST(4)
physicalRuntime_00485c6c:
    FLD ST(1)
physicalRuntime_00485c6e:
    FMUL st(0), ST(4)
physicalRuntime_00485c70:
    FADDP ST(1), ST(0)
physicalRuntime_00485c72:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_00485c76:
    FLD dword ptr [ESI + EDI*0x1 + 0x118]
physicalRuntime_00485c7d:
    FMUL ST(1), ST(0)
physicalRuntime_00485c7f:
    FXCH ST(1)
physicalRuntime_00485c81:
    FSUB ST(2), ST(0)
physicalRuntime_00485c83:
    FXCH ST(2)
physicalRuntime_00485c85:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_00485c89:
    FXCH ST(3)
physicalRuntime_00485c8b:
    FSUBP ST(1), ST(0)
physicalRuntime_00485c8d:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_00485c91:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00485c95:
    FMUL st(0), ST(0)
physicalRuntime_00485c97:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_00485c9b:
    FMUL st(0), ST(0)
physicalRuntime_00485c9d:
    FADDP ST(1), ST(0)
physicalRuntime_00485c9f:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_00485ca3:
    FMUL st(0), ST(0)
physicalRuntime_00485ca5:
    FADDP ST(1), ST(0)
physicalRuntime_00485ca7:
    FSQRT
physicalRuntime_00485ca9:
    FCOM dword ptr [ESP + 0x30]
physicalRuntime_00485cad:
    FNSTSW AX
physicalRuntime_00485caf:
    SAHF
physicalRuntime_00485cb0:
    JZ physicalRuntime_00486184
physicalRuntime_00485cb6:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00485cba:
    FDIV st(0), ST(1)
physicalRuntime_00485cbc:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_00485cc0:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_00485cc4:
    FDIV st(0), ST(1)
physicalRuntime_00485cc6:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_00485cca:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_00485cce:
    FDIVRP ST(1), ST(0)
physicalRuntime_00485cd0:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_00485cd4:
    FLD dword ptr [ESI + EDI*0x1 + 0x160]
physicalRuntime_00485cdb:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00485cdf:
    FMUL st(0), ST(1)
physicalRuntime_00485ce1:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_00485ce5:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_00485ce9:
    FMUL st(0), ST(2)
physicalRuntime_00485ceb:
    FST dword ptr [ESP + 0x34]
physicalRuntime_00485cef:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_00485cf3:
    FMULP ST(3), ST(0)
physicalRuntime_00485cf5:
    FLD ST(3)
physicalRuntime_00485cf7:
    FMUL st(0), ST(1)
physicalRuntime_00485cf9:
    FXCH ST(3)
physicalRuntime_00485cfb:
    FST dword ptr [ESP + 0x28]
physicalRuntime_00485cff:
    FXCH ST(2)
physicalRuntime_00485d01:
    FMUL ST(4), ST(0)
physicalRuntime_00485d03:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00485d07:
    FLD ST(0)
physicalRuntime_00485d09:
    FMUL st(0), ST(4)
physicalRuntime_00485d0b:
    FSUBP ST(5), ST(0)
physicalRuntime_00485d0d:
    FLD ST(6)
physicalRuntime_00485d0f:
    FMULP ST(4), ST(0)
physicalRuntime_00485d11:
    FXCH ST(5)
physicalRuntime_00485d13:
    FSUBP ST(3), ST(0)
physicalRuntime_00485d15:
    FMULP ST(4), ST(0)
physicalRuntime_00485d17:
    FMULP ST(4), ST(0)
physicalRuntime_00485d19:
    FST dword ptr [ESP + 0x38]
physicalRuntime_00485d1d:
    FXCH ST(3)
physicalRuntime_00485d1f:
    FSUBP ST(2), ST(0)
physicalRuntime_00485d21:
    FLD ST(0)
physicalRuntime_00485d23:
    FXCH ST(2)
physicalRuntime_00485d25:
    FST dword ptr [ESP + 0x24]
physicalRuntime_00485d29:
    FXCH ST(2)
physicalRuntime_00485d2b:
    FMUL st(0), ST(0)
physicalRuntime_00485d2d:
    FXCH ST(3)
physicalRuntime_00485d2f:
    FMUL st(0), ST(0)
physicalRuntime_00485d31:
    FADDP ST(3), ST(0)
physicalRuntime_00485d33:
    FXCH ST(1)
physicalRuntime_00485d35:
    FMUL st(0), ST(0)
physicalRuntime_00485d37:
    FADDP ST(2), ST(0)
physicalRuntime_00485d39:
    FXCH ST(1)
physicalRuntime_00485d3b:
    FSQRT
physicalRuntime_00485d3d:
    FCOM dword ptr [ESP + 0x30]
physicalRuntime_00485d41:
    FNSTSW AX
physicalRuntime_00485d43:
    SAHF
physicalRuntime_00485d44:
    FLD dword ptr [ESI + EDI*0x1 + 0x160]
physicalRuntime_00485d4b:
    JZ physicalRuntime_00486167
physicalRuntime_00485d51:
    FXCH ST(1)
physicalRuntime_00485d53:
    FDIV ST(2), ST(0)
physicalRuntime_00485d55:
    FXCH ST(2)
physicalRuntime_00485d57:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_00485d5b:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_00485d5f:
    FDIV st(0), ST(2)
physicalRuntime_00485d61:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_00485d65:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00485d69:
    FDIVRP ST(2), ST(0)
physicalRuntime_00485d6b:
    FXCH ST(1)
physicalRuntime_00485d6d:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_00485d71:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_00485d75:
    FMUL st(0), ST(1)
physicalRuntime_00485d77:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_00485d7b:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_00485d7f:
    FMUL st(0), ST(1)
physicalRuntime_00485d81:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_00485d85:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00485d89:
    FMULP ST(1), ST(0)
physicalRuntime_00485d8b:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_00485d8f:
    FLD dword ptr [ESI + EDI*0x1 + 0x100]
physicalRuntime_00485d96:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00485d9a:
    FADD ST(1), ST(0)
physicalRuntime_00485d9c:
    FLD dword ptr [ESI + EDI*0x1 + 0x104]
physicalRuntime_00485da3:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_00485da7:
    FADD ST(1), ST(0)
physicalRuntime_00485da9:
    FLD dword ptr [ESI + EDI*0x1 + 0x108]
physicalRuntime_00485db0:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_00485db4:
    FADD ST(1), ST(0)
physicalRuntime_00485db6:
    FXCH ST(5)
physicalRuntime_00485db8:
    FSTP dword ptr [ESP + 0xf8]
physicalRuntime_00485dbf:
    FXCH ST(2)
physicalRuntime_00485dc1:
    FSTP dword ptr [ESP + 0xfc]
physicalRuntime_00485dc8:
    FXCH ST(1)
physicalRuntime_00485dca:
    FSTP dword ptr [ESP + 0x100]
physicalRuntime_00485dd1:
    FLD dword ptr [ESI + EDI*0x1 + 0x10c]
physicalRuntime_00485dd8:
    FADDP ST(2), ST(0)
physicalRuntime_00485dda:
    FLD dword ptr [ESI + EDI*0x1 + 0x110]
physicalRuntime_00485de1:
    FADDP ST(1), ST(0)
physicalRuntime_00485de3:
    FLD dword ptr [ESI + EDI*0x1 + 0x114]
physicalRuntime_00485dea:
    FADDP ST(3), ST(0)
physicalRuntime_00485dec:
    FXCH ST(1)
physicalRuntime_00485dee:
    FSTP dword ptr [ESP + 0xec]
physicalRuntime_00485df5:
    FSTP dword ptr [ESP + 0xf0]
physicalRuntime_00485dfc:
    FSTP dword ptr [ESP + 0xf4]
physicalRuntime_00485e03:
    PUSH dword ptr [ESP + 0x140]
physicalRuntime_00485e0a:
    PUSH dword ptr [ESP + 0xf8]
physicalRuntime_00485e11:
    PUSH dword ptr [ESP + 0xf8]
physicalRuntime_00485e18:
    PUSH dword ptr [ESP + 0xf8]
physicalRuntime_00485e1f:
    PUSH dword ptr [ESP + 0x110]
physicalRuntime_00485e26:
    PUSH dword ptr [ESP + 0x110]
physicalRuntime_00485e2d:
    PUSH dword ptr [ESP + 0x110]
physicalRuntime_00485e34:
    CALL physicalRuntimeDependency0067f8e8
physicalRuntime_00485e39:
    FLD dword ptr [ESI + EDI*0x1 + 0x100]
physicalRuntime_00485e40:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00485e44:
    FSUB ST(1), ST(0)
physicalRuntime_00485e46:
    FLD dword ptr [ESI + EDI*0x1 + 0x104]
physicalRuntime_00485e4d:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_00485e51:
    FSUB ST(1), ST(0)
physicalRuntime_00485e53:
    FLD dword ptr [ESI + EDI*0x1 + 0x108]
physicalRuntime_00485e5a:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_00485e5e:
    FSUB ST(1), ST(0)
physicalRuntime_00485e60:
    FXCH ST(5)
physicalRuntime_00485e62:
    FSTP dword ptr [ESP + 0xe0]
physicalRuntime_00485e69:
    FXCH ST(2)
physicalRuntime_00485e6b:
    FSTP dword ptr [ESP + 0xe4]
physicalRuntime_00485e72:
    FXCH ST(1)
physicalRuntime_00485e74:
    FSTP dword ptr [ESP + 0xe8]
physicalRuntime_00485e7b:
    FLD dword ptr [ESI + EDI*0x1 + 0x10c]
physicalRuntime_00485e82:
    FSUBRP ST(2), ST(0)
physicalRuntime_00485e84:
    FLD dword ptr [ESI + EDI*0x1 + 0x110]
physicalRuntime_00485e8b:
    FSUBRP ST(1), ST(0)
physicalRuntime_00485e8d:
    FLD dword ptr [ESI + EDI*0x1 + 0x114]
physicalRuntime_00485e94:
    FSUBRP ST(3), ST(0)
physicalRuntime_00485e96:
    FXCH ST(1)
physicalRuntime_00485e98:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_00485e9f:
    FSTP dword ptr [ESP + 0xd8]
physicalRuntime_00485ea6:
    FSTP dword ptr [ESP + 0xdc]
physicalRuntime_00485ead:
    PUSH dword ptr [ESP + 0x140]
physicalRuntime_00485eb4:
    PUSH dword ptr [ESP + 0xe0]
physicalRuntime_00485ebb:
    PUSH dword ptr [ESP + 0xe0]
physicalRuntime_00485ec2:
    PUSH dword ptr [ESP + 0xe0]
physicalRuntime_00485ec9:
    PUSH dword ptr [ESP + 0xf8]
physicalRuntime_00485ed0:
    PUSH dword ptr [ESP + 0xf8]
physicalRuntime_00485ed7:
    PUSH dword ptr [ESP + 0xf8]
physicalRuntime_00485ede:
    CALL physicalRuntimeDependency0067f8e8
physicalRuntime_00485ee3:
    FLD dword ptr [ESI + EDI*0x1 + 0x100]
physicalRuntime_00485eea:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_00485eee:
    FADD ST(1), ST(0)
physicalRuntime_00485ef0:
    FLD dword ptr [ESI + EDI*0x1 + 0x104]
physicalRuntime_00485ef7:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_00485efb:
    FADD ST(1), ST(0)
physicalRuntime_00485efd:
    FLD dword ptr [ESI + EDI*0x1 + 0x108]
physicalRuntime_00485f04:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00485f08:
    FADD ST(1), ST(0)
physicalRuntime_00485f0a:
    FXCH ST(5)
physicalRuntime_00485f0c:
    FSTP dword ptr [ESP + 0xc8]
physicalRuntime_00485f13:
    FXCH ST(2)
physicalRuntime_00485f15:
    FSTP dword ptr [ESP + 0xcc]
physicalRuntime_00485f1c:
    FXCH ST(1)
physicalRuntime_00485f1e:
    FSTP dword ptr [ESP + 0xd0]
physicalRuntime_00485f25:
    FLD dword ptr [ESI + EDI*0x1 + 0x10c]
physicalRuntime_00485f2c:
    FADDP ST(2), ST(0)
physicalRuntime_00485f2e:
    FLD dword ptr [ESI + EDI*0x1 + 0x110]
physicalRuntime_00485f35:
    FADDP ST(1), ST(0)
physicalRuntime_00485f37:
    FLD dword ptr [ESI + EDI*0x1 + 0x114]
physicalRuntime_00485f3e:
    FADDP ST(3), ST(0)
physicalRuntime_00485f40:
    FXCH ST(1)
physicalRuntime_00485f42:
    FSTP dword ptr [ESP + 0xbc]
physicalRuntime_00485f49:
    FSTP dword ptr [ESP + 0xc0]
physicalRuntime_00485f50:
    FSTP dword ptr [ESP + 0xc4]
physicalRuntime_00485f57:
    PUSH dword ptr [ESP + 0x140]
physicalRuntime_00485f5e:
    PUSH dword ptr [ESP + 0xc8]
physicalRuntime_00485f65:
    PUSH dword ptr [ESP + 0xc8]
physicalRuntime_00485f6c:
    PUSH dword ptr [ESP + 0xc8]
physicalRuntime_00485f73:
    PUSH dword ptr [ESP + 0xe0]
physicalRuntime_00485f7a:
    PUSH dword ptr [ESP + 0xe0]
physicalRuntime_00485f81:
    PUSH dword ptr [ESP + 0xe0]
physicalRuntime_00485f88:
    CALL physicalRuntimeDependency0067f8e8
physicalRuntime_00485f8d:
    FLD dword ptr [ESI + EDI*0x1 + 0x100]
physicalRuntime_00485f94:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_00485f98:
    FSUB ST(1), ST(0)
physicalRuntime_00485f9a:
    FLD dword ptr [ESI + EDI*0x1 + 0x104]
physicalRuntime_00485fa1:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_00485fa5:
    FSUB ST(1), ST(0)
physicalRuntime_00485fa7:
    FLD dword ptr [ESI + EDI*0x1 + 0x108]
physicalRuntime_00485fae:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00485fb2:
    FSUB ST(1), ST(0)
physicalRuntime_00485fb4:
    FXCH ST(5)
physicalRuntime_00485fb6:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_00485fbd:
    FXCH ST(2)
physicalRuntime_00485fbf:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_00485fc6:
    FXCH ST(1)
physicalRuntime_00485fc8:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_00485fcf:
    FLD dword ptr [ESI + EDI*0x1 + 0x10c]
physicalRuntime_00485fd6:
    FSUBRP ST(2), ST(0)
physicalRuntime_00485fd8:
    FLD dword ptr [ESI + EDI*0x1 + 0x110]
physicalRuntime_00485fdf:
    FSUBRP ST(1), ST(0)
physicalRuntime_00485fe1:
    FLD dword ptr [ESI + EDI*0x1 + 0x114]
physicalRuntime_00485fe8:
    FSUBRP ST(3), ST(0)
physicalRuntime_00485fea:
    FXCH ST(1)
physicalRuntime_00485fec:
    FSTP dword ptr [ESP + 0xa4]
physicalRuntime_00485ff3:
    FSTP dword ptr [ESP + 0xa8]
physicalRuntime_00485ffa:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_00486001:
    PUSH dword ptr [ESP + 0x140]
physicalRuntime_00486008:
    PUSH dword ptr [ESP + 0xb0]
physicalRuntime_0048600f:
    PUSH dword ptr [ESP + 0xb0]
physicalRuntime_00486016:
    PUSH dword ptr [ESP + 0xb0]
physicalRuntime_0048601d:
    PUSH dword ptr [ESP + 0xc8]
physicalRuntime_00486024:
    PUSH dword ptr [ESP + 0xc8]
physicalRuntime_0048602b:
    PUSH dword ptr [ESP + 0xc8]
physicalRuntime_00486032:
    CALL physicalRuntimeDependency0067f8e8
physicalRuntime_00486037:
    ADD ESI,0x1a8
physicalRuntime_0048603d:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_00486041:
    INC EAX
physicalRuntime_00486042:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_00486046:
    CMP EAX,dword ptr [EBX + 0x1f0]
physicalRuntime_0048604c:
    JL physicalRuntime_00485307
physicalRuntime_00486052:
    MOV ESI,dword ptr [ESP]
physicalRuntime_00486055:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_00486059:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0048605f:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00486061:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009786e0]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_00486066:
    PUSH 0x100
physicalRuntime_0048606b:
    CALL dword ptr [EAX + 0x104]
physicalRuntime_00486071:
    LEA EAX,[ESP + 0x60]
physicalRuntime_00486075:
    MOV ECX,EBX
physicalRuntime_00486077:
    PUSH EAX
physicalRuntime_00486078:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_0048607d:
    MOV EAX,dword ptr [EBX + 0x250]
physicalRuntime_00486083:
    TEST AL,0x1
physicalRuntime_00486085:
    JZ physicalRuntime_0048608b
physicalRuntime_00486087:
    XOR EDX,EDX
physicalRuntime_00486089:
    JMP physicalRuntime_00486090
physicalRuntime_0048608b:
    MOV EDX,0xff
physicalRuntime_00486090:
    TEST AH,0x8
physicalRuntime_00486093:
    JZ physicalRuntime_00486099
physicalRuntime_00486095:
    XOR EAX,EAX
physicalRuntime_00486097:
    JMP physicalRuntime_0048609e
physicalRuntime_00486099:
    MOV EAX,0x80
physicalRuntime_0048609e:
    MOV byte ptr [ESP + 0x104],AL
physicalRuntime_004860a5:
    MOV byte ptr [ESP + 0x105],0x40
physicalRuntime_004860ad:
    MOV byte ptr [ESP + 0x106],DL
physicalRuntime_004860b4:
    MOV byte ptr [ESP + 0x107],0xff
physicalRuntime_004860bc:
    PUSH dword ptr [ESP + 0x104]
physicalRuntime_004860c3:
    PUSH dword ptr [EBX + 0x1b0]
physicalRuntime_004860c9:
    LEA ECX,[ESP + 0x68]
physicalRuntime_004860cd:
    CALL physicalRuntimeDependency0067f3fc
physicalRuntime_004860d2:
    MOV ECX,dword ptr [EBX + 0x234]
physicalRuntime_004860d8:
    TEST ECX,ECX
physicalRuntime_004860da:
    JZ physicalRuntime_004860f1
physicalRuntime_004860dc:
    MOV dword ptr [ESP + 0x70],0xffff40ff
physicalRuntime_004860e4:
    ADD ECX,0x8
physicalRuntime_004860e7:
    PUSH 0xffff40ff
physicalRuntime_004860ec:
    CALL physicalRuntimeDependency0067f288
physicalRuntime_004860f1:
    LEA EDX,[EBX + 0x238]
physicalRuntime_004860f7:
    FLD dword ptr [EBX + 0x238]
physicalRuntime_004860fd:
    FCOMP dword ptr [EBX + 0x244]
physicalRuntime_00486103:
    FNSTSW AX
physicalRuntime_00486105:
    SAHF
physicalRuntime_00486106:
    JA physicalRuntime_0048612a
physicalRuntime_00486108:
    FLD dword ptr [EBX + 0x23c]
physicalRuntime_0048610e:
    FCOMP dword ptr [EBX + 0x248]
physicalRuntime_00486114:
    FNSTSW AX
physicalRuntime_00486116:
    SAHF
physicalRuntime_00486117:
    JA physicalRuntime_0048612a
physicalRuntime_00486119:
    FLD dword ptr [EBX + 0x240]
physicalRuntime_0048611f:
    FCOMP dword ptr [EBX + 0x24c]
physicalRuntime_00486125:
    FNSTSW AX
physicalRuntime_00486127:
    SAHF
physicalRuntime_00486128:
    JBE physicalRuntime_00486131
physicalRuntime_0048612a:
    MOV EAX,0x1
physicalRuntime_0048612f:
    JMP physicalRuntime_00486133
physicalRuntime_00486131:
    XOR EAX,EAX
physicalRuntime_00486133:
    TEST EAX,EAX
physicalRuntime_00486135:
    JNZ physicalRuntime_00486155
physicalRuntime_00486137:
    XOR EAX,EAX
physicalRuntime_00486139:
    MOV ECX,EDX
physicalRuntime_0048613b:
    MOV byte ptr [ESP + 0x6c],AL
physicalRuntime_0048613f:
    MOV byte ptr [ESP + 0x6d],AL
physicalRuntime_00486143:
    MOV byte ptr [ESP + 0x6e],AL
physicalRuntime_00486147:
    MOV byte ptr [ESP + 0x6f],0xff
physicalRuntime_0048614c:
    PUSH dword ptr [ESP + 0x6c]
physicalRuntime_00486150:
    CALL physicalRuntimeDependency0067f288
physicalRuntime_00486155:
    CALL physicalRuntimeDependency0064d138
physicalRuntime_0048615a:
    ADD ESP,0x1b4
physicalRuntime_00486160:
    POP EBX
physicalRuntime_00486161:
    MOV ESP,EBP
physicalRuntime_00486163:
    POP EBP
physicalRuntime_00486164:
    RET 0x4
physicalRuntime_00486167:
    FSTP ST(2)
physicalRuntime_00486169:
    FSTP ST(0)
physicalRuntime_0048616b:
    FLD dword ptr [physicalRuntimeConstant008fab28]
physicalRuntime_00486171:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_00486175:
    FLD dword ptr [physicalRuntimeConstant008fab28]
physicalRuntime_0048617b:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0048617f:
    JMP physicalRuntime_00485d71
physicalRuntime_00486184:
    FSTP ST(0)
physicalRuntime_00486186:
    FLD dword ptr [physicalRuntimeConstant008fab28]
physicalRuntime_0048618c:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_00486190:
    FLD dword ptr [physicalRuntimeConstant008fab28]
physicalRuntime_00486196:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_0048619a:
    FLD dword ptr [physicalRuntimeConstant008fab28]
physicalRuntime_004861a0:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_004861a4:
    JMP physicalRuntime_00485cd4
physicalRuntime_004861a9:
    FSTP ST(2)
physicalRuntime_004861ab:
    FSTP ST(0)
physicalRuntime_004861ad:
    FLD dword ptr [physicalRuntimeConstant008fab28]
physicalRuntime_004861b3:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_004861b7:
    FLD dword ptr [physicalRuntimeConstant008fab28]
physicalRuntime_004861bd:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_004861c1:
    JMP physicalRuntime_00485899
physicalRuntime_004861c6:
    FSTP ST(0)
physicalRuntime_004861c8:
    FLD dword ptr [physicalRuntimeConstant008fab28]
physicalRuntime_004861ce:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_004861d2:
    FLD dword ptr [physicalRuntimeConstant008fab28]
physicalRuntime_004861d8:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_004861dc:
    FLD dword ptr [physicalRuntimeConstant008fab28]
physicalRuntime_004861e2:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_004861e6:
    JMP physicalRuntime_00485802
physicalRuntime_004861eb:
    FLD dword ptr [ESP + 0x108]
physicalRuntime_004861f2:
    FMUL dword ptr [EBX + 0x198]
physicalRuntime_004861f8:
    FADD dword ptr [ESP + 0x12c]
physicalRuntime_004861ff:
    FLD dword ptr [ESP + 0x114]
physicalRuntime_00486206:
    FMUL dword ptr [EBX + 0x19c]
physicalRuntime_0048620c:
    FADDP ST(1), ST(0)
physicalRuntime_0048620e:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_00486215:
    FMUL dword ptr [EBX + 0x1a0]
physicalRuntime_0048621b:
    FADDP ST(1), ST(0)
physicalRuntime_0048621d:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_00486221:
    FLD dword ptr [ESP + 0x10c]
physicalRuntime_00486228:
    FMUL dword ptr [EBX + 0x198]
physicalRuntime_0048622e:
    FADD dword ptr [ESP + 0x130]
physicalRuntime_00486235:
    FLD dword ptr [ESP + 0x118]
physicalRuntime_0048623c:
    FMUL dword ptr [EBX + 0x19c]
physicalRuntime_00486242:
    FADDP ST(1), ST(0)
physicalRuntime_00486244:
    FLD dword ptr [ESP + 0x124]
physicalRuntime_0048624b:
    FMUL dword ptr [EBX + 0x1a0]
physicalRuntime_00486251:
    FADDP ST(1), ST(0)
physicalRuntime_00486253:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_00486257:
    FLD dword ptr [ESP + 0x110]
physicalRuntime_0048625e:
    FMUL dword ptr [EBX + 0x198]
physicalRuntime_00486264:
    FADD dword ptr [ESP + 0x134]
physicalRuntime_0048626b:
    FLD dword ptr [ESP + 0x11c]
physicalRuntime_00486272:
    FMUL dword ptr [EBX + 0x19c]
physicalRuntime_00486278:
    FADDP ST(1), ST(0)
physicalRuntime_0048627a:
    FLD dword ptr [ESP + 0x128]
physicalRuntime_00486281:
    FMUL dword ptr [EBX + 0x1a0]
physicalRuntime_00486287:
    FADDP ST(1), ST(0)
physicalRuntime_00486289:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_0048628d:
    MOV EAX,dword ptr [ESP + 0x54]
physicalRuntime_00486291:
    MOV dword ptr [EBX + 0x180],EAX
physicalRuntime_00486297:
    MOV EAX,dword ptr [ESP + 0x58]
physicalRuntime_0048629b:
    MOV dword ptr [EBX + 0x184],EAX
physicalRuntime_004862a1:
    MOV EAX,dword ptr [ESP + 0x5c]
physicalRuntime_004862a5:
    MOV dword ptr [EBX + 0x188],EAX
physicalRuntime_004862ab:
    FLD dword ptr [ESP + 0x108]
physicalRuntime_004862b2:
    FMUL dword ptr [EBX + 0x1a4]
physicalRuntime_004862b8:
    FLD dword ptr [ESP + 0x114]
physicalRuntime_004862bf:
    FMUL dword ptr [EBX + 0x1a8]
physicalRuntime_004862c5:
    FADDP ST(1), ST(0)
physicalRuntime_004862c7:
    FLD dword ptr [ESP + 0x120]
physicalRuntime_004862ce:
    FMUL dword ptr [EBX + 0x1ac]
physicalRuntime_004862d4:
    FADDP ST(1), ST(0)
physicalRuntime_004862d6:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_004862da:
    FLD dword ptr [ESP + 0x10c]
physicalRuntime_004862e1:
    FMUL dword ptr [EBX + 0x1a4]
physicalRuntime_004862e7:
    FLD dword ptr [ESP + 0x118]
physicalRuntime_004862ee:
    FMUL dword ptr [EBX + 0x1a8]
physicalRuntime_004862f4:
    FADDP ST(1), ST(0)
physicalRuntime_004862f6:
    FLD dword ptr [ESP + 0x124]
physicalRuntime_004862fd:
    FMUL dword ptr [EBX + 0x1ac]
physicalRuntime_00486303:
    FADDP ST(1), ST(0)
physicalRuntime_00486305:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_00486309:
    FLD dword ptr [ESP + 0x110]
physicalRuntime_00486310:
    FMUL dword ptr [EBX + 0x1a4]
physicalRuntime_00486316:
    FLD dword ptr [ESP + 0x11c]
physicalRuntime_0048631d:
    FMUL dword ptr [EBX + 0x1a8]
physicalRuntime_00486323:
    FADDP ST(1), ST(0)
physicalRuntime_00486325:
    FLD dword ptr [ESP + 0x128]
physicalRuntime_0048632c:
    FMUL dword ptr [EBX + 0x1ac]
physicalRuntime_00486332:
    FADDP ST(1), ST(0)
physicalRuntime_00486334:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_00486338:
    MOV EAX,dword ptr [ESP + 0x48]
physicalRuntime_0048633c:
    MOV dword ptr [EBX + 0x18c],EAX
physicalRuntime_00486342:
    MOV EAX,dword ptr [ESP + 0x4c]
physicalRuntime_00486346:
    MOV dword ptr [EBX + 0x190],EAX
physicalRuntime_0048634c:
    MOV EAX,dword ptr [ESP + 0x50]
physicalRuntime_00486350:
    MOV dword ptr [EBX + 0x194],EAX
physicalRuntime_00486356:
    JMP physicalRuntime_00485639
