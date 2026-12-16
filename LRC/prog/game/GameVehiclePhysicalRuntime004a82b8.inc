//Complete original004a82b8; recovery\native\output\garage_physical_lifecycle_tables\function_004a82b8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a82b8:
    PUSH EDI
physicalRuntime_004a82b9:
    PUSH ESI
physicalRuntime_004a82ba:
    PUSH EBP
physicalRuntime_004a82bb:
    PUSH EBX
physicalRuntime_004a82bc:
    SUB ESP,0x144
physicalRuntime_004a82c2:
    MOV ESI,ECX
physicalRuntime_004a82c4:
    MOV EBP,dword ptr [ESP + 0x15c]
physicalRuntime_004a82cb:
    TEST dword ptr [ESI + 0x250],0x1000
physicalRuntime_004a82d5:
    JZ physicalRuntime_004a832e
physicalRuntime_004a82d7:
    TEST EBP,EBP
physicalRuntime_004a82d9:
    JL physicalRuntime_004a8b9a
physicalRuntime_004a82df:
    CMP EBP,dword ptr [ESI + 0x1f0]
physicalRuntime_004a82e5:
    JGE physicalRuntime_004a8b26
physicalRuntime_004a82eb:
    MOV EAX,dword ptr [ESI + 0x22c]
physicalRuntime_004a82f1:
    CMP EBP,EAX
physicalRuntime_004a82f3:
    JZ physicalRuntime_004a8b2c
physicalRuntime_004a82f9:
    MOV EDX,dword ptr [ESI + 0x1f4]
physicalRuntime_004a82ff:
    LEA EBX,[EBP + EBP*0x1]
physicalRuntime_004a8303:
    ADD EBX,EBX
physicalRuntime_004a8305:
    SUB EBX,EBP
physicalRuntime_004a8307:
    LEA EDI,[EBP + EBX*0x4]
physicalRuntime_004a830b:
    LEA EDI,[EBP + EDI*0x4]
physicalRuntime_004a830f:
    LEA EBX,[EDI + EDI*0x1]
physicalRuntime_004a8312:
    ADD EBX,EBX
physicalRuntime_004a8314:
    ADD EBX,EBX
physicalRuntime_004a8316:
    FLD dword ptr [physicalRuntimeConstant008fb120]
physicalRuntime_004a831c:
    FLD dword ptr [EDX + EDI*0x8 + 0x19c]
physicalRuntime_004a8323:
    FCOM ST(1)
physicalRuntime_004a8325:
    FNSTSW AX
physicalRuntime_004a8327:
    SAHF
physicalRuntime_004a8328:
    JA physicalRuntime_004a833d
physicalRuntime_004a832a:
    FSTP ST(0)
physicalRuntime_004a832c:
    FSTP ST(0)
physicalRuntime_004a832e:
    XOR EAX,EAX
physicalRuntime_004a8330:
    ADD ESP,0x144
physicalRuntime_004a8336:
    POP EBX
physicalRuntime_004a8337:
    POP EBP
physicalRuntime_004a8338:
    POP ESI
physicalRuntime_004a8339:
    POP EDI
physicalRuntime_004a833a:
    RET 0x8
physicalRuntime_004a833d:
    FLD dword ptr [ESP + 0x158]
physicalRuntime_004a8344:
    FSUBP ST(1), ST(0)
physicalRuntime_004a8346:
    FSTP dword ptr [EDX + EDI*0x8 + 0x19c]
physicalRuntime_004a834d:
    MOV EDX,dword ptr [ESI + 0x1f4]
physicalRuntime_004a8353:
    FCOMP dword ptr [EDX + EDI*0x8 + 0x19c]
physicalRuntime_004a835a:
    FNSTSW AX
physicalRuntime_004a835c:
    SAHF
physicalRuntime_004a835d:
    JNC physicalRuntime_004a836a
physicalRuntime_004a835f:
    MOV EAX,dword ptr [ESI + 0x22c]
physicalRuntime_004a8365:
    JMP physicalRuntime_004a8b2c
physicalRuntime_004a836a:
    FLD dword ptr [physicalRuntimeConstant008fb124]
physicalRuntime_004a8370:
    MOV ECX,ESI
physicalRuntime_004a8372:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004a8376:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_004a837b:
    MOV EDX,dword ptr [EAX + 0x40]
physicalRuntime_004a837e:
    FLD dword ptr [EAX + 0x40]
physicalRuntime_004a8381:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_004a8385:
    MOV dword ptr [ESP + 0x9c],EDX
physicalRuntime_004a838c:
    MOV EDX,dword ptr [EAX + 0x44]
physicalRuntime_004a838f:
    FLD dword ptr [EAX + 0x44]
physicalRuntime_004a8392:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_004a8396:
    MOV dword ptr [ESP + 0xa0],EDX
physicalRuntime_004a839d:
    MOV EDX,dword ptr [EAX + 0x48]
physicalRuntime_004a83a0:
    FLD dword ptr [EAX + 0x48]
physicalRuntime_004a83a3:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_004a83a7:
    MOV dword ptr [ESP + 0xa4],EDX
physicalRuntime_004a83ae:
    MOV EDX,dword ptr [EAX + 0x4c]
physicalRuntime_004a83b1:
    FLD dword ptr [EAX + 0x4c]
physicalRuntime_004a83b4:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004a83b8:
    MOV dword ptr [ESP + 0xa8],EDX
physicalRuntime_004a83bf:
    MOV EDX,dword ptr [EAX + 0x50]
physicalRuntime_004a83c2:
    FLD dword ptr [EAX + 0x50]
physicalRuntime_004a83c5:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004a83c9:
    MOV dword ptr [ESP + 0xac],EDX
physicalRuntime_004a83d0:
    MOV EDX,dword ptr [EAX + 0x54]
physicalRuntime_004a83d3:
    FLD dword ptr [EAX + 0x54]
