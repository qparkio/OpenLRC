//Complete original00467284; recovery\native\output\garage_physical_lifecycle_tables\function_00467284.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00467284:
    PUSH EBP
physicalRuntime_00467285:
    MOV EBP,ESP
physicalRuntime_00467287:
    AND ESP,0xfffffff8
physicalRuntime_0046728a:
    PUSH ESI
physicalRuntime_0046728b:
    SUB ESP,0x7c
physicalRuntime_0046728e:
    MOV ESI,ECX
physicalRuntime_00467290:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a764]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00467296:
    MOV ECX,ESI
physicalRuntime_00467298:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0046729c:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_004672a1:
    MOV ECX,ESI
physicalRuntime_004672a3:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_004672a8:
    LEA ECX,[ESP + 0x4c]
physicalRuntime_004672ac:
    LEA EDX,[ESP + 0x70]
physicalRuntime_004672b0:
    PUSH dword ptr [ESI + 0x1c4]
physicalRuntime_004672b6:
    PUSH EDX
physicalRuntime_004672b7:
    PUSH ECX
physicalRuntime_004672b8:
    LEA EDX,[ESP + 0x40]
physicalRuntime_004672bc:
    MOV ECX,EAX
physicalRuntime_004672be:
    PUSH EDX
physicalRuntime_004672bf:
    LEA EDX,[ESP + 0x38]
physicalRuntime_004672c3:
    PUSH EDX
physicalRuntime_004672c4:
    CALL Native0046ff38
physicalRuntime_004672c9:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_004672cd:
    XOR ECX,ECX
physicalRuntime_004672cf:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_004672d3:
    FMUL st(0), ST(1)
physicalRuntime_004672d5:
    FST dword ptr [ESP + 0xc]
physicalRuntime_004672d9:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_004672dd:
    FLD ST(0)
physicalRuntime_004672df:
    FMUL dword ptr [ESP + 0x60]
physicalRuntime_004672e3:
    FST dword ptr [ESP + 0x10]
physicalRuntime_004672e7:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004672eb:
    FLD ST(0)
physicalRuntime_004672ed:
    FMUL dword ptr [ESP + 0x68]
physicalRuntime_004672f1:
    FST dword ptr [ESP + 0x14]
physicalRuntime_004672f5:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_004672f9:
    FMULP ST(5), ST(0)
physicalRuntime_004672fb:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_004672ff:
    FLD ST(0)
physicalRuntime_00467301:
    FMULP ST(4), ST(0)
physicalRuntime_00467303:
    FXCH ST(3)
physicalRuntime_00467305:
    FADDP ST(5), ST(0)
physicalRuntime_00467307:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_0046730b:
    FLD ST(0)
physicalRuntime_0046730d:
    FMULP ST(2), ST(0)
physicalRuntime_0046730f:
    FXCH ST(1)
physicalRuntime_00467311:
    FADDP ST(5), ST(0)
physicalRuntime_00467313:
    FMUL st(0), ST(5)
physicalRuntime_00467315:
    FMULP ST(2), ST(0)
physicalRuntime_00467317:
    FXCH ST(1)
physicalRuntime_00467319:
    FSUBP ST(3), ST(0)
physicalRuntime_0046731b:
    FLD ST(1)
physicalRuntime_0046731d:
    FMULP ST(1), ST(0)
physicalRuntime_0046731f:
    FLD ST(3)
physicalRuntime_00467321:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_00467325:
    FMUL ST(2), ST(0)
physicalRuntime_00467327:
    FXCH ST(2)
physicalRuntime_00467329:
    FSUBP ST(4), ST(0)
physicalRuntime_0046732b:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_0046732f:
    FLD ST(0)
physicalRuntime_00467331:
    FXCH ST(2)
physicalRuntime_00467333:
    FMUL st(0), ST(3)
physicalRuntime_00467335:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_00467339:
    FMUL ST(3), ST(0)
physicalRuntime_0046733b:
    FXCH ST(5)
physicalRuntime_0046733d:
    FCHS
physicalRuntime_0046733f:
    FXCH ST(3)
