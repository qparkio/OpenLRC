//Complete original00470458; recovery\native\output\garage_physical_runtime_tails\function_00470458.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00470458:
    PUSH EDI
physicalRuntime_00470459:
    PUSH ESI
physicalRuntime_0047045a:
    PUSH EBP
physicalRuntime_0047045b:
    PUSH EBX
physicalRuntime_0047045c:
    SUB ESP,0x88
physicalRuntime_00470462:
    MOV EBX,ECX
physicalRuntime_00470464:
    MOVZX EAX,byte ptr [EBX + 0x1a0]
physicalRuntime_0047046b:
    TEST EAX,EAX
physicalRuntime_0047046d:
    JNZ physicalRuntime_00470c65
physicalRuntime_00470473:
    FLD dword ptr [physicalRuntimeConstant008fa968]
physicalRuntime_00470479:
    MOV EDI,dword ptr [EBX + 0x198]
physicalRuntime_0047047f:
    MOV EDI,dword ptr [EDI]
physicalRuntime_00470481:
    MOV EAX,dword ptr [ESP + 0x9c]
physicalRuntime_00470488:
    MOV EDX,dword ptr [EAX + 0x198]
physicalRuntime_0047048e:
    MOV ECX,dword ptr [EDX]
physicalRuntime_00470490:
    XOR ESI,ESI
physicalRuntime_00470492:
    MOV EAX,dword ptr [EBX + 0x8c]
physicalRuntime_00470498:
    TEST EAX,EAX
physicalRuntime_0047049a:
    JLE physicalRuntime_00470d8e
physicalRuntime_004704a0:
    FLDZ
physicalRuntime_004704a2:
    FLDZ
physicalRuntime_004704a4:
    FLDZ
physicalRuntime_004704a6:
    FLDZ
physicalRuntime_004704a8:
    FLDZ
physicalRuntime_004704aa:
    FLDZ
physicalRuntime_004704ac:
    LEA EDX,[ESI + ESI*0x1]
physicalRuntime_004704af:
    ADD EDX,EDX
physicalRuntime_004704b1:
    LEA EBP,[EDX + EDX*0x1]
physicalRuntime_004704b4:
    ADD EBP,EDX
physicalRuntime_004704b6:
    MOV dword ptr [ESP + 0x74],ECX
physicalRuntime_004704ba:
    FXCH ST(5)
physicalRuntime_004704bc:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_004704c0:
    FXCH ST(3)
physicalRuntime_004704c2:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_004704c6:
    FXCH ST(1)
physicalRuntime_004704c8:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_004704cc:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_004704d0:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_004704d4:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_004704d8:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_004704dc:
    MOV ECX,dword ptr [EBX + 0xa0]
physicalRuntime_004704e2:
    MOVZX EDX,byte ptr [EBP + ECX*0x1 + 0x4]
physicalRuntime_004704e7:
    TEST EDI,EDX
physicalRuntime_004704e9:
    JZ physicalRuntime_00470b9e
physicalRuntime_004704ef:
    MOV ECX,dword ptr [EBP + ECX*0x1]
physicalRuntime_004704f3:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_004704f8:
    MOVZX EAX,byte ptr [EAX + 0x2a]
physicalRuntime_004704fc:
    TEST EAX,EAX
physicalRuntime_004704fe:
    JZ physicalRuntime_00470b98
physicalRuntime_00470504:
    XOR EAX,EAX
physicalRuntime_00470506:
    MOV EDX,dword ptr [ESP + 0x9c]
physicalRuntime_0047050d:
    MOV EDX,dword ptr [EDX + 0x8c]
physicalRuntime_00470513:
    MOV dword ptr [ESP + 0x70],EDX
physicalRuntime_00470517:
    TEST EDX,EDX
physicalRuntime_00470519:
    JLE physicalRuntime_00470d62
physicalRuntime_0047051f:
    LEA EDX,[EAX + EAX*0x1]
physicalRuntime_00470522:
    ADD EDX,EDX
physicalRuntime_00470524:
    LEA ECX,[EDX + EDX*0x1]
physicalRuntime_00470527:
    ADD ECX,EDX
physicalRuntime_00470529:
    MOV dword ptr [ESP + 0x78],ECX
physicalRuntime_0047052d:
    MOV dword ptr [ESP + 0x48],EBP
physicalRuntime_00470531:
    MOV EBP,dword ptr [ESP + 0x74]
physicalRuntime_00470535:
    MOV dword ptr [ESP + 0x10],ESI
physicalRuntime_00470539:
    MOV ESI,dword ptr [ESP + 0x9c]
physicalRuntime_00470540:
    MOV dword ptr [ESP],EDI
physicalRuntime_00470543:
    MOV EDI,ECX
physicalRuntime_00470545:
    MOV dword ptr [ESP + 0x58],EBX
physicalRuntime_00470549:
    MOV EBX,EAX
physicalRuntime_0047054b:
    MOV EAX,dword ptr [ESP + 0x70]
physicalRuntime_0047054f:
    MOV ECX,dword ptr [ESI + 0xa0]
physicalRuntime_00470555:
    MOVZX EDX,byte ptr [EDI + ECX*0x1 + 0x4]
physicalRuntime_0047055a:
    TEST EBP,EDX
physicalRuntime_0047055c:
    JZ physicalRuntime_00470b75
physicalRuntime_00470562:
    MOV ECX,dword ptr [EDI + ECX*0x1]
physicalRuntime_00470565:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_0047056a:
    MOVZX EDX,byte ptr [EAX + 0x2a]
physicalRuntime_0047056e:
    TEST EDX,EDX
physicalRuntime_00470570:
    JNZ physicalRuntime_0047057d
physicalRuntime_00470572:
    MOV EAX,dword ptr [ESI + 0x8c]
physicalRuntime_00470578:
    JMP physicalRuntime_00470b75
physicalRuntime_0047057d:
    MOV EDX,dword ptr [ESP + 0x58]
physicalRuntime_00470581:
    MOV ECX,dword ptr [EDX + 0xa0]
physicalRuntime_00470587:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_0047058b:
    MOV ECX,dword ptr [EDX + ECX*0x1]
physicalRuntime_0047058e:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_00470593:
    MOVZX EDX,byte ptr [EAX + 0x32]
physicalRuntime_00470597:
    TEST EDX,EDX
physicalRuntime_00470599:
    JZ physicalRuntime_004705c5
physicalRuntime_0047059b:
    MOV EDX,dword ptr [ESP + 0xa0]
physicalRuntime_004705a2:
    MOV EDX,dword ptr [EDX]
physicalRuntime_004705a4:
    PUSH 0x10000001
