//Complete original004829c8; recovery\native\output\contact_dispatch_and_score_owner\function_004829c8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004829c8:
    PUSH ESI
physicalRuntime_004829c9:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal0092a754]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_004829cf:
    MOV EAX,EDX
physicalRuntime_004829d1:
    INC EAX
physicalRuntime_004829d2:
    JZ physicalRuntime_004829db
physicalRuntime_004829d4:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a754]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_004829d9:
    JMP physicalRuntime_00482a11
physicalRuntime_004829db:
    ADD EDX,0x2
physicalRuntime_004829de:
    XOR ECX,ECX
physicalRuntime_004829e0:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal0092a754]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_004829e6:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931310]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_004829ec:
    TEST EDX,EDX
physicalRuntime_004829ee:
    JLE physicalRuntime_00482a11
physicalRuntime_004829f0:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931314]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004829f5:
    MOV dword ptr [ESP],EBX
physicalRuntime_004829f8:
    MOV EBX,dword ptr [EAX + ECX*0x4]
physicalRuntime_004829fb:
    INC ECX
physicalRuntime_004829fc:
    TEST EBX,EBX
physicalRuntime_004829fe:
    JZ physicalRuntime_00482a0a
physicalRuntime_00482a00:
    MOV dword ptr [EBX + 0x104],0x0
physicalRuntime_00482a0a:
    CMP ECX,EDX
physicalRuntime_00482a0c:
    JL physicalRuntime_004829f8
physicalRuntime_00482a0e:
    MOV EBX,dword ptr [ESP]
physicalRuntime_00482a11:
    POP ECX
physicalRuntime_00482a12:
    RET
