//Complete original0042d1f0; recovery\native\output\garage_physical_runtime_helper_owners\function_0042d1f0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0042d1f0:
    PUSH EBP
physicalRuntime_0042d1f1:
    MOV EBP,ESP
physicalRuntime_0042d1f3:
    PUSH -0x1
physicalRuntime_0042d1f5:
    PUSH offset lrcPhysicalRuntimeHandler0042d1f0
physicalRuntime_0042d1fa:
    MOV EAX,FS:[0x0]
physicalRuntime_0042d200:
    PUSH EAX
physicalRuntime_0042d201:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_0042d208:
    SUB ESP,0x114
physicalRuntime_0042d20e:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_0042d211:
    MOV dword ptr [EBP + -0x64],EDI
physicalRuntime_0042d214:
    MOV dword ptr [EBP + -0x60],ESI
physicalRuntime_0042d217:
    MOV dword ptr [EBP + -0x5c],EBX
physicalRuntime_0042d21a:
    MOV dword ptr [EBP + -0x54],EDX
physicalRuntime_0042d21d:
    MOV dword ptr [EBP + -0x58],ECX
physicalRuntime_0042d220:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930940]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
physicalRuntime_0042d227:
    TEST EAX,EAX
physicalRuntime_0042d229:
    JZ physicalRuntime_0042ddc4
physicalRuntime_0042d22f:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930950]
    CMP dword ptr [EDX],0x0
    POP EDX
physicalRuntime_0042d236:
    JZ physicalRuntime_0042ddc4
physicalRuntime_0042d23c:
    MOV EAX,ECX
physicalRuntime_0042d23e:
    TEST EAX,EAX
physicalRuntime_0042d240:
    JZ physicalRuntime_0042ddc4
physicalRuntime_0042d246:
    CALL Native0042cebc
physicalRuntime_0042d24b:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009b6a30]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0042d251:
    MOV EAX,0x0
physicalRuntime_0042d256:
    MOV dword ptr [EBP - 0x118],EAX
physicalRuntime_0042d25c:
    MOV dword ptr [EBP - 0x11c],EAX
physicalRuntime_0042d262:
    MOV dword ptr [EBP - 0x120],EAX
physicalRuntime_0042d268:
    MOV dword ptr [EBP - 0x114],EDX
physicalRuntime_0042d26e:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_0042d275:
    XOR EAX,EAX
physicalRuntime_0042d277:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042d27d:
    MOV dword ptr [EBP + -0x68],EAX
physicalRuntime_0042d280:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0042d282:
    PUSH 0x20
physicalRuntime_0042d284:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00930950]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0042d28a:
    PUSH EAX
physicalRuntime_0042d28b:
    CALL dword ptr [EDX + 0x138]
physicalRuntime_0042d291:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930950]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042d297:
    MOV EBX,dword ptr [ECX]
physicalRuntime_0042d299:
    XOR EDX,EDX
physicalRuntime_0042d29b:
    LEA EAX,[EBP + -0x68]
physicalRuntime_0042d29e:
    PUSH 0x14
physicalRuntime_0042d2a0:
    PUSH EAX
physicalRuntime_0042d2a1:
    PUSH EDX
physicalRuntime_0042d2a2:
    PUSH EDX
physicalRuntime_0042d2a3:
    CALL dword ptr [EBX + 0x14]
physicalRuntime_0042d2a6:
    TEST EAX,EAX
physicalRuntime_0042d2a8:
    JZ physicalRuntime_0042df49
physicalRuntime_0042d2ae:
    MOV ESI,0x400
physicalRuntime_0042d2b3:
    XOR EAX,EAX
physicalRuntime_0042d2b5:
    MOV EDX,dword ptr [EBP + -0x54]
physicalRuntime_0042d2b8:
    MOV dword ptr [EBP + -0x50],EAX
physicalRuntime_0042d2bb:
    CMP dword ptr [EDX + 0x4],0x0
physicalRuntime_0042d2bf:
    JLE physicalRuntime_0042dbf1
physicalRuntime_0042d2c5:
    MOV EAX,dword ptr [EBP + -0x54]
physicalRuntime_0042d2c8:
    MOV EDI,dword ptr [EAX + 0x8]
physicalRuntime_0042d2cb:
    MOV EAX,dword ptr [EBP + -0x50]
physicalRuntime_0042d2ce:
    MOV dword ptr [EBP + -0x40],EDI
physicalRuntime_0042d2d1:
    LEA EAX,[EAX + EAX*0x1]
physicalRuntime_0042d2d4:
    ADD EAX,EAX
physicalRuntime_0042d2d6:
    ADD EAX,EAX
physicalRuntime_0042d2d8:
    LEA EBX,[EAX + EAX*0x1]
physicalRuntime_0042d2db:
    ADD EBX,EBX
physicalRuntime_0042d2dd:
    ADD EBX,EBX
physicalRuntime_0042d2df:
    ADD EBX,EBX
physicalRuntime_0042d2e1:
    ADD EBX,EAX
physicalRuntime_0042d2e3:
    MOV dword ptr [EBP + -0x44],EBX
physicalRuntime_0042d2e6:
    MOV EAX,dword ptr [EBX + EDI*0x1]
physicalRuntime_0042d2e9:
    MOV ECX,dword ptr [EBP + -0x58]
physicalRuntime_0042d2ec:
    MOV dword ptr [EBP - 0x98],EAX
physicalRuntime_0042d2f2:
    MOV EAX,dword ptr [EBX + EDI*0x1 + 0x4]
physicalRuntime_0042d2f6:
    LEA EDX,[EBP - 0x120]
physicalRuntime_0042d2fc:
    MOV dword ptr [EBP - 0x94],EAX
physicalRuntime_0042d302:
    MOV EAX,dword ptr [EBX + EDI*0x1 + 0x8]
physicalRuntime_0042d306:
    MOV dword ptr [EBP - 0x90],EAX
physicalRuntime_0042d30c:
    MOV EAX,dword ptr [EBX + EDI*0x1 + 0xc]
physicalRuntime_0042d310:
    MOV dword ptr [EBP - 0x8c],EAX
physicalRuntime_0042d316:
    MOV EAX,dword ptr [EBX + EDI*0x1 + 0x10]
physicalRuntime_0042d31a:
    MOV dword ptr [EBP - 0x88],EAX
physicalRuntime_0042d320:
    MOV EAX,dword ptr [EBX + EDI*0x1 + 0x14]
physicalRuntime_0042d324:
    MOV dword ptr [EBP - 0x84],EAX
physicalRuntime_0042d32a:
    MOV EAX,dword ptr [EBX + EDI*0x1 + 0x18]
physicalRuntime_0042d32e:
    MOV dword ptr [EBP + -0x80],EAX
physicalRuntime_0042d331:
    MOV EAX,dword ptr [EBX + EDI*0x1 + 0x1c]
physicalRuntime_0042d335:
    MOV dword ptr [EBP + -0x7c],EAX
physicalRuntime_0042d338:
    MOV EAX,dword ptr [EBX + EDI*0x1 + 0x20]
physicalRuntime_0042d33c:
    MOV dword ptr [EBP + -0x78],EAX
physicalRuntime_0042d33f:
    MOV EAX,dword ptr [EBX + EDI*0x1 + 0x24]
physicalRuntime_0042d343:
    MOV dword ptr [EBP + -0x74],EAX
physicalRuntime_0042d346:
    MOV EAX,dword ptr [EBX + EDI*0x1 + 0x28]
physicalRuntime_0042d34a:
    MOV dword ptr [EBP + -0x70],EAX
physicalRuntime_0042d34d:
    MOV EAX,dword ptr [EBX + EDI*0x1 + 0x2c]
physicalRuntime_0042d351:
    MOV dword ptr [EBP + -0x4c],EAX
physicalRuntime_0042d354:
    MOV EAX,dword ptr [EBX + EDI*0x1 + 0x84]
physicalRuntime_0042d35b:
    LEA EDI,[EDI + EBX*0x1 + 0x6c]
physicalRuntime_0042d35f:
    MOV dword ptr [EBP + -0x3c],EAX
physicalRuntime_0042d362:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042d364:
    MOV EBX,0x1
physicalRuntime_0042d369:
    PUSH EBX
physicalRuntime_0042d36a:
    PUSH 0x0
physicalRuntime_0042d36c:
    PUSH EBX
physicalRuntime_0042d36d:
    PUSH EBX
physicalRuntime_0042d36e:
    MOV EBX,dword ptr [EBP + -0x3c]
physicalRuntime_0042d371:
    PUSH EDI
physicalRuntime_0042d372:
    PUSH EDX
physicalRuntime_0042d373:
    CALL dword ptr [EAX + 0x84]
physicalRuntime_0042d379:
    XOR EDI,EDI
physicalRuntime_0042d37b:
    CMP dword ptr [EBP - 0x11c],0x0
physicalRuntime_0042d382:
    JLE physicalRuntime_0042dbd4
physicalRuntime_0042d388:
    MOV EAX,dword ptr [EBP + -0x4c]
physicalRuntime_0042d38b:
    MOV dword ptr [EBP + -0x6c],EAX
physicalRuntime_0042d38e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308c0]
    MOVZX EAX,byte ptr [EDX]
    POP EDX
physicalRuntime_0042d395:
    TEST AL,0x1
physicalRuntime_0042d397:
    JNZ physicalRuntime_0042d3a3
physicalRuntime_0042d399:
    OR EAX,0xffffff01
physicalRuntime_0042d39e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308c0]
    MOV [EDX],AL
    POP EDX
physicalRuntime_0042d3a3:
    MOV dword ptr [EBP + -0x38],ESI
physicalRuntime_0042d3a6:
    LEA EAX,[EDI + EDI*0x1]
physicalRuntime_0042d3a9:
    ADD EAX,EAX
