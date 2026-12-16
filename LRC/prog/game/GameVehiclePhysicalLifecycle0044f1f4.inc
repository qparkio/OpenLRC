//Native 0044f1f4: complete source from output/replay_writer_lifetime.
physicalLife_0044f1f4:
    PUSH EBP
physicalLife_0044f1f5:
    MOV EBP,ECX
physicalLife_0044f1f7:
    MOV ECX,dword ptr [EBP]
physicalLife_0044f1fa:
    TEST ECX,ECX
physicalLife_0044f1fc:
    JZ physicalLife_0044f203
physicalLife_0044f1fe:
    CALL physicalLifetimeReleaseMemory
physicalLife_0044f203:
    MOV dword ptr [EBP],0x0
physicalLife_0044f20a:
    POP EBP
physicalLife_0044f20b:
    RET
