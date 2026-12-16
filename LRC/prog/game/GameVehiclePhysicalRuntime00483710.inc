//Complete original00483710; recovery\native\output\garage_physical_lifecycle_tables\function_00483710.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00483710:
    PUSH EDI
physicalRuntime_00483711:
    PUSH ESI
physicalRuntime_00483712:
    PUSH EBP
physicalRuntime_00483713:
    PUSH EBX
physicalRuntime_00483714:
    SUB ESP,0x54
physicalRuntime_00483717:
    MOV EBP,ECX
physicalRuntime_00483719:
    MOV EBX,dword ptr [ESP + 0x68]
physicalRuntime_0048371d:
    MOV EDX,dword ptr [ESP + 0x80]
physicalRuntime_00483724:
    MOV ESI,dword ptr [ESP + 0x84]
physicalRuntime_0048372b:
    MOV EDI,dword ptr [ESP + 0xa4]
physicalRuntime_00483732:
    XOR ECX,ECX
physicalRuntime_00483734:
    FLD dword ptr [EDI]
physicalRuntime_00483736:
    FST dword ptr [ESP + 0xc]
physicalRuntime_0048373a:
    FLD dword ptr [ESI]
physicalRuntime_0048373c:
    FMUL ST(1), ST(0)
physicalRuntime_0048373e:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_00483742:
    FLD dword ptr [EDI + 0x4]
physicalRuntime_00483745:
    FST dword ptr [ESP + 0x10]
physicalRuntime_00483749:
    FLD dword ptr [ESI + 0x4]
physicalRuntime_0048374c:
    FMUL ST(1), ST(0)
physicalRuntime_0048374e:
    FXCH ST(1)
physicalRuntime_00483750:
    FADDP ST(2), ST(0)
physicalRuntime_00483752:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_00483756:
    FLD dword ptr [EDI + 0x8]
physicalRuntime_00483759:
    FST dword ptr [ESP + 0x20]
physicalRuntime_0048375d:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_00483760:
    FMUL ST(1), ST(0)
physicalRuntime_00483762:
    FXCH ST(1)
physicalRuntime_00483764:
    FADDP ST(2), ST(0)
physicalRuntime_00483766:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0048376a:
    FST dword ptr [ESP + 0x8]
physicalRuntime_0048376e:
    FCOMP dword ptr [physicalRuntimeConstant008faafc]
physicalRuntime_00483774:
    FNSTSW AX
physicalRuntime_00483776:
    SAHF
physicalRuntime_00483777:
    JNC physicalRuntime_00483aa6
physicalRuntime_0048377d:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_00483781:
    MOV EAX,dword ptr [ESP + 0x7c]
physicalRuntime_00483785:
    MOV ECX,EBP
physicalRuntime_00483787:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0048378b:
    FMUL st(0), ST(1)
physicalRuntime_0048378d:
    FST dword ptr [ESP + 0x14]
physicalRuntime_00483791:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_00483795:
    FMUL st(0), ST(2)
physicalRuntime_00483797:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_0048379b:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0048379f:
    FMUL st(0), ST(3)
physicalRuntime_004837a1:
    FST dword ptr [ESP + 0x18]
physicalRuntime_004837a5:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004837a9:
    FSUBRP ST(3), ST(0)
physicalRuntime_004837ab:
    FXCH ST(2)
physicalRuntime_004837ad:
    FST dword ptr [ESP + 0xc]
physicalRuntime_004837b1:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004837b5:
    FSUBRP ST(2), ST(0)
physicalRuntime_004837b7:
    FXCH ST(1)
physicalRuntime_004837b9:
    FST dword ptr [ESP + 0x10]
physicalRuntime_004837bd:
    FXCH ST(1)
physicalRuntime_004837bf:
    FMUL st(0), ST(0)
physicalRuntime_004837c1:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004837c5:
    FSUBRP ST(3), ST(0)
