//Complete original007dab88; recovery\native\output\garage_ground_gather_and_parameter_classes\function_007dab88.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_007dab88:
    MOV EAX,dword ptr [ESP + 0x4]
physicalRuntime_007dab8c:
    MOV EDX,dword ptr [ESP + 0x8]
physicalRuntime_007dab90:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b7514]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_007dab95:
    MOV EAX,dword ptr [ECX + 0x8c]
physicalRuntime_007dab9b:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009b7518]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_007daba1:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b751c]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_007daba6:
    RET 0x8
