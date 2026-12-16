//Native 00795c9c from output/garage_texture_script_cleanup_and_strings; complete source body and original ownership.
script_00795c9c:
    PUSH EBX
script_00795c9d:
    MOV ECX,dword ptr [ESP + 0x8]
script_00795ca1:
    MOV EDX,dword ptr [ESP + 0xc]
script_00795ca5:
    MOV EBX,dword ptr [ECX + 0x4]
script_00795ca8:
    TEST EBX,EBX
script_00795caa:
    JLE script_00795cbf
script_00795cac:
    DEC EBX
script_00795cad:
    LEA EAX,[ESP + 0x14]
script_00795cb1:
    PUSH EAX
script_00795cb2:
    PUSH dword ptr [ESP + 0x14]
script_00795cb6:
    PUSH EDX
script_00795cb7:
    PUSH EBX
script_00795cb8:
    CALL scriptNative00795be0
script_00795cbd:
    POP EBX
script_00795cbe:
    RET
script_00795cbf:
    XOR EBX,EBX
script_00795cc1:
    JMP script_00795cad
