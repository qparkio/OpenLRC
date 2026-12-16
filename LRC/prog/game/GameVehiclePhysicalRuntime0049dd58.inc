//Complete original0049dd58; recovery\native\output\garage_physical_lifecycle_tables\function_0049dd58.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0049dd58:
    PUSH EDI
physicalRuntime_0049dd59:
    PUSH ESI
physicalRuntime_0049dd5a:
    PUSH EBP
physicalRuntime_0049dd5b:
    PUSH EBX
physicalRuntime_0049dd5c:
    SUB ESP,0xe4
physicalRuntime_0049dd62:
    MOV EBX,ECX
physicalRuntime_0049dd64:
    MOV EDX,dword ptr [ESP + 0xfc]
physicalRuntime_0049dd6b:
    MOV ECX,dword ptr [ESP + 0x12c]
physicalRuntime_0049dd72:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_0049dd75:
    MOV byte ptr [EBX + 0x5ac],0x0
physicalRuntime_0049dd7c:
    ADD EAX,EAX
physicalRuntime_0049dd7e:
    SUB EAX,EDX
physicalRuntime_0049dd80:
    LEA EAX,[EDX + EAX*0x4]
physicalRuntime_0049dd83:
    LEA EDI,[EDX + EAX*0x4]
physicalRuntime_0049dd86:
    MOV ESI,dword ptr [EBX + 0x1f4]
physicalRuntime_0049dd8c:
    FLD dword ptr [ECX]
physicalRuntime_0049dd8e:
    CMP dword ptr [ESI + EDI*0x8 + 0xe4],0x0
physicalRuntime_0049dd96:
    FST dword ptr [ESP + 0x40]
physicalRuntime_0049dd9a:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_0049dd9d:
    FST dword ptr [ESP + 0x30]
physicalRuntime_0049dda1:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_0049dda4:
    FST dword ptr [ESP + 0x44]
physicalRuntime_0049dda8:
    JL physicalRuntime_0049de98
physicalRuntime_0049ddae:
    FSTP ST(2)
physicalRuntime_0049ddb0:
    FSTP ST(1)
physicalRuntime_0049ddb2:
    FSTP ST(0)
physicalRuntime_0049ddb4:
    MOV byte ptr [EBX + 0x5ae],0x0
physicalRuntime_0049ddbb:
    MOV EBP,dword ptr [ESI + EDI*0x8 + 0xe4]
physicalRuntime_0049ddc2:
    LEA EDX,[EBP + EBP*0x4]
physicalRuntime_0049ddc6:
    ADD EDX,EDX
physicalRuntime_0049ddc8:
    ADD EDX,EDX
physicalRuntime_0049ddca:
    LEA EBP,[EDX + EDX*0x1]
physicalRuntime_0049ddcd:
    ADD EBP,EBP
physicalRuntime_0049ddcf:
    ADD EBP,EBP
physicalRuntime_0049ddd1:
    ADD EBP,EBP
physicalRuntime_0049ddd3:
    SUB EBP,EDX
physicalRuntime_0049ddd5:
    MOV EDX,dword ptr [EBX + 0x4bc]
physicalRuntime_0049dddb:
    FLD dword ptr [ESI + EDI*0x8 + 0x58]
physicalRuntime_0049dddf:
    FLD ST(0)
physicalRuntime_0049dde1:
    FMUL st(0), ST(0)
physicalRuntime_0049dde3:
    FLD dword ptr [ESI + EDI*0x8 + 0x5c]
physicalRuntime_0049dde7:
    FLD ST(0)
physicalRuntime_0049dde9:
    FMUL st(0), ST(0)
physicalRuntime_0049ddeb:
    FLD dword ptr [ESI + EDI*0x8 + 0x60]
physicalRuntime_0049ddef:
    FXCH ST(1)
physicalRuntime_0049ddf1:
    FADDP ST(3), ST(0)
physicalRuntime_0049ddf3:
    FLD ST(0)
physicalRuntime_0049ddf5:
    FMUL st(0), ST(0)
physicalRuntime_0049ddf7:
    FADDP ST(3), ST(0)
physicalRuntime_0049ddf9:
    FXCH ST(2)
physicalRuntime_0049ddfb:
    FSQRT
physicalRuntime_0049ddfd:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049de03:
    FCOM ST(1)
physicalRuntime_0049de05:
    FNSTSW AX
physicalRuntime_0049de07:
    SAHF
physicalRuntime_0049de08:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0049de0c:
    JZ physicalRuntime_0049e868
physicalRuntime_0049de12:
    FDIV ST(3), ST(0)
physicalRuntime_0049de14:
    FDIV ST(1), ST(0)
physicalRuntime_0049de16:
    FDIVP ST(2), ST(0)
physicalRuntime_0049de18:
    MOV EAX,dword ptr [ESP + 0x104]
physicalRuntime_0049de1f:
    FLD ST(1)
physicalRuntime_0049de21:
    FLD ST(1)
physicalRuntime_0049de23:
    FLD dword ptr [EAX]
physicalRuntime_0049de25:
    FSUB dword ptr [ESI + EDI*0x8 + 0x64]
physicalRuntime_0049de29:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0049de2c:
    FXCH ST(1)
physicalRuntime_0049de2e:
    FMUL ST(5), ST(0)
physicalRuntime_0049de30:
    FMULP ST(4), ST(0)
physicalRuntime_0049de32:
    FSUB dword ptr [ESI + EDI*0x8 + 0x68]
physicalRuntime_0049de36:
    FMUL ST(2), ST(0)
physicalRuntime_0049de38:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0049de3b:
    FSUB dword ptr [ESI + EDI*0x8 + 0x6c]
physicalRuntime_0049de3f:
    FMUL ST(2), ST(0)
physicalRuntime_0049de41:
    FXCH ST(3)
physicalRuntime_0049de43:
    FSUBP ST(2), ST(0)
physicalRuntime_0049de45:
    FXCH ST(2)
physicalRuntime_0049de47:
    FMUL st(0), ST(5)
physicalRuntime_0049de49:
    FSUBP ST(4), ST(0)
physicalRuntime_0049de4b:
    FXCH ST(1)
physicalRuntime_0049de4d:
    FMULP ST(4), ST(0)
physicalRuntime_0049de4f:
    FXCH ST(1)
physicalRuntime_0049de51:
    FSUBP ST(3), ST(0)
physicalRuntime_0049de53:
    FST dword ptr [ESP + 0xc0]
physicalRuntime_0049de5a:
    FXCH ST(1)
physicalRuntime_0049de5c:
    FST dword ptr [ESP + 0xc4]
physicalRuntime_0049de63:
    FXCH ST(2)
physicalRuntime_0049de65:
    FST dword ptr [ESP + 0xc8]
physicalRuntime_0049de6c:
    FLD dword ptr [EBP + EDX*0x1 + 0xd4]
physicalRuntime_0049de73:
    FMUL dword ptr [ESP + 0x100]
physicalRuntime_0049de7a:
    FMUL ST(2), ST(0)
physicalRuntime_0049de7c:
    FMUL ST(3), ST(0)
physicalRuntime_0049de7e:
    FMULP ST(1), ST(0)
physicalRuntime_0049de80:
    FXCH ST(1)
physicalRuntime_0049de82:
    FSUBR dword ptr [ECX]
physicalRuntime_0049de84:
    FST dword ptr [ECX]
physicalRuntime_0049de86:
    FXCH ST(2)
physicalRuntime_0049de88:
    FSUBR dword ptr [ECX + 0x4]
physicalRuntime_0049de8b:
    FST dword ptr [ECX + 0x4]
physicalRuntime_0049de8e:
    FXCH ST(1)
physicalRuntime_0049de90:
    FSUBR dword ptr [ECX + 0x8]
physicalRuntime_0049de93:
    FST dword ptr [ECX + 0x8]
physicalRuntime_0049de96:
    JMP physicalRuntime_0049dea2
physicalRuntime_0049de98:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049de9e:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0049dea2:
    MOV EDX,dword ptr [ESP + 0x10c]
physicalRuntime_0049dea9:
    FLD ST(2)
physicalRuntime_0049deab:
    FLD ST(2)
physicalRuntime_0049dead:
    FLD dword ptr [EDX]
physicalRuntime_0049deaf:
    FMUL ST(2), ST(0)
physicalRuntime_0049deb1:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_0049deb4:
    FMUL ST(2), ST(0)
physicalRuntime_0049deb6:
    FXCH ST(2)
physicalRuntime_0049deb8:
    FADDP ST(3), ST(0)
