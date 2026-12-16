//Complete original00463738; recovery\native\output\garage_physical_contacts_car_network_and_visibility\function_00463738.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00463738:
    PUSH EDI
physicalRuntime_00463739:
    PUSH ESI
physicalRuntime_0046373a:
    PUSH EBP
physicalRuntime_0046373b:
    PUSH EBX
physicalRuntime_0046373c:
    SUB ESP,0x70
physicalRuntime_0046373f:
    MOV ESI,ECX
physicalRuntime_00463741:
    MOV EBP,dword ptr [ESP + 0x84]
physicalRuntime_00463748:
    MOV ECX,dword ptr [ESI + 0x68]
physicalRuntime_0046374b:
    TEST ECX,ECX
physicalRuntime_0046374d:
    JZ physicalRuntime_00463b21
physicalRuntime_00463753:
    MOV EAX,dword ptr [ESI + 0x4]
physicalRuntime_00463756:
    CMP dword ptr [EAX + 0x230],0x0
physicalRuntime_0046375d:
    JZ physicalRuntime_00463b21
physicalRuntime_00463763:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00463765:
    PUSH 0x0
physicalRuntime_00463767:
    CALL dword ptr [EAX + 0x50]
physicalRuntime_0046376a:
    MOV EBX,EAX
physicalRuntime_0046376c:
    TEST EBX,EBX
physicalRuntime_0046376e:
    JZ physicalRuntime_00463b21
physicalRuntime_00463774:
    PUSH 0x0
physicalRuntime_00463776:
    PUSH 0x20776f70
physicalRuntime_0046377b:
    MOV ECX,dword ptr [ESP + 0x90]
physicalRuntime_00463782:
    CALL Native006e5b78
physicalRuntime_00463787:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_0046378b:
    FLD dword ptr [EBP + 0x18]
physicalRuntime_0046378e:
    FMUL st(0), ST(0)
physicalRuntime_00463790:
    FLD dword ptr [EBP + 0x1c]
physicalRuntime_00463793:
    FMUL st(0), ST(0)
physicalRuntime_00463795:
    FADDP ST(1), ST(0)
physicalRuntime_00463797:
    FLD dword ptr [EBP + 0x20]
physicalRuntime_0046379a:
    FMUL st(0), ST(0)
physicalRuntime_0046379c:
    FADDP ST(1), ST(0)
physicalRuntime_0046379e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a84c]
    FCOMP dword ptr [EDX]
    POP EDX
physicalRuntime_004637a4:
    FNSTSW AX
physicalRuntime_004637a6:
    SAHF
physicalRuntime_004637a7:
    JC physicalRuntime_004637c6
physicalRuntime_004637a9:
    PUSH 0x0
physicalRuntime_004637ab:
    PUSH 0x776f7073
physicalRuntime_004637b0:
    MOV ECX,dword ptr [ESP + 0x90]
physicalRuntime_004637b7:
    CALL Native006e5b78
physicalRuntime_004637bc:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_004637c0:
    FADDP ST(1), ST(0)
physicalRuntime_004637c2:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_004637c6:
    MOV ECX,dword ptr [EBP + 0x44]
physicalRuntime_004637c9:
    TEST ECX,ECX
physicalRuntime_004637cb:
    JGE physicalRuntime_004637db
physicalRuntime_004637cd:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_004637d1:
    FMUL dword ptr [physicalRuntimeConstant008fa6ec]
physicalRuntime_004637d7:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_004637db:
    FLD dword ptr [physicalRuntimeConstant008fa6e8]
physicalRuntime_004637e1:
    XOR EDX,EDX
physicalRuntime_004637e3:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_004637e7:
    FCOMP ST(1)
physicalRuntime_004637e9:
    FNSTSW AX
physicalRuntime_004637eb:
    SAHF
physicalRuntime_004637ec:
    JZ physicalRuntime_00463ba6
physicalRuntime_004637f2:
    TEST ECX,ECX
physicalRuntime_004637f4:
    JL physicalRuntime_00463830
physicalRuntime_004637f6:
    MOV EDI,dword ptr [ESI + 0x4]
