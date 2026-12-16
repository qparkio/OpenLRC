//Native 0071d388 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071d388:
    PUSH EBP
script_0071d389:
    MOV EBP,ESP
script_0071d38b:
    PUSH -0x1
script_0071d38d:
    PUSH offset lrcTextureScriptHandler0071d388
script_0071d392:
    MOV EAX,FS:[0x0]
script_0071d398:
    PUSH EAX
script_0071d399:
    MOV dword ptr FS:[0x0],ESP
script_0071d3a0:
    SUB ESP,0x38
script_0071d3a3:
    MOV dword ptr [EBP + -0x10],ESP
script_0071d3a6:
    MOV dword ptr [EBP + -0x1c],EDI
script_0071d3a9:
    MOV dword ptr [EBP + -0x18],ESI
script_0071d3ac:
    MOV dword ptr [EBP + -0x14],EBX
script_0071d3af:
    MOV EAX,dword ptr [EBP + 0x8]
script_0071d3b2:
    MOV dword ptr [EBP + -0x20],ECX
script_0071d3b5:
    MOV dword ptr [EBP + -0x44],ECX
script_0071d3b8:
    MOV dword ptr [ECX + 0x4],0x8
script_0071d3bf:
    MOV byte ptr [ECX + 0x8],0x0
script_0071d3c3:
    MOV dword ptr [ECX],offset scriptBaseMethods
script_0071d3c9:
    MOV dword ptr [ECX + 0xc],EAX
script_0071d3cc:
    ADD ECX,0x10
script_0071d3cf:
    MOV dword ptr [EBP + -0x2c],ECX
script_0071d3d2:
    CALL scriptNative00770e14
script_0071d3d7:
    MOV EDX,dword ptr [EBP + -0x2c]
script_0071d3da:
    MOV ESI,0x0
script_0071d3df:
    MOV dword ptr [EDX + 0x8],ESI
script_0071d3e2:
    MOV ECX,dword ptr [EBP + -0x2c]
script_0071d3e5:
    MOV dword ptr [ECX + 0x4],ESI
script_0071d3e8:
    MOV EDI,dword ptr [EBP + -0x2c]
script_0071d3eb:
    MOV dword ptr [EDI],ESI
script_0071d3ed:
    MOV EBX,dword ptr [EBP + -0x2c]
script_0071d3f0:
    MOV dword ptr [EBX + 0xc],EAX
script_0071d3f3:
    MOV dword ptr [EBP + -0x4],0x0
script_0071d3fa:
    MOV EDX,dword ptr [EBP + -0x2c]
script_0071d3fd:
    MOV EAX,dword ptr [EDX + 0x4]
script_0071d400:
    ADD EAX,0x100
script_0071d405:
    CMP EAX,dword ptr [EDX]
script_0071d407:
    JLE script_0071d438
script_0071d40d:
    MOV ESI,dword ptr [EDX + 0xc]
script_0071d410:
    MOV EBX,dword ptr [ESI]
script_0071d412:
    MOV ECX,ESI
script_0071d414:
    PUSH EAX
script_0071d415:
    PUSH dword ptr [EDX + 0x8]
script_0071d418:
    CALL dword ptr [EBX + 0x20]
script_0071d41b:
    MOV EBX,EAX
script_0071d41d:
    MOV EDX,dword ptr [ESI]
script_0071d41f:
    MOV ECX,ESI
script_0071d421:
    PUSH EBX
script_0071d422:
    CALL dword ptr [EDX + 0x8]
script_0071d425:
    TEST EBX,EBX
script_0071d427:
    JZ script_0071d438
script_0071d42d:
    MOV EDX,dword ptr [EBP + -0x2c]
script_0071d430:
    MOV dword ptr [EDX],EAX
script_0071d432:
    MOV ECX,dword ptr [EBP + -0x2c]
script_0071d435:
    MOV dword ptr [ECX + 0x8],EBX
script_0071d438:
    MOV dword ptr [EBP + -0x4],0x1
script_0071d43f:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071d442:
    LEA EAX,[ECX + 0x24]
script_0071d445:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b6a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_0071d44b:
    MOV dword ptr [EBP + -0x24],EAX
script_0071d44e:
    MOV EDI,0x0
script_0071d453:
    MOV dword ptr [EBP + -0x3c],EAX
script_0071d456:
    MOV dword ptr [EBP + -0x38],EDX
script_0071d459:
    MOV dword ptr [ECX + 0x2c],EDI
script_0071d45c:
    MOV ESI,dword ptr [EBP + -0x24]