physicalRuntime_0049deba:
    FXCH ST(1)
physicalRuntime_0049debc:
    FST dword ptr [ESP + 0x24]
physicalRuntime_0049dec0:
    FLD ST(3)
physicalRuntime_0049dec2:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_0049dec5:
    FMUL ST(1), ST(0)
physicalRuntime_0049dec7:
    FXCH ST(1)
physicalRuntime_0049dec9:
    FADDP ST(4), ST(0)
physicalRuntime_0049decb:
    FST dword ptr [ESP + 0x20]
physicalRuntime_0049decf:
    FLD ST(2)
physicalRuntime_0049ded1:
    FMUL st(0), ST(4)
physicalRuntime_0049ded3:
    FXCH ST(4)
physicalRuntime_0049ded5:
    FST dword ptr [ESP + 0x10]
physicalRuntime_0049ded9:
    FMUL ST(2), ST(0)
physicalRuntime_0049dedb:
    FXCH ST(4)
physicalRuntime_0049dedd:
    FST dword ptr [ESP + 0x34]
physicalRuntime_0049dee1:
    FXCH ST(4)
physicalRuntime_0049dee3:
    FMULP ST(1), ST(0)
physicalRuntime_0049dee5:
    FXCH ST(3)
physicalRuntime_0049dee7:
    FSUBP ST(6), ST(0)
physicalRuntime_0049dee9:
    FST dword ptr [ESP + 0x3c]
physicalRuntime_0049deed:
    FSUBP ST(4), ST(0)
physicalRuntime_0049deef:
    FXCH ST(1)
physicalRuntime_0049def1:
    FSUB ST(2), ST(0)
physicalRuntime_0049def3:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0049def7:
    FXCH ST(3)
physicalRuntime_0049def9:
    FSTP dword ptr [ESP + 0xd8]
physicalRuntime_0049df00:
    FXCH ST(1)
physicalRuntime_0049df02:
    FSTP dword ptr [ESP + 0xdc]
physicalRuntime_0049df09:
    FSTP dword ptr [ESP + 0xe0]
physicalRuntime_0049df10:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_0049df14:
    FLD ST(0)
physicalRuntime_0049df16:
    FMUL st(0), ST(2)
physicalRuntime_0049df18:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_0049df1c:
    FLD ST(0)
physicalRuntime_0049df1e:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0049df22:
    FMUL ST(1), ST(0)
physicalRuntime_0049df24:
    FXCH ST(1)
physicalRuntime_0049df26:
    FADDP ST(3), ST(0)
physicalRuntime_0049df28:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_0049df2c:
    FLD ST(0)
physicalRuntime_0049df2e:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0049df32:
    FMUL ST(1), ST(0)
physicalRuntime_0049df34:
    FXCH ST(1)
physicalRuntime_0049df36:
    FADDP ST(5), ST(0)
physicalRuntime_0049df38:
    FXCH ST(4)
physicalRuntime_0049df3a:
    FMUL ST(6), ST(0)
physicalRuntime_0049df3c:
    FMUL ST(2), ST(0)
physicalRuntime_0049df3e:
    FMULP ST(4), ST(0)
physicalRuntime_0049df40:
    FXCH ST(5)
physicalRuntime_0049df42:
    FSUBP ST(4), ST(0)
physicalRuntime_0049df44:
    FSUBP ST(1), ST(0)
physicalRuntime_0049df46:
    FXCH ST(1)
physicalRuntime_0049df48:
    FSUBP ST(3), ST(0)
physicalRuntime_0049df4a:
    FXCH ST(1)
physicalRuntime_0049df4c:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_0049df50:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_0049df54:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_0049df58:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0049df5c:
    FCOMP dword ptr [ESP + 0x18]
physicalRuntime_0049df60:
    FNSTSW AX
physicalRuntime_0049df62:
    SAHF
physicalRuntime_0049df63:
    JNC physicalRuntime_0049e6b1
physicalRuntime_0049df69:
    MOV ECX,dword ptr [ESP + 0x130]
physicalRuntime_0049df70:
    MOV EDX,dword ptr [ESP + 0x134]
physicalRuntime_0049df77:
    CALL physicalRuntimeDependency006b7cd8
physicalRuntime_0049df7c:
    MOV dword ptr [ESP + 0x38],EAX
physicalRuntime_0049df80:
    MOV ECX,dword ptr [ESP + 0x130]
physicalRuntime_0049df87:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_0049df8c:
    MOV EAX,dword ptr [EAX + 0x4]
physicalRuntime_0049df8f:
    TEST EAX,EAX
physicalRuntime_0049df91:
    MOV dword ptr [ESP + 0x2c],EAX
physicalRuntime_0049df95:
    JL physicalRuntime_0049dfa4
physicalRuntime_0049df97:
    CALL physicalRuntimeDependency006b7c10
physicalRuntime_0049df9c:
    MOV EDX,dword ptr [ESP + 0x2c]
physicalRuntime_0049dfa0:
    CMP EDX,EAX
physicalRuntime_0049dfa2:
    JLE physicalRuntime_0049dfcd
physicalRuntime_0049dfa4:
    MOV ECX,offset physicalRuntimeText009c9ae4
physicalRuntime_0049dfa9:
    MOV EDX,0x4dd
physicalRuntime_0049dfae:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0049dfb3:
    MOV EAX,dword ptr [ESP + 0x130]
physicalRuntime_0049dfba:
    PUSH EAX
physicalRuntime_0049dfbb:
    MOV EDX,dword ptr [ESP + 0x30]
physicalRuntime_0049dfbf:
    PUSH EDX
physicalRuntime_0049dfc0:
    PUSH offset physicalRuntimeText009ca580
physicalRuntime_0049dfc5:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0049dfca:
    ADD ESP,0xc
physicalRuntime_0049dfcd:
    CALL physicalRuntimeDependency004cd54c
physicalRuntime_0049dfd2:
    MOVZX EAX,AL
physicalRuntime_0049dfd5:
    TEST EAX,EAX
physicalRuntime_0049dfd7:
    JNZ physicalRuntime_0049dfea
physicalRuntime_0049dfd9:
    MOV EDX,dword ptr [ESI + EDI*0x8 + 0xe4]
physicalRuntime_0049dfe0:
    TEST EDX,EDX
physicalRuntime_0049dfe2:
    JL physicalRuntime_0049e889
physicalRuntime_0049dfe8:
    JMP physicalRuntime_0049dff1
physicalRuntime_0049dfea:
    MOV EDX,dword ptr [ESI + EDI*0x8 + 0xe4]
physicalRuntime_0049dff1:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_0049dff5:
    TEST EDX,EDX
physicalRuntime_0049dff7:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0049dffa:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_0049dffe:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0049e001:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0049e005:
    JL physicalRuntime_0049e1dd
physicalRuntime_0049e00b:
    CALL physicalRuntimeDependency004cd54c
physicalRuntime_0049e010:
    MOVZX EAX,AL
physicalRuntime_0049e013:
    TEST EAX,EAX
physicalRuntime_0049e015:
    JNZ physicalRuntime_0049e08c
physicalRuntime_0049e017:
    XOR ECX,ECX
physicalRuntime_0049e019:
    MOV EBP,dword ptr [EBX + 0x444]
physicalRuntime_0049e01f:
    TEST EBP,EBP
physicalRuntime_0049e021:
    JLE physicalRuntime_0049e03a
physicalRuntime_0049e023:
    MOV EDX,dword ptr [EBX + 0x448]
physicalRuntime_0049e029:
    MOV EAX,dword ptr [ESI + EDI*0x8 + 0xe4]
physicalRuntime_0049e030:
    CMP EAX,dword ptr [EDX + ECX*0x4]
physicalRuntime_0049e033:
    JZ physicalRuntime_0049e03f
physicalRuntime_0049e035:
    INC ECX
physicalRuntime_0049e036:
    CMP ECX,EBP
physicalRuntime_0049e038:
    JL physicalRuntime_0049e030
physicalRuntime_0049e03a:
    MOV ECX,0xffffffff
physicalRuntime_0049e03f:
    TEST ECX,ECX
physicalRuntime_0049e041:
    JL physicalRuntime_0049e052
physicalRuntime_0049e043:
    CMP ECX,EBP
physicalRuntime_0049e045:
    JGE physicalRuntime_0049e04e
physicalRuntime_0049e047:
    MOV EAX,0x1
physicalRuntime_0049e04c:
    JMP physicalRuntime_0049e054
physicalRuntime_0049e04e:
    XOR EAX,EAX
