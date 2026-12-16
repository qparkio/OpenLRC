//Complete original00476474; recovery\native\output\garage_physical_runtime_dependencies\function_00476474.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00476474:
    SUB ESP,0x28
physicalRuntime_00476477:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009317ec]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
physicalRuntime_0047647e:
    TEST EAX,EAX
physicalRuntime_00476480:
    JZ physicalRuntime_00476486
physicalRuntime_00476482:
    ADD ESP,0x28
physicalRuntime_00476485:
    RET
physicalRuntime_00476486:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931294]
    MOV dword ptr [EDX],0x0
    POP EDX
physicalRuntime_00476490:
    XOR EDX,EDX
physicalRuntime_00476492:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931310]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_00476497:
    TEST EAX,EAX
physicalRuntime_00476499:
    JLE physicalRuntime_0047669d
physicalRuntime_0047649f:
    MOV dword ptr [ESP + 0xc],EBX
physicalRuntime_004764a3:
    MOV dword ptr [ESP + 0x8],ESI
physicalRuntime_004764a7:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_004764ab:
    MOV dword ptr [ESP],EBP
physicalRuntime_004764ae:
    MOV EBP,EDX
physicalRuntime_004764b0:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931314]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_004764b6:
    MOV EDI,dword ptr [ECX + EBP*0x4]
physicalRuntime_004764b9:
    TEST EDI,EDI
physicalRuntime_004764bb:
    JZ physicalRuntime_00476685
physicalRuntime_004764c1:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_004764c6:
    MOVZX EAX,AL
physicalRuntime_004764c9:
    TEST EAX,EAX
physicalRuntime_004764cb:
    JZ physicalRuntime_004764e0
physicalRuntime_004764cd:
    PUSH dword ptr [EDI + 0x22c]
physicalRuntime_004764d3:
    LEA ECX,[ESP + 0x20]
physicalRuntime_004764d7:
    MOV EDX,EDI
physicalRuntime_004764d9:
    CALL physicalRuntimeDependency00509bbc
physicalRuntime_004764de:
    JMP physicalRuntime_004764fe
physicalRuntime_004764e0:
    MOV EAX,dword ptr [EDI + 0x180]
physicalRuntime_004764e6:
    MOV dword ptr [ESP + 0x1c],EAX
physicalRuntime_004764ea:
    MOV EBX,dword ptr [EDI + 0x184]
physicalRuntime_004764f0:
    MOV dword ptr [ESP + 0x20],EBX
physicalRuntime_004764f4:
    MOV ESI,dword ptr [EDI + 0x188]
physicalRuntime_004764fa:
    MOV dword ptr [ESP + 0x24],ESI
physicalRuntime_004764fe:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799cc]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00476504:
    FMUL dword ptr [ESP + 0x1c]
physicalRuntime_00476508:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799f0]
    FADD dword ptr [EDX]
    POP EDX
physicalRuntime_0047650e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799d8]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00476514:
    FMUL dword ptr [ESP + 0x20]
physicalRuntime_00476518:
    FADDP ST(1), ST(0)
physicalRuntime_0047651a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799e4]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00476520:
    FMUL dword ptr [ESP + 0x24]
physicalRuntime_00476524:
    FADDP ST(1), ST(0)
physicalRuntime_00476526:
    FST dword ptr [ESP + 0x10]
physicalRuntime_0047652a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799d0]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00476530:
    FXCH ST(1)
physicalRuntime_00476532:
    FMUL st(0), ST(0)
physicalRuntime_00476534:
    FXCH ST(1)
physicalRuntime_00476536:
    FMUL dword ptr [ESP + 0x1c]
physicalRuntime_0047653a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799f4]
    FADD dword ptr [EDX]
    POP EDX
physicalRuntime_00476540:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799dc]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00476546:
    FMUL dword ptr [ESP + 0x20]
physicalRuntime_0047654a:
    FADDP ST(1), ST(0)
physicalRuntime_0047654c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799e8]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00476552:
    FMUL dword ptr [ESP + 0x24]
physicalRuntime_00476556:
    FADDP ST(1), ST(0)
physicalRuntime_00476558:
    FST dword ptr [ESP + 0x14]
physicalRuntime_0047655c:
    FMUL st(0), ST(0)
physicalRuntime_0047655e:
    FADDP ST(1), ST(0)
physicalRuntime_00476560:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799d4]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00476566:
    FMUL dword ptr [ESP + 0x1c]
physicalRuntime_0047656a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799f8]
    FADD dword ptr [EDX]
    POP EDX
physicalRuntime_00476570:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799e0]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00476576:
    FMUL dword ptr [ESP + 0x20]
physicalRuntime_0047657a:
    FADDP ST(1), ST(0)
physicalRuntime_0047657c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009799ec]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_00476582:
    FMUL dword ptr [ESP + 0x24]
physicalRuntime_00476586:
    FADDP ST(1), ST(0)
physicalRuntime_00476588:
    FLD ST(0)
physicalRuntime_0047658a:
    FMUL st(0), ST(0)
physicalRuntime_0047658c:
    FXCH ST(1)
physicalRuntime_0047658e:
    FST dword ptr [ESP + 0x18]
physicalRuntime_00476592:
    FXCH ST(1)
physicalRuntime_00476594:
    FADDP ST(2), ST(0)
physicalRuntime_00476596:
    FXCH ST(1)
physicalRuntime_00476598:
    FCOMP dword ptr [EDI + 0x124]
physicalRuntime_0047659e:
    FNSTSW AX
