//Complete original00465124; recovery\native\output\garage_physical_contacts_car_network_and_visibility\function_00465124.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00465124:
    PUSH ESI
physicalRuntime_00465125:
    PUSH EBX
physicalRuntime_00465126:
    MOV ESI,ECX
physicalRuntime_00465128:
    MOV EBX,dword ptr [ESP + 0xc]
physicalRuntime_0046512c:
    MOV ECX,dword ptr [ESI + 0x58]
physicalRuntime_0046512f:
    MOV EAX,dword ptr [ESI + 0x4]
physicalRuntime_00465132:
    ADD ECX,0xe0
physicalRuntime_00465138:
    LEA EDX,[EAX + 0x168]
physicalRuntime_0046513e:
    ADD EAX,0x158
physicalRuntime_00465143:
    PUSH EAX
physicalRuntime_00465144:
    PUSH EDX
physicalRuntime_00465145:
    PUSH dword ptr [ESP + 0x18]
physicalRuntime_00465149:
    PUSH EBX
physicalRuntime_0046514a:
    PUSH 0x3f800000
physicalRuntime_0046514f:
    PUSH dword ptr [ESI + 0x5c]
physicalRuntime_00465152:
    CALL physicalRuntimeDependency00463bb4
physicalRuntime_00465157:
    MOV EDX,dword ptr [ESI + 0x4]
physicalRuntime_0046515a:
    ADD EDX,0x168
physicalRuntime_00465160:
    MOV ECX,EBX
physicalRuntime_00465162:
    CALL physicalRuntimeDependency004185d0
physicalRuntime_00465167:
    MOV EDX,dword ptr [ESI + 0x4]
physicalRuntime_0046516a:
    ADD EDX,0x168
physicalRuntime_00465170:
    MOV ECX,EBX
physicalRuntime_00465172:
    CALL physicalRuntimeDependency0041584c
physicalRuntime_00465177:
    POP EBX
physicalRuntime_00465178:
    POP ESI
physicalRuntime_00465179:
    RET 0x8
