//Complete original004a252c; recovery\native\output\garage_physical_runtime_helper_owners\function_004a252c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a252c:
    PUSH ECX
physicalRuntime_004a252d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931420]
    MOV ECX,EDX
    POP EDX
physicalRuntime_004a2532:
    CALL Native006e0890
physicalRuntime_004a2537:
    TEST EAX,EAX
physicalRuntime_004a2539:
    JZ physicalRuntime_004a2554
physicalRuntime_004a253b:
    MOV ECX,EAX
physicalRuntime_004a253d:
    CALL Native006dfc6c
physicalRuntime_004a2542:
    PUSH 0x1
physicalRuntime_004a2544:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931420]
    MOV ECX,EDX
    POP EDX
physicalRuntime_004a2549:
    CALL Native006e091c
physicalRuntime_004a254e:
    MOV EAX,0x1
physicalRuntime_004a2553:
    RET
physicalRuntime_004a2554:
    XOR EAX,EAX
physicalRuntime_004a2556:
    RET
