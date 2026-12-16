//Complete native 006973f4 from output/garage_legacy_material_texture_factories; source only.
texture_006973f4:
    PUSH EDI
texture_006973f5:
    PUSH ESI
texture_006973f6:
    PUSH EBP
texture_006973f7:
    PUSH EBX
texture_006973f8:
    SUB ESP,0x80
texture_006973fe:
    MOV EBX,ECX
texture_00697400:
    MOV ECX,dword ptr [ESP + 0x94]
texture_00697407:
    PUSH ECX
    MOV ECX,dword ptr [textureGlobal009b6a28]
    MOV EDX,dword ptr [ECX]
    POP ECX
texture_0069740d:
    CALL textureLoadGrayImage
texture_00697412:
    TEST EAX,EAX
texture_00697414:
    JNZ texture_00697435
texture_00697416:
    MOVZX EDX,byte ptr [ESP + 0x98]
texture_0069741e:
    TEST EDX,EDX
texture_00697420:
    JNZ texture_0069775d
texture_00697426:
    XOR EAX,EAX
texture_00697428:
    ADD ESP,0x80
texture_0069742e:
    POP EBX
texture_0069742f:
    POP EBP
texture_00697430:
    POP ESI
texture_00697431:
    POP EDI
texture_00697432:
    RET 0x8
texture_00697435:
    MOV dword ptr [ESP + 0x8],EAX
texture_00697439:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_0069743f:
    MOV EDX,dword ptr [ECX]
texture_00697441:
    XOR ESI,ESI
texture_00697443:
    MOVSX EBP,word ptr [EAX]
texture_00697446:
    MOVSX EAX,word ptr [EAX + 0x2]
texture_0069744a:
    PUSH ESI
texture_0069744b:
    PUSH 0x423
texture_00697450:
    PUSH EAX
texture_00697451:
    PUSH EBP
texture_00697452:
    PUSH ESI
texture_00697453:
    CALL dword ptr [EDX + 0x48]
texture_00697456:
    MOV EBP,EAX
texture_00697458:
    TEST EBP,EBP
texture_0069745a:
    JZ texture_006979eb
texture_00697460:
    MOV EDX,dword ptr [EBP]
texture_00697463:
    MOV ECX,EBP
texture_00697465:
    PUSH 0x2
texture_00697467:
    CALL dword ptr [EDX + 0x28]
texture_0069746a:
    MOV EDX,dword ptr [EBP]
texture_0069746d:
    MOV ECX,EBP
texture_0069746f:
    PUSH 0x3
texture_00697471:
    CALL dword ptr [EDX + 0x2c]
texture_00697474:
    MOV ESI,dword ptr [EBP]
texture_00697477:
    LEA EDX,[ESP]
texture_0069747a:
    MOV ECX,EBP
texture_0069747c:
    PUSH 0x0
texture_0069747e:
    PUSH EDX
texture_0069747f:
    CALL dword ptr [ESI + 0x6c]
texture_00697482:
    TEST EAX,EAX
texture_00697484:
    JZ texture_006979be
texture_0069748a:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ESI,dword ptr [EDX]
    POP EDX
texture_00697490:
    MOVSX EDX,word ptr [ESP]
texture_00697494:
    MOVSX EDI,word ptr [ESP + 0x2]
texture_00697499:
    PUSH ESI
texture_0069749a:
    PUSH ESI
texture_0069749b:
    PUSH EDI
texture_0069749c:
    LEA ECX,[ESP + 0x14]
texture_006974a0:
    CALL textureResizeGrayAndRelease
texture_006974a5:
    TEST EAX,EAX
texture_006974a7:
    JZ texture_006976fb
texture_006974ad:
    MOVZX EDX,byte ptr [EBX + 0xc]
texture_006974b1:
    TEST EDX,EDX
texture_006974b3:
    JZ texture_006975ee
texture_006974b9:
    MOVSX EDX,word ptr [ESP + 0x2]
texture_006974be:
    MOVSX EBX,word ptr [ESP]
texture_006974c2:
    ADD EBX,EBX
texture_006974c4:
    IMUL EBX,EDX
texture_006974c7:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_006974cd:
    MOV ESI,dword ptr [ECX]
texture_006974cf:
    PUSH EBX
