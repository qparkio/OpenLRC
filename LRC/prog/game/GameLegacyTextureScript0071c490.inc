//Native 0071c490 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_0071c490:
    PUSH EBP
script_0071c491:
    MOV EBP,ESP
script_0071c493:
    PUSH -0x1
script_0071c495:
    PUSH offset lrcTextureScriptHandler0071c490
script_0071c49a:
    MOV EAX,FS:[0x0]
script_0071c4a0:
    PUSH EAX
script_0071c4a1:
    MOV dword ptr FS:[0x0],ESP
script_0071c4a8:
    SUB ESP,0x34
script_0071c4ab:
    MOV dword ptr [EBP + -0x10],ESP
script_0071c4ae:
    MOV dword ptr [EBP + -0x34],EDI
script_0071c4b1:
    MOV dword ptr [EBP + -0x30],ESI
script_0071c4b4:
    MOV dword ptr [EBP + -0x2c],EBX
script_0071c4b7:
    MOV dword ptr [EBP + -0x18],ECX
script_0071c4ba:
    MOV EAX,dword ptr [EBP + 0x8]
script_0071c4bd:
    TEST EAX,EAX
script_0071c4bf:
    MOV dword ptr [EBP + -0x14],EAX
script_0071c4c2:
    JZ script_0071ca28
script_0071c4c8:
    MOV EAX,ECX
script_0071c4ca:
    LEA EDX,[EAX + 0x8]
script_0071c4cd:
    MOV dword ptr [EBP + -0x1c],EDX
script_0071c4d0:
    MOV dword ptr [EBP + -0x40],EDX
script_0071c4d3:
    MOV dword ptr [EBP + -0x3c],0xffffffff
script_0071c4da:
    MOV dword ptr [EBP + -0x38],0x1
script_0071c4e1:
    MOV dword ptr [EBP + -0x4],0x0
script_0071c4e8:
    MOV EDX,dword ptr [ECX]
script_0071c4ea:
    MOV EAX,dword ptr [EBP + 0x10]
script_0071c4ed:
    PUSH EAX
script_0071c4ee:
    CALL dword ptr [EDX + 0x18]
script_0071c4f1:
    MOV EBX,EAX
script_0071c4f3:
    TEST EBX,EBX
script_0071c4f5:
    JL script_0071c870
script_0071c4fb:
    LEA EDX,[EBX + EBX*0x1]
script_0071c4fe:
    ADD EDX,EDX
script_0071c500:
    LEA ESI,[EDX + EDX*0x1]
script_0071c503:
    ADD ESI,EDX
script_0071c505:
    MOV ECX,dword ptr [EBP + -0x18]
script_0071c508:
    MOV EDI,dword ptr [ECX + 0x10]
script_0071c50b:
    CMP dword ptr [ESI + EDI*0x1 + 0x4],0x0
script_0071c510:
    JZ script_0071c600
script_0071c516:
    MOV EDX,dword ptr [ECX]
script_0071c518:
    PUSH EBX
script_0071c519:
    CALL dword ptr [EDX + 0x20]
script_0071c51c:
    MOV dword ptr [EBP + -0x20],EAX
script_0071c51f:
    MOV dword ptr [EBP + -0x38],0x0
script_0071c526:
    MOV EAX,dword ptr [EBP + -0x3c]
script_0071c529:
    TEST EAX,EAX
script_0071c52b:
    MOV dword ptr [EBP + -0x1c],EAX
script_0071c52e:
    JL script_0071c588
script_0071c530:
    MOV EDI,dword ptr [EBP + -0x40]
script_0071c533:
    MOV dword ptr [EBP + -0x28],EDI
script_0071c536:
    MOV EDI,EAX
script_0071c538:
    LEA EAX,[EDI + 0x1]
script_0071c53b:
    CMP EDI,EAX
script_0071c53d:
    JGE script_0071c5a4
script_0071c53f:
    MOV EAX,EDI
script_0071c541:
    LEA EDX,[EAX + 0x1]
script_0071c544:
    MOV dword ptr [EBP + -0x24],EDX
script_0071c547:
    LEA EAX,[EDI + EDI*0x1]
script_0071c54a:
    ADD EAX,EAX
script_0071c54c:
    LEA ESI,[EAX + EAX*0x1]
