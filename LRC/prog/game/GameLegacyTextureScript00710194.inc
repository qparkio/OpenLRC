//Native 00710194 from output/garage_legacy_material_factory_and_trash_configuration; complete source body and original ownership.
script_00710194:
    PUSH EBP
script_00710195:
    MOV EBP,ESP
script_00710197:
    PUSH -0x1
script_00710199:
    PUSH offset lrcTextureScriptHandler00710194
script_0071019e:
    MOV EAX,FS:[0x0]
script_007101a4:
    PUSH EAX
script_007101a5:
    MOV dword ptr FS:[0x0],ESP
script_007101ac:
    SUB ESP,0xe4
script_007101b2:
    MOV dword ptr [EBP + -0x10],ESP
script_007101b5:
    MOV dword ptr [EBP + -0x28],EDI
script_007101b8:
    MOV dword ptr [EBP + -0x24],ESI
script_007101bb:
    MOV dword ptr [EBP + -0x20],EBX
script_007101be:
    MOV dword ptr [EBP + -0x14],EDX
script_007101c1:
    MOV dword ptr [EBP + -0x18],ECX
script_007101c4:
    LEA EAX,[EBP + -0x40]
script_007101c7:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b6a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_007101cd:
    MOV dword ptr [EBP + -0x80],EAX
script_007101d0:
    MOV EAX,0x0
script_007101d5:
    MOV dword ptr [EBP + -0x38],EAX
script_007101d8:
    MOV dword ptr [EBP + -0x3c],EAX
script_007101db:
    MOV dword ptr [EBP + -0x40],EAX
script_007101de:
    MOV dword ptr [EBP + -0x34],EDX
script_007101e1:
    MOV dword ptr [EBP + -0x4],0x0
script_007101e8:
    MOV EAX,ECX
script_007101ea:
    TEST EAX,EAX
script_007101ec:
    JZ script_00710252
script_007101f2:
    MOV EDI,EAX
script_007101f4:
    XOR EAX,EAX
script_007101f6:
    MOV DH,byte ptr [EDI]
script_007101f8:
    MOV ECX,EDI
script_007101fa:
    TEST DH,DH
script_007101fc:
    JZ script_00710206
script_007101fe:
    INC ECX
script_007101ff:
    INC EAX
script_00710200:
    MOV DL,byte ptr [ECX]
script_00710202:
    TEST DL,DL
script_00710204:
    JNZ script_007101fe
script_00710206:
    MOV ESI,EAX
script_00710208:
    INC ESI
script_00710209:
    CMP ESI,dword ptr [EBP + -0x40]
script_0071020c:
    JG script_00710216
script_0071020e:
    MOV dword ptr [EBP + -0x3c],ESI
script_00710211:
    MOV EBX,dword ptr [EBP + -0x38]
script_00710214:
    JMP script_00710244
script_00710216:
    MOV ECX,dword ptr [EBP + -0x34]
script_00710219:
    MOV EDX,dword ptr [ECX]
script_0071021b:
    MOV dword ptr [EBP + -0x1c],ECX
script_0071021e:
    PUSH ESI
script_0071021f:
    PUSH dword ptr [EBP + -0x38]
script_00710222:
    CALL dword ptr [EDX + 0x20]
script_00710225:
    MOV EBX,EAX
script_00710227:
    MOV ECX,dword ptr [EBP + -0x1c]
script_0071022a:
    MOV EDX,dword ptr [ECX]
script_0071022c:
    PUSH EBX
script_0071022d:
    CALL dword ptr [EDX + 0x8]
script_00710230:
    TEST EBX,EBX
script_00710232:
    JZ script_00710252
script_00710238:
    MOV dword ptr [EBP + -0x3c],ESI
script_0071023b:
    SHR EAX,0x0
script_0071023e:
    MOV dword ptr [EBP + -0x40],EAX
script_00710241:
    MOV dword ptr [EBP + -0x38],EBX
script_00710244:
    PUSH ESI
script_00710245:
    MOV EDX,dword ptr [EBP + -0x18]
script_00710248:
    PUSH EDX
script_00710249:
    PUSH EBX
script_0071024a:
    CALL scriptCopyBytes
script_0071024f:
    ADD ESP,0xc
script_00710252:
    MOV dword ptr [EBP + -0x4],0x1
script_00710259:
    LEA ECX,[EBP + -0x50]
script_0071025c:
    LEA EDX,[EBP + -0x40]
script_0071025f:
    CALL ResolveLegacyTextureFilename
script_00710264:
    MOV dword ptr [EBP + -0x2c],0x1
script_0071026b:
    MOV dword ptr [EBP + -0x4],0x2
script_00710272:
    LEA EAX,[EBP + -0x40]
