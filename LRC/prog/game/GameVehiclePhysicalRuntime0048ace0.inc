//Complete original0048ace0; recovery\native\output\garage_physical_lifecycle_tables\function_0048ace0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0048ace0:
    PUSH EBP
physicalRuntime_0048ace1:
    MOV EBP,ESP
physicalRuntime_0048ace3:
    AND ESP,0xfffffff8
physicalRuntime_0048ace6:
    PUSH EDI
physicalRuntime_0048ace7:
    PUSH ESI
physicalRuntime_0048ace8:
    PUSH EBX
physicalRuntime_0048ace9:
    SUB ESP,0x324
physicalRuntime_0048acef:
    MOV ESI,ECX
physicalRuntime_0048acf1:
    XOR ECX,ECX
physicalRuntime_0048acf3:
    LEA EBX,[ESI + 0x1ec]
physicalRuntime_0048acf9:
    CMP dword ptr [ESI + 0x1f0],0x0
physicalRuntime_0048ad00:
    JLE physicalRuntime_0048adcd
physicalRuntime_0048ad06:
    LEA EAX,[ECX + ECX*0x1]
physicalRuntime_0048ad09:
    ADD EAX,EAX
physicalRuntime_0048ad0b:
    SUB EAX,ECX
physicalRuntime_0048ad0d:
    LEA EDX,[ECX + EAX*0x4]
physicalRuntime_0048ad10:
    LEA EDI,[ECX + EDX*0x4]
physicalRuntime_0048ad13:
    ADD EDI,EDI
physicalRuntime_0048ad15:
    ADD EDI,EDI
physicalRuntime_0048ad17:
    ADD EDI,EDI
physicalRuntime_0048ad19:
    MOV dword ptr [ESP],EBX
physicalRuntime_0048ad1c:
    MOV dword ptr [ESP + 0xc],ECX
physicalRuntime_0048ad20:
    MOV dword ptr [ESP + 0x8],ESI
physicalRuntime_0048ad24:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_0048ad28:
    MOV EBX,dword ptr [EAX + 0x1f4]
physicalRuntime_0048ad2e:
    LEA ECX,[EDI + EBX*0x1]
physicalRuntime_0048ad31:
    CMP dword ptr [EAX + 0x230],0x0
physicalRuntime_0048ad38:
    JZ physicalRuntime_0048ad56
physicalRuntime_0048ad3a:
    CALL physicalRuntimeDependency0046f64c
physicalRuntime_0048ad3f:
    PUSH EAX
physicalRuntime_0048ad40:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_0048ad44:
    MOV ECX,dword ptr [EAX + 0x230]
physicalRuntime_0048ad4a:
    CALL physicalRuntimeDependency0068d078
physicalRuntime_0048ad4f:
    MOV dword ptr [EDI + EBX*0x1 + 0x1a4],EAX
physicalRuntime_0048ad56:
    MOV ECX,dword ptr [ESP + 0x8]
physicalRuntime_0048ad5a:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0048ad5c:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_0048ad60:
    PUSH EAX
physicalRuntime_0048ad61:
    CALL dword ptr [EDX + 0xb0]
physicalRuntime_0048ad67:
    MOV dword ptr [ESP + 0x14],EAX
physicalRuntime_0048ad6b:
    XOR EDX,EDX
physicalRuntime_0048ad6d:
    MOV EAX,dword ptr [EDI + EBX*0x1 + 0x9c]
physicalRuntime_0048ad74:
    TEST EAX,EAX
physicalRuntime_0048ad76:
    JLE physicalRuntime_0048ada9
physicalRuntime_0048ad78:
    LEA ECX,[EDX + EDX*0x1]
physicalRuntime_0048ad7b:
    ADD ECX,ECX
physicalRuntime_0048ad7d:
    LEA ESI,[ECX + ECX*0x1]
physicalRuntime_0048ad80:
    ADD ESI,ECX
physicalRuntime_0048ad82:
    MOV dword ptr [ESP + 0x4],ESI
physicalRuntime_0048ad86:
    MOV ECX,dword ptr [EDI + EBX*0x1 + 0xa0]
physicalRuntime_0048ad8d:
    CMP dword ptr [ESI + ECX*0x1],-0x1
physicalRuntime_0048ad91:
    JNZ physicalRuntime_0048ada1
physicalRuntime_0048ad93:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_0048ad97:
    MOV dword ptr [ESI + ECX*0x1],EAX
physicalRuntime_0048ad9a:
    MOV EAX,dword ptr [EDI + EBX*0x1 + 0x9c]
physicalRuntime_0048ada1:
    ADD ESI,0xc
physicalRuntime_0048ada4:
    INC EDX
physicalRuntime_0048ada5:
    CMP EDX,EAX
physicalRuntime_0048ada7:
    JL physicalRuntime_0048ad86
physicalRuntime_0048ada9:
    ADD EDI,0x1a8
physicalRuntime_0048adaf:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_0048adb3:
    INC EAX
physicalRuntime_0048adb4:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_0048adb8:
    MOV EDX,dword ptr [ESP + 0x8]
physicalRuntime_0048adbc:
    CMP EAX,dword ptr [EDX + 0x1f0]
physicalRuntime_0048adc2:
    JL physicalRuntime_0048ad24
physicalRuntime_0048adc8:
    MOV EBX,dword ptr [ESP]
physicalRuntime_0048adcb:
    MOV ESI,EDX
physicalRuntime_0048adcd:
    MOV EAX,0x3f800000
physicalRuntime_0048add2:
    LEA EDI,[ESP + 0x290]
physicalRuntime_0048add9:
    LEA EDX,[ESP + 0x1a0]
physicalRuntime_0048ade0:
    MOV dword ptr [ESP + 0x1a0],EAX
physicalRuntime_0048ade7:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048adea:
    MOV dword ptr [ESP + 0x1a4],EAX
physicalRuntime_0048adf1:
    MOV dword ptr [ESP + 0x1a8],EAX
physicalRuntime_0048adf8:
    PUSH EDX
physicalRuntime_0048adf9:
    PUSH offset physicalRuntimeText009c815c
physicalRuntime_0048adfe:
    PUSH EDI
physicalRuntime_0048adff:
    CALL physicalRuntimeDependency00799c80
physicalRuntime_0048ae04:
    PUSH 0x3f800000
physicalRuntime_0048ae09:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_0048ae0c:
    PUSH offset physicalRuntimeText009c8168
physicalRuntime_0048ae11:
    CALL physicalRuntimeDependency007994e0
physicalRuntime_0048ae16:
    FCOM qword ptr [physicalRuntimeConstant008fa9f0]
physicalRuntime_0048ae1c:
    FNSTSW AX
physicalRuntime_0048ae1e:
    SAHF
physicalRuntime_0048ae1f:
    JNC physicalRuntime_0048ae2b
physicalRuntime_0048ae21:
    FSTP ST(0)
physicalRuntime_0048ae23:
    FLD dword ptr [physicalRuntimeConstant008fabc8]
physicalRuntime_0048ae29:
    JMP physicalRuntime_0048ae3c
physicalRuntime_0048ae2b:
    FLD dword ptr [physicalRuntimeConstant008fabc4]
physicalRuntime_0048ae31:
    FCOM ST(1)
physicalRuntime_0048ae33:
    FNSTSW AX
physicalRuntime_0048ae35:
    SAHF
physicalRuntime_0048ae36:
    JNC physicalRuntime_0048ae3a
physicalRuntime_0048ae38:
    FST ST(1)
physicalRuntime_0048ae3a:
    FSTP ST(0)
physicalRuntime_0048ae3c:
    FLD dword ptr [physicalRuntimeConstant008fabcc]
physicalRuntime_0048ae42:
    XOR EDI,EDI
physicalRuntime_0048ae44:
    XOR EDX,EDX
physicalRuntime_0048ae46:
    FLD dword ptr [physicalRuntimeConstant008fabcc]
physicalRuntime_0048ae4c:
    CMP dword ptr [ESI + 0x1c0],0x0
physicalRuntime_0048ae53:
    MOV dword ptr [ESI + 0x220],EDI
physicalRuntime_0048ae59:
    JLE physicalRuntime_0048d309
physicalRuntime_0048ae5f:
    FSTP ST(0)
physicalRuntime_0048ae61:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_0048ae64:
    ADD EAX,EAX
physicalRuntime_0048ae66:
    ADD EAX,EAX
physicalRuntime_0048ae68:
    ADD EAX,EAX
physicalRuntime_0048ae6a:
    ADD EAX,EAX
physicalRuntime_0048ae6c:
    ADD EAX,EAX
physicalRuntime_0048ae6e:
    MOV ECX,dword ptr [ESI + 0x1c4]
physicalRuntime_0048ae74:
    INC EDX
physicalRuntime_0048ae75:
    FLD dword ptr [EAX + ECX*0x1 + 0x38]
physicalRuntime_0048ae79:
    FMUL st(0), ST(2)
physicalRuntime_0048ae7b:
    FSTP dword ptr [EAX + ECX*0x1 + 0x38]
physicalRuntime_0048ae7f:
    MOV ECX,dword ptr [ESI + 0x1c4]
physicalRuntime_0048ae85:
    FLD dword ptr [EAX + ECX*0x1 + 0x3c]
physicalRuntime_0048ae89:
    FDIV st(0), ST(2)
physicalRuntime_0048ae8b:
    FSTP dword ptr [EAX + ECX*0x1 + 0x3c]
physicalRuntime_0048ae8f:
    MOV ECX,dword ptr [ESI + 0x1c4]
physicalRuntime_0048ae95:
    FLD dword ptr [EAX + ECX*0x1 + 0x38]
physicalRuntime_0048ae99:
    MOV ECX,dword ptr [ESI + 0x1c4]
physicalRuntime_0048ae9f:
    FADD dword ptr [ESI + 0x220]
physicalRuntime_0048aea5:
    FSTP dword ptr [ESI + 0x220]
physicalRuntime_0048aeab:
    FLD dword ptr [EAX + ECX*0x1 + 0x20]
physicalRuntime_0048aeaf:
    FMUL dword ptr [ESP + 0x290]
physicalRuntime_0048aeb6:
    FST dword ptr [EAX + ECX*0x1 + 0x20]
physicalRuntime_0048aeba:
    MOV ECX,dword ptr [ESI + 0x1c4]
physicalRuntime_0048aec0:
    FSTP dword ptr [EAX + ECX*0x1 + 0x2c]
physicalRuntime_0048aec4:
    MOV ECX,dword ptr [ESI + 0x1c4]
physicalRuntime_0048aeca:
    FLD dword ptr [EAX + ECX*0x1 + 0x24]
physicalRuntime_0048aece:
    FMUL dword ptr [ESP + 0x294]
physicalRuntime_0048aed5:
    FST dword ptr [EAX + ECX*0x1 + 0x24]
physicalRuntime_0048aed9:
    MOV ECX,dword ptr [ESI + 0x1c4]
physicalRuntime_0048aedf:
    FSTP dword ptr [EAX + ECX*0x1 + 0x30]
physicalRuntime_0048aee3:
    MOV ECX,dword ptr [ESI + 0x1c4]
physicalRuntime_0048aee9:
    FLD dword ptr [EAX + ECX*0x1 + 0x28]
physicalRuntime_0048aeed:
    FMUL dword ptr [ESP + 0x298]
physicalRuntime_0048aef4:
    FST dword ptr [EAX + ECX*0x1 + 0x28]
physicalRuntime_0048aef8:
    MOV ECX,dword ptr [ESI + 0x1c4]
physicalRuntime_0048aefe:
    FSTP dword ptr [EAX + ECX*0x1 + 0x34]
physicalRuntime_0048af02:
    ADD EAX,0x40
physicalRuntime_0048af05:
    CMP EDX,dword ptr [ESI + 0x1c0]
physicalRuntime_0048af0b:
    JL physicalRuntime_0048ae6e
physicalRuntime_0048af11:
    FSTP ST(1)
physicalRuntime_0048af13:
    FLD dword ptr [ESI + 0x220]
physicalRuntime_0048af19:
    FXCH ST(1)
physicalRuntime_0048af1b:
    FCOMP ST(1)
physicalRuntime_0048af1d:
    FNSTSW AX
physicalRuntime_0048af1f:
    SAHF
physicalRuntime_0048af20:
    JZ physicalRuntime_0048d2fc
physicalRuntime_0048af26:
    FDIVR dword ptr [physicalRuntimeConstant008fabc0]
physicalRuntime_0048af2c:
    FSTP dword ptr [ESI + 0x224]
physicalRuntime_0048af32:
    MOV ECX,ESI
physicalRuntime_0048af34:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_0048af39:
    TEST EAX,EAX
physicalRuntime_0048af3b:
    JZ physicalRuntime_0048d2d0
physicalRuntime_0048af41:
    MOV EDX,dword ptr [ESI + 0x1f0]
physicalRuntime_0048af47:
    MOV EAX,dword ptr [ESI + 0x22c]
physicalRuntime_0048af4d:
    TEST EAX,EAX
physicalRuntime_0048af4f:
    JL physicalRuntime_0048af7c
physicalRuntime_0048af51:
    CMP EAX,EDX
physicalRuntime_0048af53:
    JGE physicalRuntime_0048af7c
physicalRuntime_0048af55:
    FLD dword ptr [ESI + 0x114]
physicalRuntime_0048af5b:
    MOV ECX,ESI
physicalRuntime_0048af5d:
    FMUL dword ptr [physicalRuntimeConstant008fabd0]
physicalRuntime_0048af63:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0048af67:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_0048af6c:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0048af70:
    FSTP dword ptr [EAX + 0x19c]
physicalRuntime_0048af76:
    MOV EDX,dword ptr [ESI + 0x1f0]
physicalRuntime_0048af7c:
    XOR EAX,EAX
physicalRuntime_0048af7e:
    TEST EDX,EDX
physicalRuntime_0048af80:
    JLE physicalRuntime_0048afdd
physicalRuntime_0048af82:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0048af85:
    ADD EDX,EDX
physicalRuntime_0048af87:
    SUB EDX,EAX
physicalRuntime_0048af89:
    LEA EDI,[EAX + EDX*0x4]
physicalRuntime_0048af8c:
    LEA EDI,[EAX + EDI*0x4]
physicalRuntime_0048af8f:
    ADD EDI,EDI
physicalRuntime_0048af91:
    ADD EDI,EDI
physicalRuntime_0048af93:
    ADD EDI,EDI
physicalRuntime_0048af95:
    MOV dword ptr [ESP],EBX
physicalRuntime_0048af98:
    MOV EBX,EAX
physicalRuntime_0048af9a:
    MOV ECX,EDI
physicalRuntime_0048af9c:
    ADD ECX,dword ptr [ESI + 0x1f4]
physicalRuntime_0048afa2:
    PUSH dword ptr [ESI + 0x1c4]
physicalRuntime_0048afa8:
    CALL physicalRuntimeDependency004710bc
physicalRuntime_0048afad:
    MOV EAX,dword ptr [ESI + 0x1f4]
physicalRuntime_0048afb3:
    MOV EDX,dword ptr [EDI + EAX*0x1 + 0x9c]
physicalRuntime_0048afba:
    CMP EDX,dword ptr [EDI + EAX*0x1 + 0x8c]
physicalRuntime_0048afc1:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_0048afc5:
    JNZ physicalRuntime_0048d29d
physicalRuntime_0048afcb:
    ADD EDI,0x1a8
physicalRuntime_0048afd1:
    INC EBX
physicalRuntime_0048afd2:
    CMP EBX,dword ptr [ESI + 0x1f0]
physicalRuntime_0048afd8:
    JL physicalRuntime_0048af9a
physicalRuntime_0048afda:
    MOV EBX,dword ptr [ESP]
physicalRuntime_0048afdd:
    XOR EDI,EDI
physicalRuntime_0048afdf:
    CMP dword ptr [ESI + 0x1e0],0x0
physicalRuntime_0048afe6:
    JLE physicalRuntime_0048b065
physicalRuntime_0048afe8:
    LEA EAX,[EDI + EDI*0x1]
physicalRuntime_0048afeb:
    ADD EAX,EAX
physicalRuntime_0048afed:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0048aff0:
    ADD EDX,EAX
physicalRuntime_0048aff2:
    MOV dword ptr [ESP + 0x14],EDI
physicalRuntime_0048aff6:
    MOV dword ptr [ESP],EBX
physicalRuntime_0048aff9:
    MOV dword ptr [ESP + 0x8],ESI
physicalRuntime_0048affd:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_0048b001:
    MOV EDI,dword ptr [EAX + 0x1e4]
physicalRuntime_0048b007:
    MOV ECX,dword ptr [EDX + EDI*0x1 + 0x4]
physicalRuntime_0048b00b:
    MOV EBX,dword ptr [EAX + 0x1c4]
physicalRuntime_0048b011:
    ADD ECX,ECX
physicalRuntime_0048b013:
    ADD ECX,ECX
physicalRuntime_0048b015:
    ADD ECX,ECX
physicalRuntime_0048b017:
    MOV ESI,dword ptr [EDX + EDI*0x1]
physicalRuntime_0048b01a:
    ADD ESI,ESI
physicalRuntime_0048b01c:
    ADD ESI,ESI
physicalRuntime_0048b01e:
    ADD ESI,ESI
physicalRuntime_0048b020:
    FLD dword ptr [EBX + ECX*0x8 + 0x20]
physicalRuntime_0048b024:
    FSUB dword ptr [EBX + ESI*0x8 + 0x20]
physicalRuntime_0048b028:
    FLD dword ptr [EBX + ECX*0x8 + 0x24]
physicalRuntime_0048b02c:
    FXCH ST(1)
physicalRuntime_0048b02e:
    FMUL st(0), ST(0)
physicalRuntime_0048b030:
    FXCH ST(1)
physicalRuntime_0048b032:
    FSUB dword ptr [EBX + ESI*0x8 + 0x24]
physicalRuntime_0048b036:
    FMUL st(0), ST(0)
physicalRuntime_0048b038:
    FADDP ST(1), ST(0)
physicalRuntime_0048b03a:
    FLD dword ptr [EBX + ECX*0x8 + 0x28]
physicalRuntime_0048b03e:
    MOV ECX,dword ptr [ESP + 0x14]
physicalRuntime_0048b042:
    INC ECX
physicalRuntime_0048b043:
    FSUB dword ptr [EBX + ESI*0x8 + 0x28]
physicalRuntime_0048b047:
    FMUL st(0), ST(0)
physicalRuntime_0048b049:
    FADDP ST(1), ST(0)
physicalRuntime_0048b04b:
    FSQRT
physicalRuntime_0048b04d:
    FSTP dword ptr [EDX + EDI*0x1 + 0x8]
physicalRuntime_0048b051:
    ADD EDX,0xc
physicalRuntime_0048b054:
    CMP ECX,dword ptr [EAX + 0x1e0]
physicalRuntime_0048b05a:
    MOV dword ptr [ESP + 0x14],ECX
physicalRuntime_0048b05e:
    JL physicalRuntime_0048affd
physicalRuntime_0048b060:
    MOV EBX,dword ptr [ESP]
physicalRuntime_0048b063:
    MOV ESI,EAX
physicalRuntime_0048b065:
    MOV EDI,dword ptr [ESI + 0x1c0]
physicalRuntime_0048b06b:
    CMP EDI,dword ptr [ESI + 0x4c]
physicalRuntime_0048b06e:
    JG physicalRuntime_0048b075
physicalRuntime_0048b070:
    MOV dword ptr [ESI + 0x50],EDI
physicalRuntime_0048b073:
    JMP physicalRuntime_0048b0c0
physicalRuntime_0048b075:
    MOV ECX,dword ptr [ESI + 0x58]
physicalRuntime_0048b078:
    LEA EAX,[EDI + EDI*0x1]
physicalRuntime_0048b07b:
    ADD EAX,EAX
physicalRuntime_0048b07d:
    MOV dword ptr [ESP + 0x14],ECX
physicalRuntime_0048b081:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0048b084:
    ADD EDX,EAX
physicalRuntime_0048b086:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0048b088:
    PUSH EDX
physicalRuntime_0048b089:
    PUSH dword ptr [ESI + 0x54]
physicalRuntime_0048b08c:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_0048b08f:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_0048b093:
    MOV ECX,dword ptr [ESP + 0x14]
physicalRuntime_0048b097:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0048b099:
    MOV EDX,dword ptr [ESP + 0xc]
physicalRuntime_0048b09d:
    PUSH EDX
physicalRuntime_0048b09e:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_0048b0a1:
    MOV ECX,EAX
physicalRuntime_0048b0a3:
    MOV EDX,dword ptr [ESP + 0xc]
physicalRuntime_0048b0a7:
    TEST EDX,EDX
physicalRuntime_0048b0a9:
    JZ physicalRuntime_0048b0c0
physicalRuntime_0048b0ab:
    MOV dword ptr [ESI + 0x50],EDI
physicalRuntime_0048b0ae:
    MOV EAX,0xaaaaaaab
physicalRuntime_0048b0b3:
    MOV EDI,EDX
physicalRuntime_0048b0b5:
    MUL ECX
physicalRuntime_0048b0b7:
    SHR EDX,0x3
physicalRuntime_0048b0ba:
    MOV dword ptr [ESI + 0x4c],EDX
physicalRuntime_0048b0bd:
    MOV dword ptr [ESI + 0x54],EDI
physicalRuntime_0048b0c0:
    MOV ECX,ESI
physicalRuntime_0048b0c2:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_0048b0c7:
    MOV EDI,EAX
physicalRuntime_0048b0c9:
    LEA EDX,[ESP + 0x260]
physicalRuntime_0048b0d0:
    MOV ECX,EDI
physicalRuntime_0048b0d2:
    PUSH dword ptr [ESI + 0x1c4]
physicalRuntime_0048b0d8:
    PUSH EDX
physicalRuntime_0048b0d9:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_0048b0de:
    FLD dword ptr [ESP + 0x260]
physicalRuntime_0048b0e5:
    FLD ST(0)
physicalRuntime_0048b0e7:
    FLD dword ptr [EDI + 0xa8]
physicalRuntime_0048b0ed:
    FMUL ST(1), ST(0)
physicalRuntime_0048b0ef:
    FLD dword ptr [ESP + 0x26c]
physicalRuntime_0048b0f6:
    FLD ST(0)
physicalRuntime_0048b0f8:
    FLD dword ptr [EDI + 0xac]
physicalRuntime_0048b0fe:
    FMUL ST(1), ST(0)
physicalRuntime_0048b100:
    FXCH ST(1)
physicalRuntime_0048b102:
    FADDP ST(4), ST(0)
physicalRuntime_0048b104:
    FLD dword ptr [ESP + 0x278]
physicalRuntime_0048b10b:
    FLD ST(0)
physicalRuntime_0048b10d:
    FLD ST(1)
physicalRuntime_0048b10f:
    FXCH ST(1)
physicalRuntime_0048b111:
    FMUL dword ptr [EDI + 0xb0]
physicalRuntime_0048b117:
    FADDP ST(6), ST(0)
physicalRuntime_0048b119:
    FLD ST(3)
physicalRuntime_0048b11b:
    FXCH ST(6)
physicalRuntime_0048b11d:
    FSTP dword ptr [ESP + 0xdc]
physicalRuntime_0048b124:
    FLD ST(6)
physicalRuntime_0048b126:
    FMUL dword ptr [EDI + 0xb4]
physicalRuntime_0048b12c:
    FXCH ST(6)
physicalRuntime_0048b12e:
    FMUL dword ptr [EDI + 0xb8]
physicalRuntime_0048b134:
    FADDP ST(6), ST(0)
physicalRuntime_0048b136:
    FLD ST(1)
physicalRuntime_0048b138:
    FMUL dword ptr [EDI + 0xbc]
physicalRuntime_0048b13e:
    FADDP ST(6), ST(0)
physicalRuntime_0048b140:
    FLD ST(6)
physicalRuntime_0048b142:
    FXCH ST(6)
physicalRuntime_0048b144:
    FSTP dword ptr [ESP + 0xe8]
physicalRuntime_0048b14b:
    FLD ST(3)
physicalRuntime_0048b14d:
    FXCH ST(6)
physicalRuntime_0048b14f:
    FMUL dword ptr [EDI + 0xc0]
physicalRuntime_0048b155:
    FXCH ST(6)
physicalRuntime_0048b157:
    FMUL dword ptr [EDI + 0xc4]
