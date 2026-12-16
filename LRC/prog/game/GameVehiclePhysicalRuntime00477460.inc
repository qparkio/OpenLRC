//Complete original00477460; recovery\native\output\garage_physical_lifecycle_tables\function_00477460.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00477460:
    PUSH EDI
physicalRuntime_00477461:
    PUSH ESI
physicalRuntime_00477462:
    PUSH EBP
physicalRuntime_00477463:
    SUB ESP,0x128
physicalRuntime_00477469:
    MOV EBP,ECX
physicalRuntime_0047746b:
    MOV ECX,EBP
physicalRuntime_0047746d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a764]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00477473:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_00477477:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931300]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_0047747d:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_00477481:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009312b0]
    MOV dword ptr [EDX],EBP
    POP EDX
physicalRuntime_00477487:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal0092a764]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0047748d:
    CALL Native004780e8
physicalRuntime_00477492:
    MOV EAX,dword ptr [EBP]
physicalRuntime_00477495:
    MOV ECX,EBP
physicalRuntime_00477497:
    CALL dword ptr [EAX + 0x1c]
physicalRuntime_0047749a:
    MOV EDX,dword ptr [EBP]
physicalRuntime_0047749d:
    LEA EAX,[ESP + 0xb0]
physicalRuntime_004774a4:
    MOV ECX,EBP
physicalRuntime_004774a6:
    PUSH EAX
physicalRuntime_004774a7:
    CALL dword ptr [EDX]
physicalRuntime_004774a9:
    MOV EAX,0x7f7fffff
physicalRuntime_004774ae:
    MOV EDX,0xff7fffff
physicalRuntime_004774b3:
    CMP dword ptr [EBP + 0x1f0],0x0
physicalRuntime_004774ba:
    MOV dword ptr [ESP + 0x80],EAX
physicalRuntime_004774c1:
    MOV dword ptr [ESP + 0x84],EAX
physicalRuntime_004774c8:
    MOV dword ptr [ESP + 0x88],EAX
physicalRuntime_004774cf:
    MOV EAX,0x0
physicalRuntime_004774d4:
    MOV dword ptr [EBP + 0x238],0x7f7fffff
physicalRuntime_004774de:
    MOV dword ptr [EBP + 0x23c],0x7f7fffff
physicalRuntime_004774e8:
    MOV dword ptr [EBP + 0x240],0x7f7fffff
physicalRuntime_004774f2:
    MOV dword ptr [ESP + 0x74],EDX
physicalRuntime_004774f6:
    MOV dword ptr [ESP + 0x78],EDX
physicalRuntime_004774fa:
    MOV dword ptr [ESP + 0x7c],EDX
physicalRuntime_004774fe:
    MOV dword ptr [EBP + 0x244],0xff7fffff
physicalRuntime_00477508:
    MOV dword ptr [EBP + 0x248],0xff7fffff
physicalRuntime_00477512:
    MOV dword ptr [EBP + 0x24c],0xff7fffff
physicalRuntime_0047751c:
    JLE physicalRuntime_004780ba
physicalRuntime_00477522:
    LEA ESI,[ESP + 0xc8]
physicalRuntime_00477529:
    LEA EDI,[ESP + 0xd0]
physicalRuntime_00477530:
    LEA ECX,[ESP + 0xcc]
physicalRuntime_00477537:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0047753a:
    ADD EDX,EDX
physicalRuntime_0047753c:
    SUB EDX,EAX
physicalRuntime_0047753e:
    LEA EDX,[EAX + EDX*0x4]
physicalRuntime_00477541:
    LEA EDX,[EAX + EDX*0x4]
physicalRuntime_00477544:
    ADD EDX,EDX
physicalRuntime_00477546:
    ADD EDX,EDX
physicalRuntime_00477548:
    ADD EDX,EDX
physicalRuntime_0047754a:
    MOV dword ptr [ESP + 0x10],ESI
physicalRuntime_0047754e:
    MOV dword ptr [ESP + 0x14],EDI
physicalRuntime_00477552:
    MOV dword ptr [ESP + 0x18],ECX
physicalRuntime_00477556:
    MOV ECX,EAX
physicalRuntime_00477558:
    MOV EDI,0x7f7fffff
physicalRuntime_0047755d:
    MOV dword ptr [ESP + 0x8],EBX
physicalRuntime_00477561:
    MOV ESI,dword ptr [EBP + 0x1f4]
physicalRuntime_00477567:
    LEA EBX,[EDX + ESI*0x1]
physicalRuntime_0047756a:
    MOV EAX,0xff7fffff
physicalRuntime_0047756f:
    MOV dword ptr [ESP + 0xa4],EDI
physicalRuntime_00477576:
    MOV dword ptr [ESP + 0xa8],EDI
physicalRuntime_0047757d:
    MOV dword ptr [ESP + 0xac],EDI
physicalRuntime_00477584:
    MOV dword ptr [ESP + 0xe0],0x7f7fffff
physicalRuntime_0047758f:
    MOV dword ptr [ESP + 0xe4],0x7f7fffff
physicalRuntime_0047759a:
    MOV dword ptr [ESP + 0xe8],0x7f7fffff
physicalRuntime_004775a5:
    MOV dword ptr [ESP + 0x98],EAX
physicalRuntime_004775ac:
    MOV dword ptr [ESP + 0x9c],EAX
physicalRuntime_004775b3:
    MOV dword ptr [ESP + 0xa0],EAX
physicalRuntime_004775ba:
    MOV dword ptr [ESP + 0xec],0xff7fffff
physicalRuntime_004775c5:
    MOV dword ptr [ESP + 0xf0],0xff7fffff
physicalRuntime_004775d0:
    MOV dword ptr [ESP + 0xf4],0xff7fffff
physicalRuntime_004775db:
    FLD dword ptr [EBX + 0xe8]
physicalRuntime_004775e1:
    FCOMP dword ptr [EBX + 0xf4]
physicalRuntime_004775e7:
    FNSTSW AX
physicalRuntime_004775e9:
    SAHF
physicalRuntime_004775ea:
    JA physicalRuntime_00477612
physicalRuntime_004775ec:
    FLD dword ptr [EDX + ESI*0x1 + 0xec]
physicalRuntime_004775f3:
    FCOMP dword ptr [EDX + ESI*0x1 + 0xf8]
physicalRuntime_004775fa:
    FNSTSW AX
physicalRuntime_004775fc:
    SAHF
physicalRuntime_004775fd:
    JA physicalRuntime_00477612
physicalRuntime_004775ff:
    FLD dword ptr [EDX + ESI*0x1 + 0xf0]
physicalRuntime_00477606:
    FCOMP dword ptr [EDX + ESI*0x1 + 0xfc]
physicalRuntime_0047760d:
    FNSTSW AX
physicalRuntime_0047760f:
    SAHF
physicalRuntime_00477610:
    JBE physicalRuntime_00477619
physicalRuntime_00477612:
    MOV EAX,0x1
physicalRuntime_00477617:
    JMP physicalRuntime_0047761b
physicalRuntime_00477619:
    XOR EAX,EAX
physicalRuntime_0047761b:
    TEST EAX,EAX
physicalRuntime_0047761d:
    JZ physicalRuntime_00477632
physicalRuntime_0047761f:
    FLD dword ptr [ESP + 0xe0]
physicalRuntime_00477626:
    FLD dword ptr [ESP + 0xec]
physicalRuntime_0047762d:
    JMP physicalRuntime_004779a3
physicalRuntime_00477632:
    XOR EAX,EAX
physicalRuntime_00477634:
    MOV dword ptr [ESP + 0x20],ESI
physicalRuntime_00477638:
    MOV dword ptr [ESP + 0x1c],EDX
physicalRuntime_0047763c:
    MOV dword ptr [ESP + 0x4],ECX
physicalRuntime_00477640:
    MOV dword ptr [ESP],EBP
physicalRuntime_00477643:
    LEA EDX,[EBX + 0xec]
physicalRuntime_00477649:
    LEA ECX,[EBX + 0x104]