script_00710275:
    MOV dword ptr [EBP + -0x30],EAX
script_00710278:
    MOV dword ptr [EBP + -0x4],0x3
script_0071027f:
    MOV dword ptr [EBP + -0x4],0x2
script_00710286:
    MOV EAX,dword ptr [EBP + -0x38]
script_00710289:
    TEST EAX,EAX
script_0071028b:
    JZ script_00710296
script_0071028d:
    MOV ECX,dword ptr [EBP + -0x34]
script_00710290:
    MOV EDX,dword ptr [ECX]
script_00710292:
    PUSH EAX
script_00710293:
    CALL dword ptr [EDX + 0x24]
script_00710296:
    MOV EAX,dword ptr [EBP + -0x14]
script_00710299:
    TEST EAX,EAX
script_0071029b:
    JZ script_007102b1
script_0071029d:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b24c0]
    MOV EAX,[EDX]
    POP EDX
script_007102a2:
    MOV ECX,dword ptr [EBP + -0x14]
script_007102a5:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b24c4]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_007102ab:
    MOV dword ptr [ECX + 0x4],EAX
script_007102ae:
    MOV dword ptr [ECX + 0x8],EDX
script_007102b1:
    MOV ECX,dword ptr [EBP + -0x48]
script_007102b4:
    TEST ECX,ECX
script_007102b6:
    JZ script_00710a4d
script_007102bc:
    CMP dword ptr [EBP + -0x4c],0x0
script_007102c0:
    JLE script_00710a4d
script_007102c6:
    CALL scriptFileExtension
script_007102cb:
    MOV dword ptr [EBP + -0x18],EAX
script_007102ce:
    TEST EAX,EAX
script_007102d0:
    JZ script_00710895
script_007102d6:
    PUSH offset scriptText00a022e0
script_007102db:
    PUSH EAX
script_007102dc:
    CALL scriptCompareInsensitive
script_007102e1:
    ADD ESP,0x8
script_007102e4:
    TEST EAX,EAX
script_007102e6:
    JNZ script_00710354
script_007102e8:
    MOV ECX,dword ptr [EBP + -0x48]
script_007102eb:
    TEST ECX,ECX
script_007102ed:
    JZ script_007107cf
script_007102f3:
    CMP dword ptr [EBP + -0x4c],0x0
script_007102f7:
    JLE script_007107cf
script_007102fd:
    MOVZX EAX,byte ptr [EBP + 0x8]
script_00710301:
    MOV EDX,dword ptr [EBP + -0x14]
script_00710304:
    PUSH EAX
script_00710305:
    CALL scriptNative00710a58
script_0071030a:
    MOV dword ptr [EBP + -0x1c],EAX
script_0071030d:
    MOV dword ptr [EBP + -0x2c],0x0
script_00710314:
    LEA EAX,[EBP + -0x50]
script_00710317:
    MOV dword ptr [EBP + -0x68],EAX
script_0071031a:
    MOV dword ptr [EBP + -0x4],0xd
script_00710321:
    MOV dword ptr [EBP + -0x4],0x2
script_00710328:
    MOV EAX,dword ptr [EBP + -0x48]
script_0071032b:
    TEST EAX,EAX
script_0071032d:
    JZ script_00710338
script_0071032f:
    MOV ECX,dword ptr [EBP + -0x44]
script_00710332:
    MOV EDX,dword ptr [ECX]
script_00710334:
    PUSH EAX
script_00710335:
    CALL dword ptr [EDX + 0x24]
script_00710338:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071033b:
    MOV EDI,dword ptr [EBP + -0x28]
script_0071033e:
    MOV ESI,dword ptr [EBP + -0x24]
script_00710341:
    MOV EBX,dword ptr [EBP + -0x20]
script_00710344:
    MOV ECX,dword ptr [EBP + -0xc]
script_00710347:
    MOV dword ptr FS:[0x0],ECX
script_0071034e:
    MOV ESP,EBP
script_00710350:
    POP EBP
script_00710351:
    RET 0x4
script_00710354:
    LEA EAX,[EBP - 0x90]
script_0071035a:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_00710360:
    MOV EDX,0x0
script_00710365:
    MOV dword ptr [EBP + -0x78],EAX
script_00710368:
    MOV dword ptr [EBP + -0x74],ECX
script_0071036b:
    MOV dword ptr [EBP - 0x88],EDX
script_00710371:
    MOV dword ptr [EBP - 0x8c],EDX
script_00710377:
    MOV dword ptr [EBP - 0x90],EDX
script_0071037d:
    MOV dword ptr [EBP - 0x84],ECX
script_00710383:
    MOV dword ptr [EBP + -0x4],0x8
script_0071038a:
    CMP dword ptr [EBP + -0x74],0x0
script_0071038e:
    JZ script_0071080b
