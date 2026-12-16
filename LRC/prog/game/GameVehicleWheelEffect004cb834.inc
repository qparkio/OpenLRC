// Native 004cb834; complete source transcription from output/garage_wheel_effect_and_loader_helpers.
native_004cb834:
    PUSH EBP
native_004cb835:
    PUSH EBX
native_004cb836:
    SUB ESP,0x34
native_004cb839:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cb83f:
    TEST ECX,ECX
native_004cb841:
    JNZ native_004cb892
native_004cb843:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a4c]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cb849:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal0092a7c8]
    CMP EDX,dword ptr [ECX]
    POP ECX
native_004cb84f:
    JL native_004cb892
native_004cb851:
    DEC EDX
native_004cb852:
    TEST EDX,EDX
native_004cb854:
    JL native_004cb87e
native_004cb856:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a50]
    MOV EAX,[EDX]
    POP EDX
native_004cb85b:
    MOV ECX,dword ptr [EAX + EDX*0x4]
native_004cb85e:
    MOVZX EBX,byte ptr [ECX + 0x2]
native_004cb862:
    DEC EDX
native_004cb863:
    TEST EBX,EBX
native_004cb865:
    JZ native_004cb87a
native_004cb867:
    MOVZX EBX,byte ptr [ECX]
native_004cb86a:
    TEST EBX,EBX
native_004cb86c:
    JNZ native_004cb87a
native_004cb86e:
    MOVZX EBX,byte ptr [ECX + 0x1]
native_004cb872:
    TEST EBX,EBX
native_004cb874:
    JZ native_004cbaa6
native_004cb87a:
    TEST EDX,EDX
native_004cb87c:
    JGE native_004cb85b
native_004cb87e:
    XOR EAX,EAX
native_004cb880:
    TEST EAX,EAX
native_004cb882:
    JNZ native_004cb88c
native_004cb884:
    XOR EAX,EAX
native_004cb886:
    ADD ESP,0x34
native_004cb889:
    POP EBX
native_004cb88a:
    POP EBP
native_004cb88b:
    RET
native_004cb88c:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cb892:
    MOV dword ptr [ESP + 0x30],0x0
native_004cb89a:
    TEST ECX,ECX
native_004cb89c:
    JNZ native_004cba2b
native_004cb8a2:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal009b6a30]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cb8a8:
    MOV EAX,dword ptr [ECX]
native_004cb8aa:
    PUSH 0x50
native_004cb8ac:
    CALL dword ptr [EAX + 0x10]
native_004cb8af:
    TEST EAX,EAX
native_004cb8b1:
    JZ native_004cb973
native_004cb8b7:
    MOV EBP,0x7f7fffff
native_004cb8bc:
    MOV EDX,0xff7fffff
native_004cb8c1:
    XOR ECX,ECX
native_004cb8c3:
    MOV dword ptr [ESP + 0x24],EBP
native_004cb8c7:
    MOV dword ptr [ESP + 0x28],EBP
native_004cb8cb:
    MOV dword ptr [ESP + 0x2c],EBP
native_004cb8cf:
    MOV dword ptr [EAX + 0x4],0x7f7fffff
native_004cb8d6:
    MOV dword ptr [ESP + 0x18],EDX
native_004cb8da:
    MOV dword ptr [ESP + 0x1c],EDX
native_004cb8de:
    MOV dword ptr [ESP + 0x20],EDX
native_004cb8e2:
    MOV dword ptr [EAX + 0x10],0xff7fffff
native_004cb8e9:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal009b6a30]
    MOV EBX,dword ptr [EDX]
    POP EDX
native_004cb8ef:
    MOV dword ptr [EAX + 0x34],ECX
native_004cb8f2:
    MOV dword ptr [EAX + 0x2c],ECX
native_004cb8f5:
    MOV dword ptr [EAX + 0x38],EBX
native_004cb8f8:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal009b6a30]
    MOV EBX,dword ptr [EDX]
    POP EDX
native_004cb8fe:
    MOV dword ptr [EAX + 0x44],ECX
native_004cb901:
    MOV dword ptr [EAX + 0x40],ECX
native_004cb904:
    MOV dword ptr [EAX + 0x3c],ECX
native_004cb907:
    MOV dword ptr [EAX + 0x48],EBX
native_004cb90a:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a28]
    MOV EBX,dword ptr [EDX]
    POP EDX
