//Complete original004766d4; recovery\native\output\garage_physical_runtime_helper_owners\function_004766d4.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004766d4:
    PUSH ESI
physicalRuntime_004766d5:
    PUSH EBX
physicalRuntime_004766d6:
    SUB ESP,0x10
physicalRuntime_004766d9:
    MOV ESI,EDX
physicalRuntime_004766db:
    MOV EBX,ECX
physicalRuntime_004766dd:
    MOV EDX,dword ptr [EBX + 0x8]
physicalRuntime_004766e0:
    TEST EDX,EDX
physicalRuntime_004766e2:
    JZ physicalRuntime_004766ed
physicalRuntime_004766e4:
    MOV ECX,dword ptr [EBX + 0xc]
physicalRuntime_004766e7:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004766e9:
    PUSH EDX
physicalRuntime_004766ea:
    CALL dword ptr [EAX + 0x24]
physicalRuntime_004766ed:
    XOR EAX,EAX
physicalRuntime_004766ef:
    AND ESI,0xff
physicalRuntime_004766f5:
    TEST ESI,ESI
physicalRuntime_004766f7:
    MOV dword ptr [EBX + 0x8],EAX
physicalRuntime_004766fa:
    MOV dword ptr [EBX + 0x4],EAX
physicalRuntime_004766fd:
    MOV dword ptr [EBX],EAX
physicalRuntime_004766ff:
    JZ physicalRuntime_004767f3
physicalRuntime_00476705:
    XOR ESI,ESI
physicalRuntime_00476707:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931294]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0047670c:
    TEST EAX,EAX
physicalRuntime_0047670e:
    JLE physicalRuntime_004768c5
physicalRuntime_00476714:
    MOV dword ptr [ESP + 0xc],EDI
physicalRuntime_00476718:
    MOV dword ptr [ESP + 0x8],EBP
physicalRuntime_0047671c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931298]
    MOV EBP,dword ptr [EDX]
    POP EDX
physicalRuntime_00476722:
    MOV ECX,dword ptr [EBP + ESI*0x8]
physicalRuntime_00476726:
    TEST ECX,ECX
physicalRuntime_00476728:
    JZ physicalRuntime_004767dd
physicalRuntime_0047672e:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00476730:
    PUSH 0x10000001
physicalRuntime_00476735:
    CALL dword ptr [EAX + 0x78]
physicalRuntime_00476738:
    MOVZX EAX,AL
physicalRuntime_0047673b:
    TEST EAX,EAX
physicalRuntime_0047673d:
    JNZ physicalRuntime_00476749
physicalRuntime_0047673f:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931294]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_00476744:
    JMP physicalRuntime_004767dd
physicalRuntime_00476749:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931298]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0047674e:
    MOV EBP,dword ptr [EAX + ESI*0x8]
physicalRuntime_00476751:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00476753:
    MOV dword ptr [ESP],EBP
physicalRuntime_00476756:
    MOV EBP,dword ptr [EBX + 0x4]
physicalRuntime_00476759:
    LEA EDX,[EBP + 0x1]
physicalRuntime_0047675c:
    CMP EDX,EAX
physicalRuntime_0047675e:
    JG physicalRuntime_0047677b
physicalRuntime_00476760:
    ADD EBP,EBP
physicalRuntime_00476762:
    ADD EBP,EBP
physicalRuntime_00476764:
    ADD EBP,dword ptr [EBX + 0x8]
physicalRuntime_00476767:
    MOV EAX,dword ptr [ESP]
physicalRuntime_0047676a:
    MOV dword ptr [EBP],EAX
physicalRuntime_0047676d:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_00476770:
    INC EDX
physicalRuntime_00476771:
    MOV dword ptr [EBX + 0x4],EDX
physicalRuntime_00476774:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931294]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_00476779:
    JMP physicalRuntime_004767dd
physicalRuntime_0047677b:
    JLE physicalRuntime_00476797
physicalRuntime_0047677d:
    ADD EBP,0x8
physicalRuntime_00476780:
    MOV EAX,0x80000001
physicalRuntime_00476785:
    IMUL EBP
physicalRuntime_00476787:
    ADD EDX,EBP
physicalRuntime_00476789:
    SAR EDX,0x2
physicalRuntime_0047678c:
    SAR EBP,0x1f
physicalRuntime_0047678f:
    SUB EDX,EBP
physicalRuntime_00476791:
    ADD EDX,EDX
physicalRuntime_00476793:
    ADD EDX,EDX
physicalRuntime_00476795:
    ADD EDX,EDX
physicalRuntime_00476797:
    MOV EDI,dword ptr [EBX + 0xc]
physicalRuntime_0047679a:
    ADD EDX,EDX
