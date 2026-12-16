//Exact0046572c from original SHA256 809f75b584c6c06d16b0843903c9d98ce7e6c0bfa993eaff883ae0c053e9f724.
//All x87 register destinations are decoded from donor bytes; no executable donor calls.
    //0046572c 55
    PUSH EBP
    //0046572d 53
    PUSH EBX
    //0046572e 83ec20
    SUB ESP, 0X20
    //00465731 8bd9
    MOV EBX, ECX
    //00465733 68b86d9c00
    PUSH OFFSET physicalEffectsText009c6db8
    //00465738 8bcb
    MOV ECX, EBX
    //0046573a 686c6d9c00
    PUSH OFFSET physicalEffectsText009c6d6c
    //0046573f e89c1c2200
    CALL physicalEffectsBlockString
    //00465744 8be8
    MOV EBP, EAX
    //00465746 6824719c00
    PUSH OFFSET physicalEffectsText009c7124
    //0046574b 8bcb
    MOV ECX, EBX
    //0046574d 688c6d9c00
    PUSH OFFSET physicalEffectsText009c6d8c
    //00465752 e8891c2200
    CALL physicalEffectsBlockString
    //00465757 6a01
    PUSH 1
    //00465759 8bcd
    MOV ECX, EBP
    //0046575b 8bd0
    MOV EDX, EAX
    //0046575d 6844719c00
    PUSH OFFSET physicalEffectsText009c7144
    //00465762 e879082800
    CALL physicalEffectsCreate
    //00465767 a3940f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    MOV dword ptr [EDX + 0x0], EAX
    POP EDX
    //0046576c 8bcb
    MOV ECX, EBX
    //0046576e 6a0a
    PUSH 0XA
    //00465770 68c0e29b00
    PUSH OFFSET physicalEffectsText009be2c0
    //00465775 e83e1d2200
    CALL physicalEffectsBlockInteger
    //0046577a a3980f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    MOV dword ptr [EDX + 0x4], EAX
    POP EDX
    //0046577f 8bcb
    MOV ECX, EBX
    //00465781 6800008040
    PUSH 0X40800000
    //00465786 681c6c9c00
    PUSH OFFSET physicalEffectsText009c6c1c
    //0046578b e8941d2200
    CALL physicalEffectsBlockReal
    //00465790 d91d9c0f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSTP dword ptr [EDX + 0x8]
    POP EDX
    //00465796 8bcb
    MOV ECX, EBX
    //00465798 68246c9c00
    PUSH OFFSET physicalEffectsText009c6c24
    //0046579d e80e152200
    CALL physicalEffectsChild
    //004657a2 33d2
    XOR EDX, EDX
    //004657a4 b9a00f9300
    MOV ECX,dword ptr [physicalEffectsShockwaveStorage]
    LEA ECX,[ECX + 0xc]
    //004657a9 52
    PUSH EDX
    //004657aa 52
    PUSH EDX
    //004657ab 50
    PUSH EAX
    //004657ac e807552100
    CALL physicalEffectsVariation
    //004657b1 baff000000
    MOV EDX, 0XFF
    //004657b6 33c0
    XOR EAX, EAX
    //004657b8 8d6c2404
    LEA EBP, [ESP + 4]
    //004657bc 8854240c
    MOV byte ptr [ESP + 0XC], DL
    //004657c0 8bcb
    MOV ECX, EBX
    //004657c2 8844240d
    MOV byte ptr [ESP + 0XD], AL
    //004657c6 8844240e
    MOV byte ptr [ESP + 0XE], AL
    //004657ca 8854240f
    MOV byte ptr [ESP + 0XF], DL
    //004657ce ff74240c
    PUSH dword ptr [ESP + 0XC]
    //004657d2 6890e59b00
    PUSH OFFSET physicalEffectsText009be590
    //004657d7 55
    PUSH EBP
    //004657d8 e8af202200
    CALL physicalEffectsBlockColor
    //004657dd 8b6c2404
    MOV EBP, dword ptr [ESP + 4]
    //004657e1 8bc5
    MOV EAX, EBP
    //004657e3 c1e810
    SHR EAX, 0X10
    //004657e6 d90558a78f00
    FLD dword ptr [physicalEffectsColorDivisor]
    //004657ec 0fb6c0
    MOVZX EAX, AL
    //004657ef 8bd5
    MOV EDX, EBP
    //004657f1 89442410
    MOV dword ptr [ESP + 0X10], EAX
    //004657f5 c1ea08
    SHR EDX, 8
    //004657f8 0fb6d2
    MOVZX EDX, DL
    //004657fb db442410
    FILD dword ptr [ESP + 0X10]
    //004657ff d8f1
    FDIV ST(0), ST(1)
    //00465801 8bc5
    MOV EAX, EBP
    //00465803 25ff000000
    AND EAX, 0XFF
    //00465808 89542418
    MOV dword ptr [ESP + 0X18], EDX
    //0046580c c1ed18
    SHR EBP, 0X18
    //0046580f 8bcb
    MOV ECX, EBX
    //00465811 db442418
    FILD dword ptr [ESP + 0X18]
    //00465815 d8f2
    FDIV ST(0), ST(2)
    //00465817 89442418
    MOV dword ptr [ESP + 0X18], EAX
    //0046581b 33c0
    XOR EAX, EAX
    //0046581d db442418
    FILD dword ptr [ESP + 0X18]
    //00465821 d8f3
    FDIV ST(0), ST(3)
    //00465823 896c2418
    MOV dword ptr [ESP + 0X18], EBP
    //00465827 db442418
    FILD dword ptr [ESP + 0X18]
    //0046582b def4
    FDIVRP ST(4), ST(0)
    //0046582d d9ca
    FXCH ST(2)
    //0046582f d91da80f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSTP dword ptr [EDX + 0x14]
    POP EDX
    //00465835 d91dac0f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSTP dword ptr [EDX + 0x18]
    POP EDX
    //0046583b d91db00f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSTP dword ptr [EDX + 0x1c]
    POP EDX
    //00465841 d91db40f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSTP dword ptr [EDX + 0x20]
    POP EDX
    //00465847 88442408
    MOV byte ptr [ESP + 8], AL
    //0046584b 88442409
    MOV byte ptr [ESP + 9], AL
    //0046584f b8ff000000
    MOV EAX, 0XFF
    //00465854 8844240a
    MOV byte ptr [ESP + 0XA], AL
    //00465858 8844240b
    MOV byte ptr [ESP + 0XB], AL
    //0046585c 8d0424
    LEA EAX, [ESP]
    //0046585f ff742408
    PUSH dword ptr [ESP + 8]
    //00465863 6898e59b00
    PUSH OFFSET physicalEffectsText009be598
    //00465868 50
    PUSH EAX
    //00465869 e81e202200
    CALL physicalEffectsBlockColor
    //0046586e 8b0424
    MOV EAX, dword ptr [ESP]
    //00465871 8bd0
    MOV EDX, EAX
    //00465873 c1ea10
    SHR EDX, 0X10
    //00465876 d90558a78f00
    FLD dword ptr [physicalEffectsColorDivisor]
    //0046587c 0fb6d2
    MOVZX EDX, DL
    //0046587f 8be8
    MOV EBP, EAX
    //00465881 89542418
    MOV dword ptr [ESP + 0X18], EDX
    //00465885 c1ed08
    SHR EBP, 8
    //00465888 81e5ff000000
    AND EBP, 0XFF
    //0046588e db442418
    FILD dword ptr [ESP + 0X18]
    //00465892 d8f1
    FDIV ST(0), ST(1)
    //00465894 0fb6d0
    MOVZX EDX, AL
    //00465897 896c2418
    MOV dword ptr [ESP + 0X18], EBP
    //0046589b c1e818
    SHR EAX, 0X18
    //0046589e 8bcb
    MOV ECX, EBX
    //004658a0 db442418
    FILD dword ptr [ESP + 0X18]
    //004658a4 d8f2
    FDIV ST(0), ST(2)
    //004658a6 89542418
    MOV dword ptr [ESP + 0X18], EDX
    //004658aa db442418
    FILD dword ptr [ESP + 0X18]
    //004658ae d8f3
    FDIV ST(0), ST(3)
    //004658b0 89442418
    MOV dword ptr [ESP + 0X18], EAX
    //004658b4 db442418
    FILD dword ptr [ESP + 0X18]
    //004658b8 def4
    FDIVRP ST(4), ST(0)
    //004658ba d9ca
    FXCH ST(2)
    //004658bc d825a80f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSUB dword ptr [EDX + 0x14]
    POP EDX
    //004658c2 d9c9
    FXCH ST(1)
    //004658c4 d825ac0f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSUB dword ptr [EDX + 0x18]
    POP EDX
    //004658ca d9ca
    FXCH ST(2)
    //004658cc d825b00f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSUB dword ptr [EDX + 0x1c]
    POP EDX
    //004658d2 d9cb
    FXCH ST(3)
    //004658d4 d825b40f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSUB dword ptr [EDX + 0x20]
    POP EDX
    //004658da d9c9
    FXCH ST(1)
    //004658dc d91db80f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSTP dword ptr [EDX + 0x24]
    POP EDX
    //004658e2 d9c9
    FXCH ST(1)
    //004658e4 d91dbc0f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSTP dword ptr [EDX + 0x28]
    POP EDX
    //004658ea d9c9
    FXCH ST(1)
    //004658ec d91dc00f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSTP dword ptr [EDX + 0x2c]
    POP EDX
    //004658f2 d91dc40f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSTP dword ptr [EDX + 0x30]
    POP EDX
    //004658f8 6a00
    PUSH 0
    //004658fa 682c6c9c00
    PUSH OFFSET physicalEffectsText009c6c2c
    //004658ff e8201c2200
    CALL physicalEffectsBlockReal
    //00465904 d91dc80f9300
    PUSH EDX
    MOV EDX,dword ptr [physicalEffectsShockwaveStorage]
    FSTP dword ptr [EDX + 0x34]
    POP EDX
    //0046590a 83c420
    ADD ESP, 0X20
    //0046590d 5b
    POP EBX
    //0046590e 5d
    POP EBP
    //0046590f c3
    RET 