physicalRuntime_004637f9:
    LEA ECX,[ECX + ECX*0x4]
physicalRuntime_004637fc:
    ADD ECX,ECX
physicalRuntime_004637fe:
    ADD ECX,ECX
physicalRuntime_00463800:
    LEA EAX,[ECX + ECX*0x1]
physicalRuntime_00463803:
    ADD EAX,EAX
physicalRuntime_00463805:
    ADD EAX,EAX
physicalRuntime_00463807:
    ADD EAX,EAX
physicalRuntime_00463809:
    SUB EAX,ECX
physicalRuntime_0046380b:
    MOV EDI,dword ptr [EDI + 0x4bc]
physicalRuntime_00463811:
    MOV ECX,dword ptr [EAX + EDI*0x1 + 0x118]
physicalRuntime_00463818:
    MOV dword ptr [ESP + 0x58],ECX
physicalRuntime_0046381c:
    MOV ECX,dword ptr [EAX + EDI*0x1 + 0x120]
physicalRuntime_00463823:
    MOV dword ptr [ESP + 0x68],ECX
physicalRuntime_00463827:
    MOV dword ptr [EAX + EDI*0x1 + 0x120],EDX
physicalRuntime_0046382e:
    JMP physicalRuntime_00463849
physicalRuntime_00463830:
    XOR EDI,EDI
physicalRuntime_00463832:
    MOV EAX,dword ptr [ESI + 0x4]
physicalRuntime_00463835:
    MOV dword ptr [ESP + 0x58],EDI
physicalRuntime_00463839:
    MOV EDI,dword ptr [EAX + 0x488]
physicalRuntime_0046383f:
    MOV dword ptr [ESP + 0x68],EDI
physicalRuntime_00463843:
    MOV dword ptr [EAX + 0x488],EDX
physicalRuntime_00463849:
    FLD dword ptr [EBP + 0x28]
physicalRuntime_0046384c:
    MOV EDI,dword ptr [EBP + 0x28]
physicalRuntime_0046384f:
    FLD ST(0)
physicalRuntime_00463851:
    MOV dword ptr [ESP + 0x44],EDI
physicalRuntime_00463855:
    MOV EDI,dword ptr [EBP + 0x2c]
physicalRuntime_00463858:
    FMUL st(0), ST(0)
physicalRuntime_0046385a:
    FLD dword ptr [EBP + 0x2c]
physicalRuntime_0046385d:
    FLD ST(0)
physicalRuntime_0046385f:
    FMUL st(0), ST(0)
physicalRuntime_00463861:
    MOV dword ptr [ESP + 0x48],EDI
physicalRuntime_00463865:
    FADDP ST(2), ST(0)
physicalRuntime_00463867:
    FLD dword ptr [EBP + 0x30]
physicalRuntime_0046386a:
    FLD ST(0)
physicalRuntime_0046386c:
    FMUL st(0), ST(0)
physicalRuntime_0046386e:
    FADDP ST(3), ST(0)
physicalRuntime_00463870:
    FXCH ST(2)
physicalRuntime_00463872:
    FSQRT
physicalRuntime_00463874:
    FCOM ST(4)
physicalRuntime_00463876:
    FNSTSW AX
physicalRuntime_00463878:
    SAHF
physicalRuntime_00463879:
    JZ physicalRuntime_00463b79
physicalRuntime_0046387f:
    FDIV ST(3), ST(0)
physicalRuntime_00463881:
    FDIV ST(1), ST(0)
physicalRuntime_00463883:
    FDIVP ST(2), ST(0)
physicalRuntime_00463885:
    FXCH ST(2)
physicalRuntime_00463887:
    FST dword ptr [ESP + 0x44]
physicalRuntime_0046388b:
    FXCH ST(2)
physicalRuntime_0046388d:
    FST dword ptr [ESP + 0x48]
physicalRuntime_00463891:
    FXCH ST(1)
physicalRuntime_00463893:
    FST dword ptr [ESP + 0x4c]
physicalRuntime_00463897:
    FXCH ST(1)
