//Complete original0048d318; recovery\native\output\garage_physical_lifecycle_tables\function_0048d318.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0048d318:
    PUSH EBP
physicalRuntime_0048d319:
    MOV EBP,ESP
physicalRuntime_0048d31b:
    PUSH -0x1
physicalRuntime_0048d31d:
    PUSH offset lrcPhysicalRuntimeHandler0048d318
physicalRuntime_0048d322:
    MOV EAX,FS:[0x0]
physicalRuntime_0048d328:
    PUSH EAX
physicalRuntime_0048d329:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_0048d330:
    SUB ESP,0xc8
physicalRuntime_0048d336:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_0048d339:
    MOV dword ptr [EBP + -0x28],EDI
physicalRuntime_0048d33c:
    MOV dword ptr [EBP + -0x24],ESI
physicalRuntime_0048d33f:
    MOV dword ptr [EBP + -0x20],EBX
physicalRuntime_0048d342:
    MOV dword ptr [EBP + -0x14],ECX
physicalRuntime_0048d345:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_0048d348:
    TEST EAX,EAX
physicalRuntime_0048d34a:
    JZ physicalRuntime_0048db2c
physicalRuntime_0048d350:
    PUSH 0x0
physicalRuntime_0048d352:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d355:
    PUSH offset physicalRuntimeText009c8010
physicalRuntime_0048d35a:
    CALL physicalRuntimeDependency007991b4
physicalRuntime_0048d35f:
    MOV ECX,EAX
physicalRuntime_0048d361:
    CALL physicalRuntimeDependency006b7c18
physicalRuntime_0048d366:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0048d369:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d36c:
    MOV dword ptr [EDX + 0x228],EAX
physicalRuntime_0048d372:
    PUSH 0x3c23d70a
physicalRuntime_0048d377:
    PUSH offset physicalRuntimeText009c801c
physicalRuntime_0048d37c:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d381:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d384:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d387:
    FSTP dword ptr [EAX + 0x21c]
physicalRuntime_0048d38d:
    PUSH 0x3ba3d70a
physicalRuntime_0048d392:
    PUSH offset physicalRuntimeText009c8024
physicalRuntime_0048d397:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d39c:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d39f:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d3a2:
    FST dword ptr [EAX + 0x26c]
physicalRuntime_0048d3a8:
    FSTP dword ptr [EAX + 0x10]
physicalRuntime_0048d3ab:
    PUSH 0x3b449ba6
physicalRuntime_0048d3b0:
    PUSH offset physicalRuntimeText009c8028
physicalRuntime_0048d3b5:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d3ba:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d3bd:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d3c0:
    FSTP dword ptr [EAX + 0x27c]
physicalRuntime_0048d3c6:
    PUSH 0x39d1b717
physicalRuntime_0048d3cb:
    PUSH offset physicalRuntimeText009c8030
physicalRuntime_0048d3d0:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d3d5:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d3d8:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d3db:
    FSTP dword ptr [EAX + 0x270]
physicalRuntime_0048d3e1:
    PUSH 0xbc75c28f
physicalRuntime_0048d3e6:
    PUSH offset physicalRuntimeText009c8034
physicalRuntime_0048d3eb:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d3f0:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d3f3:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d3f6:
    FST dword ptr [EAX + 0x274]
physicalRuntime_0048d3fc:
    FSTP dword ptr [EAX + 0xc]
physicalRuntime_0048d3ff:
    MOV dword ptr [EAX + 0x8],0x0
physicalRuntime_0048d406:
    PUSH 0xba83126f
physicalRuntime_0048d40b:
    PUSH offset physicalRuntimeText009c8038
physicalRuntime_0048d410:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d415:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d418:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d41b:
    FSTP dword ptr [EAX + 0x280]
physicalRuntime_0048d421:
    PUSH 0x3a378034
physicalRuntime_0048d426:
    PUSH offset physicalRuntimeText009c8040
physicalRuntime_0048d42b:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d430:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d433:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d436:
    FSTP dword ptr [EAX + 0x278]
physicalRuntime_0048d43c:
    PUSH 0x3f3ae148
physicalRuntime_0048d441:
    PUSH offset physicalRuntimeText009c8044
physicalRuntime_0048d446:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d44b:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d44e:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d451:
    FSTP dword ptr [EAX + 0x284]
physicalRuntime_0048d457:
    PUSH 0x40200000
physicalRuntime_0048d45c:
    PUSH offset physicalRuntimeText009c804c
physicalRuntime_0048d461:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d466:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0048d469:
    FST dword ptr [EDX + 0x288]
physicalRuntime_0048d46f:
    FCOMP dword ptr [EDX + 0x284]
physicalRuntime_0048d475:
    FNSTSW AX
physicalRuntime_0048d477:
    SAHF
physicalRuntime_0048d478:
    JZ physicalRuntime_0048db9a