physicalRuntime_004a83d6:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_004a83da:
    MOV dword ptr [ESP + 0xb0],EDX
physicalRuntime_004a83e1:
    MOV EDX,dword ptr [EAX + 0x58]
physicalRuntime_004a83e4:
    FLD dword ptr [EAX + 0x58]
physicalRuntime_004a83e7:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004a83eb:
    MOV dword ptr [ESP + 0xb4],EDX
physicalRuntime_004a83f2:
    MOV EDX,dword ptr [EAX + 0x5c]
physicalRuntime_004a83f5:
    FLD dword ptr [EAX + 0x5c]
physicalRuntime_004a83f8:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_004a83fc:
    MOV dword ptr [ESP + 0xb8],EDX
physicalRuntime_004a8403:
    MOV EDX,dword ptr [EAX + 0x60]
physicalRuntime_004a8406:
    FLD dword ptr [EAX + 0x60]
physicalRuntime_004a8409:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_004a840d:
    MOV dword ptr [ESP + 0xbc],EDX
physicalRuntime_004a8414:
    MOV EDX,dword ptr [ESI + 0x1f4]
physicalRuntime_004a841a:
    MOV EAX,dword ptr [EDX + EDI*0x8 + 0x40]
physicalRuntime_004a841e:
    FLD dword ptr [EDX + EDI*0x8 + 0x40]
physicalRuntime_004a8422:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_004a8426:
    MOV dword ptr [ESP + 0xf0],EAX
physicalRuntime_004a842d:
    MOV EAX,dword ptr [EDX + EDI*0x8 + 0x44]
physicalRuntime_004a8431:
    FLD dword ptr [EDX + EDI*0x8 + 0x44]
physicalRuntime_004a8435:
    FST dword ptr [ESP + 0x30]
physicalRuntime_004a8439:
    MOV dword ptr [ESP + 0xf4],EAX
physicalRuntime_004a8440:
    MOV EAX,dword ptr [EDX + EDI*0x8 + 0x48]
physicalRuntime_004a8444:
    FLD dword ptr [EDX + EDI*0x8 + 0x48]
physicalRuntime_004a8448:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_004a844c:
    MOV dword ptr [ESP + 0xf8],EAX
physicalRuntime_004a8453:
    MOV EAX,dword ptr [EDX + EDI*0x8 + 0x4c]
physicalRuntime_004a8457:
    FLD dword ptr [EDX + EDI*0x8 + 0x4c]
physicalRuntime_004a845b:
    FST dword ptr [ESP + 0x38]
physicalRuntime_004a845f:
    MOV dword ptr [ESP + 0xfc],EAX
physicalRuntime_004a8466:
    MOV EAX,dword ptr [EDX + EDI*0x8 + 0x50]
physicalRuntime_004a846a:
    FLD dword ptr [EDX + EDI*0x8 + 0x50]
physicalRuntime_004a846e:
    FMUL ST(3), ST(0)
physicalRuntime_004a8470:
    FST dword ptr [ESP + 0x3c]
physicalRuntime_004a8474:
    MOV dword ptr [ESP + 0x100],EAX
physicalRuntime_004a847b:
    MOV EAX,dword ptr [EDX + EDI*0x8 + 0x54]
physicalRuntime_004a847f:
    FLD dword ptr [EDX + EDI*0x8 + 0x54]
physicalRuntime_004a8483:
    FST dword ptr [ESP + 0x40]
physicalRuntime_004a8487:
    MOV dword ptr [ESP + 0x104],EAX
physicalRuntime_004a848e:
    MOV EAX,dword ptr [EDX + EDI*0x8 + 0x58]
physicalRuntime_004a8492:
    FLD dword ptr [EDX + EDI*0x8 + 0x58]
physicalRuntime_004a8496:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_004a849a:
    FLD ST(3)
physicalRuntime_004a849c:
    FMULP ST(1), ST(0)
physicalRuntime_004a849e:
    MOV dword ptr [ESP + 0x108],EAX
physicalRuntime_004a84a5:
    MOV EAX,dword ptr [EDX + EDI*0x8 + 0x5c]
physicalRuntime_004a84a9:
    FLD ST(2)
physicalRuntime_004a84ab:
    FLD dword ptr [EDX + EDI*0x8 + 0x5c]
physicalRuntime_004a84af:
    FMUL ST(1), ST(0)
physicalRuntime_004a84b1:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_004a84b5:
    MOV dword ptr [ESP + 0x10c],EAX
physicalRuntime_004a84bc:
    MOV EAX,dword ptr [EDX + EDI*0x8 + 0x60]
physicalRuntime_004a84c0:
    FLD dword ptr [EDX + EDI*0x8 + 0x60]
physicalRuntime_004a84c4:
    FST dword ptr [ESP + 0x4c]
physicalRuntime_004a84c8:
    FMUL st(0), ST(6)
physicalRuntime_004a84ca:
    MOV dword ptr [ESP + 0x110],EAX
physicalRuntime_004a84d1:
    MOV EAX,dword ptr [EDX + EDI*0x8 + 0x64]
physicalRuntime_004a84d5:
    MOV dword ptr [ESP + 0x114],EAX
physicalRuntime_004a84dc:
    MOV EAX,dword ptr [EDX + EDI*0x8 + 0x68]
physicalRuntime_004a84e0:
    MOV EDI,dword ptr [EDX + EDI*0x8 + 0x6c]
physicalRuntime_004a84e4:
    MOV dword ptr [ESP + 0x118],EAX
physicalRuntime_004a84eb:
    XOR EAX,EAX
physicalRuntime_004a84ed:
    MOV dword ptr [ESP + 0x11c],EDI
physicalRuntime_004a84f4:
    MOV dword ptr [ESP + 0xe4],EAX
physicalRuntime_004a84fb:
    MOV dword ptr [ESP + 0xe8],EAX
physicalRuntime_004a8502:
    MOV dword ptr [ESP + 0xec],EAX
