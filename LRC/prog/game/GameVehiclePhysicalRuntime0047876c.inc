//Complete original0047876c; recovery\native\output\garage_physical_lifecycle_tables\function_0047876c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0047876c:
    PUSH EBP
physicalRuntime_0047876d:
    SUB ESP,0x134
physicalRuntime_00478773:
    MOV EBP,ECX
physicalRuntime_00478775:
    TEST dword ptr [EBP + 0x250],0x801
physicalRuntime_0047877f:
    JZ physicalRuntime_00478789
physicalRuntime_00478781:
    ADD ESP,0x134
physicalRuntime_00478787:
    POP EBP
physicalRuntime_00478788:
    RET
physicalRuntime_00478789:
    MOV EAX,dword ptr [EBP]
physicalRuntime_0047878c:
    MOV ECX,EBP
physicalRuntime_0047878e:
    CALL dword ptr [EAX + 0x3c]
physicalRuntime_00478791:
    MOV EAX,0x7f7fffff
physicalRuntime_00478796:
    MOV EDX,0xff7fffff
physicalRuntime_0047879b:
    MOV dword ptr [ESP + 0x24],EAX
physicalRuntime_0047879f:
    MOV dword ptr [ESP + 0x28],EAX
physicalRuntime_004787a3:
    MOV dword ptr [ESP + 0x2c],EAX
physicalRuntime_004787a7:
    XOR EAX,EAX
physicalRuntime_004787a9:
    MOV dword ptr [ESP + 0x60],0x7f7fffff
physicalRuntime_004787b1:
    MOV dword ptr [ESP + 0x64],0x7f7fffff
physicalRuntime_004787b9:
    MOV dword ptr [ESP + 0x68],0x7f7fffff
physicalRuntime_004787c1:
    MOV dword ptr [ESP + 0x18],EDX
physicalRuntime_004787c5:
    MOV dword ptr [ESP + 0x1c],EDX
physicalRuntime_004787c9:
    MOV dword ptr [ESP + 0x20],EDX
physicalRuntime_004787cd:
    MOV dword ptr [ESP + 0x6c],0xff7fffff
physicalRuntime_004787d5:
    MOV dword ptr [ESP + 0x70],0xff7fffff
physicalRuntime_004787dd:
    MOV dword ptr [ESP + 0x74],0xff7fffff
physicalRuntime_004787e5:
    CMP dword ptr [EBP + 0x1f0],0x0
physicalRuntime_004787ec:
    JLE physicalRuntime_004790f7
physicalRuntime_004787f2:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_004787f5:
    ADD EDX,EDX
physicalRuntime_004787f7:
    SUB EDX,EAX
physicalRuntime_004787f9:
    LEA EDX,[EAX + EDX*0x4]
physicalRuntime_004787fc:
    LEA EDX,[EAX + EDX*0x4]
physicalRuntime_004787ff:
    ADD EDX,EDX
physicalRuntime_00478801:
    ADD EDX,EDX
physicalRuntime_00478803:
    ADD EDX,EDX
physicalRuntime_00478805:
    MOV dword ptr [ESP + 0x10c],EAX
physicalRuntime_0047880c:
    MOV dword ptr [ESP + 0x110],EBX
physicalRuntime_00478813:
    MOV dword ptr [ESP + 0x114],ESI
physicalRuntime_0047881a:
    MOV ESI,EDX
physicalRuntime_0047881c:
    MOV dword ptr [ESP + 0x118],EDI
physicalRuntime_00478823:
    MOV EDI,dword ptr [EBP + 0x1f4]
physicalRuntime_00478829:
    LEA EBX,[ESI + EDI*0x1]
physicalRuntime_0047882c:
    LEA EAX,[ESP + 0x90]
physicalRuntime_00478833:
    PUSH dword ptr [EBP + 0x1c4]
physicalRuntime_00478839:
    MOV ECX,EBX
physicalRuntime_0047883b:
    PUSH EAX
physicalRuntime_0047883c:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_00478841:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_00478848:
    FLD ST(0)
physicalRuntime_0047884a:
    FLD dword ptr [ESI + EDI*0x1 + 0xa8]
physicalRuntime_00478851:
    FMUL ST(1), ST(0)
physicalRuntime_00478853:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_0047885a:
    FLD ST(0)
physicalRuntime_0047885c:
    FLD dword ptr [ESI + EDI*0x1 + 0xac]
physicalRuntime_00478863:
    FMUL ST(1), ST(0)
physicalRuntime_00478865:
    FXCH ST(1)
physicalRuntime_00478867:
    FADDP ST(4), ST(0)
physicalRuntime_00478869:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_00478870:
    FLD ST(0)
physicalRuntime_00478872:
    FLD ST(1)
physicalRuntime_00478874:
    FXCH ST(1)
physicalRuntime_00478876:
    FMUL dword ptr [ESI + EDI*0x1 + 0xb0]
physicalRuntime_0047887d:
    FADDP ST(6), ST(0)
physicalRuntime_0047887f:
    FLD ST(3)
physicalRuntime_00478881:
    FXCH ST(6)
physicalRuntime_00478883:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_00478887:
    FLD ST(6)
physicalRuntime_00478889:
    FMUL dword ptr [ESI + EDI*0x1 + 0xb4]
physicalRuntime_00478890:
    FXCH ST(6)
physicalRuntime_00478892:
    FMUL dword ptr [ESI + EDI*0x1 + 0xb8]
physicalRuntime_00478899:
    FADDP ST(6), ST(0)
physicalRuntime_0047889b:
    FLD ST(1)
physicalRuntime_0047889d:
    FMUL dword ptr [ESI + EDI*0x1 + 0xbc]
physicalRuntime_004788a4:
    FADDP ST(6), ST(0)
physicalRuntime_004788a6:
    FLD ST(6)
physicalRuntime_004788a8:
    FXCH ST(6)
physicalRuntime_004788aa:
    FSTP dword ptr [ESP + 0x3c]
physicalRuntime_004788ae:
    FLD ST(3)
physicalRuntime_004788b0:
    FXCH ST(6)
physicalRuntime_004788b2:
    FMUL dword ptr [ESI + EDI*0x1 + 0xc0]
