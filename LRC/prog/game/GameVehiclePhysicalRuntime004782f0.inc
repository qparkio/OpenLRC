//Complete original004782f0; recovery\native\output\garage_physical_lifecycle_tables\function_004782f0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004782f0:
    PUSH EDI
physicalRuntime_004782f1:
    PUSH ESI
physicalRuntime_004782f2:
    PUSH EBX
physicalRuntime_004782f3:
    SUB ESP,0x48
physicalRuntime_004782f6:
    MOV EDI,ECX
physicalRuntime_004782f8:
    MOV ECX,EDI
physicalRuntime_004782fa:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_004782ff:
    TEST EAX,EAX
physicalRuntime_00478301:
    JZ physicalRuntime_004786bf
physicalRuntime_00478307:
    MOV ECX,EDI
physicalRuntime_00478309:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_0047830e:
    MOV ESI,EAX
physicalRuntime_00478310:
    MOV ECX,ESI
physicalRuntime_00478312:
    CALL physicalRuntimeDependency00471aa0
physicalRuntime_00478317:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_0047831c:
    MOVZX EAX,AL
physicalRuntime_0047831f:
    TEST EAX,EAX
physicalRuntime_00478321:
    JZ physicalRuntime_00478339
physicalRuntime_00478323:
    LEA EBX,[ESI + 0x40]
physicalRuntime_00478326:
    MOV ECX,EDI
physicalRuntime_00478328:
    MOV EDX,dword ptr [EDI + 0x22c]
physicalRuntime_0047832e:
    PUSH EBX
physicalRuntime_0047832f:
    CALL physicalRuntimeDependency00509208
physicalRuntime_00478334:
    JMP physicalRuntime_00478544
physicalRuntime_00478339:
    LEA EBX,[ESI + 0x40]
physicalRuntime_0047833c:
    MOV ECX,ESI
physicalRuntime_0047833e:
    PUSH dword ptr [EDI + 0x1c4]
physicalRuntime_00478344:
    PUSH EBX
physicalRuntime_00478345:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_0047834a:
    FLD dword ptr [EBX]
physicalRuntime_0047834c:
    FMUL dword ptr [ESI + 0xa8]
physicalRuntime_00478352:
    FLD dword ptr [EBX + 0xc]
physicalRuntime_00478355:
    FMUL dword ptr [ESI + 0xac]
physicalRuntime_0047835b:
    FADDP ST(1), ST(0)
physicalRuntime_0047835d:
    FLD dword ptr [EBX + 0x18]
physicalRuntime_00478360:
    FMUL dword ptr [ESI + 0xb0]
physicalRuntime_00478366:
    FADDP ST(1), ST(0)
physicalRuntime_00478368:
    FSTP dword ptr [ESP]
physicalRuntime_0047836b:
    FLD dword ptr [EBX]
physicalRuntime_0047836d:
    FMUL dword ptr [ESI + 0xb4]
physicalRuntime_00478373:
    FLD dword ptr [EBX + 0xc]
physicalRuntime_00478376:
    FMUL dword ptr [ESI + 0xb8]
physicalRuntime_0047837c:
    FADDP ST(1), ST(0)
physicalRuntime_0047837e:
    FLD dword ptr [EBX + 0x18]
physicalRuntime_00478381:
    FMUL dword ptr [ESI + 0xbc]
physicalRuntime_00478387:
    FADDP ST(1), ST(0)
physicalRuntime_00478389:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_0047838d:
    FLD dword ptr [EBX]
physicalRuntime_0047838f:
    FMUL dword ptr [ESI + 0xc0]
physicalRuntime_00478395:
    FLD dword ptr [EBX + 0xc]
physicalRuntime_00478398:
    FMUL dword ptr [ESI + 0xc4]
physicalRuntime_0047839e:
    FADDP ST(1), ST(0)
physicalRuntime_004783a0:
    FLD dword ptr [EBX + 0x18]
physicalRuntime_004783a3:
    FMUL dword ptr [ESI + 0xc8]
physicalRuntime_004783a9:
    FADDP ST(1), ST(0)
physicalRuntime_004783ab:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_004783af:
    FLD dword ptr [EBX]
physicalRuntime_004783b1:
    FMUL dword ptr [ESI + 0xcc]
physicalRuntime_004783b7:
    FADD dword ptr [EBX + 0x24]
physicalRuntime_004783ba:
    FLD dword ptr [EBX + 0xc]
physicalRuntime_004783bd:
    FMUL dword ptr [ESI + 0xd0]
physicalRuntime_004783c3:
    FADDP ST(1), ST(0)
