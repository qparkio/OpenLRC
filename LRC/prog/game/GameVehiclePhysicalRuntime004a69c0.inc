//Complete original004a69c0; recovery\native\output\garage_physical_runtime_tails\function_004a69c0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a69c0:
    PUSH EDI
physicalRuntime_004a69c1:
    PUSH ESI
physicalRuntime_004a69c2:
    PUSH EBX
physicalRuntime_004a69c3:
    SUB ESP,0x5c
physicalRuntime_004a69c6:
    MOV EDI,ECX
physicalRuntime_004a69c8:
    MOVZX EAX,byte ptr [EDI + 0x910]
physicalRuntime_004a69cf:
    TEST EAX,EAX
physicalRuntime_004a69d1:
    JZ physicalRuntime_004a6d5c
physicalRuntime_004a69d7:
    CMP dword ptr [EDI + 0x78c],0x0
physicalRuntime_004a69de:
    JZ physicalRuntime_004a6d5c
physicalRuntime_004a69e4:
    MOV byte ptr [EDI + 0x930],0x0
physicalRuntime_004a69eb:
    MOV EAX,dword ptr [EDI + 0x794]
physicalRuntime_004a69f1:
    TEST EAX,EAX
physicalRuntime_004a69f3:
    JZ physicalRuntime_004a6a33
physicalRuntime_004a69f5:
    FLD dword ptr [EAX + 0x2c]
physicalRuntime_004a69f8:
    MOV EDX,dword ptr [EAX + 0x2c]
physicalRuntime_004a69fb:
    FMUL st(0), ST(0)
physicalRuntime_004a69fd:
    MOV dword ptr [ESP + 0x38],EDX
physicalRuntime_004a6a01:
    MOV EBX,dword ptr [EAX + 0x30]
physicalRuntime_004a6a04:
    FLD dword ptr [EAX + 0x30]
physicalRuntime_004a6a07:
    FMUL st(0), ST(0)
physicalRuntime_004a6a09:
    FADDP ST(1), ST(0)
physicalRuntime_004a6a0b:
    MOV dword ptr [ESP + 0x3c],EBX
physicalRuntime_004a6a0f:
    MOV EDX,dword ptr [EAX + 0x34]
physicalRuntime_004a6a12:
    FLD dword ptr [EAX + 0x34]
physicalRuntime_004a6a15:
    FMUL st(0), ST(0)
physicalRuntime_004a6a17:
    FADDP ST(1), ST(0)
physicalRuntime_004a6a19:
    FSQRT
physicalRuntime_004a6a1b:
    FCOMP dword ptr [EDI + 0x92c]
physicalRuntime_004a6a21:
    FNSTSW AX
physicalRuntime_004a6a23:
    SAHF
physicalRuntime_004a6a24:
    JBE physicalRuntime_004a6a2f
physicalRuntime_004a6a26:
    ADD ESP,0x5c
physicalRuntime_004a6a29:
    POP EBX
physicalRuntime_004a6a2a:
    POP ESI
physicalRuntime_004a6a2b:
    POP EDI
physicalRuntime_004a6a2c:
    RET 0x4
physicalRuntime_004a6a2f:
    MOV dword ptr [ESP + 0x40],EDX
physicalRuntime_004a6a33:
    MOV EDX,dword ptr [EDI]
physicalRuntime_004a6a35:
    LEA EAX,[ESP + 0x8]
physicalRuntime_004a6a39:
    MOV ECX,EDI
physicalRuntime_004a6a3b:
    PUSH EAX
physicalRuntime_004a6a3c:
    CALL dword ptr [EDX]
physicalRuntime_004a6a3e:
    FLD dword ptr [physicalRuntimeConstant008fb0a8]
physicalRuntime_004a6a44:
    FSTP dword ptr [ESP]
physicalRuntime_004a6a47:
    CALL physicalRuntimeDependency007abc50
physicalRuntime_004a6a4c:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_004a6a50:
    XOR EDX,EDX
physicalRuntime_004a6a52:
    MOV ESI,0x1
physicalRuntime_004a6a57:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004a6a5b:
    MOV EBX,0x1
