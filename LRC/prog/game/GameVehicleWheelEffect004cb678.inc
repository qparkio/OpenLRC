// Native 004cb678; complete source transcription from output/garage_wheel_effect_and_loader_helpers.
native_004cb678:
    PUSH EDI
native_004cb679:
    PUSH ESI
native_004cb67a:
    PUSH EBP
native_004cb67b:
    PUSH EBX
native_004cb67c:
    SUB ESP,0x1c
native_004cb67f:
    XOR EDX,EDX
native_004cb681:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a4c]
    MOV EAX,[EDX]
    POP EDX
native_004cb686:
    DEC EAX
native_004cb687:
    TEST EAX,EAX
native_004cb689:
    JL native_004cb7f0
native_004cb68f:
    MOV EBP,EAX
native_004cb691:
    MOV EBX,EDX
native_004cb693:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a50]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cb699:
    MOV EDX,dword ptr [ECX + EBP*0x4]
native_004cb69c:
    MOVZX ESI,byte ptr [EDX + 0x2]
native_004cb6a0:
    DEC EBP
native_004cb6a1:
    TEST ESI,ESI
native_004cb6a3:
    JZ native_004cb7e8
native_004cb6a9:
    MOVZX ECX,byte ptr [EDX]
native_004cb6ac:
    TEST ECX,ECX
native_004cb6ae:
    JNZ native_004cb7e8
native_004cb6b4:
    MOVZX ECX,byte ptr [EDX + 0x1]
native_004cb6b8:
    TEST ECX,ECX
native_004cb6ba:
    JNZ native_004cb7e8
native_004cb6c0:
    ADD EBX,dword ptr [EDX + 0x30]
native_004cb6c3:
    MOV EAX,0x0
native_004cb6c8:
    MOV ESI,0x7f7fffff
native_004cb6cd:
    MOV EBX,0x0
native_004cb6d2:
    MOV EDI,0xff7fffff
native_004cb6d7:
    SETNZ BL
native_004cb6da:
    MOV dword ptr [ESP + 0x18],EDX
native_004cb6de:
    MOV byte ptr [EDX + 0x1],AL
native_004cb6e1:
    MOV ECX,dword ptr [EDX + 0x30]
native_004cb6e4:
    MOV byte ptr [EDX],AL
native_004cb6e6:
    MOV byte ptr [EDX + 0x2],AL
native_004cb6e9:
    MOV dword ptr [EDX + 0x4c],EAX
native_004cb6ec:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a28]
    SUB dword ptr [EDX],ECX
    POP EDX
native_004cb6f2:
    MOV dword ptr [EDX + 0x30],EAX
native_004cb6f5:
    MOV dword ptr [ESP + 0xc],ESI
native_004cb6f9:
    MOV dword ptr [ESP + 0x10],ESI
native_004cb6fd:
    MOV dword ptr [ESP + 0x14],ESI
native_004cb701:
    MOV dword ptr [EDX + 0x4],0x7f7fffff
native_004cb708:
    MOV dword ptr [EDX + 0x8],0x7f7fffff
native_004cb70f:
    MOV dword ptr [EDX + 0xc],0x7f7fffff
native_004cb716:
    MOV dword ptr [ESP],EDI
native_004cb719:
    MOV dword ptr [ESP + 0x4],EDI
native_004cb71d:
    MOV dword ptr [ESP + 0x8],EDI
native_004cb721:
    MOV dword ptr [EDX + 0x10],0xff7fffff
native_004cb728:
    MOV dword ptr [EDX + 0x14],0xff7fffff
native_004cb72f:
    MOV dword ptr [EDX + 0x18],0xff7fffff
native_004cb736:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cb73c:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a30]
    MOV ESI,dword ptr [EDX]
    POP EDX
native_004cb742:
    MOV dword ptr [EDX + 0x1c],EAX
native_004cb745:
    MOV dword ptr [EDX + 0x20],EAX
native_004cb748:
    MOV dword ptr [EDX + 0x24],EAX
native_004cb74b:
    MOV dword ptr [EDX + 0x28],EAX
native_004cb74e:
    LEA EDX,[ECX + 0x1]
native_004cb751:
    CMP EDX,ESI
native_004cb753:
    JG native_004cb774