physicalRuntime_004783c5:
    FLD dword ptr [EBX + 0x18]
physicalRuntime_004783c8:
    FMUL dword ptr [ESI + 0xd4]
physicalRuntime_004783ce:
    FADDP ST(1), ST(0)
physicalRuntime_004783d0:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_004783d4:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_004783d7:
    FMUL dword ptr [ESI + 0xa8]
physicalRuntime_004783dd:
    FLD dword ptr [EBX + 0x10]
physicalRuntime_004783e0:
    FMUL dword ptr [ESI + 0xac]
physicalRuntime_004783e6:
    FADDP ST(1), ST(0)
physicalRuntime_004783e8:
    FLD dword ptr [EBX + 0x1c]
physicalRuntime_004783eb:
    FMUL dword ptr [ESI + 0xb0]
physicalRuntime_004783f1:
    FADDP ST(1), ST(0)
physicalRuntime_004783f3:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004783f7:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_004783fa:
    FMUL dword ptr [ESI + 0xb4]
physicalRuntime_00478400:
    FLD dword ptr [EBX + 0x10]
physicalRuntime_00478403:
    FMUL dword ptr [ESI + 0xb8]
physicalRuntime_00478409:
    FADDP ST(1), ST(0)
physicalRuntime_0047840b:
    FLD dword ptr [EBX + 0x1c]
physicalRuntime_0047840e:
    FMUL dword ptr [ESI + 0xbc]
physicalRuntime_00478414:
    FADDP ST(1), ST(0)
physicalRuntime_00478416:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0047841a:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_0047841d:
    FMUL dword ptr [ESI + 0xc0]
physicalRuntime_00478423:
    FLD dword ptr [EBX + 0x10]
physicalRuntime_00478426:
    FMUL dword ptr [ESI + 0xc4]
physicalRuntime_0047842c:
    FADDP ST(1), ST(0)
physicalRuntime_0047842e:
    FLD dword ptr [EBX + 0x1c]
physicalRuntime_00478431:
    FMUL dword ptr [ESI + 0xc8]
physicalRuntime_00478437:
    FADDP ST(1), ST(0)
physicalRuntime_00478439:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_0047843d:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_00478440:
    FMUL dword ptr [ESI + 0xcc]
physicalRuntime_00478446:
    FADD dword ptr [EBX + 0x28]
physicalRuntime_00478449:
    FLD dword ptr [EBX + 0x10]
physicalRuntime_0047844c:
    FMUL dword ptr [ESI + 0xd0]
physicalRuntime_00478452:
    FADDP ST(1), ST(0)
physicalRuntime_00478454:
    FLD dword ptr [EBX + 0x1c]
physicalRuntime_00478457:
    FMUL dword ptr [ESI + 0xd4]
physicalRuntime_0047845d:
    FADDP ST(1), ST(0)
physicalRuntime_0047845f:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_00478463:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_00478466:
    FMUL dword ptr [ESI + 0xa8]
physicalRuntime_0047846c:
    FLD dword ptr [EBX + 0x14]
physicalRuntime_0047846f:
    FMUL dword ptr [ESI + 0xac]
physicalRuntime_00478475:
    FADDP ST(1), ST(0)
physicalRuntime_00478477:
    FLD dword ptr [EBX + 0x20]
physicalRuntime_0047847a:
    FMUL dword ptr [ESI + 0xb0]
physicalRuntime_00478480:
    FADDP ST(1), ST(0)
physicalRuntime_00478482:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_00478486:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_00478489:
    FMUL dword ptr [ESI + 0xb4]
physicalRuntime_0047848f:
    FLD dword ptr [EBX + 0x14]
physicalRuntime_00478492:
    FMUL dword ptr [ESI + 0xb8]
physicalRuntime_00478498:
    FADDP ST(1), ST(0)
physicalRuntime_0047849a:
    FLD dword ptr [EBX + 0x20]
physicalRuntime_0047849d:
    FMUL dword ptr [ESI + 0xbc]
physicalRuntime_004784a3:
    FADDP ST(1), ST(0)
physicalRuntime_004784a5:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004784a9:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_004784ac:
    FMUL dword ptr [ESI + 0xc0]
physicalRuntime_004784b2:
    FLD dword ptr [EBX + 0x14]
physicalRuntime_004784b5:
    FMUL dword ptr [ESI + 0xc4]
physicalRuntime_004784bb:
    FADDP ST(1), ST(0)
physicalRuntime_004784bd:
    FLD dword ptr [EBX + 0x20]
physicalRuntime_004784c0:
    FMUL dword ptr [ESI + 0xc8]