physicalRuntime_004a8509:
    MOV dword ptr [ESP + 0xc0],0x0
physicalRuntime_004a8514:
    MOV dword ptr [ESP + 0xc4],0x0
physicalRuntime_004a851f:
    MOV dword ptr [ESP + 0xc8],0x0
physicalRuntime_004a852a:
    MOV dword ptr [ESP + 0xd8],EAX
physicalRuntime_004a8531:
    MOV dword ptr [ESP + 0xdc],EAX
physicalRuntime_004a8538:
    MOV dword ptr [ESP + 0xe0],EAX
physicalRuntime_004a853f:
    FXCH ST(6)
physicalRuntime_004a8541:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_004a8545:
    FXCH ST(1)
physicalRuntime_004a8547:
    FST dword ptr [ESP + 0x54]
physicalRuntime_004a854b:
    FXCH ST(1)
physicalRuntime_004a854d:
    FST dword ptr [ESP + 0x58]
physicalRuntime_004a8551:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_004a8555:
    FLD ST(0)
physicalRuntime_004a8557:
    FMULP ST(3), ST(0)
physicalRuntime_004a8559:
    FXCH ST(2)
physicalRuntime_004a855b:
    FADDP ST(6), ST(0)
physicalRuntime_004a855d:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004a8561:
    FLD ST(0)
physicalRuntime_004a8563:
    FMULP ST(2), ST(0)
physicalRuntime_004a8565:
    FXCH ST(1)
physicalRuntime_004a8567:
    FADDP ST(6), ST(0)
physicalRuntime_004a8569:
    FMUL st(0), ST(2)
physicalRuntime_004a856b:
    FMULP ST(1), ST(0)
physicalRuntime_004a856d:
    FSUBP ST(4), ST(0)
physicalRuntime_004a856f:
    FLD ST(2)
physicalRuntime_004a8571:
    FMULP ST(2), ST(0)
physicalRuntime_004a8573:
    FLD ST(0)
physicalRuntime_004a8575:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_004a8579:
    FMUL ST(3), ST(0)
physicalRuntime_004a857b:
    FXCH ST(3)
physicalRuntime_004a857d:
    FSUBP ST(5), ST(0)
physicalRuntime_004a857f:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_004a8583:
    FLD ST(0)
physicalRuntime_004a8585:
    FXCH ST(2)
physicalRuntime_004a8587:
    FMUL st(0), ST(4)
physicalRuntime_004a8589:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_004a858d:
    FMUL ST(3), ST(0)
physicalRuntime_004a858f:
    FXCH ST(6)
physicalRuntime_004a8591:
    FCHS
physicalRuntime_004a8593:
    FXCH ST(3)
physicalRuntime_004a8595:
    FMUL dword ptr [ESP + 0x2c]
physicalRuntime_004a8599:
    FSUBP ST(7), ST(0)
physicalRuntime_004a859b:
    FLD ST(5)
physicalRuntime_004a859d:
    FMUL st(0), ST(2)
physicalRuntime_004a859f:
    FSUBP ST(1), ST(0)
physicalRuntime_004a85a1:
    FDIV st(0), ST(6)
physicalRuntime_004a85a3:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_004a85a7:
    FXCH ST(1)
physicalRuntime_004a85a9:
    FMUL st(0), ST(3)
physicalRuntime_004a85ab:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004a85af:
    FMUL ST(5), ST(0)
physicalRuntime_004a85b1:
    FXCH ST(5)
physicalRuntime_004a85b3:
    FADDP ST(1), ST(0)
physicalRuntime_004a85b5:
    FDIV st(0), ST(5)
physicalRuntime_004a85b7:
    FXCH ST(2)
physicalRuntime_004a85b9:
    FMUL st(0), ST(4)
physicalRuntime_004a85bb:
    FXCH ST(2)
physicalRuntime_004a85bd:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_004a85c1:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004a85c5:
    FSUBRP ST(2), ST(0)
physicalRuntime_004a85c7:
    FXCH ST(1)
physicalRuntime_004a85c9:
    FDIV st(0), ST(4)
physicalRuntime_004a85cb:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_004a85cf:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_004a85d3:
    FLD ST(0)
physicalRuntime_004a85d5:
    FCHS
physicalRuntime_004a85d7:
    FMUL st(0), ST(3)
physicalRuntime_004a85d9:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_004a85dd:
    FLD ST(0)
physicalRuntime_004a85df:
    FMUL st(0), ST(4)
physicalRuntime_004a85e1:
    FADDP ST(2), ST(0)
physicalRuntime_004a85e3:
    FXCH ST(1)
physicalRuntime_004a85e5:
    FDIV st(0), ST(6)
physicalRuntime_004a85e7:
    FLD ST(1)
physicalRuntime_004a85e9:
    FXCH ST(1)
physicalRuntime_004a85eb:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_004a85ef:
    FMUL st(0), ST(5)
physicalRuntime_004a85f1:
    FXCH ST(2)
physicalRuntime_004a85f3:
    FMUL ST(5), ST(0)
physicalRuntime_004a85f5:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004a85f9:
    FMUL ST(5), ST(0)
physicalRuntime_004a85fb:
    FXCH ST(3)
physicalRuntime_004a85fd:
    FSUBP ST(5), ST(0)
physicalRuntime_004a85ff:
    FXCH ST(4)
physicalRuntime_004a8601:
    FDIV st(0), ST(6)
physicalRuntime_004a8603:
    FXCH ST(2)
physicalRuntime_004a8605:
    FCHS
physicalRuntime_004a8607:
    FMUL ST(3), ST(0)
physicalRuntime_004a8609:
    FXCH ST(5)
physicalRuntime_004a860b:
    FADDP ST(3), ST(0)
physicalRuntime_004a860d:
    FXCH ST(2)
physicalRuntime_004a860f:
    FDIV st(0), ST(5)
physicalRuntime_004a8611:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_004a8615:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_004a8619:
    FMUL st(0), ST(2)