physicalRuntime_004788b9:
    FXCH ST(6)
physicalRuntime_004788bb:
    FMUL dword ptr [ESI + EDI*0x1 + 0xc4]
physicalRuntime_004788c2:
    FADDP ST(6), ST(0)
physicalRuntime_004788c4:
    FLD dword ptr [ESI + EDI*0x1 + 0xc8]
physicalRuntime_004788cb:
    FMUL ST(1), ST(0)
physicalRuntime_004788cd:
    FXCH ST(1)
physicalRuntime_004788cf:
    FADDP ST(6), ST(0)
physicalRuntime_004788d1:
    FXCH ST(5)
physicalRuntime_004788d3:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_004788d7:
    FLD dword ptr [ESI + EDI*0x1 + 0xcc]
physicalRuntime_004788de:
    FMUL ST(6), ST(0)
physicalRuntime_004788e0:
    FXCH ST(6)
physicalRuntime_004788e2:
    FADD dword ptr [ESP + 0xb4]
physicalRuntime_004788e9:
    FXCH ST(3)
physicalRuntime_004788eb:
    FMUL dword ptr [ESI + EDI*0x1 + 0xd0]
physicalRuntime_004788f2:
    FADDP ST(3), ST(0)
physicalRuntime_004788f4:
    FMUL dword ptr [ESI + EDI*0x1 + 0xd4]
physicalRuntime_004788fb:
    FADDP ST(2), ST(0)
physicalRuntime_004788fd:
    FXCH ST(1)
physicalRuntime_004788ff:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_00478903:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_0047890a:
    FLD ST(0)
physicalRuntime_0047890c:
    FMULP ST(3), ST(0)
physicalRuntime_0047890e:
    FLD dword ptr [ESP + 0xa0]
physicalRuntime_00478915:
    FLD ST(0)
physicalRuntime_00478917:
    FMULP ST(3), ST(0)
physicalRuntime_00478919:
    FXCH ST(2)
physicalRuntime_0047891b:
    FADDP ST(3), ST(0)
physicalRuntime_0047891d:
    FLD ST(1)
physicalRuntime_0047891f:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_00478926:
    FLD ST(0)
physicalRuntime_00478928:
    FMUL dword ptr [ESI + EDI*0x1 + 0xb0]
physicalRuntime_0047892f:
    FADDP ST(5), ST(0)
physicalRuntime_00478931:
    FLD ST(3)
physicalRuntime_00478933:
    FXCH ST(5)
physicalRuntime_00478935:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_00478939:
    FLD ST(2)
physicalRuntime_0047893b:
    FMUL dword ptr [ESI + EDI*0x1 + 0xb4]
physicalRuntime_00478942:
    FXCH ST(5)
physicalRuntime_00478944:
    FMUL dword ptr [ESI + EDI*0x1 + 0xb8]
physicalRuntime_0047894b:
    FADDP ST(5), ST(0)
physicalRuntime_0047894d:
    FLD ST(0)
physicalRuntime_0047894f:
    FMUL dword ptr [ESI + EDI*0x1 + 0xbc]
physicalRuntime_00478956:
    FADDP ST(5), ST(0)
physicalRuntime_00478958:
    FLD ST(2)
physicalRuntime_0047895a:
    FXCH ST(5)
physicalRuntime_0047895c:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_00478960:
    FXCH ST(2)
physicalRuntime_00478962:
    FMUL st(0), ST(6)
physicalRuntime_00478964:
    FXCH ST(4)
physicalRuntime_00478966:
    FMUL dword ptr [ESI + EDI*0x1 + 0xc0]
physicalRuntime_0047896d:
    FLD dword ptr [ESI + EDI*0x1 + 0xc4]
physicalRuntime_00478974:
    FMUL ST(2), ST(0)
physicalRuntime_00478976:
    FXCH ST(2)
physicalRuntime_00478978:
    FADDP ST(1), ST(0)
physicalRuntime_0047897a:
    FLD ST(2)
physicalRuntime_0047897c:
    FMUL st(0), ST(6)
physicalRuntime_0047897e:
    FADDP ST(1), ST(0)
physicalRuntime_00478980:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_00478984:
    FXCH ST(3)
physicalRuntime_00478986:
    FADD dword ptr [ESP + 0xb8]
physicalRuntime_0047898d:
    FXCH ST(2)
physicalRuntime_0047898f:
    FMUL dword ptr [ESI + EDI*0x1 + 0xd0]
physicalRuntime_00478996:
    FADDP ST(2), ST(0)
physicalRuntime_00478998:
    FMUL dword ptr [ESI + EDI*0x1 + 0xd4]
physicalRuntime_0047899f:
    FADDP ST(1), ST(0)
physicalRuntime_004789a1:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_004789a5:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_004789ac:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_004789b3:
    FMUL ST(2), ST(0)
physicalRuntime_004789b5:
    FLD dword ptr [ESI + EDI*0x1 + 0xa8]
physicalRuntime_004789bc:
    FMUL st(0), ST(2)
physicalRuntime_004789be:
    FLD dword ptr [ESI + EDI*0x1 + 0xac]
physicalRuntime_004789c5:
    FMUL st(0), ST(2)
physicalRuntime_004789c7:
    FADDP ST(1), ST(0)
physicalRuntime_004789c9:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_004789d0:
    FMUL ST(5), ST(0)
physicalRuntime_004789d2:
    FLD dword ptr [ESI + EDI*0x1 + 0xb0]
physicalRuntime_004789d9:
    FMUL st(0), ST(1)
physicalRuntime_004789db:
    FADDP ST(2), ST(0)
physicalRuntime_004789dd:
    FXCH ST(1)
physicalRuntime_004789df:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_004789e3:
    FLD dword ptr [ESI + EDI*0x1 + 0xb4]
physicalRuntime_004789ea:
    FMUL st(0), ST(3)
physicalRuntime_004789ec:
    FLD dword ptr [ESI + EDI*0x1 + 0xb8]
physicalRuntime_004789f3:
    FMUL st(0), ST(3)
physicalRuntime_004789f5:
    FADDP ST(1), ST(0)
