// Native 0048a548, source-only transcription from output/garage_preparation_wheel_and_windows.
native_0048a548:
    PUSH EBP
native_0048a549:
    MOV EBP,ESP
native_0048a54b:
    AND ESP,0xfffffff8
native_0048a54e:
    PUSH EDI
native_0048a54f:
    PUSH ESI
native_0048a550:
    FLD dword ptr [EDX + 0xc]
native_0048a553:
    FSUB dword ptr [EDX]
native_0048a555:
    FLD dword ptr [EDX + 0x10]
native_0048a558:
    FSUB dword ptr [EDX + 0x4]
native_0048a55b:
    FCOM ST(1)
native_0048a55d:
    FNSTSW AX
native_0048a55f:
    SAHF
native_0048a560:
    FLD dword ptr [EDX + 0x14]
native_0048a563:
    FSUB dword ptr [EDX + 0x8]
native_0048a566:
    JA native_0048a790
native_0048a56c:
    FCOM ST(2)
native_0048a56e:
    FNSTSW AX
native_0048a570:
    SAHF
native_0048a571:
    JA native_0048a790
native_0048a577:
    FSTP ST(2)
native_0048a579:
    FCOM ST(1)
native_0048a57b:
    FNSTSW AX
native_0048a57d:
    SAHF
native_0048a57e:
    JC native_0048a68a
native_0048a584:
    MOV EDI,dword ptr [EDX]
native_0048a586:
    MOV EAX,dword ptr [EDX + 0xc]
native_0048a589:
    FMUL st(0), ST(0)
native_0048a58b:
    FLD dword ptr [EDX]
native_0048a58d:
    FXCH ST(2)
native_0048a58f:
    FMUL st(0), ST(0)
native_0048a591:
    FLD dword ptr [preparationConstant008fabac]
native_0048a597:
    FLD dword ptr [EDX + 0x4]
native_0048a59a:
    FADD dword ptr [EDX + 0x10]
native_0048a59d:
    FMUL st(0), ST(1)
native_0048a59f:
    FLD dword ptr [EDX + 0x8]
native_0048a5a2:
    FADD dword ptr [EDX + 0x14]
native_0048a5a5:
    FMULP ST(2), ST(0)
native_0048a5a7:
    FLD dword ptr [EDX + 0xc]
native_0048a5aa:
    FLD dword ptr [preparationConstant008fabb0]
native_0048a5b0:
    FMUL ST(5), ST(0)
native_0048a5b2:
    FMULP ST(4), ST(0)
native_0048a5b4:
    FXCH ST(3)
native_0048a5b6:
    FADDP ST(4), ST(0)
native_0048a5b8:
    FXCH ST(3)
native_0048a5ba:
    FSQRT
native_0048a5bc:
    FXCH ST(4)
native_0048a5be:
    FSUBP ST(2), ST(0)
native_0048a5c0:
    MOV dword ptr [ECX],EDI
native_0048a5c2:
    FXCH ST(2)
native_0048a5c4:
    FST dword ptr [ECX + 0x4]
native_0048a5c7:
    FXCH ST(2)
native_0048a5c9:
    FST dword ptr [ECX + 0x8]
native_0048a5cc:
    MOV dword ptr [ECX + 0xc],EAX
native_0048a5cf:
    FXCH ST(2)
native_0048a5d1:
    FST dword ptr [ECX + 0x10]
native_0048a5d4:
    FSUB st(0), ST(0)
native_0048a5d6:
    FXCH ST(2)
native_0048a5d8:
    FST dword ptr [ECX + 0x14]
native_0048a5db:
    FSUB st(0), ST(0)
native_0048a5dd:
    FXCH ST(3)
native_0048a5df:
    FST dword ptr [ECX + 0x60]
native_0048a5e2:
    FMUL st(0), ST(0)
native_0048a5e4:
    FSTP dword ptr [ECX + 0x64]
native_0048a5e7:
    FST dword ptr [ECX + 0x18]
native_0048a5ea:
    FXCH ST(1)
native_0048a5ec:
    FST dword ptr [ECX + 0x1c]
native_0048a5ef:
    FXCH ST(1)
native_0048a5f1:
    FMUL st(0), ST(0)
native_0048a5f3:
    FXCH ST(1)
native_0048a5f5:
    FMUL st(0), ST(0)
native_0048a5f7:
    FXCH ST(2)
native_0048a5f9:
    FST dword ptr [ECX + 0x20]
native_0048a5fc:
    FXCH ST(2)
native_0048a5fe:
    FADDP ST(1), ST(0)
native_0048a600:
    FXCH ST(1)
native_0048a602:
    FMUL st(0), ST(0)
native_0048a604:
    FADDP ST(1), ST(0)
native_0048a606:
    FLD dword ptr [preparationConstant008fabb4]
native_0048a60c:
    FCOM ST(1)
native_0048a60e:
    FNSTSW AX
native_0048a610:
    SAHF
native_0048a611:
    JBE native_0048a615
native_0048a613:
    FST ST(1)
native_0048a615:
    FSTP ST(0)
native_0048a617:
    FST dword ptr [ECX + 0x6c]
native_0048a61a:
    FSQRT
native_0048a61c:
    FST dword ptr [ECX + 0x68]
native_0048a61f:
    FCOM dword ptr [preparationConstant008fabb8]
native_0048a625:
    FNSTSW AX
native_0048a627:
    SAHF
native_0048a628:
    JZ native_0048ac03
native_0048a62e:
    FLD dword ptr [ECX + 0x18]
native_0048a631:
    FDIV st(0), ST(1)
native_0048a633:
    FSTP dword ptr [ECX + 0x18]