physicalRuntime_004a861b:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004a861f:
    FSUBRP ST(1), ST(0)
physicalRuntime_004a8621:
    FDIV st(0), ST(5)
physicalRuntime_004a8623:
    FST dword ptr [ESP + 0x58]
physicalRuntime_004a8627:
    FXCH ST(4)
physicalRuntime_004a8629:
    FMUL dword ptr [ESP + 0x48]
physicalRuntime_004a862d:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004a8631:
    FMUL ST(3), ST(0)
physicalRuntime_004a8633:
    FXCH ST(3)
physicalRuntime_004a8635:
    FADDP ST(1), ST(0)
physicalRuntime_004a8637:
    FDIV st(0), ST(5)
physicalRuntime_004a8639:
    FXCH ST(2)
physicalRuntime_004a863b:
    FMULP ST(3), ST(0)
physicalRuntime_004a863d:
    FXCH ST(1)
physicalRuntime_004a863f:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_004a8643:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_004a8647:
    FSUBRP ST(3), ST(0)
physicalRuntime_004a8649:
    FXCH ST(4)
physicalRuntime_004a864b:
    FDIVP ST(2), ST(0)
physicalRuntime_004a864d:
    FXCH ST(1)
physicalRuntime_004a864f:
    FST dword ptr [ESP + 0x50]
physicalRuntime_004a8653:
    FLD dword ptr [ESP + 0xdc]
physicalRuntime_004a865a:
    FCHS
physicalRuntime_004a865c:
    FLD ST(0)
physicalRuntime_004a865e:
    FLD dword ptr [ESP + 0xe0]
physicalRuntime_004a8665:
    FCHS
physicalRuntime_004a8667:
    FLD ST(0)
physicalRuntime_004a8669:
    FMULP ST(6), ST(0)
physicalRuntime_004a866b:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_004a866f:
    FMUL ST(2), ST(0)
physicalRuntime_004a8671:
    FXCH ST(2)
physicalRuntime_004a8673:
    FADDP ST(6), ST(0)
physicalRuntime_004a8675:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_004a8679:
    FCHS
physicalRuntime_004a867b:
    FMUL dword ptr [ESP + 0xd8]
physicalRuntime_004a8682:
    FADDP ST(6), ST(0)
physicalRuntime_004a8684:
    FLD ST(0)
physicalRuntime_004a8686:
    FMULP ST(7), ST(0)
physicalRuntime_004a8688:
    FLD ST(2)
physicalRuntime_004a868a:
    FMUL st(0), ST(5)
physicalRuntime_004a868c:
    FADDP ST(7), ST(0)
physicalRuntime_004a868e:
    FMULP ST(3), ST(0)
physicalRuntime_004a8690:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_004a8694:
    FCHS
physicalRuntime_004a8696:
    FMUL dword ptr [ESP + 0xd8]
physicalRuntime_004a869d:
    FADDP ST(6), ST(0)
physicalRuntime_004a869f:
    FXCH ST(1)
physicalRuntime_004a86a1:
    FMUL dword ptr [ESP + 0x40]
physicalRuntime_004a86a5:
    FADDP ST(2), ST(0)
physicalRuntime_004a86a7:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004a86ab:
    FCHS
physicalRuntime_004a86ad:
    FMUL dword ptr [ESP + 0xd8]
physicalRuntime_004a86b4:
    FADDP ST(2), ST(0)
physicalRuntime_004a86b6:
    FXCH ST(1)
physicalRuntime_004a86b8:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_004a86bc:
    MOV dword ptr [ESP + 0x12c],EAX
physicalRuntime_004a86c3:
    MOV dword ptr [ESP + 0x130],0x3f800000
physicalRuntime_004a86ce:
    MOV dword ptr [ESP + 0x134],EAX
physicalRuntime_004a86d5:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004a86d9:
    FMUL dword ptr [ESP + 0x12c]
physicalRuntime_004a86e0:
    FADD dword ptr [ESP + 0xc0]
physicalRuntime_004a86e7:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a86eb:
    FMUL dword ptr [ESP + 0x130]
physicalRuntime_004a86f2:
    FADDP ST(1), ST(0)
physicalRuntime_004a86f4:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004a86f8:
    FMUL dword ptr [ESP + 0x134]
physicalRuntime_004a86ff:
    FADDP ST(1), ST(0)
physicalRuntime_004a8701:
    FST dword ptr [ESP + 0x120]
physicalRuntime_004a8708:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004a870c:
    FMUL dword ptr [ESP + 0x12c]
physicalRuntime_004a8713:
    FADD dword ptr [ESP + 0xc4]
physicalRuntime_004a871a:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004a871e:
    FMUL dword ptr [ESP + 0x130]
physicalRuntime_004a8725:
    FADDP ST(1), ST(0)
physicalRuntime_004a8727:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004a872b:
    FMUL dword ptr [ESP + 0x134]
physicalRuntime_004a8732:
    FADDP ST(1), ST(0)
physicalRuntime_004a8734:
    FMUL ST(2), ST(0)
physicalRuntime_004a8736:
    FMUL ST(3), ST(0)
physicalRuntime_004a8738:
    FST dword ptr [ESP + 0x124]
physicalRuntime_004a873f:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004a8743:
    FMUL dword ptr [ESP + 0x12c]
physicalRuntime_004a874a:
    FADD dword ptr [ESP + 0xc8]
physicalRuntime_004a8751:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004a8755:
    FMUL dword ptr [ESP + 0x130]
physicalRuntime_004a875c:
    FADDP ST(1), ST(0)
physicalRuntime_004a875e:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004a8762:
    FMUL dword ptr [ESP + 0x134]
physicalRuntime_004a8769:
    FADDP ST(1), ST(0)
physicalRuntime_004a876b:
    FST dword ptr [ESP + 0x128]
physicalRuntime_004a8772:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004a8776:
    FMUL st(0), ST(1)
physicalRuntime_004a8778:
    FADDP ST(6), ST(0)
