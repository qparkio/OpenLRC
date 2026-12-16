//Native 00487618; complete source from output/garage_physical_activation_dependencies, no execution.
control_00487618:
    PUSH EDI
control_00487619:
    PUSH ESI
control_0048761a:
    PUSH EBP
control_0048761b:
    PUSH EBX
control_0048761c:
    SUB ESP,0x70
control_0048761f:
    MOV EDI,ECX
control_00487621:
    FLD dword ptr [ESP + 0x84]
control_00487628:
    FLD dword ptr [EDI]
control_0048762a:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal0092a74c]
    FLD dword ptr [EDX]
    POP EDX
control_00487630:
    FLD ST(1)
control_00487632:
    FSUB st(0), ST(3)
control_00487634:
    FDIV st(0), ST(1)
control_00487636:
    FXCH ST(2)
control_00487638:
    FADD st(0), ST(3)
control_0048763a:
    FDIV st(0), ST(1)
control_0048763c:
    FXCH ST(2)
control_0048763e:
    FNSTCW word ptr [ESP + 0x30]
control_00487642:
    MOVZX EAX,word ptr [ESP + 0x30]
control_00487647:
    AND EAX,0xfffff3ff
control_0048764c:
    OR EAX,0x400
control_00487651:
    MOV dword ptr [ESP + 0x38],EAX
control_00487655:
    FLDCW word ptr [ESP + 0x38]
control_00487659:
    FISTP dword ptr [ESP + 0x40]
control_0048765d:
    FLDCW word ptr [ESP + 0x30]
control_00487661:
    MOV ESI,dword ptr [ESP + 0x40]
control_00487665:
    FLD dword ptr [EDI + 0x4]
control_00487668:
    FLD ST(0)
control_0048766a:
    FSUB st(0), ST(4)
control_0048766c:
    FDIV st(0), ST(2)
control_0048766e:
    FXCH ST(1)
control_00487670:
    FADD st(0), ST(4)
control_00487672:
    FDIV st(0), ST(2)
control_00487674:
    FXCH ST(1)
control_00487676:
    FNSTCW word ptr [ESP + 0x30]
control_0048767a:
    MOVZX EAX,word ptr [ESP + 0x30]
control_0048767f:
    AND EAX,0xfffff3ff
control_00487684:
    OR EAX,0x400
control_00487689:
    MOV dword ptr [ESP + 0x38],EAX
control_0048768d:
    FLDCW word ptr [ESP + 0x38]
control_00487691:
    FISTP dword ptr [ESP + 0x40]
control_00487695:
    FLDCW word ptr [ESP + 0x30]
control_00487699:
    MOV EBP,dword ptr [ESP + 0x40]
control_0048769d:
    FLD dword ptr [EDI + 0x8]
control_004876a0:
    FLD ST(0)
control_004876a2:
    FSUB st(0), ST(5)
control_004876a4:
    FDIV st(0), ST(3)
control_004876a6:
    FXCH ST(1)
control_004876a8:
    FADD st(0), ST(5)
control_004876aa:
    FDIVRP ST(3), ST(0)
control_004876ac:
    FNSTCW word ptr [ESP + 0x30]
control_004876b0:
    MOVZX EAX,word ptr [ESP + 0x30]
control_004876b5:
    AND EAX,0xfffff3ff
control_004876ba:
    OR EAX,0x400
control_004876bf:
    MOV dword ptr [ESP + 0x38],EAX
control_004876c3:
    FLDCW word ptr [ESP + 0x38]
control_004876c7:
    FISTP dword ptr [ESP + 0x40]
control_004876cb:
    FLDCW word ptr [ESP + 0x30]
control_004876cf:
    MOV EBX,dword ptr [ESP + 0x40]
control_004876d3:
    FXCH ST(2)
control_004876d5:
    FNSTCW word ptr [ESP + 0x30]
control_004876d9:
    MOVZX EAX,word ptr [ESP + 0x30]
control_004876de:
    AND EAX,0xfffff3ff
control_004876e3:
    OR EAX,0x400
control_004876e8:
    MOV dword ptr [ESP + 0x38],EAX
control_004876ec:
    FLDCW word ptr [ESP + 0x38]
