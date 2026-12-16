//Native 004a93d8: complete source from output/garage_physical_controller_tables.
physicalLife_004a93d8:
    PUSH EBX
physicalLife_004a93d9:
    SUB ESP,0xc
physicalLife_004a93dc:
    MOV EBX,ECX
physicalLife_004a93de:
    LEA ECX,[EBX - 0x5b4]
physicalLife_004a93e4:
    LEA EAX,[ESP]
physicalLife_004a93e7:
    PUSH EAX
physicalLife_004a93e8:
    CALL physicalLifetimePosition
physicalLife_004a93ed:
    FLD dword ptr [EBX - 0x404]
physicalLife_004a93f3:
    MOV EDX,dword ptr [EBX - 0x404]
physicalLife_004a93f9:
    MOV ECX,dword ptr [ESP]
physicalLife_004a93fc:
    MOV EAX,dword ptr [ESP + 0x14]
physicalLife_004a9400:
    FMUL st(0), ST(0)
physicalLife_004a9402:
    MOV dword ptr [EAX],ECX
physicalLife_004a9404:
    MOV EBX,dword ptr [ESP + 0x4]
physicalLife_004a9408:
    MOV dword ptr [EAX + 0x4],EBX
physicalLife_004a940b:
    MOV ECX,dword ptr [ESP + 0x8]
physicalLife_004a940f:
    MOV dword ptr [EAX + 0x8],ECX
physicalLife_004a9412:
    MOV dword ptr [EAX + 0xc],EDX
physicalLife_004a9415:
    FSTP dword ptr [EAX + 0x10]
physicalLife_004a9418:
    ADD ESP,0xc
physicalLife_004a941b:
    POP EBX
physicalLife_004a941c:
    RET 0x4
