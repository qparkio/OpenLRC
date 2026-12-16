flare_004616e8:
    PUSH EDI
flare_004616e9:
    PUSH EBP
flare_004616ea:
    SUB ESP,0x3c
flare_004616ed:
    MOV EBP,ECX
flare_004616ef:
    FLD dword ptr [flareConstant008fa68c]
flare_004616f5:
    FCOM dword ptr [EBP + 0x38]
flare_004616f8:
    FNSTSW AX
flare_004616fa:
    SAHF
flare_004616fb:
    JNC flare_00461a95
flare_00461701:
    MOV EAX,dword ptr [EBP + 0x6c]
flare_00461704:
    CMP EAX,0x4
flare_00461707:
    JZ flare_00461738
flare_00461709:
    MOV EAX,dword ptr [EBP + 0x4]
flare_0046170c:
    TEST EAX,EAX
flare_0046170e:
    JZ flare_00461ab9
flare_00461714:
    MOV EDX,dword ptr [EAX + 0x54]
flare_00461717:
    MOV EDI,dword ptr [EAX + 0x58]
flare_0046171a:
    MOV ECX,dword ptr [EAX + 0x5c]
flare_0046171d:
    MOV dword ptr [EBP + 0x20],EDX
flare_00461720:
    MOV dword ptr [EBP + 0x24],EDI
flare_00461723:
    MOV dword ptr [EBP + 0x28],ECX
flare_00461726:
    MOV EDX,dword ptr [EAX + 0x48]
flare_00461729:
    MOV EDI,dword ptr [EAX + 0x4c]
flare_0046172c:
    MOV EAX,dword ptr [EAX + 0x50]
flare_0046172f:
    MOV dword ptr [EBP + 0x2c],EDX
flare_00461732:
    MOV dword ptr [EBP + 0x30],EDI
flare_00461735:
    MOV dword ptr [EBP + 0x34],EAX
flare_00461738:
    FLD dword ptr [EBP + 0x20]
flare_0046173b:
    FST dword ptr [ESP + 0x14]
flare_0046173f:
    PUSH EAX
    MOV EAX,dword ptr [flareReference009799c0]
    FLD dword ptr [EAX]
    POP EAX
flare_00461745:
    FSUBP ST(1), ST(0)
flare_00461747:
    FLD dword ptr [EBP + 0x24]
flare_0046174a:
    PUSH EAX
    MOV EAX,dword ptr [flareReference009799c4]
    FLD dword ptr [EAX]
    POP EAX
flare_00461750:
    FSUBR st(0), ST(1)
flare_00461752:
    FLD ST(0)
flare_00461754:
    FMUL st(0), ST(0)
flare_00461756:
    FLD dword ptr [EBP + 0x28]
flare_00461759:
    FST dword ptr [ESP + 0xc]
flare_0046175d:
    PUSH EAX
    MOV EAX,dword ptr [flareReference009799c8]
    FLD dword ptr [EAX]
    POP EAX
flare_00461763:
    FSUBP ST(1), ST(0)
flare_00461765:
    FLD ST(4)
flare_00461767:
    FMUL st(0), ST(0)
flare_00461769:
    FADDP ST(2), ST(0)
flare_0046176b:
    FLD ST(0)
flare_0046176d:
    FMUL st(0), ST(0)
flare_0046176f:
    FADDP ST(2), ST(0)
flare_00461771:
    FXCH ST(1)
flare_00461773:
    FCOM dword ptr [EBP + 0x58]
flare_00461776:
    FNSTSW AX
flare_00461778:
    SAHF
flare_00461779:
    JNC flare_00461ac3
flare_0046177f:
    FSQRT
flare_00461781:
    FCOM ST(5)
flare_00461783:
    FNSTSW AX
flare_00461785:
    SAHF
flare_00461786:
    JA flare_0046179c
flare_00461788:
    FSTP ST(0)
flare_0046178a:
    FSTP ST(3)