physicalRuntime_0042d3ab:
    MOV dword ptr [EBP + -0x34],EDI
physicalRuntime_0042d3ae:
    LEA EDX,[EAX + EAX*0x8]
physicalRuntime_0042d3b1:
    MOV ECX,dword ptr [EBP - 0x118]
physicalRuntime_0042d3b7:
    MOV EAX,dword ptr [EDX + ECX*0x1]
physicalRuntime_0042d3ba:
    MOV EDI,dword ptr [EBP + -0x44]
physicalRuntime_0042d3bd:
    FLD dword ptr [EDX + ECX*0x1]
physicalRuntime_0042d3c0:
    FSTP dword ptr [EBP + -0x30]
physicalRuntime_0042d3c3:
    FLD dword ptr [EDX + ECX*0x1]
physicalRuntime_0042d3c6:
    FSTP dword ptr [EBP + -0x2c]
physicalRuntime_0042d3c9:
    FLD dword ptr [EDX + ECX*0x1]
physicalRuntime_0042d3cc:
    FSTP dword ptr [EBP + -0x28]
physicalRuntime_0042d3cf:
    FLD dword ptr [EDX + ECX*0x1]
physicalRuntime_0042d3d2:
    FLD dword ptr [EDX + ECX*0x1]
physicalRuntime_0042d3d5:
    FLD dword ptr [EDX + ECX*0x1]
physicalRuntime_0042d3d8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308e0]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042d3dd:
    MOV EAX,dword ptr [EDX + ECX*0x1 + 0x4]
physicalRuntime_0042d3e1:
    FLD dword ptr [EDX + ECX*0x1 + 0x4]
physicalRuntime_0042d3e5:
    FSTP dword ptr [EBP + -0x24]
physicalRuntime_0042d3e8:
    FLD dword ptr [EDX + ECX*0x1 + 0x4]
physicalRuntime_0042d3ec:
    FLD dword ptr [EDX + ECX*0x1 + 0x4]
physicalRuntime_0042d3f0:
    FLD dword ptr [EDX + ECX*0x1 + 0x4]
physicalRuntime_0042d3f4:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308e4]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042d3f9:
    MOV EAX,dword ptr [EDX + ECX*0x1 + 0x8]
physicalRuntime_0042d3fd:
    FLD dword ptr [EDX + ECX*0x1 + 0x8]
physicalRuntime_0042d401:
    FSTP dword ptr [EBP + -0x20]
physicalRuntime_0042d404:
    FLD dword ptr [EDX + ECX*0x1 + 0x8]
physicalRuntime_0042d408:
    FSTP dword ptr [EBP + -0x1c]
physicalRuntime_0042d40b:
    FLD dword ptr [EDX + ECX*0x1 + 0x8]
physicalRuntime_0042d40f:
    FSTP dword ptr [EBP + -0x18]
physicalRuntime_0042d412:
    FLD dword ptr [EDX + ECX*0x1 + 0x8]
physicalRuntime_0042d416:
    FSTP dword ptr [EBP + -0x14]
physicalRuntime_0042d419:
    FLD dword ptr [EDX + ECX*0x1 + 0x8]
physicalRuntime_0042d41d:
    FLD dword ptr [EDX + ECX*0x1 + 0x8]
physicalRuntime_0042d421:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308e8]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042d426:
    FXCH ST(5)
physicalRuntime_0042d428:
    FMUL dword ptr [EBP - 0x98]
physicalRuntime_0042d42e:
    FADD dword ptr [EBP + -0x74]
physicalRuntime_0042d431:
    FXCH ST(2)
physicalRuntime_0042d433:
    FMUL dword ptr [EBP - 0x8c]
physicalRuntime_0042d439:
    FADDP ST(2), ST(0)
physicalRuntime_0042d43b:
    FXCH ST(4)
physicalRuntime_0042d43d:
    FMUL dword ptr [EBP + -0x80]
physicalRuntime_0042d440:
    FADDP ST(1), ST(0)
physicalRuntime_0042d442:
    FSTP dword ptr [EBP - 0xd4]
physicalRuntime_0042d448:
    FXCH ST(3)
physicalRuntime_0042d44a:
    FMUL dword ptr [EBP - 0x94]
physicalRuntime_0042d450:
    FADD dword ptr [EBP + -0x70]
physicalRuntime_0042d453:
    FXCH ST(3)
physicalRuntime_0042d455:
    FMUL dword ptr [EBP - 0x88]
physicalRuntime_0042d45b:
    FADDP ST(3), ST(0)
physicalRuntime_0042d45d:
    FXCH ST(1)
physicalRuntime_0042d45f:
    FMUL dword ptr [EBP + -0x7c]
physicalRuntime_0042d462:
    FADDP ST(2), ST(0)
physicalRuntime_0042d464:
    FXCH ST(1)
physicalRuntime_0042d466:
    FSTP dword ptr [EBP - 0xd0]
physicalRuntime_0042d46c:
    FXCH ST(1)
physicalRuntime_0042d46e:
    FMUL dword ptr [EBP - 0x90]
physicalRuntime_0042d474:
    FADD dword ptr [EBP + -0x6c]
physicalRuntime_0042d477:
    FXCH ST(1)
physicalRuntime_0042d479:
    FMUL dword ptr [EBP - 0x84]
physicalRuntime_0042d47f:
    FADDP ST(1), ST(0)
physicalRuntime_0042d481:
    FLD dword ptr [EBP + -0x14]
physicalRuntime_0042d484:
    FMUL dword ptr [EBP + -0x78]
physicalRuntime_0042d487:
    FADDP ST(1), ST(0)
physicalRuntime_0042d489:
    FSTP dword ptr [EBP - 0xcc]
physicalRuntime_0042d48f:
    MOV EAX,dword ptr [EBP - 0xd4]
physicalRuntime_0042d495:
    MOV ECX,dword ptr [EBP - 0xd0]
physicalRuntime_0042d49b:
    FLD dword ptr [EBP + -0x24]
physicalRuntime_0042d49e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a634]
    FADD dword ptr [EDX]
    POP EDX
physicalRuntime_0042d4a4:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308e4]
    FST dword ptr [EDX]
    POP EDX
physicalRuntime_0042d4aa:
    FLD ST(0)
physicalRuntime_0042d4ac:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308ec]
    MOV dword ptr [EDX],EBX
    POP EDX
physicalRuntime_0042d4b2:
    MOV dword ptr [EBP - 0xa0],EAX
physicalRuntime_0042d4b8:
    MOV dword ptr [EBP - 0x9c],ECX
physicalRuntime_0042d4be:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308f0]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042d4c3:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308f4]
    MOV dword ptr [EDX],ECX
    POP EDX
physicalRuntime_0042d4c9:
    MOV EAX,dword ptr [EBP + -0x40]
physicalRuntime_0042d4cc:
    XOR ECX,ECX
physicalRuntime_0042d4ce:
    FLD dword ptr [EBP + -0x28]
physicalRuntime_0042d4d1:
    FMUL dword ptr [EDI + EAX*0x1 + 0x30]
physicalRuntime_0042d4d5:
    FADD dword ptr [EDI + EAX*0x1 + 0x54]
physicalRuntime_0042d4d9:
    FXCH ST(1)
physicalRuntime_0042d4db:
    FMUL dword ptr [EDI + EAX*0x1 + 0x3c]
physicalRuntime_0042d4df:
    FADDP ST(1), ST(0)
physicalRuntime_0042d4e1:
    FLD dword ptr [EBP + -0x18]
physicalRuntime_0042d4e4:
    FMUL dword ptr [EDI + EAX*0x1 + 0x48]
physicalRuntime_0042d4e8:
    FADDP ST(1), ST(0)
physicalRuntime_0042d4ea:
    FLD ST(1)
physicalRuntime_0042d4ec:
    FXCH ST(1)
physicalRuntime_0042d4ee:
    FSTP dword ptr [EBP - 0xe0]
physicalRuntime_0042d4f4:
    FLD dword ptr [EBP + -0x2c]
physicalRuntime_0042d4f7:
    FMUL dword ptr [EDI + EAX*0x1 + 0x34]
physicalRuntime_0042d4fb:
    FADD dword ptr [EDI + EAX*0x1 + 0x58]
physicalRuntime_0042d4ff:
    FXCH ST(1)
physicalRuntime_0042d501:
    FMUL dword ptr [EDI + EAX*0x1 + 0x40]
physicalRuntime_0042d505:
    FADDP ST(1), ST(0)
physicalRuntime_0042d507:
    FLD dword ptr [EBP + -0x1c]
physicalRuntime_0042d50a:
    FMUL dword ptr [EDI + EAX*0x1 + 0x4c]
physicalRuntime_0042d50e:
    FADDP ST(1), ST(0)
physicalRuntime_0042d510:
    FSTP dword ptr [EBP - 0xdc]
physicalRuntime_0042d516:
    FLD dword ptr [EBP + -0x30]
physicalRuntime_0042d519:
    FMUL dword ptr [EDI + EAX*0x1 + 0x38]
physicalRuntime_0042d51d:
    FADD dword ptr [EDI + EAX*0x1 + 0x5c]
physicalRuntime_0042d521:
    FLD dword ptr [EDI + EAX*0x1 + 0x44]
physicalRuntime_0042d525:
    FMULP ST(2), ST(0)
physicalRuntime_0042d527:
    FADDP ST(1), ST(0)
physicalRuntime_0042d529:
    FLD dword ptr [EBP + -0x20]
physicalRuntime_0042d52c:
    FMUL dword ptr [EDI + EAX*0x1 + 0x50]
physicalRuntime_0042d530:
    FADDP ST(1), ST(0)
physicalRuntime_0042d532:
    FSTP dword ptr [EBP - 0xd8]
physicalRuntime_0042d538:
    MOV ESI,dword ptr [EBP - 0xe0]
