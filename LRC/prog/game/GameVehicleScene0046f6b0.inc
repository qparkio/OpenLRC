// Complete source0046f6b0 from output/garage_scene_segment_and_flare_dependencies; garage_scene_source.py.
// Compiled calls/required mutable owners replace all absolute EXE dependencies.
    scene_0046f6b0:
        PUSH EBP
    scene_0046f6b1:
        MOV EBP,ESP
    scene_0046f6b3:
        SUB ESP,0x30
    scene_0046f6b6:
        MOVZX EAX,byte ptr [EBP + 0x8]
    scene_0046f6ba:
        MOV byte ptr [ECX + 0x74],0x1
    scene_0046f6be:
        TEST EAX,EAX
    scene_0046f6c0:
        JZ scene_0046f860
    scene_0046f6c6:
        MOV EAX,dword ptr [ECX + 0x70]
    scene_0046f6c9:
        FLD dword ptr [EAX + 0x1c]
    scene_0046f6cc:
        FLD dword ptr [ECX + 0x10]
    scene_0046f6cf:
        FLD ST(1)
    scene_0046f6d1:
        FMUL st(0), ST(1)
    scene_0046f6d3:
        FLD dword ptr [EAX + 0x28]
    scene_0046f6d6:
        FLD ST(0)
    scene_0046f6d8:
        FLD dword ptr [ECX + 0x14]
    scene_0046f6db:
        FMUL ST(1), ST(0)
    scene_0046f6dd:
        FXCH ST(1)
    scene_0046f6df:
        FADDP ST(3), ST(0)
    scene_0046f6e1:
        FLD dword ptr [EAX + 0x34]
    scene_0046f6e4:
        FLD ST(0)
    scene_0046f6e6:
        FLD ST(1)
    scene_0046f6e8:
        FXCH ST(1)
    scene_0046f6ea:
        FMUL dword ptr [ECX + 0x18]
    scene_0046f6ed:
        FADDP ST(5), ST(0)
    scene_0046f6ef:
        FLD ST(3)
    scene_0046f6f1:
        FXCH ST(5)
    scene_0046f6f3:
        FSTP dword ptr [EBP - 0x30]
    scene_0046f6f6:
        FLD ST(6)
    scene_0046f6f8:
        MOV EDX,dword ptr [EBP - 0x30]
    scene_0046f6fb:
        FMUL dword ptr [ECX + 0x1c]
    scene_0046f6fe:
        FXCH ST(5)
    scene_0046f700:
        FMUL dword ptr [ECX + 0x20]
    scene_0046f703:
        FADDP ST(5), ST(0)
    scene_0046f705:
        FLD ST(1)
    scene_0046f707:
        FMUL dword ptr [ECX + 0x24]
    scene_0046f70a:
        FADDP ST(5), ST(0)
    scene_0046f70c:
        FLD ST(6)
    scene_0046f70e:
        FXCH ST(5)
    scene_0046f710:
        FSTP dword ptr [EBP - 0x24]
    scene_0046f713:
        FLD ST(3)
    scene_0046f715:
        FXCH ST(5)
    scene_0046f717:
        FMUL dword ptr [ECX + 0x28]
    scene_0046f71a:
        FXCH ST(5)
    scene_0046f71c:
        FMUL dword ptr [ECX + 0x2c]
    scene_0046f71f:
        FADDP ST(5), ST(0)
    scene_0046f721:
        FLD dword ptr [ECX + 0x30]
    scene_0046f724:
        FMUL ST(1), ST(0)
    scene_0046f726:
        FXCH ST(1)
    scene_0046f728:
        FADDP ST(5), ST(0)
    scene_0046f72a:
        FXCH ST(4)
    scene_0046f72c:
        FSTP dword ptr [EBP - 0x18]
    scene_0046f72f:
        FLD dword ptr [ECX + 0x34]
    scene_0046f732:
        FMUL ST(6), ST(0)
    scene_0046f734:
        FXCH ST(6)
    scene_0046f736:
        FADD dword ptr [EAX + 0x40]
    scene_0046f739:
        FXCH ST(3)
    scene_0046f73b:
        FMUL dword ptr [ECX + 0x38]
    scene_0046f73e:
        FADDP ST(3), ST(0)
    scene_0046f740:
        FMUL dword ptr [ECX + 0x3c]
    scene_0046f743:
        FADDP ST(2), ST(0)
    scene_0046f745:
        FXCH ST(1)
    scene_0046f747:
        FSTP dword ptr [EBP - 0xc]
    scene_0046f74a:
        FLD dword ptr [EAX + 0x20]
    scene_0046f74d:
        FLD ST(0)
    scene_0046f74f:
        FMULP ST(4), ST(0)
    scene_0046f751:
        FLD dword ptr [EAX + 0x2c]
    scene_0046f754:
        FLD ST(0)
    scene_0046f756:
        FMULP ST(3), ST(0)
    scene_0046f758:
        FXCH ST(2)
    scene_0046f75a:
        FADDP ST(4), ST(0)
    scene_0046f75c:
        FLD ST(1)
    scene_0046f75e:
        FLD dword ptr [EAX + 0x38]
    scene_0046f761:
        FLD ST(0)
    scene_0046f763:
        FMUL dword ptr [ECX + 0x18]
    scene_0046f766:
        FADDP ST(6), ST(0)
    scene_0046f768:
        FLD ST(3)
    scene_0046f76a:
        FXCH ST(6)
    scene_0046f76c:
        FSTP dword ptr [EBP - 0x2c]
    scene_0046f76f:
        FLD ST(2)
    scene_0046f771:
        FMUL dword ptr [ECX + 0x1c]
    scene_0046f774:
        FXCH ST(6)
    scene_0046f776:
        FMUL dword ptr [ECX + 0x20]
    scene_0046f779:
        FADDP ST(6), ST(0)
    scene_0046f77b:
        FLD ST(0)
    scene_0046f77d:
        FMUL dword ptr [ECX + 0x24]
    scene_0046f780:
        FADDP ST(6), ST(0)
    scene_0046f782:
        FLD ST(2)
    scene_0046f784:
        FXCH ST(6)
    scene_0046f786:
        FSTP dword ptr [EBP - 0x20]
    scene_0046f789:
        FXCH ST(2)
    scene_0046f78b:
        FMUL st(0), ST(6)
    scene_0046f78d:
        FXCH ST(5)
    scene_0046f78f:
        FMUL dword ptr [ECX + 0x28]
    scene_0046f792:
        FLD dword ptr [ECX + 0x2c]
    scene_0046f795:
        FMUL ST(2), ST(0)
    scene_0046f797:
        FXCH ST(2)
    scene_0046f799:
        FADDP ST(1), ST(0)
    scene_0046f79b:
        FLD ST(2)
    scene_0046f79d:
        FMUL st(0), ST(5)
    scene_0046f79f:
        FADDP ST(1), ST(0)
    scene_0046f7a1:
        FSTP dword ptr [EBP - 0x14]
    scene_0046f7a4:
        FXCH ST(4)
    scene_0046f7a6:
        FADD dword ptr [EAX + 0x44]
    scene_0046f7a9:
        FXCH ST(2)
    scene_0046f7ab:
        FMUL dword ptr [ECX + 0x38]
    scene_0046f7ae:
        FADDP ST(2), ST(0)
    scene_0046f7b0:
        FMUL dword ptr [ECX + 0x3c]
    scene_0046f7b3:
        FADDP ST(1), ST(0)
    scene_0046f7b5:
        FSTP dword ptr [EBP - 0x8]
    scene_0046f7b8:
        FLD dword ptr [EAX + 0x24]
    scene_0046f7bb:
        FLD dword ptr [EAX + 0x30]
    scene_0046f7be:
        FMUL ST(3), ST(0)
    scene_0046f7c0:
        FLD dword ptr [ECX + 0x10]
    scene_0046f7c3:
        FMUL st(0), ST(2)
    scene_0046f7c5:
        FLD dword ptr [ECX + 0x14]
    scene_0046f7c8:
        FMUL st(0), ST(2)
    scene_0046f7ca:
        FADDP ST(1), ST(0)
    scene_0046f7cc:
        FLD dword ptr [EAX + 0x3c]
    scene_0046f7cf:
        FMUL ST(4), ST(0)
    scene_0046f7d1:
        FLD dword ptr [ECX + 0x18]
    scene_0046f7d4:
        FMUL st(0), ST(1)
    scene_0046f7d6:
        FADDP ST(2), ST(0)
    scene_0046f7d8:
        FXCH ST(1)
    scene_0046f7da:
        FSTP dword ptr [EBP - 0x28]
    scene_0046f7dd:
        FLD dword ptr [ECX + 0x1c]
    scene_0046f7e0:
        FMUL st(0), ST(3)
    scene_0046f7e2:
        FLD dword ptr [ECX + 0x20]
    scene_0046f7e5:
        FMUL st(0), ST(3)
    scene_0046f7e7:
        FADDP ST(1), ST(0)
    scene_0046f7e9:
        FLD dword ptr [ECX + 0x24]
    scene_0046f7ec:
        FMUL st(0), ST(2)
    scene_0046f7ee:
        FADDP ST(1), ST(0)
    scene_0046f7f0:
        FSTP dword ptr [EBP - 0x1c]
    scene_0046f7f3:
        FLD dword ptr [ECX + 0x28]
    scene_0046f7f6:
        FMUL st(0), ST(3)
    scene_0046f7f8:
        FADDP ST(5), ST(0)
    scene_0046f7fa:
        FXCH ST(3)
    scene_0046f7fc:
        FADDP ST(4), ST(0)
    scene_0046f7fe:
        FXCH ST(3)
    scene_0046f800:
        FSTP dword ptr [EBP - 0x10]
    scene_0046f803:
        FMULP ST(3), ST(0)
    scene_0046f805:
        FXCH ST(2)
    scene_0046f807:
        FADD dword ptr [EAX + 0x48]
    scene_0046f80a:
        MOV EAX,dword ptr [EBP - 0x2c]
    scene_0046f80d:
        FXCH ST(1)
    scene_0046f80f:
        FMUL dword ptr [ECX + 0x38]
    scene_0046f812:
        FADDP ST(1), ST(0)
    scene_0046f814:
        FXCH ST(1)
    scene_0046f816:
        FMUL dword ptr [ECX + 0x3c]
    scene_0046f819:
        FADDP ST(1), ST(0)
    scene_0046f81b:
        FSTP dword ptr [EBP - 0x4]
    scene_0046f81e:
        MOV dword ptr [ECX + 0x40],EDX
    scene_0046f821:
        MOV dword ptr [ECX + 0x44],EAX
    scene_0046f824:
        MOV EAX,dword ptr [EBP - 0x28]
    scene_0046f827:
        MOV dword ptr [ECX + 0x48],EAX
    scene_0046f82a:
        MOV EAX,dword ptr [EBP - 0x24]
    scene_0046f82d:
        MOV dword ptr [ECX + 0x4c],EAX
    scene_0046f830:
        MOV EAX,dword ptr [EBP - 0x20]
    scene_0046f833:
        MOV dword ptr [ECX + 0x50],EAX
    scene_0046f836:
        MOV EAX,dword ptr [EBP - 0x1c]
    scene_0046f839:
        MOV dword ptr [ECX + 0x54],EAX
    scene_0046f83c:
        MOV EAX,dword ptr [EBP - 0x18]
    scene_0046f83f:
        MOV dword ptr [ECX + 0x58],EAX
    scene_0046f842:
        MOV EAX,dword ptr [EBP - 0x14]
    scene_0046f845:
        MOV dword ptr [ECX + 0x5c],EAX
    scene_0046f848:
        MOV EAX,dword ptr [EBP - 0x10]
    scene_0046f84b:
        MOV dword ptr [ECX + 0x60],EAX
    scene_0046f84e:
        MOV EAX,dword ptr [EBP - 0xc]
    scene_0046f851:
        MOV dword ptr [ECX + 0x64],EAX
    scene_0046f854:
        MOV EAX,dword ptr [EBP - 0x8]
    scene_0046f857:
        MOV dword ptr [ECX + 0x68],EAX
    scene_0046f85a:
        MOV EAX,dword ptr [EBP - 0x4]
    scene_0046f85d:
        MOV dword ptr [ECX + 0x6c],EAX
    scene_0046f860:
        MOV ESP,EBP
    scene_0046f862:
        POP EBP
    scene_0046f863:
        RET 0x4
