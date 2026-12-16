//Complete original004a4510; recovery\native\output\garage_physical_runtime_tails\function_004a4510.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a4510:
    PUSH ESI
physicalRuntime_004a4511:
    PUSH EBP
physicalRuntime_004a4512:
    PUSH EBX
physicalRuntime_004a4513:
    SUB ESP,0x88
physicalRuntime_004a4519:
    MOV EBX,ECX
physicalRuntime_004a451b:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a4521:
    TEST ECX,ECX
physicalRuntime_004a4523:
    JZ physicalRuntime_004a4542
physicalRuntime_004a4525:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a4527:
    PUSH 0x70637274
physicalRuntime_004a452c:
    CALL dword ptr [EAX + 0xc]
physicalRuntime_004a452f:
    MOVZX EAX,AL
physicalRuntime_004a4532:
    TEST EAX,EAX
physicalRuntime_004a4534:
    JNZ physicalRuntime_004a4542
physicalRuntime_004a4536:
    TEST dword ptr [EBX + 0x250],0x10000
physicalRuntime_004a4540:
    JZ physicalRuntime_004a454c
physicalRuntime_004a4542:
    ADD ESP,0x88
physicalRuntime_004a4548:
    POP EBX
physicalRuntime_004a4549:
    POP EBP
physicalRuntime_004a454a:
    POP ESI
physicalRuntime_004a454b:
    RET
physicalRuntime_004a454c:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a4552:
    TEST ECX,ECX
physicalRuntime_004a4554:
    JZ physicalRuntime_004a457f
physicalRuntime_004a4556:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a4558:
    PUSH 0x434364eb
physicalRuntime_004a455d:
    CALL dword ptr [EAX + 0xc]
physicalRuntime_004a4560:
    MOVZX EAX,AL
physicalRuntime_004a4563:
    TEST EAX,EAX
physicalRuntime_004a4565:
    JZ physicalRuntime_004a4579
physicalRuntime_004a4567:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0092a780]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_004a456c:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a4572:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009317f0]
    MOV [EDX],EAX
    POP EDX
physicalRuntime_004a4577:
    JMP physicalRuntime_004a457f
physicalRuntime_004a4579:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a457f:
    XOR EAX,EAX
physicalRuntime_004a4581:
    MOV byte ptr [EBX + 0x390],AL
physicalRuntime_004a4587:
    MOV byte ptr [ECX + 0x70],AL
physicalRuntime_004a458a:
    MOV EDX,dword ptr [EBX + 0x78c]
physicalRuntime_004a4590:
    CMP dword ptr [EDX + 0x24],0x0
physicalRuntime_004a4594:
    JZ physicalRuntime_004a493a
physicalRuntime_004a459a:
    CALL physicalRuntimeDependency0043d018
physicalRuntime_004a459f:
    CMP dword ptr [EAX + 0x14],0x0
physicalRuntime_004a45a3:
    JZ physicalRuntime_004a4736
physicalRuntime_004a45a9:
    CALL physicalRuntimeDependency0043d018
physicalRuntime_004a45ae:
    MOVZX EAX,byte ptr [EAX + 0x20]
physicalRuntime_004a45b2:
    TEST EAX,EAX
physicalRuntime_004a45b4:
    JNZ physicalRuntime_004a4736
physicalRuntime_004a45ba:
    MOV EDX,dword ptr [EBX]
physicalRuntime_004a45bc:
    LEA EAX,[ESP + 0x30]
physicalRuntime_004a45c0:
    MOV ECX,EBX
physicalRuntime_004a45c2:
    PUSH EAX
physicalRuntime_004a45c3:
    CALL dword ptr [EDX]
physicalRuntime_004a45c5:
    CALL physicalRuntimeDependency0043d018
physicalRuntime_004a45ca:
    MOV ESI,EAX
physicalRuntime_004a45cc:
    MOV EBP,0xffffffff
physicalRuntime_004a45d1:
    XOR EAX,EAX
physicalRuntime_004a45d3:
    CMP dword ptr [ESI + 0x4],0x0
physicalRuntime_004a45d7:
    FLD dword ptr [physicalRuntimeConstant008fb018]
physicalRuntime_004a45dd:
    JLE physicalRuntime_004a4946
physicalRuntime_004a45e3:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004a45e7:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004a45eb:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_004a45ef:
    MOV dword ptr [ESP],EBX
physicalRuntime_004a45f2:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_004a45f6:
    MOV EDI,EAX
physicalRuntime_004a45f8:
    FXCH ST(3)
physicalRuntime_004a45fa:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_004a45fe:
    FXCH ST(1)
