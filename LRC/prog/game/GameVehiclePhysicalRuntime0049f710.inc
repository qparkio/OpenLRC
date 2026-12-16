//Complete original0049f710; recovery\native\output\garage_physical_lifecycle_tables\function_0049f710.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0049f710:
    PUSH EDI
physicalRuntime_0049f711:
    PUSH ESI
physicalRuntime_0049f712:
    PUSH EBP
physicalRuntime_0049f713:
    PUSH EBX
physicalRuntime_0049f714:
    SUB ESP,0x30
physicalRuntime_0049f717:
    MOV ESI,ECX
physicalRuntime_0049f719:
    MOV ECX,ESI
physicalRuntime_0049f71b:
    CALL Native00453994
physicalRuntime_0049f720:
    XOR EDX,EDX
physicalRuntime_0049f722:
    MOV EBX,dword ptr [ESI + 0x4b8]
physicalRuntime_0049f728:
    TEST EBX,EBX
physicalRuntime_0049f72a:
    JLE physicalRuntime_0049fd41
physicalRuntime_0049f730:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a764]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_0049f736:
    LEA EBX,[EDX + EDX*0x4]
physicalRuntime_0049f739:
    ADD EBX,EBX
physicalRuntime_0049f73b:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0049f73f:
    ADD EBX,EBX
physicalRuntime_0049f741:
    LEA EAX,[EBX + EBX*0x1]
physicalRuntime_0049f744:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a768]
    FILD dword ptr [EDX]
    POP EDX
physicalRuntime_0049f74a:
    ADD EAX,EAX
physicalRuntime_0049f74c:
    ADD EAX,EAX
physicalRuntime_0049f74e:
    FST dword ptr [ESP + 0x20]
physicalRuntime_0049f752:
    FCHS
physicalRuntime_0049f754:
    ADD EAX,EAX
physicalRuntime_0049f756:
    SUB EAX,EBX
physicalRuntime_0049f758:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0049f75c:
    MOV EBX,dword ptr [ESI + 0x4bc]
physicalRuntime_0049f762:
    INC EDX
physicalRuntime_0049f763:
    FLD dword ptr [EAX + EBX*0x1 + 0xd4]
physicalRuntime_0049f76a:
    FLD ST(0)
physicalRuntime_0049f76c:
    FABS
physicalRuntime_0049f76e:
    FMUL dword ptr [ESI + 0x56c]
physicalRuntime_0049f774:
    FADD dword ptr [ESI + 0x568]
physicalRuntime_0049f77a:
    FMULP ST(1), ST(0)
physicalRuntime_0049f77c:
    FMUL st(0), ST(1)
physicalRuntime_0049f77e:
    FDIV st(0), ST(2)
physicalRuntime_0049f780:
    FADD dword ptr [EAX + EBX*0x1 + 0xd0]
physicalRuntime_0049f787:
    FSTP dword ptr [EAX + EBX*0x1 + 0xd0]
physicalRuntime_0049f78e:
    MOV EBX,dword ptr [ESI + 0x4b8]
physicalRuntime_0049f794:
    ADD EAX,0x12c
physicalRuntime_0049f799:
    CMP EDX,EBX
physicalRuntime_0049f79b:
    JL physicalRuntime_0049f75c
physicalRuntime_0049f79d:
    FSTP ST(1)
physicalRuntime_0049f79f:
    FSTP ST(0)
physicalRuntime_0049f7a1:
    MOV EBP,dword ptr [ESI + 0x4ac]
physicalRuntime_0049f7a7:
    MOV ECX,ESI
physicalRuntime_0049f7a9:
    PUSH EBP
physicalRuntime_0049f7aa:
    CALL physicalRuntimeDependency004a7784
physicalRuntime_0049f7af:
    FLD dword ptr [ESI + 0x528]
physicalRuntime_0049f7b5:
    FST dword ptr [ESP + 0x24]
physicalRuntime_0049f7b9:
    FMULP ST(1), ST(0)
physicalRuntime_0049f7bb:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_0049f7bf:
    FCOMP dword ptr [physicalRuntimeConstant008faf78]
physicalRuntime_0049f7c5:
    FNSTSW AX
physicalRuntime_0049f7c7:
    SAHF
physicalRuntime_0049f7c8:
    JC physicalRuntime_0049f7e3
physicalRuntime_0049f7ca:
    FLD dword ptr [ESI + 0x514]
physicalRuntime_0049f7d0:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0049f7d4:
    FCOMP ST(1)