script_00710394:
    MOV dword ptr [EBP + -0x5c],0x1
script_0071039b:
    MOV dword ptr [EBP + -0x4],0x9
script_007103a2:
    MOV EDX,dword ptr [EBP + -0x48]
script_007103a5:
    TEST EDX,EDX
script_007103a7:
    JZ script_00710801
script_007103ad:
    CMP dword ptr [EBP + -0x4c],0x0
script_007103b1:
    JLE script_00710801
script_007103b7:
    MOV ECX,EDX
script_007103b9:
    TEST EDX,EDX
script_007103bb:
    JZ script_007107f7
script_007103c1:
    CMP dword ptr [EBP + -0x4c],0x0
script_007103c5:
    JLE script_007107f7
script_007103cb:
    MOV EAX,dword ptr [EBP + -0x18]
script_007103ce:
    SUB EAX,EDX
script_007103d0:
    PUSH EAX
script_007103d1:
    PUSH ECX
script_007103d2:
    LEA ECX,[EBP - 0x90]
script_007103d8:
    CALL AppendLegacyTextureBytes
script_007103dd:
    PUSH offset scriptText00a022e0
script_007103e2:
    LEA ECX,[EBP - 0x90]
script_007103e8:
    CALL scriptNative00795a68
script_007103ed:
    MOV ECX,offset scriptText00a04d40
script_007103f2:
    MOV EDX,0x2f2
script_007103f7:
    CALL scriptLoadingSource
script_007103fc:
    MOV ECX,dword ptr [EBP - 0x88]
script_00710402:
    TEST ECX,ECX
script_00710404:
    JZ script_007107ed
script_0071040a:
    CMP dword ptr [EBP - 0x8c],0x0
script_00710411:
    JLE script_007107ed
script_00710417:
    XOR EDX,EDX
script_00710419:
    CALL scriptFileExists
script_0071041e:
    TEST EAX,EAX
script_00710420:
    JNZ script_00710723
script_00710426:
    LEA EAX,[EBP - 0x90]
script_0071042c:
    MOV dword ptr [EBP + -0x70],EAX
script_0071042f:
    MOV dword ptr [EBP + -0x4],0xc
script_00710436:
    MOV dword ptr [EBP + -0x4],0x2
script_0071043d:
    MOV EAX,dword ptr [EBP - 0x88]
script_00710443:
    TEST EAX,EAX
script_00710445:
    JZ script_00710453
script_00710447:
    MOV ECX,dword ptr [EBP - 0x84]
script_0071044d:
    MOV EDX,dword ptr [ECX]
script_0071044f:
    PUSH EAX
script_00710450:
    CALL dword ptr [EDX + 0x24]
script_00710453:
    PUSH EDX
    MOV EDX,dword ptr [scriptDdsMethods]
    MOV dword ptr [EBP - 0xac],EDX
    POP EDX
script_0071045d:
    XOR EAX,EAX
script_0071045f:
    MOV EDX,dword ptr [EBP + -0x14]
script_00710462:
    MOV dword ptr [EBP - 0xa0],0x4c0
script_0071046c:
    TEST EDX,EDX
script_0071046e:
    MOV dword ptr [EBP - 0x9c],EAX
script_00710474:
    MOV dword ptr [EBP - 0xa4],EAX
script_0071047a:
    MOV dword ptr [EBP - 0xa8],EAX
script_00710480:
    JNZ script_0071048b
script_00710482:
    LEA EAX,[EBP - 0xac]
script_00710488:
    MOV dword ptr [EBP + -0x14],EAX
script_0071048b:
    MOV ECX,offset scriptText00a04d40
script_00710490:
    MOV EDX,0x2fd
script_00710495:
    CALL scriptLoadingSource
script_0071049a:
    MOV dword ptr [EBP + -0x54],0x0
script_007104a1:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a30]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_007104a7:
    MOV EAX,dword ptr [ECX]
script_007104a9:
    PUSH 0x24
script_007104ab:
    CALL dword ptr [EAX + 0x10]
script_007104ae:
    MOV dword ptr [EBP + -0x18],EAX
script_007104b1:
    MOV dword ptr [EBP - 0x94],EAX
script_007104b7:
    MOV dword ptr [EBP + -0x58],0x0
script_007104be:
    MOV dword ptr [EBP + -0x4],0xe
script_007104c5:
    TEST EAX,EAX
script_007104c7:
    JZ script_0071051b
script_007104c9:
    MOV EAX,0x1
script_007104ce:
    MOV EDX,dword ptr [EBP + -0x18]
script_007104d1:
    MOV dword ptr [EBP + -0x54],EAX
script_007104d4:
    MOV dword ptr [EBP + -0x58],EAX