physicalRuntime_004837c7:
    FXCH ST(1)
physicalRuntime_004837c9:
    FMUL st(0), ST(0)
physicalRuntime_004837cb:
    FXCH ST(2)
physicalRuntime_004837cd:
    FST dword ptr [ESP + 0x20]
physicalRuntime_004837d1:
    FXCH ST(2)
physicalRuntime_004837d3:
    FADDP ST(1), ST(0)
physicalRuntime_004837d5:
    FXCH ST(1)
physicalRuntime_004837d7:
    FMUL st(0), ST(0)
physicalRuntime_004837d9:
    FADDP ST(1), ST(0)
physicalRuntime_004837db:
    FSQRT
physicalRuntime_004837dd:
    FST dword ptr [ESP + 0x4]
physicalRuntime_004837e1:
    FLD dword ptr [EAX]
physicalRuntime_004837e3:
    FADD dword ptr [EDX]
physicalRuntime_004837e5:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_004837e8:
    FADD dword ptr [EDX + 0x4]
physicalRuntime_004837eb:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_004837ee:
    FADD dword ptr [EDX + 0x8]
physicalRuntime_004837f1:
    FXCH ST(2)
physicalRuntime_004837f3:
    FDIV dword ptr [physicalRuntimeConstant008fab00]
physicalRuntime_004837f9:
    FXCH ST(1)
physicalRuntime_004837fb:
    FDIV dword ptr [physicalRuntimeConstant008fab00]
physicalRuntime_00483801:
    FXCH ST(2)
physicalRuntime_00483803:
    FDIV dword ptr [physicalRuntimeConstant008fab00]
physicalRuntime_00483809:
    FXCH ST(1)
physicalRuntime_0048380b:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_0048380f:
    FXCH ST(1)
physicalRuntime_00483811:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_00483815:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_00483819:
    ADD ESP,-0x10
physicalRuntime_0048381c:
    LEA EDX,[ESP + 0x40]
physicalRuntime_00483820:
    FXCH ST(1)
physicalRuntime_00483822:
    FSTP dword ptr [ESP]
physicalRuntime_00483825:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_00483829:
    MOV dword ptr [ESP + 0x8],EDI
physicalRuntime_0048382d:
    MOV dword ptr [ESP + 0xc],EDX
physicalRuntime_00483831:
    CALL Native00483aec
physicalRuntime_00483836:
    MOV EAX,dword ptr [ESP + 0x70]
physicalRuntime_0048383a:
    MOV ECX,dword ptr [EAX + 0x228]
physicalRuntime_00483840:
    MOV EDX,dword ptr [EBP + 0x228]
physicalRuntime_00483846:
    CALL physicalRuntimeDependency006b7cd8
physicalRuntime_0048384b:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0048384e:
    MOV EDX,dword ptr [ESP + 0xa0]
physicalRuntime_00483855:
    FSTP dword ptr [ESP]
physicalRuntime_00483858:
    FLD dword ptr [physicalRuntimeConstant008fab04]
physicalRuntime_0048385e:
    FADD dword ptr [EAX + 0x4]
physicalRuntime_00483861:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_00483865:
    FMUL st(0), ST(1)
physicalRuntime_00483867:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0048386b:
    FMUL st(0), ST(2)
physicalRuntime_0048386d:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_00483871:
    FMULP ST(3), ST(0)
physicalRuntime_00483873:
    FXCH ST(1)
physicalRuntime_00483875:
    FST dword ptr [ESP + 0x48]
physicalRuntime_00483879:
    FXCH ST(1)
physicalRuntime_0048387b:
    FST dword ptr [ESP + 0x4c]
physicalRuntime_0048387f:
    FXCH ST(2)
physicalRuntime_00483881:
    FST dword ptr [ESP + 0x50]
physicalRuntime_00483885:
    FLD dword ptr [EDX]
physicalRuntime_00483887:
    FMULP ST(2), ST(0)