physicalRuntime_0049f7d6:
    FNSTSW AX
physicalRuntime_0049f7d8:
    SAHF
physicalRuntime_0049f7d9:
    JA physicalRuntime_0049fc6c
physicalRuntime_0049f7df:
    FSTP ST(0)
physicalRuntime_0049f7e1:
    JMP physicalRuntime_0049f85d
physicalRuntime_0049f7e3:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0049f7e7:
    FCHS
physicalRuntime_0049f7e9:
    XOR EAX,EAX
physicalRuntime_0049f7eb:
    FDIV dword ptr [ESP + 0x24]
physicalRuntime_0049f7ef:
    TEST EBX,EBX
physicalRuntime_0049f7f1:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_0049f7f5:
    JLE physicalRuntime_0049f853
physicalRuntime_0049f7f7:
    LEA EBP,[EAX + EAX*0x4]
physicalRuntime_0049f7fa:
    ADD EBP,EBP
physicalRuntime_0049f7fc:
    ADD EBP,EBP
physicalRuntime_0049f7fe:
    LEA EDX,[EBP + EBP*0x1]
physicalRuntime_0049f802:
    ADD EDX,EDX
physicalRuntime_0049f804:
    ADD EDX,EDX
physicalRuntime_0049f806:
    ADD EDX,EDX
physicalRuntime_0049f808:
    SUB EDX,EBP
physicalRuntime_0049f80a:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0049f80e:
    MOV EDI,dword ptr [ESI + 0x4bc]
physicalRuntime_0049f814:
    MOVZX EBP,byte ptr [EDX + EDI*0x1 + 0x115]
physicalRuntime_0049f81c:
    TEST EBP,EBP
physicalRuntime_0049f81e:
    JZ physicalRuntime_0049f836
physicalRuntime_0049f820:
    FLD dword ptr [EDX + EDI*0x1 + 0xd4]
physicalRuntime_0049f827:
    FADD st(0), ST(1)
physicalRuntime_0049f829:
    FSTP dword ptr [EDX + EDI*0x1 + 0xd4]
physicalRuntime_0049f830:
    MOV EBX,dword ptr [ESI + 0x4b8]
physicalRuntime_0049f836:
    ADD EDX,0x12c
physicalRuntime_0049f83c:
    INC EAX
physicalRuntime_0049f83d:
    CMP EAX,EBX
physicalRuntime_0049f83f:
    JL physicalRuntime_0049f80e
physicalRuntime_0049f841:
    FSTP ST(0)
physicalRuntime_0049f843:
    MOV EBP,dword ptr [ESI + 0x4ac]
physicalRuntime_0049f849:
    FLD dword ptr [ESI + 0x528]
physicalRuntime_0049f84f:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0049f853:
    FLD dword ptr [physicalRuntimeConstant008faf78]
physicalRuntime_0049f859:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_0049f85d:
    FLD dword ptr [physicalRuntimeConstant008faf78]
physicalRuntime_0049f863:
    MOV ECX,ESI
physicalRuntime_0049f865:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0049f869:
    FCOM ST(1)
physicalRuntime_0049f86b:
    FNSTSW AX
physicalRuntime_0049f86d:
    SAHF
physicalRuntime_0049f86e:
    FXCH ST(1)
physicalRuntime_0049f870:
    JNC physicalRuntime_0049f874
physicalRuntime_0049f872:
    FST ST(1)
physicalRuntime_0049f874:
    FSTP ST(0)
physicalRuntime_0049f876:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_0049f87a:
    PUSH EDI
physicalRuntime_0049f87b:
    FSTP dword ptr [ESP]
physicalRuntime_0049f87e:
    CALL physicalRuntimeDependency0049cf54
physicalRuntime_0049f883:
    FMUL dword ptr [ESI + 0x2bc]
physicalRuntime_0049f889:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0049f88d:
    FLD ST(0)
physicalRuntime_0049f88f:
    FABS
physicalRuntime_0049f891:
    FMUL dword ptr [ESI + 0x564]
physicalRuntime_0049f897:
    FADD dword ptr [ESI + 0x560]
physicalRuntime_0049f89d:
    FMULP ST(1), ST(0)
physicalRuntime_0049f89f:
    FSUBP ST(1), ST(0)
physicalRuntime_0049f8a1:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0049f8a5:
    FCOMP dword ptr [physicalRuntimeConstant008faf78]
physicalRuntime_0049f8ab:
    FNSTSW AX