physicalRuntime_004a6a60:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004a6a64:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004a6a68:
    FXCH ST(2)
physicalRuntime_004a6a6a:
    FMUL dword ptr [EDI + 0x168]
physicalRuntime_004a6a70:
    FXCH ST(1)
physicalRuntime_004a6a72:
    FMUL dword ptr [EDI + 0x16c]
physicalRuntime_004a6a78:
    FADDP ST(1), ST(0)
physicalRuntime_004a6a7a:
    FXCH ST(1)
physicalRuntime_004a6a7c:
    FMUL dword ptr [EDI + 0x170]
physicalRuntime_004a6a82:
    FADDP ST(1), ST(0)
physicalRuntime_004a6a84:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_004a6a88:
    FILD dword ptr [EDI + 0x338]
physicalRuntime_004a6a8e:
    FDIVR dword ptr [EDI + 0x340]
physicalRuntime_004a6a94:
    FCOMP qword ptr [physicalRuntimeConstant008fad18]
physicalRuntime_004a6a9a:
    FNSTSW AX
physicalRuntime_004a6a9c:
    SAHF
physicalRuntime_004a6a9d:
    JA physicalRuntime_004a6aa1
physicalRuntime_004a6a9f:
    MOV ESI,EDX
physicalRuntime_004a6aa1:
    AND ESI,0xff
physicalRuntime_004a6aa7:
    FLD dword ptr [EDI + 0x2a8]
physicalRuntime_004a6aad:
    FMUL dword ptr [EDI + 0x178]
physicalRuntime_004a6ab3:
    FCOMP dword ptr [physicalRuntimeConstant008fb0ac]
physicalRuntime_004a6ab9:
    FNSTSW AX
physicalRuntime_004a6abb:
    SAHF
physicalRuntime_004a6abc:
    JC physicalRuntime_004a6ac0
physicalRuntime_004a6abe:
    MOV EBX,EDX
physicalRuntime_004a6ac0:
    MOVZX EBX,BL
physicalRuntime_004a6ac3:
    TEST EBX,EBX
physicalRuntime_004a6ac5:
    JNZ physicalRuntime_004a6b61
physicalRuntime_004a6acb:
    MOV ECX,dword ptr [EDI + 0x78c]
physicalRuntime_004a6ad1:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004a6ad3:
    PUSH 0x434364eb
physicalRuntime_004a6ad8:
    CALL dword ptr [EDX + 0xc]
physicalRuntime_004a6adb:
    MOVZX EAX,AL
physicalRuntime_004a6ade:
    TEST EAX,EAX
physicalRuntime_004a6ae0:
    JZ physicalRuntime_004a6b3c
physicalRuntime_004a6ae2:
    FLD dword ptr [EDI + 0x178]
physicalRuntime_004a6ae8:
    FLD dword ptr [physicalRuntimeConstant008fb0ac]
physicalRuntime_004a6aee:
    FCOM ST(1)
physicalRuntime_004a6af0:
    FNSTSW AX
physicalRuntime_004a6af2:
    SAHF
physicalRuntime_004a6af3:
    JNC physicalRuntime_004a6b1d
physicalRuntime_004a6af5:
    FSTP ST(1)
physicalRuntime_004a6af7:
    FSTP ST(0)
physicalRuntime_004a6af9:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931530]
    MOV ECX,EDX
    POP EDX
physicalRuntime_004a6afe:
    CALL physicalRuntimeDependency006dbcd4
physicalRuntime_004a6b03:
    MOVZX EAX,AL
physicalRuntime_004a6b06:
    TEST EAX,EAX
physicalRuntime_004a6b08:
    JZ physicalRuntime_004a6b11
physicalRuntime_004a6b0a:
    MOV EBX,0x1
physicalRuntime_004a6b0f:
    JMP physicalRuntime_004a6b61
physicalRuntime_004a6b11:
    FLD dword ptr [EDI + 0x178]
physicalRuntime_004a6b17:
    FLD dword ptr [physicalRuntimeConstant008fb0ac]