flare_0046178c:
    FSTP ST(2)
flare_0046178e:
    FSTP ST(1)
flare_00461790:
    FSTP ST(1)
flare_00461792:
    FSTP ST(0)
flare_00461794:
    ADD ESP,0x3c
flare_00461797:
    POP EBP
flare_00461798:
    POP EDI
flare_00461799:
    RET 0x18
flare_0046179c:
    FDIV ST(4), ST(0)
flare_0046179e:
    FDIV ST(2), ST(0)
flare_004617a0:
    FDIV ST(1), ST(0)
flare_004617a2:
    FXCH ST(2)
flare_004617a4:
    FSTP dword ptr [ESP + 0x18]
flare_004617a8:
    FSTP dword ptr [ESP + 0x1c]
flare_004617ac:
    FLD dword ptr [EBP + 0x2c]
flare_004617af:
    FST dword ptr [ESP + 0x4]
flare_004617b3:
    FLD dword ptr [EBP + 0x30]
flare_004617b6:
    FXCH ST(1)
flare_004617b8:
    FMUL st(0), ST(0)
flare_004617ba:
    FXCH ST(1)
flare_004617bc:
    FST dword ptr [ESP]
flare_004617bf:
    FMUL st(0), ST(0)
flare_004617c1:
    FLD dword ptr [EBP + 0x34]
flare_004617c4:
    FXCH ST(1)
flare_004617c6:
    FADDP ST(2), ST(0)
flare_004617c8:
    FST dword ptr [ESP + 0x10]
flare_004617cc:
    FMUL st(0), ST(0)
flare_004617ce:
    FADDP ST(1), ST(0)
flare_004617d0:
    FSQRT
flare_004617d2:
    FCOM ST(4)
flare_004617d4:
    FNSTSW AX
flare_004617d6:
    FSTP dword ptr [ESP + 0x8]
flare_004617da:
    SAHF
flare_004617db:
    FLD dword ptr [ESP + 0x1c]
flare_004617df:
    FLD dword ptr [ESP + 0x18]
flare_004617e3:
    JZ flare_00461a9f
flare_004617e9:
    FSTP ST(5)
flare_004617eb:
    FLD dword ptr [ESP + 0x4]
flare_004617ef:
    FLD dword ptr [ESP + 0x8]
flare_004617f3:
    FDIV ST(1), ST(0)
flare_004617f5:
    FXCH ST(1)
flare_004617f7:
    FSTP dword ptr [ESP + 0x20]
flare_004617fb:
    FLD dword ptr [ESP]
flare_004617fe:
    FDIV st(0), ST(1)
flare_00461800:
    FSTP dword ptr [ESP]
flare_00461803:
    FLD dword ptr [ESP + 0x10]
flare_00461807:
    FDIVRP ST(1), ST(0)
flare_00461809:
    FSTP dword ptr [ESP + 0x10]
flare_0046180d:
    FLD dword ptr [ESP + 0x20]
flare_00461811:
    FLD dword ptr [EBP + 0x40]
flare_00461814:
    FST dword ptr [ESP + 0x8]
flare_00461818:
    FCOMP dword ptr [flareConstant008fa690]
flare_0046181e:
    FNSTSW AX
flare_00461820:
    SAHF
flare_00461821:
    JA flare_00461844
flare_00461823:
    FLD dword ptr [flareConstant008fa690]
flare_00461829:
    FCOMP dword ptr [EBP + 0x44]
flare_0046182c:
    FNSTSW AX
flare_0046182e:
    SAHF
flare_0046182f:
    JC flare_00461844
flare_00461831:
    FSTP ST(0)
flare_00461833:
    FLD dword ptr [flareConstant008fa694]
flare_00461839:
    FSTP dword ptr [ESP]
flare_0046183c:
    FLD dword ptr [flareConstant008fa694]
flare_00461842:
    JMP flare_0046189f
