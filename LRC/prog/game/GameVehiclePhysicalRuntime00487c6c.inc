//Complete original00487c6c; recovery\native\output\garage_physical_lifecycle_tables\function_00487c6c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00487c6c:
    PUSH EDI
physicalRuntime_00487c6d:
    PUSH ESI
physicalRuntime_00487c6e:
    PUSH EBP
physicalRuntime_00487c6f:
    PUSH EBX
physicalRuntime_00487c70:
    PUSH ESI
physicalRuntime_00487c71:
    MOV EBX,ECX
physicalRuntime_00487c73:
    MOV EDI,dword ptr [ESP + 0x18]
physicalRuntime_00487c77:
    MOV ESI,dword ptr [ESP + 0x20]
physicalRuntime_00487c7b:
    MOV EBP,dword ptr [ESP + 0x24]
physicalRuntime_00487c7f:
    MOV byte ptr [EBX + 0x18],0x1
physicalRuntime_00487c83:
    CALL Native00467b30
physicalRuntime_00487c88:
    MOV dword ptr [EBX + 0x234],EAX
physicalRuntime_00487c8e:
    TEST EBP,EBP
physicalRuntime_00487c90:
    JNZ physicalRuntime_00487c97
physicalRuntime_00487c92:
    MOV EBP,offset physicalRuntimeText009bc694
physicalRuntime_00487c97:
    TEST ESI,ESI
physicalRuntime_00487c99:
    JZ physicalRuntime_00487ca3
physicalRuntime_00487c9b:
    PUSH EBP
physicalRuntime_00487c9c:
    MOV ECX,ESI
physicalRuntime_00487c9e:
    CALL physicalRuntimeDependency007990a8
physicalRuntime_00487ca3:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00487ca5:
    MOV ECX,EBX
physicalRuntime_00487ca7:
    PUSH ESI
physicalRuntime_00487ca8:
    CALL dword ptr [EAX + 0xa8]
physicalRuntime_00487cae:
    TEST ESI,ESI
physicalRuntime_00487cb0:
    JZ physicalRuntime_00487cba
physicalRuntime_00487cb2:
    PUSH EBP
physicalRuntime_00487cb3:
    MOV ECX,ESI
physicalRuntime_00487cb5:
    CALL physicalRuntimeDependency007990a8
physicalRuntime_00487cba:
    MOV EAX,dword ptr [EBX + 0x114]
physicalRuntime_00487cc0:
    MOV ECX,EBX
physicalRuntime_00487cc2:
    MOV dword ptr [EBX + 0x110],EAX
physicalRuntime_00487cc8:
    MOV EDX,dword ptr [EDI + 0x44]
physicalRuntime_00487ccb:
    MOV dword ptr [EBX + 0x1c],EDX
physicalRuntime_00487cce:
    MOV EAX,dword ptr [EDI + 0x48]
physicalRuntime_00487cd1:
    MOV dword ptr [EBX + 0x20],EAX
physicalRuntime_00487cd4:
    MOV EAX,dword ptr [EDI + 0x4c]
physicalRuntime_00487cd7:
    MOV dword ptr [EBX + 0x24],EAX
physicalRuntime_00487cda:
    MOV EAX,dword ptr [EDI + 0x50]
physicalRuntime_00487cdd:
    MOV dword ptr [EBX + 0x28],EAX
physicalRuntime_00487ce0:
    MOV EAX,dword ptr [EDI + 0x54]
physicalRuntime_00487ce3:
    MOV dword ptr [EBX + 0x2c],EAX
physicalRuntime_00487ce6:
    MOV EAX,dword ptr [EDI + 0x58]
physicalRuntime_00487ce9:
    MOV dword ptr [EBX + 0x30],EAX
physicalRuntime_00487cec:
    MOV EAX,dword ptr [EDI + 0x5c]
physicalRuntime_00487cef:
    MOV dword ptr [EBX + 0x34],EAX
