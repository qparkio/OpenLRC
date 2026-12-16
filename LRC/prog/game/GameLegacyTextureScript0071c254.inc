//Native 0071c254 from output/garage_bparser_input_and_hud_speed; complete source body and original ownership.
script_0071c254:
    PUSH EDI
script_0071c255:
    PUSH ESI
script_0071c256:
    PUSH EBP
script_0071c257:
    PUSH EBX
script_0071c258:
    PUSH ESI
script_0071c259:
    MOV EDX,dword ptr [ESP + 0x18]
script_0071c25d:
    TEST EDX,EDX
script_0071c25f:
    JZ script_0071c2bb
script_0071c261:
    XOR EAX,EAX
script_0071c263:
    MOV EBX,dword ptr [ECX + 0xc]
script_0071c266:
    TEST EBX,EBX
script_0071c268:
    MOV dword ptr [ESP],EBX
script_0071c26b:
    JLE script_0071c2bb
script_0071c26d:
    MOV EBX,dword ptr [ECX + 0x10]
script_0071c270:
    LEA ESI,[EAX + EAX*0x1]
script_0071c273:
    ADD ESI,ESI
script_0071c275:
    LEA ECX,[ESI + ESI*0x1]
script_0071c278:
    ADD ECX,ESI
script_0071c27a:
    MOV EBP,EAX
script_0071c27c:
    MOV EDI,dword ptr [ECX + EBX*0x1]
script_0071c27f:
    TEST EDI,EDI
script_0071c281:
    JZ script_0071c2b0
script_0071c283:
    MOV ESI,dword ptr [ESP + 0x18]
script_0071c287:
    MOV DL,byte ptr [EDI]
script_0071c289:
    CMP DL,byte ptr [ESI]
script_0071c28b:
    JNZ script_0071c2a7
script_0071c28d:
    OR DL,DL
script_0071c28f:
    JZ script_0071c2a3
script_0071c291:
    MOV DL,byte ptr [EDI + 0x1]
script_0071c294:
    CMP DL,byte ptr [ESI + 0x1]
script_0071c297:
    JNZ script_0071c2a7
script_0071c299:
    ADD EDI,0x2
script_0071c29c:
    ADD ESI,0x2
script_0071c29f:
    OR DL,DL
script_0071c2a1:
    JNZ script_0071c287
script_0071c2a3:
    XOR EAX,EAX
script_0071c2a5:
    JMP script_0071c2ac
script_0071c2a7:
    SBB EAX,EAX
script_0071c2a9:
    OR EAX,0x1
script_0071c2ac:
    TEST EAX,EAX
script_0071c2ae:
    JZ script_0071c2c8
script_0071c2b0:
    ADD ECX,0xc
script_0071c2b3:
    INC EBP
script_0071c2b4:
    MOV EDX,dword ptr [ESP]
script_0071c2b7:
    CMP EBP,EDX
script_0071c2b9:
    JL script_0071c27c
script_0071c2bb:
    MOV EAX,0xffffffff
script_0071c2c0:
    POP ECX
script_0071c2c1:
    POP EBX
script_0071c2c2:
    POP EBP
script_0071c2c3:
    POP ESI
script_0071c2c4:
    POP EDI
script_0071c2c5:
    RET 0x4
script_0071c2c8:
    MOV EAX,EBP
script_0071c2ca:
    POP ECX
script_0071c2cb:
    POP EBX
script_0071c2cc:
    POP EBP
script_0071c2cd:
    POP ESI
script_0071c2ce:
    POP EDI
script_0071c2cf:
    RET 0x4