native_004cb910:
    MOV byte ptr [EAX + 0x1],CL
native_004cb913:
    MOV byte ptr [EAX],CL
native_004cb915:
    MOV byte ptr [EAX + 0x2],CL
native_004cb918:
    MOV dword ptr [EAX + 0x4c],ECX
native_004cb91b:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a28]
    MOV dword ptr [EDX],EBX
    POP EDX
native_004cb921:
    MOV dword ptr [EAX + 0x30],ECX
native_004cb924:
    MOV dword ptr [ESP + 0xc],EBP
native_004cb928:
    MOV dword ptr [ESP + 0x10],EBP
native_004cb92c:
    MOV dword ptr [ESP + 0x14],EBP
native_004cb930:
    MOV dword ptr [EAX + 0x4],0x7f7fffff
native_004cb937:
    MOV dword ptr [EAX + 0x8],0x7f7fffff
native_004cb93e:
    MOV dword ptr [EAX + 0xc],0x7f7fffff
native_004cb945:
    MOV dword ptr [ESP],EDX
native_004cb948:
    MOV dword ptr [ESP + 0x4],EDX
native_004cb94c:
    MOV dword ptr [ESP + 0x8],EDX
native_004cb950:
    MOV dword ptr [EAX + 0x10],0xff7fffff
native_004cb957:
    MOV dword ptr [EAX + 0x14],0xff7fffff
native_004cb95e:
    MOV dword ptr [EAX + 0x18],0xff7fffff
native_004cb965:
    MOV dword ptr [EAX + 0x1c],ECX
native_004cb968:
    MOV dword ptr [EAX + 0x20],ECX
native_004cb96b:
    MOV dword ptr [EAX + 0x24],ECX
native_004cb96e:
    MOV dword ptr [EAX + 0x28],ECX
native_004cb971:
    JMP native_004cb975
native_004cb973:
    XOR EAX,EAX
native_004cb975:
    MOV dword ptr [ESP + 0x30],EAX
native_004cb979:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a4c]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cb97f:
    LEA EDX,[ECX + 0x1]
native_004cb982:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a48]
    MOV EAX,[EDX]
    POP EDX
native_004cb987:
    CMP EDX,EAX
native_004cb989:
    JG native_004cb9b1
native_004cb98b:
    ADD ECX,ECX
native_004cb98d:
    ADD ECX,ECX
native_004cb98f:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a50]
    ADD ECX,dword ptr [EDX]
    POP EDX
native_004cb995:
    MOV EAX,dword ptr [ESP + 0x30]
native_004cb999:
    MOV dword ptr [ECX],EAX
native_004cb99b:
    MOV EAX,dword ptr [ESP + 0x30]
native_004cb99f:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a4c]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cb9a5:
    INC EDX
native_004cb9a6:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a4c]
    MOV dword ptr [ECX],EDX
    POP ECX
native_004cb9ac:
    JMP native_004cba87
native_004cb9b1:
    JLE native_004cb9cd
native_004cb9b3:
    ADD ECX,0x8
native_004cb9b6:
    MOV EAX,0x80000001
native_004cb9bb:
    IMUL ECX
native_004cb9bd:
    ADD EDX,ECX
native_004cb9bf:
    SAR EDX,0x2
native_004cb9c2:
    SAR ECX,0x1f
native_004cb9c5:
    SUB EDX,ECX
native_004cb9c7:
    ADD EDX,EDX
native_004cb9c9:
    ADD EDX,EDX
native_004cb9cb:
    ADD EDX,EDX
native_004cb9cd:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a54]
    MOV EBX,dword ptr [EDX]
    POP EDX
native_004cb9d3:
    ADD EDX,EDX
native_004cb9d5:
    ADD EDX,EDX
native_004cb9d7:
    MOV EAX,dword ptr [EBX]
native_004cb9d9:
    MOV ECX,EBX
native_004cb9db:
    PUSH EDX
native_004cb9dc:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a50]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004cb9e2:
    CALL dword ptr [EAX + 0x20]
native_004cb9e5:
    MOV EBP,EAX
native_004cb9e7:
    MOV EDX,dword ptr [EBX]
native_004cb9e9:
    MOV ECX,EBX
native_004cb9eb:
    PUSH EBP
native_004cb9ec:
    CALL dword ptr [EDX + 0x8]
native_004cb9ef:
    TEST EBP,EBP
native_004cb9f1:
    JZ native_004cbab5
