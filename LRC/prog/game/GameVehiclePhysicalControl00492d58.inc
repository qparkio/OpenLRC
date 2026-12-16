//Native 00492d58; complete source from output/garage_physical_controls_and_fx_config, no execution.
control_00492d58:
    PUSH EDI
control_00492d59:
    PUSH EBX
control_00492d5a:
    SUB ESP,0x8
control_00492d5d:
    MOV EDI,ECX
control_00492d5f:
    MOVZX EBX,byte ptr [ESP + 0x18]
control_00492d64:
    CALL physicalRecordingEnabled
control_00492d69:
    MOVZX EAX,AL
control_00492d6c:
    TEST EAX,EAX
control_00492d6e:
    JZ control_00492dac
control_00492d70:
    MOVZX EAX,byte ptr [EDI + 0x300]
control_00492d77:
    CMP EAX,EBX
control_00492d79:
    JZ control_00492dac
control_00492d7b:
    MOV EAX,[physicalControlConstant008fac30]
control_00492d80:
    MOV EDX,dword ptr [physicalControlConstant008fac34]
control_00492d86:
    MOV ECX,EDI
control_00492d88:
    MOV dword ptr [ESP],EAX
control_00492d8b:
    MOV dword ptr [ESP + 0x4],EDX
control_00492d8f:
    MOV byte ptr [ESP + 0x1],BL
control_00492d93:
    CALL physicalVehicleIndex
control_00492d98:
    MOV dword ptr [ESP + 0x4],EAX
control_00492d9c:
    MOV ECX,0x64726461
control_00492da1:
    PUSH 0x8
control_00492da3:
    LEA EDX,[ESP + 0x4]
control_00492da7:
    CALL physicalEmit
control_00492dac:
    MOV byte ptr [EDI + 0x300],BL
control_00492db2:
    ADD ESP,0x8
control_00492db5:
    POP EBX
control_00492db6:
    POP EDI
control_00492db7:
    RET 0x8
