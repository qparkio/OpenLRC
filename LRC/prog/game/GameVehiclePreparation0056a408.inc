// Native 0056a408, source-only transcription from output/garage_preparation_physical_configuration.
native_0056a408:
    PUSH EDI
native_0056a409:
    PUSH ESI
native_0056a40a:
    PUSH EBP
native_0056a40b:
    PUSH EBX
native_0056a40c:
    SUB ESP,0x44
native_0056a40f:
    MOV EBP,ECX
native_0056a411:
    MOV dword ptr [EBP + 0x4b0],0x0
native_0056a41b:
    XOR ESI,ESI
native_0056a41d:
    XOR EDI,EDI
native_0056a41f:
    MOV EAX,dword ptr [EBP + 0x4b8]
native_0056a425:
    TEST EAX,EAX
native_0056a427:
    JLE native_0056a4c5
native_0056a42d:
    LEA EDX,[EDI + EDI*0x4]
native_0056a430:
    ADD EDX,EDX
native_0056a432:
    ADD EDX,EDX
native_0056a434:
    LEA EBX,[EDX + EDX*0x1]
native_0056a437:
    ADD EBX,EBX
native_0056a439:
    ADD EBX,EBX
native_0056a43b:
    ADD EBX,EBX
native_0056a43d:
    SUB EBX,EDX
native_0056a43f:
    MOV ECX,dword ptr [EBP + 0x4bc]
native_0056a445:
    MOVZX EDX,byte ptr [EBX + ECX*0x1 + 0x115]
native_0056a44d:
    TEST EDX,EDX
native_0056a44f:
    JZ native_0056a4b6
native_0056a451:
    INC ESI
native_0056a452:
    MOV EDX,dword ptr [EBX + ECX*0x1 + 0x90]
native_0056a459:
    LEA EAX,[EDX + EDX*0x1]
native_0056a45c:
    ADD EAX,EAX
native_0056a45e:
    SUB EAX,EDX
native_0056a460:
    LEA EAX,[EDX + EAX*0x4]
native_0056a463:
    LEA ECX,[EDX + EAX*0x4]
native_0056a466:
    ADD ECX,ECX
native_0056a468:
    ADD ECX,ECX
native_0056a46a:
    ADD ECX,ECX
native_0056a46c:
    LEA EAX,[ESP]
native_0056a46f:
    ADD ECX,dword ptr [EBP + 0x1f4]
native_0056a475:
    PUSH EAX
native_0056a476:
    CALL geometryCopySegmentTransform
native_0056a47b:
    FLD dword ptr [ESP + 0x2c]
native_0056a47f:
    FCOMP dword ptr [preparationConstant008fcb28]
native_0056a485:
    FNSTSW AX
native_0056a487:
    SAHF
native_0056a488:
    JBE native_0056a4a1
native_0056a48a:
    MOV EAX,dword ptr [EBP + 0x4b0]
native_0056a490:
    OR EAX,0x1
native_0056a493:
    MOV dword ptr [EBP + 0x4b0],EAX
native_0056a499:
    MOV EAX,dword ptr [EBP + 0x4b8]
native_0056a49f:
    JMP native_0056a4b6
native_0056a4a1:
    MOV EAX,dword ptr [EBP + 0x4b0]
native_0056a4a7:
    OR EAX,0x2
native_0056a4aa:
    MOV dword ptr [EBP + 0x4b0],EAX
native_0056a4b0:
    MOV EAX,dword ptr [EBP + 0x4b8]
native_0056a4b6:
    ADD EBX,0x12c
native_0056a4bc:
    INC EDI
native_0056a4bd:
    CMP EDI,EAX
native_0056a4bf:
    JL native_0056a43f
native_0056a4c5:
    XOR EAX,EAX
native_0056a4c7:
    CMP ESI,0x2
native_0056a4ca:
    MOV dword ptr [EBP + 0x4ac],EAX
native_0056a4d0:
    MOV byte ptr [ESP + 0x40],AL
native_0056a4d4:
    MOV byte ptr [ESP + 0x41],AL
native_0056a4d8:
    MOV byte ptr [ESP + 0x42],AL