physicalRuntime_0047764f:
    MOV dword ptr [ESP + 0xc],ECX
physicalRuntime_00477653:
    MOV dword ptr [ESP + 0x24],EAX
physicalRuntime_00477657:
    MOV dword ptr [ESP + 0x28],EBX
physicalRuntime_0047765b:
    MOV dword ptr [ESP + 0x48],EDX
physicalRuntime_0047765f:
    MOV ESI,dword ptr [ESP + 0x24]
physicalRuntime_00477663:
    MOV EDI,dword ptr [ESP + 0x28]
physicalRuntime_00477667:
    MOV EAX,dword ptr [ESI + EDI*0x1 + 0xe8]
physicalRuntime_0047766e:
    MOV EBX,dword ptr [EDX]
physicalRuntime_00477670:
    MOV ECX,dword ptr [ESP + 0x1c]
physicalRuntime_00477674:
    FLD dword ptr [ESI + EDI*0x1 + 0xe8]
physicalRuntime_0047767b:
    FLD dword ptr [EDX]
physicalRuntime_0047767d:
    MOV EDX,dword ptr [ESP + 0x20]
physicalRuntime_00477681:
    MOV EBP,dword ptr [ECX + EDX*0x1 + 0xf0]
physicalRuntime_00477688:
    FLD dword ptr [ECX + EDX*0x1 + 0xf0]
physicalRuntime_0047768f:
    MOV dword ptr [ESP + 0x11c],EAX
physicalRuntime_00477696:
    MOV dword ptr [ESP + 0x120],EBX
physicalRuntime_0047769d:
    MOV EBX,dword ptr [ESP + 0x10]
physicalRuntime_004776a1:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_004776a5:
    MOV dword ptr [ESP + 0x124],EBP
physicalRuntime_004776ac:
    MOV EBP,dword ptr [ESP + 0x18]
physicalRuntime_004776b0:
    FXCH ST(2)
physicalRuntime_004776b2:
    FMUL dword ptr [ESP + 0xb0]
physicalRuntime_004776b9:
    FADD dword ptr [ESP + 0xd4]
physicalRuntime_004776c0:
    FXCH ST(1)
physicalRuntime_004776c2:
    FMUL dword ptr [ESP + 0xbc]
physicalRuntime_004776c9:
    FADDP ST(1), ST(0)
physicalRuntime_004776cb:
    FXCH ST(1)
physicalRuntime_004776cd:
    FMUL dword ptr [EBX]
physicalRuntime_004776cf:
    FADDP ST(1), ST(0)
physicalRuntime_004776d1:
    FST dword ptr [ESP + 0x104]
physicalRuntime_004776d8:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_004776df:
    FMUL dword ptr [ESP + 0x11c]
physicalRuntime_004776e6:
    FADD dword ptr [ESP + 0xd8]
physicalRuntime_004776ed:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_004776f4:
    FMUL dword ptr [ESP + 0x120]
physicalRuntime_004776fb:
    FADDP ST(1), ST(0)
physicalRuntime_004776fd:
    FLD dword ptr [EBP]
physicalRuntime_00477700:
    FMUL dword ptr [ESP + 0x124]
physicalRuntime_00477707:
    FADDP ST(1), ST(0)
physicalRuntime_00477709:
    FSTP dword ptr [ESP + 0x108]
physicalRuntime_00477710:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_00477717:
    FMUL dword ptr [ESP + 0x11c]
physicalRuntime_0047771e:
    FADD dword ptr [ESP + 0xdc]
physicalRuntime_00477725:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_0047772c:
    FMUL dword ptr [ESP + 0x120]
physicalRuntime_00477733:
    FADDP ST(1), ST(0)
physicalRuntime_00477735:
    FLD dword ptr [EAX]
physicalRuntime_00477737:
    FMUL dword ptr [ESP + 0x124]
physicalRuntime_0047773e:
    FADDP ST(1), ST(0)
physicalRuntime_00477740:
    FSTP dword ptr [ESP + 0x10c]
physicalRuntime_00477747:
    FLD dword ptr [ESP + 0xe0]
physicalRuntime_0047774e:
    FCOM ST(1)
physicalRuntime_00477750:
    FNSTSW AX
physicalRuntime_00477752:
    SAHF
physicalRuntime_00477753:
    FXCH ST(1)
physicalRuntime_00477755:
    JBE physicalRuntime_00477759
physicalRuntime_00477757:
    FST ST(1)
physicalRuntime_00477759:
    FXCH ST(1)
physicalRuntime_0047775b:
    FSTP dword ptr [ESP + 0xe0]
physicalRuntime_00477762:
    FLD dword ptr [ESP + 0xec]
physicalRuntime_00477769:
    FCOM ST(1)
physicalRuntime_0047776b:
    FNSTSW AX
physicalRuntime_0047776d:
    SAHF
physicalRuntime_0047776e:
    JC physicalRuntime_00477772
physicalRuntime_00477770:
    FST ST(1)
physicalRuntime_00477772:
    FSTP ST(0)
physicalRuntime_00477774:
    FST dword ptr [ESP + 0xec]
physicalRuntime_0047777b:
    FLD dword ptr [ESP + 0x108]
physicalRuntime_00477782:
    FLD dword ptr [ESP + 0xe4]
physicalRuntime_00477789:
    FCOM ST(1)
physicalRuntime_0047778b:
    FNSTSW AX
physicalRuntime_0047778d:
    SAHF
physicalRuntime_0047778e:
    FXCH ST(1)
physicalRuntime_00477790:
    JBE physicalRuntime_00477794
physicalRuntime_00477792:
    FST ST(1)
physicalRuntime_00477794:
    FXCH ST(1)
physicalRuntime_00477796:
    FSTP dword ptr [ESP + 0xe4]
physicalRuntime_0047779d:
    FLD dword ptr [ESP + 0xf0]
physicalRuntime_004777a4:
    FCOM ST(1)
physicalRuntime_004777a6:
    FNSTSW AX
physicalRuntime_004777a8:
    SAHF
physicalRuntime_004777a9:
    JC physicalRuntime_004777ad
physicalRuntime_004777ab:
    FST ST(1)
physicalRuntime_004777ad:
    FSTP ST(0)
physicalRuntime_004777af:
    FST dword ptr [ESP + 0xf0]
physicalRuntime_004777b6:
    FLD dword ptr [ESP + 0x10c]
physicalRuntime_004777bd:
    FLD dword ptr [ESP + 0xe8]
physicalRuntime_004777c4:
    FCOM ST(1)
physicalRuntime_004777c6:
    FNSTSW AX
physicalRuntime_004777c8:
    SAHF
physicalRuntime_004777c9:
    FXCH ST(1)
physicalRuntime_004777cb:
    JBE physicalRuntime_004777cf
physicalRuntime_004777cd:
    FST ST(1)
physicalRuntime_004777cf:
    FXCH ST(1)
physicalRuntime_004777d1:
    FSTP dword ptr [ESP + 0xe8]
physicalRuntime_004777d8:
    FLD dword ptr [ESP + 0xf4]
physicalRuntime_004777df:
    FCOM ST(1)
physicalRuntime_004777e1:
    FNSTSW AX
physicalRuntime_004777e3:
    SAHF
physicalRuntime_004777e4:
    JC physicalRuntime_004777e8
physicalRuntime_004777e6:
    FST ST(1)
physicalRuntime_004777e8:
    FSTP ST(0)
physicalRuntime_004777ea:
    FST dword ptr [ESP + 0xf4]
physicalRuntime_004777f1:
    MOV EAX,dword ptr [ESI + EDI*0x1 + 0xe8]
physicalRuntime_004777f8:
    FLD dword ptr [ESI + EDI*0x1 + 0xe8]
physicalRuntime_004777ff:
    MOV EDI,dword ptr [ESP + 0x48]
physicalRuntime_00477803:
    MOV ESI,dword ptr [EDI]
physicalRuntime_00477805:
    FLD dword ptr [EDI]
physicalRuntime_00477807:
    MOV EDI,dword ptr [ECX + EDX*0x1 + 0xfc]
