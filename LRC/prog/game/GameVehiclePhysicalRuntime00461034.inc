//Complete original00461034; recovery\native\output\garage_physical_owner_lifecycle\function_00461034.asm.txt.
//Exact Capstone x87 destinations; native ABI and FH3 ownership retained.
physicalRuntime_00461034:
    PUSH EBP
physicalRuntime_00461035:
    MOV EBP,ESP
physicalRuntime_00461037:
    PUSH -0x1
physicalRuntime_00461039:
    PUSH offset lrcPhysicalRuntimeHandler00461034
physicalRuntime_0046103e:
    MOV EAX,FS:[0x0]
physicalRuntime_00461044:
    PUSH EAX
physicalRuntime_00461045:
    MOV dword ptr FS:[0x0],ESP
physicalRuntime_0046104c:
    SUB ESP,0x18
physicalRuntime_0046104f:
    MOV dword ptr [EBP + -0x10],ESP
physicalRuntime_00461052:
    MOV dword ptr [EBP + -0x20],EDI
physicalRuntime_00461055:
    MOV dword ptr [EBP + -0x1c],ESI
physicalRuntime_00461058:
    MOV dword ptr [EBP + -0x18],EBX
physicalRuntime_0046105b:
    MOV dword ptr [EBP + -0x14],ECX
physicalRuntime_0046105e:
    MOV dword ptr [EBP + -0x24],ECX
physicalRuntime_00461061:
    PUSH EDX
    MOV EDX,dword ptr [physicalRuntimeTable009c6b88]
    MOV dword ptr [ECX],EDX
    POP EDX
physicalRuntime_00461067:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_0046106e:
    MOV dword ptr [EBP + -0x4],0x1
physicalRuntime_00461075:
    MOV dword ptr [EBP + -0x4],0x2
physicalRuntime_0046107c:
    MOV dword ptr [EBP + -0x4],0x3
physicalRuntime_00461083:
    CALL physicalRuntimeDependency00461170
physicalRuntime_00461088:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_0046108b:
    CALL physicalRuntimeDependency0046119c
physicalRuntime_00461090:
    XOR EBX,EBX
physicalRuntime_00461092:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00461095:
    MOV ESI,dword ptr [EAX + 0x14]
physicalRuntime_00461098:
    TEST ESI,ESI
physicalRuntime_0046109a:
    JLE physicalRuntime_004610ba
physicalRuntime_0046109c:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0046109f:
    MOV EDX,dword ptr [EAX + 0x18]
physicalRuntime_004610a2:
    MOV ECX,dword ptr [EDX + EBX*0x4]
physicalRuntime_004610a5:
    TEST ECX,ECX
physicalRuntime_004610a7:
    JZ physicalRuntime_004610b5
physicalRuntime_004610a9:
    MOV EAX,dword ptr [ECX]
physicalRuntime_004610ab:
    PUSH 0x1
physicalRuntime_004610ad:
    CALL dword ptr [EAX]
physicalRuntime_004610af:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_004610b2:
    MOV ESI,dword ptr [EAX + 0x14]
physicalRuntime_004610b5:
    INC EBX
physicalRuntime_004610b6:
    CMP EBX,ESI
physicalRuntime_004610b8:
    JL physicalRuntime_0046109c
physicalRuntime_004610ba:
    MOV dword ptr [EBP + -0x4],0x2
physicalRuntime_004610c1:
    MOV EDX,dword ptr [EAX + 0xa0]
physicalRuntime_004610c7:
    TEST EDX,EDX
physicalRuntime_004610c9:
    JZ physicalRuntime_004610d7
physicalRuntime_004610cb:
    MOV ECX,dword ptr [EAX + 0xa4]
physicalRuntime_004610d1:
    MOV EBX,dword ptr [ECX]
physicalRuntime_004610d3:
    PUSH EDX
physicalRuntime_004610d4:
    CALL dword ptr [EBX + 0x24]
physicalRuntime_004610d7:
    MOV dword ptr [EBP + -0x4],0x1
