// Complete native007dc2bc from output/garage_effect_configuration_dependencies.
// Local compiled source; no original executable addresses or callbacks.
    native_007dc2bc:
        PUSH EBP
    native_007dc2bd:
        MOV EBP,ESP
    native_007dc2bf:
        AND ESP,0xfffffff8
    native_007dc2c2:
        PUSH EDI
    native_007dc2c3:
        PUSH ESI
    native_007dc2c4:
        PUSH EBX
    native_007dc2c5:
        SUB ESP,0x164
    native_007dc2cb:
        MOV EDI,ECX
    native_007dc2cd:
        MOV EAX,dword ptr [EBP + 0x10]
    native_007dc2d0:
        MOV EDX,0xffffffff
    native_007dc2d5:
        MOV dword ptr [ESP + 0x20],EDX
    native_007dc2d9:
        FLD dword ptr [EAX]
    native_007dc2db:
        FCOM dword ptr [groundFloat00925dac]
    native_007dc2e1:
        FNSTSW AX
    native_007dc2e3:
        SAHF
    native_007dc2e4:
        JA native_007dc2fc
    native_007dc2e6:
        FSTP ST(0)
    native_007dc2e8:
        MOV EAX,0xffffffff
    native_007dc2ed:
        ADD ESP,0x164
    native_007dc2f3:
        POP EBX
    native_007dc2f4:
        POP ESI
    native_007dc2f5:
        POP EDI
    native_007dc2f6:
        MOV ESP,EBP
    native_007dc2f8:
        POP EBP
    native_007dc2f9:
        RET 0x10
    native_007dc2fc:
        XOR EDX,EDX
    native_007dc2fe:
        LEA ECX,[EDI + 0x2c]
    native_007dc301:
        MOV EBX,dword ptr [EBP + 0x8]
    native_007dc304:
        MOV dword ptr [ESP + 0xb4],EDX
    native_007dc30b:
        FLD dword ptr [EBX]
    native_007dc30d:
        FCOM dword ptr [EDI + 0x2c]
    native_007dc310:
        FNSTSW AX
    native_007dc312:
        SAHF
    native_007dc313:
        JC native_007dc368
    native_007dc315:
        FCOM dword ptr [EDI + 0x38]
    native_007dc318:
        FNSTSW AX
    native_007dc31a:
        SAHF
    native_007dc31b:
        JA native_007dc364
    native_007dc31d:
        MOV EDX,dword ptr [EBP + 0x8]
    native_007dc320:
        FLD dword ptr [EDX + 0x4]
    native_007dc323:
        FCOM dword ptr [EDI + 0x30]
    native_007dc326:
        FNSTSW AX
    native_007dc328:
        SAHF
    native_007dc329:
        JC native_007dc35e
    native_007dc32b:
        FCOMP dword ptr [EDI + 0x3c]
    native_007dc32e:
        FNSTSW AX
    native_007dc330:
        SAHF
    native_007dc331:
        JA native_007dc35a
    native_007dc333:
        MOV EDX,dword ptr [EBP + 0x8]
    native_007dc336:
        FLD dword ptr [EDX + 0x8]
    native_007dc339:
        FCOM dword ptr [EDI + 0x34]
    native_007dc33c:
        FNSTSW AX
    native_007dc33e:
        SAHF
    native_007dc33f:
        JC native_007dc354
    native_007dc341:
        FCOMP dword ptr [EDI + 0x40]
    native_007dc344:
        FNSTSW AX
    native_007dc346:
        SAHF
    native_007dc347:
        JBE native_007dc34d
    native_007dc349:
        XOR EAX,EAX
    native_007dc34b:
        JMP native_007dc36a
    native_007dc34d:
        MOV EAX,0x1
    native_007dc352:
        JMP native_007dc36a
    native_007dc354:
        FSTP ST(0)
    native_007dc356:
        XOR EAX,EAX
    native_007dc358:
        JMP native_007dc36a
    native_007dc35a:
        XOR EAX,EAX
    native_007dc35c:
        JMP native_007dc36a
    native_007dc35e:
        FSTP ST(0)
    native_007dc360:
        XOR EAX,EAX
    native_007dc362:
        JMP native_007dc36a
    native_007dc364:
        XOR EAX,EAX
    native_007dc366:
        JMP native_007dc36a
    native_007dc368:
        XOR EAX,EAX
    native_007dc36a:
        TEST EAX,EAX
    native_007dc36c:
        JZ native_007dd6e9
    native_007dc372:
        FSTP ST(1)
    native_007dc374:
        FSTP ST(0)
    native_007dc376:
        MOV EAX,dword ptr [EDI + 0x24]
    native_007dc379:
        MOV EBX,dword ptr [EDI + 0x28]
    native_007dc37c:
        CMP EAX,EBX
    native_007dc37e:
        JG native_007dc473
    native_007dc384:
        MOV ESI,EAX
    native_007dc386:
        JLE native_007dc38c
    native_007dc388:
        MOV ESI,EBX
    native_007dc38a:
        MOV EBX,EAX
    native_007dc38c:
        INC EBX
    native_007dc38d:
        CMP ESI,EBX
    native_007dc38f:
        JZ native_007dc3ea
    native_007dc391:
        MOV ECX,ESI
    native_007dc393:
        AND ECX,0x1f
    native_007dc396:
        JZ native_007dc3ea
    native_007dc398:
        MOV EAX,ESI
    native_007dc39a:
        SAR EAX,0x5
    native_007dc39d:
        XOR EDX,EDX
    native_007dc39f:
        MOV dword ptr [ESP + 0x90],EDX
    native_007dc3a6:
        MOV EDX,0x1
    native_007dc3ab:
        SHL EDX,CL
    native_007dc3ad:
        TEST ECX,ECX
    native_007dc3af:
        MOV dword ptr [ESP + 0x94],EDX
    native_007dc3b6:
        JZ native_007dc3db
    native_007dc3b8:
        MOV ECX,dword ptr [ESP + 0x90]
    native_007dc3bf:
        CMP ESI,EBX
    native_007dc3c1:
        JGE native_007dc867
    native_007dc3c7:
        OR ECX,EDX
    native_007dc3c9:
        ADD EDX,EDX
    native_007dc3cb:
        INC ESI
    native_007dc3cc:
        TEST ESI,0x1f
    native_007dc3d2:
        JNZ native_007dc3bf
    native_007dc3d4:
        MOV dword ptr [ESP + 0x90],ECX
    native_007dc3db:
        MOV ECX,dword ptr [EDI + 0x1c]
    native_007dc3de:
        MOV EDX,dword ptr [ESP + 0x90]
    native_007dc3e5:
        NOT EDX
    native_007dc3e7:
        AND dword ptr [ECX + EAX*0x4],EDX
    native_007dc3ea:
        MOV EAX,EBX
    native_007dc3ec:
        AND EAX,0x1f
    native_007dc3ef:
        JZ native_007dc453
    native_007dc3f1:
        MOV EDX,EBX
    native_007dc3f3:
        SAR EDX,0x5
    native_007dc3f6:
        LEA ECX,[EBX + -0x1]
    native_007dc3f9:
        MOV dword ptr [ESP + 0x90],EDX
    native_007dc400:
        XOR EDX,EDX
    native_007dc402:
        MOV dword ptr [ESP + 0x8c],EDX
    native_007dc409:
        MOV EDX,0x1
    native_007dc40e:
        SHL EDX,CL
    native_007dc410:
        TEST EAX,EAX
    native_007dc412:
        MOV dword ptr [ESP + 0x94],EDX
    native_007dc419:
        JZ native_007dc43d
    native_007dc41b:
        MOV EAX,EDX
    native_007dc41d:
        MOV EDX,dword ptr [ESP + 0x8c]
    native_007dc424:
        CMP EBX,ESI
    native_007dc426:
        JLE native_007dc873
    native_007dc42c:
        OR EDX,EAX
    native_007dc42e:
        SAR EAX,0x1
    native_007dc430:
        DEC EBX
    native_007dc431:
        TEST BL,0x1f
    native_007dc434:
        JNZ native_007dc424
    native_007dc436:
        MOV dword ptr [ESP + 0x8c],EDX
    native_007dc43d:
        MOV EDX,dword ptr [EDI + 0x1c]
    native_007dc440:
        MOV EAX,dword ptr [ESP + 0x8c]
    native_007dc447:
        NOT EAX
    native_007dc449:
        MOV ECX,dword ptr [ESP + 0x90]
    native_007dc450:
        AND dword ptr [EDX + ECX*0x4],EAX
    native_007dc453:
        CMP EBX,ESI
    native_007dc455:
        JZ native_007dc473
    native_007dc457:
        SUB EBX,ESI
    native_007dc459:
        INC EBX
    native_007dc45a:
        SAR EBX,0x3
    native_007dc45d:
        SAR ESI,0x5
    native_007dc460:
        ADD ESI,ESI
    native_007dc462:
        ADD ESI,ESI
    native_007dc464:
        ADD ESI,dword ptr [EDI + 0x1c]
    native_007dc467:
        PUSH EBX
    native_007dc468:
        PUSH 0x0
    native_007dc46a:
        PUSH ESI
    native_007dc46b:
        CALL groundClear
    native_007dc470:
        ADD ESP,0xc
    native_007dc473:
        MOV EAX,dword ptr [EDI + 0x88]
    native_007dc479:
        MOV EDX,dword ptr [EBP + 0x14]
    native_007dc47c:
        TEST EDX,EDX
    native_007dc47e:
        MOV dword ptr [EDI + 0x24],EAX
    native_007dc481:
        MOV dword ptr [EDI + 0x28],0xffffffff
    native_007dc488:
        JL native_007dc4c4
    native_007dc48a:
        MOV EDX,dword ptr [EDI + 0x1c]
    native_007dc48d:
        MOV EBX,dword ptr [EBP + 0x14]
    native_007dc490:
        SAR EBX,0x5
    native_007dc493:
        MOV ECX,dword ptr [EBP + 0x14]
    native_007dc496:
        MOV EAX,0x1
    native_007dc49b:
        MOV ESI,dword ptr [EBP + 0x14]
    native_007dc49e:
        SHL EAX,CL
    native_007dc4a0:
        OR dword ptr [EDX + EBX*0x4],EAX
    native_007dc4a3:
        MOV EDX,dword ptr [EDI + 0x24]
    native_007dc4a6:
        CMP ESI,EDX
    native_007dc4a8:
        MOV EAX,dword ptr [EBP + 0x14]
    native_007dc4ab:
        JGE native_007dc4af
    native_007dc4ad:
        MOV EDX,EAX
    native_007dc4af:
        MOV EAX,dword ptr [EBP + 0x14]
    native_007dc4b2:
        MOV dword ptr [EDI + 0x24],EDX
    native_007dc4b5:
        MOV EDX,dword ptr [EDI + 0x28]
    native_007dc4b8:
        CMP EAX,EDX
    native_007dc4ba:
        MOV EAX,dword ptr [EBP + 0x14]
    native_007dc4bd:
        JLE native_007dc4c1
    native_007dc4bf:
        MOV EDX,EAX
    native_007dc4c1:
        MOV dword ptr [EDI + 0x28],EDX
    native_007dc4c4:
        FLD dword ptr [ESP + 0xb4]
    native_007dc4cb:
        MOV EDX,dword ptr [ESP + 0xb4]
    native_007dc4d2:
        MOV ECX,dword ptr [EBP + 0xc]
    native_007dc4d5:
        FLD dword ptr [ECX]
    native_007dc4d7:
        FMUL st(0), ST(1)
    native_007dc4d9:
        MOV EBX,dword ptr [EBP + 0x8]
    native_007dc4dc:
        FLD dword ptr [ECX + 0x4]
    native_007dc4df:
        FMUL st(0), ST(2)
    native_007dc4e1:
        MOV ESI,dword ptr [EBP + 0x8]
    native_007dc4e4:
        FLD dword ptr [ECX + 0x8]
    native_007dc4e7:
        FMULP ST(3), ST(0)
    native_007dc4e9:
        MOV EAX,dword ptr [EBP + 0x8]
    native_007dc4ec:
        FXCH ST(1)
    native_007dc4ee:
        FADD dword ptr [EBX]
    native_007dc4f0:
        FXCH ST(1)
    native_007dc4f2:
        FADD dword ptr [ESI + 0x4]
    native_007dc4f5:
        FXCH ST(2)
    native_007dc4f7:
        FADD dword ptr [EAX + 0x8]
    native_007dc4fa:
        MOV EAX,dword ptr [EBP + 0x10]
    native_007dc4fd:
        FLD dword ptr [EAX]
    native_007dc4ff:
        FSTP ST(0)
    native_007dc501:
        MOV EAX,dword ptr [EAX]
    native_007dc503:
        FXCH ST(1)
    native_007dc505:
        FST dword ptr [ESP + 0xb8]
    native_007dc50c:
        FXCH ST(2)
    native_007dc50e:
        FST dword ptr [ESP + 0xbc]
    native_007dc515:
        FXCH ST(1)
    native_007dc517:
        FST dword ptr [ESP + 0xc0]
    native_007dc51e:
        MOV EBX,dword ptr [ECX]
    native_007dc520:
        FLD dword ptr [ECX]
    native_007dc522:
        MOV dword ptr [ESP + 0xc4],EBX
    native_007dc529:
        FLD dword ptr [ECX + 0x4]
    native_007dc52c:
        MOV EBX,dword ptr [ECX + 0x4]
    native_007dc52f:
        MOV dword ptr [ESP + 0xc8],EBX
    native_007dc536:
        MOV EBX,dword ptr [ECX + 0x8]
    native_007dc539:
        FLD dword ptr [ECX + 0x8]
    native_007dc53c:
        MOV dword ptr [ESP + 0xcc],EBX
    native_007dc543:
        MOV dword ptr [ESP + 0xd0],EDX
    native_007dc54a:
        MOV dword ptr [ESP + 0xd4],EAX
    native_007dc551:
        MOV byte ptr [ESP + 0xd8],0x0
    native_007dc559:
        JMP native_007dd48f
    native_007dc55e:
        FLD ST(0)
    native_007dc560:
        FMUL dword ptr [groundFloat00925db4]
    native_007dc566:
        FDIV dword ptr [EDI + 0x58]
    native_007dc569:
        FNSTCW word ptr [ESP + 0x8]
    native_007dc56d:
        MOVZX EAX,word ptr [ESP + 0x8]
    native_007dc572:
        OR EAX,0xc00
    native_007dc577:
        MOV dword ptr [ESP + 0x10],EAX
    native_007dc57b:
        FLDCW word ptr [ESP + 0x10]
    native_007dc57f:
        FISTP dword ptr [ESP + 0x18]
    native_007dc583:
        FLDCW word ptr [ESP + 0x8]
    native_007dc587:
        MOV EAX,dword ptr [ESP + 0x18]
    native_007dc58b:
        TEST EAX,EAX
    native_007dc58d:
        FLD qword ptr [groundFloat00925d70]
    native_007dc593:
        JZ native_007dd76f
    native_007dc599:
        FLDZ
    native_007dc59b:
        FLDZ
    native_007dc59d:
        MOV EBX,dword ptr [ESP + 0xe5]
    native_007dc5a4:
        MOV EDX,dword ptr [ESP + 0xe9]
    native_007dc5ab:
        MOV ESI,dword ptr [ESP + 0xed]
    native_007dc5b2:
        MOV dword ptr [ESP + 0x28],EAX
    native_007dc5b6:
        MOV dword ptr [ESP + 0x84],EDX
    native_007dc5bd:
        MOV dword ptr [ESP + 0x80],EDI
    native_007dc5c4:
        FXCH ST(1)
    native_007dc5c6:
        FSTP dword ptr [ESP + 0x38]
    native_007dc5ca:
        FXCH ST(2)
    native_007dc5cc:
        FSTP dword ptr [ESP + 0x74]
    native_007dc5d0:
        FXCH ST(1)
    native_007dc5d2:
        FSTP dword ptr [ESP + 0x3c]
    native_007dc5d6:
        FSTP qword ptr [ESP + 0x30]
    native_007dc5da:
        XOR EDI,EDI
    native_007dc5dc:
        MOV EAX,dword ptr [ESP + 0x80]
    native_007dc5e3:
        DEC dword ptr [ESP + 0x28]
    native_007dc5e7:
        CMP EBX,dword ptr [EAX + 0x64]
    native_007dc5ea:
        JL native_007dc62b
    native_007dc5ec:
        CMP EBX,dword ptr [EAX + 0x70]
    native_007dc5ef:
        JG native_007dc627
    native_007dc5f1:
        MOV EDX,EAX
    native_007dc5f3:
        MOV EAX,dword ptr [ESP + 0x84]
    native_007dc5fa:
        CMP EAX,dword ptr [EDX + 0x68]
    native_007dc5fd:
        JL native_007dc623
    native_007dc5ff:
        CMP EAX,dword ptr [EDX + 0x74]
    native_007dc602:
        JG native_007dc61f
    native_007dc604:
        MOV EAX,EDX
    native_007dc606:
        CMP ESI,dword ptr [EAX + 0x6c]
    native_007dc609:
        JL native_007dc61b
    native_007dc60b:
        CMP ESI,dword ptr [EAX + 0x78]
    native_007dc60e:
        JLE native_007dc614
    native_007dc610:
        XOR EAX,EAX
    native_007dc612:
        JMP native_007dc62d
    native_007dc614:
        MOV EAX,0x1
    native_007dc619:
        JMP native_007dc62d
    native_007dc61b:
        XOR EAX,EAX
    native_007dc61d:
        JMP native_007dc62d
    native_007dc61f:
        XOR EAX,EAX
    native_007dc621:
        JMP native_007dc62d
    native_007dc623:
        XOR EAX,EAX
    native_007dc625:
        JMP native_007dc62d
    native_007dc627:
        XOR EAX,EAX
    native_007dc629:
        JMP native_007dc62d
    native_007dc62b:
        XOR EAX,EAX
    native_007dc62d:
        TEST EAX,EAX
    native_007dc62f:
        JNZ native_007dc889
    native_007dc635:
        MOV EAX,EBX
    native_007dc637:
        MOV EDX,dword ptr [ESP + 0x84]
    native_007dc63e:
        MOV ECX,ESI
    native_007dc640:
        FLD dword ptr [ESP + 0x74]
    native_007dc644:
        FADD dword ptr [groundFloat00925dc0]
    native_007dc64a:
        MOV dword ptr [ESP + 0x94],ECX
    native_007dc651:
        MOV dword ptr [ESP + 0x90],EDX
    native_007dc658:
        MOV dword ptr [ESP + 0x8c],EAX
    native_007dc65f:
        FLD qword ptr [ESP + 0x30]
    native_007dc663:
        FCOM ST(1)
    native_007dc665:
        FNSTSW AX
    native_007dc667:
        SAHF
    native_007dc668:
        JBE native_007dc677
    native_007dc66a:
        FSTP ST(1)
    native_007dc66c:
        FSTP ST(0)
    native_007dc66e:
        FLD dword ptr [ESP + 0x74]
    native_007dc672:
        JMP native_007dc83e
    native_007dc677:
        FLD qword ptr [ESP + 0x115]
    native_007dc67e:
        FLD qword ptr [ESP + 0x11d]
    native_007dc685:
        FCOM ST(1)
    native_007dc687:
        FNSTSW AX
    native_007dc689:
        SAHF
    native_007dc68a:
        JBE native_007dc724
    native_007dc690:
        FSTP ST(0)
    native_007dc692:
        FLD qword ptr [ESP + 0x125]
    native_007dc699:
        FCOM ST(1)
    native_007dc69b:
        FNSTSW AX
    native_007dc69d:
        SAHF
    native_007dc69e:
        JBE native_007dc6e2
    native_007dc6a0:
        FSTP ST(0)
    native_007dc6a2:
        ADD EBX,dword ptr [ESP + 0xf1]
    native_007dc6a9:
        CMP EBX,dword ptr [ESP + 0xd9]
    native_007dc6b0:
        MOV dword ptr [ESP + 0xe5],EBX
    native_007dc6b7:
        JZ native_007dc6d9
    native_007dc6b9:
        FXCH ST(1)
    native_007dc6bb:
        FADD qword ptr [ESP + 0x145]
    native_007dc6c2:
        FLD qword ptr [ESP + 0x12d]
    native_007dc6c9:
        FADDP ST(2), ST(0)
    native_007dc6cb:
        FXCH ST(1)
    native_007dc6cd:
        FSTP qword ptr [ESP + 0x115]
    native_007dc6d4:
        JMP native_007dc7b2
    native_007dc6d9:
        FSTP ST(0)
    native_007dc6db:
        XOR EAX,EAX
    native_007dc6dd:
        JMP native_007dc7bd
    native_007dc6e2:
        FSTP ST(1)
    native_007dc6e4:
        ADD ESI,dword ptr [ESP + 0xf9]
    native_007dc6eb:
        CMP ESI,dword ptr [ESP + 0xe1]
    native_007dc6f2:
        MOV dword ptr [ESP + 0xed],ESI
    native_007dc6f9:
        JZ native_007dc71b
    native_007dc6fb:
        FXCH ST(1)
    native_007dc6fd:
        FADD qword ptr [ESP + 0x155]
    native_007dc704:
        FLD qword ptr [ESP + 0x13d]
    native_007dc70b:
        FADDP ST(2), ST(0)
    native_007dc70d:
        FXCH ST(1)
    native_007dc70f:
        FSTP qword ptr [ESP + 0x125]
    native_007dc716:
        JMP native_007dc7b2
    native_007dc71b:
        FSTP ST(0)
    native_007dc71d:
        XOR EAX,EAX
    native_007dc71f:
        JMP native_007dc7bd
    native_007dc724:
        FSTP ST(1)
    native_007dc726:
        FLD qword ptr [ESP + 0x125]
    native_007dc72d:
        FCOM ST(1)
    native_007dc72f:
        FNSTSW AX
    native_007dc731:
        SAHF
    native_007dc732:
        JBE native_007dc77e
    native_007dc734:
        FSTP ST(0)
    native_007dc736:
        MOV EAX,dword ptr [ESP + 0x84]
    native_007dc73d:
        ADD EAX,dword ptr [ESP + 0xf5]
    native_007dc744:
        MOV dword ptr [ESP + 0x84],EAX
    native_007dc74b:
        CMP EAX,dword ptr [ESP + 0xdd]
    native_007dc752:
        MOV dword ptr [ESP + 0xe9],EAX
    native_007dc759:
        JZ native_007dc778
    native_007dc75b:
        FXCH ST(1)
    native_007dc75d:
        FADD qword ptr [ESP + 0x14d]
    native_007dc764:
        FLD qword ptr [ESP + 0x135]
    native_007dc76b:
        FADDP ST(2), ST(0)
    native_007dc76d:
        FXCH ST(1)
    native_007dc76f:
        FSTP qword ptr [ESP + 0x11d]
    native_007dc776:
        JMP native_007dc7b2
    native_007dc778:
        FSTP ST(0)
    native_007dc77a:
        XOR EAX,EAX
    native_007dc77c:
        JMP native_007dc7bd
    native_007dc77e:
        FSTP ST(1)
    native_007dc780:
        ADD ESI,dword ptr [ESP + 0xf9]
    native_007dc787:
        CMP ESI,dword ptr [ESP + 0xe1]
    native_007dc78e:
        MOV dword ptr [ESP + 0xed],ESI
    native_007dc795:
        JZ native_007dc7b9
    native_007dc797:
        FXCH ST(1)
    native_007dc799:
        FADD qword ptr [ESP + 0x155]
    native_007dc7a0:
        FLD qword ptr [ESP + 0x13d]
    native_007dc7a7:
        FADDP ST(2), ST(0)
    native_007dc7a9:
        FXCH ST(1)
    native_007dc7ab:
        FSTP qword ptr [ESP + 0x125]
    native_007dc7b2:
        MOV EAX,0x1
    native_007dc7b7:
        JMP native_007dc7bd
    native_007dc7b9:
        FSTP ST(0)
    native_007dc7bb:
        XOR EAX,EAX
    native_007dc7bd:
        TEST EAX,EAX
    native_007dc7bf:
        JZ native_007dc87f
    native_007dc7c5:
        TEST EDI,EDI
    native_007dc7c7:
        JNZ native_007dc7d1
    native_007dc7c9:
        FSTP ST(1)
    native_007dc7cb:
        FSTP qword ptr [ESP + 0x30]
    native_007dc7cf:
        JMP native_007dc82e
    native_007dc7d1:
        MOV ECX,EDI
    native_007dc7d3:
        MOV EAX,EBX
    native_007dc7d5:
        MOV EDX,dword ptr [ESP + 0x8c]
    native_007dc7dc:
        SAR EAX,CL
    native_007dc7de:
        MOV ECX,EDI
    native_007dc7e0:
        SAR EDX,CL
    native_007dc7e2:
        CMP EAX,EDX
    native_007dc7e4:
        JZ native_007dc7ee
    native_007dc7e6:
        FSTP ST(1)
    native_007dc7e8:
        FSTP qword ptr [ESP + 0x30]
    native_007dc7ec:
        JMP native_007dc82e
    native_007dc7ee:
        MOV ECX,EDI
    native_007dc7f0:
        MOV EAX,dword ptr [ESP + 0x84]
    native_007dc7f7:
        SAR EAX,CL
    native_007dc7f9:
        MOV ECX,EDI
    native_007dc7fb:
        MOV EDX,dword ptr [ESP + 0x90]
    native_007dc802:
        SAR EDX,CL
    native_007dc804:
        CMP EAX,EDX
    native_007dc806:
        JZ native_007dc810
    native_007dc808:
        FSTP ST(1)
    native_007dc80a:
        FSTP qword ptr [ESP + 0x30]
    native_007dc80e:
        JMP native_007dc82e
    native_007dc810:
        MOV ECX,EDI
    native_007dc812:
        MOV EAX,ESI
    native_007dc814:
        MOV EDX,dword ptr [ESP + 0x94]
    native_007dc81b:
        SAR EAX,CL
    native_007dc81d:
        MOV ECX,EDI
    native_007dc81f:
        SAR EDX,CL
    native_007dc821:
        CMP EAX,EDX
    native_007dc823:
        JZ native_007dc663
    native_007dc829:
        JMP native_007dd764
    native_007dc82e:
        MOV EAX,dword ptr [ESP + 0x28]
    native_007dc832:
        TEST EAX,EAX
    native_007dc834:
        JNZ native_007dc5da
    native_007dc83a:
        FLD dword ptr [ESP + 0x74]
    native_007dc83e:
        MOV EAX,dword ptr [ESP + 0x20]
    native_007dc842:
        TEST EAX,EAX
    native_007dc844:
        JL native_007dc852
    native_007dc846:
        FADD dword ptr [ESP + 0xd0]
    native_007dc84d:
        MOV EAX,dword ptr [EBP + 0x10]
    native_007dc850:
        FST dword ptr [EAX]
    native_007dc852:
        FSTP ST(0)
    native_007dc854:
        MOV EAX,dword ptr [ESP + 0x20]
    native_007dc858:
        ADD ESP,0x164
    native_007dc85e:
        POP EBX
    native_007dc85f:
        POP ESI
    native_007dc860:
        POP EDI
    native_007dc861:
        MOV ESP,EBP
    native_007dc863:
        POP EBP
    native_007dc864:
        RET 0x10
    native_007dc867:
        MOV dword ptr [ESP + 0x90],ECX
    native_007dc86e:
        JMP native_007dc3db
    native_007dc873:
        MOV dword ptr [ESP + 0x8c],EDX
    native_007dc87a:
        JMP native_007dc43d
    native_007dc87f:
        FSTP ST(1)
    native_007dc881:
        FSTP ST(0)
    native_007dc883:
        FLD dword ptr [ESP + 0x74]
    native_007dc887:
        JMP native_007dc83e
    native_007dc889:
        MOV EAX,dword ptr [ESP + 0x80]
    native_007dc890:
        MOV EAX,dword ptr [EAX + 0x98]
    native_007dc896:
        MOV EDX,dword ptr [EAX + 0xc]
    native_007dc899:
        DEC EDX
    native_007dc89a:
        MOV ECX,EBX
    native_007dc89c:
        MOV dword ptr [ESP + 0x94],EDX
    native_007dc8a3:
        NOT EDX
    native_007dc8a5:
        AND ECX,EDX
    native_007dc8a7:
        MOV dword ptr [ESP + 0x8c],ECX
    native_007dc8ae:
        MOV ECX,dword ptr [ESP + 0x84]
    native_007dc8b5:
        AND ECX,EDX
    native_007dc8b7:
        MOV dword ptr [ESP + 0x88],ECX
    native_007dc8be:
        AND EDX,ESI
    native_007dc8c0:
        MOV ECX,dword ptr [EAX + 0x4]
    native_007dc8c3:
        MOV dword ptr [ESP + 0x7c],EDX
    native_007dc8c7:
        XOR EDX,EDX
    native_007dc8c9:
        TEST ECX,ECX
    native_007dc8cb:
        MOV dword ptr [ESP + 0x5c],ECX
    native_007dc8cf:
        JLE native_007dc949
    native_007dc8d1:
        MOV ECX,dword ptr [EAX]
    native_007dc8d3:
        MOV dword ptr [ESP + 0x78],ECX
    native_007dc8d7:
        LEA ECX,[EDX + EDX*0x1]
    native_007dc8da:
        ADD ECX,ECX
    native_007dc8dc:
        SUB ECX,EDX
    native_007dc8de:
        ADD ECX,ECX
    native_007dc8e0:
        ADD ECX,ECX
    native_007dc8e2:
        SUB ECX,EDX
    native_007dc8e4:
        ADD ECX,ECX
    native_007dc8e6:
        ADD ECX,ECX
    native_007dc8e8:
        MOV dword ptr [ESP + 0x90],ECX
    native_007dc8ef:
        MOV ECX,dword ptr [ESP + 0x78]
    native_007dc8f3:
        MOV dword ptr [ESP + 0x98],EAX
    native_007dc8fa:
        MOV EAX,dword ptr [ESP + 0x90]
    native_007dc901:
        MOV dword ptr [ESP + 0x24],EDI
    native_007dc905:
        MOV dword ptr [ESP + 0x9c],ESI
    native_007dc90c:
        MOV dword ptr [ESP + 0xa0],EBX
    native_007dc913:
        MOV EBX,dword ptr [ESP + 0x5c]
    native_007dc917:
        MOV ESI,dword ptr [ESP + 0x8c]
    native_007dc91e:
        CMP ESI,dword ptr [EAX + ECX*0x1 + 0x20]
    native_007dc922:
        JZ native_007dd452
    native_007dc928:
        ADD EAX,0x2c
    native_007dc92b:
        INC EDX
    native_007dc92c:
        CMP EDX,EBX
    native_007dc92e:
        JL native_007dc91e
    native_007dc930:
        MOV EAX,dword ptr [ESP + 0x98]
    native_007dc937:
        MOV EDI,dword ptr [ESP + 0x24]
    native_007dc93b:
        MOV ESI,dword ptr [ESP + 0x9c]
    native_007dc942:
        MOV EBX,dword ptr [ESP + 0xa0]
    native_007dc949:
        MOV EDX,0xffffffff
    native_007dc94e:
        TEST EDX,EDX
    native_007dc950:
        JGE native_007dc95a
    native_007dc952:
        MOV EAX,dword ptr [EAX + 0x8]
    native_007dc955:
        JMP native_007dca65
    native_007dc95a:
        LEA ECX,[EDX + EDX*0x1]
    native_007dc95d:
        ADD ECX,ECX
    native_007dc95f:
        SUB ECX,EDX
    native_007dc961:
        ADD ECX,ECX
    native_007dc963:
        ADD ECX,ECX
    native_007dc965:
        SUB ECX,EDX
    native_007dc967:
        ADD ECX,ECX
    native_007dc969:
        ADD ECX,ECX
    native_007dc96b:
        MOV EDX,dword ptr [ESP + 0x94]
    native_007dc972:
        ADD ECX,dword ptr [EAX]
    native_007dc974:
        MOV dword ptr [ESP + 0x78],ECX
    native_007dc978:
        MOV ECX,EBX
    native_007dc97a:
        AND ECX,EDX
    native_007dc97c:
        MOV dword ptr [ESP + 0x5c],ECX
    native_007dc980:
        MOV ECX,EDX
    native_007dc982:
        AND EDX,ESI
    native_007dc984:
        AND ECX,dword ptr [ESP + 0x84]
    native_007dc98b:
        MOV dword ptr [ESP + 0x7c],ECX
    native_007dc98f:
        MOV dword ptr [ESP + 0x94],EDX
    native_007dc996:
        MOV ECX,dword ptr [EAX + 0x8]
    native_007dc999:
        MOV EDX,0x1
    native_007dc99e:
        SHL EDX,CL
    native_007dc9a0:
        SAR EDX,0x1
    native_007dc9a2:
        CMP EDX,0x1
    native_007dc9a5:
        JZ native_007dd418
    native_007dc9ab:
        MOV EAX,dword ptr [ESP + 0x5c]
    native_007dc9af:
        TEST EDX,EAX
    native_007dc9b1:
        JZ native_007dc9c1
    native_007dc9b3:
        MOV EAX,0x1
    native_007dc9b8:
        MOV dword ptr [ESP + 0x8c],EAX
    native_007dc9bf:
        JMP native_007dc9ca
    native_007dc9c1:
        XOR EAX,EAX
    native_007dc9c3:
        MOV dword ptr [ESP + 0x8c],EAX
    native_007dc9ca:
        MOV EAX,dword ptr [ESP + 0x7c]
    native_007dc9ce:
        TEST EAX,EDX
    native_007dc9d0:
        JZ native_007dc9e0
    native_007dc9d2:
        MOV EAX,0x1
    native_007dc9d7:
        MOV dword ptr [ESP + 0x90],EAX
    native_007dc9de:
        JMP native_007dc9e9
    native_007dc9e0:
        XOR EAX,EAX
    native_007dc9e2:
        MOV dword ptr [ESP + 0x90],EAX
    native_007dc9e9:
        MOV EAX,dword ptr [ESP + 0x94]
    native_007dc9f0:
        TEST EAX,EDX
    native_007dc9f2:
        JZ native_007dca02
    native_007dc9f4:
        MOV EAX,0x1
    native_007dc9f9:
        MOV dword ptr [ESP + 0x88],EAX
    native_007dca00:
        JMP native_007dca0b
    native_007dca02:
        XOR EAX,EAX
    native_007dca04:
        MOV dword ptr [ESP + 0x88],EAX
    native_007dca0b:
        MOV ECX,dword ptr [ESP + 0x8c]
    native_007dca12:
        ADD ECX,ECX
    native_007dca14:
        ADD ECX,ECX
    native_007dca16:
        MOV EAX,dword ptr [ESP + 0x78]
    native_007dca1a:
        ADD EAX,ECX
    native_007dca1c:
        MOV ECX,dword ptr [ESP + 0x90]
    native_007dca23:
        ADD ECX,ECX
    native_007dca25:
        ADD ECX,ECX
    native_007dca27:
        ADD ECX,ECX
    native_007dca29:
        ADD EAX,ECX
    native_007dca2b:
        MOV ECX,dword ptr [ESP + 0x88]
    native_007dca32:
        ADD ECX,ECX
    native_007dca34:
        MOV ECX,dword ptr [EAX + ECX*0x8]
    native_007dca37:
        TEST ECX,ECX
    native_007dca39:
        JNZ native_007dca4a
    native_007dca3b:
        XOR EAX,EAX
    native_007dca3d:
        TEST EDX,EDX
    native_007dca3f:
        JZ native_007dca65
    native_007dca41:
        INC EAX
    native_007dca42:
        SAR EDX,0x1
    native_007dca44:
        TEST EDX,EDX
    native_007dca46:
        JNZ native_007dca41
    native_007dca48:
        JMP native_007dca65
    native_007dca4a:
        PUSH EDX
    native_007dca4b:
        MOV EAX,dword ptr [ESP + 0x98]
    native_007dca52:
        PUSH EAX
    native_007dca53:
        MOV EDX,dword ptr [ESP + 0x84]
    native_007dca5a:
        PUSH EDX
    native_007dca5b:
        MOV EAX,dword ptr [ESP + 0x68]
    native_007dca5f:
        PUSH EAX
    native_007dca60:
        CALL groundTreeLeaf
    native_007dca65:
        CMP EAX,0xfffff
    native_007dca6a:
        JBE native_007dd410
    native_007dca70:
        MOV EAX,dword ptr [EAX]
    native_007dca72:
        TEST EAX,EAX
    native_007dca74:
        MOV dword ptr [ESP + 0x90],EAX
    native_007dca7b:
        JZ native_007dc635
    native_007dca81:
        MOV EDX,EAX
    native_007dca83:
        FLD dword ptr [EDX]
    native_007dca85:
        FSUB dword ptr [ESP + 0xb8]
    native_007dca8c:
        FLD ST(0)
    native_007dca8e:
        FMUL st(0), ST(0)
    native_007dca90:
        FLD dword ptr [EDX + 0x4]
    native_007dca93:
        FSUB dword ptr [ESP + 0xbc]
    native_007dca9a:
        FLD dword ptr [EDX + 0x8]
    native_007dca9d:
        FLD ST(1)
    native_007dca9f:
        FMUL st(0), ST(0)
    native_007dcaa1:
        FXCH ST(1)
    native_007dcaa3:
        FSUB dword ptr [ESP + 0xc0]
    native_007dcaaa:
        FXCH ST(1)
    native_007dcaac:
        FADDP ST(3), ST(0)
    native_007dcaae:
        FLD ST(0)
    native_007dcab0:
        FMUL st(0), ST(0)
    native_007dcab2:
        FADDP ST(3), ST(0)
    native_007dcab4:
        FXCH ST(2)
    native_007dcab6:
        FSUB dword ptr [EDX + 0xc]
    native_007dcab9:
        FLD dword ptr [groundFloat00925dac]
    native_007dcabf:
        FCOM ST(1)
    native_007dcac1:
        FNSTSW AX
    native_007dcac3:
        SAHF
    native_007dcac4:
        JBE native_007dcad2
    native_007dcac6:
        FSTP ST(2)
    native_007dcac8:
        FSTP ST(2)
    native_007dcaca:
        FSTP ST(2)
    native_007dcacc:
        FSTP ST(0)
    native_007dcace:
        FSTP ST(0)
    native_007dcad0:
        JMP native_007dcb17
    native_007dcad2:
        FLD dword ptr [ESP + 0xc4]
    native_007dcad9:
        FMULP ST(5), ST(0)
    native_007dcadb:
        FLD dword ptr [ESP + 0xc8]
    native_007dcae2:
        FMULP ST(3), ST(0)
    native_007dcae4:
        FXCH ST(2)
    native_007dcae6:
        FADDP ST(4), ST(0)
    native_007dcae8:
        FLD dword ptr [ESP + 0xcc]
    native_007dcaef:
        FMULP ST(3), ST(0)
    native_007dcaf1:
        FXCH ST(2)
    native_007dcaf3:
        FADDP ST(3), ST(0)
    native_007dcaf5:
        FCOM ST(2)
    native_007dcaf7:
        FNSTSW AX
    native_007dcaf9:
        SAHF
    native_007dcafa:
        JA native_007dcb0d
    native_007dcafc:
        FXCH ST(2)
    native_007dcafe:
        FMUL st(0), ST(0)
    native_007dcb00:
        FSUBRP ST(1), ST(0)
    native_007dcb02:
        FCOMPP
    native_007dcb04:
        FNSTSW AX
    native_007dcb06:
        SAHF
    native_007dcb07:
        JNC native_007dcb17
    native_007dcb09:
        XOR EAX,EAX
    native_007dcb0b:
        JMP native_007dcb1c
    native_007dcb0d:
        FSTP ST(2)
    native_007dcb0f:
        FSTP ST(0)
    native_007dcb11:
        FSTP ST(0)
    native_007dcb13:
        XOR EAX,EAX
    native_007dcb15:
        JMP native_007dcb1c
    native_007dcb17:
        MOV EAX,0x1
    native_007dcb1c:
        TEST EAX,EAX
    native_007dcb1e:
        JZ native_007dcc52
    native_007dcb24:
        MOV EAX,EDX
    native_007dcb26:
        MOV EAX,dword ptr [EAX + 0x10]
    native_007dcb29:
        TEST EAX,EAX
    native_007dcb2b:
        JNZ native_007dcbc8
    native_007dcb31:
        MOV EDX,0xffffffff
    native_007dcb36:
        MOV ECX,dword ptr [ESP + 0x90]
    native_007dcb3d:
        MOV EAX,dword ptr [ECX + 0x14]
    native_007dcb40:
        MOV ECX,dword ptr [ECX + 0x18]
    native_007dcb43:
        CMP EAX,ECX
    native_007dcb45:
        JNC native_007dcc57
    native_007dcb4b:
        MOV dword ptr [ESP + 0x7c],ECX
    native_007dcb4f:
        MOV EBX,EAX
    native_007dcb51:
        MOV dword ptr [ESP + 0x5c],EDX
    native_007dcb55:
        MOV dword ptr [ESP + 0x24],EDI
    native_007dcb59:
        MOV ECX,dword ptr [EBX]
    native_007dcb5b:
        AND ECX,0xffffff
    native_007dcb61:
        MOV EDI,ECX
    native_007dcb63:
        MOV dword ptr [ESP + 0x84],ECX
    native_007dcb6a:
        SAR EDI,0x5
    native_007dcb6d:
        MOV EDX,dword ptr [ESP + 0x80]
    native_007dcb74:
        MOV ESI,dword ptr [EDX + 0x1c]
    native_007dcb77:
        MOV EDX,dword ptr [ESI + EDI*0x4]
    native_007dcb7a:
        MOV EAX,0x1
    native_007dcb7f:
        SHL EAX,CL
    native_007dcb81:
        TEST EAX,EDX
    native_007dcb83:
        JZ native_007dcc69
    native_007dcb89:
        ADD EBX,0x4
    native_007dcb8c:
        MOV EDX,dword ptr [ESP + 0x7c]
    native_007dcb90:
        CMP EBX,EDX
    native_007dcb92:
        JC native_007dcb59
    native_007dcb94:
        MOV EDX,dword ptr [ESP + 0x5c]
    native_007dcb98:
        MOV EDI,dword ptr [ESP + 0x24]
    native_007dcb9c:
        MOV EBX,dword ptr [ESP + 0xe5]
    native_007dcba3:
        FLD dword ptr [ESP + 0xd4]
    native_007dcbaa:
        MOV ESI,dword ptr [ESP + 0xe9]
    native_007dcbb1:
        FSTP dword ptr [ESP + 0x74]
    native_007dcbb5:
        MOV dword ptr [ESP + 0x84],ESI
    native_007dcbbc:
        MOV ESI,dword ptr [ESP + 0xed]
    native_007dcbc3:
        JMP native_007dcc57
    native_007dcbc8:
        LEA ESI,[ESP + 0xb8]
    native_007dcbcf:
        LEA EBX,[ESP + 0xc4]
    native_007dcbd6:
        LEA EDX,[ESP + 0xd4]
    native_007dcbdd:
        PUSH EAX
    native_007dcbde:
        PUSH EDX
    native_007dcbdf:
        PUSH EBX
    native_007dcbe0:
        PUSH ESI
    native_007dcbe1:
        MOV ECX,dword ptr [ESP + 0x90]
    native_007dcbe8:
        CALL groundHierarchyTrace
    native_007dcbed:
        MOV dword ptr [ESP + 0x7c],EAX
    native_007dcbf1:
        LEA ESI,[ESP + 0xb8]
    native_007dcbf8:
        LEA EBX,[ESP + 0xc4]
    native_007dcbff:
        LEA EDX,[ESP + 0xd4]
    native_007dcc06:
        MOV EAX,dword ptr [ESP + 0x90]
    native_007dcc0d:
        PUSH dword ptr [EAX + 0x14]
    native_007dcc10:
        PUSH EDX
    native_007dcc11:
        PUSH EBX
    native_007dcc12:
        PUSH ESI
    native_007dcc13:
        MOV ECX,dword ptr [ESP + 0x90]
    native_007dcc1a:
        CALL groundHierarchyTrace
    native_007dcc1f:
        MOV EDX,EAX
    native_007dcc21:
        FLD dword ptr [ESP + 0xd4]
    native_007dcc28:
        MOV EBX,dword ptr [ESP + 0xe5]
    native_007dcc2f:
        MOV ESI,dword ptr [ESP + 0xe9]
    native_007dcc36:
        FSTP dword ptr [ESP + 0x74]
    native_007dcc3a:
        CMP EDX,-0x1
    native_007dcc3d:
        MOV dword ptr [ESP + 0x84],ESI
    native_007dcc44:
        MOV ESI,dword ptr [ESP + 0xed]
    native_007dcc4b:
        JNZ native_007dcc57
    native_007dcc4d:
        JMP native_007dd407
    native_007dcc52:
        MOV EDX,0xffffffff
    native_007dcc57:
        CMP EDX,-0x1
    native_007dcc5a:
        JZ native_007dc635
    native_007dcc60:
        MOV dword ptr [ESP + 0x20],EDX
    native_007dcc64:
        JMP native_007dc635
    native_007dcc69:
        OR EDX,EAX
    native_007dcc6b:
        MOV EAX,dword ptr [ESP + 0x80]
    native_007dcc72:
        MOV dword ptr [ESI + EDI*0x4],EDX
    native_007dcc75:
        MOV EDX,dword ptr [EAX + 0x24]
    native_007dcc78:
        CMP ECX,EDX
    native_007dcc7a:
        JGE native_007dcc7e
    native_007dcc7c:
        MOV EDX,ECX
    native_007dcc7e:
        MOV ESI,dword ptr [EAX + 0x28]
    native_007dcc81:
        CMP ECX,ESI
    native_007dcc83:
        MOV dword ptr [EAX + 0x24],EDX
    native_007dcc86:
        JLE native_007dcc8a
    native_007dcc88:
        MOV ESI,ECX
    native_007dcc8a:
        MOV dword ptr [EAX + 0x28],ESI
    native_007dcc8d:
        MOVZX EDI,byte ptr [EBX + 0x3]
    native_007dcc91:
        TEST dword ptr [EAX + 0x10],EDI
    native_007dcc94:
        MOV dword ptr [ESP + 0x78],EDI
    native_007dcc98:
        JNZ native_007dcb89
    native_007dcc9e:
        MOV EDX,EDI
    native_007dcca0:
        MOV ECX,EAX
    native_007dcca2:
        TEST dword ptr [ECX + 0xc],EDX
    native_007dcca5:
        JZ native_007dcb89
    native_007dccab:
        MOV EDX,dword ptr [ESP + 0x84]
    native_007dccb2:
        LEA ECX,[EDX + EDX*0x1]
    native_007dccb5:
        ADD ECX,ECX
    native_007dccb7:
        LEA EDX,[ECX + ECX*0x1]
    native_007dccba:
        ADD EDX,EDX
    native_007dccbc:
        ADD EDX,EDX
    native_007dccbe:
        SUB EDX,ECX
    native_007dccc0:
        MOV ESI,EAX
    native_007dccc2:
        MOV EDI,dword ptr [ESI + 0x8c]
    native_007dccc8:
        FLD dword ptr [ESP + 0xb8]
    native_007dcccf:
        FST dword ptr [ESP + 0x74]
    native_007dccd3:
        FLD dword ptr [EDI + EDX*0x1 + 0xc]
    native_007dccd7:
        FSUBRP ST(1), ST(0)
    native_007dccd9:
        FLD dword ptr [ESP + 0xbc]
    native_007dcce0:
        FST dword ptr [ESP + 0x4c]
    native_007dcce4:
        FLD dword ptr [EDI + EDX*0x1 + 0x10]
    native_007dcce8:
        FSUBRP ST(1), ST(0)
    native_007dccea:
        FLD ST(0)
    native_007dccec:
        FLD dword ptr [ESP + 0xc0]
    native_007dccf3:
        FXCH ST(1)
    native_007dccf5:
        FMUL st(0), ST(0)
    native_007dccf7:
        FXCH ST(1)
    native_007dccf9:
        FST dword ptr [ESP + 0x68]
    native_007dccfd:
        FLD dword ptr [EDI + EDX*0x1 + 0x14]
    native_007dcd01:
        FSUBRP ST(1), ST(0)
    native_007dcd03:
        FLD ST(3)
    native_007dcd05:
        FMUL st(0), ST(0)
    native_007dcd07:
        FADDP ST(2), ST(0)
    native_007dcd09:
        FLD ST(0)
    native_007dcd0b:
        FMUL st(0), ST(0)
    native_007dcd0d:
        FADDP ST(2), ST(0)
    native_007dcd0f:
        FXCH ST(1)
    native_007dcd11:
        FSUB dword ptr [EDI + EDX*0x1 + 0x18]
    native_007dcd15:
        FLD dword ptr [groundFloat00925dac]
    native_007dcd1b:
        FCOM ST(1)
    native_007dcd1d:
        FNSTSW AX
    native_007dcd1f:
        SAHF
    native_007dcd20:
        JBE native_007dcd2e
    native_007dcd22:
        FSTP ST(1)
    native_007dcd24:
        FSTP ST(1)
    native_007dcd26:
        FSTP ST(1)
    native_007dcd28:
        FSTP ST(1)
    native_007dcd2a:
        FSTP ST(0)
    native_007dcd2c:
        JMP native_007dcd73
    native_007dcd2e:
        FLD dword ptr [ESP + 0xc4]
    native_007dcd35:
        FMULP ST(5), ST(0)
    native_007dcd37:
        FLD dword ptr [ESP + 0xc8]
    native_007dcd3e:
        FMULP ST(4), ST(0)
    native_007dcd40:
        FXCH ST(3)
    native_007dcd42:
        FADDP ST(4), ST(0)
    native_007dcd44:
        FLD dword ptr [ESP + 0xcc]
    native_007dcd4b:
        FMULP ST(2), ST(0)
    native_007dcd4d:
        FXCH ST(1)
    native_007dcd4f:
        FADDP ST(3), ST(0)
    native_007dcd51:
        FXCH ST(2)
    native_007dcd53:
        FCOM ST(1)
    native_007dcd55:
        FNSTSW AX
    native_007dcd57:
        SAHF
    native_007dcd58:
        JC native_007dcd69
    native_007dcd5a:
        FMUL st(0), ST(0)
    native_007dcd5c:
        FSUBRP ST(2), ST(0)
    native_007dcd5e:
        FCOMPP
    native_007dcd60:
        FNSTSW AX
    native_007dcd62:
        SAHF
    native_007dcd63:
        JBE native_007dcd73
    native_007dcd65:
        XOR EDX,EDX
    native_007dcd67:
        JMP native_007dcd78
    native_007dcd69:
        FSTP ST(2)
    native_007dcd6b:
        FSTP ST(1)
    native_007dcd6d:
        FSTP ST(0)
    native_007dcd6f:
        XOR EDX,EDX
    native_007dcd71:
        JMP native_007dcd78
    native_007dcd73:
        MOV EDX,0x1
    native_007dcd78:
        TEST EDX,EDX
    native_007dcd7a:
        JZ native_007dcb89
    native_007dcd80:
        MOV dword ptr [ESP + 0x98],EBX
    native_007dcd87:
        MOV ESI,dword ptr [ESP + 0x84]
    native_007dcd8e:
        LEA EDI,[ESI + ESI*0x1]
    native_007dcd91:
        ADD EDI,EDI
    native_007dcd93:
        LEA EBX,[EDI + EDI*0x1]
    native_007dcd96:
        ADD EBX,EDI
    native_007dcd98:
        MOV EAX,dword ptr [ESP + 0x80]
    native_007dcd9f:
        MOV ECX,dword ptr [EAX + 0x84]
    native_007dcda5:
        MOV ESI,dword ptr [ECX + EBX*0x1]
    native_007dcda8:
        MOV EDX,dword ptr [EAX + 0x7c]
    native_007dcdab:
        ADD ESI,ESI
    native_007dcdad:
        ADD ESI,ESI
    native_007dcdaf:
        LEA EAX,[ESI + ESI*0x1]
    native_007dcdb2:
        ADD EAX,ESI
    native_007dcdb4:
        MOV ESI,dword ptr [ECX + EBX*0x1 + 0x4]
    native_007dcdb8:
        ADD ESI,ESI
    native_007dcdba:
        ADD ESI,ESI
    native_007dcdbc:
        LEA EDI,[ESI + ESI*0x1]
    native_007dcdbf:
        ADD EDI,ESI
    native_007dcdc1:
        FLD dword ptr [EDX + EAX*0x1]
    native_007dcdc4:
        FST dword ptr [ESP + 0x58]
    native_007dcdc8:
        FLD dword ptr [EDX + EDI*0x1]
    native_007dcdcb:
        FSUB st(0), ST(1)
    native_007dcdcd:
        FSTP dword ptr [ESP + 0x64]
    native_007dcdd1:
        FLD dword ptr [EDX + EAX*0x1 + 0x4]
    native_007dcdd5:
        FST dword ptr [ESP + 0x54]
    native_007dcdd9:
        FLD dword ptr [EDX + EDI*0x1 + 0x4]
    native_007dcddd:
        FSUB st(0), ST(1)
    native_007dcddf:
        FSTP dword ptr [ESP + 0x48]
    native_007dcde3:
        FLD dword ptr [EDX + EAX*0x1 + 0x8]
    native_007dcde7:
        FST dword ptr [ESP + 0x44]
    native_007dcdeb:
        MOV EAX,dword ptr [ECX + EBX*0x1 + 0x8]
    native_007dcdef:
        ADD EAX,EAX
    native_007dcdf1:
        FLD dword ptr [EDX + EDI*0x1 + 0x8]
    native_007dcdf5:
        FSUB st(0), ST(1)
    native_007dcdf7:
        ADD EAX,EAX
    native_007dcdf9:
        FSTP dword ptr [ESP + 0x6c]
    native_007dcdfd:
        LEA ECX,[EAX + EAX*0x1]
    native_007dce00:
        ADD ECX,EAX
    native_007dce02:
        FLD dword ptr [EDX + ECX*0x1]
    native_007dce05:
        FSUBRP ST(3), ST(0)
    native_007dce07:
        MOV EAX,dword ptr [ESP + 0x78]
    native_007dce0b:
        FXCH ST(2)
    native_007dce0d:
        FSTP dword ptr [ESP + 0x60]
    native_007dce11:
        AND EAX,0x3
    native_007dce14:
        CMP EAX,0x3
    native_007dce17:
        FLD dword ptr [EDX + ECX*0x1 + 0x4]
    native_007dce1b:
        FSUBRP ST(1), ST(0)
    native_007dce1d:
        MOV EBX,dword ptr [ESP + 0x98]
    native_007dce24:
        FSTP dword ptr [ESP + 0x40]
    native_007dce28:
        FLD dword ptr [EDX + ECX*0x1 + 0x8]
    native_007dce2c:
        FSUBRP ST(1), ST(0)
    native_007dce2e:
        FSTP dword ptr [ESP + 0x70]
    native_007dce32:
        MOV dword ptr [ESP + 0x78],EAX
    native_007dce36:
        JZ native_007dd229
    native_007dce3c:
        MOV EDX,EAX
    native_007dce3e:
        CMP EDX,0x2
    native_007dce41:
        JZ native_007dd048
    native_007dce47:
        FLD dword ptr [ESP + 0xc8]
    native_007dce4e:
        FLD dword ptr [ESP + 0xcc]
    native_007dce55:
        FLD ST(0)
    native_007dce57:
        FCHS
    native_007dce59:
        FLD dword ptr [ESP + 0x40]
    native_007dce5d:
        FMUL ST(1), ST(0)
    native_007dce5f:
        FLD dword ptr [ESP + 0x70]
    native_007dce63:
        FLD ST(0)
    native_007dce65:
        FMUL st(0), ST(5)
    native_007dce67:
        FADDP ST(3), ST(0)
    native_007dce69:
        FXCH ST(4)
    native_007dce6b:
        FCHS
    native_007dce6d:
        FLD dword ptr [ESP + 0xc4]
    native_007dce74:
        FLD ST(0)
    native_007dce76:
        FCHS
    native_007dce78:
        FLD dword ptr [ESP + 0x60]
    native_007dce7c:
        FMUL ST(6), ST(0)
    native_007dce7e:
        FXCH ST(7)
    native_007dce80:
        FMULP ST(1), ST(0)
    native_007dce82:
        FADDP ST(5), ST(0)
    native_007dce84:
        FXCH ST(5)
    native_007dce86:
        FMULP ST(1), ST(0)
    native_007dce88:
        FXCH ST(1)
    native_007dce8a:
        FMULP ST(4), ST(0)
    native_007dce8c:
        FADDP ST(3), ST(0)
    native_007dce8e:
        FLD dword ptr [ESP + 0x64]
    native_007dce92:
        FMUL st(0), ST(1)
    native_007dce94:
        FLD dword ptr [ESP + 0x48]
    native_007dce98:
        FMUL st(0), ST(3)
    native_007dce9a:
        FADDP ST(1), ST(0)
    native_007dce9c:
        FLD dword ptr [ESP + 0x6c]
    native_007dcea0:
        FMUL st(0), ST(4)
    native_007dcea2:
        FADDP ST(1), ST(0)
    native_007dcea4:
        FST dword ptr [ESP + 0x50]
    native_007dcea8:
        FCOMP dword ptr [groundFloat00925db8]
    native_007dceae:
        FNSTSW AX
    native_007dceb0:
        SAHF
    native_007dceb1:
        JNC native_007dcec0
    native_007dceb3:
        FSTP ST(2)
    native_007dceb5:
        FSTP ST(0)
    native_007dceb7:
        FSTP ST(0)
    native_007dceb9:
        XOR EDX,EDX
    native_007dcebb:
        JMP native_007dd01b
    native_007dcec0:
        FLD dword ptr [ESP + 0x74]
    native_007dcec4:
        FSUB dword ptr [ESP + 0x58]
    native_007dcec8:
        FST dword ptr [ESP + 0x74]
    native_007dcecc:
        FMULP ST(1), ST(0)
    native_007dcece:
        FLD dword ptr [ESP + 0x4c]
    native_007dced2:
        FSUB dword ptr [ESP + 0x54]
    native_007dced6:
        FST dword ptr [ESP + 0x4c]
    native_007dceda:
        FMULP ST(2), ST(0)
    native_007dcedc:
        FADDP ST(1), ST(0)
    native_007dcede:
        FLD dword ptr [ESP + 0x68]
    native_007dcee2:
        FSUB dword ptr [ESP + 0x44]
    native_007dcee6:
        FMUL ST(2), ST(0)
    native_007dcee8:
        FXCH ST(2)
    native_007dceea:
        FADDP ST(1), ST(0)
    native_007dceec:
        FXCH ST(1)
    native_007dceee:
        FSTP dword ptr [ESP + 0x68]
    native_007dcef2:
        FST dword ptr [ESP + 0x3c]
    native_007dcef6:
        FSTP dword ptr [ESP]
    native_007dcef9:
        CALL groundSignBit
    native_007dcefe:
        TEST EAX,EAX
    native_007dcf00:
        JNZ native_007dcf0f
    native_007dcf02:
        FLD dword ptr [ESP + 0x3c]
    native_007dcf06:
        FCOMP dword ptr [ESP + 0x50]
    native_007dcf0a:
        FNSTSW AX
    native_007dcf0c:
        SAHF
    native_007dcf0d:
        JBE native_007dcf16
    native_007dcf0f:
        XOR EDX,EDX
    native_007dcf11:
        JMP native_007dd01b
    native_007dcf16:
        FLD dword ptr [ESP + 0x4c]
    native_007dcf1a:
        FLD ST(0)
    native_007dcf1c:
        FLD dword ptr [ESP + 0x6c]
    native_007dcf20:
        FMUL ST(1), ST(0)
    native_007dcf22:
        FCHS
    native_007dcf24:
        FLD dword ptr [ESP + 0x48]
    native_007dcf28:
        FLD ST(0)
    native_007dcf2a:
        FCHS
    native_007dcf2c:
        FLD dword ptr [ESP + 0x68]
    native_007dcf30:
        FMUL ST(1), ST(0)
    native_007dcf32:
        FXCH ST(1)
    native_007dcf34:
        FADDP ST(4), ST(0)
    native_007dcf36:
        FXCH ST(3)
    native_007dcf38:
        FST dword ptr [ESP + 0x58]
    native_007dcf3c:
        FLD dword ptr [ESP + 0x74]
    native_007dcf40:
        FMUL ST(3), ST(0)
    native_007dcf42:
        FMULP ST(2), ST(0)
    native_007dcf44:
        FLD dword ptr [ESP + 0x64]
    native_007dcf48:
        FMUL ST(4), ST(0)
    native_007dcf4a:
        FXCH ST(4)
    native_007dcf4c:
        FADDP ST(3), ST(0)
    native_007dcf4e:
        FXCH ST(2)
    native_007dcf50:
        FST dword ptr [ESP + 0x6c]
    native_007dcf54:
        FXCH ST(3)
    native_007dcf56:
        FCHS
    native_007dcf58:
        FMULP ST(4), ST(0)
    native_007dcf5a:
        FADDP ST(3), ST(0)
    native_007dcf5c:
        FXCH ST(2)
    native_007dcf5e:
        FST dword ptr [ESP + 0x74]
    native_007dcf62:
        FLD dword ptr [ESP + 0xc4]
    native_007dcf69:
        FMULP ST(3), ST(0)
    native_007dcf6b:
        FLD dword ptr [ESP + 0xc8]
    native_007dcf72:
        FMULP ST(2), ST(0)
    native_007dcf74:
        FXCH ST(1)
    native_007dcf76:
        FADDP ST(2), ST(0)
    native_007dcf78:
        FLD dword ptr [ESP + 0xcc]
    native_007dcf7f:
        FMULP ST(1), ST(0)
    native_007dcf81:
        FADDP ST(1), ST(0)
    native_007dcf83:
        FST dword ptr [ESP + 0x38]
    native_007dcf87:
        FSTP dword ptr [ESP]
    native_007dcf8a:
        CALL groundSignBit
    native_007dcf8f:
        TEST EAX,EAX
    native_007dcf91:
        JNZ native_007dcfa6
    native_007dcf93:
        FLD dword ptr [ESP + 0x3c]
    native_007dcf97:
        FADD dword ptr [ESP + 0x38]
    native_007dcf9b:
        FLD dword ptr [ESP + 0x50]
    native_007dcf9f:
        FCOMPP
    native_007dcfa1:
        FNSTSW AX
    native_007dcfa3:
        SAHF
    native_007dcfa4:
        JNC native_007dcfaa
    native_007dcfa6:
        XOR EDX,EDX
    native_007dcfa8:
        JMP native_007dd01b
    native_007dcfaa:
        FLD dword ptr [ESP + 0x60]
    native_007dcfae:
        FMUL dword ptr [ESP + 0x58]
    native_007dcfb2:
        FLD dword ptr [ESP + 0x40]
    native_007dcfb6:
        FMUL dword ptr [ESP + 0x6c]
    native_007dcfba:
        FADDP ST(1), ST(0)
    native_007dcfbc:
        FLD dword ptr [ESP + 0x70]
    native_007dcfc0:
        FMUL dword ptr [ESP + 0x74]
    native_007dcfc4:
        FADDP ST(1), ST(0)
    native_007dcfc6:
        FDIV dword ptr [ESP + 0x50]
    native_007dcfca:
        FST dword ptr [ESP + 0x60]
    native_007dcfce:
        FCOMP dword ptr [groundFloat00925dac]
    native_007dcfd4:
        FNSTSW AX
    native_007dcfd6:
        SAHF
    native_007dcfd7:
        JBE native_007dd019
    native_007dcfd9:
        FLD dword ptr [ESP + 0x60]
    native_007dcfdd:
        FCOMP dword ptr [ESP + 0xd4]
    native_007dcfe4:
        FNSTSW AX
    native_007dcfe6:
        SAHF
    native_007dcfe7:
        JC native_007dcfed
    native_007dcfe9:
        XOR EDX,EDX
    native_007dcfeb:
        JMP native_007dd01b
    native_007dcfed:
        FLD dword ptr [ESP + 0x3c]
    native_007dcff1:
        MOV EDX,0x1
    native_007dcff6:
        FLD dword ptr [ESP + 0x50]
    native_007dcffa:
        FDIV ST(1), ST(0)
    native_007dcffc:
        FXCH ST(1)
    native_007dcffe:
        FSTP dword ptr [ESP + 0x3c]
    native_007dd002:
        FLD dword ptr [ESP + 0x38]
    native_007dd006:
        FDIVRP ST(1), ST(0)
    native_007dd008:
        FSTP dword ptr [ESP + 0x38]
    native_007dd00c:
        FLD dword ptr [ESP + 0x60]
    native_007dd010:
        FSTP dword ptr [ESP + 0xd4]
    native_007dd017:
        JMP native_007dd01b
    native_007dd019:
        XOR EDX,EDX
    native_007dd01b:
        TEST EDX,EDX
    native_007dd01d:
        JZ native_007dcb89
    native_007dd023:
        FLD dword ptr [ESP + 0x3c]
    native_007dd027:
        MOV EDX,dword ptr [ESP + 0x80]
    native_007dd02e:
        MOV ECX,dword ptr [ESP + 0x84]
    native_007dd035:
        FSTP dword ptr [EDX + 0x4]
    native_007dd038:
        FLD dword ptr [ESP + 0x38]
    native_007dd03c:
        FSTP dword ptr [EDX + 0x8]
    native_007dd03f:
        MOV dword ptr [ESP + 0x5c],ECX
    native_007dd043:
        JMP native_007dcb89
    native_007dd048:
        FLD dword ptr [ESP + 0xc8]
    native_007dd04f:
        FLD dword ptr [ESP + 0xcc]
    native_007dd056:
        FLD ST(0)
    native_007dd058:
        FCHS
    native_007dd05a:
        FLD dword ptr [ESP + 0x48]
    native_007dd05e:
        FMUL ST(1), ST(0)
    native_007dd060:
        FLD dword ptr [ESP + 0x6c]
    native_007dd064:
        FLD ST(0)
    native_007dd066:
        FMUL st(0), ST(5)
    native_007dd068:
        FADDP ST(3), ST(0)
    native_007dd06a:
        FXCH ST(4)
    native_007dd06c:
        FCHS
    native_007dd06e:
        FLD dword ptr [ESP + 0xc4]
    native_007dd075:
        FLD ST(0)
    native_007dd077:
        FCHS
    native_007dd079:
        FLD dword ptr [ESP + 0x64]
    native_007dd07d:
        FMUL ST(6), ST(0)
    native_007dd07f:
        FXCH ST(7)
    native_007dd081:
        FMULP ST(1), ST(0)
    native_007dd083:
        FADDP ST(5), ST(0)
    native_007dd085:
        FXCH ST(5)
    native_007dd087:
        FMULP ST(1), ST(0)
    native_007dd089:
        FXCH ST(1)
    native_007dd08b:
        FMULP ST(4), ST(0)
    native_007dd08d:
        FADDP ST(3), ST(0)
    native_007dd08f:
        FLD dword ptr [ESP + 0x60]
    native_007dd093:
        FMUL st(0), ST(1)
    native_007dd095:
        FLD dword ptr [ESP + 0x40]
    native_007dd099:
        FMUL st(0), ST(3)
    native_007dd09b:
        FADDP ST(1), ST(0)
    native_007dd09d:
        FLD dword ptr [ESP + 0x70]
    native_007dd0a1:
        FMUL st(0), ST(4)
    native_007dd0a3:
        FADDP ST(1), ST(0)
    native_007dd0a5:
        FST dword ptr [ESP + 0x50]
    native_007dd0a9:
        FCOMP dword ptr [groundFloat00925db8]
    native_007dd0af:
        FNSTSW AX
    native_007dd0b1:
        SAHF
    native_007dd0b2:
        JNC native_007dd0c1
    native_007dd0b4:
        FSTP ST(2)
    native_007dd0b6:
        FSTP ST(0)
    native_007dd0b8:
        FSTP ST(0)
    native_007dd0ba:
        XOR EDX,EDX
    native_007dd0bc:
        JMP native_007dd21c
    native_007dd0c1:
        FLD dword ptr [ESP + 0x74]
    native_007dd0c5:
        FSUB dword ptr [ESP + 0x58]
    native_007dd0c9:
        FST dword ptr [ESP + 0x74]
    native_007dd0cd:
        FMULP ST(1), ST(0)
    native_007dd0cf:
        FLD dword ptr [ESP + 0x4c]
    native_007dd0d3:
        FSUB dword ptr [ESP + 0x54]
    native_007dd0d7:
        FST dword ptr [ESP + 0x4c]
    native_007dd0db:
        FMULP ST(2), ST(0)
    native_007dd0dd:
        FADDP ST(1), ST(0)
    native_007dd0df:
        FLD dword ptr [ESP + 0x68]
    native_007dd0e3:
        FSUB dword ptr [ESP + 0x44]
    native_007dd0e7:
        FMUL ST(2), ST(0)
    native_007dd0e9:
        FXCH ST(2)
    native_007dd0eb:
        FADDP ST(1), ST(0)
    native_007dd0ed:
        FXCH ST(1)
    native_007dd0ef:
        FSTP dword ptr [ESP + 0x68]
    native_007dd0f3:
        FST dword ptr [ESP + 0x38]
    native_007dd0f7:
        FSTP dword ptr [ESP]
    native_007dd0fa:
        CALL groundSignBit
    native_007dd0ff:
        TEST EAX,EAX
    native_007dd101:
        JNZ native_007dd110
    native_007dd103:
        FLD dword ptr [ESP + 0x38]
    native_007dd107:
        FCOMP dword ptr [ESP + 0x50]
    native_007dd10b:
        FNSTSW AX
    native_007dd10d:
        SAHF
    native_007dd10e:
        JBE native_007dd117
    native_007dd110:
        XOR EDX,EDX
    native_007dd112:
        JMP native_007dd21c
    native_007dd117:
        FLD dword ptr [ESP + 0x4c]
    native_007dd11b:
        FLD ST(0)
    native_007dd11d:
        FLD dword ptr [ESP + 0x70]
    native_007dd121:
        FMUL ST(1), ST(0)
    native_007dd123:
        FCHS
    native_007dd125:
        FLD dword ptr [ESP + 0x40]
    native_007dd129:
        FLD ST(0)
    native_007dd12b:
        FCHS
    native_007dd12d:
        FLD dword ptr [ESP + 0x68]
    native_007dd131:
        FMUL ST(1), ST(0)
    native_007dd133:
        FXCH ST(1)
    native_007dd135:
        FADDP ST(4), ST(0)
    native_007dd137:
        FXCH ST(3)
    native_007dd139:
        FST dword ptr [ESP + 0x44]
    native_007dd13d:
        FLD dword ptr [ESP + 0x74]
    native_007dd141:
        FMUL ST(3), ST(0)
    native_007dd143:
        FMULP ST(2), ST(0)
    native_007dd145:
        FLD dword ptr [ESP + 0x60]
    native_007dd149:
        FMUL ST(4), ST(0)
    native_007dd14b:
        FXCH ST(4)
    native_007dd14d:
        FADDP ST(3), ST(0)
    native_007dd14f:
        FXCH ST(2)
    native_007dd151:
        FST dword ptr [ESP + 0x70]
    native_007dd155:
        FXCH ST(3)
    native_007dd157:
        FCHS
    native_007dd159:
        FMULP ST(4), ST(0)
    native_007dd15b:
        FADDP ST(3), ST(0)
    native_007dd15d:
        FXCH ST(2)
    native_007dd15f:
        FST dword ptr [ESP + 0x74]
    native_007dd163:
        FLD dword ptr [ESP + 0xc4]
    native_007dd16a:
        FMULP ST(3), ST(0)
    native_007dd16c:
        FLD dword ptr [ESP + 0xc8]
    native_007dd173:
        FMULP ST(2), ST(0)
    native_007dd175:
        FXCH ST(1)
    native_007dd177:
        FADDP ST(2), ST(0)
    native_007dd179:
        FLD dword ptr [ESP + 0xcc]
    native_007dd180:
        FMULP ST(1), ST(0)
    native_007dd182:
        FADDP ST(1), ST(0)
    native_007dd184:
        FST dword ptr [ESP + 0x3c]
    native_007dd188:
        FSTP dword ptr [ESP]
    native_007dd18b:
        CALL groundSignBit
    native_007dd190:
        TEST EAX,EAX
    native_007dd192:
        JNZ native_007dd1a7
    native_007dd194:
        FLD dword ptr [ESP + 0x38]
    native_007dd198:
        FADD dword ptr [ESP + 0x3c]
    native_007dd19c:
        FLD dword ptr [ESP + 0x50]
    native_007dd1a0:
        FCOMPP
    native_007dd1a2:
        FNSTSW AX
    native_007dd1a4:
        SAHF
    native_007dd1a5:
        JNC native_007dd1ab
    native_007dd1a7:
        XOR EDX,EDX
    native_007dd1a9:
        JMP native_007dd21c
    native_007dd1ab:
        FLD dword ptr [ESP + 0x64]
    native_007dd1af:
        FMUL dword ptr [ESP + 0x44]
    native_007dd1b3:
        FLD dword ptr [ESP + 0x48]
    native_007dd1b7:
        FMUL dword ptr [ESP + 0x70]
    native_007dd1bb:
        FADDP ST(1), ST(0)
    native_007dd1bd:
        FLD dword ptr [ESP + 0x6c]
    native_007dd1c1:
        FMUL dword ptr [ESP + 0x74]
    native_007dd1c5:
        FADDP ST(1), ST(0)
    native_007dd1c7:
        FDIV dword ptr [ESP + 0x50]
    native_007dd1cb:
        FST dword ptr [ESP + 0x64]
    native_007dd1cf:
        FCOMP dword ptr [groundFloat00925dac]
    native_007dd1d5:
        FNSTSW AX
    native_007dd1d7:
        SAHF
    native_007dd1d8:
        JBE native_007dd21a
    native_007dd1da:
        FLD dword ptr [ESP + 0x64]
    native_007dd1de:
        FCOMP dword ptr [ESP + 0xd4]
    native_007dd1e5:
        FNSTSW AX
    native_007dd1e7:
        SAHF
    native_007dd1e8:
        JC native_007dd1ee
    native_007dd1ea:
        XOR EDX,EDX
    native_007dd1ec:
        JMP native_007dd21c
    native_007dd1ee:
        FLD dword ptr [ESP + 0x38]
    native_007dd1f2:
        MOV EDX,0x1
    native_007dd1f7:
        FLD dword ptr [ESP + 0x50]
    native_007dd1fb:
        FDIV ST(1), ST(0)
    native_007dd1fd:
        FXCH ST(1)
    native_007dd1ff:
        FSTP dword ptr [ESP + 0x38]
    native_007dd203:
        FLD dword ptr [ESP + 0x3c]
    native_007dd207:
        FDIVRP ST(1), ST(0)
    native_007dd209:
        FSTP dword ptr [ESP + 0x3c]
    native_007dd20d:
        FLD dword ptr [ESP + 0x64]
    native_007dd211:
        FSTP dword ptr [ESP + 0xd4]
    native_007dd218:
        JMP native_007dd21c
    native_007dd21a:
        XOR EDX,EDX
    native_007dd21c:
        TEST EDX,EDX
    native_007dd21e:
        JZ native_007dcb89
    native_007dd224:
        JMP native_007dd023
    native_007dd229:
        FLD dword ptr [ESP + 0xc8]
    native_007dd230:
        FLD dword ptr [ESP + 0xcc]
    native_007dd237:
        FLD ST(0)
    native_007dd239:
        FCHS
    native_007dd23b:
        FLD dword ptr [ESP + 0x40]
    native_007dd23f:
        FMUL ST(1), ST(0)
    native_007dd241:
        FLD dword ptr [ESP + 0x70]
    native_007dd245:
        FLD ST(0)
    native_007dd247:
        FMUL st(0), ST(5)
    native_007dd249:
        FADDP ST(3), ST(0)
    native_007dd24b:
        FXCH ST(4)
    native_007dd24d:
        FCHS
    native_007dd24f:
        FLD dword ptr [ESP + 0xc4]
    native_007dd256:
        FLD ST(0)
    native_007dd258:
        FCHS
    native_007dd25a:
        FLD dword ptr [ESP + 0x60]
    native_007dd25e:
        FMUL ST(6), ST(0)
    native_007dd260:
        FXCH ST(7)
    native_007dd262:
        FMULP ST(1), ST(0)
    native_007dd264:
        FADDP ST(5), ST(0)
    native_007dd266:
        FXCH ST(5)
    native_007dd268:
        FMULP ST(1), ST(0)
    native_007dd26a:
        FXCH ST(1)
    native_007dd26c:
        FMULP ST(4), ST(0)
    native_007dd26e:
        FADDP ST(3), ST(0)
    native_007dd270:
        FLD dword ptr [ESP + 0x64]
    native_007dd274:
        FMUL st(0), ST(1)
    native_007dd276:
        FLD dword ptr [ESP + 0x48]
    native_007dd27a:
        FMUL st(0), ST(3)
    native_007dd27c:
        FADDP ST(1), ST(0)
    native_007dd27e:
        FLD dword ptr [ESP + 0x6c]
    native_007dd282:
        FMUL st(0), ST(4)
    native_007dd284:
        FADDP ST(1), ST(0)
    native_007dd286:
        FST dword ptr [ESP + 0x50]
    native_007dd28a:
        FCOMP dword ptr [groundFloat00925dbc]
    native_007dd290:
        FNSTSW AX
    native_007dd292:
        SAHF
    native_007dd293:
        JBE native_007dd2b1
    native_007dd295:
        FLD dword ptr [ESP + 0x50]
    native_007dd299:
        FCOMP dword ptr [groundFloat00925db8]
    native_007dd29f:
        FNSTSW AX
    native_007dd2a1:
        SAHF
    native_007dd2a2:
        JNC native_007dd2b1
    native_007dd2a4:
        FSTP ST(2)
    native_007dd2a6:
        FSTP ST(0)
    native_007dd2a8:
        FSTP ST(0)
    native_007dd2aa:
        XOR EDX,EDX
    native_007dd2ac:
        JMP native_007dd3fa
    native_007dd2b1:
        FLD dword ptr [ESP + 0x74]
    native_007dd2b5:
        FSUB dword ptr [ESP + 0x58]
    native_007dd2b9:
        FST dword ptr [ESP + 0x74]
    native_007dd2bd:
        FMULP ST(1), ST(0)
    native_007dd2bf:
        FLD dword ptr [ESP + 0x4c]
    native_007dd2c3:
        FSUB dword ptr [ESP + 0x54]
    native_007dd2c7:
        FST dword ptr [ESP + 0x4c]
    native_007dd2cb:
        FMULP ST(2), ST(0)
    native_007dd2cd:
        FADDP ST(1), ST(0)
    native_007dd2cf:
        FLD dword ptr [ESP + 0x68]
    native_007dd2d3:
        FSUB dword ptr [ESP + 0x44]
    native_007dd2d7:
        FST dword ptr [ESP + 0x68]
    native_007dd2db:
        FMULP ST(2), ST(0)
    native_007dd2dd:
        FADDP ST(1), ST(0)
    native_007dd2df:
        FLD dword ptr [ESP + 0x50]
    native_007dd2e3:
        FDIVP ST(1), ST(0)
    native_007dd2e5:
        FST dword ptr [ESP + 0x3c]
    native_007dd2e9:
        FSTP dword ptr [ESP]
    native_007dd2ec:
        CALL groundSignBit
    native_007dd2f1:
        TEST EAX,EAX
    native_007dd2f3:
        JNZ native_007dd304
    native_007dd2f5:
        FLD dword ptr [ESP + 0x3c]
    native_007dd2f9:
        FCOMP dword ptr [groundFloat00925dc0]
    native_007dd2ff:
        FNSTSW AX
    native_007dd301:
        SAHF
    native_007dd302:
        JBE native_007dd30b
    native_007dd304:
        XOR EDX,EDX
    native_007dd306:
        JMP native_007dd3fa
    native_007dd30b:
        FLD dword ptr [ESP + 0x4c]
    native_007dd30f:
        FLD ST(0)
    native_007dd311:
        FLD dword ptr [ESP + 0x6c]
    native_007dd315:
        FMUL ST(1), ST(0)
    native_007dd317:
        FCHS
    native_007dd319:
        FLD dword ptr [ESP + 0x48]
    native_007dd31d:
        FLD ST(0)
    native_007dd31f:
        FCHS
    native_007dd321:
        FLD dword ptr [ESP + 0x68]
    native_007dd325:
        FMUL ST(1), ST(0)
    native_007dd327:
        FXCH ST(1)
    native_007dd329:
        FADDP ST(4), ST(0)
    native_007dd32b:
        FXCH ST(3)
    native_007dd32d:
        FST dword ptr [ESP + 0x44]
    native_007dd331:
        FLD dword ptr [ESP + 0x74]
    native_007dd335:
        FMUL ST(3), ST(0)
    native_007dd337:
        FMULP ST(2), ST(0)
    native_007dd339:
        FLD dword ptr [ESP + 0x64]
    native_007dd33d:
        FMUL ST(4), ST(0)
    native_007dd33f:
        FXCH ST(4)
    native_007dd341:
        FADDP ST(3), ST(0)
    native_007dd343:
        FXCH ST(2)
    native_007dd345:
        FST dword ptr [ESP + 0x6c]
    native_007dd349:
        FXCH ST(3)
    native_007dd34b:
        FCHS
    native_007dd34d:
        FMULP ST(4), ST(0)
    native_007dd34f:
        FADDP ST(3), ST(0)
    native_007dd351:
        FXCH ST(2)
    native_007dd353:
        FST dword ptr [ESP + 0x74]
    native_007dd357:
        FLD dword ptr [ESP + 0xc4]
    native_007dd35e:
        FMULP ST(3), ST(0)
    native_007dd360:
        FLD dword ptr [ESP + 0xc8]
    native_007dd367:
        FMULP ST(2), ST(0)
    native_007dd369:
        FXCH ST(1)
    native_007dd36b:
        FADDP ST(2), ST(0)
    native_007dd36d:
        FLD dword ptr [ESP + 0xcc]
    native_007dd374:
        FMULP ST(1), ST(0)
    native_007dd376:
        FADDP ST(1), ST(0)
    native_007dd378:
        FDIV dword ptr [ESP + 0x50]
    native_007dd37c:
        FST dword ptr [ESP + 0x38]
    native_007dd380:
        FSTP dword ptr [ESP]
    native_007dd383:
        CALL groundSignBit
    native_007dd388:
        TEST EAX,EAX
    native_007dd38a:
        JNZ native_007dd39f
    native_007dd38c:
        FLD dword ptr [ESP + 0x3c]
    native_007dd390:
        FADD dword ptr [ESP + 0x38]
    native_007dd394:
        FCOMP dword ptr [groundFloat00925dc0]
    native_007dd39a:
        FNSTSW AX
    native_007dd39c:
        SAHF
    native_007dd39d:
        JBE native_007dd3a3
    native_007dd39f:
        XOR EDX,EDX
    native_007dd3a1:
        JMP native_007dd3fa
    native_007dd3a3:
        FLD dword ptr [ESP + 0x60]
    native_007dd3a7:
        FMUL dword ptr [ESP + 0x44]
    native_007dd3ab:
        FLD dword ptr [ESP + 0x40]
    native_007dd3af:
        FMUL dword ptr [ESP + 0x6c]
    native_007dd3b3:
        FADDP ST(1), ST(0)
    native_007dd3b5:
        FLD dword ptr [ESP + 0x70]
    native_007dd3b9:
        FMUL dword ptr [ESP + 0x74]
    native_007dd3bd:
        FADDP ST(1), ST(0)
    native_007dd3bf:
        FDIV dword ptr [ESP + 0x50]
    native_007dd3c3:
        FST dword ptr [ESP + 0x60]
    native_007dd3c7:
        FCOMP dword ptr [groundFloat00925dac]
    native_007dd3cd:
        FNSTSW AX
    native_007dd3cf:
        SAHF
    native_007dd3d0:
        JBE native_007dd3f8
    native_007dd3d2:
        FLD dword ptr [ESP + 0x60]
    native_007dd3d6:
        FCOMP dword ptr [ESP + 0xd4]
    native_007dd3dd:
        FNSTSW AX
    native_007dd3df:
        SAHF
    native_007dd3e0:
        JC native_007dd3e6
    native_007dd3e2:
        XOR EDX,EDX
    native_007dd3e4:
        JMP native_007dd3fa
    native_007dd3e6:
        FLD dword ptr [ESP + 0x60]
    native_007dd3ea:
        MOV EDX,0x1
    native_007dd3ef:
        FSTP dword ptr [ESP + 0xd4]
    native_007dd3f6:
        JMP native_007dd3fa
    native_007dd3f8:
        XOR EDX,EDX
    native_007dd3fa:
        TEST EDX,EDX
    native_007dd3fc:
        JZ native_007dcb89
    native_007dd402:
        JMP native_007dd023
    native_007dd407:
        MOV EDX,dword ptr [ESP + 0x7c]
    native_007dd40b:
        JMP native_007dcc57
    native_007dd410:
        LEA EDI,[EAX + -0x1]
    native_007dd413:
        JMP native_007dc635
    native_007dd418:
        MOV EDX,dword ptr [ESP + 0x5c]
    native_007dd41c:
        AND EDX,0x1
    native_007dd41f:
        ADD EDX,EDX
    native_007dd421:
        ADD EDX,EDX
    native_007dd423:
        MOV EAX,dword ptr [ESP + 0x78]
    native_007dd427:
        ADD EAX,EDX
    native_007dd429:
        MOV EDX,dword ptr [ESP + 0x7c]
    native_007dd42d:
        AND EDX,0x1
    native_007dd430:
        ADD EDX,EDX
    native_007dd432:
        ADD EDX,EDX
    native_007dd434:
        ADD EDX,EDX
    native_007dd436:
        ADD EAX,EDX
    native_007dd438:
        MOV EDX,dword ptr [ESP + 0x94]
    native_007dd43f:
        AND EDX,0x1
    native_007dd442:
        ADD EDX,EDX
    native_007dd444:
        ADD EDX,EDX
    native_007dd446:
        ADD EDX,EDX
    native_007dd448:
        ADD EDX,EDX
    native_007dd44a:
        LEA EAX,[EAX + EDX*0x1]
    native_007dd44d:
        JMP native_007dca65
    native_007dd452:
        MOV EDI,dword ptr [ESP + 0x88]
    native_007dd459:
        CMP EDI,dword ptr [EAX + ECX*0x1 + 0x24]
    native_007dd45d:
        JNZ native_007dc928
    native_007dd463:
        MOV EDI,dword ptr [ESP + 0x7c]
    native_007dd467:
        CMP EDI,dword ptr [EAX + ECX*0x1 + 0x28]
    native_007dd46b:
        JNZ native_007dc928
    native_007dd471:
        MOV EAX,dword ptr [ESP + 0x98]
    native_007dd478:
        MOV EDI,dword ptr [ESP + 0x24]
    native_007dd47c:
        MOV ESI,dword ptr [ESP + 0x9c]
    native_007dd483:
        MOV EBX,dword ptr [ESP + 0xa0]
    native_007dd48a:
        JMP native_007dc94e
    native_007dd48f:
        FLD dword ptr [EDI + 0x58]
    native_007dd492:
        FDIVP ST(6), ST(0)
    native_007dd494:
        FXCH ST(2)
    native_007dd496:
        FABS
    native_007dd498:
        FLD dword ptr [EDI + 0x5c]
    native_007dd49b:
        FDIVP ST(5), ST(0)
    native_007dd49d:
        FXCH ST(1)
    native_007dd49f:
        FABS
    native_007dd4a1:
        FLD dword ptr [EDI + 0x60]
    native_007dd4a4:
        FDIVP ST(4), ST(0)
    native_007dd4a6:
        FXCH ST(2)
    native_007dd4a8:
        FABS
    native_007dd4aa:
        FXCH ST(5)
    native_007dd4ac:
        FST qword ptr [ESP + 0xfd]
    native_007dd4b3:
        XOR ECX,ECX
    native_007dd4b5:
        FXCH ST(4)
    native_007dd4b7:
        FST qword ptr [ESP + 0x105]
    native_007dd4be:
        FXCH ST(3)
    native_007dd4c0:
        FST qword ptr [ESP + 0x10d]
    native_007dd4c7:
        FXCH ST(4)
    native_007dd4c9:
        FNSTCW word ptr [ESP + 0x8]
    native_007dd4cd:
        MOVZX EAX,word ptr [ESP + 0x8]
    native_007dd4d2:
        AND EAX,0xfffff3ff
    native_007dd4d7:
        OR EAX,0x400
    native_007dd4dc:
        MOV dword ptr [ESP + 0x10],EAX
    native_007dd4e0:
        FLDCW word ptr [ESP + 0x10]
    native_007dd4e4:
        FISTP dword ptr [ESP + 0x18]
    native_007dd4e8:
        FLDCW word ptr [ESP + 0x8]
    native_007dd4ec:
        MOV EDX,dword ptr [ESP + 0x18]
    native_007dd4f0:
        FXCH ST(2)
    native_007dd4f2:
        FNSTCW word ptr [ESP + 0x8]
    native_007dd4f6:
        MOVZX EAX,word ptr [ESP + 0x8]
    native_007dd4fb:
        AND EAX,0xfffff3ff
    native_007dd500:
        OR EAX,0x400
    native_007dd505:
        MOV dword ptr [ESP + 0x10],EAX
    native_007dd509:
        FLDCW word ptr [ESP + 0x10]
    native_007dd50d:
        FISTP dword ptr [ESP + 0x18]
    native_007dd511:
        FLDCW word ptr [ESP + 0x8]
    native_007dd515:
        MOV EBX,dword ptr [ESP + 0x18]
    native_007dd519:
        FXCH ST(2)
    native_007dd51b:
        FNSTCW word ptr [ESP + 0x8]
    native_007dd51f:
        MOVZX EAX,word ptr [ESP + 0x8]
    native_007dd524:
        AND EAX,0xfffff3ff
    native_007dd529:
        OR EAX,0x400
    native_007dd52e:
        MOV dword ptr [ESP + 0x10],EAX
    native_007dd532:
        FLDCW word ptr [ESP + 0x10]
    native_007dd536:
        FISTP dword ptr [ESP + 0x18]
    native_007dd53a:
        FLDCW word ptr [ESP + 0x8]
    native_007dd53e:
        MOV EAX,dword ptr [ESP + 0x18]
    native_007dd542:
        MOV dword ptr [ESP + 0xe5],EDX
    native_007dd549:
        XOR EDX,EDX
    native_007dd54b:
        MOV dword ptr [ESP + 0xe9],EBX
    native_007dd552:
        MOV dword ptr [ESP + 0xed],EAX
    native_007dd559:
        FSTP qword ptr [ESP + 0x145]
    native_007dd560:
        FSTP qword ptr [ESP + 0x14d]
    native_007dd567:
        FSTP qword ptr [ESP + 0x155]
    native_007dd56e:
        FLD dword ptr [groundFloat00925dac]
    native_007dd574:
        FCOM dword ptr [ESP + ECX*0x4 + 0xc4]
    native_007dd57b:
        FNSTSW AX
    native_007dd57d:
        SAHF
    native_007dd57e:
        JNC native_007dd5c6
    native_007dd580:
        MOV dword ptr [ESP + EDX*0x1 + 0xf1],0x1
    native_007dd58b:
        LEA EBX,[EDX + EDI*0x1 + 0x58]
    native_007dd58f:
        LEA ESI,[ECX + ECX*0x1]
    native_007dd592:
        ADD ESI,ESI
    native_007dd594:
        ADD ESI,ESI
    native_007dd596:
        FLD qword ptr [ESP + ESI*0x1 + 0xfd]
    native_007dd59d:
        FCHS
    native_007dd59f:
        FNSTCW word ptr [ESP + 0x8]
    native_007dd5a3:
        MOVZX EAX,word ptr [ESP + 0x8]
    native_007dd5a8:
        AND EAX,0xfffff3ff
    native_007dd5ad:
        OR EAX,0x400
    native_007dd5b2:
        MOV dword ptr [ESP + 0x10],EAX
    native_007dd5b6:
        FLDCW word ptr [ESP + 0x10]
    native_007dd5ba:
        FRNDINT
    native_007dd5bc:
        FLDCW word ptr [ESP + 0x8]
    native_007dd5c0:
        FCHS
    native_007dd5c2:
        FMUL dword ptr [EBX]
    native_007dd5c4:
        JMP native_007dd606
    native_007dd5c6:
        MOV dword ptr [ESP + EDX*0x1 + 0xf1],0xffffffff
    native_007dd5d1:
        LEA EBX,[EDX + EDI*0x1 + 0x58]
    native_007dd5d5:
        LEA ESI,[ECX + ECX*0x1]
    native_007dd5d8:
        ADD ESI,ESI
    native_007dd5da:
        ADD ESI,ESI
    native_007dd5dc:
        FLD qword ptr [ESP + ESI*0x1 + 0xfd]
    native_007dd5e3:
        FNSTCW word ptr [ESP + 0x8]
    native_007dd5e7:
        MOVZX EAX,word ptr [ESP + 0x8]
    native_007dd5ec:
        AND EAX,0xfffff3ff
    native_007dd5f1:
        OR EAX,0x400
    native_007dd5f6:
        MOV dword ptr [ESP + 0x10],EAX
    native_007dd5fa:
        FLDCW word ptr [ESP + 0x10]
    native_007dd5fe:
        FRNDINT
    native_007dd600:
        FLDCW word ptr [ESP + 0x8]
    native_007dd604:
        FMUL dword ptr [EBX]
    native_007dd606:
        FLD dword ptr [ESP + EDX*0x1 + 0xc4]
    native_007dd60d:
        FCOM ST(2)
    native_007dd60f:
        FNSTSW AX
    native_007dd611:
        SAHF
    native_007dd612:
        JZ native_007dd6d3
    native_007dd618:
        FLD qword ptr [groundFloat00925d68]
    native_007dd61e:
        FDIVRP ST(1), ST(0)
    native_007dd620:
        FXCH ST(1)
    native_007dd622:
        FSUB dword ptr [ESP + EDX*0x1 + 0xb8]
    native_007dd629:
        FMUL st(0), ST(1)
    native_007dd62b:
        FSTP qword ptr [ESP + ESI*0x1 + 0x115]
    native_007dd632:
        CMP dword ptr [ESP + EDX*0x1 + 0xf1],0x0
    native_007dd63a:
        JLE native_007dd6cc
    native_007dd640:
        FMUL dword ptr [EBX]
    native_007dd642:
        FSTP qword ptr [ESP + ESI*0x1 + 0x12d]
    native_007dd649:
        ADD EDX,0x4
    native_007dd64c:
        INC ECX
    native_007dd64d:
        CMP ECX,0x3
    native_007dd650:
        JL native_007dd574
    native_007dd656:
        FSTP ST(0)
    native_007dd658:
        MOV EAX,dword ptr [EDI + 0x64]
    native_007dd65b:
        DEC EAX
    native_007dd65c:
        MOV EDX,dword ptr [EDI + 0x68]
    native_007dd65f:
        DEC EDX
    native_007dd660:
        MOV EBX,dword ptr [EDI + 0x6c]
    native_007dd663:
        DEC EBX
    native_007dd664:
        MOV dword ptr [ESP + 0xd9],EAX
    native_007dd66b:
        CMP dword ptr [ESP + 0xf1],0x0
    native_007dd673:
        MOV dword ptr [ESP + 0xdd],EDX
    native_007dd67a:
        MOV dword ptr [ESP + 0xe1],EBX
    native_007dd681:
        JLE native_007dd68e
    native_007dd683:
        MOV EAX,dword ptr [EDI + 0x70]
    native_007dd686:
        INC EAX
    native_007dd687:
        MOV dword ptr [ESP + 0xd9],EAX
    native_007dd68e:
        CMP dword ptr [ESP + 0xf5],0x0
    native_007dd696:
        JLE native_007dd6a3
    native_007dd698:
        MOV EAX,dword ptr [EDI + 0x74]
    native_007dd69b:
        INC EAX
    native_007dd69c:
        MOV dword ptr [ESP + 0xdd],EAX
    native_007dd6a3:
        CMP dword ptr [ESP + 0xf9],0x0
    native_007dd6ab:
        JLE native_007dd6b8
    native_007dd6ad:
        MOV EAX,dword ptr [EDI + 0x78]
    native_007dd6b0:
        INC EAX
    native_007dd6b1:
        MOV dword ptr [ESP + 0xe1],EAX
    native_007dd6b8:
        MOV byte ptr [ESP + 0xd8],0x1
    native_007dd6c0:
        FLD dword ptr [ESP + 0xd4]
    native_007dd6c7:
        JMP native_007dc55e
    native_007dd6cc:
        FCHS
    native_007dd6ce:
        JMP native_007dd640
    native_007dd6d3:
        FSTP ST(1)
    native_007dd6d5:
        FSTP ST(0)
    native_007dd6d7:
        FLD qword ptr [groundFloat00925d60]
    native_007dd6dd:
        FSTP qword ptr [ESP + ESI*0x1 + 0x115]
    native_007dd6e4:
        JMP native_007dd649
    native_007dd6e9:
        MOV EAX,dword ptr [EBP + 0xc]
    native_007dd6ec:
        MOV EBX,dword ptr [EBP + 0x8]
    native_007dd6ef:
        MOV ESI,dword ptr [EBP + 0x8]
    native_007dd6f2:
        FLD dword ptr [EAX]
    native_007dd6f4:
        FMUL st(0), ST(2)
    native_007dd6f6:
        FADDP ST(1), ST(0)
    native_007dd6f8:
        FLD dword ptr [EAX + 0x4]
    native_007dd6fb:
        FMUL st(0), ST(2)
    native_007dd6fd:
        LEA EDX,[ESP + 0xa8]
    native_007dd704:
        FLD dword ptr [EAX + 0x8]
    native_007dd707:
        FMULP ST(3), ST(0)
    native_007dd709:
        LEA EAX,[ESP + 0xb4]
    native_007dd710:
        FADD dword ptr [EBX + 0x4]
    native_007dd713:
        FXCH ST(2)
    native_007dd715:
        FADD dword ptr [ESI + 0x8]
    native_007dd718:
        FXCH ST(1)
    native_007dd71a:
        FSTP dword ptr [ESP + 0xa8]
    native_007dd721:
        FXCH ST(1)
    native_007dd723:
        FSTP dword ptr [ESP + 0xac]
    native_007dd72a:
        FSTP dword ptr [ESP + 0xb0]
    native_007dd731:
        PUSH EAX
    native_007dd732:
        PUSH EDX
    native_007dd733:
        MOV EDX,dword ptr [EBP + 0x8]
    native_007dd736:
        CALL groundBoxIntersection
    native_007dd73b:
        MOVZX EAX,AL
    native_007dd73e:
        TEST EAX,EAX
    native_007dd740:
        JZ native_007dc2e8
    native_007dd746:
        MOV EAX,dword ptr [EBP + 0x10]
    native_007dd749:
        FLD dword ptr [EAX]
    native_007dd74b:
        FMUL dword ptr [groundFloat00925db0]
    native_007dd751:
        FMUL dword ptr [ESP + 0xb4]
    native_007dd758:
        FSTP dword ptr [ESP + 0xb4]
    native_007dd75f:
        JMP native_007dc376
    native_007dd764:
        FSTP ST(1)
    native_007dd766:
        FSTP qword ptr [ESP + 0x30]
    native_007dd76a:
        JMP native_007dc82e
    native_007dd76f:
        FSTP ST(0)
    native_007dd771:
        JMP native_007dc83e
