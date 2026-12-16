//Complete original0046f868; recovery\native\output\garage_physical_runtime_tails\function_0046f868.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046f868:
    PUSH EDI
physicalRuntime_0046f869:
    PUSH ESI
physicalRuntime_0046f86a:
    PUSH EBX
physicalRuntime_0046f86b:
    SUB ESP,0x5c
physicalRuntime_0046f86e:
    MOV EBX,ECX
physicalRuntime_0046f870:
    MOV ECX,dword ptr [ESP + 0x6c]
physicalRuntime_0046f874:
    XOR EDI,EDI
physicalRuntime_0046f876:
    MOV ESI,dword ptr [EBX + 0x8c]
physicalRuntime_0046f87c:
    TEST ESI,ESI
physicalRuntime_0046f87e:
    JLE physicalRuntime_0046fbc6
physicalRuntime_0046f884:
    LEA EDX,[EDI + EDI*0x1]
physicalRuntime_0046f887:
    ADD EDX,EDX
physicalRuntime_0046f889:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_0046f88c:
    ADD EAX,EDX
physicalRuntime_0046f88e:
    LEA EDX,[EDI + EDI*0x4]
physicalRuntime_0046f891:
    ADD EDX,EDX
physicalRuntime_0046f893:
    ADD EDX,EDX
physicalRuntime_0046f895:
    SUB EDX,EDI
physicalRuntime_0046f897:
    ADD EDX,EDX
physicalRuntime_0046f899:
    ADD EDX,EDX
physicalRuntime_0046f89b:
    ADD EDX,EDX
physicalRuntime_0046f89d:
    MOV dword ptr [ESP + 0x48],EBP
physicalRuntime_0046f8a1:
    MOV EBP,dword ptr [EBX + 0xa0]
physicalRuntime_0046f8a7:
    MOVZX EBP,byte ptr [EAX + EBP*0x1 + 0x4]
physicalRuntime_0046f8ac:
    TEST dword ptr [ESP + 0x70],EBP
physicalRuntime_0046f8b0:
    JZ physicalRuntime_0046fbb0
physicalRuntime_0046f8b6:
    MOV dword ptr [ESP + 0x4c],EDI
physicalRuntime_0046f8ba:
    MOV EBP,dword ptr [EBX + 0x90]
physicalRuntime_0046f8c0:
    MOV dword ptr [ESP + 0x50],EAX
physicalRuntime_0046f8c4:
    FLD dword ptr [ECX]
physicalRuntime_0046f8c6:
    FMUL dword ptr [EDX + EBP*0x1]
physicalRuntime_0046f8c9:
    FADD dword ptr [ECX + 0x24]
physicalRuntime_0046f8cc:
    FLD dword ptr [ECX + 0xc]
physicalRuntime_0046f8cf:
    FMUL dword ptr [EDX + EBP*0x1 + 0x4]
physicalRuntime_0046f8d3:
    FADDP ST(1), ST(0)
physicalRuntime_0046f8d5:
    FLD dword ptr [ECX + 0x18]
physicalRuntime_0046f8d8:
    FMUL dword ptr [EDX + EBP*0x1 + 0x8]
physicalRuntime_0046f8dc:
    FADDP ST(1), ST(0)
physicalRuntime_0046f8de:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_0046f8e2:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_0046f8e5:
    FMUL dword ptr [EDX + EBP*0x1]
physicalRuntime_0046f8e8:
    FADD dword ptr [ECX + 0x28]
physicalRuntime_0046f8eb:
    FLD dword ptr [ECX + 0x10]
physicalRuntime_0046f8ee:
    FMUL dword ptr [EDX + EBP*0x1 + 0x4]
physicalRuntime_0046f8f2:
    FADDP ST(1), ST(0)
physicalRuntime_0046f8f4:
    FLD dword ptr [ECX + 0x1c]
physicalRuntime_0046f8f7:
    FMUL dword ptr [EDX + EBP*0x1 + 0x8]
physicalRuntime_0046f8fb:
    FADDP ST(1), ST(0)
physicalRuntime_0046f8fd:
    FSTP dword ptr [ESP + 0x34]
physicalRuntime_0046f901:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_0046f904:
    FMUL dword ptr [EDX + EBP*0x1]
physicalRuntime_0046f907:
    FADD dword ptr [ECX + 0x2c]
physicalRuntime_0046f90a:
    FLD dword ptr [ECX + 0x14]
physicalRuntime_0046f90d:
    FMUL dword ptr [EDX + EBP*0x1 + 0x4]
physicalRuntime_0046f911:
    FADDP ST(1), ST(0)
physicalRuntime_0046f913:
    FLD dword ptr [ECX + 0x20]
physicalRuntime_0046f916:
    FMUL dword ptr [EDX + EBP*0x1 + 0x8]
physicalRuntime_0046f91a:
    FADDP ST(1), ST(0)
physicalRuntime_0046f91c:
    FSTP dword ptr [ESP + 0x38]