physicalRuntime_004784c6:
    FADDP ST(1), ST(0)
physicalRuntime_004784c8:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_004784cc:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_004784cf:
    FMUL dword ptr [ESI + 0xcc]
physicalRuntime_004784d5:
    FADD dword ptr [EBX + 0x2c]
physicalRuntime_004784d8:
    FLD dword ptr [EBX + 0x14]
physicalRuntime_004784db:
    FMUL dword ptr [ESI + 0xd0]
physicalRuntime_004784e1:
    FADDP ST(1), ST(0)
physicalRuntime_004784e3:
    FLD dword ptr [EBX + 0x20]
physicalRuntime_004784e6:
    FMUL dword ptr [ESI + 0xd4]
physicalRuntime_004784ec:
    FADDP ST(1), ST(0)
physicalRuntime_004784ee:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_004784f2:
    MOV EDX,dword ptr [ESP]
physicalRuntime_004784f5:
    MOV dword ptr [EBX],EDX
physicalRuntime_004784f7:
    MOV EDX,dword ptr [ESP + 0x4]
physicalRuntime_004784fb:
    MOV dword ptr [EBX + 0x4],EDX
physicalRuntime_004784fe:
    MOV EDX,dword ptr [ESP + 0x8]
physicalRuntime_00478502:
    MOV dword ptr [EBX + 0x8],EDX
physicalRuntime_00478505:
    MOV EDX,dword ptr [ESP + 0xc]
physicalRuntime_00478509:
    MOV dword ptr [EBX + 0xc],EDX
physicalRuntime_0047850c:
    MOV EDX,dword ptr [ESP + 0x10]
physicalRuntime_00478510:
    MOV dword ptr [EBX + 0x10],EDX
physicalRuntime_00478513:
    MOV EDX,dword ptr [ESP + 0x14]
physicalRuntime_00478517:
    MOV dword ptr [EBX + 0x14],EDX
physicalRuntime_0047851a:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_0047851e:
    MOV dword ptr [EBX + 0x18],EDX
physicalRuntime_00478521:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_00478525:
    MOV dword ptr [EBX + 0x1c],EDX
physicalRuntime_00478528:
    MOV EDX,dword ptr [ESP + 0x20]
physicalRuntime_0047852c:
    MOV dword ptr [EBX + 0x20],EDX
physicalRuntime_0047852f:
    MOV EDX,dword ptr [ESP + 0x24]
physicalRuntime_00478533:
    MOV dword ptr [EBX + 0x24],EDX
physicalRuntime_00478536:
    MOV EDX,dword ptr [ESP + 0x28]
physicalRuntime_0047853a:
    MOV dword ptr [EBX + 0x28],EDX
physicalRuntime_0047853d:
    MOV EDX,dword ptr [ESP + 0x2c]
physicalRuntime_00478541:
    MOV dword ptr [EBX + 0x2c],EDX
physicalRuntime_00478544:
    MOV EDX,0x1
physicalRuntime_00478549:
    MOV ECX,ESI
physicalRuntime_0047854b:
    MOV byte ptr [EDI + 0x90],DL
physicalRuntime_00478551:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00478553:
    MOV dword ptr [EDI + 0x60],EAX
physicalRuntime_00478556:
    MOV EAX,dword ptr [EBX + 0x4]
physicalRuntime_00478559:
    MOV dword ptr [EDI + 0x64],EAX
physicalRuntime_0047855c:
    MOV EAX,dword ptr [EBX + 0x8]
physicalRuntime_0047855f:
    MOV dword ptr [EDI + 0x68],EAX
physicalRuntime_00478562:
    MOV EAX,dword ptr [EBX + 0xc]
physicalRuntime_00478565:
    MOV dword ptr [EDI + 0x6c],EAX
physicalRuntime_00478568:
    MOV EAX,dword ptr [EBX + 0x10]
physicalRuntime_0047856b:
    MOV dword ptr [EDI + 0x70],EAX
physicalRuntime_0047856e:
    MOV EAX,dword ptr [EBX + 0x14]
physicalRuntime_00478571:
    MOV dword ptr [EDI + 0x74],EAX
physicalRuntime_00478574:
    MOV EAX,dword ptr [EBX + 0x18]
physicalRuntime_00478577:
    MOV dword ptr [EDI + 0x78],EAX
physicalRuntime_0047857a:
    MOV EAX,dword ptr [EBX + 0x1c]
physicalRuntime_0047857d:
    MOV dword ptr [EDI + 0x7c],EAX
physicalRuntime_00478580:
    MOV EAX,dword ptr [EBX + 0x20]
