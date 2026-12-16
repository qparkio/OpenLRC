//Native 004a20d4; complete source from output/garage_physical_controls_and_fx_config, no execution.
control_004a20d4:
    MOV EDX,dword ptr [ESP + 0x4]
control_004a20d8:
    TEST EDX,EDX
control_004a20da:
    JL control_004a20e7
control_004a20dc:
    MOV EAX,dword ptr [ESP + 0x8]
control_004a20e0:
    MOV dword ptr [ECX + EDX*0x4 + 0x2c0],EAX
control_004a20e7:
    RET 0x8