physicalRuntime_0042d53e:
    MOV dword ptr [EBP - 0xa8],ESI
physicalRuntime_0042d544:
    MOV dword ptr [EBP - 0xa4],ECX
physicalRuntime_0042d54a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308f8]
    MOV dword ptr [EDX],ESI
    POP EDX
physicalRuntime_0042d550:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308fc]
    MOV dword ptr [EDX],0x0
    POP EDX
physicalRuntime_0042d55a:
    MOV ESI,dword ptr [EBP - 0x118]
physicalRuntime_0042d560:
    MOV ECX,dword ptr [EDX + ESI*0x1 + 0xc]
physicalRuntime_0042d564:
    FLD dword ptr [EDX + ESI*0x1 + 0xc]
physicalRuntime_0042d568:
    FSTP dword ptr [EBP + -0x14]
physicalRuntime_0042d56b:
    FLD dword ptr [EDX + ESI*0x1 + 0xc]
physicalRuntime_0042d56f:
    FSTP dword ptr [EBP + -0x18]
physicalRuntime_0042d572:
    FLD dword ptr [EDX + ESI*0x1 + 0xc]
physicalRuntime_0042d576:
    FSTP dword ptr [EBP + -0x1c]
physicalRuntime_0042d579:
    FLD dword ptr [EDX + ESI*0x1 + 0xc]
physicalRuntime_0042d57d:
    FLD dword ptr [EDX + ESI*0x1 + 0xc]
physicalRuntime_0042d581:
    FLD dword ptr [EDX + ESI*0x1 + 0xc]
physicalRuntime_0042d585:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930900]
    MOV dword ptr [EDX],ECX
    POP EDX
physicalRuntime_0042d58b:
    MOV ECX,dword ptr [EDX + ESI*0x1 + 0x10]
physicalRuntime_0042d58f:
    FLD dword ptr [EDX + ESI*0x1 + 0x10]
physicalRuntime_0042d593:
    FSTP dword ptr [EBP + -0x20]
physicalRuntime_0042d596:
    FLD dword ptr [EDX + ESI*0x1 + 0x10]
physicalRuntime_0042d59a:
    FLD dword ptr [EDX + ESI*0x1 + 0x10]
physicalRuntime_0042d59e:
    FLD dword ptr [EDX + ESI*0x1 + 0x10]
physicalRuntime_0042d5a2:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930904]
    MOV dword ptr [EDX],ECX
    POP EDX
physicalRuntime_0042d5a8:
    MOV ECX,dword ptr [EDX + ESI*0x1 + 0x14]
physicalRuntime_0042d5ac:
    FLD dword ptr [EDX + ESI*0x1 + 0x14]
physicalRuntime_0042d5b0:
    FSTP dword ptr [EBP + -0x24]
physicalRuntime_0042d5b3:
    FLD dword ptr [EDX + ESI*0x1 + 0x14]
physicalRuntime_0042d5b7:
    FSTP dword ptr [EBP + -0x28]
physicalRuntime_0042d5ba:
    FLD dword ptr [EDX + ESI*0x1 + 0x14]
physicalRuntime_0042d5be:
    FSTP dword ptr [EBP + -0x2c]
physicalRuntime_0042d5c1:
    FLD dword ptr [EDX + ESI*0x1 + 0x14]
physicalRuntime_0042d5c5:
    FSTP dword ptr [EBP + -0x30]
physicalRuntime_0042d5c8:
    FLD dword ptr [EDX + ESI*0x1 + 0x14]
physicalRuntime_0042d5cc:
    FLD dword ptr [EDX + ESI*0x1 + 0x14]
physicalRuntime_0042d5d0:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930908]
    MOV dword ptr [EDX],ECX
    POP EDX
physicalRuntime_0042d5d6:
    FXCH ST(5)
physicalRuntime_0042d5d8:
    FMUL dword ptr [EBP - 0x98]
physicalRuntime_0042d5de:
    FADD dword ptr [EBP + -0x74]
physicalRuntime_0042d5e1:
    FXCH ST(2)
physicalRuntime_0042d5e3:
    FMUL dword ptr [EBP - 0x8c]
physicalRuntime_0042d5e9:
    FADDP ST(2), ST(0)
physicalRuntime_0042d5eb:
    FXCH ST(4)
physicalRuntime_0042d5ed:
    FMUL dword ptr [EBP + -0x80]
physicalRuntime_0042d5f0:
    FADDP ST(1), ST(0)
physicalRuntime_0042d5f2:
    FSTP dword ptr [EBP - 0xec]
physicalRuntime_0042d5f8:
    FXCH ST(3)
physicalRuntime_0042d5fa:
    FMUL dword ptr [EBP - 0x94]
physicalRuntime_0042d600:
    FADD dword ptr [EBP + -0x70]
physicalRuntime_0042d603:
    FXCH ST(3)
physicalRuntime_0042d605:
    FMUL dword ptr [EBP - 0x88]
physicalRuntime_0042d60b:
    FADDP ST(3), ST(0)
physicalRuntime_0042d60d:
    FXCH ST(1)
physicalRuntime_0042d60f:
    FMUL dword ptr [EBP + -0x7c]
physicalRuntime_0042d612:
    FADDP ST(2), ST(0)
physicalRuntime_0042d614:
    FXCH ST(1)
physicalRuntime_0042d616:
    FSTP dword ptr [EBP - 0xe8]
physicalRuntime_0042d61c:
    FXCH ST(1)
physicalRuntime_0042d61e:
    FMUL dword ptr [EBP - 0x90]
physicalRuntime_0042d624:
    FADD dword ptr [EBP + -0x6c]
physicalRuntime_0042d627:
    FXCH ST(1)
physicalRuntime_0042d629:
    FMUL dword ptr [EBP - 0x84]
physicalRuntime_0042d62f:
    FADDP ST(1), ST(0)
physicalRuntime_0042d631:
    FLD dword ptr [EBP + -0x30]
physicalRuntime_0042d634:
    FMUL dword ptr [EBP + -0x78]
physicalRuntime_0042d637:
    FADDP ST(1), ST(0)
physicalRuntime_0042d639:
    FSTP dword ptr [EBP - 0xe4]
physicalRuntime_0042d63f:
    MOV ECX,dword ptr [EBP - 0xec]
physicalRuntime_0042d645:
    MOV ESI,dword ptr [EBP - 0xe8]
physicalRuntime_0042d64b:
    FLD dword ptr [EBP + -0x20]
physicalRuntime_0042d64e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a634]
    FADD dword ptr [EDX]
    POP EDX
physicalRuntime_0042d654:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930904]
    FST dword ptr [EDX]
    POP EDX
physicalRuntime_0042d65a:
    FLD ST(0)
physicalRuntime_0042d65c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093090c]
    MOV dword ptr [EDX],EBX
    POP EDX
physicalRuntime_0042d662:
    MOV dword ptr [EBP - 0xb0],ECX
physicalRuntime_0042d668:
    MOV dword ptr [EBP - 0xac],ESI
physicalRuntime_0042d66e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930910]
    MOV dword ptr [EDX],ECX
    POP EDX
physicalRuntime_0042d674:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930914]
    MOV dword ptr [EDX],ESI
    POP EDX
physicalRuntime_0042d67a:
    XOR ECX,ECX
physicalRuntime_0042d67c:
    FLD dword ptr [EBP + -0x1c]
physicalRuntime_0042d67f:
    FMUL dword ptr [EDI + EAX*0x1 + 0x30]
physicalRuntime_0042d683:
    FADD dword ptr [EDI + EAX*0x1 + 0x54]
physicalRuntime_0042d687:
    FXCH ST(1)
physicalRuntime_0042d689:
    FMUL dword ptr [EDI + EAX*0x1 + 0x3c]
physicalRuntime_0042d68d:
    FADDP ST(1), ST(0)
physicalRuntime_0042d68f:
    FLD dword ptr [EBP + -0x2c]
physicalRuntime_0042d692:
    FMUL dword ptr [EDI + EAX*0x1 + 0x48]
physicalRuntime_0042d696:
    FADDP ST(1), ST(0)
physicalRuntime_0042d698:
    FLD ST(1)
physicalRuntime_0042d69a:
    FXCH ST(1)
physicalRuntime_0042d69c:
    FSTP dword ptr [EBP - 0xf8]
physicalRuntime_0042d6a2:
    FLD dword ptr [EBP + -0x18]
physicalRuntime_0042d6a5:
    FMUL dword ptr [EDI + EAX*0x1 + 0x34]
physicalRuntime_0042d6a9:
    FADD dword ptr [EDI + EAX*0x1 + 0x58]
physicalRuntime_0042d6ad:
    FXCH ST(1)
physicalRuntime_0042d6af:
    FMUL dword ptr [EDI + EAX*0x1 + 0x40]
physicalRuntime_0042d6b3:
    FADDP ST(1), ST(0)
physicalRuntime_0042d6b5:
    FLD dword ptr [EBP + -0x28]
physicalRuntime_0042d6b8:
    FMUL dword ptr [EDI + EAX*0x1 + 0x4c]
physicalRuntime_0042d6bc:
    FADDP ST(1), ST(0)
physicalRuntime_0042d6be:
    FSTP dword ptr [EBP - 0xf4]
physicalRuntime_0042d6c4:
    FLD dword ptr [EBP + -0x14]
physicalRuntime_0042d6c7:
    FMUL dword ptr [EDI + EAX*0x1 + 0x38]
physicalRuntime_0042d6cb:
    FADD dword ptr [EDI + EAX*0x1 + 0x5c]
physicalRuntime_0042d6cf:
    FLD dword ptr [EDI + EAX*0x1 + 0x44]
physicalRuntime_0042d6d3:
    FMULP ST(2), ST(0)
