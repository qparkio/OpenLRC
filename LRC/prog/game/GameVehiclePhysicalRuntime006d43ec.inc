//Complete original006d43ec; recovery\native\output\garage_physical_runtime_remaining_owners\function_006d43ec.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006d43ec:
    PUSH EDI
physicalRuntime_006d43ed:
    PUSH ESI
physicalRuntime_006d43ee:
    PUSH EBP
physicalRuntime_006d43ef:
    PUSH EBX
physicalRuntime_006d43f0:
    SUB ESP,0x50
physicalRuntime_006d43f3:
    MOV EBP,ECX
physicalRuntime_006d43f5:
    MOV EAX,dword ptr [ESP + 0x64]
physicalRuntime_006d43f9:
    MOV ESI,dword ptr [ESP + 0x68]
physicalRuntime_006d43fd:
    MOV EDX,dword ptr [EBP + 0x20]
physicalRuntime_006d4400:
    CMP EDX,dword ptr [EAX + 0x20]
physicalRuntime_006d4403:
    JNZ physicalRuntime_006d44db
physicalRuntime_006d4409:
    LEA EBX,[EAX + 0x24]
physicalRuntime_006d440c:
    LEA EDI,[EAX + 0x8]
physicalRuntime_006d440f:
    XOR EBP,EBP
physicalRuntime_006d4411:
    CMP dword ptr [EBX + 0x4],0x0
physicalRuntime_006d4415:
    JLE physicalRuntime_006d442f
physicalRuntime_006d4417:
    MOV EAX,dword ptr [EBX + 0x8]
physicalRuntime_006d441a:
    MOV ECX,dword ptr [EAX + EBP*0x8]
physicalRuntime_006d441d:
    MOV ECX,dword ptr [ECX]
physicalRuntime_006d441f:
    PUSH ESI
physicalRuntime_006d4420:
    PUSH dword ptr [EAX + EBP*0x8 + 0x4]
physicalRuntime_006d4424:
    CALL Native007daff0
physicalRuntime_006d4429:
    INC EBP
physicalRuntime_006d442a:
    CMP EBP,dword ptr [EBX + 0x4]
physicalRuntime_006d442d:
    JL physicalRuntime_006d4417
physicalRuntime_006d442f:
    FLD dword ptr [ESI]
physicalRuntime_006d4431:
    FCOM dword ptr [ESI + 0xc]
physicalRuntime_006d4434:
    FNSTSW AX
physicalRuntime_006d4436:
    SAHF
physicalRuntime_006d4437:
    JA physicalRuntime_006d444f
physicalRuntime_006d4439:
    FLD dword ptr [ESI + 0x4]
physicalRuntime_006d443c:
    FCOMP dword ptr [ESI + 0x10]
physicalRuntime_006d443f:
    FNSTSW AX
physicalRuntime_006d4441:
    SAHF
physicalRuntime_006d4442:
    JA physicalRuntime_006d444f
physicalRuntime_006d4444:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_006d4447:
    FCOMP dword ptr [ESI + 0x14]
physicalRuntime_006d444a:
    FNSTSW AX
physicalRuntime_006d444c:
    SAHF
physicalRuntime_006d444d:
    JBE physicalRuntime_006d4456
physicalRuntime_006d444f:
    MOV EAX,0x1
physicalRuntime_006d4454:
    JMP physicalRuntime_006d4458
physicalRuntime_006d4456:
    XOR EAX,EAX
physicalRuntime_006d4458:
    TEST EAX,EAX
physicalRuntime_006d445a:
    JNZ physicalRuntime_006d44cf
physicalRuntime_006d445c:
    FLD dword ptr [EDI]
physicalRuntime_006d445e:
    FCOM ST(1)
physicalRuntime_006d4460:
    FNSTSW AX
physicalRuntime_006d4462:
    SAHF
physicalRuntime_006d4463:
    JA physicalRuntime_006d4467
physicalRuntime_006d4465:
    FST ST(1)
physicalRuntime_006d4467:
    FSTP ST(0)
physicalRuntime_006d4469:
    FSTP dword ptr [EDI]
physicalRuntime_006d446b:
    FLD dword ptr [ESI + 0xc]
