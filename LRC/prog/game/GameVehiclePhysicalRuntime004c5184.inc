//Complete original004c5184; recovery\native\output\garage_physical_runtime_remaining_owners\function_004c5184.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004c5184:
    PUSH ESI
physicalRuntime_004c5185:
    PUSH EBX
physicalRuntime_004c5186:
    SUB ESP,0x70
physicalRuntime_004c5189:
    MOV ESI,ECX
physicalRuntime_004c518b:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_004c518f:
    CMP dword ptr [ESI],0x0
physicalRuntime_004c5192:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_004c5196:
    JZ physicalRuntime_004c545a
physicalRuntime_004c519c:
    CALL physicalRuntimeDependency004dfb9c
physicalRuntime_004c51a1:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_004c51a4:
    FCOMP dword ptr [physicalRuntimeConstant008fb81c]
physicalRuntime_004c51aa:
    FNSTSW AX
physicalRuntime_004c51ac:
    SAHF
physicalRuntime_004c51ad:
    JC physicalRuntime_004c545a
physicalRuntime_004c51b3:
    MOV EAX,dword ptr [ESI]
physicalRuntime_004c51b5:
    MOV ECX,dword ptr [EAX + 0x78c]
physicalRuntime_004c51bb:
    TEST ECX,ECX
physicalRuntime_004c51bd:
    JZ physicalRuntime_004c51c7
physicalRuntime_004c51bf:
    MOVZX EAX,byte ptr [ECX + 0x10]
physicalRuntime_004c51c3:
    TEST EAX,EAX
physicalRuntime_004c51c5:
    JZ physicalRuntime_004c51cf
physicalRuntime_004c51c7:
    ADD ESP,0x70
physicalRuntime_004c51ca:
    POP EBX
physicalRuntime_004c51cb:
    POP ESI
physicalRuntime_004c51cc:
    RET 0x4
physicalRuntime_004c51cf:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004c51d1:
    PUSH 0x24f815d4
physicalRuntime_004c51d6:
    CALL dword ptr [EAX + 0xc]
physicalRuntime_004c51d9:
    MOVZX EAX,AL
physicalRuntime_004c51dc:
    TEST EAX,EAX
physicalRuntime_004c51de:
    JZ physicalRuntime_004c5205
physicalRuntime_004c51e0:
    CALL physicalRuntimeDependency00500504
physicalRuntime_004c51e5:
    MOV ECX,EAX
physicalRuntime_004c51e7:
    CALL physicalRuntimeDependency00500b94
physicalRuntime_004c51ec:
    TEST EAX,EAX
physicalRuntime_004c51ee:
    JZ physicalRuntime_004c5205
physicalRuntime_004c51f0:
    MOV EAX,dword ptr [EAX + 0xa4]
physicalRuntime_004c51f6:
    CMP EAX,0x1
physicalRuntime_004c51f9:
    JZ physicalRuntime_004c5205
physicalRuntime_004c51fb:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_004c51fe:
    FADD dword ptr [ESP + 0x6c]
physicalRuntime_004c5202:
    FSTP dword ptr [ESI + 0x8]
physicalRuntime_004c5205:
    XOR EBX,EBX
physicalRuntime_004c5207:
    MOV ECX,dword ptr [ESI]
physicalRuntime_004c5209:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004c520b:
    LEA EDX,[ESP + 0x38]
physicalRuntime_004c520f:
    PUSH EDX
physicalRuntime_004c5210:
    CALL dword ptr [EAX + 0x4]
physicalRuntime_004c5213:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_004c5217:
    FMUL st(0), ST(0)
physicalRuntime_004c5219:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_004c521d:
    FMUL st(0), ST(0)
physicalRuntime_004c521f:
    FADDP ST(1), ST(0)
physicalRuntime_004c5221:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_004c5225:
    FMUL st(0), ST(0)
physicalRuntime_004c5227:
    FADDP ST(1), ST(0)
physicalRuntime_004c5229:
    FSQRT
physicalRuntime_004c522b:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_004c522f:
    CALL physicalRuntimeDependency004dfb9c
physicalRuntime_004c5234:
    MOV EDX,EAX
physicalRuntime_004c5236:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_004c523a:
    FCOMP dword ptr [EDX]
