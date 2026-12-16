//Native 00466934 00466934; source only from output/garage_effect_configuration_dependencies.
fx_00466934:
    PUSH EDI
fx_00466935:
    PUSH ESI
fx_00466936:
    PUSH EBP
fx_00466937:
    SUB ESP,0x3c
fx_0046693a:
    MOV EDI,ECX
fx_0046693c:
    MOV ESI,dword ptr [ESP + 0x4c]
fx_00466940:
    PUSH offset effectsText009c6db8
fx_00466945:
    MOV ECX,ESI
fx_00466947:
    PUSH offset effectsText009c6d6c
fx_0046694c:
    CALL effectsBlockString
fx_00466951:
    MOV EBP,EAX
fx_00466953:
    PUSH offset effectsText009c6dc8
fx_00466958:
    MOV ECX,ESI
fx_0046695a:
    PUSH offset effectsText009c6d8c
fx_0046695f:
    CALL effectsBlockString
fx_00466964:
    PUSH 0x1
fx_00466966:
    MOV ECX,EBP
fx_00466968:
    MOV EDX,EAX
fx_0046696a:
    PUSH offset effectsText009c6ddc
fx_0046696f:
    CALL effectsCreateEntity
fx_00466974:
    MOV dword ptr [EDI + 0x64],EAX
fx_00466977:
    MOV ECX,ESI
fx_00466979:
    PUSH 0x41a00000
fx_0046697e:
    PUSH offset effectsText009c6de8
fx_00466983:
    CALL effectsBlockReal
fx_00466988:
    FSTP dword ptr [EDI + 0x100]
fx_0046698e:
    MOV EAX,0x437f0000
fx_00466993:
    LEA EBP,[ESP + 0x24]
fx_00466997:
    MOV dword ptr [ESP + 0x30],EAX
fx_0046699b:
    LEA EDX,[ESP + 0x30]
fx_0046699f:
    MOV ECX,ESI
fx_004669a1:
    MOV dword ptr [ESP + 0x34],0x0
fx_004669a9:
    MOV dword ptr [ESP + 0x38],EAX
fx_004669ad:
    PUSH EDX
fx_004669ae:
    PUSH offset effectsText009c6df4
fx_004669b3:
    PUSH EBP
fx_004669b4:
    CALL effectsBlockPoint3
fx_004669b9:
    FLD dword ptr [effectsConstant008fa7cc]
fx_004669bf:
    MOV ECX,ESI
fx_004669c1:
    FLD dword ptr [ESP + 0x24]
fx_004669c5:
    FDIV st(0), ST(1)
fx_004669c7:
    FSTP dword ptr [ESP]
fx_004669ca:
    FLD dword ptr [ESP + 0x28]
fx_004669ce:
    FDIV st(0), ST(1)
fx_004669d0:
    FSTP dword ptr [ESP + 0x4]
fx_004669d4:
    FLD dword ptr [ESP + 0x2c]
fx_004669d8:
    FDIVRP ST(1), ST(0)
fx_004669da:
    FSTP dword ptr [ESP + 0x8]
fx_004669de:
    PUSH 0x3e4ccccd
fx_004669e3:
    PUSH offset effectsText009c6e00
fx_004669e8:
    CALL effectsBlockReal
fx_004669ed:
    FLD dword ptr [ESP]
fx_004669f0:
    MOV EAX,0x437f0000
fx_004669f5:
    LEA EBP,[ESP + 0xc]
fx_004669f9:
    FSTP dword ptr [EDI + 0x108]
fx_004669ff:
    LEA EDX,[ESP + 0x18]
fx_00466a03:
    MOV ECX,ESI
fx_00466a05:
    FLD dword ptr [ESP + 0x4]
fx_00466a09:
    FSTP dword ptr [EDI + 0x10c]
fx_00466a0f:
    FLD dword ptr [ESP + 0x8]
fx_00466a13:
    FSTP dword ptr [EDI + 0x110]
fx_00466a19:
    FSTP dword ptr [EDI + 0x114]
fx_00466a1f:
    MOV dword ptr [ESP + 0x18],EAX
fx_00466a23:
    MOV dword ptr [ESP + 0x1c],0x0
fx_00466a2b:
    MOV dword ptr [ESP + 0x20],EAX
fx_00466a2f:
    PUSH EDX
fx_00466a30:
    PUSH offset effectsText009c6e0c
fx_00466a35:
    PUSH EBP
fx_00466a36:
    CALL effectsBlockPoint3
fx_00466a3b:
    FLD dword ptr [effectsConstant008fa7cc]
fx_00466a41:
    MOV ECX,ESI
fx_00466a43:
    FLD dword ptr [ESP + 0xc]
fx_00466a47:
    FDIV st(0), ST(1)
fx_00466a49:
    FSTP dword ptr [ESP + 0x8]
fx_00466a4d:
    FLD dword ptr [ESP + 0x10]
fx_00466a51:
    FDIV st(0), ST(1)
fx_00466a53:
    FSTP dword ptr [ESP]
fx_00466a56:
    FLD dword ptr [ESP + 0x14]
fx_00466a5a:
    FDIVRP ST(1), ST(0)
fx_00466a5c:
    FSTP dword ptr [ESP + 0x4]
fx_00466a60:
    PUSH 0x3e4ccccd
fx_00466a65:
    PUSH offset effectsText009c6e18
fx_00466a6a:
    CALL effectsBlockReal
fx_00466a6f:
    FLD dword ptr [ESP + 0x8]
fx_00466a73:
    MOV ECX,ESI
fx_00466a75:
    FSTP dword ptr [EDI + 0x118]
fx_00466a7b:
    FLD dword ptr [ESP]
fx_00466a7e:
    FSTP dword ptr [EDI + 0x11c]
fx_00466a84:
    FLD dword ptr [ESP + 0x4]
fx_00466a88:
    FSTP dword ptr [EDI + 0x120]
fx_00466a8e:
    FSTP dword ptr [EDI + 0x124]
fx_00466a94:
    PUSH 0x41a00000
fx_00466a99:
    PUSH offset effectsText009c6e24
fx_00466a9e:
    CALL effectsBlockReal
fx_00466aa3:
    FDIV dword ptr [effectsConstant008fa7d8]
fx_00466aa9:
    FSTP dword ptr [EDI + 0x104]
fx_00466aaf:
    ADD ESP,0x3c
fx_00466ab2:
    POP EBP
fx_00466ab3:
    POP ESI
fx_00466ab4:
    POP EDI
fx_00466ab5:
    RET 0x4