physicalRuntime_00483889:
    FLD dword ptr [EDX + 0xc]
physicalRuntime_0048388c:
    FMULP ST(3), ST(0)
physicalRuntime_0048388e:
    FXCH ST(2)
physicalRuntime_00483890:
    FADDP ST(1), ST(0)
physicalRuntime_00483892:
    FLD dword ptr [EDX + 0x18]
physicalRuntime_00483895:
    FMULP ST(2), ST(0)
physicalRuntime_00483897:
    FADDP ST(1), ST(0)
physicalRuntime_00483899:
    FST dword ptr [ESP + 0x3c]
physicalRuntime_0048389d:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_004838a0:
    FMUL dword ptr [ESP + 0x48]
physicalRuntime_004838a4:
    FLD dword ptr [EDX + 0x10]
physicalRuntime_004838a7:
    FMUL dword ptr [ESP + 0x4c]
physicalRuntime_004838ab:
    FADDP ST(1), ST(0)
physicalRuntime_004838ad:
    FLD dword ptr [EDX + 0x1c]
physicalRuntime_004838b0:
    FMUL dword ptr [ESP + 0x50]
physicalRuntime_004838b4:
    FADDP ST(1), ST(0)
physicalRuntime_004838b6:
    FST dword ptr [ESP + 0x40]
physicalRuntime_004838ba:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_004838bd:
    FMUL dword ptr [ESP + 0x48]
physicalRuntime_004838c1:
    FLD dword ptr [EDX + 0x14]
physicalRuntime_004838c4:
    FMUL dword ptr [ESP + 0x4c]
physicalRuntime_004838c8:
    FADDP ST(1), ST(0)
physicalRuntime_004838ca:
    FLD dword ptr [EDX + 0x20]
physicalRuntime_004838cd:
    FMUL dword ptr [ESP + 0x50]
physicalRuntime_004838d1:
    FADDP ST(1), ST(0)
physicalRuntime_004838d3:
    FST dword ptr [ESP + 0x44]
physicalRuntime_004838d7:
    MOV ECX,dword ptr [EBP + 0x264]
physicalRuntime_004838dd:
    LEA EAX,[ECX + ECX*0x4]
physicalRuntime_004838e0:
    FLD dword ptr [physicalRuntimeConstant008fab08]
physicalRuntime_004838e6:
    FMUL ST(3), ST(0)
physicalRuntime_004838e8:
    FMUL ST(2), ST(0)
physicalRuntime_004838ea:
    FMULP ST(1), ST(0)
physicalRuntime_004838ec:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009312c8]
    MOV EBP,dword ptr [EDX]
    POP EDX
physicalRuntime_004838f2:
    FLD dword ptr [ESI]
physicalRuntime_004838f4:
    FMUL st(0), ST(3)
physicalRuntime_004838f6:
    FLD dword ptr [ESI + 0x4]
physicalRuntime_004838f9:
    FMUL st(0), ST(3)
physicalRuntime_004838fb:
    FADDP ST(1), ST(0)
physicalRuntime_004838fd:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_00483900:
    FMUL st(0), ST(2)
physicalRuntime_00483902:
    FADDP ST(1), ST(0)
physicalRuntime_00483904:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_00483908:
    FABS
physicalRuntime_0048390a:
    FLD dword ptr [EBP + EAX*0x4 + 0xc]
physicalRuntime_0048390e:
    FMUL dword ptr [ESP + 0x78]
physicalRuntime_00483912:
    FCOMPP
physicalRuntime_00483914:
    FNSTSW AX
physicalRuntime_00483916:
    SAHF
physicalRuntime_00483917:
    JC physicalRuntime_00483a4e
physicalRuntime_0048391d:
    FSTP ST(0)
physicalRuntime_0048391f:
    FSTP ST(0)
physicalRuntime_00483921:
    FSTP ST(0)
physicalRuntime_00483923:
    FSTP ST(0)