physicalRuntime_0049f8ad:
    SAHF
physicalRuntime_0049f8ae:
    JBE physicalRuntime_0049f906
physicalRuntime_0049f8b0:
    FLD dword ptr [ESI + 0x168]
physicalRuntime_0049f8b6:
    FMUL st(0), ST(0)
physicalRuntime_0049f8b8:
    FLD dword ptr [ESI + 0x16c]
physicalRuntime_0049f8be:
    FMUL st(0), ST(0)
physicalRuntime_0049f8c0:
    FADDP ST(1), ST(0)
physicalRuntime_0049f8c2:
    FLD dword ptr [ESI + 0x170]
physicalRuntime_0049f8c8:
    FMUL st(0), ST(0)
physicalRuntime_0049f8ca:
    FADDP ST(1), ST(0)
physicalRuntime_0049f8cc:
    FLD dword ptr [ESI + 0x550]
physicalRuntime_0049f8d2:
    FLD ST(0)
physicalRuntime_0049f8d4:
    FMUL st(0), ST(0)
physicalRuntime_0049f8d6:
    FCOMP ST(2)
physicalRuntime_0049f8d8:
    FNSTSW AX
physicalRuntime_0049f8da:
    SAHF
physicalRuntime_0049f8db:
    JC physicalRuntime_0049f8e3
physicalRuntime_0049f8dd:
    FSTP ST(0)
physicalRuntime_0049f8df:
    FSTP ST(0)
physicalRuntime_0049f8e1:
    JMP physicalRuntime_0049f906
physicalRuntime_0049f8e3:
    FXCH ST(1)
physicalRuntime_0049f8e5:
    FSQRT
physicalRuntime_0049f8e7:
    FLD dword ptr [ESI + 0x554]
physicalRuntime_0049f8ed:
    FSUBR ST(1), ST(0)
physicalRuntime_0049f8ef:
    FSUBRP ST(2), ST(0)
physicalRuntime_0049f8f1:
    FDIVRP ST(1), ST(0)
physicalRuntime_0049f8f3:
    FLD dword ptr [physicalRuntimeConstant008faf78]
physicalRuntime_0049f8f9:
    FCOM ST(1)
physicalRuntime_0049f8fb:
    FNSTSW AX
physicalRuntime_0049f8fd:
    SAHF
physicalRuntime_0049f8fe:
    JBE physicalRuntime_0049f902
physicalRuntime_0049f900:
    FST ST(1)
physicalRuntime_0049f902:
    FSTP ST(0)
physicalRuntime_0049f904:
    FMULP ST(1), ST(0)
physicalRuntime_0049f906:
    ADD ESP,-0x8
physicalRuntime_0049f909:
    MOV ECX,ESI
physicalRuntime_0049f90b:
    FMUL dword ptr [ESP + 0x2c]
physicalRuntime_0049f90f:
    FMUL dword ptr [ESP + 0x30]
physicalRuntime_0049f913:
    FDIV dword ptr [ESP + 0x28]
physicalRuntime_0049f917:
    FSTP dword ptr [ESP]
physicalRuntime_0049f91a:
    MOV dword ptr [ESP + 0x4],EBP
physicalRuntime_0049f91e:
    CALL Native0049fd70
physicalRuntime_0049f923:
    MOV EAX,dword ptr [ESI]
physicalRuntime_0049f925:
    MOV ECX,ESI
physicalRuntime_0049f927:
    CALL dword ptr [EAX + 0xbc]
physicalRuntime_0049f92d:
    MOVZX EAX,byte ptr [ESI + 0x558]
physicalRuntime_0049f934:
    TEST EAX,EAX
physicalRuntime_0049f936:
    JNZ physicalRuntime_0049f951
physicalRuntime_0049f938:
    FLD dword ptr [ESI + 0x528]
physicalRuntime_0049f93e:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0049f942:
    FLD dword ptr [physicalRuntimeConstant008faf78]
physicalRuntime_0049f948:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0049f94c:
    JMP physicalRuntime_0049fb6b
physicalRuntime_0049f951:
    MOV EDI,dword ptr [ESI + 0x4f8]
physicalRuntime_0049f957:
    MOV EBX,EDI
physicalRuntime_0049f959:
    MOV EBP,dword ptr [ESI + 0x4ec]
physicalRuntime_0049f95f:
    FLD dword ptr [ESI + 0x528]
physicalRuntime_0049f965:
    FLD ST(0)