physicalRuntime_00463899:
    FMUL st(0), ST(3)
physicalRuntime_0046389b:
    FLD ST(1)
physicalRuntime_0046389d:
    FSUBR st(0), ST(1)
physicalRuntime_0046389f:
    FXCH ST(2)
physicalRuntime_004638a1:
    FMUL st(0), ST(4)
physicalRuntime_004638a3:
    FXCH ST(3)
physicalRuntime_004638a5:
    FMUL ST(4), ST(0)
physicalRuntime_004638a7:
    FXCH ST(4)
physicalRuntime_004638a9:
    FSUBP ST(3), ST(0)
physicalRuntime_004638ab:
    FSUBP ST(3), ST(0)
physicalRuntime_004638ad:
    MOV ECX,dword ptr [ESI + 0x4]
physicalRuntime_004638b0:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_004638b4:
    LEA EDX,[ESP + 0x4]
physicalRuntime_004638b8:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_004638bc:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_004638c0:
    MOV EDI,dword ptr [ECX]
physicalRuntime_004638c2:
    PUSH EDX
physicalRuntime_004638c3:
    CALL dword ptr [EDI]
physicalRuntime_004638c5:
    MOV EDI,dword ptr [ESI + 0x4]
physicalRuntime_004638c8:
    FLD dword ptr [EBP]
physicalRuntime_004638cb:
    FSUB dword ptr [EDI + 0x180]
physicalRuntime_004638d1:
    FLD ST(0)
physicalRuntime_004638d3:
    FMUL st(0), ST(0)
physicalRuntime_004638d5:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_004638d8:
    FSUB dword ptr [EDI + 0x184]
physicalRuntime_004638de:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_004638e1:
    FLD ST(1)
physicalRuntime_004638e3:
    FMUL st(0), ST(0)
physicalRuntime_004638e5:
    FXCH ST(1)
physicalRuntime_004638e7:
    FSUB dword ptr [EDI + 0x188]
physicalRuntime_004638ed:
    FXCH ST(1)
physicalRuntime_004638ef:
    FADDP ST(3), ST(0)
physicalRuntime_004638f1:
    FLD ST(0)
physicalRuntime_004638f3:
    FMUL st(0), ST(0)
physicalRuntime_004638f5:
    FADDP ST(3), ST(0)
physicalRuntime_004638f7:
    FXCH ST(2)
physicalRuntime_004638f9:
    FSQRT
physicalRuntime_004638fb:
    FLD dword ptr [physicalRuntimeConstant008fa6e8]
physicalRuntime_00463901:
    FCOM ST(1)
physicalRuntime_00463903:
    FNSTSW AX
physicalRuntime_00463905:
    SAHF
physicalRuntime_00463906:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_0046390a:
    JZ physicalRuntime_00463b58
physicalRuntime_00463910:
    FDIV ST(3), ST(0)
physicalRuntime_00463912:
    FDIV ST(1), ST(0)
physicalRuntime_00463914:
    FDIVP ST(2), ST(0)
physicalRuntime_00463916:
    FXCH ST(2)
physicalRuntime_00463918:
    FMUL dword ptr [ESP + 0x4]
physicalRuntime_0046391c:
    FXCH ST(2)
physicalRuntime_0046391e:
    FMUL dword ptr [ESP + 0x8]
physicalRuntime_00463922:
    FADDP ST(2), ST(0)
physicalRuntime_00463924:
    FMUL dword ptr [ESP + 0xc]
physicalRuntime_00463928:
    FADDP ST(1), ST(0)
physicalRuntime_0046392a:
    FCOMP dword ptr [ESP + 0x64]
physicalRuntime_0046392e:
    FNSTSW AX
physicalRuntime_00463930:
    SAHF
physicalRuntime_00463931:
    JBE physicalRuntime_00463953
physicalRuntime_00463933:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_00463937:
    FCHS
physicalRuntime_00463939:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_0046393d:
    FCHS
physicalRuntime_0046393f:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_00463943:
    FCHS
physicalRuntime_00463945:
    FXCH ST(2)
