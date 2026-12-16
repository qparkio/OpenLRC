//Native 00487390; complete source from output/garage_physical_controls_and_fx_config, no execution.
control_00487390:
    PUSH EDI
control_00487391:
    PUSH ESI
control_00487392:
    PUSH EBP
control_00487393:
    PUSH EBX
control_00487394:
    SUB ESP,0x18
control_00487397:
    MOV EDI,ECX
control_00487399:
    MOV byte ptr [EDI + 0x5],0x1
control_0048739d:
    MOV EAX,dword ptr [EDI + 0x250]
control_004873a3:
    TEST EAX,0x10000
control_004873a8:
    JNZ control_004875ba
control_004873ae:
    TEST AL,0x1
control_004873b0:
    JZ control_004875ba
control_004873b6:
    MOV ECX,EDI
control_004873b8:
    CALL physicalRemoveFromSpatialTree
control_004873bd:
    MOV EBX,dword ptr [physicalControlGlobal00931240]
control_004873c2:
    MOV dword ptr [ESP + 0x8],EBX
control_004873c6:
    MOV dword ptr [ESP + 0xc],EDI
control_004873ca:
    MOV ECX,dword ptr [EBX + 0x4]
control_004873cd:
    LEA EDX,[ECX + 0x1]
control_004873d0:
    MOV EAX,dword ptr [EBX]
control_004873d2:
    CMP EDX,EAX
control_004873d4:
    JG control_004873ec
control_004873d6:
    ADD ECX,ECX
control_004873d8:
    ADD ECX,ECX
control_004873da:
    ADD ECX,dword ptr [EBX + 0x8]
control_004873dd:
    MOV EAX,dword ptr [ESP + 0xc]
control_004873e1:
    MOV dword ptr [ECX],EAX
control_004873e3:
    MOV EDX,dword ptr [EBX + 0x4]
control_004873e6:
    INC EDX
control_004873e7:
    MOV dword ptr [EBX + 0x4],EDX
control_004873ea:
    JMP control_0048744a
control_004873ec:
    JLE control_00487408
control_004873ee:
    ADD ECX,0x8
control_004873f1:
    MOV EAX,0x80000001
control_004873f6:
    IMUL ECX
control_004873f8:
    ADD EDX,ECX
control_004873fa:
    SAR EDX,0x2
control_004873fd:
    SAR ECX,0x1f
control_00487400:
    SUB EDX,ECX
control_00487402:
    ADD EDX,EDX
control_00487404:
    ADD EDX,EDX
control_00487406:
    ADD EDX,EDX
control_00487408:
    MOV ESI,dword ptr [EBX + 0xc]
control_0048740b:
    ADD EDX,EDX
control_0048740d:
    ADD EDX,EDX
control_0048740f:
    MOV EAX,dword ptr [ESI]
control_00487411:
    MOV ECX,ESI
control_00487413:
    PUSH EDX
control_00487414:
    PUSH dword ptr [EBX + 0x8]
control_00487417:
    CALL dword ptr [EAX + 0x20]
control_0048741a:
    MOV EBP,EAX
control_0048741c:
    MOV EAX,dword ptr [ESI]
control_0048741e:
    MOV ECX,ESI
control_00487420:
    PUSH EBP
control_00487421:
    CALL dword ptr [EAX + 0x8]
control_00487424:
    TEST EBP,EBP
control_00487426:
    JZ control_004875f2
control_0048742c:
    SHR EAX,0x2
control_0048742f:
    MOV ESI,dword ptr [EBX + 0x4]
control_00487432:
    MOV dword ptr [EBX],EAX
control_00487434:
    MOV dword ptr [EBX + 0x8],EBP
control_00487437:
    ADD ESI,ESI
control_00487439:
    ADD ESI,ESI
control_0048743b:
    ADD ESI,EBP
control_0048743d:
    MOV EAX,dword ptr [ESP + 0xc]
control_00487441:
    MOV dword ptr [ESI],EAX
control_00487443:
    MOV ESI,dword ptr [EBX + 0x4]
control_00487446:
    INC ESI
control_00487447:
    MOV dword ptr [EBX + 0x4],ESI
control_0048744a:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931244]
    MOV ESI,dword ptr [EDX]
    POP EDX
control_00487450:
    ADD ESI,-0x2
control_00487453:
    TEST ESI,ESI
control_00487455:
    JL control_00487579
