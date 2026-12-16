//Complete original0046aabc; recovery\native\output\garage_ground_leaves_and_damage_parameters\function_0046aabc.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046aabc:
    PUSH EDI
physicalRuntime_0046aabd:
    PUSH ESI
physicalRuntime_0046aabe:
    PUSH EBX
physicalRuntime_0046aabf:
    SUB ESP,0x8
physicalRuntime_0046aac2:
    MOV ESI,dword ptr [ESP + 0x18]
physicalRuntime_0046aac6:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_0046aacb:
    TEST EAX,EAX
physicalRuntime_0046aacd:
    JLE physicalRuntime_0046ab07
physicalRuntime_0046aacf:
    MOV EBX,dword ptr [ESI + 0x4]
physicalRuntime_0046aad2:
    LEA ECX,[EAX + EBX*0x1]
physicalRuntime_0046aad5:
    CMP ECX,dword ptr [ESI]
physicalRuntime_0046aad7:
    JLE physicalRuntime_0046ab07
physicalRuntime_0046aad9:
    MOV EDI,dword ptr [ESI + 0xc]
physicalRuntime_0046aadc:
    ADD EAX,EAX
physicalRuntime_0046aade:
    ADD EAX,EAX
physicalRuntime_0046aae0:
    ADD EBX,EBX
physicalRuntime_0046aae2:
    ADD EBX,EBX
physicalRuntime_0046aae4:
    ADD EAX,EBX
physicalRuntime_0046aae6:
    MOV EBX,dword ptr [EDI]
physicalRuntime_0046aae8:
    MOV ECX,EDI
physicalRuntime_0046aaea:
    PUSH EAX
physicalRuntime_0046aaeb:
    PUSH dword ptr [ESI + 0x8]
physicalRuntime_0046aaee:
    CALL dword ptr [EBX + 0x20]
physicalRuntime_0046aaf1:
    MOV EBX,EAX
physicalRuntime_0046aaf3:
    MOV EAX,dword ptr [EDI]
physicalRuntime_0046aaf5:
    MOV ECX,EDI
physicalRuntime_0046aaf7:
    PUSH EBX
physicalRuntime_0046aaf8:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_0046aafb:
    TEST EBX,EBX
physicalRuntime_0046aafd:
    JZ physicalRuntime_0046ab07
physicalRuntime_0046aaff:
    SHR EAX,0x2
physicalRuntime_0046ab02:
    MOV dword ptr [ESI],EAX
physicalRuntime_0046ab04:
    MOV dword ptr [ESI + 0x8],EBX
physicalRuntime_0046ab07:
    XOR EBX,EBX
physicalRuntime_0046ab09:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_0046ab0e:
    TEST EAX,EAX
physicalRuntime_0046ab10:
    JLE physicalRuntime_0046abd4
physicalRuntime_0046ab16:
    MOV dword ptr [ESP + 0x4],EBP
physicalRuntime_0046ab1a:
    MOV ECX,EBX
physicalRuntime_0046ab1c:
    CALL physicalRuntimeDependency004deaa0
physicalRuntime_0046ab21:
    CMP dword ptr [EAX + 0x94],0x0
physicalRuntime_0046ab28:
    JZ physicalRuntime_0046abc2
physicalRuntime_0046ab2e:
    MOV ECX,EBX
physicalRuntime_0046ab30:
    CALL physicalRuntimeDependency004deaa0
physicalRuntime_0046ab35:
    MOV EAX,dword ptr [EAX + 0x94]
physicalRuntime_0046ab3b:
    MOV EBP,dword ptr [ESI]
physicalRuntime_0046ab3d:
    MOV dword ptr [ESP],EAX
physicalRuntime_0046ab40:
    MOV EAX,dword ptr [ESI + 0x4]
physicalRuntime_0046ab43:
    LEA EDI,[EAX + 0x1]
physicalRuntime_0046ab46:
    CMP EDI,EBP
physicalRuntime_0046ab48:
    JG physicalRuntime_0046ab60
physicalRuntime_0046ab4a:
    LEA EDI,[EAX + EAX*0x1]
physicalRuntime_0046ab4d:
    ADD EDI,EDI
physicalRuntime_0046ab4f:
    ADD EDI,dword ptr [ESI + 0x8]
physicalRuntime_0046ab52:
    MOV EBP,dword ptr [ESP]
physicalRuntime_0046ab55:
    MOV dword ptr [EDI],EBP
physicalRuntime_0046ab57:
    MOV EDI,dword ptr [ESI + 0x4]
physicalRuntime_0046ab5a:
    INC EDI
physicalRuntime_0046ab5b:
    MOV dword ptr [ESI + 0x4],EDI
physicalRuntime_0046ab5e:
    JMP physicalRuntime_0046abbe
physicalRuntime_0046ab60:
    JLE physicalRuntime_0046ab7d
physicalRuntime_0046ab62:
    ADD EDI,0x7
physicalRuntime_0046ab65:
    MOV EAX,0x80000001
physicalRuntime_0046ab6a:
    IMUL EDI
