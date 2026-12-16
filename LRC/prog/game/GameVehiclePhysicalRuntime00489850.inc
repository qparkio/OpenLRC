//Complete original00489850; recovery\native\output\garage_physical_lifecycle_tables\function_00489850.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00489850:
    PUSH EBP
physicalRuntime_00489851:
    MOV EBP,ESP
physicalRuntime_00489853:
    PUSH -0x1
physicalRuntime_00489855:
    PUSH offset lrcPhysicalRuntimeHandler00489850
physicalRuntime_0048985a:
    MOV EAX,FS:[0x0]
physicalRuntime_00489860:
    PUSH EAX
physicalRuntime_00489861:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_00489868:
    SUB ESP,0x58
physicalRuntime_0048986b:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_0048986e:
    MOV dword ptr [EBP + -0x38],EDI
physicalRuntime_00489871:
    MOV dword ptr [EBP + -0x34],ESI
physicalRuntime_00489874:
    MOV dword ptr [EBP + -0x30],EBX
physicalRuntime_00489877:
    MOV dword ptr [EBP + -0x14],ECX
physicalRuntime_0048987a:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_0048987d:
    TEST EAX,EAX
physicalRuntime_0048987f:
    JZ physicalRuntime_004898d6
physicalRuntime_00489881:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_00489884:
    MOV EDX,dword ptr [EAX + 0x88]
physicalRuntime_0048988a:
    TEST EDX,EDX
physicalRuntime_0048988c:
    JZ physicalRuntime_004898aa
physicalRuntime_0048988e:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_00489891:
    CMP dword ptr [EAX + 0x7c],0x0
physicalRuntime_00489895:
    JZ physicalRuntime_004898ef
physicalRuntime_00489897:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_0048989a:
    MOV EBX,dword ptr [ECX]
physicalRuntime_0048989c:
    MOV EAX,dword ptr [EBP + 0xc]
physicalRuntime_0048989f:
    PUSH EAX
physicalRuntime_004898a0:
    MOV EDX,dword ptr [EBP + 0x8]
physicalRuntime_004898a3:
    PUSH EDX
physicalRuntime_004898a4:
    CALL dword ptr [EBX + 0xa4]
physicalRuntime_004898aa:
    XOR EBX,EBX
physicalRuntime_004898ac:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_004898af:
    CMP dword ptr [EAX + 0x4],0x0
physicalRuntime_004898b3:
    JLE physicalRuntime_004898d6
physicalRuntime_004898b5:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_004898b8:
    MOV ESI,dword ptr [EAX + 0x8]
physicalRuntime_004898bb:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_004898be:
    MOV EDI,dword ptr [ECX]
physicalRuntime_004898c0:
    MOV EDX,dword ptr [EBP + 0xc]
physicalRuntime_004898c3:
    PUSH EDX
physicalRuntime_004898c4:
    PUSH dword ptr [ESI + EBX*0x4]
physicalRuntime_004898c7:
    CALL dword ptr [EDI + 0xa0]
physicalRuntime_004898cd:
    INC EBX
physicalRuntime_004898ce:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_004898d1:
    CMP EBX,dword ptr [EAX + 0x4]
physicalRuntime_004898d4:
    JL physicalRuntime_004898b5
physicalRuntime_004898d6:
    MOV EDI,dword ptr [EBP + -0x38]
physicalRuntime_004898d9:
    MOV ESI,dword ptr [EBP + -0x34]
physicalRuntime_004898dc:
    MOV EBX,dword ptr [EBP + -0x30]
physicalRuntime_004898df:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_004898e2:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_004898e9:
    MOV ESP,EBP
physicalRuntime_004898eb:
    POP EBP
physicalRuntime_004898ec:
    RET 0x8
physicalRuntime_004898ef:
    PUSH 0x6
physicalRuntime_004898f1:
    PUSH offset physicalRuntimeText009c8008
physicalRuntime_004898f6:
    PUSH EDX
physicalRuntime_004898f7:
    CALL physicalRuntimeDependency007bee4d
physicalRuntime_004898fc:
    ADD ESP,0xc
physicalRuntime_004898ff:
    TEST EAX,EAX
physicalRuntime_00489901:
    JNZ physicalRuntime_00489897
physicalRuntime_00489903:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_00489906:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00489908:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_0048990b:
    PUSH dword ptr [EAX + 0x10]
