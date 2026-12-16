//Complete original0046a464; recovery\native\output\garage_physical_contacts_car_network_and_visibility\function_0046a464.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046a464:
    PUSH EBP
physicalRuntime_0046a465:
    MOV EBP,ESP
physicalRuntime_0046a467:
    PUSH -0x1
physicalRuntime_0046a469:
    PUSH offset lrcPhysicalRuntimeHandler0046a464
physicalRuntime_0046a46e:
    MOV EAX,FS:[0x0]
physicalRuntime_0046a474:
    PUSH EAX
physicalRuntime_0046a475:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_0046a47c:
    SUB ESP,0x18
physicalRuntime_0046a47f:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_0046a482:
    MOV dword ptr [EBP + -0x20],EDI
physicalRuntime_0046a485:
    MOV dword ptr [EBP + -0x1c],ESI
physicalRuntime_0046a488:
    MOV dword ptr [EBP + -0x18],EBX
physicalRuntime_0046a48b:
    MOV dword ptr [EBP + -0x14],ECX
physicalRuntime_0046a48e:
    MOV dword ptr [EBP + -0x24],ECX
physicalRuntime_0046a491:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_0046a498:
    MOV dword ptr [EBP + -0x4],0x1
physicalRuntime_0046a49f:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_0046a4a6:
    MOV EAX,ECX
physicalRuntime_0046a4a8:
    MOV EDX,dword ptr [EAX + 0x10]
physicalRuntime_0046a4ab:
    TEST EDX,EDX
physicalRuntime_0046a4ad:
    JZ physicalRuntime_0046a4b8
physicalRuntime_0046a4af:
    MOV ECX,dword ptr [EAX + 0x14]
physicalRuntime_0046a4b2:
    MOV EBX,dword ptr [ECX]
physicalRuntime_0046a4b4:
    PUSH EDX
physicalRuntime_0046a4b5:
    CALL dword ptr [EBX + 0x24]
physicalRuntime_0046a4b8:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_0046a4bf:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0046a4c2:
    TEST byte ptr [EBP + 0x8],0x1
physicalRuntime_0046a4c6:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeTable009c74b8]
    MOV dword ptr [EAX],EDX
    POP EDX
physicalRuntime_0046a4cc:
    JNZ physicalRuntime_0046a4e1
physicalRuntime_0046a4ce:
    MOV EBX,dword ptr [EBP + -0x18]
physicalRuntime_0046a4d1:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_0046a4d4:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_0046a4db:
    MOV ESP,EBP
physicalRuntime_0046a4dd:
    POP EBP
physicalRuntime_0046a4de:
    RET 0x4
physicalRuntime_0046a4e1:
    MOV ECX,EAX
physicalRuntime_0046a4e3:
    CALL physicalRuntimeDependency007a792c
physicalRuntime_0046a4e8:
    JMP physicalRuntime_0046a4ce
