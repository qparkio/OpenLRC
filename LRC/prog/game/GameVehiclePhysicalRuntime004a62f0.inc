//Complete original004a62f0; recovery\native\output\garage_physical_runtime_tails\function_004a62f0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a62f0:
    PUSH EDI
physicalRuntime_004a62f1:
    PUSH ESI
physicalRuntime_004a62f2:
    SUB ESP,0x64
physicalRuntime_004a62f5:
    MOV EDI,ECX
physicalRuntime_004a62f7:
    MOVZX EAX,byte ptr [EDI + 0x800]
physicalRuntime_004a62fe:
    TEST EAX,EAX
physicalRuntime_004a6300:
    JZ physicalRuntime_004a6586
physicalRuntime_004a6306:
    FLD dword ptr [EDI + 0x1b8]
physicalRuntime_004a630c:
    FCOMP dword ptr [physicalRuntimeConstant008fb084]
physicalRuntime_004a6312:
    FNSTSW AX
physicalRuntime_004a6314:
    SAHF
physicalRuntime_004a6315:
    JZ physicalRuntime_004a658e
physicalRuntime_004a631b:
    FLD dword ptr [EDI + 0x804]
physicalRuntime_004a6321:
    FLD dword ptr [physicalRuntimeConstant008fb088]
physicalRuntime_004a6327:
    FCOM ST(1)
physicalRuntime_004a6329:
    FNSTSW AX
physicalRuntime_004a632b:
    SAHF
physicalRuntime_004a632c:
    JA physicalRuntime_004a64a6
physicalRuntime_004a6332:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_004a6336:
    FSUBP ST(2), ST(0)
physicalRuntime_004a6338:
    FCOMP ST(1)
physicalRuntime_004a633a:
    FNSTSW AX
physicalRuntime_004a633c:
    FSTP dword ptr [EDI + 0x804]
physicalRuntime_004a6342:
    SAHF
physicalRuntime_004a6343:
    JNC physicalRuntime_004a634d
physicalRuntime_004a6345:
    ADD ESP,0x64
physicalRuntime_004a6348:
    POP ESI
physicalRuntime_004a6349:
    POP EDI
physicalRuntime_004a634a:
    RET 0x4
physicalRuntime_004a634d:
    LEA EAX,[ESP + 0x40]
physicalRuntime_004a6351:
    MOV ECX,EDI
physicalRuntime_004a6353:
    PUSH EAX
physicalRuntime_004a6354:
    CALL physicalRuntimeDependency0048297c
physicalRuntime_004a6359:
    LEA ESI,[EDI + 0x168]
physicalRuntime_004a635f:
    LEA ECX,[ESP + 0x40]
physicalRuntime_004a6363:
    MOV EDX,ESI
physicalRuntime_004a6365:
    CALL Native00453994
physicalRuntime_004a636a:
    MOV EAX,dword ptr [EDI]
physicalRuntime_004a636c:
    MOV ECX,EDI
physicalRuntime_004a636e:
    CALL dword ptr [EAX + 0x74]
physicalRuntime_004a6371:
    XOR EDX,EDX
physicalRuntime_004a6373:
    LEA ECX,[ESP + 0x40]
physicalRuntime_004a6377:
    MOV dword ptr [ESP + 0x58],EDX
physicalRuntime_004a637b:
    MOV dword ptr [ESP + 0x5c],0x3f800000
physicalRuntime_004a6383:
    MOV dword ptr [ESP + 0x60],EDX
physicalRuntime_004a6387:
    LEA EDX,[ESP + 0x58]
physicalRuntime_004a638b:
    PUSH EDX
physicalRuntime_004a638c:
    PUSH ECX
physicalRuntime_004a638d:
    MOV ECX,EAX
physicalRuntime_004a638f:
    CALL Native00465124
physicalRuntime_004a6394:
    MOV EDX,dword ptr [EDI]
physicalRuntime_004a6396:
    LEA EAX,[ESP + 0x8]
physicalRuntime_004a639a:
    MOV ECX,EDI
physicalRuntime_004a639c:
    PUSH EAX
physicalRuntime_004a639d:
    CALL dword ptr [EDX]
physicalRuntime_004a639f:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_004a63a3:
    XOR EAX,EAX
physicalRuntime_004a63a5:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931734]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_004a63ab:
    FADD dword ptr [ESP + 0x2c]
physicalRuntime_004a63af:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a63b3:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931738]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_004a63b9:
    FADDP ST(1), ST(0)