physicalRuntime_0046f920:
    MOV ESI,dword ptr [ESP + 0x30]
physicalRuntime_0046f924:
    MOV dword ptr [EDX + EBP*0x1 + 0x24],ESI
physicalRuntime_0046f928:
    MOV EDI,dword ptr [ESP + 0x34]
physicalRuntime_0046f92c:
    MOV dword ptr [EDX + EBP*0x1 + 0x28],EDI
physicalRuntime_0046f930:
    MOV EAX,dword ptr [ESP + 0x38]
physicalRuntime_0046f934:
    MOV dword ptr [EDX + EBP*0x1 + 0x2c],EAX
physicalRuntime_0046f938:
    MOV dword ptr [EDX + EBP*0x1 + 0x8c],ESI
physicalRuntime_0046f93f:
    MOV dword ptr [EDX + EBP*0x1 + 0x90],EDI
physicalRuntime_0046f946:
    MOV dword ptr [EDX + EBP*0x1 + 0x94],EAX
physicalRuntime_0046f94d:
    MOV dword ptr [EDX + EBP*0x1 + 0x80],ESI
physicalRuntime_0046f954:
    MOV dword ptr [EDX + EBP*0x1 + 0x84],EDI
physicalRuntime_0046f95b:
    MOV dword ptr [EDX + EBP*0x1 + 0x88],EAX
physicalRuntime_0046f962:
    MOV EDI,dword ptr [ESP + 0x4c]
physicalRuntime_0046f966:
    FLD dword ptr [ECX]
physicalRuntime_0046f968:
    FMUL dword ptr [EDX + EBP*0x1 + 0xc]
physicalRuntime_0046f96c:
    FADD dword ptr [ECX + 0x24]
physicalRuntime_0046f96f:
    FLD dword ptr [ECX + 0xc]
physicalRuntime_0046f972:
    FMUL dword ptr [EDX + EBP*0x1 + 0x10]
physicalRuntime_0046f976:
    FADDP ST(1), ST(0)
physicalRuntime_0046f978:
    FLD dword ptr [ECX + 0x18]
physicalRuntime_0046f97b:
    FMUL dword ptr [EDX + EBP*0x1 + 0x14]
physicalRuntime_0046f97f:
    FADDP ST(1), ST(0)
physicalRuntime_0046f981:
    FST dword ptr [ESP + 0x3c]
physicalRuntime_0046f985:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_0046f988:
    FMUL dword ptr [EDX + EBP*0x1 + 0xc]
physicalRuntime_0046f98c:
    FADD dword ptr [ECX + 0x28]
physicalRuntime_0046f98f:
    FLD dword ptr [ECX + 0x10]
physicalRuntime_0046f992:
    FMUL dword ptr [EDX + EBP*0x1 + 0x10]
physicalRuntime_0046f996:
    FADDP ST(1), ST(0)
physicalRuntime_0046f998:
    FLD dword ptr [ECX + 0x1c]
physicalRuntime_0046f99b:
    FMUL dword ptr [EDX + EBP*0x1 + 0x14]
physicalRuntime_0046f99f:
    FADDP ST(1), ST(0)
physicalRuntime_0046f9a1:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_0046f9a5:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_0046f9a8:
    FMUL dword ptr [EDX + EBP*0x1 + 0xc]
physicalRuntime_0046f9ac:
    FADD dword ptr [ECX + 0x2c]
physicalRuntime_0046f9af:
    FLD dword ptr [ECX + 0x14]
physicalRuntime_0046f9b2:
    FMUL dword ptr [EDX + EBP*0x1 + 0x10]
physicalRuntime_0046f9b6:
    FADDP ST(1), ST(0)
physicalRuntime_0046f9b8:
    FLD dword ptr [ECX + 0x20]
physicalRuntime_0046f9bb:
    FMUL dword ptr [EDX + EBP*0x1 + 0x14]
physicalRuntime_0046f9bf:
    FADDP ST(1), ST(0)
physicalRuntime_0046f9c1:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_0046f9c5:
    MOV EAX,dword ptr [ESP + 0x3c]
physicalRuntime_0046f9c9:
    MOV dword ptr [EDX + EBP*0x1 + 0x30],EAX
physicalRuntime_0046f9cd:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_0046f9d1:
    MOV EAX,dword ptr [ESP + 0x40]
physicalRuntime_0046f9d5:
    MOV dword ptr [EDX + EBP*0x1 + 0x34],EAX
physicalRuntime_0046f9d9:
    MOV EAX,dword ptr [ESP + 0x44]
physicalRuntime_0046f9dd:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_0046f9e1:
    MOV dword ptr [EDX + EBP*0x1 + 0x38],EAX
physicalRuntime_0046f9e5:
    FXCH ST(2)
physicalRuntime_0046f9e7:
    FSUB dword ptr [EDX + EBP*0x1 + 0x24]
physicalRuntime_0046f9eb:
    FXCH ST(1)