physicalRuntime_004a4600:
    FXCH ST(2)
physicalRuntime_004a4602:
    MOV EBX,dword ptr [ESI + 0x8]
physicalRuntime_004a4605:
    MOV EBX,dword ptr [EBX + EDI*0x4]
physicalRuntime_004a4608:
    LEA EDX,[ESP + 0x70]
physicalRuntime_004a460c:
    FXCH ST(2)
physicalRuntime_004a460e:
    FSTP dword ptr [ESP + 0x70]
physicalRuntime_004a4612:
    MOV ECX,EBX
physicalRuntime_004a4614:
    FSTP dword ptr [ESP + 0x74]
physicalRuntime_004a4618:
    FSTP dword ptr [ESP + 0x78]
physicalRuntime_004a461c:
    MOV EAX,dword ptr [EBX]
physicalRuntime_004a461e:
    PUSH EDX
physicalRuntime_004a461f:
    CALL dword ptr [EAX + 0x14]
physicalRuntime_004a4622:
    MOV EAX,dword ptr [EBX]
physicalRuntime_004a4624:
    ADD ESP,-0x8
physicalRuntime_004a4627:
    LEA EDX,[ESP + 0x84]
physicalRuntime_004a462e:
    MOV dword ptr [ESP],EDX
physicalRuntime_004a4631:
    MOV ECX,EBX
physicalRuntime_004a4633:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004a4637:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_004a463a:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_004a463e:
    MOV EDX,dword ptr [ESP + 0x7c]
physicalRuntime_004a4642:
    MOV ECX,dword ptr [ESP + 0x80]
physicalRuntime_004a4649:
    FLD dword ptr [ESP + 0x58]
physicalRuntime_004a464d:
    MOV EBX,dword ptr [ESP + 0x84]
physicalRuntime_004a4654:
    FLD dword ptr [ESP + 0x5c]
physicalRuntime_004a4658:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_004a465c:
    FSUB st(0), ST(3)
physicalRuntime_004a465e:
    FMUL st(0), ST(0)
physicalRuntime_004a4660:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_004a4667:
    FSUB st(0), ST(3)
physicalRuntime_004a4669:
    FMUL st(0), ST(0)
physicalRuntime_004a466b:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_004a4672:
    FSUB st(0), ST(3)
physicalRuntime_004a4674:
    FXCH ST(1)
physicalRuntime_004a4676:
    FADDP ST(2), ST(0)
physicalRuntime_004a4678:
    FMUL st(0), ST(0)
physicalRuntime_004a467a:
    FADDP ST(1), ST(0)
physicalRuntime_004a467c:
    FCOM dword ptr [ESP + 0x8]
physicalRuntime_004a4680:
    FNSTSW AX
physicalRuntime_004a4682:
    SAHF
physicalRuntime_004a4683:
    JNC physicalRuntime_004a4697
physicalRuntime_004a4685:
    FST dword ptr [ESP + 0x8]
physicalRuntime_004a4689:
    MOV EBP,EDI
physicalRuntime_004a468b:
    MOV dword ptr [ESP + 0x60],EDX
physicalRuntime_004a468f:
    MOV dword ptr [ESP + 0x64],ECX
physicalRuntime_004a4693:
    MOV dword ptr [ESP + 0x68],EBX
physicalRuntime_004a4697:
    FSTP ST(0)
physicalRuntime_004a4699:
    INC EDI
physicalRuntime_004a469a:
    CMP EDI,dword ptr [ESI + 0x4]
physicalRuntime_004a469d:
    JL physicalRuntime_004a4602
physicalRuntime_004a46a3:
    FSTP ST(0)
physicalRuntime_004a46a5:
    FSTP ST(0)
physicalRuntime_004a46a7:
    FSTP ST(0)
physicalRuntime_004a46a9:
    MOV EBX,dword ptr [ESP]
physicalRuntime_004a46ac:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_004a46b0:
    MOV ECX,EBX
physicalRuntime_004a46b2:
    LEA EDX,[ESP + 0x60]
physicalRuntime_004a46b6:
    CALL Native004a4fa8
physicalRuntime_004a46bb:
    MOVZX EAX,AL
physicalRuntime_004a46be:
    TEST EAX,EAX
physicalRuntime_004a46c0:
    JZ physicalRuntime_004a472d
physicalRuntime_004a46c2:
    MOV EDX,dword ptr [ESP + 0x60]
physicalRuntime_004a46c6:
    MOV dword ptr [ESP + 0x24],EDX
physicalRuntime_004a46ca:
    MOV EDX,dword ptr [ESP + 0x64]
