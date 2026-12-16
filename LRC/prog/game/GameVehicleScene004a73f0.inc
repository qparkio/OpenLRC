// Complete source004a73f0 from output/garage_mode_and_effect_tails; garage_scene_source.py.
// Compiled calls/required mutable owners replace all absolute EXE dependencies.
    scene_004a73f0:
        PUSH EDI
    scene_004a73f1:
        PUSH ESI
    scene_004a73f2:
        PUSH EBX
    scene_004a73f3:
        PUSH ESI
    scene_004a73f4:
        MOV EBX,ECX
    scene_004a73f6:
        MOV ECX,EBX
    scene_004a73f8:
        CALL sceneVehicleTransforms
    scene_004a73fd:
        MOV ECX,EBX
    scene_004a73ff:
        CALL UpdateVehicleDriverTransform
    scene_004a7404:
        MOV ECX,dword ptr [EBX + 0x790]
    scene_004a740a:
        CALL sceneAttachedProjector
    scene_004a740f:
        MOVZX EAX,byte ptr [EBX + 0x800]
    scene_004a7416:
        TEST EAX,EAX
    scene_004a7418:
        JZ scene_004a746c
    scene_004a741a:
        MOV EDI,dword ptr [EBX + 0xa18]
    scene_004a7420:
        TEST EDI,EDI
    scene_004a7422:
        JZ scene_004a746c
    scene_004a7424:
        FLD dword ptr [EBX + 0x804]
    scene_004a742a:
        FCOMP dword ptr [sceneConstant008fb0f4]
    scene_004a7430:
        FNSTSW AX
    scene_004a7432:
        SAHF
    scene_004a7433:
        JA scene_004a746c
    scene_004a7435:
        MOV EAX,dword ptr [EBX + 0x230]
    scene_004a743b:
        MOV ESI,dword ptr [EAX + 0x7c]
    scene_004a743e:
        MOV ECX,EBX
    scene_004a7440:
        CALL VehicleSelectedSegment
    scene_004a7445:
        ADD EAX,0x40
    scene_004a7448:
        MOV EDX,dword ptr [EDI]
    scene_004a744a:
        MOV ECX,EDI
    scene_004a744c:
        PUSH EAX
    scene_004a744d:
        PUSH ESI
    scene_004a744e:
        CALL dword ptr [EDX + 0x24]
    scene_004a7451:
        MOV ESI,dword ptr [EBX + 0xa18]
    scene_004a7457:
        MOV ECX,dword ptr [EBX + 0x230]
    scene_004a745d:
        MOV EAX,dword ptr [ECX]
    scene_004a745f:
        CALL dword ptr [EAX + 0x18]
    scene_004a7462:
        MOV EDX,dword ptr [ESI]
    scene_004a7464:
        MOV ECX,ESI
    scene_004a7466:
        PUSH EAX
    scene_004a7467:
        CALL dword ptr [EDX + 0x2c]
    scene_004a746a:
        JMP scene_004a7488
    scene_004a746c:
        TEST byte ptr [EBX + 0x250],0x1
    scene_004a7473:
        JNZ scene_004a7488
    scene_004a7475:
        MOV ECX,dword ptr [EBX + 0x230]
    scene_004a747b:
        MOV EAX,dword ptr [ECX]
    scene_004a747d:
        CALL dword ptr [EAX + 0x18]
    scene_004a7480:
        PUSH EAX
    scene_004a7481:
        MOV ECX,EBX
    scene_004a7483:
        CALL sceneDriverPresentation
    scene_004a7488:
        MOV ECX,dword ptr [EBX + 0x660]
    scene_004a748e:
        TEST ECX,ECX
    scene_004a7490:
        JZ scene_004a74bc
    scene_004a7492:
        MOV EAX,dword ptr [EBX + 0x9d4]
    scene_004a7498:
        MOV EDX,dword ptr [ECX]
    scene_004a749a:
        ADD EAX,0x30
    scene_004a749d:
        PUSH EAX
    scene_004a749e:
        PUSH 0x0
    scene_004a74a0:
        CALL dword ptr [EDX + 0x24]
    scene_004a74a3:
        MOV ESI,dword ptr [EBX + 0x660]
    scene_004a74a9:
        MOV ECX,dword ptr [EBX + 0x230]
    scene_004a74af:
        MOV EAX,dword ptr [ECX]
    scene_004a74b1:
        CALL dword ptr [EAX + 0x18]
    scene_004a74b4:
        MOV EDX,dword ptr [ESI]
    scene_004a74b6:
        MOV ECX,ESI
    scene_004a74b8:
        PUSH EAX
    scene_004a74b9:
        CALL dword ptr [EDX + 0x2c]
    scene_004a74bc:
        FLD dword ptr [EBX + 0x2a8]
    scene_004a74c2:
        ADD ESP,-0x8
    scene_004a74c5:
        MOV EAX,dword ptr [EBX + 0x6a4]
    scene_004a74cb:
        FDIV dword ptr [EBX + 0x2ac]
    scene_004a74d1:
        MOV ECX,dword ptr [EBX + 0x6ac]
    scene_004a74d7:
        FADD qword ptr [sceneConstant008fad20]
    scene_004a74dd:
        MOV dword ptr [ESP],EAX
    scene_004a74e0:
        FDIV dword ptr [EBX + 0x6a8]
    scene_004a74e6:
        FSTP dword ptr [ESP + 0x4]
    scene_004a74ea:
        CALL sceneParameterOwner
    scene_004a74ef:
        FLD dword ptr [EBX + 0x168]
    scene_004a74f5:
        FMUL st(0), ST(0)
    scene_004a74f7:
        ADD ESP,-0x8
    scene_004a74fa:
        FLD dword ptr [EBX + 0x16c]
    scene_004a7500:
        FMUL st(0), ST(0)
    scene_004a7502:
        FADDP ST(1), ST(0)
    scene_004a7504:
        FLD dword ptr [EBX + 0x170]
    scene_004a750a:
        FMUL st(0), ST(0)
    scene_004a750c:
        FADDP ST(1), ST(0)
    scene_004a750e:
        FSQRT
    scene_004a7510:
        MOV EAX,dword ptr [EBX + 0x668]
    scene_004a7516:
        MOV ECX,dword ptr [EBX + 0x670]
    scene_004a751c:
        FMUL dword ptr [sceneConstant008fb0f8]
    scene_004a7522:
        MOV dword ptr [ESP],EAX
    scene_004a7525:
        FDIV dword ptr [EBX + 0x66c]
    scene_004a752b:
        FSTP dword ptr [ESP + 0x4]
    scene_004a752f:
        CALL sceneParameterOwner
    scene_004a7534:
        PUSH dword ptr [EBX + 0x4ac]
    scene_004a753a:
        MOV ECX,EBX
    scene_004a753c:
        CALL VehicleTransferValue
    scene_004a7541:
        ADD ESP,-0x8
    scene_004a7544:
        MOV EAX,dword ptr [EBX + 0x674]
    scene_004a754a:
        FMUL dword ptr [EBX + 0x528]
    scene_004a7550:
        MOV ECX,dword ptr [EBX + 0x67c]
    scene_004a7556:
        FMUL dword ptr [sceneConstant008fb0fc]
    scene_004a755c:
        FDIV dword ptr [sceneConstant008fb100]
    scene_004a7562:
        MOV dword ptr [ESP],EAX
    scene_004a7565:
        FDIV dword ptr [EBX + 0x678]
    scene_004a756b:
        FSTP dword ptr [ESP + 0x4]
    scene_004a756f:
        CALL sceneParameterOwner
    scene_004a7574:
        FILD dword ptr [EBX + 0x4ac]
    scene_004a757a:
        ADD ESP,-0x8
    scene_004a757d:
        MOV EAX,dword ptr [EBX + 0x6c8]
    scene_004a7583:
        FDIV dword ptr [sceneConstant008fb104]
    scene_004a7589:
        MOV ECX,dword ptr [EBX + 0x6d0]
    scene_004a758f:
        MOV dword ptr [ESP],EAX
    scene_004a7592:
        FDIV dword ptr [EBX + 0x6cc]
    scene_004a7598:
        FSTP dword ptr [ESP + 0x4]
    scene_004a759c:
        CALL sceneParameterOwner
    scene_004a75a1:
        FLD dword ptr [EBX + 0x304]
    scene_004a75a7:
        ADD ESP,-0x8
    scene_004a75aa:
        MOV EAX,dword ptr [EBX + 0x680]
    scene_004a75b0:
        MOV dword ptr [ESP],EAX
    scene_004a75b3:
        MOV ECX,dword ptr [EBX + 0x688]
    scene_004a75b9:
        FDIV dword ptr [EBX + 0x684]
    scene_004a75bf:
        FSTP dword ptr [ESP + 0x4]
    scene_004a75c3:
        CALL sceneParameterOwner
    scene_004a75c8:
        FLD dword ptr [EBX + 0x304]
    scene_004a75ce:
        ADD ESP,-0x8
    scene_004a75d1:
        MOV EAX,dword ptr [EBX + 0x740]
    scene_004a75d7:
        MOV dword ptr [ESP],EAX
    scene_004a75da:
        MOV ECX,dword ptr [EBX + 0x748]
    scene_004a75e0:
        FDIV dword ptr [EBX + 0x744]
    scene_004a75e6:
        FSTP dword ptr [ESP + 0x4]
    scene_004a75ea:
        CALL sceneParameterOwner
    scene_004a75ef:
        XOR EAX,EAX
    scene_004a75f1:
        XOR EDI,EDI
    scene_004a75f3:
        MOV EDX,dword ptr [EBX + 0x4b8]
    scene_004a75f9:
        TEST EDX,EDX
    scene_004a75fb:
        JLE scene_004a76b9
    scene_004a7601:
        LEA ECX,[EDI + EDI*0x4]
    scene_004a7604:
        ADD ECX,ECX
    scene_004a7606:
        ADD ECX,ECX
    scene_004a7608:
        LEA ESI,[ECX + ECX*0x1]
    scene_004a760b:
        ADD ESI,ESI
    scene_004a760d:
        ADD ESI,ESI
    scene_004a760f:
        ADD ESI,ESI
    scene_004a7611:
        SUB ESI,ECX
    scene_004a7613:
        MOV dword ptr [ESP],EBP
    scene_004a7616:
        MOV EBP,EAX
    scene_004a7618:
        MOV EAX,dword ptr [EBX + 0x4bc]
    scene_004a761e:
        MOVZX ECX,byte ptr [ESI + EAX*0x1 + 0x115]
    scene_004a7626:
        TEST ECX,ECX
    scene_004a7628:
        JZ scene_004a76a7
    scene_004a762a:
        MOV EDX,EBP
    scene_004a762c:
        INC EBP
    scene_004a762d:
        TEST EDX,EDX
    scene_004a762f:
        JZ scene_004a766d
    scene_004a7631:
        FLD dword ptr [ESI + EAX*0x1 + 0xcc]
    scene_004a7638:
        ADD ESP,-0x8
    scene_004a763b:
        MOV EDX,dword ptr [EBX + 0x764]
    scene_004a7641:
        FDIV dword ptr [sceneConstant008fb10c]
    scene_004a7647:
        MOV ECX,dword ptr [EBX + 0x76c]
    scene_004a764d:
        FADD dword ptr [sceneConstant008fb108]
    scene_004a7653:
        MOV dword ptr [ESP],EDX
    scene_004a7656:
        FDIV dword ptr [EBX + 0x768]
    scene_004a765c:
        FSTP dword ptr [ESP + 0x4]
    scene_004a7660:
        CALL sceneParameterOwner
    scene_004a7665:
        MOV EDX,dword ptr [EBX + 0x4b8]
    scene_004a766b:
        JMP scene_004a76a7
    scene_004a766d:
        FLD dword ptr [ESI + EAX*0x1 + 0xcc]
    scene_004a7674:
        ADD ESP,-0x8
    scene_004a7677:
        MOV EDX,dword ptr [EBX + 0x770]
    scene_004a767d:
        FDIV dword ptr [sceneConstant008fb10c]
    scene_004a7683:
        MOV ECX,dword ptr [EBX + 0x778]
    scene_004a7689:
        FADD dword ptr [sceneConstant008fb108]
    scene_004a768f:
        MOV dword ptr [ESP],EDX
    scene_004a7692:
        FDIV dword ptr [EBX + 0x774]
    scene_004a7698:
        FSTP dword ptr [ESP + 0x4]
    scene_004a769c:
        CALL sceneParameterOwner
    scene_004a76a1:
        MOV EDX,dword ptr [EBX + 0x4b8]
    scene_004a76a7:
        ADD ESI,0x12c
    scene_004a76ad:
        INC EDI
    scene_004a76ae:
        CMP EDI,EDX
    scene_004a76b0:
        JL scene_004a7618
    scene_004a76b6:
        MOV EBP,dword ptr [ESP]
    scene_004a76b9:
        PUSH dword ptr [EBX + 0x4ac]
    scene_004a76bf:
        MOV ECX,EBX
    scene_004a76c1:
        CALL VehicleTransferValue
    scene_004a76c6:
        ADD ESP,-0x8
    scene_004a76c9:
        MOV EAX,dword ptr [EBX + 0x710]
    scene_004a76cf:
        FMUL dword ptr [EBX + 0x528]
    scene_004a76d5:
        MOV ECX,dword ptr [EBX + 0x718]
    scene_004a76db:
        FMUL dword ptr [sceneConstant008fb0fc]
    scene_004a76e1:
        FDIV dword ptr [sceneConstant008fb100]
    scene_004a76e7:
        MOV dword ptr [ESP],EAX
    scene_004a76ea:
        FDIV dword ptr [EBX + 0x714]
    scene_004a76f0:
        FSTP dword ptr [ESP + 0x4]
    scene_004a76f4:
        CALL sceneParameterOwner
    scene_004a76f9:
        PUSH dword ptr [EBX + 0x4ac]
    scene_004a76ff:
        MOV ECX,EBX
    scene_004a7701:
        CALL VehicleTransferValue
    scene_004a7706:
        ADD ESP,-0x8
    scene_004a7709:
        MOV EAX,dword ptr [EBX + 0x734]
    scene_004a770f:
        FMUL dword ptr [EBX + 0x528]
    scene_004a7715:
        MOV ECX,dword ptr [EBX + 0x73c]
    scene_004a771b:
        FMUL dword ptr [sceneConstant008fb0fc]
    scene_004a7721:
        FDIV dword ptr [sceneConstant008fb100]
    scene_004a7727:
        MOV dword ptr [ESP],EAX
    scene_004a772a:
        FDIV dword ptr [EBX + 0x738]
    scene_004a7730:
        FSTP dword ptr [ESP + 0x4]
    scene_004a7734:
        CALL sceneParameterOwner
    scene_004a7739:
        FLD dword ptr [EBX + 0x168]
    scene_004a773f:
        FMUL st(0), ST(0)
    scene_004a7741:
        ADD ESP,-0x8
    scene_004a7744:
        FLD dword ptr [EBX + 0x16c]
    scene_004a774a:
        FMUL st(0), ST(0)
    scene_004a774c:
        FADDP ST(1), ST(0)
    scene_004a774e:
        FLD dword ptr [EBX + 0x170]
    scene_004a7754:
        FMUL st(0), ST(0)
    scene_004a7756:
        FADDP ST(1), ST(0)
    scene_004a7758:
        FSQRT
    scene_004a775a:
        MOV EAX,dword ptr [EBX + 0x71c]
    scene_004a7760:
        MOV ECX,dword ptr [EBX + 0x724]
    scene_004a7766:
        FMUL dword ptr [sceneConstant008fb0f8]
    scene_004a776c:
        MOV dword ptr [ESP],EAX
    scene_004a776f:
        FDIV dword ptr [EBX + 0x720]
    scene_004a7775:
        FSTP dword ptr [ESP + 0x4]
    scene_004a7779:
        CALL sceneParameterOwner
    scene_004a777e:
        POP ECX
    scene_004a777f:
        POP EBX
    scene_004a7780:
        POP ESI
    scene_004a7781:
        POP EDI
    scene_004a7782:
        RET
