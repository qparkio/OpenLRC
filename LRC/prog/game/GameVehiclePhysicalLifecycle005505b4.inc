//Native 005505b4: complete source from output/garage_physical_unwind_members.
physicalLife_005505b4:
    PUSH EBP
physicalLife_005505b5:
    XOR EBP,EBP
physicalLife_005505b7:
    MOV EDX,dword ptr [ECX + 0x4]
physicalLife_005505ba:
    TEST EDX,EDX
physicalLife_005505bc:
    JLE physicalLife_005505d2
physicalLife_005505be:
    CMP EDX,0x6
physicalLife_005505c1:
    JL physicalLife_005505cd
physicalLife_005505c3:
    LEA EAX,[EDX + -0x6]
physicalLife_005505c6:
    ADD EBP,0x5
physicalLife_005505c9:
    CMP EBP,EAX
physicalLife_005505cb:
    JLE physicalLife_005505c6
physicalLife_005505cd:
    INC EBP
physicalLife_005505ce:
    CMP EBP,EDX
physicalLife_005505d0:
    JL physicalLife_005505cd
physicalLife_005505d2:
    MOV EAX,dword ptr [ECX + 0x8]
physicalLife_005505d5:
    TEST EAX,EAX
physicalLife_005505d7:
    JZ physicalLife_005505e2
physicalLife_005505d9:
    MOV ECX,dword ptr [ECX + 0xc]
physicalLife_005505dc:
    MOV EDX,dword ptr [ECX]
physicalLife_005505de:
    PUSH EAX
physicalLife_005505df:
    CALL dword ptr [EDX + 0x24]
physicalLife_005505e2:
    POP EBP
physicalLife_005505e3:
    RET
