//Complete original004a65a8; recovery\native\output\garage_physical_lifecycle_tables\function_004a65a8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004a65a8:
    PUSH EDI
physicalRuntime_004a65a9:
    PUSH ESI
physicalRuntime_004a65aa:
    PUSH EBX
physicalRuntime_004a65ab:
    SUB ESP,0x48
physicalRuntime_004a65ae:
    MOV EBX,ECX
physicalRuntime_004a65b0:
    MOV ECX,EBX
physicalRuntime_004a65b2:
    CALL Native004782f0
physicalRuntime_004a65b7:
    FLD dword ptr [physicalRuntimeConstant008fb094]
physicalRuntime_004a65bd:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009a14a0]
    FMUL dword ptr [EDX]
    POP EDX
physicalRuntime_004a65c3:
    FSTP dword ptr [ESP + 0x44]
physicalRuntime_004a65c7:
    CALL physicalRuntimeDependency004cd54c
physicalRuntime_004a65cc:
    MOVZX EAX,AL
physicalRuntime_004a65cf:
    TEST EAX,EAX
physicalRuntime_004a65d1:
    JNZ physicalRuntime_004a66e0
physicalRuntime_004a65d7:
    MOV ECX,dword ptr [EBX + 0x794]
physicalRuntime_004a65dd:
    TEST ECX,ECX
physicalRuntime_004a65df:
    JZ physicalRuntime_004a65e6
physicalRuntime_004a65e1:
    CALL physicalRuntimeDependency004cf9d8
physicalRuntime_004a65e6:
    MOVZX EAX,byte ptr [EBX + 0x940]
physicalRuntime_004a65ed:
    TEST EAX,EAX
physicalRuntime_004a65ef:
    JZ physicalRuntime_004a660b
physicalRuntime_004a65f1:
    FLD dword ptr [EBX + 0x93c]
physicalRuntime_004a65f7:
    FADD dword ptr [ESP + 0x44]
physicalRuntime_004a65fb:
    FST dword ptr [EBX + 0x93c]
physicalRuntime_004a6601:
    FLD dword ptr [physicalRuntimeConstant008fb098]
physicalRuntime_004a6607:
    FXCH ST(1)
physicalRuntime_004a6609:
    JMP physicalRuntime_004a6643
physicalRuntime_004a660b:
    FLD dword ptr [EBX + 0x93c]
physicalRuntime_004a6611:
    FSUB dword ptr [ESP + 0x44]
physicalRuntime_004a6615:
    FLD dword ptr [physicalRuntimeConstant008fb098]
physicalRuntime_004a661b:
    FCOM ST(1)
physicalRuntime_004a661d:
    FNSTSW AX
physicalRuntime_004a661f:
    SAHF
physicalRuntime_004a6620:
    JBE physicalRuntime_004a663b
physicalRuntime_004a6622:
    FSTP ST(1)
physicalRuntime_004a6624:
    FLD dword ptr [physicalRuntimeConstant008fb098]
physicalRuntime_004a662a:
    XOR EAX,EAX
physicalRuntime_004a662c:
    MOV dword ptr [EBX + 0x93c],EAX
physicalRuntime_004a6632:
    MOV byte ptr [EBX + 0x941],0x0
physicalRuntime_004a6639:
    JMP physicalRuntime_004a6643
physicalRuntime_004a663b:
    FXCH ST(1)
physicalRuntime_004a663d:
    FST dword ptr [EBX + 0x93c]
physicalRuntime_004a6643:
    FCOMP ST(1)
physicalRuntime_004a6645:
    FNSTSW AX
physicalRuntime_004a6647:
    SAHF
physicalRuntime_004a6648:
    JBE physicalRuntime_004a69b9
physicalRuntime_004a664e:
    MOVZX EAX,byte ptr [EBX + 0x941]
physicalRuntime_004a6655:
    TEST EAX,EAX
physicalRuntime_004a6657:
    JNZ physicalRuntime_004a6660
physicalRuntime_004a6659:
    FSTP ST(0)
physicalRuntime_004a665b:
    JMP physicalRuntime_004a66e0
physicalRuntime_004a6660:
    FCOM ST(0)
physicalRuntime_004a6662:
    FNSTSW AX
physicalRuntime_004a6664:
    SAHF
physicalRuntime_004a6665:
    FST dword ptr [ESP + 0x40]
physicalRuntime_004a6669:
    JZ physicalRuntime_004a6695