physicalRuntime_0042d6d5:
    FADDP ST(1), ST(0)
physicalRuntime_0042d6d7:
    FLD dword ptr [EBP + -0x24]
physicalRuntime_0042d6da:
    FMUL dword ptr [EDI + EAX*0x1 + 0x50]
physicalRuntime_0042d6de:
    FADDP ST(1), ST(0)
physicalRuntime_0042d6e0:
    FSTP dword ptr [EBP - 0xf0]
physicalRuntime_0042d6e6:
    MOV ESI,dword ptr [EBP - 0xf8]
physicalRuntime_0042d6ec:
    MOV dword ptr [EBP - 0xb8],ESI
physicalRuntime_0042d6f2:
    MOV dword ptr [EBP - 0xb4],ECX
physicalRuntime_0042d6f8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930918]
    MOV dword ptr [EDX],ESI
    POP EDX
physicalRuntime_0042d6fe:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093091c]
    MOV dword ptr [EDX],0x0
    POP EDX
physicalRuntime_0042d708:
    MOV ECX,dword ptr [EBP - 0x118]
physicalRuntime_0042d70e:
    MOV ESI,dword ptr [EDX + ECX*0x1 + 0x18]
physicalRuntime_0042d712:
    FLD dword ptr [EDX + ECX*0x1 + 0x18]
physicalRuntime_0042d716:
    FSTP dword ptr [EBP + -0x14]
physicalRuntime_0042d719:
    FLD dword ptr [EDX + ECX*0x1 + 0x18]
physicalRuntime_0042d71d:
    FSTP dword ptr [EBP + -0x18]
physicalRuntime_0042d720:
    FLD dword ptr [EDX + ECX*0x1 + 0x18]
physicalRuntime_0042d724:
    FSTP dword ptr [EBP + -0x1c]
physicalRuntime_0042d727:
    FLD dword ptr [EDX + ECX*0x1 + 0x18]
physicalRuntime_0042d72b:
    FLD dword ptr [EDX + ECX*0x1 + 0x18]
physicalRuntime_0042d72f:
    FLD dword ptr [EDX + ECX*0x1 + 0x18]
physicalRuntime_0042d733:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930920]
    MOV dword ptr [EDX],ESI
    POP EDX
physicalRuntime_0042d739:
    MOV ESI,dword ptr [EDX + ECX*0x1 + 0x1c]
physicalRuntime_0042d73d:
    FLD dword ptr [EDX + ECX*0x1 + 0x1c]
physicalRuntime_0042d741:
    FSTP dword ptr [EBP + -0x20]
physicalRuntime_0042d744:
    FLD dword ptr [EDX + ECX*0x1 + 0x1c]
physicalRuntime_0042d748:
    FLD dword ptr [EDX + ECX*0x1 + 0x1c]
physicalRuntime_0042d74c:
    FLD dword ptr [EDX + ECX*0x1 + 0x1c]
physicalRuntime_0042d750:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930924]
    MOV dword ptr [EDX],ESI
    POP EDX
physicalRuntime_0042d756:
    MOV ESI,dword ptr [EDX + ECX*0x1 + 0x20]
physicalRuntime_0042d75a:
    FLD dword ptr [EDX + ECX*0x1 + 0x20]
physicalRuntime_0042d75e:
    FSTP dword ptr [EBP + -0x24]
physicalRuntime_0042d761:
    FLD dword ptr [EDX + ECX*0x1 + 0x20]
physicalRuntime_0042d765:
    FSTP dword ptr [EBP + -0x28]
physicalRuntime_0042d768:
    FLD dword ptr [EDX + ECX*0x1 + 0x20]
physicalRuntime_0042d76c:
    FSTP dword ptr [EBP + -0x2c]
physicalRuntime_0042d76f:
    FLD dword ptr [EDX + ECX*0x1 + 0x20]
physicalRuntime_0042d773:
    FSTP dword ptr [EBP + -0x30]
physicalRuntime_0042d776:
    FLD dword ptr [EDX + ECX*0x1 + 0x20]
physicalRuntime_0042d77a:
    FLD dword ptr [EDX + ECX*0x1 + 0x20]
physicalRuntime_0042d77e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930928]
    MOV dword ptr [EDX],ESI
    POP EDX
physicalRuntime_0042d784:
    MOV ESI,dword ptr [EBP + -0x38]
physicalRuntime_0042d787:
    FXCH ST(5)
physicalRuntime_0042d789:
    FMUL dword ptr [EBP - 0x98]
physicalRuntime_0042d78f:
    FADD dword ptr [EBP + -0x74]
physicalRuntime_0042d792:
    FXCH ST(2)
physicalRuntime_0042d794:
    FMUL dword ptr [EBP - 0x8c]
physicalRuntime_0042d79a:
    FADDP ST(2), ST(0)
physicalRuntime_0042d79c:
    FXCH ST(4)
physicalRuntime_0042d79e:
    FMUL dword ptr [EBP + -0x80]
physicalRuntime_0042d7a1:
    FADDP ST(1), ST(0)
physicalRuntime_0042d7a3:
    FSTP dword ptr [EBP - 0x104]
physicalRuntime_0042d7a9:
    FXCH ST(3)
physicalRuntime_0042d7ab:
    FMUL dword ptr [EBP - 0x94]
physicalRuntime_0042d7b1:
    FADD dword ptr [EBP + -0x70]
physicalRuntime_0042d7b4:
    FXCH ST(3)
physicalRuntime_0042d7b6:
    FMUL dword ptr [EBP - 0x88]
physicalRuntime_0042d7bc:
    FADDP ST(3), ST(0)
physicalRuntime_0042d7be:
    FXCH ST(1)
physicalRuntime_0042d7c0:
    FMUL dword ptr [EBP + -0x7c]
physicalRuntime_0042d7c3:
    FADDP ST(2), ST(0)
physicalRuntime_0042d7c5:
    FXCH ST(1)
physicalRuntime_0042d7c7:
    FSTP dword ptr [EBP - 0x100]
physicalRuntime_0042d7cd:
    FXCH ST(1)
physicalRuntime_0042d7cf:
    FMUL dword ptr [EBP - 0x90]
physicalRuntime_0042d7d5:
    FADD dword ptr [EBP + -0x6c]
physicalRuntime_0042d7d8:
    FXCH ST(1)
physicalRuntime_0042d7da:
    FMUL dword ptr [EBP - 0x84]
physicalRuntime_0042d7e0:
    FADDP ST(1), ST(0)
physicalRuntime_0042d7e2:
    FLD dword ptr [EBP + -0x30]
physicalRuntime_0042d7e5:
    FMUL dword ptr [EBP + -0x78]
physicalRuntime_0042d7e8:
    FADDP ST(1), ST(0)
physicalRuntime_0042d7ea:
    FSTP dword ptr [EBP - 0xfc]
physicalRuntime_0042d7f0:
    MOV EDX,dword ptr [EBP - 0x104]
physicalRuntime_0042d7f6:
    MOV ECX,dword ptr [EBP - 0x100]
physicalRuntime_0042d7fc:
    FLD dword ptr [EBP + -0x20]
physicalRuntime_0042d7ff:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a634]
    FADD dword ptr [EDX]
    POP EDX
physicalRuntime_0042d805:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930924]
    FST dword ptr [EDX]
    POP EDX
physicalRuntime_0042d80b:
    FLD ST(0)
physicalRuntime_0042d80d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093092c]
    MOV dword ptr [EDX],EBX
    POP EDX
physicalRuntime_0042d813:
    MOV dword ptr [EBP - 0xc0],EDX
physicalRuntime_0042d819:
    MOV dword ptr [EBP - 0xbc],ECX
physicalRuntime_0042d81f:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00930930]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0042d825:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930934]
    MOV dword ptr [EDX],ECX
    POP EDX
physicalRuntime_0042d82b:
    FLD dword ptr [EBP + -0x1c]
physicalRuntime_0042d82e:
    FMUL dword ptr [EDI + EAX*0x1 + 0x30]
physicalRuntime_0042d832:
    FADD dword ptr [EDI + EAX*0x1 + 0x54]
physicalRuntime_0042d836:
    FXCH ST(1)
physicalRuntime_0042d838:
    FMUL dword ptr [EDI + EAX*0x1 + 0x3c]
physicalRuntime_0042d83c:
    FADDP ST(1), ST(0)
physicalRuntime_0042d83e:
    FLD dword ptr [EBP + -0x2c]
physicalRuntime_0042d841:
    FMUL dword ptr [EDI + EAX*0x1 + 0x48]
physicalRuntime_0042d845:
    FADDP ST(1), ST(0)
physicalRuntime_0042d847:
    FLD ST(1)
physicalRuntime_0042d849:
    FXCH ST(1)
physicalRuntime_0042d84b:
    FSTP dword ptr [EBP - 0x110]
physicalRuntime_0042d851:
    FLD dword ptr [EBP + -0x18]
physicalRuntime_0042d854:
    FMUL dword ptr [EDI + EAX*0x1 + 0x34]
physicalRuntime_0042d858:
    FADD dword ptr [EDI + EAX*0x1 + 0x58]
physicalRuntime_0042d85c:
    FXCH ST(1)
physicalRuntime_0042d85e:
    FMUL dword ptr [EDI + EAX*0x1 + 0x40]
physicalRuntime_0042d862:
    FADDP ST(1), ST(0)
physicalRuntime_0042d864:
    FLD dword ptr [EBP + -0x28]
physicalRuntime_0042d867:
    FMUL dword ptr [EDI + EAX*0x1 + 0x4c]
physicalRuntime_0042d86b:
    FADDP ST(1), ST(0)
physicalRuntime_0042d86d:
    FSTP dword ptr [EBP - 0x10c]
physicalRuntime_0042d873:
    FLD dword ptr [EBP + -0x14]