physicalRuntime_004705a9:
    MOV ECX,dword ptr [ESP + 0xa4]
physicalRuntime_004705b0:
    CALL dword ptr [EDX + 0x78]
physicalRuntime_004705b3:
    MOVZX EAX,AL
physicalRuntime_004705b6:
    TEST EAX,EAX
physicalRuntime_004705b8:
    JZ physicalRuntime_004705c5
physicalRuntime_004705ba:
    MOV EAX,dword ptr [ESI + 0x8c]
physicalRuntime_004705c0:
    JMP physicalRuntime_00470b75
physicalRuntime_004705c5:
    MOV EDX,dword ptr [ESI + 0xa0]
physicalRuntime_004705cb:
    MOV ECX,dword ptr [EDI + EDX*0x1]
physicalRuntime_004705ce:
    CALL physicalRuntimeDependency006b7c8c
physicalRuntime_004705d3:
    MOVZX EDX,byte ptr [EAX + 0x32]
physicalRuntime_004705d7:
    TEST EDX,EDX
physicalRuntime_004705d9:
    JZ physicalRuntime_00470605
physicalRuntime_004705db:
    MOV EDX,dword ptr [ESP + 0xb0]
physicalRuntime_004705e2:
    MOV EDX,dword ptr [EDX]
physicalRuntime_004705e4:
    PUSH 0x10000001
physicalRuntime_004705e9:
    MOV ECX,dword ptr [ESP + 0xb4]
physicalRuntime_004705f0:
    CALL dword ptr [EDX + 0x78]
physicalRuntime_004705f3:
    MOVZX EAX,AL
physicalRuntime_004705f6:
    TEST EAX,EAX
physicalRuntime_004705f8:
    JZ physicalRuntime_00470605
physicalRuntime_004705fa:
    MOV EAX,dword ptr [ESI + 0x8c]
physicalRuntime_00470600:
    JMP physicalRuntime_00470b75
physicalRuntime_00470605:
    MOV EDX,dword ptr [ESP + 0x10]
physicalRuntime_00470609:
    LEA ECX,[EDX + EDX*0x4]
physicalRuntime_0047060c:
    ADD ECX,ECX
physicalRuntime_0047060e:
    ADD ECX,ECX
physicalRuntime_00470610:
    SUB ECX,EDX
physicalRuntime_00470612:
    MOV EDX,dword ptr [ESP + 0x58]
physicalRuntime_00470616:
    MOV dword ptr [ESP + 0x6c],ECX
physicalRuntime_0047061a:
    MOV EDX,dword ptr [EDX + 0x90]
physicalRuntime_00470620:
    LEA ECX,[EBX + EBX*0x4]
physicalRuntime_00470623:
    MOV dword ptr [ESP + 0x70],EDX
physicalRuntime_00470627:
    ADD ECX,ECX
physicalRuntime_00470629:
    ADD ECX,ECX
physicalRuntime_0047062b:
    SUB ECX,EBX
physicalRuntime_0047062d:
    MOV EDX,dword ptr [ESI + 0x90]
physicalRuntime_00470633:
    MOV dword ptr [ESP + 0x60],ECX
physicalRuntime_00470637:
    MOV dword ptr [ESP + 0x5c],EDX
physicalRuntime_0047063b:
    FLD dword ptr [EDX + ECX*0x8 + 0x80]
physicalRuntime_00470642:
    FLD dword ptr [EDX + ECX*0x8 + 0x8c]
physicalRuntime_00470649:
    FCOM ST(1)
physicalRuntime_0047064b:
    FNSTSW AX
physicalRuntime_0047064d:
    SAHF
physicalRuntime_0047064e:
    JC physicalRuntime_00470676
physicalRuntime_00470650:
    FLD dword ptr [EDX + ECX*0x8 + 0x84]
physicalRuntime_00470657:
    FCOMP dword ptr [EDX + ECX*0x8 + 0x90]
physicalRuntime_0047065e:
    FNSTSW AX
physicalRuntime_00470660:
    SAHF
physicalRuntime_00470661:
    JA physicalRuntime_00470676
physicalRuntime_00470663:
    FLD dword ptr [EDX + ECX*0x8 + 0x88]
physicalRuntime_0047066a:
    FCOMP dword ptr [EDX + ECX*0x8 + 0x94]
physicalRuntime_00470671:
    FNSTSW AX
physicalRuntime_00470673:
    SAHF
physicalRuntime_00470674:
    JBE physicalRuntime_0047067d
physicalRuntime_00470676:
    MOV EDX,0x1
physicalRuntime_0047067b:
    JMP physicalRuntime_0047067f
physicalRuntime_0047067d:
    XOR EDX,EDX
physicalRuntime_0047067f:
    TEST EDX,EDX
physicalRuntime_00470681:
    JNZ physicalRuntime_0047075e
physicalRuntime_00470687:
    MOV ECX,dword ptr [ESP + 0x6c]
physicalRuntime_0047068b:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_0047068f:
    FXCH ST(1)
physicalRuntime_00470691:
    FCOMP dword ptr [EDX + ECX*0x8 + 0x8c]
physicalRuntime_00470698:
    FNSTSW AX
physicalRuntime_0047069a:
    SAHF
physicalRuntime_0047069b:
    JA physicalRuntime_00470758
physicalRuntime_004706a1:
    FCOMP dword ptr [EDX + ECX*0x8 + 0x80]
physicalRuntime_004706a8:
    FNSTSW AX
physicalRuntime_004706aa:
    SAHF
physicalRuntime_004706ab:
    JC physicalRuntime_00470754
physicalRuntime_004706b1:
    MOV EDX,dword ptr [ESP + 0x5c]
physicalRuntime_004706b5:
    MOV ECX,dword ptr [ESP + 0x60]
physicalRuntime_004706b9:
    FLD dword ptr [EDX + ECX*0x8 + 0x84]
physicalRuntime_004706c0:
    MOV ECX,dword ptr [ESP + 0x6c]
physicalRuntime_004706c4:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_004706c8:
    FCOMP dword ptr [EDX + ECX*0x8 + 0x90]
physicalRuntime_004706cf:
    FNSTSW AX
physicalRuntime_004706d1:
    SAHF
physicalRuntime_004706d2:
    JA physicalRuntime_00470750
physicalRuntime_004706d4:
    MOV EDX,dword ptr [ESP + 0x5c]
physicalRuntime_004706d8:
    MOV ECX,dword ptr [ESP + 0x60]
physicalRuntime_004706dc:
    FLD dword ptr [EDX + ECX*0x8 + 0x90]
physicalRuntime_004706e3:
    MOV ECX,dword ptr [ESP + 0x6c]