physicalRuntime_0046f9ed:
    FSUB dword ptr [EDX + EBP*0x1 + 0x28]
physicalRuntime_0046f9f1:
    FXCH ST(2)
physicalRuntime_0046f9f3:
    FSUB dword ptr [EDX + EBP*0x1 + 0x2c]
physicalRuntime_0046f9f7:
    FXCH ST(1)
physicalRuntime_0046f9f9:
    FSTP dword ptr [EDX + EBP*0x1 + 0x3c]
physicalRuntime_0046f9fd:
    FXCH ST(1)
physicalRuntime_0046f9ff:
    FSTP dword ptr [EDX + EBP*0x1 + 0x40]
physicalRuntime_0046fa03:
    FSTP dword ptr [EDX + EBP*0x1 + 0x44]
physicalRuntime_0046fa07:
    FLD dword ptr [ECX]
physicalRuntime_0046fa09:
    FMUL dword ptr [EDX + EBP*0x1 + 0x18]
physicalRuntime_0046fa0d:
    FLD dword ptr [ECX + 0xc]
physicalRuntime_0046fa10:
    FMUL dword ptr [EDX + EBP*0x1 + 0x1c]
physicalRuntime_0046fa14:
    FADDP ST(1), ST(0)
physicalRuntime_0046fa16:
    FLD dword ptr [ECX + 0x18]
physicalRuntime_0046fa19:
    FMUL dword ptr [EDX + EBP*0x1 + 0x20]
physicalRuntime_0046fa1d:
    FADDP ST(1), ST(0)
physicalRuntime_0046fa1f:
    FST dword ptr [ESP + 0x24]
physicalRuntime_0046fa23:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_0046fa26:
    FMUL dword ptr [EDX + EBP*0x1 + 0x18]
physicalRuntime_0046fa2a:
    FLD dword ptr [ECX + 0x10]
physicalRuntime_0046fa2d:
    FMUL dword ptr [EDX + EBP*0x1 + 0x1c]
physicalRuntime_0046fa31:
    FADDP ST(1), ST(0)
physicalRuntime_0046fa33:
    FLD dword ptr [ECX + 0x1c]
physicalRuntime_0046fa36:
    FMUL dword ptr [EDX + EBP*0x1 + 0x20]
physicalRuntime_0046fa3a:
    FADDP ST(1), ST(0)
physicalRuntime_0046fa3c:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_0046fa40:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_0046fa43:
    FMUL dword ptr [EDX + EBP*0x1 + 0x18]
physicalRuntime_0046fa47:
    FLD dword ptr [ECX + 0x14]
physicalRuntime_0046fa4a:
    FMUL dword ptr [EDX + EBP*0x1 + 0x1c]
physicalRuntime_0046fa4e:
    FADDP ST(1), ST(0)
physicalRuntime_0046fa50:
    FLD dword ptr [ECX + 0x20]
physicalRuntime_0046fa53:
    FMUL dword ptr [EDX + EBP*0x1 + 0x20]
physicalRuntime_0046fa57:
    FADDP ST(1), ST(0)
physicalRuntime_0046fa59:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_0046fa5d:
    MOV EAX,dword ptr [ESP + 0x24]
physicalRuntime_0046fa61:
    MOV dword ptr [EDX + EBP*0x1 + 0x48],EAX
physicalRuntime_0046fa65:
    MOV EAX,dword ptr [ESP + 0x28]
physicalRuntime_0046fa69:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0046fa6d:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_0046fa71:
    MOV dword ptr [EDX + EBP*0x1 + 0x4c],EAX
physicalRuntime_0046fa75:
    MOV EAX,dword ptr [ESP + 0x2c]
physicalRuntime_0046fa79:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_0046fa7d:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_0046fa81:
    MOV dword ptr [EDX + EBP*0x1 + 0x50],EAX
physicalRuntime_0046fa85:
    FLD dword ptr [EDX + EBP*0x1 + 0x3c]
physicalRuntime_0046fa89:
    FDIV dword ptr [EDX + EBP*0x1 + 0x6c]
physicalRuntime_0046fa8d:
    FLD dword ptr [EDX + EBP*0x1 + 0x40]
physicalRuntime_0046fa91:
    FDIV dword ptr [EDX + EBP*0x1 + 0x6c]
physicalRuntime_0046fa95:
    FLD dword ptr [EDX + EBP*0x1 + 0x44]
physicalRuntime_0046fa99:
    FDIV dword ptr [EDX + EBP*0x1 + 0x6c]
physicalRuntime_0046fa9d:
    FXCH ST(2)
physicalRuntime_0046fa9f:
    FSTP dword ptr [EDX + EBP*0x1 + 0x54]
physicalRuntime_0046faa3:
    FSTP dword ptr [EDX + EBP*0x1 + 0x58]
physicalRuntime_0046faa7:
    FSTP dword ptr [EDX + EBP*0x1 + 0x5c]
physicalRuntime_0046faab:
    FLD dword ptr [EDX + EBP*0x1 + 0x30]
