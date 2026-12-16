//Original00899458: complete pose multiplication and palette transpose; no absolute globals.
skinned_pose_00899458:
//00899458 57
    PUSH edi
skinned_pose_00899459:
//00899459 56
    PUSH esi
skinned_pose_0089945a:
//0089945A 55
    PUSH ebp
skinned_pose_0089945b:
//0089945B 53
    PUSH ebx
skinned_pose_0089945c:
//0089945C 83ec50
    SUB esp, 0x50
skinned_pose_0089945f:
//0089945F 8be9
    MOV ebp, ecx
skinned_pose_00899461:
//00899461 33d2
    XOR edx, edx
skinned_pose_00899463:
//00899463 837d0800
    CMP dword ptr [ebp + 8], 0
skinned_pose_00899467:
//00899467 0f8e00020000
    JLE skinned_pose_0089966d
skinned_pose_0089946d:
//0089946D 8d0412
    LEA eax, [edx + edx]
skinned_pose_00899470:
//00899470 03c0
    ADD eax, eax
skinned_pose_00899472:
//00899472 2bc2
    SUB eax, edx
skinned_pose_00899474:
//00899474 8d04c2
    LEA eax, [edx + eax*8]
skinned_pose_00899477:
//00899477 03c0
    ADD eax, eax
skinned_pose_00899479:
//00899479 03c0
    ADD eax, eax
skinned_pose_0089947b:
//0089947B 8bd8
    MOV ebx, eax
skinned_pose_0089947d:
//0089947D 8bf2
    MOV esi, edx
skinned_pose_0089947f:
//0089947F 8b7d0c
    MOV edi, dword ptr [ebp + 0xc]
skinned_pose_00899482:
//00899482 8b4c2464
    MOV ecx, dword ptr [esp + 0x64]
skinned_pose_00899486:
//00899486 8b01
    MOV eax, dword ptr [ecx]
skinned_pose_00899488:
//00899488 ff743b60
    PUSH dword ptr [ebx + edi + 0x60]
skinned_pose_0089948c:
//0089948C ff5010
    CALL dword ptr [eax + 0x10]
skinned_pose_0089948f:
//0089948F d900
    FLD dword ptr [eax]
skinned_pose_00899491:
//00899491 d9c0
    FLD st(0)
skinned_pose_00899493:
//00899493 46
    INC esi
skinned_pose_00899494:
//00899494 d9043b
    FLD dword ptr [ebx + edi]
skinned_pose_00899497:
//00899497 dcc9
    FMUL st(1), st(0)
skinned_pose_00899499:
//00899499 d9400c
    FLD dword ptr [eax + 0xc]
skinned_pose_0089949c:
//0089949C d9c0
    FLD st(0)
skinned_pose_0089949e:
//0089949E d9443b04
    FLD dword ptr [ebx + edi + 4]
skinned_pose_008994a2:
//008994A2 dcc9
    FMUL st(1), st(0)
skinned_pose_008994a4:
//008994A4 d9c9
    FXCH st(1)
skinned_pose_008994a6:
//008994A6 dec4
    FADDP st(4), st(0)
skinned_pose_008994a8:
//008994A8 d94018
    FLD dword ptr [eax + 0x18]
skinned_pose_008994ab:
//008994AB d9c0
    FLD st(0)
skinned_pose_008994ad:
//008994AD d9c1
    FLD st(1)
skinned_pose_008994af:
//008994AF d9c9
    FXCH st(1)
skinned_pose_008994b1:
//008994B1 d84c3b08
    FMUL dword ptr [ebx + edi + 8]
skinned_pose_008994b5:
//008994B5 dec6
    FADDP st(6), st(0)
skinned_pose_008994b7:
//008994B7 d9c3
    FLD st(3)
skinned_pose_008994b9:
//008994B9 d9ce
    FXCH st(6)
skinned_pose_008994bb:
//008994BB d91c24
    FSTP dword ptr [esp]
skinned_pose_008994be:
//008994BE d9c6
    FLD st(6)
skinned_pose_008994c0:
//008994C0 8b0c24
    MOV ecx, dword ptr [esp]
