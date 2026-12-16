//Complete original004a24e0; recovery\native\output\garage_physical_lifecycle_tables\function_004a24e0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a24e0:
    PUSH EDI
physicalRuntime_004a24e1:
    MOV EDI,ECX
physicalRuntime_004a24e3:
    MOV ECX,dword ptr [EDI + 0x794]
physicalRuntime_004a24e9:
    TEST ECX,ECX
physicalRuntime_004a24eb:
    JZ physicalRuntime_004a2500
physicalRuntime_004a24ed:
    JZ physicalRuntime_004a24f6
physicalRuntime_004a24ef:
    PUSH 0x1
physicalRuntime_004a24f1:
    CALL physicalRuntimeDependency00401cac
physicalRuntime_004a24f6:
    MOV dword ptr [EDI + 0x794],0x0
physicalRuntime_004a2500:
    MOV ECX,dword ptr [EDI + 0x798]
physicalRuntime_004a2506:
    TEST ECX,ECX
physicalRuntime_004a2508:
    JZ physicalRuntime_004a251c
physicalRuntime_004a250a:
    JZ physicalRuntime_004a2512
physicalRuntime_004a250c:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a250e:
    PUSH 0x1
physicalRuntime_004a2510:
    CALL dword ptr [EAX]
physicalRuntime_004a2512:
    MOV dword ptr [EDI + 0x798],0x0
physicalRuntime_004a251c:
    ADD EDI,0x5b0
physicalRuntime_004a2522:
    MOV ECX,EDI
physicalRuntime_004a2524:
    CALL Native004a252c
physicalRuntime_004a2529:
    POP EDI
physicalRuntime_004a252a:
    RET
