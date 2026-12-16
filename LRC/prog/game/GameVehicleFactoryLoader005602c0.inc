//Full native 005602c0; source only from output/garage_vehicle_constructor_dependencies.
loader_005602c0:
    PUSH EBP
loader_005602c1:
    MOV EBP,ESP
loader_005602c3:
    PUSH -0x1
loader_005602c5:
    PUSH offset lrcVehicleLoaderHandler005602c0
loader_005602ca:
    MOV EAX,FS:[0x0]
loader_005602d0:
    PUSH EAX
loader_005602d1:
    MOV dword ptr FS:[0x0],ESP
loader_005602d8:
    SUB ESP,0x34c
loader_005602de:
    MOV dword ptr [EBP + -0x10],ESP
loader_005602e1:
    MOV dword ptr [EBP + -0x7c],EDI
loader_005602e4:
    MOV dword ptr [EBP + -0x78],ESI
loader_005602e7:
    MOV dword ptr [EBP + -0x74],EBX
loader_005602ea:
    MOV dword ptr [EBP + -0x40],ECX
loader_005602ed:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV EAX,[EDX]
    POP EDX
loader_005602f2:
    TEST EAX,EAX
loader_005602f4:
    MOV dword ptr [EBP + -0x68],EAX
loader_005602f7:
    JZ loader_00561834
loader_005602fd:
    MOV ECX,EAX
loader_005602ff:
    CALL loaderResetBlock
loader_00560304:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009a10e8]
    MOV EBX,dword ptr [EAX]
    POP EAX
loader_0056030a:
    MOV ECX,dword ptr [EBP + 0x8]
loader_0056030d:
    PUSH offset loaderText009d9530
loader_00560312:
    CALL loaderFindName
loader_00560317:
    PUSH -0x1
loader_00560319:
    MOV ECX,dword ptr [EBP + 0x8]
loader_0056031c:
    PUSH EAX
loader_0056031d:
    CALL loaderFindNextBlock
loader_00560322:
    MOV dword ptr [EBP + -0x6c],EAX
loader_00560325:
    TEST EAX,EAX
loader_00560327:
    JZ loader_0056182c
loader_0056032d:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal0092adf8]
    MOV EAX,[EDX]
    POP EDX
loader_00560332:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009a10e8]
    MOV EDX,dword ptr [EAX]
    POP EAX
loader_00560338:
    TEST EDX,EDX
loader_0056033a:
    MOV dword ptr [EBP + -0x68],EAX
loader_0056033d:
    MOV dword ptr [EBP + -0x70],EDX
loader_00560340:
    JZ loader_005617e3
loader_00560346:
    MOV ECX,dword ptr [EBP + -0x70]
loader_00560349:
    CALL loaderResetBlock
loader_0056034e:
    MOV EAX,dword ptr [EBP + -0x68]
loader_00560351:
    MOV ECX,dword ptr [EBP + 0x8]
loader_00560354:
    PUSH EAX
loader_00560355:
    CALL loaderFindName
loader_0056035a:
    PUSH -0x1
loader_0056035c:
    MOV ECX,dword ptr [EBP + 0x8]
loader_0056035f:
    PUSH EAX
loader_00560360:
    CALL loaderFindNextBlock
loader_00560365:
    MOV dword ptr [EBP - 0x2d4],0x3f800000
loader_0056036f:
    XOR EAX,EAX
loader_00560371:
    LEA EBX,[EBP - 0x2e0]
loader_00560377:
    MOV dword ptr [EBP - 0x2d0],EAX
loader_0056037d:
    LEA EDX,[EBP - 0x2d4]
loader_00560383:
    MOV ECX,dword ptr [EBP + -0x6c]
loader_00560386:
    MOV dword ptr [EBP - 0x2cc],EAX
loader_0056038c:
    PUSH EDX
loader_0056038d:
    PUSH offset loaderText009d953c
loader_00560392:
    PUSH EBX
loader_00560393:
    CALL loaderBlockPoint3
loader_00560398:
    MOV EDI,dword ptr [EBP + -0x40]
loader_0056039b:
    LEA ESI,[EDI + 0x1c]
loader_0056039e:
    MOV EAX,dword ptr [EBP - 0x2e0]
loader_005603a4:
    MOV dword ptr [EDI + 0x1c],EAX
loader_005603a7:
    MOV EDX,dword ptr [EBP - 0x2dc]
loader_005603ad:
    XOR EAX,EAX
loader_005603af:
    MOV dword ptr [EDI + 0x20],EDX
loader_005603b2:
    MOV EBX,dword ptr [EBP - 0x2d8]
loader_005603b8:
    LEA EDX,[EBP - 0x2f8]
loader_005603be:
    MOV dword ptr [EDI + 0x24],EBX
loader_005603c1:
    MOV ECX,dword ptr [EBP + -0x6c]
loader_005603c4:
    MOV dword ptr [EBP - 0x2ec],EAX
loader_005603ca:
    MOV dword ptr [EBP - 0x2e8],0x3f800000
loader_005603d4:
    MOV dword ptr [EBP - 0x2e4],EAX
loader_005603da:
    LEA EAX,[EBP - 0x2ec]
loader_005603e0:
    PUSH EAX
loader_005603e1:
    PUSH offset loaderText009d9544
loader_005603e6:
    PUSH EDX
loader_005603e7:
    CALL loaderBlockPoint3
loader_005603ec:
    MOV EAX,dword ptr [EBP - 0x2f8]
loader_005603f2:
    MOV ECX,dword ptr [EBP + -0x6c]
loader_005603f5:
    MOV dword ptr [EDI + 0x28],EAX
loader_005603f8:
    MOV EDX,dword ptr [EBP - 0x2f4]
loader_005603fe:
    XOR EAX,EAX
loader_00560400:
    MOV dword ptr [EDI + 0x2c],EDX
loader_00560403:
    MOV EBX,dword ptr [EBP - 0x2f0]
loader_00560409:
    LEA EDX,[EBP - 0x310]
loader_0056040f:
    MOV dword ptr [EDI + 0x30],EBX
loader_00560412:
    MOV dword ptr [EBP - 0x304],EAX
loader_00560418:
    MOV dword ptr [EBP - 0x300],EAX
loader_0056041e:
    MOV dword ptr [EBP - 0x2fc],0x3f800000
loader_00560428:
    LEA EAX,[EBP - 0x304]
loader_0056042e:
    PUSH EAX
loader_0056042f:
    PUSH offset loaderText009d954c
loader_00560434:
    PUSH EDX
loader_00560435:
    CALL loaderBlockPoint3
loader_0056043a:
    MOV EAX,dword ptr [EBP - 0x310]
loader_00560440:
    MOV ECX,dword ptr [EBP + -0x6c]
loader_00560443:
    MOV dword ptr [EDI + 0x34],EAX
loader_00560446:
    MOV EDX,dword ptr [EBP - 0x30c]
loader_0056044c:
    XOR EAX,EAX
loader_0056044e:
    MOV dword ptr [EDI + 0x38],EDX
loader_00560451:
    MOV EBX,dword ptr [EBP - 0x308]
loader_00560457:
    LEA EDX,[EBP - 0x328]
loader_0056045d:
    MOV dword ptr [EDI + 0x3c],EBX
loader_00560460:
    MOV dword ptr [EBP - 0x31c],EAX
loader_00560466:
    MOV dword ptr [EBP - 0x318],EAX
loader_0056046c:
    MOV dword ptr [EBP - 0x314],EAX
loader_00560472:
    LEA EAX,[EBP - 0x31c]
loader_00560478:
    PUSH EAX
loader_00560479:
    PUSH offset loaderText009d9554
loader_0056047e:
    PUSH EDX
loader_0056047f:
    CALL loaderBlockPoint3
loader_00560484:
    FLD dword ptr [EBP - 0x328]
loader_0056048a:
    MOV ECX,EDI
loader_0056048c:
    MOV EDI,offset loaderText009bc694
loader_00560491:
    FSUB dword ptr [ECX + 0xa40]
loader_00560497:
    TEST EDI,EDI
loader_00560499:
    FLD dword ptr [EBP - 0x324]
loader_0056049f:
    FSUB dword ptr [ECX + 0xa44]
loader_005604a5:
    FLD dword ptr [EBP - 0x320]
loader_005604ab:
    FSUB dword ptr [ECX + 0xa48]
loader_005604b1:
    FXCH ST(2)
loader_005604b3:
    FSTP dword ptr [EBP - 0x2c8]
loader_005604b9:
    FSTP dword ptr [EBP - 0x2c4]
loader_005604bf:
    FSTP dword ptr [EBP - 0x2c0]
loader_005604c5:
    MOV EBX,dword ptr [EBP - 0x2c8]
loader_005604cb:
    MOV dword ptr [ECX + 0x40],EBX
loader_005604ce:
    MOV EAX,dword ptr [EBP - 0x2c4]
loader_005604d4:
    LEA EBX,[ECX + 0xf4]
loader_005604da:
    MOV dword ptr [ECX + 0x44],EAX
loader_005604dd:
    MOV EDX,dword ptr [EBP - 0x2c0]
loader_005604e3:
    MOV dword ptr [ECX + 0x48],EDX
loader_005604e6:
    JZ loader_00561779
loader_005604ec:
    MOV EAX,ECX
loader_005604ee:
    MOV EDX,dword ptr [EAX + 0xf4]
loader_005604f4:
    CMP EDX,0x4
loader_005604f7:
    JL loader_0056050b
loader_005604f9:
    MOV EDI,dword ptr [EAX + 0xfc]
loader_005604ff:
    MOV dword ptr [EAX + 0xf8],0x4
loader_00560509:
    JMP loader_0056054c
loader_0056050b:
    MOV ECX,dword ptr [EAX + 0x100]
loader_00560511:
    MOV EDX,dword ptr [ECX]
loader_00560513:
    MOV dword ptr [EBP + -0x70],ECX
loader_00560516:
    PUSH 0x4
loader_00560518:
    PUSH dword ptr [EAX + 0xfc]
loader_0056051e:
    CALL dword ptr [EDX + 0x20]
loader_00560521:
    MOV EDI,EAX
loader_00560523:
    MOV ECX,dword ptr [EBP + -0x70]
loader_00560526:
    MOV EDX,dword ptr [ECX]
loader_00560528:
    PUSH EDI
loader_00560529:
    CALL dword ptr [EDX + 0x8]
loader_0056052c:
    TEST EDI,EDI
loader_0056052e:
    JZ loader_00560555
loader_00560530:
    MOV EDX,dword ptr [EBP + -0x40]
loader_00560533:
    SHR EAX,0x0
loader_00560536:
    MOV dword ptr [EDX + 0xf8],0x4
loader_00560540:
    MOV dword ptr [EDX + 0xf4],EAX
loader_00560546:
    MOV dword ptr [EDX + 0xfc],EDI
loader_0056054c:
    MOV EDX,offset loaderText009bc694
loader_00560551:
    MOV ECX,dword ptr [EDX]
loader_00560553:
    MOV dword ptr [EDI],ECX
loader_00560555:
    PUSH EBX
loader_00560556:
    MOV ECX,dword ptr [EBP + -0x40]
loader_00560559:
    PUSH ESI
loader_0056055a:
    CALL loaderAddPart
loader_0056055f:
    MOV dword ptr [EBP + -0x64],EAX
loader_00560562:
    MOV EDX,dword ptr [EBP + -0x40]
loader_00560565:
    MOV EAX,dword ptr [EDX + 0x1f0]
loader_0056056b:
    DEC EAX
loader_0056056c:
    MOV dword ptr [EDX + 0x22c],EAX
loader_00560572:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009a10e8]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00560578:
    TEST ECX,ECX
loader_0056057a:
    MOV dword ptr [EBP + -0x68],ECX
loader_0056057d:
    JZ loader_00561730
loader_00560583:
    MOV ECX,dword ptr [EBP + -0x68]
loader_00560586:
    CALL loaderResetBlock
loader_0056058b:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009a10e8]
    MOV EBX,dword ptr [EAX]
    POP EAX
loader_00560591:
    MOV ECX,dword ptr [EBP + 0x8]
loader_00560594:
    PUSH offset loaderText009c1ad8
loader_00560599:
    CALL loaderFindName
loader_0056059e:
    PUSH -0x1
loader_005605a0:
    MOV ECX,dword ptr [EBP + 0x8]