skinned_pose_008994c3:
//008994C3 d84c3b0c
    FMUL dword ptr [ebx + edi + 0xc]
skinned_pose_008994c7:
//008994C7 d9ce
    FXCH st(6)
skinned_pose_008994c9:
//008994C9 d84c3b10
    FMUL dword ptr [ebx + edi + 0x10]
skinned_pose_008994cd:
//008994CD dec6
    FADDP st(6), st(0)
skinned_pose_008994cf:
//008994CF d9c1
    FLD st(1)
skinned_pose_008994d1:
//008994D1 d84c3b14
    FMUL dword ptr [ebx + edi + 0x14]
skinned_pose_008994d5:
//008994D5 dec6
    FADDP st(6), st(0)
skinned_pose_008994d7:
//008994D7 d9c6
    FLD st(6)
skinned_pose_008994d9:
//008994D9 d9ce
    FXCH st(6)
skinned_pose_008994db:
//008994DB d95c240c
    FSTP dword ptr [esp + 0xc]
skinned_pose_008994df:
//008994DF d9c3
    FLD st(3)
skinned_pose_008994e1:
//008994E1 d9ce
    FXCH st(6)
skinned_pose_008994e3:
//008994E3 d84c3b18
    FMUL dword ptr [ebx + edi + 0x18]
skinned_pose_008994e7:
//008994E7 d9ce
    FXCH st(6)
skinned_pose_008994e9:
//008994E9 d84c3b1c
    FMUL dword ptr [ebx + edi + 0x1c]
skinned_pose_008994ed:
//008994ED dec6
    FADDP st(6), st(0)
skinned_pose_008994ef:
//008994EF d9443b20
    FLD dword ptr [ebx + edi + 0x20]
skinned_pose_008994f3:
//008994F3 dcc9
    FMUL st(1), st(0)
skinned_pose_008994f5:
//008994F5 d9c9
    FXCH st(1)
skinned_pose_008994f7:
//008994F7 dec6
    FADDP st(6), st(0)
skinned_pose_008994f9:
//008994F9 d9cd
    FXCH st(5)
skinned_pose_008994fb:
//008994FB d95c2418
    FSTP dword ptr [esp + 0x18]
skinned_pose_008994ff:
//008994FF d9443b24
    FLD dword ptr [ebx + edi + 0x24]
skinned_pose_00899503:
//00899503 dcce
    FMUL st(6), st(0)
skinned_pose_00899505:
//00899505 d9ce
    FXCH st(6)
skinned_pose_00899507:
//00899507 d84024
    FADD dword ptr [eax + 0x24]
skinned_pose_0089950a:
//0089950A d9cb
    FXCH st(3)
skinned_pose_0089950c:
//0089950C d84c3b28
    FMUL dword ptr [ebx + edi + 0x28]
skinned_pose_00899510:
//00899510 dec3
    FADDP st(3), st(0)
skinned_pose_00899512:
//00899512 d84c3b2c
    FMUL dword ptr [ebx + edi + 0x2c]
skinned_pose_00899516:
//00899516 dec2
    FADDP st(2), st(0)
skinned_pose_00899518:
//00899518 d9c9
    FXCH st(1)
skinned_pose_0089951a:
//0089951A d95c2424
    FSTP dword ptr [esp + 0x24]
skinned_pose_0089951e:
//0089951E d94004
    FLD dword ptr [eax + 4]
skinned_pose_00899521:
//00899521 d9c0
    FLD st(0)
skinned_pose_00899523:
//00899523 decb
    FMULP st(3), st(0)
skinned_pose_00899525:
//00899525 d94010
    FLD dword ptr [eax + 0x10]
skinned_pose_00899528:
//00899528 d9c0
    FLD st(0)
skinned_pose_0089952a:
//0089952A decb
    FMULP st(3), st(0)
skinned_pose_0089952c:
//0089952C d9ca
    FXCH st(2)
skinned_pose_0089952e:
//0089952E dec3
    FADDP st(3), st(0)
skinned_pose_00899530:
//00899530 d9c1
    FLD st(1)
skinned_pose_00899532:
//00899532 d9401c
    FLD dword ptr [eax + 0x1c]