physicalRuntime_0047780e:
    FLD dword ptr [ECX + EDX*0x1 + 0xfc]
physicalRuntime_00477815:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_00477819:
    MOV dword ptr [ESP + 0x110],EAX
physicalRuntime_00477820:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_00477824:
    MOV dword ptr [ESP + 0x114],ESI
physicalRuntime_0047782b:
    MOV dword ptr [ESP + 0x118],EDI
physicalRuntime_00477832:
    FXCH ST(2)
physicalRuntime_00477834:
    FMUL dword ptr [ESP + 0xb0]
physicalRuntime_0047783b:
    FADD dword ptr [ESP + 0xd4]
physicalRuntime_00477842:
    FXCH ST(1)
physicalRuntime_00477844:
    FMUL dword ptr [ESP + 0xbc]
physicalRuntime_0047784b:
    FADDP ST(1), ST(0)
physicalRuntime_0047784d:
    FXCH ST(1)
physicalRuntime_0047784f:
    FMUL dword ptr [EBX]
physicalRuntime_00477851:
    FADDP ST(1), ST(0)
physicalRuntime_00477853:
    FST dword ptr [ESP + 0xf8]
physicalRuntime_0047785a:
    FLD dword ptr [ESP + 0xb4]
physicalRuntime_00477861:
    FMUL dword ptr [ESP + 0x110]
physicalRuntime_00477868:
    FADD dword ptr [ESP + 0xd8]
physicalRuntime_0047786f:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_00477876:
    FMUL dword ptr [ESP + 0x114]
physicalRuntime_0047787d:
    FADDP ST(1), ST(0)
physicalRuntime_0047787f:
    FLD dword ptr [EBP]
physicalRuntime_00477882:
    FMUL dword ptr [ESP + 0x118]
physicalRuntime_00477889:
    FADDP ST(1), ST(0)
physicalRuntime_0047788b:
    FSTP dword ptr [ESP + 0xfc]
physicalRuntime_00477892:
    FLD dword ptr [ESP + 0xb8]
physicalRuntime_00477899:
    FMUL dword ptr [ESP + 0x110]
physicalRuntime_004778a0:
    FADD dword ptr [ESP + 0xdc]
physicalRuntime_004778a7:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_004778ae:
    FMUL dword ptr [ESP + 0x114]
physicalRuntime_004778b5:
    FADDP ST(1), ST(0)
physicalRuntime_004778b7:
    FLD dword ptr [EAX]
physicalRuntime_004778b9:
    FMUL dword ptr [ESP + 0x118]
physicalRuntime_004778c0:
    FADDP ST(1), ST(0)
physicalRuntime_004778c2:
    FSTP dword ptr [ESP + 0x100]
physicalRuntime_004778c9:
    FLD dword ptr [ESP + 0xe0]
physicalRuntime_004778d0:
    FCOM ST(1)
physicalRuntime_004778d2:
    FNSTSW AX
physicalRuntime_004778d4:
    SAHF
physicalRuntime_004778d5:
    FXCH ST(1)
physicalRuntime_004778d7:
    FCOM ST(4)
physicalRuntime_004778d9:
    FNSTSW AX
physicalRuntime_004778db:
    JBE physicalRuntime_004778df
physicalRuntime_004778dd:
    FST ST(1)
physicalRuntime_004778df:
    SAHF
physicalRuntime_004778e0:
    MOV ECX,dword ptr [ESP + 0xc]
physicalRuntime_004778e4:
    FXCH ST(1)
physicalRuntime_004778e6:
    FST dword ptr [ESP + 0xe0]
physicalRuntime_004778ed:
    FXCH ST(4)
physicalRuntime_004778ef:
    JA physicalRuntime_004778f3
physicalRuntime_004778f1:
    FST ST(1)
physicalRuntime_004778f3:
    FSTP ST(0)
physicalRuntime_004778f5:
    FST dword ptr [ESP + 0xec]
physicalRuntime_004778fc:
    ADD EDX,0xc
physicalRuntime_004778ff:
    FLD dword ptr [ESP + 0xfc]
physicalRuntime_00477906:
    FLD dword ptr [ESP + 0xe4]
physicalRuntime_0047790d:
    FCOM ST(1)
physicalRuntime_0047790f:
    FNSTSW AX
physicalRuntime_00477911:
    SAHF
physicalRuntime_00477912:
    FXCH ST(1)
physicalRuntime_00477914:
    FCOM ST(4)
physicalRuntime_00477916:
    FNSTSW AX
physicalRuntime_00477918:
    JBE physicalRuntime_0047791c
physicalRuntime_0047791a:
    FST ST(1)
physicalRuntime_0047791c:
    SAHF
physicalRuntime_0047791d:
    FXCH ST(1)
physicalRuntime_0047791f:
    FSTP dword ptr [ESP + 0xe4]
physicalRuntime_00477926:
    FXCH ST(3)
physicalRuntime_00477928:
    JA physicalRuntime_0047792c
physicalRuntime_0047792a:
    FST ST(3)
physicalRuntime_0047792c:
    FSTP ST(0)
physicalRuntime_0047792e:
    FXCH ST(2)
physicalRuntime_00477930:
    FSTP dword ptr [ESP + 0xf0]
physicalRuntime_00477937:
    FLD dword ptr [ESP + 0x100]
physicalRuntime_0047793e:
    FLD dword ptr [ESP + 0xe8]
physicalRuntime_00477945:
    FCOM ST(1)
physicalRuntime_00477947:
    FNSTSW AX
physicalRuntime_00477949:
    SAHF
physicalRuntime_0047794a:
    FXCH ST(1)
physicalRuntime_0047794c:
    JBE physicalRuntime_00477950
physicalRuntime_0047794e:
    FST ST(1)
physicalRuntime_00477950:
    FCOM ST(2)
physicalRuntime_00477952:
    FNSTSW AX
physicalRuntime_00477954:
    SAHF
physicalRuntime_00477955:
    FXCH ST(1)
physicalRuntime_00477957:
    FSTP dword ptr [ESP + 0xe8]
physicalRuntime_0047795e:
    FXCH ST(1)
physicalRuntime_00477960:
    JA physicalRuntime_00477964
physicalRuntime_00477962:
    FST ST(1)
physicalRuntime_00477964:
    FSTP ST(0)
physicalRuntime_00477966:
    FSTP dword ptr [ESP + 0xf4]
physicalRuntime_0047796d:
    CMP ECX,EDX
physicalRuntime_0047796f:
    JBE physicalRuntime_0047797a
physicalRuntime_00477971:
    FSTP ST(1)
physicalRuntime_00477973:
    FSTP ST(0)
physicalRuntime_00477975:
    JMP physicalRuntime_0047765b
physicalRuntime_0047797a:
    MOV EAX,dword ptr [ESP + 0x24]
physicalRuntime_0047797e:
    MOV EBX,dword ptr [ESP + 0x28]
physicalRuntime_00477982:
    ADD EAX,0xc
physicalRuntime_00477985:
    CMP EAX,0x18
physicalRuntime_00477988:
    JGE physicalRuntime_00477993
physicalRuntime_0047798a:
    FSTP ST(1)
physicalRuntime_0047798c:
    FSTP ST(0)
physicalRuntime_0047798e:
    JMP physicalRuntime_00477643
physicalRuntime_00477993:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_00477997:
    MOV ECX,dword ptr [ESP + 0x4]
physicalRuntime_0047799b:
    MOV EDI,0x7f7fffff
physicalRuntime_004779a0:
    MOV EBP,dword ptr [ESP]
physicalRuntime_004779a3:
    FCOMP ST(1)
physicalRuntime_004779a5:
    FNSTSW AX
physicalRuntime_004779a7:
    SAHF
physicalRuntime_004779a8:
    JC physicalRuntime_004779d0
physicalRuntime_004779aa:
    FLD dword ptr [ESP + 0xe4]
physicalRuntime_004779b1:
    FCOMP dword ptr [ESP + 0xf0]
physicalRuntime_004779b8:
    FNSTSW AX
physicalRuntime_004779ba:
    SAHF