physicalRuntime_004789f7:
    FLD dword ptr [ESI + EDI*0x1 + 0xbc]
physicalRuntime_004789fe:
    FMUL st(0), ST(2)
physicalRuntime_00478a00:
    FADDP ST(1), ST(0)
physicalRuntime_00478a02:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00478a06:
    FLD dword ptr [ESI + EDI*0x1 + 0xc0]
physicalRuntime_00478a0d:
    FMUL st(0), ST(3)
physicalRuntime_00478a0f:
    FADDP ST(4), ST(0)
physicalRuntime_00478a11:
    FXCH ST(4)
physicalRuntime_00478a13:
    FADDP ST(3), ST(0)
physicalRuntime_00478a15:
    FXCH ST(2)
physicalRuntime_00478a17:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_00478a1b:
    FMULP ST(3), ST(0)
physicalRuntime_00478a1d:
    FXCH ST(2)
physicalRuntime_00478a1f:
    FADD dword ptr [ESP + 0xbc]
physicalRuntime_00478a26:
    FXCH ST(2)
physicalRuntime_00478a28:
    FMUL dword ptr [ESI + EDI*0x1 + 0xd0]
physicalRuntime_00478a2f:
    FADDP ST(2), ST(0)
physicalRuntime_00478a31:
    FMUL dword ptr [ESI + EDI*0x1 + 0xd4]
physicalRuntime_00478a38:
    FADDP ST(1), ST(0)
physicalRuntime_00478a3a:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_00478a3e:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_00478a42:
    MOV dword ptr [ESP + 0x90],EAX
physicalRuntime_00478a49:
    MOV EAX,dword ptr [ESP + 0x34]
physicalRuntime_00478a4d:
    MOV dword ptr [ESP + 0x94],EAX
physicalRuntime_00478a54:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_00478a58:
    MOV dword ptr [ESP + 0x98],EAX
physicalRuntime_00478a5f:
    MOV EAX,dword ptr [ESP + 0x3c]
physicalRuntime_00478a63:
    MOV dword ptr [ESP + 0x9c],EAX
physicalRuntime_00478a6a:
    MOV EAX,dword ptr [ESP + 0x40]
physicalRuntime_00478a6e:
    MOV dword ptr [ESP + 0xa0],EAX
physicalRuntime_00478a75:
    MOV EAX,dword ptr [ESP + 0x44]
physicalRuntime_00478a79:
    MOV dword ptr [ESP + 0xa4],EAX
physicalRuntime_00478a80:
    MOV EAX,dword ptr [ESP + 0x48]
physicalRuntime_00478a84:
    MOV dword ptr [ESP + 0xa8],EAX
physicalRuntime_00478a8b:
    MOV EAX,dword ptr [ESP + 0x4c]
physicalRuntime_00478a8f:
    MOV dword ptr [ESP + 0xac],EAX
physicalRuntime_00478a96:
    MOV EAX,dword ptr [ESP + 0x50]
physicalRuntime_00478a9a:
    MOV dword ptr [ESP + 0xb0],EAX
physicalRuntime_00478aa1:
    MOV EAX,dword ptr [ESP + 0x54]
physicalRuntime_00478aa5:
    MOV dword ptr [ESP + 0xb4],EAX
physicalRuntime_00478aac:
    MOV EAX,dword ptr [ESP + 0x58]
physicalRuntime_00478ab0:
    MOV dword ptr [ESP + 0xb8],EAX
physicalRuntime_00478ab7:
    MOV EAX,dword ptr [ESP + 0x5c]
physicalRuntime_00478abb:
    MOV dword ptr [ESP + 0xbc],EAX
physicalRuntime_00478ac2:
    MOV EDX,dword ptr [EBP + 0x22c]
physicalRuntime_00478ac8:
    TEST EDX,EDX
physicalRuntime_00478aca:
    JL physicalRuntime_00478ae7
physicalRuntime_00478acc:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_00478acf:
    ADD EAX,EAX
physicalRuntime_00478ad1:
    SUB EAX,EDX
physicalRuntime_00478ad3:
    LEA EAX,[EDX + EAX*0x4]
physicalRuntime_00478ad6:
    LEA EAX,[EDX + EAX*0x4]
physicalRuntime_00478ad9:
    ADD EAX,EAX
physicalRuntime_00478adb:
    ADD EAX,EAX
physicalRuntime_00478add:
    ADD EAX,EAX
physicalRuntime_00478adf:
    ADD EAX,dword ptr [EBP + 0x1f4]
physicalRuntime_00478ae5:
    JMP physicalRuntime_00478ae9
physicalRuntime_00478ae7:
    XOR EAX,EAX
physicalRuntime_00478ae9:
    CMP EBX,EAX
physicalRuntime_00478aeb:
    JZ physicalRuntime_0047910e
physicalRuntime_00478af1:
    MOV EAX,dword ptr [ESP + 0x90]
physicalRuntime_00478af8:
    MOV dword ptr [ESI + EDI*0x1 + 0x40],EAX
physicalRuntime_00478afc:
    MOV EAX,dword ptr [ESP + 0x94]
physicalRuntime_00478b03:
    MOV dword ptr [ESI + EDI*0x1 + 0x44],EAX
physicalRuntime_00478b07:
    MOV EAX,dword ptr [ESP + 0x98]
physicalRuntime_00478b0e:
    MOV dword ptr [ESI + EDI*0x1 + 0x48],EAX
physicalRuntime_00478b12:
    MOV EAX,dword ptr [ESP + 0x9c]
physicalRuntime_00478b19:
    MOV dword ptr [ESI + EDI*0x1 + 0x4c],EAX
physicalRuntime_00478b1d:
    MOV EAX,dword ptr [ESP + 0xa0]
physicalRuntime_00478b24:
    MOV dword ptr [ESI + EDI*0x1 + 0x50],EAX
physicalRuntime_00478b28:
    MOV EAX,dword ptr [ESP + 0xa4]
physicalRuntime_00478b2f:
    MOV dword ptr [ESI + EDI*0x1 + 0x54],EAX
physicalRuntime_00478b33:
    MOV EAX,dword ptr [ESP + 0xa8]
