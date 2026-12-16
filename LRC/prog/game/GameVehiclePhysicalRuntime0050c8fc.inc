//Complete original0050c8fc; recovery\native\output\replay_all_existing\function_0050c8fc.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0050c8fc:
    PUSH EDI
physicalRuntime_0050c8fd:
    PUSH ESI
physicalRuntime_0050c8fe:
    PUSH ESI
physicalRuntime_0050c8ff:
    MOV EDI,ECX
physicalRuntime_0050c901:
    PUSH dword ptr [EDI + 0x22c]
physicalRuntime_0050c907:
    PUSH EDI
physicalRuntime_0050c908:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009320e8]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0050c90e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00932134]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0050c914:
    CALL physicalRuntimeDependency00509860
physicalRuntime_0050c919:
    FLD dword ptr [EAX + 0x1c]
physicalRuntime_0050c91c:
    MOV ECX,EDI
physicalRuntime_0050c91e:
    FSTP dword ptr [ESP]
physicalRuntime_0050c921:
    CALL physicalRuntimeDependency0050d7cc
physicalRuntime_0050c926:
    MOV ESI,EAX
physicalRuntime_0050c928:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00932134]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0050c92e:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0050c930:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009320e8]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0050c935:
    DEC EDX
physicalRuntime_0050c936:
    CMP EAX,EDX
physicalRuntime_0050c938:
    JGE physicalRuntime_0050c971
physicalRuntime_0050c93a:
    CMP ESI,-0x1
physicalRuntime_0050c93d:
    JZ physicalRuntime_0050c971
physicalRuntime_0050c93f:
    INC EAX
physicalRuntime_0050c940:
    PUSH dword ptr [EDI + 0x22c]
physicalRuntime_0050c946:
    PUSH EDI
physicalRuntime_0050c947:
    PUSH EAX
physicalRuntime_0050c948:
    CALL physicalRuntimeDependency00509860
physicalRuntime_0050c94d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009320f4]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_0050c953:
    CMP ESI,0x1
physicalRuntime_0050c956:
    FLD dword ptr [EAX + 0x1c]
physicalRuntime_0050c959:
    JZ physicalRuntime_0050c978
physicalRuntime_0050c95b:
    FLD dword ptr [physicalRuntimeConstant008fc234]
physicalRuntime_0050c961:
    FSUB st(0), ST(2)
physicalRuntime_0050c963:
    FXCH ST(2)
physicalRuntime_0050c965:
    FMULP ST(1), ST(0)
physicalRuntime_0050c967:
    FLD dword ptr [ESP]
physicalRuntime_0050c96a:
    FMULP ST(2), ST(0)
physicalRuntime_0050c96c:
    FADDP ST(1), ST(0)
physicalRuntime_0050c96e:
    FSTP dword ptr [ESP]
physicalRuntime_0050c971:
    FLD dword ptr [ESP]
physicalRuntime_0050c974:
    POP ECX
physicalRuntime_0050c975:
    POP ESI
physicalRuntime_0050c976:
    POP EDI
physicalRuntime_0050c977:
    RET
physicalRuntime_0050c978:
    FSTP ST(1)
physicalRuntime_0050c97a:
    FSTP dword ptr [ESP]
physicalRuntime_0050c97d:
    JMP physicalRuntime_0050c971
