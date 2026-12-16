//Complete original004773ec; recovery\native\output\garage_physical_lifecycle_tables\function_004773ec.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004773ec:
    PUSH EBX
physicalRuntime_004773ed:
    MOV EBX,ECX
physicalRuntime_004773ef:
    MOV ECX,dword ptr [EBX + 0xac]
physicalRuntime_004773f5:
    TEST ECX,ECX
physicalRuntime_004773f7:
    JZ physicalRuntime_00477424
physicalRuntime_004773f9:
    FILD dword ptr [EBX + 0xc4]
physicalRuntime_004773ff:
    ADD ESP,-0xc
physicalRuntime_00477402:
    LEA EAX,[EBX + 0xb4]
physicalRuntime_00477408:
    FDIVR dword ptr [EBX + 0xcc]
physicalRuntime_0047740e:
    LEA EDX,[EBX + 0x168]
physicalRuntime_00477414:
    FSTP dword ptr [ESP]
physicalRuntime_00477417:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_0047741b:
    MOV dword ptr [ESP + 0x8],EDX
physicalRuntime_0047741f:
    CALL Native00690e20
physicalRuntime_00477424:
    MOV EDX,dword ptr [EBX + 0xb0]
physicalRuntime_0047742a:
    TEST EDX,EDX
physicalRuntime_0047742c:
    JZ physicalRuntime_0047745b
physicalRuntime_0047742e:
    FILD dword ptr [EBX + 0xe4]
physicalRuntime_00477434:
    ADD ESP,-0xc
physicalRuntime_00477437:
    LEA EAX,[EBX + 0xd4]
physicalRuntime_0047743d:
    FDIVR dword ptr [EBX + 0xec]
physicalRuntime_00477443:
    ADD EBX,0x168
physicalRuntime_00477449:
    MOV ECX,EDX
physicalRuntime_0047744b:
    FSTP dword ptr [ESP]
physicalRuntime_0047744e:
    MOV dword ptr [ESP + 0x4],EAX
physicalRuntime_00477452:
    MOV dword ptr [ESP + 0x8],EBX
physicalRuntime_00477456:
    CALL Native00690e20
physicalRuntime_0047745b:
    POP EBX
physicalRuntime_0047745c:
    RET