physicalRuntime_00478b3a:
    MOV dword ptr [ESI + EDI*0x1 + 0x58],EAX
physicalRuntime_00478b3e:
    MOV EAX,dword ptr [ESP + 0xac]
physicalRuntime_00478b45:
    MOV dword ptr [ESI + EDI*0x1 + 0x5c],EAX
physicalRuntime_00478b49:
    MOV EAX,dword ptr [ESP + 0xb0]
physicalRuntime_00478b50:
    MOV dword ptr [ESI + EDI*0x1 + 0x60],EAX
physicalRuntime_00478b54:
    MOV EAX,dword ptr [ESP + 0xb4]
physicalRuntime_00478b5b:
    MOV dword ptr [ESI + EDI*0x1 + 0x64],EAX
physicalRuntime_00478b5f:
    MOV EAX,dword ptr [ESP + 0xb8]
physicalRuntime_00478b66:
    MOV dword ptr [ESI + EDI*0x1 + 0x68],EAX
physicalRuntime_00478b6a:
    MOV EAX,dword ptr [ESP + 0xbc]
physicalRuntime_00478b71:
    MOV dword ptr [ESI + EDI*0x1 + 0x6c],EAX
physicalRuntime_00478b75:
    MOV EAX,0x7f7fffff
physicalRuntime_00478b7a:
    MOV dword ptr [ESP + 0x84],EAX
physicalRuntime_00478b81:
    MOV dword ptr [ESP + 0x88],EAX
physicalRuntime_00478b88:
    MOV dword ptr [ESP + 0x8c],EAX
physicalRuntime_00478b8f:
    MOV dword ptr [ESP + 0xc0],0x7f7fffff
physicalRuntime_00478b9a:
    MOV EAX,0xff7fffff
physicalRuntime_00478b9f:
    MOV dword ptr [ESP + 0xc4],0x7f7fffff
physicalRuntime_00478baa:
    MOV dword ptr [ESP + 0xc8],0x7f7fffff
physicalRuntime_00478bb5:
    MOV dword ptr [ESP + 0x78],EAX
physicalRuntime_00478bb9:
    MOV dword ptr [ESP + 0x7c],EAX
physicalRuntime_00478bbd:
    MOV dword ptr [ESP + 0x80],EAX
physicalRuntime_00478bc4:
    MOV dword ptr [ESP + 0xcc],0xff7fffff
physicalRuntime_00478bcf:
    MOV dword ptr [ESP + 0xd0],0xff7fffff
physicalRuntime_00478bda:
    MOV dword ptr [ESP + 0xd4],0xff7fffff
physicalRuntime_00478be5:
    FLD dword ptr [ESI + EDI*0x1 + 0xe8]
physicalRuntime_00478bec:
    FCOMP dword ptr [ESI + EDI*0x1 + 0xf4]
physicalRuntime_00478bf3:
    FNSTSW AX
physicalRuntime_00478bf5:
    SAHF
physicalRuntime_00478bf6:
    JA physicalRuntime_00478c1e
physicalRuntime_00478bf8:
    FLD dword ptr [ESI + EDI*0x1 + 0xec]
physicalRuntime_00478bff:
    FCOMP dword ptr [ESI + EDI*0x1 + 0xf8]
physicalRuntime_00478c06:
    FNSTSW AX
physicalRuntime_00478c08:
    SAHF
physicalRuntime_00478c09:
    JA physicalRuntime_00478c1e
physicalRuntime_00478c0b:
    FLD dword ptr [ESI + EDI*0x1 + 0xf0]
physicalRuntime_00478c12:
    FCOMP dword ptr [ESI + EDI*0x1 + 0xfc]
physicalRuntime_00478c19:
    FNSTSW AX
physicalRuntime_00478c1b:
    SAHF
physicalRuntime_00478c1c:
    JBE physicalRuntime_00478c25
physicalRuntime_00478c1e:
    MOV EAX,0x1
physicalRuntime_00478c23:
    JMP physicalRuntime_00478c27
physicalRuntime_00478c25:
    XOR EAX,EAX
physicalRuntime_00478c27:
    TEST EAX,EAX
physicalRuntime_00478c29:
    JZ physicalRuntime_00478c3e
physicalRuntime_00478c2b:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_00478c32:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_00478c39:
    JMP physicalRuntime_00478fda
physicalRuntime_00478c3e:
    XOR EAX,EAX
physicalRuntime_00478c40:
    MOV dword ptr [ESP + 0x128],EDI
physicalRuntime_00478c47:
    MOV dword ptr [ESP + 0x124],ESI
physicalRuntime_00478c4e:
    MOV dword ptr [ESP + 0x108],EBP
physicalRuntime_00478c55:
    LEA ESI,[EBX + 0xec]
physicalRuntime_00478c5b:
    LEA EDX,[EBX + 0x104]
physicalRuntime_00478c61:
    MOV dword ptr [ESP + 0x11c],EDX
physicalRuntime_00478c68:
    MOV dword ptr [ESP + 0x12c],EAX
physicalRuntime_00478c6f:
    MOV dword ptr [ESP + 0x120],EBX
physicalRuntime_00478c76:
    MOV dword ptr [ESP + 0x130],ESI
physicalRuntime_00478c7d:
    MOV EDX,dword ptr [ESP + 0x120]
physicalRuntime_00478c84:
    MOV ECX,dword ptr [ESP + 0x12c]
physicalRuntime_00478c8b:
    MOV EAX,dword ptr [ECX + EDX*0x1 + 0xe8]
physicalRuntime_00478c92:
    MOV EDI,dword ptr [ESI]
physicalRuntime_00478c94:
    MOV EBX,dword ptr [ESP + 0x124]
physicalRuntime_00478c9b:
    FLD dword ptr [ECX + EDX*0x1 + 0xe8]
physicalRuntime_00478ca2:
    MOV EBP,dword ptr [ESP + 0x128]
physicalRuntime_00478ca9:
    FLD dword ptr [ESI]
physicalRuntime_00478cab:
    MOV ESI,dword ptr [EBX + EBP*0x1 + 0xf0]
