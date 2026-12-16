//Native 0054b9dc: complete source from output/garage_physical_lifecycle_tables.
physicalLife_0054b9dc:
    PUSH EBP
physicalLife_0054b9dd:
    MOV EBP,ESP
physicalLife_0054b9df:
    PUSH -0x1
physicalLife_0054b9e1:
    PUSH offset lrcPhysicalLifetimeHandler0054b9dc
physicalLife_0054b9e6:
    MOV EAX,FS:[0x0]
physicalLife_0054b9ec:
    PUSH EAX
physicalLife_0054b9ed:
    MOV dword ptr FS:[0x0],ESP
physicalLife_0054b9f4:
    SUB ESP,0x14
physicalLife_0054b9f7:
    MOV dword ptr [EBP + -0x10],ESP
physicalLife_0054b9fa:
    MOV dword ptr [EBP + -0x1c],EDI
physicalLife_0054b9fd:
    MOV dword ptr [EBP + -0x18],ESI
physicalLife_0054ba00:
    MOV dword ptr [EBP + -0x14],EBX
physicalLife_0054ba03:
    MOV dword ptr [EBP + -0x20],ECX
physicalLife_0054ba06:
    PUSH EDX
    MOV EDX,dword ptr [physicalLifetimeTable009dc400]
    MOV dword ptr [ECX],EDX
    POP EDX
physicalLife_0054ba0c:
    PUSH EDX
    MOV EDX,dword ptr [physicalLifetimeTable009dc4e0]
    MOV dword ptr [ECX + 0x5b0],EDX
    POP EDX
physicalLife_0054ba16:
    PUSH EDX
    MOV EDX,dword ptr [physicalLifetimeTable009dc5c0]
    MOV dword ptr [ECX + 0x5b4],EDX
    POP EDX
physicalLife_0054ba20:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_0054ba27:
    MOV dword ptr [EBP + -0x4],0x1
physicalLife_0054ba2e:
    MOV EAX,dword ptr [EBP + -0x20]
physicalLife_0054ba31:
    MOV ECX,dword ptr [EAX + 0xa20]
physicalLife_0054ba37:
    CALL physicalLifetimeResource
physicalLife_0054ba3c:
    MOV dword ptr [EBP + -0x4],0x0
physicalLife_0054ba43:
    MOV EAX,dword ptr [EBP + -0x20]
physicalLife_0054ba46:
    MOV ECX,dword ptr [EAX + 0xa54]
physicalLife_0054ba4c:
    TEST ECX,ECX
physicalLife_0054ba4e:
    MOV dword ptr [EAX + 0xa54],0x0
physicalLife_0054ba58:
    JZ physicalLife_0054ba5f
physicalLife_0054ba5a:
    CALL physicalLifetimeReleaseReference
physicalLife_0054ba5f:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalLife_0054ba66:
    MOV ECX,dword ptr [EBP + -0x20]
physicalLife_0054ba69:
    CALL physicalLifetimeNative0048e104
physicalLife_0054ba6e:
    MOV ECX,dword ptr [EBP + -0xc]
physicalLife_0054ba71:
    MOV dword ptr FS:[0x0],ECX
physicalLife_0054ba78:
    MOV ESP,EBP
physicalLife_0054ba7a:
    POP EBP
physicalLife_0054ba7b:
    RET