physicalRuntime_0042d876:
    FMUL dword ptr [EDI + EAX*0x1 + 0x38]
physicalRuntime_0042d87a:
    FADD dword ptr [EDI + EAX*0x1 + 0x5c]
physicalRuntime_0042d87e:
    FLD dword ptr [EDI + EAX*0x1 + 0x44]
physicalRuntime_0042d882:
    FMULP ST(2), ST(0)
physicalRuntime_0042d884:
    FADDP ST(1), ST(0)
physicalRuntime_0042d886:
    FLD dword ptr [EBP + -0x24]
physicalRuntime_0042d889:
    FMUL dword ptr [EDI + EAX*0x1 + 0x50]
physicalRuntime_0042d88d:
    FADDP ST(1), ST(0)
physicalRuntime_0042d88f:
    XOR EAX,EAX
physicalRuntime_0042d891:
    MOV EDI,dword ptr [EBP + -0x34]
physicalRuntime_0042d894:
    FSTP dword ptr [EBP - 0x108]
physicalRuntime_0042d89a:
    MOV EDX,dword ptr [EBP - 0x110]
physicalRuntime_0042d8a0:
    MOV dword ptr [EBP - 0xc8],EDX
physicalRuntime_0042d8a6:
    MOV dword ptr [EBP - 0xc4],EAX
physicalRuntime_0042d8ac:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00930938]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0042d8b2:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308e0]
    MOV EAX,EDX
    POP EDX
physicalRuntime_0042d8b7:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093093c]
    MOV dword ptr [EDX],0x0
    POP EDX
physicalRuntime_0042d8c1:
    MOV EDX,dword ptr [EBP + -0x68]
physicalRuntime_0042d8c4:
    MOV ECX,dword ptr [EAX]
physicalRuntime_0042d8c6:
    MOV dword ptr [EDX],ECX
physicalRuntime_0042d8c8:
    MOV ECX,dword ptr [EAX + 0x4]
physicalRuntime_0042d8cb:
    MOV dword ptr [EDX + 0x4],ECX
physicalRuntime_0042d8ce:
    MOV ECX,dword ptr [EAX + 0x8]
physicalRuntime_0042d8d1:
    MOV dword ptr [EDX + 0x8],ECX
physicalRuntime_0042d8d4:
    MOV ECX,dword ptr [EAX + 0xc]
physicalRuntime_0042d8d7:
    MOV dword ptr [EDX + 0xc],ECX
physicalRuntime_0042d8da:
    MOV ECX,dword ptr [EAX + 0x10]
physicalRuntime_0042d8dd:
    MOV dword ptr [EDX + 0x10],ECX
physicalRuntime_0042d8e0:
    MOV ECX,dword ptr [EAX + 0x14]
physicalRuntime_0042d8e3:
    MOV dword ptr [EDX + 0x14],ECX
physicalRuntime_0042d8e6:
    MOV ECX,dword ptr [EAX + 0x18]
physicalRuntime_0042d8e9:
    MOV dword ptr [EDX + 0x18],ECX
physicalRuntime_0042d8ec:
    MOV ECX,dword ptr [EAX + 0x1c]
physicalRuntime_0042d8ef:
    MOV dword ptr [EDX + 0x1c],ECX
physicalRuntime_0042d8f2:
    MOV ECX,dword ptr [EAX + 0x20]
physicalRuntime_0042d8f5:
    MOV dword ptr [EDX + 0x20],ECX
physicalRuntime_0042d8f8:
    MOV ECX,dword ptr [EAX + 0x24]
physicalRuntime_0042d8fb:
    MOV dword ptr [EDX + 0x24],ECX
physicalRuntime_0042d8fe:
    MOV ECX,dword ptr [EAX + 0x28]
physicalRuntime_0042d901:
    MOV dword ptr [EDX + 0x28],ECX
physicalRuntime_0042d904:
    MOV ECX,dword ptr [EAX + 0x2c]
physicalRuntime_0042d907:
    MOV dword ptr [EDX + 0x2c],ECX
physicalRuntime_0042d90a:
    MOV ECX,dword ptr [EAX + 0x30]
physicalRuntime_0042d90d:
    MOV dword ptr [EDX + 0x30],ECX
physicalRuntime_0042d910:
    MOV ECX,dword ptr [EAX + 0x34]
physicalRuntime_0042d913:
    MOV dword ptr [EDX + 0x34],ECX
physicalRuntime_0042d916:
    MOV ECX,dword ptr [EAX + 0x38]
physicalRuntime_0042d919:
    MOV dword ptr [EDX + 0x38],ECX
physicalRuntime_0042d91c:
    MOV ECX,dword ptr [EAX + 0x3c]
physicalRuntime_0042d91f:
    MOV dword ptr [EDX + 0x3c],ECX
physicalRuntime_0042d922:
    MOV ECX,dword ptr [EAX + 0x40]
physicalRuntime_0042d925:
    MOV dword ptr [EDX + 0x40],ECX
physicalRuntime_0042d928:
    MOV ECX,dword ptr [EAX + 0x44]
physicalRuntime_0042d92b:
    MOV dword ptr [EDX + 0x44],ECX
physicalRuntime_0042d92e:
    MOV ECX,dword ptr [EAX + 0x48]
physicalRuntime_0042d931:
    MOV dword ptr [EDX + 0x48],ECX
physicalRuntime_0042d934:
    MOV ECX,dword ptr [EAX + 0x4c]
physicalRuntime_0042d937:
    MOV dword ptr [EDX + 0x4c],ECX
physicalRuntime_0042d93a:
    MOV ECX,dword ptr [EAX + 0x50]
physicalRuntime_0042d93d:
    MOV dword ptr [EDX + 0x50],ECX
physicalRuntime_0042d940:
    MOV ECX,dword ptr [EAX + 0x54]
physicalRuntime_0042d943:
    MOV dword ptr [EDX + 0x54],ECX
physicalRuntime_0042d946:
    MOV ECX,dword ptr [EAX + 0x58]
physicalRuntime_0042d949:
    MOV EAX,dword ptr [EAX + 0x5c]
physicalRuntime_0042d94c:
    MOV dword ptr [EDX + 0x58],ECX
physicalRuntime_0042d94f:
    MOV dword ptr [EDX + 0x5c],EAX
physicalRuntime_0042d952:
    MOV EAX,dword ptr [EBP + -0x68]
physicalRuntime_0042d955:
    ADD EAX,0x60
physicalRuntime_0042d958:
    TEST EBX,EBX
physicalRuntime_0042d95a:
    MOV dword ptr [EBP + -0x68],EAX
physicalRuntime_0042d95d:
    JZ physicalRuntime_0042db78
physicalRuntime_0042d963:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930958]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0042d968:
    LEA EDX,[EAX + 0x3]
physicalRuntime_0042d96b:
    MOV dword ptr [EBP + -0x4c],EAX
physicalRuntime_0042d96e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930954]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0042d973:
    CMP EDX,EAX
physicalRuntime_0042d975:
    JG physicalRuntime_0042da42
physicalRuntime_0042d97b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308e0]
    MOV EAX,EDX
    POP EDX
physicalRuntime_0042d980:
    TEST EAX,EAX
physicalRuntime_0042d982:
    JZ physicalRuntime_0042da37
physicalRuntime_0042d988:
    MOV EDX,dword ptr [EBP + -0x4c]
physicalRuntime_0042d98b:
    ADD EDX,EDX
physicalRuntime_0042d98d:
    ADD EDX,EDX
physicalRuntime_0042d98f:
    ADD EDX,EDX
physicalRuntime_0042d991:
    ADD EDX,EDX
physicalRuntime_0042d993:
    ADD EDX,EDX
physicalRuntime_0042d995:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal0093095c]
    ADD EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0042d99b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308e0]
    MOV EAX,EDX
    POP EDX
physicalRuntime_0042d9a0:
    MOV ECX,dword ptr [EAX]
physicalRuntime_0042d9a2:
    MOV dword ptr [EDX],ECX
physicalRuntime_0042d9a4:
    MOV ECX,dword ptr [EAX + 0x4]
physicalRuntime_0042d9a7:
    MOV dword ptr [EDX + 0x4],ECX
physicalRuntime_0042d9aa:
    MOV ECX,dword ptr [EAX + 0x8]
physicalRuntime_0042d9ad:
    MOV dword ptr [EDX + 0x8],ECX
physicalRuntime_0042d9b0:
    MOV ECX,dword ptr [EAX + 0xc]
physicalRuntime_0042d9b3:
    MOV dword ptr [EDX + 0xc],ECX
physicalRuntime_0042d9b6:
    MOV ECX,dword ptr [EAX + 0x10]
physicalRuntime_0042d9b9:
    MOV dword ptr [EDX + 0x10],ECX
physicalRuntime_0042d9bc:
    MOV ECX,dword ptr [EAX + 0x14]
physicalRuntime_0042d9bf:
    MOV dword ptr [EDX + 0x14],ECX
physicalRuntime_0042d9c2:
    MOV ECX,dword ptr [EAX + 0x18]
physicalRuntime_0042d9c5:
    MOV dword ptr [EDX + 0x18],ECX
physicalRuntime_0042d9c8:
    MOV ECX,dword ptr [EAX + 0x1c]
physicalRuntime_0042d9cb:
    MOV dword ptr [EDX + 0x1c],ECX
physicalRuntime_0042d9ce:
    MOV ECX,dword ptr [EAX + 0x20]
physicalRuntime_0042d9d1:
    MOV dword ptr [EDX + 0x20],ECX
physicalRuntime_0042d9d4:
    MOV ECX,dword ptr [EAX + 0x24]
physicalRuntime_0042d9d7:
    MOV dword ptr [EDX + 0x24],ECX
physicalRuntime_0042d9da:
    MOV ECX,dword ptr [EAX + 0x28]