physicalRuntime_0049e050:
    JMP physicalRuntime_0049e054
physicalRuntime_0049e052:
    XOR EAX,EAX
physicalRuntime_0049e054:
    TEST EAX,EAX
physicalRuntime_0049e056:
    JZ physicalRuntime_0049e08c
physicalRuntime_0049e058:
    MOV EDX,dword ptr [ESP + 0x2c]
physicalRuntime_0049e05c:
    MOV dword ptr [EBX + 0x434],EDX
physicalRuntime_0049e062:
    MOV EBP,dword ptr [ESI + EDI*0x8 + 0xe4]
physicalRuntime_0049e069:
    MOV dword ptr [EBX + 0x438],EBP
physicalRuntime_0049e06f:
    FLD dword ptr [EBX + 0x43c]
physicalRuntime_0049e075:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0049e079:
    FCHS
physicalRuntime_0049e07b:
    FCOM ST(1)
physicalRuntime_0049e07d:
    FNSTSW AX
physicalRuntime_0049e07f:
    SAHF
physicalRuntime_0049e080:
    JC physicalRuntime_0049e084
physicalRuntime_0049e082:
    FST ST(1)
physicalRuntime_0049e084:
    FSTP ST(0)
physicalRuntime_0049e086:
    FSTP dword ptr [EBX + 0x43c]
physicalRuntime_0049e08c:
    MOV EDX,dword ptr [ESI + EDI*0x8 + 0xe4]
physicalRuntime_0049e093:
    LEA EBP,[EDX + EDX*0x4]
physicalRuntime_0049e096:
    ADD EBP,EBP
physicalRuntime_0049e098:
    ADD EBP,EBP
physicalRuntime_0049e09a:
    LEA EAX,[EBP + EBP*0x1]
physicalRuntime_0049e09e:
    ADD EAX,EAX
physicalRuntime_0049e0a0:
    ADD EAX,EAX
physicalRuntime_0049e0a2:
    ADD EAX,EAX
physicalRuntime_0049e0a4:
    SUB EAX,EBP
physicalRuntime_0049e0a6:
    MOV EDX,dword ptr [EBX + 0x4bc]
physicalRuntime_0049e0ac:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0049e0b0:
    FMUL dword ptr [EAX + EDX*0x1 + 0xec]
physicalRuntime_0049e0b7:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0049e0bb:
    FLD dword ptr [ESI + EDI*0x8 + 0x40]
physicalRuntime_0049e0bf:
    FLD ST(0)
physicalRuntime_0049e0c1:
    FLD dword ptr [ESI + EDI*0x8 + 0x44]
physicalRuntime_0049e0c5:
    FLD dword ptr [ESI + EDI*0x8 + 0x48]
physicalRuntime_0049e0c9:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049e0cf:
    FMUL ST(2), ST(0)
physicalRuntime_0049e0d1:
    FLD ST(1)
physicalRuntime_0049e0d3:
    FXCH ST(1)
physicalRuntime_0049e0d5:
    FST dword ptr [ESP + 0x24]
physicalRuntime_0049e0d9:
    FXCH ST(1)
physicalRuntime_0049e0db:
    FSUBR st(0), ST(3)
physicalRuntime_0049e0dd:
    FXCH ST(1)
physicalRuntime_0049e0df:
    FMUL ST(4), ST(0)
physicalRuntime_0049e0e1:
    FMULP ST(2), ST(0)
physicalRuntime_0049e0e3:
    FXCH ST(1)
physicalRuntime_0049e0e5:
    FADDP ST(3), ST(0)
physicalRuntime_0049e0e7:
    FXCH ST(1)
physicalRuntime_0049e0e9:
    FSUBP ST(3), ST(0)
physicalRuntime_0049e0eb:
    FLD ST(0)
physicalRuntime_0049e0ed:
    FMUL st(0), ST(0)
physicalRuntime_0049e0ef:
    FLD ST(2)
physicalRuntime_0049e0f1:
    FMUL st(0), ST(0)
physicalRuntime_0049e0f3:
    FADDP ST(1), ST(0)
physicalRuntime_0049e0f5:
    FLD ST(3)
physicalRuntime_0049e0f7:
    FMUL st(0), ST(0)
physicalRuntime_0049e0f9:
    FADDP ST(1), ST(0)
physicalRuntime_0049e0fb:
    FSQRT
physicalRuntime_0049e0fd:
    FCOM dword ptr [physicalRuntimeConstant008faf48]
physicalRuntime_0049e103:
    FNSTSW AX
physicalRuntime_0049e105:
    SAHF
physicalRuntime_0049e106:
    JBE physicalRuntime_0049e129
physicalRuntime_0049e108:
    FCOM dword ptr [ESP + 0x24]
physicalRuntime_0049e10c:
    FNSTSW AX
physicalRuntime_0049e10e:
    SAHF
physicalRuntime_0049e10f:
    JZ physicalRuntime_0049ea3c
physicalRuntime_0049e115:
    FDIV ST(1), ST(0)
physicalRuntime_0049e117:
    FDIV ST(2), ST(0)
physicalRuntime_0049e119:
    FDIVP ST(3), ST(0)
physicalRuntime_0049e11b:
    FLD dword ptr [physicalRuntimeConstant008faf4c]
physicalRuntime_0049e121:
    FXCH ST(2)
physicalRuntime_0049e123:
    FXCH ST(1)
physicalRuntime_0049e125:
    FXCH ST(3)
physicalRuntime_0049e127:
    JMP physicalRuntime_0049e149
physicalRuntime_0049e129:
    FSTP ST(0)
physicalRuntime_0049e12b:
    FSTP ST(1)
physicalRuntime_0049e12d:
    FSTP ST(1)
physicalRuntime_0049e12f:
    FSTP ST(0)
physicalRuntime_0049e131:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049e137:
    FLD dword ptr [physicalRuntimeConstant008faf4c]
physicalRuntime_0049e13d:
    FLD dword ptr [physicalRuntimeConstant008faf4c]
physicalRuntime_0049e143:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049e149:
    FLD dword ptr [EBX + 0x168]
physicalRuntime_0049e14f:
    FST dword ptr [ESP + 0x14]
physicalRuntime_0049e153:
    FLD dword ptr [EBX + 0x16c]
physicalRuntime_0049e159:
    FXCH ST(1)
physicalRuntime_0049e15b:
    FMUL st(0), ST(0)
physicalRuntime_0049e15d:
    FLD dword ptr [EBX + 0x170]
physicalRuntime_0049e163:
    FLD ST(2)
physicalRuntime_0049e165:
    FMUL st(0), ST(0)
physicalRuntime_0049e167:
    FADDP ST(2), ST(0)
physicalRuntime_0049e169:
    FLD ST(0)
physicalRuntime_0049e16b:
    FMUL st(0), ST(0)
physicalRuntime_0049e16d:
    FADDP ST(2), ST(0)
physicalRuntime_0049e16f:
    FXCH ST(1)
physicalRuntime_0049e171:
    FSQRT
physicalRuntime_0049e173:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_0049e177:
    FCOMP dword ptr [ESP + 0x24]
physicalRuntime_0049e17b:
    FNSTSW AX
physicalRuntime_0049e17d:
    SAHF
physicalRuntime_0049e17e:
    JZ physicalRuntime_0049ea5d
physicalRuntime_0049e184:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0049e188:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0049e18c:
    FDIV ST(1), ST(0)
physicalRuntime_0049e18e:
    FDIV ST(3), ST(0)
physicalRuntime_0049e190:
    FDIVP ST(2), ST(0)
physicalRuntime_0049e192:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0049e196:
    FXCH ST(5)
physicalRuntime_0049e198:
    FMUL dword ptr [ESP + 0x24]
physicalRuntime_0049e19c:
    FXCH ST(1)
physicalRuntime_0049e19e:
    FMULP ST(3), ST(0)
physicalRuntime_0049e1a0:
    FADDP ST(2), ST(0)
physicalRuntime_0049e1a2:
    FMULP ST(3), ST(0)
physicalRuntime_0049e1a4:
    FADDP ST(2), ST(0)
physicalRuntime_0049e1a6:
    FXCH ST(1)
physicalRuntime_0049e1a8:
    FABS
physicalRuntime_0049e1aa:
    FLD ST(1)
physicalRuntime_0049e1ac:
    FSUB st(0), ST(1)
physicalRuntime_0049e1ae:
    FLD dword ptr [EBX + 0x4dc]
physicalRuntime_0049e1b4:
    FMULP ST(2), ST(0)