physicalRuntime_00487cf2:
    MOV EAX,dword ptr [EDI + 0x60]
physicalRuntime_00487cf5:
    MOV dword ptr [EBX + 0x38],EAX
physicalRuntime_00487cf8:
    MOV EAX,dword ptr [EDI + 0x64]
physicalRuntime_00487cfb:
    MOV dword ptr [EBX + 0x3c],EAX
physicalRuntime_00487cfe:
    MOV EAX,dword ptr [EDI + 0x68]
physicalRuntime_00487d01:
    MOV dword ptr [EBX + 0x40],EAX
physicalRuntime_00487d04:
    MOV EAX,dword ptr [EDI + 0x6c]
physicalRuntime_00487d07:
    MOV dword ptr [EBX + 0x44],EAX
physicalRuntime_00487d0a:
    MOV EAX,dword ptr [EDI + 0x70]
physicalRuntime_00487d0d:
    MOV dword ptr [EBX + 0x48],EAX
physicalRuntime_00487d10:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00487d12:
    PUSH 0x0
physicalRuntime_00487d14:
    PUSH EDI
physicalRuntime_00487d15:
    CALL dword ptr [EAX + 0x9c]
physicalRuntime_00487d1b:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00487d1d:
    MOV ECX,EBX
physicalRuntime_00487d1f:
    PUSH 0x0
physicalRuntime_00487d21:
    PUSH EDI
physicalRuntime_00487d22:
    CALL dword ptr [EAX + 0xa0]
physicalRuntime_00487d28:
    PUSH ESI
physicalRuntime_00487d29:
    MOV ECX,EBX
physicalRuntime_00487d2b:
    CALL Native00487ed4
physicalRuntime_00487d30:
    MOV ECX,dword ptr [ESP + 0x1c]
physicalRuntime_00487d34:
    CALL Native00488150
physicalRuntime_00487d39:
    MOV dword ptr [EBX + 0x230],EAX
physicalRuntime_00487d3f:
    XOR EDX,EDX
physicalRuntime_00487d41:
    XOR EDI,EDI
physicalRuntime_00487d43:
    FLD dword ptr [physicalRuntimeConstant008fab64]
physicalRuntime_00487d49:
    CMP dword ptr [EBX + 0x1c0],0x0
physicalRuntime_00487d50:
    FLD dword ptr [physicalRuntimeConstant008fab64]
physicalRuntime_00487d56:
    MOV dword ptr [EBX + 0x220],EDX
physicalRuntime_00487d5c:
    JLE physicalRuntime_00487d87
physicalRuntime_00487d5e:
    LEA EAX,[EDI + EDI*0x1]
physicalRuntime_00487d61:
    ADD EAX,EAX
physicalRuntime_00487d63:
    ADD EAX,EAX
physicalRuntime_00487d65:
    ADD EAX,EAX
physicalRuntime_00487d67:
    ADD EAX,EAX
physicalRuntime_00487d69:
    ADD EAX,EAX
physicalRuntime_00487d6b:
    MOV ECX,dword ptr [EBX + 0x1c4]
physicalRuntime_00487d71:
    INC EDI
physicalRuntime_00487d72:
    FADD dword ptr [EAX + ECX*0x1 + 0x38]
physicalRuntime_00487d76:
    ADD EAX,0x40
physicalRuntime_00487d79:
    CMP EDI,dword ptr [EBX + 0x1c0]
physicalRuntime_00487d7f:
    FST dword ptr [EBX + 0x220]
physicalRuntime_00487d85:
    JL physicalRuntime_00487d6b
physicalRuntime_00487d87:
    FCOM ST(1)
physicalRuntime_00487d89:
    FXCH ST(1)
physicalRuntime_00487d8b:
    FSTP ST(0)
physicalRuntime_00487d8d:
    FNSTSW AX
physicalRuntime_00487d8f:
    SAHF
physicalRuntime_00487d90:
    JZ physicalRuntime_00487ec4