physicalRuntime_0046faaf:
    FLD dword ptr [EDX + EBP*0x1 + 0x80]
physicalRuntime_0046fab6:
    FCOM ST(1)
physicalRuntime_0046fab8:
    FNSTSW AX
physicalRuntime_0046faba:
    SAHF
physicalRuntime_0046fabb:
    JA physicalRuntime_0046fabf
physicalRuntime_0046fabd:
    FST ST(1)
physicalRuntime_0046fabf:
    FSTP ST(0)
physicalRuntime_0046fac1:
    FLD dword ptr [EDX + EBP*0x1 + 0x30]
physicalRuntime_0046fac5:
    FLD dword ptr [EDX + EBP*0x1 + 0x8c]
physicalRuntime_0046facc:
    FCOM ST(1)
physicalRuntime_0046face:
    FNSTSW AX
physicalRuntime_0046fad0:
    SAHF
physicalRuntime_0046fad1:
    JC physicalRuntime_0046fad5
physicalRuntime_0046fad3:
    FST ST(1)
physicalRuntime_0046fad5:
    FSTP ST(0)
physicalRuntime_0046fad7:
    FLD dword ptr [EDX + EBP*0x1 + 0x34]
physicalRuntime_0046fadb:
    FLD dword ptr [EDX + EBP*0x1 + 0x84]
physicalRuntime_0046fae2:
    FCOM ST(1)
physicalRuntime_0046fae4:
    FNSTSW AX
physicalRuntime_0046fae6:
    SAHF
physicalRuntime_0046fae7:
    JA physicalRuntime_0046faeb
physicalRuntime_0046fae9:
    FST ST(1)
physicalRuntime_0046faeb:
    FSTP ST(0)
physicalRuntime_0046faed:
    FLD dword ptr [EDX + EBP*0x1 + 0x34]
physicalRuntime_0046faf1:
    FLD dword ptr [EDX + EBP*0x1 + 0x90]
physicalRuntime_0046faf8:
    FCOM ST(1)
physicalRuntime_0046fafa:
    FNSTSW AX
physicalRuntime_0046fafc:
    SAHF
physicalRuntime_0046fafd:
    JC physicalRuntime_0046fb01
physicalRuntime_0046faff:
    FST ST(1)
physicalRuntime_0046fb01:
    FSTP ST(0)
physicalRuntime_0046fb03:
    FLD dword ptr [EDX + EBP*0x1 + 0x88]
physicalRuntime_0046fb0a:
    FLD dword ptr [EDX + EBP*0x1 + 0x38]
physicalRuntime_0046fb0e:
    FCOM ST(1)
physicalRuntime_0046fb10:
    FNSTSW AX
physicalRuntime_0046fb12:
    SAHF
physicalRuntime_0046fb13:
    FXCH ST(1)
physicalRuntime_0046fb15:
    JC physicalRuntime_0046fb19
physicalRuntime_0046fb17:
    FST ST(1)
physicalRuntime_0046fb19:
    FSTP ST(0)
physicalRuntime_0046fb1b:
    FLD dword ptr [EDX + EBP*0x1 + 0x94]
physicalRuntime_0046fb22:
    FLD dword ptr [EDX + EBP*0x1 + 0x38]
physicalRuntime_0046fb26:
    FCOM ST(1)
physicalRuntime_0046fb28:
    FNSTSW AX
physicalRuntime_0046fb2a:
    SAHF
physicalRuntime_0046fb2b:
    FXCH ST(1)
physicalRuntime_0046fb2d:
    JA physicalRuntime_0046fb31
physicalRuntime_0046fb2f:
    FST ST(1)
physicalRuntime_0046fb31:
    FSTP ST(0)
physicalRuntime_0046fb33:
    MOV EAX,dword ptr [ESP + 0x50]
physicalRuntime_0046fb37:
    FXCH ST(5)
physicalRuntime_0046fb39:
    FSUB dword ptr [EDX + EBP*0x1 + 0x60]
physicalRuntime_0046fb3d:
    FSTP dword ptr [EDX + EBP*0x1 + 0x80]
physicalRuntime_0046fb44:
    FXCH ST(2)
physicalRuntime_0046fb46:
    FSUB dword ptr [EDX + EBP*0x1 + 0x60]
physicalRuntime_0046fb4a:
    FSTP dword ptr [EDX + EBP*0x1 + 0x84]
physicalRuntime_0046fb51:
    FXCH ST(1)
physicalRuntime_0046fb53:
    FSUB dword ptr [EDX + EBP*0x1 + 0x60]
physicalRuntime_0046fb57:
    FSTP dword ptr [EDX + EBP*0x1 + 0x88]
physicalRuntime_0046fb5e:
    FXCH ST(1)
physicalRuntime_0046fb60:
    FADD dword ptr [EDX + EBP*0x1 + 0x60]
physicalRuntime_0046fb64:
    FSTP dword ptr [EDX + EBP*0x1 + 0x8c]