physicalRuntime_0049e1b6:
    FADDP ST(1), ST(0)
physicalRuntime_0049e1b8:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0049e1bc:
    FMULP ST(1), ST(0)
physicalRuntime_0049e1be:
    FMUL dword ptr [EBX + 0x4e0]
physicalRuntime_0049e1c4:
    FADD dword ptr [EBX + 0x4e4]
physicalRuntime_0049e1ca:
    FCOM ST(1)
physicalRuntime_0049e1cc:
    FNSTSW AX
physicalRuntime_0049e1ce:
    SAHF
physicalRuntime_0049e1cf:
    FXCH ST(1)
physicalRuntime_0049e1d1:
    JBE physicalRuntime_0049e1d5
physicalRuntime_0049e1d3:
    FST ST(1)
physicalRuntime_0049e1d5:
    FXCH ST(1)
physicalRuntime_0049e1d7:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0049e1db:
    JMP physicalRuntime_0049e1e3
physicalRuntime_0049e1dd:
    FLD dword ptr [physicalRuntimeConstant008faf4c]
physicalRuntime_0049e1e3:
    FADD dword ptr [ESP + 0xc]
physicalRuntime_0049e1e7:
    MOV EDX,dword ptr [ESP + 0x128]
physicalRuntime_0049e1ee:
    MOV EBP,dword ptr [ESP + 0x10c]
physicalRuntime_0049e1f5:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_0049e1f9:
    FMUL st(0), ST(1)
physicalRuntime_0049e1fb:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_0049e1ff:
    FMUL st(0), ST(2)
physicalRuntime_0049e201:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0049e205:
    FMULP ST(3), ST(0)
physicalRuntime_0049e207:
    FXCH ST(1)
physicalRuntime_0049e209:
    FST dword ptr [ESP + 0xcc]
physicalRuntime_0049e210:
    FXCH ST(1)
physicalRuntime_0049e212:
    FST dword ptr [ESP + 0xd0]
physicalRuntime_0049e219:
    FXCH ST(2)
physicalRuntime_0049e21b:
    FST dword ptr [ESP + 0xd4]
physicalRuntime_0049e222:
    FLD dword ptr [EDX]
physicalRuntime_0049e224:
    FMULP ST(2), ST(0)
physicalRuntime_0049e226:
    FLD dword ptr [EDX + 0xc]
physicalRuntime_0049e229:
    FMULP ST(3), ST(0)
physicalRuntime_0049e22b:
    FXCH ST(2)
physicalRuntime_0049e22d:
    FADDP ST(1), ST(0)
physicalRuntime_0049e22f:
    FLD dword ptr [EDX + 0x18]
physicalRuntime_0049e232:
    FMULP ST(2), ST(0)
physicalRuntime_0049e234:
    FADDP ST(1), ST(0)
physicalRuntime_0049e236:
    FST dword ptr [ESP + 0xb4]
physicalRuntime_0049e23d:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_0049e240:
    FMUL dword ptr [ESP + 0xcc]
physicalRuntime_0049e247:
    FLD dword ptr [EDX + 0x10]
physicalRuntime_0049e24a:
    FMUL dword ptr [ESP + 0xd0]
physicalRuntime_0049e251:
    FADDP ST(1), ST(0)
physicalRuntime_0049e253:
    FLD dword ptr [EDX + 0x1c]
physicalRuntime_0049e256:
    FMUL dword ptr [ESP + 0xd4]
physicalRuntime_0049e25d:
    FADDP ST(1), ST(0)
physicalRuntime_0049e25f:
    FST dword ptr [ESP + 0xb8]
physicalRuntime_0049e266:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_0049e269:
    FMUL dword ptr [ESP + 0xcc]
physicalRuntime_0049e270:
    FLD dword ptr [EDX + 0x14]
physicalRuntime_0049e273:
    FMUL dword ptr [ESP + 0xd0]
physicalRuntime_0049e27a:
    FADDP ST(1), ST(0)
physicalRuntime_0049e27c:
    FLD dword ptr [EDX + 0x20]
physicalRuntime_0049e27f:
    FMUL dword ptr [ESP + 0xd4]
physicalRuntime_0049e286:
    FADDP ST(1), ST(0)
physicalRuntime_0049e288:
    FST dword ptr [ESP + 0xbc]
physicalRuntime_0049e28f:
    FLD dword ptr [physicalRuntimeConstant008faf50]
physicalRuntime_0049e295:
    FMUL ST(3), ST(0)
physicalRuntime_0049e297:
    FMUL ST(2), ST(0)
physicalRuntime_0049e299:
    FMULP ST(1), ST(0)
physicalRuntime_0049e29b:
    FST dword ptr [ESP + 0x24]
physicalRuntime_0049e29f:
    FLD dword ptr [EBP]
physicalRuntime_0049e2a2:
    FMUL st(0), ST(3)
physicalRuntime_0049e2a4:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_0049e2a7:
    FMUL st(0), ST(3)
physicalRuntime_0049e2a9:
    FADDP ST(1), ST(0)
physicalRuntime_0049e2ab:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_0049e2ae:
    FMULP ST(2), ST(0)
physicalRuntime_0049e2b0:
    FADDP ST(1), ST(0)
physicalRuntime_0049e2b2:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_0049e2b6:
    FLD dword ptr [ESP + 0xd8]
physicalRuntime_0049e2bd:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_0049e2c1:
    FMUL st(0), ST(0)
physicalRuntime_0049e2c3:
    FLD dword ptr [ESP + 0xdc]
physicalRuntime_0049e2ca:
    FLD ST(0)
physicalRuntime_0049e2cc:
    FMUL st(0), ST(0)
physicalRuntime_0049e2ce:
    FADDP ST(2), ST(0)
physicalRuntime_0049e2d0:
    FLD dword ptr [ESP + 0xe0]
physicalRuntime_0049e2d7:
    FLD ST(0)
physicalRuntime_0049e2d9:
    FMUL st(0), ST(0)
physicalRuntime_0049e2db:
    FADDP ST(3), ST(0)
physicalRuntime_0049e2dd:
    FXCH ST(2)
physicalRuntime_0049e2df:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a774]
    FCOM dword ptr [EDX]
    POP EDX
physicalRuntime_0049e2e5:
    FNSTSW AX
physicalRuntime_0049e2e7:
    SAHF
physicalRuntime_0049e2e8:
    JA physicalRuntime_0049e394
physicalRuntime_0049e2ee:
    FSTP ST(2)
physicalRuntime_0049e2f0:
    FSTP ST(0)
physicalRuntime_0049e2f2:
    FSTP ST(0)
physicalRuntime_0049e2f4:
    MOV EAX,dword ptr [ESP + 0x128]
physicalRuntime_0049e2fb:
    MOV EDX,dword ptr [ESP + 0xf8]
physicalRuntime_0049e302:
    FLD dword ptr [EAX]
physicalRuntime_0049e304:
    FMUL dword ptr [ESP + 0xd8]
physicalRuntime_0049e30b:
    FLD dword ptr [EAX + 0xc]
physicalRuntime_0049e30e:
    FMUL dword ptr [ESP + 0xdc]
physicalRuntime_0049e315:
    FADDP ST(1), ST(0)
physicalRuntime_0049e317:
    FLD dword ptr [EAX + 0x18]
physicalRuntime_0049e31a:
    FMUL dword ptr [ESP + 0xe0]
physicalRuntime_0049e321:
    FADDP ST(1), ST(0)
physicalRuntime_0049e323:
    FST dword ptr [ESP + 0xa8]
physicalRuntime_0049e32a:
    FADDP ST(2), ST(0)
physicalRuntime_0049e32c:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0049e32f:
    FMUL dword ptr [ESP + 0xd8]
physicalRuntime_0049e336:
    FLD dword ptr [EAX + 0x10]
physicalRuntime_0049e339:
    FMUL dword ptr [ESP + 0xdc]
physicalRuntime_0049e340:
    FADDP ST(1), ST(0)
physicalRuntime_0049e342:
    FLD dword ptr [EAX + 0x1c]
physicalRuntime_0049e345:
    FMUL dword ptr [ESP + 0xe0]
physicalRuntime_0049e34c:
    FADDP ST(1), ST(0)
physicalRuntime_0049e34e:
    FST dword ptr [ESP + 0xac]
physicalRuntime_0049e355:
    FADDP ST(1), ST(0)
physicalRuntime_0049e357:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0049e35a:
    FMUL dword ptr [ESP + 0xd8]
physicalRuntime_0049e361:
    FLD dword ptr [EAX + 0x14]
