// Complete native007da64c from output/garage_physics_trace_dependencies.
// Local compiled source; no original executable addresses or callbacks.
    native_007da64c:
        PUSH EDI
    native_007da64d:
        PUSH ESI
    native_007da64e:
        PUSH EBP
    native_007da64f:
        PUSH EBX
    native_007da650:
        SUB ESP,0x5c
    native_007da653:
        XOR EAX,EAX
    native_007da655:
        XOR EBP,EBP
    native_007da657:
        MOV dword ptr [ESP + 0x50],EAX
    native_007da65b:
        MOV dword ptr [ESP + 0x58],EDX
    native_007da65f:
        MOV EDI,0x7f7fffff
    native_007da664:
        MOV EBX,0xff7fffff
    native_007da669:
        MOV EAX,0x55555556
    native_007da66e:
        MOV dword ptr [ESP + 0x38],EDI
    native_007da672:
        MOV dword ptr [ESP + 0x3c],EDI
    native_007da676:
        MOV dword ptr [ESP + 0x4],0x7f7fffff
    native_007da67e:
        LEA EDI,[EBP + 0x1]
    native_007da681:
        MOV dword ptr [ESP + 0x8],0x7f7fffff
    native_007da689:
        MOV dword ptr [ESP + 0x30],EBX
    native_007da68d:
        IMUL EDI
    native_007da68f:
        MOV EAX,EDI
    native_007da691:
        MOV dword ptr [ESP + 0x34],EBX
    native_007da695:
        SAR EAX,0x1f
    native_007da698:
        SUB EDX,EAX
    native_007da69a:
        MOV dword ptr [ESP + 0xc],0xff7fffff
    native_007da6a2:
        LEA ESI,[EDX + EDX*0x1]
    native_007da6a5:
        ADD ESI,EDX
    native_007da6a7:
        MOV dword ptr [ESP + 0x10],0xff7fffff
    native_007da6af:
        NEG ESI
    native_007da6b1:
        ADD ESI,EDI
    native_007da6b3:
        LEA EBX,[EBP + 0x2]
    native_007da6b6:
        MOV EAX,0x55555556
    native_007da6bb:
        ADD EBP,EBP
    native_007da6bd:
        IMUL EBX
    native_007da6bf:
        MOV EAX,EBX
    native_007da6c1:
        SAR EAX,0x1f
    native_007da6c4:
        SUB EDX,EAX
    native_007da6c6:
        LEA EAX,[EDX + EDX*0x1]
    native_007da6c9:
        ADD EAX,EDX
    native_007da6cb:
        SUB EBX,EAX
    native_007da6cd:
        MOV EAX,dword ptr [ECX + ESI*0x4]
    native_007da6d0:
        MOV EDX,dword ptr [ECX + EBX*0x4]
    native_007da6d3:
        MOV dword ptr [ESP + 0x28],EAX
    native_007da6d7:
        MOV dword ptr [ESP + 0x2c],EDX
    native_007da6db:
        MOV dword ptr [ESP + 0x4],EAX
    native_007da6df:
        MOV dword ptr [ESP + 0x8],EDX
    native_007da6e3:
        MOV EAX,dword ptr [ECX + ESI*0x4 + 0xc]
    native_007da6e7:
        MOV EDX,dword ptr [ECX + EBX*0x4 + 0xc]
    native_007da6eb:
        MOV dword ptr [ESP + 0x20],EAX
    native_007da6ef:
        MOV dword ptr [ESP + 0x24],EDX
    native_007da6f3:
        MOV dword ptr [ESP + 0xc],EAX
    native_007da6f7:
        LEA EAX,[EBP + EBP*0x1]
    native_007da6fb:
        ADD EAX,ECX
    native_007da6fd:
        MOV dword ptr [ESP + 0x10],EDX
    native_007da701:
        LEA EDX,[EAX + 0x18]
    native_007da704:
        MOV dword ptr [ESP + 0x54],EDX
    native_007da708:
        MOV dword ptr [ESP + 0x48],EBX
    native_007da70c:
        MOV dword ptr [ESP + 0x4c],ESI
    native_007da710:
        MOV ESI,EBP
    native_007da712:
        MOV EBP,EAX
    native_007da714:
        MOV dword ptr [ESP + 0x44],EDI
    native_007da718:
        MOV EDI,dword ptr [ESP + 0x70]
    native_007da71c:
        MOV dword ptr [ESP + 0x40],ECX
    native_007da720:
        FLD dword ptr [EDI + ESI*0x2]
    native_007da723:
        FLD ST(0)
    native_007da725:
        FLD dword ptr [EBP]
    native_007da728:
        FSUB ST(1), ST(0)
    native_007da72a:
        FXCH ST(1)
    native_007da72c:
        FABS
    native_007da72e:
        FCOMP dword ptr [groundFloat00925d88]
    native_007da734:
        FNSTSW AX
    native_007da736:
        SAHF
    native_007da737:
        JBE native_007da76a
    native_007da739:
        FSTP ST(1)
    native_007da73b:
        MOV EDX,dword ptr [ESP + 0x58]
    native_007da73f:
        FLD dword ptr [EDX + ESI*0x2]
    native_007da742:
        FSUBRP ST(1), ST(0)
    native_007da744:
        FSTP dword ptr [ESP]
    native_007da747:
        CALL groundSignBit
    native_007da74c:
        MOV EBX,EAX
    native_007da74e:
        FLD dword ptr [EDI + ESI*0x2]
    native_007da751:
        FSUB dword ptr [EBP]
    native_007da754:
        FSTP dword ptr [ESP]
    native_007da757:
        CALL groundSignBit
    native_007da75c:
        CMP EBX,EAX
    native_007da75e:
        JZ native_007da83c
    native_007da764:
        FLD dword ptr [EDI + ESI*0x2]
    native_007da767:
        FLD dword ptr [EBP]
    native_007da76a:
        MOV EDX,dword ptr [ESP + 0x58]
    native_007da76e:
        FLD dword ptr [EDX + ESI*0x2]
    native_007da771:
        FSUB ST(1), ST(0)
    native_007da773:
        FSUBP ST(2), ST(0)
    native_007da775:
        FDIVRP ST(1), ST(0)
    native_007da777:
        FCOM dword ptr [groundFloat00925d8c]
    native_007da77d:
        FNSTSW AX
    native_007da77f:
        SAHF
    native_007da780:
        JNC native_007da789
    native_007da782:
        FSTP ST(0)
    native_007da784:
        JMP native_007da83c
    native_007da789:
        MOV ECX,dword ptr [ESP + 0x4c]
    native_007da78d:
        MOV EBX,dword ptr [ESP + 0x48]
    native_007da791:
        FLD dword ptr [EDX]
    native_007da793:
        FLD dword ptr [EDI]
    native_007da795:
        FSUB st(0), ST(1)
    native_007da797:
        FMUL st(0), ST(2)
    native_007da799:
        FADDP ST(1), ST(0)
    native_007da79b:
        FLD dword ptr [EDX + 0x4]
    native_007da79e:
        FLD dword ptr [EDI + 0x4]
    native_007da7a1:
        FSUB st(0), ST(1)
    native_007da7a3:
        FMUL st(0), ST(3)
    native_007da7a5:
        FADDP ST(1), ST(0)
    native_007da7a7:
        FLD dword ptr [EDX + 0x8]
    native_007da7aa:
        FLD dword ptr [EDI + 0x8]
    native_007da7ad:
        FSUB st(0), ST(1)
    native_007da7af:
        FMUL st(0), ST(4)
    native_007da7b1:
        FADDP ST(1), ST(0)
    native_007da7b3:
        FXCH ST(2)
    native_007da7b5:
        FSTP dword ptr [ESP + 0x14]
    native_007da7b9:
        FSTP dword ptr [ESP + 0x18]
    native_007da7bd:
        FSTP dword ptr [ESP + 0x1c]
    native_007da7c1:
        FLD dword ptr [ESP + ECX*0x4 + 0x14]
    native_007da7c5:
        FLD dword ptr [ESP + EBX*0x4 + 0x14]
    native_007da7c9:
        FXCH ST(1)
    native_007da7cb:
        FCOM dword ptr [ESP + 0x4]
    native_007da7cf:
        FNSTSW AX
    native_007da7d1:
        SAHF
    native_007da7d2:
        JC native_007da806
    native_007da7d4:
        FCOMP dword ptr [ESP + 0xc]
    native_007da7d8:
        FNSTSW AX
    native_007da7da:
        SAHF
    native_007da7db:
        JA native_007da800
    native_007da7dd:
        FCOM dword ptr [ESP + 0x8]
    native_007da7e1:
        FNSTSW AX
    native_007da7e3:
        SAHF
    native_007da7e4:
        JC native_007da7fa
    native_007da7e6:
        FCOMP dword ptr [ESP + 0x10]
    native_007da7ea:
        FNSTSW AX
    native_007da7ec:
        SAHF
    native_007da7ed:
        JBE native_007da7f3
    native_007da7ef:
        XOR EDX,EDX
    native_007da7f1:
        JMP native_007da80c
    native_007da7f3:
        MOV EDX,0x1
    native_007da7f8:
        JMP native_007da80c
    native_007da7fa:
        FSTP ST(0)
    native_007da7fc:
        XOR EDX,EDX
    native_007da7fe:
        JMP native_007da80c
    native_007da800:
        FSTP ST(0)
    native_007da802:
        XOR EDX,EDX
    native_007da804:
        JMP native_007da80c
    native_007da806:
        FSTP ST(0)
    native_007da808:
        FSTP ST(0)
    native_007da80a:
        XOR EDX,EDX
    native_007da80c:
        TEST EDX,EDX
    native_007da80e:
        JZ native_007da86c
    native_007da810:
        MOV EDX,dword ptr [ESP + 0x50]
    native_007da814:
        TEST EDX,EDX
    native_007da816:
        JZ native_007da831
    native_007da818:
        MOV EDX,dword ptr [ESP + 0x74]
    native_007da81c:
        MOV ECX,dword ptr [ESP + 0x74]
    native_007da820:
        FLD dword ptr [EDX]
    native_007da822:
        FCOM ST(1)
    native_007da824:
        FNSTSW AX
    native_007da826:
        SAHF
    native_007da827:
        FXCH ST(1)
    native_007da829:
        JC native_007da82d
    native_007da82b:
        FST ST(1)
    native_007da82d:
        FXCH ST(1)
    native_007da82f:
        FSTP dword ptr [ECX]
    native_007da831:
        FSTP ST(0)
    native_007da833:
        MOV EDX,0x1
    native_007da838:
        MOV dword ptr [ESP + 0x50],EDX
    native_007da83c:
        ADD EBP,0xc
    native_007da83f:
        MOV EDX,dword ptr [ESP + 0x54]
    native_007da843:
        CMP EDX,EBP
    native_007da845:
        JA native_007da720
    native_007da84b:
        MOV EDI,dword ptr [ESP + 0x44]
    native_007da84f:
        MOV ECX,dword ptr [ESP + 0x40]
    native_007da853:
        MOV EBP,EDI
    native_007da855:
        CMP EDI,0x3
    native_007da858:
        JL native_007da65f
    native_007da85e:
        MOV EAX,dword ptr [ESP + 0x50]
    native_007da862:
        ADD ESP,0x5c
    native_007da865:
        POP EBX
    native_007da866:
        POP EBP
    native_007da867:
        POP ESI
    native_007da868:
        POP EDI
    native_007da869:
        RET 0x8
    native_007da86c:
        FSTP ST(0)
    native_007da86e:
        JMP native_007da83c