control_0048745b:
    LEA EBP,[ESI + ESI*0x1]
control_0048745e:
    ADD EBP,EBP
control_00487460:
    LEA EBX,[ESI + ESI*0x1]
control_00487463:
    ADD EBX,EBX
control_00487465:
    NEG EBX
control_00487467:
    MOV dword ptr [ESP],EDI
control_0048746a:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931248]
    MOV EAX,[EDX]
    POP EDX
control_0048746f:
    LEA EDX,[EBP + EAX*0x1]
control_00487473:
    MOV EDI,dword ptr [EAX + ESI*0x4]
control_00487476:
    TEST dword ptr [EDI + 0x250],0x800
control_00487480:
    JZ control_00487567
control_00487486:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931244]
    MOV ECX,dword ptr [EDX]
    POP EDX
control_0048748c:
    MOV EAX,ECX
control_0048748e:
    SUB EAX,ESI
control_00487490:
    DEC EAX
control_00487491:
    TEST EAX,EAX
control_00487493:
    JLE control_004874b1
control_00487495:
    LEA EAX,[EDX + 0x4]
control_00487498:
    LEA ECX,[ECX + ECX*0x1 + -0x2]
control_0048749c:
    ADD ECX,ECX
control_0048749e:
    ADD ECX,EBX
control_004874a0:
    PUSH ECX
control_004874a1:
    PUSH EAX
control_004874a2:
    PUSH EDX
control_004874a3:
    CALL physicalCopyBytes
control_004874a8:
    ADD ESP,0xc
control_004874ab:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931244]
    MOV ECX,dword ptr [EDX]
    POP EDX
control_004874b1:
    DEC ECX
control_004874b2:
    MOV EAX,dword ptr [physicalControlGlobal00931240]
control_004874b7:
    LEA EDX,[ECX + 0x1]
control_004874ba:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931244]
    MOV dword ptr [EDX],ECX
    POP EDX
control_004874c0:
    MOV dword ptr [ESP + 0x10],EAX
control_004874c4:
    MOV dword ptr [ESP + 0x14],EDI
control_004874c8:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931240]
    MOV EAX,[EDX]
    POP EDX
control_004874cd:
    CMP EDX,EAX
control_004874cf:
    JG control_004874f0
control_004874d1:
    ADD ECX,ECX
control_004874d3:
    ADD ECX,ECX
control_004874d5:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931248]
    ADD ECX,dword ptr [EDX]
    POP EDX
control_004874db:
    MOV EAX,dword ptr [ESP + 0x14]
control_004874df:
    MOV dword ptr [ECX],EAX
control_004874e1:
    PUSH ECX
    MOV ECX,dword ptr [physicalControlGlobal00931244]
    MOV EDX,dword ptr [ECX]
    POP ECX
control_004874e7:
    INC EDX
control_004874e8:
    PUSH ECX
    MOV ECX,dword ptr [physicalControlGlobal00931244]
    MOV dword ptr [ECX],EDX
    POP ECX
control_004874ee:
    JMP control_00487567
control_004874f0:
    JLE control_0048750c
control_004874f2:
    ADD ECX,0x8
control_004874f5:
    MOV EAX,0x80000001
control_004874fa:
    IMUL ECX
control_004874fc:
    ADD EDX,ECX
control_004874fe:
    SAR EDX,0x2
control_00487501:
    SAR ECX,0x1f
control_00487504:
    SUB EDX,ECX
control_00487506:
    ADD EDX,EDX
control_00487508:
    ADD EDX,EDX
control_0048750a:
    ADD EDX,EDX
control_0048750c:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal0093124c]
    MOV ECX,dword ptr [EDX]
    POP EDX
control_00487512:
    ADD EDX,EDX
control_00487514:
    ADD EDX,EDX
control_00487516:
    MOV dword ptr [ESP + 0x4],ECX
control_0048751a:
    MOV EAX,dword ptr [ECX]
control_0048751c:
    PUSH EDX
control_0048751d:
    PUSH EAX
    MOV EAX,dword ptr [physicalControlGlobal00931248]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
control_00487523:
    CALL dword ptr [EAX + 0x20]
control_00487526:
    MOV EDI,EAX
control_00487528:
    MOV ECX,dword ptr [ESP + 0x4]
control_0048752c:
    MOV EDX,dword ptr [ECX]
control_0048752e:
    PUSH EDI