physicalRuntime_00487d96:
    FDIVR dword ptr [physicalRuntimeConstant008fab68]
physicalRuntime_00487d9c:
    FSTP dword ptr [EBX + 0x224]
physicalRuntime_00487da2:
    MOV ECX,EBX
physicalRuntime_00487da4:
    CALL physicalRuntimeDependency0048acb8
physicalRuntime_00487da9:
    TEST EAX,EAX
physicalRuntime_00487dab:
    JZ physicalRuntime_00487e92
physicalRuntime_00487db1:
    LEA EDX,[EBX + 0x1ec]
physicalRuntime_00487db7:
    MOV EDI,dword ptr [EDX + 0x4]
physicalRuntime_00487dba:
    XOR EAX,EAX
physicalRuntime_00487dbc:
    TEST EDI,EDI
physicalRuntime_00487dbe:
    JLE physicalRuntime_00487dfd
physicalRuntime_00487dc0:
    LEA EDI,[EAX + EAX*0x1]
physicalRuntime_00487dc3:
    ADD EDI,EDI
physicalRuntime_00487dc5:
    SUB EDI,EAX
physicalRuntime_00487dc7:
    LEA EDI,[EAX + EDI*0x4]
physicalRuntime_00487dca:
    LEA EDI,[EAX + EDI*0x4]
physicalRuntime_00487dcd:
    ADD EDI,EDI
physicalRuntime_00487dcf:
    ADD EDI,EDI
physicalRuntime_00487dd1:
    ADD EDI,EDI
physicalRuntime_00487dd3:
    MOV ESI,EDX
physicalRuntime_00487dd5:
    MOV dword ptr [ESP],EBP
physicalRuntime_00487dd8:
    MOV EBP,EAX
physicalRuntime_00487dda:
    MOV ECX,EDI
physicalRuntime_00487ddc:
    ADD ECX,dword ptr [ESI + 0x8]
physicalRuntime_00487ddf:
    PUSH dword ptr [EBX + 0x1c4]
physicalRuntime_00487de5:
    CALL physicalRuntimeDependency004710bc
physicalRuntime_00487dea:
    ADD EDI,0x1a8
physicalRuntime_00487df0:
    INC EBP
physicalRuntime_00487df1:
    CMP EBP,dword ptr [ESI + 0x4]
physicalRuntime_00487df4:
    JL physicalRuntime_00487dda
physicalRuntime_00487df6:
    MOV EBP,dword ptr [ESP]
physicalRuntime_00487df9:
    MOV ESI,dword ptr [ESP + 0x20]
physicalRuntime_00487dfd:
    XOR EDX,EDX
physicalRuntime_00487dff:
    CMP dword ptr [EBX + 0x1e0],0x0
physicalRuntime_00487e06:
    JLE physicalRuntime_00487e73
physicalRuntime_00487e08:
    LEA EDI,[EDX + EDX*0x1]
physicalRuntime_00487e0b:
    ADD EDI,EDI
physicalRuntime_00487e0d:
    LEA EAX,[EDI + EDI*0x1]
physicalRuntime_00487e10:
    ADD EAX,EDI
physicalRuntime_00487e12:
    MOV dword ptr [ESP],EBP
physicalRuntime_00487e15:
    MOV ECX,dword ptr [EBX + 0x1e4]
physicalRuntime_00487e1b:
    MOV EBP,dword ptr [EAX + ECX*0x1 + 0x4]
physicalRuntime_00487e1f:
    MOV ESI,dword ptr [EBX + 0x1c4]
physicalRuntime_00487e25:
    ADD EBP,EBP
physicalRuntime_00487e27:
    ADD EBP,EBP
physicalRuntime_00487e29:
    ADD EBP,EBP
physicalRuntime_00487e2b:
    MOV EDI,dword ptr [EAX + ECX*0x1]
physicalRuntime_00487e2e:
    ADD EDI,EDI
physicalRuntime_00487e30:
    ADD EDI,EDI