skinned_pose_00899535:
//00899535 d9c0
    FLD st(0)
skinned_pose_00899537:
//00899537 d84c3b08
    FMUL dword ptr [ebx + edi + 8]
skinned_pose_0089953b:
//0089953B dec5
    FADDP st(5), st(0)
skinned_pose_0089953d:
//0089953D d9c3
    FLD st(3)
skinned_pose_0089953f:
//0089953F d9cd
    FXCH st(5)
skinned_pose_00899541:
//00899541 d95c2404
    FSTP dword ptr [esp + 4]
skinned_pose_00899545:
//00899545 d9c2
    FLD st(2)
skinned_pose_00899547:
//00899547 d84c3b0c
    FMUL dword ptr [ebx + edi + 0xc]
skinned_pose_0089954b:
//0089954B d9cd
    FXCH st(5)
skinned_pose_0089954d:
//0089954D d84c3b10
    FMUL dword ptr [ebx + edi + 0x10]
skinned_pose_00899551:
//00899551 dec5
    FADDP st(5), st(0)
skinned_pose_00899553:
//00899553 d9c0
    FLD st(0)
skinned_pose_00899555:
//00899555 d84c3b14
    FMUL dword ptr [ebx + edi + 0x14]
skinned_pose_00899559:
//00899559 dec5
    FADDP st(5), st(0)
skinned_pose_0089955b:
//0089955B d9c2
    FLD st(2)
skinned_pose_0089955d:
//0089955D d9cd
    FXCH st(5)
skinned_pose_0089955f:
//0089955F d95c2410
    FSTP dword ptr [esp + 0x10]
skinned_pose_00899563:
//00899563 d9ca
    FXCH st(2)
skinned_pose_00899565:
//00899565 d8ce
    FMUL st(0), st(6)
skinned_pose_00899567:
//00899567 d9cc
    FXCH st(4)
skinned_pose_00899569:
//00899569 d84c3b18
    FMUL dword ptr [ebx + edi + 0x18]
skinned_pose_0089956d:
//0089956D d9443b1c
    FLD dword ptr [ebx + edi + 0x1c]
skinned_pose_00899571:
//00899571 dcca
    FMUL st(2), st(0)
skinned_pose_00899573:
//00899573 d9ca
    FXCH st(2)
skinned_pose_00899575:
//00899575 dec1
    FADDP st(1), st(0)
skinned_pose_00899577:
//00899577 d9c2
    FLD st(2)
skinned_pose_00899579:
//00899579 d8ce
    FMUL st(0), st(6)
skinned_pose_0089957b:
//0089957B dec1
    FADDP st(1), st(0)
skinned_pose_0089957d:
//0089957D d95c241c
    FSTP dword ptr [esp + 0x1c]
skinned_pose_00899581:
//00899581 d9cb
    FXCH st(3)
skinned_pose_00899583:
//00899583 d84028
    FADD dword ptr [eax + 0x28]
skinned_pose_00899586:
//00899586 d9ca
    FXCH st(2)
skinned_pose_00899588:
//00899588 d84c3b28
    FMUL dword ptr [ebx + edi + 0x28]
skinned_pose_0089958c:
//0089958C dec2
    FADDP st(2), st(0)
skinned_pose_0089958e:
//0089958E d84c3b2c
    FMUL dword ptr [ebx + edi + 0x2c]
skinned_pose_00899592:
//00899592 dec1
    FADDP st(1), st(0)
skinned_pose_00899594:
//00899594 d95c2428
    FSTP dword ptr [esp + 0x28]
skinned_pose_00899598:
//00899598 d94008
    FLD dword ptr [eax + 8]
skinned_pose_0089959b:
//0089959B d94014
    FLD dword ptr [eax + 0x14]
skinned_pose_0089959e:
//0089959E dcca
    FMUL st(2), st(0)
skinned_pose_008995a0:
//008995A0 d9043b
    FLD dword ptr [ebx + edi]
skinned_pose_008995a3:
//008995A3 d8ca
    FMUL st(0), st(2)