physicalRuntime_0048b15d:
    FADDP ST(6), ST(0)
physicalRuntime_0048b15f:
    FLD dword ptr [EDI + 0xc8]
physicalRuntime_0048b165:
    FMUL ST(1), ST(0)
physicalRuntime_0048b167:
    FXCH ST(1)
physicalRuntime_0048b169:
    FADDP ST(6), ST(0)
physicalRuntime_0048b16b:
    FXCH ST(5)
physicalRuntime_0048b16d:
    FSTP dword ptr [ESP + 0xf4]
physicalRuntime_0048b174:
    FLD dword ptr [EDI + 0xcc]
physicalRuntime_0048b17a:
    FMUL ST(6), ST(0)
physicalRuntime_0048b17c:
    FXCH ST(6)
physicalRuntime_0048b17e:
    FADD dword ptr [ESP + 0x284]
physicalRuntime_0048b185:
    FXCH ST(3)
physicalRuntime_0048b187:
    FMUL dword ptr [EDI + 0xd0]
physicalRuntime_0048b18d:
    FADDP ST(3), ST(0)
physicalRuntime_0048b18f:
    FMUL dword ptr [EDI + 0xd4]
physicalRuntime_0048b195:
    FADDP ST(2), ST(0)
physicalRuntime_0048b197:
    FXCH ST(1)
physicalRuntime_0048b199:
    FSTP dword ptr [ESP + 0x100]
physicalRuntime_0048b1a0:
    FLD dword ptr [ESP + 0x264]
physicalRuntime_0048b1a7:
    FLD ST(0)
physicalRuntime_0048b1a9:
    FMULP ST(3), ST(0)
physicalRuntime_0048b1ab:
    FLD dword ptr [ESP + 0x270]
physicalRuntime_0048b1b2:
    FLD ST(0)
physicalRuntime_0048b1b4:
    FMULP ST(3), ST(0)
physicalRuntime_0048b1b6:
    FXCH ST(2)
physicalRuntime_0048b1b8:
    FADDP ST(3), ST(0)
physicalRuntime_0048b1ba:
    FLD ST(1)
physicalRuntime_0048b1bc:
    FLD dword ptr [ESP + 0x27c]
physicalRuntime_0048b1c3:
    FLD ST(0)
physicalRuntime_0048b1c5:
    FMUL dword ptr [EDI + 0xb0]
physicalRuntime_0048b1cb:
    FADDP ST(5), ST(0)
physicalRuntime_0048b1cd:
    FLD ST(3)
physicalRuntime_0048b1cf:
    FXCH ST(5)
physicalRuntime_0048b1d1:
    FSTP dword ptr [ESP + 0xe0]
physicalRuntime_0048b1d8:
    FLD ST(2)
physicalRuntime_0048b1da:
    FMUL dword ptr [EDI + 0xb4]
physicalRuntime_0048b1e0:
    FXCH ST(5)
physicalRuntime_0048b1e2:
    FMUL dword ptr [EDI + 0xb8]
physicalRuntime_0048b1e8:
    FADDP ST(5), ST(0)
physicalRuntime_0048b1ea:
    FLD ST(0)
physicalRuntime_0048b1ec:
    FMUL dword ptr [EDI + 0xbc]
physicalRuntime_0048b1f2:
    FADDP ST(5), ST(0)
physicalRuntime_0048b1f4:
    FLD ST(2)
physicalRuntime_0048b1f6:
    FXCH ST(5)
physicalRuntime_0048b1f8:
    FSTP dword ptr [ESP + 0xec]
physicalRuntime_0048b1ff:
    FXCH ST(2)
physicalRuntime_0048b201:
    FMUL st(0), ST(6)
physicalRuntime_0048b203:
    FXCH ST(4)
physicalRuntime_0048b205:
    FMUL dword ptr [EDI + 0xc0]
physicalRuntime_0048b20b:
    FLD dword ptr [EDI + 0xc4]
physicalRuntime_0048b211:
    FMUL ST(2), ST(0)
physicalRuntime_0048b213:
    FXCH ST(2)
physicalRuntime_0048b215:
    FADDP ST(1), ST(0)
physicalRuntime_0048b217:
    FLD ST(2)
physicalRuntime_0048b219:
    FMUL st(0), ST(6)
physicalRuntime_0048b21b:
    FADDP ST(1), ST(0)
physicalRuntime_0048b21d:
    FSTP dword ptr [ESP + 0xf8]
physicalRuntime_0048b224:
    FXCH ST(3)
physicalRuntime_0048b226:
    FADD dword ptr [ESP + 0x288]
physicalRuntime_0048b22d:
    FXCH ST(2)
physicalRuntime_0048b22f:
    FMUL dword ptr [EDI + 0xd0]
physicalRuntime_0048b235:
    FADDP ST(2), ST(0)
physicalRuntime_0048b237:
    FMUL dword ptr [EDI + 0xd4]
physicalRuntime_0048b23d:
    FADDP ST(1), ST(0)
physicalRuntime_0048b23f:
    FSTP dword ptr [ESP + 0x104]
physicalRuntime_0048b246:
    FLD dword ptr [ESP + 0x268]
physicalRuntime_0048b24d:
    FLD dword ptr [ESP + 0x274]
physicalRuntime_0048b254:
    FMUL ST(2), ST(0)
physicalRuntime_0048b256:
    FLD dword ptr [EDI + 0xa8]
physicalRuntime_0048b25c:
    FMUL st(0), ST(2)
physicalRuntime_0048b25e:
    FLD dword ptr [EDI + 0xac]
physicalRuntime_0048b264:
    FMUL st(0), ST(2)
physicalRuntime_0048b266:
    FADDP ST(1), ST(0)
physicalRuntime_0048b268:
    FLD dword ptr [ESP + 0x280]
physicalRuntime_0048b26f:
    FMUL ST(5), ST(0)
physicalRuntime_0048b271:
    FLD dword ptr [EDI + 0xb0]
physicalRuntime_0048b277:
    FMUL st(0), ST(1)
physicalRuntime_0048b279:
    FADDP ST(2), ST(0)
physicalRuntime_0048b27b:
    FXCH ST(1)
physicalRuntime_0048b27d:
    FSTP dword ptr [ESP + 0xe4]
physicalRuntime_0048b284:
    FLD dword ptr [EDI + 0xb4]
physicalRuntime_0048b28a:
    FMUL st(0), ST(3)
physicalRuntime_0048b28c:
    FLD dword ptr [EDI + 0xb8]
physicalRuntime_0048b292:
    FMUL st(0), ST(3)
physicalRuntime_0048b294:
    FADDP ST(1), ST(0)
physicalRuntime_0048b296:
    FLD dword ptr [EDI + 0xbc]
physicalRuntime_0048b29c:
    FMUL st(0), ST(2)
physicalRuntime_0048b29e:
    FADDP ST(1), ST(0)
physicalRuntime_0048b2a0:
    FSTP dword ptr [ESP + 0xf0]
physicalRuntime_0048b2a7:
    FLD dword ptr [EDI + 0xc0]
physicalRuntime_0048b2ad:
    FMUL st(0), ST(3)
physicalRuntime_0048b2af:
    FADDP ST(4), ST(0)
physicalRuntime_0048b2b1:
    FXCH ST(4)
physicalRuntime_0048b2b3:
    FADDP ST(3), ST(0)
physicalRuntime_0048b2b5:
    FXCH ST(2)
physicalRuntime_0048b2b7:
    FSTP dword ptr [ESP + 0xfc]
physicalRuntime_0048b2be:
    FMULP ST(3), ST(0)
physicalRuntime_0048b2c0:
    FXCH ST(2)
physicalRuntime_0048b2c2:
    FADD dword ptr [ESP + 0x28c]
physicalRuntime_0048b2c9:
    FXCH ST(2)
physicalRuntime_0048b2cb:
    FMUL dword ptr [EDI + 0xd0]
physicalRuntime_0048b2d1:
    FADDP ST(2), ST(0)
physicalRuntime_0048b2d3:
    FMUL dword ptr [EDI + 0xd4]
physicalRuntime_0048b2d9:
    FADDP ST(1), ST(0)
physicalRuntime_0048b2db:
    FSTP dword ptr [ESP + 0x108]
physicalRuntime_0048b2e2:
    MOV EAX,dword ptr [ESP + 0xdc]
physicalRuntime_0048b2e9:
    MOV EDX,dword ptr [ESP + 0xe0]
physicalRuntime_0048b2f0:
    MOV EDI,dword ptr [ESP + 0xe4]
physicalRuntime_0048b2f7:
    MOV dword ptr [ESP + 0x260],EAX
physicalRuntime_0048b2fe:
    MOV EAX,dword ptr [ESP + 0xe8]
physicalRuntime_0048b305:
    MOV dword ptr [ESP + 0x264],EDX
physicalRuntime_0048b30c:
    MOV dword ptr [ESP + 0x268],EDI
physicalRuntime_0048b313:
    MOV dword ptr [ESP + 0x26c],EAX
physicalRuntime_0048b31a:
    MOV EAX,dword ptr [ESP + 0xec]
physicalRuntime_0048b321:
    MOV dword ptr [ESP + 0x270],EAX
physicalRuntime_0048b328:
    MOV EAX,dword ptr [ESP + 0xf0]
physicalRuntime_0048b32f:
    MOV dword ptr [ESP + 0x274],EAX
physicalRuntime_0048b336:
    MOV EAX,dword ptr [ESP + 0xf4]
physicalRuntime_0048b33d:
    MOV dword ptr [ESP + 0x278],EAX
physicalRuntime_0048b344:
    MOV EAX,dword ptr [ESP + 0xf8]
physicalRuntime_0048b34b:
    MOV dword ptr [ESP + 0x27c],EAX
physicalRuntime_0048b352:
    MOV EAX,dword ptr [ESP + 0xfc]
physicalRuntime_0048b359:
    MOV dword ptr [ESP + 0x280],EAX
physicalRuntime_0048b360:
    MOV EAX,dword ptr [ESP + 0x100]
physicalRuntime_0048b367:
    MOV dword ptr [ESP + 0x284],EAX
physicalRuntime_0048b36e:
    MOV EAX,dword ptr [ESP + 0x104]
physicalRuntime_0048b375:
    MOV dword ptr [ESP + 0x288],EAX
physicalRuntime_0048b37c:
    MOV EAX,dword ptr [ESP + 0x108]
physicalRuntime_0048b383:
    MOV dword ptr [ESP + 0x28c],EAX
physicalRuntime_0048b38a:
    XOR ECX,ECX
physicalRuntime_0048b38c:
    CMP dword ptr [ESI + 0x1c0],0x0
physicalRuntime_0048b393:
    JLE physicalRuntime_0048b638
physicalRuntime_0048b399:
    LEA EDI,[ECX + ECX*0x1]
physicalRuntime_0048b39c:
    ADD EDI,EDI
physicalRuntime_0048b39e:
    ADD EDI,EDI
physicalRuntime_0048b3a0:
    ADD EDI,EDI
physicalRuntime_0048b3a2:
    ADD EDI,EDI
physicalRuntime_0048b3a4:
    ADD EDI,EDI
physicalRuntime_0048b3a6:
    LEA EAX,[ECX + ECX*0x1]
physicalRuntime_0048b3a9:
    ADD EAX,EAX
physicalRuntime_0048b3ab:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0048b3ae:
    ADD EDX,EAX
physicalRuntime_0048b3b0:
    MOV dword ptr [ESP],EBX
physicalRuntime_0048b3b3:
    FLD dword ptr [ESP + 0x26c]
physicalRuntime_0048b3ba:
    FLD ST(0)
physicalRuntime_0048b3bc:
    MOV EBX,dword ptr [ESI + 0x1c4]
physicalRuntime_0048b3c2:
    FLD dword ptr [ESP + 0x264]
physicalRuntime_0048b3c9:
    FLD ST(0)
physicalRuntime_0048b3cb:
    INC ECX
physicalRuntime_0048b3cc:
    FLD dword ptr [ESP + 0x270]
physicalRuntime_0048b3d3:
    FLD dword ptr [ESP + 0x260]
physicalRuntime_0048b3da:
    FMUL st(0), ST(1)
physicalRuntime_0048b3dc:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_0048b3e0:
    FXCH ST(4)
physicalRuntime_0048b3e2:
    FMUL dword ptr [ESP + 0x27c]
physicalRuntime_0048b3e9:
    FST dword ptr [ESP + 0x28]
physicalRuntime_0048b3ed:
    FXCH ST(2)
physicalRuntime_0048b3ef:
    FMUL dword ptr [ESP + 0x274]
physicalRuntime_0048b3f6:
    FST dword ptr [ESP + 0x24]
physicalRuntime_0048b3fa:
    FLD dword ptr [ESP + 0x280]
physicalRuntime_0048b401:
    FMULP ST(5), ST(0)
physicalRuntime_0048b403:
    FLD dword ptr [ESP + 0x278]
physicalRuntime_0048b40a:
    FLD ST(0)
physicalRuntime_0048b40c:
    FMULP ST(2), ST(0)
physicalRuntime_0048b40e:
    FXCH ST(1)
physicalRuntime_0048b410:
    FADDP ST(5), ST(0)
physicalRuntime_0048b412:
    FLD dword ptr [ESP + 0x268]
physicalRuntime_0048b419:
    FLD ST(0)
physicalRuntime_0048b41b:
    FMULP ST(4), ST(0)
physicalRuntime_0048b41d:
    FXCH ST(3)
physicalRuntime_0048b41f:
    FADDP ST(5), ST(0)
physicalRuntime_0048b421:
    FXCH ST(1)
physicalRuntime_0048b423:
    FMUL ST(2), ST(0)
physicalRuntime_0048b425:
    FXCH ST(1)
physicalRuntime_0048b427:
    FMULP ST(2), ST(0)
physicalRuntime_0048b429:
    FXCH ST(1)
physicalRuntime_0048b42b:
    FSUBP ST(3), ST(0)
physicalRuntime_0048b42d:
    FLD ST(1)
physicalRuntime_0048b42f:
    FMULP ST(4), ST(0)
physicalRuntime_0048b431:
    FLD dword ptr [ESP + 0x280]
physicalRuntime_0048b438:
    FMUL ST(4), ST(0)
physicalRuntime_0048b43a:
    FXCH ST(4)
physicalRuntime_0048b43c:
    FSUBP ST(3), ST(0)
physicalRuntime_0048b43e:
    FLD dword ptr [ESP + 0x274]
physicalRuntime_0048b445:
    FLD ST(0)
physicalRuntime_0048b447:
    FLD ST(2)
physicalRuntime_0048b449:
    FLD dword ptr [ESP + 0x27c]
physicalRuntime_0048b450:
    FMUL ST(2), ST(0)
physicalRuntime_0048b452:
    FXCH ST(1)
physicalRuntime_0048b454:
    FMUL st(0), ST(7)
physicalRuntime_0048b456:
    FXCH ST(2)
physicalRuntime_0048b458:
    FMUL dword ptr [ESP + 0x260]
physicalRuntime_0048b45f:
    FSUBP ST(6), ST(0)
physicalRuntime_0048b461:
    FLD ST(0)
physicalRuntime_0048b463:
    FMUL st(0), ST(3)
physicalRuntime_0048b465:
    FSUBP ST(2), ST(0)
physicalRuntime_0048b467:
    FXCH ST(1)
physicalRuntime_0048b469:
    FDIV st(0), ST(5)
physicalRuntime_0048b46b:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0048b46f:
    FXCH ST(3)
physicalRuntime_0048b471:
    FCHS
physicalRuntime_0048b473:
    FMUL st(0), ST(5)
physicalRuntime_0048b475:
    FLD dword ptr [ESP + 0x268]
physicalRuntime_0048b47c:
    FMUL ST(4), ST(0)
physicalRuntime_0048b47e:
    FXCH ST(4)
physicalRuntime_0048b480:
    FADDP ST(1), ST(0)
physicalRuntime_0048b482:
    FDIV st(0), ST(4)
physicalRuntime_0048b484:
    FXCH ST(2)
physicalRuntime_0048b486:
    FMUL st(0), ST(3)
physicalRuntime_0048b488:
    FXCH ST(2)
physicalRuntime_0048b48a:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_0048b48e:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0048b492:
    FSUBRP ST(2), ST(0)
physicalRuntime_0048b494:
    FXCH ST(1)
physicalRuntime_0048b496:
    FDIV st(0), ST(3)
physicalRuntime_0048b498:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0048b49c:
    FLD dword ptr [ESP + 0x26c]
physicalRuntime_0048b4a3:
    FLD ST(0)
physicalRuntime_0048b4a5:
    FCHS
physicalRuntime_0048b4a7:
    FMUL st(0), ST(5)
physicalRuntime_0048b4a9:
    FLD dword ptr [ESP + 0x278]
physicalRuntime_0048b4b0:
    FLD ST(0)
physicalRuntime_0048b4b2:
    FMUL st(0), ST(4)
physicalRuntime_0048b4b4:
    FADDP ST(2), ST(0)
physicalRuntime_0048b4b6:
    FXCH ST(1)
physicalRuntime_0048b4b8:
    FDIV st(0), ST(5)
physicalRuntime_0048b4ba:
    FLD ST(1)
physicalRuntime_0048b4bc:
    FXCH ST(1)
physicalRuntime_0048b4be:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0048b4c2:
    FMUL st(0), ST(4)
physicalRuntime_0048b4c4:
    FXCH ST(2)
physicalRuntime_0048b4c6:
    FMUL ST(4), ST(0)
physicalRuntime_0048b4c8:
    FLD dword ptr [ESP + 0x260]
physicalRuntime_0048b4cf:
    FMUL ST(7), ST(0)
physicalRuntime_0048b4d1:
    FXCH ST(3)
physicalRuntime_0048b4d3:
    FSUBP ST(7), ST(0)
physicalRuntime_0048b4d5:
    FXCH ST(5)
physicalRuntime_0048b4d7:
    FDIV ST(6), ST(0)
physicalRuntime_0048b4d9:
    FXCH ST(2)
physicalRuntime_0048b4db:
    FCHS
physicalRuntime_0048b4dd:
    FMUL ST(3), ST(0)
physicalRuntime_0048b4df:
    FXCH ST(4)
physicalRuntime_0048b4e1:
    FADDP ST(3), ST(0)
physicalRuntime_0048b4e3:
    FXCH ST(1)
physicalRuntime_0048b4e5:
    FDIV ST(2), ST(0)
physicalRuntime_0048b4e7:
    FXCH ST(2)
physicalRuntime_0048b4e9:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0048b4ed:
    FLD dword ptr [ESP + 0x270]
physicalRuntime_0048b4f4:
    FMUL st(0), ST(1)
physicalRuntime_0048b4f6:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0048b4fa:
    FSUBRP ST(1), ST(0)
physicalRuntime_0048b4fc:
    FDIV st(0), ST(2)
physicalRuntime_0048b4fe:
    FST dword ptr [ESP + 0x28]
physicalRuntime_0048b502:
    FXCH ST(3)
physicalRuntime_0048b504:
    FMUL dword ptr [ESP + 0x27c]
physicalRuntime_0048b50b:
    FLD dword ptr [ESP + 0x264]
physicalRuntime_0048b512:
    FMUL ST(2), ST(0)
physicalRuntime_0048b514:
    FXCH ST(2)
physicalRuntime_0048b516:
    FADDP ST(1), ST(0)
physicalRuntime_0048b518:
    FDIV st(0), ST(2)
physicalRuntime_0048b51a:
    FXCH ST(1)
physicalRuntime_0048b51c:
    FMULP ST(4), ST(0)
physicalRuntime_0048b51e:
    FST dword ptr [ESP + 0x44]
physicalRuntime_0048b522:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0048b526:
    FSUBRP ST(4), ST(0)
physicalRuntime_0048b528:
    FXCH ST(1)
physicalRuntime_0048b52a:
    FDIVP ST(3), ST(0)
physicalRuntime_0048b52c:
    FLD dword ptr [ESP + 0x288]
physicalRuntime_0048b533:
    FCHS
physicalRuntime_0048b535:
    FLD dword ptr [ESP + 0x28c]
physicalRuntime_0048b53c:
    FCHS
physicalRuntime_0048b53e:
    FLD ST(0)
physicalRuntime_0048b540:
    FMULP ST(4), ST(0)
physicalRuntime_0048b542:
    FLD ST(1)
physicalRuntime_0048b544:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0048b548:
    FMUL ST(1), ST(0)
physicalRuntime_0048b54a:
    FXCH ST(1)
physicalRuntime_0048b54c:
    FADDP ST(5), ST(0)
physicalRuntime_0048b54e:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0048b552:
    FCHS
physicalRuntime_0048b554:
    FMUL dword ptr [ESP + 0x284]
physicalRuntime_0048b55b:
    FADDP ST(5), ST(0)
physicalRuntime_0048b55d:
    FLD ST(1)
physicalRuntime_0048b55f:
    FMULP ST(4), ST(0)
physicalRuntime_0048b561:
    FLD ST(2)
physicalRuntime_0048b563:
    FMUL st(0), ST(7)
physicalRuntime_0048b565:
    FADDP ST(4), ST(0)
physicalRuntime_0048b567:
    FXCH ST(1)
physicalRuntime_0048b569:
    FMUL st(0), ST(5)
physicalRuntime_0048b56b:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0048b56f:
    FCHS
physicalRuntime_0048b571:
    FMUL dword ptr [ESP + 0x284]
physicalRuntime_0048b578:
    FADDP ST(4), ST(0)
physicalRuntime_0048b57a:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0048b57e:
    FMUL ST(3), ST(0)
physicalRuntime_0048b580:
    FXCH ST(3)
physicalRuntime_0048b582:
    FADDP ST(1), ST(0)
physicalRuntime_0048b584:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0048b588:
    FCHS
physicalRuntime_0048b58a:
    FMUL dword ptr [ESP + 0x284]
physicalRuntime_0048b591:
    FADDP ST(1), ST(0)
physicalRuntime_0048b593:
    FLD dword ptr [EDI + EBX*0x1 + 0x28]
physicalRuntime_0048b597:
    FMUL dword ptr [ESP + 0x28]
physicalRuntime_0048b59b:
    FADDP ST(5), ST(0)
physicalRuntime_0048b59d:
    FLD dword ptr [EDI + EBX*0x1 + 0x24]
physicalRuntime_0048b5a1:
    FMULP ST(2), ST(0)
physicalRuntime_0048b5a3:
    FXCH ST(1)
physicalRuntime_0048b5a5:
    FADDP ST(4), ST(0)
physicalRuntime_0048b5a7:
    FLD dword ptr [EDI + EBX*0x1 + 0x20]
physicalRuntime_0048b5ab:
    FMUL dword ptr [ESP + 0x20]
physicalRuntime_0048b5af:
    FADDP ST(4), ST(0)
physicalRuntime_0048b5b1:
    FXCH ST(3)
physicalRuntime_0048b5b3:
    FSTP dword ptr [ESP + 0x254]
physicalRuntime_0048b5ba:
    FLD dword ptr [EDI + EBX*0x1 + 0x28]
physicalRuntime_0048b5be:
    FMUL dword ptr [ESP + 0x44]
physicalRuntime_0048b5c2:
    FADDP ST(2), ST(0)
physicalRuntime_0048b5c4:
    FLD dword ptr [EDI + EBX*0x1 + 0x24]
physicalRuntime_0048b5c8:
    FMULP ST(5), ST(0)
physicalRuntime_0048b5ca:
    FXCH ST(4)
physicalRuntime_0048b5cc:
    FADDP ST(1), ST(0)
physicalRuntime_0048b5ce:
    FLD dword ptr [EDI + EBX*0x1 + 0x20]
physicalRuntime_0048b5d2:
    FMUL dword ptr [ESP + 0x1c]
physicalRuntime_0048b5d6:
    FADDP ST(1), ST(0)
physicalRuntime_0048b5d8:
    FSTP dword ptr [ESP + 0x258]
physicalRuntime_0048b5df:
    FLD dword ptr [EDI + EBX*0x1 + 0x28]
physicalRuntime_0048b5e3:
    FMULP ST(2), ST(0)
physicalRuntime_0048b5e5:
    FADDP ST(1), ST(0)
physicalRuntime_0048b5e7:
    FLD dword ptr [EDI + EBX*0x1 + 0x24]
physicalRuntime_0048b5eb:
    FMULP ST(2), ST(0)
physicalRuntime_0048b5ed:
    FADDP ST(1), ST(0)
