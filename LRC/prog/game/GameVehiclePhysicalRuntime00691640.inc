//Complete original00691640; recovery\native\output\garage_physical_runtime_remaining_owners\function_00691640.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00691640:
    PUSH EDI
physicalRuntime_00691641:
    PUSH ESI
physicalRuntime_00691642:
    PUSH EBX
physicalRuntime_00691643:
    SUB ESP,0xc
physicalRuntime_00691646:
    MOV EDI,ECX
physicalRuntime_00691648:
    MOV EDX,dword ptr [ESP + 0x1c]
physicalRuntime_0069164c:
    MOVZX EBX,byte ptr [ESP + 0x2c]
physicalRuntime_00691651:
    XOR ESI,ESI
physicalRuntime_00691653:
    TEST EDX,EDX
physicalRuntime_00691655:
    JL physicalRuntime_00691667
physicalRuntime_00691657:
    CMP EDX,dword ptr [EDI + 0x4]
physicalRuntime_0069165a:
    JGE physicalRuntime_00691663
physicalRuntime_0069165c:
    MOV ECX,0x1
physicalRuntime_00691661:
    JMP physicalRuntime_00691669
physicalRuntime_00691663:
    XOR ECX,ECX
physicalRuntime_00691665:
    JMP physicalRuntime_00691669
physicalRuntime_00691667:
    XOR ECX,ECX
physicalRuntime_00691669:
    TEST EBX,EBX
physicalRuntime_0069166b:
    JZ physicalRuntime_0069168c
physicalRuntime_0069166d:
    FLD dword ptr [ESP + 0x20]
physicalRuntime_00691671:
    FCOMP dword ptr [physicalRuntimeConstant009042dc]
physicalRuntime_00691677:
    FNSTSW AX
physicalRuntime_00691679:
    SAHF
physicalRuntime_0069167a:
    JNC physicalRuntime_00691688
physicalRuntime_0069167c:
    MOV ECX,EDI
physicalRuntime_0069167e:
    CALL Native006925d4
physicalRuntime_00691683:
    JMP physicalRuntime_006917b0
physicalRuntime_00691688:
    TEST ECX,ECX
physicalRuntime_0069168a:
    JZ physicalRuntime_0069167c
physicalRuntime_0069168c:
    TEST ECX,ECX
physicalRuntime_0069168e:
    JZ physicalRuntime_0069169d
physicalRuntime_00691690:
    MOV EAX,dword ptr [EDI + 0x8]
physicalRuntime_00691693:
    MOV ESI,dword ptr [EAX + EDX*0x4]
physicalRuntime_00691696:
    TEST ESI,ESI
physicalRuntime_00691698:
    JNZ physicalRuntime_0069169d
physicalRuntime_0069169a:
    MOV ESI,dword ptr [EDI + 0x10]
physicalRuntime_0069169d:
    TEST EBX,EBX
physicalRuntime_0069169f:
    JZ physicalRuntime_006916ff
physicalRuntime_006916a1:
    XOR EBX,EBX
physicalRuntime_006916a3:
    MOV EAX,dword ptr [EDI + 0x4]
physicalRuntime_006916a6:
    TEST EAX,EAX
physicalRuntime_006916a8:
    JLE physicalRuntime_006916ff
physicalRuntime_006916aa:
    MOV dword ptr [ESP + 0x8],ESI
physicalRuntime_006916ae:
    MOV dword ptr [ESP + 0x4],EBP
physicalRuntime_006916b2:
    MOV EDX,dword ptr [EDI + 0x8]
physicalRuntime_006916b5:
    MOV EBP,dword ptr [EDX + EBX*0x4]
physicalRuntime_006916b8:
    TEST EBP,EBP
physicalRuntime_006916ba:
    JZ physicalRuntime_006916f2
physicalRuntime_006916bc:
    MOV EDX,dword ptr [ESP + 0x8]
physicalRuntime_006916c0:
    CMP EBP,EDX
physicalRuntime_006916c2:
    JZ physicalRuntime_006916f2
physicalRuntime_006916c4:
    MOV EDX,dword ptr [EBP + 0x4]
physicalRuntime_006916c7:
    TEST EDX,EDX