texture_006974d0:
    CALL dword ptr [ESI + 0x10]
texture_006974d3:
    MOV EDI,EAX
texture_006974d5:
    TEST EDI,EDI
texture_006974d7:
    JZ texture_00697891
texture_006974dd:
    MOVSX ESI,word ptr [ESP]
texture_006974e1:
    MOVSX EBX,word ptr [ESP + 0x2]
texture_006974e6:
    MOV EAX,dword ptr [EBP]
texture_006974e9:
    MOV ECX,EBP
texture_006974eb:
    CALL dword ptr [EAX + 0x14]
texture_006974ee:
    MOV EDX,EAX
texture_006974f0:
    FLD dword ptr [textureConstant009043a8]
texture_006974f6:
    XOR EAX,EAX
texture_006974f8:
    TEST EDX,EDX
texture_006974fa:
    JLE texture_00697a3d
texture_00697500:
    MOV dword ptr [ESP + 0x68],EDX
texture_00697504:
    MOV dword ptr [ESP + 0x60],EDI
texture_00697508:
    MOV dword ptr [ESP + 0x5c],EBP
texture_0069750c:
    MOV EBP,EBX
texture_0069750e:
    MOV EBX,EAX
texture_00697510:
    FSTP dword ptr [ESP + 0x74]
texture_00697514:
    MOV ECX,dword ptr [ESP + 0x60]
texture_00697518:
    MOV EDX,dword ptr [ESP + 0x8]
texture_0069751c:
    MOV EDI,ESI
texture_0069751e:
    MOV dword ptr [ESP + 0x7c],ECX
texture_00697522:
    LEA ECX,[EDX + 0x4]
texture_00697525:
    IMUL EDI,EBP
texture_00697528:
    FLD dword ptr [ESP + 0x74]
texture_0069752c:
    MOV EAX,ESI
texture_0069752e:
    NEG EAX
texture_00697530:
    FMUL dword ptr [textureConstant009043a4]
texture_00697536:
    LEA EAX,[EAX + EDX*0x1 + 0x4]
texture_0069753a:
    ADD EAX,EDI
texture_0069753c:
    XOR EDI,EDI
texture_0069753e:
    TEST EBP,EBP
texture_00697540:
    JLE texture_00697a44
texture_00697546:
    XOR EDX,EDX
texture_00697548:
    TEST ESI,ESI
texture_0069754a:
    JLE texture_00697878
texture_00697550:
    MOV dword ptr [ESP + 0x70],EDI
texture_00697554:
    MOV EDI,dword ptr [ESP + 0x7c]
texture_00697558:
    MOV dword ptr [ESP + 0x6c],EBX
texture_0069755c:
    MOV dword ptr [ESP + 0x64],EBP
texture_00697560:
    FSTP dword ptr [ESP + 0x78]
texture_00697564:
    MOVZX EBP,byte ptr [ECX]
texture_00697567:
    MOVZX EBX,byte ptr [ECX + ESI*0x1 + -0x1]
texture_0069756c:
    SUB EBP,EBX
texture_0069756e:
    MOV dword ptr [ESP + 0x4c],EBP
texture_00697572:
    FILD dword ptr [ESP + 0x4c]
texture_00697576:
    FMUL dword ptr [ESP + 0x78]
texture_0069757a:
    FSTP dword ptr [ESP + 0x38]
texture_0069757e:
    FLD dword ptr [ESP + 0x38]
texture_00697582:
    FISTP dword ptr [ESP + 0x2c]
texture_00697586:
    MOV EBX,dword ptr [ESP + 0x2c]
texture_0069758a:
    MOV byte ptr [EDI],BL
texture_0069758c:
    MOVZX EBP,byte ptr [ECX]
texture_0069758f:
    MOVZX EBX,byte ptr [EAX]
texture_00697592:
    SUB EBP,EBX
texture_00697594:
    MOV dword ptr [ESP + 0x54],EBP
texture_00697598:
    FILD dword ptr [ESP + 0x54]
texture_0069759c:
    FMUL dword ptr [ESP + 0x78]
texture_006975a0:
    FSTP dword ptr [ESP + 0x48]
texture_006975a4:
    FLD dword ptr [ESP + 0x48]
texture_006975a8:
    FISTP dword ptr [ESP + 0x44]