physicalRuntime_0048b5ef:
    FLD dword ptr [EDI + EBX*0x1 + 0x20]
physicalRuntime_0048b5f3:
    ADD EDI,0x40
physicalRuntime_0048b5f6:
    FMUL dword ptr [ESP + 0x24]
physicalRuntime_0048b5fa:
    FADDP ST(1), ST(0)
physicalRuntime_0048b5fc:
    FSTP dword ptr [ESP + 0x25c]
physicalRuntime_0048b603:
    MOV EAX,dword ptr [ESI + 0x54]
physicalRuntime_0048b606:
    MOV EBX,dword ptr [ESP + 0x254]
physicalRuntime_0048b60d:
    MOV dword ptr [EDX + EAX*0x1],EBX
physicalRuntime_0048b610:
    MOV EBX,dword ptr [ESP + 0x258]
physicalRuntime_0048b617:
    MOV dword ptr [EDX + EAX*0x1 + 0x4],EBX
physicalRuntime_0048b61b:
    MOV EBX,dword ptr [ESP + 0x25c]
physicalRuntime_0048b622:
    MOV dword ptr [EDX + EAX*0x1 + 0x8],EBX
physicalRuntime_0048b626:
    ADD EDX,0xc
physicalRuntime_0048b629:
    CMP ECX,dword ptr [ESI + 0x1c0]
physicalRuntime_0048b62f:
    JL physicalRuntime_0048b3b3
physicalRuntime_0048b635:
    MOV EBX,dword ptr [ESP]
physicalRuntime_0048b638:
    MOV ECX,EBX
physicalRuntime_0048b63a:
    MOV EDX,dword ptr [ESI + 0x22c]
physicalRuntime_0048b640:
    CALL physicalRuntimeDependency0048a530
physicalRuntime_0048b645:
    MOVZX EAX,AL
physicalRuntime_0048b648:
    TEST EAX,EAX
physicalRuntime_0048b64a:
    JZ physicalRuntime_0048d270
physicalRuntime_0048b650:
    MOV ECX,ESI
physicalRuntime_0048b652:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_0048b657:
    LEA EDX,[ESP + 0x224]
physicalRuntime_0048b65e:
    MOV ECX,EAX
physicalRuntime_0048b660:
    PUSH dword ptr [ESI + 0x1c4]
physicalRuntime_0048b666:
    PUSH EDX
physicalRuntime_0048b667:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_0048b66c:
    MOV ECX,ESI
physicalRuntime_0048b66e:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_0048b673:
    FLD dword ptr [ESP + 0x224]
physicalRuntime_0048b67a:
    FLD dword ptr [EAX + 0xa8]
physicalRuntime_0048b680:
    FLD ST(1)
physicalRuntime_0048b682:
    FMUL st(0), ST(1)
physicalRuntime_0048b684:
    FLD dword ptr [ESP + 0x230]
physicalRuntime_0048b68b:
    FLD ST(0)
physicalRuntime_0048b68d:
    FLD dword ptr [EAX + 0xac]
physicalRuntime_0048b693:
    FMUL ST(1), ST(0)
physicalRuntime_0048b695:
    FXCH ST(1)
physicalRuntime_0048b697:
    FADDP ST(3), ST(0)
physicalRuntime_0048b699:
    FLD dword ptr [ESP + 0x23c]
physicalRuntime_0048b6a0:
    FLD ST(0)
physicalRuntime_0048b6a2:
    FLD ST(1)
physicalRuntime_0048b6a4:
    FXCH ST(1)
physicalRuntime_0048b6a6:
    FMUL dword ptr [EAX + 0xb0]
physicalRuntime_0048b6ac:
    FADDP ST(5), ST(0)
physicalRuntime_0048b6ae:
    FLD ST(3)
physicalRuntime_0048b6b0:
    FXCH ST(5)
physicalRuntime_0048b6b2:
    FSTP dword ptr [ESP + 0xac]
physicalRuntime_0048b6b9:
    FLD ST(6)
physicalRuntime_0048b6bb:
    FMUL dword ptr [EAX + 0xb4]
physicalRuntime_0048b6c1:
    FXCH ST(5)
physicalRuntime_0048b6c3:
    FMUL dword ptr [EAX + 0xb8]
physicalRuntime_0048b6c9:
    FADDP ST(5), ST(0)
physicalRuntime_0048b6cb:
    FLD ST(1)
physicalRuntime_0048b6cd:
    FMUL dword ptr [EAX + 0xbc]
physicalRuntime_0048b6d3:
    FADDP ST(5), ST(0)
physicalRuntime_0048b6d5:
    FLD ST(6)
physicalRuntime_0048b6d7:
    FXCH ST(5)
physicalRuntime_0048b6d9:
    FSTP dword ptr [ESP + 0xb8]
physicalRuntime_0048b6e0:
    FLD ST(3)
physicalRuntime_0048b6e2:
    FXCH ST(5)
physicalRuntime_0048b6e4:
    FMUL dword ptr [EAX + 0xc0]
physicalRuntime_0048b6ea:
    FXCH ST(5)
physicalRuntime_0048b6ec:
    FMUL dword ptr [EAX + 0xc4]
physicalRuntime_0048b6f2:
    FADDP ST(5), ST(0)
physicalRuntime_0048b6f4:
    FLD dword ptr [EAX + 0xc8]
physicalRuntime_0048b6fa:
    FMUL ST(1), ST(0)
physicalRuntime_0048b6fc:
    FXCH ST(1)
physicalRuntime_0048b6fe:
    FADDP ST(5), ST(0)
physicalRuntime_0048b700:
    FXCH ST(4)
physicalRuntime_0048b702:
    FSTP dword ptr [ESP + 0xc4]
physicalRuntime_0048b709:
    FLD dword ptr [EAX + 0xcc]
physicalRuntime_0048b70f:
    FMUL ST(6), ST(0)
physicalRuntime_0048b711:
    FXCH ST(6)
physicalRuntime_0048b713:
    FADD dword ptr [ESP + 0x248]
physicalRuntime_0048b71a:
    FXCH ST(3)
physicalRuntime_0048b71c:
    FMUL dword ptr [EAX + 0xd0]
physicalRuntime_0048b722:
    FADDP ST(3), ST(0)
physicalRuntime_0048b724:
    FMUL dword ptr [EAX + 0xd4]
physicalRuntime_0048b72a:
    FADDP ST(2), ST(0)
physicalRuntime_0048b72c:
    FXCH ST(1)
physicalRuntime_0048b72e:
    FSTP dword ptr [ESP + 0xd0]
physicalRuntime_0048b735:
    FLD dword ptr [ESP + 0x228]
physicalRuntime_0048b73c:
    FLD ST(0)
physicalRuntime_0048b73e:
    FMULP ST(4), ST(0)
physicalRuntime_0048b740:
    FLD dword ptr [ESP + 0x234]
physicalRuntime_0048b747:
    FLD ST(0)
physicalRuntime_0048b749:
    FMULP ST(3), ST(0)
physicalRuntime_0048b74b:
    FXCH ST(2)
physicalRuntime_0048b74d:
    FADDP ST(4), ST(0)
physicalRuntime_0048b74f:
    FLD ST(1)
physicalRuntime_0048b751:
    FLD dword ptr [ESP + 0x240]
physicalRuntime_0048b758:
    FLD ST(0)
physicalRuntime_0048b75a:
    FMUL dword ptr [EAX + 0xb0]
physicalRuntime_0048b760:
    FADDP ST(6), ST(0)
physicalRuntime_0048b762:
    FLD ST(3)
physicalRuntime_0048b764:
    FXCH ST(6)
physicalRuntime_0048b766:
    FSTP dword ptr [ESP + 0xb0]
physicalRuntime_0048b76d:
    FLD ST(2)
physicalRuntime_0048b76f:
    FMUL dword ptr [EAX + 0xb4]
physicalRuntime_0048b775:
    FXCH ST(6)
physicalRuntime_0048b777:
    FMUL dword ptr [EAX + 0xb8]
physicalRuntime_0048b77d:
    FADDP ST(6), ST(0)
physicalRuntime_0048b77f:
    FLD ST(0)
physicalRuntime_0048b781:
    FMUL dword ptr [EAX + 0xbc]
physicalRuntime_0048b787:
    FADDP ST(6), ST(0)
physicalRuntime_0048b789:
    FLD ST(2)
physicalRuntime_0048b78b:
    FXCH ST(6)
physicalRuntime_0048b78d:
    FSTP dword ptr [ESP + 0xbc]
physicalRuntime_0048b794:
    FXCH ST(2)
physicalRuntime_0048b796:
    FMUL st(0), ST(6)
physicalRuntime_0048b798:
    FXCH ST(5)
physicalRuntime_0048b79a:
    FMUL dword ptr [EAX + 0xc0]
physicalRuntime_0048b7a0:
    FLD dword ptr [EAX + 0xc4]
physicalRuntime_0048b7a6:
    FMUL ST(2), ST(0)
physicalRuntime_0048b7a8:
    FXCH ST(2)
physicalRuntime_0048b7aa:
    FADDP ST(1), ST(0)
physicalRuntime_0048b7ac:
    FLD ST(2)
physicalRuntime_0048b7ae:
    FMUL st(0), ST(5)
physicalRuntime_0048b7b0:
    FADDP ST(1), ST(0)
physicalRuntime_0048b7b2:
    FSTP dword ptr [ESP + 0xc8]
physicalRuntime_0048b7b9:
    FXCH ST(4)
physicalRuntime_0048b7bb:
    FADD dword ptr [ESP + 0x24c]
physicalRuntime_0048b7c2:
    FXCH ST(2)
physicalRuntime_0048b7c4:
    FMUL dword ptr [EAX + 0xd0]
physicalRuntime_0048b7ca:
    FADDP ST(2), ST(0)
physicalRuntime_0048b7cc:
    FMUL dword ptr [EAX + 0xd4]
physicalRuntime_0048b7d2:
    FADDP ST(1), ST(0)
physicalRuntime_0048b7d4:
    FSTP dword ptr [ESP + 0xd4]
physicalRuntime_0048b7db:
    FLD dword ptr [ESP + 0x22c]
physicalRuntime_0048b7e2:
    FLD dword ptr [ESP + 0x238]
physicalRuntime_0048b7e9:
    FMUL ST(3), ST(0)
physicalRuntime_0048b7eb:
    FLD dword ptr [EAX + 0xa8]
physicalRuntime_0048b7f1:
    FMUL st(0), ST(2)
physicalRuntime_0048b7f3:
    FLD dword ptr [EAX + 0xac]
physicalRuntime_0048b7f9:
    FMUL st(0), ST(2)
physicalRuntime_0048b7fb:
    FADDP ST(1), ST(0)
physicalRuntime_0048b7fd:
    FLD dword ptr [ESP + 0x244]
physicalRuntime_0048b804:
    FMUL ST(4), ST(0)
physicalRuntime_0048b806:
    FLD dword ptr [EAX + 0xb0]
physicalRuntime_0048b80c:
    FMUL st(0), ST(1)
physicalRuntime_0048b80e:
    FADDP ST(2), ST(0)
physicalRuntime_0048b810:
    FXCH ST(1)
physicalRuntime_0048b812:
    FSTP dword ptr [ESP + 0xb4]
physicalRuntime_0048b819:
    FLD dword ptr [EAX + 0xb4]
physicalRuntime_0048b81f:
    FMUL st(0), ST(3)
physicalRuntime_0048b821:
    FLD dword ptr [EAX + 0xb8]
physicalRuntime_0048b827:
    FMUL st(0), ST(3)
physicalRuntime_0048b829:
    FADDP ST(1), ST(0)
physicalRuntime_0048b82b:
    FLD dword ptr [EAX + 0xbc]
physicalRuntime_0048b831:
    FMUL st(0), ST(2)
physicalRuntime_0048b833:
    FADDP ST(1), ST(0)
physicalRuntime_0048b835:
    FSTP dword ptr [ESP + 0xc0]
physicalRuntime_0048b83c:
    FLD dword ptr [EAX + 0xc0]
physicalRuntime_0048b842:
    FMUL st(0), ST(3)
physicalRuntime_0048b844:
    FADDP ST(5), ST(0)
physicalRuntime_0048b846:
    FXCH ST(3)
physicalRuntime_0048b848:
    FADDP ST(4), ST(0)
physicalRuntime_0048b84a:
    FXCH ST(3)
physicalRuntime_0048b84c:
    FSTP dword ptr [ESP + 0xcc]
physicalRuntime_0048b853:
    FMULP ST(3), ST(0)
physicalRuntime_0048b855:
    FXCH ST(2)
physicalRuntime_0048b857:
    FADD dword ptr [ESP + 0x250]
physicalRuntime_0048b85e:
    FXCH ST(1)
physicalRuntime_0048b860:
    FMUL dword ptr [EAX + 0xd0]
physicalRuntime_0048b866:
    FADDP ST(1), ST(0)
physicalRuntime_0048b868:
    FXCH ST(1)
physicalRuntime_0048b86a:
    FMUL dword ptr [EAX + 0xd4]
physicalRuntime_0048b870:
    FADDP ST(1), ST(0)
physicalRuntime_0048b872:
    FSTP dword ptr [ESP + 0xd8]
physicalRuntime_0048b879:
    MOV EDX,dword ptr [ESP + 0xac]
physicalRuntime_0048b880:
    MOV EBX,dword ptr [ESP + 0xb0]
physicalRuntime_0048b887:
    MOV EDI,dword ptr [ESP + 0xb4]
physicalRuntime_0048b88e:
    MOV dword ptr [ESP + 0x224],EDX
physicalRuntime_0048b895:
    MOV EAX,dword ptr [ESP + 0xb8]
physicalRuntime_0048b89c:
    MOV dword ptr [ESP + 0x228],EBX
physicalRuntime_0048b8a3:
    MOV dword ptr [ESP + 0x22c],EDI
physicalRuntime_0048b8aa:
    MOV dword ptr [ESP + 0x230],EAX
physicalRuntime_0048b8b1:
    MOV EAX,dword ptr [ESP + 0xbc]
physicalRuntime_0048b8b8:
    MOV dword ptr [ESP + 0x234],EAX
physicalRuntime_0048b8bf:
    MOV EAX,dword ptr [ESP + 0xc0]
physicalRuntime_0048b8c6:
    MOV dword ptr [ESP + 0x238],EAX
physicalRuntime_0048b8cd:
    MOV EAX,dword ptr [ESP + 0xc4]
physicalRuntime_0048b8d4:
    MOV dword ptr [ESP + 0x23c],EAX
physicalRuntime_0048b8db:
    MOV EAX,dword ptr [ESP + 0xc8]
physicalRuntime_0048b8e2:
    MOV dword ptr [ESP + 0x240],EAX
physicalRuntime_0048b8e9:
    MOV EAX,dword ptr [ESP + 0xcc]
physicalRuntime_0048b8f0:
    MOV dword ptr [ESP + 0x244],EAX
physicalRuntime_0048b8f7:
    MOV EAX,dword ptr [ESP + 0xd0]
physicalRuntime_0048b8fe:
    MOV dword ptr [ESP + 0x248],EAX
physicalRuntime_0048b905:
    MOV EAX,dword ptr [ESP + 0xd4]
physicalRuntime_0048b90c:
    MOV dword ptr [ESP + 0x24c],EAX
physicalRuntime_0048b913:
    MOV EAX,dword ptr [ESP + 0xd8]
physicalRuntime_0048b91a:
    MOV dword ptr [ESP + 0x250],EAX
physicalRuntime_0048b921:
    MOV EAX,0x7f7fffff
physicalRuntime_0048b926:
    MOV EDX,0xff7fffff
physicalRuntime_0048b92b:
    XOR EDI,EDI
physicalRuntime_0048b92d:
    MOV dword ptr [ESP + 0x194],EAX
physicalRuntime_0048b934:
    MOV dword ptr [ESP + 0x198],EAX
physicalRuntime_0048b93b:
    MOV dword ptr [ESP + 0x19c],EAX
physicalRuntime_0048b942:
    MOV dword ptr [ESP + 0x188],EDX
physicalRuntime_0048b949:
    MOV dword ptr [ESP + 0x18c],EDX
physicalRuntime_0048b950:
    MOV dword ptr [ESP + 0x190],EDX
physicalRuntime_0048b957:
    MOV dword ptr [ESP + 0x17c],EAX
physicalRuntime_0048b95e:
    MOV dword ptr [ESP + 0x180],EAX
physicalRuntime_0048b965:
    MOV dword ptr [ESP + 0x184],EAX
physicalRuntime_0048b96c:
    MOV dword ptr [ESP + 0x2b4],0x7f7fffff
physicalRuntime_0048b977:
    MOV dword ptr [ESP + 0x2b8],0x7f7fffff
physicalRuntime_0048b982:
    MOV dword ptr [ESP + 0x2bc],0x7f7fffff
physicalRuntime_0048b98d:
    MOV dword ptr [ESP + 0x170],EDX
physicalRuntime_0048b994:
    MOV dword ptr [ESP + 0x174],EDX
physicalRuntime_0048b99b:
    MOV dword ptr [ESP + 0x178],EDX
physicalRuntime_0048b9a2:
    MOV dword ptr [ESP + 0x2c0],0xff7fffff
physicalRuntime_0048b9ad:
    MOV dword ptr [ESP + 0x2c4],0xff7fffff
physicalRuntime_0048b9b8:
    MOV dword ptr [ESP + 0x2c8],0xff7fffff
physicalRuntime_0048b9c3:
    CMP dword ptr [ESI + 0x1f0],0x0
physicalRuntime_0048b9ca:
    JLE physicalRuntime_0048c20e
physicalRuntime_0048b9d0:
    LEA EAX,[EDI + EDI*0x1]
physicalRuntime_0048b9d3:
    ADD EAX,EAX
physicalRuntime_0048b9d5:
    SUB EAX,EDI
physicalRuntime_0048b9d7:
    LEA EDX,[EDI + EAX*0x4]
physicalRuntime_0048b9da:
    LEA EBX,[EDI + EDX*0x4]
physicalRuntime_0048b9dd:
    ADD EBX,EBX
physicalRuntime_0048b9df:
    ADD EBX,EBX
physicalRuntime_0048b9e1:
    ADD EBX,EBX
physicalRuntime_0048b9e3:
    MOV dword ptr [ESP + 0x8],ESI
physicalRuntime_0048b9e7:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_0048b9eb:
    MOV ESI,dword ptr [EAX + 0x1f4]
physicalRuntime_0048b9f1:
    LEA ECX,[EBX + ESI*0x1]
physicalRuntime_0048b9f4:
    LEA EDX,[ESP + 0x2e4]
physicalRuntime_0048b9fb:
    PUSH dword ptr [EAX + 0x1c4]
physicalRuntime_0048ba01:
    PUSH EDX
physicalRuntime_0048ba02:
    CALL physicalRuntimeDependency00470df0
physicalRuntime_0048ba07:
    FLD dword ptr [ESP + 0x2e4]
physicalRuntime_0048ba0e:
    FLD ST(0)
physicalRuntime_0048ba10:
    FLD dword ptr [EBX + ESI*0x1 + 0xa8]
physicalRuntime_0048ba17:
    FMUL ST(1), ST(0)
physicalRuntime_0048ba19:
    FLD dword ptr [ESP + 0x2f0]
physicalRuntime_0048ba20:
    FLD ST(0)
physicalRuntime_0048ba22:
    FLD dword ptr [EBX + ESI*0x1 + 0xac]
physicalRuntime_0048ba29:
    FMUL ST(1), ST(0)
physicalRuntime_0048ba2b:
    FXCH ST(1)
physicalRuntime_0048ba2d:
    FADDP ST(4), ST(0)
physicalRuntime_0048ba2f:
    FLD dword ptr [ESP + 0x2fc]
physicalRuntime_0048ba36:
    FLD ST(0)
physicalRuntime_0048ba38:
    FLD ST(1)
physicalRuntime_0048ba3a:
    FXCH ST(1)
physicalRuntime_0048ba3c:
    FMUL dword ptr [EBX + ESI*0x1 + 0xb0]
physicalRuntime_0048ba43:
    FADDP ST(6), ST(0)
physicalRuntime_0048ba45:
    FLD ST(3)
physicalRuntime_0048ba47:
    FXCH ST(6)
physicalRuntime_0048ba49:
    FSTP dword ptr [ESP + 0x1f4]
physicalRuntime_0048ba50:
    FLD ST(6)
physicalRuntime_0048ba52:
    FMUL dword ptr [EBX + ESI*0x1 + 0xb4]
physicalRuntime_0048ba59:
    FXCH ST(6)
physicalRuntime_0048ba5b:
    FMUL dword ptr [EBX + ESI*0x1 + 0xb8]
physicalRuntime_0048ba62:
    FADDP ST(6), ST(0)
physicalRuntime_0048ba64:
    FLD ST(1)
physicalRuntime_0048ba66:
    FMUL dword ptr [EBX + ESI*0x1 + 0xbc]
physicalRuntime_0048ba6d:
    FADDP ST(6), ST(0)
physicalRuntime_0048ba6f:
    FLD ST(6)
physicalRuntime_0048ba71:
    FXCH ST(6)
physicalRuntime_0048ba73:
    FSTP dword ptr [ESP + 0x200]
physicalRuntime_0048ba7a:
    FLD ST(3)
physicalRuntime_0048ba7c:
    FXCH ST(6)
physicalRuntime_0048ba7e:
    FMUL dword ptr [EBX + ESI*0x1 + 0xc0]
physicalRuntime_0048ba85:
    FXCH ST(6)
physicalRuntime_0048ba87:
    FMUL dword ptr [EBX + ESI*0x1 + 0xc4]
physicalRuntime_0048ba8e:
    FADDP ST(6), ST(0)
physicalRuntime_0048ba90:
    FLD dword ptr [EBX + ESI*0x1 + 0xc8]
physicalRuntime_0048ba97:
    FMUL ST(1), ST(0)
physicalRuntime_0048ba99:
    FXCH ST(1)
physicalRuntime_0048ba9b:
    FADDP ST(6), ST(0)
physicalRuntime_0048ba9d:
    FXCH ST(5)
physicalRuntime_0048ba9f:
    FSTP dword ptr [ESP + 0x20c]
physicalRuntime_0048baa6:
    FLD dword ptr [EBX + ESI*0x1 + 0xcc]
physicalRuntime_0048baad:
    FMUL ST(6), ST(0)
physicalRuntime_0048baaf:
    FXCH ST(6)
physicalRuntime_0048bab1:
    FADD dword ptr [ESP + 0x308]
physicalRuntime_0048bab8:
    FXCH ST(3)
physicalRuntime_0048baba:
    FMUL dword ptr [EBX + ESI*0x1 + 0xd0]
physicalRuntime_0048bac1:
    FADDP ST(3), ST(0)
physicalRuntime_0048bac3:
    FMUL dword ptr [EBX + ESI*0x1 + 0xd4]
physicalRuntime_0048baca:
    FADDP ST(2), ST(0)
physicalRuntime_0048bacc:
    FXCH ST(1)
physicalRuntime_0048bace:
    FSTP dword ptr [ESP + 0x218]
physicalRuntime_0048bad5:
    FLD dword ptr [ESP + 0x2e8]
physicalRuntime_0048badc:
    FLD ST(0)
physicalRuntime_0048bade:
    FMULP ST(3), ST(0)
physicalRuntime_0048bae0:
    FLD dword ptr [ESP + 0x2f4]
physicalRuntime_0048bae7:
    FLD ST(0)
physicalRuntime_0048bae9:
    FMULP ST(3), ST(0)
physicalRuntime_0048baeb:
    FXCH ST(2)
physicalRuntime_0048baed:
    FADDP ST(3), ST(0)
physicalRuntime_0048baef:
    FLD ST(1)
physicalRuntime_0048baf1:
    FLD dword ptr [ESP + 0x300]
physicalRuntime_0048baf8:
    FLD ST(0)
physicalRuntime_0048bafa:
    FMUL dword ptr [EBX + ESI*0x1 + 0xb0]
physicalRuntime_0048bb01:
    FADDP ST(5), ST(0)
physicalRuntime_0048bb03:
    FLD ST(3)
physicalRuntime_0048bb05:
    FXCH ST(5)
physicalRuntime_0048bb07:
    FSTP dword ptr [ESP + 0x1f8]
physicalRuntime_0048bb0e:
    FLD ST(2)
