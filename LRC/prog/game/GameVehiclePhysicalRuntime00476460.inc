//Complete original00476460; recovery\native\output\garage_physical_runtime_tails\function_00476460.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00476460:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009317ec]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
physicalRuntime_00476467:
    TEST EAX,EAX
physicalRuntime_00476469:
    JZ physicalRuntime_0047646c
physicalRuntime_0047646b:
    RET
physicalRuntime_0047646c:
    CALL Native00476474
physicalRuntime_00476471:
    RET