texture_006975ac:
    MOV EBX,dword ptr [ESP + 0x44]
texture_006975b0:
    INC EDX
texture_006975b1:
    INC ECX
texture_006975b2:
    MOV byte ptr [EDI + 0x1],BL
texture_006975b5:
    ADD EDI,0x2
texture_006975b8:
    INC EAX
texture_006975b9:
    CMP EDX,ESI
texture_006975bb:
    JGE texture_0069778a
texture_006975c1:
    TEST EDX,EDX
texture_006975c3:
    JZ texture_00697564
texture_006975c5:
    MOVZX EBP,byte ptr [ECX]
texture_006975c8:
    MOVZX EBX,byte ptr [ECX + -0x1]
texture_006975cc:
    SUB EBP,EBX
texture_006975ce:
    MOV dword ptr [ESP + 0x54],EBP
texture_006975d2:
    FILD dword ptr [ESP + 0x54]
texture_006975d6:
    FMUL dword ptr [ESP + 0x78]
texture_006975da:
    FSTP dword ptr [ESP + 0x40]
texture_006975de:
    FLD dword ptr [ESP + 0x40]
texture_006975e2:
    FISTP dword ptr [ESP + 0x30]
texture_006975e6:
    MOV EBX,dword ptr [ESP + 0x30]
texture_006975ea:
    MOV byte ptr [EDI],BL
texture_006975ec:
    JMP texture_0069758c
texture_006975ee:
    MOVSX EDX,word ptr [ESP + 0x2]
texture_006975f3:
    MOVSX EBX,word ptr [ESP]
texture_006975f7:
    ADD EBX,EBX
texture_006975f9:
    IMUL EBX,EDX
texture_006975fc:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00697602:
    MOV ESI,dword ptr [ECX]
texture_00697604:
    PUSH EBX
texture_00697605:
    CALL dword ptr [ESI + 0x10]
texture_00697608:
    MOV EBX,EAX
texture_0069760a:
    TEST EBX,EBX
texture_0069760c:
    JZ texture_0069795c
texture_00697612:
    MOVSX ESI,word ptr [ESP]
texture_00697616:
    MOVSX EDI,word ptr [ESP + 0x2]
texture_0069761b:
    MOV EAX,dword ptr [ESP + 0x8]
texture_0069761f:
    MOV dword ptr [ESP + 0x60],EBX
texture_00697623:
    LEA EDX,[EAX + 0x4]
texture_00697626:
    MOV dword ptr [ESP + 0x68],EDX
texture_0069762a:
    MOV EDX,ESI
texture_0069762c:
    NEG EDX
texture_0069762e:
    LEA EDX,[EDX + EAX*0x1 + 0x4]
texture_00697632:
    MOV EAX,ESI
texture_00697634:
    IMUL EAX,EDI
texture_00697637:
    ADD EDX,EAX
texture_00697639:
    XOR EAX,EAX
texture_0069763b:
    TEST EDI,EDI
texture_0069763d:
    JLE texture_00697923
texture_00697643:
    XOR ECX,ECX
texture_00697645:
    TEST ESI,ESI
texture_00697647:
    MOV dword ptr [ESP + 0x64],ECX
texture_0069764b:
    JLE texture_00697944
texture_00697651:
    MOV dword ptr [ESP + 0x6c],EAX
texture_00697655:
    MOV ECX,EBX
texture_00697657:
    MOV dword ptr [ESP + 0x70],EDI
texture_0069765b:
    MOV dword ptr [ESP + 0x7c],EBX
texture_0069765f:
    MOV dword ptr [ESP + 0x5c],EBP
texture_00697663:
    MOV EBX,dword ptr [ESP + 0x68]
texture_00697667:
    MOV EBP,dword ptr [ESP + 0x64]
texture_0069766b:
    MOVZX EDI,byte ptr [EBX]
texture_0069766e:
    MOVZX EAX,byte ptr [EBX + ESI*0x1 + -0x1]
texture_00697673:
    SUB EDI,EAX
texture_00697675:
    MOV dword ptr [ESP + 0x54],EDI
texture_00697679:
    FILD dword ptr [ESP + 0x54]
texture_0069767d:
    FMUL dword ptr [textureConstant009043a4]
texture_00697683:
    FSTP dword ptr [ESP + 0x18]
