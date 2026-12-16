//Complete original007da870; recovery\native\output\garage_ground_leaves_and_damage_parameters\function_007da870.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_007da870:
    PUSH ESI
physicalRuntime_007da871:
    PUSH EBX
physicalRuntime_007da872:
    SUB ESP,0x40
physicalRuntime_007da875:
    MOV EAX,ECX
physicalRuntime_007da877:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b7514]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_007da87d:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009b7518]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_007da883:
    MOV EBX,dword ptr [EAX + 0x14]
physicalRuntime_007da886:
    MOV EAX,dword ptr [EAX + 0x18]
physicalRuntime_007da889:
    CMP EBX,EAX
physicalRuntime_007da88b:
    JNC physicalRuntime_007da9f0
physicalRuntime_007da891:
    MOV ESI,0xbf800000
physicalRuntime_007da896:
    MOV dword ptr [ESP + 0x3c],ESI
physicalRuntime_007da89a:
    XOR ESI,ESI
physicalRuntime_007da89c:
    MOV dword ptr [ESP + 0x38],ESI
physicalRuntime_007da8a0:
    MOV dword ptr [ESP + 0x14],EAX
physicalRuntime_007da8a4:
    MOV dword ptr [ESP + 0x1c],EDX
physicalRuntime_007da8a8:
    MOV dword ptr [ESP + 0x18],ECX
physicalRuntime_007da8ac:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_007da8b0:
    MOV dword ptr [ESP],EBP
physicalRuntime_007da8b3:
    MOV ECX,dword ptr [EBX]
physicalRuntime_007da8b5:
    AND ECX,0xffffff
physicalRuntime_007da8bb:
    MOV EDI,ECX
physicalRuntime_007da8bd:
    SAR EDI,0x5
physicalRuntime_007da8c0:
    MOV ESI,0x1
physicalRuntime_007da8c5:
    SHL ESI,CL
physicalRuntime_007da8c7:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_007da8cb:
    MOV EDX,dword ptr [EAX + 0x38]
physicalRuntime_007da8ce:
    TEST dword ptr [EDX + EDI*0x4],ESI
physicalRuntime_007da8d1:
    JNZ physicalRuntime_007da9da
physicalRuntime_007da8d7:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009b751c]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_007da8dd:
    ADD ECX,ECX
physicalRuntime_007da8df:
    ADD ECX,ECX
physicalRuntime_007da8e1:
    LEA EBP,[ECX + ECX*0x1]
physicalRuntime_007da8e4:
    ADD EBP,EBP
physicalRuntime_007da8e6:
    ADD EBP,EBP
physicalRuntime_007da8e8:
    SUB EBP,ECX
physicalRuntime_007da8ea:
    MOV ECX,dword ptr [EBP + EDX*0x1 + 0xc]
physicalRuntime_007da8ee:
    FLD dword ptr [EBP + EDX*0x1 + 0xc]
physicalRuntime_007da8f2:
    MOV dword ptr [ESP + 0x2c],ECX
physicalRuntime_007da8f6:
    MOV EAX,dword ptr [EBP + EDX*0x1 + 0x10]
physicalRuntime_007da8fa:
    MOV dword ptr [ESP + 0x30],EAX
physicalRuntime_007da8fe:
    MOV EAX,dword ptr [EBP + EDX*0x1 + 0x14]
physicalRuntime_007da902:
    MOV dword ptr [ESP + 0x34],EAX
physicalRuntime_007da906:
    FLD dword ptr [EBP + EDX*0x1 + 0x18]
physicalRuntime_007da90a:
    MOV EAX,dword ptr [EBP + EDX*0x1 + 0x18]
physicalRuntime_007da90e:
    MOV dword ptr [ESP + 0x3c],EAX
physicalRuntime_007da912:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_007da916:
    FLD dword ptr [physicalRuntimeConstant00925d94]
physicalRuntime_007da91c:
    FLD dword ptr [EAX]
physicalRuntime_007da91e:
    FCOM ST(3)
physicalRuntime_007da920:
    FNSTSW AX
physicalRuntime_007da922:
    SAHF
physicalRuntime_007da923:
    JBE physicalRuntime_007da931
physicalRuntime_007da925:
    FSUB ST(3), ST(0)
physicalRuntime_007da927:
    FXCH ST(3)
physicalRuntime_007da929:
    FMUL st(0), ST(0)
physicalRuntime_007da92b:
    FADD ST(1), ST(0)
physicalRuntime_007da92d:
    FXCH ST(3)
