//Complete original004a39f8; recovery\native\output\garage_physical_lifecycle_tables\function_004a39f8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a39f8:
    PUSH EDI
physicalRuntime_004a39f9:
    PUSH ESI
physicalRuntime_004a39fa:
    MOV EDI,ECX
physicalRuntime_004a39fc:
    CALL physicalRuntimeDependency004cd54c
physicalRuntime_004a3a01:
    MOVZX EAX,AL
physicalRuntime_004a3a04:
    TEST EAX,EAX
physicalRuntime_004a3a06:
    JNZ physicalRuntime_004a3b0c
physicalRuntime_004a3a0c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a764]
    MOV ESI,dword ptr [EDX]
    POP EDX
physicalRuntime_004a3a12:
    MOV ECX,dword ptr [EDI + 0x794]
physicalRuntime_004a3a18:
    TEST ECX,ECX
physicalRuntime_004a3a1a:
    JZ physicalRuntime_004a3a21
physicalRuntime_004a3a1c:
    CALL physicalRuntimeDependency004cf92c
physicalRuntime_004a3a21:
    MOV byte ptr [EDI + 0x940],0x0
physicalRuntime_004a3a28:
    MOV ECX,EDI
physicalRuntime_004a3a2a:
    CALL Native004a44e8
physicalRuntime_004a3a2f:
    MOVZX EAX,byte ptr [EDI + 0x390]
physicalRuntime_004a3a36:
    TEST EAX,EAX
physicalRuntime_004a3a38:
    JZ physicalRuntime_004a3a41
physicalRuntime_004a3a3a:
    MOV ECX,EDI
physicalRuntime_004a3a3c:
    CALL Native004a4510
physicalRuntime_004a3a41:
    MOVZX EAX,byte ptr [EDI + 0x800]
physicalRuntime_004a3a48:
    TEST EAX,EAX
physicalRuntime_004a3a4a:
    JZ physicalRuntime_004a3a54
physicalRuntime_004a3a4c:
    PUSH ESI
physicalRuntime_004a3a4d:
    MOV ECX,EDI
physicalRuntime_004a3a4f:
    CALL Native004a62f0
physicalRuntime_004a3a54:
    MOV ECX,dword ptr [EDI + 0x9b8]
physicalRuntime_004a3a5a:
    TEST ECX,ECX
physicalRuntime_004a3a5c:
    JZ physicalRuntime_004a3b1e
physicalRuntime_004a3a62:
    MOV EAX,dword ptr [EDI + 0x250]
physicalRuntime_004a3a68:
    MOV EDX,EAX
physicalRuntime_004a3a6a:
    AND EDX,0x10000
physicalRuntime_004a3a70:
    JNZ physicalRuntime_004a3a86
physicalRuntime_004a3a72:
    PUSH ESI
physicalRuntime_004a3a73:
    CALL Native004c5184
physicalRuntime_004a3a78:
    MOV EAX,dword ptr [EDI + 0x250]
physicalRuntime_004a3a7e:
    MOV EDX,EAX
physicalRuntime_004a3a80:
    AND EDX,0x10000
physicalRuntime_004a3a86:
    TEST EDX,EDX
physicalRuntime_004a3a88:
    JNZ physicalRuntime_004a3afb
physicalRuntime_004a3a8a:
    PUSH ESI
physicalRuntime_004a3a8b:
    MOV ECX,dword ptr [EDI + 0x790]
physicalRuntime_004a3a91:
    CALL Native00461f98
physicalRuntime_004a3a96:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931420]
    MOV ECX,EDX
    POP EDX
physicalRuntime_004a3a9b:
    CALL physicalRuntimeDependency006e0bc4
physicalRuntime_004a3aa0:
    MOV EDX,dword ptr [EDI + 0x78c]
physicalRuntime_004a3aa6:
    TEST EDX,EDX
physicalRuntime_004a3aa8:
    JZ physicalRuntime_004a3b16
physicalRuntime_004a3aaa:
    TEST EAX,EAX
physicalRuntime_004a3aac:
    JZ physicalRuntime_004a3ad1
physicalRuntime_004a3aae:
    MOV EDX,dword ptr [EAX]
physicalRuntime_004a3ab0:
    LEA ECX,[EDI + 0x5b0]
physicalRuntime_004a3ab6:
    PUSH ECX
physicalRuntime_004a3ab7:
    MOV ECX,EAX
physicalRuntime_004a3ab9:
    CALL dword ptr [EDX + 0x2c]
physicalRuntime_004a3abc:
    MOVZX EAX,AL
physicalRuntime_004a3abf:
    TEST EAX,EAX
physicalRuntime_004a3ac1:
    JNZ physicalRuntime_004a3acb
physicalRuntime_004a3ac3:
    MOV EAX,dword ptr [EDI + 0x250]
physicalRuntime_004a3ac9:
    JMP physicalRuntime_004a3afb
physicalRuntime_004a3acb:
    MOV EDX,dword ptr [EDI + 0x78c]
physicalRuntime_004a3ad1:
    ADD ESP,-0x8
physicalRuntime_004a3ad4:
    MOV ECX,dword ptr [EDI + 0x790]
physicalRuntime_004a3ada:
    FLD dword ptr [EDX + 0x1c]
physicalRuntime_004a3add:
    FDIV dword ptr [physicalRuntimeConstant008fb004]
physicalRuntime_004a3ae3:
    FADD dword ptr [physicalRuntimeConstant008fb000]
physicalRuntime_004a3ae9:
    FSTP dword ptr [ESP]
physicalRuntime_004a3aec:
    MOV dword ptr [ESP + 0x4],ESI
physicalRuntime_004a3af0:
    CALL Native0046445c
physicalRuntime_004a3af5:
    MOV EAX,dword ptr [EDI + 0x250]
physicalRuntime_004a3afb:
    TEST AL,0x1
physicalRuntime_004a3afd:
    JZ physicalRuntime_004a3b02
physicalRuntime_004a3aff:
    POP ESI
physicalRuntime_004a3b00:
    POP EDI
physicalRuntime_004a3b01:
    RET
physicalRuntime_004a3b02:
    MOV ECX,EDI
physicalRuntime_004a3b04:
    CALL Native004a3b34
physicalRuntime_004a3b09:
    POP ESI
physicalRuntime_004a3b0a:
    POP EDI
physicalRuntime_004a3b0b:
    RET
physicalRuntime_004a3b0c:
    MOV ECX,EDI
physicalRuntime_004a3b0e:
    CALL Native004a3b34
physicalRuntime_004a3b13:
    POP ESI
physicalRuntime_004a3b14:
    POP EDI
physicalRuntime_004a3b15:
    RET
physicalRuntime_004a3b16:
    MOV EAX,dword ptr [EDI + 0x250]
physicalRuntime_004a3b1c:
    JMP physicalRuntime_004a3afb
physicalRuntime_004a3b1e:
    MOV EAX,dword ptr [EDI + 0x250]
physicalRuntime_004a3b24:
    MOV EDX,EAX
physicalRuntime_004a3b26:
    AND EDX,0x10000
physicalRuntime_004a3b2c:
    JMP physicalRuntime_004a3a86
