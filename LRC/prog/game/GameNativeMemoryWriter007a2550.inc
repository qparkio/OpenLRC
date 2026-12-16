//Complete original007a2550; source-only native general memory writer.
generalSave_007a2550:
    PUSH EBP
generalSave_007a2551:
    MOV EBP,ESP
generalSave_007a2553:
    PUSH -0x1
generalSave_007a2555:
    PUSH offset lrcGeneralSaveHandler007a2550
generalSave_007a255a:
    MOV EAX,FS:[0x0]
generalSave_007a2560:
    PUSH EAX
generalSave_007a2561:
    MOV dword ptr FS:[0x0],ESP
generalSave_007a2568:
    SUB ESP,0x20
generalSave_007a256b:
    MOV dword ptr [EBP - 0x10],ESP
generalSave_007a256e:
    MOV dword ptr [EBP - 0x28],EDI
generalSave_007a2571:
    MOV dword ptr [EBP - 0x24],ESI
generalSave_007a2574:
    MOV dword ptr [EBP - 0x20],EBX
generalSave_007a2577:
    MOV EAX,dword ptr [EBP + 0x8]
generalSave_007a257a:
    MOV dword ptr [EBP - 0x2c],ECX
generalSave_007a257d:
    MOV EDX,dword ptr [EBP + 0xc]
generalSave_007a2580:
    MOV dword ptr [EBP - 0x14],EAX
generalSave_007a2583:
    MOV EAX,dword ptr [EBP + 0x10]
generalSave_007a2586:
    MOV dword ptr [EBP - 0x18],EDX
generalSave_007a2589:
    MOV dword ptr [EBP - 0x1c],EAX
generalSave_007a258c:
    CALL generalSaveNative007a2164
generalSave_007a2591:
    MOV dword ptr [EBP - 0x4],0x0
generalSave_007a2598:
    MOV ECX,dword ptr [EBP - 0x2c]
generalSave_007a259b:
    XOR EDX,EDX
generalSave_007a259d:
    MOV EAX,dword ptr [EBP - 0x1c]
generalSave_007a25a0:
    MOV dword ptr [ECX],offset generalSaveMethods
generalSave_007a25a6:
    MOV EBX,dword ptr [EBP - 0x14]
generalSave_007a25a9:
    MOV ESI,dword ptr [EBP - 0x18]
generalSave_007a25ac:
    MOV dword ptr [ECX + 0x14],EDX
generalSave_007a25af:
    MOV dword ptr [ECX + 0x18],EDX
generalSave_007a25b2:
    MOV dword ptr [ECX + 0x1c],EDX
generalSave_007a25b5:
    MOV dword ptr [ECX + 0x20],EAX
generalSave_007a25b8:
    MOV dword ptr [ECX + 0x24],EDX
generalSave_007a25bb:
    MOV dword ptr [ECX + 0x28],EBX
generalSave_007a25be:
    PUSH ESI
generalSave_007a25bf:
    CALL generalSaveNative007a25e0
generalSave_007a25c4:
    MOV EAX,dword ptr [EBP - 0x2c]
generalSave_007a25c7:
    MOV ESI,dword ptr [EBP - 0x24]
generalSave_007a25ca:
    MOV EBX,dword ptr [EBP - 0x20]
generalSave_007a25cd:
    MOV ECX,dword ptr [EBP - 0xc]
generalSave_007a25d0:
    MOV dword ptr FS:[0x0],ECX
generalSave_007a25d7:
    MOV ESP,EBP
generalSave_007a25d9:
    POP EBP
generalSave_007a25da:
    RET 0xc