physicalRuntime_004765a0:
    SAHF
physicalRuntime_004765a1:
    JBE physicalRuntime_004765b9
physicalRuntime_004765a3:
    FSTP ST(0)
physicalRuntime_004765a5:
    MOV dword ptr [EDI + 0x164],0x0
physicalRuntime_004765af:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931310]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004765b4:
    JMP physicalRuntime_00476685
physicalRuntime_004765b9:
    FLD dword ptr [EDI + 0x120]
physicalRuntime_004765bf:
    FCHS
physicalRuntime_004765c1:
    FCOMPP
physicalRuntime_004765c3:
    FNSTSW AX
physicalRuntime_004765c5:
    SAHF
physicalRuntime_004765c6:
    JC physicalRuntime_004765dc
physicalRuntime_004765c8:
    MOV dword ptr [EDI + 0x164],0x1
physicalRuntime_004765d2:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931310]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004765d7:
    JMP physicalRuntime_00476685
physicalRuntime_004765dc:
    MOV dword ptr [EDI + 0x164],0x2
physicalRuntime_004765e6:
    MOV EAX,dword ptr [EDI]
physicalRuntime_004765e8:
    MOV ECX,EDI
physicalRuntime_004765ea:
    CALL dword ptr [EAX + 0x54]
physicalRuntime_004765ed:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931294]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004765f2:
    LEA ESI,[EAX + 0x1]
physicalRuntime_004765f5:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931290]
    MOV EBX,dword ptr [EDX]
    POP EDX
physicalRuntime_004765fb:
    CMP ESI,EBX
physicalRuntime_004765fd:
    JG physicalRuntime_0047660d
physicalRuntime_004765ff:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931294]
    MOV dword ptr [EDX],ESI
    POP EDX
physicalRuntime_00476605:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931298]
    MOV ESI,dword ptr [EDX]
    POP EDX
physicalRuntime_0047660b:
    JMP physicalRuntime_0047666f
physicalRuntime_0047660d:
    JLE physicalRuntime_0047662b
physicalRuntime_0047660f:
    ADD ESI,0xff
physicalRuntime_00476615:
    MOV EAX,0x80000001
physicalRuntime_0047661a:
    IMUL ESI
physicalRuntime_0047661c:
    ADD EDX,ESI
physicalRuntime_0047661e:
    SAR EDX,0x7
physicalRuntime_00476621:
    SAR ESI,0x1f
physicalRuntime_00476624:
    SUB EDX,ESI
physicalRuntime_00476626:
    MOV ESI,EDX
physicalRuntime_00476628:
    SHL ESI,0x8
physicalRuntime_0047662b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093129c]
    MOV EBX,dword ptr [EDX]
    POP EDX
physicalRuntime_00476631:
    ADD ESI,ESI
physicalRuntime_00476633:
    ADD ESI,ESI
physicalRuntime_00476635:
    ADD ESI,ESI
physicalRuntime_00476637:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00476639:
    MOV ECX,EBX
physicalRuntime_0047663b:
    PUSH ESI
physicalRuntime_0047663c:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931298]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_00476642:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_00476645:
    MOV ESI,EAX
physicalRuntime_00476647:
    MOV EAX,dword ptr [EBX]
physicalRuntime_00476649:
    MOV ECX,EBX
physicalRuntime_0047664b:
    PUSH ESI
physicalRuntime_0047664c:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_0047664f:
    TEST ESI,ESI
physicalRuntime_00476651:
    JZ physicalRuntime_004766a1
physicalRuntime_00476653:
    SHR EAX,0x3
physicalRuntime_00476656:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931290]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0047665b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931298]
    MOV dword ptr [EDX],ESI
    POP EDX
physicalRuntime_00476661:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931294]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_00476666:
    LEA EBX,[EAX + 0x1]
physicalRuntime_00476669:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931294]
    MOV dword ptr [EDX],EBX
    POP EDX
physicalRuntime_0047666f:
    MOV dword ptr [ESI + EAX*0x8],EDI
physicalRuntime_00476672:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931298]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_00476678:
    MOV dword ptr [ECX + EAX*0x8 + 0x4],0x3f800000
physicalRuntime_00476680:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931310]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_00476685:
    INC EBP
physicalRuntime_00476686:
    CMP EBP,EAX
physicalRuntime_00476688:
    JL physicalRuntime_004764b0
physicalRuntime_0047668e:
    MOV EBX,dword ptr [ESP + 0xc]
physicalRuntime_00476692:
    MOV ESI,dword ptr [ESP + 0x8]
physicalRuntime_00476696:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_0047669a:
    MOV EBP,dword ptr [ESP]
physicalRuntime_0047669d:
    ADD ESP,0x28
physicalRuntime_004766a0:
    RET
physicalRuntime_004766a1:
    PUSH 0x100
physicalRuntime_004766a6:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931298]
    MOV ECX,EDX
    POP EDX
physicalRuntime_004766ab:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931290]
    MOV EDX,EAX
    POP EAX
physicalRuntime_004766b0:
    PUSH 0x0
physicalRuntime_004766b2:
    PUSH 0x8
physicalRuntime_004766b4:
    PUSH 0x1
physicalRuntime_004766b6:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931294]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_004766bc:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal0093129c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_004766c2:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931294]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_004766c7:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_004766cc:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931298]
    MOV ESI,dword ptr [EDX]
    POP EDX
physicalRuntime_004766d2:
    JMP physicalRuntime_0047666f