physicalRuntime_0048990e:
    CALL dword ptr [EDX + 0x98]
physicalRuntime_00489914:
    LEA ECX,[EAX + EAX*0x1]
physicalRuntime_00489917:
    ADD ECX,ECX
physicalRuntime_00489919:
    SUB ECX,EAX
physicalRuntime_0048991b:
    LEA ESI,[EAX + ECX*0x4]
physicalRuntime_0048991e:
    LEA EAX,[EAX + ESI*0x4]
physicalRuntime_00489921:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_00489924:
    MOV dword ptr [EBP + -0x1c],EAX
physicalRuntime_00489927:
    ADD EDX,EDX
physicalRuntime_00489929:
    ADD EDX,EDX
physicalRuntime_0048992b:
    MOV dword ptr [EBP + -0x20],EDX
physicalRuntime_0048992e:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00489931:
    MOV EBX,dword ptr [EAX + 0x1f4]
physicalRuntime_00489937:
    MOV dword ptr [EBP + -0x18],EBX
physicalRuntime_0048993a:
    MOV EDI,dword ptr [EBP + 0x8]
physicalRuntime_0048993d:
    MOV ESI,0xffffffff
physicalRuntime_00489942:
    FLD dword ptr [EDI + 0x68]
physicalRuntime_00489945:
    XOR ECX,ECX
physicalRuntime_00489947:
    MOV EDX,dword ptr [EAX + 0x1c0]
physicalRuntime_0048994d:
    FLD dword ptr [EDI + 0x6c]
physicalRuntime_00489950:
    TEST EDX,EDX
physicalRuntime_00489952:
    FLD dword ptr [EDI + 0x70]
physicalRuntime_00489955:
    FLD dword ptr [physicalRuntimeConstant008fab98]
physicalRuntime_0048995b:
    JLE physicalRuntime_008a9fe3
physicalRuntime_00489961:
    MOV EDI,dword ptr [EAX + 0x1c4]
physicalRuntime_00489967:
    LEA EBX,[ECX + ECX*0x1]
physicalRuntime_0048996a:
    ADD EBX,EBX
physicalRuntime_0048996c:
    ADD EBX,EBX
physicalRuntime_0048996e:
    FLD dword ptr [EDI + EBX*0x8 + 0x20]
physicalRuntime_00489972:
    FSUB st(0), ST(4)
physicalRuntime_00489974:
    FMUL st(0), ST(0)
physicalRuntime_00489976:
    FLD dword ptr [EDI + EBX*0x8 + 0x24]
physicalRuntime_0048997a:
    FSUB st(0), ST(4)
physicalRuntime_0048997c:
    FMUL st(0), ST(0)
physicalRuntime_0048997e:
    FLD dword ptr [EDI + EBX*0x8 + 0x28]
physicalRuntime_00489982:
    FSUB st(0), ST(4)
physicalRuntime_00489984:
    FXCH ST(1)
physicalRuntime_00489986:
    FADDP ST(2), ST(0)
physicalRuntime_00489988:
    FMUL st(0), ST(0)
physicalRuntime_0048998a:
    FADDP ST(1), ST(0)
physicalRuntime_0048998c:
    FCOM ST(1)
physicalRuntime_0048998e:
    FNSTSW AX
physicalRuntime_00489990:
    SAHF
physicalRuntime_00489991:
    JNC physicalRuntime_00489997
physicalRuntime_00489993:
    FST ST(1)
physicalRuntime_00489995:
    MOV ESI,ECX
physicalRuntime_00489997:
    FSTP ST(0)
physicalRuntime_00489999:
    INC ECX
physicalRuntime_0048999a:
    CMP ECX,EDX
physicalRuntime_0048999c:
    JL physicalRuntime_00489967
physicalRuntime_0048999e:
    FSTP ST(1)
physicalRuntime_004899a0:
    FSTP ST(1)
physicalRuntime_004899a2:
    FSTP ST(1)
physicalRuntime_004899a4:
    FSTP ST(0)
physicalRuntime_004899a6:
    MOV dword ptr [EBP + -0x3c],ESI
physicalRuntime_004899a9:
    TEST ESI,ESI
physicalRuntime_004899ab:
    JL physicalRuntime_00489cf5
physicalRuntime_004899b1:
    ADD ESI,ESI
physicalRuntime_004899b3:
    ADD ESI,ESI
physicalRuntime_004899b5:
    ADD ESI,ESI