native_0056a4dc:
    JNZ native_0056a653
native_0056a4e2:
    MOV EAX,0x1
native_0056a4e7:
    MOV EDX,0xffffffff
native_0056a4ec:
    MOV EBX,0x1
native_0056a4f1:
    MOV dword ptr [ESP + 0x30],EAX
native_0056a4f5:
    XOR ECX,ECX
native_0056a4f7:
    MOV byte ptr [ESP + 0x40],0x3
native_0056a4fc:
    MOV byte ptr [ESP + 0x42],AL
native_0056a500:
    MOV byte ptr [ESP + 0x41],AL
native_0056a504:
    MOV dword ptr [ESP + 0x3c],EDX
native_0056a508:
    MOV dword ptr [ESP + 0x38],EDX
native_0056a50c:
    MOV EDX,dword ptr [EBP + 0x4b8]
native_0056a512:
    TEST EDX,EDX
native_0056a514:
    JLE native_0056a54b
native_0056a516:
    LEA ESI,[ECX + ECX*0x4]
native_0056a519:
    ADD ESI,ESI
native_0056a51b:
    ADD ESI,ESI
native_0056a51d:
    LEA EAX,[ESI + ESI*0x1]
native_0056a520:
    ADD EAX,EAX
native_0056a522:
    ADD EAX,EAX
native_0056a524:
    ADD EAX,EAX
native_0056a526:
    SUB EAX,ESI
native_0056a528:
    MOV ESI,dword ptr [EBP + 0x4bc]
native_0056a52e:
    MOVZX EDI,byte ptr [EAX + ESI*0x1 + 0x115]
native_0056a536:
    TEST EDI,EDI
native_0056a538:
    JZ native_0056a541
native_0056a53a:
    MOV ESI,EBX
native_0056a53c:
    INC EBX
native_0056a53d:
    MOV dword ptr [ESP + ESI*0x4 + 0x34],ECX
native_0056a541:
    ADD EAX,0x12c
native_0056a546:
    INC ECX
native_0056a547:
    CMP ECX,EDX
native_0056a549:
    JL native_0056a528
native_0056a54b:
    LEA EDI,[EBP + 0x49c]
native_0056a551:
    MOV EBX,dword ptr [EBP + 0x4a0]
native_0056a557:
    LEA EDX,[EBX + 0x1]
native_0056a55a:
    MOV EAX,dword ptr [EBP + 0x49c]
native_0056a560:
    CMP EDX,EAX
native_0056a562:
    JG native_0056a5aa
native_0056a564:
    LEA ECX,[EBX + EBX*0x4]
native_0056a567:
    ADD ECX,ECX
native_0056a569:
    ADD ECX,ECX
native_0056a56b:
    ADD ECX,dword ptr [EBP + 0x4a4]
native_0056a571:
    MOV EAX,dword ptr [ESP + 0x30]
native_0056a575:
    MOV EDX,dword ptr [ESP + 0x34]
native_0056a579:
    MOV dword ptr [ECX],EAX
native_0056a57b:
    MOV EBX,dword ptr [ESP + 0x38]
native_0056a57f:
    MOV ESI,dword ptr [ESP + 0x3c]
native_0056a583:
    MOV dword ptr [ECX + 0x4],EDX
native_0056a586:
    MOV EDI,dword ptr [ESP + 0x40]
native_0056a58a:
    MOV dword ptr [ECX + 0x8],EBX
native_0056a58d:
    MOV dword ptr [ECX + 0xc],ESI
native_0056a590:
    MOV dword ptr [ECX + 0x10],EDI
native_0056a593:
    MOV EDX,dword ptr [EBP + 0x4a0]
native_0056a599:
    INC EDX
native_0056a59a:
    MOV dword ptr [EBP + 0x4a0],EDX
native_0056a5a0:
    ADD ESP,0x44
native_0056a5a3:
    POP EBX
native_0056a5a4:
    POP EBP
native_0056a5a5:
    POP ESI
native_0056a5a6:
    POP EDI
native_0056a5a7:
    RET 0x4
native_0056a5aa:
    JLE native_0056a5c6
native_0056a5ac:
    ADD EBX,0x8