physicalRuntime_0047679c:
    ADD EDX,EDX
physicalRuntime_0047679e:
    MOV EAX,dword ptr [EDI]
physicalRuntime_004767a0:
    MOV ECX,EDI
physicalRuntime_004767a2:
    PUSH EDX
physicalRuntime_004767a3:
    PUSH dword ptr [EBX + 0x8]
physicalRuntime_004767a6:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_004767a9:
    MOV EBP,EAX
physicalRuntime_004767ab:
    MOV EAX,dword ptr [EDI]
physicalRuntime_004767ad:
    MOV ECX,EDI
physicalRuntime_004767af:
    PUSH EBP
physicalRuntime_004767b0:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_004767b3:
    TEST EBP,EBP
physicalRuntime_004767b5:
    JZ physicalRuntime_004768cb
physicalRuntime_004767bb:
    SHR EAX,0x2
physicalRuntime_004767be:
    MOV EDI,dword ptr [EBX + 0x4]
physicalRuntime_004767c1:
    MOV dword ptr [EBX],EAX
physicalRuntime_004767c3:
    MOV dword ptr [EBX + 0x8],EBP
physicalRuntime_004767c6:
    ADD EDI,EDI
physicalRuntime_004767c8:
    ADD EDI,EDI
physicalRuntime_004767ca:
    ADD EDI,EBP
physicalRuntime_004767cc:
    MOV EAX,dword ptr [ESP]
physicalRuntime_004767cf:
    MOV dword ptr [EDI],EAX
physicalRuntime_004767d1:
    MOV EDI,dword ptr [EBX + 0x4]
physicalRuntime_004767d4:
    INC EDI
physicalRuntime_004767d5:
    MOV dword ptr [EBX + 0x4],EDI
physicalRuntime_004767d8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931294]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004767dd:
    INC ESI
physicalRuntime_004767de:
    CMP ESI,EAX
physicalRuntime_004767e0:
    JL physicalRuntime_0047671c
physicalRuntime_004767e6:
    MOV EDI,dword ptr [ESP + 0xc]
physicalRuntime_004767ea:
    MOV EBP,dword ptr [ESP + 0x8]
physicalRuntime_004767ee:
    JMP physicalRuntime_004768c5
physicalRuntime_004767f3:
    XOR ESI,ESI
physicalRuntime_004767f5:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931310]
    CMP dword ptr [EDX],0x0
    POP EDX
physicalRuntime_004767fc:
    JLE physicalRuntime_004768c5
physicalRuntime_00476802:
    MOV dword ptr [ESP + 0xc],EDI
physicalRuntime_00476806:
    MOV dword ptr [ESP + 0x8],EBP
physicalRuntime_0047680a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931314]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0047680f:
    MOV ECX,dword ptr [EAX + ESI*0x4]
physicalRuntime_00476812:
    MOV EBP,dword ptr [ECX]
physicalRuntime_00476814:
    PUSH 0x10000001
physicalRuntime_00476819:
    CALL dword ptr [EBP + 0x78]
physicalRuntime_0047681c:
    MOVZX EAX,AL
physicalRuntime_0047681f:
    TEST EAX,EAX
physicalRuntime_00476821:
    JZ physicalRuntime_004768b0
physicalRuntime_00476827:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931314]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0047682c:
    MOV EBP,dword ptr [EAX + ESI*0x4]
physicalRuntime_0047682f:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00476831:
    MOV dword ptr [ESP + 0x4],EBP
physicalRuntime_00476835:
    MOV EBP,dword ptr [EBX + 0x4]
physicalRuntime_00476838:
    LEA EDX,[EBP + 0x1]
physicalRuntime_0047683b:
    CMP EDX,EAX
physicalRuntime_0047683d:
    JG physicalRuntime_00476856
physicalRuntime_0047683f:
    ADD EBP,EBP
physicalRuntime_00476841:
    ADD EBP,EBP
physicalRuntime_00476843:
    ADD EBP,dword ptr [EBX + 0x8]
physicalRuntime_00476846:
    MOV EAX,dword ptr [ESP + 0x4]
physicalRuntime_0047684a:
    MOV dword ptr [EBP],EAX
physicalRuntime_0047684d:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_00476850:
    INC EDX
physicalRuntime_00476851:
    MOV dword ptr [EBX + 0x4],EDX
physicalRuntime_00476854:
    JMP physicalRuntime_004768b0
physicalRuntime_00476856:
    JLE physicalRuntime_00476872
physicalRuntime_00476858:
    ADD EBP,0x8
physicalRuntime_0047685b:
    MOV EAX,0x80000001
physicalRuntime_00476860:
    IMUL EBP
physicalRuntime_00476862:
    ADD EDX,EBP
