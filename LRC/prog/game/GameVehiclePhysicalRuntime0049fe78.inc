//Complete original0049fe78; recovery\native\output\garage_physical_runtime_tails\function_0049fe78.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0049fe78:
    MOVZX EAX,byte ptr [ESP + 0x4]
physicalRuntime_0049fe7d:
    TEST EAX,EAX
physicalRuntime_0049fe7f:
    JZ physicalRuntime_0049fe89
physicalRuntime_0049fe81:
    MOV EDX,dword ptr [ECX + 0x458]
physicalRuntime_0049fe87:
    JMP physicalRuntime_0049fe8f
physicalRuntime_0049fe89:
    MOV EDX,dword ptr [ECX + 0x45c]
physicalRuntime_0049fe8f:
    TEST EDX,EDX
physicalRuntime_0049fe91:
    JZ physicalRuntime_0049fead
physicalRuntime_0049fe93:
    LEA EAX,[ECX + 0x180]
physicalRuntime_0049fe99:
    ADD ECX,0x168
physicalRuntime_0049fe9f:
    PUSH ECX
physicalRuntime_0049fea0:
    MOV ECX,EDX
physicalRuntime_0049fea2:
    PUSH EAX
physicalRuntime_0049fea3:
    PUSH 0x3f800000
physicalRuntime_0049fea8:
    CALL Native00690e20
physicalRuntime_0049fead:
    RET 0x4
