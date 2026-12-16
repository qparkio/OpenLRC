//Complete native 007a48d0 from output/garage_legacy_texture_native_dependencies; source only.
texture_007a48d0:
    PUSH EDI
texture_007a48d1:
    PUSH ESI
texture_007a48d2:
    PUSH EBP
texture_007a48d3:
    PUSH EBX
texture_007a48d4:
    MOV EBX,ECX
texture_007a48d6:
    MOV EBP,dword ptr [ESP + 0x18]
texture_007a48da:
    MOV ESI,dword ptr [ESP + 0x1c]
texture_007a48de:
    MOV EDI,dword ptr [EBX]
texture_007a48e0:
    MOV ECX,EBX
texture_007a48e2:
    PUSH EBP
texture_007a48e3:
    PUSH dword ptr [ESP + 0x18]
texture_007a48e7:
    CALL textureResizeGray
texture_007a48ec:
    TEST EAX,EAX
texture_007a48ee:
    JZ texture_007a490c
texture_007a48f0:
    CMP EDI,dword ptr [EBX]
texture_007a48f2:
    JZ texture_007a4900
texture_007a48f4:
    TEST ESI,ESI
texture_007a48f6:
    JZ texture_007a4915
texture_007a48f8:
    MOV EAX,dword ptr [ESI]
texture_007a48fa:
    MOV ECX,ESI
texture_007a48fc:
    PUSH EDI
texture_007a48fd:
    CALL dword ptr [EAX + 0x24]
texture_007a4900:
    MOV EAX,0x1
texture_007a4905:
    POP EBX
texture_007a4906:
    POP EBP
texture_007a4907:
    POP ESI
texture_007a4908:
    POP EDI
texture_007a4909:
    RET 0xc
texture_007a490c:
    XOR EAX,EAX
texture_007a490e:
    POP EBX
texture_007a490f:
    POP EBP
texture_007a4910:
    POP ESI
texture_007a4911:
    POP EDI
texture_007a4912:
    RET 0xc
texture_007a4915:
    MOV ESI,EBP
texture_007a4917:
    JMP texture_007a48f8