script_0071c54f:
    ADD ESI,EAX
script_0071c551:
    MOV EDX,dword ptr [EBP + -0x28]
script_0071c554:
    MOV EBX,dword ptr [EDX + 0x8]
script_0071c557:
    MOV EDX,dword ptr [ESI + EBX*0x1]
script_0071c55a:
    TEST EDX,EDX
script_0071c55c:
    JZ script_0071c56a
script_0071c55e:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071c564:
    MOV EAX,dword ptr [ECX]
script_0071c566:
    PUSH EDX
script_0071c567:
    CALL dword ptr [EAX + 0x24]
script_0071c56a:
    MOV EAX,dword ptr [ESI + EBX*0x1 + 0x4]
script_0071c56e:
    TEST EAX,EAX
script_0071c570:
    JZ script_0071c57e
script_0071c572:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071c578:
    MOV EDX,dword ptr [ECX]
script_0071c57a:
    PUSH EAX
script_0071c57b:
    CALL dword ptr [EDX + 0x24]
script_0071c57e:
    INC EDI
script_0071c57f:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071c582:
    CMP EDI,EAX
script_0071c584:
    JL script_0071c547
script_0071c586:
    JMP script_0071c5a4
script_0071c588:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071c58b:
    MOV EDI,dword ptr [EBP + -0x34]
script_0071c58e:
    MOV ESI,dword ptr [EBP + -0x30]
script_0071c591:
    MOV EBX,dword ptr [EBP + -0x2c]
script_0071c594:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071c597:
    MOV dword ptr FS:[0x0],ECX
script_0071c59e:
    MOV ESP,EBP
script_0071c5a0:
    POP EBP
script_0071c5a1:
    RET 0xc
script_0071c5a4:
    MOV ESI,dword ptr [EBP + -0x28]
script_0071c5a7:
    MOV ESI,dword ptr [ESI + 0x4]
script_0071c5aa:
    MOV EAX,ESI
script_0071c5ac:
    SUB EAX,dword ptr [EBP + -0x1c]
script_0071c5af:
    DEC EAX
script_0071c5b0:
    TEST EAX,EAX
script_0071c5b2:
    JLE script_0071c5f7
script_0071c5b4:
    MOV EBX,dword ptr [EBP + -0x1c]
script_0071c5b7:
    LEA EDI,[EBX + EBX*0x1]
script_0071c5ba:
    ADD EDI,EDI
script_0071c5bc:
    LEA ECX,[EDI + EDI*0x1]
script_0071c5bf:
    ADD ECX,EDI
script_0071c5c1:
    MOV EAX,dword ptr [EBP + -0x28]
script_0071c5c4:
    MOV EAX,dword ptr [EAX + 0x8]
script_0071c5c7:
    LEA EDX,[ECX + EAX*0x1]
script_0071c5ca:
    LEA EAX,[ECX + EAX*0x1 + 0xc]
script_0071c5ce:
    NEG EBX
script_0071c5d0:
    ADD EBX,EBX
script_0071c5d2:
    ADD EBX,EBX
script_0071c5d4:
    LEA ECX,[EBX + EBX*0x1]
script_0071c5d7:
    ADD ECX,EBX
script_0071c5d9:
    ADD ESI,ESI
script_0071c5db:
    ADD ESI,ESI
script_0071c5dd:
    LEA EBX,[ESI + ESI*0x1]
script_0071c5e0:
    ADD EBX,ESI
script_0071c5e2:
    LEA ESI,[ECX + EBX*0x1 + -0xc]
script_0071c5e6:
    PUSH ESI
script_0071c5e7:
    PUSH EAX
script_0071c5e8:
    PUSH EDX
script_0071c5e9:
    CALL scriptCopyBytes
script_0071c5ee:
    ADD ESP,0xc
script_0071c5f1:
    MOV EAX,dword ptr [EBP + -0x28]
script_0071c5f4:
    MOV ESI,dword ptr [EAX + 0x4]
script_0071c5f7:
    DEC ESI
script_0071c5f8:
    MOV EAX,dword ptr [EBP + -0x28]
script_0071c5fb:
    MOV dword ptr [EAX + 0x4],ESI
script_0071c5fe:
    JMP script_0071c588
script_0071c600:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071c606:
    MOV ESI,dword ptr [ECX]