physicalRuntime_00478583:
    MOV dword ptr [EDI + 0x80],EAX
physicalRuntime_00478589:
    MOV EAX,dword ptr [EBX + 0x24]
physicalRuntime_0047858c:
    MOV dword ptr [EDI + 0x84],EAX
physicalRuntime_00478592:
    MOV EAX,dword ptr [EBX + 0x28]
physicalRuntime_00478595:
    MOV dword ptr [EDI + 0x88],EAX
physicalRuntime_0047859b:
    MOV EAX,dword ptr [EBX + 0x2c]
physicalRuntime_0047859e:
    MOV dword ptr [EDI + 0x8c],EAX
physicalRuntime_004785a4:
    FLD dword ptr [EBX]
physicalRuntime_004785a6:
    FMUL dword ptr [EDI + 0x198]
physicalRuntime_004785ac:
    FADD dword ptr [EBX + 0x24]
physicalRuntime_004785af:
    FLD dword ptr [EBX + 0xc]
physicalRuntime_004785b2:
    FMUL dword ptr [EDI + 0x19c]
physicalRuntime_004785b8:
    FADDP ST(1), ST(0)
physicalRuntime_004785ba:
    FLD dword ptr [EBX + 0x18]
physicalRuntime_004785bd:
    FMUL dword ptr [EDI + 0x1a0]
physicalRuntime_004785c3:
    FADDP ST(1), ST(0)
physicalRuntime_004785c5:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_004785c9:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_004785cc:
    FMUL dword ptr [EDI + 0x198]
physicalRuntime_004785d2:
    FADD dword ptr [EBX + 0x28]
physicalRuntime_004785d5:
    FLD dword ptr [EBX + 0x10]
physicalRuntime_004785d8:
    FMUL dword ptr [EDI + 0x19c]
physicalRuntime_004785de:
    FADDP ST(1), ST(0)
physicalRuntime_004785e0:
    FLD dword ptr [EBX + 0x1c]
physicalRuntime_004785e3:
    FMUL dword ptr [EDI + 0x1a0]
physicalRuntime_004785e9:
    FADDP ST(1), ST(0)
physicalRuntime_004785eb:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_004785ef:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_004785f2:
    FMUL dword ptr [EDI + 0x198]
physicalRuntime_004785f8:
    FADD dword ptr [EBX + 0x2c]
physicalRuntime_004785fb:
    FLD dword ptr [EBX + 0x14]
physicalRuntime_004785fe:
    FMUL dword ptr [EDI + 0x19c]
physicalRuntime_00478604:
    FADDP ST(1), ST(0)
physicalRuntime_00478606:
    FLD dword ptr [EBX + 0x20]
physicalRuntime_00478609:
    FMUL dword ptr [EDI + 0x1a0]
physicalRuntime_0047860f:
    FADDP ST(1), ST(0)
physicalRuntime_00478611:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00478615:
    MOV EAX,dword ptr [ESP + 0x3c]
physicalRuntime_00478619:
    MOV dword ptr [EDI + 0x180],EAX
physicalRuntime_0047861f:
    MOV EAX,dword ptr [ESP + 0x40]
physicalRuntime_00478623:
    MOV dword ptr [EDI + 0x184],EAX
physicalRuntime_00478629:
    MOV EAX,dword ptr [ESP + 0x44]
physicalRuntime_0047862d:
    MOV dword ptr [EDI + 0x188],EAX
physicalRuntime_00478633:
    FLD dword ptr [EBX]
physicalRuntime_00478635:
    FMUL dword ptr [EDI + 0x1a4]
physicalRuntime_0047863b:
    FLD dword ptr [EBX + 0xc]
physicalRuntime_0047863e:
    FMUL dword ptr [EDI + 0x1a8]
physicalRuntime_00478644:
    FADDP ST(1), ST(0)
physicalRuntime_00478646:
    FLD dword ptr [EBX + 0x18]
physicalRuntime_00478649:
    FMUL dword ptr [EDI + 0x1ac]
physicalRuntime_0047864f:
    FADDP ST(1), ST(0)
physicalRuntime_00478651:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_00478655:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_00478658:
    FMUL dword ptr [EDI + 0x1a4]
physicalRuntime_0047865e:
    FLD dword ptr [EBX + 0x10]
physicalRuntime_00478661:
    FMUL dword ptr [EDI + 0x1a8]
physicalRuntime_00478667:
    FADDP ST(1), ST(0)
physicalRuntime_00478669:
    FLD dword ptr [EBX + 0x1c]
physicalRuntime_0047866c:
    FMUL dword ptr [EDI + 0x1ac]