physicalRuntime_0048d47e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930c54]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0048d483:
    CALL physicalRuntimeDependency006df378
physicalRuntime_0048d488:
    PUSH 0x3dcccccd
physicalRuntime_0048d48d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930c5c]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0048d492:
    PUSH offset physicalRuntimeText009c8070
physicalRuntime_0048d497:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d49c:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d49f:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d4a2:
    FSTP dword ptr [EAX + 0x14]
physicalRuntime_0048d4a5:
    PUSH 0x3c23d70a
physicalRuntime_0048d4aa:
    PUSH offset physicalRuntimeText009c8088
physicalRuntime_0048d4af:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d4b4:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d4b7:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d4ba:
    FSTP dword ptr [EAX + 0x138]
physicalRuntime_0048d4c0:
    PUSH 0x3f800000
physicalRuntime_0048d4c5:
    PUSH offset physicalRuntimeText009c8098
physicalRuntime_0048d4ca:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d4cf:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d4d2:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d4d5:
    FSTP dword ptr [EAX + 0x120]
physicalRuntime_0048d4db:
    PUSH 0x42c80000
physicalRuntime_0048d4e0:
    PUSH offset physicalRuntimeText009c80a0
physicalRuntime_0048d4e5:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d4ea:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a744]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_0048d4f0:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d4f3:
    ADD ESP,-0x8
physicalRuntime_0048d4f6:
    FST dword ptr [EAX + 0x124]
physicalRuntime_0048d4fc:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d4ff:
    MOV dword ptr [ESP],offset physicalRuntimeText009c80ac
physicalRuntime_0048d506:
    FMUL qword ptr [physicalRuntimeConstant008faa00]
physicalRuntime_0048d50c:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0048d510:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d515:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a744]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_0048d51b:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0048d51e:
    FMUL st(0), ST(0)
physicalRuntime_0048d520:
    FLD dword ptr [EDX + 0x124]
physicalRuntime_0048d526:
    FMUL st(0), ST(0)
physicalRuntime_0048d528:
    FST dword ptr [EDX + 0x124]
physicalRuntime_0048d52e:
    FMUL qword ptr [physicalRuntimeConstant008faa08]
physicalRuntime_0048d534:
    FCOM ST(1)
physicalRuntime_0048d536:
    FNSTSW AX
physicalRuntime_0048d538:
    SAHF
physicalRuntime_0048d539:
    JBE physicalRuntime_0048d547
physicalRuntime_0048d53b:
    FSTP ST(1)
physicalRuntime_0048d53d:
    MOV EAX,EDX
physicalRuntime_0048d53f:
    FSTP dword ptr [EAX + 0x12c]
physicalRuntime_0048d545:
    JMP physicalRuntime_0048d551
physicalRuntime_0048d547:
    FSTP ST(0)
physicalRuntime_0048d549:
    MOV EAX,EDX
physicalRuntime_0048d54b:
    FSTP dword ptr [EAX + 0x12c]
physicalRuntime_0048d551:
    PUSH 0x40a00000
physicalRuntime_0048d556:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d559:
    PUSH offset physicalRuntimeText009c80b8
physicalRuntime_0048d55e:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d563:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a744]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_0048d569:
    FMUL st(0), ST(0)
physicalRuntime_0048d56b:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d56e:
    FSUBR dword ptr [EAX + 0x124]
physicalRuntime_0048d574:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d577:
    FSTP dword ptr [EAX + 0x130]
physicalRuntime_0048d57d:
    PUSH 0x3f800000
physicalRuntime_0048d582:
    PUSH offset physicalRuntimeText009c80cc
physicalRuntime_0048d587:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d58c:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d58f:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d592:
    FST dword ptr [EAX + 0x13c]
physicalRuntime_0048d598:
    FLD dword ptr [EAX + 0x124]
physicalRuntime_0048d59e:
    FMUL st(0), ST(1)
physicalRuntime_0048d5a0:
    FSTP dword ptr [EAX + 0x128]
physicalRuntime_0048d5a6:
    FLD dword ptr [EAX + 0x130]
physicalRuntime_0048d5ac:
    FMULP ST(1), ST(0)
physicalRuntime_0048d5ae:
    FSTP dword ptr [EAX + 0x134]
physicalRuntime_0048d5b4:
    PUSH 0x0
physicalRuntime_0048d5b6:
    PUSH offset physicalRuntimeText009c80dc
physicalRuntime_0048d5bb:
    CALL physicalRuntimeDependency00799384
physicalRuntime_0048d5c0:
    TEST EAX,EAX
physicalRuntime_0048d5c2:
    JZ physicalRuntime_0048d5da
physicalRuntime_0048d5c4:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0048d5c7:
    MOV EAX,dword ptr [EDX + 0x250]
physicalRuntime_0048d5cd:
    OR EAX,0x4000
physicalRuntime_0048d5d2:
    MOV dword ptr [EDX + 0x250],EAX