script_0071c608:
    MOV EDX,dword ptr [EBP + 0xc]
script_0071c60b:
    PUSH EDX
script_0071c60c:
    CALL dword ptr [ESI + 0x10]
script_0071c60f:
    LEA ECX,[EBX + EBX*0x1]
script_0071c612:
    ADD ECX,ECX
script_0071c614:
    LEA EDX,[ECX + ECX*0x1]
script_0071c617:
    ADD EDX,ECX
script_0071c619:
    MOV EDI,dword ptr [EBP + -0x18]
script_0071c61c:
    MOV ESI,dword ptr [EDI + 0x10]
script_0071c61f:
    MOV dword ptr [EBP + -0x20],EDX
script_0071c622:
    MOV dword ptr [EDX + ESI*0x1 + 0x4],EAX
script_0071c626:
    MOV EAX,dword ptr [EDI + 0x10]
script_0071c629:
    MOV ECX,dword ptr [EDX + EAX*0x1 + 0x4]
script_0071c62d:
    TEST ECX,ECX
script_0071c62f:
    JZ script_0071c79f
script_0071c635:
    MOV EDX,dword ptr [EBP + 0xc]
script_0071c638:
    MOV ESI,dword ptr [EBP + 0xc]
script_0071c63b:
    TEST ESI,ESI
script_0071c63d:
    JZ script_0071c666
script_0071c63f:
    MOV ESI,dword ptr [EBP + -0x14]
script_0071c642:
    MOVZX EAX,byte ptr [ESI]
script_0071c645:
    TEST EAX,EAX
script_0071c647:
    JNZ script_0071c650
script_0071c649:
    MOV EAX,0x20
script_0071c64e:
    JMP script_0071c655
script_0071c650:
    CMP EAX,0x1a
script_0071c653:
    JZ script_0071c649
script_0071c655:
    MOV byte ptr [ECX],AL
script_0071c657:
    DEC EDX
script_0071c658:
    INC ECX
script_0071c659:
    INC dword ptr [EBP + -0x14]
script_0071c65c:
    TEST EDX,EDX
script_0071c65e:
    JNZ script_0071c63f
script_0071c660:
    MOV EDX,dword ptr [EBP + -0x18]
script_0071c663:
    MOV EAX,dword ptr [EDX + 0x10]
script_0071c666:
    MOV EDX,dword ptr [EBP + 0xc]
script_0071c669:
    MOV ECX,dword ptr [EBP + -0x20]
script_0071c66c:
    MOV ESI,dword ptr [EBP + 0x10]
script_0071c66f:
    MOV dword ptr [ECX + EAX*0x1 + 0x8],EDX
script_0071c673:
    TEST ESI,ESI
script_0071c675:
    MOV dword ptr [EBP + -0x3c],0xffffffff
script_0071c67c:
    JZ script_0071c6a5
script_0071c67e:
    MOV ECX,dword ptr [EBP + 0x10]
script_0071c681:
    PUSH ECX
    MOV ECX,dword ptr [scriptGlobal009b6a34]
    MOV EDX,dword ptr [ECX]
    POP ECX
script_0071c687:
    CALL scriptNative007a7e74
script_0071c68c:
    MOV ECX,dword ptr [EBP + -0x18]
script_0071c68f:
    MOV EDX,dword ptr [ECX + 0x10]
script_0071c692:
    MOV ESI,dword ptr [EBP + -0x20]
script_0071c695:
    MOV dword ptr [ESI + EDX*0x1],EAX
script_0071c698:
    MOV EDI,dword ptr [ECX + 0x10]
script_0071c69b:
    CMP dword ptr [ESI + EDI*0x1],0x0
script_0071c69f:
    JZ script_0071c736
script_0071c6a5:
    MOV ECX,dword ptr [EBP + -0x18]
script_0071c6a8:
    MOV EDX,dword ptr [ECX]
script_0071c6aa:
    PUSH EBX
script_0071c6ab:
    CALL dword ptr [EDX + 0x20]
script_0071c6ae:
    MOV dword ptr [EBP + -0x24],EAX
script_0071c6b1:
    MOV dword ptr [EBP + -0x4],0xffffffff
script_0071c6b8:
    MOV EAX,dword ptr [EBP + -0x3c]