physicalRuntime_004c523c:
    FNSTSW AX
physicalRuntime_004c523e:
    SAHF
physicalRuntime_004c523f:
    JA physicalRuntime_004c53bf
physicalRuntime_004c5245:
    MOV ECX,dword ptr [ESI]
physicalRuntime_004c5247:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004c5249:
    LEA EDX,[ESP + 0x8]
physicalRuntime_004c524d:
    PUSH EDX
physicalRuntime_004c524e:
    CALL dword ptr [EAX]
physicalRuntime_004c5250:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004c5254:
    FMUL st(0), ST(0)
physicalRuntime_004c5256:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_004c525a:
    FLD ST(0)
physicalRuntime_004c525c:
    FMUL st(0), ST(0)
physicalRuntime_004c525e:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_004c5262:
    FXCH ST(1)
physicalRuntime_004c5264:
    FADDP ST(3), ST(0)
physicalRuntime_004c5266:
    FMUL st(0), ST(0)
physicalRuntime_004c5268:
    FADDP ST(2), ST(0)
physicalRuntime_004c526a:
    FXCH ST(1)
physicalRuntime_004c526c:
    FSQRT
physicalRuntime_004c526e:
    FLD dword ptr [physicalRuntimeConstant008fb81c]
physicalRuntime_004c5274:
    FCOM ST(1)
physicalRuntime_004c5276:
    FNSTSW AX
physicalRuntime_004c5278:
    SAHF
physicalRuntime_004c5279:
    JZ physicalRuntime_004c5462
physicalRuntime_004c527f:
    FSTP ST(0)
physicalRuntime_004c5281:
    FDIVP ST(1), ST(0)
physicalRuntime_004c5283:
    FSTP qword ptr [ESP]
physicalRuntime_004c5286:
    CALL physicalRuntimeDependency007abdb8
physicalRuntime_004c528b:
    FNSTCW word ptr [ESP + 0x44]
physicalRuntime_004c528f:
    MOVZX EAX,word ptr [ESP + 0x44]
physicalRuntime_004c5294:
    OR EAX,0xc00
physicalRuntime_004c5299:
    MOV dword ptr [ESP + 0x4c],EAX
physicalRuntime_004c529d:
    FLDCW word ptr [ESP + 0x4c]
physicalRuntime_004c52a1:
    FISTP dword ptr [ESP + 0x54]
physicalRuntime_004c52a5:
    FLDCW word ptr [ESP + 0x44]
physicalRuntime_004c52a9:
    MOV EAX,dword ptr [ESP + 0x54]
physicalRuntime_004c52ad:
    CDQ
physicalRuntime_004c52ae:
    XOR EAX,EDX
physicalRuntime_004c52b0:
    SUB EAX,EDX
physicalRuntime_004c52b2:
    MOV dword ptr [ESP + 0x5c],EAX
physicalRuntime_004c52b6:
    FILD dword ptr [ESP + 0x5c]
physicalRuntime_004c52ba:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_004c52be:
    CALL physicalRuntimeDependency004dfb9c
physicalRuntime_004c52c3:
    MOV EDX,EAX
physicalRuntime_004c52c5:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_004c52c9:
    FCOMP dword ptr [EDX + 0x8]
physicalRuntime_004c52cc:
    FNSTSW AX
physicalRuntime_004c52ce:
    SAHF
physicalRuntime_004c52cf:
    JNC physicalRuntime_004c52d5
physicalRuntime_004c52d1:
    MOV EDX,dword ptr [ESI]
physicalRuntime_004c52d3:
    JMP physicalRuntime_004c5306
physicalRuntime_004c52d5:
    MOV EDX,dword ptr [ESI]
physicalRuntime_004c52d7:
    MOVZX EAX,byte ptr [EDX + 0x5ac]
physicalRuntime_004c52de:
    TEST EAX,EAX
physicalRuntime_004c52e0:
    JNZ physicalRuntime_004c5306
physicalRuntime_004c52e2:
    CALL physicalRuntimeDependency004dfb9c
physicalRuntime_004c52e7:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_004c52eb:
    FCHS
physicalRuntime_004c52ed:
    MOV EBX,0x1
physicalRuntime_004c52f2:
    FDIV dword ptr [EAX]