physicalRuntime_00483925:
    MOV EDX,dword ptr [ESP + 0xa0]
physicalRuntime_0048392c:
    FLD dword ptr [EDX]
physicalRuntime_0048392e:
    FMUL dword ptr [EDI]
physicalRuntime_00483930:
    FLD dword ptr [EDX + 0xc]
physicalRuntime_00483933:
    FMUL dword ptr [EDI + 0x4]
physicalRuntime_00483936:
    FADDP ST(1), ST(0)
physicalRuntime_00483938:
    FLD dword ptr [EDX + 0x18]
physicalRuntime_0048393b:
    FMUL dword ptr [EDI + 0x8]
physicalRuntime_0048393e:
    FADDP ST(1), ST(0)
physicalRuntime_00483940:
    FST dword ptr [ESP + 0x24]
physicalRuntime_00483944:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_00483947:
    FMUL dword ptr [EDI]
physicalRuntime_00483949:
    FLD dword ptr [EDX + 0x10]
physicalRuntime_0048394c:
    FMUL dword ptr [EDI + 0x4]
physicalRuntime_0048394f:
    FADDP ST(1), ST(0)
physicalRuntime_00483951:
    FLD dword ptr [EDX + 0x1c]
physicalRuntime_00483954:
    FMUL dword ptr [EDI + 0x8]
physicalRuntime_00483957:
    FADDP ST(1), ST(0)
physicalRuntime_00483959:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0048395d:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_00483960:
    FMUL dword ptr [EDI]
physicalRuntime_00483962:
    FLD dword ptr [EDX + 0x14]
physicalRuntime_00483965:
    FMUL dword ptr [EDI + 0x4]
physicalRuntime_00483968:
    FADDP ST(1), ST(0)
physicalRuntime_0048396a:
    FLD dword ptr [EDX + 0x20]
physicalRuntime_0048396d:
    FMUL dword ptr [EDI + 0x8]
physicalRuntime_00483970:
    FADDP ST(1), ST(0)
physicalRuntime_00483972:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_00483976:
    MOV ECX,dword ptr [ESP + 0x24]
physicalRuntime_0048397a:
    MOV dword ptr [EBX],ECX
physicalRuntime_0048397c:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_00483980:
    MOV EBP,dword ptr [ESP + 0x28]
physicalRuntime_00483984:
    FLD ST(0)
physicalRuntime_00483986:
    MOV dword ptr [EBX + 0x4],EBP
physicalRuntime_00483989:
    MOV EDI,dword ptr [ESP + 0x2c]
physicalRuntime_0048398d:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00483991:
    MOV dword ptr [EBX + 0x8],EDI
physicalRuntime_00483994:
    FLD dword ptr [ESI]
physicalRuntime_00483996:
    FLD ST(0)
physicalRuntime_00483998:
    FMUL st(0), ST(5)
physicalRuntime_0048399a:
    FLD dword ptr [ESI + 0x4]
physicalRuntime_0048399d:
    FMUL ST(4), ST(0)
physicalRuntime_0048399f:
    FXCH ST(4)
physicalRuntime_004839a1:
    FADDP ST(1), ST(0)
physicalRuntime_004839a3:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_004839a6:
    FLD ST(3)
physicalRuntime_004839a8:
    FMUL st(0), ST(1)
physicalRuntime_004839aa:
    FADDP ST(2), ST(0)
physicalRuntime_004839ac:
    FXCH ST(1)
physicalRuntime_004839ae:
    FST dword ptr [ESP + 0x20]
physicalRuntime_004839b2:
    FCOMP dword ptr [physicalRuntimeConstant008faafc]
physicalRuntime_004839b8:
    FNSTSW AX
physicalRuntime_004839ba:
    SAHF
physicalRuntime_004839bb:
    JZ physicalRuntime_00483ad0
physicalRuntime_004839c1:
    FLD ST(5)