physicalRuntime_0048bb10:
    FMUL dword ptr [EBX + ESI*0x1 + 0xb4]
physicalRuntime_0048bb17:
    FXCH ST(5)
physicalRuntime_0048bb19:
    FMUL dword ptr [EBX + ESI*0x1 + 0xb8]
physicalRuntime_0048bb20:
    FADDP ST(5), ST(0)
physicalRuntime_0048bb22:
    FLD ST(0)
physicalRuntime_0048bb24:
    FMUL dword ptr [EBX + ESI*0x1 + 0xbc]
physicalRuntime_0048bb2b:
    FADDP ST(5), ST(0)
physicalRuntime_0048bb2d:
    FLD ST(2)
physicalRuntime_0048bb2f:
    FXCH ST(5)
physicalRuntime_0048bb31:
    FSTP dword ptr [ESP + 0x204]
physicalRuntime_0048bb38:
    FXCH ST(2)
physicalRuntime_0048bb3a:
    FMUL st(0), ST(6)
physicalRuntime_0048bb3c:
    FXCH ST(4)
physicalRuntime_0048bb3e:
    FMUL dword ptr [EBX + ESI*0x1 + 0xc0]
physicalRuntime_0048bb45:
    FLD dword ptr [EBX + ESI*0x1 + 0xc4]
physicalRuntime_0048bb4c:
    FMUL ST(2), ST(0)
physicalRuntime_0048bb4e:
    FXCH ST(2)
physicalRuntime_0048bb50:
    FADDP ST(1), ST(0)
physicalRuntime_0048bb52:
    FLD ST(2)
physicalRuntime_0048bb54:
    FMUL st(0), ST(6)
physicalRuntime_0048bb56:
    FADDP ST(1), ST(0)
physicalRuntime_0048bb58:
    FSTP dword ptr [ESP + 0x210]
physicalRuntime_0048bb5f:
    FXCH ST(3)
physicalRuntime_0048bb61:
    FADD dword ptr [ESP + 0x30c]
physicalRuntime_0048bb68:
    FXCH ST(2)
physicalRuntime_0048bb6a:
    FMUL dword ptr [EBX + ESI*0x1 + 0xd0]
physicalRuntime_0048bb71:
    FADDP ST(2), ST(0)
physicalRuntime_0048bb73:
    FMUL dword ptr [EBX + ESI*0x1 + 0xd4]
physicalRuntime_0048bb7a:
    FADDP ST(1), ST(0)
physicalRuntime_0048bb7c:
    FSTP dword ptr [ESP + 0x21c]
physicalRuntime_0048bb83:
    FLD dword ptr [ESP + 0x2ec]
physicalRuntime_0048bb8a:
    FLD dword ptr [ESP + 0x2f8]
physicalRuntime_0048bb91:
    FMUL ST(2), ST(0)
physicalRuntime_0048bb93:
    FLD dword ptr [EBX + ESI*0x1 + 0xa8]
physicalRuntime_0048bb9a:
    FMUL st(0), ST(2)
physicalRuntime_0048bb9c:
    FLD dword ptr [EBX + ESI*0x1 + 0xac]
physicalRuntime_0048bba3:
    FMUL st(0), ST(2)
physicalRuntime_0048bba5:
    FADDP ST(1), ST(0)
physicalRuntime_0048bba7:
    FLD dword ptr [ESP + 0x304]
physicalRuntime_0048bbae:
    FMUL ST(5), ST(0)
physicalRuntime_0048bbb0:
    FLD dword ptr [EBX + ESI*0x1 + 0xb0]
physicalRuntime_0048bbb7:
    FMUL st(0), ST(1)
physicalRuntime_0048bbb9:
    FADDP ST(2), ST(0)
physicalRuntime_0048bbbb:
    FXCH ST(1)
physicalRuntime_0048bbbd:
    FSTP dword ptr [ESP + 0x1fc]
physicalRuntime_0048bbc4:
    FLD dword ptr [EBX + ESI*0x1 + 0xb4]
physicalRuntime_0048bbcb:
    FMUL st(0), ST(3)
physicalRuntime_0048bbcd:
    FLD dword ptr [EBX + ESI*0x1 + 0xb8]
physicalRuntime_0048bbd4:
    FMUL st(0), ST(3)
physicalRuntime_0048bbd6:
    FADDP ST(1), ST(0)
physicalRuntime_0048bbd8:
    FLD dword ptr [EBX + ESI*0x1 + 0xbc]
physicalRuntime_0048bbdf:
    FMUL st(0), ST(2)
physicalRuntime_0048bbe1:
    FADDP ST(1), ST(0)
physicalRuntime_0048bbe3:
    FSTP dword ptr [ESP + 0x208]
physicalRuntime_0048bbea:
    FLD dword ptr [EBX + ESI*0x1 + 0xc0]
physicalRuntime_0048bbf1:
    FMUL st(0), ST(3)
physicalRuntime_0048bbf3:
    FADDP ST(4), ST(0)
physicalRuntime_0048bbf5:
    FXCH ST(4)
physicalRuntime_0048bbf7:
    FADDP ST(3), ST(0)
physicalRuntime_0048bbf9:
    FXCH ST(2)
physicalRuntime_0048bbfb:
    FSTP dword ptr [ESP + 0x214]
physicalRuntime_0048bc02:
    FMULP ST(3), ST(0)
physicalRuntime_0048bc04:
    FXCH ST(2)
physicalRuntime_0048bc06:
    FADD dword ptr [ESP + 0x310]
physicalRuntime_0048bc0d:
    FXCH ST(2)
physicalRuntime_0048bc0f:
    FMUL dword ptr [EBX + ESI*0x1 + 0xd0]
physicalRuntime_0048bc16:
    FADDP ST(2), ST(0)
physicalRuntime_0048bc18:
    FMUL dword ptr [EBX + ESI*0x1 + 0xd4]
physicalRuntime_0048bc1f:
    FADDP ST(1), ST(0)
physicalRuntime_0048bc21:
    FSTP dword ptr [ESP + 0x220]
physicalRuntime_0048bc28:
    MOV EAX,dword ptr [ESP + 0x1f4]
physicalRuntime_0048bc2f:
    MOV EDX,dword ptr [ESP + 0x1f8]
physicalRuntime_0048bc36:
    MOV ECX,dword ptr [ESP + 0x1fc]
physicalRuntime_0048bc3d:
    MOV dword ptr [ESP + 0x2e4],EAX
physicalRuntime_0048bc44:
    MOV EAX,dword ptr [ESP + 0x200]
physicalRuntime_0048bc4b:
    MOV dword ptr [ESP + 0x2e8],EDX
physicalRuntime_0048bc52:
    MOV dword ptr [ESP + 0x2ec],ECX
physicalRuntime_0048bc59:
    MOV dword ptr [ESP + 0x2f0],EAX
physicalRuntime_0048bc60:
    MOV EAX,dword ptr [ESP + 0x204]
physicalRuntime_0048bc67:
    MOV dword ptr [ESP + 0x2f4],EAX
physicalRuntime_0048bc6e:
    MOV EAX,dword ptr [ESP + 0x208]
physicalRuntime_0048bc75:
    MOV dword ptr [ESP + 0x2f8],EAX
physicalRuntime_0048bc7c:
    MOV EAX,dword ptr [ESP + 0x20c]
physicalRuntime_0048bc83:
    MOV dword ptr [ESP + 0x2fc],EAX
physicalRuntime_0048bc8a:
    MOV EAX,dword ptr [ESP + 0x210]
physicalRuntime_0048bc91:
    MOV dword ptr [ESP + 0x300],EAX
physicalRuntime_0048bc98:
    MOV EAX,dword ptr [ESP + 0x214]
physicalRuntime_0048bc9f:
    MOV dword ptr [ESP + 0x304],EAX
physicalRuntime_0048bca6:
    MOV EAX,dword ptr [ESP + 0x218]
physicalRuntime_0048bcad:
    MOV dword ptr [ESP + 0x308],EAX
physicalRuntime_0048bcb4:
    MOV EAX,dword ptr [ESP + 0x21c]
physicalRuntime_0048bcbb:
    MOV dword ptr [ESP + 0x30c],EAX
physicalRuntime_0048bcc2:
    MOV EAX,dword ptr [ESP + 0x220]
physicalRuntime_0048bcc9:
    MOV dword ptr [ESP + 0x310],EAX
physicalRuntime_0048bcd0:
    XOR ECX,ECX
physicalRuntime_0048bcd2:
    CMP dword ptr [EBX + ESI*0x1 + 0x8c],0x0
physicalRuntime_0048bcda:
    JLE physicalRuntime_0048c1f5
physicalRuntime_0048bce0:
    LEA EDX,[ECX + ECX*0x4]
physicalRuntime_0048bce3:
    ADD EDX,EDX
physicalRuntime_0048bce5:
    ADD EDX,EDX
physicalRuntime_0048bce7:
    SUB EDX,ECX
physicalRuntime_0048bce9:
    ADD EDX,EDX
physicalRuntime_0048bceb:
    ADD EDX,EDX
physicalRuntime_0048bced:
    ADD EDX,EDX
physicalRuntime_0048bcef:
    MOV dword ptr [ESP + 0xc],ESI
physicalRuntime_0048bcf3:
    MOV dword ptr [ESP],EBX
physicalRuntime_0048bcf6:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_0048bcfa:
    MOV dword ptr [ESP + 0x40],ECX
physicalRuntime_0048bcfe:
    MOV EBX,dword ptr [ESP]
physicalRuntime_0048bd01:
    MOV ESI,dword ptr [ESP + 0xc]
physicalRuntime_0048bd05:
    MOV ECX,dword ptr [EBX + ESI*0x1 + 0x90]
physicalRuntime_0048bd0c:
    FLD dword ptr [ESP + 0x2e4]
physicalRuntime_0048bd13:
    FMUL dword ptr [EDX + ECX*0x1]
physicalRuntime_0048bd16:
    FADD dword ptr [ESP + 0x308]
physicalRuntime_0048bd1d:
    FLD dword ptr [ESP + 0x2f0]
physicalRuntime_0048bd24:
    FMUL dword ptr [EDX + ECX*0x1 + 0x4]
physicalRuntime_0048bd28:
    FADDP ST(1), ST(0)
physicalRuntime_0048bd2a:
    FLD dword ptr [ESP + 0x2fc]
physicalRuntime_0048bd31:
    FMUL dword ptr [EDX + ECX*0x1 + 0x8]
physicalRuntime_0048bd35:
    FADDP ST(1), ST(0)
physicalRuntime_0048bd37:
    FSTP dword ptr [ESP + 0x2d8]
physicalRuntime_0048bd3e:
    FLD dword ptr [ESP + 0x2e8]
physicalRuntime_0048bd45:
    FMUL dword ptr [EDX + ECX*0x1]
physicalRuntime_0048bd48:
    FADD dword ptr [ESP + 0x30c]
physicalRuntime_0048bd4f:
    FLD dword ptr [ESP + 0x2f4]
physicalRuntime_0048bd56:
    FMUL dword ptr [EDX + ECX*0x1 + 0x4]
physicalRuntime_0048bd5a:
    FADDP ST(1), ST(0)
physicalRuntime_0048bd5c:
    FLD dword ptr [ESP + 0x300]
physicalRuntime_0048bd63:
    FMUL dword ptr [EDX + ECX*0x1 + 0x8]
physicalRuntime_0048bd67:
    FADDP ST(1), ST(0)
physicalRuntime_0048bd69:
    FSTP dword ptr [ESP + 0x2dc]
physicalRuntime_0048bd70:
    FLD dword ptr [ESP + 0x2ec]
physicalRuntime_0048bd77:
    FMUL dword ptr [EDX + ECX*0x1]
physicalRuntime_0048bd7a:
    FADD dword ptr [ESP + 0x310]
physicalRuntime_0048bd81:
    FLD dword ptr [ESP + 0x2f8]
physicalRuntime_0048bd88:
    FMUL dword ptr [EDX + ECX*0x1 + 0x4]
physicalRuntime_0048bd8c:
    FADDP ST(1), ST(0)
physicalRuntime_0048bd8e:
    FLD dword ptr [ESP + 0x304]
physicalRuntime_0048bd95:
    FMUL dword ptr [EDX + ECX*0x1 + 0x8]
physicalRuntime_0048bd99:
    FADDP ST(1), ST(0)
physicalRuntime_0048bd9b:
    FSTP dword ptr [ESP + 0x2e0]
physicalRuntime_0048bda2:
    MOV EDI,dword ptr [ESP + 0x2d8]
physicalRuntime_0048bda9:
    MOV dword ptr [EDX + ECX*0x1 + 0x24],EDI
physicalRuntime_0048bdad:
    MOV EAX,dword ptr [ESP + 0x2dc]
physicalRuntime_0048bdb4:
    MOV dword ptr [EDX + ECX*0x1 + 0x28],EAX
physicalRuntime_0048bdb8:
    MOV ESI,dword ptr [ESP + 0x2e0]
physicalRuntime_0048bdbf:
    MOV dword ptr [EDX + ECX*0x1 + 0x2c],ESI
physicalRuntime_0048bdc3:
    MOV dword ptr [EDX + ECX*0x1 + 0x8c],EDI
physicalRuntime_0048bdca:
    MOV dword ptr [EDX + ECX*0x1 + 0x90],EAX
physicalRuntime_0048bdd1:
    MOV dword ptr [EDX + ECX*0x1 + 0x94],ESI
physicalRuntime_0048bdd8:
    MOV dword ptr [EDX + ECX*0x1 + 0x80],EDI
physicalRuntime_0048bddf:
    MOV dword ptr [EDX + ECX*0x1 + 0x84],EAX
physicalRuntime_0048bde6:
    MOV dword ptr [EDX + ECX*0x1 + 0x88],ESI
physicalRuntime_0048bded:
    FLD dword ptr [ESP + 0x2e4]
physicalRuntime_0048bdf4:
    FMUL dword ptr [EDX + ECX*0x1 + 0xc]
physicalRuntime_0048bdf8:
    FADD dword ptr [ESP + 0x308]
physicalRuntime_0048bdff:
    FLD dword ptr [ESP + 0x2f0]
physicalRuntime_0048be06:
    FMUL dword ptr [EDX + ECX*0x1 + 0x10]
physicalRuntime_0048be0a:
    FADDP ST(1), ST(0)
physicalRuntime_0048be0c:
    FLD dword ptr [ESP + 0x2fc]
physicalRuntime_0048be13:
    FMUL dword ptr [EDX + ECX*0x1 + 0x14]
physicalRuntime_0048be17:
    FADDP ST(1), ST(0)
physicalRuntime_0048be19:
    FST dword ptr [ESP + 0x314]
physicalRuntime_0048be20:
    FLD dword ptr [ESP + 0x2e8]
physicalRuntime_0048be27:
    FMUL dword ptr [EDX + ECX*0x1 + 0xc]
physicalRuntime_0048be2b:
    FADD dword ptr [ESP + 0x30c]
physicalRuntime_0048be32:
    FLD dword ptr [ESP + 0x2f4]
physicalRuntime_0048be39:
    FMUL dword ptr [EDX + ECX*0x1 + 0x10]
physicalRuntime_0048be3d:
    FADDP ST(1), ST(0)
physicalRuntime_0048be3f:
    FLD dword ptr [ESP + 0x300]
physicalRuntime_0048be46:
    FMUL dword ptr [EDX + ECX*0x1 + 0x14]
physicalRuntime_0048be4a:
    FADDP ST(1), ST(0)
physicalRuntime_0048be4c:
    FSTP dword ptr [ESP + 0x318]
physicalRuntime_0048be53:
    FLD dword ptr [ESP + 0x2ec]
physicalRuntime_0048be5a:
    FMUL dword ptr [EDX + ECX*0x1 + 0xc]
physicalRuntime_0048be5e:
    FADD dword ptr [ESP + 0x310]
physicalRuntime_0048be65:
    FLD dword ptr [ESP + 0x2f8]
physicalRuntime_0048be6c:
    FMUL dword ptr [EDX + ECX*0x1 + 0x10]
physicalRuntime_0048be70:
    FADDP ST(1), ST(0)
physicalRuntime_0048be72:
    FLD dword ptr [ESP + 0x304]
physicalRuntime_0048be79:
    FMUL dword ptr [EDX + ECX*0x1 + 0x14]
physicalRuntime_0048be7d:
    FADDP ST(1), ST(0)
physicalRuntime_0048be7f:
    FSTP dword ptr [ESP + 0x31c]
physicalRuntime_0048be86:
    MOV EAX,dword ptr [ESP + 0x314]
physicalRuntime_0048be8d:
    MOV dword ptr [EDX + ECX*0x1 + 0x30],EAX
physicalRuntime_0048be91:
    MOV EAX,dword ptr [ESP + 0x318]
physicalRuntime_0048be98:
    FLD dword ptr [ESP + 0x318]
physicalRuntime_0048be9f:
    MOV dword ptr [EDX + ECX*0x1 + 0x34],EAX
physicalRuntime_0048bea3:
    FLD dword ptr [ESP + 0x31c]
physicalRuntime_0048beaa:
    MOV EAX,dword ptr [ESP + 0x31c]
physicalRuntime_0048beb1:
    MOV dword ptr [EDX + ECX*0x1 + 0x38],EAX
physicalRuntime_0048beb5:
    FXCH ST(2)
physicalRuntime_0048beb7:
    FSUB dword ptr [EDX + ECX*0x1 + 0x24]
physicalRuntime_0048bebb:
    FXCH ST(1)
physicalRuntime_0048bebd:
    FSUB dword ptr [EDX + ECX*0x1 + 0x28]
physicalRuntime_0048bec1:
    FXCH ST(2)
physicalRuntime_0048bec3:
    FSUB dword ptr [EDX + ECX*0x1 + 0x2c]
physicalRuntime_0048bec7:
    FXCH ST(1)
physicalRuntime_0048bec9:
    FSTP dword ptr [EDX + ECX*0x1 + 0x3c]
physicalRuntime_0048becd:
    FXCH ST(1)
physicalRuntime_0048becf:
    FSTP dword ptr [EDX + ECX*0x1 + 0x40]
physicalRuntime_0048bed3:
    FSTP dword ptr [EDX + ECX*0x1 + 0x44]
physicalRuntime_0048bed7:
    FLD dword ptr [ESP + 0x2e4]
physicalRuntime_0048bede:
    FMUL dword ptr [EDX + ECX*0x1 + 0x18]
physicalRuntime_0048bee2:
    FLD dword ptr [ESP + 0x2f0]
physicalRuntime_0048bee9:
    FMUL dword ptr [EDX + ECX*0x1 + 0x1c]
physicalRuntime_0048beed:
    FADDP ST(1), ST(0)
physicalRuntime_0048beef:
    FLD dword ptr [ESP + 0x2fc]
physicalRuntime_0048bef6:
    FMUL dword ptr [EDX + ECX*0x1 + 0x20]
physicalRuntime_0048befa:
    FADDP ST(1), ST(0)
physicalRuntime_0048befc:
    FST dword ptr [ESP + 0x2cc]
physicalRuntime_0048bf03:
    FLD dword ptr [ESP + 0x2e8]
physicalRuntime_0048bf0a:
    FMUL dword ptr [EDX + ECX*0x1 + 0x18]
physicalRuntime_0048bf0e:
    FLD dword ptr [ESP + 0x2f4]
physicalRuntime_0048bf15:
    FMUL dword ptr [EDX + ECX*0x1 + 0x1c]
physicalRuntime_0048bf19:
    FADDP ST(1), ST(0)
physicalRuntime_0048bf1b:
    FLD dword ptr [ESP + 0x300]
physicalRuntime_0048bf22:
    FMUL dword ptr [EDX + ECX*0x1 + 0x20]
physicalRuntime_0048bf26:
    FADDP ST(1), ST(0)
physicalRuntime_0048bf28:
    FSTP dword ptr [ESP + 0x2d0]
physicalRuntime_0048bf2f:
    FLD dword ptr [ESP + 0x2ec]
physicalRuntime_0048bf36:
    FMUL dword ptr [EDX + ECX*0x1 + 0x18]
physicalRuntime_0048bf3a:
    FLD dword ptr [ESP + 0x2f8]
physicalRuntime_0048bf41:
    FMUL dword ptr [EDX + ECX*0x1 + 0x1c]
physicalRuntime_0048bf45:
    FADDP ST(1), ST(0)
physicalRuntime_0048bf47:
    FLD dword ptr [ESP + 0x304]
physicalRuntime_0048bf4e:
    FMUL dword ptr [EDX + ECX*0x1 + 0x20]
physicalRuntime_0048bf52:
    FADDP ST(1), ST(0)
physicalRuntime_0048bf54:
    FSTP dword ptr [ESP + 0x2d4]
physicalRuntime_0048bf5b:
    MOV EAX,dword ptr [ESP + 0x2cc]
physicalRuntime_0048bf62:
    MOV dword ptr [EDX + ECX*0x1 + 0x48],EAX
physicalRuntime_0048bf66:
    MOV EAX,dword ptr [ESP + 0x2d0]
physicalRuntime_0048bf6d:
    FLD dword ptr [ESP + 0x2d0]
physicalRuntime_0048bf74:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_0048bf78:
    MOV dword ptr [EDX + ECX*0x1 + 0x4c],EAX
physicalRuntime_0048bf7c:
    MOV EAX,dword ptr [ESP + 0x2d4]
physicalRuntime_0048bf83:
    FLD dword ptr [ESP + 0x2d4]
physicalRuntime_0048bf8a:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_0048bf8e:
    MOV dword ptr [EDX + ECX*0x1 + 0x50],EAX
physicalRuntime_0048bf92:
    FLD dword ptr [EDX + ECX*0x1 + 0x3c]
physicalRuntime_0048bf96:
    FDIV dword ptr [EDX + ECX*0x1 + 0x6c]
physicalRuntime_0048bf9a:
    FLD dword ptr [EDX + ECX*0x1 + 0x40]
physicalRuntime_0048bf9e:
    FDIV dword ptr [EDX + ECX*0x1 + 0x6c]
physicalRuntime_0048bfa2:
    FLD dword ptr [EDX + ECX*0x1 + 0x44]
physicalRuntime_0048bfa6:
    FDIV dword ptr [EDX + ECX*0x1 + 0x6c]
physicalRuntime_0048bfaa:
    FXCH ST(2)
physicalRuntime_0048bfac:
    FSTP dword ptr [EDX + ECX*0x1 + 0x54]
physicalRuntime_0048bfb0:
    FSTP dword ptr [EDX + ECX*0x1 + 0x58]
physicalRuntime_0048bfb4:
    FSTP dword ptr [EDX + ECX*0x1 + 0x5c]
physicalRuntime_0048bfb8:
    FLD dword ptr [EDX + ECX*0x1 + 0x30]
physicalRuntime_0048bfbc:
    FLD dword ptr [EDX + ECX*0x1 + 0x80]
physicalRuntime_0048bfc3:
    FCOM ST(1)
physicalRuntime_0048bfc5:
    FNSTSW AX
physicalRuntime_0048bfc7:
    SAHF
physicalRuntime_0048bfc8:
    JA physicalRuntime_0048bfcc
physicalRuntime_0048bfca:
    FST ST(1)
physicalRuntime_0048bfcc:
    FSTP ST(0)
physicalRuntime_0048bfce:
    FLD dword ptr [EDX + ECX*0x1 + 0x30]
physicalRuntime_0048bfd2:
    FLD dword ptr [EDX + ECX*0x1 + 0x8c]
physicalRuntime_0048bfd9:
    FCOM ST(1)
physicalRuntime_0048bfdb:
    FNSTSW AX
physicalRuntime_0048bfdd:
    SAHF
physicalRuntime_0048bfde:
    JC physicalRuntime_0048bfe2
physicalRuntime_0048bfe0:
    FST ST(1)
physicalRuntime_0048bfe2:
    FSTP ST(0)
physicalRuntime_0048bfe4:
    FLD dword ptr [EDX + ECX*0x1 + 0x34]
physicalRuntime_0048bfe8:
    FLD dword ptr [EDX + ECX*0x1 + 0x84]
physicalRuntime_0048bfef:
    FCOM ST(1)
physicalRuntime_0048bff1:
    FNSTSW AX
physicalRuntime_0048bff3:
    SAHF
physicalRuntime_0048bff4:
    JA physicalRuntime_0048bff8
physicalRuntime_0048bff6:
    FST ST(1)
physicalRuntime_0048bff8:
    FSTP ST(0)
