//Complete original0046ad80; recovery\native\output\garage_ground_gather_and_parameter_classes\function_0046ad80.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046ad80:
    PUSH EBP
physicalRuntime_0046ad81:
    MOV EBP,ESP
physicalRuntime_0046ad83:
    PUSH -0x1
physicalRuntime_0046ad85:
    PUSH offset lrcPhysicalRuntimeHandler0046ad80
physicalRuntime_0046ad8a:
    MOV EAX,FS:[0x0]
physicalRuntime_0046ad90:
    PUSH EAX
physicalRuntime_0046ad91:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_0046ad98:
    SUB ESP,0x14
physicalRuntime_0046ad9b:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_0046ad9e:
    MOV dword ptr [EBP + -0x1c],EDI
physicalRuntime_0046ada1:
    MOV dword ptr [EBP + -0x18],ESI
physicalRuntime_0046ada4:
    MOV dword ptr [EBP + -0x14],EBX
physicalRuntime_0046ada7:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009310e8]
    MOV dword ptr [EBP + -0x20],EDX
    POP EDX
physicalRuntime_0046adae:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_0046adb5:
    MOV dword ptr [EBP + -0x4],0x1
physicalRuntime_0046adbc:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_0046adc3:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009310f8]
    MOV EAX,[EDX]
    POP EDX
physicalRuntime_0046adc8:
    TEST EAX,EAX
physicalRuntime_0046adca:
    JZ physicalRuntime_0046add8
physicalRuntime_0046adcc:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009310fc]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_0046add2:
    MOV EDX,dword ptr [ECX]
physicalRuntime_0046add4:
    PUSH EAX
physicalRuntime_0046add5:
    CALL dword ptr [EDX + 0x24]
physicalRuntime_0046add8:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeTable009c74b8]
    PUSH EAX
    MOV EAX,dword ptr [physicalRuntimeGlobal009310e8]
    MOV dword ptr [EAX],EDX
    POP EAX
    POP EDX
physicalRuntime_0046ade2:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_0046ade5:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_0046adec:
    MOV ESP,EBP
physicalRuntime_0046adee:
    POP EBP
physicalRuntime_0046adef:
    RET
