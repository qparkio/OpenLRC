//Native 0071ed8c from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071ed8c:
    PUSH EDI
script_0071ed8d:
    PUSH ESI
script_0071ed8e:
    PUSH EBP
script_0071ed8f:
    PUSH EBX
script_0071ed90:
    MOV ESI,ECX
script_0071ed92:
    XOR EDI,EDI
script_0071ed94:
    MOV EBP,dword ptr [ESI + 0x28]
script_0071ed97:
    DEC EBP
script_0071ed98:
    TEST EBP,EBP
script_0071ed9a:
    JLE script_0071ee34
script_0071eda0:
    LEA EBX,[ESI + 0x10]
script_0071eda3:
    MOV EAX,dword ptr [EBX + 0x8]
script_0071eda6:
    MOV EBP,dword ptr [ESI]
script_0071eda8:
    MOVZX EDX,byte ptr [EDI + EAX*0x1]
script_0071edac:
    PUSH EDX
script_0071edad:
    MOV ECX,ESI
script_0071edaf:
    CALL dword ptr [EBP + 0x54]
script_0071edb2:
    INC EDI
script_0071edb3:
    MOV EBP,dword ptr [ESI + 0x28]
script_0071edb6:
    DEC EBP
script_0071edb7:
    CMP EDI,EBP
script_0071edb9:
    JL script_0071eda3
script_0071edbb:
    MOV EAX,dword ptr [EBX + 0x4]
script_0071edbe:
    MOV EDX,EAX
script_0071edc0:
    SUB EDX,EBP
script_0071edc2:
    TEST EDX,EDX
script_0071edc4:
    JLE script_0071ede3
script_0071edc6:
    MOV EDI,dword ptr [EBX + 0x8]
script_0071edc9:
    LEA EDX,[EDI + EBP*0x1]
script_0071edcc:
    MOV ECX,EBP
script_0071edce:
    NEG ECX
script_0071edd0:
    LEA EAX,[ECX + EAX*0x1]
script_0071edd3:
    PUSH EAX
script_0071edd4:
    PUSH EDX
script_0071edd5:
    PUSH EDI
script_0071edd6:
    CALL scriptCopyBytes
script_0071eddb:
    ADD ESP,0xc
script_0071edde:
    MOV EDX,dword ptr [EBX + 0x4]
script_0071ede1:
    SUB EDX,EBP
script_0071ede3:
    MOV dword ptr [EBX + 0x4],EDX
script_0071ede6:
    CMP dword ptr [ESI + 0x24],0x0
script_0071edea:
    JLE script_0071edf8
script_0071edec:
    MOV dword ptr [ESI + 0x28],0x1
script_0071edf3:
    MOV EBX,dword ptr [ESI + 0x2c]
script_0071edf6:
    JMP script_0071ee27
script_0071edf8:
    MOV EBP,dword ptr [ESI + 0x30]
script_0071edfb:
    MOV EAX,dword ptr [EBP]
script_0071edfe:
    MOV ECX,EBP
script_0071ee00:
    PUSH 0x1
script_0071ee02:
    PUSH dword ptr [ESI + 0x2c]
script_0071ee05:
    CALL dword ptr [EAX + 0x20]
script_0071ee08:
    MOV EBX,EAX
script_0071ee0a:
    MOV EDX,dword ptr [EBP]
script_0071ee0d:
    MOV ECX,EBP
script_0071ee0f:
    PUSH EBX
script_0071ee10:
    CALL dword ptr [EDX + 0x8]
script_0071ee13:
    TEST EBX,EBX
script_0071ee15:
    JZ script_0071ee2f
script_0071ee17:
    MOV dword ptr [ESI + 0x28],0x1
script_0071ee1e:
    SHR EAX,0x0
script_0071ee21:
    MOV dword ptr [ESI + 0x24],EAX
script_0071ee24:
    MOV dword ptr [ESI + 0x2c],EBX
script_0071ee27:
    MOV byte ptr [EBX],0x0
script_0071ee2a:
    POP EBX
script_0071ee2b:
    POP EBP
script_0071ee2c:
    POP ESI
script_0071ee2d:
    POP EDI
script_0071ee2e:
    RET
script_0071ee2f:
    MOV EBX,dword ptr [ESI + 0x2c]
script_0071ee32:
    JMP script_0071ee27
script_0071ee34:
    LEA EBX,[ESI + 0x10]
script_0071ee37:
    JMP script_0071edbb