script_007104d7:
    MOV dword ptr [EBP + -0x60],EDX
script_007104da:
    CALL scriptScoreAllocator
script_007104df:
    MOV EDX,0x0
script_007104e4:
    MOV ECX,dword ptr [EBP + -0x18]
script_007104e7:
    MOV dword ptr [ECX + 0x8],EDX
script_007104ea:
    MOV dword ptr [ECX + 0x4],EDX
script_007104ed:
    MOV dword ptr [ECX],EDX
script_007104ef:
    MOV dword ptr [ECX + 0xc],EAX
script_007104f2:
    MOV dword ptr [EBP + -0x4],0xf
script_007104f9:
    CALL scriptScoreAllocator
script_007104fe:
    XOR ECX,ECX
script_00710500:
    MOV EDX,dword ptr [EBP + -0x18]
script_00710503:
    MOV dword ptr [EDX + 0x18],ECX
script_00710506:
    MOV dword ptr [EDX + 0x14],ECX
script_00710509:
    MOV dword ptr [EDX + 0x10],ECX
script_0071050c:
    MOV dword ptr [EDX + 0x1c],EAX
script_0071050f:
    MOV dword ptr [EDX + 0x20],0x41c80000
script_00710516:
    MOV dword ptr [EBP + -0x54],ECX
script_00710519:
    JMP script_00710520
script_0071051b:
    XOR EAX,EAX
script_0071051d:
    MOV dword ptr [EBP + -0x18],EAX
script_00710520:
    MOV dword ptr [EBP + -0x4],0x2
script_00710527:
    MOV EAX,dword ptr [EBP + -0x18]
script_0071052a:
    TEST EAX,EAX
script_0071052c:
    JNZ script_007105b3
script_00710532:
    MOVZX EAX,byte ptr [EBP + 0x8]
script_00710536:
    TEST EAX,EAX
script_00710538:
    JZ script_0071056a
script_0071053a:
    MOV ECX,offset scriptText00a04d40
script_0071053f:
    MOV EDX,0x300
script_00710544:
    CALL scriptDiagnosticContext
script_00710549:
    PUSH offset scriptText009f8b00
script_0071054e:
    PUSH offset scriptText00a04f10
script_00710553:
    PUSH 0x300
script_00710558:
    PUSH offset scriptText00a04d40
script_0071055d:
    PUSH offset scriptText009bdd44
script_00710562:
    CALL scriptDiagnosticFatal
script_00710567:
    ADD ESP,0x14
script_0071056a:
    MOV dword ptr [EBP + -0x2c],0x0
script_00710571:
    LEA EAX,[EBP + -0x50]
script_00710574:
    MOV dword ptr [EBP - 0xb0],EAX
script_0071057a:
    MOV dword ptr [EBP + -0x4],0x10
script_00710581:
    MOV dword ptr [EBP + -0x4],0x2
script_00710588:
    MOV EAX,dword ptr [EBP + -0x48]
script_0071058b:
    TEST EAX,EAX
script_0071058d:
    JZ script_00710598
script_0071058f:
    MOV ECX,dword ptr [EBP + -0x44]
script_00710592:
    MOV EDX,dword ptr [ECX]
script_00710594:
    PUSH EAX
script_00710595:
    CALL dword ptr [EDX + 0x24]
script_00710598:
    XOR EAX,EAX
script_0071059a:
    MOV EDI,dword ptr [EBP + -0x28]
script_0071059d:
    MOV ESI,dword ptr [EBP + -0x24]
script_007105a0:
    MOV EBX,dword ptr [EBP + -0x20]
script_007105a3:
    MOV ECX,dword ptr [EBP + -0xc]
script_007105a6:
    MOV dword ptr FS:[0x0],ECX
script_007105ad:
    MOV ESP,EBP
script_007105af:
    POP EBP
script_007105b0:
    RET 0x4
script_007105b3:
    MOV ECX,offset scriptText00a04d40
script_007105b8:
    MOV EDX,0x303
script_007105bd:
    CALL scriptLoadingSource
script_007105c2:
    MOV EBX,dword ptr [EBP + -0x48]
script_007105c5:
    TEST EBX,EBX
script_007105c7:
    JZ script_007107d9
script_007105cd:
    CMP dword ptr [EBP + -0x4c],0x0
script_007105d1:
    JLE script_007107d9
script_007105d7:
    MOV ECX,dword ptr [EBP + -0x14]
script_007105da:
    MOV EDX,dword ptr [ECX]
script_007105dc:
    MOVZX EAX,byte ptr [EBP + 0x8]
script_007105e0:
    PUSH EAX
script_007105e1:
    PUSH EBX
script_007105e2:
    CALL dword ptr [EDX]
script_007105e4:
    MOV EBX,EAX