flare_00461844:
    FMUL st(0), ST(4)
flare_00461846:
    FLD dword ptr [ESP]
flare_00461849:
    FMUL st(0), ST(6)
flare_0046184b:
    FADDP ST(1), ST(0)
flare_0046184d:
    FLD dword ptr [ESP + 0x10]
flare_00461851:
    FMUL st(0), ST(2)
flare_00461853:
    FADDP ST(1), ST(0)
flare_00461855:
    FCHS
flare_00461857:
    FCOM dword ptr [ESP + 0x8]
flare_0046185b:
    FNSTSW AX
flare_0046185d:
    SAHF
flare_0046185e:
    JBE flare_00461ad7
flare_00461864:
    FXCH ST(1)
flare_00461866:
    FSTP dword ptr [ESP + 0x1c]
flare_0046186a:
    FLD dword ptr [EBP + 0x44]
flare_0046186d:
    FST dword ptr [ESP + 0x4]
flare_00461871:
    FCOMP ST(1)
flare_00461873:
    FNSTSW AX
flare_00461875:
    SAHF
flare_00461876:
    FLD dword ptr [flareConstant008fa694]
flare_0046187c:
    FSTP dword ptr [ESP]
flare_0046187f:
    FLD dword ptr [ESP + 0x1c]
flare_00461883:
    JA flare_0046188f
flare_00461885:
    FSTP ST(1)
flare_00461887:
    FLD dword ptr [flareConstant008fa694]
flare_0046188d:
    JMP flare_0046189f
flare_0046188f:
    FLD dword ptr [ESP + 0x8]
flare_00461893:
    FSUB ST(2), ST(0)
flare_00461895:
    FLD dword ptr [ESP + 0x4]
flare_00461899:
    FSUBRP ST(1), ST(0)
flare_0046189b:
    FDIVP ST(2), ST(0)
flare_0046189d:
    FXCH ST(1)
flare_0046189f:
    FSTP dword ptr [ESP + 0x20]
flare_004618a3:
    FLD dword ptr [EBP + 0x5c]
flare_004618a6:
    FST dword ptr [ESP + 0x8]
flare_004618aa:
    FCOM ST(2)
flare_004618ac:
    FNSTSW AX
flare_004618ae:
    SAHF
flare_004618af:
    FLD dword ptr [EBP + 0x4c]
flare_004618b2:
    FSUB dword ptr [EBP + 0x48]
flare_004618b5:
    FMUL st(0), ST(3)
flare_004618b7:
    FDIVRP ST(1), ST(0)
flare_004618b9:
    FADD dword ptr [EBP + 0x48]
flare_004618bc:
    FSTP dword ptr [ESP + 0x4]
flare_004618c0:
    FLD dword ptr [ESP + 0x20]
flare_004618c4:
    JNC flare_004618d3
flare_004618c6:
    FLD dword ptr [EBP + 0x54]
flare_004618c9:
    FSUBR ST(3), ST(0)
flare_004618cb:
    FSUB dword ptr [ESP + 0x8]
flare_004618cf:
    FDIVP ST(3), ST(0)
flare_004618d1:
    FMUL st(0), ST(2)
flare_004618d3:
    FSTP ST(2)
flare_004618d5:
    FXCH ST(1)
flare_004618d7:
    FSTP dword ptr [ESP + 0x20]
flare_004618db:
    PUSH EAX
    MOV EAX,dword ptr [flareReference009799fc]
    FLD dword ptr [EAX]
    POP EAX
flare_004618e1:
    FLD dword ptr [ESP + 0x4]
flare_004618e5:
    FMUL ST(1), ST(0)
flare_004618e7:
    FXCH ST(1)
flare_004618e9:
    FST dword ptr [ESP + 0x10]
flare_004618ed:
    PUSH EAX
    MOV EAX,dword ptr [flareReference00979a00]
    FLD dword ptr [EAX]
    POP EAX
flare_004618f3:
    FMUL st(0), ST(2)