physicalRuntime_0049f967:
    FABS
physicalRuntime_0049f969:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0049f96d:
    TEST EBP,EBP
physicalRuntime_0049f96f:
    JZ physicalRuntime_0049fa8a
physicalRuntime_0049f975:
    FLD dword ptr [physicalRuntimeConstant008faf78]
physicalRuntime_0049f97b:
    FST dword ptr [ESP + 0x20]
physicalRuntime_0049f97f:
    FLD dword ptr [ESI + 0x500]
physicalRuntime_0049f985:
    FCOM ST(1)
physicalRuntime_0049f987:
    FXCH ST(1)
physicalRuntime_0049f989:
    FSTP ST(0)
physicalRuntime_0049f98b:
    FNSTSW AX
physicalRuntime_0049f98d:
    SAHF
physicalRuntime_0049f98e:
    JBE physicalRuntime_0049f9a9
physicalRuntime_0049f990:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a768]
    FILD dword ptr [EDX]
    POP EDX
physicalRuntime_0049f996:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a764]
    FDIVR dword ptr [EDX]
    POP EDX
physicalRuntime_0049f99c:
    FSUBP ST(1), ST(0)
physicalRuntime_0049f99e:
    FSTP dword ptr [ESI + 0x500]
physicalRuntime_0049f9a4:
    JMP physicalRuntime_0049fb1e
physicalRuntime_0049f9a9:
    FSTP ST(0)
physicalRuntime_0049f9ab:
    MOV EDX,dword ptr [ESI + 0x4f0]
physicalRuntime_0049f9b1:
    LEA EAX,[EDI + EDI*0x1]
physicalRuntime_0049f9b4:
    ADD EAX,EAX
physicalRuntime_0049f9b6:
    LEA ECX,[EAX + EAX*0x1]
physicalRuntime_0049f9b9:
    ADD ECX,EAX
physicalRuntime_0049f9bb:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0049f9bf:
    FCOMP dword ptr [ECX + EDX*0x1 + 0x4]
physicalRuntime_0049f9c3:
    FNSTSW AX
physicalRuntime_0049f9c5:
    SAHF
physicalRuntime_0049f9c6:
    JNC physicalRuntime_0049f9ff
physicalRuntime_0049f9c8:
    TEST EDI,EDI
physicalRuntime_0049f9ca:
    JLE physicalRuntime_0049fb1e
physicalRuntime_0049f9d0:
    DEC EDI
physicalRuntime_0049f9d1:
    LEA EAX,[EDI + EDI*0x1]
physicalRuntime_0049f9d4:
    ADD EAX,EAX
physicalRuntime_0049f9d6:
    MOV dword ptr [ESI + 0x4f8],EDI
physicalRuntime_0049f9dc:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0049f9df:
    ADD EDX,EAX
physicalRuntime_0049f9e1:
    MOV EBP,dword ptr [ESI + 0x4f0]
physicalRuntime_0049f9e7:
    MOV EAX,dword ptr [ESI + 0x4fc]
physicalRuntime_0049f9ed:
    FLD dword ptr [EDX + EBP*0x1]
physicalRuntime_0049f9f0:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0049f9f4:
    MOV dword ptr [ESI + 0x500],EAX
physicalRuntime_0049f9fa:
    JMP physicalRuntime_0049fb1e
physicalRuntime_0049f9ff:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0049fa03:
    FCOMP dword ptr [ECX + EDX*0x1 + 0x8]
physicalRuntime_0049fa07:
    FNSTSW AX
physicalRuntime_0049fa09:
    SAHF
physicalRuntime_0049fa0a:
    JBE physicalRuntime_0049fb1e
physicalRuntime_0049fa10:
    FLD dword ptr [ESI + 0x2a4]
physicalRuntime_0049fa16:
    MOV dword ptr [ESP + 0x10],EBP
physicalRuntime_0049fa1a:
    FILD dword ptr [ESP + 0x10]
physicalRuntime_0049fa1e:
    FCOMP ST(1)
physicalRuntime_0049fa20:
    FNSTSW AX
physicalRuntime_0049fa22:
    SAHF
physicalRuntime_0049fa23:
    JC physicalRuntime_0049fced
physicalRuntime_0049fa29:
    MOV dword ptr [ESP + 0x18],EDI
physicalRuntime_0049fa2d:
    FILD dword ptr [ESP + 0x18]
physicalRuntime_0049fa31:
    FXCH ST(1)