physicalRuntime_004779bb:
    JA physicalRuntime_004779d0
physicalRuntime_004779bd:
    FLD dword ptr [ESP + 0xe8]
physicalRuntime_004779c4:
    FCOMP dword ptr [ESP + 0xf4]
physicalRuntime_004779cb:
    FNSTSW AX
physicalRuntime_004779cd:
    SAHF
physicalRuntime_004779ce:
    JBE physicalRuntime_004779d7
physicalRuntime_004779d0:
    MOV EBX,0x1
physicalRuntime_004779d5:
    JMP physicalRuntime_004779d9
physicalRuntime_004779d7:
    XOR EBX,EBX
physicalRuntime_004779d9:
    TEST EBX,EBX
physicalRuntime_004779db:
    JNZ physicalRuntime_00477a8e
physicalRuntime_004779e1:
    FLD dword ptr [EBP + 0x238]
physicalRuntime_004779e7:
    FCOM ST(1)
physicalRuntime_004779e9:
    FNSTSW AX
physicalRuntime_004779eb:
    SAHF
physicalRuntime_004779ec:
    JA physicalRuntime_004779f0
physicalRuntime_004779ee:
    FST ST(1)
physicalRuntime_004779f0:
    FSTP ST(0)
physicalRuntime_004779f2:
    FSTP dword ptr [EBP + 0x238]
physicalRuntime_004779f8:
    FLD dword ptr [ESP + 0xec]
physicalRuntime_004779ff:
    FLD dword ptr [EBP + 0x244]
physicalRuntime_00477a05:
    FCOM ST(1)
physicalRuntime_00477a07:
    FNSTSW AX
physicalRuntime_00477a09:
    SAHF
physicalRuntime_00477a0a:
    JC physicalRuntime_00477a0e
physicalRuntime_00477a0c:
    FST ST(1)
physicalRuntime_00477a0e:
    FSTP ST(0)
physicalRuntime_00477a10:
    FSTP dword ptr [EBP + 0x244]
physicalRuntime_00477a16:
    FLD dword ptr [ESP + 0xe4]
physicalRuntime_00477a1d:
    FLD dword ptr [EBP + 0x23c]
physicalRuntime_00477a23:
    FCOM ST(1)
physicalRuntime_00477a25:
    FNSTSW AX
physicalRuntime_00477a27:
    SAHF
physicalRuntime_00477a28:
    JA physicalRuntime_00477a2c
physicalRuntime_00477a2a:
    FST ST(1)
physicalRuntime_00477a2c:
    FSTP ST(0)
physicalRuntime_00477a2e:
    FSTP dword ptr [EBP + 0x23c]
physicalRuntime_00477a34:
    FLD dword ptr [ESP + 0xf0]
physicalRuntime_00477a3b:
    FLD dword ptr [EBP + 0x248]
physicalRuntime_00477a41:
    FCOM ST(1)
physicalRuntime_00477a43:
    FNSTSW AX
physicalRuntime_00477a45:
    SAHF
physicalRuntime_00477a46:
    JC physicalRuntime_00477a4a
physicalRuntime_00477a48:
    FST ST(1)
physicalRuntime_00477a4a:
    FSTP ST(0)
physicalRuntime_00477a4c:
    FSTP dword ptr [EBP + 0x248]
physicalRuntime_00477a52:
    FLD dword ptr [ESP + 0xe8]
physicalRuntime_00477a59:
    FLD dword ptr [EBP + 0x240]
physicalRuntime_00477a5f:
    FCOM ST(1)
physicalRuntime_00477a61:
    FNSTSW AX
physicalRuntime_00477a63:
    SAHF
physicalRuntime_00477a64:
    JA physicalRuntime_00477a68
physicalRuntime_00477a66:
    FST ST(1)
physicalRuntime_00477a68:
    FSTP ST(0)
physicalRuntime_00477a6a:
    FSTP dword ptr [EBP + 0x240]
physicalRuntime_00477a70:
    FLD dword ptr [ESP + 0xf4]
physicalRuntime_00477a77:
    FLD dword ptr [EBP + 0x24c]
physicalRuntime_00477a7d:
    FCOM ST(1)
physicalRuntime_00477a7f:
    FNSTSW AX
physicalRuntime_00477a81:
    SAHF
physicalRuntime_00477a82:
    JC physicalRuntime_00477a86
physicalRuntime_00477a84:
    FST ST(1)
physicalRuntime_00477a86:
    FXCH ST(1)
physicalRuntime_00477a88:
    FSTP dword ptr [EBP + 0x24c]
physicalRuntime_00477a8e:
    FSTP ST(0)
physicalRuntime_00477a90:
    ADD EDX,0x1a8
physicalRuntime_00477a96:
    INC ECX
physicalRuntime_00477a97:
    CMP ECX,dword ptr [EBP + 0x1f0]
physicalRuntime_00477a9d:
    JL physicalRuntime_00477561
physicalRuntime_00477aa3:
    MOV ESI,dword ptr [ESP + 0x10]
physicalRuntime_00477aa7:
    MOV EDI,dword ptr [ESP + 0x14]
physicalRuntime_00477aab:
    MOV ECX,dword ptr [ESP + 0x18]
physicalRuntime_00477aaf:
    MOV EBX,dword ptr [ESP + 0x8]
physicalRuntime_00477ab3:
    FLD dword ptr [EBP + 0x168]
physicalRuntime_00477ab9:
    FMUL st(0), ST(0)
physicalRuntime_00477abb:
    FLD dword ptr [EBP + 0x170]
physicalRuntime_00477ac1:
    FMUL st(0), ST(0)
physicalRuntime_00477ac3:
    FADDP ST(1), ST(0)
physicalRuntime_00477ac5:
    FST dword ptr [ESP + 0x3c]
physicalRuntime_00477ac9:
    FSQRT
physicalRuntime_00477acb:
    FLD dword ptr [EBP + 0x16c]
physicalRuntime_00477ad1:
    FLD ST(1)
physicalRuntime_00477ad3:
    FMUL st(0), ST(0)
physicalRuntime_00477ad5:
    FXCH ST(1)
physicalRuntime_00477ad7:
    FST dword ptr [ESP + 0x44]
physicalRuntime_00477adb:
    FMUL st(0), ST(0)
physicalRuntime_00477add:
    FADDP ST(1), ST(0)
physicalRuntime_00477adf:
    FSQRT
physicalRuntime_00477ae1:
    FLD dword ptr [physicalRuntimeConstant008faaa0]
physicalRuntime_00477ae7:
    FCOM ST(1)
physicalRuntime_00477ae9:
    FNSTSW AX
physicalRuntime_00477aeb:
    SAHF
physicalRuntime_00477aec:
    JZ physicalRuntime_0047809f
physicalRuntime_00477af2:
    FXCH ST(1)
physicalRuntime_00477af4:
    FDIV ST(2), ST(0)
physicalRuntime_00477af6:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_00477afa:
    FDIVRP ST(1), ST(0)
physicalRuntime_00477afc:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00477b00:
    FLD dword ptr [ESI]
physicalRuntime_00477b02:
    FMUL st(0), ST(0)
physicalRuntime_00477b04:
    FLD dword ptr [EDI]
physicalRuntime_00477b06:
    FMUL st(0), ST(0)
physicalRuntime_00477b08:
    FADDP ST(1), ST(0)
physicalRuntime_00477b0a:
    FSQRT
physicalRuntime_00477b0c:
    FLD ST(0)
physicalRuntime_00477b0e:
    FMUL st(0), ST(0)
physicalRuntime_00477b10:
    FLD dword ptr [ECX]
physicalRuntime_00477b12:
    FLD ST(0)
physicalRuntime_00477b14:
    FMUL st(0), ST(0)
physicalRuntime_00477b16:
    FADDP ST(2), ST(0)
physicalRuntime_00477b18:
    FXCH ST(1)
physicalRuntime_00477b1a:
    FSQRT
physicalRuntime_00477b1c:
    FCOM ST(3)
physicalRuntime_00477b1e:
    FNSTSW AX
