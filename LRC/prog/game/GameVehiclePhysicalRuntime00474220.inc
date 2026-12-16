//Complete original00474220; recovery\native\output\garage_physical_runtime_helper_owners\function_00474220.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00474220:
    PUSH EBP
physicalRuntime_00474221:
    MOV EBP,ESP
physicalRuntime_00474223:
    AND ESP,0xfffffff8
physicalRuntime_00474226:
    SUB ESP,0x48
physicalRuntime_00474229:
    MOV EDX,ECX
physicalRuntime_0047422b:
    XOR EAX,EAX
physicalRuntime_0047422d:
    FLD dword ptr [EBP + 0x8]
physicalRuntime_00474230:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931310]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_00474236:
    TEST ECX,ECX
physicalRuntime_00474238:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a764]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_0047423e:
    JLE physicalRuntime_00474443
physicalRuntime_00474244:
    MOV dword ptr [ESP + 0x1c],ESI
physicalRuntime_00474248:
    MOV dword ptr [ESP + 0x20],EDI
physicalRuntime_0047424c:
    MOV dword ptr [ESP + 0x24],EBX
physicalRuntime_00474250:
    MOV EDI,EAX
physicalRuntime_00474252:
    MOV EAX,ECX
physicalRuntime_00474254:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_00474258:
    MOV EBX,EDX
physicalRuntime_0047425a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931314]
    MOV ESI,dword ptr [EDX]
    POP EDX
physicalRuntime_00474260:
    MOV ESI,dword ptr [ESI + EDI*0x4]
physicalRuntime_00474263:
    TEST ESI,ESI
physicalRuntime_00474265:
    JZ physicalRuntime_00474421
physicalRuntime_0047426b:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_00474270:
    MOVZX EAX,AL
physicalRuntime_00474273:
    TEST EAX,EAX
physicalRuntime_00474275:
    JZ physicalRuntime_00474296
physicalRuntime_00474277:
    PUSH dword ptr [ESI + 0x22c]
physicalRuntime_0047427d:
    LEA ECX,[ESP + 0xc]
physicalRuntime_00474281:
    MOV EDX,ESI
physicalRuntime_00474283:
    CALL physicalRuntimeDependency00509bbc
physicalRuntime_00474288:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_0047428c:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_00474290:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_00474294:
    JMP physicalRuntime_004742c6
physicalRuntime_00474296:
    FLD dword ptr [ESI + 0x180]
physicalRuntime_0047429c:
    MOV EAX,dword ptr [ESI + 0x180]
physicalRuntime_004742a2:
    MOV dword ptr [ESP + 0x8],EAX
physicalRuntime_004742a6:
    MOV EAX,dword ptr [ESI + 0x184]
physicalRuntime_004742ac:
    FLD dword ptr [ESI + 0x184]
physicalRuntime_004742b2:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_004742b6:
    FLD dword ptr [ESI + 0x188]
physicalRuntime_004742bc:
    MOV EAX,dword ptr [ESI + 0x188]
physicalRuntime_004742c2:
    MOV dword ptr [ESP + 0x10],EAX
physicalRuntime_004742c6:
    FXCH ST(2)
physicalRuntime_004742c8:
    FSUB dword ptr [EBX]
physicalRuntime_004742ca:
    FMUL st(0), ST(0)
physicalRuntime_004742cc:
    FXCH ST(1)
physicalRuntime_004742ce:
    FSUB dword ptr [EBX + 0x4]
physicalRuntime_004742d1:
    FMUL st(0), ST(0)
physicalRuntime_004742d3:
    FADDP ST(1), ST(0)
physicalRuntime_004742d5:
    FXCH ST(1)
physicalRuntime_004742d7:
    FSUB dword ptr [EBX + 0x8]
physicalRuntime_004742da:
    FMUL st(0), ST(0)
physicalRuntime_004742dc:
    FADDP ST(1), ST(0)
physicalRuntime_004742de:
    FSQRT
physicalRuntime_004742e0:
    FCOM dword ptr [EBP + 0x18]
