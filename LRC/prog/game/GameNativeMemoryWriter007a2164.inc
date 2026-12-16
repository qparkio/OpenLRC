//Complete original007a2164; source-only native general memory writer.
generalSave_007a2164:
    PUSH EBX
generalSave_007a2165:
    MOV EBX,ECX
generalSave_007a2167:
    MOV dword ptr [EBX],offset generalSaveBaseMethods
generalSave_007a216d:
    CALL generalSaveDefaultAllocator
generalSave_007a2172:
    XOR EDX,EDX
generalSave_007a2174:
    MOV dword ptr [EBX + 0xc],EDX
generalSave_007a2177:
    MOV dword ptr [EBX + 0x8],EDX
generalSave_007a217a:
    MOV dword ptr [EBX + 0x4],EDX
generalSave_007a217d:
    MOV dword ptr [EBX + 0x10],EAX
generalSave_007a2180:
    MOV EAX,EBX
generalSave_007a2182:
    POP EBX
generalSave_007a2183:
    RET