physicalRuntime_0042d9dd:
    MOV dword ptr [EDX + 0x28],ECX
physicalRuntime_0042d9e0:
    MOV ECX,dword ptr [EAX + 0x2c]
physicalRuntime_0042d9e3:
    MOV dword ptr [EDX + 0x2c],ECX
physicalRuntime_0042d9e6:
    MOV ECX,dword ptr [EAX + 0x30]
physicalRuntime_0042d9e9:
    MOV dword ptr [EDX + 0x30],ECX
physicalRuntime_0042d9ec:
    MOV ECX,dword ptr [EAX + 0x34]
physicalRuntime_0042d9ef:
    MOV dword ptr [EDX + 0x34],ECX
physicalRuntime_0042d9f2:
    MOV ECX,dword ptr [EAX + 0x38]
physicalRuntime_0042d9f5:
    MOV dword ptr [EDX + 0x38],ECX
physicalRuntime_0042d9f8:
    MOV ECX,dword ptr [EAX + 0x3c]
physicalRuntime_0042d9fb:
    MOV dword ptr [EDX + 0x3c],ECX
physicalRuntime_0042d9fe:
    MOV ECX,dword ptr [EAX + 0x40]
physicalRuntime_0042da01:
    MOV dword ptr [EDX + 0x40],ECX
physicalRuntime_0042da04:
    MOV ECX,dword ptr [EAX + 0x44]
physicalRuntime_0042da07:
    MOV dword ptr [EDX + 0x44],ECX
physicalRuntime_0042da0a:
    MOV ECX,dword ptr [EAX + 0x48]
physicalRuntime_0042da0d:
    MOV dword ptr [EDX + 0x48],ECX
physicalRuntime_0042da10:
    MOV ECX,dword ptr [EAX + 0x4c]
physicalRuntime_0042da13:
    MOV dword ptr [EDX + 0x4c],ECX
physicalRuntime_0042da16:
    MOV ECX,dword ptr [EAX + 0x50]
physicalRuntime_0042da19:
    MOV dword ptr [EDX + 0x50],ECX
physicalRuntime_0042da1c:
    MOV ECX,dword ptr [EAX + 0x54]
physicalRuntime_0042da1f:
    MOV dword ptr [EDX + 0x54],ECX
physicalRuntime_0042da22:
    MOV ECX,dword ptr [EAX + 0x58]
physicalRuntime_0042da25:
    MOV EAX,dword ptr [EAX + 0x5c]
physicalRuntime_0042da28:
    MOV dword ptr [EDX + 0x58],ECX
physicalRuntime_0042da2b:
    MOV dword ptr [EDX + 0x5c],EAX
physicalRuntime_0042da2e:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00930958]
    MOV EDX,dword ptr [EAX]
    POP EAX
physicalRuntime_0042da34:
    ADD EDX,0x3
physicalRuntime_0042da37:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00930958]
    MOV dword ptr [EAX],EDX
    POP EAX
physicalRuntime_0042da3d:
    JMP physicalRuntime_0042db78
physicalRuntime_0042da42:
    JLE physicalRuntime_0042da6e
physicalRuntime_0042da44:
    MOV ECX,dword ptr [EBP + -0x4c]
physicalRuntime_0042da47:
    ADD ECX,0x12e
physicalRuntime_0042da4d:
    MOV EAX,0x1b4e81b5
physicalRuntime_0042da52:
    IMUL ECX
physicalRuntime_0042da54:
    SAR EDX,0x5
physicalRuntime_0042da57:
    SAR ECX,0x1f
physicalRuntime_0042da5a:
    SUB EDX,ECX
physicalRuntime_0042da5c:
    LEA EAX,[EDX + EDX*0x4]
physicalRuntime_0042da5f:
    ADD EAX,EAX
physicalRuntime_0042da61:
    ADD EAX,EAX
physicalRuntime_0042da63:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_0042da66:
    ADD EDX,EDX
physicalRuntime_0042da68:
    ADD EDX,EDX
physicalRuntime_0042da6a:
    ADD EDX,EDX
physicalRuntime_0042da6c:
    SUB EDX,EAX
physicalRuntime_0042da6e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930960]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042da74:
    ADD EDX,EDX
physicalRuntime_0042da76:
    ADD EDX,EDX
physicalRuntime_0042da78:
    MOV dword ptr [EBP + -0x48],ECX
physicalRuntime_0042da7b:
    ADD EDX,EDX
physicalRuntime_0042da7d:
    ADD EDX,EDX
physicalRuntime_0042da7f:
    ADD EDX,EDX
physicalRuntime_0042da81:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042da83:
    PUSH EDX
physicalRuntime_0042da84:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal0093095c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0042da8a:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_0042da8d:
    MOV dword ptr [EBP + -0x4c],EAX
physicalRuntime_0042da90:
    MOV ECX,dword ptr [EBP + -0x48]
physicalRuntime_0042da93:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042da95:
    MOV EDX,dword ptr [EBP + -0x4c]
physicalRuntime_0042da98:
    PUSH EDX
physicalRuntime_0042da99:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_0042da9c:
    MOV EDX,dword ptr [EBP + -0x4c]
physicalRuntime_0042da9f:
    TEST EDX,EDX
physicalRuntime_0042daa1:
    JZ physicalRuntime_0042df16
physicalRuntime_0042daa7:
    SHR EAX,0x5
physicalRuntime_0042daaa:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009308e0]
    MOV EDX,EAX
    POP EAX
physicalRuntime_0042daaf:
    TEST EDX,EDX
physicalRuntime_0042dab1:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930954]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042dab6:
    MOV EAX,dword ptr [EBP + -0x4c]
physicalRuntime_0042dab9:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093095c]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042dabe:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930958]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0042dac3:
    JZ physicalRuntime_0042db70
physicalRuntime_0042dac9:
    ADD EAX,EAX
physicalRuntime_0042dacb:
    ADD EAX,EAX
physicalRuntime_0042dacd:
    ADD EAX,EAX
physicalRuntime_0042dacf:
    ADD EAX,EAX
physicalRuntime_0042dad1:
    ADD EAX,EAX
physicalRuntime_0042dad3:
    MOV EDX,dword ptr [EBP + -0x4c]
physicalRuntime_0042dad6:
    ADD EDX,EAX
physicalRuntime_0042dad8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009308e0]
    MOV EAX,EDX
    POP EDX
physicalRuntime_0042dadd:
    MOV ECX,dword ptr [EAX]
physicalRuntime_0042dadf:
    MOV dword ptr [EDX],ECX
physicalRuntime_0042dae1:
    MOV ECX,dword ptr [EAX + 0x4]
physicalRuntime_0042dae4:
    MOV dword ptr [EDX + 0x4],ECX
physicalRuntime_0042dae7:
    MOV ECX,dword ptr [EAX + 0x8]
physicalRuntime_0042daea:
    MOV dword ptr [EDX + 0x8],ECX
physicalRuntime_0042daed:
    MOV ECX,dword ptr [EAX + 0xc]
physicalRuntime_0042daf0:
    MOV dword ptr [EDX + 0xc],ECX
physicalRuntime_0042daf3:
    MOV ECX,dword ptr [EAX + 0x10]
physicalRuntime_0042daf6:
    MOV dword ptr [EDX + 0x10],ECX
physicalRuntime_0042daf9:
    MOV ECX,dword ptr [EAX + 0x14]
physicalRuntime_0042dafc:
    MOV dword ptr [EDX + 0x14],ECX
physicalRuntime_0042daff:
    MOV ECX,dword ptr [EAX + 0x18]
physicalRuntime_0042db02:
    MOV dword ptr [EDX + 0x18],ECX
physicalRuntime_0042db05:
    MOV ECX,dword ptr [EAX + 0x1c]
physicalRuntime_0042db08:
    MOV dword ptr [EDX + 0x1c],ECX
physicalRuntime_0042db0b:
    MOV ECX,dword ptr [EAX + 0x20]
physicalRuntime_0042db0e:
    MOV dword ptr [EDX + 0x20],ECX
physicalRuntime_0042db11:
    MOV ECX,dword ptr [EAX + 0x24]
physicalRuntime_0042db14:
    MOV dword ptr [EDX + 0x24],ECX
physicalRuntime_0042db17:
    MOV ECX,dword ptr [EAX + 0x28]
physicalRuntime_0042db1a:
    MOV dword ptr [EDX + 0x28],ECX
physicalRuntime_0042db1d:
    MOV ECX,dword ptr [EAX + 0x2c]
physicalRuntime_0042db20:
    MOV dword ptr [EDX + 0x2c],ECX
physicalRuntime_0042db23:
    MOV ECX,dword ptr [EAX + 0x30]
physicalRuntime_0042db26:
    MOV dword ptr [EDX + 0x30],ECX
physicalRuntime_0042db29:
    MOV ECX,dword ptr [EAX + 0x34]
physicalRuntime_0042db2c:
    MOV dword ptr [EDX + 0x34],ECX
physicalRuntime_0042db2f:
    MOV ECX,dword ptr [EAX + 0x38]
physicalRuntime_0042db32:
    MOV dword ptr [EDX + 0x38],ECX
physicalRuntime_0042db35:
    MOV ECX,dword ptr [EAX + 0x3c]
physicalRuntime_0042db38:
    MOV dword ptr [EDX + 0x3c],ECX
physicalRuntime_0042db3b:
    MOV ECX,dword ptr [EAX + 0x40]
physicalRuntime_0042db3e:
    MOV dword ptr [EDX + 0x40],ECX
physicalRuntime_0042db41:
    MOV ECX,dword ptr [EAX + 0x44]
physicalRuntime_0042db44:
    MOV dword ptr [EDX + 0x44],ECX
physicalRuntime_0042db47:
    MOV ECX,dword ptr [EAX + 0x48]