physicalRuntime_004899b7:
    ADD ESI,ESI
physicalRuntime_004899b9:
    ADD ESI,ESI
physicalRuntime_004899bb:
    ADD ESI,ESI
physicalRuntime_004899bd:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_004899c0:
    MOV EDX,dword ptr [EBP + 0x8]
physicalRuntime_004899c3:
    MOV EDI,dword ptr [EDX + 0x88]
physicalRuntime_004899c9:
    ADD ESI,dword ptr [EAX + 0x1c4]
physicalRuntime_004899cf:
    MOV DL,byte ptr [EDI]
physicalRuntime_004899d1:
    INC EDI
physicalRuntime_004899d2:
    MOV byte ptr [ESI],DL
physicalRuntime_004899d4:
    INC ESI
physicalRuntime_004899d5:
    TEST DL,DL
physicalRuntime_004899d7:
    JNZ physicalRuntime_004899cf
physicalRuntime_004899d9:
    LEA ECX,[EBP + -0x64]
physicalRuntime_004899dc:
    CALL physicalRuntimeDependency00797934
physicalRuntime_004899e1:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_004899e8:
    PUSH offset physicalRuntimeText009c1ad8
physicalRuntime_004899ed:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_004899f0:
    LEA ECX,[EBP + -0x64]
physicalRuntime_004899f3:
    PUSH dword ptr [EAX + 0x8c]
physicalRuntime_004899f9:
    CALL physicalRuntimeDependency00799114
physicalRuntime_004899fe:
    TEST EAX,EAX
physicalRuntime_00489a00:
    JZ physicalRuntime_00489a58
physicalRuntime_00489a02:
    PUSH 0x3f800000
physicalRuntime_00489a07:
    LEA ECX,[EBP + -0x64]
physicalRuntime_00489a0a:
    PUSH offset physicalRuntimeText009c7fd0
physicalRuntime_00489a0f:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_00489a14:
    MOV ECX,dword ptr [EBP + -0x3c]
physicalRuntime_00489a17:
    ADD ECX,ECX
physicalRuntime_00489a19:
    ADD ECX,ECX
physicalRuntime_00489a1b:
    ADD ECX,ECX
physicalRuntime_00489a1d:
    MOV EBX,dword ptr [EBP + -0x14]
physicalRuntime_00489a20:
    MOV EDX,dword ptr [EBX + 0x1c4]
physicalRuntime_00489a26:
    FSTP dword ptr [EDX + ECX*0x8 + 0x38]
physicalRuntime_00489a2a:
    MOV ECX,dword ptr [EBP + -0x3c]
physicalRuntime_00489a2d:
    MOV EDX,dword ptr [EBX + 0x1c4]
physicalRuntime_00489a33:
    ADD ECX,ECX
physicalRuntime_00489a35:
    ADD ECX,ECX
physicalRuntime_00489a37:
    ADD ECX,ECX
physicalRuntime_00489a39:
    FLD dword ptr [EDX + ECX*0x8 + 0x38]
physicalRuntime_00489a3d:
    FCOM dword ptr [physicalRuntimeConstant008faba0]
physicalRuntime_00489a43:
    FNSTSW AX
physicalRuntime_00489a45:
    SAHF
physicalRuntime_00489a46:
    JZ physicalRuntime_00489bc2
physicalRuntime_00489a4c:
    FLD dword ptr [physicalRuntimeConstant008fab9c]
physicalRuntime_00489a52:
    FDIVRP ST(1), ST(0)
physicalRuntime_00489a54:
    FSTP dword ptr [EDX + ECX*0x8 + 0x3c]
physicalRuntime_00489a58:
    XOR EDX,EDX
physicalRuntime_00489a5a:
    MOV ECX,dword ptr [EBP + -0x20]
physicalRuntime_00489a5d:
    MOV EAX,dword ptr [EBP + -0x18]
physicalRuntime_00489a60:
    LEA EBX,[EAX + ECX*0x1 + 0x78]
physicalRuntime_00489a64:
    MOV EAX,dword ptr [EBX + 0x4]
physicalRuntime_00489a67:
    TEST EAX,EAX
physicalRuntime_00489a69:
    MOV dword ptr [EBP + -0x20],EBX
physicalRuntime_00489a6c:
    JLE physicalRuntime_00489a88
physicalRuntime_00489a6e:
    MOV ESI,dword ptr [EBP + -0x3c]