native_0048a636:
    FLD dword ptr [ECX + 0x1c]
native_0048a639:
    FDIV st(0), ST(1)
native_0048a63b:
    FST dword ptr [ECX + 0x1c]
native_0048a63e:
    FLD dword ptr [ECX + 0x20]
native_0048a641:
    FDIVRP ST(2), ST(0)
native_0048a643:
    FXCH ST(1)
native_0048a645:
    FST dword ptr [ECX + 0x20]
native_0048a648:
    FLD dword ptr [ECX + 0x18]
native_0048a64b:
    FCHS
native_0048a64d:
    FXCH ST(2)
native_0048a64f:
    FCHS
native_0048a651:
    FXCH ST(1)
native_0048a653:
    FCHS
native_0048a655:
    FXCH ST(2)
native_0048a657:
    FMUL dword ptr [ECX]
native_0048a659:
    FXCH ST(1)
native_0048a65b:
    FMUL dword ptr [ECX + 0x4]
native_0048a65e:
    FADDP ST(1), ST(0)
native_0048a660:
    FXCH ST(1)
native_0048a662:
    FMUL dword ptr [ECX + 0x8]
native_0048a665:
    FADDP ST(1), ST(0)
native_0048a667:
    FSTP dword ptr [ECX + 0x70]
native_0048a66a:
    FLD dword ptr [ECX + 0x18]
native_0048a66d:
    FMUL dword ptr [ECX + 0xc]
native_0048a670:
    FLD dword ptr [ECX + 0x1c]
native_0048a673:
    FMUL dword ptr [ECX + 0x10]
native_0048a676:
    FADD ST(1), ST(0)
native_0048a678:
    FLD dword ptr [ECX + 0x20]
native_0048a67b:
    FMUL dword ptr [ECX + 0x14]
native_0048a67e:
    FADD ST(2), ST(0)
native_0048a680:
    FXCH ST(2)
native_0048a682:
    FST dword ptr [ECX + 0x74]
native_0048a685:
    JMP native_0048abf7
native_0048a68a:
    MOV EDI,dword ptr [EDX]
native_0048a68c:
    MOV EAX,dword ptr [EDX + 0xc]
native_0048a68f:
    FMUL st(0), ST(0)
native_0048a691:
    FLD dword ptr [EDX]
native_0048a693:
    FXCH ST(2)
native_0048a695:
    FMUL st(0), ST(0)
native_0048a697:
    FLD dword ptr [preparationConstant008fabac]
native_0048a69d:
    FLD dword ptr [EDX + 0x4]
native_0048a6a0:
    FADD dword ptr [EDX + 0x10]
native_0048a6a3:
    FMUL st(0), ST(1)
native_0048a6a5:
    FLD dword ptr [EDX + 0x8]
native_0048a6a8:
    FADD dword ptr [EDX + 0x14]
native_0048a6ab:
    FMULP ST(2), ST(0)
native_0048a6ad:
    FLD dword ptr [EDX + 0xc]
native_0048a6b0:
    FLD dword ptr [preparationConstant008fabb0]
native_0048a6b6:
    FMUL ST(5), ST(0)
native_0048a6b8:
    FMULP ST(4), ST(0)
native_0048a6ba:
    FXCH ST(3)
native_0048a6bc:
    FADDP ST(4), ST(0)
native_0048a6be:
    FXCH ST(3)
native_0048a6c0:
    FSQRT
native_0048a6c2:
    FXCH ST(4)
native_0048a6c4:
    FSUBP ST(2), ST(0)
native_0048a6c6:
    MOV dword ptr [ECX],EDI
native_0048a6c8:
    FXCH ST(2)
native_0048a6ca:
    FST dword ptr [ECX + 0x4]
native_0048a6cd:
    FXCH ST(2)
native_0048a6cf:
    FST dword ptr [ECX + 0x8]
native_0048a6d2:
    MOV dword ptr [ECX + 0xc],EAX
native_0048a6d5:
    FXCH ST(2)
native_0048a6d7:
    FST dword ptr [ECX + 0x10]
native_0048a6da:
    FSUB st(0), ST(0)
native_0048a6dc:
    FXCH ST(2)
native_0048a6de:
    FST dword ptr [ECX + 0x14]
native_0048a6e1:
    FSUB st(0), ST(0)
native_0048a6e3:
    FXCH ST(3)
native_0048a6e5:
    FST dword ptr [ECX + 0x60]
native_0048a6e8:
    FMUL st(0), ST(0)
native_0048a6ea:
    FSTP dword ptr [ECX + 0x64]
native_0048a6ed:
    FST dword ptr [ECX + 0x18]
native_0048a6f0:
    FXCH ST(1)
native_0048a6f2:
    FST dword ptr [ECX + 0x1c]
native_0048a6f5:
    FXCH ST(1)
native_0048a6f7:
    FMUL st(0), ST(0)
native_0048a6f9:
    FXCH ST(1)
native_0048a6fb:
    FMUL st(0), ST(0)
native_0048a6fd:
    FXCH ST(2)
native_0048a6ff:
    FST dword ptr [ECX + 0x20]
native_0048a702:
    FXCH ST(2)
native_0048a704:
    FADDP ST(1), ST(0)
native_0048a706:
    FXCH ST(1)
native_0048a708:
    FMUL st(0), ST(0)
native_0048a70a:
    FADDP ST(1), ST(0)
native_0048a70c:
    FLD dword ptr [preparationConstant008fabb4]
native_0048a712:
    FCOM ST(1)
native_0048a714:
    FNSTSW AX
native_0048a716:
    SAHF
