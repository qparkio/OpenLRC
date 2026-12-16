__declspec(naked) void hardwareNative004010c4() {
    __asm {
hardware_004010c4_004010c4:
        RET 4
    }
}
__declspec(naked) void hardwareNative00401db0() {
    __asm {
hardware_00401db0_00401db0:
        MOV EAX, DWORD PTR [ECX + 8]
hardware_00401db0_00401db3:
        RET
    }
}
__declspec(naked) void hardwareNative0048fda8() {
    __asm {
hardware_0048fda8_0048fda8:
        XOR EAX, EAX
hardware_0048fda8_0048fdaa:
        RET 4
    }
}
__declspec(naked) void hardwareNative00544604() {
    __asm {
hardware_00544604_00544604:
        MOV DWORD PTR [ECX], offset hardwareTable009d8778
hardware_00544604_0054460a:
        TEST BYTE PTR [ESP + 4], 1
hardware_00544604_0054460f:
        JNE hardware_00544604_00544614
hardware_00544604_00544611:
        RET 4
hardware_00544604_00544614:
        CALL hardwareFreeAny
hardware_00544604_00544619:
        RET 4
    }
}
__declspec(naked) void hardwareNative0054461c() {
    __asm {
hardware_0054461c_0054461c:
        MOV DWORD PTR [ECX], offset hardwareTable009d8798
hardware_0054461c_00544622:
        RET
    }
}
__declspec(naked) void hardwareNative00544624() {
    __asm {
hardware_00544624_00544624:
        PUSH EBP
hardware_00544624_00544625:
        MOV EBP, ESP
hardware_00544624_00544627:
        PUSH -1
hardware_00544624_00544629:
        PUSH offset lrcHardwareInputHandler00544624
hardware_00544624_0054462e:
        MOV EAX, DWORD PTR FS:[0]
hardware_00544624_00544634:
        PUSH EAX
hardware_00544624_00544635:
        MOV DWORD PTR FS:[0], ESP
hardware_00544624_0054463c:
        SUB ESP, 020h
hardware_00544624_0054463f:
        MOV DWORD PTR [EBP - 010h], ESP
hardware_00544624_00544642:
        MOV DWORD PTR [EBP - 020h], EDI
hardware_00544624_00544645:
        MOV DWORD PTR [EBP - 01ch], ESI
hardware_00544624_00544648:
        MOV DWORD PTR [EBP - 018h], EBX
hardware_00544624_0054464b:
        MOV DWORD PTR [EBP - 014h], ECX
hardware_00544624_0054464e:
        MOV DWORD PTR [EBP - 02ch], ECX
hardware_00544624_00544651:
        MOV DWORD PTR [EBP - 4], 0
hardware_00544624_00544658:
        MOV DWORD PTR [EBP - 4], 1
hardware_00544624_0054465f:
        MOV DWORD PTR [EBP - 4], 2
hardware_00544624_00544666:
        MOV EAX, ECX
hardware_00544624_00544668:
        LEA EDX, [EAX + 0ch]
hardware_00544624_0054466b:
        MOV DWORD PTR [EBP - 024h], EDX
hardware_00544624_0054466e:
        MOV DWORD PTR [EBP - 4], 3
hardware_00544624_00544675:
        MOV DWORD PTR [EBP - 4], 1
hardware_00544624_0054467c:
        MOV EAX, DWORD PTR [EBP - 024h]
hardware_00544624_0054467f:
        MOV EDX, DWORD PTR [EAX + 8]
hardware_00544624_00544682:
        TEST EDX, EDX
hardware_00544624_00544684:
        JE hardware_00544624_0054468f
hardware_00544624_00544686:
        MOV ECX, DWORD PTR [EAX + 0ch]
hardware_00544624_00544689:
        MOV EAX, DWORD PTR [ECX]
hardware_00544624_0054468b:
        PUSH EDX
hardware_00544624_0054468c:
        CALL DWORD PTR [EAX + 024h]
hardware_00544624_0054468f:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_00544624_00544692:
        MOV DWORD PTR [EAX + 4], offset hardwareTable009d8798
hardware_00544624_00544699:
        MOV DWORD PTR [EBP - 4], 0ffffffffh
hardware_00544624_005446a0:
        TEST BYTE PTR [EBP + 8], 1
hardware_00544624_005446a4:
        MOV DWORD PTR [EAX], offset hardwareTable009d8778
hardware_00544624_005446aa:
        JNE hardware_00544624_005446bc
hardware_00544624_005446ac:
        MOV ECX, DWORD PTR [EBP - 0ch]
hardware_00544624_005446af:
        MOV DWORD PTR FS:[0], ECX
hardware_00544624_005446b6:
        MOV ESP, EBP
hardware_00544624_005446b8:
        POP EBP
hardware_00544624_005446b9:
        RET 4
hardware_00544624_005446bc:
        MOV ECX, EAX
hardware_00544624_005446be:
        CALL hardwareFreeAny
hardware_00544624_005446c3:
        JMP hardware_00544624_005446ac
    }
}
__declspec(naked) void hardwareNative005446c8() {
    __asm {
hardware_005446c8_005446c8:
        MOV DWORD PTR [ECX], offset hardwareTable009d8778
hardware_005446c8_005446ce:
        RET
    }
}
__declspec(naked) void hardwareNative0054473c() {
    __asm {
hardware_0054473c_0054473c:
        MOV ECX, DWORD PTR [ECX + 04ch]
hardware_0054473c_0054473f:
        MOV EAX, DWORD PTR [ECX]
hardware_0054473c_00544741:
        PUSH DWORD PTR [ESP + 4]
hardware_0054473c_00544745:
        CALL DWORD PTR [EAX + 0ch]
hardware_0054473c_00544748:
        RET 4
    }
}
__declspec(naked) void hardwareNative0054474c() {
    __asm {
hardware_0054474c_0054474c:
        MOV EAX, DWORD PTR [ECX + 04ch]
hardware_0054474c_0054474f:
        RET
    }
}
__declspec(naked) void hardwareNative00544750() {
    __asm {
hardware_00544750_00544750:
        MOV EAX, DWORD PTR [ECX + 8]
hardware_00544750_00544753:
        ADD EAX, 3
hardware_00544750_00544756:
        RET
    }
}
__declspec(naked) void hardwareNative00544758() {
    __asm {
hardware_00544758_00544758:
        PUSH EBP
hardware_00544758_00544759:
        MOV EBP, ESP
hardware_00544758_0054475b:
        PUSH -1
hardware_00544758_0054475d:
        PUSH offset lrcHardwareInputHandler00544758
hardware_00544758_00544762:
        MOV EAX, DWORD PTR FS:[0]
hardware_00544758_00544768:
        PUSH EAX
hardware_00544758_00544769:
        MOV DWORD PTR FS:[0], ESP
hardware_00544758_00544770:
        SUB ESP, 020h
hardware_00544758_00544773:
        MOV DWORD PTR [EBP - 010h], ESP
hardware_00544758_00544776:
        MOV DWORD PTR [EBP - 024h], EDI
hardware_00544758_00544779:
        MOV DWORD PTR [EBP - 020h], ESI
hardware_00544758_0054477c:
        MOV DWORD PTR [EBP - 01ch], EBX
hardware_00544758_0054477f:
        MOV DWORD PTR [EBP - 018h], ECX
hardware_00544758_00544782:
        MOV ECX, DWORD PTR [defaultAllocator]
hardware_00544758_00544788:
        MOV DWORD PTR [EBP - 028h], ECX
hardware_00544758_0054478b:
        MOV EAX, DWORD PTR [ECX]
hardware_00544758_0054478d:
        PUSH 050h
hardware_00544758_0054478f:
        CALL DWORD PTR [EAX + 010h]
hardware_00544758_00544792:
        MOV DWORD PTR [EBP - 014h], EAX
hardware_00544758_00544795:
        TEST EAX, EAX
hardware_00544758_00544797:
        MOV DWORD PTR [EBP - 02ch], EAX
hardware_00544758_0054479a:
        JE hardware_00544758_005447da
hardware_00544758_0054479c:
        MOV DWORD PTR [EBP - 4], 0
hardware_00544758_005447a3:
        MOV DWORD PTR [EAX], offset hardwareTable009d87b4
hardware_00544758_005447a9:
        MOV DWORD PTR [EBP - 4], 0ffffffffh
hardware_00544758_005447b0:
        MOV ECX, DWORD PTR [EBP + 8]
hardware_00544758_005447b3:
        MOV EBX, DWORD PTR [ECX]
hardware_00544758_005447b5:
        LEA EDX, [EAX + 4]
hardware_00544758_005447b8:
        PUSH 048h
hardware_00544758_005447ba:
        PUSH EDX
hardware_00544758_005447bb:
        CALL DWORD PTR [EBX + 4]
hardware_00544758_005447be:
        MOV EDX, DWORD PTR [EBP - 018h]
hardware_00544758_005447c1:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_00544758_005447c4:
        MOV DWORD PTR [EAX + 04ch], EDX
hardware_00544758_005447c7:
        MOV EBX, DWORD PTR [EBP - 01ch]
hardware_00544758_005447ca:
        MOV ECX, DWORD PTR [EBP - 0ch]
hardware_00544758_005447cd:
        MOV DWORD PTR FS:[0], ECX
hardware_00544758_005447d4:
        MOV ESP, EBP
hardware_00544758_005447d6:
        POP EBP
hardware_00544758_005447d7:
        RET 4
hardware_00544758_005447da:
        XOR EAX, EAX
hardware_00544758_005447dc:
        MOV DWORD PTR [EBP - 014h], EAX
hardware_00544758_005447df:
        JMP hardware_00544758_005447b0
    }
}
__declspec(naked) void hardwareNative005447e4() {
    __asm {
hardware_005447e4_005447e4:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_005447e4_005447e8:
        MOV DWORD PTR [ECX + 8], EAX
hardware_005447e4_005447eb:
        RET 4
    }
}
__declspec(naked) void hardwareNative005447f0() {
    __asm {
hardware_005447f0_005447f0:
        PUSH ESI
hardware_005447f0_005447f1:
        PUSH EBP
hardware_005447f0_005447f2:
        PUSH EBX
hardware_005447f0_005447f3:
        MOV EBP, ECX
hardware_005447f0_005447f5:
        MOV EBX, DWORD PTR [ESP + 010h]
hardware_005447f0_005447f9:
        PUSH EAX
        MOV EAX,dword ptr [hardwareRegistryCell]
        MOV ECX, DWORD PTR [EAX + 0]
        POP EAX
hardware_005447f0_005447ff:
        MOV EAX, DWORD PTR [ECX]
hardware_005447f0_00544801:
        PUSH DWORD PTR [EBP + 8]
hardware_005447f0_00544804:
        CALL DWORD PTR [EAX + 01ch]
hardware_005447f0_00544807:
        TEST EAX, EAX
hardware_005447f0_00544809:
        JE hardware_005447f0_0054490b
hardware_005447f0_0054480f:
        CMP EBX, 020h
hardware_005447f0_00544812:
        JGE hardware_005447f0_00544845
hardware_005447f0_00544814:
        MOV EDX, DWORD PTR [EAX]
hardware_005447f0_00544816:
        MOV ECX, EAX
hardware_005447f0_00544818:
        PUSH EBX
hardware_005447f0_00544819:
        CALL DWORD PTR [EDX + 014h]
hardware_005447f0_0054481c:
        TEST EAX, EAX
hardware_005447f0_0054481e:
        JE hardware_005447f0_005448de
hardware_005447f0_00544824:
        LEA EBX, [EBP + 0ch]
hardware_005447f0_00544827:
        MOV EDX, DWORD PTR [EBP + 8]
hardware_005447f0_0054482a:
        INC EDX
hardware_005447f0_0054482b:
        PUSH EAX
hardware_005447f0_0054482c:
        PUSH EDX
hardware_005447f0_0054482d:
        PUSH offset hardwareData009d8864
hardware_005447f0_00544832:
        PUSH 0100h
hardware_005447f0_00544837:
        PUSH EBX
hardware_005447f0_00544838:
        CALL hardwareFormatString
hardware_005447f0_0054483d:
        ADD ESP, 014h
hardware_005447f0_00544840:
        JMP hardware_005447f0_005448cb
hardware_005447f0_00544845:
        LEA ESI, [EBX - 020h]
hardware_005447f0_00544848:
        MOV EDX, DWORD PTR [EAX]
hardware_005447f0_0054484a:
        MOV ECX, ESI
hardware_005447f0_0054484c:
        SAR ECX, 1
hardware_005447f0_0054484e:
        SHR ECX, 01eh
hardware_005447f0_00544851:
        LEA EBX, [ECX + EBX - 020h]
hardware_005447f0_00544855:
        SAR EBX, 2
hardware_005447f0_00544858:
        MOV ECX, EAX
hardware_005447f0_0054485a:
        PUSH EBX
hardware_005447f0_0054485b:
        CALL DWORD PTR [EDX + 024h]
hardware_005447f0_0054485e:
        TEST EAX, EAX
hardware_005447f0_00544860:
        JE hardware_005447f0_00544901
hardware_005447f0_00544866:
        LEA EBX, [EBP + 0ch]
hardware_005447f0_00544869:
        MOV EDX, DWORD PTR [EBP + 8]
hardware_005447f0_0054486c:
        INC EDX
hardware_005447f0_0054486d:
        PUSH EAX
hardware_005447f0_0054486e:
        PUSH EDX
hardware_005447f0_0054486f:
        PUSH offset hardwareData009d8864
hardware_005447f0_00544874:
        PUSH 0100h
hardware_005447f0_00544879:
        PUSH EBX
hardware_005447f0_0054487a:
        CALL hardwareFormatString
hardware_005447f0_0054487f:
        ADD ESP, 014h
hardware_005447f0_00544882:
        MOV EAX, ESI
hardware_005447f0_00544884:
        CDQ
hardware_005447f0_00544885:
        XOR EAX, EDX
hardware_005447f0_00544887:
        SUB EAX, EDX
hardware_005447f0_00544889:
        AND EAX, 3
hardware_005447f0_0054488c:
        XOR EAX, EDX
hardware_005447f0_0054488e:
        SUB EAX, EDX
hardware_005447f0_00544890:
        TEST EAX, EAX
hardware_005447f0_00544892:
        JE hardware_005447f0_005448f3
hardware_005447f0_00544894:
        CMP EAX, 1
hardware_005447f0_00544897:
        JE hardware_005447f0_005448bf
hardware_005447f0_00544899:
        CMP EAX, 2
hardware_005447f0_0054489c:
        JNE hardware_005447f0_005448ac
hardware_005447f0_0054489e:
        PUSH offset hardwareData009d8880
hardware_005447f0_005448a3:
        MOV ECX, EBX
hardware_005447f0_005448a5:
        CALL hardwareAppendString
hardware_005447f0_005448aa:
        JMP hardware_005447f0_005448cb
hardware_005447f0_005448ac:
        CMP EAX, 3
hardware_005447f0_005448af:
        JNE hardware_005447f0_005448cb
hardware_005447f0_005448b1:
        PUSH offset hardwareData009d8888
hardware_005447f0_005448b6:
        MOV ECX, EBX
hardware_005447f0_005448b8:
        CALL hardwareAppendString
hardware_005447f0_005448bd:
        JMP hardware_005447f0_005448cb
hardware_005447f0_005448bf:
        PUSH offset hardwareData009d8878
hardware_005447f0_005448c4:
        MOV ECX, EBX
hardware_005447f0_005448c6:
        CALL hardwareAppendString
hardware_005447f0_005448cb:
        MOV EAX, DWORD PTR [EBX + 8]
hardware_005447f0_005448ce:
        TEST EAX, EAX
hardware_005447f0_005448d0:
        JE hardware_005447f0_005448e8
hardware_005447f0_005448d2:
        CMP DWORD PTR [EBX + 4], 0
hardware_005447f0_005448d6:
        JLE hardware_005447f0_005448e8
hardware_005447f0_005448d8:
        POP EBX
hardware_005447f0_005448d9:
        POP EBP
hardware_005447f0_005448da:
        POP ESI
hardware_005447f0_005448db:
        RET 4
hardware_005447f0_005448de:
        MOV EAX, offset hardwareData009d886c
hardware_005447f0_005448e3:
        JMP hardware_005447f0_00544824
hardware_005447f0_005448e8:
        MOV EAX, offset hardwareEmptyText
hardware_005447f0_005448ed:
        POP EBX
hardware_005447f0_005448ee:
        POP EBP
hardware_005447f0_005448ef:
        POP ESI
hardware_005447f0_005448f0:
        RET 4
hardware_005447f0_005448f3:
        PUSH offset hardwareData009d8874
hardware_005447f0_005448f8:
        MOV ECX, EBX
hardware_005447f0_005448fa:
        CALL hardwareAppendString
hardware_005447f0_005448ff:
        JMP hardware_005447f0_005448cb
hardware_005447f0_00544901:
        MOV EAX, offset hardwareData009d886c
hardware_005447f0_00544906:
        JMP hardware_005447f0_00544866
hardware_005447f0_0054490b:
        MOV EAX, offset hardwareData009d885c
hardware_005447f0_00544910:
        POP EBX
hardware_005447f0_00544911:
        POP EBP
hardware_005447f0_00544912:
        POP ESI
hardware_005447f0_00544913:
        RET 4
    }
}
__declspec(naked) void hardwareNative00544918() {
    __asm {
hardware_00544918_00544918:
        PUSH EAX
        MOV EAX,dword ptr [hardwareRegistryCell]
        MOV EDX, DWORD PTR [EAX + 0]
        POP EAX
hardware_00544918_0054491e:
        MOV EAX, DWORD PTR [EDX]
hardware_00544918_00544920:
        PUSH DWORD PTR [ECX + 4]
hardware_00544918_00544923:
        MOV ECX, EDX
hardware_00544918_00544925:
        CALL DWORD PTR [EAX + 01ch]
hardware_00544918_00544928:
        TEST EAX, EAX
hardware_00544918_0054492a:
        JE hardware_00544918_00544937
hardware_00544918_0054492c:
        MOV EDX, DWORD PTR [EAX]
hardware_00544918_0054492e:
        MOV ECX, EAX
hardware_00544918_00544930:
        CALL DWORD PTR [EDX + 4]
hardware_00544918_00544933:
        MOV EAX, DWORD PTR [EAX + 020h]
hardware_00544918_00544936:
        RET
hardware_00544918_00544937:
        XOR EAX, EAX
hardware_00544918_00544939:
        RET
    }
}
__declspec(naked) void hardwareNative0054493c() {
    __asm {
hardware_0054493c_0054493c:
        PUSH EBP
hardware_0054493c_0054493d:
        PUSH EBX
hardware_0054493c_0054493e:
        SUB ESP, 8
hardware_0054493c_00544941:
        MOV EBP, DWORD PTR [ESP + 014h]
hardware_0054493c_00544945:
        PUSH EDX
        MOV EDX,dword ptr [hardwareRegistryCell]
        MOV EAX, DWORD PTR [EDX + 0]
        POP EDX
hardware_0054493c_0054494a:
        MOV EDX, DWORD PTR [EAX]
hardware_0054493c_0054494c:
        PUSH DWORD PTR [ECX + 4]
hardware_0054493c_0054494f:
        MOV ECX, EAX
hardware_0054493c_00544951:
        CALL DWORD PTR [EDX + 01ch]
hardware_0054493c_00544954:
        MOV ECX, EAX
hardware_0054493c_00544956:
        TEST ECX, ECX
hardware_0054493c_00544958:
        JE hardware_0054493c_005449f4
hardware_0054493c_0054495e:
        CMP EBP, 020h
hardware_0054493c_00544961:
        JGE hardware_0054493c_00544971
hardware_0054493c_00544963:
        MOV EDX, DWORD PTR [ECX]
hardware_0054493c_00544965:
        PUSH EBP
hardware_0054493c_00544966:
        CALL DWORD PTR [EDX + 038h]
hardware_0054493c_00544969:
        ADD ESP, 8
hardware_0054493c_0054496c:
        POP EBX
hardware_0054493c_0054496d:
        POP EBP
hardware_0054493c_0054496e:
        RET 4
hardware_0054493c_00544971:
        LEA EAX, [EBP - 020h]
hardware_0054493c_00544974:
        MOV EDX, EAX
hardware_0054493c_00544976:
        SAR EDX, 1
hardware_0054493c_00544978:
        SHR EDX, 01eh
hardware_0054493c_0054497b:
        LEA EBP, [EDX + EBP - 020h]
hardware_0054493c_0054497f:
        SAR EBP, 2
hardware_0054493c_00544982:
        MOV EBX, EAX
hardware_0054493c_00544984:
        CDQ
hardware_0054493c_00544985:
        XOR EBX, EDX
hardware_0054493c_00544987:
        SUB EBX, EDX
hardware_0054493c_00544989:
        AND EBX, 3
hardware_0054493c_0054498c:
        XOR EBX, EDX
hardware_0054493c_0054498e:
        SUB EBX, EDX
hardware_0054493c_00544990:
        MOV EDX, DWORD PTR [ECX]
hardware_0054493c_00544992:
        PUSH EBP
hardware_0054493c_00544993:
        CALL DWORD PTR [EDX + 040h]
hardware_0054493c_00544996:
        TEST EAX, EAX
hardware_0054493c_00544998:
        JL hardware_0054493c_005449f4
hardware_0054493c_0054499a:
        LEA EBP, [ESP + 4]
hardware_0054493c_0054499e:
        MOV ECX, EAX
hardware_0054493c_005449a0:
        PUSH EBP
hardware_0054493c_005449a1:
        LEA EDX, [ESP + 4]
hardware_0054493c_005449a5:
        CALL hardwareNative00544a00
hardware_0054493c_005449aa:
        TEST EBX, EBX
hardware_0054493c_005449ac:
        JNE hardware_0054493c_005449c2
hardware_0054493c_005449ae:
        CMP DWORD PTR [ESP + 4], 0
hardware_0054493c_005449b3:
        JLE hardware_0054493c_005449d1
hardware_0054493c_005449b5:
        MOV EAX, 1
hardware_0054493c_005449ba:
        ADD ESP, 8
hardware_0054493c_005449bd:
        POP EBX
hardware_0054493c_005449be:
        POP EBP
hardware_0054493c_005449bf:
        RET 4
hardware_0054493c_005449c2:
        CMP EBX, 1
hardware_0054493c_005449c5:
        JE hardware_0054493c_005449ec
hardware_0054493c_005449c7:
        CMP EBX, 2
hardware_0054493c_005449ca:
        JE hardware_0054493c_005449e3
hardware_0054493c_005449cc:
        CMP EBX, 3
hardware_0054493c_005449cf:
        JE hardware_0054493c_005449db
hardware_0054493c_005449d1:
        XOR EAX, EAX
hardware_0054493c_005449d3:
        ADD ESP, 8
hardware_0054493c_005449d6:
        POP EBX
hardware_0054493c_005449d7:
        POP EBP
hardware_0054493c_005449d8:
        RET 4
hardware_0054493c_005449db:
        CMP DWORD PTR [ESP], 0
hardware_0054493c_005449df:
        JL hardware_0054493c_005449b5
hardware_0054493c_005449e1:
        JMP hardware_0054493c_005449d1
hardware_0054493c_005449e3:
        CMP DWORD PTR [ESP + 4], 0
hardware_0054493c_005449e8:
        JG hardware_0054493c_005449b5
hardware_0054493c_005449ea:
        JMP hardware_0054493c_005449d1
hardware_0054493c_005449ec:
        CMP DWORD PTR [ESP], 0
hardware_0054493c_005449f0:
        JG hardware_0054493c_005449b5
hardware_0054493c_005449f2:
        JMP hardware_0054493c_005449d1
hardware_0054493c_005449f4:
        XOR EAX, EAX
hardware_0054493c_005449f6:
        ADD ESP, 8
hardware_0054493c_005449f9:
        POP EBX
hardware_0054493c_005449fa:
        POP EBP
hardware_0054493c_005449fb:
        RET 4
    }
}
__declspec(naked) void hardwareNative00544a00() {
    __asm {
hardware_00544a00_00544a00:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_00544a00_00544a04:
        TEST ECX, ECX
hardware_00544a00_00544a06:
        MOV DWORD PTR [EDX], 0
hardware_00544a00_00544a0c:
        JL hardware_00544a00_00544a7e
hardware_00544a00_00544a0e:
        CMP ECX, 01770h
hardware_00544a00_00544a14:
        JL hardware_00544a00_00544a46
hardware_00544a00_00544a16:
        CMP ECX, 07530h
hardware_00544a00_00544a1c:
        JG hardware_00544a00_00544a46
hardware_00544a00_00544a1e:
        CMP ECX, 02ee0h
hardware_00544a00_00544a24:
        JLE hardware_00544a00_00544a3e
hardware_00544a00_00544a26:
        CMP ECX, 05dc0h
hardware_00544a00_00544a2c:
        JGE hardware_00544a00_00544a36
hardware_00544a00_00544a2e:
        MOV DWORD PTR [EAX], 0ffffffffh
hardware_00544a00_00544a34:
        JMP hardware_00544a00_00544a54
hardware_00544a00_00544a36:
        MOV DWORD PTR [EAX], 0
hardware_00544a00_00544a3c:
        JMP hardware_00544a00_00544a75
hardware_00544a00_00544a3e:
        MOV DWORD PTR [EAX], 0
hardware_00544a00_00544a44:
        JMP hardware_00544a00_00544a5c
hardware_00544a00_00544a46:
        MOV DWORD PTR [EAX], 1
hardware_00544a00_00544a4c:
        CMP ECX, 0bb8h
hardware_00544a00_00544a52:
        JLE hardware_00544a00_00544a7b
hardware_00544a00_00544a54:
        CMP ECX, 03a98h
hardware_00544a00_00544a5a:
        JGE hardware_00544a00_00544a65
hardware_00544a00_00544a5c:
        MOV DWORD PTR [EDX], 1
hardware_00544a00_00544a62:
        RET 4
hardware_00544a00_00544a65:
        CMP ECX, 05208h
hardware_00544a00_00544a6b:
        JLE hardware_00544a00_00544a7b
hardware_00544a00_00544a6d:
        CMP ECX, 080e8h
hardware_00544a00_00544a73:
        JGE hardware_00544a00_00544a7b
hardware_00544a00_00544a75:
        MOV DWORD PTR [EDX], 0ffffffffh
hardware_00544a00_00544a7b:
        RET 4
hardware_00544a00_00544a7e:
        MOV DWORD PTR [EAX], 0
hardware_00544a00_00544a84:
        RET 4
    }
}
__declspec(naked) void hardwareNative00544a88() {
    __asm {
hardware_00544a88_00544a88:
        PUSH EDI
hardware_00544a88_00544a89:
        PUSH ESI
hardware_00544a88_00544a8a:
        PUSH EBP
hardware_00544a88_00544a8b:
        PUSH EBX
hardware_00544a88_00544a8c:
        SUB ESP, 0a4h
hardware_00544a88_00544a92:
        MOV ECX, DWORD PTR [ESP + 0b8h]
hardware_00544a88_00544a99:
        MOV EAX, DWORD PTR [ECX]
hardware_00544a88_00544a9b:
        CALL DWORD PTR [EAX + 4]
hardware_00544a88_00544a9e:
        MOV EDX, EAX
hardware_00544a88_00544aa0:
        MOV EBX, DWORD PTR [EDX + 020h]
hardware_00544a88_00544aa3:
        MOV EAX, DWORD PTR [EDX + 024h]
hardware_00544a88_00544aa6:
        CMP EBX, EAX
hardware_00544a88_00544aa8:
        JNE hardware_00544a88_00544f4c
hardware_00544a88_00544aae:
        XOR EAX, EAX
hardware_00544a88_00544ab0:
        XOR EBX, EBX
hardware_00544a88_00544ab2:
        MOV ESI, EAX
hardware_00544a88_00544ab4:
        MOV EDI, EDX
hardware_00544a88_00544ab6:
        MOV EDX, DWORD PTR [EDI + ESI*4 + 038h]
hardware_00544a88_00544aba:
        MOV EAX, DWORD PTR [EDI + ESI*4 + 028h]
hardware_00544a88_00544abe:
        CMP EAX, EDX
hardware_00544a88_00544ac0:
        JE hardware_00544a88_00544f32
hardware_00544a88_00544ac6:
        XOR EBP, EBP
hardware_00544a88_00544ac8:
        XOR ECX, ECX
hardware_00544a88_00544aca:
        TEST EAX, EAX
hardware_00544a88_00544acc:
        MOV DWORD PTR [ESP + 0ch], ECX
hardware_00544a88_00544ad0:
        JL hardware_00544a88_00544b38
hardware_00544a88_00544ad2:
        CMP EAX, 01770h
hardware_00544a88_00544ad7:
        JL hardware_00544a88_00544ae0
hardware_00544a88_00544ad9:
        CMP EAX, 07530h
hardware_00544a88_00544ade:
        JLE hardware_00544a88_00544af9
hardware_00544a88_00544ae0:
        MOV ECX, 1
hardware_00544a88_00544ae5:
        CMP EAX, 0bb8h
hardware_00544a88_00544aea:
        MOV DWORD PTR [ESP + 0ch], ECX
hardware_00544a88_00544aee:
        JG hardware_00544a88_00544b10
hardware_00544a88_00544af0:
        CMP EAX, 05208h
hardware_00544a88_00544af5:
        JG hardware_00544a88_00544b25
hardware_00544a88_00544af7:
        JMP hardware_00544a88_00544b38
hardware_00544a88_00544af9:
        CMP EAX, 02ee0h
hardware_00544a88_00544afe:
        JLE hardware_00544a88_00544b2c
hardware_00544a88_00544b00:
        CMP EAX, 05dc0h
hardware_00544a88_00544b05:
        JGE hardware_00544a88_00544b25
hardware_00544a88_00544b07:
        MOV ECX, 0ffffffffh
hardware_00544a88_00544b0c:
        MOV DWORD PTR [ESP + 0ch], ECX
hardware_00544a88_00544b10:
        CMP EAX, 03a98h
hardware_00544a88_00544b15:
        JL hardware_00544a88_00544b33
hardware_00544a88_00544b17:
        CMP EAX, 05208h
hardware_00544a88_00544b1c:
        JLE hardware_00544a88_00544b38
hardware_00544a88_00544b1e:
        CMP EAX, 080e8h
hardware_00544a88_00544b23:
        JGE hardware_00544a88_00544b38
hardware_00544a88_00544b25:
        MOV EBP, 0ffffffffh
hardware_00544a88_00544b2a:
        JMP hardware_00544a88_00544b38
hardware_00544a88_00544b2c:
        CMP EAX, 0bb8h
hardware_00544a88_00544b31:
        JLE hardware_00544a88_00544b38
hardware_00544a88_00544b33:
        MOV EBP, 1
hardware_00544a88_00544b38:
        XOR ECX, ECX
hardware_00544a88_00544b3a:
        TEST EDX, EDX
hardware_00544a88_00544b3c:
        MOV DWORD PTR [ESP + 010h], ECX
hardware_00544a88_00544b40:
        JL hardware_00544a88_0054503c
hardware_00544a88_00544b46:
        CMP EDX, 01770h
hardware_00544a88_00544b4c:
        JL hardware_00544a88_00544b56
hardware_00544a88_00544b4e:
        CMP EDX, 07530h
hardware_00544a88_00544b54:
        JLE hardware_00544a88_00544b7c
hardware_00544a88_00544b56:
        MOV ECX, 1
hardware_00544a88_00544b5b:
        CMP EDX, 0bb8h
hardware_00544a88_00544b61:
        MOV DWORD PTR [ESP + 010h], ECX
hardware_00544a88_00544b65:
        JG hardware_00544a88_00544b95
hardware_00544a88_00544b67:
        CMP EDX, 05208h
hardware_00544a88_00544b6d:
        JG hardware_00544a88_00544bbe
hardware_00544a88_00544b6f:
        TEST EBP, EBP
hardware_00544a88_00544b71:
        JNE hardware_00544a88_00544cbf
hardware_00544a88_00544b77:
        JMP hardware_00544a88_00544d8c
hardware_00544a88_00544b7c:
        CMP EDX, 02ee0h
hardware_00544a88_00544b82:
        JLE hardware_00544a88_00544bcd
hardware_00544a88_00544b84:
        CMP EDX, 05dc0h
hardware_00544a88_00544b8a:
        JGE hardware_00544a88_00544bbe
hardware_00544a88_00544b8c:
        MOV ECX, 0ffffffffh
hardware_00544a88_00544b91:
        MOV DWORD PTR [ESP + 010h], ECX
hardware_00544a88_00544b95:
        CMP EDX, 03a98h
hardware_00544a88_00544b9b:
        JL hardware_00544a88_00544bd9
hardware_00544a88_00544b9d:
        CMP EDX, 05208h
hardware_00544a88_00544ba3:
        JLE hardware_00544a88_00544cb7
hardware_00544a88_00544ba9:
        CMP EDX, 080e8h
hardware_00544a88_00544baf:
        JL hardware_00544a88_00544bbe
hardware_00544a88_00544bb1:
        TEST EBP, EBP
hardware_00544a88_00544bb3:
        JNE hardware_00544a88_00544cbf
hardware_00544a88_00544bb9:
        JMP hardware_00544a88_00544d8c
hardware_00544a88_00544bbe:
        MOV ECX, 0ffffffffh
hardware_00544a88_00544bc3:
        CMP EBP, -1
hardware_00544a88_00544bc6:
        JNE hardware_00544a88_00544be7
hardware_00544a88_00544bc8:
        JMP hardware_00544a88_00544d8c
hardware_00544a88_00544bcd:
        CMP EDX, 0bb8h
hardware_00544a88_00544bd3:
        JLE hardware_00544a88_00544cb7
hardware_00544a88_00544bd9:
        MOV ECX, 1
hardware_00544a88_00544bde:
        CMP EBP, 1
hardware_00544a88_00544be1:
        JE hardware_00544a88_00544d8c
hardware_00544a88_00544be7:
        TEST ECX, ECX
hardware_00544a88_00544be9:
        JGE hardware_00544a88_00544bf6
hardware_00544a88_00544beb:
        MOV ECX, 1
hardware_00544a88_00544bf0:
        MOV DWORD PTR [ESP + 4], ECX
hardware_00544a88_00544bf4:
        JMP hardware_00544a88_00544bfc
hardware_00544a88_00544bf6:
        XOR ECX, ECX
hardware_00544a88_00544bf8:
        MOV DWORD PTR [ESP + 4], ECX
hardware_00544a88_00544bfc:
        MOV ECX, DWORD PTR [ESP + 0b8h]
hardware_00544a88_00544c03:
        MOV EAX, DWORD PTR [ECX]
hardware_00544a88_00544c05:
        CALL DWORD PTR [EAX + 4]
hardware_00544a88_00544c08:
        MOV DWORD PTR [ESP], EAX
hardware_00544a88_00544c0b:
        MOV ECX,dword ptr [hardwareJoystickEventCell]
        LEA ECX,[ECX + 0]
hardware_00544a88_00544c10:
        CALL hardwareBeginEvent
hardware_00544a88_00544c15:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00544a88_00544c19:
        CALL hardwareCurrentWindow
hardware_00544a88_00544c1e:
        MOV ECX, EAX
hardware_00544a88_00544c20:
        CALL FindGameGuiWindow
hardware_00544a88_00544c25:
        MOV DWORD PTR [ESP + 084h], EAX
hardware_00544a88_00544c2c:
        MOV ECX, DWORD PTR [ESP + 8]
hardware_00544a88_00544c30:
        MOV EAX, DWORD PTR [ESP + 0bch]
hardware_00544a88_00544c37:
        MOV DWORD PTR [ESP + 070h], ECX
hardware_00544a88_00544c3b:
        LEA EAX, [EAX + 3]
hardware_00544a88_00544c3e:
        LEA EDX, [ESP + 074h]
hardware_00544a88_00544c42:
        MOV DWORD PTR [ESP + 074h], EAX
hardware_00544a88_00544c46:
        MOV EAX, DWORD PTR [ECX]
hardware_00544a88_00544c48:
        PUSH 4
hardware_00544a88_00544c4a:
        PUSH EDX
hardware_00544a88_00544c4b:
        CALL DWORD PTR [EAX + 4]
hardware_00544a88_00544c4e:
        PUSH EDX
        MOV EDX,dword ptr [hardwareButtonUpCell]
        MOV EAX, DWORD PTR [EDX + 0]
        POP EDX
hardware_00544a88_00544c53:
        MOV ECX, DWORD PTR [ESP + 8]
hardware_00544a88_00544c57:
        LEA EDX, [ESP + 06ch]
hardware_00544a88_00544c5b:
        MOV DWORD PTR [ESP + 068h], ECX
hardware_00544a88_00544c5f:
        MOV DWORD PTR [ESP + 06ch], EAX
hardware_00544a88_00544c63:
        MOV EAX, DWORD PTR [ECX]
hardware_00544a88_00544c65:
        PUSH 4
hardware_00544a88_00544c67:
        PUSH EDX
hardware_00544a88_00544c68:
        CALL DWORD PTR [EAX + 4]
hardware_00544a88_00544c6b:
        MOV ECX, DWORD PTR [ESP + 8]
hardware_00544a88_00544c6f:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_00544a88_00544c73:
        ADD EAX, EAX
hardware_00544a88_00544c75:
        MOV DWORD PTR [ESP + 060h], ECX
hardware_00544a88_00544c79:
        LEA EAX, [EBX + EAX + 021h]
hardware_00544a88_00544c7d:
        LEA EDX, [ESP + 064h]
hardware_00544a88_00544c81:
        MOV DWORD PTR [ESP + 064h], EAX
hardware_00544a88_00544c85:
        MOV EAX, DWORD PTR [ECX]
hardware_00544a88_00544c87:
        PUSH 4
hardware_00544a88_00544c89:
        PUSH EDX
hardware_00544a88_00544c8a:
        CALL DWORD PTR [EAX + 4]
hardware_00544a88_00544c8d:
        MOV ECX, DWORD PTR [ESP + 8]
hardware_00544a88_00544c91:
        MOV EAX, DWORD PTR [ECX]
hardware_00544a88_00544c93:
        LEA EDX, [ESP + 084h]
hardware_00544a88_00544c9a:
        PUSH 4
hardware_00544a88_00544c9c:
        PUSH EDX
hardware_00544a88_00544c9d:
        CALL DWORD PTR [EAX + 4]
hardware_00544a88_00544ca0:
        MOV ECX, DWORD PTR [ESP + 8]
hardware_00544a88_00544ca4:
        MOV EAX, DWORD PTR [ECX]
hardware_00544a88_00544ca6:
        PUSH 048h
hardware_00544a88_00544ca8:
        MOV EDX, DWORD PTR [ESP + 4]
hardware_00544a88_00544cac:
        PUSH EDX
hardware_00544a88_00544cad:
        CALL DWORD PTR [EAX + 4]
hardware_00544a88_00544cb0:
        CALL hardwareEndEvent
hardware_00544a88_00544cb5:
        JMP hardware_00544a88_00544cbf
hardware_00544a88_00544cb7:
        TEST EBP, EBP
hardware_00544a88_00544cb9:
        JE hardware_00544a88_00544d8c
hardware_00544a88_00544cbf:
        TEST EBP, EBP
hardware_00544a88_00544cc1:
        JE hardware_00544a88_00544d8c
hardware_00544a88_00544cc7:
        JGE hardware_00544a88_00544cd4
hardware_00544a88_00544cc9:
        MOV ECX, 1
hardware_00544a88_00544cce:
        MOV DWORD PTR [ESP + 4], ECX
hardware_00544a88_00544cd2:
        JMP hardware_00544a88_00544cda
hardware_00544a88_00544cd4:
        XOR ECX, ECX
hardware_00544a88_00544cd6:
        MOV DWORD PTR [ESP + 4], ECX
hardware_00544a88_00544cda:
        MOV ECX, DWORD PTR [ESP + 0b8h]
hardware_00544a88_00544ce1:
        MOV EBP, DWORD PTR [ECX]
hardware_00544a88_00544ce3:
        CALL DWORD PTR [EBP + 4]
hardware_00544a88_00544ce6:
        MOV DWORD PTR [ESP], EAX
hardware_00544a88_00544ce9:
        MOV ECX,dword ptr [hardwareJoystickEventCell]
        LEA ECX,[ECX + 0]
hardware_00544a88_00544cee:
        CALL hardwareBeginEvent
hardware_00544a88_00544cf3:
        MOV EBP, EAX
hardware_00544a88_00544cf5:
        CALL hardwareCurrentWindow
hardware_00544a88_00544cfa:
        MOV ECX, EAX
hardware_00544a88_00544cfc:
        CALL FindGameGuiWindow
hardware_00544a88_00544d01:
        MOV DWORD PTR [ESP + 080h], EAX
hardware_00544a88_00544d08:
        MOV EAX, DWORD PTR [ESP + 0bch]
hardware_00544a88_00544d0f:
        LEA EAX, [EAX + 3]
hardware_00544a88_00544d12:
        MOV DWORD PTR [ESP + 058h], EBP
hardware_00544a88_00544d16:
        MOV ECX, EBP
hardware_00544a88_00544d18:
        MOV DWORD PTR [ESP + 05ch], EAX
hardware_00544a88_00544d1c:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544d1f:
        LEA EAX, [ESP + 05ch]
hardware_00544a88_00544d23:
        PUSH 4
hardware_00544a88_00544d25:
        PUSH EAX
hardware_00544a88_00544d26:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544d29:
        PUSH EDX
        MOV EDX,dword ptr [hardwareButtonDownCell]
        MOV EAX, DWORD PTR [EDX + 0]
        POP EDX
hardware_00544a88_00544d2e:
        MOV ECX, EBP
hardware_00544a88_00544d30:
        MOV DWORD PTR [ESP + 050h], EBP
hardware_00544a88_00544d34:
        MOV DWORD PTR [ESP + 054h], EAX
hardware_00544a88_00544d38:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544d3b:
        LEA EAX, [ESP + 054h]
hardware_00544a88_00544d3f:
        PUSH 4
hardware_00544a88_00544d41:
        PUSH EAX
hardware_00544a88_00544d42:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544d45:
        MOV DWORD PTR [ESP + 048h], EBP
hardware_00544a88_00544d49:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_00544a88_00544d4d:
        ADD EAX, EAX
hardware_00544a88_00544d4f:
        LEA EAX, [EBX + EAX + 021h]
hardware_00544a88_00544d53:
        MOV ECX, EBP
hardware_00544a88_00544d55:
        MOV DWORD PTR [ESP + 04ch], EAX
hardware_00544a88_00544d59:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544d5c:
        LEA EAX, [ESP + 04ch]
hardware_00544a88_00544d60:
        PUSH 4
hardware_00544a88_00544d62:
        PUSH EAX
hardware_00544a88_00544d63:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544d66:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544d69:
        LEA EAX, [ESP + 080h]
hardware_00544a88_00544d70:
        MOV ECX, EBP
hardware_00544a88_00544d72:
        PUSH 4
hardware_00544a88_00544d74:
        PUSH EAX
hardware_00544a88_00544d75:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544d78:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544d7b:
        MOV ECX, EBP
hardware_00544a88_00544d7d:
        PUSH 048h
hardware_00544a88_00544d7f:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_00544a88_00544d83:
        PUSH EAX
hardware_00544a88_00544d84:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544d87:
        CALL hardwareEndEvent
hardware_00544a88_00544d8c:
        MOV ECX, DWORD PTR [ESP + 0ch]
hardware_00544a88_00544d90:
        MOV EBP, DWORD PTR [ESP + 010h]
hardware_00544a88_00544d94:
        CMP ECX, EBP
hardware_00544a88_00544d96:
        JE hardware_00544a88_00544f32
hardware_00544a88_00544d9c:
        MOV ECX, EBP
hardware_00544a88_00544d9e:
        TEST ECX, ECX
hardware_00544a88_00544da0:
        JE hardware_00544a88_00544e67
hardware_00544a88_00544da6:
        TEST ECX, ECX
hardware_00544a88_00544da8:
        JGE hardware_00544a88_00544db5
hardware_00544a88_00544daa:
        MOV ECX, 1
hardware_00544a88_00544daf:
        MOV DWORD PTR [ESP + 4], ECX
hardware_00544a88_00544db3:
        JMP hardware_00544a88_00544dbb
hardware_00544a88_00544db5:
        XOR ECX, ECX
hardware_00544a88_00544db7:
        MOV DWORD PTR [ESP + 4], ECX
hardware_00544a88_00544dbb:
        MOV ECX, DWORD PTR [ESP + 0b8h]
hardware_00544a88_00544dc2:
        MOV EBP, DWORD PTR [ECX]
hardware_00544a88_00544dc4:
        CALL DWORD PTR [EBP + 4]
hardware_00544a88_00544dc7:
        MOV DWORD PTR [ESP], EAX
hardware_00544a88_00544dca:
        MOV ECX,dword ptr [hardwareJoystickEventCell]
        LEA ECX,[ECX + 0]
hardware_00544a88_00544dcf:
        CALL hardwareBeginEvent
hardware_00544a88_00544dd4:
        MOV EBP, EAX
hardware_00544a88_00544dd6:
        CALL hardwareCurrentWindow
hardware_00544a88_00544ddb:
        MOV ECX, EAX
hardware_00544a88_00544ddd:
        CALL FindGameGuiWindow
hardware_00544a88_00544de2:
        MOV DWORD PTR [ESP + 07ch], EAX
hardware_00544a88_00544de6:
        MOV EAX, DWORD PTR [ESP + 0bch]
hardware_00544a88_00544ded:
        LEA EAX, [EAX + 3]
hardware_00544a88_00544df0:
        MOV DWORD PTR [ESP + 040h], EBP
hardware_00544a88_00544df4:
        MOV ECX, EBP
hardware_00544a88_00544df6:
        MOV DWORD PTR [ESP + 044h], EAX
hardware_00544a88_00544dfa:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544dfd:
        LEA EAX, [ESP + 044h]
hardware_00544a88_00544e01:
        PUSH 4
hardware_00544a88_00544e03:
        PUSH EAX
hardware_00544a88_00544e04:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544e07:
        PUSH EDX
        MOV EDX,dword ptr [hardwareButtonUpCell]
        MOV EAX, DWORD PTR [EDX + 0]
        POP EDX
hardware_00544a88_00544e0c:
        MOV ECX, EBP
hardware_00544a88_00544e0e:
        MOV DWORD PTR [ESP + 038h], EBP
hardware_00544a88_00544e12:
        MOV DWORD PTR [ESP + 03ch], EAX
hardware_00544a88_00544e16:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544e19:
        LEA EAX, [ESP + 03ch]
hardware_00544a88_00544e1d:
        PUSH 4
hardware_00544a88_00544e1f:
        PUSH EAX
hardware_00544a88_00544e20:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544e23:
        MOV DWORD PTR [ESP + 030h], EBP
hardware_00544a88_00544e27:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_00544a88_00544e2b:
        ADD EAX, EAX
hardware_00544a88_00544e2d:
        LEA EAX, [EBX + EAX + 020h]
hardware_00544a88_00544e31:
        MOV ECX, EBP
hardware_00544a88_00544e33:
        MOV DWORD PTR [ESP + 034h], EAX
hardware_00544a88_00544e37:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544e3a:
        LEA EAX, [ESP + 034h]
hardware_00544a88_00544e3e:
        PUSH 4
hardware_00544a88_00544e40:
        PUSH EAX
hardware_00544a88_00544e41:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544e44:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544e47:
        LEA EAX, [ESP + 07ch]
hardware_00544a88_00544e4b:
        MOV ECX, EBP
hardware_00544a88_00544e4d:
        PUSH 4
hardware_00544a88_00544e4f:
        PUSH EAX
hardware_00544a88_00544e50:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544e53:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544e56:
        MOV ECX, EBP
hardware_00544a88_00544e58:
        PUSH 048h
hardware_00544a88_00544e5a:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_00544a88_00544e5e:
        PUSH EAX
hardware_00544a88_00544e5f:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544e62:
        CALL hardwareEndEvent
hardware_00544a88_00544e67:
        MOV ECX, DWORD PTR [ESP + 0ch]
hardware_00544a88_00544e6b:
        TEST ECX, ECX
hardware_00544a88_00544e6d:
        JE hardware_00544a88_00544f32
hardware_00544a88_00544e73:
        TEST ECX, ECX
hardware_00544a88_00544e75:
        JGE hardware_00544a88_00544e81
hardware_00544a88_00544e77:
        MOV ECX, 1
hardware_00544a88_00544e7c:
        MOV DWORD PTR [ESP], ECX
hardware_00544a88_00544e7f:
        JMP hardware_00544a88_00544e86
hardware_00544a88_00544e81:
        XOR ECX, ECX
hardware_00544a88_00544e83:
        MOV DWORD PTR [ESP], ECX
hardware_00544a88_00544e86:
        MOV ECX, DWORD PTR [ESP + 0b8h]
hardware_00544a88_00544e8d:
        MOV EBP, DWORD PTR [ECX]
hardware_00544a88_00544e8f:
        CALL DWORD PTR [EBP + 4]
hardware_00544a88_00544e92:
        MOV DWORD PTR [ESP + 4], EAX
hardware_00544a88_00544e96:
        MOV ECX,dword ptr [hardwareJoystickEventCell]
        LEA ECX,[ECX + 0]
hardware_00544a88_00544e9b:
        CALL hardwareBeginEvent
hardware_00544a88_00544ea0:
        MOV EBP, EAX
hardware_00544a88_00544ea2:
        CALL hardwareCurrentWindow
hardware_00544a88_00544ea7:
        MOV ECX, EAX
hardware_00544a88_00544ea9:
        CALL FindGameGuiWindow
hardware_00544a88_00544eae:
        MOV DWORD PTR [ESP + 078h], EAX
hardware_00544a88_00544eb2:
        MOV EAX, DWORD PTR [ESP + 0bch]
hardware_00544a88_00544eb9:
        LEA EAX, [EAX + 3]
hardware_00544a88_00544ebc:
        MOV DWORD PTR [ESP + 028h], EBP
hardware_00544a88_00544ec0:
        MOV ECX, EBP
hardware_00544a88_00544ec2:
        MOV DWORD PTR [ESP + 02ch], EAX
hardware_00544a88_00544ec6:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544ec9:
        LEA EAX, [ESP + 02ch]
hardware_00544a88_00544ecd:
        PUSH 4
hardware_00544a88_00544ecf:
        PUSH EAX
hardware_00544a88_00544ed0:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544ed3:
        PUSH EDX
        MOV EDX,dword ptr [hardwareButtonDownCell]
        MOV EAX, DWORD PTR [EDX + 0]
        POP EDX
hardware_00544a88_00544ed8:
        MOV ECX, EBP
hardware_00544a88_00544eda:
        MOV DWORD PTR [ESP + 020h], EBP
hardware_00544a88_00544ede:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00544a88_00544ee2:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544ee5:
        LEA EAX, [ESP + 024h]
hardware_00544a88_00544ee9:
        PUSH 4
hardware_00544a88_00544eeb:
        PUSH EAX
hardware_00544a88_00544eec:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544eef:
        MOV DWORD PTR [ESP + 018h], EBP
hardware_00544a88_00544ef3:
        MOV EAX, DWORD PTR [ESP]
hardware_00544a88_00544ef6:
        ADD EAX, EAX
hardware_00544a88_00544ef8:
        LEA EAX, [EBX + EAX + 020h]
hardware_00544a88_00544efc:
        MOV ECX, EBP
hardware_00544a88_00544efe:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00544a88_00544f02:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544f05:
        LEA EAX, [ESP + 01ch]
hardware_00544a88_00544f09:
        PUSH 4
hardware_00544a88_00544f0b:
        PUSH EAX
hardware_00544a88_00544f0c:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544f0f:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544f12:
        LEA EAX, [ESP + 078h]
hardware_00544a88_00544f16:
        MOV ECX, EBP
hardware_00544a88_00544f18:
        PUSH 4
hardware_00544a88_00544f1a:
        PUSH EAX
hardware_00544a88_00544f1b:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544f1e:
        MOV EDX, DWORD PTR [EBP]
hardware_00544a88_00544f21:
        MOV ECX, EBP
hardware_00544a88_00544f23:
        PUSH 048h
hardware_00544a88_00544f25:
        MOV EAX, DWORD PTR [ESP + 8]
hardware_00544a88_00544f29:
        PUSH EAX
hardware_00544a88_00544f2a:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544f2d:
        CALL hardwareEndEvent
hardware_00544a88_00544f32:
        ADD EBX, 4
hardware_00544a88_00544f35:
        INC ESI
hardware_00544a88_00544f36:
        CMP ESI, 4
hardware_00544a88_00544f39:
        JL hardware_00544a88_00544ab6
hardware_00544a88_00544f3f:
        ADD ESP, 0a4h
hardware_00544a88_00544f45:
        POP EBX
hardware_00544a88_00544f46:
        POP EBP
hardware_00544a88_00544f47:
        POP ESI
hardware_00544a88_00544f48:
        POP EDI
hardware_00544a88_00544f49:
        RET 8
hardware_00544a88_00544f4c:
        XOR ECX, ECX
hardware_00544a88_00544f4e:
        MOV EBP, ECX
hardware_00544a88_00544f50:
        MOV DWORD PTR [ESP + 014h], EDX
hardware_00544a88_00544f54:
        MOV EDX, EBX
hardware_00544a88_00544f56:
        MOV EBX, DWORD PTR [ESP + 014h]
hardware_00544a88_00544f5a:
        JMP hardware_00544a88_00544f62
hardware_00544a88_00544f5c:
        MOV EDX, DWORD PTR [EBX + 020h]
hardware_00544a88_00544f5f:
        MOV EAX, DWORD PTR [EBX + 024h]
hardware_00544a88_00544f62:
        MOV ECX, EBP
hardware_00544a88_00544f64:
        MOV ESI, 1
hardware_00544a88_00544f69:
        SHL ESI, CL
hardware_00544a88_00544f6b:
        AND EDX, ESI
hardware_00544a88_00544f6d:
        AND EAX, ESI
hardware_00544a88_00544f6f:
        CMP EDX, EAX
hardware_00544a88_00544f71:
        JE hardware_00544a88_00545030
hardware_00544a88_00544f77:
        MOV ECX,dword ptr [hardwareJoystickEventCell]
        LEA ECX,[ECX + 0]
hardware_00544a88_00544f7c:
        CALL hardwareBeginEvent
hardware_00544a88_00544f81:
        MOV EDI, EAX
hardware_00544a88_00544f83:
        CALL hardwareCurrentWindow
hardware_00544a88_00544f88:
        MOV ECX, EAX
hardware_00544a88_00544f8a:
        CALL FindGameGuiWindow
hardware_00544a88_00544f8f:
        MOV DWORD PTR [ESP + 0a0h], EAX
hardware_00544a88_00544f96:
        MOV EAX, DWORD PTR [ESP + 0bch]
hardware_00544a88_00544f9d:
        LEA EAX, [EAX + 3]
hardware_00544a88_00544fa0:
        MOV DWORD PTR [ESP + 098h], EDI
hardware_00544a88_00544fa7:
        MOV ECX, EDI
hardware_00544a88_00544fa9:
        MOV DWORD PTR [ESP + 09ch], EAX
hardware_00544a88_00544fb0:
        MOV EDX, DWORD PTR [EDI]
hardware_00544a88_00544fb2:
        LEA EAX, [ESP + 09ch]
hardware_00544a88_00544fb9:
        PUSH 4
hardware_00544a88_00544fbb:
        PUSH EAX
hardware_00544a88_00544fbc:
        CALL DWORD PTR [EDX + 4]
hardware_00544a88_00544fbf:
        TEST DWORD PTR [EBX + 020h], ESI
hardware_00544a88_00544fc2:
        JE hardware_00544a88_00544fcc
hardware_00544a88_00544fc4:
        PUSH EAX
        MOV EAX,dword ptr [hardwareButtonDownCell]
        MOV ESI, DWORD PTR [EAX + 0]
        POP EAX
hardware_00544a88_00544fca:
        JMP hardware_00544a88_00544fd2
hardware_00544a88_00544fcc:
        PUSH EAX
        MOV EAX,dword ptr [hardwareButtonUpCell]
        MOV ESI, DWORD PTR [EAX + 0]
        POP EAX
hardware_00544a88_00544fd2:
        MOV DWORD PTR [ESP + 090h], EDI
hardware_00544a88_00544fd9:
        MOV ECX, EDI
hardware_00544a88_00544fdb:
        MOV DWORD PTR [ESP + 094h], ESI
hardware_00544a88_00544fe2:
        MOV EAX, DWORD PTR [EDI]
hardware_00544a88_00544fe4:
        LEA ESI, [ESP + 094h]
hardware_00544a88_00544feb:
        PUSH 4
hardware_00544a88_00544fed:
        PUSH ESI
hardware_00544a88_00544fee:
        CALL DWORD PTR [EAX + 4]
hardware_00544a88_00544ff1:
        MOV DWORD PTR [ESP + 088h], EDI
hardware_00544a88_00544ff8:
        LEA ESI, [ESP + 08ch]
hardware_00544a88_00544fff:
        MOV ECX, EDI
hardware_00544a88_00545001:
        MOV DWORD PTR [ESP + 08ch], EBP
hardware_00544a88_00545008:
        MOV EAX, DWORD PTR [EDI]
hardware_00544a88_0054500a:
        PUSH 4
hardware_00544a88_0054500c:
        PUSH ESI
hardware_00544a88_0054500d:
        CALL DWORD PTR [EAX + 4]
hardware_00544a88_00545010:
        MOV EAX, DWORD PTR [EDI]
hardware_00544a88_00545012:
        LEA ESI, [ESP + 0a0h]
hardware_00544a88_00545019:
        MOV ECX, EDI
hardware_00544a88_0054501b:
        PUSH 4
hardware_00544a88_0054501d:
        PUSH ESI
hardware_00544a88_0054501e:
        CALL DWORD PTR [EAX + 4]
hardware_00544a88_00545021:
        MOV ESI, DWORD PTR [EDI]
hardware_00544a88_00545023:
        MOV ECX, EDI
hardware_00544a88_00545025:
        PUSH 048h
hardware_00544a88_00545027:
        PUSH EBX
hardware_00544a88_00545028:
        CALL DWORD PTR [ESI + 4]
hardware_00544a88_0054502b:
        CALL hardwareEndEvent
hardware_00544a88_00545030:
        INC EBP
hardware_00544a88_00545031:
        CMP EBP, 020h
hardware_00544a88_00545034:
        JL hardware_00544a88_00544f5c
hardware_00544a88_0054503a:
        JMP hardware_00544a88_00545049
hardware_00544a88_0054503c:
        TEST EBP, EBP
hardware_00544a88_0054503e:
        JNE hardware_00544a88_00544cbf
hardware_00544a88_00545044:
        JMP hardware_00544a88_00544d8c
hardware_00544a88_00545049:
        MOV EDX, EBX
hardware_00544a88_0054504b:
        JMP hardware_00544a88_00544aae
    }
}
__declspec(naked) void hardwareNative00592584() {
    __asm {
hardware_00592584_00592584:
        PUSH EBX
hardware_00592584_00592585:
        MOV EBX, ECX
hardware_00592584_00592587:
        MOV ECX, EBX
hardware_00592584_00592589:
        CALL hardwareNative00592614
hardware_00592584_0059258e:
        TEST BYTE PTR [ESP + 8], 1
hardware_00592584_00592593:
        JNE hardware_00592584_00592599
hardware_00592584_00592595:
        POP EBX
hardware_00592584_00592596:
        RET 4
hardware_00592584_00592599:
        MOV ECX, EBX
hardware_00592584_0059259b:
        CALL hardwareFreeAny
hardware_00592584_005925a0:
        POP EBX
hardware_00592584_005925a1:
        RET 4
    }
}
__declspec(naked) void hardwareNative005925f4() {
    __asm {
hardware_005925f4_005925f4:
        PUSH EBX
hardware_005925f4_005925f5:
        MOV EBX, ECX
hardware_005925f4_005925f7:
        MOV ECX, EBX
hardware_005925f4_005925f9:
        CALL hardwareNative00593018
hardware_005925f4_005925fe:
        TEST BYTE PTR [ESP + 8], 1
hardware_005925f4_00592603:
        JNE hardware_005925f4_00592609
hardware_005925f4_00592605:
        POP EBX
hardware_005925f4_00592606:
        RET 4
hardware_005925f4_00592609:
        MOV ECX, EBX
hardware_005925f4_0059260b:
        CALL hardwareFreeAny
hardware_005925f4_00592610:
        POP EBX
hardware_005925f4_00592611:
        RET 4
    }
}
__declspec(naked) void hardwareNative00592614() {
    __asm {
hardware_00592614_00592614:
        PUSH EBP
hardware_00592614_00592615:
        MOV EBP, ESP
hardware_00592614_00592617:
        PUSH -1
hardware_00592614_00592619:
        PUSH offset lrcHardwareInputHandler00592614
hardware_00592614_0059261e:
        MOV EAX, DWORD PTR FS:[0]
hardware_00592614_00592624:
        PUSH EAX
hardware_00592614_00592625:
        MOV DWORD PTR FS:[0], ESP
hardware_00592614_0059262c:
        SUB ESP, 018h
hardware_00592614_0059262f:
        MOV DWORD PTR [EBP - 010h], ESP
hardware_00592614_00592632:
        MOV DWORD PTR [EBP - 01ch], EDI
hardware_00592614_00592635:
        MOV DWORD PTR [EBP - 018h], ESI
hardware_00592614_00592638:
        MOV DWORD PTR [EBP - 014h], EBX
hardware_00592614_0059263b:
        MOV DWORD PTR [EBP - 020h], ECX
hardware_00592614_0059263e:
        MOV DWORD PTR [ECX], offset hardwareTable009dfc60
hardware_00592614_00592644:
        MOV DWORD PTR [EBP - 4], 0
hardware_00592614_0059264b:
        MOV DWORD PTR [EBP - 4], 1
hardware_00592614_00592652:
        MOV EBX, DWORD PTR [EBP - 020h]
hardware_00592614_00592655:
        MOV EAX, DWORD PTR [EBX + 034h]
hardware_00592614_00592658:
        TEST EAX, EAX
hardware_00592614_0059265a:
        JE hardware_00592614_005926f2
hardware_00592614_00592660:
        MOV DWORD PTR [EBX + 030h], 3
hardware_00592614_00592667:
        MOV EAX, DWORD PTR [EBP - 020h]
hardware_00592614_0059266a:
        PUSH DWORD PTR [EAX + 02ch]
hardware_00592614_0059266d:
        CALL DWORD PTR [hardwareImportSetEvent]
hardware_00592614_00592673:
        MOV DWORD PTR [EBP - 024h], 0
hardware_00592614_0059267a:
        MOV EDX, DWORD PTR [EBP - 020h]
hardware_00592614_0059267d:
        LEA EAX, [EBP - 024h]
hardware_00592614_00592680:
        PUSH EAX
hardware_00592614_00592681:
        PUSH DWORD PTR [EDX + 034h]
hardware_00592614_00592684:
        CALL DWORD PTR [hardwareImportGetExitCodeThread]
hardware_00592614_0059268a:
        TEST EAX, EAX
hardware_00592614_0059268c:
        JE hardware_00592614_005926da
hardware_00592614_0059268e:
        MOV EAX, DWORD PTR [EBP - 024h]
hardware_00592614_00592691:
        CMP EAX, 0103h
hardware_00592614_00592696:
        JNE hardware_00592614_005926da
hardware_00592614_00592698:
        PUSH 032h
hardware_00592614_0059269a:
        CALL DWORD PTR [hardwareImportSleep]
hardware_00592614_005926a0:
        MOV EDX, DWORD PTR [EBP - 020h]
hardware_00592614_005926a3:
        LEA EAX, [EBP - 024h]
hardware_00592614_005926a6:
        PUSH EAX
hardware_00592614_005926a7:
        PUSH DWORD PTR [EDX + 034h]
hardware_00592614_005926aa:
        CALL DWORD PTR [hardwareImportGetExitCodeThread]
hardware_00592614_005926b0:
        TEST EAX, EAX
hardware_00592614_005926b2:
        JE hardware_00592614_005926da
hardware_00592614_005926b4:
        MOV EAX, DWORD PTR [EBP - 024h]
hardware_00592614_005926b7:
        CMP EAX, 0103h
hardware_00592614_005926bc:
        JNE hardware_00592614_005926da
hardware_00592614_005926be:
        PUSH 032h
hardware_00592614_005926c0:
        CALL DWORD PTR [hardwareImportSleep]
hardware_00592614_005926c6:
        MOV EDX, DWORD PTR [EBP - 020h]
hardware_00592614_005926c9:
        LEA EAX, [EBP - 024h]
hardware_00592614_005926cc:
        PUSH EAX
hardware_00592614_005926cd:
        PUSH DWORD PTR [EDX + 034h]
hardware_00592614_005926d0:
        CALL DWORD PTR [hardwareImportGetExitCodeThread]
hardware_00592614_005926d6:
        TEST EAX, EAX
hardware_00592614_005926d8:
        JNE hardware_00592614_005926b4
hardware_00592614_005926da:
        MOV EAX, DWORD PTR [EBP - 020h]
hardware_00592614_005926dd:
        PUSH DWORD PTR [EAX + 034h]
hardware_00592614_005926e0:
        CALL DWORD PTR [hardwareImportCloseHandle]
hardware_00592614_005926e6:
        MOV EBX, DWORD PTR [EBP - 020h]
hardware_00592614_005926e9:
        XOR EAX, EAX
hardware_00592614_005926eb:
        MOV DWORD PTR [EBX + 034h], 0
hardware_00592614_005926f2:
        TEST EAX, EAX
hardware_00592614_005926f4:
        JE hardware_00592614_0059272a
hardware_00592614_005926f6:
        MOV DWORD PTR [EBX + 030h], 2
hardware_00592614_005926fd:
        MOV EAX, DWORD PTR [EBP - 020h]
hardware_00592614_00592700:
        PUSH DWORD PTR [EAX + 02ch]
hardware_00592614_00592703:
        CALL DWORD PTR [hardwareImportSetEvent]
hardware_00592614_00592709:
        MOV EAX, DWORD PTR [EBX + 030h]
hardware_00592614_0059270c:
        CMP EAX, 4
hardware_00592614_0059270f:
        JE hardware_00592614_00592807
hardware_00592614_00592715:
        PUSH 032h
hardware_00592614_00592717:
        CALL DWORD PTR [hardwareImportSleep]
hardware_00592614_0059271d:
        MOV EAX, DWORD PTR [EBX + 030h]
hardware_00592614_00592720:
        CMP EAX, 4
hardware_00592614_00592723:
        JNE hardware_00592614_00592715
hardware_00592614_00592725:
        JMP hardware_00592614_005927ff
hardware_00592614_0059272a:
        MOV EAX, DWORD PTR [EBX]
hardware_00592614_0059272c:
        MOV ECX, EBX
hardware_00592614_0059272e:
        CALL DWORD PTR [EAX + 8]
hardware_00592614_00592731:
        MOV EBX, DWORD PTR [EBP - 020h]
hardware_00592614_00592734:
        MOV EAX, DWORD PTR [EBX + 01ch]
hardware_00592614_00592737:
        TEST EAX, EAX
hardware_00592614_00592739:
        JE hardware_00592614_00592744
hardware_00592614_0059273b:
        MOV ECX, DWORD PTR [EBX + 020h]
hardware_00592614_0059273e:
        MOV EDX, DWORD PTR [ECX]
hardware_00592614_00592740:
        PUSH EAX
hardware_00592614_00592741:
        CALL DWORD PTR [EDX + 024h]
hardware_00592614_00592744:
        XOR EAX, EAX
hardware_00592614_00592746:
        XOR ESI, ESI
hardware_00592614_00592748:
        MOV DWORD PTR [EBX + 01ch], EAX
hardware_00592614_0059274b:
        MOV DWORD PTR [EBX + 018h], EAX
hardware_00592614_0059274e:
        MOV DWORD PTR [EBX + 014h], EAX
hardware_00592614_00592751:
        MOV EBX, DWORD PTR [EBP - 020h]
hardware_00592614_00592754:
        ADD EBX, 4
hardware_00592614_00592757:
        MOV EDX, DWORD PTR [EBX + 4]
hardware_00592614_0059275a:
        TEST EDX, EDX
hardware_00592614_0059275c:
        JLE hardware_00592614_0059280f
hardware_00592614_00592762:
        MOV EAX, DWORD PTR [EBX + 8]
hardware_00592614_00592765:
        MOV ECX, DWORD PTR [EAX + ESI*4]
hardware_00592614_00592768:
        TEST ECX, ECX
hardware_00592614_0059276a:
        JE hardware_00592614_0059277f
hardware_00592614_0059276c:
        PUSH 1
hardware_00592614_0059276e:
        CALL hardwareNative005925f4
hardware_00592614_00592773:
        MOV EBX, DWORD PTR [EBP - 020h]
hardware_00592614_00592776:
        ADD EBX, 4
hardware_00592614_00592779:
        MOV EDX, DWORD PTR [EBX + 4]
hardware_00592614_0059277c:
        MOV EAX, DWORD PTR [EBX + 8]
hardware_00592614_0059277f:
        INC ESI
hardware_00592614_00592780:
        CMP ESI, EDX
hardware_00592614_00592782:
        JL hardware_00592614_00592765
hardware_00592614_00592784:
        TEST EAX, EAX
hardware_00592614_00592786:
        JE hardware_00592614_00592791
hardware_00592614_00592788:
        MOV ECX, DWORD PTR [EBX + 0ch]
hardware_00592614_0059278b:
        MOV EDX, DWORD PTR [ECX]
hardware_00592614_0059278d:
        PUSH EAX
hardware_00592614_0059278e:
        CALL DWORD PTR [EDX + 024h]
hardware_00592614_00592791:
        XOR EAX, EAX
hardware_00592614_00592793:
        MOV DWORD PTR [EBX + 8], EAX
hardware_00592614_00592796:
        MOV DWORD PTR [EBX + 4], EAX
hardware_00592614_00592799:
        MOV DWORD PTR [EBX], EAX
hardware_00592614_0059279b:
        MOV EDX, DWORD PTR [EBP - 020h]
hardware_00592614_0059279e:
        PUSH DWORD PTR [EDX + 02ch]
hardware_00592614_005927a1:
        CALL DWORD PTR [hardwareImportCloseHandle]
hardware_00592614_005927a7:
        MOV ECX, DWORD PTR [EBP - 020h]
hardware_00592614_005927aa:
        MOV DWORD PTR [ECX + 02ch], 0
hardware_00592614_005927b1:
        MOV DWORD PTR [EBP - 4], 0
hardware_00592614_005927b8:
        LEA EAX, [ECX + 014h]
hardware_00592614_005927bb:
        MOV EDX, DWORD PTR [ECX + 01ch]
hardware_00592614_005927be:
        TEST EDX, EDX
hardware_00592614_005927c0:
        JE hardware_00592614_005927ce
hardware_00592614_005927c2:
        MOV ECX, DWORD PTR [EAX + 0ch]
hardware_00592614_005927c5:
        MOV EAX, DWORD PTR [ECX]
hardware_00592614_005927c7:
        PUSH EDX
hardware_00592614_005927c8:
        CALL DWORD PTR [EAX + 024h]
hardware_00592614_005927cb:
        MOV ECX, DWORD PTR [EBP - 020h]
hardware_00592614_005927ce:
        MOV DWORD PTR [EBP - 4], 0ffffffffh
hardware_00592614_005927d5:
        LEA EAX, [ECX + 4]
hardware_00592614_005927d8:
        MOV EDX, DWORD PTR [ECX + 0ch]
hardware_00592614_005927db:
        TEST EDX, EDX
hardware_00592614_005927dd:
        JE hardware_00592614_005927e8
hardware_00592614_005927df:
        MOV ECX, DWORD PTR [EAX + 0ch]
hardware_00592614_005927e2:
        MOV EAX, DWORD PTR [ECX]
hardware_00592614_005927e4:
        PUSH EDX
hardware_00592614_005927e5:
        CALL DWORD PTR [EAX + 024h]
hardware_00592614_005927e8:
        MOV EDI, DWORD PTR [EBP - 01ch]
hardware_00592614_005927eb:
        MOV ESI, DWORD PTR [EBP - 018h]
hardware_00592614_005927ee:
        MOV EBX, DWORD PTR [EBP - 014h]
hardware_00592614_005927f1:
        MOV ECX, DWORD PTR [EBP - 0ch]
hardware_00592614_005927f4:
        MOV DWORD PTR FS:[0], ECX
hardware_00592614_005927fb:
        MOV ESP, EBP
hardware_00592614_005927fd:
        POP EBP
hardware_00592614_005927fe:
        RET
hardware_00592614_005927ff:
        MOV EBX, DWORD PTR [EBP - 020h]
hardware_00592614_00592802:
        JMP hardware_00592614_0059272a
hardware_00592614_00592807:
        MOV EBX, DWORD PTR [EBP - 020h]
hardware_00592614_0059280a:
        JMP hardware_00592614_0059272a
hardware_00592614_0059280f:
        MOV EAX, DWORD PTR [EBX + 8]
hardware_00592614_00592812:
        JMP hardware_00592614_00592784
    }
}
__declspec(naked) void hardwareNative00592818() {
    __asm {
hardware_00592818_00592818:
        PUSH EBP
hardware_00592818_00592819:
        MOV EBP, ESP
hardware_00592818_0059281b:
        PUSH -1
hardware_00592818_0059281d:
        PUSH offset lrcHardwareInputHandler00592818
hardware_00592818_00592822:
        MOV EAX, DWORD PTR FS:[0]
hardware_00592818_00592828:
        PUSH EAX
hardware_00592818_00592829:
        MOV DWORD PTR FS:[0], ESP
hardware_00592818_00592830:
        SUB ESP, 014h
hardware_00592818_00592833:
        MOV DWORD PTR [EBP - 010h], ESP
hardware_00592818_00592836:
        MOV DWORD PTR [EBP - 01ch], EDI
hardware_00592818_00592839:
        MOV DWORD PTR [EBP - 018h], ESI
hardware_00592818_0059283c:
        MOV DWORD PTR [EBP - 014h], EBX
hardware_00592818_0059283f:
        XOR EAX, EAX
hardware_00592818_00592841:
        MOV DWORD PTR [EBP - 020h], ECX
hardware_00592818_00592844:
        MOV DWORD PTR [ECX], offset hardwareTable009dfc60
hardware_00592818_0059284a:
        MOV EDX, DWORD PTR [manager2Allocator]
hardware_00592818_00592850:
        MOV DWORD PTR [ECX + 0ch], EAX
hardware_00592818_00592853:
        MOV DWORD PTR [ECX + 8], EAX
hardware_00592818_00592856:
        MOV DWORD PTR [ECX + 4], EAX
hardware_00592818_00592859:
        MOV DWORD PTR [ECX + 010h], EDX
hardware_00592818_0059285c:
        MOV DWORD PTR [EBP - 4], 0
hardware_00592818_00592863:
        MOV ECX, DWORD PTR [EBP - 020h]
hardware_00592818_00592866:
        MOV EDX, DWORD PTR [manager2Allocator]
hardware_00592818_0059286c:
        XOR EAX, EAX
hardware_00592818_0059286e:
        MOV DWORD PTR [ECX + 01ch], EAX
hardware_00592818_00592871:
        MOV DWORD PTR [ECX + 018h], EAX
hardware_00592818_00592874:
        MOV DWORD PTR [ECX + 014h], EAX
hardware_00592818_00592877:
        MOV DWORD PTR [ECX + 020h], EDX
hardware_00592818_0059287a:
        MOV DWORD PTR [EBP - 4], 1
hardware_00592818_00592881:
        MOV EDX, DWORD PTR [EBP - 020h]
hardware_00592818_00592884:
        XOR EAX, EAX
hardware_00592818_00592886:
        MOV BYTE PTR [EDX + 028h], AL
hardware_00592818_00592889:
        MOV DWORD PTR [EDX + 024h], EAX
hardware_00592818_0059288c:
        ADD EDX, 02ch
hardware_00592818_0059288f:
        MOV DWORD PTR [EDX], EAX
hardware_00592818_00592891:
        MOV DWORD PTR [EDX + 4], EAX
hardware_00592818_00592894:
        XOR EAX, EAX
hardware_00592818_00592896:
        PUSH EAX
hardware_00592818_00592897:
        PUSH EAX
hardware_00592818_00592898:
        PUSH 1
hardware_00592818_0059289a:
        PUSH EAX
hardware_00592818_0059289b:
        CALL DWORD PTR [hardwareImportCreateEventA]
hardware_00592818_005928a1:
        MOV EDX, DWORD PTR [EBP - 020h]
hardware_00592818_005928a4:
        MOV DWORD PTR [EDX + 02ch], EAX
hardware_00592818_005928a7:
        MOV EAX, EDX
hardware_00592818_005928a9:
        MOV DWORD PTR [EDX + 034h], 0
hardware_00592818_005928b0:
        MOV ECX, DWORD PTR [EBP - 0ch]
hardware_00592818_005928b3:
        MOV DWORD PTR FS:[0], ECX
hardware_00592818_005928ba:
        MOV ESP, EBP
hardware_00592818_005928bc:
        POP EBP
hardware_00592818_005928bd:
        RET
    }
}
__declspec(naked) void hardwareNative005928c0() {
    __asm {
hardware_005928c0_005928c0:
        PUSH EBX
hardware_005928c0_005928c1:
        PUSH ESI
hardware_005928c0_005928c2:
        MOV EBX, ECX
hardware_005928c0_005928c4:
        CMP DWORD PTR [EBX + 034h], 0
hardware_005928c0_005928c8:
        JE hardware_005928c0_005928f2
hardware_005928c0_005928ca:
        MOV DWORD PTR [EBX + 030h], 2
hardware_005928c0_005928d1:
        PUSH DWORD PTR [EBX + 02ch]
hardware_005928c0_005928d4:
        CALL DWORD PTR [hardwareImportSetEvent]
hardware_005928c0_005928da:
        MOV EAX, DWORD PTR [EBX + 030h]
hardware_005928c0_005928dd:
        CMP EAX, 4
hardware_005928c0_005928e0:
        JE hardware_005928c0_005928f2
hardware_005928c0_005928e2:
        PUSH 032h
hardware_005928c0_005928e4:
        CALL DWORD PTR [hardwareImportSleep]
hardware_005928c0_005928ea:
        MOV EAX, DWORD PTR [EBX + 030h]
hardware_005928c0_005928ed:
        CMP EAX, 4
hardware_005928c0_005928f0:
        JNE hardware_005928c0_005928e2
hardware_005928c0_005928f2:
        MOV EAX, DWORD PTR [EBX]
hardware_005928c0_005928f4:
        MOV ECX, EBX
hardware_005928c0_005928f6:
        CALL DWORD PTR [EAX + 8]
hardware_005928c0_005928f9:
        MOV EDX, DWORD PTR [EBX + 01ch]
hardware_005928c0_005928fc:
        TEST EDX, EDX
hardware_005928c0_005928fe:
        JE hardware_005928c0_00592909
hardware_005928c0_00592900:
        MOV ECX, DWORD PTR [EBX + 020h]
hardware_005928c0_00592903:
        MOV EAX, DWORD PTR [ECX]
hardware_005928c0_00592905:
        PUSH EDX
hardware_005928c0_00592906:
        CALL DWORD PTR [EAX + 024h]
hardware_005928c0_00592909:
        XOR EAX, EAX
hardware_005928c0_0059290b:
        XOR ECX, ECX
hardware_005928c0_0059290d:
        MOV EDX, DWORD PTR [EBX + 8]
hardware_005928c0_00592910:
        MOV DWORD PTR [EBX + 01ch], EAX
hardware_005928c0_00592913:
        TEST EDX, EDX
hardware_005928c0_00592915:
        MOV DWORD PTR [EBX + 018h], EAX
hardware_005928c0_00592918:
        MOV DWORD PTR [EBX + 014h], EAX
hardware_005928c0_0059291b:
        JLE hardware_005928c0_0059295c
hardware_005928c0_0059291d:
        MOV EAX, DWORD PTR [EBX + 0ch]
hardware_005928c0_00592920:
        MOV DWORD PTR [ESP], ESI
hardware_005928c0_00592923:
        MOV ESI, ECX
hardware_005928c0_00592925:
        MOV ECX, DWORD PTR [EAX + ESI*4]
hardware_005928c0_00592928:
        TEST ECX, ECX
hardware_005928c0_0059292a:
        JE hardware_005928c0_00592939
hardware_005928c0_0059292c:
        PUSH 1
hardware_005928c0_0059292e:
        CALL hardwareNative005925f4
hardware_005928c0_00592933:
        MOV EDX, DWORD PTR [EBX + 8]
hardware_005928c0_00592936:
        MOV EAX, DWORD PTR [EBX + 0ch]
hardware_005928c0_00592939:
        INC ESI
hardware_005928c0_0059293a:
        CMP ESI, EDX
hardware_005928c0_0059293c:
        JL hardware_005928c0_00592925
hardware_005928c0_0059293e:
        MOV ESI, DWORD PTR [ESP]
hardware_005928c0_00592941:
        TEST EAX, EAX
hardware_005928c0_00592943:
        JE hardware_005928c0_0059294e
hardware_005928c0_00592945:
        MOV ECX, DWORD PTR [EBX + 010h]
hardware_005928c0_00592948:
        MOV EDX, DWORD PTR [ECX]
hardware_005928c0_0059294a:
        PUSH EAX
hardware_005928c0_0059294b:
        CALL DWORD PTR [EDX + 024h]
hardware_005928c0_0059294e:
        XOR EAX, EAX
hardware_005928c0_00592950:
        MOV DWORD PTR [EBX + 0ch], EAX
hardware_005928c0_00592953:
        MOV DWORD PTR [EBX + 8], EAX
hardware_005928c0_00592956:
        MOV DWORD PTR [EBX + 4], EAX
hardware_005928c0_00592959:
        POP ECX
hardware_005928c0_0059295a:
        POP EBX
hardware_005928c0_0059295b:
        RET
hardware_005928c0_0059295c:
        MOV EAX, DWORD PTR [EBX + 0ch]
hardware_005928c0_0059295f:
        JMP hardware_005928c0_00592941
    }
}
__declspec(naked) void hardwareNative00592964() {
    __asm {
hardware_00592964_00592964:
        MOVZX EAX, BYTE PTR [ESP + 4]
hardware_00592964_00592969:
        MOV BYTE PTR [ECX + 028h], AL
hardware_00592964_0059296c:
        PUSH EDX
        MOV EDX,dword ptr [hardwareEnabledCell]
        MOV BYTE PTR [EDX + 0], AL
        POP EDX
hardware_00592964_00592971:
        RET 4
    }
}
__declspec(naked) void hardwareNative00592974() {
    __asm {
hardware_00592974_00592974:
        SUB ESP, 8
hardware_00592974_00592977:
        MOV EDX, ECX
hardware_00592974_00592979:
        XOR EAX, EAX
hardware_00592974_0059297b:
        CMP DWORD PTR [EDX + 8], 0
hardware_00592974_0059297f:
        JLE hardware_00592974_005929a4
hardware_00592974_00592981:
        MOV DWORD PTR [ESP + 4], EBX
hardware_00592974_00592985:
        MOV EBX, EAX
hardware_00592974_00592987:
        MOV DWORD PTR [ESP], ESI
hardware_00592974_0059298a:
        MOV ESI, EDX
hardware_00592974_0059298c:
        MOV ECX, DWORD PTR [ESI + 0ch]
hardware_00592974_0059298f:
        MOV ECX, DWORD PTR [ECX + EBX*4]
hardware_00592974_00592992:
        CALL hardwareNative00593ce4
hardware_00592974_00592997:
        INC EBX
hardware_00592974_00592998:
        CMP EBX, DWORD PTR [ESI + 8]
hardware_00592974_0059299b:
        JL hardware_00592974_0059298c
hardware_00592974_0059299d:
        MOV EBX, DWORD PTR [ESP + 4]
hardware_00592974_005929a1:
        MOV ESI, DWORD PTR [ESP]
hardware_00592974_005929a4:
        ADD ESP, 8
hardware_00592974_005929a7:
        RET
    }
}
__declspec(naked) void hardwareNative005929a8() {
    __asm {
hardware_005929a8_005929a8:
        SUB ESP, 8
hardware_005929a8_005929ab:
        MOV EDX, ECX
hardware_005929a8_005929ad:
        XOR EAX, EAX
hardware_005929a8_005929af:
        CMP DWORD PTR [EDX + 8], 0
hardware_005929a8_005929b3:
        JLE hardware_005929a8_005929d8
hardware_005929a8_005929b5:
        MOV DWORD PTR [ESP + 4], EBX
hardware_005929a8_005929b9:
        MOV EBX, EAX
hardware_005929a8_005929bb:
        MOV DWORD PTR [ESP], ESI
hardware_005929a8_005929be:
        MOV ESI, EDX
hardware_005929a8_005929c0:
        MOV ECX, DWORD PTR [ESI + 0ch]
hardware_005929a8_005929c3:
        MOV ECX, DWORD PTR [ECX + EBX*4]
hardware_005929a8_005929c6:
        CALL hardwareNative00593d28
hardware_005929a8_005929cb:
        INC EBX
hardware_005929a8_005929cc:
        CMP EBX, DWORD PTR [ESI + 8]
hardware_005929a8_005929cf:
        JL hardware_005929a8_005929c0
hardware_005929a8_005929d1:
        MOV EBX, DWORD PTR [ESP + 4]
hardware_005929a8_005929d5:
        MOV ESI, DWORD PTR [ESP]
hardware_005929a8_005929d8:
        ADD ESP, 8
hardware_005929a8_005929db:
        RET
    }
}
__declspec(naked) void hardwareNative005929dc() {
    __asm {
hardware_005929dc_005929dc:
        PUSH EBX
hardware_005929dc_005929dd:
        PUSH ESI
hardware_005929dc_005929de:
        MOV EBX, ECX
hardware_005929dc_005929e0:
        CMP DWORD PTR [EBX + 034h], 0
hardware_005929dc_005929e4:
        JE hardware_005929dc_00592a0e
hardware_005929dc_005929e6:
        MOV DWORD PTR [EBX + 030h], 2
hardware_005929dc_005929ed:
        PUSH DWORD PTR [EBX + 02ch]
hardware_005929dc_005929f0:
        CALL DWORD PTR [hardwareImportSetEvent]
hardware_005929dc_005929f6:
        MOV EAX, DWORD PTR [EBX + 030h]
hardware_005929dc_005929f9:
        CMP EAX, 4
hardware_005929dc_005929fc:
        JE hardware_005929dc_00592a0e
hardware_005929dc_005929fe:
        PUSH 032h
hardware_005929dc_00592a00:
        CALL DWORD PTR [hardwareImportSleep]
hardware_005929dc_00592a06:
        MOV EAX, DWORD PTR [EBX + 030h]
hardware_005929dc_00592a09:
        CMP EAX, 4
hardware_005929dc_00592a0c:
        JNE hardware_005929dc_005929fe
hardware_005929dc_00592a0e:
        MOV EAX, DWORD PTR [EBX]
hardware_005929dc_00592a10:
        MOV ECX, EBX
hardware_005929dc_00592a12:
        CALL DWORD PTR [EAX + 8]
hardware_005929dc_00592a15:
        MOV EDX, DWORD PTR [EBX + 01ch]
hardware_005929dc_00592a18:
        TEST EDX, EDX
hardware_005929dc_00592a1a:
        JE hardware_005929dc_00592a25
hardware_005929dc_00592a1c:
        MOV ECX, DWORD PTR [EBX + 020h]
hardware_005929dc_00592a1f:
        MOV EAX, DWORD PTR [ECX]
hardware_005929dc_00592a21:
        PUSH EDX
hardware_005929dc_00592a22:
        CALL DWORD PTR [EAX + 024h]
hardware_005929dc_00592a25:
        XOR EAX, EAX
hardware_005929dc_00592a27:
        XOR ECX, ECX
hardware_005929dc_00592a29:
        MOV EDX, DWORD PTR [EBX + 8]
hardware_005929dc_00592a2c:
        MOV DWORD PTR [EBX + 01ch], EAX
hardware_005929dc_00592a2f:
        TEST EDX, EDX
hardware_005929dc_00592a31:
        MOV DWORD PTR [EBX + 018h], EAX
hardware_005929dc_00592a34:
        MOV DWORD PTR [EBX + 014h], EAX
hardware_005929dc_00592a37:
        JLE hardware_005929dc_00592a8a
hardware_005929dc_00592a39:
        MOV EAX, DWORD PTR [EBX + 0ch]
hardware_005929dc_00592a3c:
        MOV DWORD PTR [ESP], ESI
hardware_005929dc_00592a3f:
        MOV ESI, ECX
hardware_005929dc_00592a41:
        MOV ECX, DWORD PTR [EAX + ESI*4]
hardware_005929dc_00592a44:
        TEST ECX, ECX
hardware_005929dc_00592a46:
        JE hardware_005929dc_00592a55
hardware_005929dc_00592a48:
        PUSH 1
hardware_005929dc_00592a4a:
        CALL hardwareNative005925f4
hardware_005929dc_00592a4f:
        MOV EDX, DWORD PTR [EBX + 8]
hardware_005929dc_00592a52:
        MOV EAX, DWORD PTR [EBX + 0ch]
hardware_005929dc_00592a55:
        INC ESI
hardware_005929dc_00592a56:
        CMP ESI, EDX
hardware_005929dc_00592a58:
        JL hardware_005929dc_00592a41
hardware_005929dc_00592a5a:
        MOV ESI, DWORD PTR [ESP]
hardware_005929dc_00592a5d:
        TEST EAX, EAX
hardware_005929dc_00592a5f:
        JE hardware_005929dc_00592a6a
hardware_005929dc_00592a61:
        MOV ECX, DWORD PTR [EBX + 010h]
hardware_005929dc_00592a64:
        MOV EDX, DWORD PTR [ECX]
hardware_005929dc_00592a66:
        PUSH EAX
hardware_005929dc_00592a67:
        CALL DWORD PTR [EDX + 024h]
hardware_005929dc_00592a6a:
        XOR EAX, EAX
hardware_005929dc_00592a6c:
        TEST EBX, EBX
hardware_005929dc_00592a6e:
        MOV DWORD PTR [EBX + 0ch], EAX
hardware_005929dc_00592a71:
        MOV DWORD PTR [EBX + 8], EAX
hardware_005929dc_00592a74:
        MOV DWORD PTR [EBX + 4], EAX
hardware_005929dc_00592a77:
        PUSH EDX
        MOV EDX,dword ptr [hardwarePresentCell]
        MOV BYTE PTR [EDX + 0], AL
        POP EDX
hardware_005929dc_00592a7c:
        JE hardware_005929dc_00592a87
hardware_005929dc_00592a7e:
        PUSH 1
hardware_005929dc_00592a80:
        MOV ECX, EBX
hardware_005929dc_00592a82:
        CALL hardwareNative00592584
hardware_005929dc_00592a87:
        POP ECX
hardware_005929dc_00592a88:
        POP EBX
hardware_005929dc_00592a89:
        RET
hardware_005929dc_00592a8a:
        MOV EAX, DWORD PTR [EBX + 0ch]
hardware_005929dc_00592a8d:
        JMP hardware_005929dc_00592a5d
    }
}
__declspec(naked) void hardwareNative00592a90() {
    __asm {
hardware_00592a90_00592a90:
        SUB ESP, 8
hardware_00592a90_00592a93:
        MOV EDX, ECX
hardware_00592a90_00592a95:
        XOR EAX, EAX
hardware_00592a90_00592a97:
        CMP DWORD PTR [EDX + 8], 0
hardware_00592a90_00592a9b:
        JLE hardware_00592a90_00592ac0
hardware_00592a90_00592a9d:
        MOV DWORD PTR [ESP + 4], EBX
hardware_00592a90_00592aa1:
        MOV EBX, EAX
hardware_00592a90_00592aa3:
        MOV DWORD PTR [ESP], ESI
hardware_00592a90_00592aa6:
        MOV ESI, EDX
hardware_00592a90_00592aa8:
        MOV ECX, DWORD PTR [ESI + 0ch]
hardware_00592a90_00592aab:
        MOV ECX, DWORD PTR [ECX + EBX*4]
hardware_00592a90_00592aae:
        CALL hardwareNative00593d38
hardware_00592a90_00592ab3:
        INC EBX
hardware_00592a90_00592ab4:
        CMP EBX, DWORD PTR [ESI + 8]
hardware_00592a90_00592ab7:
        JL hardware_00592a90_00592aa8
hardware_00592a90_00592ab9:
        MOV EBX, DWORD PTR [ESP + 4]
hardware_00592a90_00592abd:
        MOV ESI, DWORD PTR [ESP]
hardware_00592a90_00592ac0:
        ADD ESP, 8
hardware_00592a90_00592ac3:
        RET
    }
}
__declspec(naked) void hardwareNative00592ac4() {
    __asm {
hardware_00592ac4_00592ac4:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_00592ac4_00592ac8:
        TEST EAX, EAX
hardware_00592ac4_00592aca:
        JL hardware_00592ac4_00592ada
hardware_00592ac4_00592acc:
        CMP EAX, DWORD PTR [ECX + 8]
hardware_00592ac4_00592acf:
        JGE hardware_00592ac4_00592ada
hardware_00592ac4_00592ad1:
        MOV EDX, DWORD PTR [ECX + 0ch]
hardware_00592ac4_00592ad4:
        MOV EAX, DWORD PTR [EDX + EAX*4]
hardware_00592ac4_00592ad7:
        RET 4
hardware_00592ac4_00592ada:
        XOR EAX, EAX
hardware_00592ac4_00592adc:
        RET 4
    }
}
__declspec(naked) void hardwareNative00592ae0() {
    __asm {
hardware_00592ae0_00592ae0:
        SUB ESP, 8
hardware_00592ae0_00592ae3:
        MOV EAX, DWORD PTR [ESP + 0ch]
hardware_00592ae0_00592ae7:
        XOR EDX, EDX
hardware_00592ae0_00592ae9:
        CMP DWORD PTR [ECX + 8], 0
hardware_00592ae0_00592aed:
        MOV DWORD PTR [ECX + 024h], EAX
hardware_00592ae0_00592af0:
        JLE hardware_00592ae0_00592b1b
hardware_00592ae0_00592af2:
        MOV DWORD PTR [ESP + 4], EBX
hardware_00592ae0_00592af6:
        MOV EBX, EDX
hardware_00592ae0_00592af8:
        MOV DWORD PTR [ESP], ESI
hardware_00592ae0_00592afb:
        MOV ESI, ECX
hardware_00592ae0_00592afd:
        JMP hardware_00592ae0_00592b02
hardware_00592ae0_00592aff:
        MOV EAX, DWORD PTR [ESI + 024h]
hardware_00592ae0_00592b02:
        MOV EDX, DWORD PTR [ESI + 0ch]
hardware_00592ae0_00592b05:
        MOV ECX, DWORD PTR [EDX + EBX*4]
hardware_00592ae0_00592b08:
        MOV EDX, DWORD PTR [ECX]
hardware_00592ae0_00592b0a:
        PUSH EAX
hardware_00592ae0_00592b0b:
        CALL DWORD PTR [EDX + 8]
hardware_00592ae0_00592b0e:
        INC EBX
hardware_00592ae0_00592b0f:
        CMP EBX, DWORD PTR [ESI + 8]
hardware_00592ae0_00592b12:
        JL hardware_00592ae0_00592aff
hardware_00592ae0_00592b14:
        MOV EBX, DWORD PTR [ESP + 4]
hardware_00592ae0_00592b18:
        MOV ESI, DWORD PTR [ESP]
hardware_00592ae0_00592b1b:
        ADD ESP, 8
hardware_00592ae0_00592b1e:
        RET 4
    }
}
__declspec(naked) void hardwareNative00592d10() {
    __asm {
hardware_00592d10_00592d10:
        PUSH EDI
hardware_00592d10_00592d11:
        MOV EDI, ECX
hardware_00592d10_00592d13:
        MOV EAX, DWORD PTR [EDI]
hardware_00592d10_00592d15:
        PUSH EAX
        MOV EAX,dword ptr [hardwareEnabledCell]
        MOV BYTE PTR [EAX + 0], 0
        POP EAX
hardware_00592d10_00592d1c:
        MOV ECX, EDI
hardware_00592d10_00592d1e:
        CALL DWORD PTR [EAX + 010h]
hardware_00592d10_00592d21:
        CMP DWORD PTR [EDI + 8], 0
hardware_00592d10_00592d25:
        JLE hardware_00592d10_00592d2f
hardware_00592d10_00592d27:
        MOV EAX, DWORD PTR [EDI]
hardware_00592d10_00592d29:
        MOV ECX, EDI
hardware_00592d10_00592d2b:
        PUSH 1
hardware_00592d10_00592d2d:
        CALL DWORD PTR [EAX]
hardware_00592d10_00592d2f:
        MOV EAX, 1
hardware_00592d10_00592d34:
        POP EDI
hardware_00592d10_00592d35:
        RET
    }
}
__declspec(naked) void hardwareNative00592d38() {
    __asm {
hardware_00592d38_00592d38:
        MOV EAX, DWORD PTR [ECX + 0a8h]
hardware_00592d38_00592d3e:
        TEST EAX, EAX
hardware_00592d38_00592d40:
        JE hardware_00592d38_00592d4c
hardware_00592d38_00592d42:
        CMP DWORD PTR [ECX + 0a4h], 0
hardware_00592d38_00592d49:
        JLE hardware_00592d38_00592d4c
hardware_00592d38_00592d4b:
        RET
hardware_00592d38_00592d4c:
        MOV EAX, offset hardwareEmptyText
hardware_00592d38_00592d51:
        RET
    }
}
__declspec(naked) void hardwareNative00592d54() {
    __asm {
hardware_00592d54_00592d54:
        ADD ECX, 0ch
hardware_00592d54_00592d57:
        MOV EAX, ECX
hardware_00592d54_00592d59:
        RET
    }
}
__declspec(naked) void hardwareNative00592d5c() {
    __asm {
hardware_00592d5c_00592d5c:
        PUSH EBP
hardware_00592d5c_00592d5d:
        MOV EBP, ESP
hardware_00592d5c_00592d5f:
        PUSH -1
hardware_00592d5c_00592d61:
        PUSH offset lrcHardwareInputHandler00592d5c
hardware_00592d5c_00592d66:
        MOV EAX, DWORD PTR FS:[0]
hardware_00592d5c_00592d6c:
        PUSH EAX
hardware_00592d5c_00592d6d:
        MOV DWORD PTR FS:[0], ESP
hardware_00592d5c_00592d74:
        SUB ESP, 028h
hardware_00592d5c_00592d77:
        MOV DWORD PTR [EBP - 010h], ESP
hardware_00592d5c_00592d7a:
        MOV DWORD PTR [EBP - 028h], EDI
hardware_00592d5c_00592d7d:
        MOV DWORD PTR [EBP - 024h], ESI
hardware_00592d5c_00592d80:
        MOV DWORD PTR [EBP - 020h], EBX
hardware_00592d5c_00592d83:
        MOV EAX, DWORD PTR [EBP + 8]
hardware_00592d5c_00592d86:
        MOV DWORD PTR [EBP - 02ch], ECX
hardware_00592d5c_00592d89:
        MOVZX EDX, BYTE PTR [EBP + 0ch]
hardware_00592d5c_00592d8d:
        MOV DWORD PTR [EBP - 018h], EAX
hardware_00592d5c_00592d90:
        MOV EAX, 0
hardware_00592d5c_00592d95:
        MOV DWORD PTR [EBP - 014h], EDX
hardware_00592d5c_00592d98:
        MOV DWORD PTR [ECX], offset hardwareTable009dfe80
hardware_00592d5c_00592d9e:
        MOV EDX, DWORD PTR [scoreAllocator]
hardware_00592d5c_00592da4:
        MOV DWORD PTR [ECX + 05ch], EAX
hardware_00592d5c_00592da7:
        MOV DWORD PTR [ECX + 058h], EAX
hardware_00592d5c_00592daa:
        MOV DWORD PTR [ECX + 054h], EAX
hardware_00592d5c_00592dad:
        MOV DWORD PTR [ECX + 060h], EDX
hardware_00592d5c_00592db0:
        MOV DWORD PTR [EBP - 4], 0
hardware_00592d5c_00592db7:
        MOV ECX, DWORD PTR [EBP - 02ch]
hardware_00592d5c_00592dba:
        MOV EDX, DWORD PTR [manager2Allocator]
hardware_00592d5c_00592dc0:
        MOV EAX, 0
hardware_00592d5c_00592dc5:
        MOV DWORD PTR [ECX + 078h], EAX
hardware_00592d5c_00592dc8:
        MOV DWORD PTR [ECX + 074h], EAX
hardware_00592d5c_00592dcb:
        MOV DWORD PTR [ECX + 070h], EAX
hardware_00592d5c_00592dce:
        MOV DWORD PTR [ECX + 07ch], EDX
hardware_00592d5c_00592dd1:
        MOV DWORD PTR [EBP - 4], 1
hardware_00592d5c_00592dd8:
        MOV ECX, DWORD PTR [EBP - 02ch]
hardware_00592d5c_00592ddb:
        MOV EDX, DWORD PTR [manager2Allocator]
hardware_00592d5c_00592de1:
        MOV EAX, 0
hardware_00592d5c_00592de6:
        MOV DWORD PTR [ECX + 088h], EAX
hardware_00592d5c_00592dec:
        MOV DWORD PTR [ECX + 084h], EAX
hardware_00592d5c_00592df2:
        MOV DWORD PTR [ECX + 080h], EAX
hardware_00592d5c_00592df8:
        MOV DWORD PTR [ECX + 08ch], EDX
hardware_00592d5c_00592dfe:
        MOV DWORD PTR [EBP - 4], 2
hardware_00592d5c_00592e05:
        MOV ECX, DWORD PTR [EBP - 02ch]
hardware_00592d5c_00592e08:
        MOV EDX, DWORD PTR [scoreAllocator]
hardware_00592d5c_00592e0e:
        MOV EAX, 0
hardware_00592d5c_00592e13:
        MOV DWORD PTR [ECX + 098h], EAX
hardware_00592d5c_00592e19:
        MOV DWORD PTR [ECX + 094h], EAX
hardware_00592d5c_00592e1f:
        MOV DWORD PTR [ECX + 090h], EAX
hardware_00592d5c_00592e25:
        MOV DWORD PTR [ECX + 09ch], EDX
hardware_00592d5c_00592e2b:
        MOV DWORD PTR [EBP - 4], 3
hardware_00592d5c_00592e32:
        MOV ECX, DWORD PTR [EBP - 02ch]
hardware_00592d5c_00592e35:
        LEA EAX, [ECX + 0a0h]
hardware_00592d5c_00592e3b:
        MOV EDX, DWORD PTR [stringAllocator]
hardware_00592d5c_00592e41:
        MOV DWORD PTR [EBP - 034h], EAX
hardware_00592d5c_00592e44:
        MOV EDI, 0
hardware_00592d5c_00592e49:
        MOV DWORD PTR [EBP - 030h], EDX
hardware_00592d5c_00592e4c:
        MOV DWORD PTR [ECX + 0a8h], EDI
hardware_00592d5c_00592e52:
        MOV ESI, DWORD PTR [EBP - 034h]
hardware_00592d5c_00592e55:
        MOV DWORD PTR [ESI + 4], EDI
hardware_00592d5c_00592e58:
        MOV EBX, DWORD PTR [EBP - 034h]
hardware_00592d5c_00592e5b:
        MOV DWORD PTR [EBX], EDI
hardware_00592d5c_00592e5d:
        MOV EDX, DWORD PTR [EBP - 034h]
hardware_00592d5c_00592e60:
        MOV EAX, DWORD PTR [EBP - 030h]
hardware_00592d5c_00592e63:
        MOV DWORD PTR [EDX + 0ch], EAX
hardware_00592d5c_00592e66:
        MOV DWORD PTR [EBP - 4], 4
hardware_00592d5c_00592e6d:
        CMP DWORD PTR [EBP - 030h], 0
hardware_00592d5c_00592e71:
        JE hardware_00592d5c_00592ee5
hardware_00592d5c_00592e73:
        MOV DWORD PTR [EBP - 4], 3
hardware_00592d5c_00592e7a:
        MOV ECX, DWORD PTR [EBP - 02ch]
hardware_00592d5c_00592e7d:
        MOV ESI, DWORD PTR [EBP - 018h]
hardware_00592d5c_00592e80:
        XOR EDX, EDX
hardware_00592d5c_00592e82:
        MOV DWORD PTR [ECX + 4], ESI
hardware_00592d5c_00592e85:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_00592d5c_00592e88:
        MOV DWORD PTR [ECX + 8], EDX
hardware_00592d5c_00592e8b:
        MOV BYTE PTR [ECX + 06ch], AL
hardware_00592d5c_00592e8e:
        MOV DWORD PTR [ECX + 064h], EDX
hardware_00592d5c_00592e91:
        ADD ECX, 0ch
hardware_00592d5c_00592e94:
        MOV DWORD PTR [ECX], EDX
hardware_00592d5c_00592e96:
        MOV DWORD PTR [ECX + 4], EDX
hardware_00592d5c_00592e99:
        MOV DWORD PTR [ECX + 8], EDX
hardware_00592d5c_00592e9c:
        MOV DWORD PTR [ECX + 0ch], EDX
hardware_00592d5c_00592e9f:
        MOV DWORD PTR [ECX + 010h], EDX
hardware_00592d5c_00592ea2:
        MOV DWORD PTR [ECX + 014h], EDX
hardware_00592d5c_00592ea5:
        MOV DWORD PTR [ECX + 018h], EDX
hardware_00592d5c_00592ea8:
        MOV DWORD PTR [ECX + 01ch], EDX
hardware_00592d5c_00592eab:
        MOV DWORD PTR [ECX + 020h], EDX
hardware_00592d5c_00592eae:
        MOV DWORD PTR [ECX + 024h], EDX
hardware_00592d5c_00592eb1:
        MOV DWORD PTR [ECX + 028h], EDX
hardware_00592d5c_00592eb4:
        MOV DWORD PTR [ECX + 02ch], EDX
hardware_00592d5c_00592eb7:
        MOV DWORD PTR [ECX + 030h], EDX
hardware_00592d5c_00592eba:
        MOV DWORD PTR [ECX + 034h], EDX
hardware_00592d5c_00592ebd:
        MOV DWORD PTR [ECX + 038h], EDX
hardware_00592d5c_00592ec0:
        MOV DWORD PTR [ECX + 03ch], EDX
hardware_00592d5c_00592ec3:
        MOV DWORD PTR [ECX + 040h], EDX
hardware_00592d5c_00592ec6:
        MOV DWORD PTR [ECX + 044h], EDX
hardware_00592d5c_00592ec9:
        MOV EAX, DWORD PTR [EBP - 02ch]
hardware_00592d5c_00592ecc:
        MOV EDI, DWORD PTR [EBP - 028h]
hardware_00592d5c_00592ecf:
        MOV ESI, DWORD PTR [EBP - 024h]
hardware_00592d5c_00592ed2:
        MOV EBX, DWORD PTR [EBP - 020h]
hardware_00592d5c_00592ed5:
        MOV ECX, DWORD PTR [EBP - 0ch]
hardware_00592d5c_00592ed8:
        MOV DWORD PTR FS:[0], ECX
hardware_00592d5c_00592edf:
        MOV ESP, EBP
hardware_00592d5c_00592ee1:
        POP EBP
hardware_00592d5c_00592ee2:
        RET 8
hardware_00592d5c_00592ee5:
        CALL hardwareRequiredStrings
hardware_00592d5c_00592eea:
        MOV ESI, EAX
hardware_00592d5c_00592eec:
        MOV EBX, DWORD PTR [EBP - 034h]
hardware_00592d5c_00592eef:
        CMP ESI, DWORD PTR [EBX + 0ch]
hardware_00592d5c_00592ef2:
        JE hardware_00592d5c_00592e73
hardware_00592d5c_00592ef8:
        CMP DWORD PTR [EBX + 8], 0
hardware_00592d5c_00592efc:
        JE hardware_00592d5c_00592f5b
hardware_00592d5c_00592efe:
        MOV EDX, DWORD PTR [ESI]
hardware_00592d5c_00592f00:
        MOV ECX, ESI
hardware_00592d5c_00592f02:
        PUSH DWORD PTR [EBX + 4]
hardware_00592d5c_00592f05:
        CALL DWORD PTR [EDX + 010h]
hardware_00592d5c_00592f08:
        MOV EBX, EAX
hardware_00592d5c_00592f0a:
        MOV EDX, DWORD PTR [ESI]
hardware_00592d5c_00592f0c:
        MOV ECX, ESI
hardware_00592d5c_00592f0e:
        PUSH EBX
hardware_00592d5c_00592f0f:
        CALL DWORD PTR [EDX + 8]
hardware_00592d5c_00592f12:
        MOV DWORD PTR [EBP - 01ch], EAX
hardware_00592d5c_00592f15:
        TEST EBX, EBX
hardware_00592d5c_00592f17:
        JE hardware_00592d5c_00592e73
hardware_00592d5c_00592f1d:
        MOV EDX, DWORD PTR [EBP - 034h]
hardware_00592d5c_00592f20:
        PUSH DWORD PTR [EDX + 4]
hardware_00592d5c_00592f23:
        PUSH DWORD PTR [EDX + 8]
hardware_00592d5c_00592f26:
        PUSH EBX
hardware_00592d5c_00592f27:
        CALL hardwareMove
hardware_00592d5c_00592f2c:
        ADD ESP, 0ch
hardware_00592d5c_00592f2f:
        MOV EDI, DWORD PTR [EBP - 034h]
hardware_00592d5c_00592f32:
        MOV EDX, DWORD PTR [EDI + 8]
hardware_00592d5c_00592f35:
        TEST EDX, EDX
hardware_00592d5c_00592f37:
        JE hardware_00592d5c_00592f45
hardware_00592d5c_00592f39:
        MOV ECX, DWORD PTR [EDI + 0ch]
hardware_00592d5c_00592f3c:
        MOV EDI, DWORD PTR [ECX]
hardware_00592d5c_00592f3e:
        PUSH EDX
hardware_00592d5c_00592f3f:
        CALL DWORD PTR [EDI + 024h]
hardware_00592d5c_00592f42:
        MOV EDI, DWORD PTR [EBP - 034h]
hardware_00592d5c_00592f45:
        MOV DWORD PTR [EDI + 0ch], ESI
hardware_00592d5c_00592f48:
        MOV EDX, DWORD PTR [EBP - 034h]
hardware_00592d5c_00592f4b:
        MOV EAX, DWORD PTR [EBP - 01ch]
hardware_00592d5c_00592f4e:
        MOV DWORD PTR [EDX + 8], EBX
hardware_00592d5c_00592f51:
        MOV ECX, DWORD PTR [EBP - 034h]
hardware_00592d5c_00592f54:
        MOV DWORD PTR [ECX], EAX
hardware_00592d5c_00592f56:
        JMP hardware_00592d5c_00592e73
hardware_00592d5c_00592f5b:
        MOV DWORD PTR [EBX + 0ch], ESI
hardware_00592d5c_00592f5e:
        JMP hardware_00592d5c_00592e73
    }
}
__declspec(naked) void hardwareNative00592f64() {
    __asm {
hardware_00592f64_00592f64:
        PUSH EBP
hardware_00592f64_00592f65:
        MOV EBP, ESP
hardware_00592f64_00592f67:
        PUSH -1
hardware_00592f64_00592f69:
        PUSH offset lrcHardwareInputHandler00592f64
hardware_00592f64_00592f6e:
        MOV EAX, DWORD PTR FS:[0]
hardware_00592f64_00592f74:
        PUSH EAX
hardware_00592f64_00592f75:
        MOV DWORD PTR FS:[0], ESP
hardware_00592f64_00592f7c:
        SUB ESP, 024h
hardware_00592f64_00592f7f:
        MOV DWORD PTR [EBP - 010h], ESP
hardware_00592f64_00592f82:
        MOV DWORD PTR [EBP - 024h], EDI
hardware_00592f64_00592f85:
        MOV DWORD PTR [EBP - 020h], ESI
hardware_00592f64_00592f88:
        MOV DWORD PTR [EBP - 01ch], EBX
hardware_00592f64_00592f8b:
        XOR EAX, EAX
hardware_00592f64_00592f8d:
        MOV DWORD PTR [EBP - 018h], ECX
hardware_00592f64_00592f90:
        CMP DWORD PTR [ECX + 4], 0
hardware_00592f64_00592f94:
        MOV DWORD PTR [EBP - 014h], EAX
hardware_00592f64_00592f97:
        JLE hardware_00592f64_00592fed
hardware_00592f64_00592f99:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_00592f64_00592f9c:
        LEA EDX, [EAX + EAX]
hardware_00592f64_00592f9f:
        ADD EDX, EDX
hardware_00592f64_00592fa1:
        LEA ESI, [EDX + EDX*8]
hardware_00592f64_00592fa4:
        MOV ECX, DWORD PTR [EBP - 018h]
hardware_00592f64_00592fa7:
        ADD ESI, DWORD PTR [ECX + 8]
hardware_00592f64_00592faa:
        MOV DWORD PTR [EBP - 030h], ESI
hardware_00592f64_00592fad:
        MOV DWORD PTR [EBP - 4], 0
hardware_00592f64_00592fb4:
        MOV EAX, DWORD PTR [EBP - 030h]
hardware_00592f64_00592fb7:
        ADD EAX, 014h
hardware_00592f64_00592fba:
        MOV DWORD PTR [EBP - 028h], EAX
hardware_00592f64_00592fbd:
        MOV DWORD PTR [EBP - 4], 1
hardware_00592f64_00592fc4:
        MOV DWORD PTR [EBP - 4], 0ffffffffh
hardware_00592f64_00592fcb:
        MOV EAX, DWORD PTR [EBP - 028h]
hardware_00592f64_00592fce:
        MOV EDX, DWORD PTR [EAX + 8]
hardware_00592f64_00592fd1:
        TEST EDX, EDX
hardware_00592f64_00592fd3:
        JE hardware_00592f64_00592fde
hardware_00592f64_00592fd5:
        MOV ECX, DWORD PTR [EAX + 0ch]
hardware_00592f64_00592fd8:
        MOV EAX, DWORD PTR [ECX]
hardware_00592f64_00592fda:
        PUSH EDX
hardware_00592f64_00592fdb:
        CALL DWORD PTR [EAX + 024h]
hardware_00592f64_00592fde:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_00592f64_00592fe1:
        INC EAX
hardware_00592f64_00592fe2:
        MOV EDX, DWORD PTR [EBP - 018h]
hardware_00592f64_00592fe5:
        MOV DWORD PTR [EBP - 014h], EAX
hardware_00592f64_00592fe8:
        CMP EAX, DWORD PTR [EDX + 4]
hardware_00592f64_00592feb:
        JL hardware_00592f64_00592f99
hardware_00592f64_00592fed:
        MOV EAX, DWORD PTR [EBP - 018h]
hardware_00592f64_00592ff0:
        MOV EDX, DWORD PTR [EAX + 8]
hardware_00592f64_00592ff3:
        TEST EDX, EDX
hardware_00592f64_00592ff5:
        JE hardware_00592f64_00593000
hardware_00592f64_00592ff7:
        MOV ECX, DWORD PTR [EAX + 0ch]
hardware_00592f64_00592ffa:
        MOV EBX, DWORD PTR [ECX]
hardware_00592f64_00592ffc:
        PUSH EDX
hardware_00592f64_00592ffd:
        CALL DWORD PTR [EBX + 024h]
hardware_00592f64_00593000:
        MOV EDI, DWORD PTR [EBP - 024h]
hardware_00592f64_00593003:
        MOV ESI, DWORD PTR [EBP - 020h]
hardware_00592f64_00593006:
        MOV EBX, DWORD PTR [EBP - 01ch]
hardware_00592f64_00593009:
        MOV ECX, DWORD PTR [EBP - 0ch]
hardware_00592f64_0059300c:
        MOV DWORD PTR FS:[0], ECX
hardware_00592f64_00593013:
        MOV ESP, EBP
hardware_00592f64_00593015:
        POP EBP
hardware_00592f64_00593016:
        RET
    }
}
__declspec(naked) void hardwareNative00593018() {
    __asm {
hardware_00593018_00593018:
        PUSH EBP
hardware_00593018_00593019:
        MOV EBP, ESP
hardware_00593018_0059301b:
        PUSH -1
hardware_00593018_0059301d:
        PUSH offset lrcHardwareInputHandler00593018
hardware_00593018_00593022:
        MOV EAX, DWORD PTR FS:[0]
hardware_00593018_00593028:
        PUSH EAX
hardware_00593018_00593029:
        MOV DWORD PTR FS:[0], ESP
hardware_00593018_00593030:
        SUB ESP, 040h
hardware_00593018_00593033:
        MOV DWORD PTR [EBP - 010h], ESP
hardware_00593018_00593036:
        MOV DWORD PTR [EBP - 024h], EDI
hardware_00593018_00593039:
        MOV DWORD PTR [EBP - 020h], ESI
hardware_00593018_0059303c:
        MOV DWORD PTR [EBP - 01ch], EBX
hardware_00593018_0059303f:
        MOV DWORD PTR [EBP - 028h], ECX
hardware_00593018_00593042:
        MOV DWORD PTR [ECX], offset hardwareTable009dfe80
hardware_00593018_00593048:
        MOV DWORD PTR [EBP - 4], 0
hardware_00593018_0059304f:
        MOV DWORD PTR [EBP - 4], 1
hardware_00593018_00593056:
        MOV DWORD PTR [EBP - 4], 2
hardware_00593018_0059305d:
        MOV DWORD PTR [EBP - 4], 3
hardware_00593018_00593064:
        MOV DWORD PTR [EBP - 4], 4
hardware_00593018_0059306b:
        MOV ESI, DWORD PTR [EBP - 028h]
hardware_00593018_0059306e:
        MOV ECX, DWORD PTR [ESI + 8]
hardware_00593018_00593071:
        TEST ECX, ECX
hardware_00593018_00593073:
        JE hardware_00593018_00593087
hardware_00593018_00593075:
        JE hardware_00593018_00593080
hardware_00593018_00593077:
        MOV EAX, DWORD PTR [ECX]
hardware_00593018_00593079:
        PUSH ESI
hardware_00593018_0059307a:
        CALL DWORD PTR [EAX + 4]
hardware_00593018_0059307d:
        MOV ESI, DWORD PTR [EBP - 028h]
hardware_00593018_00593080:
        MOV DWORD PTR [ESI + 8], 0
hardware_00593018_00593087:
        MOV EAX, DWORD PTR [ESI + 064h]
hardware_00593018_0059308a:
        TEST EAX, EAX
hardware_00593018_0059308c:
        JE hardware_00593018_00593098
hardware_00593018_0059308e:
        PUSH EAX
hardware_00593018_0059308f:
        CALL DWORD PTR [hardwareImportCloseHandle]
hardware_00593018_00593095:
        MOV ESI, DWORD PTR [EBP - 028h]
hardware_00593018_00593098:
        ADD ESI, 054h
hardware_00593018_0059309b:
        MOV EBX, DWORD PTR [ESI + 4]
hardware_00593018_0059309e:
        DEC EBX
hardware_00593018_0059309f:
        TEST EBX, EBX
hardware_00593018_005930a1:
        JL hardware_00593018_005932d0
hardware_00593018_005930a7:
        MOV EDX, DWORD PTR [ESI + 8]
hardware_00593018_005930aa:
        LEA EAX, [EBX + EBX]
hardware_00593018_005930ad:
        ADD EAX, EAX
hardware_00593018_005930af:
        ADD EAX, EDX
hardware_00593018_005930b1:
        CMP DWORD PTR [EAX], 0
hardware_00593018_005930b4:
        JE hardware_00593018_005930c5
hardware_00593018_005930b6:
        MOV ECX, DWORD PTR [EAX]
hardware_00593018_005930b8:
        MOV EAX, DWORD PTR [ECX]
hardware_00593018_005930ba:
        CALL DWORD PTR [EAX]
hardware_00593018_005930bc:
        MOV ESI, DWORD PTR [EBP - 028h]
hardware_00593018_005930bf:
        ADD ESI, 054h
hardware_00593018_005930c2:
        MOV EDX, DWORD PTR [ESI + 8]
hardware_00593018_005930c5:
        DEC EBX
hardware_00593018_005930c6:
        TEST EBX, EBX
hardware_00593018_005930c8:
        JGE hardware_00593018_005930aa
hardware_00593018_005930ca:
        TEST EDX, EDX
hardware_00593018_005930cc:
        JE hardware_00593018_005930d7
hardware_00593018_005930ce:
        MOV ECX, DWORD PTR [ESI + 0ch]
hardware_00593018_005930d1:
        MOV EAX, DWORD PTR [ECX]
hardware_00593018_005930d3:
        PUSH EDX
hardware_00593018_005930d4:
        CALL DWORD PTR [EAX + 024h]
hardware_00593018_005930d7:
        XOR EAX, EAX
hardware_00593018_005930d9:
        MOV DWORD PTR [ESI + 8], EAX
hardware_00593018_005930dc:
        MOV DWORD PTR [ESI + 4], EAX
hardware_00593018_005930df:
        MOV DWORD PTR [ESI], EAX
hardware_00593018_005930e1:
        MOV EDX, DWORD PTR [EBP - 028h]
hardware_00593018_005930e4:
        MOV EAX, DWORD PTR [EDX + 4]
hardware_00593018_005930e7:
        TEST EAX, EAX
hardware_00593018_005930e9:
        JE hardware_00593018_005930f4
hardware_00593018_005930eb:
        MOV EDX, DWORD PTR [EAX]
hardware_00593018_005930ed:
        PUSH EAX
hardware_00593018_005930ee:
        CALL DWORD PTR [EDX + 8]
hardware_00593018_005930f1:
        MOV EDX, DWORD PTR [EBP - 028h]
hardware_00593018_005930f4:
        MOV DWORD PTR [EDX + 4], 0
hardware_00593018_005930fb:
        ADD EDX, 0a0h
hardware_00593018_00593101:
        MOV DWORD PTR [EBP - 04ch], EDX
hardware_00593018_00593104:
        MOV DWORD PTR [EBP - 4], 5
hardware_00593018_0059310b:
        MOV DWORD PTR [EBP - 4], 3
hardware_00593018_00593112:
        MOV EAX, DWORD PTR [EBP - 04ch]
hardware_00593018_00593115:
        MOV EDX, DWORD PTR [EAX + 8]
hardware_00593018_00593118:
        TEST EDX, EDX
hardware_00593018_0059311a:
        JE hardware_00593018_00593125
hardware_00593018_0059311c:
        MOV ECX, DWORD PTR [EAX + 0ch]
hardware_00593018_0059311f:
        MOV EAX, DWORD PTR [ECX]
hardware_00593018_00593121:
        PUSH EDX
hardware_00593018_00593122:
        CALL DWORD PTR [EAX + 024h]
hardware_00593018_00593125:
        MOV DWORD PTR [EBP - 4], 2
hardware_00593018_0059312c:
        MOV EDX, DWORD PTR [EBP - 028h]
hardware_00593018_0059312f:
        XOR EAX, EAX
hardware_00593018_00593131:
        CMP DWORD PTR [EDX + 094h], 0
hardware_00593018_00593138:
        MOV DWORD PTR [EBP - 018h], EDX
hardware_00593018_0059313b:
        MOV DWORD PTR [EBP - 014h], EAX
hardware_00593018_0059313e:
        JLE hardware_00593018_0059318b
hardware_00593018_00593140:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_00593018_00593143:
        LEA ECX, [EAX + EAX]
hardware_00593018_00593146:
        ADD ECX, ECX
hardware_00593018_00593148:
        ADD ECX, ECX
hardware_00593018_0059314a:
        ADD ECX, ECX
hardware_00593018_0059314c:
        MOV EDX, DWORD PTR [EBP - 018h]
hardware_00593018_0059314f:
        ADD ECX, DWORD PTR [EDX + 098h]
hardware_00593018_00593155:
        MOV DWORD PTR [EBP - 034h], ECX
hardware_00593018_00593158:
        MOV DWORD PTR [EBP - 4], 6
hardware_00593018_0059315f:
        MOV DWORD PTR [EBP - 4], 2
hardware_00593018_00593166:
        MOV EAX, DWORD PTR [EBP - 034h]
hardware_00593018_00593169:
        MOV EDX, DWORD PTR [EAX + 8]
hardware_00593018_0059316c:
        TEST EDX, EDX
hardware_00593018_0059316e:
        JE hardware_00593018_00593179
hardware_00593018_00593170:
        MOV ECX, DWORD PTR [EAX + 0ch]
hardware_00593018_00593173:
        MOV EAX, DWORD PTR [ECX]
hardware_00593018_00593175:
        PUSH EDX
hardware_00593018_00593176:
        CALL DWORD PTR [EAX + 024h]
hardware_00593018_00593179:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_00593018_0059317c:
        INC EAX
hardware_00593018_0059317d:
        MOV EDX, DWORD PTR [EBP - 018h]
hardware_00593018_00593180:
        MOV DWORD PTR [EBP - 014h], EAX
hardware_00593018_00593183:
        CMP EAX, DWORD PTR [EDX + 094h]
hardware_00593018_00593189:
        JL hardware_00593018_00593140
hardware_00593018_0059318b:
        MOV EAX, EDX
hardware_00593018_0059318d:
        MOV EDX, DWORD PTR [EAX + 098h]
hardware_00593018_00593193:
        TEST EDX, EDX
hardware_00593018_00593195:
        JE hardware_00593018_005931a3
hardware_00593018_00593197:
        MOV ECX, DWORD PTR [EAX + 09ch]
hardware_00593018_0059319d:
        MOV EBX, DWORD PTR [ECX]
hardware_00593018_0059319f:
        PUSH EDX
hardware_00593018_005931a0:
        CALL DWORD PTR [EBX + 024h]
hardware_00593018_005931a3:
        MOV DWORD PTR [EBP - 4], 1
hardware_00593018_005931aa:
        MOV EDX, DWORD PTR [EBP - 028h]
hardware_00593018_005931ad:
        XOR EAX, EAX
hardware_00593018_005931af:
        CMP DWORD PTR [EDX + 084h], 0
hardware_00593018_005931b6:
        MOV DWORD PTR [EBP - 018h], EDX
hardware_00593018_005931b9:
        MOV DWORD PTR [EBP - 014h], EAX
hardware_00593018_005931bc:
        JLE hardware_00593018_00593218
hardware_00593018_005931be:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_00593018_005931c1:
        LEA EDX, [EAX + EAX]
hardware_00593018_005931c4:
        ADD EDX, EDX
hardware_00593018_005931c6:
        LEA ESI, [EDX + EDX*8]
hardware_00593018_005931c9:
        MOV ECX, DWORD PTR [EBP - 018h]
hardware_00593018_005931cc:
        ADD ESI, DWORD PTR [ECX + 088h]
hardware_00593018_005931d2:
        MOV DWORD PTR [EBP - 03ch], ESI
hardware_00593018_005931d5:
        MOV DWORD PTR [EBP - 4], 7
hardware_00593018_005931dc:
        MOV EAX, DWORD PTR [EBP - 03ch]
hardware_00593018_005931df:
        ADD EAX, 014h
hardware_00593018_005931e2:
        MOV DWORD PTR [EBP - 02ch], EAX
hardware_00593018_005931e5:
        MOV DWORD PTR [EBP - 4], 8
hardware_00593018_005931ec:
        MOV DWORD PTR [EBP - 4], 1
hardware_00593018_005931f3:
        MOV EAX, DWORD PTR [EBP - 02ch]
hardware_00593018_005931f6:
        MOV EDX, DWORD PTR [EAX + 8]
hardware_00593018_005931f9:
        TEST EDX, EDX
hardware_00593018_005931fb:
        JE hardware_00593018_00593206
hardware_00593018_005931fd:
        MOV ECX, DWORD PTR [EAX + 0ch]
hardware_00593018_00593200:
        MOV EAX, DWORD PTR [ECX]
hardware_00593018_00593202:
        PUSH EDX
hardware_00593018_00593203:
        CALL DWORD PTR [EAX + 024h]
hardware_00593018_00593206:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_00593018_00593209:
        INC EAX
hardware_00593018_0059320a:
        MOV EDX, DWORD PTR [EBP - 018h]
hardware_00593018_0059320d:
        MOV DWORD PTR [EBP - 014h], EAX
hardware_00593018_00593210:
        CMP EAX, DWORD PTR [EDX + 084h]
hardware_00593018_00593216:
        JL hardware_00593018_005931be
hardware_00593018_00593218:
        MOV EAX, EDX
hardware_00593018_0059321a:
        MOV EDX, DWORD PTR [EAX + 088h]
hardware_00593018_00593220:
        TEST EDX, EDX
hardware_00593018_00593222:
        JE hardware_00593018_00593230
hardware_00593018_00593224:
        MOV ECX, DWORD PTR [EAX + 08ch]
hardware_00593018_0059322a:
        MOV EBX, DWORD PTR [ECX]
hardware_00593018_0059322c:
        PUSH EDX
hardware_00593018_0059322d:
        CALL DWORD PTR [EBX + 024h]
hardware_00593018_00593230:
        MOV DWORD PTR [EBP - 4], 0
hardware_00593018_00593237:
        MOV EDX, DWORD PTR [EBP - 028h]
hardware_00593018_0059323a:
        XOR EAX, EAX
hardware_00593018_0059323c:
        CMP DWORD PTR [EDX + 074h], 0
hardware_00593018_00593240:
        MOV DWORD PTR [EBP - 018h], EDX
hardware_00593018_00593243:
        MOV DWORD PTR [EBP - 014h], EAX
hardware_00593018_00593246:
        JLE hardware_00593018_0059328d
hardware_00593018_00593248:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_00593018_0059324b:
        LEA ECX, [EAX + EAX]
hardware_00593018_0059324e:
        ADD ECX, ECX
hardware_00593018_00593250:
        ADD ECX, ECX
hardware_00593018_00593252:
        ADD ECX, ECX
hardware_00593018_00593254:
        MOV EDX, DWORD PTR [EBP - 018h]
hardware_00593018_00593257:
        ADD ECX, DWORD PTR [EDX + 078h]
hardware_00593018_0059325a:
        MOV DWORD PTR [EBP - 044h], ECX
hardware_00593018_0059325d:
        MOV DWORD PTR [EBP - 4], 9
hardware_00593018_00593264:
        MOV DWORD PTR [EBP - 4], 0
hardware_00593018_0059326b:
        MOV EAX, DWORD PTR [EBP - 044h]
hardware_00593018_0059326e:
        MOV EDX, DWORD PTR [EAX + 8]
hardware_00593018_00593271:
        TEST EDX, EDX
hardware_00593018_00593273:
        JE hardware_00593018_0059327e
hardware_00593018_00593275:
        MOV ECX, DWORD PTR [EAX + 0ch]
hardware_00593018_00593278:
        MOV EAX, DWORD PTR [ECX]
hardware_00593018_0059327a:
        PUSH EDX
hardware_00593018_0059327b:
        CALL DWORD PTR [EAX + 024h]
hardware_00593018_0059327e:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_00593018_00593281:
        INC EAX
hardware_00593018_00593282:
        MOV EDX, DWORD PTR [EBP - 018h]
hardware_00593018_00593285:
        MOV DWORD PTR [EBP - 014h], EAX
hardware_00593018_00593288:
        CMP EAX, DWORD PTR [EDX + 074h]
hardware_00593018_0059328b:
        JL hardware_00593018_00593248
hardware_00593018_0059328d:
        MOV EAX, EDX
hardware_00593018_0059328f:
        MOV EDX, DWORD PTR [EAX + 078h]
hardware_00593018_00593292:
        TEST EDX, EDX
hardware_00593018_00593294:
        JE hardware_00593018_0059329f
hardware_00593018_00593296:
        MOV ECX, DWORD PTR [EAX + 07ch]
hardware_00593018_00593299:
        MOV EBX, DWORD PTR [ECX]
hardware_00593018_0059329b:
        PUSH EDX
hardware_00593018_0059329c:
        CALL DWORD PTR [EBX + 024h]
hardware_00593018_0059329f:
        MOV DWORD PTR [EBP - 4], 0ffffffffh
hardware_00593018_005932a6:
        MOV EAX, DWORD PTR [EBP - 028h]
hardware_00593018_005932a9:
        MOV EDX, DWORD PTR [EAX + 05ch]
hardware_00593018_005932ac:
        TEST EDX, EDX
hardware_00593018_005932ae:
        JE hardware_00593018_005932b9
hardware_00593018_005932b0:
        MOV ECX, DWORD PTR [EAX + 060h]
hardware_00593018_005932b3:
        MOV EAX, DWORD PTR [ECX]
hardware_00593018_005932b5:
        PUSH EDX
hardware_00593018_005932b6:
        CALL DWORD PTR [EAX + 024h]
hardware_00593018_005932b9:
        MOV EDI, DWORD PTR [EBP - 024h]
hardware_00593018_005932bc:
        MOV ESI, DWORD PTR [EBP - 020h]
hardware_00593018_005932bf:
        MOV EBX, DWORD PTR [EBP - 01ch]
hardware_00593018_005932c2:
        MOV ECX, DWORD PTR [EBP - 0ch]
hardware_00593018_005932c5:
        MOV DWORD PTR FS:[0], ECX
hardware_00593018_005932cc:
        MOV ESP, EBP
hardware_00593018_005932ce:
        POP EBP
hardware_00593018_005932cf:
        RET
hardware_00593018_005932d0:
        MOV EDX, DWORD PTR [ESI + 8]
hardware_00593018_005932d3:
        JMP hardware_00593018_005930ca
    }
}
__declspec(naked) void hardwareNative005932d8() {
    __asm {
hardware_005932d8_005932d8:
        PUSH EDI
hardware_005932d8_005932d9:
        PUSH ESI
hardware_005932d8_005932da:
        PUSH EBP
hardware_005932d8_005932db:
        PUSH EBX
hardware_005932d8_005932dc:
        MOV EBX, ECX
hardware_005932d8_005932de:
        MOV EAX, DWORD PTR [ESP + 014h]
hardware_005932d8_005932e2:
        TEST EAX, EAX
hardware_005932d8_005932e4:
        JE hardware_005932d8_00593362
hardware_005932d8_005932e6:
        MOV EDI, DWORD PTR [ESP + 014h]
hardware_005932d8_005932ea:
        XOR EAX, EAX
hardware_005932d8_005932ec:
        MOV DH, BYTE PTR [EDI]
hardware_005932d8_005932ee:
        MOV ECX, EDI
hardware_005932d8_005932f0:
        TEST DH, DH
hardware_005932d8_005932f2:
        JE hardware_005932d8_005932fc
hardware_005932d8_005932f4:
        INC ECX
hardware_005932d8_005932f5:
        INC EAX
hardware_005932d8_005932f6:
        MOV DL, BYTE PTR [ECX]
hardware_005932d8_005932f8:
        TEST DL, DL
hardware_005932d8_005932fa:
        JNE hardware_005932d8_005932f4
hardware_005932d8_005932fc:
        MOV EDI, EAX
hardware_005932d8_005932fe:
        INC EDI
hardware_005932d8_005932ff:
        CMP EDI, DWORD PTR [EBX + 0a0h]
hardware_005932d8_00593305:
        JG hardware_005932d8_00593315
hardware_005932d8_00593307:
        MOV DWORD PTR [EBX + 0a4h], EDI
hardware_005932d8_0059330d:
        MOV EBP, DWORD PTR [EBX + 0a8h]
hardware_005932d8_00593313:
        JMP hardware_005932d8_0059334c
hardware_005932d8_00593315:
        MOV ESI, DWORD PTR [EBX + 0ach]
hardware_005932d8_0059331b:
        MOV EDX, DWORD PTR [ESI]
hardware_005932d8_0059331d:
        MOV ECX, ESI
hardware_005932d8_0059331f:
        PUSH EDI
hardware_005932d8_00593320:
        PUSH DWORD PTR [EBX + 0a8h]
hardware_005932d8_00593326:
        CALL DWORD PTR [EDX + 020h]
hardware_005932d8_00593329:
        MOV EBP, EAX
hardware_005932d8_0059332b:
        MOV EDX, DWORD PTR [ESI]
hardware_005932d8_0059332d:
        MOV ECX, ESI
hardware_005932d8_0059332f:
        PUSH EBP
hardware_005932d8_00593330:
        CALL DWORD PTR [EDX + 8]
hardware_005932d8_00593333:
        TEST EBP, EBP
hardware_005932d8_00593335:
        JE hardware_005932d8_0059335b
hardware_005932d8_00593337:
        MOV DWORD PTR [EBX + 0a4h], EDI
hardware_005932d8_0059333d:
        SHR EAX, 0
hardware_005932d8_00593340:
        MOV DWORD PTR [EBX + 0a0h], EAX
hardware_005932d8_00593346:
        MOV DWORD PTR [EBX + 0a8h], EBP
hardware_005932d8_0059334c:
        PUSH EDI
hardware_005932d8_0059334d:
        MOV EDX, DWORD PTR [ESP + 018h]
hardware_005932d8_00593351:
        PUSH EDX
hardware_005932d8_00593352:
        PUSH EBP
hardware_005932d8_00593353:
        CALL hardwareMove
hardware_005932d8_00593358:
        ADD ESP, 0ch
hardware_005932d8_0059335b:
        POP EBX
hardware_005932d8_0059335c:
        POP EBP
hardware_005932d8_0059335d:
        POP ESI
hardware_005932d8_0059335e:
        POP EDI
hardware_005932d8_0059335f:
        RET 4
hardware_005932d8_00593362:
        CMP DWORD PTR [EBX + 0a0h], 0
hardware_005932d8_00593369:
        JLE hardware_005932d8_0059337d
hardware_005932d8_0059336b:
        MOV DWORD PTR [EBX + 0a4h], 1
hardware_005932d8_00593375:
        MOV EBP, DWORD PTR [EBX + 0a8h]
hardware_005932d8_0059337b:
        JMP hardware_005932d8_005933b9
hardware_005932d8_0059337d:
        MOV ESI, DWORD PTR [EBX + 0ach]
hardware_005932d8_00593383:
        MOV EAX, DWORD PTR [ESI]
hardware_005932d8_00593385:
        MOV ECX, ESI
hardware_005932d8_00593387:
        PUSH 1
hardware_005932d8_00593389:
        PUSH DWORD PTR [EBX + 0a8h]
hardware_005932d8_0059338f:
        CALL DWORD PTR [EAX + 020h]
hardware_005932d8_00593392:
        MOV EBP, EAX
hardware_005932d8_00593394:
        MOV EDX, DWORD PTR [ESI]
hardware_005932d8_00593396:
        MOV ECX, ESI
hardware_005932d8_00593398:
        PUSH EBP
hardware_005932d8_00593399:
        CALL DWORD PTR [EDX + 8]
hardware_005932d8_0059339c:
        TEST EBP, EBP
hardware_005932d8_0059339e:
        JE hardware_005932d8_0059335b
hardware_005932d8_005933a0:
        MOV DWORD PTR [EBX + 0a4h], 1
hardware_005932d8_005933aa:
        SHR EAX, 0
hardware_005932d8_005933ad:
        MOV DWORD PTR [EBX + 0a0h], EAX
hardware_005932d8_005933b3:
        MOV DWORD PTR [EBX + 0a8h], EBP
hardware_005932d8_005933b9:
        MOV BYTE PTR [EBP], 0
hardware_005932d8_005933bd:
        POP EBX
hardware_005932d8_005933be:
        POP EBP
hardware_005932d8_005933bf:
        POP ESI
hardware_005932d8_005933c0:
        POP EDI
hardware_005932d8_005933c1:
        RET 4
    }
}
__declspec(naked) void hardwareNative005933c4() {
    __asm {
hardware_005933c4_005933c4:
        PUSH EBP
hardware_005933c4_005933c5:
        MOV EBP, ESP
hardware_005933c4_005933c7:
        PUSH -1
hardware_005933c4_005933c9:
        PUSH offset lrcHardwareInputHandler005933c4
hardware_005933c4_005933ce:
        MOV EAX, DWORD PTR FS:[0]
hardware_005933c4_005933d4:
        PUSH EAX
hardware_005933c4_005933d5:
        MOV DWORD PTR FS:[0], ESP
hardware_005933c4_005933dc:
        SUB ESP, 034h
hardware_005933c4_005933df:
        MOV DWORD PTR [EBP - 010h], ESP
hardware_005933c4_005933e2:
        MOV DWORD PTR [EBP - 038h], EDI
hardware_005933c4_005933e5:
        MOV DWORD PTR [EBP - 034h], ESI
hardware_005933c4_005933e8:
        MOV DWORD PTR [EBP - 030h], EBX
hardware_005933c4_005933eb:
        LEA EBX, [ECX + 080h]
hardware_005933c4_005933f1:
        MOV DWORD PTR [EBP - 014h], ECX
hardware_005933c4_005933f4:
        MOV EAX, DWORD PTR [ECX + 084h]
hardware_005933c4_005933fa:
        MOV EDX, DWORD PTR [ECX + 080h]
hardware_005933c4_00593400:
        MOV DWORD PTR [EBP - 01ch], EAX
hardware_005933c4_00593403:
        LEA EAX, [EAX + 1]
hardware_005933c4_00593406:
        CMP EAX, EDX
hardware_005933c4_00593408:
        JG hardware_005933c4_0059341a
hardware_005933c4_0059340a:
        MOV EDX, ECX
hardware_005933c4_0059340c:
        MOV ECX, DWORD PTR [EDX + 088h]
hardware_005933c4_00593412:
        MOV DWORD PTR [EDX + 084h], EAX
hardware_005933c4_00593418:
        JMP hardware_005933c4_00593487
hardware_005933c4_0059341a:
        ADD EDX, 8
hardware_005933c4_0059341d:
        CMP EAX, EDX
hardware_005933c4_0059341f:
        MOV ESI, ECX
hardware_005933c4_00593421:
        JG hardware_005933c4_00593425
hardware_005933c4_00593423:
        MOV EAX, EDX
hardware_005933c4_00593425:
        MOV EDI, DWORD PTR [ESI + 08ch]
hardware_005933c4_0059342b:
        MOV ESI, DWORD PTR [ESI + 088h]
hardware_005933c4_00593431:
        ADD EAX, EAX
hardware_005933c4_00593433:
        ADD EAX, EAX
hardware_005933c4_00593435:
        LEA EAX, [EAX + EAX*8]
hardware_005933c4_00593438:
        MOV EDX, DWORD PTR [EDI]
hardware_005933c4_0059343a:
        MOV ECX, EDI
hardware_005933c4_0059343c:
        PUSH EAX
hardware_005933c4_0059343d:
        PUSH ESI
hardware_005933c4_0059343e:
        CALL DWORD PTR [EDX + 01ch]
hardware_005933c4_00593441:
        MOV DWORD PTR [EBP - 024h], EAX
hardware_005933c4_00593444:
        MOV EAX, DWORD PTR [EDI]
hardware_005933c4_00593446:
        MOV ECX, EDI
hardware_005933c4_00593448:
        PUSH ESI
hardware_005933c4_00593449:
        CALL DWORD PTR [EAX + 8]
hardware_005933c4_0059344c:
        MOV EDX, EAX
hardware_005933c4_0059344e:
        MOV ECX, DWORD PTR [EBP - 024h]
hardware_005933c4_00593451:
        MOVZX ECX, CL
hardware_005933c4_00593454:
        TEST ECX, ECX
hardware_005933c4_00593456:
        JE hardware_005933c4_00593781
hardware_005933c4_0059345c:
        MOV ESI, DWORD PTR [EBP - 014h]
hardware_005933c4_0059345f:
        MOV EBX, DWORD PTR [ESI + 084h]
hardware_005933c4_00593465:
        MOV EAX, 038e38e39h
hardware_005933c4_0059346a:
        MUL EDX
hardware_005933c4_0059346c:
        SHR EDX, 3
hardware_005933c4_0059346f:
        MOV DWORD PTR [EBP - 01ch], EBX
hardware_005933c4_00593472:
        LEA EDI, [EBX + 1]
hardware_005933c4_00593475:
        MOV DWORD PTR [ESI + 080h], EDX
hardware_005933c4_0059347b:
        MOV DWORD PTR [ESI + 088h], ECX
hardware_005933c4_00593481:
        MOV DWORD PTR [ESI + 084h], EDI
hardware_005933c4_00593487:
        MOV EAX, DWORD PTR [EBP - 01ch]
hardware_005933c4_0059348a:
        LEA EDX, [EAX + 1]
hardware_005933c4_0059348d:
        CMP EAX, EDX
hardware_005933c4_0059348f:
        MOV DWORD PTR [EBP - 018h], EAX
hardware_005933c4_00593492:
        MOV DWORD PTR [EBP - 020h], EDX
hardware_005933c4_00593495:
        JGE hardware_005933c4_00593507
hardware_005933c4_00593497:
        MOV EAX, DWORD PTR [EBP - 018h]
hardware_005933c4_0059349a:
        LEA EDX, [EAX + EAX]
hardware_005933c4_0059349d:
        ADD EDX, EDX
hardware_005933c4_0059349f:
        LEA EAX, [EDX + EDX*8]
hardware_005933c4_005934a2:
        ADD EAX, ECX
hardware_005933c4_005934a4:
        JE hardware_005933c4_005934f9
hardware_005933c4_005934a6:
        MOV DWORD PTR [EBP - 4], 1
hardware_005933c4_005934ad:
        LEA EDX, [EAX + 014h]
hardware_005933c4_005934b0:
        MOV ECX, DWORD PTR [stringAllocator]
hardware_005933c4_005934b6:
        MOV ESI, 0
hardware_005933c4_005934bb:
        MOV DWORD PTR [EBP - 040h], EDX
hardware_005933c4_005934be:
        MOV DWORD PTR [EBP - 03ch], ECX
hardware_005933c4_005934c1:
        MOV DWORD PTR [EAX + 01ch], ESI
hardware_005933c4_005934c4:
        MOV EAX, DWORD PTR [EBP - 040h]
hardware_005933c4_005934c7:
        MOV DWORD PTR [EAX + 4], ESI
hardware_005933c4_005934ca:
        MOV EDI, DWORD PTR [EBP - 040h]
hardware_005933c4_005934cd:
        MOV DWORD PTR [EDI], ESI
hardware_005933c4_005934cf:
        MOV EAX, DWORD PTR [EBP - 040h]
hardware_005933c4_005934d2:
        MOV EBX, DWORD PTR [EBP - 03ch]
hardware_005933c4_005934d5:
        MOV DWORD PTR [EAX + 0ch], EBX
hardware_005933c4_005934d8:
        MOV DWORD PTR [EBP - 4], 2
hardware_005933c4_005934df:
        CMP DWORD PTR [EBP - 03ch], 0
hardware_005933c4_005934e3:
        JE hardware_005933c4_005936f4
hardware_005933c4_005934e9:
        MOV DWORD PTR [EBP - 4], 0ffffffffh
hardware_005933c4_005934f0:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_005933c4_005934f3:
        MOV ECX, DWORD PTR [EAX + 088h]
hardware_005933c4_005934f9:
        MOV EAX, DWORD PTR [EBP - 018h]
hardware_005933c4_005934fc:
        INC EAX
hardware_005933c4_005934fd:
        MOV EDX, DWORD PTR [EBP - 020h]
hardware_005933c4_00593500:
        MOV DWORD PTR [EBP - 018h], EAX
hardware_005933c4_00593503:
        CMP EAX, EDX
hardware_005933c4_00593505:
        JL hardware_005933c4_00593497
hardware_005933c4_00593507:
        MOV ESI, DWORD PTR [EBP - 01ch]
hardware_005933c4_0059350a:
        ADD ESI, ESI
hardware_005933c4_0059350c:
        ADD ESI, ESI
hardware_005933c4_0059350e:
        LEA ESI, [ESI + ESI*8]
hardware_005933c4_00593511:
        MOV EBX, DWORD PTR [EBP + 8]
hardware_005933c4_00593514:
        MOV EAX, DWORD PTR [EBP + 0ch]
hardware_005933c4_00593517:
        MOV DWORD PTR [ESI + ECX], EBX
hardware_005933c4_0059351a:
        MOV ECX, DWORD PTR [EBP - 014h]
hardware_005933c4_0059351d:
        MOV EDX, DWORD PTR [ECX + 088h]
hardware_005933c4_00593523:
        MOV DWORD PTR [ESI + EDX + 4], EAX
hardware_005933c4_00593527:
        MOV EBX, DWORD PTR [ECX + 088h]
hardware_005933c4_0059352d:
        MOV EDI, DWORD PTR [EBP + 010h]
hardware_005933c4_00593530:
        TEST EDI, EDI
hardware_005933c4_00593532:
        JE hardware_005933c4_0059369f
hardware_005933c4_00593538:
        MOV EDI, DWORD PTR [EBP + 010h]
hardware_005933c4_0059353b:
        XOR EAX, EAX
hardware_005933c4_0059353d:
        MOV DH, BYTE PTR [EDI]
hardware_005933c4_0059353f:
        MOV ECX, EDI
hardware_005933c4_00593541:
        TEST DH, DH
hardware_005933c4_00593543:
        JE hardware_005933c4_0059354d
hardware_005933c4_00593545:
        INC ECX
hardware_005933c4_00593546:
        INC EAX
hardware_005933c4_00593547:
        MOV DL, BYTE PTR [ECX]
hardware_005933c4_00593549:
        TEST DL, DL
hardware_005933c4_0059354b:
        JNE hardware_005933c4_00593545
hardware_005933c4_0059354d:
        MOV EDI, EAX
hardware_005933c4_0059354f:
        INC EDI
hardware_005933c4_00593550:
        CMP EDI, DWORD PTR [ESI + EBX + 014h]
hardware_005933c4_00593554:
        JG hardware_005933c4_00593563
hardware_005933c4_00593556:
        MOV DWORD PTR [ESI + EBX + 018h], EDI
hardware_005933c4_0059355a:
        MOV EDX, DWORD PTR [ESI + EBX + 01ch]
hardware_005933c4_0059355e:
        MOV DWORD PTR [EBP - 01ch], EDX
hardware_005933c4_00593561:
        JMP hardware_005933c4_00593596
hardware_005933c4_00593563:
        MOV ECX, DWORD PTR [ESI + EBX + 020h]
hardware_005933c4_00593567:
        MOV EDX, DWORD PTR [ECX]
hardware_005933c4_00593569:
        MOV DWORD PTR [EBP - 024h], ECX
hardware_005933c4_0059356c:
        PUSH EDI
hardware_005933c4_0059356d:
        PUSH DWORD PTR [ESI + EBX + 01ch]
hardware_005933c4_00593571:
        CALL DWORD PTR [EDX + 020h]
hardware_005933c4_00593574:
        MOV DWORD PTR [EBP - 01ch], EAX
hardware_005933c4_00593577:
        MOV ECX, DWORD PTR [EBP - 024h]
hardware_005933c4_0059357a:
        MOV EDX, DWORD PTR [ECX]
hardware_005933c4_0059357c:
        PUSH EAX
hardware_005933c4_0059357d:
        CALL DWORD PTR [EDX + 8]
hardware_005933c4_00593580:
        MOV EDX, DWORD PTR [EBP - 01ch]
hardware_005933c4_00593583:
        TEST EDX, EDX
hardware_005933c4_00593585:
        JE hardware_005933c4_005935a4
hardware_005933c4_00593587:
        MOV DWORD PTR [ESI + EBX + 018h], EDI
hardware_005933c4_0059358b:
        SHR EAX, 0
hardware_005933c4_0059358e:
        MOV DWORD PTR [ESI + EBX + 014h], EAX
hardware_005933c4_00593592:
        MOV DWORD PTR [ESI + EBX + 01ch], EDX
hardware_005933c4_00593596:
        PUSH EDI
hardware_005933c4_00593597:
        MOV EAX, DWORD PTR [EBP + 010h]
hardware_005933c4_0059359a:
        PUSH EAX
hardware_005933c4_0059359b:
        PUSH EDX
hardware_005933c4_0059359c:
        CALL hardwareMove
hardware_005933c4_005935a1:
        ADD ESP, 0ch
hardware_005933c4_005935a4:
        MOV EDX, DWORD PTR [EBP - 014h]
hardware_005933c4_005935a7:
        MOV EAX, DWORD PTR [EDX + 088h]
hardware_005933c4_005935ad:
        MOV EBX, DWORD PTR [EBP + 8]
hardware_005933c4_005935b0:
        MOV DWORD PTR [ESI + EAX + 0ch], 03783126fh
hardware_005933c4_005935b8:
        MOV ECX, DWORD PTR [EDX + 088h]
hardware_005933c4_005935be:
        CMP EBX, 7
hardware_005933c4_005935c1:
        FLD DWORD PTR [ESI + ECX + 0ch]
hardware_005933c4_005935c5:
        FCHS
hardware_005933c4_005935c7:
        FMUL DWORD PTR [hardwareData00900848]
hardware_005933c4_005935cd:
        FSTP DWORD PTR [ESI + ECX + 8]
hardware_005933c4_005935d1:
        JA hardware_005933c4_00593676
hardware_005933c4_005935d7:
        MOV EAX, DWORD PTR [EBP + 8]
hardware_005933c4_005935da:
        PUSHFD
        CMP EAX,0
        JZ hardwareAxisCase0
        CMP EAX,1
        JZ hardwareAxisCase1
        CMP EAX,2
        JZ hardwareAxisCase2
        CMP EAX,3
        JZ hardwareAxisCase3
        CMP EAX,4
        JZ hardwareAxisCase4
        CMP EAX,5
        JZ hardwareAxisCase5
        CMP EAX,6
        JZ hardwareAxisCase6
        MOV EDX,offset hardware_005933c4_005935e3
        JMP hardwareAxisCaseDone
        hardwareAxisCase0:
        MOV EDX,offset hardware_005933c4_00593664
        JMP hardwareAxisCaseDone
        hardwareAxisCase1:
        MOV EDX,offset hardware_005933c4_00593652
        JMP hardwareAxisCaseDone
        hardwareAxisCase2:
        MOV EDX,offset hardware_005933c4_00593640
        JMP hardwareAxisCaseDone
        hardwareAxisCase3:
        MOV EDX,offset hardware_005933c4_0059362e
        JMP hardwareAxisCaseDone
        hardwareAxisCase4:
        MOV EDX,offset hardware_005933c4_0059361c
        JMP hardwareAxisCaseDone
        hardwareAxisCase5:
        MOV EDX,offset hardware_005933c4_0059360a
        JMP hardwareAxisCaseDone
        hardwareAxisCase6:
        MOV EDX,offset hardware_005933c4_005935f8
        JMP hardwareAxisCaseDone
        hardwareAxisCaseDone:
        POPFD
hardware_005933c4_005935e1:
        JMP EDX
hardware_005933c4_005935e3:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_005933c4_005935e6:
        LEA EDX, [EAX + 028h]
hardware_005933c4_005935e9:
        MOV ECX, DWORD PTR [EAX + 088h]
hardware_005933c4_005935ef:
        MOV DWORD PTR [ESI + ECX + 010h], EDX
hardware_005933c4_005935f3:
        JMP hardware_005933c4_00593686
hardware_005933c4_005935f8:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_005933c4_005935fb:
        LEA EDX, [EAX + 024h]
hardware_005933c4_005935fe:
        MOV ECX, DWORD PTR [EAX + 088h]
hardware_005933c4_00593604:
        MOV DWORD PTR [ESI + ECX + 010h], EDX
hardware_005933c4_00593608:
        JMP hardware_005933c4_00593686
hardware_005933c4_0059360a:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_005933c4_0059360d:
        LEA EDX, [EAX + 020h]
hardware_005933c4_00593610:
        MOV ECX, DWORD PTR [EAX + 088h]
hardware_005933c4_00593616:
        MOV DWORD PTR [ESI + ECX + 010h], EDX
hardware_005933c4_0059361a:
        JMP hardware_005933c4_00593686
hardware_005933c4_0059361c:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_005933c4_0059361f:
        LEA EDX, [EAX + 01ch]
hardware_005933c4_00593622:
        MOV ECX, DWORD PTR [EAX + 088h]
hardware_005933c4_00593628:
        MOV DWORD PTR [ESI + ECX + 010h], EDX
hardware_005933c4_0059362c:
        JMP hardware_005933c4_00593686
hardware_005933c4_0059362e:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_005933c4_00593631:
        LEA EDX, [EAX + 018h]
hardware_005933c4_00593634:
        MOV ECX, DWORD PTR [EAX + 088h]
hardware_005933c4_0059363a:
        MOV DWORD PTR [ESI + ECX + 010h], EDX
hardware_005933c4_0059363e:
        JMP hardware_005933c4_00593686
hardware_005933c4_00593640:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_005933c4_00593643:
        LEA EDX, [EAX + 014h]
hardware_005933c4_00593646:
        MOV ECX, DWORD PTR [EAX + 088h]
hardware_005933c4_0059364c:
        MOV DWORD PTR [ESI + ECX + 010h], EDX
hardware_005933c4_00593650:
        JMP hardware_005933c4_00593686
hardware_005933c4_00593652:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_005933c4_00593655:
        LEA EDX, [EAX + 010h]
hardware_005933c4_00593658:
        MOV ECX, DWORD PTR [EAX + 088h]
hardware_005933c4_0059365e:
        MOV DWORD PTR [ESI + ECX + 010h], EDX
hardware_005933c4_00593662:
        JMP hardware_005933c4_00593686
hardware_005933c4_00593664:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_005933c4_00593667:
        LEA EDX, [EAX + 0ch]
hardware_005933c4_0059366a:
        MOV ECX, DWORD PTR [EAX + 088h]
hardware_005933c4_00593670:
        MOV DWORD PTR [ESI + ECX + 010h], EDX
hardware_005933c4_00593674:
        JMP hardware_005933c4_00593686
hardware_005933c4_00593676:
        MOV EAX, EDX
hardware_005933c4_00593678:
        MOV EDX, DWORD PTR [EAX + 088h]
hardware_005933c4_0059367e:
        MOV DWORD PTR [ESI + EDX + 010h], 0
hardware_005933c4_00593686:
        MOV EDI, DWORD PTR [EBP - 038h]
hardware_005933c4_00593689:
        MOV ESI, DWORD PTR [EBP - 034h]
hardware_005933c4_0059368c:
        MOV EBX, DWORD PTR [EBP - 030h]
hardware_005933c4_0059368f:
        MOV ECX, DWORD PTR [EBP - 0ch]
hardware_005933c4_00593692:
        MOV DWORD PTR FS:[0], ECX
hardware_005933c4_00593699:
        MOV ESP, EBP
hardware_005933c4_0059369b:
        POP EBP
hardware_005933c4_0059369c:
        RET 0ch
hardware_005933c4_0059369f:
        CMP DWORD PTR [ESI + EBX + 014h], 0
hardware_005933c4_005936a4:
        JLE hardware_005933c4_005936b4
hardware_005933c4_005936a6:
        MOV DWORD PTR [ESI + EBX + 018h], 1
hardware_005933c4_005936ae:
        MOV EDI, DWORD PTR [ESI + EBX + 01ch]
hardware_005933c4_005936b2:
        JMP hardware_005933c4_005936ec
hardware_005933c4_005936b4:
        MOV ECX, DWORD PTR [ESI + EBX + 020h]
hardware_005933c4_005936b8:
        MOV EAX, DWORD PTR [ECX]
hardware_005933c4_005936ba:
        MOV DWORD PTR [EBP - 028h], ECX
hardware_005933c4_005936bd:
        PUSH 1
hardware_005933c4_005936bf:
        PUSH DWORD PTR [ESI + EBX + 01ch]
hardware_005933c4_005936c3:
        CALL DWORD PTR [EAX + 020h]
hardware_005933c4_005936c6:
        MOV EDI, EAX
hardware_005933c4_005936c8:
        MOV ECX, DWORD PTR [EBP - 028h]
hardware_005933c4_005936cb:
        MOV EDX, DWORD PTR [ECX]
hardware_005933c4_005936cd:
        PUSH EDI
hardware_005933c4_005936ce:
        CALL DWORD PTR [EDX + 8]
hardware_005933c4_005936d1:
        TEST EDI, EDI
hardware_005933c4_005936d3:
        JE hardware_005933c4_005935a4
hardware_005933c4_005936d9:
        MOV DWORD PTR [ESI + EBX + 018h], 1
hardware_005933c4_005936e1:
        SHR EAX, 0
hardware_005933c4_005936e4:
        MOV DWORD PTR [ESI + EBX + 014h], EAX
hardware_005933c4_005936e8:
        MOV DWORD PTR [ESI + EBX + 01ch], EDI
hardware_005933c4_005936ec:
        MOV BYTE PTR [EDI], 0
hardware_005933c4_005936ef:
        JMP hardware_005933c4_005935a4
hardware_005933c4_005936f4:
        CALL hardwareRequiredStrings
hardware_005933c4_005936f9:
        MOV DWORD PTR [EBP - 024h], EAX
hardware_005933c4_005936fc:
        MOV EDX, DWORD PTR [EBP - 040h]
hardware_005933c4_005936ff:
        CMP EAX, DWORD PTR [EDX + 0ch]
hardware_005933c4_00593702:
        JE hardware_005933c4_005934e9
hardware_005933c4_00593708:
        CMP DWORD PTR [EDX + 8], 0
hardware_005933c4_0059370c:
        JE hardware_005933c4_00593779
hardware_005933c4_0059370e:
        MOV ECX, EAX
hardware_005933c4_00593710:
        MOV EAX, DWORD PTR [ECX]
hardware_005933c4_00593712:
        PUSH DWORD PTR [EDX + 4]
hardware_005933c4_00593715:
        CALL DWORD PTR [EAX + 010h]
hardware_005933c4_00593718:
        MOV DWORD PTR [EBP - 028h], EAX
hardware_005933c4_0059371b:
        MOV ECX, DWORD PTR [EBP - 024h]
hardware_005933c4_0059371e:
        MOV EDX, DWORD PTR [ECX]
hardware_005933c4_00593720:
        PUSH EAX
hardware_005933c4_00593721:
        CALL DWORD PTR [EDX + 8]
hardware_005933c4_00593724:
        MOV DWORD PTR [EBP - 02ch], EAX
hardware_005933c4_00593727:
        MOV EAX, DWORD PTR [EBP - 028h]
hardware_005933c4_0059372a:
        TEST EAX, EAX
hardware_005933c4_0059372c:
        JE hardware_005933c4_005934e9
hardware_005933c4_00593732:
        MOV EAX, DWORD PTR [EBP - 040h]
hardware_005933c4_00593735:
        MOV EDX, DWORD PTR [EBP - 028h]
hardware_005933c4_00593738:
        PUSH DWORD PTR [EAX + 4]
hardware_005933c4_0059373b:
        PUSH DWORD PTR [EAX + 8]
hardware_005933c4_0059373e:
        PUSH EDX
hardware_005933c4_0059373f:
        CALL hardwareMove
hardware_005933c4_00593744:
        ADD ESP, 0ch
hardware_005933c4_00593747:
        MOV EDX, DWORD PTR [EBP - 040h]
hardware_005933c4_0059374a:
        MOV EAX, DWORD PTR [EDX + 8]
hardware_005933c4_0059374d:
        TEST EAX, EAX
hardware_005933c4_0059374f:
        JE hardware_005933c4_0059375d
hardware_005933c4_00593751:
        MOV ECX, DWORD PTR [EDX + 0ch]
hardware_005933c4_00593754:
        MOV EDX, DWORD PTR [ECX]
hardware_005933c4_00593756:
        PUSH EAX
hardware_005933c4_00593757:
        CALL DWORD PTR [EDX + 024h]
hardware_005933c4_0059375a:
        MOV EDX, DWORD PTR [EBP - 040h]
hardware_005933c4_0059375d:
        MOV EAX, DWORD PTR [EBP - 024h]
hardware_005933c4_00593760:
        MOV EBX, DWORD PTR [EBP - 02ch]
hardware_005933c4_00593763:
        MOV DWORD PTR [EDX + 0ch], EAX
hardware_005933c4_00593766:
        MOV ECX, DWORD PTR [EBP - 040h]
hardware_005933c4_00593769:
        MOV EDX, DWORD PTR [EBP - 028h]
hardware_005933c4_0059376c:
        MOV DWORD PTR [ECX + 8], EDX
hardware_005933c4_0059376f:
        MOV ESI, DWORD PTR [EBP - 040h]
hardware_005933c4_00593772:
        MOV DWORD PTR [ESI], EBX
hardware_005933c4_00593774:
        JMP hardware_005933c4_005934e9
hardware_005933c4_00593779:
        MOV DWORD PTR [EDX + 0ch], EAX
hardware_005933c4_0059377c:
        JMP hardware_005933c4_005934e9
hardware_005933c4_00593781:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_005933c4_00593784:
        LEA ECX, [EAX + 088h]
hardware_005933c4_0059378a:
        LEA ESI, [EAX + 084h]
hardware_005933c4_00593790:
        PUSH 8
hardware_005933c4_00593792:
        MOV EDX, EBX
hardware_005933c4_00593794:
        PUSH 0
hardware_005933c4_00593796:
        PUSH 024h
hardware_005933c4_00593798:
        PUSH 1
hardware_005933c4_0059379a:
        PUSH DWORD PTR [EAX + 084h]
hardware_005933c4_005937a0:
        PUSH DWORD PTR [EAX + 08ch]
hardware_005933c4_005937a6:
        PUSH ESI
hardware_005933c4_005937a7:
        CALL hardwareInsertArray
hardware_005933c4_005937ac:
        MOV DWORD PTR [EBP - 01ch], EAX
hardware_005933c4_005937af:
        TEST EAX, EAX
hardware_005933c4_005937b1:
        JL hardware_005933c4_005937c1
hardware_005933c4_005937b3:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_005933c4_005937b6:
        MOV ECX, DWORD PTR [EAX + 088h]
hardware_005933c4_005937bc:
        JMP hardware_005933c4_00593487
hardware_005933c4_005937c1:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_005933c4_005937c4:
        MOV ECX, DWORD PTR [EAX + 088h]
hardware_005933c4_005937ca:
        JMP hardware_005933c4_00593507
    }
}
__declspec(naked) void hardwareNative005937d0() {
    __asm {
hardware_005937d0_005937d0:
        PUSH EBP
hardware_005937d0_005937d1:
        MOV EBP, ESP
hardware_005937d0_005937d3:
        PUSH -1
hardware_005937d0_005937d5:
        PUSH offset lrcHardwareInputHandler005937d0
hardware_005937d0_005937da:
        MOV EAX, DWORD PTR FS:[0]
hardware_005937d0_005937e0:
        PUSH EAX
hardware_005937d0_005937e1:
        MOV DWORD PTR FS:[0], ESP
hardware_005937d0_005937e8:
        SUB ESP, 04ch
hardware_005937d0_005937eb:
        MOV DWORD PTR [EBP - 010h], ESP
hardware_005937d0_005937ee:
        MOV DWORD PTR [EBP - 034h], EDI
hardware_005937d0_005937f1:
        MOV DWORD PTR [EBP - 030h], ESI
hardware_005937d0_005937f4:
        MOV DWORD PTR [EBP - 02ch], EBX
hardware_005937d0_005937f7:
        LEA EAX, [ECX + 070h]
hardware_005937d0_005937fa:
        MOV DWORD PTR [EBP - 020h], ECX
hardware_005937d0_005937fd:
        MOV EDX, DWORD PTR [ECX + 074h]
hardware_005937d0_00593800:
        CMP EDX, 020h
hardware_005937d0_00593803:
        MOV DWORD PTR [EBP - 024h], EAX
hardware_005937d0_00593806:
        JL hardware_005937d0_00593818
hardware_005937d0_00593808:
        MOV ECX, DWORD PTR [EBP - 0ch]
hardware_005937d0_0059380b:
        MOV DWORD PTR FS:[0], ECX
hardware_005937d0_00593812:
        MOV ESP, EBP
hardware_005937d0_00593814:
        POP EBP
hardware_005937d0_00593815:
        RET 4
hardware_005937d0_00593818:
        LEA EAX, [EBP - 050h]
hardware_005937d0_0059381b:
        MOV ECX, DWORD PTR [stringAllocator]
hardware_005937d0_00593821:
        MOV EDX, 0
hardware_005937d0_00593826:
        MOV DWORD PTR [EBP - 058h], EAX
hardware_005937d0_00593829:
        MOV DWORD PTR [EBP - 048h], EDX
hardware_005937d0_0059382c:
        MOV DWORD PTR [EBP - 04ch], EDX
hardware_005937d0_0059382f:
        MOV DWORD PTR [EBP - 050h], EDX
hardware_005937d0_00593832:
        MOV DWORD PTR [EBP - 044h], ECX
hardware_005937d0_00593835:
        MOV DWORD PTR [EBP - 4], 0
hardware_005937d0_0059383c:
        MOV EAX, DWORD PTR [EBP + 8]
hardware_005937d0_0059383f:
        TEST EAX, EAX
hardware_005937d0_00593841:
        JE hardware_005937d0_005938a8
hardware_005937d0_00593847:
        MOV EDI, DWORD PTR [EBP + 8]
hardware_005937d0_0059384a:
        XOR EAX, EAX
hardware_005937d0_0059384c:
        MOV DH, BYTE PTR [EDI]
hardware_005937d0_0059384e:
        MOV ECX, EDI
hardware_005937d0_00593850:
        TEST DH, DH
hardware_005937d0_00593852:
        JE hardware_005937d0_0059385c
hardware_005937d0_00593854:
        INC ECX
hardware_005937d0_00593855:
        INC EAX
hardware_005937d0_00593856:
        MOV DL, BYTE PTR [ECX]
hardware_005937d0_00593858:
        TEST DL, DL
hardware_005937d0_0059385a:
        JNE hardware_005937d0_00593854
hardware_005937d0_0059385c:
        MOV ESI, EAX
hardware_005937d0_0059385e:
        INC ESI
hardware_005937d0_0059385f:
        CMP ESI, DWORD PTR [EBP - 050h]
hardware_005937d0_00593862:
        JG hardware_005937d0_0059386c
hardware_005937d0_00593864:
        MOV DWORD PTR [EBP - 04ch], ESI
hardware_005937d0_00593867:
        MOV EBX, DWORD PTR [EBP - 048h]
hardware_005937d0_0059386a:
        JMP hardware_005937d0_0059389a
hardware_005937d0_0059386c:
        MOV ECX, DWORD PTR [EBP - 044h]
hardware_005937d0_0059386f:
        MOV EDX, DWORD PTR [ECX]
hardware_005937d0_00593871:
        MOV DWORD PTR [EBP - 028h], ECX
hardware_005937d0_00593874:
        PUSH ESI
hardware_005937d0_00593875:
        PUSH DWORD PTR [EBP - 048h]
hardware_005937d0_00593878:
        CALL DWORD PTR [EDX + 020h]
hardware_005937d0_0059387b:
        MOV EBX, EAX
hardware_005937d0_0059387d:
        MOV ECX, DWORD PTR [EBP - 028h]
hardware_005937d0_00593880:
        MOV EDX, DWORD PTR [ECX]
hardware_005937d0_00593882:
        PUSH EBX
hardware_005937d0_00593883:
        CALL DWORD PTR [EDX + 8]
hardware_005937d0_00593886:
        TEST EBX, EBX
hardware_005937d0_00593888:
        JE hardware_005937d0_005938a8
hardware_005937d0_0059388e:
        MOV DWORD PTR [EBP - 04ch], ESI
hardware_005937d0_00593891:
        SHR EAX, 0
hardware_005937d0_00593894:
        MOV DWORD PTR [EBP - 050h], EAX
hardware_005937d0_00593897:
        MOV DWORD PTR [EBP - 048h], EBX
hardware_005937d0_0059389a:
        PUSH ESI
hardware_005937d0_0059389b:
        MOV EDX, DWORD PTR [EBP + 8]
hardware_005937d0_0059389e:
        PUSH EDX
hardware_005937d0_0059389f:
        PUSH EBX
hardware_005937d0_005938a0:
        CALL hardwareMove
hardware_005937d0_005938a5:
        ADD ESP, 0ch
hardware_005937d0_005938a8:
        MOV DWORD PTR [EBP - 4], 1
hardware_005937d0_005938af:
        LEA EAX, [EBP - 050h]
hardware_005937d0_005938b2:
        MOV ECX, DWORD PTR [EBP - 020h]
hardware_005937d0_005938b5:
        MOV EDX, DWORD PTR [ECX + 074h]
hardware_005937d0_005938b8:
        MOV DWORD PTR [EBP - 014h], EAX
hardware_005937d0_005938bb:
        LEA EAX, [EDX + 1]
hardware_005937d0_005938be:
        MOV DWORD PTR [EBP - 028h], EDX
hardware_005937d0_005938c1:
        MOV EDX, DWORD PTR [ECX + 070h]
hardware_005937d0_005938c4:
        CMP EAX, EDX
hardware_005937d0_005938c6:
        JG hardware_005937d0_005938cf
hardware_005937d0_005938c8:
        MOV EDX, ECX
hardware_005937d0_005938ca:
        MOV DWORD PTR [EDX + 074h], EAX
hardware_005937d0_005938cd:
        JMP hardware_005937d0_00593924
hardware_005937d0_005938cf:
        ADD EDX, 8
hardware_005937d0_005938d2:
        CMP EAX, EDX
hardware_005937d0_005938d4:
        JG hardware_005937d0_005938d8
hardware_005937d0_005938d6:
        MOV EAX, EDX
hardware_005937d0_005938d8:
        MOV EDX, ECX
hardware_005937d0_005938da:
        MOV ESI, DWORD PTR [EDX + 07ch]
hardware_005937d0_005938dd:
        MOV EBX, DWORD PTR [EDX + 078h]
hardware_005937d0_005938e0:
        ADD EAX, EAX
hardware_005937d0_005938e2:
        ADD EAX, EAX
hardware_005937d0_005938e4:
        MOV DWORD PTR [EBP - 028h], EBX
hardware_005937d0_005938e7:
        ADD EAX, EAX
hardware_005937d0_005938e9:
        ADD EAX, EAX
hardware_005937d0_005938eb:
        MOV EDI, DWORD PTR [ESI]
hardware_005937d0_005938ed:
        MOV ECX, ESI
hardware_005937d0_005938ef:
        PUSH EAX
hardware_005937d0_005938f0:
        PUSH EBX
hardware_005937d0_005938f1:
        CALL DWORD PTR [EDI + 01ch]
hardware_005937d0_005938f4:
        MOV EBX, EAX
hardware_005937d0_005938f6:
        MOV EDI, DWORD PTR [ESI]
hardware_005937d0_005938f8:
        MOV EDX, DWORD PTR [EBP - 028h]
hardware_005937d0_005938fb:
        MOV ECX, ESI
hardware_005937d0_005938fd:
        PUSH EDX
hardware_005937d0_005938fe:
        CALL DWORD PTR [EDI + 8]
hardware_005937d0_00593901:
        MOVZX EBX, BL
hardware_005937d0_00593904:
        TEST EBX, EBX
hardware_005937d0_00593906:
        JE hardware_005937d0_00593a1a
hardware_005937d0_0059390c:
        MOV ECX, DWORD PTR [EBP - 020h]
hardware_005937d0_0059390f:
        MOV EDX, DWORD PTR [ECX + 074h]
hardware_005937d0_00593912:
        SHR EAX, 4
hardware_005937d0_00593915:
        MOV DWORD PTR [EBP - 028h], EDX
hardware_005937d0_00593918:
        MOV DWORD PTR [ECX + 070h], EAX
hardware_005937d0_0059391b:
        MOV DWORD PTR [ECX + 078h], EBX
hardware_005937d0_0059391e:
        LEA EAX, [EDX + 1]
hardware_005937d0_00593921:
        MOV DWORD PTR [ECX + 074h], EAX
hardware_005937d0_00593924:
        MOV EAX, DWORD PTR [EBP - 028h]
hardware_005937d0_00593927:
        LEA EDX, [EAX + 1]
hardware_005937d0_0059392a:
        CMP EAX, EDX
hardware_005937d0_0059392c:
        MOV DWORD PTR [EBP - 024h], EDX
hardware_005937d0_0059392f:
        JGE hardware_005937d0_005939dd
hardware_005937d0_00593935:
        MOV EAX, DWORD PTR [EBP - 028h]
hardware_005937d0_00593938:
        LEA EDX, [EAX + EAX]
hardware_005937d0_0059393b:
        LEA ESI, [EDX + EDX]
hardware_005937d0_0059393e:
        MOV DWORD PTR [EBP - 018h], EDX
hardware_005937d0_00593941:
        ADD ESI, ESI
hardware_005937d0_00593943:
        ADD ESI, ESI
hardware_005937d0_00593945:
        MOV ECX, DWORD PTR [EBP - 020h]
hardware_005937d0_00593948:
        MOV EBX, DWORD PTR [ECX + 078h]
hardware_005937d0_0059394b:
        ADD ESI, EBX
hardware_005937d0_0059394d:
        MOV DWORD PTR [EBP - 01ch], EBX
hardware_005937d0_00593950:
        JE hardware_005937d0_005939c7
hardware_005937d0_00593952:
        MOV DWORD PTR [EBP - 4], 2
hardware_005937d0_00593959:
        MOV EDI, DWORD PTR [EBP - 014h]
hardware_005937d0_0059395c:
        MOV ESI, DWORD PTR [EDI + 0ch]
hardware_005937d0_0059395f:
        MOV EDX, EBX
hardware_005937d0_00593961:
        MOV EBX, DWORD PTR [EBP - 018h]
hardware_005937d0_00593964:
        XOR EAX, EAX
hardware_005937d0_00593966:
        MOV DWORD PTR [EDX + EBX*8 + 0ch], ESI
hardware_005937d0_0059396a:
        MOV DWORD PTR [EDX + EBX*8 + 4], EAX
hardware_005937d0_0059396e:
        MOV DWORD PTR [EDX + EBX*8], EAX
hardware_005937d0_00593971:
        MOV EAX, DWORD PTR [EDI + 4]
hardware_005937d0_00593974:
        TEST EAX, EAX
hardware_005937d0_00593976:
        JNE hardware_005937d0_00593989
hardware_005937d0_00593978:
        XOR EBX, EBX
hardware_005937d0_0059397a:
        MOV ECX, DWORD PTR [EBP - 018h]
hardware_005937d0_0059397d:
        MOV DWORD PTR [EDX + ECX*8 + 8], 0
hardware_005937d0_00593985:
        XOR EAX, EAX
hardware_005937d0_00593987:
        JMP hardware_005937d0_005939a9
hardware_005937d0_00593989:
        MOV EDX, DWORD PTR [ESI]
hardware_005937d0_0059398b:
        MOV ECX, ESI
hardware_005937d0_0059398d:
        PUSH EAX
hardware_005937d0_0059398e:
        CALL DWORD PTR [EDX + 010h]
hardware_005937d0_00593991:
        MOV EBX, EAX
hardware_005937d0_00593993:
        MOV EDX, DWORD PTR [ESI]
hardware_005937d0_00593995:
        MOV ECX, ESI
hardware_005937d0_00593997:
        PUSH EBX
hardware_005937d0_00593998:
        CALL DWORD PTR [EDX + 8]
hardware_005937d0_0059399b:
        MOV EDX, DWORD PTR [EBP - 01ch]
hardware_005937d0_0059399e:
        MOV ECX, DWORD PTR [EBP - 018h]
hardware_005937d0_005939a1:
        TEST EBX, EBX
hardware_005937d0_005939a3:
        MOV DWORD PTR [EDX + ECX*8 + 8], EBX
hardware_005937d0_005939a7:
        JE hardware_005937d0_005939c0
hardware_005937d0_005939a9:
        MOV ESI, DWORD PTR [EDI + 4]
hardware_005937d0_005939ac:
        MOV DWORD PTR [EDX + ECX*8 + 4], ESI
hardware_005937d0_005939b0:
        MOV DWORD PTR [EDX + ECX*8], EAX
hardware_005937d0_005939b3:
        PUSH ESI
hardware_005937d0_005939b4:
        PUSH DWORD PTR [EDI + 8]
hardware_005937d0_005939b7:
        PUSH EBX
hardware_005937d0_005939b8:
        CALL hardwareMove
hardware_005937d0_005939bd:
        ADD ESP, 0ch
hardware_005937d0_005939c0:
        MOV DWORD PTR [EBP - 4], 1
hardware_005937d0_005939c7:
        MOV EAX, DWORD PTR [EBP - 028h]
hardware_005937d0_005939ca:
        INC EAX
hardware_005937d0_005939cb:
        MOV EDX, DWORD PTR [EBP - 024h]
hardware_005937d0_005939ce:
        MOV DWORD PTR [EBP - 028h], EAX
hardware_005937d0_005939d1:
        ADD DWORD PTR [EBP - 014h], 010h
hardware_005937d0_005939d5:
        CMP EAX, EDX
hardware_005937d0_005939d7:
        JL hardware_005937d0_00593935
hardware_005937d0_005939dd:
        LEA EAX, [EBP - 050h]
hardware_005937d0_005939e0:
        MOV DWORD PTR [EBP - 038h], EAX
hardware_005937d0_005939e3:
        MOV DWORD PTR [EBP - 4], 5
hardware_005937d0_005939ea:
        MOV DWORD PTR [EBP - 4], 0ffffffffh
hardware_005937d0_005939f1:
        MOV EAX, DWORD PTR [EBP - 048h]
hardware_005937d0_005939f4:
        TEST EAX, EAX
hardware_005937d0_005939f6:
        JE hardware_005937d0_00593a01
hardware_005937d0_005939f8:
        MOV ECX, DWORD PTR [EBP - 044h]
hardware_005937d0_005939fb:
        MOV EDX, DWORD PTR [ECX]
hardware_005937d0_005939fd:
        PUSH EAX
hardware_005937d0_005939fe:
        CALL DWORD PTR [EDX + 024h]
hardware_005937d0_00593a01:
        MOV EDI, DWORD PTR [EBP - 034h]
hardware_005937d0_00593a04:
        MOV ESI, DWORD PTR [EBP - 030h]
hardware_005937d0_00593a07:
        MOV EBX, DWORD PTR [EBP - 02ch]
hardware_005937d0_00593a0a:
        MOV ECX, DWORD PTR [EBP - 0ch]
hardware_005937d0_00593a0d:
        MOV DWORD PTR FS:[0], ECX
hardware_005937d0_00593a14:
        MOV ESP, EBP
hardware_005937d0_00593a16:
        POP EBP
hardware_005937d0_00593a17:
        RET 4
hardware_005937d0_00593a1a:
        MOV EBX, DWORD PTR [EBP - 020h]
hardware_005937d0_00593a1d:
        LEA ECX, [EBX + 078h]
hardware_005937d0_00593a20:
        LEA ESI, [EBX + 074h]
hardware_005937d0_00593a23:
        PUSH 8
hardware_005937d0_00593a25:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_005937d0_00593a28:
        PUSH EAX
hardware_005937d0_00593a29:
        MOV EDX, DWORD PTR [EBP - 024h]
hardware_005937d0_00593a2c:
        PUSH 010h
hardware_005937d0_00593a2e:
        PUSH 1
hardware_005937d0_00593a30:
        PUSH DWORD PTR [EBX + 074h]
hardware_005937d0_00593a33:
        PUSH DWORD PTR [EBX + 07ch]
hardware_005937d0_00593a36:
        PUSH ESI
hardware_005937d0_00593a37:
        CALL hardwareInsertArray
hardware_005937d0_00593a3c:
        MOV DWORD PTR [EBP - 028h], EAX
hardware_005937d0_00593a3f:
        TEST EAX, EAX
hardware_005937d0_00593a41:
        JL hardware_005937d0_005939dd
hardware_005937d0_00593a43:
        JMP hardware_005937d0_00593924
    }
}
__declspec(naked) void hardwareNative00593a48() {
    __asm {
hardware_00593a48_00593a48:
        PUSH EBP
hardware_00593a48_00593a49:
        MOV EBP, ESP
hardware_00593a48_00593a4b:
        PUSH -1
hardware_00593a48_00593a4d:
        PUSH offset lrcHardwareInputHandler00593a48
hardware_00593a48_00593a52:
        MOV EAX, DWORD PTR FS:[0]
hardware_00593a48_00593a58:
        PUSH EAX
hardware_00593a48_00593a59:
        MOV DWORD PTR FS:[0], ESP
hardware_00593a48_00593a60:
        SUB ESP, 04ch
hardware_00593a48_00593a63:
        MOV DWORD PTR [EBP - 010h], ESP
hardware_00593a48_00593a66:
        MOV DWORD PTR [EBP - 034h], EDI
hardware_00593a48_00593a69:
        MOV DWORD PTR [EBP - 030h], ESI
hardware_00593a48_00593a6c:
        MOV DWORD PTR [EBP - 02ch], EBX
hardware_00593a48_00593a6f:
        LEA EAX, [ECX + 090h]
hardware_00593a48_00593a75:
        MOV DWORD PTR [EBP - 020h], ECX
hardware_00593a48_00593a78:
        MOV EDX, DWORD PTR [ECX + 094h]
hardware_00593a48_00593a7e:
        CMP EDX, 4
hardware_00593a48_00593a81:
        MOV DWORD PTR [EBP - 024h], EAX
hardware_00593a48_00593a84:
        JGE hardware_00593a48_00593c91
hardware_00593a48_00593a8a:
        LEA EAX, [EBP - 050h]
hardware_00593a48_00593a8d:
        MOV ECX, DWORD PTR [stringAllocator]
hardware_00593a48_00593a93:
        MOV EDX, 0
hardware_00593a48_00593a98:
        MOV DWORD PTR [EBP - 058h], EAX
hardware_00593a48_00593a9b:
        MOV DWORD PTR [EBP - 048h], EDX
hardware_00593a48_00593a9e:
        MOV DWORD PTR [EBP - 04ch], EDX
hardware_00593a48_00593aa1:
        MOV DWORD PTR [EBP - 050h], EDX
hardware_00593a48_00593aa4:
        MOV DWORD PTR [EBP - 044h], ECX
hardware_00593a48_00593aa7:
        MOV DWORD PTR [EBP - 4], 0
hardware_00593a48_00593aae:
        MOV EAX, DWORD PTR [EBP + 8]
hardware_00593a48_00593ab1:
        TEST EAX, EAX
hardware_00593a48_00593ab3:
        JE hardware_00593a48_00593b1a
hardware_00593a48_00593ab9:
        MOV EDI, DWORD PTR [EBP + 8]
hardware_00593a48_00593abc:
        XOR EAX, EAX
hardware_00593a48_00593abe:
        MOV DH, BYTE PTR [EDI]
hardware_00593a48_00593ac0:
        MOV ECX, EDI
hardware_00593a48_00593ac2:
        TEST DH, DH
hardware_00593a48_00593ac4:
        JE hardware_00593a48_00593ace
hardware_00593a48_00593ac6:
        INC ECX
hardware_00593a48_00593ac7:
        INC EAX
hardware_00593a48_00593ac8:
        MOV DL, BYTE PTR [ECX]
hardware_00593a48_00593aca:
        TEST DL, DL
hardware_00593a48_00593acc:
        JNE hardware_00593a48_00593ac6
hardware_00593a48_00593ace:
        MOV ESI, EAX
hardware_00593a48_00593ad0:
        INC ESI
hardware_00593a48_00593ad1:
        CMP ESI, DWORD PTR [EBP - 050h]
hardware_00593a48_00593ad4:
        JG hardware_00593a48_00593ade
hardware_00593a48_00593ad6:
        MOV DWORD PTR [EBP - 04ch], ESI
hardware_00593a48_00593ad9:
        MOV EBX, DWORD PTR [EBP - 048h]
hardware_00593a48_00593adc:
        JMP hardware_00593a48_00593b0c
hardware_00593a48_00593ade:
        MOV ECX, DWORD PTR [EBP - 044h]
hardware_00593a48_00593ae1:
        MOV EDX, DWORD PTR [ECX]
hardware_00593a48_00593ae3:
        MOV DWORD PTR [EBP - 028h], ECX
hardware_00593a48_00593ae6:
        PUSH ESI
hardware_00593a48_00593ae7:
        PUSH DWORD PTR [EBP - 048h]
hardware_00593a48_00593aea:
        CALL DWORD PTR [EDX + 020h]
hardware_00593a48_00593aed:
        MOV EBX, EAX
hardware_00593a48_00593aef:
        MOV ECX, DWORD PTR [EBP - 028h]
hardware_00593a48_00593af2:
        MOV EDX, DWORD PTR [ECX]
hardware_00593a48_00593af4:
        PUSH EBX
hardware_00593a48_00593af5:
        CALL DWORD PTR [EDX + 8]
hardware_00593a48_00593af8:
        TEST EBX, EBX
hardware_00593a48_00593afa:
        JE hardware_00593a48_00593b1a
hardware_00593a48_00593b00:
        MOV DWORD PTR [EBP - 04ch], ESI
hardware_00593a48_00593b03:
        SHR EAX, 0
hardware_00593a48_00593b06:
        MOV DWORD PTR [EBP - 050h], EAX
hardware_00593a48_00593b09:
        MOV DWORD PTR [EBP - 048h], EBX
hardware_00593a48_00593b0c:
        PUSH ESI
hardware_00593a48_00593b0d:
        MOV EDX, DWORD PTR [EBP + 8]
hardware_00593a48_00593b10:
        PUSH EDX
hardware_00593a48_00593b11:
        PUSH EBX
hardware_00593a48_00593b12:
        CALL hardwareMove
hardware_00593a48_00593b17:
        ADD ESP, 0ch
hardware_00593a48_00593b1a:
        MOV DWORD PTR [EBP - 4], 1
hardware_00593a48_00593b21:
        LEA EAX, [EBP - 050h]
hardware_00593a48_00593b24:
        MOV ECX, DWORD PTR [EBP - 020h]
hardware_00593a48_00593b27:
        MOV EDX, DWORD PTR [ECX + 094h]
hardware_00593a48_00593b2d:
        MOV DWORD PTR [EBP - 014h], EAX
hardware_00593a48_00593b30:
        LEA EAX, [EDX + 1]
hardware_00593a48_00593b33:
        MOV DWORD PTR [EBP - 028h], EDX
hardware_00593a48_00593b36:
        MOV EDX, DWORD PTR [ECX + 090h]
hardware_00593a48_00593b3c:
        CMP EAX, EDX
hardware_00593a48_00593b3e:
        JG hardware_00593a48_00593b4a
hardware_00593a48_00593b40:
        MOV EDX, ECX
hardware_00593a48_00593b42:
        MOV DWORD PTR [EDX + 094h], EAX
hardware_00593a48_00593b48:
        JMP hardware_00593a48_00593bb1
hardware_00593a48_00593b4a:
        ADD EDX, 8
hardware_00593a48_00593b4d:
        CMP EAX, EDX
hardware_00593a48_00593b4f:
        JG hardware_00593a48_00593b53
hardware_00593a48_00593b51:
        MOV EAX, EDX
hardware_00593a48_00593b53:
        MOV EDX, ECX
hardware_00593a48_00593b55:
        MOV ESI, DWORD PTR [EDX + 09ch]
hardware_00593a48_00593b5b:
        MOV EBX, DWORD PTR [EDX + 098h]
hardware_00593a48_00593b61:
        ADD EAX, EAX
hardware_00593a48_00593b63:
        ADD EAX, EAX
hardware_00593a48_00593b65:
        MOV DWORD PTR [EBP - 028h], EBX
hardware_00593a48_00593b68:
        ADD EAX, EAX
hardware_00593a48_00593b6a:
        ADD EAX, EAX
hardware_00593a48_00593b6c:
        MOV EDI, DWORD PTR [ESI]
hardware_00593a48_00593b6e:
        MOV ECX, ESI
hardware_00593a48_00593b70:
        PUSH EAX
hardware_00593a48_00593b71:
        PUSH EBX
hardware_00593a48_00593b72:
        CALL DWORD PTR [EDI + 01ch]
hardware_00593a48_00593b75:
        MOV EBX, EAX
hardware_00593a48_00593b77:
        MOV EDI, DWORD PTR [ESI]
hardware_00593a48_00593b79:
        MOV EDX, DWORD PTR [EBP - 028h]
hardware_00593a48_00593b7c:
        MOV ECX, ESI
hardware_00593a48_00593b7e:
        PUSH EDX
hardware_00593a48_00593b7f:
        CALL DWORD PTR [EDI + 8]
hardware_00593a48_00593b82:
        MOVZX EBX, BL
hardware_00593a48_00593b85:
        TEST EBX, EBX
hardware_00593a48_00593b87:
        JE hardware_00593a48_00593caa
hardware_00593a48_00593b8d:
        MOV ECX, DWORD PTR [EBP - 020h]
hardware_00593a48_00593b90:
        MOV EDX, DWORD PTR [ECX + 094h]
hardware_00593a48_00593b96:
        SHR EAX, 4
hardware_00593a48_00593b99:
        MOV DWORD PTR [EBP - 028h], EDX
hardware_00593a48_00593b9c:
        MOV DWORD PTR [ECX + 090h], EAX
hardware_00593a48_00593ba2:
        MOV DWORD PTR [ECX + 098h], EBX
hardware_00593a48_00593ba8:
        LEA EAX, [EDX + 1]
hardware_00593a48_00593bab:
        MOV DWORD PTR [ECX + 094h], EAX
hardware_00593a48_00593bb1:
        MOV EAX, DWORD PTR [EBP - 028h]
hardware_00593a48_00593bb4:
        LEA EDX, [EAX + 1]
hardware_00593a48_00593bb7:
        CMP EAX, EDX
hardware_00593a48_00593bb9:
        MOV DWORD PTR [EBP - 024h], EDX
hardware_00593a48_00593bbc:
        JGE hardware_00593a48_00593c6d
hardware_00593a48_00593bc2:
        MOV EAX, DWORD PTR [EBP - 028h]
hardware_00593a48_00593bc5:
        LEA EDX, [EAX + EAX]
hardware_00593a48_00593bc8:
        LEA ESI, [EDX + EDX]
hardware_00593a48_00593bcb:
        MOV DWORD PTR [EBP - 01ch], EDX
hardware_00593a48_00593bce:
        ADD ESI, ESI
hardware_00593a48_00593bd0:
        ADD ESI, ESI
hardware_00593a48_00593bd2:
        MOV ECX, DWORD PTR [EBP - 020h]
hardware_00593a48_00593bd5:
        MOV EBX, DWORD PTR [ECX + 098h]
hardware_00593a48_00593bdb:
        ADD ESI, EBX
hardware_00593a48_00593bdd:
        MOV DWORD PTR [EBP - 018h], EBX
hardware_00593a48_00593be0:
        JE hardware_00593a48_00593c57
hardware_00593a48_00593be2:
        MOV DWORD PTR [EBP - 4], 2
hardware_00593a48_00593be9:
        MOV EDI, DWORD PTR [EBP - 014h]
hardware_00593a48_00593bec:
        MOV ESI, DWORD PTR [EDI + 0ch]
hardware_00593a48_00593bef:
        MOV EBX, EDX
hardware_00593a48_00593bf1:
        MOV EDX, DWORD PTR [EBP - 018h]
hardware_00593a48_00593bf4:
        XOR EAX, EAX
hardware_00593a48_00593bf6:
        MOV DWORD PTR [EDX + EBX*8 + 0ch], ESI
hardware_00593a48_00593bfa:
        MOV DWORD PTR [EDX + EBX*8 + 4], EAX
hardware_00593a48_00593bfe:
        MOV DWORD PTR [EDX + EBX*8], EAX
hardware_00593a48_00593c01:
        MOV EAX, DWORD PTR [EDI + 4]
hardware_00593a48_00593c04:
        TEST EAX, EAX
hardware_00593a48_00593c06:
        JNE hardware_00593a48_00593c19
hardware_00593a48_00593c08:
        XOR EBX, EBX
hardware_00593a48_00593c0a:
        MOV ECX, DWORD PTR [EBP - 01ch]
hardware_00593a48_00593c0d:
        MOV DWORD PTR [EDX + ECX*8 + 8], 0
hardware_00593a48_00593c15:
        XOR EAX, EAX
hardware_00593a48_00593c17:
        JMP hardware_00593a48_00593c39
hardware_00593a48_00593c19:
        MOV EDX, DWORD PTR [ESI]
hardware_00593a48_00593c1b:
        MOV ECX, ESI
hardware_00593a48_00593c1d:
        PUSH EAX
hardware_00593a48_00593c1e:
        CALL DWORD PTR [EDX + 010h]
hardware_00593a48_00593c21:
        MOV EBX, EAX
hardware_00593a48_00593c23:
        MOV EDX, DWORD PTR [ESI]
hardware_00593a48_00593c25:
        MOV ECX, ESI
hardware_00593a48_00593c27:
        PUSH EBX
hardware_00593a48_00593c28:
        CALL DWORD PTR [EDX + 8]
hardware_00593a48_00593c2b:
        MOV ECX, DWORD PTR [EBP - 01ch]
hardware_00593a48_00593c2e:
        MOV EDX, DWORD PTR [EBP - 018h]
hardware_00593a48_00593c31:
        TEST EBX, EBX
hardware_00593a48_00593c33:
        MOV DWORD PTR [EDX + ECX*8 + 8], EBX
hardware_00593a48_00593c37:
        JE hardware_00593a48_00593c50
hardware_00593a48_00593c39:
        MOV ESI, DWORD PTR [EDI + 4]
hardware_00593a48_00593c3c:
        MOV DWORD PTR [EDX + ECX*8 + 4], ESI
hardware_00593a48_00593c40:
        MOV DWORD PTR [EDX + ECX*8], EAX
hardware_00593a48_00593c43:
        PUSH ESI
hardware_00593a48_00593c44:
        PUSH DWORD PTR [EDI + 8]
hardware_00593a48_00593c47:
        PUSH EBX
hardware_00593a48_00593c48:
        CALL hardwareMove
hardware_00593a48_00593c4d:
        ADD ESP, 0ch
hardware_00593a48_00593c50:
        MOV DWORD PTR [EBP - 4], 1
hardware_00593a48_00593c57:
        MOV EAX, DWORD PTR [EBP - 028h]
hardware_00593a48_00593c5a:
        INC EAX
hardware_00593a48_00593c5b:
        MOV EDX, DWORD PTR [EBP - 024h]
hardware_00593a48_00593c5e:
        MOV DWORD PTR [EBP - 028h], EAX
hardware_00593a48_00593c61:
        ADD DWORD PTR [EBP - 014h], 010h
hardware_00593a48_00593c65:
        CMP EAX, EDX
hardware_00593a48_00593c67:
        JL hardware_00593a48_00593bc2
hardware_00593a48_00593c6d:
        LEA EAX, [EBP - 050h]
hardware_00593a48_00593c70:
        MOV DWORD PTR [EBP - 038h], EAX
hardware_00593a48_00593c73:
        MOV DWORD PTR [EBP - 4], 5
hardware_00593a48_00593c7a:
        MOV DWORD PTR [EBP - 4], 0ffffffffh
hardware_00593a48_00593c81:
        MOV EAX, DWORD PTR [EBP - 048h]
hardware_00593a48_00593c84:
        TEST EAX, EAX
hardware_00593a48_00593c86:
        JE hardware_00593a48_00593c91
hardware_00593a48_00593c88:
        MOV ECX, DWORD PTR [EBP - 044h]
hardware_00593a48_00593c8b:
        MOV EDX, DWORD PTR [ECX]
hardware_00593a48_00593c8d:
        PUSH EAX
hardware_00593a48_00593c8e:
        CALL DWORD PTR [EDX + 024h]
hardware_00593a48_00593c91:
        MOV EDI, DWORD PTR [EBP - 034h]
hardware_00593a48_00593c94:
        MOV ESI, DWORD PTR [EBP - 030h]
hardware_00593a48_00593c97:
        MOV EBX, DWORD PTR [EBP - 02ch]
hardware_00593a48_00593c9a:
        MOV ECX, DWORD PTR [EBP - 0ch]
hardware_00593a48_00593c9d:
        MOV DWORD PTR FS:[0], ECX
hardware_00593a48_00593ca4:
        MOV ESP, EBP
hardware_00593a48_00593ca6:
        POP EBP
hardware_00593a48_00593ca7:
        RET 4
hardware_00593a48_00593caa:
        MOV EBX, DWORD PTR [EBP - 020h]
hardware_00593a48_00593cad:
        LEA ECX, [EBX + 098h]
hardware_00593a48_00593cb3:
        LEA ESI, [EBX + 094h]
hardware_00593a48_00593cb9:
        PUSH 8
hardware_00593a48_00593cbb:
        MOV EAX, DWORD PTR [EBP - 014h]
hardware_00593a48_00593cbe:
        PUSH EAX
hardware_00593a48_00593cbf:
        MOV EDX, DWORD PTR [EBP - 024h]
hardware_00593a48_00593cc2:
        PUSH 010h
hardware_00593a48_00593cc4:
        PUSH 1
hardware_00593a48_00593cc6:
        PUSH DWORD PTR [EBX + 094h]
hardware_00593a48_00593ccc:
        PUSH DWORD PTR [EBX + 09ch]
hardware_00593a48_00593cd2:
        PUSH ESI
hardware_00593a48_00593cd3:
        CALL hardwareInsertArray
hardware_00593a48_00593cd8:
        MOV DWORD PTR [EBP - 028h], EAX
hardware_00593a48_00593cdb:
        TEST EAX, EAX
hardware_00593a48_00593cdd:
        JL hardware_00593a48_00593c6d
hardware_00593a48_00593cdf:
        JMP hardware_00593a48_00593bb1
    }
}
__declspec(naked) void hardwareNative00593ce4() {
    __asm {
hardware_00593ce4_00593ce4:
        PUSH EBX
hardware_00593ce4_00593ce5:
        PUSH ESI
hardware_00593ce4_00593ce6:
        MOV EBX, ECX
hardware_00593ce4_00593ce8:
        MOV EAX, DWORD PTR [EBX + 4]
hardware_00593ce4_00593ceb:
        TEST EAX, EAX
hardware_00593ce4_00593ced:
        JE hardware_00593ce4_00593d24
hardware_00593ce4_00593cef:
        MOV EDX, DWORD PTR [EAX]
hardware_00593ce4_00593cf1:
        PUSH EAX
hardware_00593ce4_00593cf2:
        CALL DWORD PTR [EDX + 01ch]
hardware_00593ce4_00593cf5:
        CMP EAX, 1
hardware_00593ce4_00593cf8:
        JE hardware_00593ce4_00593d24
hardware_00593ce4_00593cfa:
        TEST EAX, EAX
hardware_00593ce4_00593cfc:
        JL hardware_00593ce4_00593d24
hardware_00593ce4_00593cfe:
        MOV EAX, DWORD PTR [EBX + 058h]
hardware_00593ce4_00593d01:
        DEC EAX
hardware_00593ce4_00593d02:
        TEST EAX, EAX
hardware_00593ce4_00593d04:
        JL hardware_00593ce4_00593d24
hardware_00593ce4_00593d06:
        MOV DWORD PTR [ESP], ESI
hardware_00593ce4_00593d09:
        MOV ESI, EBX
hardware_00593ce4_00593d0b:
        MOV EBX, EAX
hardware_00593ce4_00593d0d:
        MOV EDX, DWORD PTR [ESI + 05ch]
hardware_00593ce4_00593d10:
        MOV ECX, DWORD PTR [EDX + EBX*4]
hardware_00593ce4_00593d13:
        DEC EBX
hardware_00593ce4_00593d14:
        TEST ECX, ECX
hardware_00593ce4_00593d16:
        JE hardware_00593ce4_00593d1d
hardware_00593ce4_00593d18:
        MOV EDX, DWORD PTR [ECX]
hardware_00593ce4_00593d1a:
        CALL DWORD PTR [EDX + 018h]
hardware_00593ce4_00593d1d:
        TEST EBX, EBX
hardware_00593ce4_00593d1f:
        JGE hardware_00593ce4_00593d0d
hardware_00593ce4_00593d21:
        MOV ESI, DWORD PTR [ESP]
hardware_00593ce4_00593d24:
        POP ECX
hardware_00593ce4_00593d25:
        POP EBX
hardware_00593ce4_00593d26:
        RET
    }
}
__declspec(naked) void hardwareNative00593d28() {
    __asm {
hardware_00593d28_00593d28:
        MOV EAX, DWORD PTR [ECX + 4]
hardware_00593d28_00593d2b:
        TEST EAX, EAX
hardware_00593d28_00593d2d:
        JE hardware_00593d28_00593d35
hardware_00593d28_00593d2f:
        MOV EDX, DWORD PTR [EAX]
hardware_00593d28_00593d31:
        PUSH EAX
hardware_00593d28_00593d32:
        CALL DWORD PTR [EDX + 020h]
hardware_00593d28_00593d35:
        RET
    }
}
__declspec(naked) void hardwareNative00593d38() {
    __asm {
hardware_00593d38_00593d38:
        PUSH EBX
hardware_00593d38_00593d39:
        PUSH ESI
hardware_00593d38_00593d3a:
        MOV EBX, ECX
hardware_00593d38_00593d3c:
        MOV EDX, DWORD PTR [EBX + 4]
hardware_00593d38_00593d3f:
        TEST EDX, EDX
hardware_00593d38_00593d41:
        JE hardware_00593d38_00593d5f
hardware_00593d38_00593d43:
        MOVZX EAX, BYTE PTR [EBX + 06ch]
hardware_00593d38_00593d47:
        TEST EAX, EAX
hardware_00593d38_00593d49:
        JE hardware_00593d38_00593d5f
hardware_00593d38_00593d4b:
        MOV EAX, DWORD PTR [EDX]
hardware_00593d38_00593d4d:
        PUSH EDX
hardware_00593d38_00593d4e:
        CALL DWORD PTR [EAX + 064h]
hardware_00593d38_00593d51:
        CMP EAX, 08007001eh
hardware_00593d38_00593d56:
        JE hardware_00593d38_00593d62
hardware_00593d38_00593d58:
        CMP EAX, 08007000ch
hardware_00593d38_00593d5d:
        JE hardware_00593d38_00593d62
hardware_00593d38_00593d5f:
        POP ECX
hardware_00593d38_00593d60:
        POP EBX
hardware_00593d38_00593d61:
        RET
hardware_00593d38_00593d62:
        MOV EDX, DWORD PTR [EBX + 4]
hardware_00593d38_00593d65:
        TEST EDX, EDX
hardware_00593d38_00593d67:
        JE hardware_00593d38_00593d9f
hardware_00593d38_00593d69:
        MOV EAX, DWORD PTR [EDX]
hardware_00593d38_00593d6b:
        PUSH EDX
hardware_00593d38_00593d6c:
        CALL DWORD PTR [EAX + 01ch]
hardware_00593d38_00593d6f:
        CMP EAX, 1
hardware_00593d38_00593d72:
        JE hardware_00593d38_00593dac
hardware_00593d38_00593d74:
        TEST EAX, EAX
hardware_00593d38_00593d76:
        JL hardware_00593d38_00593da7
hardware_00593d38_00593d78:
        MOV EAX, DWORD PTR [EBX + 058h]
hardware_00593d38_00593d7b:
        DEC EAX
hardware_00593d38_00593d7c:
        TEST EAX, EAX
hardware_00593d38_00593d7e:
        JL hardware_00593d38_00593db1
hardware_00593d38_00593d80:
        MOV DWORD PTR [ESP], ESI
hardware_00593d38_00593d83:
        MOV ESI, EAX
hardware_00593d38_00593d85:
        MOV EDX, DWORD PTR [EBX + 05ch]
hardware_00593d38_00593d88:
        MOV ECX, DWORD PTR [EDX + ESI*4]
hardware_00593d38_00593d8b:
        DEC ESI
hardware_00593d38_00593d8c:
        TEST ECX, ECX
hardware_00593d38_00593d8e:
        JE hardware_00593d38_00593d95
hardware_00593d38_00593d90:
        MOV EDX, DWORD PTR [ECX]
hardware_00593d38_00593d92:
        CALL DWORD PTR [EDX + 018h]
hardware_00593d38_00593d95:
        TEST ESI, ESI
hardware_00593d38_00593d97:
        JGE hardware_00593d38_00593d85
hardware_00593d38_00593d99:
        MOV ESI, DWORD PTR [ESP]
hardware_00593d38_00593d9c:
        MOV EDX, DWORD PTR [EBX + 4]
hardware_00593d38_00593d9f:
        MOV EAX, DWORD PTR [EDX]
hardware_00593d38_00593da1:
        PUSH EDX
hardware_00593d38_00593da2:
        CALL DWORD PTR [EAX + 064h]
hardware_00593d38_00593da5:
        JMP hardware_00593d38_00593d5f
hardware_00593d38_00593da7:
        MOV EDX, DWORD PTR [EBX + 4]
hardware_00593d38_00593daa:
        JMP hardware_00593d38_00593d9f
hardware_00593d38_00593dac:
        MOV EDX, DWORD PTR [EBX + 4]
hardware_00593d38_00593daf:
        JMP hardware_00593d38_00593d9f
hardware_00593d38_00593db1:
        MOV EDX, DWORD PTR [EBX + 4]
hardware_00593d38_00593db4:
        JMP hardware_00593d38_00593d9f
    }
}
__declspec(naked) void hardwareNative00593db8() {
    __asm {
hardware_00593db8_00593db8:
        PUSH EBX
hardware_00593db8_00593db9:
        SUB ESP, 0114h
hardware_00593db8_00593dbf:
        MOV EBX, ECX
hardware_00593db8_00593dc1:
        MOV EDX, DWORD PTR [EBX + 4]
hardware_00593db8_00593dc4:
        MOV ECX, DWORD PTR [EDX]
hardware_00593db8_00593dc6:
        LEA EAX, [ESP + 4]
hardware_00593db8_00593dca:
        PUSH EAX
hardware_00593db8_00593dcb:
        PUSH 0110h
hardware_00593db8_00593dd0:
        PUSH EDX
hardware_00593db8_00593dd1:
        CALL DWORD PTR [ECX + 024h]
hardware_00593db8_00593dd4:
        CMP EAX, 08007001eh
hardware_00593db8_00593dd9:
        JE hardware_00593db8_005941d6
hardware_00593db8_00593ddf:
        CMP EAX, 08007000ch
hardware_00593db8_00593de4:
        JE hardware_00593db8_005941d6
hardware_00593db8_00593dea:
        TEST EAX, EAX
hardware_00593db8_00593dec:
        JL hardware_00593db8_005941ce
hardware_00593db8_00593df2:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_00593db8_00593df6:
        MOV EDX, DWORD PTR [ESP + 8]
hardware_00593db8_00593dfa:
        MOV DWORD PTR [EBX + 0ch], EAX
hardware_00593db8_00593dfd:
        MOV EAX, DWORD PTR [ESP + 0ch]
hardware_00593db8_00593e01:
        MOV DWORD PTR [EBX + 010h], EDX
hardware_00593db8_00593e04:
        MOVZX EDX, BYTE PTR [ESP + 034h]
hardware_00593db8_00593e09:
        TEST EDX, 080h
hardware_00593db8_00593e0f:
        MOV DWORD PTR [EBX + 014h], EAX
hardware_00593db8_00593e12:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_00593db8_00593e16:
        MOV DWORD PTR [EBX + 018h], EAX
hardware_00593db8_00593e19:
        MOV EAX, DWORD PTR [ESP + 014h]
hardware_00593db8_00593e1d:
        MOV DWORD PTR [EBX + 01ch], EAX
hardware_00593db8_00593e20:
        MOV EAX, DWORD PTR [ESP + 018h]
hardware_00593db8_00593e24:
        MOV DWORD PTR [EBX + 020h], EAX
hardware_00593db8_00593e27:
        MOV EAX, DWORD PTR [ESP + 01ch]
hardware_00593db8_00593e2b:
        MOV DWORD PTR [EBX + 024h], EAX
hardware_00593db8_00593e2e:
        MOV EAX, DWORD PTR [ESP + 020h]
hardware_00593db8_00593e32:
        MOV DWORD PTR [EBX + 028h], EAX
hardware_00593db8_00593e35:
        MOV EAX, DWORD PTR [EBX + 02ch]
hardware_00593db8_00593e38:
        MOV DWORD PTR [EBX + 030h], EAX
hardware_00593db8_00593e3b:
        JE hardware_00593db8_00593e42
hardware_00593db8_00593e3d:
        OR EAX, 1
hardware_00593db8_00593e40:
        JMP hardware_00593db8_00593e45
hardware_00593db8_00593e42:
        AND EAX, 0fffffffeh
hardware_00593db8_00593e45:
        MOVZX EDX, BYTE PTR [ESP + 035h]
hardware_00593db8_00593e4a:
        TEST EDX, 080h
hardware_00593db8_00593e50:
        JE hardware_00593db8_00593e57
hardware_00593db8_00593e52:
        OR EAX, 2
hardware_00593db8_00593e55:
        JMP hardware_00593db8_00593e5a
hardware_00593db8_00593e57:
        AND EAX, 0fffffffdh
hardware_00593db8_00593e5a:
        MOVZX EDX, BYTE PTR [ESP + 036h]
hardware_00593db8_00593e5f:
        TEST EDX, 080h
hardware_00593db8_00593e65:
        JE hardware_00593db8_00593e6c
hardware_00593db8_00593e67:
        OR EAX, 4
hardware_00593db8_00593e6a:
        JMP hardware_00593db8_00593e6f
hardware_00593db8_00593e6c:
        AND EAX, 0fffffffbh
hardware_00593db8_00593e6f:
        MOVZX EDX, BYTE PTR [ESP + 037h]
hardware_00593db8_00593e74:
        TEST EDX, 080h
hardware_00593db8_00593e7a:
        JE hardware_00593db8_00593e81
hardware_00593db8_00593e7c:
        OR EAX, 8
hardware_00593db8_00593e7f:
        JMP hardware_00593db8_00593e84
hardware_00593db8_00593e81:
        AND EAX, 0fffffff7h
hardware_00593db8_00593e84:
        MOVZX EDX, BYTE PTR [ESP + 038h]
hardware_00593db8_00593e89:
        TEST EDX, 080h
hardware_00593db8_00593e8f:
        JE hardware_00593db8_00593e96
hardware_00593db8_00593e91:
        OR EAX, 010h
hardware_00593db8_00593e94:
        JMP hardware_00593db8_00593e99
hardware_00593db8_00593e96:
        AND EAX, 0ffffffefh
hardware_00593db8_00593e99:
        MOVZX EDX, BYTE PTR [ESP + 039h]
hardware_00593db8_00593e9e:
        TEST EDX, 080h
hardware_00593db8_00593ea4:
        JE hardware_00593db8_00593eab
hardware_00593db8_00593ea6:
        OR EAX, 020h
hardware_00593db8_00593ea9:
        JMP hardware_00593db8_00593eae
hardware_00593db8_00593eab:
        AND EAX, 0ffffffdfh
hardware_00593db8_00593eae:
        MOVZX EDX, BYTE PTR [ESP + 03ah]
hardware_00593db8_00593eb3:
        TEST EDX, 080h
hardware_00593db8_00593eb9:
        JE hardware_00593db8_00593ec0
hardware_00593db8_00593ebb:
        OR EAX, 040h
hardware_00593db8_00593ebe:
        JMP hardware_00593db8_00593ec3
hardware_00593db8_00593ec0:
        AND EAX, 0ffffffbfh
hardware_00593db8_00593ec3:
        MOVZX EDX, BYTE PTR [ESP + 03bh]
hardware_00593db8_00593ec8:
        TEST EDX, 080h
hardware_00593db8_00593ece:
        JE hardware_00593db8_00593ed7
hardware_00593db8_00593ed0:
        OR EAX, 080h
hardware_00593db8_00593ed5:
        JMP hardware_00593db8_00593edc
hardware_00593db8_00593ed7:
        AND EAX, 0ffffff7fh
hardware_00593db8_00593edc:
        MOVZX EDX, BYTE PTR [ESP + 03ch]
hardware_00593db8_00593ee1:
        TEST EDX, 080h
hardware_00593db8_00593ee7:
        JE hardware_00593db8_00593ef0
hardware_00593db8_00593ee9:
        OR EAX, 0100h
hardware_00593db8_00593eee:
        JMP hardware_00593db8_00593ef5
hardware_00593db8_00593ef0:
        AND EAX, 0fffffeffh
hardware_00593db8_00593ef5:
        MOVZX EDX, BYTE PTR [ESP + 03dh]
hardware_00593db8_00593efa:
        TEST EDX, 080h
hardware_00593db8_00593f00:
        JE hardware_00593db8_00593f09
hardware_00593db8_00593f02:
        OR EAX, 0200h
hardware_00593db8_00593f07:
        JMP hardware_00593db8_00593f0e
hardware_00593db8_00593f09:
        AND EAX, 0fffffdffh
hardware_00593db8_00593f0e:
        MOVZX EDX, BYTE PTR [ESP + 03eh]
hardware_00593db8_00593f13:
        TEST EDX, 080h
hardware_00593db8_00593f19:
        JE hardware_00593db8_00593f22
hardware_00593db8_00593f1b:
        OR EAX, 0400h
hardware_00593db8_00593f20:
        JMP hardware_00593db8_00593f27
hardware_00593db8_00593f22:
        AND EAX, 0fffffbffh
hardware_00593db8_00593f27:
        MOVZX EDX, BYTE PTR [ESP + 03fh]
hardware_00593db8_00593f2c:
        TEST EDX, 080h
hardware_00593db8_00593f32:
        JE hardware_00593db8_00593f3b
hardware_00593db8_00593f34:
        OR EAX, 0800h
hardware_00593db8_00593f39:
        JMP hardware_00593db8_00593f40
hardware_00593db8_00593f3b:
        AND EAX, 0fffff7ffh
hardware_00593db8_00593f40:
        MOVZX EDX, BYTE PTR [ESP + 040h]
hardware_00593db8_00593f45:
        TEST EDX, 080h
hardware_00593db8_00593f4b:
        JE hardware_00593db8_00593f54
hardware_00593db8_00593f4d:
        OR EAX, 01000h
hardware_00593db8_00593f52:
        JMP hardware_00593db8_00593f59
hardware_00593db8_00593f54:
        AND EAX, 0ffffefffh
hardware_00593db8_00593f59:
        MOVZX EDX, BYTE PTR [ESP + 041h]
hardware_00593db8_00593f5e:
        TEST EDX, 080h
hardware_00593db8_00593f64:
        JE hardware_00593db8_00593f6d
hardware_00593db8_00593f66:
        OR EAX, 02000h
hardware_00593db8_00593f6b:
        JMP hardware_00593db8_00593f72
hardware_00593db8_00593f6d:
        AND EAX, 0ffffdfffh
hardware_00593db8_00593f72:
        MOVZX EDX, BYTE PTR [ESP + 042h]
hardware_00593db8_00593f77:
        TEST EDX, 080h
hardware_00593db8_00593f7d:
        JE hardware_00593db8_00593f86
hardware_00593db8_00593f7f:
        OR EAX, 04000h
hardware_00593db8_00593f84:
        JMP hardware_00593db8_00593f8b
hardware_00593db8_00593f86:
        AND EAX, 0ffffbfffh
hardware_00593db8_00593f8b:
        MOVZX EDX, BYTE PTR [ESP + 043h]
hardware_00593db8_00593f90:
        TEST EDX, 080h
hardware_00593db8_00593f96:
        JE hardware_00593db8_00593f9f
hardware_00593db8_00593f98:
        OR EAX, 08000h
hardware_00593db8_00593f9d:
        JMP hardware_00593db8_00593fa4
hardware_00593db8_00593f9f:
        AND EAX, 0ffff7fffh
hardware_00593db8_00593fa4:
        MOVZX EDX, BYTE PTR [ESP + 044h]
hardware_00593db8_00593fa9:
        TEST EDX, 080h
hardware_00593db8_00593faf:
        JE hardware_00593db8_00593fb8
hardware_00593db8_00593fb1:
        OR EAX, 010000h
hardware_00593db8_00593fb6:
        JMP hardware_00593db8_00593fbd
hardware_00593db8_00593fb8:
        AND EAX, 0fffeffffh
hardware_00593db8_00593fbd:
        MOVZX EDX, BYTE PTR [ESP + 045h]
hardware_00593db8_00593fc2:
        TEST EDX, 080h
hardware_00593db8_00593fc8:
        JE hardware_00593db8_00593fd1
hardware_00593db8_00593fca:
        OR EAX, 020000h
hardware_00593db8_00593fcf:
        JMP hardware_00593db8_00593fd6
hardware_00593db8_00593fd1:
        AND EAX, 0fffdffffh
hardware_00593db8_00593fd6:
        MOVZX EDX, BYTE PTR [ESP + 046h]
hardware_00593db8_00593fdb:
        TEST EDX, 080h
hardware_00593db8_00593fe1:
        JE hardware_00593db8_00593fea
hardware_00593db8_00593fe3:
        OR EAX, 040000h
hardware_00593db8_00593fe8:
        JMP hardware_00593db8_00593fef
hardware_00593db8_00593fea:
        AND EAX, 0fffbffffh
hardware_00593db8_00593fef:
        MOVZX EDX, BYTE PTR [ESP + 047h]
hardware_00593db8_00593ff4:
        TEST EDX, 080h
hardware_00593db8_00593ffa:
        JE hardware_00593db8_00594003
hardware_00593db8_00593ffc:
        OR EAX, 080000h
hardware_00593db8_00594001:
        JMP hardware_00593db8_00594008
hardware_00593db8_00594003:
        AND EAX, 0fff7ffffh
hardware_00593db8_00594008:
        MOVZX EDX, BYTE PTR [ESP + 048h]
hardware_00593db8_0059400d:
        TEST EDX, 080h
hardware_00593db8_00594013:
        JE hardware_00593db8_0059401c
hardware_00593db8_00594015:
        OR EAX, 0100000h
hardware_00593db8_0059401a:
        JMP hardware_00593db8_00594021
hardware_00593db8_0059401c:
        AND EAX, 0ffefffffh
hardware_00593db8_00594021:
        MOVZX EDX, BYTE PTR [ESP + 049h]
hardware_00593db8_00594026:
        TEST EDX, 080h
hardware_00593db8_0059402c:
        JE hardware_00593db8_00594035
hardware_00593db8_0059402e:
        OR EAX, 0200000h
hardware_00593db8_00594033:
        JMP hardware_00593db8_0059403a
hardware_00593db8_00594035:
        AND EAX, 0ffdfffffh
hardware_00593db8_0059403a:
        MOVZX EDX, BYTE PTR [ESP + 04ah]
hardware_00593db8_0059403f:
        TEST EDX, 080h
hardware_00593db8_00594045:
        JE hardware_00593db8_0059404e
hardware_00593db8_00594047:
        OR EAX, 0400000h
hardware_00593db8_0059404c:
        JMP hardware_00593db8_00594053
hardware_00593db8_0059404e:
        AND EAX, 0ffbfffffh
hardware_00593db8_00594053:
        MOVZX EDX, BYTE PTR [ESP + 04bh]
hardware_00593db8_00594058:
        TEST EDX, 080h
hardware_00593db8_0059405e:
        JE hardware_00593db8_00594067
hardware_00593db8_00594060:
        OR EAX, offset hardwareData00800000
hardware_00593db8_00594065:
        JMP hardware_00593db8_0059406c
hardware_00593db8_00594067:
        AND EAX, 0ff7fffffh
hardware_00593db8_0059406c:
        MOVZX EDX, BYTE PTR [ESP + 04ch]
hardware_00593db8_00594071:
        TEST EDX, 080h
hardware_00593db8_00594077:
        JE hardware_00593db8_00594080
hardware_00593db8_00594079:
        OR EAX, 01000000h
hardware_00593db8_0059407e:
        JMP hardware_00593db8_00594085
hardware_00593db8_00594080:
        AND EAX, 0feffffffh
hardware_00593db8_00594085:
        MOVZX EDX, BYTE PTR [ESP + 04dh]
hardware_00593db8_0059408a:
        TEST EDX, 080h
hardware_00593db8_00594090:
        JE hardware_00593db8_00594099
hardware_00593db8_00594092:
        OR EAX, 02000000h
hardware_00593db8_00594097:
        JMP hardware_00593db8_0059409e
hardware_00593db8_00594099:
        AND EAX, 0fdffffffh
hardware_00593db8_0059409e:
        MOVZX EDX, BYTE PTR [ESP + 04eh]
hardware_00593db8_005940a3:
        TEST EDX, 080h
hardware_00593db8_005940a9:
        JE hardware_00593db8_005940b2
hardware_00593db8_005940ab:
        OR EAX, 04000000h
hardware_00593db8_005940b0:
        JMP hardware_00593db8_005940b7
hardware_00593db8_005940b2:
        AND EAX, 0fbffffffh
hardware_00593db8_005940b7:
        MOVZX EDX, BYTE PTR [ESP + 04fh]
hardware_00593db8_005940bc:
        TEST EDX, 080h
hardware_00593db8_005940c2:
        JE hardware_00593db8_005940cb
hardware_00593db8_005940c4:
        OR EAX, 08000000h
hardware_00593db8_005940c9:
        JMP hardware_00593db8_005940d0
hardware_00593db8_005940cb:
        AND EAX, 0f7ffffffh
hardware_00593db8_005940d0:
        MOVZX EDX, BYTE PTR [ESP + 050h]
hardware_00593db8_005940d5:
        TEST EDX, 080h
hardware_00593db8_005940db:
        JE hardware_00593db8_005940e4
hardware_00593db8_005940dd:
        OR EAX, 010000000h
hardware_00593db8_005940e2:
        JMP hardware_00593db8_005940e9
hardware_00593db8_005940e4:
        AND EAX, 0efffffffh
hardware_00593db8_005940e9:
        MOVZX EDX, BYTE PTR [ESP + 051h]
hardware_00593db8_005940ee:
        TEST EDX, 080h
hardware_00593db8_005940f4:
        JE hardware_00593db8_005940fd
hardware_00593db8_005940f6:
        OR EAX, 020000000h
hardware_00593db8_005940fb:
        JMP hardware_00593db8_00594102
hardware_00593db8_005940fd:
        AND EAX, 0dfffffffh
hardware_00593db8_00594102:
        MOVZX EDX, BYTE PTR [ESP + 052h]
hardware_00593db8_00594107:
        TEST EDX, 080h
hardware_00593db8_0059410d:
        JE hardware_00593db8_00594116
hardware_00593db8_0059410f:
        OR EAX, 040000000h
hardware_00593db8_00594114:
        JMP hardware_00593db8_0059411b
hardware_00593db8_00594116:
        AND EAX, 0bfffffffh
hardware_00593db8_0059411b:
        MOVZX EDX, BYTE PTR [ESP + 053h]
hardware_00593db8_00594120:
        TEST EDX, 080h
hardware_00593db8_00594126:
        JE hardware_00593db8_00594132
hardware_00593db8_00594128:
        OR EAX, 080000000h
hardware_00593db8_0059412d:
        MOV DWORD PTR [EBX + 02ch], EAX
hardware_00593db8_00594130:
        JMP hardware_00593db8_0059413a
hardware_00593db8_00594132:
        AND EAX, 07fffffffh
hardware_00593db8_00594137:
        MOV DWORD PTR [EBX + 02ch], EAX
hardware_00593db8_0059413a:
        MOV EAX, DWORD PTR [EBX + 034h]
hardware_00593db8_0059413d:
        MOV DWORD PTR [EBX + 044h], EAX
hardware_00593db8_00594140:
        MOV EAX, DWORD PTR [ESP + 024h]
hardware_00593db8_00594144:
        MOVZX EDX, AX
hardware_00593db8_00594147:
        CMP EDX, 0ffffh
hardware_00593db8_0059414d:
        JNE hardware_00593db8_00594158
hardware_00593db8_0059414f:
        MOV DWORD PTR [EBX + 034h], 0ffffffffh
hardware_00593db8_00594156:
        JMP hardware_00593db8_0059415b
hardware_00593db8_00594158:
        MOV DWORD PTR [EBX + 034h], EAX
hardware_00593db8_0059415b:
        MOV EAX, DWORD PTR [EBX + 038h]
hardware_00593db8_0059415e:
        MOV DWORD PTR [EBX + 048h], EAX
hardware_00593db8_00594161:
        MOV EAX, DWORD PTR [ESP + 028h]
hardware_00593db8_00594165:
        MOVZX EDX, AX
hardware_00593db8_00594168:
        CMP EDX, 0ffffh
hardware_00593db8_0059416e:
        JNE hardware_00593db8_00594179
hardware_00593db8_00594170:
        MOV DWORD PTR [EBX + 038h], 0ffffffffh
hardware_00593db8_00594177:
        JMP hardware_00593db8_0059417c
hardware_00593db8_00594179:
        MOV DWORD PTR [EBX + 038h], EAX
hardware_00593db8_0059417c:
        MOV EAX, DWORD PTR [EBX + 03ch]
hardware_00593db8_0059417f:
        MOV DWORD PTR [EBX + 04ch], EAX
hardware_00593db8_00594182:
        MOV EAX, DWORD PTR [ESP + 02ch]
hardware_00593db8_00594186:
        MOVZX EDX, AX
hardware_00593db8_00594189:
        CMP EDX, 0ffffh
hardware_00593db8_0059418f:
        JNE hardware_00593db8_0059419a
hardware_00593db8_00594191:
        MOV DWORD PTR [EBX + 03ch], 0ffffffffh
hardware_00593db8_00594198:
        JMP hardware_00593db8_0059419d
hardware_00593db8_0059419a:
        MOV DWORD PTR [EBX + 03ch], EAX
hardware_00593db8_0059419d:
        MOV EAX, DWORD PTR [EBX + 040h]
hardware_00593db8_005941a0:
        MOV DWORD PTR [EBX + 050h], EAX
hardware_00593db8_005941a3:
        MOV EAX, DWORD PTR [ESP + 030h]
hardware_00593db8_005941a7:
        MOVZX EDX, AX
hardware_00593db8_005941aa:
        CMP EDX, 0ffffh
hardware_00593db8_005941b0:
        JNE hardware_00593db8_005941bb
hardware_00593db8_005941b2:
        MOV DWORD PTR [EBX + 040h], 0ffffffffh
hardware_00593db8_005941b9:
        JMP hardware_00593db8_005941be
hardware_00593db8_005941bb:
        MOV DWORD PTR [EBX + 040h], EAX
hardware_00593db8_005941be:
        MOV ECX, DWORD PTR [EBX + 8]
hardware_00593db8_005941c1:
        TEST ECX, ECX
hardware_00593db8_005941c3:
        JE hardware_00593db8_005941ce
hardware_00593db8_005941c5:
        MOV EAX, DWORD PTR [ECX]
hardware_00593db8_005941c7:
        PUSH DWORD PTR [EBX + 068h]
hardware_00593db8_005941ca:
        PUSH EBX
hardware_00593db8_005941cb:
        CALL DWORD PTR [EAX + 8]
hardware_00593db8_005941ce:
        ADD ESP, 0114h
hardware_00593db8_005941d4:
        POP EBX
hardware_00593db8_005941d5:
        RET
hardware_00593db8_005941d6:
        MOV EAX, DWORD PTR [EBX + 4]
hardware_00593db8_005941d9:
        TEST EAX, EAX
hardware_00593db8_005941db:
        JE hardware_00593db8_00594213
hardware_00593db8_005941dd:
        MOV EDX, DWORD PTR [EAX]
hardware_00593db8_005941df:
        PUSH EAX
hardware_00593db8_005941e0:
        CALL DWORD PTR [EDX + 01ch]
hardware_00593db8_005941e3:
        CMP EAX, 1
hardware_00593db8_005941e6:
        JE hardware_00593db8_0059422d
hardware_00593db8_005941e8:
        TEST EAX, EAX
hardware_00593db8_005941ea:
        JL hardware_00593db8_00594232
hardware_00593db8_005941ec:
        MOV EAX, DWORD PTR [EBX + 058h]
hardware_00593db8_005941ef:
        DEC EAX
hardware_00593db8_005941f0:
        TEST EAX, EAX
hardware_00593db8_005941f2:
        JL hardware_00593db8_00594228
hardware_00593db8_005941f4:
        MOV DWORD PTR [ESP], ESI
hardware_00593db8_005941f7:
        MOV ESI, EAX
hardware_00593db8_005941f9:
        MOV EDX, DWORD PTR [EBX + 05ch]
hardware_00593db8_005941fc:
        MOV ECX, DWORD PTR [EDX + ESI*4]
hardware_00593db8_005941ff:
        DEC ESI
hardware_00593db8_00594200:
        TEST ECX, ECX
hardware_00593db8_00594202:
        JE hardware_00593db8_00594209
hardware_00593db8_00594204:
        MOV EDX, DWORD PTR [ECX]
hardware_00593db8_00594206:
        CALL DWORD PTR [EDX + 018h]
hardware_00593db8_00594209:
        TEST ESI, ESI
hardware_00593db8_0059420b:
        JGE hardware_00593db8_005941f9
hardware_00593db8_0059420d:
        MOV ESI, DWORD PTR [ESP]
hardware_00593db8_00594210:
        MOV EAX, DWORD PTR [EBX + 4]
hardware_00593db8_00594213:
        MOV ECX, DWORD PTR [EAX]
hardware_00593db8_00594215:
        LEA EDX, [ESP + 4]
hardware_00593db8_00594219:
        PUSH EDX
hardware_00593db8_0059421a:
        PUSH 0110h
hardware_00593db8_0059421f:
        PUSH EAX
hardware_00593db8_00594220:
        CALL DWORD PTR [ECX + 024h]
hardware_00593db8_00594223:
        JMP hardware_00593db8_00593dea
hardware_00593db8_00594228:
        MOV EAX, DWORD PTR [EBX + 4]
hardware_00593db8_0059422b:
        JMP hardware_00593db8_00594213
hardware_00593db8_0059422d:
        MOV EAX, DWORD PTR [EBX + 4]
hardware_00593db8_00594230:
        JMP hardware_00593db8_00594213
hardware_00593db8_00594232:
        MOV EAX, DWORD PTR [EBX + 4]
hardware_00593db8_00594235:
        JMP hardware_00593db8_00594213
    }
}
__declspec(naked) void hardwareNative00594238() {
    __asm {
hardware_00594238_00594238:
        PUSH EBX
hardware_00594238_00594239:
        MOV EAX, ECX
hardware_00594238_0059423b:
        MOV ECX, DWORD PTR [EAX + 058h]
hardware_00594238_0059423e:
        DEC ECX
hardware_00594238_0059423f:
        TEST ECX, ECX
hardware_00594238_00594241:
        JL hardware_00594238_00594257
hardware_00594238_00594243:
        MOV EDX, DWORD PTR [EAX + 05ch]
hardware_00594238_00594246:
        LEA EAX, [ECX + ECX]
hardware_00594238_00594249:
        MOV EBX, DWORD PTR [EDX + ECX*4]
hardware_00594238_0059424c:
        CMP EBX, DWORD PTR [ESP + 8]
hardware_00594238_00594250:
        JE hardware_00594238_0059425b
hardware_00594238_00594252:
        DEC ECX
hardware_00594238_00594253:
        TEST ECX, ECX
hardware_00594238_00594255:
        JGE hardware_00594238_00594246
hardware_00594238_00594257:
        POP EBX
hardware_00594238_00594258:
        RET 4
hardware_00594238_0059425b:
        MOV DWORD PTR [EDX + EAX*2], 0
hardware_00594238_00594262:
        POP EBX
hardware_00594238_00594263:
        RET 4
    }
}
__declspec(naked) void hardwareNative00594268() {
    __asm {
hardware_00594268_00594268:
        PUSH ESI
hardware_00594268_00594269:
        PUSH EBP
hardware_00594268_0059426a:
        MOV ESI, ECX
hardware_00594268_0059426c:
        MOV EBP, DWORD PTR [ESP + 0ch]
hardware_00594268_00594270:
        MOV ECX, DWORD PTR [ESI + 8]
hardware_00594268_00594273:
        CMP EBP, ECX
hardware_00594268_00594275:
        JE hardware_00594268_00594290
hardware_00594268_00594277:
        TEST ECX, ECX
hardware_00594268_00594279:
        JE hardware_00594268_00594281
hardware_00594268_0059427b:
        MOV EAX, DWORD PTR [ECX]
hardware_00594268_0059427d:
        PUSH ESI
hardware_00594268_0059427e:
        CALL DWORD PTR [EAX + 4]
hardware_00594268_00594281:
        MOV DWORD PTR [ESI + 8], EBP
hardware_00594268_00594284:
        TEST EBP, EBP
hardware_00594268_00594286:
        JE hardware_00594268_00594290
hardware_00594268_00594288:
        MOV EAX, DWORD PTR [EBP]
hardware_00594268_0059428b:
        MOV ECX, EBP
hardware_00594268_0059428d:
        PUSH ESI
hardware_00594268_0059428e:
        CALL DWORD PTR [EAX]
hardware_00594268_00594290:
        POP EBP
hardware_00594268_00594291:
        POP ESI
hardware_00594268_00594292:
        RET 4
    }
}
__declspec(naked) void hardwareNative00594298() {
    __asm {
hardware_00594298_00594298:
        MOV EAX, DWORD PTR [ECX + 074h]
hardware_00594298_0059429b:
        RET
    }
}
__declspec(naked) void hardwareNative0059429c() {
    __asm {
hardware_0059429c_0059429c:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_0059429c_005942a0:
        TEST EAX, EAX
hardware_0059429c_005942a2:
        JL hardware_0059429c_005942c3
hardware_0059429c_005942a4:
        CMP EAX, DWORD PTR [ECX + 074h]
hardware_0059429c_005942a7:
        JGE hardware_0059429c_005942c3
hardware_0059429c_005942a9:
        LEA EAX, [EAX + EAX]
hardware_0059429c_005942ac:
        MOV EDX, DWORD PTR [ECX + 078h]
hardware_0059429c_005942af:
        MOV ECX, DWORD PTR [EDX + EAX*8 + 8]
hardware_0059429c_005942b3:
        TEST ECX, ECX
hardware_0059429c_005942b5:
        JE hardware_0059429c_005942c8
hardware_0059429c_005942b7:
        CMP DWORD PTR [EDX + EAX*8 + 4], 0
hardware_0059429c_005942bc:
        JLE hardware_0059429c_005942c8
hardware_0059429c_005942be:
        MOV EAX, ECX
hardware_0059429c_005942c0:
        RET 4
hardware_0059429c_005942c3:
        XOR EAX, EAX
hardware_0059429c_005942c5:
        RET 4
hardware_0059429c_005942c8:
        MOV ECX, offset hardwareEmptyText
hardware_0059429c_005942cd:
        JMP hardware_0059429c_005942be
    }
}
__declspec(naked) void hardwareNative005942d0() {
    __asm {
hardware_005942d0_005942d0:
        MOV EAX, DWORD PTR [ECX + 084h]
hardware_005942d0_005942d6:
        RET
    }
}
__declspec(naked) void hardwareNative005942d8() {
    __asm {
hardware_005942d8_005942d8:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_005942d8_005942dc:
        TEST EAX, EAX
hardware_005942d8_005942de:
        JL hardware_005942d8_0059430a
hardware_005942d8_005942e0:
        CMP EAX, DWORD PTR [ECX + 084h]
hardware_005942d8_005942e6:
        JGE hardware_005942d8_0059430a
hardware_005942d8_005942e8:
        LEA EAX, [EAX + EAX]
hardware_005942d8_005942eb:
        ADD EAX, EAX
hardware_005942d8_005942ed:
        LEA EAX, [EAX + EAX*8]
hardware_005942d8_005942f0:
        MOV EDX, DWORD PTR [ECX + 088h]
hardware_005942d8_005942f6:
        MOV ECX, DWORD PTR [EAX + EDX + 01ch]
hardware_005942d8_005942fa:
        TEST ECX, ECX
hardware_005942d8_005942fc:
        JE hardware_005942d8_0059430f
hardware_005942d8_005942fe:
        CMP DWORD PTR [EAX + EDX + 018h], 0
hardware_005942d8_00594303:
        JLE hardware_005942d8_0059430f
hardware_005942d8_00594305:
        MOV EAX, ECX
hardware_005942d8_00594307:
        RET 4
hardware_005942d8_0059430a:
        XOR EAX, EAX
hardware_005942d8_0059430c:
        RET 4
hardware_005942d8_0059430f:
        MOV ECX, offset hardwareEmptyText
hardware_005942d8_00594314:
        JMP hardware_005942d8_00594305
    }
}
__declspec(naked) void hardwareNative00594318() {
    __asm {
hardware_00594318_00594318:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_00594318_0059431c:
        TEST EAX, EAX
hardware_00594318_0059431e:
        JL hardware_00594318_00594345
hardware_00594318_00594320:
        CMP EAX, DWORD PTR [ECX + 094h]
hardware_00594318_00594326:
        JGE hardware_00594318_00594345
hardware_00594318_00594328:
        LEA EAX, [EAX + EAX]
hardware_00594318_0059432b:
        MOV EDX, DWORD PTR [ECX + 098h]
hardware_00594318_00594331:
        MOV ECX, DWORD PTR [EDX + EAX*8 + 8]
hardware_00594318_00594335:
        TEST ECX, ECX
hardware_00594318_00594337:
        JE hardware_00594318_0059434a
hardware_00594318_00594339:
        CMP DWORD PTR [EDX + EAX*8 + 4], 0
hardware_00594318_0059433e:
        JLE hardware_00594318_0059434a
hardware_00594318_00594340:
        MOV EAX, ECX
hardware_00594318_00594342:
        RET 4
hardware_00594318_00594345:
        XOR EAX, EAX
hardware_00594318_00594347:
        RET 4
hardware_00594318_0059434a:
        MOV ECX, offset hardwareEmptyText
hardware_00594318_0059434f:
        JMP hardware_00594318_00594340
    }
}
__declspec(naked) void hardwareNative00594354() {
    __asm {
hardware_00594354_00594354:
        PUSH EDI
hardware_00594354_00594355:
        PUSH ESI
hardware_00594354_00594356:
        PUSH EBP
hardware_00594354_00594357:
        PUSH EBX
hardware_00594354_00594358:
        PUSH ESI
hardware_00594354_00594359:
        MOV EDX, DWORD PTR [ESP + 018h]
hardware_00594354_0059435d:
        XOR EAX, EAX
hardware_00594354_0059435f:
        MOV ESI, DWORD PTR [ECX + 074h]
hardware_00594354_00594362:
        MOV DWORD PTR [ESP], ESI
hardware_00594354_00594365:
        TEST ESI, ESI
hardware_00594354_00594367:
        JLE hardware_00594354_005943c0
hardware_00594354_00594369:
        MOV ESI, DWORD PTR [ECX + 078h]
hardware_00594354_0059436c:
        LEA ECX, [EAX + EAX]
hardware_00594354_0059436f:
        ADD ECX, ECX
hardware_00594354_00594371:
        ADD ECX, ECX
hardware_00594354_00594373:
        ADD ECX, ECX
hardware_00594354_00594375:
        MOV EBX, EAX
hardware_00594354_00594377:
        MOV EBP, ESI
hardware_00594354_00594379:
        MOV EDI, DWORD PTR [ECX + EBP + 8]
hardware_00594354_0059437d:
        TEST EDI, EDI
hardware_00594354_0059437f:
        JE hardware_00594354_005943cd
hardware_00594354_00594381:
        CMP DWORD PTR [ECX + EBP + 4], 0
hardware_00594354_00594386:
        JLE hardware_00594354_005943cd
hardware_00594354_00594388:
        MOV ESI, DWORD PTR [ESP + 018h]
hardware_00594354_0059438c:
        MOV DL, BYTE PTR [EDI]
hardware_00594354_0059438e:
        CMP DL, BYTE PTR [ESI]
hardware_00594354_00594390:
        JNE hardware_00594354_005943ac
hardware_00594354_00594392:
        OR DL, DL
hardware_00594354_00594394:
        JE hardware_00594354_005943a8
hardware_00594354_00594396:
        MOV DL, BYTE PTR [EDI + 1]
hardware_00594354_00594399:
        CMP DL, BYTE PTR [ESI + 1]
hardware_00594354_0059439c:
        JNE hardware_00594354_005943ac
hardware_00594354_0059439e:
        ADD EDI, 2
hardware_00594354_005943a1:
        ADD ESI, 2
hardware_00594354_005943a4:
        OR DL, DL
hardware_00594354_005943a6:
        JNE hardware_00594354_0059438c
hardware_00594354_005943a8:
        XOR EAX, EAX
hardware_00594354_005943aa:
        JMP hardware_00594354_005943b1
hardware_00594354_005943ac:
        SBB EAX, EAX
hardware_00594354_005943ae:
        OR EAX, 1
hardware_00594354_005943b1:
        TEST EAX, EAX
hardware_00594354_005943b3:
        JE hardware_00594354_005943d4
hardware_00594354_005943b5:
        ADD ECX, 010h
hardware_00594354_005943b8:
        INC EBX
hardware_00594354_005943b9:
        MOV EDX, DWORD PTR [ESP]
hardware_00594354_005943bc:
        CMP EBX, EDX
hardware_00594354_005943be:
        JL hardware_00594354_00594379
hardware_00594354_005943c0:
        MOV EAX, 0ffffffffh
hardware_00594354_005943c5:
        POP ECX
hardware_00594354_005943c6:
        POP EBX
hardware_00594354_005943c7:
        POP EBP
hardware_00594354_005943c8:
        POP ESI
hardware_00594354_005943c9:
        POP EDI
hardware_00594354_005943ca:
        RET 4
hardware_00594354_005943cd:
        MOV EDI, offset hardwareEmptyText
hardware_00594354_005943d2:
        JMP hardware_00594354_00594388
hardware_00594354_005943d4:
        MOV EAX, EBX
hardware_00594354_005943d6:
        POP ECX
hardware_00594354_005943d7:
        POP EBX
hardware_00594354_005943d8:
        POP EBP
hardware_00594354_005943d9:
        POP ESI
hardware_00594354_005943da:
        POP EDI
hardware_00594354_005943db:
        RET 4
    }
}
__declspec(naked) void hardwareNative005943e0() {
    __asm {
hardware_005943e0_005943e0:
        PUSH EDI
hardware_005943e0_005943e1:
        PUSH ESI
hardware_005943e0_005943e2:
        PUSH EBP
hardware_005943e0_005943e3:
        PUSH EBX
hardware_005943e0_005943e4:
        PUSH ESI
hardware_005943e0_005943e5:
        MOV ESI, DWORD PTR [ESP + 018h]
hardware_005943e0_005943e9:
        XOR EDX, EDX
hardware_005943e0_005943eb:
        MOV EAX, DWORD PTR [ECX + 084h]
hardware_005943e0_005943f1:
        MOV DWORD PTR [ESP], EAX
hardware_005943e0_005943f4:
        TEST EAX, EAX
hardware_005943e0_005943f6:
        JLE hardware_005943e0_00594451
hardware_005943e0_005943f8:
        MOV EAX, DWORD PTR [ECX + 088h]
hardware_005943e0_005943fe:
        LEA ECX, [EDX + EDX]
hardware_005943e0_00594401:
        ADD ECX, ECX
hardware_005943e0_00594403:
        LEA ECX, [ECX + ECX*8]
hardware_005943e0_00594406:
        MOV EBP, EAX
hardware_005943e0_00594408:
        MOV EBX, EDX
hardware_005943e0_0059440a:
        MOV EDI, DWORD PTR [ECX + EBP + 01ch]
hardware_005943e0_0059440e:
        TEST EDI, EDI
hardware_005943e0_00594410:
        JE hardware_005943e0_0059445e
hardware_005943e0_00594412:
        CMP DWORD PTR [ECX + EBP + 018h], 0
hardware_005943e0_00594417:
        JLE hardware_005943e0_0059445e
hardware_005943e0_00594419:
        MOV ESI, DWORD PTR [ESP + 018h]
hardware_005943e0_0059441d:
        MOV DL, BYTE PTR [EDI]
hardware_005943e0_0059441f:
        CMP DL, BYTE PTR [ESI]
hardware_005943e0_00594421:
        JNE hardware_005943e0_0059443d
hardware_005943e0_00594423:
        OR DL, DL
hardware_005943e0_00594425:
        JE hardware_005943e0_00594439
hardware_005943e0_00594427:
        MOV DL, BYTE PTR [EDI + 1]
hardware_005943e0_0059442a:
        CMP DL, BYTE PTR [ESI + 1]
hardware_005943e0_0059442d:
        JNE hardware_005943e0_0059443d
hardware_005943e0_0059442f:
        ADD EDI, 2
hardware_005943e0_00594432:
        ADD ESI, 2
hardware_005943e0_00594435:
        OR DL, DL
hardware_005943e0_00594437:
        JNE hardware_005943e0_0059441d
hardware_005943e0_00594439:
        XOR EAX, EAX
hardware_005943e0_0059443b:
        JMP hardware_005943e0_00594442
hardware_005943e0_0059443d:
        SBB EAX, EAX
hardware_005943e0_0059443f:
        OR EAX, 1
hardware_005943e0_00594442:
        TEST EAX, EAX
hardware_005943e0_00594444:
        JE hardware_005943e0_00594465
hardware_005943e0_00594446:
        ADD ECX, 024h
hardware_005943e0_00594449:
        INC EBX
hardware_005943e0_0059444a:
        MOV ESI, DWORD PTR [ESP]
hardware_005943e0_0059444d:
        CMP EBX, ESI
hardware_005943e0_0059444f:
        JL hardware_005943e0_0059440a
hardware_005943e0_00594451:
        MOV EAX, 0ffffffffh
hardware_005943e0_00594456:
        POP ECX
hardware_005943e0_00594457:
        POP EBX
hardware_005943e0_00594458:
        POP EBP
hardware_005943e0_00594459:
        POP ESI
hardware_005943e0_0059445a:
        POP EDI
hardware_005943e0_0059445b:
        RET 4
hardware_005943e0_0059445e:
        MOV EDI, offset hardwareEmptyText
hardware_005943e0_00594463:
        JMP hardware_005943e0_00594419
hardware_005943e0_00594465:
        MOV EDX, EBX
hardware_005943e0_00594467:
        MOV EAX, EDX
hardware_005943e0_00594469:
        POP ECX
hardware_005943e0_0059446a:
        POP EBX
hardware_005943e0_0059446b:
        POP EBP
hardware_005943e0_0059446c:
        POP ESI
hardware_005943e0_0059446d:
        POP EDI
hardware_005943e0_0059446e:
        RET 4
    }
}
__declspec(naked) void hardwareNative00594474() {
    __asm {
hardware_00594474_00594474:
        PUSH EDI
hardware_00594474_00594475:
        PUSH ESI
hardware_00594474_00594476:
        PUSH EBP
hardware_00594474_00594477:
        PUSH EBX
hardware_00594474_00594478:
        PUSH ESI
hardware_00594474_00594479:
        MOV EDX, DWORD PTR [ESP + 018h]
hardware_00594474_0059447d:
        XOR EAX, EAX
hardware_00594474_0059447f:
        MOV ESI, DWORD PTR [ECX + 094h]
hardware_00594474_00594485:
        MOV DWORD PTR [ESP], ESI
hardware_00594474_00594488:
        TEST ESI, ESI
hardware_00594474_0059448a:
        JLE hardware_00594474_005944e6
hardware_00594474_0059448c:
        MOV ESI, DWORD PTR [ECX + 098h]
hardware_00594474_00594492:
        LEA ECX, [EAX + EAX]
hardware_00594474_00594495:
        ADD ECX, ECX
hardware_00594474_00594497:
        ADD ECX, ECX
hardware_00594474_00594499:
        ADD ECX, ECX
hardware_00594474_0059449b:
        MOV EBX, EAX
hardware_00594474_0059449d:
        MOV EBP, ESI
hardware_00594474_0059449f:
        MOV EDI, DWORD PTR [ECX + EBP + 8]
hardware_00594474_005944a3:
        TEST EDI, EDI
hardware_00594474_005944a5:
        JE hardware_00594474_005944f3
hardware_00594474_005944a7:
        CMP DWORD PTR [ECX + EBP + 4], 0
hardware_00594474_005944ac:
        JLE hardware_00594474_005944f3
hardware_00594474_005944ae:
        MOV ESI, DWORD PTR [ESP + 018h]
hardware_00594474_005944b2:
        MOV DL, BYTE PTR [EDI]
hardware_00594474_005944b4:
        CMP DL, BYTE PTR [ESI]
hardware_00594474_005944b6:
        JNE hardware_00594474_005944d2
hardware_00594474_005944b8:
        OR DL, DL
hardware_00594474_005944ba:
        JE hardware_00594474_005944ce
hardware_00594474_005944bc:
        MOV DL, BYTE PTR [EDI + 1]
hardware_00594474_005944bf:
        CMP DL, BYTE PTR [ESI + 1]
hardware_00594474_005944c2:
        JNE hardware_00594474_005944d2
hardware_00594474_005944c4:
        ADD EDI, 2
hardware_00594474_005944c7:
        ADD ESI, 2
hardware_00594474_005944ca:
        OR DL, DL
hardware_00594474_005944cc:
        JNE hardware_00594474_005944b2
hardware_00594474_005944ce:
        XOR EAX, EAX
hardware_00594474_005944d0:
        JMP hardware_00594474_005944d7
hardware_00594474_005944d2:
        SBB EAX, EAX
hardware_00594474_005944d4:
        OR EAX, 1
hardware_00594474_005944d7:
        TEST EAX, EAX
hardware_00594474_005944d9:
        JE hardware_00594474_005944fa
hardware_00594474_005944db:
        ADD ECX, 010h
hardware_00594474_005944de:
        INC EBX
hardware_00594474_005944df:
        MOV EDX, DWORD PTR [ESP]
hardware_00594474_005944e2:
        CMP EBX, EDX
hardware_00594474_005944e4:
        JL hardware_00594474_0059449f
hardware_00594474_005944e6:
        MOV EAX, 0ffffffffh
hardware_00594474_005944eb:
        POP ECX
hardware_00594474_005944ec:
        POP EBX
hardware_00594474_005944ed:
        POP EBP
hardware_00594474_005944ee:
        POP ESI
hardware_00594474_005944ef:
        POP EDI
hardware_00594474_005944f0:
        RET 4
hardware_00594474_005944f3:
        MOV EDI, offset hardwareEmptyText
hardware_00594474_005944f8:
        JMP hardware_00594474_005944ae
hardware_00594474_005944fa:
        MOV EAX, EBX
hardware_00594474_005944fc:
        POP ECX
hardware_00594474_005944fd:
        POP EBX
hardware_00594474_005944fe:
        POP EBP
hardware_00594474_005944ff:
        POP ESI
hardware_00594474_00594500:
        POP EDI
hardware_00594474_00594501:
        RET 4
    }
}
__declspec(naked) void hardwareNative00594504() {
    __asm {
hardware_00594504_00594504:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_00594504_00594508:
        TEST EAX, EAX
hardware_00594504_0059450a:
        JL hardware_00594504_00594550
hardware_00594504_0059450c:
        CMP EAX, DWORD PTR [ECX + 084h]
hardware_00594504_00594512:
        JGE hardware_00594504_00594550
hardware_00594504_00594514:
        FLD DWORD PTR [ESP + 0ch]
hardware_00594504_00594518:
        LEA EDX, [EAX + EAX]
hardware_00594504_0059451b:
        ADD EDX, EDX
hardware_00594504_0059451d:
        FLD DWORD PTR [ESP + 8]
hardware_00594504_00594521:
        FSUBP ST(1), ST(0)
hardware_00594504_00594523:
        LEA EAX, [EDX + EDX*8]
hardware_00594504_00594526:
        FDIV DWORD PTR [hardwareData00900864]
hardware_00594504_0059452c:
        MOV EDX, DWORD PTR [ECX + 088h]
hardware_00594504_00594532:
        FSTP DWORD PTR [EAX + EDX + 0ch]
hardware_00594504_00594536:
        MOV ECX, DWORD PTR [ECX + 088h]
hardware_00594504_0059453c:
        FLD DWORD PTR [EAX + ECX + 0ch]
hardware_00594504_00594540:
        FMUL DWORD PTR [hardwareData00900868]
hardware_00594504_00594546:
        FLD DWORD PTR [ESP + 8]
hardware_00594504_0059454a:
        FADDP ST(1), ST(0)
hardware_00594504_0059454c:
        FSTP DWORD PTR [EAX + ECX + 8]
hardware_00594504_00594550:
        RET 0ch
    }
}
__declspec(naked) void hardwareNative00594554() {
    __asm {
hardware_00594554_00594554:
        MOV EAX, ECX
hardware_00594554_00594556:
        MOV ECX, DWORD PTR [ESP + 4]
hardware_00594554_0059455a:
        TEST ECX, ECX
hardware_00594554_0059455c:
        JL hardware_00594554_00594573
hardware_00594554_0059455e:
        MOV EDX, 1
hardware_00594554_00594563:
        SHL EDX, CL
hardware_00594554_00594565:
        TEST DWORD PTR [EAX + 02ch], EDX
hardware_00594554_00594568:
        MOV EAX, 0
hardware_00594554_0059456d:
        SETNE AL
hardware_00594554_00594570:
        RET 4
hardware_00594554_00594573:
        XOR EAX, EAX
hardware_00594554_00594575:
        RET 4
    }
}
__declspec(naked) void hardwareNative00594578() {
    __asm {
hardware_00594578_00594578:
        MOV EDX, DWORD PTR [ESP + 4]
hardware_00594578_0059457c:
        TEST EDX, EDX
hardware_00594578_0059457e:
        JL hardware_00594578_005945a7
hardware_00594578_00594580:
        CMP EDX, DWORD PTR [ECX + 084h]
hardware_00594578_00594586:
        JGE hardware_00594578_005945a7
hardware_00594578_00594588:
        MOV EAX, DWORD PTR [ECX + 088h]
hardware_00594578_0059458e:
        LEA EDX, [EDX + EDX]
hardware_00594578_00594591:
        ADD EDX, EDX
hardware_00594578_00594593:
        LEA EDX, [EDX + EDX*8]
hardware_00594578_00594596:
        MOV ECX, DWORD PTR [EDX + EAX + 010h]
hardware_00594578_0059459a:
        FILD DWORD PTR [ECX]
hardware_00594578_0059459c:
        FMUL DWORD PTR [EDX + EAX + 0ch]
hardware_00594578_005945a0:
        FADD DWORD PTR [EDX + EAX + 8]
hardware_00594578_005945a4:
        RET 4
hardware_00594578_005945a7:
        FLD DWORD PTR [hardwareData0090086c]
hardware_00594578_005945ad:
        RET 4
    }
}
__declspec(naked) void hardwareNative005945b0() {
    __asm {
hardware_005945b0_005945b0:
        MOV EAX, DWORD PTR [ESP + 4]
hardware_005945b0_005945b4:
        TEST EAX, EAX
hardware_005945b0_005945b6:
        JL hardware_005945b0_005945c7
hardware_005945b0_005945b8:
        CMP EAX, DWORD PTR [ECX + 094h]
hardware_005945b0_005945be:
        JGE hardware_005945b0_005945c7
hardware_005945b0_005945c0:
        MOV EAX, DWORD PTR [ECX + EAX*4 + 034h]
hardware_005945b0_005945c4:
        RET 4
hardware_005945b0_005945c7:
        MOV EAX, 0ffffffffh
hardware_005945b0_005945cc:
        RET 4
    }
}
__declspec(naked) void hardwareNative005945d0() {
    __asm {
hardware_005945d0_005945d0:
        PUSH EDI
hardware_005945d0_005945d1:
        PUSH ESI
hardware_005945d0_005945d2:
        PUSH EBP
hardware_005945d0_005945d3:
        PUSH EBX
hardware_005945d0_005945d4:
        SUB ESP, 040h
hardware_005945d0_005945d7:
        MOV EDI, ECX
hardware_005945d0_005945d9:
        MOV EBX, DWORD PTR [ESP + 058h]
hardware_005945d0_005945dd:
        MOV ECX, DWORD PTR [EBX + 4]
hardware_005945d0_005945e0:
        TEST ECX, ECX
hardware_005945d0_005945e2:
        JLE hardware_005945d0_00594768
hardware_005945d0_005945e8:
        CMP ECX, 3
hardware_005945d0_005945eb:
        JG hardware_005945d0_00594768
hardware_005945d0_005945f1:
        MOV EAX, DWORD PTR [EBX]
hardware_005945d0_005945f3:
        CMP EAX, 3
hardware_005945d0_005945f6:
        JE hardware_005945d0_005946ac
hardware_005945d0_005945fc:
        CMP EAX, 1
hardware_005945d0_005945ff:
        JNE hardware_005945d0_00594648
hardware_005945d0_00594601:
        MOV DWORD PTR [ESP], 020h
hardware_005945d0_00594608:
        FLD DWORD PTR [EBX + 014h]
hardware_005945d0_0059460b:
        FMUL DWORD PTR [hardwareData00900870]
hardware_005945d0_00594611:
        FDIV DWORD PTR [hardwareData00900874]
hardware_005945d0_00594617:
        FMUL DWORD PTR [hardwareData00900878]
hardware_005945d0_0059461d:
        FNSTCW WORD PTR [ESP + 030h]
hardware_005945d0_00594621:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_005945d0_00594626:
        OR EAX, 0c00h
hardware_005945d0_0059462b:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_005945d0_0059462f:
        FLDCW WORD PTR [ESP + 038h]
hardware_005945d0_00594633:
        FISTP DWORD PTR [ESP + 014h]
hardware_005945d0_00594637:
        FLDCW WORD PTR [ESP + 030h]
hardware_005945d0_0059463b:
        MOV DWORD PTR [ESP + 018h], 0
hardware_005945d0_00594643:
        JMP hardware_005945d0_005946ea
hardware_005945d0_00594648:
        CMP EAX, 2
hardware_005945d0_0059464b:
        JNE hardware_005945d0_005946a5
hardware_005945d0_0059464d:
        MOV DWORD PTR [ESP], 040h
hardware_005945d0_00594654:
        XOR EDX, EDX
hardware_005945d0_00594656:
        TEST ECX, ECX
hardware_005945d0_00594658:
        JLE hardware_005945d0_005946ea
hardware_005945d0_0059465e:
        FLD DWORD PTR [hardwareData00900870]
hardware_005945d0_00594664:
        FLD DWORD PTR [hardwareData00900874]
hardware_005945d0_0059466a:
        FLD DWORD PTR [hardwareData00900878]
hardware_005945d0_00594670:
        FLD DWORD PTR [EBX + EDX*4 + 014h]
hardware_005945d0_00594674:
        FMUL st(0), ST(3)
hardware_005945d0_00594676:
        FDIV st(0), ST(2)
hardware_005945d0_00594678:
        FMUL st(0), ST(1)
hardware_005945d0_0059467a:
        FNSTCW WORD PTR [ESP + 030h]
hardware_005945d0_0059467e:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_005945d0_00594683:
        OR EAX, 0c00h
hardware_005945d0_00594688:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_005945d0_0059468c:
        FLDCW WORD PTR [ESP + 038h]
hardware_005945d0_00594690:
        FISTP DWORD PTR [ESP + EDX*4 + 014h]
hardware_005945d0_00594694:
        FLDCW WORD PTR [ESP + 030h]
hardware_005945d0_00594698:
        INC EDX
hardware_005945d0_00594699:
        CMP EDX, ECX
hardware_005945d0_0059469b:
        JL hardware_005945d0_00594670
hardware_005945d0_0059469d:
        FSTP ST(0)
hardware_005945d0_0059469f:
        FSTP ST(0)
hardware_005945d0_005946a1:
        FSTP ST(0)
hardware_005945d0_005946a3:
        JMP hardware_005945d0_005946ea
hardware_005945d0_005946a5:
        XOR EAX, EAX
hardware_005945d0_005946a7:
        JMP hardware_005945d0_0059476a
hardware_005945d0_005946ac:
        MOV DWORD PTR [ESP], 010h
hardware_005945d0_005946b3:
        XOR EDX, EDX
hardware_005945d0_005946b5:
        TEST ECX, ECX
hardware_005945d0_005946b7:
        JLE hardware_005945d0_005946ea
hardware_005945d0_005946b9:
        FLD DWORD PTR [hardwareData0090087c]
hardware_005945d0_005946bf:
        FLD DWORD PTR [EBX + EDX*4 + 014h]
hardware_005945d0_005946c3:
        FMUL st(0), ST(1)
hardware_005945d0_005946c5:
        FNSTCW WORD PTR [ESP + 030h]
hardware_005945d0_005946c9:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_005945d0_005946ce:
        OR EAX, 0c00h
hardware_005945d0_005946d3:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_005945d0_005946d7:
        FLDCW WORD PTR [ESP + 038h]
hardware_005945d0_005946db:
        FISTP DWORD PTR [ESP + EDX*4 + 014h]
hardware_005945d0_005946df:
        FLDCW WORD PTR [ESP + 030h]
hardware_005945d0_005946e3:
        INC EDX
hardware_005945d0_005946e4:
        CMP EDX, ECX
hardware_005945d0_005946e6:
        JL hardware_005945d0_005946bf
hardware_005945d0_005946e8:
        FSTP ST(0)
hardware_005945d0_005946ea:
        MOV DWORD PTR [ESP + 4], ECX
hardware_005945d0_005946ee:
        XOR EDX, EDX
hardware_005945d0_005946f0:
        TEST ECX, ECX
hardware_005945d0_005946f2:
        JLE hardware_005945d0_00594721
hardware_005945d0_005946f4:
        MOV EAX, DWORD PTR [EDI + 084h]
hardware_005945d0_005946fa:
        MOV EBP, DWORD PTR [EBX + EDX*4 + 8]
hardware_005945d0_005946fe:
        CMP EBP, EAX
hardware_005945d0_00594700:
        JGE hardware_005945d0_0059487c
hardware_005945d0_00594706:
        ADD EBP, EBP
hardware_005945d0_00594708:
        ADD EBP, EBP
hardware_005945d0_0059470a:
        LEA EBP, [EBP + EBP*8]
hardware_005945d0_0059470e:
        MOV ESI, DWORD PTR [EDI + 088h]
hardware_005945d0_00594714:
        MOV EBP, DWORD PTR [EBP + ESI + 4]
hardware_005945d0_00594718:
        MOV DWORD PTR [ESP + EDX*4 + 8], EBP
hardware_005945d0_0059471c:
        INC EDX
hardware_005945d0_0059471d:
        CMP EDX, ECX
hardware_005945d0_0059471f:
        JL hardware_005945d0_005946fa
hardware_005945d0_00594721:
        FLD DWORD PTR [EBX + 020h]
hardware_005945d0_00594724:
        FCOM DWORD PTR [hardwareData00900880]
hardware_005945d0_0059472a:
        FNSTSW AX
hardware_005945d0_0059472c:
        SAHF
hardware_005945d0_0059472d:
        JBE hardware_005945d0_00594757
hardware_005945d0_0059472f:
        FLD DWORD PTR [hardwareData00900884]
hardware_005945d0_00594735:
        FMULP ST(1), ST(0)
hardware_005945d0_00594737:
        FNSTCW WORD PTR [ESP + 030h]
hardware_005945d0_0059473b:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_005945d0_00594740:
        OR EAX, 0c00h
hardware_005945d0_00594745:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_005945d0_00594749:
        FLDCW WORD PTR [ESP + 038h]
hardware_005945d0_0059474d:
        FISTP DWORD PTR [ESP + 020h]
hardware_005945d0_00594751:
        FLDCW WORD PTR [ESP + 030h]
hardware_005945d0_00594755:
        JMP hardware_005945d0_00594761
hardware_005945d0_00594757:
        FSTP ST(0)
hardware_005945d0_00594759:
        MOV DWORD PTR [ESP + 020h], 0ffffffffh
hardware_005945d0_00594761:
        MOV EAX, 1
hardware_005945d0_00594766:
        JMP hardware_005945d0_0059476a
hardware_005945d0_00594768:
        XOR EAX, EAX
hardware_005945d0_0059476a:
        TEST EAX, EAX
hardware_005945d0_0059476c:
        JNE hardware_005945d0_0059477a
hardware_005945d0_0059476e:
        XOR EAX, EAX
hardware_005945d0_00594770:
        ADD ESP, 040h
hardware_005945d0_00594773:
        POP EBX
hardware_005945d0_00594774:
        POP EBP
hardware_005945d0_00594775:
        POP ESI
hardware_005945d0_00594776:
        POP EDI
hardware_005945d0_00594777:
        RET 8
hardware_005945d0_0059477a:
        MOV ECX, DWORD PTR [scoreAllocator]
hardware_005945d0_00594780:
        MOV EAX, DWORD PTR [ECX]
hardware_005945d0_00594782:
        PUSH 030h
hardware_005945d0_00594784:
        CALL DWORD PTR [EAX + 010h]
hardware_005945d0_00594787:
        MOV ESI, EAX
hardware_005945d0_00594789:
        TEST ESI, ESI
hardware_005945d0_0059478b:
        JE hardware_005945d0_00594797
hardware_005945d0_0059478d:
        PUSH EDI
hardware_005945d0_0059478e:
        MOV ECX, ESI
hardware_005945d0_00594790:
        CALL hardwareNative00595e24
hardware_005945d0_00594795:
        JMP hardware_005945d0_00594799
hardware_005945d0_00594797:
        XOR ESI, ESI
hardware_005945d0_00594799:
        LEA EDX, [ESP]
hardware_005945d0_0059479c:
        MOV ECX, ESI
hardware_005945d0_0059479e:
        PUSH EDX
hardware_005945d0_0059479f:
        PUSH DWORD PTR [ESP + 058h]
hardware_005945d0_005947a3:
        CALL hardwareNative00595e7c
hardware_005945d0_005947a8:
        MOVZX EAX, AL
hardware_005945d0_005947ab:
        TEST EAX, EAX
hardware_005945d0_005947ad:
        JNE hardware_005945d0_005947c2
hardware_005945d0_005947af:
        MOV ECX, ESI
hardware_005945d0_005947b1:
        CALL hardwareFreeAny
hardware_005945d0_005947b6:
        XOR EAX, EAX
hardware_005945d0_005947b8:
        ADD ESP, 040h
hardware_005945d0_005947bb:
        POP EBX
hardware_005945d0_005947bc:
        POP EBP
hardware_005945d0_005947bd:
        POP ESI
hardware_005945d0_005947be:
        POP EDI
hardware_005945d0_005947bf:
        RET 8
hardware_005945d0_005947c2:
        MOV DWORD PTR [ESP + 028h], EDI
hardware_005945d0_005947c6:
        LEA EBP, [EDI + 054h]
hardware_005945d0_005947c9:
        MOV DWORD PTR [ESP + 02ch], ESI
hardware_005945d0_005947cd:
        MOV EBX, DWORD PTR [EDI + 058h]
hardware_005945d0_005947d0:
        LEA ECX, [EBX - 1]
hardware_005945d0_005947d3:
        TEST ECX, ECX
hardware_005945d0_005947d5:
        JL hardware_005945d0_005947ec
hardware_005945d0_005947d7:
        MOV EDX, DWORD PTR [EDI + 05ch]
hardware_005945d0_005947da:
        LEA EAX, [ECX + ECX]
hardware_005945d0_005947dd:
        CMP DWORD PTR [EDX + ECX*4], 0
hardware_005945d0_005947e1:
        JE hardware_005945d0_005948a4
hardware_005945d0_005947e7:
        DEC ECX
hardware_005945d0_005947e8:
        TEST ECX, ECX
hardware_005945d0_005947ea:
        JGE hardware_005945d0_005947da
hardware_005945d0_005947ec:
        LEA EDX, [EBX + 1]
hardware_005945d0_005947ef:
        MOV EAX, DWORD PTR [EDI + 054h]
hardware_005945d0_005947f2:
        CMP EDX, EAX
hardware_005945d0_005947f4:
        JG hardware_005945d0_0059480c
hardware_005945d0_005947f6:
        ADD EBX, EBX
hardware_005945d0_005947f8:
        ADD EBX, EBX
hardware_005945d0_005947fa:
        ADD EBX, DWORD PTR [EDI + 05ch]
hardware_005945d0_005947fd:
        MOV EDX, DWORD PTR [ESP + 02ch]
hardware_005945d0_00594801:
        MOV DWORD PTR [EBX], EDX
hardware_005945d0_00594803:
        MOV EDX, DWORD PTR [EDI + 058h]
hardware_005945d0_00594806:
        INC EDX
hardware_005945d0_00594807:
        MOV DWORD PTR [EDI + 058h], EDX
hardware_005945d0_0059480a:
        JMP hardware_005945d0_00594870
hardware_005945d0_0059480c:
        JLE hardware_005945d0_0059482c
hardware_005945d0_0059480e:
        ADD EBX, 020h
hardware_005945d0_00594811:
        MOV EAX, 080000001h
hardware_005945d0_00594816:
        IMUL EBX
hardware_005945d0_00594818:
        ADD EDX, EBX
hardware_005945d0_0059481a:
        SAR EDX, 4
hardware_005945d0_0059481d:
        SAR EBX, 01fh
hardware_005945d0_00594820:
        SUB EDX, EBX
hardware_005945d0_00594822:
        ADD EDX, EDX
hardware_005945d0_00594824:
        ADD EDX, EDX
hardware_005945d0_00594826:
        ADD EDX, EDX
hardware_005945d0_00594828:
        ADD EDX, EDX
hardware_005945d0_0059482a:
        ADD EDX, EDX
hardware_005945d0_0059482c:
        MOV ECX, DWORD PTR [EDI + 060h]
hardware_005945d0_0059482f:
        ADD EDX, EDX
hardware_005945d0_00594831:
        ADD EDX, EDX
hardware_005945d0_00594833:
        MOV DWORD PTR [ESP + 03ch], ECX
hardware_005945d0_00594837:
        MOV EBX, DWORD PTR [ECX]
hardware_005945d0_00594839:
        PUSH EDX
hardware_005945d0_0059483a:
        PUSH DWORD PTR [EDI + 05ch]
hardware_005945d0_0059483d:
        CALL DWORD PTR [EBX + 020h]
hardware_005945d0_00594840:
        MOV EBX, EAX
hardware_005945d0_00594842:
        MOV ECX, DWORD PTR [ESP + 03ch]
hardware_005945d0_00594846:
        MOV EAX, DWORD PTR [ECX]
hardware_005945d0_00594848:
        PUSH EBX
hardware_005945d0_00594849:
        CALL DWORD PTR [EAX + 8]
hardware_005945d0_0059484c:
        TEST EBX, EBX
hardware_005945d0_0059484e:
        JE hardware_005945d0_00594883
hardware_005945d0_00594850:
        SHR EAX, 2
hardware_005945d0_00594853:
        MOV EBP, DWORD PTR [EDI + 058h]
hardware_005945d0_00594856:
        MOV DWORD PTR [EDI + 054h], EAX
hardware_005945d0_00594859:
        MOV DWORD PTR [EDI + 05ch], EBX
hardware_005945d0_0059485c:
        ADD EBP, EBP
hardware_005945d0_0059485e:
        ADD EBP, EBP
hardware_005945d0_00594860:
        ADD EBP, EBX
hardware_005945d0_00594862:
        MOV EDX, DWORD PTR [ESP + 02ch]
hardware_005945d0_00594866:
        MOV DWORD PTR [EBP], EDX
hardware_005945d0_00594869:
        MOV EBP, DWORD PTR [EDI + 058h]
hardware_005945d0_0059486c:
        INC EBP
hardware_005945d0_0059486d:
        MOV DWORD PTR [EDI + 058h], EBP
hardware_005945d0_00594870:
        MOV EAX, ESI
hardware_005945d0_00594872:
        ADD ESP, 040h
hardware_005945d0_00594875:
        POP EBX
hardware_005945d0_00594876:
        POP EBP
hardware_005945d0_00594877:
        POP ESI
hardware_005945d0_00594878:
        POP EDI
hardware_005945d0_00594879:
        RET 8
hardware_005945d0_0059487c:
        XOR EAX, EAX
hardware_005945d0_0059487e:
        JMP hardware_005945d0_0059476a
hardware_005945d0_00594883:
        LEA ECX, [EDI + 05ch]
hardware_005945d0_00594886:
        LEA EAX, [EDI + 058h]
hardware_005945d0_00594889:
        LEA EBX, [ESP + 02ch]
hardware_005945d0_0059488d:
        PUSH 020h
hardware_005945d0_0059488f:
        MOV EDX, EBP
hardware_005945d0_00594891:
        PUSH EBX
hardware_005945d0_00594892:
        PUSH 4
hardware_005945d0_00594894:
        PUSH 1
hardware_005945d0_00594896:
        PUSH DWORD PTR [EDI + 058h]
hardware_005945d0_00594899:
        PUSH DWORD PTR [EDI + 060h]
hardware_005945d0_0059489c:
        PUSH EAX
hardware_005945d0_0059489d:
        CALL hardwareInsertArray
hardware_005945d0_005948a2:
        JMP hardware_005945d0_00594870
hardware_005945d0_005948a4:
        MOV EBX, DWORD PTR [ESP + 02ch]
hardware_005945d0_005948a8:
        MOV DWORD PTR [EDX + EAX*2], EBX
hardware_005945d0_005948ab:
        JMP hardware_005945d0_00594870
    }
}
__declspec(naked) void hardwareNative005948b0() {
    __asm {
hardware_005948b0_005948b0:
        PUSH EDI
hardware_005948b0_005948b1:
        PUSH ESI
hardware_005948b0_005948b2:
        PUSH EBP
hardware_005948b0_005948b3:
        PUSH EBX
hardware_005948b0_005948b4:
        SUB ESP, 040h
hardware_005948b0_005948b7:
        MOV EDI, ECX
hardware_005948b0_005948b9:
        MOV EBX, DWORD PTR [ESP + 054h]
hardware_005948b0_005948bd:
        MOV ECX, DWORD PTR [EBX + 4]
hardware_005948b0_005948c0:
        TEST ECX, ECX
hardware_005948b0_005948c2:
        JLE hardware_005948b0_00594a48
hardware_005948b0_005948c8:
        CMP ECX, 3
hardware_005948b0_005948cb:
        JG hardware_005948b0_00594a48
hardware_005948b0_005948d1:
        MOV EAX, DWORD PTR [EBX]
hardware_005948b0_005948d3:
        CMP EAX, 3
hardware_005948b0_005948d6:
        JE hardware_005948b0_0059498c
hardware_005948b0_005948dc:
        CMP EAX, 1
hardware_005948b0_005948df:
        JNE hardware_005948b0_00594928
hardware_005948b0_005948e1:
        MOV DWORD PTR [ESP], 020h
hardware_005948b0_005948e8:
        FLD DWORD PTR [EBX + 014h]
hardware_005948b0_005948eb:
        FMUL DWORD PTR [hardwareData00900888]
hardware_005948b0_005948f1:
        FDIV DWORD PTR [hardwareData0090088c]
hardware_005948b0_005948f7:
        FMUL DWORD PTR [hardwareData00900890]
hardware_005948b0_005948fd:
        FNSTCW WORD PTR [ESP + 030h]
hardware_005948b0_00594901:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_005948b0_00594906:
        OR EAX, 0c00h
hardware_005948b0_0059490b:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_005948b0_0059490f:
        FLDCW WORD PTR [ESP + 038h]
hardware_005948b0_00594913:
        FISTP DWORD PTR [ESP + 014h]
hardware_005948b0_00594917:
        FLDCW WORD PTR [ESP + 030h]
hardware_005948b0_0059491b:
        MOV DWORD PTR [ESP + 018h], 0
hardware_005948b0_00594923:
        JMP hardware_005948b0_005949ca
hardware_005948b0_00594928:
        CMP EAX, 2
hardware_005948b0_0059492b:
        JNE hardware_005948b0_00594985
hardware_005948b0_0059492d:
        MOV DWORD PTR [ESP], 040h
hardware_005948b0_00594934:
        XOR EDX, EDX
hardware_005948b0_00594936:
        TEST ECX, ECX
hardware_005948b0_00594938:
        JLE hardware_005948b0_005949ca
hardware_005948b0_0059493e:
        FLD DWORD PTR [hardwareData00900888]
hardware_005948b0_00594944:
        FLD DWORD PTR [hardwareData0090088c]
hardware_005948b0_0059494a:
        FLD DWORD PTR [hardwareData00900890]
hardware_005948b0_00594950:
        FLD DWORD PTR [EBX + EDX*4 + 014h]
hardware_005948b0_00594954:
        FMUL st(0), ST(3)
hardware_005948b0_00594956:
        FDIV st(0), ST(2)
hardware_005948b0_00594958:
        FMUL st(0), ST(1)
hardware_005948b0_0059495a:
        FNSTCW WORD PTR [ESP + 030h]
hardware_005948b0_0059495e:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_005948b0_00594963:
        OR EAX, 0c00h
hardware_005948b0_00594968:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_005948b0_0059496c:
        FLDCW WORD PTR [ESP + 038h]
hardware_005948b0_00594970:
        FISTP DWORD PTR [ESP + EDX*4 + 014h]
hardware_005948b0_00594974:
        FLDCW WORD PTR [ESP + 030h]
hardware_005948b0_00594978:
        INC EDX
hardware_005948b0_00594979:
        CMP EDX, ECX
hardware_005948b0_0059497b:
        JL hardware_005948b0_00594950
hardware_005948b0_0059497d:
        FSTP ST(0)
hardware_005948b0_0059497f:
        FSTP ST(0)
hardware_005948b0_00594981:
        FSTP ST(0)
hardware_005948b0_00594983:
        JMP hardware_005948b0_005949ca
hardware_005948b0_00594985:
        XOR EAX, EAX
hardware_005948b0_00594987:
        JMP hardware_005948b0_00594a4a
hardware_005948b0_0059498c:
        MOV DWORD PTR [ESP], 010h
hardware_005948b0_00594993:
        XOR EDX, EDX
hardware_005948b0_00594995:
        TEST ECX, ECX
hardware_005948b0_00594997:
        JLE hardware_005948b0_005949ca
hardware_005948b0_00594999:
        FLD DWORD PTR [hardwareData00900894]
hardware_005948b0_0059499f:
        FLD DWORD PTR [EBX + EDX*4 + 014h]
hardware_005948b0_005949a3:
        FMUL st(0), ST(1)
hardware_005948b0_005949a5:
        FNSTCW WORD PTR [ESP + 030h]
hardware_005948b0_005949a9:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_005948b0_005949ae:
        OR EAX, 0c00h
hardware_005948b0_005949b3:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_005948b0_005949b7:
        FLDCW WORD PTR [ESP + 038h]
hardware_005948b0_005949bb:
        FISTP DWORD PTR [ESP + EDX*4 + 014h]
hardware_005948b0_005949bf:
        FLDCW WORD PTR [ESP + 030h]
hardware_005948b0_005949c3:
        INC EDX
hardware_005948b0_005949c4:
        CMP EDX, ECX
hardware_005948b0_005949c6:
        JL hardware_005948b0_0059499f
hardware_005948b0_005949c8:
        FSTP ST(0)
hardware_005948b0_005949ca:
        MOV DWORD PTR [ESP + 4], ECX
hardware_005948b0_005949ce:
        XOR EDX, EDX
hardware_005948b0_005949d0:
        TEST ECX, ECX
hardware_005948b0_005949d2:
        JLE hardware_005948b0_00594a01
hardware_005948b0_005949d4:
        MOV EAX, DWORD PTR [EDI + 084h]
hardware_005948b0_005949da:
        MOV EBP, DWORD PTR [EBX + EDX*4 + 8]
hardware_005948b0_005949de:
        CMP EBP, EAX
hardware_005948b0_005949e0:
        JGE hardware_005948b0_00594b5c
hardware_005948b0_005949e6:
        ADD EBP, EBP
hardware_005948b0_005949e8:
        ADD EBP, EBP
hardware_005948b0_005949ea:
        LEA EBP, [EBP + EBP*8]
hardware_005948b0_005949ee:
        MOV ESI, DWORD PTR [EDI + 088h]
hardware_005948b0_005949f4:
        MOV EBP, DWORD PTR [EBP + ESI + 4]
hardware_005948b0_005949f8:
        MOV DWORD PTR [ESP + EDX*4 + 8], EBP
hardware_005948b0_005949fc:
        INC EDX
hardware_005948b0_005949fd:
        CMP EDX, ECX
hardware_005948b0_005949ff:
        JL hardware_005948b0_005949da
hardware_005948b0_00594a01:
        FLD DWORD PTR [EBX + 020h]
hardware_005948b0_00594a04:
        FCOM DWORD PTR [hardwareData00900898]
hardware_005948b0_00594a0a:
        FNSTSW AX
hardware_005948b0_00594a0c:
        SAHF
hardware_005948b0_00594a0d:
        JBE hardware_005948b0_00594a37
hardware_005948b0_00594a0f:
        FLD DWORD PTR [hardwareData0090089c]
hardware_005948b0_00594a15:
        FMULP ST(1), ST(0)
hardware_005948b0_00594a17:
        FNSTCW WORD PTR [ESP + 030h]
hardware_005948b0_00594a1b:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_005948b0_00594a20:
        OR EAX, 0c00h
hardware_005948b0_00594a25:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_005948b0_00594a29:
        FLDCW WORD PTR [ESP + 038h]
hardware_005948b0_00594a2d:
        FISTP DWORD PTR [ESP + 020h]
hardware_005948b0_00594a31:
        FLDCW WORD PTR [ESP + 030h]
hardware_005948b0_00594a35:
        JMP hardware_005948b0_00594a41
hardware_005948b0_00594a37:
        FSTP ST(0)
hardware_005948b0_00594a39:
        MOV DWORD PTR [ESP + 020h], 0ffffffffh
hardware_005948b0_00594a41:
        MOV EAX, 1
hardware_005948b0_00594a46:
        JMP hardware_005948b0_00594a4a
hardware_005948b0_00594a48:
        XOR EAX, EAX
hardware_005948b0_00594a4a:
        TEST EAX, EAX
hardware_005948b0_00594a4c:
        JNE hardware_005948b0_00594a5a
hardware_005948b0_00594a4e:
        XOR EAX, EAX
hardware_005948b0_00594a50:
        ADD ESP, 040h
hardware_005948b0_00594a53:
        POP EBX
hardware_005948b0_00594a54:
        POP EBP
hardware_005948b0_00594a55:
        POP ESI
hardware_005948b0_00594a56:
        POP EDI
hardware_005948b0_00594a57:
        RET 8
hardware_005948b0_00594a5a:
        MOV ECX, DWORD PTR [scoreAllocator]
hardware_005948b0_00594a60:
        MOV EAX, DWORD PTR [ECX]
hardware_005948b0_00594a62:
        PUSH 01ch
hardware_005948b0_00594a64:
        CALL DWORD PTR [EAX + 010h]
hardware_005948b0_00594a67:
        MOV ESI, EAX
hardware_005948b0_00594a69:
        TEST ESI, ESI
hardware_005948b0_00594a6b:
        JE hardware_005948b0_00594a77
hardware_005948b0_00594a6d:
        PUSH EDI
hardware_005948b0_00594a6e:
        MOV ECX, ESI
hardware_005948b0_00594a70:
        CALL hardwareNative00596308
hardware_005948b0_00594a75:
        JMP hardware_005948b0_00594a79
hardware_005948b0_00594a77:
        XOR ESI, ESI
hardware_005948b0_00594a79:
        LEA EDX, [ESP]
hardware_005948b0_00594a7c:
        MOV ECX, ESI
hardware_005948b0_00594a7e:
        PUSH DWORD PTR [ESP + 058h]
hardware_005948b0_00594a82:
        PUSH EDX
hardware_005948b0_00594a83:
        CALL hardwareNative00596334
hardware_005948b0_00594a88:
        MOVZX EAX, AL
hardware_005948b0_00594a8b:
        TEST EAX, EAX
hardware_005948b0_00594a8d:
        JNE hardware_005948b0_00594aa2
hardware_005948b0_00594a8f:
        MOV ECX, ESI
hardware_005948b0_00594a91:
        CALL hardwareFreeAny
hardware_005948b0_00594a96:
        XOR EAX, EAX
hardware_005948b0_00594a98:
        ADD ESP, 040h
hardware_005948b0_00594a9b:
        POP EBX
hardware_005948b0_00594a9c:
        POP EBP
hardware_005948b0_00594a9d:
        POP ESI
hardware_005948b0_00594a9e:
        POP EDI
hardware_005948b0_00594a9f:
        RET 8
hardware_005948b0_00594aa2:
        MOV DWORD PTR [ESP + 028h], EDI
hardware_005948b0_00594aa6:
        LEA EBP, [EDI + 054h]
hardware_005948b0_00594aa9:
        MOV DWORD PTR [ESP + 02ch], ESI
hardware_005948b0_00594aad:
        MOV EBX, DWORD PTR [EDI + 058h]
hardware_005948b0_00594ab0:
        LEA ECX, [EBX - 1]
hardware_005948b0_00594ab3:
        TEST ECX, ECX
hardware_005948b0_00594ab5:
        JL hardware_005948b0_00594acc
hardware_005948b0_00594ab7:
        MOV EDX, DWORD PTR [EDI + 05ch]
hardware_005948b0_00594aba:
        LEA EAX, [ECX + ECX]
hardware_005948b0_00594abd:
        CMP DWORD PTR [EDX + ECX*4], 0
hardware_005948b0_00594ac1:
        JE hardware_005948b0_00594b84
hardware_005948b0_00594ac7:
        DEC ECX
hardware_005948b0_00594ac8:
        TEST ECX, ECX
hardware_005948b0_00594aca:
        JGE hardware_005948b0_00594aba
hardware_005948b0_00594acc:
        LEA EDX, [EBX + 1]
hardware_005948b0_00594acf:
        MOV EAX, DWORD PTR [EDI + 054h]
hardware_005948b0_00594ad2:
        CMP EDX, EAX
hardware_005948b0_00594ad4:
        JG hardware_005948b0_00594aec
hardware_005948b0_00594ad6:
        ADD EBX, EBX
hardware_005948b0_00594ad8:
        ADD EBX, EBX
hardware_005948b0_00594ada:
        ADD EBX, DWORD PTR [EDI + 05ch]
hardware_005948b0_00594add:
        MOV EDX, DWORD PTR [ESP + 02ch]
hardware_005948b0_00594ae1:
        MOV DWORD PTR [EBX], EDX
hardware_005948b0_00594ae3:
        MOV EDX, DWORD PTR [EDI + 058h]
hardware_005948b0_00594ae6:
        INC EDX
hardware_005948b0_00594ae7:
        MOV DWORD PTR [EDI + 058h], EDX
hardware_005948b0_00594aea:
        JMP hardware_005948b0_00594b50
hardware_005948b0_00594aec:
        JLE hardware_005948b0_00594b0c
hardware_005948b0_00594aee:
        ADD EBX, 020h
hardware_005948b0_00594af1:
        MOV EAX, 080000001h
hardware_005948b0_00594af6:
        IMUL EBX
hardware_005948b0_00594af8:
        ADD EDX, EBX
hardware_005948b0_00594afa:
        SAR EDX, 4
hardware_005948b0_00594afd:
        SAR EBX, 01fh
hardware_005948b0_00594b00:
        SUB EDX, EBX
hardware_005948b0_00594b02:
        ADD EDX, EDX
hardware_005948b0_00594b04:
        ADD EDX, EDX
hardware_005948b0_00594b06:
        ADD EDX, EDX
hardware_005948b0_00594b08:
        ADD EDX, EDX
hardware_005948b0_00594b0a:
        ADD EDX, EDX
hardware_005948b0_00594b0c:
        MOV ECX, DWORD PTR [EDI + 060h]
hardware_005948b0_00594b0f:
        ADD EDX, EDX
hardware_005948b0_00594b11:
        ADD EDX, EDX
hardware_005948b0_00594b13:
        MOV DWORD PTR [ESP + 03ch], ECX
hardware_005948b0_00594b17:
        MOV EBX, DWORD PTR [ECX]
hardware_005948b0_00594b19:
        PUSH EDX
hardware_005948b0_00594b1a:
        PUSH DWORD PTR [EDI + 05ch]
hardware_005948b0_00594b1d:
        CALL DWORD PTR [EBX + 020h]
hardware_005948b0_00594b20:
        MOV EBX, EAX
hardware_005948b0_00594b22:
        MOV ECX, DWORD PTR [ESP + 03ch]
hardware_005948b0_00594b26:
        MOV EAX, DWORD PTR [ECX]
hardware_005948b0_00594b28:
        PUSH EBX
hardware_005948b0_00594b29:
        CALL DWORD PTR [EAX + 8]
hardware_005948b0_00594b2c:
        TEST EBX, EBX
hardware_005948b0_00594b2e:
        JE hardware_005948b0_00594b63
hardware_005948b0_00594b30:
        SHR EAX, 2
hardware_005948b0_00594b33:
        MOV EBP, DWORD PTR [EDI + 058h]
hardware_005948b0_00594b36:
        MOV DWORD PTR [EDI + 054h], EAX
hardware_005948b0_00594b39:
        MOV DWORD PTR [EDI + 05ch], EBX
hardware_005948b0_00594b3c:
        ADD EBP, EBP
hardware_005948b0_00594b3e:
        ADD EBP, EBP
hardware_005948b0_00594b40:
        ADD EBP, EBX
hardware_005948b0_00594b42:
        MOV EDX, DWORD PTR [ESP + 02ch]
hardware_005948b0_00594b46:
        MOV DWORD PTR [EBP], EDX
hardware_005948b0_00594b49:
        MOV EBP, DWORD PTR [EDI + 058h]
hardware_005948b0_00594b4c:
        INC EBP
hardware_005948b0_00594b4d:
        MOV DWORD PTR [EDI + 058h], EBP
hardware_005948b0_00594b50:
        MOV EAX, ESI
hardware_005948b0_00594b52:
        ADD ESP, 040h
hardware_005948b0_00594b55:
        POP EBX
hardware_005948b0_00594b56:
        POP EBP
hardware_005948b0_00594b57:
        POP ESI
hardware_005948b0_00594b58:
        POP EDI
hardware_005948b0_00594b59:
        RET 8
hardware_005948b0_00594b5c:
        XOR EAX, EAX
hardware_005948b0_00594b5e:
        JMP hardware_005948b0_00594a4a
hardware_005948b0_00594b63:
        LEA ECX, [EDI + 05ch]
hardware_005948b0_00594b66:
        LEA EAX, [EDI + 058h]
hardware_005948b0_00594b69:
        LEA EBX, [ESP + 02ch]
hardware_005948b0_00594b6d:
        PUSH 020h
hardware_005948b0_00594b6f:
        MOV EDX, EBP
hardware_005948b0_00594b71:
        PUSH EBX
hardware_005948b0_00594b72:
        PUSH 4
hardware_005948b0_00594b74:
        PUSH 1
hardware_005948b0_00594b76:
        PUSH DWORD PTR [EDI + 058h]
hardware_005948b0_00594b79:
        PUSH DWORD PTR [EDI + 060h]
hardware_005948b0_00594b7c:
        PUSH EAX
hardware_005948b0_00594b7d:
        CALL hardwareInsertArray
hardware_005948b0_00594b82:
        JMP hardware_005948b0_00594b50
hardware_005948b0_00594b84:
        MOV EBX, DWORD PTR [ESP + 02ch]
hardware_005948b0_00594b88:
        MOV DWORD PTR [EDX + EAX*2], EBX
hardware_005948b0_00594b8b:
        JMP hardware_005948b0_00594b50
    }
}
__declspec(naked) void hardwareNative00594b90() {
    __asm {
hardware_00594b90_00594b90:
        PUSH EDI
hardware_00594b90_00594b91:
        PUSH ESI
hardware_00594b90_00594b92:
        PUSH EBP
hardware_00594b90_00594b93:
        PUSH EBX
hardware_00594b90_00594b94:
        SUB ESP, 040h
hardware_00594b90_00594b97:
        MOV EDI, ECX
hardware_00594b90_00594b99:
        MOV EBX, DWORD PTR [ESP + 058h]
hardware_00594b90_00594b9d:
        MOV ECX, DWORD PTR [EBX + 4]
hardware_00594b90_00594ba0:
        TEST ECX, ECX
hardware_00594b90_00594ba2:
        JLE hardware_00594b90_00594d28
hardware_00594b90_00594ba8:
        CMP ECX, 3
hardware_00594b90_00594bab:
        JG hardware_00594b90_00594d28
hardware_00594b90_00594bb1:
        MOV EAX, DWORD PTR [EBX]
hardware_00594b90_00594bb3:
        CMP EAX, 3
hardware_00594b90_00594bb6:
        JE hardware_00594b90_00594c6c
hardware_00594b90_00594bbc:
        CMP EAX, 1
hardware_00594b90_00594bbf:
        JNE hardware_00594b90_00594c08
hardware_00594b90_00594bc1:
        MOV DWORD PTR [ESP], 020h
hardware_00594b90_00594bc8:
        FLD DWORD PTR [EBX + 014h]
hardware_00594b90_00594bcb:
        FMUL DWORD PTR [hardwareData009008a0]
hardware_00594b90_00594bd1:
        FDIV DWORD PTR [hardwareData009008a4]
hardware_00594b90_00594bd7:
        FMUL DWORD PTR [hardwareData009008a8]
hardware_00594b90_00594bdd:
        FNSTCW WORD PTR [ESP + 030h]
hardware_00594b90_00594be1:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_00594b90_00594be6:
        OR EAX, 0c00h
hardware_00594b90_00594beb:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_00594b90_00594bef:
        FLDCW WORD PTR [ESP + 038h]
hardware_00594b90_00594bf3:
        FISTP DWORD PTR [ESP + 014h]
hardware_00594b90_00594bf7:
        FLDCW WORD PTR [ESP + 030h]
hardware_00594b90_00594bfb:
        MOV DWORD PTR [ESP + 018h], 0
hardware_00594b90_00594c03:
        JMP hardware_00594b90_00594caa
hardware_00594b90_00594c08:
        CMP EAX, 2
hardware_00594b90_00594c0b:
        JNE hardware_00594b90_00594c65
hardware_00594b90_00594c0d:
        MOV DWORD PTR [ESP], 040h
hardware_00594b90_00594c14:
        XOR EDX, EDX
hardware_00594b90_00594c16:
        TEST ECX, ECX
hardware_00594b90_00594c18:
        JLE hardware_00594b90_00594caa
hardware_00594b90_00594c1e:
        FLD DWORD PTR [hardwareData009008a0]
hardware_00594b90_00594c24:
        FLD DWORD PTR [hardwareData009008a4]
hardware_00594b90_00594c2a:
        FLD DWORD PTR [hardwareData009008a8]
hardware_00594b90_00594c30:
        FLD DWORD PTR [EBX + EDX*4 + 014h]
hardware_00594b90_00594c34:
        FMUL st(0), ST(3)
hardware_00594b90_00594c36:
        FDIV st(0), ST(2)
hardware_00594b90_00594c38:
        FMUL st(0), ST(1)
hardware_00594b90_00594c3a:
        FNSTCW WORD PTR [ESP + 030h]
hardware_00594b90_00594c3e:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_00594b90_00594c43:
        OR EAX, 0c00h
hardware_00594b90_00594c48:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_00594b90_00594c4c:
        FLDCW WORD PTR [ESP + 038h]
hardware_00594b90_00594c50:
        FISTP DWORD PTR [ESP + EDX*4 + 014h]
hardware_00594b90_00594c54:
        FLDCW WORD PTR [ESP + 030h]
hardware_00594b90_00594c58:
        INC EDX
hardware_00594b90_00594c59:
        CMP EDX, ECX
hardware_00594b90_00594c5b:
        JL hardware_00594b90_00594c30
hardware_00594b90_00594c5d:
        FSTP ST(0)
hardware_00594b90_00594c5f:
        FSTP ST(0)
hardware_00594b90_00594c61:
        FSTP ST(0)
hardware_00594b90_00594c63:
        JMP hardware_00594b90_00594caa
hardware_00594b90_00594c65:
        XOR EAX, EAX
hardware_00594b90_00594c67:
        JMP hardware_00594b90_00594d2a
hardware_00594b90_00594c6c:
        MOV DWORD PTR [ESP], 010h
hardware_00594b90_00594c73:
        XOR EDX, EDX
hardware_00594b90_00594c75:
        TEST ECX, ECX
hardware_00594b90_00594c77:
        JLE hardware_00594b90_00594caa
hardware_00594b90_00594c79:
        FLD DWORD PTR [hardwareData009008ac]
hardware_00594b90_00594c7f:
        FLD DWORD PTR [EBX + EDX*4 + 014h]
hardware_00594b90_00594c83:
        FMUL st(0), ST(1)
hardware_00594b90_00594c85:
        FNSTCW WORD PTR [ESP + 030h]
hardware_00594b90_00594c89:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_00594b90_00594c8e:
        OR EAX, 0c00h
hardware_00594b90_00594c93:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_00594b90_00594c97:
        FLDCW WORD PTR [ESP + 038h]
hardware_00594b90_00594c9b:
        FISTP DWORD PTR [ESP + EDX*4 + 014h]
hardware_00594b90_00594c9f:
        FLDCW WORD PTR [ESP + 030h]
hardware_00594b90_00594ca3:
        INC EDX
hardware_00594b90_00594ca4:
        CMP EDX, ECX
hardware_00594b90_00594ca6:
        JL hardware_00594b90_00594c7f
hardware_00594b90_00594ca8:
        FSTP ST(0)
hardware_00594b90_00594caa:
        MOV DWORD PTR [ESP + 4], ECX
hardware_00594b90_00594cae:
        XOR EDX, EDX
hardware_00594b90_00594cb0:
        TEST ECX, ECX
hardware_00594b90_00594cb2:
        JLE hardware_00594b90_00594ce1
hardware_00594b90_00594cb4:
        MOV EAX, DWORD PTR [EDI + 084h]
hardware_00594b90_00594cba:
        MOV EBP, DWORD PTR [EBX + EDX*4 + 8]
hardware_00594b90_00594cbe:
        CMP EBP, EAX
hardware_00594b90_00594cc0:
        JGE hardware_00594b90_00594e3c
hardware_00594b90_00594cc6:
        ADD EBP, EBP
hardware_00594b90_00594cc8:
        ADD EBP, EBP
hardware_00594b90_00594cca:
        LEA EBP, [EBP + EBP*8]
hardware_00594b90_00594cce:
        MOV ESI, DWORD PTR [EDI + 088h]
hardware_00594b90_00594cd4:
        MOV EBP, DWORD PTR [EBP + ESI + 4]
hardware_00594b90_00594cd8:
        MOV DWORD PTR [ESP + EDX*4 + 8], EBP
hardware_00594b90_00594cdc:
        INC EDX
hardware_00594b90_00594cdd:
        CMP EDX, ECX
hardware_00594b90_00594cdf:
        JL hardware_00594b90_00594cba
hardware_00594b90_00594ce1:
        FLD DWORD PTR [EBX + 020h]
hardware_00594b90_00594ce4:
        FCOM DWORD PTR [hardwareData009008b0]
hardware_00594b90_00594cea:
        FNSTSW AX
hardware_00594b90_00594cec:
        SAHF
hardware_00594b90_00594ced:
        JBE hardware_00594b90_00594d17
hardware_00594b90_00594cef:
        FLD DWORD PTR [hardwareData009008b4]
hardware_00594b90_00594cf5:
        FMULP ST(1), ST(0)
hardware_00594b90_00594cf7:
        FNSTCW WORD PTR [ESP + 030h]
hardware_00594b90_00594cfb:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_00594b90_00594d00:
        OR EAX, 0c00h
hardware_00594b90_00594d05:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_00594b90_00594d09:
        FLDCW WORD PTR [ESP + 038h]
hardware_00594b90_00594d0d:
        FISTP DWORD PTR [ESP + 020h]
hardware_00594b90_00594d11:
        FLDCW WORD PTR [ESP + 030h]
hardware_00594b90_00594d15:
        JMP hardware_00594b90_00594d21
hardware_00594b90_00594d17:
        FSTP ST(0)
hardware_00594b90_00594d19:
        MOV DWORD PTR [ESP + 020h], 0ffffffffh
hardware_00594b90_00594d21:
        MOV EAX, 1
hardware_00594b90_00594d26:
        JMP hardware_00594b90_00594d2a
hardware_00594b90_00594d28:
        XOR EAX, EAX
hardware_00594b90_00594d2a:
        TEST EAX, EAX
hardware_00594b90_00594d2c:
        JNE hardware_00594b90_00594d3a
hardware_00594b90_00594d2e:
        XOR EAX, EAX
hardware_00594b90_00594d30:
        ADD ESP, 040h
hardware_00594b90_00594d33:
        POP EBX
hardware_00594b90_00594d34:
        POP EBP
hardware_00594b90_00594d35:
        POP ESI
hardware_00594b90_00594d36:
        POP EDI
hardware_00594b90_00594d37:
        RET 8
hardware_00594b90_00594d3a:
        MOV ECX, DWORD PTR [scoreAllocator]
hardware_00594b90_00594d40:
        MOV EAX, DWORD PTR [ECX]
hardware_00594b90_00594d42:
        PUSH 028h
hardware_00594b90_00594d44:
        CALL DWORD PTR [EAX + 010h]
hardware_00594b90_00594d47:
        MOV ESI, EAX
hardware_00594b90_00594d49:
        TEST ESI, ESI
hardware_00594b90_00594d4b:
        JE hardware_00594b90_00594d57
hardware_00594b90_00594d4d:
        PUSH EDI
hardware_00594b90_00594d4e:
        MOV ECX, ESI
hardware_00594b90_00594d50:
        CALL hardwareNative00596528
hardware_00594b90_00594d55:
        JMP hardware_00594b90_00594d59
hardware_00594b90_00594d57:
        XOR ESI, ESI
hardware_00594b90_00594d59:
        LEA EDX, [ESP]
hardware_00594b90_00594d5c:
        MOV ECX, ESI
hardware_00594b90_00594d5e:
        PUSH EDX
hardware_00594b90_00594d5f:
        PUSH DWORD PTR [ESP + 058h]
hardware_00594b90_00594d63:
        CALL hardwareNative00596560
hardware_00594b90_00594d68:
        MOVZX EAX, AL
hardware_00594b90_00594d6b:
        TEST EAX, EAX
hardware_00594b90_00594d6d:
        JNE hardware_00594b90_00594d82
hardware_00594b90_00594d6f:
        MOV ECX, ESI
hardware_00594b90_00594d71:
        CALL hardwareFreeAny
hardware_00594b90_00594d76:
        XOR EAX, EAX
hardware_00594b90_00594d78:
        ADD ESP, 040h
hardware_00594b90_00594d7b:
        POP EBX
hardware_00594b90_00594d7c:
        POP EBP
hardware_00594b90_00594d7d:
        POP ESI
hardware_00594b90_00594d7e:
        POP EDI
hardware_00594b90_00594d7f:
        RET 8
hardware_00594b90_00594d82:
        MOV DWORD PTR [ESP + 028h], EDI
hardware_00594b90_00594d86:
        LEA EBP, [EDI + 054h]
hardware_00594b90_00594d89:
        MOV DWORD PTR [ESP + 02ch], ESI
hardware_00594b90_00594d8d:
        MOV EBX, DWORD PTR [EDI + 058h]
hardware_00594b90_00594d90:
        LEA ECX, [EBX - 1]
hardware_00594b90_00594d93:
        TEST ECX, ECX
hardware_00594b90_00594d95:
        JL hardware_00594b90_00594dac
hardware_00594b90_00594d97:
        MOV EDX, DWORD PTR [EDI + 05ch]
hardware_00594b90_00594d9a:
        LEA EAX, [ECX + ECX]
hardware_00594b90_00594d9d:
        CMP DWORD PTR [EDX + ECX*4], 0
hardware_00594b90_00594da1:
        JE hardware_00594b90_00594e64
hardware_00594b90_00594da7:
        DEC ECX
hardware_00594b90_00594da8:
        TEST ECX, ECX
hardware_00594b90_00594daa:
        JGE hardware_00594b90_00594d9a
hardware_00594b90_00594dac:
        LEA EDX, [EBX + 1]
hardware_00594b90_00594daf:
        MOV EAX, DWORD PTR [EDI + 054h]
hardware_00594b90_00594db2:
        CMP EDX, EAX
hardware_00594b90_00594db4:
        JG hardware_00594b90_00594dcc
hardware_00594b90_00594db6:
        ADD EBX, EBX
hardware_00594b90_00594db8:
        ADD EBX, EBX
hardware_00594b90_00594dba:
        ADD EBX, DWORD PTR [EDI + 05ch]
hardware_00594b90_00594dbd:
        MOV EDX, DWORD PTR [ESP + 02ch]
hardware_00594b90_00594dc1:
        MOV DWORD PTR [EBX], EDX
hardware_00594b90_00594dc3:
        MOV EDX, DWORD PTR [EDI + 058h]
hardware_00594b90_00594dc6:
        INC EDX
hardware_00594b90_00594dc7:
        MOV DWORD PTR [EDI + 058h], EDX
hardware_00594b90_00594dca:
        JMP hardware_00594b90_00594e30
hardware_00594b90_00594dcc:
        JLE hardware_00594b90_00594dec
hardware_00594b90_00594dce:
        ADD EBX, 020h
hardware_00594b90_00594dd1:
        MOV EAX, 080000001h
hardware_00594b90_00594dd6:
        IMUL EBX
hardware_00594b90_00594dd8:
        ADD EDX, EBX
hardware_00594b90_00594dda:
        SAR EDX, 4
hardware_00594b90_00594ddd:
        SAR EBX, 01fh
hardware_00594b90_00594de0:
        SUB EDX, EBX
hardware_00594b90_00594de2:
        ADD EDX, EDX
hardware_00594b90_00594de4:
        ADD EDX, EDX
hardware_00594b90_00594de6:
        ADD EDX, EDX
hardware_00594b90_00594de8:
        ADD EDX, EDX
hardware_00594b90_00594dea:
        ADD EDX, EDX
hardware_00594b90_00594dec:
        MOV ECX, DWORD PTR [EDI + 060h]
hardware_00594b90_00594def:
        ADD EDX, EDX
hardware_00594b90_00594df1:
        ADD EDX, EDX
hardware_00594b90_00594df3:
        MOV DWORD PTR [ESP + 03ch], ECX
hardware_00594b90_00594df7:
        MOV EBX, DWORD PTR [ECX]
hardware_00594b90_00594df9:
        PUSH EDX
hardware_00594b90_00594dfa:
        PUSH DWORD PTR [EDI + 05ch]
hardware_00594b90_00594dfd:
        CALL DWORD PTR [EBX + 020h]
hardware_00594b90_00594e00:
        MOV EBX, EAX
hardware_00594b90_00594e02:
        MOV ECX, DWORD PTR [ESP + 03ch]
hardware_00594b90_00594e06:
        MOV EAX, DWORD PTR [ECX]
hardware_00594b90_00594e08:
        PUSH EBX
hardware_00594b90_00594e09:
        CALL DWORD PTR [EAX + 8]
hardware_00594b90_00594e0c:
        TEST EBX, EBX
hardware_00594b90_00594e0e:
        JE hardware_00594b90_00594e43
hardware_00594b90_00594e10:
        SHR EAX, 2
hardware_00594b90_00594e13:
        MOV EBP, DWORD PTR [EDI + 058h]
hardware_00594b90_00594e16:
        MOV DWORD PTR [EDI + 054h], EAX
hardware_00594b90_00594e19:
        MOV DWORD PTR [EDI + 05ch], EBX
hardware_00594b90_00594e1c:
        ADD EBP, EBP
hardware_00594b90_00594e1e:
        ADD EBP, EBP
hardware_00594b90_00594e20:
        ADD EBP, EBX
hardware_00594b90_00594e22:
        MOV EDX, DWORD PTR [ESP + 02ch]
hardware_00594b90_00594e26:
        MOV DWORD PTR [EBP], EDX
hardware_00594b90_00594e29:
        MOV EBP, DWORD PTR [EDI + 058h]
hardware_00594b90_00594e2c:
        INC EBP
hardware_00594b90_00594e2d:
        MOV DWORD PTR [EDI + 058h], EBP
hardware_00594b90_00594e30:
        MOV EAX, ESI
hardware_00594b90_00594e32:
        ADD ESP, 040h
hardware_00594b90_00594e35:
        POP EBX
hardware_00594b90_00594e36:
        POP EBP
hardware_00594b90_00594e37:
        POP ESI
hardware_00594b90_00594e38:
        POP EDI
hardware_00594b90_00594e39:
        RET 8
hardware_00594b90_00594e3c:
        XOR EAX, EAX
hardware_00594b90_00594e3e:
        JMP hardware_00594b90_00594d2a
hardware_00594b90_00594e43:
        LEA ECX, [EDI + 05ch]
hardware_00594b90_00594e46:
        LEA EAX, [EDI + 058h]
hardware_00594b90_00594e49:
        LEA EBX, [ESP + 02ch]
hardware_00594b90_00594e4d:
        PUSH 020h
hardware_00594b90_00594e4f:
        MOV EDX, EBP
hardware_00594b90_00594e51:
        PUSH EBX
hardware_00594b90_00594e52:
        PUSH 4
hardware_00594b90_00594e54:
        PUSH 1
hardware_00594b90_00594e56:
        PUSH DWORD PTR [EDI + 058h]
hardware_00594b90_00594e59:
        PUSH DWORD PTR [EDI + 060h]
hardware_00594b90_00594e5c:
        PUSH EAX
hardware_00594b90_00594e5d:
        CALL hardwareInsertArray
hardware_00594b90_00594e62:
        JMP hardware_00594b90_00594e30
hardware_00594b90_00594e64:
        MOV EBX, DWORD PTR [ESP + 02ch]
hardware_00594b90_00594e68:
        MOV DWORD PTR [EDX + EAX*2], EBX
hardware_00594b90_00594e6b:
        JMP hardware_00594b90_00594e30
    }
}
__declspec(naked) void hardwareNative00594e70() {
    __asm {
hardware_00594e70_00594e70:
        PUSH EDI
hardware_00594e70_00594e71:
        PUSH ESI
hardware_00594e70_00594e72:
        PUSH EBP
hardware_00594e70_00594e73:
        PUSH EBX
hardware_00594e70_00594e74:
        SUB ESP, 040h
hardware_00594e70_00594e77:
        MOV EDI, ECX
hardware_00594e70_00594e79:
        MOV EBX, DWORD PTR [ESP + 054h]
hardware_00594e70_00594e7d:
        MOV ECX, DWORD PTR [EBX + 4]
hardware_00594e70_00594e80:
        TEST ECX, ECX
hardware_00594e70_00594e82:
        JLE hardware_00594e70_00595008
hardware_00594e70_00594e88:
        CMP ECX, 3
hardware_00594e70_00594e8b:
        JG hardware_00594e70_00595008
hardware_00594e70_00594e91:
        MOV EAX, DWORD PTR [EBX]
hardware_00594e70_00594e93:
        CMP EAX, 3
hardware_00594e70_00594e96:
        JE hardware_00594e70_00594f4c
hardware_00594e70_00594e9c:
        CMP EAX, 1
hardware_00594e70_00594e9f:
        JNE hardware_00594e70_00594ee8
hardware_00594e70_00594ea1:
        MOV DWORD PTR [ESP], 020h
hardware_00594e70_00594ea8:
        FLD DWORD PTR [EBX + 014h]
hardware_00594e70_00594eab:
        FMUL DWORD PTR [hardwareData009008b8]
hardware_00594e70_00594eb1:
        FDIV DWORD PTR [hardwareData009008bc]
hardware_00594e70_00594eb7:
        FMUL DWORD PTR [hardwareData009008c0]
hardware_00594e70_00594ebd:
        FNSTCW WORD PTR [ESP + 030h]
hardware_00594e70_00594ec1:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_00594e70_00594ec6:
        OR EAX, 0c00h
hardware_00594e70_00594ecb:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_00594e70_00594ecf:
        FLDCW WORD PTR [ESP + 038h]
hardware_00594e70_00594ed3:
        FISTP DWORD PTR [ESP + 014h]
hardware_00594e70_00594ed7:
        FLDCW WORD PTR [ESP + 030h]
hardware_00594e70_00594edb:
        MOV DWORD PTR [ESP + 018h], 0
hardware_00594e70_00594ee3:
        JMP hardware_00594e70_00594f8a
hardware_00594e70_00594ee8:
        CMP EAX, 2
hardware_00594e70_00594eeb:
        JNE hardware_00594e70_00594f45
hardware_00594e70_00594eed:
        MOV DWORD PTR [ESP], 040h
hardware_00594e70_00594ef4:
        XOR EDX, EDX
hardware_00594e70_00594ef6:
        TEST ECX, ECX
hardware_00594e70_00594ef8:
        JLE hardware_00594e70_00594f8a
hardware_00594e70_00594efe:
        FLD DWORD PTR [hardwareData009008b8]
hardware_00594e70_00594f04:
        FLD DWORD PTR [hardwareData009008bc]
hardware_00594e70_00594f0a:
        FLD DWORD PTR [hardwareData009008c0]
hardware_00594e70_00594f10:
        FLD DWORD PTR [EBX + EDX*4 + 014h]
hardware_00594e70_00594f14:
        FMUL st(0), ST(3)
hardware_00594e70_00594f16:
        FDIV st(0), ST(2)
hardware_00594e70_00594f18:
        FMUL st(0), ST(1)
hardware_00594e70_00594f1a:
        FNSTCW WORD PTR [ESP + 030h]
hardware_00594e70_00594f1e:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_00594e70_00594f23:
        OR EAX, 0c00h
hardware_00594e70_00594f28:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_00594e70_00594f2c:
        FLDCW WORD PTR [ESP + 038h]
hardware_00594e70_00594f30:
        FISTP DWORD PTR [ESP + EDX*4 + 014h]
hardware_00594e70_00594f34:
        FLDCW WORD PTR [ESP + 030h]
hardware_00594e70_00594f38:
        INC EDX
hardware_00594e70_00594f39:
        CMP EDX, ECX
hardware_00594e70_00594f3b:
        JL hardware_00594e70_00594f10
hardware_00594e70_00594f3d:
        FSTP ST(0)
hardware_00594e70_00594f3f:
        FSTP ST(0)
hardware_00594e70_00594f41:
        FSTP ST(0)
hardware_00594e70_00594f43:
        JMP hardware_00594e70_00594f8a
hardware_00594e70_00594f45:
        XOR EAX, EAX
hardware_00594e70_00594f47:
        JMP hardware_00594e70_0059500a
hardware_00594e70_00594f4c:
        MOV DWORD PTR [ESP], 010h
hardware_00594e70_00594f53:
        XOR EDX, EDX
hardware_00594e70_00594f55:
        TEST ECX, ECX
hardware_00594e70_00594f57:
        JLE hardware_00594e70_00594f8a
hardware_00594e70_00594f59:
        FLD DWORD PTR [hardwareData009008c4]
hardware_00594e70_00594f5f:
        FLD DWORD PTR [EBX + EDX*4 + 014h]
hardware_00594e70_00594f63:
        FMUL st(0), ST(1)
hardware_00594e70_00594f65:
        FNSTCW WORD PTR [ESP + 030h]
hardware_00594e70_00594f69:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_00594e70_00594f6e:
        OR EAX, 0c00h
hardware_00594e70_00594f73:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_00594e70_00594f77:
        FLDCW WORD PTR [ESP + 038h]
hardware_00594e70_00594f7b:
        FISTP DWORD PTR [ESP + EDX*4 + 014h]
hardware_00594e70_00594f7f:
        FLDCW WORD PTR [ESP + 030h]
hardware_00594e70_00594f83:
        INC EDX
hardware_00594e70_00594f84:
        CMP EDX, ECX
hardware_00594e70_00594f86:
        JL hardware_00594e70_00594f5f
hardware_00594e70_00594f88:
        FSTP ST(0)
hardware_00594e70_00594f8a:
        MOV DWORD PTR [ESP + 4], ECX
hardware_00594e70_00594f8e:
        XOR EDX, EDX
hardware_00594e70_00594f90:
        TEST ECX, ECX
hardware_00594e70_00594f92:
        JLE hardware_00594e70_00594fc1
hardware_00594e70_00594f94:
        MOV EAX, DWORD PTR [EDI + 084h]
hardware_00594e70_00594f9a:
        MOV EBP, DWORD PTR [EBX + EDX*4 + 8]
hardware_00594e70_00594f9e:
        CMP EBP, EAX
hardware_00594e70_00594fa0:
        JGE hardware_00594e70_00595120
hardware_00594e70_00594fa6:
        ADD EBP, EBP
hardware_00594e70_00594fa8:
        ADD EBP, EBP
hardware_00594e70_00594faa:
        LEA EBP, [EBP + EBP*8]
hardware_00594e70_00594fae:
        MOV ESI, DWORD PTR [EDI + 088h]
hardware_00594e70_00594fb4:
        MOV EBP, DWORD PTR [EBP + ESI + 4]
hardware_00594e70_00594fb8:
        MOV DWORD PTR [ESP + EDX*4 + 8], EBP
hardware_00594e70_00594fbc:
        INC EDX
hardware_00594e70_00594fbd:
        CMP EDX, ECX
hardware_00594e70_00594fbf:
        JL hardware_00594e70_00594f9a
hardware_00594e70_00594fc1:
        FLD DWORD PTR [EBX + 020h]
hardware_00594e70_00594fc4:
        FCOM DWORD PTR [hardwareData009008c8]
hardware_00594e70_00594fca:
        FNSTSW AX
hardware_00594e70_00594fcc:
        SAHF
hardware_00594e70_00594fcd:
        JBE hardware_00594e70_00594ff7
hardware_00594e70_00594fcf:
        FLD DWORD PTR [hardwareData009008cc]
hardware_00594e70_00594fd5:
        FMULP ST(1), ST(0)
hardware_00594e70_00594fd7:
        FNSTCW WORD PTR [ESP + 030h]
hardware_00594e70_00594fdb:
        MOVZX EAX, WORD PTR [ESP + 030h]
hardware_00594e70_00594fe0:
        OR EAX, 0c00h
hardware_00594e70_00594fe5:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_00594e70_00594fe9:
        FLDCW WORD PTR [ESP + 038h]
hardware_00594e70_00594fed:
        FISTP DWORD PTR [ESP + 020h]
hardware_00594e70_00594ff1:
        FLDCW WORD PTR [ESP + 030h]
hardware_00594e70_00594ff5:
        JMP hardware_00594e70_00595001
hardware_00594e70_00594ff7:
        FSTP ST(0)
hardware_00594e70_00594ff9:
        MOV DWORD PTR [ESP + 020h], 0ffffffffh
hardware_00594e70_00595001:
        MOV EAX, 1
hardware_00594e70_00595006:
        JMP hardware_00594e70_0059500a
hardware_00594e70_00595008:
        XOR EAX, EAX
hardware_00594e70_0059500a:
        TEST EAX, EAX
hardware_00594e70_0059500c:
        JNE hardware_00594e70_0059501a
hardware_00594e70_0059500e:
        XOR EAX, EAX
hardware_00594e70_00595010:
        ADD ESP, 040h
hardware_00594e70_00595013:
        POP EBX
hardware_00594e70_00595014:
        POP EBP
hardware_00594e70_00595015:
        POP ESI
hardware_00594e70_00595016:
        POP EDI
hardware_00594e70_00595017:
        RET 0ch
hardware_00594e70_0059501a:
        MOV ECX, DWORD PTR [scoreAllocator]
hardware_00594e70_00595020:
        MOV EAX, DWORD PTR [ECX]
hardware_00594e70_00595022:
        PUSH 020h
hardware_00594e70_00595024:
        CALL DWORD PTR [EAX + 010h]
hardware_00594e70_00595027:
        MOV ESI, EAX
hardware_00594e70_00595029:
        TEST ESI, ESI
hardware_00594e70_0059502b:
        JE hardware_00594e70_00595037
hardware_00594e70_0059502d:
        PUSH EDI
hardware_00594e70_0059502e:
        MOV ECX, ESI
hardware_00594e70_00595030:
        CALL hardwareNative0059693c
hardware_00594e70_00595035:
        JMP hardware_00594e70_00595039
hardware_00594e70_00595037:
        XOR ESI, ESI
hardware_00594e70_00595039:
        LEA EDX, [ESP]
hardware_00594e70_0059503c:
        MOV ECX, ESI
hardware_00594e70_0059503e:
        PUSH DWORD PTR [ESP + 05ch]
hardware_00594e70_00595042:
        PUSH DWORD PTR [ESP + 05ch]
hardware_00594e70_00595046:
        PUSH EDX
hardware_00594e70_00595047:
        CALL hardwareNative00596968
hardware_00594e70_0059504c:
        MOVZX EAX, AL
hardware_00594e70_0059504f:
        TEST EAX, EAX
hardware_00594e70_00595051:
        JNE hardware_00594e70_00595066
hardware_00594e70_00595053:
        MOV ECX, ESI
hardware_00594e70_00595055:
        CALL hardwareFreeAny
hardware_00594e70_0059505a:
        XOR EAX, EAX
hardware_00594e70_0059505c:
        ADD ESP, 040h
hardware_00594e70_0059505f:
        POP EBX
hardware_00594e70_00595060:
        POP EBP
hardware_00594e70_00595061:
        POP ESI
hardware_00594e70_00595062:
        POP EDI
hardware_00594e70_00595063:
        RET 0ch
hardware_00594e70_00595066:
        MOV DWORD PTR [ESP + 028h], EDI
hardware_00594e70_0059506a:
        LEA EBP, [EDI + 054h]
hardware_00594e70_0059506d:
        MOV DWORD PTR [ESP + 02ch], ESI
hardware_00594e70_00595071:
        MOV EBX, DWORD PTR [EDI + 058h]
hardware_00594e70_00595074:
        LEA ECX, [EBX - 1]
hardware_00594e70_00595077:
        TEST ECX, ECX
hardware_00594e70_00595079:
        JL hardware_00594e70_00595090
hardware_00594e70_0059507b:
        MOV EDX, DWORD PTR [EDI + 05ch]
hardware_00594e70_0059507e:
        LEA EAX, [ECX + ECX]
hardware_00594e70_00595081:
        CMP DWORD PTR [EDX + ECX*4], 0
hardware_00594e70_00595085:
        JE hardware_00594e70_00595148
hardware_00594e70_0059508b:
        DEC ECX
hardware_00594e70_0059508c:
        TEST ECX, ECX
hardware_00594e70_0059508e:
        JGE hardware_00594e70_0059507e
hardware_00594e70_00595090:
        LEA EDX, [EBX + 1]
hardware_00594e70_00595093:
        MOV EAX, DWORD PTR [EDI + 054h]
hardware_00594e70_00595096:
        CMP EDX, EAX
hardware_00594e70_00595098:
        JG hardware_00594e70_005950b0
hardware_00594e70_0059509a:
        ADD EBX, EBX
hardware_00594e70_0059509c:
        ADD EBX, EBX
hardware_00594e70_0059509e:
        ADD EBX, DWORD PTR [EDI + 05ch]
hardware_00594e70_005950a1:
        MOV EDX, DWORD PTR [ESP + 02ch]
hardware_00594e70_005950a5:
        MOV DWORD PTR [EBX], EDX
hardware_00594e70_005950a7:
        MOV EDX, DWORD PTR [EDI + 058h]
hardware_00594e70_005950aa:
        INC EDX
hardware_00594e70_005950ab:
        MOV DWORD PTR [EDI + 058h], EDX
hardware_00594e70_005950ae:
        JMP hardware_00594e70_00595114
hardware_00594e70_005950b0:
        JLE hardware_00594e70_005950d0
hardware_00594e70_005950b2:
        ADD EBX, 020h
hardware_00594e70_005950b5:
        MOV EAX, 080000001h
hardware_00594e70_005950ba:
        IMUL EBX
hardware_00594e70_005950bc:
        ADD EDX, EBX
hardware_00594e70_005950be:
        SAR EDX, 4
hardware_00594e70_005950c1:
        SAR EBX, 01fh
hardware_00594e70_005950c4:
        SUB EDX, EBX
hardware_00594e70_005950c6:
        ADD EDX, EDX
hardware_00594e70_005950c8:
        ADD EDX, EDX
hardware_00594e70_005950ca:
        ADD EDX, EDX
hardware_00594e70_005950cc:
        ADD EDX, EDX
hardware_00594e70_005950ce:
        ADD EDX, EDX
hardware_00594e70_005950d0:
        MOV ECX, DWORD PTR [EDI + 060h]
hardware_00594e70_005950d3:
        ADD EDX, EDX
hardware_00594e70_005950d5:
        ADD EDX, EDX
hardware_00594e70_005950d7:
        MOV DWORD PTR [ESP + 03ch], ECX
hardware_00594e70_005950db:
        MOV EBX, DWORD PTR [ECX]
hardware_00594e70_005950dd:
        PUSH EDX
hardware_00594e70_005950de:
        PUSH DWORD PTR [EDI + 05ch]
hardware_00594e70_005950e1:
        CALL DWORD PTR [EBX + 020h]
hardware_00594e70_005950e4:
        MOV EBX, EAX
hardware_00594e70_005950e6:
        MOV ECX, DWORD PTR [ESP + 03ch]
hardware_00594e70_005950ea:
        MOV EAX, DWORD PTR [ECX]
hardware_00594e70_005950ec:
        PUSH EBX
hardware_00594e70_005950ed:
        CALL DWORD PTR [EAX + 8]
hardware_00594e70_005950f0:
        TEST EBX, EBX
hardware_00594e70_005950f2:
        JE hardware_00594e70_00595127
hardware_00594e70_005950f4:
        SHR EAX, 2
hardware_00594e70_005950f7:
        MOV EBP, DWORD PTR [EDI + 058h]
hardware_00594e70_005950fa:
        MOV DWORD PTR [EDI + 054h], EAX
hardware_00594e70_005950fd:
        MOV DWORD PTR [EDI + 05ch], EBX
hardware_00594e70_00595100:
        ADD EBP, EBP
hardware_00594e70_00595102:
        ADD EBP, EBP
hardware_00594e70_00595104:
        ADD EBP, EBX
hardware_00594e70_00595106:
        MOV EDX, DWORD PTR [ESP + 02ch]
hardware_00594e70_0059510a:
        MOV DWORD PTR [EBP], EDX
hardware_00594e70_0059510d:
        MOV EBP, DWORD PTR [EDI + 058h]
hardware_00594e70_00595110:
        INC EBP
hardware_00594e70_00595111:
        MOV DWORD PTR [EDI + 058h], EBP
hardware_00594e70_00595114:
        MOV EAX, ESI
hardware_00594e70_00595116:
        ADD ESP, 040h
hardware_00594e70_00595119:
        POP EBX
hardware_00594e70_0059511a:
        POP EBP
hardware_00594e70_0059511b:
        POP ESI
hardware_00594e70_0059511c:
        POP EDI
hardware_00594e70_0059511d:
        RET 0ch
hardware_00594e70_00595120:
        XOR EAX, EAX
hardware_00594e70_00595122:
        JMP hardware_00594e70_0059500a
hardware_00594e70_00595127:
        LEA ECX, [EDI + 05ch]
hardware_00594e70_0059512a:
        LEA EAX, [EDI + 058h]
hardware_00594e70_0059512d:
        LEA EBX, [ESP + 02ch]
hardware_00594e70_00595131:
        PUSH 020h
hardware_00594e70_00595133:
        MOV EDX, EBP
hardware_00594e70_00595135:
        PUSH EBX
hardware_00594e70_00595136:
        PUSH 4
hardware_00594e70_00595138:
        PUSH 1
hardware_00594e70_0059513a:
        PUSH DWORD PTR [EDI + 058h]
hardware_00594e70_0059513d:
        PUSH DWORD PTR [EDI + 060h]
hardware_00594e70_00595140:
        PUSH EAX
hardware_00594e70_00595141:
        CALL hardwareInsertArray
hardware_00594e70_00595146:
        JMP hardware_00594e70_00595114
hardware_00594e70_00595148:
        MOV EBX, DWORD PTR [ESP + 02ch]
hardware_00594e70_0059514c:
        MOV DWORD PTR [EDX + EAX*2], EBX
hardware_00594e70_0059514f:
        JMP hardware_00594e70_00595114
    }
}
__declspec(naked) void hardwareNative00595154() {
    __asm {
hardware_00595154_00595154:
        PUSH EDI
hardware_00595154_00595155:
        PUSH EBP
hardware_00595154_00595156:
        PUSH EBX
hardware_00595154_00595157:
        SUB ESP, 034h
hardware_00595154_0059515a:
        MOV EBP, DWORD PTR [ESP + 044h]
hardware_00595154_0059515e:
        XOR EDX, EDX
hardware_00595154_00595160:
        MOV DWORD PTR [ESP + 030h], EDX
hardware_00595154_00595164:
        PUSH EAX
        MOV EAX,dword ptr [hardwareDirectInputCell]
        MOV EDI, DWORD PTR [EAX + 0]
        POP EAX
hardware_00595154_0059516a:
        MOV EAX, DWORD PTR [EDI]
hardware_00595154_0059516c:
        LEA EBX, [EBP + 4]
hardware_00595154_0059516f:
        LEA ECX, [ESP + 030h]
hardware_00595154_00595173:
        PUSH EDX
hardware_00595154_00595174:
        PUSH ECX
hardware_00595154_00595175:
        PUSH EBX
hardware_00595154_00595176:
        PUSH EDI
hardware_00595154_00595177:
        MOV EBX, DWORD PTR [ESP + 058h]
hardware_00595154_0059517b:
        CALL DWORD PTR [EAX + 0ch]
hardware_00595154_0059517e:
        TEST EAX, EAX
hardware_00595154_00595180:
        JL hardware_00595154_005953f5
hardware_00595154_00595186:
        MOV EAX, DWORD PTR [ESP + 030h]
hardware_00595154_0059518a:
        MOV EDX, DWORD PTR [EAX]
hardware_00595154_0059518c:
        PUSH offset hardwareDataFormat
hardware_00595154_00595191:
        PUSH EAX
hardware_00595154_00595192:
        CALL DWORD PTR [EDX + 02ch]
hardware_00595154_00595195:
        TEST EAX, EAX
hardware_00595154_00595197:
        JL hardware_00595154_005953e0
hardware_00595154_0059519d:
        MOV EDI, DWORD PTR [ESP + 030h]
hardware_00595154_005951a1:
        CALL hardwareCurrentWindow
hardware_00595154_005951a6:
        MOV EDX, DWORD PTR [EDI]
hardware_00595154_005951a8:
        PUSH 5
hardware_00595154_005951aa:
        PUSH EAX
hardware_00595154_005951ab:
        PUSH EDI
hardware_00595154_005951ac:
        CALL DWORD PTR [EDX + 034h]
hardware_00595154_005951af:
        TEST EAX, EAX
hardware_00595154_005951b1:
        JL hardware_00595154_005953cb
hardware_00595154_005951b7:
        XOR EAX, EAX
hardware_00595154_005951b9:
        MOV DWORD PTR [ESP], EAX
hardware_00595154_005951bc:
        MOV DWORD PTR [ESP + 4], EAX
hardware_00595154_005951c0:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00595154_005951c4:
        MOV DWORD PTR [ESP + 0ch], EAX
hardware_00595154_005951c8:
        MOV DWORD PTR [ESP + 010h], EAX
hardware_00595154_005951cc:
        MOV DWORD PTR [ESP + 014h], EAX
hardware_00595154_005951d0:
        MOV DWORD PTR [ESP + 018h], EAX
hardware_00595154_005951d4:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00595154_005951d8:
        MOV DWORD PTR [ESP + 020h], EAX
hardware_00595154_005951dc:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00595154_005951e0:
        MOV DWORD PTR [ESP + 028h], EAX
hardware_00595154_005951e4:
        MOV DWORD PTR [ESP], 02ch
hardware_00595154_005951eb:
        MOV EDX, DWORD PTR [ESP + 030h]
hardware_00595154_005951ef:
        MOV ECX, DWORD PTR [EDX]
hardware_00595154_005951f1:
        LEA EAX, [ESP]
hardware_00595154_005951f4:
        PUSH EAX
hardware_00595154_005951f5:
        PUSH EDX
hardware_00595154_005951f6:
        CALL DWORD PTR [ECX + 0ch]
hardware_00595154_005951f9:
        TEST EAX, EAX
hardware_00595154_005951fb:
        JL hardware_00595154_005953b6
hardware_00595154_00595201:
        MOV ECX, DWORD PTR [manager2Allocator]
hardware_00595154_00595207:
        MOV EAX, DWORD PTR [ECX]
hardware_00595154_00595209:
        PUSH 0b0h
hardware_00595154_0059520e:
        CALL DWORD PTR [EAX + 010h]
hardware_00595154_00595211:
        MOV EDI, EAX
hardware_00595154_00595213:
        TEST EDI, EDI
hardware_00595154_00595215:
        JE hardware_00595154_00595232
hardware_00595154_00595217:
        TEST BYTE PTR [ESP + 4], 2
hardware_00595154_0059521c:
        MOV EDX, 0
hardware_00595154_00595221:
        MOV ECX, EDI
hardware_00595154_00595223:
        SETNE DL
hardware_00595154_00595226:
        PUSH EDX
hardware_00595154_00595227:
        PUSH DWORD PTR [ESP + 034h]
hardware_00595154_0059522b:
        CALL hardwareNative00592d5c
hardware_00595154_00595230:
        JMP hardware_00595154_00595234
hardware_00595154_00595232:
        XOR EDI, EDI
hardware_00595154_00595234:
        MOV DWORD PTR [ESP + 02ch], EDI
hardware_00595154_00595238:
        MOV EDX, DWORD PTR [ESP + 030h]
hardware_00595154_0059523c:
        MOV EAX, DWORD PTR [EDX]
hardware_00595154_0059523e:
        PUSH 0
hardware_00595154_00595240:
        PUSH EDI
hardware_00595154_00595241:
        PUSH offset hardwareNative0059540c
hardware_00595154_00595246:
        PUSH EDX
hardware_00595154_00595247:
        CALL DWORD PTR [EAX + 010h]
hardware_00595154_0059524a:
        TEST EAX, EAX
hardware_00595154_0059524c:
        JL hardware_00595154_00595392
hardware_00595154_00595252:
        XOR EAX, EAX
hardware_00595154_00595254:
        PUSH EAX
hardware_00595154_00595255:
        PUSH EAX
hardware_00595154_00595256:
        PUSH EAX
hardware_00595154_00595257:
        PUSH EAX
hardware_00595154_00595258:
        CALL DWORD PTR [hardwareImportCreateEventA]
hardware_00595154_0059525e:
        MOV EDI, EAX
hardware_00595154_00595260:
        TEST EDI, EDI
hardware_00595154_00595262:
        JE hardware_00595154_00595375
hardware_00595154_00595268:
        MOV EDX, DWORD PTR [ESP + 030h]
hardware_00595154_0059526c:
        MOV ECX, DWORD PTR [EDX]
hardware_00595154_0059526e:
        PUSH EDI
hardware_00595154_0059526f:
        PUSH EDX
hardware_00595154_00595270:
        CALL DWORD PTR [ECX + 030h]
hardware_00595154_00595273:
        TEST EAX, EAX
hardware_00595154_00595275:
        JL hardware_00595154_0059534a
hardware_00595154_0059527b:
        MOV EDX, DWORD PTR [ESP + 02ch]
hardware_00595154_0059527f:
        LEA EAX, [EBP + 012ch]
hardware_00595154_00595285:
        MOV DWORD PTR [EDX + 064h], EDI
hardware_00595154_00595288:
        PUSH EAX
hardware_00595154_00595289:
        MOV ECX, DWORD PTR [ESP + 030h]
hardware_00595154_0059528d:
        CALL hardwareNative005932d8
hardware_00595154_00595292:
        MOV EAX, DWORD PTR [EBX + 4]
hardware_00595154_00595295:
        LEA EDI, [EAX + 1]
hardware_00595154_00595298:
        MOV EDX, DWORD PTR [EBX]
hardware_00595154_0059529a:
        CMP EDI, EDX
hardware_00595154_0059529c:
        JG hardware_00595154_005952b5
hardware_00595154_0059529e:
        LEA ECX, [EAX + EAX]
hardware_00595154_005952a1:
        ADD ECX, ECX
hardware_00595154_005952a3:
        ADD ECX, DWORD PTR [EBX + 8]
hardware_00595154_005952a6:
        MOV EDX, DWORD PTR [ESP + 02ch]
hardware_00595154_005952aa:
        MOV DWORD PTR [ECX], EDX
hardware_00595154_005952ac:
        MOV EDI, DWORD PTR [EBX + 4]
hardware_00595154_005952af:
        INC EDI
hardware_00595154_005952b0:
        MOV DWORD PTR [EBX + 4], EDI
hardware_00595154_005952b3:
        JMP hardware_00595154_00595314
hardware_00595154_005952b5:
        JLE hardware_00595154_005952d2
hardware_00595154_005952b7:
        ADD EDI, 7
hardware_00595154_005952ba:
        MOV EAX, 080000001h
hardware_00595154_005952bf:
        IMUL EDI
hardware_00595154_005952c1:
        ADD EDX, EDI
hardware_00595154_005952c3:
        SAR EDX, 2
hardware_00595154_005952c6:
        SAR EDI, 01fh
hardware_00595154_005952c9:
        SUB EDX, EDI
hardware_00595154_005952cb:
        ADD EDX, EDX
hardware_00595154_005952cd:
        ADD EDX, EDX
hardware_00595154_005952cf:
        LEA EDI, [EDX + EDX]
hardware_00595154_005952d2:
        MOV EBP, DWORD PTR [EBX + 0ch]
hardware_00595154_005952d5:
        ADD EDI, EDI
hardware_00595154_005952d7:
        ADD EDI, EDI
hardware_00595154_005952d9:
        MOV EAX, DWORD PTR [EBP]
hardware_00595154_005952dc:
        MOV ECX, EBP
hardware_00595154_005952de:
        PUSH EDI
hardware_00595154_005952df:
        PUSH DWORD PTR [EBX + 8]
hardware_00595154_005952e2:
        CALL DWORD PTR [EAX + 020h]
hardware_00595154_005952e5:
        MOV EDI, EAX
hardware_00595154_005952e7:
        MOV EDX, DWORD PTR [EBP]
hardware_00595154_005952ea:
        MOV ECX, EBP
hardware_00595154_005952ec:
        PUSH EDI
hardware_00595154_005952ed:
        CALL DWORD PTR [EDX + 8]
hardware_00595154_005952f0:
        TEST EDI, EDI
hardware_00595154_005952f2:
        JE hardware_00595154_00595329
hardware_00595154_005952f4:
        SHR EAX, 2
hardware_00595154_005952f7:
        MOV ECX, DWORD PTR [EBX + 4]
hardware_00595154_005952fa:
        MOV DWORD PTR [EBX], EAX
hardware_00595154_005952fc:
        MOV EAX, ECX
hardware_00595154_005952fe:
        MOV DWORD PTR [EBX + 8], EDI
hardware_00595154_00595301:
        ADD ECX, ECX
hardware_00595154_00595303:
        ADD ECX, ECX
hardware_00595154_00595305:
        ADD ECX, EDI
hardware_00595154_00595307:
        MOV EDX, DWORD PTR [ESP + 02ch]
hardware_00595154_0059530b:
        MOV DWORD PTR [ECX], EDX
hardware_00595154_0059530d:
        MOV ECX, DWORD PTR [EBX + 4]
hardware_00595154_00595310:
        INC ECX
hardware_00595154_00595311:
        MOV DWORD PTR [EBX + 4], ECX
hardware_00595154_00595314:
        MOV EDX, DWORD PTR [ESP + 02ch]
hardware_00595154_00595318:
        MOV DWORD PTR [EDX + 068h], EAX
hardware_00595154_0059531b:
        MOV EAX, 1
hardware_00595154_00595320:
        ADD ESP, 034h
hardware_00595154_00595323:
        POP EBX
hardware_00595154_00595324:
        POP EBP
hardware_00595154_00595325:
        POP EDI
hardware_00595154_00595326:
        RET 8
hardware_00595154_00595329:
        LEA ECX, [EBX + 8]
hardware_00595154_0059532c:
        LEA EBP, [EBX + 4]
hardware_00595154_0059532f:
        LEA EAX, [ESP + 02ch]
hardware_00595154_00595333:
        PUSH 8
hardware_00595154_00595335:
        MOV EDX, EBX
hardware_00595154_00595337:
        PUSH EAX
hardware_00595154_00595338:
        PUSH 4
hardware_00595154_0059533a:
        PUSH 1
hardware_00595154_0059533c:
        PUSH DWORD PTR [EBX + 4]
hardware_00595154_0059533f:
        PUSH DWORD PTR [EBX + 0ch]
hardware_00595154_00595342:
        PUSH EBP
hardware_00595154_00595343:
        CALL hardwareInsertArray
hardware_00595154_00595348:
        JMP hardware_00595154_00595314
hardware_00595154_0059534a:
        MOV ECX, EAX
hardware_00595154_0059534c:
        CALL hardwareDiscardError
hardware_00595154_00595351:
        MOV ECX, DWORD PTR [ESP + 02ch]
hardware_00595154_00595355:
        TEST ECX, ECX
hardware_00595154_00595357:
        JE hardware_00595154_00595360
hardware_00595154_00595359:
        PUSH 1
hardware_00595154_0059535b:
        CALL hardwareNative005925f4
hardware_00595154_00595360:
        PUSH EDI
hardware_00595154_00595361:
        CALL DWORD PTR [hardwareImportCloseHandle]
hardware_00595154_00595367:
        MOV EAX, 1
hardware_00595154_0059536c:
        ADD ESP, 034h
hardware_00595154_0059536f:
        POP EBX
hardware_00595154_00595370:
        POP EBP
hardware_00595154_00595371:
        POP EDI
hardware_00595154_00595372:
        RET 8
hardware_00595154_00595375:
        MOV ECX, DWORD PTR [ESP + 02ch]
hardware_00595154_00595379:
        TEST ECX, ECX
hardware_00595154_0059537b:
        JE hardware_00595154_00595384
hardware_00595154_0059537d:
        PUSH 1
hardware_00595154_0059537f:
        CALL hardwareNative005925f4
hardware_00595154_00595384:
        MOV EAX, 1
hardware_00595154_00595389:
        ADD ESP, 034h
hardware_00595154_0059538c:
        POP EBX
hardware_00595154_0059538d:
        POP EBP
hardware_00595154_0059538e:
        POP EDI
hardware_00595154_0059538f:
        RET 8
hardware_00595154_00595392:
        MOV ECX, EAX
hardware_00595154_00595394:
        CALL hardwareDiscardError
hardware_00595154_00595399:
        MOV ECX, DWORD PTR [ESP + 02ch]
hardware_00595154_0059539d:
        TEST ECX, ECX
hardware_00595154_0059539f:
        JE hardware_00595154_005953a8
hardware_00595154_005953a1:
        PUSH 1
hardware_00595154_005953a3:
        CALL hardwareNative005925f4
hardware_00595154_005953a8:
        MOV EAX, 1
hardware_00595154_005953ad:
        ADD ESP, 034h
hardware_00595154_005953b0:
        POP EBX
hardware_00595154_005953b1:
        POP EBP
hardware_00595154_005953b2:
        POP EDI
hardware_00595154_005953b3:
        RET 8
hardware_00595154_005953b6:
        MOV ECX, EAX
hardware_00595154_005953b8:
        CALL hardwareDiscardError
hardware_00595154_005953bd:
        MOV EAX, 1
hardware_00595154_005953c2:
        ADD ESP, 034h
hardware_00595154_005953c5:
        POP EBX
hardware_00595154_005953c6:
        POP EBP
hardware_00595154_005953c7:
        POP EDI
hardware_00595154_005953c8:
        RET 8
hardware_00595154_005953cb:
        MOV ECX, EAX
hardware_00595154_005953cd:
        CALL hardwareDiscardError
hardware_00595154_005953d2:
        MOV EAX, 1
hardware_00595154_005953d7:
        ADD ESP, 034h
hardware_00595154_005953da:
        POP EBX
hardware_00595154_005953db:
        POP EBP
hardware_00595154_005953dc:
        POP EDI
hardware_00595154_005953dd:
        RET 8
hardware_00595154_005953e0:
        MOV ECX, EAX
hardware_00595154_005953e2:
        CALL hardwareDiscardError
hardware_00595154_005953e7:
        MOV EAX, 1
hardware_00595154_005953ec:
        ADD ESP, 034h
hardware_00595154_005953ef:
        POP EBX
hardware_00595154_005953f0:
        POP EBP
hardware_00595154_005953f1:
        POP EDI
hardware_00595154_005953f2:
        RET 8
hardware_00595154_005953f5:
        MOV ECX, EAX
hardware_00595154_005953f7:
        CALL hardwareDiscardError
hardware_00595154_005953fc:
        MOV EAX, 1
hardware_00595154_00595401:
        ADD ESP, 034h
hardware_00595154_00595404:
        POP EBX
hardware_00595154_00595405:
        POP EBP
hardware_00595154_00595406:
        POP EDI
hardware_00595154_00595407:
        RET 8
    }
}
__declspec(naked) void hardwareNative0059540c() {
    __asm {
hardware_0059540c_0059540c:
        PUSH ESI
hardware_0059540c_0059540d:
        PUSH EBP
hardware_0059540c_0059540e:
        SUB ESP, 018h
hardware_0059540c_00595411:
        MOV ESI, DWORD PTR [ESP + 024h]
hardware_0059540c_00595415:
        MOV EAX, DWORD PTR [ESI + 018h]
hardware_0059540c_00595418:
        TEST AL, 3
hardware_0059540c_0059541a:
        JNE hardware_0059540c_0059544c
hardware_0059540c_0059541c:
        TEST AL, 0ch
hardware_0059540c_0059541e:
        JNE hardware_0059540c_0059543a
hardware_0059540c_00595420:
        TEST AL, 010h
hardware_0059540c_00595422:
        JE hardware_0059540c_005956c4
hardware_0059540c_00595428:
        LEA EAX, [ESI + 020h]
hardware_0059540c_0059542b:
        PUSH EAX
hardware_0059540c_0059542c:
        MOV ECX, DWORD PTR [ESP + 02ch]
hardware_0059540c_00595430:
        CALL hardwareNative00593a48
hardware_0059540c_00595435:
        JMP hardware_0059540c_005956c4
hardware_0059540c_0059543a:
        LEA EAX, [ESI + 020h]
hardware_0059540c_0059543d:
        PUSH EAX
hardware_0059540c_0059543e:
        MOV ECX, DWORD PTR [ESP + 02ch]
hardware_0059540c_00595442:
        CALL hardwareNative005937d0
hardware_0059540c_00595447:
        JMP hardware_0059540c_005956c4
hardware_0059540c_0059544c:
        LEA EBP, [ESI + 4]
hardware_0059540c_0059544f:
        PUSH 010h
hardware_0059540c_00595451:
        PUSH offset hardwareData00900a58
hardware_0059540c_00595456:
        PUSH EBP
hardware_0059540c_00595457:
        CALL hardwareCompare
hardware_0059540c_0059545c:
        ADD ESP, 0ch
hardware_0059540c_0059545f:
        TEST EAX, EAX
hardware_0059540c_00595461:
        JNE hardware_0059540c_005954af
hardware_0059540c_00595463:
        MOV EAX, DWORD PTR [ESI + 014h]
hardware_0059540c_00595466:
        CMP EAX, 018h
hardware_0059540c_00595469:
        JE hardware_0059540c_00595499
hardware_0059540c_0059546b:
        LEA EDX, [ESI + 020h]
hardware_0059540c_0059546e:
        CMP EAX, 01ch
hardware_0059540c_00595471:
        JNE hardware_0059540c_00595486
hardware_0059540c_00595473:
        PUSH EDX
hardware_0059540c_00595474:
        PUSH 01ch
hardware_0059540c_00595476:
        PUSH 7
hardware_0059540c_00595478:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_0059547c:
        CALL hardwareNative005933c4
hardware_0059540c_00595481:
        JMP hardware_0059540c_0059567e
hardware_0059540c_00595486:
        PUSH EDX
hardware_0059540c_00595487:
        PUSH 018h
hardware_0059540c_00595489:
        PUSH 6
hardware_0059540c_0059548b:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_0059548f:
        CALL hardwareNative005933c4
hardware_0059540c_00595494:
        JMP hardware_0059540c_0059567e
hardware_0059540c_00595499:
        LEA EAX, [ESI + 020h]
hardware_0059540c_0059549c:
        PUSH EAX
hardware_0059540c_0059549d:
        PUSH 018h
hardware_0059540c_0059549f:
        PUSH 6
hardware_0059540c_005954a1:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_005954a5:
        CALL hardwareNative005933c4
hardware_0059540c_005954aa:
        JMP hardware_0059540c_0059567e
hardware_0059540c_005954af:
        PUSH 010h
hardware_0059540c_005954b1:
        PUSH offset hardwareData00900ab8
hardware_0059540c_005954b6:
        PUSH EBP
hardware_0059540c_005954b7:
        CALL hardwareCompare
hardware_0059540c_005954bc:
        ADD ESP, 0ch
hardware_0059540c_005954bf:
        TEST EAX, EAX
hardware_0059540c_005954c1:
        JNE hardware_0059540c_005954d9
hardware_0059540c_005954c3:
        LEA EAX, [ESI + 020h]
hardware_0059540c_005954c6:
        XOR EDX, EDX
hardware_0059540c_005954c8:
        PUSH EAX
hardware_0059540c_005954c9:
        PUSH EDX
hardware_0059540c_005954ca:
        PUSH EDX
hardware_0059540c_005954cb:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_005954cf:
        CALL hardwareNative005933c4
hardware_0059540c_005954d4:
        JMP hardware_0059540c_0059567e
hardware_0059540c_005954d9:
        PUSH 010h
hardware_0059540c_005954db:
        PUSH offset hardwareData00900aa8
hardware_0059540c_005954e0:
        PUSH EBP
hardware_0059540c_005954e1:
        CALL hardwareCompare
hardware_0059540c_005954e6:
        ADD ESP, 0ch
hardware_0059540c_005954e9:
        TEST EAX, EAX
hardware_0059540c_005954eb:
        JNE hardware_0059540c_00595503
hardware_0059540c_005954ed:
        LEA EAX, [ESI + 020h]
hardware_0059540c_005954f0:
        PUSH EAX
hardware_0059540c_005954f1:
        PUSH 4
hardware_0059540c_005954f3:
        PUSH 1
hardware_0059540c_005954f5:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_005954f9:
        CALL hardwareNative005933c4
hardware_0059540c_005954fe:
        JMP hardware_0059540c_0059567e
hardware_0059540c_00595503:
        PUSH 010h
hardware_0059540c_00595505:
        PUSH offset hardwareData00900a98
hardware_0059540c_0059550a:
        PUSH EBP
hardware_0059540c_0059550b:
        CALL hardwareCompare
hardware_0059540c_00595510:
        ADD ESP, 0ch
hardware_0059540c_00595513:
        TEST EAX, EAX
hardware_0059540c_00595515:
        JNE hardware_0059540c_0059552d
hardware_0059540c_00595517:
        LEA EAX, [ESI + 020h]
hardware_0059540c_0059551a:
        PUSH EAX
hardware_0059540c_0059551b:
        PUSH 8
hardware_0059540c_0059551d:
        PUSH 2
hardware_0059540c_0059551f:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_00595523:
        CALL hardwareNative005933c4
hardware_0059540c_00595528:
        JMP hardware_0059540c_0059567e
hardware_0059540c_0059552d:
        PUSH 010h
hardware_0059540c_0059552f:
        PUSH offset hardwareData00900a88
hardware_0059540c_00595534:
        PUSH EBP
hardware_0059540c_00595535:
        CALL hardwareCompare
hardware_0059540c_0059553a:
        ADD ESP, 0ch
hardware_0059540c_0059553d:
        TEST EAX, EAX
hardware_0059540c_0059553f:
        JNE hardware_0059540c_00595557
hardware_0059540c_00595541:
        LEA EAX, [ESI + 020h]
hardware_0059540c_00595544:
        PUSH EAX
hardware_0059540c_00595545:
        PUSH 0ch
hardware_0059540c_00595547:
        PUSH 3
hardware_0059540c_00595549:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_0059554d:
        CALL hardwareNative005933c4
hardware_0059540c_00595552:
        JMP hardware_0059540c_0059567e
hardware_0059540c_00595557:
        PUSH 010h
hardware_0059540c_00595559:
        PUSH offset hardwareData00900a78
hardware_0059540c_0059555e:
        PUSH EBP
hardware_0059540c_0059555f:
        CALL hardwareCompare
hardware_0059540c_00595564:
        ADD ESP, 0ch
hardware_0059540c_00595567:
        TEST EAX, EAX
hardware_0059540c_00595569:
        JNE hardware_0059540c_00595581
hardware_0059540c_0059556b:
        LEA EAX, [ESI + 020h]
hardware_0059540c_0059556e:
        PUSH EAX
hardware_0059540c_0059556f:
        PUSH 010h
hardware_0059540c_00595571:
        PUSH 4
hardware_0059540c_00595573:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_00595577:
        CALL hardwareNative005933c4
hardware_0059540c_0059557c:
        JMP hardware_0059540c_0059567e
hardware_0059540c_00595581:
        PUSH 010h
hardware_0059540c_00595583:
        PUSH offset hardwareData00900a68
hardware_0059540c_00595588:
        PUSH EBP
hardware_0059540c_00595589:
        CALL hardwareCompare
hardware_0059540c_0059558e:
        ADD ESP, 0ch
hardware_0059540c_00595591:
        TEST EAX, EAX
hardware_0059540c_00595593:
        JNE hardware_0059540c_005955ab
hardware_0059540c_00595595:
        LEA EAX, [ESI + 020h]
hardware_0059540c_00595598:
        PUSH EAX
hardware_0059540c_00595599:
        PUSH 014h
hardware_0059540c_0059559b:
        PUSH 5
hardware_0059540c_0059559d:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_005955a1:
        CALL hardwareNative005933c4
hardware_0059540c_005955a6:
        JMP hardware_0059540c_0059567e
hardware_0059540c_005955ab:
        MOV EAX, DWORD PTR [ESI + 014h]
hardware_0059540c_005955ae:
        TEST EAX, EAX
hardware_0059540c_005955b0:
        JE hardware_0059540c_0059566d
hardware_0059540c_005955b6:
        CMP EAX, 4
hardware_0059540c_005955b9:
        JE hardware_0059540c_0059565a
hardware_0059540c_005955bf:
        CMP EAX, 8
hardware_0059540c_005955c2:
        JE hardware_0059540c_00595647
hardware_0059540c_005955c8:
        CMP EAX, 0ch
hardware_0059540c_005955cb:
        JE hardware_0059540c_00595634
hardware_0059540c_005955cd:
        CMP EAX, 010h
hardware_0059540c_005955d0:
        JE hardware_0059540c_00595621
hardware_0059540c_005955d2:
        CMP EAX, 014h
hardware_0059540c_005955d5:
        JE hardware_0059540c_0059560e
hardware_0059540c_005955d7:
        CMP EAX, 018h
hardware_0059540c_005955da:
        JE hardware_0059540c_005955fb
hardware_0059540c_005955dc:
        CMP EAX, 01ch
hardware_0059540c_005955df:
        JNE hardware_0059540c_005956c4
hardware_0059540c_005955e5:
        LEA EAX, [ESI + 020h]
hardware_0059540c_005955e8:
        PUSH EAX
hardware_0059540c_005955e9:
        PUSH 01ch
hardware_0059540c_005955eb:
        PUSH 7
hardware_0059540c_005955ed:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_005955f1:
        CALL hardwareNative005933c4
hardware_0059540c_005955f6:
        JMP hardware_0059540c_0059567e
hardware_0059540c_005955fb:
        LEA EAX, [ESI + 020h]
hardware_0059540c_005955fe:
        PUSH EAX
hardware_0059540c_005955ff:
        PUSH 018h
hardware_0059540c_00595601:
        PUSH 6
hardware_0059540c_00595603:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_00595607:
        CALL hardwareNative005933c4
hardware_0059540c_0059560c:
        JMP hardware_0059540c_0059567e
hardware_0059540c_0059560e:
        LEA EAX, [ESI + 020h]
hardware_0059540c_00595611:
        PUSH EAX
hardware_0059540c_00595612:
        PUSH 014h
hardware_0059540c_00595614:
        PUSH 5
hardware_0059540c_00595616:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_0059561a:
        CALL hardwareNative005933c4
hardware_0059540c_0059561f:
        JMP hardware_0059540c_0059567e
hardware_0059540c_00595621:
        LEA EAX, [ESI + 020h]
hardware_0059540c_00595624:
        PUSH EAX
hardware_0059540c_00595625:
        PUSH 010h
hardware_0059540c_00595627:
        PUSH 4
hardware_0059540c_00595629:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_0059562d:
        CALL hardwareNative005933c4
hardware_0059540c_00595632:
        JMP hardware_0059540c_0059567e
hardware_0059540c_00595634:
        LEA EAX, [ESI + 020h]
hardware_0059540c_00595637:
        PUSH EAX
hardware_0059540c_00595638:
        PUSH 0ch
hardware_0059540c_0059563a:
        PUSH 3
hardware_0059540c_0059563c:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_00595640:
        CALL hardwareNative005933c4
hardware_0059540c_00595645:
        JMP hardware_0059540c_0059567e
hardware_0059540c_00595647:
        LEA EAX, [ESI + 020h]
hardware_0059540c_0059564a:
        PUSH EAX
hardware_0059540c_0059564b:
        PUSH 8
hardware_0059540c_0059564d:
        PUSH 2
hardware_0059540c_0059564f:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_00595653:
        CALL hardwareNative005933c4
hardware_0059540c_00595658:
        JMP hardware_0059540c_0059567e
hardware_0059540c_0059565a:
        LEA EAX, [ESI + 020h]
hardware_0059540c_0059565d:
        PUSH EAX
hardware_0059540c_0059565e:
        PUSH 4
hardware_0059540c_00595660:
        PUSH 1
hardware_0059540c_00595662:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_00595666:
        CALL hardwareNative005933c4
hardware_0059540c_0059566b:
        JMP hardware_0059540c_0059567e
hardware_0059540c_0059566d:
        LEA EAX, [ESI + 020h]
hardware_0059540c_00595670:
        XOR EDX, EDX
hardware_0059540c_00595672:
        PUSH EAX
hardware_0059540c_00595673:
        PUSH EDX
hardware_0059540c_00595674:
        PUSH EDX
hardware_0059540c_00595675:
        MOV ECX, DWORD PTR [ESP + 034h]
hardware_0059540c_00595679:
        CALL hardwareNative005933c4
hardware_0059540c_0059567e:
        MOV DWORD PTR [ESP], 018h
hardware_0059540c_00595685:
        MOV EDX, DWORD PTR [ESP + 028h]
hardware_0059540c_00595689:
        LEA ECX, [ESP]
hardware_0059540c_0059568c:
        MOV DWORD PTR [ESP + 4], 010h
hardware_0059540c_00595694:
        MOV DWORD PTR [ESP + 0ch], 2
hardware_0059540c_0059569c:
        MOV EAX, DWORD PTR [ESI + 018h]
hardware_0059540c_0059569f:
        MOV DWORD PTR [ESP + 8], EAX
hardware_0059540c_005956a3:
        MOV DWORD PTR [ESP + 010h], 0ffff8300h
hardware_0059540c_005956ab:
        MOV DWORD PTR [ESP + 014h], 07d00h
hardware_0059540c_005956b3:
        MOV EBP, DWORD PTR [EDX + 4]
hardware_0059540c_005956b6:
        MOV ESI, DWORD PTR [EBP]
hardware_0059540c_005956b9:
        PUSH ECX
hardware_0059540c_005956ba:
        PUSH 4
hardware_0059540c_005956bc:
        PUSH EBP
hardware_0059540c_005956bd:
        CALL DWORD PTR [ESI + 018h]
hardware_0059540c_005956c0:
        TEST EAX, EAX
hardware_0059540c_005956c2:
        JL hardware_0059540c_005956d1
hardware_0059540c_005956c4:
        MOV EAX, 1
hardware_0059540c_005956c9:
        ADD ESP, 018h
hardware_0059540c_005956cc:
        POP EBP
hardware_0059540c_005956cd:
        POP ESI
hardware_0059540c_005956ce:
        RET 8
hardware_0059540c_005956d1:
        MOV ECX, EAX
hardware_0059540c_005956d3:
        CALL hardwareDiscardError
hardware_0059540c_005956d8:
        XOR EAX, EAX
hardware_0059540c_005956da:
        ADD ESP, 018h
hardware_0059540c_005956dd:
        POP EBP
hardware_0059540c_005956de:
        POP ESI
hardware_0059540c_005956df:
        RET 8
    }
}
__declspec(naked) void hardwareNative005956e4() {
    __asm {
hardware_005956e4_005956e4:
        PUSH EDI
hardware_005956e4_005956e5:
        PUSH ESI
hardware_005956e4_005956e6:
        PUSH EBP
hardware_005956e4_005956e7:
        PUSH EBX
hardware_005956e4_005956e8:
        SUB ESP, 010h
hardware_005956e4_005956eb:
        MOV EBP, ECX
hardware_005956e4_005956ed:
        MOV ECX, EBP
hardware_005956e4_005956ef:
        CALL hardwareNative005928c0
hardware_005956e4_005956f4:
        MOVZX EBX, BYTE PTR [EBP + 028h]
hardware_005956e4_005956f8:
        MOV EAX, DWORD PTR [EBP]
hardware_005956e4_005956fb:
        MOV ECX, EBP
hardware_005956e4_005956fd:
        PUSH 0
hardware_005956e4_005956ff:
        CALL DWORD PTR [EAX]
hardware_005956e4_00595701:
        PUSH EAX
        MOV EAX,dword ptr [hardwareDirectInputCell]
        MOV EDX, DWORD PTR [EAX + 0]
        POP EAX
hardware_005956e4_00595707:
        LEA EAX, [EBP + 4]
hardware_005956e4_0059570a:
        MOV ESI, DWORD PTR [EDX]
hardware_005956e4_0059570c:
        PUSH 1
hardware_005956e4_0059570e:
        PUSH EAX
hardware_005956e4_0059570f:
        PUSH offset hardwareNative00595154
hardware_005956e4_00595714:
        PUSH 4
hardware_005956e4_00595716:
        PUSH EDX
hardware_005956e4_00595717:
        CALL DWORD PTR [ESI + 010h]
hardware_005956e4_0059571a:
        TEST EAX, EAX
hardware_005956e4_0059571c:
        JL hardware_005956e4_00595935
hardware_005956e4_00595722:
        CMP DWORD PTR [EBP + 8], 0
hardware_005956e4_00595726:
        JLE hardware_005956e4_00595739
hardware_005956e4_00595728:
        PUSH EAX
        MOV EAX,dword ptr [hardwarePresentCell]
        MOV BYTE PTR [EAX + 0], 1
        POP EAX
hardware_005956e4_0059572f:
        MOV EAX, DWORD PTR [EBP]
hardware_005956e4_00595732:
        MOV ECX, EBP
hardware_005956e4_00595734:
        PUSH EBX
hardware_005956e4_00595735:
        CALL DWORD PTR [EAX]
hardware_005956e4_00595737:
        JMP hardware_005956e4_00595745
hardware_005956e4_00595739:
        XOR EAX, EAX
hardware_005956e4_0059573b:
        PUSH EDX
        MOV EDX,dword ptr [hardwarePresentCell]
        MOV BYTE PTR [EDX + 0], AL
        POP EDX
hardware_005956e4_00595740:
        PUSH EDX
        MOV EDX,dword ptr [hardwareEnabledCell]
        MOV BYTE PTR [EDX + 0], AL
        POP EDX
hardware_005956e4_00595745:
        MOV EAX, DWORD PTR [EBP]
hardware_005956e4_00595748:
        MOV ECX, EBP
hardware_005956e4_0059574a:
        PUSH DWORD PTR [EBP + 024h]
hardware_005956e4_0059574d:
        CALL DWORD PTR [EAX + 020h]
hardware_005956e4_00595750:
        MOV EAX, DWORD PTR [EBP]
hardware_005956e4_00595753:
        MOV ECX, EBP
hardware_005956e4_00595755:
        CALL DWORD PTR [EAX + 4]
hardware_005956e4_00595758:
        LEA ESI, [EBP + 014h]
hardware_005956e4_0059575b:
        LEA EBX, [EBP + 02ch]
hardware_005956e4_0059575e:
        MOV EDI, DWORD PTR [EBP + 018h]
hardware_005956e4_00595761:
        LEA EDX, [EDI + 1]
hardware_005956e4_00595764:
        MOV EAX, DWORD PTR [EBP + 014h]
hardware_005956e4_00595767:
        CMP EDX, EAX
hardware_005956e4_00595769:
        JG hardware_005956e4_00595783
hardware_005956e4_0059576b:
        TEST EBX, EBX
hardware_005956e4_0059576d:
        JE hardware_005956e4_0059577e
hardware_005956e4_0059576f:
        ADD EDI, EDI
hardware_005956e4_00595771:
        ADD EDI, EDI
hardware_005956e4_00595773:
        ADD EDI, DWORD PTR [EBP + 01ch]
hardware_005956e4_00595776:
        MOV EAX, DWORD PTR [EBX]
hardware_005956e4_00595778:
        MOV DWORD PTR [EDI], EAX
hardware_005956e4_0059577a:
        MOV EDX, DWORD PTR [EBP + 018h]
hardware_005956e4_0059577d:
        INC EDX
hardware_005956e4_0059577e:
        MOV DWORD PTR [EBP + 018h], EDX
hardware_005956e4_00595781:
        JMP hardware_005956e4_005957e8
hardware_005956e4_00595783:
        JLE hardware_005956e4_0059579f
hardware_005956e4_00595785:
        ADD EDI, 8
hardware_005956e4_00595788:
        MOV EAX, 080000001h
hardware_005956e4_0059578d:
        IMUL EDI
hardware_005956e4_0059578f:
        ADD EDX, EDI
hardware_005956e4_00595791:
        SAR EDX, 2
hardware_005956e4_00595794:
        SAR EDI, 01fh
hardware_005956e4_00595797:
        SUB EDX, EDI
hardware_005956e4_00595799:
        ADD EDX, EDX
hardware_005956e4_0059579b:
        ADD EDX, EDX
hardware_005956e4_0059579d:
        ADD EDX, EDX
hardware_005956e4_0059579f:
        MOV ECX, DWORD PTR [EBP + 020h]
hardware_005956e4_005957a2:
        ADD EDX, EDX
hardware_005956e4_005957a4:
        ADD EDX, EDX
hardware_005956e4_005957a6:
        MOV DWORD PTR [ESP + 4], ECX
hardware_005956e4_005957aa:
        MOV EAX, DWORD PTR [ECX]
hardware_005956e4_005957ac:
        PUSH EDX
hardware_005956e4_005957ad:
        PUSH DWORD PTR [EBP + 01ch]
hardware_005956e4_005957b0:
        CALL DWORD PTR [EAX + 020h]
hardware_005956e4_005957b3:
        MOV EDI, EAX
hardware_005956e4_005957b5:
        MOV ECX, DWORD PTR [ESP + 4]
hardware_005956e4_005957b9:
        MOV EAX, DWORD PTR [ECX]
hardware_005956e4_005957bb:
        PUSH EDI
hardware_005956e4_005957bc:
        CALL DWORD PTR [EAX + 8]
hardware_005956e4_005957bf:
        TEST EDI, EDI
hardware_005956e4_005957c1:
        JE hardware_005956e4_00595915
hardware_005956e4_005957c7:
        SHR EAX, 2
hardware_005956e4_005957ca:
        MOV EDX, DWORD PTR [EBP + 018h]
hardware_005956e4_005957cd:
        TEST EBX, EBX
hardware_005956e4_005957cf:
        MOV DWORD PTR [EBP + 014h], EAX
hardware_005956e4_005957d2:
        MOV DWORD PTR [EBP + 01ch], EDI
hardware_005956e4_005957d5:
        JE hardware_005956e4_005957e4
hardware_005956e4_005957d7:
        ADD EDX, EDX
hardware_005956e4_005957d9:
        ADD EDX, EDX
hardware_005956e4_005957db:
        ADD EDX, EDI
hardware_005956e4_005957dd:
        MOV EAX, DWORD PTR [EBX]
hardware_005956e4_005957df:
        MOV DWORD PTR [EDX], EAX
hardware_005956e4_005957e1:
        MOV EDX, DWORD PTR [EBP + 018h]
hardware_005956e4_005957e4:
        INC EDX
hardware_005956e4_005957e5:
        MOV DWORD PTR [EBP + 018h], EDX
hardware_005956e4_005957e8:
        XOR EBX, EBX
hardware_005956e4_005957ea:
        CMP DWORD PTR [EBP + 8], 0
hardware_005956e4_005957ee:
        JLE hardware_005956e4_00595890
hardware_005956e4_005957f4:
        MOV DWORD PTR [ESP], ESI
hardware_005956e4_005957f7:
        MOV EAX, DWORD PTR [EBP + 0ch]
hardware_005956e4_005957fa:
        MOV EDX, DWORD PTR [EAX + EBX*4]
hardware_005956e4_005957fd:
        MOV ESI, DWORD PTR [EDX + 064h]
hardware_005956e4_00595800:
        MOV DWORD PTR [ESP + 0ch], ESI
hardware_005956e4_00595804:
        MOV ESI, DWORD PTR [EBP + 018h]
hardware_005956e4_00595807:
        LEA EDX, [ESI + 1]
hardware_005956e4_0059580a:
        MOV EAX, DWORD PTR [EBP + 014h]
hardware_005956e4_0059580d:
        CMP EDX, EAX
hardware_005956e4_0059580f:
        JG hardware_005956e4_00595827
hardware_005956e4_00595811:
        ADD ESI, ESI
hardware_005956e4_00595813:
        ADD ESI, ESI
hardware_005956e4_00595815:
        ADD ESI, DWORD PTR [EBP + 01ch]
hardware_005956e4_00595818:
        MOV EAX, DWORD PTR [ESP + 0ch]
hardware_005956e4_0059581c:
        MOV DWORD PTR [ESI], EAX
hardware_005956e4_0059581e:
        MOV EDX, DWORD PTR [EBP + 018h]
hardware_005956e4_00595821:
        INC EDX
hardware_005956e4_00595822:
        MOV DWORD PTR [EBP + 018h], EDX
hardware_005956e4_00595825:
        JMP hardware_005956e4_00595886
hardware_005956e4_00595827:
        JLE hardware_005956e4_00595843
hardware_005956e4_00595829:
        ADD ESI, 8
hardware_005956e4_0059582c:
        MOV EAX, 080000001h
hardware_005956e4_00595831:
        IMUL ESI
hardware_005956e4_00595833:
        ADD EDX, ESI
hardware_005956e4_00595835:
        SAR EDX, 2
hardware_005956e4_00595838:
        SAR ESI, 01fh
hardware_005956e4_0059583b:
        SUB EDX, ESI
hardware_005956e4_0059583d:
        ADD EDX, EDX
hardware_005956e4_0059583f:
        ADD EDX, EDX
hardware_005956e4_00595841:
        ADD EDX, EDX
hardware_005956e4_00595843:
        MOV EDI, DWORD PTR [EBP + 020h]
hardware_005956e4_00595846:
        ADD EDX, EDX
hardware_005956e4_00595848:
        ADD EDX, EDX
hardware_005956e4_0059584a:
        MOV EAX, DWORD PTR [EDI]
hardware_005956e4_0059584c:
        MOV ECX, EDI
hardware_005956e4_0059584e:
        PUSH EDX
hardware_005956e4_0059584f:
        PUSH DWORD PTR [EBP + 01ch]
hardware_005956e4_00595852:
        CALL DWORD PTR [EAX + 020h]
hardware_005956e4_00595855:
        MOV ESI, EAX
hardware_005956e4_00595857:
        MOV EDX, DWORD PTR [EDI]
hardware_005956e4_00595859:
        MOV ECX, EDI
hardware_005956e4_0059585b:
        PUSH ESI
hardware_005956e4_0059585c:
        CALL DWORD PTR [EDX + 8]
hardware_005956e4_0059585f:
        TEST ESI, ESI
hardware_005956e4_00595861:
        JE hardware_005956e4_005958ef
hardware_005956e4_00595867:
        SHR EAX, 2
hardware_005956e4_0059586a:
        MOV EDX, DWORD PTR [EBP + 018h]
hardware_005956e4_0059586d:
        MOV DWORD PTR [EBP + 014h], EAX
hardware_005956e4_00595870:
        MOV DWORD PTR [EBP + 01ch], ESI
hardware_005956e4_00595873:
        ADD EDX, EDX
hardware_005956e4_00595875:
        ADD EDX, EDX
hardware_005956e4_00595877:
        ADD EDX, ESI
hardware_005956e4_00595879:
        MOV EAX, DWORD PTR [ESP + 0ch]
hardware_005956e4_0059587d:
        MOV DWORD PTR [EDX], EAX
hardware_005956e4_0059587f:
        MOV EDX, DWORD PTR [EBP + 018h]
hardware_005956e4_00595882:
        INC EDX
hardware_005956e4_00595883:
        MOV DWORD PTR [EBP + 018h], EDX
hardware_005956e4_00595886:
        INC EBX
hardware_005956e4_00595887:
        CMP EBX, DWORD PTR [EBP + 8]
hardware_005956e4_0059588a:
        JL hardware_005956e4_005957f7
hardware_005956e4_00595890:
        CMP DWORD PTR [EBP + 034h], 0
hardware_005956e4_00595894:
        JE hardware_005956e4_005958c7
hardware_005956e4_00595896:
        MOV DWORD PTR [EBP + 030h], 1
hardware_005956e4_0059589d:
        PUSH DWORD PTR [EBP + 02ch]
hardware_005956e4_005958a0:
        CALL DWORD PTR [hardwareImportSetEvent]
hardware_005956e4_005958a6:
        XOR EBX, EBX
hardware_005956e4_005958a8:
        CMP DWORD PTR [EBP + 8], 0
hardware_005956e4_005958ac:
        JLE hardware_005956e4_005958bf
hardware_005956e4_005958ae:
        MOV EAX, DWORD PTR [EBP + 0ch]
hardware_005956e4_005958b1:
        MOV ECX, DWORD PTR [EAX + EBX*4]
hardware_005956e4_005958b4:
        CALL hardwareNative00593db8
hardware_005956e4_005958b9:
        INC EBX
hardware_005956e4_005958ba:
        CMP EBX, DWORD PTR [EBP + 8]
hardware_005956e4_005958bd:
        JL hardware_005956e4_005958ae
hardware_005956e4_005958bf:
        ADD ESP, 010h
hardware_005956e4_005958c2:
        POP EBX
hardware_005956e4_005958c3:
        POP EBP
hardware_005956e4_005958c4:
        POP ESI
hardware_005956e4_005958c5:
        POP EDI
hardware_005956e4_005958c6:
        RET
hardware_005956e4_005958c7:
        PUSH DWORD PTR [EBP + 02ch]
hardware_005956e4_005958ca:
        CALL DWORD PTR [hardwareImportResetEvent]
hardware_005956e4_005958d0:
        XOR EDX, EDX
hardware_005956e4_005958d2:
        LEA EAX, [ESP + 8]
hardware_005956e4_005958d6:
        PUSH EAX
hardware_005956e4_005958d7:
        PUSH EDX
hardware_005956e4_005958d8:
        PUSH EBP
hardware_005956e4_005958d9:
        PUSH offset hardwareWorkerEntry
hardware_005956e4_005958de:
        PUSH 04000h
hardware_005956e4_005958e3:
        PUSH EDX
hardware_005956e4_005958e4:
        CALL DWORD PTR [hardwareImportCreateThread]
hardware_005956e4_005958ea:
        MOV DWORD PTR [EBP + 034h], EAX
hardware_005956e4_005958ed:
        JMP hardware_005956e4_00595896
hardware_005956e4_005958ef:
        LEA ECX, [EBP + 01ch]
hardware_005956e4_005958f2:
        LEA ESI, [EBP + 018h]
hardware_005956e4_005958f5:
        LEA EAX, [ESP + 0ch]
hardware_005956e4_005958f9:
        PUSH 8
hardware_005956e4_005958fb:
        PUSH EAX
hardware_005956e4_005958fc:
        PUSH 4
hardware_005956e4_005958fe:
        PUSH 1
hardware_005956e4_00595900:
        PUSH DWORD PTR [EBP + 018h]
hardware_005956e4_00595903:
        PUSH DWORD PTR [EBP + 020h]
hardware_005956e4_00595906:
        PUSH ESI
hardware_005956e4_00595907:
        MOV EDX, DWORD PTR [ESP + 01ch]
hardware_005956e4_0059590b:
        CALL hardwareInsertArray
hardware_005956e4_00595910:
        JMP hardware_005956e4_00595886
hardware_005956e4_00595915:
        LEA ECX, [EBP + 01ch]
hardware_005956e4_00595918:
        LEA EAX, [EBP + 018h]
hardware_005956e4_0059591b:
        PUSH 8
hardware_005956e4_0059591d:
        MOV EDX, ESI
hardware_005956e4_0059591f:
        PUSH EBX
hardware_005956e4_00595920:
        PUSH 4
hardware_005956e4_00595922:
        PUSH 1
hardware_005956e4_00595924:
        PUSH DWORD PTR [EBP + 018h]
hardware_005956e4_00595927:
        PUSH DWORD PTR [EBP + 020h]
hardware_005956e4_0059592a:
        PUSH EAX
hardware_005956e4_0059592b:
        CALL hardwareInsertArray
hardware_005956e4_00595930:
        JMP hardware_005956e4_005957e8
hardware_005956e4_00595935:
        MOV ECX, EAX
hardware_005956e4_00595937:
        CALL hardwareDiscardError
hardware_005956e4_0059593c:
        ADD ESP, 010h
hardware_005956e4_0059593f:
        POP EBX
hardware_005956e4_00595940:
        POP EBP
hardware_005956e4_00595941:
        POP ESI
hardware_005956e4_00595942:
        POP EDI
hardware_005956e4_00595943:
        RET
    }
}
__declspec(naked) void hardwareNative00595944() {
    __asm {
hardware_00595944_00595944:
        PUSH EBP
hardware_00595944_00595945:
        MOV EBP, ECX
hardware_00595944_00595947:
        MOV ECX, DWORD PTR [EBP + 4]
hardware_00595944_0059594a:
        TEST ECX, ECX
hardware_00595944_0059594c:
        JE hardware_00595944_0059596f
hardware_00595944_0059594e:
        CMP DWORD PTR [EBP], 0
hardware_00595944_00595952:
        JE hardware_00595944_0059596f
hardware_00595944_00595954:
        PUSH DWORD PTR [ESP + 8]
hardware_00595944_00595958:
        CALL hardwareNative00594238
hardware_00595944_0059595d:
        MOV EAX, DWORD PTR [EBP]
hardware_00595944_00595960:
        MOV EDX, DWORD PTR [EAX]
hardware_00595944_00595962:
        PUSH EAX
hardware_00595944_00595963:
        CALL DWORD PTR [EDX + 02ch]
hardware_00595944_00595966:
        MOV EAX, DWORD PTR [EBP]
hardware_00595944_00595969:
        MOV EDX, DWORD PTR [EAX]
hardware_00595944_0059596b:
        PUSH EAX
hardware_00595944_0059596c:
        CALL DWORD PTR [EDX + 8]
hardware_00595944_0059596f:
        XOR EAX, EAX
hardware_00595944_00595971:
        MOV DWORD PTR [EBP + 4], EAX
hardware_00595944_00595974:
        MOV DWORD PTR [EBP], EAX
hardware_00595944_00595977:
        ADD EBP, 0ch
hardware_00595944_0059597a:
        MOV DWORD PTR [EBP], EAX
hardware_00595944_0059597d:
        MOV DWORD PTR [EBP + 4], EAX
hardware_00595944_00595980:
        POP EBP
hardware_00595944_00595981:
        RET 4
    }
}
__declspec(naked) void hardwareNative00595984() {
    __asm {
hardware_00595984_00595984:
        ADD ECX, 4
hardware_00595984_00595987:
        CALL hardwareNative00595990
hardware_00595984_0059598c:
        RET
    }
}
__declspec(naked) void hardwareNative00595990() {
    __asm {
hardware_00595990_00595990:
        MOV EAX, DWORD PTR [ECX]
hardware_00595990_00595992:
        TEST EAX, EAX
hardware_00595990_00595994:
        JE hardware_00595990_005959a7
hardware_00595990_00595996:
        MOV EDX, DWORD PTR [EAX]
hardware_00595990_00595998:
        PUSH EAX
hardware_00595990_00595999:
        CALL DWORD PTR [EDX + 028h]
hardware_00595990_0059599c:
        TEST EAX, EAX
hardware_00595990_0059599e:
        JGE hardware_00595990_005959a7
hardware_00595990_005959a0:
        MOV ECX, EAX
hardware_00595990_005959a2:
        CALL hardwareDiscardError
hardware_00595990_005959a7:
        RET
    }
}
__declspec(naked) void hardwareNative005959a8() {
    __asm {
hardware_005959a8_005959a8:
        PUSH EDI
hardware_005959a8_005959a9:
        PUSH ESI
hardware_005959a8_005959aa:
        PUSH EBP
hardware_005959a8_005959ab:
        PUSH EBX
hardware_005959a8_005959ac:
        MOV ESI, ECX
hardware_005959a8_005959ae:
        MOV EBP, DWORD PTR [ESP + 014h]
hardware_005959a8_005959b2:
        MOVZX EBX, BYTE PTR [ESP + 018h]
hardware_005959a8_005959b7:
        MOV EDI, DWORD PTR [ESI]
hardware_005959a8_005959b9:
        TEST EDI, EDI
hardware_005959a8_005959bb:
        JE hardware_005959a8_00595a02
hardware_005959a8_005959bd:
        TEST EBP, EBP
hardware_005959a8_005959bf:
        JLE hardware_005959a8_00595a0b
hardware_005959a8_005959c1:
        MOV ECX, EBP
hardware_005959a8_005959c3:
        TEST EBX, EBX
hardware_005959a8_005959c5:
        JE hardware_005959a8_005959ce
hardware_005959a8_005959c7:
        MOV EAX, 1
hardware_005959a8_005959cc:
        JMP hardware_005959a8_005959d0
hardware_005959a8_005959ce:
        XOR EAX, EAX
hardware_005959a8_005959d0:
        MOV EDX, DWORD PTR [EDI]
hardware_005959a8_005959d2:
        PUSH EAX
hardware_005959a8_005959d3:
        PUSH ECX
hardware_005959a8_005959d4:
        PUSH EDI
hardware_005959a8_005959d5:
        CALL DWORD PTR [EDX + 01ch]
hardware_005959a8_005959d8:
        TEST EAX, EAX
hardware_005959a8_005959da:
        JL hardware_005959a8_005959fb
hardware_005959a8_005959dc:
        TEST EBP, EBP
hardware_005959a8_005959de:
        MOV EDX, 0
hardware_005959a8_005959e3:
        MOV EAX, 1
hardware_005959a8_005959e8:
        SETE DL
hardware_005959a8_005959eb:
        MOV BYTE PTR [ESI + 011h], DL
hardware_005959a8_005959ee:
        MOV DWORD PTR [ESI + 0ch], EBP
hardware_005959a8_005959f1:
        MOV BYTE PTR [ESI + 010h], BL
hardware_005959a8_005959f4:
        POP EBX
hardware_005959a8_005959f5:
        POP EBP
hardware_005959a8_005959f6:
        POP ESI
hardware_005959a8_005959f7:
        POP EDI
hardware_005959a8_005959f8:
        RET 8
hardware_005959a8_005959fb:
        MOV ECX, EAX
hardware_005959a8_005959fd:
        CALL hardwareDiscardError
hardware_005959a8_00595a02:
        XOR EAX, EAX
hardware_005959a8_00595a04:
        POP EBX
hardware_005959a8_00595a05:
        POP EBP
hardware_005959a8_00595a06:
        POP ESI
hardware_005959a8_00595a07:
        POP EDI
hardware_005959a8_00595a08:
        RET 8
hardware_005959a8_00595a0b:
        MOV ECX, 0ffffffffh
hardware_005959a8_00595a10:
        JMP hardware_005959a8_005959c3
    }
}
__declspec(naked) void hardwareNative00595a14() {
    __asm {
hardware_00595a14_00595a14:
        ADD ECX, 4
hardware_00595a14_00595a17:
        CALL hardwareNative00595a20
hardware_00595a14_00595a1c:
        RET
    }
}
__declspec(naked) void hardwareNative00595a20() {
    __asm {
hardware_00595a20_00595a20:
        PUSH ESI
hardware_00595a20_00595a21:
        MOV EDX, DWORD PTR [ECX]
hardware_00595a20_00595a23:
        TEST EDX, EDX
hardware_00595a20_00595a25:
        JE hardware_00595a20_00595a4a
hardware_00595a20_00595a27:
        MOV ECX, DWORD PTR [EDX]
hardware_00595a20_00595a29:
        LEA EAX, [ESP]
hardware_00595a20_00595a2c:
        PUSH EAX
hardware_00595a20_00595a2d:
        PUSH EDX
hardware_00595a20_00595a2e:
        CALL DWORD PTR [ECX + 024h]
hardware_00595a20_00595a31:
        TEST EAX, EAX
hardware_00595a20_00595a33:
        JL hardware_00595a20_00595a43
hardware_00595a20_00595a35:
        TEST BYTE PTR [ESP], 3
hardware_00595a20_00595a39:
        MOV EAX, 0
hardware_00595a20_00595a3e:
        SETNE AL
hardware_00595a20_00595a41:
        POP ECX
hardware_00595a20_00595a42:
        RET
hardware_00595a20_00595a43:
        MOV ECX, EAX
hardware_00595a20_00595a45:
        CALL hardwareDiscardError
hardware_00595a20_00595a4a:
        XOR EAX, EAX
hardware_00595a20_00595a4c:
        POP ECX
hardware_00595a20_00595a4d:
        RET
    }
}
__declspec(naked) void hardwareNative00595a50() {
    __asm {
hardware_00595a50_00595a50:
        MOVZX EAX, BYTE PTR [ECX + 011h]
hardware_00595a50_00595a54:
        TEST EAX, EAX
hardware_00595a50_00595a56:
        JE hardware_00595a50_00595a65
hardware_00595a50_00595a58:
        MOVZX EAX, BYTE PTR [ECX + 010h]
hardware_00595a50_00595a5c:
        PUSH EAX
hardware_00595a50_00595a5d:
        PUSH DWORD PTR [ECX + 0ch]
hardware_00595a50_00595a60:
        CALL hardwareNative005959a8
hardware_00595a50_00595a65:
        RET
    }
}
__declspec(naked) void hardwareNative00595a68() {
    __asm {
hardware_00595a68_00595a68:
        PUSH EBP
hardware_00595a68_00595a69:
        SUB ESP, 04ch
hardware_00595a68_00595a6c:
        MOV EBP, ECX
hardware_00595a68_00595a6e:
        CMP DWORD PTR [EBP], 0
hardware_00595a68_00595a72:
        JE hardware_00595a68_00595b28
hardware_00595a68_00595a78:
        XOR EDX, EDX
hardware_00595a68_00595a7a:
        MOV DWORD PTR [ESP + 03ch], EDX
hardware_00595a68_00595a7e:
        FLD DWORD PTR [hardwareData009008d0]
hardware_00595a68_00595a84:
        FMUL DWORD PTR [ESP + 054h]
hardware_00595a68_00595a88:
        FDIV DWORD PTR [hardwareData009008d4]
hardware_00595a68_00595a8e:
        FMUL DWORD PTR [hardwareData009008d8]
hardware_00595a68_00595a94:
        FNSTCW WORD PTR [ESP + 040h]
hardware_00595a68_00595a98:
        MOVZX EAX, WORD PTR [ESP + 040h]
hardware_00595a68_00595a9d:
        OR EAX, 0c00h
hardware_00595a68_00595aa2:
        MOV DWORD PTR [ESP + 048h], EAX
hardware_00595a68_00595aa6:
        FLDCW WORD PTR [ESP + 048h]
hardware_00595a68_00595aaa:
        FISTP DWORD PTR [ESP + 038h]
hardware_00595a68_00595aae:
        FLDCW WORD PTR [ESP + 040h]
hardware_00595a68_00595ab2:
        MOV DWORD PTR [ESP], EDX
hardware_00595a68_00595ab5:
        MOV DWORD PTR [ESP + 4], EDX
hardware_00595a68_00595ab9:
        MOV DWORD PTR [ESP + 8], EDX
hardware_00595a68_00595abd:
        MOV DWORD PTR [ESP + 0ch], EDX
hardware_00595a68_00595ac1:
        MOV DWORD PTR [ESP + 010h], EDX
hardware_00595a68_00595ac5:
        MOV DWORD PTR [ESP + 014h], EDX
hardware_00595a68_00595ac9:
        MOV DWORD PTR [ESP + 018h], EDX
hardware_00595a68_00595acd:
        MOV DWORD PTR [ESP + 01ch], EDX
hardware_00595a68_00595ad1:
        MOV DWORD PTR [ESP + 020h], EDX
hardware_00595a68_00595ad5:
        MOV DWORD PTR [ESP + 024h], EDX
hardware_00595a68_00595ad9:
        MOV DWORD PTR [ESP + 028h], EDX
hardware_00595a68_00595add:
        MOV DWORD PTR [ESP + 02ch], EDX
hardware_00595a68_00595ae1:
        MOV DWORD PTR [ESP + 030h], EDX
hardware_00595a68_00595ae5:
        MOV DWORD PTR [ESP + 034h], EDX
hardware_00595a68_00595ae9:
        MOV DWORD PTR [ESP], 038h
hardware_00595a68_00595af0:
        LEA EAX, [ESP + 038h]
hardware_00595a68_00595af4:
        LEA EDX, [ESP]
hardware_00595a68_00595af7:
        MOV DWORD PTR [ESP + 4], 020h
hardware_00595a68_00595aff:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00595a68_00595b03:
        MOV EAX, DWORD PTR [EBP]
hardware_00595a68_00595b06:
        MOV ECX, DWORD PTR [EAX]
hardware_00595a68_00595b08:
        PUSH 040h
hardware_00595a68_00595b0a:
        PUSH EDX
hardware_00595a68_00595b0b:
        PUSH EAX
hardware_00595a68_00595b0c:
        CALL DWORD PTR [ECX + 018h]
hardware_00595a68_00595b0f:
        TEST EAX, EAX
hardware_00595a68_00595b11:
        JGE hardware_00595a68_00595b28
hardware_00595a68_00595b13:
        CMP EAX, 08007001eh
hardware_00595a68_00595b18:
        JE hardware_00595a68_00595b2f
hardware_00595a68_00595b1a:
        CMP EAX, 08007000ch
hardware_00595a68_00595b1f:
        JE hardware_00595a68_00595b2f
hardware_00595a68_00595b21:
        MOV ECX, EAX
hardware_00595a68_00595b23:
        CALL hardwareDiscardError
hardware_00595a68_00595b28:
        ADD ESP, 04ch
hardware_00595a68_00595b2b:
        POP EBP
hardware_00595a68_00595b2c:
        RET 4
hardware_00595a68_00595b2f:
        MOV ECX, DWORD PTR [EBP + 4]
hardware_00595a68_00595b32:
        CALL hardwareNative00593ce4
hardware_00595a68_00595b37:
        MOV EDX, DWORD PTR [EBP]
hardware_00595a68_00595b3a:
        MOV ECX, DWORD PTR [EDX]
hardware_00595a68_00595b3c:
        LEA EAX, [ESP]
hardware_00595a68_00595b3f:
        PUSH 040h
hardware_00595a68_00595b41:
        PUSH EAX
hardware_00595a68_00595b42:
        PUSH EDX
hardware_00595a68_00595b43:
        CALL DWORD PTR [ECX + 018h]
hardware_00595a68_00595b46:
        JMP hardware_00595a68_00595b21
    }
}
__declspec(naked) void hardwareNative00595b48() {
    __asm {
hardware_00595b48_00595b48:
        PUSH EBX
hardware_00595b48_00595b49:
        SUB ESP, 054h
hardware_00595b48_00595b4c:
        MOV EBX, ECX
hardware_00595b48_00595b4e:
        CMP DWORD PTR [EBX], 0
hardware_00595b48_00595b51:
        JE hardware_00595b48_00595c62
hardware_00595b48_00595b57:
        FLD DWORD PTR [hardwareData009008dc]
hardware_00595b48_00595b5d:
        FLD DWORD PTR [hardwareData009008e0]
hardware_00595b48_00595b63:
        FLD DWORD PTR [hardwareData009008e4]
hardware_00595b48_00595b69:
        FLD DWORD PTR [ESP + 05ch]
hardware_00595b48_00595b6d:
        FMUL st(0), ST(3)
hardware_00595b48_00595b6f:
        FDIV st(0), ST(2)
hardware_00595b48_00595b71:
        FMUL st(0), ST(1)
hardware_00595b48_00595b73:
        FNSTCW WORD PTR [ESP + 044h]
hardware_00595b48_00595b77:
        MOVZX EAX, WORD PTR [ESP + 044h]
hardware_00595b48_00595b7c:
        OR EAX, 0c00h
hardware_00595b48_00595b81:
        MOV DWORD PTR [ESP + 04ch], EAX
hardware_00595b48_00595b85:
        FLDCW WORD PTR [ESP + 04ch]
hardware_00595b48_00595b89:
        FISTP DWORD PTR [ESP + 038h]
hardware_00595b48_00595b8d:
        FLDCW WORD PTR [ESP + 044h]
hardware_00595b48_00595b91:
        FLD DWORD PTR [ESP + 060h]
hardware_00595b48_00595b95:
        FMUL st(0), ST(3)
hardware_00595b48_00595b97:
        FDIV st(0), ST(2)
hardware_00595b48_00595b99:
        FMUL st(0), ST(1)
hardware_00595b48_00595b9b:
        FNSTCW WORD PTR [ESP + 044h]
hardware_00595b48_00595b9f:
        MOVZX EAX, WORD PTR [ESP + 044h]
hardware_00595b48_00595ba4:
        OR EAX, 0c00h
hardware_00595b48_00595ba9:
        MOV DWORD PTR [ESP + 04ch], EAX
hardware_00595b48_00595bad:
        FLDCW WORD PTR [ESP + 04ch]
hardware_00595b48_00595bb1:
        FISTP DWORD PTR [ESP + 03ch]
hardware_00595b48_00595bb5:
        FLDCW WORD PTR [ESP + 044h]
hardware_00595b48_00595bb9:
        FLD DWORD PTR [ESP + 064h]
hardware_00595b48_00595bbd:
        FMULP ST(3), ST(0)
hardware_00595b48_00595bbf:
        FXCH ST(1)
hardware_00595b48_00595bc1:
        FDIVP ST(2), ST(0)
hardware_00595b48_00595bc3:
        FMULP ST(1), ST(0)
hardware_00595b48_00595bc5:
        FNSTCW WORD PTR [ESP + 044h]
hardware_00595b48_00595bc9:
        MOVZX EAX, WORD PTR [ESP + 044h]
hardware_00595b48_00595bce:
        OR EAX, 0c00h
hardware_00595b48_00595bd3:
        MOV DWORD PTR [ESP + 04ch], EAX
hardware_00595b48_00595bd7:
        FLDCW WORD PTR [ESP + 04ch]
hardware_00595b48_00595bdb:
        FISTP DWORD PTR [ESP + 040h]
hardware_00595b48_00595bdf:
        FLDCW WORD PTR [ESP + 044h]
hardware_00595b48_00595be3:
        XOR EAX, EAX
hardware_00595b48_00595be5:
        MOV DWORD PTR [ESP], EAX
hardware_00595b48_00595be8:
        MOV DWORD PTR [ESP + 4], EAX
hardware_00595b48_00595bec:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00595b48_00595bf0:
        MOV DWORD PTR [ESP + 0ch], EAX
hardware_00595b48_00595bf4:
        MOV DWORD PTR [ESP + 010h], EAX
hardware_00595b48_00595bf8:
        MOV DWORD PTR [ESP + 014h], EAX
hardware_00595b48_00595bfc:
        MOV DWORD PTR [ESP + 018h], EAX
hardware_00595b48_00595c00:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00595b48_00595c04:
        MOV DWORD PTR [ESP + 020h], EAX
hardware_00595b48_00595c08:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00595b48_00595c0c:
        MOV DWORD PTR [ESP + 028h], EAX
hardware_00595b48_00595c10:
        MOV DWORD PTR [ESP + 02ch], EAX
hardware_00595b48_00595c14:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00595b48_00595c18:
        MOV DWORD PTR [ESP + 034h], EAX
hardware_00595b48_00595c1c:
        MOV DWORD PTR [ESP + 050h], EBX
hardware_00595b48_00595c20:
        MOV EDX, 040h
hardware_00595b48_00595c25:
        LEA EAX, [ESP + 038h]
hardware_00595b48_00595c29:
        MOV DWORD PTR [ESP], 038h
hardware_00595b48_00595c30:
        MOV EBX, DWORD PTR [EBX]
hardware_00595b48_00595c32:
        LEA ECX, [ESP]
hardware_00595b48_00595c35:
        MOV DWORD PTR [ESP + 4], EDX
hardware_00595b48_00595c39:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00595b48_00595c3d:
        MOV EAX, DWORD PTR [EBX]
hardware_00595b48_00595c3f:
        PUSH EDX
hardware_00595b48_00595c40:
        PUSH ECX
hardware_00595b48_00595c41:
        PUSH EBX
hardware_00595b48_00595c42:
        MOV EBX, DWORD PTR [ESP + 05ch]
hardware_00595b48_00595c46:
        CALL DWORD PTR [EAX + 018h]
hardware_00595b48_00595c49:
        TEST EAX, EAX
hardware_00595b48_00595c4b:
        JGE hardware_00595b48_00595c62
hardware_00595b48_00595c4d:
        CMP EAX, 08007001eh
hardware_00595b48_00595c52:
        JE hardware_00595b48_00595c69
hardware_00595b48_00595c54:
        CMP EAX, 08007000ch
hardware_00595b48_00595c59:
        JE hardware_00595b48_00595c69
hardware_00595b48_00595c5b:
        MOV ECX, EAX
hardware_00595b48_00595c5d:
        CALL hardwareDiscardError
hardware_00595b48_00595c62:
        ADD ESP, 054h
hardware_00595b48_00595c65:
        POP EBX
hardware_00595b48_00595c66:
        RET 0ch
hardware_00595b48_00595c69:
        MOV ECX, DWORD PTR [EBX + 4]
hardware_00595b48_00595c6c:
        CALL hardwareNative00593ce4
hardware_00595b48_00595c71:
        MOV EDX, DWORD PTR [EBX]
hardware_00595b48_00595c73:
        MOV ECX, DWORD PTR [EDX]
hardware_00595b48_00595c75:
        LEA EAX, [ESP]
hardware_00595b48_00595c78:
        PUSH 040h
hardware_00595b48_00595c7a:
        PUSH EAX
hardware_00595b48_00595c7b:
        PUSH EDX
hardware_00595b48_00595c7c:
        CALL DWORD PTR [ECX + 018h]
hardware_00595b48_00595c7f:
        JMP hardware_00595b48_00595c5b
    }
}
__declspec(naked) void hardwareNative00595c84() {
    __asm {
hardware_00595c84_00595c84:
        PUSH EDI
hardware_00595c84_00595c85:
        SUB ESP, 050h
hardware_00595c84_00595c88:
        MOV EDI, ECX
hardware_00595c84_00595c8a:
        CMP DWORD PTR [EDI], 0
hardware_00595c84_00595c8d:
        JE hardware_00595c84_00595d70
hardware_00595c84_00595c93:
        FLD DWORD PTR [ESP + 058h]
hardware_00595c84_00595c97:
        FNSTCW WORD PTR [ESP + 044h]
hardware_00595c84_00595c9b:
        MOVZX EAX, WORD PTR [ESP + 044h]
hardware_00595c84_00595ca0:
        OR EAX, 0c00h
hardware_00595c84_00595ca5:
        MOV DWORD PTR [ESP + 04ch], EAX
hardware_00595c84_00595ca9:
        FLDCW WORD PTR [ESP + 04ch]
hardware_00595c84_00595cad:
        FISTP DWORD PTR [ESP + 038h]
hardware_00595c84_00595cb1:
        FLDCW WORD PTR [ESP + 044h]
hardware_00595c84_00595cb5:
        FLD DWORD PTR [ESP + 05ch]
hardware_00595c84_00595cb9:
        FNSTCW WORD PTR [ESP + 044h]
hardware_00595c84_00595cbd:
        MOVZX EAX, WORD PTR [ESP + 044h]
hardware_00595c84_00595cc2:
        OR EAX, 0c00h
hardware_00595c84_00595cc7:
        MOV DWORD PTR [ESP + 04ch], EAX
hardware_00595c84_00595ccb:
        FLDCW WORD PTR [ESP + 04ch]
hardware_00595c84_00595ccf:
        FISTP DWORD PTR [ESP + 03ch]
hardware_00595c84_00595cd3:
        FLDCW WORD PTR [ESP + 044h]
hardware_00595c84_00595cd7:
        FLD DWORD PTR [ESP + 060h]
hardware_00595c84_00595cdb:
        FNSTCW WORD PTR [ESP + 044h]
hardware_00595c84_00595cdf:
        MOVZX EAX, WORD PTR [ESP + 044h]
hardware_00595c84_00595ce4:
        OR EAX, 0c00h
hardware_00595c84_00595ce9:
        MOV DWORD PTR [ESP + 04ch], EAX
hardware_00595c84_00595ced:
        FLDCW WORD PTR [ESP + 04ch]
hardware_00595c84_00595cf1:
        FISTP DWORD PTR [ESP + 040h]
hardware_00595c84_00595cf5:
        FLDCW WORD PTR [ESP + 044h]
hardware_00595c84_00595cf9:
        XOR EAX, EAX
hardware_00595c84_00595cfb:
        MOV DWORD PTR [ESP], EAX
hardware_00595c84_00595cfe:
        MOV DWORD PTR [ESP + 4], EAX
hardware_00595c84_00595d02:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00595c84_00595d06:
        MOV DWORD PTR [ESP + 0ch], EAX
hardware_00595c84_00595d0a:
        MOV DWORD PTR [ESP + 010h], EAX
hardware_00595c84_00595d0e:
        MOV DWORD PTR [ESP + 014h], EAX
hardware_00595c84_00595d12:
        MOV DWORD PTR [ESP + 018h], EAX
hardware_00595c84_00595d16:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00595c84_00595d1a:
        MOV DWORD PTR [ESP + 020h], EAX
hardware_00595c84_00595d1e:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00595c84_00595d22:
        MOV DWORD PTR [ESP + 028h], EAX
hardware_00595c84_00595d26:
        MOV DWORD PTR [ESP + 02ch], EAX
hardware_00595c84_00595d2a:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00595c84_00595d2e:
        MOV DWORD PTR [ESP + 034h], EAX
hardware_00595c84_00595d32:
        MOV DWORD PTR [ESP], 038h
hardware_00595c84_00595d39:
        LEA EAX, [ESP + 038h]
hardware_00595c84_00595d3d:
        LEA EDX, [ESP]
hardware_00595c84_00595d40:
        MOV DWORD PTR [ESP + 4], 010h
hardware_00595c84_00595d48:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00595c84_00595d4c:
        MOV EAX, DWORD PTR [EDI]
hardware_00595c84_00595d4e:
        MOV ECX, DWORD PTR [EAX]
hardware_00595c84_00595d50:
        PUSH 040h
hardware_00595c84_00595d52:
        PUSH EDX
hardware_00595c84_00595d53:
        PUSH EAX
hardware_00595c84_00595d54:
        CALL DWORD PTR [ECX + 018h]
hardware_00595c84_00595d57:
        TEST EAX, EAX
hardware_00595c84_00595d59:
        JGE hardware_00595c84_00595d70
hardware_00595c84_00595d5b:
        CMP EAX, 08007001eh
hardware_00595c84_00595d60:
        JE hardware_00595c84_00595d77
hardware_00595c84_00595d62:
        CMP EAX, 08007000ch
hardware_00595c84_00595d67:
        JE hardware_00595c84_00595d77
hardware_00595c84_00595d69:
        MOV ECX, EAX
hardware_00595c84_00595d6b:
        CALL hardwareDiscardError
hardware_00595c84_00595d70:
        ADD ESP, 050h
hardware_00595c84_00595d73:
        POP EDI
hardware_00595c84_00595d74:
        RET 0ch
hardware_00595c84_00595d77:
        MOV ECX, DWORD PTR [EDI + 4]
hardware_00595c84_00595d7a:
        CALL hardwareNative00593ce4
hardware_00595c84_00595d7f:
        MOV EDX, DWORD PTR [EDI]
hardware_00595c84_00595d81:
        MOV ECX, DWORD PTR [EDX]
hardware_00595c84_00595d83:
        LEA EAX, [ESP]
hardware_00595c84_00595d86:
        PUSH 040h
hardware_00595c84_00595d88:
        PUSH EAX
hardware_00595c84_00595d89:
        PUSH EDX
hardware_00595c84_00595d8a:
        CALL DWORD PTR [ECX + 018h]
hardware_00595c84_00595d8d:
        JMP hardware_00595c84_00595d69
    }
}
__declspec(naked) void hardwareNative00595d90() {
    __asm {
hardware_00595d90_00595d90:
        MOV EAX, DWORD PTR [ECX + 0ch]
hardware_00595d90_00595d93:
        RET
    }
}
__declspec(naked) void hardwareNative00595d94() {
    __asm {
hardware_00595d94_00595d94:
        PUSH EBX
hardware_00595d94_00595d95:
        MOV EBX, ECX
hardware_00595d94_00595d97:
        LEA ECX, [EBX + 4]
hardware_00595d94_00595d9a:
        PUSH EBX
hardware_00595d94_00595d9b:
        CALL hardwareNative00595944
hardware_00595d94_00595da0:
        MOV ECX, EBX
hardware_00595d94_00595da2:
        CALL hardwareFreeAny
hardware_00595d94_00595da7:
        POP EBX
hardware_00595d94_00595da8:
        RET
    }
}
__declspec(naked) void hardwareNative00595dac() {
    __asm {
hardware_00595dac_00595dac:
        MOVZX EAX, BYTE PTR [ESP + 8]
hardware_00595dac_00595db1:
        ADD ECX, 4
hardware_00595dac_00595db4:
        PUSH EAX
hardware_00595dac_00595db5:
        PUSH DWORD PTR [ESP + 8]
hardware_00595dac_00595db9:
        CALL hardwareNative005959a8
hardware_00595dac_00595dbe:
        RET 8
    }
}
__declspec(naked) void hardwareNative00595dc4() {
    __asm {
hardware_00595dc4_00595dc4:
        PUSH EDI
hardware_00595dc4_00595dc5:
        PUSH EBP
hardware_00595dc4_00595dc6:
        MOV EBP, ECX
hardware_00595dc4_00595dc8:
        LEA EDI, [EBP + 4]
hardware_00595dc4_00595dcb:
        MOV ECX, EDI
hardware_00595dc4_00595dcd:
        CALL hardwareNative00595990
hardware_00595dc4_00595dd2:
        MOV EAX, DWORD PTR [EBP]
hardware_00595dc4_00595dd5:
        MOV ECX, EBP
hardware_00595dc4_00595dd7:
        CALL DWORD PTR [EAX + 014h]
hardware_00595dc4_00595dda:
        MOV ECX, EDI
hardware_00595dc4_00595ddc:
        CALL hardwareNative00595a50
hardware_00595dc4_00595de1:
        POP EBP
hardware_00595dc4_00595de2:
        POP EDI
hardware_00595dc4_00595de3:
        RET
    }
}
__declspec(naked) void hardwareNative00595de4() {
    __asm {
hardware_00595de4_00595de4:
        ADD ECX, 4
hardware_00595de4_00595de7:
        PUSH DWORD PTR [ESP + 4]
hardware_00595de4_00595deb:
        CALL hardwareNative00595a68
hardware_00595de4_00595df0:
        RET 4
    }
}
__declspec(naked) void hardwareNative00595df4() {
    __asm {
hardware_00595df4_00595df4:
        ADD ECX, 4
hardware_00595df4_00595df7:
        PUSH DWORD PTR [ESP + 0ch]
hardware_00595df4_00595dfb:
        PUSH DWORD PTR [ESP + 0ch]
hardware_00595df4_00595dff:
        PUSH DWORD PTR [ESP + 0ch]
hardware_00595df4_00595e03:
        CALL hardwareNative00595b48
hardware_00595df4_00595e08:
        RET 0ch
    }
}
__declspec(naked) void hardwareNative00595e0c() {
    __asm {
hardware_00595e0c_00595e0c:
        ADD ECX, 4
hardware_00595e0c_00595e0f:
        PUSH DWORD PTR [ESP + 0ch]
hardware_00595e0c_00595e13:
        PUSH DWORD PTR [ESP + 0ch]
hardware_00595e0c_00595e17:
        PUSH DWORD PTR [ESP + 0ch]
hardware_00595e0c_00595e1b:
        CALL hardwareNative00595c84
hardware_00595e0c_00595e20:
        RET 0ch
    }
}
__declspec(naked) void hardwareNative00595e24() {
    __asm {
hardware_00595e24_00595e24:
        PUSH EBX
hardware_00595e24_00595e25:
        MOV EBX, ECX
hardware_00595e24_00595e27:
        LEA ECX, [EBX + 4]
hardware_00595e24_00595e2a:
        MOV DWORD PTR [EBX], offset hardwareTable009dfee0
hardware_00595e24_00595e30:
        PUSH DWORD PTR [ESP + 8]
hardware_00595e24_00595e34:
        CALL hardwareNative00595e60
hardware_00595e24_00595e39:
        MOV DWORD PTR [EBX], offset hardwareTable009dff88
hardware_00595e24_00595e3f:
        XOR EDX, EDX
hardware_00595e24_00595e41:
        MOV EAX, EBX
hardware_00595e24_00595e43:
        MOV DWORD PTR [EBX + 018h], EDX
hardware_00595e24_00595e46:
        MOV DWORD PTR [EBX + 01ch], EDX
hardware_00595e24_00595e49:
        MOV DWORD PTR [EBX + 020h], EDX
hardware_00595e24_00595e4c:
        MOV DWORD PTR [EBX + 024h], EDX
hardware_00595e24_00595e4f:
        MOV DWORD PTR [EBX + 028h], EDX
hardware_00595e24_00595e52:
        MOV DWORD PTR [EBX + 02ch], 02710h
hardware_00595e24_00595e59:
        POP EBX
hardware_00595e24_00595e5a:
        RET 4
    }
}
__declspec(naked) void hardwareNative00595e60() {
    __asm {
hardware_00595e60_00595e60:
        MOV EAX, ECX
hardware_00595e60_00595e62:
        MOV EDX, DWORD PTR [ESP + 4]
hardware_00595e60_00595e66:
        LEA ECX, [EAX + 0ch]
hardware_00595e60_00595e69:
        MOV DWORD PTR [EAX + 4], EDX
hardware_00595e60_00595e6c:
        XOR EDX, EDX
hardware_00595e60_00595e6e:
        MOV DWORD PTR [EAX], EDX
hardware_00595e60_00595e70:
        MOV DWORD PTR [EAX + 8], EDX
hardware_00595e60_00595e73:
        MOV DWORD PTR [ECX], EDX
hardware_00595e60_00595e75:
        MOV DWORD PTR [ECX + 4], EDX
hardware_00595e60_00595e78:
        RET 4
    }
}
__declspec(naked) void hardwareNative00595e7c() {
    __asm {
hardware_00595e7c_00595e7c:
        PUSH EDI
hardware_00595e7c_00595e7d:
        PUSH EBP
hardware_00595e7c_00595e7e:
        SUB ESP, 048h
hardware_00595e7c_00595e81:
        MOV EBP, ECX
hardware_00595e7c_00595e83:
        MOV EAX, DWORD PTR [ESP + 054h]
hardware_00595e7c_00595e87:
        MOV EDX, DWORD PTR [ESP + 058h]
hardware_00595e7c_00595e8b:
        CMP EAX, 1
hardware_00595e7c_00595e8e:
        JE hardware_00595e7c_00595ffa
hardware_00595e7c_00595e94:
        CMP EAX, 2
hardware_00595e7c_00595e97:
        JE hardware_00595e7c_00595ef9
hardware_00595e7c_00595e99:
        CMP EAX, 3
hardware_00595e7c_00595e9c:
        JNE hardware_00595e7c_00595ec7
hardware_00595e7c_00595e9e:
        MOV EDI, DWORD PTR [hardwareData00900978]
hardware_00595e7c_00595ea4:
        MOV DWORD PTR [ESP], EDI
hardware_00595e7c_00595ea7:
        MOV EDI, DWORD PTR [hardwareData0090097c]
hardware_00595e7c_00595ead:
        MOV DWORD PTR [ESP + 4], EDI
hardware_00595e7c_00595eb1:
        MOV EDI, DWORD PTR [hardwareData00900980]
hardware_00595e7c_00595eb7:
        MOV DWORD PTR [ESP + 8], EDI
hardware_00595e7c_00595ebb:
        MOV EDI, DWORD PTR [hardwareData00900984]
hardware_00595e7c_00595ec1:
        MOV DWORD PTR [ESP + 0ch], EDI
hardware_00595e7c_00595ec5:
        JMP hardware_00595e7c_00595f20
hardware_00595e7c_00595ec7:
        CMP EAX, 4
hardware_00595e7c_00595eca:
        JNE hardware_00595e7c_00595ff0
hardware_00595e7c_00595ed0:
        MOV EDI, DWORD PTR [hardwareData00900998]
hardware_00595e7c_00595ed6:
        MOV DWORD PTR [ESP], EDI
hardware_00595e7c_00595ed9:
        MOV EDI, DWORD PTR [hardwareData0090099c]
hardware_00595e7c_00595edf:
        MOV DWORD PTR [ESP + 4], EDI
hardware_00595e7c_00595ee3:
        MOV EDI, DWORD PTR [hardwareData009009a0]
hardware_00595e7c_00595ee9:
        MOV DWORD PTR [ESP + 8], EDI
hardware_00595e7c_00595eed:
        MOV EDI, DWORD PTR [hardwareData009009a4]
hardware_00595e7c_00595ef3:
        MOV DWORD PTR [ESP + 0ch], EDI
hardware_00595e7c_00595ef7:
        JMP hardware_00595e7c_00595f20
hardware_00595e7c_00595ef9:
        MOV EDI, DWORD PTR [hardwareData00900988]
hardware_00595e7c_00595eff:
        MOV DWORD PTR [ESP], EDI
hardware_00595e7c_00595f02:
        MOV EDI, DWORD PTR [hardwareData0090098c]
hardware_00595e7c_00595f08:
        MOV DWORD PTR [ESP + 4], EDI
hardware_00595e7c_00595f0c:
        MOV EDI, DWORD PTR [hardwareData00900990]
hardware_00595e7c_00595f12:
        MOV DWORD PTR [ESP + 8], EDI
hardware_00595e7c_00595f16:
        MOV EDI, DWORD PTR [hardwareData00900994]
hardware_00595e7c_00595f1c:
        MOV DWORD PTR [ESP + 0ch], EDI
hardware_00595e7c_00595f20:
        MOV DWORD PTR [EBP + 0ch], EAX
hardware_00595e7c_00595f23:
        XOR EAX, EAX
hardware_00595e7c_00595f25:
        MOV DWORD PTR [ESP + 010h], EAX
hardware_00595e7c_00595f29:
        MOV DWORD PTR [ESP + 014h], EAX
hardware_00595e7c_00595f2d:
        MOV DWORD PTR [ESP + 018h], EAX
hardware_00595e7c_00595f31:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00595e7c_00595f35:
        MOV DWORD PTR [ESP + 020h], EAX
hardware_00595e7c_00595f39:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00595e7c_00595f3d:
        MOV DWORD PTR [ESP + 028h], EAX
hardware_00595e7c_00595f41:
        MOV DWORD PTR [ESP + 02ch], EAX
hardware_00595e7c_00595f45:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00595e7c_00595f49:
        MOV DWORD PTR [ESP + 034h], EAX
hardware_00595e7c_00595f4d:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_00595e7c_00595f51:
        MOV DWORD PTR [ESP + 03ch], EAX
hardware_00595e7c_00595f55:
        MOV DWORD PTR [ESP + 040h], EAX
hardware_00595e7c_00595f59:
        MOV DWORD PTR [ESP + 044h], EAX
hardware_00595e7c_00595f5d:
        MOV DWORD PTR [ESP + 010h], 038h
hardware_00595e7c_00595f65:
        MOV EDI, DWORD PTR [EDX]
hardware_00595e7c_00595f67:
        OR EDI, 2
hardware_00595e7c_00595f6a:
        MOV DWORD PTR [ESP + 014h], EDI
hardware_00595e7c_00595f6e:
        MOV EAX, DWORD PTR [EDX + 020h]
hardware_00595e7c_00595f71:
        XOR ECX, ECX
hardware_00595e7c_00595f73:
        MOV DWORD PTR [ESP + 018h], EAX
hardware_00595e7c_00595f77:
        MOV EAX, DWORD PTR [EDX + 4]
hardware_00595e7c_00595f7a:
        LEA EDI, [EBP + 4]
hardware_00595e7c_00595f7d:
        MOV DWORD PTR [ESP + 01ch], ECX
hardware_00595e7c_00595f81:
        MOV DWORD PTR [ESP + 020h], 02710h
hardware_00595e7c_00595f89:
        MOV DWORD PTR [ESP + 024h], 0ffffffffh
hardware_00595e7c_00595f91:
        MOV DWORD PTR [ESP + 028h], ECX
hardware_00595e7c_00595f95:
        MOV DWORD PTR [ESP + 02ch], EAX
hardware_00595e7c_00595f99:
        LEA EAX, [EDX + 8]
hardware_00595e7c_00595f9c:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00595e7c_00595fa0:
        LEA EAX, [EDX + 014h]
hardware_00595e7c_00595fa3:
        MOV DWORD PTR [ESP + 034h], EAX
hardware_00595e7c_00595fa7:
        LEA EAX, [EBP + 018h]
hardware_00595e7c_00595faa:
        MOV DWORD PTR [ESP + 038h], ECX
hardware_00595e7c_00595fae:
        MOV DWORD PTR [ESP + 03ch], 018h
hardware_00595e7c_00595fb6:
        MOV DWORD PTR [ESP + 040h], EAX
hardware_00595e7c_00595fba:
        MOV EAX, DWORD PTR [EBP + 8]
hardware_00595e7c_00595fbd:
        MOV EAX, DWORD PTR [EAX + 4]
hardware_00595e7c_00595fc0:
        MOV EDX, DWORD PTR [EAX]
hardware_00595e7c_00595fc2:
        PUSH ECX
hardware_00595e7c_00595fc3:
        PUSH EDI
hardware_00595e7c_00595fc4:
        LEA EDI, [ESP + 018h]
hardware_00595e7c_00595fc8:
        PUSH EDI
hardware_00595e7c_00595fc9:
        LEA EDI, [ESP + 0ch]
hardware_00595e7c_00595fcd:
        PUSH EDI
hardware_00595e7c_00595fce:
        PUSH EAX
hardware_00595e7c_00595fcf:
        CALL DWORD PTR [EDX + 048h]
hardware_00595e7c_00595fd2:
        CMP DWORD PTR [EBP + 4], 0
hardware_00595e7c_00595fd6:
        JE hardware_00595e7c_00595fe9
hardware_00595e7c_00595fd8:
        TEST EAX, EAX
hardware_00595e7c_00595fda:
        JL hardware_00595e7c_00595fe9
hardware_00595e7c_00595fdc:
        MOV EAX, 1
hardware_00595e7c_00595fe1:
        ADD ESP, 048h
hardware_00595e7c_00595fe4:
        POP EBP
hardware_00595e7c_00595fe5:
        POP EDI
hardware_00595e7c_00595fe6:
        RET 8
hardware_00595e7c_00595fe9:
        MOV ECX, EAX
hardware_00595e7c_00595feb:
        CALL hardwareDiscardError
hardware_00595e7c_00595ff0:
        XOR EAX, EAX
hardware_00595e7c_00595ff2:
        ADD ESP, 048h
hardware_00595e7c_00595ff5:
        POP EBP
hardware_00595e7c_00595ff6:
        POP EDI
hardware_00595e7c_00595ff7:
        RET 8
hardware_00595e7c_00595ffa:
        MOV EDI, DWORD PTR [hardwareData00900968]
hardware_00595e7c_00596000:
        MOV DWORD PTR [ESP], EDI
hardware_00595e7c_00596003:
        MOV EDI, DWORD PTR [hardwareData0090096c]
hardware_00595e7c_00596009:
        MOV DWORD PTR [ESP + 4], EDI
hardware_00595e7c_0059600d:
        MOV EDI, DWORD PTR [hardwareData00900970]
hardware_00595e7c_00596013:
        MOV DWORD PTR [ESP + 8], EDI
hardware_00595e7c_00596017:
        MOV EDI, DWORD PTR [hardwareData00900974]
hardware_00595e7c_0059601d:
        MOV DWORD PTR [ESP + 0ch], EDI
hardware_00595e7c_00596021:
        JMP hardware_00595e7c_00595f20
    }
}
__declspec(naked) void hardwareNative00596028() {
    __asm {
hardware_00596028_00596028:
        PUSH EBP
hardware_00596028_00596029:
        SUB ESP, 038h
hardware_00596028_0059602c:
        MOV EBP, ECX
hardware_00596028_0059602e:
        CMP DWORD PTR [EBP + 4], 0
hardware_00596028_00596032:
        JE hardware_00596028_005960ae
hardware_00596028_00596034:
        XOR EAX, EAX
hardware_00596028_00596036:
        MOV DWORD PTR [ESP], EAX
hardware_00596028_00596039:
        MOV DWORD PTR [ESP + 4], EAX
hardware_00596028_0059603d:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00596028_00596041:
        MOV DWORD PTR [ESP + 0ch], EAX
hardware_00596028_00596045:
        MOV DWORD PTR [ESP + 010h], EAX
hardware_00596028_00596049:
        MOV DWORD PTR [ESP + 014h], EAX
hardware_00596028_0059604d:
        MOV DWORD PTR [ESP + 018h], EAX
hardware_00596028_00596051:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00596028_00596055:
        MOV DWORD PTR [ESP + 020h], EAX
hardware_00596028_00596059:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00596028_0059605d:
        MOV DWORD PTR [ESP + 028h], EAX
hardware_00596028_00596061:
        MOV DWORD PTR [ESP + 02ch], EAX
hardware_00596028_00596065:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596028_00596069:
        MOV DWORD PTR [ESP + 034h], EAX
hardware_00596028_0059606d:
        MOV DWORD PTR [ESP], 038h
hardware_00596028_00596074:
        LEA EAX, [EBP + 018h]
hardware_00596028_00596077:
        LEA EDX, [ESP]
hardware_00596028_0059607a:
        MOV DWORD PTR [ESP + 02ch], 018h
hardware_00596028_00596082:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596028_00596086:
        MOV EAX, DWORD PTR [EBP + 4]
hardware_00596028_00596089:
        MOV ECX, DWORD PTR [EAX]
hardware_00596028_0059608b:
        PUSH 0100h
hardware_00596028_00596090:
        PUSH EDX
hardware_00596028_00596091:
        PUSH EAX
hardware_00596028_00596092:
        CALL DWORD PTR [ECX + 018h]
hardware_00596028_00596095:
        TEST EAX, EAX
hardware_00596028_00596097:
        JGE hardware_00596028_005960ae
hardware_00596028_00596099:
        CMP EAX, 08007001eh
hardware_00596028_0059609e:
        JE hardware_00596028_005960b3
hardware_00596028_005960a0:
        CMP EAX, 08007000ch
hardware_00596028_005960a5:
        JE hardware_00596028_005960b3
hardware_00596028_005960a7:
        MOV ECX, EAX
hardware_00596028_005960a9:
        CALL hardwareDiscardError
hardware_00596028_005960ae:
        ADD ESP, 038h
hardware_00596028_005960b1:
        POP EBP
hardware_00596028_005960b2:
        RET
hardware_00596028_005960b3:
        MOV ECX, DWORD PTR [EBP + 8]
hardware_00596028_005960b6:
        CALL hardwareNative00593ce4
hardware_00596028_005960bb:
        MOV EDX, DWORD PTR [EBP + 4]
hardware_00596028_005960be:
        MOV ECX, DWORD PTR [EDX]
hardware_00596028_005960c0:
        LEA EAX, [ESP]
hardware_00596028_005960c3:
        PUSH 0100h
hardware_00596028_005960c8:
        PUSH EAX
hardware_00596028_005960c9:
        PUSH EDX
hardware_00596028_005960ca:
        CALL DWORD PTR [ECX + 018h]
hardware_00596028_005960cd:
        JMP hardware_00596028_005960a7
    }
}
__declspec(naked) void hardwareNative005960d0() {
    __asm {
hardware_005960d0_005960d0:
        SUB ESP, 018h
hardware_005960d0_005960d3:
        FLD DWORD PTR [ESP + 01ch]
hardware_005960d0_005960d7:
        FCOM DWORD PTR [hardwareData009008e8]
hardware_005960d0_005960dd:
        FNSTSW AX
hardware_005960d0_005960df:
        SAHF
hardware_005960d0_005960e0:
        JBE hardware_005960d0_0059611f
hardware_005960d0_005960e2:
        FCOM DWORD PTR [hardwareData009008ec]
hardware_005960d0_005960e8:
        FNSTSW AX
hardware_005960d0_005960ea:
        SAHF
hardware_005960d0_005960eb:
        JB hardware_005960d0_005960f6
hardware_005960d0_005960ed:
        FSTP ST(0)
hardware_005960d0_005960ef:
        MOV EAX, 02710h
hardware_005960d0_005960f4:
        JMP hardware_005960d0_00596126
hardware_005960d0_005960f6:
        FLD DWORD PTR [hardwareData009008f0]
hardware_005960d0_005960fc:
        FMULP ST(1), ST(0)
hardware_005960d0_005960fe:
        FNSTCW WORD PTR [ESP]
hardware_005960d0_00596101:
        MOVZX EAX, WORD PTR [ESP]
hardware_005960d0_00596105:
        OR EAX, 0c00h
hardware_005960d0_0059610a:
        MOV DWORD PTR [ESP + 8], EAX
hardware_005960d0_0059610e:
        FLDCW WORD PTR [ESP + 8]
hardware_005960d0_00596112:
        FISTP DWORD PTR [ESP + 010h]
hardware_005960d0_00596116:
        FLDCW WORD PTR [ESP]
hardware_005960d0_00596119:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_005960d0_0059611d:
        JMP hardware_005960d0_00596126
hardware_005960d0_0059611f:
        FSTP ST(0)
hardware_005960d0_00596121:
        MOV EAX, 0ffffd8f0h
hardware_005960d0_00596126:
        MOV DWORD PTR [ECX + 018h], EAX
hardware_005960d0_00596129:
        ADD ESP, 018h
hardware_005960d0_0059612c:
        RET 4
    }
}
__declspec(naked) void hardwareNative00596130() {
    __asm {
hardware_00596130_00596130:
        SUB ESP, 018h
hardware_00596130_00596133:
        MOVZX EAX, BYTE PTR [ESP + 01ch]
hardware_00596130_00596138:
        TEST EAX, EAX
hardware_00596130_0059613a:
        FLD DWORD PTR [ESP + 020h]
hardware_00596130_0059613e:
        JE hardware_00596130_00596198
hardware_00596130_00596140:
        FCOM DWORD PTR [hardwareData009008f4]
hardware_00596130_00596146:
        FNSTSW AX
hardware_00596130_00596148:
        SAHF
hardware_00596130_00596149:
        JBE hardware_00596130_00596188
hardware_00596130_0059614b:
        FCOM DWORD PTR [hardwareData009008f8]
hardware_00596130_00596151:
        FNSTSW AX
hardware_00596130_00596153:
        SAHF
hardware_00596130_00596154:
        JB hardware_00596130_0059615f
hardware_00596130_00596156:
        FSTP ST(0)
hardware_00596130_00596158:
        MOV EAX, 02710h
hardware_00596130_0059615d:
        JMP hardware_00596130_0059618f
hardware_00596130_0059615f:
        FLD DWORD PTR [hardwareData009008fc]
hardware_00596130_00596165:
        FMULP ST(1), ST(0)
hardware_00596130_00596167:
        FNSTCW WORD PTR [ESP]
hardware_00596130_0059616a:
        MOVZX EAX, WORD PTR [ESP]
hardware_00596130_0059616e:
        OR EAX, 0c00h
hardware_00596130_00596173:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00596130_00596177:
        FLDCW WORD PTR [ESP + 8]
hardware_00596130_0059617b:
        FISTP DWORD PTR [ESP + 010h]
hardware_00596130_0059617f:
        FLDCW WORD PTR [ESP]
hardware_00596130_00596182:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_00596130_00596186:
        JMP hardware_00596130_0059618f
hardware_00596130_00596188:
        FSTP ST(0)
hardware_00596130_0059618a:
        MOV EAX, 0ffffd8f0h
hardware_00596130_0059618f:
        MOV DWORD PTR [ECX + 020h], EAX
hardware_00596130_00596192:
        ADD ESP, 018h
hardware_00596130_00596195:
        RET 8
hardware_00596130_00596198:
        FCOM DWORD PTR [hardwareData009008f4]
hardware_00596130_0059619e:
        FNSTSW AX
hardware_00596130_005961a0:
        SAHF
hardware_00596130_005961a1:
        JBE hardware_00596130_005961e0
hardware_00596130_005961a3:
        FCOM DWORD PTR [hardwareData009008f8]
hardware_00596130_005961a9:
        FNSTSW AX
hardware_00596130_005961ab:
        SAHF
hardware_00596130_005961ac:
        JB hardware_00596130_005961b7
hardware_00596130_005961ae:
        FSTP ST(0)
hardware_00596130_005961b0:
        MOV EAX, 02710h
hardware_00596130_005961b5:
        JMP hardware_00596130_005961e7
hardware_00596130_005961b7:
        FLD DWORD PTR [hardwareData009008fc]
hardware_00596130_005961bd:
        FMULP ST(1), ST(0)
hardware_00596130_005961bf:
        FNSTCW WORD PTR [ESP]
hardware_00596130_005961c2:
        MOVZX EAX, WORD PTR [ESP]
hardware_00596130_005961c6:
        OR EAX, 0c00h
hardware_00596130_005961cb:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00596130_005961cf:
        FLDCW WORD PTR [ESP + 8]
hardware_00596130_005961d3:
        FISTP DWORD PTR [ESP + 010h]
hardware_00596130_005961d7:
        FLDCW WORD PTR [ESP]
hardware_00596130_005961da:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_00596130_005961de:
        JMP hardware_00596130_005961e7
hardware_00596130_005961e0:
        FSTP ST(0)
hardware_00596130_005961e2:
        MOV EAX, 0ffffd8f0h
hardware_00596130_005961e7:
        MOV DWORD PTR [ECX + 01ch], EAX
hardware_00596130_005961ea:
        ADD ESP, 018h
hardware_00596130_005961ed:
        RET 8
    }
}
__declspec(naked) void hardwareNative005961f0() {
    __asm {
hardware_005961f0_005961f0:
        SUB ESP, 018h
hardware_005961f0_005961f3:
        MOVZX EAX, BYTE PTR [ESP + 01ch]
hardware_005961f0_005961f8:
        TEST EAX, EAX
hardware_005961f0_005961fa:
        FLD DWORD PTR [ESP + 020h]
hardware_005961f0_005961fe:
        JE hardware_005961f0_00596255
hardware_005961f0_00596200:
        FCOM DWORD PTR [hardwareData00900900]
hardware_005961f0_00596206:
        FNSTSW AX
hardware_005961f0_00596208:
        SAHF
hardware_005961f0_00596209:
        JBE hardware_005961f0_00596248
hardware_005961f0_0059620b:
        FCOM DWORD PTR [hardwareData00900904]
hardware_005961f0_00596211:
        FNSTSW AX
hardware_005961f0_00596213:
        SAHF
hardware_005961f0_00596214:
        JB hardware_005961f0_0059621f
hardware_005961f0_00596216:
        FSTP ST(0)
hardware_005961f0_00596218:
        MOV EAX, 02710h
hardware_005961f0_0059621d:
        JMP hardware_005961f0_0059624c
hardware_005961f0_0059621f:
        FLD DWORD PTR [hardwareData00900908]
hardware_005961f0_00596225:
        FMULP ST(1), ST(0)
hardware_005961f0_00596227:
        FNSTCW WORD PTR [ESP]
hardware_005961f0_0059622a:
        MOVZX EAX, WORD PTR [ESP]
hardware_005961f0_0059622e:
        OR EAX, 0c00h
hardware_005961f0_00596233:
        MOV DWORD PTR [ESP + 8], EAX
hardware_005961f0_00596237:
        FLDCW WORD PTR [ESP + 8]
hardware_005961f0_0059623b:
        FISTP DWORD PTR [ESP + 010h]
hardware_005961f0_0059623f:
        FLDCW WORD PTR [ESP]
hardware_005961f0_00596242:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_005961f0_00596246:
        JMP hardware_005961f0_0059624c
hardware_005961f0_00596248:
        FSTP ST(0)
hardware_005961f0_0059624a:
        XOR EAX, EAX
hardware_005961f0_0059624c:
        MOV DWORD PTR [ECX + 024h], EAX
hardware_005961f0_0059624f:
        ADD ESP, 018h
hardware_005961f0_00596252:
        RET 8
hardware_005961f0_00596255:
        FCOM DWORD PTR [hardwareData00900900]
hardware_005961f0_0059625b:
        FNSTSW AX
hardware_005961f0_0059625d:
        SAHF
hardware_005961f0_0059625e:
        JBE hardware_005961f0_0059629d
hardware_005961f0_00596260:
        FCOM DWORD PTR [hardwareData00900904]
hardware_005961f0_00596266:
        FNSTSW AX
hardware_005961f0_00596268:
        SAHF
hardware_005961f0_00596269:
        JB hardware_005961f0_00596274
hardware_005961f0_0059626b:
        FSTP ST(0)
hardware_005961f0_0059626d:
        MOV EAX, 02710h
hardware_005961f0_00596272:
        JMP hardware_005961f0_005962a1
hardware_005961f0_00596274:
        FLD DWORD PTR [hardwareData00900908]
hardware_005961f0_0059627a:
        FMULP ST(1), ST(0)
hardware_005961f0_0059627c:
        FNSTCW WORD PTR [ESP]
hardware_005961f0_0059627f:
        MOVZX EAX, WORD PTR [ESP]
hardware_005961f0_00596283:
        OR EAX, 0c00h
hardware_005961f0_00596288:
        MOV DWORD PTR [ESP + 8], EAX
hardware_005961f0_0059628c:
        FLDCW WORD PTR [ESP + 8]
hardware_005961f0_00596290:
        FISTP DWORD PTR [ESP + 010h]
hardware_005961f0_00596294:
        FLDCW WORD PTR [ESP]
hardware_005961f0_00596297:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_005961f0_0059629b:
        JMP hardware_005961f0_005962a1
hardware_005961f0_0059629d:
        FSTP ST(0)
hardware_005961f0_0059629f:
        XOR EAX, EAX
hardware_005961f0_005962a1:
        MOV DWORD PTR [ECX + 028h], EAX
hardware_005961f0_005962a4:
        ADD ESP, 018h
hardware_005961f0_005962a7:
        RET 8
    }
}
__declspec(naked) void hardwareNative005962ac() {
    __asm {
hardware_005962ac_005962ac:
        SUB ESP, 018h
hardware_005962ac_005962af:
        FLD DWORD PTR [ESP + 01ch]
hardware_005962ac_005962b3:
        FCOM DWORD PTR [hardwareData0090090c]
hardware_005962ac_005962b9:
        FNSTSW AX
hardware_005962ac_005962bb:
        SAHF
hardware_005962ac_005962bc:
        JBE hardware_005962ac_005962fb
hardware_005962ac_005962be:
        FCOM DWORD PTR [hardwareData00900910]
hardware_005962ac_005962c4:
        FNSTSW AX
hardware_005962ac_005962c6:
        SAHF
hardware_005962ac_005962c7:
        JB hardware_005962ac_005962d2
hardware_005962ac_005962c9:
        FSTP ST(0)
hardware_005962ac_005962cb:
        MOV EAX, 02710h
hardware_005962ac_005962d0:
        JMP hardware_005962ac_005962ff
hardware_005962ac_005962d2:
        FLD DWORD PTR [hardwareData00900914]
hardware_005962ac_005962d8:
        FMULP ST(1), ST(0)
hardware_005962ac_005962da:
        FNSTCW WORD PTR [ESP]
hardware_005962ac_005962dd:
        MOVZX EAX, WORD PTR [ESP]
hardware_005962ac_005962e1:
        OR EAX, 0c00h
hardware_005962ac_005962e6:
        MOV DWORD PTR [ESP + 8], EAX
hardware_005962ac_005962ea:
        FLDCW WORD PTR [ESP + 8]
hardware_005962ac_005962ee:
        FISTP DWORD PTR [ESP + 010h]
hardware_005962ac_005962f2:
        FLDCW WORD PTR [ESP]
hardware_005962ac_005962f5:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_005962ac_005962f9:
        JMP hardware_005962ac_005962ff
hardware_005962ac_005962fb:
        FSTP ST(0)
hardware_005962ac_005962fd:
        XOR EAX, EAX
hardware_005962ac_005962ff:
        MOV DWORD PTR [ECX + 02ch], EAX
hardware_005962ac_00596302:
        ADD ESP, 018h
hardware_005962ac_00596305:
        RET 4
    }
}
__declspec(naked) void hardwareNative00596308() {
    __asm {
hardware_00596308_00596308:
        PUSH EBP
hardware_00596308_00596309:
        MOV EBP, ECX
hardware_00596308_0059630b:
        LEA ECX, [EBP + 4]
hardware_00596308_0059630e:
        MOV DWORD PTR [EBP], offset hardwareTable009dffc4
hardware_00596308_00596315:
        PUSH DWORD PTR [ESP + 8]
hardware_00596308_00596319:
        CALL hardwareNative00595e60
hardware_00596308_0059631e:
        MOV DWORD PTR [EBP], offset hardwareTable009dfff0
hardware_00596308_00596325:
        MOV EAX, EBP
hardware_00596308_00596327:
        MOV DWORD PTR [EBP + 018h], 0
hardware_00596308_0059632e:
        POP EBP
hardware_00596308_0059632f:
        RET 4
    }
}
__declspec(naked) void hardwareNative00596334() {
    __asm {
hardware_00596334_00596334:
        PUSH EDI
hardware_00596334_00596335:
        PUSH EBX
hardware_00596334_00596336:
        SUB ESP, 038h
hardware_00596334_00596339:
        MOV EDI, ECX
hardware_00596334_0059633b:
        MOV EBX, DWORD PTR [ESP + 044h]
hardware_00596334_0059633f:
        MOV EAX, DWORD PTR [EDI]
hardware_00596334_00596341:
        MOV ECX, EDI
hardware_00596334_00596343:
        PUSH DWORD PTR [ESP + 048h]
hardware_00596334_00596347:
        CALL DWORD PTR [EAX + 028h]
hardware_00596334_0059634a:
        XOR EAX, EAX
hardware_00596334_0059634c:
        MOV DWORD PTR [ESP], EAX
hardware_00596334_0059634f:
        MOV DWORD PTR [ESP + 4], EAX
hardware_00596334_00596353:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00596334_00596357:
        MOV DWORD PTR [ESP + 0ch], EAX
hardware_00596334_0059635b:
        MOV DWORD PTR [ESP + 010h], EAX
hardware_00596334_0059635f:
        MOV DWORD PTR [ESP + 014h], EAX
hardware_00596334_00596363:
        MOV DWORD PTR [ESP + 018h], EAX
hardware_00596334_00596367:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00596334_0059636b:
        MOV DWORD PTR [ESP + 020h], EAX
hardware_00596334_0059636f:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00596334_00596373:
        MOV DWORD PTR [ESP + 028h], EAX
hardware_00596334_00596377:
        MOV DWORD PTR [ESP + 02ch], EAX
hardware_00596334_0059637b:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596334_0059637f:
        MOV DWORD PTR [ESP + 034h], EAX
hardware_00596334_00596383:
        MOV DWORD PTR [ESP], 038h
hardware_00596334_0059638a:
        MOV EAX, DWORD PTR [EBX]
hardware_00596334_0059638c:
        OR EAX, 2
hardware_00596334_0059638f:
        MOV DWORD PTR [ESP + 4], EAX
hardware_00596334_00596393:
        MOV EAX, DWORD PTR [EBX + 020h]
hardware_00596334_00596396:
        XOR EDX, EDX
hardware_00596334_00596398:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00596334_0059639c:
        MOV EAX, DWORD PTR [EBX + 4]
hardware_00596334_0059639f:
        LEA ECX, [EDI + 4]
hardware_00596334_005963a2:
        MOV DWORD PTR [ESP + 0ch], EDX
hardware_00596334_005963a6:
        MOV DWORD PTR [ESP + 010h], 02710h
hardware_00596334_005963ae:
        MOV DWORD PTR [ESP + 014h], 0ffffffffh
hardware_00596334_005963b6:
        MOV DWORD PTR [ESP + 018h], EDX
hardware_00596334_005963ba:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00596334_005963be:
        LEA EAX, [EBX + 8]
hardware_00596334_005963c1:
        MOV DWORD PTR [ESP + 020h], EAX
hardware_00596334_005963c5:
        LEA EAX, [EBX + 014h]
hardware_00596334_005963c8:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00596334_005963cc:
        LEA EAX, [EDI + 018h]
hardware_00596334_005963cf:
        MOV DWORD PTR [ESP + 028h], EDX
hardware_00596334_005963d3:
        MOV DWORD PTR [ESP + 02ch], 4
hardware_00596334_005963db:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596334_005963df:
        MOV EAX, DWORD PTR [EDI + 8]
hardware_00596334_005963e2:
        MOV EBX, DWORD PTR [EAX + 4]
hardware_00596334_005963e5:
        MOV EAX, DWORD PTR [EBX]
hardware_00596334_005963e7:
        PUSH EDX
hardware_00596334_005963e8:
        PUSH ECX
hardware_00596334_005963e9:
        LEA EDX, [ESP + 8]
hardware_00596334_005963ed:
        PUSH EDX
hardware_00596334_005963ee:
        PUSH offset hardwareData00900a08
hardware_00596334_005963f3:
        PUSH EBX
hardware_00596334_005963f4:
        CALL DWORD PTR [EAX + 048h]
hardware_00596334_005963f7:
        CMP DWORD PTR [EDI + 4], 0
hardware_00596334_005963fb:
        JE hardware_00596334_0059640e
hardware_00596334_005963fd:
        TEST EAX, EAX
hardware_00596334_005963ff:
        JL hardware_00596334_0059640e
hardware_00596334_00596401:
        MOV EAX, 1
hardware_00596334_00596406:
        ADD ESP, 038h
hardware_00596334_00596409:
        POP EBX
hardware_00596334_0059640a:
        POP EDI
hardware_00596334_0059640b:
        RET 8
hardware_00596334_0059640e:
        MOV ECX, EAX
hardware_00596334_00596410:
        CALL hardwareDiscardError
hardware_00596334_00596415:
        XOR EAX, EAX
hardware_00596334_00596417:
        ADD ESP, 038h
hardware_00596334_0059641a:
        POP EBX
hardware_00596334_0059641b:
        POP EDI
hardware_00596334_0059641c:
        RET 8
    }
}
__declspec(naked) void hardwareNative00596420() {
    __asm {
hardware_00596420_00596420:
        PUSH EBP
hardware_00596420_00596421:
        SUB ESP, 038h
hardware_00596420_00596424:
        MOV EBP, ECX
hardware_00596420_00596426:
        CMP DWORD PTR [EBP + 4], 0
hardware_00596420_0059642a:
        JE hardware_00596420_005964a6
hardware_00596420_0059642c:
        XOR EAX, EAX
hardware_00596420_0059642e:
        MOV DWORD PTR [ESP], EAX
hardware_00596420_00596431:
        MOV DWORD PTR [ESP + 4], EAX
hardware_00596420_00596435:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00596420_00596439:
        MOV DWORD PTR [ESP + 0ch], EAX
hardware_00596420_0059643d:
        MOV DWORD PTR [ESP + 010h], EAX
hardware_00596420_00596441:
        MOV DWORD PTR [ESP + 014h], EAX
hardware_00596420_00596445:
        MOV DWORD PTR [ESP + 018h], EAX
hardware_00596420_00596449:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00596420_0059644d:
        MOV DWORD PTR [ESP + 020h], EAX
hardware_00596420_00596451:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00596420_00596455:
        MOV DWORD PTR [ESP + 028h], EAX
hardware_00596420_00596459:
        MOV DWORD PTR [ESP + 02ch], EAX
hardware_00596420_0059645d:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596420_00596461:
        MOV DWORD PTR [ESP + 034h], EAX
hardware_00596420_00596465:
        MOV DWORD PTR [ESP], 038h
hardware_00596420_0059646c:
        LEA EAX, [EBP + 018h]
hardware_00596420_0059646f:
        LEA EDX, [ESP]
hardware_00596420_00596472:
        MOV DWORD PTR [ESP + 02ch], 4
hardware_00596420_0059647a:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596420_0059647e:
        MOV EAX, DWORD PTR [EBP + 4]
hardware_00596420_00596481:
        MOV ECX, DWORD PTR [EAX]
hardware_00596420_00596483:
        PUSH 0100h
hardware_00596420_00596488:
        PUSH EDX
hardware_00596420_00596489:
        PUSH EAX
hardware_00596420_0059648a:
        CALL DWORD PTR [ECX + 018h]
hardware_00596420_0059648d:
        TEST EAX, EAX
hardware_00596420_0059648f:
        JGE hardware_00596420_005964a6
hardware_00596420_00596491:
        CMP EAX, 08007001eh
hardware_00596420_00596496:
        JE hardware_00596420_005964ab
hardware_00596420_00596498:
        CMP EAX, 08007000ch
hardware_00596420_0059649d:
        JE hardware_00596420_005964ab
hardware_00596420_0059649f:
        MOV ECX, EAX
hardware_00596420_005964a1:
        CALL hardwareDiscardError
hardware_00596420_005964a6:
        ADD ESP, 038h
hardware_00596420_005964a9:
        POP EBP
hardware_00596420_005964aa:
        RET
hardware_00596420_005964ab:
        MOV ECX, DWORD PTR [EBP + 8]
hardware_00596420_005964ae:
        CALL hardwareNative00593ce4
hardware_00596420_005964b3:
        MOV EDX, DWORD PTR [EBP + 4]
hardware_00596420_005964b6:
        MOV ECX, DWORD PTR [EDX]
hardware_00596420_005964b8:
        LEA EAX, [ESP]
hardware_00596420_005964bb:
        PUSH 0100h
hardware_00596420_005964c0:
        PUSH EAX
hardware_00596420_005964c1:
        PUSH EDX
hardware_00596420_005964c2:
        CALL DWORD PTR [ECX + 018h]
hardware_00596420_005964c5:
        JMP hardware_00596420_0059649f
    }
}
__declspec(naked) void hardwareNative005964c8() {
    __asm {
hardware_005964c8_005964c8:
        SUB ESP, 018h
hardware_005964c8_005964cb:
        FLD DWORD PTR [ESP + 01ch]
hardware_005964c8_005964cf:
        FCOM DWORD PTR [hardwareData00900918]
hardware_005964c8_005964d5:
        FNSTSW AX
hardware_005964c8_005964d7:
        SAHF
hardware_005964c8_005964d8:
        JBE hardware_005964c8_00596517
hardware_005964c8_005964da:
        FCOM DWORD PTR [hardwareData0090091c]
hardware_005964c8_005964e0:
        FNSTSW AX
hardware_005964c8_005964e2:
        SAHF
hardware_005964c8_005964e3:
        JB hardware_005964c8_005964ee
hardware_005964c8_005964e5:
        FSTP ST(0)
hardware_005964c8_005964e7:
        MOV EAX, 02710h
hardware_005964c8_005964ec:
        JMP hardware_005964c8_0059651e
hardware_005964c8_005964ee:
        FLD DWORD PTR [hardwareData00900920]
hardware_005964c8_005964f4:
        FMULP ST(1), ST(0)
hardware_005964c8_005964f6:
        FNSTCW WORD PTR [ESP]
hardware_005964c8_005964f9:
        MOVZX EAX, WORD PTR [ESP]
hardware_005964c8_005964fd:
        OR EAX, 0c00h
hardware_005964c8_00596502:
        MOV DWORD PTR [ESP + 8], EAX
hardware_005964c8_00596506:
        FLDCW WORD PTR [ESP + 8]
hardware_005964c8_0059650a:
        FISTP DWORD PTR [ESP + 010h]
hardware_005964c8_0059650e:
        FLDCW WORD PTR [ESP]
hardware_005964c8_00596511:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_005964c8_00596515:
        JMP hardware_005964c8_0059651e
hardware_005964c8_00596517:
        FSTP ST(0)
hardware_005964c8_00596519:
        MOV EAX, 0ffffd8f0h
hardware_005964c8_0059651e:
        MOV DWORD PTR [ECX + 018h], EAX
hardware_005964c8_00596521:
        ADD ESP, 018h
hardware_005964c8_00596524:
        RET 4
    }
}
__declspec(naked) void hardwareNative00596528() {
    __asm {
hardware_00596528_00596528:
        PUSH EDI
hardware_00596528_00596529:
        MOV EDI, ECX
hardware_00596528_0059652b:
        LEA ECX, [EDI + 4]
hardware_00596528_0059652e:
        MOV DWORD PTR [EDI], offset hardwareTable009dff1c
hardware_00596528_00596534:
        PUSH DWORD PTR [ESP + 8]
hardware_00596528_00596538:
        CALL hardwareNative00595e60
hardware_00596528_0059653d:
        MOV DWORD PTR [EDI], offset hardwareTable009e001c
hardware_00596528_00596543:
        LEA EDX, [EDI + 018h]
hardware_00596528_00596546:
        XOR EAX, EAX
hardware_00596528_00596548:
        MOV DWORD PTR [EDX], EAX
hardware_00596528_0059654a:
        MOV DWORD PTR [EDX + 4], EAX
hardware_00596528_0059654d:
        MOV DWORD PTR [EDX + 8], EAX
hardware_00596528_00596550:
        MOV DWORD PTR [EDX + 0ch], EAX
hardware_00596528_00596553:
        MOV DWORD PTR [EDI + 024h], 03e8h
hardware_00596528_0059655a:
        MOV EAX, EDI
hardware_00596528_0059655c:
        POP EDI
hardware_00596528_0059655d:
        RET 4
    }
}
__declspec(naked) void hardwareNative00596560() {
    __asm {
hardware_00596560_00596560:
        PUSH ESI
hardware_00596560_00596561:
        PUSH EBP
hardware_00596560_00596562:
        SUB ESP, 048h
hardware_00596560_00596565:
        MOV EBP, ECX
hardware_00596560_00596567:
        MOV EAX, DWORD PTR [ESP + 054h]
hardware_00596560_0059656b:
        MOV EDX, DWORD PTR [ESP + 058h]
hardware_00596560_0059656f:
        CMP EAX, 1
hardware_00596560_00596572:
        JE hardware_00596560_00596713
hardware_00596560_00596578:
        CMP EAX, 2
hardware_00596560_0059657b:
        JE hardware_00596560_005966e7
hardware_00596560_00596581:
        CMP EAX, 3
hardware_00596560_00596584:
        JE hardware_00596560_005965e6
hardware_00596560_00596586:
        CMP EAX, 4
hardware_00596560_00596589:
        JNE hardware_00596560_005965b4
hardware_00596560_0059658b:
        MOV ESI, DWORD PTR [hardwareData009009b8]
hardware_00596560_00596591:
        MOV DWORD PTR [ESP], ESI
hardware_00596560_00596594:
        MOV ESI, DWORD PTR [hardwareData009009bc]
hardware_00596560_0059659a:
        MOV DWORD PTR [ESP + 4], ESI
hardware_00596560_0059659e:
        MOV ESI, DWORD PTR [hardwareData009009c0]
hardware_00596560_005965a4:
        MOV DWORD PTR [ESP + 8], ESI
hardware_00596560_005965a8:
        MOV ESI, DWORD PTR [hardwareData009009c4]
hardware_00596560_005965ae:
        MOV DWORD PTR [ESP + 0ch], ESI
hardware_00596560_005965b2:
        JMP hardware_00596560_0059660d
hardware_00596560_005965b4:
        CMP EAX, 5
hardware_00596560_005965b7:
        JNE hardware_00596560_005966dd
hardware_00596560_005965bd:
        MOV ESI, DWORD PTR [hardwareData009009a8]
hardware_00596560_005965c3:
        MOV DWORD PTR [ESP], ESI
hardware_00596560_005965c6:
        MOV ESI, DWORD PTR [hardwareData009009ac]
hardware_00596560_005965cc:
        MOV DWORD PTR [ESP + 4], ESI
hardware_00596560_005965d0:
        MOV ESI, DWORD PTR [hardwareData009009b0]
hardware_00596560_005965d6:
        MOV DWORD PTR [ESP + 8], ESI
hardware_00596560_005965da:
        MOV ESI, DWORD PTR [hardwareData009009b4]
hardware_00596560_005965e0:
        MOV DWORD PTR [ESP + 0ch], ESI
hardware_00596560_005965e4:
        JMP hardware_00596560_0059660d
hardware_00596560_005965e6:
        MOV ESI, DWORD PTR [hardwareData009009c8]
hardware_00596560_005965ec:
        MOV DWORD PTR [ESP], ESI
hardware_00596560_005965ef:
        MOV ESI, DWORD PTR [hardwareData009009cc]
hardware_00596560_005965f5:
        MOV DWORD PTR [ESP + 4], ESI
hardware_00596560_005965f9:
        MOV ESI, DWORD PTR [hardwareData009009d0]
hardware_00596560_005965ff:
        MOV DWORD PTR [ESP + 8], ESI
hardware_00596560_00596603:
        MOV ESI, DWORD PTR [hardwareData009009d4]
hardware_00596560_00596609:
        MOV DWORD PTR [ESP + 0ch], ESI
hardware_00596560_0059660d:
        MOV DWORD PTR [EBP + 0ch], EAX
hardware_00596560_00596610:
        XOR EAX, EAX
hardware_00596560_00596612:
        MOV DWORD PTR [ESP + 010h], EAX
hardware_00596560_00596616:
        MOV DWORD PTR [ESP + 014h], EAX
hardware_00596560_0059661a:
        MOV DWORD PTR [ESP + 018h], EAX
hardware_00596560_0059661e:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00596560_00596622:
        MOV DWORD PTR [ESP + 020h], EAX
hardware_00596560_00596626:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00596560_0059662a:
        MOV DWORD PTR [ESP + 028h], EAX
hardware_00596560_0059662e:
        MOV DWORD PTR [ESP + 02ch], EAX
hardware_00596560_00596632:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596560_00596636:
        MOV DWORD PTR [ESP + 034h], EAX
hardware_00596560_0059663a:
        MOV DWORD PTR [ESP + 038h], EAX
hardware_00596560_0059663e:
        MOV DWORD PTR [ESP + 03ch], EAX
hardware_00596560_00596642:
        MOV DWORD PTR [ESP + 040h], EAX
hardware_00596560_00596646:
        MOV DWORD PTR [ESP + 044h], EAX
hardware_00596560_0059664a:
        MOV DWORD PTR [ESP + 010h], 038h
hardware_00596560_00596652:
        MOV ESI, DWORD PTR [EDX]
hardware_00596560_00596654:
        OR ESI, 2
hardware_00596560_00596657:
        MOV DWORD PTR [ESP + 014h], ESI
hardware_00596560_0059665b:
        MOV EAX, DWORD PTR [EDX + 020h]
hardware_00596560_0059665e:
        XOR ECX, ECX
hardware_00596560_00596660:
        MOV DWORD PTR [ESP + 018h], EAX
hardware_00596560_00596664:
        MOV EAX, DWORD PTR [EDX + 4]
hardware_00596560_00596667:
        LEA ESI, [EBP + 4]
hardware_00596560_0059666a:
        MOV DWORD PTR [ESP + 01ch], ECX
hardware_00596560_0059666e:
        MOV DWORD PTR [ESP + 020h], 02710h
hardware_00596560_00596676:
        MOV DWORD PTR [ESP + 024h], 0ffffffffh
hardware_00596560_0059667e:
        MOV DWORD PTR [ESP + 028h], ECX
hardware_00596560_00596682:
        MOV DWORD PTR [ESP + 02ch], EAX
hardware_00596560_00596686:
        LEA EAX, [EDX + 8]
hardware_00596560_00596689:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596560_0059668d:
        LEA EAX, [EDX + 014h]
hardware_00596560_00596690:
        MOV DWORD PTR [ESP + 034h], EAX
hardware_00596560_00596694:
        LEA EAX, [EBP + 018h]
hardware_00596560_00596697:
        MOV DWORD PTR [ESP + 038h], ECX
hardware_00596560_0059669b:
        MOV DWORD PTR [ESP + 03ch], 010h
hardware_00596560_005966a3:
        MOV DWORD PTR [ESP + 040h], EAX
hardware_00596560_005966a7:
        MOV EAX, DWORD PTR [EBP + 8]
hardware_00596560_005966aa:
        MOV EAX, DWORD PTR [EAX + 4]
hardware_00596560_005966ad:
        MOV EDX, DWORD PTR [EAX]
hardware_00596560_005966af:
        PUSH ECX
hardware_00596560_005966b0:
        PUSH ESI
hardware_00596560_005966b1:
        LEA ESI, [ESP + 018h]
hardware_00596560_005966b5:
        PUSH ESI
hardware_00596560_005966b6:
        LEA ESI, [ESP + 0ch]
hardware_00596560_005966ba:
        PUSH ESI
hardware_00596560_005966bb:
        PUSH EAX
hardware_00596560_005966bc:
        CALL DWORD PTR [EDX + 048h]
hardware_00596560_005966bf:
        CMP DWORD PTR [EBP + 4], 0
hardware_00596560_005966c3:
        JE hardware_00596560_005966d6
hardware_00596560_005966c5:
        TEST EAX, EAX
hardware_00596560_005966c7:
        JL hardware_00596560_005966d6
hardware_00596560_005966c9:
        MOV EAX, 1
hardware_00596560_005966ce:
        ADD ESP, 048h
hardware_00596560_005966d1:
        POP EBP
hardware_00596560_005966d2:
        POP ESI
hardware_00596560_005966d3:
        RET 8
hardware_00596560_005966d6:
        MOV ECX, EAX
hardware_00596560_005966d8:
        CALL hardwareDiscardError
hardware_00596560_005966dd:
        XOR EAX, EAX
hardware_00596560_005966df:
        ADD ESP, 048h
hardware_00596560_005966e2:
        POP EBP
hardware_00596560_005966e3:
        POP ESI
hardware_00596560_005966e4:
        RET 8
hardware_00596560_005966e7:
        MOV ESI, DWORD PTR [hardwareData009009d8]
hardware_00596560_005966ed:
        MOV DWORD PTR [ESP], ESI
hardware_00596560_005966f0:
        MOV ESI, DWORD PTR [hardwareData009009dc]
hardware_00596560_005966f6:
        MOV DWORD PTR [ESP + 4], ESI
hardware_00596560_005966fa:
        MOV ESI, DWORD PTR [hardwareData009009e0]
hardware_00596560_00596700:
        MOV DWORD PTR [ESP + 8], ESI
hardware_00596560_00596704:
        MOV ESI, DWORD PTR [hardwareData009009e4]
hardware_00596560_0059670a:
        MOV DWORD PTR [ESP + 0ch], ESI
hardware_00596560_0059670e:
        JMP hardware_00596560_0059660d
hardware_00596560_00596713:
        MOV ESI, DWORD PTR [hardwareData009009e8]
hardware_00596560_00596719:
        MOV DWORD PTR [ESP], ESI
hardware_00596560_0059671c:
        MOV ESI, DWORD PTR [hardwareData009009ec]
hardware_00596560_00596722:
        MOV DWORD PTR [ESP + 4], ESI
hardware_00596560_00596726:
        MOV ESI, DWORD PTR [hardwareData009009f0]
hardware_00596560_0059672c:
        MOV DWORD PTR [ESP + 8], ESI
hardware_00596560_00596730:
        MOV ESI, DWORD PTR [hardwareData009009f4]
hardware_00596560_00596736:
        MOV DWORD PTR [ESP + 0ch], ESI
hardware_00596560_0059673a:
        JMP hardware_00596560_0059660d
    }
}
__declspec(naked) void hardwareNative00596740() {
    __asm {
hardware_00596740_00596740:
        PUSH EBP
hardware_00596740_00596741:
        SUB ESP, 038h
hardware_00596740_00596744:
        MOV EBP, ECX
hardware_00596740_00596746:
        CMP DWORD PTR [EBP + 4], 0
hardware_00596740_0059674a:
        JE hardware_00596740_005967c6
hardware_00596740_0059674c:
        XOR EAX, EAX
hardware_00596740_0059674e:
        MOV DWORD PTR [ESP], EAX
hardware_00596740_00596751:
        MOV DWORD PTR [ESP + 4], EAX
hardware_00596740_00596755:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00596740_00596759:
        MOV DWORD PTR [ESP + 0ch], EAX
hardware_00596740_0059675d:
        MOV DWORD PTR [ESP + 010h], EAX
hardware_00596740_00596761:
        MOV DWORD PTR [ESP + 014h], EAX
hardware_00596740_00596765:
        MOV DWORD PTR [ESP + 018h], EAX
hardware_00596740_00596769:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00596740_0059676d:
        MOV DWORD PTR [ESP + 020h], EAX
hardware_00596740_00596771:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00596740_00596775:
        MOV DWORD PTR [ESP + 028h], EAX
hardware_00596740_00596779:
        MOV DWORD PTR [ESP + 02ch], EAX
hardware_00596740_0059677d:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596740_00596781:
        MOV DWORD PTR [ESP + 034h], EAX
hardware_00596740_00596785:
        MOV DWORD PTR [ESP], 038h
hardware_00596740_0059678c:
        LEA EAX, [EBP + 018h]
hardware_00596740_0059678f:
        LEA EDX, [ESP]
hardware_00596740_00596792:
        MOV DWORD PTR [ESP + 02ch], 010h
hardware_00596740_0059679a:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596740_0059679e:
        MOV EAX, DWORD PTR [EBP + 4]
hardware_00596740_005967a1:
        MOV ECX, DWORD PTR [EAX]
hardware_00596740_005967a3:
        PUSH 0100h
hardware_00596740_005967a8:
        PUSH EDX
hardware_00596740_005967a9:
        PUSH EAX
hardware_00596740_005967aa:
        CALL DWORD PTR [ECX + 018h]
hardware_00596740_005967ad:
        TEST EAX, EAX
hardware_00596740_005967af:
        JGE hardware_00596740_005967c6
hardware_00596740_005967b1:
        CMP EAX, 08007001eh
hardware_00596740_005967b6:
        JE hardware_00596740_005967cb
hardware_00596740_005967b8:
        CMP EAX, 08007000ch
hardware_00596740_005967bd:
        JE hardware_00596740_005967cb
hardware_00596740_005967bf:
        MOV ECX, EAX
hardware_00596740_005967c1:
        CALL hardwareDiscardError
hardware_00596740_005967c6:
        ADD ESP, 038h
hardware_00596740_005967c9:
        POP EBP
hardware_00596740_005967ca:
        RET
hardware_00596740_005967cb:
        MOV ECX, DWORD PTR [EBP + 8]
hardware_00596740_005967ce:
        CALL hardwareNative00593ce4
hardware_00596740_005967d3:
        MOV EDX, DWORD PTR [EBP + 4]
hardware_00596740_005967d6:
        MOV ECX, DWORD PTR [EDX]
hardware_00596740_005967d8:
        LEA EAX, [ESP]
hardware_00596740_005967db:
        PUSH 0100h
hardware_00596740_005967e0:
        PUSH EAX
hardware_00596740_005967e1:
        PUSH EDX
hardware_00596740_005967e2:
        CALL DWORD PTR [ECX + 018h]
hardware_00596740_005967e5:
        JMP hardware_00596740_005967bf
    }
}
__declspec(naked) void hardwareNative005967e8() {
    __asm {
hardware_005967e8_005967e8:
        SUB ESP, 018h
hardware_005967e8_005967eb:
        FLD DWORD PTR [ESP + 01ch]
hardware_005967e8_005967ef:
        FCOM DWORD PTR [hardwareData00900924]
hardware_005967e8_005967f5:
        FNSTSW AX
hardware_005967e8_005967f7:
        SAHF
hardware_005967e8_005967f8:
        JBE hardware_005967e8_00596837
hardware_005967e8_005967fa:
        FCOM DWORD PTR [hardwareData00900928]
hardware_005967e8_00596800:
        FNSTSW AX
hardware_005967e8_00596802:
        SAHF
hardware_005967e8_00596803:
        JB hardware_005967e8_0059680e
hardware_005967e8_00596805:
        FSTP ST(0)
hardware_005967e8_00596807:
        MOV EAX, 02710h
hardware_005967e8_0059680c:
        JMP hardware_005967e8_0059683b
hardware_005967e8_0059680e:
        FLD DWORD PTR [hardwareData0090092c]
hardware_005967e8_00596814:
        FMULP ST(1), ST(0)
hardware_005967e8_00596816:
        FNSTCW WORD PTR [ESP]
hardware_005967e8_00596819:
        MOVZX EAX, WORD PTR [ESP]
hardware_005967e8_0059681d:
        OR EAX, 0c00h
hardware_005967e8_00596822:
        MOV DWORD PTR [ESP + 8], EAX
hardware_005967e8_00596826:
        FLDCW WORD PTR [ESP + 8]
hardware_005967e8_0059682a:
        FISTP DWORD PTR [ESP + 010h]
hardware_005967e8_0059682e:
        FLDCW WORD PTR [ESP]
hardware_005967e8_00596831:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_005967e8_00596835:
        JMP hardware_005967e8_0059683b
hardware_005967e8_00596837:
        FSTP ST(0)
hardware_005967e8_00596839:
        XOR EAX, EAX
hardware_005967e8_0059683b:
        MOV DWORD PTR [ECX + 018h], EAX
hardware_005967e8_0059683e:
        ADD ESP, 018h
hardware_005967e8_00596841:
        RET 4
    }
}
__declspec(naked) void hardwareNative00596844() {
    __asm {
hardware_00596844_00596844:
        SUB ESP, 018h
hardware_00596844_00596847:
        FLD DWORD PTR [ESP + 01ch]
hardware_00596844_0059684b:
        FCOM DWORD PTR [hardwareData00900930]
hardware_00596844_00596851:
        FNSTSW AX
hardware_00596844_00596853:
        SAHF
hardware_00596844_00596854:
        JBE hardware_00596844_00596893
hardware_00596844_00596856:
        FCOM DWORD PTR [hardwareData00900934]
hardware_00596844_0059685c:
        FNSTSW AX
hardware_00596844_0059685e:
        SAHF
hardware_00596844_0059685f:
        JB hardware_00596844_0059686a
hardware_00596844_00596861:
        FSTP ST(0)
hardware_00596844_00596863:
        MOV EAX, 02710h
hardware_00596844_00596868:
        JMP hardware_00596844_0059689a
hardware_00596844_0059686a:
        FLD DWORD PTR [hardwareData00900938]
hardware_00596844_00596870:
        FMULP ST(1), ST(0)
hardware_00596844_00596872:
        FNSTCW WORD PTR [ESP]
hardware_00596844_00596875:
        MOVZX EAX, WORD PTR [ESP]
hardware_00596844_00596879:
        OR EAX, 0c00h
hardware_00596844_0059687e:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00596844_00596882:
        FLDCW WORD PTR [ESP + 8]
hardware_00596844_00596886:
        FISTP DWORD PTR [ESP + 010h]
hardware_00596844_0059688a:
        FLDCW WORD PTR [ESP]
hardware_00596844_0059688d:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_00596844_00596891:
        JMP hardware_00596844_0059689a
hardware_00596844_00596893:
        FSTP ST(0)
hardware_00596844_00596895:
        MOV EAX, 0ffffd8f0h
hardware_00596844_0059689a:
        MOV DWORD PTR [ECX + 01ch], EAX
hardware_00596844_0059689d:
        ADD ESP, 018h
hardware_00596844_005968a0:
        RET 4
    }
}
__declspec(naked) void hardwareNative005968a4() {
    __asm {
hardware_005968a4_005968a4:
        SUB ESP, 018h
hardware_005968a4_005968a7:
        FLD DWORD PTR [ESP + 01ch]
hardware_005968a4_005968ab:
        FCOM DWORD PTR [hardwareData0090093c]
hardware_005968a4_005968b1:
        FNSTSW AX
hardware_005968a4_005968b3:
        SAHF
hardware_005968a4_005968b4:
        JA hardware_005968a4_005968c5
hardware_005968a4_005968b6:
        FSTP ST(0)
hardware_005968a4_005968b8:
        MOV DWORD PTR [ECX + 024h], 1
hardware_005968a4_005968bf:
        ADD ESP, 018h
hardware_005968a4_005968c2:
        RET 4
hardware_005968a4_005968c5:
        FLD DWORD PTR [hardwareData00900940]
hardware_005968a4_005968cb:
        FMULP ST(1), ST(0)
hardware_005968a4_005968cd:
        FNSTCW WORD PTR [ESP]
hardware_005968a4_005968d0:
        MOVZX EAX, WORD PTR [ESP]
hardware_005968a4_005968d4:
        OR EAX, 0c00h
hardware_005968a4_005968d9:
        MOV DWORD PTR [ESP + 8], EAX
hardware_005968a4_005968dd:
        FLDCW WORD PTR [ESP + 8]
hardware_005968a4_005968e1:
        FISTP QWORD PTR [ESP + 010h]
hardware_005968a4_005968e5:
        FLDCW WORD PTR [ESP]
hardware_005968a4_005968e8:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_005968a4_005968ec:
        MOV DWORD PTR [ECX + 024h], EAX
hardware_005968a4_005968ef:
        ADD ESP, 018h
hardware_005968a4_005968f2:
        RET 4
    }
}
__declspec(naked) void hardwareNative005968f8() {
    __asm {
hardware_005968f8_005968f8:
        SUB ESP, 018h
hardware_005968f8_005968fb:
        FLD DWORD PTR [ESP + 01ch]
hardware_005968f8_005968ff:
        FMUL DWORD PTR [hardwareData00900944]
hardware_005968f8_00596905:
        FDIV DWORD PTR [hardwareData00900948]
hardware_005968f8_0059690b:
        FMUL DWORD PTR [hardwareData0090094c]
hardware_005968f8_00596911:
        FNSTCW WORD PTR [ESP]
hardware_005968f8_00596914:
        MOVZX EAX, WORD PTR [ESP]
hardware_005968f8_00596918:
        OR EAX, 0c00h
hardware_005968f8_0059691d:
        MOV DWORD PTR [ESP + 8], EAX
hardware_005968f8_00596921:
        FLDCW WORD PTR [ESP + 8]
hardware_005968f8_00596925:
        FISTP QWORD PTR [ESP + 010h]
hardware_005968f8_00596929:
        FLDCW WORD PTR [ESP]
hardware_005968f8_0059692c:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_005968f8_00596930:
        MOV DWORD PTR [ECX + 020h], EAX
hardware_005968f8_00596933:
        ADD ESP, 018h
hardware_005968f8_00596936:
        RET 4
    }
}
__declspec(naked) void hardwareNative0059693c() {
    __asm {
hardware_0059693c_0059693c:
        PUSH EBX
hardware_0059693c_0059693d:
        MOV EBX, ECX
hardware_0059693c_0059693f:
        LEA ECX, [EBX + 4]
hardware_0059693c_00596942:
        MOV DWORD PTR [EBX], offset hardwareTable009dff58
hardware_0059693c_00596948:
        PUSH DWORD PTR [ESP + 8]
hardware_0059693c_0059694c:
        CALL hardwareNative00595e60
hardware_0059693c_00596951:
        MOV DWORD PTR [EBX], offset hardwareTable009e0058
hardware_0059693c_00596957:
        XOR EDX, EDX
hardware_0059693c_00596959:
        MOV EAX, EBX
hardware_0059693c_0059695b:
        MOV DWORD PTR [EBX + 018h], EDX
hardware_0059693c_0059695e:
        MOV DWORD PTR [EBX + 01ch], EDX
hardware_0059693c_00596961:
        POP EBX
hardware_0059693c_00596962:
        RET 4
    }
}
__declspec(naked) void hardwareNative00596968() {
    __asm {
hardware_00596968_00596968:
        PUSH ESI
hardware_00596968_00596969:
        PUSH EBX
hardware_00596968_0059696a:
        SUB ESP, 038h
hardware_00596968_0059696d:
        MOV ESI, ECX
hardware_00596968_0059696f:
        MOV EBX, DWORD PTR [ESP + 044h]
hardware_00596968_00596973:
        MOV EAX, DWORD PTR [ESI]
hardware_00596968_00596975:
        MOV ECX, ESI
hardware_00596968_00596977:
        PUSH DWORD PTR [ESP + 048h]
hardware_00596968_0059697b:
        CALL DWORD PTR [EAX + 028h]
hardware_00596968_0059697e:
        MOV EAX, DWORD PTR [ESI]
hardware_00596968_00596980:
        MOV ECX, ESI
hardware_00596968_00596982:
        PUSH DWORD PTR [ESP + 04ch]
hardware_00596968_00596986:
        CALL DWORD PTR [EAX + 02ch]
hardware_00596968_00596989:
        XOR EAX, EAX
hardware_00596968_0059698b:
        MOV DWORD PTR [ESP], EAX
hardware_00596968_0059698e:
        MOV DWORD PTR [ESP + 4], EAX
hardware_00596968_00596992:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00596968_00596996:
        MOV DWORD PTR [ESP + 0ch], EAX
hardware_00596968_0059699a:
        MOV DWORD PTR [ESP + 010h], EAX
hardware_00596968_0059699e:
        MOV DWORD PTR [ESP + 014h], EAX
hardware_00596968_005969a2:
        MOV DWORD PTR [ESP + 018h], EAX
hardware_00596968_005969a6:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00596968_005969aa:
        MOV DWORD PTR [ESP + 020h], EAX
hardware_00596968_005969ae:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00596968_005969b2:
        MOV DWORD PTR [ESP + 028h], EAX
hardware_00596968_005969b6:
        MOV DWORD PTR [ESP + 02ch], EAX
hardware_00596968_005969ba:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596968_005969be:
        MOV DWORD PTR [ESP + 034h], EAX
hardware_00596968_005969c2:
        MOV DWORD PTR [ESP], 038h
hardware_00596968_005969c9:
        MOV EAX, DWORD PTR [EBX]
hardware_00596968_005969cb:
        OR EAX, 2
hardware_00596968_005969ce:
        MOV DWORD PTR [ESP + 4], EAX
hardware_00596968_005969d2:
        MOV EAX, DWORD PTR [EBX + 020h]
hardware_00596968_005969d5:
        XOR EDX, EDX
hardware_00596968_005969d7:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00596968_005969db:
        LEA ECX, [ESI + 4]
hardware_00596968_005969de:
        MOV DWORD PTR [ESP + 0ch], EAX
hardware_00596968_005969e2:
        MOV EAX, DWORD PTR [EBX + 4]
hardware_00596968_005969e5:
        MOV DWORD PTR [ESP + 010h], 02710h
hardware_00596968_005969ed:
        MOV DWORD PTR [ESP + 014h], 0ffffffffh
hardware_00596968_005969f5:
        MOV DWORD PTR [ESP + 018h], EDX
hardware_00596968_005969f9:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00596968_005969fd:
        LEA EAX, [EBX + 8]
hardware_00596968_00596a00:
        MOV DWORD PTR [ESP + 020h], EAX
hardware_00596968_00596a04:
        LEA EAX, [EBX + 014h]
hardware_00596968_00596a07:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00596968_00596a0b:
        MOV DWORD PTR [ESP + 028h], EDX
hardware_00596968_00596a0f:
        LEA EAX, [ESI + 018h]
hardware_00596968_00596a12:
        MOV DWORD PTR [ESP + 02ch], 8
hardware_00596968_00596a1a:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596968_00596a1e:
        MOV EAX, DWORD PTR [ESI + 8]
hardware_00596968_00596a21:
        MOV EBX, DWORD PTR [EAX + 4]
hardware_00596968_00596a24:
        MOV EAX, DWORD PTR [EBX]
hardware_00596968_00596a26:
        PUSH EDX
hardware_00596968_00596a27:
        PUSH ECX
hardware_00596968_00596a28:
        LEA EDX, [ESP + 8]
hardware_00596968_00596a2c:
        PUSH EDX
hardware_00596968_00596a2d:
        PUSH offset hardwareData009009f8
hardware_00596968_00596a32:
        PUSH EBX
hardware_00596968_00596a33:
        CALL DWORD PTR [EAX + 048h]
hardware_00596968_00596a36:
        CMP DWORD PTR [ESI + 4], 0
hardware_00596968_00596a3a:
        JE hardware_00596968_00596a4d
hardware_00596968_00596a3c:
        TEST EAX, EAX
hardware_00596968_00596a3e:
        JL hardware_00596968_00596a4d
hardware_00596968_00596a40:
        MOV EAX, 1
hardware_00596968_00596a45:
        ADD ESP, 038h
hardware_00596968_00596a48:
        POP EBX
hardware_00596968_00596a49:
        POP ESI
hardware_00596968_00596a4a:
        RET 0ch
hardware_00596968_00596a4d:
        MOV ECX, EAX
hardware_00596968_00596a4f:
        CALL hardwareDiscardError
hardware_00596968_00596a54:
        XOR EAX, EAX
hardware_00596968_00596a56:
        ADD ESP, 038h
hardware_00596968_00596a59:
        POP EBX
hardware_00596968_00596a5a:
        POP ESI
hardware_00596968_00596a5b:
        RET 0ch
    }
}
__declspec(naked) void hardwareNative00596a60() {
    __asm {
hardware_00596a60_00596a60:
        PUSH EBP
hardware_00596a60_00596a61:
        SUB ESP, 038h
hardware_00596a60_00596a64:
        MOV EBP, ECX
hardware_00596a60_00596a66:
        CMP DWORD PTR [EBP + 4], 0
hardware_00596a60_00596a6a:
        JE hardware_00596a60_00596ae6
hardware_00596a60_00596a6c:
        XOR EAX, EAX
hardware_00596a60_00596a6e:
        MOV DWORD PTR [ESP], EAX
hardware_00596a60_00596a71:
        MOV DWORD PTR [ESP + 4], EAX
hardware_00596a60_00596a75:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00596a60_00596a79:
        MOV DWORD PTR [ESP + 0ch], EAX
hardware_00596a60_00596a7d:
        MOV DWORD PTR [ESP + 010h], EAX
hardware_00596a60_00596a81:
        MOV DWORD PTR [ESP + 014h], EAX
hardware_00596a60_00596a85:
        MOV DWORD PTR [ESP + 018h], EAX
hardware_00596a60_00596a89:
        MOV DWORD PTR [ESP + 01ch], EAX
hardware_00596a60_00596a8d:
        MOV DWORD PTR [ESP + 020h], EAX
hardware_00596a60_00596a91:
        MOV DWORD PTR [ESP + 024h], EAX
hardware_00596a60_00596a95:
        MOV DWORD PTR [ESP + 028h], EAX
hardware_00596a60_00596a99:
        MOV DWORD PTR [ESP + 02ch], EAX
hardware_00596a60_00596a9d:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596a60_00596aa1:
        MOV DWORD PTR [ESP + 034h], EAX
hardware_00596a60_00596aa5:
        MOV DWORD PTR [ESP], 038h
hardware_00596a60_00596aac:
        LEA EAX, [EBP + 018h]
hardware_00596a60_00596aaf:
        LEA EDX, [ESP]
hardware_00596a60_00596ab2:
        MOV DWORD PTR [ESP + 02ch], 8
hardware_00596a60_00596aba:
        MOV DWORD PTR [ESP + 030h], EAX
hardware_00596a60_00596abe:
        MOV EAX, DWORD PTR [EBP + 4]
hardware_00596a60_00596ac1:
        MOV ECX, DWORD PTR [EAX]
hardware_00596a60_00596ac3:
        PUSH 0100h
hardware_00596a60_00596ac8:
        PUSH EDX
hardware_00596a60_00596ac9:
        PUSH EAX
hardware_00596a60_00596aca:
        CALL DWORD PTR [ECX + 018h]
hardware_00596a60_00596acd:
        TEST EAX, EAX
hardware_00596a60_00596acf:
        JGE hardware_00596a60_00596ae6
hardware_00596a60_00596ad1:
        CMP EAX, 08007001eh
hardware_00596a60_00596ad6:
        JE hardware_00596a60_00596aeb
hardware_00596a60_00596ad8:
        CMP EAX, 08007000ch
hardware_00596a60_00596add:
        JE hardware_00596a60_00596aeb
hardware_00596a60_00596adf:
        MOV ECX, EAX
hardware_00596a60_00596ae1:
        CALL hardwareDiscardError
hardware_00596a60_00596ae6:
        ADD ESP, 038h
hardware_00596a60_00596ae9:
        POP EBP
hardware_00596a60_00596aea:
        RET
hardware_00596a60_00596aeb:
        MOV ECX, DWORD PTR [EBP + 8]
hardware_00596a60_00596aee:
        CALL hardwareNative00593ce4
hardware_00596a60_00596af3:
        MOV EDX, DWORD PTR [EBP + 4]
hardware_00596a60_00596af6:
        MOV ECX, DWORD PTR [EDX]
hardware_00596a60_00596af8:
        LEA EAX, [ESP]
hardware_00596a60_00596afb:
        PUSH 0100h
hardware_00596a60_00596b00:
        PUSH EAX
hardware_00596a60_00596b01:
        PUSH EDX
hardware_00596a60_00596b02:
        CALL DWORD PTR [ECX + 018h]
hardware_00596a60_00596b05:
        JMP hardware_00596a60_00596adf
    }
}
__declspec(naked) void hardwareNative00596b08() {
    __asm {
hardware_00596b08_00596b08:
        SUB ESP, 018h
hardware_00596b08_00596b0b:
        FLD DWORD PTR [ESP + 01ch]
hardware_00596b08_00596b0f:
        FCOM DWORD PTR [hardwareData00900950]
hardware_00596b08_00596b15:
        FNSTSW AX
hardware_00596b08_00596b17:
        SAHF
hardware_00596b08_00596b18:
        JBE hardware_00596b08_00596b57
hardware_00596b08_00596b1a:
        FCOM DWORD PTR [hardwareData00900954]
hardware_00596b08_00596b20:
        FNSTSW AX
hardware_00596b08_00596b22:
        SAHF
hardware_00596b08_00596b23:
        JB hardware_00596b08_00596b2e
hardware_00596b08_00596b25:
        FSTP ST(0)
hardware_00596b08_00596b27:
        MOV EAX, 02710h
hardware_00596b08_00596b2c:
        JMP hardware_00596b08_00596b5e
hardware_00596b08_00596b2e:
        FLD DWORD PTR [hardwareData00900958]
hardware_00596b08_00596b34:
        FMULP ST(1), ST(0)
hardware_00596b08_00596b36:
        FNSTCW WORD PTR [ESP]
hardware_00596b08_00596b39:
        MOVZX EAX, WORD PTR [ESP]
hardware_00596b08_00596b3d:
        OR EAX, 0c00h
hardware_00596b08_00596b42:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00596b08_00596b46:
        FLDCW WORD PTR [ESP + 8]
hardware_00596b08_00596b4a:
        FISTP DWORD PTR [ESP + 010h]
hardware_00596b08_00596b4e:
        FLDCW WORD PTR [ESP]
hardware_00596b08_00596b51:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_00596b08_00596b55:
        JMP hardware_00596b08_00596b5e
hardware_00596b08_00596b57:
        FSTP ST(0)
hardware_00596b08_00596b59:
        MOV EAX, 0ffffd8f0h
hardware_00596b08_00596b5e:
        MOV DWORD PTR [ECX + 018h], EAX
hardware_00596b08_00596b61:
        ADD ESP, 018h
hardware_00596b08_00596b64:
        RET 4
    }
}
__declspec(naked) void hardwareNative00596b68() {
    __asm {
hardware_00596b68_00596b68:
        SUB ESP, 018h
hardware_00596b68_00596b6b:
        FLD DWORD PTR [ESP + 01ch]
hardware_00596b68_00596b6f:
        FCOM DWORD PTR [hardwareData0090095c]
hardware_00596b68_00596b75:
        FNSTSW AX
hardware_00596b68_00596b77:
        SAHF
hardware_00596b68_00596b78:
        JBE hardware_00596b68_00596bb7
hardware_00596b68_00596b7a:
        FCOM DWORD PTR [hardwareData00900960]
hardware_00596b68_00596b80:
        FNSTSW AX
hardware_00596b68_00596b82:
        SAHF
hardware_00596b68_00596b83:
        JB hardware_00596b68_00596b8e
hardware_00596b68_00596b85:
        FSTP ST(0)
hardware_00596b68_00596b87:
        MOV EAX, 02710h
hardware_00596b68_00596b8c:
        JMP hardware_00596b68_00596bbe
hardware_00596b68_00596b8e:
        FLD DWORD PTR [hardwareData00900964]
hardware_00596b68_00596b94:
        FMULP ST(1), ST(0)
hardware_00596b68_00596b96:
        FNSTCW WORD PTR [ESP]
hardware_00596b68_00596b99:
        MOVZX EAX, WORD PTR [ESP]
hardware_00596b68_00596b9d:
        OR EAX, 0c00h
hardware_00596b68_00596ba2:
        MOV DWORD PTR [ESP + 8], EAX
hardware_00596b68_00596ba6:
        FLDCW WORD PTR [ESP + 8]
hardware_00596b68_00596baa:
        FISTP DWORD PTR [ESP + 010h]
hardware_00596b68_00596bae:
        FLDCW WORD PTR [ESP]
hardware_00596b68_00596bb1:
        MOV EAX, DWORD PTR [ESP + 010h]
hardware_00596b68_00596bb5:
        JMP hardware_00596b68_00596bbe
hardware_00596b68_00596bb7:
        FSTP ST(0)
hardware_00596b68_00596bb9:
        MOV EAX, 0ffffd8f0h
hardware_00596b68_00596bbe:
        MOV DWORD PTR [ECX + 01ch], EAX
hardware_00596b68_00596bc1:
        ADD ESP, 018h
hardware_00596b68_00596bc4:
        RET 4
    }
}
__declspec(naked) void hardwareNative00596bc8() {
    __asm {
hardware_00596bc8_00596bc8:
        PUSH EBP
hardware_00596bc8_00596bc9:
        MOV EBP, ECX
hardware_00596bc8_00596bcb:
        MOV EAX, DWORD PTR [EBP]
hardware_00596bc8_00596bce:
        TEST EAX, EAX
hardware_00596bc8_00596bd0:
        JE hardware_00596bc8_00596be0
hardware_00596bc8_00596bd2:
        MOV EDX, DWORD PTR [EAX]
hardware_00596bc8_00596bd4:
        PUSH EAX
hardware_00596bc8_00596bd5:
        CALL DWORD PTR [EDX + 020h]
hardware_00596bc8_00596bd8:
        TEST EAX, EAX
hardware_00596bc8_00596bda:
        JL hardware_00596bc8_00596be2
hardware_00596bc8_00596bdc:
        MOV BYTE PTR [EBP + 011h], 0
hardware_00596bc8_00596be0:
        POP EBP
hardware_00596bc8_00596be1:
        RET
hardware_00596bc8_00596be2:
        MOV ECX, EAX
hardware_00596bc8_00596be4:
        CALL hardwareDiscardError
hardware_00596bc8_00596be9:
        JMP hardware_00596bc8_00596bdc
    }
}
__declspec(naked) void hardwareNative00596bec() {
    __asm {
hardware_00596bec_00596bec:
        ADD ECX, 4
hardware_00596bec_00596bef:
        CALL hardwareNative00596bc8
hardware_00596bec_00596bf4:
        RET
    }
}
__declspec(naked) void hardwareNative00596bf8() {
    __asm {
hardware_00596bf8_00596bf8:
        JMP DWORD PTR [hardwareImportDirectInput8Create]
    }
}
__declspec(naked) void hardwareNative00666108() {
    __asm {
hardware_00666108_00666108:
        MOV EAX, DWORD PTR [ECX + 094h]
hardware_00666108_0066610e:
        RET
    }
}
__declspec(naked) void hardwareNative007617c4() {
    __asm {
hardware_007617c4_007617c4:
        MOV DWORD PTR [ECX], offset hardwareTable009d8798
hardware_007617c4_007617ca:
        TEST BYTE PTR [ESP + 4], 1
hardware_007617c4_007617cf:
        JNE hardware_007617c4_007617d4
hardware_007617c4_007617d1:
        RET 4
hardware_007617c4_007617d4:
        CALL hardwareFreeAny
hardware_007617c4_007617d9:
        RET 4
    }
}
__declspec(naked) void hardwareNative0077c2bc() {
    __asm {
hardware_0077c2bc_0077c2bc:
        MOV EAX, DWORD PTR [ECX + 024h]
hardware_0077c2bc_0077c2bf:
        RET
    }
}
__declspec(naked) void hardwareNative00806bbc() {
    __asm {
hardware_00806bbc_00806bbc:
        MOV EAX, 3
hardware_00806bbc_00806bc1:
        RET
    }
}
