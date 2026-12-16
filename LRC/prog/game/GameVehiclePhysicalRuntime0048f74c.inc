//Complete original0048f74c; recovery\native\output\garage_physical_runtime_tails\function_0048f74c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0048f74c:
    PUSH EDI
physicalRuntime_0048f74d:
    PUSH ESI
physicalRuntime_0048f74e:
    PUSH EBP
physicalRuntime_0048f74f:
    PUSH EBX
physicalRuntime_0048f750:
    SUB ESP,0x60
physicalRuntime_0048f753:
    MOV ESI,ECX
physicalRuntime_0048f755:
    MOV EBP,dword ptr [ESP + 0x74]
physicalRuntime_0048f759:
    MOVZX EDI,byte ptr [ESP + 0x78]
physicalRuntime_0048f75e:
    XOR EDX,EDX
physicalRuntime_0048f760:
    FLD dword ptr [physicalRuntimeConstant008fad50]
physicalRuntime_0048f766:
    XOR EAX,EAX
physicalRuntime_0048f768:
    MOV EBX,dword ptr [ESI + 0x60]
physicalRuntime_0048f76b:
    TEST EBX,EBX
physicalRuntime_0048f76d:
    JLE physicalRuntime_0048f90d
physicalRuntime_0048f773:
    FLD dword ptr [physicalRuntimeConstant008fad54]
physicalRuntime_0048f779:
    MOV EDI,EAX
physicalRuntime_0048f77b:
    FLD dword ptr [physicalRuntimeConstant008fad5c]
physicalRuntime_0048f781:
    FLD dword ptr [physicalRuntimeConstant008fad58]
physicalRuntime_0048f787:
    FLD dword ptr [physicalRuntimeConstant008fad60]
physicalRuntime_0048f78d:
    FLD dword ptr [physicalRuntimeConstant008fad64]
physicalRuntime_0048f793:
    FLD dword ptr [physicalRuntimeConstant008fad68]
physicalRuntime_0048f799:
    MOV dword ptr [ESP + 0x54],EDX
physicalRuntime_0048f79d:
    MOV dword ptr [ESP + 0x5c],ESI
physicalRuntime_0048f7a1:
    FXCH ST(6)
physicalRuntime_0048f7a3:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_0048f7a7:
    FSTP ST(5)
physicalRuntime_0048f7a9:
    FSTP ST(4)
physicalRuntime_0048f7ab:
    FSTP ST(3)
physicalRuntime_0048f7ad:
    FSTP ST(2)
physicalRuntime_0048f7af:
    FSTP ST(1)
physicalRuntime_0048f7b1:
    FSTP ST(0)
physicalRuntime_0048f7b3:
    MOV ESI,dword ptr [ESP + 0x5c]
physicalRuntime_0048f7b7:
    MOV EBP,dword ptr [ESI + 0x64]
physicalRuntime_0048f7ba:
    MOV EDX,dword ptr [EBP + EDI*0x4]
physicalRuntime_0048f7be:
    LEA ECX,[EDX + EDX*0x4]
physicalRuntime_0048f7c1:
    ADD ECX,ECX
physicalRuntime_0048f7c3:
    ADD ECX,ECX
physicalRuntime_0048f7c5:
    LEA ESI,[ECX + ECX*0x1]
physicalRuntime_0048f7c8:
    ADD ESI,ESI
physicalRuntime_0048f7ca:
    ADD ESI,ESI
physicalRuntime_0048f7cc:
    ADD ESI,ESI
physicalRuntime_0048f7ce:
    SUB ESI,ECX
physicalRuntime_0048f7d0:
    MOV EDX,dword ptr [ESP + 0x74]
physicalRuntime_0048f7d4:
    MOV EBP,dword ptr [EDX + 0x4bc]
physicalRuntime_0048f7da:
    FLD dword ptr [ESI + EBP*0x1]
physicalRuntime_0048f7dd:
    FLD dword ptr [EDX + 0x46c]
physicalRuntime_0048f7e3:
    FXCH ST(1)
physicalRuntime_0048f7e5:
    FDIV dword ptr [EDX + 0x468]
