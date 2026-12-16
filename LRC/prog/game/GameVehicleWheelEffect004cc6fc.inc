// Native 004cc6fc; complete source transcription from output/garage_wheel_effect_pool_startup.
native_004cc6fc:
    PUSH EBX
native_004cc6fd:
    SUB ESP,0x24
native_004cc700:
    XOR EAX,EAX
native_004cc702:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a5c]
    CMP dword ptr [EDX],0x0
    POP EDX
native_004cc709:
    JLE native_004cc724
native_004cc70b:
    MOV EBX,EAX
native_004cc70d:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a60]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cc713:
    MOV ECX,dword ptr [EDX + EBX*0x4]
native_004cc716:
    MOV EDX,dword ptr [ECX]
native_004cc718:
    CALL dword ptr [EDX + 0x4]
native_004cc71b:
    INC EBX
native_004cc71c:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a5c]
    CMP EBX,dword ptr [EDX]
    POP EDX
native_004cc722:
    JL native_004cc70d
native_004cc724:
    XOR EDX,EDX
native_004cc726:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a4c]
    MOV EAX,[EDX]
    POP EDX
native_004cc72b:
    TEST EAX,EAX
native_004cc72d:
    JLE native_004cc880
native_004cc733:
    MOV dword ptr [ESP + 0x4],ESI
native_004cc737:
    MOV EBX,EDX
native_004cc739:
    MOV dword ptr [ESP],EDI
native_004cc73c:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a50]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cc742:
    MOV EDX,dword ptr [ECX + EBX*0x4]
native_004cc745:
    MOVZX ESI,byte ptr [EDX + 0x2]
native_004cc749:
    TEST ESI,ESI
native_004cc74b:
    JZ native_004cc870
native_004cc751:
    MOV dword ptr [ESP + 0x20],EDX
native_004cc755:
    XOR EAX,EAX
native_004cc757:
    MOV ECX,dword ptr [EDX + 0x30]
native_004cc75a:
    MOV byte ptr [EDX + 0x1],AL
native_004cc75d:
    MOV ESI,0x7f7fffff
native_004cc762:
    MOV EDI,0xff7fffff
native_004cc767:
    MOV byte ptr [EDX],AL
native_004cc769:
    MOV byte ptr [EDX + 0x2],AL
native_004cc76c:
    MOV dword ptr [EDX + 0x4c],EAX
native_004cc76f:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a28]
    SUB dword ptr [EDX],ECX
    POP EDX
native_004cc775:
    MOV dword ptr [EDX + 0x30],EAX
native_004cc778:
    MOV dword ptr [ESP + 0x14],ESI
native_004cc77c:
    MOV dword ptr [ESP + 0x18],ESI
native_004cc780:
    MOV dword ptr [ESP + 0x1c],ESI
native_004cc784:
    MOV dword ptr [EDX + 0x4],0x7f7fffff
native_004cc78b:
    MOV dword ptr [EDX + 0x8],0x7f7fffff
native_004cc792:
    MOV dword ptr [EDX + 0xc],0x7f7fffff
native_004cc799:
    MOV dword ptr [ESP + 0x8],EDI
native_004cc79d:
    MOV dword ptr [ESP + 0xc],EDI
native_004cc7a1:
    MOV dword ptr [ESP + 0x10],EDI
native_004cc7a5:
    MOV dword ptr [EDX + 0x10],0xff7fffff
native_004cc7ac:
    MOV dword ptr [EDX + 0x14],0xff7fffff
native_004cc7b3:
    MOV dword ptr [EDX + 0x18],0xff7fffff
native_004cc7ba:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cc7c0:
    MOV dword ptr [EDX + 0x1c],EAX
native_004cc7c3:
    MOV dword ptr [EDX + 0x20],EAX
native_004cc7c6:
    MOV dword ptr [EDX + 0x24],EAX
native_004cc7c9:
    MOV dword ptr [EDX + 0x28],EAX
native_004cc7cc:
    LEA EDX,[ECX + 0x1]
native_004cc7cf:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a30]
    MOV EAX,[EDX]
    POP EDX
native_004cc7d4:
    CMP EDX,EAX