physicalRuntime_00478cb2:
    FLD dword ptr [EBX + EBP*0x1 + 0xf0]
physicalRuntime_00478cb9:
    MOV dword ptr [ESP + 0xfc],EAX
physicalRuntime_00478cc0:
    MOV dword ptr [ESP + 0x100],EDI
physicalRuntime_00478cc7:
    MOV dword ptr [ESP + 0x104],ESI
physicalRuntime_00478cce:
    FXCH ST(2)
physicalRuntime_00478cd0:
    FMUL dword ptr [ESP + 0x90]
physicalRuntime_00478cd7:
    MOV ESI,dword ptr [ESP + 0x130]
physicalRuntime_00478cde:
    FADD dword ptr [ESP + 0xb4]
physicalRuntime_00478ce5:
    FXCH ST(1)
physicalRuntime_00478ce7:
    FMUL dword ptr [ESP + 0x9c]
physicalRuntime_00478cee:
    FADDP ST(1), ST(0)
physicalRuntime_00478cf0:
    FXCH ST(1)
physicalRuntime_00478cf2:
    FMUL dword ptr [ESP + 0xa8]
physicalRuntime_00478cf9:
    FADDP ST(1), ST(0)
physicalRuntime_00478cfb:
    FST dword ptr [ESP + 0xe4]
physicalRuntime_00478d02:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_00478d09:
    FMUL dword ptr [ESP + 0xfc]
physicalRuntime_00478d10:
    FADD dword ptr [ESP + 0xb8]
physicalRuntime_00478d17:
    FLD dword ptr [ESP + 0xa0]
physicalRuntime_00478d1e:
    FMUL dword ptr [ESP + 0x100]
physicalRuntime_00478d25:
    FADDP ST(1), ST(0)
physicalRuntime_00478d27:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_00478d2e:
    FMUL dword ptr [ESP + 0x104]
physicalRuntime_00478d35:
    FADDP ST(1), ST(0)
physicalRuntime_00478d37:
    FSTP dword ptr [ESP + 0xe8]
physicalRuntime_00478d3e:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_00478d45:
    FMUL dword ptr [ESP + 0xfc]
physicalRuntime_00478d4c:
    FADD dword ptr [ESP + 0xbc]
physicalRuntime_00478d53:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_00478d5a:
    FMUL dword ptr [ESP + 0x100]
physicalRuntime_00478d61:
    FADDP ST(1), ST(0)
physicalRuntime_00478d63:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_00478d6a:
    FMUL dword ptr [ESP + 0x104]
physicalRuntime_00478d71:
    FADDP ST(1), ST(0)
physicalRuntime_00478d73:
    FSTP dword ptr [ESP + 0xec]
physicalRuntime_00478d7a:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_00478d81:
    FCOM ST(1)
physicalRuntime_00478d83:
    FNSTSW AX
physicalRuntime_00478d85:
    SAHF
physicalRuntime_00478d86:
    FXCH ST(1)
physicalRuntime_00478d88:
    JBE physicalRuntime_00478d8c
physicalRuntime_00478d8a:
    FST ST(1)
physicalRuntime_00478d8c:
    FXCH ST(1)
physicalRuntime_00478d8e:
    FSTP dword ptr [ESP + 0xc0]
physicalRuntime_00478d95:
    FLD dword ptr [ESP + 0xcc]
physicalRuntime_00478d9c:
    FCOM ST(1)
physicalRuntime_00478d9e:
    FNSTSW AX
physicalRuntime_00478da0:
    SAHF
physicalRuntime_00478da1:
    JC physicalRuntime_00478da5
physicalRuntime_00478da3:
    FST ST(1)
physicalRuntime_00478da5:
    FSTP ST(0)
physicalRuntime_00478da7:
    FST dword ptr [ESP + 0xcc]
physicalRuntime_00478dae:
    FLD dword ptr [ESP + 0xe8]
physicalRuntime_00478db5:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_00478dbc:
    FCOM ST(1)
physicalRuntime_00478dbe:
    FNSTSW AX
physicalRuntime_00478dc0:
    SAHF
physicalRuntime_00478dc1:
    FXCH ST(1)
physicalRuntime_00478dc3:
    JBE physicalRuntime_00478dc7
physicalRuntime_00478dc5:
    FST ST(1)
physicalRuntime_00478dc7:
    FXCH ST(1)
physicalRuntime_00478dc9:
    FSTP dword ptr [ESP + 0xc4]
physicalRuntime_00478dd0:
    FLD dword ptr [ESP + 0xd0]
physicalRuntime_00478dd7:
    FCOM ST(1)
physicalRuntime_00478dd9:
    FNSTSW AX
physicalRuntime_00478ddb:
    SAHF
physicalRuntime_00478ddc:
    JC physicalRuntime_00478de0
physicalRuntime_00478dde:
    FST ST(1)
physicalRuntime_00478de0:
    FSTP ST(0)
physicalRuntime_00478de2:
    FST dword ptr [ESP + 0xd0]
physicalRuntime_00478de9:
    FLD dword ptr [ESP + 0xec]
physicalRuntime_00478df0:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_00478df7:
    FCOM ST(1)
physicalRuntime_00478df9:
    FNSTSW AX
physicalRuntime_00478dfb:
    SAHF
physicalRuntime_00478dfc:
    FXCH ST(1)
physicalRuntime_00478dfe:
    JBE physicalRuntime_00478e02
physicalRuntime_00478e00:
    FST ST(1)
physicalRuntime_00478e02:
    FXCH ST(1)
physicalRuntime_00478e04:
    FSTP dword ptr [ESP + 0xc8]
physicalRuntime_00478e0b:
    FLD dword ptr [ESP + 0xd4]
physicalRuntime_00478e12:
    FCOM ST(1)
physicalRuntime_00478e14:
    FNSTSW AX
physicalRuntime_00478e16:
    SAHF
physicalRuntime_00478e17:
    JC physicalRuntime_00478e1b
physicalRuntime_00478e19:
    FST ST(1)
physicalRuntime_00478e1b:
    FSTP ST(0)
physicalRuntime_00478e1d:
    FST dword ptr [ESP + 0xd4]