physicalRuntime_0048f7eb:
    FLD dword ptr [physicalRuntimeConstant008fad54]
physicalRuntime_0048f7f1:
    FADD ST(1), ST(0)
physicalRuntime_0048f7f3:
    FXCH ST(1)
physicalRuntime_0048f7f5:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0048f7f9:
    MOV ECX,dword ptr [ESP + 0x28]
physicalRuntime_0048f7fd:
    MOV EDX,ECX
physicalRuntime_0048f7ff:
    NOT EDX
physicalRuntime_0048f801:
    SAR EDX,0x1f
physicalRuntime_0048f804:
    AND ECX,EDX
physicalRuntime_0048f806:
    MOV dword ptr [ESP + 0x28],ECX
physicalRuntime_0048f80a:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0048f80e:
    FADD dword ptr [physicalRuntimeConstant008fad58]
physicalRuntime_0048f814:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0048f818:
    MOV ECX,dword ptr [ESP + 0x28]
physicalRuntime_0048f81c:
    MOV EDX,ECX
physicalRuntime_0048f81e:
    SAR EDX,0x1f
physicalRuntime_0048f821:
    AND ECX,EDX
physicalRuntime_0048f823:
    MOV dword ptr [ESP + 0x28],ECX
physicalRuntime_0048f827:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0048f82b:
    FADD dword ptr [physicalRuntimeConstant008fad5c]
physicalRuntime_0048f831:
    FCOM ST(1)
physicalRuntime_0048f833:
    FXCH ST(1)
physicalRuntime_0048f835:
    FSTP ST(0)
physicalRuntime_0048f837:
    FNSTSW AX
physicalRuntime_0048f839:
    SAHF
physicalRuntime_0048f83a:
    JBE physicalRuntime_0048f84a
physicalRuntime_0048f83c:
    FSTP ST(1)
physicalRuntime_0048f83e:
    MOV EDX,dword ptr [ESP + 0x5c]
physicalRuntime_0048f842:
    MOV EBX,dword ptr [EDX + 0x60]
physicalRuntime_0048f845:
    FST dword ptr [EDX + 0x48]
physicalRuntime_0048f848:
    JMP physicalRuntime_0048f887
physicalRuntime_0048f84a:
    MOV EDX,dword ptr [ESP + 0x5c]
physicalRuntime_0048f84e:
    FLD dword ptr [EDX + 0x48]
physicalRuntime_0048f851:
    FCOM dword ptr [physicalRuntimeConstant008fad54]
physicalRuntime_0048f857:
    FNSTSW AX
physicalRuntime_0048f859:
    SAHF
physicalRuntime_0048f85a:
    JBE physicalRuntime_0048fcb5
physicalRuntime_0048f860:
    FSTP ST(1)
physicalRuntime_0048f862:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a764]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_0048f868:
    FCHS
physicalRuntime_0048f86a:
    FMULP ST(2), ST(0)
physicalRuntime_0048f86c:
    FADDP ST(1), ST(0)
physicalRuntime_0048f86e:
    MOV EBX,dword ptr [EDX + 0x60]
physicalRuntime_0048f871:
    FLD dword ptr [physicalRuntimeConstant008fad54]
physicalRuntime_0048f877:
    FCOM ST(1)
physicalRuntime_0048f879:
    FNSTSW AX
physicalRuntime_0048f87b:
    SAHF
physicalRuntime_0048f87c:
    FXCH ST(1)
physicalRuntime_0048f87e:
    JA physicalRuntime_0048f882
physicalRuntime_0048f880:
    FST ST(1)
physicalRuntime_0048f882:
    FSTP ST(0)
physicalRuntime_0048f884:
    FST dword ptr [EDX + 0x48]
physicalRuntime_0048f887:
    FMUL dword ptr [physicalRuntimeConstant008fad60]
physicalRuntime_0048f88d:
    FSTP dword ptr [ESP]
physicalRuntime_0048f890:
    CALL physicalRuntimeDependency007abc78
physicalRuntime_0048f895:
    FMUL dword ptr [physicalRuntimeConstant008fad68]
