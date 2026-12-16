//Complete original006e0890; recovery\native\output\player_actor_driver_dependencies\function_006e0890.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006e0890:
    PUSH EBX
physicalRuntime_006e0891:
    SUB ESP,0xc
physicalRuntime_006e0894:
    MOV EAX,ECX
physicalRuntime_006e0896:
    MOV EDX,dword ptr [ESP + 0x14]
physicalRuntime_006e089a:
    TEST EDX,EDX
physicalRuntime_006e089c:
    JZ physicalRuntime_006e08f7
physicalRuntime_006e089e:
    MOV ECX,dword ptr [EAX + 0x2c]
physicalRuntime_006e08a1:
    TEST ECX,ECX
physicalRuntime_006e08a3:
    JLE physicalRuntime_006e08f7
physicalRuntime_006e08a5:
    MOV EBX,0x0
physicalRuntime_006e08aa:
    JLE physicalRuntime_006e08f7
physicalRuntime_006e08ac:
    MOV dword ptr [ESP + 0x8],ESI
physicalRuntime_006e08b0:
    MOV ESI,EAX
physicalRuntime_006e08b2:
    MOV dword ptr [ESP + 0x4],EDI
physicalRuntime_006e08b6:
    MOV EDI,EDX
physicalRuntime_006e08b8:
    MOV dword ptr [ESP],EBP
physicalRuntime_006e08bb:
    MOV EAX,dword ptr [ESI + 0x30]
physicalRuntime_006e08be:
    LEA EBP,[EBX + EBX*0x1]
physicalRuntime_006e08c1:
    MOV EAX,dword ptr [EAX + EBX*0x4]
physicalRuntime_006e08c4:
    TEST EAX,EAX
physicalRuntime_006e08c6:
    JZ physicalRuntime_006e08e7
physicalRuntime_006e08c8:
    CMP dword ptr [EAX + 0x4],0x0
physicalRuntime_006e08cc:
    JNZ physicalRuntime_006e08d2
physicalRuntime_006e08ce:
    XOR EAX,EAX
physicalRuntime_006e08d0:
    JMP physicalRuntime_006e08e0
physicalRuntime_006e08d2:
    MOV EAX,dword ptr [EAX + 0x8]
physicalRuntime_006e08d5:
    MOV ECX,dword ptr [EAX]
physicalRuntime_006e08d7:
    TEST ECX,ECX
physicalRuntime_006e08d9:
    JZ physicalRuntime_006e08ce
physicalRuntime_006e08db:
    MOV EAX,dword ptr [ECX]
physicalRuntime_006e08dd:
    CALL dword ptr [EAX + 0x8]
physicalRuntime_006e08e0:
    CMP EAX,EDI
physicalRuntime_006e08e2:
    JZ physicalRuntime_006e0900
physicalRuntime_006e08e4:
    MOV ECX,dword ptr [ESI + 0x2c]
physicalRuntime_006e08e7:
    INC EBX
physicalRuntime_006e08e8:
    CMP EBX,ECX
physicalRuntime_006e08ea:
    JL physicalRuntime_006e08bb
physicalRuntime_006e08ec:
    MOV ESI,dword ptr [ESP + 0x8]
physicalRuntime_006e08f0:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_006e08f4:
    MOV EBP,dword ptr [ESP]
physicalRuntime_006e08f7:
    XOR EAX,EAX
physicalRuntime_006e08f9:
    ADD ESP,0xc
physicalRuntime_006e08fc:
    POP EBX
physicalRuntime_006e08fd:
    RET 0x4
physicalRuntime_006e0900:
    MOV EDX,EBP
physicalRuntime_006e0902:
    MOV EAX,ESI
physicalRuntime_006e0904:
    MOV ESI,dword ptr [ESP + 0x8]
physicalRuntime_006e0908:
    MOV EDI,dword ptr [ESP + 0x4]
physicalRuntime_006e090c:
    MOV EBP,dword ptr [ESP]
physicalRuntime_006e090f:
    MOV ECX,dword ptr [EAX + 0x30]
physicalRuntime_006e0912:
    MOV EAX,dword ptr [ECX + EDX*0x2]
physicalRuntime_006e0915:
    ADD ESP,0xc
physicalRuntime_006e0918:
    POP EBX
physicalRuntime_006e0919:
    RET 0x4