physicalRuntime_004a666b:
    FSTP ST(0)
physicalRuntime_004a666d:
    MOV dword ptr [EBX + 0x260],0x0
physicalRuntime_004a6677:
    MOV EAX,dword ptr [EBX + 0x250]
physicalRuntime_004a667d:
    AND EAX,0xf7ffffff
physicalRuntime_004a6682:
    MOV dword ptr [EBX + 0x250],EAX
physicalRuntime_004a6688:
    MOV EDX,dword ptr [EBX]
physicalRuntime_004a668a:
    MOV ECX,EBX
physicalRuntime_004a668c:
    CALL dword ptr [EDX + 0x7c]
physicalRuntime_004a668f:
    FLD dword ptr [physicalRuntimeConstant008fb098]
physicalRuntime_004a6695:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_004a6699:
    FSTP dword ptr [EBX + 0x2bc]
physicalRuntime_004a669f:
    FLD dword ptr [physicalRuntimeConstant008fb09c]
physicalRuntime_004a66a5:
    FCOM ST(1)
physicalRuntime_004a66a7:
    FNSTSW AX
physicalRuntime_004a66a9:
    SAHF
physicalRuntime_004a66aa:
    JC physicalRuntime_004a66ae
physicalRuntime_004a66ac:
    FST ST(1)
physicalRuntime_004a66ae:
    FSTP ST(0)
physicalRuntime_004a66b0:
    FST dword ptr [EBX + 0x2c0]
physicalRuntime_004a66b6:
    FST dword ptr [EBX + 0x2c4]
physicalRuntime_004a66bc:
    FST dword ptr [EBX + 0x2c8]
physicalRuntime_004a66c2:
    FST dword ptr [EBX + 0x2cc]
physicalRuntime_004a66c8:
    FST dword ptr [EBX + 0x2d0]
physicalRuntime_004a66ce:
    FST dword ptr [EBX + 0x2d4]
physicalRuntime_004a66d4:
    FST dword ptr [EBX + 0x2d8]
physicalRuntime_004a66da:
    FSTP dword ptr [EBX + 0x2dc]
physicalRuntime_004a66e0:
    MOV EAX,dword ptr [EBX + 0x348]
physicalRuntime_004a66e6:
    TEST EAX,EAX
physicalRuntime_004a66e8:
    JLE physicalRuntime_004a69ae
physicalRuntime_004a66ee:
    MOV dword ptr [ESP + 0x34],EAX
physicalRuntime_004a66f2:
    FILD dword ptr [ESP + 0x34]
physicalRuntime_004a66f6:
    FDIVR dword ptr [EBX + 0x344]
physicalRuntime_004a66fc:
    FST dword ptr [EBX + 0x344]
physicalRuntime_004a6702:
    MOV EAX,dword ptr [EBX + 0x334]
physicalRuntime_004a6708:
    MOV EDX,dword ptr [EBX + 0x33c]
physicalRuntime_004a670e:
    FLD dword ptr [EBX + 0x340]
physicalRuntime_004a6714:
    FSUB dword ptr [EAX + EDX*0x4]
physicalRuntime_004a6717:
    FADD st(0), ST(1)
physicalRuntime_004a6719:
    FSTP dword ptr [EBX + 0x340]
physicalRuntime_004a671f:
    FSTP dword ptr [EAX + EDX*0x4]
physicalRuntime_004a6722:
    MOV EAX,dword ptr [EBX + 0x33c]
physicalRuntime_004a6728:
    INC EAX
physicalRuntime_004a6729:
    CMP EAX,dword ptr [EBX + 0x338]
physicalRuntime_004a672f:
    JL physicalRuntime_004a673d
physicalRuntime_004a6731:
    MOV dword ptr [EBX + 0x33c],0x0
physicalRuntime_004a673b:
    JMP physicalRuntime_004a6743
physicalRuntime_004a673d:
    MOV dword ptr [EBX + 0x33c],EAX
physicalRuntime_004a6743:
    CALL physicalRuntimeDependency004cd54c
physicalRuntime_004a6748:
    MOVZX EAX,AL
physicalRuntime_004a674b:
    TEST EAX,EAX
physicalRuntime_004a674d:
    JNZ physicalRuntime_004a676d
physicalRuntime_004a674f:
    PUSH EDI
physicalRuntime_004a6750:
    MOV ECX,EBX
physicalRuntime_004a6752:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_004a6756:
    FSTP dword ptr [ESP]