physicalRuntime_0042db4a:
    MOV dword ptr [EDX + 0x48],ECX
physicalRuntime_0042db4d:
    MOV ECX,dword ptr [EAX + 0x4c]
physicalRuntime_0042db50:
    MOV dword ptr [EDX + 0x4c],ECX
physicalRuntime_0042db53:
    MOV ECX,dword ptr [EAX + 0x50]
physicalRuntime_0042db56:
    MOV dword ptr [EDX + 0x50],ECX
physicalRuntime_0042db59:
    MOV ECX,dword ptr [EAX + 0x54]
physicalRuntime_0042db5c:
    MOV dword ptr [EDX + 0x54],ECX
physicalRuntime_0042db5f:
    MOV ECX,dword ptr [EAX + 0x58]
physicalRuntime_0042db62:
    MOV EAX,dword ptr [EAX + 0x5c]
physicalRuntime_0042db65:
    MOV dword ptr [EDX + 0x58],ECX
physicalRuntime_0042db68:
    MOV dword ptr [EDX + 0x5c],EAX
physicalRuntime_0042db6b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930958]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0042db70:
    ADD EAX,0x3
physicalRuntime_0042db73:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930958]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_0042db78:
    DEC ESI
physicalRuntime_0042db79:
    JNZ physicalRuntime_0042dbc7
physicalRuntime_0042db7b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930950]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042db81:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042db83:
    CALL dword ptr [EAX + 0x18]
physicalRuntime_0042db86:
    TEST EAX,EAX
physicalRuntime_0042db88:
    JZ physicalRuntime_0042dee9
physicalRuntime_0042db8e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042db94:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042db96:
    PUSH 0x400
physicalRuntime_0042db9b:
    PUSH 0x0
physicalRuntime_0042db9d:
    PUSH 0x4
physicalRuntime_0042db9f:
    CALL dword ptr [EAX + 0x150]
physicalRuntime_0042dba5:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930950]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042dbab:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042dbad:
    XOR ESI,ESI
physicalRuntime_0042dbaf:
    LEA EDX,[EBP + -0x68]
physicalRuntime_0042dbb2:
    PUSH 0x14
physicalRuntime_0042dbb4:
    PUSH EDX
physicalRuntime_0042dbb5:
    PUSH ESI
physicalRuntime_0042dbb6:
    PUSH ESI
physicalRuntime_0042dbb7:
    CALL dword ptr [EAX + 0x14]
physicalRuntime_0042dbba:
    TEST EAX,EAX
physicalRuntime_0042dbbc:
    JZ physicalRuntime_0042debc
physicalRuntime_0042dbc2:
    MOV ESI,0x400
physicalRuntime_0042dbc7:
    INC EDI
physicalRuntime_0042dbc8:
    CMP EDI,dword ptr [EBP - 0x11c]
physicalRuntime_0042dbce:
    JL physicalRuntime_0042d38e
physicalRuntime_0042dbd4:
    MOV dword ptr [EBP - 0x11c],0x0
physicalRuntime_0042dbde:
    MOV EAX,dword ptr [EBP + -0x50]
physicalRuntime_0042dbe1:
    INC EAX
physicalRuntime_0042dbe2:
    MOV dword ptr [EBP + -0x50],EAX
physicalRuntime_0042dbe5:
    MOV EDX,dword ptr [EBP + -0x54]
physicalRuntime_0042dbe8:
    CMP EAX,dword ptr [EDX + 0x4]
physicalRuntime_0042dbeb:
    JL physicalRuntime_0042d2c5
physicalRuntime_0042dbf1:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930950]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042dbf7:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042dbf9:
    CALL dword ptr [EAX + 0x18]
physicalRuntime_0042dbfc:
    TEST EAX,EAX
physicalRuntime_0042dbfe:
    JZ physicalRuntime_0042de8f
physicalRuntime_0042dc04:
    CMP ESI,0x400
physicalRuntime_0042dc0a:
    JGE physicalRuntime_0042dc27
physicalRuntime_0042dc0c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042dc12:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042dc14:
    NEG ESI
physicalRuntime_0042dc16:
    ADD ESI,0x400
physicalRuntime_0042dc1c:
    PUSH ESI
physicalRuntime_0042dc1d:
    PUSH 0x0
physicalRuntime_0042dc1f:
    PUSH 0x4
physicalRuntime_0042dc21:
    CALL dword ptr [EAX + 0x150]
physicalRuntime_0042dc27:
    CALL Native0042d08c
physicalRuntime_0042dc2c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930950]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042dc32:
    MOV EBX,dword ptr [ECX]
physicalRuntime_0042dc34:
    XOR EDX,EDX
physicalRuntime_0042dc36:
    LEA EAX,[EBP + -0x68]
physicalRuntime_0042dc39:
    PUSH 0x14
physicalRuntime_0042dc3b:
    PUSH EAX
physicalRuntime_0042dc3c:
    PUSH EDX
physicalRuntime_0042dc3d:
    PUSH EDX
physicalRuntime_0042dc3e:
    CALL dword ptr [EBX + 0x14]
physicalRuntime_0042dc41:
    TEST EAX,EAX
physicalRuntime_0042dc43:
    JZ physicalRuntime_0042de62
physicalRuntime_0042dc49:
    MOV ESI,0x400
physicalRuntime_0042dc4e:
    XOR EBX,EBX
physicalRuntime_0042dc50:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930958]
    CMP dword ptr [EDX],0x0
    POP EDX
physicalRuntime_0042dc57:
    JLE physicalRuntime_0042dd66
physicalRuntime_0042dc5d:
    LEA EAX,[EBX + EBX*0x1]
physicalRuntime_0042dc60:
    ADD EAX,EAX
physicalRuntime_0042dc62:
    ADD EAX,EAX
physicalRuntime_0042dc64:
    ADD EAX,EAX
physicalRuntime_0042dc66:
    ADD EAX,EAX
physicalRuntime_0042dc68:
    MOV EDX,dword ptr [EBP + -0x68]
physicalRuntime_0042dc6b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093095c]
    ADD EAX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042dc71:
    MOV ECX,dword ptr [EAX]
physicalRuntime_0042dc73:
    MOV EDI,dword ptr [EAX + 0x4]
physicalRuntime_0042dc76:
    MOV dword ptr [EDX],ECX
physicalRuntime_0042dc78:
    MOV ECX,dword ptr [EAX + 0x8]
physicalRuntime_0042dc7b:
    MOV dword ptr [EDX + 0x4],EDI
physicalRuntime_0042dc7e:
    MOV dword ptr [EDX + 0x8],ECX
physicalRuntime_0042dc81:
    MOV ECX,dword ptr [EAX + 0xc]
physicalRuntime_0042dc84:
    MOV dword ptr [EDX + 0xc],ECX
physicalRuntime_0042dc87:
    MOV ECX,dword ptr [EAX + 0x10]
physicalRuntime_0042dc8a:
    MOV dword ptr [EDX + 0x10],ECX
physicalRuntime_0042dc8d:
    MOV ECX,dword ptr [EAX + 0x14]
physicalRuntime_0042dc90:
    MOV dword ptr [EDX + 0x14],ECX
physicalRuntime_0042dc93:
    MOV ECX,dword ptr [EAX + 0x18]
physicalRuntime_0042dc96:
    MOV dword ptr [EDX + 0x18],ECX
physicalRuntime_0042dc99:
    MOV ECX,dword ptr [EAX + 0x1c]
physicalRuntime_0042dc9c:
    MOV dword ptr [EDX + 0x1c],ECX
physicalRuntime_0042dc9f:
    MOV ECX,dword ptr [EAX + 0x20]
physicalRuntime_0042dca2:
    MOV dword ptr [EDX + 0x20],ECX
physicalRuntime_0042dca5:
    MOV ECX,dword ptr [EAX + 0x24]
physicalRuntime_0042dca8:
    MOV dword ptr [EDX + 0x24],ECX
physicalRuntime_0042dcab:
    MOV ECX,dword ptr [EAX + 0x28]
physicalRuntime_0042dcae:
    MOV dword ptr [EDX + 0x28],ECX
physicalRuntime_0042dcb1:
    MOV ECX,dword ptr [EAX + 0x2c]
physicalRuntime_0042dcb4:
    MOV dword ptr [EDX + 0x2c],ECX
physicalRuntime_0042dcb7:
    MOV ECX,dword ptr [EAX + 0x30]
physicalRuntime_0042dcba:
    MOV dword ptr [EDX + 0x30],ECX
physicalRuntime_0042dcbd:
    MOV ECX,dword ptr [EAX + 0x34]
physicalRuntime_0042dcc0:
    MOV dword ptr [EDX + 0x34],ECX
physicalRuntime_0042dcc3:
    MOV ECX,dword ptr [EAX + 0x38]
physicalRuntime_0042dcc6:
    MOV dword ptr [EDX + 0x38],ECX
physicalRuntime_0042dcc9:
    MOV ECX,dword ptr [EAX + 0x3c]
physicalRuntime_0042dccc:
    MOV dword ptr [EDX + 0x3c],ECX
physicalRuntime_0042dccf:
    MOV ECX,dword ptr [EAX + 0x40]
physicalRuntime_0042dcd2:
    MOV dword ptr [EDX + 0x40],ECX
physicalRuntime_0042dcd5:
    MOV ECX,dword ptr [EAX + 0x44]
physicalRuntime_0042dcd8:
    MOV dword ptr [EDX + 0x44],ECX
physicalRuntime_0042dcdb:
    MOV ECX,dword ptr [EAX + 0x48]
physicalRuntime_0042dcde:
    MOV dword ptr [EDX + 0x48],ECX
physicalRuntime_0042dce1:
    MOV ECX,dword ptr [EAX + 0x4c]
physicalRuntime_0042dce4:
    MOV dword ptr [EDX + 0x4c],ECX