physicalRuntime_004a877a:
    FXCH ST(3)
physicalRuntime_004a877c:
    FADDP ST(5), ST(0)
physicalRuntime_004a877e:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_004a8782:
    FMUL st(0), ST(2)
physicalRuntime_004a8784:
    FADDP ST(5), ST(0)
physicalRuntime_004a8786:
    FXCH ST(4)
physicalRuntime_004a8788:
    FSTP dword ptr [ESP + 0x138]
physicalRuntime_004a878f:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004a8793:
    FMUL st(0), ST(2)
physicalRuntime_004a8795:
    FADDP ST(5), ST(0)
physicalRuntime_004a8797:
    FXCH ST(2)
physicalRuntime_004a8799:
    FADDP ST(4), ST(0)
physicalRuntime_004a879b:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_004a879f:
    FMUL st(0), ST(2)
physicalRuntime_004a87a1:
    FADDP ST(4), ST(0)
physicalRuntime_004a87a3:
    FXCH ST(3)
physicalRuntime_004a87a5:
    FSTP dword ptr [ESP + 0x13c]
physicalRuntime_004a87ac:
    FXCH ST(2)
physicalRuntime_004a87ae:
    FMUL dword ptr [ESP + 0x50]
physicalRuntime_004a87b2:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_004a87b6:
    FADDP ST(1), ST(0)
physicalRuntime_004a87b8:
    FXCH ST(1)
physicalRuntime_004a87ba:
    FMUL dword ptr [ESP + 0x40]
physicalRuntime_004a87be:
    FADDP ST(1), ST(0)
physicalRuntime_004a87c0:
    FXCH ST(1)
physicalRuntime_004a87c2:
    FMUL dword ptr [ESP + 0x54]
physicalRuntime_004a87c6:
    FADDP ST(1), ST(0)
physicalRuntime_004a87c8:
    FSTP dword ptr [ESP + 0x140]
physicalRuntime_004a87cf:
    FLD dword ptr [ESI + 0x32c]
physicalRuntime_004a87d5:
    FCOM dword ptr [physicalRuntimeConstant008fb120]
physicalRuntime_004a87db:
    FNSTSW AX
physicalRuntime_004a87dd:
    SAHF
physicalRuntime_004a87de:
    JZ physicalRuntime_004a892f
physicalRuntime_004a87e4:
    XOR EAX,EAX
physicalRuntime_004a87e6:
    MOV dword ptr [ESP + 0x6c],EAX
physicalRuntime_004a87ea:
    MOV dword ptr [ESP + 0x70],EAX
physicalRuntime_004a87ee:
    MOV dword ptr [ESP + 0x74],EAX
physicalRuntime_004a87f2:
    MOV dword ptr [ESP + 0x78],EAX
physicalRuntime_004a87f6:
    MOV dword ptr [ESP + 0x7c],EAX
physicalRuntime_004a87fa:
    MOV dword ptr [ESP + 0x80],EAX
physicalRuntime_004a8801:
    MOV dword ptr [ESP + 0x84],EAX
physicalRuntime_004a8808:
    MOV dword ptr [ESP + 0x88],EAX
physicalRuntime_004a880f:
    MOV dword ptr [ESP + 0x8c],EAX
physicalRuntime_004a8816:
    MOV dword ptr [ESP + 0x90],EAX
physicalRuntime_004a881d:
    MOV dword ptr [ESP + 0x94],EAX
physicalRuntime_004a8824:
    MOV dword ptr [ESP + 0x98],EAX
physicalRuntime_004a882b:
    FLD dword ptr [physicalRuntimeConstant008fb128]
physicalRuntime_004a8831:
    MOV EDX,0x3f800000
physicalRuntime_004a8836:
    MOV dword ptr [ESP + 0x6c],EDX
physicalRuntime_004a883a:
    FXCH ST(1)
physicalRuntime_004a883c:
    FCOM dword ptr [physicalRuntimeConstant008fb120]
physicalRuntime_004a8842:
    FNSTSW AX
physicalRuntime_004a8844:
    SAHF
physicalRuntime_004a8845:
    JZ physicalRuntime_004a8b72
physicalRuntime_004a884b:
    FSINCOS
physicalRuntime_004a884d:
    LEA EAX,[ESP + 0x88]
physicalRuntime_004a8854:
    LEA EDX,[ESP + 0x80]
physicalRuntime_004a885b:
    FST dword ptr [ESP + 0x8c]
physicalRuntime_004a8862:
    FSTP dword ptr [ESP + 0x7c]
physicalRuntime_004a8866:
    FST dword ptr [EAX]
physicalRuntime_004a8868:
    FCHS
physicalRuntime_004a886a:
    FSTP dword ptr [EDX]
physicalRuntime_004a886c:
    FLD dword ptr [ESP + 0x138]
physicalRuntime_004a8873:
    FMULP ST(1), ST(0)
physicalRuntime_004a8875:
    FADD dword ptr [ESP + 0x90]
physicalRuntime_004a887c:
    FLD dword ptr [ESP + 0x78]
physicalRuntime_004a8880:
    FMUL dword ptr [ESP + 0x13c]
physicalRuntime_004a8887:
    FADDP ST(1), ST(0)
physicalRuntime_004a8889:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_004a8890:
    FMUL dword ptr [ESP + 0x140]
physicalRuntime_004a8897:
    FADDP ST(1), ST(0)
physicalRuntime_004a8899:
    FST dword ptr [ESP + 0xcc]
physicalRuntime_004a88a0:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_004a88a4:
    FMUL dword ptr [ESP + 0x138]
physicalRuntime_004a88ab:
    FADD dword ptr [ESP + 0x94]
physicalRuntime_004a88b2:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_004a88b6:
    FMUL dword ptr [ESP + 0x13c]
physicalRuntime_004a88bd:
    FADDP ST(1), ST(0)
physicalRuntime_004a88bf:
    FLD dword ptr [EAX]