physicalRuntime_004a63bb:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_004a63bf:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093173c]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_004a63c5:
    FADDP ST(1), ST(0)
physicalRuntime_004a63c7:
    FSTP dword ptr [ESP + 0x4c]
physicalRuntime_004a63cb:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_004a63cf:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931734]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_004a63d5:
    FADD dword ptr [ESP + 0x30]
physicalRuntime_004a63d9:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004a63dd:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931738]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_004a63e3:
    FADDP ST(1), ST(0)
physicalRuntime_004a63e5:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004a63e9:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093173c]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_004a63ef:
    FADDP ST(1), ST(0)
physicalRuntime_004a63f1:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_004a63f5:
    FLD dword ptr [ESP + 0x10]
physicalRuntime_004a63f9:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931734]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_004a63ff:
    FADD dword ptr [ESP + 0x34]
physicalRuntime_004a6403:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004a6407:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931738]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_004a640d:
    FADDP ST(1), ST(0)
physicalRuntime_004a640f:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_004a6413:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093173c]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_004a6419:
    FADDP ST(1), ST(0)
physicalRuntime_004a641b:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_004a641f:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931730]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_004a6425:
    PUSH EAX
physicalRuntime_004a6426:
    PUSH EAX
physicalRuntime_004a6427:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal0093172c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_004a642d:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931728]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_004a6433:
    LEA ECX,[ESP + 0x60]
physicalRuntime_004a6437:
    CALL Native00474220
physicalRuntime_004a643c:
    CALL physicalRuntimeDependency0050c9a0
physicalRuntime_004a6441:
    MOVZX EAX,AL
physicalRuntime_004a6444:
    TEST EAX,EAX
physicalRuntime_004a6446:
    JZ physicalRuntime_004a6494
physicalRuntime_004a6448:
    MOV ECX,EDI
physicalRuntime_004a644a:
    CALL physicalRuntimeDependency0050c9c8
physicalRuntime_004a644f:
    MOV EDX,EAX
physicalRuntime_004a6451:
    LEA EAX,[ESP + 0x40]
physicalRuntime_004a6455:
    MOV ECX,0x20646e73
physicalRuntime_004a645a:
    PUSH 0x0
physicalRuntime_004a645c:
    PUSH ESI
physicalRuntime_004a645d:
    PUSH EAX
physicalRuntime_004a645e:
    PUSH 0x20
physicalRuntime_004a6460:
    PUSH 0x1
physicalRuntime_004a6462:
    CALL Native0050d1b8
physicalRuntime_004a6467:
    MOV EAX,[physicalRuntimeConstant008fac40]
physicalRuntime_004a646c:
    MOV EDX,dword ptr [physicalRuntimeConstant008fac44]
physicalRuntime_004a6472:
    MOV ECX,EDI
physicalRuntime_004a6474:
    MOV dword ptr [ESP],EAX
physicalRuntime_004a6477:
    MOV dword ptr [ESP + 0x4],EDX
physicalRuntime_004a647b:
    CALL physicalRuntimeDependency0050c9c8
physicalRuntime_004a6480:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_004a6484:
    MOV ECX,0x6c707865
physicalRuntime_004a6489:
    PUSH 0x8
physicalRuntime_004a648b:
    LEA EDX,[ESP + 0x4]
physicalRuntime_004a648f:
    CALL physicalRuntimeDependency0050c9f4
physicalRuntime_004a6494:
    MOV dword ptr [EDI + 0x804],0xbf800000
physicalRuntime_004a649e:
    FLD dword ptr [physicalRuntimeConstant008fb088]
physicalRuntime_004a64a4:
    JMP physicalRuntime_004a64a8
physicalRuntime_004a64a6:
    FSTP ST(1)
physicalRuntime_004a64a8:
    FLD dword ptr [EDI + 0x808]
physicalRuntime_004a64ae:
    FLD dword ptr [ESP + 0x70]
physicalRuntime_004a64b2:
    FSUBP ST(1), ST(0)
physicalRuntime_004a64b4:
    FCOM ST(1)
physicalRuntime_004a64b6:
    FXCH ST(1)
physicalRuntime_004a64b8:
    FSTP ST(0)
physicalRuntime_004a64ba:
    FNSTSW AX
physicalRuntime_004a64bc:
    SAHF
physicalRuntime_004a64bd:
    FSTP dword ptr [EDI + 0x808]
physicalRuntime_004a64c3:
    JA physicalRuntime_004a6586
physicalRuntime_004a64c9:
    MOV EAX,dword ptr [EDI + 0x78c]
