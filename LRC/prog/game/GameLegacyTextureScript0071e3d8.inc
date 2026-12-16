//Native 0071e3d8 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071e3d8:
    PUSH EBP
script_0071e3d9:
    MOV EBP,ESP
script_0071e3db:
    PUSH -0x1
script_0071e3dd:
    PUSH offset lrcTextureScriptHandler0071e3d8
script_0071e3e2:
    MOV EAX,FS:[0x0]
script_0071e3e8:
    PUSH EAX
script_0071e3e9:
    MOV dword ptr FS:[0x0],ESP
script_0071e3f0:
    SUB ESP,0x34
script_0071e3f3:
    MOV dword ptr [EBP + -0x10],ESP
script_0071e3f6:
    MOV dword ptr [EBP + -0x24],EDI
script_0071e3f9:
    MOV dword ptr [EBP + -0x20],ESI
script_0071e3fc:
    MOV dword ptr [EBP + -0x1c],EBX
script_0071e3ff:
    MOV EAX,dword ptr [ECX]
script_0071e401:
    MOV dword ptr [EBP + -0x14],ECX
script_0071e404:
    PUSH dword ptr [EBP + 0xc]
script_0071e407:
    CALL dword ptr [EAX + 0xac]
script_0071e40d:
    TEST EAX,EAX
script_0071e40f:
    JZ script_0071e574
script_0071e415:
    LEA EDX,[EBP + -0x40]
script_0071e418:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071e41e:
    MOV dword ptr [EBP + -0x30],EDX
script_0071e421:
    MOV dword ptr [EBP + -0x2c],EAX
script_0071e424:
    MOV EAX,0x0
script_0071e429:
    MOV dword ptr [EBP + -0x38],EAX
script_0071e42c:
    MOV dword ptr [EBP + -0x3c],EAX
script_0071e42f:
    MOV dword ptr [EBP + -0x40],EAX
script_0071e432:
    MOV dword ptr [EBP + -0x34],ECX
script_0071e435:
    MOV dword ptr [EBP + -0x4],0x0
script_0071e43c:
    MOV EDI,dword ptr [EBP + -0x2c]
script_0071e43f:
    TEST EDI,EDI
script_0071e441:
    JZ script_0071e4a5
script_0071e447:
    XOR EAX,EAX
script_0071e449:
    MOV DH,byte ptr [EDI]
script_0071e44b:
    MOV ECX,EDI
script_0071e44d:
    TEST DH,DH
script_0071e44f:
    JZ script_0071e459
script_0071e451:
    INC ECX
script_0071e452:
    INC EAX
script_0071e453:
    MOV DL,byte ptr [ECX]
script_0071e455:
    TEST DL,DL
script_0071e457:
    JNZ script_0071e451
script_0071e459:
    MOV ESI,EAX
script_0071e45b:
    INC ESI
script_0071e45c:
    CMP ESI,dword ptr [EBP + -0x40]
script_0071e45f:
    JG script_0071e469
script_0071e461:
    MOV dword ptr [EBP + -0x3c],ESI
script_0071e464:
    MOV EBX,dword ptr [EBP + -0x38]
script_0071e467:
    JMP script_0071e49a
script_0071e469:
    MOV ECX,dword ptr [EBP + -0x34]
script_0071e46c:
    MOV EDX,dword ptr [ECX]
script_0071e46e:
    MOV dword ptr [EBP + -0x18],ECX
script_0071e471:
    PUSH ESI
script_0071e472:
    PUSH dword ptr [EBP + -0x38]
script_0071e475:
    CALL dword ptr [EDX + 0x20]
script_0071e478:
    MOV EBX,EAX
script_0071e47a:
    MOV ECX,dword ptr [EBP + -0x18]
script_0071e47d:
    MOV EDX,dword ptr [ECX]
script_0071e47f:
    PUSH EBX
script_0071e480:
    CALL dword ptr [EDX + 0x8]
script_0071e483:
    TEST EBX,EBX
script_0071e485:
    JZ script_0071e4a5
script_0071e48b:
    MOV dword ptr [EBP + -0x3c],ESI
script_0071e48e:
    SHR EAX,0x0
script_0071e491:
    MOV EDI,dword ptr [EBP + -0x2c]
script_0071e494:
    MOV dword ptr [EBP + -0x40],EAX
script_0071e497:
    MOV dword ptr [EBP + -0x38],EBX
script_0071e49a:
    PUSH ESI
script_0071e49b:
    PUSH EDI
script_0071e49c:
    PUSH EBX
