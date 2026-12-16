// Native 005618b8, source-only transcription from output/garage_ground_clone_and_segment_helpers.
native_005618b8:
    PUSH EDI
native_005618b9:
    PUSH ESI
native_005618ba:
    PUSH EBP
native_005618bb:
    PUSH EBX
native_005618bc:
    PUSH ESI
native_005618bd:
    MOV dword ptr [ESP],ECX
native_005618c0:
    MOV EAX,dword ptr [ESP + 0x18]
native_005618c4:
    MOV ESI,dword ptr [EAX]
native_005618c6:
    MOV EBP,dword ptr [EAX + 0x4]
native_005618c9:
    CMP ESI,EBP
native_005618cb:
    JLE native_005618d3
native_005618cd:
    MOV EAX,ESI
native_005618cf:
    MOV ESI,EBP
native_005618d1:
    MOV EBP,EAX
native_005618d3:
    XOR EBX,EBX
native_005618d5:
    MOV EAX,ECX
native_005618d7:
    MOV EAX,dword ptr [EAX + 0x4]
native_005618da:
    TEST EAX,EAX
native_005618dc:
    JLE native_0056190d
native_005618de:
    MOV EDX,ECX
native_005618e0:
    MOV ECX,dword ptr [EDX + 0x8]
native_005618e3:
    LEA EDI,[EBX + EBX*0x1]
native_005618e6:
    ADD EDI,EDI
native_005618e8:
    LEA EDX,[EDI + EDI*0x1]
native_005618eb:
    ADD EDX,EDI
native_005618ed:
    CMP ESI,dword ptr [EDX + ECX*0x1]
native_005618f0:
    JNZ native_005618ff
native_005618f2:
    CMP EBP,dword ptr [EDX + ECX*0x1 + 0x4]
native_005618f6:
    JNZ native_005618ff
native_005618f8:
    MOV EDI,0x1
native_005618fd:
    JMP native_00561901
native_005618ff:
    XOR EDI,EDI
native_00561901:
    TEST EDI,EDI
native_00561903:
    JNZ native_00561912
native_00561905:
    ADD EDX,0xc
native_00561908:
    INC EBX
native_00561909:
    CMP EBX,EAX
native_0056190b:
    JL native_005618ed
native_0056190d:
    MOV EBX,0xffffffff
native_00561912:
    TEST EBX,EBX
native_00561914:
    JL native_00561920
native_00561916:
    MOV EAX,EBX
native_00561918:
    POP ECX
native_00561919:
    POP EBX
native_0056191a:
    POP EBP
native_0056191b:
    POP ESI
native_0056191c:
    POP EDI
native_0056191d:
    RET 0x4
native_00561920:
    LEA EBX,[EAX + 0x1]
native_00561923:
    MOV EDX,dword ptr [ESP]
native_00561926:
    MOV EDX,dword ptr [EDX]
native_00561928:
    CMP EBX,EDX
native_0056192a:
    JG native_0056196c
native_0056192c:
    MOV EDX,dword ptr [ESP + 0x18]
native_00561930:
    TEST EDX,EDX
native_00561932:
    JZ native_0056195e
native_00561934:
    LEA ECX,[EAX + EAX*0x1]
native_00561937:
    ADD ECX,ECX
native_00561939:
    LEA EDX,[ECX + ECX*0x1]
native_0056193c:
    ADD EDX,ECX
native_0056193e:
    MOV EBX,dword ptr [ESP]
native_00561941:
    MOV EDI,dword ptr [ESP + 0x18]
native_00561945:
    ADD EDX,dword ptr [EBX + 0x8]
native_00561948:
    MOV EBP,dword ptr [EDI]
native_0056194a:
    MOV ESI,dword ptr [EDI + 0x4]
native_0056194d:
    MOV dword ptr [EDX],EBP
native_0056194f:
    MOV ECX,dword ptr [EDI + 0x8]
native_00561952:
    MOV dword ptr [EDX + 0x4],ESI
native_00561955:
    MOV dword ptr [EDX + 0x8],ECX
native_00561958:
    MOV EDX,EBX
native_0056195a:
    MOV EBX,dword ptr [EDX + 0x4]
native_0056195d:
    INC EBX
native_0056195e:
    MOV EDX,dword ptr [ESP]
native_00561961:
    MOV dword ptr [EDX + 0x4],EBX
native_00561964:
    POP ECX
native_00561965:
    POP EBX
native_00561966:
    POP EBP
native_00561967:
    POP ESI
native_00561968:
    POP EDI
native_00561969:
    RET 0x4
native_0056196c:
    JLE native_00561989