physicalRuntime_004a6b1d:
    FCOMPP
physicalRuntime_004a6b1f:
    FNSTSW AX
physicalRuntime_004a6b21:
    SAHF
physicalRuntime_004a6b22:
    JBE physicalRuntime_004a6b61
physicalRuntime_004a6b24:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931534]
    MOV ECX,EDX
    POP EDX
physicalRuntime_004a6b29:
    CALL physicalRuntimeDependency006dbcd4
physicalRuntime_004a6b2e:
    MOVZX EAX,AL
physicalRuntime_004a6b31:
    TEST EAX,EAX
physicalRuntime_004a6b33:
    JZ physicalRuntime_004a6b61
physicalRuntime_004a6b35:
    MOV EBX,0x1
physicalRuntime_004a6b3a:
    JMP physicalRuntime_004a6b61
physicalRuntime_004a6b3c:
    MOV ECX,dword ptr [EDI + 0x78c]
physicalRuntime_004a6b42:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004a6b44:
    PUSH 0x24f815d4
physicalRuntime_004a6b49:
    CALL dword ptr [EDX + 0xc]
physicalRuntime_004a6b4c:
    MOVZX EAX,AL
physicalRuntime_004a6b4f:
    TEST EAX,EAX
physicalRuntime_004a6b51:
    JZ physicalRuntime_004a6b61
physicalRuntime_004a6b53:
    MOV ECX,dword ptr [EDI + 0x78c]
physicalRuntime_004a6b59:
    CALL physicalRuntimeDependency00452a40
physicalRuntime_004a6b5e:
    MOVZX EBX,AL
physicalRuntime_004a6b61:
    TEST EBX,EBX
physicalRuntime_004a6b63:
    JZ physicalRuntime_004a6b6d
physicalRuntime_004a6b65:
    FLD dword ptr [EDI + 0x924]
physicalRuntime_004a6b6b:
    JMP physicalRuntime_004a6b73
physicalRuntime_004a6b6d:
    FLD dword ptr [EDI + 0x920]
physicalRuntime_004a6b73:
    TEST ESI,ESI
physicalRuntime_004a6b75:
    JZ physicalRuntime_004a6d65
physicalRuntime_004a6b7b:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004a6b7f:
    FABS
physicalRuntime_004a6b81:
    FCOMP dword ptr [EDI + 0x914]
physicalRuntime_004a6b87:
    FNSTSW AX
physicalRuntime_004a6b89:
    SAHF
physicalRuntime_004a6b8a:
    JA physicalRuntime_004a6b97
physicalRuntime_004a6b8c:
    FSTP ST(0)
physicalRuntime_004a6b8e:
    ADD ESP,0x5c
physicalRuntime_004a6b91:
    POP EBX
physicalRuntime_004a6b92:
    POP ESI
physicalRuntime_004a6b93:
    POP EDI
physicalRuntime_004a6b94:
    RET 0x4
physicalRuntime_004a6b97:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004a6b9b:
    FCOM dword ptr [ESP + 0x58]
physicalRuntime_004a6b9f:
    FNSTSW AX
physicalRuntime_004a6ba1:
    SAHF
physicalRuntime_004a6ba2:
    JBE physicalRuntime_004a6d70
physicalRuntime_004a6ba8:
    FLD dword ptr [EDI + 0x2bc]
physicalRuntime_004a6bae:
    FCOMP dword ptr [EDI + 0x928]
physicalRuntime_004a6bb4:
    FNSTSW AX
physicalRuntime_004a6bb6:
    SAHF
physicalRuntime_004a6bb7:
    JBE physicalRuntime_004a6d7d
physicalRuntime_004a6bbd:
    FLD dword ptr [EDI + 0x2a8]
physicalRuntime_004a6bc3:
    FABS
physicalRuntime_004a6bc5:
    FCOMP dword ptr [EDI + 0x918]
physicalRuntime_004a6bcb:
    FNSTSW AX
physicalRuntime_004a6bcd:
    SAHF
physicalRuntime_004a6bce:
    JC physicalRuntime_004a6be1
