// Native 004ca6c8; complete source transcription from output/garage_wheel_effect_and_loader_helpers.
native_004ca6c8:
    PUSH ESI
native_004ca6c9:
    PUSH EBX
native_004ca6ca:
    SUB ESP,0x1c
native_004ca6cd:
    MOV dword ptr [ESP + 0x18],ECX
native_004ca6d1:
    XOR EAX,EAX
native_004ca6d3:
    MOV EDX,dword ptr [ECX + 0x30]
native_004ca6d6:
    MOV byte ptr [ECX + 0x1],AL
native_004ca6d9:
    MOV byte ptr [ECX],AL
native_004ca6db:
    MOV byte ptr [ECX + 0x2],AL
native_004ca6de:
    MOV dword ptr [ECX + 0x4c],EAX
native_004ca6e1:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a28]
    SUB dword ptr [ECX],EDX
    POP ECX
native_004ca6e7:
    MOV EDX,0x7f7fffff
native_004ca6ec:
    MOV dword ptr [ECX + 0x30],EAX
native_004ca6ef:
    MOV dword ptr [ESP + 0xc],EDX
native_004ca6f3:
    MOV dword ptr [ESP + 0x10],EDX
native_004ca6f7:
    MOV dword ptr [ESP + 0x14],EDX
native_004ca6fb:
    MOV dword ptr [ECX + 0x4],0x7f7fffff
native_004ca702:
    MOV EDX,0xff7fffff
native_004ca707:
    MOV dword ptr [ECX + 0x8],0x7f7fffff
native_004ca70e:
    MOV dword ptr [ECX + 0xc],0x7f7fffff
native_004ca715:
    MOV dword ptr [ESP],EDX
native_004ca718:
    MOV dword ptr [ESP + 0x4],EDX
native_004ca71c:
    MOV dword ptr [ESP + 0x8],EDX
native_004ca720:
    MOV dword ptr [ECX + 0x10],0xff7fffff
native_004ca727:
    MOV dword ptr [ECX + 0x14],0xff7fffff
native_004ca72e:
    MOV dword ptr [ECX + 0x18],0xff7fffff
native_004ca735:
    MOV dword ptr [ECX + 0x1c],EAX
native_004ca738:
    MOV dword ptr [ECX + 0x20],EAX
native_004ca73b:
    MOV dword ptr [ECX + 0x24],EAX
native_004ca73e:
    MOV dword ptr [ECX + 0x28],EAX
native_004ca741:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
native_004ca747:
    LEA EDX,[ECX + 0x1]
native_004ca74a:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a30]
    MOV EAX,[EDX]
    POP EDX
native_004ca74f:
    CMP EDX,EAX
native_004ca751:
    JG native_004ca776
native_004ca753:
    ADD ECX,ECX
native_004ca755:
    ADD ECX,ECX
native_004ca757:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a38]
    ADD ECX,dword ptr [EDX]
    POP EDX
native_004ca75d:
    MOV EAX,dword ptr [ESP + 0x18]
native_004ca761:
    MOV dword ptr [ECX],EAX
native_004ca763:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004ca769:
    INC EDX
native_004ca76a:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a34]
    MOV dword ptr [ECX],EDX
    POP ECX
native_004ca770:
    ADD ESP,0x1c
native_004ca773:
    POP EBX
native_004ca774:
    POP ESI
native_004ca775:
    RET
native_004ca776:
    JLE native_004ca792
native_004ca778:
    ADD ECX,0x8
native_004ca77b:
    MOV EAX,0x80000001
native_004ca780:
    IMUL ECX
native_004ca782:
    ADD EDX,ECX
native_004ca784:
    SAR EDX,0x2
native_004ca787:
    SAR ECX,0x1f
native_004ca78a:
    SUB EDX,ECX
native_004ca78c:
    ADD EDX,EDX
native_004ca78e:
    ADD EDX,EDX
native_004ca790:
    ADD EDX,EDX
native_004ca792:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a3c]
    MOV ESI,dword ptr [EDX]
    POP EDX
native_004ca798:
    ADD EDX,EDX
native_004ca79a:
    ADD EDX,EDX
native_004ca79c:
    MOV EAX,dword ptr [ESI]
native_004ca79e:
    MOV ECX,ESI
native_004ca7a0:
    PUSH EDX
native_004ca7a1:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a38]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004ca7a7:
    CALL dword ptr [EAX + 0x20]
native_004ca7aa:
    MOV EBX,EAX
native_004ca7ac:
    MOV EDX,dword ptr [ESI]
native_004ca7ae:
    MOV ECX,ESI
native_004ca7b0:
    PUSH EBX
native_004ca7b1:
    CALL dword ptr [EDX + 0x8]
native_004ca7b4:
    TEST EBX,EBX
native_004ca7b6:
    JZ native_004ca7eb
native_004ca7b8:
    SHR EAX,0x2
native_004ca7bb:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004ca7c1:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a30]
    MOV [EDX],EAX
    POP EDX
native_004ca7c6:
    PUSH EDX
    MOV EDX,dword ptr [wheelGlobal00931a38]
    MOV dword ptr [EDX],EBX
    POP EDX
native_004ca7cc:
    ADD EDX,EDX
native_004ca7ce:
    ADD EDX,EDX
native_004ca7d0:
    ADD EBX,EDX
native_004ca7d2:
    MOV EDX,dword ptr [ESP + 0x18]
native_004ca7d6:
    MOV dword ptr [EBX],EDX
native_004ca7d8:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
native_004ca7de:
    INC EDX
native_004ca7df:
    PUSH ECX
    MOV ECX,dword ptr [wheelGlobal00931a34]
    MOV dword ptr [ECX],EDX
    POP ECX
native_004ca7e5:
    ADD ESP,0x1c
native_004ca7e8:
    POP EBX
native_004ca7e9:
    POP ESI
native_004ca7ea:
    RET
native_004ca7eb:
    LEA EAX,[ESP + 0x18]
native_004ca7ef:
    MOV ECX,dword ptr [wheelGlobal00931a38]
native_004ca7f4:
    MOV EDX,dword ptr [wheelGlobal00931a30]
native_004ca7f9:
    PUSH 0x8
native_004ca7fb:
    PUSH EAX
native_004ca7fc:
    PUSH 0x4
native_004ca7fe:
    PUSH 0x1
native_004ca800:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a34]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004ca806:
    PUSH EAX
    MOV EAX,dword ptr [wheelGlobal00931a3c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
native_004ca80c:
    PUSH dword ptr [wheelGlobal00931a34]
native_004ca811:
    CALL wheelInsertArray
native_004ca816:
    ADD ESP,0x1c
native_004ca819:
    POP EBX
native_004ca81a:
    POP ESI
native_004ca81b:
    RET