physicalRuntime_0049fa33:
    FADD dword ptr [physicalRuntimeConstant008faf80]
physicalRuntime_0049fa39:
    FCOMPP
physicalRuntime_0049fa3b:
    FNSTSW AX
physicalRuntime_0049fa3d:
    SAHF
physicalRuntime_0049fa3e:
    JBE physicalRuntime_0049fb1e
physicalRuntime_0049fa44:
    INC EDI
physicalRuntime_0049fa45:
    FCOM dword ptr [ESP + 0x20]
physicalRuntime_0049fa49:
    FNSTSW AX
physicalRuntime_0049fa4b:
    SAHF
physicalRuntime_0049fa4c:
    JNC physicalRuntime_0049fa5c
physicalRuntime_0049fa4e:
    XOR EDI,EDI
physicalRuntime_0049fa50:
    MOV dword ptr [ESI + 0x4f8],0x0
physicalRuntime_0049fa5a:
    JMP physicalRuntime_0049fa62
physicalRuntime_0049fa5c:
    MOV dword ptr [ESI + 0x4f8],EDI
physicalRuntime_0049fa62:
    LEA EAX,[EDI + EDI*0x1]
physicalRuntime_0049fa65:
    ADD EAX,EAX
physicalRuntime_0049fa67:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0049fa6a:
    ADD EDX,EAX
physicalRuntime_0049fa6c:
    MOV EBP,dword ptr [ESI + 0x4f0]
physicalRuntime_0049fa72:
    MOV EAX,dword ptr [ESI + 0x4fc]
physicalRuntime_0049fa78:
    FLD dword ptr [EDX + EBP*0x1]
physicalRuntime_0049fa7b:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0049fa7f:
    MOV dword ptr [ESI + 0x500],EAX
physicalRuntime_0049fa85:
    JMP physicalRuntime_0049fb1e
physicalRuntime_0049fa8a:
    FLD dword ptr [ESI + 0x510]
physicalRuntime_0049fa90:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0049fa94:
    FCOMP ST(1)
physicalRuntime_0049fa96:
    FNSTSW AX
physicalRuntime_0049fa98:
    SAHF
physicalRuntime_0049fa99:
    JNC physicalRuntime_0049fab6
physicalRuntime_0049fa9b:
    FMUL dword ptr [physicalRuntimeConstant008faf7c]
physicalRuntime_0049faa1:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0049faa5:
    FCOM ST(1)
physicalRuntime_0049faa7:
    FNSTSW AX
physicalRuntime_0049faa9:
    SAHF
physicalRuntime_0049faaa:
    FXCH ST(1)
physicalRuntime_0049faac:
    JNC physicalRuntime_0049fab0
physicalRuntime_0049faae:
    FST ST(1)
physicalRuntime_0049fab0:
    FXCH ST(1)
physicalRuntime_0049fab2:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_0049fab6:
    FSTP ST(0)
physicalRuntime_0049fab8:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0049fabc:
    FDIVR dword ptr [ESI + 0x538]
physicalRuntime_0049fac2:
    FADD dword ptr [physicalRuntimeConstant008faf80]
physicalRuntime_0049fac8:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0049facc:
    FMUL ST(1), ST(0)
physicalRuntime_0049face:
    FXCH ST(1)
physicalRuntime_0049fad0:
    FMUL dword ptr [ESI + 0x534]
physicalRuntime_0049fad6:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a764]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_0049fadc:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a768]
    FILD dword ptr [EDX]
    POP EDX
physicalRuntime_0049fae2:
    FDIVP ST(1), ST(0)
physicalRuntime_0049fae4:
    FADDP ST(1), ST(0)
physicalRuntime_0049fae6:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_0049faea:
    FLD dword ptr [ESI + 0x52c]
physicalRuntime_0049faf0:
    FST dword ptr [ESP + 0x24]
physicalRuntime_0049faf4:
    FCOMPP
physicalRuntime_0049faf6:
    FNSTSW AX
physicalRuntime_0049faf8:
    SAHF
physicalRuntime_0049faf9:
    FLD dword ptr [physicalRuntimeConstant008faf78]
physicalRuntime_0049faff:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0049fb03:
    JA physicalRuntime_0049fb1e
physicalRuntime_0049fb05:
    FLD dword ptr [ESI + 0x530]
physicalRuntime_0049fb0b:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0049fb0f:
    FCOM ST(1)
physicalRuntime_0049fb11:
    FNSTSW AX
