//Full native 00561a34; source only from output/garage_wheel_effect_and_loader_helpers.
loader_00561a34:
    SUB ESP,0x18
loader_00561a37:
    MOV EDX,0x7f7fffff
loader_00561a3c:
    MOV EAX,0xff7fffff
loader_00561a41:
    MOV dword ptr [ESP + 0xc],EDX
loader_00561a45:
    MOV dword ptr [ESP + 0x10],EDX
loader_00561a49:
    MOV dword ptr [ESP + 0x14],EDX
loader_00561a4d:
    MOV dword ptr [ECX + 0x80],0x7f7fffff
loader_00561a57:
    MOV dword ptr [ECX + 0x84],0x7f7fffff
loader_00561a61:
    MOV dword ptr [ECX + 0x88],0x7f7fffff
loader_00561a6b:
    MOV dword ptr [ESP],EAX
loader_00561a6e:
    MOV dword ptr [ESP + 0x4],EAX
loader_00561a72:
    MOV dword ptr [ESP + 0x8],EAX
loader_00561a76:
    MOV EAX,ECX
loader_00561a78:
    MOV dword ptr [ECX + 0x8c],0xff7fffff
loader_00561a82:
    MOV dword ptr [ECX + 0x90],0xff7fffff
loader_00561a8c:
    MOV dword ptr [ECX + 0x94],0xff7fffff
loader_00561a96:
    ADD ESP,0x18
loader_00561a99:
    RET
