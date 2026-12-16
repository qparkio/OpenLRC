//Complete original00489d3c; recovery\native\output\garage_preparation_wheel_and_windows\function_00489d3c.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00489d3c:
    MOV EAX,dword ptr [ESP + 0x4]
physicalRuntime_00489d40:
    CMP EAX,dword ptr [ECX + 0x22c]
physicalRuntime_00489d46:
    JNZ physicalRuntime_00489d51
physicalRuntime_00489d48:
    MOV EAX,dword ptr [ECX + 0x228]
physicalRuntime_00489d4e:
    RET 0x4
physicalRuntime_00489d51:
    XOR EAX,EAX
physicalRuntime_00489d53:
    RET 0x4