physicalRuntime_0049fb13:
    SAHF
physicalRuntime_0049fb14:
    JA physicalRuntime_0049fb18
physicalRuntime_0049fb16:
    FST ST(1)
physicalRuntime_0049fb18:
    FSTP ST(0)
physicalRuntime_0049fb1a:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0049fb1e:
    FCOMP dword ptr [ESP + 0x20]
physicalRuntime_0049fb22:
    FNSTSW AX
physicalRuntime_0049fb24:
    SAHF
physicalRuntime_0049fb25:
    JNC physicalRuntime_0049fb39
physicalRuntime_0049fb27:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0049fb2b:
    FCHS
physicalRuntime_0049fb2d:
    FST dword ptr [ESP + 0x24]
physicalRuntime_0049fb31:
    FSTP dword ptr [ESI + 0x528]
physicalRuntime_0049fb37:
    JMP physicalRuntime_0049fb43
physicalRuntime_0049fb39:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0049fb3d:
    FSTP dword ptr [ESI + 0x528]
physicalRuntime_0049fb43:
    CMP EDI,EBX
physicalRuntime_0049fb45:
    JZ physicalRuntime_0049fb6b
physicalRuntime_0049fb47:
    MOV EAX,0x0
physicalRuntime_0049fb4c:
    MOV ECX,ESI
physicalRuntime_0049fb4e:
    SETG AL
physicalRuntime_0049fb51:
    PUSH EAX
physicalRuntime_0049fb52:
    CALL Native0049fe78
physicalRuntime_0049fb57:
    FLD dword ptr [ESI + 0x528]
physicalRuntime_0049fb5d:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0049fb61:
    FLD dword ptr [physicalRuntimeConstant008faf78]
physicalRuntime_0049fb67:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0049fb6b:
    PUSH dword ptr [ESI + 0x4ac]
physicalRuntime_0049fb71:
    MOV ECX,ESI
physicalRuntime_0049fb73:
    CALL physicalRuntimeDependency004a7784
physicalRuntime_0049fb78:
    FMUL dword ptr [ESP + 0x24]
physicalRuntime_0049fb7c:
    FCOM dword ptr [ESP + 0x20]
physicalRuntime_0049fb80:
    FNSTSW AX
physicalRuntime_0049fb82:
    SAHF
physicalRuntime_0049fb83:
    JC physicalRuntime_0049fc07
physicalRuntime_0049fb89:
    FLD dword ptr [ESI + 0x514]
physicalRuntime_0049fb8f:
    FCOM ST(1)
physicalRuntime_0049fb91:
    FNSTSW AX
physicalRuntime_0049fb93:
    SAHF
physicalRuntime_0049fb94:
    JC physicalRuntime_0049fba2
physicalRuntime_0049fb96:
    FSTP ST(0)
physicalRuntime_0049fb98:
    FSTP ST(0)
physicalRuntime_0049fb9a:
    ADD ESP,0x30
physicalRuntime_0049fb9d:
    POP EBX
physicalRuntime_0049fb9e:
    POP EBP
physicalRuntime_0049fb9f:
    POP ESI
physicalRuntime_0049fba0:
    POP EDI
physicalRuntime_0049fba1:
    RET
physicalRuntime_0049fba2:
    FSUBRP ST(1), ST(0)
physicalRuntime_0049fba4:
    XOR EBX,EBX
physicalRuntime_0049fba6:
    MOV EDX,dword ptr [ESI + 0x4b8]
physicalRuntime_0049fbac:
    FDIV dword ptr [ESP + 0x24]
physicalRuntime_0049fbb0:
    TEST EDX,EDX
physicalRuntime_0049fbb2:
    JLE physicalRuntime_0049fd5a
physicalRuntime_0049fbb8:
    LEA EBP,[EBX + EBX*0x4]
physicalRuntime_0049fbbb:
    ADD EBP,EBP
physicalRuntime_0049fbbd:
    ADD EBP,EBP
physicalRuntime_0049fbbf:
    LEA EAX,[EBP + EBP*0x1]
physicalRuntime_0049fbc3:
    ADD EAX,EAX
physicalRuntime_0049fbc5:
    ADD EAX,EAX
physicalRuntime_0049fbc7:
    ADD EAX,EAX
physicalRuntime_0049fbc9:
    SUB EAX,EBP
physicalRuntime_0049fbcb:
    MOV EDI,dword ptr [ESI + 0x4bc]
