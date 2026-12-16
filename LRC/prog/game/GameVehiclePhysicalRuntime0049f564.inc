//Complete original0049f564; recovery\native\output\garage_physical_lifecycle_tables\function_0049f564.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0049f564:
    SUB ESP,0x8
physicalRuntime_0049f567:
    MOV EAX,dword ptr [ESP + 0x10]
physicalRuntime_0049f56b:
    MOV EDX,dword ptr [ESP + 0x14]
physicalRuntime_0049f56f:
    TEST EAX,EAX
physicalRuntime_0049f571:
    JZ physicalRuntime_0049f6e1
physicalRuntime_0049f577:
    TEST EDX,EDX
physicalRuntime_0049f579:
    JZ physicalRuntime_0049f6e1
physicalRuntime_0049f57f:
    FLD dword ptr [EAX]
physicalRuntime_0049f581:
    FLD ST(0)
physicalRuntime_0049f583:
    FLD dword ptr [EDX]
physicalRuntime_0049f585:
    FSUB ST(1), ST(0)
physicalRuntime_0049f587:
    FXCH ST(1)
physicalRuntime_0049f589:
    FMUL st(0), ST(0)
physicalRuntime_0049f58b:
    FXCH ST(1)
physicalRuntime_0049f58d:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_0049f591:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_0049f594:
    FLD dword ptr [EDX + 0x4]
physicalRuntime_0049f597:
    FLD ST(1)
physicalRuntime_0049f599:
    FSUB st(0), ST(1)
physicalRuntime_0049f59b:
    FLD dword ptr [EAX + 0x8]
physicalRuntime_0049f59e:
    FLD ST(0)
physicalRuntime_0049f5a0:
    FXCH ST(2)
physicalRuntime_0049f5a2:
    FMUL st(0), ST(0)
physicalRuntime_0049f5a4:
    FLD dword ptr [EDX + 0x8]
physicalRuntime_0049f5a7:
    FSUB ST(3), ST(0)
physicalRuntime_0049f5a9:
    FXCH ST(1)
physicalRuntime_0049f5ab:
    FADDP ST(6), ST(0)
physicalRuntime_0049f5ad:
    FXCH ST(2)
physicalRuntime_0049f5af:
    FMUL st(0), ST(0)
physicalRuntime_0049f5b1:
    FADDP ST(5), ST(0)
physicalRuntime_0049f5b3:
    FXCH ST(4)
physicalRuntime_0049f5b5:
    FSQRT
physicalRuntime_0049f5b7:
    FLD dword ptr [ECX + 0x4c8]
physicalRuntime_0049f5bd:
    FDIV ST(1), ST(0)
physicalRuntime_0049f5bf:
    FXCH ST(1)
physicalRuntime_0049f5c1:
    FCOM qword ptr [physicalRuntimeConstant008facf0]
physicalRuntime_0049f5c7:
    FNSTSW AX
physicalRuntime_0049f5c9:
    SAHF
physicalRuntime_0049f5ca:
    JA physicalRuntime_0049f635
physicalRuntime_0049f5cc:
    FSTP ST(5)
physicalRuntime_0049f5ce:
    FSTP ST(3)
physicalRuntime_0049f5d0:
    FSTP ST(4)
physicalRuntime_0049f5d2:
    FSTP ST(1)
physicalRuntime_0049f5d4:
    FSTP ST(2)
physicalRuntime_0049f5d6:
    FSTP ST(1)
physicalRuntime_0049f5d8:
    FLD dword ptr [physicalRuntimeConstant008faf6c]
physicalRuntime_0049f5de:
    FCOM ST(1)
physicalRuntime_0049f5e0:
    FNSTSW AX
physicalRuntime_0049f5e2:
    SAHF
physicalRuntime_0049f5e3:
    JNC physicalRuntime_0049f5ef
physicalRuntime_0049f5e5:
    FADDP ST(1), ST(0)
physicalRuntime_0049f5e7:
    FDIV dword ptr [physicalRuntimeConstant008faf74]
physicalRuntime_0049f5ed:
    JMP physicalRuntime_0049f5f9
physicalRuntime_0049f5ef:
    FSTP ST(0)
physicalRuntime_0049f5f1:
    FLD dword ptr [physicalRuntimeConstant008faf70]
physicalRuntime_0049f5f7:
    FMULP ST(1), ST(0)
physicalRuntime_0049f5f9:
    MOV ECX,dword ptr [ECX + 0x4bc]
physicalRuntime_0049f5ff:
    MOV EDX,dword ptr [ESP + 0xc]
physicalRuntime_0049f603:
    LEA EAX,[EDX + EDX*0x4]
physicalRuntime_0049f606:
    ADD EAX,EAX
physicalRuntime_0049f608:
    ADD EAX,EAX
physicalRuntime_0049f60a:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0049f60d:
    ADD EDX,EDX
physicalRuntime_0049f60f:
    ADD EDX,EDX
physicalRuntime_0049f611:
    ADD EDX,EDX
physicalRuntime_0049f613:
    SUB EDX,EAX
physicalRuntime_0049f615:
    FCOM dword ptr [EDX + ECX*0x1 + 0xec]
physicalRuntime_0049f61c:
    FNSTSW AX
physicalRuntime_0049f61e:
    SAHF
physicalRuntime_0049f61f:
    JBE physicalRuntime_0049f628
physicalRuntime_0049f621:
    FST dword ptr [EDX + ECX*0x1 + 0xec]
physicalRuntime_0049f628:
    FSTP ST(0)
physicalRuntime_0049f62a:
    MOV EAX,0x1
physicalRuntime_0049f62f:
    ADD ESP,0x8
physicalRuntime_0049f632:
    RET 0xc
physicalRuntime_0049f635:
    FSTP ST(0)
