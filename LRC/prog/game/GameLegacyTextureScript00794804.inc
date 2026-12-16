//Native 00794804 from output/garage_texture_script_format_writer; complete source body and original ownership.
script_00794804:
    PUSH EDI
script_00794805:
    PUSH ESI
script_00794806:
    PUSH EBP
script_00794807:
    PUSH EBX
script_00794808:
    MOV ESI,ECX
script_0079480a:
    MOV EBX,dword ptr [ESP + 0x18]
script_0079480e:
    MOV EDX,dword ptr [ESI + 0x4]
script_00794811:
    LEA ECX,[EDX + 0x8]
script_00794814:
    LEA EAX,[EDX + 0x4]
script_00794817:
    PUSH 0x400
script_0079481c:
    PUSH 0x0
script_0079481e:
    PUSH 0x1
script_00794820:
    PUSH EBX
script_00794821:
    PUSH dword ptr [ESI + 0xc]
script_00794824:
    PUSH dword ptr [EDX + 0xc]
script_00794827:
    PUSH EAX
script_00794828:
    CALL scriptInsertArray
script_0079482d:
    TEST EAX,EAX
script_0079482f:
    JL script_00794859
script_00794831:
    MOV EAX,dword ptr [ESI + 0x4]
script_00794834:
    MOV EBP,dword ptr [EAX + 0x8]
script_00794837:
    ADD EBP,dword ptr [ESI + 0xc]
script_0079483a:
    PUSH EBX
script_0079483b:
    MOVZX EDX,byte ptr [ESP + 0x18]
script_00794840:
    PUSH EDX
script_00794841:
    PUSH EBP
script_00794842:
    CALL scriptSetBytes
script_00794847:
    ADD dword ptr [ESI + 0xc],EBX
script_0079484a:
    MOV EAX,EBX
script_0079484c:
    ADD dword ptr [ESI + 0x10],EBX
script_0079484f:
    ADD ESP,0xc
script_00794852:
    POP EBX
script_00794853:
    POP EBP
script_00794854:
    POP ESI
script_00794855:
    POP EDI
script_00794856:
    RET 0x8
script_00794859:
    MOV EBX,dword ptr [ESI + 0x10]
script_0079485c:
    TEST EBX,EBX
script_0079485e:
    JZ script_0079489c
script_00794860:
    MOV EBP,dword ptr [ESI + 0x4]
script_00794863:
    MOV ESI,dword ptr [ESI + 0x8]
script_00794866:
    MOV ECX,dword ptr [EBP + 0x4]
script_00794869:
    LEA EAX,[EBX + ESI*0x1]
script_0079486c:
    NEG EAX
script_0079486e:
    ADD EAX,ECX
script_00794870:
    TEST EAX,EAX
script_00794872:
    JLE script_00794897
script_00794874:
    MOV EDI,dword ptr [EBP + 0x8]
script_00794877:
    LEA EDX,[ESI + EDI*0x1]
script_0079487a:
    LEA EAX,[ESI + EBX*0x1]
script_0079487d:
    ADD EAX,EDI
script_0079487f:
    NEG ESI
script_00794881:
    MOV EDI,EBX
script_00794883:
    NEG EDI
script_00794885:
    ADD ESI,EDI
script_00794887:
    ADD ESI,ECX
script_00794889:
    PUSH ESI
script_0079488a:
    PUSH EAX
script_0079488b:
    PUSH EDX
script_0079488c:
    CALL scriptCopyBytes
script_00794891:
    ADD ESP,0xc
script_00794894:
    MOV ECX,dword ptr [EBP + 0x4]
script_00794897:
    SUB ECX,EBX
script_00794899:
    MOV dword ptr [EBP + 0x4],ECX
script_0079489c:
    MOV EAX,0xffffffff
script_007948a1:
    POP EBX
script_007948a2:
    POP EBP
script_007948a3:
    POP ESI
script_007948a4:
    POP EDI
script_007948a5:
    RET 0x8