physicalRuntime_0048d5d8:
    JMP physicalRuntime_0048d5ee
physicalRuntime_0048d5da:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0048d5dd:
    MOV EAX,dword ptr [EDX + 0x250]
physicalRuntime_0048d5e3:
    AND EAX,0xffffbfff
physicalRuntime_0048d5e8:
    MOV dword ptr [EDX + 0x250],EAX
physicalRuntime_0048d5ee:
    PUSH 0x0
physicalRuntime_0048d5f0:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d5f3:
    PUSH offset physicalRuntimeText009c80e8
physicalRuntime_0048d5f8:
    CALL physicalRuntimeDependency00799384
physicalRuntime_0048d5fd:
    TEST EAX,EAX
physicalRuntime_0048d5ff:
    JZ physicalRuntime_0048d617
physicalRuntime_0048d601:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0048d604:
    MOV EAX,dword ptr [EDX + 0x250]
physicalRuntime_0048d60a:
    OR EAX,0x400
physicalRuntime_0048d60f:
    MOV dword ptr [EDX + 0x250],EAX
physicalRuntime_0048d615:
    JMP physicalRuntime_0048d62b
physicalRuntime_0048d617:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0048d61a:
    MOV EAX,dword ptr [EDX + 0x250]
physicalRuntime_0048d620:
    AND EAX,0xfffffbff
physicalRuntime_0048d625:
    MOV dword ptr [EDX + 0x250],EAX
physicalRuntime_0048d62b:
    PUSH 0x447a0000
physicalRuntime_0048d630:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d633:
    PUSH offset physicalRuntimeText009be2e0
physicalRuntime_0048d638:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048d63d:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0048d640:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d643:
    FSTP dword ptr [EAX + 0x114]
physicalRuntime_0048d649:
    PUSH offset physicalRuntimeText009c7e48
physicalRuntime_0048d64e:
    PUSH offset physicalRuntimeText009c80f4
physicalRuntime_0048d653:
    CALL physicalRuntimeDependency007991b4
physicalRuntime_0048d658:
    MOV dword ptr [EBP + -0x18],EAX
physicalRuntime_0048d65b:
    XOR EBX,EBX
physicalRuntime_0048d65d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009312c4]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0048d662:
    TEST EAX,EAX
physicalRuntime_0048d664:
    MOV dword ptr [EBP + -0x1c],EAX
physicalRuntime_0048d667:
    JLE physicalRuntime_0048d6ae
physicalRuntime_0048d669:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009312c8]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0048d66f:
    LEA EAX,[EBX + EBX*0x4]
physicalRuntime_0048d672:
    MOV EDI,dword ptr [ECX + EAX*0x4 + 0x10]
physicalRuntime_0048d676:
    TEST EDI,EDI
physicalRuntime_0048d678:
    JZ physicalRuntime_0048d6a6
physicalRuntime_0048d67a:
    MOV ESI,dword ptr [EBP + -0x18]
physicalRuntime_0048d67d:
    MOV DL,byte ptr [EDI]
physicalRuntime_0048d67f:
    CMP DL,byte ptr [ESI]
physicalRuntime_0048d681:
    JNZ physicalRuntime_0048d69d
physicalRuntime_0048d683:
    OR DL,DL
physicalRuntime_0048d685:
    JZ physicalRuntime_0048d699
physicalRuntime_0048d687:
    MOV DL,byte ptr [EDI + 0x1]
physicalRuntime_0048d68a:
    CMP DL,byte ptr [ESI + 0x1]
physicalRuntime_0048d68d:
    JNZ physicalRuntime_0048d69d
physicalRuntime_0048d68f:
    ADD EDI,0x2
physicalRuntime_0048d692:
    ADD ESI,0x2
physicalRuntime_0048d695:
    OR DL,DL
physicalRuntime_0048d697:
    JNZ physicalRuntime_0048d67d
physicalRuntime_0048d699:
    XOR EAX,EAX
physicalRuntime_0048d69b:
    JMP physicalRuntime_0048d6a2
physicalRuntime_0048d69d:
    SBB EAX,EAX
physicalRuntime_0048d69f:
    OR EAX,0x1
physicalRuntime_0048d6a2:
    TEST EAX,EAX
physicalRuntime_0048d6a4:
    JZ physicalRuntime_0048d6b0
physicalRuntime_0048d6a6:
    INC EBX
physicalRuntime_0048d6a7:
    MOV EAX,dword ptr [EBP + -0x1c]
physicalRuntime_0048d6aa:
    CMP EBX,EAX
physicalRuntime_0048d6ac:
    JL physicalRuntime_0048d66f
physicalRuntime_0048d6ae:
    XOR EBX,EBX
physicalRuntime_0048d6b0:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_0048d6b3:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0048d6b5:
    MOV dword ptr [ECX + 0x264],EBX
physicalRuntime_0048d6bb:
    CALL dword ptr [EAX + 0x90]