loader_005605a3:
    PUSH EAX
loader_005605a4:
    CALL loaderFindNextBlock
loader_005605a9:
    MOV dword ptr [EBP + -0x68],EAX
loader_005605ac:
    TEST EAX,EAX
loader_005605ae:
    JZ loader_00561728
loader_005605b4:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV EAX,[EDX]
    POP EDX
loader_005605b9:
    TEST EAX,EAX
loader_005605bb:
    MOV dword ptr [EBP + -0x70],EAX
loader_005605be:
    JZ loader_005616df
loader_005605c4:
    MOV ECX,EAX
loader_005605c6:
    CALL loaderResetBlock
loader_005605cb:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009a10e8]
    MOV EBX,dword ptr [EAX]
    POP EAX
loader_005605d1:
    MOV ECX,dword ptr [EBP + -0x68]
loader_005605d4:
    PUSH offset loaderText009d9520
loader_005605d9:
    CALL loaderFindName
loader_005605de:
    PUSH -0x1
loader_005605e0:
    MOV ECX,dword ptr [EBP + -0x68]
loader_005605e3:
    PUSH EAX
loader_005605e4:
    CALL loaderFindNextBlock
loader_005605e9:
    MOV dword ptr [EBP + -0x68],EAX
loader_005605ec:
    TEST EAX,EAX
loader_005605ee:
    JZ loader_005616d7
loader_005605f4:
    XOR EAX,EAX
loader_005605f6:
    MOV EDX,dword ptr [EBP + -0x40]
loader_005605f9:
    LEA ECX,[EDX + 0x1bc]
loader_005605ff:
    MOV dword ptr [EBP + -0x50],EAX
loader_00560602:
    MOV dword ptr [EBP + -0x70],ECX
loader_00560605:
    MOV EAX,dword ptr [EBP + -0x50]
loader_00560608:
    MOV ECX,dword ptr [EBP + -0x68]
loader_0056060b:
    PUSH EAX
loader_0056060c:
    CALL loaderGetBlock
loader_00560611:
    MOV dword ptr [EBP + -0x3c],EAX
loader_00560614:
    TEST EAX,EAX
loader_00560616:
    JZ loader_005609d7
loader_0056061c:
    PUSH offset loaderText009bc520
loader_00560621:
    MOV ECX,EAX
loader_00560623:
    PUSH offset loaderText009bd4a4
loader_00560628:
    CALL loaderBlockString
loader_0056062d:
    MOV dword ptr [EBP + -0x44],EAX
loader_00560630:
    LEA EAX,[EBP - 0x8c]
loader_00560636:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_0056063c:
    MOV EDX,0x0
loader_00560641:
    MOV dword ptr [EBP - 0x140],EAX
loader_00560647:
    MOV dword ptr [EBP - 0x84],EDX
loader_0056064d:
    MOV dword ptr [EBP - 0x88],EDX
loader_00560653:
    MOV dword ptr [EBP - 0x8c],EDX
loader_00560659:
    MOV dword ptr [EBP + -0x80],ECX
loader_0056065c:
    MOV dword ptr [EBP + -0x4],0x4
loader_00560663:
    MOV EAX,dword ptr [EBP + -0x44]
loader_00560666:
    TEST EAX,EAX
loader_00560668:
    JZ loader_005606e3
loader_0056066e:
    MOV EDI,EAX
loader_00560670:
    XOR EAX,EAX
loader_00560672:
    MOV DH,byte ptr [EDI]
loader_00560674:
    MOV ECX,EDI
loader_00560676:
    TEST DH,DH
loader_00560678:
    JZ loader_00560682
loader_0056067a:
    INC ECX
loader_0056067b:
    INC EAX
loader_0056067c:
    MOV DL,byte ptr [ECX]
loader_0056067e:
    TEST DL,DL
loader_00560680:
    JNZ loader_0056067a
loader_00560682:
    MOV ESI,EAX
loader_00560684:
    INC ESI
loader_00560685:
    CMP ESI,dword ptr [EBP - 0x8c]
loader_0056068b:
    JG loader_0056069b
loader_0056068d:
    MOV dword ptr [EBP - 0x88],ESI
loader_00560693:
    MOV EBX,dword ptr [EBP - 0x84]
loader_00560699:
    JMP loader_005606d5
loader_0056069b:
    MOV ECX,dword ptr [EBP + -0x80]
loader_0056069e:
    MOV EDX,dword ptr [ECX]
loader_005606a0:
    MOV dword ptr [EBP + -0x60],ECX
loader_005606a3:
    PUSH ESI
loader_005606a4:
    PUSH dword ptr [EBP - 0x84]
loader_005606aa:
    CALL dword ptr [EDX + 0x20]
loader_005606ad:
    MOV EBX,EAX
loader_005606af:
    MOV ECX,dword ptr [EBP + -0x60]
loader_005606b2:
    MOV EDX,dword ptr [ECX]
loader_005606b4:
    PUSH EBX
loader_005606b5:
    CALL dword ptr [EDX + 0x8]
loader_005606b8:
    TEST EBX,EBX
loader_005606ba:
    JZ loader_005606e3
loader_005606c0:
    MOV dword ptr [EBP - 0x88],ESI
loader_005606c6:
    SHR EAX,0x0
loader_005606c9:
    MOV dword ptr [EBP - 0x8c],EAX
loader_005606cf:
    MOV dword ptr [EBP - 0x84],EBX
loader_005606d5:
    PUSH ESI
loader_005606d6:
    MOV EDX,dword ptr [EBP + -0x44]
loader_005606d9:
    PUSH EDX
loader_005606da:
    PUSH EBX
loader_005606db:
    CALL loaderCopyBytes
loader_005606e0:
    ADD ESP,0xc
loader_005606e3:
    MOV dword ptr [EBP + -0x4],0x5
loader_005606ea:
    PUSH 0x0
loader_005606ec:
    MOV ECX,dword ptr [EBP + -0x3c]
loader_005606ef:
    PUSH offset loaderText009c7fd0
loader_005606f4:
    CALL loaderBlockReal
loader_005606f9:
    FSTP dword ptr [EBP + -0x48]
loader_005606fc:
    XOR EAX,EAX
loader_005606fe:
    LEA EBX,[EBP - 0x12c]
loader_00560704:
    LEA EDX,[EBP - 0x120]
loader_0056070a:
    MOV dword ptr [EBP - 0x120],EAX
loader_00560710:
    MOV ECX,dword ptr [EBP + -0x3c]
loader_00560713:
    MOV dword ptr [EBP - 0x11c],EAX
loader_00560719:
    MOV dword ptr [EBP - 0x118],EAX
loader_0056071f:
    PUSH EDX
loader_00560720:
    PUSH offset loaderText009cdc48
loader_00560725:
    PUSH EBX
loader_00560726:
    CALL loaderBlockPoint3
loader_0056072b:
    FLD dword ptr [EBP - 0x12c]
loader_00560731:
    MOV EAX,dword ptr [EBP + -0x40]
loader_00560734:
    MOV EDX,0xffffffff
loader_00560739:
    FSUB dword ptr [EAX + 0xa40]
loader_0056073f:
    MOV EBX,dword ptr [EBP - 0x84]
loader_00560745:
    TEST EBX,EBX
loader_00560747:
    FLD dword ptr [EBP - 0x128]
loader_0056074d:
    FSUB dword ptr [EAX + 0xa44]
loader_00560753:
    FLD dword ptr [EBP - 0x124]
loader_00560759:
    FSUB dword ptr [EAX + 0xa48]
loader_0056075f:
    FXCH ST(2)
loader_00560761:
    FSTP dword ptr [EBP - 0x138]
loader_00560767:
    FSTP dword ptr [EBP - 0x134]
loader_0056076d:
    FSTP dword ptr [EBP - 0x130]
loader_00560773:
    MOV dword ptr [EBP + -0x3c],EDX
loader_00560776:
    JZ loader_005609cd
loader_0056077c:
    CMP dword ptr [EBP - 0x88],0x0
loader_00560783:
    JLE loader_005609cd
loader_00560789:
    MOV EDI,EBX
loader_0056078b:
    MOV ESI,offset loaderText009bc520
loader_00560790:
    MOV DL,byte ptr [EDI]
loader_00560792:
    CMP DL,byte ptr [ESI]
loader_00560794:
    JNZ loader_005607b0
loader_00560796:
    OR DL,DL
loader_00560798:
    JZ loader_005607ac
loader_0056079a:
    MOV DL,byte ptr [EDI + 0x1]
loader_0056079d:
    CMP DL,byte ptr [ESI + 0x1]
loader_005607a0:
    JNZ loader_005607b0
loader_005607a2:
    ADD EDI,0x2
loader_005607a5:
    ADD ESI,0x2
loader_005607a8:
    OR DL,DL
loader_005607aa:
    JNZ loader_00560790
loader_005607ac:
    XOR EAX,EAX
loader_005607ae:
    JMP loader_005607b5
loader_005607b0:
    SBB EAX,EAX
loader_005607b2:
    OR EAX,0x1
loader_005607b5:
    TEST EAX,EAX
loader_005607b7:
    JZ loader_0056084b
loader_005607bd:
    XOR ECX,ECX
loader_005607bf:
    MOV EAX,dword ptr [EBP + -0x40]
loader_005607c2:
    MOV EDX,dword ptr [EAX + 0x1c0]
loader_005607c8:
    MOV dword ptr [EBP + -0x44],EDX
loader_005607cb:
    TEST EDX,EDX
loader_005607cd:
    JLE loader_0056084b
loader_005607cf:
    MOV EAX,dword ptr [EBP - 0x88]
loader_005607d5:
    MOV EDX,dword ptr [EBP + -0x40]
loader_005607d8:
    MOV ESI,dword ptr [EDX + 0x1c4]
loader_005607de:
    MOV dword ptr [EBP + -0x38],EAX
loader_005607e1:
    MOV dword ptr [EBP + -0x60],ESI
loader_005607e4:
    LEA ESI,[ECX + ECX*0x1]
loader_005607e7:
    ADD ESI,ESI
loader_005607e9:
    ADD ESI,ESI
loader_005607eb:
    ADD ESI,ESI
loader_005607ed:
    ADD ESI,ESI
loader_005607ef:
    ADD ESI,ESI
loader_005607f1:
    ADD ESI,dword ptr [EBP + -0x60]
loader_005607f4:
    TEST EBX,EBX
loader_005607f6:
    JZ loader_00560988
loader_005607fc:
    MOV EAX,dword ptr [EBP + -0x38]
loader_005607ff:
    TEST EAX,EAX
loader_00560801:
    JLE loader_00560988
loader_00560807:
    MOV EDI,EBX
loader_00560809:
    MOV DL,byte ptr [EDI]
loader_0056080b:
    CMP DL,byte ptr [ESI]
loader_0056080d:
    JNZ loader_00560829
loader_0056080f:
    OR DL,DL
loader_00560811:
    JZ loader_00560825
loader_00560813:
    MOV DL,byte ptr [EDI + 0x1]
loader_00560816:
    CMP DL,byte ptr [ESI + 0x1]
loader_00560819:
    JNZ loader_00560829
loader_0056081b:
    ADD EDI,0x2
loader_0056081e:
    ADD ESI,0x2
loader_00560821:
    OR DL,DL
loader_00560823:
    JNZ loader_00560809
loader_00560825:
    XOR EAX,EAX
loader_00560827:
    JMP loader_0056082e
loader_00560829:
    SBB EAX,EAX
loader_0056082b:
    OR EAX,0x1
loader_0056082e:
    TEST EAX,EAX
loader_00560830:
    JZ loader_0056083c
loader_00560832:
    INC ECX
loader_00560833:
    MOV EAX,dword ptr [EBP + -0x44]
loader_00560836:
    CMP ECX,EAX
loader_00560838:
    JL loader_005607e4
loader_0056083a:
    JMP loader_0056083f
loader_0056083c:
    MOV dword ptr [EBP + -0x3c],ECX
loader_0056083f:
    MOV EAX,dword ptr [EBP + -0x3c]
loader_00560842:
    CMP EAX,-0x1
loader_00560845:
    JNZ loader_005608f7
loader_0056084b:
    FLD dword ptr [EBP + -0x48]
loader_0056084e:
    FCOMP dword ptr [loaderConstant008fc9d4]
loader_00560854:
    FNSTSW AX
loader_00560856:
    SAHF