native_0048a717:
    JBE native_0048a71b
native_0048a719:
    FST ST(1)
native_0048a71b:
    FSTP ST(0)
native_0048a71d:
    FST dword ptr [ECX + 0x6c]
native_0048a720:
    FSQRT
native_0048a722:
    FST dword ptr [ECX + 0x68]
native_0048a725:
    FCOM dword ptr [preparationConstant008fabb8]
native_0048a72b:
    FNSTSW AX
native_0048a72d:
    SAHF
native_0048a72e:
    JZ native_0048ac21
native_0048a734:
    FLD dword ptr [ECX + 0x18]
native_0048a737:
    FDIV st(0), ST(1)
native_0048a739:
    FSTP dword ptr [ECX + 0x18]
native_0048a73c:
    FLD dword ptr [ECX + 0x1c]
native_0048a73f:
    FDIV st(0), ST(1)
native_0048a741:
    FST dword ptr [ECX + 0x1c]
native_0048a744:
    FLD dword ptr [ECX + 0x20]
native_0048a747:
    FDIVRP ST(2), ST(0)
native_0048a749:
    FXCH ST(1)
native_0048a74b:
    FST dword ptr [ECX + 0x20]
native_0048a74e:
    FLD dword ptr [ECX + 0x18]
native_0048a751:
    FCHS
native_0048a753:
    FXCH ST(2)
native_0048a755:
    FCHS
native_0048a757:
    FXCH ST(1)
native_0048a759:
    FCHS
native_0048a75b:
    FXCH ST(2)
native_0048a75d:
    FMUL dword ptr [ECX]
native_0048a75f:
    FXCH ST(1)
native_0048a761:
    FMUL dword ptr [ECX + 0x4]
native_0048a764:
    FADDP ST(1), ST(0)
native_0048a766:
    FXCH ST(1)
native_0048a768:
    FMUL dword ptr [ECX + 0x8]
native_0048a76b:
    FADDP ST(1), ST(0)
native_0048a76d:
    FSTP dword ptr [ECX + 0x70]
native_0048a770:
    FLD dword ptr [ECX + 0x18]
native_0048a773:
    FMUL dword ptr [ECX + 0xc]
native_0048a776:
    FLD dword ptr [ECX + 0x1c]
native_0048a779:
    FMUL dword ptr [ECX + 0x10]
native_0048a77c:
    FADD ST(1), ST(0)
native_0048a77e:
    FLD dword ptr [ECX + 0x20]
native_0048a781:
    FMUL dword ptr [ECX + 0x14]
native_0048a784:
    FADD ST(2), ST(0)
native_0048a786:
    FXCH ST(2)
native_0048a788:
    FST dword ptr [ECX + 0x74]
native_0048a78b:
    JMP native_0048abf7
native_0048a790:
    FXCH ST(1)
native_0048a792:
    FCOM ST(2)
native_0048a794:
    FNSTSW AX
native_0048a796:
    SAHF
native_0048a797:
    JC native_0048a9c7
native_0048a79d:
    FCOM ST(1)
native_0048a79f:
    FNSTSW AX
native_0048a7a1:
    SAHF
native_0048a7a2:
    JC native_0048a9c7
native_0048a7a8:
    FSTP ST(0)
native_0048a7aa:
    FCOM ST(1)
native_0048a7ac:
    FNSTSW AX
native_0048a7ae:
    SAHF
native_0048a7af:
    JA native_0048a8be
native_0048a7b5:
    FLD dword ptr [EDX]
native_0048a7b7:
    MOV EDI,dword ptr [EDX + 0x4]
native_0048a7ba:
    MOV EAX,dword ptr [EDX + 0x10]
native_0048a7bd:
    FADD dword ptr [EDX + 0xc]
native_0048a7c0:
    FXCH ST(2)
native_0048a7c2:
    FMUL st(0), ST(0)
native_0048a7c4:
    FXCH ST(1)
native_0048a7c6:
    FMUL st(0), ST(0)
native_0048a7c8:
    FLD dword ptr [preparationConstant008fabac]
native_0048a7ce:
    FMUL ST(3), ST(0)
native_0048a7d0:
    FLD dword ptr [EDX + 0x4]
native_0048a7d3:
    FLD dword ptr [EDX + 0x8]
native_0048a7d6:
    FADD dword ptr [EDX + 0x14]
native_0048a7d9:
    FMULP ST(2), ST(0)
native_0048a7db:
    FLD dword ptr [EDX + 0x10]
native_0048a7de:
    FSUBRP ST(1), ST(0)
native_0048a7e0:
    FLD dword ptr [preparationConstant008fabb0]
native_0048a7e6:
    FMUL ST(4), ST(0)
native_0048a7e8:
    FMULP ST(3), ST(0)
native_0048a7ea:
    FXCH ST(2)
native_0048a7ec:
    FADDP ST(3), ST(0)
native_0048a7ee:
    FXCH ST(2)
native_0048a7f0:
    FSQRT
native_0048a7f2:
    FXCH ST(3)
native_0048a7f4:
    FST dword ptr [ECX]
native_0048a7f6:
    MOV dword ptr [ECX + 0x4],EDI
native_0048a7f9:
    FXCH ST(2)
native_0048a7fb:
    FST dword ptr [ECX + 0x8]
native_0048a7fe:
    FXCH ST(2)
native_0048a800:
    FST dword ptr [ECX + 0xc]
native_0048a803:
    MOV dword ptr [ECX + 0x10],EAX
native_0048a806:
    FSUB st(0), ST(0)
native_0048a808:
    FXCH ST(2)
native_0048a80a:
    FST dword ptr [ECX + 0x14]