physicalRuntime_0048f89b:
    FADD dword ptr [physicalRuntimeConstant008fad64]
physicalRuntime_0048f8a1:
    FCOM dword ptr [ESP + 0x58]
physicalRuntime_0048f8a5:
    FNSTSW AX
physicalRuntime_0048f8a7:
    SAHF
physicalRuntime_0048f8a8:
    JBE physicalRuntime_0048f8ed
physicalRuntime_0048f8aa:
    MOV ECX,dword ptr [ESI + EBP*0x1 + 0x90]
physicalRuntime_0048f8b1:
    LEA EDX,[ECX + ECX*0x1]
physicalRuntime_0048f8b4:
    ADD EDX,EDX
physicalRuntime_0048f8b6:
    SUB EDX,ECX
physicalRuntime_0048f8b8:
    LEA EBP,[ECX + EDX*0x4]
physicalRuntime_0048f8bb:
    LEA ECX,[ECX + EBP*0x4]
physicalRuntime_0048f8be:
    MOV ESI,dword ptr [ESP + 0x74]
physicalRuntime_0048f8c2:
    MOV EDX,dword ptr [ESI + 0x1f4]
physicalRuntime_0048f8c8:
    MOV EBP,dword ptr [EDX + ECX*0x8 + 0x64]
physicalRuntime_0048f8cc:
    MOV ESI,dword ptr [EDX + ECX*0x8 + 0x68]
physicalRuntime_0048f8d0:
    MOV EDX,dword ptr [EDX + ECX*0x8 + 0x6c]
physicalRuntime_0048f8d4:
    MOV dword ptr [ESP + 0x10],EBP
physicalRuntime_0048f8d8:
    MOV dword ptr [ESP + 0x14],ESI
physicalRuntime_0048f8dc:
    MOV dword ptr [ESP + 0x18],EDX
physicalRuntime_0048f8e0:
    MOV EDX,0x1
physicalRuntime_0048f8e5:
    FST dword ptr [ESP + 0x58]
physicalRuntime_0048f8e9:
    MOV dword ptr [ESP + 0x54],EDX
physicalRuntime_0048f8ed:
    FSTP ST(0)
physicalRuntime_0048f8ef:
    INC EDI
physicalRuntime_0048f8f0:
    CMP EDI,EBX
physicalRuntime_0048f8f2:
    JL physicalRuntime_0048f7b3
physicalRuntime_0048f8f8:
    MOV EDX,dword ptr [ESP + 0x54]
physicalRuntime_0048f8fc:
    MOVZX EDI,byte ptr [ESP + 0x78]
physicalRuntime_0048f901:
    MOV EBP,dword ptr [ESP + 0x74]
physicalRuntime_0048f905:
    MOV ESI,dword ptr [ESP + 0x5c]
physicalRuntime_0048f909:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_0048f90d:
    TEST EDX,EDX
physicalRuntime_0048f90f:
    JNZ physicalRuntime_0048fc0c
physicalRuntime_0048f915:
    FSTP ST(0)
physicalRuntime_0048f917:
    MOV ECX,ESI
physicalRuntime_0048f919:
    CALL Native006925d4
physicalRuntime_0048f91e:
    TEST EDI,EDI
physicalRuntime_0048f920:
    JZ physicalRuntime_0048fa19
physicalRuntime_0048f926:
    CMP dword ptr [ESI + 0x54],0x0
physicalRuntime_0048f92a:
    JL physicalRuntime_0048fbff
physicalRuntime_0048f930:
    LEA EBX,[EBP + 0x168]
physicalRuntime_0048f936:
    ADD ESP,-0xc
physicalRuntime_0048f939:
    MOV EAX,dword ptr [EBP + 0x470]
physicalRuntime_0048f93f:
    FLD dword ptr [EBP + 0x168]
physicalRuntime_0048f945:
    FMUL st(0), ST(0)
physicalRuntime_0048f947:
    MOV EDX,dword ptr [EBP + 0x474]
physicalRuntime_0048f94d:
    FLD dword ptr [EBP + 0x16c]
physicalRuntime_0048f953:
    FMUL st(0), ST(0)