texture_00697687:
    FLD dword ptr [ESP + 0x18]
texture_0069768b:
    FISTP dword ptr [ESP + 0xc]
texture_0069768f:
    MOV EAX,dword ptr [ESP + 0xc]
texture_00697693:
    MOV byte ptr [ECX],AL
texture_00697695:
    MOVZX EDI,byte ptr [EBX]
texture_00697698:
    MOVZX EAX,byte ptr [EDX]
texture_0069769b:
    SUB EDI,EAX
texture_0069769d:
    MOV dword ptr [ESP + 0x54],EDI
texture_006976a1:
    FILD dword ptr [ESP + 0x54]
texture_006976a5:
    FMUL dword ptr [textureConstant009043a4]
texture_006976ab:
    FSTP dword ptr [ESP + 0x28]
texture_006976af:
    FLD dword ptr [ESP + 0x28]
texture_006976b3:
    FISTP dword ptr [ESP + 0x24]
texture_006976b7:
    MOV EAX,dword ptr [ESP + 0x24]
texture_006976bb:
    INC EBP
texture_006976bc:
    INC EBX
texture_006976bd:
    MOV byte ptr [ECX + 0x1],AL
texture_006976c0:
    ADD ECX,0x2
texture_006976c3:
    INC EDX
texture_006976c4:
    CMP EBP,ESI
texture_006976c6:
    JGE texture_006978f3
texture_006976cc:
    TEST EBP,EBP
texture_006976ce:
    JZ texture_0069766b
texture_006976d0:
    MOVZX EDI,byte ptr [EBX]
texture_006976d3:
    MOVZX EAX,byte ptr [EBX + -0x1]
texture_006976d7:
    SUB EDI,EAX
texture_006976d9:
    MOV dword ptr [ESP + 0x54],EDI
texture_006976dd:
    FILD dword ptr [ESP + 0x54]
texture_006976e1:
    FMUL dword ptr [textureConstant009043a4]
texture_006976e7:
    FSTP dword ptr [ESP + 0x20]
texture_006976eb:
    FLD dword ptr [ESP + 0x20]
texture_006976ef:
    FISTP dword ptr [ESP + 0x10]
texture_006976f3:
    MOV EAX,dword ptr [ESP + 0x10]
texture_006976f7:
    MOV byte ptr [ECX],AL
texture_006976f9:
    JMP texture_00697695
texture_006976fb:
    MOV EDX,dword ptr [EBP]
texture_006976fe:
    MOV ECX,EBP
texture_00697700:
    CALL dword ptr [EDX + 0x4]
texture_00697703:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00697709:
    MOV EAX,dword ptr [ECX]
texture_0069770b:
    PUSH dword ptr [ESP + 0x8]
texture_0069770f:
    CALL dword ptr [EAX + 0x24]
texture_00697712:
    MOVZX EAX,byte ptr [ESP + 0x98]
texture_0069771a:
    TEST EAX,EAX
texture_0069771c:
    JZ texture_0069774e
texture_0069771e:
    MOV ECX,offset textureText009fa26c
texture_00697723:
    MOV EDX,0xbb
texture_00697728:
    CALL textureDiagnosticContext
texture_0069772d:
    PUSH offset textureText009f8b00
texture_00697732:
    PUSH offset textureText009fa2a8
texture_00697737:
    PUSH 0xbb
texture_0069773c:
    PUSH offset textureText009fa26c
texture_00697741:
    PUSH offset textureText009bdd44
texture_00697746:
    CALL textureDiagnosticFatal
texture_0069774b:
    ADD ESP,0x14
texture_0069774e:
    XOR EAX,EAX
texture_00697750:
    ADD ESP,0x80
texture_00697756:
    POP EBX
texture_00697757:
    POP EBP
texture_00697758:
    POP ESI
texture_00697759:
    POP EDI
texture_0069775a:
    RET 0x8
texture_0069775d:
    MOV dword ptr [ESP + 0x8],EAX
texture_00697761:
    MOV ECX,offset textureText009fa26c
texture_00697766:
    MOV EDX,0xad
texture_0069776b:
    CALL textureDiagnosticContext
texture_00697770:
    MOV EAX,dword ptr [ESP + 0x94]