native_0048a80d:
    FSUB st(0), ST(0)
native_0048a80f:
    FXCH ST(3)
native_0048a811:
    FST dword ptr [ECX + 0x60]
native_0048a814:
    FMUL st(0), ST(0)
native_0048a816:
    FSTP dword ptr [ECX + 0x64]
native_0048a819:
    FXCH ST(1)
native_0048a81b:
    FST dword ptr [ECX + 0x18]
native_0048a81e:
    FXCH ST(1)
native_0048a820:
    FST dword ptr [ECX + 0x1c]
native_0048a823:
    FXCH ST(1)
native_0048a825:
    FMUL st(0), ST(0)
native_0048a827:
    FXCH ST(1)
native_0048a829:
    FMUL st(0), ST(0)
native_0048a82b:
    FXCH ST(2)
native_0048a82d:
    FST dword ptr [ECX + 0x20]
native_0048a830:
    FXCH ST(2)
native_0048a832:
    FADDP ST(1), ST(0)
native_0048a834:
    FXCH ST(1)
native_0048a836:
    FMUL st(0), ST(0)
native_0048a838:
    FADDP ST(1), ST(0)
native_0048a83a:
    FLD dword ptr [preparationConstant008fabb4]
native_0048a840:
    FCOM ST(1)
native_0048a842:
    FNSTSW AX
native_0048a844:
    SAHF
native_0048a845:
    JBE native_0048a849
native_0048a847:
    FST ST(1)
native_0048a849:
    FSTP ST(0)
native_0048a84b:
    FST dword ptr [ECX + 0x6c]
native_0048a84e:
    FSQRT
native_0048a850:
    FST dword ptr [ECX + 0x68]
native_0048a853:
    FCOM dword ptr [preparationConstant008fabb8]
native_0048a859:
    FNSTSW AX
native_0048a85b:
    SAHF
native_0048a85c:
    JZ native_0048ac3f
native_0048a862:
    FLD dword ptr [ECX + 0x18]
native_0048a865:
    FDIV st(0), ST(1)
native_0048a867:
    FSTP dword ptr [ECX + 0x18]
native_0048a86a:
    FLD dword ptr [ECX + 0x1c]
native_0048a86d:
    FDIV st(0), ST(1)
native_0048a86f:
    FST dword ptr [ECX + 0x1c]
native_0048a872:
    FLD dword ptr [ECX + 0x20]
native_0048a875:
    FDIVRP ST(2), ST(0)
native_0048a877:
    FXCH ST(1)
native_0048a879:
    FST dword ptr [ECX + 0x20]
native_0048a87c:
    FLD dword ptr [ECX + 0x18]
native_0048a87f:
    FCHS
native_0048a881:
    FXCH ST(2)
native_0048a883:
    FCHS
native_0048a885:
    FXCH ST(1)
native_0048a887:
    FCHS
native_0048a889:
    FXCH ST(2)
native_0048a88b:
    FMUL dword ptr [ECX]
native_0048a88d:
    FXCH ST(1)
native_0048a88f:
    FMUL dword ptr [ECX + 0x4]
native_0048a892:
    FADDP ST(1), ST(0)
native_0048a894:
    FXCH ST(1)
native_0048a896:
    FMUL dword ptr [ECX + 0x8]
native_0048a899:
    FADDP ST(1), ST(0)
native_0048a89b:
    FSTP dword ptr [ECX + 0x70]
native_0048a89e:
    FLD dword ptr [ECX + 0x18]
native_0048a8a1:
    FMUL dword ptr [ECX + 0xc]
native_0048a8a4:
    FLD dword ptr [ECX + 0x1c]
native_0048a8a7:
    FMUL dword ptr [ECX + 0x10]
native_0048a8aa:
    FADD ST(1), ST(0)
native_0048a8ac:
    FLD dword ptr [ECX + 0x20]
native_0048a8af:
    FMUL dword ptr [ECX + 0x14]
native_0048a8b2:
    FADD ST(2), ST(0)
native_0048a8b4:
    FXCH ST(2)
native_0048a8b6:
    FST dword ptr [ECX + 0x74]
native_0048a8b9:
    JMP native_0048abf7
native_0048a8be:
    FLD dword ptr [EDX]
native_0048a8c0:
    MOV EDI,dword ptr [EDX + 0x4]
native_0048a8c3:
    MOV EAX,dword ptr [EDX + 0x10]
native_0048a8c6:
    FADD dword ptr [EDX + 0xc]
native_0048a8c9:
    FXCH ST(2)
native_0048a8cb:
    FMUL st(0), ST(0)
native_0048a8cd:
    FXCH ST(1)
native_0048a8cf:
    FMUL st(0), ST(0)
native_0048a8d1:
    FLD dword ptr [preparationConstant008fabac]
native_0048a8d7:
    FMUL ST(3), ST(0)
native_0048a8d9:
    FLD dword ptr [EDX + 0x4]
native_0048a8dc:
    FLD dword ptr [EDX + 0x8]
native_0048a8df:
    FADD dword ptr [EDX + 0x14]
native_0048a8e2:
    FMULP ST(2), ST(0)
native_0048a8e4:
    FLD dword ptr [EDX + 0x10]
native_0048a8e7:
    FSUBRP ST(1), ST(0)
native_0048a8e9:
    FLD dword ptr [preparationConstant008fabb0]
native_0048a8ef:
    FMUL ST(4), ST(0)
native_0048a8f1:
    FMULP ST(3), ST(0)
native_0048a8f3:
    FXCH ST(2)
native_0048a8f5:
    FADDP ST(3), ST(0)