native_0056a5af:
    MOV EAX,0x80000001
native_0056a5b4:
    IMUL EBX
native_0056a5b6:
    ADD EDX,EBX
native_0056a5b8:
    SAR EDX,0x2
native_0056a5bb:
    SAR EBX,0x1f
native_0056a5be:
    SUB EDX,EBX
native_0056a5c0:
    ADD EDX,EDX
native_0056a5c2:
    ADD EDX,EDX
native_0056a5c4:
    ADD EDX,EDX
native_0056a5c6:
    MOV ESI,dword ptr [EBP + 0x4a8]
native_0056a5cc:
    LEA EAX,[EDX + EDX*0x4]
native_0056a5cf:
    ADD EAX,EAX
native_0056a5d1:
    ADD EAX,EAX
native_0056a5d3:
    MOV EDX,dword ptr [ESI]
native_0056a5d5:
    MOV ECX,ESI
native_0056a5d7:
    PUSH EAX
native_0056a5d8:
    PUSH dword ptr [EBP + 0x4a4]
native_0056a5de:
    CALL dword ptr [EDX + 0x20]
native_0056a5e1:
    MOV EBX,EAX
native_0056a5e3:
    MOV EDX,dword ptr [ESI]
native_0056a5e5:
    MOV ECX,ESI
native_0056a5e7:
    PUSH EBX
native_0056a5e8:
    CALL dword ptr [EDX + 0x8]
native_0056a5eb:
    MOV EDX,EAX
native_0056a5ed:
    TEST EBX,EBX
native_0056a5ef:
    JZ native_0056a9cd
native_0056a5f5:
    MOV EAX,0xcccccccd
native_0056a5fa:
    MUL EDX
native_0056a5fc:
    SHR EDX,0x4
native_0056a5ff:
    MOV dword ptr [EBP + 0x49c],EDX
native_0056a605:
    MOV EDX,dword ptr [EBP + 0x4a0]
native_0056a60b:
    MOV dword ptr [EBP + 0x4a4],EBX
native_0056a611:
    LEA EDX,[EDX + EDX*0x4]
native_0056a614:
    ADD EDX,EDX
native_0056a616:
    ADD EDX,EDX
native_0056a618:
    ADD EDX,EBX
native_0056a61a:
    MOV EAX,dword ptr [ESP + 0x30]
native_0056a61e:
    MOV EBX,dword ptr [ESP + 0x34]
native_0056a622:
    MOV dword ptr [EDX],EAX
native_0056a624:
    MOV ESI,dword ptr [ESP + 0x38]
native_0056a628:
    MOV EDI,dword ptr [ESP + 0x3c]
native_0056a62c:
    MOV dword ptr [EDX + 0x4],EBX
native_0056a62f:
    MOV EAX,dword ptr [ESP + 0x40]
native_0056a633:
    MOV dword ptr [EDX + 0x8],ESI
native_0056a636:
    MOV dword ptr [EDX + 0xc],EDI
native_0056a639:
    MOV dword ptr [EDX + 0x10],EAX
native_0056a63c:
    MOV EDX,dword ptr [EBP + 0x4a0]
native_0056a642:
    INC EDX
native_0056a643:
    MOV dword ptr [EBP + 0x4a0],EDX
native_0056a649:
    ADD ESP,0x44
native_0056a64c:
    POP EBX
native_0056a64d:
    POP EBP
native_0056a64e:
    POP ESI
native_0056a64f:
    POP EDI
native_0056a650:
    RET 0x4
native_0056a653:
    CMP ESI,0x4
native_0056a656:
    JNZ native_0056a9a9
native_0056a65c:
    MOV dword ptr [ESP + 0x30],0x0
native_0056a664:
    MOV EAX,0x2
native_0056a669:
    LEA EBX,[EBP + 0x49c]
native_0056a66f:
    MOV byte ptr [ESP + 0x40],0x3
native_0056a674:
    MOV byte ptr [ESP + 0x42],AL
native_0056a678:
    MOV byte ptr [ESP + 0x41],AL
native_0056a67c:
    MOV dword ptr [ESP + 0x38],0x1
