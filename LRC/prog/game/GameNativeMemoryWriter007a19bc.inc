//Complete original007a19bc; source-only native general memory writer.
generalSave_007a19bc:
    PUSH EBP
generalSave_007a19bd:
    MOV EBP,ESP
generalSave_007a19bf:
    PUSH -0x1
generalSave_007a19c1:
    PUSH offset lrcGeneralSaveHandler007a19bc
generalSave_007a19c6:
    MOV EAX,FS:[0x0]
generalSave_007a19cc:
    PUSH EAX
generalSave_007a19cd:
    MOV dword ptr FS:[0x0],ESP
generalSave_007a19d4:
    SUB ESP,0x14
generalSave_007a19d7:
    MOV dword ptr [EBP - 0x10],ESP
generalSave_007a19da:
    MOV dword ptr [EBP - 0x1c],EDI
generalSave_007a19dd:
    MOV dword ptr [EBP - 0x18],ESI
generalSave_007a19e0:
    MOV dword ptr [EBP - 0x14],EBX
generalSave_007a19e3:
    MOV dword ptr [EBP - 0x20],ECX
generalSave_007a19e6:
    MOV dword ptr [ECX],offset generalSaveMethods
generalSave_007a19ec:
    MOV dword ptr [EBP - 0x4],0x0
generalSave_007a19f3:
    MOV EDX,dword ptr [EBP - 0x20]
generalSave_007a19f6:
    MOV ECX,dword ptr [EDX + 0x14]
generalSave_007a19f9:
    TEST ECX,ECX
generalSave_007a19fb:
    JZ generalSave_007a1a0c
generalSave_007a19fd:
    CALL generalSaveReleaseMemory
generalSave_007a1a02:
    MOV EDX,dword ptr [EBP - 0x20]
generalSave_007a1a05:
    MOV dword ptr [EDX + 0x14],0x0
generalSave_007a1a0c:
    XOR EAX,EAX
generalSave_007a1a0e:
    MOV dword ptr [EDX + 0x18],EAX
generalSave_007a1a11:
    MOV dword ptr [EDX + 0x24],EAX
generalSave_007a1a14:
    MOV dword ptr [EBP - 0x4],0xffffffff
generalSave_007a1a1b:
    MOV ECX,EDX
generalSave_007a1a1d:
    CALL generalSaveNative007a1890
generalSave_007a1a22:
    MOV ECX,dword ptr [EBP - 0xc]
generalSave_007a1a25:
    MOV dword ptr FS:[0x0],ECX
generalSave_007a1a2c:
    MOV ESP,EBP
generalSave_007a1a2e:
    POP EBP
generalSave_007a1a2f:
    RET
