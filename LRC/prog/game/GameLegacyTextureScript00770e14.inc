//Native 00770e14 from output/garage_legacy_bparser_and_texture_script; complete source body and original ownership.
script_00770e14:
    PUSH EDX
    MOV EDX,dword ptr [scriptGlobal009b2f4c]
    MOV EAX,[EDX]
    POP EDX
script_00770e19:
    TEST EAX,EAX
script_00770e1b:
    JZ script_00770e1e
script_00770e1d:
    RET
script_00770e1e:
    CALL scriptDefaultAllocator
script_00770e23:
    RET