physicalRuntime_0048d6c1:
    MOVZX EAX,AL
physicalRuntime_0048d6c4:
    TEST EAX,EAX
physicalRuntime_0048d6c6:
    JZ physicalRuntime_0048db2c
physicalRuntime_0048d6cc:
    PUSH 0x0
physicalRuntime_0048d6ce:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048d6d1:
    PUSH offset physicalRuntimeText009c8104
physicalRuntime_0048d6d6:
    CALL physicalRuntimeDependency007991b4
physicalRuntime_0048d6db:
    MOV dword ptr [EBP + -0x18],EAX
physicalRuntime_0048d6de:
    TEST EAX,EAX
physicalRuntime_0048d6e0:
    JZ physicalRuntime_0048db2c
physicalRuntime_0048d6e6:
    LEA EAX,[EBP - 0xa4]
physicalRuntime_0048d6ec:
    MOV EDX,dword ptr [EBP + -0x18]
physicalRuntime_0048d6ef:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b6a34]
    MOV ESI,dword ptr [EDX]
    POP EDX
physicalRuntime_0048d6f5:
    MOV dword ptr [EBP + -0x64],EAX
physicalRuntime_0048d6f8:
    XOR ECX,ECX
physicalRuntime_0048d6fa:
    MOV dword ptr [EBP + -0x60],0x80
physicalRuntime_0048d701:
    MOV dword ptr [EBP + -0x5c],offset physicalRuntimeText009c8110
physicalRuntime_0048d708:
    MOV dword ptr [EBP + -0x58],EDX
physicalRuntime_0048d70b:
    MOV dword ptr [EBP - 0x9c],ECX
physicalRuntime_0048d711:
    MOV dword ptr [EBP - 0xa0],ECX
physicalRuntime_0048d717:
    MOV dword ptr [EBP - 0xa4],ECX
physicalRuntime_0048d71d:
    MOV dword ptr [EBP - 0x98],ESI
physicalRuntime_0048d723:
    MOV dword ptr [EBP + -0x2c],0x1
physicalRuntime_0048d72a:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_0048d731:
    MOV ESI,dword ptr [EBP + -0x64]
physicalRuntime_0048d734:
    CMP dword ptr [ESI],0x0
physicalRuntime_0048d737:
    JLE physicalRuntime_0048d742
physicalRuntime_0048d739:
    MOV dword ptr [ESI + 0x4],0x1
physicalRuntime_0048d740:
    JMP physicalRuntime_0048d774
physicalRuntime_0048d742:
    MOV ECX,dword ptr [ESI + 0xc]
physicalRuntime_0048d745:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0048d747:
    MOV dword ptr [EBP + -0x1c],ECX
physicalRuntime_0048d74a:
    PUSH 0x1
physicalRuntime_0048d74c:
    PUSH dword ptr [ESI + 0x8]
physicalRuntime_0048d74f:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_0048d752:
    MOV EBX,EAX
physicalRuntime_0048d754:
    MOV ECX,dword ptr [EBP + -0x1c]
physicalRuntime_0048d757:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0048d759:
    PUSH EBX
physicalRuntime_0048d75a:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_0048d75d:
    TEST EBX,EBX
physicalRuntime_0048d75f:
    JZ physicalRuntime_0048db8e
physicalRuntime_0048d765:
    MOV dword ptr [ESI + 0x4],0x1
physicalRuntime_0048d76c:
    SHR EAX,0x0
physicalRuntime_0048d76f:
    MOV dword ptr [ESI],EAX
physicalRuntime_0048d771:
    MOV dword ptr [ESI + 0x8],EBX
physicalRuntime_0048d774:
    MOV EAX,dword ptr [EBP + -0x64]
physicalRuntime_0048d777:
    MOV EDX,dword ptr [EAX + 0x8]
physicalRuntime_0048d77a:
    LEA EBX,[EBP + -0x58]
physicalRuntime_0048d77d:
    MOV byte ptr [EDX],0x0
physicalRuntime_0048d780:
    MOV ECX,dword ptr [EBP + -0x64]
physicalRuntime_0048d783:
    PUSH EBX
physicalRuntime_0048d784:
    PUSH dword ptr [EBP + -0x5c]
physicalRuntime_0048d787:
    PUSH dword ptr [EBP + -0x60]
physicalRuntime_0048d78a:
    CALL physicalRuntimeDependency00795b54
physicalRuntime_0048d78f:
    MOV dword ptr [EBP + -0x4],0x1
physicalRuntime_0048d796:
    MOV ECX,dword ptr [EBP - 0x9c]
physicalRuntime_0048d79c:
    TEST ECX,ECX
physicalRuntime_0048d79e:
    JZ physicalRuntime_0048db84
physicalRuntime_0048d7a4:
    CMP dword ptr [EBP - 0xa0],0x0
physicalRuntime_0048d7ab:
    JLE physicalRuntime_0048db84