physicalRuntime_004839c3:
    FMUL st(0), ST(0)
physicalRuntime_004839c5:
    FLD ST(5)
physicalRuntime_004839c7:
    FMUL st(0), ST(0)
physicalRuntime_004839c9:
    FADDP ST(1), ST(0)
physicalRuntime_004839cb:
    FLD ST(3)
physicalRuntime_004839cd:
    FMUL st(0), ST(0)
physicalRuntime_004839cf:
    FADDP ST(1), ST(0)
physicalRuntime_004839d1:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004839d5:
    FMUL st(0), ST(0)
physicalRuntime_004839d7:
    FSUB ST(1), ST(0)
physicalRuntime_004839d9:
    FDIVP ST(1), ST(0)
physicalRuntime_004839db:
    FST dword ptr [ESP + 0x4]
physicalRuntime_004839df:
    FCOMP dword ptr [physicalRuntimeConstant008faafc]
physicalRuntime_004839e5:
    FNSTSW AX
physicalRuntime_004839e7:
    SAHF
physicalRuntime_004839e8:
    JZ physicalRuntime_00483ade
physicalRuntime_004839ee:
    FLD dword ptr [ESP]
physicalRuntime_004839f1:
    FMUL st(0), ST(0)
physicalRuntime_004839f3:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_004839f7:
    FCOMPP
physicalRuntime_004839f9:
    FNSTSW AX
physicalRuntime_004839fb:
    SAHF
physicalRuntime_004839fc:
    JA physicalRuntime_00483a0f
physicalRuntime_004839fe:
    FSTP ST(0)
physicalRuntime_00483a00:
    FSTP ST(2)
physicalRuntime_00483a02:
    FSTP ST(1)
physicalRuntime_00483a04:
    FSTP ST(0)
physicalRuntime_00483a06:
    FSTP ST(0)
physicalRuntime_00483a08:
    FSTP ST(0)
physicalRuntime_00483a0a:
    JMP physicalRuntime_00483aae
physicalRuntime_00483a0f:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_00483a13:
    FMUL ST(2), ST(0)
physicalRuntime_00483a15:
    FMUL ST(4), ST(0)
physicalRuntime_00483a17:
    FMULP ST(1), ST(0)
physicalRuntime_00483a19:
    FXCH ST(1)
physicalRuntime_00483a1b:
    FSUBR st(0), ST(5)
physicalRuntime_00483a1d:
    FXCH ST(3)
physicalRuntime_00483a1f:
    FSUBR st(0), ST(4)
physicalRuntime_00483a21:
    FXCH ST(1)
physicalRuntime_00483a23:
    FSUBR st(0), ST(2)
physicalRuntime_00483a25:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_00483a29:
    FSQRT
physicalRuntime_00483a2b:
    FLD dword ptr [ESP]
physicalRuntime_00483a2e:
    FSUBR st(0), ST(1)
physicalRuntime_00483a30:
    FDIVRP ST(1), ST(0)
physicalRuntime_00483a32:
    FMUL ST(4), ST(0)
physicalRuntime_00483a34:
    FMUL ST(2), ST(0)
physicalRuntime_00483a36:
    FMULP ST(1), ST(0)
physicalRuntime_00483a38:
    FXCH ST(3)
physicalRuntime_00483a3a:
    FSUBP ST(5), ST(0)
physicalRuntime_00483a3c:
    FXCH ST(4)
physicalRuntime_00483a3e:
    FSTP dword ptr [EBX]
physicalRuntime_00483a40:
    FXCH ST(3)
physicalRuntime_00483a42:
    FSUBP ST(2), ST(0)
physicalRuntime_00483a44:
    FSUBP ST(2), ST(0)
physicalRuntime_00483a46:
    FSTP dword ptr [EBX + 0x4]
physicalRuntime_00483a49:
    FSTP dword ptr [EBX + 0x8]
physicalRuntime_00483a4c:
    JMP physicalRuntime_00483aae
