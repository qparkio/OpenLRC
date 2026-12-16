//Complete original004a6e44; recovery\native\output\garage_physical_lifecycle_tables\function_004a6e44.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a6e44:
    PUSH EDI
physicalRuntime_004a6e45:
    SUB ESP,0x38
physicalRuntime_004a6e48:
    MOV EDI,ECX
physicalRuntime_004a6e4a:
    MOV EDX,dword ptr [EDI]
physicalRuntime_004a6e4c:
    LEA EAX,[ESP + 0x8]
physicalRuntime_004a6e50:
    MOV ECX,EDI
physicalRuntime_004a6e52:
    PUSH EAX
physicalRuntime_004a6e53:
    CALL dword ptr [EDX]
physicalRuntime_004a6e55:
    CALL physicalRuntimeDependency004cd54c
physicalRuntime_004a6e5a:
    MOVZX EAX,AL
physicalRuntime_004a6e5d:
    TEST EAX,EAX
physicalRuntime_004a6e5f:
    JNZ physicalRuntime_004a6e71
physicalRuntime_004a6e61:
    LEA EAX,[ESP + 0x8]
physicalRuntime_004a6e65:
    MOV ECX,EDI
physicalRuntime_004a6e67:
    PUSH dword ptr [ESP + 0x40]
physicalRuntime_004a6e6b:
    PUSH EAX
physicalRuntime_004a6e6c:
    CALL Native004a6f20
physicalRuntime_004a6e71:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009315e0]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_004a6e77:
    MOV EAX,dword ptr [EDI]
physicalRuntime_004a6e79:
    MOV ECX,EDI
physicalRuntime_004a6e7b:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_004a6e7f:
    FMUL ST(1), ST(0)
physicalRuntime_004a6e81:
    FXCH ST(1)
physicalRuntime_004a6e83:
    FSTP dword ptr [ESP]
physicalRuntime_004a6e86:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a790]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_004a6e8c:
    FMULP ST(1), ST(0)
physicalRuntime_004a6e8e:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004a6e92:
    PUSH 0x10000001
physicalRuntime_004a6e97:
    CALL dword ptr [EAX + 0x78]
physicalRuntime_004a6e9a:
    MOVZX EAX,AL
physicalRuntime_004a6e9d:
    TEST EAX,EAX
physicalRuntime_004a6e9f:
    JZ physicalRuntime_004a6ea9
physicalRuntime_004a6ea1:
    LEA EDX,[EDI + 0x610]
physicalRuntime_004a6ea7:
    JMP physicalRuntime_004a6eab
physicalRuntime_004a6ea9:
    XOR EDX,EDX
physicalRuntime_004a6eab:
    MOVZX EAX,byte ptr [EDI + 0x300]
physicalRuntime_004a6eb2:
    TEST EAX,EAX
physicalRuntime_004a6eb4:
    JZ physicalRuntime_004a6ef3
physicalRuntime_004a6eb6:
    TEST EDX,EDX
physicalRuntime_004a6eb8:
    JZ physicalRuntime_004a6ec9
physicalRuntime_004a6eba:
    FLD dword ptr [EDX]
physicalRuntime_004a6ebc:
    FCOM dword ptr [ESP]
physicalRuntime_004a6ebf:
    FNSTSW AX
physicalRuntime_004a6ec1:
    SAHF
physicalRuntime_004a6ec2:
    JC physicalRuntime_004a6f1b
physicalRuntime_004a6ec4:
    FSUB dword ptr [ESP]
physicalRuntime_004a6ec7:
    FSTP dword ptr [EDX]
physicalRuntime_004a6ec9:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_004a6ecd:
    FADD dword ptr [EDI + 0x304]
physicalRuntime_004a6ed3:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a784]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_004a6ed9:
    FCOM ST(1)
physicalRuntime_004a6edb:
    FNSTSW AX
physicalRuntime_004a6edd:
    SAHF
physicalRuntime_004a6ede:
    FXCH ST(1)
physicalRuntime_004a6ee0:
    JC physicalRuntime_004a6ee4
physicalRuntime_004a6ee2:
    FST ST(1)
physicalRuntime_004a6ee4:
    FSTP ST(0)
physicalRuntime_004a6ee6:
    FSTP dword ptr [EDI + 0x304]
physicalRuntime_004a6eec:
    ADD ESP,0x38
physicalRuntime_004a6eef:
    POP EDI
physicalRuntime_004a6ef0:
    RET 0x4
physicalRuntime_004a6ef3:
    FLD dword ptr [EDI + 0x304]
physicalRuntime_004a6ef9:
    FSUB dword ptr [ESP + 0x4]
physicalRuntime_004a6efd:
    FLD dword ptr [physicalRuntimeConstant008fb0cc]
physicalRuntime_004a6f03:
    FCOM ST(1)
physicalRuntime_004a6f05:
    FNSTSW AX
physicalRuntime_004a6f07:
    SAHF
physicalRuntime_004a6f08:
    JBE physicalRuntime_004a6f0c
physicalRuntime_004a6f0a:
    FST ST(1)
physicalRuntime_004a6f0c:
    FSTP ST(0)
physicalRuntime_004a6f0e:
    FSTP dword ptr [EDI + 0x304]
physicalRuntime_004a6f14:
    ADD ESP,0x38
physicalRuntime_004a6f17:
    POP EDI
physicalRuntime_004a6f18:
    RET 0x4
physicalRuntime_004a6f1b:
    FSTP ST(0)
physicalRuntime_004a6f1d:
    JMP physicalRuntime_004a6ef3