physicalRuntime_004a46ce:
    MOV dword ptr [ESP + 0x28],EDX
physicalRuntime_004a46d2:
    MOV EDX,dword ptr [ESP + 0x68]
physicalRuntime_004a46d6:
    MOV dword ptr [ESP + 0x2c],EDX
physicalRuntime_004a46da:
    MOV EAX,dword ptr [ESI + 0x8]
physicalRuntime_004a46dd:
    MOV EBP,dword ptr [EAX + EBP*0x4]
physicalRuntime_004a46e0:
    MOV EAX,dword ptr [EBP]
physicalRuntime_004a46e3:
    LEA ESI,[ESP + 0x60]
physicalRuntime_004a46e7:
    MOV ECX,EBP
physicalRuntime_004a46e9:
    PUSH ESI
physicalRuntime_004a46ea:
    CALL dword ptr [EAX + 0x14]
physicalRuntime_004a46ed:
    MOV EDX,dword ptr [EBP]
physicalRuntime_004a46f0:
    ADD ESP,-0x8
physicalRuntime_004a46f3:
    LEA EAX,[ESP + 0x20]
physicalRuntime_004a46f7:
    MOV dword ptr [ESP],EAX
physicalRuntime_004a46fa:
    MOV ECX,EBP
physicalRuntime_004a46fc:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004a4700:
    CALL dword ptr [EDX + 0x10]
physicalRuntime_004a4703:
    MOV EAX,dword ptr [ESP + 0x18]
physicalRuntime_004a4707:
    MOV EBP,dword ptr [ESP + 0x1c]
physicalRuntime_004a470b:
    MOV ESI,dword ptr [ESP + 0x20]
physicalRuntime_004a470f:
    MOV dword ptr [ESP + 0xc],EAX
physicalRuntime_004a4713:
    LEA EAX,[ESP + 0xc]
physicalRuntime_004a4717:
    MOV ECX,EBX
physicalRuntime_004a4719:
    MOV dword ptr [ESP + 0x10],EBP
physicalRuntime_004a471d:
    MOV dword ptr [ESP + 0x14],ESI
physicalRuntime_004a4721:
    PUSH EAX
physicalRuntime_004a4722:
    LEA EDX,[ESP + 0x28]
physicalRuntime_004a4726:
    CALL Native004a4950
physicalRuntime_004a472b:
    JMP physicalRuntime_004a473d
physicalRuntime_004a472d:
    MOV ECX,EBX
physicalRuntime_004a472f:
    CALL Native004a4c10
physicalRuntime_004a4734:
    JMP physicalRuntime_004a473d
physicalRuntime_004a4736:
    MOV ECX,EBX
physicalRuntime_004a4738:
    CALL Native004a4c10
physicalRuntime_004a473d:
    XOR EBP,EBP
physicalRuntime_004a473f:
    CMP dword ptr [EBX + 0x4b8],0x0
physicalRuntime_004a4746:
    JLE physicalRuntime_004a4785
physicalRuntime_004a4748:
    XOR EDX,EDX
physicalRuntime_004a474a:
    LEA ESI,[EBP + EBP*0x4]
physicalRuntime_004a474e:
    ADD ESI,ESI
physicalRuntime_004a4750:
    ADD ESI,ESI
physicalRuntime_004a4752:
    LEA EAX,[ESI + ESI*0x1]
physicalRuntime_004a4755:
    ADD EAX,EAX
physicalRuntime_004a4757:
    ADD EAX,EAX
physicalRuntime_004a4759:
    ADD EAX,EAX
physicalRuntime_004a475b:
    SUB EAX,ESI
physicalRuntime_004a475d:
    MOV ESI,dword ptr [EBX + 0x4bc]
physicalRuntime_004a4763:
    INC EBP
physicalRuntime_004a4764:
    MOV dword ptr [EAX + ESI*0x1 + 0xd4],EDX
physicalRuntime_004a476b:
    MOV ESI,dword ptr [EBX + 0x4bc]
physicalRuntime_004a4771:
    MOV dword ptr [EAX + ESI*0x1 + 0xd0],EDX
physicalRuntime_004a4778:
    ADD EAX,0x12c
physicalRuntime_004a477d:
    CMP EBP,dword ptr [EBX + 0x4b8]
physicalRuntime_004a4783:
    JL physicalRuntime_004a475d
physicalRuntime_004a4785:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a478b:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a478d:
    PUSH 0x434364eb
physicalRuntime_004a4792:
    CALL dword ptr [EAX + 0xc]