flare_004618f5:
    FSTP dword ptr [ESP + 0x8]
flare_004618f9:
    PUSH EAX
    MOV EAX,dword ptr [flareReference00979a04]
    FLD dword ptr [EAX]
    POP EAX
flare_004618ff:
    FMUL st(0), ST(2)
flare_00461901:
    FSTP dword ptr [ESP + 0x24]
flare_00461905:
    PUSH EAX
    MOV EAX,dword ptr [flareReference00979a08]
    FLD dword ptr [EAX]
    POP EAX
flare_0046190b:
    FMUL st(0), ST(2)
flare_0046190d:
    FSTP dword ptr [ESP + 0x28]
flare_00461911:
    PUSH EAX
    MOV EAX,dword ptr [flareReference00979a0c]
    FLD dword ptr [EAX]
    POP EAX
flare_00461917:
    FMUL st(0), ST(2)
flare_00461919:
    FSTP dword ptr [ESP + 0x2c]
flare_0046191d:
    PUSH EAX
    MOV EAX,dword ptr [flareReference00979a10]
    FLD dword ptr [EAX]
    POP EAX
flare_00461923:
    FMULP ST(2), ST(0)
flare_00461925:
    FLD dword ptr [EBP + 0x50]
flare_00461928:
    FMUL ST(5), ST(0)
flare_0046192a:
    FMUL ST(6), ST(0)
flare_0046192c:
    FMULP ST(3), ST(0)
flare_0046192e:
    FLD dword ptr [ESP + 0x14]
flare_00461932:
    FSUBRP ST(5), ST(0)
flare_00461934:
    FXCH ST(5)
flare_00461936:
    FSUBP ST(3), ST(0)
flare_00461938:
    FXCH ST(3)
flare_0046193a:
    FST dword ptr [ESP + 0x14]
flare_0046193e:
    FSUBRP ST(4), ST(0)
flare_00461940:
    FXCH ST(1)
flare_00461942:
    FST dword ptr [ESP + 0x30]
flare_00461946:
    FLD ST(3)
flare_00461948:
    FLD dword ptr [ESP + 0xc]
flare_0046194c:
    FSUBRP ST(3), ST(0)
flare_0046194e:
    FXCH ST(2)
flare_00461950:
    FST dword ptr [ESP + 0xc]
flare_00461954:
    FXCH ST(1)
flare_00461956:
    FSUB dword ptr [ESP + 0x8]
flare_0046195a:
    FLD ST(0)
flare_0046195c:
    FXCH ST(2)
flare_0046195e:
    FSUB dword ptr [ESP + 0x24]
flare_00461962:
    FST dword ptr [ESP + 0x1c]
flare_00461966:
    FLD dword ptr [ESP + 0x28]
flare_0046196a:
    FADD ST(4), ST(0)
flare_0046196c:
    FLD dword ptr [ESP + 0x2c]
flare_00461970:
    FADD ST(4), ST(0)
flare_00461972:
    FXCH ST(2)
flare_00461974:
    FADD st(0), ST(6)
flare_00461976:
    FXCH ST(5)
flare_00461978:
    PUSH EAX
    MOV EAX,dword ptr [flareReference0092a6e0]
    FSTP dword ptr [EAX]
    POP EAX
flare_0046197e:
    FSUB ST(6), ST(0)
flare_00461980:
    FXCH ST(1)
flare_00461982:
    FSUB ST(2), ST(0)
flare_00461984:
    FXCH ST(3)
flare_00461986:
    PUSH EAX
    MOV EAX,dword ptr [flareReference0092a6e4]
    FSTP dword ptr [EAX]
    POP EAX
flare_0046198c:
    FXCH ST(3)
flare_0046198e:
    PUSH EAX
    MOV EAX,dword ptr [flareReference0092a6e8]
    FSTP dword ptr [EAX]
    POP EAX
flare_00461994:
    FLD dword ptr [ESP + 0x1c]