script_0071d45f:
    MOV dword ptr [ESI + 0x4],EDI
script_0071d462:
    MOV EBX,dword ptr [EBP + -0x24]
script_0071d465:
    MOV dword ptr [EBX],EDI
script_0071d467:
    MOV EDX,dword ptr [EBP + -0x24]
script_0071d46a:
    MOV EAX,dword ptr [EBP + -0x38]
script_0071d46d:
    MOV dword ptr [EDX + 0xc],EAX
script_0071d470:
    MOV dword ptr [EBP + -0x4],0x2
script_0071d477:
    CMP dword ptr [EBP + -0x38],0x0
script_0071d47b:
    JZ script_0071d77e
script_0071d481:
    MOV dword ptr [EBP + -0x4],0x3
script_0071d488:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071d48b:
    MOV ECX,dword ptr [EAX]
script_0071d48d:
    MOV EDX,dword ptr [EAX + 0x4]
script_0071d490:
    ADD EDX,0x100
script_0071d496:
    CMP EDX,ECX
script_0071d498:
    JLE script_0071d4ca
script_0071d49a:
    MOV ESI,dword ptr [EAX + 0xc]
script_0071d49d:
    MOV EBX,dword ptr [ESI]
script_0071d49f:
    MOV ECX,ESI
script_0071d4a1:
    PUSH EDX
script_0071d4a2:
    PUSH dword ptr [EAX + 0x8]
script_0071d4a5:
    CALL dword ptr [EBX + 0x20]
script_0071d4a8:
    MOV EBX,EAX
script_0071d4aa:
    MOV EDX,dword ptr [ESI]
script_0071d4ac:
    MOV ECX,ESI
script_0071d4ae:
    PUSH EBX
script_0071d4af:
    CALL dword ptr [EDX + 0x8]
script_0071d4b2:
    TEST EBX,EBX
script_0071d4b4:
    JZ script_0071d774
script_0071d4ba:
    MOV EDX,dword ptr [EBP + -0x24]
script_0071d4bd:
    MOV dword ptr [EDX],EAX
script_0071d4bf:
    MOV ECX,dword ptr [EBP + -0x24]
script_0071d4c2:
    MOV dword ptr [ECX + 0x8],EBX
script_0071d4c5:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071d4c8:
    MOV ECX,dword ptr [EAX]
script_0071d4ca:
    TEST ECX,ECX
script_0071d4cc:
    JLE script_0071d4d7
script_0071d4ce:
    MOV dword ptr [EAX + 0x4],0x1
script_0071d4d5:
    JMP script_0071d50c
script_0071d4d7:
    MOV ESI,dword ptr [EAX + 0xc]
script_0071d4da:
    MOV EDX,dword ptr [ESI]
script_0071d4dc:
    MOV ECX,ESI
script_0071d4de:
    PUSH 0x1
script_0071d4e0:
    PUSH dword ptr [EAX + 0x8]
script_0071d4e3:
    CALL dword ptr [EDX + 0x20]
script_0071d4e6:
    MOV EBX,EAX
script_0071d4e8:
    MOV EDX,dword ptr [ESI]
script_0071d4ea:
    MOV ECX,ESI
script_0071d4ec:
    PUSH EBX
script_0071d4ed:
    CALL dword ptr [EDX + 0x8]
script_0071d4f0:
    TEST EBX,EBX
script_0071d4f2:
    JZ script_0071d50c
script_0071d4f4:
    MOV EDX,dword ptr [EBP + -0x24]
script_0071d4f7:
    SHR EAX,0x0
script_0071d4fa:
    MOV dword ptr [EDX + 0x4],0x1
script_0071d501:
    MOV ECX,dword ptr [EBP + -0x24]
script_0071d504:
    MOV dword ptr [ECX],EAX
script_0071d506:
    MOV ESI,dword ptr [EBP + -0x24]
script_0071d509:
    MOV dword ptr [ESI + 0x8],EBX
script_0071d50c:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071d50f:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071d512:
    MOV byte ptr [EDX],0x0
script_0071d515:
    MOV dword ptr [EBP + -0x4],0x4
script_0071d51c:
    MOV EDX,dword ptr [EBP + -0x20]
script_0071d51f:
    XOR EAX,EAX
script_0071d521:
    MOV ESI,0x1
script_0071d526:
    MOV byte ptr [EDX + 0x20],AL
script_0071d529:
    MOV ECX,dword ptr [EDX + 0xc]
script_0071d52c:
    TEST ECX,ECX
script_0071d52e:
    MOV dword ptr [EDX + 0x34],ESI
script_0071d531:
    MOV dword ptr [EDX + 0x38],ESI
