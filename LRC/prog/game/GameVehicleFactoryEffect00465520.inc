//Native 00465520 00465520; source only from output/garage_vehicle_parameter_and_trash_binding.
fx_00465520:
    PUSH EDI
fx_00465521:
    PUSH ESI
fx_00465522:
    PUSH EBP
fx_00465523:
    SUB ESP,0x18
fx_00465526:
    MOV ESI,ECX
fx_00465528:
    MOV EDI,dword ptr [ESP + 0x28]
fx_0046552c:
    PUSH 0x3f800000
fx_00465531:
    MOV ECX,EDI
fx_00465533:
    PUSH offset effectsText009c70a8
fx_00465538:
    CALL effectsBlockReal
fx_0046553d:
    FSTP dword ptr [ESI + 0x48]
fx_00465540:
    MOV ECX,EDI
fx_00465542:
    PUSH 0x42c80000
fx_00465547:
    PUSH offset effectsText009be2f0
fx_0046554c:
    CALL effectsBlockReal
fx_00465551:
    FLD dword ptr [effectsConstant008fa748]
fx_00465557:
    FDIVP ST(1), ST(0)
fx_00465559:
    MOV ECX,EDI
fx_0046555b:
    FSTP dword ptr [ESI + 0x4c]
fx_0046555e:
    PUSH offset effectsText009c70b0
fx_00465563:
    CALL effectsGetOrAddBlock
fx_00465568:
    XOR EDX,EDX
fx_0046556a:
    MOV ECX,ESI
fx_0046556c:
    PUSH EDX
fx_0046556d:
    PUSH EDX
fx_0046556e:
    PUSH EAX
fx_0046556f:
    CALL effectsValueVariation
fx_00465574:
    PUSH offset effectsText009be588
fx_00465579:
    MOV ECX,EDI
fx_0046557b:
    CALL effectsGetOrAddBlock
fx_00465580:
    XOR EDX,EDX
fx_00465582:
    LEA ECX,[ESI + 0x8]
fx_00465585:
    PUSH EDX
fx_00465586:
    PUSH EDX
fx_00465587:
    PUSH EAX
fx_00465588:
    CALL effectsValueVariation
fx_0046558d:
    PUSH offset effectsText009be2d8
fx_00465592:
    MOV ECX,EDI
fx_00465594:
    CALL effectsGetOrAddBlock
fx_00465599:
    XOR EDX,EDX
fx_0046559b:
    LEA ECX,[ESI + 0x10]
fx_0046559e:
    PUSH EDX
fx_0046559f:
    PUSH EDX
fx_004655a0:
    PUSH EAX
fx_004655a1:
    CALL effectsValueVariation
fx_004655a6:
    PUSH offset effectsText009c56c8
fx_004655ab:
    MOV ECX,EDI
fx_004655ad:
    CALL effectsGetOrAddBlock
fx_004655b2:
    XOR EDX,EDX
fx_004655b4:
    LEA ECX,[ESI + 0x18]
fx_004655b7:
    PUSH EDX
fx_004655b8:
    PUSH EDX
fx_004655b9:
    PUSH EAX
fx_004655ba:
    CALL effectsValueVariation
fx_004655bf:
    PUSH offset effectsText009be2e0
fx_004655c4:
    MOV ECX,EDI
fx_004655c6:
    CALL effectsGetOrAddBlock
fx_004655cb:
    LEA ECX,[ESI + 0x20]
fx_004655ce:
    PUSH 0x0
fx_004655d0:
    PUSH 0x3f800000
fx_004655d5:
    PUSH EAX
fx_004655d6:
    CALL effectsValueVariation
fx_004655db:
    PUSH offset effectsText009c3d88
fx_004655e0:
    MOV ECX,EDI
fx_004655e2:
    CALL effectsGetOrAddBlock
fx_004655e7:
    LEA ECX,[ESI + 0x28]
fx_004655ea:
    PUSH 0x0
fx_004655ec:
    PUSH 0x3f800000
fx_004655f1:
    PUSH EAX
fx_004655f2:
    CALL effectsValueVariation