physicalRuntime_0046fb6b:
    FADD dword ptr [EDX + EBP*0x1 + 0x60]
physicalRuntime_0046fb6f:
    FSTP dword ptr [EDX + EBP*0x1 + 0x90]
physicalRuntime_0046fb76:
    FADD dword ptr [EDX + EBP*0x1 + 0x60]
physicalRuntime_0046fb7a:
    FSTP dword ptr [EDX + EBP*0x1 + 0x94]
physicalRuntime_0046fb81:
    FMUL dword ptr [ECX + 0x24]
physicalRuntime_0046fb84:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_0046fb88:
    FMUL dword ptr [ECX + 0x28]
physicalRuntime_0046fb8b:
    FADDP ST(1), ST(0)
physicalRuntime_0046fb8d:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_0046fb91:
    FMUL dword ptr [ECX + 0x2c]
physicalRuntime_0046fb94:
    FADDP ST(1), ST(0)
physicalRuntime_0046fb96:
    FLD dword ptr [EDX + EBP*0x1 + 0x70]
physicalRuntime_0046fb9a:
    FSUB st(0), ST(1)
physicalRuntime_0046fb9c:
    FSTP dword ptr [EDX + EBP*0x1 + 0x78]
physicalRuntime_0046fba0:
    FLD dword ptr [EDX + EBP*0x1 + 0x74]
physicalRuntime_0046fba4:
    FADDP ST(1), ST(0)
physicalRuntime_0046fba6:
    FSTP dword ptr [EDX + EBP*0x1 + 0x7c]
physicalRuntime_0046fbaa:
    MOV ESI,dword ptr [EBX + 0x8c]
physicalRuntime_0046fbb0:
    ADD EAX,0xc
physicalRuntime_0046fbb3:
    ADD EDX,0x98
physicalRuntime_0046fbb9:
    INC EDI
physicalRuntime_0046fbba:
    CMP EDI,ESI
physicalRuntime_0046fbbc:
    JL physicalRuntime_0046f8a1
physicalRuntime_0046fbc2:
    MOV EBP,dword ptr [ESP + 0x48]
physicalRuntime_0046fbc6:
    FLD dword ptr [EBX + 0x160]
physicalRuntime_0046fbcc:
    FCOMP dword ptr [physicalRuntimeConstant008fa954]
physicalRuntime_0046fbd2:
    FNSTSW AX
physicalRuntime_0046fbd4:
    SAHF
physicalRuntime_0046fbd5:
    JZ physicalRuntime_0046ff2e
physicalRuntime_0046fbdb:
    FLD dword ptr [ECX]
physicalRuntime_0046fbdd:
    FMUL dword ptr [EBX + 0x100]
physicalRuntime_0046fbe3:
    FADD dword ptr [ECX + 0x24]
physicalRuntime_0046fbe6:
    FLD dword ptr [ECX + 0xc]
physicalRuntime_0046fbe9:
    FMUL dword ptr [EBX + 0x104]
physicalRuntime_0046fbef:
    FADDP ST(1), ST(0)
physicalRuntime_0046fbf1:
    FLD dword ptr [ECX + 0x18]
physicalRuntime_0046fbf4:
    FMUL dword ptr [EBX + 0x108]
physicalRuntime_0046fbfa:
    FADDP ST(1), ST(0)
physicalRuntime_0046fbfc:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_0046fc00:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_0046fc03:
    FMUL dword ptr [EBX + 0x100]
physicalRuntime_0046fc09:
    FADD dword ptr [ECX + 0x28]
physicalRuntime_0046fc0c:
    FLD dword ptr [ECX + 0x10]
physicalRuntime_0046fc0f:
    FMUL dword ptr [EBX + 0x104]
physicalRuntime_0046fc15:
    FADDP ST(1), ST(0)
physicalRuntime_0046fc17:
    FLD dword ptr [ECX + 0x1c]
physicalRuntime_0046fc1a:
    FMUL dword ptr [EBX + 0x108]
physicalRuntime_0046fc20:
    FADDP ST(1), ST(0)
physicalRuntime_0046fc22:
    FSTP dword ptr [ESP + 0x10]
physicalRuntime_0046fc26:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_0046fc29:
    FMUL dword ptr [EBX + 0x100]
physicalRuntime_0046fc2f:
    FADD dword ptr [ECX + 0x2c]
physicalRuntime_0046fc32:
    FLD dword ptr [ECX + 0x14]
physicalRuntime_0046fc35:
    FMUL dword ptr [EBX + 0x104]
physicalRuntime_0046fc3b:
    FADDP ST(1), ST(0)
physicalRuntime_0046fc3d:
    FLD dword ptr [ECX + 0x20]
physicalRuntime_0046fc40:
    FMUL dword ptr [EBX + 0x108]
physicalRuntime_0046fc46:
    FADDP ST(1), ST(0)
physicalRuntime_0046fc48:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_0046fc4c:
    MOV EDX,dword ptr [ESP + 0xc]
