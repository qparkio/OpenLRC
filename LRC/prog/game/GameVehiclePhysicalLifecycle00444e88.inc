//Native 00444e88: complete source from output/garage_physical_lifetime_dependencies.
physicalLife_00444e88:
    MOV EAX,dword ptr [ECX]
physicalLife_00444e8a:
    CMP EAX,-0x1
physicalLife_00444e8d:
    JZ physicalLife_00444e9b
physicalLife_00444e8f:
    PUSH EAX
physicalLife_00444e90:
    MOV ECX,dword ptr [physicalLifetimeNames]
    MOV ECX,dword ptr [ECX]
physicalLife_00444e96:
    CALL physicalLifetimeReleaseName
physicalLife_00444e9b:
    RET