physicalRuntime_004a4795:
    MOVZX EAX,AL
physicalRuntime_004a4798:
    TEST EAX,EAX
physicalRuntime_004a479a:
    JZ physicalRuntime_004a47c9
physicalRuntime_004a479c:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931420]
    MOV ECX,EDX
    POP EDX
physicalRuntime_004a47a1:
    CALL physicalRuntimeDependency006e0bc4
physicalRuntime_004a47a6:
    TEST EAX,EAX
physicalRuntime_004a47a8:
    JZ physicalRuntime_004a47c9
physicalRuntime_004a47aa:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931420]
    MOV ECX,EDX
    POP EDX
physicalRuntime_004a47af:
    CALL physicalRuntimeDependency006e0bc4
physicalRuntime_004a47b4:
    MOV EDX,dword ptr [EAX]
physicalRuntime_004a47b6:
    MOV ECX,EAX
physicalRuntime_004a47b8:
    CALL dword ptr [EDX + 0x8]
physicalRuntime_004a47bb:
    LEA EDX,[EBX + 0x5b0]
physicalRuntime_004a47c1:
    CMP EAX,EDX
physicalRuntime_004a47c3:
    JZ physicalRuntime_004a4924
physicalRuntime_004a47c9:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a47cf:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a47d1:
    PUSH 0x5a845c54
physicalRuntime_004a47d6:
    CALL dword ptr [EAX + 0xc]
physicalRuntime_004a47d9:
    MOVZX EAX,AL
physicalRuntime_004a47dc:
    TEST EAX,EAX
physicalRuntime_004a47de:
    JZ physicalRuntime_004a4863
physicalRuntime_004a47e4:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a47ea:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a47ec:
    PUSH 0x70637274
physicalRuntime_004a47f1:
    CALL dword ptr [EAX + 0xc]
physicalRuntime_004a47f4:
    MOVZX EAX,AL
physicalRuntime_004a47f7:
    TEST EAX,EAX
physicalRuntime_004a47f9:
    JNZ physicalRuntime_004a4863
physicalRuntime_004a47fb:
    XOR EBP,EBP
physicalRuntime_004a47fd:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_004a4802:
    TEST EAX,EAX
physicalRuntime_004a4804:
    JLE physicalRuntime_004a4863
physicalRuntime_004a4806:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_004a480a:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal008fbc80]
    MOV EDI,dword ptr [EDX]
    POP EDX
physicalRuntime_004a4810:
    MOV ECX,EBP
physicalRuntime_004a4812:
    CALL physicalRuntimeDependency004deaa0
physicalRuntime_004a4817:
    MOV ECX,dword ptr [EAX + 0x94]
physicalRuntime_004a481d:
    TEST ECX,ECX
physicalRuntime_004a481f:
    JZ physicalRuntime_004a4855
physicalRuntime_004a4821:
    CMP ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a4827:
    JZ physicalRuntime_004a4855
physicalRuntime_004a4829:
    CALL physicalRuntimeDependency00741e9c
physicalRuntime_004a482e:
    PUSH EDI
physicalRuntime_004a482f:
    MOV ECX,EAX
physicalRuntime_004a4831:
    CALL physicalRuntimeDependency004d11b4
physicalRuntime_004a4836:
    MOV ESI,EAX
physicalRuntime_004a4838:
    TEST ESI,ESI
physicalRuntime_004a483a:
    JZ physicalRuntime_004a4855
physicalRuntime_004a483c:
    MOV EDX,dword ptr [EBX + 0x78c]
physicalRuntime_004a4842:
    MOV ECX,dword ptr [EDX + 0x80]
physicalRuntime_004a4848:
    CALL physicalRuntimeDependency004f5584
physicalRuntime_004a484d:
    PUSH EAX
physicalRuntime_004a484e:
    MOV ECX,ESI
physicalRuntime_004a4850:
    CALL physicalRuntimeDependency004d5c3c
physicalRuntime_004a4855:
    INC EBP
physicalRuntime_004a4856:
    CALL physicalRuntimeDependency004deab4
physicalRuntime_004a485b:
    CMP EBP,EAX
physicalRuntime_004a485d:
    JL physicalRuntime_004a4810
physicalRuntime_004a485f:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_004a4863:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a4869:
    CALL physicalRuntimeDependency00741e9c
physicalRuntime_004a486e:
    TEST EAX,EAX
physicalRuntime_004a4870:
    JZ physicalRuntime_004a4884
physicalRuntime_004a4872:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a4878:
    CALL physicalRuntimeDependency00741e9c
physicalRuntime_004a487d:
    MOV ECX,EAX