native_0056a684:
    MOV dword ptr [ESP + 0x3c],EAX
native_0056a688:
    MOV ESI,dword ptr [EBP + 0x4a0]
native_0056a68e:
    LEA EDX,[ESI + 0x1]
native_0056a691:
    MOV EAX,dword ptr [EBP + 0x49c]
native_0056a697:
    CMP EDX,EAX
native_0056a699:
    JG native_0056a6dc
native_0056a69b:
    LEA EAX,[ESI + ESI*0x4]
native_0056a69e:
    ADD EAX,EAX
native_0056a6a0:
    ADD EAX,EAX
native_0056a6a2:
    ADD EAX,dword ptr [EBP + 0x4a4]
native_0056a6a8:
    MOV ESI,dword ptr [ESP + 0x30]
native_0056a6ac:
    MOV EDI,dword ptr [ESP + 0x34]
native_0056a6b0:
    MOV dword ptr [EAX],ESI
native_0056a6b2:
    MOV ESI,dword ptr [ESP + 0x38]
native_0056a6b6:
    MOV dword ptr [EAX + 0x4],EDI
native_0056a6b9:
    MOV dword ptr [EAX + 0x8],ESI
native_0056a6bc:
    MOV ESI,dword ptr [ESP + 0x3c]
native_0056a6c0:
    MOV dword ptr [EAX + 0xc],ESI
native_0056a6c3:
    MOV ESI,dword ptr [ESP + 0x40]
native_0056a6c7:
    MOV dword ptr [EAX + 0x10],ESI
native_0056a6ca:
    MOV EDX,dword ptr [EBP + 0x4a0]
native_0056a6d0:
    INC EDX
native_0056a6d1:
    MOV dword ptr [EBP + 0x4a0],EDX
native_0056a6d7:
    JMP native_0056a77b
native_0056a6dc:
    JLE native_0056a6f8
native_0056a6de:
    ADD ESI,0x8
native_0056a6e1:
    MOV EAX,0x80000001
native_0056a6e6:
    IMUL ESI
native_0056a6e8:
    ADD EDX,ESI
native_0056a6ea:
    SAR EDX,0x2
native_0056a6ed:
    SAR ESI,0x1f
native_0056a6f0:
    SUB EDX,ESI
native_0056a6f2:
    ADD EDX,EDX
native_0056a6f4:
    ADD EDX,EDX
native_0056a6f6:
    ADD EDX,EDX
native_0056a6f8:
    MOV EDI,dword ptr [EBP + 0x4a8]
native_0056a6fe:
    LEA EAX,[EDX + EDX*0x4]
native_0056a701:
    ADD EAX,EAX
native_0056a703:
    ADD EAX,EAX
native_0056a705:
    MOV ESI,dword ptr [EDI]
native_0056a707:
    MOV ECX,EDI
native_0056a709:
    PUSH EAX
native_0056a70a:
    PUSH dword ptr [EBP + 0x4a4]
native_0056a710:
    CALL dword ptr [ESI + 0x20]
native_0056a713:
    MOV ESI,EAX
native_0056a715:
    MOV EAX,dword ptr [EDI]
native_0056a717:
    MOV ECX,EDI
native_0056a719:
    PUSH ESI
native_0056a71a:
    CALL dword ptr [EAX + 0x8]
native_0056a71d:
    MOV EDX,EAX
native_0056a71f:
    TEST ESI,ESI
native_0056a721:
    JZ native_0056aa67
native_0056a727:
    MOV EAX,0xcccccccd
native_0056a72c:
    MOV EDI,dword ptr [EBP + 0x4a0]
native_0056a732:
    MUL EDX
native_0056a734:
    SHR EDX,0x4
native_0056a737:
    MOV dword ptr [EBP + 0x49c],EDX
native_0056a73d:
    MOV dword ptr [EBP + 0x4a4],ESI
native_0056a743:
    LEA ECX,[EDI + EDI*0x4]
native_0056a746:
    ADD ECX,ECX
native_0056a748:
    ADD ECX,ECX
native_0056a74a:
    ADD ECX,ESI
native_0056a74c:
    MOV EAX,dword ptr [ESP + 0x30]