texture_00697777:
    PUSH EAX
texture_00697778:
    PUSH offset textureText009fa290
texture_0069777d:
    CALL textureDiagnosticFatal
texture_00697782:
    ADD ESP,0x8
texture_00697785:
    JMP texture_00697426
texture_0069778a:
    MOV EDX,dword ptr [ESP + 0x70]
texture_0069778e:
    MOV EBP,dword ptr [ESP + 0x64]
texture_00697792:
    TEST EDX,EDX
texture_00697794:
    JNZ texture_0069779a
texture_00697796:
    MOV EAX,ECX
texture_00697798:
    SUB EAX,ESI
texture_0069779a:
    INC EDX
texture_0069779b:
    CMP EDX,EBP
texture_0069779d:
    JGE texture_006977b2
texture_0069779f:
    TEST ESI,ESI
texture_006977a1:
    JLE texture_00697792
texture_006977a3:
    MOV dword ptr [ESP + 0x70],EDX
texture_006977a7:
    XOR EDX,EDX
texture_006977a9:
    MOV dword ptr [ESP + 0x64],EBP
texture_006977ad:
    JMP texture_00697564
texture_006977b2:
    MOV EBX,dword ptr [ESP + 0x6c]
texture_006977b6:
    MOV ECX,dword ptr [ESP + 0x5c]
texture_006977ba:
    MOV EAX,dword ptr [ECX]
texture_006977bc:
    LEA EDI,[ESI + ESI*0x1]
texture_006977bf:
    PUSH 0x0
texture_006977c1:
    PUSH EBX
texture_006977c2:
    PUSH EDI
texture_006977c3:
    MOV EDI,dword ptr [ESP + 0x6c]
texture_006977c7:
    PUSH EDI
texture_006977c8:
    CALL dword ptr [EAX + 0x3c]
texture_006977cb:
    SAR ESI,0x1
texture_006977cd:
    TEST ESI,ESI
texture_006977cf:
    JNZ texture_006977d6
texture_006977d1:
    MOV ESI,0x1
texture_006977d6:
    SAR EBP,0x1
texture_006977d8:
    TEST EBP,EBP
texture_006977da:
    JNZ texture_006977e1
texture_006977dc:
    MOV EBP,0x1
texture_006977e1:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV EDI,dword ptr [EDX]
    POP EDX
texture_006977e7:
    MOV EDX,ESI
texture_006977e9:
    PUSH EDI
texture_006977ea:
    PUSH EDI
texture_006977eb:
    PUSH EBP
texture_006977ec:
    LEA ECX,[ESP + 0x14]
texture_006977f0:
    CALL textureResizeGrayAndRelease
texture_006977f5:
    TEST EAX,EAX
texture_006977f7:
    JZ texture_00697846
texture_006977f9:
    INC EBX
texture_006977fa:
    MOV ECX,dword ptr [ESP + 0x68]
texture_006977fe:
    CMP EBX,ECX
texture_00697800:
    FLD dword ptr [ESP + 0x74]
texture_00697804:
    FMUL dword ptr [textureConstant009043ac]
texture_0069780a:
    FSTP dword ptr [ESP + 0x74]
texture_0069780e:
    JL texture_00697514
texture_00697814:
    MOV EDI,dword ptr [ESP + 0x60]
texture_00697818:
    MOV EBP,dword ptr [ESP + 0x5c]
texture_0069781c:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00697822:
    MOV EDX,dword ptr [ECX]
texture_00697824:
    PUSH EDI
texture_00697825:
    CALL dword ptr [EDX + 0x24]
texture_00697828:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_0069782e:
    MOV EDX,dword ptr [ECX]
texture_00697830:
    PUSH dword ptr [ESP + 0x8]
texture_00697834:
    CALL dword ptr [EDX + 0x24]
texture_00697837:
    MOV EAX,EBP
texture_00697839:
    ADD ESP,0x80
texture_0069783f:
    POP EBX
texture_00697840:
    POP EBP
texture_00697841:
    POP ESI
texture_00697842:
    POP EDI
texture_00697843:
    RET 0x8
texture_00697846:
    MOV ECX,offset textureText009fa26c
texture_0069784b:
    MOV EDX,0xca
texture_00697850:
    CALL textureDiagnosticContext