native_0056196e:
    ADD EBX,0x7
native_00561971:
    MOV EAX,0x80000001
native_00561976:
    IMUL EBX
native_00561978:
    ADD EDX,EBX
native_0056197a:
    SAR EDX,0x2
native_0056197d:
    SAR EBX,0x1f
native_00561980:
    SUB EDX,EBX
native_00561982:
    ADD EDX,EDX
native_00561984:
    ADD EDX,EDX
native_00561986:
    LEA EBX,[EDX + EDX*0x1]
native_00561989:
    MOV EDX,dword ptr [ESP]
native_0056198c:
    MOV EBP,dword ptr [EDX + 0xc]
native_0056198f:
    ADD EBX,EBX
native_00561991:
    ADD EBX,EBX
native_00561993:
    LEA EAX,[EBX + EBX*0x1]
native_00561996:
    ADD EAX,EBX
native_00561998:
    MOV EBX,dword ptr [EBP]
native_0056199b:
    MOV ECX,EBP
native_0056199d:
    PUSH EAX
native_0056199e:
    PUSH dword ptr [EDX + 0x8]
native_005619a1:
    CALL dword ptr [EBX + 0x20]
native_005619a4:
    MOV EBX,EAX
native_005619a6:
    MOV EDX,dword ptr [EBP]
native_005619a9:
    MOV ECX,EBP
native_005619ab:
    PUSH EBX
native_005619ac:
    CALL dword ptr [EDX + 0x8]
native_005619af:
    MOV EDX,EAX
native_005619b1:
    TEST EBX,EBX
native_005619b3:
    JZ native_00561a09
native_005619b5:
    MOV EAX,0xaaaaaaab
native_005619ba:
    MOV ECX,dword ptr [ESP]
native_005619bd:
    MOV EBP,dword ptr [ESP + 0x18]
native_005619c1:
    MUL EDX
native_005619c3:
    SHR EDX,0x3
native_005619c6:
    MOV dword ptr [ECX],EDX
native_005619c8:
    TEST EBP,EBP
native_005619ca:
    MOV dword ptr [ECX + 0x8],EBX
native_005619cd:
    MOV ECX,dword ptr [ECX + 0x4]
native_005619d0:
    MOV EAX,ECX
native_005619d2:
    JZ native_005619fa
native_005619d4:
    ADD ECX,ECX
native_005619d6:
    ADD ECX,ECX
native_005619d8:
    LEA EDX,[ECX + ECX*0x1]
native_005619db:
    ADD EDX,ECX
native_005619dd:
    ADD EDX,EBX
native_005619df:
    MOV EBP,dword ptr [ESP + 0x18]
native_005619e3:
    MOV ECX,dword ptr [EBP]
native_005619e6:
    MOV EBX,dword ptr [EBP + 0x4]
native_005619e9:
    MOV ESI,dword ptr [EBP + 0x8]
native_005619ec:
    MOV dword ptr [EDX],ECX
native_005619ee:
    MOV dword ptr [EDX + 0x4],EBX
native_005619f1:
    MOV dword ptr [EDX + 0x8],ESI
native_005619f4:
    MOV EDX,dword ptr [ESP]
native_005619f7:
    MOV ECX,dword ptr [EDX + 0x4]
native_005619fa:
    INC ECX
native_005619fb:
    MOV EDX,dword ptr [ESP]
native_005619fe:
    MOV dword ptr [EDX + 0x4],ECX
native_00561a01:
    POP ECX
native_00561a02:
    POP EBX
native_00561a03:
    POP EBP
native_00561a04:
    POP ESI
native_00561a05:
    POP EDI
native_00561a06:
    RET 0x4
native_00561a09:
    MOV EDX,dword ptr [ESP]
native_00561a0c:
    LEA ECX,[EDX + 0x8]
native_00561a0f:
    LEA EBX,[EDX + 0x4]
native_00561a12:
    PUSH 0x8
native_00561a14:
    MOV EAX,dword ptr [ESP + 0x1c]
native_00561a18:
    PUSH EAX
native_00561a19:
    PUSH 0xc
native_00561a1b:
    PUSH 0x1
native_00561a1d:
    PUSH dword ptr [EDX + 0x4]
native_00561a20:
    PUSH dword ptr [EDX + 0xc]
native_00561a23:
    PUSH EBX
native_00561a24:
    CALL factoryInsertArray
native_00561a29:
    POP ECX
native_00561a2a:
    POP EBX
native_00561a2b:
    POP EBP
native_00561a2c:
    POP ESI
native_00561a2d:
    POP EDI
native_00561a2e:
    RET 0x4