physicalRuntime_0048f955:
    FADDP ST(1), ST(0)
physicalRuntime_0048f957:
    FLD dword ptr [EBP + 0x170]
physicalRuntime_0048f95d:
    FMUL st(0), ST(0)
physicalRuntime_0048f95f:
    FADDP ST(1), ST(0)
physicalRuntime_0048f961:
    FSQRT
physicalRuntime_0048f963:
    LEA ECX,[ESI + 0x4c]
physicalRuntime_0048f966:
    FSTP dword ptr [ESP]
physicalRuntime_0048f969:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_0048f96d:
    MOV dword ptr [ESP + 0x8],EDX
physicalRuntime_0048f971:
    CALL Native0048fcc0
physicalRuntime_0048f976:
    FLD dword ptr [physicalRuntimeConstant008fad54]
physicalRuntime_0048f97c:
    XOR EAX,EAX
physicalRuntime_0048f97e:
    XOR ECX,ECX
physicalRuntime_0048f980:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_0048f984:
    MOV EDI,dword ptr [EBP + 0x4b8]
physicalRuntime_0048f98a:
    TEST EDI,EDI
physicalRuntime_0048f98c:
    FLD dword ptr [physicalRuntimeConstant008fad54]
physicalRuntime_0048f992:
    FLD dword ptr [physicalRuntimeConstant008fad54]
physicalRuntime_0048f998:
    FLD dword ptr [physicalRuntimeConstant008fad54]
physicalRuntime_0048f99e:
    JLE physicalRuntime_0048fa2d
physicalRuntime_0048f9a4:
    MOV dword ptr [ESP + 0x24],EAX
physicalRuntime_0048f9a8:
    MOV dword ptr [ESP + 0x20],EAX
physicalRuntime_0048f9ac:
    MOV dword ptr [ESP + 0x1c],EAX
physicalRuntime_0048f9b0:
    LEA EAX,[ECX + ECX*0x4]
physicalRuntime_0048f9b3:
    ADD EAX,EAX
physicalRuntime_0048f9b5:
    ADD EAX,EAX
physicalRuntime_0048f9b7:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0048f9ba:
    ADD EDX,EDX
physicalRuntime_0048f9bc:
    ADD EDX,EDX
physicalRuntime_0048f9be:
    ADD EDX,EDX
physicalRuntime_0048f9c0:
    SUB EDX,EAX
physicalRuntime_0048f9c2:
    MOV dword ptr [ESP + 0x5c],ESI
physicalRuntime_0048f9c6:
    JMP physicalRuntime_0048f9da
physicalRuntime_0048f9c8:
    FST dword ptr [ESP + 0x24]
physicalRuntime_0048f9cc:
    FXCH ST(2)
physicalRuntime_0048f9ce:
    FST dword ptr [ESP + 0x20]
physicalRuntime_0048f9d2:
    FXCH ST(1)
physicalRuntime_0048f9d4:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_0048f9d8:
    FXCH ST(2)
physicalRuntime_0048f9da:
    MOV ESI,dword ptr [EBP + 0x4bc]
physicalRuntime_0048f9e0:
    MOV EAX,dword ptr [EDX + ESI*0x1 + 0x90]
physicalRuntime_0048f9e7:
    LEA ESI,[EAX + EAX*0x1]
physicalRuntime_0048f9ea:
    ADD ESI,ESI
physicalRuntime_0048f9ec:
    SUB ESI,EAX
physicalRuntime_0048f9ee:
    LEA ESI,[EAX + ESI*0x4]
physicalRuntime_0048f9f1:
    LEA ESI,[EAX + ESI*0x4]
physicalRuntime_0048f9f4:
    MOV EAX,dword ptr [EBP + 0x1f4]
physicalRuntime_0048f9fa:
    ADD EDX,0x12c
physicalRuntime_0048fa00:
    FXCH ST(2)
physicalRuntime_0048fa02:
    FADD dword ptr [EAX + ESI*0x8 + 0x64]
physicalRuntime_0048fa06:
    INC ECX
physicalRuntime_0048fa07:
    CMP ECX,EDI
physicalRuntime_0048fa09:
    FXCH ST(1)