physicalRuntime_004a6bd0:
    TEST EBX,EBX
physicalRuntime_004a6bd2:
    JNZ physicalRuntime_004a6be1
physicalRuntime_004a6bd4:
    FSTP ST(1)
physicalRuntime_004a6bd6:
    FSTP ST(0)
physicalRuntime_004a6bd8:
    ADD ESP,0x5c
physicalRuntime_004a6bdb:
    POP EBX
physicalRuntime_004a6bdc:
    POP ESI
physicalRuntime_004a6bdd:
    POP EDI
physicalRuntime_004a6bde:
    RET 0x4
physicalRuntime_004a6be1:
    FLD dword ptr [EDI + 0x178]
physicalRuntime_004a6be7:
    FLD ST(0)
physicalRuntime_004a6be9:
    FABS
physicalRuntime_004a6beb:
    FCOMP dword ptr [EDI + 0x91c]
physicalRuntime_004a6bf1:
    FNSTSW AX
physicalRuntime_004a6bf3:
    SAHF
physicalRuntime_004a6bf4:
    JBE physicalRuntime_004a6d8a
physicalRuntime_004a6bfa:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_004a6bfe:
    FMULP ST(1), ST(0)
physicalRuntime_004a6c00:
    FMULP ST(2), ST(0)
physicalRuntime_004a6c02:
    FLD dword ptr [physicalRuntimeConstant008fb0ac]
physicalRuntime_004a6c08:
    FCOM ST(2)
physicalRuntime_004a6c0a:
    FNSTSW AX
physicalRuntime_004a6c0c:
    SAHF
physicalRuntime_004a6c0d:
    JZ physicalRuntime_004a6d99
physicalRuntime_004a6c13:
    FLD dword ptr [EDI + 0x168]
physicalRuntime_004a6c19:
    FMUL st(0), ST(0)
physicalRuntime_004a6c1b:
    FXCH ST(2)
physicalRuntime_004a6c1d:
    FMUL st(0), ST(3)
physicalRuntime_004a6c1f:
    FLD dword ptr [EDI + 0x16c]
physicalRuntime_004a6c25:
    FMUL st(0), ST(0)
physicalRuntime_004a6c27:
    FADDP ST(3), ST(0)
physicalRuntime_004a6c29:
    FLD dword ptr [EDI + 0x170]
physicalRuntime_004a6c2f:
    FMUL st(0), ST(0)
physicalRuntime_004a6c31:
    FADDP ST(3), ST(0)
physicalRuntime_004a6c33:
    FXCH ST(2)
physicalRuntime_004a6c35:
    FSQRT
physicalRuntime_004a6c37:
    FADD dword ptr [physicalRuntimeConstant008fb0b0]
physicalRuntime_004a6c3d:
    FDIV dword ptr [physicalRuntimeConstant008fb0b4]
physicalRuntime_004a6c43:
    FADDP ST(1), ST(0)
physicalRuntime_004a6c45:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004a6c49:
    MOV EDX,dword ptr [ESP + 0x4]
physicalRuntime_004a6c4d:
    MOV EAX,EDX
physicalRuntime_004a6c4f:
    NOT EAX
physicalRuntime_004a6c51:
    SAR EAX,0x1f
physicalRuntime_004a6c54:
    AND EDX,EAX
physicalRuntime_004a6c56:
    MOV dword ptr [ESP + 0x4],EDX
physicalRuntime_004a6c5a:
    XOR EDX,EDX
physicalRuntime_004a6c5c:
    FLD dword ptr [physicalRuntimeConstant008fb0b8]
physicalRuntime_004a6c62:
    FADD dword ptr [ESP + 0x4]
physicalRuntime_004a6c66:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004a6c6a:
    MOV ESI,dword ptr [ESP + 0x4]
physicalRuntime_004a6c6e:
    MOV EBX,ESI
physicalRuntime_004a6c70:
    SAR EBX,0x1f
physicalRuntime_004a6c73:
    AND ESI,EBX
physicalRuntime_004a6c75:
    CMP dword ptr [EDI + 0x1c0],0x0