physicalRuntime_004a6759:
    CALL Native004a69c0
physicalRuntime_004a675e:
    PUSH EDI
physicalRuntime_004a675f:
    MOV ECX,EBX
physicalRuntime_004a6761:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_004a6765:
    FSTP dword ptr [ESP]
physicalRuntime_004a6768:
    CALL Native004a6db4
physicalRuntime_004a676d:
    MOV EAX,dword ptr [EBX]
physicalRuntime_004a676f:
    PUSH EDI
physicalRuntime_004a6770:
    MOV ECX,EBX
physicalRuntime_004a6772:
    FLD dword ptr [ESP + 0x48]
physicalRuntime_004a6776:
    FSTP dword ptr [ESP]
physicalRuntime_004a6779:
    CALL dword ptr [EAX + 0xc8]
physicalRuntime_004a677f:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a6785:
    TEST ECX,ECX
physicalRuntime_004a6787:
    JZ physicalRuntime_004a67a2
physicalRuntime_004a6789:
    MOV ESI,dword ptr [ECX + 0x80]
physicalRuntime_004a678f:
    CALL physicalRuntimeDependency004dad78
physicalRuntime_004a6794:
    CMP ESI,EAX
physicalRuntime_004a6796:
    JZ physicalRuntime_004a68f1
physicalRuntime_004a679c:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a67a2:
    TEST ECX,ECX
physicalRuntime_004a67a4:
    JNZ physicalRuntime_004a67b2
physicalRuntime_004a67a6:
    MOV dword ptr [EBX + 0x9bc],0xffffffff
physicalRuntime_004a67b0:
    JMP physicalRuntime_004a67fd
physicalRuntime_004a67b2:
    MOVZX EAX,byte ptr [EBX + 0x5ac]
physicalRuntime_004a67b9:
    TEST EAX,EAX
physicalRuntime_004a67bb:
    JNZ physicalRuntime_004a67fd
physicalRuntime_004a67bd:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a67bf:
    CALL dword ptr [EAX + 0x30]
physicalRuntime_004a67c2:
    MOV dword ptr [EBX + 0x9bc],EAX
physicalRuntime_004a67c8:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a67ce:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004a67d0:
    CALL dword ptr [EAX + 0x34]
physicalRuntime_004a67d3:
    FSTP dword ptr [EBX + 0x9c0]
physicalRuntime_004a67d9:
    MOV EAX,dword ptr [EBX + 0x180]
physicalRuntime_004a67df:
    MOV EDX,dword ptr [EBX + 0x184]
physicalRuntime_004a67e5:
    MOV dword ptr [EBX + 0x9c4],EAX
physicalRuntime_004a67eb:
    MOV ESI,dword ptr [EBX + 0x188]
physicalRuntime_004a67f1:
    MOV dword ptr [EBX + 0x9c8],EDX
physicalRuntime_004a67f7:
    MOV dword ptr [EBX + 0x9cc],ESI
physicalRuntime_004a67fd:
    XOR ESI,ESI
physicalRuntime_004a67ff:
    CMP dword ptr [EBX + 0x3c8],0x0
physicalRuntime_004a6806:
    JLE physicalRuntime_004a686c
physicalRuntime_004a6808:
    XOR EAX,EAX
physicalRuntime_004a680a:
    LEA EDX,[ESI + ESI*0x1]
physicalRuntime_004a680d:
    ADD EDX,EDX
physicalRuntime_004a680f:
    ADD EDX,EDX
physicalRuntime_004a6811:
    ADD EDX,EDX
physicalRuntime_004a6813:
    ADD EDX,EDX
physicalRuntime_004a6815:
    MOV dword ptr [ESP + 0x3c],EBP
physicalRuntime_004a6819:
    MOV EAX,dword ptr [EBX + 0x3cc]
physicalRuntime_004a681f:
    MOV EBP,dword ptr [EDX + EAX*0x1 + 0x1c]
physicalRuntime_004a6823:
    MOV EDI,dword ptr [EDX + EAX*0x1 + 0xc]
physicalRuntime_004a6827:
    MOV ECX,dword ptr [EDX + EAX*0x1 + 0x14]
physicalRuntime_004a682b:
    FLD dword ptr [EDX + EAX*0x1 + 0x18]
physicalRuntime_004a682f:
    FSUB dword ptr [EDI + ECX*0x4]
physicalRuntime_004a6832:
    FADD dword ptr [EDX + EAX*0x1 + 0x1c]