physicalRuntime_0049f637:
    FXCH ST(5)
physicalRuntime_0049f639:
    FSUBR dword ptr [ESP + 0x4]
physicalRuntime_0049f63d:
    FXCH ST(2)
physicalRuntime_0049f63f:
    FSUBR ST(3), ST(0)
physicalRuntime_0049f641:
    FXCH ST(1)
physicalRuntime_0049f643:
    FSUBR ST(4), ST(0)
physicalRuntime_0049f645:
    FLD ST(2)
physicalRuntime_0049f647:
    FMUL st(0), ST(0)
physicalRuntime_0049f649:
    FLD ST(4)
physicalRuntime_0049f64b:
    FMUL st(0), ST(0)
physicalRuntime_0049f64d:
    FADDP ST(1), ST(0)
physicalRuntime_0049f64f:
    FLD ST(5)
physicalRuntime_0049f651:
    FMUL st(0), ST(0)
physicalRuntime_0049f653:
    FADDP ST(1), ST(0)
physicalRuntime_0049f655:
    FSQRT
physicalRuntime_0049f657:
    FST dword ptr [ESP]
physicalRuntime_0049f65a:
    FLD dword ptr [physicalRuntimeConstant008faf64]
physicalRuntime_0049f660:
    FXCH ST(1)
physicalRuntime_0049f662:
    FCOMP ST(1)
physicalRuntime_0049f664:
    FNSTSW AX
physicalRuntime_0049f666:
    SAHF
physicalRuntime_0049f667:
    JZ physicalRuntime_0049f6c5
physicalRuntime_0049f669:
    FSTP ST(0)
physicalRuntime_0049f66b:
    FLD dword ptr [ESP]
physicalRuntime_0049f66e:
    FDIV ST(3), ST(0)
physicalRuntime_0049f670:
    FDIV ST(4), ST(0)
physicalRuntime_0049f672:
    FDIVP ST(5), ST(0)
physicalRuntime_0049f674:
    FXCH ST(2)
physicalRuntime_0049f676:
    FMUL st(0), ST(5)
physicalRuntime_0049f678:
    FXCH ST(3)
physicalRuntime_0049f67a:
    FMUL st(0), ST(5)
physicalRuntime_0049f67c:
    FXCH ST(5)
physicalRuntime_0049f67e:
    FMULP ST(4), ST(0)
physicalRuntime_0049f680:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_0049f684:
    FSUBRP ST(3), ST(0)
physicalRuntime_0049f686:
    FSUBRP ST(4), ST(0)
physicalRuntime_0049f688:
    FXCH ST(1)
physicalRuntime_0049f68a:
    FSTP dword ptr [EDX]
physicalRuntime_0049f68c:
    FSUBRP ST(1), ST(0)
physicalRuntime_0049f68e:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_0049f692:
    FXCH ST(1)
physicalRuntime_0049f694:
    FSTP dword ptr [EDX + 0x4]
physicalRuntime_0049f697:
    LEA EAX,[EAX + EAX*0x4]
physicalRuntime_0049f69a:
    ADD EAX,EAX
physicalRuntime_0049f69c:
    FSTP dword ptr [EDX + 0x8]
physicalRuntime_0049f69f:
    ADD EAX,EAX
physicalRuntime_0049f6a1:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0049f6a4:
    ADD EDX,EDX
physicalRuntime_0049f6a6:
    ADD EDX,EDX
physicalRuntime_0049f6a8:
    ADD EDX,EDX
physicalRuntime_0049f6aa:
    SUB EDX,EAX
physicalRuntime_0049f6ac:
    MOV ECX,dword ptr [ECX + 0x4bc]
physicalRuntime_0049f6b2:
    XOR EAX,EAX
physicalRuntime_0049f6b4:
    MOV dword ptr [EDX + ECX*0x1 + 0xec],0x3f800000
physicalRuntime_0049f6bf:
    ADD ESP,0x8
physicalRuntime_0049f6c2:
    RET 0xc
physicalRuntime_0049f6c5:
    FSTP ST(5)
physicalRuntime_0049f6c7:
    FSTP ST(3)
physicalRuntime_0049f6c9:
    FSTP ST(1)
physicalRuntime_0049f6cb:
    FLD dword ptr [physicalRuntimeConstant008faf64]
physicalRuntime_0049f6d1:
    FLD dword ptr [physicalRuntimeConstant008faf64]
physicalRuntime_0049f6d7:
    FXCH ST(4)
physicalRuntime_0049f6d9:
    FXCH ST(2)
physicalRuntime_0049f6db:
    FXCH ST(1)
physicalRuntime_0049f6dd:
    FXCH ST(3)
physicalRuntime_0049f6df:
    JMP physicalRuntime_0049f674
physicalRuntime_0049f6e1:
    MOV EAX,dword ptr [ESP + 0xc]
physicalRuntime_0049f6e5:
    LEA EAX,[EAX + EAX*0x4]
physicalRuntime_0049f6e8:
    ADD EAX,EAX
physicalRuntime_0049f6ea:
    ADD EAX,EAX
physicalRuntime_0049f6ec:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0049f6ef:
    ADD EDX,EDX
physicalRuntime_0049f6f1:
    ADD EDX,EDX
physicalRuntime_0049f6f3:
    ADD EDX,EDX
physicalRuntime_0049f6f5:
    SUB EDX,EAX
physicalRuntime_0049f6f7:
    MOV ECX,dword ptr [ECX + 0x4bc]
physicalRuntime_0049f6fd:
    XOR EAX,EAX
physicalRuntime_0049f6ff:
    MOV dword ptr [EDX + ECX*0x1 + 0xec],0x0
physicalRuntime_0049f70a:
    ADD ESP,0x8
physicalRuntime_0049f70d:
    RET 0xc
