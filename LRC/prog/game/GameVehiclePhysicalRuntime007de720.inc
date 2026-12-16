//Complete original007de720; recovery\native\output\garage_physical_contacts_car_network_and_visibility\function_007de720.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_007de720:
    PUSH EDI
physicalRuntime_007de721:
    PUSH ESI
physicalRuntime_007de722:
    PUSH EBP
physicalRuntime_007de723:
    PUSH EBX
physicalRuntime_007de724:
    SUB ESP,0xa0
physicalRuntime_007de72a:
    MOV EBX,ECX
physicalRuntime_007de72c:
    MOV EBP,dword ptr [ESP + 0xb4]
physicalRuntime_007de733:
    MOV EAX,dword ptr [EBP]
physicalRuntime_007de736:
    MOVZX EDX,byte ptr [EAX + 0x3]
physicalRuntime_007de73a:
    MOV ESI,dword ptr [EAX]
physicalRuntime_007de73c:
    AND ESI,0xffffff
physicalRuntime_007de742:
    TEST dword ptr [EBX + 0x10],EDX
physicalRuntime_007de745:
    JNZ physicalRuntime_007de7c0
physicalRuntime_007de747:
    TEST dword ptr [EBX + 0xc],EDX
physicalRuntime_007de74a:
    JZ physicalRuntime_007de7c0
physicalRuntime_007de74c:
    TEST DL,0x2
physicalRuntime_007de74f:
    JNZ physicalRuntime_007de786
physicalRuntime_007de751:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007de754:
    MOV EDI,dword ptr [ESP + 0xc8]
physicalRuntime_007de75b:
    MOV EAX,dword ptr [ESP + 0xc8]
physicalRuntime_007de762:
    FMUL dword ptr [EDI]
physicalRuntime_007de764:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_007de767:
    FMUL dword ptr [EAX + 0x4]
physicalRuntime_007de76a:
    FADDP ST(1), ST(0)
physicalRuntime_007de76c:
    MOV EAX,dword ptr [ESP + 0xc8]
physicalRuntime_007de773:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007de776:
    FMUL dword ptr [EAX + 0x8]
physicalRuntime_007de779:
    FADDP ST(1), ST(0)
physicalRuntime_007de77b:
    FCOMP dword ptr [physicalRuntimeConstant00925dd8]
physicalRuntime_007de781:
    FNSTSW AX
physicalRuntime_007de783:
    SAHF
physicalRuntime_007de784:
    JA physicalRuntime_007de7c0
physicalRuntime_007de786:
    TEST DL,0x1
physicalRuntime_007de789:
    JNZ physicalRuntime_007de7cf
physicalRuntime_007de78b:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007de78e:
    MOV EDX,dword ptr [ESP + 0xc8]
physicalRuntime_007de795:
    MOV EDI,dword ptr [ESP + 0xc8]
physicalRuntime_007de79c:
    FMUL dword ptr [EDX]
physicalRuntime_007de79e:
    MOV EAX,dword ptr [ESP + 0xc8]
physicalRuntime_007de7a5:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_007de7a8:
    FMUL dword ptr [EDI + 0x4]
physicalRuntime_007de7ab:
    FADDP ST(1), ST(0)
physicalRuntime_007de7ad:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007de7b0:
    FMUL dword ptr [EAX + 0x8]
physicalRuntime_007de7b3:
    FADDP ST(1), ST(0)
physicalRuntime_007de7b5:
    FCOMP dword ptr [physicalRuntimeConstant00925ddc]
physicalRuntime_007de7bb:
    FNSTSW AX
physicalRuntime_007de7bd:
    SAHF
physicalRuntime_007de7be:
    JNC physicalRuntime_007de7cf
physicalRuntime_007de7c0:
    XOR EAX,EAX
physicalRuntime_007de7c2:
    ADD ESP,0xa0
physicalRuntime_007de7c8:
    POP EBX
physicalRuntime_007de7c9:
    POP EBP
physicalRuntime_007de7ca:
    POP ESI
physicalRuntime_007de7cb:
    POP EDI
physicalRuntime_007de7cc:
    RET 0x18
physicalRuntime_007de7cf:
    FLD dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007de7d5:
    CMP dword ptr [EBP + 0x4],0x0
physicalRuntime_007de7d9:
    JZ physicalRuntime_007df68c
physicalRuntime_007de7df:
    MOV EDX,dword ptr [ESP + 0xb8]
physicalRuntime_007de7e6:
    FLD dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007de7ec:
    FCOMP dword ptr [EDX + 0x48]
physicalRuntime_007de7ef:
    FNSTSW AX
physicalRuntime_007de7f1:
    SAHF
physicalRuntime_007de7f2:
    JZ physicalRuntime_007df516
physicalRuntime_007de7f8:
    MOV EDX,dword ptr [ESP + 0xb8]
physicalRuntime_007de7ff:
    LEA ECX,[EDX + 0x24]
physicalRuntime_007de802:
    LEA EDX,[EDX + 0x30]
physicalRuntime_007de805:
    FLD dword ptr [ECX]
physicalRuntime_007de807:
    FST dword ptr [ESP + 0x38]
physicalRuntime_007de80b:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_007de80e:
    FST dword ptr [ESP + 0x34]
physicalRuntime_007de812:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_007de815:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007de818:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_007de81b:
    FMUL ST(3), ST(0)
physicalRuntime_007de81d:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007de820:
    FMUL ST(5), ST(0)
physicalRuntime_007de822:
    FXCH ST(4)
physicalRuntime_007de824:
    FADDP ST(5), ST(0)
physicalRuntime_007de826:
    FLD ST(2)
physicalRuntime_007de828:
    FMUL st(0), ST(2)
physicalRuntime_007de82a:
    FADDP ST(5), ST(0)
physicalRuntime_007de82c:
    FXCH ST(4)
physicalRuntime_007de82e:
    FADD dword ptr [EBP + 0x4c]
physicalRuntime_007de831:
    FLD dword ptr [EDX]
physicalRuntime_007de833:
    FMUL st(0), ST(4)
physicalRuntime_007de835:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_007de838:
    FMUL st(0), ST(6)
physicalRuntime_007de83a:
    FADDP ST(1), ST(0)
physicalRuntime_007de83c:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_007de83f:
    FMUL st(0), ST(3)
physicalRuntime_007de841:
    FADDP ST(1), ST(0)
physicalRuntime_007de843:
    FADD dword ptr [EBP + 0x4c]
physicalRuntime_007de846:
    FLD ST(1)
physicalRuntime_007de848:
    FABS
physicalRuntime_007de84a:
    FXCH ST(1)
physicalRuntime_007de84c:
    FST dword ptr [ESP + 0x28]
physicalRuntime_007de850:
    FABS
physicalRuntime_007de852:
    FCOMPP
physicalRuntime_007de854:
    FNSTSW AX
physicalRuntime_007de856:
    SAHF
physicalRuntime_007de857:
    JC physicalRuntime_007de861
physicalRuntime_007de859:
    FLD ST(0)
physicalRuntime_007de85b:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_007de85f:
    JMP physicalRuntime_007de867
physicalRuntime_007de861:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_007de865:
    FLD ST(1)
physicalRuntime_007de867:
    FCOMP dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007de86d:
    FNSTSW AX
physicalRuntime_007de86f:
    SAHF
physicalRuntime_007de870:
    JC physicalRuntime_007de88e
physicalRuntime_007de872:
    MOV EBX,dword ptr [ESP + 0xb8]
physicalRuntime_007de879:
    FLD dword ptr [EBX + 0x60]
physicalRuntime_007de87c:
    FST dword ptr [ESP + 0x30]
physicalRuntime_007de880:
    FCOMPP
physicalRuntime_007de882:
    FNSTSW AX
physicalRuntime_007de884:
    SAHF
physicalRuntime_007de885:
    FXCH ST(5)
physicalRuntime_007de887:
    JNC physicalRuntime_007de8ab
physicalRuntime_007de889:
    JMP physicalRuntime_007df293
physicalRuntime_007de88e:
    MOV EBX,dword ptr [ESP + 0xb8]
physicalRuntime_007de895:
    FLD dword ptr [EBX + 0x60]
physicalRuntime_007de898:
    FST dword ptr [ESP + 0x30]
physicalRuntime_007de89c:
    FCHS
physicalRuntime_007de89e:
    FCOMPP
physicalRuntime_007de8a0:
    FNSTSW AX
physicalRuntime_007de8a2:
    SAHF
physicalRuntime_007de8a3:
    FXCH ST(5)
physicalRuntime_007de8a5:
    JA physicalRuntime_007df293
physicalRuntime_007de8ab:
    MOV EAX,dword ptr [EBP + 0x4]
physicalRuntime_007de8ae:
    CMP EAX,0x2
physicalRuntime_007de8b1:
    JGE physicalRuntime_007deb14
physicalRuntime_007de8b7:
    FSTP ST(2)
physicalRuntime_007de8b9:
    FXCH ST(4)
physicalRuntime_007de8bb:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_007de8bf:
    FLD ST(2)
physicalRuntime_007de8c1:
    FXCH ST(1)
physicalRuntime_007de8c3:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_007de8c7:
    FLD ST(3)
physicalRuntime_007de8c9:
    FLD dword ptr [EBP + 0x2c]
physicalRuntime_007de8cc:
    FSUB dword ptr [EBP + 0x20]
physicalRuntime_007de8cf:
    FLD dword ptr [EBP + 0x30]
physicalRuntime_007de8d2:
    FXCH ST(1)
physicalRuntime_007de8d4:
    FMUL ST(6), ST(0)
physicalRuntime_007de8d6:
    FMULP ST(5), ST(0)
physicalRuntime_007de8d8:
    FSUB dword ptr [EBP + 0x24]
physicalRuntime_007de8db:
    FMUL ST(1), ST(0)
physicalRuntime_007de8dd:
    FLD dword ptr [EBP + 0x34]
physicalRuntime_007de8e0:
    FSUB dword ptr [EBP + 0x28]
physicalRuntime_007de8e3:
    FMUL ST(3), ST(0)
physicalRuntime_007de8e5:
    FXCH ST(2)
physicalRuntime_007de8e7:
    FSUBP ST(3), ST(0)
physicalRuntime_007de8e9:
    FXCH ST(1)
physicalRuntime_007de8eb:
    FMUL st(0), ST(3)
physicalRuntime_007de8ed:
    FSUBP ST(5), ST(0)
physicalRuntime_007de8ef:
    FMULP ST(2), ST(0)
physicalRuntime_007de8f1:
    FXCH ST(2)
physicalRuntime_007de8f3:
    FSUBP ST(1), ST(0)
physicalRuntime_007de8f5:
    FLD ST(1)
physicalRuntime_007de8f7:
    FMUL st(0), ST(0)
physicalRuntime_007de8f9:
    FLD ST(3)
physicalRuntime_007de8fb:
    FMUL st(0), ST(0)
physicalRuntime_007de8fd:
    FADDP ST(1), ST(0)
physicalRuntime_007de8ff:
    FLD ST(1)
physicalRuntime_007de901:
    FMUL st(0), ST(0)
physicalRuntime_007de903:
    FADDP ST(1), ST(0)
physicalRuntime_007de905:
    FSQRT
physicalRuntime_007de907:
    FCOM dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007de90d:
    FNSTSW AX
physicalRuntime_007de90f:
    SAHF
physicalRuntime_007de910:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_007de914:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_007de918:
    JZ physicalRuntime_007df377
physicalRuntime_007de91e:
    FXCH ST(2)
physicalRuntime_007de920:
    FDIV ST(4), ST(0)
physicalRuntime_007de922:
    FDIV ST(5), ST(0)
physicalRuntime_007de924:
    FDIVP ST(3), ST(0)
physicalRuntime_007de926:
    FXCH ST(3)
physicalRuntime_007de928:
    FSTP dword ptr [ESP + 0x88]
physicalRuntime_007de92f:
    FXCH ST(3)