physicalRuntime_0042dce7:
    MOV ECX,dword ptr [EAX + 0x50]
physicalRuntime_0042dcea:
    MOV dword ptr [EDX + 0x50],ECX
physicalRuntime_0042dced:
    MOV ECX,dword ptr [EAX + 0x54]
physicalRuntime_0042dcf0:
    MOV dword ptr [EDX + 0x54],ECX
physicalRuntime_0042dcf3:
    MOV ECX,dword ptr [EAX + 0x58]
physicalRuntime_0042dcf6:
    MOV EAX,dword ptr [EAX + 0x5c]
physicalRuntime_0042dcf9:
    MOV dword ptr [EDX + 0x58],ECX
physicalRuntime_0042dcfc:
    MOV dword ptr [EDX + 0x5c],EAX
physicalRuntime_0042dcff:
    MOV EAX,dword ptr [EBP + -0x68]
physicalRuntime_0042dd02:
    ADD EAX,0x60
physicalRuntime_0042dd05:
    DEC ESI
physicalRuntime_0042dd06:
    MOV dword ptr [EBP + -0x68],EAX
physicalRuntime_0042dd09:
    JNZ physicalRuntime_0042dd57
physicalRuntime_0042dd0b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930950]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042dd11:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042dd13:
    CALL dword ptr [EAX + 0x18]
physicalRuntime_0042dd16:
    TEST EAX,EAX
physicalRuntime_0042dd18:
    JZ physicalRuntime_0042de35
physicalRuntime_0042dd1e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042dd24:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042dd26:
    PUSH 0x400
physicalRuntime_0042dd2b:
    PUSH 0x0
physicalRuntime_0042dd2d:
    PUSH 0x4
physicalRuntime_0042dd2f:
    CALL dword ptr [EAX + 0x150]
physicalRuntime_0042dd35:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930950]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042dd3b:
    MOV ESI,dword ptr [ECX]
physicalRuntime_0042dd3d:
    XOR EDX,EDX
physicalRuntime_0042dd3f:
    LEA EAX,[EBP + -0x68]
physicalRuntime_0042dd42:
    PUSH 0x14
physicalRuntime_0042dd44:
    PUSH EAX
physicalRuntime_0042dd45:
    PUSH EDX
physicalRuntime_0042dd46:
    PUSH EDX
physicalRuntime_0042dd47:
    CALL dword ptr [ESI + 0x14]
physicalRuntime_0042dd4a:
    TEST EAX,EAX
physicalRuntime_0042dd4c:
    JZ physicalRuntime_0042de08
physicalRuntime_0042dd52:
    MOV ESI,0x400
physicalRuntime_0042dd57:
    ADD EBX,0x3
physicalRuntime_0042dd5a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930958]
    CMP EBX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042dd60:
    JL physicalRuntime_0042dc5d
physicalRuntime_0042dd66:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930950]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042dd6c:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042dd6e:
    CALL dword ptr [EAX + 0x18]
physicalRuntime_0042dd71:
    TEST EAX,EAX
physicalRuntime_0042dd73:
    JZ physicalRuntime_0042dddb
physicalRuntime_0042dd75:
    CMP ESI,0x400
physicalRuntime_0042dd7b:
    JGE physicalRuntime_0042dd98
physicalRuntime_0042dd7d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042dd83:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042dd85:
    NEG ESI
physicalRuntime_0042dd87:
    ADD ESI,0x400
physicalRuntime_0042dd8d:
    PUSH ESI
physicalRuntime_0042dd8e:
    PUSH 0x0
physicalRuntime_0042dd90:
    PUSH 0x4
physicalRuntime_0042dd92:
    CALL dword ptr [EAX + 0x150]
physicalRuntime_0042dd98:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00930958]
    MOV dword ptr [EDX],0x0
    POP EDX
physicalRuntime_0042dda2:
    CALL Native0042d1c8
physicalRuntime_0042dda7:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_0042ddae:
    MOV EAX,dword ptr [EBP - 0x118]
physicalRuntime_0042ddb4:
    TEST EAX,EAX
physicalRuntime_0042ddb6:
    JZ physicalRuntime_0042ddc4
physicalRuntime_0042ddb8:
    MOV ECX,dword ptr [EBP - 0x114]
physicalRuntime_0042ddbe:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0042ddc0:
    PUSH EAX
physicalRuntime_0042ddc1:
    CALL dword ptr [EDX + 0x24]
physicalRuntime_0042ddc4:
    MOV EDI,dword ptr [EBP + -0x64]
physicalRuntime_0042ddc7:
    MOV ESI,dword ptr [EBP + -0x60]
physicalRuntime_0042ddca:
    MOV EBX,dword ptr [EBP + -0x5c]
physicalRuntime_0042ddcd:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_0042ddd0:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_0042ddd7:
    MOV ESP,EBP
physicalRuntime_0042ddd9:
    POP EBP
physicalRuntime_0042ddda:
    RET
physicalRuntime_0042dddb:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042dde0:
    MOV EDX,0x141
physicalRuntime_0042dde5:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0042ddea:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042ddf0:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042ddf2:
    CALL dword ptr [EAX + 0x10]
physicalRuntime_0042ddf5:
    PUSH EAX
physicalRuntime_0042ddf6:
    PUSH offset physicalRuntimeText009be0b8
physicalRuntime_0042ddfb:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0042de00:
    ADD ESP,0x8
physicalRuntime_0042de03:
    JMP physicalRuntime_0042dd75
physicalRuntime_0042de08:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042de0d:
    MOV EDX,0x13c
physicalRuntime_0042de12:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0042de17:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042de1d:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042de1f:
    CALL dword ptr [EAX + 0x10]
physicalRuntime_0042de22:
    PUSH EAX
physicalRuntime_0042de23:
    PUSH offset physicalRuntimeText009be0b8
physicalRuntime_0042de28:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0042de2d:
    ADD ESP,0x8
physicalRuntime_0042de30:
    JMP physicalRuntime_0042dd52
physicalRuntime_0042de35:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042de3a:
    MOV EDX,0x139
physicalRuntime_0042de3f:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0042de44:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042de4a:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042de4c:
    CALL dword ptr [EAX + 0x10]
physicalRuntime_0042de4f:
    PUSH EAX
physicalRuntime_0042de50:
    PUSH offset physicalRuntimeText009be0b8
physicalRuntime_0042de55:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0042de5a:
    ADD ESP,0x8
physicalRuntime_0042de5d:
    JMP physicalRuntime_0042dd1e
physicalRuntime_0042de62:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042de67:
    MOV EDX,0x12d
physicalRuntime_0042de6c:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0042de71:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042de77:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042de79:
    CALL dword ptr [EAX + 0x10]
physicalRuntime_0042de7c:
    PUSH EAX
physicalRuntime_0042de7d:
    PUSH offset physicalRuntimeText009be0b8
physicalRuntime_0042de82:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0042de87:
    ADD ESP,0x8
physicalRuntime_0042de8a:
    JMP physicalRuntime_0042dc49
physicalRuntime_0042de8f:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042de94:
    MOV EDX,0x125
physicalRuntime_0042de99:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0042de9e:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042dea4:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042dea6:
    CALL dword ptr [EAX + 0x10]
physicalRuntime_0042dea9:
    PUSH EAX
physicalRuntime_0042deaa:
    PUSH offset physicalRuntimeText009be0b8
physicalRuntime_0042deaf:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0042deb4:
    ADD ESP,0x8
physicalRuntime_0042deb7:
    JMP physicalRuntime_0042dc04
physicalRuntime_0042debc:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042dec1:
    MOV EDX,0x11d
physicalRuntime_0042dec6:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0042decb:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042ded1:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042ded3:
    CALL dword ptr [EAX + 0x10]
physicalRuntime_0042ded6:
    PUSH EAX
physicalRuntime_0042ded7:
    PUSH offset physicalRuntimeText009be0b8
physicalRuntime_0042dedc:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0042dee1:
    ADD ESP,0x8
physicalRuntime_0042dee4:
    JMP physicalRuntime_0042dbc2
physicalRuntime_0042dee9:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042deee:
    MOV EDX,0x11a
physicalRuntime_0042def3:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0042def8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042defe:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042df00:
    CALL dword ptr [EAX + 0x10]
physicalRuntime_0042df03:
    PUSH EAX
physicalRuntime_0042df04:
    PUSH offset physicalRuntimeText009be0b8
physicalRuntime_0042df09:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0042df0e:
    ADD ESP,0x8
physicalRuntime_0042df11:
    JMP physicalRuntime_0042db8e
physicalRuntime_0042df16:
    PUSH 0x12c
physicalRuntime_0042df1b:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093095c]
    MOV ECX,EDX
    POP EDX
physicalRuntime_0042df20:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00930954]
    MOV EDX,EAX
    POP EAX
physicalRuntime_0042df25:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009308e0]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0042df2a:
    PUSH 0x20
physicalRuntime_0042df2c:
    PUSH 0x3
physicalRuntime_0042df2e:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00930958]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0042df34:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00930960]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0042df3a:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00930958]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_0042df3f:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_0042df44:
    JMP physicalRuntime_0042db78
physicalRuntime_0042df49:
    MOV ECX,offset physicalRuntimeText009c02ac
physicalRuntime_0042df4e:
    MOV EDX,0xe3
physicalRuntime_0042df53:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0042df58:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0042df5e:
    MOV EAX,dword ptr [ECX]
physicalRuntime_0042df60:
    CALL dword ptr [EAX + 0x10]
physicalRuntime_0042df63:
    PUSH EAX
physicalRuntime_0042df64:
    PUSH offset physicalRuntimeText009be0b8
physicalRuntime_0042df69:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0042df6e:
    ADD ESP,0x8
physicalRuntime_0042df71:
    JMP physicalRuntime_0042d2ae