physicalRuntime_004742e3:
    FNSTSW AX
physicalRuntime_004742e5:
    SAHF
physicalRuntime_004742e6:
    JBE physicalRuntime_004742f4
physicalRuntime_004742e8:
    FSTP ST(0)
physicalRuntime_004742ea:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931310]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004742ef:
    JMP physicalRuntime_00474421
physicalRuntime_004742f4:
    FCHS
physicalRuntime_004742f6:
    FMUL dword ptr [EBP + 0x14]
physicalRuntime_004742f9:
    FSTP dword ptr [ESP]
physicalRuntime_004742fc:
    CALL physicalRuntimeDependency007abc00
physicalRuntime_00474301:
    MOV EAX,dword ptr [ESI]
physicalRuntime_00474303:
    PUSH EDI
physicalRuntime_00474304:
    FMUL dword ptr [EBP + 0x10]
physicalRuntime_00474307:
    MOV ECX,ESI
physicalRuntime_00474309:
    FSTP dword ptr [ESP]
physicalRuntime_0047430c:
    CALL dword ptr [EAX + 0x68]
physicalRuntime_0047430f:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931314]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_00474314:
    MOV EAX,dword ptr [EAX + EDI*0x4]
physicalRuntime_00474317:
    TEST byte ptr [EAX + 0x250],0x1
physicalRuntime_0047431e:
    JNZ physicalRuntime_0047441c
physicalRuntime_00474324:
    XOR EDX,EDX
physicalRuntime_00474326:
    MOV ECX,dword ptr [ESI + 0x1c0]
physicalRuntime_0047432c:
    TEST ECX,ECX
physicalRuntime_0047432e:
    JLE physicalRuntime_0047443c
physicalRuntime_00474334:
    FLD qword ptr [physicalRuntimeConstant008fa9a8]
physicalRuntime_0047433a:
    LEA EAX,[EDX + EDX*0x1]
physicalRuntime_0047433d:
    ADD EAX,EAX
physicalRuntime_0047433f:
    ADD EAX,EAX
physicalRuntime_00474341:
    ADD EAX,EAX
physicalRuntime_00474343:
    ADD EAX,EAX
physicalRuntime_00474345:
    ADD EAX,EAX
physicalRuntime_00474347:
    MOV dword ptr [ESP + 0x30],ESI
physicalRuntime_0047434b:
    MOV dword ptr [ESP + 0x18],EDI
physicalRuntime_0047434f:
    MOV ESI,EDX
physicalRuntime_00474351:
    MOV EDX,ECX
physicalRuntime_00474353:
    MOV dword ptr [ESP + 0x2c],EBX
physicalRuntime_00474357:
    MOV EBX,EAX
physicalRuntime_00474359:
    FSTP ST(0)
physicalRuntime_0047435b:
    MOV EDI,dword ptr [ESP + 0x30]
physicalRuntime_0047435f:
    MOV EDI,dword ptr [EDI + 0x1c4]
physicalRuntime_00474365:
    MOV EAX,dword ptr [ESP + 0x2c]
physicalRuntime_00474369:
    FLD dword ptr [EBX + EDI*0x1 + 0x20]
physicalRuntime_0047436d:
    FSUB dword ptr [EAX]
physicalRuntime_0047436f:
    FST dword ptr [ESP + 0x3c]
physicalRuntime_00474373:
    FMUL st(0), ST(0)
physicalRuntime_00474375:
    FLD dword ptr [EBX + EDI*0x1 + 0x24]
physicalRuntime_00474379:
    FSUB dword ptr [EAX + 0x4]
physicalRuntime_0047437c:
    FST dword ptr [ESP + 0x38]
physicalRuntime_00474380:
    FMUL st(0), ST(0)
physicalRuntime_00474382:
    FLD dword ptr [EBX + EDI*0x1 + 0x28]
physicalRuntime_00474386:
    FXCH ST(1)
physicalRuntime_00474388:
    FADDP ST(2), ST(0)
physicalRuntime_0047438a:
    FSUB dword ptr [EAX + 0x8]
