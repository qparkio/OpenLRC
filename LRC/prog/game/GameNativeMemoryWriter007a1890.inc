//Complete original007a1890; source-only native general memory writer.
generalSave_007a1890:
    PUSH EBP
generalSave_007a1891:
    MOV EBP,ESP
generalSave_007a1893:
    PUSH -0x1
generalSave_007a1895:
    PUSH offset lrcGeneralSaveHandler007a1890
generalSave_007a189a:
    MOV EAX,FS:[0x0]
generalSave_007a18a0:
    PUSH EAX
generalSave_007a18a1:
    MOV dword ptr FS:[0x0],ESP
generalSave_007a18a8:
    SUB ESP,0x14
generalSave_007a18ab:
    MOV dword ptr [EBP - 0x10],ESP
generalSave_007a18ae:
    MOV dword ptr [EBP - 0x1c],EDI
generalSave_007a18b1:
    MOV dword ptr [EBP - 0x18],ESI
generalSave_007a18b4:
    MOV dword ptr [EBP - 0x14],EBX
generalSave_007a18b7:
    MOV dword ptr [EBP - 0x20],ECX
generalSave_007a18ba:
    MOV dword ptr [ECX],offset generalSaveBaseMethods
generalSave_007a18c0:
    MOV dword ptr [EBP - 0x4],0x0
generalSave_007a18c7:
    MOV dword ptr [EBP - 0x4],0xffffffff
generalSave_007a18ce:
    MOV EAX,dword ptr [EBP - 0x20]
generalSave_007a18d1:
    MOV EDX,dword ptr [EAX + 0xc]
generalSave_007a18d4:
    TEST EDX,EDX
generalSave_007a18d6:
    JZ generalSave_007a18e1
generalSave_007a18d8:
    MOV ECX,dword ptr [EAX + 0x10]
generalSave_007a18db:
    MOV EAX,dword ptr [ECX]
generalSave_007a18dd:
    PUSH EDX
generalSave_007a18de:
    CALL dword ptr [EAX + 0x24]
generalSave_007a18e1:
    MOV ECX,dword ptr [EBP - 0xc]
generalSave_007a18e4:
    MOV dword ptr FS:[0x0],ECX
generalSave_007a18eb:
    MOV ESP,EBP
generalSave_007a18ed:
    POP EBP
generalSave_007a18ee:
    RET