skinned_pose_008995a5:
//008995A5 d9443b04
    FLD dword ptr [ebx + edi + 4]
skinned_pose_008995a9:
//008995A9 d8ca
    FMUL st(0), st(2)
skinned_pose_008995ab:
//008995AB dec1
    FADDP st(1), st(0)
skinned_pose_008995ad:
//008995AD d94020
    FLD dword ptr [eax + 0x20]
skinned_pose_008995b0:
//008995B0 dccd
    FMUL st(5), st(0)
skinned_pose_008995b2:
//008995B2 d9443b08
    FLD dword ptr [ebx + edi + 8]
skinned_pose_008995b6:
//008995B6 d8c9
    FMUL st(0), st(1)
skinned_pose_008995b8:
//008995B8 dec2
    FADDP st(2), st(0)
skinned_pose_008995ba:
//008995BA d9c9
    FXCH st(1)
skinned_pose_008995bc:
//008995BC d95c2408
    FSTP dword ptr [esp + 8]
skinned_pose_008995c0:
//008995C0 d9443b0c
    FLD dword ptr [ebx + edi + 0xc]
skinned_pose_008995c4:
//008995C4 d8cb
    FMUL st(0), st(3)
skinned_pose_008995c6:
//008995C6 d9443b10
    FLD dword ptr [ebx + edi + 0x10]
skinned_pose_008995ca:
//008995CA d8cb
    FMUL st(0), st(3)
skinned_pose_008995cc:
//008995CC dec1
    FADDP st(1), st(0)
skinned_pose_008995ce:
//008995CE d9443b14
    FLD dword ptr [ebx + edi + 0x14]
skinned_pose_008995d2:
//008995D2 d8ca
    FMUL st(0), st(2)
skinned_pose_008995d4:
//008995D4 dec1
    FADDP st(1), st(0)
skinned_pose_008995d6:
//008995D6 d95c2414
    FSTP dword ptr [esp + 0x14]
skinned_pose_008995da:
//008995DA d9443b18
    FLD dword ptr [ebx + edi + 0x18]
skinned_pose_008995de:
//008995DE d8cb
    FMUL st(0), st(3)
skinned_pose_008995e0:
//008995E0 dec4
    FADDP st(4), st(0)
skinned_pose_008995e2:
//008995E2 d9cc
    FXCH st(4)
skinned_pose_008995e4:
//008995E4 dec3
    FADDP st(3), st(0)
skinned_pose_008995e6:
//008995E6 d9ca
    FXCH st(2)
skinned_pose_008995e8:
//008995E8 d95c2420
    FSTP dword ptr [esp + 0x20]
skinned_pose_008995ec:
//008995EC decb
    FMULP st(3), st(0)
skinned_pose_008995ee:
//008995EE d9ca
    FXCH st(2)
skinned_pose_008995f0:
//008995F0 d8402c
    FADD dword ptr [eax + 0x2c]
skinned_pose_008995f3:
//008995F3 d9ca
    FXCH st(2)
skinned_pose_008995f5:
//008995F5 d84c3b28
    FMUL dword ptr [ebx + edi + 0x28]
skinned_pose_008995f9:
//008995F9 dec2
    FADDP st(2), st(0)
skinned_pose_008995fb:
//008995FB d84c3b2c
    FMUL dword ptr [ebx + edi + 0x2c]
skinned_pose_008995ff:
//008995FF dec1
    FADDP st(1), st(0)
skinned_pose_00899601:
//00899601 d95c242c
    FSTP dword ptr [esp + 0x2c]
skinned_pose_00899605:
//00899605 894c3b30
    MOV dword ptr [ebx + edi + 0x30], ecx
skinned_pose_00899609:
//00899609 8b4c2404
    MOV ecx, dword ptr [esp + 4]
skinned_pose_0089960d:
//0089960D 894c3b34
    MOV dword ptr [ebx + edi + 0x34], ecx
skinned_pose_00899611:
//00899611 8b4c2408
    MOV ecx, dword ptr [esp + 8]
skinned_pose_00899615:
//00899615 894c3b38
    MOV dword ptr [ebx + edi + 0x38], ecx
