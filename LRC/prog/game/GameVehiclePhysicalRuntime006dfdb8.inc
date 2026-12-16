//Complete original006dfdb8; recovery\native\output\player_actor_driver_dependencies\function_006dfdb8.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_006dfdb8:
    PUSH EDI
physicalRuntime_006dfdb9:
    PUSH ESI
physicalRuntime_006dfdba:
    PUSH EBX
physicalRuntime_006dfdbb:
    MOV EDX,ECX
physicalRuntime_006dfdbd:
    XOR EAX,EAX
physicalRuntime_006dfdbf:
    CMP dword ptr [EDX + 0x4],0x0
physicalRuntime_006dfdc3:
    JLE physicalRuntime_006dfdf6
physicalRuntime_006dfdc5:
    MOV EDI,EAX
physicalRuntime_006dfdc7:
    MOV ESI,EDX
physicalRuntime_006dfdc9:
    LEA EBX,[EDI + EDI*0x1]
physicalRuntime_006dfdcc:
    MOV EAX,dword ptr [ESI + 0x8]
physicalRuntime_006dfdcf:
    MOV EAX,dword ptr [EAX + EDI*0x4]
physicalRuntime_006dfdd2:
    MOV EDX,dword ptr [EAX + 0x20]
physicalRuntime_006dfdd5:
    TEST EDX,EDX
physicalRuntime_006dfdd7:
    JZ physicalRuntime_006dfdfe
physicalRuntime_006dfdd9:
    CMP dword ptr [EAX + 0x1c],0x0
physicalRuntime_006dfddd:
    JLE physicalRuntime_006dfdfe
physicalRuntime_006dfddf:
    PUSH EDX
physicalRuntime_006dfde0:
    PUSH dword ptr [ESP + 0x14]
physicalRuntime_006dfde4:
    CALL physicalRuntimeDependency007ce5cd
physicalRuntime_006dfde9:
    ADD ESP,0x8
physicalRuntime_006dfdec:
    TEST EAX,EAX
physicalRuntime_006dfdee:
    JZ physicalRuntime_006dfe05
physicalRuntime_006dfdf0:
    INC EDI
physicalRuntime_006dfdf1:
    CMP EDI,dword ptr [ESI + 0x4]
physicalRuntime_006dfdf4:
    JL physicalRuntime_006dfdc9
physicalRuntime_006dfdf6:
    XOR EAX,EAX
physicalRuntime_006dfdf8:
    POP EBX
physicalRuntime_006dfdf9:
    POP ESI
physicalRuntime_006dfdfa:
    POP EDI
physicalRuntime_006dfdfb:
    RET 0x4
physicalRuntime_006dfdfe:
    MOV EDX,offset physicalRuntimeText009bc520
physicalRuntime_006dfe03:
    JMP physicalRuntime_006dfddf
physicalRuntime_006dfe05:
    MOV EAX,EBX
physicalRuntime_006dfe07:
    MOV EDX,ESI
physicalRuntime_006dfe09:
    MOV EDX,dword ptr [EDX + 0x8]
physicalRuntime_006dfe0c:
    MOV EAX,dword ptr [EDX + EAX*0x2]
physicalRuntime_006dfe0f:
    POP EBX
physicalRuntime_006dfe10:
    POP ESI
physicalRuntime_006dfe11:
    POP EDI
physicalRuntime_006dfe12:
    RET 0x4
