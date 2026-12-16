//Complete original00488150; recovery\native\output\garage_physical_runtime_tails\function_00488150.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00488150:
    PUSH EBP
physicalRuntime_00488151:
    MOV EBP,ESP
physicalRuntime_00488153:
    PUSH -0x1
physicalRuntime_00488155:
    PUSH offset lrcPhysicalRuntimeHandler00488150
physicalRuntime_0048815a:
    MOV EAX,FS:[0x0]
physicalRuntime_00488160:
    PUSH EAX
physicalRuntime_00488161:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_00488168:
    SUB ESP,0x24
physicalRuntime_0048816b:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_0048816e:
    MOV dword ptr [EBP + -0x24],EDI
physicalRuntime_00488171:
    MOV dword ptr [EBP + -0x20],ESI
physicalRuntime_00488174:
    MOV dword ptr [EBP + -0x1c],EBX
physicalRuntime_00488177:
    MOV dword ptr [EBP + -0x18],ECX
physicalRuntime_0048817a:
    MOV dword ptr [EBP + -0x28],0x0
physicalRuntime_00488181:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeGlobal009b6a30]
    MOV ECX,dword ptr [EDX]
    POP EDX
physicalRuntime_00488187:
    MOV EAX,dword ptr [ECX]
physicalRuntime_00488189:
    PUSH 0xa4
physicalRuntime_0048818e:
    CALL dword ptr [EAX + 0x10]
physicalRuntime_00488191:
    MOV dword ptr [EBP + -0x14],EAX
physicalRuntime_00488194:
    MOV dword ptr [EBP + -0x30],EAX
physicalRuntime_00488197:
    MOV dword ptr [EBP + -0x2c],0x0
physicalRuntime_0048819e:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_004881a5:
    TEST EAX,EAX
physicalRuntime_004881a7:
    JZ physicalRuntime_004881c9
physicalRuntime_004881a9:
    MOV EAX,0x1
physicalRuntime_004881ae:
    MOV EDX,dword ptr [EBP + -0x18]
physicalRuntime_004881b1:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_004881b4:
    MOV dword ptr [EBP + -0x28],EAX
physicalRuntime_004881b7:
    MOV dword ptr [EBP + -0x2c],EAX
physicalRuntime_004881ba:
    PUSH EDX
physicalRuntime_004881bb:
    CALL physicalRuntimeDependency0068cc84
physicalRuntime_004881c0:
    MOV dword ptr [EBP + -0x28],0x0
physicalRuntime_004881c7:
    JMP physicalRuntime_004881ce
physicalRuntime_004881c9:
    XOR EAX,EAX
physicalRuntime_004881cb:
    MOV dword ptr [EBP + -0x14],EAX
physicalRuntime_004881ce:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_004881d5:
    CALL physicalRuntimeDependency00420b5c
physicalRuntime_004881da:
    MOV EDX,dword ptr [EBP + -0x14]
physicalRuntime_004881dd:
    MOV dword ptr [EDX + 0x4],EAX
physicalRuntime_004881e0:
    MOV EAX,EDX
physicalRuntime_004881e2:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_004881e5:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_004881ec:
    MOV ESP,EBP
physicalRuntime_004881ee:
    POP EBP
physicalRuntime_004881ef:
    RET
