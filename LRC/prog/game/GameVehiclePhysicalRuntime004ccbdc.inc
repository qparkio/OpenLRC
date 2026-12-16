//Complete original004ccbdc; recovery\native\output\garage_physical_runtime_tails\function_004ccbdc.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004ccbdc:
    SUB ESP,0x10
physicalRuntime_004ccbdf:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931a68]
    CMP dword ptr [EDX],0x0
    POP EDX
physicalRuntime_004ccbe6:
    JZ physicalRuntime_004ccc53
physicalRuntime_004ccbe8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931a4c]
    CMP dword ptr [EDX],0x0
    POP EDX
physicalRuntime_004ccbef:
    JZ physicalRuntime_004ccc53
physicalRuntime_004ccbf1:
    CALL physicalRuntimeDependency0064d138
physicalRuntime_004ccbf6:
    XOR EDX,EDX
physicalRuntime_004ccbf8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931a4c]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004ccbfd:
    TEST EAX,EAX
physicalRuntime_004ccbff:
    JLE physicalRuntime_004ccc88
physicalRuntime_004ccc05:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931a68]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_004ccc0b:
    MOV dword ptr [ESP + 0xc],EBX
physicalRuntime_004ccc0f:
    MOV dword ptr [ESP + 0x8],ESI
physicalRuntime_004ccc13:
    MOV EBX,EDX
physicalRuntime_004ccc15:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_004ccc19:
    MOV dword ptr [ESP],EBP
physicalRuntime_004ccc1c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931a50]
    MOV ESI,dword ptr [EDX]
    POP EDX
physicalRuntime_004ccc22:
    MOV ESI,dword ptr [ESI + EBX*0x4]
physicalRuntime_004ccc25:
    MOVZX EBP,byte ptr [ESI + 0x2]
physicalRuntime_004ccc29:
    TEST EBP,EBP
physicalRuntime_004ccc2b:
    JZ physicalRuntime_004ccc35
physicalRuntime_004ccc2d:
    MOVZX EBP,byte ptr [ESI + 0x1]
physicalRuntime_004ccc31:
    TEST EBP,EBP
physicalRuntime_004ccc33:
    JNZ physicalRuntime_004ccc57
physicalRuntime_004ccc35:
    INC EBX
physicalRuntime_004ccc36:
    CMP EBX,EAX
physicalRuntime_004ccc38:
    JL physicalRuntime_004ccc1c
physicalRuntime_004ccc3a:
    MOV EBX,dword ptr [ESP + 0xc]
physicalRuntime_004ccc3e:
    MOV ESI,dword ptr [ESP + 0x8]
physicalRuntime_004ccc42:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_004ccc46:
    MOV EBP,dword ptr [ESP]
physicalRuntime_004ccc49:
    CALL physicalRuntimeDependency0064e148
physicalRuntime_004ccc4e:
    CALL physicalRuntimeDependency0064d7ec
physicalRuntime_004ccc53:
    ADD ESP,0x10
physicalRuntime_004ccc56:
    RET
physicalRuntime_004ccc57:
    MOV EBP,dword ptr [ESI + 0x30]
physicalRuntime_004ccc5a:
    CMP EBP,0x4
physicalRuntime_004ccc5d:
    JL physicalRuntime_004ccc35
physicalRuntime_004ccc5f:
    MOV EDI,dword ptr [ESI + 0x4c]
physicalRuntime_004ccc62:
    MOV EAX,0x55555556
physicalRuntime_004ccc67:
    IMUL EDI
physicalRuntime_004ccc69:
    SAR EDI,0x1f
physicalRuntime_004ccc6c:
    SUB EDX,EDI
physicalRuntime_004ccc6e:
    PUSH EDX
physicalRuntime_004ccc6f:
    PUSH dword ptr [ESI + 0x44]
physicalRuntime_004ccc72:
    PUSH EBP
physicalRuntime_004ccc73:
    PUSH dword ptr [ESI + 0x34]
physicalRuntime_004ccc76:
    CALL physicalRuntimeDependency0064e338
physicalRuntime_004ccc7b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931a68]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_004ccc81:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931a4c]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004ccc86:
    JMP physicalRuntime_004ccc35
physicalRuntime_004ccc88:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931a68]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_004ccc8e:
    JMP physicalRuntime_004ccc49