physicalRuntime_0046fc50:
    MOV dword ptr [EBX + 0x124],EDX
physicalRuntime_0046fc56:
    MOV ESI,dword ptr [ESP + 0x10]
physicalRuntime_0046fc5a:
    MOV dword ptr [EBX + 0x128],ESI
physicalRuntime_0046fc60:
    MOV EDI,dword ptr [ESP + 0x14]
physicalRuntime_0046fc64:
    MOV dword ptr [EBX + 0x12c],EDI
physicalRuntime_0046fc6a:
    MOV dword ptr [EBX + 0x18c],EDX
physicalRuntime_0046fc70:
    MOV dword ptr [EBX + 0x190],ESI
physicalRuntime_0046fc76:
    MOV dword ptr [EBX + 0x194],EDI
physicalRuntime_0046fc7c:
    MOV dword ptr [EBX + 0x180],EDX
physicalRuntime_0046fc82:
    MOV dword ptr [EBX + 0x184],ESI
physicalRuntime_0046fc88:
    MOV dword ptr [EBX + 0x188],EDI
physicalRuntime_0046fc8e:
    FLD dword ptr [ECX]
physicalRuntime_0046fc90:
    FMUL dword ptr [EBX + 0x10c]
physicalRuntime_0046fc96:
    FADD dword ptr [ECX + 0x24]
physicalRuntime_0046fc99:
    FLD dword ptr [ECX + 0xc]
physicalRuntime_0046fc9c:
    FMUL dword ptr [EBX + 0x110]
physicalRuntime_0046fca2:
    FADDP ST(1), ST(0)
physicalRuntime_0046fca4:
    FLD dword ptr [ECX + 0x18]
physicalRuntime_0046fca7:
    FMUL dword ptr [EBX + 0x114]
physicalRuntime_0046fcad:
    FADDP ST(1), ST(0)
physicalRuntime_0046fcaf:
    FST dword ptr [ESP + 0x18]
physicalRuntime_0046fcb3:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_0046fcb6:
    FMUL dword ptr [EBX + 0x10c]
physicalRuntime_0046fcbc:
    FADD dword ptr [ECX + 0x28]
physicalRuntime_0046fcbf:
    FLD dword ptr [ECX + 0x10]
physicalRuntime_0046fcc2:
    FMUL dword ptr [EBX + 0x110]
physicalRuntime_0046fcc8:
    FADDP ST(1), ST(0)
physicalRuntime_0046fcca:
    FLD dword ptr [ECX + 0x1c]
physicalRuntime_0046fccd:
    FMUL dword ptr [EBX + 0x114]
physicalRuntime_0046fcd3:
    FADDP ST(1), ST(0)
physicalRuntime_0046fcd5:
    FSTP dword ptr [ESP + 0x1c]
physicalRuntime_0046fcd9:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_0046fcdc:
    FMUL dword ptr [EBX + 0x10c]
physicalRuntime_0046fce2:
    FADD dword ptr [ECX + 0x2c]
physicalRuntime_0046fce5:
    FLD dword ptr [ECX + 0x14]
physicalRuntime_0046fce8:
    FMUL dword ptr [EBX + 0x110]
physicalRuntime_0046fcee:
    FADDP ST(1), ST(0)
physicalRuntime_0046fcf0:
    FLD dword ptr [ECX + 0x20]
physicalRuntime_0046fcf3:
    FMUL dword ptr [EBX + 0x114]
physicalRuntime_0046fcf9:
    FADDP ST(1), ST(0)
physicalRuntime_0046fcfb:
    FSTP dword ptr [ESP + 0x20]
physicalRuntime_0046fcff:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_0046fd03:
    MOV dword ptr [EBX + 0x130],EAX
physicalRuntime_0046fd09:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_0046fd0d:
    MOV EAX,dword ptr [ESP + 0x1c]
physicalRuntime_0046fd11:
    MOV dword ptr [EBX + 0x134],EAX
physicalRuntime_0046fd17:
    MOV EAX,dword ptr [ESP + 0x20]
physicalRuntime_0046fd1b:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_0046fd1f:
    MOV dword ptr [EBX + 0x138],EAX
physicalRuntime_0046fd25:
    FXCH ST(2)
physicalRuntime_0046fd27:
    FSUB dword ptr [EBX + 0x124]
physicalRuntime_0046fd2d:
    FXCH ST(1)
physicalRuntime_0046fd2f:
    FSUB dword ptr [EBX + 0x128]
physicalRuntime_0046fd35:
    FXCH ST(2)
physicalRuntime_0046fd37:
    FSUB dword ptr [EBX + 0x12c]
physicalRuntime_0046fd3d:
    FXCH ST(1)
physicalRuntime_0046fd3f:
    FSTP dword ptr [EBX + 0x13c]
physicalRuntime_0046fd45:
    FXCH ST(1)
physicalRuntime_0046fd47:
    FSTP dword ptr [EBX + 0x140]
physicalRuntime_0046fd4d:
    FSTP dword ptr [EBX + 0x144]
