//Native 0048796c; complete source from output/garage_physical_step_and_recompute; source analysis only.
world_0048796c:
    PUSH EDI
world_0048796d:
    PUSH ESI
world_0048796e:
    PUSH EBX
world_0048796f:
    PUSH ESI
world_00487970:
    MOV EBX,ECX
world_00487972:
    MOV EAX,dword ptr [EBX + 0x250]
world_00487978:
    TEST EAX,0x801
world_0048797d:
    JNZ world_004879a4
world_0048797f:
    MOV ECX,dword ptr [EBX + 0x11c]
world_00487985:
    TEST ECX,ECX
world_00487987:
    JZ world_004879a9
world_00487989:
    MOV EAX,dword ptr [ECX]
world_0048798b:
    CALL dword ptr [EAX + 0x28]
world_0048798e:
    MOVZX EAX,AL
world_00487991:
    TEST EAX,EAX
world_00487993:
    JNZ world_0048799d
world_00487995:
    MOV EAX,dword ptr [EBX + 0x250]
world_0048799b:
    JMP world_004879a9
world_0048799d:
    MOV ECX,EBX
world_0048799f:
    CALL worldFlag800
world_004879a4:
    POP ECX
world_004879a5:
    POP EBX
world_004879a6:
    POP ESI
world_004879a7:
    POP EDI
world_004879a8:
    RET
world_004879a9:
    TEST AH,0x20
world_004879ac:
    JZ world_004879b3
world_004879ae:
    POP ECX
world_004879af:
    POP EBX
world_004879b0:
    POP ESI
world_004879b1:
    POP EDI
world_004879b2:
    RET
world_004879b3:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931244]
    MOV ECX,dword ptr [EDX]
    POP EDX
world_004879b9:
    LEA EDX,[ECX + -0x1]
world_004879bc:
    MOV EAX,EDX
world_004879be:
    TEST EDX,EDX
world_004879c0:
    JL world_004879e7
world_004879c2:
    PUSH EDX
    MOV EDX,dword ptr [worldReference00931248]
    MOV ESI,dword ptr [EDX]
    POP EDX
world_004879c8:
    LEA EDI,[EAX + EAX*0x1]
world_004879cb:
    ADD EDI,EDI
world_004879cd:
    MOV dword ptr [ESP],EBP
world_004879d0:
    LEA EBP,[ESI + EDI*0x1]
world_004879d3:
    CMP EBX,dword ptr [ESI + EAX*0x4]
world_004879d6:
    JZ world_00487a87
world_004879dc:
    ADD EDI,-0x4
world_004879df:
    DEC EAX
world_004879e0:
    TEST EAX,EAX
world_004879e2:
    JGE world_004879d0
world_004879e4:
    MOV EBP,dword ptr [ESP]
world_004879e7:
    MOV ECX,EBX
world_004879e9:
    CALL worldInsertSpatial
world_004879ee:
    XOR EDX,EDX
world_004879f0:
    MOV EAX,dword ptr [EBX + 0x250]
world_004879f6:
    OR EAX,0x1
world_004879f9:
    MOV dword ptr [EBX + 0x168],EDX
world_004879ff:
    AND EAX,0xf7ffffff
world_00487a04:
    MOV dword ptr [EBX + 0x16c],EDX
world_00487a0a:
    MOV dword ptr [EBX + 0x170],EDX
world_00487a10:
    MOV dword ptr [EBX + 0x174],EDX
world_00487a16:
    MOV dword ptr [EBX + 0x178],EDX
world_00487a1c:
    MOV dword ptr [EBX + 0x17c],EDX
world_00487a22:
    MOV dword ptr [EBX + 0x250],EAX
world_00487a28:
    MOV dword ptr [EBX + 0x260],EDX
world_00487a2e:
    MOV EDX,dword ptr [EBX + 0x1c0]
world_00487a34:
    DEC EDX
world_00487a35:
    TEST EDX,EDX
world_00487a37:
    JL world_00487a6c
world_00487a39:
    LEA EAX,[EDX + EDX*0x1]
world_00487a3c:
    ADD EAX,EAX
world_00487a3e:
    ADD EAX,EAX
world_00487a40:
    ADD EAX,EAX
world_00487a42:
    ADD EAX,EAX
world_00487a44:
    ADD EAX,EAX
world_00487a46:
    MOV ESI,dword ptr [EBX + 0x1c4]
world_00487a4c:
    MOV EDI,dword ptr [EAX + ESI*0x1 + 0x20]
world_00487a50:
    DEC EDX
world_00487a51:
    MOV dword ptr [EAX + ESI*0x1 + 0x2c],EDI
world_00487a55:
    MOV EDI,dword ptr [EAX + ESI*0x1 + 0x24]
world_00487a59:
    MOV dword ptr [EAX + ESI*0x1 + 0x30],EDI
world_00487a5d:
    MOV EDI,dword ptr [EAX + ESI*0x1 + 0x28]
world_00487a61:
    MOV dword ptr [EAX + ESI*0x1 + 0x34],EDI
world_00487a65:
    ADD EAX,-0x40
world_00487a68:
    TEST EDX,EDX
world_00487a6a:
    JGE world_00487a46
world_00487a6c:
    MOV EAX,dword ptr [EBX]
world_00487a6e:
    MOV ECX,EBX
world_00487a70:
    CALL dword ptr [EAX + 0x24]
world_00487a73:
    MOV EAX,dword ptr [EBX + 0x250]
world_00487a79:
    OR EAX,0x2
world_00487a7c:
    MOV dword ptr [EBX + 0x250],EAX
world_00487a82:
    POP ECX
world_00487a83:
    POP EBX
world_00487a84:
    POP ESI
world_00487a85:
    POP EDI
world_00487a86:
    RET
world_00487a87:
    MOV ESI,EBP
world_00487a89:
    MOV EBP,dword ptr [ESP]
world_00487a8c:
    MOV EDI,ECX
world_00487a8e:
    SUB EDI,EAX
world_00487a90:
    DEC EDI
world_00487a91:
    TEST EDI,EDI
world_00487a93:
    JLE world_00487ab8
world_00487a95:
    LEA EDI,[ESI + 0x4]
world_00487a98:
    LEA EDX,[ECX + ECX*0x1 + -0x2]
world_00487a9c:
    ADD EDX,EDX
world_00487a9e:
    NEG EAX
world_00487aa0:
    ADD EAX,EAX
world_00487aa2:
    ADD EAX,EAX
world_00487aa4:
    ADD EDX,EAX
world_00487aa6:
    PUSH EDX
world_00487aa7:
    PUSH EDI
world_00487aa8:
    PUSH ESI
world_00487aa9:
    CALL worldCopyBytes
world_00487aae:
    ADD ESP,0xc
world_00487ab1:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931244]
    MOV EDX,dword ptr [ECX]
    POP ECX
world_00487ab7:
    DEC EDX
world_00487ab8:
    PUSH ECX
    MOV ECX,dword ptr [worldReference00931244]
    MOV dword ptr [ECX],EDX
    POP ECX
world_00487abe:
    JMP world_004879e7