native_0056a750:
    MOV ESI,dword ptr [ESP + 0x34]
native_0056a754:
    MOV dword ptr [ECX],EAX
native_0056a756:
    MOV EDI,dword ptr [ESP + 0x38]
native_0056a75a:
    MOV EAX,dword ptr [ESP + 0x3c]
native_0056a75e:
    MOV dword ptr [ECX + 0x4],ESI
native_0056a761:
    MOV dword ptr [ECX + 0x8],EDI
native_0056a764:
    MOV dword ptr [ECX + 0xc],EAX
native_0056a767:
    MOV EAX,dword ptr [ESP + 0x40]
native_0056a76b:
    MOV dword ptr [ECX + 0x10],EAX
native_0056a76e:
    MOV EDI,dword ptr [EBP + 0x4a0]
native_0056a774:
    INC EDI
native_0056a775:
    MOV dword ptr [EBP + 0x4a0],EDI
native_0056a77b:
    MOV EAX,0x1
native_0056a780:
    XOR ESI,ESI
native_0056a782:
    MOV dword ptr [ESP + 0x30],EAX
native_0056a786:
    MOV byte ptr [ESP + 0x40],0x2
native_0056a78b:
    MOV dword ptr [ESP + 0x34],ESI
native_0056a78f:
    MOV byte ptr [ESP + 0x42],AL
native_0056a793:
    MOV byte ptr [ESP + 0x41],AL
native_0056a797:
    MOV dword ptr [ESP + 0x38],ESI
native_0056a79b:
    MOV dword ptr [ESP + 0x3c],EAX
native_0056a79f:
    MOV ESI,dword ptr [EBP + 0x4a0]
native_0056a7a5:
    LEA EDX,[ESI + 0x1]
native_0056a7a8:
    MOV EAX,dword ptr [EBP + 0x49c]
native_0056a7ae:
    CMP EDX,EAX
native_0056a7b0:
    JG native_0056a7f3
native_0056a7b2:
    LEA EAX,[ESI + ESI*0x4]
native_0056a7b5:
    ADD EAX,EAX
native_0056a7b7:
    ADD EAX,EAX
native_0056a7b9:
    ADD EAX,dword ptr [EBP + 0x4a4]
native_0056a7bf:
    MOV ESI,dword ptr [ESP + 0x30]
native_0056a7c3:
    MOV EDI,dword ptr [ESP + 0x34]
native_0056a7c7:
    MOV dword ptr [EAX],ESI
native_0056a7c9:
    MOV ESI,dword ptr [ESP + 0x38]
native_0056a7cd:
    MOV dword ptr [EAX + 0x4],EDI
native_0056a7d0:
    MOV dword ptr [EAX + 0x8],ESI
native_0056a7d3:
    MOV ESI,dword ptr [ESP + 0x3c]
native_0056a7d7:
    MOV dword ptr [EAX + 0xc],ESI
native_0056a7da:
    MOV ESI,dword ptr [ESP + 0x40]
native_0056a7de:
    MOV dword ptr [EAX + 0x10],ESI
native_0056a7e1:
    MOV EDX,dword ptr [EBP + 0x4a0]
native_0056a7e7:
    INC EDX
native_0056a7e8:
    MOV dword ptr [EBP + 0x4a0],EDX
native_0056a7ee:
    JMP native_0056a892
native_0056a7f3:
    JLE native_0056a80f
native_0056a7f5:
    ADD ESI,0x8
native_0056a7f8:
    MOV EAX,0x80000001
native_0056a7fd:
    IMUL ESI
native_0056a7ff:
    ADD EDX,ESI
native_0056a801:
    SAR EDX,0x2
native_0056a804:
    SAR ESI,0x1f
native_0056a807:
    SUB EDX,ESI
native_0056a809:
    ADD EDX,EDX
native_0056a80b:
    ADD EDX,EDX
native_0056a80d:
    ADD EDX,EDX
native_0056a80f:
    MOV EDI,dword ptr [EBP + 0x4a8]
native_0056a815:
    LEA EAX,[EDX + EDX*0x4]
native_0056a818:
    ADD EAX,EAX
native_0056a81a:
    ADD EAX,EAX