native_004cb9f7:
    SHR EAX,0x2
native_004cb9fa:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a4c]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cba00:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a48]
    MOV [EDX],EAX
    POP EDX
native_004cba05:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a50]
    MOV dword ptr [EDX],EBP
    POP EDX
native_004cba0b:
    ADD EDX,EDX
native_004cba0d:
    ADD EDX,EDX
native_004cba0f:
    ADD EBP,EDX
native_004cba11:
    MOV EDX,dword ptr [ESP + 0x30]
native_004cba15:
    MOV dword ptr [EBP],EDX
native_004cba18:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a4c]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cba1e:
    INC EDX
native_004cba1f:
    MOV EAX,dword ptr [ESP + 0x30]
native_004cba23:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a4c]
    MOV dword ptr [ECX],EDX
    POP ECX
native_004cba29:
    JMP native_004cba87
native_004cba2b:
    LEA EDX,[ECX + -0x1]
native_004cba2e:
    JLE native_004cbae6
native_004cba34:
    LEA EAX,[EDX + EDX*0x1]
native_004cba37:
    ADD EAX,EAX
native_004cba39:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a38]
    ADD EAX,dword ptr [EDX]
    POP EDX
native_004cba3f:
    MOV EAX,dword ptr [EAX]
native_004cba41:
    SUB ECX,EDX
native_004cba43:
    DEC ECX
native_004cba44:
    MOV dword ptr [ESP + 0x30],EAX
native_004cba48:
    TEST ECX,ECX
native_004cba4a:
    JLE native_004cba81
native_004cba4c:
    LEA EBX,[EDX + EDX*0x1]
native_004cba4f:
    ADD EBX,EBX
native_004cba51:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a38]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cba57:
    LEA EAX,[ECX + EBX*0x1]
native_004cba5a:
    LEA ECX,[ECX + EBX*0x1 + 0x4]
native_004cba5e:
    LEA EBP,[EDX + EDX*0x1]
native_004cba61:
    ADD EBP,EBP
native_004cba63:
    NEG EDX
native_004cba65:
    ADD EDX,EDX
native_004cba67:
    ADD EDX,EDX
native_004cba69:
    ADD EBP,EDX
native_004cba6b:
    PUSH EBP
native_004cba6c:
    PUSH ECX
native_004cba6d:
    PUSH EAX
native_004cba6e:
    CALL wheelCopyBytes
native_004cba73:
    ADD ESP,0xc
native_004cba76:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cba7c:
    DEC EDX
native_004cba7d:
    MOV EAX,dword ptr [ESP + 0x30]
native_004cba81:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a34]
    MOV dword ptr [ECX],EDX
    POP ECX
native_004cba87:
    MOV ECX,0x1
native_004cba8c:
    MOV byte ptr [EAX + 0x1],CL
native_004cba8f:
    MOV EDX,dword ptr [ESP + 0x30]
native_004cba93:
    MOV byte ptr [EDX],CL
native_004cba95:
    MOV EAX,dword ptr [ESP + 0x30]
native_004cba99:
    MOV byte ptr [EAX + 0x2],CL
native_004cba9c:
    MOV EAX,dword ptr [ESP + 0x30]
native_004cbaa0:
    ADD ESP,0x34
native_004cbaa3:
    POP EBX
native_004cbaa4:
    POP EBP
native_004cbaa5:
    RET
native_004cbaa6:
    CALL wheelReturnStorage
native_004cbaab:
    MOV EAX,0x1
native_004cbab0:
    JMP native_004cb880
native_004cbab5:
    LEA EAX,[ESP + 0x30]
native_004cbab9:
    MOV ECX,dword ptr [wheelGlobal00931a50]
native_004cbabe:
    MOV EDX,dword ptr [wheelGlobal00931a48]
native_004cbac3:
    PUSH 0x8
native_004cbac5:
    PUSH EAX
native_004cbac6:
    PUSH 0x4
native_004cbac8:
    PUSH 0x1
native_004cbaca:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a4c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004cbad0:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a54]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004cbad6:
    PUSH dword ptr [wheelGlobal00931a4c]
native_004cbadb:
    CALL wheelInsertArray
native_004cbae0:
    MOV EAX,dword ptr [ESP + 0x30]
native_004cbae4:
    JMP native_004cba87
native_004cbae6:
    XOR EAX,EAX
native_004cbae8:
    JMP native_004cba3f
