//Complete original004c8030; recovery\native\output\garage_physical_runtime_ini_and_small_helpers\function_004c8030.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_004c8030:
    PUSH EDI
physicalRuntime_004c8031:
    PUSH EBP
physicalRuntime_004c8032:
    SUB ESP,0x8
physicalRuntime_004c8035:
    MOV EBP,ECX
physicalRuntime_004c8037:
    MOVZX EAX,byte ptr [ESP + 0x14]
physicalRuntime_004c803c:
    TEST EAX,EAX
physicalRuntime_004c803e:
    JNZ physicalRuntime_004c8065
physicalRuntime_004c8040:
    MOV EAX,dword ptr [EBP + 0x18]
physicalRuntime_004c8043:
    TEST EAX,EAX
physicalRuntime_004c8045:
    JLE physicalRuntime_004c80f2
physicalRuntime_004c804b:
    MOV EDX,dword ptr [EBP + 0x1c]
physicalRuntime_004c804e:
    ADD EAX,EAX
physicalRuntime_004c8050:
    ADD EAX,EAX
physicalRuntime_004c8052:
    PUSH EAX
physicalRuntime_004c8053:
    PUSH 0x0
physicalRuntime_004c8055:
    PUSH EDX
physicalRuntime_004c8056:
    CALL physicalRuntimeDependency007be020
physicalRuntime_004c805b:
    ADD ESP,0xc
physicalRuntime_004c805e:
    MOV dword ptr [EBP + 0x24],0x0
physicalRuntime_004c8065:
    CMP dword ptr [EBP + 0x58],0x0
physicalRuntime_004c8069:
    JZ physicalRuntime_004c8091
physicalRuntime_004c806b:
    XOR EDI,EDI
physicalRuntime_004c806d:
    MOV ECX,dword ptr [EBP + 0x5c]
physicalRuntime_004c8070:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004c8072:
    CALL dword ptr [EAX + 0x4c]
physicalRuntime_004c8075:
    TEST EAX,EAX
physicalRuntime_004c8077:
    JLE physicalRuntime_004c8091
physicalRuntime_004c8079:
    MOV ECX,dword ptr [EBP + 0x5c]
physicalRuntime_004c807c:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004c807e:
    PUSH 0x0
physicalRuntime_004c8080:
    PUSH EDI
physicalRuntime_004c8081:
    CALL dword ptr [EAX + 0x24]
physicalRuntime_004c8084:
    INC EDI
physicalRuntime_004c8085:
    MOV ECX,dword ptr [EBP + 0x5c]
physicalRuntime_004c8088:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004c808a:
    CALL dword ptr [EAX + 0x4c]
physicalRuntime_004c808d:
    CMP EDI,EAX
physicalRuntime_004c808f:
    JL physicalRuntime_004c8079
physicalRuntime_004c8091:
    MOV EAX,dword ptr [EBP + 0x60]
physicalRuntime_004c8094:
    MOV EDX,dword ptr [EAX + 0x8]
physicalRuntime_004c8097:
    MOV ECX,dword ptr [EDX + 0x784]
physicalRuntime_004c809d:
    XOR EDI,EDI
physicalRuntime_004c809f:
    MOV dword ptr [ESP + 0x4],ESI
physicalRuntime_004c80a3:
    MOV ESI,ECX
physicalRuntime_004c80a5:
    PUSH 0x0
physicalRuntime_004c80a7:
    MOV ECX,ESI
physicalRuntime_004c80a9:
    PUSH EDI
physicalRuntime_004c80aa:
    CALL Native004c98f4
physicalRuntime_004c80af:
    INC EDI
physicalRuntime_004c80b0:
    CMP EDI,0x4
physicalRuntime_004c80b3:
    JGE physicalRuntime_004c80bc
physicalRuntime_004c80b5:
    CMP EDI,0x1
physicalRuntime_004c80b8:
    JZ physicalRuntime_004c80af
physicalRuntime_004c80ba:
    JMP physicalRuntime_004c80a5
physicalRuntime_004c80bc:
    MOV ESI,dword ptr [ESP + 0x4]
physicalRuntime_004c80c0:
    CALL physicalRuntimeDependency0050c9a0
physicalRuntime_004c80c5:
    MOVZX EAX,AL
physicalRuntime_004c80c8:
    TEST EAX,EAX
physicalRuntime_004c80ca:
    JZ physicalRuntime_004c80ea
physicalRuntime_004c80cc:
    MOV EAX,dword ptr [EBP + 0x60]
physicalRuntime_004c80cf:
    MOV ECX,dword ptr [EAX + 0x8]
physicalRuntime_004c80d2:
    CALL physicalRuntimeDependency0050c9c8
physicalRuntime_004c80d7:
    MOV dword ptr [ESP],EAX
physicalRuntime_004c80da:
    MOV ECX,0x676d6430
physicalRuntime_004c80df:
    PUSH 0x4
physicalRuntime_004c80e1:
    LEA EDX,[ESP + 0x4]
physicalRuntime_004c80e5:
    CALL physicalRuntimeDependency0050c9f4
physicalRuntime_004c80ea:
    ADD ESP,0x8
physicalRuntime_004c80ed:
    POP EBP
physicalRuntime_004c80ee:
    POP EDI
physicalRuntime_004c80ef:
    RET 0x4
physicalRuntime_004c80f2:
    XOR EDX,EDX
physicalRuntime_004c80f4:
    JMP physicalRuntime_004c804e