flare_00461998:
    FSUB st(0), ST(4)
flare_0046199a:
    FXCH ST(5)
flare_0046199c:
    PUSH EAX
    MOV EAX,dword ptr [flareReference0092a6f4]
    FSTP dword ptr [EAX]
    POP EAX
flare_004619a2:
    PUSH EAX
    MOV EAX,dword ptr [flareReference0092a6f8]
    FSTP dword ptr [EAX]
    POP EAX
flare_004619a8:
    FXCH ST(3)
flare_004619aa:
    PUSH EAX
    MOV EAX,dword ptr [flareReference0092a6fc]
    FSTP dword ptr [EAX]
    POP EAX
flare_004619b0:
    FLD dword ptr [ESP + 0x10]
flare_004619b4:
    FADD dword ptr [ESP + 0x14]
flare_004619b8:
    FLD ST(0)
flare_004619ba:
    FADD st(0), ST(2)
flare_004619bc:
    FLD dword ptr [ESP + 0x8]
flare_004619c0:
    FXCH ST(3)
flare_004619c2:
    FSUBP ST(2), ST(0)
flare_004619c4:
    FXCH ST(2)
flare_004619c6:
    FADD dword ptr [ESP + 0x30]
flare_004619ca:
    FLD ST(0)
flare_004619cc:
    FADD st(0), ST(5)
flare_004619ce:
    FLD dword ptr [ESP + 0x24]
flare_004619d2:
    FXCH ST(6)
flare_004619d4:
    FSUBP ST(2), ST(0)
flare_004619d6:
    FXCH ST(5)
flare_004619d8:
    FADD dword ptr [ESP + 0xc]
flare_004619dc:
    FST dword ptr [ESP + 0x24]
flare_004619e0:
    FADD st(0), ST(4)
flare_004619e2:
    FXCH ST(3)
flare_004619e4:
    PUSH EAX
    MOV EAX,dword ptr [flareReference0092a708]
    FSTP dword ptr [EAX]
    POP EAX
flare_004619ea:
    FXCH ST(4)
flare_004619ec:
    PUSH EAX
    MOV EAX,dword ptr [flareReference0092a70c]
    FSTP dword ptr [EAX]
    POP EAX
flare_004619f2:
    FXCH ST(1)
flare_004619f4:
    PUSH EAX
    MOV EAX,dword ptr [flareReference0092a710]
    FSTP dword ptr [EAX]
    POP EAX
flare_004619fa:
    FLD dword ptr [ESP + 0x24]
flare_004619fe:
    FSUBRP ST(2), ST(0)
flare_00461a00:
    PUSH EAX
    MOV EAX,dword ptr [flareReference0092a71c]
    FSTP dword ptr [EAX]
    POP EAX
flare_00461a06:
    FXCH ST(1)
flare_00461a08:
    PUSH EAX
    MOV EAX,dword ptr [flareReference0092a720]
    FSTP dword ptr [EAX]
    POP EAX
flare_00461a0e:
    PUSH EAX
    MOV EAX,dword ptr [flareReference0092a724]
    FSTP dword ptr [EAX]
    POP EAX
flare_00461a14:
    MOV EAX,dword ptr [EBP + 0x60]
flare_00461a17:
    MOV dword ptr [ESP + 0x38],EAX
flare_00461a1b:
    FLD dword ptr [ESP + 0x20]
flare_00461a1f:
    FMUL dword ptr [EBP + 0x38]
flare_00461a22:
    FLD dword ptr [ESP]
flare_00461a25:
    FADDP ST(1), ST(0)
flare_00461a27:
    FSTP dword ptr [ESP + 0x34]
flare_00461a2b:
    MOV EAX,dword ptr [ESP + 0x34]
flare_00461a2f:
    CMP EAX,0x40000000
flare_00461a34:
    JC flare_00461a3d
flare_00461a36:
    MOV EAX,0xff
