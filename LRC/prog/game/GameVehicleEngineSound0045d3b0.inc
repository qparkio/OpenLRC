//Complete native 0045d3b0 from output/garage_factory_string_and_sound_helpers; source only.
engine_0045d3b0:
    PUSH EBP
engine_0045d3b1:
    MOV EBP,ESP
engine_0045d3b3:
    PUSH -0x1
engine_0045d3b5:
    PUSH offset lrcVehicleEngineSoundHandler0045d3b0
engine_0045d3ba:
    MOV EAX,FS:[0x0]
engine_0045d3c0:
    PUSH EAX
engine_0045d3c1:
    MOV dword ptr FS:[0x0],ESP
engine_0045d3c8:
    SUB ESP,0x48
engine_0045d3cb:
    MOV dword ptr [EBP + -0x10],ESP
engine_0045d3ce:
    MOV dword ptr [EBP + -0x2c],EDI
engine_0045d3d1:
    MOV dword ptr [EBP + -0x28],ESI
engine_0045d3d4:
    MOV dword ptr [EBP + -0x24],EBX
engine_0045d3d7:
    MOV dword ptr [EBP + -0x18],ECX
engine_0045d3da:
    PUSH EDX
    MOV EDX,dword ptr [engineSoundGlobal00930b60]
    CMP dword ptr [EDX],0x0
    POP EDX
engine_0045d3e1:
    JZ engine_0045d722
engine_0045d3e7:
    MOV dword ptr [EBP + -0x30],0x0
engine_0045d3ee:
    PUSH EDX
    MOV EDX,dword ptr [engineSoundGlobal009b6a38]
    MOV ECX,dword ptr [EDX]
    POP EDX
engine_0045d3f4:
    MOV EAX,dword ptr [ECX]
engine_0045d3f6:
    PUSH 0x34
engine_0045d3f8:
    CALL dword ptr [EAX + 0x10]
engine_0045d3fb:
    MOV dword ptr [EBP + -0x14],EAX
engine_0045d3fe:
    MOV dword ptr [EBP + -0x44],EAX
engine_0045d401:
    MOV dword ptr [EBP + -0x34],0x0
engine_0045d408:
    MOV dword ptr [EBP + -0x4],0x0
engine_0045d40f:
    TEST EAX,EAX
engine_0045d411:
    JZ engine_0045d58d
engine_0045d417:
    MOV EAX,0x1
engine_0045d41c:
    MOV ESI,dword ptr [EBP + -0x14]
engine_0045d41f:
    LEA EDX,[ESI + 0x4]
engine_0045d422:
    MOV dword ptr [EBP + -0x30],EAX
engine_0045d425:
    MOV EBX,0x0
engine_0045d42a:
    MOV dword ptr [EBP + -0x34],EAX
engine_0045d42d:
    MOV dword ptr [EBP + -0x54],ESI
engine_0045d430:
    MOV dword ptr [ESI],offset engineSoundMethods