physicalRuntime_004a6c7c:
    MOV dword ptr [ESP + 0x4],ESI
physicalRuntime_004a6c80:
    FLD dword ptr [physicalRuntimeConstant008fb0bc]
physicalRuntime_004a6c86:
    FADD dword ptr [ESP + 0x4]
physicalRuntime_004a6c8a:
    FMUL ST(1), ST(0)
physicalRuntime_004a6c8c:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a6c90:
    FMUL st(0), ST(3)
physicalRuntime_004a6c92:
    FMUL st(0), ST(1)
physicalRuntime_004a6c94:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004a6c98:
    FMULP ST(4), ST(0)
physicalRuntime_004a6c9a:
    FXCH ST(1)
physicalRuntime_004a6c9c:
    FMULP ST(3), ST(0)
physicalRuntime_004a6c9e:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004a6ca2:
    FSTP dword ptr [ESP + 0x58]
physicalRuntime_004a6ca6:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004a6caa:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004a6cae:
    JLE physicalRuntime_004a6da8
physicalRuntime_004a6cb4:
    FLD ST(4)
physicalRuntime_004a6cb6:
    FCHS
physicalRuntime_004a6cb8:
    FLD ST(3)
physicalRuntime_004a6cba:
    FCHS
physicalRuntime_004a6cbc:
    FLD ST(5)
physicalRuntime_004a6cbe:
    FCHS
physicalRuntime_004a6cc0:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_004a6cc3:
    ADD EAX,EAX
physicalRuntime_004a6cc5:
    ADD EAX,EAX
physicalRuntime_004a6cc7:
    ADD EAX,EAX
physicalRuntime_004a6cc9:
    ADD EAX,EAX
physicalRuntime_004a6ccb:
    ADD EAX,EAX
physicalRuntime_004a6ccd:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_004a6cd1:
    FSTP dword ptr [ESP + 0x48]
physicalRuntime_004a6cd5:
    FXCH ST(5)
physicalRuntime_004a6cd7:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_004a6cdb:
    FXCH ST(3)
physicalRuntime_004a6cdd:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_004a6ce1:
    FXCH ST(1)
physicalRuntime_004a6ce3:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_004a6ce7:
    MOV EBX,dword ptr [EDI + 0x1c4]
physicalRuntime_004a6ced:
    FLD ST(2)
physicalRuntime_004a6cef:
    INC EDX
physicalRuntime_004a6cf0:
    FLD dword ptr [EAX + EBX*0x1 + 0x20]
physicalRuntime_004a6cf4:
    FSUB dword ptr [ESP + 0x58]
physicalRuntime_004a6cf8:
    FLD dword ptr [EAX + EBX*0x1 + 0x24]
physicalRuntime_004a6cfc:
    FSUB st(0), ST(3)
physicalRuntime_004a6cfe:
    FMUL ST(2), ST(0)
physicalRuntime_004a6d00:
    FLD dword ptr [EAX + EBX*0x1 + 0x28]
physicalRuntime_004a6d04:
    FSUB st(0), ST(5)
physicalRuntime_004a6d06:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_004a6d0a:
    FMUL st(0), ST(1)
physicalRuntime_004a6d0c:
    FADDP ST(4), ST(0)
physicalRuntime_004a6d0e:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004a6d12:
    FMUL st(0), ST(3)
physicalRuntime_004a6d14:
    FXCH ST(1)
physicalRuntime_004a6d16:
    FMUL dword ptr [ESP + 0x48]
physicalRuntime_004a6d1a:
    FADDP ST(1), ST(0)
physicalRuntime_004a6d1c:
    FXCH ST(2)
physicalRuntime_004a6d1e:
    FMUL dword ptr [ESP + 0x44]
physicalRuntime_004a6d22:
    FXCH ST(1)
physicalRuntime_004a6d24:
    FMUL dword ptr [ESP + 0x4c]
physicalRuntime_004a6d28:
    FADDP ST(1), ST(0)
physicalRuntime_004a6d2a:
    FXCH ST(2)
physicalRuntime_004a6d2c:
    FADD dword ptr [EAX + EBX*0x1 + 0x2c]