physicalRuntime_007de931:
    FSTP dword ptr [ESP + 0x8c]
physicalRuntime_007de938:
    FSTP dword ptr [ESP + 0x90]
physicalRuntime_007de93f:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_007de943:
    MOV EBX,dword ptr [ESP + 0x88]
physicalRuntime_007de94a:
    MOV ESI,dword ptr [ESP + 0x8c]
physicalRuntime_007de951:
    MOV dword ptr [EBP + 0x5c],EBX
physicalRuntime_007de954:
    MOV EDI,dword ptr [ESP + 0x90]
physicalRuntime_007de95b:
    MOV dword ptr [EBP + 0x60],ESI
physicalRuntime_007de95e:
    MOV dword ptr [EBP + 0x64],EDI
physicalRuntime_007de961:
    FLD dword ptr [EBP + 0x38]
physicalRuntime_007de964:
    FSUB dword ptr [EBP + 0x2c]
physicalRuntime_007de967:
    FLD dword ptr [EBP + 0x3c]
physicalRuntime_007de96a:
    FSUB dword ptr [EBP + 0x30]
physicalRuntime_007de96d:
    FLD dword ptr [EBP + 0x40]
physicalRuntime_007de970:
    FSUB dword ptr [EBP + 0x34]
physicalRuntime_007de973:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007de976:
    FLD ST(0)
physicalRuntime_007de978:
    FMUL st(0), ST(3)
physicalRuntime_007de97a:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_007de97d:
    FLD ST(0)
physicalRuntime_007de97f:
    FMUL st(0), ST(4)
physicalRuntime_007de981:
    FSUBRP ST(2), ST(0)
physicalRuntime_007de983:
    FXCH ST(2)
physicalRuntime_007de985:
    FMUL st(0), ST(5)
physicalRuntime_007de987:
    FXCH ST(5)
physicalRuntime_007de989:
    FMULP ST(2), ST(0)
physicalRuntime_007de98b:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007de98e:
    FMUL ST(3), ST(0)
physicalRuntime_007de990:
    FXCH ST(3)
physicalRuntime_007de992:
    FSUBP ST(5), ST(0)
physicalRuntime_007de994:
    FXCH ST(3)
physicalRuntime_007de996:
    FMULP ST(2), ST(0)
physicalRuntime_007de998:
    FSUBP ST(1), ST(0)
physicalRuntime_007de99a:
    FLD ST(1)
physicalRuntime_007de99c:
    FMUL st(0), ST(0)
physicalRuntime_007de99e:
    FLD ST(3)
physicalRuntime_007de9a0:
    FMUL st(0), ST(0)
physicalRuntime_007de9a2:
    FADDP ST(1), ST(0)
physicalRuntime_007de9a4:
    FLD ST(1)
physicalRuntime_007de9a6:
    FMUL st(0), ST(0)
physicalRuntime_007de9a8:
    FADDP ST(1), ST(0)
physicalRuntime_007de9aa:
    FSQRT
physicalRuntime_007de9ac:
    FCOM dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007de9b2:
    FNSTSW AX
physicalRuntime_007de9b4:
    SAHF
physicalRuntime_007de9b5:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_007de9b9:
    JZ physicalRuntime_007df352
physicalRuntime_007de9bf:
    FXCH ST(1)
physicalRuntime_007de9c1:
    FDIV ST(3), ST(0)
physicalRuntime_007de9c3:
    FDIV ST(4), ST(0)
physicalRuntime_007de9c5:
    FDIVP ST(2), ST(0)
physicalRuntime_007de9c7:
    FXCH ST(2)
physicalRuntime_007de9c9:
    FSTP dword ptr [ESP + 0x7c]
physicalRuntime_007de9cd:
    FXCH ST(2)
physicalRuntime_007de9cf:
    FSTP dword ptr [ESP + 0x80]
physicalRuntime_007de9d6:
    FXCH ST(1)
physicalRuntime_007de9d8:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_007de9df:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_007de9e3:
    MOV EBX,dword ptr [ESP + 0x7c]
physicalRuntime_007de9e7:
    MOV ESI,dword ptr [ESP + 0x80]
physicalRuntime_007de9ee:
    MOV dword ptr [EBP + 0x68],EBX
physicalRuntime_007de9f1:
    MOV EDI,dword ptr [ESP + 0x84]
physicalRuntime_007de9f8:
    MOV dword ptr [EBP + 0x6c],ESI
physicalRuntime_007de9fb:
    MOV dword ptr [EBP + 0x70],EDI
physicalRuntime_007de9fe:
    FLD dword ptr [EBP + 0x20]
physicalRuntime_007dea01:
    FSUB dword ptr [EBP + 0x38]
physicalRuntime_007dea04:
    FLD dword ptr [EBP + 0x24]
physicalRuntime_007dea07:
    FSUB dword ptr [EBP + 0x3c]
physicalRuntime_007dea0a:
    FLD dword ptr [EBP + 0x28]
physicalRuntime_007dea0d:
    FSUB dword ptr [EBP + 0x40]
physicalRuntime_007dea10:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007dea13:
    FLD ST(0)
physicalRuntime_007dea15:
    FMUL st(0), ST(3)
physicalRuntime_007dea17:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_007dea1a:
    FLD ST(0)
physicalRuntime_007dea1c:
    FMUL st(0), ST(4)
physicalRuntime_007dea1e:
    FSUBRP ST(2), ST(0)
physicalRuntime_007dea20:
    FXCH ST(2)
physicalRuntime_007dea22:
    FMUL st(0), ST(5)
physicalRuntime_007dea24:
    FXCH ST(5)
physicalRuntime_007dea26:
    FMULP ST(2), ST(0)
physicalRuntime_007dea28:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007dea2b:
    FMUL ST(3), ST(0)
physicalRuntime_007dea2d:
    FXCH ST(3)
physicalRuntime_007dea2f:
    FSUBP ST(5), ST(0)
physicalRuntime_007dea31:
    FXCH ST(3)
physicalRuntime_007dea33:
    FMULP ST(2), ST(0)
physicalRuntime_007dea35:
    FSUBP ST(1), ST(0)
physicalRuntime_007dea37:
    FLD ST(1)
physicalRuntime_007dea39:
    FMUL st(0), ST(0)
physicalRuntime_007dea3b:
    FLD ST(3)
physicalRuntime_007dea3d:
    FMUL st(0), ST(0)
physicalRuntime_007dea3f:
    FADDP ST(1), ST(0)
physicalRuntime_007dea41:
    FLD ST(1)
physicalRuntime_007dea43:
    FMUL st(0), ST(0)
physicalRuntime_007dea45:
    FADDP ST(1), ST(0)
physicalRuntime_007dea47:
    FSQRT
physicalRuntime_007dea49:
    FCOM dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007dea4f:
    FNSTSW AX
physicalRuntime_007dea51:
    SAHF
physicalRuntime_007dea52:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_007dea56:
    JZ physicalRuntime_007df333
physicalRuntime_007dea5c:
    FXCH ST(1)
physicalRuntime_007dea5e:
    FDIV ST(3), ST(0)
physicalRuntime_007dea60:
    FDIV ST(4), ST(0)
physicalRuntime_007dea62:
    FDIVP ST(2), ST(0)
physicalRuntime_007dea64:
    FXCH ST(2)
physicalRuntime_007dea66:
    FSTP dword ptr [ESP + 0x70]
physicalRuntime_007dea6a:
    FXCH ST(2)
physicalRuntime_007dea6c:
    FSTP dword ptr [ESP + 0x74]
physicalRuntime_007dea70:
    FXCH ST(1)
physicalRuntime_007dea72:
    FSTP dword ptr [ESP + 0x78]
physicalRuntime_007dea76:
    MOV EAX,dword ptr [ESP + 0x70]
physicalRuntime_007dea7a:
    MOV EBX,dword ptr [ESP + 0x74]
physicalRuntime_007dea7e:
    MOV ESI,dword ptr [ESP + 0x78]
physicalRuntime_007dea82:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_007dea86:
    MOV dword ptr [EBP + 0x74],EAX
physicalRuntime_007dea89:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_007dea8d:
    MOV dword ptr [EBP + 0x78],EBX
physicalRuntime_007dea90:
    FLD dword ptr [ESP + 0x78]
physicalRuntime_007dea94:
    MOV dword ptr [EBP + 0x7c],ESI
physicalRuntime_007dea97:
    FLD dword ptr [EBP + 0x5c]
physicalRuntime_007dea9a:
    FMUL dword ptr [EBP + 0x20]
physicalRuntime_007dea9d:
    FLD dword ptr [EBP + 0x60]
physicalRuntime_007deaa0:
    FMUL dword ptr [EBP + 0x24]
physicalRuntime_007deaa3:
    FADDP ST(1), ST(0)
physicalRuntime_007deaa5:
    FLD dword ptr [EBP + 0x64]
physicalRuntime_007deaa8:
    FMUL dword ptr [EBP + 0x28]
physicalRuntime_007deaab:
    FADDP ST(1), ST(0)
physicalRuntime_007deaad:
    FCHS
physicalRuntime_007deaaf:
    FSTP dword ptr [EBP + 0x50]
physicalRuntime_007deab2:
    FLD dword ptr [EBP + 0x68]
physicalRuntime_007deab5:
    FMUL dword ptr [EBP + 0x2c]
physicalRuntime_007deab8:
    FLD dword ptr [EBP + 0x6c]
physicalRuntime_007deabb:
    FMUL dword ptr [EBP + 0x30]
physicalRuntime_007deabe:
    FADDP ST(1), ST(0)
physicalRuntime_007deac0:
    FLD dword ptr [EBP + 0x70]
physicalRuntime_007deac3:
    FMUL dword ptr [EBP + 0x34]
physicalRuntime_007deac6:
    FADD ST(1), ST(0)
physicalRuntime_007deac8:
    FXCH ST(1)
physicalRuntime_007deaca:
    FCHS
physicalRuntime_007deacc:
    FST dword ptr [EBP + 0x54]
physicalRuntime_007deacf:
    FXCH ST(4)
physicalRuntime_007dead1:
    FMUL dword ptr [EBP + 0x38]
physicalRuntime_007dead4:
    FXCH ST(3)
physicalRuntime_007dead6:
    FMUL dword ptr [EBP + 0x3c]
physicalRuntime_007dead9:
    FADDP ST(3), ST(0)
physicalRuntime_007deadb:
    FXCH ST(1)
physicalRuntime_007deadd:
    FMUL dword ptr [EBP + 0x40]
physicalRuntime_007deae0:
    FADD ST(2), ST(0)
physicalRuntime_007deae2:
    FXCH ST(2)
physicalRuntime_007deae4:
    FCHS
physicalRuntime_007deae6:
    FSTP dword ptr [EBP + 0x58]
physicalRuntime_007deae9:
    MOV dword ptr [EBP + 0x4],0x2
physicalRuntime_007deaf0:
    FLD dword ptr [ECX]
physicalRuntime_007deaf2:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_007deaf6:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_007deaf9:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_007deafd:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_007deb00:
    MOV ECX,dword ptr [ESP + 0xb8]
physicalRuntime_007deb07:
    FLD dword ptr [ECX + 0x60]
physicalRuntime_007deb0a:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_007deb0e:
    FXCH ST(2)
physicalRuntime_007deb10:
    FXCH ST(3)
physicalRuntime_007deb12:
    FXCH ST(4)
physicalRuntime_007deb14:
    FSTP ST(4)
physicalRuntime_007deb16:
    FSTP ST(0)
physicalRuntime_007deb18:
    FSTP ST(1)
physicalRuntime_007deb1a:
    FLD dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007deb20:
    XOR ECX,ECX
physicalRuntime_007deb22:
    FLD dword ptr [physicalRuntimeConstant00925de8]
physicalRuntime_007deb28:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_007deb2c:
    FLD dword ptr [EDX]
physicalRuntime_007deb2e:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_007deb31:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_007deb34:
    LEA EDX,[EBP + 0x5c]