physicalRuntime_0048d7b1:
    XOR EDX,EDX
physicalRuntime_0048d7b3:
    CALL physicalRuntimeDependency006921b0
physicalRuntime_0048d7b8:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0048d7bb:
    MOV dword ptr [EDX + 0xa8],EAX
physicalRuntime_0048d7c1:
    LEA EAX,[EBP - 0xa4]
physicalRuntime_0048d7c7:
    MOV dword ptr [EBP + -0x3c],EAX
physicalRuntime_0048d7ca:
    MOV dword ptr [EBP + -0x4],0x2
physicalRuntime_0048d7d1:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_0048d7d8:
    MOV EAX,dword ptr [EBP - 0x9c]
physicalRuntime_0048d7de:
    TEST EAX,EAX
physicalRuntime_0048d7e0:
    JZ physicalRuntime_0048d7ee
physicalRuntime_0048d7e2:
    MOV ECX,dword ptr [EBP - 0x98]
physicalRuntime_0048d7e8:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0048d7ea:
    PUSH EAX
physicalRuntime_0048d7eb:
    CALL dword ptr [EDX + 0x24]
physicalRuntime_0048d7ee:
    LEA EAX,[EBP - 0xb4]
physicalRuntime_0048d7f4:
    MOV EDX,dword ptr [EBP + -0x18]
physicalRuntime_0048d7f7:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b6a34]
    MOV ESI,dword ptr [EDX]
    POP EDX
physicalRuntime_0048d7fd:
    MOV dword ptr [EBP + -0x74],EAX
physicalRuntime_0048d800:
    XOR ECX,ECX
physicalRuntime_0048d802:
    MOV dword ptr [EBP + -0x70],0x80
physicalRuntime_0048d809:
    MOV dword ptr [EBP + -0x6c],offset physicalRuntimeText009c8120
physicalRuntime_0048d810:
    MOV dword ptr [EBP + -0x68],EDX
physicalRuntime_0048d813:
    MOV dword ptr [EBP - 0xac],ECX
physicalRuntime_0048d819:
    MOV dword ptr [EBP - 0xb0],ECX
physicalRuntime_0048d81f:
    MOV dword ptr [EBP - 0xb4],ECX
physicalRuntime_0048d825:
    MOV dword ptr [EBP - 0xa8],ESI
physicalRuntime_0048d82b:
    MOV dword ptr [EBP + -0x30],0x1
physicalRuntime_0048d832:
    MOV dword ptr [EBP + -0x4],0x3
physicalRuntime_0048d839:
    MOV ESI,dword ptr [EBP + -0x74]
physicalRuntime_0048d83c:
    CMP dword ptr [ESI],0x0
physicalRuntime_0048d83f:
    JLE physicalRuntime_0048d84a
physicalRuntime_0048d841:
    MOV dword ptr [ESI + 0x4],0x1
physicalRuntime_0048d848:
    JMP physicalRuntime_0048d87c
physicalRuntime_0048d84a:
    MOV ECX,dword ptr [ESI + 0xc]
physicalRuntime_0048d84d:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0048d84f:
    MOV dword ptr [EBP + -0x1c],ECX
physicalRuntime_0048d852:
    PUSH 0x1
physicalRuntime_0048d854:
    PUSH dword ptr [ESI + 0x8]
physicalRuntime_0048d857:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_0048d85a:
    MOV EBX,EAX
physicalRuntime_0048d85c:
    MOV ECX,dword ptr [EBP + -0x1c]
physicalRuntime_0048d85f:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0048d861:
    PUSH EBX
physicalRuntime_0048d862:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_0048d865:
    TEST EBX,EBX
physicalRuntime_0048d867:
    JZ physicalRuntime_0048db78
physicalRuntime_0048d86d:
    MOV dword ptr [ESI + 0x4],0x1
physicalRuntime_0048d874:
    SHR EAX,0x0
physicalRuntime_0048d877:
    MOV dword ptr [ESI],EAX
physicalRuntime_0048d879:
    MOV dword ptr [ESI + 0x8],EBX
physicalRuntime_0048d87c:
    MOV EAX,dword ptr [EBP + -0x74]
physicalRuntime_0048d87f:
    MOV EDX,dword ptr [EAX + 0x8]
physicalRuntime_0048d882:
    LEA EBX,[EBP + -0x68]
physicalRuntime_0048d885:
    MOV byte ptr [EDX],0x0
physicalRuntime_0048d888:
    MOV ECX,dword ptr [EBP + -0x74]
physicalRuntime_0048d88b:
    PUSH EBX
physicalRuntime_0048d88c:
    PUSH dword ptr [EBP + -0x6c]
physicalRuntime_0048d88f:
    PUSH dword ptr [EBP + -0x70]
physicalRuntime_0048d892:
    CALL physicalRuntimeDependency00795b54
physicalRuntime_0048d897:
    MOV dword ptr [EBP + -0x4],0x4