skinned_pose_00899619:
//00899619 8b4c240c
    MOV ecx, dword ptr [esp + 0xc]
skinned_pose_0089961d:
//0089961D 894c3b3c
    MOV dword ptr [ebx + edi + 0x3c], ecx
skinned_pose_00899621:
//00899621 8b4c2410
    MOV ecx, dword ptr [esp + 0x10]
skinned_pose_00899625:
//00899625 894c3b40
    MOV dword ptr [ebx + edi + 0x40], ecx
skinned_pose_00899629:
//00899629 8b4c2414
    MOV ecx, dword ptr [esp + 0x14]
skinned_pose_0089962d:
//0089962D 894c3b44
    MOV dword ptr [ebx + edi + 0x44], ecx
skinned_pose_00899631:
//00899631 8b4c2418
    MOV ecx, dword ptr [esp + 0x18]
skinned_pose_00899635:
//00899635 894c3b48
    MOV dword ptr [ebx + edi + 0x48], ecx
skinned_pose_00899639:
//00899639 8b4c241c
    MOV ecx, dword ptr [esp + 0x1c]
skinned_pose_0089963d:
//0089963D 894c3b4c
    MOV dword ptr [ebx + edi + 0x4c], ecx
skinned_pose_00899641:
//00899641 8b4c2420
    MOV ecx, dword ptr [esp + 0x20]
skinned_pose_00899645:
//00899645 894c3b50
    MOV dword ptr [ebx + edi + 0x50], ecx
skinned_pose_00899649:
//00899649 8b4c2424
    MOV ecx, dword ptr [esp + 0x24]
skinned_pose_0089964d:
//0089964D 894c3b54
    MOV dword ptr [ebx + edi + 0x54], ecx
skinned_pose_00899651:
//00899651 8b4c2428
    MOV ecx, dword ptr [esp + 0x28]
skinned_pose_00899655:
//00899655 894c3b58
    MOV dword ptr [ebx + edi + 0x58], ecx
skinned_pose_00899659:
//00899659 8b4c242c
    MOV ecx, dword ptr [esp + 0x2c]
skinned_pose_0089965d:
//0089965D 894c3b5c
    MOV dword ptr [ebx + edi + 0x5c], ecx
skinned_pose_00899661:
//00899661 83c364
    ADD ebx, 0x64
skinned_pose_00899664:
//00899664 3b7508
    CMP esi, dword ptr [ebp + 8]
skinned_pose_00899667:
//00899667 0f8c12feffff
    JL skinned_pose_0089947f
skinned_pose_0089966d:
//0089966D 33c9
    XOR ecx, ecx
skinned_pose_0089966f:
//0089966F 8b5518
    MOV edx, dword ptr [ebp + 0x18]
skinned_pose_00899672:
//00899672 85d2
    TEST edx, edx
skinned_pose_00899674:
//00899674 0f8e20010000
    JLE skinned_pose_0089979a
skinned_pose_0089967a:
//0089967A 8d0409
    LEA eax, [ecx + ecx]
skinned_pose_0089967d:
//0089967D 03c0
    ADD eax, eax
skinned_pose_0089967f:
//0089967F 8d04c0
    LEA eax, [eax + eax*8]
skinned_pose_00899682:
//00899682 8b5d1c
    MOV ebx, dword ptr [ebp + 0x1c]
skinned_pose_00899685:
//00899685 33f6
    XOR esi, esi
skinned_pose_00899687:
//00899687 837c181800
    CMP dword ptr [eax + ebx + 0x18], 0
skinned_pose_0089968c:
//0089968C 0f8efc000000
    JLE skinned_pose_0089978e
skinned_pose_00899692:
//00899692 8d1436
    LEA edx, [esi + esi]
skinned_pose_00899695:
//00899695 03d2
    ADD edx, edx
skinned_pose_00899697:
//00899697 2bd6
    SUB edx, esi
skinned_pose_00899699:
//00899699 03d2
    ADD edx, edx
skinned_pose_0089969b:
//0089969B 03d2
    ADD edx, edx
skinned_pose_0089969d:
//0089969D 03d2
    ADD edx, edx
