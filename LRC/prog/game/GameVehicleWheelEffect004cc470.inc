// Native 004cc470; complete source transcription from output/garage_preparation_wheel_and_windows.
native_004cc470:
    PUSH EDI
native_004cc471:
    PUSH EBP
native_004cc472:
    MOV EDI,ECX
native_004cc474:
    MOV EBP,0xffffffff
native_004cc479:
    XOR ECX,ECX
native_004cc47b:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a5c]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cc481:
    TEST EDX,EDX
native_004cc483:
    JLE native_004cc498
native_004cc485:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a60]
    MOV EAX,[EDX]
    POP EDX
native_004cc48a:
    CMP EDI,dword ptr [EAX + ECX*0x4]
native_004cc48d:
    JZ native_004cc511
native_004cc493:
    INC ECX
native_004cc494:
    CMP ECX,EDX
native_004cc496:
    JL native_004cc48a
native_004cc498:
    TEST EBP,EBP
native_004cc49a:
    JL native_004cc4ab
native_004cc49c:
    CMP EBP,EDX
native_004cc49e:
    JGE native_004cc4a7
native_004cc4a0:
    MOV EAX,0x1
native_004cc4a5:
    JMP native_004cc4ad
native_004cc4a7:
    XOR EAX,EAX
native_004cc4a9:
    JMP native_004cc4ad
native_004cc4ab:
    XOR EAX,EAX
native_004cc4ad:
    TEST EAX,EAX
native_004cc4af:
    JZ native_004cc50e
native_004cc4b1:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a60]
    MOV EAX,[EDX]
    POP EDX
native_004cc4b6:
    LEA EDI,[EBP + EBP*0x1]
native_004cc4ba:
    ADD EDI,EDI
native_004cc4bc:
    MOV ECX,dword ptr [EAX + EBP*0x4]
native_004cc4bf:
    TEST ECX,ECX
native_004cc4c1:
    JZ native_004cc4d2
native_004cc4c3:
    JZ native_004cc4d2
native_004cc4c5:
    MOV EAX,dword ptr [ECX]
native_004cc4c7:
    PUSH 0x1
native_004cc4c9:
    CALL dword ptr [EAX + 0x8]
native_004cc4cc:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a5c]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cc4d2:
    MOV EAX,EDX
native_004cc4d4:
    SUB EAX,EBP
native_004cc4d6:
    DEC EAX
native_004cc4d7:
    TEST EAX,EAX
native_004cc4d9:
    JLE native_004cc507
native_004cc4db:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a60]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cc4e1:
    LEA EAX,[EDI + ECX*0x1]
native_004cc4e4:
    LEA EDI,[ECX + EDI*0x1 + 0x4]
native_004cc4e8:
    LEA EDX,[EDX + EDX*0x1 + -0x2]
native_004cc4ec:
    ADD EDX,EDX
native_004cc4ee:
    NEG EBP
native_004cc4f0:
    ADD EBP,EBP
native_004cc4f2:
    ADD EBP,EBP
native_004cc4f4:
    ADD EDX,EBP
native_004cc4f6:
    PUSH EDX
native_004cc4f7:
    PUSH EDI
native_004cc4f8:
    PUSH EAX
native_004cc4f9:
    CALL wheelCopyBytes
native_004cc4fe:
    ADD ESP,0xc
native_004cc501:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a5c]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cc507:
    DEC EDX
native_004cc508:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a5c]
    MOV dword ptr [ECX],EDX
    POP ECX
native_004cc50e:
    POP EBP
native_004cc50f:
    POP EDI
native_004cc510:
    RET
native_004cc511:
    MOV EBP,ECX
native_004cc513:
    JMP native_004cc498
