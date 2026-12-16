// Complete source00422220 from output/garage_scene_segment_and_flare_dependencies; garage_scene_source.py.
// Compiled calls/required mutable owners replace all absolute EXE dependencies.
    scene_00422220:
        PUSH EBP
    scene_00422221:
        MOV EBP,ESP
    scene_00422223:
        AND ESP,0xfffffff8
    scene_00422226:
        PUSH EDI
    scene_00422227:
        PUSH ESI
    scene_00422228:
        PUSH EBX
    scene_00422229:
        SUB ESP,0x1b4
    scene_0042222f:
        MOV dword ptr [ESP + 0x18],EDX
    scene_00422233:
        MOV dword ptr [ESP + 0x1c],ECX
    scene_00422237:
        MOV EBX,sceneLightmap
        MOV EBX,dword ptr [EBX]
    scene_0042223d:
        TEST EBX,EBX
    scene_0042223f:
        JZ scene_004230d6
    scene_00422245:
        MOV EAX,sceneInterpolateLighting
        MOVZX EAX,byte ptr [EAX]
    scene_0042224c:
        TEST EAX,EAX
    scene_0042224e:
        JNZ scene_0042225f
    scene_00422250:
        LEA EAX,[EBX + 0xa0]
    scene_00422256:
        MOV dword ptr [ESP + 0x20],EAX
    scene_0042225a:
        JMP scene_004225c3
    scene_0042225f:
        MOV EDX,ECX
    scene_00422261:
        LEA ECX,[EBX + 0xa0]
    scene_00422267:
        MOV ESI,dword ptr [ECX + 0x14]
    scene_0042226a:
        FLD dword ptr [EDX]
    scene_0042226c:
        DEC ESI
    scene_0042226d:
        FST dword ptr [ESP + 0x30]
    scene_00422271:
        FLD dword ptr [EDX + 0x8]
    scene_00422274:
        FST dword ptr [ESP + 0x3c]
    scene_00422278:
        FLD dword ptr [EDX + 0x4]
    scene_0042227b:
        FADD dword ptr [EBX + 0x4]
    scene_0042227e:
        FSTP dword ptr [ESP + 0x34]
    scene_00422282:
        FLD dword ptr [EBX]
    scene_00422284:
        FDIV ST(2), ST(0)
    scene_00422286:
        FDIVP ST(1), ST(0)
    scene_00422288:
        MOV dword ptr [ESP + 0x20],ECX
    scene_0042228c:
        FXCH ST(1)
    scene_0042228e:
        FNSTCW word ptr [ESP]
    scene_00422291:
        MOVZX EAX,word ptr [ESP]
    scene_00422295:
        AND EAX,0xfffff3ff
    scene_0042229a:
        OR EAX,0x400
    scene_0042229f:
        MOV dword ptr [ESP + 0x8],EAX
    scene_004222a3:
        FLDCW word ptr [ESP + 0x8]
    scene_004222a7:
        FISTP dword ptr [ESP + 0x10]
    scene_004222ab:
        FLDCW word ptr [ESP]
    scene_004222ae:
        MOV EDX,dword ptr [ESP + 0x10]
    scene_004222b2:
        MOV EDI,EDX
    scene_004222b4:
        FNSTCW word ptr [ESP]
    scene_004222b7:
        MOVZX EAX,word ptr [ESP]
    scene_004222bb:
        AND EAX,0xfffff3ff
    scene_004222c0:
        OR EAX,0x400
    scene_004222c5:
        MOV dword ptr [ESP + 0x8],EAX
    scene_004222c9:
        FLDCW word ptr [ESP + 0x8]
    scene_004222cd:
        FISTP dword ptr [ESP + 0x10]
    scene_004222d1:
        FLDCW word ptr [ESP]
    scene_004222d4:
        MOV EAX,dword ptr [ESP + 0x10]
    scene_004222d8:
        MOV dword ptr [ESP + 0x2c],EAX
    scene_004222dc:
        MOV dword ptr [ESP + 0x40],ESI
    scene_004222e0:
        NOT ESI
    scene_004222e2:
        AND EDI,ESI
    scene_004222e4:
        MOV dword ptr [ESP + 0x38],EDI
    scene_004222e8:
        AND ESI,EAX
    scene_004222ea:
        XOR EAX,EAX
    scene_004222ec:
        MOV dword ptr [ESP + 0x28],ESI
    scene_004222f0:
        MOV EDI,dword ptr [ECX + 0x4]
    scene_004222f3:
        TEST EDI,EDI
    scene_004222f5:
        MOV ESI,dword ptr [ESP + 0x40]
    scene_004222f9:
        JLE scene_00422342
    scene_004222fb:
        MOV ECX,dword ptr [ECX + 0x8]
    scene_004222fe:
        MOV dword ptr [ESP + 0x40],ESI
    scene_00422302:
        MOV ESI,dword ptr [ESP + 0x38]
    scene_00422306:
        MOV dword ptr [ESP + 0x44],EDX
    scene_0042230a:
        MOV dword ptr [ESP + 0x24],EBX
    scene_0042230e:
        MOV EBX,dword ptr [ESP + 0x28]
    scene_00422312:
        MOV EDX,dword ptr [ECX + EAX*0x4]
    scene_00422315:
        TEST EDX,EDX
    scene_00422317:
        JZ scene_00422331
    scene_00422319:
        CMP ESI,dword ptr [EDX + 0x10]
    scene_0042231c:
        JNZ scene_00422331
    scene_0042231e:
        CMP EBX,dword ptr [EDX + 0x14]
    scene_00422321:
        JNZ scene_00422331
    scene_00422323:
        MOV ESI,dword ptr [ESP + 0x40]
    scene_00422327:
        MOV EDX,dword ptr [ESP + 0x44]
    scene_0042232b:
        MOV EBX,dword ptr [ESP + 0x24]
    scene_0042232f:
        JMP scene_00422342
    scene_00422331:
        INC EAX
    scene_00422332:
        CMP EAX,EDI
    scene_00422334:
        JL scene_00422312
    scene_00422336:
        MOV ESI,dword ptr [ESP + 0x40]
    scene_0042233a:
        MOV EDX,dword ptr [ESP + 0x44]
    scene_0042233e:
        MOV EBX,dword ptr [ESP + 0x24]
    scene_00422342:
        CMP EAX,EDI
    scene_00422344:
        JL scene_0042234a
    scene_00422346:
        XOR EAX,EAX
    scene_00422348:
        JMP scene_004223b6
    scene_0042234a:
        MOV EDI,dword ptr [ESP + 0x20]
    scene_0042234e:
        MOV ECX,dword ptr [EDI + 0x8]
    scene_00422351:
        MOV EAX,dword ptr [ECX + EAX*0x4]
    scene_00422354:
        MOV dword ptr [ESP + 0x38],EAX
    scene_00422358:
        AND EDX,ESI
    scene_0042235a:
        MOV ECX,dword ptr [EDI + 0x10]
    scene_0042235d:
        AND ESI,dword ptr [ESP + 0x2c]
    scene_00422361:
        MOV EAX,0x1
    scene_00422366:
        SHL EAX,CL
    scene_00422368:
        SAR EAX,0x1
    scene_0042236a:
        CMP EAX,0x1
    scene_0042236d:
        JZ scene_004230be
    scene_00422373:
        TEST EAX,EDX
    scene_00422375:
        JZ scene_0042237e
    scene_00422377:
        MOV EDI,0x1
    scene_0042237c:
        JMP scene_00422380
    scene_0042237e:
        XOR EDI,EDI
    scene_00422380:
        TEST ESI,EAX
    scene_00422382:
        JZ scene_0042238f
    scene_00422384:
        MOV ECX,0x1
    scene_00422389:
        MOV dword ptr [ESP + 0x2c],ECX
    scene_0042238d:
        JMP scene_00422395
    scene_0042238f:
        XOR ECX,ECX
    scene_00422391:
        MOV dword ptr [ESP + 0x2c],ECX
    scene_00422395:
        ADD EDI,EDI
    scene_00422397:
        ADD EDI,EDI
    scene_00422399:
        MOV ECX,dword ptr [ESP + 0x38]
    scene_0042239d:
        ADD ECX,EDI
    scene_0042239f:
        MOV EDI,dword ptr [ESP + 0x2c]
    scene_004223a3:
        MOV ECX,dword ptr [ECX + EDI*0x8]
    scene_004223a6:
        TEST ECX,ECX
    scene_004223a8:
        JZ scene_004230b7
    scene_004223ae:
        PUSH EAX
    scene_004223af:
        PUSH ESI
    scene_004223b0:
        PUSH EDX
    scene_004223b1:
        CALL sceneLightingLeaf
    scene_004223b6:
        TEST EAX,EAX
    scene_004223b8:
        JZ scene_004230a2
    scene_004223be:
        MOV ECX,dword ptr [EAX + 0x4]
    scene_004223c1:
        XOR ESI,ESI
    scene_004223c3:
        TEST ECX,ECX
    scene_004223c5:
        JLE scene_0042257b
    scene_004223cb:
        MOV EDX,dword ptr [EBX + 0x8c]
    scene_004223d1:
        MOV EAX,dword ptr [EAX + 0x8]
    scene_004223d4:
        MOV dword ptr [ESP + 0x2c],EAX
    scene_004223d8:
        MOV dword ptr [ESP + 0x28],ECX
    scene_004223dc:
        MOV dword ptr [ESP + 0x24],EBX
    scene_004223e0:
        FLD dword ptr [ESP + 0x34]
    scene_004223e4:
        MOV ECX,dword ptr [ESP + 0x2c]
    scene_004223e8:
        MOV ECX,dword ptr [ECX + ESI*0x4]
    scene_004223eb:
        LEA EBX,[ECX + ECX*0x1]
    scene_004223ee:
        ADD EBX,EBX
    scene_004223f0:
        SUB EBX,ECX
    scene_004223f2:
        ADD EBX,EBX
    scene_004223f4:
        ADD EBX,EBX
    scene_004223f6:
        SUB EBX,ECX
    scene_004223f8:
        INC ESI
    scene_004223f9:
        FCOM dword ptr [EDX + EBX*0x4 + 0x14]
    scene_004223fd:
        FNSTSW AX
    scene_004223ff:
        SAHF
    scene_00422400:
        JC scene_00422569
    scene_00422406:
        FLD dword ptr [EDX + EBX*0x4 + 0x10]
    scene_0042240a:
        FSUBR dword ptr [ESP + 0x30]
    scene_0042240e:
        FLD dword ptr [EDX + EBX*0x4 + 0x18]
    scene_00422412:
        FXCH ST(1)
    scene_00422414:
        FMUL st(0), ST(0)
    scene_00422416:
        FXCH ST(1)
    scene_00422418:
        FSUBR dword ptr [ESP + 0x3c]
    scene_0042241c:
        FMUL st(0), ST(0)
    scene_0042241e:
        FADDP ST(1), ST(0)
    scene_00422420:
        FCOMP dword ptr [EDX + EBX*0x4 + 0xc]
    scene_00422424:
        FNSTSW AX
    scene_00422426:
        SAHF
    scene_00422427:
        JA scene_00422569
    scene_0042242d:
        FSTP dword ptr [ESP + 0x34]
    scene_00422431:
        MOV EDI,dword ptr [EDX + EBX*0x4]
    scene_00422434:
        MOV EAX,dword ptr [ESP + 0x24]
    scene_00422438:
        MOV dword ptr [ESP + 0x44],ECX
    scene_0042243c:
        MOV ECX,dword ptr [EAX + 0x7c]
    scene_0042243f:
        LEA EAX,[EDI + EDI*0x1]
    scene_00422442:
        ADD EAX,EAX
    scene_00422444:
        SUB EAX,EDI
    scene_00422446:
        LEA EDI,[EAX + EAX*0x1]
    scene_00422449:
        ADD EDI,EDI
    scene_0042244b:
        ADD EDI,EDI
    scene_0042244d:
        SUB EDI,EAX
    scene_0042244f:
        ADD EDI,EDI
    scene_00422451:
        FLD dword ptr [ECX + EDI*0x8]
    scene_00422454:
        FLD dword ptr [ECX + EDI*0x8 + 0x8]
    scene_00422458:
        MOV EDI,dword ptr [EDX + EBX*0x4 + 0x4]
    scene_0042245c:
        LEA EAX,[EDI + EDI*0x1]
    scene_0042245f:
        ADD EAX,EAX
    scene_00422461:
        SUB EAX,EDI
    scene_00422463:
        LEA EDI,[EAX + EAX*0x1]
    scene_00422466:
        ADD EDI,EDI
    scene_00422468:
        ADD EDI,EDI
    scene_0042246a:
        SUB EDI,EAX
    scene_0042246c:
        ADD EDI,EDI
    scene_0042246e:
        MOV EAX,dword ptr [EDX + EBX*0x4 + 0x8]
    scene_00422472:
        FLD dword ptr [ECX + EDI*0x8]
    scene_00422475:
        FSUB st(0), ST(2)
    scene_00422477:
        FLD dword ptr [ECX + EDI*0x8 + 0x8]
    scene_0042247b:
        LEA EDI,[EAX + EAX*0x1]
    scene_0042247e:
        ADD EDI,EDI
    scene_00422480:
        SUB EDI,EAX
    scene_00422482:
        LEA EAX,[EDI + EDI*0x1]
    scene_00422485:
        ADD EAX,EAX
    scene_00422487:
        ADD EAX,EAX
    scene_00422489:
        SUB EAX,EDI
    scene_0042248b:
        ADD EAX,EAX
    scene_0042248d:
        FLD dword ptr [ECX + EAX*0x8]
    scene_00422490:
        FXCH ST(1)
    scene_00422492:
        FSUB st(0), ST(3)
    scene_00422494:
        FXCH ST(1)
    scene_00422496:
        FSUB st(0), ST(4)
    scene_00422498:
        FLD dword ptr [ECX + EAX*0x8 + 0x8]
    scene_0042249c:
        FSUB st(0), ST(4)
    scene_0042249e:
        MOV ECX,dword ptr [ESP + 0x44]
    scene_004224a2:
        FXCH ST(5)
    scene_004224a4:
        FSUBR dword ptr [ESP + 0x30]
    scene_004224a8:
        FSTP dword ptr [ESP + 0x48]
    scene_004224ac:
        FXCH ST(3)
    scene_004224ae:
        FSUBR dword ptr [ESP + 0x3c]
    scene_004224b2:
        FSTP dword ptr [ESP + 0x4c]
    scene_004224b6:
        FLD dword ptr [EDX + EBX*0x4 + 0x1c]
    scene_004224ba:
        FLD ST(0)
    scene_004224bc:
        FMUL st(0), ST(3)
    scene_004224be:
        FLD dword ptr [EDX + EBX*0x4 + 0x20]
    scene_004224c2:
        FLD ST(0)
    scene_004224c4:
        FMUL st(0), ST(4)
    scene_004224c6:
        FADDP ST(2), ST(0)
    scene_004224c8:
        FXCH ST(1)
    scene_004224ca:
        FSTP dword ptr [ESP + 0x50]
    scene_004224ce:
        FLD dword ptr [EDX + EBX*0x4 + 0x24]
    scene_004224d2:
        FMUL ST(4), ST(0)
    scene_004224d4:
        FLD dword ptr [EDX + EBX*0x4 + 0x28]
    scene_004224d8:
        FMUL ST(4), ST(0)
    scene_004224da:
        FXCH ST(4)
    scene_004224dc:
        FADDP ST(5), ST(0)
    scene_004224de:
        FXCH ST(4)
    scene_004224e0:
        FSTP dword ptr [ESP + 0x54]
    scene_004224e4:
        FLD ST(1)
    scene_004224e6:
        FMUL st(0), ST(5)
    scene_004224e8:
        FLD ST(1)
    scene_004224ea:
        FMUL st(0), ST(7)
    scene_004224ec:
        FADDP ST(1), ST(0)
    scene_004224ee:
        FXCH ST(4)
    scene_004224f0:
        FMUL ST(5), ST(0)
    scene_004224f2:
        FXCH ST(3)
    scene_004224f4:
        FMUL ST(6), ST(0)
    scene_004224f6:
        FXCH ST(6)
    scene_004224f8:
        FADDP ST(5), ST(0)
    scene_004224fa:
        FLD dword ptr [ESP + 0x48]
    scene_004224fe:
        FMUL ST(2), ST(0)
    scene_00422500:
        FMULP ST(3), ST(0)
    scene_00422502:
        FLD dword ptr [ESP + 0x4c]
    scene_00422506:
        FMUL ST(1), ST(0)
    scene_00422508:
        FXCH ST(1)
    scene_0042250a:
        FADDP ST(2), ST(0)
    scene_0042250c:
        FMULP ST(5), ST(0)
    scene_0042250e:
        FXCH ST(4)
    scene_00422510:
        FADDP ST(1), ST(0)
    scene_00422512:
        FXCH ST(1)
    scene_00422514:
        FMUL st(0), ST(3)
    scene_00422516:
        FLD dword ptr [ESP + 0x50]
    scene_0042251a:
        FMULP ST(4), ST(0)
    scene_0042251c:
        FXCH ST(1)
    scene_0042251e:
        FMUL ST(2), ST(0)
    scene_00422520:
        FLD dword ptr [ESP + 0x54]
    scene_00422524:
        FMULP ST(1), ST(0)
    scene_00422526:
        FADDP ST(3), ST(0)
    scene_00422528:
        FADDP ST(1), ST(0)
    scene_0042252a:
        FLD qword ptr [sceneConstant008f9820]
    scene_00422530:
        FCOM ST(2)
    scene_00422532:
        FNSTSW AX
    scene_00422534:
        SAHF
    scene_00422535:
        FLD dword ptr [ESP + 0x34]
    scene_00422539:
        JBE scene_00422543
    scene_0042253b:
        FSTP ST(3)
    scene_0042253d:
        FSTP ST(0)
    scene_0042253f:
        FSTP ST(0)
    scene_00422541:
        JMP scene_00422569
    scene_00422543:
        FXCH ST(1)
    scene_00422545:
        FCOMP ST(2)
    scene_00422547:
        FNSTSW AX
    scene_00422549:
        SAHF
    scene_0042254a:
        JBE scene_00422552
    scene_0042254c:
        FSTP ST(2)
    scene_0042254e:
        FSTP ST(0)
    scene_00422550:
        JMP scene_00422569
    scene_00422552:
        FLD ST(2)
    scene_00422554:
        FADD st(0), ST(2)
    scene_00422556:
        FCOMP qword ptr [sceneConstant008f9828]
    scene_0042255c:
        FNSTSW AX
    scene_0042255e:
        SAHF
    scene_0042255f:
        JBE scene_00423015
    scene_00422565:
        FSTP ST(2)
    scene_00422567:
        FSTP ST(0)
    scene_00422569:
        MOV EAX,dword ptr [ESP + 0x28]
    scene_0042256d:
        CMP ESI,EAX
    scene_0042256f:
        JL scene_004223e4
    scene_00422575:
        FSTP ST(0)
    scene_00422577:
        MOV EBX,dword ptr [ESP + 0x24]
    scene_0042257b:
        MOV dword ptr [EBX + 0xb8],0xffffffff
    scene_00422585:
        FLD dword ptr [sceneConstant008f9840]
    scene_0042258b:
        MOV ESI,dword ptr [ESP + 0x1c]
    scene_0042258f:
        MOV EDX,dword ptr [ESI]
    scene_00422591:
        MOV dword ptr [EBX + 0xc4],EDX
    scene_00422597:
        MOV ECX,dword ptr [ESI + 0x4]
    scene_0042259a:
        MOV dword ptr [EBX + 0xc8],ECX
    scene_004225a0:
        MOV EDI,dword ptr [ESI + 0x8]
    scene_004225a3:
        MOV dword ptr [EBX + 0xcc],EDI
    scene_004225a9:
        FCOM qword ptr [sceneConstant008f9830]
    scene_004225af:
        FNSTSW AX
    scene_004225b1:
        SAHF
    scene_004225b2:
        JZ scene_00423008
    scene_004225b8:
        MOV EAX,ESI
    scene_004225ba:
        FSUBR dword ptr [EAX + 0x4]
    scene_004225bd:
        FSTP dword ptr [EBX + 0xd0]
    scene_004225c3:
        LEA EAX,[EBX + 0x8]
    scene_004225c6:
        MOV ECX,dword ptr [EAX]
    scene_004225c8:
        MOV EDX,dword ptr [ESP + 0x18]
    scene_004225cc:
        MOV dword ptr [EDX],ECX
    scene_004225ce:
        MOV ESI,dword ptr [EAX + 0x4]
    scene_004225d1:
        MOV EDI,dword ptr [EAX + 0x8]
    scene_004225d4:
        MOV dword ptr [EDX + 0x4],ESI
    scene_004225d7:
        MOV ECX,dword ptr [EAX + 0xc]
    scene_004225da:
        MOV dword ptr [EDX + 0x8],EDI
    scene_004225dd:
        MOV dword ptr [EDX + 0xc],ECX
    scene_004225e0:
        MOV ECX,dword ptr [EAX + 0x10]
    scene_004225e3:
        MOV dword ptr [EDX + 0x10],ECX
    scene_004225e6:
        MOV ECX,dword ptr [EAX + 0x14]
    scene_004225e9:
        MOV dword ptr [EDX + 0x14],ECX
    scene_004225ec:
        MOV ECX,dword ptr [EAX + 0x18]
    scene_004225ef:
        MOV dword ptr [EDX + 0x18],ECX
    scene_004225f2:
        MOV ECX,dword ptr [EAX + 0x1c]
    scene_004225f5:
        MOV dword ptr [EDX + 0x1c],ECX
    scene_004225f8:
        MOV ECX,dword ptr [EAX + 0x20]
    scene_004225fb:
        MOV dword ptr [EDX + 0x20],ECX
    scene_004225fe:
        MOV ECX,dword ptr [EAX + 0x24]
    scene_00422601:
        MOV dword ptr [EDX + 0x24],ECX
    scene_00422604:
        MOV ECX,dword ptr [EAX + 0x28]
    scene_00422607:
        MOV dword ptr [EDX + 0x28],ECX
    scene_0042260a:
        MOV ECX,dword ptr [EAX + 0x2c]
    scene_0042260d:
        MOV dword ptr [EDX + 0x2c],ECX
    scene_00422610:
        MOV ECX,dword ptr [EAX + 0x30]
    scene_00422613:
        MOV dword ptr [EDX + 0x30],ECX
    scene_00422616:
        MOV ECX,dword ptr [EAX + 0x34]
    scene_00422619:
        MOV dword ptr [EDX + 0x34],ECX
    scene_0042261c:
        MOV ECX,dword ptr [EAX + 0x38]
    scene_0042261f:
        MOV dword ptr [EDX + 0x38],ECX
    scene_00422622:
        MOV ECX,dword ptr [EAX + 0x3c]
    scene_00422625:
        MOV dword ptr [EDX + 0x3c],ECX
    scene_00422628:
        MOV ECX,dword ptr [EAX + 0x40]
    scene_0042262b:
        MOV dword ptr [EDX + 0x40],ECX
    scene_0042262e:
        MOV ECX,dword ptr [EAX + 0x44]
    scene_00422631:
        MOV dword ptr [EDX + 0x44],ECX
    scene_00422634:
        MOV ECX,dword ptr [EAX + 0x48]
    scene_00422637:
        MOV dword ptr [EDX + 0x48],ECX
    scene_0042263a:
        MOV ECX,dword ptr [EAX + 0x4c]
    scene_0042263d:
        MOV dword ptr [EDX + 0x4c],ECX
    scene_00422640:
        MOV ECX,dword ptr [EAX + 0x50]
    scene_00422643:
        MOV dword ptr [EDX + 0x50],ECX
    scene_00422646:
        MOV ECX,dword ptr [EAX + 0x54]
    scene_00422649:
        MOV dword ptr [EDX + 0x54],ECX
    scene_0042264c:
        MOV ECX,dword ptr [EAX + 0x58]
    scene_0042264f:
        MOV dword ptr [EDX + 0x58],ECX
    scene_00422652:
        MOV ECX,dword ptr [EAX + 0x5c]
    scene_00422655:
        MOV dword ptr [EDX + 0x5c],ECX
    scene_00422658:
        MOV ECX,dword ptr [EAX + 0x60]
    scene_0042265b:
        MOV dword ptr [EDX + 0x60],ECX
    scene_0042265e:
        MOV ECX,dword ptr [EAX + 0x64]
    scene_00422661:
        MOV EAX,dword ptr [EAX + 0x68]
    scene_00422664:
        MOV dword ptr [EDX + 0x64],ECX
    scene_00422667:
        MOV dword ptr [EDX + 0x68],EAX
    scene_0042266a:
        MOV EDX,dword ptr [ESP + 0x1c]
    scene_0042266e:
        FLD dword ptr [EDX]
    scene_00422670:
        FST dword ptr [ESP + 0x34]
    scene_00422674:
        FLD dword ptr [EDX + 0x8]
    scene_00422677:
        FST dword ptr [ESP + 0x30]
    scene_0042267b:
        FLD dword ptr [EDX + 0x4]
    scene_0042267e:
        FADD dword ptr [EBX + 0x4]
    scene_00422681:
        FSTP dword ptr [ESP + 0x3c]
    scene_00422685:
        FLD dword ptr [EBX]
    scene_00422687:
        FDIV ST(2), ST(0)
    scene_00422689:
        FDIVP ST(1), ST(0)
    scene_0042268b:
        FXCH ST(1)
    scene_0042268d:
        FNSTCW word ptr [ESP]
    scene_00422690:
        MOVZX EAX,word ptr [ESP]
    scene_00422694:
        AND EAX,0xfffff3ff
    scene_00422699:
        OR EAX,0x400
    scene_0042269e:
        MOV dword ptr [ESP + 0x8],EAX
    scene_004226a2:
        FLDCW word ptr [ESP + 0x8]
    scene_004226a6:
        FISTP dword ptr [ESP + 0x10]
    scene_004226aa:
        FLDCW word ptr [ESP]
    scene_004226ad:
        MOV ECX,dword ptr [ESP + 0x10]
    scene_004226b1:
        MOV dword ptr [ESP + 0x38],ECX
    scene_004226b5:
        FNSTCW word ptr [ESP]
    scene_004226b8:
        MOVZX EAX,word ptr [ESP]
    scene_004226bc:
        AND EAX,0xfffff3ff
    scene_004226c1:
        OR EAX,0x400
    scene_004226c6:
        MOV dword ptr [ESP + 0x8],EAX
    scene_004226ca:
        FLDCW word ptr [ESP + 0x8]
    scene_004226ce:
        FISTP dword ptr [ESP + 0x10]
    scene_004226d2:
        FLDCW word ptr [ESP]
    scene_004226d5:
        MOV ESI,dword ptr [ESP + 0x10]
    scene_004226d9:
        MOV EAX,dword ptr [ESP + 0x20]
    scene_004226dd:
        MOV dword ptr [ESP + 0x28],ESI
    scene_004226e1:
        MOV EDX,dword ptr [EAX + 0x14]
    scene_004226e4:
        DEC EDX
    scene_004226e5:
        MOV dword ptr [ESP + 0x2c],EDX
    scene_004226e9:
        NOT EDX
    scene_004226eb:
        AND ECX,EDX
    scene_004226ed:
        AND EDX,ESI
    scene_004226ef:
        XOR ESI,ESI
    scene_004226f1:
        MOV EDI,dword ptr [EAX + 0x4]
    scene_004226f4:
        TEST EDI,EDI
    scene_004226f6:
        JLE scene_0042271f
    scene_004226f8:
        MOV EAX,dword ptr [EAX + 0x8]
    scene_004226fb:
        MOV dword ptr [ESP + 0x24],EBX
    scene_004226ff:
        MOV EBX,dword ptr [EAX + ESI*0x4]
    scene_00422702:
        TEST EBX,EBX
    scene_00422704:
        JZ scene_00422716
    scene_00422706:
        CMP ECX,dword ptr [EBX + 0x10]
    scene_00422709:
        JNZ scene_00422716
    scene_0042270b:
        CMP EDX,dword ptr [EBX + 0x14]
    scene_0042270e:
        JNZ scene_00422716
    scene_00422710:
        MOV EBX,dword ptr [ESP + 0x24]
    scene_00422714:
        JMP scene_0042271f
    scene_00422716:
        INC ESI
    scene_00422717:
        CMP ESI,EDI
    scene_00422719:
        JL scene_004226ff
    scene_0042271b:
        MOV EBX,dword ptr [ESP + 0x24]
    scene_0042271f:
        CMP ESI,EDI
    scene_00422721:
        JL scene_00422727
    scene_00422723:
        XOR EAX,EAX
    scene_00422725:
        JMP scene_00422795
    scene_00422727:
        MOV EAX,dword ptr [ESP + 0x20]
    scene_0042272b:
        MOV EDX,dword ptr [EAX + 0x8]
    scene_0042272e:
        MOV EDX,dword ptr [EDX + ESI*0x4]
    scene_00422731:
        MOV ESI,dword ptr [ESP + 0x2c]
    scene_00422735:
        MOV ECX,dword ptr [EAX + 0x10]
    scene_00422738:
        MOV EAX,0x1
    scene_0042273d:
        AND dword ptr [ESP + 0x38],ESI
    scene_00422741:
        AND dword ptr [ESP + 0x28],ESI
    scene_00422745:
        SHL EAX,CL
    scene_00422747:
        SAR EAX,0x1
    scene_00422749:
        CMP EAX,0x1
    scene_0042274c:
        JZ scene_00422fec
    scene_00422752:
        MOV ECX,dword ptr [ESP + 0x38]
    scene_00422756:
        TEST EAX,ECX
    scene_00422758:
        JZ scene_00422761
    scene_0042275a:
        MOV ESI,0x1
    scene_0042275f:
        JMP scene_00422763
    scene_00422761:
        XOR ESI,ESI
    scene_00422763:
        MOV ECX,dword ptr [ESP + 0x28]
    scene_00422767:
        TEST ECX,EAX
    scene_00422769:
        JZ scene_00422772
    scene_0042276b:
        MOV ECX,0x1
    scene_00422770:
        JMP scene_00422774
    scene_00422772:
        XOR ECX,ECX
    scene_00422774:
        ADD ESI,ESI
    scene_00422776:
        ADD ESI,ESI
    scene_00422778:
        ADD EDX,ESI
    scene_0042277a:
        MOV ECX,dword ptr [EDX + ECX*0x8]
    scene_0042277d:
        TEST ECX,ECX
    scene_0042277f:
        JZ scene_00422fe5
    scene_00422785:
        PUSH EAX
    scene_00422786:
        MOV EAX,dword ptr [ESP + 0x2c]
    scene_0042278a:
        PUSH EAX
    scene_0042278b:
        MOV EDX,dword ptr [ESP + 0x40]
    scene_0042278f:
        PUSH EDX
    scene_00422790:
        CALL sceneLightingLeaf
    scene_00422795:
        TEST EAX,EAX
    scene_00422797:
        JZ scene_00422fd0
    scene_0042279d:
        MOV ECX,dword ptr [EAX + 0x4]
    scene_004227a0:
        XOR ESI,ESI
    scene_004227a2:
        TEST ECX,ECX
    scene_004227a4:
        JLE scene_0042295a
    scene_004227aa:
        MOV EAX,dword ptr [EAX + 0x8]
    scene_004227ad:
        MOV EDX,dword ptr [EBX + 0x8c]
    scene_004227b3:
        MOV dword ptr [ESP + 0x28],EAX
    scene_004227b7:
        MOV dword ptr [ESP + 0x2c],ECX
    scene_004227bb:
        MOV dword ptr [ESP + 0x24],EBX
    scene_004227bf:
        FLD dword ptr [ESP + 0x3c]
    scene_004227c3:
        MOV ECX,dword ptr [ESP + 0x28]
    scene_004227c7:
        MOV ECX,dword ptr [ECX + ESI*0x4]
    scene_004227ca:
        LEA EBX,[ECX + ECX*0x1]
    scene_004227cd:
        ADD EBX,EBX
    scene_004227cf:
        SUB EBX,ECX
    scene_004227d1:
        ADD EBX,EBX
    scene_004227d3:
        ADD EBX,EBX
    scene_004227d5:
        SUB EBX,ECX
    scene_004227d7:
        INC ESI
    scene_004227d8:
        FCOM dword ptr [EDX + EBX*0x4 + 0x14]
    scene_004227dc:
        FNSTSW AX
    scene_004227de:
        SAHF
    scene_004227df:
        JC scene_00422948
    scene_004227e5:
        FLD dword ptr [EDX + EBX*0x4 + 0x10]
    scene_004227e9:
        FSUBR dword ptr [ESP + 0x34]
    scene_004227ed:
        FLD dword ptr [EDX + EBX*0x4 + 0x18]
    scene_004227f1:
        FXCH ST(1)
    scene_004227f3:
        FMUL st(0), ST(0)
    scene_004227f5:
        FXCH ST(1)
    scene_004227f7:
        FSUBR dword ptr [ESP + 0x30]
    scene_004227fb:
        FMUL st(0), ST(0)
    scene_004227fd:
        FADDP ST(1), ST(0)
    scene_004227ff:
        FCOMP dword ptr [EDX + EBX*0x4 + 0xc]
    scene_00422803:
        FNSTSW AX
    scene_00422805:
        SAHF
    scene_00422806:
        JA scene_00422948
    scene_0042280c:
        FSTP dword ptr [ESP + 0x3c]
    scene_00422810:
        MOV EAX,dword ptr [EDX + EBX*0x4]
    scene_00422813:
        MOV EDI,dword ptr [EDX + EBX*0x4 + 0x4]
    scene_00422817:
        MOV dword ptr [ESP + 0x44],ECX
    scene_0042281b:
        LEA ECX,[EAX + EAX*0x1]
    scene_0042281e:
        ADD ECX,ECX
    scene_00422820:
        SUB ECX,EAX
    scene_00422822:
        LEA EAX,[ECX + ECX*0x1]
    scene_00422825:
        ADD EAX,EAX
    scene_00422827:
        ADD EAX,EAX
    scene_00422829:
        SUB EAX,ECX
    scene_0042282b:
        ADD EAX,EAX
    scene_0042282d:
        MOV ECX,dword ptr [ESP + 0x24]
    scene_00422831:
        MOV ECX,dword ptr [ECX + 0x7c]
    scene_00422834:
        FLD dword ptr [ECX + EAX*0x8]
    scene_00422837:
        FLD dword ptr [ECX + EAX*0x8 + 0x8]
    scene_0042283b:
        LEA EAX,[EDI + EDI*0x1]
    scene_0042283e:
        ADD EAX,EAX
    scene_00422840:
        SUB EAX,EDI
    scene_00422842:
        LEA EDI,[EAX + EAX*0x1]
    scene_00422845:
        ADD EDI,EDI
    scene_00422847:
        ADD EDI,EDI
    scene_00422849:
        SUB EDI,EAX
    scene_0042284b:
        ADD EDI,EDI
    scene_0042284d:
        MOV EAX,dword ptr [EDX + EBX*0x4 + 0x8]
    scene_00422851:
        FLD dword ptr [ECX + EDI*0x8]
    scene_00422854:
        FSUB st(0), ST(2)
    scene_00422856:
        FLD dword ptr [ECX + EDI*0x8 + 0x8]
    scene_0042285a:
        LEA EDI,[EAX + EAX*0x1]
    scene_0042285d:
        ADD EDI,EDI
    scene_0042285f:
        SUB EDI,EAX
    scene_00422861:
        LEA EAX,[EDI + EDI*0x1]
    scene_00422864:
        ADD EAX,EAX
    scene_00422866:
        ADD EAX,EAX
    scene_00422868:
        SUB EAX,EDI
    scene_0042286a:
        ADD EAX,EAX
    scene_0042286c:
        FLD dword ptr [ECX + EAX*0x8]
    scene_0042286f:
        FXCH ST(1)
    scene_00422871:
        FSUB st(0), ST(3)
    scene_00422873:
        FXCH ST(1)
    scene_00422875:
        FSUB st(0), ST(4)
    scene_00422877:
        FLD dword ptr [ECX + EAX*0x8 + 0x8]
    scene_0042287b:
        FSUB st(0), ST(4)
    scene_0042287d:
        MOV ECX,dword ptr [ESP + 0x44]
    scene_00422881:
        FXCH ST(5)
    scene_00422883:
        FSUBR dword ptr [ESP + 0x34]
    scene_00422887:
        FSTP dword ptr [ESP + 0x54]
    scene_0042288b:
        FXCH ST(3)
    scene_0042288d:
        FSUBR dword ptr [ESP + 0x30]
    scene_00422891:
        FSTP dword ptr [ESP + 0x50]
    scene_00422895:
        FLD dword ptr [EDX + EBX*0x4 + 0x1c]
    scene_00422899:
        FLD ST(0)
    scene_0042289b:
        FMUL st(0), ST(3)
    scene_0042289d:
        FLD dword ptr [EDX + EBX*0x4 + 0x20]
    scene_004228a1:
        FLD ST(0)
    scene_004228a3:
        FMUL st(0), ST(4)
    scene_004228a5:
        FADDP ST(2), ST(0)
    scene_004228a7:
        FXCH ST(1)
    scene_004228a9:
        FSTP dword ptr [ESP + 0x4c]
    scene_004228ad:
        FLD dword ptr [EDX + EBX*0x4 + 0x24]
    scene_004228b1:
        FMUL ST(4), ST(0)
    scene_004228b3:
        FLD dword ptr [EDX + EBX*0x4 + 0x28]
    scene_004228b7:
        FMUL ST(4), ST(0)
    scene_004228b9:
        FXCH ST(4)
    scene_004228bb:
        FADDP ST(5), ST(0)
    scene_004228bd:
        FXCH ST(4)
    scene_004228bf:
        FSTP dword ptr [ESP + 0x48]
    scene_004228c3:
        FLD ST(1)
    scene_004228c5:
        FMUL st(0), ST(5)
    scene_004228c7:
        FLD ST(1)
    scene_004228c9:
        FMUL st(0), ST(7)
    scene_004228cb:
        FADDP ST(1), ST(0)
    scene_004228cd:
        FXCH ST(4)
    scene_004228cf:
        FMUL ST(5), ST(0)
    scene_004228d1:
        FXCH ST(3)
    scene_004228d3:
        FMUL ST(6), ST(0)
    scene_004228d5:
        FXCH ST(6)
    scene_004228d7:
        FADDP ST(5), ST(0)
    scene_004228d9:
        FLD dword ptr [ESP + 0x54]
    scene_004228dd:
        FMUL ST(2), ST(0)
    scene_004228df:
        FMULP ST(3), ST(0)
    scene_004228e1:
        FLD dword ptr [ESP + 0x50]
    scene_004228e5:
        FMUL ST(1), ST(0)
    scene_004228e7:
        FXCH ST(1)
    scene_004228e9:
        FADDP ST(2), ST(0)
    scene_004228eb:
        FMULP ST(5), ST(0)
    scene_004228ed:
        FXCH ST(4)
    scene_004228ef:
        FADDP ST(1), ST(0)
    scene_004228f1:
        FXCH ST(1)
    scene_004228f3:
        FMUL st(0), ST(3)
    scene_004228f5:
        FLD dword ptr [ESP + 0x4c]
    scene_004228f9:
        FMULP ST(4), ST(0)
    scene_004228fb:
        FXCH ST(1)
    scene_004228fd:
        FMUL ST(2), ST(0)
    scene_004228ff:
        FLD dword ptr [ESP + 0x48]
    scene_00422903:
        FMULP ST(1), ST(0)
    scene_00422905:
        FADDP ST(3), ST(0)
    scene_00422907:
        FADDP ST(1), ST(0)
    scene_00422909:
        FLD qword ptr [sceneConstant008f9820]
    scene_0042290f:
        FCOM ST(2)
    scene_00422911:
        FNSTSW AX
    scene_00422913:
        SAHF
    scene_00422914:
        FLD dword ptr [ESP + 0x3c]
    scene_00422918:
        JBE scene_00422922
    scene_0042291a:
        FSTP ST(3)
    scene_0042291c:
        FSTP ST(0)
    scene_0042291e:
        FSTP ST(0)
    scene_00422920:
        JMP scene_00422948
    scene_00422922:
        FXCH ST(1)
    scene_00422924:
        FCOMP ST(2)
    scene_00422926:
        FNSTSW AX
    scene_00422928:
        SAHF
    scene_00422929:
        JBE scene_00422931
    scene_0042292b:
        FSTP ST(2)
    scene_0042292d:
        FSTP ST(0)
    scene_0042292f:
        JMP scene_00422948
    scene_00422931:
        FLD ST(2)
    scene_00422933:
        FADD st(0), ST(2)
    scene_00422935:
        FCOMP qword ptr [sceneConstant008f9828]
    scene_0042293b:
        FNSTSW AX
    scene_0042293d:
        SAHF
    scene_0042293e:
        JBE scene_00422f43
    scene_00422944:
        FSTP ST(2)
    scene_00422946:
        FSTP ST(0)
    scene_00422948:
        MOV EAX,dword ptr [ESP + 0x2c]
    scene_0042294c:
        CMP ESI,EAX
    scene_0042294e:
        JL scene_004227c3
    scene_00422954:
        FSTP ST(0)
    scene_00422956:
        MOV EBX,dword ptr [ESP + 0x24]
    scene_0042295a:
        MOV dword ptr [EBX + 0xb8],0xffffffff
    scene_00422964:
        FLD dword ptr [sceneConstant008f9840]
    scene_0042296a:
        MOV EAX,dword ptr [EBX + 0xb8]
    scene_00422970:
        CMP EAX,-0x1
    scene_00422973:
        JZ scene_00422f32
    scene_00422979:
        LEA ECX,[EAX + EAX*0x1]
    scene_0042297c:
        ADD ECX,ECX
    scene_0042297e:
        SUB ECX,EAX
    scene_00422980:
        ADD ECX,ECX
    scene_00422982:
        ADD ECX,ECX
    scene_00422984:
        SUB ECX,EAX
    scene_00422986:
        MOV EDX,dword ptr [EBX + 0x8c]
    scene_0042298c:
        MOV ESI,dword ptr [ESP + 0x1c]
    scene_00422990:
        FSUBR dword ptr [ESI + 0x4]
    scene_00422993:
        FCOM dword ptr [EBX + 0x94]
    scene_00422999:
        FNSTSW AX
    scene_0042299b:
        SAHF
    scene_0042299c:
        JNC scene_004229ae
    scene_0042299e:
        FSTP ST(0)
    scene_004229a0:
        XOR EAX,EAX
    scene_004229a2:
        MOV dword ptr [ESP + 0x2c],EAX
    scene_004229a6:
        FLD dword ptr [sceneConstant008f9844]
    scene_004229ac:
        JMP scene_004229fd
    scene_004229ae:
        FCOM dword ptr [EBX + 0x9c]
    scene_004229b4:
        FNSTSW AX
    scene_004229b6:
        SAHF
    scene_004229b7:
        JC scene_004229cc
    scene_004229b9:
        FSTP ST(0)
    scene_004229bb:
        MOV EAX,0x2
    scene_004229c0:
        MOV dword ptr [ESP + 0x2c],EAX
    scene_004229c4:
        FLD dword ptr [sceneConstant008f9844]
    scene_004229ca:
        JMP scene_004229fd
    scene_004229cc:
        MOV EAX,0x1
    scene_004229d1:
        MOV dword ptr [ESP + 0x2c],EAX
    scene_004229d5:
        MOV ESI,EAX
    scene_004229d7:
        FCOM dword ptr [EBX + ESI*0x4 + 0x94]
    scene_004229de:
        FNSTSW AX
    scene_004229e0:
        SAHF
    scene_004229e1:
        JC scene_00422f0e
    scene_004229e7:
        INC ESI
    scene_004229e8:
        CMP ESI,0x3
    scene_004229eb:
        FLD dword ptr [sceneConstant008f9844]
    scene_004229f1:
        JGE scene_004229f7
    scene_004229f3:
        FSTP ST(0)
    scene_004229f5:
        JMP scene_004229d7
    scene_004229f7:
        FSTP ST(1)
    scene_004229f9:
        MOV dword ptr [ESP + 0x2c],ESI
    scene_004229fd:
        MOV dword ptr [ESP + 0x44],ECX
    scene_00422a01:
        MOV ESI,dword ptr [EDX + ECX*0x4]
    scene_00422a04:
        LEA EAX,[ESI + ESI*0x1]
    scene_00422a07:
        MOV dword ptr [ESP + 0x40],EDX
    scene_00422a0b:
        ADD EAX,EAX
    scene_00422a0d:
        SUB EAX,ESI
    scene_00422a0f:
        LEA ESI,[EAX + EAX*0x1]
    scene_00422a12:
        ADD ESI,ESI
    scene_00422a14:
        ADD ESI,ESI
    scene_00422a16:
        SUB ESI,EAX
    scene_00422a18:
        ADD ESI,ESI
    scene_00422a1a:
        ADD ESI,ESI
    scene_00422a1c:
        ADD ESI,ESI
    scene_00422a1e:
        ADD ESI,ESI
    scene_00422a20:
        MOV EDI,dword ptr [EDX + ECX*0x4 + 0x4]
    scene_00422a24:
        ADD ESI,dword ptr [EBX + 0x7c]
    scene_00422a27:
        LEA EAX,[EDI + EDI*0x1]
    scene_00422a2a:
        ADD EAX,EAX
    scene_00422a2c:
        SUB EAX,EDI
    scene_00422a2e:
        LEA EDI,[EAX + EAX*0x1]
    scene_00422a31:
        ADD EDI,EDI
    scene_00422a33:
        ADD EDI,EDI
    scene_00422a35:
        SUB EDI,EAX
    scene_00422a37:
        ADD EDI,EDI
    scene_00422a39:
        ADD EDI,EDI
    scene_00422a3b:
        ADD EDI,EDI
    scene_00422a3d:
        ADD EDI,EDI
    scene_00422a3f:
        ADD EDI,dword ptr [EBX + 0x7c]
    scene_00422a42:
        MOV ECX,dword ptr [EDX + ECX*0x4 + 0x8]
    scene_00422a46:
        LEA EAX,[ECX + ECX*0x1]
    scene_00422a49:
        ADD EAX,EAX
    scene_00422a4b:
        SUB EAX,ECX
    scene_00422a4d:
        LEA EDX,[EAX + EAX*0x1]
    scene_00422a50:
        ADD EDX,EDX
    scene_00422a52:
        ADD EDX,EDX
    scene_00422a54:
        SUB EDX,EAX
    scene_00422a56:
        ADD EDX,EDX
    scene_00422a58:
        ADD EDX,EDX
    scene_00422a5a:
        ADD EDX,EDX
    scene_00422a5c:
        ADD EDX,EDX
    scene_00422a5e:
        MOV EAX,dword ptr [ESP + 0x2c]
    scene_00422a62:
        LEA ECX,[EAX + EAX*0x1]
    scene_00422a65:
        ADD EDX,dword ptr [EBX + 0x7c]
    scene_00422a68:
        ADD ECX,ECX
    scene_00422a6a:
        SUB ECX,EAX
    scene_00422a6c:
        ADD ECX,ECX
    scene_00422a6e:
        ADD ECX,ECX
    scene_00422a70:
        LEA EAX,[ECX + ECX*0x8]
    scene_00422a73:
        ADD ESI,EAX
    scene_00422a75:
        ADD EDI,EAX
    scene_00422a77:
        ADD EAX,EDX
    scene_00422a79:
        MOV dword ptr [ESP + 0x38],EDI
    scene_00422a7d:
        XOR EDI,EDI
    scene_00422a7f:
        MOV EDX,dword ptr [ESP + 0x40]
    scene_00422a83:
        FLD dword ptr [EBX + 0xbc]
    scene_00422a89:
        MOV ECX,dword ptr [ESP + 0x44]
    scene_00422a8d:
        FLD dword ptr [EBX + 0xc0]
    scene_00422a93:
        FLD dword ptr [sceneConstant008f9848]
    scene_00422a99:
        FSUB st(0), ST(2)
    scene_00422a9b:
        FSUB st(0), ST(1)
    scene_00422a9d:
        MOV dword ptr [ESP + 0x24],EBX
    scene_00422aa1:
        MOV EBX,dword ptr [ESP + 0x38]
    scene_00422aa5:
        FSTP dword ptr [ESP + 0x34]
    scene_00422aa9:
        FXCH ST(2)
    scene_00422aab:
        FSTP dword ptr [ESP + 0x30]
    scene_00422aaf:
        JMP scene_00422abf
    scene_00422ab1:
        FSTP dword ptr [ESP + EDI*0x1 + 0x140]
    scene_00422ab8:
        FSTP dword ptr [ESP + EDI*0x1 + 0x144]
    scene_00422abf:
        FLD dword ptr [ESI + EDI*0x1 + 0xc]
    scene_00422ac3:
        FLD dword ptr [ESP + 0x34]
    scene_00422ac7:
        FMUL ST(1), ST(0)
    scene_00422ac9:
        FLD dword ptr [ESI + EDI*0x1 + 0x10]
    scene_00422acd:
        FMUL st(0), ST(1)
    scene_00422acf:
        FLD dword ptr [ESI + EDI*0x1 + 0x14]
    scene_00422ad3:
        FMULP ST(2), ST(0)
    scene_00422ad5:
        FLD dword ptr [EBX + EDI*0x1 + 0xc]
    scene_00422ad9:
        FMUL st(0), ST(4)
    scene_00422adb:
        FADDP ST(3), ST(0)
    scene_00422add:
        FLD dword ptr [EBX + EDI*0x1 + 0x10]
    scene_00422ae1:
        FMUL st(0), ST(4)
    scene_00422ae3:
        FADDP ST(1), ST(0)
    scene_00422ae5:
        FLD dword ptr [EBX + EDI*0x1 + 0x14]
    scene_00422ae9:
        FMUL st(0), ST(4)
    scene_00422aeb:
        FADDP ST(2), ST(0)
    scene_00422aed:
        FLD dword ptr [EDI + EAX*0x1 + 0xc]
    scene_00422af1:
        FMUL st(0), ST(5)
    scene_00422af3:
        FADDP ST(3), ST(0)
    scene_00422af5:
        FLD dword ptr [EDI + EAX*0x1 + 0x10]
    scene_00422af9:
        FMUL st(0), ST(5)
    scene_00422afb:
        FADDP ST(1), ST(0)
    scene_00422afd:
        FLD dword ptr [EDI + EAX*0x1 + 0x14]
    scene_00422b01:
        FMUL st(0), ST(5)
    scene_00422b03:
        FADDP ST(2), ST(0)
    scene_00422b05:
        FXCH ST(2)
    scene_00422b07:
        FSTP dword ptr [ESP + EDI*0x1 + 0x148]
    scene_00422b0e:
        FXCH ST(1)
    scene_00422b10:
        ADD EDI,0xc
    scene_00422b13:
        CMP EDI,0x6c
    scene_00422b16:
        JL scene_00422ab1
    scene_00422b18:
        FSTP dword ptr [ESP + EDI*0x1 + 0x140]
    scene_00422b1f:
        FSTP dword ptr [ESP + EDI*0x1 + 0x144]
    scene_00422b26:
        FSTP ST(1)
    scene_00422b28:
        FSTP ST(0)
    scene_00422b2a:
        MOV EBX,dword ptr [ESP + 0x24]
    scene_00422b2e:
        FLD dword ptr [ESP + 0x30]
    scene_00422b32:
        FCOM qword ptr [sceneConstant008f9838]
    scene_00422b38:
        FNSTSW AX
    scene_00422b3a:
        SAHF
    scene_00422b3b:
        JZ scene_00422de9
    scene_00422b41:
        MOV ESI,dword ptr [ESP + 0x2c]
    scene_00422b45:
        LEA EAX,[ESI + 0x1]
    scene_00422b48:
        MOV EDI,dword ptr [EDX + ECX*0x4]
    scene_00422b4b:
        MOV dword ptr [ESP + 0x38],EAX
    scene_00422b4f:
        LEA EAX,[EDI + EDI*0x1]
    scene_00422b52:
        ADD EAX,EAX
    scene_00422b54:
        SUB EAX,EDI
    scene_00422b56:
        LEA EDI,[EAX + EAX*0x1]
    scene_00422b59:
        ADD EDI,EDI
    scene_00422b5b:
        ADD EDI,EDI
    scene_00422b5d:
        SUB EDI,EAX
    scene_00422b5f:
        ADD EDI,EDI
    scene_00422b61:
        ADD EDI,EDI
    scene_00422b63:
        ADD EDI,EDI
    scene_00422b65:
        ADD EDI,EDI
    scene_00422b67:
        ADD EDI,dword ptr [EBX + 0x7c]
    scene_00422b6a:
        MOV EAX,dword ptr [EDX + ECX*0x4 + 0x4]
    scene_00422b6e:
        MOV ECX,dword ptr [EDX + ECX*0x4 + 0x8]
    scene_00422b72:
        MOV dword ptr [ESP + 0x28],EDI
    scene_00422b76:
        LEA EDI,[EAX + EAX*0x1]
    scene_00422b79:
        ADD EDI,EDI
    scene_00422b7b:
        SUB EDI,EAX
    scene_00422b7d:
        LEA EAX,[EDI + EDI*0x1]
    scene_00422b80:
        ADD EAX,EAX
    scene_00422b82:
        ADD EAX,EAX
    scene_00422b84:
        SUB EAX,EDI
    scene_00422b86:
        ADD EAX,EAX
    scene_00422b88:
        ADD EAX,EAX
    scene_00422b8a:
        ADD EAX,EAX
    scene_00422b8c:
        ADD EAX,EAX
    scene_00422b8e:
        ADD EAX,dword ptr [EBX + 0x7c]
    scene_00422b91:
        LEA EDI,[ECX + ECX*0x1]
    scene_00422b94:
        ADD EDI,EDI
    scene_00422b96:
        SUB EDI,ECX
    scene_00422b98:
        LEA EDX,[EDI + EDI*0x1]
    scene_00422b9b:
        ADD EDX,EDX
    scene_00422b9d:
        ADD EDX,EDX
    scene_00422b9f:
        SUB EDX,EDI
    scene_00422ba1:
        ADD EDX,EDX
    scene_00422ba3:
        ADD EDX,EDX
    scene_00422ba5:
        ADD EDX,EDX
    scene_00422ba7:
        ADD EDX,EDX
    scene_00422ba9:
        ADD EDX,dword ptr [EBX + 0x7c]
    scene_00422bac:
        LEA ECX,[ESI + ESI*0x1 + 0x2]
    scene_00422bb0:
        ADD ECX,ECX
    scene_00422bb2:
        SUB ECX,dword ptr [ESP + 0x38]
    scene_00422bb6:
        ADD ECX,ECX
    scene_00422bb8:
        ADD ECX,ECX
    scene_00422bba:
        LEA ECX,[ECX + ECX*0x8]
    scene_00422bbd:
        MOV ESI,dword ptr [ESP + 0x28]
    scene_00422bc1:
        ADD ESI,ECX
    scene_00422bc3:
        ADD EAX,ECX
    scene_00422bc5:
        ADD ECX,EDX
    scene_00422bc7:
        XOR EDX,EDX
    scene_00422bc9:
        FLD dword ptr [EBX + 0xbc]
    scene_00422bcf:
        FLD dword ptr [EBX + 0xc0]
    scene_00422bd5:
        FLD dword ptr [sceneConstant008f9848]
    scene_00422bdb:
        FSUB st(0), ST(2)
    scene_00422bdd:
        FSUB st(0), ST(1)
    scene_00422bdf:
        FSTP dword ptr [ESP + 0x34]
    scene_00422be3:
        FXCH ST(2)
    scene_00422be5:
        FSTP dword ptr [ESP + 0x30]
    scene_00422be9:
        JMP scene_00422bf9
    scene_00422beb:
        FSTP dword ptr [ESP + EDX*0x1 + 0xd4]
    scene_00422bf2:
        FSTP dword ptr [ESP + EDX*0x1 + 0xd8]
    scene_00422bf9:
        FLD dword ptr [ESI + EDX*0x1 + 0xc]
    scene_00422bfd:
        FLD dword ptr [ESP + 0x34]
    scene_00422c01:
        FMUL ST(1), ST(0)
    scene_00422c03:
        FLD dword ptr [ESI + EDX*0x1 + 0x10]
    scene_00422c07:
        FMUL st(0), ST(1)
    scene_00422c09:
        FLD dword ptr [ESI + EDX*0x1 + 0x14]
    scene_00422c0d:
        FMULP ST(2), ST(0)
    scene_00422c0f:
        FLD dword ptr [EAX + EDX*0x1 + 0xc]
    scene_00422c13:
        FMUL st(0), ST(4)
    scene_00422c15:
        FADDP ST(3), ST(0)
    scene_00422c17:
        FLD dword ptr [EAX + EDX*0x1 + 0x10]
    scene_00422c1b:
        FMUL st(0), ST(4)
    scene_00422c1d:
        FADDP ST(1), ST(0)
    scene_00422c1f:
        FLD dword ptr [EAX + EDX*0x1 + 0x14]
    scene_00422c23:
        FMUL st(0), ST(4)
    scene_00422c25:
        FADDP ST(2), ST(0)
    scene_00422c27:
        FLD dword ptr [EDX + ECX*0x1 + 0xc]
    scene_00422c2b:
        FMUL st(0), ST(5)
    scene_00422c2d:
        FADDP ST(3), ST(0)
    scene_00422c2f:
        FLD dword ptr [EDX + ECX*0x1 + 0x10]
    scene_00422c33:
        FMUL st(0), ST(5)
    scene_00422c35:
        FADDP ST(1), ST(0)
    scene_00422c37:
        FLD dword ptr [EDX + ECX*0x1 + 0x14]
    scene_00422c3b:
        FMUL st(0), ST(5)
    scene_00422c3d:
        FADDP ST(2), ST(0)
    scene_00422c3f:
        FXCH ST(2)
    scene_00422c41:
        FSTP dword ptr [ESP + EDX*0x1 + 0xdc]
    scene_00422c48:
        FXCH ST(1)
    scene_00422c4a:
        ADD EDX,0xc
    scene_00422c4d:
        CMP EDX,0x6c
    scene_00422c50:
        JL scene_00422beb
    scene_00422c52:
        FSTP dword ptr [ESP + EDX*0x1 + 0xd4]
    scene_00422c59:
        FSTP dword ptr [ESP + EDX*0x1 + 0xd8]
    scene_00422c60:
        FSTP ST(1)
    scene_00422c62:
        FSTP ST(0)
    scene_00422c64:
        FLD dword ptr [ESP + 0x30]
    scene_00422c68:
        XOR EAX,EAX
    scene_00422c6a:
        FLD dword ptr [sceneConstant008f9848]
    scene_00422c70:
        FSUB st(0), ST(1)
    scene_00422c72:
        JMP scene_00422c7c
    scene_00422c74:
        FSTP dword ptr [ESP + EAX*0x1 + 0x68]
    scene_00422c78:
        FSTP dword ptr [ESP + EAX*0x1 + 0x6c]
    scene_00422c7c:
        FLD dword ptr [ESP + EAX*0x1 + 0x148]
    scene_00422c83:
        FMUL st(0), ST(1)
    scene_00422c85:
        FLD dword ptr [ESP + EAX*0x1 + 0x14c]
    scene_00422c8c:
        FMUL st(0), ST(2)
    scene_00422c8e:
        FLD dword ptr [ESP + EAX*0x1 + 0x150]
    scene_00422c95:
        FMUL st(0), ST(3)
    scene_00422c97:
        FLD dword ptr [ESP + EAX*0x1 + 0xdc]
    scene_00422c9e:
        FMUL st(0), ST(5)
    scene_00422ca0:
        FADDP ST(3), ST(0)
    scene_00422ca2:
        FLD dword ptr [ESP + EAX*0x1 + 0xe0]
    scene_00422ca9:
        FMUL st(0), ST(5)
    scene_00422cab:
        FADDP ST(2), ST(0)
    scene_00422cad:
        FLD dword ptr [ESP + EAX*0x1 + 0xe4]
    scene_00422cb4:
        FMUL st(0), ST(5)
    scene_00422cb6:
        FADDP ST(1), ST(0)
    scene_00422cb8:
        FXCH ST(2)
    scene_00422cba:
        FSTP dword ptr [ESP + EAX*0x1 + 0x70]
    scene_00422cbe:
        ADD EAX,0xc
    scene_00422cc1:
        CMP EAX,0x6c
    scene_00422cc4:
        JL scene_00422c74
    scene_00422cc6:
        FSTP dword ptr [ESP + EAX*0x1 + 0x68]
    scene_00422cca:
        FSTP dword ptr [ESP + EAX*0x1 + 0x6c]
    scene_00422cce:
        FSTP ST(1)
    scene_00422cd0:
        FSTP ST(0)
    scene_00422cd2:
        MOV EDX,dword ptr [ESP + 0x70]
    scene_00422cd6:
        MOV EAX,dword ptr [ESP + 0x18]
    scene_00422cda:
        MOV dword ptr [EAX],EDX
    scene_00422cdc:
        MOV ECX,dword ptr [ESP + 0x74]
    scene_00422ce0:
        MOV dword ptr [EAX + 0x4],ECX
    scene_00422ce3:
        MOV EBX,dword ptr [ESP + 0x78]
    scene_00422ce7:
        MOV dword ptr [EAX + 0x8],EBX
    scene_00422cea:
        MOV ESI,dword ptr [ESP + 0x7c]
    scene_00422cee:
        MOV dword ptr [EAX + 0xc],ESI
    scene_00422cf1:
        MOV EDI,dword ptr [ESP + 0x80]
    scene_00422cf8:
        MOV dword ptr [EAX + 0x10],EDI
    scene_00422cfb:
        MOV EDX,dword ptr [ESP + 0x84]
    scene_00422d02:
        MOV dword ptr [EAX + 0x14],EDX
    scene_00422d05:
        MOV EDX,dword ptr [ESP + 0x88]
    scene_00422d0c:
        MOV dword ptr [EAX + 0x18],EDX
    scene_00422d0f:
        MOV EDX,dword ptr [ESP + 0x8c]
    scene_00422d16:
        MOV dword ptr [EAX + 0x1c],EDX
    scene_00422d19:
        MOV EDX,dword ptr [ESP + 0x90]
    scene_00422d20:
        MOV dword ptr [EAX + 0x20],EDX
    scene_00422d23:
        MOV EDX,dword ptr [ESP + 0x94]
    scene_00422d2a:
        MOV dword ptr [EAX + 0x24],EDX
    scene_00422d2d:
        MOV EDX,dword ptr [ESP + 0x98]
    scene_00422d34:
        MOV dword ptr [EAX + 0x28],EDX
    scene_00422d37:
        MOV EDX,dword ptr [ESP + 0x9c]
    scene_00422d3e:
        MOV dword ptr [EAX + 0x2c],EDX
    scene_00422d41:
        MOV EDX,dword ptr [ESP + 0xa0]
    scene_00422d48:
        MOV dword ptr [EAX + 0x30],EDX
    scene_00422d4b:
        MOV EDX,dword ptr [ESP + 0xa4]
    scene_00422d52:
        MOV dword ptr [EAX + 0x34],EDX
    scene_00422d55:
        MOV EDX,dword ptr [ESP + 0xa8]
    scene_00422d5c:
        MOV dword ptr [EAX + 0x38],EDX
    scene_00422d5f:
        MOV EDX,dword ptr [ESP + 0xac]
    scene_00422d66:
        MOV dword ptr [EAX + 0x3c],EDX
    scene_00422d69:
        MOV EDX,dword ptr [ESP + 0xb0]
    scene_00422d70:
        MOV dword ptr [EAX + 0x40],EDX
    scene_00422d73:
        MOV EDX,dword ptr [ESP + 0xb4]
    scene_00422d7a:
        MOV dword ptr [EAX + 0x44],EDX
    scene_00422d7d:
        MOV EDX,dword ptr [ESP + 0xb8]
    scene_00422d84:
        MOV dword ptr [EAX + 0x48],EDX
    scene_00422d87:
        MOV EDX,dword ptr [ESP + 0xbc]
    scene_00422d8e:
        MOV dword ptr [EAX + 0x4c],EDX
    scene_00422d91:
        MOV EDX,dword ptr [ESP + 0xc0]
    scene_00422d98:
        MOV dword ptr [EAX + 0x50],EDX
    scene_00422d9b:
        MOV EDX,dword ptr [ESP + 0xc4]
    scene_00422da2:
        MOV dword ptr [EAX + 0x54],EDX
    scene_00422da5:
        MOV EDX,dword ptr [ESP + 0xc8]
    scene_00422dac:
        MOV dword ptr [EAX + 0x58],EDX
    scene_00422daf:
        MOV EDX,dword ptr [ESP + 0xcc]
    scene_00422db6:
        MOV dword ptr [EAX + 0x5c],EDX
    scene_00422db9:
        MOV EDX,dword ptr [ESP + 0xd0]
    scene_00422dc0:
        MOV dword ptr [EAX + 0x60],EDX
    scene_00422dc3:
        MOV EDX,dword ptr [ESP + 0xd4]
    scene_00422dca:
        MOV dword ptr [EAX + 0x64],EDX
    scene_00422dcd:
        MOV EDX,dword ptr [ESP + 0xd8]
    scene_00422dd4:
        MOV dword ptr [EAX + 0x68],EDX
    scene_00422dd7:
        MOV EAX,0x1
    scene_00422ddc:
        ADD ESP,0x1b4
    scene_00422de2:
        POP EBX
    scene_00422de3:
        POP ESI
    scene_00422de4:
        POP EDI
    scene_00422de5:
        MOV ESP,EBP
    scene_00422de7:
        POP EBP
    scene_00422de8:
        RET
    scene_00422de9:
        FSTP ST(0)
    scene_00422deb:
        MOV EDX,dword ptr [ESP + 0x148]
    scene_00422df2:
        MOV EAX,dword ptr [ESP + 0x18]
    scene_00422df6:
        MOV dword ptr [EAX],EDX
    scene_00422df8:
        MOV ECX,dword ptr [ESP + 0x14c]
    scene_00422dff:
        MOV dword ptr [EAX + 0x4],ECX
    scene_00422e02:
        MOV EBX,dword ptr [ESP + 0x150]
    scene_00422e09:
        MOV dword ptr [EAX + 0x8],EBX
    scene_00422e0c:
        MOV ESI,dword ptr [ESP + 0x154]
    scene_00422e13:
        MOV dword ptr [EAX + 0xc],ESI
    scene_00422e16:
        MOV EDI,dword ptr [ESP + 0x158]
    scene_00422e1d:
        MOV dword ptr [EAX + 0x10],EDI
    scene_00422e20:
        MOV EDX,dword ptr [ESP + 0x15c]
    scene_00422e27:
        MOV dword ptr [EAX + 0x14],EDX
    scene_00422e2a:
        MOV EDX,dword ptr [ESP + 0x160]
    scene_00422e31:
        MOV dword ptr [EAX + 0x18],EDX
    scene_00422e34:
        MOV EDX,dword ptr [ESP + 0x164]
    scene_00422e3b:
        MOV dword ptr [EAX + 0x1c],EDX
    scene_00422e3e:
        MOV EDX,dword ptr [ESP + 0x168]
    scene_00422e45:
        MOV dword ptr [EAX + 0x20],EDX
    scene_00422e48:
        MOV EDX,dword ptr [ESP + 0x16c]
    scene_00422e4f:
        MOV dword ptr [EAX + 0x24],EDX
    scene_00422e52:
        MOV EDX,dword ptr [ESP + 0x170]
    scene_00422e59:
        MOV dword ptr [EAX + 0x28],EDX
    scene_00422e5c:
        MOV EDX,dword ptr [ESP + 0x174]
    scene_00422e63:
        MOV dword ptr [EAX + 0x2c],EDX
    scene_00422e66:
        MOV EDX,dword ptr [ESP + 0x178]
    scene_00422e6d:
        MOV dword ptr [EAX + 0x30],EDX
    scene_00422e70:
        MOV EDX,dword ptr [ESP + 0x17c]
    scene_00422e77:
        MOV dword ptr [EAX + 0x34],EDX
    scene_00422e7a:
        MOV EDX,dword ptr [ESP + 0x180]
    scene_00422e81:
        MOV dword ptr [EAX + 0x38],EDX
    scene_00422e84:
        MOV EDX,dword ptr [ESP + 0x184]
    scene_00422e8b:
        MOV dword ptr [EAX + 0x3c],EDX
    scene_00422e8e:
        MOV EDX,dword ptr [ESP + 0x188]
    scene_00422e95:
        MOV dword ptr [EAX + 0x40],EDX
    scene_00422e98:
        MOV EDX,dword ptr [ESP + 0x18c]
    scene_00422e9f:
        MOV dword ptr [EAX + 0x44],EDX
    scene_00422ea2:
        MOV EDX,dword ptr [ESP + 0x190]
    scene_00422ea9:
        MOV dword ptr [EAX + 0x48],EDX
    scene_00422eac:
        MOV EDX,dword ptr [ESP + 0x194]
    scene_00422eb3:
        MOV dword ptr [EAX + 0x4c],EDX
    scene_00422eb6:
        MOV EDX,dword ptr [ESP + 0x198]
    scene_00422ebd:
        MOV dword ptr [EAX + 0x50],EDX
    scene_00422ec0:
        MOV EDX,dword ptr [ESP + 0x19c]
    scene_00422ec7:
        MOV dword ptr [EAX + 0x54],EDX
    scene_00422eca:
        MOV EDX,dword ptr [ESP + 0x1a0]
    scene_00422ed1:
        MOV dword ptr [EAX + 0x58],EDX
    scene_00422ed4:
        MOV EDX,dword ptr [ESP + 0x1a4]
    scene_00422edb:
        MOV dword ptr [EAX + 0x5c],EDX
    scene_00422ede:
        MOV EDX,dword ptr [ESP + 0x1a8]
    scene_00422ee5:
        MOV dword ptr [EAX + 0x60],EDX
    scene_00422ee8:
        MOV EDX,dword ptr [ESP + 0x1ac]
    scene_00422eef:
        MOV dword ptr [EAX + 0x64],EDX
    scene_00422ef2:
        MOV EDX,dword ptr [ESP + 0x1b0]
    scene_00422ef9:
        MOV dword ptr [EAX + 0x68],EDX
    scene_00422efc:
        MOV EAX,0x1
    scene_00422f01:
        ADD ESP,0x1b4
    scene_00422f07:
        POP EBX
    scene_00422f08:
        POP ESI
    scene_00422f09:
        POP EDI
    scene_00422f0a:
        MOV ESP,EBP
    scene_00422f0c:
        POP EBP
    scene_00422f0d:
        RET
    scene_00422f0e:
        MOV dword ptr [ESP + 0x2c],ESI
    scene_00422f12:
        MOV EAX,ESI
    scene_00422f14:
        DEC EAX
    scene_00422f15:
        MOV dword ptr [ESP + 0x2c],EAX
    scene_00422f19:
        FLD dword ptr [EBX + EAX*0x4 + 0x94]
    scene_00422f20:
        FSUB ST(1), ST(0)
    scene_00422f22:
        FLD dword ptr [EBX + EAX*0x4 + 0x98]
    scene_00422f29:
        FSUBRP ST(1), ST(0)
    scene_00422f2b:
        FDIVP ST(1), ST(0)
    scene_00422f2d:
        JMP scene_004229fd
    scene_00422f32:
        FSTP ST(0)
    scene_00422f34:
        XOR EAX,EAX
    scene_00422f36:
        ADD ESP,0x1b4
    scene_00422f3c:
        POP EBX
    scene_00422f3d:
        POP ESI
    scene_00422f3e:
        POP EDI
    scene_00422f3f:
        MOV ESP,EBP
    scene_00422f41:
        POP EBP
    scene_00422f42:
        RET
    scene_00422f43:
        FSTP ST(0)
    scene_00422f45:
        MOV dword ptr [ESP + 0x38],EBX
    scene_00422f49:
        MOV EBX,dword ptr [ESP + 0x24]
    scene_00422f4d:
        MOV EAX,dword ptr [ESP + 0x38]
    scene_00422f51:
        MOV dword ptr [ESP + 0x24],EBX
    scene_00422f55:
        MOV dword ptr [EBX + 0xb8],ECX
    scene_00422f5b:
        FXCH ST(1)
    scene_00422f5d:
        FST dword ptr [EBX + 0xbc]
    scene_00422f63:
        FXCH ST(1)
    scene_00422f65:
        FST dword ptr [EBX + 0xc0]
    scene_00422f6b:
        MOV ECX,dword ptr [EDX + EAX*0x4]
    scene_00422f6e:
        LEA ESI,[ECX + ECX*0x1]
    scene_00422f71:
        ADD ESI,ESI
    scene_00422f73:
        SUB ESI,ECX
    scene_00422f75:
        LEA ECX,[ESI + ESI*0x1]
    scene_00422f78:
        ADD ECX,ECX
    scene_00422f7a:
        ADD ECX,ECX
    scene_00422f7c:
        SUB ECX,ESI
    scene_00422f7e:
        ADD ECX,ECX
    scene_00422f80:
        MOV ESI,dword ptr [EBX + 0x7c]
    scene_00422f83:
        MOV EBX,dword ptr [EDX + EAX*0x4 + 0x4]
    scene_00422f87:
        LEA EDI,[EBX + EBX*0x1]
    scene_00422f8a:
        ADD EDI,EDI
    scene_00422f8c:
        SUB EDI,EBX
    scene_00422f8e:
        LEA EBX,[EDI + EDI*0x1]
    scene_00422f91:
        ADD EBX,EBX
    scene_00422f93:
        ADD EBX,EBX
    scene_00422f95:
        SUB EBX,EDI
    scene_00422f97:
        ADD EBX,EBX
    scene_00422f99:
        MOV EDX,dword ptr [EDX + EAX*0x4 + 0x8]
    scene_00422f9d:
        LEA EAX,[EDX + EDX*0x1]
    scene_00422fa0:
        ADD EAX,EAX
    scene_00422fa2:
        SUB EAX,EDX
    scene_00422fa4:
        LEA EDX,[EAX + EAX*0x1]
    scene_00422fa7:
        ADD EDX,EDX
    scene_00422fa9:
        ADD EDX,EDX
    scene_00422fab:
        SUB EDX,EAX
    scene_00422fad:
        ADD EDX,EDX
    scene_00422faf:
        FLD dword ptr [ESI + ECX*0x8 + 0x4]
    scene_00422fb3:
        FLD dword ptr [ESI + EBX*0x8 + 0x4]
    scene_00422fb7:
        FSUB st(0), ST(1)
    scene_00422fb9:
        FMULP ST(3), ST(0)
    scene_00422fbb:
        FADD ST(2), ST(0)
    scene_00422fbd:
        MOV EBX,dword ptr [ESP + 0x24]
    scene_00422fc1:
        FLD dword ptr [ESI + EDX*0x8 + 0x4]
    scene_00422fc5:
        FSUBRP ST(1), ST(0)
    scene_00422fc7:
        FMULP ST(1), ST(0)
    scene_00422fc9:
        FADDP ST(1), ST(0)
    scene_00422fcb:
        JMP scene_0042296a
    scene_00422fd0:
        MOV dword ptr [EBX + 0xb8],0xffffffff
    scene_00422fda:
        FLD dword ptr [sceneConstant008f9840]
    scene_00422fe0:
        JMP scene_0042296a
    scene_00422fe5:
        XOR EAX,EAX
    scene_00422fe7:
        JMP scene_00422795
    scene_00422fec:
        MOV EAX,dword ptr [ESP + 0x38]
    scene_00422ff0:
        AND EAX,0x1
    scene_00422ff3:
        ADD EAX,EAX
    scene_00422ff5:
        ADD EAX,EAX
    scene_00422ff7:
        ADD EDX,EAX
    scene_00422ff9:
        MOV ECX,dword ptr [ESP + 0x28]
    scene_00422ffd:
        AND ECX,0x1
    scene_00423000:
        MOV EAX,dword ptr [EDX + ECX*0x8]
    scene_00423003:
        JMP scene_00422795
    scene_00423008:
        FSTP ST(0)
    scene_0042300a:
        FLD dword ptr [sceneConstant008f9840]
    scene_00423010:
        JMP scene_004225bd
    scene_00423015:
        FSTP ST(0)
    scene_00423017:
        MOV dword ptr [ESP + 0x38],EBX
    scene_0042301b:
        MOV EBX,dword ptr [ESP + 0x24]
    scene_0042301f:
        MOV EAX,dword ptr [ESP + 0x38]
    scene_00423023:
        MOV dword ptr [ESP + 0x24],EBX
    scene_00423027:
        MOV EDI,dword ptr [EBX + 0x7c]
    scene_0042302a:
        MOV dword ptr [EBX + 0xb8],ECX
    scene_00423030:
        FXCH ST(1)
    scene_00423032:
        FST dword ptr [EBX + 0xbc]
    scene_00423038:
        FXCH ST(1)
    scene_0042303a:
        FST dword ptr [EBX + 0xc0]
    scene_00423040:
        MOV ECX,dword ptr [EDX + EAX*0x4]
    scene_00423043:
        LEA EBX,[ECX + ECX*0x1]
    scene_00423046:
        ADD EBX,EBX
    scene_00423048:
        SUB EBX,ECX
    scene_0042304a:
        LEA ESI,[EBX + EBX*0x1]
    scene_0042304d:
        ADD ESI,ESI
    scene_0042304f:
        ADD ESI,ESI
    scene_00423051:
        SUB ESI,EBX
    scene_00423053:
        ADD ESI,ESI
    scene_00423055:
        MOV EBX,dword ptr [EDX + EAX*0x4 + 0x4]
    scene_00423059:
        LEA ECX,[EBX + EBX*0x1]
    scene_0042305c:
        ADD ECX,ECX
    scene_0042305e:
        SUB ECX,EBX
    scene_00423060:
        LEA EBX,[ECX + ECX*0x1]
    scene_00423063:
        ADD EBX,EBX
    scene_00423065:
        ADD EBX,EBX
    scene_00423067:
        SUB EBX,ECX
    scene_00423069:
        ADD EBX,EBX
    scene_0042306b:
        MOV EDX,dword ptr [EDX + EAX*0x4 + 0x8]
    scene_0042306f:
        LEA EAX,[EDX + EDX*0x1]
    scene_00423072:
        ADD EAX,EAX
    scene_00423074:
        SUB EAX,EDX
    scene_00423076:
        LEA EDX,[EAX + EAX*0x1]
    scene_00423079:
        ADD EDX,EDX
    scene_0042307b:
        ADD EDX,EDX
    scene_0042307d:
        SUB EDX,EAX
    scene_0042307f:
        ADD EDX,EDX
    scene_00423081:
        FLD dword ptr [EDI + ESI*0x8 + 0x4]
    scene_00423085:
        FLD dword ptr [EDI + EBX*0x8 + 0x4]
    scene_00423089:
        FSUB st(0), ST(1)
    scene_0042308b:
        FMULP ST(3), ST(0)
    scene_0042308d:
        FADD ST(2), ST(0)
    scene_0042308f:
        MOV EBX,dword ptr [ESP + 0x24]
    scene_00423093:
        FLD dword ptr [EDI + EDX*0x8 + 0x4]
    scene_00423097:
        FSUBRP ST(1), ST(0)
    scene_00423099:
        FMULP ST(1), ST(0)
    scene_0042309b:
        FADDP ST(1), ST(0)
    scene_0042309d:
        JMP scene_0042258b
    scene_004230a2:
        MOV dword ptr [EBX + 0xb8],0xffffffff
    scene_004230ac:
        FLD dword ptr [sceneConstant008f9840]
    scene_004230b2:
        JMP scene_0042258b
    scene_004230b7:
        XOR EAX,EAX
    scene_004230b9:
        JMP scene_004223b6
    scene_004230be:
        AND EDX,0x1
    scene_004230c1:
        ADD EDX,EDX
    scene_004230c3:
        ADD EDX,EDX
    scene_004230c5:
        MOV EAX,dword ptr [ESP + 0x38]
    scene_004230c9:
        ADD EAX,EDX
    scene_004230cb:
        AND ESI,0x1
    scene_004230ce:
        MOV EAX,dword ptr [EAX + ESI*0x8]
    scene_004230d1:
        JMP scene_004223b6
    scene_004230d6:
        XOR EAX,EAX
    scene_004230d8:
        MOV dword ptr [EDX],EAX
    scene_004230da:
        MOV dword ptr [EDX + 0x4],EAX
    scene_004230dd:
        MOV dword ptr [EDX + 0x8],EAX
    scene_004230e0:
        MOV dword ptr [EDX + 0xc],EAX
    scene_004230e3:
        MOV dword ptr [EDX + 0x10],EAX
    scene_004230e6:
        MOV dword ptr [EDX + 0x14],EAX
    scene_004230e9:
        MOV dword ptr [EDX + 0x18],EAX
    scene_004230ec:
        MOV dword ptr [EDX + 0x1c],EAX
    scene_004230ef:
        MOV dword ptr [EDX + 0x20],EAX
    scene_004230f2:
        MOV dword ptr [EDX + 0x24],EAX
    scene_004230f5:
        MOV dword ptr [EDX + 0x28],EAX
    scene_004230f8:
        MOV dword ptr [EDX + 0x2c],EAX
    scene_004230fb:
        MOV dword ptr [EDX + 0x30],EAX
    scene_004230fe:
        MOV dword ptr [EDX + 0x34],EAX
    scene_00423101:
        MOV dword ptr [EDX + 0x38],EAX
    scene_00423104:
        MOV dword ptr [EDX + 0x3c],EAX
    scene_00423107:
        MOV dword ptr [EDX + 0x40],EAX
    scene_0042310a:
        MOV dword ptr [EDX + 0x44],EAX
    scene_0042310d:
        MOV dword ptr [EDX + 0x48],EAX
    scene_00423110:
        MOV dword ptr [EDX + 0x4c],EAX
    scene_00423113:
        MOV dword ptr [EDX + 0x50],EAX
    scene_00423116:
        MOV dword ptr [EDX + 0x54],EAX
    scene_00423119:
        MOV dword ptr [EDX + 0x58],EAX
    scene_0042311c:
        MOV dword ptr [EDX + 0x5c],EAX
    scene_0042311f:
        MOV dword ptr [EDX + 0x60],EAX
    scene_00423122:
        MOV dword ptr [EDX + 0x64],EAX
    scene_00423125:
        MOV dword ptr [EDX + 0x68],EAX
    scene_00423128:
        MOV EDX,0x3f800000
    scene_0042312d:
        MOV EAX,dword ptr [ESP + 0x18]
    scene_00423131:
        MOV ECX,0x3f000000
    scene_00423136:
        MOV dword ptr [ESP + 0x64],EDX
    scene_0042313a:
        MOV dword ptr [ESP + 0x68],EDX
    scene_0042313e:
        MOV dword ptr [ESP + 0x6c],EDX
    scene_00423142:
        MOV dword ptr [EAX],0x3f800000
    scene_00423148:
        MOV dword ptr [EAX + 0x4],0x3f800000
    scene_0042314f:
        MOV dword ptr [EAX + 0x8],0x3f800000
    scene_00423156:
        MOV dword ptr [ESP + 0x58],ECX
    scene_0042315a:
        MOV dword ptr [ESP + 0x5c],ECX
    scene_0042315e:
        MOV dword ptr [ESP + 0x60],ECX
    scene_00423162:
        MOV dword ptr [EAX + 0xc],0x3f000000
    scene_00423169:
        MOV dword ptr [EAX + 0x10],0x3f000000
    scene_00423170:
        MOV dword ptr [EAX + 0x14],0x3f000000
    scene_00423177:
        MOV EAX,0x1
    scene_0042317c:
        ADD ESP,0x1b4
    scene_00423182:
        POP EBX
    scene_00423183:
        POP ESI
    scene_00423184:
        POP EDI
    scene_00423185:
        MOV ESP,EBP
    scene_00423187:
        POP EBP
    scene_00423188:
        RET