native_004cc7d6:
    JG native_004cc7fc
native_004cc7d8:
    ADD ECX,ECX
native_004cc7da:
    ADD ECX,ECX
native_004cc7dc:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a38]
    ADD ECX,dword ptr [EDX]
    POP EDX
native_004cc7e2:
    MOV EAX,dword ptr [ESP + 0x20]
native_004cc7e6:
    MOV dword ptr [ECX],EAX
native_004cc7e8:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cc7ee:
    INC EDX
native_004cc7ef:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a34]
    MOV dword ptr [ECX],EDX
    POP ECX
native_004cc7f5:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a4c]
    MOV EAX,[EDX]
    POP EDX
native_004cc7fa:
    JMP native_004cc870
native_004cc7fc:
    JLE native_004cc818
native_004cc7fe:
    ADD ECX,0x8
native_004cc801:
    MOV EAX,0x80000001
native_004cc806:
    IMUL ECX
native_004cc808:
    ADD EDX,ECX
native_004cc80a:
    SAR EDX,0x2
native_004cc80d:
    SAR ECX,0x1f
native_004cc810:
    SUB EDX,ECX
native_004cc812:
    ADD EDX,EDX
native_004cc814:
    ADD EDX,EDX
native_004cc816:
    ADD EDX,EDX
native_004cc818:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a3c]
    MOV EDI,dword ptr [EDX]
    POP EDX
native_004cc81e:
    ADD EDX,EDX
native_004cc820:
    ADD EDX,EDX
native_004cc822:
    MOV EAX,dword ptr [EDI]
native_004cc824:
    MOV ECX,EDI
native_004cc826:
    PUSH EDX
native_004cc827:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a38]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004cc82d:
    CALL dword ptr [EAX + 0x20]
native_004cc830:
    MOV ESI,EAX
native_004cc832:
    MOV EAX,dword ptr [EDI]
native_004cc834:
    MOV ECX,EDI
native_004cc836:
    PUSH ESI
native_004cc837:
    CALL dword ptr [EAX + 0x8]
native_004cc83a:
    TEST ESI,ESI
native_004cc83c:
    JZ native_004cc885
native_004cc83e:
    SHR EAX,0x2
native_004cc841:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cc847:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a30]
    MOV [EDX],EAX
    POP EDX
native_004cc84c:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a38]
    MOV dword ptr [EDX],ESI
    POP EDX
native_004cc852:
    ADD ECX,ECX
native_004cc854:
    ADD ECX,ECX
native_004cc856:
    ADD ESI,ECX
native_004cc858:
    MOV ECX,dword ptr [ESP + 0x20]
native_004cc85c:
    MOV dword ptr [ESI],ECX
native_004cc85e:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cc864:
    INC ECX
native_004cc865:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a4c]
    MOV EAX,[EDX]
    POP EDX
native_004cc86a:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a34]
    MOV dword ptr [EDX],ECX
    POP EDX
native_004cc870:
    INC EBX
native_004cc871:
    CMP EBX,EAX
native_004cc873:
    JL native_004cc73c
native_004cc879:
    MOV ESI,dword ptr [ESP + 0x4]
native_004cc87d:
    MOV EDI,dword ptr [ESP]
native_004cc880:
    ADD ESP,0x24
native_004cc883:
    POP EBX
native_004cc884:
    RET
native_004cc885:
    LEA EAX,[ESP + 0x20]
native_004cc889:
    MOV ECX,dword ptr [wheelGlobal00931a38]
native_004cc88e:
    MOV EDX,dword ptr [wheelGlobal00931a30]
native_004cc893:
    PUSH 0x8
native_004cc895:
    PUSH EAX
native_004cc896:
    PUSH 0x4
native_004cc898:
    PUSH 0x1
native_004cc89a:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a34]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004cc8a0:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a3c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004cc8a6:
    PUSH dword ptr [wheelGlobal00931a34]
native_004cc8ab:
    CALL wheelInsertArray
native_004cc8b0:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a4c]
    MOV EAX,[EDX]
    POP EDX
native_004cc8b5:
    JMP native_004cc870
