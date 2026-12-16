//Complete original0046acec; recovery\native\output\garage_ground_gather_and_parameter_classes\function_0046acec.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046acec:
    PUSH EBP
physicalRuntime_0046aced:
    MOV EBP,ESP
physicalRuntime_0046acef:
    PUSH -0x1
physicalRuntime_0046acf1:
    PUSH offset lrcPhysicalRuntimeHandler0046acec
physicalRuntime_0046acf6:
    MOV EAX,FS:[0x0]
physicalRuntime_0046acfc:
    PUSH EAX
physicalRuntime_0046acfd:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_0046ad04:
    SUB ESP,0x14
physicalRuntime_0046ad07:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_0046ad0a:
    MOV dword ptr [EBP + -0x1c],EDI
physicalRuntime_0046ad0d:
    MOV dword ptr [EBP + -0x18],ESI
physicalRuntime_0046ad10:
    MOV dword ptr [EBP + -0x14],EBX
physicalRuntime_0046ad13:
    MOV dword ptr [EBP + -0x20],ECX
physicalRuntime_0046ad16:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeTable009c74b8]
    MOV dword ptr [ECX],EDX
    POP EDX
physicalRuntime_0046ad1c:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_0046ad23:
    MOV EAX,dword ptr [EBP + -0x20]
physicalRuntime_0046ad26:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeTable009c74d4]
    MOV dword ptr [EAX],EDX
    POP EDX
physicalRuntime_0046ad2c:
    MOV byte ptr [EAX + 0x4],0x0
physicalRuntime_0046ad30:
    CALL physicalRuntimeDependency007a7e44
physicalRuntime_0046ad35:
    MOV EDX,dword ptr [EBP + -0x20]
physicalRuntime_0046ad38:
    XOR ECX,ECX
physicalRuntime_0046ad3a:
    MOV dword ptr [EDX + 0x10],ECX
physicalRuntime_0046ad3d:
    MOV dword ptr [EDX + 0xc],ECX
physicalRuntime_0046ad40:
    MOV dword ptr [EDX + 0x8],ECX
physicalRuntime_0046ad43:
    MOV dword ptr [EDX + 0x14],EAX
physicalRuntime_0046ad46:
    MOV EAX,dword ptr [EBP + -0x20]
physicalRuntime_0046ad49:
    MOV dword ptr [EAX + 0x28],ECX
physicalRuntime_0046ad4c:
    MOV dword ptr [EAX + 0x2c],ECX
physicalRuntime_0046ad4f:
    MOV dword ptr [EAX + 0x30],ECX
physicalRuntime_0046ad52:
    MOV byte ptr [EAX + 0x5],CL
physicalRuntime_0046ad55:
    MOV byte ptr [EAX + 0x6],CL
physicalRuntime_0046ad58:
    MOV dword ptr [EAX + 0x20],0x3f800000
physicalRuntime_0046ad5f:
    MOV dword ptr [EAX + 0x24],0x1
physicalRuntime_0046ad66:
    MOV dword ptr [EAX + 0x18],ECX
physicalRuntime_0046ad69:
    MOV dword ptr [EAX + 0x1c],0x3f000000
physicalRuntime_0046ad70:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_0046ad73:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_0046ad7a:
    MOV ESP,EBP
physicalRuntime_0046ad7c:
    POP EBP
physicalRuntime_0046ad7d:
    RET