fx_004655f7:
    PUSH offset effectsText009be260
fx_004655fc:
    MOV ECX,EDI
fx_004655fe:
    CALL effectsGetOrAddBlock
fx_00465603:
    XOR EDX,EDX
fx_00465605:
    LEA ECX,[ESI + 0x30]
fx_00465608:
    PUSH EDX
fx_00465609:
    PUSH EDX
fx_0046560a:
    PUSH EAX
fx_0046560b:
    CALL effectsValueVariation
fx_00465610:
    PUSH offset effectsText009c70b8
fx_00465615:
    MOV ECX,EDI
fx_00465617:
    CALL effectsGetOrAddBlock
fx_0046561c:
    XOR EDX,EDX
fx_0046561e:
    LEA ECX,[ESI + 0x38]
fx_00465621:
    PUSH EDX
fx_00465622:
    PUSH EDX
fx_00465623:
    PUSH EAX
fx_00465624:
    CALL effectsValueVariation
fx_00465629:
    PUSH offset effectsText009c70c0
fx_0046562e:
    MOV ECX,EDI
fx_00465630:
    CALL effectsGetOrAddBlock
fx_00465635:
    XOR EDX,EDX
fx_00465637:
    LEA ECX,[ESI + 0x40]
fx_0046563a:
    PUSH EDX
fx_0046563b:
    PUSH EDX
fx_0046563c:
    PUSH EAX
fx_0046563d:
    CALL effectsValueVariation
fx_00465642:
    PUSH offset effectsText009c70c8
fx_00465647:
    MOV ECX,EDI
fx_00465649:
    CALL effectsGetOrAddBlock
fx_0046564e:
    MOV EBP,EAX
fx_00465650:
    PUSH 0x0
fx_00465652:
    MOV ECX,EBP
fx_00465654:
    PUSH offset effectsText009c70d0
fx_00465659:
    CALL effectsBlockInteger
fx_0046565e:
    MOV dword ptr [ESI + 0x50],EAX
fx_00465661:
    MOV ECX,EBP
fx_00465663:
    PUSH EAX
fx_00465664:
    PUSH offset effectsText009c70d8
fx_00465669:
    CALL effectsBlockInteger
fx_0046566e:
    MOV EDX,dword ptr [ESI + 0x50]
fx_00465671:
    CMP EDX,EAX
fx_00465673:
    JLE fx_0046567d
fx_00465675:
    MOV dword ptr [ESI + 0x50],EAX
fx_00465678:
    MOV dword ptr [ESI + 0x54],EDX
fx_0046567b:
    JMP fx_00465680
fx_0046567d:
    MOV dword ptr [ESI + 0x54],EAX
fx_00465680:
    MOV EAX,0x3f800000
fx_00465685:
    LEA EBP,[ESP]
fx_00465688:
    LEA EDX,[ESP + 0xc]
fx_0046568c:
    MOV dword ptr [ESP + 0xc],EAX
fx_00465690:
    MOV ECX,EDI
fx_00465692:
    MOV dword ptr [ESP + 0x10],EAX
fx_00465696:
    MOV dword ptr [ESP + 0x14],EAX
fx_0046569a:
    PUSH EDX
fx_0046569b:
    PUSH offset effectsText009c70dc
fx_004656a0:
    PUSH EBP
fx_004656a1:
    CALL effectsBlockPoint3
fx_004656a6:
    MOV EAX,dword ptr [ESP]
fx_004656a9:
    MOV EDX,dword ptr [ESP + 0x4]
fx_004656ad:
    MOV EBP,dword ptr [ESP + 0x8]
fx_004656b1:
    MOV dword ptr [ESI + 0x58],EAX
fx_004656b4:
    MOV dword ptr [ESI + 0x5c],EDX
fx_004656b7:
    MOV dword ptr [ESI + 0x60],EBP
fx_004656ba:
    ADD ESP,0x18
fx_004656bd:
    POP EBP
fx_004656be:
    POP ESI
fx_004656bf:
    POP EDI
fx_004656c0:
    RET 0x4