physicalRuntime_0049fbd1:
    MOVZX EBP,byte ptr [EAX + EDI*0x1 + 0x115]
physicalRuntime_0049fbd9:
    TEST EBP,EBP
physicalRuntime_0049fbdb:
    JZ physicalRuntime_0049fbf3
physicalRuntime_0049fbdd:
    FLD dword ptr [EAX + EDI*0x1 + 0xd4]
physicalRuntime_0049fbe4:
    FADD st(0), ST(1)
physicalRuntime_0049fbe6:
    FSTP dword ptr [EAX + EDI*0x1 + 0xd4]
physicalRuntime_0049fbed:
    MOV EDX,dword ptr [ESI + 0x4b8]
physicalRuntime_0049fbf3:
    ADD EAX,0x12c
physicalRuntime_0049fbf8:
    INC EBX
physicalRuntime_0049fbf9:
    CMP EBX,EDX
physicalRuntime_0049fbfb:
    JL physicalRuntime_0049fbcb
physicalRuntime_0049fbfd:
    FSTP ST(0)
physicalRuntime_0049fbff:
    ADD ESP,0x30
physicalRuntime_0049fc02:
    POP EBX
physicalRuntime_0049fc03:
    POP EBP
physicalRuntime_0049fc04:
    POP ESI
physicalRuntime_0049fc05:
    POP EDI
physicalRuntime_0049fc06:
    RET
physicalRuntime_0049fc07:
    FCHS
physicalRuntime_0049fc09:
    XOR EBX,EBX
physicalRuntime_0049fc0b:
    MOV EDX,dword ptr [ESI + 0x4b8]
physicalRuntime_0049fc11:
    FDIV dword ptr [ESP + 0x24]
physicalRuntime_0049fc15:
    TEST EDX,EDX
physicalRuntime_0049fc17:
    JLE physicalRuntime_0049fd64
physicalRuntime_0049fc1d:
    LEA EBP,[EBX + EBX*0x4]
physicalRuntime_0049fc20:
    ADD EBP,EBP
physicalRuntime_0049fc22:
    ADD EBP,EBP
physicalRuntime_0049fc24:
    LEA EAX,[EBP + EBP*0x1]
physicalRuntime_0049fc28:
    ADD EAX,EAX
physicalRuntime_0049fc2a:
    ADD EAX,EAX
physicalRuntime_0049fc2c:
    ADD EAX,EAX
physicalRuntime_0049fc2e:
    SUB EAX,EBP
physicalRuntime_0049fc30:
    MOV EDI,dword ptr [ESI + 0x4bc]
physicalRuntime_0049fc36:
    MOVZX EBP,byte ptr [EAX + EDI*0x1 + 0x115]
physicalRuntime_0049fc3e:
    TEST EBP,EBP
physicalRuntime_0049fc40:
    JZ physicalRuntime_0049fc58
physicalRuntime_0049fc42:
    FLD dword ptr [EAX + EDI*0x1 + 0xd4]
physicalRuntime_0049fc49:
    FADD st(0), ST(1)
physicalRuntime_0049fc4b:
    FSTP dword ptr [EAX + EDI*0x1 + 0xd4]
physicalRuntime_0049fc52:
    MOV EDX,dword ptr [ESI + 0x4b8]
physicalRuntime_0049fc58:
    ADD EAX,0x12c
physicalRuntime_0049fc5d:
    INC EBX
physicalRuntime_0049fc5e:
    CMP EBX,EDX
physicalRuntime_0049fc60:
    JL physicalRuntime_0049fc30
physicalRuntime_0049fc62:
    FSTP ST(0)
physicalRuntime_0049fc64:
    ADD ESP,0x30
physicalRuntime_0049fc67:
    POP EBX
physicalRuntime_0049fc68:
    POP EBP
physicalRuntime_0049fc69:
    POP ESI
physicalRuntime_0049fc6a:
    POP EDI
physicalRuntime_0049fc6b:
    RET
physicalRuntime_0049fc6c:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0049fc70:
    FSUBR st(0), ST(1)
physicalRuntime_0049fc72:
    XOR EAX,EAX
physicalRuntime_0049fc74:
    FDIV dword ptr [ESP + 0x24]
physicalRuntime_0049fc78:
    TEST EBX,EBX
physicalRuntime_0049fc7a:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_0049fc7e:
    JLE physicalRuntime_0049fce4
physicalRuntime_0049fc80:
    FSTP ST(0)
physicalRuntime_0049fc82:
    LEA EBP,[EAX + EAX*0x4]
