//Complete original005505b4; recovery\native\output\garage_physical_runtime_ini_and_small_helpers\function_005505b4.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_005505b4:
    PUSH EBP
physicalRuntime_005505b5:
    XOR EBP,EBP
physicalRuntime_005505b7:
    MOV EDX,dword ptr [ECX + 0x4]
physicalRuntime_005505ba:
    TEST EDX,EDX
physicalRuntime_005505bc:
    JLE physicalRuntime_005505d2
physicalRuntime_005505be:
    CMP EDX,0x6
physicalRuntime_005505c1:
    JL physicalRuntime_005505cd
physicalRuntime_005505c3:
    LEA EAX,[EDX + -0x6]
physicalRuntime_005505c6:
    ADD EBP,0x5
physicalRuntime_005505c9:
    CMP EBP,EAX
physicalRuntime_005505cb:
    JLE physicalRuntime_005505c6
physicalRuntime_005505cd:
    INC EBP
physicalRuntime_005505ce:
    CMP EBP,EDX
physicalRuntime_005505d0:
    JL physicalRuntime_005505cd
physicalRuntime_005505d2:
    MOV EAX,dword ptr [ECX + 0x8]
physicalRuntime_005505d5:
    TEST EAX,EAX
physicalRuntime_005505d7:
    JZ physicalRuntime_005505e2
physicalRuntime_005505d9:
    MOV ECX,dword ptr [ECX + 0xc]
physicalRuntime_005505dc:
    MOV EDX,dword ptr [ECX]
physicalRuntime_005505de:
    PUSH EAX
physicalRuntime_005505df:
    CALL dword ptr [EDX + 0x24]
physicalRuntime_005505e2:
    POP EBP
physicalRuntime_005505e3:
    RET