control_0048752f:
    CALL dword ptr [EDX + 0x8]
control_00487532:
    TEST EDI,EDI
control_00487534:
    JZ control_004875c2
control_0048753a:
    SHR EAX,0x2
control_0048753d:
    PUSH ECX
    MOV ECX,dword ptr [physicalControlGlobal00931244]
    MOV EDX,dword ptr [ECX]
    POP ECX
control_00487543:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931240]
    MOV [EDX],EAX
    POP EDX
control_00487548:
    PUSH EDX
    MOV EDX,dword ptr [physicalControlGlobal00931248]
    MOV dword ptr [EDX],EDI
    POP EDX
control_0048754e:
    ADD EDX,EDX
control_00487550:
    ADD EDX,EDX
control_00487552:
    ADD EDX,EDI
control_00487554:
    MOV EAX,dword ptr [ESP + 0x14]
control_00487558:
    MOV dword ptr [EDX],EAX
control_0048755a:
    PUSH ECX
    MOV ECX,dword ptr [physicalControlGlobal00931244]
    MOV EDX,dword ptr [ECX]
    POP ECX
control_00487560:
    INC EDX
control_00487561:
    PUSH ECX
    MOV ECX,dword ptr [physicalControlGlobal00931244]
    MOV dword ptr [ECX],EDX
    POP ECX
control_00487567:
    ADD EBP,-0x4
control_0048756a:
    ADD EBX,0x4
control_0048756d:
    DEC ESI
control_0048756e:
    TEST ESI,ESI
control_00487570:
    JGE control_0048746a
control_00487576:
    MOV EDI,dword ptr [ESP]
control_00487579:
    MOV EDX,dword ptr [EDI + 0x254]
control_0048757f:
    MOV dword ptr [EDI + 0x258],EDX
control_00487585:
    FLD dword ptr [EDI + 0x25c]
control_0048758b:
    MOV EDX,dword ptr [EDI + 0x25c]
control_00487591:
    FCOMP dword ptr [physicalControlConstant008fab50]
control_00487597:
    FNSTSW AX
control_00487599:
    SAHF
control_0048759a:
    JBE control_004875a8
control_0048759c:
    LEA ECX,[EDI + 0x180]
control_004875a2:
    PUSH EDX
control_004875a3:
    CALL physicalWakeInRadius
control_004875a8:
    MOV EAX,dword ptr [EDI + 0x250]
control_004875ae:
    OR EAX,0x2
control_004875b1:
    AND EAX,0xfffffffe
control_004875b4:
    MOV dword ptr [EDI + 0x250],EAX
control_004875ba:
    ADD ESP,0x18
control_004875bd:
    POP EBX
control_004875be:
    POP EBP
control_004875bf:
    POP ESI
control_004875c0:
    POP EDI
control_004875c1:
    RET
control_004875c2:
    LEA EAX,[ESP + 0x14]
control_004875c6:
    MOV ECX,dword ptr [physicalControlGlobal00931248]
control_004875cb:
    MOV EDX,dword ptr [physicalControlGlobal00931240]
control_004875d0:
    PUSH 0x8
control_004875d2:
    PUSH EAX
control_004875d3:
    PUSH 0x4
control_004875d5:
    PUSH 0x1
control_004875d7:
    PUSH EAX
    MOV EAX,dword ptr [physicalControlGlobal00931244]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
control_004875dd:
    PUSH EAX
    MOV EAX,dword ptr [physicalControlGlobal0093124c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
control_004875e3:
    PUSH dword ptr [physicalControlGlobal00931244]
control_004875e8:
    CALL physicalInsertArray
control_004875ed:
    JMP control_00487567
control_004875f2:
    LEA ECX,[EBX + 0x8]
control_004875f5:
    LEA EBP,[EBX + 0x4]
control_004875f8:
    LEA EAX,[ESP + 0xc]
control_004875fc:
    PUSH 0x8
control_004875fe:
    MOV EDX,EBX
control_00487600:
    PUSH EAX
control_00487601:
    PUSH 0x4
control_00487603:
    PUSH 0x1
control_00487605:
    PUSH dword ptr [EBX + 0x4]
control_00487608:
    PUSH dword ptr [EBX + 0xc]
control_0048760b:
    PUSH EBP
control_0048760c:
    CALL physicalInsertArray
control_00487611:
    JMP control_0048744a