physicalRuntime_0048bffa:
    FLD dword ptr [EDX + ECX*0x1 + 0x34]
physicalRuntime_0048bffe:
    FLD dword ptr [EDX + ECX*0x1 + 0x90]
physicalRuntime_0048c005:
    FCOM ST(1)
physicalRuntime_0048c007:
    FNSTSW AX
physicalRuntime_0048c009:
    SAHF
physicalRuntime_0048c00a:
    JC physicalRuntime_0048c00e
physicalRuntime_0048c00c:
    FST ST(1)
physicalRuntime_0048c00e:
    FSTP ST(0)
physicalRuntime_0048c010:
    FLD dword ptr [EDX + ECX*0x1 + 0x88]
physicalRuntime_0048c017:
    FLD dword ptr [EDX + ECX*0x1 + 0x38]
physicalRuntime_0048c01b:
    FCOM ST(1)
physicalRuntime_0048c01d:
    FNSTSW AX
physicalRuntime_0048c01f:
    SAHF
physicalRuntime_0048c020:
    FXCH ST(1)
physicalRuntime_0048c022:
    JC physicalRuntime_0048c026
physicalRuntime_0048c024:
    FST ST(1)
physicalRuntime_0048c026:
    FSTP ST(0)
physicalRuntime_0048c028:
    FLD dword ptr [EDX + ECX*0x1 + 0x94]
physicalRuntime_0048c02f:
    FLD dword ptr [EDX + ECX*0x1 + 0x38]
physicalRuntime_0048c033:
    FCOM ST(1)
physicalRuntime_0048c035:
    FNSTSW AX
physicalRuntime_0048c037:
    SAHF
physicalRuntime_0048c038:
    FXCH ST(1)
physicalRuntime_0048c03a:
    JA physicalRuntime_0048c03e
physicalRuntime_0048c03c:
    FST ST(1)
physicalRuntime_0048c03e:
    FSTP ST(0)
physicalRuntime_0048c040:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_0048c044:
    FXCH ST(5)
physicalRuntime_0048c046:
    FSUB dword ptr [EDX + ECX*0x1 + 0x60]
physicalRuntime_0048c04a:
    FSTP dword ptr [EDX + ECX*0x1 + 0x80]
physicalRuntime_0048c051:
    FXCH ST(2)
physicalRuntime_0048c053:
    FSUB dword ptr [EDX + ECX*0x1 + 0x60]
physicalRuntime_0048c057:
    FSTP dword ptr [EDX + ECX*0x1 + 0x84]
physicalRuntime_0048c05e:
    FXCH ST(1)
physicalRuntime_0048c060:
    FSUB dword ptr [EDX + ECX*0x1 + 0x60]
physicalRuntime_0048c064:
    FSTP dword ptr [EDX + ECX*0x1 + 0x88]
physicalRuntime_0048c06b:
    FXCH ST(1)
physicalRuntime_0048c06d:
    FADD dword ptr [EDX + ECX*0x1 + 0x60]
physicalRuntime_0048c071:
    FSTP dword ptr [EDX + ECX*0x1 + 0x8c]
physicalRuntime_0048c078:
    FADD dword ptr [EDX + ECX*0x1 + 0x60]
physicalRuntime_0048c07c:
    FSTP dword ptr [EDX + ECX*0x1 + 0x90]
physicalRuntime_0048c083:
    FADD dword ptr [EDX + ECX*0x1 + 0x60]
physicalRuntime_0048c087:
    FSTP dword ptr [EDX + ECX*0x1 + 0x94]
physicalRuntime_0048c08e:
    FMUL dword ptr [ESP + 0x308]
physicalRuntime_0048c095:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_0048c099:
    FMUL dword ptr [ESP + 0x30c]
physicalRuntime_0048c0a0:
    FADDP ST(1), ST(0)
physicalRuntime_0048c0a2:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0048c0a6:
    FMUL dword ptr [ESP + 0x310]
physicalRuntime_0048c0ad:
    FADDP ST(1), ST(0)
physicalRuntime_0048c0af:
    FLD dword ptr [EDX + ECX*0x1 + 0x70]
physicalRuntime_0048c0b3:
    FSUB st(0), ST(1)
physicalRuntime_0048c0b5:
    FSTP dword ptr [EDX + ECX*0x1 + 0x78]
physicalRuntime_0048c0b9:
    FLD dword ptr [EDX + ECX*0x1 + 0x74]
physicalRuntime_0048c0bd:
    FADDP ST(1), ST(0)
physicalRuntime_0048c0bf:
    FSTP dword ptr [EDX + ECX*0x1 + 0x7c]
physicalRuntime_0048c0c3:
    MOV EBX,dword ptr [EBX + EAX*0x1 + 0x90]
physicalRuntime_0048c0ca:
    MOV ECX,dword ptr [ESP + 0x40]
physicalRuntime_0048c0ce:
    FLD dword ptr [EDX + EBX*0x1 + 0x80]
physicalRuntime_0048c0d5:
    FLD dword ptr [EDX + EBX*0x1 + 0x8c]
physicalRuntime_0048c0dc:
    FCOM ST(1)
physicalRuntime_0048c0de:
    FNSTSW AX
physicalRuntime_0048c0e0:
    SAHF
physicalRuntime_0048c0e1:
    JC physicalRuntime_0048c109
physicalRuntime_0048c0e3:
    FLD dword ptr [EDX + EBX*0x1 + 0x84]
physicalRuntime_0048c0ea:
    FCOMP dword ptr [EDX + EBX*0x1 + 0x90]
physicalRuntime_0048c0f1:
    FNSTSW AX
physicalRuntime_0048c0f3:
    SAHF
physicalRuntime_0048c0f4:
    JA physicalRuntime_0048c109
physicalRuntime_0048c0f6:
    FLD dword ptr [EDX + EBX*0x1 + 0x88]
physicalRuntime_0048c0fd:
    FCOMP dword ptr [EDX + EBX*0x1 + 0x94]
physicalRuntime_0048c104:
    FNSTSW AX
physicalRuntime_0048c106:
    SAHF
physicalRuntime_0048c107:
    JBE physicalRuntime_0048c110
physicalRuntime_0048c109:
    MOV EAX,0x1
physicalRuntime_0048c10e:
    JMP physicalRuntime_0048c112
physicalRuntime_0048c110:
    XOR EAX,EAX
physicalRuntime_0048c112:
    TEST EAX,EAX
physicalRuntime_0048c114:
    JNZ physicalRuntime_0048c1d0
physicalRuntime_0048c11a:
    FLD dword ptr [ESP + 0x2b4]
physicalRuntime_0048c121:
    FCOM ST(2)
physicalRuntime_0048c123:
    FNSTSW AX
physicalRuntime_0048c125:
    SAHF
physicalRuntime_0048c126:
    JA physicalRuntime_0048c12a
physicalRuntime_0048c128:
    FST ST(2)
physicalRuntime_0048c12a:
    FSTP ST(0)
physicalRuntime_0048c12c:
    FXCH ST(1)
physicalRuntime_0048c12e:
    FSTP dword ptr [ESP + 0x2b4]
physicalRuntime_0048c135:
    FLD dword ptr [ESP + 0x2c0]
physicalRuntime_0048c13c:
    FCOM ST(1)
physicalRuntime_0048c13e:
    FNSTSW AX
physicalRuntime_0048c140:
    SAHF
physicalRuntime_0048c141:
    JC physicalRuntime_0048c145
physicalRuntime_0048c143:
    FST ST(1)
physicalRuntime_0048c145:
    FSTP ST(0)
physicalRuntime_0048c147:
    FSTP dword ptr [ESP + 0x2c0]
physicalRuntime_0048c14e:
    FLD dword ptr [EDX + EBX*0x1 + 0x84]
physicalRuntime_0048c155:
    FLD dword ptr [ESP + 0x2b8]
physicalRuntime_0048c15c:
    FCOM ST(1)
physicalRuntime_0048c15e:
    FNSTSW AX
physicalRuntime_0048c160:
    SAHF
physicalRuntime_0048c161:
    JA physicalRuntime_0048c165
physicalRuntime_0048c163:
    FST ST(1)
physicalRuntime_0048c165:
    FXCH ST(1)
physicalRuntime_0048c167:
    FSTP dword ptr [ESP + 0x2b8]
physicalRuntime_0048c16e:
    FLD dword ptr [EDX + EBX*0x1 + 0x90]
physicalRuntime_0048c175:
    FLD dword ptr [ESP + 0x2c4]
physicalRuntime_0048c17c:
    FCOM ST(1)
physicalRuntime_0048c17e:
    FNSTSW AX
physicalRuntime_0048c180:
    SAHF
physicalRuntime_0048c181:
    JC physicalRuntime_0048c185
physicalRuntime_0048c183:
    FST ST(1)
physicalRuntime_0048c185:
    FSTP ST(0)
physicalRuntime_0048c187:
    FSTP dword ptr [ESP + 0x2c4]
physicalRuntime_0048c18e:
    FLD dword ptr [EDX + EBX*0x1 + 0x88]
physicalRuntime_0048c195:
    FLD dword ptr [ESP + 0x2bc]
physicalRuntime_0048c19c:
    FCOM ST(1)
physicalRuntime_0048c19e:
    FNSTSW AX
physicalRuntime_0048c1a0:
    SAHF
physicalRuntime_0048c1a1:
    JA physicalRuntime_0048c1a5
physicalRuntime_0048c1a3:
    FST ST(1)
physicalRuntime_0048c1a5:
    FSTP ST(0)
physicalRuntime_0048c1a7:
    FSTP dword ptr [ESP + 0x2bc]
physicalRuntime_0048c1ae:
    FLD dword ptr [EDX + EBX*0x1 + 0x94]
physicalRuntime_0048c1b5:
    FLD dword ptr [ESP + 0x2c8]
physicalRuntime_0048c1bc:
    FCOM ST(1)
physicalRuntime_0048c1be:
    FNSTSW AX
physicalRuntime_0048c1c0:
    SAHF
physicalRuntime_0048c1c1:
    JC physicalRuntime_0048c1c5
physicalRuntime_0048c1c3:
    FST ST(1)
physicalRuntime_0048c1c5:
    FSTP ST(0)
physicalRuntime_0048c1c7:
    FST dword ptr [ESP + 0x2c8]
physicalRuntime_0048c1ce:
    FXCH ST(1)
physicalRuntime_0048c1d0:
    FSTP ST(0)
physicalRuntime_0048c1d2:
    FSTP ST(0)
physicalRuntime_0048c1d4:
    ADD EDX,0x98
physicalRuntime_0048c1da:
    INC ECX
physicalRuntime_0048c1db:
    MOV EAX,dword ptr [ESP]
physicalRuntime_0048c1de:
    MOV EBX,dword ptr [ESP + 0xc]
physicalRuntime_0048c1e2:
    CMP ECX,dword ptr [EAX + EBX*0x1 + 0x8c]
physicalRuntime_0048c1e9:
    JL physicalRuntime_0048bcfa
physicalRuntime_0048c1ef:
    MOV EBX,EAX
physicalRuntime_0048c1f1:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_0048c1f5:
    ADD EBX,0x1a8
physicalRuntime_0048c1fb:
    INC EDI
physicalRuntime_0048c1fc:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_0048c200:
    CMP EDI,dword ptr [EAX + 0x1f0]
physicalRuntime_0048c206:
    JL physicalRuntime_0048b9e7
physicalRuntime_0048c20c:
    MOV ESI,EAX
physicalRuntime_0048c20e:
    FLD dword ptr [ESP + 0x230]
physicalRuntime_0048c215:
    FLD ST(0)
physicalRuntime_0048c217:
    FLD dword ptr [ESP + 0x228]
physicalRuntime_0048c21e:
    FLD ST(0)
physicalRuntime_0048c220:
    FLD dword ptr [ESP + 0x234]
physicalRuntime_0048c227:
    FLD dword ptr [ESP + 0x224]
physicalRuntime_0048c22e:
    FMUL st(0), ST(1)
physicalRuntime_0048c230:
    FST dword ptr [ESP + 0x44]
physicalRuntime_0048c234:
    FXCH ST(4)
physicalRuntime_0048c236:
    FMUL dword ptr [ESP + 0x240]
physicalRuntime_0048c23d:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_0048c241:
    FXCH ST(2)
physicalRuntime_0048c243:
    FMUL dword ptr [ESP + 0x238]
physicalRuntime_0048c24a:
    FST dword ptr [ESP + 0x28]
physicalRuntime_0048c24e:
    FLD dword ptr [ESP + 0x244]
physicalRuntime_0048c255:
    FMULP ST(5), ST(0)
physicalRuntime_0048c257:
    FLD dword ptr [ESP + 0x23c]
physicalRuntime_0048c25e:
    FLD ST(0)
physicalRuntime_0048c260:
    FMULP ST(2), ST(0)
physicalRuntime_0048c262:
    FXCH ST(1)
physicalRuntime_0048c264:
    FADDP ST(5), ST(0)
physicalRuntime_0048c266:
    FLD dword ptr [ESP + 0x22c]
physicalRuntime_0048c26d:
    FLD ST(0)
physicalRuntime_0048c26f:
    FMULP ST(4), ST(0)
physicalRuntime_0048c271:
    FXCH ST(3)
physicalRuntime_0048c273:
    FADDP ST(5), ST(0)
physicalRuntime_0048c275:
    FXCH ST(1)
physicalRuntime_0048c277:
    FMUL ST(2), ST(0)
physicalRuntime_0048c279:
    FXCH ST(1)
physicalRuntime_0048c27b:
    FMULP ST(2), ST(0)
physicalRuntime_0048c27d:
    FXCH ST(1)
physicalRuntime_0048c27f:
    FSUBP ST(3), ST(0)
physicalRuntime_0048c281:
    FLD ST(1)
physicalRuntime_0048c283:
    FMULP ST(4), ST(0)
physicalRuntime_0048c285:
    FLD dword ptr [ESP + 0x244]
physicalRuntime_0048c28c:
    FMUL ST(4), ST(0)
physicalRuntime_0048c28e:
    FXCH ST(4)
physicalRuntime_0048c290:
    FSUBP ST(3), ST(0)
physicalRuntime_0048c292:
    FLD dword ptr [ESP + 0x238]
physicalRuntime_0048c299:
    FLD ST(0)
physicalRuntime_0048c29b:
    FLD ST(2)
physicalRuntime_0048c29d:
    FLD dword ptr [ESP + 0x240]
physicalRuntime_0048c2a4:
    FMUL ST(2), ST(0)
physicalRuntime_0048c2a6:
    FXCH ST(1)
physicalRuntime_0048c2a8:
    FMUL st(0), ST(7)
physicalRuntime_0048c2aa:
    FXCH ST(2)
physicalRuntime_0048c2ac:
    FMUL dword ptr [ESP + 0x224]
physicalRuntime_0048c2b3:
    FSUBP ST(6), ST(0)
physicalRuntime_0048c2b5:
    FLD ST(0)
physicalRuntime_0048c2b7:
    FMUL st(0), ST(3)
physicalRuntime_0048c2b9:
    FSUBP ST(2), ST(0)
physicalRuntime_0048c2bb:
    FXCH ST(1)
physicalRuntime_0048c2bd:
    FDIV st(0), ST(5)
physicalRuntime_0048c2bf:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0048c2c3:
    FXCH ST(3)
physicalRuntime_0048c2c5:
    FCHS
physicalRuntime_0048c2c7:
    FMUL st(0), ST(5)
physicalRuntime_0048c2c9:
    FLD dword ptr [ESP + 0x22c]
physicalRuntime_0048c2d0:
    FMUL ST(4), ST(0)
physicalRuntime_0048c2d2:
    FXCH ST(4)
physicalRuntime_0048c2d4:
    FADDP ST(1), ST(0)
physicalRuntime_0048c2d6:
    FDIV st(0), ST(4)
physicalRuntime_0048c2d8:
    FXCH ST(2)
physicalRuntime_0048c2da:
    FMUL st(0), ST(3)
physicalRuntime_0048c2dc:
    FXCH ST(2)
physicalRuntime_0048c2de:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0048c2e2:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0048c2e6:
    FSUBRP ST(2), ST(0)
physicalRuntime_0048c2e8:
    FXCH ST(1)
physicalRuntime_0048c2ea:
    FDIV st(0), ST(3)
physicalRuntime_0048c2ec:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0048c2f0:
    FLD dword ptr [ESP + 0x230]
physicalRuntime_0048c2f7:
    FLD ST(0)
physicalRuntime_0048c2f9:
    FCHS
physicalRuntime_0048c2fb:
    FMUL st(0), ST(5)
physicalRuntime_0048c2fd:
    FLD dword ptr [ESP + 0x23c]
physicalRuntime_0048c304:
    FLD ST(0)
physicalRuntime_0048c306:
    FMUL st(0), ST(4)
physicalRuntime_0048c308:
    FADDP ST(2), ST(0)
physicalRuntime_0048c30a:
    FXCH ST(1)
physicalRuntime_0048c30c:
    FDIV st(0), ST(5)
physicalRuntime_0048c30e:
    FLD ST(1)
physicalRuntime_0048c310:
    FXCH ST(1)
physicalRuntime_0048c312:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_0048c316:
    FMUL st(0), ST(4)
physicalRuntime_0048c318:
    FXCH ST(2)
physicalRuntime_0048c31a:
    FMUL ST(4), ST(0)
physicalRuntime_0048c31c:
    FLD dword ptr [ESP + 0x224]
physicalRuntime_0048c323:
    FMUL ST(7), ST(0)
physicalRuntime_0048c325:
    FXCH ST(3)
physicalRuntime_0048c327:
    FSUBP ST(7), ST(0)
physicalRuntime_0048c329:
    FXCH ST(5)
physicalRuntime_0048c32b:
    FDIV ST(6), ST(0)
physicalRuntime_0048c32d:
    FXCH ST(2)
physicalRuntime_0048c32f:
    FCHS
physicalRuntime_0048c331:
    FMUL ST(3), ST(0)
physicalRuntime_0048c333:
    FXCH ST(4)
physicalRuntime_0048c335:
    FADDP ST(3), ST(0)
physicalRuntime_0048c337:
    FXCH ST(1)
physicalRuntime_0048c339:
    FDIV ST(2), ST(0)
physicalRuntime_0048c33b:
    FXCH ST(2)
physicalRuntime_0048c33d:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0048c341:
    FLD dword ptr [ESP + 0x234]
physicalRuntime_0048c348:
    FMUL st(0), ST(1)
physicalRuntime_0048c34a:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0048c34e:
    FSUBRP ST(1), ST(0)
physicalRuntime_0048c350:
    FDIV st(0), ST(2)
physicalRuntime_0048c352:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_0048c356:
    FXCH ST(3)
physicalRuntime_0048c358:
    FMUL dword ptr [ESP + 0x240]
physicalRuntime_0048c35f:
    FLD dword ptr [ESP + 0x228]
physicalRuntime_0048c366:
    FMUL ST(2), ST(0)
physicalRuntime_0048c368:
    FXCH ST(2)
physicalRuntime_0048c36a:
    FADDP ST(1), ST(0)
physicalRuntime_0048c36c:
    FDIV st(0), ST(2)
physicalRuntime_0048c36e:
    FXCH ST(1)
physicalRuntime_0048c370:
    FMULP ST(4), ST(0)
physicalRuntime_0048c372:
    FST dword ptr [ESP + 0x10]
physicalRuntime_0048c376:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_0048c37a:
    FSUBRP ST(4), ST(0)
physicalRuntime_0048c37c:
    FXCH ST(1)
physicalRuntime_0048c37e:
    FDIVP ST(3), ST(0)
physicalRuntime_0048c380:
    FLD dword ptr [ESP + 0x24c]
physicalRuntime_0048c387:
    FCHS
physicalRuntime_0048c389:
    FLD dword ptr [ESP + 0x250]
physicalRuntime_0048c390:
    FCHS
physicalRuntime_0048c392:
    FLD ST(0)
physicalRuntime_0048c394:
    FMULP ST(4), ST(0)
physicalRuntime_0048c396:
    FLD ST(1)
physicalRuntime_0048c398:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0048c39c:
    FMUL ST(1), ST(0)
physicalRuntime_0048c39e:
    FXCH ST(1)
physicalRuntime_0048c3a0:
    FADDP ST(5), ST(0)
physicalRuntime_0048c3a2:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0048c3a6:
    FCHS
physicalRuntime_0048c3a8:
    FMUL dword ptr [ESP + 0x248]
physicalRuntime_0048c3af:
    FADDP ST(5), ST(0)
physicalRuntime_0048c3b1:
    FLD ST(1)
physicalRuntime_0048c3b3:
    FMULP ST(4), ST(0)
physicalRuntime_0048c3b5:
    FLD ST(2)
physicalRuntime_0048c3b7:
    FMUL st(0), ST(7)
physicalRuntime_0048c3b9:
    FADDP ST(4), ST(0)
physicalRuntime_0048c3bb:
    FXCH ST(1)
physicalRuntime_0048c3bd:
    FMUL st(0), ST(5)
physicalRuntime_0048c3bf:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0048c3c3:
    FCHS
physicalRuntime_0048c3c5:
    FMUL dword ptr [ESP + 0x248]
physicalRuntime_0048c3cc:
    FADDP ST(4), ST(0)
physicalRuntime_0048c3ce:
    FXCH ST(2)
physicalRuntime_0048c3d0:
    FMUL dword ptr [ESP + 0x18]
physicalRuntime_0048c3d4:
    FADDP ST(2), ST(0)
physicalRuntime_0048c3d6:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0048c3da:
    FCHS
physicalRuntime_0048c3dc:
    FMUL dword ptr [ESP + 0x248]
physicalRuntime_0048c3e3:
    FADDP ST(2), ST(0)
physicalRuntime_0048c3e5:
    FXCH ST(1)
physicalRuntime_0048c3e7:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_0048c3eb:
    FLD dword ptr [ESP + 0x2b4]
physicalRuntime_0048c3f2:
    FADD dword ptr [ESP + 0x2c0]
physicalRuntime_0048c3f9:
    FLD dword ptr [ESP + 0x2b8]
physicalRuntime_0048c400:
    FADD dword ptr [ESP + 0x2c4]
physicalRuntime_0048c407:
    FLD dword ptr [ESP + 0x2bc]
physicalRuntime_0048c40e:
    FADD dword ptr [ESP + 0x2c8]
physicalRuntime_0048c415:
    FXCH ST(2)
physicalRuntime_0048c417:
    FMUL dword ptr [physicalRuntimeConstant008fabdc]
physicalRuntime_0048c41d:
    FXCH ST(1)
physicalRuntime_0048c41f:
    FMUL dword ptr [physicalRuntimeConstant008fabdc]
physicalRuntime_0048c425:
    FXCH ST(2)
physicalRuntime_0048c427:
    FMUL dword ptr [physicalRuntimeConstant008fabdc]
physicalRuntime_0048c42d:
    FXCH ST(1)
physicalRuntime_0048c42f:
    FST dword ptr [ESP + 0x1e8]
physicalRuntime_0048c436:
    FXCH ST(2)
physicalRuntime_0048c438:
    FST dword ptr [ESP + 0x1ec]
physicalRuntime_0048c43f:
    FXCH ST(1)
physicalRuntime_0048c441:
    FST dword ptr [ESP + 0x1f0]
physicalRuntime_0048c448:
    FXCH ST(3)
physicalRuntime_0048c44a:
    FMULP ST(1), ST(0)
physicalRuntime_0048c44c:
    FXCH ST(2)
physicalRuntime_0048c44e:
    FMUL dword ptr [ESP + 0x2c]
physicalRuntime_0048c452:
    FADDP ST(4), ST(0)
physicalRuntime_0048c454:
    FXCH ST(1)
physicalRuntime_0048c456:
    FADDP ST(3), ST(0)
physicalRuntime_0048c458:
    FMUL dword ptr [ESP + 0x24]
physicalRuntime_0048c45c:
    FADDP ST(2), ST(0)
physicalRuntime_0048c45e:
    FXCH ST(1)
physicalRuntime_0048c460:
    FSTP dword ptr [ESP + 0x164]
physicalRuntime_0048c467:
    FLD dword ptr [ESP + 0x1f0]
physicalRuntime_0048c46e:
    FMUL dword ptr [ESP + 0x10]
physicalRuntime_0048c472:
    FADDP ST(1), ST(0)