physicalRuntime_004706e7:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_004706eb:
    FCOMP dword ptr [EDX + ECX*0x8 + 0x84]
physicalRuntime_004706f2:
    FNSTSW AX
physicalRuntime_004706f4:
    SAHF
physicalRuntime_004706f5:
    JC physicalRuntime_0047074c
physicalRuntime_004706f7:
    MOV EDX,dword ptr [ESP + 0x5c]
physicalRuntime_004706fb:
    MOV ECX,dword ptr [ESP + 0x60]
physicalRuntime_004706ff:
    FLD dword ptr [EDX + ECX*0x8 + 0x88]
physicalRuntime_00470706:
    MOV ECX,dword ptr [ESP + 0x6c]
physicalRuntime_0047070a:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_0047070e:
    FCOMP dword ptr [EDX + ECX*0x8 + 0x94]
physicalRuntime_00470715:
    FNSTSW AX
physicalRuntime_00470717:
    SAHF
physicalRuntime_00470718:
    JA physicalRuntime_00470748
physicalRuntime_0047071a:
    MOV EDX,dword ptr [ESP + 0x5c]
physicalRuntime_0047071e:
    MOV ECX,dword ptr [ESP + 0x60]
physicalRuntime_00470722:
    FLD dword ptr [EDX + ECX*0x8 + 0x94]
physicalRuntime_00470729:
    MOV ECX,dword ptr [ESP + 0x6c]
physicalRuntime_0047072d:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_00470731:
    FCOMP dword ptr [EDX + ECX*0x8 + 0x88]
physicalRuntime_00470738:
    FNSTSW AX
physicalRuntime_0047073a:
    SAHF
physicalRuntime_0047073b:
    JNC physicalRuntime_00470741
physicalRuntime_0047073d:
    XOR EDX,EDX
physicalRuntime_0047073f:
    JMP physicalRuntime_00470764
physicalRuntime_00470741:
    MOV EDX,0x1
physicalRuntime_00470746:
    JMP physicalRuntime_00470764
physicalRuntime_00470748:
    XOR EDX,EDX
physicalRuntime_0047074a:
    JMP physicalRuntime_00470764
physicalRuntime_0047074c:
    XOR EDX,EDX
physicalRuntime_0047074e:
    JMP physicalRuntime_00470764
physicalRuntime_00470750:
    XOR EDX,EDX
physicalRuntime_00470752:
    JMP physicalRuntime_00470764
physicalRuntime_00470754:
    XOR EDX,EDX
physicalRuntime_00470756:
    JMP physicalRuntime_00470764
physicalRuntime_00470758:
    FSTP ST(0)
physicalRuntime_0047075a:
    XOR EDX,EDX
physicalRuntime_0047075c:
    JMP physicalRuntime_00470764
physicalRuntime_0047075e:
    FSTP ST(1)
physicalRuntime_00470760:
    FSTP ST(0)
physicalRuntime_00470762:
    XOR EDX,EDX
physicalRuntime_00470764:
    TEST EDX,EDX
physicalRuntime_00470766:
    JNZ physicalRuntime_00470779
physicalRuntime_00470768:
    FLD dword ptr [physicalRuntimeConstant008fa968]
physicalRuntime_0047076e:
    FLD dword ptr [physicalRuntimeConstant008fa970]
physicalRuntime_00470774:
    JMP physicalRuntime_00470ac6
physicalRuntime_00470779:
    MOV EAX,dword ptr [ESP + 0x70]
physicalRuntime_0047077d:
    MOV EDX,dword ptr [ESP + 0x60]
physicalRuntime_00470781:
    MOV ECX,dword ptr [ESP + 0x5c]
physicalRuntime_00470785:
    MOV dword ptr [ESP + 0x70],EAX
physicalRuntime_00470789:
    MOV dword ptr [ESP + 0x78],EDI
physicalRuntime_0047078d:
    MOV EDI,dword ptr [ESP + 0x6c]
physicalRuntime_00470791:
    FLD dword ptr [EAX + EDI*0x8 + 0x48]
physicalRuntime_00470795:
    FST dword ptr [ESP + 0x34]
physicalRuntime_00470799:
    FLD ST(0)
physicalRuntime_0047079b:
    FLD dword ptr [EAX + EDI*0x8 + 0x4c]
physicalRuntime_0047079f:
    FLD ST(0)
physicalRuntime_004707a1:
    FXCH ST(1)
physicalRuntime_004707a3:
    FST dword ptr [ESP + 0x24]
physicalRuntime_004707a7:
    FLD dword ptr [EAX + EDI*0x8 + 0x50]
physicalRuntime_004707ab:
    FST dword ptr [ESP + 0x38]
physicalRuntime_004707af:
    FLD dword ptr [ECX + EDX*0x8 + 0x48]
physicalRuntime_004707b3:
    FMUL ST(4), ST(0)
physicalRuntime_004707b5:
    FST dword ptr [ESP + 0x18]
physicalRuntime_004707b9:
    FLD dword ptr [ECX + EDX*0x8 + 0x4c]
physicalRuntime_004707bd:
    FMUL ST(4), ST(0)
physicalRuntime_004707bf:
    FXCH ST(4)
physicalRuntime_004707c1:
    FADDP ST(5), ST(0)
physicalRuntime_004707c3:
    FXCH ST(3)
physicalRuntime_004707c5:
    FST dword ptr [ESP + 0x1c]
physicalRuntime_004707c9:
    FLD dword ptr [ECX + EDX*0x8 + 0x50]
physicalRuntime_004707cd:
    FMUL ST(2), ST(0)
physicalRuntime_004707cf:
    FXCH ST(2)
physicalRuntime_004707d1:
    FADDP ST(5), ST(0)
physicalRuntime_004707d3:
    FXCH ST(1)
physicalRuntime_004707d5:
    FST dword ptr [ESP + 0x20]
physicalRuntime_004707d9:
    FXCH ST(3)
physicalRuntime_004707db:
    FMUL st(0), ST(4)
physicalRuntime_004707dd:
    FXCH ST(1)
physicalRuntime_004707df:
    FMUL st(0), ST(4)
physicalRuntime_004707e1:
    FLD dword ptr [ECX + EDX*0x8 + 0x24]
physicalRuntime_004707e5:
    FXCH ST(4)
physicalRuntime_004707e7:
    FMUL st(0), ST(5)
physicalRuntime_004707e9:
    FXCH ST(4)
physicalRuntime_004707eb:
    FST dword ptr [ESP + 0x40]
physicalRuntime_004707ef:
    FXCH ST(6)