physicalRuntime_004a6836:
    FSTP dword ptr [EDX + EAX*0x1 + 0x18]
physicalRuntime_004a683a:
    MOV dword ptr [EDI + ECX*0x4],EBP
physicalRuntime_004a683d:
    MOV EBP,dword ptr [EDX + EAX*0x1 + 0x14]
physicalRuntime_004a6841:
    INC EBP
physicalRuntime_004a6842:
    CMP EBP,dword ptr [EDX + EAX*0x1 + 0x10]
physicalRuntime_004a6846:
    JL physicalRuntime_004a6852
physicalRuntime_004a6848:
    MOV dword ptr [EDX + EAX*0x1 + 0x14],0x0
physicalRuntime_004a6850:
    JMP physicalRuntime_004a6856
physicalRuntime_004a6852:
    MOV dword ptr [EDX + EAX*0x1 + 0x14],EBP
physicalRuntime_004a6856:
    XOR EBP,EBP
physicalRuntime_004a6858:
    INC ESI
physicalRuntime_004a6859:
    MOV dword ptr [EDX + EAX*0x1 + 0x1c],EBP
physicalRuntime_004a685d:
    ADD EDX,0x20
physicalRuntime_004a6860:
    CMP ESI,dword ptr [EBX + 0x3c8]
physicalRuntime_004a6866:
    JL physicalRuntime_004a6819
physicalRuntime_004a6868:
    MOV EBP,dword ptr [ESP + 0x3c]
physicalRuntime_004a686c:
    CALL physicalRuntimeDependency0050c980
physicalRuntime_004a6871:
    MOVZX EAX,AL
physicalRuntime_004a6874:
    TEST EAX,EAX
physicalRuntime_004a6876:
    JNZ physicalRuntime_004a68ea
physicalRuntime_004a6878:
    MOV EAX,dword ptr [EBX + 0x77c]
physicalRuntime_004a687e:
    TEST EAX,EAX
physicalRuntime_004a6880:
    JZ physicalRuntime_004a68ea
physicalRuntime_004a6882:
    XOR ECX,ECX
physicalRuntime_004a6884:
    XOR EDX,EDX
physicalRuntime_004a6886:
    MOV ESI,dword ptr [EBX + 0x4b8]
physicalRuntime_004a688c:
    TEST ESI,ESI
physicalRuntime_004a688e:
    JLE physicalRuntime_004a68b3
physicalRuntime_004a6890:
    FLD dword ptr [physicalRuntimeConstant008fb094]
physicalRuntime_004a6896:
    MOV EDI,EAX
physicalRuntime_004a6898:
    FLD dword ptr [EBX + EDX*0x4 + 0x2c0]
physicalRuntime_004a689f:
    INC EDX
physicalRuntime_004a68a0:
    FCOMP ST(1)
physicalRuntime_004a68a2:
    FNSTSW AX
physicalRuntime_004a68a4:
    SAHF
physicalRuntime_004a68a5:
    JA physicalRuntime_004a69a0
physicalRuntime_004a68ab:
    CMP EDX,ESI
physicalRuntime_004a68ad:
    JL physicalRuntime_004a6898
physicalRuntime_004a68af:
    FSTP ST(0)
physicalRuntime_004a68b1:
    MOV EAX,EDI
physicalRuntime_004a68b3:
    MOV EDX,dword ptr [EAX]
physicalRuntime_004a68b5:
    PUSH ECX
physicalRuntime_004a68b6:
    PUSH 0x0
physicalRuntime_004a68b8:
    MOV ECX,EAX
physicalRuntime_004a68ba:
    CALL dword ptr [EDX + 0x1c]
physicalRuntime_004a68bd:
    MOV ECX,dword ptr [EBX + 0x77c]
physicalRuntime_004a68c3:
    MOV EDX,dword ptr [ECX]
physicalRuntime_004a68c5:
    MOV ESI,0x1
physicalRuntime_004a68ca:
    FLD dword ptr [EBX + 0x528]
physicalRuntime_004a68d0:
    MOV EBX,0x0
physicalRuntime_004a68d5:
    FCOMP dword ptr [physicalRuntimeConstant008fb098]
physicalRuntime_004a68db:
    FNSTSW AX
physicalRuntime_004a68dd:
    SAHF
physicalRuntime_004a68de:
    JNC physicalRuntime_004a68e2
physicalRuntime_004a68e0:
    MOV EBX,ESI