loader_00560857:
    JZ loader_00560953
loader_0056085d:
    MOV EAX,dword ptr [EBP + -0x40]
loader_00560860:
    MOV EBX,dword ptr [EAX + 0x1c0]
loader_00560866:
    MOV EAX,dword ptr [EAX + 0x1bc]
loader_0056086c:
    MOV dword ptr [EBP + -0x3c],EBX
loader_0056086f:
    LEA EBX,[EBX + 0x1]
loader_00560872:
    CMP EBX,EAX
loader_00560874:
    JG loader_00560881
loader_00560876:
    MOV EAX,dword ptr [EBP + -0x40]
loader_00560879:
    MOV dword ptr [EAX + 0x1c0],EBX
loader_0056087f:
    JMP loader_005608f7
loader_00560881:
    JLE loader_0056089e
loader_00560883:
    ADD EBX,0x7
loader_00560886:
    MOV EAX,0x80000001
loader_0056088b:
    IMUL EBX
loader_0056088d:
    ADD EDX,EBX
loader_0056088f:
    SAR EDX,0x2
loader_00560892:
    SAR EBX,0x1f
loader_00560895:
    SUB EDX,EBX
loader_00560897:
    ADD EDX,EDX
loader_00560899:
    ADD EDX,EDX
loader_0056089b:
    LEA EBX,[EDX + EDX*0x1]
loader_0056089e:
    MOV EAX,dword ptr [EBP + -0x40]
loader_005608a1:
    MOV ESI,dword ptr [EAX + 0x1c8]
loader_005608a7:
    ADD EBX,EBX
loader_005608a9:
    ADD EBX,EBX
loader_005608ab:
    ADD EBX,EBX
loader_005608ad:
    ADD EBX,EBX
loader_005608af:
    ADD EBX,EBX
loader_005608b1:
    ADD EBX,EBX
loader_005608b3:
    MOV EDX,dword ptr [ESI]
loader_005608b5:
    PUSH EBX
loader_005608b6:
    MOV ECX,ESI
loader_005608b8:
    PUSH dword ptr [EAX + 0x1c4]
loader_005608be:
    CALL dword ptr [EDX + 0x20]
loader_005608c1:
    MOV EBX,EAX
loader_005608c3:
    MOV EDX,dword ptr [ESI]
loader_005608c5:
    MOV ECX,ESI
loader_005608c7:
    PUSH EBX
loader_005608c8:
    CALL dword ptr [EDX + 0x8]
loader_005608cb:
    TEST EBX,EBX
loader_005608cd:
    JZ loader_00560999
loader_005608d3:
    SHR EAX,0x6
loader_005608d6:
    MOV EDX,dword ptr [EBP + -0x40]
loader_005608d9:
    MOV dword ptr [EDX + 0x1bc],EAX
loader_005608df:
    MOV EAX,dword ptr [EDX + 0x1c0]
loader_005608e5:
    MOV dword ptr [EDX + 0x1c4],EBX
loader_005608eb:
    LEA EBX,[EAX + 0x1]
loader_005608ee:
    MOV dword ptr [EBP + -0x3c],EAX
loader_005608f1:
    MOV dword ptr [EDX + 0x1c0],EBX
loader_005608f7:
    ADD ESP,-0xc
loader_005608fa:
    MOV EAX,dword ptr [EBP + -0x3c]
loader_005608fd:
    LEA EDX,[EBP - 0x138]
loader_00560903:
    MOV dword ptr [ESP],EAX
loader_00560906:
    MOV ECX,dword ptr [EBP + -0x40]
loader_00560909:
    FLD dword ptr [EBP + -0x48]
loader_0056090c:
    FSTP dword ptr [ESP + 0x4]
loader_00560910:
    MOV dword ptr [ESP + 0x8],EDX
loader_00560914:
    CALL SetPhysicalBodyData
loader_00560919:
    MOV EDX,dword ptr [EBP + -0x3c]
loader_0056091c:
    ADD EDX,EDX
loader_0056091e:
    ADD EDX,EDX
loader_00560920:
    ADD EDX,EDX
loader_00560922:
    ADD EDX,EDX
loader_00560924:
    ADD EDX,EDX
loader_00560926:
    ADD EDX,EDX
loader_00560928:
    MOV EAX,dword ptr [EBP + -0x40]
loader_0056092b:
    MOV EDI,dword ptr [EBP - 0x84]
loader_00560931:
    ADD EDX,dword ptr [EAX + 0x1c4]
loader_00560937:
    TEST EDI,EDI
loader_00560939:
    MOV dword ptr [EBP + -0x3c],EDX
loader_0056093c:
    JZ loader_00560992
loader_0056093e:
    CMP dword ptr [EBP - 0x88],0x0
loader_00560945:
    JLE loader_00560992
loader_00560947:
    MOV ESI,EDX
loader_00560949:
    MOV DL,byte ptr [EDI]
loader_0056094b:
    INC EDI
loader_0056094c:
    MOV byte ptr [ESI],DL
loader_0056094e:
    INC ESI
loader_0056094f:
    TEST DL,DL
loader_00560951:
    JNZ loader_00560949
loader_00560953:
    LEA EAX,[EBP - 0x8c]
loader_00560959:
    MOV dword ptr [EBP - 0xe8],EAX
loader_0056095f:
    MOV dword ptr [EBP + -0x4],0x6
loader_00560966:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_0056096d:
    MOV EAX,dword ptr [EBP - 0x84]
loader_00560973:
    TEST EAX,EAX
loader_00560975:
    JZ loader_00560980
loader_00560977:
    MOV ECX,dword ptr [EBP + -0x80]
loader_0056097a:
    MOV EDX,dword ptr [ECX]
loader_0056097c:
    PUSH EAX
loader_0056097d:
    CALL dword ptr [EDX + 0x24]
loader_00560980:
    INC dword ptr [EBP + -0x50]
loader_00560983:
    JMP loader_00560605
loader_00560988:
    MOV EDI,offset loaderText009bc520
loader_0056098d:
    JMP loader_00560809
loader_00560992:
    MOV EDI,offset loaderText009bc520
loader_00560997:
    JMP loader_00560947
loader_00560999:
    MOV EAX,dword ptr [EBP + -0x40]
loader_0056099c:
    LEA ECX,[EAX + 0x1c4]
loader_005609a2:
    LEA EBX,[EAX + 0x1c0]
loader_005609a8:
    PUSH 0x8
loader_005609aa:
    MOV EDX,dword ptr [EBP + -0x70]
loader_005609ad:
    PUSH 0x0
loader_005609af:
    PUSH 0x40
loader_005609b1:
    PUSH 0x1
loader_005609b3:
    PUSH dword ptr [EAX + 0x1c0]
loader_005609b9:
    PUSH dword ptr [EAX + 0x1c8]
loader_005609bf:
    PUSH EBX
loader_005609c0:
    CALL loaderInsertArray
loader_005609c5:
    MOV dword ptr [EBP + -0x3c],EAX
loader_005609c8:
    JMP loader_005608f7
loader_005609cd:
    MOV EDI,offset loaderText009bc520
loader_005609d2:
    JMP loader_0056078b
loader_005609d7:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV EAX,[EDX]
    POP EDX
loader_005609dc:
    TEST EAX,EAX
loader_005609de:
    MOV dword ptr [EBP + -0x70],EAX
loader_005609e1:
    JZ loader_0056168e
loader_005609e7:
    MOV ECX,EAX
loader_005609e9:
    CALL loaderResetBlock
loader_005609ee:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009a10e8]
    MOV EBX,dword ptr [EAX]
    POP EAX
loader_005609f4:
    MOV ECX,dword ptr [EBP + 0x8]
loader_005609f7:
    PUSH offset loaderText009c1ad8
loader_005609fc:
    CALL loaderFindName
loader_00560a01:
    PUSH -0x1
loader_00560a03:
    MOV ECX,dword ptr [EBP + 0x8]
loader_00560a06:
    PUSH EAX
loader_00560a07:
    CALL loaderFindNextBlock
loader_00560a0c:
    MOV dword ptr [EBP + -0x68],EAX
loader_00560a0f:
    TEST EAX,EAX
loader_00560a11:
    JZ loader_00561686
loader_00560a17:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV EAX,[EDX]
    POP EDX
loader_00560a1c:
    TEST EAX,EAX
loader_00560a1e:
    MOV dword ptr [EBP + -0x70],EAX
loader_00560a21:
    JZ loader_0056163d
loader_00560a27:
    MOV ECX,EAX
loader_00560a29:
    CALL loaderResetBlock
loader_00560a2e:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009a10e8]
    MOV ESI,dword ptr [EAX]
    POP EAX
loader_00560a34:
    MOV ECX,dword ptr [EBP + -0x68]
loader_00560a37:
    PUSH offset loaderText009d9528
loader_00560a3c:
    CALL loaderFindName
loader_00560a41:
    PUSH -0x1
loader_00560a43:
    MOV ECX,dword ptr [EBP + -0x68]
loader_00560a46:
    PUSH EAX
loader_00560a47:
    CALL loaderFindNextBlock
loader_00560a4c:
    MOV EBX,EAX
loader_00560a4e:
    TEST EBX,EBX
loader_00560a50:
    JZ loader_00561636
loader_00560a56:
    XOR EDI,EDI
loader_00560a58:
    MOV ESI,EBX
loader_00560a5b:
    PUSH ECX
    PUSH EDX
    PUSH EAX
    MOV ECX,EBX
    CALL loaderParameterCount
    CMP EAX,0
    POP EAX
    POP EDX
    POP ECX
loader_00560a5f:
    JLE loader_00560aa2
loader_00560a61:
    MOV EDX,dword ptr [EBP + -0x40]
loader_00560a64:
    LEA EDX,[EDX + 0x1dc]
loader_00560a6a:
    MOV dword ptr [EBP + -0x68],EDX
loader_00560a6d:
    LEA EDX,[EBP - 0x2b0]
loader_00560a73:
    MOV ECX,EBX
loader_00560a75:
    PUSH EDI
loader_00560a76:
    PUSH EDX
loader_00560a77:
    CALL loaderBlockIPoint2
loader_00560a7c:
    PUSH dword ptr [EBP - 0x2ac]
loader_00560a82:
    LEA ECX,[EBP - 0x2bc]
loader_00560a88:
    PUSH dword ptr [EBP - 0x2b0]
loader_00560a8e:
    CALL SortPhysicalBodyConstraint
loader_00560a93:
    PUSH EAX
loader_00560a94:
    MOV ECX,dword ptr [EBP + -0x68]
loader_00560a97:
    CALL InsertPhysicalBodyConstraint
loader_00560a9c:
    INC EDI
loader_00560a9d:
    PUSH ECX
    PUSH EDX
    PUSH EAX
    MOV ECX,ESI
    CALL loaderParameterCount
    CMP EDI,EAX
    POP EAX
    POP EDX
    POP ECX
loader_00560aa0:
    JL loader_00560a6d
loader_00560aa2:
    XOR EAX,EAX
loader_00560aa4:
    MOV dword ptr [EBP + -0x70],EAX
loader_00560aa7:
    MOV EAX,dword ptr [EBP + -0x70]
loader_00560aaa:
    MOV ECX,dword ptr [EBP + -0x6c]
loader_00560aad:
    PUSH EAX
loader_00560aae:
    CALL loaderGetBlock
loader_00560ab3:
    MOV dword ptr [EBP + -0x3c],EAX
loader_00560ab6:
    TEST EAX,EAX
loader_00560ab8:
    JZ loader_0056187d
loader_00560abe:
    MOV EAX,dword ptr [EBP + -0x40]
loader_00560ac1:
    MOV EDX,dword ptr [EAX + 0x228]
loader_00560ac7:
    MOV ECX,dword ptr [EBP + -0x3c]
loader_00560aca:
    MOV dword ptr [EBP + -0x60],EDX
loader_00560acd:
    PUSH 0x0
loader_00560acf:
    PUSH offset loaderText009d956c
loader_00560ad4:
    CALL loaderBlockString
loader_00560ad9:
    MOV dword ptr [EBP + -0x50],EAX
loader_00560adc:
    LEA EAX,[EBP - 0x9c]
loader_00560ae2:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00560ae8:
    MOV EDX,0x0
loader_00560aed:
    MOV dword ptr [EBP - 0x1d8],EAX
