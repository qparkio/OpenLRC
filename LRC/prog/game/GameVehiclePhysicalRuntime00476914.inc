//Complete original00476914; recovery\native\output\garage_physical_runtime_tails\function_00476914.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00476914:
    PUSH ESI
physicalRuntime_00476915:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009317ec]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
physicalRuntime_0047691c:
    TEST EAX,EAX
physicalRuntime_0047691e:
    JZ physicalRuntime_00476922
physicalRuntime_00476920:
    POP ECX
physicalRuntime_00476921:
    RET
physicalRuntime_00476922:
    CALL physicalRuntimeDependency0064d138
physicalRuntime_00476927:
    XOR EAX,EAX
physicalRuntime_00476929:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931294]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0047692f:
    TEST EDX,EDX
physicalRuntime_00476931:
    JLE physicalRuntime_0047695b
physicalRuntime_00476933:
    MOV dword ptr [ESP],ESI
physicalRuntime_00476936:
    MOV ESI,EAX
physicalRuntime_00476938:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931298]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0047693d:
    MOV ECX,dword ptr [EAX + ESI*0x8]
physicalRuntime_00476940:
    TEST ECX,ECX
physicalRuntime_00476942:
    JZ physicalRuntime_00476953
physicalRuntime_00476944:
    FLD dword ptr [EAX + ESI*0x8 + 0x4]
physicalRuntime_00476948:
    FCOMP qword ptr [physicalRuntimeConstant008fa9b0]
physicalRuntime_0047694e:
    FNSTSW AX
physicalRuntime_00476950:
    SAHF
physicalRuntime_00476951:
    JZ physicalRuntime_00476967
physicalRuntime_00476953:
    INC ESI
physicalRuntime_00476954:
    CMP ESI,EDX
physicalRuntime_00476956:
    JL physicalRuntime_00476938
physicalRuntime_00476958:
    MOV ESI,dword ptr [ESP]
physicalRuntime_0047695b:
    CALL physicalRuntimeDependency0064d7ec
physicalRuntime_00476960:
    CALL physicalRuntimeDependency004c5708
physicalRuntime_00476965:
    POP ECX
physicalRuntime_00476966:
    RET
physicalRuntime_00476967:
    MOV EDX,dword ptr [ECX]
physicalRuntime_00476969:
    PUSH 0x3f800000
physicalRuntime_0047696e:
    CALL dword ptr [EDX + 0x5c]
physicalRuntime_00476971:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931294]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_00476977:
    JMP physicalRuntime_00476953