script_0071c6bb:
    TEST EAX,EAX
script_0071c6bd:
    MOV dword ptr [EBP + -0x20],EAX
script_0071c6c0:
    JL script_0071c71a
script_0071c6c2:
    MOV EDI,dword ptr [EBP + -0x40]
script_0071c6c5:
    MOV dword ptr [EBP + -0x1c],EDI
script_0071c6c8:
    MOV EDI,EAX
script_0071c6ca:
    LEA EAX,[EDI + 0x1]
script_0071c6cd:
    CMP EDI,EAX
script_0071c6cf:
    JGE script_0071c740
script_0071c6d1:
    MOV EAX,EDI
script_0071c6d3:
    LEA EDX,[EAX + 0x1]
script_0071c6d6:
    MOV dword ptr [EBP + -0x28],EDX
script_0071c6d9:
    LEA EAX,[EDI + EDI*0x1]
script_0071c6dc:
    ADD EAX,EAX
script_0071c6de:
    LEA ESI,[EAX + EAX*0x1]
script_0071c6e1:
    ADD ESI,EAX
script_0071c6e3:
    MOV EDX,dword ptr [EBP + -0x1c]
script_0071c6e6:
    MOV EBX,dword ptr [EDX + 0x8]
script_0071c6e9:
    MOV EDX,dword ptr [ESI + EBX*0x1]
script_0071c6ec:
    TEST EDX,EDX
script_0071c6ee:
    JZ script_0071c6fc
script_0071c6f0:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071c6f6:
    MOV EAX,dword ptr [ECX]
script_0071c6f8:
    PUSH EDX
script_0071c6f9:
    CALL dword ptr [EAX + 0x24]
script_0071c6fc:
    MOV EAX,dword ptr [ESI + EBX*0x1 + 0x4]
script_0071c700:
    TEST EAX,EAX
script_0071c702:
    JZ script_0071c710
script_0071c704:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071c70a:
    MOV EDX,dword ptr [ECX]
script_0071c70c:
    PUSH EAX
script_0071c70d:
    CALL dword ptr [EDX + 0x24]
script_0071c710:
    INC EDI
script_0071c711:
    MOV EAX,dword ptr [EBP + -0x28]
script_0071c714:
    CMP EDI,EAX
script_0071c716:
    JL script_0071c6d9
script_0071c718:
    JMP script_0071c740
script_0071c71a:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071c71d:
    MOV EDI,dword ptr [EBP + -0x34]
script_0071c720:
    MOV ESI,dword ptr [EBP + -0x30]
script_0071c723:
    MOV EBX,dword ptr [EBP + -0x2c]
script_0071c726:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071c729:
    MOV dword ptr FS:[0x0],ECX
script_0071c730:
    MOV ESP,EBP
script_0071c732:
    POP EBP
script_0071c733:
    RET 0xc
script_0071c736:
    MOV EDX,dword ptr [ECX]
script_0071c738:
    CALL dword ptr [EDX + 0x28]
script_0071c73b:
    JMP script_0071c6a5
script_0071c740:
    MOV ESI,dword ptr [EBP + -0x1c]
script_0071c743:
    MOV ESI,dword ptr [ESI + 0x4]
script_0071c746:
    MOV EAX,ESI
script_0071c748:
    SUB EAX,dword ptr [EBP + -0x20]
script_0071c74b:
    DEC EAX
script_0071c74c:
    TEST EAX,EAX
script_0071c74e:
    JLE script_0071c793
script_0071c750:
    MOV EBX,dword ptr [EBP + -0x20]
script_0071c753:
    LEA EDI,[EBX + EBX*0x1]
script_0071c756:
    ADD EDI,EDI
script_0071c758:
    LEA ECX,[EDI + EDI*0x1]
script_0071c75b:
    ADD ECX,EDI
script_0071c75d:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071c760:
    MOV EAX,dword ptr [EAX + 0x8]
script_0071c763:
    LEA EDX,[ECX + EAX*0x1]
script_0071c766:
    LEA EAX,[ECX + EAX*0x1 + 0xc]
script_0071c76a:
    NEG EBX
script_0071c76c:
    ADD EBX,EBX
script_0071c76e:
    ADD EBX,EBX
script_0071c770:
    LEA ECX,[EBX + EBX*0x1]
