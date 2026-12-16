//Native 0070f64c from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0070f64c:
    PUSH EBP
script_0070f64d:
    MOV EBP,ESP
script_0070f64f:
    PUSH -0x1
script_0070f651:
    PUSH offset lrcTextureScriptHandler0070f64c
script_0070f656:
    MOV EAX,FS:[0x0]
script_0070f65c:
    PUSH EAX
script_0070f65d:
    MOV dword ptr FS:[0x0],ESP
script_0070f664:
    SUB ESP,0x3c
script_0070f667:
    MOV dword ptr [EBP + -0x10],ESP
script_0070f66a:
    MOV dword ptr [EBP + -0x24],EDI
script_0070f66d:
    MOV dword ptr [EBP + -0x20],ESI
script_0070f670:
    MOV dword ptr [EBP + -0x1c],EBX
script_0070f673:
    MOV dword ptr [EBP + -0x18],ECX
script_0070f676:
    MOV dword ptr [EBP + -0x30],ECX
script_0070f679:
    MOV dword ptr [EBP + -0x4],0x0
script_0070f680:
    MOV dword ptr [EBP + -0x4],0x1
script_0070f687:
    MOV dword ptr [EBP + -0x4],0x2
script_0070f68e:
    MOV dword ptr [EBP + -0x4],0x3
script_0070f695:
    MOV dword ptr [EBP + -0x4],0x4
script_0070f69c:
    MOV dword ptr [EBP + -0x4],0x5
script_0070f6a3:
    MOV dword ptr [EBP + -0x4],0x4
script_0070f6aa:
    XOR EAX,EAX
script_0070f6ac:
    MOV EDX,ECX
script_0070f6ae:
    CMP dword ptr [EDX + 0x110],0x0
script_0070f6b5:
    MOV dword ptr [EBP + -0x14],EAX
script_0070f6b8:
    JLE script_0070f705
script_0070f6ba:
    MOV EAX,dword ptr [EBP + -0x14]
script_0070f6bd:
    LEA ECX,[EAX + EAX*0x1]
script_0070f6c0:
    ADD ECX,ECX
script_0070f6c2:
    ADD ECX,ECX
script_0070f6c4:
    ADD ECX,ECX
script_0070f6c6:
    MOV EDX,dword ptr [EBP + -0x18]
script_0070f6c9:
    ADD ECX,dword ptr [EDX + 0x114]
script_0070f6cf:
    MOV dword ptr [EBP + -0x28],ECX
script_0070f6d2:
    MOV dword ptr [EBP + -0x4],0x6
script_0070f6d9:
    MOV dword ptr [EBP + -0x4],0x4
script_0070f6e0:
    MOV EAX,dword ptr [EBP + -0x28]
script_0070f6e3:
    MOV EDX,dword ptr [EAX + 0x8]
script_0070f6e6:
    TEST EDX,EDX
script_0070f6e8:
    JZ script_0070f6f3
script_0070f6ea:
    MOV ECX,dword ptr [EAX + 0xc]
script_0070f6ed:
    MOV EAX,dword ptr [ECX]
script_0070f6ef:
    PUSH EDX
script_0070f6f0:
    CALL dword ptr [EAX + 0x24]
script_0070f6f3:
    MOV EAX,dword ptr [EBP + -0x14]
script_0070f6f6:
    INC EAX
script_0070f6f7:
    MOV EDX,dword ptr [EBP + -0x18]
script_0070f6fa:
    MOV dword ptr [EBP + -0x14],EAX
script_0070f6fd:
    CMP EAX,dword ptr [EDX + 0x110]
script_0070f703:
    JL script_0070f6ba
script_0070f705:
    MOV EAX,EDX
script_0070f707:
    MOV EDX,dword ptr [EAX + 0x114]
script_0070f70d:
    TEST EDX,EDX
script_0070f70f:
    JZ script_0070f71d
script_0070f711:
    MOV ECX,dword ptr [EAX + 0x118]
script_0070f717:
    MOV EBX,dword ptr [ECX]
script_0070f719:
    PUSH EDX
script_0070f71a:
    CALL dword ptr [EBX + 0x24]