physicalRuntime_006916c9:
    JZ physicalRuntime_006917ca
physicalRuntime_006916cf:
    LEA EAX,[ESP]
physicalRuntime_006916d2:
    PUSH EAX
physicalRuntime_006916d3:
    PUSH EDX
physicalRuntime_006916d4:
    CALL physicalRuntimeDependency0059c860
physicalRuntime_006916d9:
    MOV ESI,EAX
physicalRuntime_006916db:
    TEST ESI,ESI
physicalRuntime_006916dd:
    JNZ physicalRuntime_006917d1
physicalRuntime_006916e3:
    MOVZX EAX,byte ptr [ESP]
physicalRuntime_006916e7:
    TEST EAX,EAX
physicalRuntime_006916e9:
    JNZ physicalRuntime_006917bb
physicalRuntime_006916ef:
    MOV EAX,dword ptr [EDI + 0x4]
physicalRuntime_006916f2:
    INC EBX
physicalRuntime_006916f3:
    CMP EBX,EAX
physicalRuntime_006916f5:
    JL physicalRuntime_006916b2
physicalRuntime_006916f7:
    MOV ESI,dword ptr [ESP + 0x8]
physicalRuntime_006916fb:
    MOV EBP,dword ptr [ESP + 0x4]
physicalRuntime_006916ff:
    TEST ESI,ESI
physicalRuntime_00691701:
    JZ physicalRuntime_006917b0
physicalRuntime_00691707:
    MOV ECX,ESI
physicalRuntime_00691709:
    CALL Native006918a0
physicalRuntime_0069170e:
    MOVZX EAX,AL
physicalRuntime_00691711:
    TEST EAX,EAX
physicalRuntime_00691713:
    JNZ physicalRuntime_00691781
physicalRuntime_00691715:
    MOV ECX,ESI
physicalRuntime_00691717:
    CALL Native006918a0
physicalRuntime_0069171c:
    MOVZX EAX,AL
physicalRuntime_0069171f:
    TEST EAX,EAX
physicalRuntime_00691721:
    JNZ physicalRuntime_00691781
physicalRuntime_00691723:
    LEA EAX,[ESI + 0x4]
physicalRuntime_00691726:
    PUSH EAX
physicalRuntime_00691727:
    PUSH 0x1
physicalRuntime_00691729:
    PUSH dword ptr [ESI + 0x14]
physicalRuntime_0069172c:
    PUSH -0x1
physicalRuntime_0069172e:
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal00930b5c]
    MOV EAX,dword ptr [EAX]
    XCHG EAX,dword ptr [ESP]
physicalRuntime_00691734:
    CALL physicalRuntimeDependency0059c86c
physicalRuntime_00691739:
    MOV EBX,EAX
physicalRuntime_0069173b:
    TEST EBX,EBX
physicalRuntime_0069173d:
    JNZ physicalRuntime_00691875
physicalRuntime_00691743:
    PUSH ESI
physicalRuntime_00691744:
    PUSH dword ptr [ESI + 0x4]
physicalRuntime_00691747:
    CALL physicalRuntimeDependency008006f0
physicalRuntime_0069174c:
    MOV EBX,EAX
physicalRuntime_0069174e:
    TEST EBX,EBX
physicalRuntime_00691750:
    JNZ physicalRuntime_0069184c
physicalRuntime_00691756:
    XOR EAX,EAX
physicalRuntime_00691758:
    PUSH EAX
physicalRuntime_00691759:
    PUSH offset Native006926dc
physicalRuntime_0069175e:
    PUSH EAX
physicalRuntime_0069175f:
    PUSH dword ptr [ESI + 0x4]
physicalRuntime_00691762:
    CALL physicalRuntimeDependency0059c8c6
physicalRuntime_00691767:
    MOV EBX,EAX
physicalRuntime_00691769:
    TEST EBX,EBX
physicalRuntime_0069176b:
    JNZ physicalRuntime_00691823
physicalRuntime_00691771:
    PUSH 0x0
physicalRuntime_00691773:
    PUSH dword ptr [ESI + 0x4]
physicalRuntime_00691776:
    CALL physicalRuntimeDependency0059c890