physicalRuntime_0049fc85:
    ADD EBP,EBP
physicalRuntime_0049fc87:
    ADD EBP,EBP
physicalRuntime_0049fc89:
    LEA EDX,[EBP + EBP*0x1]
physicalRuntime_0049fc8d:
    ADD EDX,EDX
physicalRuntime_0049fc8f:
    ADD EDX,EDX
physicalRuntime_0049fc91:
    ADD EDX,EDX
physicalRuntime_0049fc93:
    SUB EDX,EBP
physicalRuntime_0049fc95:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0049fc99:
    MOV EDI,dword ptr [ESI + 0x4bc]
physicalRuntime_0049fc9f:
    MOVZX EBP,byte ptr [EDX + EDI*0x1 + 0x115]
physicalRuntime_0049fca7:
    TEST EBP,EBP
physicalRuntime_0049fca9:
    JZ physicalRuntime_0049fcc1
physicalRuntime_0049fcab:
    FLD dword ptr [EDX + EDI*0x1 + 0xd4]
physicalRuntime_0049fcb2:
    FADD st(0), ST(1)
physicalRuntime_0049fcb4:
    FSTP dword ptr [EDX + EDI*0x1 + 0xd4]
physicalRuntime_0049fcbb:
    MOV EBX,dword ptr [ESI + 0x4b8]
physicalRuntime_0049fcc1:
    ADD EDX,0x12c
physicalRuntime_0049fcc7:
    INC EAX
physicalRuntime_0049fcc8:
    CMP EAX,EBX
physicalRuntime_0049fcca:
    JL physicalRuntime_0049fc99
physicalRuntime_0049fccc:
    FSTP ST(0)
physicalRuntime_0049fcce:
    MOV EBP,dword ptr [ESI + 0x4ac]
physicalRuntime_0049fcd4:
    FLD dword ptr [ESI + 0x528]
physicalRuntime_0049fcda:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0049fcde:
    FLD dword ptr [ESI + 0x514]
physicalRuntime_0049fce4:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_0049fce8:
    JMP physicalRuntime_0049f85d
physicalRuntime_0049fced:
    FSTP ST(1)
physicalRuntime_0049fcef:
    FSTP ST(0)
physicalRuntime_0049fcf1:
    MOV ECX,offset physicalRuntimeText009c9ae4
physicalRuntime_0049fcf6:
    MOV EDX,0x65a
physicalRuntime_0049fcfb:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0049fd00:
    MOV EAX,dword ptr [ESI + 0x4ec]
physicalRuntime_0049fd06:
    MOV dword ptr [ESP],offset physicalRuntimeText009c9ba4
physicalRuntime_0049fd0d:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_0049fd11:
    FLD dword ptr [ESI + 0x2a4]
physicalRuntime_0049fd17:
    FSTP qword ptr [ESP + 0x8]
physicalRuntime_0049fd1b:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0049fd20:
    FLD dword ptr [ESI + 0x528]
physicalRuntime_0049fd26:
    MOV EDI,dword ptr [ESI + 0x4f8]
physicalRuntime_0049fd2c:
    FLD dword ptr [physicalRuntimeConstant008faf78]
physicalRuntime_0049fd32:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0049fd36:
    FLD dword ptr [ESI + 0x2a4]
physicalRuntime_0049fd3c:
    JMP physicalRuntime_0049fa29
physicalRuntime_0049fd41:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a764]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_0049fd47:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0049fd4b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a768]
    FILD dword ptr [EDX]
    POP EDX
physicalRuntime_0049fd51:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0049fd55:
    JMP physicalRuntime_0049f7a1
physicalRuntime_0049fd5a:
    FSTP ST(0)
physicalRuntime_0049fd5c:
    ADD ESP,0x30
physicalRuntime_0049fd5f:
    POP EBX
physicalRuntime_0049fd60:
    POP EBP
physicalRuntime_0049fd61:
    POP ESI
physicalRuntime_0049fd62:
    POP EDI
physicalRuntime_0049fd63:
    RET
physicalRuntime_0049fd64:
    FSTP ST(0)
physicalRuntime_0049fd66:
    ADD ESP,0x30
physicalRuntime_0049fd69:
    POP EBX
physicalRuntime_0049fd6a:
    POP EBP
physicalRuntime_0049fd6b:
    POP ESI
physicalRuntime_0049fd6c:
    POP EDI
physicalRuntime_0049fd6d:
    RET