physicalRuntime_00489a71:
    MOV EBX,dword ptr [EBP + -0x1c]
physicalRuntime_00489a74:
    MOV ECX,dword ptr [EBP + -0x18]
physicalRuntime_00489a77:
    MOV ECX,dword ptr [ECX + EBX*0x8 + 0x80]
physicalRuntime_00489a7e:
    CMP ESI,dword ptr [ECX + EDX*0x4]
physicalRuntime_00489a81:
    JZ physicalRuntime_00489a88
physicalRuntime_00489a83:
    INC EDX
physicalRuntime_00489a84:
    CMP EDX,EAX
physicalRuntime_00489a86:
    JL physicalRuntime_00489a7e
physicalRuntime_00489a88:
    CMP EDX,EAX
physicalRuntime_00489a8a:
    JL physicalRuntime_00489b50
physicalRuntime_00489a90:
    LEA ESI,[EAX + 0x1]
physicalRuntime_00489a93:
    MOV ECX,dword ptr [EBP + -0x1c]
physicalRuntime_00489a96:
    MOV EDX,dword ptr [EBP + -0x18]
physicalRuntime_00489a99:
    MOV EDX,dword ptr [EDX + ECX*0x8 + 0x78]
physicalRuntime_00489a9d:
    CMP ESI,EDX
physicalRuntime_00489a9f:
    JG physicalRuntime_00489ac3
physicalRuntime_00489aa1:
    LEA ESI,[EAX + EAX*0x1]
physicalRuntime_00489aa4:
    ADD ESI,ESI
physicalRuntime_00489aa6:
    MOV EDX,dword ptr [EBP + -0x18]
physicalRuntime_00489aa9:
    ADD ESI,dword ptr [EDX + ECX*0x8 + 0x80]
physicalRuntime_00489ab0:
    MOV EBX,dword ptr [EBP + -0x3c]
physicalRuntime_00489ab3:
    MOV dword ptr [ESI],EBX
physicalRuntime_00489ab5:
    MOV ESI,dword ptr [EDX + ECX*0x8 + 0x7c]
physicalRuntime_00489ab9:
    INC ESI
physicalRuntime_00489aba:
    MOV dword ptr [EDX + ECX*0x8 + 0x7c],ESI
physicalRuntime_00489abe:
    JMP physicalRuntime_00489b4c
physicalRuntime_00489ac3:
    JLE physicalRuntime_00489ae0
physicalRuntime_00489ac5:
    ADD ESI,0x7
physicalRuntime_00489ac8:
    MOV EAX,0x80000001
physicalRuntime_00489acd:
    IMUL ESI
physicalRuntime_00489acf:
    ADD EDX,ESI
physicalRuntime_00489ad1:
    SAR EDX,0x2
physicalRuntime_00489ad4:
    SAR ESI,0x1f
physicalRuntime_00489ad7:
    SUB EDX,ESI
physicalRuntime_00489ad9:
    ADD EDX,EDX
physicalRuntime_00489adb:
    ADD EDX,EDX
physicalRuntime_00489add:
    LEA ESI,[EDX + EDX*0x1]
physicalRuntime_00489ae0:
    MOV EDX,ECX
physicalRuntime_00489ae2:
    MOV EAX,dword ptr [EBP + -0x18]
physicalRuntime_00489ae5:
    MOV EBX,dword ptr [EAX + EDX*0x8 + 0x84]
physicalRuntime_00489aec:
    ADD ESI,ESI
physicalRuntime_00489aee:
    ADD ESI,ESI
physicalRuntime_00489af0:
    MOV EDI,dword ptr [EBX]
physicalRuntime_00489af2:
    PUSH ESI
physicalRuntime_00489af3:
    MOV ECX,EBX
physicalRuntime_00489af5:
    PUSH dword ptr [EAX + EDX*0x8 + 0x80]
physicalRuntime_00489afc:
    CALL dword ptr [EDI + 0x20]
physicalRuntime_00489aff:
    MOV dword ptr [EBP + -0x28],EAX
physicalRuntime_00489b02:
    MOV EDX,dword ptr [EBX]
physicalRuntime_00489b04:
    MOV ECX,EBX
physicalRuntime_00489b06:
    PUSH EAX
physicalRuntime_00489b07:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_00489b0a:
    MOV EDX,dword ptr [EBP + -0x28]
physicalRuntime_00489b0d:
    TEST EDX,EDX