physicalRuntime_007deb37:
    FXCH ST(5)
physicalRuntime_007deb39:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_007deb3d:
    FXCH ST(5)
physicalRuntime_007deb3f:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_007deb43:
    FXCH ST(3)
physicalRuntime_007deb45:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_007deb49:
    FXCH ST(3)
physicalRuntime_007deb4b:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_007deb4f:
    FXCH ST(2)
physicalRuntime_007deb51:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_007deb55:
    FLD dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007deb5b:
    FLD dword ptr [EDX]
physicalRuntime_007deb5d:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_007deb60:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_007deb63:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_007deb67:
    FMUL st(0), ST(3)
physicalRuntime_007deb69:
    FXCH ST(3)
physicalRuntime_007deb6b:
    FMUL st(0), ST(5)
physicalRuntime_007deb6d:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_007deb71:
    FMUL st(0), ST(3)
physicalRuntime_007deb73:
    FADDP ST(4), ST(0)
physicalRuntime_007deb75:
    FLD ST(6)
physicalRuntime_007deb77:
    FMUL st(0), ST(2)
physicalRuntime_007deb79:
    FADDP ST(4), ST(0)
physicalRuntime_007deb7b:
    FXCH ST(3)
physicalRuntime_007deb7d:
    FADD dword ptr [EBP + ECX*0x4 + 0x50]
physicalRuntime_007deb81:
    FCOM ST(4)
physicalRuntime_007deb83:
    FNSTSW AX
physicalRuntime_007deb85:
    SAHF
physicalRuntime_007deb86:
    FXCH ST(2)
physicalRuntime_007deb88:
    FMUL dword ptr [ESP + 0x18]
physicalRuntime_007deb8c:
    FADDP ST(3), ST(0)
physicalRuntime_007deb8e:
    FMUL dword ptr [ESP + 0x1c]
physicalRuntime_007deb92:
    FADDP ST(2), ST(0)
physicalRuntime_007deb94:
    FXCH ST(1)
physicalRuntime_007deb96:
    FADD dword ptr [EBP + ECX*0x4 + 0x50]
physicalRuntime_007deb9a:
    JNC physicalRuntime_007debc2
physicalRuntime_007deb9c:
    FCOM ST(2)
physicalRuntime_007deb9e:
    FNSTSW AX
physicalRuntime_007deba0:
    SAHF
physicalRuntime_007deba1:
    JC physicalRuntime_007df3a1
physicalRuntime_007deba7:
    FSUBR st(0), ST(1)
physicalRuntime_007deba9:
    FDIV ST(1), ST(0)
physicalRuntime_007debab:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_007debaf:
    FCOM ST(2)
physicalRuntime_007debb1:
    FNSTSW AX
physicalRuntime_007debb3:
    SAHF
physicalRuntime_007debb4:
    FXCH ST(2)
physicalRuntime_007debb6:
    JNC physicalRuntime_007debba
physicalRuntime_007debb8:
    FST ST(2)
physicalRuntime_007debba:
    FXCH ST(2)
physicalRuntime_007debbc:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_007debc0:
    JMP physicalRuntime_007debe2
physicalRuntime_007debc2:
    FCOM ST(2)
physicalRuntime_007debc4:
    FNSTSW AX
physicalRuntime_007debc6:
    SAHF
physicalRuntime_007debc7:
    JNC physicalRuntime_007debe2
physicalRuntime_007debc9:
    FSUBR st(0), ST(1)
physicalRuntime_007debcb:
    FDIV ST(1), ST(0)
physicalRuntime_007debcd:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_007debd1:
    FCOM ST(2)
physicalRuntime_007debd3:
    FNSTSW AX
physicalRuntime_007debd5:
    SAHF
physicalRuntime_007debd6:
    FXCH ST(2)
physicalRuntime_007debd8:
    JBE physicalRuntime_007debdc
physicalRuntime_007debda:
    FST ST(2)
physicalRuntime_007debdc:
    FXCH ST(2)
physicalRuntime_007debde:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_007debe2:
    FSTP ST(1)
physicalRuntime_007debe4:
    FSTP ST(0)
physicalRuntime_007debe6:
    ADD EDX,0xc
physicalRuntime_007debe9:
    INC ECX
physicalRuntime_007debea:
    CMP ECX,0x3
physicalRuntime_007debed:
    JL physicalRuntime_007deb5b
physicalRuntime_007debf3:
    FSTP ST(1)
physicalRuntime_007debf5:
    FSTP ST(0)
physicalRuntime_007debf7:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_007debfb:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_007debff:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_007dec03:
    FCOM dword ptr [ESP + 0x24]
physicalRuntime_007dec07:
    FNSTSW AX
physicalRuntime_007dec09:
    SAHF
physicalRuntime_007dec0a:
    JBE physicalRuntime_007dec15
physicalRuntime_007dec0c:
    FSTP ST(1)
physicalRuntime_007dec0e:
    FSTP ST(0)
physicalRuntime_007dec10:
    JMP physicalRuntime_007dee8a
physicalRuntime_007dec15:
    XOR EDX,EDX
physicalRuntime_007dec17:
    FLD ST(0)
physicalRuntime_007dec19:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_007dec1d:
    FSUB st(0), ST(3)
physicalRuntime_007dec1f:
    FMUL ST(1), ST(0)
physicalRuntime_007dec21:
    FXCH ST(1)
physicalRuntime_007dec23:
    FADD st(0), ST(3)
physicalRuntime_007dec25:
    FST dword ptr [ESP + 0x8]
physicalRuntime_007dec29:
    FXCH ST(1)
physicalRuntime_007dec2b:
    FMUL dword ptr [ESP + 0x24]
physicalRuntime_007dec2f:
    FADDP ST(3), ST(0)
physicalRuntime_007dec31:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_007dec35:
    FCHS
physicalRuntime_007dec37:
    FXCH ST(1)
physicalRuntime_007dec39:
    FCOMP ST(1)
physicalRuntime_007dec3b:
    FNSTSW AX
physicalRuntime_007dec3d:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_007dec41:
    SAHF
physicalRuntime_007dec42:
    JA physicalRuntime_007dec8b
physicalRuntime_007dec44:
    FLDZ
physicalRuntime_007dec46:
    FLDZ
physicalRuntime_007dec48:
    FLDZ
physicalRuntime_007dec4a:
    FXCH ST(4)
physicalRuntime_007dec4c:
    FCOM dword ptr [ESP + 0x28]
physicalRuntime_007dec50:
    FNSTSW AX
physicalRuntime_007dec52:
    SAHF
physicalRuntime_007dec53:
    FXCH ST(4)
physicalRuntime_007dec55:
    JA physicalRuntime_007ded55
physicalRuntime_007dec5b:
    FSTP ST(6)
physicalRuntime_007dec5d:
    FSTP ST(3)
physicalRuntime_007dec5f:
    FSTP ST(4)
physicalRuntime_007dec61:
    FSTP ST(1)
physicalRuntime_007dec63:
    FSTP ST(2)
physicalRuntime_007dec65:
    FSTP ST(1)
physicalRuntime_007dec67:
    XOR ESI,ESI
physicalRuntime_007dec69:
    FLDZ
physicalRuntime_007dec6b:
    FLDZ
physicalRuntime_007dec6d:
    FSTP dword ptr [ESP]
physicalRuntime_007dec70:
    FLDZ
physicalRuntime_007dec72:
    FLDZ
physicalRuntime_007dec74:
    FLDZ
physicalRuntime_007dec76:
    FLDZ
physicalRuntime_007dec78:
    FXCH ST(5)
physicalRuntime_007dec7a:
    FXCH ST(3)
physicalRuntime_007dec7c:
    FXCH ST(2)
physicalRuntime_007dec7e:
    FXCH ST(3)
physicalRuntime_007dec80:
    FXCH ST(1)
physicalRuntime_007dec82:
    FXCH ST(4)
physicalRuntime_007dec84:
    FXCH ST(1)
physicalRuntime_007dec86:
    JMP physicalRuntime_007df2bc
physicalRuntime_007dec8b:
    FLDZ
physicalRuntime_007dec8d:
    FLDZ
physicalRuntime_007dec8f:
    FLDZ
physicalRuntime_007dec91:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_007dec95:
    FCOMP dword ptr [ESP + 0x30]
physicalRuntime_007dec99:
    FNSTSW AX
physicalRuntime_007dec9b:
    SAHF
physicalRuntime_007dec9c:
    JC physicalRuntime_007ded55
physicalRuntime_007deca2:
    FSTP ST(0)
physicalRuntime_007deca4:
    FSTP ST(0)
physicalRuntime_007deca6:
    FSTP ST(0)
physicalRuntime_007deca8:
    FXCH ST(1)
physicalRuntime_007decaa:
    FCOM dword ptr [ESP + 0x30]
physicalRuntime_007decae:
    FNSTSW AX
physicalRuntime_007decb0:
    SAHF
physicalRuntime_007decb1:
    JNC physicalRuntime_007ded2b
physicalRuntime_007decb3:
    FLD ST(0)
physicalRuntime_007decb5:
    FSUB dword ptr [ESP + 0x30]
physicalRuntime_007decb9:
    FCOM dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007decbf:
    FNSTSW AX
physicalRuntime_007decc1:
    SAHF
physicalRuntime_007decc2:
    JNC physicalRuntime_007decff
physicalRuntime_007decc4:
    FSTP ST(3)
physicalRuntime_007decc6:
    MOV EAX,dword ptr [ESP + 0xb8]
physicalRuntime_007deccd:
    MOV EDX,0x1
physicalRuntime_007decd2:
    FLD dword ptr [EAX + 0x3c]
physicalRuntime_007decd5:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_007decd9:
    FMUL ST(1), ST(0)
physicalRuntime_007decdb:
    FLD dword ptr [EAX + 0x40]
physicalRuntime_007decde:
    FMUL st(0), ST(1)
physicalRuntime_007dece0:
    FLD dword ptr [EAX + 0x44]
physicalRuntime_007dece3:
    FMULP ST(2), ST(0)
physicalRuntime_007dece5:
    FXCH ST(1)
physicalRuntime_007dece7:
    FADD st(0), ST(6)
physicalRuntime_007dece9:
    FXCH ST(2)
physicalRuntime_007deceb:
    FADD dword ptr [ESP + 0x38]
physicalRuntime_007decef:
    FXCH ST(1)
physicalRuntime_007decf1:
    FADD dword ptr [ESP + 0x34]
physicalRuntime_007decf5:
    FXCH ST(1)
physicalRuntime_007decf7:
    FXCH ST(3)
physicalRuntime_007decf9:
    FXCH ST(4)
physicalRuntime_007decfb:
    FXCH ST(3)
physicalRuntime_007decfd:
    JMP physicalRuntime_007ded55
physicalRuntime_007decff:
    FSTP ST(4)
physicalRuntime_007ded01:
    FSTP ST(0)
physicalRuntime_007ded03:
    FSTP ST(2)
physicalRuntime_007ded05:
    FSTP ST(1)
physicalRuntime_007ded07:
    XOR ESI,ESI
physicalRuntime_007ded09:
    FLDZ
physicalRuntime_007ded0b:
    FLDZ
physicalRuntime_007ded0d:
    FSTP dword ptr [ESP]
physicalRuntime_007ded10:
    FLDZ
physicalRuntime_007ded12:
    FLDZ
physicalRuntime_007ded14:
    FLDZ
physicalRuntime_007ded16:
    FLDZ
physicalRuntime_007ded18:
    FXCH ST(5)
physicalRuntime_007ded1a:
    FXCH ST(3)
physicalRuntime_007ded1c:
    FXCH ST(2)
physicalRuntime_007ded1e:
    FXCH ST(3)
physicalRuntime_007ded20:
    FXCH ST(1)
physicalRuntime_007ded22:
    FXCH ST(4)
physicalRuntime_007ded24:
    FXCH ST(1)
physicalRuntime_007ded26:
    JMP physicalRuntime_007df2bc
