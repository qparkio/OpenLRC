//Complete original007a2674; source-only native general memory writer.
generalSave_007a2674:
    PUSH EBP
generalSave_007a2675:
    PUSH EBX
generalSave_007a2676:
    MOV EBP,ECX
generalSave_007a2678:
    MOV EBX,dword ptr [ESP + 0x10]
generalSave_007a267c:
    TEST EBX,EBX
generalSave_007a267e:
    JZ generalSave_007a26c9
generalSave_007a2680:
    MOV EAX,dword ptr [ESP + 0xc]
generalSave_007a2684:
    TEST EAX,EAX
generalSave_007a2686:
    JZ generalSave_007a26c9
generalSave_007a2688:
    MOV EDX,dword ptr [EBP + 0x24]
generalSave_007a268b:
    LEA EAX,[EBX + EDX*0x1]
generalSave_007a268e:
    CMP EAX,dword ptr [EBP + 0x1c]
generalSave_007a2691:
    JLE generalSave_007a269e
generalSave_007a2693:
    PUSH EAX
generalSave_007a2694:
    MOV ECX,EBP
generalSave_007a2696:
    CALL generalSaveNative007a25e0
generalSave_007a269b:
    MOV EDX,dword ptr [EBP + 0x24]
generalSave_007a269e:
    ADD EDX,dword ptr [EBP + 0x14]
generalSave_007a26a1:
    PUSH EBX
generalSave_007a26a2:
    MOV EAX,dword ptr [ESP + 0x10]
generalSave_007a26a6:
    PUSH EAX
generalSave_007a26a7:
    PUSH EDX
generalSave_007a26a8:
    CALL generalSaveCopyBytes
generalSave_007a26ad:
    MOV EDX,dword ptr [EBP + 0x24]
generalSave_007a26b0:
    ADD EDX,EBX
generalSave_007a26b2:
    MOV EAX,dword ptr [EBP + 0x18]
generalSave_007a26b5:
    MOV dword ptr [EBP + 0x24],EDX
generalSave_007a26b8:
    CMP EDX,EAX
generalSave_007a26ba:
    JG generalSave_007a26be
generalSave_007a26bc:
    MOV EDX,EAX
generalSave_007a26be:
    MOV dword ptr [EBP + 0x18],EDX
generalSave_007a26c1:
    ADD ESP,0xc
generalSave_007a26c4:
    POP EBX
generalSave_007a26c5:
    POP EBP
generalSave_007a26c6:
    RET 0x8
generalSave_007a26c9:
    POP EBX
generalSave_007a26ca:
    POP EBP
generalSave_007a26cb:
    RET 0x8