physicalRuntime_0048c474:
    FLD dword ptr [ESP + 0x1ec]
physicalRuntime_0048c47b:
    FMULP ST(3), ST(0)
physicalRuntime_0048c47d:
    FADDP ST(2), ST(0)
physicalRuntime_0048c47f:
    FLD dword ptr [ESP + 0x1e8]
physicalRuntime_0048c486:
    FMUL dword ptr [ESP + 0x20]
physicalRuntime_0048c48a:
    FADDP ST(2), ST(0)
physicalRuntime_0048c48c:
    FXCH ST(1)
physicalRuntime_0048c48e:
    FSTP dword ptr [ESP + 0x168]
physicalRuntime_0048c495:
    FLD dword ptr [ESP + 0x1f0]
physicalRuntime_0048c49c:
    FMULP ST(1), ST(0)
physicalRuntime_0048c49e:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0048c4a2:
    FADDP ST(1), ST(0)
physicalRuntime_0048c4a4:
    FLD dword ptr [ESP + 0x1ec]
physicalRuntime_0048c4ab:
    FMUL dword ptr [ESP + 0x18]
physicalRuntime_0048c4af:
    FADDP ST(1), ST(0)
physicalRuntime_0048c4b1:
    FLD dword ptr [ESP + 0x1e8]
physicalRuntime_0048c4b8:
    FMUL dword ptr [ESP + 0x28]
physicalRuntime_0048c4bc:
    FADDP ST(1), ST(0)
physicalRuntime_0048c4be:
    FSTP dword ptr [ESP + 0x16c]
physicalRuntime_0048c4c5:
    MOV EDX,dword ptr [ESP + 0x164]
physicalRuntime_0048c4cc:
    MOV dword ptr [ESI + 0x198],EDX
physicalRuntime_0048c4d2:
    MOV EBX,dword ptr [ESP + 0x168]
physicalRuntime_0048c4d9:
    MOV dword ptr [ESI + 0x19c],EBX
physicalRuntime_0048c4df:
    MOV EDI,dword ptr [ESP + 0x16c]
physicalRuntime_0048c4e6:
    MOV dword ptr [ESI + 0x1a0],EDI
physicalRuntime_0048c4ec:
    FLD dword ptr [ESP + 0x2b4]
physicalRuntime_0048c4f3:
    FLD dword ptr [ESP + 0x2c0]
physicalRuntime_0048c4fa:
    FADD st(0), ST(1)
physicalRuntime_0048c4fc:
    FLD dword ptr [ESP + 0x2b8]
physicalRuntime_0048c503:
    FLD dword ptr [ESP + 0x2c4]
physicalRuntime_0048c50a:
    FADD st(0), ST(1)
physicalRuntime_0048c50c:
    FLD dword ptr [ESP + 0x2bc]
physicalRuntime_0048c513:
    FLD dword ptr [ESP + 0x2c8]
physicalRuntime_0048c51a:
    FADD st(0), ST(1)
physicalRuntime_0048c51c:
    FXCH ST(4)
physicalRuntime_0048c51e:
    FMUL dword ptr [physicalRuntimeConstant008fabdc]
physicalRuntime_0048c524:
    FSUBR ST(5), ST(0)
physicalRuntime_0048c526:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0048c52a:
    FXCH ST(1)
physicalRuntime_0048c52c:
    FMUL dword ptr [physicalRuntimeConstant008fabdc]
physicalRuntime_0048c532:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_0048c536:
    FSUBRP ST(2), ST(0)
physicalRuntime_0048c538:
    FXCH ST(2)
physicalRuntime_0048c53a:
    FMUL dword ptr [physicalRuntimeConstant008fabdc]
physicalRuntime_0048c540:
    FSUBR ST(2), ST(0)
physicalRuntime_0048c542:
    FSTP dword ptr [ESP + 0x18]
physicalRuntime_0048c546:
    FXCH ST(2)
physicalRuntime_0048c548:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0048c54c:
    FXCH ST(1)
physicalRuntime_0048c54e:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_0048c552:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0048c556:
    FLD dword ptr [ESP + 0x230]
physicalRuntime_0048c55d:
    FLD ST(0)
physicalRuntime_0048c55f:
    FLD dword ptr [ESP + 0x234]
physicalRuntime_0048c566:
    FLD dword ptr [ESP + 0x224]
physicalRuntime_0048c56d:
    FMUL st(0), ST(1)
physicalRuntime_0048c56f:
    FST dword ptr [ESP + 0x48]
physicalRuntime_0048c573:
    FXCH ST(2)
physicalRuntime_0048c575:
    FMUL dword ptr [ESP + 0x240]
physicalRuntime_0048c57c:
    FST dword ptr [ESP + 0x44]
physicalRuntime_0048c580:
    FLD dword ptr [ESP + 0x228]
physicalRuntime_0048c587:
    FLD ST(0)
physicalRuntime_0048c589:
    FMUL dword ptr [ESP + 0x238]
physicalRuntime_0048c590:
    FST dword ptr [ESP + 0x10]
physicalRuntime_0048c594:
    FLD dword ptr [ESP + 0x244]
physicalRuntime_0048c59b:
    FMULP ST(5), ST(0)
physicalRuntime_0048c59d:
    FLD dword ptr [ESP + 0x23c]
physicalRuntime_0048c5a4:
    FLD ST(0)
physicalRuntime_0048c5a6:
    FMULP ST(2), ST(0)
physicalRuntime_0048c5a8:
    FXCH ST(1)
physicalRuntime_0048c5aa:
    FADDP ST(5), ST(0)
physicalRuntime_0048c5ac:
    FLD dword ptr [ESP + 0x22c]
physicalRuntime_0048c5b3:
    FLD ST(0)
physicalRuntime_0048c5b5:
    FMULP ST(4), ST(0)
physicalRuntime_0048c5b7:
    FXCH ST(3)
physicalRuntime_0048c5b9:
    FADDP ST(5), ST(0)
physicalRuntime_0048c5bb:
    FXCH ST(2)
physicalRuntime_0048c5bd:
    FMUL st(0), ST(3)
physicalRuntime_0048c5bf:
    FMULP ST(2), ST(0)
physicalRuntime_0048c5c1:
    FXCH ST(1)
physicalRuntime_0048c5c3:
    FSUBP ST(3), ST(0)
physicalRuntime_0048c5c5:
    FLD ST(0)
physicalRuntime_0048c5c7:
    FMULP ST(4), ST(0)
physicalRuntime_0048c5c9:
    FLD dword ptr [ESP + 0x244]
physicalRuntime_0048c5d0:
    FMUL ST(4), ST(0)
physicalRuntime_0048c5d2:
    FXCH ST(4)
physicalRuntime_0048c5d4:
    FSUBP ST(3), ST(0)
physicalRuntime_0048c5d6:
    FLD dword ptr [ESP + 0x238]
physicalRuntime_0048c5dd:
    FLD ST(0)
physicalRuntime_0048c5df:
    FLD ST(3)
physicalRuntime_0048c5e1:
    FLD dword ptr [ESP + 0x240]
physicalRuntime_0048c5e8:
    FMUL ST(2), ST(0)
physicalRuntime_0048c5ea:
    FXCH ST(1)
physicalRuntime_0048c5ec:
    FMUL st(0), ST(7)
physicalRuntime_0048c5ee:
    FXCH ST(2)
physicalRuntime_0048c5f0:
    FMUL dword ptr [ESP + 0x224]
physicalRuntime_0048c5f7:
    FSUBP ST(6), ST(0)
physicalRuntime_0048c5f9:
    FLD ST(0)
physicalRuntime_0048c5fb:
    FMUL st(0), ST(3)
physicalRuntime_0048c5fd:
    FSUBP ST(2), ST(0)
physicalRuntime_0048c5ff:
    FXCH ST(1)
physicalRuntime_0048c601:
    FDIV st(0), ST(5)
physicalRuntime_0048c603:
    FST dword ptr [ESP + 0x4c]
physicalRuntime_0048c607:
    FXCH ST(3)
physicalRuntime_0048c609:
    FCHS
physicalRuntime_0048c60b:
    FXCH ST(3)
physicalRuntime_0048c60d:
    FSTP dword ptr [ESP + 0x124]
physicalRuntime_0048c614:
    FXCH ST(2)
physicalRuntime_0048c616:
    FMUL st(0), ST(5)
physicalRuntime_0048c618:
    FLD dword ptr [ESP + 0x22c]
physicalRuntime_0048c61f:
    FMUL ST(3), ST(0)
physicalRuntime_0048c621:
    FXCH ST(3)
physicalRuntime_0048c623:
    FADDP ST(1), ST(0)
physicalRuntime_0048c625:
    FDIV st(0), ST(4)
physicalRuntime_0048c627:
    FXCH ST(2)
physicalRuntime_0048c629:
    FMUL ST(3), ST(0)
physicalRuntime_0048c62b:
    FXCH ST(2)
physicalRuntime_0048c62d:
    FST dword ptr [ESP + 0x50]
physicalRuntime_0048c631:
    MOV EAX,dword ptr [ESP + 0x124]
physicalRuntime_0048c638:
    FSTP dword ptr [ESP + 0x128]
physicalRuntime_0048c63f:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0048c643:
    FSUBRP ST(3), ST(0)
physicalRuntime_0048c645:
    FXCH ST(2)
physicalRuntime_0048c647:
    FDIV st(0), ST(3)
physicalRuntime_0048c649:
    FST dword ptr [ESP + 0x10]
physicalRuntime_0048c64d:
    FSTP dword ptr [ESP + 0x12c]
physicalRuntime_0048c654:
    FLD dword ptr [ESP + 0x230]
physicalRuntime_0048c65b:
    FLD ST(0)
physicalRuntime_0048c65d:
    FCHS
physicalRuntime_0048c65f:
    FMUL st(0), ST(5)
physicalRuntime_0048c661:
    FLD dword ptr [ESP + 0x23c]
physicalRuntime_0048c668:
    FLD ST(0)
physicalRuntime_0048c66a:
    FMUL st(0), ST(5)
physicalRuntime_0048c66c:
    FADDP ST(2), ST(0)
physicalRuntime_0048c66e:
    FXCH ST(1)
physicalRuntime_0048c670:
    FDIV st(0), ST(5)
physicalRuntime_0048c672:
    FLD ST(1)
physicalRuntime_0048c674:
    FMUL st(0), ST(4)
physicalRuntime_0048c676:
    FXCH ST(1)
physicalRuntime_0048c678:
    FST dword ptr [ESP + 0x54]
physicalRuntime_0048c67c:
    FXCH ST(3)
physicalRuntime_0048c67e:
    FMUL ST(4), ST(0)
physicalRuntime_0048c680:
    FXCH ST(3)
physicalRuntime_0048c682:
    FSTP dword ptr [ESP + 0x130]
physicalRuntime_0048c689:
    FLD dword ptr [ESP + 0x224]
physicalRuntime_0048c690:
    FMUL ST(7), ST(0)
physicalRuntime_0048c692:
    FXCH ST(1)
physicalRuntime_0048c694:
    FSUBP ST(7), ST(0)
physicalRuntime_0048c696:
    FXCH ST(5)
physicalRuntime_0048c698:
    FDIV ST(6), ST(0)
physicalRuntime_0048c69a:
    FXCH ST(6)
physicalRuntime_0048c69c:
    FST dword ptr [ESP + 0x134]
physicalRuntime_0048c6a3:
    FXCH ST(5)
physicalRuntime_0048c6a5:
    FCHS
physicalRuntime_0048c6a7:
    FMUL ST(4), ST(0)
physicalRuntime_0048c6a9:
    FXCH ST(3)
physicalRuntime_0048c6ab:
    FADDP ST(4), ST(0)
physicalRuntime_0048c6ad:
    FXCH ST(3)
physicalRuntime_0048c6af:
    FDIV st(0), ST(5)
physicalRuntime_0048c6b1:
    FST dword ptr [ESP + 0x138]
physicalRuntime_0048c6b8:
    FLD dword ptr [ESP + 0x234]
physicalRuntime_0048c6bf:
    FMUL st(0), ST(4)
physicalRuntime_0048c6c1:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_0048c6c5:
    FSUBRP ST(1), ST(0)
physicalRuntime_0048c6c7:
    FDIV st(0), ST(6)
physicalRuntime_0048c6c9:
    FST dword ptr [ESP + 0x13c]
physicalRuntime_0048c6d0:
    FXCH ST(3)
physicalRuntime_0048c6d2:
    FMUL dword ptr [ESP + 0x240]
physicalRuntime_0048c6d9:
    FLD dword ptr [ESP + 0x228]
physicalRuntime_0048c6e0:
    FMUL ST(5), ST(0)
physicalRuntime_0048c6e2:
    FXCH ST(5)
physicalRuntime_0048c6e4:
    FADDP ST(1), ST(0)
physicalRuntime_0048c6e6:
    FDIV st(0), ST(6)
physicalRuntime_0048c6e8:
    FXCH ST(4)
physicalRuntime_0048c6ea:
    FMULP ST(2), ST(0)
physicalRuntime_0048c6ec:
    FXCH ST(3)
physicalRuntime_0048c6ee:
    FST dword ptr [ESP + 0x140]
physicalRuntime_0048c6f5:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_0048c6f9:
    FSUBRP ST(2), ST(0)
physicalRuntime_0048c6fb:
    FXCH ST(5)
physicalRuntime_0048c6fd:
    FDIVP ST(1), ST(0)
physicalRuntime_0048c6ff:
    FST dword ptr [ESP + 0x144]
physicalRuntime_0048c706:
    FLD dword ptr [ESP + 0x24c]
physicalRuntime_0048c70d:
    FLD dword ptr [ESP + 0x4c]
physicalRuntime_0048c711:
    FCHS
physicalRuntime_0048c713:
    FXCH ST(1)
physicalRuntime_0048c715:
    FMUL ST(5), ST(0)
physicalRuntime_0048c717:
    FXCH ST(1)
physicalRuntime_0048c719:
    FMUL dword ptr [ESP + 0x248]
physicalRuntime_0048c720:
    FXCH ST(1)
physicalRuntime_0048c722:
    FMUL ST(4), ST(0)
physicalRuntime_0048c724:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_0048c728:
    FMULP ST(1), ST(0)
physicalRuntime_0048c72a:
    FSUBP ST(1), ST(0)
physicalRuntime_0048c72c:
    FLD dword ptr [ESP + 0x250]
physicalRuntime_0048c733:
    FMUL ST(3), ST(0)
physicalRuntime_0048c735:
    FXCH ST(3)
physicalRuntime_0048c737:
    FSUBP ST(1), ST(0)
physicalRuntime_0048c739:
    FSTP dword ptr [ESP + 0x148]
physicalRuntime_0048c740:
    FXCH ST(1)
physicalRuntime_0048c742:
    FMUL ST(4), ST(0)
physicalRuntime_0048c744:
    FMULP ST(1), ST(0)
physicalRuntime_0048c746:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_0048c74a:
    FCHS
physicalRuntime_0048c74c:
    FMUL dword ptr [ESP + 0x248]
physicalRuntime_0048c753:
    FSUBRP ST(3), ST(0)
physicalRuntime_0048c755:
    FXCH ST(3)
physicalRuntime_0048c757:
    FSUBP ST(2), ST(0)
physicalRuntime_0048c759:
    FXCH ST(1)
physicalRuntime_0048c75b:
    FSTP dword ptr [ESP + 0x14c]
physicalRuntime_0048c762:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0048c766:
    FCHS
physicalRuntime_0048c768:
    FMUL dword ptr [ESP + 0x248]
physicalRuntime_0048c76f:
    FSUBRP ST(1), ST(0)
physicalRuntime_0048c771:
    FSUBRP ST(1), ST(0)
physicalRuntime_0048c773:
    FSTP dword ptr [ESP + 0x150]
physicalRuntime_0048c77a:
    MOV dword ptr [ESP + 0x70],EAX
physicalRuntime_0048c77e:
    MOV EAX,dword ptr [ESP + 0x128]
physicalRuntime_0048c785:
    MOV dword ptr [ESP + 0x74],EAX
physicalRuntime_0048c789:
    MOV EAX,dword ptr [ESP + 0x12c]
physicalRuntime_0048c790:
    MOV dword ptr [ESP + 0x78],EAX
physicalRuntime_0048c794:
    MOV EAX,dword ptr [ESP + 0x130]
physicalRuntime_0048c79b:
    MOV dword ptr [ESP + 0x7c],EAX
physicalRuntime_0048c79f:
    MOV EAX,dword ptr [ESP + 0x134]
physicalRuntime_0048c7a6:
    MOV dword ptr [ESP + 0x80],EAX
physicalRuntime_0048c7ad:
    MOV EAX,dword ptr [ESP + 0x138]
physicalRuntime_0048c7b4:
    MOV dword ptr [ESP + 0x84],EAX
physicalRuntime_0048c7bb:
    MOV EAX,dword ptr [ESP + 0x13c]
physicalRuntime_0048c7c2:
    MOV dword ptr [ESP + 0x88],EAX
physicalRuntime_0048c7c9:
    MOV EAX,dword ptr [ESP + 0x140]
physicalRuntime_0048c7d0:
    MOV dword ptr [ESP + 0x8c],EAX
physicalRuntime_0048c7d7:
    MOV EAX,dword ptr [ESP + 0x144]
physicalRuntime_0048c7de:
    MOV dword ptr [ESP + 0x90],EAX
physicalRuntime_0048c7e5:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0048c7e9:
    FCOMP dword ptr [ESP + 0x2c]
physicalRuntime_0048c7ed:
    FNSTSW AX
physicalRuntime_0048c7ef:
    SAHF
physicalRuntime_0048c7f0:
    JC physicalRuntime_0048c8e0
physicalRuntime_0048c7f6:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0048c7fa:
    FCOMP dword ptr [ESP + 0x24]
physicalRuntime_0048c7fe:
    FNSTSW AX
physicalRuntime_0048c800:
    SAHF
physicalRuntime_0048c801:
    JC physicalRuntime_0048c8e0
physicalRuntime_0048c807:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0048c80b:
    XOR EAX,EAX
physicalRuntime_0048c80d:
    FST dword ptr [ESP + 0xa0]
physicalRuntime_0048c814:
    FLD dword ptr [physicalRuntimeConstant008fabcc]
physicalRuntime_0048c81a:
    MOV dword ptr [ESP + 0xa4],EAX
physicalRuntime_0048c821:
    MOV dword ptr [ESP + 0xa8],EAX
physicalRuntime_0048c828:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_0048c82c:
    FMULP ST(2), ST(0)
physicalRuntime_0048c82e:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_0048c832:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_0048c839:
    FXCH ST(1)
physicalRuntime_0048c83b:
    FMUL dword ptr [ESP + 0xa4]
physicalRuntime_0048c842:
    FADDP ST(3), ST(0)
physicalRuntime_0048c844:
    FMUL dword ptr [ESP + 0xa8]
physicalRuntime_0048c84b:
    FADDP ST(2), ST(0)
physicalRuntime_0048c84d:
    FXCH ST(1)
physicalRuntime_0048c84f:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_0048c853:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_0048c857:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_0048c85e:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_0048c865:
    FXCH ST(2)
physicalRuntime_0048c867:
    FMUL dword ptr [ESP + 0xa0]
physicalRuntime_0048c86e:
    FXCH ST(1)
physicalRuntime_0048c870:
    FMUL dword ptr [ESP + 0xa4]
physicalRuntime_0048c877:
    FADDP ST(1), ST(0)
physicalRuntime_0048c879:
    FXCH ST(1)
physicalRuntime_0048c87b:
    FMUL dword ptr [ESP + 0xa8]
physicalRuntime_0048c882:
    FADDP ST(1), ST(0)
physicalRuntime_0048c884:
    FSTP dword ptr [ESP + 0x5c]
physicalRuntime_0048c888:
    FLD dword ptr [ESP + 0x78]
physicalRuntime_0048c88c:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_0048c893:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_0048c89a:
    FXCH ST(2)
physicalRuntime_0048c89c:
    FMUL dword ptr [ESP + 0xa0]
physicalRuntime_0048c8a3:
    FXCH ST(1)
physicalRuntime_0048c8a5:
    FMUL dword ptr [ESP + 0xa4]
physicalRuntime_0048c8ac:
    FADDP ST(1), ST(0)
physicalRuntime_0048c8ae:
    FXCH ST(1)
physicalRuntime_0048c8b0:
    FMUL dword ptr [ESP + 0xa8]
physicalRuntime_0048c8b7:
    FADDP ST(1), ST(0)
physicalRuntime_0048c8b9:
    FSTP dword ptr [ESP + 0x60]
physicalRuntime_0048c8bd:
    MOV EDX,dword ptr [ESP + 0x58]
physicalRuntime_0048c8c1:
    MOV dword ptr [ESI + 0x1a4],EDX
physicalRuntime_0048c8c7:
    MOV EBX,dword ptr [ESP + 0x5c]
physicalRuntime_0048c8cb:
    MOV dword ptr [ESI + 0x1a8],EBX
physicalRuntime_0048c8d1:
    MOV EDI,dword ptr [ESP + 0x60]
physicalRuntime_0048c8d5:
    MOV dword ptr [ESI + 0x1ac],EDI
physicalRuntime_0048c8db:
    JMP physicalRuntime_0048cac3
physicalRuntime_0048c8e0:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0048c8e4:
    FCOMP dword ptr [ESP + 0x28]
physicalRuntime_0048c8e8:
    FNSTSW AX
physicalRuntime_0048c8ea:
    SAHF
physicalRuntime_0048c8eb:
    JC physicalRuntime_0048c9dd
physicalRuntime_0048c8f1:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0048c8f5:
    FCOMP dword ptr [ESP + 0x24]
physicalRuntime_0048c8f9:
    FNSTSW AX
physicalRuntime_0048c8fb:
    SAHF
physicalRuntime_0048c8fc:
    JC physicalRuntime_0048c9dd
physicalRuntime_0048c902:
    FLD dword ptr [physicalRuntimeConstant008fabcc]
physicalRuntime_0048c908:
    XOR EAX,EAX
physicalRuntime_0048c90a:
    MOV dword ptr [ESP + 0x10c],EAX
physicalRuntime_0048c911:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0048c915:
    FST dword ptr [ESP + 0x110]
physicalRuntime_0048c91c:
    MOV dword ptr [ESP + 0x114],EAX
physicalRuntime_0048c923:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_0048c927:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_0048c92b:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_0048c932:
    FXCH ST(3)
physicalRuntime_0048c934:
    FMULP ST(1), ST(0)
physicalRuntime_0048c936:
    FXCH ST(1)
physicalRuntime_0048c938:
    FMUL dword ptr [ESP + 0x10c]
physicalRuntime_0048c93f:
    FADDP ST(1), ST(0)
physicalRuntime_0048c941:
    FXCH ST(1)
physicalRuntime_0048c943:
    FMUL dword ptr [ESP + 0x114]
physicalRuntime_0048c94a:
    FADDP ST(1), ST(0)
physicalRuntime_0048c94c:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_0048c950:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_0048c954:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_0048c95b:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_0048c962:
    FXCH ST(2)
physicalRuntime_0048c964:
    FMUL dword ptr [ESP + 0x10c]
physicalRuntime_0048c96b:
    FXCH ST(1)
physicalRuntime_0048c96d:
    FMUL dword ptr [ESP + 0x110]
physicalRuntime_0048c974:
    FADDP ST(1), ST(0)
physicalRuntime_0048c976:
    FXCH ST(1)
physicalRuntime_0048c978:
    FMUL dword ptr [ESP + 0x114]
physicalRuntime_0048c97f:
    FADDP ST(1), ST(0)
physicalRuntime_0048c981:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_0048c985:
    FLD dword ptr [ESP + 0x78]
physicalRuntime_0048c989:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_0048c990:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_0048c997:
    FXCH ST(2)
physicalRuntime_0048c999:
    FMUL dword ptr [ESP + 0x10c]
physicalRuntime_0048c9a0:
    FXCH ST(1)
physicalRuntime_0048c9a2:
    FMUL dword ptr [ESP + 0x110]
physicalRuntime_0048c9a9:
    FADDP ST(1), ST(0)
physicalRuntime_0048c9ab:
    FXCH ST(1)
physicalRuntime_0048c9ad:
    FMUL dword ptr [ESP + 0x114]
physicalRuntime_0048c9b4:
    FADDP ST(1), ST(0)
physicalRuntime_0048c9b6:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_0048c9ba:
    MOV EDX,dword ptr [ESP + 0x64]