flare_00461a3b:
    JMP flare_00461a4e
flare_00461a3d:
    CMP EAX,0x3f800000
flare_00461a42:
    JA flare_00461a48
flare_00461a44:
    XOR EAX,EAX
flare_00461a46:
    JMP flare_00461a4e
flare_00461a48:
    SHR EAX,0xf
flare_00461a4b:
    MOVZX EAX,AL
flare_00461a4e:
    MOV byte ptr [ESP + 0x3b],AL
flare_00461a52:
    PUSH EAX
    MOV EAX,dword ptr [flareReference009b560c]
    MOV ECX,dword ptr [EAX]
    POP EAX
flare_00461a58:
    MOV EAX,dword ptr [ECX]
flare_00461a5a:
    PUSH dword ptr [ESP + 0x38]
flare_00461a5e:
    CALL dword ptr [EAX + 0x98]
flare_00461a64:
    PUSH EAX
    MOV EAX,dword ptr [flareReference009b560c]
    MOV ECX,dword ptr [EAX]
    POP EAX
flare_00461a6a:
    MOV EAX,dword ptr [ECX]
flare_00461a6c:
    PUSH dword ptr [EBP + 0x64]
flare_00461a6f:
    PUSH 0x0
flare_00461a71:
    CALL dword ptr [EAX + 0x58]
flare_00461a74:
    PUSH EAX
    MOV EAX,dword ptr [flareReference009b560c]
    MOV ECX,dword ptr [EAX]
    POP EAX
flare_00461a7a:
    MOV EAX,dword ptr [ECX]
flare_00461a7c:
    PUSH 0x14
flare_00461a7e:
    PUSH dword ptr [flareVertices]
flare_00461a83:
    PUSH 0x2
flare_00461a85:
    PUSH 0x5
flare_00461a87:
    CALL dword ptr [EAX + 0x158]
flare_00461a8d:
    ADD ESP,0x3c
flare_00461a90:
    POP EBP
flare_00461a91:
    POP EDI
flare_00461a92:
    RET 0x18
flare_00461a95:
    FSTP ST(0)
flare_00461a97:
    ADD ESP,0x3c
flare_00461a9a:
    POP EBP
flare_00461a9b:
    POP EDI
flare_00461a9c:
    RET 0x18
flare_00461a9f:
    FLD dword ptr [flareConstant008fa68c]
flare_00461aa5:
    FSTP dword ptr [ESP + 0x10]
flare_00461aa9:
    FLD dword ptr [flareConstant008fa68c]
flare_00461aaf:
    FSTP dword ptr [ESP]
flare_00461ab2:
    FXCH ST(5)
flare_00461ab4:
    JMP flare_00461811
flare_00461ab9:
    FSTP ST(0)
flare_00461abb:
    ADD ESP,0x3c
flare_00461abe:
    POP EBP
flare_00461abf:
    POP EDI
flare_00461ac0:
    RET 0x18
flare_00461ac3:
    FSTP ST(0)
flare_00461ac5:
    FSTP ST(3)
flare_00461ac7:
    FSTP ST(2)
flare_00461ac9:
    FSTP ST(1)
flare_00461acb:
    FSTP ST(1)
flare_00461acd:
    FSTP ST(0)
flare_00461acf:
    ADD ESP,0x3c
flare_00461ad2:
    POP EBP
flare_00461ad3:
    POP EDI
flare_00461ad4:
    RET 0x18
flare_00461ad7:
    FSTP ST(2)
flare_00461ad9:
    FSTP ST(3)
flare_00461adb:
    FSTP ST(2)
flare_00461add:
    FSTP ST(2)
flare_00461adf:
    FSTP ST(0)
flare_00461ae1:
    FSTP ST(0)
flare_00461ae3:
    ADD ESP,0x3c
flare_00461ae6:
    POP EBP
flare_00461ae7:
    POP EDI
flare_00461ae8:
    RET 0x18
