//Complete original004a81bc; recovery\native\output\garage_physical_lifecycle_tables\function_004a81bc.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a81bc:
    PUSH EBP
physicalRuntime_004a81bd:
    MOV EBP,ECX
physicalRuntime_004a81bf:
    PUSH dword ptr [ESP + 0x8]
physicalRuntime_004a81c3:
    MOV ECX,EBP
physicalRuntime_004a81c5:
    CALL Native00485150
physicalRuntime_004a81ca:
    MOVZX EAX,byte ptr [EBP + 0x300]
physicalRuntime_004a81d1:
    TEST EAX,EAX
physicalRuntime_004a81d3:
    JZ physicalRuntime_004a81fe
physicalRuntime_004a81d5:
    FLD dword ptr [EBP + 0x304]
physicalRuntime_004a81db:
    MOV EDX,dword ptr [EBP + 0x304]
physicalRuntime_004a81e1:
    FCOMP dword ptr [physicalRuntimeConstant008fb118]
physicalRuntime_004a81e7:
    FNSTSW AX
physicalRuntime_004a81e9:
    SAHF
physicalRuntime_004a81ea:
    JBE physicalRuntime_004a81fe
physicalRuntime_004a81ec:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal0092a794]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_004a81f2:
    MOV ECX,dword ptr [EBP + 0x790]
physicalRuntime_004a81f8:
    PUSH EDX
physicalRuntime_004a81f9:
    CALL Native00464b80
physicalRuntime_004a81fe:
    MOV ECX,dword ptr [EBP + 0x77c]
physicalRuntime_004a8204:
    TEST ECX,ECX
physicalRuntime_004a8206:
    JZ physicalRuntime_004a820d
physicalRuntime_004a8208:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a820a:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_004a820d:
    POP EBP
physicalRuntime_004a820e:
    RET 0x4