physicalRuntime_00463947:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_0046394b:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_0046394f:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_00463953:
    FLD dword ptr [EDI + 0x170]
physicalRuntime_00463959:
    FMUL st(0), ST(0)
physicalRuntime_0046395b:
    FLD dword ptr [EDI + 0x16c]
physicalRuntime_00463961:
    FMUL st(0), ST(0)
physicalRuntime_00463963:
    FLD dword ptr [EDI + 0x168]
physicalRuntime_00463969:
    FMUL st(0), ST(0)
physicalRuntime_0046396b:
    FADDP ST(1), ST(0)
physicalRuntime_0046396d:
    FADDP ST(1), ST(0)
physicalRuntime_0046396f:
    FSQRT
physicalRuntime_00463971:
    FCHS
physicalRuntime_00463973:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_00463977:
    FMUL st(0), ST(1)
physicalRuntime_00463979:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_0046397d:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_00463981:
    FMUL st(0), ST(1)
physicalRuntime_00463983:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_00463987:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_0046398b:
    FMULP ST(1), ST(0)
physicalRuntime_0046398d:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_00463991:
    FLD dword ptr [EBP + 0x24]
physicalRuntime_00463994:
    FABS
physicalRuntime_00463996:
    FCOM dword ptr [physicalRuntimeConstant008fa6f0]
physicalRuntime_0046399c:
    FNSTSW AX
physicalRuntime_0046399e:
    SAHF
physicalRuntime_0046399f:
    JNC physicalRuntime_004639c0
physicalRuntime_004639a1:
    FSTP ST(0)
physicalRuntime_004639a3:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_004639a7:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_004639ab:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_004639af:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_004639b3:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004639b7:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_004639bb:
    JMP physicalRuntime_00463a6f
physicalRuntime_004639c0:
    FMUL dword ptr [physicalRuntimeConstant008fa6ec]
physicalRuntime_004639c6:
    FSTP dword ptr [ESP]
physicalRuntime_004639c9:
    CALL physicalRuntimeDependency007abc28
physicalRuntime_004639ce:
    FMUL dword ptr [physicalRuntimeConstant008fa6ec]
physicalRuntime_004639d4:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_004639d8:
    FMULP ST(1), ST(0)
physicalRuntime_004639da:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_004639de:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004639e2:
    FMUL st(0), ST(0)
physicalRuntime_004639e4:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_004639e8:
    FMUL st(0), ST(0)
physicalRuntime_004639ea:
    FADDP ST(1), ST(0)
physicalRuntime_004639ec:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_004639f0:
    FMUL st(0), ST(0)
physicalRuntime_004639f2:
    FADDP ST(1), ST(0)
physicalRuntime_004639f4:
    FSQRT
physicalRuntime_004639f6:
    FCOM dword ptr [ESP + 0x64]
physicalRuntime_004639fa:
    FNSTSW AX
physicalRuntime_004639fc:
    SAHF
physicalRuntime_004639fd:
    JZ physicalRuntime_00463b2b
physicalRuntime_00463a03:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_00463a07:
    FDIV st(0), ST(1)
physicalRuntime_00463a09:
    FST dword ptr [ESP + 0x64]
physicalRuntime_00463a0d:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00463a11:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_00463a15:
    FDIV st(0), ST(1)
physicalRuntime_00463a17:
    FST dword ptr [ESP + 0x60]
physicalRuntime_00463a1b:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_00463a1f:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_00463a23:
    FDIVRP ST(1), ST(0)
physicalRuntime_00463a25:
    FST dword ptr [ESP + 0x5c]
physicalRuntime_00463a29:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_00463a2d:
    FLD dword ptr [EDI + 0x170]
physicalRuntime_00463a33:
    FMUL st(0), ST(0)
physicalRuntime_00463a35:
    FLD dword ptr [EDI + 0x16c]
physicalRuntime_00463a3b:
    FMUL st(0), ST(0)
physicalRuntime_00463a3d:
    FLD dword ptr [EDI + 0x168]
physicalRuntime_00463a43:
    FMUL st(0), ST(0)
physicalRuntime_00463a45:
    FADDP ST(1), ST(0)