physicalRuntime_0048c9be:
    MOV dword ptr [ESI + 0x1a4],EDX
physicalRuntime_0048c9c4:
    MOV EBX,dword ptr [ESP + 0x68]
physicalRuntime_0048c9c8:
    MOV dword ptr [ESI + 0x1a8],EBX
physicalRuntime_0048c9ce:
    MOV EDI,dword ptr [ESP + 0x6c]
physicalRuntime_0048c9d2:
    MOV dword ptr [ESI + 0x1ac],EDI
physicalRuntime_0048c9d8:
    JMP physicalRuntime_0048cac3
physicalRuntime_0048c9dd:
    FLD dword ptr [physicalRuntimeConstant008fabcc]
physicalRuntime_0048c9e3:
    XOR EAX,EAX
physicalRuntime_0048c9e5:
    MOV dword ptr [ESP + 0x1dc],EAX
physicalRuntime_0048c9ec:
    MOV dword ptr [ESP + 0x1e0],EAX
physicalRuntime_0048c9f3:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0048c9f7:
    FST dword ptr [ESP + 0x1e4]
physicalRuntime_0048c9fe:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_0048ca02:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_0048ca06:
    FLD dword ptr [ESP + 0x88]
physicalRuntime_0048ca0d:
    FMULP ST(3), ST(0)
physicalRuntime_0048ca0f:
    FXCH ST(1)
physicalRuntime_0048ca11:
    FMUL dword ptr [ESP + 0x1dc]
physicalRuntime_0048ca18:
    FXCH ST(1)
physicalRuntime_0048ca1a:
    FMUL dword ptr [ESP + 0x1e0]
physicalRuntime_0048ca21:
    FADDP ST(1), ST(0)
physicalRuntime_0048ca23:
    FADDP ST(1), ST(0)
physicalRuntime_0048ca25:
    FSTP dword ptr [ESP + 0x118]
physicalRuntime_0048ca2c:
    FLD dword ptr [ESP + 0x74]
physicalRuntime_0048ca30:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_0048ca37:
    FLD dword ptr [ESP + 0x8c]
physicalRuntime_0048ca3e:
    FXCH ST(2)
physicalRuntime_0048ca40:
    FMUL dword ptr [ESP + 0x1dc]
physicalRuntime_0048ca47:
    FXCH ST(1)
physicalRuntime_0048ca49:
    FMUL dword ptr [ESP + 0x1e0]
physicalRuntime_0048ca50:
    FADDP ST(1), ST(0)
physicalRuntime_0048ca52:
    FXCH ST(1)
physicalRuntime_0048ca54:
    FMUL dword ptr [ESP + 0x1e4]
physicalRuntime_0048ca5b:
    FADDP ST(1), ST(0)
physicalRuntime_0048ca5d:
    FSTP dword ptr [ESP + 0x11c]
physicalRuntime_0048ca64:
    FLD dword ptr [ESP + 0x78]
physicalRuntime_0048ca68:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_0048ca6f:
    FLD dword ptr [ESP + 0x90]
physicalRuntime_0048ca76:
    FXCH ST(2)
physicalRuntime_0048ca78:
    FMUL dword ptr [ESP + 0x1dc]
physicalRuntime_0048ca7f:
    FXCH ST(1)
physicalRuntime_0048ca81:
    FMUL dword ptr [ESP + 0x1e0]
physicalRuntime_0048ca88:
    FADDP ST(1), ST(0)
physicalRuntime_0048ca8a:
    FXCH ST(1)
physicalRuntime_0048ca8c:
    FMUL dword ptr [ESP + 0x1e4]
physicalRuntime_0048ca93:
    FADDP ST(1), ST(0)
physicalRuntime_0048ca95:
    FSTP dword ptr [ESP + 0x120]
physicalRuntime_0048ca9c:
    MOV EDX,dword ptr [ESP + 0x118]
physicalRuntime_0048caa3:
    MOV dword ptr [ESI + 0x1a4],EDX
physicalRuntime_0048caa9:
    MOV EBX,dword ptr [ESP + 0x11c]
physicalRuntime_0048cab0:
    MOV dword ptr [ESI + 0x1a8],EBX
physicalRuntime_0048cab6:
    MOV EDI,dword ptr [ESP + 0x120]
physicalRuntime_0048cabd:
    MOV dword ptr [ESI + 0x1ac],EDI
physicalRuntime_0048cac3:
    FLD ST(0)
physicalRuntime_0048cac5:
    XOR EAX,EAX
physicalRuntime_0048cac7:
    MOV EBX,dword ptr [ESI + 0x1f0]
physicalRuntime_0048cacd:
    FXCH ST(1)
physicalRuntime_0048cacf:
    FST dword ptr [ESI + 0x1b0]
physicalRuntime_0048cad5:
    TEST EBX,EBX
physicalRuntime_0048cad7:
    JLE physicalRuntime_0048d310
physicalRuntime_0048cadd:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0048cae0:
    ADD EDX,EDX
physicalRuntime_0048cae2:
    SUB EDX,EAX
physicalRuntime_0048cae4:
    LEA EDI,[EAX + EDX*0x4]
physicalRuntime_0048cae7:
    LEA EDX,[EAX + EDI*0x4]
physicalRuntime_0048caea:
    ADD EDX,EDX
physicalRuntime_0048caec:
    ADD EDX,EDX
physicalRuntime_0048caee:
    ADD EDX,EDX
physicalRuntime_0048caf0:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0048caf4:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0048caf8:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0048cafc:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0048cb00:
    MOV ECX,dword ptr [ESI + 0x1f4]
physicalRuntime_0048cb06:
    XOR EDI,EDI
physicalRuntime_0048cb08:
    CMP dword ptr [EDX + ECX*0x1 + 0x8c],0x0
physicalRuntime_0048cb10:
    JLE physicalRuntime_0048cbba
physicalRuntime_0048cb16:
    LEA EBX,[EDI + EDI*0x4]
physicalRuntime_0048cb19:
    ADD EBX,EBX
physicalRuntime_0048cb1b:
    ADD EBX,EBX
physicalRuntime_0048cb1d:
    SUB EBX,EDI
physicalRuntime_0048cb1f:
    ADD EBX,EBX
physicalRuntime_0048cb21:
    ADD EBX,EBX
physicalRuntime_0048cb23:
    ADD EBX,EBX
physicalRuntime_0048cb25:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_0048cb29:
    MOV EAX,dword ptr [EDX + ECX*0x1 + 0x90]
physicalRuntime_0048cb30:
    INC EDI
physicalRuntime_0048cb31:
    FLD dword ptr [EAX + EBX*0x1 + 0x24]
physicalRuntime_0048cb35:
    FSUB st(0), ST(1)
physicalRuntime_0048cb37:
    FMUL st(0), ST(0)
physicalRuntime_0048cb39:
    FLD dword ptr [EAX + EBX*0x1 + 0x28]
physicalRuntime_0048cb3d:
    FSUB st(0), ST(3)
physicalRuntime_0048cb3f:
    FMUL st(0), ST(0)
physicalRuntime_0048cb41:
    FLD dword ptr [EAX + EBX*0x1 + 0x2c]
physicalRuntime_0048cb45:
    FSUB st(0), ST(5)
physicalRuntime_0048cb47:
    FXCH ST(1)
physicalRuntime_0048cb49:
    FADDP ST(2), ST(0)
physicalRuntime_0048cb4b:
    FMUL st(0), ST(0)
physicalRuntime_0048cb4d:
    FADDP ST(1), ST(0)
physicalRuntime_0048cb4f:
    FSQRT
physicalRuntime_0048cb51:
    FADD dword ptr [EAX + EBX*0x1 + 0x60]
physicalRuntime_0048cb55:
    FLD dword ptr [EAX + EBX*0x1 + 0x30]
physicalRuntime_0048cb59:
    FSUB st(0), ST(2)
physicalRuntime_0048cb5b:
    FMUL st(0), ST(0)
physicalRuntime_0048cb5d:
    FLD dword ptr [EAX + EBX*0x1 + 0x34]
physicalRuntime_0048cb61:
    FSUB st(0), ST(4)
physicalRuntime_0048cb63:
    FMUL st(0), ST(0)
physicalRuntime_0048cb65:
    FLD dword ptr [EAX + EBX*0x1 + 0x38]
physicalRuntime_0048cb69:
    FSUB st(0), ST(6)
physicalRuntime_0048cb6b:
    FXCH ST(1)
physicalRuntime_0048cb6d:
    FADDP ST(2), ST(0)
physicalRuntime_0048cb6f:
    FMUL st(0), ST(0)
physicalRuntime_0048cb71:
    FADDP ST(1), ST(0)
physicalRuntime_0048cb73:
    FSQRT
physicalRuntime_0048cb75:
    FADD dword ptr [EAX + EBX*0x1 + 0x60]
physicalRuntime_0048cb79:
    FXCH ST(1)
physicalRuntime_0048cb7b:
    FCOM ST(5)
physicalRuntime_0048cb7d:
    FNSTSW AX
physicalRuntime_0048cb7f:
    SAHF
physicalRuntime_0048cb80:
    FXCH ST(5)
physicalRuntime_0048cb82:
    JA physicalRuntime_0048cb86
physicalRuntime_0048cb84:
    FST ST(5)
physicalRuntime_0048cb86:
    FSTP ST(0)
physicalRuntime_0048cb88:
    FCOM ST(4)
physicalRuntime_0048cb8a:
    FNSTSW AX
physicalRuntime_0048cb8c:
    SAHF
physicalRuntime_0048cb8d:
    JBE physicalRuntime_0048cb91
physicalRuntime_0048cb8f:
    FST ST(4)
physicalRuntime_0048cb91:
    FSTP ST(0)
physicalRuntime_0048cb93:
    FXCH ST(3)
physicalRuntime_0048cb95:
    FST dword ptr [ESI + 0x1b0]
physicalRuntime_0048cb9b:
    ADD EBX,0x98
physicalRuntime_0048cba1:
    CMP EDI,dword ptr [EDX + ECX*0x1 + 0x8c]
physicalRuntime_0048cba8:
    FXCH ST(3)
physicalRuntime_0048cbaa:
    JL physicalRuntime_0048cb29
physicalRuntime_0048cbb0:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_0048cbb4:
    MOV EBX,dword ptr [ESI + 0x1f0]
physicalRuntime_0048cbba:
    ADD EDX,0x1a8
physicalRuntime_0048cbc0:
    INC EAX
physicalRuntime_0048cbc1:
    CMP EAX,EBX
physicalRuntime_0048cbc3:
    JL physicalRuntime_0048cb00
physicalRuntime_0048cbc9:
    FSTP ST(2)
physicalRuntime_0048cbcb:
    FSTP ST(0)
physicalRuntime_0048cbcd:
    FSTP ST(0)
physicalRuntime_0048cbcf:
    FSTP ST(0)
physicalRuntime_0048cbd1:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0048cbd5:
    FST dword ptr [ESI + 0x168]
physicalRuntime_0048cbdb:
    XOR ECX,ECX
physicalRuntime_0048cbdd:
    MOV EDI,dword ptr [ESI + 0x1f0]
physicalRuntime_0048cbe3:
    FST dword ptr [ESI + 0x16c]
physicalRuntime_0048cbe9:
    TEST EDI,EDI
physicalRuntime_0048cbeb:
    FST dword ptr [ESI + 0x170]
physicalRuntime_0048cbf1:
    FST dword ptr [ESI + 0x174]
physicalRuntime_0048cbf7:
    FST dword ptr [ESI + 0x178]
physicalRuntime_0048cbfd:
    FSTP dword ptr [ESI + 0x17c]
physicalRuntime_0048cc03:
    JLE physicalRuntime_0048cc59
physicalRuntime_0048cc05:
    LEA EAX,[ECX + ECX*0x1]
physicalRuntime_0048cc08:
    ADD EAX,EAX
physicalRuntime_0048cc0a:
    SUB EAX,ECX
physicalRuntime_0048cc0c:
    LEA EDX,[ECX + EAX*0x4]
physicalRuntime_0048cc0f:
    LEA EBX,[ECX + EDX*0x4]
physicalRuntime_0048cc12:
    ADD EBX,EBX
physicalRuntime_0048cc14:
    ADD EBX,EBX
physicalRuntime_0048cc16:
    ADD EBX,EBX
physicalRuntime_0048cc18:
    MOV dword ptr [ESP + 0x14],ECX
physicalRuntime_0048cc1c:
    MOV dword ptr [ESP + 0x8],ESI
physicalRuntime_0048cc20:
    MOV EDX,dword ptr [ESP + 0x8]
physicalRuntime_0048cc24:
    MOV EDX,dword ptr [EDX + 0x1f4]
physicalRuntime_0048cc2a:
    LEA ECX,[EBX + EDX*0x1]
physicalRuntime_0048cc2d:
    FLD dword ptr [ECX + 0x160]
physicalRuntime_0048cc33:
    FCOMP qword ptr [physicalRuntimeConstant008fa9f8]
physicalRuntime_0048cc39:
    FNSTSW AX
physicalRuntime_0048cc3b:
    SAHF
physicalRuntime_0048cc3c:
    JZ physicalRuntime_0048cda8
physicalRuntime_0048cc42:
    ADD EBX,0x1a8
physicalRuntime_0048cc48:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_0048cc4c:
    INC EAX
physicalRuntime_0048cc4d:
    MOV dword ptr [ESP + 0x14],EAX
physicalRuntime_0048cc51:
    CMP EAX,EDI
physicalRuntime_0048cc53:
    JL physicalRuntime_0048cc20
physicalRuntime_0048cc55:
    MOV ESI,dword ptr [ESP + 0x8]
physicalRuntime_0048cc59:
    TEST byte ptr [ESI + 0x10c],0x1
physicalRuntime_0048cc60:
    JZ physicalRuntime_0048cd66
physicalRuntime_0048cc66:
    MOV EBX,dword ptr [ESI + 0x230]
physicalRuntime_0048cc6c:
    TEST EBX,EBX
physicalRuntime_0048cc6e:
    JZ physicalRuntime_0048cc9c
physicalRuntime_0048cc70:
    MOV ECX,ESI
physicalRuntime_0048cc72:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_0048cc77:
    TEST EAX,EAX
physicalRuntime_0048cc79:
    JZ physicalRuntime_0048cc9c
physicalRuntime_0048cc7b:
    MOV ECX,ESI
physicalRuntime_0048cc7d:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_0048cc82:
    MOV EAX,dword ptr [EAX + 0x1a4]
physicalRuntime_0048cc88:
    TEST EAX,EAX
physicalRuntime_0048cc8a:
    JL physicalRuntime_0048cc94
physicalRuntime_0048cc8c:
    CMP EAX,dword ptr [EBX + 0x84]
physicalRuntime_0048cc92:
    JL physicalRuntime_0048cc99
physicalRuntime_0048cc94:
    MOV EAX,0xffffffff
physicalRuntime_0048cc99:
    MOV dword ptr [EBX + 0x7c],EAX
physicalRuntime_0048cc9c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930c54]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0048cca1:
    CALL physicalRuntimeDependency006df378
physicalRuntime_0048cca6:
    PUSH offset physicalRuntimeText009c81f4
physicalRuntime_0048ccab:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930c5c]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0048ccb0:
    CALL physicalRuntimeDependency007990a8
physicalRuntime_0048ccb5:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930c54]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0048ccba:
    CALL physicalRuntimeDependency006df378
physicalRuntime_0048ccbf:
    LEA EDX,[ESP + 0x15c]
physicalRuntime_0048ccc6:
    LEA EAX,[ESI + 0x94]
physicalRuntime_0048cccc:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930c5c]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0048ccd1:
    PUSH EAX
physicalRuntime_0048ccd2:
    PUSH offset physicalRuntimeText009c81f8
physicalRuntime_0048ccd7:
    PUSH EDX
physicalRuntime_0048ccd8:
    CALL physicalRuntimeDependency0079997c
physicalRuntime_0048ccdd:
    MOV EAX,dword ptr [ESP + 0x15c]
physicalRuntime_0048cce4:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930c54]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0048cce9:
    MOV dword ptr [ESI + 0x94],EAX
physicalRuntime_0048ccef:
    MOV EDX,dword ptr [ESP + 0x160]
physicalRuntime_0048ccf6:
    MOV dword ptr [ESI + 0x98],EDX
physicalRuntime_0048ccfc:
    CALL physicalRuntimeDependency006df378
physicalRuntime_0048cd01:
    LEA EDX,[ESP + 0x154]
physicalRuntime_0048cd08:
    LEA EAX,[ESI + 0x9c]
physicalRuntime_0048cd0e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930c5c]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0048cd13:
    PUSH EAX
physicalRuntime_0048cd14:
    PUSH offset physicalRuntimeText009c820c
physicalRuntime_0048cd19:
    PUSH EDX
physicalRuntime_0048cd1a:
    CALL physicalRuntimeDependency0079997c
physicalRuntime_0048cd1f:
    MOV EAX,dword ptr [ESP + 0x154]
physicalRuntime_0048cd26:
    CMP dword ptr [ESI + 0x1f0],0x0
physicalRuntime_0048cd2d:
    MOV dword ptr [ESI + 0x9c],EAX
physicalRuntime_0048cd33:
    MOV EDX,dword ptr [ESP + 0x158]
physicalRuntime_0048cd3a:
    MOV EAX,0x0
physicalRuntime_0048cd3f:
    MOV dword ptr [ESI + 0xa0],EDX
physicalRuntime_0048cd45:
    JLE physicalRuntime_0048cd57
physicalRuntime_0048cd47:
    MOV dword ptr [ESI + EAX*0x4 + 0x1fc],EAX
physicalRuntime_0048cd4e:
    INC EAX
physicalRuntime_0048cd4f:
    CMP EAX,dword ptr [ESI + 0x1f0]
physicalRuntime_0048cd55:
    JL physicalRuntime_0048cd47
physicalRuntime_0048cd57:
    ADD ESP,0x324
physicalRuntime_0048cd5d:
    POP EBX
physicalRuntime_0048cd5e:
    POP ESI
physicalRuntime_0048cd5f:
    POP EDI
physicalRuntime_0048cd60:
    MOV ESP,EBP
physicalRuntime_0048cd62:
    POP EBP
physicalRuntime_0048cd63:
    RET 0x4
physicalRuntime_0048cd66:
    MOV ECX,offset physicalRuntimeText009c7e20
physicalRuntime_0048cd6b:
    MOV EDX,0x926
physicalRuntime_0048cd70:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0048cd75:
    MOV EAX,dword ptr [ESI + 0xfc]
physicalRuntime_0048cd7b:
    TEST EAX,EAX
physicalRuntime_0048cd7d:
    JZ physicalRuntime_0048cda1
physicalRuntime_0048cd7f:
    CMP dword ptr [ESI + 0xf8],0x0
physicalRuntime_0048cd86:
    JLE physicalRuntime_0048cda1
physicalRuntime_0048cd88:
    PUSH dword ptr [ESI + 0x10c]
physicalRuntime_0048cd8e:
    PUSH EAX
physicalRuntime_0048cd8f:
    PUSH offset physicalRuntimeText009c81c4
physicalRuntime_0048cd94:
    CALL physicalRuntimeDependency00794288
physicalRuntime_0048cd99:
    ADD ESP,0xc
physicalRuntime_0048cd9c:
    JMP physicalRuntime_0048cc66
physicalRuntime_0048cda1:
    MOV EAX,offset physicalRuntimeText009bc520
physicalRuntime_0048cda6:
    JMP physicalRuntime_0048cd88
physicalRuntime_0048cda8:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_0048cdac:
    TEST byte ptr [EAX + 0x10c],0x2
physicalRuntime_0048cdb3:
    JZ physicalRuntime_0048ce3c
physicalRuntime_0048cdb9:
    XOR EAX,EAX
physicalRuntime_0048cdbb:
    MOV ESI,0xffffffff
physicalRuntime_0048cdc0:
    MOV dword ptr [ESP + 0x30],ESI
physicalRuntime_0048cdc4:
    XOR ESI,ESI
physicalRuntime_0048cdc6:
    MOV dword ptr [ESP + 0x34],ESI
physicalRuntime_0048cdca:
    MOV ESI,dword ptr [EBX + EDX*0x1 + 0x9c]
physicalRuntime_0048cdd1:
    TEST ESI,ESI
physicalRuntime_0048cdd3:
    MOV dword ptr [ESP + 0x4],ESI
physicalRuntime_0048cdd7:
    JLE physicalRuntime_0048ce3c
physicalRuntime_0048cdd9:
    MOV ESI,dword ptr [EBX + EDX*0x1 + 0xa0]
physicalRuntime_0048cde0:
    MOV dword ptr [ESP + 0xc],ESI
physicalRuntime_0048cde4:
    MOV ESI,dword ptr [ESP + 0x34]
physicalRuntime_0048cde8:
    LEA ESI,[ESI + ESI*0x1]
physicalRuntime_0048cdeb:
    ADD ESI,ESI
physicalRuntime_0048cded:
    LEA EDI,[ESI + ESI*0x1]
physicalRuntime_0048cdf0:
    ADD EDI,ESI
physicalRuntime_0048cdf2:
    MOV ESI,dword ptr [ESP + 0x34]
physicalRuntime_0048cdf6:
    MOV dword ptr [ESP],EDI
physicalRuntime_0048cdf9:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_0048cdfd:
    MOV dword ptr [ESP + 0x38],ECX
physicalRuntime_0048ce01:
    MOV ECX,dword ptr [ESP]
physicalRuntime_0048ce04:
    MOV dword ptr [ESP + 0x3c],EDX
physicalRuntime_0048ce08:
    MOV dword ptr [ESP + 0x40],EBX
physicalRuntime_0048ce0c:
    MOV EBX,dword ptr [ESP + 0xc]
physicalRuntime_0048ce10:
    MOVZX EDX,byte ptr [ECX + EBX*0x1 + 0x4]
physicalRuntime_0048ce15:
    TEST DL,0x2
physicalRuntime_0048ce18:
    JZ physicalRuntime_0048ce1f
physicalRuntime_0048ce1a:
    INC EAX
physicalRuntime_0048ce1b:
    MOV dword ptr [ESP + 0x30],ESI
physicalRuntime_0048ce1f:
    ADD ECX,0xc
physicalRuntime_0048ce22:
    INC ESI
physicalRuntime_0048ce23:
    CMP ESI,EDI
physicalRuntime_0048ce25:
    JL physicalRuntime_0048ce10
physicalRuntime_0048ce27:
    MOV ECX,dword ptr [ESP + 0x38]
physicalRuntime_0048ce2b:
    MOV EDX,dword ptr [ESP + 0x3c]
physicalRuntime_0048ce2f:
    MOV EBX,dword ptr [ESP + 0x40]
physicalRuntime_0048ce33:
    CMP EAX,0x1
physicalRuntime_0048ce36:
    JZ physicalRuntime_0048d22c
physicalRuntime_0048ce3c:
    MOV EAX,0x7f7fffff
physicalRuntime_0048ce41:
    MOV ESI,0xff7fffff
physicalRuntime_0048ce46:
    XOR EDI,EDI
physicalRuntime_0048ce48:
    MOV dword ptr [ESP + 0x1d0],EAX
physicalRuntime_0048ce4f:
    MOV dword ptr [ESP + 0x1d4],EAX
physicalRuntime_0048ce56:
    MOV dword ptr [ESP + 0x1d8],EAX
physicalRuntime_0048ce5d:
    MOV dword ptr [ESP + 0x1c4],ESI
physicalRuntime_0048ce64:
    MOV dword ptr [ESP + 0x1c8],ESI
physicalRuntime_0048ce6b:
    MOV dword ptr [ESP + 0x1cc],ESI
physicalRuntime_0048ce72:
    MOV dword ptr [ESP + 0x1b8],EAX
physicalRuntime_0048ce79:
    MOV dword ptr [ESP + 0x1bc],EAX
physicalRuntime_0048ce80:
    MOV dword ptr [ESP + 0x1c0],EAX
physicalRuntime_0048ce87:
    MOV dword ptr [ESP + 0x29c],0x7f7fffff
physicalRuntime_0048ce92:
    MOV dword ptr [ESP + 0x2a0],0x7f7fffff
physicalRuntime_0048ce9d:
    MOV dword ptr [ESP + 0x2a4],0x7f7fffff
physicalRuntime_0048cea8:
    MOV dword ptr [ESP + 0x1ac],ESI