physicalRuntime_004c52f4:
    MOV EDX,dword ptr [ESI]
physicalRuntime_004c52f6:
    FADD dword ptr [physicalRuntimeConstant008fb820]
physicalRuntime_004c52fc:
    FLD dword ptr [ESP + 0x6c]
physicalRuntime_004c5300:
    FMULP ST(1), ST(0)
physicalRuntime_004c5302:
    FSTP dword ptr [ESP + 0x6c]
physicalRuntime_004c5306:
    MOV ECX,dword ptr [EDX + 0x78c]
physicalRuntime_004c530c:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004c530e:
    PUSH 0x24f815d4
physicalRuntime_004c5313:
    CALL dword ptr [EAX + 0xc]
physicalRuntime_004c5316:
    MOVZX EAX,AL
physicalRuntime_004c5319:
    TEST EAX,EAX
physicalRuntime_004c531b:
    JZ physicalRuntime_004c53bf
physicalRuntime_004c5321:
    CALL physicalRuntimeDependency004dfb9c
physicalRuntime_004c5326:
    MOV EDX,EAX
physicalRuntime_004c5328:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_004c532b:
    FCOMP dword ptr [EDX + 0x4]
physicalRuntime_004c532e:
    FNSTSW AX
physicalRuntime_004c5330:
    SAHF
physicalRuntime_004c5331:
    JBE physicalRuntime_004c53bf
physicalRuntime_004c5337:
    CALL physicalRuntimeDependency004dfb9c
physicalRuntime_004c533c:
    MOV EDX,EAX
physicalRuntime_004c533e:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004c5342:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004c5346:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004c534a:
    FLD dword ptr [ESI + 0x10]
physicalRuntime_004c534d:
    FSUB st(0), ST(3)
physicalRuntime_004c534f:
    FMUL st(0), ST(0)
physicalRuntime_004c5351:
    FLD dword ptr [ESI + 0x14]
physicalRuntime_004c5354:
    FSUB st(0), ST(3)
physicalRuntime_004c5356:
    FMUL st(0), ST(0)
physicalRuntime_004c5358:
    FLD dword ptr [ESI + 0x18]
physicalRuntime_004c535b:
    FSUB st(0), ST(3)
physicalRuntime_004c535d:
    FXCH ST(1)
physicalRuntime_004c535f:
    FADDP ST(2), ST(0)
physicalRuntime_004c5361:
    FMUL st(0), ST(0)
physicalRuntime_004c5363:
    FADDP ST(1), ST(0)
physicalRuntime_004c5365:
    FCOMP dword ptr [EDX + 0x14]
physicalRuntime_004c5368:
    FNSTSW AX
physicalRuntime_004c536a:
    SAHF
physicalRuntime_004c536b:
    JA physicalRuntime_004c53ad
physicalRuntime_004c536d:
    FSTP ST(1)
physicalRuntime_004c536f:
    FSTP ST(1)
physicalRuntime_004c5371:
    FSTP ST(0)
physicalRuntime_004c5373:
    MOV ECX,dword ptr [ESI]
physicalRuntime_004c5375:
    CALL Native004c546c
physicalRuntime_004c537a:
    MOVZX EAX,AL
physicalRuntime_004c537d:
    TEST EAX,EAX
physicalRuntime_004c537f:
    JNZ physicalRuntime_004c538f
physicalRuntime_004c5381:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004c5385:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004c5389:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004c538d:
    JMP physicalRuntime_004c53ad
physicalRuntime_004c538f:
    MOV dword ptr [ESI + 0x4],0xbf800000
physicalRuntime_004c5396:
    MOV ECX,dword ptr [ESI]
physicalRuntime_004c5398:
    MOV byte ptr [ESI + 0xc],0x0
physicalRuntime_004c539c:
    CALL Native004a4510
physicalRuntime_004c53a1:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_004c53a5:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_004c53a9:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_004c53ad:
    FXCH ST(2)
physicalRuntime_004c53af:
    FSTP dword ptr [ESI + 0x10]
physicalRuntime_004c53b2:
    FSTP dword ptr [ESI + 0x14]
physicalRuntime_004c53b5:
    FSTP dword ptr [ESI + 0x18]
physicalRuntime_004c53b8:
    MOV dword ptr [ESI + 0x8],0x0
