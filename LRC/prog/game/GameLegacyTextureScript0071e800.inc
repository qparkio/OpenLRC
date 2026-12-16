//Native 0071e800 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071e800:
    PUSH EDI
script_0071e801:
    PUSH ESI
script_0071e802:
    PUSH EBP
script_0071e803:
    PUSH EBX
script_0071e804:
    MOV EDI,ECX
script_0071e806:
    MOV ESI,dword ptr [ESP + 0x14]
script_0071e80a:
    MOV EAX,dword ptr [EDI]
script_0071e80c:
    MOV ECX,EDI
script_0071e80e:
    CALL dword ptr [EAX + 0x74]
script_0071e811:
    MOV EDX,dword ptr [EDI + 0x84]
script_0071e817:
    CMP EDX,dword ptr [EDI + 0x5c]
script_0071e81a:
    JGE script_0071e842
script_0071e81c:
    LEA EAX,[EDX + EDX*0x4]
script_0071e81f:
    ADD EAX,EAX
script_0071e821:
    ADD EAX,EAX
script_0071e823:
    MOV EBX,dword ptr [EDI + 0x60]
script_0071e826:
    MOV EBX,dword ptr [EAX + EBX*0x1]
script_0071e829:
    CMP EBX,0x2
script_0071e82c:
    JZ script_0071e833
script_0071e82e:
    CMP EBX,0x3
script_0071e831:
    JNZ script_0071e842
script_0071e833:
    ADD EAX,0x14
script_0071e836:
    INC EDX
script_0071e837:
    CMP EDX,dword ptr [EDI + 0x5c]
script_0071e83a:
    MOV dword ptr [EDI + 0x84],EDX
script_0071e840:
    JL script_0071e823
script_0071e842:
    MOV EAX,dword ptr [EDI]
script_0071e844:
    MOV ECX,EDI
script_0071e846:
    CALL dword ptr [EAX + 0xa0]
script_0071e84c:
    MOV EBP,EAX
script_0071e84e:
    MOV EDX,dword ptr [EDI]
script_0071e850:
    MOV ECX,EDI
script_0071e852:
    CALL dword ptr [EDX + 0xa4]
script_0071e858:
    MOV EBX,EAX
script_0071e85a:
    MOV EDX,dword ptr [EDI]
script_0071e85c:
    MOV ECX,EDI
script_0071e85e:
    CALL dword ptr [EDX + 0xa8]
script_0071e864:
    TEST ESI,ESI
script_0071e866:
    JZ script_0071e88f
script_0071e868:
    MOV EDX,dword ptr [EDI]
script_0071e86a:
    MOV ECX,EDI
script_0071e86c:
    PUSH -0x1
script_0071e86e:
    PUSH ESI
script_0071e86f:
    PUSH EAX
script_0071e870:
    PUSH EBX
script_0071e871:
    PUSH EBP
script_0071e872:
    PUSH 0x1
script_0071e874:
    CALL dword ptr [EDX + 0x8c]
script_0071e87a:
    MOV EAX,dword ptr [EDI]
script_0071e87c:
    MOV ECX,EDI
script_0071e87e:
    CALL dword ptr [EAX + 0x74]
script_0071e881:
    MOV EAX,dword ptr [EDI]
script_0071e883:
    MOV ECX,EDI
script_0071e885:
    CALL dword ptr [EAX + 0x70]
script_0071e888:
    POP EBX
script_0071e889:
    POP EBP
script_0071e88a:
    POP ESI
script_0071e88b:
    POP EDI
script_0071e88c:
    RET 0x4
script_0071e88f:
    MOV ESI,offset scriptText009f1c7c
script_0071e894:
    JMP script_0071e868