native_0056a81c:
    MOV ESI,dword ptr [EDI]
native_0056a81e:
    MOV ECX,EDI
native_0056a820:
    PUSH EAX
native_0056a821:
    PUSH dword ptr [EBP + 0x4a4]
native_0056a827:
    CALL dword ptr [ESI + 0x20]
native_0056a82a:
    MOV ESI,EAX
native_0056a82c:
    MOV EAX,dword ptr [EDI]
native_0056a82e:
    MOV ECX,EDI
native_0056a830:
    PUSH ESI
native_0056a831:
    CALL dword ptr [EAX + 0x8]
native_0056a834:
    MOV EDX,EAX
native_0056a836:
    TEST ESI,ESI
native_0056a838:
    JZ native_0056aa37
native_0056a83e:
    MOV EAX,0xcccccccd
native_0056a843:
    MOV EDI,dword ptr [EBP + 0x4a0]
native_0056a849:
    MUL EDX
native_0056a84b:
    SHR EDX,0x4
native_0056a84e:
    MOV dword ptr [EBP + 0x49c],EDX
native_0056a854:
    MOV dword ptr [EBP + 0x4a4],ESI
native_0056a85a:
    LEA ECX,[EDI + EDI*0x4]
native_0056a85d:
    ADD ECX,ECX
native_0056a85f:
    ADD ECX,ECX
native_0056a861:
    ADD ECX,ESI
native_0056a863:
    MOV EAX,dword ptr [ESP + 0x30]
native_0056a867:
    MOV ESI,dword ptr [ESP + 0x34]
native_0056a86b:
    MOV dword ptr [ECX],EAX
native_0056a86d:
    MOV EDI,dword ptr [ESP + 0x38]
native_0056a871:
    MOV EAX,dword ptr [ESP + 0x3c]
native_0056a875:
    MOV dword ptr [ECX + 0x4],ESI
native_0056a878:
    MOV dword ptr [ECX + 0x8],EDI
native_0056a87b:
    MOV dword ptr [ECX + 0xc],EAX
native_0056a87e:
    MOV EAX,dword ptr [ESP + 0x40]
native_0056a882:
    MOV dword ptr [ECX + 0x10],EAX
native_0056a885:
    MOV EDI,dword ptr [EBP + 0x4a0]
native_0056a88b:
    INC EDI
native_0056a88c:
    MOV dword ptr [EBP + 0x4a0],EDI
native_0056a892:
    MOV EAX,0x2
native_0056a897:
    MOV dword ptr [ESP + 0x30],EAX
native_0056a89b:
    MOV dword ptr [ESP + 0x38],EAX
native_0056a89f:
    MOV dword ptr [ESP + 0x3c],0x3
native_0056a8a7:
    MOV ESI,dword ptr [EBP + 0x4a0]
native_0056a8ad:
    LEA EDX,[ESI + 0x1]
native_0056a8b0:
    MOV EAX,dword ptr [EBP + 0x49c]
native_0056a8b6:
    CMP EDX,EAX
native_0056a8b8:
    JG native_0056a900
native_0056a8ba:
    LEA ECX,[ESI + ESI*0x4]
native_0056a8bd:
    ADD ECX,ECX
native_0056a8bf:
    ADD ECX,ECX
native_0056a8c1:
    ADD ECX,dword ptr [EBP + 0x4a4]
native_0056a8c7:
    MOV EAX,dword ptr [ESP + 0x30]
native_0056a8cb:
    MOV EDX,dword ptr [ESP + 0x34]
native_0056a8cf:
    MOV dword ptr [ECX],EAX
native_0056a8d1:
    MOV EBX,dword ptr [ESP + 0x38]
native_0056a8d5:
    MOV ESI,dword ptr [ESP + 0x3c]
native_0056a8d9:
    MOV dword ptr [ECX + 0x4],EDX
native_0056a8dc:
    MOV EDI,dword ptr [ESP + 0x40]
native_0056a8e0:
    MOV dword ptr [ECX + 0x8],EBX
native_0056a8e3:
    MOV dword ptr [ECX + 0xc],ESI
native_0056a8e6:
    MOV dword ptr [ECX + 0x10],EDI
