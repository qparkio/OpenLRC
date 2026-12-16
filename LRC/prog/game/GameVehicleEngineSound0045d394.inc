//Complete native 0045d394 from output/garage_engine_sound_owner; source only.
engine_0045d394:
    PUSH EBX
engine_0045d395:
    MOV EBX,ECX
engine_0045d397:
    MOV EAX,dword ptr [EBX + 0x2c]
engine_0045d39a:
    TEST EAX,EAX
engine_0045d39c:
    JZ engine_0045d3a4
engine_0045d39e:
    PUSH EAX
engine_0045d39f:
    CALL dword ptr [engineSoundStop]
engine_0045d3a4:
    PUSH 0x1
engine_0045d3a6:
    MOV ECX,EBX
engine_0045d3a8:
    CALL engineSoundDestroy
engine_0045d3ad:
    POP EBX
engine_0045d3ae:
    RET