physicalRuntime_0048ceaf:
    MOV dword ptr [ESP + 0x1b0],ESI
physicalRuntime_0048ceb6:
    MOV dword ptr [ESP + 0x1b4],ESI
physicalRuntime_0048cebd:
    MOV dword ptr [ESP + 0x2a8],0xff7fffff
physicalRuntime_0048cec8:
    MOV dword ptr [ESP + 0x2ac],0xff7fffff
physicalRuntime_0048ced3:
    MOV dword ptr [ESP + 0x2b0],0xff7fffff
physicalRuntime_0048cede:
    CMP dword ptr [EBX + EDX*0x1 + 0x8c],0x0
physicalRuntime_0048cee6:
    JLE physicalRuntime_0048d20b
physicalRuntime_0048ceec:
    FLD dword ptr [ESP + 0x29c]
physicalRuntime_0048cef3:
    LEA ESI,[EDI + EDI*0x4]
physicalRuntime_0048cef6:
    ADD ESI,ESI
physicalRuntime_0048cef8:
    FLD dword ptr [ESP + 0x2a8]
physicalRuntime_0048ceff:
    ADD ESI,ESI
physicalRuntime_0048cf01:
    SUB ESI,EDI
physicalRuntime_0048cf03:
    FLD dword ptr [ESP + 0x2a0]
physicalRuntime_0048cf0a:
    ADD ESI,ESI
physicalRuntime_0048cf0c:
    ADD ESI,ESI
physicalRuntime_0048cf0e:
    FLD dword ptr [ESP + 0x2ac]
physicalRuntime_0048cf15:
    ADD ESI,ESI
physicalRuntime_0048cf17:
    FLD dword ptr [ESP + 0x2a4]
physicalRuntime_0048cf1e:
    FLD dword ptr [ESP + 0x2b0]
physicalRuntime_0048cf25:
    FXCH ST(1)
physicalRuntime_0048cf27:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_0048cf2b:
    MOV EAX,dword ptr [EBX + EDX*0x1 + 0x90]
physicalRuntime_0048cf32:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_0048cf36:
    FLD dword ptr [ESI + EAX*0x1 + 0x60]
physicalRuntime_0048cf3a:
    FLD dword ptr [ESI + EAX*0x1]
physicalRuntime_0048cf3d:
    FSUB st(0), ST(1)
physicalRuntime_0048cf3f:
    FLD dword ptr [ESI + EAX*0x1 + 0x4]
physicalRuntime_0048cf43:
    FSUB st(0), ST(2)
physicalRuntime_0048cf45:
    FLD dword ptr [ESI + EAX*0x1 + 0x8]
physicalRuntime_0048cf49:
    FSUB st(0), ST(3)
physicalRuntime_0048cf4b:
    FXCH ST(2)
physicalRuntime_0048cf4d:
    FCOM ST(7)
physicalRuntime_0048cf4f:
    FNSTSW AX
physicalRuntime_0048cf51:
    SAHF
physicalRuntime_0048cf52:
    FCOM ST(6)
physicalRuntime_0048cf54:
    FNSTSW AX
physicalRuntime_0048cf56:
    JNC physicalRuntime_0048cf5a
physicalRuntime_0048cf58:
    FST ST(7)
physicalRuntime_0048cf5a:
    SAHF
physicalRuntime_0048cf5b:
    FXCH ST(1)
physicalRuntime_0048cf5d:
    FCOM ST(5)
physicalRuntime_0048cf5f:
    FNSTSW AX
physicalRuntime_0048cf61:
    FXCH ST(7)
physicalRuntime_0048cf63:
    FST dword ptr [ESP + 0x29c]
physicalRuntime_0048cf6a:
    FXCH ST(6)
physicalRuntime_0048cf6c:
    JA physicalRuntime_0048cf70
physicalRuntime_0048cf6e:
    FST ST(1)
physicalRuntime_0048cf70:
    FSTP ST(0)
physicalRuntime_0048cf72:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_0048cf76:
    SAHF
physicalRuntime_0048cf77:
    FXCH ST(6)
physicalRuntime_0048cf79:
    FCOM ST(3)
physicalRuntime_0048cf7b:
    FNSTSW AX
physicalRuntime_0048cf7d:
    FXCH ST(6)
physicalRuntime_0048cf7f:
    FSTP dword ptr [ESP + 0x2a8]
physicalRuntime_0048cf86:
    FXCH ST(5)
physicalRuntime_0048cf88:
    JNC physicalRuntime_0048cf8c
physicalRuntime_0048cf8a:
    FST ST(3)
physicalRuntime_0048cf8c:
    FXCH ST(3)
physicalRuntime_0048cf8e:
    FST dword ptr [ESP + 0x2a0]
physicalRuntime_0048cf95:
    SAHF
physicalRuntime_0048cf96:
    FXCH ST(2)
physicalRuntime_0048cf98:
    JA physicalRuntime_0048cf9c
physicalRuntime_0048cf9a:
    FST ST(3)
physicalRuntime_0048cf9c:
    FSTP ST(0)
physicalRuntime_0048cf9e:
    FXCH ST(2)
physicalRuntime_0048cfa0:
    FST dword ptr [ESP + 0x20]
physicalRuntime_0048cfa4:
    FSTP dword ptr [ESP + 0x2ac]
physicalRuntime_0048cfab:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_0048cfaf:
    FCOM ST(4)
physicalRuntime_0048cfb1:
    FNSTSW AX
physicalRuntime_0048cfb3:
    SAHF
physicalRuntime_0048cfb4:
    FXCH ST(4)
physicalRuntime_0048cfb6:
    JBE physicalRuntime_0048cfba
physicalRuntime_0048cfb8:
    FST ST(4)
physicalRuntime_0048cfba:
    FXCH ST(4)
physicalRuntime_0048cfbc:
    FST dword ptr [ESP + 0x2a4]
physicalRuntime_0048cfc3:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_0048cfc7:
    FCOM ST(5)
physicalRuntime_0048cfc9:
    FNSTSW AX
physicalRuntime_0048cfcb:
    SAHF
physicalRuntime_0048cfcc:
    JC physicalRuntime_0048cfd0
physicalRuntime_0048cfce:
    FST ST(5)
physicalRuntime_0048cfd0:
    FSTP ST(0)
physicalRuntime_0048cfd2:
    FXCH ST(4)
physicalRuntime_0048cfd4:
    FST dword ptr [ESP + 0x28]
physicalRuntime_0048cfd8:
    FSTP dword ptr [ESP + 0x2b0]
physicalRuntime_0048cfdf:
    MOV EAX,dword ptr [EBX + EDX*0x1 + 0x90]
physicalRuntime_0048cfe6:
    FLD dword ptr [ESI + EAX*0x1 + 0xc]
physicalRuntime_0048cfea:
    FSUB st(0), ST(2)
physicalRuntime_0048cfec:
    FLD dword ptr [ESI + EAX*0x1 + 0x10]
physicalRuntime_0048cff0:
    FSUB st(0), ST(3)
physicalRuntime_0048cff2:
    FSTP dword ptr [ESP + 0x24]
physicalRuntime_0048cff6:
    FLD dword ptr [ESI + EAX*0x1 + 0x14]
physicalRuntime_0048cffa:
    FSUB st(0), ST(3)
physicalRuntime_0048cffc:
    FXCH ST(1)
physicalRuntime_0048cffe:
    FCOM ST(4)
physicalRuntime_0048d000:
    FNSTSW AX
physicalRuntime_0048d002:
    SAHF
physicalRuntime_0048d003:
    JNC physicalRuntime_0048d007
physicalRuntime_0048d005:
    FST ST(4)
physicalRuntime_0048d007:
    FXCH ST(4)
physicalRuntime_0048d009:
    FST dword ptr [ESP + 0x29c]
physicalRuntime_0048d010:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0048d014:
    FCOM ST(5)
physicalRuntime_0048d016:
    FNSTSW AX
physicalRuntime_0048d018:
    SAHF
physicalRuntime_0048d019:
    JC physicalRuntime_0048d01d
physicalRuntime_0048d01b:
    FST ST(5)
physicalRuntime_0048d01d:
    FSTP ST(0)
physicalRuntime_0048d01f:
    FXCH ST(4)
physicalRuntime_0048d021:
    FST dword ptr [ESP + 0x2a8]
physicalRuntime_0048d028:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0048d02c:
    FCOM ST(3)
physicalRuntime_0048d02e:
    FNSTSW AX
physicalRuntime_0048d030:
    SAHF
physicalRuntime_0048d031:
    JNC physicalRuntime_0048d035
physicalRuntime_0048d033:
    FST ST(3)
physicalRuntime_0048d035:
    FXCH ST(3)
physicalRuntime_0048d037:
    FST dword ptr [ESP + 0x2a0]
physicalRuntime_0048d03e:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0048d042:
    FCOM ST(4)
physicalRuntime_0048d044:
    FNSTSW AX
physicalRuntime_0048d046:
    SAHF
physicalRuntime_0048d047:
    JC physicalRuntime_0048d04b
physicalRuntime_0048d049:
    FST ST(4)
physicalRuntime_0048d04b:
    FSTP ST(0)
physicalRuntime_0048d04d:
    FXCH ST(2)
physicalRuntime_0048d04f:
    FCOM ST(6)
physicalRuntime_0048d051:
    FNSTSW AX
physicalRuntime_0048d053:
    SAHF
physicalRuntime_0048d054:
    FXCH ST(3)
physicalRuntime_0048d056:
    FST dword ptr [ESP + 0x24]
physicalRuntime_0048d05a:
    FSTP dword ptr [ESP + 0x2ac]
physicalRuntime_0048d061:
    FXCH ST(2)
physicalRuntime_0048d063:
    JNC physicalRuntime_0048d067
physicalRuntime_0048d065:
    FST ST(5)
physicalRuntime_0048d067:
    FXCH ST(5)
physicalRuntime_0048d069:
    FST dword ptr [ESP + 0x2a4]
physicalRuntime_0048d070:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0048d074:
    FCOM ST(6)
physicalRuntime_0048d076:
    FNSTSW AX
physicalRuntime_0048d078:
    SAHF
physicalRuntime_0048d079:
    JC physicalRuntime_0048d07d
physicalRuntime_0048d07b:
    FST ST(6)
physicalRuntime_0048d07d:
    FSTP ST(0)
physicalRuntime_0048d07f:
    FXCH ST(5)
physicalRuntime_0048d081:
    FST dword ptr [ESP + 0x2b0]
physicalRuntime_0048d088:
    MOV EAX,dword ptr [EBX + EDX*0x1 + 0x90]
physicalRuntime_0048d08f:
    FLD dword ptr [ESI + EAX*0x1]
physicalRuntime_0048d092:
    FADD st(0), ST(4)
physicalRuntime_0048d094:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0048d098:
    FLD dword ptr [ESI + EAX*0x1 + 0x4]
physicalRuntime_0048d09c:
    FADD st(0), ST(4)
physicalRuntime_0048d09e:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_0048d0a2:
    FLD dword ptr [ESI + EAX*0x1 + 0x8]
physicalRuntime_0048d0a6:
    FADD st(0), ST(4)
physicalRuntime_0048d0a8:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0048d0ac:
    FCOM ST(6)
physicalRuntime_0048d0ae:
    FNSTSW AX
physicalRuntime_0048d0b0:
    SAHF
physicalRuntime_0048d0b1:
    JNC physicalRuntime_0048d0b5
physicalRuntime_0048d0b3:
    FST ST(6)
physicalRuntime_0048d0b5:
    FCOM ST(4)
physicalRuntime_0048d0b7:
    FNSTSW AX
physicalRuntime_0048d0b9:
    SAHF
physicalRuntime_0048d0ba:
    FXCH ST(6)
physicalRuntime_0048d0bc:
    FST dword ptr [ESP + 0x29c]
physicalRuntime_0048d0c3:
    FXCH ST(4)
physicalRuntime_0048d0c5:
    JA physicalRuntime_0048d0c9
physicalRuntime_0048d0c7:
    FST ST(6)
physicalRuntime_0048d0c9:
    FSTP ST(0)
physicalRuntime_0048d0cb:
    FXCH ST(5)
physicalRuntime_0048d0cd:
    FST dword ptr [ESP + 0x28]
physicalRuntime_0048d0d1:
    FSTP dword ptr [ESP + 0x2a8]
physicalRuntime_0048d0d8:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0048d0dc:
    FCOM ST(2)
physicalRuntime_0048d0de:
    FNSTSW AX
physicalRuntime_0048d0e0:
    SAHF
physicalRuntime_0048d0e1:
    JNC physicalRuntime_0048d0e5
physicalRuntime_0048d0e3:
    FST ST(2)
physicalRuntime_0048d0e5:
    FXCH ST(2)
physicalRuntime_0048d0e7:
    FST dword ptr [ESP + 0x2a0]
physicalRuntime_0048d0ee:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0048d0f2:
    FCOM ST(3)
physicalRuntime_0048d0f4:
    FNSTSW AX
physicalRuntime_0048d0f6:
    SAHF
physicalRuntime_0048d0f7:
    JC physicalRuntime_0048d0fb
physicalRuntime_0048d0f9:
    FST ST(3)
physicalRuntime_0048d0fb:
    FSTP ST(0)
physicalRuntime_0048d0fd:
    FXCH ST(5)
physicalRuntime_0048d0ff:
    FCOM ST(6)
physicalRuntime_0048d101:
    FNSTSW AX
physicalRuntime_0048d103:
    SAHF
physicalRuntime_0048d104:
    FXCH ST(2)
physicalRuntime_0048d106:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_0048d10a:
    FXCH ST(2)
physicalRuntime_0048d10c:
    FCOM ST(1)
physicalRuntime_0048d10e:
    FNSTSW AX
physicalRuntime_0048d110:
    FXCH ST(2)
physicalRuntime_0048d112:
    FSTP dword ptr [ESP + 0x2ac]
physicalRuntime_0048d119:
    FXCH ST(1)
physicalRuntime_0048d11b:
    JNC physicalRuntime_0048d11f
physicalRuntime_0048d11d:
    FST ST(5)
physicalRuntime_0048d11f:
    FXCH ST(5)
physicalRuntime_0048d121:
    FST dword ptr [ESP + 0x2a4]
physicalRuntime_0048d128:
    SAHF
physicalRuntime_0048d129:
    FXCH ST(1)
physicalRuntime_0048d12b:
    JA physicalRuntime_0048d12f
physicalRuntime_0048d12d:
    FST ST(5)
physicalRuntime_0048d12f:
    FSTP ST(0)
physicalRuntime_0048d131:
    FXCH ST(4)
physicalRuntime_0048d133:
    FST dword ptr [ESP + 0x2b0]
physicalRuntime_0048d13a:
    MOV EAX,dword ptr [EBX + EDX*0x1 + 0x90]
physicalRuntime_0048d141:
    FLD dword ptr [ESI + EAX*0x1 + 0xc]
physicalRuntime_0048d145:
    FADD st(0), ST(3)
physicalRuntime_0048d147:
    FLD dword ptr [ESI + EAX*0x1 + 0x10]
physicalRuntime_0048d14b:
    FADD st(0), ST(4)
physicalRuntime_0048d14d:
    FXCH ST(4)
physicalRuntime_0048d14f:
    FADD dword ptr [ESI + EAX*0x1 + 0x14]
physicalRuntime_0048d153:
    FXCH ST(1)
physicalRuntime_0048d155:
    FCOM ST(3)
physicalRuntime_0048d157:
    FNSTSW AX
physicalRuntime_0048d159:
    SAHF
physicalRuntime_0048d15a:
    JNC physicalRuntime_0048d15e
physicalRuntime_0048d15c:
    FST ST(3)
physicalRuntime_0048d15e:
    ADD ESI,0x98
physicalRuntime_0048d164:
    INC EDI
physicalRuntime_0048d165:
    FXCH ST(3)
physicalRuntime_0048d167:
    FST dword ptr [ESP + 0x29c]
physicalRuntime_0048d16e:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0048d172:
    FCOM ST(4)
physicalRuntime_0048d174:
    FNSTSW AX
physicalRuntime_0048d176:
    SAHF
physicalRuntime_0048d177:
    FXCH ST(5)
physicalRuntime_0048d179:
    FCOM ST(6)
physicalRuntime_0048d17b:
    FNSTSW AX
physicalRuntime_0048d17d:
    FXCH ST(5)
physicalRuntime_0048d17f:
    JC physicalRuntime_0048d183
physicalRuntime_0048d181:
    FST ST(4)
physicalRuntime_0048d183:
    FSTP ST(0)
physicalRuntime_0048d185:
    SAHF
physicalRuntime_0048d186:
    FXCH ST(3)
physicalRuntime_0048d188:
    FST dword ptr [ESP + 0x2a8]
physicalRuntime_0048d18f:
    FXCH ST(4)
physicalRuntime_0048d191:
    JNC physicalRuntime_0048d195
physicalRuntime_0048d193:
    FST ST(5)
physicalRuntime_0048d195:
    FXCH ST(5)
physicalRuntime_0048d197:
    FST dword ptr [ESP + 0x2a0]
physicalRuntime_0048d19e:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0048d1a2:
    FCOM ST(6)
physicalRuntime_0048d1a4:
    FNSTSW AX
physicalRuntime_0048d1a6:
    SAHF
physicalRuntime_0048d1a7:
    FXCH ST(2)
physicalRuntime_0048d1a9:
    FCOM ST(7)
physicalRuntime_0048d1ab:
    FNSTSW AX
physicalRuntime_0048d1ad:
    FXCH ST(2)
physicalRuntime_0048d1af:
    JC physicalRuntime_0048d1b3
physicalRuntime_0048d1b1:
    FST ST(6)
physicalRuntime_0048d1b3:
    FSTP ST(0)
physicalRuntime_0048d1b5:
    SAHF
physicalRuntime_0048d1b6:
    FXCH ST(1)
physicalRuntime_0048d1b8:
    FCOM ST(2)
physicalRuntime_0048d1ba:
    FNSTSW AX
physicalRuntime_0048d1bc:
    FXCH ST(5)
physicalRuntime_0048d1be:
    FST dword ptr [ESP + 0x2ac]
physicalRuntime_0048d1c5:
    FXCH ST(5)
physicalRuntime_0048d1c7:
    JNC physicalRuntime_0048d1cb
physicalRuntime_0048d1c9:
    FST ST(6)
physicalRuntime_0048d1cb:
    FXCH ST(6)
physicalRuntime_0048d1cd:
    FST dword ptr [ESP + 0x2a4]
physicalRuntime_0048d1d4:
    SAHF
physicalRuntime_0048d1d5:
    FXCH ST(6)
physicalRuntime_0048d1d7:
    JBE physicalRuntime_0048d1db
physicalRuntime_0048d1d9:
    FST ST(2)
physicalRuntime_0048d1db:
    FSTP ST(0)
physicalRuntime_0048d1dd:
    FXCH ST(1)
physicalRuntime_0048d1df:
    FST dword ptr [ESP + 0x2b0]
physicalRuntime_0048d1e6:
    CMP EDI,dword ptr [EBX + EDX*0x1 + 0x8c]
physicalRuntime_0048d1ed:
    FXCH ST(5)
physicalRuntime_0048d1ef:
    FXCH ST(1)
physicalRuntime_0048d1f1:
    FXCH ST(3)
physicalRuntime_0048d1f3:
    FXCH ST(4)
physicalRuntime_0048d1f5:
    FXCH ST(2)
physicalRuntime_0048d1f7:
    FXCH ST(5)
physicalRuntime_0048d1f9:
    JL physicalRuntime_0048cf25
physicalRuntime_0048d1ff:
    FSTP ST(0)
physicalRuntime_0048d201:
    FSTP ST(0)
physicalRuntime_0048d203:
    FSTP ST(1)
physicalRuntime_0048d205:
    FSTP ST(2)
physicalRuntime_0048d207:
    FSTP ST(1)
physicalRuntime_0048d209:
    FSTP ST(0)
physicalRuntime_0048d20b:
    ADD ECX,0x100
physicalRuntime_0048d211:
    LEA EDX,[ESP + 0x29c]
physicalRuntime_0048d218:
    CALL physicalRuntimeDependency0048a548
physicalRuntime_0048d21d:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_0048d221:
    MOV EDI,dword ptr [EAX + 0x1f0]
physicalRuntime_0048d227:
    JMP physicalRuntime_0048cc42
physicalRuntime_0048d22c:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_0048d230:
    LEA ESI,[EAX + EAX*0x4]
physicalRuntime_0048d233:
    ADD ESI,ESI
physicalRuntime_0048d235:
    ADD ESI,ESI
physicalRuntime_0048d237:
    SUB ESI,EAX
physicalRuntime_0048d239:
    ADD ESI,ESI
physicalRuntime_0048d23b:
    ADD ESI,ESI
physicalRuntime_0048d23d:
    ADD ESI,ESI
physicalRuntime_0048d23f:
    ADD ECX,0x100
physicalRuntime_0048d245:
    ADD ESI,dword ptr [EBX + EDX*0x1 + 0x90]
physicalRuntime_0048d24c:
    MOV EDI,ECX
physicalRuntime_0048d24e:
    MOV ECX,0x98
physicalRuntime_0048d253:
    MOV EAX,ECX
physicalRuntime_0048d255:
    SHR ECX,0x2
physicalRuntime_0048d258:
    rep movsd
physicalRuntime_0048d25a:
    MOV ECX,EAX
physicalRuntime_0048d25c:
    AND ECX,0x3
physicalRuntime_0048d25f:
    rep movsb
physicalRuntime_0048d261:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_0048d265:
    MOV EDI,dword ptr [EAX + 0x1f0]
physicalRuntime_0048d26b:
    JMP physicalRuntime_0048cc42
physicalRuntime_0048d270:
    MOV ECX,offset physicalRuntimeText009c7e20
physicalRuntime_0048d275:
    MOV EDX,0x8d4
physicalRuntime_0048d27a:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0048d27f:
    PUSH dword ptr [ESI + 0x1f0]
physicalRuntime_0048d285:
    PUSH dword ptr [ESI + 0x22c]
physicalRuntime_0048d28b:
    PUSH offset physicalRuntimeText009c8198
physicalRuntime_0048d290:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0048d295:
    ADD ESP,0xc
physicalRuntime_0048d298:
    JMP physicalRuntime_0048b650
physicalRuntime_0048d29d:
    MOV ECX,offset physicalRuntimeText009c7e20
physicalRuntime_0048d2a2:
    MOV EDX,0x8ae
physicalRuntime_0048d2a7:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0048d2ac:
    MOV EDX,dword ptr [ESP + 0x4]
physicalRuntime_0048d2b0:
    PUSH dword ptr [EDI + EDX*0x1 + 0x8c]
physicalRuntime_0048d2b7:
    PUSH dword ptr [EDI + EDX*0x1 + 0x9c]
physicalRuntime_0048d2be:
    PUSH offset physicalRuntimeText009c8174
physicalRuntime_0048d2c3:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0048d2c8:
    ADD ESP,0xc
physicalRuntime_0048d2cb:
    JMP physicalRuntime_0048afcb
physicalRuntime_0048d2d0:
    MOV EDX,dword ptr [ESI + 0x1f0]
physicalRuntime_0048d2d6:
    TEST EDX,EDX
physicalRuntime_0048d2d8:
    JZ physicalRuntime_0048d2f1
physicalRuntime_0048d2da:
    XOR EAX,EAX
physicalRuntime_0048d2dc:
    MOV EDX,dword ptr [ESI + 0x1f0]
physicalRuntime_0048d2e2:
    MOV dword ptr [ESI + 0x22c],0x0
physicalRuntime_0048d2ec:
    JMP physicalRuntime_0048af4d
physicalRuntime_0048d2f1:
    MOV EAX,dword ptr [ESI + 0x22c]
physicalRuntime_0048d2f7:
    JMP physicalRuntime_0048af4d
physicalRuntime_0048d2fc:
    FSTP ST(0)
physicalRuntime_0048d2fe:
    MOV dword ptr [ESI + 0x224],EDI
physicalRuntime_0048d304:
    JMP physicalRuntime_0048af32
physicalRuntime_0048d309:
    FSTP ST(2)
physicalRuntime_0048d30b:
    JMP physicalRuntime_0048af1b
physicalRuntime_0048d310:
    FSTP ST(1)
physicalRuntime_0048d312:
    JMP physicalRuntime_0048cbd5