loader_00560af3:
    MOV dword ptr [EBP - 0x94],EDX
loader_00560af9:
    MOV dword ptr [EBP - 0x98],EDX
loader_00560aff:
    MOV dword ptr [EBP - 0x9c],EDX
loader_00560b05:
    MOV dword ptr [EBP - 0x90],ECX
loader_00560b0b:
    MOV dword ptr [EBP + -0x4],0x9
loader_00560b12:
    MOV EAX,dword ptr [EBP + -0x50]
loader_00560b15:
    TEST EAX,EAX
loader_00560b17:
    JZ loader_00560b95
loader_00560b1d:
    MOV EDI,EAX
loader_00560b1f:
    XOR EAX,EAX
loader_00560b21:
    MOV DH,byte ptr [EDI]
loader_00560b23:
    MOV ECX,EDI
loader_00560b25:
    TEST DH,DH
loader_00560b27:
    JZ loader_00560b31
loader_00560b29:
    INC ECX
loader_00560b2a:
    INC EAX
loader_00560b2b:
    MOV DL,byte ptr [ECX]
loader_00560b2d:
    TEST DL,DL
loader_00560b2f:
    JNZ loader_00560b29
loader_00560b31:
    MOV ESI,EAX
loader_00560b33:
    INC ESI
loader_00560b34:
    CMP ESI,dword ptr [EBP - 0x9c]
loader_00560b3a:
    JG loader_00560b4a
loader_00560b3c:
    MOV dword ptr [EBP - 0x98],ESI
loader_00560b42:
    MOV EBX,dword ptr [EBP - 0x94]
loader_00560b48:
    JMP loader_00560b87
loader_00560b4a:
    MOV ECX,dword ptr [EBP - 0x90]
loader_00560b50:
    MOV EDX,dword ptr [ECX]
loader_00560b52:
    MOV dword ptr [EBP + -0x68],ECX
loader_00560b55:
    PUSH ESI
loader_00560b56:
    PUSH dword ptr [EBP - 0x94]
loader_00560b5c:
    CALL dword ptr [EDX + 0x20]
loader_00560b5f:
    MOV EBX,EAX
loader_00560b61:
    MOV ECX,dword ptr [EBP + -0x68]
loader_00560b64:
    MOV EDX,dword ptr [ECX]
loader_00560b66:
    PUSH EBX
loader_00560b67:
    CALL dword ptr [EDX + 0x8]
loader_00560b6a:
    TEST EBX,EBX
loader_00560b6c:
    JZ loader_00560b95
loader_00560b72:
    MOV dword ptr [EBP - 0x98],ESI
loader_00560b78:
    SHR EAX,0x0
loader_00560b7b:
    MOV dword ptr [EBP - 0x9c],EAX
loader_00560b81:
    MOV dword ptr [EBP - 0x94],EBX
loader_00560b87:
    PUSH ESI
loader_00560b88:
    MOV EDX,dword ptr [EBP + -0x50]
loader_00560b8b:
    PUSH EDX
loader_00560b8c:
    PUSH EBX
loader_00560b8d:
    CALL loaderCopyBytes
loader_00560b92:
    ADD ESP,0xc
loader_00560b95:
    MOV dword ptr [EBP + -0x4],0xa
loader_00560b9c:
    MOV ECX,dword ptr [EBP - 0x94]
loader_00560ba2:
    TEST ECX,ECX
loader_00560ba4:
    JZ loader_0056162c
loader_00560baa:
    CMP dword ptr [EBP - 0x98],0x0
loader_00560bb1:
    JLE loader_0056162c
loader_00560bb7:
    MOV EDI,ECX
loader_00560bb9:
    MOV ESI,offset loaderText009bc520
loader_00560bbe:
    MOV DL,byte ptr [EDI]
loader_00560bc0:
    CMP DL,byte ptr [ESI]
loader_00560bc2:
    JNZ loader_00560bde
loader_00560bc4:
    OR DL,DL
loader_00560bc6:
    JZ loader_00560bda
loader_00560bc8:
    MOV DL,byte ptr [EDI + 0x1]
loader_00560bcb:
    CMP DL,byte ptr [ESI + 0x1]
loader_00560bce:
    JNZ loader_00560bde
loader_00560bd0:
    ADD EDI,0x2
loader_00560bd3:
    ADD ESI,0x2
loader_00560bd6:
    OR DL,DL
loader_00560bd8:
    JNZ loader_00560bbe
loader_00560bda:
    XOR EAX,EAX
loader_00560bdc:
    JMP loader_00560be3
loader_00560bde:
    SBB EAX,EAX
loader_00560be0:
    OR EAX,0x1
loader_00560be3:
    TEST EAX,EAX
loader_00560be5:
    JZ loader_00560c04
loader_00560be7:
    TEST ECX,ECX
loader_00560be9:
    JZ loader_00561622
loader_00560bef:
    CMP dword ptr [EBP - 0x98],0x0
loader_00560bf6:
    JLE loader_00561622
loader_00560bfc:
    CALL loaderFindMaterial
loader_00560c01:
    MOV dword ptr [EBP + -0x60],EAX
loader_00560c04:
    MOV dword ptr [EBP - 0x14c],0x3f800000
loader_00560c0e:
    XOR EAX,EAX
loader_00560c10:
    LEA EBX,[EBP - 0x158]
loader_00560c16:
    MOV dword ptr [EBP - 0x148],EAX
loader_00560c1c:
    LEA EDX,[EBP - 0x14c]
loader_00560c22:
    MOV ECX,dword ptr [EBP + -0x3c]
loader_00560c25:
    MOV dword ptr [EBP - 0x144],EAX
loader_00560c2b:
    PUSH EDX
loader_00560c2c:
    PUSH offset loaderText009d953c
loader_00560c31:
    PUSH EBX
loader_00560c32:
    CALL loaderBlockPoint3
loader_00560c37:
    MOV EAX,dword ptr [EBP - 0x158]
loader_00560c3d:
    XOR ESI,ESI
loader_00560c3f:
    LEA ECX,[EBP - 0x170]
loader_00560c45:
    MOV dword ptr [EBP - 0xe4],EAX
loader_00560c4b:
    MOV EDX,dword ptr [EBP - 0x154]
loader_00560c51:
    MOV EBX,dword ptr [EBP - 0x150]
loader_00560c57:
    MOV dword ptr [EBP - 0xe0],EDX
loader_00560c5d:
    LEA EDI,[EBP - 0x164]
loader_00560c63:
    MOV dword ptr [EBP - 0xdc],EBX
loader_00560c69:
    MOV dword ptr [EBP - 0x164],ESI
loader_00560c6f:
    MOV dword ptr [EBP - 0x160],0x3f800000
loader_00560c79:
    MOV dword ptr [EBP - 0x15c],ESI
loader_00560c7f:
    PUSH EDI
loader_00560c80:
    PUSH offset loaderText009d9544
loader_00560c85:
    PUSH ECX
loader_00560c86:
    MOV ECX,dword ptr [EBP + -0x3c]
loader_00560c89:
    CALL loaderBlockPoint3
loader_00560c8e:
    MOV EAX,dword ptr [EBP - 0x170]
loader_00560c94:
    MOV EDX,dword ptr [EBP - 0x16c]
loader_00560c9a:
    MOV EBX,dword ptr [EBP - 0x168]
loader_00560ca0:
    MOV dword ptr [EBP - 0xd8],EAX
loader_00560ca6:
    XOR ESI,ESI
loader_00560ca8:
    LEA ECX,[EBP - 0x188]
loader_00560cae:
    MOV dword ptr [EBP - 0xd4],EDX
loader_00560cb4:
    LEA EDI,[EBP - 0x17c]
loader_00560cba:
    MOV dword ptr [EBP - 0xd0],EBX
loader_00560cc0:
    MOV dword ptr [EBP - 0x17c],ESI
loader_00560cc6:
    MOV dword ptr [EBP - 0x178],ESI
loader_00560ccc:
    MOV dword ptr [EBP - 0x174],0x3f800000
loader_00560cd6:
    PUSH EDI
loader_00560cd7:
    PUSH offset loaderText009d954c
loader_00560cdc:
    PUSH ECX
loader_00560cdd:
    MOV ECX,dword ptr [EBP + -0x3c]
loader_00560ce0:
    CALL loaderBlockPoint3
loader_00560ce5:
    MOV EAX,dword ptr [EBP - 0x188]
loader_00560ceb:
    MOV EDX,dword ptr [EBP - 0x184]
loader_00560cf1:
    MOV EBX,dword ptr [EBP - 0x180]
loader_00560cf7:
    MOV dword ptr [EBP - 0xcc],EAX
loader_00560cfd:
    XOR ESI,ESI
loader_00560cff:
    LEA ECX,[EBP - 0x1a0]
loader_00560d05:
    MOV dword ptr [EBP - 0xc8],EDX
loader_00560d0b:
    LEA EDI,[EBP - 0x194]
loader_00560d11:
    MOV dword ptr [EBP - 0xc4],EBX
loader_00560d17:
    MOV dword ptr [EBP - 0x194],ESI
loader_00560d1d:
    MOV dword ptr [EBP - 0x190],ESI
loader_00560d23:
    MOV dword ptr [EBP - 0x18c],ESI
loader_00560d29:
    PUSH EDI
loader_00560d2a:
    PUSH offset loaderText009cdc48
loader_00560d2f:
    PUSH ECX
loader_00560d30:
    MOV ECX,dword ptr [EBP + -0x3c]
loader_00560d33:
    CALL loaderBlockPoint3
loader_00560d38:
    FLD dword ptr [EBP - 0x1a0]
loader_00560d3e:
    MOV EAX,dword ptr [EBP + -0x40]
loader_00560d41:
    MOV EDI,dword ptr [EBP + -0x64]
loader_00560d44:
    FSUB dword ptr [EAX + 0xa40]
loader_00560d4a:
    FST dword ptr [EBP + -0x48]
loader_00560d4d:
    FLD dword ptr [EBP - 0x19c]
loader_00560d53:
    FSUB dword ptr [EAX + 0xa44]
loader_00560d59:
    FST dword ptr [EBP + -0x4c]
loader_00560d5c:
    FLD dword ptr [EBP - 0x198]
loader_00560d62:
    FSUB dword ptr [EAX + 0xa48]
loader_00560d68:
    FST dword ptr [EBP + -0x54]
loader_00560d6b:
    FXCH ST(2)
loader_00560d6d:
    FSTP dword ptr [EBP - 0x114]
loader_00560d73:
    FSTP dword ptr [EBP - 0x110]
loader_00560d79:
    FSTP dword ptr [EBP - 0x10c]
loader_00560d7f:
    MOV EDX,dword ptr [EBP - 0x114]
loader_00560d85:
    MOV EBX,dword ptr [EBP - 0x110]
loader_00560d8b:
    MOV dword ptr [EBP - 0xc0],EDX
loader_00560d91:
    MOV ESI,dword ptr [EBP - 0x10c]
loader_00560d97:
    MOV dword ptr [EBP - 0xbc],EBX
loader_00560d9d:
    MOV dword ptr [EBP - 0xb8],ESI
loader_00560da3:
    FLD dword ptr [EDI + 0x50]
loader_00560da6:
    FLD dword ptr [EDI + 0x40]
loader_00560da9:
    FMUL st(0), ST(1)
loader_00560dab:
    FST dword ptr [EBP + -0x58]
loader_00560dae:
    FLD dword ptr [EDI + 0x44]
loader_00560db1:
    FLD ST(0)
loader_00560db3:
    FMUL dword ptr [EDI + 0x54]
loader_00560db6:
    FST dword ptr [EBP + -0x5c]
loader_00560db9:
    FLD dword ptr [EDI + 0x4c]
loader_00560dbc:
    FLD ST(0)
loader_00560dbe:
    FMUL dword ptr [EDI + 0x5c]
loader_00560dc1:
    FST dword ptr [EBP + -0x34]
loader_00560dc4:
    FLD dword ptr [EDI + 0x60]
loader_00560dc7:
    FMULP ST(5), ST(0)
loader_00560dc9:
    FLD dword ptr [EDI + 0x58]
loader_00560dcc:
    FLD ST(0)
loader_00560dce:
    FMULP ST(4), ST(0)
loader_00560dd0:
    FXCH ST(3)
loader_00560dd2:
    FADDP ST(5), ST(0)
