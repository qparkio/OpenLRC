//Native 0047281c; complete source from output/garage_physical_world_dependencies; source analysis only.
world_0047281c:
    PUSH EDI
world_0047281d:
    PUSH ESI
world_0047281e:
    PUSH EBP
world_0047281f:
    PUSH EBX
world_00472820:
    SUB ESP,0x8
world_00472823:
    MOV EBP,ECX
world_00472825:
    MOV EAX,dword ptr [EBP + 0x250]
world_0047282b:
    TEST AH,0x8
world_0047282e:
    JNZ world_00472907
world_00472834:
    TEST AL,0x1
world_00472836:
    JZ world_00472840
world_00472838:
    MOV EAX,dword ptr [EBP]
world_0047283b:
    MOV ECX,EBP
world_0047283d:
    CALL dword ptr [EAX + 0x7c]
world_00472840:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931244]
    MOV EBX,dword ptr [EDX]
    POP EDX
world_00472846:
    LEA ECX,[EBX + -0x1]
world_00472849:
    MOV EDX,ECX
world_0047284b:
    TEST ECX,ECX
world_0047284d:
    JL world_0047286e
world_0047284f:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931248]
    MOV EDI,dword ptr [EDX]
    POP EDX
world_00472855:
    LEA ESI,[EDX + EDX*0x1]
world_00472858:
    ADD ESI,ESI
world_0047285a:
    LEA EAX,[EDI + ESI*0x1]
world_0047285d:
    CMP EBP,dword ptr [EDI + EDX*0x4]
world_00472860:
    JZ world_00472930
world_00472866:
    ADD ESI,-0x4
world_00472869:
    DEC EDX
world_0047286a:
    TEST EDX,EDX
world_0047286c:
    JGE world_0047285a
world_0047286e:
    MOV EBX,dword ptr [worldReference00931240]
world_00472873:
    MOV dword ptr [ESP],EBX
world_00472876:
    MOV dword ptr [ESP + 0x4],EBP
world_0047287a:
    MOV ECX,dword ptr [EBX + 0x4]
world_0047287d:
    LEA EDX,[ECX + 0x1]
world_00472880:
    MOV EAX,dword ptr [EBX]
world_00472882:
    CMP EDX,EAX
world_00472884:
    JG world_0047289c
world_00472886:
    ADD ECX,ECX
world_00472888:
    ADD ECX,ECX
world_0047288a:
    ADD ECX,dword ptr [EBX + 0x8]
world_0047288d:
    MOV EAX,dword ptr [ESP + 0x4]
world_00472891:
    MOV dword ptr [ECX],EAX
world_00472893:
    MOV EDX,dword ptr [EBX + 0x4]
world_00472896:
    INC EDX
world_00472897:
    MOV dword ptr [EBX + 0x4],EDX
world_0047289a:
    JMP world_004728f6
world_0047289c:
    JLE world_004728b8
world_0047289e:
    ADD ECX,0x8
world_004728a1:
    MOV EAX,0x80000001
world_004728a6:
    IMUL ECX
world_004728a8:
    ADD EDX,ECX
world_004728aa:
    SAR EDX,0x2
world_004728ad:
    SAR ECX,0x1f
world_004728b0:
    SUB EDX,ECX
world_004728b2:
    ADD EDX,EDX
world_004728b4:
    ADD EDX,EDX
world_004728b6:
    ADD EDX,EDX
world_004728b8:
    MOV EDI,dword ptr [EBX + 0xc]
world_004728bb:
    ADD EDX,EDX
world_004728bd:
    ADD EDX,EDX
world_004728bf:
    MOV EAX,dword ptr [EDI]
world_004728c1:
    MOV ECX,EDI
world_004728c3:
    PUSH EDX
world_004728c4:
    PUSH dword ptr [EBX + 0x8]
world_004728c7:
    CALL dword ptr [EAX + 0x20]
world_004728ca:
    MOV ESI,EAX
world_004728cc:
    MOV EAX,dword ptr [EDI]
world_004728ce:
    MOV ECX,EDI
world_004728d0:
    PUSH ESI
world_004728d1:
    CALL dword ptr [EAX + 0x8]
world_004728d4:
    TEST ESI,ESI
world_004728d6:
    JZ world_0047290f
world_004728d8:
    SHR EAX,0x2
world_004728db:
    MOV EDI,dword ptr [EBX + 0x4]
world_004728de:
    MOV dword ptr [EBX],EAX
world_004728e0:
    MOV dword ptr [EBX + 0x8],ESI
world_004728e3:
    ADD EDI,EDI
world_004728e5:
    ADD EDI,EDI
world_004728e7:
    ADD EDI,ESI
world_004728e9:
    MOV EAX,dword ptr [ESP + 0x4]
world_004728ed:
    MOV dword ptr [EDI],EAX
world_004728ef:
    MOV EDI,dword ptr [EBX + 0x4]
world_004728f2:
    INC EDI
world_004728f3:
    MOV dword ptr [EBX + 0x4],EDI
world_004728f6:
    MOV EAX,dword ptr [EBP + 0x250]
world_004728fc:
    OR EAX,0x800
world_00472901:
    MOV dword ptr [EBP + 0x250],EAX
world_00472907:
    ADD ESP,0x8
world_0047290a:
    POP EBX
world_0047290b:
    POP EBP
world_0047290c:
    POP ESI
world_0047290d:
    POP EDI
world_0047290e:
    RET
world_0047290f:
    LEA ECX,[EBX + 0x8]
world_00472912:
    LEA ESI,[EBX + 0x4]
world_00472915:
    LEA EAX,[ESP + 0x4]
world_00472919:
    PUSH 0x8
world_0047291b:
    MOV EDX,EBX
world_0047291d:
    PUSH EAX
world_0047291e:
    PUSH 0x4
world_00472920:
    PUSH 0x1
world_00472922:
    PUSH dword ptr [EBX + 0x4]
world_00472925:
    PUSH dword ptr [EBX + 0xc]
world_00472928:
    PUSH ESI
world_00472929:
    CALL worldInsertArray
world_0047292e:
    JMP world_004728f6
world_00472930:
    MOV ESI,EBX
world_00472932:
    SUB ESI,EDX
world_00472934:
    DEC ESI
world_00472935:
    TEST ESI,ESI
world_00472937:
    JLE world_0047295c
world_00472939:
    LEA ESI,[EAX + 0x4]
world_0047293c:
    LEA EBX,[EBX + EBX*0x1 + -0x2]
world_00472940:
    ADD EBX,EBX
world_00472942:
    NEG EDX
world_00472944:
    ADD EDX,EDX
world_00472946:
    ADD EDX,EDX
world_00472948:
    ADD EBX,EDX
world_0047294a:
    PUSH EBX
world_0047294b:
    PUSH ESI
world_0047294c:
    PUSH EAX
world_0047294d:
    CALL worldCopyBytes
world_00472952:
    ADD ESP,0xc
world_00472955:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931244]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_0047295b:
    DEC ECX
world_0047295c:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931244]
    MOV dword ptr [EDX],ECX
    POP EDX
world_00472962:
    JMP world_0047286e