physicalRuntime_0048d89e:
    MOV ECX,dword ptr [EBP - 0xac]
physicalRuntime_0048d8a4:
    TEST ECX,ECX
physicalRuntime_0048d8a6:
    JZ physicalRuntime_0048db6e
physicalRuntime_0048d8ac:
    CMP dword ptr [EBP - 0xb0],0x0
physicalRuntime_0048d8b3:
    JLE physicalRuntime_0048db6e
physicalRuntime_0048d8b9:
    MOV EDX,0x1
physicalRuntime_0048d8be:
    CALL physicalRuntimeDependency006921b0
physicalRuntime_0048d8c3:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0048d8c6:
    MOV dword ptr [EDX + 0xb0],EAX
physicalRuntime_0048d8cc:
    LEA EAX,[EBP - 0xb4]
physicalRuntime_0048d8d2:
    MOV dword ptr [EBP + -0x44],EAX
physicalRuntime_0048d8d5:
    MOV dword ptr [EBP + -0x4],0x5
physicalRuntime_0048d8dc:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_0048d8e3:
    MOV EAX,dword ptr [EBP - 0xac]
physicalRuntime_0048d8e9:
    TEST EAX,EAX
physicalRuntime_0048d8eb:
    JZ physicalRuntime_0048d8f9
physicalRuntime_0048d8ed:
    MOV ECX,dword ptr [EBP - 0xa8]
physicalRuntime_0048d8f3:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0048d8f5:
    PUSH EAX
physicalRuntime_0048d8f6:
    CALL dword ptr [EDX + 0x24]
physicalRuntime_0048d8f9:
    LEA EAX,[EBP - 0xc4]
physicalRuntime_0048d8ff:
    MOV EDX,dword ptr [EBP + -0x18]
physicalRuntime_0048d902:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b6a34]
    MOV ESI,dword ptr [EDX]
    POP EDX
physicalRuntime_0048d908:
    MOV dword ptr [EBP - 0x84],EAX
physicalRuntime_0048d90e:
    XOR ECX,ECX
physicalRuntime_0048d910:
    MOV dword ptr [EBP + -0x80],0x80
physicalRuntime_0048d917:
    MOV dword ptr [EBP + -0x7c],offset physicalRuntimeText009c8134
physicalRuntime_0048d91e:
    MOV dword ptr [EBP + -0x78],EDX
physicalRuntime_0048d921:
    MOV dword ptr [EBP - 0xbc],ECX
physicalRuntime_0048d927:
    MOV dword ptr [EBP - 0xc0],ECX
physicalRuntime_0048d92d:
    MOV dword ptr [EBP - 0xc4],ECX
physicalRuntime_0048d933:
    MOV dword ptr [EBP - 0xb8],ESI
physicalRuntime_0048d939:
    MOV dword ptr [EBP + -0x34],0x1
physicalRuntime_0048d940:
    MOV dword ptr [EBP + -0x4],0x6
physicalRuntime_0048d947:
    MOV ESI,dword ptr [EBP - 0x84]
physicalRuntime_0048d94d:
    CMP dword ptr [ESI],0x0
physicalRuntime_0048d950:
    JLE physicalRuntime_0048d95b
physicalRuntime_0048d952:
    MOV dword ptr [ESI + 0x4],0x1
physicalRuntime_0048d959:
    JMP physicalRuntime_0048d98d
physicalRuntime_0048d95b:
    MOV ECX,dword ptr [ESI + 0xc]
physicalRuntime_0048d95e:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0048d960:
    MOV dword ptr [EBP + -0x1c],ECX
physicalRuntime_0048d963:
    PUSH 0x1
physicalRuntime_0048d965:
    PUSH dword ptr [ESI + 0x8]
physicalRuntime_0048d968:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_0048d96b:
    MOV EBX,EAX
physicalRuntime_0048d96d:
    MOV ECX,dword ptr [EBP + -0x1c]
physicalRuntime_0048d970:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0048d972:
    PUSH EBX
physicalRuntime_0048d973:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_0048d976:
    TEST EBX,EBX
physicalRuntime_0048d978:
    JZ physicalRuntime_0048db62
physicalRuntime_0048d97e:
    MOV dword ptr [ESI + 0x4],0x1
physicalRuntime_0048d985:
    SHR EAX,0x0
physicalRuntime_0048d988:
    MOV dword ptr [ESI],EAX
physicalRuntime_0048d98a:
    MOV dword ptr [ESI + 0x8],EBX
physicalRuntime_0048d98d:
    MOV EAX,dword ptr [EBP - 0x84]
physicalRuntime_0048d993:
    MOV EDX,dword ptr [EAX + 0x8]
physicalRuntime_0048d996:
    LEA EBX,[EBP + -0x78]
physicalRuntime_0048d999:
    MOV byte ptr [EDX],0x0