native_0048a8f7:
    FXCH ST(2)
native_0048a8f9:
    FSQRT
native_0048a8fb:
    FXCH ST(3)
native_0048a8fd:
    FST dword ptr [ECX]
native_0048a8ff:
    MOV dword ptr [ECX + 0x4],EDI
native_0048a902:
    FXCH ST(2)
native_0048a904:
    FST dword ptr [ECX + 0x8]
native_0048a907:
    FXCH ST(2)
native_0048a909:
    FST dword ptr [ECX + 0xc]
native_0048a90c:
    MOV dword ptr [ECX + 0x10],EAX
native_0048a90f:
    FSUB st(0), ST(0)
native_0048a911:
    FXCH ST(2)
native_0048a913:
    FST dword ptr [ECX + 0x14]
native_0048a916:
    FSUB st(0), ST(0)
native_0048a918:
    FXCH ST(3)
native_0048a91a:
    FST dword ptr [ECX + 0x60]
native_0048a91d:
    FMUL st(0), ST(0)
native_0048a91f:
    FSTP dword ptr [ECX + 0x64]
native_0048a922:
    FXCH ST(1)
native_0048a924:
    FST dword ptr [ECX + 0x18]
native_0048a927:
    FXCH ST(1)
native_0048a929:
    FST dword ptr [ECX + 0x1c]
native_0048a92c:
    FXCH ST(1)
native_0048a92e:
    FMUL st(0), ST(0)
native_0048a930:
    FXCH ST(1)
native_0048a932:
    FMUL st(0), ST(0)
native_0048a934:
    FXCH ST(2)
native_0048a936:
    FST dword ptr [ECX + 0x20]
native_0048a939:
    FXCH ST(2)
native_0048a93b:
    FADDP ST(1), ST(0)
native_0048a93d:
    FXCH ST(1)
native_0048a93f:
    FMUL st(0), ST(0)
native_0048a941:
    FADDP ST(1), ST(0)
native_0048a943:
    FLD dword ptr [preparationConstant008fabb4]
native_0048a949:
    FCOM ST(1)
native_0048a94b:
    FNSTSW AX
native_0048a94d:
    SAHF
native_0048a94e:
    JBE native_0048a952
native_0048a950:
    FST ST(1)
native_0048a952:
    FSTP ST(0)
native_0048a954:
    FST dword ptr [ECX + 0x6c]
native_0048a957:
    FSQRT
native_0048a959:
    FST dword ptr [ECX + 0x68]
native_0048a95c:
    FCOM dword ptr [preparationConstant008fabb8]
native_0048a962:
    FNSTSW AX
native_0048a964:
    SAHF
native_0048a965:
    JZ native_0048ac5d
native_0048a96b:
    FLD dword ptr [ECX + 0x18]
native_0048a96e:
    FDIV st(0), ST(1)
native_0048a970:
    FSTP dword ptr [ECX + 0x18]
native_0048a973:
    FLD dword ptr [ECX + 0x1c]
native_0048a976:
    FDIV st(0), ST(1)
native_0048a978:
    FST dword ptr [ECX + 0x1c]
native_0048a97b:
    FLD dword ptr [ECX + 0x20]
native_0048a97e:
    FDIVRP ST(2), ST(0)
native_0048a980:
    FXCH ST(1)
native_0048a982:
    FST dword ptr [ECX + 0x20]
native_0048a985:
    FLD dword ptr [ECX + 0x18]
native_0048a988:
    FCHS
native_0048a98a:
    FXCH ST(2)
native_0048a98c:
    FCHS
native_0048a98e:
    FXCH ST(1)
native_0048a990:
    FCHS
native_0048a992:
    FXCH ST(2)
native_0048a994:
    FMUL dword ptr [ECX]
native_0048a996:
    FXCH ST(1)
native_0048a998:
    FMUL dword ptr [ECX + 0x4]
native_0048a99b:
    FADDP ST(1), ST(0)
native_0048a99d:
    FXCH ST(1)
native_0048a99f:
    FMUL dword ptr [ECX + 0x8]
native_0048a9a2:
    FADDP ST(1), ST(0)
native_0048a9a4:
    FSTP dword ptr [ECX + 0x70]
native_0048a9a7:
    FLD dword ptr [ECX + 0x18]
native_0048a9aa:
    FMUL dword ptr [ECX + 0xc]
native_0048a9ad:
    FLD dword ptr [ECX + 0x1c]
native_0048a9b0:
    FMUL dword ptr [ECX + 0x10]
native_0048a9b3:
    FADD ST(1), ST(0)
native_0048a9b5:
    FLD dword ptr [ECX + 0x20]
native_0048a9b8:
    FMUL dword ptr [ECX + 0x14]
native_0048a9bb:
    FADD ST(2), ST(0)
native_0048a9bd:
    FXCH ST(2)
native_0048a9bf:
    FST dword ptr [ECX + 0x74]
native_0048a9c2:
    JMP native_0048abf7
native_0048a9c7:
    FXCH ST(1)
native_0048a9c9:
    FCOM ST(2)
native_0048a9cb:
    FNSTSW AX
native_0048a9cd:
    SAHF
native_0048a9ce:
    FXCH ST(2)
native_0048a9d0:
    FXCH ST(1)
native_0048a9d2:
    FXCH ST(2)
native_0048a9d4:
    JC native_0048abf7
native_0048a9da:
    FCOM ST(2)
native_0048a9dc:
    FNSTSW AX
native_0048a9de:
    SAHF
native_0048a9df:
    JC native_0048abf7
native_0048a9e5:
    FSTP ST(0)
native_0048a9e7:
    FCOM ST(1)
