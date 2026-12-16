//Native 004a8bd8: complete source from output/garage_physical_controller_tables.
physicalLife_004a8bd8:
    MOV EAX,dword ptr [ESP + 0x4]
physicalLife_004a8bdc:
    MOV EDX,dword ptr [ECX - 0x448]
physicalLife_004a8be2:
    MOV dword ptr [EAX],EDX
physicalLife_004a8be4:
    MOV EDX,dword ptr [ECX - 0x444]
physicalLife_004a8bea:
    MOV dword ptr [EAX + 0x4],EDX
physicalLife_004a8bed:
    MOV EDX,dword ptr [ECX - 0x440]
physicalLife_004a8bf3:
    MOV dword ptr [EAX + 0x8],EDX
physicalLife_004a8bf6:
    RET 0x4
