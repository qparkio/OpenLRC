//Complete original004a39ac; recovery\native\output\garage_physical_lifecycle_tables\function_004a39ac.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a39ac:
    PUSH EDI
physicalRuntime_004a39ad:
    MOV EDI,ECX
physicalRuntime_004a39af:
    MOVZX EAX,byte ptr [ESP + 0x8]
physicalRuntime_004a39b4:
    TEST EAX,EAX
physicalRuntime_004a39b6:
    JZ physicalRuntime_004a39f3
physicalRuntime_004a39b8:
    MOV EAX,dword ptr [EDI + 0x790]
physicalRuntime_004a39be:
    CMP dword ptr [EAX + 0x20],0x0
physicalRuntime_004a39c2:
    JZ physicalRuntime_004a39f3
physicalRuntime_004a39c4:
    MOV ECX,EDI
physicalRuntime_004a39c6:
    CALL physicalRuntimeDependency00420af8
physicalRuntime_004a39cb:
    MOVZX EAX,AL
physicalRuntime_004a39ce:
    TEST EAX,EAX
physicalRuntime_004a39d0:
    JNZ physicalRuntime_004a39e4
physicalRuntime_004a39d2:
    MOV ECX,EDI
physicalRuntime_004a39d4:
    CALL physicalRuntimeDependency00420af0
physicalRuntime_004a39d9:
    MOV ECX,dword ptr [EDI + 0x790]
physicalRuntime_004a39df:
    CALL physicalRuntimeDependency00462598
physicalRuntime_004a39e4:
    MOV EAX,dword ptr [EDI + 0x790]
physicalRuntime_004a39ea:
    MOVZX ECX,byte ptr [EAX + 0x8]
physicalRuntime_004a39ee:
    CALL physicalRuntimeDependency00420ae0
physicalRuntime_004a39f3:
    POP EDI
physicalRuntime_004a39f4:
    RET 0x4