physicalRuntime_0048fa0b:
    FADD dword ptr [EAX + ESI*0x8 + 0x68]
physicalRuntime_0048fa0f:
    FXCH ST(2)
physicalRuntime_0048fa11:
    FADD dword ptr [EAX + ESI*0x8 + 0x6c]
physicalRuntime_0048fa15:
    JL physicalRuntime_0048f9c8
physicalRuntime_0048fa17:
    JMP physicalRuntime_0048fa23
physicalRuntime_0048fa19:
    ADD ESP,0x60
physicalRuntime_0048fa1c:
    POP EBX
physicalRuntime_0048fa1d:
    POP EBP
physicalRuntime_0048fa1e:
    POP ESI
physicalRuntime_0048fa1f:
    POP EDI
physicalRuntime_0048fa20:
    RET 0x8
physicalRuntime_0048fa23:
    MOV ESI,dword ptr [ESP + 0x5c]
physicalRuntime_0048fa27:
    FXCH ST(2)
physicalRuntime_0048fa29:
    FXCH ST(1)
physicalRuntime_0048fa2b:
    FXCH ST(2)
physicalRuntime_0048fa2d:
    MOV dword ptr [ESP + 0x2c],EDI
physicalRuntime_0048fa31:
    FILD dword ptr [ESP + 0x2c]
physicalRuntime_0048fa35:
    FDIV ST(3), ST(0)
physicalRuntime_0048fa37:
    FDIV ST(2), ST(0)
physicalRuntime_0048fa39:
    FDIVP ST(1), ST(0)
physicalRuntime_0048fa3b:
    FXCH ST(2)
physicalRuntime_0048fa3d:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_0048fa41:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0048fa45:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0048fa49:
    FNSTCW word ptr [ESP + 0x34]
physicalRuntime_0048fa4d:
    MOVZX EAX,word ptr [ESP + 0x34]
physicalRuntime_0048fa52:
    OR EAX,0xc00
physicalRuntime_0048fa57:
    MOV dword ptr [ESP + 0x3c],EAX
physicalRuntime_0048fa5b:
    FLDCW word ptr [ESP + 0x3c]
physicalRuntime_0048fa5f:
    FISTP dword ptr [ESP + 0x44]
physicalRuntime_0048fa63:
    FLDCW word ptr [ESP + 0x34]
physicalRuntime_0048fa67:
    MOV EAX,dword ptr [ESP + 0x44]
physicalRuntime_0048fa6b:
    CMP EAX,0xffffd8f0
physicalRuntime_0048fa70:
    JLE physicalRuntime_0048fac0
physicalRuntime_0048fa72:
    TEST EAX,EAX
physicalRuntime_0048fa74:
    JL physicalRuntime_0048fa82
physicalRuntime_0048fa76:
    FLD dword ptr [physicalRuntimeConstant008fad5c]
physicalRuntime_0048fa7c:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_0048fa80:
    JMP physicalRuntime_0048fac0
physicalRuntime_0048fa82:
    MOV dword ptr [ESP + 0x4c],EAX
physicalRuntime_0048fa86:
    FILD dword ptr [ESP + 0x4c]
physicalRuntime_0048fa8a:
    FMUL dword ptr [physicalRuntimeConstant008fad6c]
physicalRuntime_0048fa90:
    FSTP dword ptr [ESP]
physicalRuntime_0048fa93:
    CALL physicalRuntimeDependency007abc00
physicalRuntime_0048fa98:
    FLD dword ptr [physicalRuntimeConstant008fad5c]
physicalRuntime_0048fa9e:
    FCOM ST(1)
physicalRuntime_0048faa0:
    FNSTSW AX
physicalRuntime_0048faa2:
    SAHF
physicalRuntime_0048faa3:
    JNC physicalRuntime_0048faa9
physicalRuntime_0048faa5:
    FSTP ST(1)
physicalRuntime_0048faa7:
    JMP physicalRuntime_0048fabc
physicalRuntime_0048faa9:
    FSTP ST(0)
physicalRuntime_0048faab:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_0048faaf:
    FCOM ST(1)