script_0071c773:
    ADD ECX,EBX
script_0071c775:
    ADD ESI,ESI
script_0071c777:
    ADD ESI,ESI
script_0071c779:
    LEA EBX,[ESI + ESI*0x1]
script_0071c77c:
    ADD EBX,ESI
script_0071c77e:
    LEA ESI,[ECX + EBX*0x1 + -0xc]
script_0071c782:
    PUSH ESI
script_0071c783:
    PUSH EAX
script_0071c784:
    PUSH EDX
script_0071c785:
    CALL scriptCopyBytes
script_0071c78a:
    ADD ESP,0xc
script_0071c78d:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071c790:
    MOV ESI,dword ptr [EAX + 0x4]
script_0071c793:
    DEC ESI
script_0071c794:
    MOV EAX,dword ptr [EBP + -0x1c]
script_0071c797:
    MOV dword ptr [EAX + 0x4],ESI
script_0071c79a:
    JMP script_0071c71a
script_0071c79f:
    MOV ECX,EDI
script_0071c7a1:
    MOV EAX,dword ptr [ECX]
script_0071c7a3:
    CALL dword ptr [EAX + 0x28]
script_0071c7a6:
    MOV dword ptr [EBP + -0x38],0x0
script_0071c7ad:
    MOV EAX,dword ptr [EBP + -0x3c]
script_0071c7b0:
    TEST EAX,EAX
script_0071c7b2:
    MOV dword ptr [EBP + -0x28],EAX
script_0071c7b5:
    JL script_0071ca28
script_0071c7bb:
    MOV EDI,dword ptr [EBP + -0x40]
script_0071c7be:
    MOV dword ptr [EBP + -0x20],EDI
script_0071c7c1:
    MOV EDI,EAX
script_0071c7c3:
    LEA EAX,[EDI + 0x1]
script_0071c7c6:
    CMP EDI,EAX
script_0071c7c8:
    JGE script_0071c811
script_0071c7ca:
    MOV EAX,EDI
script_0071c7cc:
    LEA EDX,[EAX + 0x1]
script_0071c7cf:
    MOV dword ptr [EBP + -0x24],EDX
script_0071c7d2:
    LEA EAX,[EDI + EDI*0x1]
script_0071c7d5:
    ADD EAX,EAX
script_0071c7d7:
    LEA ESI,[EAX + EAX*0x1]
script_0071c7da:
    ADD ESI,EAX
script_0071c7dc:
    MOV EDX,dword ptr [EBP + -0x20]
script_0071c7df:
    MOV EBX,dword ptr [EDX + 0x8]
script_0071c7e2:
    MOV EDX,dword ptr [ESI + EBX*0x1]
script_0071c7e5:
    TEST EDX,EDX
script_0071c7e7:
    JZ script_0071c7f5
script_0071c7e9:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071c7ef:
    MOV EAX,dword ptr [ECX]
script_0071c7f1:
    PUSH EDX
script_0071c7f2:
    CALL dword ptr [EAX + 0x24]
script_0071c7f5:
    MOV EAX,dword ptr [ESI + EBX*0x1 + 0x4]
script_0071c7f9:
    TEST EAX,EAX
script_0071c7fb:
    JZ script_0071c809
script_0071c7fd:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071c803:
    MOV EDX,dword ptr [ECX]
script_0071c805:
    PUSH EAX
script_0071c806:
    CALL dword ptr [EDX + 0x24]
script_0071c809:
    INC EDI
script_0071c80a:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071c80d:
    CMP EDI,EAX
script_0071c80f:
    JL script_0071c7d2
script_0071c811:
    MOV ESI,dword ptr [EBP + -0x20]
script_0071c814:
    MOV ESI,dword ptr [ESI + 0x4]
script_0071c817:
    MOV EAX,ESI
script_0071c819:
    SUB EAX,dword ptr [EBP + -0x28]
script_0071c81c:
    DEC EAX
script_0071c81d:
    TEST EAX,EAX
script_0071c81f:
    JLE script_0071c864
script_0071c821:
    MOV EBX,dword ptr [EBP + -0x28]
script_0071c824:
    LEA EDI,[EBX + EBX*0x1]
script_0071c827:
    ADD EDI,EDI