physicalRuntime_004a64cf:
    TEST EAX,EAX
physicalRuntime_004a64d1:
    JZ physicalRuntime_004a64d7
physicalRuntime_004a64d3:
    MOV byte ptr [EAX + 0x10],0x0
physicalRuntime_004a64d7:
    PUSH 0x0
physicalRuntime_004a64d9:
    MOV ECX,dword ptr [EDI + 0x798]
physicalRuntime_004a64df:
    CALL Native004c8030
physicalRuntime_004a64e4:
    MOV EDX,dword ptr [EDI + 0x78c]
physicalRuntime_004a64ea:
    MOV dword ptr [EDX + 0x1c],0x42c80000
physicalRuntime_004a64f1:
    FLD dword ptr [physicalRuntimeConstant008fb084]
physicalRuntime_004a64f7:
    FCOM dword ptr [EDI + 0x1b8]
physicalRuntime_004a64fd:
    FNSTSW AX
physicalRuntime_004a64ff:
    SAHF
physicalRuntime_004a6500:
    JZ physicalRuntime_004a65a0
physicalRuntime_004a6506:
    PUSH EDI
physicalRuntime_004a6507:
    MOV ECX,EDI
physicalRuntime_004a6509:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931740]
    FLD dword ptr [EDX]
    POP EDX
physicalRuntime_004a650f:
    FDIVP ST(1), ST(0)
physicalRuntime_004a6511:
    FSTP dword ptr [ESP]
physicalRuntime_004a6514:
    CALL physicalRuntimeDependency00487ac4
physicalRuntime_004a6519:
    MOV byte ptr [EDI + 0x800],0x0
physicalRuntime_004a6520:
    MOV ECX,EDI
physicalRuntime_004a6522:
    CALL Native004a4510
physicalRuntime_004a6527:
    MOV EAX,dword ptr [EDI + 0xa0c]
physicalRuntime_004a652d:
    TEST EAX,EAX
physicalRuntime_004a652f:
    JZ physicalRuntime_004a6542
physicalRuntime_004a6531:
    MOV EDX,dword ptr [EAX + 0x78c]
physicalRuntime_004a6537:
    TEST EDX,EDX
physicalRuntime_004a6539:
    JZ physicalRuntime_004a6542
physicalRuntime_004a653b:
    CMP EAX,EDI
physicalRuntime_004a653d:
    JZ physicalRuntime_004a6542
physicalRuntime_004a653f:
    INC dword ptr [EDX + 0x18]
physicalRuntime_004a6542:
    MOV dword ptr [EDI + 0xa0c],0x0
physicalRuntime_004a654c:
    CALL physicalRuntimeDependency0050c9a0
physicalRuntime_004a6551:
    MOVZX EAX,AL
physicalRuntime_004a6554:
    TEST EAX,EAX
physicalRuntime_004a6556:
    JZ physicalRuntime_004a6586
physicalRuntime_004a6558:
    MOV EAX,[physicalRuntimeConstant008fac48]
physicalRuntime_004a655d:
    MOV EDX,dword ptr [physicalRuntimeConstant008fac4c]
physicalRuntime_004a6563:
    MOV ECX,EDI
physicalRuntime_004a6565:
    MOV dword ptr [ESP + 0x38],EAX
physicalRuntime_004a6569:
    MOV dword ptr [ESP + 0x3c],EDX
physicalRuntime_004a656d:
    CALL physicalRuntimeDependency0050c9c8
physicalRuntime_004a6572:
    MOV dword ptr [ESP + 0x3c],EAX
physicalRuntime_004a6576:
    MOV ECX,0x6c707865
physicalRuntime_004a657b:
    PUSH 0x8
physicalRuntime_004a657d:
    LEA EDX,[ESP + 0x3c]
physicalRuntime_004a6581:
    CALL physicalRuntimeDependency0050c9f4
physicalRuntime_004a6586:
    ADD ESP,0x64
physicalRuntime_004a6589:
    POP ESI
physicalRuntime_004a658a:
    POP EDI
physicalRuntime_004a658b:
    RET 0x4
physicalRuntime_004a658e:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00931740]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_004a6594:
    MOV ECX,EDI
physicalRuntime_004a6596:
    CALL physicalRuntimeDependency00487ac4
physicalRuntime_004a659b:
    JMP physicalRuntime_004a631b
physicalRuntime_004a65a0:
    FSTP ST(0)
physicalRuntime_004a65a2:
    JMP physicalRuntime_004a6519