physicalRuntime_007ded2b:
    FSTP ST(3)
physicalRuntime_007ded2d:
    FSTP ST(2)
physicalRuntime_007ded2f:
    FSTP ST(1)
physicalRuntime_007ded31:
    XOR ESI,ESI
physicalRuntime_007ded33:
    FLDZ
physicalRuntime_007ded35:
    FLDZ
physicalRuntime_007ded37:
    FSTP dword ptr [ESP]
physicalRuntime_007ded3a:
    FLDZ
physicalRuntime_007ded3c:
    FLDZ
physicalRuntime_007ded3e:
    FLDZ
physicalRuntime_007ded40:
    FLDZ
physicalRuntime_007ded42:
    FXCH ST(5)
physicalRuntime_007ded44:
    FXCH ST(3)
physicalRuntime_007ded46:
    FXCH ST(2)
physicalRuntime_007ded48:
    FXCH ST(3)
physicalRuntime_007ded4a:
    FXCH ST(1)
physicalRuntime_007ded4c:
    FXCH ST(4)
physicalRuntime_007ded4e:
    FXCH ST(1)
physicalRuntime_007ded50:
    JMP physicalRuntime_007df2bc
physicalRuntime_007ded55:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_007ded59:
    FCOMP ST(5)
physicalRuntime_007ded5b:
    FNSTSW AX
physicalRuntime_007ded5d:
    SAHF
physicalRuntime_007ded5e:
    JNC physicalRuntime_007dedd5
physicalRuntime_007ded60:
    FSTP ST(4)
physicalRuntime_007ded62:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_007ded66:
    FSUB dword ptr [ESP + 0x30]
physicalRuntime_007ded6a:
    FST dword ptr [ESP + 0x8]
physicalRuntime_007ded6e:
    FCOMP ST(5)
physicalRuntime_007ded70:
    FNSTSW AX
physicalRuntime_007ded72:
    SAHF
physicalRuntime_007ded73:
    JC physicalRuntime_007ded9d
physicalRuntime_007ded75:
    FSTP ST(5)
physicalRuntime_007ded77:
    FSTP ST(1)
physicalRuntime_007ded79:
    TEST EDX,EDX
physicalRuntime_007ded7b:
    FXCH ST(3)
physicalRuntime_007ded7d:
    FXCH ST(1)
physicalRuntime_007ded7f:
    JNZ physicalRuntime_007dee3a
physicalRuntime_007ded85:
    XOR ESI,ESI
physicalRuntime_007ded87:
    FLDZ
physicalRuntime_007ded89:
    FLDZ
physicalRuntime_007ded8b:
    FSTP dword ptr [ESP]
physicalRuntime_007ded8e:
    FLDZ
physicalRuntime_007ded90:
    FXCH ST(2)
physicalRuntime_007ded92:
    FXCH ST(5)
physicalRuntime_007ded94:
    FXCH ST(3)
physicalRuntime_007ded96:
    FXCH ST(4)
physicalRuntime_007ded98:
    JMP physicalRuntime_007df2bc
physicalRuntime_007ded9d:
    FSTP ST(4)
physicalRuntime_007ded9f:
    FSTP ST(2)
physicalRuntime_007deda1:
    FSTP ST(2)
physicalRuntime_007deda3:
    FSTP ST(0)
physicalRuntime_007deda5:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_007deda9:
    MOV EAX,dword ptr [ESP + 0xb8]
physicalRuntime_007dedb0:
    FLD dword ptr [EAX + 0x3c]
physicalRuntime_007dedb3:
    FMUL st(0), ST(2)
physicalRuntime_007dedb5:
    FLD dword ptr [EAX + 0x40]
physicalRuntime_007dedb8:
    FMUL st(0), ST(3)
physicalRuntime_007dedba:
    FLD dword ptr [EAX + 0x44]
physicalRuntime_007dedbd:
    FMULP ST(4), ST(0)
physicalRuntime_007dedbf:
    FXCH ST(4)
physicalRuntime_007dedc1:
    FADDP ST(3), ST(0)
physicalRuntime_007dedc3:
    FADD dword ptr [ESP + 0x38]
physicalRuntime_007dedc7:
    FXCH ST(3)
physicalRuntime_007dedc9:
    FADD dword ptr [ESP + 0x34]
physicalRuntime_007dedcd:
    FXCH ST(1)
physicalRuntime_007dedcf:
    FXCH ST(2)
physicalRuntime_007dedd1:
    FXCH ST(3)
physicalRuntime_007dedd3:
    JMP physicalRuntime_007dee3a
physicalRuntime_007dedd5:
    FSTP ST(3)
physicalRuntime_007dedd7:
    FXCH ST(3)
physicalRuntime_007dedd9:
    FSUB dword ptr [ESP + 0x30]
physicalRuntime_007deddd:
    FCOM ST(4)
physicalRuntime_007deddf:
    FNSTSW AX
physicalRuntime_007dede1:
    SAHF
physicalRuntime_007dede2:
    JC physicalRuntime_007dee04
physicalRuntime_007dede4:
    FSTP ST(5)
physicalRuntime_007dede6:
    FSTP ST(4)
physicalRuntime_007dede8:
    TEST EDX,EDX
physicalRuntime_007dedea:
    JNZ physicalRuntime_007dee3a
physicalRuntime_007dedec:
    XOR ESI,ESI
physicalRuntime_007dedee:
    FLDZ
physicalRuntime_007dedf0:
    FLDZ
physicalRuntime_007dedf2:
    FSTP dword ptr [ESP]
physicalRuntime_007dedf5:
    FLDZ
physicalRuntime_007dedf7:
    FXCH ST(2)
physicalRuntime_007dedf9:
    FXCH ST(5)
physicalRuntime_007dedfb:
    FXCH ST(3)
physicalRuntime_007dedfd:
    FXCH ST(4)
physicalRuntime_007dedff:
    JMP physicalRuntime_007df2bc
physicalRuntime_007dee04:
    FSTP ST(4)
physicalRuntime_007dee06:
    FSTP ST(1)
physicalRuntime_007dee08:
    FSTP ST(1)
physicalRuntime_007dee0a:
    FSTP ST(0)
physicalRuntime_007dee0c:
    MOV EAX,dword ptr [ESP + 0xb8]
physicalRuntime_007dee13:
    FLD dword ptr [EAX + 0x3c]
physicalRuntime_007dee16:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_007dee1a:
    FMUL ST(1), ST(0)
physicalRuntime_007dee1c:
    FLD dword ptr [EAX + 0x40]
physicalRuntime_007dee1f:
    FMUL st(0), ST(1)
physicalRuntime_007dee21:
    FLD dword ptr [EAX + 0x44]
physicalRuntime_007dee24:
    FMULP ST(2), ST(0)
physicalRuntime_007dee26:
    FXCH ST(4)
physicalRuntime_007dee28:
    FADDP ST(1), ST(0)
physicalRuntime_007dee2a:
    FXCH ST(1)
physicalRuntime_007dee2c:
    FADD dword ptr [ESP + 0x38]
physicalRuntime_007dee30:
    FXCH ST(3)
physicalRuntime_007dee32:
    FADD dword ptr [ESP + 0x34]
physicalRuntime_007dee36:
    FXCH ST(1)
physicalRuntime_007dee38:
    FXCH ST(3)
physicalRuntime_007dee3a:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_007dee3e:
    FLD ST(0)
physicalRuntime_007dee40:
    FLD ST(1)
physicalRuntime_007dee42:
    FXCH ST(1)
physicalRuntime_007dee44:
    FMUL dword ptr [EBP + 0x8]
physicalRuntime_007dee47:
    FSUBP ST(3), ST(0)
physicalRuntime_007dee49:
    MOV ESI,0x1
physicalRuntime_007dee4e:
    FMUL dword ptr [EBP + 0xc]
physicalRuntime_007dee51:
    FSUBP ST(3), ST(0)
physicalRuntime_007dee53:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007dee56:
    FMUL ST(1), ST(0)
physicalRuntime_007dee58:
    FXCH ST(1)
physicalRuntime_007dee5a:
    FSUBP ST(5), ST(0)
physicalRuntime_007dee5c:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007dee5f:
    FMUL st(0), ST(4)
physicalRuntime_007dee61:
    FXCH ST(1)
physicalRuntime_007dee63:
    FMUL st(0), ST(4)
physicalRuntime_007dee65:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_007dee68:
    FMUL st(0), ST(5)
physicalRuntime_007dee6a:
    FXCH ST(2)
physicalRuntime_007dee6c:
    FSUBR st(0), ST(3)
physicalRuntime_007dee6e:
    FXCH ST(2)
physicalRuntime_007dee70:
    FSUBR st(0), ST(4)
physicalRuntime_007dee72:
    FXCH ST(1)
physicalRuntime_007dee74:
    FSUBR st(0), ST(6)
physicalRuntime_007dee76:
    FXCH ST(1)
physicalRuntime_007dee78:
    FSTP dword ptr [ESP]
physicalRuntime_007dee7b:
    FXCH ST(1)
physicalRuntime_007dee7d:
    FXCH ST(2)
physicalRuntime_007dee7f:
    FXCH ST(5)
physicalRuntime_007dee81:
    FXCH ST(3)
physicalRuntime_007dee83:
    FXCH ST(4)
physicalRuntime_007dee85:
    JMP physicalRuntime_007df2bc
physicalRuntime_007dee8a:
    XOR ESI,ESI
physicalRuntime_007dee8c:
    XOR EBX,EBX
physicalRuntime_007dee8e:
    FLDZ
physicalRuntime_007dee90:
    FLDZ
physicalRuntime_007dee92:
    FLDZ
physicalRuntime_007dee94:
    FLDZ
physicalRuntime_007dee96:
    FXCH ST(2)
physicalRuntime_007dee98:
    FSTP dword ptr [ESP]
physicalRuntime_007dee9b:
    FLDZ
physicalRuntime_007dee9d:
    FLDZ
physicalRuntime_007dee9f:
    MOV EAX,dword ptr [ESP + 0xb8]
physicalRuntime_007deea6:
    LEA ECX,[EBP + 0x20]
physicalRuntime_007deea9:
    MOV EDI,dword ptr [ESP + 0xb8]
physicalRuntime_007deeb0:
    FLD dword ptr [EAX + 0x48]
physicalRuntime_007deeb3:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_007deeb7:
    FLD dword ptr [EAX + 0x4c]
physicalRuntime_007deeba:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_007deebe:
    FLD dword ptr [EAX + 0x50]
physicalRuntime_007deec1:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_007deec5:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_007deec9:
    FXCH ST(2)
physicalRuntime_007deecb:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_007deecf:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_007deed3:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_007deed7:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_007deedb:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_007deedf:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_007deee3:
    MOV EAX,dword ptr [ECX]
physicalRuntime_007deee5:
    INC EBX
physicalRuntime_007deee6:
    FLD dword ptr [ECX]
physicalRuntime_007deee8:
    MOV dword ptr [ESP + 0x94],EAX
physicalRuntime_007deeef:
    MOV EAX,dword ptr [ECX + 0x4]
physicalRuntime_007deef2:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_007deef5:
    MOV dword ptr [ESP + 0x98],EAX
physicalRuntime_007deefc:
    MOV EAX,dword ptr [ECX + 0x8]
physicalRuntime_007deeff:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_007def02:
    ADD ECX,0xc
physicalRuntime_007def05:
    MOV dword ptr [ESP + 0x9c],EAX
physicalRuntime_007def0c:
    MOV EAX,0x55555556
physicalRuntime_007def11:
    IMUL EBX
physicalRuntime_007def13:
    MOV EAX,EBX
physicalRuntime_007def15:
    SAR EAX,0x1f
physicalRuntime_007def18:
    SUB EDX,EAX
physicalRuntime_007def1a:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_007def1d:
    ADD EAX,EDX
physicalRuntime_007def1f:
    NEG EAX
physicalRuntime_007def21:
    ADD EAX,EBX