physicalRuntime_00478e24:
    MOV EDI,dword ptr [ECX + EDX*0x1 + 0xe8]
physicalRuntime_00478e2b:
    MOV EAX,dword ptr [ESI]
physicalRuntime_00478e2d:
    FLD dword ptr [ECX + EDX*0x1 + 0xe8]
physicalRuntime_00478e34:
    MOV EDX,dword ptr [EBX + EBP*0x1 + 0xfc]
physicalRuntime_00478e3b:
    FLD dword ptr [ESI]
physicalRuntime_00478e3d:
    FLD dword ptr [EBX + EBP*0x1 + 0xfc]
physicalRuntime_00478e44:
    MOV dword ptr [ESP + 0xf0],EDI
physicalRuntime_00478e4b:
    MOV dword ptr [ESP + 0xf4],EAX
physicalRuntime_00478e52:
    MOV dword ptr [ESP + 0xf8],EDX
physicalRuntime_00478e59:
    FXCH ST(2)
physicalRuntime_00478e5b:
    FMUL dword ptr [ESP + 0x90]
physicalRuntime_00478e62:
    FADD dword ptr [ESP + 0xb4]
physicalRuntime_00478e69:
    FXCH ST(1)
physicalRuntime_00478e6b:
    FMUL dword ptr [ESP + 0x9c]
physicalRuntime_00478e72:
    FADDP ST(1), ST(0)
physicalRuntime_00478e74:
    FXCH ST(1)
physicalRuntime_00478e76:
    FMUL dword ptr [ESP + 0xa8]
physicalRuntime_00478e7d:
    FADDP ST(1), ST(0)
physicalRuntime_00478e7f:
    FST dword ptr [ESP + 0xd8]
physicalRuntime_00478e86:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_00478e8d:
    FMUL dword ptr [ESP + 0xf0]
physicalRuntime_00478e94:
    FADD dword ptr [ESP + 0xb8]
physicalRuntime_00478e9b:
    FLD dword ptr [ESP + 0xa0]
physicalRuntime_00478ea2:
    FMUL dword ptr [ESP + 0xf4]
physicalRuntime_00478ea9:
    FADDP ST(1), ST(0)
physicalRuntime_00478eab:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_00478eb2:
    FMUL dword ptr [ESP + 0xf8]
physicalRuntime_00478eb9:
    FADDP ST(1), ST(0)
physicalRuntime_00478ebb:
    FSTP dword ptr [ESP + 0xdc]
physicalRuntime_00478ec2:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_00478ec9:
    FMUL dword ptr [ESP + 0xf0]
physicalRuntime_00478ed0:
    FADD dword ptr [ESP + 0xbc]
physicalRuntime_00478ed7:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_00478ede:
    FMUL dword ptr [ESP + 0xf4]
physicalRuntime_00478ee5:
    FADDP ST(1), ST(0)
physicalRuntime_00478ee7:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_00478eee:
    FMUL dword ptr [ESP + 0xf8]
physicalRuntime_00478ef5:
    FADDP ST(1), ST(0)
physicalRuntime_00478ef7:
    FSTP dword ptr [ESP + 0xe0]
physicalRuntime_00478efe:
    FLD dword ptr [ESP + 0xc0]
physicalRuntime_00478f05:
    FCOM ST(1)
physicalRuntime_00478f07:
    FNSTSW AX
physicalRuntime_00478f09:
    SAHF
physicalRuntime_00478f0a:
    FXCH ST(1)
physicalRuntime_00478f0c:
    FCOM ST(4)
physicalRuntime_00478f0e:
    FNSTSW AX
physicalRuntime_00478f10:
    JBE physicalRuntime_00478f14
physicalRuntime_00478f12:
    FST ST(1)
physicalRuntime_00478f14:
    SAHF
physicalRuntime_00478f15:
    MOV EDX,dword ptr [ESP + 0x11c]
physicalRuntime_00478f1c:
    FXCH ST(1)
physicalRuntime_00478f1e:
    FST dword ptr [ESP + 0xc0]
physicalRuntime_00478f25:
    FXCH ST(4)
physicalRuntime_00478f27:
    JA physicalRuntime_00478f2b
physicalRuntime_00478f29:
    FST ST(1)
physicalRuntime_00478f2b:
    FSTP ST(0)
physicalRuntime_00478f2d:
    FST dword ptr [ESP + 0xcc]
physicalRuntime_00478f34:
    ADD ESI,0xc
physicalRuntime_00478f37:
    FLD dword ptr [ESP + 0xdc]
physicalRuntime_00478f3e:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_00478f45:
    FCOM ST(1)
physicalRuntime_00478f47:
    FNSTSW AX
physicalRuntime_00478f49:
    SAHF
physicalRuntime_00478f4a:
    FXCH ST(1)
physicalRuntime_00478f4c:
    FCOM ST(4)
physicalRuntime_00478f4e:
    FNSTSW AX
physicalRuntime_00478f50:
    JBE physicalRuntime_00478f54
physicalRuntime_00478f52:
    FST ST(1)
physicalRuntime_00478f54:
    SAHF
physicalRuntime_00478f55:
    FXCH ST(1)
physicalRuntime_00478f57:
    FSTP dword ptr [ESP + 0xc4]
physicalRuntime_00478f5e:
    FXCH ST(3)
physicalRuntime_00478f60:
    JA physicalRuntime_00478f64
physicalRuntime_00478f62:
    FST ST(3)
physicalRuntime_00478f64:
    FSTP ST(0)
physicalRuntime_00478f66:
    FXCH ST(2)
physicalRuntime_00478f68:
    FSTP dword ptr [ESP + 0xd0]
physicalRuntime_00478f6f:
    FLD dword ptr [ESP + 0xe0]
physicalRuntime_00478f76:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_00478f7d:
    FCOM ST(1)
physicalRuntime_00478f7f:
    FNSTSW AX
physicalRuntime_00478f81:
    SAHF
physicalRuntime_00478f82:
    FXCH ST(1)
physicalRuntime_00478f84:
    JBE physicalRuntime_00478f88
physicalRuntime_00478f86:
    FST ST(1)