loader_00560dd4:
    FLD dword ptr [EDI + 0x48]
loader_00560dd7:
    FLD ST(0)
loader_00560dd9:
    FMULP ST(2), ST(0)
loader_00560ddb:
    FXCH ST(1)
loader_00560ddd:
    FADDP ST(5), ST(0)
loader_00560ddf:
    FMUL st(0), ST(5)
loader_00560de1:
    FMULP ST(2), ST(0)
loader_00560de3:
    FXCH ST(1)
loader_00560de5:
    FSUBP ST(3), ST(0)
loader_00560de7:
    FLD ST(1)
loader_00560de9:
    FMULP ST(1), ST(0)
loader_00560deb:
    FLD dword ptr [EDI + 0x60]
loader_00560dee:
    FMUL ST(1), ST(0)
loader_00560df0:
    FXCH ST(1)
loader_00560df2:
    FSUBP ST(3), ST(0)
loader_00560df4:
    FLD dword ptr [EDI + 0x54]
loader_00560df7:
    FLD ST(0)
loader_00560df9:
    FLD ST(5)
loader_00560dfb:
    FLD dword ptr [EDI + 0x5c]
loader_00560dfe:
    FMUL ST(2), ST(0)
loader_00560e00:
    FXCH ST(1)
loader_00560e02:
    FMUL st(0), ST(4)
loader_00560e04:
    FXCH ST(2)
loader_00560e06:
    FMUL dword ptr [EDI + 0x40]
loader_00560e09:
    FSUBP ST(6), ST(0)
loader_00560e0b:
    FLD ST(0)
loader_00560e0d:
    FMUL st(0), ST(3)
loader_00560e0f:
    FSUBP ST(2), ST(0)
loader_00560e11:
    FXCH ST(1)
loader_00560e13:
    FDIV st(0), ST(5)
loader_00560e15:
    FSTP dword ptr [EBP + -0x30]
loader_00560e18:
    FXCH ST(3)
loader_00560e1a:
    FCHS
loader_00560e1c:
    FMUL st(0), ST(2)
loader_00560e1e:
    FLD dword ptr [EDI + 0x48]
loader_00560e21:
    FMUL ST(4), ST(0)
loader_00560e23:
    FXCH ST(4)
loader_00560e25:
    FADDP ST(1), ST(0)
loader_00560e27:
    FDIV st(0), ST(4)
loader_00560e29:
    FXCH ST(3)
loader_00560e2b:
    FMUL ST(5), ST(0)
loader_00560e2d:
    FXCH ST(3)
loader_00560e2f:
    FSTP dword ptr [EBP + -0x2c]
loader_00560e32:
    FLD dword ptr [EBP + -0x5c]
loader_00560e35:
    FSUBRP ST(5), ST(0)
loader_00560e37:
    FXCH ST(3)
loader_00560e39:
    FDIV ST(4), ST(0)
loader_00560e3b:
    FXCH ST(4)
loader_00560e3d:
    FSTP dword ptr [EBP + -0x5c]
loader_00560e40:
    FLD dword ptr [EDI + 0x4c]
loader_00560e43:
    FLD ST(0)
loader_00560e45:
    FCHS
loader_00560e47:
    FMUL st(0), ST(2)
loader_00560e49:
    FLD dword ptr [EDI + 0x58]
loader_00560e4c:
    FLD ST(0)
loader_00560e4e:
    FMUL st(0), ST(6)
loader_00560e50:
    FADDP ST(2), ST(0)
loader_00560e52:
    FXCH ST(1)
loader_00560e54:
    FDIV st(0), ST(6)
loader_00560e56:
    FLD ST(1)
loader_00560e58:
    FXCH ST(1)
loader_00560e5a:
    FSTP dword ptr [EBP + -0x28]
loader_00560e5d:
    FMUL st(0), ST(4)
loader_00560e5f:
    FXCH ST(2)
loader_00560e61:
    FMUL ST(4), ST(0)
loader_00560e63:
    FLD dword ptr [EDI + 0x40]
loader_00560e66:
    FMUL ST(4), ST(0)
loader_00560e68:
    FXCH ST(3)
loader_00560e6a:
    FSUBP ST(4), ST(0)
loader_00560e6c:
    FXCH ST(3)
loader_00560e6e:
    FDIV st(0), ST(6)
loader_00560e70:
    FXCH ST(2)
loader_00560e72:
    FCHS
loader_00560e74:
    FMUL ST(5), ST(0)
loader_00560e76:
    FXCH ST(2)
loader_00560e78:
    FST dword ptr [EBP + -0x24]
loader_00560e7b:
    FXCH ST(4)
loader_00560e7d:
    FADDP ST(5), ST(0)
loader_00560e7f:
    FXCH ST(4)
loader_00560e81:
    FDIV st(0), ST(5)
loader_00560e83:
    FSTP dword ptr [EBP + -0x20]
loader_00560e86:
    FLD dword ptr [EDI + 0x50]
loader_00560e89:
    FMUL st(0), ST(4)
loader_00560e8b:
    FLD dword ptr [EBP + -0x34]
loader_00560e8e:
    FSUBRP ST(1), ST(0)
loader_00560e90:
    FDIV st(0), ST(5)
loader_00560e92:
    FST dword ptr [EBP + -0x34]
loader_00560e95:
    FXCH ST(1)
loader_00560e97:
    FMUL dword ptr [EDI + 0x5c]
loader_00560e9a:
    FLD dword ptr [EDI + 0x44]
loader_00560e9d:
    FMUL ST(5), ST(0)
loader_00560e9f:
    FXCH ST(5)
loader_00560ea1:
    FADDP ST(1), ST(0)
loader_00560ea3:
    FDIV st(0), ST(5)
loader_00560ea5:
    FXCH ST(4)
loader_00560ea7:
    FMULP ST(2), ST(0)
loader_00560ea9:
    FXCH ST(3)
loader_00560eab:
    FST dword ptr [EBP + -0x1c]
loader_00560eae:
    FLD dword ptr [EBP + -0x58]
loader_00560eb1:
    FSUBRP ST(2), ST(0)
loader_00560eb3:
    FXCH ST(4)
loader_00560eb5:
    FDIVP ST(1), ST(0)
loader_00560eb7:
    FST dword ptr [EBP + -0x58]
loader_00560eba:
    FLD dword ptr [EDI + 0x6c]
loader_00560ebd:
    FLD dword ptr [EDI + 0x68]
loader_00560ec0:
    FLD ST(1)
loader_00560ec2:
    FMULP ST(5), ST(0)
loader_00560ec4:
    FLD ST(0)
loader_00560ec6:
    FLD dword ptr [EBP + -0x28]
loader_00560ec9:
    FMUL ST(1), ST(0)
loader_00560ecb:
    FXCH ST(1)
loader_00560ecd:
    FADDP ST(6), ST(0)
loader_00560ecf:
    FXCH ST(5)
loader_00560ed1:
    FCHS
loader_00560ed3:
    FLD dword ptr [EBP + -0x30]
loader_00560ed6:
    FCHS
loader_00560ed8:
    FMUL dword ptr [EDI + 0x64]
loader_00560edb:
    FADDP ST(1), ST(0)
loader_00560edd:
    FLD ST(2)
loader_00560edf:
    FMULP ST(7), ST(0)
loader_00560ee1:
    FLD ST(1)
loader_00560ee3:
    FMULP ST(5), ST(0)
loader_00560ee5:
    FXCH ST(4)
loader_00560ee7:
    FADDP ST(6), ST(0)
loader_00560ee9:
    FXCH ST(5)
loader_00560eeb:
    FCHS
loader_00560eed:
    FXCH ST(2)
loader_00560eef:
    FMULP ST(1), ST(0)
loader_00560ef1:
    FLD dword ptr [EBP + -0x2c]
loader_00560ef4:
    FCHS
loader_00560ef6:
    FMUL dword ptr [EDI + 0x64]
loader_00560ef9:
    FADDP ST(2), ST(0)
loader_00560efb:
    FXCH ST(1)
loader_00560efd:
    FSTP dword ptr [EBP + -0x18]
loader_00560f00:
    FXCH ST(3)
loader_00560f02:
    FMUL dword ptr [EBP + -0x20]
loader_00560f05:
    FADDP ST(3), ST(0)
loader_00560f07:
    FXCH ST(2)
loader_00560f09:
    FCHS
loader_00560f0b:
    FLD dword ptr [EBP + -0x5c]
loader_00560f0e:
    FCHS
loader_00560f10:
    FMUL dword ptr [EDI + 0x64]
loader_00560f13:
    FADDP ST(1), ST(0)
loader_00560f15:
    FSTP dword ptr [EBP + -0x14]
loader_00560f18:
    FLD dword ptr [EBP - 0xdc]
loader_00560f1e:
    FLD ST(0)
loader_00560f20:
    FLD dword ptr [EBP + -0x34]
loader_00560f23:
    FMUL ST(1), ST(0)
loader_00560f25:
    FLD dword ptr [EBP - 0xe0]
loader_00560f2b:
    FLD ST(0)
loader_00560f2d:
    FMUL st(0), ST(5)
loader_00560f2f:
    FADDP ST(3), ST(0)
loader_00560f31:
    FLD dword ptr [EBP - 0xe4]
loader_00560f37:
    FLD dword ptr [EBP + -0x30]
loader_00560f3a:
    FMUL ST(1), ST(0)
loader_00560f3c:
    FXCH ST(1)
loader_00560f3e:
    FADDP ST(4), ST(0)
loader_00560f40:
    FXCH ST(3)
loader_00560f42:
    FSTP dword ptr [EBP - 0x210]
loader_00560f48:
    MOV ECX,dword ptr [EBP - 0x210]
loader_00560f4e:
    FLD dword ptr [EBP - 0xd0]
loader_00560f54:
    FMUL st(0), ST(2)
loader_00560f56:
    FLD dword ptr [EBP - 0xd4]
loader_00560f5c:
    FMUL st(0), ST(6)
loader_00560f5e:
    FADDP ST(1), ST(0)
loader_00560f60:
    FLD dword ptr [EBP - 0xd8]
loader_00560f66:
    FMUL st(0), ST(4)
loader_00560f68:
    FADDP ST(1), ST(0)
loader_00560f6a:
    FSTP dword ptr [EBP - 0x204]
loader_00560f70:
    FLD dword ptr [EBP - 0xc4]
loader_00560f76:
    FMUL st(0), ST(2)
loader_00560f78:
    FLD dword ptr [EBP - 0xc8]
loader_00560f7e:
    FMUL st(0), ST(6)
loader_00560f80:
    FADDP ST(1), ST(0)
loader_00560f82:
    FLD dword ptr [EBP - 0xcc]
loader_00560f88:
    FMUL st(0), ST(4)
loader_00560f8a:
    FADDP ST(1), ST(0)
loader_00560f8c:
    FSTP dword ptr [EBP - 0x1f8]
loader_00560f92:
    FLD dword ptr [EBP + -0x54]
loader_00560f95:
    FMUL ST(2), ST(0)
loader_00560f97:
    FXCH ST(2)
loader_00560f99:
    FADDP ST(6), ST(0)
loader_00560f9b:
    FLD dword ptr [EBP + -0x4c]
loader_00560f9e:
    FMUL ST(5), ST(0)
loader_00560fa0:
    FXCH ST(5)
loader_00560fa2:
    FADDP ST(6), ST(0)
loader_00560fa4:
    FLD dword ptr [EBP + -0x48]
loader_00560fa7:
    FMUL ST(3), ST(0)
loader_00560fa9:
    FXCH ST(3)
loader_00560fab:
    FADDP ST(6), ST(0)
loader_00560fad:
    FXCH ST(5)
loader_00560faf:
    FSTP dword ptr [EBP - 0x1ec]
loader_00560fb5:
    FLD dword ptr [EBP + -0x1c]
loader_00560fb8:
    FMUL ST(3), ST(0)
loader_00560fba:
    FLD dword ptr [EBP + -0x24]
loader_00560fbd:
    FMUL ST(6), ST(0)
loader_00560fbf:
    FXCH ST(6)
loader_00560fc1:
    FADDP ST(4), ST(0)
loader_00560fc3:
    FLD dword ptr [EBP - 0xe4]
loader_00560fc9:
    FLD dword ptr [EBP + -0x2c]
loader_00560fcc:
    FMUL ST(1), ST(0)
loader_00560fce:
    FXCH ST(1)