physicalRuntime_007da92f:
    JMP physicalRuntime_007da94b
physicalRuntime_007da931:
    FSTP ST(0)
physicalRuntime_007da933:
    MOV ECX,dword ptr [ESP + 0x1c]
physicalRuntime_007da937:
    FLD dword ptr [ECX + 0xc]
physicalRuntime_007da93a:
    FCOM ST(3)
physicalRuntime_007da93c:
    FNSTSW AX
physicalRuntime_007da93e:
    SAHF
physicalRuntime_007da93f:
    JNC physicalRuntime_007da94b
physicalRuntime_007da941:
    FSUB ST(3), ST(0)
physicalRuntime_007da943:
    FXCH ST(3)
physicalRuntime_007da945:
    FMUL st(0), ST(0)
physicalRuntime_007da947:
    FADD ST(1), ST(0)
physicalRuntime_007da949:
    FXCH ST(3)
physicalRuntime_007da94b:
    FSTP ST(3)
physicalRuntime_007da94d:
    FSTP ST(2)
physicalRuntime_007da94f:
    MOV ECX,dword ptr [ESP + 0x1c]
physicalRuntime_007da953:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_007da956:
    FCOM dword ptr [ESP + 0x30]
physicalRuntime_007da95a:
    FNSTSW AX
physicalRuntime_007da95c:
    SAHF
physicalRuntime_007da95d:
    JBE physicalRuntime_007da96b
physicalRuntime_007da95f:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_007da963:
    FSUB st(0), ST(1)
physicalRuntime_007da965:
    FMUL st(0), ST(0)
physicalRuntime_007da967:
    FADDP ST(3), ST(0)
physicalRuntime_007da969:
    JMP physicalRuntime_007da989
physicalRuntime_007da96b:
    FSTP ST(0)
physicalRuntime_007da96d:
    FLD dword ptr [ECX + 0x10]
physicalRuntime_007da970:
    FCOM dword ptr [ESP + 0x30]
physicalRuntime_007da974:
    FNSTSW AX
physicalRuntime_007da976:
    SAHF
physicalRuntime_007da977:
    JNC physicalRuntime_007da989
physicalRuntime_007da979:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_007da97d:
    FSUB st(0), ST(1)
physicalRuntime_007da97f:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_007da983:
    FSUB st(0), ST(2)
physicalRuntime_007da985:
    FMULP ST(1), ST(0)
physicalRuntime_007da987:
    FADDP ST(3), ST(0)
physicalRuntime_007da989:
    FSTP ST(0)
physicalRuntime_007da98b:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_007da98e:
    FCOM dword ptr [ESP + 0x34]
physicalRuntime_007da992:
    FNSTSW AX
physicalRuntime_007da994:
    SAHF
physicalRuntime_007da995:
    JBE physicalRuntime_007da9a3
physicalRuntime_007da997:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_007da99b:
    FSUB st(0), ST(1)
physicalRuntime_007da99d:
    FMUL st(0), ST(0)
physicalRuntime_007da99f:
    FADDP ST(3), ST(0)
physicalRuntime_007da9a1:
    JMP physicalRuntime_007da9c1
physicalRuntime_007da9a3:
    FSTP ST(0)
physicalRuntime_007da9a5:
    FLD dword ptr [ECX + 0x14]
physicalRuntime_007da9a8:
    FCOM dword ptr [ESP + 0x34]
physicalRuntime_007da9ac:
    FNSTSW AX
physicalRuntime_007da9ae:
    SAHF
physicalRuntime_007da9af:
    JNC physicalRuntime_007da9c1
physicalRuntime_007da9b1:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_007da9b5:
    FSUB st(0), ST(1)
physicalRuntime_007da9b7:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_007da9bb:
    FSUB st(0), ST(2)
physicalRuntime_007da9bd:
    FMULP ST(1), ST(0)
physicalRuntime_007da9bf:
    FADDP ST(3), ST(0)
physicalRuntime_007da9c1:
    FSTP ST(0)
physicalRuntime_007da9c3:
    XOR ECX,ECX
physicalRuntime_007da9c5:
    FCOMPP
physicalRuntime_007da9c7:
    FNSTSW AX
physicalRuntime_007da9c9:
    SAHF
physicalRuntime_007da9ca:
    MOV EAX,0x1
physicalRuntime_007da9cf:
    JNC physicalRuntime_007da9d3
physicalRuntime_007da9d1:
    MOV EAX,ECX
physicalRuntime_007da9d3:
    MOVZX EAX,AL
physicalRuntime_007da9d6:
    TEST EAX,EAX