physicalRuntime_00477b20:
    SAHF
physicalRuntime_00477b21:
    JZ physicalRuntime_00478088
physicalRuntime_00477b27:
    FDIV ST(2), ST(0)
physicalRuntime_00477b29:
    FDIVP ST(1), ST(0)
physicalRuntime_00477b2b:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_00477b2f:
    FCHS
physicalRuntime_00477b31:
    FMULP ST(2), ST(0)
physicalRuntime_00477b33:
    FMULP ST(3), ST(0)
physicalRuntime_00477b35:
    FADDP ST(2), ST(0)
physicalRuntime_00477b37:
    FXCH ST(1)
physicalRuntime_00477b39:
    FCHS
physicalRuntime_00477b3b:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00477b3f:
    MOVZX EAX,byte ptr [EBP + 0x268]
physicalRuntime_00477b46:
    TEST EAX,EAX
physicalRuntime_00477b48:
    JZ physicalRuntime_00477c89
physicalRuntime_00477b4e:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_00477b51:
    FADD dword ptr [ESP + 0x40]
physicalRuntime_00477b55:
    FCOM dword ptr [EBP + 0x14]
physicalRuntime_00477b58:
    FNSTSW AX
physicalRuntime_00477b5a:
    SAHF
physicalRuntime_00477b5b:
    JNC physicalRuntime_00477b6f
physicalRuntime_00477b5d:
    FSTP dword ptr [EBP + 0x8]
physicalRuntime_00477b60:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_00477b63:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_00477b66:
    FXCH ST(1)
physicalRuntime_00477b68:
    FXCH ST(2)
physicalRuntime_00477b6a:
    JMP physicalRuntime_00477c93
physicalRuntime_00477b6f:
    FSTP ST(1)
physicalRuntime_00477b71:
    FSTP ST(0)
physicalRuntime_00477b73:
    XOR EAX,EAX
physicalRuntime_00477b75:
    LEA ECX,[EBP + 0x180]
physicalRuntime_00477b7b:
    LEA EDI,[ESP + 0x60]
physicalRuntime_00477b7f:
    MOV dword ptr [EBP + 0x8],EAX
physicalRuntime_00477b82:
    LEA ESI,[ESP + 0x58]
physicalRuntime_00477b86:
    FLD dword ptr [physicalRuntimeConstant008faaa4]
physicalRuntime_00477b8c:
    FADD dword ptr [EBP + 0x288]
physicalRuntime_00477b92:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_00477b96:
    FLD dword ptr [ESP + 0xbc]
physicalRuntime_00477b9d:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_00477ba4:
    FXCH ST(1)
physicalRuntime_00477ba6:
    FCHS
physicalRuntime_00477ba8:
    FXCH ST(1)
physicalRuntime_00477baa:
    FCHS
physicalRuntime_00477bac:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_00477bb3:
    FCHS
physicalRuntime_00477bb5:
    FXCH ST(2)
physicalRuntime_00477bb7:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_00477bbb:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_00477bbf:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_00477bc3:
    PUSH ESI
physicalRuntime_00477bc4:
    PUSH EDI
physicalRuntime_00477bc5:
    LEA EDX,[ESP + 0x54]
physicalRuntime_00477bc9:
    CALL physicalRuntimeDependency00467c48
physicalRuntime_00477bce:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_00477bd2:
    FLD dword ptr [EBP + 0x284]
physicalRuntime_00477bd8:
    FCOM ST(1)
physicalRuntime_00477bda:
    FNSTSW AX
physicalRuntime_00477bdc:
    SAHF
physicalRuntime_00477bdd:
    JBE physicalRuntime_00477c0c
physicalRuntime_00477bdf:
    FSTP ST(0)
physicalRuntime_00477be1:
    FSTP ST(0)
physicalRuntime_00477be3:
    FLD dword ptr [EBP + 0x274]
physicalRuntime_00477be9:
    MOV EAX,dword ptr [EBP + 0x274]
physicalRuntime_00477bef:
    MOV EDX,dword ptr [EBP + 0x26c]
physicalRuntime_00477bf5:
    MOV dword ptr [EBP + 0xc],EAX
physicalRuntime_00477bf8:
    FLD dword ptr [EBP + 0x26c]
physicalRuntime_00477bfe:
    MOV dword ptr [EBP + 0x10],EDX
physicalRuntime_00477c01:
    FLD dword ptr [physicalRuntimeConstant008faaa0]
physicalRuntime_00477c07:
    JMP physicalRuntime_00477c93
physicalRuntime_00477c0c:
    FLD dword ptr [EBP + 0x288]
physicalRuntime_00477c12:
    FCOM ST(2)
physicalRuntime_00477c14:
    FNSTSW AX
physicalRuntime_00477c16:
    SAHF
physicalRuntime_00477c17:
    JNC physicalRuntime_00477c45
physicalRuntime_00477c19:
    FSTP ST(1)
physicalRuntime_00477c1b:
    FSTP ST(1)
physicalRuntime_00477c1d:
    FSTP ST(0)
physicalRuntime_00477c1f:
    FLD dword ptr [EBP + 0x280]
physicalRuntime_00477c25:
    MOV EAX,dword ptr [EBP + 0x280]
physicalRuntime_00477c2b:
    MOV EDX,dword ptr [EBP + 0x27c]
physicalRuntime_00477c31:
    MOV dword ptr [EBP + 0xc],EAX
physicalRuntime_00477c34:
    FLD dword ptr [EBP + 0x27c]
physicalRuntime_00477c3a:
    MOV dword ptr [EBP + 0x10],EDX
physicalRuntime_00477c3d:
    FLD dword ptr [physicalRuntimeConstant008faaa0]
physicalRuntime_00477c43:
    JMP physicalRuntime_00477c93
physicalRuntime_00477c45:
    FXCH ST(1)
physicalRuntime_00477c47:
    FSUB ST(2), ST(0)
physicalRuntime_00477c49:
    FSUBP ST(1), ST(0)
physicalRuntime_00477c4b:
    FLD dword ptr [EBP + 0x280]
physicalRuntime_00477c51:
    FSUB dword ptr [EBP + 0x274]
physicalRuntime_00477c57:
    FMUL st(0), ST(2)
physicalRuntime_00477c59:
    FDIV st(0), ST(1)
physicalRuntime_00477c5b:
    FADD dword ptr [EBP + 0x274]
physicalRuntime_00477c61:
    FST dword ptr [EBP + 0xc]
physicalRuntime_00477c64:
    FLD dword ptr [EBP + 0x27c]
physicalRuntime_00477c6a:
    FSUB dword ptr [EBP + 0x26c]
physicalRuntime_00477c70:
    FMULP ST(3), ST(0)
physicalRuntime_00477c72:
    FXCH ST(1)
physicalRuntime_00477c74:
    FDIVP ST(2), ST(0)
physicalRuntime_00477c76:
    FXCH ST(1)
physicalRuntime_00477c78:
    FADD dword ptr [EBP + 0x26c]
physicalRuntime_00477c7e:
    FST dword ptr [EBP + 0x10]
physicalRuntime_00477c81:
    FLD dword ptr [physicalRuntimeConstant008faaa0]
physicalRuntime_00477c87:
    JMP physicalRuntime_00477c93
physicalRuntime_00477c89:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_00477c8c:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_00477c8f:
    FXCH ST(1)
physicalRuntime_00477c91:
    FXCH ST(2)
physicalRuntime_00477c93:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_00477c97:
    FMUL ST(2), ST(0)
physicalRuntime_00477c99:
    FXCH ST(2)
physicalRuntime_00477c9b:
    FADDP ST(3), ST(0)
physicalRuntime_00477c9d:
    FXCH ST(1)
physicalRuntime_00477c9f:
    FABS
physicalRuntime_00477ca1:
    FMUL dword ptr [EBP + 0x270]
physicalRuntime_00477ca7:
    FADD dword ptr [EBP + 0x278]
physicalRuntime_00477cad:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00477cb1:
    FLD dword ptr [EBP + 0x168]