physicalRuntime_004a88c1:
    FMUL dword ptr [ESP + 0x140]
physicalRuntime_004a88c8:
    FADDP ST(1), ST(0)
physicalRuntime_004a88ca:
    FSTP dword ptr [ESP + 0xd0]
physicalRuntime_004a88d1:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_004a88d5:
    FMUL dword ptr [ESP + 0x138]
physicalRuntime_004a88dc:
    FADD dword ptr [ESP + 0x98]
physicalRuntime_004a88e3:
    FLD dword ptr [EDX]
physicalRuntime_004a88e5:
    FMUL dword ptr [ESP + 0x13c]
physicalRuntime_004a88ec:
    FADDP ST(1), ST(0)
physicalRuntime_004a88ee:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_004a88f5:
    FMUL dword ptr [ESP + 0x140]
physicalRuntime_004a88fc:
    FADDP ST(1), ST(0)
physicalRuntime_004a88fe:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_004a8905:
    MOV EAX,dword ptr [ESP + 0xcc]
physicalRuntime_004a890c:
    MOV EDX,dword ptr [ESP + 0xd0]
physicalRuntime_004a8913:
    MOV EDI,dword ptr [ESP + 0xd4]
physicalRuntime_004a891a:
    MOV dword ptr [ESP + 0x138],EAX
physicalRuntime_004a8921:
    MOV dword ptr [ESP + 0x13c],EDX
physicalRuntime_004a8928:
    MOV dword ptr [ESP + 0x140],EDI
physicalRuntime_004a892f:
    FSTP ST(0)
physicalRuntime_004a8931:
    XOR EAX,EAX
physicalRuntime_004a8933:
    MOV EDX,dword ptr [ESI + 0x1f4]
physicalRuntime_004a8939:
    LEA EDX,[EDX + EBX*0x1 + 0x88]
physicalRuntime_004a8940:
    MOV EDI,dword ptr [EDX + 0x4]
physicalRuntime_004a8943:
    TEST EDI,EDI
physicalRuntime_004a8945:
    JLE physicalRuntime_004a89e9
physicalRuntime_004a894b:
    FLD dword ptr [ESP + 0x138]
physicalRuntime_004a8952:
    LEA ECX,[EAX + EAX*0x4]
physicalRuntime_004a8955:
    ADD ECX,ECX
physicalRuntime_004a8957:
    FLD dword ptr [ESP + 0x13c]
physicalRuntime_004a895e:
    ADD ECX,ECX
physicalRuntime_004a8960:
    SUB ECX,EAX
physicalRuntime_004a8962:
    FLD dword ptr [ESP + 0x140]
physicalRuntime_004a8969:
    ADD ECX,ECX
physicalRuntime_004a896b:
    ADD ECX,ECX
physicalRuntime_004a896d:
    ADD ECX,ECX
physicalRuntime_004a896f:
    ADD ECX,dword ptr [EDX + 0x8]
physicalRuntime_004a8972:
    MOV dword ptr [ESP],ESI
physicalRuntime_004a8975:
    MOV ESI,EAX
physicalRuntime_004a8977:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_004a897b:
    FLD dword ptr [ECX]
physicalRuntime_004a897d:
    FMUL st(0), ST(4)
physicalRuntime_004a897f:
    FLD ST(1)
physicalRuntime_004a8981:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_004a8984:
    FMUL st(0), ST(5)
physicalRuntime_004a8986:
    FADDP ST(2), ST(0)
physicalRuntime_004a8988:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_004a898b:
    FMUL st(0), ST(4)
physicalRuntime_004a898d:
    FADDP ST(2), ST(0)
physicalRuntime_004a898f:
    FLD dword ptr [ECX + 0x60]
physicalRuntime_004a8992:
    FADD ST(1), ST(0)
physicalRuntime_004a8994:
    FXCH ST(1)
physicalRuntime_004a8996:
    FCOMP ST(2)
physicalRuntime_004a8998:
    FNSTSW AX
physicalRuntime_004a899a:
    SAHF
physicalRuntime_004a899b:
    JBE physicalRuntime_004a89a5
physicalRuntime_004a899d:
    FSTP ST(2)
physicalRuntime_004a899f:
    FLD ST(0)
physicalRuntime_004a89a1:
    FSUB st(0), ST(2)
physicalRuntime_004a89a3:
    FXCH ST(2)
physicalRuntime_004a89a5:
    FSTP ST(1)
physicalRuntime_004a89a7:
    FLD dword ptr [ECX + 0xc]
physicalRuntime_004a89aa:
    FMUL st(0), ST(5)
physicalRuntime_004a89ac:
    FLD dword ptr [ECX + 0x10]
physicalRuntime_004a89af:
    FMUL st(0), ST(5)
physicalRuntime_004a89b1:
    FADDP ST(1), ST(0)
physicalRuntime_004a89b3:
    FLD dword ptr [ECX + 0x14]
physicalRuntime_004a89b6:
    FMUL st(0), ST(4)
physicalRuntime_004a89b8:
    FADDP ST(1), ST(0)
physicalRuntime_004a89ba:
    FLD ST(1)
physicalRuntime_004a89bc:
    FADD st(0), ST(3)
physicalRuntime_004a89be:
    FCOMP ST(1)
physicalRuntime_004a89c0:
    FNSTSW AX
physicalRuntime_004a89c2:
    SAHF
physicalRuntime_004a89c3:
    JBE physicalRuntime_004a89cd
physicalRuntime_004a89c5:
    FSTP ST(2)
physicalRuntime_004a89c7:
    FLD ST(1)
physicalRuntime_004a89c9:
    FSUB st(0), ST(1)
physicalRuntime_004a89cb:
    FXCH ST(2)
physicalRuntime_004a89cd:
    FSTP ST(1)
physicalRuntime_004a89cf:
    FSTP ST(0)
physicalRuntime_004a89d1:
    ADD ECX,0x98