script_0071c829:
    LEA ECX,[EDI + EDI*0x1]
script_0071c82c:
    ADD ECX,EDI
script_0071c82e:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071c831:
    MOV EAX,dword ptr [EAX + 0x8]
script_0071c834:
    LEA EDX,[ECX + EAX*0x1]
script_0071c837:
    LEA EAX,[ECX + EAX*0x1 + 0xc]
script_0071c83b:
    NEG EBX
script_0071c83d:
    ADD EBX,EBX
script_0071c83f:
    ADD EBX,EBX
script_0071c841:
    LEA ECX,[EBX + EBX*0x1]
script_0071c844:
    ADD ECX,EBX
script_0071c846:
    ADD ESI,ESI
script_0071c848:
    ADD ESI,ESI
script_0071c84a:
    LEA EBX,[ESI + ESI*0x1]
script_0071c84d:
    ADD EBX,ESI
script_0071c84f:
    LEA ESI,[ECX + EBX*0x1 + -0xc]
script_0071c853:
    PUSH ESI
script_0071c854:
    PUSH EAX
script_0071c855:
    PUSH EDX
script_0071c856:
    CALL scriptCopyBytes
script_0071c85b:
    ADD ESP,0xc
script_0071c85e:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071c861:
    MOV ESI,dword ptr [EAX + 0x4]
script_0071c864:
    DEC ESI
script_0071c865:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071c868:
    MOV dword ptr [EAX + 0x4],ESI
script_0071c86b:
    JMP script_0071ca28
script_0071c870:
    MOV EDX,dword ptr [EBP + -0x18]
script_0071c873:
    MOV EBX,dword ptr [EDX + 0xc]
script_0071c876:
    LEA EAX,[EBX + 0x1]
script_0071c879:
    MOV EDX,dword ptr [EDX + 0x8]
script_0071c87c:
    CMP EAX,EDX
script_0071c87e:
    JG script_0071c888
script_0071c880:
    MOV EDX,dword ptr [EBP + -0x18]
script_0071c883:
    MOV dword ptr [EDX + 0xc],EAX
script_0071c886:
    JMP script_0071c8e8
script_0071c888:
    ADD EDX,0x8
script_0071c88b:
    CMP EAX,EDX
script_0071c88d:
    JG script_0071c891
script_0071c88f:
    MOV EAX,EDX
script_0071c891:
    MOV EDX,dword ptr [EBP + -0x18]
script_0071c894:
    MOV EBX,dword ptr [EDX + 0x14]
script_0071c897:
    MOV EDI,dword ptr [EDX + 0x10]
script_0071c89a:
    ADD EAX,EAX
script_0071c89c:
    ADD EAX,EAX
script_0071c89e:
    MOV dword ptr [EBP + -0x24],EDI
script_0071c8a1:
    LEA ESI,[EAX + EAX*0x1]
script_0071c8a4:
    ADD ESI,EAX
script_0071c8a6:
    MOV EAX,dword ptr [EBX]
script_0071c8a8:
    MOV ECX,EBX
script_0071c8aa:
    PUSH ESI
script_0071c8ab:
    PUSH EDI
script_0071c8ac:
    CALL dword ptr [EAX + 0x1c]
script_0071c8af:
    MOV dword ptr [EBP + -0x28],EAX
script_0071c8b2:
    MOV EDX,dword ptr [EBX]
script_0071c8b4:
    MOV EAX,EDI
script_0071c8b6:
    MOV ECX,EBX
script_0071c8b8:
    PUSH EAX
script_0071c8b9:
    CALL dword ptr [EDX + 0x8]
script_0071c8bc:
    MOV EDX,EAX
script_0071c8be:
    MOV ECX,dword ptr [EBP + -0x28]
script_0071c8c1:
    MOVZX ECX,CL
script_0071c8c4:
    TEST ECX,ECX
script_0071c8c6:
    JZ script_0071c9f9
script_0071c8cc:
    MOV ESI,dword ptr [EBP + -0x18]
script_0071c8cf:
    MOV EBX,dword ptr [ESI + 0xc]
script_0071c8d2:
    MOV EAX,0xaaaaaaab
script_0071c8d7:
    MUL EDX
script_0071c8d9:
    SHR EDX,0x3
script_0071c8dc:
    MOV dword ptr [ESI + 0x8],EDX
