//Complete native 0045d094 from output/garage_engine_sound_owner; source only.
engine_0045d094:
    PUSH EBP
engine_0045d095:
    MOV EBP,ESP
engine_0045d097:
    PUSH -0x1
engine_0045d099:
    PUSH offset lrcVehicleEngineSoundHandler0045d094
engine_0045d09e:
    MOV EAX,FS:[0x0]
engine_0045d0a4:
    PUSH EAX
engine_0045d0a5:
    MOV dword ptr FS:[0x0],ESP
engine_0045d0ac:
    SUB ESP,0x20
engine_0045d0af:
    MOV dword ptr [EBP + -0x10],ESP
engine_0045d0b2:
    MOV dword ptr [EBP + -0x20],EDI
engine_0045d0b5:
    MOV dword ptr [EBP + -0x1c],ESI
engine_0045d0b8:
    MOV dword ptr [EBP + -0x18],EBX
engine_0045d0bb:
    MOV dword ptr [EBP + -0x14],ECX
engine_0045d0be:
    MOV dword ptr [EBP + -0x2c],ECX
engine_0045d0c1:
    MOV dword ptr [EBP + -0x4],0x0
engine_0045d0c8:
    MOV dword ptr [EBP + -0x4],0x1
engine_0045d0cf:
    MOV dword ptr [EBP + -0x4],0x0
engine_0045d0d6:
    MOV EAX,ECX
engine_0045d0d8:
    MOV ECX,dword ptr [EAX + 0x18]
engine_0045d0db:
    TEST ECX,ECX
engine_0045d0dd:
    JZ engine_0045d0e4
engine_0045d0df:
    CALL engineSoundReleaseMemory
engine_0045d0e4:
    MOV EAX,dword ptr [EBP + -0x14]
engine_0045d0e7:
    LEA EDX,[EAX + 0x4]
engine_0045d0ea:
    MOV dword ptr [EAX + 0x18],0x0
engine_0045d0f1:
    MOV dword ptr [EBP + -0x24],EDX
engine_0045d0f4:
    MOV dword ptr [EBP + -0x4],0x2
engine_0045d0fb:
    MOV dword ptr [EBP + -0x4],0xffffffff
engine_0045d102:
    MOV EAX,dword ptr [EBP + -0x24]
engine_0045d105:
    MOV EDX,dword ptr [EAX + 0x8]
engine_0045d108:
    TEST EDX,EDX
engine_0045d10a:
    JZ engine_0045d115
engine_0045d10c:
    MOV ECX,dword ptr [EAX + 0xc]
engine_0045d10f:
    MOV EAX,dword ptr [ECX]
engine_0045d111:
    PUSH EDX
engine_0045d112:
    CALL dword ptr [EAX + 0x24]
engine_0045d115:
    TEST byte ptr [EBP + 0x8],0x1
engine_0045d119:
    JNZ engine_0045d12b
engine_0045d11b:
    MOV ECX,dword ptr [EBP + -0xc]
engine_0045d11e:
    MOV dword ptr FS:[0x0],ECX
engine_0045d125:
    MOV ESP,EBP
engine_0045d127:
    POP EBP
engine_0045d128:
    RET 0x4
engine_0045d12b:
    MOV ECX,dword ptr [EBP + -0x14]
engine_0045d12e:
    CALL engineSoundReleaseMemory
engine_0045d133:
    JMP engine_0045d11b