physicalRuntime_00476864:
    SAR EDX,0x2
physicalRuntime_00476867:
    SAR EBP,0x1f
physicalRuntime_0047686a:
    SUB EDX,EBP
physicalRuntime_0047686c:
    ADD EDX,EDX
physicalRuntime_0047686e:
    ADD EDX,EDX
physicalRuntime_00476870:
    ADD EDX,EDX
physicalRuntime_00476872:
    MOV EDI,dword ptr [EBX + 0xc]
physicalRuntime_00476875:
    ADD EDX,EDX
physicalRuntime_00476877:
    ADD EDX,EDX
physicalRuntime_00476879:
    MOV EAX,dword ptr [EDI]
physicalRuntime_0047687b:
    MOV ECX,EDI
physicalRuntime_0047687d:
    PUSH EDX
physicalRuntime_0047687e:
    PUSH dword ptr [EBX + 0x8]
physicalRuntime_00476881:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_00476884:
    MOV EBP,EAX
physicalRuntime_00476886:
    MOV EAX,dword ptr [EDI]
physicalRuntime_00476888:
    MOV ECX,EDI
physicalRuntime_0047688a:
    PUSH EBP
physicalRuntime_0047688b:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_0047688e:
    TEST EBP,EBP
physicalRuntime_00476890:
    JZ physicalRuntime_004768f3
physicalRuntime_00476892:
    SHR EAX,0x2
physicalRuntime_00476895:
    MOV EDI,dword ptr [EBX + 0x4]
physicalRuntime_00476898:
    MOV dword ptr [EBX],EAX
physicalRuntime_0047689a:
    MOV dword ptr [EBX + 0x8],EBP
physicalRuntime_0047689d:
    ADD EDI,EDI
physicalRuntime_0047689f:
    ADD EDI,EDI
physicalRuntime_004768a1:
    ADD EDI,EBP
physicalRuntime_004768a3:
    MOV EAX,dword ptr [ESP + 0x4]
physicalRuntime_004768a7:
    MOV dword ptr [EDI],EAX
physicalRuntime_004768a9:
    MOV EDI,dword ptr [EBX + 0x4]
physicalRuntime_004768ac:
    INC EDI
physicalRuntime_004768ad:
    MOV dword ptr [EBX + 0x4],EDI
physicalRuntime_004768b0:
    INC ESI
physicalRuntime_004768b1:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931310]
    CMP ESI,dword ptr [EDX]
    POP EDX
physicalRuntime_004768b7:
    JL physicalRuntime_0047680a
physicalRuntime_004768bd:
    MOV EDI,dword ptr [ESP + 0xc]
physicalRuntime_004768c1:
    MOV EBP,dword ptr [ESP + 0x8]
physicalRuntime_004768c5:
    ADD ESP,0x10
physicalRuntime_004768c8:
    POP EBX
physicalRuntime_004768c9:
    POP ESI
physicalRuntime_004768ca:
    RET
physicalRuntime_004768cb:
    LEA ECX,[EBX + 0x8]
physicalRuntime_004768ce:
    LEA EBP,[EBX + 0x4]
physicalRuntime_004768d1:
    LEA EAX,[ESP]
physicalRuntime_004768d4:
    PUSH 0x8
physicalRuntime_004768d6:
    MOV EDX,EBX
physicalRuntime_004768d8:
    PUSH EAX
physicalRuntime_004768d9:
    PUSH 0x4
physicalRuntime_004768db:
    PUSH 0x1
physicalRuntime_004768dd:
    PUSH dword ptr [EBX + 0x4]
physicalRuntime_004768e0:
    PUSH dword ptr [EBX + 0xc]
physicalRuntime_004768e3:
    PUSH EBP
physicalRuntime_004768e4:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_004768e9:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931294]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004768ee:
    JMP physicalRuntime_004767dd
physicalRuntime_004768f3:
    LEA ECX,[EBX + 0x8]
physicalRuntime_004768f6:
    LEA EBP,[EBX + 0x4]
physicalRuntime_004768f9:
    LEA EAX,[ESP + 0x4]
physicalRuntime_004768fd:
    PUSH 0x8
physicalRuntime_004768ff:
    MOV EDX,EBX
physicalRuntime_00476901:
    PUSH EAX
physicalRuntime_00476902:
    PUSH 0x4
physicalRuntime_00476904:
    PUSH 0x1
physicalRuntime_00476906:
    PUSH dword ptr [EBX + 0x4]
physicalRuntime_00476909:
    PUSH dword ptr [EBX + 0xc]
physicalRuntime_0047690c:
    PUSH EBP
physicalRuntime_0047690d:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_00476912:
    JMP physicalRuntime_004768b0