physicalRuntime_00477cb7:
    FLD ST(0)
physicalRuntime_00477cb9:
    FMUL st(0), ST(0)
physicalRuntime_00477cbb:
    FLD dword ptr [EBP + 0x16c]
physicalRuntime_00477cc1:
    FLD ST(0)
physicalRuntime_00477cc3:
    FMUL st(0), ST(0)
physicalRuntime_00477cc5:
    FADDP ST(2), ST(0)
physicalRuntime_00477cc7:
    FLD dword ptr [EBP + 0x170]
physicalRuntime_00477ccd:
    FLD ST(0)
physicalRuntime_00477ccf:
    FMUL st(0), ST(0)
physicalRuntime_00477cd1:
    FADDP ST(3), ST(0)
physicalRuntime_00477cd3:
    FXCH ST(2)
physicalRuntime_00477cd5:
    FSQRT
physicalRuntime_00477cd7:
    FCOM ST(4)
physicalRuntime_00477cd9:
    FNSTSW AX
physicalRuntime_00477cdb:
    SAHF
physicalRuntime_00477cdc:
    JZ physicalRuntime_00478073
physicalRuntime_00477ce2:
    FDIV ST(3), ST(0)
physicalRuntime_00477ce4:
    FDIV ST(1), ST(0)
physicalRuntime_00477ce6:
    FDIVP ST(2), ST(0)
physicalRuntime_00477ce8:
    FXCH ST(2)
physicalRuntime_00477cea:
    FCHS
physicalRuntime_00477cec:
    FXCH ST(2)
physicalRuntime_00477cee:
    FCHS
physicalRuntime_00477cf0:
    FXCH ST(1)
physicalRuntime_00477cf2:
    FCHS
physicalRuntime_00477cf4:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_00477cf8:
    FMUL ST(3), ST(0)
physicalRuntime_00477cfa:
    FMUL ST(2), ST(0)
physicalRuntime_00477cfc:
    FMUL ST(1), ST(0)
physicalRuntime_00477cfe:
    FMULP ST(5), ST(0)
physicalRuntime_00477d00:
    XOR EDI,EDI
physicalRuntime_00477d02:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_00477d06:
    FMUL ST(3), ST(0)
physicalRuntime_00477d08:
    FMUL ST(2), ST(0)
physicalRuntime_00477d0a:
    FMULP ST(1), ST(0)
physicalRuntime_00477d0c:
    FXCH ST(2)
physicalRuntime_00477d0e:
    FADD st(0), ST(3)
physicalRuntime_00477d10:
    FXCH ST(4)
physicalRuntime_00477d12:
    FADDP ST(1), ST(0)
physicalRuntime_00477d14:
    FXCH ST(1)
physicalRuntime_00477d16:
    FADD st(0), ST(2)
physicalRuntime_00477d18:
    MOV EDX,dword ptr [EBP + 0x1c0]
physicalRuntime_00477d1e:
    FXCH ST(3)
physicalRuntime_00477d20:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009312d0]
    FADD dword ptr [EDX]
    POP EDX
physicalRuntime_00477d26:
    FXCH ST(1)
physicalRuntime_00477d28:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009312d4]
    FADD dword ptr [EDX]
    POP EDX
physicalRuntime_00477d2e:
    FXCH ST(3)
physicalRuntime_00477d30:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009312d8]
    FADD dword ptr [EDX]
    POP EDX
physicalRuntime_00477d36:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_00477d3a:
    FCHS
physicalRuntime_00477d3c:
    FMUL dword ptr [EBP + 0x21c]
physicalRuntime_00477d42:
    FADD dword ptr [physicalRuntimeConstant008faaa4]
physicalRuntime_00477d48:
    FCOM ST(3)
physicalRuntime_00477d4a:
    FNSTSW AX
physicalRuntime_00477d4c:
    SAHF
physicalRuntime_00477d4d:
    FXCH ST(3)
physicalRuntime_00477d4f:
    JNC physicalRuntime_00477d53
physicalRuntime_00477d51:
    FST ST(3)
physicalRuntime_00477d53:
    TEST EDX,EDX
physicalRuntime_00477d55:
    FXCH ST(3)
physicalRuntime_00477d57:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_00477d5b:
    JLE physicalRuntime_004780d4
physicalRuntime_00477d61:
    LEA ESI,[EDI + EDI*0x1]
physicalRuntime_00477d64:
    ADD ESI,ESI
physicalRuntime_00477d66:
    ADD ESI,ESI
physicalRuntime_00477d68:
    ADD ESI,ESI
physicalRuntime_00477d6a:
    ADD ESI,ESI
physicalRuntime_00477d6c:
    ADD ESI,ESI
physicalRuntime_00477d6e:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_00477d72:
    FXCH ST(2)
physicalRuntime_00477d74:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_00477d78:
    FXCH ST(1)
physicalRuntime_00477d7a:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_00477d7e:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_00477d82:
    MOV ECX,dword ptr [EBP + 0x1c4]
physicalRuntime_00477d88:
    FXCH ST(1)
physicalRuntime_00477d8a:
    FCOM dword ptr [ESI + ECX*0x1 + 0x3c]
physicalRuntime_00477d8e:
    FNSTSW AX
physicalRuntime_00477d90:
    SAHF
physicalRuntime_00477d91:
    JZ physicalRuntime_00477e0b
physicalRuntime_00477d93:
    FLD dword ptr [ESI + ECX*0x1 + 0x20]
physicalRuntime_00477d97:
    MOV EAX,dword ptr [ESI + ECX*0x1 + 0x20]
physicalRuntime_00477d9b:
    MOV EDX,dword ptr [ESI + ECX*0x1 + 0x24]
physicalRuntime_00477d9f:
    FSUB dword ptr [ESI + ECX*0x1 + 0x2c]
physicalRuntime_00477da3:
    FLD dword ptr [ESI + ECX*0x1 + 0x24]
physicalRuntime_00477da7:
    FSUB dword ptr [ESI + ECX*0x1 + 0x30]
physicalRuntime_00477dab:
    FLD dword ptr [ESI + ECX*0x1 + 0x28]
physicalRuntime_00477daf:
    FSUB dword ptr [ESI + ECX*0x1 + 0x34]
physicalRuntime_00477db3:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_00477db7:
    FMUL ST(3), ST(0)
physicalRuntime_00477db9:
    FMUL ST(2), ST(0)
physicalRuntime_00477dbb:
    FMULP ST(1), ST(0)
physicalRuntime_00477dbd:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00477dc1:
    FMUL st(0), ST(5)
physicalRuntime_00477dc3:
    FADDP ST(3), ST(0)
physicalRuntime_00477dc5:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_00477dc9:
    FMUL st(0), ST(5)
physicalRuntime_00477dcb:
    FADDP ST(2), ST(0)
physicalRuntime_00477dcd:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_00477dd1:
    FMUL st(0), ST(5)
physicalRuntime_00477dd3:
    FADDP ST(1), ST(0)
physicalRuntime_00477dd5:
    MOV dword ptr [ESI + ECX*0x1 + 0x2c],EAX
physicalRuntime_00477dd9:
    MOV EAX,dword ptr [ESI + ECX*0x1 + 0x28]
physicalRuntime_00477ddd:
    MOV dword ptr [ESI + ECX*0x1 + 0x30],EDX
physicalRuntime_00477de1:
    MOV dword ptr [ESI + ECX*0x1 + 0x34],EAX
physicalRuntime_00477de5:
    MOV EAX,dword ptr [EBP + 0x1c4]
physicalRuntime_00477deb:
    FXCH ST(2)
physicalRuntime_00477ded:
    FADD dword ptr [ESI + EAX*0x1 + 0x20]
physicalRuntime_00477df1:
    FSTP dword ptr [ESI + EAX*0x1 + 0x20]
physicalRuntime_00477df5:
    FADD dword ptr [ESI + EAX*0x1 + 0x24]
physicalRuntime_00477df9:
    FSTP dword ptr [ESI + EAX*0x1 + 0x24]
physicalRuntime_00477dfd:
    FADD dword ptr [ESI + EAX*0x1 + 0x28]