physicalRuntime_0048fab1:
    FNSTSW AX
physicalRuntime_0048fab3:
    SAHF
physicalRuntime_0048fab4:
    FXCH ST(1)
physicalRuntime_0048fab6:
    JA physicalRuntime_0048faba
physicalRuntime_0048fab8:
    FST ST(1)
physicalRuntime_0048faba:
    FSTP ST(0)
physicalRuntime_0048fabc:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_0048fac0:
    LEA ECX,[ESI + 0x18]
physicalRuntime_0048fac3:
    ADD ESP,-0x14
physicalRuntime_0048fac6:
    MOV EAX,dword ptr [ESI + 0x50]
physicalRuntime_0048fac9:
    MOV dword ptr [ESP],EAX
physicalRuntime_0048facc:
    LEA EDX,[ESP + 0x30]
physicalRuntime_0048fad0:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_0048fad4:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0048fad8:
    MOV dword ptr [ESP + 0x8],EDX
physicalRuntime_0048fadc:
    MOV dword ptr [ESP + 0xc],EBX
physicalRuntime_0048fae0:
    MOV byte ptr [ESP + 0x10],0x1
physicalRuntime_0048fae5:
    CALL Native00691640
physicalRuntime_0048faea:
    FLD dword ptr [ESI + 0x58]
physicalRuntime_0048faed:
    FCOM dword ptr [EBP + 0x94]
physicalRuntime_0048faf3:
    FNSTSW AX
physicalRuntime_0048faf5:
    SAHF
physicalRuntime_0048faf6:
    JA physicalRuntime_0048fb04
physicalRuntime_0048faf8:
    FSTP ST(0)
physicalRuntime_0048fafa:
    ADD ESP,0x60
physicalRuntime_0048fafd:
    POP EBX
physicalRuntime_0048fafe:
    POP EBP
physicalRuntime_0048faff:
    POP ESI
physicalRuntime_0048fb00:
    POP EDI
physicalRuntime_0048fb01:
    RET 0x8
physicalRuntime_0048fb04:
    FLD dword ptr [physicalRuntimeConstant008fad54]
physicalRuntime_0048fb0a:
    XOR EAX,EAX
physicalRuntime_0048fb0c:
    XOR EDI,EDI
physicalRuntime_0048fb0e:
    FLD dword ptr [physicalRuntimeConstant008fad54]
physicalRuntime_0048fb14:
    MOV EBX,dword ptr [EBP + 0x4b8]
physicalRuntime_0048fb1a:
    TEST EBX,EBX
physicalRuntime_0048fb1c:
    FLD dword ptr [physicalRuntimeConstant008fad54]
physicalRuntime_0048fb22:
    JLE physicalRuntime_0048fb99
physicalRuntime_0048fb24:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_0048fb28:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0048fb2c:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_0048fb30:
    LEA EAX,[EDI + EDI*0x4]
physicalRuntime_0048fb33:
    ADD EAX,EAX
physicalRuntime_0048fb35:
    ADD EAX,EAX
physicalRuntime_0048fb37:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0048fb3a:
    ADD EDX,EDX
physicalRuntime_0048fb3c:
    ADD EDX,EDX
physicalRuntime_0048fb3e:
    ADD EDX,EDX
physicalRuntime_0048fb40:
    SUB EDX,EAX
physicalRuntime_0048fb42:
    JMP physicalRuntime_0048fb56
physicalRuntime_0048fb44:
    FST dword ptr [ESP + 0xc]
physicalRuntime_0048fb48:
    FXCH ST(2)
physicalRuntime_0048fb4a:
    FST dword ptr [ESP + 0x8]
physicalRuntime_0048fb4e:
    FXCH ST(1)
physicalRuntime_0048fb50:
    FST dword ptr [ESP + 0x4]
physicalRuntime_0048fb54:
    FXCH ST(2)
physicalRuntime_0048fb56:
    MOV EAX,dword ptr [EBP + 0x4bc]
physicalRuntime_0048fb5c:
    MOV EAX,dword ptr [EDX + EAX*0x1 + 0x90]