physicalRuntime_004707f1:
    FSUBRP ST(2), ST(0)
physicalRuntime_004707f3:
    FLD dword ptr [EAX + EDI*0x8 + 0x24]
physicalRuntime_004707f7:
    FSUB ST(6), ST(0)
physicalRuntime_004707f9:
    FXCH ST(3)
physicalRuntime_004707fb:
    FSUBRP ST(1), ST(0)
physicalRuntime_004707fd:
    FXCH ST(2)
physicalRuntime_004707ff:
    FSTP dword ptr [ESP + 0x28]
physicalRuntime_00470803:
    FXCH ST(3)
physicalRuntime_00470805:
    FMUL st(0), ST(0)
physicalRuntime_00470807:
    FXCH ST(4)
physicalRuntime_00470809:
    FSTP dword ptr [ESP + 0x68]
physicalRuntime_0047080d:
    FLD dword ptr [EAX + EDI*0x8 + 0x28]
physicalRuntime_00470811:
    FST dword ptr [ESP + 0x2c]
physicalRuntime_00470815:
    FLD dword ptr [ECX + EDX*0x8 + 0x28]
physicalRuntime_00470819:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047081b:
    FSTP dword ptr [ESP + 0x64]
physicalRuntime_0047081f:
    FLD dword ptr [EAX + EDI*0x8 + 0x2c]
physicalRuntime_00470823:
    FST dword ptr [ESP + 0x30]
physicalRuntime_00470827:
    FLD dword ptr [ECX + EDX*0x8 + 0x2c]
physicalRuntime_0047082b:
    FSUBRP ST(1), ST(0)
physicalRuntime_0047082d:
    FXCH ST(2)
physicalRuntime_0047082f:
    FSUBR dword ptr [EAX + EDI*0x8 + 0x50]
physicalRuntime_00470833:
    FMULP ST(2), ST(0)
physicalRuntime_00470835:
    MOV EDI,dword ptr [ESP + 0x78]
physicalRuntime_00470839:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_0047083d:
    FMULP ST(3), ST(0)
physicalRuntime_0047083f:
    FLD dword ptr [ESP + 0x64]
physicalRuntime_00470843:
    FMULP ST(1), ST(0)
physicalRuntime_00470845:
    FADDP ST(2), ST(0)
physicalRuntime_00470847:
    FADDP ST(1), ST(0)
physicalRuntime_00470849:
    FXCH ST(1)
physicalRuntime_0047084b:
    FSUBR dword ptr [physicalRuntimeConstant008fa96c]
physicalRuntime_00470851:
    FLD dword ptr [physicalRuntimeConstant008fa970]
physicalRuntime_00470857:
    FCOM ST(1)
physicalRuntime_00470859:
    FNSTSW AX
physicalRuntime_0047085b:
    SAHF
physicalRuntime_0047085c:
    FLD dword ptr [ECX + EDX*0x8 + 0x28]
physicalRuntime_00470860:
    FLD dword ptr [ECX + EDX*0x8 + 0x2c]
physicalRuntime_00470864:
    JZ physicalRuntime_00470d53
physicalRuntime_0047086a:
    FXCH ST(3)
physicalRuntime_0047086c:
    FDIVP ST(4), ST(0)
physicalRuntime_0047086e:
    FXCH ST(3)
physicalRuntime_00470870:
    FCOM ST(1)
physicalRuntime_00470872:
    FNSTSW AX
physicalRuntime_00470874:
    SAHF
physicalRuntime_00470875:
    JNC physicalRuntime_00470881
physicalRuntime_00470877:
    FSTP ST(0)
physicalRuntime_00470879:
    FLD dword ptr [physicalRuntimeConstant008fa970]
physicalRuntime_0047087f:
    JMP physicalRuntime_0047089a
physicalRuntime_00470881:
    MOV ECX,dword ptr [ESP + 0x6c]
physicalRuntime_00470885:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_00470889:
    FLD dword ptr [EDX + ECX*0x8 + 0x68]
physicalRuntime_0047088d:
    FCOM ST(1)
physicalRuntime_0047088f:
    FNSTSW AX
physicalRuntime_00470891:
    SAHF
physicalRuntime_00470892:
    FXCH ST(1)
physicalRuntime_00470894:
    JC physicalRuntime_00470898
physicalRuntime_00470896:
    FST ST(1)
physicalRuntime_00470898:
    FSTP ST(0)
physicalRuntime_0047089a:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_0047089e:
    FMUL st(0), ST(1)
physicalRuntime_004708a0:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_004708a4:
    FMUL st(0), ST(2)
physicalRuntime_004708a6:
    FXCH ST(2)
physicalRuntime_004708a8:
    FMUL dword ptr [ESP + 0x38]
physicalRuntime_004708ac:
    FXCH ST(1)
physicalRuntime_004708ae:
    FADD dword ptr [ESP + 0x28]
physicalRuntime_004708b2:
    FXCH ST(2)
physicalRuntime_004708b4:
    FADD dword ptr [ESP + 0x2c]
physicalRuntime_004708b8:
    FSUB st(0), ST(5)
physicalRuntime_004708ba:
    FXCH ST(1)
physicalRuntime_004708bc:
    FADD dword ptr [ESP + 0x30]
physicalRuntime_004708c0:
    FSUB st(0), ST(4)
physicalRuntime_004708c2:
    FXCH ST(2)
physicalRuntime_004708c4:
    FSUB dword ptr [ESP + 0x40]
physicalRuntime_004708c8:
    FMUL dword ptr [ESP + 0x18]
physicalRuntime_004708cc:
    FXCH ST(1)
physicalRuntime_004708ce:
    FMUL dword ptr [ESP + 0x1c]
physicalRuntime_004708d2:
    FADDP ST(1), ST(0)
physicalRuntime_004708d4:
    FXCH ST(1)
physicalRuntime_004708d6:
    FMUL dword ptr [ESP + 0x20]
physicalRuntime_004708da:
    FADDP ST(1), ST(0)
physicalRuntime_004708dc:
    FCOM ST(1)
physicalRuntime_004708de:
    FNSTSW AX
physicalRuntime_004708e0:
    SAHF
physicalRuntime_004708e1:
    JNC physicalRuntime_004708ed
physicalRuntime_004708e3:
    FSTP ST(0)
physicalRuntime_004708e5:
    FLD dword ptr [physicalRuntimeConstant008fa970]
physicalRuntime_004708eb:
    JMP physicalRuntime_00470906
physicalRuntime_004708ed:
    MOV EDX,dword ptr [ESP + 0x5c]
physicalRuntime_004708f1:
    MOV ECX,dword ptr [ESP + 0x60]
