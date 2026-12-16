//Complete original004a8c88; recovery\native\output\garage_physical_lifecycle_tables\function_004a8c88.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a8c88:
    PUSH EDI
physicalRuntime_004a8c89:
    PUSH EBX
physicalRuntime_004a8c8a:
    MOV EDI,ECX
physicalRuntime_004a8c8c:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_004a8c91:
    MOVZX EAX,AL
physicalRuntime_004a8c94:
    TEST EAX,EAX
physicalRuntime_004a8c96:
    JNZ physicalRuntime_004a8ca0
physicalRuntime_004a8c98:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930b64]
    MOV EBX,dword ptr [EDX]
    POP EDX
physicalRuntime_004a8c9e:
    JMP physicalRuntime_004a8cac
physicalRuntime_004a8ca0:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931420]
    MOV ECX,EDX
    POP EDX
physicalRuntime_004a8ca5:
    CALL physicalRuntimeDependency006e0bc4
physicalRuntime_004a8caa:
    MOV EBX,EAX
physicalRuntime_004a8cac:
    CALL Native0046a4f4
physicalRuntime_004a8cb1:
    TEST EAX,EAX
physicalRuntime_004a8cb3:
    JZ physicalRuntime_004a8cf4
physicalRuntime_004a8cb5:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931818]
    CMP EDI,dword ptr [EDX]
    POP EDX
physicalRuntime_004a8cbb:
    JNZ physicalRuntime_004a8cf4
physicalRuntime_004a8cbd:
    FLD dword ptr [EAX + 0x20]
physicalRuntime_004a8cc0:
    FCOMP dword ptr [physicalRuntimeConstant008fb138]
physicalRuntime_004a8cc6:
    FNSTSW AX
physicalRuntime_004a8cc8:
    SAHF
physicalRuntime_004a8cc9:
    JBE physicalRuntime_004a8cf4
physicalRuntime_004a8ccb:
    LEA EDX,[EDI + 0x5b0]
physicalRuntime_004a8cd1:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931420]
    MOV ECX,EDX
    POP EDX
physicalRuntime_004a8cd6:
    PUSH EDX
physicalRuntime_004a8cd7:
    CALL Native006e0890
physicalRuntime_004a8cdc:
    PUSH offset physicalRuntimeText009c446c
physicalRuntime_004a8ce1:
    MOV ECX,EAX
physicalRuntime_004a8ce3:
    CALL Native006dfdb8
physicalRuntime_004a8ce8:
    TEST EAX,EAX
physicalRuntime_004a8cea:
    JZ physicalRuntime_004a8cf4
physicalRuntime_004a8cec:
    MOV EAX,0x1
physicalRuntime_004a8cf1:
    POP EBX
physicalRuntime_004a8cf2:
    POP EDI
physicalRuntime_004a8cf3:
    RET
physicalRuntime_004a8cf4:
    MOV ECX,EDI
physicalRuntime_004a8cf6:
    CALL Native00487bc4
physicalRuntime_004a8cfb:
    MOVZX EAX,AL
physicalRuntime_004a8cfe:
    TEST EAX,EAX
physicalRuntime_004a8d00:
    JZ physicalRuntime_004a8d3b
physicalRuntime_004a8d02:
    MOVZX EDX,byte ptr [EDI + 0x800]
physicalRuntime_004a8d09:
    TEST EDX,EDX
physicalRuntime_004a8d0b:
    JNZ physicalRuntime_004a8d33
physicalRuntime_004a8d0d:
    TEST EBX,EBX
physicalRuntime_004a8d0f:
    JZ physicalRuntime_004a8d33
physicalRuntime_004a8d11:
    MOV EDX,dword ptr [EBX]
physicalRuntime_004a8d13:
    ADD EDI,0x5b0
physicalRuntime_004a8d19:
    MOV ECX,EBX
physicalRuntime_004a8d1b:
    PUSH EDI
physicalRuntime_004a8d1c:
    CALL dword ptr [EDX + 0x2c]
physicalRuntime_004a8d1f:
    MOVZX EAX,AL
physicalRuntime_004a8d22:
    TEST EAX,EAX
physicalRuntime_004a8d24:
    JZ physicalRuntime_004a8d2e
physicalRuntime_004a8d26:
    MOV EAX,0x1
physicalRuntime_004a8d2b:
    POP EBX
physicalRuntime_004a8d2c:
    POP EDI
physicalRuntime_004a8d2d:
    RET
physicalRuntime_004a8d2e:
    XOR EAX,EAX
physicalRuntime_004a8d30:
    POP EBX
physicalRuntime_004a8d31:
    POP EDI
physicalRuntime_004a8d32:
    RET
physicalRuntime_004a8d33:
    MOV EAX,0x1
physicalRuntime_004a8d38:
    POP EBX
physicalRuntime_004a8d39:
    POP EDI
physicalRuntime_004a8d3a:
    RET
physicalRuntime_004a8d3b:
    XOR EAX,EAX
physicalRuntime_004a8d3d:
    POP EBX
physicalRuntime_004a8d3e:
    POP EDI
physicalRuntime_004a8d3f:
    RET