physicalRuntime_006d446e:
    FLD dword ptr [EDI + 0xc]
physicalRuntime_006d4471:
    FCOM ST(1)
physicalRuntime_006d4473:
    FNSTSW AX
physicalRuntime_006d4475:
    SAHF
physicalRuntime_006d4476:
    JC physicalRuntime_006d447a
physicalRuntime_006d4478:
    FST ST(1)
physicalRuntime_006d447a:
    FSTP ST(0)
physicalRuntime_006d447c:
    FSTP dword ptr [EDI + 0xc]
physicalRuntime_006d447f:
    FLD dword ptr [ESI + 0x4]
physicalRuntime_006d4482:
    FLD dword ptr [EDI + 0x4]
physicalRuntime_006d4485:
    FCOM ST(1)
physicalRuntime_006d4487:
    FNSTSW AX
physicalRuntime_006d4489:
    SAHF
physicalRuntime_006d448a:
    JA physicalRuntime_006d448e
physicalRuntime_006d448c:
    FST ST(1)
physicalRuntime_006d448e:
    FSTP ST(0)
physicalRuntime_006d4490:
    FSTP dword ptr [EDI + 0x4]
physicalRuntime_006d4493:
    FLD dword ptr [ESI + 0x10]
physicalRuntime_006d4496:
    FLD dword ptr [EDI + 0x10]
physicalRuntime_006d4499:
    FCOM ST(1)
physicalRuntime_006d449b:
    FNSTSW AX
physicalRuntime_006d449d:
    SAHF
physicalRuntime_006d449e:
    JC physicalRuntime_006d44a2
physicalRuntime_006d44a0:
    FST ST(1)
physicalRuntime_006d44a2:
    FSTP ST(0)
physicalRuntime_006d44a4:
    FSTP dword ptr [EDI + 0x10]
physicalRuntime_006d44a7:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_006d44aa:
    FLD dword ptr [EDI + 0x8]
physicalRuntime_006d44ad:
    FCOM ST(1)
physicalRuntime_006d44af:
    FNSTSW AX
physicalRuntime_006d44b1:
    SAHF
physicalRuntime_006d44b2:
    JA physicalRuntime_006d44b6
physicalRuntime_006d44b4:
    FST ST(1)
physicalRuntime_006d44b6:
    FSTP ST(0)
physicalRuntime_006d44b8:
    FSTP dword ptr [EDI + 0x8]
physicalRuntime_006d44bb:
    FLD dword ptr [ESI + 0x14]
physicalRuntime_006d44be:
    FLD dword ptr [EDI + 0x14]
physicalRuntime_006d44c1:
    FCOM ST(1)
physicalRuntime_006d44c3:
    FNSTSW AX
physicalRuntime_006d44c5:
    SAHF
physicalRuntime_006d44c6:
    JC physicalRuntime_006d44ca
physicalRuntime_006d44c8:
    FST ST(1)
physicalRuntime_006d44ca:
    FSTP ST(0)
physicalRuntime_006d44cc:
    FST dword ptr [EDI + 0x14]
physicalRuntime_006d44cf:
    FSTP ST(0)
physicalRuntime_006d44d1:
    ADD ESP,0x50
physicalRuntime_006d44d4:
    POP EBX
physicalRuntime_006d44d5:
    POP EBP
physicalRuntime_006d44d6:
    POP ESI
physicalRuntime_006d44d7:
    POP EDI
physicalRuntime_006d44d8:
    RET 0x8
physicalRuntime_006d44db:
    MOV EDX,dword ptr [EAX + 0x8]
physicalRuntime_006d44de:
    XOR ECX,ECX
physicalRuntime_006d44e0:
    MOV dword ptr [ESP + 0x18],EDX
physicalRuntime_006d44e4:
    MOV EBX,dword ptr [EAX + 0xc]
physicalRuntime_006d44e7:
    MOV dword ptr [ESP + 0x1c],EBX
physicalRuntime_006d44eb:
    MOV EDX,dword ptr [EAX + 0x10]
physicalRuntime_006d44ee:
    LEA EBX,[EAX + 0x24]