engine_0045d436:
    PUSH EDX
    MOV EDX,dword ptr [engineSoundGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
engine_0045d43c:
    MOV dword ptr [EBP + -0x1c],EDX
engine_0045d43f:
    MOV dword ptr [EBP + -0x3c],EDX
engine_0045d442:
    MOV dword ptr [EBP + -0x38],ECX
engine_0045d445:
    MOV dword ptr [ESI + 0xc],EBX
engine_0045d448:
    MOV EDI,dword ptr [EBP + -0x3c]
engine_0045d44b:
    MOV dword ptr [EDI + 0x4],EBX
engine_0045d44e:
    MOV EAX,dword ptr [EBP + -0x3c]
engine_0045d451:
    MOV dword ptr [EAX],EBX
engine_0045d453:
    MOV EDX,dword ptr [EBP + -0x3c]
engine_0045d456:
    MOV EAX,dword ptr [EBP + -0x38]
engine_0045d459:
    MOV dword ptr [EDX + 0xc],EAX
engine_0045d45c:
    MOV dword ptr [EBP + -0x4],0x1
engine_0045d463:
    CMP dword ptr [EBP + -0x38],0x0
engine_0045d467:
    JZ engine_0045d69d
engine_0045d46d:
    MOV dword ptr [EBP + -0x4],0x2
engine_0045d474:
    MOV EAX,dword ptr [EBP + -0x14]
engine_0045d477:
    LEA EBX,[EAX + 0x18]
engine_0045d47a:
    MOV dword ptr [EAX + 0x14],0x14
engine_0045d481:
    MOV dword ptr [EAX + 0x18],0x0
engine_0045d488:
    CALL engineSoundScoreAllocator
engine_0045d48d:
    MOV EDX,dword ptr [EAX]
engine_0045d48f:
    MOV ECX,EAX
engine_0045d491:
    PUSH 0x50
engine_0045d493:
    CALL dword ptr [EDX + 0x10]
engine_0045d496:
    MOV dword ptr [EBX],EAX
engine_0045d498:
    XOR EDX,EDX
engine_0045d49a:
    MOV dword ptr [EAX],EDX
engine_0045d49c:
    MOV dword ptr [EAX + 0x4],EDX
engine_0045d49f:
    MOV dword ptr [EAX + 0x8],EDX
engine_0045d4a2:
    MOV dword ptr [EAX + 0xc],EDX
engine_0045d4a5:
    MOV dword ptr [EAX + 0x10],EDX
engine_0045d4a8:
    MOV dword ptr [EAX + 0x14],EDX
engine_0045d4ab:
    MOV dword ptr [EAX + 0x18],EDX
engine_0045d4ae:
    MOV dword ptr [EAX + 0x1c],EDX
engine_0045d4b1:
    MOV dword ptr [EAX + 0x20],EDX
engine_0045d4b4:
    MOV dword ptr [EAX + 0x24],EDX
engine_0045d4b7:
    MOV dword ptr [EAX + 0x28],EDX
engine_0045d4ba:
    MOV dword ptr [EAX + 0x2c],EDX
engine_0045d4bd:
    MOV dword ptr [EAX + 0x30],EDX
engine_0045d4c0:
    MOV dword ptr [EAX + 0x34],EDX
engine_0045d4c3:
    MOV dword ptr [EAX + 0x38],EDX
engine_0045d4c6:
    MOV dword ptr [EAX + 0x3c],EDX
engine_0045d4c9:
    MOV dword ptr [EAX + 0x40],EDX
engine_0045d4cc:
    MOV dword ptr [EAX + 0x44],EDX
engine_0045d4cf:
    MOV dword ptr [EAX + 0x48],EDX
engine_0045d4d2:
    MOV dword ptr [EAX + 0x4c],EDX
engine_0045d4d5:
    MOV dword ptr [EBX + 0x4],0x14
engine_0045d4dc:
    XOR EAX,EAX
engine_0045d4de:
    MOV dword ptr [EBX + 0x8],EAX
engine_0045d4e1:
    ADD EBX,0xc
engine_0045d4e4:
    MOV dword ptr [EBX],EAX
engine_0045d4e6:
    MOV dword ptr [EBP + -0x4],0x3
engine_0045d4ed:
    MOV EAX,dword ptr [EBP + -0x18]
engine_0045d4f0:
    TEST EAX,EAX
engine_0045d4f2:
    JZ engine_0045d64e
engine_0045d4f8:
    MOV EDI,EAX
engine_0045d4fa:
    XOR EAX,EAX
engine_0045d4fc:
    MOV DH,byte ptr [EDI]
engine_0045d4fe:
    MOV ECX,EDI
engine_0045d500:
    TEST DH,DH
engine_0045d502:
    JZ engine_0045d50c
engine_0045d504:
    INC ECX
engine_0045d505:
    INC EAX
engine_0045d506:
    MOV DL,byte ptr [ECX]
engine_0045d508:
    TEST DL,DL
engine_0045d50a:
    JNZ engine_0045d504
engine_0045d50c:
    MOV ESI,EAX
engine_0045d50e:
    INC ESI
engine_0045d50f:
    MOV EDX,dword ptr [EBP + -0x1c]
engine_0045d512:
    CMP ESI,dword ptr [EDX]
engine_0045d514:
    JG engine_0045d51e
engine_0045d516:
    MOV EBX,dword ptr [EDX + 0x8]
engine_0045d519:
    MOV dword ptr [EDX + 0x4],ESI
engine_0045d51c:
    JMP engine_0045d54a
engine_0045d51e:
    MOV ECX,dword ptr [EDX + 0xc]
engine_0045d521:
    MOV EBX,dword ptr [ECX]
engine_0045d523:
    MOV dword ptr [EBP + -0x20],ECX
engine_0045d526:
    PUSH ESI
engine_0045d527:
    PUSH dword ptr [EDX + 0x8]
engine_0045d52a:
    CALL dword ptr [EBX + 0x20]
engine_0045d52d:
    MOV EBX,EAX
engine_0045d52f:
    MOV ECX,dword ptr [EBP + -0x20]
engine_0045d532:
    MOV EDX,dword ptr [ECX]
engine_0045d534:
    PUSH EBX
engine_0045d535:
    CALL dword ptr [EDX + 0x8]
engine_0045d538:
    TEST EBX,EBX
engine_0045d53a:
    JZ engine_0045d558
engine_0045d53c:
    MOV EDX,dword ptr [EBP + -0x1c]
engine_0045d53f:
    SHR EAX,0x0
engine_0045d542:
    MOV dword ptr [EDX + 0x4],ESI
engine_0045d545:
    MOV dword ptr [EDX],EAX
engine_0045d547:
    MOV dword ptr [EDX + 0x8],EBX
engine_0045d54a:
    PUSH ESI
engine_0045d54b:
    MOV EDX,dword ptr [EBP + -0x18]
engine_0045d54e:
    PUSH EDX
engine_0045d54f:
    PUSH EBX
engine_0045d550:
    CALL engineSoundCopyBytes
engine_0045d555:
    ADD ESP,0xc
engine_0045d558:
    PUSH EDX
    MOV EDX,dword ptr [engineSoundGlobal00930b60]
    MOV ECX,dword ptr [EDX]
    POP EDX
engine_0045d55e:
    MOV EBX,dword ptr [ECX]
engine_0045d560:
    MOV EAX,dword ptr [EBP + -0x14]
engine_0045d563:
    LEA EDX,[EAX + 0x28]
engine_0045d566:
    PUSH EDX
engine_0045d567:
    PUSH 0x0
engine_0045d569:
    PUSH offset engineSoundText009c6630
engine_0045d56e:
    PUSH ECX
engine_0045d56f:
    CALL dword ptr [EBX + 0x20]
engine_0045d572:
    TEST EAX,EAX
engine_0045d574:
    JZ engine_0045d5bf
engine_0045d576:
    XOR EAX,EAX
engine_0045d578:
    MOV EDX,dword ptr [EBP + -0x14]
engine_0045d57b:
    MOV dword ptr [EDX + 0x28],EAX
engine_0045d57e:
    MOV dword ptr [EDX + 0x2c],EAX
engine_0045d581:
    MOV dword ptr [EDX + 0x30],EAX
engine_0045d584:
    MOV dword ptr [EBP + -0x30],0x0
engine_0045d58b:
    JMP engine_0045d592
engine_0045d58d:
    XOR EAX,EAX
engine_0045d58f:
    MOV dword ptr [EBP + -0x14],EAX
engine_0045d592:
    MOV dword ptr [EBP + -0x4],0xffffffff
engine_0045d599:
    MOV EAX,dword ptr [EBP + -0x14]
engine_0045d59c:
    CMP dword ptr [EAX + 0x2c],0x0
engine_0045d5a0:
    JZ engine_0045d71b
engine_0045d5a6:
    MOV EDI,dword ptr [EBP + -0x2c]
engine_0045d5a9:
    MOV ESI,dword ptr [EBP + -0x28]
engine_0045d5ac:
    MOV EBX,dword ptr [EBP + -0x24]
engine_0045d5af:
    MOV ECX,dword ptr [EBP + -0xc]
engine_0045d5b2:
    MOV dword ptr FS:[0x0],ECX
engine_0045d5b9:
    MOV ESP,EBP
engine_0045d5bb:
    POP EBP
engine_0045d5bc:
    RET 0x4
engine_0045d5bf:
    MOV EAX,dword ptr [EBP + -0x14]
engine_0045d5c2:
    MOV EAX,dword ptr [EAX + 0x28]
engine_0045d5c5:
    TEST EAX,EAX
engine_0045d5c7:
    JZ engine_0045d605
engine_0045d5c9:
    MOV EDX,dword ptr [EBP + -0x1c]
engine_0045d5cc:
    MOV ESI,dword ptr [EDX + 0x8]
engine_0045d5cf:
    TEST ESI,ESI
engine_0045d5d1:
    JZ engine_0045d647
engine_0045d5d3:
    CMP dword ptr [EDX + 0x4],0x0
engine_0045d5d7:
    JLE engine_0045d647
engine_0045d5d9:
    MOV EBX,dword ptr [EAX]
engine_0045d5db:
    MOV EDX,dword ptr [EBP + -0x14]
engine_0045d5de:
    LEA ECX,[EDX + 0x2c]
engine_0045d5e1:
    PUSH ECX
engine_0045d5e2:
    PUSH ESI
engine_0045d5e3:
    PUSH EAX
engine_0045d5e4:
    CALL dword ptr [EBX + 0x14]
engine_0045d5e7:
    TEST EAX,EAX
engine_0045d5e9:
    JNZ engine_0045d605
engine_0045d5eb:
    MOV EDX,dword ptr [EBP + -0x14]
engine_0045d5ee:
    LEA EAX,[EDX + 0x30]
engine_0045d5f1:
    PUSH EAX
engine_0045d5f2:
    PUSH offset engineSoundText009c662c
engine_0045d5f7:
    PUSH dword ptr [EDX + 0x2c]
engine_0045d5fa:
    CALL dword ptr [engineSoundGetParameter]
engine_0045d5ff:
    TEST EAX,EAX
engine_0045d601:
    JZ engine_0045d584
engine_0045d603:
    JMP engine_0045d615
engine_0045d605:
    XOR EAX,EAX
engine_0045d607:
    MOV EDX,dword ptr [EBP + -0x14]
engine_0045d60a:
    MOV dword ptr [EDX + 0x2c],EAX
engine_0045d60d:
    MOV dword ptr [EDX + 0x30],EAX
engine_0045d610:
    JMP engine_0045d584
engine_0045d615:
    MOV ECX,offset engineSoundText009c65c0
engine_0045d61a:
    MOV EDX,0x28
engine_0045d61f:
    CALL engineSoundDiagnosticContext
engine_0045d624:
    PUSH offset engineSoundText009c65f8
engine_0045d629:
    PUSH offset engineSoundText009c65e4
engine_0045d62e:
    PUSH 0x28
engine_0045d630:
    PUSH offset engineSoundText009c65c0
engine_0045d635:
    PUSH offset engineSoundText009bdd44
engine_0045d63a:
    CALL engineSoundDiagnosticFatal
engine_0045d63f:
    ADD ESP,0x14
engine_0045d642:
    JMP engine_0045d584
engine_0045d647:
    MOV ESI,offset engineSoundText009bc520
engine_0045d64c:
    JMP engine_0045d5d9
engine_0045d64e:
    MOV EAX,dword ptr [EBP + -0x1c]
engine_0045d651:
    CMP dword ptr [EAX],0x0
engine_0045d654:
    JLE engine_0045d662
engine_0045d656:
    MOV EBX,dword ptr [EAX + 0x8]
engine_0045d659:
    MOV dword ptr [EAX + 0x4],0x1
engine_0045d660:
    JMP engine_0045d695
engine_0045d662:
    MOV ESI,dword ptr [EAX + 0xc]
engine_0045d665:
    MOV EDX,dword ptr [ESI]
engine_0045d667:
    PUSH 0x1
engine_0045d669:
    MOV ECX,ESI
engine_0045d66b:
    PUSH dword ptr [EAX + 0x8]
engine_0045d66e:
    CALL dword ptr [EDX + 0x20]
engine_0045d671:
    MOV EBX,EAX
engine_0045d673:
    MOV EDX,dword ptr [ESI]
engine_0045d675:
    MOV ECX,ESI
engine_0045d677:
    PUSH EBX
engine_0045d678:
    CALL dword ptr [EDX + 0x8]
engine_0045d67b:
    TEST EBX,EBX
engine_0045d67d:
    JZ engine_0045d558
engine_0045d683:
    MOV EDX,dword ptr [EBP + -0x1c]
engine_0045d686:
    SHR EAX,0x0
engine_0045d689:
    MOV dword ptr [EDX + 0x4],0x1
engine_0045d690:
    MOV dword ptr [EDX],EAX
engine_0045d692:
    MOV dword ptr [EDX + 0x8],EBX
engine_0045d695:
    MOV byte ptr [EBX],0x0
engine_0045d698:
    JMP engine_0045d558
engine_0045d69d:
    CALL engineSoundStringAllocator
engine_0045d6a2:
    MOV ESI,EAX
engine_0045d6a4:
    MOV EBX,dword ptr [EBP + -0x3c]
engine_0045d6a7:
    CMP ESI,dword ptr [EBX + 0xc]
engine_0045d6aa:
    JZ engine_0045d46d
engine_0045d6b0:
    CMP dword ptr [EBX + 0x8],0x0
engine_0045d6b4:
    JZ engine_0045d713
engine_0045d6b6:
    MOV EDX,dword ptr [ESI]
engine_0045d6b8:
    MOV ECX,ESI
engine_0045d6ba:
    PUSH dword ptr [EBX + 0x4]
engine_0045d6bd:
    CALL dword ptr [EDX + 0x10]
engine_0045d6c0:
    MOV EBX,EAX
engine_0045d6c2:
    MOV EDX,dword ptr [ESI]
engine_0045d6c4:
    MOV ECX,ESI
engine_0045d6c6:
    PUSH EBX
engine_0045d6c7:
    CALL dword ptr [EDX + 0x8]
engine_0045d6ca:
    MOV dword ptr [EBP + -0x20],EAX
engine_0045d6cd:
    TEST EBX,EBX
engine_0045d6cf:
    JZ engine_0045d46d
engine_0045d6d5:
    MOV EDX,dword ptr [EBP + -0x3c]
engine_0045d6d8:
    PUSH dword ptr [EDX + 0x4]
engine_0045d6db:
    PUSH dword ptr [EDX + 0x8]
engine_0045d6de:
    PUSH EBX
engine_0045d6df:
    CALL engineSoundCopyBytes
engine_0045d6e4:
    ADD ESP,0xc
engine_0045d6e7:
    MOV EDI,dword ptr [EBP + -0x3c]
engine_0045d6ea:
    MOV EDX,dword ptr [EDI + 0x8]
engine_0045d6ed:
    TEST EDX,EDX
engine_0045d6ef:
    JZ engine_0045d6fd
engine_0045d6f1:
    MOV ECX,dword ptr [EDI + 0xc]
engine_0045d6f4:
    MOV EDI,dword ptr [ECX]
engine_0045d6f6:
    PUSH EDX
engine_0045d6f7:
    CALL dword ptr [EDI + 0x24]
engine_0045d6fa:
    MOV EDI,dword ptr [EBP + -0x3c]
engine_0045d6fd:
    MOV dword ptr [EDI + 0xc],ESI
engine_0045d700:
    MOV EDX,dword ptr [EBP + -0x3c]
engine_0045d703:
    MOV EAX,dword ptr [EBP + -0x20]
engine_0045d706:
    MOV dword ptr [EDX + 0x8],EBX
engine_0045d709:
    MOV ECX,dword ptr [EBP + -0x3c]
engine_0045d70c:
    MOV dword ptr [ECX],EAX
engine_0045d70e:
    JMP engine_0045d46d
engine_0045d713:
    MOV dword ptr [EBX + 0xc],ESI
engine_0045d716:
    JMP engine_0045d46d
engine_0045d71b:
    MOV ECX,EAX
engine_0045d71d:
    MOV EAX,dword ptr [ECX]
engine_0045d71f:
    CALL dword ptr [EAX + 0x4]
engine_0045d722:
    XOR EAX,EAX
engine_0045d724:
    MOV EDI,dword ptr [EBP + -0x2c]
engine_0045d727:
    MOV ESI,dword ptr [EBP + -0x28]
engine_0045d72a:
    MOV EBX,dword ptr [EBP + -0x24]
engine_0045d72d:
    MOV ECX,dword ptr [EBP + -0xc]
engine_0045d730:
    MOV dword ptr FS:[0x0],ECX
engine_0045d737:
    MOV ESP,EBP
engine_0045d739:
    POP EBP
engine_0045d73a:
    RET 0x4