loader_00560fd0:
    FADDP ST(5), ST(0)
loader_00560fd2:
    FXCH ST(4)
loader_00560fd4:
    FSTP dword ptr [EBP - 0x20c]
loader_00560fda:
    MOV EAX,dword ptr [EBP - 0x20c]
loader_00560fe0:
    FLD dword ptr [EBP - 0xd0]
loader_00560fe6:
    FMUL st(0), ST(1)
loader_00560fe8:
    FLD dword ptr [EBP - 0xd4]
loader_00560fee:
    FMUL st(0), ST(7)
loader_00560ff0:
    FADDP ST(1), ST(0)
loader_00560ff2:
    FLD dword ptr [EBP - 0xd8]
loader_00560ff8:
    FMUL st(0), ST(5)
loader_00560ffa:
    FADDP ST(1), ST(0)
loader_00560ffc:
    FSTP dword ptr [EBP - 0x200]
loader_00561002:
    FLD dword ptr [EBP - 0xc4]
loader_00561008:
    FMUL st(0), ST(1)
loader_0056100a:
    FXCH ST(1)
loader_0056100c:
    FMUL st(0), ST(2)
loader_0056100e:
    FLD dword ptr [EBP - 0xc8]
loader_00561014:
    FMUL st(0), ST(7)
loader_00561016:
    FADDP ST(2), ST(0)
loader_00561018:
    FLD dword ptr [EBP - 0xcc]
loader_0056101e:
    FMUL st(0), ST(5)
loader_00561020:
    FADDP ST(2), ST(0)
loader_00561022:
    FXCH ST(1)
loader_00561024:
    FSTP dword ptr [EBP - 0x1f4]
loader_0056102a:
    FXCH ST(4)
loader_0056102c:
    FMUL ST(5), ST(0)
loader_0056102e:
    FXCH ST(2)
loader_00561030:
    FMUL ST(3), ST(0)
loader_00561032:
    FLD dword ptr [EBP + -0x18]
loader_00561035:
    FADDP ST(5), ST(0)
loader_00561037:
    FXCH ST(5)
loader_00561039:
    FADDP ST(4), ST(0)
loader_0056103b:
    FXCH ST(2)
loader_0056103d:
    FADDP ST(3), ST(0)
loader_0056103f:
    FXCH ST(2)
loader_00561041:
    FSTP dword ptr [EBP - 0x1e8]
loader_00561047:
    FLD dword ptr [EBP - 0xdc]
loader_0056104d:
    FLD dword ptr [EBP + -0x58]
loader_00561050:
    FMUL ST(1), ST(0)
loader_00561052:
    FMUL ST(2), ST(0)
loader_00561054:
    FLD dword ptr [EBP - 0xe0]
loader_0056105a:
    FLD dword ptr [EBP + -0x20]
loader_0056105d:
    FMUL ST(1), ST(0)
loader_0056105f:
    FXCH ST(1)
loader_00561061:
    FADDP ST(3), ST(0)
loader_00561063:
    FMUL ST(4), ST(0)
loader_00561065:
    FLD dword ptr [EBP - 0xe4]
loader_0056106b:
    FLD dword ptr [EBP + -0x5c]
loader_0056106e:
    FMUL ST(1), ST(0)
loader_00561070:
    FXCH ST(1)
loader_00561072:
    FADDP ST(4), ST(0)
loader_00561074:
    FMUL ST(6), ST(0)
loader_00561076:
    FXCH ST(3)
loader_00561078:
    FSTP dword ptr [EBP - 0x208]
loader_0056107e:
    FLD dword ptr [EBP - 0xd0]
loader_00561084:
    FMUL st(0), ST(2)
loader_00561086:
    FLD dword ptr [EBP - 0xd4]
loader_0056108c:
    FMUL st(0), ST(2)
loader_0056108e:
    FADDP ST(1), ST(0)
loader_00561090:
    FLD dword ptr [EBP - 0xd8]
loader_00561096:
    FMUL st(0), ST(4)
loader_00561098:
    FADDP ST(1), ST(0)
loader_0056109a:
    FSTP dword ptr [EBP - 0x1fc]
loader_005610a0:
    FLD dword ptr [EBP - 0xc4]
loader_005610a6:
    FMULP ST(2), ST(0)
loader_005610a8:
    FLD dword ptr [EBP - 0xc8]
loader_005610ae:
    FMULP ST(1), ST(0)
loader_005610b0:
    FADDP ST(1), ST(0)
loader_005610b2:
    FLD dword ptr [EBP - 0xcc]
loader_005610b8:
    FMULP ST(2), ST(0)
loader_005610ba:
    FADDP ST(1), ST(0)
loader_005610bc:
    FSTP dword ptr [EBP - 0x1f0]
loader_005610c2:
    FLD dword ptr [EBP + -0x14]
loader_005610c5:
    FADDP ST(1), ST(0)
loader_005610c7:
    FADDP ST(1), ST(0)
loader_005610c9:
    FADDP ST(1), ST(0)
loader_005610cb:
    FSTP dword ptr [EBP - 0x1e4]
loader_005610d1:
    MOV dword ptr [EBP - 0xe4],ECX
loader_005610d7:
    MOV dword ptr [EBP - 0xe0],EAX
loader_005610dd:
    MOV EAX,dword ptr [EBP - 0x208]
loader_005610e3:
    LEA ECX,[EBP - 0x2a8]
loader_005610e9:
    MOV dword ptr [EBP - 0xdc],EAX
loader_005610ef:
    MOV EAX,dword ptr [EBP - 0x204]
loader_005610f5:
    MOV dword ptr [EBP - 0xd8],EAX
loader_005610fb:
    MOV EAX,dword ptr [EBP - 0x200]
loader_00561101:
    MOV dword ptr [EBP - 0xd4],EAX
loader_00561107:
    MOV EAX,dword ptr [EBP - 0x1fc]
loader_0056110d:
    MOV dword ptr [EBP - 0xd0],EAX
loader_00561113:
    MOV EAX,dword ptr [EBP - 0x1f8]
loader_00561119:
    MOV dword ptr [EBP - 0xcc],EAX
loader_0056111f:
    MOV EAX,dword ptr [EBP - 0x1f4]
loader_00561125:
    MOV dword ptr [EBP - 0xc8],EAX
loader_0056112b:
    MOV EAX,dword ptr [EBP - 0x1f0]
loader_00561131:
    MOV dword ptr [EBP - 0xc4],EAX
loader_00561137:
    MOV EAX,dword ptr [EBP - 0x1ec]
loader_0056113d:
    MOV dword ptr [EBP - 0xc0],EAX
loader_00561143:
    MOV EAX,dword ptr [EBP - 0x1e8]
loader_00561149:
    MOV dword ptr [EBP - 0xbc],EAX
loader_0056114f:
    MOV EAX,dword ptr [EBP - 0x1e4]
loader_00561155:
    MOV dword ptr [EBP - 0xb8],EAX
loader_0056115b:
    CALL loaderInitializeElement
loader_00561160:
    XOR EAX,EAX
loader_00561162:
    LEA EBX,[EBP - 0xa8]
loader_00561168:
    LEA EDX,[EBP - 0x1ac]
loader_0056116e:
    MOV dword ptr [EBP - 0x1ac],EAX
loader_00561174:
    MOV ECX,dword ptr [EBP + -0x3c]
loader_00561177:
    MOV dword ptr [EBP - 0x1a8],EAX
loader_0056117d:
    MOV dword ptr [EBP - 0x1a4],EAX
loader_00561183:
    PUSH EDX
loader_00561184:
    PUSH offset loaderText009d9578
loader_00561189:
    PUSH EBX
loader_0056118a:
    CALL loaderBlockPoint3
loader_0056118f:
    FLD dword ptr [EBP - 0xe4]
loader_00561195:
    XOR EAX,EAX
loader_00561197:
    LEA EBX,[EBP - 0xb4]
loader_0056119d:
    FMUL dword ptr [EBP - 0xa8]
loader_005611a3:
    LEA EDX,[EBP - 0x1c4]
loader_005611a9:
    MOV ECX,dword ptr [EBP + -0x3c]
loader_005611ac:
    FADD dword ptr [EBP - 0xc0]
loader_005611b2:
    FLD dword ptr [EBP - 0xd8]
loader_005611b8:
    FMUL dword ptr [EBP - 0xa4]
loader_005611be:
    FADDP ST(1), ST(0)
loader_005611c0:
    FLD dword ptr [EBP - 0xcc]
loader_005611c6:
    FMUL dword ptr [EBP - 0xa0]
loader_005611cc:
    FADDP ST(1), ST(0)
loader_005611ce:
    FSTP dword ptr [EBP - 0x1b8]
loader_005611d4:
    FLD dword ptr [EBP - 0xe0]
loader_005611da:
    FMUL dword ptr [EBP - 0xa8]
loader_005611e0:
    FADD dword ptr [EBP - 0xbc]
loader_005611e6:
    FLD dword ptr [EBP - 0xd4]
loader_005611ec:
    FMUL dword ptr [EBP - 0xa4]
loader_005611f2:
    FADDP ST(1), ST(0)
loader_005611f4:
    FLD dword ptr [EBP - 0xc8]
loader_005611fa:
    FMUL dword ptr [EBP - 0xa0]
loader_00561200:
    FADDP ST(1), ST(0)
loader_00561202:
    FSTP dword ptr [EBP - 0x1b4]
loader_00561208:
    FLD dword ptr [EBP - 0xdc]
loader_0056120e:
    FMUL dword ptr [EBP - 0xa8]
loader_00561214:
    FADD dword ptr [EBP - 0xb8]
loader_0056121a:
    FLD dword ptr [EBP - 0xd0]
loader_00561220:
    FMUL dword ptr [EBP - 0xa4]
loader_00561226:
    FADDP ST(1), ST(0)
loader_00561228:
    FLD dword ptr [EBP - 0xc4]
loader_0056122e:
    FMUL dword ptr [EBP - 0xa0]
loader_00561234:
    FADDP ST(1), ST(0)
loader_00561236:
    FSTP dword ptr [EBP - 0x1b0]
loader_0056123c:
    MOV dword ptr [EBP - 0x1c4],EAX
loader_00561242:
    MOV dword ptr [EBP - 0x1c0],EAX
loader_00561248:
    MOV dword ptr [EBP - 0x1bc],EAX
loader_0056124e:
    PUSH EDX
loader_0056124f:
    PUSH offset loaderText009d957c
loader_00561254:
    PUSH EBX
loader_00561255:
    CALL loaderBlockPoint3
loader_0056125a:
    FLD dword ptr [EBP - 0xe4]
loader_00561260:
    MOV ECX,dword ptr [EBP + -0x3c]
loader_00561263:
    FMUL dword ptr [EBP - 0xb4]
loader_00561269:
    FADD dword ptr [EBP - 0xc0]
loader_0056126f:
    FLD dword ptr [EBP - 0xd8]
loader_00561275:
    FMUL dword ptr [EBP - 0xb0]
loader_0056127b:
    FADDP ST(1), ST(0)
loader_0056127d:
    FLD dword ptr [EBP - 0xcc]
loader_00561283:
    FMUL dword ptr [EBP - 0xac]
loader_00561289:
    FADDP ST(1), ST(0)
loader_0056128b:
    FSTP dword ptr [EBP - 0x1d0]
loader_00561291:
    FLD dword ptr [EBP - 0xe0]
loader_00561297:
    FMUL dword ptr [EBP - 0xb4]
loader_0056129d:
    FADD dword ptr [EBP - 0xbc]
loader_005612a3:
    FLD dword ptr [EBP - 0xd4]
loader_005612a9:
    FMUL dword ptr [EBP - 0xb0]
loader_005612af:
    FADDP ST(1), ST(0)
loader_005612b1:
    FLD dword ptr [EBP - 0xc8]
loader_005612b7:
    FMUL dword ptr [EBP - 0xac]
loader_005612bd:
    FADDP ST(1), ST(0)
loader_005612bf:
    FSTP dword ptr [EBP - 0x1cc]
loader_005612c5:
    FLD dword ptr [EBP - 0xdc]
loader_005612cb:
    FMUL dword ptr [EBP - 0xb4]
loader_005612d1:
    FADD dword ptr [EBP - 0xb8]
loader_005612d7:
    FLD dword ptr [EBP - 0xd0]