physicalRuntime_0048d99c:
    MOV ECX,dword ptr [EBP - 0x84]
physicalRuntime_0048d9a2:
    PUSH EBX
physicalRuntime_0048d9a3:
    PUSH dword ptr [EBP + -0x7c]
physicalRuntime_0048d9a6:
    PUSH dword ptr [EBP + -0x80]
physicalRuntime_0048d9a9:
    CALL physicalRuntimeDependency00795b54
physicalRuntime_0048d9ae:
    MOV dword ptr [EBP + -0x4],0x7
physicalRuntime_0048d9b5:
    MOV ECX,dword ptr [EBP - 0xbc]
physicalRuntime_0048d9bb:
    TEST ECX,ECX
physicalRuntime_0048d9bd:
    JZ physicalRuntime_0048db58
physicalRuntime_0048d9c3:
    CMP dword ptr [EBP - 0xc0],0x0
physicalRuntime_0048d9ca:
    JLE physicalRuntime_0048db58
physicalRuntime_0048d9d0:
    XOR EDX,EDX
physicalRuntime_0048d9d2:
    CALL physicalRuntimeDependency006921b0
physicalRuntime_0048d9d7:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0048d9da:
    MOV dword ptr [EDX + 0xa4],EAX
physicalRuntime_0048d9e0:
    LEA EAX,[EBP - 0xc4]
physicalRuntime_0048d9e6:
    MOV dword ptr [EBP + -0x4c],EAX
physicalRuntime_0048d9e9:
    MOV dword ptr [EBP + -0x4],0x8
physicalRuntime_0048d9f0:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_0048d9f7:
    MOV EAX,dword ptr [EBP - 0xbc]
physicalRuntime_0048d9fd:
    TEST EAX,EAX
physicalRuntime_0048d9ff:
    JZ physicalRuntime_0048da0d
physicalRuntime_0048da01:
    MOV ECX,dword ptr [EBP - 0xb8]
physicalRuntime_0048da07:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0048da09:
    PUSH EAX
physicalRuntime_0048da0a:
    CALL dword ptr [EDX + 0x24]
physicalRuntime_0048da0d:
    LEA EAX,[EBP - 0xd4]
physicalRuntime_0048da13:
    MOV EDX,dword ptr [EBP + -0x18]
physicalRuntime_0048da16:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b6a34]
    MOV ESI,dword ptr [EDX]
    POP EDX
physicalRuntime_0048da1c:
    MOV dword ptr [EBP - 0x94],EAX
physicalRuntime_0048da22:
    XOR ECX,ECX
physicalRuntime_0048da24:
    MOV dword ptr [EBP - 0x90],0x80
physicalRuntime_0048da2e:
    MOV dword ptr [EBP - 0x8c],offset physicalRuntimeText009c8148
physicalRuntime_0048da38:
    MOV dword ptr [EBP - 0x88],EDX
physicalRuntime_0048da3e:
    MOV dword ptr [EBP - 0xcc],ECX
physicalRuntime_0048da44:
    MOV dword ptr [EBP - 0xd0],ECX
physicalRuntime_0048da4a:
    MOV dword ptr [EBP - 0xd4],ECX
physicalRuntime_0048da50:
    MOV dword ptr [EBP - 0xc8],ESI
physicalRuntime_0048da56:
    MOV dword ptr [EBP + -0x38],0x1
physicalRuntime_0048da5d:
    MOV dword ptr [EBP + -0x4],0x9
physicalRuntime_0048da64:
    MOV EDI,dword ptr [EBP - 0x94]
physicalRuntime_0048da6a:
    CMP dword ptr [EDI],0x0
physicalRuntime_0048da6d:
    JLE physicalRuntime_0048da78
physicalRuntime_0048da6f:
    MOV dword ptr [EDI + 0x4],0x1
physicalRuntime_0048da76:
    JMP physicalRuntime_0048daa8
physicalRuntime_0048da78:
    MOV ESI,dword ptr [EDI + 0xc]
physicalRuntime_0048da7b:
    MOV EAX,dword ptr [ESI]
physicalRuntime_0048da7d:
    MOV ECX,ESI
physicalRuntime_0048da7f:
    PUSH 0x1
physicalRuntime_0048da81:
    PUSH dword ptr [EDI + 0x8]
physicalRuntime_0048da84:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_0048da87:
    MOV EBX,EAX
physicalRuntime_0048da89:
    MOV EDX,dword ptr [ESI]
physicalRuntime_0048da8b:
    MOV ECX,ESI
physicalRuntime_0048da8d:
    PUSH EBX
physicalRuntime_0048da8e:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_0048da91:
    TEST EBX,EBX
physicalRuntime_0048da93:
    JZ physicalRuntime_0048db4c
physicalRuntime_0048da99:
    MOV dword ptr [EDI + 0x4],0x1
physicalRuntime_0048daa0:
    SHR EAX,0x0