physicalRuntime_00463a47:
    FADDP ST(1), ST(0)
physicalRuntime_00463a49:
    FSQRT
physicalRuntime_00463a4b:
    FDIV dword ptr [physicalRuntimeConstant008fa6ec]
physicalRuntime_00463a51:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_00463a55:
    FMUL st(0), ST(1)
physicalRuntime_00463a57:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00463a5b:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_00463a5f:
    FMUL st(0), ST(1)
physicalRuntime_00463a61:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_00463a65:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_00463a69:
    FMULP ST(1), ST(0)
physicalRuntime_00463a6b:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_00463a6f:
    MOV EDI,dword ptr [EBX]
physicalRuntime_00463a71:
    MOV EDX,dword ptr [ESP + 0x58]
physicalRuntime_00463a75:
    MOV ECX,EBX
physicalRuntime_00463a77:
    PUSH EDX
physicalRuntime_00463a78:
    PUSH 0x64696863
physicalRuntime_00463a7d:
    CALL dword ptr [EDI + 0x44]
physicalRuntime_00463a80:
    MOV EDI,dword ptr [EBX]
physicalRuntime_00463a82:
    MOV EDX,dword ptr [ESP + 0x68]
physicalRuntime_00463a86:
    MOV ECX,EBX
physicalRuntime_00463a88:
    PUSH EDX
physicalRuntime_00463a89:
    PUSH 0x74736464
physicalRuntime_00463a8e:
    CALL dword ptr [EDI + 0x48]
physicalRuntime_00463a91:
    MOV EDX,dword ptr [EBX]
physicalRuntime_00463a93:
    MOV ECX,EBX
physicalRuntime_00463a95:
    PUSH EBP
physicalRuntime_00463a96:
    PUSH 0x20736f70
physicalRuntime_00463a9b:
    CALL dword ptr [EDX + 0x50]
physicalRuntime_00463a9e:
    MOV EBP,dword ptr [EBX]
physicalRuntime_00463aa0:
    LEA EDX,[ESP + 0x34]
physicalRuntime_00463aa4:
    MOV ECX,EBX
physicalRuntime_00463aa6:
    PUSH EDX
physicalRuntime_00463aa7:
    PUSH 0x206d726e
physicalRuntime_00463aac:
    CALL dword ptr [EBP + 0x50]
physicalRuntime_00463aaf:
    MOV EBP,dword ptr [EBX]
physicalRuntime_00463ab1:
    LEA EDX,[ESP + 0x44]
physicalRuntime_00463ab5:
    MOV ECX,EBX
physicalRuntime_00463ab7:
    PUSH EDX
physicalRuntime_00463ab8:
    PUSH 0x206c6576
physicalRuntime_00463abd:
    CALL dword ptr [EBP + 0x50]
physicalRuntime_00463ac0:
    MOV EDX,0xff
physicalRuntime_00463ac5:
    LEA EBP,[ESP + 0x40]
physicalRuntime_00463ac9:
    MOV byte ptr [ESP + 0x50],DL
physicalRuntime_00463acd:
    MOV byte ptr [ESP + 0x51],DL
physicalRuntime_00463ad1:
    MOV byte ptr [ESP + 0x52],DL
physicalRuntime_00463ad5:
    MOV byte ptr [ESP + 0x53],DL
physicalRuntime_00463ad9:
    PUSH dword ptr [ESP + 0x50]
physicalRuntime_00463add:
    PUSH 0x206c6f63
physicalRuntime_00463ae2:
    PUSH EBP
physicalRuntime_00463ae3:
    MOV ECX,dword ptr [ESP + 0x94]
physicalRuntime_00463aea:
    CALL Native006e5c18
physicalRuntime_00463aef:
    MOV EDX,dword ptr [EBX]
physicalRuntime_00463af1:
    MOV ECX,EBX
physicalRuntime_00463af3:
    PUSH dword ptr [ESP + 0x40]
physicalRuntime_00463af7:
    PUSH 0x206c6f63
physicalRuntime_00463afc:
    CALL dword ptr [EDX + 0x60]