script_007105e6:
    MOV ECX,offset scriptText00a04d40
script_007105eb:
    MOV EDX,0x305
script_007105f0:
    CALL scriptLoadingSource
script_007105f5:
    TEST EBX,EBX
script_007105f7:
    JNZ script_0071064c
script_007105f9:
    PUSH 0x1
script_007105fb:
    MOV ECX,dword ptr [EBP + -0x18]
script_007105fe:
    CALL scriptDestroyAnimation
script_00710603:
    MOV dword ptr [EBP + -0x2c],0x0
script_0071060a:
    LEA EAX,[EBP + -0x50]
script_0071060d:
    MOV dword ptr [EBP - 0xd8],EAX
script_00710613:
    MOV dword ptr [EBP + -0x4],0x11
script_0071061a:
    MOV dword ptr [EBP + -0x4],0x2
script_00710621:
    MOV EAX,dword ptr [EBP + -0x48]
script_00710624:
    TEST EAX,EAX
script_00710626:
    JZ script_00710631
script_00710628:
    MOV ECX,dword ptr [EBP + -0x44]
script_0071062b:
    MOV EDX,dword ptr [ECX]
script_0071062d:
    PUSH EAX
script_0071062e:
    CALL dword ptr [EDX + 0x24]
script_00710631:
    XOR EAX,EAX
script_00710633:
    MOV EDI,dword ptr [EBP + -0x28]
script_00710636:
    MOV ESI,dword ptr [EBP + -0x24]
script_00710639:
    MOV EBX,dword ptr [EBP + -0x20]
script_0071063c:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071063f:
    MOV dword ptr FS:[0x0],ECX
script_00710646:
    MOV ESP,EBP
script_00710648:
    POP EBP
script_00710649:
    RET 0x4
script_0071064c:
    MOV EDX,dword ptr [EBP + -0x18]
script_0071064f:
    CMP dword ptr [EDX],0x0
script_00710652:
    JLE script_0071065d
script_00710654:
    MOV dword ptr [EDX + 0x4],0x1
script_0071065b:
    JMP script_0071068c
script_0071065d:
    MOV EDI,dword ptr [EDX + 0xc]
script_00710660:
    MOV ESI,dword ptr [EDI]
script_00710662:
    PUSH 0x4
script_00710664:
    MOV ECX,EDI
script_00710666:
    PUSH dword ptr [EDX + 0x8]
script_00710669:
    CALL dword ptr [ESI + 0x20]
script_0071066c:
    MOV ESI,EAX
script_0071066e:
    MOV EDX,dword ptr [EDI]
script_00710670:
    MOV ECX,EDI
script_00710672:
    PUSH ESI
script_00710673:
    CALL dword ptr [EDX + 0x8]
script_00710676:
    TEST ESI,ESI
script_00710678:
    JZ script_0071068c
script_0071067a:
    MOV EDX,dword ptr [EBP + -0x18]
script_0071067d:
    SHR EAX,0x2
script_00710680:
    MOV dword ptr [EDX + 0x4],0x1
script_00710687:
    MOV dword ptr [EDX],EAX
script_00710689:
    MOV dword ptr [EDX + 0x8],ESI
script_0071068c:
    MOV EDX,dword ptr [EBP + -0x18]
script_0071068f:
    LEA EDI,[EDX + 0x10]
script_00710692:
    CMP dword ptr [EDX + 0x10],0x0
script_00710696:
    JLE script_007106a1
script_00710698:
    MOV dword ptr [EDI + 0x4],0x1
script_0071069f:
    JMP script_007106cf
script_007106a1:
    MOV ECX,dword ptr [EDI + 0xc]
script_007106a4:
    MOV EDX,dword ptr [ECX]
script_007106a6:
    MOV dword ptr [EBP + -0x1c],ECX
script_007106a9:
    PUSH 0x4
script_007106ab:
    PUSH dword ptr [EDI + 0x8]
script_007106ae:
    CALL dword ptr [EDX + 0x20]
script_007106b1:
    MOV ESI,EAX
script_007106b3:
    MOV ECX,dword ptr [EBP + -0x1c]
script_007106b6:
    MOV EDX,dword ptr [ECX]
script_007106b8:
    PUSH ESI
script_007106b9:
    CALL dword ptr [EDX + 0x8]
script_007106bc:
    TEST ESI,ESI
script_007106be:
    JZ script_007106cf
script_007106c0:
    MOV dword ptr [EDI + 0x4],0x1
script_007106c7:
    SHR EAX,0x2
script_007106ca:
    MOV dword ptr [EDI],EAX
script_007106cc:
    MOV dword ptr [EDI + 0x8],ESI
script_007106cf:
    MOV EDX,dword ptr [EBP + -0x18]