script_0071c8df:
    MOV dword ptr [ESI + 0x10],ECX
script_0071c8e2:
    LEA ECX,[EBX + 0x1]
script_0071c8e5:
    MOV dword ptr [ESI + 0xc],ECX
script_0071c8e8:
    MOV EDX,EBX
script_0071c8ea:
    LEA ECX,[EBX + 0x1]
script_0071c8ed:
    CMP EBX,ECX
script_0071c8ef:
    MOV dword ptr [EBP + -0x24],ECX
script_0071c8f2:
    JGE script_0071c91f
script_0071c8f4:
    LEA ECX,[EDX + EDX*0x1]
script_0071c8f7:
    ADD ECX,ECX
script_0071c8f9:
    LEA EAX,[ECX + ECX*0x1]
script_0071c8fc:
    ADD EAX,ECX
script_0071c8fe:
    MOV ESI,dword ptr [EBP + -0x18]
script_0071c901:
    MOV ESI,dword ptr [ESI + 0x10]
script_0071c904:
    MOV EDI,EAX
script_0071c906:
    ADD EDI,ESI
script_0071c908:
    JZ script_0071c917
script_0071c90a:
    XOR ECX,ECX
script_0071c90c:
    MOV dword ptr [ESI + EAX*0x1],ECX
script_0071c90f:
    MOV dword ptr [ESI + EAX*0x1 + 0x4],ECX
script_0071c913:
    MOV dword ptr [ESI + EAX*0x1 + 0x8],ECX
script_0071c917:
    INC EDX
script_0071c918:
    MOV ECX,dword ptr [EBP + -0x24]
script_0071c91b:
    CMP EDX,ECX
script_0071c91d:
    JL script_0071c8f4
script_0071c91f:
    MOV dword ptr [EBP + -0x3c],EBX
script_0071c922:
    TEST EBX,EBX
script_0071c924:
    JGE script_0071c600
script_0071c92a:
    MOV ECX,dword ptr [EBP + -0x18]
script_0071c92d:
    MOV EAX,dword ptr [ECX]
script_0071c92f:
    CALL dword ptr [EAX + 0x28]
script_0071c932:
    MOV dword ptr [EBP + -0x38],0x0
script_0071c939:
    MOV EAX,dword ptr [EBP + -0x3c]
script_0071c93c:
    TEST EAX,EAX
script_0071c93e:
    MOV dword ptr [EBP + -0x28],EAX
script_0071c941:
    JL script_0071ca28
script_0071c947:
    MOV EDI,dword ptr [EBP + -0x40]
script_0071c94a:
    MOV dword ptr [EBP + -0x20],EDI
script_0071c94d:
    MOV EDI,EAX
script_0071c94f:
    LEA EAX,[EDI + 0x1]
script_0071c952:
    CMP EDI,EAX
script_0071c954:
    JGE script_0071c99d
script_0071c956:
    MOV EAX,EDI
script_0071c958:
    LEA EDX,[EAX + 0x1]
script_0071c95b:
    MOV dword ptr [EBP + -0x24],EDX
script_0071c95e:
    LEA EAX,[EDI + EDI*0x1]
script_0071c961:
    ADD EAX,EAX
script_0071c963:
    LEA ESI,[EAX + EAX*0x1]
script_0071c966:
    ADD ESI,EAX
script_0071c968:
    MOV EDX,dword ptr [EBP + -0x20]
script_0071c96b:
    MOV EBX,dword ptr [EDX + 0x8]
script_0071c96e:
    MOV EDX,dword ptr [ESI + EBX*0x1]
script_0071c971:
    TEST EDX,EDX
script_0071c973:
    JZ script_0071c981
script_0071c975:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071c97b:
    MOV EAX,dword ptr [ECX]
script_0071c97d:
    PUSH EDX
script_0071c97e:
    CALL dword ptr [EAX + 0x24]
script_0071c981:
    MOV EAX,dword ptr [ESI + EBX*0x1 + 0x4]
script_0071c985:
    TEST EAX,EAX
script_0071c987:
    JZ script_0071c995
script_0071c989:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b6a34]
    MOV ECX,dword ptr [EDX]
    POP EDX
script_0071c98f:
    MOV EDX,dword ptr [ECX]
script_0071c991:
    PUSH EAX
