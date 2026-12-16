//Complete original004c98f4; recovery\native\output\garage_physical_runtime_remaining_owners\function_004c98f4.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004c98f4:
    PUSH ESI
physicalRuntime_004c98f5:
    PUSH EBX
physicalRuntime_004c98f6:
    SUB ESP,0x8
physicalRuntime_004c98f9:
    MOV EDX,dword ptr [ESP + 0x14]
physicalRuntime_004c98fd:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_004c9901:
    CMP EAX,-0x1
physicalRuntime_004c9904:
    JZ physicalRuntime_004c9962
physicalRuntime_004c9906:
    LEA ESI,[EDX + EDX*0x4]
physicalRuntime_004c9909:
    LEA EBX,[ESI + ESI*0x1]
physicalRuntime_004c990c:
    ADD EBX,EBX
physicalRuntime_004c990e:
    ADD EBX,EBX
physicalRuntime_004c9910:
    ADD EBX,ECX
physicalRuntime_004c9912:
    MOV EDX,dword ptr [EBX + 0x10]
physicalRuntime_004c9915:
    CMP EDX,-0x1
physicalRuntime_004c9918:
    JZ physicalRuntime_004c9962
physicalRuntime_004c991a:
    MOV dword ptr [ECX + ESI*0x8 + 0x10],EAX
physicalRuntime_004c991e:
    XOR ESI,ESI
physicalRuntime_004c9920:
    MOV dword ptr [ESP + 0x4],ECX
physicalRuntime_004c9924:
    MOV dword ptr [ESP],EDI
physicalRuntime_004c9927:
    MOV EDI,EAX
physicalRuntime_004c9929:
    MOV EDX,dword ptr [EBX + ESI*0x4 + 0x4]
physicalRuntime_004c992d:
    TEST EDX,EDX
physicalRuntime_004c992f:
    JL physicalRuntime_004c9951
physicalRuntime_004c9931:
    CMP ESI,EDI
physicalRuntime_004c9933:
    MOV EAX,0x0
physicalRuntime_004c9938:
    MOV ECX,dword ptr [ESP + 0x4]
physicalRuntime_004c993c:
    SETNZ AL
physicalRuntime_004c993f:
    MOV ECX,dword ptr [ECX]
physicalRuntime_004c9941:
    MOV ECX,dword ptr [ECX + 0x230]
physicalRuntime_004c9947:
    PUSH EAX
physicalRuntime_004c9948:
    MOV ECX,dword ptr [ECX + 0xc]
physicalRuntime_004c994b:
    PUSH EDX
physicalRuntime_004c994c:
    CALL physicalRuntimeDependency0068c814
physicalRuntime_004c9951:
    INC ESI
physicalRuntime_004c9952:
    CMP ESI,0x3
physicalRuntime_004c9955:
    JL physicalRuntime_004c9929
physicalRuntime_004c9957:
    MOV EDI,dword ptr [ESP]
physicalRuntime_004c995a:
    ADD ESP,0x8
physicalRuntime_004c995d:
    POP EBX
physicalRuntime_004c995e:
    POP ESI
physicalRuntime_004c995f:
    RET 0x8
physicalRuntime_004c9962:
    ADD ESP,0x8
physicalRuntime_004c9965:
    POP EBX
physicalRuntime_004c9966:
    POP ESI
physicalRuntime_004c9967:
    RET 0x8