physicalRuntime_004a68e2:
    MOVZX EBX,BL
physicalRuntime_004a68e5:
    PUSH EBX
physicalRuntime_004a68e6:
    PUSH ESI
physicalRuntime_004a68e7:
    CALL dword ptr [EDX + 0x1c]
physicalRuntime_004a68ea:
    ADD ESP,0x48
physicalRuntime_004a68ed:
    POP EBX
physicalRuntime_004a68ee:
    POP ESI
physicalRuntime_004a68ef:
    POP EDI
physicalRuntime_004a68f0:
    RET
physicalRuntime_004a68f1:
    MOV EDX,dword ptr [EBX]
physicalRuntime_004a68f3:
    LEA EAX,[ESP + 0x4]
physicalRuntime_004a68f7:
    MOV ECX,EBX
physicalRuntime_004a68f9:
    PUSH EAX
physicalRuntime_004a68fa:
    CALL dword ptr [EDX]
physicalRuntime_004a68fc:
    MOVZX EAX,byte ptr [EBX + 0x5ac]
physicalRuntime_004a6903:
    TEST EAX,EAX
physicalRuntime_004a6905:
    JNZ physicalRuntime_004a696d
physicalRuntime_004a6907:
    FLD dword ptr [ESP + 0x14]
physicalRuntime_004a690b:
    FSTP dword ptr [ESP + 0x40]
physicalRuntime_004a690f:
    FLD dword ptr [physicalRuntimeConstant008fb0a0]
physicalRuntime_004a6915:
    FSTP dword ptr [ESP]
physicalRuntime_004a6918:
    CALL physicalRuntimeDependency007abc50
physicalRuntime_004a691d:
    FCHS
physicalRuntime_004a691f:
    FLD dword ptr [ESP + 0x40]
physicalRuntime_004a6923:
    FCOMPP
physicalRuntime_004a6925:
    FNSTSW AX
physicalRuntime_004a6927:
    SAHF
physicalRuntime_004a6928:
    JNC physicalRuntime_004a696d
physicalRuntime_004a692a:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_004a692e:
    FADD dword ptr [EBX + 0x9d0]
physicalRuntime_004a6934:
    FST dword ptr [ESP + 0x44]
physicalRuntime_004a6938:
    FCOMP dword ptr [physicalRuntimeConstant008fb0a4]
physicalRuntime_004a693e:
    FNSTSW AX
physicalRuntime_004a6940:
    SAHF
physicalRuntime_004a6941:
    JA physicalRuntime_004a6958
physicalRuntime_004a6943:
    FLD dword ptr [ESP + 0x44]
physicalRuntime_004a6947:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a694d:
    FSTP dword ptr [EBX + 0x9d0]
physicalRuntime_004a6953:
    JMP physicalRuntime_004a67a2
physicalRuntime_004a6958:
    MOV dword ptr [EBX + 0x9d0],0x0
physicalRuntime_004a6962:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a6968:
    JMP physicalRuntime_004a67a2
physicalRuntime_004a696d:
    FLD dword ptr [EBX + 0x9d0]
physicalRuntime_004a6973:
    FCOM dword ptr [physicalRuntimeConstant008fb098]
physicalRuntime_004a6979:
    FNSTSW AX
physicalRuntime_004a697b:
    SAHF
physicalRuntime_004a697c:
    JBE physicalRuntime_004a6993
physicalRuntime_004a697e:
    FSUB dword ptr [ESP + 0x44]
physicalRuntime_004a6982:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a6988:
    FSTP dword ptr [EBX + 0x9d0]
physicalRuntime_004a698e:
    JMP physicalRuntime_004a67a2
physicalRuntime_004a6993:
    FSTP ST(0)
physicalRuntime_004a6995:
    MOV ECX,dword ptr [EBX + 0x78c]
physicalRuntime_004a699b:
    JMP physicalRuntime_004a67a2
physicalRuntime_004a69a0:
    FSTP ST(0)
physicalRuntime_004a69a2:
    MOV EAX,EDI
physicalRuntime_004a69a4:
    MOV ECX,0x1
physicalRuntime_004a69a9:
    JMP physicalRuntime_004a68b3
physicalRuntime_004a69ae:
    FLD dword ptr [EBX + 0x344]
physicalRuntime_004a69b4:
    JMP physicalRuntime_004a6702
physicalRuntime_004a69b9:
    FSTP ST(0)
physicalRuntime_004a69bb:
    JMP physicalRuntime_004a66e0