script_007106d2:
    MOV ECX,dword ptr [EDX + 0x8]
script_007106d5:
    LEA ESI,[EBP + -0x50]
script_007106d8:
    MOV dword ptr [ECX],EBX
script_007106da:
    MOV EAX,dword ptr [EDI + 0x8]
script_007106dd:
    MOV dword ptr [EAX],0x0
script_007106e3:
    MOV dword ptr [EBP - 0x98],ESI
script_007106e9:
    MOV dword ptr [EBP + -0x4],0x12
script_007106f0:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_007106f7:
    MOV EAX,dword ptr [EBP + -0x48]
script_007106fa:
    TEST EAX,EAX
script_007106fc:
    JZ script_00710707
script_007106fe:
    MOV ECX,dword ptr [EBP + -0x44]
script_00710701:
    MOV EDX,dword ptr [ECX]
script_00710703:
    PUSH EAX
script_00710704:
    CALL dword ptr [EDX + 0x24]
script_00710707:
    MOV EAX,dword ptr [EBP + -0x18]
script_0071070a:
    MOV EDI,dword ptr [EBP + -0x28]
script_0071070d:
    MOV ESI,dword ptr [EBP + -0x24]
script_00710710:
    MOV EBX,dword ptr [EBP + -0x20]
script_00710713:
    MOV ECX,dword ptr [EBP + -0xc]
script_00710716:
    MOV dword ptr FS:[0x0],ECX
script_0071071d:
    MOV ESP,EBP
script_0071071f:
    POP EBP
script_00710720:
    RET 0x4
script_00710723:
    MOV ECX,dword ptr [EBP - 0x88]
script_00710729:
    TEST ECX,ECX
script_0071072b:
    JZ script_007107e3
script_00710731:
    CMP dword ptr [EBP - 0x8c],0x0
script_00710738:
    JLE script_007107e3
script_0071073e:
    MOVZX EAX,byte ptr [EBP + 0x8]
script_00710742:
    MOV EDX,dword ptr [EBP + -0x14]
script_00710745:
    PUSH EAX
script_00710746:
    CALL scriptNative00710a58
script_0071074b:
    MOV dword ptr [EBP + -0x1c],EAX
script_0071074e:
    MOV dword ptr [EBP + -0x5c],0x0
script_00710755:
    LEA EAX,[EBP - 0x90]
script_0071075b:
    MOV dword ptr [EBP - 0xc8],EAX
script_00710761:
    MOV dword ptr [EBP + -0x4],0xa
script_00710768:
    MOV dword ptr [EBP + -0x4],0x9
script_0071076f:
    MOV EAX,dword ptr [EBP - 0x88]
script_00710775:
    TEST EAX,EAX
script_00710777:
    JZ script_00710785
script_00710779:
    MOV ECX,dword ptr [EBP - 0x84]
script_0071077f:
    MOV EDX,dword ptr [ECX]
script_00710781:
    PUSH EAX
script_00710782:
    CALL dword ptr [EDX + 0x24]
script_00710785:
    MOV dword ptr [EBP + -0x2c],0x0
script_0071078c:
    LEA EAX,[EBP + -0x50]
script_0071078f:
    MOV dword ptr [EBP - 0xd0],EAX
script_00710795:
    MOV dword ptr [EBP + -0x4],0xb
script_0071079c:
    MOV dword ptr [EBP + -0x4],0x9
script_007107a3:
    MOV EAX,dword ptr [EBP + -0x48]
script_007107a6:
    TEST EAX,EAX
script_007107a8:
    JZ script_007107b3
script_007107aa:
    MOV ECX,dword ptr [EBP + -0x44]
script_007107ad:
    MOV EDX,dword ptr [ECX]
script_007107af:
    PUSH EAX
script_007107b0:
    CALL dword ptr [EDX + 0x24]
script_007107b3:
    MOV EAX,dword ptr [EBP + -0x1c]
script_007107b6:
    MOV EDI,dword ptr [EBP + -0x28]
script_007107b9:
    MOV ESI,dword ptr [EBP + -0x24]
script_007107bc:
    MOV EBX,dword ptr [EBP + -0x20]
script_007107bf:
    MOV ECX,dword ptr [EBP + -0xc]
script_007107c2:
    MOV dword ptr FS:[0x0],ECX
script_007107c9:
    MOV ESP,EBP
script_007107cb:
    POP EBP
script_007107cc:
    RET 0x4
script_007107cf:
    MOV ECX,offset scriptText009bc520
script_007107d4:
    JMP script_007102fd
script_007107d9:
    MOV EBX,offset scriptText009bc520
script_007107de:
    JMP script_007105d7
script_007107e3:
    MOV ECX,offset scriptText009bc520
script_007107e8:
    JMP script_0071073e