physicalRuntime_00467341:
    FMUL dword ptr [ESP + 0x4c]
physicalRuntime_00467345:
    FSUBP ST(6), ST(0)
physicalRuntime_00467347:
    FLD ST(4)
physicalRuntime_00467349:
    FMUL st(0), ST(2)
physicalRuntime_0046734b:
    FSUBP ST(1), ST(0)
physicalRuntime_0046734d:
    FDIV st(0), ST(5)
physicalRuntime_0046734f:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_00467353:
    FXCH ST(1)
physicalRuntime_00467355:
    FMUL st(0), ST(2)
physicalRuntime_00467357:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_0046735b:
    FMUL ST(4), ST(0)
physicalRuntime_0046735d:
    FXCH ST(4)
physicalRuntime_0046735f:
    FADDP ST(1), ST(0)
physicalRuntime_00467361:
    FDIV st(0), ST(4)
physicalRuntime_00467363:
    FXCH ST(3)
physicalRuntime_00467365:
    FMUL ST(5), ST(0)
physicalRuntime_00467367:
    FXCH ST(3)
physicalRuntime_00467369:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_0046736d:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00467371:
    FSUBRP ST(5), ST(0)
physicalRuntime_00467373:
    FXCH ST(3)
physicalRuntime_00467375:
    FDIV ST(4), ST(0)
physicalRuntime_00467377:
    FXCH ST(4)
physicalRuntime_00467379:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0046737d:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_00467381:
    FLD ST(0)
physicalRuntime_00467383:
    FCHS
physicalRuntime_00467385:
    FMUL st(0), ST(2)
physicalRuntime_00467387:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_0046738b:
    FLD ST(0)
physicalRuntime_0046738d:
    FMUL st(0), ST(6)
physicalRuntime_0046738f:
    FADDP ST(2), ST(0)
physicalRuntime_00467391:
    FXCH ST(1)
physicalRuntime_00467393:
    FDIV st(0), ST(6)
physicalRuntime_00467395:
    FLD ST(1)
physicalRuntime_00467397:
    FXCH ST(1)
physicalRuntime_00467399:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0046739d:
    FMUL st(0), ST(4)
physicalRuntime_0046739f:
    FXCH ST(2)
physicalRuntime_004673a1:
    FMUL ST(4), ST(0)
physicalRuntime_004673a3:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_004673a7:
    FMUL ST(4), ST(0)
physicalRuntime_004673a9:
    FXCH ST(3)
physicalRuntime_004673ab:
    FSUBP ST(4), ST(0)
physicalRuntime_004673ad:
    FXCH ST(3)
physicalRuntime_004673af:
    FDIV st(0), ST(6)
physicalRuntime_004673b1:
    FXCH ST(2)
physicalRuntime_004673b3:
    FCHS
physicalRuntime_004673b5:
    FMUL ST(5), ST(0)
physicalRuntime_004673b7:
    FXCH ST(4)
physicalRuntime_004673b9:
    FADDP ST(5), ST(0)
physicalRuntime_004673bb:
    FXCH ST(4)
physicalRuntime_004673bd:
    FDIV st(0), ST(5)
physicalRuntime_004673bf:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_004673c3:
    FMUL st(0), ST(5)
physicalRuntime_004673c5:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004673c9:
    FSUBRP ST(1), ST(0)
physicalRuntime_004673cb:
    FDIV st(0), ST(6)
physicalRuntime_004673cd:
    FXCH ST(4)
physicalRuntime_004673cf:
    FMUL dword ptr [ESP + 0x68]
physicalRuntime_004673d3:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_004673d7:
    FMUL ST(6), ST(0)
physicalRuntime_004673d9:
    FXCH ST(6)
physicalRuntime_004673db:
    FADDP ST(1), ST(0)
physicalRuntime_004673dd:
    FDIV st(0), ST(6)
physicalRuntime_004673df:
    FXCH ST(5)
physicalRuntime_004673e1:
    FMULP ST(3), ST(0)
physicalRuntime_004673e3:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004673e7:
    FSUBRP ST(3), ST(0)
