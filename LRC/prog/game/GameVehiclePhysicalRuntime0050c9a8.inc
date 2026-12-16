//Complete original0050c9a8; recovery\native\output\replay_all_existing\function_0050c9a8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0050c9a8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092ab69]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
physicalRuntime_0050c9af:
    TEST EAX,EAX
physicalRuntime_0050c9b1:
    JZ physicalRuntime_0050c9c1
physicalRuntime_0050c9b3:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092ab65]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
physicalRuntime_0050c9ba:
    TEST EAX,EAX
physicalRuntime_0050c9bc:
    JZ physicalRuntime_0050c9c1
physicalRuntime_0050c9be:
    XOR EAX,EAX
physicalRuntime_0050c9c0:
    RET
physicalRuntime_0050c9c1:
    MOV EAX,0x1
physicalRuntime_0050c9c6:
    RET