physicalRuntime_0048fb63:
    LEA ECX,[EAX + EAX*0x1]
physicalRuntime_0048fb66:
    ADD ECX,ECX
physicalRuntime_0048fb68:
    SUB ECX,EAX
physicalRuntime_0048fb6a:
    LEA ECX,[EAX + ECX*0x4]
physicalRuntime_0048fb6d:
    LEA ECX,[EAX + ECX*0x4]
physicalRuntime_0048fb70:
    MOV EAX,dword ptr [EBP + 0x1f4]
physicalRuntime_0048fb76:
    ADD EDX,0x12c
physicalRuntime_0048fb7c:
    FXCH ST(2)
physicalRuntime_0048fb7e:
    FADD dword ptr [EAX + ECX*0x8 + 0x64]
physicalRuntime_0048fb82:
    INC EDI
physicalRuntime_0048fb83:
    CMP EDI,EBX
physicalRuntime_0048fb85:
    FXCH ST(1)
physicalRuntime_0048fb87:
    FADD dword ptr [EAX + ECX*0x8 + 0x68]
physicalRuntime_0048fb8b:
    FXCH ST(2)
physicalRuntime_0048fb8d:
    FADD dword ptr [EAX + ECX*0x8 + 0x6c]
physicalRuntime_0048fb91:
    JL physicalRuntime_0048fb44
physicalRuntime_0048fb93:
    FXCH ST(2)
physicalRuntime_0048fb95:
    FXCH ST(1)
physicalRuntime_0048fb97:
    FXCH ST(2)
physicalRuntime_0048fb99:
    MOV dword ptr [ESP + 0x4c],EBX
physicalRuntime_0048fb9d:
    LEA EDX,[ESI + 0x30]
physicalRuntime_0048fba0:
    MOV ESI,dword ptr [ESI + 0x50]
physicalRuntime_0048fba3:
    FILD dword ptr [ESP + 0x4c]
physicalRuntime_0048fba7:
    FDIV ST(3), ST(0)
physicalRuntime_0048fba9:
    FDIV ST(2), ST(0)
physicalRuntime_0048fbab:
    FXCH ST(3)
physicalRuntime_0048fbad:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0048fbb1:
    FDIVRP ST(2), ST(0)
physicalRuntime_0048fbb3:
    MOV ECX,EDX
physicalRuntime_0048fbb5:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0048fbb9:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_0048fbbd:
    FLD dword ptr [EBP + 0x94]
physicalRuntime_0048fbc3:
    FSUB ST(1), ST(0)
physicalRuntime_0048fbc5:
    ADD ESP,-0x14
physicalRuntime_0048fbc8:
    FLD dword ptr [EBP + 0x98]
physicalRuntime_0048fbce:
    FSUBRP ST(1), ST(0)
physicalRuntime_0048fbd0:
    FDIVP ST(1), ST(0)
physicalRuntime_0048fbd2:
    MOV dword ptr [ESP],ESI
physicalRuntime_0048fbd5:
    LEA EAX,[ESP + 0x18]
physicalRuntime_0048fbd9:
    LEA EBP,[EBP + 0x168]
physicalRuntime_0048fbdf:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0048fbe3:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0048fbe7:
    MOV dword ptr [ESP + 0xc],EBP
physicalRuntime_0048fbeb:
    MOV byte ptr [ESP + 0x10],0x0
physicalRuntime_0048fbf0:
    CALL Native00691640
physicalRuntime_0048fbf5:
    ADD ESP,0x60
physicalRuntime_0048fbf8:
    POP EBX
physicalRuntime_0048fbf9:
    POP EBP
physicalRuntime_0048fbfa:
    POP ESI
physicalRuntime_0048fbfb:
    POP EDI
physicalRuntime_0048fbfc:
    RET 0x8
physicalRuntime_0048fbff:
    LEA ECX,[ESI + 0x18]
physicalRuntime_0048fc02:
    CALL Native006925d4
physicalRuntime_0048fc07:
    JMP physicalRuntime_0048faea
physicalRuntime_0048fc0c:
    FNSTCW word ptr [ESP + 0x34]