physicalRuntime_00478f88:
    FCOM ST(2)
physicalRuntime_00478f8a:
    FNSTSW AX
physicalRuntime_00478f8c:
    SAHF
physicalRuntime_00478f8d:
    FXCH ST(1)
physicalRuntime_00478f8f:
    FSTP dword ptr [ESP + 0xc8]
physicalRuntime_00478f96:
    FXCH ST(1)
physicalRuntime_00478f98:
    JA physicalRuntime_00478f9c
physicalRuntime_00478f9a:
    FST ST(1)
physicalRuntime_00478f9c:
    FSTP ST(0)
physicalRuntime_00478f9e:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_00478fa5:
    CMP EDX,ESI
physicalRuntime_00478fa7:
    JBE physicalRuntime_00478fb2
physicalRuntime_00478fa9:
    FSTP ST(1)
physicalRuntime_00478fab:
    FSTP ST(0)
physicalRuntime_00478fad:
    JMP physicalRuntime_00478c76
physicalRuntime_00478fb2:
    MOV EAX,ECX
physicalRuntime_00478fb4:
    MOV EBX,dword ptr [ESP + 0x120]
physicalRuntime_00478fbb:
    ADD EAX,0xc
physicalRuntime_00478fbe:
    CMP EAX,0x18
physicalRuntime_00478fc1:
    JGE physicalRuntime_00478fcc
physicalRuntime_00478fc3:
    FSTP ST(1)
physicalRuntime_00478fc5:
    FSTP ST(0)
physicalRuntime_00478fc7:
    JMP physicalRuntime_00478c55
physicalRuntime_00478fcc:
    MOV ESI,dword ptr [ESP + 0x124]
physicalRuntime_00478fd3:
    MOV EBP,dword ptr [ESP + 0x108]
physicalRuntime_00478fda:
    FCOM ST(1)
physicalRuntime_00478fdc:
    FNSTSW AX
physicalRuntime_00478fde:
    SAHF
physicalRuntime_00478fdf:
    JC physicalRuntime_00479007
physicalRuntime_00478fe1:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_00478fe8:
    FCOMP dword ptr [ESP + 0xd0]
physicalRuntime_00478fef:
    FNSTSW AX
physicalRuntime_00478ff1:
    SAHF
physicalRuntime_00478ff2:
    JA physicalRuntime_00479007
physicalRuntime_00478ff4:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_00478ffb:
    FCOMP dword ptr [ESP + 0xd4]
physicalRuntime_00479002:
    FNSTSW AX
physicalRuntime_00479004:
    SAHF
physicalRuntime_00479005:
    JBE physicalRuntime_0047900e
physicalRuntime_00479007:
    MOV EAX,0x1
physicalRuntime_0047900c:
    JMP physicalRuntime_00479010
physicalRuntime_0047900e:
    XOR EAX,EAX
physicalRuntime_00479010:
    TEST EAX,EAX
physicalRuntime_00479012:
    JNZ physicalRuntime_004790a8
physicalRuntime_00479018:
    FLD dword ptr [ESP + 0x60]
physicalRuntime_0047901c:
    FCOM ST(2)
physicalRuntime_0047901e:
    FNSTSW AX
physicalRuntime_00479020:
    SAHF
physicalRuntime_00479021:
    JA physicalRuntime_00479025
physicalRuntime_00479023:
    FST ST(2)
physicalRuntime_00479025:
    FSTP ST(0)
physicalRuntime_00479027:
    FXCH ST(1)
physicalRuntime_00479029:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_0047902d:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_00479031:
    FCOM ST(1)
physicalRuntime_00479033:
    FNSTSW AX
physicalRuntime_00479035:
    SAHF
physicalRuntime_00479036:
    JC physicalRuntime_0047903a
physicalRuntime_00479038:
    FST ST(1)
physicalRuntime_0047903a:
    FSTP ST(0)
physicalRuntime_0047903c:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_00479040:
    FLD dword ptr [ESP + 0xc4]
physicalRuntime_00479047:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_0047904b:
    FCOM ST(1)
physicalRuntime_0047904d:
    FNSTSW AX
physicalRuntime_0047904f:
    SAHF
physicalRuntime_00479050:
    JA physicalRuntime_00479054
physicalRuntime_00479052:
    FST ST(1)
physicalRuntime_00479054:
    FSTP ST(0)
physicalRuntime_00479056:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_0047905a:
    FLD dword ptr [ESP + 0xd0]
physicalRuntime_00479061:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_00479065:
    FCOM ST(1)
physicalRuntime_00479067:
    FNSTSW AX
physicalRuntime_00479069:
    SAHF
physicalRuntime_0047906a:
    JC physicalRuntime_0047906e
physicalRuntime_0047906c:
    FST ST(1)
physicalRuntime_0047906e:
    FSTP ST(0)
physicalRuntime_00479070:
    FSTP dword ptr [ESP + 0x70]
physicalRuntime_00479074:
    FLD dword ptr [ESP + 0xc8]
physicalRuntime_0047907b:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_0047907f:
    FCOM ST(1)
physicalRuntime_00479081:
    FNSTSW AX
physicalRuntime_00479083:
    SAHF
physicalRuntime_00479084:
    JA physicalRuntime_00479088
physicalRuntime_00479086:
    FST ST(1)
physicalRuntime_00479088:
    FSTP ST(0)
physicalRuntime_0047908a:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_0047908e:
    FLD dword ptr [ESP + 0xd4]
physicalRuntime_00479095:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_00479099:
    FCOM ST(1)
physicalRuntime_0047909b:
    FNSTSW AX
physicalRuntime_0047909d:
    SAHF
physicalRuntime_0047909e:
    JC physicalRuntime_004790a2
physicalRuntime_004790a0:
    FST ST(1)
physicalRuntime_004790a2:
    FXCH ST(1)
physicalRuntime_004790a4:
    FST dword ptr [ESP + 0x74]
physicalRuntime_004790a8:
    FSTP ST(0)
physicalRuntime_004790aa:
    FSTP ST(0)
physicalRuntime_004790ac:
    LEA EAX,[ESP + 0x90]