physicalRuntime_00489b0f:
    JZ physicalRuntime_00489b64
physicalRuntime_00489b11:
    SHR EAX,0x2
physicalRuntime_00489b14:
    MOV ECX,dword ptr [EBP + -0x1c]
physicalRuntime_00489b17:
    MOV EDX,dword ptr [EBP + -0x18]
physicalRuntime_00489b1a:
    MOV dword ptr [EDX + ECX*0x8 + 0x78],EAX
physicalRuntime_00489b1e:
    MOV EAX,dword ptr [EBP + -0x28]
physicalRuntime_00489b21:
    MOV dword ptr [EDX + ECX*0x8 + 0x80],EAX
physicalRuntime_00489b28:
    MOV ECX,dword ptr [EDX + ECX*0x8 + 0x7c]
physicalRuntime_00489b2c:
    MOV EAX,ECX
physicalRuntime_00489b2e:
    ADD ECX,ECX
physicalRuntime_00489b30:
    ADD ECX,ECX
physicalRuntime_00489b32:
    MOV EDX,dword ptr [EBP + -0x3c]
physicalRuntime_00489b35:
    ADD ECX,dword ptr [EBP + -0x28]
physicalRuntime_00489b38:
    MOV dword ptr [ECX],EDX
physicalRuntime_00489b3a:
    MOV ECX,dword ptr [EBP + -0x1c]
physicalRuntime_00489b3d:
    MOV EDX,dword ptr [EBP + -0x18]
physicalRuntime_00489b40:
    MOV ECX,dword ptr [EDX + ECX*0x8 + 0x7c]
physicalRuntime_00489b44:
    INC ECX
physicalRuntime_00489b45:
    MOV EBX,dword ptr [EBP + -0x1c]
physicalRuntime_00489b48:
    MOV dword ptr [EDX + EBX*0x8 + 0x7c],ECX
physicalRuntime_00489b4c:
    TEST EAX,EAX
physicalRuntime_00489b4e:
    JL physicalRuntime_00489b90
physicalRuntime_00489b50:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_00489b57:
    LEA ECX,[EBP + -0x64]
physicalRuntime_00489b5a:
    CALL physicalRuntimeDependency00797dc0
physicalRuntime_00489b5f:
    JMP physicalRuntime_004898aa
physicalRuntime_00489b64:
    MOV EDX,dword ptr [EBP + -0x20]
physicalRuntime_00489b67:
    LEA ECX,[EDX + 0x8]
physicalRuntime_00489b6a:
    LEA EDI,[EDX + 0x4]
physicalRuntime_00489b6d:
    LEA EAX,[EBP + -0x3c]
physicalRuntime_00489b70:
    MOV ESI,dword ptr [EBP + -0x1c]
physicalRuntime_00489b73:
    MOV EBX,dword ptr [EBP + -0x18]
physicalRuntime_00489b76:
    PUSH 0x8
physicalRuntime_00489b78:
    PUSH EAX
physicalRuntime_00489b79:
    PUSH 0x4
physicalRuntime_00489b7b:
    PUSH 0x1
physicalRuntime_00489b7d:
    PUSH dword ptr [EBX + ESI*0x8 + 0x7c]
physicalRuntime_00489b81:
    PUSH dword ptr [EBX + ESI*0x8 + 0x84]
physicalRuntime_00489b88:
    PUSH EDI
physicalRuntime_00489b89:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_00489b8e:
    JMP physicalRuntime_00489b4c
physicalRuntime_00489b90:
    MOV ECX,offset physicalRuntimeText009c7e20
physicalRuntime_00489b95:
    MOV EDX,0x7c8
physicalRuntime_00489b9a:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00489b9f:
    PUSH offset physicalRuntimeText009c7ff4
physicalRuntime_00489ba4:
    PUSH offset physicalRuntimeText009c7fd8
physicalRuntime_00489ba9:
    PUSH 0x7c8
physicalRuntime_00489bae:
    PUSH offset physicalRuntimeText009c7e20
physicalRuntime_00489bb3:
    PUSH offset physicalRuntimeText009bdd44
physicalRuntime_00489bb8:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00489bbd:
    ADD ESP,0x14
physicalRuntime_00489bc0:
    JMP physicalRuntime_00489b50
physicalRuntime_00489bc2:
    FSTP ST(0)
physicalRuntime_00489bc4:
    XOR EBX,EBX
