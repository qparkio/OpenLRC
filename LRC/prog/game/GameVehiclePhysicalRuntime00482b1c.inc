//Complete original00482b1c; recovery\native\output\contact_dispatch_and_score_owner\function_00482b1c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00482b1c:
    PUSH EDI
physicalRuntime_00482b1d:
    PUSH ESI
physicalRuntime_00482b1e:
    PUSH EBP
physicalRuntime_00482b1f:
    PUSH EBX
physicalRuntime_00482b20:
    SUB ESP,0x8
physicalRuntime_00482b23:
    MOV EBX,dword ptr [ECX + 0x18]
physicalRuntime_00482b26:
    DEC EBX
physicalRuntime_00482b27:
    MOV ESI,dword ptr [ESP + 0x1c]
physicalRuntime_00482b2b:
    MOV dword ptr [ESP],EBX
physicalRuntime_00482b2e:
    NOT EBX
physicalRuntime_00482b30:
    AND ESI,EBX
physicalRuntime_00482b32:
    MOV EBP,dword ptr [ESP + 0x20]
physicalRuntime_00482b36:
    AND EBP,EBX
physicalRuntime_00482b38:
    AND EBX,dword ptr [ESP + 0x24]
physicalRuntime_00482b3c:
    XOR EDI,EDI
physicalRuntime_00482b3e:
    MOV EDX,dword ptr [ECX + 0x8]
physicalRuntime_00482b41:
    TEST EDX,EDX
physicalRuntime_00482b43:
    JLE physicalRuntime_00482b71
physicalRuntime_00482b45:
    MOV EAX,dword ptr [ECX + 0xc]
physicalRuntime_00482b48:
    MOV dword ptr [ESP + 0x4],ECX
physicalRuntime_00482b4c:
    MOV ECX,dword ptr [EAX + EDI*0x4]
physicalRuntime_00482b4f:
    TEST ECX,ECX
physicalRuntime_00482b51:
    JZ physicalRuntime_00482b68
physicalRuntime_00482b53:
    CMP ESI,dword ptr [ECX + 0x20]
physicalRuntime_00482b56:
    JNZ physicalRuntime_00482b68
physicalRuntime_00482b58:
    CMP EBP,dword ptr [ECX + 0x24]
physicalRuntime_00482b5b:
    JNZ physicalRuntime_00482b68
physicalRuntime_00482b5d:
    CMP EBX,dword ptr [ECX + 0x28]
physicalRuntime_00482b60:
    JNZ physicalRuntime_00482b68
physicalRuntime_00482b62:
    MOV ECX,dword ptr [ESP + 0x4]
physicalRuntime_00482b66:
    JMP physicalRuntime_00482b71
physicalRuntime_00482b68:
    INC EDI
physicalRuntime_00482b69:
    CMP EDI,EDX
physicalRuntime_00482b6b:
    JL physicalRuntime_00482b4c
physicalRuntime_00482b6d:
    MOV ECX,dword ptr [ESP + 0x4]
physicalRuntime_00482b71:
    CMP EDI,EDX
physicalRuntime_00482b73:
    JL physicalRuntime_00482b81
physicalRuntime_00482b75:
    XOR EAX,EAX
physicalRuntime_00482b77:
    ADD ESP,0x8
physicalRuntime_00482b7a:
    POP EBX
physicalRuntime_00482b7b:
    POP EBP
physicalRuntime_00482b7c:
    POP ESI
physicalRuntime_00482b7d:
    POP EDI
physicalRuntime_00482b7e:
    RET 0xc
physicalRuntime_00482b81:
    MOV EAX,dword ptr [ECX + 0xc]
physicalRuntime_00482b84:
    MOV EBX,dword ptr [EAX + EDI*0x4]
physicalRuntime_00482b87:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_00482b8b:
    MOV EBP,dword ptr [ESP]
physicalRuntime_00482b8e:
    AND EDX,EBP
physicalRuntime_00482b90:
    MOV EAX,dword ptr [ESP + 0x20]
physicalRuntime_00482b94:
    AND EAX,EBP
physicalRuntime_00482b96:
    MOV ECX,dword ptr [ECX + 0x14]
physicalRuntime_00482b99:
    MOV ESI,0x1
physicalRuntime_00482b9e:
    AND EBP,dword ptr [ESP + 0x24]
physicalRuntime_00482ba2:
    MOV dword ptr [ESP],EBP
physicalRuntime_00482ba5:
    SHL ESI,CL
physicalRuntime_00482ba7:
    SAR ESI,0x1
physicalRuntime_00482ba9:
    CMP ESI,0x1