physicalRuntime_00478672:
    FADDP ST(1), ST(0)
physicalRuntime_00478674:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_00478678:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_0047867b:
    FMUL dword ptr [EDI + 0x1a4]
physicalRuntime_00478681:
    FLD dword ptr [EBX + 0x14]
physicalRuntime_00478684:
    FMUL dword ptr [EDI + 0x1a8]
physicalRuntime_0047868a:
    FADDP ST(1), ST(0)
physicalRuntime_0047868c:
    FLD dword ptr [EBX + 0x20]
physicalRuntime_0047868f:
    FMUL dword ptr [EDI + 0x1ac]
physicalRuntime_00478695:
    FADDP ST(1), ST(0)
physicalRuntime_00478697:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_0047869b:
    MOV EBX,dword ptr [ESP + 0x30]
physicalRuntime_0047869f:
    MOV dword ptr [EDI + 0x18c],EBX
physicalRuntime_004786a5:
    MOV EBX,dword ptr [ESP + 0x34]
physicalRuntime_004786a9:
    MOV dword ptr [EDI + 0x190],EBX
physicalRuntime_004786af:
    MOV EBX,dword ptr [ESP + 0x38]
physicalRuntime_004786b3:
    MOV dword ptr [EDI + 0x194],EBX
physicalRuntime_004786b9:
    PUSH EDX
physicalRuntime_004786ba:
    CALL physicalRuntimeDependency0046f6b0
physicalRuntime_004786bf:
    MOV EAX,dword ptr [EDI + 0xd0]
physicalRuntime_004786c5:
    MOV EDX,dword ptr [EDI + 0xc0]
physicalRuntime_004786cb:
    MOV EBX,dword ptr [EDI + 0xc8]
physicalRuntime_004786d1:
    FLD dword ptr [EDI + 0xcc]
physicalRuntime_004786d7:
    FSUB dword ptr [EDX + EBX*0x4]
physicalRuntime_004786da:
    FADD dword ptr [EDI + 0xd0]
physicalRuntime_004786e0:
    FSTP dword ptr [EDI + 0xcc]
physicalRuntime_004786e6:
    MOV dword ptr [EDX + EBX*0x4],EAX
physicalRuntime_004786e9:
    MOV EAX,dword ptr [EDI + 0xc8]
physicalRuntime_004786ef:
    INC EAX
physicalRuntime_004786f0:
    CMP EAX,dword ptr [EDI + 0xc4]
physicalRuntime_004786f6:
    JL physicalRuntime_00478704
physicalRuntime_004786f8:
    MOV dword ptr [EDI + 0xc8],0x0
physicalRuntime_00478702:
    JMP physicalRuntime_0047870a
physicalRuntime_00478704:
    MOV dword ptr [EDI + 0xc8],EAX
physicalRuntime_0047870a:
    XOR ESI,ESI
physicalRuntime_0047870c:
    MOV EAX,dword ptr [EDI + 0xf0]
physicalRuntime_00478712:
    MOV EDX,dword ptr [EDI + 0xe0]
physicalRuntime_00478718:
    MOV dword ptr [EDI + 0xd0],ESI
physicalRuntime_0047871e:
    MOV EBX,dword ptr [EDI + 0xe8]
physicalRuntime_00478724:
    FLD dword ptr [EDI + 0xec]
physicalRuntime_0047872a:
    FSUB dword ptr [EDX + EBX*0x4]
physicalRuntime_0047872d:
    FADD dword ptr [EDI + 0xf0]
physicalRuntime_00478733:
    FSTP dword ptr [EDI + 0xec]
physicalRuntime_00478739:
    MOV dword ptr [EDX + EBX*0x4],EAX
physicalRuntime_0047873c:
    MOV EAX,dword ptr [EDI + 0xe8]
physicalRuntime_00478742:
    INC EAX
physicalRuntime_00478743:
    CMP EAX,dword ptr [EDI + 0xe4]
physicalRuntime_00478749:
    JL physicalRuntime_00478757
physicalRuntime_0047874b:
    MOV dword ptr [EDI + 0xe8],0x0
physicalRuntime_00478755:
    JMP physicalRuntime_0047875d
physicalRuntime_00478757:
    MOV dword ptr [EDI + 0xe8],EAX
physicalRuntime_0047875d:
    MOV dword ptr [EDI + 0xf0],ESI
physicalRuntime_00478763:
    ADD ESP,0x48
physicalRuntime_00478766:
    POP EBX
physicalRuntime_00478767:
    POP ESI
physicalRuntime_00478768:
    POP EDI
physicalRuntime_00478769:
    RET