physicalRuntime_004a89d7:
    INC ESI
physicalRuntime_004a89d8:
    CMP ESI,EDI
physicalRuntime_004a89da:
    JL physicalRuntime_004a897b
physicalRuntime_004a89dc:
    FSTP ST(1)
physicalRuntime_004a89de:
    FSTP ST(1)
physicalRuntime_004a89e0:
    FSTP ST(1)
physicalRuntime_004a89e2:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004a89e6:
    MOV ESI,dword ptr [ESP]
physicalRuntime_004a89e9:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_004a89ed:
    XOR ECX,ECX
physicalRuntime_004a89ef:
    TEST EDI,EDI
physicalRuntime_004a89f1:
    FADD dword ptr [ESI + 0x330]
physicalRuntime_004a89f7:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004a89fb:
    JLE physicalRuntime_004a8b92
physicalRuntime_004a8a01:
    LEA EDI,[ECX + ECX*0x4]
physicalRuntime_004a8a04:
    ADD EDI,EDI
physicalRuntime_004a8a06:
    ADD EDI,EDI
physicalRuntime_004a8a08:
    SUB EDI,ECX
physicalRuntime_004a8a0a:
    ADD EDI,EDI
physicalRuntime_004a8a0c:
    ADD EDI,EDI
physicalRuntime_004a8a0e:
    ADD EDI,EDI
physicalRuntime_004a8a10:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_004a8a14:
    MOV EDX,dword ptr [EDX + 0x8]
physicalRuntime_004a8a17:
    FLD dword ptr [EDI + EDX*0x1]
physicalRuntime_004a8a1a:
    FLD dword ptr [EDI + EDX*0x1 + 0x4]
physicalRuntime_004a8a1e:
    FLD ST(1)
physicalRuntime_004a8a20:
    FLD dword ptr [EDI + EDX*0x1 + 0x8]
physicalRuntime_004a8a24:
    FLD dword ptr [ESP + 0x138]
physicalRuntime_004a8a2b:
    FMUL ST(2), ST(0)
physicalRuntime_004a8a2d:
    FLD dword ptr [ESP + 0x13c]
physicalRuntime_004a8a34:
    FMUL ST(4), ST(0)
physicalRuntime_004a8a36:
    FXCH ST(4)
physicalRuntime_004a8a38:
    FADDP ST(3), ST(0)
physicalRuntime_004a8a3a:
    FLD dword ptr [ESP + 0x140]
physicalRuntime_004a8a41:
    FMUL ST(2), ST(0)
physicalRuntime_004a8a43:
    FXCH ST(2)
physicalRuntime_004a8a45:
    FADDP ST(3), ST(0)
physicalRuntime_004a8a47:
    FLD dword ptr [EDI + EDX*0x1 + 0x60]
physicalRuntime_004a8a4b:
    FADD st(0), ST(6)
physicalRuntime_004a8a4d:
    FCOM ST(3)
physicalRuntime_004a8a4f:
    FNSTSW AX
physicalRuntime_004a8a51:
    SAHF
physicalRuntime_004a8a52:
    JBE physicalRuntime_004a8a9a
physicalRuntime_004a8a54:
    FSUB st(0), ST(3)
physicalRuntime_004a8a56:
    FMUL ST(1), ST(0)
physicalRuntime_004a8a58:
    FMUL ST(4), ST(0)
physicalRuntime_004a8a5a:
    FMULP ST(2), ST(0)
physicalRuntime_004a8a5c:
    FADD st(0), ST(4)
physicalRuntime_004a8a5e:
    FSTP dword ptr [EDI + EDX*0x1]
physicalRuntime_004a8a61:
    FXCH ST(2)
physicalRuntime_004a8a63:
    FADD dword ptr [EDI + EDX*0x1 + 0x4]
physicalRuntime_004a8a67:
    FSTP dword ptr [EDI + EDX*0x1 + 0x4]
physicalRuntime_004a8a6b:
    FXCH ST(1)
physicalRuntime_004a8a6d:
    FADD dword ptr [EDI + EDX*0x1 + 0x8]
physicalRuntime_004a8a71:
    FSTP dword ptr [EDI + EDX*0x1 + 0x8]
physicalRuntime_004a8a75:
    FLD dword ptr [ESP + 0x138]
physicalRuntime_004a8a7c:
    FLD dword ptr [ESP + 0x13c]
physicalRuntime_004a8a83:
    FLD dword ptr [ESP + 0x140]
physicalRuntime_004a8a8a:
    FLD dword ptr [EDI + EDX*0x1 + 0x60]
physicalRuntime_004a8a8e:
    FADD st(0), ST(6)
physicalRuntime_004a8a90:
    FXCH ST(3)
physicalRuntime_004a8a92:
    FXCH ST(1)
physicalRuntime_004a8a94:
    FXCH ST(2)
physicalRuntime_004a8a96:
    FXCH ST(4)
physicalRuntime_004a8a98:
    FXCH ST(3)
physicalRuntime_004a8a9a:
    FSTP ST(5)
physicalRuntime_004a8a9c:
    FSTP ST(2)
physicalRuntime_004a8a9e:
    FLD dword ptr [EDI + EDX*0x1 + 0xc]
physicalRuntime_004a8aa2:
    FLD ST(2)
physicalRuntime_004a8aa4:
    FMUL st(0), ST(1)
physicalRuntime_004a8aa6:
    FLD ST(4)
physicalRuntime_004a8aa8:
    FMUL dword ptr [EDI + EDX*0x1 + 0x10]
physicalRuntime_004a8aac:
    FADDP ST(1), ST(0)
physicalRuntime_004a8aae:
    FLD ST(2)
physicalRuntime_004a8ab0:
    FMUL dword ptr [EDI + EDX*0x1 + 0x14]
physicalRuntime_004a8ab4:
    FADDP ST(1), ST(0)
physicalRuntime_004a8ab6:
    FCOM ST(5)