script_0071e49d:
    CALL scriptCopyBytes
script_0071e4a2:
    ADD ESP,0xc
script_0071e4a5:
    MOV dword ptr [EBP + -0x4],0x1
script_0071e4ac:
    MOV EAX,dword ptr [EBP + 0x8]
script_0071e4af:
    MOV ECX,dword ptr [EBP + -0x14]
script_0071e4b2:
    PUSH EAX
script_0071e4b3:
    CALL scriptNative0071e580
script_0071e4b8:
    LEA EDX,[EBP + -0x40]
script_0071e4bb:
    PUSH EAX
script_0071e4bc:
    PUSH dword ptr [EBP + 0x10]
script_0071e4bf:
    PUSH offset scriptText00a0632c
script_0071e4c4:
    PUSH 0x64
script_0071e4c6:
    PUSH EDX
script_0071e4c7:
    CALL scriptNative00795c9c
script_0071e4cc:
    ADD ESP,0x14
script_0071e4cf:
    MOV EAX,dword ptr [EBP + 0x1c]
script_0071e4d2:
    CMP EAX,-0x1
script_0071e4d5:
    JZ script_0071e4ee
script_0071e4d7:
    LEA EDX,[EBP + -0x40]
script_0071e4da:
    MOV EAX,dword ptr [EBP + 0x1c]
script_0071e4dd:
    PUSH EAX
script_0071e4de:
    PUSH offset scriptText00a06334
script_0071e4e3:
    PUSH 0x64
script_0071e4e5:
    PUSH EDX
script_0071e4e6:
    CALL scriptNative00795c9c
script_0071e4eb:
    ADD ESP,0x10
script_0071e4ee:
    LEA EAX,[EBP + -0x40]
script_0071e4f1:
    PUSH dword ptr [EBP + 0x14]
script_0071e4f4:
    PUSH offset scriptText00a0633c
script_0071e4f9:
    PUSH 0x14
script_0071e4fb:
    PUSH EAX
script_0071e4fc:
    CALL scriptNative00795c9c
script_0071e501:
    ADD ESP,0x10
script_0071e504:
    PUSH dword ptr [EBP + 0x18]
script_0071e507:
    LEA ECX,[EBP + -0x40]
script_0071e50a:
    CALL scriptNative00795a68
script_0071e50f:
    MOV EDX,dword ptr [EBP + -0x38]
script_0071e512:
    TEST EDX,EDX
script_0071e514:
    JZ script_0071e56d
script_0071e516:
    CMP dword ptr [EBP + -0x3c],0x0
script_0071e51a:
    JLE script_0071e56d
script_0071e51c:
    MOV ECX,dword ptr [EBP + -0x14]
script_0071e51f:
    MOV EBX,dword ptr [ECX]
script_0071e521:
    MOV EAX,dword ptr [EBP + 0x1c]
script_0071e524:
    PUSH EAX
script_0071e525:
    PUSH EDX
script_0071e526:
    MOV EDX,dword ptr [EBP + 0x8]
script_0071e529:
    PUSH EDX
script_0071e52a:
    CALL dword ptr [EBX + 0x90]
script_0071e530:
    LEA EAX,[EBP + -0x40]
script_0071e533:
    MOV dword ptr [EBP + -0x28],EAX
script_0071e536:
    MOV dword ptr [EBP + -0x4],0x2
script_0071e53d:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_0071e544:
    MOV EAX,dword ptr [EBP + -0x38]
script_0071e547:
    TEST EAX,EAX
script_0071e549:
    JZ script_0071e554
script_0071e54b:
    MOV ECX,dword ptr [EBP + -0x34]
script_0071e54e:
    MOV EDX,dword ptr [ECX]
script_0071e550:
    PUSH EAX
script_0071e551:
    CALL dword ptr [EDX + 0x24]
script_0071e554:
    MOV EDI,dword ptr [EBP + -0x24]
script_0071e557:
    MOV ESI,dword ptr [EBP + -0x20]
script_0071e55a:
    MOV EBX,dword ptr [EBP + -0x1c]
script_0071e55d:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071e560:
    MOV dword ptr FS:[0x0],ECX
script_0071e567:
    MOV ESP,EBP
script_0071e569:
    POP EBP
script_0071e56a:
    RET 0x18
script_0071e56d:
    MOV EDX,offset scriptText009bc520
script_0071e572:
    JMP script_0071e51c
script_0071e574:
    MOV EAX,offset scriptText00a0631c
script_0071e579:
    JMP script_0071e415
