//Complete original00483aec; recovery\native\output\garage_physical_runtime_tails\function_00483aec.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00483aec:
    PUSH EBP
physicalRuntime_00483aed:
    MOV EBP,ECX
physicalRuntime_00483aef:
    MOV ECX,dword ptr [EBP + 0xa8]
physicalRuntime_00483af5:
    TEST ECX,ECX
physicalRuntime_00483af7:
    JZ physicalRuntime_00483b58
physicalRuntime_00483af9:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_00483afd:
    FCHS
physicalRuntime_00483aff:
    FCOMP dword ptr [EBP + 0x94]
physicalRuntime_00483b05:
    FNSTSW AX
physicalRuntime_00483b07:
    SAHF
physicalRuntime_00483b08:
    JBE physicalRuntime_00483b58
physicalRuntime_00483b0a:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_00483b0e:
    PUSH EAX
physicalRuntime_00483b0f:
    CALL Native00690f90
physicalRuntime_00483b14:
    FLD dword ptr [EBP + 0x94]
physicalRuntime_00483b1a:
    PUSH EDI
physicalRuntime_00483b1b:
    MOV ECX,dword ptr [EBP + 0xa8]
physicalRuntime_00483b21:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_00483b25:
    FSUB st(0), ST(1)
physicalRuntime_00483b27:
    FLD dword ptr [EBP + 0x98]
physicalRuntime_00483b2d:
    FSUBRP ST(2), ST(0)
physicalRuntime_00483b2f:
    FDIVRP ST(1), ST(0)
physicalRuntime_00483b31:
    FSTP dword ptr [ESP]
physicalRuntime_00483b34:
    CALL Native00691018
physicalRuntime_00483b39:
    MOV ECX,dword ptr [EBP + 0xa8]
physicalRuntime_00483b3f:
    CALL Native006918a0
physicalRuntime_00483b44:
    MOVZX EAX,AL
physicalRuntime_00483b47:
    TEST EAX,EAX
physicalRuntime_00483b49:
    JNZ physicalRuntime_00483b58
physicalRuntime_00483b4b:
    PUSH 0x0
physicalRuntime_00483b4d:
    MOV ECX,dword ptr [EBP + 0xa8]
physicalRuntime_00483b53:
    CALL Native00690d04
physicalRuntime_00483b58:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_00483b5c:
    FCOMP dword ptr [EBP + 0x9c]
physicalRuntime_00483b62:
    FNSTSW AX
physicalRuntime_00483b64:
    SAHF
physicalRuntime_00483b65:
    JBE physicalRuntime_00483bba
physicalRuntime_00483b67:
    MOV EDX,dword ptr [ESP + 0x14]
physicalRuntime_00483b6b:
    MOV EAX,dword ptr [EDX]
physicalRuntime_00483b6d:
    MOV dword ptr [EBP + 0xd4],EAX
physicalRuntime_00483b73:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_00483b77:
    MOV EAX,dword ptr [EAX + 0x4]
physicalRuntime_00483b7a:
    MOV dword ptr [EBP + 0xd8],EAX
physicalRuntime_00483b80:
    MOV EAX,dword ptr [ESP + 0x14]
physicalRuntime_00483b84:
    MOV EAX,dword ptr [EAX + 0x8]
physicalRuntime_00483b87:
    MOV dword ptr [EBP + 0xdc],EAX
physicalRuntime_00483b8d:
    FLD dword ptr [EBP + 0x9c]
physicalRuntime_00483b93:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_00483b97:
    FSUB st(0), ST(1)
physicalRuntime_00483b99:
    FLD dword ptr [EBP + 0xa0]
physicalRuntime_00483b9f:
    FSUBRP ST(2), ST(0)
physicalRuntime_00483ba1:
    FDIVRP ST(1), ST(0)
physicalRuntime_00483ba3:
    FLD dword ptr [EBP + 0xf0]
physicalRuntime_00483ba9:
    FCOM ST(1)
physicalRuntime_00483bab:
    FNSTSW AX
physicalRuntime_00483bad:
    SAHF
physicalRuntime_00483bae:
    JC physicalRuntime_00483bb2
physicalRuntime_00483bb0:
    FST ST(1)
physicalRuntime_00483bb2:
    FSTP ST(0)
physicalRuntime_00483bb4:
    FSTP dword ptr [EBP + 0xf0]
physicalRuntime_00483bba:
    POP EBP
physicalRuntime_00483bbb:
    RET 0x10