native_0048a9e9:
    FNSTSW AX
native_0048a9eb:
    SAHF
native_0048a9ec:
    JA native_0048aaf7
native_0048a9f2:
    FLD dword ptr [EDX]
native_0048a9f4:
    MOV EDI,dword ptr [EDX + 0x8]
native_0048a9f7:
    MOV EAX,dword ptr [EDX + 0x14]
native_0048a9fa:
    FADD dword ptr [EDX + 0xc]
native_0048a9fd:
    FXCH ST(1)
native_0048a9ff:
    FMUL st(0), ST(0)
native_0048aa01:
    FXCH ST(2)
native_0048aa03:
    FMUL st(0), ST(0)
native_0048aa05:
    FLD dword ptr [preparationConstant008fabac]
native_0048aa0b:
    FMUL ST(2), ST(0)
native_0048aa0d:
    FLD dword ptr [EDX + 0x4]
native_0048aa10:
    FADD dword ptr [EDX + 0x10]
native_0048aa13:
    FMULP ST(1), ST(0)
native_0048aa15:
    FLD dword ptr [EDX + 0x8]
native_0048aa18:
    FLD dword ptr [EDX + 0x14]
native_0048aa1b:
    FSUBRP ST(1), ST(0)
native_0048aa1d:
    FLD dword ptr [preparationConstant008fabb0]
native_0048aa23:
    FMUL ST(5), ST(0)
native_0048aa25:
    FMULP ST(3), ST(0)
native_0048aa27:
    FXCH ST(2)
native_0048aa29:
    FADDP ST(4), ST(0)
native_0048aa2b:
    FXCH ST(3)
native_0048aa2d:
    FSQRT
native_0048aa2f:
    FXCH ST(2)
native_0048aa31:
    FST dword ptr [ECX]
native_0048aa33:
    FXCH ST(3)
native_0048aa35:
    FST dword ptr [ECX + 0x4]
native_0048aa38:
    MOV dword ptr [ECX + 0x8],EDI
native_0048aa3b:
    FXCH ST(3)
native_0048aa3d:
    FST dword ptr [ECX + 0xc]
native_0048aa40:
    FXCH ST(3)
native_0048aa42:
    FST dword ptr [ECX + 0x10]
native_0048aa45:
    FXCH ST(3)
native_0048aa47:
    FSUB st(0), ST(0)
native_0048aa49:
    FXCH ST(3)
native_0048aa4b:
    FSUB st(0), ST(0)
native_0048aa4d:
    MOV dword ptr [ECX + 0x14],EAX
native_0048aa50:
    FXCH ST(2)
native_0048aa52:
    FST dword ptr [ECX + 0x60]
native_0048aa55:
    FMUL st(0), ST(0)
native_0048aa57:
    FSTP dword ptr [ECX + 0x64]
native_0048aa5a:
    FXCH ST(2)
native_0048aa5c:
    FST dword ptr [ECX + 0x18]
native_0048aa5f:
    FMUL st(0), ST(0)
native_0048aa61:
    FXCH ST(1)
native_0048aa63:
    FST dword ptr [ECX + 0x1c]
native_0048aa66:
    FMUL st(0), ST(0)
native_0048aa68:
    FADDP ST(1), ST(0)
native_0048aa6a:
    FXCH ST(1)
native_0048aa6c:
    FST dword ptr [ECX + 0x20]
native_0048aa6f:
    FMUL st(0), ST(0)
native_0048aa71:
    FADDP ST(1), ST(0)
native_0048aa73:
    FLD dword ptr [preparationConstant008fabb4]
native_0048aa79:
    FCOM ST(1)
native_0048aa7b:
    FNSTSW AX
native_0048aa7d:
    SAHF
native_0048aa7e:
    JBE native_0048aa82
native_0048aa80:
    FST ST(1)
native_0048aa82:
    FSTP ST(0)
native_0048aa84:
    FST dword ptr [ECX + 0x6c]
native_0048aa87:
    FSQRT
native_0048aa89:
    FST dword ptr [ECX + 0x68]
native_0048aa8c:
    FCOM dword ptr [preparationConstant008fabb8]
native_0048aa92:
    FNSTSW AX
native_0048aa94:
    SAHF
native_0048aa95:
    JZ native_0048ac7b
native_0048aa9b:
    FLD dword ptr [ECX + 0x18]
native_0048aa9e:
    FDIV st(0), ST(1)
native_0048aaa0:
    FSTP dword ptr [ECX + 0x18]
native_0048aaa3:
    FLD dword ptr [ECX + 0x1c]
native_0048aaa6:
    FDIV st(0), ST(1)
native_0048aaa8:
    FST dword ptr [ECX + 0x1c]
native_0048aaab:
    FLD dword ptr [ECX + 0x20]
native_0048aaae:
    FDIVRP ST(2), ST(0)
native_0048aab0:
    FXCH ST(1)
native_0048aab2:
    FST dword ptr [ECX + 0x20]
native_0048aab5:
    FLD dword ptr [ECX + 0x18]
native_0048aab8:
    FCHS
native_0048aaba:
    FXCH ST(2)
native_0048aabc:
    FCHS
native_0048aabe:
    FXCH ST(1)
native_0048aac0:
    FCHS
native_0048aac2:
    FXCH ST(2)
native_0048aac4:
    FMUL dword ptr [ECX]
native_0048aac6:
    FXCH ST(1)
native_0048aac8:
    FMUL dword ptr [ECX + 0x4]
native_0048aacb:
    FADDP ST(1), ST(0)
native_0048aacd:
    FXCH ST(1)
native_0048aacf:
    FMUL dword ptr [ECX + 0x8]
