//Complete original004a8ba4; recovery\native\output\garage_physical_lifecycle_tables\function_004a8ba4.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a8ba4:
    MOV EAX,dword ptr [ECX + 0x78c]
physicalRuntime_004a8baa:
    TEST EAX,EAX
physicalRuntime_004a8bac:
    JZ physicalRuntime_004a8bbc
physicalRuntime_004a8bae:
    MOVZX EAX,byte ptr [EAX + 0x10]
physicalRuntime_004a8bb2:
    TEST EAX,EAX
physicalRuntime_004a8bb4:
    JZ physicalRuntime_004a8bbc
physicalRuntime_004a8bb6:
    MOV EAX,0x1
physicalRuntime_004a8bbb:
    RET
physicalRuntime_004a8bbc:
    XOR EAX,EAX
physicalRuntime_004a8bbe:
    RET
