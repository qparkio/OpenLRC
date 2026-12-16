//Native 0071e724 from output/garage_legacy_bparser_virtual_methods; complete source body and original ownership.
script_0071e724:
    PUSH EDI
script_0071e725:
    MOV EDX,dword ptr [ECX + 0x84]
script_0071e72b:
    CMP EDX,dword ptr [ECX + 0x5c]
script_0071e72e:
    JGE script_0071e76a
script_0071e730:
    MOV EAX,dword ptr [ECX + 0x60]
script_0071e733:
    LEA EDI,[EDX + EDX*0x4]
script_0071e736:
    MOV EAX,dword ptr [EAX + EDI*0x4 + 0x10]
script_0071e73a:
    TEST EAX,EAX
script_0071e73c:
    JL script_0071e771
script_0071e73e:
    MOV EDI,dword ptr [ECX + 0x8c]
script_0071e744:
    ADD EAX,EDI
script_0071e746:
    MOV EDI,dword ptr [ECX + 0x50]
script_0071e749:
    MOVZX EAX,byte ptr [EAX + EDI*0x1]
script_0071e74d:
    TEST EAX,EAX
script_0071e74f:
    JZ script_0071e75c
script_0071e751:
    INC EDX
script_0071e752:
    XOR EAX,EAX
script_0071e754:
    MOV dword ptr [ECX + 0x84],EDX
script_0071e75a:
    POP EDI
script_0071e75b:
    RET
script_0071e75c:
    INC EDX
script_0071e75d:
    MOV EAX,0x1
script_0071e762:
    MOV dword ptr [ECX + 0x84],EDX
script_0071e768:
    POP EDI
script_0071e769:
    RET
script_0071e76a:
    MOV EAX,0x1
script_0071e76f:
    POP EDI
script_0071e770:
    RET
script_0071e771:
    INC EDX
script_0071e772:
    MOV EAX,0x1
script_0071e777:
    MOV dword ptr [ECX + 0x84],EDX
script_0071e77d:
    POP EDI
script_0071e77e:
    RET