physicalRuntime_00477e01:
    FSTP dword ptr [ESI + EAX*0x1 + 0x28]
physicalRuntime_00477e05:
    MOV EDX,dword ptr [EBP + 0x1c0]
physicalRuntime_00477e0b:
    ADD ESI,0x40
physicalRuntime_00477e0e:
    INC EDI
physicalRuntime_00477e0f:
    CMP EDI,EDX
physicalRuntime_00477e11:
    FXCH ST(1)
physicalRuntime_00477e13:
    JL physicalRuntime_00477d82
physicalRuntime_00477e19:
    FSTP ST(0)
physicalRuntime_00477e1b:
    TEST dword ptr [EBP + 0x250],0x80
physicalRuntime_00477e25:
    JNZ physicalRuntime_00477e80
physicalRuntime_00477e27:
    FSTP ST(0)
physicalRuntime_00477e29:
    MOV ECX,dword ptr [EBP + 0x234]
physicalRuntime_00477e2f:
    TEST ECX,ECX
physicalRuntime_00477e31:
    JZ physicalRuntime_00477e76
physicalRuntime_00477e33:
    FLD dword ptr [EBP + 0x168]
physicalRuntime_00477e39:
    FMUL st(0), ST(0)
physicalRuntime_00477e3b:
    FLD dword ptr [EBP + 0x16c]
physicalRuntime_00477e41:
    FMUL st(0), ST(0)
physicalRuntime_00477e43:
    FADDP ST(1), ST(0)
physicalRuntime_00477e45:
    FLD dword ptr [EBP + 0x170]
physicalRuntime_00477e4b:
    FMUL st(0), ST(0)
physicalRuntime_00477e4d:
    FADDP ST(1), ST(0)
physicalRuntime_00477e4f:
    FCOMP dword ptr [physicalRuntimeConstant008faaa8]
physicalRuntime_00477e55:
    FNSTSW AX
physicalRuntime_00477e57:
    SAHF
physicalRuntime_00477e58:
    JA physicalRuntime_00477e71
physicalRuntime_00477e5a:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00477e5c:
    PUSH 0x40400000
physicalRuntime_00477e61:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_00477e64:
    MOVZX EAX,AL
physicalRuntime_00477e67:
    TEST EAX,EAX
physicalRuntime_00477e69:
    JZ physicalRuntime_00477e76
physicalRuntime_00477e6b:
    MOV ECX,dword ptr [EBP + 0x234]
physicalRuntime_00477e71:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00477e73:
    CALL dword ptr [EAX + 0x4]
physicalRuntime_00477e76:
    ADD ESP,0x128
physicalRuntime_00477e7c:
    POP EBP
physicalRuntime_00477e7d:
    POP ESI
physicalRuntime_00477e7e:
    POP EDI
physicalRuntime_00477e7f:
    RET
physicalRuntime_00477e80:
    FLD ST(0)
physicalRuntime_00477e82:
    FLD ST(1)
physicalRuntime_00477e84:
    FLD ST(2)
physicalRuntime_00477e86:
    FLD ST(3)
physicalRuntime_00477e88:
    FLD ST(4)
physicalRuntime_00477e8a:
    XOR ESI,ESI
physicalRuntime_00477e8c:
    TEST EDX,EDX
physicalRuntime_00477e8e:
    JLE physicalRuntime_00477f37
physicalRuntime_00477e94:
    FXCH ST(5)
physicalRuntime_00477e96:
    FST dword ptr [ESP + 0x94]
physicalRuntime_00477e9d:
    LEA EAX,[ESI + ESI*0x1]
physicalRuntime_00477ea0:
    ADD EAX,EAX
physicalRuntime_00477ea2:
    FST dword ptr [ESP + 0x90]
physicalRuntime_00477ea9:
    ADD EAX,EAX
physicalRuntime_00477eab:
    ADD EAX,EAX
physicalRuntime_00477ead:
    FST dword ptr [ESP + 0x8c]
physicalRuntime_00477eb4:
    ADD EAX,EAX
physicalRuntime_00477eb6:
    ADD EAX,EAX
physicalRuntime_00477eb8:
    FXCH ST(5)
physicalRuntime_00477eba:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00477ebe:
    JMP physicalRuntime_00477edd
physicalRuntime_00477ec0:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_00477ec4:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_00477ecb:
    FST dword ptr [ESP + 0x90]
physicalRuntime_00477ed2:
    FXCH ST(1)
physicalRuntime_00477ed4:
    FST dword ptr [ESP + 0x8c]
physicalRuntime_00477edb:
    FXCH ST(1)
physicalRuntime_00477edd:
    MOV EDI,dword ptr [EBP + 0x1c4]
physicalRuntime_00477ee3:
    INC ESI
physicalRuntime_00477ee4:
    FLD dword ptr [EAX + EDI*0x1 + 0x20]
physicalRuntime_00477ee8:
    FMUL dword ptr [EAX + EDI*0x1 + 0x38]
physicalRuntime_00477eec:
    FLD dword ptr [EAX + EDI*0x1 + 0x24]
physicalRuntime_00477ef0:
    FXCH ST(1)
physicalRuntime_00477ef2:
    FADDP ST(6), ST(0)
physicalRuntime_00477ef4:
    FMUL dword ptr [EAX + EDI*0x1 + 0x38]
physicalRuntime_00477ef8:
    FADDP ST(4), ST(0)
physicalRuntime_00477efa:
    FLD dword ptr [EAX + EDI*0x1 + 0x28]
physicalRuntime_00477efe:
    FMUL dword ptr [EAX + EDI*0x1 + 0x38]
physicalRuntime_00477f02:
    FADDP ST(3), ST(0)
physicalRuntime_00477f04:
    FLD dword ptr [EAX + EDI*0x1 + 0x2c]
physicalRuntime_00477f08:
    FMUL dword ptr [EAX + EDI*0x1 + 0x38]
physicalRuntime_00477f0c:
    FADDP ST(2), ST(0)
physicalRuntime_00477f0e:
    FLD dword ptr [EAX + EDI*0x1 + 0x30]
physicalRuntime_00477f12:
    FMUL dword ptr [EAX + EDI*0x1 + 0x38]
physicalRuntime_00477f16:
    FLD dword ptr [EAX + EDI*0x1 + 0x34]
physicalRuntime_00477f1a:
    FXCH ST(1)
physicalRuntime_00477f1c:
    FADDP ST(2), ST(0)
physicalRuntime_00477f1e:
    FMUL dword ptr [EAX + EDI*0x1 + 0x38]
physicalRuntime_00477f22:
    ADD EAX,0x40
physicalRuntime_00477f25:
    CMP ESI,EDX
physicalRuntime_00477f27:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_00477f2b:
    FADDP ST(1), ST(0)
physicalRuntime_00477f2d:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00477f31:
    JL physicalRuntime_00477ec0
physicalRuntime_00477f33:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_00477f37:
    FLD dword ptr [EBP + 0x224]
physicalRuntime_00477f3d:
    FMUL ST(6), ST(0)
physicalRuntime_00477f3f:
    FMUL ST(5), ST(0)
physicalRuntime_00477f41:
    FMUL ST(4), ST(0)
physicalRuntime_00477f43:
    FMUL ST(3), ST(0)
physicalRuntime_00477f45:
    FMUL ST(2), ST(0)
physicalRuntime_00477f47:
    FXCH ST(3)
physicalRuntime_00477f49:
    FST dword ptr [ESP + 0x8c]
physicalRuntime_00477f50:
    FXCH ST(3)
physicalRuntime_00477f52:
    FMULP ST(1), ST(0)
physicalRuntime_00477f54:
    FXCH ST(2)
physicalRuntime_00477f56:
    FSUBP ST(5), ST(0)
physicalRuntime_00477f58:
    FST dword ptr [ESP + 0x90]
physicalRuntime_00477f5f:
    FSUBP ST(3), ST(0)
physicalRuntime_00477f61:
    FSUB ST(1), ST(0)