physicalRuntime_0046fd53:
    FLD dword ptr [ECX]
physicalRuntime_0046fd55:
    FMUL dword ptr [EBX + 0x118]
physicalRuntime_0046fd5b:
    FLD dword ptr [ECX + 0xc]
physicalRuntime_0046fd5e:
    FMUL dword ptr [EBX + 0x11c]
physicalRuntime_0046fd64:
    FADDP ST(1), ST(0)
physicalRuntime_0046fd66:
    FLD dword ptr [ECX + 0x18]
physicalRuntime_0046fd69:
    FMUL dword ptr [EBX + 0x120]
physicalRuntime_0046fd6f:
    FADDP ST(1), ST(0)
physicalRuntime_0046fd71:
    FST dword ptr [ESP]
physicalRuntime_0046fd74:
    FLD dword ptr [ECX + 0x4]
physicalRuntime_0046fd77:
    FMUL dword ptr [EBX + 0x118]
physicalRuntime_0046fd7d:
    FLD dword ptr [ECX + 0x10]
physicalRuntime_0046fd80:
    FMUL dword ptr [EBX + 0x11c]
physicalRuntime_0046fd86:
    FADDP ST(1), ST(0)
physicalRuntime_0046fd88:
    FLD dword ptr [ECX + 0x1c]
physicalRuntime_0046fd8b:
    FMUL dword ptr [EBX + 0x120]
physicalRuntime_0046fd91:
    FADDP ST(1), ST(0)
physicalRuntime_0046fd93:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0046fd97:
    FLD dword ptr [ECX + 0x8]
physicalRuntime_0046fd9a:
    FMUL dword ptr [EBX + 0x118]
physicalRuntime_0046fda0:
    FLD dword ptr [ECX + 0x14]
physicalRuntime_0046fda3:
    FMUL dword ptr [EBX + 0x11c]
physicalRuntime_0046fda9:
    FADDP ST(1), ST(0)
physicalRuntime_0046fdab:
    FLD dword ptr [ECX + 0x20]
physicalRuntime_0046fdae:
    FMUL dword ptr [EBX + 0x120]
physicalRuntime_0046fdb4:
    FADDP ST(1), ST(0)
physicalRuntime_0046fdb6:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0046fdba:
    MOV EAX,dword ptr [ESP]
physicalRuntime_0046fdbd:
    MOV dword ptr [EBX + 0x148],EAX
physicalRuntime_0046fdc3:
    MOV EAX,dword ptr [ESP + 0x4]
physicalRuntime_0046fdc7:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0046fdcb:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_0046fdcf:
    MOV dword ptr [EBX + 0x14c],EAX
physicalRuntime_0046fdd5:
    MOV EAX,dword ptr [ESP + 0x8]
physicalRuntime_0046fdd9:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0046fddd:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_0046fde1:
    MOV dword ptr [EBX + 0x150],EAX
physicalRuntime_0046fde7:
    FLD dword ptr [EBX + 0x13c]
physicalRuntime_0046fded:
    FDIV dword ptr [EBX + 0x16c]
physicalRuntime_0046fdf3:
    FLD dword ptr [EBX + 0x140]
physicalRuntime_0046fdf9:
    FDIV dword ptr [EBX + 0x16c]
physicalRuntime_0046fdff:
    FLD dword ptr [EBX + 0x144]
physicalRuntime_0046fe05:
    FDIV dword ptr [EBX + 0x16c]
physicalRuntime_0046fe0b:
    FXCH ST(2)
physicalRuntime_0046fe0d:
    FSTP dword ptr [EBX + 0x154]
physicalRuntime_0046fe13:
    FSTP dword ptr [EBX + 0x158]
physicalRuntime_0046fe19:
    FSTP dword ptr [EBX + 0x15c]
physicalRuntime_0046fe1f:
    FLD dword ptr [EBX + 0x130]
physicalRuntime_0046fe25:
    FLD dword ptr [EBX + 0x180]
physicalRuntime_0046fe2b:
    FCOM ST(1)
physicalRuntime_0046fe2d:
    FNSTSW AX
physicalRuntime_0046fe2f:
    SAHF
physicalRuntime_0046fe30:
    JA physicalRuntime_0046fe34
physicalRuntime_0046fe32:
    FST ST(1)
physicalRuntime_0046fe34:
    FSTP ST(0)
physicalRuntime_0046fe36:
    FLD dword ptr [EBX + 0x130]
physicalRuntime_0046fe3c:
    FLD dword ptr [EBX + 0x18c]
physicalRuntime_0046fe42:
    FCOM ST(1)
physicalRuntime_0046fe44:
    FNSTSW AX
physicalRuntime_0046fe46:
    SAHF
physicalRuntime_0046fe47:
    JC physicalRuntime_0046fe4b
physicalRuntime_0046fe49:
    FST ST(1)
physicalRuntime_0046fe4b:
    FSTP ST(0)
physicalRuntime_0046fe4d:
    FLD dword ptr [EBX + 0x134]