physicalRuntime_0049e364:
    FMUL dword ptr [ESP + 0xdc]
physicalRuntime_0049e36b:
    FADDP ST(1), ST(0)
physicalRuntime_0049e36d:
    FLD dword ptr [EAX + 0x20]
physicalRuntime_0049e370:
    FMUL dword ptr [ESP + 0xe0]
physicalRuntime_0049e377:
    FADDP ST(1), ST(0)
physicalRuntime_0049e379:
    FST dword ptr [ESP + 0xb0]
physicalRuntime_0049e380:
    FADD dword ptr [ESP + 0x24]
physicalRuntime_0049e384:
    FXCH ST(2)
physicalRuntime_0049e386:
    FST dword ptr [EDX]
physicalRuntime_0049e388:
    FXCH ST(1)
physicalRuntime_0049e38a:
    FST dword ptr [EDX + 0x4]
physicalRuntime_0049e38d:
    FXCH ST(2)
physicalRuntime_0049e38f:
    FST dword ptr [EDX + 0x8]
physicalRuntime_0049e392:
    JMP physicalRuntime_0049e3e0
physicalRuntime_0049e394:
    FSQRT
physicalRuntime_0049e396:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049e39c:
    FCOM ST(1)
physicalRuntime_0049e39e:
    FNSTSW AX
physicalRuntime_0049e3a0:
    SAHF
physicalRuntime_0049e3a1:
    JZ physicalRuntime_0049ea72
physicalRuntime_0049e3a7:
    FSTP ST(0)
physicalRuntime_0049e3a9:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0049e3ad:
    FDIV st(0), ST(1)
physicalRuntime_0049e3af:
    FXCH ST(1)
physicalRuntime_0049e3b1:
    FDIV ST(2), ST(0)
physicalRuntime_0049e3b3:
    FDIVP ST(3), ST(0)
physicalRuntime_0049e3b5:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0049e3b9:
    MOV EAX,dword ptr [ESP + 0xf8]
physicalRuntime_0049e3c0:
    FMUL dword ptr [ESP + 0x14]
physicalRuntime_0049e3c4:
    FMUL ST(1), ST(0)
physicalRuntime_0049e3c6:
    FMUL ST(2), ST(0)
physicalRuntime_0049e3c8:
    FMULP ST(3), ST(0)
physicalRuntime_0049e3ca:
    FSUBP ST(4), ST(0)
physicalRuntime_0049e3cc:
    FSUBP ST(2), ST(0)
physicalRuntime_0049e3ce:
    FSUBR dword ptr [ESP + 0x24]
physicalRuntime_0049e3d2:
    FXCH ST(2)
physicalRuntime_0049e3d4:
    FST dword ptr [EAX]
physicalRuntime_0049e3d6:
    FXCH ST(1)
physicalRuntime_0049e3d8:
    FST dword ptr [EAX + 0x4]
physicalRuntime_0049e3db:
    FXCH ST(2)
physicalRuntime_0049e3dd:
    FST dword ptr [EAX + 0x8]
physicalRuntime_0049e3e0:
    FLD dword ptr [ESP + 0xd8]
physicalRuntime_0049e3e7:
    FMUL st(0), ST(0)
physicalRuntime_0049e3e9:
    MOV EAX,dword ptr [ESI + EDI*0x8 + 0xe4]
physicalRuntime_0049e3f0:
    FLD dword ptr [ESP + 0xdc]
physicalRuntime_0049e3f7:
    FMUL st(0), ST(0)
physicalRuntime_0049e3f9:
    FADDP ST(1), ST(0)
physicalRuntime_0049e3fb:
    FLD dword ptr [ESP + 0xe0]
physicalRuntime_0049e402:
    FMUL st(0), ST(0)
physicalRuntime_0049e404:
    FADDP ST(1), ST(0)
physicalRuntime_0049e406:
    TEST EAX,EAX
physicalRuntime_0049e408:
    JL physicalRuntime_0049ea8b
physicalRuntime_0049e40e:
    LEA EBP,[EAX + EAX*0x4]
physicalRuntime_0049e411:
    ADD EBP,EBP
physicalRuntime_0049e413:
    ADD EBP,EBP
physicalRuntime_0049e415:
    LEA EDX,[EBP + EBP*0x1]
physicalRuntime_0049e419:
    ADD EDX,EDX
physicalRuntime_0049e41b:
    ADD EDX,EDX
physicalRuntime_0049e41d:
    ADD EDX,EDX
physicalRuntime_0049e41f:
    SUB EDX,EBP
physicalRuntime_0049e421:
    MOV EBP,dword ptr [EBX + 0x4bc]
physicalRuntime_0049e427:
    MOV dword ptr [ESP + 0x2c],EDX
physicalRuntime_0049e42b:
    FXCH ST(2)
physicalRuntime_0049e42d:
    FMUL dword ptr [ESP + 0xc0]
physicalRuntime_0049e434:
    FXCH ST(3)
physicalRuntime_0049e436:
    FMUL dword ptr [ESP + 0xc4]
physicalRuntime_0049e43d:
    FADDP ST(3), ST(0)
physicalRuntime_0049e43f:
    FMUL dword ptr [ESP + 0xc8]
physicalRuntime_0049e446:
    FADDP ST(2), ST(0)
physicalRuntime_0049e448:
    FLD ST(0)
physicalRuntime_0049e44a:
    FXCH ST(2)
physicalRuntime_0049e44c:
    FDIV dword ptr [ESP + 0x100]
physicalRuntime_0049e453:
    FXCH ST(2)
physicalRuntime_0049e455:
    FABS
physicalRuntime_0049e457:
    FXCH ST(2)
physicalRuntime_0049e459:
    FADD dword ptr [EDX + EBP*0x1 + 0xd0]
physicalRuntime_0049e460:
    FSTP dword ptr [EDX + EBP*0x1 + 0xd0]
physicalRuntime_0049e467:
    FLD dword ptr [EBX + 0x5a8]
physicalRuntime_0049e46d:
    FABS
physicalRuntime_0049e46f:
    FCOMP ST(2)
physicalRuntime_0049e471:
    FXCH ST(1)
physicalRuntime_0049e473:
    FSTP ST(0)
physicalRuntime_0049e475:
    FNSTSW AX
physicalRuntime_0049e477:
    SAHF
physicalRuntime_0049e478:
    JNC physicalRuntime_0049e480
physicalRuntime_0049e47a:
    FST dword ptr [EBX + 0x5a8]
physicalRuntime_0049e480:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0049e484:
    MOV ECX,dword ptr [ESP + 0x130]
physicalRuntime_0049e48b:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_0049e490:
    FLD dword ptr [EAX + 0x24]
physicalRuntime_0049e493:
    MOV EAX,dword ptr [ESP + 0x2c]
physicalRuntime_0049e497:
    FADD dword ptr [EBX + 0x344]
physicalRuntime_0049e49d:
    FSTP dword ptr [EBX + 0x344]
physicalRuntime_0049e4a3:
    INC dword ptr [EBX + 0x348]
physicalRuntime_0049e4a9:
    FLD dword ptr [ESP + 0xd8]
physicalRuntime_0049e4b0:
    FMUL st(0), ST(0)
physicalRuntime_0049e4b2:
    FLD dword ptr [ESP + 0xdc]
physicalRuntime_0049e4b9:
    FMUL st(0), ST(0)
physicalRuntime_0049e4bb:
    FADDP ST(1), ST(0)
physicalRuntime_0049e4bd:
    FLD dword ptr [ESP + 0xe0]
physicalRuntime_0049e4c4:
    FMUL st(0), ST(0)
physicalRuntime_0049e4c6:
    FADDP ST(1), ST(0)
physicalRuntime_0049e4c8:
    FSQRT
physicalRuntime_0049e4ca:
    FSTP dword ptr [EAX + EBP*0x1]
physicalRuntime_0049e4cd:
    CALL physicalRuntimeDependency004cd54c
physicalRuntime_0049e4d2:
    MOVZX EAX,AL
physicalRuntime_0049e4d5:
    TEST EAX,EAX
physicalRuntime_0049e4d7:
    JNZ physicalRuntime_0049e6c4
physicalRuntime_0049e4dd:
    MOV ECX,dword ptr [ESP + 0x130]
physicalRuntime_0049e4e4:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_0049e4e9:
    FLD dword ptr [EAX + 0x2c]
physicalRuntime_0049e4ec:
    FCOMP dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049e4f2:
    FNSTSW AX
physicalRuntime_0049e4f4:
    SAHF