physicalRuntime_0046ab6c:
    ADD EDX,EDI
physicalRuntime_0046ab6e:
    SAR EDX,0x2
physicalRuntime_0046ab71:
    SAR EDI,0x1f
physicalRuntime_0046ab74:
    SUB EDX,EDI
physicalRuntime_0046ab76:
    ADD EDX,EDX
physicalRuntime_0046ab78:
    ADD EDX,EDX
physicalRuntime_0046ab7a:
    LEA EDI,[EDX + EDX*0x1]
physicalRuntime_0046ab7d:
    MOV EBP,dword ptr [ESI + 0xc]
physicalRuntime_0046ab80:
    ADD EDI,EDI
physicalRuntime_0046ab82:
    ADD EDI,EDI
physicalRuntime_0046ab84:
    MOV EAX,dword ptr [EBP]
physicalRuntime_0046ab87:
    MOV ECX,EBP
physicalRuntime_0046ab89:
    PUSH EDI
physicalRuntime_0046ab8a:
    PUSH dword ptr [ESI + 0x8]
physicalRuntime_0046ab8d:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_0046ab90:
    MOV EDI,EAX
physicalRuntime_0046ab92:
    MOV EAX,dword ptr [EBP]
physicalRuntime_0046ab95:
    MOV ECX,EBP
physicalRuntime_0046ab97:
    PUSH EDI
physicalRuntime_0046ab98:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_0046ab9b:
    TEST EDI,EDI
physicalRuntime_0046ab9d:
    JZ physicalRuntime_0046ac0c
physicalRuntime_0046ab9f:
    SHR EAX,0x2
physicalRuntime_0046aba2:
    MOV EDX,dword ptr [ESI + 0x4]
physicalRuntime_0046aba5:
    MOV dword ptr [ESI],EAX
physicalRuntime_0046aba7:
    MOV EAX,EDX
physicalRuntime_0046aba9:
    MOV dword ptr [ESI + 0x8],EDI
physicalRuntime_0046abac:
    ADD EDX,EDX
physicalRuntime_0046abae:
    ADD EDX,EDX
physicalRuntime_0046abb0:
    ADD EDX,EDI
physicalRuntime_0046abb2:
    MOV EBP,dword ptr [ESP]
physicalRuntime_0046abb5:
    MOV dword ptr [EDX],EBP
physicalRuntime_0046abb7:
    MOV EDX,dword ptr [ESI + 0x4]
physicalRuntime_0046abba:
    INC EDX
physicalRuntime_0046abbb:
    MOV dword ptr [ESI + 0x4],EDX
physicalRuntime_0046abbe:
    TEST EAX,EAX
physicalRuntime_0046abc0:
    JL physicalRuntime_0046abdd
physicalRuntime_0046abc2:
    INC EBX
physicalRuntime_0046abc3:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_0046abc8:
    CMP EBX,EAX
physicalRuntime_0046abca:
    JL physicalRuntime_0046ab1a
physicalRuntime_0046abd0:
    MOV EBP,dword ptr [ESP + 0x4]
physicalRuntime_0046abd4:
    ADD ESP,0x8
physicalRuntime_0046abd7:
    POP EBX
physicalRuntime_0046abd8:
    POP ESI
physicalRuntime_0046abd9:
    POP EDI
physicalRuntime_0046abda:
    RET 0x4
physicalRuntime_0046abdd:
    MOV ECX,offset physicalRuntimeText009c74f0
physicalRuntime_0046abe2:
    MOV EDX,0x31
physicalRuntime_0046abe7:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0046abec:
    PUSH offset physicalRuntimeText009c752c
physicalRuntime_0046abf1:
    PUSH offset physicalRuntimeText009c7510
physicalRuntime_0046abf6:
    PUSH 0x31
physicalRuntime_0046abf8:
    PUSH offset physicalRuntimeText009c74f0
physicalRuntime_0046abfd:
    PUSH offset physicalRuntimeText009bdd44
physicalRuntime_0046ac02:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0046ac07:
    ADD ESP,0x14
physicalRuntime_0046ac0a:
    JMP physicalRuntime_0046abc2
physicalRuntime_0046ac0c:
    LEA ECX,[ESI + 0x8]
physicalRuntime_0046ac0f:
    LEA EBP,[ESI + 0x4]
physicalRuntime_0046ac12:
    LEA EAX,[ESP]
physicalRuntime_0046ac15:
    PUSH 0x8
physicalRuntime_0046ac17:
    MOV EDX,ESI
physicalRuntime_0046ac19:
    PUSH EAX
physicalRuntime_0046ac1a:
    PUSH 0x4
physicalRuntime_0046ac1c:
    PUSH 0x1
physicalRuntime_0046ac1e:
    PUSH dword ptr [ESI + 0x4]
physicalRuntime_0046ac21:
    PUSH dword ptr [ESI + 0xc]
physicalRuntime_0046ac24:
    PUSH EBP
physicalRuntime_0046ac25:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_0046ac2a:
    JMP physicalRuntime_0046abbe