skinned_pose_0089969f:
//0089969F 03d2
    ADD edx, edx
skinned_pose_008996a1:
//008996A1 89542438
    MOV dword ptr [esp + 0x38], edx
skinned_pose_008996a5:
//008996A5 8974243c
    MOV dword ptr [esp + 0x3c], esi
skinned_pose_008996a9:
//008996A9 894c2430
    MOV dword ptr [esp + 0x30], ecx
skinned_pose_008996ad:
//008996AD 896c2434
    MOV dword ptr [esp + 0x34], ebp
skinned_pose_008996b1:
//008996B1 89442440
    MOV dword ptr [esp + 0x40], eax
skinned_pose_008996b5:
//008996B5 8b4c181c
    MOV ecx, dword ptr [eax + ebx + 0x1c]
skinned_pose_008996b9:
//008996B9 8b54243c
    MOV edx, dword ptr [esp + 0x3c]
skinned_pose_008996bd:
//008996BD 895c2444
    MOV dword ptr [esp + 0x44], ebx
skinned_pose_008996c1:
//008996C1 0fb6140a
    MOVZX edx, byte ptr [edx + ecx]
skinned_pose_008996c5:
//008996C5 8d0c12
    LEA ecx, [edx + edx]
skinned_pose_008996c8:
//008996C8 03c9
    ADD ecx, ecx
skinned_pose_008996ca:
//008996CA 2bca
    SUB ecx, edx
skinned_pose_008996cc:
//008996CC 8d3cca
    LEA edi, [edx + ecx*8]
skinned_pose_008996cf:
//008996CF 897c2448
    MOV dword ptr [esp + 0x48], edi
skinned_pose_008996d3:
//008996D3 8b542434
    MOV edx, dword ptr [esp + 0x34]
skinned_pose_008996d7:
//008996D7 8b720c
    MOV esi, dword ptr [edx + 0xc]
skinned_pose_008996da:
//008996DA 8974244c
    MOV dword ptr [esp + 0x4c], esi
skinned_pose_008996de:
//008996DE 8b54be30
    MOV edx, dword ptr [esi + edi*4 + 0x30]
skinned_pose_008996e2:
//008996E2 8b4cbe3c
    MOV ecx, dword ptr [esi + edi*4 + 0x3c]
skinned_pose_008996e6:
//008996E6 8b6cbe48
    MOV ebp, dword ptr [esi + edi*4 + 0x48]
skinned_pose_008996ea:
//008996EA 8b74be54
    MOV esi, dword ptr [esi + edi*4 + 0x54]
skinned_pose_008996ee:
//008996EE 8b44180c
    MOV eax, dword ptr [eax + ebx + 0xc]
skinned_pose_008996f2:
//008996F2 8b5c2438
    MOV ebx, dword ptr [esp + 0x38]
skinned_pose_008996f6:
//008996F6 891403
    MOV dword ptr [ebx + eax], edx
skinned_pose_008996f9:
//008996F9 894c0304
    MOV dword ptr [ebx + eax + 4], ecx
skinned_pose_008996fd:
//008996FD 896c0308
    MOV dword ptr [ebx + eax + 8], ebp
skinned_pose_00899701:
//00899701 8974030c
    MOV dword ptr [ebx + eax + 0xc], esi
skinned_pose_00899705:
//00899705 8b44244c
    MOV eax, dword ptr [esp + 0x4c]
skinned_pose_00899709:
//00899709 8b4cb834
    MOV ecx, dword ptr [eax + edi*4 + 0x34]
skinned_pose_0089970d:
//0089970D 8b6cb840
    MOV ebp, dword ptr [eax + edi*4 + 0x40]
skinned_pose_00899711:
//00899711 8b74b84c
    MOV esi, dword ptr [eax + edi*4 + 0x4c]
skinned_pose_00899715:
//00899715 8b54b858
    MOV edx, dword ptr [eax + edi*4 + 0x58]
skinned_pose_00899719:
//00899719 8b442440
    MOV eax, dword ptr [esp + 0x40]
skinned_pose_0089971d:
//0089971D 8b7c2444
    MOV edi, dword ptr [esp + 0x44]