loader_005612dd:
    FMUL dword ptr [EBP - 0xb0]
loader_005612e3:
    FADDP ST(1), ST(0)
loader_005612e5:
    FLD dword ptr [EBP - 0xc4]
loader_005612eb:
    FMUL dword ptr [EBP - 0xac]
loader_005612f1:
    FADDP ST(1), ST(0)
loader_005612f3:
    FSTP dword ptr [EBP - 0x1c8]
loader_005612f9:
    FLD dword ptr [EBP - 0xe4]
loader_005612ff:
    FLD dword ptr [EBP - 0xe0]
loader_00561305:
    FXCH ST(1)
loader_00561307:
    FMUL st(0), ST(0)
loader_00561309:
    FXCH ST(1)
loader_0056130b:
    FMUL st(0), ST(0)
loader_0056130d:
    FLD dword ptr [EBP - 0xdc]
loader_00561313:
    FXCH ST(1)
loader_00561315:
    FADDP ST(2), ST(0)
loader_00561317:
    FMUL st(0), ST(0)
loader_00561319:
    FADDP ST(1), ST(0)
loader_0056131b:
    FSQRT
loader_0056131d:
    FSTP dword ptr [EBP + -0x4c]
loader_00561320:
    PUSH 0x0
loader_00561322:
    PUSH offset loaderText009be2e8
loader_00561327:
    CALL loaderBlockReal
loader_0056132c:
    FLD dword ptr [EBP + -0x4c]
loader_0056132f:
    FMULP ST(1), ST(0)
loader_00561331:
    MOV EDX,dword ptr [EBP - 0x1b8]
loader_00561337:
    FLD dword ptr [EBP - 0x1b8]
loader_0056133d:
    MOV ECX,dword ptr [EBP - 0x1b4]
loader_00561343:
    MOV EBX,dword ptr [EBP - 0x1b0]
loader_00561349:
    MOV dword ptr [EBP - 0x2a8],EDX
loader_0056134f:
    MOV ESI,dword ptr [EBP - 0x1d0]
loader_00561355:
    MOV EDI,dword ptr [EBP - 0x1cc]
loader_0056135b:
    FLD dword ptr [EBP - 0x1b4]
loader_00561361:
    MOV EAX,dword ptr [EBP - 0x1c8]
loader_00561367:
    FST dword ptr [EBP + -0x54]
loader_0056136a:
    MOV dword ptr [EBP - 0x2a4],ECX
loader_00561370:
    FLD dword ptr [EBP - 0x1b0]
loader_00561376:
    MOV dword ptr [EBP - 0x2a0],EBX
loader_0056137c:
    FLD dword ptr [EBP - 0x1d0]
loader_00561382:
    FST dword ptr [EBP + -0x5c]
loader_00561385:
    MOV dword ptr [EBP - 0x29c],ESI
loader_0056138b:
    FSUB st(0), ST(3)
loader_0056138d:
    FLD dword ptr [EBP - 0x1cc]
loader_00561393:
    FST dword ptr [EBP + -0x48]
loader_00561396:
    MOV dword ptr [EBP - 0x298],EDI
loader_0056139c:
    FSUBRP ST(3), ST(0)
loader_0056139e:
    FLD dword ptr [EBP - 0x1c8]
loader_005613a4:
    FLD ST(1)
loader_005613a6:
    FMUL st(0), ST(0)
loader_005613a8:
    FXCH ST(1)
loader_005613aa:
    FST dword ptr [EBP + -0x58]
loader_005613ad:
    FSUB st(0), ST(3)
loader_005613af:
    MOV dword ptr [EBP - 0x294],EAX
loader_005613b5:
    FLD ST(4)
loader_005613b7:
    FMUL st(0), ST(0)
loader_005613b9:
    FXCH ST(7)
loader_005613bb:
    FST dword ptr [EBP - 0x248]
loader_005613c1:
    FMUL st(0), ST(0)
loader_005613c3:
    FXCH ST(7)
loader_005613c5:
    FADDP ST(2), ST(0)
loader_005613c7:
    FXCH ST(6)
loader_005613c9:
    FSTP dword ptr [EBP - 0x244]
loader_005613cf:
    FLD ST(5)
loader_005613d1:
    FMUL st(0), ST(0)
loader_005613d3:
    FADDP ST(1), ST(0)
loader_005613d5:
    FLD dword ptr [loaderConstant008fc9d8]
loader_005613db:
    FCOM ST(1)
loader_005613dd:
    FNSTSW AX
loader_005613df:
    SAHF
loader_005613e0:
    JBE loader_005613e4
loader_005613e2:
    FST ST(1)
loader_005613e4:
    FSTP ST(0)
loader_005613e6:
    FST dword ptr [EBP - 0x23c]
loader_005613ec:
    FSQRT
loader_005613ee:
    FST dword ptr [EBP - 0x240]
loader_005613f4:
    FLD dword ptr [loaderConstant008fc9d4]
loader_005613fa:
    FCOM ST(1)
loader_005613fc:
    FNSTSW AX
loader_005613fe:
    SAHF
loader_005613ff:
    JZ loader_005615ef
loader_00561405:
    FSTP ST(0)
loader_00561407:
    FDIV ST(1), ST(0)
loader_00561409:
    FDIV ST(3), ST(0)
loader_0056140b:
    FXCH ST(1)
loader_0056140d:
    FST dword ptr [EBP - 0x290]
loader_00561413:
    FXCH ST(1)
loader_00561415:
    FDIVP ST(5), ST(0)
loader_00561417:
    FXCH ST(2)
loader_00561419:
    FST dword ptr [EBP - 0x28c]
loader_0056141f:
    FXCH ST(4)
loader_00561421:
    FST dword ptr [EBP - 0x288]
loader_00561427:
    FXCH ST(2)
loader_00561429:
    FXCH ST(1)
loader_0056142b:
    FXCH ST(4)
loader_0056142d:
    FLD ST(1)
loader_0056142f:
    FCHS
loader_00561431:
    FLD ST(1)
loader_00561433:
    FCHS
loader_00561435:
    FLD ST(4)
loader_00561437:
    FCHS
loader_00561439:
    FXCH ST(6)
loader_0056143b:
    FMULP ST(2), ST(0)
loader_0056143d:
    FXCH ST(6)
loader_0056143f:
    FMULP ST(5), ST(0)
loader_00561441:
    MOV EAX,dword ptr [EBP + -0x40]
loader_00561444:
    FXCH ST(5)
loader_00561446:
    FMUL dword ptr [EBP + -0x54]
loader_00561449:
    FADDP ST(5), ST(0)
loader_0056144b:
    FXCH ST(3)
loader_0056144d:
    FADDP ST(4), ST(0)
loader_0056144f:
    FXCH ST(3)
loader_00561451:
    FSTP dword ptr [EBP - 0x238]
loader_00561457:
    MOV ECX,dword ptr [EAX + 0x798]
loader_0056145d:
    TEST ECX,ECX
loader_0056145f:
    FXCH ST(2)
loader_00561461:
    FMUL dword ptr [EBP + -0x5c]
loader_00561464:
    FXCH ST(1)
loader_00561466:
    FMUL dword ptr [EBP + -0x48]
loader_00561469:
    FADDP ST(1), ST(0)
loader_0056146b:
    FXCH ST(1)
loader_0056146d:
    FMUL dword ptr [EBP + -0x58]
loader_00561470:
    FADDP ST(1), ST(0)
loader_00561472:
    FSTP dword ptr [EBP - 0x234]
loader_00561478:
    JZ loader_00561488
loader_0056147a:
    MOV EAX,dword ptr [EBP + -0x3c]
loader_0056147d:
    PUSH EAX
loader_0056147e:
    CALL LoadPhysicalFactoryDamageGroup
loader_00561483:
    MOV dword ptr [EBP + -0x50],EAX
loader_00561486:
    JMP loader_00561490
loader_00561488:
    MOV EAX,0xffffffff
loader_0056148d:
    MOV dword ptr [EBP + -0x50],EAX
loader_00561490:
    PUSH offset loaderText009bc520
loader_00561495:
    MOV ECX,dword ptr [EBP + -0x3c]
loader_00561498:
    PUSH offset loaderText009bd4a4
loader_0056149d:
    CALL loaderBlockString
loader_005614a2:
    MOV dword ptr [EBP + -0x44],EAX
loader_005614a5:
    LEA EAX,[EBP - 0x108]
loader_005614ab:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a34]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_005614b1:
    MOV EDX,0x0
loader_005614b6:
    MOV dword ptr [EBP - 0x1e0],EAX
loader_005614bc:
    MOV dword ptr [EBP - 0x100],EDX
loader_005614c2:
    MOV dword ptr [EBP - 0x104],EDX
loader_005614c8:
    MOV dword ptr [EBP - 0x108],EDX
loader_005614ce:
    MOV dword ptr [EBP - 0xfc],ECX
loader_005614d4:
    MOV dword ptr [EBP + -0x4],0xb
loader_005614db:
    MOV EAX,dword ptr [EBP + -0x44]
loader_005614de:
    TEST EAX,EAX
loader_005614e0:
    JZ loader_0056155e
loader_005614e6:
    MOV EDI,EAX
loader_005614e8:
    XOR EAX,EAX
loader_005614ea:
    MOV DH,byte ptr [EDI]
loader_005614ec:
    MOV ECX,EDI
loader_005614ee:
    TEST DH,DH
loader_005614f0:
    JZ loader_005614fa
loader_005614f2:
    INC ECX
loader_005614f3:
    INC EAX
loader_005614f4:
    MOV DL,byte ptr [ECX]
loader_005614f6:
    TEST DL,DL
loader_005614f8:
    JNZ loader_005614f2
loader_005614fa:
    MOV ESI,EAX
loader_005614fc:
    INC ESI
loader_005614fd:
    CMP ESI,dword ptr [EBP - 0x108]
loader_00561503:
    JG loader_00561513
loader_00561505:
    MOV dword ptr [EBP - 0x104],ESI
loader_0056150b:
    MOV EBX,dword ptr [EBP - 0x100]
loader_00561511:
    JMP loader_00561550
loader_00561513:
    MOV ECX,dword ptr [EBP - 0xfc]
loader_00561519:
    MOV EDX,dword ptr [ECX]
loader_0056151b:
    MOV dword ptr [EBP + -0x68],ECX
loader_0056151e:
    PUSH ESI
loader_0056151f:
    PUSH dword ptr [EBP - 0x100]
loader_00561525:
    CALL dword ptr [EDX + 0x20]
loader_00561528:
    MOV EBX,EAX
loader_0056152a:
    MOV ECX,dword ptr [EBP + -0x68]
loader_0056152d:
    MOV EDX,dword ptr [ECX]
loader_0056152f:
    PUSH EBX
loader_00561530:
    CALL dword ptr [EDX + 0x8]
loader_00561533:
    TEST EBX,EBX
loader_00561535:
    JZ loader_0056155e
loader_0056153b:
    MOV dword ptr [EBP - 0x104],ESI
loader_00561541:
    SHR EAX,0x0
loader_00561544:
    MOV dword ptr [EBP - 0x108],EAX
loader_0056154a:
    MOV dword ptr [EBP - 0x100],EBX
loader_00561550:
    PUSH ESI
loader_00561551:
    MOV EDX,dword ptr [EBP + -0x44]
loader_00561554:
    PUSH EDX
loader_00561555:
    PUSH EBX
loader_00561556:
    CALL loaderCopyBytes
loader_0056155b:
    ADD ESP,0xc
loader_0056155e:
    MOV dword ptr [EBP + -0x4],0xc
loader_00561565:
    LEA ESI,[EBP - 0x2a8]
loader_0056156b:
    LEA EBX,[EBP - 0x108]
loader_00561571:
    MOV EAX,dword ptr [EBP + -0x50]
loader_00561574:
    PUSH EAX
loader_00561575:
    MOV EDX,dword ptr [EBP + -0x60]
loader_00561578:
    MOV EDI,dword ptr [EBP + -0x64]
loader_0056157b:
    PUSH EDX
loader_0056157c:
    MOV ECX,dword ptr [EBP + -0x40]
loader_0056157f:
    PUSH EBX
loader_00561580:
    PUSH ESI
loader_00561581:
    PUSH EDI
loader_00561582:
    CALL AddPhysicalFactoryElement
loader_00561587:
    LEA EAX,[EBP - 0x108]