script_0071d534:
    MOV dword ptr [EDX + 0x3c],EAX
script_0071d537:
    MOV byte ptr [EDX + 0x44],AL
script_0071d53a:
    JZ script_0071d546
script_0071d540:
    MOV EAX,dword ptr [ECX]
script_0071d542:
    PUSH EDX
script_0071d543:
    CALL dword ptr [EAX + 0x8]
script_0071d546:
    MOV dword ptr [EBP + -0x4],0x5
script_0071d54d:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071d550:
    MOV EAX,0x0
script_0071d555:
    MOV dword ptr [ECX],offset scriptBMethods
script_0071d55b:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b6a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_0071d561:
    MOV dword ptr [ECX + 0x50],EAX
script_0071d564:
    MOV dword ptr [ECX + 0x4c],EAX
script_0071d567:
    MOV dword ptr [ECX + 0x48],EAX
script_0071d56a:
    MOV dword ptr [ECX + 0x54],EDX
script_0071d56d:
    MOV dword ptr [EBP + -0x4],0x6
script_0071d574:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071d577:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b6a28]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_0071d57d:
    MOV EAX,0x0
script_0071d582:
    MOV dword ptr [ECX + 0x60],EAX
script_0071d585:
    MOV dword ptr [ECX + 0x5c],EAX
script_0071d588:
    MOV dword ptr [ECX + 0x58],EAX
script_0071d58b:
    MOV dword ptr [ECX + 0x64],EDX
script_0071d58e:
    MOV dword ptr [EBP + -0x4],0x7
script_0071d595:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071d598:
    LEA EAX,[ECX + 0x68]
script_0071d59b:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b6a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_0071d5a1:
    MOV dword ptr [EBP + -0x34],EAX
script_0071d5a4:
    MOV EDI,0x0
script_0071d5a9:
    MOV dword ptr [EBP + -0x30],EDX
script_0071d5ac:
    MOV dword ptr [ECX + 0x70],EDI
script_0071d5af:
    MOV ESI,dword ptr [EBP + -0x34]
script_0071d5b2:
    MOV dword ptr [ESI + 0x4],EDI
script_0071d5b5:
    MOV EBX,dword ptr [EBP + -0x34]
script_0071d5b8:
    MOV dword ptr [EBX],EDI
script_0071d5ba:
    MOV EDX,dword ptr [EBP + -0x34]
script_0071d5bd:
    MOV EAX,dword ptr [EBP + -0x30]
script_0071d5c0:
    MOV dword ptr [EDX + 0xc],EAX
script_0071d5c3:
    MOV dword ptr [EBP + -0x4],0x8
script_0071d5ca:
    CMP dword ptr [EBP + -0x30],0x0
script_0071d5ce:
    JZ script_0071d6fa
script_0071d5d4:
    MOV dword ptr [EBP + -0x4],0x9
script_0071d5db:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071d5de:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b6a28]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_0071d5e4:
    XOR EAX,EAX
script_0071d5e6:
    MOV dword ptr [ECX + 0x98],EAX
script_0071d5ec:
    MOV dword ptr [ECX + 0x94],EAX
script_0071d5f2:
    MOV dword ptr [ECX + 0x90],EAX
script_0071d5f8:
    MOV dword ptr [ECX + 0x9c],EDX
script_0071d5fe:
    MOV dword ptr [EBP + -0x4],0xa
script_0071d605:
    MOV EBX,dword ptr [EBP + -0x20]
script_0071d608:
    MOV EDX,0x1
script_0071d60d:
    XOR EAX,EAX
script_0071d60f:
    MOV byte ptr [EBX + 0xa0],DL
script_0071d615:
    MOV ECX,offset scriptText009bc520
script_0071d61a:
    TEST ECX,ECX
script_0071d61c:
    MOV byte ptr [EBX + 0xa1],DL
script_0071d622:
    MOV byte ptr [EBX + 0xa2],DL
script_0071d628:
    MOV byte ptr [EBX + 0xa3],AL
script_0071d62e:
    MOV byte ptr [EBX + 0xa4],DL
script_0071d634:
    MOV byte ptr [EBX + 0xa5],DL
script_0071d63a:
    MOV byte ptr [EBX + 0xa6],DL
script_0071d640:
    MOV dword ptr [EBX + 0x88],EAX
script_0071d646:
    MOV dword ptr [EBX + 0x84],EAX
script_0071d64c:
    MOV dword ptr [EBX + 0x78],EDX
script_0071d64f:
    JZ script_0071d6b6