physicalRuntime_00489bc6:
    MOV dword ptr [EDX + ECX*0x8 + 0x3c],EBX
physicalRuntime_00489bca:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_00489bcd:
    LEA EAX,[ECX + 0x1cc]
physicalRuntime_00489bd3:
    MOV EDX,dword ptr [ECX + 0x1d0]
physicalRuntime_00489bd9:
    MOV dword ptr [EBP + -0x2c],EAX
physicalRuntime_00489bdc:
    LEA EBX,[EDX + 0x1]
physicalRuntime_00489bdf:
    MOV EAX,dword ptr [ECX + 0x1cc]
physicalRuntime_00489be5:
    MOV dword ptr [EBP + -0x28],EDX
physicalRuntime_00489be8:
    CMP EBX,EAX
physicalRuntime_00489bea:
    JG physicalRuntime_00489bff
physicalRuntime_00489bec:
    MOV EAX,ECX
physicalRuntime_00489bee:
    MOV EDX,dword ptr [EAX + 0x1d4]
physicalRuntime_00489bf4:
    MOV dword ptr [EAX + 0x1d0],EBX
physicalRuntime_00489bfa:
    MOV dword ptr [EBP + -0x24],EDX
physicalRuntime_00489bfd:
    JMP physicalRuntime_00489c75
physicalRuntime_00489bff:
    JLE physicalRuntime_00489c1c
physicalRuntime_00489c01:
    ADD EBX,0x7
physicalRuntime_00489c04:
    MOV EAX,0x80000001
physicalRuntime_00489c09:
    IMUL EBX
physicalRuntime_00489c0b:
    ADD EDX,EBX
physicalRuntime_00489c0d:
    SAR EDX,0x2
physicalRuntime_00489c10:
    SAR EBX,0x1f
physicalRuntime_00489c13:
    SUB EDX,EBX
physicalRuntime_00489c15:
    ADD EDX,EDX
physicalRuntime_00489c17:
    ADD EDX,EDX
physicalRuntime_00489c19:
    LEA EBX,[EDX + EDX*0x1]
physicalRuntime_00489c1c:
    MOV EAX,ECX
physicalRuntime_00489c1e:
    MOV ECX,dword ptr [EAX + 0x1d8]
physicalRuntime_00489c24:
    ADD EBX,EBX
physicalRuntime_00489c26:
    MOV dword ptr [EBP + -0x28],ECX
physicalRuntime_00489c29:
    ADD EBX,EBX
physicalRuntime_00489c2b:
    ADD EBX,EBX
physicalRuntime_00489c2d:
    ADD EBX,EBX
physicalRuntime_00489c2f:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00489c31:
    PUSH EBX
physicalRuntime_00489c32:
    PUSH dword ptr [EAX + 0x1d4]
physicalRuntime_00489c38:
    CALL dword ptr [EDX + 0x20]
physicalRuntime_00489c3b:
    MOV dword ptr [EBP + -0x24],EAX
physicalRuntime_00489c3e:
    MOV ECX,dword ptr [EBP + -0x28]
physicalRuntime_00489c41:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00489c43:
    PUSH EAX
physicalRuntime_00489c44:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_00489c47:
    MOV EDX,dword ptr [EBP + -0x24]
physicalRuntime_00489c4a:
    TEST EDX,EDX
physicalRuntime_00489c4c:
    JZ physicalRuntime_00489cb8
physicalRuntime_00489c4e:
    SHR EAX,0x4
physicalRuntime_00489c51:
    MOV EBX,dword ptr [EBP + -0x14]
physicalRuntime_00489c54:
    MOV EDX,dword ptr [EBX + 0x1d0]
physicalRuntime_00489c5a:
    MOV dword ptr [EBX + 0x1cc],EAX
physicalRuntime_00489c60:
    MOV EAX,dword ptr [EBP + -0x24]
physicalRuntime_00489c63:
    LEA ECX,[EDX + 0x1]
physicalRuntime_00489c66:
    MOV dword ptr [EBX + 0x1d4],EAX
physicalRuntime_00489c6c:
    MOV dword ptr [EBP + -0x28],EDX
physicalRuntime_00489c6f:
    MOV dword ptr [EBX + 0x1d0],ECX
physicalRuntime_00489c75:
    MOV ESI,dword ptr [EBP + -0x3c]
physicalRuntime_00489c78:
    MOV EBX,dword ptr [EBP + -0x28]