physicalRuntime_0046fe53:
    FLD dword ptr [EBX + 0x184]
physicalRuntime_0046fe59:
    FCOM ST(1)
physicalRuntime_0046fe5b:
    FNSTSW AX
physicalRuntime_0046fe5d:
    SAHF
physicalRuntime_0046fe5e:
    JA physicalRuntime_0046fe62
physicalRuntime_0046fe60:
    FST ST(1)
physicalRuntime_0046fe62:
    FSTP ST(0)
physicalRuntime_0046fe64:
    FLD dword ptr [EBX + 0x134]
physicalRuntime_0046fe6a:
    FLD dword ptr [EBX + 0x190]
physicalRuntime_0046fe70:
    FCOM ST(1)
physicalRuntime_0046fe72:
    FNSTSW AX
physicalRuntime_0046fe74:
    SAHF
physicalRuntime_0046fe75:
    JC physicalRuntime_0046fe79
physicalRuntime_0046fe77:
    FST ST(1)
physicalRuntime_0046fe79:
    FSTP ST(0)
physicalRuntime_0046fe7b:
    FLD dword ptr [EBX + 0x188]
physicalRuntime_0046fe81:
    FLD dword ptr [EBX + 0x138]
physicalRuntime_0046fe87:
    FCOM ST(1)
physicalRuntime_0046fe89:
    FNSTSW AX
physicalRuntime_0046fe8b:
    SAHF
physicalRuntime_0046fe8c:
    FXCH ST(1)
physicalRuntime_0046fe8e:
    JC physicalRuntime_0046fe92
physicalRuntime_0046fe90:
    FST ST(1)
physicalRuntime_0046fe92:
    FSTP ST(0)
physicalRuntime_0046fe94:
    FLD dword ptr [EBX + 0x194]
physicalRuntime_0046fe9a:
    FLD dword ptr [EBX + 0x138]
physicalRuntime_0046fea0:
    FCOM ST(1)
physicalRuntime_0046fea2:
    FNSTSW AX
physicalRuntime_0046fea4:
    SAHF
physicalRuntime_0046fea5:
    FXCH ST(1)
physicalRuntime_0046fea7:
    JA physicalRuntime_0046feab
physicalRuntime_0046fea9:
    FST ST(1)
physicalRuntime_0046feab:
    FSTP ST(0)
physicalRuntime_0046fead:
    FXCH ST(5)
physicalRuntime_0046feaf:
    FSUB dword ptr [EBX + 0x160]
physicalRuntime_0046feb5:
    FSTP dword ptr [EBX + 0x180]
physicalRuntime_0046febb:
    FXCH ST(2)
physicalRuntime_0046febd:
    FSUB dword ptr [EBX + 0x160]
physicalRuntime_0046fec3:
    FSTP dword ptr [EBX + 0x184]
physicalRuntime_0046fec9:
    FXCH ST(1)
physicalRuntime_0046fecb:
    FSUB dword ptr [EBX + 0x160]
physicalRuntime_0046fed1:
    FSTP dword ptr [EBX + 0x188]
physicalRuntime_0046fed7:
    FXCH ST(1)
physicalRuntime_0046fed9:
    FADD dword ptr [EBX + 0x160]
physicalRuntime_0046fedf:
    FSTP dword ptr [EBX + 0x18c]
physicalRuntime_0046fee5:
    FADD dword ptr [EBX + 0x160]
physicalRuntime_0046feeb:
    FSTP dword ptr [EBX + 0x190]
physicalRuntime_0046fef1:
    FADD dword ptr [EBX + 0x160]
physicalRuntime_0046fef7:
    FSTP dword ptr [EBX + 0x194]
physicalRuntime_0046fefd:
    FMUL dword ptr [ECX + 0x24]
physicalRuntime_0046ff00:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_0046ff04:
    FMUL dword ptr [ECX + 0x28]
physicalRuntime_0046ff07:
    FADDP ST(1), ST(0)
physicalRuntime_0046ff09:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_0046ff0d:
    FMUL dword ptr [ECX + 0x2c]
physicalRuntime_0046ff10:
    FADDP ST(1), ST(0)
physicalRuntime_0046ff12:
    FLD dword ptr [EBX + 0x170]
physicalRuntime_0046ff18:
    FSUB st(0), ST(1)
physicalRuntime_0046ff1a:
    FSTP dword ptr [EBX + 0x178]
physicalRuntime_0046ff20:
    FLD dword ptr [EBX + 0x174]
physicalRuntime_0046ff26:
    FADDP ST(1), ST(0)
physicalRuntime_0046ff28:
    FSTP dword ptr [EBX + 0x17c]
physicalRuntime_0046ff2e:
    ADD ESP,0x5c
physicalRuntime_0046ff31:
    POP EBX
physicalRuntime_0046ff32:
    POP ESI
physicalRuntime_0046ff33:
    POP EDI
physicalRuntime_0046ff34:
    RET 0x8