physicalRuntime_004c53bf:
    TEST EBX,EBX
physicalRuntime_004c53c1:
    JZ physicalRuntime_004c5453
physicalRuntime_004c53c7:
    FLD dword ptr [physicalRuntimeConstant008fb81c]
physicalRuntime_004c53cd:
    FLD dword ptr [ESI + 0x4]
physicalRuntime_004c53d0:
    FCOM ST(1)
physicalRuntime_004c53d2:
    FNSTSW AX
physicalRuntime_004c53d4:
    SAHF
physicalRuntime_004c53d5:
    FXCH ST(1)
physicalRuntime_004c53d7:
    JNC physicalRuntime_004c53eb
physicalRuntime_004c53d9:
    FSTP ST(1)
physicalRuntime_004c53db:
    FSTP ST(0)
physicalRuntime_004c53dd:
    CALL physicalRuntimeDependency004dfb9c
physicalRuntime_004c53e2:
    FLD dword ptr [EAX + 0x4]
physicalRuntime_004c53e5:
    FLD dword ptr [physicalRuntimeConstant008fb81c]
physicalRuntime_004c53eb:
    FXCH ST(1)
physicalRuntime_004c53ed:
    FSUB dword ptr [ESP + 0x6c]
physicalRuntime_004c53f1:
    FCOM ST(1)
physicalRuntime_004c53f3:
    FXCH ST(1)
physicalRuntime_004c53f5:
    FSTP ST(0)
physicalRuntime_004c53f7:
    FNSTSW AX
physicalRuntime_004c53f9:
    SAHF
physicalRuntime_004c53fa:
    FSTP dword ptr [ESI + 0x4]
physicalRuntime_004c53fd:
    JA physicalRuntime_004c540a
physicalRuntime_004c53ff:
    MOV EAX,0x1
physicalRuntime_004c5404:
    MOV byte ptr [ESI + 0xc],0x1
physicalRuntime_004c5408:
    JMP physicalRuntime_004c540e
physicalRuntime_004c540a:
    MOVZX EAX,byte ptr [ESI + 0xc]
physicalRuntime_004c540e:
    TEST EAX,EAX
physicalRuntime_004c5410:
    JZ physicalRuntime_004c545a
physicalRuntime_004c5412:
    MOV EAX,dword ptr [ESI]
physicalRuntime_004c5414:
    MOV ECX,dword ptr [EAX + 0x78c]
physicalRuntime_004c541a:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004c541c:
    PUSH 0x24f815d4
physicalRuntime_004c5421:
    CALL dword ptr [EDX + 0xc]
physicalRuntime_004c5424:
    MOVZX EAX,AL
physicalRuntime_004c5427:
    TEST EAX,EAX
physicalRuntime_004c5429:
    JZ physicalRuntime_004c5439
physicalRuntime_004c542b:
    MOV ECX,dword ptr [ESI]
physicalRuntime_004c542d:
    CALL Native004c546c
physicalRuntime_004c5432:
    MOVZX EAX,AL
physicalRuntime_004c5435:
    TEST EAX,EAX
physicalRuntime_004c5437:
    JZ physicalRuntime_004c545a
physicalRuntime_004c5439:
    MOV dword ptr [ESI + 0x4],0xbf800000
physicalRuntime_004c5440:
    MOV ECX,dword ptr [ESI]
physicalRuntime_004c5442:
    MOV byte ptr [ESI + 0xc],0x0
physicalRuntime_004c5446:
    CALL Native004a4510
physicalRuntime_004c544b:
    ADD ESP,0x70
physicalRuntime_004c544e:
    POP EBX
physicalRuntime_004c544f:
    POP ESI
physicalRuntime_004c5450:
    RET 0x4
physicalRuntime_004c5453:
    MOV dword ptr [ESI + 0x4],0xbf800000
physicalRuntime_004c545a:
    ADD ESP,0x70
physicalRuntime_004c545d:
    POP EBX
physicalRuntime_004c545e:
    POP ESI
physicalRuntime_004c545f:
    RET 0x4
physicalRuntime_004c5462:
    FSTP ST(2)
physicalRuntime_004c5464:
    FSTP ST(0)
physicalRuntime_004c5466:
    JMP physicalRuntime_004c5283