physicalRuntime_00489c7b:
    ADD EBX,EBX
physicalRuntime_00489c7d:
    MOV EDI,dword ptr [EBP + -0x24]
physicalRuntime_00489c80:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00489c83:
    MOV dword ptr [EDI + EBX*0x8],ESI
physicalRuntime_00489c86:
    MOV ECX,dword ptr [EBP + -0x3c]
physicalRuntime_00489c89:
    ADD ECX,ECX
physicalRuntime_00489c8b:
    ADD ECX,ECX
physicalRuntime_00489c8d:
    ADD ECX,ECX
physicalRuntime_00489c8f:
    MOV EDX,dword ptr [EAX + 0x1c4]
physicalRuntime_00489c95:
    MOV EAX,dword ptr [EAX + 0x1d4]
physicalRuntime_00489c9b:
    MOV ESI,dword ptr [EDX + ECX*0x8 + 0x20]
physicalRuntime_00489c9f:
    MOV dword ptr [EAX + EBX*0x8 + 0x4],ESI
physicalRuntime_00489ca3:
    MOV ESI,dword ptr [EDX + ECX*0x8 + 0x24]
physicalRuntime_00489ca7:
    MOV dword ptr [EAX + EBX*0x8 + 0x8],ESI
physicalRuntime_00489cab:
    MOV EDX,dword ptr [EDX + ECX*0x8 + 0x28]
physicalRuntime_00489caf:
    MOV dword ptr [EAX + EBX*0x8 + 0xc],EDX
physicalRuntime_00489cb3:
    JMP physicalRuntime_00489a58
physicalRuntime_00489cb8:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00489cbb:
    LEA ECX,[EAX + 0x1d4]
physicalRuntime_00489cc1:
    LEA EBX,[EAX + 0x1d0]
physicalRuntime_00489cc7:
    PUSH 0x8
physicalRuntime_00489cc9:
    MOV EDX,dword ptr [EBP + -0x2c]
physicalRuntime_00489ccc:
    PUSH 0x0
physicalRuntime_00489cce:
    PUSH 0x10
physicalRuntime_00489cd0:
    PUSH 0x1
physicalRuntime_00489cd2:
    PUSH dword ptr [EAX + 0x1d0]
physicalRuntime_00489cd8:
    PUSH dword ptr [EAX + 0x1d8]
physicalRuntime_00489cde:
    PUSH EBX
physicalRuntime_00489cdf:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_00489ce4:
    MOV dword ptr [EBP + -0x28],EAX
physicalRuntime_00489ce7:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00489cea:
    MOV EDX,dword ptr [EAX + 0x1d4]
physicalRuntime_00489cf0:
    MOV dword ptr [EBP + -0x24],EDX
physicalRuntime_00489cf3:
    JMP physicalRuntime_00489c75
physicalRuntime_00489cf5:
    MOV ECX,offset physicalRuntimeText009c7e20
physicalRuntime_00489cfa:
    MOV EDX,0x7b0
physicalRuntime_00489cff:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00489d04:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_00489d07:
    MOV EAX,dword ptr [EAX + 0x10]
physicalRuntime_00489d0a:
    TEST EAX,EAX
physicalRuntime_00489d0c:
    JZ physicalRuntime_00489d33
physicalRuntime_00489d0e:
    MOV EAX,dword ptr [EAX + 0x88]
physicalRuntime_00489d14:
    PUSH EAX
physicalRuntime_00489d15:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_00489d18:
    PUSH dword ptr [EAX + 0x88]
physicalRuntime_00489d1e:
    PUSH offset physicalRuntimeText009c7fa4
physicalRuntime_00489d23:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00489d28:
    ADD ESP,0xc
physicalRuntime_00489d2b:
    MOV ESI,dword ptr [EBP + -0x3c]
physicalRuntime_00489d2e:
    JMP physicalRuntime_004899b1
physicalRuntime_00489d33:
    MOV EAX,offset physicalRuntimeText009c7fcc
physicalRuntime_00489d38:
    JMP physicalRuntime_00489d14
physicalRuntime_008a9fe3:
    FSTP ST(1)
physicalRuntime_008a9fe5:
    FSTP ST(1)
physicalRuntime_008a9fe7:
    FSTP ST(1)
physicalRuntime_008a9fe9:
    FSTP ST(0)
physicalRuntime_008a9feb:
    JMP physicalRuntime_004899a6
