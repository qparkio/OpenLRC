//Complete original006925d4; recovery\native\output\garage_physical_runtime_remaining_owners\function_006925d4.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006925d4:
    PUSH EBX
physicalRuntime_006925d5:
    SUB ESP,0xc
physicalRuntime_006925d8:
    MOV EBX,ECX
physicalRuntime_006925da:
    MOV ECX,dword ptr [EBX + 0x10]
physicalRuntime_006925dd:
    TEST ECX,ECX
physicalRuntime_006925df:
    JZ physicalRuntime_006925ed
physicalRuntime_006925e1:
    CALL Native006918a0
physicalRuntime_006925e6:
    MOVZX EAX,AL
physicalRuntime_006925e9:
    TEST EAX,EAX
physicalRuntime_006925eb:
    JNZ physicalRuntime_00692650
physicalRuntime_006925ed:
    XOR EDX,EDX
physicalRuntime_006925ef:
    MOV EAX,dword ptr [EBX + 0x4]
physicalRuntime_006925f2:
    TEST EAX,EAX
physicalRuntime_006925f4:
    JLE physicalRuntime_0069264b
physicalRuntime_006925f6:
    MOV dword ptr [ESP + 0x8],ESI
physicalRuntime_006925fa:
    MOV ESI,EBX
physicalRuntime_006925fc:
    MOV EBX,EDX
physicalRuntime_006925fe:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_00692602:
    MOV ECX,dword ptr [ESI + 0x8]
physicalRuntime_00692605:
    MOV ECX,dword ptr [ECX + EBX*0x4]
physicalRuntime_00692608:
    TEST ECX,ECX
physicalRuntime_0069260a:
    JZ physicalRuntime_0069263e
physicalRuntime_0069260c:
    MOV ECX,dword ptr [ECX + 0x4]
physicalRuntime_0069260f:
    TEST ECX,ECX
physicalRuntime_00692611:
    JZ physicalRuntime_00692680
physicalRuntime_00692613:
    LEA EAX,[ESP]
physicalRuntime_00692616:
    PUSH EAX
physicalRuntime_00692617:
    PUSH ECX
physicalRuntime_00692618:
    CALL physicalRuntimeDependency0059c860
physicalRuntime_0069261d:
    MOV EDI,EAX
physicalRuntime_0069261f:
    TEST EDI,EDI
physicalRuntime_00692621:
    JNZ physicalRuntime_0069265a
physicalRuntime_00692623:
    MOVZX EAX,byte ptr [ESP]
physicalRuntime_00692627:
    TEST EAX,EAX
physicalRuntime_00692629:
    JNZ physicalRuntime_00692630
physicalRuntime_0069262b:
    MOV EAX,dword ptr [ESI + 0x4]
physicalRuntime_0069262e:
    JMP physicalRuntime_0069263e
physicalRuntime_00692630:
    MOV EAX,dword ptr [ESI + 0x8]
physicalRuntime_00692633:
    MOV ECX,dword ptr [EAX + EBX*0x4]
physicalRuntime_00692636:
    CALL Native00692698
physicalRuntime_0069263b:
    MOV EAX,dword ptr [ESI + 0x4]
physicalRuntime_0069263e:
    INC EBX
physicalRuntime_0069263f:
    CMP EBX,EAX
physicalRuntime_00692641:
    JL physicalRuntime_00692602
physicalRuntime_00692643:
    MOV ESI,dword ptr [ESP + 0x8]
physicalRuntime_00692647:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_0069264b:
    ADD ESP,0xc
physicalRuntime_0069264e:
    POP EBX
physicalRuntime_0069264f:
    RET
physicalRuntime_00692650:
    MOV ECX,dword ptr [EBX + 0x10]
physicalRuntime_00692653:
    CALL Native00692698
physicalRuntime_00692658:
    JMP physicalRuntime_006925ed
physicalRuntime_0069265a:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_0069265f:
    MOV EDX,0x26
physicalRuntime_00692664:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_00692669:
    MOV ECX,EDI
physicalRuntime_0069266b:
    CALL physicalRuntimeDependency00692730
physicalRuntime_00692670:
    PUSH EAX
physicalRuntime_00692671:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_00692676:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_0069267b:
    ADD ESP,0x8
physicalRuntime_0069267e:
    JMP physicalRuntime_00692623
physicalRuntime_00692680:
    XOR EAX,EAX
physicalRuntime_00692682:
    JMP physicalRuntime_00692627