physicalRuntime_007da9d8:
    JNZ physicalRuntime_007da9f6
physicalRuntime_007da9da:
    ADD EBX,0x4
physicalRuntime_007da9dd:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_007da9e1:
    CMP EBX,EAX
physicalRuntime_007da9e3:
    JC physicalRuntime_007da8b3
physicalRuntime_007da9e9:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_007da9ed:
    MOV EBP,dword ptr [ESP]
physicalRuntime_007da9f0:
    ADD ESP,0x40
physicalRuntime_007da9f3:
    POP EBX
physicalRuntime_007da9f4:
    POP ESI
physicalRuntime_007da9f5:
    RET
physicalRuntime_007da9f6:
    MOV ECX,dword ptr [ESP + 0x18]
physicalRuntime_007da9fa:
    LEA EAX,[ECX + 0x20]
physicalRuntime_007da9fd:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_007daa01:
    MOV EAX,dword ptr [ECX + 0x24]
physicalRuntime_007daa04:
    MOV ECX,dword ptr [ECX + 0x20]
physicalRuntime_007daa07:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_007daa0b:
    LEA EAX,[EAX + 0x1]
physicalRuntime_007daa0e:
    CMP EAX,ECX
physicalRuntime_007daa10:
    MOV dword ptr [ESP + 0x10],EAX
physicalRuntime_007daa14:
    JG physicalRuntime_007daa29
physicalRuntime_007daa16:
    MOV ECX,dword ptr [ESP + 0x18]
physicalRuntime_007daa1a:
    MOV dword ptr [ECX + 0x24],EAX
physicalRuntime_007daa1d:
    MOV EAX,dword ptr [ECX + 0x28]
physicalRuntime_007daa20:
    MOV dword ptr [ESP + 0x10],EAX
physicalRuntime_007daa24:
    JMP physicalRuntime_007daabe
physicalRuntime_007daa29:
    CMP EAX,ECX
physicalRuntime_007daa2b:
    JLE physicalRuntime_007daa54
physicalRuntime_007daa2d:
    MOV ECX,EAX
physicalRuntime_007daa2f:
    ADD ECX,0x3f
physicalRuntime_007daa32:
    MOV EAX,0x80000001
physicalRuntime_007daa37:
    IMUL ECX
physicalRuntime_007daa39:
    ADD EDX,ECX
physicalRuntime_007daa3b:
    SAR EDX,0x5
physicalRuntime_007daa3e:
    SAR ECX,0x1f
physicalRuntime_007daa41:
    SUB EDX,ECX
physicalRuntime_007daa43:
    ADD EDX,EDX
physicalRuntime_007daa45:
    ADD EDX,EDX
physicalRuntime_007daa47:
    ADD EDX,EDX
physicalRuntime_007daa49:
    ADD EDX,EDX
physicalRuntime_007daa4b:
    ADD EDX,EDX
physicalRuntime_007daa4d:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_007daa50:
    MOV dword ptr [ESP + 0x10],EAX
physicalRuntime_007daa54:
    MOV dword ptr [ESP + 0x20],EBP
physicalRuntime_007daa58:
    MOV EBP,dword ptr [ESP + 0x18]
physicalRuntime_007daa5c:
    MOV ECX,dword ptr [EBP + 0x2c]
physicalRuntime_007daa5f:
    MOV dword ptr [ESP + 0xc],ECX
physicalRuntime_007daa63:
    MOV EDX,EAX
physicalRuntime_007daa65:
    ADD EDX,EDX
physicalRuntime_007daa67:
    ADD EDX,EDX
physicalRuntime_007daa69:
    ADD EDX,EDX
physicalRuntime_007daa6b:
    ADD EDX,EDX
physicalRuntime_007daa6d:
    ADD EDX,EDX
physicalRuntime_007daa6f:
    ADD EDX,EDX
physicalRuntime_007daa71:
    ADD EDX,EDX
physicalRuntime_007daa73:
    MOV EAX,dword ptr [ECX]
physicalRuntime_007daa75:
    PUSH EDX
physicalRuntime_007daa76:
    PUSH dword ptr [EBP + 0x28]
physicalRuntime_007daa79:
    MOV EBP,dword ptr [ESP + 0x28]
physicalRuntime_007daa7d:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_007daa80:
    MOV dword ptr [ESP + 0x10],EAX
physicalRuntime_007daa84:
    MOV ECX,dword ptr [ESP + 0xc]
physicalRuntime_007daa88:
    MOV EAX,dword ptr [ECX]