physicalRuntime_0048daa3:
    MOV dword ptr [EDI],EAX
physicalRuntime_0048daa5:
    MOV dword ptr [EDI + 0x8],EBX
physicalRuntime_0048daa8:
    MOV EAX,dword ptr [EBP - 0x94]
physicalRuntime_0048daae:
    MOV EDX,dword ptr [EAX + 0x8]
physicalRuntime_0048dab1:
    LEA EBX,[EBP - 0x88]
physicalRuntime_0048dab7:
    MOV byte ptr [EDX],0x0
physicalRuntime_0048daba:
    MOV ECX,dword ptr [EBP - 0x94]
physicalRuntime_0048dac0:
    PUSH EBX
physicalRuntime_0048dac1:
    PUSH dword ptr [EBP - 0x8c]
physicalRuntime_0048dac7:
    PUSH dword ptr [EBP - 0x90]
physicalRuntime_0048dacd:
    CALL physicalRuntimeDependency00795b54
physicalRuntime_0048dad2:
    MOV dword ptr [EBP + -0x4],0xa
physicalRuntime_0048dad9:
    MOV ECX,dword ptr [EBP - 0xcc]
physicalRuntime_0048dadf:
    TEST ECX,ECX
physicalRuntime_0048dae1:
    JZ physicalRuntime_0048db45
physicalRuntime_0048dae3:
    CMP dword ptr [EBP - 0xd0],0x0
physicalRuntime_0048daea:
    JLE physicalRuntime_0048db45
physicalRuntime_0048daec:
    MOV EDX,0x1
physicalRuntime_0048daf1:
    CALL physicalRuntimeDependency006921b0
physicalRuntime_0048daf6:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_0048daf9:
    MOV dword ptr [EDX + 0xac],EAX
physicalRuntime_0048daff:
    LEA EAX,[EBP - 0xd4]
physicalRuntime_0048db05:
    MOV dword ptr [EBP + -0x54],EAX
physicalRuntime_0048db08:
    MOV dword ptr [EBP + -0x4],0xb
physicalRuntime_0048db0f:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_0048db16:
    MOV EAX,dword ptr [EBP - 0xcc]
physicalRuntime_0048db1c:
    TEST EAX,EAX
physicalRuntime_0048db1e:
    JZ physicalRuntime_0048db2c
physicalRuntime_0048db20:
    MOV ECX,dword ptr [EBP - 0xc8]
physicalRuntime_0048db26:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0048db28:
    PUSH EAX
physicalRuntime_0048db29:
    CALL dword ptr [EDX + 0x24]
physicalRuntime_0048db2c:
    MOV EDI,dword ptr [EBP + -0x28]
physicalRuntime_0048db2f:
    MOV ESI,dword ptr [EBP + -0x24]
physicalRuntime_0048db32:
    MOV EBX,dword ptr [EBP + -0x20]
physicalRuntime_0048db35:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_0048db38:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_0048db3f:
    MOV ESP,EBP
physicalRuntime_0048db41:
    POP EBP
physicalRuntime_0048db42:
    RET 0x4
physicalRuntime_0048db45:
    MOV ECX,offset physicalRuntimeText009bc520
physicalRuntime_0048db4a:
    JMP physicalRuntime_0048daec
physicalRuntime_0048db4c:
    MOV dword ptr [EBP + -0x38],0x0
physicalRuntime_0048db53:
    JMP physicalRuntime_0048dad2
physicalRuntime_0048db58:
    MOV ECX,offset physicalRuntimeText009bc520
physicalRuntime_0048db5d:
    JMP physicalRuntime_0048d9d0
physicalRuntime_0048db62:
    MOV dword ptr [EBP + -0x34],0x0
physicalRuntime_0048db69:
    JMP physicalRuntime_0048d9ae
physicalRuntime_0048db6e:
    MOV ECX,offset physicalRuntimeText009bc520
physicalRuntime_0048db73:
    JMP physicalRuntime_0048d8b9
physicalRuntime_0048db78:
    MOV dword ptr [EBP + -0x30],0x0
physicalRuntime_0048db7f:
    JMP physicalRuntime_0048d897
physicalRuntime_0048db84:
    MOV ECX,offset physicalRuntimeText009bc520
physicalRuntime_0048db89:
    JMP physicalRuntime_0048d7b1
physicalRuntime_0048db8e:
    MOV dword ptr [EBP + -0x2c],0x0
physicalRuntime_0048db95:
    JMP physicalRuntime_0048d78f
physicalRuntime_0048db9a:
    MOV ECX,offset physicalRuntimeText009c7e20
physicalRuntime_0048db9f:
    MOV EDX,0x7e1
physicalRuntime_0048dba4:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0048dba9:
    PUSH offset physicalRuntimeText009c8054
physicalRuntime_0048dbae:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0048dbb3:
    POP ECX
physicalRuntime_0048dbb4:
    JMP physicalRuntime_0048d47e
