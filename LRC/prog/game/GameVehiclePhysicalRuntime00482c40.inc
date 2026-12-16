//Complete original00482c40; recovery\native\output\contact_dispatch_and_score_owner\function_00482c40.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00482c40:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a754]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_00482c45:
    MOV dword ptr [ECX + 0x104],EAX
physicalRuntime_00482c4b:
    RET