physicalRuntime_00463aff:
    MOV EDX,dword ptr [EBX]
physicalRuntime_00463b01:
    ADD ESP,-0x8
physicalRuntime_00463b04:
    MOV ECX,EBX
physicalRuntime_00463b06:
    MOV dword ptr [ESP],0x20776f70
physicalRuntime_00463b0d:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_00463b11:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_00463b15:
    CALL dword ptr [EDX + 0x48]
physicalRuntime_00463b18:
    MOV ECX,dword ptr [ESI + 0x68]
physicalRuntime_00463b1b:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00463b1d:
    PUSH EBX
physicalRuntime_00463b1e:
    CALL dword ptr [EDX + 0x54]
physicalRuntime_00463b21:
    ADD ESP,0x70
physicalRuntime_00463b24:
    POP EBX
physicalRuntime_00463b25:
    POP EBP
physicalRuntime_00463b26:
    POP ESI
physicalRuntime_00463b27:
    POP EDI
physicalRuntime_00463b28:
    RET 0x8
physicalRuntime_00463b2b:
    FSTP ST(0)
physicalRuntime_00463b2d:
    FLD dword ptr [physicalRuntimeConstant008fa6e8]
physicalRuntime_00463b33:
    XOR EDX,EDX
physicalRuntime_00463b35:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_00463b39:
    MOV dword ptr [ESP + 0x4c],EDX
physicalRuntime_00463b3d:
    FLD dword ptr [physicalRuntimeConstant008fa6e8]
physicalRuntime_00463b43:
    XOR EDX,EDX
physicalRuntime_00463b45:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_00463b49:
    MOV dword ptr [ESP + 0x48],EDX
physicalRuntime_00463b4d:
    XOR EDX,EDX
physicalRuntime_00463b4f:
    MOV dword ptr [ESP + 0x44],EDX
physicalRuntime_00463b53:
    JMP physicalRuntime_00463a2d
physicalRuntime_00463b58:
    FSTP ST(0)
physicalRuntime_00463b5a:
    FSTP ST(0)
physicalRuntime_00463b5c:
    FSTP ST(1)
physicalRuntime_00463b5e:
    FSTP ST(0)
physicalRuntime_00463b60:
    FLD dword ptr [physicalRuntimeConstant008fa6e8]
physicalRuntime_00463b66:
    FLD dword ptr [physicalRuntimeConstant008fa6e8]
physicalRuntime_00463b6c:
    FLD dword ptr [physicalRuntimeConstant008fa6e8]
physicalRuntime_00463b72:
    FXCH ST(1)
physicalRuntime_00463b74:
    JMP physicalRuntime_00463916
physicalRuntime_00463b79:
    FSTP ST(1)
physicalRuntime_00463b7b:
    FSTP ST(1)
physicalRuntime_00463b7d:
    FSTP ST(1)
physicalRuntime_00463b7f:
    FSTP ST(0)
physicalRuntime_00463b81:
    FLD dword ptr [physicalRuntimeConstant008fa6e8]
physicalRuntime_00463b87:
    MOV dword ptr [ESP + 0x4c],EDX
physicalRuntime_00463b8b:
    FLD dword ptr [physicalRuntimeConstant008fa6e8]
physicalRuntime_00463b91:
    MOV dword ptr [ESP + 0x48],EDX
physicalRuntime_00463b95:
    FLD dword ptr [physicalRuntimeConstant008fa6e8]
physicalRuntime_00463b9b:
    MOV dword ptr [ESP + 0x44],EDX
physicalRuntime_00463b9f:
    FXCH ST(2)
physicalRuntime_00463ba1:
    JMP physicalRuntime_00463897
physicalRuntime_00463ba6:
    FSTP ST(0)
physicalRuntime_00463ba8:
    ADD ESP,0x70
physicalRuntime_00463bab:
    POP EBX
physicalRuntime_00463bac:
    POP EBP
physicalRuntime_00463bad:
    POP ESI
physicalRuntime_00463bae:
    POP EDI
physicalRuntime_00463baf:
    RET 0x8
