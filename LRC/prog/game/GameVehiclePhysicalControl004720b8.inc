//Native 004720b8; complete source from output/garage_animation_script_and_ground_distance, no execution.
control_004720b8:
    MOV EDX,dword ptr [ECX + 0x22c]
control_004720be:
    LEA EAX,[EDX + EDX*0x1]
control_004720c1:
    ADD EAX,EAX
control_004720c3:
    SUB EAX,EDX
control_004720c5:
    LEA EAX,[EDX + EAX*0x4]
control_004720c8:
    LEA EAX,[EDX + EAX*0x4]
control_004720cb:
    ADD EAX,EAX
control_004720cd:
    ADD EAX,EAX
control_004720cf:
    ADD EAX,EAX
control_004720d1:
    MOV EDX,dword ptr [ECX + 0x1f4]
control_004720d7:
    LEA EAX,[EAX + EDX*0x1 + 0xe8]
control_004720de:
    RET