physicalRuntime_0049e4f5:
    JC physicalRuntime_0049e55b
physicalRuntime_0049e4f7:
    MOV EAX,dword ptr [EBX]
physicalRuntime_0049e4f9:
    MOV ECX,EBX
physicalRuntime_0049e4fb:
    PUSH 0x10000001
physicalRuntime_0049e500:
    CALL dword ptr [EAX + 0x78]
physicalRuntime_0049e503:
    MOVZX EAX,AL
physicalRuntime_0049e506:
    TEST EAX,EAX
physicalRuntime_0049e508:
    JZ physicalRuntime_0049e55b
physicalRuntime_0049e50a:
    MOV ECX,dword ptr [ESP + 0x130]
physicalRuntime_0049e511:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_0049e516:
    MOV EDX,EAX
physicalRuntime_0049e518:
    FLD dword ptr [EBX + 0x93c]
physicalRuntime_0049e51e:
    FCOMP dword ptr [EDX + 0x2c]
physicalRuntime_0049e521:
    FNSTSW AX
physicalRuntime_0049e523:
    SAHF
physicalRuntime_0049e524:
    JBE physicalRuntime_0049e52e
physicalRuntime_0049e526:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049e52c:
    JMP physicalRuntime_0049e54e
physicalRuntime_0049e52e:
    MOV ECX,dword ptr [ESP + 0x130]
physicalRuntime_0049e535:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_0049e53a:
    MOV EDX,EAX
physicalRuntime_0049e53c:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049e542:
    FCOM dword ptr [EDX + 0x2c]
physicalRuntime_0049e545:
    FNSTSW AX
physicalRuntime_0049e547:
    SAHF
physicalRuntime_0049e548:
    JZ physicalRuntime_0049e54e
physicalRuntime_0049e54a:
    FSTP ST(0)
physicalRuntime_0049e54c:
    JMP physicalRuntime_0049e55b
physicalRuntime_0049e54e:
    MOV byte ptr [EBX + 0x390],0x1
physicalRuntime_0049e555:
    FSTP dword ptr [EBX + 0x93c]
physicalRuntime_0049e55b:
    MOV EAX,dword ptr [EBX]
physicalRuntime_0049e55d:
    MOV ECX,EBX
physicalRuntime_0049e55f:
    CALL dword ptr [EAX + 0x74]
physicalRuntime_0049e562:
    TEST EAX,EAX
physicalRuntime_0049e564:
    JZ physicalRuntime_0049e6c4
physicalRuntime_0049e56a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931368]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
physicalRuntime_0049e571:
    TEST AL,0x1
physicalRuntime_0049e573:
    JNZ physicalRuntime_0049e5d5
physicalRuntime_0049e575:
    OR EAX,0xffffff01
physicalRuntime_0049e57a:
    MOV EDX,0xffffffff
physicalRuntime_0049e57f:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931368]
    MOV [EDX],AL
    POP EDX
physicalRuntime_0049e584:
    XOR EAX,EAX
physicalRuntime_0049e586:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931320]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e58b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931324]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e590:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931328]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e595:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931338]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e59a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093133c]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e59f:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931340]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e5a4:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931344]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e5a9:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931348]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e5ae:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093134c]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e5b3:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931350]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e5b8:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931354]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0049e5be:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931358]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0049e5c4:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal0093135c]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0049e5ca:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931360]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e5cf:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931364]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0049e5d5:
    MOV EBP,dword ptr [ESP + 0x104]
physicalRuntime_0049e5dc:
    MOV EAX,dword ptr [EBP]
physicalRuntime_0049e5df:
    MOV ECX,EBX
physicalRuntime_0049e5e1:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931320]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e5e6:
    MOV EDX,dword ptr [EBP + 0x4]
physicalRuntime_0049e5e9:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931324]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0049e5ef:
    MOV EAX,dword ptr [EBP + 0x8]
physicalRuntime_0049e5f2:
    MOV EDX,dword ptr [ESP + 0x10c]
physicalRuntime_0049e5f9:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931328]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e5fe:
    MOV EAX,dword ptr [EDX]
physicalRuntime_0049e600:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093132c]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e605:
    MOV EAX,dword ptr [EDX + 0x4]
physicalRuntime_0049e608:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931330]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e60d:
    MOV EAX,dword ptr [EDX + 0x8]
physicalRuntime_0049e610:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931334]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e615:
    MOV EAX,dword ptr [ESP + 0xd8]
physicalRuntime_0049e61c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931338]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e621:
    MOV EAX,dword ptr [ESP + 0xdc]
physicalRuntime_0049e628:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093133c]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e62d:
    MOV EAX,dword ptr [ESP + 0xe0]
physicalRuntime_0049e634:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931340]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e639:
    MOV EAX,dword ptr [ESP + 0x134]
physicalRuntime_0049e640:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931354]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e645:
    MOV EAX,dword ptr [ESP + 0x130]
physicalRuntime_0049e64c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931358]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e651:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_0049e655:
    MOV EAX,dword ptr [EAX]
physicalRuntime_0049e657:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093135c]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e65c:
    MOV EAX,dword ptr [ESP + 0x100]
physicalRuntime_0049e663:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931360]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e668:
    MOV EAX,dword ptr [ESI + EDI*0x8 + 0xe4]
physicalRuntime_0049e66f:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931364]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0049e674:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_0049e678:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931348]
    FSTP dword ptr [EDX]
    POP EDX
physicalRuntime_0049e67e:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_0049e682:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093134c]
    FSTP dword ptr [EDX]
    POP EDX
physicalRuntime_0049e688:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_0049e68c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931350]
    FSTP dword ptr [EDX]
    POP EDX
physicalRuntime_0049e692:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0049e696:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931344]
    FSTP dword ptr [EDX]
    POP EDX
physicalRuntime_0049e69c:
    MOV EAX,dword ptr [EBX]
physicalRuntime_0049e69e:
    CALL dword ptr [EAX + 0x74]
physicalRuntime_0049e6a1:
    PUSH -0x1
physicalRuntime_0049e6a3:
    MOV ECX,EAX
physicalRuntime_0049e6a5:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931320]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0049e6aa:
    CALL Native00463310
physicalRuntime_0049e6af:
    JMP physicalRuntime_0049e6c4
physicalRuntime_0049e6b1:
    MOV EAX,dword ptr [ESP + 0xf8]
physicalRuntime_0049e6b8:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0049e6bc:
    FST dword ptr [EAX]
physicalRuntime_0049e6be:
    FST dword ptr [EAX + 0x4]
physicalRuntime_0049e6c1:
    FSTP dword ptr [EAX + 0x8]
physicalRuntime_0049e6c4:
    CMP dword ptr [ESI + EDI*0x8 + 0xe4],0x0
physicalRuntime_0049e6cc:
    JL physicalRuntime_0049e854
physicalRuntime_0049e6d2:
    CALL physicalRuntimeDependency004cd54c
physicalRuntime_0049e6d7:
    MOVZX EAX,AL
physicalRuntime_0049e6da:
    TEST EAX,EAX
physicalRuntime_0049e6dc:
    JNZ physicalRuntime_0049e854
physicalRuntime_0049e6e2:
    MOV ECX,dword ptr [ESP + 0x130]
physicalRuntime_0049e6e9:
    MOV EDX,dword ptr [ESP + 0x134]
physicalRuntime_0049e6f0:
    CALL physicalRuntimeDependency006b7cd8
physicalRuntime_0049e6f5:
    XOR EBP,EBP
physicalRuntime_0049e6f7:
    MOV EDX,dword ptr [EAX + 0x10]
physicalRuntime_0049e6fa:
    TEST EDX,EDX
physicalRuntime_0049e6fc:
    JLE physicalRuntime_0049e854
physicalRuntime_0049e702:
    MOV dword ptr [ESP + 0x4],ESI
physicalRuntime_0049e706:
    MOV dword ptr [ESP],EDI
physicalRuntime_0049e709:
    MOV dword ptr [ESP + 0x8],EBX
physicalRuntime_0049e70d:
    MOV EBX,EAX
physicalRuntime_0049e70f:
    MOV ECX,dword ptr [EBX + 0x14]
physicalRuntime_0049e712:
    MOV ESI,dword ptr [ECX + EBP*0x4]
physicalRuntime_0049e715:
    CMP dword ptr [ESI + 0x10],0x0
physicalRuntime_0049e719:
    JNZ physicalRuntime_0049e84b
physicalRuntime_0049e71f:
    MOV ESI,dword ptr [ESP]