physicalRuntime_007def23:
    ADD EAX,EAX
physicalRuntime_007def25:
    ADD EAX,EAX
physicalRuntime_007def27:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_007def2a:
    ADD EDX,EAX
physicalRuntime_007def2c:
    FLD dword ptr [EDX + EBP*0x1 + 0x20]
physicalRuntime_007def30:
    FSUB st(0), ST(3)
physicalRuntime_007def32:
    FST dword ptr [ESP + 0x24]
physicalRuntime_007def36:
    FLD dword ptr [EDX + EBP*0x1 + 0x24]
physicalRuntime_007def3a:
    FSUB st(0), ST(3)
physicalRuntime_007def3c:
    FST dword ptr [ESP + 0x28]
physicalRuntime_007def40:
    FXCH ST(1)
physicalRuntime_007def42:
    FMUL st(0), ST(0)
physicalRuntime_007def44:
    FLD dword ptr [EDX + EBP*0x1 + 0x28]
physicalRuntime_007def48:
    FSUB st(0), ST(3)
physicalRuntime_007def4a:
    FXCH ST(2)
physicalRuntime_007def4c:
    FMUL st(0), ST(0)
physicalRuntime_007def4e:
    FADDP ST(1), ST(0)
physicalRuntime_007def50:
    FLD ST(1)
physicalRuntime_007def52:
    FMUL st(0), ST(0)
physicalRuntime_007def54:
    FADDP ST(1), ST(0)
physicalRuntime_007def56:
    FSQRT
physicalRuntime_007def58:
    FCOM dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007def5e:
    FNSTSW AX
physicalRuntime_007def60:
    SAHF
physicalRuntime_007def61:
    JZ physicalRuntime_007def7d
physicalRuntime_007def63:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_007def67:
    FDIV st(0), ST(1)
physicalRuntime_007def69:
    FXCH ST(1)
physicalRuntime_007def6b:
    FDIV ST(2), ST(0)
physicalRuntime_007def6d:
    FXCH ST(1)
physicalRuntime_007def6f:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_007def73:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_007def77:
    FDIV st(0), ST(1)
physicalRuntime_007def79:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_007def7d:
    FXCH ST(2)
physicalRuntime_007def7f:
    FST dword ptr [ESP + 0x48]
physicalRuntime_007def83:
    FXCH ST(3)
physicalRuntime_007def85:
    FST dword ptr [ESP + 0x4c]
physicalRuntime_007def89:
    FXCH ST(4)
physicalRuntime_007def8b:
    FST dword ptr [ESP + 0x50]
physicalRuntime_007def8f:
    FXCH ST(1)
physicalRuntime_007def91:
    FST dword ptr [ESP + 0x54]
physicalRuntime_007def95:
    FXCH ST(2)
physicalRuntime_007def97:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_007def9b:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_007def9f:
    FMUL dword ptr [ESP + 0x44]
physicalRuntime_007defa3:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_007defa7:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_007defab:
    FMUL ST(1), ST(0)
physicalRuntime_007defad:
    FXCH ST(1)
physicalRuntime_007defaf:
    FADDP ST(2), ST(0)
physicalRuntime_007defb1:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_007defb5:
    FMUL ST(4), ST(0)
physicalRuntime_007defb7:
    FXCH ST(4)
physicalRuntime_007defb9:
    FADDP ST(2), ST(0)
physicalRuntime_007defbb:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_007defbf:
    FSUBRP ST(3), ST(0)
physicalRuntime_007defc1:
    FMUL st(0), ST(1)
physicalRuntime_007defc3:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_007defc7:
    FSUBRP ST(6), ST(0)
physicalRuntime_007defc9:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_007defcd:
    FSUBRP ST(5), ST(0)
physicalRuntime_007defcf:
    FXCH ST(1)
physicalRuntime_007defd1:
    FMUL ST(3), ST(0)
physicalRuntime_007defd3:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_007defd7:
    FMUL st(0), ST(1)
physicalRuntime_007defd9:
    FXCH ST(1)
physicalRuntime_007defdb:
    FMUL st(0), ST(0)
physicalRuntime_007defdd:
    FXCH ST(1)
physicalRuntime_007defdf:
    FSUBR dword ptr [ESP + 0x24]
physicalRuntime_007defe3:
    FMULP ST(3), ST(0)
physicalRuntime_007defe5:
    FXCH ST(1)
physicalRuntime_007defe7:
    FSUBR dword ptr [ESP + 0x28]
physicalRuntime_007defeb:
    FMULP ST(5), ST(0)
physicalRuntime_007defed:
    FXCH ST(4)
physicalRuntime_007defef:
    FADDP ST(1), ST(0)
physicalRuntime_007deff1:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_007deff5:
    FSUBR ST(2), ST(0)
physicalRuntime_007deff7:
    FXCH ST(2)
physicalRuntime_007deff9:
    FMULP ST(3), ST(0)
physicalRuntime_007deffb:
    FADDP ST(2), ST(0)
physicalRuntime_007deffd:
    FXCH ST(2)
physicalRuntime_007defff:
    FSUBR dword ptr [physicalRuntimeConstant00925de8]
physicalRuntime_007df005:
    FCOM dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df00b:
    FNSTSW AX
physicalRuntime_007df00d:
    SAHF
physicalRuntime_007df00e:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_007df012:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_007df016:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_007df01a:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_007df01e:
    JZ physicalRuntime_007df507
physicalRuntime_007df024:
    FXCH ST(4)
physicalRuntime_007df026:
    FDIVP ST(5), ST(0)
physicalRuntime_007df028:
    FXCH ST(4)
physicalRuntime_007df02a:
    FCOM dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df030:
    FNSTSW AX
physicalRuntime_007df032:
    SAHF
physicalRuntime_007df033:
    JNC physicalRuntime_007df041
physicalRuntime_007df035:
    FSTP ST(0)
physicalRuntime_007df037:
    FLD dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df03d:
    FXCH ST(2)
physicalRuntime_007df03f:
    JMP physicalRuntime_007df04c
physicalRuntime_007df041:
    FCOM ST(2)
physicalRuntime_007df043:
    FNSTSW AX
physicalRuntime_007df045:
    SAHF
physicalRuntime_007df046:
    FXCH ST(2)
physicalRuntime_007df048:
    JBE physicalRuntime_007df04c
physicalRuntime_007df04a:
    FST ST(2)
physicalRuntime_007df04c:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_007df050:
    FMUL st(0), ST(3)
physicalRuntime_007df052:
    FADD st(0), ST(2)
physicalRuntime_007df054:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_007df058:
    FMUL st(0), ST(4)
physicalRuntime_007df05a:
    FXCH ST(4)
physicalRuntime_007df05c:
    FMUL st(0), ST(7)
physicalRuntime_007df05e:
    FXCH ST(4)
physicalRuntime_007df060:
    FADD st(0), ST(6)
physicalRuntime_007df062:
    FXCH ST(4)
physicalRuntime_007df064:
    FADD st(0), ST(5)
physicalRuntime_007df066:
    FXCH ST(1)
physicalRuntime_007df068:
    FSUB dword ptr [ESP + 0x38]
physicalRuntime_007df06c:
    FXCH ST(4)
physicalRuntime_007df06e:
    FSUB dword ptr [ESP + 0x34]
physicalRuntime_007df072:
    FXCH ST(1)
physicalRuntime_007df074:
    FSUB dword ptr [ESP + 0x14]
physicalRuntime_007df078:
    FXCH ST(4)
physicalRuntime_007df07a:
    FMUL dword ptr [ESP + 0x44]
physicalRuntime_007df07e:
    FXCH ST(1)
physicalRuntime_007df080:
    FMUL dword ptr [ESP + 0x3c]
physicalRuntime_007df084:
    FADDP ST(1), ST(0)
physicalRuntime_007df086:
    FXCH ST(3)
physicalRuntime_007df088:
    FMUL dword ptr [ESP + 0x40]
physicalRuntime_007df08c:
    FADDP ST(3), ST(0)
physicalRuntime_007df08e:
    FXCH ST(2)
physicalRuntime_007df090:
    FST dword ptr [ESP + 0x20]
physicalRuntime_007df094:
    FCOMP dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df09a:
    FNSTSW AX
physicalRuntime_007df09c:
    SAHF
physicalRuntime_007df09d:
    JNC physicalRuntime_007df0a7
physicalRuntime_007df09f:
    FLD dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df0a5:
    JMP physicalRuntime_007df0b9
physicalRuntime_007df0a7:
    FLD dword ptr [EDI + 0x68]
physicalRuntime_007df0aa:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_007df0ae:
    FCOM ST(1)
physicalRuntime_007df0b0:
    FNSTSW AX
physicalRuntime_007df0b2:
    SAHF
physicalRuntime_007df0b3:
    JA physicalRuntime_007df0b7
physicalRuntime_007df0b5:
    FST ST(1)
physicalRuntime_007df0b7:
    FSTP ST(0)
physicalRuntime_007df0b9:
    FXCH ST(2)
physicalRuntime_007df0bb:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_007df0bf:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_007df0c3:
    FMUL st(0), ST(2)
physicalRuntime_007df0c5:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_007df0c9:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_007df0cd:
    FMUL st(0), ST(3)
physicalRuntime_007df0cf:
    FST dword ptr [ESP + 0x5c]
physicalRuntime_007df0d3:
    FXCH ST(3)
physicalRuntime_007df0d5:
    FMUL dword ptr [ESP + 0x40]
physicalRuntime_007df0d9:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_007df0dd:
    FADDP ST(2), ST(0)
physicalRuntime_007df0df:
    FXCH ST(1)
physicalRuntime_007df0e1:
    FSUB st(0), ST(2)
physicalRuntime_007df0e3:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_007df0e7:
    FADDP ST(4), ST(0)
physicalRuntime_007df0e9:
    FXCH ST(3)
physicalRuntime_007df0eb:
    FSUB st(0), ST(5)
physicalRuntime_007df0ed:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_007df0f1:
    FADD st(0), ST(2)
physicalRuntime_007df0f3:
    FSUB st(0), ST(5)
physicalRuntime_007df0f5:
    FXCH ST(4)
physicalRuntime_007df0f7:
    FMUL dword ptr [ESP + 0x24]
physicalRuntime_007df0fb:
    FXCH ST(4)
physicalRuntime_007df0fd:
    FMUL st(0), ST(7)
physicalRuntime_007df0ff:
    FXCH ST(1)
physicalRuntime_007df101:
    FMUL dword ptr [ESP + 0x28]
physicalRuntime_007df105:
    FADDP ST(4), ST(0)
physicalRuntime_007df107:
    FADDP ST(3), ST(0)
physicalRuntime_007df109:
    FXCH ST(2)
physicalRuntime_007df10b:
    FST dword ptr [ESP + 0x20]
physicalRuntime_007df10f:
    FCOMP dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df115:
    FNSTSW AX
physicalRuntime_007df117:
    SAHF
physicalRuntime_007df118:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_007df11c:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_007df120:
    JNC physicalRuntime_007df12e
physicalRuntime_007df122:
    FSTP ST(1)
physicalRuntime_007df124:
    FLD dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df12a:
    FXCH ST(1)
physicalRuntime_007df12c:
    JMP physicalRuntime_007df13d
physicalRuntime_007df12e:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_007df132:
    FCOM ST(2)
physicalRuntime_007df134:
    FNSTSW AX
physicalRuntime_007df136:
    SAHF
physicalRuntime_007df137:
    JA physicalRuntime_007df13b
physicalRuntime_007df139:
    FST ST(2)
physicalRuntime_007df13b:
    FSTP ST(0)
physicalRuntime_007df13d:
    FXCH ST(3)
physicalRuntime_007df13f:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_007df143:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_007df147:
    FMUL st(0), ST(1)
physicalRuntime_007df149:
    FADDP ST(2), ST(0)
physicalRuntime_007df14b:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_007df14f:
    FMUL st(0), ST(1)
