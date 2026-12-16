//Complete original004a3970; recovery\native\output\garage_physical_lifecycle_tables\function_004a3970.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a3970:
    PUSH EDI
physicalRuntime_004a3971:
    PUSH EBX
physicalRuntime_004a3972:
    MOV EDI,ECX
physicalRuntime_004a3974:
    MOV EBX,dword ptr [ESP + 0xc]
physicalRuntime_004a3978:
    TEST EBX,EBX
physicalRuntime_004a397a:
    MOV dword ptr [EDI + 0x11c],EBX
physicalRuntime_004a3980:
    MOV dword ptr [EDI + 0x78c],0x0
physicalRuntime_004a398a:
    JZ physicalRuntime_004a39a5
physicalRuntime_004a398c:
    MOV EAX,dword ptr [EBX]
physicalRuntime_004a398e:
    MOV ECX,EBX
physicalRuntime_004a3990:
    PUSH 0x5a845c54
physicalRuntime_004a3995:
    CALL dword ptr [EAX + 0xc]
physicalRuntime_004a3998:
    MOVZX EAX,AL
physicalRuntime_004a399b:
    TEST EAX,EAX
physicalRuntime_004a399d:
    JZ physicalRuntime_004a39a5
physicalRuntime_004a399f:
    MOV dword ptr [EDI + 0x78c],EBX
physicalRuntime_004a39a5:
    POP EBX
physicalRuntime_004a39a6:
    POP EDI
physicalRuntime_004a39a7:
    RET 0x4