texture_00697855:
    PUSH offset textureText009fa2d0
texture_0069785a:
    PUSH offset textureText009fa2a8
texture_0069785f:
    PUSH 0xca
texture_00697864:
    PUSH offset textureText009fa26c
texture_00697869:
    PUSH offset textureText009bdd44
texture_0069786e:
    CALL textureDiagnosticFatal
texture_00697873:
    ADD ESP,0x14
texture_00697876:
    JMP texture_006977f9
texture_00697878:
    MOV dword ptr [ESP + 0x70],EDI
texture_0069787c:
    MOV EDI,dword ptr [ESP + 0x7c]
texture_00697880:
    MOV dword ptr [ESP + 0x6c],EBX
texture_00697884:
    MOV dword ptr [ESP + 0x64],EBP
texture_00697888:
    FSTP dword ptr [ESP + 0x78]
texture_0069788c:
    JMP texture_0069778a
texture_00697891:
    MOV EDX,dword ptr [EBP]
texture_00697894:
    MOV ECX,EBP
texture_00697896:
    CALL dword ptr [EDX + 0x4]
texture_00697899:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_0069789f:
    MOV EAX,dword ptr [ECX]
texture_006978a1:
    PUSH dword ptr [ESP + 0x8]
texture_006978a5:
    CALL dword ptr [EAX + 0x24]
texture_006978a8:
    MOVZX EAX,byte ptr [ESP + 0x98]
texture_006978b0:
    TEST EAX,EAX
texture_006978b2:
    JZ texture_006978e4
texture_006978b4:
    MOV ECX,offset textureText009fa26c
texture_006978b9:
    MOV EDX,0xc1
texture_006978be:
    CALL textureDiagnosticContext
texture_006978c3:
    PUSH offset textureText009fa2cc
texture_006978c8:
    PUSH offset textureText009fa2a8
texture_006978cd:
    PUSH 0xc1
texture_006978d2:
    PUSH offset textureText009fa26c
texture_006978d7:
    PUSH offset textureText009bdd44
texture_006978dc:
    CALL textureDiagnosticFatal
texture_006978e1:
    ADD ESP,0x14
texture_006978e4:
    XOR EAX,EAX
texture_006978e6:
    ADD ESP,0x80
texture_006978ec:
    POP EBX
texture_006978ed:
    POP EBP
texture_006978ee:
    POP ESI
texture_006978ef:
    POP EDI
texture_006978f0:
    RET 0x8
texture_006978f3:
    MOV EAX,dword ptr [ESP + 0x6c]
texture_006978f7:
    MOV EBP,dword ptr [ESP + 0x70]
texture_006978fb:
    TEST EAX,EAX
texture_006978fd:
    JNZ texture_00697903
texture_006978ff:
    MOV EDX,EBX
texture_00697901:
    SUB EDX,ESI
texture_00697903:
    INC EAX
texture_00697904:
    CMP EAX,EBP
texture_00697906:
    JGE texture_0069791b
texture_00697908:
    TEST ESI,ESI
texture_0069790a:
    JLE texture_006978fb
texture_0069790c:
    MOV dword ptr [ESP + 0x6c],EAX
texture_00697910:
    MOV dword ptr [ESP + 0x70],EBP
texture_00697914:
    XOR EBP,EBP
texture_00697916:
    JMP texture_0069766b
texture_0069791b:
    MOV EBX,dword ptr [ESP + 0x7c]
texture_0069791f:
    MOV EBP,dword ptr [ESP + 0x5c]
texture_00697923:
    MOV EDX,dword ptr [EBP]
texture_00697926:
    ADD ESI,ESI
texture_00697928:
    MOV ECX,EBP
texture_0069792a:
    PUSH 0x1
texture_0069792c:
    PUSH 0x0
texture_0069792e:
    PUSH ESI
texture_0069792f:
    PUSH EBX
texture_00697930:
    CALL dword ptr [EDX + 0x3c]
texture_00697933:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00697939:
    MOV EDX,dword ptr [ECX]
texture_0069793b:
    PUSH EBX
texture_0069793c:
    CALL dword ptr [EDX + 0x24]
texture_0069793f:
    JMP texture_00697828
texture_00697944:
    MOV dword ptr [ESP + 0x6c],EAX