physicalRuntime_006d44f1:
    MOV dword ptr [ESP + 0x20],EDX
physicalRuntime_006d44f5:
    MOV EDX,dword ptr [EAX + 0x14]
physicalRuntime_006d44f8:
    MOV dword ptr [ESP + 0x24],EDX
physicalRuntime_006d44fc:
    MOV EDX,dword ptr [EAX + 0x18]
physicalRuntime_006d44ff:
    MOV dword ptr [ESP + 0x28],EDX
physicalRuntime_006d4503:
    MOV EDX,dword ptr [EAX + 0x1c]
physicalRuntime_006d4506:
    MOV dword ptr [ESP + 0x2c],EDX
physicalRuntime_006d450a:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_006d450d:
    TEST EDX,EDX
physicalRuntime_006d450f:
    JLE physicalRuntime_006d4536
physicalRuntime_006d4511:
    MOV dword ptr [ESP],EBP
physicalRuntime_006d4514:
    MOV EDI,EAX
physicalRuntime_006d4516:
    MOV EBP,ECX
physicalRuntime_006d4518:
    MOV EAX,dword ptr [EBX + 0x8]
physicalRuntime_006d451b:
    MOV ECX,dword ptr [EAX + EBP*0x8 + 0x4]
physicalRuntime_006d451f:
    TEST ECX,ECX
physicalRuntime_006d4521:
    JZ physicalRuntime_006d452c
physicalRuntime_006d4523:
    MOV EAX,dword ptr [ECX]
physicalRuntime_006d4525:
    PUSH 0x1
physicalRuntime_006d4527:
    CALL dword ptr [EAX]
physicalRuntime_006d4529:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_006d452c:
    INC EBP
physicalRuntime_006d452d:
    CMP EBP,EDX
physicalRuntime_006d452f:
    JL physicalRuntime_006d4518
physicalRuntime_006d4531:
    MOV EAX,EDI
physicalRuntime_006d4533:
    MOV EBP,dword ptr [ESP]
physicalRuntime_006d4536:
    MOV dword ptr [EBX + 0x4],0x0
physicalRuntime_006d453d:
    LEA EDI,[EAX + 0x8]
physicalRuntime_006d4540:
    MOV EDX,0x7f7fffff
physicalRuntime_006d4545:
    MOV dword ptr [ESP + 0x44],EDX
physicalRuntime_006d4549:
    MOV dword ptr [ESP + 0x48],EDX
physicalRuntime_006d454d:
    MOV dword ptr [ESP + 0x4c],EDX
physicalRuntime_006d4551:
    MOV EDX,0xff7fffff
physicalRuntime_006d4556:
    MOV dword ptr [EDI],0x7f7fffff
physicalRuntime_006d455c:
    MOV dword ptr [EDI + 0x4],0x7f7fffff
physicalRuntime_006d4563:
    MOV dword ptr [EDI + 0x8],0x7f7fffff
physicalRuntime_006d456a:
    MOV dword ptr [ESP + 0x38],EDX
physicalRuntime_006d456e:
    MOV dword ptr [ESP + 0x3c],EDX
physicalRuntime_006d4572:
    MOV dword ptr [ESP + 0x40],EDX
physicalRuntime_006d4576:
    MOV dword ptr [EDI + 0xc],0xff7fffff
physicalRuntime_006d457d:
    XOR EDX,EDX
physicalRuntime_006d457f:
    MOV dword ptr [EDI + 0x10],0xff7fffff
physicalRuntime_006d4586:
    MOV dword ptr [EDI + 0x14],0xff7fffff
physicalRuntime_006d458d:
    MOV dword ptr [ESP + 0x14],EDX
physicalRuntime_006d4591:
    MOV EDX,dword ptr [EBP + 0x4]
physicalRuntime_006d4594:
    TEST EDX,EDX
physicalRuntime_006d4596:
    MOV dword ptr [ESP + 0xc],EDX
physicalRuntime_006d459a:
    JLE physicalRuntime_006d45db
physicalRuntime_006d459c:
    MOV EDX,dword ptr [ESP + 0x14]
physicalRuntime_006d45a0:
    LEA EDX,[EDX + EDX*0x1]