control_004876f0:
    FISTP dword ptr [ESP + 0x40]
control_004876f4:
    FLDCW word ptr [ESP + 0x30]
control_004876f8:
    MOV ECX,dword ptr [ESP + 0x40]
control_004876fc:
    FXCH ST(1)
control_004876fe:
    FNSTCW word ptr [ESP + 0x30]
control_00487702:
    MOVZX EAX,word ptr [ESP + 0x30]
control_00487707:
    AND EAX,0xfffff3ff
control_0048770c:
    OR EAX,0x400
control_00487711:
    MOV dword ptr [ESP + 0x38],EAX
control_00487715:
    FLDCW word ptr [ESP + 0x38]
control_00487719:
    FISTP dword ptr [ESP + 0x40]
control_0048771d:
    FLDCW word ptr [ESP + 0x30]
control_00487721:
    MOV EDX,dword ptr [ESP + 0x40]
control_00487725:
    FNSTCW word ptr [ESP + 0x30]
control_00487729:
    MOVZX EAX,word ptr [ESP + 0x30]
control_0048772e:
    AND EAX,0xfffff3ff
control_00487733:
    OR EAX,0x400
control_00487738:
    MOV dword ptr [ESP + 0x38],EAX
control_0048773c:
    FLDCW word ptr [ESP + 0x38]
control_00487740:
    FISTP dword ptr [ESP + 0x40]
control_00487744:
    FLDCW word ptr [ESP + 0x30]
control_00487748:
    MOV EAX,dword ptr [ESP + 0x40]
control_0048774c:
    CMP ESI,ECX
control_0048774e:
    JG control_00487960
control_00487754:
    MOV dword ptr [ESP + 0x68],EDI
control_00487758:
    FSTP ST(0)
control_0048775a:
    MOV EDI,EBP
control_0048775c:
    CMP EBP,EDX
control_0048775e:
    JG control_0048791e
control_00487764:
    MOV dword ptr [ESP + 0x54],ECX
control_00487768:
    MOV dword ptr [ESP + 0x4c],EBP
control_0048776c:
    MOV dword ptr [ESP + 0x48],ESI
control_00487770:
    MOV ECX,EBX
control_00487772:
    CMP EBX,EAX
control_00487774:
    JG control_00487909
control_0048777a:
    MOV dword ptr [ESP + 0x64],ECX
control_0048777e:
    MOV dword ptr [ESP + 0x60],EDI
control_00487782:
    MOV dword ptr [ESP + 0x5c],EAX
control_00487786:
    MOV dword ptr [ESP + 0x58],EDX
control_0048778a:
    MOV dword ptr [ESP + 0x50],EBX
control_0048778e:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal0093123c]
    MOV ECX,dword ptr [EDX]
    POP EDX
control_00487794:
    DEC ECX
control_00487795:
    MOV EDX,dword ptr [ESP + 0x48]
control_00487799:
    MOV dword ptr [ESP + 0x6c],ECX
control_0048779d:
    NOT ECX
control_0048779f:
    AND EDX,ECX
control_004877a1:
    MOV ESI,dword ptr [ESP + 0x60]
control_004877a5:
    AND ESI,ECX
control_004877a7:
    XOR EAX,EAX
control_004877a9:
    AND ECX,dword ptr [ESP + 0x64]
control_004877ad:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal0093122c]
    MOV EBP,dword ptr [EDX]
    POP EDX
control_004877b3:
    TEST EBP,EBP
control_004877b5:
    JLE control_004877d8
control_004877b7:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931230]
    MOV EBX,dword ptr [EDX]
    POP EDX
control_004877bd:
    MOV EDI,dword ptr [EBX + EAX*0x4]
control_004877c0:
    TEST EDI,EDI
control_004877c2:
    JZ control_004877d3
control_004877c4:
    CMP EDX,dword ptr [EDI + 0x20]
control_004877c7:
    JNZ control_004877d3
control_004877c9:
    CMP ESI,dword ptr [EDI + 0x24]
control_004877cc:
    JNZ control_004877d3
control_004877ce:
    CMP ECX,dword ptr [EDI + 0x28]
control_004877d1:
    JZ control_004877d8
control_004877d3:
    INC EAX