script_0070f71d:
    MOV EAX,dword ptr [EBP + -0x18]
script_0070f720:
    LEA EDX,[EAX + 0xfc]
script_0070f726:
    MOV dword ptr [EBP + -0x38],EDX
script_0070f729:
    MOV dword ptr [EBP + -0x4],0x7
script_0070f730:
    MOV dword ptr [EBP + -0x4],0x3
script_0070f737:
    MOV EAX,dword ptr [EBP + -0x38]
script_0070f73a:
    MOV EDX,dword ptr [EAX + 0x8]
script_0070f73d:
    TEST EDX,EDX
script_0070f73f:
    JZ script_0070f74a
script_0070f741:
    MOV ECX,dword ptr [EAX + 0xc]
script_0070f744:
    MOV EAX,dword ptr [ECX]
script_0070f746:
    PUSH EDX
script_0070f747:
    CALL dword ptr [EAX + 0x24]
script_0070f74a:
    MOV EAX,dword ptr [EBP + -0x18]
script_0070f74d:
    LEA EDX,[EAX + 0xec]
script_0070f753:
    MOV dword ptr [EBP + -0x40],EDX
script_0070f756:
    MOV dword ptr [EBP + -0x4],0x8
script_0070f75d:
    MOV dword ptr [EBP + -0x4],0x2
script_0070f764:
    MOV EAX,dword ptr [EBP + -0x40]
script_0070f767:
    MOV EDX,dword ptr [EAX + 0x8]
script_0070f76a:
    TEST EDX,EDX
script_0070f76c:
    JZ script_0070f777
script_0070f76e:
    MOV ECX,dword ptr [EAX + 0xc]
script_0070f771:
    MOV EAX,dword ptr [ECX]
script_0070f773:
    PUSH EDX
script_0070f774:
    CALL dword ptr [EAX + 0x24]
script_0070f777:
    MOV EAX,dword ptr [EBP + -0x18]
script_0070f77a:
    LEA EDX,[EAX + 0xdc]
script_0070f780:
    MOV dword ptr [EBP + -0x48],EDX
script_0070f783:
    MOV dword ptr [EBP + -0x4],0x9
script_0070f78a:
    MOV dword ptr [EBP + -0x4],0x1
script_0070f791:
    MOV EAX,dword ptr [EBP + -0x48]
script_0070f794:
    MOV EDX,dword ptr [EAX + 0x8]
script_0070f797:
    TEST EDX,EDX
script_0070f799:
    JZ script_0070f7a4
script_0070f79b:
    MOV ECX,dword ptr [EAX + 0xc]
script_0070f79e:
    MOV EAX,dword ptr [ECX]
script_0070f7a0:
    PUSH EDX
script_0070f7a1:
    CALL dword ptr [EAX + 0x24]
script_0070f7a4:
    MOV dword ptr [EBP + -0x4],0x0
script_0070f7ab:
    MOV EAX,dword ptr [EBP + -0x18]
script_0070f7ae:
    LEA ECX,[EAX + 0xa8]
script_0070f7b4:
    CALL scriptNative0071bbb8
script_0070f7b9:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_0070f7c0:
    MOV ECX,dword ptr [EBP + -0x18]
script_0070f7c3:
    CALL scriptNative0071bd30
script_0070f7c8:
    TEST byte ptr [EBP + 0x8],0x1
script_0070f7cc:
    JNZ script_0070f7e7
script_0070f7ce:
    MOV EDI,dword ptr [EBP + -0x24]
script_0070f7d1:
    MOV ESI,dword ptr [EBP + -0x20]
script_0070f7d4:
    MOV EBX,dword ptr [EBP + -0x1c]
script_0070f7d7:
    MOV ECX,dword ptr [EBP + -0xc]
script_0070f7da:
    MOV dword ptr FS:[0x0],ECX
script_0070f7e1:
    MOV ESP,EBP
script_0070f7e3:
    POP EBP
script_0070f7e4:
    RET 0x4
script_0070f7e7:
    MOV ECX,dword ptr [EBP + -0x18]
script_0070f7ea:
    CALL scriptReleaseMemory
script_0070f7ef:
    JMP script_0070f7ce