native_0048aad2:
    FADDP ST(1), ST(0)
native_0048aad4:
    FSTP dword ptr [ECX + 0x70]
native_0048aad7:
    FLD dword ptr [ECX + 0x18]
native_0048aada:
    FMUL dword ptr [ECX + 0xc]
native_0048aadd:
    FLD dword ptr [ECX + 0x1c]
native_0048aae0:
    FMUL dword ptr [ECX + 0x10]
native_0048aae3:
    FADD ST(1), ST(0)
native_0048aae5:
    FLD dword ptr [ECX + 0x20]
native_0048aae8:
    FMUL dword ptr [ECX + 0x14]
native_0048aaeb:
    FADD ST(2), ST(0)
native_0048aaed:
    FXCH ST(2)
native_0048aaef:
    FST dword ptr [ECX + 0x74]
native_0048aaf2:
    JMP native_0048abf7
native_0048aaf7:
    FLD dword ptr [EDX]
native_0048aaf9:
    MOV EDI,dword ptr [EDX + 0x8]
native_0048aafc:
    MOV EAX,dword ptr [EDX + 0x14]
native_0048aaff:
    FADD dword ptr [EDX + 0xc]
native_0048ab02:
    FXCH ST(1)
native_0048ab04:
    FMUL st(0), ST(0)
native_0048ab06:
    FXCH ST(2)
native_0048ab08:
    FMUL st(0), ST(0)
native_0048ab0a:
    FLD dword ptr [preparationConstant008fabac]
native_0048ab10:
    FMUL ST(2), ST(0)
native_0048ab12:
    FLD dword ptr [EDX + 0x4]
native_0048ab15:
    FADD dword ptr [EDX + 0x10]
native_0048ab18:
    FMULP ST(1), ST(0)
native_0048ab1a:
    FLD dword ptr [EDX + 0x8]
native_0048ab1d:
    FLD dword ptr [EDX + 0x14]
native_0048ab20:
    FSUBRP ST(1), ST(0)
native_0048ab22:
    FLD dword ptr [preparationConstant008fabb0]
native_0048ab28:
    FMUL ST(5), ST(0)
native_0048ab2a:
    FMULP ST(3), ST(0)
native_0048ab2c:
    FXCH ST(2)
native_0048ab2e:
    FADDP ST(4), ST(0)
native_0048ab30:
    FXCH ST(3)
native_0048ab32:
    FSQRT
native_0048ab34:
    FXCH ST(2)
native_0048ab36:
    FST dword ptr [ECX]
native_0048ab38:
    FXCH ST(3)
native_0048ab3a:
    FST dword ptr [ECX + 0x4]
native_0048ab3d:
    MOV dword ptr [ECX + 0x8],EDI
native_0048ab40:
    FXCH ST(3)
native_0048ab42:
    FST dword ptr [ECX + 0xc]
native_0048ab45:
    FXCH ST(3)
native_0048ab47:
    FST dword ptr [ECX + 0x10]
native_0048ab4a:
    FXCH ST(3)
native_0048ab4c:
    FSUB st(0), ST(0)
native_0048ab4e:
    FXCH ST(3)
native_0048ab50:
    FSUB st(0), ST(0)
native_0048ab52:
    MOV dword ptr [ECX + 0x14],EAX
native_0048ab55:
    FXCH ST(2)
native_0048ab57:
    FST dword ptr [ECX + 0x60]
native_0048ab5a:
    FMUL st(0), ST(0)
native_0048ab5c:
    FSTP dword ptr [ECX + 0x64]
native_0048ab5f:
    FXCH ST(2)
native_0048ab61:
    FST dword ptr [ECX + 0x18]
native_0048ab64:
    FMUL st(0), ST(0)
native_0048ab66:
    FXCH ST(1)
native_0048ab68:
    FST dword ptr [ECX + 0x1c]
native_0048ab6b:
    FMUL st(0), ST(0)
native_0048ab6d:
    FADDP ST(1), ST(0)
native_0048ab6f:
    FXCH ST(1)
native_0048ab71:
    FST dword ptr [ECX + 0x20]
native_0048ab74:
    FMUL st(0), ST(0)
native_0048ab76:
    FADDP ST(1), ST(0)
native_0048ab78:
    FLD dword ptr [preparationConstant008fabb4]
native_0048ab7e:
    FCOM ST(1)
native_0048ab80:
    FNSTSW AX
native_0048ab82:
    SAHF
native_0048ab83:
    JBE native_0048ab87
native_0048ab85:
    FST ST(1)
native_0048ab87:
    FSTP ST(0)
native_0048ab89:
    FST dword ptr [ECX + 0x6c]
native_0048ab8c:
    FSQRT
native_0048ab8e:
    FST dword ptr [ECX + 0x68]
native_0048ab91:
    FCOM dword ptr [preparationConstant008fabb8]
native_0048ab97:
    FNSTSW AX
native_0048ab99:
    SAHF
native_0048ab9a:
    JZ native_0048ac99
native_0048aba0:
    FLD dword ptr [ECX + 0x18]
native_0048aba3:
    FDIV st(0), ST(1)
native_0048aba5:
    FSTP dword ptr [ECX + 0x18]
native_0048aba8:
    FLD dword ptr [ECX + 0x1c]
native_0048abab:
    FDIV st(0), ST(1)
native_0048abad:
    FST dword ptr [ECX + 0x1c]
native_0048abb0:
    FLD dword ptr [ECX + 0x20]
native_0048abb3:
    FDIVRP ST(2), ST(0)
native_0048abb5:
    FXCH ST(1)