native_0056a8e9:
    MOV EDX,dword ptr [EBP + 0x4a0]
native_0056a8ef:
    INC EDX
native_0056a8f0:
    MOV dword ptr [EBP + 0x4a0],EDX
native_0056a8f6:
    ADD ESP,0x44
native_0056a8f9:
    POP EBX
native_0056a8fa:
    POP EBP
native_0056a8fb:
    POP ESI
native_0056a8fc:
    POP EDI
native_0056a8fd:
    RET 0x4
native_0056a900:
    JLE native_0056a91c
native_0056a902:
    ADD ESI,0x8
native_0056a905:
    MOV EAX,0x80000001
native_0056a90a:
    IMUL ESI
native_0056a90c:
    ADD EDX,ESI
native_0056a90e:
    SAR EDX,0x2
native_0056a911:
    SAR ESI,0x1f
native_0056a914:
    SUB EDX,ESI
native_0056a916:
    ADD EDX,EDX
native_0056a918:
    ADD EDX,EDX
native_0056a91a:
    ADD EDX,EDX
native_0056a91c:
    MOV EDI,dword ptr [EBP + 0x4a8]
native_0056a922:
    LEA EAX,[EDX + EDX*0x4]
native_0056a925:
    ADD EAX,EAX
native_0056a927:
    ADD EAX,EAX
native_0056a929:
    MOV ESI,dword ptr [EDI]
native_0056a92b:
    MOV ECX,EDI
native_0056a92d:
    PUSH EAX
native_0056a92e:
    PUSH dword ptr [EBP + 0x4a4]
native_0056a934:
    CALL dword ptr [ESI + 0x20]
native_0056a937:
    MOV ESI,EAX
native_0056a939:
    MOV EAX,dword ptr [EDI]
native_0056a93b:
    MOV ECX,EDI
native_0056a93d:
    PUSH ESI
native_0056a93e:
    CALL dword ptr [EAX + 0x8]
native_0056a941:
    MOV EDX,EAX
native_0056a943:
    TEST ESI,ESI
native_0056a945:
    JZ native_0056aa02
native_0056a94b:
    MOV EAX,0xcccccccd
native_0056a950:
    MUL EDX
native_0056a952:
    SHR EDX,0x4
native_0056a955:
    MOV dword ptr [EBP + 0x49c],EDX
native_0056a95b:
    MOV EDX,dword ptr [EBP + 0x4a0]
native_0056a961:
    MOV dword ptr [EBP + 0x4a4],ESI
native_0056a967:
    LEA EDX,[EDX + EDX*0x4]
native_0056a96a:
    ADD EDX,EDX
native_0056a96c:
    ADD EDX,EDX
native_0056a96e:
    ADD EDX,ESI
native_0056a970:
    MOV EAX,dword ptr [ESP + 0x30]
native_0056a974:
    MOV EBX,dword ptr [ESP + 0x34]
native_0056a978:
    MOV dword ptr [EDX],EAX
native_0056a97a:
    MOV ESI,dword ptr [ESP + 0x38]
native_0056a97e:
    MOV EDI,dword ptr [ESP + 0x3c]
native_0056a982:
    MOV dword ptr [EDX + 0x4],EBX
native_0056a985:
    MOV EAX,dword ptr [ESP + 0x40]
native_0056a989:
    MOV dword ptr [EDX + 0x8],ESI
native_0056a98c:
    MOV dword ptr [EDX + 0xc],EDI
native_0056a98f:
    MOV dword ptr [EDX + 0x10],EAX
native_0056a992:
    MOV EDX,dword ptr [EBP + 0x4a0]
native_0056a998:
    INC EDX
native_0056a999:
    MOV dword ptr [EBP + 0x4a0],EDX
native_0056a99f:
    ADD ESP,0x44
native_0056a9a2:
    POP EBX
native_0056a9a3:
    POP EBP
native_0056a9a4:
    POP ESI
native_0056a9a5:
    POP EDI
native_0056a9a6:
    RET 0x4
native_0056a9a9:
    MOV ECX,offset preparationString009dc8a0
native_0056a9ae:
    MOV EDX,0x4d5