physicalRuntime_004a6d30:
    FSTP dword ptr [EAX + EBX*0x1 + 0x2c]
physicalRuntime_004a6d34:
    FADD dword ptr [EAX + EBX*0x1 + 0x30]
physicalRuntime_004a6d38:
    FSTP dword ptr [EAX + EBX*0x1 + 0x30]
physicalRuntime_004a6d3c:
    FADD dword ptr [EAX + EBX*0x1 + 0x34]
physicalRuntime_004a6d40:
    FSTP dword ptr [EAX + EBX*0x1 + 0x34]
physicalRuntime_004a6d44:
    ADD EAX,0x40
physicalRuntime_004a6d47:
    CMP EDX,dword ptr [EDI + 0x1c0]
physicalRuntime_004a6d4d:
    JL physicalRuntime_004a6ce7
physicalRuntime_004a6d4f:
    FSTP ST(2)
physicalRuntime_004a6d51:
    FSTP ST(0)
physicalRuntime_004a6d53:
    FSTP ST(0)
physicalRuntime_004a6d55:
    MOV byte ptr [EDI + 0x930],0x1
physicalRuntime_004a6d5c:
    ADD ESP,0x5c
physicalRuntime_004a6d5f:
    POP EBX
physicalRuntime_004a6d60:
    POP ESI
physicalRuntime_004a6d61:
    POP EDI
physicalRuntime_004a6d62:
    RET 0x4
physicalRuntime_004a6d65:
    FSTP ST(0)
physicalRuntime_004a6d67:
    ADD ESP,0x5c
physicalRuntime_004a6d6a:
    POP EBX
physicalRuntime_004a6d6b:
    POP ESI
physicalRuntime_004a6d6c:
    POP EDI
physicalRuntime_004a6d6d:
    RET 0x4
physicalRuntime_004a6d70:
    FSTP ST(1)
physicalRuntime_004a6d72:
    FSTP ST(0)
physicalRuntime_004a6d74:
    ADD ESP,0x5c
physicalRuntime_004a6d77:
    POP EBX
physicalRuntime_004a6d78:
    POP ESI
physicalRuntime_004a6d79:
    POP EDI
physicalRuntime_004a6d7a:
    RET 0x4
physicalRuntime_004a6d7d:
    FSTP ST(1)
physicalRuntime_004a6d7f:
    FSTP ST(0)
physicalRuntime_004a6d81:
    ADD ESP,0x5c
physicalRuntime_004a6d84:
    POP EBX
physicalRuntime_004a6d85:
    POP ESI
physicalRuntime_004a6d86:
    POP EDI
physicalRuntime_004a6d87:
    RET 0x4
physicalRuntime_004a6d8a:
    FSTP ST(0)
physicalRuntime_004a6d8c:
    FSTP ST(1)
physicalRuntime_004a6d8e:
    FSTP ST(0)
physicalRuntime_004a6d90:
    ADD ESP,0x5c
physicalRuntime_004a6d93:
    POP EBX
physicalRuntime_004a6d94:
    POP ESI
physicalRuntime_004a6d95:
    POP EDI
physicalRuntime_004a6d96:
    RET 0x4
physicalRuntime_004a6d99:
    FSTP ST(2)
physicalRuntime_004a6d9b:
    FSTP ST(1)
physicalRuntime_004a6d9d:
    FSTP ST(0)
physicalRuntime_004a6d9f:
    ADD ESP,0x5c
physicalRuntime_004a6da2:
    POP EBX
physicalRuntime_004a6da3:
    POP ESI
physicalRuntime_004a6da4:
    POP EDI
physicalRuntime_004a6da5:
    RET 0x4
physicalRuntime_004a6da8:
    FSTP ST(0)
physicalRuntime_004a6daa:
    FSTP ST(0)
physicalRuntime_004a6dac:
    FSTP ST(2)
physicalRuntime_004a6dae:
    FSTP ST(1)
physicalRuntime_004a6db0:
    FSTP ST(0)
physicalRuntime_004a6db2:
    JMP physicalRuntime_004a6d55