physicalRuntime_004790b3:
    MOV ECX,EBX
physicalRuntime_004790b5:
    PUSH dword ptr [EBP + 0x108]
physicalRuntime_004790bb:
    PUSH EAX
physicalRuntime_004790bc:
    CALL Native0046f868
physicalRuntime_004790c1:
    ADD ESI,0x1a8
physicalRuntime_004790c7:
    MOV EAX,dword ptr [ESP + 0x10c]
physicalRuntime_004790ce:
    INC EAX
physicalRuntime_004790cf:
    MOV dword ptr [ESP + 0x10c],EAX
physicalRuntime_004790d6:
    CMP EAX,dword ptr [EBP + 0x1f0]
physicalRuntime_004790dc:
    JL physicalRuntime_00478823
physicalRuntime_004790e2:
    MOV EBX,dword ptr [ESP + 0x110]
physicalRuntime_004790e9:
    MOV ESI,dword ptr [ESP + 0x114]
physicalRuntime_004790f0:
    MOV EDI,dword ptr [ESP + 0x118]
physicalRuntime_004790f7:
    MOV ECX,dword ptr [EBP + 0x234]
physicalRuntime_004790fd:
    LEA EDX,[ESP + 0x60]
physicalRuntime_00479101:
    CALL Native00467b3c
physicalRuntime_00479106:
    ADD ESP,0x134
physicalRuntime_0047910c:
    POP EBP
physicalRuntime_0047910d:
    RET
physicalRuntime_0047910e:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_00479115:
    FMUL dword ptr [EBP + 0x198]
physicalRuntime_0047911b:
    FADD dword ptr [ESP + 0xb4]
physicalRuntime_00479122:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_00479129:
    FMUL dword ptr [EBP + 0x19c]
physicalRuntime_0047912f:
    FADDP ST(1), ST(0)
physicalRuntime_00479131:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_00479138:
    FMUL dword ptr [EBP + 0x1a0]
physicalRuntime_0047913e:
    FADDP ST(1), ST(0)
physicalRuntime_00479140:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_00479144:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_0047914b:
    FMUL dword ptr [EBP + 0x198]
physicalRuntime_00479151:
    FADD dword ptr [ESP + 0xb8]
physicalRuntime_00479158:
    FLD dword ptr [ESP + 0xa0]
physicalRuntime_0047915f:
    FMUL dword ptr [EBP + 0x19c]
physicalRuntime_00479165:
    FADDP ST(1), ST(0)
physicalRuntime_00479167:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_0047916e:
    FMUL dword ptr [EBP + 0x1a0]
physicalRuntime_00479174:
    FADDP ST(1), ST(0)
physicalRuntime_00479176:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0047917a:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_00479181:
    FMUL dword ptr [EBP + 0x198]
physicalRuntime_00479187:
    FADD dword ptr [ESP + 0xbc]
physicalRuntime_0047918e:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_00479195:
    FMUL dword ptr [EBP + 0x19c]
physicalRuntime_0047919b:
    FADDP ST(1), ST(0)
physicalRuntime_0047919d:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_004791a4:
    FMUL dword ptr [EBP + 0x1a0]
physicalRuntime_004791aa:
    FADDP ST(1), ST(0)
physicalRuntime_004791ac:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004791b0:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_004791b4:
    MOV dword ptr [EBP + 0x180],EAX
physicalRuntime_004791ba:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_004791be:
    MOV dword ptr [EBP + 0x184],EAX
physicalRuntime_004791c4:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_004791c8:
    MOV dword ptr [EBP + 0x188],EAX
physicalRuntime_004791ce:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_004791d5:
    FMUL dword ptr [EBP + 0x1a4]
physicalRuntime_004791db:
    FLD dword ptr [ESP + 0x9c]
physicalRuntime_004791e2:
    FMUL dword ptr [EBP + 0x1a8]
physicalRuntime_004791e8:
    FADDP ST(1), ST(0)
physicalRuntime_004791ea:
    FLD dword ptr [ESP + 0xa8]
physicalRuntime_004791f1:
    FMUL dword ptr [EBP + 0x1ac]
physicalRuntime_004791f7:
    FADDP ST(1), ST(0)
physicalRuntime_004791f9:
    FSTP dword ptr [ESP]
physicalRuntime_004791fc:
    FLD dword ptr [ESP + 0x94]
physicalRuntime_00479203:
    FMUL dword ptr [EBP + 0x1a4]
physicalRuntime_00479209:
    FLD dword ptr [ESP + 0xa0]
physicalRuntime_00479210:
    FMUL dword ptr [EBP + 0x1a8]
physicalRuntime_00479216:
    FADDP ST(1), ST(0)
physicalRuntime_00479218:
    FLD dword ptr [ESP + 0xac]
physicalRuntime_0047921f:
    FMUL dword ptr [EBP + 0x1ac]
physicalRuntime_00479225:
    FADDP ST(1), ST(0)
physicalRuntime_00479227:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0047922b:
    FLD dword ptr [ESP + 0x98]
physicalRuntime_00479232:
    FMUL dword ptr [EBP + 0x1a4]
physicalRuntime_00479238:
    FLD dword ptr [ESP + 0xa4]
physicalRuntime_0047923f:
    FMUL dword ptr [EBP + 0x1a8]
physicalRuntime_00479245:
    FADDP ST(1), ST(0)
physicalRuntime_00479247:
    FLD dword ptr [ESP + 0xb0]
physicalRuntime_0047924e:
    FMUL dword ptr [EBP + 0x1ac]
physicalRuntime_00479254:
    FADDP ST(1), ST(0)
physicalRuntime_00479256:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0047925a:
    MOV EAX,dword ptr [ESP]
physicalRuntime_0047925d:
    MOV dword ptr [EBP + 0x18c],EAX
physicalRuntime_00479263:
    MOV EAX,dword ptr [ESP + 0x4]
physicalRuntime_00479267:
    MOV dword ptr [EBP + 0x190],EAX
physicalRuntime_0047926d:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_00479271:
    MOV dword ptr [EBP + 0x194],EAX
physicalRuntime_00479277:
    JMP physicalRuntime_00478af1