physicalRuntime_006d45a3:
    ADD EDX,EDX
physicalRuntime_006d45a5:
    LEA ECX,[EDX + EDX*0x1]
physicalRuntime_006d45a8:
    ADD ECX,EDX
physicalRuntime_006d45aa:
    MOV EDX,dword ptr [ESP + 0xc]
physicalRuntime_006d45ae:
    MOV dword ptr [ESP + 0x10],ECX
physicalRuntime_006d45b2:
    MOV ESI,ECX
physicalRuntime_006d45b4:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_006d45b8:
    MOV EDI,dword ptr [ESP + 0x14]
physicalRuntime_006d45bc:
    MOV ECX,dword ptr [EBP + 0x8]
physicalRuntime_006d45bf:
    LEA EAX,[ESI + ECX*0x1]
physicalRuntime_006d45c2:
    CMP dword ptr [EAX],0x0
physicalRuntime_006d45c5:
    JNZ physicalRuntime_006d45e6
physicalRuntime_006d45c7:
    ADD ESI,0xc
physicalRuntime_006d45ca:
    INC EDI
physicalRuntime_006d45cb:
    CMP EDI,EDX
physicalRuntime_006d45cd:
    JL physicalRuntime_006d45bc
physicalRuntime_006d45cf:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_006d45d3:
    MOV ESI,dword ptr [ESP + 0x68]
physicalRuntime_006d45d7:
    MOV EAX,dword ptr [ESP + 0x64]
physicalRuntime_006d45db:
    MOV ECX,dword ptr [EBP + 0x20]
physicalRuntime_006d45de:
    MOV dword ptr [EAX + 0x20],ECX
physicalRuntime_006d45e1:
    JMP physicalRuntime_006d440f
physicalRuntime_006d45e6:
    MOV dword ptr [ESP + 0x30],EAX
physicalRuntime_006d45ea:
    MOV ECX,dword ptr [ESI + ECX*0x1]
physicalRuntime_006d45ed:
    CALL physicalRuntimeDependency007db6d0
physicalRuntime_006d45f2:
    MOV dword ptr [ESP + 0x34],EAX
physicalRuntime_006d45f6:
    MOV ECX,dword ptr [EBX + 0x4]
physicalRuntime_006d45f9:
    LEA EDX,[ECX + 0x1]
physicalRuntime_006d45fc:
    MOV EAX,dword ptr [EBX]
physicalRuntime_006d45fe:
    CMP EDX,EAX
physicalRuntime_006d4600:
    JG physicalRuntime_006d4624
physicalRuntime_006d4602:
    ADD ECX,ECX
physicalRuntime_006d4604:
    ADD ECX,ECX
physicalRuntime_006d4606:
    ADD ECX,ECX
physicalRuntime_006d4608:
    ADD ECX,dword ptr [EBX + 0x8]
physicalRuntime_006d460b:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_006d460f:
    MOV dword ptr [ECX],EAX
physicalRuntime_006d4611:
    MOV EAX,dword ptr [ESP + 0x34]
physicalRuntime_006d4615:
    MOV dword ptr [ECX + 0x4],EAX
physicalRuntime_006d4618:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_006d461b:
    INC EDX
physicalRuntime_006d461c:
    MOV dword ptr [EBX + 0x4],EDX
physicalRuntime_006d461f:
    MOV EDX,dword ptr [EBP + 0x4]
physicalRuntime_006d4622:
    JMP physicalRuntime_006d45c7
physicalRuntime_006d4624:
    JLE physicalRuntime_006d4640
physicalRuntime_006d4626:
    ADD ECX,0x8
physicalRuntime_006d4629:
    MOV EAX,0x80000001
physicalRuntime_006d462e:
    IMUL ECX
physicalRuntime_006d4630:
    ADD EDX,ECX
physicalRuntime_006d4632:
    SAR EDX,0x2
physicalRuntime_006d4635:
    SAR ECX,0x1f
physicalRuntime_006d4638:
    SUB EDX,ECX
physicalRuntime_006d463a:
    ADD EDX,EDX
physicalRuntime_006d463c:
    ADD EDX,EDX
physicalRuntime_006d463e:
    ADD EDX,EDX