physicalRuntime_004673e9:
    FXCH ST(5)
physicalRuntime_004673eb:
    FDIVP ST(2), ST(0)
physicalRuntime_004673ed:
    FXCH ST(2)
physicalRuntime_004673ef:
    FMUL dword ptr [ESP + 0x78]
physicalRuntime_004673f3:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004673f7:
    FMUL dword ptr [ESP + 0x74]
physicalRuntime_004673fb:
    FADDP ST(1), ST(0)
physicalRuntime_004673fd:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_00467401:
    FMUL dword ptr [ESP + 0x70]
physicalRuntime_00467405:
    FADDP ST(1), ST(0)
physicalRuntime_00467407:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_0046740b:
    FXCH ST(2)
physicalRuntime_0046740d:
    FMUL dword ptr [ESP + 0x78]
physicalRuntime_00467411:
    FXCH ST(1)
physicalRuntime_00467413:
    FMUL dword ptr [ESP + 0x74]
physicalRuntime_00467417:
    FADDP ST(1), ST(0)
physicalRuntime_00467419:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0046741d:
    FMUL dword ptr [ESP + 0x70]
physicalRuntime_00467421:
    FADDP ST(1), ST(0)
physicalRuntime_00467423:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00467427:
    FMUL dword ptr [ESP + 0x78]
physicalRuntime_0046742b:
    FXCH ST(1)
physicalRuntime_0046742d:
    FMUL dword ptr [ESP + 0x74]
physicalRuntime_00467431:
    FADDP ST(1), ST(0)
physicalRuntime_00467433:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00467437:
    FMUL dword ptr [ESP + 0x70]
physicalRuntime_0046743b:
    FADDP ST(1), ST(0)
physicalRuntime_0046743d:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_00467441:
    CMP dword ptr [ESI + 0x4b8],0x0
physicalRuntime_00467448:
    JLE physicalRuntime_00467550
physicalRuntime_0046744e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a768]
    FILD dword ptr [EDX]
    POP EDX
physicalRuntime_00467454:
    LEA EAX,[ECX + ECX*0x4]
physicalRuntime_00467457:
    ADD EAX,EAX
physicalRuntime_00467459:
    FLD dword ptr [physicalRuntimeConstant008fa800]
physicalRuntime_0046745f:
    ADD EAX,EAX
physicalRuntime_00467461:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_00467464:
    ADD EDX,EDX
physicalRuntime_00467466:
    ADD EDX,EDX
physicalRuntime_00467468:
    ADD EDX,EDX
physicalRuntime_0046746a:
    SUB EDX,EAX
physicalRuntime_0046746c:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_00467470:
    MOV dword ptr [ESP],EBX
physicalRuntime_00467473:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_00467477:
    MOV EBX,dword ptr [ESI + 0x4bc]
physicalRuntime_0046747d:
    FLD dword ptr [EDX + EBX*0x1 + 0xd0]
physicalRuntime_00467484:
    FLD dword ptr [EDX + EBX*0x1 + 0xd8]
physicalRuntime_0046748b:
    FDIV ST(1), ST(0)
physicalRuntime_0046748d:
    FMUL st(0), ST(4)
physicalRuntime_0046748f:
    FXCH ST(1)
physicalRuntime_00467491:
    FADD dword ptr [EDX + EBX*0x1 + 0xd4]
physicalRuntime_00467498:
    FST dword ptr [EDX + EBX*0x1 + 0xd4]
physicalRuntime_0046749f:
    FLD dword ptr [ESI + 0x50c]
physicalRuntime_004674a5:
    FMUL st(0), ST(3)
physicalRuntime_004674a7:
    FDIVRP ST(2), ST(0)
physicalRuntime_004674a9:
    MOVZX EAX,byte ptr [ESI + 0x4d8]
physicalRuntime_004674b0:
    TEST EAX,EAX
physicalRuntime_004674b2:
    JZ physicalRuntime_004674be
physicalRuntime_004674b4:
    FXCH ST(1)
physicalRuntime_004674b6:
    FMUL dword ptr [ESI + 0x4d4]