physicalRuntime_007df151:
    FXCH ST(1)
physicalRuntime_007df153:
    FMUL st(0), ST(6)
physicalRuntime_007df155:
    FXCH ST(1)
physicalRuntime_007df157:
    FADDP ST(5), ST(0)
physicalRuntime_007df159:
    FADDP ST(3), ST(0)
physicalRuntime_007df15b:
    FLD ST(0)
physicalRuntime_007df15d:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_007df161:
    FADD dword ptr [ESP + 0x38]
physicalRuntime_007df165:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_007df169:
    FSUBP ST(1), ST(0)
physicalRuntime_007df16b:
    FLD ST(4)
physicalRuntime_007df16d:
    FXCH ST(3)
physicalRuntime_007df16f:
    FADD dword ptr [ESP + 0x34]
physicalRuntime_007df173:
    FSUB ST(3), ST(0)
physicalRuntime_007df175:
    FXCH ST(1)
physicalRuntime_007df177:
    FMUL st(0), ST(0)
physicalRuntime_007df179:
    FXCH ST(1)
physicalRuntime_007df17b:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_007df17f:
    FLD ST(3)
physicalRuntime_007df181:
    FXCH ST(3)
physicalRuntime_007df183:
    FMUL st(0), ST(0)
physicalRuntime_007df185:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_007df189:
    FXCH ST(1)
physicalRuntime_007df18b:
    FADDP ST(2), ST(0)
physicalRuntime_007df18d:
    FADD dword ptr [ESP + 0x14]
physicalRuntime_007df191:
    FSUB ST(3), ST(0)
physicalRuntime_007df193:
    FXCH ST(3)
physicalRuntime_007df195:
    FMUL st(0), ST(0)
physicalRuntime_007df197:
    FADDP ST(1), ST(0)
physicalRuntime_007df199:
    FSQRT
physicalRuntime_007df19b:
    FST dword ptr [ESP + 0x20]
physicalRuntime_007df19f:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_007df1a3:
    FSUBP ST(1), ST(0)
physicalRuntime_007df1a5:
    FCOM dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df1ab:
    FNSTSW AX
physicalRuntime_007df1ad:
    SAHF
physicalRuntime_007df1ae:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_007df1b2:
    JNC physicalRuntime_007df262
physicalRuntime_007df1b8:
    FXCH ST(1)
physicalRuntime_007df1ba:
    FCOM dword ptr [ESP + 0xc]
physicalRuntime_007df1be:
    FNSTSW AX
physicalRuntime_007df1c0:
    SAHF
physicalRuntime_007df1c1:
    JNC physicalRuntime_007df789
physicalRuntime_007df1c7:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_007df1cb:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_007df1cf:
    FCOMP dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df1d5:
    FNSTSW AX
physicalRuntime_007df1d7:
    SAHF
physicalRuntime_007df1d8:
    JZ physicalRuntime_007df426
physicalRuntime_007df1de:
    FSTP ST(5)
physicalRuntime_007df1e0:
    FXCH ST(1)
physicalRuntime_007df1e2:
    FST dword ptr [ESP + 0x60]
physicalRuntime_007df1e6:
    FLD ST(4)
physicalRuntime_007df1e8:
    FSUB st(0), ST(4)
physicalRuntime_007df1ea:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_007df1ee:
    FSUB st(0), ST(3)
physicalRuntime_007df1f0:
    FXCH ST(2)
physicalRuntime_007df1f2:
    FSUB st(0), ST(4)
physicalRuntime_007df1f4:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_007df1f8:
    FDIV ST(3), ST(0)
physicalRuntime_007df1fa:
    FDIV ST(2), ST(0)
physicalRuntime_007df1fc:
    FDIVP ST(1), ST(0)
physicalRuntime_007df1fe:
    FXCH ST(2)
physicalRuntime_007df200:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_007df204:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_007df208:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_007df20c:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_007df210:
    FXCH ST(3)
physicalRuntime_007df212:
    FXCH ST(4)
physicalRuntime_007df214:
    FXCH ST(2)
physicalRuntime_007df216:
    FXCH ST(1)
physicalRuntime_007df218:
    FXCH ST(4)
physicalRuntime_007df21a:
    FXCH ST(4)
physicalRuntime_007df21c:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_007df220:
    MOV ESI,0x1
physicalRuntime_007df225:
    FXCH ST(3)
physicalRuntime_007df227:
    FSTP dword ptr [ESP]
physicalRuntime_007df22a:
    FXCH ST(2)
physicalRuntime_007df22c:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_007df230:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_007df234:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_007df238:
    FMUL st(0), ST(1)
physicalRuntime_007df23a:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_007df23e:
    FMUL st(0), ST(2)
physicalRuntime_007df240:
    FSUBP ST(4), ST(0)
physicalRuntime_007df242:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_007df246:
    FMULP ST(2), ST(0)
physicalRuntime_007df248:
    FXCH ST(2)
physicalRuntime_007df24a:
    FSUBRP ST(1), ST(0)
physicalRuntime_007df24c:
    FXCH ST(1)
physicalRuntime_007df24e:
    FSUBR dword ptr [ESP + 0x2c]
physicalRuntime_007df252:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_007df256:
    FXCH ST(1)
physicalRuntime_007df258:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_007df25c:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_007df260:
    JMP physicalRuntime_007df270
physicalRuntime_007df262:
    FSTP ST(1)
physicalRuntime_007df264:
    FSTP ST(2)
physicalRuntime_007df266:
    FSTP ST(1)
physicalRuntime_007df268:
    FSTP ST(1)
physicalRuntime_007df26a:
    FSTP ST(1)
physicalRuntime_007df26c:
    FSTP ST(0)
physicalRuntime_007df26e:
    FSTP ST(0)
physicalRuntime_007df270:
    CMP EBX,0x3
physicalRuntime_007df273:
    JL physicalRuntime_007deee3
physicalRuntime_007df279:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_007df27d:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_007df281:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_007df285:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_007df289:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_007df28d:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_007df291:
    JMP physicalRuntime_007df2bc
physicalRuntime_007df293:
    FSTP ST(4)
physicalRuntime_007df295:
    FSTP ST(0)
physicalRuntime_007df297:
    FSTP ST(1)
physicalRuntime_007df299:
    FSTP ST(2)
physicalRuntime_007df29b:
    FSTP ST(1)
physicalRuntime_007df29d:
    XOR ESI,ESI
physicalRuntime_007df29f:
    FLDZ
physicalRuntime_007df2a1:
    FLDZ
physicalRuntime_007df2a3:
    FSTP dword ptr [ESP]
physicalRuntime_007df2a6:
    FLDZ
physicalRuntime_007df2a8:
    FLDZ
physicalRuntime_007df2aa:
    FLDZ
physicalRuntime_007df2ac:
    FLDZ
physicalRuntime_007df2ae:
    FXCH ST(5)
physicalRuntime_007df2b0:
    FXCH ST(3)
physicalRuntime_007df2b2:
    FXCH ST(2)
physicalRuntime_007df2b4:
    FXCH ST(3)
physicalRuntime_007df2b6:
    FXCH ST(1)
physicalRuntime_007df2b8:
    FXCH ST(4)
physicalRuntime_007df2ba:
    FXCH ST(1)
physicalRuntime_007df2bc:
    TEST ESI,ESI
physicalRuntime_007df2be:
    JZ physicalRuntime_007df79c
physicalRuntime_007df2c4:
    MOV EDX,dword ptr [ESP + 0xc4]
physicalRuntime_007df2cb:
    FCOM dword ptr [EDX]
physicalRuntime_007df2cd:
    FNSTSW AX
physicalRuntime_007df2cf:
    SAHF
physicalRuntime_007df2d0:
    JNC physicalRuntime_007df7ad
physicalRuntime_007df2d6:
    MOV EDX,dword ptr [ESP + 0xc4]
physicalRuntime_007df2dd:
    MOV ECX,dword ptr [ESP + 0xbc]
physicalRuntime_007df2e4:
    MOV EAX,dword ptr [ESP + 0xbc]
physicalRuntime_007df2eb:
    FSTP dword ptr [EDX]
physicalRuntime_007df2ed:
    MOV EBX,dword ptr [ESP + 0xbc]
physicalRuntime_007df2f4:
    MOV EBP,dword ptr [ESP + 0xc0]
physicalRuntime_007df2fb:
    FXCH ST(4)
physicalRuntime_007df2fd:
    FSTP dword ptr [ECX]
physicalRuntime_007df2ff:
    MOV ESI,dword ptr [ESP + 0xc0]
physicalRuntime_007df306:
    MOV EDI,dword ptr [ESP + 0xc0]
physicalRuntime_007df30d:
    FXCH ST(2)
physicalRuntime_007df30f:
    FSTP dword ptr [EAX + 0x4]
physicalRuntime_007df312:
    MOV EAX,0x1
physicalRuntime_007df317:
    FSTP dword ptr [EBX + 0x8]
physicalRuntime_007df31a:
    FSTP dword ptr [EBP]
physicalRuntime_007df31d:
    FLD dword ptr [ESP]
physicalRuntime_007df320:
    FSTP dword ptr [ESI + 0x4]
physicalRuntime_007df323:
    FSTP dword ptr [EDI + 0x8]
physicalRuntime_007df326:
    ADD ESP,0xa0
physicalRuntime_007df32c:
    POP EBX
physicalRuntime_007df32d:
    POP EBP
physicalRuntime_007df32e:
    POP ESI
physicalRuntime_007df32f:
    POP EDI
physicalRuntime_007df330:
    RET 0x18
physicalRuntime_007df333:
    FSTP ST(4)
physicalRuntime_007df335:
    FSTP ST(1)
physicalRuntime_007df337:
    FSTP ST(1)
physicalRuntime_007df339:
    FSTP ST(0)
physicalRuntime_007df33b:
    XOR EAX,EAX
physicalRuntime_007df33d:
    XOR EBX,EBX
physicalRuntime_007df33f:
    XOR ESI,ESI
physicalRuntime_007df341:
    MOV dword ptr [ESP + 0x70],EAX
physicalRuntime_007df345:
    MOV dword ptr [ESP + 0x74],EBX
physicalRuntime_007df349:
    MOV dword ptr [ESP + 0x78],ESI
physicalRuntime_007df34d:
    JMP physicalRuntime_007dea76
physicalRuntime_007df352:
    FSTP ST(4)
physicalRuntime_007df354:
    FSTP ST(1)
physicalRuntime_007df356:
    FSTP ST(1)
physicalRuntime_007df358:
    FSTP ST(0)
physicalRuntime_007df35a:
    XOR EAX,EAX
physicalRuntime_007df35c:
    XOR EBX,EBX
physicalRuntime_007df35e:
    XOR ESI,ESI
physicalRuntime_007df360:
    MOV dword ptr [ESP + 0x7c],EAX
physicalRuntime_007df364:
    MOV dword ptr [ESP + 0x80],EBX
physicalRuntime_007df36b:
    MOV dword ptr [ESP + 0x84],ESI
physicalRuntime_007df372:
    JMP physicalRuntime_007de9df
physicalRuntime_007df377:
    FSTP ST(4)
physicalRuntime_007df379:
    FSTP ST(1)
physicalRuntime_007df37b:
    FSTP ST(1)
physicalRuntime_007df37d:
    FSTP ST(2)
physicalRuntime_007df37f:
    XOR EAX,EAX
physicalRuntime_007df381:
    XOR EBX,EBX
physicalRuntime_007df383:
    XOR ESI,ESI
physicalRuntime_007df385:
    MOV dword ptr [ESP + 0x88],EAX
physicalRuntime_007df38c:
    MOV dword ptr [ESP + 0x8c],EBX
physicalRuntime_007df393:
    MOV dword ptr [ESP + 0x90],ESI
physicalRuntime_007df39a:
    FXCH ST(1)
physicalRuntime_007df39c:
    JMP physicalRuntime_007de93f
physicalRuntime_007df3a1:
    FSTP ST(3)
