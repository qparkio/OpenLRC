//Complete original0046adf0; recovery\native\output\garage_ground_leaves_and_damage_parameters\function_0046adf0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046adf0:
    PUSH EBX
physicalRuntime_0046adf1:
    XOR EAX,EAX
physicalRuntime_0046adf3:
    MOV byte ptr [ECX + 0x5],AL
physicalRuntime_0046adf6:
    XOR EBX,EBX
physicalRuntime_0046adf8:
    MOV byte ptr [ECX + 0x6],AL
physicalRuntime_0046adfb:
    MOV byte ptr [ECX + 0x4],AL
physicalRuntime_0046adfe:
    MOV dword ptr [ECX + 0x24],0x1
physicalRuntime_0046ae05:
    MOV dword ptr [ECX + 0x20],0x40a00000
physicalRuntime_0046ae0c:
    MOV dword ptr [ECX + 0x18],EAX
physicalRuntime_0046ae0f:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_0046ae14:
    TEST EAX,EAX
physicalRuntime_0046ae16:
    JLE physicalRuntime_0046ae3b
physicalRuntime_0046ae18:
    MOV ECX,EBX
physicalRuntime_0046ae1a:
    CALL physicalRuntimeDependency004deaa0
physicalRuntime_0046ae1f:
    TEST EAX,EAX
physicalRuntime_0046ae21:
    JZ physicalRuntime_0046ae31
physicalRuntime_0046ae23:
    MOV EAX,dword ptr [EAX + 0x94]
physicalRuntime_0046ae29:
    TEST EAX,EAX
physicalRuntime_0046ae2b:
    JZ physicalRuntime_0046ae31
physicalRuntime_0046ae2d:
    MOV byte ptr [EAX + 0x10],0x1
physicalRuntime_0046ae31:
    INC EBX
physicalRuntime_0046ae32:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_0046ae37:
    CMP EBX,EAX
physicalRuntime_0046ae39:
    JL physicalRuntime_0046ae18
physicalRuntime_0046ae3b:
    POP EBX
physicalRuntime_0046ae3c:
    RET