native_0048abb7:
    FST dword ptr [ECX + 0x20]
native_0048abba:
    FLD dword ptr [ECX + 0x18]
native_0048abbd:
    FCHS
native_0048abbf:
    FXCH ST(2)
native_0048abc1:
    FCHS
native_0048abc3:
    FXCH ST(1)
native_0048abc5:
    FCHS
native_0048abc7:
    FXCH ST(2)
native_0048abc9:
    FMUL dword ptr [ECX]
native_0048abcb:
    FXCH ST(1)
native_0048abcd:
    FMUL dword ptr [ECX + 0x4]
native_0048abd0:
    FADDP ST(1), ST(0)
native_0048abd2:
    FXCH ST(1)
native_0048abd4:
    FMUL dword ptr [ECX + 0x8]
native_0048abd7:
    FADDP ST(1), ST(0)
native_0048abd9:
    FSTP dword ptr [ECX + 0x70]
native_0048abdc:
    FLD dword ptr [ECX + 0x18]
native_0048abdf:
    FMUL dword ptr [ECX + 0xc]
native_0048abe2:
    FLD dword ptr [ECX + 0x1c]
native_0048abe5:
    FMUL dword ptr [ECX + 0x10]
native_0048abe8:
    FADD ST(1), ST(0)
native_0048abea:
    FLD dword ptr [ECX + 0x20]
native_0048abed:
    FMUL dword ptr [ECX + 0x14]
native_0048abf0:
    FADD ST(2), ST(0)
native_0048abf2:
    FXCH ST(2)
native_0048abf4:
    FST dword ptr [ECX + 0x74]
native_0048abf7:
    FSTP ST(0)
native_0048abf9:
    FSTP ST(1)
native_0048abfb:
    FSTP ST(0)
native_0048abfd:
    POP ECX
native_0048abfe:
    POP EDI
native_0048abff:
    MOV ESP,EBP
native_0048ac01:
    POP EBP
native_0048ac02:
    RET
native_0048ac03:
    FSTP ST(0)
native_0048ac05:
    MOV dword ptr [ECX + 0x18],0x3f800000
native_0048ac0c:
    XOR EAX,EAX
native_0048ac0e:
    XOR EDX,EDX
native_0048ac10:
    MOV dword ptr [ECX + 0x1c],EAX
native_0048ac13:
    MOV dword ptr [ECX + 0x20],EDX
native_0048ac16:
    FLD dword ptr [ECX + 0x1c]
native_0048ac19:
    FLD dword ptr [ECX + 0x20]
native_0048ac1c:
    JMP native_0048a648
native_0048ac21:
    FSTP ST(0)
native_0048ac23:
    MOV dword ptr [ECX + 0x18],0x3f800000
native_0048ac2a:
    XOR EAX,EAX
native_0048ac2c:
    XOR EDX,EDX
native_0048ac2e:
    MOV dword ptr [ECX + 0x1c],EAX
native_0048ac31:
    MOV dword ptr [ECX + 0x20],EDX
native_0048ac34:
    FLD dword ptr [ECX + 0x1c]
native_0048ac37:
    FLD dword ptr [ECX + 0x20]
native_0048ac3a:
    JMP native_0048a74e
native_0048ac3f:
    FSTP ST(0)
native_0048ac41:
    MOV dword ptr [ECX + 0x18],0x3f800000
native_0048ac48:
    XOR EAX,EAX
native_0048ac4a:
    XOR EDX,EDX
native_0048ac4c:
    MOV dword ptr [ECX + 0x1c],EAX
native_0048ac4f:
    MOV dword ptr [ECX + 0x20],EDX
native_0048ac52:
    FLD dword ptr [ECX + 0x1c]
native_0048ac55:
    FLD dword ptr [ECX + 0x20]
native_0048ac58:
    JMP native_0048a87c
native_0048ac5d:
    FSTP ST(0)
native_0048ac5f:
    MOV dword ptr [ECX + 0x18],0x3f800000
native_0048ac66:
    XOR EAX,EAX
native_0048ac68:
    XOR EDX,EDX
native_0048ac6a:
    MOV dword ptr [ECX + 0x1c],EAX
native_0048ac6d:
    MOV dword ptr [ECX + 0x20],EDX
native_0048ac70:
    FLD dword ptr [ECX + 0x1c]
native_0048ac73:
    FLD dword ptr [ECX + 0x20]
native_0048ac76:
    JMP native_0048a985
native_0048ac7b:
    FSTP ST(0)
native_0048ac7d:
    MOV dword ptr [ECX + 0x18],0x3f800000
native_0048ac84:
    XOR EAX,EAX
native_0048ac86:
    XOR EDX,EDX
native_0048ac88:
    MOV dword ptr [ECX + 0x1c],EAX
native_0048ac8b:
    MOV dword ptr [ECX + 0x20],EDX
native_0048ac8e:
    FLD dword ptr [ECX + 0x1c]
native_0048ac91:
    FLD dword ptr [ECX + 0x20]
native_0048ac94:
    JMP native_0048aab5
native_0048ac99:
    FSTP ST(0)
native_0048ac9b:
    MOV dword ptr [ECX + 0x18],0x3f800000
native_0048aca2:
    XOR EAX,EAX
native_0048aca4:
    XOR EDX,EDX
native_0048aca6:
    MOV dword ptr [ECX + 0x1c],EAX
native_0048aca9:
    MOV dword ptr [ECX + 0x20],EDX
native_0048acac:
    FLD dword ptr [ECX + 0x1c]
native_0048acaf:
    FLD dword ptr [ECX + 0x20]
native_0048acb2:
    JMP native_0048abba