physicalRuntime_007df3a3:
    FSTP ST(1)
physicalRuntime_007df3a5:
    FCOM ST(1)
physicalRuntime_007df3a7:
    FNSTSW AX
physicalRuntime_007df3a9:
    SAHF
physicalRuntime_007df3aa:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_007df3ae:
    JBE physicalRuntime_007df3e9
physicalRuntime_007df3b0:
    FSTP ST(2)
physicalRuntime_007df3b2:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_007df3b6:
    FCHS
physicalRuntime_007df3b8:
    FCOMPP
physicalRuntime_007df3ba:
    FNSTSW AX
physicalRuntime_007df3bc:
    SAHF
physicalRuntime_007df3bd:
    JBE physicalRuntime_007dee8a
physicalRuntime_007df3c3:
    FSTP ST(1)
physicalRuntime_007df3c5:
    XOR ESI,ESI
physicalRuntime_007df3c7:
    FLDZ
physicalRuntime_007df3c9:
    FLDZ
physicalRuntime_007df3cb:
    FSTP dword ptr [ESP]
physicalRuntime_007df3ce:
    FLDZ
physicalRuntime_007df3d0:
    FLDZ
physicalRuntime_007df3d2:
    FLDZ
physicalRuntime_007df3d4:
    FLDZ
physicalRuntime_007df3d6:
    FXCH ST(5)
physicalRuntime_007df3d8:
    FXCH ST(3)
physicalRuntime_007df3da:
    FXCH ST(2)
physicalRuntime_007df3dc:
    FXCH ST(3)
physicalRuntime_007df3de:
    FXCH ST(1)
physicalRuntime_007df3e0:
    FXCH ST(4)
physicalRuntime_007df3e2:
    FXCH ST(1)
physicalRuntime_007df3e4:
    JMP physicalRuntime_007df2bc
physicalRuntime_007df3e9:
    FSTP ST(1)
physicalRuntime_007df3eb:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_007df3ef:
    FCHS
physicalRuntime_007df3f1:
    FCOMP ST(2)
physicalRuntime_007df3f3:
    FXCH ST(1)
physicalRuntime_007df3f5:
    FSTP ST(0)
physicalRuntime_007df3f7:
    FNSTSW AX
physicalRuntime_007df3f9:
    SAHF
physicalRuntime_007df3fa:
    JBE physicalRuntime_007dee8a
physicalRuntime_007df400:
    FSTP ST(1)
physicalRuntime_007df402:
    XOR ESI,ESI
physicalRuntime_007df404:
    FLDZ
physicalRuntime_007df406:
    FLDZ
physicalRuntime_007df408:
    FSTP dword ptr [ESP]
physicalRuntime_007df40b:
    FLDZ
physicalRuntime_007df40d:
    FLDZ
physicalRuntime_007df40f:
    FLDZ
physicalRuntime_007df411:
    FLDZ
physicalRuntime_007df413:
    FXCH ST(5)
physicalRuntime_007df415:
    FXCH ST(3)
physicalRuntime_007df417:
    FXCH ST(2)
physicalRuntime_007df419:
    FXCH ST(3)
physicalRuntime_007df41b:
    FXCH ST(1)
physicalRuntime_007df41d:
    FXCH ST(4)
physicalRuntime_007df41f:
    FXCH ST(1)
physicalRuntime_007df421:
    JMP physicalRuntime_007df2bc
physicalRuntime_007df426:
    FXCH ST(1)
physicalRuntime_007df428:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_007df42c:
    FLD ST(4)
physicalRuntime_007df42e:
    FCHS
physicalRuntime_007df430:
    FXCH ST(4)
physicalRuntime_007df432:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_007df436:
    FXCH ST(2)
physicalRuntime_007df438:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_007df43c:
    FXCH ST(1)
physicalRuntime_007df43e:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_007df442:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_007df446:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_007df44a:
    FLD ST(0)
physicalRuntime_007df44c:
    FXCH ST(1)
physicalRuntime_007df44e:
    FCHS
physicalRuntime_007df450:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_007df454:
    FMUL ST(2), ST(0)
physicalRuntime_007df456:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_007df45a:
    FMUL ST(4), ST(0)
physicalRuntime_007df45c:
    FXCH ST(4)
physicalRuntime_007df45e:
    FADDP ST(3), ST(0)
physicalRuntime_007df460:
    FXCH ST(2)
physicalRuntime_007df462:
    FST dword ptr [ESP + 0x10]
physicalRuntime_007df466:
    FMUL st(0), ST(0)
physicalRuntime_007df468:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_007df46c:
    FMUL ST(5), ST(0)
physicalRuntime_007df46e:
    FMULP ST(2), ST(0)
physicalRuntime_007df470:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_007df474:
    FLD ST(0)
physicalRuntime_007df476:
    FCHS
physicalRuntime_007df478:
    FMULP ST(4), ST(0)
physicalRuntime_007df47a:
    FXCH ST(3)
physicalRuntime_007df47c:
    FADDP ST(5), ST(0)
physicalRuntime_007df47e:
    FXCH ST(3)
physicalRuntime_007df480:
    FMULP ST(2), ST(0)
physicalRuntime_007df482:
    FADDP ST(1), ST(0)
physicalRuntime_007df484:
    FLD ST(2)
physicalRuntime_007df486:
    FMUL st(0), ST(0)
physicalRuntime_007df488:
    FXCH ST(1)
physicalRuntime_007df48a:
    FST dword ptr [ESP + 0x24]
physicalRuntime_007df48e:
    FXCH ST(1)
physicalRuntime_007df490:
    FADDP ST(2), ST(0)
physicalRuntime_007df492:
    FMUL st(0), ST(0)
physicalRuntime_007df494:
    FADDP ST(1), ST(0)
physicalRuntime_007df496:
    FSQRT
physicalRuntime_007df498:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_007df49c:
    FCOMP dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df4a2:
    FNSTSW AX
physicalRuntime_007df4a4:
    SAHF
physicalRuntime_007df4a5:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_007df4a9:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_007df4ad:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_007df4b1:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_007df4b5:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_007df4b9:
    JZ physicalRuntime_007df4e2
physicalRuntime_007df4bb:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_007df4bf:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_007df4c3:
    FDIV ST(1), ST(0)
physicalRuntime_007df4c5:
    FDIV ST(7), ST(0)
physicalRuntime_007df4c7:
    FXCH ST(1)
physicalRuntime_007df4c9:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_007df4cd:
    FXCH ST(6)
physicalRuntime_007df4cf:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_007df4d3:
    FXCH ST(5)
physicalRuntime_007df4d5:
    FDIVR dword ptr [ESP + 0x24]
physicalRuntime_007df4d9:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_007df4dd:
    JMP physicalRuntime_007df21a
physicalRuntime_007df4e2:
    FSTP ST(5)
physicalRuntime_007df4e4:
    FLD dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df4ea:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_007df4ee:
    FLD dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df4f4:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_007df4f8:
    FLD dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df4fe:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_007df502:
    JMP physicalRuntime_007df21a
physicalRuntime_007df507:
    FSTP ST(4)
physicalRuntime_007df509:
    FSTP ST(4)
physicalRuntime_007df50b:
    FLD dword ptr [physicalRuntimeConstant00925dec]
physicalRuntime_007df511:
    JMP physicalRuntime_007df041
physicalRuntime_007df516:
    MOV EDX,dword ptr [ESP + 0xb8]
physicalRuntime_007df51d:
    FLD dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df523:
    FCOMP dword ptr [EDX + 0x4c]
physicalRuntime_007df526:
    FNSTSW AX
physicalRuntime_007df528:
    SAHF
physicalRuntime_007df529:
    JNZ physicalRuntime_007de7f8
physicalRuntime_007df52f:
    MOV EDX,dword ptr [ESP + 0xb8]
physicalRuntime_007df536:
    FLD dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df53c:
    FCOMP dword ptr [EDX + 0x50]
physicalRuntime_007df53f:
    FNSTSW AX
physicalRuntime_007df541:
    SAHF
physicalRuntime_007df542:
    JNZ physicalRuntime_007de7f8
physicalRuntime_007df548:
    MOV EDX,dword ptr [ESP + 0xb8]
physicalRuntime_007df54f:
    LEA ECX,[EDX + 0x24]
physicalRuntime_007df552:
    FLD dword ptr [ECX]
physicalRuntime_007df554:
    FST dword ptr [ESP + 0x38]
physicalRuntime_007df558:
    FLD dword ptr [EBP + 0x14]
physicalRuntime_007df55b:
    FSUBP ST(1), ST(0)
physicalRuntime_007df55d:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_007df561:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_007df564:
    FST dword ptr [ESP + 0x34]
physicalRuntime_007df568:
    FLD dword ptr [EBP + 0x18]
physicalRuntime_007df56b:
    FSUBP ST(1), ST(0)
physicalRuntime_007df56d:
    FST dword ptr [ESP + 0x24]
physicalRuntime_007df571:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_007df574:
    FLD dword ptr [EBP + 0x1c]
physicalRuntime_007df577:
    FSUBR st(0), ST(1)
physicalRuntime_007df579:
    FST dword ptr [ESP + 0x20]
physicalRuntime_007df57d:
    FLD dword ptr [EBP + 0xc]
physicalRuntime_007df580:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_007df583:
    FLD ST(0)
physicalRuntime_007df585:
    FMULP ST(6), ST(0)
physicalRuntime_007df587:
    FLD ST(1)
physicalRuntime_007df589:
    FMULP ST(5), ST(0)
physicalRuntime_007df58b:
    FXCH ST(4)
physicalRuntime_007df58d:
    FADDP ST(5), ST(0)
physicalRuntime_007df58f:
    FLD dword ptr [EBP + 0x10]
physicalRuntime_007df592:
    FLD ST(0)
physicalRuntime_007df594:
    FMULP ST(3), ST(0)
physicalRuntime_007df596:
    FXCH ST(2)
physicalRuntime_007df598:
    FADDP ST(5), ST(0)
physicalRuntime_007df59a:
    FXCH ST(4)
physicalRuntime_007df59c:
    FST dword ptr [ESP + 0x28]
physicalRuntime_007df5a0:
    FLD ST(0)
physicalRuntime_007df5a2:
    FABS
physicalRuntime_007df5a4:
    FLD dword ptr [EDX + 0x60]
physicalRuntime_007df5a7:
    FXCH ST(1)
physicalRuntime_007df5a9:
    FCOMP ST(1)
physicalRuntime_007df5ab:
    FNSTSW AX
physicalRuntime_007df5ad:
    SAHF
physicalRuntime_007df5ae:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_007df5b2:
    JA physicalRuntime_007df65e
physicalRuntime_007df5b8:
    FXCH ST(5)
physicalRuntime_007df5ba:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_007df5be:
    MOV EDX,dword ptr [ESP + 0xb8]
physicalRuntime_007df5c5:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_007df5c9:
    FMUL st(0), ST(0)
physicalRuntime_007df5cb:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_007df5cf:
    FMUL st(0), ST(0)
physicalRuntime_007df5d1:
    FADDP ST(1), ST(0)
physicalRuntime_007df5d3:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_007df5d7:
    FMUL st(0), ST(0)
physicalRuntime_007df5d9:
    FADDP ST(1), ST(0)
physicalRuntime_007df5db:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_007df5df:
    FMUL st(0), ST(0)
physicalRuntime_007df5e1:
    FSUBP ST(1), ST(0)
physicalRuntime_007df5e3:
    FLD dword ptr [physicalRuntimeConstant00925de0]
physicalRuntime_007df5e9:
    FCOM ST(1)
physicalRuntime_007df5eb:
    FNSTSW AX
physicalRuntime_007df5ed:
    SAHF
physicalRuntime_007df5ee:
    JBE physicalRuntime_007df5f2
physicalRuntime_007df5f0:
    FST ST(1)
physicalRuntime_007df5f2:
    FLD dword ptr [EDX + 0x64]
