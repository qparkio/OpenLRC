//Complete original006918a0; recovery\native\output\garage_physical_runtime_remaining_owners\function_006918a0.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006918a0:
    PUSH EBX
physicalRuntime_006918a1:
    PUSH ESI
physicalRuntime_006918a2:
    MOV EDX,dword ptr [ECX + 0x4]
physicalRuntime_006918a5:
    TEST EDX,EDX
physicalRuntime_006918a7:
    JZ physicalRuntime_006918e6
physicalRuntime_006918a9:
    LEA EAX,[ESP]
physicalRuntime_006918ac:
    PUSH EAX
physicalRuntime_006918ad:
    PUSH EDX
physicalRuntime_006918ae:
    CALL physicalRuntimeDependency0059c860
physicalRuntime_006918b3:
    MOV EBX,EAX
physicalRuntime_006918b5:
    XOR EBX,EBX
physicalRuntime_006918b7:
    JNZ physicalRuntime_006918c0
physicalRuntime_006918b9:
    MOVZX EAX,byte ptr [ESP]
physicalRuntime_006918bd:
    POP ECX
physicalRuntime_006918be:
    POP EBX
physicalRuntime_006918bf:
    RET
physicalRuntime_006918c0:
    MOV ECX,offset physicalRuntimeText009f9d44
physicalRuntime_006918c5:
    MOV EDX,0x26
physicalRuntime_006918ca:
    CALL physicalRuntimeDependency0079455c
physicalRuntime_006918cf:
    MOV ECX,EBX
physicalRuntime_006918d1:
    CALL physicalRuntimeDependency00692730
physicalRuntime_006918d6:
    PUSH EAX
physicalRuntime_006918d7:
    PUSH offset physicalRuntimeText009c1cf8
physicalRuntime_006918dc:
    CALL physicalRuntimeDependency0079429c
physicalRuntime_006918e1:
    ADD ESP,0x8
physicalRuntime_006918e4:
    JMP physicalRuntime_006918b9
physicalRuntime_006918e6:
    XOR EAX,EAX
physicalRuntime_006918e8:
    POP ECX
physicalRuntime_006918e9:
    POP EBX
physicalRuntime_006918ea:
    RET