physicalRuntime_00477f63:
    FSTP dword ptr [ESP + 0x94]
physicalRuntime_00477f6a:
    MOV EAX,0x3f800000
physicalRuntime_00477f6f:
    LEA EDI,[ESP + 0x70]
physicalRuntime_00477f73:
    FXCH ST(2)
physicalRuntime_00477f75:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_00477f79:
    LEA ESI,[ESP + 0x5c]
physicalRuntime_00477f7d:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_00477f81:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_00477f85:
    MOV dword ptr [ESP + 0x70],EAX
physicalRuntime_00477f89:
    PUSH ESI
physicalRuntime_00477f8a:
    PUSH EDI
physicalRuntime_00477f8b:
    LEA ECX,[ESP + 0x94]
physicalRuntime_00477f92:
    LEA EDX,[ESP + 0x6c]
physicalRuntime_00477f96:
    CALL physicalRuntimeDependency00467c48
physicalRuntime_00477f9b:
    MOVZX EAX,AL
physicalRuntime_00477f9e:
    TEST EAX,EAX
physicalRuntime_00477fa0:
    JZ physicalRuntime_00477e29
physicalRuntime_00477fa6:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_00477faa:
    FLD ST(0)
physicalRuntime_00477fac:
    FMUL st(0), ST(0)
physicalRuntime_00477fae:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_00477fb2:
    FLD ST(0)
physicalRuntime_00477fb4:
    FMUL st(0), ST(0)
physicalRuntime_00477fb6:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_00477fba:
    FXCH ST(1)
physicalRuntime_00477fbc:
    FADDP ST(3), ST(0)
physicalRuntime_00477fbe:
    FLD ST(0)
physicalRuntime_00477fc0:
    FMUL st(0), ST(0)
physicalRuntime_00477fc2:
    FADDP ST(3), ST(0)
physicalRuntime_00477fc4:
    FXCH ST(2)
physicalRuntime_00477fc6:
    FSQRT
physicalRuntime_00477fc8:
    FLD dword ptr [physicalRuntimeConstant008faaa0]
physicalRuntime_00477fce:
    FCOM ST(1)
physicalRuntime_00477fd0:
    FNSTSW AX
physicalRuntime_00477fd2:
    SAHF
physicalRuntime_00477fd3:
    JNC physicalRuntime_00477ff6
physicalRuntime_00477fd5:
    FXCH ST(1)
physicalRuntime_00477fd7:
    FCHS
physicalRuntime_00477fd9:
    FDIVR dword ptr [EBP + 0x138]
physicalRuntime_00477fdf:
    FADD dword ptr [ESP + 0x70]
physicalRuntime_00477fe3:
    FCOM ST(1)
physicalRuntime_00477fe5:
    FNSTSW AX
physicalRuntime_00477fe7:
    SAHF
physicalRuntime_00477fe8:
    FXCH ST(1)
physicalRuntime_00477fea:
    JNC physicalRuntime_00477fee
physicalRuntime_00477fec:
    FST ST(1)
physicalRuntime_00477fee:
    FSTP ST(0)
physicalRuntime_00477ff0:
    FST dword ptr [ESP + 0x70]
physicalRuntime_00477ff4:
    JMP physicalRuntime_00477ffe
physicalRuntime_00477ff6:
    FSTP ST(0)
physicalRuntime_00477ff8:
    FSTP ST(0)
physicalRuntime_00477ffa:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_00477ffe:
    FSUBR dword ptr [physicalRuntimeConstant008faaa4]
physicalRuntime_00478004:
    FMUL ST(3), ST(0)
physicalRuntime_00478006:
    FMUL ST(1), ST(0)
physicalRuntime_00478008:
    FXCH ST(3)
physicalRuntime_0047800a:
    FST dword ptr [ESP + 0x64]
physicalRuntime_0047800e:
    FXCH ST(3)
physicalRuntime_00478010:
    FMULP ST(2), ST(0)
physicalRuntime_00478012:
    XOR EDX,EDX
physicalRuntime_00478014:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_00478018:
    CMP dword ptr [EBP + 0x1c0],0x0
physicalRuntime_0047801f:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_00478023:
    JLE physicalRuntime_004780df
physicalRuntime_00478029:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_0047802c:
    ADD EAX,EAX
physicalRuntime_0047802e:
    ADD EAX,EAX
physicalRuntime_00478030:
    ADD EAX,EAX
physicalRuntime_00478032:
    ADD EAX,EAX
physicalRuntime_00478034:
    ADD EAX,EAX
physicalRuntime_00478036:
    JMP physicalRuntime_0047803c
physicalRuntime_00478038:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_0047803c:
    MOV ESI,dword ptr [EBP + 0x1c4]
physicalRuntime_00478042:
    INC EDX
physicalRuntime_00478043:
    FSUBR dword ptr [EAX + ESI*0x1 + 0x20]
physicalRuntime_00478047:
    FSTP dword ptr [EAX + ESI*0x1 + 0x20]
physicalRuntime_0047804b:
    FLD dword ptr [EAX + ESI*0x1 + 0x24]
physicalRuntime_0047804f:
    FSUB dword ptr [ESP + 0x68]
physicalRuntime_00478053:
    FSTP dword ptr [EAX + ESI*0x1 + 0x24]
physicalRuntime_00478057:
    FLD dword ptr [EAX + ESI*0x1 + 0x28]
physicalRuntime_0047805b:
    FSUB dword ptr [ESP + 0x6c]
physicalRuntime_0047805f:
    FSTP dword ptr [EAX + ESI*0x1 + 0x28]
physicalRuntime_00478063:
    ADD EAX,0x40
physicalRuntime_00478066:
    CMP EDX,dword ptr [EBP + 0x1c0]
physicalRuntime_0047806c:
    JL physicalRuntime_00478038
physicalRuntime_0047806e:
    JMP physicalRuntime_00477e29
physicalRuntime_00478073:
    FSTP ST(2)
physicalRuntime_00478075:
    FSTP ST(2)
physicalRuntime_00478077:
    FSTP ST(1)
physicalRuntime_00478079:
    FSTP ST(0)
physicalRuntime_0047807b:
    FLD ST(0)
physicalRuntime_0047807d:
    FLD ST(1)
physicalRuntime_0047807f:
    FLD ST(2)
physicalRuntime_00478081:
    FXCH ST(1)
physicalRuntime_00478083:
    JMP physicalRuntime_00477ce8
physicalRuntime_00478088:
    FSTP ST(0)
physicalRuntime_0047808a:
    FSTP ST(1)
physicalRuntime_0047808c:
    FSTP ST(0)
physicalRuntime_0047808e:
    FLD dword ptr [physicalRuntimeConstant008faaa0]
physicalRuntime_00478094:
    FLD dword ptr [physicalRuntimeConstant008faaa0]
physicalRuntime_0047809a:
    JMP physicalRuntime_00477b2b
physicalRuntime_0047809f:
    FSTP ST(2)
physicalRuntime_004780a1:
    FSTP ST(0)
physicalRuntime_004780a3:
    FLD dword ptr [physicalRuntimeConstant008faaa0]
physicalRuntime_004780a9:
    FLD dword ptr [physicalRuntimeConstant008faaa0]
physicalRuntime_004780af:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_004780b3:
    FXCH ST(1)
physicalRuntime_004780b5:
    JMP physicalRuntime_00477b00
physicalRuntime_004780ba:
    LEA ESI,[ESP + 0xc8]
physicalRuntime_004780c1:
    LEA EDI,[ESP + 0xd0]
physicalRuntime_004780c8:
    LEA ECX,[ESP + 0xcc]
physicalRuntime_004780cf:
    JMP physicalRuntime_00477ab3
physicalRuntime_004780d4:
    FSTP ST(0)
physicalRuntime_004780d6:
    FSTP ST(0)
physicalRuntime_004780d8:
    FSTP ST(1)
physicalRuntime_004780da:
    JMP physicalRuntime_00477e1b
physicalRuntime_004780df:
    FSTP ST(0)
physicalRuntime_004780e1:
    JMP physicalRuntime_00477e29