script_0071c992:
    CALL dword ptr [EDX + 0x24]
script_0071c995:
    INC EDI
script_0071c996:
    MOV EAX,dword ptr [EBP + -0x24]
script_0071c999:
    CMP EDI,EAX
script_0071c99b:
    JL script_0071c95e
script_0071c99d:
    MOV ESI,dword ptr [EBP + -0x20]
script_0071c9a0:
    MOV ESI,dword ptr [ESI + 0x4]
script_0071c9a3:
    MOV EAX,ESI
script_0071c9a5:
    SUB EAX,dword ptr [EBP + -0x28]
script_0071c9a8:
    DEC EAX
script_0071c9a9:
    TEST EAX,EAX
script_0071c9ab:
    JLE script_0071c9f0
script_0071c9ad:
    MOV EBX,dword ptr [EBP + -0x28]
script_0071c9b0:
    LEA EDI,[EBX + EBX*0x1]
script_0071c9b3:
    ADD EDI,EDI
script_0071c9b5:
    LEA ECX,[EDI + EDI*0x1]
script_0071c9b8:
    ADD ECX,EDI
script_0071c9ba:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071c9bd:
    MOV EAX,dword ptr [EAX + 0x8]
script_0071c9c0:
    LEA EDX,[ECX + EAX*0x1]
script_0071c9c3:
    LEA EAX,[ECX + EAX*0x1 + 0xc]
script_0071c9c7:
    NEG EBX
script_0071c9c9:
    ADD EBX,EBX
script_0071c9cb:
    ADD EBX,EBX
script_0071c9cd:
    LEA ECX,[EBX + EBX*0x1]
script_0071c9d0:
    ADD ECX,EBX
script_0071c9d2:
    ADD ESI,ESI
script_0071c9d4:
    ADD ESI,ESI
script_0071c9d6:
    LEA EBX,[ESI + ESI*0x1]
script_0071c9d9:
    ADD EBX,ESI
script_0071c9db:
    LEA ESI,[ECX + EBX*0x1 + -0xc]
script_0071c9df:
    PUSH ESI
script_0071c9e0:
    PUSH EAX
script_0071c9e1:
    PUSH EDX
script_0071c9e2:
    CALL scriptCopyBytes
script_0071c9e7:
    ADD ESP,0xc
script_0071c9ea:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071c9ed:
    MOV ESI,dword ptr [EAX + 0x4]
script_0071c9f0:
    DEC ESI
script_0071c9f1:
    MOV EAX,dword ptr [EBP + -0x20]
script_0071c9f4:
    MOV dword ptr [EAX + 0x4],ESI
script_0071c9f7:
    JMP script_0071ca28
script_0071c9f9:
    MOV EAX,dword ptr [EBP + -0x18]
script_0071c9fc:
    LEA ECX,[EAX + 0x10]
script_0071c9ff:
    LEA EBX,[EAX + 0xc]
script_0071ca02:
    PUSH 0x8
script_0071ca04:
    MOV EDX,dword ptr [EBP + -0x1c]
script_0071ca07:
    PUSH 0x0
script_0071ca09:
    PUSH 0xc
script_0071ca0b:
    PUSH 0x1
script_0071ca0d:
    PUSH dword ptr [EAX + 0xc]
script_0071ca10:
    PUSH dword ptr [EAX + 0x14]
script_0071ca13:
    PUSH EBX
script_0071ca14:
    CALL scriptInsertArray
script_0071ca19:
    MOV EBX,EAX
script_0071ca1b:
    TEST EBX,EBX
script_0071ca1d:
    JL script_0071c91f
script_0071ca23:
    JMP script_0071c8e8
script_0071ca28:
    XOR EAX,EAX
script_0071ca2a:
    MOV EDI,dword ptr [EBP + -0x34]
script_0071ca2d:
    MOV ESI,dword ptr [EBP + -0x30]
script_0071ca30:
    MOV EBX,dword ptr [EBP + -0x2c]
script_0071ca33:
    MOV ECX,dword ptr [EBP + -0xc]
script_0071ca36:
    MOV dword ptr FS:[0x0],ECX
script_0071ca3d:
    MOV ESP,EBP
script_0071ca3f:
    POP EBP
script_0071ca40:
    RET 0xc
