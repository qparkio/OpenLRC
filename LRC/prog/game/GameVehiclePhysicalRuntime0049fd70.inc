//Complete original0049fd70; recovery\native\output\garage_physical_runtime_tails\function_0049fd70.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0049fd70:
    PUSH EBX
physicalRuntime_0049fd71:
    SUB ESP,0xc
physicalRuntime_0049fd74:
    MOV EBX,ECX
physicalRuntime_0049fd76:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_0049fd7a:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_0049fd7e:
    MOV dword ptr [ESP + 0x4],ESI
physicalRuntime_0049fd82:
    MOV dword ptr [ESP],EDI
physicalRuntime_0049fd85:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0049fd89:
    JMP physicalRuntime_0049fd8f
physicalRuntime_0049fd8b:
    MOV EAX,dword ptr [ESI + EDI*0x4 + 0xc]
physicalRuntime_0049fd8f:
    TEST EAX,EAX
physicalRuntime_0049fd91:
    JL physicalRuntime_0049fe67
physicalRuntime_0049fd97:
    LEA EDI,[EAX + EAX*0x4]
physicalRuntime_0049fd9a:
    MOV ESI,dword ptr [EBX + 0x4a4]
physicalRuntime_0049fda0:
    MOVZX EAX,byte ptr [ESI + EDI*0x4 + 0x11]
physicalRuntime_0049fda5:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0049fda9:
    CMP EAX,0x2
physicalRuntime_0049fdac:
    FMUL dword ptr [physicalRuntimeConstant008faf84]
physicalRuntime_0049fdb2:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_0049fdb6:
    JZ physicalRuntime_0049fe49
physicalRuntime_0049fdbc:
    CMP EAX,0x1
physicalRuntime_0049fdbf:
    JZ physicalRuntime_0049fe16
physicalRuntime_0049fdc1:
    MOVZX EAX,byte ptr [ESI + EDI*0x4 + 0x12]
physicalRuntime_0049fdc6:
    CMP EAX,0x2
physicalRuntime_0049fdc9:
    JZ physicalRuntime_0049fd8b
physicalRuntime_0049fdcb:
    MOV EDX,ESI
physicalRuntime_0049fdcd:
    MOV ECX,EDI
physicalRuntime_0049fdcf:
    MOV ESI,dword ptr [ESP + 0x4]
physicalRuntime_0049fdd3:
    MOV EDI,dword ptr [ESP]
physicalRuntime_0049fdd6:
    CMP EAX,0x1
physicalRuntime_0049fdd9:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0049fddd:
    JZ physicalRuntime_0049fde8
physicalRuntime_0049fddf:
    FSTP ST(0)
physicalRuntime_0049fde1:
    ADD ESP,0xc
physicalRuntime_0049fde4:
    POP EBX
physicalRuntime_0049fde5:
    RET 0x8
physicalRuntime_0049fde8:
    MOV EAX,dword ptr [EDX + ECX*0x4 + 0xc]
physicalRuntime_0049fdec:
    LEA EDX,[EAX + EAX*0x4]
physicalRuntime_0049fdef:
    ADD EDX,EDX
physicalRuntime_0049fdf1:
    ADD EDX,EDX
physicalRuntime_0049fdf3:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_0049fdf6:
    ADD EAX,EAX
physicalRuntime_0049fdf8:
    ADD EAX,EAX
physicalRuntime_0049fdfa:
    ADD EAX,EAX
physicalRuntime_0049fdfc:
    SUB EAX,EDX
physicalRuntime_0049fdfe:
    MOV ECX,dword ptr [EBX + 0x4bc]
physicalRuntime_0049fe04:
    FLD dword ptr [EAX + ECX*0x1 + 0xd0]
physicalRuntime_0049fe0b:
    FADDP ST(1), ST(0)
physicalRuntime_0049fe0d:
    FST dword ptr [EAX + ECX*0x1 + 0xd0]
physicalRuntime_0049fe14:
    JMP physicalRuntime_0049fddf
physicalRuntime_0049fe16:
    MOV EAX,dword ptr [ESI + EDI*0x4 + 0x8]
physicalRuntime_0049fe1a:
    LEA EAX,[EAX + EAX*0x4]
physicalRuntime_0049fe1d:
    ADD EAX,EAX
physicalRuntime_0049fe1f:
    ADD EAX,EAX
physicalRuntime_0049fe21:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0049fe24:
    ADD EDX,EDX
physicalRuntime_0049fe26:
    ADD EDX,EDX
physicalRuntime_0049fe28:
    ADD EDX,EDX
physicalRuntime_0049fe2a:
    SUB EDX,EAX
physicalRuntime_0049fe2c:
    MOV EAX,dword ptr [EBX + 0x4bc]
physicalRuntime_0049fe32:
    FLD dword ptr [EDX + EAX*0x1 + 0xd0]
physicalRuntime_0049fe39:
    FADD dword ptr [ESP + 0x8]
physicalRuntime_0049fe3d:
    FSTP dword ptr [EDX + EAX*0x1 + 0xd0]
physicalRuntime_0049fe44:
    JMP physicalRuntime_0049fdc1
physicalRuntime_0049fe49:
    ADD ESP,-0x8
physicalRuntime_0049fe4c:
    MOV EAX,dword ptr [ESI + EDI*0x4 + 0x8]
physicalRuntime_0049fe50:
    MOV ECX,EBX
physicalRuntime_0049fe52:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_0049fe56:
    FSTP dword ptr [ESP]
physicalRuntime_0049fe59:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_0049fe5d:
    CALL physicalRuntime_0049fd70
physicalRuntime_0049fe62:
    JMP physicalRuntime_0049fdc1
physicalRuntime_0049fe67:
    MOV ESI,dword ptr [ESP + 0x4]
physicalRuntime_0049fe6b:
    MOV EDI,dword ptr [ESP]
physicalRuntime_0049fe6e:
    ADD ESP,0xc
physicalRuntime_0049fe71:
    POP EBX
physicalRuntime_0049fe72:
    RET 0x8