skinned_pose_00899721:
//00899721 8b7c380c
    MOV edi, dword ptr [eax + edi + 0xc]
skinned_pose_00899725:
//00899725 894c3b10
    MOV dword ptr [ebx + edi + 0x10], ecx
skinned_pose_00899729:
//00899729 896c3b14
    MOV dword ptr [ebx + edi + 0x14], ebp
skinned_pose_0089972d:
//0089972D 89743b18
    MOV dword ptr [ebx + edi + 0x18], esi
skinned_pose_00899731:
//00899731 89543b1c
    MOV dword ptr [ebx + edi + 0x1c], edx
skinned_pose_00899735:
//00899735 8b7c2448
    MOV edi, dword ptr [esp + 0x48]
skinned_pose_00899739:
//00899739 8b54244c
    MOV edx, dword ptr [esp + 0x4c]
skinned_pose_0089973d:
//0089973D 8b4cba38
    MOV ecx, dword ptr [edx + edi*4 + 0x38]
skinned_pose_00899741:
//00899741 8b6cba44
    MOV ebp, dword ptr [edx + edi*4 + 0x44]
skinned_pose_00899745:
//00899745 8b74ba50
    MOV esi, dword ptr [edx + edi*4 + 0x50]
skinned_pose_00899749:
//00899749 8b54ba5c
    MOV edx, dword ptr [edx + edi*4 + 0x5c]
skinned_pose_0089974d:
//0089974D 8b7c2444
    MOV edi, dword ptr [esp + 0x44]
skinned_pose_00899751:
//00899751 8b7c380c
    MOV edi, dword ptr [eax + edi + 0xc]
skinned_pose_00899755:
//00899755 894c3b20
    MOV dword ptr [ebx + edi + 0x20], ecx
skinned_pose_00899759:
//00899759 896c3b24
    MOV dword ptr [ebx + edi + 0x24], ebp
skinned_pose_0089975d:
//0089975D 89743b28
    MOV dword ptr [ebx + edi + 0x28], esi
skinned_pose_00899761:
//00899761 89543b2c
    MOV dword ptr [ebx + edi + 0x2c], edx
skinned_pose_00899765:
//00899765 83c330
    ADD ebx, 0x30
skinned_pose_00899768:
//00899768 8b54243c
    MOV edx, dword ptr [esp + 0x3c]
skinned_pose_0089976c:
//0089976C 42
    INC edx
skinned_pose_0089976d:
//0089976D 895c2438
    MOV dword ptr [esp + 0x38], ebx
skinned_pose_00899771:
//00899771 8b5c2444
    MOV ebx, dword ptr [esp + 0x44]
skinned_pose_00899775:
//00899775 3b541818
    CMP edx, dword ptr [eax + ebx + 0x18]
skinned_pose_00899779:
//00899779 8954243c
    MOV dword ptr [esp + 0x3c], edx
skinned_pose_0089977d:
//0089977D 0f8c2effffff
    JL skinned_pose_008996b1
skinned_pose_00899783:
//00899783 8b4c2430
    MOV ecx, dword ptr [esp + 0x30]
skinned_pose_00899787:
//00899787 8b6c2434
    MOV ebp, dword ptr [esp + 0x34]
skinned_pose_0089978b:
//0089978B 8b5518
    MOV edx, dword ptr [ebp + 0x18]
skinned_pose_0089978e:
//0089978E 83c024
    ADD eax, 0x24
skinned_pose_00899791:
//00899791 41
    INC ecx
skinned_pose_00899792:
//00899792 3bca
    CMP ecx, edx
skinned_pose_00899794:
//00899794 0f8ce8feffff
    JL skinned_pose_00899682
skinned_pose_0089979a:
//0089979A 83c450
    ADD esp, 0x50
skinned_pose_0089979d:
//0089979D 5b
    POP ebx
skinned_pose_0089979e:
//0089979E 5d
    POP ebp
skinned_pose_0089979f:
//0089979F 5e
    POP esi
skinned_pose_008997a0:
//008997A0 5f
    POP edi
skinned_pose_008997a1:
//008997A1 c20400
    RET 4