physicalRuntime_007daa8a:
    MOV EDX,dword ptr [ESP + 0x10]
physicalRuntime_007daa8e:
    PUSH EDX
physicalRuntime_007daa8f:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_007daa92:
    MOV EDX,dword ptr [ESP + 0x10]
physicalRuntime_007daa96:
    TEST EDX,EDX
physicalRuntime_007daa98:
    JZ physicalRuntime_007dab16
physicalRuntime_007daa9a:
    SHR EAX,0x7
physicalRuntime_007daa9d:
    MOV EDX,dword ptr [ESP + 0x18]
physicalRuntime_007daaa1:
    MOV ECX,dword ptr [EDX + 0x24]
physicalRuntime_007daaa4:
    MOV dword ptr [EDX + 0x20],EAX
physicalRuntime_007daaa7:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_007daaab:
    MOV dword ptr [EDX + 0x28],EAX
physicalRuntime_007daaae:
    LEA EAX,[ECX + 0x1]
physicalRuntime_007daab1:
    MOV dword ptr [ESP + 0xc],ECX
physicalRuntime_007daab5:
    MOV dword ptr [EDX + 0x24],EAX
physicalRuntime_007daab8:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009b751c]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_007daabe:
    MOV dword ptr [ESP + 0x24],ESI
physicalRuntime_007daac2:
    MOV ECX,dword ptr [ESP + 0xc]
physicalRuntime_007daac6:
    ADD ECX,ECX
physicalRuntime_007daac8:
    MOV dword ptr [ESP + 0x28],EBX
physicalRuntime_007daacc:
    ADD ECX,ECX
physicalRuntime_007daace:
    ADD ECX,ECX
physicalRuntime_007daad0:
    ADD ECX,ECX
physicalRuntime_007daad2:
    MOV ESI,dword ptr [ESP + 0x10]
physicalRuntime_007daad6:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_007daada:
    MOV dword ptr [ESI + ECX*0x8],EBX
physicalRuntime_007daadd:
    MOV EBX,dword ptr [EAX + 0x28]
physicalRuntime_007daae0:
    MOV dword ptr [EBX + ECX*0x8 + 0x4],0x0
physicalRuntime_007daae8:
    MOV EBX,dword ptr [EAX + 0x28]
physicalRuntime_007daaeb:
    MOV ESI,dword ptr [EBP + EDX*0x1]
physicalRuntime_007daaef:
    MOV dword ptr [EBX + ECX*0x8 + 0x8],ESI
physicalRuntime_007daaf3:
    MOV ESI,dword ptr [EBP + EDX*0x1 + 0x4]
physicalRuntime_007daaf7:
    MOV dword ptr [EBX + ECX*0x8 + 0xc],ESI
physicalRuntime_007daafb:
    MOV EDX,dword ptr [EBP + EDX*0x1 + 0x8]
physicalRuntime_007daaff:
    MOV EBP,dword ptr [ESP + 0x24]
physicalRuntime_007dab03:
    MOV dword ptr [EBX + ECX*0x8 + 0x10],EDX
physicalRuntime_007dab07:
    MOV EAX,dword ptr [EAX + 0x38]
physicalRuntime_007dab0a:
    MOV EBX,dword ptr [ESP + 0x28]
physicalRuntime_007dab0e:
    OR dword ptr [EAX + EDI*0x4],EBP
physicalRuntime_007dab11:
    JMP physicalRuntime_007da9da
physicalRuntime_007dab16:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_007dab1a:
    LEA ECX,[EAX + 0x28]
physicalRuntime_007dab1d:
    LEA EDX,[EAX + 0x24]
physicalRuntime_007dab20:
    PUSH 0x40
physicalRuntime_007dab22:
    PUSH 0x0
physicalRuntime_007dab24:
    PUSH 0x80
physicalRuntime_007dab29:
    PUSH 0x1
physicalRuntime_007dab2b:
    PUSH dword ptr [EAX + 0x24]
physicalRuntime_007dab2e:
    PUSH dword ptr [EAX + 0x2c]
physicalRuntime_007dab31:
    PUSH EDX
physicalRuntime_007dab32:
    MOV EDX,dword ptr [ESP + 0x24]
physicalRuntime_007dab36:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_007dab3b:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_007dab3f:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009b751c]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_007dab45:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_007dab49:
    MOV ECX,dword ptr [EAX + 0x28]
physicalRuntime_007dab4c:
    MOV dword ptr [ESP + 0x10],ECX
physicalRuntime_007dab50:
    JMP physicalRuntime_007daabe