physicalRuntime_00483a4e:
    FLD dword ptr [physicalRuntimeConstant008faafc]
physicalRuntime_00483a54:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_00483a58:
    FCOMP ST(1)
physicalRuntime_00483a5a:
    FNSTSW AX
physicalRuntime_00483a5c:
    SAHF
physicalRuntime_00483a5d:
    JZ physicalRuntime_00483aba
physicalRuntime_00483a5f:
    FSTP ST(0)
physicalRuntime_00483a61:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_00483a65:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_00483a69:
    FDIV ST(1), ST(0)
physicalRuntime_00483a6b:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00483a6f:
    FDIV st(0), ST(1)
physicalRuntime_00483a71:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_00483a75:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_00483a79:
    FDIVRP ST(1), ST(0)
physicalRuntime_00483a7b:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_00483a7f:
    FLD dword ptr [ESP]
physicalRuntime_00483a82:
    FMULP ST(2), ST(0)
physicalRuntime_00483a84:
    FMUL st(0), ST(1)
physicalRuntime_00483a86:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00483a8a:
    FMUL st(0), ST(2)
physicalRuntime_00483a8c:
    FXCH ST(1)
physicalRuntime_00483a8e:
    FSUBP ST(5), ST(0)
physicalRuntime_00483a90:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_00483a94:
    FMULP ST(2), ST(0)
physicalRuntime_00483a96:
    FSUBP ST(3), ST(0)
physicalRuntime_00483a98:
    FSUBP ST(1), ST(0)
physicalRuntime_00483a9a:
    FXCH ST(2)
physicalRuntime_00483a9c:
    FSTP dword ptr [EBX]
physicalRuntime_00483a9e:
    FSTP dword ptr [EBX + 0x4]
physicalRuntime_00483aa1:
    FSTP dword ptr [EBX + 0x8]
physicalRuntime_00483aa4:
    JMP physicalRuntime_00483aae
physicalRuntime_00483aa6:
    MOV dword ptr [EBX],ECX
physicalRuntime_00483aa8:
    MOV dword ptr [EBX + 0x4],ECX
physicalRuntime_00483aab:
    MOV dword ptr [EBX + 0x8],ECX
physicalRuntime_00483aae:
    MOV EAX,EBX
physicalRuntime_00483ab0:
    ADD ESP,0x54
physicalRuntime_00483ab3:
    POP EBX
physicalRuntime_00483ab4:
    POP EBP
physicalRuntime_00483ab5:
    POP ESI
physicalRuntime_00483ab6:
    POP EDI
physicalRuntime_00483ab7:
    RET 0x48
physicalRuntime_00483aba:
    FLD dword ptr [physicalRuntimeConstant008faafc]
physicalRuntime_00483ac0:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_00483ac4:
    FLD dword ptr [physicalRuntimeConstant008faafc]
physicalRuntime_00483aca:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_00483ace:
    JMP physicalRuntime_00483a7f
physicalRuntime_00483ad0:
    FSTP ST(0)
physicalRuntime_00483ad2:
    FSTP ST(2)
physicalRuntime_00483ad4:
    FSTP ST(1)
physicalRuntime_00483ad6:
    FSTP ST(0)
physicalRuntime_00483ad8:
    FSTP ST(0)
physicalRuntime_00483ada:
    FSTP ST(0)
physicalRuntime_00483adc:
    JMP physicalRuntime_00483aae
physicalRuntime_00483ade:
    FSTP ST(0)
physicalRuntime_00483ae0:
    FSTP ST(2)
physicalRuntime_00483ae2:
    FSTP ST(1)
physicalRuntime_00483ae4:
    FSTP ST(0)
physicalRuntime_00483ae6:
    FSTP ST(0)
physicalRuntime_00483ae8:
    FSTP ST(0)
physicalRuntime_00483aea:
    JMP physicalRuntime_00483aae