physicalRuntime_004610de:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_004610e1:
    MOV EDX,dword ptr [EAX + 0x50]
physicalRuntime_004610e4:
    TEST EDX,EDX
physicalRuntime_004610e6:
    JZ physicalRuntime_004610f1
physicalRuntime_004610e8:
    MOV ECX,dword ptr [EAX + 0x54]
physicalRuntime_004610eb:
    MOV EBX,dword ptr [ECX]
physicalRuntime_004610ed:
    PUSH EDX
physicalRuntime_004610ee:
    CALL dword ptr [EBX + 0x24]
physicalRuntime_004610f1:
    MOV dword ptr [EBP + -0x4],0x0
physicalRuntime_004610f8:
    XOR EDX,EDX
physicalRuntime_004610fa:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_004610fd:
    MOV ECX,dword ptr [EAX + 0x3c]
physicalRuntime_00461100:
    TEST ECX,ECX
physicalRuntime_00461102:
    JLE physicalRuntime_00461118
physicalRuntime_00461104:
    CMP ECX,0x6
physicalRuntime_00461107:
    JL physicalRuntime_00461113
physicalRuntime_00461109:
    LEA EAX,[ECX + -0x6]
physicalRuntime_0046110c:
    ADD EDX,0x5
physicalRuntime_0046110f:
    CMP EDX,EAX
physicalRuntime_00461111:
    JLE physicalRuntime_0046110c
physicalRuntime_00461113:
    INC EDX
physicalRuntime_00461114:
    CMP EDX,ECX
physicalRuntime_00461116:
    JL physicalRuntime_00461113
physicalRuntime_00461118:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_0046111b:
    MOV EDX,dword ptr [EAX + 0x40]
physicalRuntime_0046111e:
    TEST EDX,EDX
physicalRuntime_00461120:
    JZ physicalRuntime_0046112b
physicalRuntime_00461122:
    MOV ECX,dword ptr [EAX + 0x44]
physicalRuntime_00461125:
    MOV EBX,dword ptr [ECX]
physicalRuntime_00461127:
    PUSH EDX
physicalRuntime_00461128:
    CALL dword ptr [EBX + 0x24]
physicalRuntime_0046112b:
    MOV dword ptr [EBP + -0x4],0xffffffff
physicalRuntime_00461132:
    MOV EAX,dword ptr [EBP + -0x14]
physicalRuntime_00461135:
    MOV EDX,dword ptr [EAX + 0x18]
physicalRuntime_00461138:
    TEST EDX,EDX
physicalRuntime_0046113a:
    JZ physicalRuntime_00461145
physicalRuntime_0046113c:
    MOV ECX,dword ptr [EAX + 0x1c]
physicalRuntime_0046113f:
    MOV EBX,dword ptr [ECX]
physicalRuntime_00461141:
    PUSH EDX
physicalRuntime_00461142:
    CALL dword ptr [EBX + 0x24]
physicalRuntime_00461145:
    TEST byte ptr [EBP + 0x8],0x1
physicalRuntime_00461149:
    JNZ physicalRuntime_00461164
physicalRuntime_0046114b:
    MOV EDI,dword ptr [EBP + -0x20]
physicalRuntime_0046114e:
    MOV ESI,dword ptr [EBP + -0x1c]
physicalRuntime_00461151:
    MOV EBX,dword ptr [EBP + -0x18]
physicalRuntime_00461154:
    MOV ECX,dword ptr [EBP + -0xc]
physicalRuntime_00461157:
    MOV dword ptr FS:[0x0],ECX
physicalRuntime_0046115e:
    MOV ESP,EBP
physicalRuntime_00461160:
    POP EBP
physicalRuntime_00461161:
    RET 0x4
physicalRuntime_00461164:
    MOV ECX,dword ptr [EBP + -0x14]
physicalRuntime_00461167:
    CALL physicalRuntimeDependency007a792c
physicalRuntime_0046116c:
    JMP physicalRuntime_0046114b