physicalRuntime_007df5f5:
    FADD dword ptr [EBP + 0x48]
physicalRuntime_007df5f8:
    FSUBP ST(2), ST(0)
physicalRuntime_007df5fa:
    FCOMP ST(1)
physicalRuntime_007df5fc:
    FNSTSW AX
physicalRuntime_007df5fe:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_007df602:
    SAHF
physicalRuntime_007df603:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_007df607:
    JC physicalRuntime_007df630
physicalRuntime_007df609:
    FLD dword ptr [physicalRuntimeConstant00925de4]
physicalRuntime_007df60f:
    FMUL dword ptr [EBP + 0x44]
physicalRuntime_007df612:
    FMUL dword ptr [ESP + 0x30]
physicalRuntime_007df616:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_007df61a:
    FCOMPP
physicalRuntime_007df61c:
    FNSTSW AX
physicalRuntime_007df61e:
    SAHF
physicalRuntime_007df61f:
    JA physicalRuntime_007df630
physicalRuntime_007df621:
    MOV EAX,dword ptr [ESP + 0xb8]
physicalRuntime_007df628:
    LEA EDX,[EAX + 0x30]
physicalRuntime_007df62b:
    JMP physicalRuntime_007de8ab
physicalRuntime_007df630:
    FSTP ST(4)
physicalRuntime_007df632:
    FSTP ST(0)
physicalRuntime_007df634:
    FSTP ST(1)
physicalRuntime_007df636:
    FSTP ST(2)
physicalRuntime_007df638:
    FSTP ST(1)
physicalRuntime_007df63a:
    XOR ESI,ESI
physicalRuntime_007df63c:
    FLDZ
physicalRuntime_007df63e:
    FLDZ
physicalRuntime_007df640:
    FSTP dword ptr [ESP]
physicalRuntime_007df643:
    FLDZ
physicalRuntime_007df645:
    FLDZ
physicalRuntime_007df647:
    FLDZ
physicalRuntime_007df649:
    FLDZ
physicalRuntime_007df64b:
    FXCH ST(5)
physicalRuntime_007df64d:
    FXCH ST(3)
physicalRuntime_007df64f:
    FXCH ST(2)
physicalRuntime_007df651:
    FXCH ST(3)
physicalRuntime_007df653:
    FXCH ST(1)
physicalRuntime_007df655:
    FXCH ST(4)
physicalRuntime_007df657:
    FXCH ST(1)
physicalRuntime_007df659:
    JMP physicalRuntime_007df2bc
physicalRuntime_007df65e:
    FSTP ST(2)
physicalRuntime_007df660:
    FSTP ST(1)
physicalRuntime_007df662:
    FSTP ST(1)
physicalRuntime_007df664:
    FSTP ST(0)
physicalRuntime_007df666:
    FSTP ST(0)
physicalRuntime_007df668:
    XOR ESI,ESI
physicalRuntime_007df66a:
    FLDZ
physicalRuntime_007df66c:
    FLDZ
physicalRuntime_007df66e:
    FSTP dword ptr [ESP]
physicalRuntime_007df671:
    FLDZ
physicalRuntime_007df673:
    FLDZ
physicalRuntime_007df675:
    FLDZ
physicalRuntime_007df677:
    FLDZ
physicalRuntime_007df679:
    FXCH ST(5)
physicalRuntime_007df67b:
    FXCH ST(3)
physicalRuntime_007df67d:
    FXCH ST(2)
physicalRuntime_007df67f:
    FXCH ST(3)
physicalRuntime_007df681:
    FXCH ST(1)
physicalRuntime_007df683:
    FXCH ST(4)
physicalRuntime_007df685:
    FXCH ST(1)
physicalRuntime_007df687:
    JMP physicalRuntime_007df2bc
physicalRuntime_007df68c:
    LEA EDX,[ESI + ESI*0x1]
physicalRuntime_007df68f:
    ADD EDX,EDX
physicalRuntime_007df691:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_007df694:
    ADD EAX,EDX
physicalRuntime_007df696:
    MOV EDX,dword ptr [EBX + 0x84]
physicalRuntime_007df69c:
    ADD ESI,ESI
physicalRuntime_007df69e:
    ADD ESI,ESI
physicalRuntime_007df6a0:
    LEA ECX,[ESI + ESI*0x1]
physicalRuntime_007df6a3:
    ADD ECX,ECX
physicalRuntime_007df6a5:
    ADD ECX,ECX
physicalRuntime_007df6a7:
    SUB ECX,ESI
physicalRuntime_007df6a9:
    MOV EBP,dword ptr [EBX + 0x8c]
physicalRuntime_007df6af:
    MOV EDI,dword ptr [EDX + EAX*0x1]
physicalRuntime_007df6b2:
    MOV ESI,dword ptr [EBX + 0x7c]
physicalRuntime_007df6b5:
    MOV dword ptr [ESP + 0x64],EBP
physicalRuntime_007df6b9:
    ADD EDI,EDI
physicalRuntime_007df6bb:
    ADD EDI,EDI
physicalRuntime_007df6bd:
    LEA EBX,[EDI + EDI*0x1]
physicalRuntime_007df6c0:
    ADD EBX,EDI
physicalRuntime_007df6c2:
    MOV EDI,dword ptr [EDX + EAX*0x1 + 0x4]
physicalRuntime_007df6c6:
    MOV dword ptr [ESP + 0x68],EBX
physicalRuntime_007df6ca:
    ADD EDI,EDI
physicalRuntime_007df6cc:
    ADD EDI,EDI
physicalRuntime_007df6ce:
    LEA EBX,[EDI + EDI*0x1]
physicalRuntime_007df6d1:
    ADD EBX,EDI
physicalRuntime_007df6d3:
    MOV EDX,dword ptr [EDX + EAX*0x1 + 0x8]
physicalRuntime_007df6d7:
    ADD EDX,EDX
physicalRuntime_007df6d9:
    ADD EDX,EDX
physicalRuntime_007df6db:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_007df6de:
    ADD EAX,EDX
physicalRuntime_007df6e0:
    MOV EDX,dword ptr [EBP + ECX*0x1 + 0x18]
physicalRuntime_007df6e4:
    MOV EDI,dword ptr [ESP + 0x68]
physicalRuntime_007df6e8:
    FLD dword ptr [EBP + ECX*0x1 + 0x18]
physicalRuntime_007df6ec:
    MOV EBP,dword ptr [ESP + 0xb4]
physicalRuntime_007df6f3:
    FSQRT
physicalRuntime_007df6f5:
    MOV dword ptr [ESP + 0x6c],EDX
physicalRuntime_007df6f9:
    MOV EDX,dword ptr [EDI + ESI*0x1]
physicalRuntime_007df6fc:
    FLD dword ptr [EDI + ESI*0x1]
physicalRuntime_007df6ff:
    MOV dword ptr [EBP + 0x20],EDX
physicalRuntime_007df702:
    MOV EDX,dword ptr [EDI + ESI*0x1 + 0x4]
physicalRuntime_007df706:
    FLD dword ptr [EDI + ESI*0x1 + 0x4]
physicalRuntime_007df70a:
    MOV dword ptr [EBP + 0x24],EDX
physicalRuntime_007df70d:
    MOV EDX,dword ptr [EDI + ESI*0x1 + 0x8]
physicalRuntime_007df711:
    FLD dword ptr [EDI + ESI*0x1 + 0x8]
physicalRuntime_007df715:
    MOV dword ptr [EBP + 0x28],EDX
physicalRuntime_007df718:
    MOV EDX,dword ptr [EBX + ESI*0x1]
physicalRuntime_007df71b:
    MOV dword ptr [EBP + 0x2c],EDX
physicalRuntime_007df71e:
    MOV EDX,dword ptr [EBX + ESI*0x1 + 0x4]
physicalRuntime_007df722:
    MOV dword ptr [EBP + 0x30],EDX
physicalRuntime_007df725:
    MOV EDX,dword ptr [EBX + ESI*0x1 + 0x8]
physicalRuntime_007df729:
    MOV dword ptr [EBP + 0x34],EDX
physicalRuntime_007df72c:
    MOV EDX,dword ptr [EAX + ESI*0x1]
physicalRuntime_007df72f:
    MOV dword ptr [EBP + 0x38],EDX
physicalRuntime_007df732:
    MOV EDX,dword ptr [EAX + ESI*0x1 + 0x4]
physicalRuntime_007df736:
    MOV dword ptr [EBP + 0x3c],EDX
physicalRuntime_007df739:
    MOV EAX,dword ptr [EAX + ESI*0x1 + 0x8]
physicalRuntime_007df73d:
    MOV EDX,dword ptr [ESP + 0x64]
physicalRuntime_007df741:
    MOV dword ptr [EBP + 0x40],EAX
physicalRuntime_007df744:
    MOV EAX,dword ptr [EDX + ECX*0x1 + 0xc]
physicalRuntime_007df748:
    MOV dword ptr [EBP + 0x14],EAX
physicalRuntime_007df74b:
    MOV EAX,dword ptr [EDX + ECX*0x1 + 0x10]
physicalRuntime_007df74f:
    MOV dword ptr [EBP + 0x18],EAX
physicalRuntime_007df752:
    MOV EAX,dword ptr [EDX + ECX*0x1 + 0x14]
physicalRuntime_007df756:
    MOV dword ptr [EBP + 0x1c],EAX
physicalRuntime_007df759:
    MOV EAX,dword ptr [ESP + 0x6c]
physicalRuntime_007df75d:
    MOV dword ptr [EBP + 0x48],EAX
physicalRuntime_007df760:
    FXCH ST(3)
physicalRuntime_007df762:
    FSTP dword ptr [EBP + 0x44]
physicalRuntime_007df765:
    FXCH ST(1)
physicalRuntime_007df767:
    FMUL dword ptr [EBP + 0x8]
physicalRuntime_007df76a:
    FXCH ST(1)
physicalRuntime_007df76c:
    FMUL dword ptr [EBP + 0xc]
physicalRuntime_007df76f:
    FADDP ST(1), ST(0)
physicalRuntime_007df771:
    FXCH ST(1)
physicalRuntime_007df773:
    FMUL dword ptr [EBP + 0x10]
physicalRuntime_007df776:
    FADDP ST(1), ST(0)
physicalRuntime_007df778:
    FCHS
physicalRuntime_007df77a:
    FSTP dword ptr [EBP + 0x4c]
physicalRuntime_007df77d:
    MOV dword ptr [EBP + 0x4],0x1
physicalRuntime_007df784:
    JMP physicalRuntime_007de7df
physicalRuntime_007df789:
    FSTP ST(0)
physicalRuntime_007df78b:
    FSTP ST(2)
physicalRuntime_007df78d:
    FSTP ST(1)
physicalRuntime_007df78f:
    FSTP ST(1)
physicalRuntime_007df791:
    FSTP ST(1)
physicalRuntime_007df793:
    FSTP ST(0)
physicalRuntime_007df795:
    FSTP ST(0)
physicalRuntime_007df797:
    JMP physicalRuntime_007df270
physicalRuntime_007df79c:
    FSTP ST(0)
physicalRuntime_007df79e:
    FSTP ST(1)
physicalRuntime_007df7a0:
    FSTP ST(3)
physicalRuntime_007df7a2:
    FSTP ST(1)
physicalRuntime_007df7a4:
    FSTP ST(0)
physicalRuntime_007df7a6:
    FSTP ST(0)
physicalRuntime_007df7a8:
    JMP physicalRuntime_007de7c0
physicalRuntime_007df7ad:
    FSTP ST(0)
physicalRuntime_007df7af:
    FSTP ST(1)
physicalRuntime_007df7b1:
    FSTP ST(3)
physicalRuntime_007df7b3:
    FSTP ST(1)
physicalRuntime_007df7b5:
    FSTP ST(0)
physicalRuntime_007df7b7:
    FSTP ST(0)
physicalRuntime_007df7b9:
    JMP physicalRuntime_007de7c0