loader_0056158d:
    MOV dword ptr [EBP - 0xf0],EAX
loader_00561593:
    MOV dword ptr [EBP + -0x4],0xd
loader_0056159a:
    MOV dword ptr [EBP + -0x4],0xa
loader_005615a1:
    MOV EAX,dword ptr [EBP - 0x100]
loader_005615a7:
    TEST EAX,EAX
loader_005615a9:
    JZ loader_005615b7
loader_005615ab:
    MOV ECX,dword ptr [EBP - 0xfc]
loader_005615b1:
    MOV EDX,dword ptr [ECX]
loader_005615b3:
    PUSH EAX
loader_005615b4:
    CALL dword ptr [EDX + 0x24]
loader_005615b7:
    LEA EAX,[EBP - 0x9c]
loader_005615bd:
    MOV dword ptr [EBP - 0xf8],EAX
loader_005615c3:
    MOV dword ptr [EBP + -0x4],0xe
loader_005615ca:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_005615d1:
    MOV EAX,dword ptr [EBP - 0x94]
loader_005615d7:
    TEST EAX,EAX
loader_005615d9:
    JZ loader_005615e7
loader_005615db:
    MOV ECX,dword ptr [EBP - 0x90]
loader_005615e1:
    MOV EDX,dword ptr [ECX]
loader_005615e3:
    PUSH EAX
loader_005615e4:
    CALL dword ptr [EDX + 0x24]
loader_005615e7:
    INC dword ptr [EBP + -0x70]
loader_005615ea:
    JMP loader_00560aa7
loader_005615ef:
    FSTP ST(2)
loader_005615f1:
    FSTP ST(3)
loader_005615f3:
    FSTP ST(2)
loader_005615f5:
    FSTP ST(3)
loader_005615f7:
    FLD dword ptr [loaderConstant008fc9d0]
loader_005615fd:
    XOR EAX,EAX
loader_005615ff:
    XOR EDX,EDX
loader_00561601:
    MOV dword ptr [EBP - 0x290],0x3f800000
loader_0056160b:
    FLD dword ptr [loaderConstant008fc9d4]
loader_00561611:
    MOV dword ptr [EBP - 0x28c],EAX
loader_00561617:
    MOV dword ptr [EBP - 0x288],EDX
loader_0056161d:
    JMP loader_0056142d
loader_00561622:
    MOV ECX,offset loaderText009bc520
loader_00561627:
    JMP loader_00560bfc
loader_0056162c:
    MOV EDI,offset loaderText009bc520
loader_00561631:
    JMP loader_00560bb9
loader_00561636:
    MOV EBX,ESI
loader_00561638:
    JMP loader_00560a56
loader_0056163d:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a2c]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00561643:
    MOV dword ptr [EBP - 0x354],ECX
loader_00561649:
    MOV EAX,dword ptr [ECX]
loader_0056164b:
    PUSH 0x30
loader_0056164d:
    CALL dword ptr [EAX + 0x10]
loader_00561650:
    MOV dword ptr [EBP + -0x70],EAX
loader_00561653:
    TEST EAX,EAX
loader_00561655:
    MOV dword ptr [EBP - 0x358],EAX
loader_0056165b:
    JZ loader_0056167f
loader_0056165d:
    MOV dword ptr [EBP + -0x4],0x8
loader_00561664:
    MOV ECX,EAX
loader_00561666:
    CALL loaderConstructBlock
loader_0056166b:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_00561672:
    MOV EAX,dword ptr [EBP + -0x70]
loader_00561675:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV [EDX],EAX
    POP EDX
loader_0056167a:
    JMP loader_00560a27
loader_0056167f:
    XOR EAX,EAX
loader_00561681:
    MOV dword ptr [EBP + -0x70],EAX
loader_00561684:
    JMP loader_00561672
loader_00561686:
    MOV dword ptr [EBP + -0x68],EBX
loader_00561689:
    JMP loader_00560a17
loader_0056168e:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a2c]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00561694:
    MOV dword ptr [EBP - 0x34c],ECX
loader_0056169a:
    MOV EAX,dword ptr [ECX]
loader_0056169c:
    PUSH 0x30
loader_0056169e:
    CALL dword ptr [EAX + 0x10]
loader_005616a1:
    MOV dword ptr [EBP + -0x70],EAX
loader_005616a4:
    TEST EAX,EAX
loader_005616a6:
    MOV dword ptr [EBP - 0x350],EAX
loader_005616ac:
    JZ loader_005616d0
loader_005616ae:
    MOV dword ptr [EBP + -0x4],0x7
loader_005616b5:
    MOV ECX,EAX
loader_005616b7:
    CALL loaderConstructBlock
loader_005616bc:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_005616c3:
    MOV EAX,dword ptr [EBP + -0x70]
loader_005616c6:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV [EDX],EAX
    POP EDX
loader_005616cb:
    JMP loader_005609e7
loader_005616d0:
    XOR EAX,EAX
loader_005616d2:
    MOV dword ptr [EBP + -0x70],EAX
loader_005616d5:
    JMP loader_005616c3
loader_005616d7:
    MOV dword ptr [EBP + -0x68],EBX
loader_005616da:
    JMP loader_005605f4
loader_005616df:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a2c]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_005616e5:
    MOV dword ptr [EBP - 0x344],ECX
loader_005616eb:
    MOV EAX,dword ptr [ECX]
loader_005616ed:
    PUSH 0x30
loader_005616ef:
    CALL dword ptr [EAX + 0x10]
loader_005616f2:
    MOV dword ptr [EBP + -0x70],EAX
loader_005616f5:
    TEST EAX,EAX
loader_005616f7:
    MOV dword ptr [EBP - 0x348],EAX
loader_005616fd:
    JZ loader_00561721
loader_005616ff:
    MOV dword ptr [EBP + -0x4],0x3
loader_00561706:
    MOV ECX,EAX
loader_00561708:
    CALL loaderConstructBlock
loader_0056170d:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_00561714:
    MOV EAX,dword ptr [EBP + -0x70]
loader_00561717:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV [EDX],EAX
    POP EDX
loader_0056171c:
    JMP loader_005605c4
loader_00561721:
    XOR EAX,EAX
loader_00561723:
    MOV dword ptr [EBP + -0x70],EAX
loader_00561726:
    JMP loader_00561714
loader_00561728:
    MOV dword ptr [EBP + -0x68],EBX
loader_0056172b:
    JMP loader_005605b4
loader_00561730:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a2c]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_00561736:
    MOV dword ptr [EBP - 0x33c],ECX
loader_0056173c:
    MOV EAX,dword ptr [ECX]
loader_0056173e:
    PUSH 0x30
loader_00561740:
    CALL dword ptr [EAX + 0x10]
loader_00561743:
    MOV dword ptr [EBP + -0x68],EAX
loader_00561746:
    TEST EAX,EAX
loader_00561748:
    MOV dword ptr [EBP - 0x340],EAX
loader_0056174e:
    JZ loader_00561772
loader_00561750:
    MOV dword ptr [EBP + -0x4],0x2
loader_00561757:
    MOV ECX,EAX
loader_00561759:
    CALL loaderConstructBlock
loader_0056175e:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_00561765:
    MOV EAX,dword ptr [EBP + -0x68]
loader_00561768:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV [EDX],EAX
    POP EDX
loader_0056176d:
    JMP loader_00560583
loader_00561772:
    XOR EAX,EAX
loader_00561774:
    MOV dword ptr [EBP + -0x68],EAX
loader_00561777:
    JMP loader_00561765
loader_00561779:
    MOV EAX,ECX
loader_0056177b:
    CMP dword ptr [EAX + 0xf4],0x0
loader_00561782:
    JLE loader_00561796
loader_00561784:
    MOV EDI,dword ptr [EAX + 0xfc]
loader_0056178a:
    MOV dword ptr [EAX + 0xf8],0x1
loader_00561794:
    JMP loader_005617db
loader_00561796:
    MOV ECX,dword ptr [EAX + 0x100]
loader_0056179c:
    MOV EDX,dword ptr [ECX]
loader_0056179e:
    MOV dword ptr [EBP + -0x70],ECX
loader_005617a1:
    PUSH 0x1
loader_005617a3:
    PUSH dword ptr [EAX + 0xfc]
loader_005617a9:
    CALL dword ptr [EDX + 0x20]
loader_005617ac:
    MOV EDI,EAX
loader_005617ae:
    MOV ECX,dword ptr [EBP + -0x70]
loader_005617b1:
    MOV EDX,dword ptr [ECX]
loader_005617b3:
    PUSH EDI
loader_005617b4:
    CALL dword ptr [EDX + 0x8]
loader_005617b7:
    TEST EDI,EDI
loader_005617b9:
    JZ loader_00560555
loader_005617bf:
    MOV EDX,dword ptr [EBP + -0x40]
loader_005617c2:
    SHR EAX,0x0
loader_005617c5:
    MOV dword ptr [EDX + 0xf8],0x1
loader_005617cf:
    MOV dword ptr [EDX + 0xf4],EAX
loader_005617d5:
    MOV dword ptr [EDX + 0xfc],EDI
loader_005617db:
    MOV byte ptr [EDI],0x0
loader_005617de:
    JMP loader_00560555
loader_005617e3:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a2c]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_005617e9:
    MOV dword ptr [EBP - 0x334],ECX
loader_005617ef:
    MOV EAX,dword ptr [ECX]
loader_005617f1:
    PUSH 0x30
loader_005617f3:
    CALL dword ptr [EAX + 0x10]
loader_005617f6:
    MOV dword ptr [EBP + -0x70],EAX
loader_005617f9:
    TEST EAX,EAX
loader_005617fb:
    MOV dword ptr [EBP - 0x338],EAX
loader_00561801:
    JZ loader_00561825
loader_00561803:
    MOV dword ptr [EBP + -0x4],0x1
loader_0056180a:
    MOV ECX,EAX
loader_0056180c:
    CALL loaderConstructBlock
loader_00561811:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_00561818:
    MOV EAX,dword ptr [EBP + -0x70]
loader_0056181b:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV [EDX],EAX
    POP EDX
loader_00561820:
    JMP loader_00560346
loader_00561825:
    XOR EAX,EAX
loader_00561827:
    MOV dword ptr [EBP + -0x70],EAX
loader_0056182a:
    JMP loader_00561818
loader_0056182c:
    MOV dword ptr [EBP + -0x6c],EBX
loader_0056182f:
    JMP loader_0056032d
loader_00561834:
    PUSH EAX
    MOV EAX,dword ptr [loaderGlobal009b6a2c]
    MOV ECX,dword ptr [EAX]
    POP EAX
loader_0056183a:
    MOV dword ptr [EBP - 0x32c],ECX
loader_00561840:
    MOV EAX,dword ptr [ECX]
loader_00561842:
    PUSH 0x30
loader_00561844:
    CALL dword ptr [EAX + 0x10]
loader_00561847:
    MOV dword ptr [EBP + -0x68],EAX
loader_0056184a:
    TEST EAX,EAX
loader_0056184c:
    MOV dword ptr [EBP - 0x330],EAX
loader_00561852:
    JZ loader_00561876
loader_00561854:
    MOV dword ptr [EBP + -0x4],0x0
loader_0056185b:
    MOV ECX,EAX
loader_0056185d:
    CALL loaderConstructBlock
loader_00561862:
    MOV dword ptr [EBP + -0x4],0xffffffff
loader_00561869:
    MOV EAX,dword ptr [EBP + -0x68]
loader_0056186c:
    PUSH EDX
    MOV EDX,dword ptr [loaderGlobal009a10e8]
    MOV [EDX],EAX
    POP EDX
loader_00561871:
    JMP loader_005602fd
loader_00561876:
    XOR EAX,EAX
loader_00561878:
    MOV dword ptr [EBP + -0x68],EAX
loader_0056187b:
    JMP loader_00561869
loader_0056187d:
    MOV EDI,dword ptr [EBP + -0x7c]
loader_00561880:
    MOV ESI,dword ptr [EBP + -0x78]
loader_00561883:
    MOV EBX,dword ptr [EBP + -0x74]
loader_00561886:
    MOV ECX,dword ptr [EBP + -0xc]
loader_00561889:
    MOV dword ptr FS:[0x0],ECX
loader_00561890:
    MOV ESP,EBP
loader_00561892:
    POP EBP
loader_00561893:
    RET 0x4
