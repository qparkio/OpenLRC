//Native 004a8bc0: complete source from output/garage_physical_owner_lifecycle.
physicalLife_004a8bc0:
    LEA EAX,[ECX - 0x5b0]
physicalLife_004a8bc6:
    MOV EDX,dword ptr [ECX - 0x5b0]
physicalLife_004a8bcc:
    MOV ECX,EAX
physicalLife_004a8bce:
    PUSH dword ptr [ESP + 0x4]
physicalLife_004a8bd2:
    CALL dword ptr [EDX]
physicalLife_004a8bd4:
    RET 0x4