physicalRuntime_004708f5:
    FLD dword ptr [EDX + ECX*0x8 + 0x68]
physicalRuntime_004708f9:
    FCOM ST(1)
physicalRuntime_004708fb:
    FNSTSW AX
physicalRuntime_004708fd:
    SAHF
physicalRuntime_004708fe:
    FXCH ST(1)
physicalRuntime_00470900:
    JC physicalRuntime_00470904
physicalRuntime_00470902:
    FST ST(1)
physicalRuntime_00470904:
    FSTP ST(0)
physicalRuntime_00470906:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_0047090a:
    FMUL st(0), ST(1)
physicalRuntime_0047090c:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_00470910:
    FMUL st(0), ST(2)
physicalRuntime_00470912:
    FADDP ST(5), ST(0)
physicalRuntime_00470914:
    FXCH ST(1)
physicalRuntime_00470916:
    FMUL dword ptr [ESP + 0x20]
physicalRuntime_0047091a:
    FADDP ST(3), ST(0)
physicalRuntime_0047091c:
    FADD dword ptr [ESP + 0x40]
physicalRuntime_00470920:
    FST dword ptr [ESP + 0x3c]
physicalRuntime_00470924:
    FXCH ST(3)
physicalRuntime_00470926:
    FST dword ptr [ESP + 0x68]
physicalRuntime_0047092a:
    FLD dword ptr [ESP + 0x28]
physicalRuntime_0047092e:
    FSUBP ST(4), ST(0)
physicalRuntime_00470930:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00470934:
    FSUBP ST(1), ST(0)
physicalRuntime_00470936:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_0047093a:
    FSUBR st(0), ST(3)
physicalRuntime_0047093c:
    FXCH ST(4)
physicalRuntime_0047093e:
    FMUL dword ptr [ESP + 0x34]
physicalRuntime_00470942:
    FXCH ST(1)
physicalRuntime_00470944:
    FMUL dword ptr [ESP + 0x24]
physicalRuntime_00470948:
    FADDP ST(1), ST(0)
physicalRuntime_0047094a:
    FXCH ST(3)
physicalRuntime_0047094c:
    FMUL dword ptr [ESP + 0x38]
physicalRuntime_00470950:
    FADDP ST(3), ST(0)
physicalRuntime_00470952:
    FCOM ST(2)
physicalRuntime_00470954:
    FNSTSW AX
physicalRuntime_00470956:
    SAHF
physicalRuntime_00470957:
    JBE physicalRuntime_00470965
physicalRuntime_00470959:
    FSTP ST(2)
physicalRuntime_0047095b:
    FLD dword ptr [physicalRuntimeConstant008fa970]
physicalRuntime_00470961:
    FXCH ST(2)
physicalRuntime_00470963:
    JMP physicalRuntime_0047097e
physicalRuntime_00470965:
    MOV ECX,dword ptr [ESP + 0x6c]
physicalRuntime_00470969:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_0047096d:
    FLD dword ptr [EDX + ECX*0x8 + 0x68]
physicalRuntime_00470971:
    FCOM ST(3)
physicalRuntime_00470973:
    FNSTSW AX
physicalRuntime_00470975:
    SAHF
physicalRuntime_00470976:
    FXCH ST(3)
physicalRuntime_00470978:
    JC physicalRuntime_0047097c
physicalRuntime_0047097a:
    FST ST(3)
physicalRuntime_0047097c:
    FSTP ST(0)
physicalRuntime_0047097e:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_00470982:
    FMUL st(0), ST(3)
physicalRuntime_00470984:
    FLD ST(2)
physicalRuntime_00470986:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_0047098a:
    FMUL st(0), ST(5)
physicalRuntime_0047098c:
    MOV ECX,dword ptr [ESP + 0x6c]
physicalRuntime_00470990:
    FXCH ST(5)
physicalRuntime_00470992:
    FMUL dword ptr [ESP + 0x38]
physicalRuntime_00470996:
    MOV EDX,dword ptr [ESP + 0x70]
physicalRuntime_0047099a:
    FXCH ST(2)
physicalRuntime_0047099c:
    FADD dword ptr [ESP + 0x28]
physicalRuntime_004709a0:
    FST dword ptr [ESP + 0x4c]
physicalRuntime_004709a4:
    FXCH ST(5)
physicalRuntime_004709a6:
    FADD dword ptr [ESP + 0x2c]
physicalRuntime_004709aa:
    FST dword ptr [ESP + 0x64]
physicalRuntime_004709ae:
    FXCH ST(2)
physicalRuntime_004709b0:
    FADD dword ptr [ESP + 0x30]
physicalRuntime_004709b4:
    FSUBR ST(1), ST(0)
physicalRuntime_004709b6:
    FXCH ST(1)
physicalRuntime_004709b8:
    FMUL st(0), ST(0)
physicalRuntime_004709ba:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_004709be:
    FSUBP ST(6), ST(0)
physicalRuntime_004709c0:
    FXCH ST(5)
physicalRuntime_004709c2:
    FMUL st(0), ST(0)
physicalRuntime_004709c4:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_004709c8:
    FSUBP ST(3), ST(0)
physicalRuntime_004709ca:
    FXCH ST(2)
physicalRuntime_004709cc:
    FMUL st(0), ST(0)
physicalRuntime_004709ce:
    FADDP ST(2), ST(0)
physicalRuntime_004709d0:
    FXCH ST(4)
physicalRuntime_004709d2:
    FADDP ST(1), ST(0)
physicalRuntime_004709d4:
    FSQRT
physicalRuntime_004709d6:
    FLD dword ptr [EDX + ECX*0x8 + 0x60]
physicalRuntime_004709da:
    MOV EDX,dword ptr [ESP + 0x5c]
physicalRuntime_004709de:
    MOV ECX,dword ptr [ESP + 0x60]
physicalRuntime_004709e2:
    FLD dword ptr [EDX + ECX*0x8 + 0x60]
physicalRuntime_004709e6:
    FLD ST(1)
physicalRuntime_004709e8:
    FADD st(0), ST(1)
physicalRuntime_004709ea:
    FXCH ST(1)
physicalRuntime_004709ec:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_004709f0:
    FCHS
physicalRuntime_004709f2:
    FADD st(0), ST(2)
physicalRuntime_004709f4:
    FCOM ST(3)
physicalRuntime_004709f6:
    FNSTSW AX
physicalRuntime_004709f8:
    SAHF
physicalRuntime_004709f9:
    JNC physicalRuntime_00470abe
physicalRuntime_004709ff:
    FXCH ST(2)
physicalRuntime_00470a01:
    FCOM ST(3)