native_004cb755:
    ADD ECX,ECX
native_004cb757:
    ADD ECX,ECX
native_004cb759:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a38]
    ADD ECX,dword ptr [EDX]
    POP EDX
native_004cb75f:
    MOV ESI,dword ptr [ESP + 0x18]
native_004cb763:
    MOV dword ptr [ECX],ESI
native_004cb765:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004cb76b:
    INC EDX
native_004cb76c:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a34]
    MOV dword ptr [ECX],EDX
    POP ECX
native_004cb772:
    JMP native_004cb7e3
native_004cb774:
    JLE native_004cb790
native_004cb776:
    ADD ECX,0x8
native_004cb779:
    MOV EAX,0x80000001
native_004cb77e:
    IMUL ECX
native_004cb780:
    ADD EDX,ECX
native_004cb782:
    SAR EDX,0x2
native_004cb785:
    SAR ECX,0x1f
native_004cb788:
    SUB EDX,ECX
native_004cb78a:
    ADD EDX,EDX
native_004cb78c:
    ADD EDX,EDX
native_004cb78e:
    ADD EDX,EDX
native_004cb790:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a3c]
    MOV EDI,dword ptr [EDX]
    POP EDX
native_004cb796:
    ADD EDX,EDX
native_004cb798:
    ADD EDX,EDX
native_004cb79a:
    MOV ESI,dword ptr [EDI]
native_004cb79c:
    MOV ECX,EDI
native_004cb79e:
    PUSH EDX
native_004cb79f:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a38]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004cb7a5:
    CALL dword ptr [ESI + 0x20]
native_004cb7a8:
    MOV ESI,EAX
native_004cb7aa:
    MOV EAX,dword ptr [EDI]
native_004cb7ac:
    MOV ECX,EDI
native_004cb7ae:
    PUSH ESI
native_004cb7af:
    CALL dword ptr [EAX + 0x8]
native_004cb7b2:
    TEST ESI,ESI
native_004cb7b4:
    JZ native_004cb7fa
native_004cb7b6:
    SHR EAX,0x2
native_004cb7b9:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cb7bf:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a30]
    MOV [EDX],EAX
    POP EDX
native_004cb7c4:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a38]
    MOV dword ptr [EDX],ESI
    POP EDX
native_004cb7ca:
    ADD ECX,ECX
native_004cb7cc:
    ADD ECX,ECX
native_004cb7ce:
    ADD ESI,ECX
native_004cb7d0:
    MOV ECX,dword ptr [ESP + 0x18]
native_004cb7d4:
    MOV dword ptr [ESI],ECX
native_004cb7d6:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004cb7dc:
    INC ECX
native_004cb7dd:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a34]
    MOV dword ptr [EDX],ECX
    POP EDX
native_004cb7e3:
    CMP EBX,0x2
native_004cb7e6:
    JGE native_004cb827
native_004cb7e8:
    TEST EBP,EBP
native_004cb7ea:
    JGE native_004cb693
native_004cb7f0:
    XOR EAX,EAX
native_004cb7f2:
    ADD ESP,0x1c
native_004cb7f5:
    POP EBX
native_004cb7f6:
    POP EBP
native_004cb7f7:
    POP ESI
native_004cb7f8:
    POP EDI
native_004cb7f9:
    RET
native_004cb7fa:
    LEA ESI,[ESP + 0x18]
native_004cb7fe:
    MOV ECX,dword ptr [wheelGlobal00931a38]
native_004cb803:
    MOV EDX,dword ptr [wheelGlobal00931a30]
native_004cb808:
    PUSH 0x8
native_004cb80a:
    PUSH ESI
native_004cb80b:
    PUSH 0x4
native_004cb80d:
    PUSH 0x1
native_004cb80f:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a34]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004cb815:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a3c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004cb81b:
    PUSH dword ptr [wheelGlobal00931a34]
native_004cb820:
    CALL wheelInsertArray
native_004cb825:
    JMP native_004cb7e3
native_004cb827:
    MOV EAX,0x1
native_004cb82c:
    ADD ESP,0x1c
native_004cb82f:
    POP EBX
native_004cb830:
    POP EBP
native_004cb831:
    POP ESI
native_004cb832:
    POP EDI
native_004cb833:
    RET