control_004877d4:
    CMP EAX,EBP
control_004877d6:
    JL control_004877bd
control_004877d8:
    CMP EAX,EBP
control_004877da:
    JL control_004877e3
control_004877dc:
    XOR EDI,EDI
control_004877de:
    JMP control_00487871
control_004877e3:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931230]
    MOV EDI,dword ptr [EDX]
    POP EDX
control_004877e9:
    MOV EDI,dword ptr [EDI + EAX*0x4]
control_004877ec:
    MOV ESI,dword ptr [ESP + 0x48]
control_004877f0:
    MOV EAX,dword ptr [ESP + 0x6c]
control_004877f4:
    AND ESI,EAX
control_004877f6:
    MOV EBP,dword ptr [ESP + 0x60]
control_004877fa:
    AND EBP,EAX
control_004877fc:
    AND EAX,dword ptr [ESP + 0x64]
control_00487800:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931238]
    MOV ECX,dword ptr [EDX]
    POP EDX
control_00487806:
    MOV EBX,0x1
control_0048780b:
    MOV dword ptr [ESP + 0x6c],EAX
control_0048780f:
    SHL EBX,CL
control_00487811:
    SAR EBX,0x1
control_00487813:
    CMP EBX,0x1
control_00487816:
    JZ control_00487938
control_0048781c:
    TEST EBX,ESI
control_0048781e:
    JZ control_00487827
control_00487820:
    MOV EAX,0x1
control_00487825:
    JMP control_00487829
control_00487827:
    XOR EAX,EAX
control_00487829:
    TEST EBP,EBX
control_0048782b:
    JZ control_00487834
control_0048782d:
    MOV EDX,0x1
control_00487832:
    JMP control_00487836
control_00487834:
    XOR EDX,EDX
control_00487836:
    MOV ECX,dword ptr [ESP + 0x6c]
control_0048783a:
    TEST ECX,EBX
control_0048783c:
    JZ control_00487845
control_0048783e:
    MOV ECX,0x1
control_00487843:
    JMP control_00487847
control_00487845:
    XOR ECX,ECX
control_00487847:
    ADD EAX,EAX
control_00487849:
    ADD EAX,EAX
control_0048784b:
    ADD EDI,EAX
control_0048784d:
    ADD EDX,EDX
control_0048784f:
    ADD EDX,EDX
control_00487851:
    ADD EDX,EDX
control_00487853:
    ADD EDI,EDX
control_00487855:
    ADD ECX,ECX
control_00487857:
    MOV ECX,dword ptr [EDI + ECX*0x8]
control_0048785a:
    TEST ECX,ECX
control_0048785c:
    JZ control_00487931
control_00487862:
    PUSH EBX
control_00487863:
    MOV EAX,dword ptr [ESP + 0x70]
control_00487867:
    PUSH EAX
control_00487868:
    PUSH EBP
control_00487869:
    PUSH ESI
control_0048786a:
    CALL physicalSpatialLeaf
control_0048786f:
    MOV EDI,EAX
control_00487871:
    TEST EDI,EDI
control_00487873:
    JZ control_004878e6
control_00487875:
    XOR ESI,ESI
control_00487877:
    MOV EAX,dword ptr [EDI + 0x4]
control_0048787a:
    TEST EAX,EAX
control_0048787c:
    JLE control_004878e6
control_0048787e:
    MOV EBP,dword ptr [ESP + 0x68]
control_00487882:
    MOV EDX,dword ptr [EDI + 0x8]
control_00487885:
    MOV EBX,dword ptr [EDX + ESI*0x4]
control_00487888:
    TEST EBX,EBX
control_0048788a:
    JZ control_004878e1
control_0048788c:
    MOV EDX,dword ptr [EBX]
control_0048788e:
    LEA EAX,[ESP]
control_00487891:
    MOV ECX,EBX
control_00487893:
    PUSH EAX
control_00487894:
    CALL dword ptr [EDX]
control_00487896:
    FLD dword ptr [ESP + 0x24]
control_0048789a:
    FLD dword ptr [ESP + 0x28]
control_0048789e:
    FLD dword ptr [ESP + 0x2c]
control_004878a2:
    FXCH ST(2)
