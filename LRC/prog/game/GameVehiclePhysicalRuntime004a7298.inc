//Complete original004a7298; recovery\native\output\garage_physical_runtime_helper_owners\function_004a7298.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a7298:
    PUSH EDI
physicalRuntime_004a7299:
    PUSH ESI
physicalRuntime_004a729a:
    PUSH EBX
physicalRuntime_004a729b:
    MOV EBX,ECX
physicalRuntime_004a729d:
    CALL physicalRuntimeDependency004dad78
physicalRuntime_004a72a2:
    MOV ECX,EAX
physicalRuntime_004a72a4:
    CALL physicalRuntimeDependency004f5584
physicalRuntime_004a72a9:
    CMP EAX,EBX
physicalRuntime_004a72ab:
    JZ physicalRuntime_004a72b3
physicalRuntime_004a72ad:
    POP EBX
physicalRuntime_004a72ae:
    POP ESI
physicalRuntime_004a72af:
    POP EDI
physicalRuntime_004a72b0:
    RET 0x4
physicalRuntime_004a72b3:
    MOV ECX,EBX
physicalRuntime_004a72b5:
    CALL Native004a73b8
physicalRuntime_004a72ba:
    MOV EDX,dword ptr [EBX + 0x994]
physicalRuntime_004a72c0:
    TEST EDX,EDX
physicalRuntime_004a72c2:
    JNZ physicalRuntime_004a730a
physicalRuntime_004a72c4:
    MOVZX ESI,AL
physicalRuntime_004a72c7:
    TEST ESI,ESI
physicalRuntime_004a72c9:
    JZ physicalRuntime_004a730a
physicalRuntime_004a72cb:
    MOV dword ptr [EBX + 0x994],0x1
physicalRuntime_004a72d5:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092d358]
    MOV EDI,dword ptr [EDX]
    POP EDX
physicalRuntime_004a72db:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009a1f84]
    MOV ESI,dword ptr [EDX]
    POP EDX
physicalRuntime_004a72e1:
    MOV dword ptr [EBX + 0x998],0x0
physicalRuntime_004a72eb:
    MOV ECX,dword ptr [EBX + 0x98c]
physicalRuntime_004a72f1:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a72f3:
    CALL dword ptr [EAX + 0x10]
physicalRuntime_004a72f6:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092d358]
    MOV dword ptr [EDX],EDI
    POP EDX
physicalRuntime_004a72fc:
    MOV EDX,dword ptr [EBX + 0x994]
physicalRuntime_004a7302:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009a1f84]
    MOV dword ptr [EDX],ESI
    POP EDX
physicalRuntime_004a7308:
    JMP physicalRuntime_004a7319
physicalRuntime_004a730a:
    CMP EDX,0x1
physicalRuntime_004a730d:
    JZ physicalRuntime_004a7387
physicalRuntime_004a730f:
    CMP EDX,0x2
physicalRuntime_004a7312:
    JZ physicalRuntime_004a7365
physicalRuntime_004a7314:
    CMP EDX,0x3
physicalRuntime_004a7317:
    JZ physicalRuntime_004a7342
physicalRuntime_004a7319:
    TEST EDX,EDX
physicalRuntime_004a731b:
    JZ physicalRuntime_004a733c
physicalRuntime_004a731d:
    FLD dword ptr [EBX + 0x998]
physicalRuntime_004a7323:
    MOV ECX,dword ptr [EBX + 0x98c]
physicalRuntime_004a7329:
    FADD dword ptr [ESP + 0x10]
physicalRuntime_004a732d:
    FSTP dword ptr [EBX + 0x998]
physicalRuntime_004a7333:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a7335:
    PUSH dword ptr [ESP + 0x10]
physicalRuntime_004a7339:
    CALL dword ptr [EAX + 0x18]
physicalRuntime_004a733c:
    POP EBX
physicalRuntime_004a733d:
    POP ESI
physicalRuntime_004a733e:
    POP EDI
physicalRuntime_004a733f:
    RET 0x4
physicalRuntime_004a7342:
    FLD dword ptr [EBX + 0x998]
physicalRuntime_004a7348:
    FCOMP dword ptr [EBX + 0x99c]
physicalRuntime_004a734e:
    FNSTSW AX
physicalRuntime_004a7350:
    SAHF
physicalRuntime_004a7351:
    JBE physicalRuntime_004a7319
physicalRuntime_004a7353:
    XOR EDX,EDX
physicalRuntime_004a7355:
    XOR EAX,EAX
physicalRuntime_004a7357:
    MOV dword ptr [EBX + 0x994],EAX
physicalRuntime_004a735d:
    MOV dword ptr [EBX + 0x998],EAX
physicalRuntime_004a7363:
    JMP physicalRuntime_004a7319
physicalRuntime_004a7365:
    MOVZX EAX,AL
physicalRuntime_004a7368:
    TEST EAX,EAX
physicalRuntime_004a736a:
    JNZ physicalRuntime_004a7319
physicalRuntime_004a736c:
    MOV EDX,0x3
physicalRuntime_004a7371:
    MOV dword ptr [EBX + 0x994],0x3
physicalRuntime_004a737b:
    MOV dword ptr [EBX + 0x998],0x0
physicalRuntime_004a7385:
    JMP physicalRuntime_004a7319
physicalRuntime_004a7387:
    FLD dword ptr [EBX + 0x998]
physicalRuntime_004a738d:
    FCOMP dword ptr [EBX + 0x99c]
physicalRuntime_004a7393:
    FNSTSW AX
physicalRuntime_004a7395:
    SAHF
physicalRuntime_004a7396:
    JBE physicalRuntime_004a7319
physicalRuntime_004a7398:
    MOV EDX,0x2
physicalRuntime_004a739d:
    MOV dword ptr [EBX + 0x994],0x2
physicalRuntime_004a73a7:
    MOV dword ptr [EBX + 0x998],0x0
physicalRuntime_004a73b1:
    JMP physicalRuntime_004a7319