native_0056a9b3:
    CALL geometryDiagnosticContext
native_0056a9b8:
    PUSH offset preparationString009dd10c
native_0056a9bd:
    CALL geometryDiagnosticFatal
native_0056a9c2:
    POP ECX
native_0056a9c3:
    ADD ESP,0x44
native_0056a9c6:
    POP EBX
native_0056a9c7:
    POP EBP
native_0056a9c8:
    POP ESI
native_0056a9c9:
    POP EDI
native_0056a9ca:
    RET 0x4
native_0056a9cd:
    LEA ECX,[EBP + 0x4a4]
native_0056a9d3:
    LEA EBX,[EBP + 0x4a0]
native_0056a9d9:
    LEA EAX,[ESP + 0x30]
native_0056a9dd:
    PUSH 0x8
native_0056a9df:
    MOV EDX,EDI
native_0056a9e1:
    PUSH EAX
native_0056a9e2:
    PUSH 0x14
native_0056a9e4:
    PUSH 0x1
native_0056a9e6:
    PUSH dword ptr [EBP + 0x4a0]
native_0056a9ec:
    PUSH dword ptr [EBP + 0x4a8]
native_0056a9f2:
    PUSH EBX
native_0056a9f3:
    CALL geometryInsertArray
native_0056a9f8:
    ADD ESP,0x44
native_0056a9fb:
    POP EBX
native_0056a9fc:
    POP EBP
native_0056a9fd:
    POP ESI
native_0056a9fe:
    POP EDI
native_0056a9ff:
    RET 0x4
native_0056aa02:
    LEA ECX,[EBP + 0x4a4]
native_0056aa08:
    LEA ESI,[EBP + 0x4a0]
native_0056aa0e:
    LEA EAX,[ESP + 0x30]
native_0056aa12:
    PUSH 0x8
native_0056aa14:
    MOV EDX,EBX
native_0056aa16:
    PUSH EAX
native_0056aa17:
    PUSH 0x14
native_0056aa19:
    PUSH 0x1
native_0056aa1b:
    PUSH dword ptr [EBP + 0x4a0]
native_0056aa21:
    PUSH dword ptr [EBP + 0x4a8]
native_0056aa27:
    PUSH ESI
native_0056aa28:
    CALL geometryInsertArray
native_0056aa2d:
    ADD ESP,0x44
native_0056aa30:
    POP EBX
native_0056aa31:
    POP EBP
native_0056aa32:
    POP ESI
native_0056aa33:
    POP EDI
native_0056aa34:
    RET 0x4
native_0056aa37:
    LEA ECX,[EBP + 0x4a4]
native_0056aa3d:
    LEA ESI,[EBP + 0x4a0]
native_0056aa43:
    LEA EAX,[ESP + 0x30]
native_0056aa47:
    PUSH 0x8
native_0056aa49:
    MOV EDX,EBX
native_0056aa4b:
    PUSH EAX
native_0056aa4c:
    PUSH 0x14
native_0056aa4e:
    PUSH 0x1
native_0056aa50:
    PUSH dword ptr [EBP + 0x4a0]
native_0056aa56:
    PUSH dword ptr [EBP + 0x4a8]
native_0056aa5c:
    PUSH ESI
native_0056aa5d:
    CALL geometryInsertArray
native_0056aa62:
    JMP native_0056a892
native_0056aa67:
    LEA ECX,[EBP + 0x4a4]
native_0056aa6d:
    LEA ESI,[EBP + 0x4a0]
native_0056aa73:
    LEA EAX,[ESP + 0x30]
native_0056aa77:
    PUSH 0x8
native_0056aa79:
    MOV EDX,EBX
native_0056aa7b:
    PUSH EAX
native_0056aa7c:
    PUSH 0x14
native_0056aa7e:
    PUSH 0x1
native_0056aa80:
    PUSH dword ptr [EBP + 0x4a0]
native_0056aa86:
    PUSH dword ptr [EBP + 0x4a8]
native_0056aa8c:
    PUSH ESI
native_0056aa8d:
    CALL geometryInsertArray
native_0056aa92:
    JMP native_0056a77b