physicalRuntime_0049e722:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_0049e726:
    MOV EDX,dword ptr [EDI + ESI*0x8 + 0xe4]
physicalRuntime_0049e72d:
    LEA EDX,[EDX + EDX*0x4]
physicalRuntime_0049e730:
    ADD EDX,EDX
physicalRuntime_0049e732:
    ADD EDX,EDX
physicalRuntime_0049e734:
    LEA EDI,[EDX + EDX*0x1]
physicalRuntime_0049e737:
    ADD EDI,EDI
physicalRuntime_0049e739:
    ADD EDI,EDI
physicalRuntime_0049e73b:
    ADD EDI,EDI
physicalRuntime_0049e73d:
    SUB EDI,EDX
physicalRuntime_0049e73f:
    MOV ECX,dword ptr [ESP + 0x8]
physicalRuntime_0049e743:
    MOV ESI,dword ptr [ECX + 0x4bc]
physicalRuntime_0049e749:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0049e74b:
    LEA EAX,[ESP + 0x54]
physicalRuntime_0049e74f:
    PUSH EAX
physicalRuntime_0049e750:
    CALL dword ptr [EDX]
physicalRuntime_0049e752:
    MOV EDX,dword ptr [ESP + 0x6c]
physicalRuntime_0049e756:
    MOV ECX,dword ptr [ESP + 0x70]
physicalRuntime_0049e75a:
    MOV EAX,dword ptr [ESP + 0x74]
physicalRuntime_0049e75e:
    MOV dword ptr [ESP + 0x90],EDX
physicalRuntime_0049e765:
    MOV EDX,dword ptr [ESP + 0x108]
physicalRuntime_0049e76c:
    MOV dword ptr [ESP + 0x94],ECX
physicalRuntime_0049e773:
    MOV dword ptr [ESP + 0x98],EAX
physicalRuntime_0049e77a:
    MOV EDX,dword ptr [EDX]
physicalRuntime_0049e77c:
    MOV dword ptr [ESP + 0x84],EDX
physicalRuntime_0049e783:
    MOV EDX,dword ptr [ESP + 0x108]
physicalRuntime_0049e78a:
    MOV EDX,dword ptr [EDX + 0x4]
physicalRuntime_0049e78d:
    MOV dword ptr [ESP + 0x88],EDX
physicalRuntime_0049e794:
    MOV EDX,dword ptr [ESP + 0x108]
physicalRuntime_0049e79b:
    MOV EDX,dword ptr [EDX + 0x8]
physicalRuntime_0049e79e:
    MOV dword ptr [ESP + 0x8c],EDX
physicalRuntime_0049e7a5:
    MOV ESI,dword ptr [EDI + ESI*0x1 + 0x124]
physicalRuntime_0049e7ac:
    TEST ESI,ESI
physicalRuntime_0049e7ae:
    JZ physicalRuntime_0049e848
physicalRuntime_0049e7b4:
    MOV EDX,dword ptr [ESP + 0x10c]
physicalRuntime_0049e7bb:
    FLD dword ptr [EDX]
physicalRuntime_0049e7bd:
    FCHS
physicalRuntime_0049e7bf:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_0049e7c2:
    FCHS
physicalRuntime_0049e7c4:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_0049e7c7:
    FCHS
physicalRuntime_0049e7c9:
    FXCH ST(2)
physicalRuntime_0049e7cb:
    FSTP dword ptr [ESP + 0x9c]
physicalRuntime_0049e7d2:
    FSTP dword ptr [ESP + 0xa0]
physicalRuntime_0049e7d9:
    FSTP dword ptr [ESP + 0xa4]
physicalRuntime_0049e7e0:
    MOV EDI,dword ptr [EBX + 0x14]
physicalRuntime_0049e7e3:
    MOV ECX,dword ptr [EDI + EBP*0x4]
physicalRuntime_0049e7e6:
    ADD ECX,0x14
physicalRuntime_0049e7e9:
    PUSH 0x0
physicalRuntime_0049e7eb:
    PUSH 0x20646974
physicalRuntime_0049e7f0:
    CALL Native006e5bc8
physicalRuntime_0049e7f5:
    MOV EDX,dword ptr [ESI]
physicalRuntime_0049e7f7:
    ADD ESP,-0x1c
physicalRuntime_0049e7fa:
    LEA EDI,[ESP + 0xb8]
physicalRuntime_0049e801:
    MOV dword ptr [ESP],EDI
physicalRuntime_0049e804:
    LEA EDI,[ESP + 0xa0]
physicalRuntime_0049e80b:
    MOV ECX,ESI
physicalRuntime_0049e80d:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_0049e811:
    LEA EDI,[ESP + 0xac]
physicalRuntime_0049e818:
    MOV dword ptr [ESP + 0x8],EDI
physicalRuntime_0049e81c:
    LEA EDI,[ESP + 0xdc]
physicalRuntime_0049e823:
    MOV dword ptr [ESP + 0xc],EDI
physicalRuntime_0049e827:
    MOV EDI,dword ptr [ESP + 0x24]
physicalRuntime_0049e82b:
    LEA EDI,[EDI + 0x158]
physicalRuntime_0049e831:
    MOV dword ptr [ESP + 0x10],EDI
physicalRuntime_0049e835:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_0049e839:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_0049e83d:
    MOV dword ptr [ESP + 0x18],EAX
physicalRuntime_0049e841:
    CALL dword ptr [EDX]
physicalRuntime_0049e843:
    MOV EDX,dword ptr [EBX + 0x10]
physicalRuntime_0049e846:
    JMP physicalRuntime_0049e84b
physicalRuntime_0049e848:
    MOV EDX,dword ptr [EBX + 0x10]
physicalRuntime_0049e84b:
    INC EBP
physicalRuntime_0049e84c:
    CMP EBP,EDX
physicalRuntime_0049e84e:
    JL physicalRuntime_0049e70f
physicalRuntime_0049e854:
    MOV EAX,dword ptr [ESP + 0xf8]
physicalRuntime_0049e85b:
    ADD ESP,0xe4
physicalRuntime_0049e861:
    POP EBX
physicalRuntime_0049e862:
    POP EBP
physicalRuntime_0049e863:
    POP ESI
physicalRuntime_0049e864:
    POP EDI
physicalRuntime_0049e865:
    RET 0x40
physicalRuntime_0049e868:
    FSTP ST(3)
physicalRuntime_0049e86a:
    FSTP ST(1)
physicalRuntime_0049e86c:
    FSTP ST(0)
physicalRuntime_0049e86e:
    FSTP ST(0)
physicalRuntime_0049e870:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049e876:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049e87c:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049e882:
    FXCH ST(1)
physicalRuntime_0049e884:
    JMP physicalRuntime_0049de18
physicalRuntime_0049e889:
    FLD dword ptr [EBX + 0x94]
physicalRuntime_0049e88f:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0049e893:
    FCHS
physicalRuntime_0049e895:
    FCOMP ST(1)
physicalRuntime_0049e897:
    FNSTSW AX
physicalRuntime_0049e899:
    SAHF
physicalRuntime_0049e89a:
    JA physicalRuntime_0049e8a3
physicalRuntime_0049e89c:
    FSTP ST(0)
physicalRuntime_0049e89e:
    JMP physicalRuntime_0049e969
physicalRuntime_0049e8a3:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0049e8a7:
    FADD st(0), ST(1)
physicalRuntime_0049e8a9:
    FCHS
physicalRuntime_0049e8ab:
    FLD dword ptr [EBX + 0x98]
physicalRuntime_0049e8b1:
    FSUBRP ST(2), ST(0)
physicalRuntime_0049e8b3:
    FDIVRP ST(1), ST(0)
physicalRuntime_0049e8b5:
    FST dword ptr [ESP + 0xc]
physicalRuntime_0049e8b9:
    MOV EDX,dword ptr [EBX + 0x3dc]
physicalRuntime_0049e8bf:
    MOV EBP,dword ptr [ESP + 0x2c]
physicalRuntime_0049e8c3:
    FCOMP dword ptr [EDX + EBP*0x4]
physicalRuntime_0049e8c6:
    FNSTSW AX
physicalRuntime_0049e8c8:
    SAHF
physicalRuntime_0049e8c9:
    JBE physicalRuntime_0049e969
physicalRuntime_0049e8cf:
    MOV EBP,dword ptr [ESP + 0x104]
physicalRuntime_0049e8d6:
    MOV EAX,dword ptr [ESP + 0x108]
physicalRuntime_0049e8dd:
    MOV EDX,dword ptr [ESP + 0x108]