physicalRuntime_0069177b:
    MOV EBX,EAX
physicalRuntime_0069177d:
    TEST EBX,EBX
physicalRuntime_0069177f:
    JNZ physicalRuntime_006917fa
physicalRuntime_00691781:
    MOV ECX,ESI
physicalRuntime_00691783:
    CALL Native006918a0
physicalRuntime_00691788:
    MOVZX EAX,AL
physicalRuntime_0069178b:
    TEST EAX,EAX
physicalRuntime_0069178d:
    JZ physicalRuntime_006917b0
physicalRuntime_0069178f:
    PUSH dword ptr [ESP + 0x24]
physicalRuntime_00691793:
    MOV ECX,ESI
physicalRuntime_00691795:
    CALL Native00690f90
physicalRuntime_0069179a:
    PUSH dword ptr [ESP + 0x28]
physicalRuntime_0069179e:
    MOV ECX,ESI
physicalRuntime_006917a0:
    CALL Native00690fd4
physicalRuntime_006917a5:
    PUSH dword ptr [ESP + 0x20]
physicalRuntime_006917a9:
    MOV ECX,ESI
physicalRuntime_006917ab:
    CALL Native00691018
physicalRuntime_006917b0:
    MOV EAX,ESI
physicalRuntime_006917b2:
    ADD ESP,0xc
physicalRuntime_006917b5:
    POP EBX
physicalRuntime_006917b6:
    POP ESI
physicalRuntime_006917b7:
    POP EDI
physicalRuntime_006917b8:
    RET 0x14
physicalRuntime_006917bb:
    MOV ECX,EBP
physicalRuntime_006917bd:
    CALL Native00692698
physicalRuntime_006917c2:
    MOV EAX,dword ptr [EDI + 0x4]
physicalRuntime_006917c5:
    JMP physicalRuntime_006916f2
physicalRuntime_006917ca:
    XOR EAX,EAX
physicalRuntime_006917cc:
    JMP physicalRuntime_006916e7
physicalRuntime_006917d1:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_006917d6:
    MOV EDX,0x26
physicalRuntime_006917db:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_006917e0:
    MOV ECX,ESI
physicalRuntime_006917e2:
    CALL physicalRuntimeDependency00692730
physicalRuntime_006917e7:
    PUSH EAX
physicalRuntime_006917e8:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_006917ed:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_006917f2:
    ADD ESP,0x8
physicalRuntime_006917f5:
    JMP physicalRuntime_006916e3
physicalRuntime_006917fa:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_006917ff:
    MOV EDX,0x26
physicalRuntime_00691804:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00691809:
    MOV ECX,EBX
physicalRuntime_0069180b:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00691810:
    PUSH EAX
physicalRuntime_00691811:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00691816:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0069181b:
    ADD ESP,0x8
physicalRuntime_0069181e:
    JMP physicalRuntime_00691781
physicalRuntime_00691823:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_00691828:
    MOV EDX,0x26
physicalRuntime_0069182d:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00691832:
    MOV ECX,EBX
physicalRuntime_00691834:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00691839:
    PUSH EAX
physicalRuntime_0069183a:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_0069183f:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00691844:
    ADD ESP,0x8
physicalRuntime_00691847:
    JMP physicalRuntime_00691771
physicalRuntime_0069184c:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_00691851:
    MOV EDX,0x26
physicalRuntime_00691856:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_0069185b:
    MOV ECX,EBX
physicalRuntime_0069185d:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00691862:
    PUSH EAX
physicalRuntime_00691863:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00691868:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0069186d:
    ADD ESP,0x8
physicalRuntime_00691870:
    JMP physicalRuntime_00691756
physicalRuntime_00691875:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_0069187a:
    MOV EDX,0x26
physicalRuntime_0069187f:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00691884:
    MOV ECX,EBX
physicalRuntime_00691886:
    CALL physicalRuntimeDependency00692730
physicalRuntime_0069188b:
    PUSH EAX
physicalRuntime_0069188c:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00691891:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_00691896:
    ADD ESP,0x8
physicalRuntime_00691899:
    JMP physicalRuntime_00691743