script_007107ed:
    MOV ECX,offset scriptText009bc520
script_007107f2:
    JMP script_00710417
script_007107f7:
    MOV EDX,offset scriptText009bc520
script_007107fc:
    JMP script_007103cb
script_00710801:
    MOV ECX,offset scriptText009bc520
script_00710806:
    JMP script_007103b9
script_0071080b:
    CALL scriptStringAllocator
script_00710810:
    MOV EDI,EAX
script_00710812:
    CMP EDI,dword ptr [EBP - 0x84]
script_00710818:
    JZ script_00710394
script_0071081e:
    CMP dword ptr [EBP - 0x88],0x0
script_00710825:
    JZ script_0071088a
script_00710827:
    MOV EDX,dword ptr [EDI]
script_00710829:
    MOV ECX,EDI
script_0071082b:
    PUSH dword ptr [EBP - 0x8c]
script_00710831:
    CALL dword ptr [EDX + 0x10]
script_00710834:
    MOV ESI,EAX
script_00710836:
    MOV EDX,dword ptr [EDI]
script_00710838:
    MOV ECX,EDI
script_0071083a:
    PUSH ESI
script_0071083b:
    CALL dword ptr [EDX + 0x8]
script_0071083e:
    MOV EBX,EAX
script_00710840:
    TEST ESI,ESI
script_00710842:
    JZ script_00710394
script_00710848:
    PUSH dword ptr [EBP - 0x8c]
script_0071084e:
    PUSH dword ptr [EBP - 0x88]
script_00710854:
    PUSH ESI
script_00710855:
    CALL scriptCopyBytes
script_0071085a:
    ADD ESP,0xc
script_0071085d:
    MOV EAX,dword ptr [EBP - 0x88]
script_00710863:
    TEST EAX,EAX
script_00710865:
    JZ script_00710873
script_00710867:
    MOV ECX,dword ptr [EBP - 0x84]
script_0071086d:
    MOV EDX,dword ptr [ECX]
script_0071086f:
    PUSH EAX
script_00710870:
    CALL dword ptr [EDX + 0x24]
script_00710873:
    MOV dword ptr [EBP - 0x84],EDI
script_00710879:
    MOV dword ptr [EBP - 0x88],ESI
script_0071087f:
    MOV dword ptr [EBP - 0x90],EBX
script_00710885:
    JMP script_00710394
script_0071088a:
    MOV dword ptr [EBP - 0x84],EDI
script_00710890:
    JMP script_00710394
script_00710895:
    MOV ESI,dword ptr [EBP + -0x44]
script_00710898:
    XOR EAX,EAX
script_0071089a:
    MOV EDX,dword ptr [EBP + -0x4c]
script_0071089d:
    MOV dword ptr [EBP - 0xb4],ESI
script_007108a3:
    TEST EDX,EDX
script_007108a5:
    MOV dword ptr [EBP - 0xbc],EAX
script_007108ab:
    MOV dword ptr [EBP - 0xc0],EAX
script_007108b1:
    JNZ script_007108c3
script_007108b3:
    XOR EBX,EBX
script_007108b5:
    XOR EAX,EAX
script_007108b7:
    MOV dword ptr [EBP - 0xb8],0x0
script_007108c1:
    JMP script_007108e2
script_007108c3:
    MOV EAX,dword ptr [ESI]
script_007108c5:
    MOV ECX,ESI
script_007108c7:
    PUSH EDX
script_007108c8:
    CALL dword ptr [EAX + 0x10]
script_007108cb:
    MOV EBX,EAX
script_007108cd:
    MOV EDX,dword ptr [ESI]
script_007108cf:
    MOV ECX,ESI
script_007108d1:
    PUSH EBX
script_007108d2:
    CALL dword ptr [EDX + 0x8]
script_007108d5:
    MOV dword ptr [EBP - 0xb8],EBX
script_007108db:
    TEST EBX,EBX
script_007108dd:
    JZ script_007108fb
script_007108df:
    MOV EDX,dword ptr [EBP + -0x4c]
script_007108e2:
    MOV dword ptr [EBP - 0xbc],EDX
script_007108e8:
    MOV dword ptr [EBP - 0xc0],EAX
script_007108ee:
    PUSH EDX
script_007108ef:
    PUSH dword ptr [EBP + -0x48]
script_007108f2:
    PUSH EBX
script_007108f3:
    CALL scriptCopyBytes
script_007108f8:
    ADD ESP,0xc
script_007108fb:
    MOV dword ptr [EBP - 0xc4],0x1
script_00710905:
    MOV dword ptr [EBP + -0x4],0x4
script_0071090c:
    PUSH offset scriptText00a022e0
script_00710911:
    LEA ECX,[EBP - 0xc0]
