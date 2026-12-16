// Native 0068c814, source transcription from output/garage_preparation_wheel_and_windows.
native_0068c814:
    SUB ESP,0x28
native_0068c817:
    MOV EDX,dword ptr [ESP + 0x2c]
native_0068c81b:
    XOR EAX,EAX
native_0068c81d:
    CMP dword ptr [ECX + 0x10],0x0
native_0068c821:
    JLE native_0068c983
native_0068c827:
    MOV dword ptr [ESP + 0x8],ECX
native_0068c82b:
    MOV dword ptr [ESP + 0xc],EBX
native_0068c82f:
    MOV dword ptr [ESP + 0x10],ESI
native_0068c833:
    MOV dword ptr [ESP + 0x14],EDI
native_0068c837:
    MOV dword ptr [ESP + 0x18],EBP
native_0068c83b:
    MOV ECX,dword ptr [ESP + 0x8]
native_0068c83f:
    MOV EBX,dword ptr [ECX + 0x14]
native_0068c842:
    MOV EBP,dword ptr [EBX + EAX*0x8]
native_0068c845:
    TEST EDX,EDX
native_0068c847:
    JL native_0068c98f
native_0068c84d:
    XOR EBX,EBX
native_0068c84f:
    MOV ESI,dword ptr [EBP + 0x1c]
native_0068c852:
    TEST ESI,ESI
native_0068c854:
    JLE native_0068c8cc
native_0068c856:
    MOV ECX,dword ptr [EBP + 0x20]
native_0068c859:
    LEA EDI,[EBX + EBX*0x1]
native_0068c85c:
    ADD EDI,EDI
native_0068c85e:
    ADD EDI,EDI
native_0068c860:
    SUB EDI,EBX
native_0068c862:
    ADD EDI,EDI
native_0068c864:
    ADD EDI,EDI
native_0068c866:
    ADD EDI,EDI
native_0068c868:
    LEA ECX,[ECX + EDI*0x1 + 0x4]
native_0068c86c:
    MOV dword ptr [ESP + 0x1c],ESI
native_0068c870:
    MOV dword ptr [ESP],EBP
native_0068c873:
    MOV dword ptr [ESP + 0x4],EAX
native_0068c877:
    XOR EDI,EDI
native_0068c879:
    MOV ESI,dword ptr [ECX]
native_0068c87b:
    TEST ESI,ESI
native_0068c87d:
    JLE native_0068c8b5
native_0068c87f:
    MOV EBP,dword ptr [ECX + 0x4]
native_0068c882:
    LEA EDX,[EDI + EDI*0x1]
native_0068c885:
    ADD EDX,EDX
native_0068c887:
    LEA EAX,[EDX + EDX*0x1]
native_0068c88a:
    ADD EAX,EDX
native_0068c88c:
    MOV EDX,dword ptr [ESP + 0x2c]
native_0068c890:
    MOV dword ptr [ESP + 0x24],ECX
native_0068c894:
    MOV dword ptr [ESP + 0x20],EBX
native_0068c898:
    LEA ECX,[EBP + EAX*0x1]
native_0068c89c:
    CMP EDX,dword ptr [ECX + 0x4]
native_0068c89f:
    JZ native_0068c993
native_0068c8a5:
    ADD EAX,0xc
native_0068c8a8:
    INC EDI
native_0068c8a9:
    CMP EDI,ESI
native_0068c8ab:
    JL native_0068c898
native_0068c8ad:
    MOV ECX,dword ptr [ESP + 0x24]
native_0068c8b1:
    MOV EBX,dword ptr [ESP + 0x20]
native_0068c8b5:
    ADD ECX,0x38
native_0068c8b8:
    INC EBX
native_0068c8b9:
    MOV EAX,dword ptr [ESP + 0x1c]
native_0068c8bd:
    CMP EBX,EAX
native_0068c8bf:
    JL native_0068c877
native_0068c8c1:
    MOV EBP,dword ptr [ESP]
native_0068c8c4:
    MOV EAX,dword ptr [ESP + 0x4]
native_0068c8c8:
    MOV EDX,dword ptr [ESP + 0x2c]
native_0068c8cc:
    XOR ECX,ECX
native_0068c8ce:
    TEST ECX,ECX
native_0068c8d0:
    JZ native_0068c8da
native_0068c8d2:
    MOVZX EBX,byte ptr [ESP + 0x30]
