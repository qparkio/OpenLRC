//Complete original0046ac84; recovery\native\output\garage_car_network_static_source\function_0046ac84.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_0046ac84:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009310e8]
    MOV ECX, EDX
    POP EDX
physicalRuntime_0046ac89:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093111c]
    MOV dword ptr [EDX], 0
    POP EDX
physicalRuntime_0046ac93:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931120]
    MOV dword ptr [EDX], 1
    POP EDX
physicalRuntime_0046ac9d:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931124]
    MOV dword ptr [EDX], 0xd89b17a4
    POP EDX
physicalRuntime_0046aca7:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931128]
    MOV dword ptr [EDX], 0x37db46e3
    POP EDX
physicalRuntime_0046acb1:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal0093112c]
    MOV dword ptr [EDX], 0x20cb50ae
    POP EDX
physicalRuntime_0046acbb:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931130]
    MOV dword ptr [EDX], 0x7ae6fd70
    POP EDX
physicalRuntime_0046acc5:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931134]
    MOV dword ptr [EDX], 0xc03e9cc2
    POP EDX
physicalRuntime_0046accf:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal00931138]
    MOV dword ptr [EDX], 0x44594e50
    POP EDX
physicalRuntime_0046acd9:
    CALL Native0046acec
physicalRuntime_0046acde:
    PUSH offset Native0046ad80
physicalRuntime_0046ace3:
    CALL physicalRuntimeDependency007be280
physicalRuntime_0046ace8:
    POP ECX
physicalRuntime_0046ace9:
    RET