control_004878a4:
    FSUB dword ptr [EBP]
control_004878a7:
    FXCH ST(1)
control_004878a9:
    FSUB dword ptr [EBP + 0x4]
control_004878ac:
    FXCH ST(1)
control_004878ae:
    FMUL st(0), ST(0)
control_004878b0:
    FXCH ST(1)
control_004878b2:
    FMUL st(0), ST(0)
control_004878b4:
    FXCH ST(2)
control_004878b6:
    FSUB dword ptr [EBP + 0x8]
control_004878b9:
    FXCH ST(2)
control_004878bb:
    FADDP ST(1), ST(0)
control_004878bd:
    FXCH ST(1)
control_004878bf:
    FMUL st(0), ST(0)
control_004878c1:
    FADDP ST(1), ST(0)
control_004878c3:
    FSQRT
control_004878c5:
    FCOMP dword ptr [ESP + 0x84]
control_004878cc:
    FNSTSW AX
control_004878ce:
    SAHF
control_004878cf:
    JBE control_004878d6
control_004878d1:
    MOV EAX,dword ptr [EDI + 0x4]
control_004878d4:
    JMP control_004878e1
control_004878d6:
    MOV EAX,dword ptr [EBX]
control_004878d8:
    MOV ECX,EBX
control_004878da:
    CALL dword ptr [EAX + 0x7c]
control_004878dd:
    DEC ESI
control_004878de:
    MOV EAX,dword ptr [EDI + 0x4]
control_004878e1:
    INC ESI
control_004878e2:
    CMP ESI,EAX
control_004878e4:
    JL control_00487882
control_004878e6:
    MOV EAX,dword ptr [ESP + 0x64]
control_004878ea:
    INC EAX
control_004878eb:
    MOV EDX,dword ptr [ESP + 0x5c]
control_004878ef:
    MOV dword ptr [ESP + 0x64],EAX
control_004878f3:
    CMP EAX,EDX
control_004878f5:
    JLE control_0048778e
control_004878fb:
    MOV EDI,dword ptr [ESP + 0x60]
control_004878ff:
    MOV EAX,EDX
control_00487901:
    MOV EDX,dword ptr [ESP + 0x58]
control_00487905:
    MOV EBX,dword ptr [ESP + 0x50]
control_00487909:
    INC EDI
control_0048790a:
    CMP EDI,EDX
control_0048790c:
    JLE control_00487770
control_00487912:
    MOV ECX,dword ptr [ESP + 0x54]
control_00487916:
    MOV EBP,dword ptr [ESP + 0x4c]
control_0048791a:
    MOV ESI,dword ptr [ESP + 0x48]
control_0048791e:
    INC ESI
control_0048791f:
    CMP ESI,ECX
control_00487921:
    JLE control_0048775a
control_00487927:
    ADD ESP,0x70
control_0048792a:
    POP EBX
control_0048792b:
    POP EBP
control_0048792c:
    POP ESI
control_0048792d:
    POP EDI
control_0048792e:
    RET 0x4
control_00487931:
    XOR EDI,EDI
control_00487933:
    JMP control_00487871
control_00487938:
    AND ESI,0x1
control_0048793b:
    ADD ESI,ESI
control_0048793d:
    ADD ESI,ESI
control_0048793f:
    ADD EDI,ESI
control_00487941:
    AND EBP,0x1
control_00487944:
    ADD EBP,EBP
control_00487946:
    ADD EBP,EBP
control_00487948:
    ADD EBP,EBP
control_0048794a:
    AND EAX,0x1
control_0048794d:
    ADD EAX,EAX
control_0048794f:
    ADD EAX,EAX
control_00487951:
    ADD EAX,EAX
control_00487953:
    ADD EAX,EAX
control_00487955:
    ADD EBP,EAX
control_00487957:
    MOV EDI,dword ptr [EBP + EDI*0x1]
control_0048795b:
    JMP control_00487871
control_00487960:
    FSTP ST(0)
control_00487962:
    ADD ESP,0x70
control_00487965:
    POP EBX
control_00487966:
    POP EBP
control_00487967:
    POP ESI
control_00487968:
    POP EDI
control_00487969:
    RET 0x4