native_0068c8d7:
    MOV byte ptr [ECX + 0x8],BL
native_0068c8da:
    TEST EDX,EDX
native_0068c8dc:
    JL native_0068c98f
native_0068c8e2:
    XOR EBX,EBX
native_0068c8e4:
    MOV ESI,dword ptr [EBP + 0x1c]
native_0068c8e7:
    TEST ESI,ESI
native_0068c8e9:
    JLE native_0068c957
native_0068c8eb:
    MOV ECX,dword ptr [EBP + 0x20]
native_0068c8ee:
    LEA EBP,[EBX + EBX*0x1]
native_0068c8f1:
    ADD EBP,EBP
native_0068c8f3:
    ADD EBP,EBP
native_0068c8f5:
    SUB EBP,EBX
native_0068c8f7:
    ADD EBP,EBP
native_0068c8f9:
    ADD EBP,EBP
native_0068c8fb:
    ADD EBP,EBP
native_0068c8fd:
    LEA ECX,[ECX + EBP*0x1 + 0x14]
native_0068c901:
    MOV dword ptr [ESP + 0x24],ESI
native_0068c905:
    MOV dword ptr [ESP + 0x4],EAX
native_0068c909:
    XOR EDI,EDI
native_0068c90b:
    MOV ESI,dword ptr [ECX]
native_0068c90d:
    TEST ESI,ESI
native_0068c90f:
    JLE native_0068c943
native_0068c911:
    MOV EBP,dword ptr [ECX + 0x4]
native_0068c914:
    LEA EDX,[EDI + EDI*0x1]
native_0068c917:
    ADD EDX,EDX
native_0068c919:
    LEA EAX,[EDX + EDX*0x1]
native_0068c91c:
    ADD EAX,EDX
native_0068c91e:
    MOV EDX,dword ptr [ESP + 0x2c]
native_0068c922:
    MOV dword ptr [ESP + 0x1c],ECX
native_0068c926:
    MOV dword ptr [ESP + 0x20],EBX
native_0068c92a:
    LEA ECX,[EBP + EAX*0x1]
native_0068c92e:
    CMP EDX,dword ptr [ECX + 0x4]
native_0068c931:
    JZ native_0068c989
native_0068c933:
    ADD EAX,0xc
native_0068c936:
    INC EDI
native_0068c937:
    CMP EDI,ESI
native_0068c939:
    JL native_0068c92a
native_0068c93b:
    MOV ECX,dword ptr [ESP + 0x1c]
native_0068c93f:
    MOV EBX,dword ptr [ESP + 0x20]
native_0068c943:
    ADD ECX,0x38
native_0068c946:
    INC EBX
native_0068c947:
    MOV EAX,dword ptr [ESP + 0x24]
native_0068c94b:
    CMP EBX,EAX
native_0068c94d:
    JL native_0068c909
native_0068c94f:
    MOV EAX,dword ptr [ESP + 0x4]
native_0068c953:
    MOV EDX,dword ptr [ESP + 0x2c]
native_0068c957:
    XOR ECX,ECX
native_0068c959:
    TEST ECX,ECX
native_0068c95b:
    JZ native_0068c965
native_0068c95d:
    MOVZX EBX,byte ptr [ESP + 0x30]
native_0068c962:
    MOV byte ptr [ECX + 0x8],BL
native_0068c965:
    INC EAX
native_0068c966:
    MOV ECX,dword ptr [ESP + 0x8]
native_0068c96a:
    CMP EAX,dword ptr [ECX + 0x10]
native_0068c96d:
    JL native_0068c83b
native_0068c973:
    MOV EBX,dword ptr [ESP + 0xc]
native_0068c977:
    MOV ESI,dword ptr [ESP + 0x10]
native_0068c97b:
    MOV EDI,dword ptr [ESP + 0x14]
native_0068c97f:
    MOV EBP,dword ptr [ESP + 0x18]
native_0068c983:
    ADD ESP,0x28
native_0068c986:
    RET 0x8
native_0068c989:
    MOV EAX,dword ptr [ESP + 0x4]
native_0068c98d:
    JMP native_0068c959
native_0068c98f:
    XOR ECX,ECX
native_0068c991:
    JMP native_0068c959
native_0068c993:
    MOV EBP,dword ptr [ESP]
native_0068c996:
    MOV EAX,dword ptr [ESP + 0x4]
native_0068c99a:
    JMP native_0068c8ce