physicalRuntime_00487e32:
    ADD EDI,EDI
physicalRuntime_00487e34:
    INC EDX
physicalRuntime_00487e35:
    FLD dword ptr [ESI + EBP*0x8 + 0x20]
physicalRuntime_00487e39:
    FSUB dword ptr [ESI + EDI*0x8 + 0x20]
physicalRuntime_00487e3d:
    FLD dword ptr [ESI + EBP*0x8 + 0x24]
physicalRuntime_00487e41:
    FXCH ST(1)
physicalRuntime_00487e43:
    FMUL st(0), ST(0)
physicalRuntime_00487e45:
    FXCH ST(1)
physicalRuntime_00487e47:
    FSUB dword ptr [ESI + EDI*0x8 + 0x24]
physicalRuntime_00487e4b:
    FMUL st(0), ST(0)
physicalRuntime_00487e4d:
    FADDP ST(1), ST(0)
physicalRuntime_00487e4f:
    FLD dword ptr [ESI + EBP*0x8 + 0x28]
physicalRuntime_00487e53:
    FSUB dword ptr [ESI + EDI*0x8 + 0x28]
physicalRuntime_00487e57:
    FMUL st(0), ST(0)
physicalRuntime_00487e59:
    FADDP ST(1), ST(0)
physicalRuntime_00487e5b:
    FSQRT
physicalRuntime_00487e5d:
    FSTP dword ptr [EAX + ECX*0x1 + 0x8]
physicalRuntime_00487e61:
    ADD EAX,0xc
physicalRuntime_00487e64:
    CMP EDX,dword ptr [EBX + 0x1e0]
physicalRuntime_00487e6a:
    JL physicalRuntime_00487e15
physicalRuntime_00487e6c:
    MOV EBP,dword ptr [ESP]
physicalRuntime_00487e6f:
    MOV ESI,dword ptr [ESP + 0x20]
physicalRuntime_00487e73:
    TEST ESI,ESI
physicalRuntime_00487e75:
    JZ physicalRuntime_00487e7f
physicalRuntime_00487e77:
    PUSH EBP
physicalRuntime_00487e78:
    MOV ECX,ESI
physicalRuntime_00487e7a:
    CALL physicalRuntimeDependency007990a8
physicalRuntime_00487e7f:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00487e81:
    MOV ECX,EBX
physicalRuntime_00487e83:
    PUSH ESI
physicalRuntime_00487e84:
    CALL dword ptr [EAX + 0xac]
physicalRuntime_00487e8a:
    POP ECX
physicalRuntime_00487e8b:
    POP EBX
physicalRuntime_00487e8c:
    POP EBP
physicalRuntime_00487e8d:
    POP ESI
physicalRuntime_00487e8e:
    POP EDI
physicalRuntime_00487e8f:
    RET 0x10
physicalRuntime_00487e92:
    LEA EDX,[EBX + 0x1ec]
physicalRuntime_00487e98:
    MOV EDI,dword ptr [EDX + 0x4]
physicalRuntime_00487e9b:
    TEST EDI,EDI
physicalRuntime_00487e9d:
    JZ physicalRuntime_00487dba
physicalRuntime_00487ea3:
    MOV dword ptr [EBX + 0x22c],0x0
physicalRuntime_00487ead:
    MOV EAX,dword ptr [EBX + 0x110]
physicalRuntime_00487eb3:
    MOV EDI,dword ptr [EDX + 0x8]
physicalRuntime_00487eb6:
    MOV dword ptr [EDI + 0x19c],EAX
physicalRuntime_00487ebc:
    MOV EDI,dword ptr [EDX + 0x4]
physicalRuntime_00487ebf:
    JMP physicalRuntime_00487dba
physicalRuntime_00487ec4:
    FSTP ST(0)
physicalRuntime_00487ec6:
    MOV dword ptr [EBX + 0x224],EDX
physicalRuntime_00487ecc:
    JMP physicalRuntime_00487da2