physicalRuntime_0048fc10:
    MOVZX EAX,word ptr [ESP + 0x34]
physicalRuntime_0048fc15:
    OR EAX,0xc00
physicalRuntime_0048fc1a:
    MOV dword ptr [ESP + 0x3c],EAX
physicalRuntime_0048fc1e:
    FLDCW word ptr [ESP + 0x3c]
physicalRuntime_0048fc22:
    FISTP dword ptr [ESP + 0x44]
physicalRuntime_0048fc26:
    FLDCW word ptr [ESP + 0x34]
physicalRuntime_0048fc2a:
    MOV EAX,dword ptr [ESP + 0x44]
physicalRuntime_0048fc2e:
    CMP EAX,0xffffd8f0
physicalRuntime_0048fc33:
    JLE physicalRuntime_0048fc7f
physicalRuntime_0048fc35:
    TEST EAX,EAX
physicalRuntime_0048fc37:
    JL physicalRuntime_0048fc41
physicalRuntime_0048fc39:
    FLD dword ptr [physicalRuntimeConstant008fad5c]
physicalRuntime_0048fc3f:
    JMP physicalRuntime_0048fc85
physicalRuntime_0048fc41:
    MOV dword ptr [ESP + 0x4c],EAX
physicalRuntime_0048fc45:
    FILD dword ptr [ESP + 0x4c]
physicalRuntime_0048fc49:
    FMUL dword ptr [physicalRuntimeConstant008fad6c]
physicalRuntime_0048fc4f:
    FSTP dword ptr [ESP]
physicalRuntime_0048fc52:
    CALL physicalRuntimeDependency007abc00
physicalRuntime_0048fc57:
    FLD dword ptr [physicalRuntimeConstant008fad5c]
physicalRuntime_0048fc5d:
    FCOM ST(1)
physicalRuntime_0048fc5f:
    FNSTSW AX
physicalRuntime_0048fc61:
    SAHF
physicalRuntime_0048fc62:
    JNC physicalRuntime_0048fc68
physicalRuntime_0048fc64:
    FSTP ST(1)
physicalRuntime_0048fc66:
    JMP physicalRuntime_0048fc85
physicalRuntime_0048fc68:
    FSTP ST(0)
physicalRuntime_0048fc6a:
    FLD dword ptr [physicalRuntimeConstant008fad54]
physicalRuntime_0048fc70:
    FCOM ST(1)
physicalRuntime_0048fc72:
    FNSTSW AX
physicalRuntime_0048fc74:
    SAHF
physicalRuntime_0048fc75:
    FXCH ST(1)
physicalRuntime_0048fc77:
    JA physicalRuntime_0048fc7b
physicalRuntime_0048fc79:
    FST ST(1)
physicalRuntime_0048fc7b:
    FSTP ST(0)
physicalRuntime_0048fc7d:
    JMP physicalRuntime_0048fc85
physicalRuntime_0048fc7f:
    FLD dword ptr [physicalRuntimeConstant008fad54]
physicalRuntime_0048fc85:
    ADD ESP,-0x14
physicalRuntime_0048fc88:
    MOV EAX,dword ptr [ESI + 0x50]
physicalRuntime_0048fc8b:
    LEA EDX,[ESP + 0x24]
physicalRuntime_0048fc8f:
    MOV dword ptr [ESP],EAX
physicalRuntime_0048fc92:
    LEA EBX,[EBP + 0x168]
physicalRuntime_0048fc98:
    MOV ECX,ESI
physicalRuntime_0048fc9a:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0048fc9e:
    MOV dword ptr [ESP + 0x8],EDX
physicalRuntime_0048fca2:
    MOV dword ptr [ESP + 0xc],EBX
physicalRuntime_0048fca6:
    MOV byte ptr [ESP + 0x10],0x1
physicalRuntime_0048fcab:
    CALL Native00691640
physicalRuntime_0048fcb0:
    JMP physicalRuntime_0048f91e
physicalRuntime_0048fcb5:
    FSTP ST(0)
physicalRuntime_0048fcb7:
    FSTP ST(1)
physicalRuntime_0048fcb9:
    JMP physicalRuntime_0048f887