physicalRuntime_004a487f:
    CALL physicalRuntimeDependency004d1d30
physicalRuntime_004a4884:
    MOV ECX,EBX
physicalRuntime_004a4886:
    CALL physicalRuntimeDependency0050c9c8
physicalRuntime_004a488b:
    MOV dword ptr [ESP + 0x6c],EAX
physicalRuntime_004a488f:
    MOV ECX,0x20747372
physicalRuntime_004a4894:
    PUSH 0x4
physicalRuntime_004a4896:
    LEA EDX,[ESP + 0x70]
physicalRuntime_004a489a:
    CALL physicalRuntimeDependency0050c9f4
physicalRuntime_004a489f:
    MOV EAX,dword ptr [EBX]
physicalRuntime_004a48a1:
    MOV ECX,EBX
physicalRuntime_004a48a3:
    CALL dword ptr [EAX + 0x7c]
physicalRuntime_004a48a6:
    MOV EAX,dword ptr [EBX]
physicalRuntime_004a48a8:
    MOV ECX,EBX
physicalRuntime_004a48aa:
    CALL dword ptr [EAX + 0x24]
physicalRuntime_004a48ad:
    MOV EAX,dword ptr [EBX + 0x78c]
physicalRuntime_004a48b3:
    TEST EAX,EAX
physicalRuntime_004a48b5:
    JZ physicalRuntime_004a48d9
physicalRuntime_004a48b7:
    MOVZX EAX,byte ptr [EAX + 0x11]
physicalRuntime_004a48bb:
    TEST EAX,EAX
physicalRuntime_004a48bd:
    JNZ physicalRuntime_004a48d9
physicalRuntime_004a48bf:
    CALL physicalRuntimeDependency004daba4
physicalRuntime_004a48c4:
    FCOMP dword ptr [physicalRuntimeConstant008fb01c]
physicalRuntime_004a48ca:
    FNSTSW AX
physicalRuntime_004a48cc:
    SAHF
physicalRuntime_004a48cd:
    JBE physicalRuntime_004a48d9
physicalRuntime_004a48cf:
    MOV EAX,dword ptr [EBX + 0x78c]
physicalRuntime_004a48d5:
    MOV byte ptr [EAX + 0x10],0x0
physicalRuntime_004a48d9:
    MOVZX EAX,byte ptr [EBX + 0x800]
physicalRuntime_004a48e0:
    TEST EAX,EAX
physicalRuntime_004a48e2:
    JZ physicalRuntime_004a48fe
physicalRuntime_004a48e4:
    PUSH 0x0
physicalRuntime_004a48e6:
    MOV ECX,dword ptr [EBX + 0x798]
physicalRuntime_004a48ec:
    CALL Native004c8030
physicalRuntime_004a48f1:
    MOV EAX,dword ptr [EBX + 0x78c]
physicalRuntime_004a48f7:
    MOV dword ptr [EAX + 0x1c],0x42c80000
physicalRuntime_004a48fe:
    XOR EAX,EAX
physicalRuntime_004a4900:
    MOV EDX,dword ptr [EBX + 0x4f0]
physicalRuntime_004a4906:
    MOV byte ptr [EBX + 0x800],AL
physicalRuntime_004a490c:
    MOV dword ptr [EBX + 0x4f8],EAX
physicalRuntime_004a4912:
    MOV EBP,dword ptr [EDX]
physicalRuntime_004a4914:
    MOV dword ptr [EBX + 0x528],EBP
physicalRuntime_004a491a:
    ADD ESP,0x88
physicalRuntime_004a4920:
    POP EBX
physicalRuntime_004a4921:
    POP EBP
physicalRuntime_004a4922:
    POP ESI
physicalRuntime_004a4923:
    RET
physicalRuntime_004a4924:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931420]
    MOV ECX,EDX
    POP EDX
physicalRuntime_004a4929:
    CALL physicalRuntimeDependency006e0bc4
physicalRuntime_004a492e:
    MOV EDX,dword ptr [EAX]
physicalRuntime_004a4930:
    MOV ECX,EAX
physicalRuntime_004a4932:
    CALL dword ptr [EDX + 0x10]
physicalRuntime_004a4935:
    JMP physicalRuntime_004a47c9
physicalRuntime_004a493a:
    MOV ECX,EBX
physicalRuntime_004a493c:
    CALL Native004a5cf0
physicalRuntime_004a4941:
    JMP physicalRuntime_004a473d
physicalRuntime_004a4946:
    FSTP ST(0)
physicalRuntime_004a4948:
    JMP physicalRuntime_004a46b0
