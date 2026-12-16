// Complete source004844fc from output/garage_vehicle_scene_and_fx_owners; garage_scene_source.py.
// Compiled calls/required mutable owners replace all absolute EXE dependencies.
    scene_004844fc:
        PUSH EDI
    scene_004844fd:
        PUSH ESI
    scene_004844fe:
        PUSH EBP
    scene_004844ff:
        PUSH EBX
    scene_00484500:
        SUB ESP,0x128
    scene_00484506:
        MOV EBX,ECX
    scene_00484508:
        XOR EAX,EAX
    scene_0048450a:
        CMP dword ptr [EBX + 0x1f0],0x0
    scene_00484511:
        JLE scene_00484546
    scene_00484513:
        LEA EDX,[EAX + EAX*0x1]
    scene_00484516:
        ADD EDX,EDX
    scene_00484518:
        SUB EDX,EAX
    scene_0048451a:
        LEA EDX,[EAX + EDX*0x4]
    scene_0048451d:
        LEA EDX,[EAX + EDX*0x4]
    scene_00484520:
        ADD EDX,EDX
    scene_00484522:
        ADD EDX,EDX
    scene_00484524:
        ADD EDX,EDX
    scene_00484526:
        MOV EDI,EAX
    scene_00484528:
        MOV ESI,EDX
    scene_0048452a:
        MOV ECX,ESI
    scene_0048452c:
        ADD ECX,dword ptr [EBX + 0x1f4]
    scene_00484532:
        CALL sceneInvalidateSegment
    scene_00484537:
        ADD ESI,0x1a8
    scene_0048453d:
        INC EDI
    scene_0048453e:
        CMP EDI,dword ptr [EBX + 0x1f0]
    scene_00484544:
        JL scene_0048452a
    scene_00484546:
        CALL scenePlaybackEnabled
    scene_0048454b:
        XOR EDX,EDX
    scene_0048454d:
        MOVZX EAX,AL
    scene_00484550:
        TEST EAX,EAX
    scene_00484552:
        JZ scene_004845eb
    scene_00484558:
        CMP dword ptr [EBX + 0x1f0],0x0
    scene_0048455f:
        JLE scene_00484921
    scene_00484565:
        LEA EAX,[EDX + EDX*0x1]
    scene_00484568:
        ADD EAX,EAX
    scene_0048456a:
        SUB EAX,EDX
    scene_0048456c:
        LEA EAX,[EDX + EAX*0x4]
    scene_0048456f:
        LEA EAX,[EDX + EAX*0x4]
    scene_00484572:
        ADD EAX,EAX
    scene_00484574:
        ADD EAX,EAX
    scene_00484576:
        ADD EAX,EAX
    scene_00484578:
        MOV EBP,EAX
    scene_0048457a:
        MOV ESI,EDX
    scene_0048457c:
        MOV EAX,dword ptr [EBX + 0x1f4]
    scene_00484582:
        LEA EDI,[EBP + EAX*0x1]
    scene_00484586:
        MOV ECX,EBX
    scene_00484588:
        MOV dword ptr [ESP],EAX
    scene_0048458b:
        LEA EAX,[EAX + EBP*0x1 + 0x40]
    scene_0048458f:
        MOV EDX,ESI
    scene_00484591:
        PUSH EAX
    scene_00484592:
        CALL sceneReplayTransform
    scene_00484597:
        MOV EDX,dword ptr [EBX + 0x22c]
    scene_0048459d:
        TEST EDX,EDX
    scene_0048459f:
        JL scene_004845bc
    scene_004845a1:
        LEA EAX,[EDX + EDX*0x1]
    scene_004845a4:
        ADD EAX,EAX
    scene_004845a6:
        SUB EAX,EDX
    scene_004845a8:
        LEA EAX,[EDX + EAX*0x4]
    scene_004845ab:
        LEA EAX,[EDX + EAX*0x4]
    scene_004845ae:
        ADD EAX,EAX
    scene_004845b0:
        ADD EAX,EAX
    scene_004845b2:
        ADD EAX,EAX
    scene_004845b4:
        ADD EAX,dword ptr [EBX + 0x1f4]
    scene_004845ba:
        JMP scene_004845be
    scene_004845bc:
        XOR EAX,EAX
    scene_004845be:
        CMP EDI,EAX
    scene_004845c0:
        JZ scene_00484bf9
    scene_004845c6:
        MOV EAX,dword ptr [EBX]
    scene_004845c8:
        MOV ECX,EBX
    scene_004845ca:
        PUSH EDI
    scene_004845cb:
        CALL dword ptr [EAX + 0x58]
    scene_004845ce:
        PUSH 0x0
    scene_004845d0:
        MOV ECX,EDI
    scene_004845d2:
        CALL sceneComposeSegment
    scene_004845d7:
        ADD EBP,0x1a8
    scene_004845dd:
        INC ESI
    scene_004845de:
        CMP ESI,dword ptr [EBX + 0x1f0]
    scene_004845e4:
        JL scene_0048457c
    scene_004845e6:
        JMP scene_00484921
    scene_004845eb:
        CMP dword ptr [EBX + 0x1f0],0x0
    scene_004845f2:
        JLE scene_00484921
    scene_004845f8:
        LEA EAX,[EDX + EDX*0x1]
    scene_004845fb:
        ADD EAX,EAX
    scene_004845fd:
        SUB EAX,EDX
    scene_004845ff:
        LEA EAX,[EDX + EAX*0x4]
    scene_00484602:
        LEA EAX,[EDX + EAX*0x4]
    scene_00484605:
        ADD EAX,EAX
    scene_00484607:
        ADD EAX,EAX
    scene_00484609:
        ADD EAX,EAX
    scene_0048460b:
        MOV EBP,EAX
    scene_0048460d:
        MOV dword ptr [ESP + 0x4],EDX
    scene_00484611:
        MOV EDI,dword ptr [EBX + 0x1f4]
    scene_00484617:
        LEA ESI,[EBP + EDI*0x1]
    scene_0048461b:
        LEA EDX,[EDI + EBP*0x1 + 0x40]
    scene_0048461f:
        MOV dword ptr [ESP],EDX
    scene_00484622:
        MOV ECX,ESI
    scene_00484624:
        PUSH dword ptr [EBX + 0x1c4]
    scene_0048462a:
        PUSH EDX
    scene_0048462b:
        CALL VehicleBodyTransform
    scene_00484630:
        FLD dword ptr [EBP + EDI*0x1 + 0x40]
    scene_00484634:
        MOV EAX,dword ptr [ESP]
    scene_00484637:
        FMUL dword ptr [EBP + EDI*0x1 + 0xa8]
    scene_0048463e:
        FLD dword ptr [EBP + EDI*0x1 + 0x4c]
    scene_00484642:
        FMUL dword ptr [EBP + EDI*0x1 + 0xac]
    scene_00484649:
        FADDP ST(1), ST(0)
    scene_0048464b:
        FLD dword ptr [EBP + EDI*0x1 + 0x58]
    scene_0048464f:
        FMUL dword ptr [EBP + EDI*0x1 + 0xb0]
    scene_00484656:
        FADDP ST(1), ST(0)
    scene_00484658:
        FSTP dword ptr [ESP + 0xf8]
    scene_0048465f:
        FLD dword ptr [EBP + EDI*0x1 + 0x40]
    scene_00484663:
        FMUL dword ptr [EBP + EDI*0x1 + 0xb4]
    scene_0048466a:
        FLD dword ptr [EBP + EDI*0x1 + 0x4c]
    scene_0048466e:
        FMUL dword ptr [EBP + EDI*0x1 + 0xb8]
    scene_00484675:
        FADDP ST(1), ST(0)
    scene_00484677:
        FLD dword ptr [EBP + EDI*0x1 + 0x58]
    scene_0048467b:
        FMUL dword ptr [EBP + EDI*0x1 + 0xbc]
    scene_00484682:
        FADDP ST(1), ST(0)
    scene_00484684:
        FSTP dword ptr [ESP + 0x104]
    scene_0048468b:
        FLD dword ptr [EBP + EDI*0x1 + 0x40]
    scene_0048468f:
        FMUL dword ptr [EBP + EDI*0x1 + 0xc0]
    scene_00484696:
        FLD dword ptr [EBP + EDI*0x1 + 0x4c]
    scene_0048469a:
        FMUL dword ptr [EBP + EDI*0x1 + 0xc4]
    scene_004846a1:
        FADDP ST(1), ST(0)
    scene_004846a3:
        FLD dword ptr [EBP + EDI*0x1 + 0x58]
    scene_004846a7:
        FMUL dword ptr [EBP + EDI*0x1 + 0xc8]
    scene_004846ae:
        FADDP ST(1), ST(0)
    scene_004846b0:
        FSTP dword ptr [ESP + 0x110]
    scene_004846b7:
        FLD dword ptr [EBP + EDI*0x1 + 0x40]
    scene_004846bb:
        FMUL dword ptr [EBP + EDI*0x1 + 0xcc]
    scene_004846c2:
        FADD dword ptr [EBP + EDI*0x1 + 0x64]
    scene_004846c6:
        FLD dword ptr [EBP + EDI*0x1 + 0x4c]
    scene_004846ca:
        FMUL dword ptr [EBP + EDI*0x1 + 0xd0]
    scene_004846d1:
        FADDP ST(1), ST(0)
    scene_004846d3:
        FLD dword ptr [EBP + EDI*0x1 + 0x58]
    scene_004846d7:
        FMUL dword ptr [EBP + EDI*0x1 + 0xd4]
    scene_004846de:
        FADDP ST(1), ST(0)
    scene_004846e0:
        FSTP dword ptr [ESP + 0x11c]
    scene_004846e7:
        FLD dword ptr [EBP + EDI*0x1 + 0x44]
    scene_004846eb:
        FMUL dword ptr [EBP + EDI*0x1 + 0xa8]
    scene_004846f2:
        FLD dword ptr [EBP + EDI*0x1 + 0x50]
    scene_004846f6:
        FMUL dword ptr [EBP + EDI*0x1 + 0xac]
    scene_004846fd:
        FADDP ST(1), ST(0)
    scene_004846ff:
        FLD dword ptr [EBP + EDI*0x1 + 0x5c]
    scene_00484703:
        FMUL dword ptr [EBP + EDI*0x1 + 0xb0]
    scene_0048470a:
        FADDP ST(1), ST(0)
    scene_0048470c:
        FSTP dword ptr [ESP + 0xfc]
    scene_00484713:
        FLD dword ptr [EBP + EDI*0x1 + 0x44]
    scene_00484717:
        FMUL dword ptr [EBP + EDI*0x1 + 0xb4]
    scene_0048471e:
        FLD dword ptr [EBP + EDI*0x1 + 0x50]
    scene_00484722:
        FMUL dword ptr [EBP + EDI*0x1 + 0xb8]
    scene_00484729:
        FADDP ST(1), ST(0)
    scene_0048472b:
        FLD dword ptr [EBP + EDI*0x1 + 0x5c]
    scene_0048472f:
        FMUL dword ptr [EBP + EDI*0x1 + 0xbc]
    scene_00484736:
        FADDP ST(1), ST(0)
    scene_00484738:
        FSTP dword ptr [ESP + 0x108]
    scene_0048473f:
        FLD dword ptr [EBP + EDI*0x1 + 0x44]
    scene_00484743:
        FMUL dword ptr [EBP + EDI*0x1 + 0xc0]
    scene_0048474a:
        FLD dword ptr [EBP + EDI*0x1 + 0x50]
    scene_0048474e:
        FMUL dword ptr [EBP + EDI*0x1 + 0xc4]
    scene_00484755:
        FADDP ST(1), ST(0)
    scene_00484757:
        FLD dword ptr [EBP + EDI*0x1 + 0x5c]
    scene_0048475b:
        FMUL dword ptr [EBP + EDI*0x1 + 0xc8]
    scene_00484762:
        FADDP ST(1), ST(0)
    scene_00484764:
        FSTP dword ptr [ESP + 0x114]
    scene_0048476b:
        FLD dword ptr [EBP + EDI*0x1 + 0x44]
    scene_0048476f:
        FMUL dword ptr [EBP + EDI*0x1 + 0xcc]
    scene_00484776:
        FADD dword ptr [EBP + EDI*0x1 + 0x68]
    scene_0048477a:
        FLD dword ptr [EBP + EDI*0x1 + 0x50]
    scene_0048477e:
        FMUL dword ptr [EBP + EDI*0x1 + 0xd0]
    scene_00484785:
        FADDP ST(1), ST(0)
    scene_00484787:
        FLD dword ptr [EBP + EDI*0x1 + 0x5c]
    scene_0048478b:
        FMUL dword ptr [EBP + EDI*0x1 + 0xd4]
    scene_00484792:
        FADDP ST(1), ST(0)
    scene_00484794:
        FSTP dword ptr [ESP + 0x120]
    scene_0048479b:
        FLD dword ptr [EBP + EDI*0x1 + 0x48]
    scene_0048479f:
        FMUL dword ptr [EBP + EDI*0x1 + 0xa8]
    scene_004847a6:
        FLD dword ptr [EBP + EDI*0x1 + 0x54]
    scene_004847aa:
        FMUL dword ptr [EBP + EDI*0x1 + 0xac]
    scene_004847b1:
        FADDP ST(1), ST(0)
    scene_004847b3:
        FLD dword ptr [EBP + EDI*0x1 + 0x60]
    scene_004847b7:
        FMUL dword ptr [EBP + EDI*0x1 + 0xb0]
    scene_004847be:
        FADDP ST(1), ST(0)
    scene_004847c0:
        FSTP dword ptr [ESP + 0x100]
    scene_004847c7:
        FLD dword ptr [EBP + EDI*0x1 + 0x48]
    scene_004847cb:
        FMUL dword ptr [EBP + EDI*0x1 + 0xb4]
    scene_004847d2:
        FLD dword ptr [EBP + EDI*0x1 + 0x54]
    scene_004847d6:
        FMUL dword ptr [EBP + EDI*0x1 + 0xb8]
    scene_004847dd:
        FADDP ST(1), ST(0)
    scene_004847df:
        FLD dword ptr [EBP + EDI*0x1 + 0x60]
    scene_004847e3:
        FMUL dword ptr [EBP + EDI*0x1 + 0xbc]
    scene_004847ea:
        FADDP ST(1), ST(0)
    scene_004847ec:
        FSTP dword ptr [ESP + 0x10c]
    scene_004847f3:
        FLD dword ptr [EBP + EDI*0x1 + 0x48]
    scene_004847f7:
        FMUL dword ptr [EBP + EDI*0x1 + 0xc0]
    scene_004847fe:
        FLD dword ptr [EBP + EDI*0x1 + 0x54]
    scene_00484802:
        FMUL dword ptr [EBP + EDI*0x1 + 0xc4]
    scene_00484809:
        FADDP ST(1), ST(0)
    scene_0048480b:
        FLD dword ptr [EBP + EDI*0x1 + 0x60]
    scene_0048480f:
        FMUL dword ptr [EBP + EDI*0x1 + 0xc8]
    scene_00484816:
        FADDP ST(1), ST(0)
    scene_00484818:
        FSTP dword ptr [ESP + 0x118]
    scene_0048481f:
        FLD dword ptr [EBP + EDI*0x1 + 0x48]
    scene_00484823:
        FMUL dword ptr [EBP + EDI*0x1 + 0xcc]
    scene_0048482a:
        FADD dword ptr [EBP + EDI*0x1 + 0x6c]
    scene_0048482e:
        FLD dword ptr [EBP + EDI*0x1 + 0x54]
    scene_00484832:
        FMUL dword ptr [EBP + EDI*0x1 + 0xd0]
    scene_00484839:
        FADDP ST(1), ST(0)
    scene_0048483b:
        FLD dword ptr [EBP + EDI*0x1 + 0x60]
    scene_0048483f:
        FMUL dword ptr [EBP + EDI*0x1 + 0xd4]
    scene_00484846:
        FADDP ST(1), ST(0)
    scene_00484848:
        FSTP dword ptr [ESP + 0x124]
    scene_0048484f:
        MOV EDX,dword ptr [ESP + 0xf8]
    scene_00484856:
        MOV dword ptr [EAX],EDX
    scene_00484858:
        MOV EDX,dword ptr [ESP + 0xfc]
    scene_0048485f:
        MOV dword ptr [EAX + 0x4],EDX
    scene_00484862:
        MOV EDX,dword ptr [ESP + 0x100]
    scene_00484869:
        MOV dword ptr [EAX + 0x8],EDX
    scene_0048486c:
        MOV EDX,dword ptr [ESP + 0x104]
    scene_00484873:
        MOV dword ptr [EAX + 0xc],EDX
    scene_00484876:
        MOV EDX,dword ptr [ESP + 0x108]
    scene_0048487d:
        MOV dword ptr [EAX + 0x10],EDX
    scene_00484880:
        MOV EDX,dword ptr [ESP + 0x10c]
    scene_00484887:
        MOV dword ptr [EAX + 0x14],EDX
    scene_0048488a:
        MOV EDX,dword ptr [ESP + 0x110]
    scene_00484891:
        MOV dword ptr [EAX + 0x18],EDX
    scene_00484894:
        MOV EDX,dword ptr [ESP + 0x114]
    scene_0048489b:
        MOV dword ptr [EAX + 0x1c],EDX
    scene_0048489e:
        MOV EDX,dword ptr [ESP + 0x118]
    scene_004848a5:
        MOV dword ptr [EAX + 0x20],EDX
    scene_004848a8:
        MOV EDX,dword ptr [ESP + 0x11c]
    scene_004848af:
        MOV dword ptr [EAX + 0x24],EDX
    scene_004848b2:
        MOV EDX,dword ptr [ESP + 0x120]
    scene_004848b9:
        MOV dword ptr [EAX + 0x28],EDX
    scene_004848bc:
        MOV EDX,dword ptr [ESP + 0x124]
    scene_004848c3:
        MOV dword ptr [EAX + 0x2c],EDX
    scene_004848c6:
        MOV EAX,dword ptr [EBX + 0x22c]
    scene_004848cc:
        TEST EAX,EAX
    scene_004848ce:
        JL scene_004848eb
    scene_004848d0:
        LEA EDX,[EAX + EAX*0x1]
    scene_004848d3:
        ADD EDX,EDX
    scene_004848d5:
        SUB EDX,EAX
    scene_004848d7:
        LEA EDX,[EAX + EDX*0x4]
    scene_004848da:
        LEA EDX,[EAX + EDX*0x4]
    scene_004848dd:
        ADD EDX,EDX
    scene_004848df:
        ADD EDX,EDX
    scene_004848e1:
        ADD EDX,EDX
    scene_004848e3:
        ADD EDX,dword ptr [EBX + 0x1f4]
    scene_004848e9:
        JMP scene_004848ed
    scene_004848eb:
        XOR EDX,EDX
    scene_004848ed:
        CMP ESI,EDX
    scene_004848ef:
        JZ scene_00484fc7
    scene_004848f5:
        MOV EDX,dword ptr [EBX]
    scene_004848f7:
        MOV ECX,EBX
    scene_004848f9:
        PUSH ESI
    scene_004848fa:
        CALL dword ptr [EDX + 0x58]
    scene_004848fd:
        PUSH 0x0
    scene_004848ff:
        MOV ECX,ESI
    scene_00484901:
        CALL sceneComposeSegment
    scene_00484906:
        ADD EBP,0x1a8
    scene_0048490c:
        MOV EDX,dword ptr [ESP + 0x4]
    scene_00484910:
        INC EDX
    scene_00484911:
        MOV dword ptr [ESP + 0x4],EDX
    scene_00484915:
        CMP EDX,dword ptr [EBX + 0x1f0]
    scene_0048491b:
        JL scene_00484611
    scene_00484921:
        MOV EAX,dword ptr [EBX]
    scene_00484923:
        MOV ECX,EBX
    scene_00484925:
        CALL dword ptr [EAX + 0x50]
    scene_00484928:
        XOR ECX,ECX
    scene_0048492a:
        MOV EAX,dword ptr [EBX + 0x1f0]
    scene_00484930:
        TEST EAX,EAX
    scene_00484932:
        JLE scene_00484b97
    scene_00484938:
        LEA EDX,[ECX + ECX*0x1]
    scene_0048493b:
        ADD EDX,EDX
    scene_0048493d:
        SUB EDX,ECX
    scene_0048493f:
        LEA EDX,[ECX + EDX*0x4]
    scene_00484942:
        LEA EDX,[ECX + EDX*0x4]
    scene_00484945:
        ADD EDX,EDX
    scene_00484947:
        ADD EDX,EDX
    scene_00484949:
        ADD EDX,EDX
    scene_0048494b:
        MOV ESI,dword ptr [EBX + 0x1f4]
    scene_00484951:
        MOVZX EDI,byte ptr [EDX + ESI*0x1 + 0x74]
    scene_00484956:
        TEST EDI,EDI
    scene_00484958:
        JNZ scene_00484b88
    scene_0048495e:
        MOV EAX,dword ptr [EDX + ESI*0x1 + 0x70]
    scene_00484962:
        FLD dword ptr [EAX + 0x1c]
    scene_00484965:
        FLD dword ptr [EDX + ESI*0x1 + 0x10]
    scene_00484969:
        FLD ST(1)
    scene_0048496b:
        FMUL st(0), ST(1)
    scene_0048496d:
        FLD dword ptr [EAX + 0x28]
    scene_00484970:
        FLD ST(0)
    scene_00484972:
        FLD dword ptr [EDX + ESI*0x1 + 0x14]
    scene_00484976:
        FMUL ST(1), ST(0)
    scene_00484978:
        FXCH ST(1)
    scene_0048497a:
        FADDP ST(3), ST(0)
    scene_0048497c:
        FLD dword ptr [EAX + 0x34]
    scene_0048497f:
        FLD ST(0)
    scene_00484981:
        FLD ST(1)
    scene_00484983:
        FXCH ST(1)
    scene_00484985:
        FMUL dword ptr [EDX + ESI*0x1 + 0x18]
    scene_00484989:
        FADDP ST(5), ST(0)
    scene_0048498b:
        FLD ST(3)
    scene_0048498d:
        FXCH ST(5)
    scene_0048498f:
        FSTP dword ptr [ESP + 0xc8]
    scene_00484996:
        FLD ST(6)
    scene_00484998:
        MOV EDI,dword ptr [ESP + 0xc8]
    scene_0048499f:
        FMUL dword ptr [EDX + ESI*0x1 + 0x1c]
    scene_004849a3:
        FXCH ST(5)
    scene_004849a5:
        FMUL dword ptr [EDX + ESI*0x1 + 0x20]
    scene_004849a9:
        FADDP ST(5), ST(0)
    scene_004849ab:
        FLD ST(1)
    scene_004849ad:
        FMUL dword ptr [EDX + ESI*0x1 + 0x24]
    scene_004849b1:
        FADDP ST(5), ST(0)
    scene_004849b3:
        FLD ST(6)
    scene_004849b5:
        FXCH ST(5)
    scene_004849b7:
        FSTP dword ptr [ESP + 0xd4]
    scene_004849be:
        FLD ST(3)
    scene_004849c0:
        FXCH ST(5)
    scene_004849c2:
        FMUL dword ptr [EDX + ESI*0x1 + 0x28]
    scene_004849c6:
        FXCH ST(5)
    scene_004849c8:
        FMUL dword ptr [EDX + ESI*0x1 + 0x2c]
    scene_004849cc:
        FADDP ST(5), ST(0)
    scene_004849ce:
        FLD dword ptr [EDX + ESI*0x1 + 0x30]
    scene_004849d2:
        FMUL ST(1), ST(0)
    scene_004849d4:
        FXCH ST(1)
    scene_004849d6:
        FADDP ST(5), ST(0)
    scene_004849d8:
        FXCH ST(4)
    scene_004849da:
        FSTP dword ptr [ESP + 0xe0]
    scene_004849e1:
        FLD dword ptr [EDX + ESI*0x1 + 0x34]
    scene_004849e5:
        FMUL ST(6), ST(0)
    scene_004849e7:
        FXCH ST(6)
    scene_004849e9:
        FADD dword ptr [EAX + 0x40]
    scene_004849ec:
        FXCH ST(3)
    scene_004849ee:
        FMUL dword ptr [EDX + ESI*0x1 + 0x38]
    scene_004849f2:
        FADDP ST(3), ST(0)
    scene_004849f4:
        FMUL dword ptr [EDX + ESI*0x1 + 0x3c]
    scene_004849f8:
        FADDP ST(2), ST(0)
    scene_004849fa:
        FXCH ST(1)
    scene_004849fc:
        FSTP dword ptr [ESP + 0xec]
    scene_00484a03:
        FLD dword ptr [EAX + 0x20]
    scene_00484a06:
        FLD ST(0)
    scene_00484a08:
        FMULP ST(4), ST(0)
    scene_00484a0a:
        FLD dword ptr [EAX + 0x2c]
    scene_00484a0d:
        FLD ST(0)
    scene_00484a0f:
        FMULP ST(3), ST(0)
    scene_00484a11:
        FXCH ST(2)
    scene_00484a13:
        FADDP ST(4), ST(0)
    scene_00484a15:
        FLD ST(1)
    scene_00484a17:
        FLD dword ptr [EAX + 0x38]
    scene_00484a1a:
        FLD ST(0)
    scene_00484a1c:
        FMUL dword ptr [EDX + ESI*0x1 + 0x18]
    scene_00484a20:
        FADDP ST(6), ST(0)
    scene_00484a22:
        FLD ST(3)
    scene_00484a24:
        FXCH ST(6)
    scene_00484a26:
        FSTP dword ptr [ESP + 0xcc]
    scene_00484a2d:
        FLD ST(2)
    scene_00484a2f:
        FMUL dword ptr [EDX + ESI*0x1 + 0x1c]
    scene_00484a33:
        FXCH ST(6)
    scene_00484a35:
        FMUL dword ptr [EDX + ESI*0x1 + 0x20]
    scene_00484a39:
        FADDP ST(6), ST(0)
    scene_00484a3b:
        FLD ST(0)
    scene_00484a3d:
        FMUL dword ptr [EDX + ESI*0x1 + 0x24]
    scene_00484a41:
        FADDP ST(6), ST(0)
    scene_00484a43:
        FLD ST(2)
    scene_00484a45:
        FXCH ST(6)
    scene_00484a47:
        FSTP dword ptr [ESP + 0xd8]
    scene_00484a4e:
        FXCH ST(2)
    scene_00484a50:
        FMUL st(0), ST(6)
    scene_00484a52:
        FXCH ST(5)
    scene_00484a54:
        FMUL dword ptr [EDX + ESI*0x1 + 0x28]
    scene_00484a58:
        FLD dword ptr [EDX + ESI*0x1 + 0x2c]
    scene_00484a5c:
        FMUL ST(2), ST(0)
    scene_00484a5e:
        FXCH ST(2)
    scene_00484a60:
        FADDP ST(1), ST(0)
    scene_00484a62:
        FLD ST(2)
    scene_00484a64:
        FMUL st(0), ST(5)
    scene_00484a66:
        FADDP ST(1), ST(0)
    scene_00484a68:
        FSTP dword ptr [ESP + 0xe4]
    scene_00484a6f:
        FXCH ST(4)
    scene_00484a71:
        FADD dword ptr [EAX + 0x44]
    scene_00484a74:
        FXCH ST(2)
    scene_00484a76:
        FMUL dword ptr [EDX + ESI*0x1 + 0x38]
    scene_00484a7a:
        FADDP ST(2), ST(0)
    scene_00484a7c:
        FMUL dword ptr [EDX + ESI*0x1 + 0x3c]
    scene_00484a80:
        FADDP ST(1), ST(0)
    scene_00484a82:
        FSTP dword ptr [ESP + 0xf0]
    scene_00484a89:
        FLD dword ptr [EAX + 0x24]
    scene_00484a8c:
        FLD dword ptr [EAX + 0x30]
    scene_00484a8f:
        FMUL ST(3), ST(0)
    scene_00484a91:
        FLD dword ptr [EDX + ESI*0x1 + 0x10]
    scene_00484a95:
        FMUL st(0), ST(2)
    scene_00484a97:
        FLD dword ptr [EDX + ESI*0x1 + 0x14]
    scene_00484a9b:
        FMUL st(0), ST(2)
    scene_00484a9d:
        FADDP ST(1), ST(0)
    scene_00484a9f:
        FLD dword ptr [EAX + 0x3c]
    scene_00484aa2:
        FMUL ST(4), ST(0)
    scene_00484aa4:
        FLD dword ptr [EDX + ESI*0x1 + 0x18]
    scene_00484aa8:
        FMUL st(0), ST(1)
    scene_00484aaa:
        FADDP ST(2), ST(0)
    scene_00484aac:
        FXCH ST(1)
    scene_00484aae:
        FSTP dword ptr [ESP + 0xd0]
    scene_00484ab5:
        FLD dword ptr [EDX + ESI*0x1 + 0x1c]
    scene_00484ab9:
        FMUL st(0), ST(3)
    scene_00484abb:
        FLD dword ptr [EDX + ESI*0x1 + 0x20]
    scene_00484abf:
        FMUL st(0), ST(3)
    scene_00484ac1:
        FADDP ST(1), ST(0)
    scene_00484ac3:
        FLD dword ptr [EDX + ESI*0x1 + 0x24]
    scene_00484ac7:
        FMUL st(0), ST(2)
    scene_00484ac9:
        FADDP ST(1), ST(0)
    scene_00484acb:
        FSTP dword ptr [ESP + 0xdc]
    scene_00484ad2:
        FLD dword ptr [EDX + ESI*0x1 + 0x28]
    scene_00484ad6:
        FMUL st(0), ST(3)
    scene_00484ad8:
        FADDP ST(5), ST(0)
    scene_00484ada:
        FXCH ST(3)
    scene_00484adc:
        FADDP ST(4), ST(0)
    scene_00484ade:
        FXCH ST(3)
    scene_00484ae0:
        FSTP dword ptr [ESP + 0xe8]
    scene_00484ae7:
        FMULP ST(3), ST(0)
    scene_00484ae9:
        FXCH ST(2)
    scene_00484aeb:
        FADD dword ptr [EAX + 0x48]
    scene_00484aee:
        MOV EAX,dword ptr [ESP + 0xcc]
    scene_00484af5:
        FXCH ST(1)
    scene_00484af7:
        FMUL dword ptr [EDX + ESI*0x1 + 0x38]
    scene_00484afb:
        FADDP ST(1), ST(0)
    scene_00484afd:
        FXCH ST(1)
    scene_00484aff:
        FMUL dword ptr [EDX + ESI*0x1 + 0x3c]
    scene_00484b03:
        FADDP ST(1), ST(0)
    scene_00484b05:
        FSTP dword ptr [ESP + 0xf4]
    scene_00484b0c:
        MOV dword ptr [EDX + ESI*0x1 + 0x40],EDI
    scene_00484b10:
        MOV dword ptr [EDX + ESI*0x1 + 0x44],EAX
    scene_00484b14:
        MOV EAX,dword ptr [ESP + 0xd0]
    scene_00484b1b:
        MOV dword ptr [EDX + ESI*0x1 + 0x48],EAX
    scene_00484b1f:
        MOV EAX,dword ptr [ESP + 0xd4]
    scene_00484b26:
        MOV dword ptr [EDX + ESI*0x1 + 0x4c],EAX
    scene_00484b2a:
        MOV EAX,dword ptr [ESP + 0xd8]
    scene_00484b31:
        MOV dword ptr [EDX + ESI*0x1 + 0x50],EAX
    scene_00484b35:
        MOV EAX,dword ptr [ESP + 0xdc]
    scene_00484b3c:
        MOV dword ptr [EDX + ESI*0x1 + 0x54],EAX
    scene_00484b40:
        MOV EAX,dword ptr [ESP + 0xe0]
    scene_00484b47:
        MOV dword ptr [EDX + ESI*0x1 + 0x58],EAX
    scene_00484b4b:
        MOV EAX,dword ptr [ESP + 0xe4]
    scene_00484b52:
        MOV dword ptr [EDX + ESI*0x1 + 0x5c],EAX
    scene_00484b56:
        MOV EAX,dword ptr [ESP + 0xe8]
    scene_00484b5d:
        MOV dword ptr [EDX + ESI*0x1 + 0x60],EAX
    scene_00484b61:
        MOV EAX,dword ptr [ESP + 0xec]
    scene_00484b68:
        MOV dword ptr [EDX + ESI*0x1 + 0x64],EAX
    scene_00484b6c:
        MOV EAX,dword ptr [ESP + 0xf0]
    scene_00484b73:
        MOV dword ptr [EDX + ESI*0x1 + 0x68],EAX
    scene_00484b77:
        MOV EAX,dword ptr [ESP + 0xf4]
    scene_00484b7e:
        MOV dword ptr [EDX + ESI*0x1 + 0x6c],EAX
    scene_00484b82:
        MOV EAX,dword ptr [EBX + 0x1f0]
    scene_00484b88:
        ADD EDX,0x1a8
    scene_00484b8e:
        INC ECX
    scene_00484b8f:
        CMP ECX,EAX
    scene_00484b91:
        JL scene_0048494b
    scene_00484b97:
        MOV ECX,dword ptr [EBX + 0x230]
    scene_00484b9d:
        TEST ECX,ECX
    scene_00484b9f:
        JZ scene_00484fbc
    scene_00484ba5:
        XOR EDX,EDX
    scene_00484ba7:
        TEST EAX,EAX
    scene_00484ba9:
        JLE scene_00484d51
    scene_00484baf:
        LEA EAX,[EDX + EDX*0x1]
    scene_00484bb2:
        ADD EAX,EAX
    scene_00484bb4:
        SUB EAX,EDX
    scene_00484bb6:
        LEA EAX,[EDX + EAX*0x4]
    scene_00484bb9:
        LEA EAX,[EDX + EAX*0x4]
    scene_00484bbc:
        ADD EAX,EAX
    scene_00484bbe:
        ADD EAX,EAX
    scene_00484bc0:
        ADD EAX,EAX
    scene_00484bc2:
        MOV EBP,EAX
    scene_00484bc4:
        MOV ESI,EDX
    scene_00484bc6:
        JMP scene_00484bce
    scene_00484bc8:
        MOV ECX,dword ptr [EBX + 0x230]
    scene_00484bce:
        MOV EDX,dword ptr [EBX + 0x1f4]
    scene_00484bd4:
        LEA EDI,[EDX + EBP*0x1 + 0x40]
    scene_00484bd8:
        MOV EAX,dword ptr [ECX]
    scene_00484bda:
        PUSH EDI
    scene_00484bdb:
        PUSH dword ptr [EBP + EDX*0x1 + 0x1a4]
    scene_00484be2:
        CALL dword ptr [EAX + 0x24]
    scene_00484be5:
        ADD EBP,0x1a8
    scene_00484beb:
        INC ESI
    scene_00484bec:
        CMP ESI,dword ptr [EBX + 0x1f0]
    scene_00484bf2:
        JL scene_00484bc8
    scene_00484bf4:
        JMP scene_00484d51
    scene_00484bf9:
        MOV EAX,dword ptr [ESP]
    scene_00484bfc:
        FLD dword ptr [EBP + EAX*0x1 + 0x40]
    scene_00484c00:
        FMUL dword ptr [EBX + 0x198]
    scene_00484c06:
        FADD dword ptr [EBP + EAX*0x1 + 0x64]
    scene_00484c0a:
        FLD dword ptr [EBP + EAX*0x1 + 0x4c]
    scene_00484c0e:
        FMUL dword ptr [EBX + 0x19c]
    scene_00484c14:
        FADDP ST(1), ST(0)
    scene_00484c16:
        FLD dword ptr [EBP + EAX*0x1 + 0x58]
    scene_00484c1a:
        FMUL dword ptr [EBX + 0x1a0]
    scene_00484c20:
        FADDP ST(1), ST(0)
    scene_00484c22:
        FSTP dword ptr [ESP + 0xa4]
    scene_00484c29:
        FLD dword ptr [EBP + EAX*0x1 + 0x44]
    scene_00484c2d:
        FMUL dword ptr [EBX + 0x198]
    scene_00484c33:
        FADD dword ptr [EBP + EAX*0x1 + 0x68]
    scene_00484c37:
        FLD dword ptr [EBP + EAX*0x1 + 0x50]
    scene_00484c3b:
        FMUL dword ptr [EBX + 0x19c]
    scene_00484c41:
        FADDP ST(1), ST(0)
    scene_00484c43:
        FLD dword ptr [EBP + EAX*0x1 + 0x5c]
    scene_00484c47:
        FMUL dword ptr [EBX + 0x1a0]
    scene_00484c4d:
        FADDP ST(1), ST(0)
    scene_00484c4f:
        FSTP dword ptr [ESP + 0xa8]
    scene_00484c56:
        FLD dword ptr [EBP + EAX*0x1 + 0x48]
    scene_00484c5a:
        FMUL dword ptr [EBX + 0x198]
    scene_00484c60:
        FADD dword ptr [EBP + EAX*0x1 + 0x6c]
    scene_00484c64:
        FLD dword ptr [EBP + EAX*0x1 + 0x54]
    scene_00484c68:
        FMUL dword ptr [EBX + 0x19c]
    scene_00484c6e:
        FADDP ST(1), ST(0)
    scene_00484c70:
        FLD dword ptr [EBP + EAX*0x1 + 0x60]
    scene_00484c74:
        FMUL dword ptr [EBX + 0x1a0]
    scene_00484c7a:
        FADDP ST(1), ST(0)
    scene_00484c7c:
        FSTP dword ptr [ESP + 0xac]
    scene_00484c83:
        MOV EDX,dword ptr [ESP + 0xa4]
    scene_00484c8a:
        MOV dword ptr [EBX + 0x180],EDX
    scene_00484c90:
        MOV EDX,dword ptr [ESP + 0xa8]
    scene_00484c97:
        MOV dword ptr [EBX + 0x184],EDX
    scene_00484c9d:
        MOV EDX,dword ptr [ESP + 0xac]
    scene_00484ca4:
        MOV dword ptr [EBX + 0x188],EDX
    scene_00484caa:
        FLD dword ptr [EBP + EAX*0x1 + 0x40]
    scene_00484cae:
        FMUL dword ptr [EBX + 0x1a4]
    scene_00484cb4:
        FLD dword ptr [EBP + EAX*0x1 + 0x4c]
    scene_00484cb8:
        FMUL dword ptr [EBX + 0x1a8]
    scene_00484cbe:
        FADDP ST(1), ST(0)
    scene_00484cc0:
        FLD dword ptr [EBP + EAX*0x1 + 0x58]
    scene_00484cc4:
        FMUL dword ptr [EBX + 0x1ac]
    scene_00484cca:
        FADDP ST(1), ST(0)
    scene_00484ccc:
        FSTP dword ptr [ESP + 0x98]
    scene_00484cd3:
        FLD dword ptr [EBP + EAX*0x1 + 0x44]
    scene_00484cd7:
        FMUL dword ptr [EBX + 0x1a4]
    scene_00484cdd:
        FLD dword ptr [EBP + EAX*0x1 + 0x50]
    scene_00484ce1:
        FMUL dword ptr [EBX + 0x1a8]
    scene_00484ce7:
        FADDP ST(1), ST(0)
    scene_00484ce9:
        FLD dword ptr [EBP + EAX*0x1 + 0x5c]
    scene_00484ced:
        FMUL dword ptr [EBX + 0x1ac]
    scene_00484cf3:
        FADDP ST(1), ST(0)
    scene_00484cf5:
        FSTP dword ptr [ESP + 0x9c]
    scene_00484cfc:
        FLD dword ptr [EBP + EAX*0x1 + 0x48]
    scene_00484d00:
        FMUL dword ptr [EBX + 0x1a4]
    scene_00484d06:
        FLD dword ptr [EBP + EAX*0x1 + 0x54]
    scene_00484d0a:
        FMUL dword ptr [EBX + 0x1a8]
    scene_00484d10:
        FADDP ST(1), ST(0)
    scene_00484d12:
        FLD dword ptr [EBP + EAX*0x1 + 0x60]
    scene_00484d16:
        FMUL dword ptr [EBX + 0x1ac]
    scene_00484d1c:
        FADDP ST(1), ST(0)
    scene_00484d1e:
        FSTP dword ptr [ESP + 0xa0]
    scene_00484d25:
        MOV EAX,dword ptr [ESP + 0x98]
    scene_00484d2c:
        MOV dword ptr [EBX + 0x18c],EAX
    scene_00484d32:
        MOV EAX,dword ptr [ESP + 0x9c]
    scene_00484d39:
        MOV dword ptr [EBX + 0x190],EAX
    scene_00484d3f:
        MOV EAX,dword ptr [ESP + 0xa0]
    scene_00484d46:
        MOV dword ptr [EBX + 0x194],EAX
    scene_00484d4c:
        JMP scene_004845c6
    scene_00484d51:
        MOVZX EAX,byte ptr [EBX + 0x5]
    scene_00484d55:
        TEST EAX,EAX
    scene_00484d57:
        JZ scene_00484fbc
    scene_00484d5d:
        MOV ECX,dword ptr [EBX + 0x230]
    scene_00484d63:
        MOV EAX,dword ptr [ECX]
    scene_00484d65:
        LEA EDX,[ESP + 0x8c]
    scene_00484d6c:
        PUSH EDX
    scene_00484d6d:
        CALL dword ptr [EAX + 0x28]
    scene_00484d70:
        MOVZX EAX,AL
    scene_00484d73:
        TEST EAX,EAX
    scene_00484d75:
        JZ scene_00484faf
    scene_00484d7b:
        CALL sceneCurrentMode
    scene_00484d86:
        CMP EAX,0x1
    scene_00484d89:
        JZ scene_00484e5d
    scene_00484d8f:
        XOR EAX,EAX
    scene_00484d91:
        MOV dword ptr [ESP + 0x8],EAX
    scene_00484d95:
        MOV dword ptr [ESP + 0xc],EAX
    scene_00484d99:
        MOV dword ptr [ESP + 0x10],EAX
    scene_00484d9d:
        MOV dword ptr [ESP + 0x14],EAX
    scene_00484da1:
        MOV dword ptr [ESP + 0x18],EAX
    scene_00484da5:
        MOV dword ptr [ESP + 0x1c],EAX
    scene_00484da9:
        MOV dword ptr [ESP + 0x20],EAX
    scene_00484dad:
        MOV dword ptr [ESP + 0x24],EAX
    scene_00484db1:
        MOV dword ptr [ESP + 0x28],EAX
    scene_00484db5:
        MOV dword ptr [ESP + 0x2c],EAX
    scene_00484db9:
        MOV dword ptr [ESP + 0x30],EAX
    scene_00484dbd:
        MOV dword ptr [ESP + 0x34],EAX
    scene_00484dc1:
        MOV dword ptr [ESP + 0x38],EAX
    scene_00484dc5:
        MOV dword ptr [ESP + 0x3c],EAX
    scene_00484dc9:
        MOV dword ptr [ESP + 0x40],EAX
    scene_00484dcd:
        MOV dword ptr [ESP + 0x44],EAX
    scene_00484dd1:
        MOV dword ptr [ESP + 0x48],EAX
    scene_00484dd5:
        MOV dword ptr [ESP + 0x4c],EAX
    scene_00484dd9:
        MOV dword ptr [ESP + 0x50],EAX
    scene_00484ddd:
        MOV dword ptr [ESP + 0x54],EAX
    scene_00484de1:
        MOV dword ptr [ESP + 0x58],EAX
    scene_00484de5:
        MOV dword ptr [ESP + 0x5c],EAX
    scene_00484de9:
        MOV dword ptr [ESP + 0x60],EAX
    scene_00484ded:
        MOV dword ptr [ESP + 0x64],EAX
    scene_00484df1:
        MOV dword ptr [ESP + 0x68],EAX
    scene_00484df5:
        MOV dword ptr [ESP + 0x6c],EAX
    scene_00484df9:
        MOV dword ptr [ESP + 0x70],EAX
    scene_00484dfd:
        MOV EAX,0x3f800000
    scene_00484e02:
        MOV EDX,0x3f000000
    scene_00484e07:
        MOV dword ptr [ESP + 0x80],EAX
    scene_00484e0e:
        MOV dword ptr [ESP + 0x84],EAX
    scene_00484e15:
        MOV dword ptr [ESP + 0x88],EAX
    scene_00484e1c:
        MOV dword ptr [ESP + 0x8],0x3f800000
    scene_00484e24:
        MOV dword ptr [ESP + 0xc],0x3f800000
    scene_00484e2c:
        MOV dword ptr [ESP + 0x10],0x3f800000
    scene_00484e34:
        MOV dword ptr [ESP + 0x74],EDX
    scene_00484e38:
        MOV dword ptr [ESP + 0x78],EDX
    scene_00484e3c:
        MOV dword ptr [ESP + 0x7c],EDX
    scene_00484e40:
        MOV dword ptr [ESP + 0x14],0x3f000000
    scene_00484e48:
        MOV dword ptr [ESP + 0x18],0x3f000000
    scene_00484e50:
        MOV dword ptr [ESP + 0x1c],0x3f000000
    scene_00484e58:
        JMP scene_00484f81
    scene_00484e5d:
        LEA ECX,[ESP + 0x8c]
    scene_00484e64:
        LEA EDX,[ESP + 0x8]
    scene_00484e68:
        CALL sceneQueryLighting
    scene_00484e6d:
        FLD dword ptr [sceneConstant008fab14]
    scene_00484e73:
        FLD dword ptr [ESP + 0x8]
    scene_00484e77:
        FMUL st(0), ST(1)
    scene_00484e79:
        FSTP dword ptr [ESP + 0x8]
    scene_00484e7d:
        FLD dword ptr [ESP + 0xc]
    scene_00484e81:
        FMUL st(0), ST(1)
    scene_00484e83:
        FSTP dword ptr [ESP + 0xc]
    scene_00484e87:
        FLD dword ptr [ESP + 0x10]
    scene_00484e8b:
        FMUL st(0), ST(1)
    scene_00484e8d:
        FSTP dword ptr [ESP + 0x10]
    scene_00484e91:
        FLD dword ptr [ESP + 0x14]
    scene_00484e95:
        FMUL st(0), ST(1)
    scene_00484e97:
        FSTP dword ptr [ESP + 0x14]
    scene_00484e9b:
        FLD dword ptr [ESP + 0x18]
    scene_00484e9f:
        FMUL st(0), ST(1)
    scene_00484ea1:
        FSTP dword ptr [ESP + 0x18]
    scene_00484ea5:
        FLD dword ptr [ESP + 0x1c]
    scene_00484ea9:
        FMUL st(0), ST(1)
    scene_00484eab:
        FSTP dword ptr [ESP + 0x1c]
    scene_00484eaf:
        FLD dword ptr [ESP + 0x20]
    scene_00484eb3:
        FMUL st(0), ST(1)
    scene_00484eb5:
        FSTP dword ptr [ESP + 0x20]
    scene_00484eb9:
        FLD dword ptr [ESP + 0x24]
    scene_00484ebd:
        FMUL st(0), ST(1)
    scene_00484ebf:
        FSTP dword ptr [ESP + 0x24]
    scene_00484ec3:
        FLD dword ptr [ESP + 0x28]
    scene_00484ec7:
        FMUL st(0), ST(1)
    scene_00484ec9:
        FSTP dword ptr [ESP + 0x28]
    scene_00484ecd:
        FLD dword ptr [ESP + 0x2c]
    scene_00484ed1:
        FMUL st(0), ST(1)
    scene_00484ed3:
        FSTP dword ptr [ESP + 0x2c]
    scene_00484ed7:
        FLD dword ptr [ESP + 0x30]
    scene_00484edb:
        FMUL st(0), ST(1)
    scene_00484edd:
        FSTP dword ptr [ESP + 0x30]
    scene_00484ee1:
        FLD dword ptr [ESP + 0x34]
    scene_00484ee5:
        FMUL st(0), ST(1)
    scene_00484ee7:
        FSTP dword ptr [ESP + 0x34]
    scene_00484eeb:
        FLD dword ptr [ESP + 0x38]
    scene_00484eef:
        FMUL st(0), ST(1)
    scene_00484ef1:
        FSTP dword ptr [ESP + 0x38]
    scene_00484ef5:
        FLD dword ptr [ESP + 0x3c]
    scene_00484ef9:
        FMUL st(0), ST(1)
    scene_00484efb:
        FSTP dword ptr [ESP + 0x3c]
    scene_00484eff:
        FLD dword ptr [ESP + 0x40]
    scene_00484f03:
        FMUL st(0), ST(1)
    scene_00484f05:
        FSTP dword ptr [ESP + 0x40]
    scene_00484f09:
        FLD dword ptr [ESP + 0x44]
    scene_00484f0d:
        FMUL st(0), ST(1)
    scene_00484f0f:
        FSTP dword ptr [ESP + 0x44]
    scene_00484f13:
        FLD dword ptr [ESP + 0x48]
    scene_00484f17:
        FMUL st(0), ST(1)
    scene_00484f19:
        FSTP dword ptr [ESP + 0x48]
    scene_00484f1d:
        FLD dword ptr [ESP + 0x4c]
    scene_00484f21:
        FMUL st(0), ST(1)
    scene_00484f23:
        FSTP dword ptr [ESP + 0x4c]
    scene_00484f27:
        FLD dword ptr [ESP + 0x50]
    scene_00484f2b:
        FMUL st(0), ST(1)
    scene_00484f2d:
        FSTP dword ptr [ESP + 0x50]
    scene_00484f31:
        FLD dword ptr [ESP + 0x54]
    scene_00484f35:
        FMUL st(0), ST(1)
    scene_00484f37:
        FSTP dword ptr [ESP + 0x54]
    scene_00484f3b:
        FLD dword ptr [ESP + 0x58]
    scene_00484f3f:
        FMUL st(0), ST(1)
    scene_00484f41:
        FSTP dword ptr [ESP + 0x58]
    scene_00484f45:
        FLD dword ptr [ESP + 0x5c]
    scene_00484f49:
        FMUL st(0), ST(1)
    scene_00484f4b:
        FSTP dword ptr [ESP + 0x5c]
    scene_00484f4f:
        FLD dword ptr [ESP + 0x60]
    scene_00484f53:
        FMUL st(0), ST(1)
    scene_00484f55:
        FSTP dword ptr [ESP + 0x60]
    scene_00484f59:
        FLD dword ptr [ESP + 0x64]
    scene_00484f5d:
        FMUL st(0), ST(1)
    scene_00484f5f:
        FSTP dword ptr [ESP + 0x64]
    scene_00484f63:
        FLD dword ptr [ESP + 0x68]
    scene_00484f67:
        FMUL st(0), ST(1)
    scene_00484f69:
        FSTP dword ptr [ESP + 0x68]
    scene_00484f6d:
        FLD dword ptr [ESP + 0x6c]
    scene_00484f71:
        FMUL st(0), ST(1)
    scene_00484f73:
        FSTP dword ptr [ESP + 0x6c]
    scene_00484f77:
        FLD dword ptr [ESP + 0x70]
    scene_00484f7b:
        FMULP ST(1), ST(0)
    scene_00484f7d:
        FSTP dword ptr [ESP + 0x70]
    scene_00484f81:
        MOV ECX,dword ptr [EBX + 0x230]
    scene_00484f87:
        MOV EAX,dword ptr [ECX]
    scene_00484f89:
        LEA EDX,[ESP + 0x8]
    scene_00484f8d:
        PUSH EDX
    scene_00484f8e:
        CALL dword ptr [EAX + 0x2c]
    scene_00484f91:
        MOV EAX,dword ptr [ESP + 0x8]
    scene_00484f95:
        MOV dword ptr [EBX + 0x158],EAX
    scene_00484f9b:
        MOV EDX,dword ptr [ESP + 0xc]
    scene_00484f9f:
        MOV dword ptr [EBX + 0x15c],EDX
    scene_00484fa5:
        MOV EAX,dword ptr [ESP + 0x10]
    scene_00484fa9:
        MOV dword ptr [EBX + 0x160],EAX
    scene_00484faf:
        TEST byte ptr [EBX + 0x250],0x1
    scene_00484fb6:
        JZ scene_00484fbc
    scene_00484fb8:
        MOV byte ptr [EBX + 0x5],0x0
    scene_00484fbc:
        ADD ESP,0x128
    scene_00484fc2:
        POP EBX
    scene_00484fc3:
        POP EBP
    scene_00484fc4:
        POP ESI
    scene_00484fc5:
        POP EDI
    scene_00484fc6:
        RET
    scene_00484fc7:
        FLD dword ptr [EBP + EDI*0x1 + 0x40]
    scene_00484fcb:
        FMUL dword ptr [EBX + 0x198]
    scene_00484fd1:
        FADD dword ptr [EBP + EDI*0x1 + 0x64]
    scene_00484fd5:
        FLD dword ptr [EBP + EDI*0x1 + 0x4c]
    scene_00484fd9:
        FMUL dword ptr [EBX + 0x19c]
    scene_00484fdf:
        FADDP ST(1), ST(0)
    scene_00484fe1:
        FLD dword ptr [EBP + EDI*0x1 + 0x58]
    scene_00484fe5:
        FMUL dword ptr [EBX + 0x1a0]
    scene_00484feb:
        FADDP ST(1), ST(0)
    scene_00484fed:
        FSTP dword ptr [ESP + 0xbc]
    scene_00484ff4:
        FLD dword ptr [EBP + EDI*0x1 + 0x44]
    scene_00484ff8:
        FMUL dword ptr [EBX + 0x198]
    scene_00484ffe:
        FADD dword ptr [EBP + EDI*0x1 + 0x68]
    scene_00485002:
        FLD dword ptr [EBP + EDI*0x1 + 0x50]
    scene_00485006:
        FMUL dword ptr [EBX + 0x19c]
    scene_0048500c:
        FADDP ST(1), ST(0)
    scene_0048500e:
        FLD dword ptr [EBP + EDI*0x1 + 0x5c]
    scene_00485012:
        FMUL dword ptr [EBX + 0x1a0]
    scene_00485018:
        FADDP ST(1), ST(0)
    scene_0048501a:
        FSTP dword ptr [ESP + 0xc0]
    scene_00485021:
        FLD dword ptr [EBP + EDI*0x1 + 0x48]
    scene_00485025:
        FMUL dword ptr [EBX + 0x198]
    scene_0048502b:
        FADD dword ptr [EBP + EDI*0x1 + 0x6c]
    scene_0048502f:
        FLD dword ptr [EBP + EDI*0x1 + 0x54]
    scene_00485033:
        FMUL dword ptr [EBX + 0x19c]
    scene_00485039:
        FADDP ST(1), ST(0)
    scene_0048503b:
        FLD dword ptr [EBP + EDI*0x1 + 0x60]
    scene_0048503f:
        FMUL dword ptr [EBX + 0x1a0]
    scene_00485045:
        FADDP ST(1), ST(0)
    scene_00485047:
        FSTP dword ptr [ESP + 0xc4]
    scene_0048504e:
        MOV EDX,dword ptr [ESP + 0xbc]
    scene_00485055:
        MOV dword ptr [EBX + 0x180],EDX
    scene_0048505b:
        MOV EDX,dword ptr [ESP + 0xc0]
    scene_00485062:
        MOV dword ptr [EBX + 0x184],EDX
    scene_00485068:
        MOV EDX,dword ptr [ESP + 0xc4]
    scene_0048506f:
        MOV dword ptr [EBX + 0x188],EDX
    scene_00485075:
        FLD dword ptr [EBP + EDI*0x1 + 0x40]
    scene_00485079:
        FMUL dword ptr [EBX + 0x1a4]
    scene_0048507f:
        FLD dword ptr [EBP + EDI*0x1 + 0x4c]
    scene_00485083:
        FMUL dword ptr [EBX + 0x1a8]
    scene_00485089:
        FADDP ST(1), ST(0)
    scene_0048508b:
        FLD dword ptr [EBP + EDI*0x1 + 0x58]
    scene_0048508f:
        FMUL dword ptr [EBX + 0x1ac]
    scene_00485095:
        FADDP ST(1), ST(0)
    scene_00485097:
        FSTP dword ptr [ESP + 0xb0]
    scene_0048509e:
        FLD dword ptr [EBP + EDI*0x1 + 0x44]
    scene_004850a2:
        FMUL dword ptr [EBX + 0x1a4]
    scene_004850a8:
        FLD dword ptr [EBP + EDI*0x1 + 0x50]
    scene_004850ac:
        FMUL dword ptr [EBX + 0x1a8]
    scene_004850b2:
        FADDP ST(1), ST(0)
    scene_004850b4:
        FLD dword ptr [EBP + EDI*0x1 + 0x5c]
    scene_004850b8:
        FMUL dword ptr [EBX + 0x1ac]
    scene_004850be:
        FADDP ST(1), ST(0)
    scene_004850c0:
        FSTP dword ptr [ESP + 0xb4]
    scene_004850c7:
        FLD dword ptr [EBP + EDI*0x1 + 0x48]
    scene_004850cb:
        FMUL dword ptr [EBX + 0x1a4]
    scene_004850d1:
        FLD dword ptr [EBP + EDI*0x1 + 0x54]
    scene_004850d5:
        FMUL dword ptr [EBX + 0x1a8]
    scene_004850db:
        FADDP ST(1), ST(0)
    scene_004850dd:
        FLD dword ptr [EBP + EDI*0x1 + 0x60]
    scene_004850e1:
        FMUL dword ptr [EBX + 0x1ac]
    scene_004850e7:
        FADDP ST(1), ST(0)
    scene_004850e9:
        FSTP dword ptr [ESP + 0xb8]
    scene_004850f0:
        MOV EDI,dword ptr [ESP + 0xb0]
    scene_004850f7:
        MOV dword ptr [EBX + 0x18c],EDI
    scene_004850fd:
        MOV EDX,dword ptr [ESP + 0xb4]
    scene_00485104:
        MOV dword ptr [EBX + 0x190],EDX
    scene_0048510a:
        MOV EDX,dword ptr [ESP + 0xb8]
    scene_00485111:
        MOV dword ptr [EBX + 0x194],EDX
    scene_00485117:
        JMP scene_004848f5