physicalRuntime_00482bac:
    JZ physicalRuntime_00482c12
physicalRuntime_00482bae:
    TEST ESI,EDX
physicalRuntime_00482bb0:
    JZ physicalRuntime_00482bb9
physicalRuntime_00482bb2:
    MOV ECX,0x1
physicalRuntime_00482bb7:
    JMP physicalRuntime_00482bbb
physicalRuntime_00482bb9:
    XOR ECX,ECX
physicalRuntime_00482bbb:
    TEST EAX,ESI
physicalRuntime_00482bbd:
    JZ physicalRuntime_00482bc6
physicalRuntime_00482bbf:
    MOV EBP,0x1
physicalRuntime_00482bc4:
    JMP physicalRuntime_00482bc8
physicalRuntime_00482bc6:
    XOR EBP,EBP
physicalRuntime_00482bc8:
    MOV EDI,dword ptr [ESP]
physicalRuntime_00482bcb:
    TEST EDI,ESI
physicalRuntime_00482bcd:
    JZ physicalRuntime_00482bd6
physicalRuntime_00482bcf:
    MOV EDI,0x1
physicalRuntime_00482bd4:
    JMP physicalRuntime_00482bd8
physicalRuntime_00482bd6:
    XOR EDI,EDI
physicalRuntime_00482bd8:
    ADD ECX,ECX
physicalRuntime_00482bda:
    ADD ECX,ECX
physicalRuntime_00482bdc:
    ADD EBX,ECX
physicalRuntime_00482bde:
    ADD EBP,EBP
physicalRuntime_00482be0:
    ADD EBP,EBP
physicalRuntime_00482be2:
    ADD EBP,EBP
physicalRuntime_00482be4:
    ADD EBX,EBP
physicalRuntime_00482be6:
    ADD EDI,EDI
physicalRuntime_00482be8:
    MOV ECX,dword ptr [EBX + EDI*0x8]
physicalRuntime_00482beb:
    TEST ECX,ECX
physicalRuntime_00482bed:
    JZ physicalRuntime_00482c06
physicalRuntime_00482bef:
    PUSH ESI
physicalRuntime_00482bf0:
    MOV EBX,dword ptr [ESP + 0x4]
physicalRuntime_00482bf4:
    PUSH EBX
physicalRuntime_00482bf5:
    PUSH EAX
physicalRuntime_00482bf6:
    PUSH EDX
physicalRuntime_00482bf7:
    CALL physicalRuntimeDependency0047418c
physicalRuntime_00482bfc:
    ADD ESP,0x8
physicalRuntime_00482bff:
    POP EBX
physicalRuntime_00482c00:
    POP EBP
physicalRuntime_00482c01:
    POP ESI
physicalRuntime_00482c02:
    POP EDI
physicalRuntime_00482c03:
    RET 0xc
physicalRuntime_00482c06:
    XOR EAX,EAX
physicalRuntime_00482c08:
    ADD ESP,0x8
physicalRuntime_00482c0b:
    POP EBX
physicalRuntime_00482c0c:
    POP EBP
physicalRuntime_00482c0d:
    POP ESI
physicalRuntime_00482c0e:
    POP EDI
physicalRuntime_00482c0f:
    RET 0xc
physicalRuntime_00482c12:
    AND EDX,0x1
physicalRuntime_00482c15:
    ADD EDX,EDX
physicalRuntime_00482c17:
    ADD EDX,EDX
physicalRuntime_00482c19:
    ADD EBX,EDX
physicalRuntime_00482c1b:
    AND EAX,0x1
physicalRuntime_00482c1e:
    ADD EAX,EAX
physicalRuntime_00482c20:
    ADD EAX,EAX
physicalRuntime_00482c22:
    ADD EAX,EAX
physicalRuntime_00482c24:
    MOV EDX,EBP
physicalRuntime_00482c26:
    AND EDX,0x1
physicalRuntime_00482c29:
    ADD EDX,EDX
physicalRuntime_00482c2b:
    ADD EDX,EDX
physicalRuntime_00482c2d:
    ADD EDX,EDX
physicalRuntime_00482c2f:
    ADD EDX,EDX
physicalRuntime_00482c31:
    ADD EAX,EDX
physicalRuntime_00482c33:
    MOV EAX,dword ptr [EAX + EBX*0x1]
physicalRuntime_00482c36:
    ADD ESP,0x8
physicalRuntime_00482c39:
    POP EBX
physicalRuntime_00482c3a:
    POP EBP
physicalRuntime_00482c3b:
    POP ESI
physicalRuntime_00482c3c:
    POP EDI
physicalRuntime_00482c3d:
    RET 0xc