physicalRuntime_0049e8e4:
    FLD dword ptr [EBP]
physicalRuntime_0049e8e7:
    LEA ECX,[EBX + 0x3ac]
physicalRuntime_0049e8ed:
    FADD dword ptr [EAX]
physicalRuntime_0049e8ef:
    MOV EAX,dword ptr [ESP + 0x108]
physicalRuntime_0049e8f6:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_0049e8f9:
    FADD dword ptr [EDX + 0x4]
physicalRuntime_0049e8fc:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_0049e8ff:
    FADD dword ptr [EAX + 0x8]
physicalRuntime_0049e902:
    FXCH ST(2)
physicalRuntime_0049e904:
    FDIV dword ptr [physicalRuntimeConstant008faf44]
physicalRuntime_0049e90a:
    FXCH ST(1)
physicalRuntime_0049e90c:
    FDIV dword ptr [physicalRuntimeConstant008faf44]
physicalRuntime_0049e912:
    FXCH ST(2)
physicalRuntime_0049e914:
    FDIV dword ptr [physicalRuntimeConstant008faf44]
physicalRuntime_0049e91a:
    FXCH ST(1)
physicalRuntime_0049e91c:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_0049e920:
    FXCH ST(1)
physicalRuntime_0049e922:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_0049e926:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_0049e92a:
    ADD ESP,-0x14
physicalRuntime_0049e92d:
    MOV EAX,dword ptr [ESP + 0x40]
physicalRuntime_0049e931:
    MOV dword ptr [ESP],EAX
physicalRuntime_0049e934:
    LEA EAX,[ESP + 0x5c]
physicalRuntime_0049e938:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0049e93c:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0049e940:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_0049e944:
    LEA EAX,[EBX + 0x168]
physicalRuntime_0049e94a:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_0049e94e:
    MOV byte ptr [ESP + 0x10],0x0
physicalRuntime_0049e953:
    CALL Native00691640
physicalRuntime_0049e958:
    MOV EAX,dword ptr [EBX + 0x3dc]
physicalRuntime_0049e95e:
    MOV EDX,dword ptr [ESP + 0x2c]
physicalRuntime_0049e962:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_0049e966:
    FSTP dword ptr [EAX + EDX*0x4]
physicalRuntime_0049e969:
    FLD dword ptr [ESP + 0xd8]
physicalRuntime_0049e970:
    FMUL st(0), ST(0)
physicalRuntime_0049e972:
    FLD dword ptr [ESP + 0xdc]
physicalRuntime_0049e979:
    FMUL st(0), ST(0)
physicalRuntime_0049e97b:
    FADDP ST(1), ST(0)
physicalRuntime_0049e97d:
    FLD dword ptr [ESP + 0xe0]
physicalRuntime_0049e984:
    FMUL st(0), ST(0)
physicalRuntime_0049e986:
    FADDP ST(1), ST(0)
physicalRuntime_0049e988:
    FSQRT
physicalRuntime_0049e98a:
    FLD dword ptr [EBX + 0x9c]
physicalRuntime_0049e990:
    FCOM ST(1)
physicalRuntime_0049e992:
    FNSTSW AX
physicalRuntime_0049e994:
    SAHF
physicalRuntime_0049e995:
    JC physicalRuntime_0049e9a7
physicalRuntime_0049e997:
    FSTP ST(0)
physicalRuntime_0049e999:
    FSTP ST(0)
physicalRuntime_0049e99b:
    MOV EDX,dword ptr [ESI + EDI*0x8 + 0xe4]
physicalRuntime_0049e9a2:
    JMP physicalRuntime_0049dff1
physicalRuntime_0049e9a7:
    MOV EBP,dword ptr [ESP + 0x2c]
physicalRuntime_0049e9ab:
    LEA EDX,[EBP + EBP*0x1]
physicalRuntime_0049e9af:
    ADD EDX,EDX
physicalRuntime_0049e9b1:
    MOV EBP,dword ptr [EBX + 0x3cc]
physicalRuntime_0049e9b7:
    FSUB ST(1), ST(0)
physicalRuntime_0049e9b9:
    FLD dword ptr [EBX + 0xa0]
physicalRuntime_0049e9bf:
    FSUBRP ST(1), ST(0)
physicalRuntime_0049e9c1:
    FDIVP ST(1), ST(0)
physicalRuntime_0049e9c3:
    FLD dword ptr [EBP + EDX*0x8 + 0x1c]
physicalRuntime_0049e9c7:
    FCOM ST(1)
physicalRuntime_0049e9c9:
    FNSTSW AX
physicalRuntime_0049e9cb:
    SAHF
physicalRuntime_0049e9cc:
    JC physicalRuntime_0049e9d0
physicalRuntime_0049e9ce:
    FST ST(1)
physicalRuntime_0049e9d0:
    FSTP ST(0)
physicalRuntime_0049e9d2:
    MOV EAX,dword ptr [ESP + 0x108]
physicalRuntime_0049e9d9:
    FSTP dword ptr [EBP + EDX*0x8 + 0x1c]
physicalRuntime_0049e9dd:
    MOV EBP,dword ptr [ESP + 0x104]
physicalRuntime_0049e9e4:
    FLD dword ptr [EBP]
physicalRuntime_0049e9e7:
    FADD dword ptr [EAX]
physicalRuntime_0049e9e9:
    FLD dword ptr [EBP + 0x4]
physicalRuntime_0049e9ec:
    MOV EAX,dword ptr [ESP + 0x108]
physicalRuntime_0049e9f3:
    FADD dword ptr [EAX + 0x4]
physicalRuntime_0049e9f6:
    MOV EAX,dword ptr [ESP + 0x108]
physicalRuntime_0049e9fd:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_0049ea00:
    FADD dword ptr [EAX + 0x8]
physicalRuntime_0049ea03:
    FXCH ST(2)
physicalRuntime_0049ea05:
    FDIV dword ptr [physicalRuntimeConstant008faf44]
physicalRuntime_0049ea0b:
    MOV EAX,dword ptr [EBX + 0x3cc]
physicalRuntime_0049ea11:
    FXCH ST(1)
physicalRuntime_0049ea13:
    FDIV dword ptr [physicalRuntimeConstant008faf44]
physicalRuntime_0049ea19:
    FXCH ST(2)
physicalRuntime_0049ea1b:
    FDIV dword ptr [physicalRuntimeConstant008faf44]
physicalRuntime_0049ea21:
    FXCH ST(1)
physicalRuntime_0049ea23:
    FSTP dword ptr [EAX + EDX*0x8]
physicalRuntime_0049ea26:
    FXCH ST(1)
physicalRuntime_0049ea28:
    FSTP dword ptr [EAX + EDX*0x8 + 0x4]
physicalRuntime_0049ea2c:
    FSTP dword ptr [EAX + EDX*0x8 + 0x8]
physicalRuntime_0049ea30:
    MOV EDX,dword ptr [ESI + EDI*0x8 + 0xe4]
physicalRuntime_0049ea37:
    JMP physicalRuntime_0049dff1
physicalRuntime_0049ea3c:
    FSTP ST(0)
physicalRuntime_0049ea3e:
    FSTP ST(1)
physicalRuntime_0049ea40:
    FSTP ST(1)
physicalRuntime_0049ea42:
    FSTP ST(0)
physicalRuntime_0049ea44:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049ea4a:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049ea50:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049ea56:
    FXCH ST(2)
physicalRuntime_0049ea58:
    JMP physicalRuntime_0049e11b
physicalRuntime_0049ea5d:
    FSTP ST(0)
physicalRuntime_0049ea5f:
    FSTP ST(0)
physicalRuntime_0049ea61:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049ea67:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049ea6d:
    JMP physicalRuntime_0049e196
physicalRuntime_0049ea72:
    FSTP ST(3)
physicalRuntime_0049ea74:
    FSTP ST(1)
physicalRuntime_0049ea76:
    FSTP ST(0)
physicalRuntime_0049ea78:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049ea7e:
    FLD dword ptr [physicalRuntimeConstant008faf40]
physicalRuntime_0049ea84:
    FXCH ST(2)
physicalRuntime_0049ea86:
    JMP physicalRuntime_0049e3b5
physicalRuntime_0049ea8b:
    FSTP ST(1)
physicalRuntime_0049ea8d:
    FSTP ST(2)
physicalRuntime_0049ea8f:
    FSTP ST(0)
physicalRuntime_0049ea91:
    FSTP ST(0)
physicalRuntime_0049ea93:
    JMP physicalRuntime_0049e4cd