texture_00697948:
    MOV ECX,EBX
texture_0069794a:
    MOV dword ptr [ESP + 0x70],EDI
texture_0069794e:
    MOV dword ptr [ESP + 0x7c],EBX
texture_00697952:
    MOV dword ptr [ESP + 0x5c],EBP
texture_00697956:
    MOV EBX,dword ptr [ESP + 0x68]
texture_0069795a:
    JMP texture_006978f3
texture_0069795c:
    MOV EDX,dword ptr [EBP]
texture_0069795f:
    MOV ECX,EBP
texture_00697961:
    CALL dword ptr [EDX + 0x4]
texture_00697964:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_0069796a:
    MOV EAX,dword ptr [ECX]
texture_0069796c:
    PUSH dword ptr [ESP + 0x8]
texture_00697970:
    CALL dword ptr [EAX + 0x24]
texture_00697973:
    MOVZX EAX,byte ptr [ESP + 0x98]
texture_0069797b:
    TEST EAX,EAX
texture_0069797d:
    JZ texture_006979af
texture_0069797f:
    MOV ECX,offset textureText009fa26c
texture_00697984:
    MOV EDX,0xcf
texture_00697989:
    CALL textureDiagnosticContext
texture_0069798e:
    PUSH offset textureText009fa2cc
texture_00697993:
    PUSH offset textureText009fa2a8
texture_00697998:
    PUSH 0xcf
texture_0069799d:
    PUSH offset textureText009fa26c
texture_006979a2:
    PUSH offset textureText009bdd44
texture_006979a7:
    CALL textureDiagnosticFatal
texture_006979ac:
    ADD ESP,0x14
texture_006979af:
    XOR EAX,EAX
texture_006979b1:
    ADD ESP,0x80
texture_006979b7:
    POP EBX
texture_006979b8:
    POP EBP
texture_006979b9:
    POP ESI
texture_006979ba:
    POP EDI
texture_006979bb:
    RET 0x8
texture_006979be:
    MOV ECX,offset textureText009fa26c
texture_006979c3:
    MOV EDX,0xb8
texture_006979c8:
    CALL textureDiagnosticContext
texture_006979cd:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_006979d3:
    MOV EDX,dword ptr [ECX]
texture_006979d5:
    CALL dword ptr [EDX + 0x10]
texture_006979d8:
    PUSH EAX
texture_006979d9:
    PUSH offset textureText009be0b8
texture_006979de:
    CALL textureDiagnosticFatal
texture_006979e3:
    ADD ESP,0x8
texture_006979e6:
    JMP texture_0069748a
texture_006979eb:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b6a28]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_006979f1:
    MOV EAX,dword ptr [ECX]
texture_006979f3:
    PUSH dword ptr [ESP + 0x8]
texture_006979f7:
    CALL dword ptr [EAX + 0x24]
texture_006979fa:
    MOVZX EAX,byte ptr [ESP + 0x98]
texture_00697a02:
    TEST EAX,EAX
texture_00697a04:
    JZ texture_00697a2e
texture_00697a06:
    MOV ECX,offset textureText009fa26c
texture_00697a0b:
    MOV EDX,0xb2
texture_00697a10:
    CALL textureDiagnosticContext
texture_00697a15:
    PUSH EDX
    MOV EDX,dword ptr [textureGlobal009b560c]
    MOV ECX,dword ptr [EDX]
    POP EDX
texture_00697a1b:
    MOV EAX,dword ptr [ECX]
texture_00697a1d:
    CALL dword ptr [EAX + 0x10]
texture_00697a20:
    PUSH EAX
texture_00697a21:
    PUSH offset textureText009be0b8
texture_00697a26:
    CALL textureDiagnosticFatal
texture_00697a2b:
    ADD ESP,0x8
texture_00697a2e:
    XOR EAX,EAX
texture_00697a30:
    ADD ESP,0x80
texture_00697a36:
    POP EBX
texture_00697a37:
    POP EBP
texture_00697a38:
    POP ESI
texture_00697a39:
    POP EDI
texture_00697a3a:
    RET 0x8
texture_00697a3d:
    FSTP ST(0)
texture_00697a3f:
    JMP texture_0069781c
texture_00697a44:
    FSTP ST(0)
texture_00697a46:
    JMP texture_006977b6