physicalRuntime_00470a03:
    FNSTSW AX
physicalRuntime_00470a05:
    SAHF
physicalRuntime_00470a06:
    JZ physicalRuntime_00470c74
physicalRuntime_00470a0c:
    FXCH ST(2)
physicalRuntime_00470a0e:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_00470a12:
    FLD ST(3)
physicalRuntime_00470a14:
    FSUB st(0), ST(5)
physicalRuntime_00470a16:
    FLD dword ptr [ESP + 0x3c]
physicalRuntime_00470a1a:
    FXCH ST(1)
physicalRuntime_00470a1c:
    FDIV st(0), ST(3)
physicalRuntime_00470a1e:
    FXCH ST(1)
physicalRuntime_00470a20:
    FSUB dword ptr [ESP + 0x4c]
physicalRuntime_00470a24:
    FDIV st(0), ST(3)
physicalRuntime_00470a26:
    FLD dword ptr [ESP + 0x68]
physicalRuntime_00470a2a:
    FSUB dword ptr [ESP + 0x64]
physicalRuntime_00470a2e:
    FXCH ST(1)
physicalRuntime_00470a30:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00470a34:
    FDIVRP ST(3), ST(0)
physicalRuntime_00470a36:
    FXCH ST(2)
physicalRuntime_00470a38:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_00470a3c:
    FXCH ST(1)
physicalRuntime_00470a3e:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_00470a42:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_00470a46:
    FXCH ST(3)
physicalRuntime_00470a48:
    FXCH ST(4)
physicalRuntime_00470a4a:
    FXCH ST(1)
physicalRuntime_00470a4c:
    FXCH ST(2)
physicalRuntime_00470a4e:
    FXCH ST(4)
physicalRuntime_00470a50:
    FXCH ST(4)
physicalRuntime_00470a52:
    FSTP dword ptr [ESP + 0x7c]
physicalRuntime_00470a56:
    FXCH ST(2)
physicalRuntime_00470a58:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_00470a5c:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_00470a60:
    FLD ST(0)
physicalRuntime_00470a62:
    FMUL st(0), ST(2)
physicalRuntime_00470a64:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_00470a68:
    FLD ST(0)
physicalRuntime_00470a6a:
    FMUL st(0), ST(4)
physicalRuntime_00470a6c:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_00470a70:
    FMUL ST(5), ST(0)
physicalRuntime_00470a72:
    FXCH ST(5)
physicalRuntime_00470a74:
    FADDP ST(6), ST(0)
physicalRuntime_00470a76:
    FXCH ST(2)
physicalRuntime_00470a78:
    FADD dword ptr [ESP + 0x4c]
physicalRuntime_00470a7c:
    FSTP dword ptr [ESP + 0xc]
physicalRuntime_00470a80:
    FXCH ST(1)
physicalRuntime_00470a82:
    FADD dword ptr [ESP + 0x64]
physicalRuntime_00470a86:
    FSTP dword ptr [ESP + 0x14]
physicalRuntime_00470a8a:
    FXCH ST(3)
physicalRuntime_00470a8c:
    FSTP dword ptr [ESP + 0x8]
physicalRuntime_00470a90:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_00470a94:
    FMUL ST(1), ST(0)
physicalRuntime_00470a96:
    FMUL ST(3), ST(0)
physicalRuntime_00470a98:
    FMULP ST(2), ST(0)
physicalRuntime_00470a9a:
    FSUBR dword ptr [ESP + 0x3c]
physicalRuntime_00470a9e:
    FXCH ST(3)
physicalRuntime_00470aa0:
    FSUBRP ST(1), ST(0)
physicalRuntime_00470aa2:
    FXCH ST(2)
physicalRuntime_00470aa4:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00470aa8:
    FSUBR dword ptr [ESP + 0x68]
physicalRuntime_00470aac:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_00470ab0:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_00470ab4:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_00470ab8:
    FLD dword ptr [ESP + 0x7c]
physicalRuntime_00470abc:
    JMP physicalRuntime_00470ac6
physicalRuntime_00470abe:
    FSTP ST(5)
physicalRuntime_00470ac0:
    FSTP ST(3)
physicalRuntime_00470ac2:
    FSTP ST(2)
physicalRuntime_00470ac4:
    FSTP ST(1)
physicalRuntime_00470ac6:
    FCOMP ST(1)
physicalRuntime_00470ac8:
    FNSTSW AX
physicalRuntime_00470aca:
    SAHF
physicalRuntime_00470acb:
    JBE physicalRuntime_00470b6d
physicalRuntime_00470ad1:
    FCOM dword ptr [ESP + 0x4]
physicalRuntime_00470ad5:
    FNSTSW AX
physicalRuntime_00470ad7:
    SAHF
physicalRuntime_00470ad8:
    JC physicalRuntime_00470ae7
physicalRuntime_00470ada:
    FSTP ST(0)
physicalRuntime_00470adc:
    MOV EAX,dword ptr [ESI + 0x8c]
physicalRuntime_00470ae2:
    JMP physicalRuntime_00470b75
physicalRuntime_00470ae7:
    FSTP dword ptr [ESP + 0x4]
physicalRuntime_00470aeb:
    MOV EDX,dword ptr [ESP + 0xa4]
physicalRuntime_00470af2:
    MOV ECX,dword ptr [ESP + 0xa4]
physicalRuntime_00470af9:
    FLD dword ptr [ESP + 0xc]
physicalRuntime_00470afd:
    FSTP dword ptr [EDX]
physicalRuntime_00470aff:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_00470b03:
    MOV EDX,dword ptr [ESP + 0xa4]
physicalRuntime_00470b0a:
    FSTP dword ptr [ECX + 0x4]
physicalRuntime_00470b0d:
    MOV ECX,dword ptr [ESP + 0x58]
physicalRuntime_00470b11:
    FLD dword ptr [ESP + 0x8]
physicalRuntime_00470b15:
    FSTP dword ptr [EDX + 0x8]
physicalRuntime_00470b18:
    MOV EDX,dword ptr [ESP + 0xa8]
physicalRuntime_00470b1f:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_00470b23:
    FSTP dword ptr [EDX]
physicalRuntime_00470b25:
    MOV EDX,dword ptr [ESP + 0xa8]
physicalRuntime_00470b2c:
    FLD dword ptr [ESP + 0x54]
physicalRuntime_00470b30:
    FSTP dword ptr [EDX + 0x4]
physicalRuntime_00470b33:
    MOV EDX,dword ptr [ESP + 0xa8]
physicalRuntime_00470b3a:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_00470b3e:
    FSTP dword ptr [EDX + 0x8]