physicalRuntime_004a8ab8:
    FNSTSW AX
physicalRuntime_004a8aba:
    SAHF
physicalRuntime_004a8abb:
    JNC physicalRuntime_004a8af3
physicalRuntime_004a8abd:
    FSUB ST(5), ST(0)
physicalRuntime_004a8abf:
    FXCH ST(3)
physicalRuntime_004a8ac1:
    FMUL st(0), ST(5)
physicalRuntime_004a8ac3:
    FXCH ST(4)
physicalRuntime_004a8ac5:
    FMUL st(0), ST(5)
physicalRuntime_004a8ac7:
    FXCH ST(2)
physicalRuntime_004a8ac9:
    FMUL st(0), ST(5)
physicalRuntime_004a8acb:
    FXCH ST(1)
physicalRuntime_004a8acd:
    FADD ST(4), ST(0)
physicalRuntime_004a8acf:
    FXCH ST(4)
physicalRuntime_004a8ad1:
    FST dword ptr [EDI + EDX*0x1 + 0xc]
physicalRuntime_004a8ad5:
    FXCH ST(2)
physicalRuntime_004a8ad7:
    FADD dword ptr [EDI + EDX*0x1 + 0x10]
physicalRuntime_004a8adb:
    FST dword ptr [EDI + EDX*0x1 + 0x10]
physicalRuntime_004a8adf:
    FXCH ST(1)
physicalRuntime_004a8ae1:
    FADD dword ptr [EDI + EDX*0x1 + 0x14]
physicalRuntime_004a8ae5:
    FST dword ptr [EDI + EDX*0x1 + 0x14]
physicalRuntime_004a8ae9:
    FXCH ST(2)
physicalRuntime_004a8aeb:
    FXCH ST(3)
physicalRuntime_004a8aed:
    FXCH ST(1)
physicalRuntime_004a8aef:
    FXCH ST(4)
physicalRuntime_004a8af1:
    FXCH ST(1)
physicalRuntime_004a8af3:
    FSTP ST(1)
physicalRuntime_004a8af5:
    FSTP ST(0)
physicalRuntime_004a8af7:
    FSTP ST(0)
physicalRuntime_004a8af9:
    FSTP ST(1)
physicalRuntime_004a8afb:
    FSTP ST(0)
physicalRuntime_004a8afd:
    FSTP ST(0)
physicalRuntime_004a8aff:
    ADD EDI,0x98
physicalRuntime_004a8b05:
    INC ECX
physicalRuntime_004a8b06:
    MOV EAX,dword ptr [ESI + 0x1f4]
physicalRuntime_004a8b0c:
    LEA EDX,[EAX + EBX*0x1 + 0x88]
physicalRuntime_004a8b13:
    CMP ECX,dword ptr [EDX + 0x4]
physicalRuntime_004a8b16:
    JL physicalRuntime_004a8a14
physicalRuntime_004a8b1c:
    FSTP ST(0)
physicalRuntime_004a8b1e:
    MOV EAX,dword ptr [ESI + 0x22c]
physicalRuntime_004a8b24:
    JMP physicalRuntime_004a8b2c
physicalRuntime_004a8b26:
    MOV EAX,dword ptr [ESI + 0x22c]
physicalRuntime_004a8b2c:
    CMP EBP,EAX
physicalRuntime_004a8b2e:
    JNZ physicalRuntime_004a8b4b
physicalRuntime_004a8b30:
    MOV EAX,dword ptr [ESI]
physicalRuntime_004a8b32:
    MOV ECX,ESI
physicalRuntime_004a8b34:
    PUSH dword ptr [ESP + 0x158]
physicalRuntime_004a8b3b:
    CALL dword ptr [EAX + 0x68]
physicalRuntime_004a8b3e:
    ADD ESP,0x144
physicalRuntime_004a8b44:
    POP EBX
physicalRuntime_004a8b45:
    POP EBP
physicalRuntime_004a8b46:
    POP ESI
physicalRuntime_004a8b47:
    POP EDI
physicalRuntime_004a8b48:
    RET 0x8
physicalRuntime_004a8b4b:
    MOV EAX,dword ptr [ESI]
physicalRuntime_004a8b4d:
    PUSH EDI
physicalRuntime_004a8b4e:
    MOV ECX,ESI
physicalRuntime_004a8b50:
    FLD dword ptr [physicalRuntimeConstant008fb12c]
physicalRuntime_004a8b56:
    FLD dword ptr [ESP + 0x15c]
physicalRuntime_004a8b5d:
    FMULP ST(1), ST(0)
physicalRuntime_004a8b5f:
    FSTP dword ptr [ESP]
physicalRuntime_004a8b62:
    CALL dword ptr [EAX + 0x68]
physicalRuntime_004a8b65:
    ADD ESP,0x144
physicalRuntime_004a8b6b:
    POP EBX
physicalRuntime_004a8b6c:
    POP EBP
physicalRuntime_004a8b6d:
    POP ESI
physicalRuntime_004a8b6e:
    POP EDI
physicalRuntime_004a8b6f:
    RET 0x8
physicalRuntime_004a8b72:
    FSTP ST(0)
physicalRuntime_004a8b74:
    MOV dword ptr [ESP + 0x7c],EDX
physicalRuntime_004a8b78:
    LEA EAX,[ESP + 0x88]
physicalRuntime_004a8b7f:
    MOV dword ptr [ESP + 0x8c],EDX
physicalRuntime_004a8b86:
    LEA EDX,[ESP + 0x80]
physicalRuntime_004a8b8d:
    JMP physicalRuntime_004a886c
physicalRuntime_004a8b92:
    MOV EAX,dword ptr [ESI + 0x22c]
physicalRuntime_004a8b98:
    JMP physicalRuntime_004a8b2c
physicalRuntime_004a8b9a:
    MOV EAX,dword ptr [ESI + 0x22c]
physicalRuntime_004a8ba0:
    JMP physicalRuntime_004a8b2c