script_0071d651:
    CMP dword ptr [EBX + 0x68],0x0
script_0071d655:
    JLE script_0071d663
script_0071d657:
    MOV dword ptr [EBX + 0x6c],0x1
script_0071d65e:
    MOV ESI,dword ptr [EBX + 0x70]
script_0071d661:
    JMP script_0071d690
script_0071d663:
    MOV EDI,dword ptr [EBX + 0x74]
script_0071d666:
    MOV EAX,dword ptr [EDI]
script_0071d668:
    MOV ECX,EDI
script_0071d66a:
    PUSH 0x1
script_0071d66c:
    PUSH dword ptr [EBX + 0x70]
script_0071d66f:
    CALL dword ptr [EAX + 0x20]
script_0071d672:
    MOV ESI,EAX
script_0071d674:
    MOV EDX,dword ptr [EDI]
script_0071d676:
    MOV ECX,EDI
script_0071d678:
    PUSH ESI
script_0071d679:
    CALL dword ptr [EDX + 0x8]
script_0071d67c:
    TEST ESI,ESI
script_0071d67e:
    JZ script_0071d69a
script_0071d680:
    MOV dword ptr [EBX + 0x6c],0x1
script_0071d687:
    SHR EAX,0x0
script_0071d68a:
    MOV dword ptr [EBX + 0x68],EAX
script_0071d68d:
    MOV dword ptr [EBX + 0x70],ESI
script_0071d690:
    MOV EDI,offset scriptText009bc520
script_0071d695:
    MOVZX EDX,byte ptr [EDI]
script_0071d698:
    MOV byte ptr [ESI],DL
script_0071d69a:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071d69d:
    MOV EDI,dword ptr [EBP + -0x1c]
script_0071d6a0:
    MOV ESI,dword ptr [EBP + -0x18]
script_0071d6a3:
    MOV EBX,dword ptr [EBP + -0x14]
script_0071d6a6:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071d6a9:
    MOV dword ptr FS:[0x0],ECX
script_0071d6b0:
    MOV ESP,EBP
script_0071d6b2:
    POP EBP
script_0071d6b3:
    RET 0x4
script_0071d6b6:
    CMP dword ptr [EBX + 0x68],0x0
script_0071d6ba:
    JLE script_0071d6c8
script_0071d6bc:
    MOV dword ptr [EBX + 0x6c],0x1
script_0071d6c3:
    MOV ESI,dword ptr [EBX + 0x70]
script_0071d6c6:
    JMP script_0071d6f5
script_0071d6c8:
    MOV EDI,dword ptr [EBX + 0x74]
script_0071d6cb:
    MOV EAX,dword ptr [EDI]
script_0071d6cd:
    MOV ECX,EDI
script_0071d6cf:
    PUSH 0x1
script_0071d6d1:
    PUSH dword ptr [EBX + 0x70]
script_0071d6d4:
    CALL dword ptr [EAX + 0x20]
script_0071d6d7:
    MOV ESI,EAX
script_0071d6d9:
    MOV EDX,dword ptr [EDI]
script_0071d6db:
    MOV ECX,EDI
script_0071d6dd:
    PUSH ESI
script_0071d6de:
    CALL dword ptr [EDX + 0x8]
script_0071d6e1:
    TEST ESI,ESI
script_0071d6e3:
    JZ script_0071d69a
script_0071d6e5:
    MOV dword ptr [EBX + 0x6c],0x1
script_0071d6ec:
    SHR EAX,0x0
script_0071d6ef:
    MOV dword ptr [EBX + 0x68],EAX
script_0071d6f2:
    MOV dword ptr [EBX + 0x70],ESI
script_0071d6f5:
    MOV byte ptr [ESI],0x0
script_0071d6f8:
    JMP script_0071d69a
script_0071d6fa:
    CALL scriptStringAllocator
script_0071d6ff:
    MOV EDI,EAX
script_0071d701:
    MOV EBX,dword ptr [EBP + -0x34]
script_0071d704:
    CMP EDI,dword ptr [EBX + 0xc]
script_0071d707:
    JZ script_0071d5d4
script_0071d70d:
    CMP dword ptr [EBX + 0x8],0x0
script_0071d711:
    JZ script_0071d76c
script_0071d713:
    MOV EDX,dword ptr [EDI]
script_0071d715:
    MOV ECX,EDI
script_0071d717:
    PUSH dword ptr [EBX + 0x4]
script_0071d71a:
    CALL dword ptr [EDX + 0x10]
script_0071d71d:
    MOV ESI,EAX
script_0071d71f:
    MOV EDX,dword ptr [EDI]
