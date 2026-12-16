//Native 00794774 from output/garage_texture_script_format_writer; complete source body and original ownership.
script_00794774:
    PUSH EDI
script_00794775:
    PUSH ESI
script_00794776:
    PUSH EBP
script_00794777:
    PUSH EBX
script_00794778:
    MOV ESI,ECX
script_0079477a:
    MOV EBX,dword ptr [ESP + 0x18]
script_0079477e:
    MOV EDX,dword ptr [ESI + 0x4]
script_00794781:
    LEA ECX,[EDX + 0x8]
script_00794784:
    LEA EAX,[EDX + 0x4]
script_00794787:
    PUSH 0x400
script_0079478c:
    PUSH dword ptr [ESP + 0x18]
script_00794790:
    PUSH 0x1
script_00794792:
    PUSH EBX
script_00794793:
    PUSH dword ptr [ESI + 0xc]
script_00794796:
    PUSH dword ptr [EDX + 0xc]
script_00794799:
    PUSH EAX
script_0079479a:
    CALL scriptInsertArray
script_0079479f:
    TEST EAX,EAX
script_007947a1:
    JL script_007947b2
script_007947a3:
    ADD dword ptr [ESI + 0xc],EBX
script_007947a6:
    MOV EAX,EBX
script_007947a8:
    ADD dword ptr [ESI + 0x10],EBX
script_007947ab:
    POP EBX
script_007947ac:
    POP EBP
script_007947ad:
    POP ESI
script_007947ae:
    POP EDI
script_007947af:
    RET 0x8
script_007947b2:
    MOV EBX,dword ptr [ESI + 0x10]
script_007947b5:
    TEST EBX,EBX
script_007947b7:
    JZ script_007947f5
script_007947b9:
    MOV EBP,dword ptr [ESI + 0x4]
script_007947bc:
    MOV ESI,dword ptr [ESI + 0x8]
script_007947bf:
    MOV ECX,dword ptr [EBP + 0x4]
script_007947c2:
    LEA EAX,[EBX + ESI*0x1]
script_007947c5:
    NEG EAX
script_007947c7:
    ADD EAX,ECX
script_007947c9:
    TEST EAX,EAX
script_007947cb:
    JLE script_007947f0
script_007947cd:
    MOV EDI,dword ptr [EBP + 0x8]
script_007947d0:
    LEA EDX,[ESI + EDI*0x1]
script_007947d3:
    LEA EAX,[ESI + EBX*0x1]
script_007947d6:
    ADD EAX,EDI
script_007947d8:
    NEG ESI
script_007947da:
    MOV EDI,EBX
script_007947dc:
    NEG EDI
script_007947de:
    ADD ESI,EDI
script_007947e0:
    ADD ESI,ECX
script_007947e2:
    PUSH ESI
script_007947e3:
    PUSH EAX
script_007947e4:
    PUSH EDX
script_007947e5:
    CALL scriptCopyBytes
script_007947ea:
    ADD ESP,0xc
script_007947ed:
    MOV ECX,dword ptr [EBP + 0x4]
script_007947f0:
    SUB ECX,EBX
script_007947f2:
    MOV dword ptr [EBP + 0x4],ECX
script_007947f5:
    MOV EAX,0xffffffff
script_007947fa:
    POP EBX
script_007947fb:
    POP EBP
script_007947fc:
    POP ESI
script_007947fd:
    POP EDI
script_007947fe:
    RET 0x8