physicalRuntime_006d4640:
    MOV ECX,dword ptr [EBX + 0xc]
physicalRuntime_006d4643:
    ADD EDX,EDX
physicalRuntime_006d4645:
    ADD EDX,EDX
physicalRuntime_006d4647:
    MOV dword ptr [ESP + 0x8],ECX
physicalRuntime_006d464b:
    ADD EDX,EDX
physicalRuntime_006d464d:
    MOV EAX,dword ptr [ECX]
physicalRuntime_006d464f:
    PUSH EDX
physicalRuntime_006d4650:
    PUSH dword ptr [EBX + 0x8]
physicalRuntime_006d4653:
    CALL dword ptr [EAX + 0x20]
physicalRuntime_006d4656:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_006d465a:
    MOV ECX,dword ptr [ESP + 0x8]
physicalRuntime_006d465e:
    MOV EAX,dword ptr [ECX]
physicalRuntime_006d4660:
    MOV EDX,dword ptr [ESP + 0xc]
physicalRuntime_006d4664:
    PUSH EDX
physicalRuntime_006d4665:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_006d4668:
    MOV ECX,dword ptr [ESP + 0xc]
physicalRuntime_006d466c:
    TEST ECX,ECX
physicalRuntime_006d466e:
    JZ physicalRuntime_006d46a3
physicalRuntime_006d4670:
    SHR EAX,0x3
physicalRuntime_006d4673:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_006d4676:
    MOV dword ptr [EBX],EAX
physicalRuntime_006d4678:
    MOV EAX,ECX
physicalRuntime_006d467a:
    MOV dword ptr [EBX + 0x8],EAX
physicalRuntime_006d467d:
    ADD EDX,EDX
physicalRuntime_006d467f:
    ADD EDX,EDX
physicalRuntime_006d4681:
    ADD EDX,EDX
physicalRuntime_006d4683:
    ADD EDX,dword ptr [ESP + 0xc]
physicalRuntime_006d4687:
    MOV EAX,dword ptr [ESP + 0x30]
physicalRuntime_006d468b:
    MOV ECX,dword ptr [ESP + 0x34]
physicalRuntime_006d468f:
    MOV dword ptr [EDX],EAX
physicalRuntime_006d4691:
    MOV dword ptr [EDX + 0x4],ECX
physicalRuntime_006d4694:
    MOV EDX,dword ptr [EBX + 0x4]
physicalRuntime_006d4697:
    INC EDX
physicalRuntime_006d4698:
    MOV dword ptr [EBX + 0x4],EDX
physicalRuntime_006d469b:
    MOV EDX,dword ptr [EBP + 0x4]
physicalRuntime_006d469e:
    JMP physicalRuntime_006d45c7
physicalRuntime_006d46a3:
    MOV dword ptr [ESP + 0x10],ESI
physicalRuntime_006d46a7:
    MOV EAX,dword ptr [ESP + 0x64]
physicalRuntime_006d46ab:
    LEA ECX,[EAX + 0x2c]
physicalRuntime_006d46ae:
    LEA EDX,[EAX + 0x28]
physicalRuntime_006d46b1:
    MOV EAX,0x8
physicalRuntime_006d46b6:
    PUSH EAX
physicalRuntime_006d46b7:
    LEA ESI,[ESP + 0x34]
physicalRuntime_006d46bb:
    PUSH ESI
physicalRuntime_006d46bc:
    PUSH EAX
physicalRuntime_006d46bd:
    PUSH 0x1
physicalRuntime_006d46bf:
    PUSH dword ptr [EBX + 0x4]
physicalRuntime_006d46c2:
    PUSH dword ptr [EBX + 0xc]
physicalRuntime_006d46c5:
    PUSH EDX
physicalRuntime_006d46c6:
    MOV EDX,EBX
physicalRuntime_006d46c8:
    MOV ESI,dword ptr [ESP + 0x2c]
physicalRuntime_006d46cc:
    CALL physicalRuntimeDependency00796d70
physicalRuntime_006d46d1:
    MOV EDX,dword ptr [EBP + 0x4]
physicalRuntime_006d46d4:
    JMP physicalRuntime_006d45c7