script_0071d721:
    MOV ECX,EDI
script_0071d723:
    PUSH ESI
script_0071d724:
    CALL dword ptr [EDX + 0x8]
script_0071d727:
    MOV EBX,EAX
script_0071d729:
    TEST ESI,ESI
script_0071d72b:
    JZ script_0071d5d4
script_0071d731:
    MOV EDX,dword ptr [EBP + -0x34]
script_0071d734:
    PUSH dword ptr [EDX + 0x4]
script_0071d737:
    PUSH dword ptr [EDX + 0x8]
script_0071d73a:
    PUSH ESI
script_0071d73b:
    CALL scriptCopyBytes
script_0071d740:
    ADD ESP,0xc
script_0071d743:
    MOV EAX,dword ptr [EBP + -0x34]
script_0071d746:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071d749:
    TEST EDX,EDX
script_0071d74b:
    JZ script_0071d759
script_0071d74d:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071d750:
    MOV EAX,dword ptr [ECX]
script_0071d752:
    PUSH EDX
script_0071d753:
    CALL dword ptr [EAX + 0x24]
script_0071d756:
    MOV EAX,dword ptr [EBP + -0x34]
script_0071d759:
    MOV dword ptr [EAX + 0xc],EDI
script_0071d75c:
    MOV EDX,dword ptr [EBP + -0x34]
script_0071d75f:
    MOV dword ptr [EDX + 0x8],ESI
script_0071d762:
    MOV ECX,dword ptr [EBP + -0x34]
script_0071d765:
    MOV dword ptr [ECX],EBX
script_0071d767:
    JMP script_0071d5d4
script_0071d76c:
    MOV dword ptr [EBX + 0xc],EDI
script_0071d76f:
    JMP script_0071d5d4
script_0071d774:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071d777:
    MOV ECX,dword ptr [EAX]
script_0071d779:
    JMP script_0071d4ca
script_0071d77e:
    CALL scriptStringAllocator
script_0071d783:
    MOV EDI,EAX
script_0071d785:
    MOV EBX,dword ptr [EBP + -0x24]
script_0071d788:
    CMP EDI,dword ptr [EBX + 0xc]
script_0071d78b:
    JZ script_0071d481
script_0071d791:
    CMP dword ptr [EBX + 0x8],0x0
script_0071d795:
    JZ script_0071d7f0
script_0071d797:
    MOV EDX,dword ptr [EDI]
script_0071d799:
    MOV ECX,EDI
script_0071d79b:
    PUSH dword ptr [EBX + 0x4]
script_0071d79e:
    CALL dword ptr [EDX + 0x10]
script_0071d7a1:
    MOV ESI,EAX
script_0071d7a3:
    MOV EDX,dword ptr [EDI]
script_0071d7a5:
    MOV ECX,EDI
script_0071d7a7:
    PUSH ESI
script_0071d7a8:
    CALL dword ptr [EDX + 0x8]
script_0071d7ab:
    MOV EBX,EAX
script_0071d7ad:
    TEST ESI,ESI
script_0071d7af:
    JZ script_0071d481
script_0071d7b5:
    MOV EDX,dword ptr [EBP + -0x24]
script_0071d7b8:
    PUSH dword ptr [EDX + 0x4]
script_0071d7bb:
    PUSH dword ptr [EDX + 0x8]
script_0071d7be:
    PUSH ESI
script_0071d7bf:
    CALL scriptCopyBytes
script_0071d7c4:
    ADD ESP,0xc
script_0071d7c7:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071d7ca:
    MOV EDX,dword ptr [EAX + 0x8]
script_0071d7cd:
    TEST EDX,EDX
script_0071d7cf:
    JZ script_0071d7dd
script_0071d7d1:
    MOV ECX,dword ptr [EAX + 0xc]
script_0071d7d4:
    MOV EAX,dword ptr [ECX]
script_0071d7d6:
    PUSH EDX
script_0071d7d7:
    CALL dword ptr [EAX + 0x24]
script_0071d7da:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071d7dd:
    MOV dword ptr [EAX + 0xc],EDI
script_0071d7e0:
    MOV EDX,dword ptr [EBP + -0x24]
script_0071d7e3:
    MOV dword ptr [EDX + 0x8],ESI
script_0071d7e6:
    MOV ECX,dword ptr [EBP + -0x24]
script_0071d7e9:
    MOV dword ptr [ECX],EBX
script_0071d7eb:
    JMP script_0071d481
script_0071d7f0:
    MOV dword ptr [EBX + 0xc],EDI
script_0071d7f3:
    JMP script_0071d481