script_00710917:
    CALL scriptNative00795a68
script_0071091c:
    MOV ECX,offset scriptText00a04d40
script_00710921:
    MOV EDX,0x2f7
script_00710926:
    CALL scriptLoadingSource
script_0071092b:
    MOV ECX,dword ptr [EBP - 0xb8]
script_00710931:
    TEST ECX,ECX
script_00710933:
    JZ script_00710a43
script_00710939:
    CMP dword ptr [EBP - 0xbc],0x0
script_00710940:
    JLE script_00710a43
script_00710946:
    XOR EDX,EDX
script_00710948:
    CALL scriptFileExists
script_0071094d:
    TEST EAX,EAX
script_0071094f:
    JNZ script_0071098a
script_00710951:
    LEA EAX,[EBP - 0xc0]
script_00710957:
    MOV dword ptr [EBP - 0xe0],EAX
script_0071095d:
    MOV dword ptr [EBP + -0x4],0x7
script_00710964:
    MOV dword ptr [EBP + -0x4],0x2
script_0071096b:
    MOV EAX,dword ptr [EBP - 0xb8]
script_00710971:
    TEST EAX,EAX
script_00710973:
    JZ script_00710453
script_00710979:
    MOV ECX,dword ptr [EBP - 0xb4]
script_0071097f:
    MOV EDX,dword ptr [ECX]
script_00710981:
    PUSH EAX
script_00710982:
    CALL dword ptr [EDX + 0x24]
script_00710985:
    JMP script_00710453
script_0071098a:
    MOV ECX,dword ptr [EBP - 0xb8]
script_00710990:
    TEST ECX,ECX
script_00710992:
    JZ script_00710a39
script_00710998:
    CMP dword ptr [EBP - 0xbc],0x0
script_0071099f:
    JLE script_00710a39
script_007109a5:
    MOVZX EAX,byte ptr [EBP + 0x8]
script_007109a9:
    MOV EDX,dword ptr [EBP + -0x14]
script_007109ac:
    PUSH EAX
script_007109ad:
    CALL scriptNative00710a58
script_007109b2:
    MOV dword ptr [EBP + -0x1c],EAX
script_007109b5:
    MOV dword ptr [EBP - 0xc4],0x0
script_007109bf:
    LEA EAX,[EBP - 0xc0]
script_007109c5:
    MOV dword ptr [EBP - 0xe8],EAX
script_007109cb:
    MOV dword ptr [EBP + -0x4],0x5
script_007109d2:
    MOV dword ptr [EBP + -0x4],0x4
script_007109d9:
    MOV EAX,dword ptr [EBP - 0xb8]
script_007109df:
    TEST EAX,EAX
script_007109e1:
    JZ script_007109ef
script_007109e3:
    MOV ECX,dword ptr [EBP - 0xb4]
script_007109e9:
    MOV EDX,dword ptr [ECX]
script_007109eb:
    PUSH EAX
script_007109ec:
    CALL dword ptr [EDX + 0x24]
script_007109ef:
    MOV dword ptr [EBP + -0x2c],0x0
script_007109f6:
    LEA EAX,[EBP + -0x50]
script_007109f9:
    MOV dword ptr [EBP - 0xf0],EAX
script_007109ff:
    MOV dword ptr [EBP + -0x4],0x6
script_00710a06:
    MOV dword ptr [EBP + -0x4],0x4
script_00710a0d:
    MOV EAX,dword ptr [EBP + -0x48]
script_00710a10:
    TEST EAX,EAX
script_00710a12:
    JZ script_00710a1d
script_00710a14:
    MOV ECX,dword ptr [EBP + -0x44]
script_00710a17:
    MOV EDX,dword ptr [ECX]
script_00710a19:
    PUSH EAX
script_00710a1a:
    CALL dword ptr [EDX + 0x24]
script_00710a1d:
    MOV EAX,dword ptr [EBP + -0x1c]
script_00710a20:
    MOV EDI,dword ptr [EBP + -0x28]
script_00710a23:
    MOV ESI,dword ptr [EBP + -0x24]
script_00710a26:
    MOV EBX,dword ptr [EBP + -0x20]
script_00710a29:
    MOV ECX,dword ptr [EBP + -0xc]
script_00710a2c:
    MOV dword ptr FS:[0x0],ECX
script_00710a33:
    MOV ESP,EBP
script_00710a35:
    POP EBP
script_00710a36:
    RET 0x4
script_00710a39:
    MOV ECX,offset scriptText009bc520
script_00710a3e:
    JMP script_007109a5
script_00710a43:
    MOV ECX,offset scriptText009bc520
script_00710a48:
    JMP script_00710946
script_00710a4d:
    MOV ECX,offset scriptText009bc520
script_00710a52:
    JMP script_007102c6