physicalRuntime_0047438d:
    FST dword ptr [ESP + 0x40]
physicalRuntime_00474391:
    FMUL st(0), ST(0)
physicalRuntime_00474393:
    FADDP ST(1), ST(0)
physicalRuntime_00474395:
    FSQRT
physicalRuntime_00474397:
    FST dword ptr [ESP + 0x34]
physicalRuntime_0047439b:
    FABS
physicalRuntime_0047439d:
    FCOMP qword ptr [physicalRuntimeConstant008fa9a8]
physicalRuntime_004743a3:
    FNSTSW AX
physicalRuntime_004743a5:
    SAHF
physicalRuntime_004743a6:
    JBE physicalRuntime_00474401
physicalRuntime_004743a8:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004743ac:
    FCHS
physicalRuntime_004743ae:
    FMUL dword ptr [EBP + 0xc]
physicalRuntime_004743b1:
    FSTP dword ptr [ESP]
physicalRuntime_004743b4:
    CALL physicalRuntimeDependency007abc00
physicalRuntime_004743b9:
    MOV ECX,dword ptr [ESP + 0x30]
physicalRuntime_004743bd:
    FMUL dword ptr [ESP + 0x28]
physicalRuntime_004743c1:
    FMUL dword ptr [EBX + EDI*0x1 + 0x3c]
physicalRuntime_004743c5:
    FDIV dword ptr [ESP + 0x34]
physicalRuntime_004743c9:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009a14a0]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_004743cf:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_004743d3:
    FMUL st(0), ST(1)
physicalRuntime_004743d5:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_004743d9:
    FMUL st(0), ST(2)
physicalRuntime_004743db:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_004743df:
    FMULP ST(3), ST(0)
physicalRuntime_004743e1:
    FXCH ST(1)
physicalRuntime_004743e3:
    FSUBR dword ptr [EBX + EDI*0x1 + 0x2c]
physicalRuntime_004743e7:
    FSTP dword ptr [EBX + EDI*0x1 + 0x2c]
physicalRuntime_004743eb:
    FSUBR dword ptr [EBX + EDI*0x1 + 0x30]
physicalRuntime_004743ef:
    FSTP dword ptr [EBX + EDI*0x1 + 0x30]
physicalRuntime_004743f3:
    FSUBR dword ptr [EBX + EDI*0x1 + 0x34]
physicalRuntime_004743f7:
    FSTP dword ptr [EBX + EDI*0x1 + 0x34]
physicalRuntime_004743fb:
    MOV EDX,dword ptr [ECX + 0x1c0]
physicalRuntime_00474401:
    ADD EBX,0x40
physicalRuntime_00474404:
    INC ESI
physicalRuntime_00474405:
    CMP ESI,EDX
physicalRuntime_00474407:
    JL physicalRuntime_0047435b
physicalRuntime_0047440d:
    MOV EDI,dword ptr [ESP + 0x18]
physicalRuntime_00474411:
    MOV EBX,dword ptr [ESP + 0x2c]
physicalRuntime_00474415:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931310]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0047441a:
    JMP physicalRuntime_00474421
physicalRuntime_0047441c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931310]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_00474421:
    INC EDI
physicalRuntime_00474422:
    CMP EDI,EAX
physicalRuntime_00474424:
    JL physicalRuntime_0047425a
physicalRuntime_0047442a:
    MOV ESI,dword ptr [ESP + 0x1c]
physicalRuntime_0047442e:
    MOV EDI,dword ptr [ESP + 0x20]
physicalRuntime_00474432:
    MOV EBX,dword ptr [ESP + 0x24]
physicalRuntime_00474436:
    MOV ESP,EBP
physicalRuntime_00474438:
    POP EBP
physicalRuntime_00474439:
    RET 0x14
physicalRuntime_0047443c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931310]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_00474441:
    JMP physicalRuntime_00474421
physicalRuntime_00474443:
    FSTP ST(0)
physicalRuntime_00474445:
    JMP physicalRuntime_00474436
