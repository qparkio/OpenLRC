//Complete original0048fcc0; recovery\native\output\garage_physical_runtime_helper_owners\function_0048fcc0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0048fcc0:
    SUB ESP,0x8
physicalRuntime_0048fcc3:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_0048fcc7:
    FDIV dword ptr [ESP + 0x10]
physicalRuntime_0048fccb:
    FLD dword ptr [physicalRuntimeConstant008fad70]
physicalRuntime_0048fcd1:
    FADD ST(1), ST(0)
physicalRuntime_0048fcd3:
    FXCH ST(1)
physicalRuntime_0048fcd5:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0048fcd9:
    MOV EAX,dword ptr [ESP + 0x4]
physicalRuntime_0048fcdd:
    MOV EDX,EAX
physicalRuntime_0048fcdf:
    NOT EDX
physicalRuntime_0048fce1:
    SAR EDX,0x1f
physicalRuntime_0048fce4:
    AND EAX,EDX
physicalRuntime_0048fce6:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_0048fcea:
    FLD dword ptr [physicalRuntimeConstant008fad74]
physicalRuntime_0048fcf0:
    FADD dword ptr [ESP + 0x4]
physicalRuntime_0048fcf4:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0048fcf8:
    MOV EDX,dword ptr [ESP + 0x4]
physicalRuntime_0048fcfc:
    MOV EAX,EDX
physicalRuntime_0048fcfe:
    SAR EAX,0x1f
physicalRuntime_0048fd01:
    AND EDX,EAX
physicalRuntime_0048fd03:
    MOV dword ptr [ESP + 0x4],EDX
physicalRuntime_0048fd07:
    FLD dword ptr [physicalRuntimeConstant008fad78]
physicalRuntime_0048fd0d:
    FADD dword ptr [ESP + 0x4]
physicalRuntime_0048fd11:
    FCOM ST(1)
physicalRuntime_0048fd13:
    FNSTSW AX
physicalRuntime_0048fd15:
    SAHF
physicalRuntime_0048fd16:
    JBE physicalRuntime_0048fd1e
physicalRuntime_0048fd18:
    FSTP ST(1)
physicalRuntime_0048fd1a:
    FST dword ptr [ECX]
physicalRuntime_0048fd1c:
    JMP physicalRuntime_0048fd46
physicalRuntime_0048fd1e:
    FLD dword ptr [ECX]
physicalRuntime_0048fd20:
    FCOM ST(2)
physicalRuntime_0048fd22:
    FNSTSW AX
physicalRuntime_0048fd24:
    SAHF
physicalRuntime_0048fd25:
    JBE physicalRuntime_0048fd66
physicalRuntime_0048fd27:
    FSTP ST(1)
physicalRuntime_0048fd29:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a764]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_0048fd2f:
    FCHS
physicalRuntime_0048fd31:
    FMUL dword ptr [ESP + 0x14]
physicalRuntime_0048fd35:
    FADDP ST(1), ST(0)
physicalRuntime_0048fd37:
    FCOM ST(1)
physicalRuntime_0048fd39:
    FNSTSW AX
physicalRuntime_0048fd3b:
    SAHF
physicalRuntime_0048fd3c:
    FXCH ST(1)
physicalRuntime_0048fd3e:
    JNC physicalRuntime_0048fd42
physicalRuntime_0048fd40:
    FST ST(1)
physicalRuntime_0048fd42:
    FSTP ST(0)
physicalRuntime_0048fd44:
    FST dword ptr [ECX]
physicalRuntime_0048fd46:
    FMUL dword ptr [physicalRuntimeConstant008fad7c]
physicalRuntime_0048fd4c:
    FSTP dword ptr [ESP]
physicalRuntime_0048fd4f:
    CALL physicalRuntimeDependency007abc78
physicalRuntime_0048fd54:
    FMUL dword ptr [physicalRuntimeConstant008fad84]
physicalRuntime_0048fd5a:
    FADD dword ptr [physicalRuntimeConstant008fad80]
physicalRuntime_0048fd60:
    ADD ESP,0x8
physicalRuntime_0048fd63:
    RET 0xc
physicalRuntime_0048fd66:
    FSTP ST(0)
physicalRuntime_0048fd68:
    FSTP ST(1)
physicalRuntime_0048fd6a:
    JMP physicalRuntime_0048fd46