physicalRuntime_00470b41:
    MOV EDX,dword ptr [ESP + 0x48]
physicalRuntime_00470b45:
    ADD EDX,dword ptr [ECX + 0xa0]
physicalRuntime_00470b4b:
    MOV ECX,dword ptr [ESP + 0xb4]
physicalRuntime_00470b52:
    MOV dword ptr [ECX],EDX
physicalRuntime_00470b54:
    MOV EDX,EDI
physicalRuntime_00470b56:
    MOV ECX,dword ptr [ESP + 0xb8]
physicalRuntime_00470b5d:
    ADD EDX,dword ptr [ESI + 0xa0]
physicalRuntime_00470b63:
    MOV dword ptr [ECX],EDX
physicalRuntime_00470b65:
    MOV EAX,dword ptr [ESI + 0x8c]
physicalRuntime_00470b6b:
    JMP physicalRuntime_00470b75
physicalRuntime_00470b6d:
    FSTP ST(0)
physicalRuntime_00470b6f:
    MOV EAX,dword ptr [ESI + 0x8c]
physicalRuntime_00470b75:
    ADD EDI,0xc
physicalRuntime_00470b78:
    INC EBX
physicalRuntime_00470b79:
    CMP EBX,EAX
physicalRuntime_00470b7b:
    JL physicalRuntime_0047054f
physicalRuntime_00470b81:
    MOV EBP,dword ptr [ESP + 0x48]
physicalRuntime_00470b85:
    MOV ESI,dword ptr [ESP + 0x10]
physicalRuntime_00470b89:
    MOV EDI,dword ptr [ESP]
physicalRuntime_00470b8c:
    MOV EBX,dword ptr [ESP + 0x58]
physicalRuntime_00470b90:
    MOV EAX,dword ptr [EBX + 0x8c]
physicalRuntime_00470b96:
    JMP physicalRuntime_00470b9e
physicalRuntime_00470b98:
    MOV EAX,dword ptr [EBX + 0x8c]
physicalRuntime_00470b9e:
    ADD EBP,0xc
physicalRuntime_00470ba1:
    INC ESI
physicalRuntime_00470ba2:
    CMP ESI,EAX
physicalRuntime_00470ba4:
    JL physicalRuntime_004704dc
physicalRuntime_00470baa:
    FLD dword ptr [ESP + 0x4]
physicalRuntime_00470bae:
    FLD dword ptr [physicalRuntimeConstant008fa970]
physicalRuntime_00470bb4:
    FCOM ST(1)
physicalRuntime_00470bb6:
    FNSTSW AX
physicalRuntime_00470bb8:
    SAHF
physicalRuntime_00470bb9:
    JBE physicalRuntime_00470c45
physicalRuntime_00470bbf:
    MOV EDX,dword ptr [ESP + 0xa4]
physicalRuntime_00470bc6:
    MOV ECX,dword ptr [ESP + 0xa8]
physicalRuntime_00470bcd:
    MOV EBX,dword ptr [ESP + 0xa4]
physicalRuntime_00470bd4:
    FLD dword ptr [EDX]
physicalRuntime_00470bd6:
    MOV EBP,dword ptr [ESP + 0xa8]
physicalRuntime_00470bdd:
    MOV ESI,dword ptr [ESP + 0xa4]
physicalRuntime_00470be4:
    FSUB dword ptr [ECX]
physicalRuntime_00470be6:
    MOV EDI,dword ptr [ESP + 0xa8]
physicalRuntime_00470bed:
    FLD ST(0)
physicalRuntime_00470bef:
    FLD dword ptr [EBX + 0x4]
physicalRuntime_00470bf2:
    FXCH ST(1)
physicalRuntime_00470bf4:
    FMUL st(0), ST(0)
physicalRuntime_00470bf6:
    FXCH ST(1)
physicalRuntime_00470bf8:
    FSUB dword ptr [EBP + 0x4]
physicalRuntime_00470bfb:
    FLD ST(0)
physicalRuntime_00470bfd:
    FMUL st(0), ST(0)
physicalRuntime_00470bff:
    FLD dword ptr [ESI + 0x8]
physicalRuntime_00470c02:
    FXCH ST(1)
physicalRuntime_00470c04:
    FADDP ST(3), ST(0)
physicalRuntime_00470c06:
    FSUB dword ptr [EDI + 0x8]
physicalRuntime_00470c09:
    FLD ST(0)
physicalRuntime_00470c0b:
    FMUL st(0), ST(0)
physicalRuntime_00470c0d:
    FADDP ST(3), ST(0)
physicalRuntime_00470c0f:
    FXCH ST(2)
physicalRuntime_00470c11:
    FSQRT
physicalRuntime_00470c13:
    FCOM ST(4)
physicalRuntime_00470c15:
    FNSTSW AX
physicalRuntime_00470c17:
    SAHF
physicalRuntime_00470c18:
    JZ physicalRuntime_00470d6d
physicalRuntime_00470c1e:
    FDIV ST(3), ST(0)
physicalRuntime_00470c20:
    FDIV ST(1), ST(0)
physicalRuntime_00470c22:
    FDIVP ST(2), ST(0)
physicalRuntime_00470c24:
    MOV EAX,dword ptr [ESP + 0xac]
physicalRuntime_00470c2b:
    MOV EDX,dword ptr [ESP + 0xac]
physicalRuntime_00470c32:
    MOV ECX,dword ptr [ESP + 0xac]
physicalRuntime_00470c39:
    FXCH ST(2)
physicalRuntime_00470c3b:
    FSTP dword ptr [EAX]
physicalRuntime_00470c3d:
    FXCH ST(1)
physicalRuntime_00470c3f:
    FSTP dword ptr [EDX + 0x4]
physicalRuntime_00470c42:
    FSTP dword ptr [ECX + 0x8]
physicalRuntime_00470c45:
    XOR EDX,EDX
physicalRuntime_00470c47:
    FCOMPP
physicalRuntime_00470c49:
    FNSTSW AX
physicalRuntime_00470c4b:
    SAHF
physicalRuntime_00470c4c:
    MOV EAX,0x1
physicalRuntime_00470c51:
    JA physicalRuntime_00470c55
physicalRuntime_00470c53:
    MOV EAX,EDX
physicalRuntime_00470c55:
    MOVZX EAX,AL
physicalRuntime_00470c58:
    ADD ESP,0x88
physicalRuntime_00470c5e:
    POP EBX
physicalRuntime_00470c5f:
    POP EBP
physicalRuntime_00470c60:
    POP ESI
physicalRuntime_00470c61:
    POP EDI
physicalRuntime_00470c62:
    RET 0x20
