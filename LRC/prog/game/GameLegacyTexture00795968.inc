//Complete native 00795968 from output/garage_legacy_texture_decoder_and_string; source only.
texture_00795968:
    PUSH EDI
texture_00795969:
    PUSH ESI
texture_0079596a:
    PUSH EBP
texture_0079596b:
    PUSH EBX
texture_0079596c:
    PUSH ESI
texture_0079596d:
    MOV EBX,ECX
texture_0079596f:
    MOV ESI,dword ptr [ESP + 0x18]
texture_00795973:
    MOV EBP,dword ptr [ESP + 0x1c]
texture_00795977:
    MOV EDX,dword ptr [EBX + 0x4]
texture_0079597a:
    TEST EDX,EDX
texture_0079597c:
    JNZ texture_007959c7
texture_0079597e:
    CMP dword ptr [EBX],0x0
texture_00795981:
    JLE texture_0079598f
texture_00795983:
    MOV dword ptr [EBX + 0x4],0x1
texture_0079598a:
    MOV EDI,dword ptr [EBX + 0x8]
texture_0079598d:
    JMP texture_007959c1
texture_0079598f:
    MOV ECX,dword ptr [EBX + 0xc]
texture_00795992:
    MOV EAX,dword ptr [ECX]
texture_00795994:
    MOV dword ptr [ESP],ECX
texture_00795997:
    PUSH 0x1
texture_00795999:
    PUSH dword ptr [EBX + 0x8]
texture_0079599c:
    CALL dword ptr [EAX + 0x20]
texture_0079599f:
    MOV EDI,EAX
texture_007959a1:
    MOV ECX,dword ptr [ESP]
texture_007959a4:
    MOV EAX,dword ptr [ECX]
texture_007959a6:
    PUSH EDI
texture_007959a7:
    CALL dword ptr [EAX + 0x8]
texture_007959aa:
    TEST EDI,EDI
texture_007959ac:
    JZ texture_00795a4d
texture_007959b2:
    MOV dword ptr [EBX + 0x4],0x1
texture_007959b9:
    SHR EAX,0x0
texture_007959bc:
    MOV dword ptr [EBX],EAX
texture_007959be:
    MOV dword ptr [EBX + 0x8],EDI
texture_007959c1:
    MOV byte ptr [EDI],0x0
texture_007959c4:
    MOV EDX,dword ptr [EBX + 0x4]
texture_007959c7:
    TEST EBP,EBP
texture_007959c9:
    JLE texture_00795a5a
texture_007959cf:
    DEC EDX
texture_007959d0:
    LEA ECX,[EBX + 0x8]
texture_007959d3:
    LEA EAX,[EBX + 0x4]
texture_007959d6:
    PUSH 0x8
texture_007959d8:
    PUSH ESI
texture_007959d9:
    PUSH 0x1
texture_007959db:
    PUSH EBP
texture_007959dc:
    PUSH EDX
texture_007959dd:
    PUSH dword ptr [EBX + 0xc]
texture_007959e0:
    MOV EDX,EBX
texture_007959e2:
    PUSH EAX
texture_007959e3:
    CALL textureInsertArray
texture_007959e8:
    TEST ESI,ESI
texture_007959ea:
    JZ texture_007959f4
texture_007959ec:
    POP ECX
texture_007959ed:
    POP EBX
texture_007959ee:
    POP EBP
texture_007959ef:
    POP ESI
texture_007959f0:
    POP EDI
texture_007959f1:
    RET 0x8
texture_007959f4:
    TEST EAX,EAX
texture_007959f6:
    JL texture_007959ec
texture_007959f8:
    XOR EDX,EDX
texture_007959fa:
    CMP EBP,0x6
texture_007959fd:
    JL texture_00795a3b
texture_007959ff:
    LEA EDI,[EBP + -0x6]
texture_00795a02:
    LEA ESI,[EDX + EAX*0x1]
texture_00795a05:
    MOV EBP,dword ptr [EBX + 0x8]
texture_00795a08:
    MOV ECX,0x20
texture_00795a0d:
    ADD EDX,0x5
texture_00795a10:
    MOV byte ptr [EBP + ESI*0x1],CL
texture_00795a14:
    MOV EBP,dword ptr [EBX + 0x8]
texture_00795a17:
    MOV byte ptr [EBP + ESI*0x1 + 0x1],CL
texture_00795a1b:
    MOV EBP,dword ptr [EBX + 0x8]
texture_00795a1e:
    MOV byte ptr [EBP + ESI*0x1 + 0x2],CL
texture_00795a22:
    MOV EBP,dword ptr [EBX + 0x8]
texture_00795a25:
    MOV byte ptr [EBP + ESI*0x1 + 0x3],CL
texture_00795a29:
    MOV EBP,dword ptr [EBX + 0x8]
texture_00795a2c:
    MOV byte ptr [EBP + ESI*0x1 + 0x4],CL
texture_00795a30:
    ADD ESI,0x5
texture_00795a33:
    CMP EDX,EDI
texture_00795a35:
    JLE texture_00795a05
texture_00795a37:
    MOV EBP,dword ptr [ESP + 0x1c]
texture_00795a3b:
    LEA ECX,[EDX + EAX*0x1]
texture_00795a3e:
    MOV ESI,dword ptr [EBX + 0x8]
texture_00795a41:
    INC EDX
texture_00795a42:
    MOV byte ptr [ESI + ECX*0x1],0x20
texture_00795a46:
    INC ECX
texture_00795a47:
    CMP EDX,EBP
texture_00795a49:
    JL texture_00795a3e
texture_00795a4b:
    JMP texture_007959ec
texture_00795a4d:
    MOV EAX,0xffffffff
texture_00795a52:
    POP ECX
texture_00795a53:
    POP EBX
texture_00795a54:
    POP EBP
texture_00795a55:
    POP ESI
texture_00795a56:
    POP EDI
texture_00795a57:
    RET 0x8
texture_00795a5a:
    DEC EDX
texture_00795a5b:
    MOV EAX,EDX
texture_00795a5d:
    POP ECX
texture_00795a5e:
    POP EBX
texture_00795a5f:
    POP EBP
texture_00795a60:
    POP ESI
texture_00795a61:
    POP EDI
texture_00795a62:
    RET 0x8
