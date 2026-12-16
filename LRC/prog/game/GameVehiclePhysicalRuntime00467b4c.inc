//Complete original00467b4c; recovery\native\output\garage_physical_runtime_remaining_owners\function_00467b4c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00467b4c:
    PUSH EBX
physicalRuntime_00467b4d:
    SUB ESP,0x10
physicalRuntime_00467b50:
    MOV EBX,dword ptr [ESP + 0x1c]
physicalRuntime_00467b54:
    XOR EAX,EAX
physicalRuntime_00467b56:
    MOV dword ptr [ESP + 0xc],0x3f800000
physicalRuntime_00467b5e:
    MOV dword ptr [ESP],EAX
physicalRuntime_00467b61:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_00467b65:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_00467b69:
    LEA EAX,[ESP]
physicalRuntime_00467b6c:
    PUSH EBX
physicalRuntime_00467b6d:
    PUSH dword ptr [ESP + 0x28]
physicalRuntime_00467b71:
    PUSH EAX
physicalRuntime_00467b72:
    LEA EAX,[ESP + 0x18]
physicalRuntime_00467b76:
    PUSH EAX
physicalRuntime_00467b77:
    PUSH dword ptr [ESP + 0x28]
physicalRuntime_00467b7b:
    PUSH EDX
physicalRuntime_00467b7c:
    PUSH ECX
physicalRuntime_00467b7d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009309e0]
    MOV ECX,EDX
    POP EDX
physicalRuntime_00467b82:
    PUSH dword ptr [ESP + 0x3c]
physicalRuntime_00467b86:
    CALL Native006d3d30
physicalRuntime_00467b8b:
    MOVZX EAX,AL
physicalRuntime_00467b8e:
    TEST EAX,EAX
physicalRuntime_00467b90:
    JNZ physicalRuntime_00467b9f
physicalRuntime_00467b92:
    FLD dword ptr [physicalRuntimeConstant008fa830]
physicalRuntime_00467b98:
    ADD ESP,0x10
physicalRuntime_00467b9b:
    POP EBX
physicalRuntime_00467b9c:
    RET 0x10
physicalRuntime_00467b9f:
    FLD dword ptr [EBX]
physicalRuntime_00467ba1:
    FCHS
physicalRuntime_00467ba3:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_00467ba6:
    FCHS
physicalRuntime_00467ba8:
    FLD dword ptr [EBX + 0x8]
physicalRuntime_00467bab:
    FCHS
physicalRuntime_00467bad:
    FXCH ST(2)
physicalRuntime_00467baf:
    FSTP dword ptr [EBX]
physicalRuntime_00467bb1:
    FSTP dword ptr [EBX + 0x4]
physicalRuntime_00467bb4:
    FSTP dword ptr [EBX + 0x8]
physicalRuntime_00467bb7:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_00467bbb:
    ADD ESP,0x10
physicalRuntime_00467bbe:
    POP EBX
physicalRuntime_00467bbf:
    RET 0x10
