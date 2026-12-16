//Native 00466878 00466878; source only from output/garage_effect_configuration_dependencies.
fx_00466878:
    PUSH EBP
fx_00466879:
    SUB ESP,0x18
fx_0046687c:
    MOV EBP,ECX
fx_0046687e:
    MOV ECX,dword ptr [ESP + 0x20]
fx_00466882:
    MOV EAX,0xff
fx_00466887:
    LEA EDX,[ESP]
fx_0046688a:
    MOV byte ptr [ESP + 0x4],AL
fx_0046688e:
    MOV byte ptr [ESP + 0x5],0x0
fx_00466893:
    MOV byte ptr [ESP + 0x6],AL
fx_00466897:
    MOV byte ptr [ESP + 0x7],AL
fx_0046689b:
    PUSH dword ptr [ESP + 0x4]
fx_0046689f:
    PUSH offset effectsText009c1434
fx_004668a4:
    PUSH EDX
fx_004668a5:
    CALL effectsBlockColor
fx_004668aa:
    MOV EAX,dword ptr [ESP]
fx_004668ad:
    MOV EDX,EAX
fx_004668af:
    SHR EDX,0x10
fx_004668b2:
    FLD dword ptr [effectsConstant008fa7bc]
fx_004668b8:
    MOVZX EDX,DL
fx_004668bb:
    MOV dword ptr [ESP + 0x8],EDX
fx_004668bf:
    MOV EDX,EAX
fx_004668c1:
    SHR EDX,0x8
fx_004668c4:
    FILD dword ptr [ESP + 0x8]
fx_004668c8:
    FDIV st(0), ST(1)
fx_004668ca:
    MOVZX EDX,DL
fx_004668cd:
    MOV dword ptr [ESP + 0x10],EDX
fx_004668d1:
    MOVZX EDX,AL
fx_004668d4:
    SHR EAX,0x18
fx_004668d7:
    FILD dword ptr [ESP + 0x10]
fx_004668db:
    FDIV st(0), ST(2)
fx_004668dd:
    MOV dword ptr [ESP + 0x10],EDX
fx_004668e1:
    FILD dword ptr [ESP + 0x10]
fx_004668e5:
    FDIV st(0), ST(3)
fx_004668e7:
    MOV dword ptr [ESP + 0x10],EAX
fx_004668eb:
    FILD dword ptr [ESP + 0x10]
fx_004668ef:
    FDIVRP ST(4), ST(0)
fx_004668f1:
    FXCH ST(2)
fx_004668f3:
    FSTP dword ptr [EBP + 0x130]
fx_004668f9:
    FSTP dword ptr [EBP + 0x134]
fx_004668ff:
    FSTP dword ptr [EBP + 0x138]
fx_00466905:
    FSTP dword ptr [EBP + 0x13c]
fx_0046690b:
    PUSH 0x3f000000
fx_00466910:
    PUSH offset effectsText009c6e30
fx_00466915:
    MOV ECX,dword ptr [ESP + 0x28]
fx_00466919:
    CALL effectsBlockReal
fx_0046691e:
    FDIVR dword ptr [effectsConstant008fa7c4]
fx_00466924:
    FSTP dword ptr [EBP + 0x140]
fx_0046692a:
    ADD ESP,0x18
fx_0046692d:
    POP EBP
fx_0046692e:
    RET 0x4