physicalRuntime_004674bc:
    FXCH ST(1)
physicalRuntime_004674be:
    FLD dword ptr [ESI + ECX*0x4 + 0x2c0]
physicalRuntime_004674c5:
    FCOM ST(4)
physicalRuntime_004674c7:
    FNSTSW AX
physicalRuntime_004674c9:
    SAHF
physicalRuntime_004674ca:
    JBE physicalRuntime_004674f4
physicalRuntime_004674cc:
    FMULP ST(2), ST(0)
physicalRuntime_004674ce:
    FCOM ST(1)
physicalRuntime_004674d0:
    FNSTSW AX
physicalRuntime_004674d2:
    SAHF
physicalRuntime_004674d3:
    JBE physicalRuntime_004674d9
physicalRuntime_004674d5:
    FSUBRP ST(1), ST(0)
physicalRuntime_004674d7:
    JMP physicalRuntime_004674f8
physicalRuntime_004674d9:
    FLD ST(1)
physicalRuntime_004674db:
    FCHS
physicalRuntime_004674dd:
    FCOMP ST(1)
physicalRuntime_004674df:
    FNSTSW AX
physicalRuntime_004674e1:
    SAHF
physicalRuntime_004674e2:
    JBE physicalRuntime_004674e8
physicalRuntime_004674e4:
    FADDP ST(1), ST(0)
physicalRuntime_004674e6:
    JMP physicalRuntime_004674f8
physicalRuntime_004674e8:
    FSTP ST(0)
physicalRuntime_004674ea:
    FSTP ST(0)
physicalRuntime_004674ec:
    FLD dword ptr [physicalRuntimeConstant008fa800]
physicalRuntime_004674f2:
    JMP physicalRuntime_004674f8
physicalRuntime_004674f4:
    FSTP ST(0)
physicalRuntime_004674f6:
    FSTP ST(1)
physicalRuntime_004674f8:
    FLD dword ptr [EDX + EBX*0x1 + 0xe4]
physicalRuntime_004674ff:
    MOV EDI,dword ptr [EDX + EBX*0x1 + 0xe4]
physicalRuntime_00467506:
    FCOM ST(1)
physicalRuntime_00467508:
    FNSTSW AX
physicalRuntime_0046750a:
    SAHF
physicalRuntime_0046750b:
    JNC physicalRuntime_0046751a
physicalRuntime_0046750d:
    FSTP ST(1)
physicalRuntime_0046750f:
    FSTP ST(0)
physicalRuntime_00467511:
    MOV dword ptr [EDX + EBX*0x1 + 0xd4],EDI
physicalRuntime_00467518:
    JMP physicalRuntime_00467530
physicalRuntime_0046751a:
    FCHS
physicalRuntime_0046751c:
    FCOM ST(1)
physicalRuntime_0046751e:
    FNSTSW AX
physicalRuntime_00467520:
    SAHF
physicalRuntime_00467521:
    FXCH ST(1)
physicalRuntime_00467523:
    JA physicalRuntime_00467527
physicalRuntime_00467525:
    FST ST(1)
physicalRuntime_00467527:
    FSTP ST(0)
physicalRuntime_00467529:
    FSTP dword ptr [EDX + EBX*0x1 + 0xd4]
physicalRuntime_00467530:
    ADD EDX,0x12c
physicalRuntime_00467536:
    INC ECX
physicalRuntime_00467537:
    CMP ECX,dword ptr [ESI + 0x4b8]
physicalRuntime_0046753d:
    JL physicalRuntime_00467477
physicalRuntime_00467543:
    FSTP ST(1)
physicalRuntime_00467545:
    FSTP ST(1)
physicalRuntime_00467547:
    FSTP ST(0)
physicalRuntime_00467549:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_0046754d:
    MOV EBX,dword ptr [ESP]
physicalRuntime_00467550:
    ADD ESP,0x7c
physicalRuntime_00467553:
    POP ESI
physicalRuntime_00467554:
    MOV ESP,EBP
physicalRuntime_00467556:
    POP EBP
physicalRuntime_00467557:
    RET