physicalRuntime_00470c65:
    XOR EAX,EAX
physicalRuntime_00470c67:
    ADD ESP,0x88
physicalRuntime_00470c6d:
    POP EBX
physicalRuntime_00470c6e:
    POP EBP
physicalRuntime_00470c6f:
    POP ESI
physicalRuntime_00470c70:
    POP EDI
physicalRuntime_00470c71:
    RET 0x20
physicalRuntime_00470c74:
    FSTP ST(0)
physicalRuntime_00470c76:
    FXCH ST(3)
physicalRuntime_00470c78:
    FSTP dword ptr [ESP + 0x80]
physicalRuntime_00470c7f:
    FXCH ST(3)
physicalRuntime_00470c81:
    FSTP dword ptr [ESP + 0x84]
physicalRuntime_00470c88:
    FXCH ST(1)
physicalRuntime_00470c8a:
    FSTP dword ptr [ESP + 0x2c]
physicalRuntime_00470c8e:
    FXCH ST(1)
physicalRuntime_00470c90:
    FSTP dword ptr [ESP + 0x30]
physicalRuntime_00470c94:
    FLD dword ptr [ESP + 0x24]
physicalRuntime_00470c98:
    FLD ST(0)
physicalRuntime_00470c9a:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_00470c9e:
    FMUL ST(1), ST(0)
physicalRuntime_00470ca0:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_00470ca4:
    FLD ST(0)
physicalRuntime_00470ca6:
    FLD dword ptr [ESP + 0x1c]
physicalRuntime_00470caa:
    FMUL ST(1), ST(0)
physicalRuntime_00470cac:
    FXCH ST(1)
physicalRuntime_00470cae:
    FSUBP ST(4), ST(0)
physicalRuntime_00470cb0:
    FXCH ST(3)
physicalRuntime_00470cb2:
    FST dword ptr [ESP + 0x44]
physicalRuntime_00470cb6:
    FMUL st(0), ST(0)
physicalRuntime_00470cb8:
    FLD dword ptr [ESP + 0x18]
physicalRuntime_00470cbc:
    FMUL ST(2), ST(0)
physicalRuntime_00470cbe:
    FMULP ST(5), ST(0)
physicalRuntime_00470cc0:
    FLD dword ptr [ESP + 0x34]
physicalRuntime_00470cc4:
    FMUL ST(3), ST(0)
physicalRuntime_00470cc6:
    FXCH ST(3)
physicalRuntime_00470cc8:
    FSUBP ST(2), ST(0)
physicalRuntime_00470cca:
    FXCH ST(1)
physicalRuntime_00470ccc:
    FST dword ptr [ESP + 0x38]
physicalRuntime_00470cd0:
    FXCH ST(3)
physicalRuntime_00470cd2:
    FMULP ST(2), ST(0)
physicalRuntime_00470cd4:
    FXCH ST(3)
physicalRuntime_00470cd6:
    FSUBP ST(1), ST(0)
physicalRuntime_00470cd8:
    FST dword ptr [ESP + 0x34]
physicalRuntime_00470cdc:
    FXCH ST(1)
physicalRuntime_00470cde:
    FMUL st(0), ST(0)
physicalRuntime_00470ce0:
    FADDP ST(2), ST(0)
physicalRuntime_00470ce2:
    FMUL st(0), ST(0)
physicalRuntime_00470ce4:
    FADDP ST(1), ST(0)
physicalRuntime_00470ce6:
    FSQRT
physicalRuntime_00470ce8:
    FCOM ST(1)
physicalRuntime_00470cea:
    FNSTSW AX
physicalRuntime_00470cec:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_00470cf0:
    SAHF
physicalRuntime_00470cf1:
    FLD dword ptr [ESP + 0x30]
physicalRuntime_00470cf5:
    FLD dword ptr [ESP + 0x2c]
physicalRuntime_00470cf9:
    FLD dword ptr [ESP + 0x84]
physicalRuntime_00470d00:
    FLD dword ptr [ESP + 0x80]
physicalRuntime_00470d07:
    JZ physicalRuntime_00470d30
physicalRuntime_00470d09:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_00470d0d:
    FLD dword ptr [ESP + 0x50]
physicalRuntime_00470d11:
    FDIV ST(1), ST(0)
physicalRuntime_00470d13:
    FXCH ST(1)
physicalRuntime_00470d15:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00470d19:
    FLD dword ptr [ESP + 0x38]
physicalRuntime_00470d1d:
    FDIV st(0), ST(1)
physicalRuntime_00470d1f:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_00470d23:
    FDIVR dword ptr [ESP + 0x34]
physicalRuntime_00470d27:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_00470d2b:
    JMP physicalRuntime_00470a50
physicalRuntime_00470d30:
    FLD dword ptr [physicalRuntimeConstant008fa970]
physicalRuntime_00470d36:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_00470d3a:
    FLD dword ptr [physicalRuntimeConstant008fa970]
physicalRuntime_00470d40:
    FSTP dword ptr [ESP + 0x54]
physicalRuntime_00470d44:
    FLD dword ptr [physicalRuntimeConstant008fa970]
physicalRuntime_00470d4a:
    FSTP dword ptr [ESP + 0x50]
physicalRuntime_00470d4e:
    JMP physicalRuntime_00470a50
physicalRuntime_00470d53:
    FSTP ST(3)
physicalRuntime_00470d55:
    FSTP ST(3)
physicalRuntime_00470d57:
    FLD dword ptr [physicalRuntimeConstant008fa974]
physicalRuntime_00470d5d:
    JMP physicalRuntime_00470881
physicalRuntime_00470d62:
    MOV EAX,dword ptr [EBX + 0x8c]
physicalRuntime_00470d68:
    JMP physicalRuntime_00470b9e
physicalRuntime_00470d6d:
    FSTP ST(0)
physicalRuntime_00470d6f:
    FSTP ST(0)
physicalRuntime_00470d71:
    FSTP ST(1)
physicalRuntime_00470d73:
    FSTP ST(0)
physicalRuntime_00470d75:
    FLD dword ptr [physicalRuntimeConstant008fa970]
physicalRuntime_00470d7b:
    FLD dword ptr [physicalRuntimeConstant008fa970]
physicalRuntime_00470d81:
    FLD dword ptr [physicalRuntimeConstant008fa970]
physicalRuntime_00470d87:
    FXCH ST(1)
physicalRuntime_00470d89:
    JMP physicalRuntime_00470c24
physicalRuntime_00470d8e:
    FLD dword ptr [physicalRuntimeConstant008fa970]
physicalRuntime_00470d94:
    JMP physicalRuntime_00470c45
